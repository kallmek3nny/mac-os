// SPDX-License-Identifier: MIT
// Immutable GA107 normal-boot inputs and plans composed from captured firmware
// and boot facts. These helpers perform no MMIO, allocation, DMA mapping or
// firmware execution.
#ifndef NV_GA107_BOOT_INPUTS_HPP
#define NV_GA107_BOOT_INPUTS_HPP

#include "NVGa107BootFacts.hpp"
#include "NVGspFwsecFrtsExec.hpp"
#include "NVGspBooterExecSequencePlan.hpp"
#include "NVGspBootPrefixRunner.hpp"
#include "NVSha256.hpp"

enum NVGa107BootInputsVerdict {
    NV_GA107_BOOT_INPUTS_OK,
    NV_GA107_BOOT_INPUTS_ERR_INPUT,
    NV_GA107_BOOT_INPUTS_ERR_TARGET,
    NV_GA107_BOOT_INPUTS_ERR_BOOT_FACTS,
    NV_GA107_BOOT_INPUTS_ERR_FWSEC_FACTS,
    NV_GA107_BOOT_INPUTS_ERR_VBIOS,
    NV_GA107_BOOT_INPUTS_ERR_MAPPING,
    NV_GA107_BOOT_INPUTS_ERR_ALIAS
};

struct NVGa107NormalBootMapping {
    NVGspWprU64 fwsecDmaAddress;
    NVGspWprU64 fwsecDmaBytes;
    NVGspWprU64 booterDmaAddress;
    NVGspWprU64 booterDmaBytes;
    NVGspWprU64 wprMetaDmaAddress;
    NVGspWprU64 wprMetaDmaBytes;
    NVU32 chipId0;
    NVU32 waitTimeoutUs;
    bool bareMetalSilicon;
    bool fwsecCoherentSysmem;
    bool fwsecGpuContiguous;
    bool booterCoherentSysmem;
    bool booterGpuContiguous;
    bool wprMetaGpuContiguous;
};

struct NVGa107NormalBootInputs {
    NVFwsecFrtsInput fwsec;
    NVFwsecFrtsExecInput fwsecRuntime;
    NVGspBooterSec2Inputs sec2Runtime;
    NVGspWprU64 wprMetaDmaAddress;
    bool valid;
};

struct NVGa107NormalBootSources {
    const unsigned char *fwsecPrivateImage;
    NVU32 fwsecPrivateImageBytes;
    // Normal planning checks the complete, unpatched Booter Load container.
    // These borrowed bytes must remain stable throughout planning.
    const unsigned char *booterContainer;
    NVGspBooterHsU64 booterContainerBytes;
    const unsigned char *booterPrivateImage;
    NVGspBooterHsU64 booterPrivateImageBytes;
    NVGspBooterFuseObservation booterFuse;
    NVGspBooterHsU64 wprMetaDmaAddress;
};

struct NVGa107NormalBootPlans {
    NVFwsecFrtsExecPlan fwsec;
    NVGspBooterSec2Plan sec2;
    bool valid;
};

struct NVGa107NormalBootPrefixSources {
    NVGa107NormalBootSources planSources;
    NVGspWprImageInput wprImageInput;
    NVGspWprMetaV1 wprMetadata;
    NVGspWprU64 wprMetadataDmaAddress;
    NVGspWprU64 wprMetadataMappingBytes;
    NVGspWprU64 libosListDmaAddress;
    NVGspWprU64 libosListMappingBytes;
    NVGspWprBootloaderBacking bootloader;
};

enum NVGa107NormalBootPlanVerdict {
    NV_GA107_NORMAL_BOOT_PLANS_OK,
    NV_GA107_NORMAL_BOOT_PLANS_ERR_INPUT,
    NV_GA107_NORMAL_BOOT_PLANS_ERR_ADMISSION,
    NV_GA107_NORMAL_BOOT_PLANS_ERR_SOURCE,
    NV_GA107_NORMAL_BOOT_PLANS_ERR_FWSEC,
    NV_GA107_NORMAL_BOOT_PLANS_ERR_SEC2,
    NV_GA107_NORMAL_BOOT_PLANS_ERR_ALIAS
};

