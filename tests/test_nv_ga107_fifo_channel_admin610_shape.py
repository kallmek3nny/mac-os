"""Structural shape gate for NVGa107FifoChannelAdmin610.hpp: enforces zero direct
write32, methodBufCount <= 2 cap, and non-zero timeoutUs when CTXSW timeout enabled."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107FifoChannelAdmin610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107FifoChannelAdmin610.hpp must never call write32 directly")

    mi_span = stock.find_definition(source, "nvGa107FifoQueryChannelMemInfo610")
    to_span = stock.find_definition(source, "nvGa107FifoConfigCtxswTimeout610")
    if mi_span is None or to_span is None:
        return ["missing FIFO admin functions"]
    mi_body = compact(source[mi_span[0]:mi_span[1] + 1])
    to_body = compact(source[to_span[0]:to_span[1] + 1])

    if "if(mbCnt>NV_GA107_FIFO_MAX_METHOD_BUFS)returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in mi_body:
        errors.append("channel mem info query must cap methodBufCount <= 2")
    if "(enableTimeout&&timeoutUs==0u)" not in to_body:
        errors.append("CTXSW timeout config must reject enableTimeout=true with timeoutUs == 0")
    return errors


class FifoChannelAdmin610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_method_buf_cap_is_caught(self):
        mut = self.text.replace(
            "if (mbCnt > NV_GA107_FIFO_MAX_METHOD_BUFS) return NV_GSP_RM610_ERR_WIRE_FORMAT;",
            "// skipped",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("channel mem info query must cap methodBufCount <= 2", audit(mut))

    def test_removed_zero_timeout_guard_is_caught(self):
        mut = self.text.replace("(enableTimeout && timeoutUs == 0u)", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("CTXSW timeout config must reject enableTimeout=true with timeoutUs == 0", audit(mut))


if __name__ == "__main__":
    unittest.main()
