"""Structural shape gate for NVGa107CapsAndIntr610.hpp: enforces single audited
BAR0 write funnel (aperture + allowWrites), top-before-leaf disable ordering,
leaf-before-top enable ordering, and dead-read refusal before W1C ack."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107CapsAndIntr610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    # Exactly one io->write32 call site in the entire file, inside nvGa107IntrWriteReg610!
    write_sites = re.findall(r"(?:\.|->)\s*write32\s*\(", source)
    if len(write_sites) != 1:
        errors.append(f"expected exactly 1 audited write32 site, found {len(write_sites)}")

    bodies = {}
    for name in ("nvGa107IntrWriteReg610", "nvGa107IntrDisableAll610",
                 "nvGa107IntrEnableMask610", "nvGa107IntrPollAndAck610"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    w = bodies["nvGa107IntrWriteReg610"]
    w_anchors = (
        "if(!nvGa107IntrRegAllowed610(bar0Reg))returnNV_INTR610_ERR_APERTURE;",
        "if(!io->allowWrites)returnNV_INTR610_DISABLED;",
        "io->write32(io->ctx,bar0Reg,value)",
    )
    w_pos = [w.find(a) for a in w_anchors]
    if any(p < 0 for p in w_pos) or w_pos != sorted(w_pos):
        errors.append("nvGa107IntrWriteReg610 must enforce aperture -> allowWrites -> write32")

    dis = bodies["nvGa107IntrDisableAll610"]
    if dis.find("NV_GA107_CPU_INTR_TOP0_EN_CLEAR") > dis.find("nvGa107IntrLeafEnClearReg"):
        errors.append("DisableAll must clear TOP0_EN_CLEAR before LEAF_EN_CLEAR")

    en = bodies["nvGa107IntrEnableMask610"]
    if en.find("nvGa107IntrLeafEnSetReg") > en.find("NV_GA107_CPU_INTR_TOP0_EN_SET"):
        errors.append("EnableMask must set LEAF_EN_SET before TOP0_EN_SET")

    poll = bodies["nvGa107IntrPollAndAck610"]
    if "if(top==0xffffffffu){" not in poll or "if(leaf==0xffffffffu){" not in poll:
        errors.append("PollAndAck must reject 0xFFFFFFFF dead reads on TOP0 and LEAF")
    return errors


class Ga107CapsAndIntr610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_missing_aperture_guard_is_caught(self):
        mut = self.text.replace(
            "if (!nvGa107IntrRegAllowed610(bar0Reg)) return NV_INTR610_ERR_APERTURE;", "", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("nvGa107IntrWriteReg610 must enforce aperture -> allowWrites -> write32", audit(mut))

    def test_missing_dead_read_guard_is_caught(self):
        mut = self.text.replace("if (leaf == 0xffffffffu) {", "if (false) {", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("PollAndAck must reject 0xFFFFFFFF dead reads on TOP0 and LEAF", audit(mut))


if __name__ == "__main__":
    unittest.main()
