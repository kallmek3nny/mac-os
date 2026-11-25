"""Audit the isolated SEC2 callback boundary without exempting the stock gate.

The stock NVIDIA write-ban still derives this header as a subject and follows
the existing write32 member route. These controls additionally pin the runner's
single SEC2-specific store guard, its dominance, fresh state and bounded waits.
The live source and all in-memory mutants use the same audit function.
"""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGspBooterSec2Runner.hpp"
STORE = "nvGspBooterSec2RunStore"
READ = "nvGspBooterSec2RunRead"
RUN = "nvGspRunBooterSec2"


def compact(text):
    return re.sub(r"\s+", "", text)


def audit(text):
    code = stock.strip_code(text)
    errors = []
    bodies = {}
    for name in (STORE, READ, RUN, "nvGspBooterSec2RunPoll", "nvGspBooterSec2RunDelay"):
        span = stock.find_definition(code, name)
        if span is None:
            errors.append("missing definition: " + name)
        else:
            bodies[name] = code[span[0]:span[1] + 1]
    if len(bodies) != 5:
        return errors

    def top_level(body, at):
        prefix = body[:at]
        # A braced wrapper changes depth. An unbraced if/else leaves a ')' or
        # keyword before the guard rather than a complete statement boundary.
        return (prefix.count("{") - prefix.count("}") == 1 and
                prefix.rstrip()[-1:] in ("{", "}", ";"))

    def guarded(owner, condition, error):
        body = compact(bodies[owner])
        guard = compact("if (" + condition + ") { nvGspBooterSec2RunFault(r, " + error + "); return false; }")
        at = body.find(guard)
        callback = body.find("io.write32(" if owner == STORE else "io.read32(")
        if at < 0 or callback < 0 or at >= callback or not top_level(body, at):
            errors.append(owner + ": missing dominant " + error)

    guarded(STORE, "!io.write32", "NV_GSP_SEC2_RUN_ERR_IO")
    guarded(STORE, "!nvIsInSecAperture(absolute) || (absolute & 3u) != 0u", "NV_GSP_SEC2_RUN_ERR_ADDRESS")
    guarded(STORE, "!io.allowWrites", "NV_GSP_SEC2_RUN_WRITES_DISABLED")
    guarded(STORE, "absolute == nvSecRiscvReg(NV_PRISCV_RISCV_BCR_CTRL) && value != 0u", "NV_GSP_SEC2_RUN_ERR_WRITE_VALUE")
    guarded(READ, "!io.read32 || !value", "NV_GSP_SEC2_RUN_ERR_IO")
    guarded(READ, "!nvIsInSecAperture(absolute) || (absolute & 3u) != 0u", "NV_GSP_SEC2_RUN_ERR_ADDRESS")

    for member, owner, call, uses in (
        ("write32", STORE, "io.write32(io.ctx,absolute,value);", 3),
        ("read32", READ, "*value=io.read32(io.ctx,absolute);", 3),
    ):
        calls = list(re.finditer(r"(?:\.|->)\s*" + member + r"\s*\(", code))
        owner_code = compact(bodies[owner])
        # Two uses in the guarded accessor, one null check in runner preflight.
        # A copied/aliased function pointer cannot escape the call-site audit.
        references = re.findall(r"(?:\.|->)\s*" + member + r"\b", code)
        if len(calls) != 1 or call not in owner_code or len(references) != uses:
            errors.append(member + ": single audited callback route violated")

    if re.search(r"\b(?:OSRead\w*|OSWrite\w*|regRead\w*|regWrite\w*|GPU_REG_\w+)\s*\(|\bvolatile\b", code):
        errors.append("raw hardware access outside callbacks")
    if stock.INSTALL_RE.search(code):
        errors.append("runner installs a new write callback")

    run = compact(bodies[RUN])
    if ("NVGspBooterSec2RunResultr={};" not in run or
            "nvGspBooterSec2StepAt(&plan,i,&r.lateFacts,&step)" not in run or
            re.search(r"r\.lateFacts=(?!=)", run)):
        errors.append("fresh invocation-owned late facts required")
    for name in ("nvGspBooterSec2RunPoll", "nvGspBooterSec2RunDelay"):
        body = compact(bodies[name])
        if "for(NVU32i=0;i<budget.maxWaitIterations;++i)" not in body or "while(" in body:
            errors.append(name + ": explicit iteration bound required")
    budget = compact("""if (!nvGspBooterSec2RunBudgetValid(budget, plan.stepCount))
        return NV_GSP_SEC2_RUN_ERR_BUDGET;""")
    if budget not in run or run.find(budget) > run.find("NVGspBooterSec2RunResultr={};"):
        errors.append("budget preflight required before runner state/callbacks")
    if "returnnvGspRunBudgetValid(budget,stepCount,NV_GSP_BOOTER_EXEC_BOOT_HALT_TIMEOUT_US);" not in compact(code):
        errors.append("SEC2 budget must use the shared admission rule")
    return errors


class RunnerBoundaryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.source = HEADER.read_text(encoding="utf-8")

    def mutated(self, old, new):
        self.assertIn(old, self.source, "mutation must hit real source")
        return self.source.replace(old, new, 1)

    def assertBad(self, old, new, needle):
        reasons = audit(self.mutated(old, new))
        self.assertTrue(any(needle in r for r in reasons), reasons)

    def test_live_boundary_passes(self):
        self.assertEqual(audit(self.source), [])
        self.assertIn(HEADER.name, stock.source_files(str(HEADER.parent)))

    def test_comments_and_strings_are_not_accesses(self):
        self.assertEqual(audit(self.source + '\n// io.write32(ctx, bad, 1);\nconst char *s = "OSWrite32(volatile bar)";\n'), [])

    def test_wrong_engine_aperture_fails(self):
        self.assertBad("!nvIsInSecAperture(absolute)", "!nvIsInGspAperture(absolute)", "dominant NV_GSP_SEC2_RUN_ERR_ADDRESS")

    def test_missing_alignment_fails(self):
        self.assertBad(" || (absolute & 3u) != 0u", "", "dominant NV_GSP_SEC2_RUN_ERR_ADDRESS")

    def test_permission_guard_fails_closed(self):
        self.assertBad("if (!io.allowWrites) {", "if (false) {", "dominant NV_GSP_SEC2_RUN_WRITES_DISABLED")

    def test_nested_guard_is_not_dominant(self):
        self.assertBad("if (!io.allowWrites) {", "if (false) if (!io.allowWrites) {", "dominant NV_GSP_SEC2_RUN_WRITES_DISABLED")

    def test_callback_before_guards_fails(self):
        moved = self.source.replace("    io.write32(io.ctx, absolute, value);", "", 1)
        moved = moved.replace("    r.lastRegister = absolute;", "    io.write32(io.ctx, absolute, value);\n    r.lastRegister = absolute;", 1)
        self.assertTrue(any("dominant" in r for r in audit(moved)))

    def test_second_callback_route_fails(self):
        self.assertBad("    io.write32(io.ctx, absolute, value);", "    io.write32(io.ctx, absolute, value);\n    io.write32(io.ctx, absolute, value);", "single audited callback")

    def test_offset_changed_after_validation_fails(self):
        self.assertBad("io.write32(io.ctx, absolute, value);", "io.write32(io.ctx, absolute + 4, value);", "single audited callback")

    def test_callback_alias_cannot_hide_from_audit(self):
        self.assertBad("io.write32(io.ctx, absolute, value);", "auto alias = io.write32; alias(io.ctx, absolute, value);", "single audited callback")

    def test_raw_mmio_fails(self):
        self.assertBad("io.write32(io.ctx, absolute, value);", "OSWriteLittleInt32(bar, absolute, value);", "raw hardware")

    def test_stale_output_is_not_initial_state(self):
        self.assertBad("NVGspBooterSec2RunResult r = {};", "NVGspBooterSec2RunResult r = *out;", "fresh invocation")

    def test_late_fact_copy_is_not_allowed(self):
        self.assertBad("NVGspBooterSec2RunClockState clock = {};", "r.lateFacts = out->lateFacts;\n    NVGspBooterSec2RunClockState clock = {};", "fresh invocation")

    def test_unbounded_wait_fails(self):
        self.assertBad("for (NVU32 i = 0; i < budget.maxWaitIterations; ++i)", "for (;;)", "explicit iteration bound")

    def test_budget_refusal_cannot_disappear(self):
        self.assertBad("return NV_GSP_SEC2_RUN_ERR_BUDGET;", "{}", "budget preflight")

    def test_planner_stays_io_free(self):
        plan = stock.strip_code((HEADER.parent / "NVGspBooterExecSequencePlan.hpp").read_text(encoding="utf-8"))
        self.assertIsNone(re.search(r"\b(?:read32|write32|OSRead\w*|OSWrite\w*)\s*\(", plan))


if __name__ == "__main__":
    unittest.main()
