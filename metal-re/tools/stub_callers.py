#!/usr/bin/env python3
'''Find the call sites of an imported function in a cache image, without a disassembler.

Two facts make this possible with plain byte scanning:
  * a cache image's `LC_DYSYMTAB` names every import, so the stub for e.g.
    `_IOConnectCallMethod` has a known address (`Image.indirect_symbols()`);
  * on x86-64 a call to a stub is `e8 <rel32>` and the stub is in the same image, so the
    target is computable from the displacement.

That is enough to enumerate every call site of an IOConnectMethod-style entry point in a
driver, which is where its selector numbers and structure sizes live as immediates.

Usage:
  python metal-re/tools/stub_callers.py --image IOGPU.framework --stub _IOConnectCallMethod
  python metal-re/tools/stub_callers.py --image AppleIntelICLGraphicsMTLDriver --stub _IOConnectCallMethod --window 24
'''

import argparse
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import dyldcache as dc  # noqa: E402

CACHE_DIR = Path('D:/metalre-scratch/dyld/System/Library/dyld')


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.strip().splitlines()[0])
    ap.add_argument('--cache-dir', type=Path, default=CACHE_DIR)
    ap.add_argument('--image', required=True, help='image path substring in the cache')
    ap.add_argument('--stub', action='append', required=True,
                    help='imported symbol name, e.g. _IOConnectCallMethod')
    ap.add_argument('--window', type=int, default=16,
                    help='bytes of context to show before each call site')
    args = ap.parse_args(argv)

    cache = dc.CacheSet(args.cache_dir)
    image = cache.image(args.image)
    imports = image.indirect_symbols()
    text = image.section('__text') or image.section('__stubs')
    if text is None:
        raise SystemExit('image has no __text')
    code = image.read_vm(text.addr, text.size)

    wanted = {}
    for stub_name in args.stub:
        slots = [addr for addr, name in imports.items() if name == stub_name]
        if not slots:
            print(f'{stub_name}: not imported by this image')
            continue
        wanted[stub_name] = slots
        print(f'{stub_name}: {len(slots)} stub slot(s) at '
              + ', '.join(f'0x{a:x}' for a in slots[:4]))

    for stub_name, slots in wanted.items():
        slot_set = set(slots)
        hits = []
        for i in range(len(code) - 5):
            if code[i] != 0xE8:
                continue
            rel = struct.unpack_from('<i', code, i + 1)[0]
            target = text.addr + i + 5 + rel
            if target in slot_set:
                hits.append(text.addr + i)
        print(f'\n{stub_name}: {len(hits)} call site(s)')
        for ea in hits:
            offset_in_text = ea - text.addr
            start = max(0, offset_in_text - args.window)
            context = code[start:offset_in_text + 5]
            print(f'  0x{ea:x}  ' + ' '.join(f'{b:02x}' for b in context))
    return 0


if __name__ == '__main__':
    sys.exit(main())
