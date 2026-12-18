"""Structural shape gate for NVAmpereComputeCacheGraph610.hpp: enforces zero direct
write32, PCAS2 action hole rejection (4/5), and 256B QMD VA alignment."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereComputeCacheGraph610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereComputeCacheGraph610.hpp must never call write32 directly")

    pa_span = stock.find_definition(source, "nvC7c0Pcas2ActionValid")
    gr_span = stock.find_definition(source, "nvC7c0BuildCwdPcas2GraphActionPush610")
    if pa_span is None or gr_span is None:
        return ["missing PCAS2 helpers"]
    pa_body = compact(source[pa_span[0]:pa_span[1] + 1])
    gr_body = compact(source[gr_span[0]:gr_span[1] + 1])

    if "(action<=NV_C7C0_PCAS2_ACTION_INV_COPY_SCHED)||(action>=NV_C7C0_PCAS2_ACTION_INC_PUT&&action<=NV_C7C0_PCAS2_ACTION_INC_CWD_REF_COUNTER)" not in pa_body:
        errors.append("PCAS2 action validator must reject invalid holes 4 and 5")
    if "nvAmpereComputeVa40Valid(qmdGpuVa40,NV_C7C0_QMD_ALIGNMENT,NV_C7C0_QMD_ALIGNMENT)" not in gr_body:
        errors.append("CWD PCAS2 builder must validate 256B-aligned 40-bit QMD VA")
    return errors


class AmpereComputeCacheGraph610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_weakened_pcas2_hole_check_is_caught(self):
        mut = self.text.replace(
            "(action <= NV_C7C0_PCAS2_ACTION_INV_COPY_SCHED) ||\n           (action >= NV_C7C0_PCAS2_ACTION_INC_PUT && action <= NV_C7C0_PCAS2_ACTION_INC_CWD_REF_COUNTER)",
            "action <= 13u",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("PCAS2 action validator must reject invalid holes 4 and 5", audit(mut))

    def test_weakened_qmd_align_check_is_caught(self):
        mut = self.text.replace(
            "nvAmpereComputeVa40Valid(qmdGpuVa40, NV_C7C0_QMD_ALIGNMENT, NV_C7C0_QMD_ALIGNMENT)",
            "nvAmpereComputeVa40Valid(qmdGpuVa40, 4u, 4u)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("CWD PCAS2 builder must validate 256B-aligned 40-bit QMD VA", audit(mut))


if __name__ == "__main__":
    unittest.main()
