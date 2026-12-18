"""Structural shape gate for NVGa107IokitBootOrchestrator610.hpp: enforces zero direct
write32, dead BAR0 BOOT_0 check on bring-up, and clean-sleep rollback on RM error."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107IokitBootOrchestrator610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107IokitBootOrchestrator610.hpp must never call write32 directly")

    bu_span = stock.find_definition(source, "nvGa107OrchestratorBringUp610")
    sl_span = stock.find_definition(source, "nvGa107OrchestratorEnterSleep610")
    if bu_span is None or sl_span is None:
        return ["missing orchestrator functions"]
    bu_body = compact(source[bu_span[0]:bu_span[1] + 1])
    sl_body = compact(source[sl_span[0]:sl_span[1] + 1])

    if "if(nvLooksLikeDeadRead(boot0Observed)){orch->state=NV_ORCH_STATE_LINK_LOST;returnNV_ORCH_ERR_LINK_LOST;}" not in bu_body:
        errors.append("bring-up must fail closed to LINK_LOST on dead BAR0 BOOT_0")
    if "nvGa107SupervisorBeginSleep610(&orch->supervisor)" not in sl_body:
        errors.append("EnterSleep must consult nvGa107SupervisorBeginSleep610 before idling GPU")
    return errors


class IokitBootOrchestrator610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_dead_boot0_check_is_caught(self):
        mut = self.text.replace(
            "if (nvLooksLikeDeadRead(boot0Observed)) {\n        orch->state = NV_ORCH_STATE_LINK_LOST;\n        return NV_ORCH_ERR_LINK_LOST;\n    }",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("bring-up must fail closed to LINK_LOST on dead BAR0 BOOT_0", audit(mut))

    def test_removed_supervisor_sleep_gate_is_caught(self):
        mut = self.text.replace("nvGa107SupervisorBeginSleep610(&orch->supervisor)", "NV_SUP_OUTCOME_OK", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("EnterSleep must consult nvGa107SupervisorBeginSleep610 before idling GPU", audit(mut))


if __name__ == "__main__":
    unittest.main()
