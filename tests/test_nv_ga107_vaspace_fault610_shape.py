"""Structural shape gate for NVGa107VaspaceFault610.hpp: enforces zero direct
write32, 49-bit sparse page-range validation, and RC slot 0 protection on WST notifier."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107VaspaceFault610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107VaspaceFault610.hpp must never call write32 directly")

    vr_span = stock.find_definition(source, "nvGa107VasPageRangeValid")
    ws_span = stock.find_definition(source, "nvGa107ChannelSetWorkSubmitTokenNotifIndex610")
    if vr_span is None or ws_span is None:
        return ["missing VAS/Channel functions"]
    vr_body = compact(source[vr_span[0]:vr_span[1] + 1])
    ws_body = compact(source[ws_span[0]:ws_span[1] + 1])

    if "virtAddrHi>NV_GA107_VAS_MAX_VA_49" not in vr_body:
        errors.append("sparse VA validator must enforce 49-bit VA ceiling")
    if "notifIndex==0u" not in ws_body:
        errors.append("WST notifier setter must forbid overwriting RC error slot 0")
    return errors


class VaspaceFault610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_49bit_va_ceiling_is_caught(self):
        mut = self.text.replace("virtAddrHi > NV_GA107_VAS_MAX_VA_49", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("sparse VA validator must enforce 49-bit VA ceiling", audit(mut))

    def test_removed_slot0_rc_protection_is_caught(self):
        mut = self.text.replace("notifIndex == 0u", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("WST notifier setter must forbid overwriting RC error slot 0", audit(mut))


if __name__ == "__main__":
    unittest.main()
