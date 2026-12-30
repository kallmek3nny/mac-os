"""Unit and live-archive verification tests for tools/match_decomp.py and decomp/."""

import json
import os
from pathlib import Path
import struct
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import match_decomp as md


def _have_clang_and_inputs():
    try:
        md.find_clang()
    except FileNotFoundError:
        return False
    manifest = json.loads((ROOT / 'decomp' / 'manifest.json').read_text(encoding='utf8'))
    inp_root = Path(os.environ.get('METAL_CORPUS_INPUTS', manifest.get('default_inputs_root', '')))
    return inp_root.is_dir() and (inp_root / manifest['units'][0]['target_image']).is_file()


class MatchDecompUnitTests(unittest.TestCase):
    def test_check_pure_source_accepts_all_decomp_sources(self):
        sources = (
            sorted((ROOT / 'decomp').glob('*.c'))
            + sorted((ROOT / 'decomp').glob('*.cpp'))
            + sorted((ROOT / 'decomp').glob('*.m'))
            + sorted((ROOT / 'decomp').glob('*.mm'))
        )
        self.assertGreaterEqual(len(sources), 205)
        for src in sources:
            md.check_pure_source(src)

    def test_check_pure_source_rejects_inline_asm_and_directives(self):
        with tempfile.TemporaryDirectory() as tmp:
            tdir = Path(tmp)
            clean = tdir / 'clean.c'
            clean.write_text('/* asm .inst .byte */\n// __asm__\nint f(void) { return 42; }\n', encoding='utf8')
            md.check_pure_source(clean)

            for idx, snippet in enumerate([
                'void f(void) { asm("nop"); }\n',
                'void f(void) { __asm__ volatile("ret"); }\n',
                'void f(void) { __asm("bti c"); }\n',
                'const char *s = ".inst 0xd503201f";\n',
                'const char *s = ".byte 0x1f";\n',
                'const char *s = ".word 0x1234";\n',
                'const char *s = ".long 0xd503201f";\n',
            ]):
                bad = tdir / f'bad_{idx}.c'
                bad.write_text(snippet, encoding='utf8')
                with self.assertRaises(ValueError, msg=f'failed to reject: {snippet!r}'):
                    md.check_pure_source(bad)

    def test_differences_after_an_undecoded_word_are_not_lost(self):
        # A whole-buffer disassembler can silently stop at 0xffffffff.
        prefix = struct.pack('<2I', 0xd503201f, 0xffffffff)
        compiled = prefix + struct.pack('<I', 0xd65f03c0)
        target = prefix + struct.pack('<I', 0xd503201f)
        for mode in ('raw', 'reloc'):
            result = md.compare_arm64(compiled, target, {}, mode)
            self.assertFalse(result['exact'])
            self.assertEqual(result['target_insns'], 3)
            self.assertEqual(result['inst_matched_insns'], 2)
            self.assertEqual(result['diffs'][0][0], 8)
            self.assertFalse(md.compare_arm64(prefix, compiled, {}, mode)['exact'])
            self.assertFalse(md.compare_arm64(compiled, prefix, {}, mode)['exact'])
        for data in (b'', compiled[:-1]):
            with self.assertRaises(ValueError):
                md.compare_arm64(data, data, {})

    def test_only_matching_macho_relocation_kinds_allow_immediate_changes(self):
        for cw, tw, valid, wrong in [
            (0x94000000, 0x94000123, 2, 4),  # BL needs BRANCH26
            (0x90000008, 0xb0000008, 3, 2),  # ADRP needs PAGE21
            (0xf9400101, 0x91354101, 6, 5),  # GOT_LOAD_PAGEOFF12 relaxation
            (0xb9800103, 0xb98a0903, 4, 6),  # LDRSW is not a GOT pointer load
        ]:
            c, t = struct.pack('<I', cw), struct.pack('<I', tw)
            self.assertTrue(md.compare_arm64(c, t, {0: valid}, 'reloc')['exact'])
            self.assertFalse(md.compare_arm64(c, t, {0: wrong}, 'reloc')['exact'])

    def test_manifest_ranges_are_distinct_and_partitioned(self):
        seen = set()
        for name in ('manifest', 'single_instruction_manifest', 'near_match_manifest'):
            data = json.loads((ROOT / 'decomp' / (name + '.json')).read_text(encoding='utf8'))
            for unit in data['units']:
                self.assertRegex(unit['image_sha256'], r'^[0-9a-f]{64}$')
                for fn in unit['functions']:
                    size = fn['target_size']
                    if name == 'single_instruction_manifest':
                        self.assertEqual(size, 4)
                    else:
                        self.assertGreaterEqual(size, 8)
                    if name == 'near_match_manifest':
                        self.assertGreater(fn['min_match_pct'], 0)
                    else:
                        self.assertNotIn('min_match_pct', fn)
                    address = int(fn['target_entry'], 0)
                    for off in range(0, size, 4):
                        key = (unit['image_sha256'], address + off)
                        self.assertNotIn(key, seen)
                        seen.add(key)

    def test_compare_arm64_raw_reloc_and_ld64_relaxation_controls(self):
        # adrp x0, #0 ; add x0, x0, #0 ; str x0, [x9] ; ret
        c_bytes = struct.pack('<4I', 0x90000000, 0x91000000, 0xf9000120, 0xd65f03c0)
        # adrp x0, #0x1000 ; add x0, x0, #0x40 ; str x0, [x9, #0xe88] ; ret
        t_bytes = struct.pack('<4I', 0xb0000000, 0x91010000, 0xf9074520, 0xd65f03c0)

        raw_res = md.compare_arm64(c_bytes, t_bytes, {0: 3, 4: 4, 8: 4}, mode='raw')
        self.assertFalse(raw_res['exact'])
        self.assertEqual(raw_res['raw_matched_insns'], 1)

        rel_res = md.compare_arm64(c_bytes, t_bytes, {0: 3, 4: 4, 8: 4}, mode='reloc')
        self.assertTrue(rel_res['exact'])
        self.assertEqual(rel_res['inst_matched_insns'], 4)

        # Missing relocation metadata at offset 8 must reject the str imm12 diff.
        no_rel = md.compare_arm64(c_bytes, t_bytes, {0: 3, 4: 4}, mode='reloc')
        self.assertFalse(no_rel['exact'])
        self.assertEqual(no_rel['inst_matched_insns'], 3)

        # Wrong destination register on add must fail even with reloc.
        wrong_reg = struct.pack('<4I', 0xb0000000, 0x91010001, 0xf9074520, 0xd65f03c0)
        bad_reg = md.compare_arm64(c_bytes, wrong_reg, {0: 3, 4: 4, 8: 4}, mode='reloc')
        self.assertFalse(bad_reg['exact'])

        # Apple ld64 / dyld_shared_cache 64-bit GOT/ObjC-ref ldr -> add relaxation:
        # ldr x1, [x8] (0xf9400101) relaxed to add x1, x8, #0xd50 (0x91354101).
        ldr64 = struct.pack('<I', 0xf9400101)
        add64_ok = struct.pack('<I', 0x91354101)
        add64_bad_rd = struct.pack('<I', 0x91354102)   # x2 instead of x1
        add64_bad_rn = struct.pack('<I', 0x91354121)   # x9 instead of x8
        ldr32 = struct.pack('<I', 0xb9400101)          # 32-bit ldr w1, [x8] must NOT relax

        self.assertTrue(md.compare_arm64(ldr64, add64_ok, {0: 4}, mode='reloc')['exact'])
        self.assertFalse(md.compare_arm64(ldr64, add64_ok, {}, mode='reloc')['exact'])
        self.assertFalse(md.compare_arm64(ldr64, add64_ok, {0: 4}, mode='raw')['exact'])
        self.assertFalse(md.compare_arm64(ldr64, add64_bad_rd, {0: 4}, mode='reloc')['exact'])
        self.assertFalse(md.compare_arm64(ldr64, add64_bad_rn, {0: 4}, mode='reloc')['exact'])
        self.assertFalse(md.compare_arm64(ldr32, add64_ok, {0: 4}, mode='reloc')['exact'])


        # Non-fragile ObjC ivar offset load: ldrsw x3, [x8, #0] vs ldrsw x3, [x8, #0xa08]
        ldrsw_c = struct.pack('<I', 0xb9800103)
        ldrsw_t = struct.pack('<I', 0xb98a0903)
        ldrsw_bad_rt = struct.pack('<I', 0xb98a0904)
        self.assertTrue(md.compare_arm64(ldrsw_c, ldrsw_t, {0: 4}, mode='reloc')['exact'])
        self.assertFalse(md.compare_arm64(ldrsw_c, ldrsw_t, {}, mode='reloc')['exact'])
        self.assertFalse(md.compare_arm64(ldrsw_c, ldrsw_bad_rt, {0: 4}, mode='reloc')['exact'])

        # Byte global load & store: ldrb w0, [x8, #0] vs ldrb w0, [x8, #0x218]; strb w2, [x8, #0] vs #0x8cc
        ldrb_c = struct.pack('<I', 0x39400100)
        ldrb_t = struct.pack('<I', 0x39486100)
        ldrb_bad_rt = struct.pack('<I', 0x39486101)
        self.assertTrue(md.compare_arm64(ldrb_c, ldrb_t, {0: 4}, mode='reloc')['exact'])
        self.assertFalse(md.compare_arm64(ldrb_c, ldrb_t, {}, mode='reloc')['exact'])
        self.assertFalse(md.compare_arm64(ldrb_c, ldrb_bad_rt, {0: 4}, mode='reloc')['exact'])

        strb_c = struct.pack('<I', 0x39000102)
        strb_t = struct.pack('<I', 0x39233102)
        strb_bad_rt = struct.pack('<I', 0x39233103)
        self.assertTrue(md.compare_arm64(strb_c, strb_t, {0: 4}, mode='reloc')['exact'])
        self.assertFalse(md.compare_arm64(strb_c, strb_t, {}, mode='reloc')['exact'])
        self.assertFalse(md.compare_arm64(strb_c, strb_bad_rt, {0: 4}, mode='reloc')['exact'])


