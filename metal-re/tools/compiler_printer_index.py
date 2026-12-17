#!/usr/bin/env python3
"""Build searchable 26B131 compiler listings and connect AIRR slot reads to pseudocode."""

import argparse
from bisect import bisect_right
from collections import Counter, deque
from contextlib import closing
import csv
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
import sqlite3
import struct
import tempfile

from compiler_coverage import reconcile
from compiler_printer import ARM, ROSETTA, PRINTERS, load, partition, chunks, snippet
from instruction_map import database, export, sections, verify
from metal_coverage import build_index, read_map
from metal_listings import export as listings


def recover_stubs(image, archive, output):
    original = archive/'Instruction-maps-20261213'/'full-maps-hfzj3_1g'/(ROSETTA+'.jsonl.gz')
    if sha256(original.read_bytes()).hexdigest() != PRINTERS[ROSETTA][3]:
        raise ValueError('wrong original Rosetta map')
    with gzip.open(original) as stream:
        trailer = json.loads(deque(stream, maxlen=1)[0])
    missing = [pc for a, b, _, name in trailer['unclaimed'] if name == '__TEXT,__stubs'
               for pc in range(a, b, 6)]

    def prepare(data, regions):
        import ida_funcs
        import ida_auto
        lo, hi, offset, name = regions[1]
        if (sha256(data).hexdigest() != ROSETTA or name != '__TEXT,__stubs' or (hi-lo) % 6
                or not set(missing) <= set(range(lo, hi, 6))):
            raise ValueError('unexpected Rosetta stub layout')
        for pc in range(lo, hi, 6):
            pos = offset+pc-lo
            if data[pos:pos+2] != b'\xff\x25':
                raise ValueError(f'unexpected import jump at {pc:#x}')
        for pc in missing:
            if not ida_funcs.add_func(pc, pc+6):
                raise ValueError(f'failed to recover stub at {pc:#x}')
        ida_auto.auto_wait()
        return missing

    export(image, output, recover=prepare)
    result = verify(output, image, lift=True)
    if result['totals']['listings'] != len(missing) or result['effect_rows'].get('failed'):
        raise ValueError('incomplete stub recovery')
    result['map_sha256'] = sha256(output.read_bytes()).hexdigest()
    save(output.with_suffix('.verification.json'), result)
    return result


def save(path, value):
    with path.open('x', encoding='utf8') as fp:
        json.dump(value, fp, indent=2)


def post_abort_padding(data, text, starts, recovered):
    """Qualify NOPs only after a verified call and before the next recorded start."""
    lo, hi, off, _ = text

    def read(pc, size):
        if not lo <= pc < pc+size <= hi:
            raise ValueError('outside Rosetta text')
        return data[off+pc-lo:off+pc-lo+size]

    def callee(pc):
        opcode, displacement = struct.unpack('<Bi', read(pc, 5))
        if opcode != 0xe8:
            raise ValueError(f'expected relative call at {pc:#x}')
        return pc+5+displacement

    # Both tiny wrappers call the same resolved _abort import as repair_rosetta.
    wrappers = (0x7ffb15ad4c88, 0x7ffb15ad8334)
    for a in wrappers:
        if read(a, 4) != bytes.fromhex('554889e5') or callee(a+4) != 0x7ffb1697323a:
            raise ValueError('different abort wrapper')
    pads = {}
    for rec in recovered:
        if not rec.get('code'):
            continue
        pc, raw, op, *_ = rec['rows'][-1]
        if op != 'call' or len(raw) != 10 or callee(pc) not in (*wrappers, 0x7ffb16973222):
            continue
        end = pc+5
        after = starts[bisect_right(starts, pc)]
        if after-end not in (1, 2) or read(end, after-end) not in (b'\x90', b'\x90\0'):
            continue
        if not any(z == end for a, z in rec['chunks']):
            raise ValueError('call does not end the revised listing')
        pads[end] = dict(entry=rec['entry'], call=pc, callee=callee(pc), next_start=after)
    return pads


