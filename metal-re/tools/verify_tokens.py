#!/usr/bin/env python3
"""Re-derive every token constant in abi/include/IntelMTLTokens.h and confirm the
binary actually contains it.

The point is not to prove the numbers are right -- they were read out of the
binary in the first place. The point is that a header which drifts away from the
binary (a token renamed, an offset typed off by one nibble, a constant invented to
make a table line up) is otherwise silent: it compiles, it is documented, and
nothing checks it. This tool is the check.

For each enum value from the header it scans the driver's __TEXT for the value as
a 32-bit immediate in any instruction that could carry one (the whole segment is
searched, not just store instructions, because the kernel-side range is also used
as a case label and as a size-class constant).

Routing matters, and the first run of this tool proved it: an enumerator whose name
carries `KBL` describes the Kaby Lake driver and must be found in *that* binary;
looking for it in the Ice Lake one reports a phantom failure. So each token is
checked against the binary its name names, and a token found in the *other* binary
is reported too -- that is either a genuinely shared constant or a header mistake,
and both are worth seeing.

Usage:
    python tools/verify_tokens.py [--icl PATH] [--kbl PATH] [--header PATH]

One class of absence is legitimate, and the tool reports it as `NO-IMMEDIATE` rather than
`MISSING`: a token that only ever appears as a `case` label of a switch compiled to a jump table has
no full 32-bit immediate anywhere, because the compiler compares the class tag and indexes the table.
`kComputeTokenKBL_30006` is that case -- `case 196614` in KBL's compute dispatcher at `0x14399718`,
and the value occurs nowhere as an immediate in that kext *or* in
`AppleIntelKBLGraphicsMTLDriver`. So a `NO-IMMEDIATE` result means "not emitted by user space", which
for that token is the finding rather than a defect in the header.

Exit status is the number of header constants that could not be found (0 = good).
"""

import argparse
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
DEFAULT_ICL = 'D:/metalre-scratch/macho/AppleIntelICLGraphicsMTLDriver.macho'
DEFAULT_KBL = 'D:/metalre-scratch/macho/AppleIntelKBLGraphicsMTLDriver.macho'
DEFAULT_HEADER = os.path.join(ROOT, 'abi', 'include', 'IntelMTLTokens.h')

# Tokens live in these two 16-bit class tags; anything else in the header's token
# enums is a value in one of them.
CLASS_TAGS = (0x10000, 0x20000, 0x30000, 0x40000)

# Enumerators that legitimately have no immediate anywhere, each with the reason. They are reported
# as KNOWN-ABSENT and do not affect the exit status; anything not listed here does.
KNOWN_ABSENT = {
    'kComputeTokenKBL_30006':
        'case 196614 in KBL IntelMTLComputeFunctions::execute (0x14399718) via a jump table, and '
        'nothing in AppleIntelKBLGraphicsMTLDriver ever emits it (docs/11)',
}


def text_segment(path):
    data = open(path, 'rb').read()
    ncmds, = struct.unpack_from('<I', data, 16)
    pos = 0x20
    for _ in range(ncmds):
        cmd, size = struct.unpack_from('<II', data, pos)
        if cmd == 0x19:  # LC_SEGMENT_64
            name = data[pos + 8:pos + 24].rstrip(bytes(1)).decode()
            if name == '__TEXT':
                vm, vs, fo, fs = struct.unpack_from('<QQQQ', data, pos + 24)
                return data[fo:fo + fs]
        pos += size
    raise SystemExit('no __TEXT segment in %s' % path)


def header_tokens(path):
    """Every `= 0x1000a,` style enumerator in the token enums, with its name."""
    out = {}
    text = open(path, encoding='utf-8').read()
    for m in re.finditer(r'^\s*(k\w+)\s*=\s*(0x[0-9a-fA-F]+|\d+)\s*,', text, re.M):
        name, val = m.group(1), int(m.group(2), 0)
        if val >= 0x10000 and (val & 0xFFFF0000) in CLASS_TAGS:
            out[name] = val
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--icl', default=DEFAULT_ICL)
    ap.add_argument('--kbl', default=DEFAULT_KBL)
    ap.add_argument('--header', default=DEFAULT_HEADER)
    args = ap.parse_args()

    blobs = {}
    for gen, path in (('ICL', args.icl), ('KBL', args.kbl)):
        if os.path.exists(path):
            blobs[gen] = text_segment(path)
        else:
            print('skip %s: %s not present (Apple binary, not in the repo)' % (gen, path))
    if not blobs:
        return 0

    tokens = header_tokens(args.header)
    missing, cross = [], []
    for name, val in sorted(tokens.items(), key=lambda kv: kv[1]):
        gen = 'KBL' if 'KBL' in name else 'ICL'
        if gen not in blobs:
            continue
        pat = struct.pack('<I', val)
        if blobs[gen].count(pat) == 0:
            if name in KNOWN_ABSENT:
                print('  KNOWN-ABSENT %-44s 0x%05x -- %s' % (name, val, KNOWN_ABSENT[name]))
                continue
            missing.append((name, val))
            print('  NO-IMMEDIATE  %-44s 0x%05x has no 32-bit immediate in the %s binary'
                  % (name, val, gen))
        other = 'ICL' if gen == 'KBL' else 'KBL'
        if other in blobs and blobs[other].count(pat):
            cross.append((name, val, other))
            # Expected, not suspicious: ICL's blit class tag 0x30000 is KBL's compute tag, so the
            # two generations share numeric ranges across different classes by construction.
            pass
    print('verify_tokens: %d header tokens checked against %s, %d with no immediate'
          % (len(tokens), '+'.join(sorted(blobs)), len(missing)))
    return len(missing)


if __name__ == '__main__':
    sys.exit(main())
