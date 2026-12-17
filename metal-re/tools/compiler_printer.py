#!/usr/bin/env python3
"""Recover the two 26B131 GPUCompilerImpl reflection printers as Hex-Rays snippets."""

import argparse
from collections import defaultdict
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re

from compiler_coverage import dispatches
from compiler_recovery import ARM, ROSETTA
from instruction_map import Coverage, database, sections, verify


# Input and coverage hashes identify the last two failed whole-function listings.
PRINTERS = {
    ARM: ('arm', 0x228603d18, 0x228669c18,
          '3f7e5ffc002cff3f615c2e5b88d6c86c8e7a53d8a584f926fbd7f71bda182fb5',
          'cac8ed3b6e4ae890154669268c561d6c758ecc6121c8aa0df4f687e38824ebff'),
    ROSETTA: ('rosetta', 0x7ffb15cc1070, 0x7ffb15d26b3a,
              '9d60e0bd5ddbdb917881a101dce18400a98df77d3d4575d22488d544f88037ab',
              '81a937d232d1f67e5972f95826626837653d171bc831b8a322a4c0e9515d7e4c'),
}


def graph(rows, end, tables):
    """Form basic blocks from physical rows. A call returns to its successor."""
    import networkx as nx

    start = cursor = rows[0][0]
    leaders = {start, end}
    exits, indices = {}, {}
    switches = dict(tables)
    for i, (pc, raw, op, args, head, _) in enumerate(rows):
        if pc != cursor or not op or not raw:
            raise ValueError(f'incomplete instruction stream at {cursor:#x}')
        indices[pc] = i
        cursor += len(raw)//2
        if op in ('ret', 'retab'):
            dests = []
        elif op == 'br' or (op == 'jmp' and not args.startswith('0x')):
            if not switches.get(pc):
                raise ValueError(f'missing dispatch at {pc:#x}')
            dests = sorted(set(switches.pop(pc)))
        elif op in ('b', 'cbz', 'cbnz', 'tbz', 'tbnz') or op.startswith(('b.', 'j')):
            dests = [int(args.split(', ')[-1].lstrip('#'), 0)]
            if op not in ('jmp', 'b'):
                dests.append(cursor)
        else:
            continue
        exits[cursor] = dests
        leaders.add(cursor)
        leaders.update(dests)
    if cursor != end or switches or end not in exits:
        raise ValueError('unmatched dispatch or incomplete printer extent')
    indices[end] = len(rows)
    if not leaders <= indices.keys() or any(rows[indices[a]][4] != a for a in leaders if a != end):
        raise ValueError('control flow enters an instruction or macro interior')
    cfg = nx.DiGraph()
    ordered = sorted(leaders)
    for a, b in zip(ordered, ordered[1:]):
        cfg.add_node(a, start=indices[a], stop=indices[b], end=b)
        cfg.add_edges_from((a, t) for t in exits.get(b, [b]))
    if end in cfg or len(nx.descendants(cfg, start))+1 != len(cfg):
        raise ValueError('branch leaves the printer or unreachable block')
    return cfg


def partition(cfg, entry, limit=2400, arm=False):
    """Keep small dominated subtrees together, including out-of-line stream writes."""
    import networkx as nx

    tree = nx.DiGraph()
    tree.add_nodes_from(cfg)
    for node, parent in nx.immediate_dominators(cfg, entry).items():
        if node != parent:
            tree.add_edge(parent, node)
    pending, groups = {}, {}
    for node in nx.dfs_postorder_nodes(tree, entry):
        block = cfg.nodes[node]
        size, members = block['stop'] - block['start'], [node]
        for child in sorted(tree[node], key=lambda n: (pending[n][0], n)):
            weight, subtree = pending.pop(child)
            if weight + size > limit:
                groups[child] = subtree
            else:
                size += weight
                members.extend(subtree)
        pending[node] = size, members
    groups[entry] = pending[entry][1]
    # A join can be dominated by the root and reached only via a cut subtree.
    # When the fallthrough leaves a snippet at a switch guard, Hex-Rays can
    # also drop the taken arm. Start a new snippet at that arm in this case.
    parts = {}
    for root, members in groups.items():
        members = set(members)
        todo = members.copy()
        while todo:
            start = root if root in todo else min(todo)
            stack, visited = [start], []
            while stack:
                node = stack.pop()
                if node in todo:
                    todo.remove(node)
                    visited.append(node)
                    successors = cfg[node]
                    if len(successors) == 2 and cfg.nodes[node]['end'] not in members:
                        continue
                    # A partial ARM64 switch can decompile to a bare BR X16.
                    # In that case give each arm a separate reachable entry.
                    if arm and len(successors) > 2 and not set(successors) <= members:
                        continue
                    stack.extend(successors)
            parts[start] = sorted(visited)
    return parts


