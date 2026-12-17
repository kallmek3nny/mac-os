"""Structural shape gate for NVAmpereTexSampler610.hpp: enforces zero direct
write32, exact 32-byte TIC/TSC static_assert pins, and 32B pitch / 512B GOB
alignment enforcement."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereTexSampler610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereTexSampler610.hpp must never call write32")
    if source.count("static_assert(sizeof(") != 2:
        errors.append("TIC and TSC structs must both carry static_assert size pins")

    bodies = {}
    for name in ("nvAmpereBuildPitchTexHeader", "nvAmpereBuildBlocklinearTexHeader"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    if "nvAmpereComputeVa49Valid(cfg->gpuVa,bytes,32u)" not in bodies["nvAmpereBuildPitchTexHeader"]:
        errors.append("pitch TIC builder must enforce 32-byte VA alignment")
    if "nvAmpereComputeVa49Valid(cfg->gpuVa,512ull,512u)" not in bodies["nvAmpereBuildBlocklinearTexHeader"]:
        errors.append("blocklinear TIC builder must enforce 512-byte GOB VA alignment")
    return errors


class AmpereTexSampler610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_weakened_blocklinear_align_is_caught(self):
        mut = self.text.replace(
            "nvAmpereComputeVa49Valid(cfg->gpuVa, 512ull, 512u)",
            "nvAmpereComputeVa49Valid(cfg->gpuVa, 32ull, 32u)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("blocklinear TIC builder must enforce 512-byte GOB VA alignment", audit(mut))

    def test_removed_static_assert_is_caught(self):
        mut = self.text.replace("static_assert(sizeof(", "// removed(", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("TIC and TSC structs must both carry static_assert size pins", audit(mut))


if __name__ == "__main__":
    unittest.main()
