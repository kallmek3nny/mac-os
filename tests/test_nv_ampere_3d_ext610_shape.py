"""Structural shape gate for NVAmpere3dExt610.hpp: enforces zero direct write32,
exact clc797.h bit-4 spacing on SET_CT_WRITE, and atomic stream rollback on
failed instanced indexed draw."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpere3dExt610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpere3dExt610.hpp must never call write32 directly")

    wm_span = stock.find_definition(source, "nvAmpere3dEmitColorWriteMask")
    inst_span = stock.find_definition(source, "nvAmpere3dEmitInstancedIndexedDraw")
    if wm_span is None or inst_span is None:
        return ["missing extended 3D functions"]
    wm_body = compact(source[wm_span[0]:wm_span[1] + 1])
    inst_body = compact(source[inst_span[0]:inst_span[1] + 1])

    if "(r?(1u<<0):0u)|(g?(1u<<4):0u)|(b?(1u<<8):0u)|(a?(1u<<12):0u)" not in wm_body:
        errors.append("SET_CT_WRITE must use clc797.h bit-4 spacing (R=0, G=4, B=8, A=12)")
    if "if(st!=NV_GSP_RM610_OK){s->count=savedCount;returnst;}" not in inst_body:
        errors.append("instanced draw must roll back stream count atomically on IB failure")
    return errors


class Ampere3dExt610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_wrong_ct_write_bit_spacing_is_caught(self):
        mut = self.text.replace("(g ? (1u << 4) : 0u)", "(g ? (1u << 1) : 0u)", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("SET_CT_WRITE must use clc797.h bit-4 spacing (R=0, G=4, B=8, A=12)", audit(mut))

    def test_removed_instanced_rollback_is_caught(self):
        mut = self.text.replace("s->count = savedCount;", "// leaked", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("instanced draw must roll back stream count atomically on IB failure", audit(mut))


if __name__ == "__main__":
    unittest.main()