@unittest.skipUnless(_have_clang_and_inputs(), 'requires arm64e clang++ and 26B131 Corpus-inputs')
class MatchDecompLiveTests(unittest.TestCase):
    def test_exact_manifest_matches_100pct(self):
        manifest_path = ROOT / 'decomp' / 'manifest.json'
        mdata = json.loads(manifest_path.read_text(encoding='utf-8'))
        keys = [
            (u['target_image'], int(fn['target_entry'], 16))
            for u in mdata['units']
            for fn in u['functions']
        ]
        self.assertEqual(len(keys), len(set(keys)), 'duplicate (target_image, target_entry) in manifest.json')

        rep = md.verify_manifest(manifest_path)
        self.assertEqual(len({u['image_sha256'] for u in mdata['units']}), 71)
        self.assertEqual(rep['functions'], 66780)
        self.assertEqual(rep['exact_functions'], 66780)
        self.assertEqual(rep['total_insns'], 1319341)
        self.assertEqual(rep['matched_insns'], 1319341)
        self.assertEqual(rep['overall_pct'], 100.0)

        modes = {it['mode'] for it in rep['items']}
        self.assertEqual(modes, {'raw', 'reloc'})
        raw_funcs = [it for it in rep['items'] if it['mode'] == 'raw']
        self.assertEqual(len(raw_funcs), 23348)
        self.assertEqual(sum(it['target_insns'] for it in raw_funcs), 379230)
        self.assertTrue(all(it['raw_matched_insns'] == it['target_insns'] for it in raw_funcs))

        callbacks = [it for it in rep['items'] if it['unit'].endswith('_callbacks')]
        self.assertEqual(len(callbacks), 1747)
        self.assertTrue(all(it['mode'] == 'raw' and it['target_insns'] == 9 for it in callbacks))

        blk_helpers = [it for it in rep['items'] if it['unit'].endswith('_blk_helpers')]
        self.assertEqual(len(blk_helpers), 855)
        self.assertEqual(sum(it['target_insns'] for it in blk_helpers), 21960)

    def test_single_instruction_manifest_is_verified_separately(self):
        rep = md.verify_manifest(ROOT / 'decomp' / 'single_instruction_manifest.json')
        self.assertEqual(rep['functions'], 158)
        self.assertEqual(rep['exact_functions'], 158)
        self.assertEqual(rep['total_insns'], 158)

    def test_near_match_manifest_meets_all_floors(self):
        rep = md.verify_manifest(ROOT / 'decomp' / 'near_match_manifest.json')
        self.assertEqual(rep['functions'], 14)
        self.assertEqual(rep['floor_ok_functions'], 14)
        self.assertEqual(rep['total_insns'], 888)
        self.assertGreaterEqual(rep['matched_insns'], 800)

    def test_sha256_mismatch_is_rejected(self):
        manifest = json.loads((ROOT / 'decomp' / 'manifest.json').read_text(encoding='utf8'))
        inp_root = Path(os.environ.get('METAL_CORPUS_INPUTS', manifest['default_inputs_root']))
        img = inp_root / manifest['units'][0]['target_image']
        with self.assertRaises(ValueError):
            md.extract_target_bytes(img, '0' * 64, 0x28c6e0360, 12)


if __name__ == '__main__':
    unittest.main()
