"""Negative controls for exception records, padding and overlapping instructions."""

from pathlib import Path
import struct
import sys
import unittest

import capstone as cs

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from instruction_map import Coverage, instruction_effects
from metal_coverage import call_sites, padding, rosetta_switch


class CoverageTests(unittest.TestCase):
    def test_real_arm_lsda(self):
        # 26B131 Metal 0x193f5ac44. Only the middle protected range has a pad.
        table = bytes.fromhex('ffff011100a0010000a00108a40600a80194050000')
        self.assertEqual(list(call_sites(table, 0, len(table))), [(160, 8, 804, 0)])
        with self.assertRaisesRegex(ValueError, 'outside record'):
            list(call_sites(table, 0, len(table)-1))

    def test_typed_exception_and_truncated_uleb(self):
        table = bytes.fromhex('ff9b0d010400103001')
        self.assertEqual(list(call_sites(table, 0, len(table))), [(0, 16, 48, 1)])
        with self.assertRaisesRegex(ValueError, 'LSDA integer'):
            list(call_sites(table[:-1] + b'\x80', 0, len(table)))

    def test_shared_owner_can_supply_a_line_once(self):
        c = Coverage([(0x1000, 0x1008, 0x20, 'text')])
        row = [0x1000, 'c0035fd6', 'ret', '', 0x1000, []]
        c.add(row)
        row[-1] = [4]
        c.add(row)
        c.add(row)
        totals, gaps = c.finish()
        self.assertEqual((totals['linked'], totals['linked_bytes'], totals['unlinked']), (1, 4, 0))
        self.assertEqual(gaps, [[0x1004, 0x1008, 0x24, 'text']])
        with self.assertRaisesRegex(ValueError, 'shared instruction'):
            c.add([0x1001, 'c3', 'ret', '', 0x1001, []])

    def test_return_effect_does_not_imply_authentication(self):
        effect = instruction_effects('arm64', [0x1000, 'ff0f5fd6', 'retab', '', 0x1000, []])
        self.assertEqual(effect['status'], 'pointer_authentication')

    def test_alignment_does_not_consume_next_prologue(self):
        decoder = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_64)
        self.assertTrue(padding(decoder, bytes.fromhex('6690 0f1f00 0000'), 0x1000))
        self.assertFalse(padding(decoder, bytes.fromhex('00554889e5'), 0x1000))
        self.assertFalse(padding(decoder, bytes.fromhex('0f1f'), 0x1000))

    def test_signed_rosetta_table_and_register_use(self):
        decoder = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_64)
        decoder.detail = True
        data = bytearray.fromhex('488d0d19000000 48630481 4801c8 ffe0') + bytearray(25)
        struct.pack_into('<ii', data, 32, -32, -25)
        args = (decoder, data, (0x1000, 0x1028, 0, 'text'), 0x1020, 0x100e, 2, 0x1007, 0x1000)
        self.assertEqual(rosetta_switch(*args)['targets'], [0x1000, 0x1007])
        data[15] = 0xe1  # JMP RCX instead of JMP RAX
        with self.assertRaisesRegex(ValueError, 'dispatch'):
            rosetta_switch(*args)
