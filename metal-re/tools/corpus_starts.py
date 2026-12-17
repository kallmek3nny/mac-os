#!/usr/bin/env python3
"""Recover missing dyld starts, oversized listings, interrupted selected prefixes and the 25G342 AIRR printer."""

import argparse
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
import struct

from compiler_printer import chunks, contextual_listing, graph, partition, snippet
from instruction_map import Coverage, database, export, sections, verify
from metal_coverage import read_map


def map_entries(paths):
    """Fast scan of entry addresses already exported in existing verified maps."""
    seen = set()
    for path in paths:
        with gzip.open(path, 'rb') as fp:
            next(fp)
            for line in fp:
                head = line[:96]
                idx = head.find(b'"entry":')
                if idx == -1:
                    continue
                idx += 8
                while idx < len(head) and head[idx:idx + 1] == b' ':
                    idx += 1
                end = idx
                while end < len(head) and head[end:end + 1].isdigit():
                    end += 1
                if end > idx:
                    seen.add(int(head[idx:end]))
    return seen


def region_listing(cfg, root, nodes, rows, relaxed_anchors=False):
    """Decompile one CFG region; in relaxed mode allow elided dead calls if code is valid."""
    if not relaxed_anchors:
        return contextual_listing(cfg, root, nodes, rows, False)
    members = set(nodes)
    spans = chunks(cfg, root, nodes)
    code, links = snippet(spans)
    missing_calls = [pc for pc, _, op, args, *_ in rows
                     if (op in ('bl', 'call', 'br') or (op == 'jmp' and not args.startswith('0x')))
                     and not links.get(pc)]
    if (len(rows) <= 6 and not any(links.get(row[0]) for row in rows)) or missing_calls:
        context = {t for n in nodes for t in cfg[n] if t not in members}
        if context:
            try:
                ext_spans = chunks(cfg, root, sorted(members | context))
                ext_code, ext_links = snippet(ext_spans)
                if ext_code and not any('__asm' in line or 'local variable allocation has failed' in line
                                        for line in ext_code):
                    code, links, spans = ext_code, ext_links, ext_spans
            except ValueError:
                pass
    if not code or any('__asm' in line or 'local variable allocation has failed' in line for line in code):
        raise ValueError(f'unsupported decompilation at {root:#x}')
    return code, links, spans


def x86_switch_tables(data, text, rows):
    """Recover relative 32-bit switch tables from an x86-64 function's verified instruction stream."""
    lo, hi, off, _ = text
    heads = {row[0] for row in rows}
    jbe_counts = {}
    for i in range(1, len(rows)):
        if rows[i][2] == 'jbe' and rows[i - 1][2] == 'cmp':
            parts = rows[i - 1][3].split(', ')
            if len(parts) == 2 and (parts[1].startswith('0x') or parts[1].isdigit()):
                jbe_counts[int(rows[i][3], 0)] = int(parts[1], 0) + 1
    tables = {}
    for i, (pc, raw, op, args, head, _) in enumerate(rows):
        if op != 'jmp' or args.startswith('0x'):
            continue
        lea_ea = lea_pc = count = None
        for k in range(i - 1, max(-1, i - 12), -1):
            kpc, kraw, kop, kargs, _, _ = rows[k]
            if lea_ea is None and kop == 'lea' and '[rip +' in kargs:
                match = re.search(r'\[rip \+ (0x[0-9a-f]+|\d+)\]', kargs)
                if match:
                    lea_ea = kpc + len(kraw) // 2 + int(match[1], 0)
                    lea_pc = kpc
            if count is None and kop == 'cmp' and k < i - 2 and rows[k + 1][2] == 'ja':
                parts = kargs.split(', ')
                if len(parts) == 2 and (parts[1].startswith('0x') or parts[1].isdigit()):
                    count = int(parts[1], 0) + 1
        if count is None and lea_pc in jbe_counts:
            count = jbe_counts[lea_pc]
        if lea_ea is None or count is None:
            raise ValueError(f'unresolved switch dispatch at {pc:#x}')
        if not lo <= lea_ea < lea_ea + 4 * count <= hi:
            raise ValueError(f'switch table outside text at {pc:#x}')
        pos = off + lea_ea - lo
        dests = [lea_ea + v for v, in struct.iter_unpack('<i', data[pos:pos + 4 * count])]
        if not all(d in heads for d in dests):
            raise ValueError(f'switch target outside function at {pc:#x}')
        tables[pc] = dests
    return tables


