#!/usr/bin/env python3
"""Reconcile 26B131 GPUCompilerImpl maps, signed dispatch targets and linker padding."""

import argparse
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
import re
import struct

import capstone as cs

from compiler_recovery import ARM, ROSETTA, SURVEYS, repair_rosetta
from instruction_map import database, instruction_effects, sections
from metal_coverage import implicit_effect, padding, read_map, rosetta_switch, switch


# Independently decoded fallthroughs and a jump-table target where the saved
# Rosetta database split opcodes or embedded an operand in the next item.
REPAIR = ((0x7ffb15ca21d2, 0x7ffb15ca21d5), (0x7ffb15ca2278, 0x7ffb15ca2282),
          (0x7ffb15d58c9b, 0x7ffb15d58cb0), (0x7ffb15d58ce4, 0x7ffb15d58ce8),
          (0x7ffb15eceb75, 0x7ffb15eceb88))


def table_locations(image, data, regions):
    """Extract IDA's relative table extents on the same corrected database copy."""
    with database(image, data, regions):
        import ida_auto
        import ida_nalt
        import idautils

        repair_rosetta(data, regions[0])
        ida_auto.auto_wait()
        start, end, _, _ = regions[0]
        for address, name in idautils.Names():
            if not start <= address < end or not name.startswith('jpt_'):
                continue
            branch = int(name[4:], 16)
            info = ida_nalt.get_switch_info(branch)
            if info and info.jumps == address and info.get_jtable_element_size() == 4:
                yield address, branch, info.get_jtable_size(), info.elbase


def dispatches(image, data, regions, starts_map, locations):
    text = regions[0]
    if sha256(data).hexdigest() == ARM:
        metadata = json.loads(starts_map.with_suffix('.starts.json').read_bytes())
        if len(metadata['tables']) != 254 or metadata['unconfirmed_tables']:
            raise ValueError('incomplete ARM64 table metadata')
        for item in metadata['tables']:
            decoded = switch(data, text, item['table'], item['branch'], len(item['targets']))
            if decoded != item:
                raise ValueError('saved ARM64 switch targets disagree')
            yield decoded
        return

    decoder = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_64)
    decoder.detail = True
    if locations:
        raw = locations.read_bytes()
        if sha256(raw).hexdigest() != '460dc816051772eef379e111eb74bb7b6745d34ab4c4b7f350b1b7d89eb9c167':
            raise ValueError('wrong Rosetta compiler table inventory')
        rows = json.loads(raw)['tables']
    else:
        rows = list(table_locations(image, data, regions))
    if len(rows) != 660:
        raise ValueError('incomplete Rosetta switch inventory')
    for table, branch, count, base in rows:
        if table != base:
            # Packer::writeMachO masks the index with 3. The inferred
            # extent originally covered only the two middle entries.
            if (table, branch, count, base) != (0x7ffb15f5df88, 0x7ffb15f5d899, 2, 0x7ffb15f5df84):
                raise ValueError('unexpected table base')
            yield rosetta_switch(decoder, data, text, base, branch, 4, branch-7, branch-14)
            continue
        pos = text[2] + table - text[0]
        jump = text[2] + branch - text[0]
        insn = next(decoder.disasm(data[jump:jump+15], branch, count=1), None)
        if (not insn or insn.mnemonic != 'jmp' or insn.operands[0].type != cs.x86.X86_OP_REG or
                not text[0] <= table < table + 4*count <= text[1]):
            raise ValueError(f'unexpected switch at {branch:#x}')
        values = struct.unpack_from(f'<{count}i', data, pos)
        yield dict(table=table, branch=branch, targets=[table + v for v in values])
    for table, branch, count in ((0x7ffb15f9cce0, 0x7ffb15f9cc5e, 4), (0x7ffb1605932c, 0x7ffb1605921e, 5)):
        yield rosetta_switch(decoder, data, text, table, branch, count, branch-7, branch-14)


