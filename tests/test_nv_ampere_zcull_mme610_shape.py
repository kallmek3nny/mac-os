"""Structural shape gate for NVAmpereZcullMme610.hpp: enforces zero direct write32,
aliquotTotal overflow refusal in ZCULL planner, and 4KiB ZCULL storage alignment."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereZcullMme610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereZcullMme610.hpp must never call write32 directly")

    pl_span = stock.find_definition(source, "nvAmpereComputeZcullPlan610")
    em_span = stock.find_definition(source, "nvC797EmitZcullRegionConfig")
    if pl_span is None or em_span is None:
        return ["missing ZCULL functions"]
    pl_body = compact(source[pl_span[0]:pl_span[1] + 1])
    em_body = compact(source[em_span[0]:em_span[1] + 1])

    if "totalAliq64>info->aliquotTotal" not in pl_body:
        errors.append("ZCULL planner must refuse allocations exceeding hardware aliquotTotal")
    if "nvAmpereComputeVa40Valid(storageGpuVa40,plan->backingStorageBytes,4096u)" not in em_body:
        errors.append("ZCULL emitter must enforce 4KiB-aligned 40-bit storage VA")
    return errors


class AmpereZcullMme610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_aliquot_cap_is_caught(self):
        mut = self.text.replace("totalAliq64 > info->aliquotTotal", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("ZCULL planner must refuse allocations exceeding hardware aliquotTotal", audit(mut))

    def test_weakened_zcull_storage_align_is_caught(self):
        mut = self.text.replace(
            "nvAmpereComputeVa40Valid(storageGpuVa40, plan->backingStorageBytes, 4096u)",
            "nvAmpereComputeVa40Valid(storageGpuVa40, plan->backingStorageBytes, 4u)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("ZCULL emitter must enforce 4KiB-aligned 40-bit storage VA", audit(mut))


if __name__ == "__main__":
    unittest.main()
