// SPDX-License-Identifier: MIT
#include "NVGspBooterExecSequencePlan.hpp"
#include "NVGspBooterRecoveryPlan.hpp"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

// ctest runs each suite from tests/build, where a cwd-relative
// reference/ga107-firmware path resolves to nothing: MSVC ctest failed
// test_nv_gsp_booter_success_retirement_plan on 'fixture open' for exactly
// that (fixed in f5110c1). CMake injects the source-tree path as
// NV_FIRMWARE_DIR (tests/CMakeLists.txt); the fallback keeps a hand-built
// binary run from the repo root working. A wrong path still FAILS, never skips.
#ifndef NV_FIRMWARE_DIR
#define NV_FIRMWARE_DIR "reference/ga107-firmware"
#endif

static unsigned gChecks = 0u;
static unsigned gFailures = 0u;

static void checkThat(bool cond, const char *what)
{
    ++gChecks;
    if (!cond) {
        ++gFailures;
        std::printf("FAIL: %s\n", what);
    }
}

static std::vector<unsigned char> load(const char *path)
{
    std::ifstream f(path, std::ios::binary);
    if (!f) {
        checkThat(false, "fixture open");
        return {};
    }
    return std::vector<unsigned char>(std::istreambuf_iterator<char>(f), {});
}

static NVGspBooterFuseObservation observation(unsigned raw)
{
    NVGspBooterFuseObservation observed = {};
    observed.ucodeId = NV_GSP_GA107_BOOTER_HS_UCODE_ID;
    observed.registerOffset = NV_GSP_GA107_SEC2_UCODE_VERSION_BASE_REG +
        (observed.ucodeId - NV_GSP_GA107_SEC2_UCODE_FIRST_ID) *
        NV_GSP_GA107_SEC2_UCODE_VERSION_STRIDE;
    observed.rawFuse = raw;
    observed.fuseVersion = nvGspBooterFuseVersionFromMask(raw);
    observed.valid = true;
    return observed;
}

static std::vector<unsigned char> privateImage(
    const std::vector<unsigned char> &blob,
    const NVGspBooterFuseObservation &observed)
{
    NVGspBooterHsPlan hs = {};
    checkThat(nvGspPlanBooterHs(blob.data(), blob.size(), &hs) == NV_GSP_BOOTER_HS_OK,
          "fixture hs parse");
    std::vector<unsigned char> image(hs.firmwareBytes, 0x5au);
    NVGspBooterFusePatchPlan built = {};
    checkThat(nvGspBuildObservedBooterPrivateImage(
              blob.data(), blob.size(), &observed,
              image.data(), image.size(), &built) == NV_GSP_BOOTER_FUSE_PATCH_OK,
          "fixture private image");
    checkThat(built.valid, "fixture patch policy valid");
    return image;
}

static NVGspBooterExecSequencePlan plan(
    const std::vector<unsigned char> &blob,
    const NVGspBooterFuseObservation &observed,
    const std::vector<unsigned char> &image,
    std::uint64_t dma,
    const char *label)
{
    NVGspBooterExecSequencePlan out = {};
    const auto verdict = nvGspPlanGa107BooterExecSequence(
        blob.data(), blob.size(), &observed,
        image.data(), image.size(), dma, &out);
    if (verdict != NV_GSP_BOOTER_EXEC_OK)
        std::printf("FAIL: %s verdict=%s\n", label,
                    nvGspBooterExecSequenceVerdictName(verdict));
    checkThat(verdict == NV_GSP_BOOTER_EXEC_OK, "sequence plan accepted");
    checkThat(out.valid, "sequence plan valid");
    return out;
}

static bool sameBytes(const NVGspBooterExecSequencePlan &a,
                      const NVGspBooterExecSequencePlan &b)
{
    return std::memcmp(&a, &b, sizeof(a)) == 0;
}

static void testLoadGolden(const std::vector<unsigned char> &blob)
{
    std::puts("1. real ga107 booter_load yields exact no-write sec2 sequence contract");
    const auto observed = observation(0u);
    const auto image = privateImage(blob, observed);
    const auto sourceBefore = blob;
    const auto imageBefore = image;
    const auto p = plan(blob, observed, image, 0x12345678abcdef01ull, "load");

    checkThat(blob == sourceBefore, "immutable source unchanged");
    checkThat(image == imageBefore, "private image unchanged");
    checkThat(p.engineIdMask == 1u && p.ucodeId == 3u, "exact ga107 booter identity");
    checkThat(p.pkcDataOffset == 0x10u, "source-derived brom pkc offset");
    checkThat(p.bootVector == 0x100u, "ga102+ boot vector is app0 code source offset");
    checkThat(p.dmaBlockBytes == 256u, "falcon dma block is 256 bytes");
    checkThat(p.secureImemBytes == 0x8900u && p.secureImemTransferCount == 137u,
          "load secure imem transfer count exact");
    checkThat(p.dmemBytes == 0x6200u && p.dmemTransferCount == 98u,
          "load dmem transfer count exact");
    checkThat(p.mailbox0Input == 0xabcdef01u && p.mailbox1Input == 0x12345678u,
          "wpr metadata mailbox split retained");
    checkThat(p.mailbox0SuccessValue == 0u, "mailbox0 zero success retained");

    checkThat(p.resetReadyBestEffortTimeoutUs == 150u,
          "ga102 reset-ready best-effort timeout pinned");
    checkThat(p.resetAssertHoldUs == 10u, "falcon reset hold pinned");
    checkThat(p.coreSelectTimeoutUs == 10000u, "falcon core-select valid timeout pinned");
    checkThat(p.memoryScrubTimeoutUs == 20000u, "memory scrub timeout pinned");
    checkThat(p.dmaIdleTimeoutUs == 2000000u, "per-transfer dma idle timeout pinned");
    checkThat(p.bootHaltTimeoutUs == 2000000u, "booter halt timeout pinned");

    checkThat(p.resetReadyTimeoutIsNonFatal && p.engineResetRequired,
          "ga102 reset semantics retained");
    checkThat(p.memoryScrubAfterResetRequired && p.falconCoreSelectRequired &&
          p.coreSelectValidPollRequired && p.secondMemoryScrubWaitRequired,
          "reset/core-select/scrub sequencing retained");
    checkThat(p.falconRmSeedRequired, "falcon rm seed step retained");
    checkThat(p.dmaPhysicalNoContextRequired && p.dmaControllerResetRequired,
          "falcon dma setup retained");
    checkThat(p.dmaTargetCoherentSystemMemory && p.dmaAddressTypePhysical,
          "coherent-system physical dma aperture retained");
    checkThat(p.secureImemBeforeDmem && p.perTransferIdlePollRequired,
          "imem-before-dmem and retirement polling retained");
    checkThat(p.bromProgramRequired && p.bromOrderPkcEngineUcodeRsa3k &&
          p.bromRsa3kRequired && p.bootVectorProgramRequired,
          "ga102 brom and boot-vector contract retained");
    checkThat(p.mailbox0BeforeMailbox1 && p.startAfterMailboxes &&
          p.boundedHaltPollRequired && p.mailbox0BeforeMailbox1Readback &&
          p.nonzeroMailbox0IsFailure,
          "mailbox/start/halt/readback order retained");

    checkThat(p.firmwareDmaBackingRetainUntilTransferIdle,
          "firmware dma backing retained until transfer retirement");
    checkThat(p.quarantineFirmwareDmaBackingOnTransferTimeout,
          "uncertain fbdma timeout requires quarantine");
    checkThat(p.wprMetaBackingRetainUntilHalt,
          "wpr metadata backing retained until sec2 halt");
    checkThat(p.quarantineWprMetaBackingOnBootTimeout &&
          p.quarantineWprMetaBackingOnBootFailure,
          "uncertain/failed boot retains wpr metadata backing");
    checkThat(!p.timeoutRecoveryProven, "timeout recovery remains explicitly unproven");
    checkThat(!p.runtimeWriteAuthorized, "planner never authorizes runtime writes");
}

