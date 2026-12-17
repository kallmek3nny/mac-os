// SPDX-License-Identifier: MIT
// Standalone host tests for the composed GA107 normal-boot prefix input.
// These tests exercise pure admission and planning only. They do not claim
// hardware execution or firmware success.
#include "NVGa107BootInputs.hpp"
#include "nv_fwsec_test_fixture.hpp"
#include "nv_bootloader_test_fixture.hpp"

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

static bool sha256Matches(const unsigned char *bytes, unsigned long long size,
                          const char *expectedHex)
{
    unsigned char digest[NV_SHA256_DIGEST_BYTES];
    if (!nvSha256(bytes, size, digest))
        return false;
    static constexpr char digits[] = "0123456789abcdef";
    char hex[2u * NV_SHA256_DIGEST_BYTES + 1u] = {};
    for (unsigned int i = 0; i < NV_SHA256_DIGEST_BYTES; ++i) {
        hex[2u * i] = digits[digest[i] >> 4u];
        hex[2u * i + 1u] = digits[digest[i] & 0xfu];
    }
    return std::strcmp(hex, expectedHex) == 0;
}

static void testSha256()
{
    checkBool("SHA-256 of the empty message matches the known digest",
        sha256Matches(nullptr, 0u,
            "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"));
    const unsigned char abc[] = "abc";
    checkBool("SHA-256 of abc matches the known digest",
        sha256Matches(abc, sizeof(abc) - 1u,
            "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"));
    // The 55-byte tail fits one padded block. The 56-byte NIST example
    // needs two, and a full 64-byte input still needs a padding block.
    unsigned char block[64];
    std::memset(block, 'a', sizeof(block));
    checkBool("SHA-256 padding fits at 55 bytes",
        sha256Matches(block, 55u,
            "9f4390f8d30c2dd92ec9f095b65e2b9ae9b0a925a5258e241c9f1e910f734318"));
    const unsigned char nist[] =
        "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
    checkBool("SHA-256 handles two padding blocks at 56 bytes",
        sha256Matches(nist, sizeof(nist) - 1u,
            "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1"));
    checkBool("SHA-256 handles an exact input block",
        sha256Matches(block, sizeof(block),
            "ffe054fe7ae0cb6dc65c3af9b61d5209f439851db43d0ba5997337df154668eb"));
    const std::vector<unsigned char> full(65536u, 0u);
    checkBool("SHA-256 accepts the maximum input length",
        sha256Matches(full.data(), full.size(),
            "de2f256064a0af797747c2b97505dc0b9f3df0de4f489eac731c23ae9ca9cc31"));

    unsigned char digest[NV_SHA256_DIGEST_BYTES];
    unsigned char before[sizeof(digest)];
    std::memset(digest, 0xa5, sizeof(digest));
    std::memcpy(before, digest, sizeof(digest));
    checkBool("SHA-256 refuses a null nonempty span without changing the digest",
        !nvSha256(nullptr, 1u, digest) && std::memcmp(before, digest, sizeof(digest)) == 0);
    checkBool("SHA-256 refuses a length above the bound before reading input",
        !nvSha256(full.data(), full.size() + 1u, digest) &&
        std::memcmp(before, digest, sizeof(digest)) == 0);
}

struct Fixture {
    fwsec_test::Fixture fw;
    std::vector<unsigned char> booter;
    std::vector<unsigned char> privateBooter;
    NVGspBooterFuseObservation booterFuse = {};
    NVGspWprMetaV1 inputMetadata = {};
    NVGa107NormalBootInputs inputs = {};
    NVGa107NormalBootPrefixSources sources = {};
    NVBootloaderTestFixture bootloader;
};

