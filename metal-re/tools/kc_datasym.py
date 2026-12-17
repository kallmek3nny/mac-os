#!/usr/bin/env python3
"""Decode a plain data table of chained function pointers out of a kernel collection entry.

`tools/vtable_slot.py` walks C++ vtables, which it finds by their `__ZTV` symbols and starts two
pointers in. A vendor's token dispatch table is neither: it has an ordinary data symbol and its first
element is the first handler. Reading one needs the same chained-fixup walk, applied at a plain data
address, with no vtable bias — and getting that wrong is easy: masking a raw qword by hand returns
instruction bytes that look like plausible addresses.

That mistake is why this tool exists. It reports, per slot, the raw qword, the decoded target and the
symbol at that target (or `(no symbol)`), so a wrong decode is visible as a run of values that land
nowhere rather than as a confident wrong answer.

Usage:
    python tools/kc_datasym.py --entry com.apple.kext.AMDRadeonX6000 \
        --symbol __ZN32AMDRadeonX6000_AMDGFX10GLContext25ati_token_process_methodsE --count 12
    python tools/kc_datasym.py --entry ... --symbol ... --count 12 --stride 16

Exit status is 0 when the decode produced at least one resolved symbol target.
"""

import argparse
import bisect
import os
import sys
import mmap

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
# kc_symbols.py lives in the enclosing project's tools/, exactly as vtable_slot.py expects.
sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(HERE)), 'tools'))
import kc_symbols as kc  # noqa: E402
import vtable_slot as vs  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--kc', required=True)
    ap.add_argument('--entry', required=True)
    ap.add_argument('--symbol', required=True, help='data symbol name (exact or substring)')
    ap.add_argument('--count', type=int, default=16, help='how many slots to read')
    ap.add_argument('--stride', type=int, default=8, help='bytes between slots (8 = plain pointer array)')
    ap.add_argument('--field', type=int, default=0, help='byte offset of the pointer inside each slot')
    ap.add_argument('--demangle', action='store_true')
    args = ap.parse_args()

    with open(args.kc, 'rb') as fh, mmap.mmap(fh.fileno(), 0, access=mmap.ACCESS_READ) as buf:
        ctx = vs.load(buf, args.entry)
        syms = [s for s in ctx['symbols'] if isinstance(s, dict)]
        target = next((s for s in syms if s['name'] == args.symbol), None)
        if target is None:
            hits = [s for s in syms if args.symbol in s['name']]
            if not hits:
                print('no symbol matches %r in %s' % (args.symbol, args.entry))
                return 1
            target = hits[0]
            print('symbol: %s (matched by substring)' % target['name'])
        else:
            print('symbol: %s' % target['name'])

        by_value = {}
        values = []
        for s in syms:
            by_value.setdefault(s['value'], s['name'])
            values.append(s['value'])
        values.sort()

        def name_at(v):
            n = by_value.get(v)
            if n:
                return n
            i = bisect.bisect_left(values, v)
            if i < len(values) and values[i] == v:
                return by_value[values[i]]
            return None

        addr = target['value']
        print('address: 0x%x, %d slot(s) of %d bytes, pointer at +%d'
              % (addr, args.count, args.stride, args.field))
        resolved = 0
        for i in range(args.count):
            slot = addr + i * args.stride + args.field
            fileoff = vs.vm_to_fileoff(ctx, slot)
            if fileoff is None:
                print('  [%2d] 0x%x is outside the entry' % (i, slot))
                break
            pointer = ctx['reader'].read(fileoff)
            if pointer is None:
                print('  [%2d] raw: no chained pointer here' % i)
                continue
            tgt = ctx['base'] + pointer['target']
            name = name_at(tgt)
            if name:
                resolved += 1
            if name and args.demangle:
                name = vs.demangle(name) if hasattr(vs, 'demangle') else name
            print('  [%2d] level %d  +0x%-8x -> 0x%x  %s'
                  % (i, pointer.get('level', 0), pointer['target'], tgt, name or '(no symbol)'))
        print('kc_datasym: %d of %d slot(s) resolved to a symbol' % (resolved, args.count))
        return 0 if resolved else 1


if __name__ == '__main__':
    sys.exit(main())
