// SPDX-License-Identifier: MIT
// Production runner over a journalled SIMULATED register file. Firmware is
// read-only real Booter Load; every address, capacity, clock and response below
// is synthetic. No test maps a BAR, invokes a device callback or proves a boot.
#include "NVGspBooterSec2Runner.hpp"

#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <vector>

#ifndef NV_FIRMWARE_DIR
#define NV_FIRMWARE_DIR "reference/ga107-firmware"
#endif

static int gChecks = 0;
static int gFailures = 0;

static void checkBool(const char *name, bool value)
{
    ++gChecks;
    if (!value) { ++gFailures; std::printf("FAIL: %s\n", name); }
}

static void checkStatus(const char *name, NVGspBooterSec2RunStatus actual,
                         NVGspBooterSec2RunStatus expected)
{
    ++gChecks;
    if (actual != expected) {
        ++gFailures;
        std::printf("FAIL: %s: %s, expected %s\n", name,
            nvGspBooterSec2RunStatusName(actual), nvGspBooterSec2RunStatusName(expected));
    }
}

struct Fixture {
    std::vector<unsigned char> blob;
    std::vector<unsigned char> image;
    NVGspBooterSec2Plan plan = {};
};

static Fixture fixture(NVGspBooterHsU64 wprAddress = 0x234567000ull)
{
    Fixture f;
    std::ifstream file(NV_FIRMWARE_DIR "/booter_load-570.144.bin", std::ios::binary);
    checkBool("read-only Booter Load fixture opened", file.good());
    f.blob.assign(std::istreambuf_iterator<char>(file), {});
    if (f.blob.empty()) return f;
    NVGspBooterHsPlan hs = {};
    checkBool("real Booter container parsed", nvGspPlanBooterHs(f.blob.data(), f.blob.size(), &hs) == 0);
    NVGspBooterFuseObservation obs = {};
    obs.ucodeId = NV_GSP_GA107_BOOTER_HS_UCODE_ID;
    obs.registerOffset = NV_GSP_GA107_SEC2_UCODE_VERSION_BASE_REG +
        (obs.ucodeId - NV_GSP_GA107_SEC2_UCODE_FIRST_ID) * NV_GSP_GA107_SEC2_UCODE_VERSION_STRIDE;
    obs.rawFuse = 0; obs.fuseVersion = nvGspBooterFuseVersionFromMask(obs.rawFuse); obs.valid = true;
    f.image.resize(hs.firmwareBytes);
    NVGspBooterFusePatchPlan patch = {};
    checkBool("private fixture copy patched", nvGspBuildObservedBooterPrivateImage(
        f.blob.data(), f.blob.size(), &obs, f.image.data(), f.image.size(), &patch) == 0);
    NVGspBooterSec2Inputs in = {};
    in.firmwareDmaAddress = 0x123456780000ull; in.firmwareDmaBytes = f.image.size();
    in.wprMetaDmaBytes = 0x1000; in.chipId0 = 0x177000a1;
    in.imemCapacityBytes = in.dmemCapacityBytes = 0x10000;
    in.bareMetalSilicon = in.firmwareCoherentSysmem = in.firmwareGpuContiguous = in.wprMetaGpuContiguous = true;
    checkBool("production SEC2 plan constructed", nvGspPlanGa107BooterSec2(f.blob.data(), f.blob.size(),
        &obs, f.image.data(), f.image.size(), wprAddress, &in, &f.plan) == 0);
    return f;
}

struct Event { char kind; NVU32 reg, value; };

struct Sim {
    std::map<NVU32, NVU32> regs = {
        {0x8403c0, 0x11223340}, {0x841668, 0x111},
        {0x840624, 0x10000010}, {0x840600, 0xa5a50112},
        {0x840040, 0x76543210}, {0x840044, 0x4321}
    };
    std::vector<Event> journal;
    NVGspBooterHsU64 now = 0;
    NVGspBooterHsU64 timeCalls = 0;
    bool resetReady = true, riscvEnabled = true, aliasEnabled = true;
    bool releaseSeen = false, coreSwitchIssued = false, coreSwitchCompletes = true;
    bool scrubStuck = false, fullInitially = false, fullAfterFirst = false, dmaStuck = false;
    bool started = false, haltStuck = false, dropStart = false;
    bool initiallyHalted = false, sampleRunningBeforeHalt = false;
    NVU32 droppedWriteReg = ~0u;
    bool freezeClock = false, freezeAfterDma = false, freezeAfterStart = false;
    bool clockAvailable = true, clockBackwardsAfterDma = false, failClockAfterHaltRead = false;
    bool lateHaltSample = false, haltReadSeen = false;
    NVU32 booterStatus = 0, commandWrites = 0, startWrites = 0;
    NVU32 unavailableReg = 0xffffffffu;
    enum FaultWhen { ALWAYS, AFTER_DMA, AFTER_START } unavailableWhen = ALWAYS;
    NVGspBooterSec2Plan *mutateInputPlan = nullptr;

