"""Structural shape gate for NVGa107ClassListFifo610.hpp: enforces zero direct
write32, <=200 classlist bounds check, and non-zero GR ctx save props validation."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107ClassListFifo610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107ClassListFifo610.hpp must never call write32 directly")

    cl_span = stock.find_definition(source, "nvGa107QuerySupportedClassList610")
    fp_span = stock.find_definition(source, "nvGa107FifoQueryCapsAndCtxProps610")
    if cl_span is None or fp_span is None:
        return ["missing classlist/fifo functions"]
    cl_body = compact(source[cl_span[0]:cl_span[1] + 1])
    fp_body = compact(source[fp_span[0]:fp_span[1] + 1])

    if "if(!n||n>NV_GA107_CLASSLIST_MAX_CLASSES)returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in cl_body:
        errors.append("classlist query must bounds-check numClasses against MAX_CLASSES (200)")
    if "if(!out->grCtxAlignment||!out->grCtxSizeBytes)returnNV_GSP_RM610_ERR_WIRE_FORMAT;" not in fp_body:
        errors.append("FIFO ctx props query must fail closed on zero alignment or size")
    return errors


class ClassListFifo610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_classlist_bound_is_caught(self):
        mut = self.text.replace("if (!n || n > NV_GA107_CLASSLIST_MAX_CLASSES) return NV_GSP_RM610_ERR_WIRE_FORMAT;", "// unchecked", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("classlist query must bounds-check numClasses against MAX_CLASSES (200)", audit(mut))

    def test_removed_ctx_props_guard_is_caught(self):
        mut = self.text.replace("if (!out->grCtxAlignment || !out->grCtxSizeBytes) return NV_GSP_RM610_ERR_WIRE_FORMAT;", "// unchecked", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("FIFO ctx props query must fail closed on zero alignment or size", audit(mut))


if __name__ == "__main__":
    unittest.main()