def reconcile(image, original, survey, starts_map, fill, additional, locations=None):
    data = image.read_bytes()
    digest = sha256(data).hexdigest()
    meta = survey.read_bytes()
    if digest not in SURVEYS or sha256(meta).hexdigest() != SURVEYS[digest]:
        raise ValueError('compiler and symbol survey disagree')
    starts = set(json.loads(meta)['function_starts'])
    arch, regions = sections(data)
    start, end, off, _ = regions[0]
    tables = list(dispatches(image, data, regions, starts_map, locations))
    state = bytearray(end - start)
    # Mark heads with their length. Code 1 = instruction without a listing,
    # 2 = containing listing, 3 = statement link. 4 and 5 are non-code.
    sizes = bytearray(len(state))
    displaced, repaired, fill_runs = [], [], []
    no_listing = {}
    owners = set()
    expected = {}
    if digest == ROSETTA:
        decoder = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_64)
        for lo, hi in REPAIR:
            pos = off + lo - start
            cursor = lo
            for pc, size, mnemonic, op in decoder.disasm_lite(data[pos:pos+hi-lo], lo):
                body = data[off+pc-start:off+pc-start+size]
                row = [pc, body.hex(), mnemonic, op, pc, []]
                effects = instruction_effects(arch, row)
                if pc != cursor or effects['status'] == 'failed':
                    raise ValueError(f'non-contiguous repair at {pc:#x}')
                expected[pc] = body.hex()
                repaired.append(dict(row=row, effects=effects))
                cursor += size
            if cursor != hi:
                raise ValueError(f'partial replacement at {lo:#x}')

    def add(pc, length, evidence):
        index = pc - start
        if not 0 <= index < index + length <= len(state) or not length:
            raise ValueError(f'bad text range {pc:#x}')
        if sizes[index]:
            if sizes[index] != length:
                raise ValueError(f'inconsistent length at {pc:#x}')
            evidence = max(evidence, state[index])
        elif any(state[index:index+length]):
            raise ValueError(f'overlapping text at {pc:#x}')
        sizes[index] = length
        state[index:index+length] = bytes([evidence])*length

    for pc, body in expected.items():
        add(pc, len(body)//2, 1)
    maps = [fill, starts_map, *additional, original]
    for path in maps:
        for rec in read_map(path, digest, 'all-functions' if path == original else 'selected'):
            code = rec.get('code', [])
            entry = rec['entry']
            if code:
                owners.add(entry)
            else:
                no_listing[entry] = rec.get('error', 'empty listing')
            for pc, raw, mnemonic, _, _, lines in rec['rows']:
                if not start <= pc < end:
                    continue  # Stub coverage is checked separately in the original map.
                pos = off + pc - start
                size = len(raw)//2
                if data[pos:pos+size].hex() != raw or any(not 1 <= n <= len(code) for n in lines):
                    raise ValueError(f'invalid instruction or line reference at {pc:#x}')
                if digest == ROSETTA:
                    conflict = (raw.startswith('00') and pc + 1 in starts and size > 1)
                    wrong = any(a <= pc < z for a, z in REPAIR) and expected.get(pc) != raw
                    if conflict or wrong:
                        displaced.append(dict(address=pc, raw=raw, entry=entry, source=path.name))
                        continue
                if not mnemonic:
                    raise ValueError(f'unrepaired decode at {pc:#x}')
                add(pc, size, 3 if lines else 2 if code else 1)
    targets = set()
    for t in tables:
        i, n = t['table'] - start, len(t['targets']) * 4
        if not 0 <= i < i+n <= len(state) or any(state[i:i+n]):
            raise ValueError(f'conflicting table at {t["table"]:#x}')
        for pc in [t['branch'], *t['targets']]:
            if not start <= pc < end or not sizes[pc-start]:
                raise ValueError(f'target outside code at {pc:#x}')
        targets.update(t['targets'])
        state[i:i+n] = b'\4'*n
    for gap in re.finditer(b'\0+', state):
        lo, hi = gap.span()
        if digest != ROSETTA or not padding(decoder, data[off+lo:off+hi], start+lo):
            raise ValueError(f'unexplained bytes at {start+lo:#x}')
        fill_runs.append([start+lo, start+hi])
        state[lo:hi] = b'\5'*(hi-lo)
    unknown = sorted(pc for pc in starts if not sizes[pc-start] and state[pc-start] != 4)
    if unknown:
        raise ValueError(f'unexplained function start at {unknown[0]:#x}')
    evidence = Counter(mark for mark, size in zip(state, sizes) if size)
    counts = dict(text_bytes=len(state), instructions=sum(evidence.values()), instruction_bytes=sum(sizes),
                  linked=evidence[3], listing_only=evidence[2], no_listing=evidence[1], tables=len(tables),
                  table_bytes=state.count(4), distinct_targets=len(targets), padding_bytes=state.count(5),
                  unaccounted_bytes=state.count(0))
    return dict(sha256=digest, arch=arch, totals=counts, tables=tables, padding=fill_runs,
                inputs=[str(q) for q in maps], displaced=displaced, repaired=repaired,
                failed={hex(k): v for k,v in no_listing.items() if k not in owners})


def lookup(report, address, root=None, line_limit=20):
    """Look up an interior address without crediting a superseded decode."""
    if line_limit < 0:
        raise ValueError('line limit must be nonnegative')
    info = json.loads(report.read_bytes())
    digest = info['sha256']
    if digest not in SURVEYS:
        raise ValueError('unsupported compiler report')
    for table in info['tables']:
        delta = address - table['table']
        if 0 <= delta < len(table['targets']) * 4:
            return dict(kind='switch', branch=hex(table['branch']), table=hex(table['table']),
                        index=delta // 4, target=hex(table['targets'][delta // 4]))
    for lo, hi in info['padding']:
        if lo <= address < hi:
            return dict(kind='padding', start=hex(lo), end=hex(hi))

    removed = {(row['source'], row['entry'], row['address'], row['raw']) for row in info['displaced']}
    owners, replaced = [], []
    instruction = None
    for fix in info['repaired']:
        pc, body, *_ = fix['row']
        if pc <= address < pc + len(body) // 2:
            instruction = fix['row']
    for i, name in enumerate(info['inputs']):
        path = Path(name)
        if root is not None:
            path = root / path.parent.name / path.name
        scope = 'all-functions' if i + 1 == len(info['inputs']) else 'selected'
        for rec in read_map(path, digest, scope):
            if not any(lo <= address < hi for lo, hi in rec['chunks']):
                continue
            for row in rec['rows']:
                pc, body, mnemonic, op, head, lines = row
                if not pc <= address < pc + len(body) // 2:
                    continue
                if (path.name, rec['entry'], pc, body) in removed:
                    replaced.append(dict(source=path.name, pc=hex(pc), raw=body,
                                         instruction=(mnemonic + ' ' + op).strip()))
                    continue
                if instruction and instruction[:2] != row[:2]:
                    raise ValueError(f'conflicting boundary at {pc:#x}')
                instruction = row
                shown = lines
                if line_limit and len(lines) > line_limit:
                    # Keep the switch expression and the end of its block.
                    tail = line_limit // 2
                    shown = lines[:line_limit-tail] + lines[len(lines)-tail:]
                owners.append(dict(source=path.name, entry=hex(rec['entry']), name=rec['name'],
                                   ida_head=hex(head), error=rec.get('error'),
                                   line_count=len(lines), omitted=len(lines)-len(shown),
                                   lines={n: rec['code'][n-1] for n in shown}))
    if not instruction:
        raise ValueError(f'{address:#x} outside compiler instructions')
    pc, body, mnemonic, operands, *_ = instruction
    asm = (mnemonic + ' ' + operands).strip()
    return dict(kind='instruction', pc=hex(pc), raw=body, instruction=asm, owners=owners,
                displaced=replaced, effects=instruction_effects(info['arch'], instruction),
                architectural_effect=implicit_effect(asm))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    find = commands.add_parser('lookup')
    find.add_argument('report', type=Path)
    find.add_argument('address', type=lambda s: int(s, 0))
    find.add_argument('--root', type=Path, help='relocate input maps to this archive root')
    find.add_argument('--line-limit', type=int, default=20, help='lines per owner, 0 for all')
    merge = commands.add_parser('merge')
    for name in ('image', 'original', 'survey', 'starts_map', 'fill', 'output'):
        merge.add_argument(name, type=Path)
    merge.add_argument('--additional', action='append', type=Path, default=[])
    merge.add_argument('--locations', type=Path, help='saved Rosetta switch metadata, otherwise read the database')
    args = vars(parser.parse_args())
    if args.pop('command') == 'lookup':
        print(json.dumps(lookup(**args), indent=2))
        return
    output = args.pop('output')
    result = reconcile(**args)
    with output.open('x', encoding='utf8') as stream:
        json.dump(result, stream, indent=2)
    print(json.dumps(dict(totals=result['totals'], failed=result['failed'], displaced=len(result['displaced']))))


if __name__ == '__main__':
    main()
