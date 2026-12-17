"""Structural shape gate for NVGa107ChannelRecovery610.hpp: enforces zero direct
write32, strict STOP_CHANNEL + RESET_CHANNEL ordering before clearing faulted
flags, re-quarantine on failed RM teardown, and multi-engine check before
clearing buffer quarantine."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107ChannelRecovery610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107ChannelRecovery610.hpp must never call write32 directly")

    rec_span = stock.find_definition(source, "nvGa107RecoverFaultedChannel610")
    clr_span = stock.find_definition(source, "nvGa107ClearBufferQuarantineIfAllChannelsHealthy610")
    if rec_span is None or clr_span is None:
        return ["missing recovery functions"]
    rec_body = compact(source[rec_span[0]:rec_span[1] + 1])
    clr_body = compact(source[clr_span[0]:clr_span[1] + 1])

    idx_stop = rec_body.find("nvGa107StopChannel610(")
    idx_reset = rec_body.find("nvGa107ResetChannel610(")
    idx_unfault = rec_body.find("targetSubmit->faulted=false;")
    if idx_stop < 0 or idx_reset < 0 or idx_unfault < 0 or not (idx_stop < idx_reset < idx_unfault):
        errors.append("recovery must succeed on STOP_CHANNEL then RESET_CHANNEL before clearing faulted")
    if "if(!res.channelTornDown){targetSubmit->faulted=true;targetSubmit->obligations.quarantineChannel=true;" not in rec_body:
        errors.append("recovery must re-quarantine channel if RM handle teardown fails")
    for token in ("if(rt->session.faulted)return0u;",
                  "if(rt->ceSubmit.faulted||rt->ceSubmit.obligations.quarantineChannel)return0u;",
                  "if(rt->computeSubmit.faulted||rt->computeSubmit.obligations.quarantineChannel)return0u;",
                  "if(opt3dSubmit&&(opt3dSubmit->faulted||opt3dSubmit->obligations.quarantineChannel))return0u;"):
        if token not in clr_body:
            errors.append("missing multi-engine buffer unquarantine guard: " + token)
    return errors


class ChannelRecovery610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_clearing_fault_before_reset_is_caught(self):
        mut = self.text.replace(
            "const auto resetSt = nvGa107ResetChannel610(",
            "targetSubmit->faulted = false; const auto resetSt = nvGa107ResetChannel610(",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("recovery must succeed on STOP_CHANNEL then RESET_CHANNEL before clearing faulted", audit(mut))

    def test_missing_teardown_requarantine_is_caught(self):
        mut = self.text.replace(
            "targetSubmit->faulted = true;\n        targetSubmit->obligations.quarantineChannel = true;",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("recovery must re-quarantine channel if RM handle teardown fails", audit(mut))

    def test_missing_3d_unquarantine_guard_is_caught(self):
        mut = self.text.replace(
            "if (opt3dSubmit && (opt3dSubmit->faulted || opt3dSubmit->obligations.quarantineChannel)) return 0u;",
            "// removed",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("missing multi-engine buffer unquarantine guard: if(opt3dSubmit&&(opt3dSubmit->faulted||opt3dSubmit->obligations.quarantineChannel))return0u;",
                      audit(mut))


if __name__ == "__main__":
    unittest.main()
