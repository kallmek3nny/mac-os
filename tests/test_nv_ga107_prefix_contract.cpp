// SPDX-License-Identifier: MIT
// Standalone host tests for the composed GA107 normal-boot prefix input.
// These tests exercise pure admission and planning only. They do not claim
// hardware execution or firmware success.
#include "NVGa107BootInputs.hpp"
#include "nv_fwsec_test_fixture.hpp"

#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>

#ifndef NV_FIRMWARE_DIR
#define NV_FIRMWARE_DIR "reference/ga107-firmware"
#endif

static int gChecks = 0;
static int gFailures = 0;

static void checkBool(const char *what, bool value)
{
    ++gChecks;
    if (!value) {
        ++gFailures;
        std::printf("FAIL: %s\n", what);
    }
}

struct Fixture {
    fwsec_test::Fixture fw;
    std::vector<unsigned char> booter;
    std::vector<unsigned char> privateBooter;
    NVGspBooterFuseObservation booterFuse = {};
    NVGspWprMetaV1 inputMetadata = {};
    NVGa107NormalBootInputs inputs = {};
    NVGa107NormalBootPrefixSources sources = {};
};

static void initialize(Fixture &f)
{
    f.fw = fwsec_test::make(checkBool);

    NVGspGa107WprInput wprInput = {};
    wprInput.fbSize = 0x124000000ull;
    wprInput.vgaWorkspaceOffset = 0x123500000ull;
    wprInput.bootloaderSize = 0x1000u;
    wprInput.radix3ElfSize = 0x400000u;

    NVGspGa107WprPlan wprPlan = {};
    checkBool("source-backed WPR layout is accepted",
        nvGspPlanGa107ColdBootWpr(&wprInput, &wprPlan) == NV_GSP_GA107_WPR_POLICY_OK);
    f.sources.wprImageInput.layout = wprPlan.layout;
    f.sources.wprImageInput.framebufferBytes = wprInput.fbSize;
    f.sources.wprImageInput.radix3ElfGpuAddress = 0x40000000ull;
    f.sources.wprImageInput.radix3ElfBytes = wprInput.radix3ElfSize;
    f.sources.wprImageInput.bootloaderGpuAddress = 0x30000000ull;
    f.sources.wprImageInput.bootloaderBytes = wprInput.bootloaderSize;
    f.sources.wprImageInput.bootloaderCodeOffset = 0x100u;
    f.sources.wprImageInput.bootloaderDataOffset = 0x200u;
    f.sources.wprImageInput.vgaWorkspaceOffset = wprInput.vgaWorkspaceOffset;
    f.sources.wprImageInput.vgaWorkspaceBytes =
        wprInput.fbSize - wprInput.vgaWorkspaceOffset;
    checkBool("cold-boot metadata is generated from the WPR input",
        nvGspBuildColdBootWprMeta(&f.sources.wprImageInput,
                                  &f.sources.wprMetadata) == NV_GSP_WPR_IMAGE_OK);

    f.sources.wprMetadataDmaAddress = 0x234560000ull;
    f.sources.wprMetadataMappingBytes = 0x1000u;
    f.sources.libosListDmaAddress = 0x345670000ull;
    f.sources.libosListMappingBytes = 0x1000u;
    f.inputMetadata = f.sources.wprMetadata;

    std::ifstream file(NV_FIRMWARE_DIR "/booter_load-570.144.bin",
                       std::ios::binary);
    checkBool("real GA107 Booter container opens", file.good());
    f.booter.assign(std::istreambuf_iterator<char>(file), {});
    checkBool("real GA107 Booter container is non-empty", !f.booter.empty());

    NVGspBooterHsPlan hs = {};
    checkBool("real GA107 Booter container parses",
        !f.booter.empty() &&
        nvGspPlanBooterHs(f.booter.data(), f.booter.size(), &hs) == 0);

    f.booterFuse.ucodeId = NV_GSP_GA107_BOOTER_HS_UCODE_ID;
    f.booterFuse.registerOffset = NV_GSP_GA107_SEC2_UCODE_VERSION_BASE_REG +
        (f.booterFuse.ucodeId - NV_GSP_GA107_SEC2_UCODE_FIRST_ID) *
        NV_GSP_GA107_SEC2_UCODE_VERSION_STRIDE;
    f.booterFuse.rawFuse = 0u;
    f.booterFuse.fuseVersion = nvGspBooterFuseVersionFromMask(0u);
    f.booterFuse.valid = true;

    if (!f.booter.empty()) {
        f.privateBooter.resize(hs.firmwareBytes);
        NVGspBooterFusePatchPlan patched = {};
        checkBool("private Booter image is patched into a separate buffer",
            nvGspBuildObservedBooterPrivateImage(
                f.booter.data(), f.booter.size(), &f.booterFuse,
                f.privateBooter.data(), f.privateBooter.size(), &patched) == 0);
    }

    f.inputs.fwsec.vbios = f.fw.rom.data();
    f.inputs.fwsec.vbiosBytes = static_cast<NVU32>(f.fw.rom.size());
    f.inputs.fwsec.expansionRomOffset = 0x40u;
    f.inputs.fwsec.useDebugFwsec = false;
    f.inputs.fwsec.ucodeFuseVersion = 0u;
    f.inputs.fwsec.wprMeta = &f.inputMetadata;
    f.inputs.fwsecRuntime = f.fw.plan.runtime;
    f.inputs.sec2Runtime.firmwareDmaAddress = 0x223456780000ull;
    f.inputs.sec2Runtime.firmwareDmaBytes =
        static_cast<NVGspWprU64>(f.privateBooter.size());
    f.inputs.sec2Runtime.wprMetaDmaBytes = f.sources.wprMetadataMappingBytes;
    f.inputs.sec2Runtime.chipId0 = 0x177000a1u;
    f.inputs.sec2Runtime.imemCapacityBytes = 0x10000u;
    f.inputs.sec2Runtime.dmemCapacityBytes = 0x10000u;
    f.inputs.sec2Runtime.bareMetalSilicon = true;
    f.inputs.sec2Runtime.firmwareCoherentSysmem = true;
    f.inputs.sec2Runtime.firmwareGpuContiguous = true;
    f.inputs.sec2Runtime.wprMetaGpuContiguous = true;
    f.inputs.wprMetaDmaAddress = f.sources.wprMetadataDmaAddress;
    f.inputs.valid = true;

    f.sources.planSources.fwsecPrivateImage = f.fw.image.data();
    f.sources.planSources.fwsecPrivateImageBytes =
        static_cast<NVU32>(f.fw.image.size());
    f.sources.planSources.booterContainer = f.booter.data();
    f.sources.planSources.booterContainerBytes =
        static_cast<NVU32>(f.booter.size());
    f.sources.planSources.booterPrivateImage = f.privateBooter.data();
    f.sources.planSources.booterPrivateImageBytes =
        static_cast<NVU32>(f.privateBooter.size());
    f.sources.planSources.booterFuse = f.booterFuse;
    f.sources.planSources.wprMetaDmaAddress = f.sources.wprMetadataDmaAddress;
}

