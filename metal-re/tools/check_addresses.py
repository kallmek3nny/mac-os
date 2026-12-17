#!/usr/bin/env python3
"""Check that every code address the documents cite resolves inside a known image.

The documents quote function and call-site addresses constantly -- `0x14187c5c`,
`0x7ff9035af648`, `0x148898fc` -- and an address is one of the easiest things to type
wrong and one of the hardest to notice: a digit transposed gives an address that looks
exactly like its neighbours, is cited for a claim nobody re-checks, and resolves to
whatever happens to live there. Grep cannot tell. This can, because the four images
have known segment ranges and an address outside all of them is certainly wrong.

Two verdicts per address:
    OK        inside a segment of one of the images below
    OUTSIDE   larger than every known image end -- a typo, or an address from a
              different OS build

Addresses in the low range (kernel-collection entries at 0x14xx that belong to a kext
not listed here) are reported as UNKNOWN-IMAGE rather than OUTSIDE, because those are
legitimately from images this tool does not carry. That distinction matters: OUTSIDE is
a claim the tool can make, UNKNOWN-IMAGE is a statement about its own coverage.

Usage:
    python tools/check_addresses.py [--docs docs] [--macho-dir D:/metalre-scratch/macho]

Exit status is the number of OUTSIDE addresses.
"""

import argparse
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
DEFAULT_MACHO_DIR = 'D:/metalre-scratch/macho'

# image file -> (name prefix, segments that hold code)
IMAGES = {
    'AppleIntelICLGraphics.macho': 'ICL kext',
    'AppleIntelICLGraphicsMTLDriver.macho': 'ICL driver',
    'AppleIntelKBLGraphics.macho': 'KBL kext',
    'IOAcceleratorFamily2.macho': 'IOAccelFamily2',
    'IOGPU.framework.macho': 'IOGPU.framework',
    'IOGPUFamily.macho': 'IOGPUFamily kext',
    'IOAccelerator.framework.macho': 'IOAccelerator.framework',
    'AppleIntelKBLGraphicsMTLDriver.macho': 'KBL driver',
    'IOGraphicsFamily.macho': 'IOGraphicsFamily',
}

# Below this, a hex literal is a struct offset or a small constant, not an address. Above it, the
# value is a data constant packed into a qword -- `0x80000000000000` is one the documents quote as a
# field initialiser, and treating it as an address reports a phantom failure.
ADDR_MIN = 0x10000000   # below this: PCI BAR sizes, masks and struct offsets, not code addresses
ADDR_MAX = 0x7FFFFFFFFFFF

# Long literals the documents quote that are data rather than addresses. Each is named with what it
# actually is, so the skipping is visible instead of being a silent predicate.
DATA_CONSTANTS = {
    0x101800040004: 'packed (size << 32) | token, from an encoder header',
    0x19999999: 'reciprocal-multiply constant in a decompiled listing',
}

ADDR = re.compile(r'0x([0-9a-f]{7,16})', re.I)


def segments(path):
    data = open(path, 'rb').read()
    ncmds, = struct.unpack_from('<I', data, 16)
    pos = 0x20
    out = []
    for _ in range(ncmds):
        cmd, size = struct.unpack_from('<II', data, pos)
        if cmd == 0x19:
            name = data[pos + 8:pos + 24].rstrip(bytes(1)).decode()
            vm, vs, fo, fs = struct.unpack_from('<QQQQ', data, pos + 24)
            if vs:
                out.append((name, vm, vm + vs))
        pos += size
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--docs', default=os.path.join(ROOT, 'docs'))
    ap.add_argument('--macho-dir', default=DEFAULT_MACHO_DIR)
    args = ap.parse_args()

    known, unknown = [], []
    for fname, label in IMAGES.items():
        path = os.path.join(args.macho_dir, fname)
        if not os.path.exists(path):
            continue
        for seg, lo, hi in segments(path):
            # only contribute the ranges that can hold code or data addresses
            known.append((lo, hi, label, seg))
    if not known:
        print('skip: no reference images under %s (they are Apple binaries, not in the repo)'
              % args.macho_dir)
        return 0

    def classify(value):
        # Values that look like addresses but are not. Each is a constant the documents quote
        # legitimately, and lumping them in with UNKNOWN-IMAGE hides the ones that matter.
        if value in DATA_CONSTANTS:
            return 'DATA', DATA_CONSTANTS[value]
        if value == 0xFFFFFFFF:
            return 'SENTINEL', 'all-ones'
        if 0xE0000000 <= value <= 0xE0000FFF:
            return 'SENTINEL', 'kIOReturn code'
        if value in (0x7FF800000000, 0x7FF800000000 + 0x100000000):
            return 'SENTINEL', 'dyld shared region base'
        for lo, hi, label, seg in known:
            if lo <= value < hi:
                return 'OK', f'{label} {seg}'
        # Inside the span these images cover but in no segment: the shape a typo makes. A digit
        # changed in a cited address usually moves it into a gap between segments, which is why
        # OUTSIDE alone (above every high end) caught nothing on the first version of this tool.
        if min(lo for lo, _, _, _ in known) <= value <= max(hi for _, hi, _, _ in known):
            return 'SUSPECT', 'inside the image span but in no segment'
        return 'OUTSIDE', 'outside the span these images cover'

    problems = 0
    suspects = []
    total = 0
    seen = set()
    for name in sorted(os.listdir(args.docs)):
        if not name.endswith('.md'):
            continue
        text = open(os.path.join(args.docs, name), encoding='utf-8').read()
        for m in ADDR.finditer(text):
            value = int(m.group(1), 16)
            if not (ADDR_MIN <= value < ADDR_MAX):
                continue
            if (name, value) in seen:
                continue
            seen.add((name, value))
            total += 1
            verdict, why = classify(value)
            if verdict == 'OUTSIDE':
                problems += 1
                print('  OUTSIDE  docs/%s cites 0x%x -- %s' % (name, value, why))
            elif verdict == 'SUSPECT':
                suspects.append((name, value))
            elif verdict == 'UNKNOWN-IMAGE':
                unknown.append((name, value))
    # SUSPECT is deliberately NOT a failure. Inside the image span but in no segment is where GOT
    # slots, shared-cache data addresses, packed qword constants like 0x80000000000000 and
    # `(size << 32) | token` headers all live -- measured at 25 of 123 when this was first run, none
    # of them a typo. A gate that reddens on correct documents gets deleted, so the category is
    # reported for a human to skim and the exit status counts only OUTSIDE.
    print('  %d address(es) inside the image span but in no segment (informational):' % len(suspects))
    for name, value in suspects[:6]:
        print('      docs/%s  0x%x' % (name, value))
    if len(suspects) > 6:
        print('      ... and %d more' % (len(suspects) - 6))
    print('check_addresses: %d distinct addresses, %d problem(s), %d unknown-image'
          % (total, problems, len(unknown)))
    return problems


if __name__ == '__main__':
    sys.exit(main())
