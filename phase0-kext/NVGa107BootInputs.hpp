// SPDX-License-Identifier: MIT
// Immutable GA107 normal-boot inputs assembled from one captured VBIOS and
// one boot-facts observation. This is an admission layer only. It performs no
// MMIO, allocation, DMA mapping or firmware execution.
#ifndef NV_GA107_BOOT_INPUTS_HPP
#define NV_GA107_BOOT_INPUTS_HPP

#include "NVGa107BootFacts.hpp"
#include "NVGspFwsecFrtsExec.hpp"
#include "NVGspBooterExecSequencePlan.hpp"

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
    NVGspWprU64 firmwareDmaAddress;
    NVGspWprU64 firmwareDmaBytes;
    NVGspWprU64 wprMetaDmaBytes;
    NVU32 chipId0;
    NVU32 waitTimeoutUs;
    bool bareMetalSilicon;
    bool firmwareCoherentSysmem;
    bool firmwareGpuContiguous;
    bool wprMetaGpuContiguous;
};

struct NVGa107NormalBootInputs {
    NVFwsecFrtsInput fwsec;
    NVFwsecFrtsExecInput fwsecRuntime;
    NVGspBooterSec2Inputs sec2Runtime;
    bool valid;
};

struct NVGa107NormalBootSources {
    const unsigned char *fwsecPrivateImage;
    NVU32 fwsecPrivateImageBytes;
    const unsigned char *booterContainer;
    NVU32 booterContainerBytes;
    const unsigned char *booterPrivateImage;
    NVU32 booterPrivateImageBytes;
    NVGspBooterFuseObservation booterFuse;
    NVGspBooterHsU64 wprMetaDmaAddress;
};

