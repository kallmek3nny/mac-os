// SPDX-License-Identifier: MIT
// Synthetic V3 format fixture and journalled register model, never hardware.
// The production parser/preparer/plan/runner are all exercised. The available
// real VBIOS is truncated and cannot provide an authenticated FWSEC image.
#include "NVGspFwsecFrtsRunner.hpp"
#include "nv_fwsec_test_fixture.hpp"

#include <cstdio>
#include <cstring>
#include <iterator>
#include <map>
#include <vector>

static int gChecks = 0;
static int gFailures = 0;

static void checkBool(const char *name, bool value)
{
    ++gChecks;
    if (!value) { ++gFailures; std::printf("FAIL: %s\n", name); }
}

static void checkStatus(const char *name, NVFwsecFrtsRunStatus got, NVFwsecFrtsRunStatus want)
{
    ++gChecks;
    if (got != want) {
        ++gFailures;
        std::printf("FAIL: %s: %s, expected %s\n", name, nvFwsecFrtsRunStatusName(got), nvFwsecFrtsRunStatusName(want));
    }
}

using Fixture = fwsec_test::Fixture;

static Fixture fixture()
{
    return fwsec_test::make(checkBool);
}

struct Event { char kind; NVU32 reg, value; };

struct Sim {
    std::map<NVU32,NVU32> regs = {{0x1103c0,0x11223340}, {0x111668,0x111},
        {0x110624,0x10000010}, {0x110600,0xa5a50112}};
    std::vector<Event> journal;
    NVGspWprU64 now = 100;
    NVGspWprU64 timeCalls = 0;
    bool ready = true, riscv = true, alias = true, released = false, switched = false;
    bool scrubStuck = false, coreStuck = false, fullInitially = false, busy = false, busyDmem = false;
    NVU32 fullAfter = 0, commands = 0, dataCommands = 0, startWrites = 0;
    bool deliveredStart = false, dropStart = false, haltStuck = false;
    bool freezeAfterDma = false, freezeAfterStart = false, clockBackwards = false, clockMissing = false;
    bool clockMissingAfterHaltRead = false, haltRead = false;
    NVU32 haltReadCost = 0;
    NVU32 scratch = 0xffff, hi = 0x10, lo = 0x0123400f;
    NVU32 unavailableReg = 0xffffffffu;
    enum When { ALWAYS, AFTER_DMA, AFTER_START } unavailableWhen = ALWAYS;
    NVFwsecFrtsExecPlan *mutatePlan = nullptr;
    NVGspBootIo *mutateIo = nullptr;
    NVGspRunTiming *mutateTiming = nullptr;
    NVGspRunBudget *mutateBudget = nullptr;

    static NVU32 read(void *ctx, NVU32 reg)
    {
        auto &s = *static_cast<Sim *>(ctx);
        NVU32 value = s.regs[reg];
        if (reg == 0x1100f4) value = (s.ready ? 0x80000000u : 0u) | (s.riscv ? 0x400u : 0u) |
            (s.scrubStuck && s.released ? 0x1000u : 0u);
        if (reg == 0x111668 && s.switched && !s.coreStuck) value = 1;
        if (reg == 0x110118) {
            if (s.fullInitially || (s.fullAfter && s.commands >= s.fullAfter)) value = 3;
            else value = (s.commands && (s.busy || (s.busyDmem && s.dataCommands))) ? 0u : 2u;
        }
        if (reg == 0x110100) {
            value = s.alias ? 0x40u : 0u;
            if (s.deliveredStart) {
                value |= s.haltStuck ? 0u : 0x10u;
                s.haltRead = true;
                s.now += s.haltReadCost;
            }
        }
        if (reg == 0x1438) value = s.scratch;
        if (reg == 0x1fa828) value = s.hi;
        if (reg == 0x1fa824) value = s.lo;
        if (reg == s.unavailableReg && (s.unavailableWhen == ALWAYS ||
            (s.unavailableWhen == AFTER_DMA && s.commands) ||
            (s.unavailableWhen == AFTER_START && s.startWrites))) value = 0xffffffff;
        s.journal.push_back({'r',reg,value});
        return value;
    }

