"""Structural shape gate for NVGa107Supervisor610.hpp: enforces zero direct
write32, mandatory RC+TLB dual confirmation before unquarantine, and dead-read
wake escalation to LINK_LOST."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107Supervisor610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107Supervisor610.hpp must never call write32 directly")

    rec_span = stock.find_definition(source, "nvGa107SupervisorCompleteClientRecovery610")
    wake_span = stock.find_definition(source, "nvGa107SupervisorCompleteWake610")
    if rec_span is None or wake_span is None:
        return ["missing supervisor functions"]
    rec_body = compact(source[rec_span[0]:rec_span[1] + 1])
    wake_body = compact(source[wake_span[0]:wake_span[1] + 1])

    if "if(!rcResetConfirmed||!mmuTlbInvalidated)returnNV_SUP_OUTCOME_ERR_QUARANTINED;" not in rec_body:
        errors.append("client recovery must require both RC reset and MMU TLB invalidation")
    if "if(nvLooksLikeDeadRead(freshBoot0)){sup->lifecycle.state=NV_DRV_STATE_LINK_LOST;" not in wake_body:
        errors.append("wake must escalate dead BAR0 BOOT_0 reads to LINK_LOST")
    return errors


class Supervisor610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_tlb_confirmation_is_caught(self):
        mut = self.text.replace("if (!rcResetConfirmed || !mmuTlbInvalidated)", "if (!rcResetConfirmed)", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("client recovery must require both RC reset and MMU TLB invalidation", audit(mut))

    def test_removed_wake_dead_read_guard_is_caught(self):
        mut = self.text.replace("if (nvLooksLikeDeadRead(freshBoot0))", "if (false)", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("wake must escalate dead BAR0 BOOT_0 reads to LINK_LOST", audit(mut))


if __name__ == "__main__":
    unittest.main()
