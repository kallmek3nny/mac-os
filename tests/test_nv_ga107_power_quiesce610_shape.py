"""Structural shape gate for NVGa107PowerQuiesce610.hpp: enforces zero direct
write32, strict teardown -> intr disable -> UNLOADING_GUEST_DRIVER -> MAILBOX0
suspend ordering, and dead-read 0xFFFFFFFF rejection BEFORE testing bit 31."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107PowerQuiesce610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107PowerQuiesce610.hpp must never call write32 directly")

    span = stock.find_definition(source, "nvGa107GracefulUnloadAndQuiesce610")
    if span is None:
        return ["missing nvGa107GracefulUnloadAndQuiesce610"]
    body = compact(source[span[0]:span[1] + 1])

    anchors = (
        "nvGspTeardownGa107GraphicsChannel610(",
        "nvGa107RuntimeTeardown610(",
        "nvGa107IntrDisableAll610(",
        "nvGspRmSendUnloadingGuestDriver610(",
        "if(mb0==0xffffffffu){",
        "NV_GSP_LIBOS_PROCESSOR_SUSPENDED_BIT",
        "res.gspBootBackingReleaseAuthorized=true;",
    )
    pos = [body.find(a) for a in anchors]
    if any(p < 0 for p in pos) or pos != sorted(pos):
        errors.append("quiesce must run 3D/runtime teardown -> intr disable -> unload RPC -> dead-read check -> suspend bit -> release auth")
    return errors


class Ga107PowerQuiesce610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_dead_read_after_suspend_bit_is_caught(self):
        mut = self.text.replace(
            "if (mb0 == 0xffffffffu) {",
            "if (false) {",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn(
            "quiesce must run 3D/runtime teardown -> intr disable -> unload RPC -> dead-read check -> suspend bit -> release auth",
            audit(mut),
        )

    def test_missing_interrupt_disable_is_caught(self):
        mut = self.text.replace("nvGa107IntrDisableAll610(", "noop(", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn(
            "quiesce must run 3D/runtime teardown -> intr disable -> unload RPC -> dead-read check -> suspend bit -> release auth",
            audit(mut),
        )


if __name__ == "__main__":
    unittest.main()