def chunks(cfg, entry, nodes):
    spans = []
    for node in nodes:
        end = cfg.nodes[node]['end']
        if spans and node == spans[-1][1] and node != entry:
            spans[-1][1] = end
        else:
            spans.append([node, end])
    spans.sort(key=lambda pair: pair[0] != entry)
    return spans


def snippet(spans):
    import ida_hexrays as hx
    import ida_lines
    import ida_range
    import _ida_hexrays

    ranges = hx.decomp_ranges_t()
    for start, end in spans:
        ranges.ranges.push_back(ida_range.range_t(start, end))
    failure = hx.hexrays_failure_t()
    # IDAPython 9.4's high-level decompile() unconditionally forwards to
    # decompile_function(ea). The bindings also expose the range overload.
    flags = hx.DECOMP_NO_CACHE | hx.DECOMP_GXREFS_NOUPD | hx.DECOMP_ALL_BLKS
    func = _ida_hexrays.decompile(ranges, failure, flags)
    if not func.__deref__() or func.entry_ea != spans[0][0]:
        raise ValueError(f'cannot decompile {spans[0][0]:#x}: {failure.desc()} at {failure.errea:#x}')
    # get_eamap() can be empty for snippets. Use only the addresses actually
    # present on printed C-tree items. A JUMPOUT operand can point outside.
    pattern = re.compile(re.escape(ida_lines.SCOLOR_ON + ida_lines.SCOLOR_ADDR)
                         + r'([0-9a-fA-F]{%d})' % ida_lines.COLOR_ADDR_SIZE)
    code, links = [], defaultdict(set)
    lines = func.get_pseudocode()
    items = func.treeitems
    for n, line in enumerate(lines, 1):
        code.append(ida_lines.tag_remove(line.line))
        for raw in pattern.findall(line.line):
            tag = int(raw, 16)
            if tag & hx.ANCHOR_MASK == hx.ANCHOR_CITEM:
                item = items[tag & hx.ANCHOR_INDEX]
                links[item.ea].add(n)
    if not code:
        raise ValueError('empty snippet')
    return code, {pc: sorted(ns) for pc, ns in links.items()}


def load(image, archive):
    data = image.read_bytes()
    digest = sha256(data).hexdigest()
    label, entry, end, original_hash, report_hash = PRINTERS[digest]
    report = archive/'Instruction-maps-20261214'/'Compiler-merged'/f'{label}-compiler-coverage.json'
    original = archive/'Instruction-maps-20261213'/'full-maps-hfzj3_1g'/f'{digest}.jsonl.gz'
    if sha256(report.read_bytes()).hexdigest() != report_hash or sha256(original.read_bytes()).hexdigest() != original_hash:
        raise ValueError('wrong compiler evidence')
    prior = json.loads(report.read_bytes())
    if prior['sha256'] != digest or list(prior['failed']) != [hex(entry)]:
        raise ValueError('different failed entry')
    with gzip.open(original, 'rb') as stream:
        header = json.loads(next(stream))
        record = next(r for line in stream if len(line) > 3000000 and (r := json.loads(line)).get('entry') == entry)
    if record['chunks'] != [[entry, end]] or not record.get('error') or header['sha256'] != digest:
        raise ValueError('different printer boundaries')
    regions = sections(data)[1]
    verified = archive/'Instruction-maps-20261213'/'verified-instructions-20261213'
    tables = list(dispatches(image, data, regions, verified/'arm-compiler-starts-v2.jsonl.gz',
                             verified/'rosetta-compiler-table-locations.json'))
    if tables != prior['tables']:
        raise ValueError('dispatch inventory disagrees')
    targets = {t['branch']: t['targets'] for t in tables if entry <= t['branch'] < end}
    cfg = graph(record['rows'], end, targets)
    return data, regions, header, record, cfg


