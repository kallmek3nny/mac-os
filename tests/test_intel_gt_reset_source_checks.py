"""Reset constants must follow the vendored source, including timeout values."""
import importlib.util
from pathlib import Path
import re
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parent.parent
SPEC = importlib.util.spec_from_file_location("reset_register_checker", ROOT / "tools" / "check-registers.py")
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


class ResetSourceChecks(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.i915 = self.root / "reference" / "i915"
        self.i915.mkdir(parents=True)
        (self.root / "phase0-kext").mkdir()
        self.header = self.root / "phase0-kext" / "IntelGtReset.hpp"
        self.original = (ROOT / "phase0-kext" / self.header.name).read_text(encoding="utf-8")
        self.header.write_text(self.original, encoding="utf-8")
        for name in ("intel_engine_regs.h", "intel_gt_regs.h", "intel_reset.c", "intel_engine_cs.c"):
            (self.i915 / name).write_bytes((ROOT / "reference" / "i915" / name).read_bytes())

    def run_check(self):
        report = Report()
        with patch.object(CHECKER, "ROOT", self.root), patch.object(CHECKER, "I915", self.i915):
            CHECKER.intel_gt_reset_checks(report)
        return report

    def test_all_cited_constants_have_value_and_line_checks(self):
        report = self.run_check()
        names = set(re.findall(r"^#define\s+(IG_GTR_\w*_I915_\w+)", self.original, re.M))
        self.assertGreater(len(names), 15)
        self.assertEqual(report.failures, [])
        self.assertEqual({label for label, _ in report.passes if label.endswith(" citation")},
                         {name + " citation" for name in names})
        self.assertEqual({label.split(" vs ")[0] for label, _ in report.passes if " vs " in label}, names)

    def test_every_wrong_constant_is_rejected(self):
        names = re.findall(r"^#define\s+(IG_GTR_\w*_I915_\w+)", self.original, re.M)
        for name in names:
            with self.subTest(name=name):
                source, count = re.subn(r"(^#define[ \t]+" + name + r"[ \t]+)[^\n]*?(//)",
                                        r"\g<1>0u \g<2>", self.original, flags=re.M)
                self.assertEqual(count, 1)
                self.header.write_text(source, encoding="utf-8")
                report = self.run_check()
                self.assertEqual(len(report.failures), 1, report.failures)
                self.assertTrue(report.failures[0][0].startswith(name + " vs "))

    def test_reference_change_is_not_hidden_by_a_second_literal(self):
        path = self.i915 / "intel_gt_regs.h"
        source, count = re.subn(r"(GEN11_GRDOM_BLT\s+REG_BIT\()2(\))", r"\g<1>3\g<2>",
                                path.read_text(encoding="utf-8"))
        self.assertEqual(count, 1)
        path.write_text(source, encoding="utf-8")
        report = self.run_check()
        self.assertEqual(len(report.failures), 1, report.failures)
        self.assertIn("IG_GTR_BCS_DOMAIN_I915_BIT2", report.failures[0][0])

    def test_missing_reference_fails(self):
        (self.i915 / "intel_reset.c").unlink()
        report = self.run_check()
        self.assertEqual(report.failures, [("reset sources", "intel_reset.c not found")])

    def test_shifted_citation_fails(self):
        self.assertEqual(self.original.count("intel_reset.c:304"), 1)
        self.header.write_text(self.original.replace("intel_reset.c:304", "intel_reset.c:305"), encoding="utf-8")
        report = self.run_check()
        self.assertEqual(len(report.failures), 1, report.failures)
        self.assertEqual(report.failures[0][0], "IG_GTR_DOMAIN_TIMEOUT_US_I915_2000 citation")

    def test_new_unchecked_constant_fails(self):
        self.header.write_text(self.original + "\n#define IG_GTR_NEW_I915_0x10 0x10u\n", encoding="utf-8")
        report = self.run_check()
        self.assertEqual(len(report.failures), 1, report.failures)
        self.assertEqual(report.failures[0][0], "IG_GTR_NEW_I915_0x10")


if __name__ == "__main__":
    unittest.main()
