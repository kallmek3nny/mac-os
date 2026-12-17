"""Structural shape gate for NVGspCeSubmitRunner610.hpp: single audited BAR0
doorbell write32 boundary (0x00B80090), write-gate dominance, store-fence
ordering across pushbuffer/GPFIFO/GPPut/doorbell, and quarantine on fault."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGspCeSubmitRunner610.hpp"


def audit(text):
    source = stock.strip_code(text)
    bodies, errors = {}, []
    for name in ("nvGspCeRingDoorbell610", "nvGspCeSubmitAndWait610"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    # 1. Single audited BAR0 write32 doorbell boundary checking reg == 0x00B80090 and allowWrites.
    bell = bodies["nvGspCeRingDoorbell610"]
    at_w32 = bell.find("io.write32(io.ctx,bar0Reg,token)")
    at_reg = bell.find("if(bar0Reg!=NV_CE_SUBMIT610_DOORBELL_BAR0_REG){")
    at_gate = bell.find("if(!io.allowWrites){")
    if (len(re.findall(r"(?:\.|->)\s*write32\s*\(", source)) != 1 or
            not (0 <= at_reg < at_gate < at_w32)):
        errors.append("single audited doorbell write32 boundary required")

    # 2. Strict submission ordering inside nvGspCeSubmitAndWait610:
    #    faulted gate -> allowWrites gate -> readUserd(GPGET) -> writePushbuffer ->
    #    FENCE_STORE -> writeGpfifoEntry -> FENCE_STORE -> retainTransferBuffers ->
    #    writeUserd(GPPUT) -> FENCE_STORE -> nvGspCeRingDoorbell610 -> FENCE_FULL -> readSemaphore.
    run = bodies["nvGspCeSubmitAndWait610"]
    anchors = (
        "if(state->faulted||state->obligations.quarantineChannel){",
        "if(!io.allowWrites){",
        "io.readUserd(io.ctx,NV_CE_SUBMIT610_USERD_GPGET_OFFSET,&gpuGet)",
        "io.writePushbuffer(",
        "io.writeGpfifoEntry(",
        "state->obligations.retainTransferBuffers=true;",
        "io.writeUserd(io.ctx,NV_CE_SUBMIT610_USERD_GPPUT_OFFSET,ring.newGpPut)",
        "nvGspCeRingDoorbell610(io,NV_CE_SUBMIT610_DOORBELL_BAR0_REG,",
        "io.fence(io.ctx,NV_GSP_COMPLETION_FENCE_FULL)",
        "io.readSemaphore(io.ctx,&rawSem)",
    )
    pos = [run.find(a) for a in anchors]
    if any(p < 0 for p in pos) or pos != sorted(pos):
        errors.append("strict CE submission and completion order required")
    if run.count("io.fence(io.ctx,NV_GSP_COMPLETION_FENCE_STORE)") != 3:
        errors.append("three FENCE_STORE barriers (pushbuffer, GPFIFO, GPPut) required")

    return errors


class CeSubmitRunner610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_missing_doorbell_allow_writes_guard_is_caught(self):
        mut = self.text.replace(
            "if (!io.allowWrites) {\n        statusOut = NV_CE_SUBMIT610_DISABLED;",
            "if (false) {\n        statusOut = NV_CE_SUBMIT610_DISABLED;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("single audited doorbell write32 boundary required", audit(mut))

    def test_missing_doorbell_register_check_is_caught(self):
        mut = self.text.replace(
            "if (bar0Reg != NV_CE_SUBMIT610_DOORBELL_BAR0_REG) {",
            "if (false) {",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("single audited doorbell write32 boundary required", audit(mut))

    def test_missing_store_fence_is_caught(self):
        mut = self.text.replace(
            "res.nativeStatus = io.fence(io.ctx, NV_GSP_COMPLETION_FENCE_STORE);",
            "res.nativeStatus = 0u;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("three FENCE_STORE barriers (pushbuffer, GPFIFO, GPPut) required", audit(mut))

    def test_missing_faulted_gate_is_caught(self):
        mut = self.text.replace(
            "if (state->faulted || state->obligations.quarantineChannel) {",
            "if (false) {",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("strict CE submission and completion order required", audit(mut))


if __name__ == "__main__":
    unittest.main()
