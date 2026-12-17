// SPDX-License-Identifier: MIT
// Production coordinator over synthetic registers/time/mapping declarations.
// Reuses the existing synthetic FWSEC fixture and a read-only real Booter Load
// container. Neither fixture nor callback success is hardware execution proof.
#include "NVGspBootPrefixRunner.hpp"
#include "NVGa107BootInputs.hpp"
#include "nv_fwsec_test_fixture.hpp"
#include "nv_bootloader_test_fixture.hpp"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <vector>

#ifndef NV_FIRMWARE_DIR
#define NV_FIRMWARE_DIR "reference/ga107-firmware"
#endif

static int gChecks = 0, gFailures = 0;
static void checkBool(const char *label, bool good)
{
    ++gChecks;
    if (!good) { ++gFailures; std::printf("FAIL: %s\n", label); }
}
static void checkStatus(const char *label, NVGspBootPrefixStatus got, NVGspBootPrefixStatus want)
{
    ++gChecks;
    if (got != want) { ++gFailures; std::printf("FAIL: %s got=%s expected=%s\n", label, nvGspBootPrefixStatusName(got), nvGspBootPrefixStatusName(want)); }
}

struct Fixture {
    fwsec_test::Fixture fw;
    std::vector<unsigned char> booter, privateBooter;
    NVBootloaderTestFixture bootloader;
    NVGspBooterFuseObservation booterFuse = {};
    NVGspBootPrefixInput input = {};
    NVGspBootPrefixBudget budget = {};
};

static Fixture fixture()
{
    Fixture f; f.fw = fwsec_test::make(checkBool); f.input.fwsec = f.fw.plan;
    auto &b = f.input.bindings;
    if (!f.bootloader.load(NV_FIRMWARE_DIR "/bootloader-570.144.bin")) {
        checkBool("real WPR bootloader fixture loads", false);
        return f;
    }
    b.bootloader = f.bootloader.bind(b.wprImageInput, 0x30000000);
    NVGspGa107WprInput wi = {};
    wi.fbSize = 0x124000000ull; wi.vgaWorkspaceOffset = 0x123500000ull;
    wi.bootloaderSize = f.bootloader.plan.sourceBytes; wi.radix3ElfSize = 0x400000;
    NVGspGa107WprPlan layout = {};
    checkBool("source-backed WPR layout fixture", nvGspPlanGa107ColdBootWpr(&wi, &layout) == NV_GSP_GA107_WPR_POLICY_OK);
    b.wprImageInput.layout = layout.layout;
    b.wprImageInput.framebufferBytes = wi.fbSize;
    b.wprImageInput.radix3ElfGpuAddress = 0x40000000; b.wprImageInput.radix3ElfBytes = wi.radix3ElfSize;
    b.wprImageInput.vgaWorkspaceOffset = wi.vgaWorkspaceOffset;
    b.wprImageInput.vgaWorkspaceBytes = wi.fbSize - wi.vgaWorkspaceOffset;
    checkBool("metadata comes from existing builder", nvGspBuildColdBootWprMeta(&b.wprImageInput, &b.wprMetadata) == NV_GSP_WPR_IMAGE_OK);
    b.wprMetadataDmaAddress = 0x234560000ull; b.wprMetadataMappingBytes = 0x1000;
    b.libosListDmaAddress = 0x345670000ull; b.libosListMappingBytes = 0x1000;
    checkBool("metadata FRTS joins the FWSEC target", b.wprMetadata.frtsOffset == f.input.fwsec.frtsOffset);
    checkBool("complete GSP preparation plan", nvGspPlanGa107BootPrepare(0x177000a1,
        b.libosListDmaAddress, 1000, &f.input.gsp) == NV_GSP_PREP_OK);

    std::ifstream file(NV_FIRMWARE_DIR "/booter_load-570.144.bin", std::ios::binary);
    checkBool("read-only real Booter fixture opened", file.good());
    f.booter.assign(std::istreambuf_iterator<char>(file), {});
    if (f.booter.empty()) return f;
    NVGspBooterHsPlan hs = {};
    checkBool("real Booter container parsed", nvGspPlanBooterHs(f.booter.data(), f.booter.size(), &hs) == 0);
    NVGspBooterFuseObservation obs = {};
    obs.ucodeId = NV_GSP_GA107_BOOTER_HS_UCODE_ID;
    obs.registerOffset = NV_GSP_GA107_SEC2_UCODE_VERSION_BASE_REG +
        (obs.ucodeId - NV_GSP_GA107_SEC2_UCODE_FIRST_ID) * NV_GSP_GA107_SEC2_UCODE_VERSION_STRIDE;
    obs.rawFuse = 0; obs.fuseVersion = nvGspBooterFuseVersionFromMask(0); obs.valid = true;
    f.booterFuse = obs;
    f.privateBooter.resize(hs.firmwareBytes);
    NVGspBooterFusePatchPlan patched = {};
    checkBool("real Booter private copy patched", nvGspBuildObservedBooterPrivateImage(f.booter.data(), f.booter.size(),
        &obs, f.privateBooter.data(), f.privateBooter.size(), &patched) == 0);
    NVGspBooterSec2Inputs runtime = {};
    runtime.firmwareDmaAddress = 0x223456780000ull; runtime.firmwareDmaBytes = f.privateBooter.size();
    runtime.wprMetaDmaBytes = b.wprMetadataMappingBytes; runtime.chipId0 = 0x177000a1;
    runtime.imemCapacityBytes = runtime.dmemCapacityBytes = 0x10000;
    runtime.bareMetalSilicon = runtime.firmwareCoherentSysmem = runtime.firmwareGpuContiguous = runtime.wprMetaGpuContiguous = true;
    checkBool("existing SEC2 execution plan", nvGspPlanGa107BooterSec2(f.booter.data(), f.booter.size(), &obs,
        f.privateBooter.data(), f.privateBooter.size(), b.wprMetadataDmaAddress, &runtime, &f.input.sec2) == 0);
    f.budget.fwsec = {500,8,f.input.fwsec.stepCount};
    f.budget.gsp = {500,8,NV_GSP_BOOT_PREP_STEP_COUNT};
    f.budget.sec2 = {1000000,8,f.input.sec2.stepCount};
    f.budget.maxElapsedUs = 10000000;
    checkStatus("all joins preflight", nvGspBootPrefixValidate(f.input, f.budget), NV_GSP_PREFIX_ACTIVE);
    return f;
}

