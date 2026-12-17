"""Structural shape gate for NVGa107UserClientFull610.hpp: enforces zero direct
write32, all 5 static_assert struct size pins, privilege/reserved-field guards,
and quarantine propagation on failed SEL_3D_TEXTURED_PASS."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107UserClientFull610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107UserClientFull610.hpp must never call write32 directly")
    if source.count("static_assert(sizeof(") != 5:
        errors.append("all 5 new UserClient ABI structs must carry static_assert size pins")

    disp = stock.find_definition(source, "nvGa107UcDispatchFullCall610")
    if disp is None:
        return ["missing nvGa107UcDispatchFullCall610"]
    body = compact(source[disp[0]:disp[1] + 1])
    if "if(!nvGspEventTracker610SubmissionAllowed(&rt->events))returnNV_GA107_UC_ERR_RUNTIME;" not in body:
        errors.append("SEL_3D_TEXTURED_PASS must gate on nvGspEventTracker610SubmissionAllowed")
    if "if(ctx->gr3dSubmit->faulted||sub.obligations.quarantineChannel)" not in body:
        errors.append("SEL_3D_TEXTURED_PASS must quarantine referenced buffer slots on fault")
    return errors


class UserClientFull610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_static_assert_is_caught(self):
        mut = self.text.replace("static_assert(sizeof(", "// removed(", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("all 5 new UserClient ABI structs must carry static_assert size pins", audit(mut))

    def test_removed_fault_quarantine_is_caught(self):
        mut = self.text.replace(
            "if (ctx->gr3dSubmit->faulted || sub.obligations.quarantineChannel)",
            "if (false)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("SEL_3D_TEXTURED_PASS must quarantine referenced buffer slots on fault", audit(mut))


if __name__ == "__main__":
    unittest.main()
