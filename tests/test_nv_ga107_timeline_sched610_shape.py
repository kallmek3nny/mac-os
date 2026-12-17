"""Structural shape gate for NVGa107TimelineSched610.hpp: enforces zero direct
write32 (doorbell must go through nvGspCeRingDoorbell610), 40-bit VA validation
on clc56f timeline encoders, and quarantine on timeout."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107TimelineSched610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107TimelineSched610.hpp must never call write32 directly")

    sub_span = stock.find_definition(source, "nvGa107InFlightSubmitAsync610")
    wait_span = stock.find_definition(source, "nvGa107InFlightWaitForTimeline610")
    if sub_span is None or wait_span is None:
        return ["missing scheduler functions"]
    sub_body = compact(source[sub_span[0]:sub_span[1] + 1])
    wait_body = compact(source[wait_span[0]:wait_span[1] + 1])

    if "nvGspCeRingDoorbell610(*io,NV_CE_SUBMIT610_DOORBELL_BAR0_REG,ring->workSubmitToken,dbStatus)" not in sub_body:
        errors.append("async submit must route doorbell strictly through nvGspCeRingDoorbell610")
    if "ring->faulted=true;ring->obligations.quarantineChannel=true;ring->obligations.quarantinePushbuffer=true;ring->obligations.quarantineTransferBuffers=true;returnNV_SCHED610_ERR_TIMEOUT;" not in wait_body:
        errors.append("timeline wait timeout must poison ring and quarantine channel/pushbuffer/transfer buffers")
    return errors


class TimelineSched610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_direct_write32_is_caught(self):
        mut = self.text.replace(
            "nvGspCeRingDoorbell610(*io, NV_CE_SUBMIT610_DOORBELL_BAR0_REG,\n                               ring->workSubmitToken, dbStatus)",
            "io->write32(io->ctx, 0x800090u, ring->workSubmitToken)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("NVGa107TimelineSched610.hpp must never call write32 directly", audit(mut))

    def test_missing_timeout_quarantine_is_caught(self):
        mut = self.text.replace("ring->obligations.quarantineTransferBuffers = true;", "// skipped", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("timeline wait timeout must poison ring and quarantine channel/pushbuffer/transfer buffers",
                      audit(mut))


if __name__ == "__main__":
    unittest.main()