    static NVU32 read(void *ctx, NVU32 reg)
    {
        Sim &s = *static_cast<Sim *>(ctx);
        NVU32 value = s.regs[reg];
        if (reg == 0x8400f4)
            value = (s.resetReady ? 0x80000000u : 0u) | (s.riscvEnabled ? 0x400u : 0u) |
                    (s.scrubStuck && s.releaseSeen ? 0x1000u : 0u);
        if (reg == 0x841668 && s.coreSwitchIssued && s.coreSwitchCompletes) value = 1;
        if (reg == 0x840118) {
            if (!s.commandWrites) value = s.fullInitially ? 3u : 2u;
            else if (s.dmaStuck) value = 0;
            else value = s.fullAfterFirst ? 3u : 2u;
        }
        if (reg == 0x840100) {
            value = s.aliasEnabled ? 0x40u : 0u;
            if (s.started) {
                if (!s.haltStuck && (!s.sampleRunningBeforeHalt || s.haltReadSeen)) value |= 0x10u;
                s.haltReadSeen = true;
                if (s.lateHaltSample) s.now += 2000001;
            } else if (s.initiallyHalted) value |= 0x10u;
        }
        if (reg == s.unavailableReg && (s.unavailableWhen == ALWAYS ||
            (s.unavailableWhen == AFTER_DMA && s.commandWrites) ||
            (s.unavailableWhen == AFTER_START && s.startWrites))) value = 0xffffffffu;
        s.journal.push_back({'r', reg, value});
        return value;
    }

    static void write(void *ctx, NVU32 reg, NVU32 value)
    {
        Sim &s = *static_cast<Sim *>(ctx);
        s.journal.push_back({'w', reg, value});
        if (reg == s.droppedWriteReg) return;
        s.regs[reg] = value;
        if (reg == 0x8403c0) {
            if (!(value & 1)) s.releaseSeen = true;
            if (s.mutateInputPlan) { s.mutateInputPlan->stepCount = 0; s.mutateInputPlan = nullptr; }
        }
        if (reg == 0x841668) s.coreSwitchIssued = true;
        if (reg == 0x840118) ++s.commandWrites;
        if (reg == 0x840100 || reg == 0x840130) {
            ++s.startWrites;
            if (!s.dropStart) {
                s.started = true;
                s.regs[0x840040] = s.booterStatus; // even a stuck-halt test may report zero
                s.regs[0x840044] = 0x4321;
            }
        }
    }

    static bool time(void *ctx, NVGspBooterHsU64 *out)
    {
        Sim &s = *static_cast<Sim *>(ctx);
        ++s.timeCalls;
        if (!s.clockAvailable || (s.failClockAfterHaltRead && s.haltReadSeen)) return false;
        *out = s.clockBackwardsAfterDma && s.commandWrites ? 0 : s.now;
        return true;
    }

    static void delay(void *ctx, NVU32 us)
    {
        Sim &s = *static_cast<Sim *>(ctx);
        s.journal.push_back({'d', 0, us});
        if (!s.freezeClock && !(s.freezeAfterDma && s.commandWrites) && !(s.freezeAfterStart && s.startWrites))
            s.now += us;
    }

    NVGspBootIo io(bool allowed = true) { return {read, write, this, allowed}; }
    NVGspBooterSec2RunTiming timing() { return {time, delay, this}; }
    NVU32 count(char kind, NVU32 reg = 0xffffffffu) const
    {
        NVU32 n = 0;
        for (const auto &e : journal) if (e.kind == kind && (reg == 0xffffffffu || e.reg == reg)) ++n;
        return n;
    }
};

static NVGspBooterSec2RunBudget budget(const Fixture &f)
{
    return {1000000u, 8u, f.plan.stepCount};
}

