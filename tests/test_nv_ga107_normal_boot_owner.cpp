// SPDX-License-Identifier: MIT
#include "NVGa107NormalBootOwner.hpp"
#include "NVGspWprCandidate.hpp"
#include "nv_fwsec_test_fixture.hpp"
#include "nv_libos_test_fixture.hpp"
#include "nv_bootloader_test_fixture.hpp"
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>

#ifndef NV_FIRMWARE_DIR
#define NV_FIRMWARE_DIR "reference/ga107-firmware"
#endif

static int gChecks = 0, gFailures = 0;

static bool checkBool(const char *label, bool passed)
{
    ++gChecks;
    if (!passed) {
        ++gFailures;
        std::printf("FAIL: %s\n", label);
    }
    return passed;
}

// Synthetic register contents. Only the version register for FWSEC ID 9
// and the separate SEC2 Booter Load fuse answer version reads.
static NVU32 readBootRegister(void *, NVU32 reg)
{
    if (reg == nvGspFalconReg(NV_PFALCON_FALCON_HWCFG)) return (128u << 9) | 256u;
    if (reg == nvSecFalconReg(NV_PFALCON_FALCON_HWCFG)) return (256u << 9) | 192u;
    if (reg == nvGspFalconReg(NV_PFALCON_FALCON_HWCFG2))
        return 1u << NV_PFALCON_FALCON_HWCFG2_RISCV_SHIFT;
    switch (reg) {
    case NV_PMC_BOOT_0: return 0x177000a1u;
    case NV_PMC_BOOT_42: return 0x177010a1u;
    case NV_GA107_GSP_DEBUG_DISABLE_REG: return 1u;
    case NV_GA107_BAR0_WIDTH_REG: return 0u;
    case 0x008241e0u: return 0u; // GSP ID 9, fuse version 0
    case 0x00824148u: return 0u; // SEC2 ID 3, fuse version 0
    default: return ~0u;
    }
}

static void testAttempt(const NVGa107NormalBootAttemptInput &input, NVGspBootPrefixInput &workspace);

