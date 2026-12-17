"""Structural shape gate for NVGa107BusClock610.hpp: enforces zero direct
write32, NVIDIA vendor ID verification, 16 MiB BAR0 minimum validation, and
INVALID clock sample filtering."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107BusClock610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107BusClock610.hpp must never call write32 directly")
    comp = compact(source)
    for token in (
        "if(info.vendorId!=NV_GA107_PCI_VENDOR_NVIDIA||!info.deviceId)returnNV_GSP_RM610_ERR_WIRE_FORMAT;",
        "if(topo.bar0SizeBytes<16ull*1024ull*1024ull)returnNV_GSP_RM610_ERR_WIRE_FORMAT;",
        "gpc==NV_GA107_CLK_PMUMON_INVALID||dram==NV_GA107_CLK_PMUMON_INVALID",
    ):
        if token not in comp:
            errors.append("missing Bus/Clock safety invariant: " + token)
    return errors


class BusClock610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_vendor_check_is_caught(self):
        mut = self.text.replace(
            "if (info.vendorId != NV_GA107_PCI_VENDOR_NVIDIA || !info.deviceId)\n        return NV_GSP_RM610_ERR_WIRE_FORMAT;",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("missing Bus/Clock safety invariant: if(info.vendorId!=NV_GA107_PCI_VENDOR_NVIDIA||!info.deviceId)returnNV_GSP_RM610_ERR_WIRE_FORMAT;",
                      audit(mut))

    def test_removed_bar0_check_is_caught(self):
        mut = self.text.replace(
            "if (topo.bar0SizeBytes < 16ull * 1024ull * 1024ull)\n        return NV_GSP_RM610_ERR_WIRE_FORMAT;",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("missing Bus/Clock safety invariant: if(topo.bar0SizeBytes<16ull*1024ull*1024ull)returnNV_GSP_RM610_ERR_WIRE_FORMAT;",
                      audit(mut))


if __name__ == "__main__":
    unittest.main()
