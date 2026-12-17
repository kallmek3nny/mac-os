"""Structural shape gate for NVGa107SharedOffload610.hpp: enforces zero direct
write32, event-tracker gating, routing through nvGspCeSubmitAndWait610, and
evaluation of BOTH production NVIDIA -> Intel lifetime & handoff contracts."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107SharedOffload610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107SharedOffload610.hpp must never call write32 directly")

    span = stock.find_definition(source, "nvGa107OffloadFrameToIntelSink610")
    if span is None:
        return ["missing nvGa107OffloadFrameToIntelSink610"]
    body = compact(source[span[0]:span[1] + 1])

    anchors = (
        "nvGspEventTracker610SubmissionAllowed(&rt->events)",
        "nvGa107OffloadComputeFrameBytes610(target,&frameBytes)",
        "nvGspCeSubmitAndWait610(",
        "nvIntelSharedCopyLifetimePlan(",
        "nvIntelSharedSurfaceHandoffPlan(",
    )
    pos = [body.find(a) for a in anchors]
    if any(p < 0 for p in pos) or pos != sorted(pos):
        errors.append("offload must execute event gate -> geometry -> CE submit -> copy lifetime -> surface handoff")

    if "bSrc.quarantined=true;" not in body or "!res.handoff.quarantineSharedBacking" not in body:
        errors.append("offload must quarantine buffers on fault and refuse intelFlipAuthorized when quarantined")
    return errors


class Ga107SharedOffload610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_missing_handoff_planner_is_caught(self):
        mut = self.text.replace("nvIntelSharedSurfaceHandoffPlan(", "noop(", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("offload must execute event gate -> geometry -> CE submit -> copy lifetime -> surface handoff",
                      audit(mut))

    def test_missing_quarantine_assignment_is_caught(self):
        mut = self.text.replace("bSrc.quarantined = true;", "", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("offload must quarantine buffers on fault and refuse intelFlipAuthorized when quarantined",
                      audit(mut))


if __name__ == "__main__":
    unittest.main()