static void testUnloadGolden(const std::vector<unsigned char> &blob)
{
    std::puts("2. real ga107 booter_unload preserves the same sourced execution semantics");
    const auto observed = observation(1u);
    const auto image = privateImage(blob, observed);
    const auto p = plan(blob, observed, image, 0x100000000ull, "unload");

    checkThat(p.pkcDataOffset == 0x10u, "unload brom pkc offset");
    checkThat(p.bootVector == 0x100u, "unload boot vector");
    checkThat(p.secureImemBytes == 0x4f00u && p.secureImemTransferCount == 79u,
          "unload secure imem transfers");
    checkThat(p.dmemBytes == 0x4d00u && p.dmemTransferCount == 77u,
          "unload dmem transfers");
    checkThat(p.mailbox0Input == 0u && p.mailbox1Input == 1u,
          "unload 64-bit mailbox boundary retained");
    checkThat(!p.runtimeWriteAuthorized, "unload plan also cannot authorize writes");
}

static void testRunPlanFailuresAreClosed(const std::vector<unsigned char> &blob)
{
    std::puts("3. malformed source/private/wpr inputs cannot bypass the existing run planner");
    const auto observed = observation(0u);
    const auto image = privateImage(blob, observed);
    NVGspBooterExecSequencePlan out = {};

    checkThat(nvGspPlanGa107BooterExecSequence(
              blob.data(), blob.size(), &observed,
              image.data(), image.size(), 1u, nullptr) ==
          NV_GSP_BOOTER_EXEC_ERR_NULL_OUTPUT,
          "null output refused");

    checkThat(nvGspPlanGa107BooterExecSequence(
              nullptr, blob.size(), &observed,
              image.data(), image.size(), 1u, &out) ==
          NV_GSP_BOOTER_EXEC_ERR_RUN_PLAN,
          "null immutable source refused through run planner");

    auto badImage = image;
    badImage[0x50u] ^= 1u;
    checkThat(nvGspPlanGa107BooterExecSequence(
              blob.data(), blob.size(), &observed,
              badImage.data(), badImage.size(), 1u, &out) ==
          NV_GSP_BOOTER_EXEC_ERR_RUN_PLAN,
          "unapproved private-image mutation refused through run planner");

    checkThat(nvGspPlanGa107BooterExecSequence(
              blob.data(), blob.size(), &observed,
              image.data(), image.size(), 0u, &out) ==
          NV_GSP_BOOTER_EXEC_ERR_RUN_PLAN,
          "zero wpr metadata dma refused through run planner");
}

static void testVerdictsAndAtomicity(const std::vector<unsigned char> &blob)
{
    std::puts("4. refusals are atomic and verdict names remain stable");
    for (NVGspBooterHsU32 v = 0u; v <= NV_GSP_BOOTER_EXEC_VERDICT_LIMIT; ++v) {
        checkThat(std::strcmp(nvGspBooterExecSequenceVerdictName(v), "unknown") != 0,
              "in-range verdict named");
    }
    checkThat(std::strcmp(nvGspBooterExecSequenceVerdictName(
                          NV_GSP_BOOTER_EXEC_VERDICT_LIMIT + 1u),
                      "unknown") == 0,
          "out-of-range verdict unknown");

    const auto observed = observation(0u);
    const auto image = privateImage(blob, observed);
    NVGspBooterExecSequencePlan out = {};
    std::memset(&out, 0xA5, sizeof(out));
    const auto before = out;
    auto badImage = image;
    badImage[0x50u] ^= 1u;
    checkThat(nvGspPlanGa107BooterExecSequence(
              blob.data(), blob.size(), &observed,
              badImage.data(), badImage.size(), 1u, &out) ==
          NV_GSP_BOOTER_EXEC_ERR_RUN_PLAN,
          "atomic-refusal trigger");
    checkThat(sameBytes(out, before), "refusal leaves output byte-for-byte untouched");
}

