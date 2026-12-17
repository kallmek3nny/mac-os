"""Structural shape gate for NVGa107IntrVectors610.hpp: enforces zero direct
write32, dead-read refusal in IRQ demuxer, and strict <256 vector bounds."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107IntrVectors610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107IntrVectors610.hpp must never call write32 directly")

    demux_span = stock.find_definition(source, "nvGa107DemuxIntrSnapshot610")
    add_span = stock.find_definition(source, "nvGa107PlanAddVector")
    if demux_span is None or add_span is None:
        return ["missing interrupt vector functions"]
    demux_body = compact(source[demux_span[0]:demux_span[1] + 1])
    add_body = compact(source[add_span[0]:add_span[1] + 1])

    if "if(snap->deadReadDetected)returnfalse;" not in demux_body:
        errors.append("IRQ demultiplexer must refuse dead-read snapshots")
    if "if(!nvGa107VectorInLeafRange(vec))return;" not in add_body:
        errors.append("enable plan builder must bounds-check vector < 256 before indexing leafMasks")
    return errors


class IntrVectors610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_dead_read_demux_guard_is_caught(self):
        mut = self.text.replace("if (snap->deadReadDetected) return false;", "// skipped", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("IRQ demultiplexer must refuse dead-read snapshots", audit(mut))

    def test_removed_vector_bounds_guard_is_caught(self):
        mut = self.text.replace("if (!nvGa107VectorInLeafRange(vec)) return;", "// unchecked", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("enable plan builder must bounds-check vector < 256 before indexing leafMasks", audit(mut))


if __name__ == "__main__":
    unittest.main()
