"""Structural shape gate for NVGa107Gc6Bios610.hpp: enforces zero direct write32,
active-client/quarantine GC6 entry refusal, and awake GC6 exit refusal."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107Gc6Bios610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107Gc6Bios610.hpp must never call write32 directly")

    ent_span = stock.find_definition(source, "nvGa107Gc6Enter610")
    ext_span = stock.find_definition(source, "nvGa107Gc6Exit610")
    if ent_span is None or ext_span is None:
        return ["missing GC6 functions"]
    ent_body = compact(source[ent_span[0]:ent_span[1] + 1])
    ext_body = compact(source[ext_span[0]:ext_span[1] + 1])

    if "if(gc6->inGc6||activeClientCount>0u||anyClientQuarantined)returnNV_GSP_RM610_ERR_GPU_UNHEALTHY;" not in ent_body:
        errors.append("GC6 entry must refuse when already in GC6, clients active, or any client quarantined")
    if "if(!gc6->inGc6)returnNV_GSP_RM610_ERR_GPU_UNHEALTHY;" not in ext_body:
        errors.append("GC6 exit must refuse when GPU is not in GC6")
    return errors


class Gc6Bios610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_gc6_client_guard_is_caught(self):
        mut = self.text.replace("if (gc6->inGc6 || activeClientCount > 0u || anyClientQuarantined)", "if (gc6->inGc6)", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("GC6 entry must refuse when already in GC6, clients active, or any client quarantined", audit(mut))

    def test_removed_gc6_exit_guard_is_caught(self):
        mut = self.text.replace("if (!gc6->inGc6) return NV_GSP_RM610_ERR_GPU_UNHEALTHY;", "// skipped", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("GC6 exit must refuse when GPU is not in GC6", audit(mut))


if __name__ == "__main__":
    unittest.main()