    static void write(void *ctx, NVU32 reg, NVU32 value)
    {
        auto &s = *static_cast<Sim *>(ctx);
        s.journal.push_back({'w',reg,value}); s.regs[reg] = value;
        if (reg == 0x1103c0) {
            if (!(value & 1)) s.released = true;
            if (s.mutatePlan) { s.mutatePlan->stepCount = 0; s.mutatePlan = nullptr; }
            if (s.mutateIo) { s.mutateIo->read32 = nullptr; s.mutateIo->write32 = nullptr; s.mutateIo->allowWrites = false; s.mutateIo = nullptr; }
            if (s.mutateTiming) { s.mutateTiming->nowUs = nullptr; s.mutateTiming = nullptr; }
            if (s.mutateBudget) { s.mutateBudget->maxWaitIterations = 0; s.mutateBudget = nullptr; }
        }
        if (reg == 0x111668) s.switched = true;
        if (reg == 0x110118) { ++s.commands; if (!(value & 0x10)) ++s.dataCommands; }
        if (reg == 0x110100 || reg == 0x110130) { ++s.startWrites; if (!s.dropStart) s.deliveredStart = true; }
    }

    static bool time(void *ctx, unsigned long long *out)
    {
        auto &s = *static_cast<Sim *>(ctx); ++s.timeCalls;
        if (s.clockMissing || (s.clockMissingAfterHaltRead && s.haltRead)) return false;
        *out = s.clockBackwards && s.commands ? 0 : s.now;
        return true;
    }

    static void delay(void *ctx, NVU32 us)
    {
        auto &s = *static_cast<Sim *>(ctx); s.journal.push_back({'d',0,us});
        if (!(s.freezeAfterDma && s.commands) && !(s.freezeAfterStart && s.startWrites)) s.now += us;
    }

    NVGspBootIo io(bool allow = true) { return {read,write,this,allow}; }
    NVGspRunTiming timing() { return {time,delay,this}; }
    unsigned count(char kind, NVU32 reg = 0xffffffffu) const
    {
        unsigned n = 0;
        for (const auto &e : journal) if (e.kind == kind && (reg == 0xffffffffu || e.reg == reg)) ++n;
        return n;
    }
    unsigned resultReads() const { return count('r',0x1438) + count('r',0x1fa828) + count('r',0x1fa824); }
};

static NVGspRunBudget budget(const Fixture &f) { return {500,8,f.plan.stepCount}; }

static NVFwsecFrtsRunResult run(const Fixture &f, Sim &s, NVFwsecFrtsRunStatus expected)
{
    auto io = s.io(); auto timing = s.timing(); auto limits = budget(f); NVFwsecFrtsRunResult r = {};
    checkStatus("runner status", nvFwsecFrtsRun(&f.plan, &io, &timing, &limits, &r), expected);
    checkStatus("published status", r.status, expected);
    checkBool("callback journal accounting", r.readCalls == s.count('r') && r.writeCalls == s.count('w') &&
        r.delayCalls == s.count('d') && r.clockCalls == s.timeCalls);
    checkBool("no mailbox access on any path", !s.count('r',0x110040) && !s.count('r',0x110044) &&
        !s.count('w',0x110040) && !s.count('w',0x110044));
    return r;
}

static std::vector<Event> expectedJournal()
{
    std::vector<Event> g = {{'r',0x1100f4,0x80000400},{'r',0x1103c0,0x11223340},{'w',0x1103c0,0x11223341}};
    for (unsigned i = 0; i < 10; ++i) g.push_back({'r',0x1103c0,0x11223341});
    g.push_back({'r',0x1103c0,0x11223341}); g.push_back({'w',0x1103c0,0x11223340});
    for (unsigned i = 0; i < 10; ++i) g.push_back({'r',0x1103c0,0x11223340});
    const Event reset[] = {{'r',0x1100f4,0x80000400},{'r',0x1100f4,0x80000400},{'r',0x111668,0x111},
        {'w',0x111668,0},{'r',0x111668,1},{'w',0x110084,0x177000a1},{'r',0x110624,0x10000010},
        {'w',0x110624,0x10000090},{'w',0x11010c,0},{'r',0x110600,0xa5a50112},{'w',0x110600,0xa5a50115}};
    g.insert(g.end(), std::begin(reset), std::end(reset));
    for (unsigned region = 0; region < 2; ++region) {
        g.push_back({'r',0x110118,2}); g.push_back({'w',0x110110,region == 0 ? 0x34567700u : 0x34567802u});
        g.push_back({'w',0x110128,0x12});
        for (unsigned b = 0; b < (region == 0 ? 2u : 6u); ++b) {
            g.push_back({'r',0x110118,2}); g.push_back({'w',0x110114,b * 256 + (region == 0 ? 0x200 : 0)});
            g.push_back({'w',0x11011c,b * 256 + (region == 0 ? 0x10000 : 0)});
            g.push_back({'w',0x110118,region == 0 ? 0x614u : 0x600u});
        }
        g.push_back({'r',0x110118,2}); // ONE retirement wait for the whole region
    }
    const Event tail[] = {{'w',0x111210,0x300},{'w',0x11119c,0x1357},{'w',0x111198,9},{'w',0x111180,1},
        {'w',0x110104,0x10000},{'r',0x110100,0x40},{'w',0x110130,2},{'r',0x110100,0x50},
        {'r',0x1438,0xffff},{'r',0x1fa828,0x10},{'r',0x1fa824,0x0123400f}};
    g.insert(g.end(), std::begin(tail), std::end(tail));
    return g;
}