enum NVGa107NormalBootPrefixVerdict {
    NV_GA107_NORMAL_BOOT_PREFIX_OK,
    NV_GA107_NORMAL_BOOT_PREFIX_ERR_INPUT,
    NV_GA107_NORMAL_BOOT_PREFIX_ERR_PLANS,
    NV_GA107_NORMAL_BOOT_PREFIX_ERR_GSP_PLAN,
    NV_GA107_NORMAL_BOOT_PREFIX_ERR_METADATA,
    NV_GA107_NORMAL_BOOT_PREFIX_ERR_BINDING,
    NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING,
    NV_GA107_NORMAL_BOOT_PREFIX_ERR_ALIAS
};

static inline const char *nvGa107BootInputsVerdictName(NVGa107BootInputsVerdict verdict)
{
    switch (verdict) {
    case NV_GA107_BOOT_INPUTS_OK:              return "ok";
    case NV_GA107_BOOT_INPUTS_ERR_INPUT:      return "null-input";
    case NV_GA107_BOOT_INPUTS_ERR_TARGET:     return "target";
    case NV_GA107_BOOT_INPUTS_ERR_BOOT_FACTS: return "boot-facts";
    case NV_GA107_BOOT_INPUTS_ERR_FWSEC_FACTS:return "fwsec-facts";
    case NV_GA107_BOOT_INPUTS_ERR_VBIOS:      return "vbios";
    case NV_GA107_BOOT_INPUTS_ERR_MAPPING:    return "mapping";
    case NV_GA107_BOOT_INPUTS_ERR_ALIAS:      return "output-alias";
    default:                                  return "unknown";
    }
}

static inline const char *nvGa107NormalBootPlanVerdictName(
    NVGa107NormalBootPlanVerdict verdict)
{
    switch (verdict) {
    case NV_GA107_NORMAL_BOOT_PLANS_OK:       return "ok";
    case NV_GA107_NORMAL_BOOT_PLANS_ERR_INPUT:return "null-input";
    case NV_GA107_NORMAL_BOOT_PLANS_ERR_ADMISSION:return "admission";
    case NV_GA107_NORMAL_BOOT_PLANS_ERR_SOURCE:return "source";
    case NV_GA107_NORMAL_BOOT_PLANS_ERR_FWSEC:return "fwsec-plan";
    case NV_GA107_NORMAL_BOOT_PLANS_ERR_SEC2:return "sec2-plan";
    case NV_GA107_NORMAL_BOOT_PLANS_ERR_ALIAS:return "output-alias";
    default:                                  return "unknown";
    }
}

static inline const char *nvGa107NormalBootPrefixVerdictName(
    NVGa107NormalBootPrefixVerdict verdict)
{
    switch (verdict) {
    case NV_GA107_NORMAL_BOOT_PREFIX_OK:           return "ok";
    case NV_GA107_NORMAL_BOOT_PREFIX_ERR_INPUT:    return "null-input";
    case NV_GA107_NORMAL_BOOT_PREFIX_ERR_PLANS:    return "plans";
    case NV_GA107_NORMAL_BOOT_PREFIX_ERR_GSP_PLAN: return "gsp-plan";
    case NV_GA107_NORMAL_BOOT_PREFIX_ERR_METADATA: return "metadata";
    case NV_GA107_NORMAL_BOOT_PREFIX_ERR_BINDING:  return "binding";
    case NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING:  return "mapping";
    case NV_GA107_NORMAL_BOOT_PREFIX_ERR_ALIAS:    return "output-alias";
    default:                                       return "unknown";
    }
}

