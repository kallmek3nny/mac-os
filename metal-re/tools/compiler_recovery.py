#!/usr/bin/env python3
"""Recover oversized and misidentified 26B131 GPUCompilerImpl functions in a scratch database."""

import argparse
from bisect import bisect_right
from collections import defaultdict
from hashlib import sha256
import json
from pathlib import Path
import re
import struct

from instruction_map import export, verify
from metal_coverage import read_map, rosetta_switch, switch


ARM = '476985b28e46167f23ca52b3c12dab7d5d3ac9ebf94d24bd4df0a865389ac399'
ROSETTA = 'de0ff7cbf9c4788cc82eb424e7e9fdc71be3421047cc4ea3b23ad429e85c94fd'
SURVEYS = {
    ARM: 'c55acf354136cce136e854a8f131240de1cdc0783513350382724489a58e1662',
    ROSETTA: '0345233025fdfdf16fe1d95d149cfaf030932bb38abbd538d531c3b574625bb1',
}


def repair_rosetta(data, text):
    import ida_auto
    import ida_bytes
    import ida_funcs
    import ida_nalt
    import ida_ua
    import ida_xref
    import idautils
    import idc

    def read(pc, size):
        pos = text[2] + pc - text[0]
        return data[pos:pos + size]

    # Resolve the stub slots through the 26B131 Rosetta shared cache.
    # 0x7ffb400f3e18 -> libsystem_c _abort. 0x7ffb400f3d78 -> ___stack_chk_fail.
    abort, stack, wrapper = 0x7ffb1697323a, 0x7ffb16973222, 0x7ffb15ad4c88
    if read(wrapper, 9) != b'\x55\x48\x89\xe5\xe8' + struct.pack('<i', abort - wrapper - 9):
        raise ValueError('unexpected abort wrapper')
    for pc in (abort, stack, wrapper):
        if not idc.SetType(pc, 'void __noreturn fail(void);'):
            raise ValueError(f'could not set callee type at {pc:#x}')
        flags = idc.get_func_attr(pc, idc.FUNCATTR_FLAGS)
        idc.set_func_attr(pc, idc.FUNCATTR_FLAGS, flags | ida_funcs.FUNC_NORET)
    ida_auto.auto_wait()

    # IDA skipped 4C 09 and took F0 (the OR ModR/M) as a LOCK prefix.
    pc = 0x7ffb15ca2278
    if read(pc, 10) != bytes.fromhex('4c09f0 83bda8feffff01'):
        raise ValueError('unexpected OR/CMP bytes')
    ida_bytes.del_items(pc, ida_bytes.DELIT_SIMPLE, 10)
    if ida_ua.create_insn(pc) != 3 or ida_ua.create_insn(pc + 3) != 7:
        raise ValueError('OR/CMP boundary repair failed')

    # ScriptFile::create has two dispatches referring to the same table.
    # The first analysis extended its count seven entries into the next.
    branch, other, following = 0x7ffb15d41338, 0x7ffb15d41d5b, 0x7ffb15d424f6
    info, shared, adjacent = [ida_nalt.get_switch_info(x) for x in (branch, other, following)]
    if (not all((info, shared, adjacent)) or info.jumps != shared.jumps or
            info.elbase != info.jumps or info.get_jtable_element_size() != 4 or
            info.jumps + 4 * shared.ncases != adjacent.jumps or shared.ncases != 35):
        raise ValueError('unconfirmed shared ScriptFile dispatch')
    targets = {info.jumps + v for v, in struct.iter_unpack('<i', read(info.jumps, shared.ncases * 4))}
    if any(ida_bytes.get_item_head(t) != t or not ida_bytes.is_code(ida_bytes.get_full_flags(t))
           for t in targets):
        raise ValueError('unresolved switch destination')
    info.ncases = shared.ncases
    ida_nalt.set_switch_info(branch, info)
    for dest in set(idautils.CodeRefsFrom(branch, False)) - targets:
        ida_xref.del_cref(branch, dest, False)
    ida_xref.create_switch_xrefs(branch, info)
    return {wrapper, 0x7ffb15d41042}


