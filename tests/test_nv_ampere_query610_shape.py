"""Structural shape gate for NVAmpereQuery610.hpp: enforces zero direct write32,
16-byte static_assert pin on NVAmpereQueryReport16B, 16B alignment enforcement
for 4-word hardware reports, and backward-timestamp refusal."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereQuery610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereQuery610.hpp must never call write32 directly")
    if source.count("static_assert(sizeof(NVAmpereQueryReport16B)") != 1:
        errors.append("NVAmpereQueryReport16B must carry static_assert 16-byte pin")

    ts_span = stock.find_definition(source, "nvAmpere3dEmitTimestampReport")
    el_span = stock.find_definition(source, "nvAmpereComputeGpuElapsedNs")
    if ts_span is None or el_span is None:
        return ["missing query functions"]
    ts_body = compact(source[ts_span[0]:ts_span[1] + 1])
    el_body = compact(source[el_span[0]:el_span[1] + 1])

    if "nvAmpereComputeVa40Valid(reportGpuVa,16ull,16u)" not in ts_body:
        errors.append("4-word timestamp report must enforce 16-byte aligned 40-bit VA")
    if "if(e.ptimerTimestampNs<s.ptimerTimestampNs)returnfalse;" not in el_body:
        errors.append("elapsed GPU time helper must reject backward timestamps")
    return errors


class AmpereQuery610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_weakened_report_alignment_is_caught(self):
        mut = self.text.replace(
            "nvAmpereComputeVa40Valid(reportGpuVa, 16ull, 16u)",
            "nvAmpereComputeVa40Valid(reportGpuVa, 4ull, 4u)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("4-word timestamp report must enforce 16-byte aligned 40-bit VA", audit(mut))

    def test_removed_backward_ts_guard_is_caught(self):
        mut = self.text.replace("if (e.ptimerTimestampNs < s.ptimerTimestampNs) return false;", "// removed", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("elapsed GPU time helper must reject backward timestamps", audit(mut))


if __name__ == "__main__":
    unittest.main()