static inline bool nvGa107NormalBootOutcomeUsable(
    const NVVbiosAcquireOutcome &capture,
    bool debugFwsec,
    const NVVbiosAcquireResult **attempt)
{
    if (!capture.image || !capture.imageBytes || capture.selected >= capture.attemptCount ||
        capture.attemptCount > NV_VBIOS_ACQUIRE_MAX_ATTEMPTS)
        return false;
    const NVVbiosAcquireResult *selected = &capture.attempts[capture.selected];
    if (selected->verdict != NV_VBIOS_ACQ_OK || !selected->chainComplete ||
        selected->chainVerdict != NV_VBIOS_ACQ_OK || selected->chainBytes != capture.imageBytes ||
        selected->fetchedBytes < capture.imageBytes || !selected->fwsecLookupRan ||
        selected->fwsecVerdict != NV_FWSEC_OK || !selected->fwsecPresent ||
        selected->expansionRomOffset == NV_VBIOS_NONE ||
        selected->imageBytes != capture.imageBytes ||
        !nvFwsecFits(capture.imageBytes, selected->fwsec.descOffset,
                     NV_FWSEC_DESC_V3_SIZE_44) ||
        selected->fwsec.descVersion != NV_FWSEC_DESC_VERSION_V3 ||
        selected->fwsec.descSize < NV_FWSEC_DESC_V3_SIZE_44)
        return false;
    if (selected->source != NV_VBIOS_SOURCE_MEMORY &&
        selected->source != NV_VBIOS_SOURCE_ACPI_ROM && selected->source != NV_VBIOS_SOURCE_PROM)
        return false;
    const NVU32 alignBase = selected->source == NV_VBIOS_SOURCE_PROM ? selected->promImageOffset : 0u;
    NVVbiosAcquirePolicy policy = nvVbiosAcquireDefaultPolicy();
    policy.useDebugFwsec = debugFwsec;
    NVVbiosAcquireResult reparsed = {};
    if (nvVbiosValidateImageAtOffset(capture.image, capture.imageBytes, &policy,
                                     alignBase, &reparsed) != NV_VBIOS_ACQ_OK ||
        reparsed.chainBytes != capture.imageBytes ||
        reparsed.expansionRomOffset != selected->expansionRomOffset ||
        reparsed.imageCount != selected->imageCount ||
        reparsed.fnv1a32 != selected->fnv1a32 ||
        reparsed.fwsec.appId != selected->fwsec.appId ||
        reparsed.fwsec.descOffset != selected->fwsec.descOffset ||
        reparsed.fwsec.descVersion != selected->fwsec.descVersion ||
        reparsed.fwsec.descSize != selected->fwsec.descSize)
        return false;
    *attempt = selected;
    return true;
}

static inline bool nvGa107NormalBootMappingsValid(const NVGspBootPrefixSpan &fwsec,
    const NVGspBootPrefixSpan &booter, const NVGspBootPrefixSpan &wprMeta)
{
    return nvGspBooterSec2AddressRange(fwsec.address, fwsec.bytes, nvFwsecFrtsExecDmaLimit()) &&
        nvGspBooterSec2AddressRange(booter.address, booter.bytes, nvGspBooterSec2DmaLimit()) &&
        nvGspBootPrefixSpanValid(wprMeta) &&
        !nvGspBootPrefixSpansOverlap(fwsec, booter) &&
        !nvGspBootPrefixSpansOverlap(fwsec, wprMeta) &&
        !nvGspBootPrefixSpansOverlap(booter, wprMeta);
}

