#!/usr/bin/env python3
"""Recover the split 25G83 mapped-memory method and 25G342 compiler listings on IDB copies."""

import argparse
from hashlib import sha256
import json
from pathlib import Path
import struct

from instruction_map import export, verify
from metal_coverage import read_map


IOGPU = '1c482caca0527a3c57806d0acfa6720f989ff0db21d4662c2b7acf4fc790edd1'
INTEL = '83247b8701883aeab882e21c8734f4d54f7745498573ade488827d8df29dd594'
GET_DATA, MAP = 0xfffffe000a6f9438, 0xfffffe000a6f95ac


def get_data():
    import ida_auto
    import ida_funcs
    import ida_xref
    import idautils
    import idc

    lock, unlock = 0xfffffe000a71c394, 0xfffffe000a71c3a0
    methods = {GET_DATA: 'getKernelData', MAP: 'map', lock: 'lock_kernel_mapped_memory',
               unlock: 'unlock_kernel_mapped_memory'}
    for pc, name in methods.items():
        if not idc.get_func_name(pc).endswith(f'{len(name)}{name}Ev'):
            raise ValueError(f'wrong mapped-memory symbol at {pc:#x}')
    calls = {GET_DATA+28: lock, 0xfffffe000a6f947c: unlock, 0xfffffe000a6f9594: unlock}
    for pc, target in calls.items():
        if idc.print_insn_mnem(pc) != 'BL' or idc.get_operand_value(pc, 0) != target:
            raise ValueError(f'unexpected lock call at {pc:#x}')

    # IDA marked both tail wrappers non-returning. The continuation uses the
    # same saved X19 and the epilogue restores the caller's 64-byte frame.
    for pc in (lock, unlock, GET_DATA):
        decl = 'void *getData(void *obj);' if pc == GET_DATA else 'void op(void *obj);'
        flags = idc.get_func_attr(pc, idc.FUNCATTR_FLAGS)
        if not idc.SetType(pc, decl) or not idc.set_func_attr(
                pc, idc.FUNCATTR_FLAGS, flags & ~(ida_funcs.FUNC_NORET | ida_funcs.FUNC_NORET_PENDING)):
            raise ValueError(f'cannot restore return at {pc:#x}')
    # Let the type changes settle before rejoining the two orphan chunks.
    ida_auto.auto_wait()
    parts = list(idautils.Functions(GET_DATA, MAP))
    if parts != [GET_DATA, GET_DATA+32, MAP-20]:
        raise ValueError('unexpected getKernelData fragments')
    for pc in parts[1:]:
        if not ida_funcs.del_func(pc):
            raise ValueError(f'cannot rejoin {pc:#x}')
    for pc in calls:
        ida_xref.add_cref(pc, pc+4, ida_xref.fl_F | ida_xref.XREF_USER)
    if not ida_funcs.set_func_end(GET_DATA, MAP) or list(idautils.Chunks(GET_DATA)) != [(GET_DATA, MAP)]:
        raise ValueError('failed to restore getKernelData extent')
    return [GET_DATA]


def script_targets(raw, table, other_base, count, next_table, heads):
    """Two dispatches share one table. Its last word must end at the next table."""
    if table != other_base or count != 35 or table+4*count != next_table or len(raw) != count*4:
        raise ValueError('unconfirmed ScriptFile table extent')
    targets = {table+v for v, in struct.iter_unpack('<i', raw)}
    if not targets <= heads:
        raise ValueError('ScriptFile switch misses an instruction')
    return targets


def intel():
    import ida_auto
    import ida_bytes
    import ida_frame
    import ida_funcs
    import ida_nalt
    import ida_ua
    import ida_xref
    import idautils
    import idc

    # Like the 26B131 Rosetta build, IDA extended the first 35-way dispatch
    # by seven words. Confirm both the second use and the neighbor on this build.
    script, branch = 0x7ffc0d036c22, 0x7ffc0d036f18
    info, shared, adjacent = [ida_nalt.get_switch_info(pc) for pc in
                              (branch, 0x7ffc0d03793b, 0x7ffc0d0380d6)]
    if (not all((info, shared, adjacent)) or info.ncases != 42 or
            any(i.elbase != i.jumps or i.get_jtable_element_size() != 4 for i in (info, shared))):
        raise ValueError('wrong ScriptFile dispatch')
    heads = {pc for pc in idautils.FuncItems(script) if ida_bytes.is_code(ida_bytes.get_full_flags(pc))}
    targets = script_targets(ida_bytes.get_bytes(info.jumps, 4*shared.ncases), info.jumps,
                             shared.jumps, shared.ncases, adjacent.jumps, heads)
    info.ncases = shared.ncases
    ida_nalt.set_switch_info(branch, info)
    for pc in set(idautils.CodeRefsFrom(branch, False)) - targets:
        ida_xref.del_cref(branch, pc, False)
    ida_xref.create_switch_xrefs(branch, info)

    # Five post-RBP pushes + SUB RSP,428h. IDA's initial frame exceeds 1 GiB.
    frame = 0x7ffc0d1cbcb0
    if (ida_bytes.get_bytes(frame, 20) != bytes.fromhex('554889e54157415641554154534881ec28040000') or
            not ida_frame.set_frame_size_ea(frame, 0x428+5*8, 8, 0)):
        raise ValueError('wrong compiler stack frame')
    # The caller passes the vector and its new element in RDI/RSI, then
    # writes RAX to its end slot. The callee returns that pointer in RAX.
    if not idc.SetType(0x7ffc0d149746, 'void *grow(void *buf, void *value);'):
        raise ValueError('could not type vector growth helper')

    # A 00 byte between functions swallowed the next PUSH RBP. The direct
    # call points at 55 and the callee has a separate frame and return.
    caller, callee = 0x7ffc0d209ff6, 0x7ffc0d20a0b1
    if (idc.get_operand_value(0x7ffc0d20a04b, 0) != callee or
            ida_bytes.get_bytes(callee-7, 11) != bytes.fromhex('e835e408009000554889e5') or
            not ida_funcs.set_func_end(caller, callee-2)):
        raise ValueError('wrong preceding compiler call')
    ida_bytes.del_items(callee-1, ida_bytes.DELIT_SIMPLE, 6)
    if ida_ua.create_insn(callee) != 1 or not ida_funcs.add_func(callee, 0x7ffc0d20a1f2):
        raise ValueError('could not recover compiler prologue')
    ida_auto.auto_wait()
    return [script, 0x7ffc0d1495cc, frame, caller, callee]


def recover(image, output):
    digest = sha256(image.read_bytes()).hexdigest()
    if digest not in (INTEL, IOGPU):
        raise ValueError('expected 25G83 IOGPUFamily or 25G342 GPUCompilerImpl')
    export(image, output, recover=lambda data, regions: get_data() if digest == IOGPU else intel())
    result = verify(output, image, lift=True)
    for rec in read_map(output, digest, 'selected'):
        if not rec.get('code') or not rec['rows']:
            raise ValueError(f"retry failed at {rec['entry']:#x}")
        if digest == IOGPU:
            code = '\n'.join(rec['code'])
            if ([row[0] for row in rec['rows']] != list(range(GET_DATA, MAP, 4)) or 'JUMPOUT' in code or
                    code.count('::unlock_kernel_mapped_memory(') != 2 or 'getKernelData' not in code):
                raise ValueError('incomplete mapped memory listing')
    with output.with_suffix('.verification.json').open('x', encoding='utf8') as fp:
        json.dump(result, fp, indent=2)
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('image', type=Path)
    parser.add_argument('output', type=Path)
    print(json.dumps(recover(**vars(parser.parse_args()))))