static void testBootstrapWriteOrder(const std::vector<unsigned char> &blob)
{
    std::puts("5. gsp bootstrap order: reset into risc-v, libos mailboxes, then booter load");
    const auto observed = observation(0u);
    const auto image = privateImage(blob, observed);
    const std::uint64_t wprMeta = 0x12345678abcdef01ull;
    const std::uint64_t libosList = 0x0000000123450000ull;

    NVGspBootstrapWriteOrderPlan p = {};
    const auto verdict = nvGspPlanGa107BootstrapWriteOrder(
        blob.data(), blob.size(), &observed,
        image.data(), image.size(), wprMeta, libosList, &p);
    if (verdict != NV_GSP_BOOTSTRAP_ORDER_OK)
        std::printf("FAIL: bootstrap verdict=%s\n",
                    nvGspBootstrapWriteOrderVerdictName(verdict));
    checkThat(verdict == NV_GSP_BOOTSTRAP_ORDER_OK, "bootstrap order accepted");
    checkThat(p.valid, "bootstrap order valid");

    // tu102.c:559 -> :562 -> :565-572, with kflcnResetIntoRiscv_GA102's
    // reset-then-BCR order (kernel_falcon_ga102.c:91, :93) as the first two.
    static const NVGspBooterHsU32 kStep[NV_GSP_BOOTSTRAP_STEP_COUNT] = {
        NV_GSP_BOOTSTRAP_STEP_GSP_ENGINE_RESET,
        NV_GSP_BOOTSTRAP_STEP_GSP_BCR_SELECT_RISCV,
        NV_GSP_BOOTSTRAP_STEP_GSP_LIBOS_MAILBOX0,
        NV_GSP_BOOTSTRAP_STEP_GSP_LIBOS_MAILBOX1,
        NV_GSP_BOOTSTRAP_STEP_SEC2_BOOTER_LOAD,
    };
    static const NVGspBooterHsU32 kEngine[NV_GSP_BOOTSTRAP_STEP_COUNT] = {
        NV_GSP_BOOTSTRAP_ENGINE_GSP,
        NV_GSP_BOOTSTRAP_ENGINE_GSP,
        NV_GSP_BOOTSTRAP_ENGINE_GSP,
        NV_GSP_BOOTSTRAP_ENGINE_GSP,
        NV_GSP_BOOTSTRAP_ENGINE_SEC2,
    };
    checkThat(p.stepCount == NV_GSP_BOOTSTRAP_STEP_COUNT, "five ordered bootstrap steps");
    for (NVGspBooterHsU32 i = 0u; i < NV_GSP_BOOTSTRAP_STEP_COUNT; ++i) {
        if (p.steps[i].step != kStep[i])
            std::printf("FAIL: step %u is %s, want %s\n", static_cast<unsigned>(i),
                        nvGspBootstrapWriteStepName(p.steps[i].step),
                        nvGspBootstrapWriteStepName(kStep[i]));
        checkThat(p.steps[i].step == kStep[i], "bootstrap step order");
        checkThat(p.steps[i].engine == kEngine[i], "bootstrap step engine");
    }
    checkThat(p.steps[2].value == 0x23450000u && p.steps[3].value == 0x1u,
          "libos list address split low then high");
    checkThat(p.steps[0].value == 0u && p.steps[1].value == 0u && p.steps[4].value == 0u,
          "only the libos mailbox steps carry a value");
    checkThat(p.libosListGpuAddress == libosList, "libos list address retained");
    checkThat(p.booterLoad.mailbox0Input == 0xabcdef01u &&
          p.booterLoad.mailbox1Input == 0x12345678u,
          "booter load keeps the wpr metadata split for sec2");
    checkThat(p.booterLoad.mailbox0BeforeMailbox1 && p.booterLoad.startAfterMailboxes,
          "booter load internal order is the existing sequence plan");
    checkThat(p.normalBootOnly && !p.fwsecFrtsPlanned,
          "normal boot only; fwsec-frts not planned");
    checkThat(p.engineResetBeforeBcr && p.bcrCoreSelectRiscv && p.bcrValid && p.bcrBrFetch,
          "reset into risc-v: reset, then bcr riscv|valid|brfetch");
    checkThat(!p.hsFalconPathWritesBcr, "hs falcon path writes no bcr");
    checkThat(p.resetIntoRiscvBeforeLibosMailboxes && p.libosMailbox0BeforeMailbox1 &&
          p.libosMailboxesBeforeBooterLoad,
          "reset, libos mailboxes, booter load order flags");
    checkThat(!p.runtimeWriteAuthorized && !p.booterLoad.runtimeWriteAuthorized,
          "bootstrap order never authorizes runtime writes");

    NVGspBootstrapWriteOrderPlan out = {};
    std::memset(&out, 0xA5, sizeof(out));
    const auto before = out;
    checkThat(nvGspPlanGa107BootstrapWriteOrder(
              blob.data(), blob.size(), &observed,
              image.data(), image.size(), wprMeta, libosList, nullptr) ==
          NV_GSP_BOOTSTRAP_ORDER_ERR_NULL_OUTPUT,
          "bootstrap null output refused");
    checkThat(nvGspPlanGa107BootstrapWriteOrder(
              blob.data(), blob.size(), &observed,
              image.data(), image.size(), wprMeta, 0u, &out) ==
          NV_GSP_BOOTSTRAP_ORDER_ERR_LIBOS_MAILBOX,
          "zero libos list address refused");
    checkThat(nvGspPlanGa107BootstrapWriteOrder(
              blob.data(), blob.size(), &observed,
              image.data(), image.size(), wprMeta, libosList + 1u, &out) ==
          NV_GSP_BOOTSTRAP_ORDER_ERR_LIBOS_MAILBOX,
          "unaligned libos list address refused");
    checkThat(nvGspPlanGa107BootstrapWriteOrder(
              blob.data(), blob.size(), &observed,
              image.data(), image.size(), 0u, libosList, &out) ==
          NV_GSP_BOOTSTRAP_ORDER_ERR_BOOTER_PLAN,
          "zero wpr metadata refused through the booter planner");
    checkThat(std::memcmp(&out, &before, sizeof(out)) == 0,
          "bootstrap refusals leave output byte-for-byte untouched");

    for (NVGspBooterHsU32 v = 0u; v <= NV_GSP_BOOTSTRAP_ORDER_VERDICT_LIMIT; ++v)
        checkThat(std::strcmp(nvGspBootstrapWriteOrderVerdictName(v), "unknown") != 0,
              "in-range bootstrap verdict named");
    checkThat(std::strcmp(nvGspBootstrapWriteOrderVerdictName(
                          NV_GSP_BOOTSTRAP_ORDER_VERDICT_LIMIT + 1u), "unknown") == 0,
          "out-of-range bootstrap verdict unknown");
    for (NVGspBooterHsU32 s = 0u; s <= NV_GSP_BOOTSTRAP_STEP_LIMIT; ++s)
        checkThat(std::strcmp(nvGspBootstrapWriteStepName(s), "unknown") != 0,
              "in-range bootstrap step named");
    checkThat(std::strcmp(nvGspBootstrapWriteStepName(
                          NV_GSP_BOOTSTRAP_STEP_LIMIT + 1u), "unknown") == 0,
          "out-of-range bootstrap step unknown");
}

// t-03be1b: all addresses/capacities below are synthetic caller facts. Only the
// immutable Booter bytes are real. No test reads a register or claims a DMA map.
static const std::uint64_t kWprDma = 0x234567000ull;

static NVGspBooterSec2Inputs sec2Inputs(std::size_t imageBytes)
{
    NVGspBooterSec2Inputs in = {};
    in.firmwareDmaAddress = 0x123456780000ull;
    in.firmwareDmaBytes = imageBytes;
    in.wprMetaDmaBytes = 0x1000;
    in.chipId0 = 0x177000a1;
    in.imemCapacityBytes = 0x10000;
    in.dmemCapacityBytes = 0x10000;
    in.bareMetalSilicon = true;
    in.firmwareCoherentSysmem = true;
    in.firmwareGpuContiguous = true;
    in.wprMetaGpuContiguous = true;
    return in;
}