// Build both runtime records from one observation. The VBIOS and metadata
// pointers are borrowed and must stay stable until prefix composition finishes.
// On refusal *out is unchanged, so branch on the verdict for every attempt.
// DMA backing has a separate lifetime governed by the runner's retention report.
static inline NVGa107BootInputsVerdict nvGa107BuildNormalBootInputs(
    const NVGa107BootFacts *facts,
    const NVGa107FwsecFuse *fuse,
    const NVVbiosAcquireOutcome *capture,
    const NVGspWprMetaV1 *wprMeta,
    const NVGa107NormalBootMapping *mapping,
    NVGa107NormalBootInputs *out)
{
    if (!facts || !fuse || !capture || !wprMeta || !mapping || !out)
        return NV_GA107_BOOT_INPUTS_ERR_INPUT;
    if (nvFwsecFrtsAliases(out, sizeof(*out), facts, sizeof(*facts)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), fuse, sizeof(*fuse)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), capture, sizeof(*capture)) ||
        (capture->image && capture->imageBytes &&
         nvFwsecFrtsAliases(out, sizeof(*out), capture->image, capture->imageBytes)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), wprMeta, sizeof(*wprMeta)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), mapping, sizeof(*mapping)))
        return NV_GA107_BOOT_INPUTS_ERR_ALIAS;

    if (!facts->targetConfirmed ||
        !nvGspIsExactGa107Target(facts->pciVendorId, facts->pciDeviceId,
                                 facts->chipId0, facts->boot42))
        return NV_GA107_BOOT_INPUTS_ERR_TARGET;
    const auto gsp = nvGa107FalconCapacity(facts->gsp.raw);
    const auto sec2 = nvGa107FalconCapacity(facts->sec2.raw);
    if (!facts->debugFuseReadable ||
        !nvGa107BootRegisterReadable(facts->debugFuseRaw) ||
        facts->useDebugFwsec != ((facts->debugFuseRaw & 1u) == 0) ||
        !nvGa107BootRegisterReadable(facts->gspHwcfg2) ||
        !nvFalconIsRiscvCapable(facts->gspHwcfg2) ||
        !nvGa107BootRegisterReadable(facts->gsp.raw) ||
        !nvGa107BootRegisterReadable(facts->sec2.raw) ||
        gsp.imemBytes != facts->gsp.imemBytes || gsp.dmemBytes != facts->gsp.dmemBytes ||
        sec2.imemBytes != facts->sec2.imemBytes || sec2.dmemBytes != facts->sec2.dmemBytes ||
        !facts->gsp.imemBytes || !facts->gsp.dmemBytes ||
        !facts->sec2.imemBytes || !facts->sec2.dmemBytes)
        return NV_GA107_BOOT_INPUTS_ERR_BOOT_FACTS;

    if (!fuse->descriptorRead || !fuse->readable || fuse->ucodeId == 0u ||
        fuse->ucodeId > NV_GA107_GSP_UCODE_FUSE_COUNT ||
        !nvGa107BootRegisterReadable(fuse->raw) ||
        fuse->version != nvGspBooterFuseVersionFromMask(fuse->raw) ||
        fuse->registerOffset != NV_GA107_GSP_UCODE_FUSE_BASE + 4u * (fuse->ucodeId - 1u) ||
        !nvGa107FwsecSignatureVersionPresent(*fuse))
        return NV_GA107_BOOT_INPUTS_ERR_FWSEC_FACTS;

    const NVVbiosAcquireResult *selected = nullptr;
    if (!nvGa107NormalBootOutcomeUsable(*capture, facts->useDebugFwsec, &selected))
        return NV_GA107_BOOT_INPUTS_ERR_VBIOS;
    const NVU32 desc = selected->fwsec.descOffset;
    if (fuse->ucodeId != nvFwsecRead8(capture->image, desc + NV_FWSEC_DESC_V3_UCODE_ID_OFFSET) ||
        fuse->signatureVersions != nvFwsecRead16(capture->image, desc + NV_FWSEC_DESC_V3_SIGNATURE_VERSIONS_OFFSET))
        return NV_GA107_BOOT_INPUTS_ERR_FWSEC_FACTS;

    const auto fwsecImageBytes = nvGspWprAlignUp(nvFwsecRead32(capture->image, desc + 4), NV_FWSEC_EXEC_BLOCK_BYTES);
    if (mapping->fwsecDmaBytes < fwsecImageBytes || !mapping->bareMetalSilicon || !mapping->fwsecCoherentSysmem ||
        !mapping->fwsecGpuContiguous || !mapping->booterCoherentSysmem ||
        !mapping->booterGpuContiguous || !mapping->wprMetaGpuContiguous ||
        !mapping->fwsecDmaAddress || !mapping->fwsecDmaBytes ||
        !mapping->booterDmaAddress || !mapping->booterDmaBytes ||
        !mapping->wprMetaDmaAddress || !mapping->wprMetaDmaBytes || !mapping->waitTimeoutUs ||
        (mapping->fwsecDmaAddress & (NV_FWSEC_EXEC_BLOCK_BYTES - 1u)) ||
        (mapping->booterDmaAddress & (NV_GSP_BOOTER_EXEC_DMA_BLOCK_BYTES - 1u)) ||
        (mapping->wprMetaDmaAddress & (NV_GSP_WPR_SYSMEM_PAGE_BYTES - 1u)) ||
        (mapping->wprMetaDmaBytes & (NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES - 1u)) ||
        mapping->chipId0 != facts->chipId0 || !nvGa107BootRegisterReadable(mapping->chipId0) ||
        nvPartVerdict(mapping->chipId0) != NV_PART_TARGET)
        return NV_GA107_BOOT_INPUTS_ERR_MAPPING;

    const NVGspBootPrefixSpan fwsecSpan = {
        mapping->fwsecDmaAddress, mapping->fwsecDmaBytes
    };
    const NVGspBootPrefixSpan booterSpan = {
        mapping->booterDmaAddress, mapping->booterDmaBytes
    };
    const NVGspBootPrefixSpan wprMetaSpan = {
        mapping->wprMetaDmaAddress, mapping->wprMetaDmaBytes
    };
    if (!nvGa107NormalBootMappingsValid(fwsecSpan, booterSpan, wprMetaSpan))
        return NV_GA107_BOOT_INPUTS_ERR_MAPPING;

    NVGa107NormalBootInputs staged = {};
    staged.fwsec.vbios = capture->image;
    staged.fwsec.vbiosBytes = capture->imageBytes;
    staged.fwsec.expansionRomOffset = selected->expansionRomOffset;
    staged.fwsec.useDebugFwsec = facts->useDebugFwsec;
    staged.fwsec.ucodeFuseVersion = fuse->version;
    staged.fwsec.wprMeta = wprMeta;

    staged.fwsecRuntime.normalBoot = true;
    staged.fwsecRuntime.bareMetalSilicon = mapping->bareMetalSilicon;
    staged.fwsecRuntime.gspClient = true;
    staged.fwsecRuntime.fullChipReset = false;
    staged.fwsecRuntime.riscvEnabledBeforePrepare = nvFalconIsRiscvCapable(facts->gspHwcfg2);
    staged.fwsecRuntime.coherentSysmem = mapping->fwsecCoherentSysmem;
    staged.fwsecRuntime.contiguousGpuMapping = mapping->fwsecGpuContiguous;
    staged.fwsecRuntime.chipId0 = mapping->chipId0;
    staged.fwsecRuntime.imageDmaAddress = mapping->fwsecDmaAddress;
    staged.fwsecRuntime.imageDmaBytes = mapping->fwsecDmaBytes;
    staged.fwsecRuntime.imemCapacityBytes = facts->gsp.imemBytes;
    staged.fwsecRuntime.dmemCapacityBytes = facts->gsp.dmemBytes;
    staged.fwsecRuntime.waitTimeoutUs = mapping->waitTimeoutUs;

    staged.sec2Runtime.firmwareDmaAddress = mapping->booterDmaAddress;
    staged.sec2Runtime.firmwareDmaBytes = mapping->booterDmaBytes;
    staged.sec2Runtime.wprMetaDmaBytes = mapping->wprMetaDmaBytes;
    staged.wprMetaDmaAddress = mapping->wprMetaDmaAddress;
    staged.sec2Runtime.chipId0 = mapping->chipId0;
    staged.sec2Runtime.imemCapacityBytes = facts->sec2.imemBytes;
    staged.sec2Runtime.dmemCapacityBytes = facts->sec2.dmemBytes;
    staged.sec2Runtime.bareMetalSilicon = mapping->bareMetalSilicon;
    staged.sec2Runtime.firmwareCoherentSysmem = mapping->booterCoherentSysmem;
    staged.sec2Runtime.firmwareGpuContiguous = mapping->booterGpuContiguous;
    staged.sec2Runtime.wprMetaGpuContiguous = mapping->wprMetaGpuContiguous;
    staged.valid = true;
    *out = staged;
    return NV_GA107_BOOT_INPUTS_OK;
}