static NVGspBooterSec2RunResult run(const Fixture &f, Sim &s, NVGspBooterSec2RunStatus expected)
{
    auto io = s.io(); auto clock = s.timing(); auto limits = budget(f);
    NVGspBooterSec2RunResult result = {};
    checkStatus("runner result", nvGspRunBooterSec2(&f.plan, &io, &clock, &limits, &result), expected);
    checkStatus("published status matches return", result.status, expected);
    checkBool("read callback count matches journal", result.readCalls == s.count('r'));
    checkBool("write count describes issued callbacks", result.writeCalls == s.count('w'));
    checkBool("timing calls are accounted", result.clockCalls == s.timeCalls && result.delayCalls == s.count('d'));
    checkBool("legacy lifetime projection valid", result.lifetimeAvailable);
    return result;
}

// Independent expected bus journal for the normal fixture, from the cited
// NVIDIA order and retained policies. This is data, not another executor.
static std::vector<Event> normalJournal()
{
    std::vector<Event> e = {{'r',0x8400f4,0x80000400}, {'r',0x8403c0,0x11223340}, {'w',0x8403c0,0x11223341}};
    for (unsigned i = 0; i < 10; ++i) e.push_back({'r',0x8403c0,0x11223341});
    e.push_back({'d',0,10});
    e.push_back({'r',0x8403c0,0x11223341}); e.push_back({'w',0x8403c0,0x11223340});
    for (unsigned i = 0; i < 10; ++i) e.push_back({'r',0x8403c0,0x11223340});
    const Event resetTail[] = {
        {'r',0x8400f4,0x80000400}, {'r',0x8400f4,0x80000400},
        {'r',0x841668,0x111}, {'w',0x841668,0}, {'r',0x841668,1},
        {'r',0x8400f4,0x80000400}, {'w',0x840084,0x177000a1},
        {'r',0x840040,0x76543210}, {'r',0x840044,0x4321},
        {'r',0x840624,0x10000010}, {'w',0x840624,0x10000090},
        {'w',0x84010c,0}, {'r',0x840600,0xa5a50112}, {'w',0x840600,0xa5a50115}
    };
    e.insert(e.end(), std::begin(resetTail), std::end(resetTail));
    for (unsigned region = 0; region < 2; ++region) {
        e.push_back({'r',0x840118,2});
        e.push_back({'w',0x840110,region == 0 ? 0x34567800u : 0x3456788au});
        e.push_back({'w',0x840128,0x12});
        for (unsigned i = 0; i < (region == 0 ? 137u : 98u); ++i) {
            e.push_back({'r',0x840118,2}); e.push_back({'w',0x840114,i * 256});
            e.push_back({'w',0x84011c,i * 256 + (region == 0 ? 0x100 : 0)});
            e.push_back({'w',0x840118,region == 0 ? 0x614u : 0x600u}); e.push_back({'r',0x840118,2});
        }
    }
    const Event tail[] = {
        {'w',0x841210,0x10}, {'w',0x84119c,1}, {'w',0x841198,3}, {'w',0x841180,1},
        {'w',0x840104,0x100}, {'w',0x840040,0x34567000}, {'w',0x840044,2},
        {'r',0x840100,0x40}, {'w',0x840130,2}, {'r',0x840100,0x50},
        {'r',0x840040,0}, {'r',0x840044,0x4321}
    };
    e.insert(e.end(), std::begin(tail), std::end(tail));
    return e;
}

static void testNormal(const Fixture &f)
{
    Sim s; const auto beforeBlob = f.blob; const auto beforeImage = f.image;
    const auto r = run(f, s, NV_GSP_SEC2_RUN_OBSERVED_COMPLETE);
    const auto expected = normalJournal();
    checkBool("whole normal bus journal length", s.journal.size() == expected.size());
    for (std::size_t i = 0; i < expected.size() && i < s.journal.size(); ++i) {
        const auto &a = s.journal[i]; const auto &b = expected[i];
        const bool matches = a.kind == b.kind && a.reg == b.reg && a.value == b.value;
        if (!matches) std::printf("  journal[%zu] %c %x=%x expected %c %x=%x\n", i,a.kind,a.reg,a.value,b.kind,b.reg,b.value);
        checkBool("ordered read/write/delay event", matches);
    }
    checkBool("entire plan traversed", r.nextStep == f.plan.stepCount && r.state == NV_GSP_SEC2_RUN_COMPLETED);
    checkBool("both DMA regions issued and independently observed idle", r.dmaCommandsIssued == 235 && r.dmaIdleObserved == 235 && r.firmwareLoadComplete);
    checkBool("start issuance is recorded separately from halt observation", r.startIssued && r.haltObserved && r.haltWithinBudget);
    checkBool("ordered mailbox evidence present", r.mailbox0Available && r.mailbox1Available && r.mailbox0Step < r.mailbox1Step);
    checkBool("legacy success derives from observations", r.successAvailable && r.lifetime.terminalSuccess);
    checkBool("success retention policy consumes idle/halt/readback evidence", !r.retainFirmware && !r.retainWprMeta && !r.quarantineSec2);
    checkBool("no backing is released or GPU authority granted by the runner", !r.lifetime.runtimeWriteAuthorized && !r.lifetime.retryAuthorized);
    checkBool("source/private firmware unchanged", beforeBlob == f.blob && beforeImage == f.image);
    checkBool("no unexplained fault published", r.faultStepIndex == NV_GSP_SEC2_RUN_NO_STEP);
}

