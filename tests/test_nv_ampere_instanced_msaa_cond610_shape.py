"""Structural shape gate for NVAmpereInstancedMsaaCond610.hpp: enforces zero direct
write32, 16B-aligned predicate VA check for conditional rendering, and non-zero
instancing divisor check."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereInstancedMsaaCond610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereInstancedMsaaCond610.hpp must never call write32 directly")

    re_span = stock.find_definition(source, "nvC797EmitRenderEnablePredicate")
    vs_span = stock.find_definition(source, "nvC797EmitVertexStreamInstance")
    if re_span is None or vs_span is None:
        return ["missing RenderEnable/VertexStreamInstance functions"]
    re_body = compact(source[re_span[0]:re_span[1] + 1])
    vs_body = compact(source[vs_span[0]:vs_span[1] + 1])

    if "nvAmpereComputeVa40Valid(predicateGpuVa40,16u,16u)" not in re_body:
        errors.append("conditional render enable must validate 16B-aligned 40-bit predicate VA")
    if "(isInstanced&&frequencyDivisor==0u)" not in vs_body:
        errors.append("instanced vertex stream must reject frequencyDivisor == 0")
    return errors


class AmpereInstancedMsaaCond610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_weakened_predicate_va_guard_is_caught(self):
        mut = self.text.replace(
            "nvAmpereComputeVa40Valid(predicateGpuVa40, 16u, 16u)",
            "nvAmpereComputeVa40Valid(predicateGpuVa40, 4u, 4u)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("conditional render enable must validate 16B-aligned 40-bit predicate VA", audit(mut))

    def test_removed_divisor_zero_guard_is_caught(self):
        mut = self.text.replace("(isInstanced && frequencyDivisor == 0u)", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("instanced vertex stream must reject frequencyDivisor == 0", audit(mut))


if __name__ == "__main__":
    unittest.main()