struct Event { char kind; NVU32 reg, value; };
struct Sim {
    std::map<NVU32,NVU32> regs = {{0x1103c0,0xa5a50020},{0x111668,0x111},
        {0x110624,0x10000010},{0x110600,0xa5a50112},
        {0x8403c0,0x55660002},{0x841668,0x111},{0x840624,0x90},{0x840600,0x115}};
    std::vector<Event> journal;
    unsigned long long now = 100;
    unsigned timeCalls = 0, gspAsserts = 0, fwDma = 0, secDma = 0;
    bool fwStarted = false, secStarted = false, fwResultsDone = false;
    bool fwDmaBusy = false, fwHaltStuck = false, gspScrubStuck = false, gspReadUnavailable = false;
    bool secDmaBusy = false, secHaltStuck = false, freezeGspClock = false, addEngineBit = false;
    bool gspReadyMissing = false, clockUnavailable = false;
    NVU32 slowReadRegister = 0;
    bool slowGspPrepare = false;
    NVU32 fwError = 0, secError = 0;
    NVU32 initialWprHigh = 0, initialWprLow = 0;
    enum Jump { NONE, AFTER_FW, AFTER_BCR, AFTER_MB0, AFTER_MB1, AFTER_SEC2 } jump = NONE;
    NVGspBootPrefixInput *mutateInput = nullptr;
    NVGspBootIo *mutateIo = nullptr;
    NVGspBootPrefixBudget *mutateBudget = nullptr;

    static NVU32 read(void *ctx, NVU32 reg)
    {
        auto &s = *static_cast<Sim *>(ctx); NVU32 value = s.regs[reg];
        if (reg == s.slowReadRegister || (s.slowGspPrepare && s.fwResultsDone && reg == 0x1103c0)) s.now += 101;
        if (reg == 0x1100f4) value = (s.fwResultsDone && s.gspReadyMissing ? 0u : 0x80000000u) | 0x400u |
            (s.fwResultsDone && s.gspAsserts >= 2 && s.gspScrubStuck ? 0x1000u : 0u);
        if (reg == 0x8400f4) value = 0x80000400;
        if ((reg == 0x111668 || reg == 0x841668) && value == 0) value = 1;
        if (reg == 0x110118) value = s.fwDma && s.fwDmaBusy ? 0u : 2u;
        if (reg == 0x840118) value = s.secDma && s.secDmaBusy ? 0u : 2u;
        if (reg == 0x110100) value = 0x40u | (s.fwStarted && !s.fwHaltStuck ? 0x10u : 0u);
        if (reg == 0x840100) value = 0x40u | (s.secStarted && !s.secHaltStuck ? 0x10u : 0u);
        if (reg == 0x1438) value = s.fwError << 16;
        if (reg == 0x1fa828) value = s.fwStarted ? 0x10 : s.initialWprHigh;
        if (reg == 0x1fa824) {
            value = s.fwStarted ? 0x0123400f : s.initialWprLow;
            if (s.fwStarted) {
                s.fwResultsDone = true;
                if (s.jump == AFTER_FW) s.now = 50;
            }
        }
        if (reg == 0x1103c0 && s.fwResultsDone && s.gspReadUnavailable) value = 0xffffffff;
        if (reg == 0x840044 && s.secStarted && s.jump == AFTER_SEC2) s.now = 50;
        s.journal.push_back({'r',reg,value}); return value;
    }
    static void write(void *ctx, NVU32 reg, NVU32 value)
    {
        auto &s = *static_cast<Sim *>(ctx); s.journal.push_back({'w',reg,value}); s.regs[reg] = value;
        if (reg == 0x1103c0 && (value & 1)) {
            ++s.gspAsserts;
            if (s.gspAsserts == 2 && s.addEngineBit) s.regs[reg] |= 0x80;
            if (s.mutateInput) { s.mutateInput->sec2.stepCount = 0; s.mutateInput = nullptr; }
            if (s.mutateIo) { s.mutateIo->write32 = nullptr; s.mutateIo->allowWrites = false; s.mutateIo = nullptr; }
            if (s.mutateBudget) { s.mutateBudget->sec2.maxWaitIterations = 0; s.mutateBudget = nullptr; }
        }
        if (reg == 0x110118) ++s.fwDma;
        if (reg == 0x840118) ++s.secDma;
        if (reg == 0x110130) s.fwStarted = true;
        if (reg == 0x840130) { s.secStarted = true; s.regs[0x840040] = s.secError; s.regs[0x840044] = 0x99; }
        if (reg == 0x111668 && value == 0x111 && s.jump == AFTER_BCR) s.now = 50;
        if (reg == 0x110040 && s.jump == AFTER_MB0) s.now = 50;
        if (reg == 0x110044 && s.jump == AFTER_MB1) s.now = 50;
    }
    static bool time(void *ctx, unsigned long long *out)
    {
        auto &s = *static_cast<Sim *>(ctx); ++s.timeCalls;
        if (s.clockUnavailable) return false;
        *out = s.now; return true;
    }
    static void delay(void *ctx, NVU32 us)
    {
        auto &s = *static_cast<Sim *>(ctx); s.journal.push_back({'d',0,us});
        if (!(s.freezeGspClock && s.fwResultsDone && !s.secStarted)) s.now += us;
    }
    NVGspBootIo io(bool writes = true) { return {read,write,this,writes}; }
    NVGspRunTiming timing() { return {time,delay,this}; }
    unsigned count(char kind, NVU32 reg) const
    {
        unsigned n = 0; for (const auto &e : journal) if (e.kind == kind && e.reg == reg) ++n; return n;
    }
    std::size_t find(char kind, NVU32 reg, std::size_t from = 0) const
    {
        for (std::size_t i = from; i < journal.size(); ++i) if (journal[i].kind == kind && journal[i].reg == reg) return i;
        return journal.size();
    }
};

