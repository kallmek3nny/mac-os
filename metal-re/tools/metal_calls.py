#!/usr/bin/env python3
"""Resolve direct ARM64 transfers in a verified Metal index using the matching dyld cache."""

import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from contextlib import closing
from hashlib import sha256
import json
from pathlib import Path
import sqlite3
import struct

from agx_recovery import G13G, IOGPU
from metal_coverage import read_map
from metal_recovery import ARM


IMAGES = {
    ARM: ('Metal', '4309245A-A57C-32FE-A6F9-54918647F25D'),
    IOGPU: ('IOGPU', '6FFD96F3-6ACD-3246-8BC4-2B4CAD23D86D'),
    G13G: ('AGXMetal13_3', '0A57038E-467A-3697-94C2-0220A1C4AE8D'),
}


def signed(n, bits):
    sign = 1 << (bits-1)
    return (n ^ sign) - sign


def transfer(pc, raw):
    """Decode the signed displacement of B/BL relative to this instruction."""
    word, = struct.unpack('<I', raw)
    if word & 0x7c000000 != 0x14000000:
        raise ValueError(f'expected direct branch at {pc:#x}')
    return pc + 4 * signed(word & 0x3ffffff, 26)


def stub(pc, raw):
    """Recognize both four-instruction stub forms in the 26B131 ARM64 cache."""
    page, add, op, last = struct.unpack('<4I', raw)
    delta = signed(((page >> 5 & 0x7ffff) << 2) | (page >> 29 & 3), 21)
    addr = (pc & ~4095) + delta * 4096 + ((add >> 10) & 4095)
    pair = page & 0x9f00001f, add & 0xffc003ff
    if (pair == (0x90000001, 0x91000021) and op >> 26 == 5 and last == 0xd4200020):
        return dict(kind='selector', address=addr, target=transfer(pc+8, raw[8:12]))
    if pair == (0x90000011, 0x91000231) and (op, last) == (0xf9400230, 0xd71f0a11):
        return dict(kind='import', address=addr)
    raise ValueError(f'unrecognized stub at {pc:#x}')


def platform_resolver(cache, image, target):
    """Keep the resolver distinct from the dynamically selected implementation."""
    if target not in (0x18555b4b8, 0x18555b4c4):
        return None
    data = cache.read(target, 12)
    page, load, branch = struct.unpack('<3I', data)
    if page & 0x9f00001f != 0x90000010 or load & 0xffc003ff != 0xf9400210 or branch != 0xd61f0a1f:
        raise ValueError('unexpected platform resolver thunk')
    delta = signed(((page >> 5 & 0x7ffff) << 2) | (page >> 29 & 3), 21)
    slot = (target & ~4095) + delta * 4096 + (load >> 10 & 4095) * 8
    trampoline = image.pointer_at(slot)
    body = cache.read(trampoline, 108)
    if body[-4:] != data[-4:] or body[47] >> 2 != 0x25:
        raise ValueError('unexpected platform resolver')
    return dict(thunk=data.hex(), slot=slot, trampoline=trampoline, bytes=body.hex(),
                resolver=transfer(trampoline+44, body[44:48]))


def external_sites(db, start, end):
    sql = "SELECT pc, raw, asm FROM instruction WHERE asm LIKE 'b #0x%' OR asm LIKE 'bl #0x%'"
    sites = defaultdict(list)
    for pc, raw, asm in db.execute(sql):
        target = transfer(pc, raw)
        if target != int(asm.partition('#')[2], 16):
            raise ValueError(f'disassembly mismatch at {pc:#x}')
        if start <= target < end:
            if not db.execute('SELECT 1 FROM instruction WHERE pc=?', (target,)).fetchone():
                raise ValueError(f'local branch misses an instruction at {pc:#x}')
        else:
            sites[target].append(pc)
    return sites


def resolve(cache, summary, sites):
    name, uuid = IMAGES[summary['sha256']]
    image = cache.image(name)
    text = next(s for s in image.sections if s.name == '__text')
    start, end, _, _ = summary['sections'][0]
    if image.uuid != uuid or (text.addr, text.size) != (start, end-start):
        raise ValueError('cache and instruction index disagree')
    images = sorted(cache.images(), key=lambda i: i.base)
    bases = [i.base for i in images]
    pending = defaultdict(list)
    entries = []
    for pc, uses in sorted(sites.items()):
        raw = cache.read(pc, 16)
        item = stub(pc, raw)
        item.update(stub=pc, bytes=raw.hex(), sites=uses)
        for site in uses:
            if transfer(site, cache.read(site, 4)) != pc:
                raise ValueError(f'branch differs from cache at {site:#x}')
        if item['kind'] == 'selector':
            item['selector'] = cache.cstring(item['address'])
            if not item['selector']:
                raise ValueError('empty Objective-C selector')
        else:
            item['target'] = image.pointer_at(item['address'])
            if not item['target']:
                raise ValueError(f'empty import at {pc:#x}')
            route = platform_resolver(cache, image, item['target'])
            if route:
                item.update(kind='resolver', route=route)
        dest = item.get('route', {}).get('resolver', item['target'])
        index = bisect_right(bases, dest)-1
        if index < 0 or not images[index].in_image(dest):
            raise ValueError(f'unknown target owner at {dest:#x}')
        pending[images[index]].append((dest, item))
        entries.append(item)
    for owner, group in pending.items():
        names = defaultdict(set)
        for label, addr in owner.symbols():
            names[addr].add(label)
        for dest, item in group:
            item.update(owner=owner.path, owner_uuid=owner.uuid, symbols=sorted(names[dest]))
            if item['kind'] == 'selector' and '_objc_msgSend' not in names[dest]:
                raise ValueError(f'unknown selector destination at {dest:#x}')
    return dict(sha256=summary['sha256'], uuid=uuid, image=image.path, entries=entries,
                text_sha256=sha256(cache.read(start, end-start)).hexdigest())