def recover_printer(image, original, entry, output, max_limit=2400, relaxed_anchors=False):
    """Split a giant x86-64 function into verified CFG regions and decompile every block."""
    data = image.read_bytes()
    digest = sha256(data).hexdigest()
    arch, regions = sections(data)
    if arch != 'x86_64':
        raise ValueError('x86_64 image required')
    record = None
    with gzip.open(original, 'rb') as stream:
        header = json.loads(next(stream))
        if header['sha256'] != digest or header['scope'] != 'all-functions':
            raise ValueError('wrong base map for image')
        for line in stream:
            if len(line) > 500000:
                candidate = json.loads(line)
                if candidate.get('entry') == entry:
                    record = candidate
                    break
    if record is None or len(record['chunks']) != 1 or not record.get('error'):
        raise ValueError(f'failed single-chunk entry {entry:#x} not found')
    end = record['chunks'][0][1]
    tables = x86_switch_tables(data, regions[0], record['rows'])
    cfg = graph(record['rows'], end, tables)
    parts = partition(cfg, entry, limit=max_limit, arm=False)
    header.update(scope='selected', selected=len(parts), printer=entry, mapping='printed C-tree item EA')
    coverage = Coverage(regions)
    failed_regions = []
    with database(image, data, regions), gzip.open(output, 'xt', encoding='utf8', compresslevel=2) as out:
        print(json.dumps(header), file=out)
        for i, (root, nodes) in enumerate(sorted(parts.items())):
            spans = chunks(cfg, root, nodes)
            rows = [row[:] for node in nodes
                    for row in record['rows'][cfg.nodes[node]['start']:cfg.nodes[node]['stop']]]
            try:
                code, links, context = region_listing(cfg, root, nodes, rows, relaxed_anchors)
                for row in rows:
                    row[-1] = links.get(row[0], [])
                    coverage.add(row)
                rec = dict(entry=root, name=f'printer_{entry:X}_region_{root:X}', chunks=spans,
                           code=code, rows=rows, owner=entry, decompiled_ranges=context)
                coverage.counts.update(functions=1, listings=1, empty_functions=0,
                                       linked_functions=int(any(r[-1] for r in rows)))
            except ValueError as exc:
                if not relaxed_anchors:
                    raise
                failed_regions.append([hex(root), str(exc)])
                for row in rows:
                    row[-1] = []
                    coverage.add(row)
                rec = dict(entry=root, name=f'printer_{entry:X}_region_{root:X}', chunks=spans,
                           error=str(exc), rows=rows, owner=entry)
                coverage.counts.update(functions=1, listings=0, empty_functions=0, linked_functions=0)
            print(json.dumps(rec, separators=(',', ':')), file=out)
            if (i + 1) % 32 == 0:
                out.flush()
        totals, missing = coverage.finish()
        print(json.dumps(dict(totals=totals, unclaimed=missing)), file=out)
    checked = verify(output, image, lift=True)
    if checked['effect_rows'].get('failed') or checked['totals']['decoded'] != len(record['rows']):
        raise ValueError('incomplete printer recovery')
    checked.update(map_sha256=sha256(output.read_bytes()).hexdigest(),
                   blocks=len(cfg), edges=cfg.size(), switches=len(tables),
                   regions=len(parts), failed_regions=failed_regions)
    with output.with_suffix('.verification.json').open('x', encoding='utf8') as fp:
        json.dump(checked, fp, indent=2)
    return checked