static bool composePrefix(NVGspBootPrefixInput &prefix, NVBootloaderTestFixture &bootloader)
{
    auto fw = fwsec_test::make(checkBool);
    fwsec_test::makeBaseRom(fw.rom);
    const auto facts = nvGa107ObserveBootFacts(NV_GSP_GA107_PCI_VENDOR_ID, NV_GSP_GA107_PCI_DEVICE_ID,
                                               readBootRegister, nullptr);
    checkBool("register observation confirms GA107", facts.targetConfirmed);
    checkBool("debug-disable fuse selects production FWSEC",
              facts.debugFuseReadable && facts.debugFuseRaw == 1 && !facts.useDebugFwsec);
    checkBool("Falcon capacities come from their respective HWCFG registers",
              facts.gsp.imemBytes == 0x10000 && facts.gsp.dmemBytes == 0x8000 &&
              facts.sec2.imemBytes == 0xc000 && facts.sec2.dmemBytes == 0x10000);

    auto policy = nvVbiosAcquireDefaultPolicy();
    policy.useDebugFwsec = facts.useDebugFwsec;
    NVVbiosAcquireOutcome capture = {};
    auto &attempt = capture.attempts[0];
    if (!checkBool("held PCI ROM passes the chain walk and FWSEC lookup",
            nvVbiosValidateImage(fw.rom.data(), static_cast<NVU32>(fw.rom.size()), &policy, &attempt) == NV_VBIOS_ACQ_OK))
        return false;
    capture.attemptCount = 1;
    capture.selected = 0;
    capture.image = fw.rom.data();
    capture.imageBytes = attempt.imageBytes;
    checkBool("complete checksummed base ROM", attempt.chainComplete && attempt.chainVerdict == NV_VBIOS_ACQ_OK &&
              attempt.imageCount == 1 && attempt.imageBytes == fw.rom.size() && attempt.expansionRomOffset == 0 && attempt.byteSum8 == 0);
    checkBool("selected capture covers the complete chain", capture.selected < capture.attemptCount &&
              capture.attemptCount <= NV_VBIOS_ACQUIRE_MAX_ATTEMPTS && attempt.chainBytes == capture.imageBytes &&
              attempt.fetchedBytes >= capture.imageBytes);
    checkBool("lookup selected the production V3 descriptor", attempt.fwsecLookupRan && attempt.fwsecPresent &&
              attempt.fwsecVerdict == NV_FWSEC_OK && attempt.fwsec.appId == NV_FWSEC_APPID_FWSEC_PROD &&
              attempt.fwsec.descVersion == NV_FWSEC_DESC_VERSION_V3 && attempt.fwsec.descOffset == 0x200 &&
              attempt.fwsec.descSize == 428);
    const auto fwsecFuse = nvGa107ObserveFwsecFuse(facts, capture, readBootRegister, nullptr);
    checkBool("descriptor selects FWSEC fuse register nine", fwsecFuse.descriptorRead && fwsecFuse.ucodeId == 9 &&
              fwsecFuse.registerOffset == 0x008241e0u);
    checkBool("descriptor offers the observed fuse version", fwsecFuse.readable && fwsecFuse.raw == 0 &&
              fwsecFuse.version == 0 && fwsecFuse.signatureVersions == 1 && nvGa107FwsecSignatureVersionPresent(fwsecFuse));
    NVGa107NormalBootPrefixSources sources = {};
    if (!bootloader.load(NV_FIRMWARE_DIR "/bootloader-570.144.bin")) {
        checkBool("real WPR bootloader fixture loads", false);
        return false;
    }
    NVGspWprCandidateInput wpr = {};
    wpr.factsPrepared = wpr.sysmemPrepared = true;
    wpr.facts.fbSizeBytes = fw.meta.fbSize;
    wpr.facts.vgaWorkspacePolicyOffset = fw.meta.gspFwWprEnd + NV_GSP_WPR_ALIGNMENT_BYTES;
    wpr.facts.mmuLockValid = true;
    wpr.facts.mmuLockLo = fw.meta.gspFwWprEnd;
    wpr.sysmem.radix3RootGpuAddress = 0x40000000;
    wpr.sysmem.radix3ImageBytes = 0x400000;
    wpr.sysmem.bootGpuAddress = 0x30000000;
    wpr.sysmem.bootImageBytes = bootloader.plan.sourceBytes;
    wpr.sysmem.bootCodeOffset = bootloader.plan.monitorCodeOffset;
    wpr.sysmem.bootDataOffset = bootloader.plan.monitorDataOffset;
    wpr.sysmem.bootManifestOffset = bootloader.plan.manifestOffset;
    wpr.sysmem.valid = true;
    NVGspWprCandidatePlan candidate = {};
    if (!checkBool("WPR candidate provides layout and metadata",
            nvGspPlanGa107WprCandidate(&wpr, &candidate) == NV_GSP_WPR_CANDIDATE_OK))
        return false;
    sources.wprImageInput = candidate.imageInput;
    sources.bootloader = bootloader.bind(sources.wprImageInput, wpr.sysmem.bootGpuAddress);
    sources.wprMetadata = candidate.metadata;
    checkBool("MMU-lock placement preserves the FWSEC command's FRTS offset",
              sources.wprImageInput.mmuLockValid && sources.wprMetadata.frtsOffset == fw.meta.frtsOffset);
    sources.wprMetadataDmaAddress = 0x234560000ull;
    sources.wprMetadataMappingBytes = NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES;
    sources.libosListDmaAddress = 0x345670000ull;
    sources.libosListMappingBytes = NV_GSP_LIBOS_INIT_LIST_BYTES;

    std::ifstream file(NV_FIRMWARE_DIR "/booter_load-570.144.bin", std::ios::binary);
    const std::vector<unsigned char> booter(std::istreambuf_iterator<char>(file), {});
    NVGspBooterHsPlan hs = {};
    if (!checkBool("Booter Load fixture", nvGspPlanBooterHs(booter.data(), booter.size(), &hs) == NV_GSP_BOOTER_HS_OK))
        return false;
    auto &plan = sources.planSources;
    NVGspBooterFuseReadPlan fuse = {};
    if (!checkBool("GA107 fuse plan", nvGspPlanGa107BooterFuseRead(NV_GSP_GA107_PCI_VENDOR_ID,
            NV_GSP_GA107_PCI_DEVICE_ID, readBootRegister(nullptr, NV_PMC_BOOT_0), readBootRegister(nullptr, NV_PMC_BOOT_42),
            hs.ucodeId, &fuse) == NV_GSP_BOOTER_FUSE_OK) ||
        !checkBool("Booter Load fuse observation", nvGspDecodeGa107BooterFuse(&fuse,
            readBootRegister(nullptr, fuse.registerOffset), &plan.booterFuse) == NV_GSP_BOOTER_FUSE_OK))
        return false;
    std::vector<unsigned char> privateBooter(hs.firmwareBytes);
    NVGspBooterFusePatchPlan patch = {};
    if (!checkBool("staged Booter", nvGspBuildObservedBooterPrivateImage(booter.data(), booter.size(),
            &plan.booterFuse, privateBooter.data(), privateBooter.size(), &patch) == NV_GSP_BOOTER_FUSE_PATCH_OK))
        return false;
    plan.fwsecPrivateImage = fw.image.data();
    plan.fwsecPrivateImageBytes = static_cast<NVU32>(fw.image.size());
    plan.booterContainer = booter.data();
    plan.booterContainerBytes = static_cast<NVU32>(booter.size());
    plan.booterPrivateImage = privateBooter.data();
    plan.booterPrivateImageBytes = hs.firmwareBytes;
    plan.wprMetaDmaAddress = sources.wprMetadataDmaAddress;

    NVGa107NormalBootMapping mapping = {};
    mapping.fwsecDmaAddress = 0x123456780000ull;
    mapping.fwsecDmaBytes = fw.image.size();
    mapping.booterDmaAddress = 0x223456780000ull;
    mapping.booterDmaBytes = privateBooter.size();
    mapping.wprMetaDmaAddress = sources.wprMetadataDmaAddress;
    mapping.wprMetaDmaBytes = sources.wprMetadataMappingBytes;
    mapping.chipId0 = readBootRegister(nullptr, NV_PMC_BOOT_0);
    mapping.waitTimeoutUs = 1000;
    mapping.bareMetalSilicon = true;
    mapping.fwsecCoherentSysmem = mapping.fwsecGpuContiguous = true;
    mapping.booterCoherentSysmem = mapping.booterGpuContiguous = true;
    mapping.wprMetaGpuContiguous = true;
    NVGa107NormalBootInputs inputs = {};
    auto overlap = mapping;
    overlap.booterDmaAddress = mapping.fwsecDmaAddress;
    checkBool("shared FWSEC and Booter backing is refused before composition",
              nvGa107BuildNormalBootInputs(&facts, &fwsecFuse, &capture, &sources.wprMetadata, &overlap, &inputs) ==
              NV_GA107_BOOT_INPUTS_ERR_MAPPING && !inputs.valid);
    if (!checkBool("normal boot inputs admitted", nvGa107BuildNormalBootInputs(&facts, &fwsecFuse, &capture,
            &sources.wprMetadata, &mapping, &inputs) == NV_GA107_BOOT_INPUTS_OK && inputs.valid))
        return false;
    checkBool("admission binds selected ROM and metadata", inputs.fwsec.vbios == capture.image &&
              inputs.fwsec.vbiosBytes == capture.imageBytes && inputs.fwsec.wprMeta == &sources.wprMetadata);
    checkBool("admission binds independently observed capacities", inputs.fwsecRuntime.dmemCapacityBytes == facts.gsp.dmemBytes &&
               inputs.sec2Runtime.dmemCapacityBytes == facts.sec2.dmemBytes);
    NVGspCachedArgs610Input args = {};
    checkBool("owner queue layout", nvGspBuildQueuePlan610(0, &args.queue) == NV_GSP_QUEUE_PLAN_OK);
    std::vector<NVGspLibosU64> pages(args.queue.pageTableEntryCount);
    for (std::size_t i = 0; i < pages.size(); ++i)
        pages[i] = 0x456780000ull + i * 0x3000ull;
    args.queueTableAddress = pages.front();
    std::vector<unsigned char> shared(args.queue.sharedBytes), rmArgs(NV_GSP_CACHED_ARGS_PAGE_BYTES);
    NVGspLibosMemoryRegion list[NV_GSP_LIBOS_INIT_MAX_REGIONS] = {};
    NVGspLibos610Backing libos = {list, sizeof(list), sources.libosListDmaAddress,
        rmArgs.data(), NV_GSP_CACHED_ARGS_PAGE_BYTES, sources.libosListDmaAddress + 4096,
        shared.data(), args.queue.sharedBytes, pages.data(), args.queue.pageTableEntryCount, {}};
    NVLibosTestLogs logs;
    logs.bind(libos);
    NVGspLibosMailboxPlan listMailbox = {};
    checkBool("owner LibOS backing staged", nvGspStageLibos610(args, libos, &listMailbox) == NV_GSP_LIBOS_610_OK);
    testAttempt({&facts, &fwsecFuse, &capture, &mapping, &sources, &args.queue, &libos}, prefix);
    return checkBool("composed GA107 prefix", nvGa107BuildNormalBootPrefixInput(&inputs, &sources, &prefix) ==
                                                 NV_GA107_NORMAL_BOOT_PREFIX_OK);
}