static NVGspBooterSec2Facts sec2Facts()
{
    NVGspBooterSec2Facts f = {};
    f.afterResetHwcfg2Read = true; f.afterResetHwcfg2 = 0x400;
    f.afterResetBcrRead = true; f.afterResetBcr = 0x111;
    f.beforeStartCpuctlRead = true; f.beforeStartCpuctl = 0x40;
    return f;
}

static NVGspBooterSec2Plan sec2Plan(const std::vector<unsigned char> &blob,
    const std::vector<unsigned char> &image, const NVGspBooterFuseObservation &obs,
    const NVGspBooterSec2Inputs &in)
{
    NVGspBooterSec2Plan p = {};
    checkThat(nvGspPlanGa107BooterSec2(blob.data(), blob.size(), &obs, image.data(),
        image.size(), kWprDma, &in, &p) == NV_GSP_BOOTER_SEC2_OK, "SEC2 full plan accepted");
    return p;
}

static NVGspBooterSec2Step expectedStep(NVGspBooterSec2Kind kind, unsigned reg,
    unsigned value = 0, unsigned mask = 0, unsigned us = 0)
{
    NVGspBooterSec2Step s = {};
    s.kind = kind; s.reg = reg; s.value = value; s.mask = mask; s.timeoutUs = us;
    return s;
}

static bool sameStep(const NVGspBooterSec2Step &a, const NVGspBooterSec2Step &b)
{
    return a.kind == b.kind && a.reg == b.reg && a.mask == b.mask && a.value == b.value &&
        a.timeoutUs == b.timeoutUs && a.onTimeout == b.onTimeout && a.capture == b.capture &&
        a.region == b.region && a.block == b.block && a.policyOnly == b.policyOnly;
}

// Source keys B/G/F/T/S/A are defined beside the implementation. Golden values
// are literal GA102 register values, NOT values computed with its macros.
static std::vector<NVGspBooterSec2Step> goldenSec2Trace()
{
    std::vector<NVGspBooterSec2Step> g;
    g.push_back(expectedStep(NV_GSP_SEC2_POLL32, 0x8400f4, 0x80000000, 0x80000000, 150));
    g.back().onTimeout = NV_GSP_SEC2_IGNORE_TIMEOUT;
    g.push_back(expectedStep(NV_GSP_SEC2_RMW32, 0x8403c0, 1, 1));
    // S:70-84, falcon_common.h:64: ten real reads on each side, not a delay.
    for (unsigned i = 0; i < 10; ++i) g.push_back(expectedStep(NV_GSP_SEC2_READ32, 0x8403c0));
    g.push_back(expectedStep(NV_GSP_SEC2_DELAY_US, 0, 0, 0, 10)); g.back().policyOnly = true;
    g.push_back(expectedStep(NV_GSP_SEC2_RMW32, 0x8403c0, 0, 1));
    for (unsigned i = 0; i < 10; ++i) g.push_back(expectedStep(NV_GSP_SEC2_READ32, 0x8403c0));
    g.push_back(expectedStep(NV_GSP_SEC2_POLL32, 0x8400f4, 0, 0x1000, 20000));
    g.push_back(expectedStep(NV_GSP_SEC2_READ32, 0x8400f4)); g.back().capture = NV_GSP_SEC2_AFTER_RESET_HWCFG2;
    g.push_back(expectedStep(NV_GSP_SEC2_READ32, 0x841668)); g.back().capture = NV_GSP_SEC2_AFTER_RESET_BCR;
    g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x841668, 0)); // F:145-146
    g.push_back(expectedStep(NV_GSP_SEC2_POLL32, 0x841668, 1, 1, 10000));
    g.push_back(expectedStep(NV_GSP_SEC2_POLL32, 0x8400f4, 0, 0x1000, 20000)); g.back().policyOnly = true;
    g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x840084, 0x177000a1));
    g.push_back(expectedStep(NV_GSP_SEC2_READ32, 0x840040)); // B:50-51 diagnostic reads
    g.push_back(expectedStep(NV_GSP_SEC2_READ32, 0x840044));
    g.push_back(expectedStep(NV_GSP_SEC2_RMW32, 0x840624, 0x80, 0x80)); // T:263-270
    g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x84010c, 0));
    g.push_back(expectedStep(NV_GSP_SEC2_RMW32, 0x840600, 5, 7)); // G:216-219

    // G:119-148,233-271. Actual load fixture: code VA/source 0x100, code size
    // 0x8900; data source 0x8a00, size 0x6200. The image address is > 40 bits
    // so BASE1 must be nonzero. G programs each region's base once.
    for (unsigned region = 1; region <= 2; ++region) {
        const unsigned start = static_cast<unsigned>(g.size());
        g.push_back(expectedStep(NV_GSP_SEC2_POLL32, 0x840118, 0, 1, 2000000));
        g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x840110, region == 1 ? 0x34567800 : 0x3456788a));
        g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x840128, 0x12));
        for (unsigned i = start; i < start + 3; ++i) { g[i].region = region; g[i].block = ~0u; }
        const unsigned blocks = region == 1 ? 137 : 98;
        for (unsigned b = 0; b < blocks; ++b) {
            const unsigned first = static_cast<unsigned>(g.size());
            g.push_back(expectedStep(NV_GSP_SEC2_POLL32, 0x840118, 0, 1, 2000000));
            g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x840114, b * 256));
            g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x84011c, b * 256 + (region == 1 ? 0x100 : 0)));
            g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x840118, region == 1 ? 0x614 : 0x600));
            g.push_back(expectedStep(NV_GSP_SEC2_POLL32, 0x840118, 2, 2, 2000000));
            g.back().policyOnly = b + 1 != blocks; // only region-end IDLE is OpenRM
            for (unsigned i = first; i < first + 5; ++i) { g[i].region = region; g[i].block = b; }
        }
    }
    // G:154-164,274-296: PKC then engine then ucode then RSA3K; NOT numeric
    // register order. The CPUCTL read chooses exactly one STARTCPU destination.
    g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x841210, 0x10));
    g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x84119c, 1));
    g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x841198, 3));
    g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x841180, 1));
    g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x840104, 0x100));
    g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x840040, 0x34567000));
    g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x840044, 2));
    g.push_back(expectedStep(NV_GSP_SEC2_READ32, 0x840100)); g.back().capture = NV_GSP_SEC2_BEFORE_START_CPUCTL;
    g.push_back(expectedStep(NV_GSP_SEC2_WRITE32, 0x840130, 2));
    g.push_back(expectedStep(NV_GSP_SEC2_POLL32, 0x840100, 0x10, 0x10, 2000000));
    g.back().onTimeout = NV_GSP_SEC2_READBACK_THEN_ABORT;
    g.push_back(expectedStep(NV_GSP_SEC2_READ32, 0x840040)); g.back().capture = NV_GSP_SEC2_RESULT_MAILBOX0;
    g.push_back(expectedStep(NV_GSP_SEC2_READ32, 0x840044)); g.back().capture = NV_GSP_SEC2_RESULT_MAILBOX1;
    g.push_back(expectedStep(NV_GSP_SEC2_CHECK_STATUS, 0x840040, 0, 0xffffffff));
    return g;
}

