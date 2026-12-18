"""Structural shape gate for NVGa107EngineTopologyBoard610.hpp: enforces zero direct
write32, GET_ENGINES_V2 engineCount <= 84 bound, and zero-GPC/TPC fail-closed check."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107EngineTopologyBoard610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107EngineTopologyBoard610.hpp must never call write32 directly")

    en_span = stock.find_definition(source, "nvGa107GpuQueryEnginesV2610")
    fp_span = stock.find_definition(source, "nvGa107GpuQueryGpcTpcZcullFloorplan610")
    if en_span is None or fp_span is None:
        return ["missing Engine/Floorplan functions"]
    en_body = compact(source[en_span[0]:en_span[1] + 1])
    fp_body = compact(source[fp_span[0]:fp_span[1] + 1])

    if "if(!cnt||cnt>NV_GA107_GPU_MAX_ENGINES)returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in en_body:
        errors.append("GET_ENGINES_V2 must reject zero or >84 engineCount")
    if "if(out->totalGpcCount==0u||out->totalTpcCount==0u)returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in fp_body:
        errors.append("floorplan query must fail closed on zero GPC or TPC count")
    return errors


class EngineTopologyBoard610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_engine_count_cap_is_caught(self):
        mut = self.text.replace(
            "if (!cnt || cnt > NV_GA107_GPU_MAX_ENGINES) return NV_GSP_RM610_ERR_WIRE_FORMAT;",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("GET_ENGINES_V2 must reject zero or >84 engineCount", audit(mut))

    def test_removed_zero_tpc_guard_is_caught(self):
        mut = self.text.replace(
            "if (out->totalGpcCount == 0u || out->totalTpcCount == 0u)\n        return NV_GSP_RM610_ERR_WIRE_FORMAT;",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("floorplan query must fail closed on zero GPC or TPC count", audit(mut))


if __name__ == "__main__":
    unittest.main()