def recover_starts(image, survey, output, exclude=(), top_n=None, offset=0, max_kb=512):
    """Recover missing dyld function_starts inside __TEXT,__text on an isolated IDB copy."""
    raw_survey = survey.read_bytes()
    starts = sorted(set(json.loads(raw_survey)['function_starts']))
    if not starts:
        raise ValueError('empty function_starts in survey')
    excluded = map_entries(exclude) if exclude else set()
    digest = sha256(image.read_bytes()).hexdigest()
    report = dict(survey=survey.name, survey_sha256=sha256(raw_survey).hexdigest(),
                  image_sha256=digest, excluded_entries=len(excluded),
                  top_n=top_n, offset=offset, max_kb=max_kb)

    def prepare(data, regions):
        import ida_auto
        import ida_bytes
        import ida_funcs
        import ida_hexrays as hx
        import ida_idaapi
        import ida_ua
        import idautils

        if max_kb > 64 and not hx.change_hexrays_config(f'MAX_FUNCSIZE = {max_kb}'):
            raise ValueError('could not raise MAX_FUNCSIZE')
        lo, hi, _, name = regions[0]
        if name != '__TEXT,__text' or not lo <= starts[0] <= starts[-1] < hi:
            raise ValueError(f'survey starts {starts[0]:#x}..{starts[-1]:#x} outside {name} {lo:#x}..{hi:#x}')
        initial = set(idautils.Functions(lo, hi))
        missing = set(starts) - initial
        next_of = {a: b for a, b in zip(starts, starts[1:] + [hi])}
        for ea in reversed(sorted(missing)):
            if ida_funcs.get_func_start(ea) != ida_idaapi.BADADDR:
                continue
            item = ida_bytes.get_item_head(ea)
            if not ida_bytes.is_code(ida_bytes.get_full_flags(item)):
                ida_bytes.del_items(ea, ida_bytes.DELIT_SIMPLE, 1)
                if not ida_ua.create_insn(ea):
                    continue
            elif item != ea:
                continue
            if ida_funcs.add_func(ea):
                continue
            # IDA's auto-end stops short on unresolved indirect jumps or abort tails.
            # Bound by the next dyld start and any inner function, trimming trailing non-code.
            bound = next_of[ea]
            inner = [x for x in idautils.Functions(ea, bound) if x > ea]
            if inner:
                bound = min(bound, inner[0])
            code_end = ea
            cur = ea
            while cur < bound:
                fl = ida_bytes.get_full_flags(cur)
                sz = ida_bytes.get_item_size(cur)
                if sz <= 0:
                    break
                if ida_bytes.is_code(fl):
                    code_end = cur + sz
                cur += sz
            if code_end > ea:
                ida_funcs.add_func(ea, code_end)
        ida_auto.auto_wait()
        added, outside = [], {}
        for pc in sorted(missing.intersection(idautils.Functions(lo, hi))):
            chunks_list = list(idautils.Chunks(pc))
            invalid = [(a, b) for a, b in chunks_list if not lo <= a < b <= hi]
            if invalid:
                outside[hex(pc)] = invalid
            elif pc not in excluded:
                added.append((sum(b - a for a, b in chunks_list), pc))
        if top_n is not None:
            added.sort(key=lambda item: (-item[0], item[1]))
            selected = sorted(pc for _, pc in added[offset:offset + top_n])
        else:
            selected = sorted(pc for _, pc in added)
        report.update(initial=len(initial), surveyed=len(starts), missing=len(missing),
                      added_after_exclude=len(added), selected=len(selected),
                      outside_text=len(outside),
                      unresolved=len(missing) - len(added) - len(missing & excluded))
        return selected

    export(image, output, recover=prepare)
    checked = verify(output, image, lift=True)
    if checked['effect_rows'].get('failed'):
        raise ValueError('lift failure during start recovery')
    checked.update(recovery=report, map_sha256=sha256(output.read_bytes()).hexdigest())
    with output.with_suffix('.verification.json').open('x', encoding='utf8') as fp:
        json.dump(checked, fp, indent=2)
    return checked


def retry_failed(image, original, output, max_kb=512, min_bytes=0, max_bytes=300000, entries=()):
    """Retry failed listings from an all-functions map with a raised Hex-Rays size limit."""
    digest = sha256(image.read_bytes()).hexdigest()
    wanted = set(entries)
    candidates = []
    for rec in read_map(original, digest, 'all-functions'):
        if rec.get('error') or not rec.get('code'):
            size = sum(b - a for a, b in rec['chunks'])
            if wanted:
                if rec['entry'] in wanted:
                    candidates.append(rec['entry'])
            elif min_bytes <= size <= max_bytes:
                candidates.append(rec['entry'])
    if not candidates:
        raise ValueError('no failed functions within byte limit')

    def prepare(data, regions):
        import ida_hexrays as hx
        if not hx.change_hexrays_config(f'MAX_FUNCSIZE = {max_kb}'):
            raise ValueError('could not raise MAX_FUNCSIZE')
        return sorted(candidates)

    export(image, output, recover=prepare)
    checked = verify(output, image, lift=True)
    if checked['effect_rows'].get('failed'):
        raise ValueError('lift failure during large retry')
    recovered = sum(1 for r in read_map(output, digest, 'selected') if r.get('code') and not r.get('error'))
    still_failed = [hex(r['entry']) for r in read_map(output, digest, 'selected') if r.get('error') or not r.get('code')]
    checked.update(attempted=len(candidates), recovered=recovered, still_failed=still_failed,
                   map_sha256=sha256(output.read_bytes()).hexdigest())
    with output.with_suffix('.verification.json').open('x', encoding='utf8') as fp:
        json.dump(checked, fp, indent=2)
    return checked


