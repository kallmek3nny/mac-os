"""Structural shape gate for NVGa107SurfaceMemCtrl610.hpp: enforces zero direct
write32, no-op surface flush refusal, and power-of-two page-size validation."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107SurfaceMemCtrl610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107SurfaceMemCtrl610.hpp must never call write32 directly")

    fl_span = stock.find_definition(source, "nvGa107SurfaceFlushGpuCache610")
    pg_span = stock.find_definition(source, "nvGa107MemQueryPageSize610")
    if fl_span is None or pg_span is None:
        return ["missing surface mem ctrl functions"]
    fl_body = compact(source[fl_span[0]:fl_span[1] + 1])
    pg_body = compact(source[pg_span[0]:pg_span[1] + 1])

    if "(!writeBack&&!invalidate)" not in fl_body:
        errors.append("per-surface L2 cache flush must refuse no-op requests")
    if "if(!nvGa107PageSizeValid(pg))returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in pg_body:
        errors.append("page-size query must reject non-power-of-two or out-of-range page sizes")
    return errors


class SurfaceMemCtrl610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_noop_flush_guard_is_caught(self):
        mut = self.text.replace("(!writeBack && !invalidate)", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("per-surface L2 cache flush must refuse no-op requests", audit(mut))

    def test_removed_page_size_guard_is_caught(self):
        mut = self.text.replace("if (!nvGa107PageSizeValid(pg)) return NV_GSP_RM610_ERR_WIRE_FORMAT;", "// unchecked", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("page-size query must reject non-power-of-two or out-of-range page sizes", audit(mut))


if __name__ == "__main__":
    unittest.main()
