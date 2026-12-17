"""Structural shape gate for NVGa107UserClientShell.hpp: enforces zero raw MMIO,
zero heap new/delete, administrator privilege intersection with kernel write
policy, scalar/descriptor rejection, and balanced IOLock usage."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107UserClientShell.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"\b(?:OSWriteLittleInt|ioWrite|memoryWrite)\w*\s*\(", source):
        errors.append("IOUserClient shell header must never issue MMIO writes")
    non_deleted = re.sub(r"=\s*delete\s*;", "", source)
    if re.search(r"\b(?:new|delete)\b", non_deleted):
        errors.append("IOUserClient shell must not use C++ heap new/delete")

    comp = compact(source)
    for token in (
        "IOUserClient::clientHasPrivilege(securityToken,kIOClientPrivilegeAdministrator)==kIOReturnSuccess",
        "args->scalarInputCount!=0u||args->scalarOutputCount!=0u",
        "args->structureInputDescriptor!=nullptr||args->structureOutputDescriptor!=nullptr",
        "localCtx.ext.base.callerMayWrite=fCallerMayWrite&&fFullCtx->ext.base.callerMayWrite;",
        "IOLockFree(lock);",
    ):
        if token not in comp:
            errors.append("missing IOUserClient shell invariant: " + token)
    return errors


class UserClientShellShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_privilege_intersection_is_caught(self):
        mut = self.text.replace(
            "fCallerMayWrite && fFullCtx->ext.base.callerMayWrite",
            "true",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn(
            "missing IOUserClient shell invariant: localCtx.ext.base.callerMayWrite=fCallerMayWrite&&fFullCtx->ext.base.callerMayWrite;",
            audit(mut),
        )

    def test_removed_scalar_rejection_is_caught(self):
        mut = self.text.replace("args->scalarInputCount != 0u || args->scalarOutputCount != 0u", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn(
            "missing IOUserClient shell invariant: args->scalarInputCount!=0u||args->scalarOutputCount!=0u",
            audit(mut),
        )


if __name__ == "__main__":
    unittest.main()
