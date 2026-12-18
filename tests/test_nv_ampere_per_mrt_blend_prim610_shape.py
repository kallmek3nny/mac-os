"""Structural shape gate for NVAmperePerMrtBlendPrim610.hpp: enforces zero direct
write32, clc797.h blend factor hole rejection (12/13), and NaN/Inf line/point size guard."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmperePerMrtBlendPrim610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmperePerMrtBlendPrim610.hpp must never call write32 directly")

    bf_span = stock.find_definition(source, "nvC797D3dBlendFactorValid")
    ps_span = stock.find_definition(source, "nvC797PositiveF32SizeValid")
    if bf_span is None or ps_span is None:
        return ["missing blend/size validators"]
    bf_body = compact(source[bf_span[0]:bf_span[1] + 1])
    ps_body = compact(source[ps_span[0]:ps_span[1] + 1])

    if "(f>=NV_C797_BLEND_D3D_FACTOR_ZERO&&f<=NV_C797_BLEND_D3D_FACTOR_SRC_ALPHA_SAT)||(f>=NV_C797_BLEND_D3D_FACTOR_BLEND_FACTOR&&f<=NV_C797_BLEND_D3D_FACTOR_INV_SRC1_ALPHA)" not in bf_body:
        errors.append("blend factor validator must reject holes 12 and 13")
    if "(bits&0x7f800000u)==0x7f800000u" not in ps_body:
        errors.append("primitive size validator must reject IEEE-754 Inf and NaN")
    return errors


class AmperePerMrtBlendPrim610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_weakened_factor_hole_check_is_caught(self):
        mut = self.text.replace(
            "(f >= NV_C797_BLEND_D3D_FACTOR_ZERO && f <= NV_C797_BLEND_D3D_FACTOR_SRC_ALPHA_SAT) ||\n           (f >= NV_C797_BLEND_D3D_FACTOR_BLEND_FACTOR && f <= NV_C797_BLEND_D3D_FACTOR_INV_SRC1_ALPHA)",
            "f >= 1u && f <= 19u",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("blend factor validator must reject holes 12 and 13", audit(mut))

    def test_removed_nan_inf_size_guard_is_caught(self):
        mut = self.text.replace("(bits & 0x7f800000u) == 0x7f800000u", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("primitive size validator must reject IEEE-754 Inf and NaN", audit(mut))


if __name__ == "__main__":
    unittest.main()