static NVGspBootPrefixResult run(const Fixture &f, Sim &s, NVGspBootPrefixStatus expected,
                                const NVGspBootPrefixBudget *overrideBudget = nullptr)
{
    auto io = s.io(); auto timing = s.timing(); NVGspBootPrefixResult r = {};
    checkStatus("coordinator status", nvGspRunNormalBootPrefix(&f.input,&io,&timing,
        overrideBudget ? overrideBudget : &f.budget,&r), expected);
    checkStatus("published status", r.status, expected);
    return r;
}

static void testNormal(const Fixture &f)
{
    Sim s; const auto r = run(f,s,NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION);
    checkBool("all actual child calls completed", r.fwsecAttempted && r.gspAttempted && r.sec2Attempted &&
        r.fwsec.status == NV_FWSEC_RUN_OBSERVED_COMPLETE && r.gsp.status == NV_GSP_PREP_RUN_ISSUED &&
        r.sec2.status == NV_GSP_SEC2_RUN_OBSERVED_COMPLETE && r.sec2.haltWithinBudget);
    checkBool("prefix stops at Booter observation", r.stage == NV_GSP_PREFIX_END && r.sec2.mailbox0Value == 0 &&
        s.journal.back().reg == 0x840044 && s.journal.back().kind == 'r');
    const auto fwEnd = s.find('r',0x1fa824, 2); const auto secBegin = s.find('r',0x8400f4);
    checkBool("stage boundary ordering", fwEnd < secBegin && secBegin - fwEnd - 1 == 29);
    std::vector<Event> expected = {{'r',0x1100f4,0x80000400},{'r',0x1103c0,0xa5a50020},{'w',0x1103c0,0xa5a50021}};
    for (unsigned i = 0; i < 10; ++i) expected.push_back({'r',0x1103c0,0xa5a50021});
    expected.push_back({'r',0x1103c0,0xa5a50021}); expected.push_back({'w',0x1103c0,0xa5a50020});
    for (unsigned i = 0; i < 10; ++i) expected.push_back({'r',0x1103c0,0xa5a50020});
    expected.push_back({'r',0x1100f4,0x80000400}); expected.push_back({'w',0x111668,0x111});
    expected.push_back({'w',0x110040,0x45670000}); expected.push_back({'w',0x110044,3});
    for (std::size_t i = 0; i < expected.size() && fwEnd + 1 + i < s.journal.size(); ++i) {
        const auto &a = s.journal[fwEnd + 1 + i]; const auto &e = expected[i];
        checkBool("exact GSP prep journal including fresh RMW and propagation reads",
                  a.kind == e.kind && a.reg == e.reg && a.value == e.value);
    }
    checkBool("only FWSEC loads GSP IMEM in this prefix", s.fwDma == 8 && s.count('w',0x110130) == 1);
    checkBool("BCR/LibOS are issuance, not an invented extra poll", r.gsp.bcrIssued && r.gsp.softwareRiscvMode &&
        r.gsp.libosMailboxIssuedMask == 3 && r.gsp.scrubObserved && r.gsp.writeCalls == 5);
    const auto mb0 = s.find('w',0x840040), mb1 = s.find('w',0x840044);
    checkBool("SEC2 receives WPR metadata, not LibOS", mb0 < mb1 && s.journal[mb0].value == 0x34560000 && s.journal[mb1].value == 2);
    checkBool("shared clock sees entire prefix", r.clockIssue == NV_GSP_PREFIX_CLOCK_NONE && r.clockSamples == s.timeCalls && r.elapsedUs == 10);
    checkBool("observed child staging retired", !r.retainFwsecFirmware && !r.retainBooterFirmware && !r.retainWprMetadata);
    checkBool("LibOS and metadata-referenced resources remain retained beyond prefix", r.retainLibosList &&
        r.retainLibosReferencedBacking && r.retainWprReferencedBacking && !r.quarantineLibos);
    Sim changing; changing.addEngineBit = true;
    const auto changed = run(f,changing,NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION);
    checkBool("release uses a fresh ENGINE read, preserving newly changed unrelated bit",
              changing.regs[0x1103c0] == 0xa5a500a0 && changed.gsp.writeCalls == 5);
}