static bool compose(const Fixture &f, NVGspBootPrefixInput *out)
{
    return nvGa107BuildNormalBootPrefixInput(&f.inputs, &f.sources, out) ==
        NV_GA107_NORMAL_BOOT_PREFIX_OK;
}

static void checkRefusal(const char *what,
                         const NVGa107NormalBootInputs &inputs,
                         const NVGa107NormalBootPrefixSources &sources,
                         NVGa107NormalBootPrefixVerdict expected)
{
    NVGspBootPrefixInput out;
    std::memset(&out, 0xa5, sizeof(out));
    unsigned char before[sizeof(out)];
    std::memcpy(before, &out, sizeof(out));
    const NVGa107NormalBootPrefixVerdict got =
        nvGa107BuildNormalBootPrefixInput(&inputs, &sources, &out);
    const bool unchanged = std::memcmp(before, &out, sizeof(out)) == 0;
    checkBool(what, got == expected && unchanged);
}

static NVGspBootPrefixBudget budgetFor(const NVGspBootPrefixInput &prefix)
{
    NVGspBootPrefixBudget budget = {};
    budget.fwsec = {500u, 8u, prefix.fwsec.stepCount};
    budget.gsp = {500u, 8u, NV_GSP_BOOT_PREP_STEP_COUNT};
    budget.sec2 = {1000000u, 8u, prefix.sec2.stepCount};
    budget.maxElapsedUs = 10000000ull;
    return budget;
}