def add_starts(data, text, starts, absent, report, arm):
    """Restore function starts from the unspliced cache. Keep embedded tables separate."""
    import ida_auto
    import ida_bytes
    import ida_funcs
    import ida_name
    import ida_nalt
    import ida_ua
    import idautils

    targets = set()
    for start, stop in zip(starts, starts[1:] + [text[1]]):
        if start not in absent:
            continue
        name = ida_name.get_name(start)
        if arm and name.startswith('jpt_'):
            branch = int(name[4:], 16)
            info = ida_nalt.get_switch_info(branch)
            if not info or info.jumps != start or info.get_jtable_element_size() != 4 or info.elbase != branch - 8:
                raise ValueError(f'unconfirmed jump table {start:#x}')
            count = info.get_jtable_size()
            if start + 4 * count != stop:
                raise ValueError(f'jump table exceeds its start interval at {start:#x}')
            try:
                tab = switch(data, text, start, branch, count)
            except ValueError as exc:
                report['unconfirmed_tables'].append([start, branch, count, str(exc)])
            else:
                report['tables'].append(tab)
            continue
        owner = ida_funcs.get_func_start(start)
        if owner == start:
            targets.add(start)
            continue
        if owner != (1 << 64) - 1:
            report['shared'].append([start, owner])
            continue
        # Bound the candidate by both the next recorded start and any
        # independently owned code that auto-analysis found inside it.
        stop = min([stop] + [x for x in idautils.Functions(start, stop) if x > start])
        first = ida_bytes.get_item_head(start)
        if first < start and ida_bytes.is_code(ida_bytes.get_full_flags(first)):
            report['unresolved'].append(start)
            continue
        if arm and stop - start <= 12:
            # These short thunks often share an IDA data item with their
            # neighbors. Decode the entire interval through the tail branch.
            ida_bytes.del_items(start, ida_bytes.DELIT_SIMPLE, stop - start)
            for pc in range(start, stop, 4):
                ida_ua.create_insn(pc)
        elif not ida_bytes.is_code(ida_bytes.get_full_flags(start)):
            ida_bytes.del_items(first, ida_bytes.DELIT_SIMPLE, start - first + 1)
            ida_ua.create_insn(start)
        if not ida_funcs.add_func(start, stop) and ida_funcs.get_func_start(start) != start:
            report['unresolved'].append(start)
            continue
        targets.add(start)
    ida_auto.auto_wait()
    for pc in sorted(targets):
        if ida_funcs.get_func_start(pc) != pc:
            report['unresolved'].append(pc)
            targets.remove(pc)
    return targets