static void testFreshFacts(const Fixture &f)
{
    Sim s; auto io = s.io(); auto timing = s.timing(); auto limits = budget(f);
    NVGspBooterSec2RunResult r = {};
    r.lateFacts = {true, 0, true, 0, true, 0}; // stale: would wrongly skip BCR and select CPUCTL
    r.haltWithinBudget = r.haltObserved = r.mailbox0Available = r.mailbox1Available = true;
    checkStatus("caller-seeded output facts ignored", nvGspRunBooterSec2(&f.plan, &io, &timing, &limits, &r), NV_GSP_SEC2_RUN_OBSERVED_COMPLETE);
    checkBool("BCR uses the named fresh read", r.lateFacts.afterResetBcr == 0x111 && s.count('w',0x841668) == 1);
    checkBool("CPU alias uses the named fresh read", r.lateFacts.beforeStartCpuctl == 0x40 && s.count('w',0x840130) == 1 && !s.count('w',0x840100));
    Sim second; second.riscvEnabled = false; second.aliasEnabled = false;
    io = second.io(); timing = second.timing();
    checkStatus("second attempt resets all facts", nvGspRunBooterSec2(&f.plan, &io, &timing, &limits, &r), NV_GSP_SEC2_RUN_OBSERVED_COMPLETE);
    checkBool("skipped BCR does not inherit a successful prior read", !r.lateFacts.afterResetBcrRead && !second.count('r',0x841668) && !second.count('w',0x841668));
    checkBool("alias-disabled uses CPUCTL, never stale alias state", r.lateFacts.beforeStartCpuctl == 0 && second.count('w',0x840100) == 1 && !second.count('w',0x840130));
    Sim falcon; falcon.regs[0x841668] = 1;
    const auto already = run(f, falcon, NV_GSP_SEC2_RUN_OBSERVED_COMPLETE);
    checkBool("already Falcon reads but does not write/poll BCR", already.lateFacts.afterResetBcr == 1 && falcon.count('r',0x841668) == 1 && !falcon.count('w',0x841668));
    auto mutablePlan = f.plan; Sim mutate; mutate.mutateInputPlan = &mutablePlan;
    io = mutate.io(); timing = mutate.timing();
    checkStatus("plan snapshot cannot be changed by later callbacks", nvGspRunBooterSec2(&mutablePlan, &io, &timing, &limits, &r), NV_GSP_SEC2_RUN_OBSERVED_COMPLETE);
    checkBool("input really changed while owned snapshot completed", mutablePlan.stepCount == 0 && r.nextStep == f.plan.stepCount);
}

