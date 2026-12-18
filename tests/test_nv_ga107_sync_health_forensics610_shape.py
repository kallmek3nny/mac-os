"""Structural shape gate for NVGa107SyncHealthForensics610.hpp: enforces zero direct
write32, all-4-stages completeness check, and critical hardware fault classification."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107SyncHealthForensics610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107SyncHealthForensics610.hpp must never call write32 directly")

    cl_span = stock.find_definition(source, "nvGa107ClassifyHealthForensics610")
    cp_span = stock.find_definition(source, "nvGa107CompileCrossQueue3dPass610")
    if cl_span is None or cp_span is None:
        return ["missing forensics/cross-queue functions"]
    cl_body = compact(source[cl_span[0]:cl_span[1] + 1])
    cp_body = compact(source[cp_span[0]:cp_span[1] + 1])

    if "(r->completedStagesMask&NV_GA107_HEALTH_STAGE_ALL_MASK)!=NV_GA107_HEALTH_STAGE_ALL_MASK" not in cl_body:
        errors.append("health classifier must require all 4 forensics stages")
    if "NV_C56F_MEM_OP_D_OP_L2_FLUSH_DIRTY" not in cp_body:
        errors.append("cross-queue 3D pass must flush L2 dirty lines before rendering")
    return errors


class SyncHealthForensics610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_stage_completeness_check_is_caught(self):
        mut = self.text.replace(
            "(r->completedStagesMask & NV_GA107_HEALTH_STAGE_ALL_MASK) != NV_GA107_HEALTH_STAGE_ALL_MASK",
            "false",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("health classifier must require all 4 forensics stages", audit(mut))

    def test_removed_l2_flush_is_caught(self):
        mut = self.text.replace("NV_C56F_MEM_OP_D_OP_L2_FLUSH_DIRTY", "0u", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("cross-queue 3D pass must flush L2 dirty lines before rendering", audit(mut))


if __name__ == "__main__":
    unittest.main()
