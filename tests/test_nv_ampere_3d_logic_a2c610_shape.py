"""Structural shape gate for NVAmpere3dLogicA2c610.hpp: enforces zero direct
write32, Linear BGRA8 PRIME target enforcement, and 3D WFI + overlap checks in
nvAmpereEmit3dToPrime2dResolve610."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpere3dLogicA2c610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpere3dLogicA2c610.hpp must never call write32 directly")

    res_span = stock.find_definition(source, "nvAmpereEmit3dToPrime2dResolve610")
    if res_span is None:
        return ["missing nvAmpereEmit3dToPrime2dResolve610"]
    body = compact(source[res_span[0]:res_span[1] + 1])

    if "dstPrimeLinearBgra8->blocklinear||dstPrimeLinearBgra8->format!=NV_902D_FMT_A8R8G8B8" not in body:
        errors.append("PRIME resolve must require Linear BGRA8 (A8R8G8B8) destination")
    if "nvGspCeRangesOverlap64(src3dRenderTarget->gpuVa,srcBytes,dstPrimeLinearBgra8->gpuVa,dstBytes)" not in body:
        errors.append("PRIME resolve must reject overlapping src and dst GPU VAs")
    if "NV_C797_WAIT_FOR_IDLE" not in body or "nvFermi2dEmitSetSrcSurface610(s,src3dRenderTarget,true)" not in body:
        errors.append("PRIME resolve must emit 3D WAIT_FOR_IDLE and L1+L2 tex cache invalidation")
    return errors


class Ampere3dLogicA2c610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_linear_bgra8_guard_is_caught(self):
        mut = self.text.replace(
            "dstPrimeLinearBgra8->blocklinear || dstPrimeLinearBgra8->format != NV_902D_FMT_A8R8G8B8",
            "false",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("PRIME resolve must require Linear BGRA8 (A8R8G8B8) destination", audit(mut))

    def test_removed_overlap_check_is_caught(self):
        mut = self.text.replace(
            "nvGspCeRangesOverlap64(src3dRenderTarget->gpuVa, srcBytes, dstPrimeLinearBgra8->gpuVa, dstBytes)",
            "false",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("PRIME resolve must reject overlapping src and dst GPU VAs", audit(mut))


if __name__ == "__main__":
    unittest.main()