static void testWaits(const Fixture &f)
{
    Sim ready; ready.resetReady = false;
    const auto nonfatal = run(f, ready, NV_GSP_SEC2_RUN_OBSERVED_COMPLETE);
    checkBool("RESET_READY limit is nonfatal", nonfatal.resetReadyLimitReached == 1 && ready.started);
    checkBool("RESET_READY delay clamped to its 150 us budget", ready.journal.size() > 2 && ready.journal[1].kind == 'd' && ready.journal[1].value == 150);
    Sim core; core.coreSwitchCompletes = false;
    const auto coreFail = run(f, core, NV_GSP_SEC2_RUN_ERR_POLL_LIMIT);
    checkBool("core wait stops at exact register", coreFail.faultStep.reg == 0x841668 && coreFail.lastWaitStop == NV_GSP_SEC2_WAIT_DEADLINE);
    checkBool("core failure submits no DMA", !coreFail.dmaCommandsIssued && coreFail.quarantineSec2 && !coreFail.retainFirmware);
    Sim scrub; scrub.scrubStuck = true;
    const auto scrubFail = run(f, scrub, NV_GSP_SEC2_RUN_ERR_POLL_LIMIT);
    checkBool("scrub failure precedes late capture and DMA", !scrubFail.lateFacts.afterResetHwcfg2Read && !scrubFail.dmaCommandsIssued);
    Sim full; full.fullInitially = true;
    const auto noSubmit = run(f, full, NV_GSP_SEC2_RUN_ERR_POLL_LIMIT);
    checkBool("FULL blocks even when IDLE is set", noSubmit.faultValue == 3 && noSubmit.faultStep.mask == 1 && !noSubmit.dmaCommandsIssued);
    checkBool("permanent FULL is bounded", noSubmit.lastWaitIterations == 3 && noSubmit.lastWaitElapsedUs == 2000000);
    checkBool("no imaginary DMA recovery event before first submission", !noSubmit.recoveryAvailable && !noSubmit.retainFirmware);
    Sim busy; busy.dmaStuck = true;
    const auto inFlight = run(f, busy, NV_GSP_SEC2_RUN_ERR_POLL_LIMIT);
    checkBool("not-full is not retirement", inFlight.dmaCommandsIssued == 1 && !inFlight.dmaIdleObserved && inFlight.faultStep.mask == 2);
    checkBool("DMA uncertainty quarantines firmware backing", inFlight.retainFirmware && inFlight.quarantineFirmware && !inFlight.retainWprMeta);
    checkBool("DMA timeout matches the existing recovery contract", inFlight.recoveryAvailable && inFlight.recovery.event == NV_GSP_BOOTER_RECOVERY_EVENT_FIRMWARE_DMA_TIMEOUT);
    Sim laterFull; laterFull.fullAfterFirst = true;
    const auto retired = run(f, laterFull, NV_GSP_SEC2_RUN_ERR_POLL_LIMIT);
    checkBool("observed IDLE can retire issued prefix without completing load", retired.dmaCommandsIssued == 1 && retired.dmaIdleObserved == 1 && !retired.firmwareLoadComplete);
    checkBool("issued-prefix retirement is backed by an idle read", !retired.retainFirmware && retired.recoveryAvailable && retired.recovery.laterDmaIdleRetirementObserved);
}

static void testHaltAndReadback(const Fixture &f)
{
    Sim timeout; timeout.haltStuck = true;
    const auto timed = run(f, timeout, NV_GSP_SEC2_RUN_ERR_HALT_LIMIT);
    checkBool("halt timeout still reads both mailboxes", timed.mailbox0Attempted && timed.mailbox1Attempted && timed.mailbox0Value == 0);
    checkBool("zero mailbox does not override unproven halt", !timed.haltWithinBudget && !timed.successAvailable && timed.retainWprMeta && timed.quarantineWprMeta);
    checkBool("failure diagnostics survive later successful reads", timed.faultStep.reg == 0x840100 && timed.lastRegister == 0x840044 && timed.faultValue == 0x40);
    checkBool("halt recovery retains WPR, not retired DMA source", timed.recoveryAvailable && !timed.retainFirmware && timed.lifetime.terminalFailure);
    Sim failure; failure.booterStatus = 7;
    const auto failed = run(f, failure, NV_GSP_SEC2_RUN_ERR_MAILBOX);
    checkBool("mailbox0 failure is actionable, not mailbox1 diagnostic", failed.faultValue == 7 && failed.faultReadAvailable && failed.faultStep.reg == 0x840040);
    checkBool("halt does not release metadata after Booter error", failed.haltWithinBudget && failed.quarantineWprMeta && failed.recoveryAvailable);
    Sim drop; drop.dropStart = true;
    const auto dropped = run(f, drop, NV_GSP_SEC2_RUN_ERR_HALT_LIMIT);
    checkBool("callback return is issuance, not CPU-start acknowledgement", dropped.startIssued && !drop.started && !dropped.haltObserved && dropped.retainWprMeta);
    Sim late; late.lateHaltSample = true;
    const auto over = run(f, late, NV_GSP_SEC2_RUN_ERR_HALT_LIMIT);
    checkBool("late readable halt is recorded separately from within-budget proof", over.haltObserved && !over.haltWithinBudget && over.lastWaitElapsedUs == 2000001);
    checkBool("late halt cannot release WPR despite zero mailbox", over.mailbox0Value == 0 && over.retainWprMeta);

    const auto zeroLowWord = fixture(0x200000000ull);
    Sim stale; stale.initiallyHalted = stale.dropStart = true;
    const auto ambiguous = run(zeroLowWord, stale, NV_GSP_SEC2_RUN_ERR_EVIDENCE);
    checkBool("unchanged HALTED and zero mailbox cannot retire WPR after a dropped start",
              ambiguous.haltWithinBudget && ambiguous.mailbox0Value == 0 && !stale.started &&
              !ambiguous.successAvailable && ambiguous.retainWprMeta && ambiguous.quarantineWprMeta);
    Sim running; running.initiallyHalted = running.sampleRunningBeforeHalt = true;
    const auto completed = run(zeroLowWord, running, NV_GSP_SEC2_RUN_OBSERVED_COMPLETE);
    checkBool("a running sample followed by halt and success can retire WPR",
              completed.runningObservedAfterStart && completed.successAvailable && !completed.retainWprMeta);

    Sim fast; fast.initiallyHalted = true;
    const auto fastCompleted = run(f, fast, NV_GSP_SEC2_RUN_OBSERVED_COMPLETE);
    checkBool("verified nonzero argument permits completion before the first poll",
              !fastCompleted.runningObservedAfterStart && fastCompleted.successAvailable && !fastCompleted.retainWprMeta);
    Sim noStart; noStart.initiallyHalted = noStart.dropStart = true;
    const auto unchanged = run(f, noStart, NV_GSP_SEC2_RUN_ERR_EVIDENCE);
    checkBool("unchanged nonzero mailbox remains an argument rather than a firmware status",
              unchanged.haltWithinBudget && unchanged.mailbox0Value == f.plan.sequence.mailbox0Input &&
              unchanged.quarantineWprMeta && !unchanged.recoveryAvailable);
    for (NVU32 reg : {0x840040u, 0x840044u}) {
        Sim droppedMailbox;
        droppedMailbox.initiallyHalted = droppedMailbox.dropStart = true;
        droppedMailbox.regs[reg] = 0;
        droppedMailbox.droppedWriteReg = reg;
        const auto rejected = run(f, droppedMailbox, NV_GSP_SEC2_RUN_ERR_EVIDENCE);
        checkBool("an unverified argument refuses before STARTCPU and retains WPR",
                  rejected.faultStep.reg == reg && rejected.faultReadAvailable && rejected.faultValue == 0 &&
                  !rejected.startIssued && !droppedMailbox.startWrites && rejected.quarantineWprMeta);
    }
}