static void testAcceptedAndPlanRegeneration(const Fixture &f)
{
    NVGspBootPrefixInput first = {};
    checkBool("complete GA107 sources compose a prefix input", compose(f, &first));
    checkBool("composed FWSEC and SEC2 plans are valid",
        first.fwsec.valid && first.sec2.valid);
    checkBool("composer regenerates GSP plan from the LibOS IOVA",
        first.gsp.writes.libosListGpuAddress == f.sources.libosListDmaAddress &&
        first.gsp.chipId0 == f.inputs.fwsecRuntime.chipId0);
    checkBool("composed prefix passes the existing runner validator",
        nvGspBootPrefixValidate(first, budgetFor(first)) == NV_GSP_PREFIX_ACTIVE);

    NVGa107NormalBootPrefixSources changed = f.sources;
    changed.libosListDmaAddress += 0x100001000ull;
    NVGspBootPrefixInput regenerated = {};
    checkBool("a changed LibOS IOVA is accepted after plan regeneration",
        nvGa107BuildNormalBootPrefixInput(&f.inputs, &changed, &regenerated) ==
            NV_GA107_NORMAL_BOOT_PREFIX_OK);
    checkBool("regenerated GSP plan carries the changed LibOS IOVA",
        regenerated.gsp.writes.libosListGpuAddress == changed.libosListDmaAddress &&
        regenerated.bindings.libosListDmaAddress == changed.libosListDmaAddress &&
        regenerated.gsp.writes.entries[3].value == static_cast<NVU32>(changed.libosListDmaAddress) &&
        regenerated.gsp.writes.entries[4].value == static_cast<NVU32>(changed.libosListDmaAddress >> 32u));
    checkBool("regenerated plans pass runner preflight",
        nvGspBootPrefixValidate(regenerated, budgetFor(regenerated)) == NV_GSP_PREFIX_ACTIVE);
}

static void testMetadataDrift(const Fixture &f)
{
    NVGa107NormalBootPrefixSources changed = f.sources;
    changed.wprMetadata.frtsOffset += 0x1000ull;
    checkRefusal("source WPR metadata drift is refused atomically", f.inputs, changed,
        NV_GA107_NORMAL_BOOT_PREFIX_ERR_METADATA);

    NVGa107NormalBootInputs changedInputs = f.inputs;
    NVGspWprMetaV1 changedInputMetadata = f.inputMetadata;
    // This byte is outside the FRTS command. FWSEC can still regenerate its plan.
    changedInputMetadata.verified = NV_GSP_WPR_META_VERIFIED;
    changedInputs.fwsec.wprMeta = &changedInputMetadata;
    checkRefusal("FWSEC WPR metadata drift is refused atomically", changedInputs,
        f.sources, NV_GA107_NORMAL_BOOT_PREFIX_ERR_METADATA);

    changed = f.sources;
    changed.wprMetadata.verified ^= 1u;
    checkRefusal("metadata verification drift is refused atomically", f.inputs, changed,
        NV_GA107_NORMAL_BOOT_PREFIX_ERR_METADATA);

    for (unsigned variant = 0; variant != 3; ++variant) {
        changed = f.sources;
        auto &image = changed.wprImageInput;
        if (variant == 0) {
            image.layout.gspFwHeapSize = image.framebufferBytes;
        } else if (variant == 1) {
            image.layout.gspFwRsvdStart = image.framebufferBytes -
                NV_GSP_GA107_PRESCRUBBED_TOP_FB_BYTES - NV_GSP_WPR_ALIGNMENT_BYTES;
        } else {
            image.vgaWorkspaceOffset = image.layout.gspFwWprEnd - NV_GSP_WPR_ALIGNMENT_BYTES;
            image.vgaWorkspaceBytes = image.framebufferBytes - image.vgaWorkspaceOffset;
        }
        checkBool("metadata serializer alone accepts the malformed layout",
                  nvGspBuildColdBootWprMeta(&image, &changed.wprMetadata) == NV_GSP_WPR_IMAGE_OK);
        changedInputs = f.inputs;
        changedInputs.fwsec.wprMeta = &changed.wprMetadata;
        checkRefusal("GA107 policy rejects jointly changed metadata and layout atomically",
                     changedInputs, changed, NV_GA107_NORMAL_BOOT_PREFIX_ERR_METADATA);
        NVGspBootPrefixInput prefix = {};
        checkBool("baseline prefix composes before layout substitution", compose(f, &prefix));
        prefix.bindings.wprImageInput = image;
        prefix.bindings.wprMetadata = changed.wprMetadata;
        checkBool("runner shares the GA107 placement check",
                  nvGspBootPrefixValidate(prefix, budgetFor(prefix)) == NV_GSP_PREFIX_ERR_METADATA);
    }
}

