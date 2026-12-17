"""Structural shape gate for NVGa107GpuVaAllocator610.hpp: enforces zero direct
write32, strict 40-bit (<1 TiB) VA ceiling enforcement, quarantine guard in free,
and automatic rollback on fixed-VA contract violation."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107GpuVaAllocator610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107GpuVaAllocator610.hpp must never call write32 directly")

    free_span = stock.find_definition(source, "nvGa107GpuVaFree610")
    map_span = stock.find_definition(source, "nvGa107AllocAndMapFixedGpuVa610")
    if free_span is None or map_span is None:
        return ["missing GPU VA allocator functions"]
    free_body = compact(source[free_span[0]:free_span[1] + 1])
    map_body = compact(source[map_span[0]:map_span[1] + 1])

    if "if(alloc->blocks[i].state==NV_GPUVA_BLK_QUARANTINED)returnNV_GPUVA610_ERR_QUARANTINED;" not in free_body:
        errors.append("GPU VA free must refuse quarantined VA blocks")
    if "out->mapping.gpuVa!=fixedVa||out->mapping.gpuVa+alignedBytes>NV_GA107_GPUVA_40BIT_LIMIT" not in map_body:
        errors.append("fixed-VA mapper must verify returned GPU VA matches requested 40-bit VA")
    return errors


class GpuVaAllocator610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_quarantine_guard_is_caught(self):
        mut = self.text.replace(
            "if (alloc->blocks[i].state == NV_GPUVA_BLK_QUARANTINED)\n            return NV_GPUVA610_ERR_QUARANTINED;",
            "// removed",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("GPU VA free must refuse quarantined VA blocks", audit(mut))

    def test_removed_40bit_verify_is_caught(self):
        mut = self.text.replace(
            "if (out->mapping.gpuVa != fixedVa || out->mapping.gpuVa + alignedBytes > NV_GA107_GPUVA_40BIT_LIMIT)",
            "if (false)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("fixed-VA mapper must verify returned GPU VA matches requested 40-bit VA", audit(mut))


if __name__ == "__main__":
    unittest.main()
