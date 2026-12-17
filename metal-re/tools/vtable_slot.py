#!/usr/bin/env python3
'''Resolve a vtable slot in a kernel collection to the function it points at.

The decompiled `IOGPUDeviceUserClient::s_new_command_queue` calls members through raw
vtable offsets (`*(vtable + 2472)` to create the queue, `*(vtable + 376)` to initialise it)
because everything is stripped of types. This tool turns such an offset back into a named
function, which is what makes the next decompilation target findable.

Why it is not just "read 8 bytes at vtable+offset": inside a kernel collection, every vtable
slot is a chained fixup, not a pointer. This decodes them with the same reader the project's
kc_symbols uses (per-entry chained fixups, kernel-cache rebase format) and reports the cache
level so a cross-entry target is visible rather than silently misread.

Usage:
  python metal-re/tools/vtable_slot.py --kc "<SystemKernelExtensions.kc>" \
      --entry com.apple.iokit.IOGPUFamily --vtable IOGPUCommandQueue --offset 0x178
  ... --scan 0x178 0x9a8 --entry com.apple.iokit.IOGPUFamily
'''

import argparse
import mmap
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent.parent / 'tools'))
import kc_symbols as kc  # noqa: E402

VTABLE_PREFIX = '__ZTV'
# Itanium C++ ABI: an object's vptr points at the first virtual function slot, which sits
# two pointer-sized words into the __ZTV symbol (offset-to-top and typeinfo).
VPTR_BIAS = 16


def load(buf, entry, extra_entries=()):
    top, records = kc.load_images(buf)
    record = next((r for r in records if r['id'] == entry and r['image']), None)
    if record is None:
        raise kc.MachOError(f'entry {entry} not found')
    image = record['image']
    symbols = kc.read_symbols(buf, record, [(image['segments'], 0)], False, False)
    reader = kc.PointerReader(buf, image, [record], header_fileoff=record['fileoff'])
    # A subclass's vtable slots point into its superclass's entry, so those names are only
    # reachable when the named entries' symbols are loaded too. Without this the inherited
    # slots read as unnamed and a vtable map looks emptier than it is.
    extra = []
    for other in extra_entries:
        other_record = next((r for r in records if r['id'] == other and r['image']), None)
        if other_record is None:
            continue
        extra.extend(kc.read_symbols(buf, other_record,
                                     [(other_record['image']['segments'], 0)], False, False))
    return dict(top=top, record=record, image=image, symbols=symbols + extra, reader=reader,
                base=kc.header_vmaddr(top))


def vm_to_fileoff(ctx, addr):
    for seg in ctx['image']['segments']:
        if isinstance(seg, dict):
            vmaddr, vmsize = seg['vmaddr'], seg['vmsize']
            fileoff, filesize = seg['fileoff'], seg['filesize']
        else:
            vmaddr, vmsize, fileoff, filesize = seg[:4]
        if vmaddr <= addr < vmaddr + max(vmsize, filesize):
            return fileoff + (addr - vmaddr)
    return None


def slot_target(ctx, vtable_addr, offset):
    '''Decode the chained-fixup pointer at vtable_addr + VPTR_BIAS + offset.'''
    addr = vtable_addr + VPTR_BIAS + offset
    fileoff = vm_to_fileoff(ctx, addr)
    if fileoff is None:
        raise kc.MachOError(f'0x{addr:x} is outside the entry')
    pointer = ctx['reader'].read(fileoff)
    if pointer is None:
        return addr, None, None
    target = ctx['base'] + pointer['target']
    return addr, target, pointer['level']


def name_at(ctx, addr):
    best = None
    for sym in ctx['symbols']:
        if sym.get('value') == addr:
            return sym['name']
        if sym.get('value') is not None and sym['value'] <= addr:
            if best is None or sym['value'] > best['value']:
                best = sym
    if best is None:
        return None
    return f'{best["name"]}+0x{addr - best["value"]:x}'


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.strip().splitlines()[0])
    ap.add_argument('--kc', required=True)
    ap.add_argument('--entry', required=True)
    ap.add_argument('--vtable', action='append', default=[],
                    help='vtable symbol substring; repeatable (default: all vtables)')
    ap.add_argument('--offset', type=lambda v: int(v, 0), action='append', default=[],
                    help='byte offset from the vptr (e.g. 0x178 for +376)')
    ap.add_argument('--scan', type=lambda v: int(v, 0), action='append', default=[],
                    help='scan this offset across every vtable in the entry')
    ap.add_argument('--map', type=lambda v: int(v, 0), metavar='BYTES',
                    help='walk a whole vtable: print every slot from 0 to BYTES')
    ap.add_argument('--extra-entry', action='append', default=[],
                    help='also resolve names from this entry (for inherited vtable slots)')
    ap.add_argument('--demangle', action='store_true')
    args = ap.parse_args(argv)

    vtables = []
    targets = args.offset + args.scan
    if not targets and args.map is None:
        ap.error('give at least one --offset, --scan or --map')

    with open(args.kc, 'rb') as fh, mmap.mmap(fh.fileno(), 0, access=mmap.ACCESS_READ) as buf:
        ctx = load(buf, args.entry, args.extra_entry)
        vtables = [s for s in ctx['symbols'] if s['name'].startswith(VTABLE_PREFIX)
                   and (not args.vtable or any(v in s['name'] for v in args.vtable))]
        print(f'entry     : {args.entry}')
        print(f'vtables   : {len(vtables)}')
        names = []
        rows = []
        for sym in vtables:
            for offset in targets:
                try:
                    addr, target, level = slot_target(ctx, sym['value'], offset)
                except kc.MachOError as exc:
                    print(f'  {sym["name"]}+0x{offset:x}: {exc}')
                    continue
                if target is None:
                    print(f'  {sym["name"]}+0x{offset:x}: null slot')
                    continue
                label = name_at(ctx, target) or ''
                names.append(label)
                rows.append((sym['name'], offset, target, level, label))
        demangled = {}
        if names and args.demangle:
            try:
                demangled = kc.demangle([n.split('+')[0] for n in names], kc.find_cxxfilt(None))
            except Exception:  # noqa: BLE001
                demangled = {}
        if args.map is not None:
            for sym in vtables:
                print()
                print(f'== {sym["name"]} (0x{sym["value"]:x})')
                labelled = unnamed = unresolved = 0
                for offset in range(0, args.map, 8):
                    try:
                        addr, target, level = slot_target(ctx, sym['value'], offset)
                    except kc.MachOError:
                        unresolved += 1
                        continue
                    if target is None:
                        unresolved += 1
                        continue
                    label = name_at(ctx, target)
                    if not label:
                        unnamed += 1
                        continue
                    labelled += 1
                    short = label.split('+')[0]
                    proper = short
                    if args.demangle:
                        try:
                            proper = kc.demangle([short], kc.find_cxxfilt(None)).get(short, short)
                        except Exception:  # noqa: BLE001
                            proper = short
                    print(f'  +0x{offset:03x} -> 0x{target:x}  {proper}{label[len(short):]}')
                print(f'  ({labelled} named, {unnamed} unnamed, {unresolved} unresolved, '
                      f'of {args.map // 8} slots)')
            return 0

        for vtable, offset, target, level, label in rows:
            short = label.split('+')[0]
            proper = demangled.get(short, short)
            suffix = label[len(short):]
            print(f'  {vtable}+0x{offset:x} -> 0x{target:x} (level {level})  {proper}{suffix}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