static void testSec2Trace(const std::vector<unsigned char> &blob)
{
    std::puts("6. indexable SEC2 trace matches every ordered source-backed operation");
    const auto obs = observation(0); const auto image = privateImage(blob, obs);
    const auto p = sec2Plan(blob, image, obs, sec2Inputs(image.size()));
    const auto f = sec2Facts(); const auto golden = goldenSec2Trace();
    checkThat(p.stepCount == 1230 && golden.size() == 1230, "exact trace length including explicit policy waits");
    bool aperture = true, noRiscvStart = true;
    for (unsigned i = 0; i < golden.size(); ++i) {
        NVGspBooterSec2Step actual = {};
        const auto result = nvGspBooterSec2StepAt(&p, i, &f, &actual);
        const bool match = result == NV_GSP_BOOTER_SEC2_OK && sameStep(actual, golden[i]);
        if (!match) std::printf("  trace[%u] result=%u kind=%u reg=%x mask=%x value=%x\n",
            i, result, static_cast<unsigned>(actual.kind), actual.reg, actual.mask, actual.value);
        checkThat(match, "ordered trace entry including offset/value/poll/capture/policy fields");
        if (actual.kind != NV_GSP_SEC2_DELAY_US && actual.kind != NV_GSP_SEC2_SKIP)
            aperture &= nvIsInSecAperture(actual.reg) && !nvIsInGspAperture(actual.reg) && !(actual.reg & 3);
        if (actual.kind == NV_GSP_SEC2_WRITE32 && actual.reg == 0x841668) noRiscvStart &= actual.value == 0;
    }
    checkThat(aperture, "every register belongs to SEC2, not GSP");
    checkThat(noRiscvStart, "SEC2 Falcon selection never programs 0x111");
    // RMW must preserve existing unrelated fields; the observed trace's 0x115
    // is not a universal TRANSCFG write value.
    checkThat(((0xa5a51230u & ~golden[35].mask) | golden[35].value) == 0xa5a51235u,
              "TRANSCFG mask preserves all non-target/memory-type bits");
    checkThat(((0xa5a51210u & ~golden[33].mask) | golden[33].value) == 0xa5a51290u,
              "FBIF context mask preserves unrelated bits");
    checkThat(nvGspBooterRecoverySequenceValid(&p.sequence), "detailed sequence remains usable by existing recovery owner");
    checkThat(!p.sequence.runtimeWriteAuthorized && !p.sequence.timeoutRecoveryProven, "trace construction grants no execution/recovery authority");
}

static void checkStepRefusal(const NVGspBooterSec2Plan &p, unsigned index,
    const NVGspBooterSec2Facts *facts, unsigned expected)
{
    NVGspBooterSec2Step out; std::memset(&out, 0xa5, sizeof(out));
    unsigned char before[sizeof(out)]; std::memcpy(before, &out, sizeof(out));
    checkThat(nvGspBooterSec2StepAt(&p, index, facts, &out) == expected, "precise step refusal");
    checkThat(std::memcmp(before, &out, sizeof(out)) == 0, "step refusal leaves every output byte untouched");
}

static void testSec2LateFacts(const std::vector<unsigned char> &blob)
{
    std::puts("7. post-reset and pre-start facts gate only their own trace point");
    const auto obs = observation(0); const auto image = privateImage(blob, obs);
    const auto p = sec2Plan(blob, image, obs, sec2Inputs(image.size()));
    NVGspBooterSec2Step out = {}; NVGspBooterSec2Facts f = {};
    checkThat(nvGspBooterSec2StepAt(&p, 0, nullptr, &out) == 0, "pre-reset trace does not invent future reads");
    checkStepRefusal(p, 26, nullptr, NV_GSP_BOOTER_SEC2_ERR_FACTS);
    checkStepRefusal(p, 26, &f, NV_GSP_BOOTER_SEC2_ERR_FACTS);
    f.afterResetHwcfg2Read = true;
    for (unsigned i : {26u, 27u, 28u}) {
        checkThat(nvGspBooterSec2StepAt(&p, i, &f, &out) == 0 && out.kind == NV_GSP_SEC2_SKIP && out.reg == 0,
                  "RISC-V-disabled skips BCR read/write/poll without requiring BCR fact");
    }
    f.afterResetHwcfg2 = 0x400;
    checkThat(nvGspBooterSec2StepAt(&p, 26, &f, &out) == 0 && out.capture == NV_GSP_SEC2_AFTER_RESET_BCR,
              "BCR read step is available before its result exists");
    checkStepRefusal(p, 27, &f, NV_GSP_BOOTER_SEC2_ERR_FACTS);
    f.afterResetBcrRead = true;
    for (unsigned bcr : {0u, 1u}) {
        f.afterResetBcr = bcr;
        checkThat(nvGspBooterSec2StepAt(&p, 27, &f, &out) == 0 && out.kind == NV_GSP_SEC2_SKIP,
                  "already Falcon skips write regardless of VALID");
        checkThat(nvGspBooterSec2StepAt(&p, 28, &f, &out) == 0 && out.kind == NV_GSP_SEC2_SKIP,
                  "already Falcon skips VALID wait, matching upstream branch");
    }
    f = sec2Facts();
    const unsigned start = p.stepCount - 5;
    for (unsigned ctl : {0u, 0x10u, 0x40u, 0x50u}) {
        f.beforeStartCpuctl = ctl;
        checkThat(nvGspBooterSec2StepAt(&p, start, &f, &out) == 0 && out.value == 2 &&
                  out.reg == ((ctl & 0x40) ? 0x840130u : 0x840100u), "STARTCPU chooses exactly the alias-enabled destination");
    }
    f.beforeStartCpuctlRead = false;
    checkStepRefusal(p, start, &f, NV_GSP_BOOTER_SEC2_ERR_FACTS);
    for (unsigned bad : {0xffffffffu, 0xbadf0010u}) {
        f = sec2Facts(); f.afterResetHwcfg2 = bad;
        checkStepRefusal(p, 26, &f, NV_GSP_BOOTER_SEC2_ERR_FACTS);
        f = sec2Facts(); f.afterResetBcr = bad;
        checkStepRefusal(p, 27, &f, NV_GSP_BOOTER_SEC2_ERR_FACTS);
        f = sec2Facts(); f.beforeStartCpuctl = bad;
        checkStepRefusal(p, start, &f, NV_GSP_BOOTER_SEC2_ERR_FACTS);
    }
    checkStepRefusal(p, p.stepCount, &f, NV_GSP_BOOTER_SEC2_ERR_INDEX);
    checkStepRefusal(p, 0xffffffffu, &f, NV_GSP_BOOTER_SEC2_ERR_INDEX);
    checkThat(nvGspBooterSec2StepAt(&p, 0, &f, nullptr) == NV_GSP_BOOTER_SEC2_ERR_OUTPUT, "null step output refused");
    checkThat(nvGspBooterSec2StepAt(nullptr, 0, &f, &out) == NV_GSP_BOOTER_SEC2_ERR_INPUT, "null plan refused");
}

