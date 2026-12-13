"""Replay Metal's recovered LLVM version selection and empty log-request returns."""

from hashlib import sha256
import os
from pathlib import Path
import struct
import sys
import unittest

import unicorn as uc
from unicorn import arm64_const as arm

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from instruction_map import sections
from metal_recovery import ARM


@unittest.skipUnless(os.environ.get('METAL_26B131_ARM64E'), 'set METAL_26B131_ARM64E to the arm64e splice folder')
class MetalVersionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.data = (Path(os.environ['METAL_26B131_ARM64E']) / 'Metal.macho').read_bytes()
        if sha256(cls.data).hexdigest() != ARM:
            raise ValueError('wrong Metal splice')
        cls.text = sections(cls.data)[1][0]

    def machine(self, callbacks):
        start, end, off, _ = self.text
        m = uc.Uc(uc.UC_ARCH_ARM64, uc.UC_MODE_ARM)
        page = start & ~4095
        m.mem_map(page, (end - page + 4095) & ~4095)
        m.mem_write(start, self.data[off:off + end - start])
        m.mem_map(0x10000000, 0x10000)
        m.mem_map(0x1eda0a000, 0x2000)
        for addr in {x & ~4095 for x in callbacks if not start <= x < end}:
            m.mem_map(addr, 4096)
        # Model the function ABI in Unicorn. Check the original bytes
        # before substituting ordinary returns in private emulator memory.
        for pc in (0x1940b562c, 0x194099fa8, 0x1941303b4):
            self.assertEqual(bytes(m.mem_read(pc, 4)), bytes.fromhex('ff0f5fd6'))
            m.mem_write(pc, bytes.fromhex('c0035fd6'))

        def callback(machine, pc, size, context):
            self.visited.add(pc)
            if pc in callbacks:
                self.calls.append((pc, machine.reg_read(arm.UC_ARM64_REG_X0)))
                machine.reg_write(arm.UC_ARM64_REG_W0, callbacks[pc])
                machine.reg_write(arm.UC_ARM64_REG_PC, machine.reg_read(arm.UC_ARM64_REG_LR))

        m.hook_add(uc.UC_HOOK_CODE, callback)
        return m

    def execute(self, m, entry):
        stop = 0x1000f000
        self.calls = []
        self.visited = set()
        m.reg_write(arm.UC_ARM64_REG_SP, 0x1000e000)
        m.reg_write(arm.UC_ARM64_REG_LR, stop)
        m.reg_write(arm.UC_ARM64_REG_X0, 0x10001000)
        m.reg_write(arm.UC_ARM64_REG_X8, 0x10002000)
        m.emu_start(entry, stop, count=256)
        self.assertEqual(m.reg_read(arm.UC_ARM64_REG_PC), stop)
        self.assertEqual(m.reg_read(arm.UC_ARM64_REG_SP), 0x1000e000)
        return m.reg_read(arm.UC_ARM64_REG_X0)

    def test_version_selection(self):
        internal, version, profile, maximum = 0x19405fb7c, 0x198060ee0, 0x19805f600, 0x1940b5454
        cold = (0x19414fb7c, 0x19414fb90)
        results = {internal: 0, version: 0, profile: 0, maximum: 32029, cold[0]: 0, cold[1]: 0}
        m = self.machine(results)
        covered = set()
        for flag in (0, 1):
            results[internal] = flag
            for initialized in (False, True):
                for address in (0x1eda0afb8, 0x1eda0afc8):
                    m.mem_write(address, struct.pack('<q', -int(initialized)))
                for forced in (0, 31999):
                    m.mem_write(0x1eda0b0f8, struct.pack('<I', forced))
                    for use_device in (0, 1, 2):
                        m.mem_write(0x1eda0b0e8, bytes([use_device]))
                        for value in (0, 7, 8, 9999, 10000, 10001, 10002, 10003, 32022, 32023, 32024, 0xffffffff):
                            results[profile] = results[version] = value
                            actual = self.execute(m, 0x1940b5588)
                            covered.update(self.visited)
                            if forced:
                                expected = forced
                            elif use_device == 1:
                                expected = max(32023, struct.unpack('<i', struct.pack('<I', value))[0])
                            else:
                                expected = 32023 if value < 8 or 10000 <= value <= 10002 else 32029
                            self.assertEqual(actual, expected, (flag, initialized, forced, use_device, value))
                            self.assertEqual([pc for pc, _ in self.calls if pc in cold],
                                             list(cold[:1 if forced else 2]) if flag and not initialized else [])
                            for pc, arg in self.calls:
                                if pc in (version, profile):
                                    self.assertEqual(arg, 0x10001000)
                                if pc == maximum:
                                    self.assertEqual(arg, 0)
        self.assertEqual(set(range(0x1940b5588, 0x1940b5660, 4)) - covered, {0x1940b5648})

    def test_log_request_empty_results(self):
        m = self.machine({0x19405fb7c: 0})
        m.mem_write(0x10002000, b'\xff' * 24)
        self.assertEqual(self.execute(m, 0x194099c50), 0)
        self.assertIn(0x194099de4, self.visited)
        self.execute(m, 0x19412ffe0)
        self.assertIn(0x194130398, self.visited)
        self.assertEqual(bytes(m.mem_read(0x10002000, 24)), bytes(16) + b'\xff' * 8)
