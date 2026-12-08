// SPDX-License-Identifier: MIT
#include "NVGspBootPrefixOwnerResult.hpp"
#include "nv_fwsec_test_fixture.hpp"
#include <cstdio>

static int gChecks = 0, gFailures = 0;

static void checkBool(const char *label, bool passed)
{
    ++gChecks;
    if (!passed) {
        ++gFailures;
        std::printf("FAIL: %s\n", label);
    }
}

static void testReadOnly()
{
    const auto fixture = fwsec_test::make(checkBool);
    NVGspBootPrefixResult dry = {};
    dry.status = NV_GSP_PREFIX_DISABLED;
    checkBool("runner's indexed dry report", nvGspBootPrefixDescribeFirstWrite(fixture.plan, dry));
    const auto owner = nvGspCaptureBootPrefixResult(dry.status, dry);
    dry = {}; // owner can reuse the runner output buffer

    checkBool("disabled result preserves the runner status",
        owner.returnedStatus == NV_GSP_PREFIX_DISABLED);
    checkBool("disabled result is classified as read-only admission",
        owner.kind == NV_GSP_PREFIX_OWNER_READ_ONLY);
    checkBool("disabled report preserves its status",
        owner.report.status == NV_GSP_PREFIX_DISABLED);
    checkBool("disabled report remains in preflight",
        owner.report.stage == NV_GSP_PREFIX_PREFLIGHT);
    const auto &write = owner.report.firstPlannedFwsecWrite;
    checkBool("first planned write keeps its FWSEC index",
        owner.report.firstPlannedFwsecWriteIndex == 1);
    checkBool("first planned write keeps its operation name",
        write.name == NV_FWSEC_STEP_RESET_ASSERT);
    checkBool("first planned write remains an RMW",
        write.kind == NV_FWSEC_OP_RMW);
    checkBool("first planned write keeps its register",
        write.reg == 0x001103c0);
    checkBool("first planned RMW keeps its field mask",
        write.mask == 1);
    checkBool("first planned RMW keeps its replacement",
        write.value == 1);
    checkBool("read-only admission attempts no FWSEC stage",
        !owner.report.fwsecAttempted);
    checkBool("read-only admission attempts no GSP stage",
        !owner.report.gspAttempted);
    checkBool("read-only admission attempts no SEC2 stage",
        !owner.report.sec2Attempted);
    checkBool("read-only admission samples no clock",
        !owner.report.clockSamples);
    checkBool("read-only admission issues no FWSEC write",
        !owner.report.fwsec.writeCalls);
    checkBool("read-only admission retains no FWSEC firmware",
        !owner.report.retainFwsecFirmware);
    checkBool("read-only admission retains no LibOS list",
        !owner.report.retainLibosList);
    checkBool("read-only admission quarantines no GSP",
        !owner.report.quarantineGsp);
    checkBool("read-only admission quarantines no SEC2",
        !owner.report.quarantineSec2);
}

