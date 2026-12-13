"""Check both recovered AIR intersection predicates over their full domains."""

from collections import Counter
from hashlib import sha256
import os
from pathlib import Path
import sys
import unittest

import unicorn as uc
from unicorn import arm64_const as arm

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from compiler_recovery import ARM
from instruction_map import sections
from metal_recovery import switch


@unittest.skipUnless(os.environ.get('METAL_26B131_ARM64E'), 'requires 26B131 compiler splice')
class IntersectionTests(unittest.TestCase):
    def test_predicate_agreement(self):
        data = (Path(os.environ['METAL_26B131_ARM64E']) / 'lowering/libGPUCompilerImpl-32023.macho').read_bytes()
        self.assertEqual(sha256(data).hexdigest(), ARM)
        text = sections(data)[1][0]
        start, end, off, _ = text
        m = uc.Uc(uc.UC_ARCH_ARM64, uc.UC_MODE_ARM)
        page = start & ~4095
        m.mem_map(page, (end - page + 4095) & ~4095)
        m.mem_write(start, data[off:off+end-start])
        any_result = switch(data, text, 0x22841449c, 0x2286f0f38, 8749)['targets']
        specific = switch(data, text, 0x22841cd50, 0x2286f0fe4, 8749)['targets']

        def run(pc, stop, value, kind=0):
            # Enter immediately after the virtual function-ID getter.
            m.reg_write(arm.UC_ARM64_REG_W0, value)
            m.reg_write(arm.UC_ARM64_REG_W19, kind)
            m.emu_start(pc, stop, count=32)
            self.assertEqual(m.reg_read(arm.UC_ARM64_REG_PC), stop)
            return m.reg_read(arm.UC_ARM64_REG_W0)

        kinds = Counter()
        for i in range(-1, len(any_result) + 1):
            value = i + 0x2865
            accepted = run(0x2286f0efc, 0x2286f0f40, value)
            in_table = 0 <= i < len(any_result)
            self.assertEqual(accepted, int(in_table and any_result[i] == 0x2286f0f3c))
            matches = [k for k in range(19) if run(0x2286f0fa8, 0x2286f1078, value, k)]
            self.assertEqual(len(matches), accepted, hex(value))
            if matches:
                self.assertLess(matches[0], 18)
                self.assertNotEqual(specific[i], 0x2286f1078)
                kinds.update(matches)
        self.assertEqual(set(kinds), set(range(18)))
        self.assertEqual(sum(kinds.values()), 6168)