static void testNormal(const Fixture &f)
{
    Sim s; const auto rom = f.rom; const auto image = f.image;
    const auto r = run(f, s, NV_FWSEC_RUN_OBSERVED_COMPLETE); const auto expected = expectedJournal();
    checkBool("exact complete journal length", s.journal.size() == 87 && expected.size() == 87);
    for (std::size_t i = 0; i < expected.size() && i < s.journal.size(); ++i) {
        const auto &a = s.journal[i]; const auto &b = expected[i];
        const bool good = a.kind == b.kind && a.reg == b.reg && a.value == b.value;
        if (!good) std::printf("  journal[%zu] %c %x=%x expected %c %x=%x\n",i,a.kind,a.reg,a.value,b.kind,b.reg,b.value);
        checkBool("source-ordered callback operation", good);
    }
    checkBool("one sequence, no extra reset/delay policy", r.nextStep == 83 && r.writeCalls == 41 && r.readCalls == 46 && !r.delayCalls);
    checkBool("issued DMA and region retirement are distinct", r.dmaCommandsIssued == 8 && r.dmaCommandsRetired == 8 &&
        r.imemCommandsIssued == 2 && r.dmemCommandsIssued == 6 && r.imemIdleObserved && r.dmemIdleObserved);
    checkBool("validated halt precedes all three result reads", r.startIssued && r.haltWithinBudget && r.resultReadCount == 3 && r.completion == NV_FWSEC_COMPLETION_OK);
    checkBool("success retains no unproven image references", !r.retainFirmware && !r.quarantineFirmware && !r.frtsStateUnproven);
    checkBool("source and private firmware are immutable", f.rom == rom && f.image == image);
}

static void testLateFactsAndSnapshots(const Fixture &f)
{
    Sim s; auto io = s.io(); auto timing = s.timing(); auto limits = budget(f); NVFwsecFrtsRunResult r = {};
    r.lateFacts = {true,0,true,0,true,0}; r.startIssued = r.haltWithinBudget = true;
    checkStatus("stale output facts ignored", nvFwsecFrtsRun(&f.plan,&io,&timing,&limits,&r), NV_FWSEC_RUN_OBSERVED_COMPLETE);
    checkBool("fresh BCR capture controls switch", r.lateFacts.bcr == 0x111 && s.count('w',0x111668) == 1);
    checkBool("fresh CPUCTL capture selects alias", r.lateFacts.cpuctl == 0x40 && s.count('w',0x110130) == 1);
    Sim second; second.riscv = false; second.alias = false; second.now = 1;
    io = second.io(); timing = second.timing();
    checkStatus("new attempt resets facts and clock", nvFwsecFrtsRun(&f.plan,&io,&timing,&limits,&r), NV_FWSEC_RUN_OBSERVED_COMPLETE);
    checkBool("disabled RISC-V requires no BCR access", !r.lateFacts.bcrRead && !second.count('r',0x111668) && !second.count('w',0x111668));
    checkBool("non-alias start does not inherit earlier alias", second.count('w',0x110100) == 1 && !second.count('w',0x110130));
    Sim falcon; falcon.regs[0x111668] = 1;
    const auto a = run(f, falcon, NV_FWSEC_RUN_OBSERVED_COMPLETE);
    checkBool("already Falcon skips write and VALID wait", a.lateFacts.bcr == 1 && falcon.count('r',0x111668) == 1 && !falcon.count('w',0x111668));
    auto plan = f.plan; Sim mutate; io = mutate.io(); timing = mutate.timing(); limits = budget(f);
    mutate.mutatePlan = &plan; mutate.mutateIo = &io; mutate.mutateTiming = &timing; mutate.mutateBudget = &limits;
    checkStatus("stable snapshots survive caller mutation", nvFwsecFrtsRun(&plan,&io,&timing,&limits,&r), NV_FWSEC_RUN_OBSERVED_COMPLETE);
    checkBool("mutation really occurred after snapshot", !plan.stepCount && !io.write32 && !timing.nowUs && !limits.maxWaitIterations);
}

