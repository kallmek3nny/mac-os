"""Replay the private AGX wait-yield registration and the Gen7 lowering decisions."""

from hashlib import sha256
import os
from pathlib import Path
import struct
import sys
import unittest

import capstone as cs
import unicorn as uc
from unicorn import arm64_const as arm, x86_const as x86

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from instruction_map import kc, sections
from metal_coverage import rosetta_switch, switch


ARM = '4efaea768df879f22735f41257d1028dec95a3da2cb30ab243ac99f60222d5c7'
ROSETTA = 'd3a5fae7501f2ebf86868d0daaadb7399f6286810d2bd8ed26e19314e6b57a94'
BASE = 0x100000
STOP = BASE + 0xf000


def put(m, addr, *words):
    m.mem_write(addr, struct.pack(f'<{len(words)}Q', *words))


@unittest.skipUnless(os.environ.get('METAL_26B131_ARM64E') and os.environ.get('METAL_26B131_ROSETTA'),
                     'requires both Golden Gate AGXCompilerCore splices')
class YieldTests(unittest.TestCase):
    def load(self, native):
        var = 'METAL_26B131_ARM64E' if native else 'METAL_26B131_ROSETTA'
        data = (Path(os.environ[var]) / 'lowering/AGXCompilerCore.macho').read_bytes()
        self.assertEqual(sha256(data).hexdigest(), ARM if native else ROSETTA)
        m = (uc.Uc(uc.UC_ARCH_ARM64, uc.UC_MODE_ARM) if native else
             uc.Uc(uc.UC_ARCH_X86, uc.UC_MODE_64))
        m.mem_map(BASE, 0x10000)
        for seg in kc.parse_image(data, 0)['segments']:
            if seg['name'] not in ('__TEXT', '__AUTH_CONST', '__DATA_CONST'):
                continue
            start, off, length = (seg[k] for k in ('vmaddr', 'fileoff', 'filesize'))
            page = start & ~4095
            m.mem_map(page, (start + length - page + 4095) & ~4095)
            m.mem_write(start, data[off:off + length])
        return m

    def test_registration_and_virtual_slots(self):
        for native, entry, prior, insert, vtable, default, override in (
                (True, 0x22943bb88, 0x22942cbb0, 0x2292e1c98, 0x26bbd20c0, 0x2292e0750, 0x2292e02d0),
                (False, 0x7ffb16b47338, 0x7ffb16b3796c, 0x7ffb169f0c7a, 0x7ffb417263a0,
                 0x7ffb169ef640, 0x7ffb169ef1cc)):
            m = self.load(native)
            names = []
            stack = BASE + 0xe000
            if native:
                regs = (arm.UC_ARM64_REG_X0, arm.UC_ARM64_REG_X1, arm.UC_ARM64_REG_X2)
                m.reg_write(arm.UC_ARM64_REG_SP, stack)
                m.reg_write(arm.UC_ARM64_REG_LR, STOP)
                for offset, word in ((0, '7f2303d5'), (0x44, '3002c1da'), (0x84, '3002c1da'), (0x9c, 'ff0f5fd6')):
                    self.assertEqual(m.mem_read(entry + offset, 4).hex(), word)
                    m.mem_write(entry + offset, bytes.fromhex('c0035fd6' if offset == 0x9c else '1f2003d5'))
            else:
                regs = (x86.UC_X86_REG_RDI, x86.UC_X86_REG_RSI, x86.UC_X86_REG_RDX)
                put(m, stack - 8, STOP)
                m.reg_write(x86.UC_X86_REG_RSP, stack - 8)
            m.reg_write(regs[1], BASE + 0x200)

            def capture(machine, pc, size, user):
                if pc == insert:
                    owner, ptr, length = [machine.reg_read(reg) for reg in regs]
                    self.assertEqual(owner, BASE + 0x200)
                    self.assertIn(length, (15, 31))
                    names.append(bytes(machine.mem_read(ptr, length)))
                    put(machine, BASE, BASE + 0x1000 * len(names))
                    machine.reg_write(arm.UC_ARM64_REG_X0 if native else x86.UC_X86_REG_RAX, BASE)
                if native:
                    machine.reg_write(arm.UC_ARM64_REG_PC, machine.reg_read(arm.UC_ARM64_REG_LR))
                else:
                    self.return_x86(machine)

            for target in (prior, insert):
                m.hook_add(uc.UC_HOOK_CODE, capture, None, target, target)
            m.emu_start(entry, STOP, count=100)
            self.assertEqual(m.reg_read(arm.UC_ARM64_REG_PC if native else x86.UC_X86_REG_RIP), STOP)
            self.assertEqual(names, [b'yield_simdgroup', b'agc_simdgroup_atomic_wait_yield'])
            for i, selector in enumerate((3, 5), 1):
                mode, member, adjust, tag, flags = struct.unpack('<I4xQQIH', m.mem_read(BASE + i*4096 + 8, 30))
                self.assertEqual((mode, adjust, tag, flags), (1, 0, selector, 0))
            if native:
                self.assertEqual(member, 0x2292d6794)
                # MOV X17,#0x160 in the pointer-to-member thunk.
                word, = struct.unpack('<I', m.mem_read(member+16, 4))
                self.assertEqual(word, 0xd2800011 | (0x160 << 5))
            else:
                self.assertEqual(member - 1, 0x160)
            # Base, Gen2, Gen3, Gen5 and Gen6 inherit the null implementation.
            # Gen7 and Gen8 point to the same conditional builder.
            for i in range(7):
                low, = struct.unpack('<I', m.mem_read(vtable + 0x258*i + 16 + 0x160, 4))
                self.assertEqual(low + (0x180000000 if native else 0x7ffb00000000),
                                 default if i < 5 else override)

    def test_replacement_dispatch(self):
        path = Path(os.environ['METAL_26B131_ROSETTA']) / 'lowering/AGXCompilerCore.macho'
        data = path.read_bytes()
        self.assertEqual(sha256(data).hexdigest(), ROSETTA)
        text = sections(data)[1][0]
        decoder = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_64)
        decoder.detail = True
        table = rosetta_switch(decoder, data, text, 0x7ffb169e6ea0, 0x7ffb169e6a09, 10,
                               0x7ffb169e69fb, 0x7ffb169e69f4)
        self.assertEqual(table['targets'][4], 0x7ffb169e6a34)
        off = text[2] + 0x7ffb16983716 - text[0]
        self.assertEqual(data[off:off+6], bytes(6))
        m = self.load(False)
        frame, owner, descriptor, builder, vtable = (BASE + i*4096 for i in range(1, 6))
        put(m, frame-0x98, owner, 0x1111, 0x2222)
        put(m, owner + 0x228, builder)
        put(m, descriptor+8, 0x161, 0)
        put(m, builder, vtable)
        for target in (0x7ffb169ef640, 0x7ffb169ef1cc):
            put(m, vtable + 0x160, target)
            m.reg_write(x86.UC_X86_REG_RBP, frame)
            m.reg_write(x86.UC_X86_REG_R8, descriptor)
            m.reg_write(x86.UC_X86_REG_RAX, 4)
            m.reg_write(x86.UC_X86_REG_RSP, BASE + 0xe000)
            m.emu_start(table['address'], target, count=32)
            self.assertEqual(m.reg_read(x86.UC_X86_REG_RIP), target)
            self.assertEqual([m.reg_read(reg) for reg in (x86.UC_X86_REG_RDI, x86.UC_X86_REG_RSI,
                                                          x86.UC_X86_REG_RDX)], [builder, 0x1111, 0x2222])
            if target == 0x7ffb169ef640:
                m.emu_start(target, 0x7ffb169e6a66, count=8)
                self.assertEqual(m.reg_read(x86.UC_X86_REG_RIP), 0x7ffb169e6a66)
                self.assertEqual(m.reg_read(x86.UC_X86_REG_RAX), 0)
        path = Path(os.environ['METAL_26B131_ARM64E']) / 'lowering/AGXCompilerCore.macho'
        data = path.read_bytes()
        self.assertEqual(sha256(data).hexdigest(), ARM)
        arm_table = switch(data, sections(data)[1][0], 0x22925c660, 0x2292d6de0, 10)
        self.assertEqual(len(set(arm_table['targets'])), 10)

    @staticmethod
    def return_x86(machine):
        sp = machine.reg_read(x86.UC_X86_REG_RSP)
        pc, = struct.unpack('<Q', machine.mem_read(sp, 8))
        machine.reg_write(x86.UC_X86_REG_RSP, sp + 8)
        machine.reg_write(x86.UC_X86_REG_RIP, pc)

    def test_policy_rounding(self):
        m = self.load(False)
        upper = bytes.fromhex('0102030405060708090a0b0c')
        for pc in (0x7ffb16982f91, 0x7ffb169835fd):
            self.assertEqual(bytes(m.mem_read(pc, 6)), bytes.fromhex('660f3a0ac00a'))
            for value, expected in ((-1.25, -1.0), (2.125, 3.0), (3.0, 3.0)):
                with self.subTest(pc=hex(pc), value=value):
                    raw = struct.pack('<f', value) + upper
                    m.reg_write(x86.UC_X86_REG_XMM0, int.from_bytes(raw, 'little'))
                    m.reg_write(x86.UC_X86_REG_MXCSR, 0x1f80)
                    m.emu_start(pc, pc + 6, count=1)
                    self.assertEqual(m.reg_read(x86.UC_X86_REG_RIP), pc + 6)
                    result = m.reg_read(x86.UC_X86_REG_XMM0).to_bytes(16, 'little')
                    self.assertEqual(result, struct.pack('<f', expected) + upper)
                    self.assertEqual(m.reg_read(x86.UC_X86_REG_MXCSR) & 0x20, 0)

    def test_gen7_call_arguments(self):
        m = self.load(False)
        builder, device, vt, callback = BASE, BASE + 0x1000, BASE + 0x2000, BASE + 0x3000
        block, function, generated = BASE + 0x4000, BASE + 0x5000, BASE + 0x6000
        put(m, builder+0x460, device)
        put(m, builder+0x38, block)
        put(m, block+0x38, 0x1234)
        put(m, device, vt)
        put(m, vt+0x98, callback)
        put(m, generated+0x18, 0x5678)
        # Model the external stack guard slot and the IRBuilder calls.
        slot = 0x7ffb169ef1cc + 0x24 + 0x29704b90
        m.mem_map(slot & ~4095, 4096)
        put(m, slot, BASE + 0x8000)
        put(m, BASE + 0x8000, 0x1122334455667788)
        calls = []
        support = False

        def model(machine, pc, size, user):
            args = [machine.reg_read(r) for r in (x86.UC_X86_REG_RDI, x86.UC_X86_REG_RSI,
                                                  x86.UC_X86_REG_RDX, x86.UC_X86_REG_RCX,
                                                  x86.UC_X86_REG_R8)]
            calls.append(pc)
            result = 0
            if pc == callback:
                self.assertEqual(args[0], device)
                result = int(support)
            elif pc == 0x7ffb16c579dc:
                put(machine, args[0], 0)
            elif pc == 0x7ffb16982272:
                self.assertEqual(args[:3], [0x1234, 4, builder])
                result = generated
            elif pc == 0x7ffb16976ac6:
                self.assertEqual(args[:3], [builder + 8, 0x5678, generated])
                self.assertEqual(args[4], 2)
                self.assertEqual(struct.unpack('<QQ', machine.mem_read(args[3], 16)), (0x1111, 0x2222))
                result = 0x9876
            elif pc == 0x7ffb16c57d06:
                self.assertEqual(args[0], 96)
                result = function
            elif pc == 0x7ffb16c57bc8:
                self.assertEqual(args[:3], [device + 0x678, function, 94])
                self.assertIn(b'SIMDGroupParallelForwardProgress', bytes(machine.mem_read(function, 94)))
            machine.reg_write(x86.UC_X86_REG_RAX, result)
            self.return_x86(machine)

        for pc in (callback, 0x7ffb16c579dc, 0x7ffb16982272, 0x7ffb169943c8, 0x7ffb16976ac6,
                   0x7ffb16c57d06, 0x7ffb16c57bc8, 0x7ffb16c57cf4):
            m.hook_add(uc.UC_HOOK_CODE, model, None, pc, pc)
        for support in (False, True):
            calls.clear()
            m.mem_write(builder+0x470, b'\1')
            m.mem_write(device+0x13, b'\0')
            sp = BASE + 0xeff8
            put(m, sp, STOP)
            for reg, value in ((x86.UC_X86_REG_RSP, sp), (x86.UC_X86_REG_RDI, builder),
                               (x86.UC_X86_REG_RSI, 0x1111), (x86.UC_X86_REG_RDX, 0x2222)):
                m.reg_write(reg, value)
            m.emu_start(0x7ffb169ef1cc, STOP, count=200)
            self.assertEqual(m.reg_read(x86.UC_X86_REG_RIP), STOP)
            self.assertEqual(m.reg_read(x86.UC_X86_REG_RAX), 0x9876 if support else 0)
            self.assertEqual(m.mem_read(device+0x13, 1)[0], int(support))
            self.assertEqual(m.mem_read(builder+0x470, 1)[0], int(support))
            self.assertEqual(calls.count(0x7ffb16976ac6), int(support))
            self.assertEqual(calls.count(0x7ffb16c57bc8), int(not support))
