#!/usr/bin/env python3
"""Decode an Intel kernel command stream the way the kernel walks it.

Everything here comes from two measured places, and nothing is inferred beyond them:

  * the walk and its validation -- `IOAccelCommandQueue::processSegmentKernelCommands`
    (vtable slot 322, 0x14888fec), committed at
    `abi/ioaccel-decomp/processSegmentKernelCommands.c`;
  * the per-token arms -- `abi/token-tables.tsv`, extracted arm by arm from the six
    dispatchers (ICL/KBL x render/blit/compute).

The point is that the documented rules become executable. A rule in prose can be
believed; a rule in code can be run against a malformed buffer and watched to fail.

Usage:
    python tools/decode_intel_stream.py --hex 001000000c000000...      # one buffer
    python tools/decode_intel_stream.py --file captured.bin --gen ICL
    python tools/decode_intel_stream.py --selftest                     # synthetic cases

Exit status: 0 when every command in the buffer is well formed and inside its own
declared size, 1 otherwise. `--selftest` exits non-zero if any expectation fails.
"""

import argparse
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
TABLE = os.path.join(ROOT, 'abi', 'token-tables.tsv')

CLASS_NAMES = {0x10000: 'render', 0x20000: 'kbl-blit', 0x30000: 'blit/compute', 0x40000: 'compute'}


def load_table():
    """token -> (class, min_size, offsets, note) for one generation at a time."""
    rows = {}
    if not os.path.exists(TABLE):
        return rows
    for line in open(TABLE, encoding='utf-8'):
        if line.startswith('#') or not line.strip() or line.startswith('generation'):
            continue
        gen, cls, token, size, offsets, note = (line.rstrip('\n').split('\t') + [''] * 6)[:6]
        offs = tuple(int(x) for x in offsets.split(',') if x)
        rows[(gen, int(token, 16))] = (cls, int(size) if size else None, offs, note)
    return rows


def walk(buf, gen='ICL', table=None):
    """Yield one dict per command, mirroring the kernel's five validations.

    The kernel's rules, in its own order:
        * 8 bytes must remain for the header   -> "Insufficient space"
        * size = dword at +4
        * no pointer overflow, size >= 8, next <= end, size % 4 == 0  -> "Invalid command_size"
        * queue error state becomes 10 on either
    """
    table = table if table is not None else load_table()
    out = []
    i = 0
    n = len(buf)
    while i < n:
        if i + 8 > n:
            out.append({'offset': i, 'error': 'insufficient space for a header', 'state': 10})
            break
        token, size = struct.unpack_from('<II', buf, i)
        nxt = i + size
        if size < 8 or size % 4 or nxt > n:
            # Keep every field the renderer needs: an error record that omits one turns a
            # diagnosable malformed command into a KeyError in the tool that exists to explain it.
            out.append({'offset': i, 'token': token, 'size': size,
                        'class': CLASS_NAMES.get(token & 0xFFFF0000, 'unknown'),
                        'error': 'invalid command_size', 'state': 10})
            break
        cls = CLASS_NAMES.get(token & 0xFFFF0000, 'unknown')
        row = table.get((gen, token))
        rec = {'offset': i, 'token': token, 'size': size, 'class': cls}
        if row is None:
            rec['known'] = False
        else:
            name_cls, min_size, offs, note = row
            rec.update({'known': True, 'table_class': name_cls, 'min_size': min_size,
                        'offsets': offs, 'note': note})
            if note == 'refused':
                rec['error'] = 'token is refused by this dispatcher (arm is only `return 10`)'
            elif offs:
                deepest = max(offs) + 4
                if size < deepest:
                    rec['error'] = ('handler reads +%d but the command declares %d bytes'
                                    % (max(offs), size))
        out.append(rec)
        i = nxt
    return out


def render(records):
    lines = []
    for r in records:
        if 'token' not in r:
            lines.append('  +%-4d ERROR  %s' % (r['offset'], r['error']))
            continue
        head = '  +%-4d 0x%05x %-13s size %-4d' % (r['offset'], r['token'],
                                                    r.get('class', '?'), r['size'])
        # Error first: a malformed command whose token is also unknown is still primarily a
        # malformed command, and reporting only "not in the table" hides the reason it was refused.
        if 'error' in r:
            lines.append(head + ' ERROR ' + r['error'])
        elif not r.get('known'):
            lines.append(head + ' not in the table for this generation')
        else:
            extra = ' min %s' % r['min_size'] if r.get('min_size') else ''
            lines.append(head + ' ok' + extra)
    return '\n'.join(lines)


def selftest():
    """Build buffers whose answers are known, including the ones that must fail."""
    t = load_table()
    cases = []
    # a well formed 20-byte ICL render command (0x10002 declares 20 and reads up to +16)
    cases.append(('valid render 0x10002', struct.pack('<II', 0x10002, 20) + bytes(12), True))
    # the same token declaring 8 bytes: the walk accepts it, the arm reads past it
    cases.append(('overrun: 0x10002 declares 8', struct.pack('<II', 0x10002, 8), False))
    # a refused token: 0x10016 is one of the six `return 10;` arms
    cases.append(('refused token 0x10016', struct.pack('<II', 0x10016, 8), False))
    # size below the minimum the walk enforces
    cases.append(('size 4 is rejected by the walk', struct.pack('<II', 0x10002, 4), False))
    # size not a multiple of 4
    cases.append(('size 10 is rejected by the walk', struct.pack('<II', 0x10002, 10) + bytes(2), False))
    # trailing 3 bytes: not enough for a header
    cases.append(('trailing 3 bytes', struct.pack('<II', 0x10002, 20) + bytes(12) + bytes(3), False))

    failures = 0
    for label, buf, expect_ok in cases:
        recs = walk(buf, 'ICL', t)
        ok = not any('error' in r for r in recs)
        verdict = 'ok' if ok else 'error'
        mark = 'PASS' if ok == expect_ok else 'FAIL'
        if ok != expect_ok:
            failures += 1
        print('  %-4s %-34s -> %s' % (mark, label, verdict))
        # Render EVERY case, not only the failing ones. The first version rendered only on failure,
        # which meant the error records were never formatted -- and the renderer crashed on them the
        # first time a real buffer hit that path.
        print(render(recs))
    print('selftest: %d case(s) failed of %d' % (failures, len(cases)))
    return failures


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--hex', help='the buffer as a hex string')
    ap.add_argument('--file', help='a file holding the raw buffer')
    ap.add_argument('--gen', default='ICL', choices=['ICL', 'KBL'])
    ap.add_argument('--selftest', action='store_true')
    args = ap.parse_args()

    if args.selftest:
        return selftest()
    if args.hex:
        buf = bytes.fromhex(args.hex.replace(' ', ''))
    elif args.file:
        buf = open(args.file, 'rb').read()
    else:
        ap.error('need --hex, --file or --selftest')

    recs = walk(buf, args.gen)
    print('%d byte(s), %d command(s), %s tables' % (len(buf), len(recs), args.gen))
    print(render(recs))
    return 0 if not any('error' in r for r in recs) else 1


if __name__ == '__main__':
    sys.exit(main())
