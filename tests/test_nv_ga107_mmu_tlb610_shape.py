"""Structural shape gate for NVGa107MmuTlb610.hpp: enforces zero direct write32,
non-empty TLB invalidation target guard, and >=40-bit VA validation."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107MmuTlb610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107MmuTlb610.hpp must never call write32 directly")

    tlb_span = stock.find_definition(source, "nvGa107DmaInvalidateTlbDevice610")
    vc_span = stock.find_definition(source, "nvGa107DmaQueryVaCaps610")
    if tlb_span is None or vc_span is None:
        return ["missing MMU TLB/VA functions"]
    tlb_body = compact(source[tlb_span[0]:tlb_span[1] + 1])
    vc_body = compact(source[vc_span[0]:vc_span[1] + 1])

    if "(!hVASpace&&!invalidateAll)" not in tlb_body:
        errors.append("device TLB invalidate must require hVASpace or invalidateAll=true")
    if "out->vaBitCount<40u||out->vaBitCount>64u||out->bigPageSize<4096u" not in vc_body:
        errors.append("VA caps query must reject bogus vaBitCount (<40) or bigPageSize (<4096)")
    return errors


class MmuTlb610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_tlb_target_guard_is_caught(self):
        mut = self.text.replace("(!hVASpace && !invalidateAll)", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("device TLB invalidate must require hVASpace or invalidateAll=true", audit(mut))

    def test_removed_vacaps_bounds_guard_is_caught(self):
        mut = self.text.replace("out->vaBitCount < 40u || out->vaBitCount > 64u || out->bigPageSize < 4096u", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("VA caps query must reject bogus vaBitCount (<40) or bigPageSize (<4096)", audit(mut))


if __name__ == "__main__":
    unittest.main()