struct Callbacks {
    unsigned reads = 0, writes = 0, clocks = 0, delays = 0;
    NVU32 reg = 0, value = 0;
    static constexpr NVU32 engineBeforeReset = 0xa5a50020u;

    static NVU32 read(void *ctx, NVU32 address)
    {
        auto &s = *static_cast<Callbacks *>(ctx);
        ++s.reads;
        if (s.writes) return ~0u; // Refuse the first propagation read after reset.
        if (address == NV_PFB_PRI_MMU_WPR2_ADDR_HI || address == NV_PFB_PRI_MMU_WPR2_ADDR_LO) return 0;
        if (address == NV_PGSP_FALCON_ENGINE) return engineBeforeReset;
        if (address == nvGspFalconReg(NV_PFALCON_FALCON_HWCFG2))
            return NVU32(NV_PFALCON_FALCON_HWCFG2_RESET_READY_MASK) << NV_PFALCON_FALCON_HWCFG2_RESET_READY_SHIFT;
        return ~0u;
    }
    static void write(void *ctx, NVU32 address, NVU32 word)
    {
        auto &s = *static_cast<Callbacks *>(ctx);
        ++s.writes;
        s.reg = address;
        s.value = word;
    }
    static bool now(void *ctx, unsigned long long *out)
    {
        ++static_cast<Callbacks *>(ctx)->clocks;
        *out = 100;
        return true;
    }
    static void delay(void *ctx, NVU32) { ++static_cast<Callbacks *>(ctx)->delays; }
};