def arm_gaps(text, starts, previous, added):
    """Find uncovered words after the original, new entries and verified tables."""
    start, end, _, _ = text
    if start % 4 or end % 4:
        raise ValueError('unaligned text')
    marks = bytearray((end - start) // 4)
    for path, scope in [(previous, 'all-functions'), (added, 'selected')]:
        for record in read_map(path, ARM, scope):
            for pc, raw, mnemonic, *_ in record['rows']:
                if not start <= pc < end or pc % 4 or len(raw) != 8 or not mnemonic:
                    raise ValueError(f'invalid ARM64 word at {pc:#x}')
                marks[(pc - start) // 4] = 1
    report = json.loads(added.with_suffix('.starts.json').read_bytes())
    if report['unconfirmed_tables'] or report['unresolved']:
        raise ValueError('incomplete start recovery')
    for table in report['tables']:
        i = (table['table'] - start) // 4
        n = len(table['targets'])
        if (not 0 <= i < i+n <= len(marks) or any(marks[i:i+n]) or
                any(t % 4 or not start <= t < end or marks[(t-start)//4] != 1 for t in table['targets'])):
            raise ValueError('table overlaps code or has an unconfirmed target')
        marks[i:i+n] = b'\2' * n
    groups = defaultdict(list)
    for gap in re.finditer(b'\0+', marks):
        lo, hi = start + 4*gap.start(), start + 4*gap.end()
        i = bisect_right(starts, lo)
        if not 0 < i < len(starts) or hi > starts[i]:
            raise ValueError(f'unbounded gap at {lo:#x}')
        groups[starts[i-1], starts[i]].append((lo, hi))
    return groups


def restore_arm_ranges(groups):
    import ida_auto
    import ida_bytes
    import ida_funcs
    import ida_ua
    import ida_xref
    import idautils
    import idc

    for (entry, end), spans in groups.items():
        for lo, hi in spans:
            if idc.print_insn_mnem(lo-4) == 'BL':
                dest = idc.get_operand_value(lo-4, 0)
                flags = idc.get_func_attr(dest, idc.FUNCATTR_FLAGS)
                idc.set_func_attr(dest, idc.FUNCATTR_FLAGS,
                                  flags & ~(ida_funcs.FUNC_NORET | ida_funcs.FUNC_NORET_PENDING))
                ida_xref.add_cref(lo-4, lo, ida_xref.fl_F | ida_xref.XREF_USER)
            elif lo != entry + 4:
                raise ValueError(f'unknown predecessor at {lo:#x}')
            ida_bytes.del_items(lo, ida_bytes.DELIT_SIMPLE, hi-lo)
            for pc in range(lo, hi, 4):
                ida_ua.create_insn(pc)
        if ida_funcs.get_func_start(entry) != entry:
            for fragment in list(idautils.Functions(entry, end)):
                if entry < fragment < end:
                    ida_funcs.del_func(fragment)
            for pc in range(entry, end, 4):
                if not ida_bytes.is_code(ida_bytes.get_full_flags(pc)):
                    ida_bytes.del_items(pc, ida_bytes.DELIT_SIMPLE, 4)
                    ida_ua.create_insn(pc)
            if not ida_funcs.add_func(entry, end):
                raise ValueError(f'failed to recover {entry:#x}')
        elif ida_funcs.get_func_start(end-4) != entry:
            if not ida_funcs.set_func_end(entry, end):
                raise ValueError(f'failed to extend {entry:#x}')
    ida_auto.auto_wait()
    return {entry for entry, _ in groups}


def restore_rosetta_ranges(data, text, report):
    """Repair misaligned decodes and missing switch arms without modifying input bytes."""
    import capstone as cs
    import ida_auto
    import ida_bytes
    import ida_funcs
    import ida_nalt
    import ida_ua
    import ida_xref
    import idc

    decoder = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_64)
    decoder.detail = True
    # Re-enter at a branch target or the instruction immediately after
    # a known predecessor. Require exact agreement at the far boundary.
    for lo, end in ((0x7ffb15ca21d2, 0x7ffb15ca21d5), (0x7ffb15ca2278, 0x7ffb15ca2282),
                    (0x7ffb15d58c9b, 0x7ffb15d58cb0), (0x7ffb15d58ce4, 0x7ffb15d58ce8),
                    (0x7ffb15eceb75, 0x7ffb15eceb88)):
        pos = text[2] + lo - text[0]
        ida_bytes.del_items(lo, ida_bytes.DELIT_SIMPLE, end - lo)
        cursor = lo
        for pc, size, _, _ in decoder.disasm_lite(data[pos:pos+end-lo], lo):
            if pc != cursor or ida_ua.create_insn(pc) != size:
                raise ValueError(f'inconsistent Rosetta instruction at {pc:#x}')
            cursor += size
        if cursor != end:
            raise ValueError(f'incomplete Rosetta fragment at {lo:#x}')
    targets = {0x7ffb15d54314, 0x7ffb15ecd044}
    for entry, branch, table, count, end in (
            (0x7ffb15f9cc30, 0x7ffb15f9cc5e, 0x7ffb15f9cce0, 4, 0x7ffb15f9ccde),
            (0x7ffb16058f78, 0x7ffb1605921e, 0x7ffb1605932c, 5, 0x7ffb160592b4)):
        record = rosetta_switch(decoder, data, text, table, branch, count, branch-7, branch-14)
        if any(not entry <= dest < end for dest in record['targets']):
            raise ValueError('dispatch leaves recorded function')
        report['tables'].append(record)
        # Use the same signed, scaled relative-table encoding as ScriptFile.
        info = ida_nalt.get_switch_info(0x7ffb15d41338)
        info.jumps = table
        info.set_elbase(table)
        info.ncases = count
        info.startea = branch-7
        info.defjump = (1 << 64) - 1
        info.flags |= ida_nalt.SWI_USER
        ida_nalt.set_switch_info(branch, info)
        ida_xref.create_switch_xrefs(branch, info)
        ida_funcs.set_func_end(entry, end)
        ida_auto.auto_wait()
        for dest in record['targets']:
            ida_xref.add_cref(branch, dest, ida_xref.fl_JN | ida_xref.XREF_USER)
        flags = idc.get_func_attr(entry, idc.FUNCATTR_FLAGS)
        idc.set_func_attr(entry, idc.FUNCATTR_FLAGS,
                          flags & ~(ida_funcs.FUNC_NORET | ida_funcs.FUNC_NORET_PENDING | ida_funcs.FUNC_THUNK))
        targets.add(entry)
    return targets


def recover(image, previous, output, large=False, entry=None, survey=None, fill=None):
    digest = sha256(image.read_bytes()).hexdigest()
    if digest not in (ARM, ROSETTA):
        raise ValueError('expected a 26B131 GPUCompilerImpl splice')
    if fill and not survey:
        raise ValueError('gap recovery requires the compiler survey and start map')
    candidates = {}
    entries = set()
    scope = 'selected' if large and entry and entry == 0x7ffb15e4ee85 else 'all-functions'
    for record in read_map(previous, digest, scope):
        entries.add(record['entry'])
        if 'error' in record:
            candidates[record['entry']] = sum(end - start for start, end in record['chunks'])
    selected = {pc for pc, size in candidates.items() if (size > 65536) == large}
    if entry is not None:
        selected &= {entry}
    report = dict(tables=[], unconfirmed_tables=[], shared=[], unresolved=[])
    if survey:
        raw = survey.read_bytes()
        if sha256(raw).hexdigest() != SURVEYS[digest] or entry or large:
            raise ValueError('use the matching compiler survey alone for missing starts')
        starts = sorted(set(json.loads(raw)['function_starts']))
    elif not selected:
        raise ValueError('no matching failed functions')

    groups = {}

    def prepare(data, regions):
        import ida_hexrays as hx
        import ida_auto

        if digest == ROSETTA:
            extra = repair_rosetta(data, regions[0])
            if fill or large:
                restored = restore_rosetta_ranges(data, regions[0], report)
                if fill:
                    ida_auto.auto_wait()
                    return restored
            if not large and entry is None:
                selected.update(extra)
        if survey:
            if not regions[0][0] <= starts[0] <= starts[-1] < regions[0][1]:
                raise ValueError('invalid compiler survey addresses')
            if fill:
                groups.update(arm_gaps(regions[0], starts, previous, fill))
                return restore_arm_ranges(groups)
            return add_starts(data, regions[0], starts, set(starts) - entries, report, digest == ARM)
        if large and not hx.change_hexrays_config('MAX_FUNCSIZE = 512'):
            raise ValueError('could not raise Hex-Rays function size limit')
        ida_auto.auto_wait()
        return selected

    export(image, output, recover=prepare)
    checked = verify(output, image, lift=True)
    checked['failures'] = {hex(rec['entry']): rec['error'] for rec in read_map(output, digest, 'selected')
                           if 'error' in rec}
    if fill and digest == ARM:
        missing = {a for spans in groups.values() for lo, hi in spans for a in range(lo, hi, 4)}
        checked['gap_instructions'] = len(missing)
        for record in read_map(output, digest, 'selected'):
            missing.difference_update(r[0] for r in record['rows'] if r[2])
        if missing:
            raise ValueError(f'unrecovered instruction at {min(missing):#x}')
    elif fill:
        with output.with_suffix('.dispatch.json').open('x', encoding='utf8') as stream:
            json.dump(report['tables'], stream, indent=2)
    elif survey:
        checked['starts'] = len(starts)
        checked['absent'] = len(set(starts) - entries)
        checked['disposition'] = {k: len(v) for k, v in report.items()}
        with output.with_suffix('.starts.json').open('x', encoding='utf8') as stream:
            json.dump(report, stream, indent=2)
    with output.with_suffix('.verification.json').open('x', encoding='utf8') as stream:
        json.dump(checked, stream, indent=2)
    return checked


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ('image', 'previous', 'output'):
        parser.add_argument(arg, type=Path)
    parser.add_argument('--large', action='store_true', help='retry the functions larger than 64 KiB')
    parser.add_argument('--entry', type=lambda s: int(s, 0))
    parser.add_argument('--survey', type=Path, help='restore missing LC_FUNCTION_STARTS from this symbols JSON')
    parser.add_argument('--fill', type=Path, help='recover gaps after this ARM64 start map')
    print(json.dumps(recover(**vars(parser.parse_args()))))