static void testMappingOverlap(const Fixture &f)
{
    NVGa107NormalBootPrefixSources changed = f.sources;
    changed.libosListDmaAddress = f.inputs.fwsecRuntime.imageDmaAddress;
    checkRefusal("LibOS mapping overlapping FWSEC image is refused atomically",
        f.inputs, changed, NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING);

    NVGa107NormalBootInputs changedInputs = f.inputs;
    changed = f.sources;
    const NVGspWprU64 bootloaderAddress =
        f.sources.wprMetadata.sysmemAddrOfBootloader;
    changedInputs.wprMetaDmaAddress = bootloaderAddress;
    changed.planSources.wprMetaDmaAddress = bootloaderAddress;
    changed.wprMetadataDmaAddress = bootloaderAddress;
    checkRefusal("WPR metadata mapping overlapping the WPR bootloader is refused atomically",
        changedInputs, changed, NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING);

    changed = f.sources;
    changed.libosListDmaAddress = 0xfffffffffffff000ull;
    changed.libosListMappingBytes = 0x1001u;
    checkRefusal("LibOS mapping overflow is refused atomically", f.inputs, changed,
        NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING);

    changed = f.sources;
    changed.libosListDmaAddress = f.sources.wprMetadata.sysmemAddrOfRadix3Elf -
        changed.libosListMappingBytes;
    NVGspBootPrefixInput adjacent = {};
    checkBool("LibOS mapping may end exactly at the Radix3 root page",
        nvGa107BuildNormalBootPrefixInput(&f.inputs, &changed, &adjacent) ==
            NV_GA107_NORMAL_BOOT_PREFIX_OK);
    ++changed.libosListMappingBytes;
    checkRefusal("a single byte of overlap with the Radix3 root is refused atomically",
        f.inputs, changed, NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING);
}

