"""Structural shape gate for NVGa107DeviceCapsBif610.hpp: enforces zero direct
write32, explicit confirmReset guard on BIF_RESET, and 2KiB CBC base alignment."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107DeviceCapsBif610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107DeviceCapsBif610.hpp must never call write32 directly")

    rs_span = stock.find_definition(source, "nvGa107DevBifReset610")
    cb_span = stock.find_definition(source, "nvGa107DevQueryCompbitStoreInfo610")
    if rs_span is None or cb_span is None:
        return ["missing BIF reset / CBC store functions"]
    rs_body = compact(source[rs_span[0]:rs_span[1] + 1])
    cb_body = compact(source[cb_span[0]:cb_span[1] + 1])

    if "!confirmReset||!nvGa107BifResetTypeSupportedOnGa107(resetType)" not in rs_body:
        errors.append("BIF_RESET must require confirmReset and GA107 reset-type whitelist")
    if "(out->backingStoreBase&0x7ffu)!=0ull" not in cb_body:
        errors.append("compbit store query must verify 2KiB backingStoreBase alignment")
    return errors


class DeviceCapsBif610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_confirm_reset_guard_is_caught(self):
        mut = self.text.replace("!confirmReset || !nvGa107BifResetTypeSupportedOnGa107(resetType)", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("BIF_RESET must require confirmReset and GA107 reset-type whitelist", audit(mut))

    def test_removed_cbc_2k_align_guard_is_caught(self):
        mut = self.text.replace("(out->backingStoreBase & 0x7ffu) != 0ull", "false", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("compbit store query must verify 2KiB backingStoreBase alignment", audit(mut))


if __name__ == "__main__":
    unittest.main()