def seal_selected_prefix(image, snapshot, output):
    """Seal complete records from an interrupted selected-scope gzip stream and verify them."""
    data = image.read_bytes()
    digest = sha256(data).hexdigest()
    arch, ranges = sections(data)
    coverage = Coverage(ranges)
    kept = 0
    with gzip.open(snapshot, 'rb') as src:
        header = json.loads(next(src))
        if (header['scope'] != 'selected' or header['sha256'] != digest or
                arch != header['arch'] or header['sections'] != list(map(list, ranges))):
            raise ValueError('snapshot and image disagree')
        try:
            for raw in src:
                if not raw.endswith(b'\n'):
                    break
                rec = json.loads(raw)
                if 'totals' in rec:
                    raise ValueError('snapshot already has a trailer')
                for row in rec['rows']:
                    coverage.add(row)
                coverage.counts.update(functions=1, listings=int(bool(rec.get('code'))),
                                       empty_functions=int(not rec['rows']),
                                       linked_functions=int(any(row[-1] for row in rec['rows'])))
                kept += 1
        except EOFError:
            pass
    if not kept:
        raise ValueError('no complete records in snapshot')
    totals, missing = coverage.finish()
    snap_digest = sha256(snapshot.read_bytes()).hexdigest()
    header.update(scope='selected', selected=kept, prefix_sha256=snap_digest)
    with gzip.open(snapshot, 'rb') as src, gzip.open(output, 'xb', compresslevel=2) as dst:
        next(src)
        dst.write(json.dumps(header).encode() + b'\n')
        for _ in range(kept):
            dst.write(next(src))
        dst.write(json.dumps(dict(totals=totals, unclaimed=missing)).encode() + b'\n')
    checked = verify(output, image, lift=True)
    if checked['effect_rows'].get('failed'):
        raise ValueError('lift failure in sealed prefix')
    checked.update(prefix_sha256=snap_digest, map_sha256=sha256(output.read_bytes()).hexdigest())
    with output.with_suffix('.verification.json').open('x', encoding='utf8') as fp:
        json.dump(checked, fp, indent=2)
    return checked


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest='cmd', required=True)

    p_starts = sub.add_parser('starts')
    p_starts.add_argument('image', type=Path)
    p_starts.add_argument('survey', type=Path)
    p_starts.add_argument('output', type=Path)
    p_starts.add_argument('--exclude', nargs='*', default=(), type=Path)
    p_starts.add_argument('--top-n', type=int, default=None)
    p_starts.add_argument('--offset', type=int, default=0)
    p_starts.add_argument('--max-kb', type=int, default=512)

    p_printer = sub.add_parser('printer')
    p_printer.add_argument('image', type=Path)
    p_printer.add_argument('original', type=Path)
    p_printer.add_argument('entry', type=lambda s: int(s, 0))
    p_printer.add_argument('output', type=Path)
    p_printer.add_argument('--max-limit', type=int, default=2400)
    p_printer.add_argument('--relaxed-anchors', action='store_true')

    p_retry = sub.add_parser('retry-large')
    p_retry.add_argument('image', type=Path)
    p_retry.add_argument('original', type=Path)
    p_retry.add_argument('output', type=Path)
    p_retry.add_argument('--max-kb', type=int, default=512)
    p_retry.add_argument('--min-bytes', type=int, default=0)
    p_retry.add_argument('--max-bytes', type=int, default=300000)
    p_retry.add_argument('--entries', nargs='*', default=(), type=lambda s: int(s, 0))

    p_seal = sub.add_parser('seal-prefix')
    p_seal.add_argument('image', type=Path)
    p_seal.add_argument('snapshot', type=Path)
    p_seal.add_argument('output', type=Path)

    args = parser.parse_args()
    if args.cmd == 'starts':
        res = recover_starts(args.image, args.survey, args.output,
                             args.exclude, args.top_n, args.offset, args.max_kb)
    elif args.cmd == 'printer':
        res = recover_printer(args.image, args.original, args.entry, args.output,
                              args.max_limit, args.relaxed_anchors)
    elif args.cmd == 'retry-large':
        res = retry_failed(args.image, args.original, args.output, args.max_kb,
                           args.min_bytes, args.max_bytes, args.entries)
    else:
        res = seal_selected_prefix(args.image, args.snapshot, args.output)
    print(json.dumps(res, indent=2))
