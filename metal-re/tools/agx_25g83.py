#!/usr/bin/env python3
"""Complete the arm64e 25G83 AGXMetal13_3 inventory from a verified full export."""

import argparse
from contextlib import closing
import gzip
from hashlib import sha256
import json
from pathlib import Path
import sqlite3
import struct

from instruction_map import Coverage, export, sections, verify
from metal_coverage import build_index, landing_pads, read_map
from metal_recovery import switch


G13G = '26f9183de7a25d6c8dd5602abf3a934c206ae79c49c049130abf862f6e6675ec'
BVH = 0x171f68


def retry(image, output):
    def large(data, regions):
        import ida_hexrays as hx
        if sha256(data).hexdigest() != G13G or not hx.change_hexrays_config('MAX_FUNCSIZE = 128'):
            raise ValueError('cannot retry the 25G83 BVH function')
        return [BVH]

    export(image, output, recover=large)
    result = verify(output, image, lift=True)
    if result['totals']['listings'] != 1:
        raise ValueError('BVH decompilation failed')
    return result


def tables(data, text, heads):
    """Several tables can be adjacent. Find their own dispatches independently."""
    start, end, offset, _ = text
    result = []
    tail = bytes.fromhex('307ab0b8 11000010 3002108b 00021fd6')
    pos = data.find(tail, offset, offset+end-start)
    while pos >= 0:
        pc = start + pos - offset + 12
        if pc % 4 == 0 and heads[pc]:
            cmp_, _, page, add = struct.unpack_from('<4I', data, pos-16)
            pages = ((page >> 5 & 0x7ffff) << 2) | (page >> 29 & 3)
            pages = (pages & 0xfffff) - (pages & 0x100000)
            table = ((pc-20) & ~4095) + pages*4096 + (add >> 10 & 4095)
            item = switch(data, text, table, pc, (cmp_ >> 10 & 4095)+1)
            if any(not heads[t] for t in item['targets']):
                raise ValueError(f'switch misses instruction at {pc:#x}')
            result.append(item)
        pos = data.find(tail, pos+1, offset+end-start)
    return sorted(result, key=lambda item: item['table'])


def stub_guards(data, regions, heads, path):
    """Record both BRK words as architectural effects outside each stub's listing."""
    lo, hi, off, name = regions[-1]
    if name != '__TEXT,__objc_stubs' or (hi-lo) % 32:
        raise ValueError('unexpected Objective-C stub section')
    count = (hi-lo)//32
    coverage = Coverage(regions)
    with gzip.open(path, 'xt', encoding='utf8') as out:
        header = dict(format='metal-map-v1', sha256=G13G, arch='arm64', sections=regions,
                      scope='selected', selected=count, available=count, source='architectural effects')
        print(json.dumps(header), file=out)
        for pc in range(lo, hi, 32):
            pos = off+pc-lo
            if (data[pos+20:pos+32] != bytes.fromhex('110a1fd7 200020d4 200020d4') or
                    [heads[i] for i in range(pc, pc+32, 4)] != [1]*6+[0, 0]):
                raise ValueError(f'expected BRAA and two breakpoints at end of stub {pc:#x}')
            rows = [[a, '200020d4', 'brk', '#1', a, []] for a in (pc+24, pc+28)]
            for row in rows:
                coverage.add(row)
            print(json.dumps(dict(entry=pc+24, name=f'brk_after_stub_{pc:x}', rows=rows,
                                  chunks=[[pc+24, pc+32]], code=[],
                                  error='post-stub traps, no Hex-Rays owner')), file=out)
        totals, gaps = coverage.finish()
        totals.update(functions=count, listings=0, empty_functions=0, linked_functions=0)
        print(json.dumps(dict(totals=totals, unclaimed=gaps)), file=out)
    return count*2


def index(image, original, large, output):
    data = image.read_bytes()
    if sha256(data).hexdigest() != G13G:
        raise ValueError('wrong G13G image')
    arch, regions = sections(data)
    text, auth, objc = regions
    heads = bytearray(objc[1])
    replacement, = read_map(large, G13G, 'selected')
    if replacement['entry'] != BVH or not replacement.get('code'):
        raise ValueError('missing BVH replacement')
    entries, failed = set(), []
    for record in read_map(original, G13G, 'all-functions'):
        entry = record['entry']
        if entry in entries or not record['rows']:
            raise ValueError(f'duplicate or empty listing at {entry:#x}')
        entries.add(entry)
        if not record.get('code'):
            failed.append(entry)
            if ([row[:4] for row in record['rows']] != [row[:4] for row in replacement['rows']]
                    or record['chunks'] != replacement['chunks']):
                raise ValueError('BVH retry changed instruction boundaries')
        for pc, raw, op, *_ in record['rows']:
            if pc % 4 or len(raw) != 8 or not op:
                raise ValueError(f'invalid instruction at {pc:#x}')
            heads[pc] = 1
    if failed != [BVH] or len(entries) != 9115:
        raise ValueError('unexpected original function inventory')
    tabs = tables(data, text, heads)
    pads = landing_pads(data, text)
    if any(not heads[pad] for pad in pads):
        raise ValueError('landing pad misses code')
    guards = output.with_suffix('.traps.jsonl.gz')
    traps = stub_guards(data, regions, heads, guards)
    verify(guards, image, lift=True)
    total = sum(len(t['targets']) for t in tabs)
    totals = dict(instructions=heads.count(1, text[0], text[1]), tables=len(tabs), table_bytes=4*total,
                  destinations=len({pc for t in tabs for pc in t['targets']}), landing_pads=len(pads),
                  functions=len(entries), traps=traps, auth_words=heads.count(1, auth[0], auth[1]),
                  objc_words=heads.count(1, objc[0], objc[1]))
    plan = dict(sha256=G13G, arch=arch, displaced=[], tables=tabs, padding=[], landing_pads=pads, totals=totals)
    result = build_index(image, original, large, guards, plan, output)
    with closing(sqlite3.connect(output.resolve().as_uri() + '?mode=ro', uri=True)) as db:
        missing, = db.execute('''SELECT count(*) FROM instruction i WHERE NOT EXISTS
            (SELECT 1 FROM reference r JOIN listing l ON l.id=r.listing
             WHERE r.pc=i.pc AND l.error IS NULL AND l.code!='[]')''').fetchone()
        if (missing != traps or result['effects'].get('failed') or
                db.execute('PRAGMA quick_check').fetchall() != [('ok',)]):
            raise ValueError('incomplete G13G index')
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('image', type=Path)
    parser.add_argument('original', type=Path)
    parser.add_argument('large', type=Path, help='BVH map, created with Hex-Rays when absent')
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    if not args.large.exists():
        retry(args.image, args.large)
    print(json.dumps(index(**vars(args))))
