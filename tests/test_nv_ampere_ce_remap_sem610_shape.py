"""Structural shape gate for NVAmpereCeRemapSem610.hpp: enforces zero direct
write32, clc7b5.h reduction-op hole validation, and 16B alignment for 4-word TS."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereCeRemapSem610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereCeRemapSem610.hpp must never call write32 directly")

    op_span = stock.find_definition(source, "nvC7b5SemReductionOpValid")
    s6_span = stock.find_definition(source, "nvC7b5BuildSem64ReleasePush610")
    if op_span is None or s6_span is None:
        return ["missing C7B5 semaphore helpers"]
    op_body = compact(source[op_span[0]:op_span[1] + 1])
    s6_body = compact(source[s6_span[0]:s6_span[1] + 1])

    if "(op<=NV_C7B5_SEM_RED_DEC)||(op>=NV_C7B5_SEM_RED_FADD&&op<=NV_C7B5_SEM_RED_FMAX)" not in op_body:
        errors.append("reduction-op validator must reject clc7b5.h invalid holes 8/9/13/14/15")
    if "constNVU32align=withTimestamp16B?16u:8u;" not in s6_body:
        errors.append("64-bit semaphore release must require 16B alignment when 4-word timestamp enabled")
    return errors


class AmpereCeRemapSem610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_weakened_reduction_hole_check_is_caught(self):
        mut = self.text.replace(
            "(op <= NV_C7B5_SEM_RED_DEC) ||\n           (op >= NV_C7B5_SEM_RED_FADD && op <= NV_C7B5_SEM_RED_FMAX)",
            "op <= 15u",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("reduction-op validator must reject clc7b5.h invalid holes 8/9/13/14/15", audit(mut))

    def test_weakened_ts_alignment_is_caught(self):
        mut = self.text.replace(
            "const NVU32 align = withTimestamp16B ? 16u : 8u;",
            "const NVU32 align = 4u;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("64-bit semaphore release must require 16B alignment when 4-word timestamp enabled", audit(mut))


if __name__ == "__main__":
    unittest.main()
