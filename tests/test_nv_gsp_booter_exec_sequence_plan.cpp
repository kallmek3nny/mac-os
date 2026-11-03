// SPDX-License-Identifier: MIT
#include "NVGspBooterExecSequencePlan.hpp"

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

    std::printf("\n%d checks, %d failures\n", static_cast<int>(gChecks), static_cast<int>(gFailures));
    return gFailures == 0 ? 0 : 1;
}