static inline bool nvGa107AliasesBootSource(const void *output, NVGspWprU64 outputBytes,
    const NVFwsecFrtsInput &fwsec, const NVGa107NormalBootSources &sources)
{
    return nvFwsecFrtsAliases(output, outputBytes, fwsec.vbios, fwsec.vbiosBytes) ||
        nvFwsecFrtsAliases(output, outputBytes, fwsec.wprMeta, sizeof(NVGspWprMetaV1)) ||
        nvFwsecFrtsAliases(output, outputBytes, sources.fwsecPrivateImage, sources.fwsecPrivateImageBytes) ||
        nvFwsecFrtsAliases(output, outputBytes, sources.booterContainer, sources.booterContainerBytes) ||
        nvFwsecFrtsAliases(output, outputBytes, sources.booterPrivateImage, sources.booterPrivateImageBytes);
}

// Production GA107 (GA102-shared) Booter Load extracted from 610.57.04.
// See reference/recon-reports/gsp-61057-reference-set.md for provenance and
// the byte-identical 570.144 fixture. This pins byte identity only.
static inline bool nvGa107Is610BooterLoad(const unsigned char *container,
                                        NVGspBooterHsU64 bytes)
{
    static constexpr NVGspBooterHsU64 containerBytes = 61304u;
    static_assert(containerBytes <= NV_SHA256_MAX_BYTES, "Booter must fit SHA-256 bound");
    static constexpr unsigned char expected[NV_SHA256_DIGEST_BYTES] = {
        0x44, 0x97, 0xe3, 0xef, 0xf7, 0xe9, 0x5c, 0x77,
        0x4b, 0x8a, 0x56, 0x9d, 0x17, 0xb2, 0x7c, 0x08,
        0xc9, 0x65, 0x01, 0x58, 0xd1, 0x0b, 0x22, 0x9d,
        0x2b, 0xe8, 0x1c, 0xdc, 0xad, 0x9a, 0x08, 0x5b,
    };
    unsigned char digest[NV_SHA256_DIGEST_BYTES];
    if (bytes != containerBytes || !nvSha256(container, bytes, digest))
        return false;
    for (unsigned int i = 0; i < NV_SHA256_DIGEST_BYTES; ++i)
        if (digest[i] != expected[i])
            return false;
    return true;
}

