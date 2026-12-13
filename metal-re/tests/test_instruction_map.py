"""Physical instruction boundaries and decompiler evidence for Metal."""

from pathlib import Path
import sys
import unittest

import capstone as cs

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from instruction_map import decode_item


# 26B131 GPUCompilerImpl, getSectionNameForFunctionType. IDA folds each
# ADRP + ADD pair to one ADRL. The caller observes both X0 and X1.
LOOKUP = 0x22847045c
BODY = bytes.fromhex('08701d53 08210011 081d7d92 a92b00b0 29c10c91 '
                     '216968f8 493620f0 29811a91 206968f8 c0035fd6')


class InstructionTests(unittest.TestCase):
    def test_lookup_instruction_boundaries(self):
        decoder = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_ARM)
        rows = []
        start = 0
        for size in (4, 4, 4, 8, 4, 8, 4, 4):
            rows.extend(decode_item(decoder, LOOKUP + start, BODY[start:start + size], True))
            start += size
        self.assertEqual([row[0] for row in rows], list(range(LOOKUP, LOOKUP + 40, 4)))
        self.assertEqual(b''.join(row[1] for row in rows), BODY)
        self.assertEqual([(ea, op.split(',')[0]) for ea, _, m, op in rows if m == 'ldr'],
                         [(0x228470470, 'x1'), (0x22847047c, 'x0')])

    def test_x86_disagreement(self):
        decoder = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_64)
        with self.assertRaisesRegex(ValueError, 'length disagrees'):
            list(decode_item(decoder, 0x1000, b'\x90\xc3', False))

    def test_truncated_arm_macro(self):
        decoder = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_ARM)
        with self.assertRaisesRegex(ValueError, 'incomplete'):
            list(decode_item(decoder, LOOKUP + 12, BODY[12:19], True))