static void testStageFailures(const Fixture &f)
{
    Sim fw; fw.fwError = 7;
    auto r = run(f,fw,NV_GSP_PREFIX_ERR_FWSEC);
    checkBool("failed actual FWSEC suppresses both later stages", !r.gspAttempted && !r.sec2Attempted && fw.gspAsserts == 1 && !fw.secDma);
    checkBool("FWSEC child failure diagnostics and quarantine retained", r.fwsec.status == NV_FWSEC_RUN_ERR_FRTS && r.quarantineFwsecFirmware);
    Sim dma; dma.fwDmaBusy = true;
    r = run(f,dma,NV_GSP_PREFIX_ERR_FWSEC);
    checkBool("uncertain FW DMA does not unlock GSP", r.retainFwsecFirmware && !r.gspAttempted && !dma.secDma);
    Sim prep; prep.gspScrubStuck = true;
    r = run(f,prep,NV_GSP_PREFIX_ERR_GSP);
    checkBool("required GSP scrub suppresses BCR/mailboxes/SEC2", r.fwsec.status == NV_FWSEC_RUN_OBSERVED_COMPLETE &&
        r.gsp.status == NV_GSP_PREP_RUN_ERR_WAIT && !r.gsp.bcrIssued && !r.sec2Attempted && !r.retainLibosList);
    Sim unread; unread.gspReadUnavailable = true;
    r = run(f,unread,NV_GSP_PREFIX_ERR_GSP);
    checkBool("unreadable ENGINE cannot become a blind 0/1 write", r.gsp.status == NV_GSP_PREP_RUN_ERR_READ &&
        !r.gsp.writeCalls && unread.gspAsserts == 1 && !r.sec2Attempted);
    Sim ready; ready.gspReadyMissing = true;
    r = run(f,ready,NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION);
    checkBool("GSP RESET_READY timeout remains nonfatal", r.gsp.resetReadyLimitReached == 1);
    Sim secDma; secDma.secDmaBusy = true;
    r = run(f,secDma,NV_GSP_PREFIX_ERR_SEC2);
    checkBool("SEC2 DMA uncertainty retains staging and already-published LibOS", r.sec2.dmaCommandsIssued == 1 &&
        r.quarantineBooterFirmware && r.quarantineLibos && !r.retainWprMetadata);
    Sim halt; halt.secHaltStuck = true;
    r = run(f,halt,NV_GSP_PREFIX_ERR_SEC2);
    checkBool("zero SEC2 mailbox after failed halt never completes prefix", r.sec2.mailbox0Available && r.sec2.mailbox0Value == 0 &&
        !r.sec2.haltWithinBudget && r.quarantineWprMetadata && r.retainWprReferencedBacking);
    Sim secError; secError.secError = 3;
    r = run(f,secError,NV_GSP_PREFIX_ERR_SEC2);
    checkBool("SEC2 application failure is preserved", r.sec2.status == NV_GSP_SEC2_RUN_ERR_MAILBOX && r.retainWprMetadata);
    Sim stale; stale.fwError = 1; auto io = stale.io(); auto timing = stale.timing();
    NVGspBootPrefixResult seeded = {}; seeded.status = NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION;
    seeded.fwsec.status = NV_FWSEC_RUN_OBSERVED_COMPLETE; seeded.gsp.status = NV_GSP_PREP_RUN_ISSUED;
    seeded.gsp.bcrIssued = seeded.gsp.softwareRiscvMode = true; seeded.gsp.libosMailboxIssuedMask = 3;
    checkStatus("caller-seeded child success is ignored", nvGspRunNormalBootPrefix(&f.input,&io,&timing,&f.budget,&seeded), NV_GSP_PREFIX_ERR_FWSEC);
    checkBool("only this invocation's children unlock stages", !seeded.gspAttempted && !seeded.sec2Attempted && !stale.secDma);
}

static void testGlobalClock(const Fixture &f)
{
    for (auto where : {Sim::AFTER_FW,Sim::AFTER_BCR,Sim::AFTER_MB0,Sim::AFTER_MB1,Sim::AFTER_SEC2}) {
        Sim s; s.jump = where;
        const auto r = run(f,s,NV_GSP_PREFIX_ERR_CLOCK);
        checkBool("cross-stage backwards clock is latched", r.clockIssue == NV_GSP_PREFIX_CLOCK_BACKWARDS);
        if (where == Sim::AFTER_FW) checkBool("backwards clock between FW/GSP suppresses GSP", !r.gspAttempted && !r.sec2Attempted);
        else if (where != Sim::AFTER_SEC2) {
            checkBool("backwards clock in/after GSP suppresses SEC2", r.gspAttempted && !r.sec2Attempted && !s.secDma);
            checkBool("LibOS retained from BCR, even before complete publication", r.retainLibosList && r.quarantineLibos);
            if (where == Sim::AFTER_BCR) checkBool("clock failure after BCR precedes mode tracking and mailboxes", !r.gsp.softwareRiscvMode && r.gsp.libosMailboxIssuedMask == 0);
            if (where == Sim::AFTER_MB0) checkBool("clock failure after low half suppresses high half", r.gsp.libosMailboxIssuedMask == 1 && !s.count('w',0x110044));
        } else checkBool("late global failure does not publish prefix success", r.sec2.status == NV_GSP_SEC2_RUN_OBSERVED_COMPLETE && r.retainWprMetadata);
    }
    Sim frozen; frozen.gspScrubStuck = true; frozen.freezeGspClock = true;
    auto r = run(f,frozen,NV_GSP_PREFIX_ERR_GSP);
    checkBool("stalled GSP clock bounded by stage iteration budget", r.gsp.waitIterationLimit && r.gsp.lastWaitIterations == 8 && !r.sec2Attempted);
    auto budget = f.budget; budget.maxElapsedUs = 9;
    Sim shortClock; r = run(f,shortClock,NV_GSP_PREFIX_ERR_CLOCK,&budget);
    checkBool("overall deadline survives child clock resets", r.clockIssue == NV_GSP_PREFIX_CLOCK_DEADLINE && r.sec2Attempted && !r.sec2.dmaCommandsIssued);
    budget.maxElapsedUs = 10;
    Sim exact; r = run(f,exact,NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION,&budget);
    checkBool("exact global boundary accepted", r.elapsedUs == 10);
    Sim absent; absent.clockUnavailable = true;
    r = run(f,absent,NV_GSP_PREFIX_ERR_CLOCK);
    checkBool("missing initial clock has no device effects", absent.journal.empty() && !r.fwsecAttempted);
    budget.maxElapsedUs = 100;
    for (const NVU32 reset : {0x1103c0u, 0x8403c0u}) {
        Sim slow;
        slow.slowReadRegister = reset;
        r = run(f,slow,NV_GSP_PREFIX_ERR_CLOCK,&budget);
        checkBool("read crossing the deadline blocks its reset write",
                  r.clockIssue == NV_GSP_PREFIX_CLOCK_DEADLINE && slow.count('r',reset) == 1 &&
                  !slow.count('w',reset));
    }
    Sim slowPrepare;
    slowPrepare.slowGspPrepare = true;
    r = run(f,slowPrepare,NV_GSP_PREFIX_ERR_CLOCK,&budget);
    checkBool("late GSP preparation read blocks the next reset",
              r.gspAttempted && !r.gsp.writeCalls && !r.sec2Attempted && slowPrepare.gspAsserts == 1);
}

