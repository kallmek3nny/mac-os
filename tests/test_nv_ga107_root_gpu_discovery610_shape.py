"""Structural shape gate for NVGa107RootGpuDiscovery610.hpp: enforces zero direct
write32, off-stack workspace usage for 1032B BUILD_VERSION_V2, and UUID length bounds."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107RootGpuDiscovery610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107RootGpuDiscovery610.hpp must never call write32 directly")

    uu_span = stock.find_definition(source, "nvGa107RootQueryGpuUuid610")
    sb_span = stock.find_definition(source, "nvGa107RootQuerySystemBuild610")
    if uu_span is None or sb_span is None:
        return ["missing root UUID / system build functions"]
    uu_body = compact(source[uu_span[0]:uu_span[1] + 1])
    sb_body = compact(source[sb_span[0]:sb_span[1] + 1])

    if "!len||len>NV_GA107_ROOT_UUID_MAX_BYTES" not in uu_body:
        errors.append("UUID query must validate non-zero length <= NV_GA107_ROOT_UUID_MAX_BYTES")
    if "discWs->outBuf" not in sb_body:
        errors.append("BUILD_VERSION_V2 must use off-stack discWs->outBuf")
    return errors


class RootGpuDiscovery610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_uuid_len_guard_is_caught(self):
        mut = self.text.replace("!len || len > NV_GA107_ROOT_UUID_MAX_BYTES", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("UUID query must validate non-zero length <= NV_GA107_ROOT_UUID_MAX_BYTES", audit(mut))

    def test_removed_offstack_workspace_is_caught(self):
        mut = self.text.replace("discWs->outBuf", "stackOutBuf")
        self.assertNotEqual(mut, self.text)
        self.assertIn("BUILD_VERSION_V2 must use off-stack discWs->outBuf", audit(mut))


if __name__ == "__main__":
    unittest.main()