static void testWaitsAndPartialDma(const Fixture &f)
{
    Sim ready; ready.ready = false;
    const auto r = run(f, ready, NV_FWSEC_RUN_OBSERVED_COMPLETE);
    checkBool("RESET_READY timeout is explicitly nonfatal", r.resetReadyLimitReached == 1 && ready.journal[1].kind == 'd' && ready.journal[1].value == 150);
    Sim core; core.coreStuck = true;
    const auto c = run(f, core, NV_FWSEC_RUN_ERR_POLL_LIMIT);
    checkBool("core limit precedes DMA", c.faultStep.name == NV_FWSEC_STEP_CORE_VALID && !c.dmaCommandsIssued && c.quarantineGsp);
    Sim scrub; scrub.scrubStuck = true;
    const auto sc = run(f, scrub, NV_FWSEC_RUN_ERR_POLL_LIMIT);
    checkBool("scrub limit precedes late facts", sc.faultStep.name == NV_FWSEC_STEP_SCRUB && !sc.lateFacts.hwcfg2Read && !sc.dmaCommandsIssued);
    Sim full; full.fullInitially = true;
    const auto first = run(f, full, NV_FWSEC_RUN_ERR_POLL_LIMIT);
    checkBool("initial FULL is bounded, not a submission", first.lastWaitIterations == 3 && first.lastWaitElapsedUs == 1000 && !first.dmaCommandsIssued && !first.retainFirmware);
    for (unsigned count : {1u,2u,3u}) {
        Sim partial; partial.fullAfter = count;
        const auto p = run(f, partial, NV_FWSEC_RUN_ERR_POLL_LIMIT);
        checkBool("partial submission count exact", p.dmaCommandsIssued == count && !p.startIssued && !p.firmwareLoadComplete);
        checkBool("only a named region IDLE retires the prefix", p.dmaCommandsRetired == (count == 1 ? 0u : 2u));
        checkBool("incidental IDLE bit in FULL sample grants no retirement", p.faultValue == 3 && p.retainFirmware == (count != 2));
    }
    Sim busy; busy.busy = true;
    const auto b = run(f, busy, NV_FWSEC_RUN_ERR_POLL_LIMIT);
    checkBool("whole IMEM region is issued before its idle wait", b.dmaCommandsIssued == 2 && !b.dmaCommandsRetired && b.quarantineFirmware);
    Sim data; data.busyDmem = true;
    const auto d = run(f, data, NV_FWSEC_RUN_ERR_POLL_LIMIT);
    checkBool("failed DMEM retirement preserves successful IMEM evidence", d.dmaCommandsIssued == 8 && d.dmaCommandsRetired == 2 && d.imemIdleObserved && !d.dmemIdleObserved && d.retainFirmware);
}

