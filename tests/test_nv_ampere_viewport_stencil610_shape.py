"""Structural shape gate for NVAmpereViewportStencil610.hpp: enforces zero direct
write32, IEEE-754 NaN/Inf depth rejection, and minZ <= maxZ enforcement."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereViewportStencil610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereViewportStencil610.hpp must never call write32 directly")

    f3_span = stock.find_definition(source, "nvC797F32UnitDepthValid")
    vp_span = stock.find_definition(source, "nvC797EmitViewportClipAndDepthRange")
    if f3_span is None or vp_span is None:
        return ["missing viewport depth helpers"]
    f3_body = compact(source[f3_span[0]:f3_span[1] + 1])
    vp_body = compact(source[vp_span[0]:vp_span[1] + 1])

    if "(bits&0x7f800000u)==0x7f800000u" not in f3_body:
        errors.append("depth validator must reject IEEE-754 Inf and NaN")
    if "vp->minZBits>vp->maxZBits" not in vp_body:
        errors.append("viewport emitter must reject inverted minZ > maxZ")
    return errors


class AmpereViewportStencil610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_nan_inf_guard_is_caught(self):
        mut = self.text.replace("(bits & 0x7f800000u) == 0x7f800000u", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("depth validator must reject IEEE-754 Inf and NaN", audit(mut))

    def test_removed_depth_order_guard_is_caught(self):
        mut = self.text.replace("vp->minZBits > vp->maxZBits", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("viewport emitter must reject inverted minZ > maxZ", audit(mut))


if __name__ == "__main__":
    unittest.main()
