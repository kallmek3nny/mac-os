"""Structural shape gate for NVGa107DriverLifecycle.hpp: enforces zero direct
write32, PCIe dead-read -> LINK_LOST isolation on IRQ and wake, and refusal to
resume from anything other than SUSPENDED_CLEAN."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107DriverLifecycle.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107DriverLifecycle.hpp must never call write32 directly")

    irq_span = stock.find_definition(source, "nvGa107DriverServiceInterrupt610")
    res_span = stock.find_definition(source, "nvGa107DriverResumeFromSleep610")
    if irq_span is None or res_span is None:
        return ["missing lifecycle functions"]
    irq_body = compact(source[irq_span[0]:irq_span[1] + 1])
    res_body = compact(source[res_span[0]:res_span[1] + 1])

    if "lc->state=NV_DRV_STATE_LINK_LOST;rt->session.faulted=true;" not in irq_body:
        errors.append("IRQ dead read must transition to LINK_LOST and fault session")
    if "if(lc->state!=NV_DRV_STATE_SUSPENDED_CLEAN)returnNV_LIFE610_ERR_STATE;" not in res_body:
        errors.append("resume must only be allowed from SUSPENDED_CLEAN")
    if "!nvGa107ProbeBar0Boot0Alive610(bar0Io,&boot0)" not in res_body:
        errors.append("resume must verify BAR0 BOOT_0 liveness before re-enabling interrupts")
    return errors


class DriverLifecycleShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_irq_link_lost_is_caught(self):
        mut = self.text.replace(
            "lc->state = NV_DRV_STATE_LINK_LOST;\n        rt->session.faulted = true;",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("IRQ dead read must transition to LINK_LOST and fault session", audit(mut))

    def test_weakened_resume_state_gate_is_caught(self):
        mut = self.text.replace(
            "if (lc->state != NV_DRV_STATE_SUSPENDED_CLEAN) return NV_LIFE610_ERR_STATE;",
            "// allowed from any state",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("resume must only be allowed from SUSPENDED_CLEAN", audit(mut))


if __name__ == "__main__":
    unittest.main()