static void testResultsAndHalt(const Fixture &f)
{
    Sim halt; halt.haltStuck = true; halt.scratch = 0x10000; halt.hi = 0;
    const auto h = run(f, halt, NV_FWSEC_RUN_ERR_HALT_LIMIT);
    checkBool("failed halt aborts before any result read", !halt.resultReads() && !h.resultReadAttempts && h.faultStep.name == NV_FWSEC_STEP_HALT);
    checkBool("failed start attempt retains image despite load DMA retirement", h.startIssued && h.allIssuedDmaIdleObserved && h.retainFirmware && h.quarantineFirmware && h.frtsStateUnproven);
    Sim drop; drop.dropStart = true;
    const auto dropped = run(f, drop, NV_FWSEC_RUN_ERR_HALT_LIMIT);
    checkBool("callback issuance is not start acknowledgement", dropped.startIssued && !drop.deliveredStart && !dropped.haltObserved && dropped.retainFirmware);
    Sim err; err.scratch = 0x00010000; err.hi = 0; err.lo = 0;
    const auto e = run(f, err, NV_FWSEC_RUN_ERR_FRTS);
    checkBool("scratch error outranks all WPR failures", err.resultReads() == 1 && e.faultStep.reg == 0x1438 && e.faultValue == 0x10000);
    checkBool("application error after halt does not infer release", e.haltWithinBudget && e.quarantineFirmware);
    Sim hi; hi.hi = 0xf; hi.lo = 0;
    const auto high = run(f, hi, NV_FWSEC_RUN_ERR_WPR_HIGH);
    checkBool("zero HI VAL aborts before LO", hi.resultReads() == 2 && !hi.count('r',0x1fa824) && high.completion == NV_FWSEC_COMPLETION_WPR_ABSENT);
    Sim lo; lo.lo = 0x01234010;
    const auto low = run(f, lo, NV_FWSEC_RUN_ERR_WPR_LOW);
    checkBool("LO must match target page", lo.resultReads() == 3 && low.completion == NV_FWSEC_COMPLETION_WPR_MISMATCH && low.retainFirmware);
    Sim late; late.haltReadCost = 1001;
    const auto l = run(f, late, NV_FWSEC_RUN_ERR_HALT_LIMIT);
    checkBool("late HALTED remains observed, not within budget", l.haltObserved && !l.haltWithinBudget && !late.resultReads());
    Sim exact; exact.haltReadCost = 1000;
    const auto at = run(f, exact, NV_FWSEC_RUN_OBSERVED_COMPLETE);
    checkBool("predicate wins exactly at deadline", at.haltWithinBudget && at.lastWaitElapsedUs == 1000);
}

static void testUnavailableAndClock(const Fixture &f)
{
    Sim rmw; rmw.unavailableReg = 0x110624;
    const auto r = run(f, rmw, NV_FWSEC_RUN_ERR_READ);
    checkBool("unavailable RMW refuses before store", !rmw.count('w',0x110624) && rmw.regs[0x110624] == 0x10000010 && !r.dmaCommandsIssued);
    Sim dma; dma.unavailableReg = 0x110118; dma.unavailableWhen = Sim::AFTER_DMA;
    const auto d = run(f, dma, NV_FWSEC_RUN_ERR_READ);
    checkBool("unreadable partial-DMA status quarantines", d.dmaCommandsIssued == 1 && !d.dmaCommandsRetired && d.quarantineFirmware);
    Sim halt; halt.unavailableReg = 0x110100; halt.unavailableWhen = Sim::AFTER_START;
    const auto h = run(f, halt, NV_FWSEC_RUN_ERR_READ);
    checkBool("unreadable halt is not HALTED and gets no result reads", !h.haltObserved && !halt.resultReads() && h.retainFirmware);
    for (NVU32 reg : {0x1438u,0x1fa828u,0x1fa824u}) {
        Sim s; s.unavailableReg = reg;
        const auto e = run(f, s, NV_FWSEC_RUN_ERR_READ);
        checkBool("unreadable result names its register", e.faultStep.reg == reg && !e.faultReadAvailable && e.quarantineFirmware);
        checkBool("result read failure stops later reads", s.resultReads() == (reg == 0x1438 ? 1u : reg == 0x1fa828 ? 2u : 3u));
    }
    Sim frozen; frozen.freezeAfterDma = true; frozen.busy = true;
    const auto fr = run(f, frozen, NV_FWSEC_RUN_ERR_POLL_LIMIT);
    checkBool("stalled clock is bounded by iterations", fr.lastWaitStop == NV_FWSEC_WAIT_ITERATIONS && fr.lastWaitIterations == 8 && !fr.lastWaitElapsedUs && fr.quarantineFirmware);
    Sim frozenHalt; frozenHalt.freezeAfterStart = true; frozenHalt.haltStuck = true;
    const auto fh = run(f, frozenHalt, NV_FWSEC_RUN_ERR_HALT_LIMIT);
    checkBool("stalled halt clock cannot reach results", fh.lastWaitStop == NV_FWSEC_WAIT_ITERATIONS && !frozenHalt.resultReads() && fh.retainFirmware);
    Sim back; back.clockBackwards = true;
    const auto b = run(f, back, NV_FWSEC_RUN_ERR_CLOCK);
    checkBool("backwards clock preserves partial DMA reference", b.dmaCommandsIssued == 1 && !b.dmaCommandsRetired && b.quarantineFirmware);
    Sim absent; absent.clockMissing = true;
    const auto a = run(f, absent, NV_FWSEC_RUN_ERR_CLOCK);
    checkBool("unavailable initial clock causes no device access", !a.readCalls && !a.writeCalls);
    Sim after; after.clockMissingAfterHaltRead = true;
    const auto ah = run(f, after, NV_FWSEC_RUN_ERR_CLOCK);
    checkBool("halt sample remains observed if timestamp fails", ah.haltObserved && !ah.haltWithinBudget && !after.resultReads() && ah.retainFirmware);
    Sim wrap; wrap.now = ~0ull - 5; wrap.busy = true;
    const auto w = run(f, wrap, NV_FWSEC_RUN_ERR_CLOCK);
    checkBool("clock wrap fails closed", w.lastWaitStop == NV_FWSEC_WAIT_CLOCK_ERROR && w.retainFirmware);
}

