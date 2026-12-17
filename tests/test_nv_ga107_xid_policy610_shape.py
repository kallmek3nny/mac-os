"""Structural shape gate for NVGa107XidPolicy610.hpp: enforces zero direct
write32, Xid 79 -> PCI_LINK_LOST_FATAL classification, and conservative non-zero
unknown Xid handling."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107XidPolicy610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107XidPolicy610.hpp must never call write32 directly")

    cls_span = stock.find_definition(source, "nvGa107ClassifyXid610")
    if cls_span is None:
        return ["missing nvGa107ClassifyXid610"]
    body = compact(source[cls_span[0]:cls_span[1] + 1])

    if "caseNV_XID_FALLEN_OFF_THE_BUS:c.name=\"\";c.action=NV_XID_ACT_PCI_LINK_LOST_FATAL;" not in body:
        errors.append("Xid 79 must classify as NV_XID_ACT_PCI_LINK_LOST_FATAL")
    if "c.action=(xid==0u)?NV_XID_ACT_LOG_ONLY:NV_XID_ACT_RESET_CHANNEL;" not in body:
        errors.append("unknown non-zero Xid must fail conservatively to RESET_CHANNEL")
    return errors


class XidPolicy610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_downgraded_xid79_is_caught(self):
        mut = self.text.replace("NV_XID_ACT_PCI_LINK_LOST_FATAL", "NV_XID_ACT_LOG_ONLY", 2)
        self.assertNotEqual(mut, self.text)
        self.assertIn("Xid 79 must classify as NV_XID_ACT_PCI_LINK_LOST_FATAL", audit(mut))

    def test_ignored_unknown_xid_is_caught(self):
        mut = self.text.replace(
            "c.action = (xid == 0u) ? NV_XID_ACT_LOG_ONLY : NV_XID_ACT_RESET_CHANNEL;",
            "c.action = NV_XID_ACT_LOG_ONLY;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("unknown non-zero Xid must fail conservatively to RESET_CHANNEL", audit(mut))


if __name__ == "__main__":
    unittest.main()
