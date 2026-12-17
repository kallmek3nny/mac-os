"""Structural shape gate for NVGa107NormalBootSession.hpp: unified write gate,
completion preflight before prefix execution, canonical 610 payload enforcement,
monotonic sticky obligations, and workspace-backed composition."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107NormalBootSession.hpp"


def audit(text):
    source = stock.strip_code(text)
    bodies, errors = {}, []
    for name in ("nvGa107AccumulatePrefixObligations",
                 "nvGa107AccumulateCompletionObligations",
                 "nvGa107SessionValidatePayloadTrampoline",
                 "nvGa107RunNormalBootSession"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    # 1. Unified single allowWrites gate inside NVGa107NormalBootSessionIo.
    io_match = re.search(r"struct\s+NVGa107NormalBootSessionIo\s*\{([^}]*)\}", source, re.S)
    if not io_match or len(re.findall(r"\ballowWrites\b", io_match.group(1))) != 1:
        errors.append("single unified allowWrites field required in NVGa107NormalBootSessionIo")

    # 2. Obligations accumulators may only OR flags on (|=), never clear (=false).
    for fn in ("nvGa107AccumulatePrefixObligations", "nvGa107AccumulateCompletionObligations"):
        body = bodies[fn]
        if "|=" not in body or "=false" in body:
            errors.append("obligations accumulator must be strictly monotonic: " + fn)

    # 3. Canonical 610 payload validation trampoline enforces nvGspValidateInitPayload610 first.
    val = bodies["nvGa107SessionValidatePayloadTrampoline"]
    at_canon = val.find("nvGspValidateInitPayload610(")
    at_extra = val.find("v.extraValidate(")
    if at_canon < 0 or (at_extra >= 0 and at_canon >= at_extra):
        errors.append("canonical 610 payload validation must precede extra observer")

    # 4. In nvGa107RunNormalBootSession: admission -> identity -> libos -> 610 payloads ->
    #    workspace prefix composition -> static completion preflight -> prefix run -> completion run -> RPC handoff.
    run = bodies["nvGa107RunNormalBootSession"]
    anchors = (
        "nvGa107BuildNormalBootInputs(",
        "nvGa107BootFactsEqual(",
        "nvGspLibos610BackingMatches(",
        "nvGa107BuildSystemInfo610(",
        "nvGspBuildRegistry610(",
        "nvGa107PlanNormalBoot(&workspace->admitted,",
        "nvGa107SessionCompletionPreflightStatic(",
        "nvGa107RunNormalBootOwner(",
        "nvGspRunBootCompletion(",
        "nvGspRpc610InitFromCompletion(",
    )
    pos = [run.find(a) for a in anchors]
    if any(p < 0 for p in pos) or pos != sorted(pos):
        errors.append("normal boot session stages must execute in strict audited order")

    # 5. No local stack allocation of NVGa107NormalBootPlans or NVGspBootPrefixInput in runner.
    if ("NVGa107NormalBootPlans" in run or
            "NVGspBootPrefixInput" in run or
            "NVGa107NormalBootInputs" in run):
        errors.append("large plans and prefix inputs must live in owner-held workspace, not stack locals")

    return errors


class NormalBootSessionShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_clearing_obligation_in_accumulator_is_caught(self):
        mut = self.text.replace(
            "obligations.quarantineGsp                |= r.quarantineGsp;",
            "obligations.quarantineGsp = false;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("obligations accumulator must be strictly monotonic: nvGa107AccumulatePrefixObligations",
                      audit(mut))

    def test_skipping_canonical_payload_validation_is_caught(self):
        mut = self.text.replace(
            "if (nvGspValidateInitPayload610(v.expected, function, data, bytes) != NV_GSP_INIT_PAYLOAD_OK)",
            "if (false)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("canonical 610 payload validation must precede extra observer", audit(mut))

    def test_removing_static_completion_preflight_is_caught(self):
        mut = self.text.replace(
            "if (!nvGa107SessionCompletionPreflightStatic(",
            "if (!true && !nvGa107SessionCompletionPreflightStatic_disabled(",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("normal boot session stages must execute in strict audited order", audit(mut))

    def test_stack_allocating_plans_in_runner_is_caught(self):
        mut = self.text.replace(
            "workspace->plans = {};",
            "NVGa107NormalBootPlans localPlans = {}; workspace->plans = localPlans;",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("large plans and prefix inputs must live in owner-held workspace, not stack locals",
                      audit(mut))


if __name__ == "__main__":
    unittest.main()
