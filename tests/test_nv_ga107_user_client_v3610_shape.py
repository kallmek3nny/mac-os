"""Structural shape gate for NVGa107UserClientV3610.hpp: enforces zero direct
write32, privilege gating on admin selectors 30/31, and slot bounds check on VRAM fill."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107UserClientV3610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107UserClientV3610.hpp must never call write32 directly")

    dp_span = stock.find_definition(source, "nvGa107UcDispatchV3Call610")
    if dp_span is None:
        return ["missing nvGa107UcDispatchV3Call610"]
    dp_body = compact(source[dp_span[0]:dp_span[1] + 1])

    if "if(in->op!=0u&&!b.callerMayWrite)returnNV_GA107_UC_ERR_DISABLED;" not in dp_body:
        errors.append("v3 dispatcher must enforce callerMayWrite privilege gating")
    if "totalBytes>slot.sizeBytes" not in dp_body:
        errors.append("selector 28 VRAM fill must enforce totalBytes <= slot.sizeBytes")
    return errors


class UserClientV3610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_privilege_gate_is_caught(self):
        mut = self.text.replace(
            "if (in->op != 0u && !b.callerMayWrite) return NV_GA107_UC_ERR_DISABLED;",
            "// skipped",
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("v3 dispatcher must enforce callerMayWrite privilege gating", audit(mut))

    def test_removed_vram_fill_bounds_check_is_caught(self):
        mut = self.text.replace("totalBytes > slot.sizeBytes", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("selector 28 VRAM fill must enforce totalBytes <= slot.sizeBytes", audit(mut))


if __name__ == "__main__":
    unittest.main()
