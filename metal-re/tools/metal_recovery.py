#!/usr/bin/env python3
"""Recover missing 26B131 Metal functions and verify relative switch tables on a database copy."""

import argparse
import gzip
from hashlib import sha256
import json
from pathlib import Path
import struct

from instruction_map import export


ARM = '5d9ff2af3b403c60606817d851e61cdef555004ca8bd049e731f39761b571cd9'
ROSETTA = 'e583807671d749b1dc2ea9749f3d9f0bcbc488ba9e062238b4a56c06664b5ac1'
SURVEY = {
    ARM: '4032e8c8306ece80109949390dd3c31391688b85ffc991bee208097d19b09fe8',
    ROSETTA: '99b8dc5bbae396163dc32ae4fed880db42f641b54f7f11c05e3bc4815ef14a97',
}


def switch(data, text, table, branch, count):
    """Check the literal ADRP, ADD, signed load and PC-relative branch sequence."""
    start, end, offset, _ = text

    def words(ea, n):
        if not start <= ea < ea + n * 4 <= end or ea % 4:
            raise ValueError(f'invalid text span at {ea:#x}')
        return struct.unpack_from(f'<{n}I', data, offset + ea - start)

    cmp_, select, page, add, load, base, combine, br = words(branch - 28, 8)
    if not 1 <= count <= 65536:
        raise ValueError(f'invalid switch count at {branch:#x}')
    if count <= 4096:
        bound_ok = cmp_ == 0xf100021f | ((count - 1) << 10)
    else:
        # GPUCompilerImpl uses MOV X17,#limit followed by CMP X16,X17
        # when the last index is too large for the unshifted immediate.
        bound_ok = cmp_ == 0xeb11021f and words(branch - 32, 1)[0] == 0xd2800011 | ((count - 1) << 5)
    if (not bound_ok or select != 0x9a9f9210 or
            page & 0x9f00001f != 0x90000011 or add & 0xffc003ff != 0x91000231 or
            (load, base, combine, br) != (0xb8b07a30, 0x10000011, 0x8b100230, 0xd61f0200)):
        raise ValueError(f'unrecognized switch at {branch:#x}')
    displacement = ((page >> 5 & 0x7ffff) << 2) | (page >> 29 & 3)
    if displacement & 0x100000:
        displacement -= 0x200000
    address = ((branch - 20) & ~4095) + displacement * 4096 + (add >> 10 & 4095)
    if address != table:
        raise ValueError(f'switch references {address:#x}, expected {table:#x}')
    targets = [branch - 8 + (v if v < 2**31 else v - 2**32) for v in words(table, count)]
    if any(t % 4 or not start <= t < end or table <= t < table + count * 4 for t in targets):
        raise ValueError(f'invalid switch destination at {branch:#x}')
    return dict(table=table, branch=branch, targets=targets)


def restore_caller(entry, end, prototype=None):
    """Rejoin fragments split by false no-return inference, on the scratch DB only."""
    import ida_auto
    import ida_bytes
    import ida_funcs
    import ida_name
    import ida_ua
    import ida_xref
    import idautils
    import idc

    name = ida_name.get_name(entry)
    for part in reversed(list(idautils.Functions(entry, end))):
        if not ida_funcs.del_func(part):
            raise ValueError(f'could not detach fragment at {part:#x}')
    ida_bytes.del_items(entry, ida_bytes.DELIT_SIMPLE, end - entry)
    for pc in range(entry, end, 4):
        if not ida_bytes.is_code(ida_bytes.get_full_flags(pc)):
            ida_ua.create_insn(pc)
    if not ida_funcs.add_func(entry, end):
        raise ValueError(f'could not restore function at {entry:#x}')
    if name:
        ida_name.set_name(entry, name, ida_name.SN_NOWARN)
    ida_auto.auto_wait()
    if prototype and not idc.SetType(entry, prototype):
        raise ValueError(f'could not restore prototype at {entry:#x}')
    for pc in idautils.FuncItems(entry):
        if idc.print_insn_mnem(pc) == 'BL' and idc.get_operand_value(pc, 0) in (0x19405fb7c, 0x1940b5588):
            ida_xref.add_cref(pc, pc + 4, ida_xref.fl_F | ida_xref.XREF_USER)
    flags = idc.get_func_attr(entry, idc.FUNCATTR_FLAGS)
    idc.set_func_attr(entry, idc.FUNCATTR_FLAGS, flags & ~(ida_funcs.FUNC_NORET | ida_funcs.FUNC_NORET_PENDING))


