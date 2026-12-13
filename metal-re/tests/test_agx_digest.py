"""Replay the two default comparisons in the shipped 26B131 compute digest."""

from hashlib import sha256
from pathlib import Path
import os
import struct
import sys
import unittest

import unicorn as uc
from unicorn import arm64_const as arm

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from instruction_map import sections


PROFILES = {
    'AGXMetal13_3.macho': (0x248b33a3c, 0x25002c030,
                            'a11d1b4123fc81fb291f7abd6a0f22fcb73eb7b3cf2ac888742281e15cf73e52'),
    'lowering/AGXMetalG17P-encoder.macho': (0x2518f211c, 0x258058060,
                                            'b77036774205cb89c5f2abf264a2feca92ca0414cee7b9205c0efefea1011634'),
}


@unittest.skipUnless(os.environ.get('METAL_26B131_ARM64E'), 'set METAL_26B131_ARM64E to the arm64e splice folder')
class DigestComparison(unittest.TestCase):
    def test_defaults(self):
        for image, (entry, update, digest) in PROFILES.items():
            with self.subTest(image=image):
                data = (Path(os.environ['METAL_26B131_ARM64E']) / image).read_bytes()
                start, _, offset, _ = next(r for r in sections(data)[1] if r[0] <= entry < r[1])
                pos = offset + entry - start
                body = data[pos:pos + 0x330]
                self.assertEqual(sha256(body).hexdigest(), digest)
                self.replay(entry, update, body)

    def replay(self, entry, update, body):
        mem = 0x10000000
        table = mem + 0x2000
        vt = table - 64
        machine = uc.Uc(uc.UC_ARCH_ARM64, uc.UC_MODE_ARM)
        machine.mem_map(entry & ~4095, 8192)
        machine.mem_write(entry, body)
        machine.mem_map(mem, 0x4000)
        machine.mem_map(update & ~4095, 4096)
        writes, trace = [], []

        def track(m, pc, size, user):
            trace.append(pc - entry)
            if pc == update:
                n = m.reg_read(arm.UC_ARM64_REG_X2)
                self.assertIn(n, (1, 2, 4))
                writes.append(bytes(m.mem_read(m.reg_read(arm.UC_ARM64_REG_X1), n)))
                m.reg_write(arm.UC_ARM64_REG_PC, m.reg_read(arm.UC_ARM64_REG_LR))

        machine.hook_add(uc.UC_HOOK_CODE, track)
        # Enter each comparison with the same live registers as addToDigest.
        # A short vtable and a present zero offset use different branches.
        for slot, tag, pos, start, end, fmt, default_fmt, tail in (
                (1, 6, 0x38, 0xa0, 0x108, '<I', '<Q', 0x310),
                (5, 14, 0x60, 0x1fc, 0x258, '<B', '<B', 0x320)):
            for value in (range(256) if slot == 5 else (0, 1, 32, 1024, 0xffffffff)):
                controls = (255,) if slot == 5 else (2**32, 2**32 + value)
                for default in (None, 'empty', 0, 1, value, *controls):
                    writes.clear()
                    trace.clear()
                    length = 4 if default is None else 6 + 2 * slot
                    machine.mem_write(vt, bytes(128))
                    machine.mem_write(vt, struct.pack('<HH', length, 24))
                    machine.mem_write(table, struct.pack('<i', 64))
                    machine.mem_write(mem + pos, struct.pack(fmt, value))
                    if isinstance(default, int):
                        machine.mem_write(vt + 4 + 2 * slot, struct.pack('<H', 8))
                        machine.mem_write(table + 8, struct.pack(default_fmt, default))
                    machine.reg_write(arm.UC_ARM64_REG_X20, mem)
                    machine.reg_write(arm.UC_ARM64_REG_X22, table)
                    machine.reg_write(arm.UC_ARM64_REG_X8, 2**64 - 64)
                    machine.reg_write(arm.UC_ARM64_REG_X9, length)
                    machine.reg_write(arm.UC_ARM64_REG_SP, mem + 0x3000)
                    machine.emu_start(entry + start, entry + end, count=50)
                    self.assertEqual(machine.reg_read(arm.UC_ARM64_REG_PC), entry + end)
                    for pc in (tail, tail + 4):
                        self.assertEqual(pc in trace, default is None)
                    expected = default if isinstance(default, int) else 0
                    chunks = [] if value == expected else [struct.pack('<H', tag), struct.pack(fmt, value)]
                    self.assertEqual(writes, chunks, (slot, value, default))