static void checkSec2Refusal(const std::vector<unsigned char> &blob, const std::vector<unsigned char> &image,
    const NVGspBooterFuseObservation &obs, const NVGspBooterSec2Inputs &in, std::uint64_t wpr, unsigned expected)
{
    NVGspBooterSec2Plan out; std::memset(&out, 0xa5, sizeof(out));
    unsigned char before[sizeof(out)]; std::memcpy(before, &out, sizeof(out));
    const auto sourceBefore = blob; const auto imageBefore = image;
    const auto result = nvGspPlanGa107BooterSec2(blob.data(), blob.size(), &obs,
        image.data(), image.size(), wpr, &in, &out);
    if (result != expected) std::printf("  SEC2 refusal got %u expected %u\n", result, expected);
    checkThat(result == expected, "precise full-plan refusal");
    checkThat(std::memcmp(&out, before, sizeof(out)) == 0, "full-plan refusal atomic");
    checkThat(blob == sourceBefore && image == imageBefore, "plan never edits source or private firmware");
}

static void testSec2Bounds(const std::vector<unsigned char> &blob)
{
    std::puts("8. DMA extents, capacities, source shapes, metadata and index bounds");
    const auto obs = observation(0); const auto image = privateImage(blob, obs);
    const auto good = sec2Inputs(image.size()); const auto p = sec2Plan(blob, image, obs, good);
    for (std::uint64_t address : {0ull, good.firmwareDmaAddress + 1, 0x2000000000000ull, 0xffffffffffffff00ull}) {
        auto in = good; in.firmwareDmaAddress = address;
        checkSec2Refusal(blob, image, obs, in, kWprDma, NV_GSP_BOOTER_SEC2_ERR_MAPPING);
    }
    for (std::uint64_t bytes : {0ull, static_cast<unsigned long long>(image.size() - 1), ~0ull}) {
        auto in = good; in.firmwareDmaBytes = bytes;
        checkSec2Refusal(blob, image, obs, in, kWprDma, NV_GSP_BOOTER_SEC2_ERR_MAPPING);
    }
    auto in = good; in.firmwareDmaAddress = 0x2000000000000ull - image.size();
    auto edge = sec2Plan(blob, image, obs, in); const auto facts = sec2Facts(); NVGspBooterSec2Step step = {};
    checkThat(nvGspBooterSec2DmaLimit() == 0x1ffffffffffffull, "DMATRFBASE pair has 49-bit byte reach");
    checkThat(nvGspBooterSec2StepAt(&edge, 38, &facts, &step) == 0 && step.value == 0x1ff,
              "all nine BASE1 bits survive at highest legal mapping");
    in.firmwareDmaBytes++;
    checkSec2Refusal(blob, image, obs, in, kWprDma, NV_GSP_BOOTER_SEC2_ERR_MAPPING);
    for (unsigned which = 0; which < 3; ++which) {
        in = good;
        if (which == 0) in.firmwareCoherentSysmem = false;
        if (which == 1) in.firmwareGpuContiguous = false;
        if (which == 2) in.firmwareDmaAddress = kWprDma;
        checkSec2Refusal(blob, image, obs, in, kWprDma, NV_GSP_BOOTER_SEC2_ERR_MAPPING);
    }
    for (unsigned capacity : {0u, 0x8800u, 0x10001u, 0x1000100u}) {
        in = good; in.imemCapacityBytes = capacity;
        checkSec2Refusal(blob, image, obs, in, kWprDma, NV_GSP_BOOTER_SEC2_ERR_CAPACITY);
    }
    in = good; in.dmemCapacityBytes = 0x6100;
    checkSec2Refusal(blob, image, obs, in, kWprDma, NV_GSP_BOOTER_SEC2_ERR_CAPACITY);
    in = good; in.imemCapacityBytes = 0x8900; in.dmemCapacityBytes = 0x6200;
    checkThat(sec2Plan(blob, image, obs, in).valid, "exact destination capacities accepted");
    for (unsigned which = 0; which < 3; ++which) {
        in = good;
        if (which == 0) in.wprMetaGpuContiguous = false;
        if (which == 1) in.wprMetaDmaBytes = 4095;
        if (which == 2) in.wprMetaDmaBytes = ~0ull;
        checkSec2Refusal(blob, image, obs, in, kWprDma, NV_GSP_BOOTER_SEC2_ERR_WPR);
    }
    checkSec2Refusal(blob, image, obs, good, kWprDma + 1, NV_GSP_BOOTER_SEC2_ERR_WPR);
    in = good; in.wprMetaDmaBytes = 4097;
    checkSec2Refusal(blob, image, obs, in, kWprDma, NV_GSP_BOOTER_SEC2_ERR_WPR);
    in.wprMetaDmaBytes = 0xfffffffffffff000ull;
    checkSec2Refusal(blob, image, obs, in, kWprDma, NV_GSP_BOOTER_SEC2_ERR_WPR);
    for (auto address : {0x00000001badf0000ull, 0xbadf000100000000ull})
        checkSec2Refusal(blob, image, obs, good, address, NV_GSP_BOOTER_SEC2_ERR_WPR);
    NVGspBooterSec2Plan besideSentinel = {};
    checkThat(nvGspPlanGa107BooterSec2(blob.data(), blob.size(), &obs, image.data(), image.size(),
              0x00000001bade0000ull, &good, &besideSentinel) == NV_GSP_BOOTER_SEC2_OK,
              "adjacent readable WPR mailbox words are accepted");
    for (unsigned which = 0; which < 3; ++which) {
        in = good;
        if (which == 0) in.bareMetalSilicon = false;
        if (which == 1) in.chipId0 = 0xffffffff;
        if (which == 2) in.chipId0 = 0x176000a1;
        checkSec2Refusal(blob, image, obs, in, kWprDma, NV_GSP_BOOTER_SEC2_ERR_CHIP);
    }
    auto changedImage = image; changedImage[0x50] ^= 1;
    checkSec2Refusal(blob, changedImage, obs, good, kWprDma, NV_GSP_BOOTER_SEC2_ERR_SEQUENCE);
    // Header-only mutations retain the same payload and patch, separating DMA
    // shape validation from byte-for-byte private-image matching.
    const auto write32 = [](std::vector<unsigned char> &b, unsigned off, unsigned value) {
        for (unsigned i = 0; i < 4; ++i) b[off + i] = static_cast<unsigned char>(value >> (8 * i));
    };
    const unsigned loadHeader = nvGspBooterHsRead32(blob.data() + 24 + 28);
    for (unsigned bytes : {0x8901u, 0xffffffffu}) {
        auto changed = blob; write32(changed, loadHeader + 24, bytes);
        checkSec2Refusal(changed, image, obs, good, kWprDma, NV_GSP_BOOTER_SEC2_ERR_SEQUENCE);
    }
    auto shortDmem = blob; write32(shortDmem, loadHeader + 12, 0x100);
    checkSec2Refusal(shortDmem, image, obs, good, kWprDma, NV_GSP_BOOTER_SEC2_ERR_SEQUENCE);
    // In-memory descriptor mutations are NOT executable firmware. They prove
    // variable block-count arithmetic, without inventing a second container.
    auto small = blob;
    write32(small, loadHeader + 24, 0x100);
    write32(small, loadHeader + 12, 0x200);
    const auto shorter = sec2Plan(small, image, obs, good);
    checkThat(shorter.stepCount == 70, "one IMEM and two DMEM blocks have bounded independent length");
    checkThat(nvGspBooterSec2StepAt(&shorter, 43, &facts, &step) == 0 &&
              step.region == 1 && step.kind == NV_GSP_SEC2_POLL32 && !step.policyOnly,
              "single-block IMEM ends with source-mandated IDLE");
    checkThat(nvGspBooterSec2StepAt(&shorter, 44, &facts, &step) == 0 &&
              step.region == 2 && step.block == ~0u && step.mask == 1,
              "DMEM setup immediately follows proven IMEM idle");
    checkThat(nvGspBooterSec2StepAt(&shorter, 57, &facts, &step) == 0 &&
              step.reg == 0x841210 && step.value == 0x10, "BROM follows the last variable-count DMEM wait");
    for (unsigned which = 0; which < 8; ++which) {
        auto bad = p;
        if (which == 0) ++bad.stepCount;
        if (which == 1) bad.sequence.secureImemTransferCount = 0xffffffff;
        if (which == 2) bad.sequence.dmemSourceOffset = 0xffffff00;
        if (which == 3) bad.sequence.secureImemBytes = 0xffffff00;
        if (which == 4) bad.sequence.pkcDataOffset = 0xffffffff;
        if (which == 5) bad.sequence.quarantineWprMetaBackingOnBootTimeout = false;
        if (which == 6) bad.sequence.runtimeWriteAuthorized = true;
        if (which == 7) bad.sequence.secondMemoryScrubWaitRequired = false;
        checkStepRefusal(bad, 0, nullptr, NV_GSP_BOOTER_SEC2_ERR_SEQUENCE);
    }
    NVGspBooterSec2Plan sentinel; std::memset(&sentinel, 0xa5, sizeof(sentinel));
    unsigned char before[sizeof(sentinel)]; std::memcpy(before, &sentinel, sizeof(sentinel));
    checkThat(nvGspPlanGa107BooterSec2(blob.data(), blob.size(), &obs, image.data(), image.size(),
              kWprDma, nullptr, &sentinel) == NV_GSP_BOOTER_SEC2_ERR_INPUT, "missing DMA facts refused");
    checkThat(std::memcmp(before, &sentinel, sizeof(sentinel)) == 0, "null facts refusal atomic");
    checkThat(nvGspPlanGa107BooterSec2(blob.data(), blob.size(), &obs, image.data(), image.size(),
              kWprDma, &good, nullptr) == NV_GSP_BOOTER_SEC2_ERR_OUTPUT, "null full-plan output refused");
    auto aliasImage = image;
    checkThat(nvGspPlanGa107BooterSec2(blob.data(), blob.size(), &obs, aliasImage.data(), aliasImage.size(),
              kWprDma, &good, reinterpret_cast<NVGspBooterSec2Plan *>(aliasImage.data())) == NV_GSP_BOOTER_SEC2_ERR_ALIAS,
              "full-plan output cannot alias private firmware");
    checkThat(aliasImage == image, "aliased private firmware stays untouched");
    auto aliasPlan = p;
    unsigned char planBefore[sizeof(aliasPlan)]; std::memcpy(planBefore, &aliasPlan, sizeof(aliasPlan));
    checkThat(nvGspBooterSec2StepAt(&aliasPlan, 0, &facts,
              reinterpret_cast<NVGspBooterSec2Step *>(&aliasPlan)) == NV_GSP_BOOTER_SEC2_ERR_ALIAS,
              "step output cannot alias its plan");
    checkThat(std::memcmp(planBefore, &aliasPlan, sizeof(aliasPlan)) == 0, "aliased plan stays untouched");
    for (unsigned v = 0; v <= NV_GSP_BOOTER_SEC2_VERDICT_LIMIT; ++v)
        checkThat(std::strcmp(nvGspBooterSec2VerdictName(v), "unknown") != 0, "SEC2 verdict named");
    checkThat(std::strcmp(nvGspBooterSec2VerdictName(NV_GSP_BOOTER_SEC2_VERDICT_LIMIT + 1), "unknown") == 0,
              "unknown SEC2 verdict is not success");
}