static void checkPreflight(const Fixture &f, const NVGspBootPrefixInput &input,
    const NVGspBootPrefixBudget &budget, NVGspBootPrefixStatus expected)
{
    Sim s; auto io = s.io(); auto timing = s.timing(); NVGspBootPrefixResult out;
    std::memset(&out,0xa5,sizeof(out)); unsigned char before[sizeof(out)]; std::memcpy(before,&out,sizeof(out));
    checkStatus("preflight refusal", nvGspRunNormalBootPrefix(&input,&io,&timing,&budget,&out), expected);
    checkBool("all preflight precedes all callbacks", s.journal.empty() && !s.timeCalls);
    checkBool("preflight output atomic", std::memcmp(before,&out,sizeof(out)) == 0);
    (void)f;
}

static void testBindingsAndPreflight(const Fixture &f)
{
    auto p = f.input;
    ++p.fwsec.stepCount; checkPreflight(f,p,f.budget,NV_GSP_PREFIX_ERR_FWSEC_PLAN);
    p = f.input; p.gsp.writes.entries[0].readModifyWrite = false; checkPreflight(f,p,f.budget,NV_GSP_PREFIX_ERR_GSP_PLAN);
    p = f.input; ++p.sec2.stepCount; checkPreflight(f,p,f.budget,NV_GSP_PREFIX_ERR_SEC2_PLAN);
    p = f.input; p.sec2.sequence.mailbox0Input += 0x1000; checkPreflight(f,p,f.budget,NV_GSP_PREFIX_ERR_BINDING);
    p = f.input; p.sec2.inputs.wprMetaDmaBytes += 0x1000; checkPreflight(f,p,f.budget,NV_GSP_PREFIX_ERR_BINDING);
    p = f.input; p.fwsec.runtime.chipId0 ^= 1; checkPreflight(f,p,f.budget,NV_GSP_PREFIX_ERR_BINDING);
    p = f.input; p.fwsec.frtsOffset += 0x20000;
    nvFwsecFrtsPut32(p.fwsec.prepared.command,32,static_cast<NVU32>(p.fwsec.frtsOffset >> 12));
    checkPreflight(f,p,f.budget,NV_GSP_PREFIX_ERR_BINDING);
    p = f.input; ++p.bindings.wprMetadata.sysmemAddrOfBootloader; checkPreflight(f,p,f.budget,NV_GSP_PREFIX_ERR_METADATA);
    p = f.input; p.bindings.wprMetadata.verified = NV_GSP_WPR_META_VERIFIED; checkPreflight(f,p,f.budget,NV_GSP_PREFIX_ERR_METADATA);
    p = f.input; --p.bindings.libosListMappingBytes; checkPreflight(f,p,f.budget,NV_GSP_PREFIX_ERR_MAPPING);
    p = f.input; p.bindings.libosListDmaAddress += 0x1000; checkPreflight(f,p,f.budget,NV_GSP_PREFIX_ERR_BINDING);
    p = f.input; p.bindings.libosListDmaAddress = p.fwsec.runtime.imageDmaAddress;
    checkBool("overlap fixture has a valid GSP plan", nvGspPlanGa107BootPrepare(p.gsp.chipId0,p.bindings.libosListDmaAddress,1000,&p.gsp) == NV_GSP_PREP_OK);
    checkPreflight(f,p,f.budget,NV_GSP_PREFIX_ERR_MAPPING);
    p = f.input; p.bindings.libosListDmaAddress = 0xfffffffffffff000ull; p.bindings.libosListMappingBytes = 0x2000;
    checkBool("top address has valid mailbox split", nvGspPlanGa107BootPrepare(p.gsp.chipId0,p.bindings.libosListDmaAddress,1000,&p.gsp) == NV_GSP_PREP_OK);
    checkPreflight(f,p,f.budget,NV_GSP_PREFIX_ERR_MAPPING);
    for (unsigned which = 0; which < 4; ++which) {
        auto b = f.budget;
        if (which == 0) b.fwsec.pollIntervalUs = 0;
        if (which == 1) --b.gsp.maxStepCount;
        if (which == 2) b.sec2.maxWaitIterations = 0;
        if (which == 3) b.maxElapsedUs = 0;
        checkPreflight(f,f.input,b,NV_GSP_PREFIX_ERR_BUDGET);
    }
    // Explicitly do NOT invent address relations between different domains or
    // treat the Radix3 root as root+ELF-size contiguous memory.
    p = f.input; p.bindings.libosListDmaAddress = p.fwsec.frtsOffset;
    checkBool("FB offset can numerically equal a sysmem IOVA", nvGspPlanGa107BootPrepare(p.gsp.chipId0,p.bindings.libosListDmaAddress,1000,&p.gsp) == 0 &&
        nvGspBootPrefixValidate(p,f.budget) == NV_GSP_PREFIX_ACTIVE);
    p = f.input; p.bindings.libosListDmaAddress = p.bindings.wprMetadata.sysmemAddrOfRadix3Elf + 0x2000;
    checkBool("Radix3 bounds cover root page only", nvGspPlanGa107BootPrepare(p.gsp.chipId0,p.bindings.libosListDmaAddress,1000,&p.gsp) == 0 &&
        nvGspBootPrefixValidate(p,f.budget) == NV_GSP_PREFIX_ACTIVE);
}