def checked_regions(archive, image, path):
    data, regions, header, original, cfg = load(image, archive)
    digest = header['sha256']
    proof = json.loads(path.with_suffix('.verification.json').read_bytes())
    if (proof['map_sha256'] != sha256(path.read_bytes()).hexdigest() or proof['sha256'] != digest
            or proof['effect_rows'].get('failed') or proof['totals'] != verify(path, image)['totals']):
        raise ValueError('different printer verification')
    parts = partition(cfg, original['entry'], arm=digest == ARM)
    owner = {n: root for root, nodes in parts.items() for n in nodes}
    counts = Counter(blocks=len(cfg), edges=cfg.size(), regions=len(parts))
    seen = set()
    for rec in read_map(path, digest, 'selected'):
        root = rec['entry']
        nodes = parts.pop(root)
        if (rec['chunks'] != chunks(cfg, root, nodes) or rec['owner'] != original['entry']
                or not rec.get('code') or rec.get('error') or any('__asm' in line for line in rec['code'])):
            raise ValueError(f'wrong listing at {root:#x}')
        expected = (row for node in nodes
                    for row in original['rows'][cfg.nodes[node]['start']:cfg.nodes[node]['stop']])
        for row, previous in zip(rec['rows'], expected, strict=True):
            pc, raw, op, args, head, lines = row
            if row[:5] != previous[:5] or pc in seen:
                raise ValueError(f'inconsistent physical row at {pc:#x}')
            seen.add(pc)
            call = op in ('call', 'bl')
            switch = op == 'br' or (op == 'jmp' and not args.startswith('0x'))
            if (call or switch) and not lines:
                raise ValueError(f'missing call or switch anchor at {pc:#x}')
            counts['calls'] += call
            counts['switches'] += switch
            counts['linked'] += bool(lines)
        counts['lines'] += len(rec['code'])
        counts['jumpouts'] += sum('JUMPOUT(' in line for line in rec['code'])
        counts['context_regions'] += rec['chunks'] != rec['decompiled_ranges']
    if parts or len(seen) != len(original['rows']):
        raise ValueError('missing printer region')
    counts['instructions'] = len(seen)
    edges = [(a, original['rows'][cfg.nodes[a]['stop']-1][0], b, owner[a], owner[b]) for a, b in cfg.edges()]
    counts['cross_region'] = sum(x != y for _, _, _, x, y in edges)
    return counts, edges


def merge_maps(paths, digest, target, pads):
    # Feed the existing framework indexer a temporary stream of the selected
    # records. No addresses are re-assigned to hide alternative listings.
    count = 0
    with gzip.open(target, 'xt', encoding='utf8', compresslevel=1) as out:
        total = 0
        for path in paths:
            with gzip.open(path) as src:
                total += json.loads(next(src))['selected']
        print(json.dumps(dict(format='metal-map-v1', sha256=digest, scope='selected', selected=total)), file=out)
        for path in paths:
            for rec in read_map(path, digest, 'selected'):
                if pads and any(row[0] in pads for row in rec['rows']):
                    raise ValueError('recovered instruction overlaps proposed padding')
                print(json.dumps(rec, separators=(',', ':')), file=out)
                count += 1
        print(json.dumps(dict(totals=dict(functions=count))), file=out)


