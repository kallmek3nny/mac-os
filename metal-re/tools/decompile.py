#!/usr/bin/env python3
'''Decompile named functions out of a spliced Mach-O with IDA's Hex-Rays decompiler.

This is the code-level half of the workspace: tools/dump_all.py and tools/kext_abi.py
recover interfaces, and this recovers bodies. It drives IDA headless through idalib
(the Python bindings shipped in the IDA install), so nothing opens a GUI.

Usage:
  python metal-re/tools/decompile.py --macho D:/metalre-scratch/macho/IOGPUFamily.macho \
      --match new_command_queue --match submit_command --out metal-re/docs/decompiled-iogpu.md

Every requested symbol that is not found is reported by name; a report that silently
decompiled nothing is indistinguishable from one that worked.
'''

import argparse
import sys
from pathlib import Path

IDA_DIR = Path('C:/Users/Kentl/Downloads/ida hub/ida94')
SCRATCH = Path('D:/metalre-scratch/ida')


def _inside_repo(path):
    '''True when path sits under a git working tree, where IDA must not drop a database.'''
    for parent in [path] + list(path.parents):
        if (parent / '.git').exists():
            return True
    return False


def _isolate(path):
    '''Copy the input into the scratch directory if it lives inside the repo.

    IDA writes <input>.i64 (and .id0/.id1/.nam) next to whatever it opens, which would put
    build products into the checkout. Keeping every database in D:/metalre-scratch/ida means
    the repo only ever gains files somebody wrote on purpose.
    '''
    path = path.resolve()
    if not _inside_repo(path):
        return path
    SCRATCH.mkdir(parents=True, exist_ok=True)
    target = SCRATCH / path.name
    if not target.exists() or target.stat().st_size != path.stat().st_size:
        target.write_bytes(path.read_bytes())
        print(f'copied {path} -> {target} so IDA does not write into the repo', flush=True)
    return target


def _setup():
    if IDA_DIR.is_dir():
        sys.path.insert(0, str(IDA_DIR))
        sys.path.insert(0, str(IDA_DIR / 'idalib' / 'python'))
    import idapro  # noqa: F401
    import ida_auto
    import ida_funcs
    import ida_hexrays
    import ida_name
    import idaapi
    return dict(idapro=idapro, ida_auto=ida_auto, ida_funcs=ida_funcs,
                ida_hexrays=ida_hexrays, ida_name=ida_name, idaapi=idaapi)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.strip().splitlines()[0])
    ap.add_argument('--macho', required=True, type=Path)
    ap.add_argument('--match', action='append', default=[], help='substring of a function name')
    ap.add_argument('--ea', action='append', default=[], type=lambda v: int(v, 0),
                    help='decompile the function at this address (name-independent)')
    ap.add_argument('--out', type=Path)
    ap.add_argument('--db-dir', type=Path,
                    help='where IDA may write its database (default: D:/metalre-scratch/ida)')
    ap.add_argument('--limit', type=int, default=6, help='max functions per --match')
    ap.add_argument('--max-seconds', type=float, default=900.0)
    args = ap.parse_args(argv)

    if args.db_dir:
        global SCRATCH
        SCRATCH = args.db_dir
    args.macho = _isolate(args.macho)
    mods = _setup()
    idapro, ida_auto, ida_funcs = mods['idapro'], mods['ida_auto'], mods['ida_funcs']
    ida_hexrays, ida_name = mods['ida_hexrays'], mods['ida_name']

    print(f'opening {args.macho} (auto-analysis can take a minute on a kext)', flush=True)
    # idapro.open_database returns a truthy/falsy status whose polarity differs between
    # releases, so the presence of a database is checked instead of trusted.
    idapro.open_database(str(args.macho), True)
    import idaapi
    if not idaapi.get_input_file_path():
        raise SystemExit('IDA did not open a database')
    print(f'ida       : {idaapi.get_kernel_version()}, input {idaapi.get_input_file_path()}',
          flush=True)
    try:
        ida_auto.auto_wait()
        if not ida_hexrays.init_hexrays_plugin():
            raise SystemExit('Hex-Rays is not available in this IDA install')
        import idc
        found = []
        for pattern in args.match:
            hits = []
            for index in range(ida_funcs.get_func_qty()):
                func = ida_funcs.getn_func(index)
                if func is None:
                    continue
                name = ida_name.get_name(func.start_ea) or ''
                demangled = idc.demangle_name(name, idc.get_inf_attr(idc.INF_SHORT_DN)) or name
                if pattern in name or pattern in demangled:
                    hits.append((func.start_ea, demangled or name))
            hits.sort()
            print(f'{pattern}: {len(hits)} functions', flush=True)
            for ea, name in hits[:args.limit]:
                try:
                    code = ida_hexrays.decompile(ea)
                except Exception as exc:  # noqa: BLE001
                    print(f'  {name}: decompile failed ({exc})', flush=True)
                    continue
                found.append((ea, name, str(code) if code else ''))
                print(f'  decompiled {name} at 0x{ea:x} ({len(str(code))} chars)', flush=True)
        # Address mode: works even when the image carries no usable symbol table, which is
        # the normal case for a spliced cache image or a kext entry.
        for ea in args.ea:
            func = ida_funcs.get_func(ea)
            if func is None:
                import ida_auto as _auto
                if ida_funcs.add_func(ea):
                    _auto.plan_and_wait(ea, ea + 0x40)
                    func = ida_funcs.get_func(ea)
            if func is None:
                print(f'  0x{ea:x}: no function created there', flush=True)
                continue
            try:
                code = ida_hexrays.decompile(ea)
            except Exception as exc:  # noqa: BLE001
                print(f'  0x{ea:x}: decompile failed ({exc})', flush=True)
                continue
            label = ida_name.get_name(ea) or f'sub_{ea:X}'
            found.append((ea, label, str(code) if code else ''))
            print(f'  decompiled {label} at 0x{ea:x} ({len(str(code))} chars)', flush=True)
        if args.out:
            args.out.parent.mkdir(parents=True, exist_ok=True)
            lines = [f'# Decompiled from `{args.macho.name}`', '',
                     'Recovered with IDA 9.4 + Hex-Rays through idalib, from an image spliced',
                     'out of the shipping container by `tools/macho_splice.py`.', '']
            for ea, name, code in found:
                lines.append(f'## `{name}`')
                lines.append('')
                lines.append(f'Entry address `0x{ea:x}`.')
                lines.append('')
                lines.append('```c')
                lines.append(code.rstrip())
                lines.append('```')
                lines.append('')
            if not found:
                lines.append('No function matched; nothing was decompiled.')
            args.out.write_text('\n'.join(lines) + '\n')
            print(f'wrote {args.out}')
    finally:
        idapro.close_database()


if __name__ == '__main__':
    sys.exit(main())
