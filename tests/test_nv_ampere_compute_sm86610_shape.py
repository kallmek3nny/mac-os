"""Structural shape gate for NVAmpereComputeSm86610.hpp: enforces zero direct
write32, disjoint 16 MiB Shared/Local window check, and exact SM 8.6 SPA 0x0806."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereComputeSm86610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereComputeSm86610.hpp must never call write32 directly")
    if "#define NV_SM86_SPA_VERSION_WORD                       0x00000806u" not in text:
        errors.append("SM 8.6 Compute aperture init must pin SPA version 0x0806")

    ap_span = stock.find_definition(source, "nvC7c0EmitSm86ApertureInit")
    if ap_span is None:
        return ["missing nvC7c0EmitSm86ApertureInit"]
    ap_body = compact(source[ap_span[0]:ap_span[1] + 1])

    if "nvGspCeRangesOverlap64(cfg->sharedMemWindowVa49,NV_SM86_WINDOW_SPAN_BYTES,cfg->localMemWindowVa49,NV_SM86_WINDOW_SPAN_BYTES)" not in ap_body:
        errors.append("SM 8.6 aperture init must reject overlapping Shared and Local memory windows")
    return errors


class AmpereComputeSm86610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_window_overlap_check_is_caught(self):
        mut = self.text.replace(
            "nvGspCeRangesOverlap64(cfg->sharedMemWindowVa49, NV_SM86_WINDOW_SPAN_BYTES,\n"
            "                               cfg->localMemWindowVa49, NV_SM86_WINDOW_SPAN_BYTES)",
            "false",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("SM 8.6 aperture init must reject overlapping Shared and Local memory windows", audit(mut))

    def test_wrong_spa_version_is_caught(self):
        mut = self.text.replace("0x00000806u", "0x00000705u", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("SM 8.6 Compute aperture init must pin SPA version 0x0806", audit(mut))


if __name__ == "__main__":
    unittest.main()
