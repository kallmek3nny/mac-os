"""Structural shape gate for NVGa107PerfBar1Sem610.hpp: enforces zero direct
write32, Static BAR1 4KiB alignment check, and WPR inverted-bounds fail-closed check."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107PerfBar1Sem610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107PerfBar1Sem610.hpp must never call write32 directly")

    b1_span = stock.find_definition(source, "nvGa107FbQueryStaticBar1Info610")
    wp_span = stock.find_definition(source, "nvGa107FbQueryWprRegionInfo610")
    if b1_span is None or wp_span is None:
        return ["missing BAR1/WPR functions"]
    b1_body = compact(source[b1_span[0]:b1_span[1] + 1])
    wp_body = compact(source[wp_span[0]:wp_span[1] + 1])

    if "if(out->enabled&&(!out->sizeBytes||(out->startOffset&0xfffu)!=0ull||(out->sizeBytes&0xfffu)!=0ull))returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in b1_body:
        errors.append("Static BAR1 query must enforce non-zero 4KiB-aligned offset and size when enabled")
    if "if(out->wpr1End<out->wpr1Start||out->wpr2End<out->wpr2Start)returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in wp_body:
        errors.append("WPR region query must reject inverted start/end bounds")
    return errors


class PerfBar1Sem610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_bar1_align_guard_is_caught(self):
        mut = self.text.replace(
            "if (out->enabled && (!out->sizeBytes || (out->startOffset & 0xfffu) != 0ull || (out->sizeBytes & 0xfffu) != 0ull))\n        return NV_GSP_RM610_ERR_WIRE_FORMAT;",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("Static BAR1 query must enforce non-zero 4KiB-aligned offset and size when enabled", audit(mut))

    def test_removed_wpr_bounds_guard_is_caught(self):
        mut = self.text.replace(
            "if (out->wpr1End < out->wpr1Start || out->wpr2End < out->wpr2Start)\n        return NV_GSP_RM610_ERR_WIRE_FORMAT;",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("WPR region query must reject inverted start/end bounds", audit(mut))


if __name__ == "__main__":
    unittest.main()
