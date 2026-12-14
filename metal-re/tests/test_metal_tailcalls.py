"""Check the arm64e call ABI, line evidence and shipped Metal feature table."""

from collections import Counter
import os
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from metal_features import DEVICE, Replay, replay
from metal_tailcalls import branch, declaration, tail_lines


class TailTests(unittest.TestCase):
    def test_selector_uses_x1_not_the_first_argument(self):
        selector = 'supportsFamily:withFamilyArray:count:'
        methods = {(selector, 'B40@0:8q16r^q24Q32')}
        proto = declaration(methods, stub=True)
        self.assertIn('send@<W0>', proto)
        self.assertIn('receiver@<X0>', proto)
        self.assertNotIn('@<X1>', proto)
        for arg in ('arg1@<X2>', 'arg2@<X3>', 'arg3@<X4>'):
            self.assertIn(arg, proto)
        self.assertIn('void *cmd', declaration(methods))

    def test_ambiguous_or_unsupported_abi(self):
        self.assertIsNone(declaration({('hash', 'Q16@0:8'), ('hash', '^{?=[32C]}16@0:8')}))
        for sel, encoding in [('set:', 'v20@0:8f16'), ('set:', 'v32@0:8{Range=QQ}16'),
                              ('set:', 'v16@0:8'), ('set:', 'v24@0:8^{bad16'),
                              ('set:', 'v24@0:8^Q16Q24'), ('set:', 'v24@0@8Q16'),
                              ('set:::::::', 'v72@0:8Q16Q24Q32Q40Q48Q56Q64')]:
            with self.subTest(encoding=encoding):
                self.assertIsNone(declaration({(sel, encoding)}, stub=True))

    def test_tail_requires_branch_and_matching_name(self):
        self.assertEqual(branch(0x1000, 0x17ffffff), ('b', 0xffc))
        self.assertEqual(branch(0x1000, 0x94000001), ('bl', 0x1004))
        with self.assertRaises(ValueError):
            branch(0x1000, 0xd65f03c0)
        row = [0x1000, 'ffffff17', 'b', '#0xffc', 0x1000, [1]]
        args = ([row], {0x1000: 0xffc}, {0xffc: ('send_newEvent', None)})
        code = ['return send_newEvent(receiver: self);']
        self.assertEqual(next(tail_lines(code, *args))[-1], [1])
        self.assertEqual(next(tail_lines(['if (x)', *code], *args))[-1], [])
        for line in ('send_newEventWithOptions_(self, 0);', 'other_send_newEvent(self);'):
            with self.assertRaisesRegex(ValueError, 'missing'):
                list(tail_lines([line], *args))
        row[1] = 'ffffff97'
        with self.assertRaisesRegex(ValueError, 'changed'):
            list(tail_lines(code, *args))


@unittest.skipUnless(os.environ.get('METAL_26B131_ARM64E') and os.environ.get('METAL_26B131_CALLS'),
                     'requires Metal splice, surveys and call inventory')
class FeatureTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.inputs = Path(os.environ['METAL_26B131_ARM64E']), Path(os.environ['METAL_26B131_CALLS'])
        rosetta = os.environ.get('METAL_26B131_ROSETTA')
        cls.report = replay(*cls.inputs, Path(rosetta) if rosetta else None)

    def test_profile_preserves_prior_value(self):
        profiles = self.report['profiles']
        self.assertEqual([profiles[str(i)] for i in (1, 2, 3, 4)], ['AGX', 'preserved', 'preserved', 'AGX'])
        self.assertEqual([profiles[str(i)] for i in range(30002, 30005)], ['AGX', 'preserved', 'AGX'])
        self.assertEqual({p for p, value in profiles.items() if value == 'nonAGX'}, {'10000', '10001', '10002'})

    def test_feature_table_and_dispatch(self):
        rows = self.report['predicates']
        self.assertEqual(len(rows), 239)
        if 'rosetta_runs' in self.report:
            self.assertEqual(self.report['runs'], self.report['rosetta_runs'])
            self.assertEqual(len({r['rosetta_entry'] for r in rows.values()}), 239)
        self.assertEqual(len({r['label'] for r in rows.values()}), 237)
        self.assertEqual([rows['familySupports'+s]['index'] for s in
                          ('32bpcMSAATextures', '32BitMSAA', 'YCBCRFormats', 'YCBCRFormatsPQ')], [22, 23, 135, 136])
        barrier = rows['familySupportsComputeMemoryBarrier']
        self.assertEqual((barrier['index'], barrier['AGX']['id'], barrier['nonAGX']['id']), (1, 1001, 2001))
        self.assertEqual(rows['familySupportsAtomicWaitNotify']['AGX']['id'], 1011)
        self.assertEqual(rows['familySupportsRayTracingTraversalMetrics']['AGX']['selectors'],
                         ['supportsRaytracing', 'requiresRaytracingEmulation'])
        # A zero requirement can still dispatch a message or test a tier.
        zero = Counter(r['nonAGX']['kind'] for r in rows.values() if r['nonAGX']['requirement'] == 0)
        self.assertEqual(zero, dict(family=131, send=10, tier=3, false=7, **{'and': 1}))

    def test_forwarded_event_options(self):
        m = Replay(*self.inputs)
        for options in (0, 1, 1 << 32, (1 << 64)-1):
            returned, events = m.run(0x194066290, 0, (0x123456789,), receiver=DEVICE, argument=options)
            self.assertEqual(returned, 0x123456789)
            self.assertEqual(events, [('newSharedEventWithOptions:', [options])] if options else [('newEvent', [])])

    def test_compiler_connection_manager(self):
        import unicorn as uc
        from unicorn import arm64_const as reg
        from metal_features import STACK, STOP

        replay = Replay(*self.inputs)
        m = replay.m
        self.assertEqual(m.mem_read(0x1940c2e54, 4).hex(), 'ff0f5fd6')
        m.mem_write(0x1940c2e54, bytes.fromhex('c0035fd6'))
        once, abort = 0x198104430, 0x1981043a0
        self.assertEqual(once >> 12, replay.super_init >> 12)
        slots = {3802: 0x310, 3902: 0x320, 32023: 0x330, 32024: 0x340}
        events = []

        def helper(machine, pc, size, context):
            if pc == abort:
                events.append('abort')
                machine.reg_write(reg.UC_ARM64_REG_PC, STOP)
                return
            guard = machine.reg_read(reg.UC_ARM64_REG_X0)
            events.append(guard)
            machine.mem_write(guard-8, struct.pack('<Q', 0x100000000+version))
            machine.reg_write(reg.UC_ARM64_REG_PC, machine.reg_read(reg.UC_ARM64_REG_LR))

        for stub in (once, abort):
            m.hook_add(uc.UC_HOOK_CODE, helper, None, stub, stub)
        for version in (*slots, 0, 32022, 32025):
            for device in (0, DEVICE):
                for initialized in (False, True):
                    events.clear()
                    if version in slots:
                        slot = 0x1eb8bf000 + slots[version]
                        m.mem_write(slot, struct.pack('<Qq', version, -int(initialized)))
                    replay.trace, replay.reply, replay.forward = [], [0x123456789], {}
                    m.reg_write(reg.UC_ARM64_REG_X0, device)
                    m.reg_write(reg.UC_ARM64_REG_X1, version)
                    m.reg_write(reg.UC_ARM64_REG_LR, STOP)
                    m.reg_write(reg.UC_ARM64_REG_SP, STACK)
                    m.emu_start(0x1940c2d80, STOP, count=100)
                    self.assertEqual(m.reg_read(reg.UC_ARM64_REG_PC), STOP)
                    if not device and version not in slots:
                        self.assertEqual(events, ['abort'])
                        continue
                    self.assertEqual(m.reg_read(reg.UC_ARM64_REG_SP), STACK)
                    self.assertEqual(events, [] if device or initialized else [slot+8])
                    self.assertEqual(replay.trace, [('getCompilerConnectionManager:', [version])] if device else [])
                    expected = 0x123456789 if device else version + (0 if initialized else 0x100000000)
                    self.assertEqual(m.reg_read(reg.UC_ARM64_REG_X0), expected)