static void testIsolationAndGuards(const Fixture &f)
{
    Sim dry; auto io = dry.io(false); auto timing = dry.timing(); NVGspBootPrefixResult r = {};
    r.fwsecAttempted = r.gspAttempted = r.sec2Attempted = true;
    checkStatus("disabled prefix", nvGspRunNormalBootPrefix(&f.input,&io,&timing,&f.budget,&r), NV_GSP_PREFIX_DISABLED);
    checkBool("disabled makes zero callbacks and ignores stale output", dry.journal.empty() && !dry.timeCalls && !r.fwsecAttempted && !r.gspAttempted && !r.sec2Attempted);
    const auto &firstWrite = r.firstPlannedFwsecWrite;
    checkBool("disabled prefix reports the first FWSEC reset as a masked RMW",
        r.stage == NV_GSP_PREFIX_PREFLIGHT && r.firstPlannedFwsecWriteIndex == 1u &&
        firstWrite.name == NV_FWSEC_STEP_RESET_ASSERT && firstWrite.kind == NV_FWSEC_OP_RMW &&
        firstWrite.reg == 0x001103c0u && firstWrite.mask == 1u && firstWrite.value == 1u);
    checkBool("planning a store does not record issuance or retention",
        !r.clockSamples && !r.fwsec.writeCalls && !r.retainFwsecFirmware && !r.quarantineGsp);
    Sim executed;
    run(f, executed, NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION);
    const auto firstIssued = executed.find('w', firstWrite.reg);
    checkBool("first planned store agrees with the first simulated RMW",
        firstIssued == 4 && executed.journal[firstIssued - 1].kind == 'r' &&
        executed.journal[firstIssued - 1].reg == firstWrite.reg &&
        executed.journal[firstIssued].value ==
            ((executed.journal[firstIssued - 1].value & ~firstWrite.mask) | firstWrite.value));
    NVGspPrepareRunResult dryPrep = {}; dryPrep.bcrIssued = true; dryPrep.libosMailboxIssuedMask = 3;
    checkBool("standalone disabled GSP preparation is stopped", nvGspRunBootPrepare(&f.input.gsp,&io,&timing,&f.budget.gsp,&dryPrep) == NV_GSP_PREP_RUN_DISABLED);
    checkBool("disabled GSP preparation clears stale issue evidence with zero callbacks", !dryPrep.bcrIssued &&
        !dryPrep.libosMailboxIssuedMask && dry.journal.empty() && !dry.timeCalls);
    for (unsigned which = 0; which < 4; ++which) {
        Sim s; auto badIo = s.io(); auto badTiming = s.timing();
        if (which == 0) badIo.read32 = nullptr;
        if (which == 1) badIo.write32 = nullptr;
        if (which == 2) badTiming.nowUs = nullptr;
        if (which == 3) badTiming.delayUs = nullptr;
        checkStatus("missing shared I/O", nvGspRunNormalBootPrefix(&f.input,&badIo,&badTiming,&f.budget,&r), NV_GSP_PREFIX_ERR_IO);
        checkBool("missing shared I/O has no earlier child side effects", s.journal.empty() && !s.timeCalls);
    }
    auto input = f.input; auto limits = f.budget; Sim mutate; io = mutate.io(); timing = mutate.timing();
    mutate.mutateInput = &input; mutate.mutateIo = &io; mutate.mutateBudget = &limits;
    checkStatus("all components snapshotted before first callback", nvGspRunNormalBootPrefix(&input,&io,&timing,&limits,&r), NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION);
    checkBool("mutations really occurred", !input.sec2.stepCount && !io.write32 && !limits.sec2.maxWaitIterations);
    Sim guard; io = guard.io(); NVGspPrepareRunResult state = {}; NVGspBootPrepareOperation op = {};
    checkBool("production reset operation", nvGspBootPrepareOperationAt(&f.input.gsp,1,&op) == NV_GSP_PREP_OK);
    state.currentReadAvailable = true; state.lastReadRegister = op.reg; state.lastReadValue = 0xa5a50020;
    checkBool("blind raw reset value refused", !nvGspPrepareRunStore(io,op,1,state) && guard.journal.empty());
    state = {}; state.currentReadAvailable = true; state.lastReadRegister = op.reg; state.lastReadValue = 0xa5a50020;
    checkBool("masked reset preserves unrelated bits", nvGspPrepareRunStore(io,op,0xa5a50021,state) && guard.regs[0x1103c0] == 0xa5a50021);
    for (NVU32 address : {0x8403c0u,0x1103c1u,0x114000u,0x110110u}) {
        state = {}; op.reg = address; const auto count = guard.journal.size();
        checkBool("per-engine preparation write boundary", !nvGspPrepareRunStore(io,op,1,state) && guard.journal.size() == count);
    }
    NVGspBootPrepareOperation out; std::memset(&out,0xa5,sizeof(out));
    unsigned char before[sizeof(out)]; std::memcpy(before,&out,sizeof(out));
    checkBool("indexed prep bound refuses atomically", nvGspBootPrepareOperationAt(&f.input.gsp,28,&out) == NV_GSP_PREP_ERR_INDEX &&
        std::memcmp(before,&out,sizeof(out)) == 0);
}

