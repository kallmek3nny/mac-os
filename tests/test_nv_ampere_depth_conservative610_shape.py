"""Structural shape gate for NVAmpereDepthConservative610.hpp: enforces zero direct
write32, FPU-free IEEE-754 depth-bounds validation, and ZCULL subregion format hole rejection."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereDepthConservative610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereDepthConservative610.hpp must never call write32 directly")

    db_span = stock.find_definition(source, "nvC797EmitDepthControlAndBounds")
    zc_span = stock.find_definition(source, "nvC797EmitZcullPipelineAndSubregion")
    if db_span is None or zc_span is None:
        return ["missing depth bounds / ZCULL pipeline functions"]
    db_body = compact(source[db_span[0]:db_span[1] + 1])
    zc_body = compact(source[zc_span[0]:zc_span[1] + 1])

    if "!nvC797ZtFloatLe(cfg->depthBoundsMinBits,cfg->depthBoundsMaxBits)" not in db_body:
        errors.append("depth bounds emitter must validate FPU-free min <= max finite float32")
    if "!nvC797ZtSubregionFormatValid(cfg->subregionFormat)" not in zc_body:
        errors.append("ZCULL subregion emitter must validate subregion format against enum holes")
    return errors


class AmpereDepthConservative610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_depth_bounds_float_check_is_caught(self):
        mut = self.text.replace("!nvC797ZtFloatLe(cfg->depthBoundsMinBits, cfg->depthBoundsMaxBits)", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("depth bounds emitter must validate FPU-free min <= max finite float32", audit(mut))

    def test_removed_zcull_subregion_format_check_is_caught(self):
        mut = self.text.replace("!nvC797ZtSubregionFormatValid(cfg->subregionFormat)", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("ZCULL subregion emitter must validate subregion format against enum holes", audit(mut))


if __name__ == "__main__":
    unittest.main()
