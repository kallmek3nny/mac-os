"""Structural shape gate for NVAmpere3dState610.hpp: enforces zero direct
write32, fence reserve enforcement, WAIT_FOR_IDLE + REPORT_SEMAPHORE finalize,
and routing through the shared audited preflight + executor."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpere3dState610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpere3dState610.hpp must never call write32 directly")

    span = stock.find_definition(source, "nvAmpere3dSubmitStreamAndWait610")
    if span is None:
        return ["missing nvAmpere3dSubmitStreamAndWait610"]
    body = compact(source[span[0]:span[1] + 1])

    anchors = (
        "nvAmpereComputeValidateSubmitPreflight610(",
        "NV_C797_WAIT_FOR_IDLE",
        "NV_C797_SET_REPORT_SEMAPHORE_A",
        "NV_C797_REPORT_SEMAPHORE_RELEASE_ALL_WRITES",
        "stream->finalized=true;",
        "nvAmpereComputeExecuteFencedPush610(",
    )
    pos = [body.find(a) for a in anchors]
    if any(p < 0 for p in pos) or pos != sorted(pos):
        errors.append("stream submitter must preflight -> WFI -> report semaphore -> finalize -> execute")
    return errors


class Ampere3dState610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_missing_wfi_before_semaphore_is_caught(self):
        mut = self.text.replace("NV_C797_WAIT_FOR_IDLE", "NV_C797_SET_OBJECT", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("stream submitter must preflight -> WFI -> report semaphore -> finalize -> execute", audit(mut))

    def test_missing_finalize_flag_is_caught(self):
        mut = self.text.replace("stream->finalized = true;", "", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("stream submitter must preflight -> WFI -> report semaphore -> finalize -> execute", audit(mut))


if __name__ == "__main__":
    unittest.main()
