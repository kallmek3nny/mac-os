#!/usr/bin/env python3
"""Run every gate in this tree and print one summary.

There is no CI here, and the gates are cheap but easy to forget: a document edit can
break the tree check, a header edit can break the token check, and a mistyped address
breaks the address check. This runs all of them and exits non-zero if any fails.

Gates:
    check_tree.py       docs cite files that exist; the generated header is not stale;
                        the size gates in docs/11 match abi/token-tables.tsv
    verify_tokens.py    every enumerator in the generated header occurs in the binary
                        its name names (needs the Apple binaries)
    check_addresses.py  every code address the docs cite lands inside a reference image
                        (needs the Apple binaries)

The Apple binaries live outside the repository, so the two that need them report a skip
rather than a failure when the scratch directory is absent. A skip is printed, never
silent, because a gate that quietly narrows its own subject is worse than no gate.

Usage:
    python tools/run_gates.py
"""

import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

GATES = [
    ('tree', 'check_tree.py'),
    ('tokens', 'verify_tokens.py'),
    ('addresses', 'check_addresses.py'),
    ('decoder', 'decode_intel_stream.py --selftest'),
]


def main():
    failures = 0
    for label, script in GATES:
        # The script argument may carry flags (`decode_intel_stream.py --selftest`), so split it.
        parts = script.split()
        proc = subprocess.run([sys.executable, os.path.join(HERE, parts[0])] + parts[1:],
                              capture_output=True, text=True,
                              cwd=ROOT, encoding='utf-8', errors='replace')
        tail = [ln for ln in (proc.stdout or '').strip().splitlines() if ln.strip()]
        last = tail[-1] if tail else '(no output)'
        skipped = 'skip' in (proc.stdout or '').lower() and proc.returncode == 0
        status = 'SKIP' if skipped else ('PASS' if proc.returncode == 0 else 'FAIL')
        if status == 'FAIL':
            failures += 1
        print('%-4s %-10s %s' % (status, label, last))
        if status == 'FAIL':
            for ln in tail:
                if ln.strip().startswith(('FAIL', 'OUTSIDE', 'SUSPECT', 'MISSING', 'NO-IMMEDIATE')):
                    print('       ' + ln.strip())
    print('run_gates: %d gate(s) failed' % failures)
    return failures


if __name__ == '__main__':
    sys.exit(main())