static void testUnavailable(const Fixture &f)
{
    Sim reset; reset.unavailableReg = 0x8400f4;
    const auto first = run(f, reset, NV_GSP_SEC2_RUN_ERR_READ);
    checkBool("all-ones RESET_READY does not permit a write", !first.writeCalls && !first.resetReadyLimitReached);
    Sim rmw; rmw.unavailableReg = 0x840624;
    const auto r = run(f, rmw, NV_GSP_SEC2_RUN_ERR_READ);
    checkBool("unavailable RMW never stores", !rmw.count('w',0x840624) && rmw.regs[0x840624] == 0x10000010 && !r.dmaCommandsIssued);
    checkBool("unavailable RMW reports register/value without availability", r.faultStep.reg == 0x840624 && r.faultValue == 0xffffffff && !r.faultReadAvailable);
    Sim dma; dma.unavailableReg = 0x840118; dma.unavailableWhen = Sim::AFTER_DMA;
    const auto d = run(f, dma, NV_GSP_SEC2_RUN_ERR_READ);
    checkBool("unavailable idle preserves pending DMA reference", d.dmaCommandsIssued == 1 && !d.dmaIdleObserved && d.quarantineFirmware);
    Sim halt; halt.unavailableReg = 0x840100; halt.unavailableWhen = Sim::AFTER_START;
    const auto h = run(f, halt, NV_GSP_SEC2_RUN_ERR_READ);
    checkBool("unavailable halt remains failure through planned readback", h.mailbox0Available && h.mailbox1Available && !h.haltObserved && h.retainWprMeta);
    Sim m0; m0.unavailableReg = 0x840040; m0.unavailableWhen = Sim::AFTER_START;
    const auto a = run(f, m0, NV_GSP_SEC2_RUN_ERR_READ);
    checkBool("bad mailbox0 still gets mailbox1 diagnostic", !a.mailbox0Available && a.mailbox1Available && a.mailbox1Value == 0x4321);
    checkBool("legacy projection never fabricates missing first read", !a.progress.mailbox0Observed && !a.progress.mailbox1Observed && a.retainWprMeta);
    Sim m1; m1.unavailableReg = 0x840044; m1.unavailableWhen = Sim::AFTER_START;
    const auto b = run(f, m1, NV_GSP_SEC2_RUN_ERR_READ);
    checkBool("missing second readback blocks success", b.mailbox0Available && !b.mailbox1Available && !b.successAvailable && b.quarantineWprMeta);
}