static void testAdmittedPlanBuilder(const Fixture &f)
{
    NVGa107NormalBootInputs inputs = {};
    inputs.fwsec.vbios = f.fw.rom.data();
    inputs.fwsec.vbiosBytes = static_cast<NVU32>(f.fw.rom.size());
    inputs.fwsec.expansionRomOffset = 0x40u;
    inputs.fwsec.useDebugFwsec = false;
    inputs.fwsec.ucodeFuseVersion = 0u;
    inputs.fwsec.wprMeta = &f.input.bindings.wprMetadata;
    inputs.fwsecRuntime = f.fw.plan.runtime;
    inputs.sec2Runtime = f.input.sec2.inputs;
    inputs.wprMetaDmaAddress = f.input.bindings.wprMetadataDmaAddress;
    inputs.valid = true;

    NVGa107NormalBootSources sources = {};
    sources.fwsecPrivateImage = f.fw.image.data();
    sources.fwsecPrivateImageBytes = static_cast<NVU32>(f.fw.image.size());
    sources.booterContainer = f.booter.data();
    sources.booterContainerBytes = static_cast<NVU32>(f.booter.size());
    sources.booterPrivateImage = f.privateBooter.data();
    sources.booterPrivateImageBytes = static_cast<NVU32>(f.privateBooter.size());
    sources.booterFuse = f.booterFuse;
    sources.wprMetaDmaAddress = f.input.bindings.wprMetadataDmaAddress;

    NVGa107NormalBootPlans plans = {};
    checkBool("admitted sources build both execution plans",
        nvGa107PlanNormalBoot(&inputs, &sources, &plans) == NV_GA107_NORMAL_BOOT_PLANS_OK);
    checkBool("FWSEC plan is complete and source-derived",
        plans.valid && plans.fwsec.valid && plans.fwsec.stepCount == f.fw.plan.stepCount &&
        plans.fwsec.runtime.imageDmaAddress == f.fw.plan.runtime.imageDmaAddress);
    checkBool("SEC2 plan is complete and target-specific",
        plans.sec2.valid && plans.sec2.stepCount == f.input.sec2.stepCount &&
        plans.sec2.inputs.chipId0 == f.input.sec2.inputs.chipId0);
    checkBool("plan verdict names are explicit",
        std::strcmp(nvGa107NormalBootPlanVerdictName(NV_GA107_NORMAL_BOOT_PLANS_OK), "ok") == 0 &&
        std::strcmp(nvGa107NormalBootPlanVerdictName(NV_GA107_NORMAL_BOOT_PLANS_ERR_SEC2), "sec2-plan") == 0);

    std::vector<unsigned char> badPrivate = f.fw.image;
    badPrivate[0] ^= 1u;
    sources.fwsecPrivateImage = badPrivate.data();
    NVGa107NormalBootPlans refused;
    std::memset(&refused, 0xa5, sizeof(refused));
    unsigned char before[sizeof(refused)];
    std::memcpy(before, &refused, sizeof(refused));
    checkBool("FWSEC private image mismatch stops before SEC2 planning",
        nvGa107PlanNormalBoot(&inputs, &sources, &refused) == NV_GA107_NORMAL_BOOT_PLANS_ERR_FWSEC &&
        std::memcmp(before, &refused, sizeof(refused)) == 0);

    sources.fwsecPrivateImage = f.fw.image.data();
    auto overlapping = inputs;
    overlapping.sec2Runtime.firmwareDmaAddress = inputs.fwsecRuntime.imageDmaAddress;
    checkBool("plan pair refuses overlapping firmware mappings atomically",
        nvGa107PlanNormalBoot(&overlapping, &sources, &refused) == NV_GA107_NORMAL_BOOT_PLANS_ERR_SOURCE &&
        std::memcmp(before, &refused, sizeof(refused)) == 0);
    inputs.valid = false;
    checkBool("unadmitted input bundle cannot reach either plan builder",
        nvGa107PlanNormalBoot(&inputs, &sources, &refused) == NV_GA107_NORMAL_BOOT_PLANS_ERR_ADMISSION);

    NVGa107NormalBootPrefixSources prefixSources = {};
    prefixSources.planSources = sources;
    prefixSources.wprImageInput = f.input.bindings.wprImageInput;
    prefixSources.wprMetadata = f.input.bindings.wprMetadata;
    prefixSources.wprMetadataDmaAddress = f.input.bindings.wprMetadataDmaAddress;
    prefixSources.wprMetadataMappingBytes = f.input.bindings.wprMetadataMappingBytes;
    prefixSources.libosListDmaAddress = f.input.bindings.libosListDmaAddress;
    prefixSources.libosListMappingBytes = f.input.bindings.libosListMappingBytes;
    prefixSources.bootloader = f.input.bindings.bootloader;
    inputs.valid = true;
    NVGspBootPrefixInput prefix = {};
    const auto prefixVerdict = nvGa107BuildNormalBootPrefixInput(&inputs, &prefixSources, &prefix);
    checkBool("admitted plans compose a complete prefix input",
        prefixVerdict == NV_GA107_NORMAL_BOOT_PREFIX_OK);
    checkBool("prefix composer regenerates the GSP plan from the LibOS address",
        prefix.gsp.writes.libosListGpuAddress == prefixSources.libosListDmaAddress &&
        prefix.gsp.chipId0 == inputs.fwsecRuntime.chipId0);
    checkBool("prefix composer preserves the two execution plans",
        prefix.fwsec.valid && prefix.sec2.valid &&
        prefix.fwsec.stepCount == plans.fwsec.stepCount &&
        prefix.sec2.stepCount == plans.sec2.stepCount);
    checkStatus("composed prefix passes runner preflight",
        nvGspBootPrefixValidate(prefix, f.budget), NV_GSP_PREFIX_ACTIVE);
    checkBool("prefix verdict names are explicit",
        std::strcmp(nvGa107NormalBootPrefixVerdictName(NV_GA107_NORMAL_BOOT_PREFIX_OK), "ok") == 0 &&
        std::strcmp(nvGa107NormalBootPrefixVerdictName(NV_GA107_NORMAL_BOOT_PREFIX_ERR_BINDING), "binding") == 0);

    auto brokenPrefix = prefixSources;
    brokenPrefix.libosListDmaAddress += 0x1000;
    checkBool("a separately mapped LibOS address is composed into the GSP plan",
        nvGa107BuildNormalBootPrefixInput(&inputs, &brokenPrefix, &prefix) ==
            NV_GA107_NORMAL_BOOT_PREFIX_OK &&
        prefix.gsp.writes.libosListGpuAddress == brokenPrefix.libosListDmaAddress);

    nvGa107BuildNormalBootPrefixInput(&inputs, &prefixSources, &prefix);
    unsigned char prefixBefore[sizeof(prefix)];
    std::memcpy(prefixBefore, &prefix, sizeof(prefix));
    brokenPrefix = prefixSources;
    brokenPrefix.wprMetadata.frtsOffset += 0x1000;
    checkBool("metadata FRTS drift is refused",
        nvGa107BuildNormalBootPrefixInput(&inputs, &brokenPrefix, &prefix) ==
            NV_GA107_NORMAL_BOOT_PREFIX_ERR_METADATA &&
        std::memcmp(prefixBefore, &prefix, sizeof(prefix)) == 0);

    brokenPrefix = prefixSources;
    brokenPrefix.wprMetadataDmaAddress += 0x1000;
    checkBool("SEC2 WPR address drift is refused atomically",
        nvGa107BuildNormalBootPrefixInput(&inputs, &brokenPrefix, &prefix) ==
            NV_GA107_NORMAL_BOOT_PREFIX_ERR_BINDING &&
        std::memcmp(prefixBefore, &prefix, sizeof(prefix)) == 0);

    brokenPrefix = prefixSources;
    brokenPrefix.planSources.wprMetaDmaAddress += 0x1000;
    const auto sourceWprVerdict =
        nvGa107BuildNormalBootPrefixInput(&inputs, &brokenPrefix, &prefix);
    checkBool("plan-source WPR address drift is refused atomically",
        sourceWprVerdict == NV_GA107_NORMAL_BOOT_PREFIX_ERR_BINDING &&
        std::memcmp(prefixBefore, &prefix, sizeof(prefix)) == 0);

    brokenPrefix = prefixSources;
    brokenPrefix.libosListMappingBytes = 0x100;
    checkBool("short LibOS mapping is refused",
        nvGa107BuildNormalBootPrefixInput(&inputs, &brokenPrefix, &prefix) ==
            NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING &&
        std::memcmp(prefixBefore, &prefix, sizeof(prefix)) == 0);

    brokenPrefix = prefixSources;
    brokenPrefix.libosListDmaAddress = ~0ull - 0x100;
    checkBool("LibOS mapping range overflow is refused",
        nvGa107BuildNormalBootPrefixInput(&inputs, &brokenPrefix, &prefix) ==
            NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING &&
        std::memcmp(prefixBefore, &prefix, sizeof(prefix)) == 0);

    brokenPrefix = prefixSources;
    brokenPrefix.libosListDmaAddress = plans.fwsec.runtime.imageDmaAddress;
    checkBool("LibOS backing cannot overlap the FWSEC image mapping",
        nvGa107BuildNormalBootPrefixInput(&inputs, &brokenPrefix, &prefix) ==
            NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING &&
        std::memcmp(prefixBefore, &prefix, sizeof(prefix)) == 0);
}

