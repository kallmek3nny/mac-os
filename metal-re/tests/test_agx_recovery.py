"""Check driver recovery boundaries, cleanup edges and the G13G setBytes ABI."""

from hashlib import sha256
import os
from pathlib import Path
import struct
import sys
import unittest

import unicorn as uc
from unicorn import arm64_const as arm

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from agx_recovery import G13G, checked_blocks, split_gaps, trace_cleanup
from instruction_map import sections


class CleanupTests(unittest.TestCase):
    def test_multiple_records_inside_one_gap(self):
        spans = list(split_gaps([(12, 36, 100, 'text')], [4, 12, 16, 28, 36]))
        self.assertEqual(spans, [(12, 16), (16, 28), (28, 36)])

    def test_direct_and_conditional_transfers(self):
        # CBZ X0,+8 / RET / RETAB. Both successors must be checked.
        raw = bytes.fromhex('400000b4 c0035fd6 ff0f5fd6')
        text = (0x1000, 0x100c, 0, 'text')
        blocks = [dict(owner=0x900, pads={0x1000: []})]
        paths = trace_cleanup(raw, text, bytes([1, 1, 1]), blocks)
        self.assertEqual(paths[0x1000]['exits'], {'0x1004': 'ret', '0x1008': 'retab'})
        for state in (0, 2):
            with self.subTest(state=state), self.assertRaisesRegex(ValueError, 'leaves mapped code'):
                trace_cleanup(raw, text, bytes([1, 1, state]), blocks)

    def test_unknown_exit_and_unowned_pad(self):
        # A returning call to objc_release must have an existing successor.
        pc = 0x25002d1bc
        data = bytes.fromhex('01000094 c0035fd6')
        text = (pc, pc + 8, 0, 'text')
        site = (pc - 40, pc - 8, 4, 0)
        args = (data, text, [(pc, pc + 4)], [], {})
        marks = bytes(4) + bytes([3, 1, 1, 1])
        block, = checked_blocks(*args, {pc: [site]}, {}, marks)
        self.assertEqual(block['continuation'], pc + 4)
        self.assertEqual(block['owner'], pc - 40)
        with self.assertRaisesRegex(ValueError, 'exit'):
            checked_blocks(*args, {pc: [site]}, {}, bytes(8))
        with self.assertRaisesRegex(ValueError, 'ambiguous'):
            checked_blocks(*args, {pc: [site, (pc - 80, pc - 16, 8, 0)]}, {}, marks)
        with self.assertRaisesRegex(ValueError, 'entry evidence'):
            checked_blocks(*args, {}, {}, marks)

    def test_switch_ownership(self):
        table = {0x1000: dict(branch=0x1004, targets=[0x1000])}
        with self.assertRaisesRegex(ValueError, 'unresolved switch'):
            checked_blocks(bytes(8), (0x1000, 0x1008, 0, 'text'), [(0x1000, 0x1004)],
                           [0x1000], {}, {}, table, bytes(4) + bytes([4, 1, 1, 1]))


@unittest.skipUnless(os.environ.get('METAL_26B131_ARM64E'), 'requires 26B131 G13G splice')
class EncoderTests(unittest.TestCase):
    def test_set_bytes(self):
        data = (Path(os.environ['METAL_26B131_ARM64E']) / 'AGXMetal13_3.macho').read_bytes()
        self.assertEqual(sha256(data).hexdigest(), G13G)
        start, _, off, _ = sections(data)[1][0]
        entry, copy = 0x2487399f8, 0x25002cfd0
        pos = off + entry - start
        m = uc.Uc(uc.UC_ARCH_ARM64, uc.UC_MODE_ARM)
        m.mem_map(entry & ~4095, 4096)
        m.mem_write(entry, data[pos:pos+156])
        m.mem_map(copy & ~4095, 4096)
        # External virtual methods supply a four-word result through X8.
        # Check each substituted authentication instruction on the private copy.
        for pc, old, new in ((entry, '7f2303d5', '1f2003d5'),
                             (0x248739a2c, '301ac1da', '1f2003d5'), (0x248739a44, '30093fd7', '20013fd6'),
                             (0x248739a68, '301ac1da', '1f2003d5'), (0x248739a7c, '10093fd7', '00013fd6'),
                             (0x248739a90, 'ff0f5fd6', 'c0035fd6')):
            self.assertEqual(m.mem_read(pc, 4).hex(), old)
            m.mem_write(pc, bytes.fromhex(new))
        base, stack, stop = 0x100000, 0x10e000, 0x10f000
        source, dest, vt = base + 0x1000, base + 0x2000, base + 0x3000
        reserve, bind = base + 0x4000, base + 0x5000
        m.mem_map(base, 0x10000)
        m.mem_write(base, struct.pack('<Q', vt))
        m.mem_write(vt, struct.pack('<4Q', 0, reserve, 0, bind))
        args = [getattr(arm, f'UC_ARM64_REG_X{i}') for i in range(4)]
        events = []

        def capture(machine, pc, size, user):
            events.append(pc)
            a, b, c, d = (machine.reg_read(r) for r in args)
            if pc == reserve:
                self.assertEqual((a, b, c), (base, length, 0))
                out = machine.reg_read(arm.UC_ARM64_REG_X8)
                machine.mem_write(out, struct.pack('<4Q', dest, 0xdeadbeef, 0x1aabbccdd, 0x222233334444))
            elif pc == copy:
                self.assertEqual((a, b, c), (dest, source, length))
                if c:
                    machine.mem_write(a, bytes(machine.mem_read(b, c)))
            else:
                self.assertEqual((a, b, c, d), (base, 0x1aabbccdd, 0x222233334444, index))
                self.assertEqual(machine.mem_read(dest-1, length+2), b'\xaa' + payload + b'\xaa')
            # Clobber volatile argument registers between calls.
            for reg in args:
                machine.reg_write(reg, 0xfeed)
            machine.reg_write(arm.UC_ARM64_REG_PC, machine.reg_read(arm.UC_ARM64_REG_LR))

        for target in (reserve, copy, bind):
            m.hook_add(uc.UC_HOOK_CODE, capture, None, target, target)
        for length, index in ((0, 0), (1, 7), (31, 0x100000003), (257, 19)):
            events.clear()
            payload = bytes(i % 251 for i in range(length))
            m.mem_write(source, payload + b'\x55')
            m.mem_write(dest-1, b'\xaa' * (length+2))
            for reg, value in zip(args, (base, source, length, index)):
                m.reg_write(reg, value)
            m.reg_write(arm.UC_ARM64_REG_SP, stack)
            m.reg_write(arm.UC_ARM64_REG_LR, stop)
            m.emu_start(entry, stop, count=64)
            self.assertEqual(m.reg_read(arm.UC_ARM64_REG_PC), stop)
            self.assertEqual(m.reg_read(arm.UC_ARM64_REG_SP), stack)
            self.assertEqual(events, [reserve, copy, bind])
