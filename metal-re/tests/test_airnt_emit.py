"""Replay the packed image-kind dispatch in 26B131 Rosetta GPUCompilerImpl."""

from hashlib import sha256
import os
from pathlib import Path
import struct
import sys
import unittest

import unicorn as uc
from unicorn import x86_const as reg

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from compiler_recovery import ROSETTA
from instruction_map import sections


@unittest.skipUnless(os.environ.get('METAL_26B131_ROSETTA'), 'requires Rosetta splice folder')
class ImageDispatchTests(unittest.TestCase):
    def test_packed_kind_and_ownership(self):
        path = Path(os.environ['METAL_26B131_ROSETTA']) / 'lowering/libGPUCompilerImpl-32023.macho'
        data = path.read_bytes()
        self.assertEqual(sha256(data).hexdigest(), ROSETTA)
        start, _, offset, _ = sections(data)[1][0]
        entry, table = 0x7ffb15f9cc30, 0x7ffb15f9cce0
        pos = offset + entry - start
        m = uc.Uc(uc.UC_ARCH_X86, uc.UC_MODE_64)
        m.mem_map(entry & ~4095, 4096)
        m.mem_write(entry, data[pos:pos+table+16-entry])
        m.mem_map(0x100000, 0x4000)
        # Stop at the first call. No output stream or translator is mocked.
        for kind, (block, call) in enumerate(((0x60, 0x6d), (0xcc, 0xd7), (0x89, 0x93), (0xa6, 0xad))):
            for flags in (0, 1, 0xff00, 0xff01):
                m.mem_write(0x100000, struct.pack('<Q', 0x101000))
                m.mem_write(0x101046, struct.pack('<H', flags | kind << 1))
                m.reg_write(reg.UC_X86_REG_RSP, 0x103ff8)
                m.reg_write(reg.UC_X86_REG_RSI, 0x100000)
                m.reg_write(reg.UC_X86_REG_RDI, 0x102000)
                m.reg_write(reg.UC_X86_REG_RDX, 0x1234)
                m.emu_start(entry, 0x7ffb15f9cc00 + block, count=32)
                self.assertEqual(m.reg_read(reg.UC_X86_REG_RIP), 0x7ffb15f9cc00 + block)
                self.assertEqual(bytes(m.mem_read(0x100000, 8)), bytes(8))
                m.emu_start(0x7ffb15f9cc00 + block, 0x7ffb15f9cc00 + call, count=8)
                self.assertEqual(m.reg_read(reg.UC_X86_REG_RIP), 0x7ffb15f9cc00 + call)
                if kind in (0, 2, 3):
                    slot = m.reg_read(reg.UC_X86_REG_RSI)
                    self.assertEqual(struct.unpack('<Q', m.mem_read(slot, 8))[0], 0x101000)
                if kind in (0, 2):
                    self.assertEqual(m.reg_read(reg.UC_X86_REG_RDX), 0x34)
