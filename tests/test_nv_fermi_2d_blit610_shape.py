"""Structural shape gate for NVFermi2dBlit610.hpp: enforces zero direct write32,
exact cl902d.h split around 0x0240 INVALIDATE_TEXTURE_DATA_CACHE, and 32.32
fixed-point FRAC-before-INT ordering in PIXELS_FROM_MEMORY."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVFermi2dBlit610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVFermi2dBlit610.hpp must never call write32 directly")

    src_span = stock.find_definition(source, "nvFermi2dEmitSetSrcSurface610")
    blit_span = stock.find_definition(source, "nvFermi2dEmitBlitCopyOrScale610")
    if src_span is None or blit_span is None:
        return ["missing 2D blit functions"]
    src_body = compact(source[src_span[0]:src_span[1] + 1])
    blit_body = compact(source[blit_span[0]:blit_span[1] + 1])

    if "NV_902D_SET_SRC_FORMAT,4u)" not in src_body or "NV_902D_SET_SRC_PITCH,5u)" not in src_body:
        errors.append("SRC surface setup must split at 0x0240 (4 dwords @ 0x230 + 5 dwords @ 0x244)")
    if "duDx&0xffffffffull);s->push[p++]=static_cast<NVU32>(duDx>>32);" not in blit_body:
        errors.append("PIXELS_FROM_MEMORY must emit DU_DX_FRAC before DU_DX_INT")
    return errors


class Fermi2dBlit610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_unsplit_src_surface_is_caught(self):
        mut = self.text.replace("NV_902D_SET_SRC_FORMAT, 4u)", "NV_902D_SET_SRC_FORMAT, 10u)", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("SRC surface setup must split at 0x0240 (4 dwords @ 0x230 + 5 dwords @ 0x244)", audit(mut))

    def test_swapped_dudx_frac_int_is_caught(self):
        mut = self.text.replace(
            "s->push[p++] = static_cast<NVU32>(duDx & 0xffffffffull);  // DU_DX_FRAC (0x8c0)\n"
            "    s->push[p++] = static_cast<NVU32>(duDx >> 32);            // DU_DX_INT  (0x8c4)",
            "s->push[p++] = static_cast<NVU32>(duDx >> 32);\n"
            "    s->push[p++] = static_cast<NVU32>(duDx & 0xffffffffull);",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("PIXELS_FROM_MEMORY must emit DU_DX_FRAC before DU_DX_INT", audit(mut))


if __name__ == "__main__":
    unittest.main()