static void testStatusOnly()
{
    NVGspBootPrefixResult stale = {};
    stale.status = NV_GSP_PREFIX_ERR_SEC2;
    stale.sec2Attempted = stale.retainWprMetadata = stale.quarantineSec2 = true;
    const auto previous = nvGspCaptureBootPrefixResult(stale.status, stale);
    const auto refused = nvGspRunNormalBootPrefix(nullptr, nullptr, nullptr, nullptr, &stale);
    const auto current = nvGspCaptureBootPrefixResult(refused, stale);
    checkBool("early refusal preserves its current return code",
        current.returnedStatus == NV_GSP_PREFIX_ERR_INPUT);
    checkBool("early refusal is status-only",
        current.kind == NV_GSP_PREFIX_OWNER_STATUS_ONLY);
    checkBool("early refusal clears stale quarantine output",
        !current.report.quarantineSec2);
    const NVGspBootPrefixStatus unpublished[] = {
        NV_GSP_PREFIX_NOT_ATTEMPTED, NV_GSP_PREFIX_ACTIVE, NV_GSP_PREFIX_ERR_INPUT,
        NV_GSP_PREFIX_ERR_FWSEC_PLAN, NV_GSP_PREFIX_ERR_GSP_PLAN, NV_GSP_PREFIX_ERR_SEC2_PLAN,
        NV_GSP_PREFIX_ERR_METADATA, NV_GSP_PREFIX_ERR_BINDING, NV_GSP_PREFIX_ERR_MAPPING,
        NV_GSP_PREFIX_ERR_BUDGET, NV_GSP_PREFIX_ERR_IO, NV_GSP_PREFIX_ERR_ALIAS,
        NV_GSP_PREFIX_ERR_WPR2_READ, NV_GSP_PREFIX_ERR_WPR2_UP
    };
    for (auto status : unpublished) {
        const auto owner = nvGspCaptureBootPrefixResult(status, stale);
        checkBool(nvGspBootPrefixStatusName(status), owner.returnedStatus == status &&
            owner.kind == NV_GSP_PREFIX_OWNER_STATUS_ONLY && !owner.report.sec2Attempted &&
            !owner.report.retainWprMetadata && !owner.report.quarantineSec2);
    }
    const auto mismatch = nvGspCaptureBootPrefixResult(NV_GSP_PREFIX_DISABLED, stale);
    checkBool("mismatched output preserves the disabled return code",
        mismatch.returnedStatus == NV_GSP_PREFIX_DISABLED);
    checkBool("mismatched output cannot become a dry report",
        mismatch.kind == NV_GSP_PREFIX_OWNER_STATUS_ONLY);
    checkBool("earlier captured quarantine remains available",
        previous.report.quarantineSec2);
    checkBool("earlier captured metadata retention remains available",
        previous.report.retainWprMetadata);
    checkBool("caller-owned stale evidence remains separate",
        stale.quarantineSec2);
}

