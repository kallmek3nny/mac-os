"""Structural shape gate for NVGa107PrimeSwapchain610.hpp: enforces zero direct
write32, GPU-to-GPU TIMELINE_WAIT before CE DMA, and conservative quarantine if
CE submit fails after 3D doorbell ring."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107PrimeSwapchain610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107PrimeSwapchain610.hpp must never call write32 directly")

    build_span = stock.find_definition(source, "nvGa107BuildChainedPrimeCopyPush610")
    sub_span = stock.find_definition(source, "nvGa107PrimeSwapchainSubmitFrame610")
    if build_span is None or sub_span is None:
        return ["missing swapchain functions"]
    build_body = compact(source[build_span[0]:build_span[1] + 1])
    sub_body = compact(source[sub_span[0]:sub_span[1] + 1])

    idx_wait = build_body.find("nvC56fEmitTimelineWait64(")
    idx_dma = build_body.find("NV_GA107_SWAPCHAIN_CE_LAUNCH_FLAGS")
    idx_sig = build_body.find("nvC56fEmitTimelineSignal64(")
    if idx_wait < 0 or idx_dma < 0 or idx_sig < 0 or not (idx_wait < idx_dma < idx_sig):
        errors.append("CE PRIME pushbuffer must order WAIT -> 0xC7B5 DMA -> SIGNAL")
    if "if(stCe!=NV_SCHED610_OK){sc->quarantined=true;returnNV_SWAP610_ERR_SUBMIT;}" not in sub_body:
        errors.append("failed CE submit after 3D doorbell ring must quarantine swapchain")
    return errors


class PrimeSwapchain610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_missing_wait_before_dma_is_caught(self):
        mut = self.text.replace(
            "if (!nvC56fEmitTimelineWait64(renderSemGpuVa, frameId, true, outDwords + 0u)) return false;",
            "// skipped wait",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("CE PRIME pushbuffer must order WAIT -> 0xC7B5 DMA -> SIGNAL", audit(mut))

    def test_missing_ce_failure_quarantine_is_caught(self):
        mut = self.text.replace(
            "if (stCe != NV_SCHED610_OK) {\n        // 3D frame already rang doorbell -> quarantine swapchain conservatively!\n        sc->quarantined = true;\n        return NV_SWAP610_ERR_SUBMIT;\n    }",
            "if (stCe != NV_SCHED610_OK) return NV_SWAP610_ERR_SUBMIT;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("failed CE submit after 3D doorbell ring must quarantine swapchain", audit(mut))


if __name__ == "__main__":
    unittest.main()
