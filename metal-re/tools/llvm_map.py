#!/usr/bin/env python3
"""Recover LLVM functions from the matching dyld starts on an isolated IDA database."""

import argparse
import gzip
from hashlib import sha256
import json
from pathlib import Path

from instruction_map import Coverage, export, sections, verify


SOURCES = {
    '25G342-x86_64h': ('032db3e2cca02a0c6c3945563fd8fa0febaefc11760ff2420bd8bb15b63f585d',
                       'ec2b6ce7413c8b10a7ae1d5a4f301b373ff3132c1081fc91d65d01c2c41ada1c'),
    '26B131-rosetta': ('3ba32cdcd95b283320ee388306f2a799e014a20d0c7cd06ed77543a51012b4d8',
                       'cbb040776749c63ff66121249615b3c149d25f5599a39831ee38685985e943fc'),
}


def source(root, build):
    image = root/build/'lowering'/'libLLVM-32023.macho'
    survey, = (root/build/'userspace-survey').glob('libLLVM.dylib-*.symbols.json')
    expected, symbols = SOURCES[build]
    raw = survey.read_bytes()
    if sha256(raw).hexdigest() != symbols or sha256(image.read_bytes()).hexdigest() != expected:
        raise ValueError('LLVM image and start survey do not match the build')
    starts = json.loads(raw)['function_starts']
    if not starts or starts != sorted(set(starts)):
        raise ValueError('invalid LLVM start list')
    return image, starts


def prefix_map(image, snapshot, output):
    """Seal only complete records in an interrupted stream as a *selected* map."""
    data = image.read_bytes()
    arch, ranges = sections(data)
    coverage = Coverage(ranges)
    with gzip.open(snapshot, 'rb') as src:
        header = json.loads(next(src))
        if (header['scope'] != 'all-functions' or header['sha256'] != sha256(data).hexdigest()
                or arch != header['arch'] or header['sections'] != list(map(list, ranges))):
            raise ValueError('snapshot and LLVM splice disagree')
        try:
            for raw in src:
                if not raw.endswith(b'\n'):
                    break
                rec = json.loads(raw)
                if 'totals' in rec:
                    raise ValueError('use the finished map directly')
                for row in rec['rows']:
                    coverage.add(row)
                coverage.counts.update(functions=1, listings=int(bool(rec.get('code'))),
                                       empty_functions=int(not rec['rows']),
                                       linked_functions=int(any(row[-1] for row in rec['rows'])))
        except EOFError:
            pass
    totals, missing = coverage.finish()
    if not 0 < totals.get('functions', 0) < header['available']:
        raise ValueError('expected a nonempty partial LLVM map')
    header.update(scope='selected', selected=totals['functions'], prefix_sha256=sha256(snapshot.read_bytes()).hexdigest())
    with gzip.open(snapshot, 'rb') as src, gzip.open(output, 'xb', compresslevel=2) as dst:
        next(src)
        dst.write(json.dumps(header).encode()+b'\n')
        for _ in range(header['selected']):
            dst.write(next(src))
        dst.write(json.dumps(dict(totals=totals, unclaimed=missing)).encode()+b'\n')
    return header['prefix_sha256']


def restore(starts, regions, report, shard, shards):
    import ida_auto
    import ida_bytes
    import ida_funcs
    import ida_idaapi
    import ida_ua
    import idautils

    lo, hi, _, name = regions[0]
    if name != '__TEXT,__text' or not lo <= starts[0] <= starts[-1] < hi:
        raise ValueError('dyld starts outside LLVM text')
    initial = set(idautils.Functions(lo, hi))
    missing = sorted(set(starts)-initial)
    # Define from high to low. Allow IDA to stop at a return or tail jump,
    # leaving in-section jump tables and alignment out of the listing.
    for ea in reversed(missing):
        owner = ida_funcs.get_func_start(ea)
        if owner != ida_idaapi.BADADDR:
            continue
        item = ida_bytes.get_item_head(ea)
        if not ida_bytes.is_code(ida_bytes.get_full_flags(item)):
            ida_bytes.del_items(ea, ida_bytes.DELIT_SIMPLE, 1)
            if not ida_ua.create_insn(ea):
                continue
        elif item != ea:
            continue
        ida_funcs.add_func(ea)
    ida_auto.auto_wait()
    # Autoanalysis may attach a jump table or a shared data island as a
    # secondary chunk. Never attribute those bytes to a recovered function.
    added, outside = [], {}
    for pc in sorted(set(missing).intersection(idautils.Functions(lo, hi))):
        invalid = [(a, b) for a, b in idautils.Chunks(pc) if not lo <= a < b <= hi]
        if invalid:
            outside[hex(pc)] = invalid
        else:
            added.append(pc)
    report.update(initial=len(initial), surveyed=len(starts), missing=len(missing), added=len(added),
                  outside_text=outside,
                  unresolved={hex(pc): hex(ida_funcs.get_func_start(pc)) for pc in sorted(set(missing)-set(added))})
    return added[shard::shards]


def recover(root, build, output, shard=0, shards=1, resume=None, prefix=None):
    if not 0 <= shard < shards:
        raise ValueError('expected a zero-based shard number')
    image, starts = source(root, build)
    report = dict(build=build, shard=shard, shards=shards, survey_sha256=SOURCES[build][1])

    def prepare(data, regions):
        if sha256(data).hexdigest() != SOURCES[build][0]:
            raise ValueError('image changed')
        return restore(starts, regions, report, shard, shards)

    if prefix:
        if resume or shards != 1:
            raise ValueError('prefix and start recovery are separate maps')
        report['prefix_sha256'] = prefix_map(image, prefix, output)
    else:
        export(image, output, recover=prepare, resume=resume)
    checked = verify(output, image, lift=True)
    if checked['effect_rows'].get('failed'):
        raise ValueError('LLVM lift failed')
    checked.update(recovery=report, map_sha256=sha256(output.read_bytes()).hexdigest())
    with output.with_suffix('.verification.json').open('x', encoding='utf8') as fp:
        json.dump(checked, fp, indent=2)
    return checked['totals']


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('root', type=Path)
    parser.add_argument('build', choices=SOURCES)
    parser.add_argument('output', type=Path)
    parser.add_argument('--shard', type=int, default=0)
    parser.add_argument('--shards', type=int, default=1)
    parser.add_argument('--resume', type=Path)
    parser.add_argument('--prefix', type=Path, help='verify a completed prefix of a frozen interrupted gzip file')
    print(json.dumps(recover(**vars(parser.parse_args()))))
