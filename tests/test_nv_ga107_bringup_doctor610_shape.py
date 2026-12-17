"""Structural shape gate for NVGa107BringupDoctor610.hpp: enforces zero direct
write32, dead-read check before silicon verdict, and priority ordering keeping
LINK_LOST first before software checks."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107BringupDoctor610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107BringupDoctor610.hpp must never call write32 directly")

    ev_span = stock.find_definition(source, "nvGa107EvaluateBringupDoctor610")
    if ev_span is None:
        return ["missing nvGa107EvaluateBringupDoctor610"]
    body = compact(source[ev_span[0]:ev_span[1] + 1])

    if "constboolboot0Alive=!nvLooksLikeDeadRead(in->boot0Word);" not in body:
        errors.append("doctor must check nvLooksLikeDeadRead(in->boot0Word)")
    idx_link = body.find("if(!linkAlive){rep.verdict=NV_DOC_VERDICT_BLOCKED_LINK_LOST;")
    idx_sil = body.find("elseif(!pciOk||!siliconOk){rep.verdict=NV_DOC_VERDICT_BLOCKED_WRONG_SILICON;")
    idx_therm = body.find("elseif(!thermalOk){rep.verdict=NV_DOC_VERDICT_BLOCKED_THERMAL;")
    if idx_link < 0 or idx_sil < 0 or idx_therm < 0 or not (idx_link < idx_sil < idx_therm):
        errors.append("verdict priority must check LINK_LOST before WRONG_SILICON before THERMAL")
    return errors


class BringupDoctor610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_dead_read_check_is_caught(self):
        mut = self.text.replace("!nvLooksLikeDeadRead(in->boot0Word)", "true", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("doctor must check nvLooksLikeDeadRead(in->boot0Word)", audit(mut))

    def test_removed_link_lost_priority_is_caught(self):
        mut = self.text.replace(
            "rep.verdict = NV_DOC_VERDICT_BLOCKED_LINK_LOST;",
            "rep.verdict = NV_DOC_VERDICT_READY_OFFSCREEN_3D;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("verdict priority must check LINK_LOST before WRONG_SILICON before THERMAL", audit(mut))


if __name__ == "__main__":
    unittest.main()