static void testPlanAndInputRefusals(const Fixture &f)
{
    NVGa107NormalBootPrefixSources changed = f.sources;
    changed.planSources.wprMetaDmaAddress += 0x1000ull;
    checkRefusal("plan-source WPR binding drift is refused atomically", f.inputs, changed,
        NV_GA107_NORMAL_BOOT_PREFIX_ERR_BINDING);

    NVGa107NormalBootInputs changedInputs = f.inputs;
    changedInputs.valid = false;
    checkRefusal("unadmitted inputs are refused atomically", changedInputs, f.sources,
        NV_GA107_NORMAL_BOOT_PREFIX_ERR_PLANS);

    auto fwsecImage = f.fw.image;
    fwsecImage.front() ^= 1u;
    changed = f.sources;
    changed.planSources.fwsecPrivateImage = fwsecImage.data();
    checkRefusal("FWSEC plan regeneration detects a changed private image", f.inputs,
        changed, NV_GA107_NORMAL_BOOT_PREFIX_ERR_PLANS);

    auto sec2Image = f.privateBooter;
    sec2Image.back() ^= 1u;
    changed = f.sources;
    changed.planSources.booterPrivateImage = sec2Image.data();
    checkRefusal("SEC2 plan regeneration detects a changed private image", f.inputs,
        changed, NV_GA107_NORMAL_BOOT_PREFIX_ERR_PLANS);

    NVGspBootPrefixInput out;
    std::memset(&out, 0xa5, sizeof(out));
    unsigned char before[sizeof(out)];
    std::memcpy(before, &out, sizeof(out));
    checkBool("null input is refused without changing output",
        nvGa107BuildNormalBootPrefixInput(nullptr, &f.sources, &out) ==
            NV_GA107_NORMAL_BOOT_PREFIX_ERR_INPUT &&
        std::memcmp(before, &out, sizeof(out)) == 0);

    changed = f.sources;
    changed.planSources.fwsecPrivateImage =
        reinterpret_cast<const unsigned char *>(&out);
    changed.planSources.fwsecPrivateImageBytes = sizeof(out);
    checkBool("output alias with a plan source is refused atomically",
        nvGa107BuildNormalBootPrefixInput(&f.inputs, &changed, &out) ==
            NV_GA107_NORMAL_BOOT_PREFIX_ERR_ALIAS &&
        std::memcmp(before, &out, sizeof(out)) == 0);
}

struct WriteGateProbe {
    unsigned reads = 0u;
    unsigned writes = 0u;
    unsigned nowCalls = 0u;
    unsigned delayCalls = 0u;
};

static NVU32 probeRead(void *ctx, NVU32)
{
    ++static_cast<WriteGateProbe *>(ctx)->reads;
    return 0u;
}

static void probeWrite(void *ctx, NVU32, NVU32)
{
    ++static_cast<WriteGateProbe *>(ctx)->writes;
}

static bool probeNow(void *ctx, unsigned long long *out)
{
    ++static_cast<WriteGateProbe *>(ctx)->nowCalls;
    *out = 1u;
    return true;
}

static void probeDelay(void *ctx, NVU32)
{
    ++static_cast<WriteGateProbe *>(ctx)->delayCalls;
}

static void testWriteGatePreservation(const Fixture &f)
{
    NVGspBootPrefixInput prefix = {};
    checkBool("write-gate test starts with a composed prefix", compose(f, &prefix));
    const NVGspBootPrefixBudget budget = budgetFor(prefix);
    WriteGateProbe probe;
    NVGspBootIo io = {probeRead, probeWrite, &probe, false};
    NVGspRunTiming timing = {probeNow, probeDelay, &probe};
    NVGspBootPrefixResult result = {};

    checkBool("disabled write gate returns the explicit disabled status",
        nvGspRunNormalBootPrefix(&prefix, &io, &timing, &budget, &result) ==
            NV_GSP_PREFIX_DISABLED && result.status == NV_GSP_PREFIX_DISABLED);
    checkBool("disabled runner stops in preflight before all child stages",
        result.stage == NV_GSP_PREFIX_PREFLIGHT && !result.fwsecAttempted &&
        !result.gspAttempted && !result.sec2Attempted);
    checkBool("disabled write gate performs no callbacks",
        probe.reads == 0u && probe.writes == 0u && probe.nowCalls == 0u &&
        probe.delayCalls == 0u);
    checkBool("disabled write gate still reports the first planned FWSEC write",
        result.firstPlannedFwsecWriteIndex == 1u &&
        result.firstPlannedFwsecWrite.name == NV_FWSEC_STEP_RESET_ASSERT &&
        result.firstPlannedFwsecWrite.kind == NV_FWSEC_OP_RMW &&
        result.firstPlannedFwsecWrite.mask == 1u && result.firstPlannedFwsecWrite.value == 1u);
}

int main()
{
    Fixture f;
    initialize(f);
    if (!gFailures) {
        testAcceptedAndPlanRegeneration(f);
        testMetadataDrift(f);
        testMappingOverlap(f);
        testPlanAndInputRefusals(f);
        testWriteGatePreservation(f);
    }
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
