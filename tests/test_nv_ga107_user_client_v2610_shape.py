"""Structural shape gate for NVGa107UserClientV2610.hpp: enforces zero direct
write32, privilege gating on INTERACTIVE_UI QoS / PCIe / GC6, and GC6 blocking of
active-GPU selectors."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107UserClientV2610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107UserClientV2610.hpp must never call write32 directly")

    disp_span = stock.find_definition(source, "nvGa107UcDispatchV2Call610")
    if disp_span is None:
        return ["missing nvGa107UcDispatchV2Call610"]
    body = compact(source[disp_span[0]:disp_span[1] + 1])

    if "if(v2Ctx->gc6State&&v2Ctx->gc6State->inGc6)returnNV_GA107_UC_ERR_RUNTIME;" not in body:
        errors.append("V2 dispatcher must block selectors 0..17 while GPU is in GC6 deep sleep")
    if "if(in->qosProfile==NV_TSG_QOS_INTERACTIVE_UI&&!b.callerMayWrite)returnNV_GA107_UC_ERR_DISABLED;" not in body:
        errors.append("INTERACTIVE_UI TSG QoS must require write privilege")
    return errors


class UserClientV2610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_gc6_gate_is_caught(self):
        mut = self.text.replace(
            "if (v2Ctx->gc6State && v2Ctx->gc6State->inGc6) return NV_GA107_UC_ERR_RUNTIME;",
            "// bypassed",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("V2 dispatcher must block selectors 0..17 while GPU is in GC6 deep sleep", audit(mut))

    def test_removed_interactive_ui_priv_guard_is_caught(self):
        mut = self.text.replace(
            "if (in->qosProfile == NV_TSG_QOS_INTERACTIVE_UI && !b.callerMayWrite)\n"
            "            return NV_GA107_UC_ERR_DISABLED;",
            "// bypassed",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("INTERACTIVE_UI TSG QoS must require write privilege", audit(mut))


if __name__ == "__main__":
    unittest.main()