static void testClocks(const Fixture &f)
{
    Sim delay; delay.freezeClock = true;
    const auto d = run(f, delay, NV_GSP_SEC2_RUN_ERR_DELAY_LIMIT);
    checkBool("non-advancing delay bounded before reset release", d.lastWaitIterations == 8 && d.lastWaitElapsedUs == 0 && !delay.releaseSeen && !d.dmaCommandsIssued);
    Sim frozen; frozen.freezeAfterDma = true; frozen.dmaStuck = true;
    const auto b = run(f, frozen, NV_GSP_SEC2_RUN_ERR_POLL_LIMIT);
    checkBool("stalled clock cannot make DMA poll infinite", b.lastWaitStop == NV_GSP_SEC2_WAIT_ITERATIONS && b.lastWaitIterations == 8 && b.lastWaitElapsedUs == 0);
    checkBool("iteration limit preserves DMA quarantine", b.quarantineFirmware && !b.startIssued);
    Sim frozenHalt; frozenHalt.freezeAfterStart = true; frozenHalt.haltStuck = true;
    const auto h = run(f, frozenHalt, NV_GSP_SEC2_RUN_ERR_HALT_LIMIT);
    checkBool("halt iteration bound still permits readback", h.lastWaitStop == NV_GSP_SEC2_WAIT_ITERATIONS && h.mailbox0Available && h.mailbox1Available && h.retainWprMeta);
    Sim back; back.clockBackwardsAfterDma = true;
    const auto k = run(f, back, NV_GSP_SEC2_RUN_ERR_CLOCK);
    checkBool("backwards clock cannot retire issued DMA", k.dmaCommandsIssued == 1 && !k.dmaIdleObserved && k.lastClockSample == 0 && k.quarantineFirmware);
    Sim noClock; noClock.clockAvailable = false;
    const auto c = run(f, noClock, NV_GSP_SEC2_RUN_ERR_CLOCK);
    checkBool("unavailable clock before first read has zero device I/O", !c.readCalls && !c.writeCalls);
    Sim after; after.failClockAfterHaltRead = true;
    const auto seen = run(f, after, NV_GSP_SEC2_RUN_ERR_CLOCK);
    checkBool("readable halt remains observed when timestamp fails", seen.haltObserved && !seen.haltWithinBudget && seen.mailbox0Available && seen.retainWprMeta);
    Sim wrap; wrap.now = ~0ull - 5;
    const auto w = run(f, wrap, NV_GSP_SEC2_RUN_ERR_CLOCK);
    checkBool("clock wrap is refused without deadline-addition overflow", !w.dmaCommandsIssued && w.quarantineSec2);
}

