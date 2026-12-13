"""Check the version maps and feature selectors against the two shipped GPU compilers."""

from pathlib import Path
import os
import struct
import sys
import unittest

import unicorn as uc
from unicorn import arm64_const as arm, x86_const as x86

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from air_intrinsics import Compiler, catalog, declaration_name, intersection_names, library_calls, query, resolve


class FeatureTests(unittest.TestCase):
    def test_instancing_modes_and_dependent_features(self):
        self.assertIsNone(declaration_name(0, 6))
        self.assertIsNone(declaration_name(0, 0x100))
        self.assertIsNone(declaration_name(0, 0x40))
        self.assertEqual(declaration_name(0, 0x41),
                         'air.release_intersection_result.intersection_function_buffer.user_data')
        self.assertIsNone(declaration_name(10, 2))
        self.assertIsNone(declaration_name(17, 4))
        self.assertEqual(declaration_name(17, 0x124),
                         'air.get_world_to_object_transform_intersection_result.multi_level_instancing.'
                         'world_space_data.instance_motion')
        self.assertIsNone(declaration_name(13, 16))
        self.assertEqual(declaration_name(15, 16), 'air.get_curve_parameter_intersection_result.curve_data')
        self.assertEqual(len(intersection_names()), 6168)


def machine(compiler):
    m = (uc.Uc(uc.UC_ARCH_ARM64, uc.UC_MODE_ARM) if compiler.arm else
         uc.Uc(uc.UC_ARCH_X86, uc.UC_MODE_64))
    for seg in compiler.segments:
        if seg['name'] not in ('__TEXT', '__DATA_CONST', '__AUTH_CONST'):
            continue
        start, off, size = (seg[key] for key in ('vmaddr', 'fileoff', 'filesize'))
        page = start & ~4095
        m.mem_map(page, (start - page + size + 4095) & ~4095)
        m.mem_write(start, compiler.data[off:off+size])
    return m


@unittest.skipUnless(os.environ.get('METAL_26B131_ARM64E') and os.environ.get('METAL_26B131_ROSETTA'),
                     'requires both 26B131 compiler splices and symbol surveys')
class CompilerTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        def load(key):
            base = Path(os.environ[key])
            return Compiler(base / 'lowering/libGPUCompilerImpl-32023.macho',
                            next((base / 'userspace-survey').glob('libGPUCompilerImpl.dylib-*.symbols.json')))

        cls.arm = load('METAL_26B131_ARM64E')
        cls.rosetta = load('METAL_26B131_ROSETTA')
        cls.index = catalog(cls.arm, cls.rosetta)

    def test_spelling_and_version_boundaries(self):
        self.assertEqual(sum(c['functions'] for c in self.index['versions'].values()), 132320)
        old = query(self.index, '2.2', local=6060)
        self.assertEqual(old['generic'], 19231)
        self.assertEqual(old['name'], 'air.set_stage_in_region_compute')
        self.assertIsNone(query(self.index, '2.2', name=old['name'] + '_command'))
        self.assertEqual(query(self.index, '2.9', generic=19231)['name'], old['name'] + '_command')
        self.assertIsNone(query(self.index, '2.6', generic=10341))
        self.assertEqual(query(self.index, '2.9', generic=10341)['kind'], 15)
        self.assertTrue(query(self.index, '1.6', local=1)['overloaded'])
        self.assertEqual(resolve(self.index, '2.9', 'air.simd_shuffle_up.u.i32')['generic'], 19304)
        self.assertEqual(resolve(self.index, '2.9', 'air.simd_shuffle_up.f32')['generic'], 19302)
        self.assertIsNone(resolve(self.index, '2.9', 'air.simd_shuffle_up.u'))
        self.assertIsNone(resolve(self.index, '2.9', 'air.wg.barrier.f32'))

    def test_declaration_and_predicate_inverse(self):
        # Enter after the prologues and stop at the virtual ID conversion.
        # Only generated names are legal inputs to the declaration selector.
        a, x = machine(self.arm), machine(self.rosetta)
        for row in self.index['functions']:
            if 'kind' not in row:
                continue
            kind, mask, generic = row['kind'], row['mask'], row['generic']
            a.reg_write(arm.UC_ARM64_REG_W2, kind)
            a.reg_write(arm.UC_ARM64_REG_W3, mask)
            a.emu_start(0x2286f1110, 0x2286f1148, count=90)
            self.assertEqual(a.reg_read(arm.UC_ARM64_REG_PC), 0x2286f1148)
            self.assertEqual(a.reg_read(arm.UC_ARM64_REG_W1), generic, row['name'])
            x.reg_write(x86.UC_X86_REG_EDX, kind)
            x.reg_write(x86.UC_X86_REG_ECX, mask)
            x.emu_start(0x7ffb1605a3ef, 0x7ffb1605a40d, count=90)
            self.assertEqual(x.reg_read(x86.UC_X86_REG_RIP), 0x7ffb1605a40d)
            self.assertEqual(x.reg_read(x86.UC_X86_REG_ESI), generic, row['name'])
        for value in range(0x2864, 0x4a93):
            kind = self.index['functions'][value-1].get('kind')
            x.reg_write(x86.UC_X86_REG_EAX, value)
            x.emu_start(0x7ffb15dc42cf, 0x7ffb15dc42f3, count=20)
            self.assertEqual(x.reg_read(x86.UC_X86_REG_RIP), 0x7ffb15dc42f3)
            self.assertEqual(x.reg_read(x86.UC_X86_REG_EAX), int(kind is not None))
            for test_kind in range(19):
                x.reg_write(x86.UC_X86_REG_EAX, value)
                x.reg_write(x86.UC_X86_REG_EBX, test_kind)
                x.emu_start(0x7ffb15dccbda, 0x7ffb15dccc5d, count=20)
                self.assertEqual(x.reg_read(x86.UC_X86_REG_RIP), 0x7ffb15dccc5d)
                self.assertEqual(x.reg_read(x86.UC_X86_REG_EAX), int(kind == test_kind), (value, test_kind))

    def rosetta_lookup(self):
        # Rosetta uses the three virtual methods in the recovered profile.
        # Supply scalar implementations of only the external C byte helpers.
        from keystone import Ks, KS_ARCH_X86, KS_MODE_64
        assembler = Ks(KS_ARCH_X86, KS_MODE_64)
        m = machine(self.rosetta)
        base, text, sp, stop = 0x100000, 0x101000, 0x10eff8, 0x10f000
        m.mem_map(base, 0x10000)
        m.mem_write(sp, struct.pack('<Q', stop))
        helpers = {
            0x7ffb169733c6: '''mov rcx, rdx
                xor eax, eax
                test rcx, rcx
                jz done
                mov eax, esi
                repne scasb
                lea rax, [rdi - 1]
                je done
                xor eax, eax
                done: ret''',
            0x7ffb169733cc: '''xor eax, eax
                mov rcx, rdx
                test rcx, rcx
                jz done
                repe cmpsb
                setne al
                done: ret''',
            0x7ffb16973414: '''xor eax, eax
                mov rcx, -1
                repne scasb
                not rcx
                lea rax, [rcx - 1]
                ret''',
            0x7ffb1697341a: '''xor eax, eax
                test rdx, rdx
                jz done
                next_byte: movzx eax, byte ptr [rdi]
                movzx ecx, byte ptr [rsi]
                sub eax, ecx
                jne done
                test ecx, ecx
                jz done
                inc rdi
                inc rsi
                dec rdx
                jnz next_byte
                done: ret''',
        }
        for i, (stub, assembly) in enumerate(helpers.items()):
            target = 0x20000000 + 0x100*i
            if i == 0:
                m.mem_map(target, 4096)
            # Keep the stubs six bytes wide and supply the indirect slots.
            stub_bytes = bytes(m.mem_read(stub, 6))
            self.assertEqual(stub_bytes[:2], b'\xff\x25')
            slot = stub + 6 + struct.unpack_from('<i', stub_bytes, 2)[0]
            if not any(lo <= slot <= hi-7 for lo, hi, _ in m.mem_regions()):
                m.mem_map(slot & ~4095, 4096)
            m.mem_write(slot, struct.pack('<Q', target))
            m.mem_write(target, bytes(assembler.asm(assembly, addr=target)[0]))

        def run(pc, arg, length=0):
            m.reg_write(x86.UC_X86_REG_RSP, sp)
            m.reg_write(x86.UC_X86_REG_RDI, base)
            m.reg_write(x86.UC_X86_REG_RSI, arg)
            m.reg_write(x86.UC_X86_REG_RDX, length)
            m.emu_start(pc, stop, count=100000)
            self.assertEqual(m.reg_read(x86.UC_X86_REG_RIP), stop)
            return m.reg_read(x86.UC_X86_REG_EAX)

        def find(name):
            m.mem_write(text, name + b'\0')
            return run(0x7ffb15dbe4a2, text, len(name))

        return m, run, find

    def arm_lookup(self):
        from keystone import Ks, KS_ARCH_ARM64, KS_MODE_LITTLE_ENDIAN
        assembler = Ks(KS_ARCH_ARM64, KS_MODE_LITTLE_ENDIAN)
        m = machine(self.arm)
        base, text, sp, stop = 0x100000, 0x101000, 0x10e000, 0x10f000
        m.mem_map(base, 0x10000)
        # Supply the four external byte operations. Use real lookup, name
        # search, overload bitmap and ID conversion instructions.
        helpers = {
            0x2301114c0: '''cbz x2, absent
                next_byte: ldrb w3, [x0]
                cmp w3, w1
                b.eq done
                add x0, x0, #1
                subs x2, x2, #1
                b.ne next_byte
                absent: mov x0, #0
                done: ret''',
            0x230111590: '''mov x2, x0
                mov x0, #0
                next_byte: ldrb w1, [x2, x0]
                cbz w1, done
                add x0, x0, #1
                b next_byte
                done: ret''',
        }
        for stub in (0x2301114d0, 0x2301115a0):
            end_of_string = 'cbz w3, done' if stub == 0x2301115a0 else ''
            helpers[stub] = f'''mov x5, x0
                mov w0, #0
                cbz x2, done
                next_byte: ldrb w3, [x5], #1
                ldrb w4, [x1], #1
                subs w0, w3, w4
                b.ne done
                {end_of_string}
                subs x2, x2, #1
                b.ne next_byte
                done: ret'''
        m.mem_map(0x230111000, 8192)
        for i, (stub, body) in enumerate(helpers.items()):
            target = 0x230112000 + 0x100*i
            m.mem_write(stub, bytes(assembler.asm(f'b {target:#x}', addr=stub)[0]))
            m.mem_write(target, bytes(assembler.asm(body, addr=target)[0]))
        # The isolated machine has ordinary pointers in place of dyld fixups.
        for pc, old, new in ((0x2286eef18, '7f2303d5', 'nop'), (0x2286eef8c, '301ac1da', 'nop'),
                             (0x2286eefa0, '10093fd7', 'blr x8'), (0x2286eefc4, 'ff0f5fd6', 'ret'),
                             (0x2287ce02c, '7f2303d5', 'nop'), (0x2287ce270, 'ff0f5fd6', 'ret')):
            self.assertEqual(m.mem_read(pc, 4).hex(), old)
            m.mem_write(pc, bytes(assembler.asm(new)[0]))

        def run(pc, arg, length=0):
            m.reg_write(arm.UC_ARM64_REG_SP, sp)
            m.reg_write(arm.UC_ARM64_REG_LR, stop)
            m.reg_write(arm.UC_ARM64_REG_X0, base)
            m.reg_write(arm.UC_ARM64_REG_X1, arg)
            m.reg_write(arm.UC_ARM64_REG_X2, length)
            m.emu_start(pc, stop, count=100000)
            self.assertEqual(m.reg_read(arm.UC_ARM64_REG_PC), stop)
            return m.reg_read(arm.UC_ARM64_REG_W0)

        def find(name):
            m.mem_write(text, name + b'\0')
            return run(0x2286eef18, text, len(name))

        return m, run, find

    def exercise_lookup(self, compiler, replay, all_names=False, calls=None):
        m, run, find = replay
        base = 0x100000
        for version, profile in compiler.profiles.items():
            addr = profile['names']
            entries = list(compiler.functions(version))
            pointers = [compiler.pointer(addr+8*i) for i in range(len(entries))]
            m.mem_write(addr, struct.pack(f'<{len(entries)}Q', *pointers))
            m.mem_write(base, struct.pack('<Q', profile['vtable']))
            m.mem_write(base+0x40, struct.pack('<QQ', addr, len(entries)))
            for slot, key in ((0x28, 'overloaded_pc'), (0x40, 'from_generic_pc'), (0x48, 'to_generic_pc')):
                m.mem_write(profile['vtable'] + slot, struct.pack('<Q', profile[key]))
            self.assertEqual(find(b'air'), 0)
            self.assertEqual(find(b'air.no_such_function'), 0)
            for generic, local, name, overloaded in entries if all_names else ():
                spelling = name.encode('ascii') + (b'.f32' if overloaded else b'')
                actual = find(spelling)
                self.assertEqual(actual, local, (version, spelling))
                self.assertEqual(run(profile['to_generic_pc'], actual), generic)
                self.assertEqual(run(profile['from_generic_pc'], generic), local)
            self.assertEqual(find(b'air.abs.s'), 0)
            self.assertEqual(find(b'air.abs.s.f32'), next(t[1] for t in entries if t[2] == 'air.abs.s'))
            self.assertEqual(run(profile['from_generic_pc'], 0), 0)
            self.assertEqual(run(profile['to_generic_pc'], 0), 0)
            if version == '2.2':
                self.assertEqual(find(b'air.set_stage_in_region_compute'), 6060)
                self.assertEqual(find(b'air.set_stage_in_region_compute_command'), 0)
            for spelling, local in (calls or {}).get(version, {}).items():
                self.assertEqual(find(spelling.encode('ascii')), local, spelling)

    def test_arm_name_lookup(self):
        self.exercise_lookup(self.arm, self.arm_lookup(), True)

    def test_rosetta_name_lookup(self):
        self.exercise_lookup(self.rosetta, self.rosetta_lookup(), True)

    @unittest.skipUnless(os.environ.get('METAL_26B131_LIBRARIES'), 'requires framework metallibs and llvmlite')
    def test_framework_calls(self):
        libraries = Path(os.environ['METAL_26B131_LIBRARIES'])
        doc = library_calls(self.index, sorted(libraries.glob('*.metallib')))
        records = [r for lib in doc['libraries'] for r in lib['records']]
        self.assertEqual({r['version'] for r in records}, {'2.9'})
        self.assertEqual((len(records), sum(len(r['calls']) for r in records)), (239, 10224))
        calls = {r['spelling']: r['local'] for r in doc['resolved']}
        self.assertEqual((len(calls), len(set(calls.values()))), (67, 59))
        self.exercise_lookup(self.arm, self.arm_lookup(), calls={'2.9': calls})
        self.exercise_lookup(self.rosetta, self.rosetta_lookup(), calls={'2.9': calls})

    @unittest.skipUnless(os.environ.get('AIR_RUNTIME_INVENTORY'), 'requires an air_runtime.py inventory')
    def test_runtime_spellings(self):
        import json
        doc = json.loads(Path(os.environ['AIR_RUNTIME_INVENTORY']).read_bytes())
        self.assertEqual(doc['totals']['containers'], 32)
        calls = {}
        for version, group in doc['registrations'].items():
            calls[version] = {name: row['local'] if row else 0 for name, row in group.items()}
        self.assertEqual(set(calls), {'2.8', '2.9'})
        self.assertEqual(calls['2.9']['air.agc_simdgroup_atomic_wait_yield'], 0)
        self.exercise_lookup(self.arm, self.arm_lookup(), calls=calls)
        self.exercise_lookup(self.rosetta, self.rosetta_lookup(), calls=calls)
