"""Audited prefix boundary and actual-call sequencing; stock write-ban unchanged."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGspBootPrefixRunner.hpp"


def audit(text):
    source = stock.strip_code(text)
    bodies, errors = {}, []
    for name in ("nvGspPrepareRunStore", "nvGspRunBootPrepare", "nvGspPrepareRunPoll",
                 "nvGspRunNormalBootPrefix", "nvGspBootPrefixNow"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    def top_level(body, at, depth):
        before = body[:at]
        return (before.count("{") - before.count("}") == depth and
                before[-1:] in ("{", "}", ";"))

    store = bodies["nvGspPrepareRunStore"]
    call = "io.write32(io.ctx,absolute,value);"
    at_call = store.find(call)
    for condition, error in (
        ("!io.write32", "NV_GSP_PREP_RUN_ERR_IO"),
        ("!nvIsInGspAperture(absolute) || (absolute & 3u) != 0u", "NV_GSP_PREP_RUN_ERR_ADDRESS"),
        ("!io.allowWrites", "NV_GSP_PREP_RUN_DISABLED"),
    ):
        guard = compact("if (" + condition + ") { nvGspPrepareRunFault(r, " + error + "); return false; }")
        at = store.find(guard)
        if at < 0 or at_call < at or not top_level(store, at, 1):
            errors.append("missing dominant store guard: " + error)
    if (len(re.findall(r"(?:\.|->)\s*write32\s*\(", source)) != 1 or at_call < 0 or
            len(re.findall(r"(?:\.|->)\s*write32\b", source)) != 4):
        errors.append("one audited write32 route required")
    for term in ("op.kind!=NV_GSP_PREP_RMW", "op.mask!=mask", "!r.currentReadAvailable",
                 "r.lastReadRegister!=absolute", "value!=((r.lastReadValue&~mask)|op.value)"):
        if term not in store:
            errors.append("fresh masked ENGINE RMW required")
            break

    run = bodies["nvGspRunNormalBootPrefix"]
    for term in ("constNVGspBootPrefixInputp=*input;", "constNVGspBootIoio=*inputIo;",
                 "constNVGspRunTimingtiming=*inputTiming;", "constNVGspBootPrefixBudgetbudget=*inputBudget;",
                 "NVGspBootPrefixResultr={};", "NVGspBootPrefixClockclock={};"):
        if term not in run:
            errors.append("private snapshots and fresh results required")
            break
    calls = (
        "nvFwsecFrtsRun(&p.fwsec,&io,&checked,&budget.fwsec,&r.fwsec)",
        "nvGspRunBootPrepare(&p.gsp,&io,&checked,&budget.gsp,&r.gsp)",
        "nvGspRunBooterSec2(&p.sec2,&io,&checked,&budget.sec2,&r.sec2)",
    )
    positions = [run.find(c) for c in calls]
    if any(run.count(c) != 1 for c in calls) or positions != sorted(positions):
        errors.append("actual FWSEC/GSP/SEC2 calls in order with checked timing required")
    gates = (
        ("""if (fw != NV_FWSEC_RUN_OBSERVED_COMPLETE || r.fwsec.status != fw || !r.fwsec.haltWithinBudget ||
             !r.fwsec.firmwareLoadComplete || r.fwsec.completion != NV_FWSEC_COMPLETION_OK) {
             r.status = NV_GSP_PREFIX_ERR_FWSEC; break; }""", 0, "fresh FWSEC gate"),
        ("""if (prep != NV_GSP_PREP_RUN_ISSUED || r.gsp.status != prep || !r.gsp.scrubObserved ||
             !r.gsp.bcrIssued || !r.gsp.softwareRiscvMode || r.gsp.libosMailboxIssuedMask != 3) {
             r.status = NV_GSP_PREFIX_ERR_GSP; break; }""", 1, "fresh GSP gate"),
    )
    for gate, index, reason in gates:
        at = run.find(compact(gate))
        if at < 0 or not (positions[index] < at < positions[index + 1]) or not top_level(run, at, 2):
            errors.append(reason + " must dominate next stage")
    if run.count("if(!nvGspBootPrefixNow(&clock,&boundary))break;") != 4:
        errors.append("four cross-stage clock boundaries required")
    preflight = run.find("if(admitted!=NV_GSP_PREFIX_ACTIVE)returnadmitted;")
    if preflight < 0 or preflight >= min(positions):
        errors.append("all-component preflight before child calls required")
    prep = bodies["nvGspRunBootPrepare"]
    if ("NVGspPrepareRunResultr={};" not in prep or "r.currentReadAvailable=false;" not in prep or
            "for(NVU32i=0;i<NV_GSP_BOOT_PREP_STEP_COUNT;++i)" not in prep or
            "for(NVU32i=0;i<budget.maxWaitIterations;++i)" not in bodies["nvGspPrepareRunPoll"]):
        errors.append("fresh bounded GSP preparation required")
    clock = bodies["nvGspBootPrefixNow"]
    if ("nvGspRunSampleTime(c.source,c.monotonic,out)" not in clock or
            "if(*out-c.first>c.maxElapsedUs)" not in clock):
        errors.append("global monotonic clock and elapsed bound required")
    if stock.INSTALL_RE.search(source):
        errors.append("no new write callback installation")
    if re.search(r"\b(?:OSRead\w*|OSWrite\w*|regRead\w*|regWrite\w*|GPU_REG_\w+)\s*\(|\bvolatile\b", source):
        errors.append("no raw hardware I/O")
    if re.search(r"\bnvGspBoot(?:Step|Read|Write)\s*\(", source):
        errors.append("no trace-derived GSP machine shortcut")
    return errors


class PrefixShapeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.source = HEADER.read_text(encoding="utf-8")

    def rejects(self, old, new, reason):
        self.assertIn(old, self.source)
        failures = audit(self.source.replace(old, new, 1))
        self.assertTrue(any(reason in f for f in failures), failures)

    def test_live_audited_boundary(self):
        self.assertEqual(audit(self.source), [])
        self.assertIn(HEADER.name, stock.source_files(str(HEADER.parent)))

    def test_wrong_engine_guard(self):
        self.rejects("!nvIsInGspAperture(absolute)", "!nvIsInSecAperture(absolute)", "dominant store guard")

    def test_missing_alignment(self):
        self.rejects(" || (absolute & 3u) != 0u", "", "dominant store guard")

    def test_nested_permission_guard(self):
        self.rejects("if (!io.allowWrites) {", "if (false) if (!io.allowWrites) {", "dominant store guard")

    def test_blind_engine_store(self):
        self.rejects("value != ((r.lastReadValue & ~mask) | op.value)", "false", "fresh masked ENGINE")

    def test_second_callback_route(self):
        self.rejects("io.write32(io.ctx, absolute, value);", "io.write32(io.ctx, absolute, value); io.write32(io.ctx, absolute, value);", "one audited")

    def test_stale_result_seed(self):
        self.rejects("NVGspBootPrefixResult r = {};", "NVGspBootPrefixResult r = *out;", "fresh results")

    def test_mutable_plan_alias(self):
        self.rejects("const NVGspBootPrefixInput p = *input;", "const NVGspBootPrefixInput &p = *input;", "private snapshots")

    def test_fwsec_failure_cannot_unlock_gsp(self):
        self.rejects("if (fw != NV_FWSEC_RUN_OBSERVED_COMPLETE", "if (false && fw != NV_FWSEC_RUN_OBSERVED_COMPLETE", "fresh FWSEC gate")

    def test_gsp_failure_cannot_unlock_sec2(self):
        self.rejects("if (prep != NV_GSP_PREP_RUN_ISSUED", "if (false && prep != NV_GSP_PREP_RUN_ISSUED", "fresh GSP gate")

    def test_child_cannot_bypass_global_clock(self):
        self.rejects("&p.sec2, &io, &checked, &budget.sec2", "&p.sec2, &io, &timing, &budget.sec2", "checked timing")

    def test_missing_boundary_clock_sample(self):
        self.rejects("if (!nvGspBootPrefixNow(&clock, &boundary)) break;", "", "clock boundaries")

    def test_unbounded_gsp_wait(self):
        self.rejects("for (NVU32 i = 0; i < budget.maxWaitIterations; ++i)", "for (;;)", "fresh bounded")

    def test_trace_machine_shortcut_is_forbidden(self):
        self.rejects("r.status = NV_GSP_PREFIX_ACTIVE;", "r.status = NV_GSP_PREFIX_ACTIVE; NVGspBoot trace = {}; nvGspBootStep(&trace);", "machine shortcut")

    def test_plan_owner_stays_pure(self):
        source = stock.strip_code((HEADER.parent / "NVGspBootWriteList.hpp").read_text(encoding="utf-8"))
        self.assertIsNone(re.search(r"\b(?:read32|write32|OSRead\w*|OSWrite\w*)\s*\(", source))


if __name__ == "__main__":
    unittest.main()
