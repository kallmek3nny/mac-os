"""Structural shape gate for NVGa107ExtendedProbe610.hpp: enforces zero direct
write32, mandatory 6-stage mask enforcement, and 64-bit semaphore requirement."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107ExtendedProbe610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107ExtendedProbe610.hpp must never call write32 directly")

    cl_span = stock.find_definition(source, "nvGa107ClassifyExtendedAudit610")
    if cl_span is None:
        return ["missing nvGa107ClassifyExtendedAudit610"]
    cl_body = compact(source[cl_span[0]:cl_span[1] + 1])

    if "(r->completedStagesMask&kMandatory)!=kMandatory" not in cl_body:
        errors.append("classifier must require all 6 mandatory discovery stages")
    if "!r->semLayout.sem64Supported" not in cl_body:
        errors.append("classifier must require 64-bit timeline semaphore support")
    return errors


class ExtendedProbe610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_mandatory_stage_check_is_caught(self):
        mut = self.text.replace("(r->completedStagesMask & kMandatory) != kMandatory", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("classifier must require all 6 mandatory discovery stages", audit(mut))

    def test_removed_sem64_check_is_caught(self):
        mut = self.text.replace("!r->semLayout.sem64Supported", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("classifier must require 64-bit timeline semaphore support", audit(mut))


if __name__ == "__main__":
    unittest.main()