def append_listings(db, path, digest):
    """Attach verified alternative listings without modifying baseline rows."""
    count = 0
    for record in read_map(path, digest, 'selected'):
        code = record.get('code')
        if not code or 'error' in record or not record['rows']:
            raise ValueError(f'incomplete replacement in {path}')
        key = db.execute('INSERT INTO listing VALUES(NULL,?,?,?,?,NULL)',
                         (path.name, record['entry'], record['name'], json.dumps(code))).lastrowid
        for pc, raw, mnemonic, operands, head, lines in record['rows']:
            baseline = db.execute('SELECT raw, asm FROM instruction WHERE pc=?', (pc,)).fetchone()
            if (baseline != (bytes.fromhex(raw), (mnemonic + ' ' + operands).strip()) or
                    any(not 1 <= n <= len(code) for n in lines)):
                raise ValueError(f'changed instruction or invalid line at {pc:#x}')
            db.execute('INSERT INTO reference VALUES(?,?,?,?)', (pc, key, head, json.dumps(lines)))
        count += 1
    return count


def enrich(index, output, extra, cache_dir=None, evidence=None):
    with closing(sqlite3.connect(index.resolve().as_uri() + '?mode=ro', uri=True)) as src:
        summary = json.loads(src.execute('SELECT result FROM summary').fetchone()[0])
        digest = summary['sha256']
        start, end, _, _ = summary['sections'][0]
        sites = external_sites(src, start, end)
        if cache_dir:
            from dyldcache import CacheSet
            cache = CacheSet(cache_dir, 'dyld_shared_cache_arm64e')
            try:
                report = resolve(cache, summary, sites)
            finally:
                cache.close()
        else:
            report = json.loads(evidence.read_bytes())
        if (report['sha256'] != digest or report['uuid'] != IMAGES[digest][1] or
                len(report['entries']) != len(sites) or {r['stub']: r['sites'] for r in report['entries']} != sites):
            raise ValueError('wrong external call inventory')
        for item in report['entries']:
            decoded = stub(item['stub'], bytes.fromhex(item['bytes']))
            if (item['address'] != decoded['address'] or
                    (decoded['kind'] == 'selector' and decoded['target'] != item['target'])):
                raise ValueError('stub bytes disagree with call inventory')
        output.touch(exist_ok=False)
        with closing(sqlite3.connect(output)) as db:
            src.backup(db)
            with db:
                db.execute('CREATE TABLE stub(target INTEGER PRIMARY KEY, detail TEXT)')
                db.execute('CREATE TABLE callsite(pc INTEGER PRIMARY KEY, target INTEGER)')
                for item in report['entries']:
                    detail = {k: v for k, v in item.items() if k != 'sites'}
                    db.execute('INSERT INTO stub VALUES(?, ?)', (item['stub'], json.dumps(detail)))
                    db.executemany('INSERT INTO callsite VALUES(?, ?)', ((pc, item['stub']) for pc in item['sites']))
                summary['additional_listings'] = sum(append_listings(db, path, digest) for path in extra)
                summary['external_sites'] = sum(map(len, sites.values()))
                summary['external_stubs'] = Counter(t['kind'] for t in report['entries'])
                summary['unnamed_stubs'] = sum(not t['symbols'] for t in report['entries'])
                linked, = db.execute("SELECT count(DISTINCT pc) FROM reference WHERE lines != '[]'").fetchone()
                summary.update(linked=linked, unlinked=summary['instructions']-linked)
                db.execute('UPDATE summary SET result=?', (json.dumps(summary),))
            if db.execute('PRAGMA quick_check').fetchall() != [('ok',)]:
                raise ValueError('index integrity check failed')
    if cache_dir:
        with output.with_suffix('.calls.json').open('x', encoding='utf8') as fp:
            json.dump(report, fp, separators=(',', ':'))
    return summary


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('index', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('--extra', type=Path, action='append', default=[])
    source = parser.add_mutually_exclusive_group(required=True)
    source.add_argument('--cache-dir', type=Path)
    source.add_argument('--evidence', type=Path)
    print(json.dumps(enrich(**vars(parser.parse_args()))))
