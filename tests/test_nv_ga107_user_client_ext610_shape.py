"""Structural shape gate for NVGa107UserClientExt610.hpp: enforces zero direct
write32, static_assert size pins on all extended ABI structs, write-privilege
enforcement, kernel-private fbBase / Intel peer DMA sink, and event gating."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107UserClientExt610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107UserClientExt610.hpp must never call write32 directly")
    if source.count("static_assert(sizeof(") < 8:
        errors.append("all 8 extended ABI structs must carry static_assert size pins")

    bodies = {}
    for name in ("nvGa107UcValidateExtCall", "nvGa107UcDispatchExtendedCall610"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    if "if(spec.requiresWritePrivilege&&!callerMayWrite)returnNV_GA107_UC_ERR_DISABLED;" not in bodies["nvGa107UcValidateExtCall"]:
        errors.append("extended validator must enforce write privilege on mutating selectors")

    disp = bodies["nvGa107UcDispatchExtendedCall610"]
    for req in ("nvGa107RuntimeAllocVidmem610(", "nvGa107RuntimeFreeVidmem610(",
                "nvAmpere3dSubmitClearAndWait610(", "nvAmpere3dSubmitStreamAndWait610(",
                "nvGa107OffloadFrameToIntelSink610(", "ctx->kernelIntelSink",
                "nvGspEventTracker610SubmissionAllowed(&rt->events)"):
        if req not in disp:
            errors.append("extended dispatcher missing required wiring: " + req)
    return errors


class Ga107UserClientExt610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_missing_privilege_check_is_caught(self):
        mut = self.text.replace(
            "if (spec.requiresWritePrivilege && !callerMayWrite) return NV_GA107_UC_ERR_DISABLED;", "", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("extended validator must enforce write privilege on mutating selectors", audit(mut))

    def test_missing_kernel_sink_anchor_is_caught(self):
        mut = self.text.replace("ctx->kernelIntelSink", "nullptr", 2)
        self.assertNotEqual(mut, self.text)
        self.assertIn("extended dispatcher missing required wiring: ctx->kernelIntelSink", audit(mut))


if __name__ == "__main__":
    unittest.main()