def index(archive, label, directory):
    old = archive/'Instruction-maps-20261213'
    new = archive/'Instruction-maps-20261214'
    inputs = new/'Compiler-printers'
    prior = new/'Compiler-merged'
    arch = 'arm64e' if label == 'arm' else 'rosetta'
    image = old/f'26B131-{arch}'/'lowering'/'libGPUCompilerImpl-32023.macho'
    survey, = (image.parents[1]/'userspace-survey').glob('libGPUCompilerImpl*symbols.json')
    selected = inputs/f'{label}-final.jsonl.gz'
    stats, edges = checked_regions(archive, image, selected)
    original_report = json.loads((prior/f'{label}-compiler-coverage.json').read_bytes())
    maps = []
    for name in original_report['inputs']:
        relative = Path(*name.replace('\\', '/').split('/')[-2:])
        maps.append(prior/relative if (prior/relative).exists() else old/relative)
    fill, start, *additional, original = maps
    additional.append(selected)
    pads = {}
    if arch == 'rosetta':
        stubs = inputs/'rosetta-stubs.jsonl.gz'
        proof = json.loads(stubs.with_suffix('.verification.json').read_bytes())
        if proof['map_sha256'] != sha256(stubs.read_bytes()).hexdigest() or verify(stubs, image)['totals'] != proof['totals']:
            raise ValueError('different stub verification')
        additional.append(stubs)
        data = image.read_bytes()
        starts = sorted(set(json.loads(survey.read_bytes())['function_starts']))
        pads = post_abort_padding(data, sections(data)[1][0], starts, read_map(additional[0], ROSETTA, 'selected'))
    result = reconcile(image, original, survey, start, fill, additional,
                       old/'verified-instructions-20261213'/'rosetta-compiler-table-locations.json')
    if result['failed'] or result['totals']['no_listing'] != len(pads) or result['totals']['unaccounted_bytes']:
        raise ValueError('unexpected residual listing gaps')
    digest = result['sha256']
    plan = dict(result, landing_pads={}, padding=result['padding']+[[pc, pc+1] for pc in pads])
    plan['displaced'] = [(r['address'], r['raw'], r['entry']) for r in result['displaced']]
    plan['displaced'].extend((pc, '90', row['entry']) for pc, row in pads.items())
    totals = plan['totals'] = result['totals'].copy()
    for key in ('instructions', 'instruction_bytes', 'no_listing'):
        totals[key] -= len(pads)
    totals['padding_bytes'] += len(pads)
    dbpath = directory.with_suffix('.sqlite')
    with tempfile.TemporaryDirectory(prefix='compiler-index-') as tmp:
        bundle = Path(tmp)/'additional.jsonl.gz'
        merge_maps([start, *additional], digest, bundle, pads)
        summary = build_index(image, original, fill, bundle, plan, dbpath)
    if summary['effects'].get('failed'):
        raise ValueError('instruction lift failed')
    with closing(sqlite3.connect(dbpath)) as db:
        db.executescript('''CREATE TABLE edge(block INTEGER, pc INTEGER, target INTEGER, source_region INTEGER, target_region INTEGER);
            CREATE TABLE region(entry INTEGER PRIMARY KEY, parent INTEGER, chunks TEXT, context TEXT);
            CREATE TABLE padding_after_call(pc INTEGER PRIMARY KEY, evidence TEXT);''')
        db.executemany('INSERT INTO edge VALUES(?,?,?,?,?)', edges)
        db.executemany('INSERT INTO padding_after_call VALUES(?,?)', [(a, json.dumps(v)) for a, v in pads.items()])
        # The indexer names each stream. Restore the individual source name
        # and retain every fragment's original function and context ranges.
        start_id, = db.execute("SELECT min(id) FROM listing WHERE source='supplement'").fetchone()
        for path in [start, *additional]:
            with gzip.open(path) as stream:
                n = json.loads(next(stream))['selected']
            updated = db.execute('UPDATE listing SET source=? WHERE id>=? AND id<?',
                                 (path.name, start_id, start_id+n)).rowcount
            if updated != n:
                raise ValueError('missing source records')
            start_id += n
        for r in read_map(selected, digest, 'selected'):
            db.execute('INSERT INTO region VALUES(?,?,?,?)', (r['entry'], r['owner'], json.dumps(r['chunks']),
                       json.dumps(r['decompiled_ranges'])))
        db.execute('CREATE INDEX by_branch ON edge(pc)')
        orphaned, = db.execute('''SELECT count(*) FROM instruction i WHERE NOT EXISTS
                   (SELECT 1 FROM reference r JOIN listing l ON r.listing=l.id
                    WHERE r.pc=i.pc AND l.error IS NULL AND l.code!='[]')''').fetchone()
        if orphaned or db.execute('PRAGMA quick_check').fetchall() != [('ok',)]:
            raise ValueError(f'index check failed with {orphaned} orphan instructions')
        summary.update(printer=stats, no_listing=orphaned, post_call_nops=len(pads),
                       sources={path.name: sha256(path.read_bytes()).hexdigest() for path in [original, fill, start, *additional]})
        db.execute('UPDATE summary SET result=?', (json.dumps(summary),))
        db.commit()
    summary['export'] = listings(dbpath, directory)
    save(directory/'evidence.json', summary)
    return summary


