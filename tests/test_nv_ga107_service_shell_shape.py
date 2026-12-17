"""Structural shape gate for NVGa107ServiceShell.hpp: enforces zero raw MMIO
writes, zero C++ heap new/delete, NVIDIA vendor & 16 MiB BAR0 checks, and
balanced BAR0 map / IOLock / PCI retain release."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107ServiceShell.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"\b(?:OSWriteLittleInt|ioWrite|memoryWrite)\w*\s*\(", source):
        errors.append("IOService shell header must never issue raw MMIO writes")
    non_deleted = re.sub(r"=\s*delete\s*;", "", source)
    if re.search(r"\b(?:new|delete)\b", non_deleted):
        errors.append("IOService shell must not use C++ heap new/delete")

    comp = compact(source)
    for token in (
        "if(vendor!=0x10deu||!devId||devId==0xffffu)returnfalse;",
        "if(bar0Len<NV_GA107_MIN_BAR0_BYTES)returnfalse;",
        "IOLockFree(lock);",
        "if(bar0Map)bar0Map->release();",
        "if(pci)pci->release();",
    ):
        if token not in comp:
            errors.append("missing IOService shell invariant: " + token)
    return errors


class ServiceShellShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_removed_vendor_check_is_caught(self):
        mut = self.text.replace("if (vendor != 0x10deu || !devId || devId == 0xffffu) return false;", "// skipped", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("missing IOService shell invariant: if(vendor!=0x10deu||!devId||devId==0xffffu)returnfalse;",
                      audit(mut))

    def test_removed_bar0_release_is_caught(self):
        mut = self.text.replace("if (bar0Map) bar0Map->release();", "// leaked", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("missing IOService shell invariant: if(bar0Map)bar0Map->release();", audit(mut))


if __name__ == "__main__":
    unittest.main()