def recover(image, previous, symbols, output):
    with gzip.open(previous, 'rt', encoding='utf8') as stream:
        header = json.loads(next(stream))
        if header['scope'] != 'all-functions' or header['sha256'] not in (ARM, ROSETTA):
            raise ValueError('expected a whole 26B131 Metal framework map')
        entries = set()
        for line in stream:
            record = json.loads(line)
            if 'entry' in record:
                entries.add(record['entry'])
        if len(entries) != header['available'] or 'unclaimed' not in record:
            raise ValueError('incomplete input')
    gaps = record['unclaimed']
    raw = symbols.read_bytes()
    if sha256(raw).hexdigest() != SURVEY[header['sha256']]:
        raise ValueError('wrong function-start survey for this image')
    survey = json.loads(raw)
    starts = sorted(set(survey['function_starts']))
    names = {ea: name for name, ea in survey['symbols']}
    arm = header['sha256'] == ARM
    report = dict(image=header['sha256'], tables=[], added=[], extended=[], unresolved=[], shared=[])

    def prepare(data, regions):
        import ida_auto
        import ida_bytes
        import ida_funcs
        import ida_name
        import ida_nalt
        import ida_ua
        import idc

        if (sha256(data).hexdigest() != header['sha256'] or not starts or
                not regions[0][0] <= starts[0] <= starts[-1] < regions[0][1]):
            raise ValueError('wrong image or function-start survey')
        text, targets = regions[0], set()
        gap_by_start = {a: z for a, z, _, _ in gaps}
        for i, ea in enumerate(starts):
            if ea in entries:
                continue
            gap_end = next((z for a, z, _, _ in gaps if a <= ea < z), None)
            if gap_end is None:
                report['shared'].append(ea)
                continue
            limit = min(gap_end, starts[i + 1] if i + 1 < len(starts) else text[1])
            name = ida_name.get_name(ea)
            if arm and name.startswith('jpt_'):
                branch = int(name[4:], 16)
                info = ida_nalt.get_switch_info(branch)
                if not info or info.jumps != ea or info.get_jtable_element_size() != 4:
                    raise ValueError(f'unconfirmed table at {ea:#x}')
                table = switch(data, text, ea, branch, info.get_jtable_size())
                if ea + len(table['targets']) * 4 != limit:
                    raise ValueError(f'table boundary mismatch at {ea:#x}')
                report['tables'].append(table)
                continue
            if not names.get(ea):
                report['unresolved'].append(ea)
                continue
            # A matching symbol, LC_FUNCTION_STARTS entry and unowned range
            # are required before clearing stale data definitions.
            if not ida_bytes.is_code(ida_bytes.get_full_flags(ea)):
                ida_bytes.del_items(ea, ida_bytes.DELIT_SIMPLE, limit - ea)
                ida_ua.create_insn(ea)
            if ida_funcs.get_func_start(ea) != ea:
                ida_funcs.add_func(ea, limit)
                ida_auto.plan_and_wait(ea, limit)
            if ida_funcs.get_func_start(ea) != ea:
                report['unresolved'].append(ea)
                continue
            targets.add(ea)
            report['added'].append([ea, names[ea]])

        if arm:
            # Both calls feed W0 tests or argument moves immediately after BL.
            # Fix the inferred noreturn prototypes in the temporary database.
            for helper, proto in ((0x19405fb7c, 'int isInternalBuild(void);'),
                                  (0x1940b5588, 'int llvmVersionForDevice(void *device);')):
                restore_caller(helper, starts[starts.index(helper) + 1], proto)
                targets.add(helper)
            for begin, end in gap_by_start.items():
                bl = ida_bytes.get_dword(begin - 4)
                if bl >> 26 != 0x25:
                    continue
                delta = bl & 0x3ffffff
                dest = begin - 4 + (delta - (1 << 26) if delta >> 25 else delta) * 4
                if dest not in (0x19405fb7c, 0x1940b5588):
                    continue
                owner = ida_funcs.get_func_start(begin - 4)
                if owner not in entries or owner not in starts or any(begin <= x < end for x in starts):
                    raise ValueError(f'ambiguous fallthrough at {begin:#x}')
                restore_caller(owner, starts[starts.index(owner) + 1])
                targets.add(owner)
                report['extended'].append([owner, begin, end, dest])
        else:
            # The final CALL has zero displacement. Its destination is the
            # adjacent named length-error routine, not a call/pop idiom.
            caller, throw = 0x7ff817758fb8, 0x7ff817759080
            off = text[2] + throw - text[0]
            if (data[off - 5:off] != b'\xe8\0\0\0\0' or
                    '__throw_length_error' not in names.get(throw, '') or
                    not idc.SetType(throw, 'void __noreturn throwLengthError(void);')):
                raise ValueError('unconfirmed adjacent vector length-error call')
            flags = idc.get_func_attr(throw, idc.FUNCATTR_FLAGS)
            idc.set_func_attr(throw, idc.FUNCATTR_FLAGS, flags | ida_funcs.FUNC_NORET)
            targets.add(caller)
            report['retyped_call'] = dict(entry=caller, call=throw - 5, target=throw)
        ida_auto.auto_wait()
        return sorted(targets)

    result = export(image, output, recover=prepare)
    report['totals'] = result['totals']
    with output.with_suffix('.recovery.json').open('x', encoding='utf8') as stream:
        json.dump(report, stream, indent=2)
    return dict(counts={k: len(v) for k, v in report.items() if isinstance(v, list)},
                table_bytes=sum(len(t['targets']) * 4 for t in report['tables']), totals=result['totals'])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ('image', 'previous', 'symbols', 'output'):
        parser.add_argument(arg, type=Path)
    print(json.dumps(recover(**vars(parser.parse_args()))))