static void testPreflight(const Fixture &f)
{
    for (unsigned which = 0; which < 14; ++which) {
        auto plan = f.plan; Sim s; auto io = s.io(); auto timing = s.timing(); auto limits = budget(f);
        NVFwsecFrtsRunStatus expected = NV_FWSEC_RUN_ERR_IO;
        if (which == 0) io.read32 = nullptr;
        if (which == 1) io.write32 = nullptr;
        if (which == 2) timing.nowUs = nullptr;
        if (which == 3) timing.delayUs = nullptr;
        if (which == 4) { limits.pollIntervalUs = 0; expected = NV_FWSEC_RUN_ERR_BUDGET; }
        if (which == 5) { limits.pollIntervalUs = 1001; expected = NV_FWSEC_RUN_ERR_BUDGET; }
        if (which == 6) { limits.maxWaitIterations = 0; expected = NV_FWSEC_RUN_ERR_BUDGET; }
        if (which == 7) { limits.maxWaitIterations = 1000001; expected = NV_FWSEC_RUN_ERR_BUDGET; }
        if (which == 8) { --limits.maxStepCount; expected = NV_FWSEC_RUN_ERR_BUDGET; }
        if (which == 9) { limits.maxStepCount = 1000001; expected = NV_FWSEC_RUN_ERR_BUDGET; }
        if (which == 10) { ++plan.stepCount; expected = NV_FWSEC_RUN_ERR_PLAN; }
        if (which == 11) { plan.frtsOffset += 0x20000; expected = NV_FWSEC_RUN_ERR_PLAN; }
        if (which == 12) { plan.prepared.descriptor.descVersion = 2; expected = NV_FWSEC_RUN_ERR_PLAN; }
        if (which == 13) { plan.runtime.waitTimeoutUs = 0; expected = NV_FWSEC_RUN_ERR_PLAN; }
        NVFwsecFrtsRunResult out; std::memset(&out,0xa5,sizeof(out));
        unsigned char before[sizeof(out)]; std::memcpy(before,&out,sizeof(out));
        checkStatus("preflight refusal", nvFwsecFrtsRun(&plan,&io,&timing,&limits,&out), expected);
        checkBool("preflight has zero callbacks", s.journal.empty() && !s.timeCalls);
        checkBool("preflight refusal preserves output", std::memcmp(before,&out,sizeof(out)) == 0);
    }
    Sim s; auto io = s.io(false); auto timing = s.timing(); auto limits = budget(f); NVFwsecFrtsRunResult r = {};
    r.startIssued = r.haltWithinBudget = true; r.resultReadCount = 3;
    checkStatus("disabled writes", nvFwsecFrtsRun(&f.plan,&io,&timing,&limits,&r), NV_FWSEC_RUN_WRITES_DISABLED);
    checkBool("disabled attempt has zero callbacks and fresh evidence", s.journal.empty() && !s.timeCalls && !r.startIssued && !r.resultReadCount && !r.retainFirmware);
    checkStatus("null argument", nvFwsecFrtsRun(nullptr,&io,&timing,&limits,&r), NV_FWSEC_RUN_ERR_ARGUMENT);
    checkStatus("null output", nvFwsecFrtsRun(&f.plan,&io,&timing,&limits,nullptr), NV_FWSEC_RUN_ERR_ARGUMENT);
    auto plan = f.plan;
    checkStatus("aliased output", nvFwsecFrtsRun(&plan,&io,&timing,&limits,reinterpret_cast<NVFwsecFrtsRunResult *>(&plan)), NV_FWSEC_RUN_ERR_ALIAS);
    checkBool("aliased plan unchanged", nvFwsecFrtsExecValidate(&plan) == NV_FWSEC_EXEC_OK);
    const NVGspRunBudget huge = {0xffffffffu,1000000u,1000000u};
    checkBool("worst-case delay accounting cannot overflow", !nvFwsecFrtsRunBudgetValid(huge,1000000u,0xffffffffu));
}