// Run the two existing immutable plan builders over the admitted records and
// their separately staged private images. The source bytes are never copied or
// modified here. This function only produces plans for a later coordinator.
static inline NVGa107NormalBootPlanVerdict nvGa107PlanNormalBoot(
    const NVGa107NormalBootInputs *inputs,
    const NVGa107NormalBootSources *sources,
    NVGa107NormalBootPlans *out)
{
    if (!inputs || !sources || !out)
        return NV_GA107_NORMAL_BOOT_PLANS_ERR_INPUT;
    if (nvFwsecFrtsAliases(out, sizeof(*out), inputs, sizeof(*inputs)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), sources, sizeof(*sources)) ||
        nvGa107AliasesBootSource(out, sizeof(*out), inputs->fwsec, *sources))
        return NV_GA107_NORMAL_BOOT_PLANS_ERR_ALIAS;
    if (!inputs->valid)
        return NV_GA107_NORMAL_BOOT_PLANS_ERR_ADMISSION;
    if (!sources->fwsecPrivateImage || !sources->fwsecPrivateImageBytes ||
        !sources->booterPrivateImage || !sources->booterPrivateImageBytes ||
        !sources->wprMetaDmaAddress || !sources->booterFuse.valid)
        return NV_GA107_NORMAL_BOOT_PLANS_ERR_SOURCE;
    if (sources->wprMetaDmaAddress != inputs->wprMetaDmaAddress ||
        !nvGa107NormalBootMappingsValid(
            {inputs->fwsecRuntime.imageDmaAddress, inputs->fwsecRuntime.imageDmaBytes},
            {inputs->sec2Runtime.firmwareDmaAddress, inputs->sec2Runtime.firmwareDmaBytes},
             {inputs->wprMetaDmaAddress, inputs->sec2Runtime.wprMetaDmaBytes}))
        return NV_GA107_NORMAL_BOOT_PLANS_ERR_SOURCE;
    if (!nvGa107Is610BooterLoad(sources->booterContainer, sources->booterContainerBytes))
        return NV_GA107_NORMAL_BOOT_PLANS_ERR_SOURCE;

    NVGa107NormalBootPlans staged = {};
    if (nvFwsecFrtsPlanExecution(
            &inputs->fwsec,
            sources->fwsecPrivateImage,
            sources->fwsecPrivateImageBytes,
            &inputs->fwsecRuntime,
            &staged.fwsec) != NV_FWSEC_EXEC_OK)
        return NV_GA107_NORMAL_BOOT_PLANS_ERR_FWSEC;
    if (nvGspPlanGa107BooterSec2(
            sources->booterContainer,
            sources->booterContainerBytes,
            &sources->booterFuse,
            sources->booterPrivateImage,
            sources->booterPrivateImageBytes,
            sources->wprMetaDmaAddress,
            &inputs->sec2Runtime,
            &staged.sec2) != NV_GSP_BOOTER_SEC2_OK)
        return NV_GA107_NORMAL_BOOT_PLANS_ERR_SEC2;
    staged.valid = true;
    *out = staged;
    return NV_GA107_NORMAL_BOOT_PLANS_OK;
}

