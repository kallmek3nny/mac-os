"""Structural shape gate for NVGa107PcieLink610.hpp: enforces zero direct write32,
GA107 Gen1..Gen4 speed cap, and strict power-of-two PCIe width validation."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107PcieLink610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107PcieLink610.hpp must never call write32 directly")

    spd_span = stock.find_definition(source, "nvGa107BusSetPcieSpeed610")
    bif_span = stock.find_definition(source, "nvGa107BifQueryLinkConfigRegs610")
    if spd_span is None or bif_span is None:
        return ["missing PCIe link functions"]
    spd_body = compact(source[spd_span[0]:spd_span[1] + 1])
    bif_body = compact(source[bif_span[0]:bif_span[1] + 1])

    if "speedCode>NV_GA107_PCIE_SPEED_GEN4_16000" not in spd_body:
        errors.append("PCIe speed setter must cap GA107 link speed at Gen4 (16 GT/s)")
    if "nvGa107PcieWidthValid(out->currentWidth)" not in bif_body:
        errors.append("BIF link status decoder must validate negotiated PCIe lane width")
    return errors


class PcieLink610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_gen4_cap_is_caught(self):
        mut = self.text.replace("speedCode > NV_GA107_PCIE_SPEED_GEN4_16000", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("PCIe speed setter must cap GA107 link speed at Gen4 (16 GT/s)", audit(mut))

    def test_removed_bif_width_check_is_caught(self):
        mut = self.text.replace("nvGa107PcieWidthValid(out->currentWidth)", "true", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("BIF link status decoder must validate negotiated PCIe lane width", audit(mut))


if __name__ == "__main__":
    unittest.main()