static void testAccessBoundaries(const Fixture &f)
{
    for (NVU32 reg : {0u,0x840040u,0x10fffcu,0x110001u,0x111669u,0x114000u,0xffffffffu,0x110040u,0x110044u}) {
        Sim s; auto io = s.io(); NVFwsecFrtsRunResult r = {}; NVFwsecFrtsExecStep step = {}; NVU32 value = 0;
        step.reg = reg; step.kind = NV_FWSEC_OP_READ;
        checkBool("invalid or mailbox read refused", !nvFwsecFrtsRunRead(io,step,&value,r));
        r = {};
        checkBool("invalid or mailbox write refused", !nvFwsecFrtsRunStore(io,reg,0,r));
        checkBool("boundary refusals make no I/O", s.journal.empty());
    }
    NVFwsecFrtsExecFacts facts = {}; NVFwsecFrtsExecStep step = {};
    for (unsigned i = 0; i < 3; ++i) {
        Sim s; auto io = s.io(); NVFwsecFrtsRunResult r = {}; NVU32 value = 0;
        checkBool("production result read step", nvFwsecFrtsExecutionStep(&f.plan,f.plan.stepCount - 3 + i,&facts,&step) == NV_FWSEC_EXEC_OK);
        checkBool("result read requires own completed halt", !nvFwsecFrtsRunRead(io,step,&value,r));
        checkStatus("early result evidence refusal", r.status, NV_FWSEC_RUN_ERR_EVIDENCE);
        r = {}; r.haltWithinBudget = r.firmwareLoadComplete = r.startIssued = true; r.resultReadCount = i;
        checkBool("exact authorized result read permitted", nvFwsecFrtsRunRead(io,step,&value,r));
        r = {};
        checkBool("result registers can never be written", !nvFwsecFrtsRunStore(io,step.reg,0,r));
        checkBool("only one actual read at boundary", s.count('r') == 1 && !s.count('w'));
        const auto original = step;
        r = {}; step.reg += 4;
        checkBool("neighboring result address not whitelisted", !nvFwsecFrtsRunRead(io,step,&value,r));
        r = {}; step = original; step.kind = NV_FWSEC_OP_POLL_EQUAL;
        checkBool("outside aperture requires exact read kind", !nvFwsecFrtsRunRead(io,step,&value,r));
        r = {}; step = original; step.name = NV_FWSEC_STEP_DMA_IDLE;
        checkBool("outside aperture requires exact step name", !nvFwsecFrtsRunRead(io,step,&value,r));
    }
    Sim s; auto io = s.io(false); NVFwsecFrtsRunResult r = {};
    checkBool("store guard checks allowWrites independently", !nvFwsecFrtsRunStore(io,0x1103c0,1,r));
    io = s.io(); r = {};
    checkBool("RISC-V-start BCR forbidden", !nvFwsecFrtsRunStore(io,0x111668,0x111,r));
    checkStatus("BCR refusal actionable", r.status, NV_FWSEC_RUN_ERR_WRITE_VALUE);
    r = {};
    checkBool("invalid CPUCTL start value forbidden", !nvFwsecFrtsRunStore(io,0x110130,0x40,r));
    checkBool("no forbidden boundary stores", s.journal.empty());
    for (int v = 0; v < NV_FWSEC_RUN_STATUS_LIMIT; ++v)
        checkBool("runner status has name", std::strcmp(nvFwsecFrtsRunStatusName(static_cast<NVFwsecFrtsRunStatus>(v)),"unknown") != 0);
}

int main()
{
    const auto f = fixture();
    if (f.plan.valid) {
        testNormal(f);
        testLateFactsAndSnapshots(f);
        testWaitsAndPartialDma(f);
        testResultsAndHalt(f);
        testUnavailableAndClock(f);
        testPreflight(f);
        testAccessBoundaries(f);
    }
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