// Compose the exact prefix input consumed by NVGspBootPrefixRunner.hpp. This
// is the final pure join before a caller supplies budgets and callbacks. It
// regenerates the GSP preparation plan from the admitted chip and LibOS IOVA,
// then checks every cross-stage identity and address relation the runner needs.
static inline NVGa107NormalBootPrefixVerdict nvGa107BuildNormalBootPrefixInput(
    const NVGa107NormalBootInputs *inputs,
    const NVGa107NormalBootPrefixSources *sources,
    NVGspBootPrefixInput *out)
{
    if (!inputs || !sources || !out)
        return NV_GA107_NORMAL_BOOT_PREFIX_ERR_INPUT;
    if (nvFwsecFrtsAliases(out, sizeof(*out), inputs, sizeof(*inputs)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), sources, sizeof(*sources)) ||
        nvGa107AliasesBootSource(out, sizeof(*out), inputs->fwsec, sources->planSources) ||
        nvFwsecFrtsAliases(out, sizeof(*out), sources->bootloader.container, sources->bootloader.containerBytes) ||
        nvFwsecFrtsAliases(out, sizeof(*out), sources->bootloader.mapped, sources->bootloader.mappedBytes))
        return NV_GA107_NORMAL_BOOT_PREFIX_ERR_ALIAS;
    if (!inputs->valid || !inputs->fwsec.vbios || !inputs->fwsec.vbiosBytes ||
        !inputs->fwsec.wprMeta)
        return NV_GA107_NORMAL_BOOT_PREFIX_ERR_PLANS;
    if (sources->planSources.wprMetaDmaAddress != sources->wprMetadataDmaAddress ||
        sources->planSources.wprMetaDmaAddress != inputs->wprMetaDmaAddress)
        return NV_GA107_NORMAL_BOOT_PREFIX_ERR_BINDING;
    if (sources->wprMetadataMappingBytes < NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES ||
        sources->libosListMappingBytes < NV_GSP_LIBOS_INIT_LIST_BYTES ||
        (sources->wprMetadataDmaAddress & (NV_GSP_WPR_SYSMEM_PAGE_BYTES - 1)) ||
        (sources->libosListDmaAddress & (NV_GSP_LIBOS_INIT_LIST_BYTES - 1)) ||
        !nvGspBootPrefixSpanValid({sources->wprMetadataDmaAddress,
                                   sources->wprMetadataMappingBytes}) ||
        !nvGspBootPrefixSpanValid({sources->libosListDmaAddress,
                                   sources->libosListMappingBytes}))
        return NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING;

    NVGa107NormalBootPlans plans = {};
    if (nvGa107PlanNormalBoot(inputs, &sources->planSources, &plans) !=
        NV_GA107_NORMAL_BOOT_PLANS_OK || !plans.valid)
        return NV_GA107_NORMAL_BOOT_PREFIX_ERR_PLANS;

    NVGspBootPreparePlan gsp = {};
    if (nvGspPlanGa107BootPrepare(
            inputs->fwsecRuntime.chipId0,
            sources->libosListDmaAddress,
            inputs->fwsecRuntime.waitTimeoutUs,
            &gsp) != NV_GSP_PREP_OK)
        return NV_GA107_NORMAL_BOOT_PREFIX_ERR_GSP_PLAN;

    const unsigned char *haveMetadata =
        reinterpret_cast<const unsigned char *>(&sources->wprMetadata);
    const unsigned char *fwsecMetadata =
        reinterpret_cast<const unsigned char *>(inputs->fwsec.wprMeta);
    for (NVU32 i = 0; i < sizeof(sources->wprMetadata); ++i)
        if (fwsecMetadata[i] != haveMetadata[i])
            return NV_GA107_NORMAL_BOOT_PREFIX_ERR_METADATA;

    const NVGspBootPrefixBindings bindings = {
        sources->wprImageInput,
        sources->wprMetadata,
        sources->wprMetadataDmaAddress,
        sources->wprMetadataMappingBytes,
        sources->libosListDmaAddress,
        sources->libosListMappingBytes,
        sources->bootloader
    };
    const NVGspBootPrefixInput staged = {plans.fwsec, gsp, plans.sec2, bindings};
    switch (nvGspBootPrefixValidateBindings(staged)) {
    case NV_GSP_PREFIX_ACTIVE: break;
    case NV_GSP_PREFIX_ERR_METADATA: return NV_GA107_NORMAL_BOOT_PREFIX_ERR_METADATA;
    case NV_GSP_PREFIX_ERR_MAPPING: return NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING;
    default: return NV_GA107_NORMAL_BOOT_PREFIX_ERR_BINDING;
    }
    *out = staged;
    return NV_GA107_NORMAL_BOOT_PREFIX_OK;
}

#endif // NV_GA107_BOOT_INPUTS_HPP
