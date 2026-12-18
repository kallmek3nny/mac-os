"""Structural shape gate for NVGa107Metal3FrameEncoder610.hpp: enforces zero direct
write32, Metal UPPER_LEFT origin in render pass, and non-zero timelineValue64 in PRIME present."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107Metal3FrameEncoder610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107Metal3FrameEncoder610.hpp must never call write32 directly")

    rp_span = stock.find_definition(source, "nvGa107EncodeMetal3RenderPass610")
    pp_span = stock.find_definition(source, "nvGa107EncodePrimePresentBlit610")
    if rp_span is None or pp_span is None:
        return ["missing Metal3 frame encoder functions"]
    rp_body = compact(source[rp_span[0]:rp_span[1] + 1])
    pp_body = compact(source[pp_span[0]:pp_span[1] + 1])

    if "NV_C797_WINDOW_ORIGIN_UPPER_LEFT" not in rp_body:
        errors.append("Metal 3 render pass encoder must select NV_C797_WINDOW_ORIGIN_UPPER_LEFT")
    if "desc->timelineValue64==0ull" not in pp_body:
        errors.append("PRIME present encoder must reject timelineValue64 == 0")
    return errors


class Metal3FrameEncoder610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_wrong_window_origin_is_caught(self):
        mut = self.text.replace("NV_C797_WINDOW_ORIGIN_UPPER_LEFT", "NV_C797_WINDOW_ORIGIN_LOWER_LEFT", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("Metal 3 render pass encoder must select NV_C797_WINDOW_ORIGIN_UPPER_LEFT", audit(mut))

    def test_removed_timeline_zero_guard_is_caught(self):
        mut = self.text.replace("desc->timelineValue64 == 0ull", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("PRIME present encoder must reject timelineValue64 == 0", audit(mut))


if __name__ == "__main__":
    unittest.main()
