"""Structural shape gate for NVGa107GspEventHeap610.hpp: enforces zero direct
write32, bValid guard on GSP features, and <200 notifier index bounds."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107GspEventHeap610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107GspEventHeap610.hpp must never call write32 directly")

    ft_span = stock.find_definition(source, "nvGa107GspQueryFeatures610")
    ev_span = stock.find_definition(source, "nvGa107EventSetNotification610")
    if ft_span is None or ev_span is None:
        return ["missing GSP/Event functions"]
    ft_body = compact(source[ft_span[0]:ft_span[1] + 1])
    ev_body = compact(source[ev_span[0]:ev_span[1] + 1])

    if "if(outBuf[4u]==0u)returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in ft_body:
        errors.append("GSP_GET_FEATURES must reject bValid == false")
    if "notifierIndex>=NV_GA107_NOTIF_MAXCOUNT" not in ev_body:
        errors.append("EVENT_SET_NOTIFICATION must reject notifierIndex >= MAXCOUNT (200)")
    return errors


class GspEventHeap610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_bvalid_guard_is_caught(self):
        mut = self.text.replace("if (outBuf[4u] == 0u) return NV_GSP_RM610_ERR_WIRE_FORMAT;", "// skipped", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("GSP_GET_FEATURES must reject bValid == false", audit(mut))

    def test_removed_notifier_bound_is_caught(self):
        mut = self.text.replace("notifierIndex >= NV_GA107_NOTIF_MAXCOUNT", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("EVENT_SET_NOTIFICATION must reject notifierIndex >= MAXCOUNT (200)", audit(mut))


if __name__ == "__main__":
    unittest.main()
