"""Structural shape gate for NVAmpereHostSyncMemOp610.hpp: enforces zero direct
write32, PDB aperture hole 1 rejection, and 16B alignment on timestamped host release."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereHostSyncMemOp610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereHostSyncMemOp610.hpp must never call write32 directly")

    ap_span = stock.find_definition(source, "nvC56fPdbApertureValid")
    sm_span = stock.find_definition(source, "nvC56fBuildHostSemaphorePush610")
    if ap_span is None or sm_span is None:
        return ["missing C56F helpers"]
    ap_body = compact(source[ap_span[0]:ap_span[1] + 1])
    sm_body = compact(source[sm_span[0]:sm_span[1] + 1])

    if "ap==NV_C56F_PDB_APERTURE_VIDMEM||ap==NV_C56F_PDB_APERTURE_SYSMEM_COH||ap==NV_C56F_PDB_APERTURE_SYSMEM_NCOH" not in ap_body:
        errors.append("PDB aperture validator must explicitly exclude reserved aperture 1")
    if "constNVU32align=(semOp==NV_C56F_SEM_OP_RELEASE&&releaseTimestamp16B)?16u:(payload64Bit?8u:4u);" not in sm_body:
        errors.append("host semaphore release must require 16B alignment when timestamp enabled")
    return errors


class AmpereHostSyncMemOp610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_weakened_pdb_aperture_check_is_caught(self):
        mut = self.text.replace(
            "ap == NV_C56F_PDB_APERTURE_VIDMEM ||\n           ap == NV_C56F_PDB_APERTURE_SYSMEM_COH ||\n           ap == NV_C56F_PDB_APERTURE_SYSMEM_NCOH",
            "ap <= 3u",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("PDB aperture validator must explicitly exclude reserved aperture 1", audit(mut))

    def test_weakened_timestamp_alignment_is_caught(self):
        mut = self.text.replace(
            "const NVU32 align = (semOp == NV_C56F_SEM_OP_RELEASE && releaseTimestamp16B) ? 16u\n                      : (payload64Bit ? 8u : 4u);",
            "const NVU32 align = 4u;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("host semaphore release must require 16B alignment when timestamp enabled", audit(mut))


if __name__ == "__main__":
    unittest.main()
