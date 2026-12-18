"""Structural shape gate for NVAmpereConstBufWindow610.hpp: enforces zero direct
write32, 256B/64KiB CB validation, and inline CB offset+size overflow guard."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpereConstBufWindow610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpereConstBufWindow610.hpp must never call write32 directly")

    dv_span = stock.find_definition(source, "nvC797ConstBufDescValid")
    up_span = stock.find_definition(source, "nvC797EmitConstBufInlineUpload")
    if dv_span is None or up_span is None:
        return ["missing CB functions"]
    dv_body = compact(source[dv_span[0]:dv_span[1] + 1])
    up_body = compact(source[up_span[0]:up_span[1] + 1])

    if "sizeBytes>NV_C797_CB_MAX_SIZE_BYTES" not in dv_body:
        errors.append("CB descriptor validator must cap sizeBytes <= 65536")
    if "static_cast<NVGspWprU64>(byteOffset)+static_cast<NVGspWprU64>(dwordCount)*4ull>cbSizeBytes" not in up_body:
        errors.append("inline CB uploader must prevent byteOffset + dwordCount*4 > cbSizeBytes")
    return errors


class AmpereConstBufWindow610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_cb_max_size_cap_is_caught(self):
        mut = self.text.replace("sizeBytes > NV_C797_CB_MAX_SIZE_BYTES", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("CB descriptor validator must cap sizeBytes <= 65536", audit(mut))

    def test_removed_inline_cb_overflow_guard_is_caught(self):
        mut = self.text.replace(
            "static_cast<NVGspWprU64>(byteOffset) + static_cast<NVGspWprU64>(dwordCount) * 4ull > cbSizeBytes",
            "false",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("inline CB uploader must prevent byteOffset + dwordCount*4 > cbSizeBytes", audit(mut))


if __name__ == "__main__":
    unittest.main()
