"""Structural shape gate for NVGa107RcWatchdogIommu610.hpp: enforces zero direct
write32, RC_GET_ERROR_V2 recordSize <= 8192 guard, and 4KiB non-zero IOMMU VA guard."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107RcWatchdogIommu610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107RcWatchdogIommu610.hpp must never call write32 directly")

    rc_span = stock.find_definition(source, "nvGa107RcGetErrorV2610")
    mp_span = stock.find_definition(source, "nvGa107MemMapForGpuAccess610")
    if rc_span is None or mp_span is None:
        return ["missing RC/IOMMU functions"]
    rc_body = compact(source[rc_span[0]:rc_span[1] + 1])
    mp_body = compact(source[mp_span[0]:mp_span[1] + 1])

    if "if(recSz>NV_GA107_RC_ERROR_BUF_BYTES)returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in rc_body:
        errors.append("RC_GET_ERROR_V2 must reject outputRecordSize > 8192")
    if "if(!addr||(addr&0xfffu)!=0ull)returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in mp_body:
        errors.append("MAP_MEMORY_FOR_GPU_ACCESS must reject zero or non-4KiB-aligned IOMMU VA")
    return errors


class RcWatchdogIommu610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_rc_record_size_cap_is_caught(self):
        mut = self.text.replace(
            "if (recSz > NV_GA107_RC_ERROR_BUF_BYTES) return NV_GSP_RM610_ERR_WIRE_FORMAT;",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("RC_GET_ERROR_V2 must reject outputRecordSize > 8192", audit(mut))

    def test_removed_iommu_align_guard_is_caught(self):
        mut = self.text.replace(
            "if (!addr || (addr & 0xfffu) != 0ull) return NV_GSP_RM610_ERR_WIRE_FORMAT;",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("MAP_MEMORY_FOR_GPU_ACCESS must reject zero or non-4KiB-aligned IOMMU VA", audit(mut))


if __name__ == "__main__":
    unittest.main()
