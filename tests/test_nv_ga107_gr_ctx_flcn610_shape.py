"""Structural shape gate for NVGa107GrCtxFlcn610.hpp: enforces zero direct
write32, numSm <= 512 bounds check, and DMEM heapFree <= heapSize guard."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107GrCtxFlcn610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107GrCtxFlcn610.hpp must never call write32 directly")

    sm_span = stock.find_definition(source, "nvGa107GrQueryGlobalSmOrder610")
    dm_span = stock.find_definition(source, "nvGa107FlcnQueryDmemUsage610")
    if sm_span is None or dm_span is None:
        return ["missing GR/FLCN functions"]
    sm_body = compact(source[sm_span[0]:sm_span[1] + 1])
    dm_body = compact(source[dm_span[0]:dm_span[1] + 1])

    if "if(!numSm||numSm>NV_GA107_GR_GLOBAL_SM_MAX_COUNT||!numTpc)returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in sm_body:
        errors.append("GR_GET_GLOBAL_SM_ORDER must validate 1 <= numSm <= 512 and numTpc != 0")
    if "if(!sz||fr>sz)returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in dm_body:
        errors.append("FLCN_GET_DMEM_USAGE must reject heapSize == 0 or heapFree > heapSize")
    return errors


class GrCtxFlcn610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_sm_count_bound_is_caught(self):
        mut = self.text.replace(
            "if (!numSm || numSm > NV_GA107_GR_GLOBAL_SM_MAX_COUNT || !numTpc)\n        return NV_GSP_RM610_ERR_WIRE_FORMAT;",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("GR_GET_GLOBAL_SM_ORDER must validate 1 <= numSm <= 512 and numTpc != 0", audit(mut))

    def test_removed_dmem_bound_is_caught(self):
        mut = self.text.replace("if (!sz || fr > sz) return NV_GSP_RM610_ERR_WIRE_FORMAT;", "// skipped", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("FLCN_GET_DMEM_USAGE must reject heapSize == 0 or heapFree > heapSize", audit(mut))


if __name__ == "__main__":
    unittest.main()