static void testPreflightAndDryRun(const Fixture &f)
{
    for (unsigned which = 0; which < 12; ++which) {
        auto plan = f.plan; Sim s; auto io = s.io(); auto timing = s.timing(); auto limits = budget(f);
        NVGspBooterSec2RunStatus expected = NV_GSP_SEC2_RUN_ERR_IO;
        if (which == 0) io.read32 = nullptr;
        if (which == 1) io.write32 = nullptr;
        if (which == 2) timing.nowUs = nullptr;
        if (which == 3) timing.delayUs = nullptr;
        if (which == 4) { limits.pollIntervalUs = 0; expected = NV_GSP_SEC2_RUN_ERR_BUDGET; }
        if (which == 5) { limits.pollIntervalUs = 2000001; expected = NV_GSP_SEC2_RUN_ERR_BUDGET; }
        if (which == 6) { limits.maxWaitIterations = 0; expected = NV_GSP_SEC2_RUN_ERR_BUDGET; }
        if (which == 7) { limits.maxWaitIterations = 1000001; expected = NV_GSP_SEC2_RUN_ERR_BUDGET; }
        if (which == 8) { --limits.maxStepCount; expected = NV_GSP_SEC2_RUN_ERR_BUDGET; }
        if (which == 9) { limits.maxStepCount = 1000001; expected = NV_GSP_SEC2_RUN_ERR_BUDGET; }
        if (which == 10) { ++plan.stepCount; expected = NV_GSP_SEC2_RUN_ERR_PLAN; }
        if (which == 11) { plan.inputs.firmwareDmaAddress++; expected = NV_GSP_SEC2_RUN_ERR_PLAN; }
        NVGspBooterSec2RunResult out; std::memset(&out, 0xa5, sizeof(out));
        unsigned char before[sizeof(out)]; std::memcpy(before, &out, sizeof(out));
        checkStatus("preflight refusal", nvGspRunBooterSec2(&plan, &io, &timing, &limits, &out), expected);
        checkBool("preflight makes no callback", s.journal.empty() && !s.timeCalls);
        checkBool("preflight refusal preserves output", std::memcmp(before, &out, sizeof(out)) == 0);
    }
    Sim dry; auto io = dry.io(false); auto timing = dry.timing(); auto limits = budget(f);
    NVGspBooterSec2RunResult result = {};
    result.startIssued = result.haltWithinBudget = result.successAvailable = true;
    checkStatus("dry-run stop", nvGspRunBooterSec2(&f.plan, &io, &timing, &limits, &result), NV_GSP_SEC2_RUN_WRITES_DISABLED);
    checkBool("dry-run performs zero device or timing callbacks", dry.journal.empty() && !dry.timeCalls);
    checkBool("dry-run is not stale completion", result.state == NV_GSP_SEC2_RUN_STOPPED && !result.startIssued && !result.haltWithinBudget && !result.successAvailable);
    checkBool("dry-run owns no new DMA reference", !result.retainFirmware && !result.retainWprMeta);
    checkStatus("null plan", nvGspRunBooterSec2(nullptr, &io, &timing, &limits, &result), NV_GSP_SEC2_RUN_ERR_ARGUMENT);
    checkStatus("null output", nvGspRunBooterSec2(&f.plan, &io, &timing, &limits, nullptr), NV_GSP_SEC2_RUN_ERR_ARGUMENT);
    auto p = f.plan;
    checkStatus("output cannot overwrite plan", nvGspRunBooterSec2(&p, &io, &timing, &limits,
        reinterpret_cast<NVGspBooterSec2RunResult *>(&p)), NV_GSP_SEC2_RUN_ERR_ALIAS);
    checkBool("aliased preflight leaves plan valid", nvGspBooterSec2Validate(&p) == 0);
}

static void testAccessGuard()
{
    const NVU32 invalid[] = {0, 0x110040, 0x83fffc, 0x840001, 0x841669, 0x844000, 0xffffffff};
    for (NVU32 reg : invalid) {
        Sim s; auto io = s.io(); NVGspBooterSec2RunResult r = {}; NVU32 value = 0;
        checkBool("invalid store address refused", !nvGspBooterSec2RunStore(io, reg, 0, r));
        checkStatus("store guard reason", r.status, NV_GSP_SEC2_RUN_ERR_ADDRESS);
        r = {};
        checkBool("invalid read address refused", !nvGspBooterSec2RunRead(io, reg, &value, r));
        checkBool("address guards make zero I/O callbacks", s.journal.empty());
    }
    Sim s; auto io = s.io(false); NVGspBooterSec2RunResult r = {};
    checkBool("per-store permission gate, independently of runner preflight", !nvGspBooterSec2RunStore(io, 0x8403c0, 1, r));
    checkStatus("permission guard reason", r.status, NV_GSP_SEC2_RUN_WRITES_DISABLED);
    io = s.io(); r = {};
    checkBool("GSP RISC-V start value banned on SEC2", !nvGspBooterSec2RunStore(io, 0x841668, 0x111, r));
    checkStatus("BCR value guard reason", r.status, NV_GSP_SEC2_RUN_ERR_WRITE_VALUE);
    r = {};
    checkBool("non-STARTCPU control value banned", !nvGspBooterSec2RunStore(io, 0x840130, 0x40, r));
    checkBool("forbidden values cause zero writes", s.journal.empty());
    r = {};
    checkBool("valid final SEC2 dword fits aperture guard", nvGspBooterSec2RunStore(io, 0x843ffc, 0, r));
    checkBool("guard counts callback issuance only", r.writeCalls == 1 && !r.startIssued && !r.haltObserved);
    for (int status = 0; status < NV_GSP_SEC2_RUN_STATUS_LIMIT; ++status)
        checkBool("all statuses have actionable names", std::strcmp(nvGspBooterSec2RunStatusName(
            static_cast<NVGspBooterSec2RunStatus>(status)), "unknown") != 0);
}

int main()
{
    const auto f = fixture();
    if (!f.blob.empty() && f.plan.valid) {
        testNormal(f);
        testFreshFacts(f);
        testWaits(f);
        testHaltAndReadback(f);
        testUnavailable(f);
        testClocks(f);
        testPreflightAndDryRun(f);
        testAccessGuard();
    }
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
