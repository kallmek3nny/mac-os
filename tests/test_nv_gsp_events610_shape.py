"""Structural shape gate for NVGspEvents610.hpp: enforces zero MMIO writes,
fail-closed RC/recovery/fatal handling, and bounded NUL-terminated Xid copy."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGspEvents610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGspEvents610.hpp must never call write32")

    bodies = {}
    for name in ("nvGspDecodeOsErrorLog610", "nvGspEventTracker610SubmissionAllowed",
                 "nvGspEventTracker610Handle"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    if "log.errString[NV_GSP_EVENT610_XID_TEXT_CAPACITY-1u]=0;" not in bodies["nvGspDecodeOsErrorLog610"]:
        errors.append("OS_ERROR_LOG decoder must always NUL-terminate errString")

    allow = bodies["nvGspEventTracker610SubmissionAllowed"]
    for flag in ("!tracker->fatalGspEventObserved", "!tracker->rcFaulted",
                 "!tracker->recoveryActionRequired", "!tracker->lockdownEngaged"):
        if flag not in allow:
            errors.append("submission gate missing check: " + flag)

    handle = bodies["nvGspEventTracker610Handle"]
    for evt in ("NV_GSP_EVENT610_POST_EVENT", "NV_GSP_EVENT610_RC_TRIGGERED",
                "NV_GSP_EVENT610_OS_ERROR_LOG", "NV_GSP_EVENT610_GSP_LOCKDOWN_NOTICE",
                "NV_GSP_EVENT610_RECOVERY_ACTION", "NV_GSP_EVENT610_FORCED_DRIVER_SHUTDOWN",
                "NV_GSP_EVENT610_PMU_HALTED", "NV_GSP_EVENT610_TRIGGER_BUGCHECK"):
        if evt not in handle:
            errors.append("event handler missing case: " + evt)
    return errors


class GspEvents610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_missing_nul_terminator_is_caught(self):
        mut = self.text.replace(
            "log.errString[NV_GSP_EVENT610_XID_TEXT_CAPACITY - 1u] = 0;", "", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("OS_ERROR_LOG decoder must always NUL-terminate errString", audit(mut))

    def test_missing_lockdown_gate_is_caught(self):
        mut = self.text.replace("&&\n           !tracker->lockdownEngaged", "", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("submission gate missing check: !tracker->lockdownEngaged", audit(mut))


if __name__ == "__main__":
    unittest.main()