static void initialize(Fixture &f)
{
    f.fw = fwsec_test::make(checkBool);

    NVGspGa107WprInput wprInput = {};
    wprInput.fbSize = 0x124000000ull;
    wprInput.vgaWorkspaceOffset = 0x123500000ull;
    if (!f.bootloader.load(NV_FIRMWARE_DIR "/bootloader-570.144.bin")) {
        checkBool("real WPR bootloader fixture loads", false);
        return;
    }
    f.sources.bootloader = f.bootloader.bind(f.sources.wprImageInput, 0x30000000);
    wprInput.bootloaderSize = f.bootloader.plan.sourceBytes;
    wprInput.radix3ElfSize = 0x400000u;

    NVGspGa107WprPlan wprPlan = {};
    checkBool("source-backed WPR layout is accepted",
        nvGspPlanGa107ColdBootWpr(&wprInput, &wprPlan) == NV_GSP_GA107_WPR_POLICY_OK);
    f.sources.wprImageInput.layout = wprPlan.layout;
    f.sources.wprImageInput.framebufferBytes = wprInput.fbSize;
    f.sources.wprImageInput.radix3ElfGpuAddress = 0x40000000ull;
    f.sources.wprImageInput.radix3ElfBytes = wprInput.radix3ElfSize;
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

static void checkBooterSourceRefusal(const char *what, const Fixture &f,
                                     const NVGa107NormalBootPrefixSources &sources)
{
    NVGa107NormalBootPlans plans;
    std::memset(&plans, 0xa5, sizeof(plans));
    unsigned char before[sizeof(plans)];
    std::memcpy(before, &plans, sizeof(plans));
    checkBool(what,
        nvGa107PlanNormalBoot(&f.inputs, &sources.planSources, &plans) ==
            NV_GA107_NORMAL_BOOT_PLANS_ERR_SOURCE &&
        std::memcmp(before, &plans, sizeof(plans)) == 0);
    checkRefusal("Booter source refusal propagates to the prefix atomically",
        f.inputs, sources, NV_GA107_NORMAL_BOOT_PREFIX_ERR_PLANS);
}

static void checkGenericBooterThenRefuseNormal(const char *what, const Fixture &f,
                                               const std::vector<unsigned char> &container)
{
    NVGspBooterHsPlan parsed = {};
    const bool parsedOk = nvGspPlanBooterHs(container.data(), container.size(), &parsed) ==
        NV_GSP_BOOTER_HS_OK;
    checkBool("alternate Booter container is structurally valid", parsedOk);
    if (!parsedOk)
        return;

    std::vector<unsigned char> privateImage(parsed.firmwareBytes);
    NVGspBooterFusePatchPlan patched = {};
    const bool patchedOk = nvGspBuildObservedBooterPrivateImage(
        container.data(), container.size(), &f.booterFuse,
        privateImage.data(), privateImage.size(), &patched) == NV_GSP_BOOTER_FUSE_PATCH_OK;
    checkBool("alternate Booter can be patched into a matching private image", patchedOk);
    if (!patchedOk)
        return;

    NVGspBooterSec2Plan sec2 = {};
    checkBool("generic SEC2 planning accepts the alternate Booter",
        nvGspPlanGa107BooterSec2(container.data(), container.size(), &f.booterFuse,
            privateImage.data(), privateImage.size(), f.sources.wprMetadataDmaAddress,
            &f.inputs.sec2Runtime, &sec2) == NV_GSP_BOOTER_SEC2_OK && sec2.valid);

    auto changed = f.sources;
    changed.planSources.booterContainer = container.data();
    changed.planSources.booterContainerBytes = container.size();
    changed.planSources.booterPrivateImage = privateImage.data();
    changed.planSources.booterPrivateImageBytes = privateImage.size();
    checkBooterSourceRefusal(what, f, changed);
}

static void testBooterLoadSelection(const Fixture &f)
{
    // The 610.57.04 reference report proves this production fixture has
    // the exact same bytes. The normal planner accepts those bytes directly.
    NVGa107NormalBootPlans plans = {};
    checkBool("normal planning accepts the source-verified Booter Load",
        nvGa107PlanNormalBoot(&f.inputs, &f.sources.planSources, &plans) ==
            NV_GA107_NORMAL_BOOT_PLANS_OK && plans.valid);

    std::ifstream unloadFile(NV_FIRMWARE_DIR "/booter_unload-570.144.bin", std::ios::binary);
    const std::vector<unsigned char> unload(std::istreambuf_iterator<char>(unloadFile), {});
    checkGenericBooterThenRefuseNormal("normal planning refuses real Booter Unload", f, unload);

    // Keep the container geometry and regenerate the matching private copy.
    // A bare private-image comparison would accept this changed payload.
    auto changedBytes = f.booter;
    changedBytes.back() ^= 1u;
    checkGenericBooterThenRefuseNormal("normal planning refuses a same-length payload edit",
        f, changedBytes);

    // Byte selection also covers the signature table before the DMA payload.
    changedBytes = f.booter;
    changedBytes[NV_GSP_BOOTER_NVFW_HEADER_BYTES + NV_GSP_BOOTER_HS_HEADER_BYTES] ^= 1u;
    checkGenericBooterThenRefuseNormal("normal planning refuses a same-length signature edit",
        f, changedBytes);

    auto changed = f.sources;
    --changed.planSources.booterContainerBytes;
    checkBooterSourceRefusal("normal planning refuses truncated Booter Load", f, changed);

    changedBytes = f.booter;
    changedBytes.push_back(0u);
    changed = f.sources;
    changed.planSources.booterContainer = changedBytes.data();
    changed.planSources.booterContainerBytes = changedBytes.size();
    checkBooterSourceRefusal("normal planning refuses a byte appended to Booter Load", f, changed);

    changed = f.sources;
    changed.planSources.booterContainer = nullptr;
    checkBooterSourceRefusal("normal planning refuses a missing Booter Load span", f, changed);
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

static void testBootloaderBinding(const Fixture &f)
{
    NVGa107NormalBootPrefixSources changed = f.sources;
    auto changedInputs = f.inputs;
    changed.wprImageInput.bootloaderCodeOffset++;
    checkBool("generic metadata permits a different in-range monitor offset",
        nvGspBuildColdBootWprMeta(&changed.wprImageInput, &changed.wprMetadata) == NV_GSP_WPR_IMAGE_OK);
    changedInputs.fwsec.wprMeta = &changed.wprMetadata;
    checkRefusal("descriptor disagrees with jointly changed metadata and projection", changedInputs, changed,
        NV_GA107_NORMAL_BOOT_PREFIX_ERR_METADATA);

    changed = f.sources;
    auto alteredContainer = f.bootloader.container;
    alteredContainer.back() ^= 1;
    changed.bootloader.container = alteredContainer.data();
    checkRefusal("modified bootloader container is refused", f.inputs, changed, NV_GA107_NORMAL_BOOT_PREFIX_ERR_METADATA);

    changed = f.sources;
    auto alteredMapping = f.bootloader.mapped;
    alteredMapping.back() ^= 1;
    changed.bootloader.mapped = alteredMapping.data();
    checkRefusal("modified mapped bootloader bytes are refused", f.inputs, changed, NV_GA107_NORMAL_BOOT_PREFIX_ERR_METADATA);
    --changed.bootloader.mappedBytes;
    checkRefusal("truncated mapped extent is refused", f.inputs, changed, NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING);
    changed = f.sources;
    changed.bootloader.iova += 4096;
    checkRefusal("detached bootloader IOVA is refused", f.inputs, changed, NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING);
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
    testSha256();
    Fixture f;
    initialize(f);
    if (!gFailures) {
        testBooterLoadSelection(f);
        testAcceptedAndPlanRegeneration(f);
        testMetadataDrift(f);
        testMappingOverlap(f);
        testBootloaderBinding(f);
        testPlanAndInputRefusals(f);
        testWriteGatePreservation(f);
    }
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