def contextual_listing(cfg, root, nodes, rows, arm):
    # The first destination block gives Hex-Rays enough context to express
    # switch cases, argument setup and tests of live-in registers. Do not
    # count these extra instructions as owned by the snippet.
    members = set(nodes)
    context = {t for n in nodes if len(cfg[n]) > 2 and arm for t in cfg[n]} - members
    spans = chunks(cfg, root, sorted(members | context))
    code, links = snippet(spans)
    if len(rows) <= 6 and not any(links.get(row[0]) for row in rows):
        context.update(t for n in nodes for t in cfg[n] if t not in members)
        spans = chunks(cfg, root, sorted(members | context))
        code, links = snippet(spans)
    if any('__asm' in line or 'local variable allocation has failed' in line for line in code):
        raise ValueError(f'unsupported decompilation at {root:#x}')
    for pc, _, op, args, *_ in rows:
        if op in ('bl', 'call', 'br') or (op == 'jmp' and not args.startswith('0x')):
            if not links.get(pc):
                raise ValueError(f'no call or switch anchor at {pc:#x}')
    return code, links, spans


def generate(image, archive, output):
    data, regions, header, original, cfg = load(image, archive)
    entry = original['entry']
    parts = partition(cfg, entry, arm=header['sha256'] == ARM)
    header.update(scope='selected', selected=len(parts), printer=entry, mapping='printed C-tree item EA')
    coverage = Coverage(regions)
    with database(image, data, regions), gzip.open(output, 'xt', encoding='utf8', compresslevel=2) as out:
        if header['sha256'] == ARM:
            import ida_segment
            import idc
            if not ida_segment.add_segm(0, 0x230110000, 0x230111000, 'printer_release', 'XTRN'):
                raise ValueError('cannot register string destructor dependency')
            if not idc.SetType(0x230110fb0, 'void airr_release(void *data);'):
                raise ValueError('cannot type string release')
        print(json.dumps(header), file=out)
        for root, nodes in sorted(parts.items()):
            spans = chunks(cfg, root, nodes)
            rows = [row[:] for node in nodes for row in original['rows'][cfg.nodes[node]['start']:cfg.nodes[node]['stop']]]
            code, links, context = contextual_listing(cfg, root, nodes, rows, header['sha256'] == ARM)
            for row in rows:
                row[-1] = links.get(row[0], [])
                coverage.add(row)
            record = dict(entry=root, name=f'printer_{entry:X}_region_{root:X}', chunks=spans,
                          code=code, rows=rows, owner=entry, decompiled_ranges=context)
            coverage.counts.update(functions=1, listings=1, empty_functions=0,
                                   linked_functions=int(any(r[-1] for r in rows)))
            print(json.dumps(record, separators=(',', ':')), file=out)
        totals, missing = coverage.finish()
        print(json.dumps(dict(totals=totals, unclaimed=missing)), file=out)
    checked = verify(output, image, lift=True)
    if checked['effect_rows'].get('failed') or checked['totals']['decoded'] != len(original['rows']):
        raise ValueError('incomplete physical coverage')
    checked.update(map_sha256=sha256(output.read_bytes()).hexdigest(), blocks=len(cfg), edges=cfg.size())
    with output.with_suffix('.verification.json').open('x', encoding='utf8') as fp:
        json.dump(checked, fp, indent=2)
    return checked


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('image', type=Path)
    parser.add_argument('archive', type=Path)
    parser.add_argument('output', type=Path)
    print(json.dumps(generate(**vars(parser.parse_args()))))
