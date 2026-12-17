"""Structural shape gate for NVGa107CeTopology610.hpp: enforces zero direct
write32, DECOMP-only CE exclusion from async copy roles, and PCE presence check."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107CeTopology610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107CeTopology610.hpp must never call write32 directly")

    sel_span = stock.find_definition(source, "nvGa107SelectOptimalCopyEngines610")
    if sel_span is None:
        return ["missing nvGa107SelectOptimalCopyEngines610"]
    body = compact(source[sel_span[0]:sel_span[1] + 1])

    if "if(e.isDecompOnly)continue;" not in body:
        errors.append("CE selector must exclude DECOMP-only CEs from async copy roles")
    if "if(!e.present||e.pceCount==0u)continue;" not in body:
        errors.append("CE selector must ignore stubbed CEs with zero PCEs")
    return errors


class CeTopology610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_decomp_exclusion_is_caught(self):
        mut = self.text.replace("if (e.isDecompOnly) continue;", "// allowed", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("CE selector must exclude DECOMP-only CEs from async copy roles", audit(mut))

    def test_removed_pce_check_is_caught(self):
        mut = self.text.replace("if (!e.present || e.pceCount == 0u) continue;", "// unchecked", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("CE selector must ignore stubbed CEs with zero PCEs", audit(mut))


if __name__ == "__main__":
    unittest.main()
