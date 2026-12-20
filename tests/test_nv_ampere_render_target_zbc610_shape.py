"""Structural shape gate for NVAmpereRenderTargetZbc610.hpp: enforces zero direct
write32, 64B pitch RT stride alignment, and 256B layered RT slice pitch alignment."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereRenderTargetZbc610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereRenderTargetZbc610.hpp must never call write32 directly")

    rt_span = stock.find_definition(source, "nvC797EmitColorTargetFull")
    if rt_span is None:
        return ["missing nvC797EmitColorTargetFull"]
    rt_body = compact(source[rt_span[0]:rt_span[1] + 1])

    if "(desc->widthOrPitchBytes&63u)!=0u" not in rt_body:
        errors.append("pitch RT emitter must require 64B stride alignment")
    if "(desc->arraySlicePitchBytes&255u)!=0u" not in rt_body:
        errors.append("layered RT emitter must require 256B slice pitch alignment")
    return errors


class AmpereRenderTargetZbc610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_pitch_64b_align_is_caught(self):
        mut = self.text.replace("(desc->widthOrPitchBytes & 63u) != 0u", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("pitch RT emitter must require 64B stride alignment", audit(mut))

    def test_removed_slice_256b_align_is_caught(self):
        mut = self.text.replace("(desc->arraySlicePitchBytes & 255u) != 0u", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("layered RT emitter must require 256B slice pitch alignment", audit(mut))


if __name__ == "__main__":
    unittest.main()