struct NVGa107NormalBootPlans {
    NVFwsecFrtsExecPlan fwsec;
    NVGspBooterSec2Plan sec2;
    bool valid;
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

static inline bool nvGa107NormalBootOutcomeUsable(
    const NVVbiosAcquireOutcome &capture,
    const NVVbiosAcquireResult **attempt)
{
    if (!capture.image || !capture.imageBytes || capture.selected >= capture.attemptCount ||
        capture.selected >= 2u)
        return false;
    const NVVbiosAcquireResult *selected = &capture.attempts[capture.selected];
    if (selected->verdict != NV_VBIOS_ACQ_OK || !selected->fwsecPresent ||
        selected->expansionRomOffset == NV_VBIOS_NONE ||
        selected->imageBytes != capture.imageBytes ||
        !nvFwsecFits(capture.imageBytes, selected->fwsec.descOffset,
                     NV_FWSEC_DESC_V3_SIZE_44) ||
        selected->fwsec.descVersion != NV_FWSEC_DESC_VERSION_V3 ||
        selected->fwsec.descSize < NV_FWSEC_DESC_V3_SIZE_44)
        return false;
    *attempt = selected;
    return true;
}

// Build both runtime input records from the same observation. The caller must
// still run nvFwsecFrtsPlanExecution() and nvGspPlanGa107BooterSec2() with the
// returned records and the private images they separately validate.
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
        nvFwsecFrtsAliases(out, sizeof(*out), wprMeta, sizeof(*wprMeta)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), mapping, sizeof(*mapping)))
        return NV_GA107_BOOT_INPUTS_ERR_ALIAS;

    if (!facts->targetConfirmed || !nvGa107BootRegisterReadable(facts->gspHwcfg2) ||
        !nvFalconIsRiscvCapable(facts->gspHwcfg2) ||
        !nvGa107BootRegisterReadable(facts->gsp.raw) ||
        !nvGa107BootRegisterReadable(facts->sec2.raw) ||
        !facts->gsp.imemBytes || !facts->gsp.dmemBytes ||
        !facts->sec2.imemBytes || !facts->sec2.dmemBytes)
        return NV_GA107_BOOT_INPUTS_ERR_BOOT_FACTS;

    if (!fuse->descriptorRead || !fuse->readable || fuse->ucodeId == 0u ||
        fuse->ucodeId > NV_GA107_GSP_UCODE_FUSE_COUNT ||
        !nvGa107FwsecSignatureVersionPresent(*fuse))
        return NV_GA107_BOOT_INPUTS_ERR_FWSEC_FACTS;

    const NVVbiosAcquireResult *selected = nullptr;
    if (!nvGa107NormalBootOutcomeUsable(*capture, &selected))
        return NV_GA107_BOOT_INPUTS_ERR_VBIOS;

    if (!mapping->bareMetalSilicon || !mapping->firmwareCoherentSysmem ||
        !mapping->firmwareGpuContiguous || !mapping->wprMetaGpuContiguous ||
        !mapping->firmwareDmaAddress || !mapping->firmwareDmaBytes ||
        !mapping->wprMetaDmaBytes || !mapping->waitTimeoutUs ||
        (mapping->firmwareDmaAddress & (NV_FWSEC_EXEC_BLOCK_BYTES - 1u)) ||
        (mapping->wprMetaDmaBytes & (NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES - 1u)) ||
        mapping->firmwareDmaBytes < selected->imageBytes ||
        !nvGa107BootRegisterReadable(mapping->chipId0) ||
        nvPartVerdict(mapping->chipId0) != NV_PART_TARGET)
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
    staged.fwsecRuntime.riscvEnabledBeforePrepare = true;
    staged.fwsecRuntime.coherentSysmem = mapping->firmwareCoherentSysmem;
    staged.fwsecRuntime.contiguousGpuMapping = mapping->firmwareGpuContiguous;
    staged.fwsecRuntime.chipId0 = mapping->chipId0;
    staged.fwsecRuntime.imageDmaAddress = mapping->firmwareDmaAddress;
    staged.fwsecRuntime.imageDmaBytes = mapping->firmwareDmaBytes;
    staged.fwsecRuntime.imemCapacityBytes = facts->gsp.imemBytes;
    staged.fwsecRuntime.dmemCapacityBytes = facts->gsp.dmemBytes;
    staged.fwsecRuntime.waitTimeoutUs = mapping->waitTimeoutUs;

    staged.sec2Runtime.firmwareDmaAddress = mapping->firmwareDmaAddress;
    staged.sec2Runtime.firmwareDmaBytes = mapping->firmwareDmaBytes;
    staged.sec2Runtime.wprMetaDmaBytes = mapping->wprMetaDmaBytes;
    staged.sec2Runtime.chipId0 = mapping->chipId0;
    staged.sec2Runtime.imemCapacityBytes = facts->sec2.imemBytes;
    staged.sec2Runtime.dmemCapacityBytes = facts->sec2.dmemBytes;
    staged.sec2Runtime.bareMetalSilicon = mapping->bareMetalSilicon;
    staged.sec2Runtime.firmwareCoherentSysmem = mapping->firmwareCoherentSysmem;
    staged.sec2Runtime.firmwareGpuContiguous = mapping->firmwareGpuContiguous;
    staged.sec2Runtime.wprMetaGpuContiguous = mapping->wprMetaGpuContiguous;
    staged.valid = true;
    *out = staged;
    return NV_GA107_BOOT_INPUTS_OK;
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
        nvFwsecFrtsAliases(out, sizeof(*out), sources, sizeof(*sources)))
        return NV_GA107_NORMAL_BOOT_PLANS_ERR_ALIAS;
    if (!inputs->valid)
        return NV_GA107_NORMAL_BOOT_PLANS_ERR_ADMISSION;
    if (!sources->fwsecPrivateImage || !sources->fwsecPrivateImageBytes ||
        !sources->booterContainer || !sources->booterContainerBytes ||
        !sources->booterPrivateImage || !sources->booterPrivateImageBytes ||
        !sources->wprMetaDmaAddress || !sources->booterFuse.valid)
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

#endif // NV_GA107_BOOT_INPUTS_HPP
