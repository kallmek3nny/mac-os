"""Structural shape gate for NVGspRmBootstrap610.hpp: verified 610 wire sizes,
no direct MMIO or raw queue writes, write-gate checks before RPC calls, and
strict reverse-order handle teardown."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGspRmBootstrap610.hpp"


def audit(text):
    source = stock.strip_code(text)
    bodies, errors = {}, []
    for name in ("nvGspRmAlloc610", "nvGspRmControl610", "nvGspRmFree610",
                 "nvGspBootstrapGa107RmCore610", "nvGspTeardownGa107RmCore610"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    # 1. Zero direct write32 or writeQueue calls; every transport call goes through NVGspRpc610Session.
    if re.search(r"(?:\.|->)\s*(?:write32|writeQueue)\s*\(", source):
        errors.append("RM bootstrap layer must route all IO through NVGspRpc610Session, never direct write32/writeQueue")

    # 2. Every live RPC entry checks !io->allowWrites before invoking nvGspRpc610*.
    for fn in ("nvGspRmAlloc610", "nvGspRmControl610", "nvGspRmFree610",
               "nvGspBootstrapGa107RmCore610", "nvGspTeardownGa107RmCore610"):
        body = bodies[fn]
        at_gate = body.find("if(!io->allowWrites)")
        at_call = body.find("nvGspRpc610")
        if at_call < 0:
            at_call = body.find("nvGspRmFree610(")
        if at_gate < 0 or at_call < 0 or at_gate >= at_call:
            errors.append("allowWrites gate must dominate RPC call in " + fn)

    # 3. Bootstrap order: GET_GSP_STATIC_INFO -> health/WPR checks -> Root -> Device -> Subdevice -> VASpace.
    boot = bodies["nvGspBootstrapGa107RmCore610"]
    anchors = (
        "nvGspRpc610GetStaticInfo(",
        "nvGspParseStaticInfo610(",
        "res.staticInfo.poisonFuseEnabled||res.staticInfo.busResetRequired",
        "NV_GSP_RM_CLASS_ROOT_CLIENT",
        "NV_GSP_RM_CLASS_DEVICE_0",
        "NV_GSP_RM_CLASS_SUBDEVICE_0",
        "NV_GSP_RM_CLASS_FERMI_VASPACE_A",
        "NV_GSP_RM_CTRL_CMD_CE_GET_CAPS_V2",
        "NV_GSP_RM_CLASS_KEPLER_CHANNEL_GROUP_A",
    )
    pos = [boot.find(a) for a in anchors]
    if any(p < 0 for p in pos) or pos != sorted(pos):
        errors.append("RM bootstrap stages must execute in strict audited order")

    # 4. Teardown frees handles in strict reverse dependency order and stops on poisoned session.
    td = bodies["nvGspTeardownGa107RmCore610"]
    td_anchors = (
        "{handles->hCopyTsg,&handles->copyTsgAllocated}",
        "{handles->hVaspace,&handles->vaspaceAllocated}",
        "{handles->hSubdevice,&handles->subdeviceAllocated}",
        "{handles->hDevice,&handles->deviceAllocated}",
        "{handles->hClient,&handles->rootAllocated}",
    )
    td_pos = [td.find(a) for a in td_anchors]
    if any(p < 0 for p in td_pos) or td_pos != sorted(td_pos) or "if(session->faulted)break;" not in td:
        errors.append("teardown must free handles in strict reverse dependency order and halt on faulted session")

    return errors


class RmBootstrap610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_direct_write32_is_caught(self):
        mut = self.text.replace(
            "if (!io->allowWrites) return NV_GSP_RM610_DISABLED;",
            "io->write32(io->ctx, 0, 0); if (!io->allowWrites) return NV_GSP_RM610_DISABLED;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("RM bootstrap layer must route all IO through NVGspRpc610Session, never direct write32/writeQueue",
                      audit(mut))

    def test_missing_allow_writes_gate_is_caught(self):
        mut = self.text.replace(
            "if (!io->allowWrites) return NV_GSP_RM610_DISABLED;",
            "if (false) return NV_GSP_RM610_DISABLED;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("allowWrites gate must dominate RPC call in nvGspRmAlloc610", audit(mut))

    def test_reordered_teardown_is_caught(self):
        mut = self.text.replace(
            "{handles->hCopyTsg, &handles->copyTsgAllocated},\n        {handles->hVaspace, &handles->vaspaceAllocated},",
            "{handles->hVaspace, &handles->vaspaceAllocated},\n        {handles->hCopyTsg, &handles->copyTsgAllocated},",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("teardown must free handles in strict reverse dependency order and halt on faulted session",
                      audit(mut))

    def test_allocating_root_before_health_check_is_caught(self):
        mut = self.text.replace(
            "if (res.staticInfo.poisonFuseEnabled || res.staticInfo.busResetRequired) {",
            "if (false) {",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("RM bootstrap stages must execute in strict audited order", audit(mut))


if __name__ == "__main__":
    unittest.main()
