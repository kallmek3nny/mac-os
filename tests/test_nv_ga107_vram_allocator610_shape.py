"""Structural shape gate for NVGa107VramAllocator610.hpp: enforces zero direct
write32, protected-region overlap rejection, quarantine refusal on free, and
automatic GDDR6 physical block rollback on GSP registration failure."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107VramAllocator610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107VramAllocator610.hpp must never call write32")

    bodies = {}
    for name in ("nvGa107VramAllocBlock610", "nvGa107VramFreeBlock610",
                 "nvGa107RuntimeAllocVidmem610", "nvGa107RuntimeFreeVidmem610"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    if "nvGa107VramOverlapsProtected610(" not in bodies["nvGa107VramAllocBlock610"]:
        errors.append("VRAM allocator must verify zero overlap with protected WPR/FRTS spans")
    if "NV_VRAM_BLK_QUARANTINED)returnNV_VRAM610_ERR_QUARANTINED;" not in bodies["nvGa107VramFreeBlock610"]:
        errors.append("VRAM free must refuse quarantined blocks")
    if "if(st!=NV_RT610_OK){nvGa107VramFreeBlock610(vram,fbBase);returnst;}" not in bodies["nvGa107RuntimeAllocVidmem610"]:
        errors.append("runtime vidmem alloc must roll back GDDR6 block on GSP registration failure")
    if "nvGa107VramQuarantineBlock610(vram,fbBase);returnNV_RT610_ERR_QUARANTINED;" not in bodies["nvGa107RuntimeFreeVidmem610"]:
        errors.append("runtime vidmem free must propagate slot quarantine to physical GDDR6 block")
    return errors


class Ga107VramAllocator610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_missing_quarantine_guard_is_caught(self):
        mut = self.text.replace(
            "if (vram->blocks[i].state == NV_VRAM_BLK_QUARANTINED)\n                return NV_VRAM610_ERR_QUARANTINED;",
            "",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("VRAM free must refuse quarantined blocks", audit(mut))

    def test_missing_rollback_is_caught(self):
        mut = self.text.replace("nvGa107VramFreeBlock610(vram, fbBase);", "", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("runtime vidmem alloc must roll back GDDR6 block on GSP registration failure", audit(mut))


if __name__ == "__main__":
    unittest.main()
