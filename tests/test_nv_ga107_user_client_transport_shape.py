"""Structural shape gate for NVGa107UserClientTransport.hpp: enforces zero
direct write32, static_assert size pins on every ABI struct, write-privilege
enforcement, reserved-field checks, and refusal of userspace phys addrs."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107UserClientTransport.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107UserClientTransport.hpp must never call write32 directly")

    if source.count("static_assert(sizeof(") < 10:
        errors.append("every ABI struct must have a compile-time static_assert size pin")

    bodies = {}
    for name in ("nvGa107UcValidateCall", "nvGa107UcDispatchRuntimeCall610"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    val = bodies["nvGa107UcValidateCall"]
    if "if(spec.requiresWritePrivilege&&!callerMayWrite)returnNV_GA107_UC_ERR_DISABLED;" not in val:
        errors.append("nvGa107UcValidateCall must enforce write privilege on mutating selectors")

    disp = bodies["nvGa107UcDispatchRuntimeCall610"]
    if "NV_GA107_UC_ERR_RESERVED" not in disp or "nvGa107UcValidateCall(" not in disp:
        errors.append("dispatcher must call nvGa107UcValidateCall and reject non-zero reserved fields")
    if "caseNV_GA107_UC_SEL_REGISTER_BUFFER:returnNV_GA107_UC_ERR_ARGUMENT;" not in disp:
        errors.append("dispatcher must refuse direct REGISTER_BUFFER without kernel DMA backing")

    return errors


class Ga107UserClientTransportShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_missing_privilege_check_is_caught(self):
        mut = self.text.replace(
            "if (spec.requiresWritePrivilege && !callerMayWrite)\n        return NV_GA107_UC_ERR_DISABLED;",
            "",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("nvGa107UcValidateCall must enforce write privilege on mutating selectors", audit(mut))

    def test_removed_static_assert_is_caught(self):
        mut = self.text.replace("static_assert(sizeof(", "// removed(", 2)
        self.assertNotEqual(mut, self.text)
        self.assertIn("every ABI struct must have a compile-time static_assert size pin", audit(mut))


if __name__ == "__main__":
    unittest.main()