static void testExecution()
{
    NVGspBootPrefixResult output = {};
    output.stage = NV_GSP_PREFIX_FWSEC;
    NVGspBootPrefixClock clock = {};
    clock.samples = 1;
    clock.issue = NV_GSP_PREFIX_CLOCK_UNAVAILABLE;
    nvGspBootPrefixFinish(output, clock);
    const auto early = nvGspCaptureBootPrefixResult(output.status, output);
    checkBool("clock failure preserves its status",
        early.returnedStatus == NV_GSP_PREFIX_ERR_CLOCK);
    checkBool("clock failure is classified as execution",
        early.kind == NV_GSP_PREFIX_OWNER_EXECUTION);
    checkBool("clock failure preserves its clock issue",
        early.report.clockIssue == NV_GSP_PREFIX_CLOCK_UNAVAILABLE);
    checkBool("clock failure preserves its sample count",
        early.report.clockSamples == 1);
    checkBool("clock failure starts no child stage",
        !early.report.fwsecAttempted);
    checkBool("clock failure creates no GSP quarantine",
        !early.report.quarantineGsp);

    for (auto status : {NV_GSP_PREFIX_ERR_FWSEC, NV_GSP_PREFIX_ERR_GSP}) {
        output = {};
        output.status = status;
        output.stage = status == NV_GSP_PREFIX_ERR_FWSEC ? NV_GSP_PREFIX_FWSEC : NV_GSP_PREFIX_GSP;
        output.fwsecAttempted = true;
        output.fwsec.writeCalls = 1;
        output.fwsec.retainFirmware = status == NV_GSP_PREFIX_ERR_FWSEC;
        output.gspAttempted = status == NV_GSP_PREFIX_ERR_GSP;
        nvGspBootPrefixFinish(output, {});
        const auto owner = nvGspCaptureBootPrefixResult(status, output);
        checkBool(nvGspBootPrefixStatusName(status), owner.returnedStatus == status);
        checkBool("child failure is classified as execution",
            owner.kind == NV_GSP_PREFIX_OWNER_EXECUTION);
        checkBool("child failure preserves the stage",
            owner.report.stage == output.stage);
        checkBool("child failure quarantines the GSP path",
            owner.report.quarantineGsp);
        checkBool("child failure preserves FWSEC retention",
            owner.report.retainFwsecFirmware == output.fwsec.retainFirmware);
        checkBool("child failure preserves FWSEC quarantine",
            owner.report.quarantineFwsecFirmware == output.fwsec.retainFirmware);
    }

    output = {};
    output.status = NV_GSP_PREFIX_ERR_SEC2;
    output.stage = NV_GSP_PREFIX_SEC2;
    output.fwsecAttempted = output.gspAttempted = output.sec2Attempted = true;
    output.fwsec.status = NV_FWSEC_RUN_OBSERVED_COMPLETE;
    output.gsp.bcrIssued = true;
    output.gsp.writeCalls = 5;
    output.sec2.wprMailboxIssuedMask = 1;
    output.sec2.writeCalls = 7;
    output.sec2.retainFirmware = true;
    output.sec2.faultStepIndex = 17;
    nvGspBootPrefixFinish(output, {});
    const auto failed = nvGspCaptureBootPrefixResult(output.status, output);
    const auto &r = failed.report;
    checkBool("SEC2 failure is classified as execution",
        failed.kind == NV_GSP_PREFIX_OWNER_EXECUTION);
    checkBool("SEC2 failure preserves its status",
        failed.returnedStatus == NV_GSP_PREFIX_ERR_SEC2 && r.status == failed.returnedStatus);
    checkBool("SEC2 failure preserves its stage",
        r.stage == NV_GSP_PREFIX_SEC2);
    checkBool("SEC2 failure preserves the completed FWSEC status",
        r.fwsec.status == NV_FWSEC_RUN_OBSERVED_COMPLETE);
    checkBool("SEC2 failure preserves the child fault step",
        r.sec2.faultStepIndex == 17);
    checkBool("SEC2 failure preserves the WPR mailbox mask",
        r.sec2.wprMailboxIssuedMask == 1);
    checkBool("SEC2 failure preserves child write count",
        r.sec2.writeCalls == 7);
    checkBool("failed prefix does not retain completed FWSEC firmware",
        !r.retainFwsecFirmware);
    checkBool("failed prefix retains Booter firmware",
        r.retainBooterFirmware);
    checkBool("failed prefix retains published WPR metadata",
        r.retainWprMetadata);
    checkBool("failed prefix retains the LibOS list",
        r.retainLibosList);
    checkBool("failed prefix retains LibOS referenced backing",
        r.retainLibosReferencedBacking);
    checkBool("failed prefix retains WPR referenced backing",
        r.retainWprReferencedBacking);
    checkBool("failed prefix leaves FWSEC firmware out of quarantine",
        !r.quarantineFwsecFirmware);
    checkBool("failed prefix quarantines Booter firmware",
        r.quarantineBooterFirmware);
    checkBool("failed prefix quarantines WPR metadata",
        r.quarantineWprMetadata);
    checkBool("failed prefix quarantines LibOS resources",
        r.quarantineLibos);
    checkBool("failed prefix quarantines WPR backing",
        r.quarantineWprReferencedBacking);
    checkBool("failed prefix quarantines GSP after writes",
        r.quarantineGsp);
    checkBool("failed prefix quarantines SEC2 after writes",
        r.quarantineSec2);

    output = {};
    output.status = NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION;
    output.stage = NV_GSP_PREFIX_END;
    output.fwsecAttempted = output.gspAttempted = output.sec2Attempted = true;
    output.gsp.bcrIssued = true;
    output.gsp.libosMailboxIssuedMask = output.sec2.wprMailboxIssuedMask = 3;
    nvGspBootPrefixFinish(output, {});
    const auto completed = nvGspCaptureBootPrefixResult(output.status, output);
    checkBool("SEC2 completion is classified as execution",
        completed.kind == NV_GSP_PREFIX_OWNER_EXECUTION);
    checkBool("SEC2 completion preserves its status",
        completed.returnedStatus == NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION);
    checkBool("SEC2 completion reaches the end stage",
        completed.report.stage == NV_GSP_PREFIX_END);
    checkBool("successful prefix retains the LibOS list",
        completed.report.retainLibosList);
    checkBool("successful prefix retains LibOS referenced backing",
        completed.report.retainLibosReferencedBacking);
    checkBool("successful prefix retains WPR referenced backing",
        completed.report.retainWprReferencedBacking);
    checkBool("successful prefix has no WPR metadata retention flag",
        !completed.report.retainWprMetadata);
    checkBool("successful prefix leaves LibOS unquarantined",
        !completed.report.quarantineLibos);
    checkBool("successful prefix leaves SEC2 unquarantined",
        !completed.report.quarantineSec2);
}

int main()
{
    testReadOnly();
    testStatusOnly();
    testExecution();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
