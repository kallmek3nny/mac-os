"""Structural shape gate for NVAmpereRasterState610.hpp: enforces zero direct
write32, NaN/Inf float-bit rejection, and inverted depth-bounds refusal."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereRasterState610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereRasterState610.hpp must never call write32 directly")

    db_span = stock.find_definition(source, "nvC797EmitDepthBounds")
    bias_span = stock.find_definition(source, "nvC797EmitDepthBias")
    if db_span is None or bias_span is None:
        return ["missing raster state functions"]
    db_body = compact(source[db_span[0]:db_span[1] + 1])
    bias_body = compact(source[bias_span[0]:bias_span[1] + 1])

    if "minZFloatBits>maxZFloatBits" not in db_body:
        errors.append("depth bounds emitter must reject inverted minZ > maxZ")
    if "!nvC797FloatBitsFinite(depthBiasFloatBits)" not in bias_body:
        errors.append("depth bias emitter must reject NaN/Inf IEEE-754 float bits")
    return errors


class AmpereRasterState610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_inverted_bounds_check_is_caught(self):
        mut = self.text.replace("minZFloatBits > maxZFloatBits", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("depth bounds emitter must reject inverted minZ > maxZ", audit(mut))

    def test_removed_nan_check_is_caught(self):
        mut = self.text.replace("!nvC797FloatBitsFinite(depthBiasFloatBits)", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("depth bias emitter must reject NaN/Inf IEEE-754 float bits", audit(mut))


if __name__ == "__main__":
    unittest.main()
