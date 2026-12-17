"""Structural shape gate for NVAmpereTessStreamOut610.hpp: enforces zero direct
write32, bit i*4 encoding in SET_USER_CLIP_OP, and 256B alignment on Shader Local Memory."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereTessStreamOut610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereTessStreamOut610.hpp must never call write32 directly")

    clip_span = stock.find_definition(source, "nvC797EmitUserClipAndProvokingVertex")
    lmem_span = stock.find_definition(source, "nvC797EmitShaderLocalMemory3d")
    if clip_span is None or lmem_span is None:
        return ["missing tess/lmem/clip functions"]
    clip_body = compact(source[clip_span[0]:clip_span[1] + 1])
    lmem_body = compact(source[lmem_span[0]:lmem_span[1] + 1])

    if "opWord|=(1u<<(i*4u));" not in clip_body:
        errors.append("SET_USER_CLIP_OP must space plane i op bits by 4 bits (i*4)")
    if "nvAmpereComputeVa40Valid(backingGpuVa,backingSizeBytes,256u)" not in lmem_body:
        errors.append("3D Shader Local Memory must enforce 256-byte aligned 40-bit VA")
    return errors


class AmpereTessStreamOut610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_wrong_clip_op_stride_is_caught(self):
        mut = self.text.replace("opWord |= (1u << (i * 4u));", "opWord |= (1u << i);", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("SET_USER_CLIP_OP must space plane i op bits by 4 bits (i*4)", audit(mut))

    def test_weakened_lmem_alignment_is_caught(self):
        mut = self.text.replace("nvAmpereComputeVa40Valid(backingGpuVa, backingSizeBytes, 256u)",
                                "nvAmpereComputeVa40Valid(backingGpuVa, backingSizeBytes, 4u)", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("3D Shader Local Memory must enforce 256-byte aligned 40-bit VA", audit(mut))


if __name__ == "__main__":
    unittest.main()
