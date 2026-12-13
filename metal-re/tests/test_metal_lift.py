"""Independent instruction effects for the Metal archive map."""

import unittest

from test_instruction_map import BODY, LOOKUP
from instruction_map import lift_instruction


class LiftTests(unittest.TestCase):
    def test_two_result_registers(self):
        for offset, reg in ((20, 'x1'), (32, 'x0')):
            with self.subTest(register=reg):
                result = lift_instruction('arm64', LOOKUP + offset, BODY[offset:offset + 4])
                self.assertTrue(any(op.startswith(reg + ' = *[ram]') for op in result['ops']))

    def test_multiple_x86_instructions_are_not_one_effect(self):
        with self.assertRaisesRegex(ValueError, 'boundary'):
            lift_instruction('x86_64', 0x4000, b'\x5b\xc3')

    def test_pop_has_two_effects(self):
        ops = lift_instruction('x86_64', 0x4000, b'\x5b')['ops']
        self.assertTrue(any(op.startswith('RBX = ') for op in ops))
        self.assertIn('RSP = RSP + 0x8', ops)