static void testAttempt(const NVGa107NormalBootAttemptInput &input, NVGspBootPrefixInput &workspace)
{
    Callbacks calls;
    NVGspBootIo io = {Callbacks::read, Callbacks::write, &calls, false};
    const NVGspRunTiming timing = {Callbacks::now, Callbacks::delay, &calls};
    const NVGspBootPrefixBudget budget = {{500, 8, NV_GSP_RUN_MAX_STEPS},
        {500, 8, NV_GSP_RUN_MAX_STEPS}, {1000000, 8, NV_GSP_RUN_MAX_STEPS}, 10000000};
    const auto admitted = nvGa107AttemptNormalBoot(input, &io, &timing, &budget, &workspace);
    checkBool("complete attempt reaches the owner with the write gate closed",
              admitted.stage == NV_GA107_NORMAL_BOOT_ATTEMPT_RUNNER &&
              admitted.owner.returnedStatus == NV_GSP_PREFIX_DISABLED && admitted.owner.kind == NV_GSP_PREFIX_OWNER_READ_ONLY);
    const auto before = workspace;
    io.allowWrites = true;

    auto refusal = input;
    auto incompatible = *input.mapping;
    incompatible.booterDmaAddress = incompatible.fwsecDmaAddress;
    refusal.mapping = &incompatible;
    const auto failedAdmission = nvGa107AttemptNormalBoot(refusal, &io, &timing, &budget, &workspace);
    checkBool("second admission refusal cannot execute the previous prefix",
              failedAdmission.stage == NV_GA107_NORMAL_BOOT_ATTEMPT_ADMISSION &&
              failedAdmission.admission == NV_GA107_BOOT_INPUTS_ERR_MAPPING &&
              failedAdmission.owner.returnedStatus == NV_GSP_PREFIX_NOT_ATTEMPTED);

    auto wrongSources = *input.sources;
    wrongSources.planSources.wprMetaDmaAddress += NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES;
    refusal = input;
    refusal.sources = &wrongSources;
    const auto failedComposition = nvGa107AttemptNormalBoot(refusal, &io, &timing, &budget, &workspace);
    checkBool("composition refusal cannot execute the previous prefix",
              failedComposition.stage == NV_GA107_NORMAL_BOOT_ATTEMPT_COMPOSITION &&
              failedComposition.composition == NV_GA107_NORMAL_BOOT_PREFIX_ERR_BINDING &&
              failedComposition.owner.returnedStatus == NV_GSP_PREFIX_NOT_ATTEMPTED);
    checkBool("early refusals preserve the old plan and make no callbacks",
              workspace.fwsec.valid && workspace.sec2.valid && workspace.fwsec.stepCount == before.fwsec.stepCount &&
              workspace.bindings.wprMetadataDmaAddress == before.bindings.wprMetadataDmaAddress &&
               !calls.reads && !calls.writes && !calls.clocks && !calls.delays);

    auto detached = *input.libos;
    detached.listAddress += 4096;
    refusal = input;
    refusal.libos = &detached;
    const auto failedLibos = nvGa107AttemptNormalBoot(refusal, &io, &timing, &budget, &workspace);
    checkBool("detached LibOS list refuses before any callback", failedLibos.stage == NV_GA107_NORMAL_BOOT_ATTEMPT_LIBOS &&
              failedLibos.owner.returnedStatus == NV_GSP_PREFIX_NOT_ATTEMPTED &&
              !calls.reads && !calls.writes && !calls.clocks && !calls.delays);

    detached = *input.libos;
    const auto savedLog = detached.list[0];
    detached.list[0].pa = detached.logs[0].address = input.mapping->wprMetaDmaAddress;
    const auto aliasedLog = nvGa107AttemptNormalBoot(refusal, &io, &timing, &budget, &workspace);
    detached.list[0] = savedLog;
    checkBool("log IOVA cannot overlap live WPR metadata", aliasedLog.stage == NV_GA107_NORMAL_BOOT_ATTEMPT_LIBOS &&
              !calls.reads && !calls.writes && !calls.clocks && !calls.delays);
}

