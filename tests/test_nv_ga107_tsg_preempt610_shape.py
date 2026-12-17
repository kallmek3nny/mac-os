"""Structural shape gate for NVGa107TsgPreempt610.hpp: enforces zero direct
write32, <= 1s manual preemption timeout cap, and strict ENGINE/PBDMA faultType
validation."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107TsgPreempt610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107TsgPreempt610.hpp must never call write32 directly")

    pre_span = stock.find_definition(source, "nvGa107TsgPreempt610")
    clr_span = stock.find_definition(source, "nvGa107FifoClearFaultedBit610")
    if pre_span is None or clr_span is None:
        return ["missing TSG preempt/fault functions"]
    pre_body = compact(source[pre_span[0]:pre_span[1] + 1])
    clr_body = compact(source[clr_span[0]:clr_span[1] + 1])

    if "timeoutUs>NV_GA107_TSG_PREEMPT_MAX_TIMEOUT_US" not in pre_body:
        errors.append("TSG preempt must enforce 1-second manual timeout ceiling")
    if "faultType!=NV_GA107_FIFO_FAULT_TYPE_ENGINE&&faultType!=NV_GA107_FIFO_FAULT_TYPE_PBDMA" not in clr_body:
        errors.append("CLEAR_FAULTED_BIT must allow only ENGINE or PBDMA faultType")
    return errors


class TsgPreempt610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_preempt_timeout_cap_is_caught(self):
        mut = self.text.replace("timeoutUs > NV_GA107_TSG_PREEMPT_MAX_TIMEOUT_US", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("TSG preempt must enforce 1-second manual timeout ceiling", audit(mut))

    def test_removed_fault_type_guard_is_caught(self):
        mut = self.text.replace(
            "(faultType != NV_GA107_FIFO_FAULT_TYPE_ENGINE && faultType != NV_GA107_FIFO_FAULT_TYPE_PBDMA)",
            "false",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("CLEAR_FAULTED_BIT must allow only ENGINE or PBDMA faultType", audit(mut))


if __name__ == "__main__":
    unittest.main()