static void testInitialWpr2(const Fixture &f)
{
    struct Case { NVU32 high, low; NVGspBootPrefixStatus status; };
    for (const auto &test : {Case{0x10, 0, NV_GSP_PREFIX_ERR_WPR2_UP},
                            Case{0, ~0u, NV_GSP_PREFIX_ERR_WPR2_READ},
                            Case{0xbadf0000u, 0, NV_GSP_PREFIX_ERR_WPR2_READ}}) {
        Sim s;
        s.initialWprHigh = test.high;
        s.initialWprLow = test.low;
        auto io = s.io();
        const auto timing = s.timing();
        NVGspBootPrefixResult out = {};
        out.status = NV_GSP_PREFIX_ERR_FWSEC;
        out.retainFwsecFirmware = true;
        checkStatus("initial WPR2 refuses before entering FWSEC",
                    nvGspRunNormalBootPrefix(&f.input, &io, &timing, &f.budget, &out), test.status);
        checkBool("only the two initial register reads occur",
                  s.journal.size() == 2 && s.journal[0].kind == 'r' && s.journal[1].kind == 'r' &&
                  s.journal[0].reg == NV_PFB_PRI_MMU_WPR2_ADDR_HI && s.journal[1].reg == NV_PFB_PRI_MMU_WPR2_ADDR_LO);
        checkBool("WPR2 refusal leaves the caller's old output intact",
                  out.status == NV_GSP_PREFIX_ERR_FWSEC && out.retainFwsecFirmware);
    }
}

int main()
{
    const auto f = fixture();
    if (!f.booter.empty() && f.input.sec2.valid) {
        testNormal(f);
        testInitialWpr2(f);
        testStageFailures(f);
        testGlobalClock(f);
        testAdmittedPlanBuilder(f);
        testBindingsAndPreflight(f);
        testIsolationAndGuards(f);
    }
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
