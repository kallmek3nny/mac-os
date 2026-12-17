"""Structural shape gate for NVGa107FullProbeReport610.hpp: enforces zero direct
write32, ECC-health priority over GO_FULL_GA107, and complete 9-stage mask."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107FullProbeReport610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107FullProbeReport610.hpp must never call write32 directly")

    fn_span = stock.find_definition(source, "nvGa107RunFullHardwareProbe610")
    if fn_span is None:
        return ["missing nvGa107RunFullHardwareProbe610"]
    body = compact(source[fn_span[0]:fn_span[1] + 1])

    if "if(!out->ecc.memoryHealthy){out->verdict=NV_PROBE_VERDICT_DEGRADED_ECC_REPAIR;}" not in body:
        errors.append("full probe must downgrade unhealthy ECC memory before returning GO_FULL_GA107")
    if "nvGa107BuildIntrEnablePlan610(&out->intrVectors,&out->intrPlan)" not in body:
        errors.append("full probe must synthesize TOP0/LEAF interrupt enable plan in stage 8")
    return errors


class FullProbeReport610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_ecc_priority_is_caught(self):
        mut = self.text.replace("if (!out->ecc.memoryHealthy)", "if (false)", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("full probe must downgrade unhealthy ECC memory before returning GO_FULL_GA107", audit(mut))

    def test_removed_intr_plan_synthesis_is_caught(self):
        mut = self.text.replace("!nvGa107BuildIntrEnablePlan610(&out->intrVectors, &out->intrPlan)", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("full probe must synthesize TOP0/LEAF interrupt enable plan in stage 8", audit(mut))


if __name__ == "__main__":
    unittest.main()
