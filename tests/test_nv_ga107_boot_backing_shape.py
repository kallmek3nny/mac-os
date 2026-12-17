"""Structural shape gate for NVGa107BootBacking.hpp: single-owner provider
retention, obligation-gated slot/provider release, full rollback on reserve
failure, and zero IOKit or raw MMIO dependencies."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107BootBacking.hpp"


def audit(text):
    source = stock.strip_code(text)
    bodies, errors = {}, []
    for name in ("nvGa107BootBackingReserve", "nvGa107BootBackingReleaseEligible",
                 "nvGa107BootBackingSyncForBoot"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    # 1. Dependency-free pure logic header: no angle-bracket includes or raw MMIO.
    if re.search(r"^\s*#\s*include\s*<", text, re.M):
        errors.append("NVGa107BootBacking.hpp must remain dependency-free (no angle-bracket includes)")
    if re.search(r"\b(?:OSWriteLittleInt|write32)\b", source):
        errors.append("backing layer must never issue MMIO writes")

    # 2. Reserve checks busy & prior pinned obligations BEFORE retaining provider,
    #    checks disjointness, and rolls back on failure.
    res = bodies["nvGa107BootBackingReserve"]
    anchors = (
        "nvGa107BootBackingAnyLive(*backing)",
        "nvGa107BootProviderMustStayPinned(*priorObligations)",
        "ops->retainProvider(ops->ctx,req->provider)",
        "nvGa107BootBackingDisjoint(*backing)",
        "nvGa107BootBackingRollbackFresh(*backing,*ops)",
    )
    pos = [res.find(a) for a in anchors]
    if any(p < 0 for p in pos) or pos != sorted(pos):
        errors.append("reserve must gate on live/pinned obligations, check disjointness, and roll back on failure")

    # 3. ReleaseEligible gates EVERY slot on nvGa107BootResourceReleasable and
    #    gates provider release on pinnedSlots==0 && !nvGa107BootProviderMustStayPinned.
    rel = bodies["nvGa107BootBackingReleaseEligible"]
    if (rel.count("nvGa107BootResourceReleasable(*obligations,") != 2 or
            "if(rep.pinnedSlots==0u&&!nvGa107BootProviderMustStayPinned(*obligations)){" not in rel):
        errors.append("teardown must gate both contiguous/paged slots and provider release on obligations")

    return errors


class BootBackingShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_unconditional_provider_release_is_caught(self):
        mut = self.text.replace(
            "if (rep.pinnedSlots == 0u && !nvGa107BootProviderMustStayPinned(*obligations)) {",
            "if (rep.pinnedSlots == 0u) {",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("teardown must gate both contiguous/paged slots and provider release on obligations",
                      audit(mut))

    def test_skipping_prior_pinned_check_is_caught(self):
        mut = self.text.replace(
            "if (nvGa107BootProviderMustStayPinned(*priorObligations))",
            "if (false)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("reserve must gate on live/pinned obligations, check disjointness, and roll back on failure",
                      audit(mut))

    def test_skipping_disjointness_check_is_caught(self):
        mut = self.text.replace(
            "if (st == NV_GA107_BACKING_OK && !nvGa107BootBackingDisjoint(*backing))",
            "if (false)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("reserve must gate on live/pinned obligations, check disjointness, and roll back on failure",
                      audit(mut))


if __name__ == "__main__":
    unittest.main()
