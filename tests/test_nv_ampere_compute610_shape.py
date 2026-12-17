"""Structural shape gate for NVAmpereCompute610.hpp: routes doorbell strictly
through nvGspCeRingDoorbell610, enforces allowWrites, audited 6-step compute
channel bring-up order, and strict reverse-order teardown."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereCompute610.hpp"


def audit(text):
    source = stock.strip_code(text)
    bodies, errors = {}, []
    for name in ("nvGspBringupGa107ComputeChannel610",
                 "nvGspTeardownGa107ComputeChannel610",
                 "nvAmpereComputeValidateSubmitPreflight610",
                 "nvAmpereComputeExecuteFencedPush610",
                 "nvAmpereComputeSubmitInitAndWait610",
                 "nvAmpereComputeSubmitAndWait610"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    # 1. Zero direct write32 calls; doorbell must go through nvGspCeRingDoorbell610.
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("compute layer must route doorbell writes through nvGspCeRingDoorbell610")

    # 2. Bring-up executes GR0 TSG -> C56F -> C7C0 -> BIND -> SCHEDULE -> TOKEN -> evaluate.
    bringup = bodies["nvGspBringupGa107ComputeChannel610"]
    anchors = (
        "if(!io->allowWrites){",
        "NV_GSP_RM_CLASS_KEPLER_CHANNEL_GROUP_A",
        "NV_GSP_RM_CLASS_AMPERE_CHANNEL_GPFIFO_A",
        "NV_GSP_RM_CLASS_AMPERE_COMPUTE_B",
        "NV_GSP_RM_CTRL_CMD_GPFIFO_BIND",
        "NV_GSP_RM_CTRL_CMD_GPFIFO_SCHEDULE",
        "NV_GSP_RM_CTRL_CMD_GET_WORK_SUBMIT_TOKEN",
        "nvAmpereEvaluateChannel(",
    )
    pos = [bringup.find(a) for a in anchors]
    if any(p < 0 for p in pos) or pos != sorted(pos):
        errors.append("compute bring-up must execute in strict audited order")

    # 3. Reverse teardown frees 0xC7C0 -> 0xC56F -> TSG and stops on faulted session.
    td = bodies["nvGspTeardownGa107ComputeChannel610"]
    td_anchors = (
        "{channel->hComputeObj,&channel->computeObjAllocated}",
        "{channel->hChannel,&channel->channelAllocated}",
        "{channel->hComputeTsg,&channel->tsgAllocated}",
    )
    td_pos = [td.find(a) for a in td_anchors]
    if any(p < 0 for p in td_pos) or td_pos != sorted(td_pos) or "if(session->faulted)break;" not in td:
        errors.append("compute teardown must free C7C0 -> C56F -> TSG and halt on faulted session")

    # 4. Shared compute executor enforces allowWrites, 3 store fences, and audited doorbell;
    #    preflight enforces faulted/quarantine gate; both entry points call both.
    pre = bodies["nvAmpereComputeValidateSubmitPreflight610"]
    exe = bodies["nvAmpereComputeExecuteFencedPush610"]
    sub_init = bodies["nvAmpereComputeSubmitInitAndWait610"]
    sub_qmd = bodies["nvAmpereComputeSubmitAndWait610"]
    if (exe.count("io.fence(io.ctx,NV_GSP_COMPLETION_FENCE_STORE)") != 3 or
            "nvGspCeRingDoorbell610(io,NV_CE_SUBMIT610_DOORBELL_BAR0_REG," not in exe or
            "if(!io.allowWrites){" not in exe or
            "if(state->faulted||state->obligations.quarantineChannel)" not in pre or
            "nvAmpereComputeValidateSubmitPreflight610(" not in sub_init or
            "nvAmpereComputeExecuteFencedPush610(" not in sub_init or
            "nvAmpereComputeValidateSubmitPreflight610(" not in sub_qmd or
            "nvAmpereComputeExecuteFencedPush610(" not in sub_qmd):
        errors.append("compute submit runner must enforce faulted/dry gates, 3 store fences, and audited doorbell")

    return errors


class AmpereCompute610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_direct_write32_is_caught(self):
        mut = self.text.replace(
            "nvGspCeRingDoorbell610(io, NV_CE_SUBMIT610_DOORBELL_BAR0_REG,\n                                                   channel->workSubmitToken, bellSt)",
            "io.write32(io.ctx, NV_CE_SUBMIT610_DOORBELL_BAR0_REG, channel->workSubmitToken)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("compute layer must route doorbell writes through nvGspCeRingDoorbell610", audit(mut))

    def test_reordered_teardown_is_caught(self):
        mut = self.text.replace(
            "{channel->hComputeObj, &channel->computeObjAllocated},\n        {channel->hChannel, &channel->channelAllocated},",
            "{channel->hChannel, &channel->channelAllocated},\n        {channel->hComputeObj, &channel->computeObjAllocated},",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("compute teardown must free C7C0 -> C56F -> TSG and halt on faulted session", audit(mut))

    def test_missing_store_fence_is_caught(self):
        mut = self.text.replace(
            "io.fence(io.ctx, NV_GSP_COMPLETION_FENCE_STORE)",
            "0u",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("compute submit runner must enforce faulted/dry gates, 3 store fences, and audited doorbell",
                      audit(mut))


if __name__ == "__main__":
    unittest.main()
