"""Check both parts of GPUCompiler's section name on synthetic, distinct tables."""

import struct
import unittest

from unicorn import Uc, UC_ARCH_ARM64, UC_MODE_ARM
from unicorn.arm64_const import UC_ARM64_REG_X0, UC_ARM64_REG_X1, UC_ARM64_REG_LR, UC_ARM64_REG_PC

from test_instruction_map import BODY, LOOKUP


class SectionLookup(unittest.TestCase):
    def test_all_byte_inputs(self):
        machine = Uc(UC_ARCH_ARM64, UC_MODE_ARM)
        lengths, pointers = 0x2289e5330, 0x268b3b6a0
        for address in (LOOKUP, lengths, pointers):
            machine.mem_map(address & ~4095, 4096)
        machine.mem_write(LOOKUP, BODY)
        for i in range(256):
            machine.mem_write(lengths + 8*i, struct.pack('<Q', 0x200000000 + i))
            machine.mem_write(pointers + 8*i, struct.pack('<Q', 0x100000000 + i))
        stop = LOOKUP + len(BODY)
        for value in range(256):
            machine.reg_write(UC_ARM64_REG_LR, stop)
            machine.reg_write(UC_ARM64_REG_X0, 0xdeadbeef00000000 | value)
            machine.reg_write(UC_ARM64_REG_X1, 0)
            machine.emu_start(LOOKUP, stop, count=10)
            self.assertEqual(machine.reg_read(UC_ARM64_REG_PC), stop)
            index = (value + 1) & 255
            self.assertEqual(machine.reg_read(UC_ARM64_REG_X0), 0x100000000 + index)
            self.assertEqual(machine.reg_read(UC_ARM64_REG_X1), 0x200000000 + index)