def field_links(archive, images, output):
    """Join replayed slot reads to the verified region exports or a focused decompilation."""
    release = archive/'Instruction-maps-20261214'/'Decompiled'
    source = release/'26B131-AIRR'/'fields.tsv'
    if sha256(source.read_bytes()).hexdigest() != 'be4036156ef7e9062953876ef3acb93bf4ac4eefda0b8630c9072e6b1700a8f0':
        raise ValueError('unexpected AIRR field trace')
    with source.open(encoding='utf8', newline='') as stream:
        fields = list(csv.DictReader(stream, delimiter='\t'))
    output.mkdir()
    result = {}
    for digest, arch in ((ARM, 'arm64e'), (ROSETTA, 'rosetta')):
        label = PRINTERS[digest][0]
        directory = release/f'26B131-Compiler-{arch}'
        image = images/f'26B131-{arch}'/'lowering'/'libGPUCompilerImpl-32023.macho'
        data, regions, _, _, cfg = load(image, archive)
        if sha256(data).hexdigest() != digest:
            raise ValueError('wrong compiler build')
        with (directory/'functions.tsv').open(encoding='utf8', newline='') as fp:
            table = {int(row['id']): row for row in csv.DictReader(fp, delimiter='\t')
                     if row['source'] == f'{label}-final.jsonl.gz'}
        pcs = {int(row[label+'_pc'], 0) for row in fields}
        anchors = {}
        with closing(sqlite3.connect(directory.with_suffix('.sqlite').as_uri()+'?mode=ro', uri=True)) as db, \
                (directory/'pseudocode.c').open('rb') as listing:
            rows = {}
            for pc in pcs:
                for key, raw, asm, lines in db.execute('''SELECT listing,raw,asm,lines FROM instruction
                        JOIN reference USING(pc) WHERE pc=?''', (pc,)):
                    if key in table:
                        rows.setdefault(key, []).append((pc, raw, asm, lines))
            for key, item in table.items():
                listing.seek(int(item['offset']))
                body = listing.read(int(item['size']))
                if sha256(body).hexdigest() != item['sha256']:
                    raise ValueError('different exported listing')
                code = body.decode('utf8').splitlines()
                entry = int(item['entry'], 0)
                for pc, raw, asm, lines in rows.get(key, ()):
                    lo, hi, off, _ = regions[0]
                    if pc in anchors or not lo <= pc < hi or raw != data[off+pc-lo:off+pc-lo+len(raw)]:
                        raise ValueError(f'conflicting field instruction at {pc:#x}')
                    local = json.loads(lines)
                    anchors[pc] = dict(entry=entry, asm=asm, file=directory.name+'/pseudocode.c',
                                       lines=[int(item['line'])+n-1 for n in local], text=[code[n-1] for n in local])
        if pcs != anchors.keys():
            raise ValueError('incomplete field inventory')
        # At a join Hex-Rays can remove the load that feeds the next region's
        # zero test. Preserve these small alternatives with their exact ranges.
        blocks = sorted(cfg)
        extra = [pc for pc in sorted(anchors) if not anchors[pc]['lines']]
        focused = []
        with database(image, data, regions):
            for pc in extra:
                node = blocks[bisect_right(blocks, pc)-1]
                spans = chunks(cfg, node, sorted({node, *cfg[node]}))
                code, links = snippet(spans)
                if not links.get(pc):
                    raise ValueError(f'no focused statement at {pc:#x}')
                focused.append(f'// {arch} {pc:#x} ranges {json.dumps(spans)}')
                anchors[pc].update(file=output.name+f'/{arch}.c', lines=[len(focused)+n for n in links[pc]],
                                   text=[code[n-1] for n in links[pc]])
                focused.extend(code)
        with (output/f'{arch}.c').open('x', encoding='utf8', newline='\n') as fp:
            fp.write('\n'.join(focused)+'\n')
        for row in fields:
            pc = int(row[label+'_pc'], 0)
            link = anchors[pc]
            offset = re.search(r'(0x[0-9a-f]+|\d+)\]$', link['asm'])
            if (not link['asm'].startswith('ldrh ' if digest == ARM else 'movzx ') or not offset or
                    int(offset[1], 0) != int(row['vtable_offset']) or int(offset[1], 0) != 4+2*int(row['slot'])):
                raise ValueError(f'slot displacement differs at {pc:#x}')
            row.update({label+'_region': hex(link['entry']), label+'_file': link['file'],
                        label+'_lines': json.dumps(link['lines']), label+'_statements': json.dumps(link['text'])})
        result[label] = dict(slots=len(fields), instructions=len(pcs), focused_instructions=len(extra),
                             focused_slots=sum(int(row[label+'_pc'], 0) in extra for row in fields))
    with (output/'fields.tsv').open('x', encoding='utf8', newline='') as fp:
        writer = csv.DictWriter(fp, fieldnames=list(fields[0]), delimiter='\t', lineterminator='\n')
        writer.writeheader()
        writer.writerows(fields)
    save(output/'report.json', result)
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('archive', type=Path)
    parser.add_argument('label', choices=('arm', 'rosetta', 'stubs', 'fields'))
    parser.add_argument('output', type=Path)
    parser.add_argument('--image', type=Path, help='local Rosetta splice with its IDA database, for stubs only')
    parser.add_argument('--images', type=Path, help='local macos-26-27 directory with IDA databases, for fields')
    args = parser.parse_args()
    if args.label == 'fields':
        if not args.images:
            parser.error('--images required to decompile field tests')
        result = field_links(args.archive, args.images, args.output)
    elif args.label == 'stubs':
        if not args.image:
            parser.error('--image required for stub recovery')
        result = recover_stubs(args.image, args.archive, args.output)
    else:
        result = index(args.archive, args.label, args.output)
    print(json.dumps(result.get('export', result)))
