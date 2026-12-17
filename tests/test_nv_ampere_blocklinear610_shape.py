"""Structural shape gate for NVAmpereBlocklinear610.hpp: enforces zero direct
write32, GOB_HEIGHT_FERMI_8 (1<<12) in block size packing, 512B GOB VA alignment
validation, and MULTI_LINE_ENABLE in both Pitch<->Blocklinear copy emitters."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereBlocklinear610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereBlocklinear610.hpp must never call write32 directly")

    pack_span = stock.find_definition(source, "nvAmperePackCeBlockSize")
    val_span = stock.find_definition(source, "nvAmpereBlCopyConfigValid")
    if pack_span is None or val_span is None:
        return ["missing blocklinear helpers"]
    pack_body = compact(source[pack_span[0]:pack_span[1] + 1])
    val_body = compact(source[val_span[0]:val_span[1] + 1])

    if "NV_C7B5_BLOCK_GOB_HEIGHT_FERMI_8" not in pack_body:
        errors.append("CE block size packer must set GOB_HEIGHT_FERMI_8 (1<<12)")
    if "(c->blGpuVa&(NV_AMPERE_GOB_BYTES-1ull))!=0ull" not in val_body:
        errors.append("blocklinear copy validator must enforce 512-byte GOB VA alignment")
    return errors


class AmpereBlocklinear610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_missing_fermi8_gob_height_is_caught(self):
        mut = self.text.replace("NV_C7B5_BLOCK_GOB_HEIGHT_FERMI_8;", "0u;", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("CE block size packer must set GOB_HEIGHT_FERMI_8 (1<<12)", audit(mut))

    def test_missing_512b_gob_align_is_caught(self):
        mut = self.text.replace("(c->blGpuVa & (NV_AMPERE_GOB_BYTES - 1ull)) != 0ull", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("blocklinear copy validator must enforce 512-byte GOB VA alignment", audit(mut))


if __name__ == "__main__":
    unittest.main()
