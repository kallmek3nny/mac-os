#!/usr/bin/env python3
'''Find the functions that materialise given immediate values in a spliced Mach-O.

Why this is the right search
----------------------------
The kernel-side ABIs in this workspace are defined by numbers: selector 8 takes a 1032-byte
(0x408) structure, selector 10 rejects anything under 0x58 bytes, and so on. The user-space
half of each call site carries the same numbers as immediates, because that is how a caller
tells IOConnectCallStructMethod how big its buffer is. Searching for the immediate therefore
finds the builder of the structure, which is the code whose offsets have to match the kernel's.

IDA's auto-analysis gives us functions; this walks their instructions, collects every operand
that equals one of the requested values, and prints the function name, address and instruction.
It reports per-value hit counts so a value that matched nothing is visible rather than silent.

Usage:
  python metal-re/tools/find_immediate.py --macho D:/metalre-scratch/macho/AppleIntelICLGraphicsMTLDriver.macho \
      --value 0x408 --value 0x58 --value 8 --limit 12
'''

import argparse
import sys
from pathlib import Path

IDA_DIR = Path('C:/Users/Kentl/Downloads/ida hub/ida94')
SCRATCH = Path('D:/metalre-scratch/ida')


def _setup():
    for suffix in ('', 'idalib/python'):
        candidate = IDA_DIR / suffix if suffix else IDA_DIR
        if candidate.is_dir():
            sys.path.insert(0, str(candidate))
    import idapro  # noqa: F401
    import ida_auto
    import ida_funcs
    import ida_name
    import ida_ua
    import idaapi
    return dict(idapro=idapro, ida_auto=ida_auto, ida_funcs=ida_funcs,
                ida_name=ida_name, ida_ua=ida_ua, idaapi=idaapi)


def _inside_repo(path):
    for parent in [path] + list(path.parents):
        if (parent / '.git').exists():
            return True
    return False


def _isolate(path):
    path = path.resolve()
    if not _inside_repo(path):
        return path
    SCRATCH.mkdir(parents=True, exist_ok=True)
    target = SCRATCH / path.name
    if not target.exists() or target.stat().st_size != path.stat().st_size:
        target.write_bytes(path.read_bytes())
    return target


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.strip().splitlines()[0])
    ap.add_argument('--macho', required=True, type=Path)
    ap.add_argument('--value', action='append', type=lambda v: int(v, 0), required=True)
    ap.add_argument('--limit', type=int, default=10, help='max hits printed per value')
    args = ap.parse_args(argv)

    path = _isolate(args.macho)
    mods = _setup()
    idapro, ida_auto, ida_funcs, ida_name, ida_ua = (mods['idapro'], mods['ida_auto'],
                                                   mods['ida_funcs'], mods['ida_name'],
                                                   mods['ida_ua'])
    print(f'opening {path}', flush=True)
    idapro.open_database(str(path), True)
    import idaapi
    if not idaapi.get_input_file_path():
        raise SystemExit('IDA did not open a database')
    try:
        ida_auto.auto_wait()
        wanted = {v: [] for v in args.value}
        for index in range(ida_funcs.get_func_qty()):
            func = ida_funcs.get_func(ida_funcs.get_func_ea_by_num(index))
            if func is None:
                continue
            ea = func.start_ea
            while ea < func.end_ea:
                insn = ida_ua.insn_t()
                if ida_ua.decode_insn(insn, ea) > 0:
                    for op in insn.ops:
                        if op.type == ida_ua.o_imm and op.value in wanted:
                            wanted[op.value].append((ea, ida_name.get_name(func.start_ea) or ''))
                    ea += insn.size
                else:
                    ea += 1
        for value in args.value:
            hits = wanted[value]
            funcs = []
            for ea, name in hits:
                if name not in funcs:
                    funcs.append(name)
            print(f'\n{value:#x}: {len(hits)} sites in {len(funcs)} functions')
            for name in funcs[:args.limit]:
                first = next(ea for ea, n in hits if n == name)
                print(f'  0x{first:x}  {name}')
    finally:
        idapro.close_database()
    return 0


if __name__ == '__main__':
    sys.exit(main())
