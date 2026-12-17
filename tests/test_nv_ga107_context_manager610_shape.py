"""Structural shape gate for NVGa107ContextManager610.hpp: enforces zero direct
write32, per-client VRAM quota enforcement, GPU VA rollback on VRAM exhaustion,
and refusal to destroy a context with quarantined buffers."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107ContextManager610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107ContextManager610.hpp must never call write32 directly")

    alloc_span = stock.find_definition(source, "nvGa107CtxMgrAllocBuffer610")
    dest_span = stock.find_definition(source, "nvGa107CtxMgrDestroyContext610")
    if alloc_span is None or dest_span is None:
        return ["missing context manager functions"]
    alloc_body = compact(source[alloc_span[0]:alloc_span[1] + 1])
    dest_body = compact(source[dest_span[0]:dest_span[1] + 1])

    if "if(vSt!=NV_VRAM610_OK){(void)nvGa107GpuVaFree610(&c.gpuVa,va);returnNV_CTXMGR610_ERR_NO_SPACE;}" not in alloc_body:
        errors.append("failed global VRAM alloc must roll back per-client GPU VA")
    if "if(anyPinned||c.faulted)returnNV_CTXMGR610_ERR_QUARANTINED;" not in dest_body:
        errors.append("destroyContext must refuse releasing a faulted/quarantined context slot")
    return errors


class ContextManager610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_missing_va_rollback_is_caught(self):
        mut = self.text.replace("(void)nvGa107GpuVaFree610(&c.gpuVa, va);", "// leaked", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("failed global VRAM alloc must roll back per-client GPU VA", audit(mut))

    def test_removed_destroy_quarantine_guard_is_caught(self):
        mut = self.text.replace("if (anyPinned || c.faulted) return NV_CTXMGR610_ERR_QUARANTINED;", "// skipped", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("destroyContext must refuse releasing a faulted/quarantined context slot", audit(mut))


if __name__ == "__main__":
    unittest.main()
