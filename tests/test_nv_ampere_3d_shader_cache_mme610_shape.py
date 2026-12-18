"""Structural shape gate for NVAmpere3dShaderCacheMme610.hpp: enforces zero direct
write32, 256B 40-bit shader VA validation, and WFI vs NO_WFI bitmask separation."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpere3dShaderCacheMme610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpere3dShaderCacheMme610.hpp must never call write32 directly")

    ps_span = stock.find_definition(source, "nvC797EmitPipelineShaderStage")
    cb_span = stock.find_definition(source, "nvC797Emit3dShaderCacheBarrier")
    if ps_span is None or cb_span is None:
        return ["missing shader stage/cache barrier functions"]
    ps_body = compact(source[ps_span[0]:ps_span[1] + 1])
    cb_body = compact(source[cb_span[0]:cb_span[1] + 1])

    if "nvAmpereComputeVa40Valid(desc->programVa40,256u,256u)" not in ps_body:
        errors.append("pipeline shader binder must enforce 256B-aligned 40-bit program VA")
    if "constNVU32allowed=noWfi?NV_C797_3D_INV_NOWFI_MASK:NV_C797_3D_INV_WFI_MASK;" not in cb_body:
        errors.append("3D shader cache barrier must separate NO_WFI vs WFI valid masks")
    return errors


class Ampere3dShaderCacheMme610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_weakened_program_va_align_is_caught(self):
        mut = self.text.replace(
            "nvAmpereComputeVa40Valid(desc->programVa40, 256u, 256u)",
            "nvAmpereComputeVa40Valid(desc->programVa40, 4u, 4u)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("pipeline shader binder must enforce 256B-aligned 40-bit program VA", audit(mut))

    def test_removed_nowfi_mask_separation_is_caught(self):
        mut = self.text.replace(
            "const NVU32 allowed = noWfi ? NV_C797_3D_INV_NOWFI_MASK : NV_C797_3D_INV_WFI_MASK;",
            "const NVU32 allowed = NV_C797_3D_INV_WFI_MASK;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("3D shader cache barrier must separate NO_WFI vs WFI valid masks", audit(mut))


if __name__ == "__main__":
    unittest.main()
