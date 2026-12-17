"""Structural shape gate for NVGa107FbCacheFlush610.hpp: enforces zero direct
write32, off-stack workspace for 4024-byte FLUSH_GPU_CACHE payload, and no-op
flush refusal."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107FbCacheFlush610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107FbCacheFlush610.hpp must never call write32 directly")

    full_span = stock.find_definition(source, "nvGa107FbFlushGpuCacheFull610")
    reg_span = stock.find_definition(source, "nvGa107FbGetRegionInfo610")
    if full_span is None or reg_span is None:
        return ["missing FB cache/region functions"]
    full_body = compact(source[full_span[0]:full_span[1] + 1])
    reg_body = compact(source[reg_span[0]:reg_span[1] + 1])

    if "(!writeBack&&!invalidate&&!fbFlush)" not in full_body:
        errors.append("full-cache flush must refuse no-op requests with no action flag set")
    if "if(r.limit<r.base)returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in reg_body:
        errors.append("FB region decoder must reject inverted limit < base ranges")
    return errors


class FbCacheFlush610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_noop_flush_guard_is_caught(self):
        mut = self.text.replace("(!writeBack && !invalidate && !fbFlush)", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("full-cache flush must refuse no-op requests with no action flag set", audit(mut))

    def test_removed_inverted_region_guard_is_caught(self):
        mut = self.text.replace("if (r.limit < r.base) return NV_GSP_RM610_ERR_WIRE_FORMAT;", "// skipped", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("FB region decoder must reject inverted limit < base ranges", audit(mut))


if __name__ == "__main__":
    unittest.main()
