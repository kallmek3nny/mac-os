"""Structural shape gate for NVGa107VramDiagCbc610.hpp: enforces zero direct
write32, power-of-two CBC cacheline check, and <=8 carveout entry bounds."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107VramDiagCbc610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107VramDiagCbc610.hpp must never call write32 directly")

    cb_span = stock.find_definition(source, "nvGa107FbQueryCbcBaseAddr610")
    cv_span = stock.find_definition(source, "nvGa107FbQueryCarveoutRegions610")
    if cb_span is None or cv_span is None:
        return ["missing CBC/Carveout functions"]
    cb_body = compact(source[cb_span[0]:cb_span[1] + 1])
    cv_body = compact(source[cv_span[0]:cv_span[1] + 1])

    if "if(!out->compCacheLineSize||(out->compCacheLineSize&(out->compCacheLineSize-1u))!=0u)returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in cb_body:
        errors.append("CBC query must validate power-of-two compCacheLineSize")
    if "if(n>NV_GA107_FB_CARVEOUT_MAX_ENTRIES)returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in cv_body:
        errors.append("carveout query must cap numCarveouts <= 8")
    return errors


class VramDiagCbc610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_cbc_pow2_guard_is_caught(self):
        mut = self.text.replace(
            "if (!out->compCacheLineSize || (out->compCacheLineSize & (out->compCacheLineSize - 1u)) != 0u)\n        return NV_GSP_RM610_ERR_WIRE_FORMAT;",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("CBC query must validate power-of-two compCacheLineSize", audit(mut))

    def test_removed_carveout_cap_is_caught(self):
        mut = self.text.replace(
            "if (n > NV_GA107_FB_CARVEOUT_MAX_ENTRIES) return NV_GSP_RM610_ERR_WIRE_FORMAT;",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("carveout query must cap numCarveouts <= 8", audit(mut))


if __name__ == "__main__":
    unittest.main()
