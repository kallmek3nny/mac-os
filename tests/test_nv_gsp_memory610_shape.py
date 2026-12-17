"""Structural shape gate for NVGspMemory610.hpp: enforces zero direct write32,
atomic rollback FREE on MAP_MEMORY_DMA failure, and strict UNMAP -> FREE order."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGspMemory610.hpp"


def audit(text):
    source = stock.strip_code(text)
    bodies, errors = {}, []
    for name in ("nvGspMapMemoryToGpuVa610", "nvGspUnmapAndFreeMemory610"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    # 1. Zero direct write32 calls (all transport goes through NVGspRpc610Session).
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGspMemory610.hpp must never call write32 directly")

    # 2. Map helper allocates -> maps -> rolls back via nvGspRmFree610 when map fails.
    m = bodies["nvGspMapMemoryToGpuVa610"]
    anchors = (
        "nvGspRmAllocMemoryList610(",
        "nvGspRmMapMemoryDma610(",
        "if(!session->faulted){",
        "nvGspRmFree610(",
    )
    pos = [m.find(a) for a in anchors]
    if any(p < 0 for p in pos) or pos != sorted(pos):
        errors.append("nvGspMapMemoryToGpuVa610 must alloc -> map -> rollback-free on map failure")

    # 3. Teardown unmaps DMA before freeing hMemory and checks !session->faulted.
    u = bodies["nvGspUnmapAndFreeMemory610"]
    u_anchors = (
        "if(!io->allowWrites){",
        "nvGspRmUnmapMemoryDma610(",
        "if(mapping->memoryAllocated&&!session->faulted){",
        "nvGspRmFree610(",
    )
    u_pos = [u.find(a) for a in u_anchors]
    if any(p < 0 for p in u_pos) or u_pos != sorted(u_pos):
        errors.append("nvGspUnmapAndFreeMemory610 must unmap DMA before freeing hMemory")

    return errors


class GspMemory610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_missing_rollback_free_is_caught(self):
        mut = self.text.replace("nvGspRmFree610(", "nvGspRmNoop(", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("nvGspMapMemoryToGpuVa610 must alloc -> map -> rollback-free on map failure", audit(mut))

    def test_reordered_teardown_is_caught(self):
        mut = self.text.replace(
            "if (mapping->memoryAllocated && !session->faulted) {",
            "if (mapping->memoryAllocated) {",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("nvGspUnmapAndFreeMemory610 must unmap DMA before freeing hMemory", audit(mut))


if __name__ == "__main__":
    unittest.main()
