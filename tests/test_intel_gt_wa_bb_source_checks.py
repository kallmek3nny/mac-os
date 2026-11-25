"""Negative controls for the source-backed Tiger Lake BCS0 workaround path."""
import importlib.util
from pathlib import Path
import re
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parent.parent
SPEC = importlib.util.spec_from_file_location("wa_bb_register_checker", ROOT / "tools" / "check-registers.py")
CHECKER = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CHECKER)


class Report:
    def __init__(self):
        self.passes = []
        self.failures = []

    def passed(self, label, detail):
        self.passes.append((label, detail))

    def failed(self, label, detail):
        self.failures.append((label, detail))


class WaBbSourceChecks(unittest.TestCase):
    SOURCES = ("intel_engine_cs.c", "intel_lrc.c", "intel_engine.h",
               "gen8_engine_cs.c", "intel_gt_regs.h", "intel_gpu_commands.h",
               "i915_drv.h", "i915_pci.c", "intel_gt.h", "intel_gt.c")

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.i915 = self.root / "reference" / "i915"
        self.i915.mkdir(parents=True)
        (self.root / "phase0-kext").mkdir()
        self.hdr = self.root / "phase0-kext" / "IntelGtWaBb.hpp"
        self.original = (ROOT / "phase0-kext" / "IntelGtWaBb.hpp").read_text(encoding="utf-8")
        self.hdr.write_text(self.original, encoding="utf-8")
        for name in self.SOURCES:
            (self.i915 / name).write_bytes((ROOT / "reference" / "i915" / name).read_bytes())

    def run_check(self):
        report = Report()
        with patch.object(CHECKER, "ROOT", self.root), patch.object(CHECKER, "I915", self.i915):
            CHECKER.intel_gt_wa_bb_checks(report)
        return report

    def replace_source(self, name, before, after):
        path = self.i915 / name
        original = path.read_text(encoding="utf-8")
        self.assertEqual(original.count(before), 1, name)
        path.write_text(original.replace(before, after), encoding="utf-8")

    def assert_only_failure(self, label):
        report = self.run_check()
        self.assertEqual([item[0] for item in report.failures], [label])

    def test_live_baseline_and_all_checks_run(self):
        report = self.run_check()
        self.assertEqual(report.failures, [])
        self.assertEqual(len(report.passes), 23)

    def test_each_changed_constant_fails_its_own_comparison(self):
        names = (
            "IG_GTWA_BCS0_CONTEXT_PAGES_I915_2", "IG_GTWA_PAGE_COUNT_I915_2",
            "IG_GTWA_CACHELINE_BYTES_I915_64", "IG_GTWA_CACHELINE_DWORDS_I915_16",
            "IG_GTWA_BCS0_AUX_INV_REG_I915_0x4248", "IG_GTWA_AUX_INV_I915_0x1",
            "IG_GTWA_MI_LRI_MMIO_REMAP_EN_I915_0x20000",
            "IG_GTWA_MI_OPCODE_SEMAPHORE_WAIT_I915_0x1C",
            "IG_GTWA_MI_SEMAPHORE_WAIT_TOKEN_LEN_I915_3",
            "IG_GTWA_MI_SEMAPHORE_REGISTER_POLL_I915_0x10000",
            "IG_GTWA_MI_SEMAPHORE_POLL_I915_0x8000",
            "IG_GTWA_MI_SEMAPHORE_SAD_EQ_SDD_I915_0x4000",
            "IG_GTWA_AUX_INV_DWORDS_I915_8",
        )
        for name in names:
            with self.subTest(name=name):
                source, count = re.subn(r"(#define\s+" + name + r"\s+)\S+", r"\g<1>0u", self.original)
                self.assertEqual(count, 1)
                self.hdr.write_text(source, encoding="utf-8")
                report = self.run_check()
                self.assertEqual(len(report.failures), 1, report.failures)
                self.assertTrue(report.failures[0][0].startswith(name + " vs "))

    def test_every_missing_source_fails_instead_of_skipping(self):
        for name in self.SOURCES:
            with self.subTest(name=name):
                path = self.i915 / name
                content = path.read_bytes()
                path.unlink()
                report = self.run_check()
                self.assertEqual(len(report.failures), 1)
                self.assertIn(name + " not found", report.failures[0][1])
                self.assertEqual(report.passes, [])
                path.write_bytes(content)

    def test_copy_engine_without_aux_register_is_detected(self):
        self.replace_source("gen8_engine_cs.c", "case BCS0:\n\t\treturn GEN12_BCS0_AUX_INV;",
                            "case BCS0:\n\t\treturn INVALID_MMIO_REG;")
        self.assert_only_failure("BCS0 selects its AUX_INV register")

    def test_flat_ccs_in_an_inherited_tgl_feature_is_detected(self):
        before = "#define GEN12_FEATURES \\\n"
        self.replace_source("i915_pci.c", before, before + "\t.has_flat_ccs = 1, \\\n")
        self.assert_only_failure("TGL has no flat CCS")

    def test_copy_engine_using_a_different_context_size_is_detected(self):
        self.replace_source("intel_engine_cs.c", "case COPY_ENGINE_CLASS:\n\tcase OTHER_CLASS:",
                            "case COPY_ENGINE_CLASS:\n\t\treturn GEN11_LR_CONTEXT_RENDER_SIZE;\n\tcase OTHER_CLASS:")
        self.assert_only_failure("BCS0 uses the OTHER context size")

    def test_missing_xcs_aux_emission_is_detected(self):
        self.replace_source("intel_lrc.c", "return gen12_emit_aux_table_inv(ce->engine, cs);", "return cs;")
        self.assert_only_failure("XCS emits AUX invalidation after restoring scratch")

    def test_nonadjacent_per_ctx_page_is_detected(self):
        self.replace_source("intel_lrc.c", "ptr += per_ctx ? PAGE_SIZE : 0;", "ptr += per_ctx ? 2 * PAGE_SIZE : 0;")
        self.assert_only_failure("BCS0 PER_CTX follows INDIRECT_CTX by one page")

    def test_fastcolor_range_including_tgl_is_detected(self):
        self.replace_source("intel_gt.c", "return IS_GFX_GT_IP_RANGE(gt, IP_VER(12, 55), IP_VER(12, 71));",
                            "return IS_GFX_GT_IP_RANGE(gt, IP_VER(12, 0), IP_VER(12, 71));")
        self.assert_only_failure("TGL excludes the fastcolor per-context batch")

    def test_missing_aux_command_dword_is_detected(self):
        self.replace_source("gen8_engine_cs.c", "\t*cs++ = AUX_INV;", "\t/* removed store */")
        self.assert_only_failure("IG_GTWA_AUX_INV_DWORDS_I915_8 vs gen12_emit_aux_table_inv emitted dwords")

    def test_missing_flat_ccs_definition_is_not_an_implicit_false(self):
        self.replace_source("i915_drv.h", "#define HAS_FLAT_CCS(i915)", "#define REMOVED_FLAT_CCS(i915)")
        self.assert_only_failure("TGL has no flat CCS")

    def test_cacheline_units_are_derived_from_the_source(self):
        self.replace_source("intel_engine.h", "#define CACHELINE_BYTES 64", "#define CACHELINE_BYTES 128")
        report = self.run_check()
        self.assertEqual([item[0] for item in report.failures], [
            "IG_GTWA_CACHELINE_BYTES_I915_64 vs CACHELINE_BYTES",
            "IG_GTWA_CACHELINE_DWORDS_I915_16 vs CACHELINE_DWORDS",
        ])

    def test_added_workaround_page_changes_the_derived_count(self):
        self.replace_source("intel_lrc.c", "context_size += PAGE_SIZE * 2;", "context_size += PAGE_SIZE * 3;")
        self.assert_only_failure("IG_GTWA_PAGE_COUNT_I915_2 vs __lrc_alloc_state appended pages")

    def test_missing_feature_chain_is_not_assumed_to_describe_tgl(self):
        self.replace_source("i915_pci.c", "#define GEN11_FEATURES", "#define REMOVED_FEATURES")
        report = self.run_check()
        self.assertEqual([item[0] for item in report.failures], [
            "TGL has no flat CCS", "TGL excludes the fastcolor per-context batch",
            "TGL uses the primary GT register block",
        ])


if __name__ == "__main__":
    unittest.main()
