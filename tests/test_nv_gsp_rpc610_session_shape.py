"""Structural shape gate for NVGspRpc610Session.hpp: single audited write/doorbell
boundaries, write-gate dominance, session poisoning, and store-fence ordering."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGspRpc610Session.hpp"


def audit(text):
    source = stock.strip_code(text)
    bodies, errors = {}, []
    for name in ("nvGspRpc610QueueIo", "nvGspRpc610Doorbell",
                 "nvGspRpc610SendRecord", "nvGspRpc610ReceiveExpected",
                 "nvGspRpc610Call"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    # 1. Single audited write32 doorbell boundary targeting NV_GSP_QUEUE_HEAD_BASE=0.
    doorbell = bodies["nvGspRpc610Doorbell"]
    call_w32 = "c.io.write32(c.io.ctx,reg,value)"
    at_w32 = doorbell.find(call_w32)
    guard_w32 = compact("if (!c.io.allowWrites) return nvGspRpc610Fail(c, NV_GSP_RPC610_DISABLED, false);")
    at_guard_w32 = doorbell.find(guard_w32)
    if (len(re.findall(r"(?:\.|->)\s*write32\s*\(", source)) != 1 or
            at_w32 < 0 or at_guard_w32 < 0 or at_guard_w32 >= at_w32 or
            "constNVU32reg=NV_GSP_QUEUE_HEAD_BASE;" not in doorbell or
            "constNVU32value=0u;" not in doorbell):
        errors.append("single audited doorbell write32 boundary required")

    # 2. Single audited writeQueue boundary guarded by bounds check + !c.io.allowWrites.
    qio = bodies["nvGspRpc610QueueIo"]
    call_wq = "c.io.writeQueue("
    at_wq = qio.find(call_wq)
    guard_wq = compact("if (write && !c.io.allowWrites) return nvGspRpc610Fail(c, NV_GSP_RPC610_DISABLED, false);")
    at_guard_wq = qio.find(guard_wq)
    if (len(re.findall(r"(?:\.|->)\s*writeQueue\s*\(", source)) != 1 or
            at_wq < 0 or at_guard_wq < 0 or at_guard_wq >= at_wq):
        errors.append("single audited writeQueue boundary required")

    # 3. Store fence precedes shared writePtr publish in SendRecord and readPtr consume in ReceiveExpected.
    send = bodies["nvGspRpc610SendRecord"]
    at_send_fence = send.find("nvGspRpc610FenceIo(c,NV_GSP_COMPLETION_FENCE_STORE)")
    at_send_pub = send.find("s.layout.commandQueueOffset+16u,nextWritePtr")
    at_send_bell = send.find("nvGspRpc610Doorbell(c)")
    if not (0 <= at_send_fence < at_send_pub < at_send_bell):
        errors.append("TX store fence -> writePtr publish -> doorbell order required")

    recv = bodies["nvGspRpc610ReceiveExpected"]
    at_recv_fence = recv.find("nvGspRpc610FenceIo(c,NV_GSP_COMPLETION_FENCE_STORE)")
    at_recv_cons = recv.find("s.layout.commandQueueOffset+NV_GSP_MSGQ_RX_HEADER_OFFSET,nextReadPtr")
    if not (0 <= at_recv_fence < at_recv_cons):
        errors.append("RX store fence -> readPtr consume order required")

    # 4. Faulted/inactive checks and dry-mode gate dominate all IO in nvGspRpc610Call.
    call = bodies["nvGspRpc610Call"]
    at_inactive = call.find("if(!session->active)returnNV_GSP_RPC610_ERR_SESSION_INACTIVE;")
    at_faulted = call.find("if(session->faulted)returnNV_GSP_RPC610_ERR_FAULTED;")
    at_dry = call.find("if(!io.allowWrites){")
    at_first_send = call.find("nvGspRpc610SendRecord(")
    if not (0 <= at_inactive < at_faulted < at_dry < at_first_send):
        errors.append("session active/faulted/dry gates must dominate TX send")

    return errors


class Rpc610SessionShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_missing_doorbell_allow_writes_guard_is_caught(self):
        mut = self.text.replace(
            "if (!c.io.allowWrites)\n        return nvGspRpc610Fail(c, NV_GSP_RPC610_DISABLED, false);",
            "if (false)\n        return nvGspRpc610Fail(c, NV_GSP_RPC610_DISABLED, false);",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("single audited doorbell write32 boundary required", audit(mut))

    def test_missing_write_queue_guard_is_caught(self):
        mut = self.text.replace(
            "if (write && !c.io.allowWrites)\n        return nvGspRpc610Fail(c, NV_GSP_RPC610_DISABLED, false);",
            "if (false)\n        return nvGspRpc610Fail(c, NV_GSP_RPC610_DISABLED, false);",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("single audited writeQueue boundary required", audit(mut))

    def test_missing_tx_store_fence_is_caught(self):
        mut = self.text.replace(
            "if (!nvGspRpc610FenceIo(c, NV_GSP_COMPLETION_FENCE_STORE)) return false;",
            "if (false) return false;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("TX store fence -> writePtr publish -> doorbell order required", audit(mut))

    def test_missing_faulted_gate_is_caught(self):
        mut = self.text.replace(
            "if (session->faulted) return NV_GSP_RPC610_ERR_FAULTED;",
            "if (false) return NV_GSP_RPC610_ERR_FAULTED;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("session active/faulted/dry gates must dominate TX send", audit(mut))

    def test_stock_write_ban_passes_header(self):
        # Confirm comment stripping does not hide unexpected raw MMIO writes.
        source = stock.strip_code(self.text)
        self.assertNotIn("OSWriteLittleInt", source)


if __name__ == "__main__":
    unittest.main()
