"""Structural shape gate for NVGa107GpuIdentityTimer610.hpp: enforces zero direct
write32, ASCII sanitization of GPU name strings, and monotonicity enforcement on
GPU<->CPU timestamp correlation samples."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107GpuIdentityTimer610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107GpuIdentityTimer610.hpp must never call write32 directly")

    name_span = stock.find_definition(source, "nvGa107QueryGpuNameStrings610")
    corr_span = stock.find_definition(source, "nvGa107QueryGpuCpuTimeCorrelation610")
    if name_span is None or corr_span is None:
        return ["missing identity/timer functions"]
    name_body = compact(source[name_span[0]:name_span[1] + 1])
    corr_body = compact(source[corr_span[0]:corr_span[1] + 1])

    if "nvGa107SanitizeAscii64(" not in name_body:
        errors.append("GPU name query must sanitize ASCII strings before returning")
    if "out->samples[i].cpuTime<out->samples[i-1u].cpuTime||out->samples[i].gpuTimeNs<out->samples[i-1u].gpuTimeNs" not in corr_body:
        errors.append("GPU/CPU timestamp correlation must reject non-monotonic clock samples")
    return errors


class GpuIdentityTimer610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_ascii_sanitizer_is_caught(self):
        mut = self.text.replace("nvGa107SanitizeAscii64(", "memcpy_raw(")
        self.assertNotEqual(mut, self.text)
        self.assertIn("GPU name query must sanitize ASCII strings before returning", audit(mut))

    def test_removed_monotonicity_check_is_caught(self):
        mut = self.text.replace(
            "out->samples[i].cpuTime < out->samples[i - 1u].cpuTime ||\n"
            "                out->samples[i].gpuTimeNs < out->samples[i - 1u].gpuTimeNs",
            "false",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("GPU/CPU timestamp correlation must reject non-monotonic clock samples", audit(mut))


if __name__ == "__main__":
    unittest.main()
