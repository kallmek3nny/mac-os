"""Structural shape gate for NVGspCeChannel610.hpp: no direct MMIO/queue
writes, write-gate dominance, audited 5-step CE channel bring-up order, and
strict reverse-order CE teardown."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGspCeChannel610.hpp"


def audit(text):
    source = stock.strip_code(text)
    bodies, errors = {}, []
    for name in ("nvGspRmMapMemoryDma610", "nvGspRmUnmapMemoryDma610",
                 "nvGspBringupGa107CeChannel610", "nvGspTeardownGa107CeChannel610"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    # 1. Zero direct write32 or writeQueue calls.
    if re.search(r"(?:\.|->)\s*(?:write32|writeQueue)\s*\(", source):
        errors.append("CE channel layer must route all IO through NVGspRpc610Session")

    # 2. allowWrites gate dominates RPC execution in every live entry point.
    for fn in ("nvGspRmMapMemoryDma610", "nvGspRmUnmapMemoryDma610",
               "nvGspBringupGa107CeChannel610", "nvGspTeardownGa107CeChannel610"):
        body = bodies[fn]
        at_gate = body.find("if(!io->allowWrites)")
        at_call = body.find("nvGspRpc610Call(")
        if at_call < 0:
            at_call = body.find("nvGspRmAlloc610(")
        if at_call < 0:
            at_call = body.find("nvGspRmFree610(")
        if at_gate < 0 or at_call < 0 or at_gate >= at_call:
            errors.append("allowWrites gate must dominate RPC call in " + fn)

    # 3. Audited CE channel bring-up sequence: 0xc56f -> 0xc7b5 -> BIND -> SCHEDULE -> TOKEN -> evaluate.
    bringup = bodies["nvGspBringupGa107CeChannel610"]
    anchors = (
        "NV_GSP_RM_CLASS_AMPERE_CHANNEL_GPFIFO_A",
        "NV_GSP_RM_CLASS_AMPERE_DMA_COPY_B",
        "NV_GSP_RM_CTRL_CMD_GPFIFO_BIND",
        "NV_GSP_RM_CTRL_CMD_GPFIFO_SCHEDULE",
        "NV_GSP_RM_CTRL_CMD_GET_WORK_SUBMIT_TOKEN",
        "nvAmpereEvaluateChannel(",
    )
    pos = [bringup.find(a) for a in anchors]
    if any(p < 0 for p in pos) or pos != sorted(pos):
        errors.append("CE channel bring-up stages must execute in strict audited order")

    # 4. Teardown frees hCopyEngine BEFORE hChannel and stops on faulted session.
    td = bodies["nvGspTeardownGa107CeChannel610"]
    at_ce = td.find("{channel->hCopyEngine,&channel->copyEngineAllocated}")
    at_ch = td.find("{channel->hChannel,&channel->channelAllocated}")
    if not (0 <= at_ce < at_ch) or "if(session->faulted)break;" not in td:
        errors.append("CE channel teardown must free copy engine before channel and halt on faulted session")

    return errors


class CeChannel610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_direct_write32_is_caught(self):
        mut = self.text.replace(
            "if (!io->allowWrites) return NV_GSP_RM610_DISABLED;",
            "io->write32(io->ctx, 0, 0); if (!io->allowWrites) return NV_GSP_RM610_DISABLED;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("CE channel layer must route all IO through NVGspRpc610Session", audit(mut))

    def test_missing_allow_writes_gate_is_caught(self):
        mut = self.text.replace(
            "if (!io->allowWrites) return NV_GSP_RM610_DISABLED;",
            "if (false) return NV_GSP_RM610_DISABLED;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("allowWrites gate must dominate RPC call in nvGspRmMapMemoryDma610", audit(mut))

    def test_reordered_teardown_is_caught(self):
        mut = self.text.replace(
            "{channel->hCopyEngine, &channel->copyEngineAllocated},\n        {channel->hChannel, &channel->channelAllocated}",
            "{channel->hChannel, &channel->channelAllocated},\n        {channel->hCopyEngine, &channel->copyEngineAllocated}",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("CE channel teardown must free copy engine before channel and halt on faulted session",
                      audit(mut))

    def test_skipping_channel_readiness_evaluation_is_caught(self):
        mut = self.text.replace(
            "res.readinessVerdict = nvAmpereEvaluateChannel(ev, &res.channel.readiness);",
            "res.readinessVerdict = NV_CHANNEL_READY_OK;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("CE channel bring-up stages must execute in strict audited order", audit(mut))


if __name__ == "__main__":
    unittest.main()
