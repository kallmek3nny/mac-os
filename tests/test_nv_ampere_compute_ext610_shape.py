"""Structural shape gate for NVAmpereComputeExt610.hpp: enforces zero direct
write32, exact clc7c0.h 0x1698 shader-cache-invalidate offset, 256B inline QMD
alignment, and overlap check between pushbuffer and fence."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereComputeExt610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereComputeExt610.hpp must never call write32 directly")
    if "#define NV_C7C0_INVALIDATE_SHADER_CACHES_NO_WFI       0x1698u" not in text:
        errors.append("Compute shader cache invalidation must use clc7c0.h offset 0x1698u")

    qmd_span = stock.find_definition(source, "nvC7c0EmitInlineQmdUploadAndDispatch")
    sub_span = stock.find_definition(source, "nvC7c0SubmitComputeStreamAndWait610")
    if qmd_span is None or sub_span is None:
        return ["missing compute ext functions"]
    qmd_body = compact(source[qmd_span[0]:qmd_span[1] + 1])
    sub_body = compact(source[sub_span[0]:sub_span[1] + 1])

    if "nvAmpereComputeVa40Valid(qmdGpuVa,256ull,256u)" not in qmd_body:
        errors.append("inline QMD emitter must enforce 256-byte aligned 40-bit VA")
    if "nvGspCeRangesOverlap64(pushGpuVa,totalBytes,fenceGpuVa,4ull)" not in sub_body:
        errors.append("compute stream submitter must reject overlapping pushbuffer and fence VAs")
    return errors


class AmpereComputeExt610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_weakened_qmd_alignment_is_caught(self):
        mut = self.text.replace("nvAmpereComputeVa40Valid(qmdGpuVa, 256ull, 256u)",
                                "nvAmpereComputeVa40Valid(qmdGpuVa, 4ull, 4u)", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("inline QMD emitter must enforce 256-byte aligned 40-bit VA", audit(mut))

    def test_removed_overlap_check_is_caught(self):
        mut = self.text.replace("nvGspCeRangesOverlap64(pushGpuVa, totalBytes, fenceGpuVa, 4ull)", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("compute stream submitter must reject overlapping pushbuffer and fence VAs", audit(mut))


if __name__ == "__main__":
    unittest.main()