static void testOwner(const NVGspBootPrefixInput &prefix)
{
    const NVGspBootPrefixBudget budget = {{500, 8, prefix.fwsec.stepCount},
        {500, 8, NV_GSP_BOOT_PREP_STEP_COUNT}, {1000000, 8, prefix.sec2.stepCount}, 10000000};
    Callbacks calls;
    NVGspBootIo io = {Callbacks::read, Callbacks::write, &calls, false};
    const NVGspRunTiming timing = {Callbacks::now, Callbacks::delay, &calls};
    const auto dry = nvGa107RunNormalBootOwner(&prefix, &io, &timing, &budget);
    checkBool("closed gate yields a dry report", dry.returnedStatus == NV_GSP_PREFIX_DISABLED &&
              dry.kind == NV_GSP_PREFIX_OWNER_READ_ONLY && dry.report.stage == NV_GSP_PREFIX_PREFLIGHT);
    const auto &step = dry.report.firstPlannedFwsecWrite;
    checkBool("first planned FWSEC store", dry.report.firstPlannedFwsecWriteIndex == 1 &&
              step.kind == NV_FWSEC_OP_RMW && step.name == NV_FWSEC_STEP_RESET_ASSERT &&
              step.reg == NV_PGSP_FALCON_ENGINE && step.mask == 1 && step.value == 1);
    checkBool("dry run made zero callbacks", !calls.reads && !calls.writes && !calls.clocks && !calls.delays);

    auto wrongBinding = prefix;
    wrongBinding.bindings.libosListDmaAddress += NV_GSP_LIBOS_INIT_LIST_BYTES;
    const auto refusedDry = nvGa107RunNormalBootOwner(&wrongBinding, &io, &timing, &budget);
    checkBool("closed gate with a mismatched LibOS binding yields no dry report",
              refusedDry.returnedStatus == NV_GSP_PREFIX_ERR_BINDING && refusedDry.kind == NV_GSP_PREFIX_OWNER_STATUS_ONLY);

    io.allowWrites = true;
    auto badBudget = budget;
    badBudget.maxElapsedUs = 0;
    const auto refused = nvGa107RunNormalBootOwner(&prefix, &io, &timing, &badBudget);
    checkBool("preflight refusal carries only its status", refused.returnedStatus == NV_GSP_PREFIX_ERR_BUDGET &&
              refused.kind == NV_GSP_PREFIX_OWNER_STATUS_ONLY && refused.report.status == NV_GSP_PREFIX_NOT_ATTEMPTED);
    checkBool("preflight precedes every callback", !calls.reads && !calls.writes && !calls.clocks && !calls.delays);

    const auto executed = nvGa107RunNormalBootOwner(&prefix, &io, &timing, &budget);
    checkBool("enabled execution used the dry plan's masked reset", calls.writes == 1 && calls.reg == step.reg &&
              calls.value == ((Callbacks::engineBeforeReset & ~step.mask) | step.value));
    checkBool("execution preserves the child fault and quarantine", executed.kind == NV_GSP_PREFIX_OWNER_EXECUTION &&
              executed.returnedStatus == NV_GSP_PREFIX_ERR_FWSEC && executed.report.fwsecAttempted &&
              executed.report.fwsec.status == NV_FWSEC_RUN_ERR_READ && executed.report.fwsec.writeCalls == 1 &&
              executed.report.quarantineGsp && !executed.report.gspAttempted && !executed.report.sec2Attempted);
}

int main()
{
    NVGspBootPrefixInput prefix = {};
    NVBootloaderTestFixture bootloader;
    if (composePrefix(prefix, bootloader)) testOwner(prefix);
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
