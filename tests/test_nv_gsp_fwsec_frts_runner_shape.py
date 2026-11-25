"""FWSEC callback boundary controls; the stock write-ban has no exemptions."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGspFwsecFrtsRunner.hpp"
STORE = "nvFwsecFrtsRunStore"
READ = "nvFwsecFrtsRunRead"
RUN = "nvFwsecFrtsRun"
POLL = "nvFwsecFrtsRunPoll"
WHITELIST = "nvFwsecFrtsRunResultReadIndex"


def audit(text):
    code = stock.strip_code(text)
    errors, bodies = [], {}
    for name in (STORE, READ, RUN, POLL, WHITELIST):
        span = stock.find_definition(code, name)
        if span is None:
            errors.append("missing definition: " + name)
        else:
            bodies[name] = compact(code[span[0]:span[1] + 1])
    if len(bodies) != 5:
        return errors

    def guarded(owner, condition, verdict):
        body = bodies[owner]
        pattern = compact("if (" + condition + ") { nvFwsecFrtsRunFault(r, " + verdict + "); return false; }")
        at = body.find(pattern)
        call = body.find("io.write32(" if owner == STORE else "io.read32(")
        prefix = body[:at] if at >= 0 else ""
        top = prefix.count("{") - prefix.count("}") == 1 and prefix[-1:] in (";", "{", "}")
        if at < 0 or call < 0 or at >= call or not top:
            errors.append(owner + ": missing dominant " + verdict)

    guarded(STORE, "!io.write32", "NV_FWSEC_RUN_ERR_IO")
    guarded(STORE, "!nvIsInGspAperture(absolute) || (absolute & 3u) != 0u", "NV_FWSEC_RUN_ERR_ADDRESS")
    guarded(STORE, "!io.allowWrites", "NV_FWSEC_RUN_WRITES_DISABLED")
    guarded(STORE, "absolute == NV_PGSP_FALCON_MAILBOX0 || absolute == NV_PGSP_FALCON_MAILBOX1", "NV_FWSEC_RUN_ERR_ADDRESS")
    guarded(STORE, "absolute == nvGspRiscvReg(NV_PRISCV_RISCV_BCR_CTRL) && value != 0u", "NV_FWSEC_RUN_ERR_WRITE_VALUE")
    guarded(READ, "!io.read32 || !value", "NV_FWSEC_RUN_ERR_IO")
    guarded(READ, "(absolute & 3u) != 0u || absolute == NV_PGSP_FALCON_MAILBOX0 || absolute == NV_PGSP_FALCON_MAILBOX1 || (!inGsp && resultIndex == NV_FWSEC_RUN_NO_STEP)", "NV_FWSEC_RUN_ERR_ADDRESS")
    guarded(READ, "!inGsp && (!r.haltWithinBudget || !r.firmwareLoadComplete || !r.startIssued || resultIndex != r.resultReadCount)", "NV_FWSEC_RUN_ERR_EVIDENCE")

    allowed = compact("""{
        if (s.name == NV_FWSEC_STEP_FRTS_ERROR && s.kind == NV_FWSEC_OP_READ_EQUAL &&
            s.reg == NV_PBUS_VBIOS_SCRATCH(0x0e)) return 0;
        if (s.name == NV_FWSEC_STEP_WPR_HIGH && s.kind == NV_FWSEC_OP_READ_NONZERO &&
            s.reg == NV_PFB_PRI_MMU_WPR2_ADDR_HI) return 1;
        if (s.name == NV_FWSEC_STEP_WPR_LOW && s.kind == NV_FWSEC_OP_READ_EQUAL &&
            s.reg == NV_PFB_PRI_MMU_WPR2_ADDR_LO) return 2;
        return NV_FWSEC_RUN_NO_STEP;
    }""")
    if bodies[WHITELIST] != allowed:
        errors.append("external read whitelist must be exactly scratch/HI/LO with named kinds")
    for member, owner, call in (("write32", STORE, "io.write32(io.ctx,absolute,value);"),
                                 ("read32", READ, "*value=io.read32(io.ctx,absolute);")):
        if (len(re.findall(r"(?:\.|->)\s*" + member + r"\s*\(", code)) != 1 or
                len(re.findall(r"(?:\.|->)\s*" + member + r"\b", code)) != 3 or call not in bodies[owner]):
            errors.append(member + ": single audited callback route required")
    if stock.INSTALL_RE.search(code):
        errors.append("runner must not install hardware callbacks")
    if re.search(r"\b(?:OSRead\w*|OSWrite\w*|regRead\w*|regWrite\w*|GPU_REG_\w+)\s*\(|\bvolatile\b", code):
        errors.append("raw I/O outside callbacks")
    run = bodies[RUN]
    required = (
        "constNVFwsecFrtsExecPlanplan=*inputPlan;", "constNVGspBootIoio=*inputIo;",
        "constNVGspRunTimingtiming=*inputTiming;", "constNVGspRunBudgetbudget=*inputBudget;",
        "NVFwsecFrtsRunResultr={};", "NVGspRunClockStateclock={};",
        "nvFwsecFrtsExecutionStep(&plan,i,&r.lateFacts,&step)",
    )
    if any(item not in run for item in required) or re.search(r"r\.lateFacts=(?!=)", run):
        errors.append("attempt-owned snapshots and fresh facts required")
    preflight = "if(!nvFwsecFrtsRunBudgetValid(budget,plan.stepCount,maxWaitUs))returnNV_FWSEC_RUN_ERR_BUDGET;"
    if preflight not in run or run.find(preflight) > run.find("NVFwsecFrtsRunResultr={};"):
        errors.append("budget preflight must precede callbacks")
    if ("for(NVU32i=0;i<budget.maxWaitIterations;++i)" not in bodies[POLL] or
            "for(NVU32i=0;i<plan.stepCount;++i)" not in run or
            "for(;;)" in run + bodies[POLL] or "while(" in run + bodies[POLL]):
        errors.append("both plan traversal and waits must be bounded")
    return errors


class FwsecBoundaryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.source = HEADER.read_text(encoding="utf-8")

    def assertMutation(self, old, new, needle):
        self.assertIn(old, self.source)
        reasons = audit(self.source.replace(old, new, 1))
        self.assertTrue(any(needle in r for r in reasons), reasons)

    def test_live_boundary_and_stock_subject(self):
        self.assertEqual(audit(self.source), [])
        self.assertIn(HEADER.name, stock.source_files(str(HEADER.parent)))

    def test_comments_are_not_io(self):
        self.assertEqual(audit(self.source + '\n// io.write32(ctx, bad, 1);\nconst char *s="OSWrite(bar)";\n'), [])

    def test_wrong_aperture_fails(self):
        self.assertMutation("!nvIsInGspAperture(absolute)", "!nvIsInSecAperture(absolute)", "dominant NV_FWSEC_RUN_ERR_ADDRESS")

    def test_missing_alignment_fails(self):
        self.assertMutation(" || (absolute & 3u) != 0u", "", "dominant NV_FWSEC_RUN_ERR_ADDRESS")

    def test_disabled_or_nested_permission_guard_fails(self):
        for replacement in ("if (false) {", "if (false) if (!io.allowWrites) {"):
            self.assertMutation("if (!io.allowWrites) {", replacement, "dominant NV_FWSEC_RUN_WRITES_DISABLED")

    def test_missing_mailbox_guard_fails(self):
        self.assertMutation("if (absolute == NV_PGSP_FALCON_MAILBOX0 || absolute == NV_PGSP_FALCON_MAILBOX1)", "if (false)", "dominant NV_FWSEC_RUN_ERR_ADDRESS")

    def test_missing_bcr_guard_fails(self):
        self.assertMutation("&& value != 0u)", "&& false)", "dominant NV_FWSEC_RUN_ERR_WRITE_VALUE")

    def test_result_reads_require_own_halt(self):
        self.assertMutation("!r.haltWithinBudget ||", "", "dominant NV_FWSEC_RUN_ERR_EVIDENCE")

    def test_result_reads_require_prefix_order(self):
        self.assertMutation("resultIndex != r.resultReadCount", "false", "dominant NV_FWSEC_RUN_ERR_EVIDENCE")

    def test_external_read_whitelist_cannot_widen(self):
        self.assertMutation("return NV_FWSEC_RUN_NO_STEP;", "return 0;", "external read whitelist")

    def test_second_or_aliased_callback_fails(self):
        call = "io.write32(io.ctx, absolute, value);"
        for replacement in (call + call, "auto cb=io.write32; cb(io.ctx, absolute, value);",
                            "io.write32(io.ctx, absolute + 4, value);"):
            self.assertMutation(call, replacement, "single audited callback")

    def test_raw_io_fails(self):
        self.assertMutation("io.write32(io.ctx, absolute, value);", "OSWriteLittleInt32(bar,absolute,value);", "raw I/O")

    def test_stale_facts_or_mutable_plan_fails(self):
        self.assertMutation("NVFwsecFrtsRunResult r = {};", "NVFwsecFrtsRunResult r = *out;", "attempt-owned")
        self.assertMutation("const NVFwsecFrtsExecPlan plan = *inputPlan;", "const NVFwsecFrtsExecPlan &plan = *inputPlan;", "attempt-owned")

    def test_unbounded_loop_fails(self):
        self.assertMutation("for (NVU32 i = 0; i < budget.maxWaitIterations; ++i)", "for (;;)", "must be bounded")

    def test_missing_budget_check_fails(self):
        self.assertMutation("return NV_FWSEC_RUN_ERR_BUDGET;", "{}", "budget preflight")

    def test_plan_remains_pure(self):
        text = stock.strip_code((HEADER.parent / "NVGspFwsecFrtsExec.hpp").read_text(encoding="utf-8"))
        self.assertIsNone(re.search(r"\b(?:read32|write32|OSRead\w*|OSWrite\w*)\s*\(", text))


if __name__ == "__main__":
    unittest.main()