static void testSec2PollAndRetention(const std::vector<unsigned char> &blob)
{
    std::puts("9. poll semantics and timeout/readback never manufacture retirement proof");
    const auto obs = observation(0); const auto image = privateImage(blob, obs);
    const auto p = sec2Plan(blob, image, obs, sec2Inputs(image.size())); const auto f = sec2Facts();
    NVGspBooterSec2Step ready = {}, scrub = {}, room = {}, idle = {}, halt = {};
    checkThat(nvGspBooterSec2StepAt(&p, 0, &f, &ready) == 0 &&
              nvGspBooterSec2StepAt(&p, 24, &f, &scrub) == 0 &&
              nvGspBooterSec2StepAt(&p, 36, &f, &room) == 0 &&
              nvGspBooterSec2StepAt(&p, 43, &f, &idle) == 0 &&
              nvGspBooterSec2StepAt(&p, p.stepCount - 4, &f, &halt) == 0, "poll entries located");
    checkThat(nvGspBooterSec2JudgePoll(ready, 0, 149) == NV_GSP_SEC2_POLL_PENDING, "RESET_READY before deadline pending");
    checkThat(nvGspBooterSec2JudgePoll(ready, 0, 150) == NV_GSP_SEC2_POLL_NONFATAL_TIMEOUT, "RESET_READY timeout alone is nonfatal");
    checkThat(nvGspBooterSec2JudgePoll(ready, 0x80000000, 150) == NV_GSP_SEC2_POLL_SATISFIED, "ready predicate wins at deadline");
    checkThat(nvGspBooterSec2JudgePoll(ready, 0xffffffff, 0) == NV_GSP_SEC2_POLL_UNREADABLE, "all-ones cannot become RESET_READY");
    checkThat(nvGspBooterSec2JudgePoll(scrub, 0x1000, 19999) == NV_GSP_SEC2_POLL_PENDING, "scrub busy is inverse sense");
    checkThat(nvGspBooterSec2JudgePoll(scrub, 0x1000, 20000) == NV_GSP_SEC2_POLL_FATAL_TIMEOUT, "scrub timeout is fatal");
    checkThat(nvGspBooterSec2JudgePoll(scrub, 0, 20000) == NV_GSP_SEC2_POLL_SATISFIED, "scrub zero is done");
    checkThat(nvGspBooterSec2JudgePoll(room, 0, 0) == NV_GSP_SEC2_POLL_SATISFIED, "queue room does not require idle");
    checkThat(nvGspBooterSec2JudgePoll(room, 3, 2000000) == NV_GSP_SEC2_POLL_FATAL_TIMEOUT, "IDLE does not excuse FULL");
    checkThat(nvGspBooterSec2JudgePoll(idle, 0, 0) == NV_GSP_SEC2_POLL_PENDING, "not-full is not DMA retirement");
    checkThat(nvGspBooterSec2JudgePoll(idle, 2, 2000000) == NV_GSP_SEC2_POLL_SATISFIED, "DMA idle observed at deadline");
    checkThat(nvGspBooterSec2JudgePoll(idle, 0, 2000000) == NV_GSP_SEC2_POLL_FATAL_TIMEOUT, "DMA timeout cannot advance");
    checkThat(nvGspBooterSec2JudgePoll(halt, 0, 2000000) == NV_GSP_SEC2_POLL_HALT_TIMEOUT, "halt timeout preserves readback-before-failure path");
    checkThat(nvGspBooterSec2JudgePoll(halt, 0x10, 2000000) == NV_GSP_SEC2_POLL_SATISFIED, "halt predicate at deadline succeeds");
    checkThat(nvGspBooterSec2JudgePoll(halt, 0xbadf0010, 0) == NV_GSP_SEC2_POLL_UNREADABLE, "priv-error cannot look halted");
    checkThat(nvGspBooterSec2JudgeCompletion(NV_GSP_SEC2_POLL_HALT_TIMEOUT, true, 0, true, 0) == NV_GSP_SEC2_COMPLETION_UNPROVEN_HALT,
              "zero mailbox after timed-out halt is not success");
    checkThat(nvGspBooterSec2JudgeCompletion(NV_GSP_SEC2_POLL_SATISFIED, true, 1, true, 0) == NV_GSP_SEC2_COMPLETION_MAILBOX_FAILURE,
              "nonzero mailbox0 after halt is Booter failure");
    checkThat(nvGspBooterSec2JudgeCompletion(NV_GSP_SEC2_POLL_SATISFIED, true, 0, true, 42) == NV_GSP_SEC2_COMPLETION_OK,
              "mailbox1 is diagnostic, not the success code");
    checkThat(nvGspBooterSec2JudgeCompletion(NV_GSP_SEC2_POLL_SATISFIED, true, 0, false, 0) == NV_GSP_SEC2_COMPLETION_UNREADABLE,
              "missing ordered readback refuses completion");
    for (unsigned event : {NV_GSP_BOOTER_RECOVERY_EVENT_FIRMWARE_DMA_TIMEOUT,
                           NV_GSP_BOOTER_RECOVERY_EVENT_BOOT_HALT_TIMEOUT,
                           NV_GSP_BOOTER_RECOVERY_EVENT_MAILBOX0_FAILURE}) {
        NVGspBooterRecoveryObservation o = {}; o.event = event; o.postFailureResetObserved = true;
        o.haltProven = event == NV_GSP_BOOTER_RECOVERY_EVENT_MAILBOX0_FAILURE;
        o.mailbox0Observed = event != NV_GSP_BOOTER_RECOVERY_EVENT_FIRMWARE_DMA_TIMEOUT;
        o.mailbox0Value = o.haltProven ? 1 : 0;
        NVGspBooterRecoveryPlan r = {};
        checkThat(nvGspPlanGa107BooterRecovery(&p.sequence, &o, &r) == NV_GSP_BOOTER_RECOVERY_OK, "existing recovery accepts detailed sequence");
        checkThat(event == NV_GSP_BOOTER_RECOVERY_EVENT_FIRMWARE_DMA_TIMEOUT ?
            r.quarantineFirmwareStaging && !r.firmwareStagingReleaseAuthorized :
            r.quarantineWprMeta && !r.wprMetaReleaseAuthorized, "uncertain backing stays retained/quarantined");
        checkThat(!r.postFailureResetAllowsBackingRelease && !r.retryAuthorized && !r.runtimeWriteAuthorized,
                  "observed reset cannot grant release, retry or write permission");
    }
}

int main()
{
    const auto loadBlob = load(NV_FIRMWARE_DIR "/booter_load-570.144.bin");
    const auto unloadBlob = load(NV_FIRMWARE_DIR "/booter_unload-570.144.bin");
    if (loadBlob.empty() || unloadBlob.empty())
        return 1;

    testLoadGolden(loadBlob);
    testUnloadGolden(unloadBlob);
    testRunPlanFailuresAreClosed(loadBlob);
    testVerdictsAndAtomicity(loadBlob);
    testBootstrapWriteOrder(loadBlob);
    testSec2Trace(loadBlob);
    testSec2LateFacts(loadBlob);
    testSec2Bounds(loadBlob);
    testSec2PollAndRetention(loadBlob);

    std::printf("\n%d checks, %d failures\n", static_cast<int>(gChecks), static_cast<int>(gFailures));
    return gFailures == 0 ? 0 : 1;
}
