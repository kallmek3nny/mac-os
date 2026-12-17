// SPDX-License-Identifier: MIT
// GA107 Complete 24-Selector macOS IOUserClient ABI v2 (selectors 0..23),
// extending NVGa107UserClientFull610 (0..17) with:
//   18: NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR - fixed-width 336 B NVGa107DeviceDescriptor610
//   19: NV_GA107_UC_SEL_QUERY_METAL_LIMITS      - fixed-width 64 B Metal 3/Vulkan limits
//   20: NV_GA107_UC_SEL_SET_TSG_QOS             - TSG QoS (BACKGROUND_COMPUTE / STANDARD_3D / INTERACTIVE_UI)
//   21: NV_GA107_UC_SEL_FLUSH_L2_CACHE          - full GPU L2/FB cache flush (refuses while in GC6!)
//   22: NV_GA107_UC_SEL_PCIE_CONTROL            - privileged PCIe ASPM toggle & Gen1..Gen4 speed lock
//   23: NV_GA107_UC_SEL_GC6_CONTROL             - privileged laptop RTD3/GC6 deep-sleep entry/exit
//
// Security invariants:
//   - All fixed-width ABI structs carry explicit padding, static_assert size pin,
//     and reserved-zero rejection.
//   - Mutating selectors (20..23) refuse when GPU is in GC6 (except GC6_CONTROL EXIT)
//     and enforce callerMayWrite privilege gating (INTERACTIVE_UI QoS, PCIe, GC6).
//   - Zero raw GPU VAs, GDDR6 physical addresses, or kernel pointers cross the ABI.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_USER_CLIENT_V2610_HPP
#define NV_GA107_USER_CLIENT_V2610_HPP

#include "NVGa107DeviceExport610.hpp"
#include "NVGa107TsgPreempt610.hpp"
#include "NVGa107UserClientFull610.hpp"

#define NV_GA107_UC_V2_SELECTOR_COUNT                  24u

enum NVGa107UcV2Selector : NVU32 {
    NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR = 18u,
    NV_GA107_UC_SEL_QUERY_METAL_LIMITS      = 19u,
    NV_GA107_UC_SEL_SET_TSG_QOS             = 20u,
    NV_GA107_UC_SEL_FLUSH_L2_CACHE          = 21u,
    NV_GA107_UC_SEL_PCIE_CONTROL            = 22u,
    NV_GA107_UC_SEL_GC6_CONTROL             = 23u
};

// Fixed-width explicitly padded 64-byte Metal limits ABI struct (selector 19).
struct NVGa107UcMetalLimitsOut {
    NVGspWprU64 recommendedMaxWorkingSetSize;
    NVGspWprU64 maxBufferLength;
    NVU32 maxThreadsPerThreadgroup;
    NVU32 maxThreadgroupMemoryLength;
    NVU32 maxThreadgroupMemoryLengthOptIn;
    NVU32 maxColorAttachments;
    NVU32 maxTextureWidth2D;
    NVU32 maxViewports;
    NVU32 featureFlags; // bit0=headless, bit1=BC, bit2=fp32Filter, bit3=nonUniformTG, bit4=raytracing, bit5=fnPtrs
    NVU32 reserved0;
    NVU32 reserved1;
    NVU32 reserved2;
    NVU32 reserved3;
    NVU32 reserved4;
};
static_assert(sizeof(NVGa107UcMetalLimitsOut) == 64u, "NVGa107UcMetalLimitsOut ABI size locked at 64 bytes");

#define NV_UC_METAL_FLAG_HEADLESS                      (1u << 0)
#define NV_UC_METAL_FLAG_BC_COMPRESSION                (1u << 1)
#define NV_UC_METAL_FLAG_FP32_FILTER                   (1u << 2)
#define NV_UC_METAL_FLAG_NON_UNIFORM_TG                (1u << 3)
#define NV_UC_METAL_FLAG_RAYTRACING                    (1u << 4)
#define NV_UC_METAL_FLAG_FUNCTION_POINTERS             (1u << 5)

// Selector 20: TSG QoS profile control (16 bytes).
struct NVGa107UcSetTsgQosIn {
    NVU32 engine;      // 0=CE, 1=COMPUTE, 2=GR3D
    NVU32 qosProfile;  // 0=BACKGROUND_COMPUTE, 1=STANDARD_3D, 2=INTERACTIVE_UI (privileged!)
    NVU32 reserved0;   // must be 0
    NVU32 reserved1;   // must be 0
};
static_assert(sizeof(NVGa107UcSetTsgQosIn) == 16u, "NVGa107UcSetTsgQosIn ABI size locked");

// Selector 21: GPU L2 / FB cache flush (16 bytes).
struct NVGa107UcFlushL2In {
    NVU32 aperture;    // 0=VIDMEM, 1=SYSMEM, 2=PEER
    NVU32 actionFlags; // bit0=writeBack, bit1=invalidate, bit2=fbFlush (non-zero!)
    NVU32 reserved0;   // must be 0
    NVU32 reserved1;   // must be 0
};
static_assert(sizeof(NVGa107UcFlushL2In) == 16u, "NVGa107UcFlushL2In ABI size locked");

#define NV_UC_FLUSH_ACT_WRITE_BACK                     (1u << 0)
#define NV_UC_FLUSH_ACT_INVALIDATE                     (1u << 1)
#define NV_UC_FLUSH_ACT_FB_FLUSH                       (1u << 2)
#define NV_UC_FLUSH_ACT_VALID_MASK                     0x7u

// Selector 22: Privileged PCIe ASPM & Gen1..Gen4 speed control (16 bytes).
struct NVGa107UcPcieControlIn {
    NVU32 applyMask;   // bit0=ASPM, bit1=SPEED (non-zero!)
    NVU32 enableAspm;  // 0 or 1
    NVU32 speedCode;   // 1..4 (Gen1..Gen4) when bit1 set
    NVU32 reserved0;   // must be 0
};
static_assert(sizeof(NVGa107UcPcieControlIn) == 16u, "NVGa107UcPcieControlIn ABI size locked");

#define NV_UC_PCIE_APPLY_ASPM_BIT                      (1u << 0)
#define NV_UC_PCIE_APPLY_SPEED_BIT                     (1u << 1)
#define NV_UC_PCIE_APPLY_VALID_MASK                    0x3u

// Selector 23: Privileged laptop RTD3 / GC6 deep-sleep control (16 B in, 16 B out).
struct NVGa107UcGc6ControlIn {
    NVU32 action;      // 0=EXIT, 1=ENTER
    NVU32 flavorId;    // 0=MSHYBRID, 1=OPTIMUS
    NVU32 stepMask;    // 1..3 on ENTER
    NVU32 flags;       // bit0=isRtd3, bit1=cutCoreRail (other bits must be 0)
};
static_assert(sizeof(NVGa107UcGc6ControlIn) == 16u, "NVGa107UcGc6ControlIn ABI size locked");

struct NVGa107UcGc6ControlOut {
    NVU32 inGc6;
    NVU32 lastExitWasRtd3Hot;
    NVU32 entryCount;
    NVU32 exitCount;
};
static_assert(sizeof(NVGa107UcGc6ControlOut) == 16u, "NVGa107UcGc6ControlOut ABI size locked");

struct NVGa107UcV2DispatchContext610 {
    NVGa107UcFullDispatchContext610 full;
    const NVGa107DeviceDescriptor610 *deviceDesc;     // populated from completed 9-stage probe
    NVGa107FbCacheFlushWorkspace610 *flushWs;         // off-stack 4024 B workspace for selector 21
    NVGa107Gc6State610 *gc6State;                     // live RTD3/GC6 state tracker
    NVU32 activeClientCount;
    bool anyClientQuarantined;
};

static inline bool nvGa107UcLookupV2Selector(NVU32 selector, NVGa107UcSelectorSpec *out)
{
    if (!out) return false;
    if (selector < NV_GA107_UC_FULL_SELECTOR_COUNT)
        return nvGa107UcLookupFullSelector(selector, out);
    static const NVGa107UcSelectorSpec kV2[6] = {
        {NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR, 0u,                                 sizeof(NVGa107DeviceDescriptor610), false},
        {NV_GA107_UC_SEL_QUERY_METAL_LIMITS,      0u,                                 sizeof(NVGa107UcMetalLimitsOut),    false},
        {NV_GA107_UC_SEL_SET_TSG_QOS,             sizeof(NVGa107UcSetTsgQosIn),       0u,                                 false},
        {NV_GA107_UC_SEL_FLUSH_L2_CACHE,          sizeof(NVGa107UcFlushL2In),         0u,                                 true},
        {NV_GA107_UC_SEL_PCIE_CONTROL,            sizeof(NVGa107UcPcieControlIn),     0u,                                 true},
        {NV_GA107_UC_SEL_GC6_CONTROL,             sizeof(NVGa107UcGc6ControlIn),      sizeof(NVGa107UcGc6ControlOut),     true},
    };
    const NVU32 idx = selector - NV_GA107_UC_FULL_SELECTOR_COUNT;
    if (idx >= 6u) return false;
    *out = kV2[idx];
    return true;
}

static inline NVGa107UcStatus nvGa107UcValidateV2Call(
    NVU32 selector,
    const void *inBuf, NVU32 inBytes,
    void *outBuf, NVU32 outBytes,
    bool callerMayWrite)
{
    switch (selector) {
    case NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR:
        return (inBytes == 0u && outBuf && outBytes == sizeof(NVGa107DeviceDescriptor610))
            ? NV_GA107_UC_OK : NV_GA107_UC_ERR_SIZE;
    case NV_GA107_UC_SEL_QUERY_METAL_LIMITS:
        return (inBytes == 0u && outBuf && outBytes == sizeof(NVGa107UcMetalLimitsOut))
            ? NV_GA107_UC_OK : NV_GA107_UC_ERR_SIZE;
    case NV_GA107_UC_SEL_SET_TSG_QOS:
        return (inBuf && inBytes == sizeof(NVGa107UcSetTsgQosIn) && outBytes == 0u)
            ? NV_GA107_UC_OK : NV_GA107_UC_ERR_SIZE;
    case NV_GA107_UC_SEL_FLUSH_L2_CACHE:
        if (!callerMayWrite) return NV_GA107_UC_ERR_DISABLED;
        return (inBuf && inBytes == sizeof(NVGa107UcFlushL2In) && outBytes == 0u)
            ? NV_GA107_UC_OK : NV_GA107_UC_ERR_SIZE;
    case NV_GA107_UC_SEL_PCIE_CONTROL:
        if (!callerMayWrite) return NV_GA107_UC_ERR_DISABLED;
        return (inBuf && inBytes == sizeof(NVGa107UcPcieControlIn) && outBytes == 0u)
            ? NV_GA107_UC_OK : NV_GA107_UC_ERR_SIZE;
    case NV_GA107_UC_SEL_GC6_CONTROL:
        if (!callerMayWrite) return NV_GA107_UC_ERR_DISABLED;
        return (inBuf && inBytes == sizeof(NVGa107UcGc6ControlIn) &&
                outBuf && outBytes == sizeof(NVGa107UcGc6ControlOut))
            ? NV_GA107_UC_OK : NV_GA107_UC_ERR_SIZE;
    default:
        return NV_GA107_UC_ERR_SELECTOR;
    }
}

// Complete 24-selector (0..23) macOS IOUserClient dispatcher!
static inline NVGa107UcStatus nvGa107UcDispatchV2Call610(
    const NVGa107UcV2DispatchContext610 *v2Ctx,
    NVU32 selector,
    const void *inBuf, NVU32 inBytes,
    void *outBuf, NVU32 outBytes)
{
    if (!v2Ctx || !v2Ctx->full.ext.base.rt) return NV_GA107_UC_ERR_ARGUMENT;
    if (selector < NV_GA107_UC_FULL_SELECTOR_COUNT) {
        if (v2Ctx->gc6State && v2Ctx->gc6State->inGc6) return NV_GA107_UC_ERR_RUNTIME;
        return nvGa107UcDispatchFullCall610(&v2Ctx->full, selector, inBuf, inBytes, outBuf, outBytes);
    }

    const auto &b = v2Ctx->full.ext.base;
    const auto valid = nvGa107UcValidateV2Call(selector, inBuf, inBytes, outBuf, outBytes, b.callerMayWrite);
    if (valid != NV_GA107_UC_OK) return valid;

    auto *rt = b.rt;
    const bool inGc6 = (v2Ctx->gc6State && v2Ctx->gc6State->inGc6);

    switch (selector) {
    case NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR:
        if (!v2Ctx->deviceDesc || v2Ctx->deviceDesc->abiVersion != NV_GA107_DEVICE_EXPORT_ABI_VERSION)
            return NV_GA107_UC_ERR_RUNTIME;
        *static_cast<NVGa107DeviceDescriptor610 *>(outBuf) = *v2Ctx->deviceDesc;
        return NV_GA107_UC_OK;

    case NV_GA107_UC_SEL_QUERY_METAL_LIMITS: {
        if (!v2Ctx->deviceDesc) return NV_GA107_UC_ERR_RUNTIME;
        NVGa107MetalLimits610 ml = {};
        if (!nvGa107DeriveMetalLimits610(v2Ctx->deviceDesc, &ml)) return NV_GA107_UC_ERR_RUNTIME;
        NVGa107UcMetalLimitsOut out = {};
        out.recommendedMaxWorkingSetSize    = ml.recommendedMaxWorkingSetSize;
        out.maxBufferLength                 = ml.maxBufferLength;
        out.maxThreadsPerThreadgroup        = ml.maxThreadsPerThreadgroup;
        out.maxThreadgroupMemoryLength      = ml.maxThreadgroupMemoryLength;
        out.maxThreadgroupMemoryLengthOptIn = ml.maxThreadgroupMemoryLengthOptIn;
        out.maxColorAttachments             = ml.maxColorAttachments;
        out.maxTextureWidth2D               = ml.maxTextureWidth2D;
        out.maxViewports                    = ml.maxViewports;
        NVU32 fl = 0u;
        if (ml.isHeadless)                     fl |= NV_UC_METAL_FLAG_HEADLESS;
        if (ml.supportsBCTextureCompression)   fl |= NV_UC_METAL_FLAG_BC_COMPRESSION;
        if (ml.supports32BitFloatFiltering)    fl |= NV_UC_METAL_FLAG_FP32_FILTER;
        if (ml.supportsNonUniformThreadgroups) fl |= NV_UC_METAL_FLAG_NON_UNIFORM_TG;
        if (ml.supportsRaytracing)             fl |= NV_UC_METAL_FLAG_RAYTRACING;
        if (ml.supportsFunctionPointers)       fl |= NV_UC_METAL_FLAG_FUNCTION_POINTERS;
        out.featureFlags = fl;
        *static_cast<NVGa107UcMetalLimitsOut *>(outBuf) = out;
        return NV_GA107_UC_OK;
    }

    case NV_GA107_UC_SEL_SET_TSG_QOS: {
        if (inGc6) return NV_GA107_UC_ERR_RUNTIME;
        const auto *in = static_cast<const NVGa107UcSetTsgQosIn *>(inBuf);
        if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (in->engine > 2u || in->qosProfile > NV_TSG_QOS_INTERACTIVE_UI)
            return NV_GA107_UC_ERR_ARGUMENT;
        if (in->qosProfile == NV_TSG_QOS_INTERACTIVE_UI && !b.callerMayWrite)
            return NV_GA107_UC_ERR_DISABLED;
        if (!b.rmIo || !b.rmTiming || !b.rmBudget || !b.shared || !b.workspace)
            return NV_GA107_UC_ERR_ARGUMENT;
        const NVU32 hTsg = (in->engine == 0u) ? rt->ceChannel.hCopyTsg
                         : (in->engine == 1u) ? rt->computeChannel.hComputeTsg
                         : (v2Ctx->full.ext.gr3dChannel ? v2Ctx->full.ext.gr3dChannel->h3dTsg : 0u);
        if (!hTsg) return NV_GA107_UC_ERR_RUNTIME;
        return (nvGa107ApplyTsgQosProfile610(
                    &rt->session, rt->core.hClient, hTsg,
                    static_cast<NVGa107TsgQosProfile610>(in->qosProfile),
                    b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace) == NV_GSP_RM610_OK)
            ? NV_GA107_UC_OK : NV_GA107_UC_ERR_RUNTIME;
    }

    case NV_GA107_UC_SEL_FLUSH_L2_CACHE: {
        if (inGc6) return NV_GA107_UC_ERR_RUNTIME;
        const auto *in = static_cast<const NVGa107UcFlushL2In *>(inBuf);
        if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (in->aperture > NV_GA107_FB_FLUSH_APERTURE_PEER ||
            !in->actionFlags || (in->actionFlags & ~NV_UC_FLUSH_ACT_VALID_MASK) != 0u ||
            !b.rmIo || !b.rmTiming || !b.rmBudget || !b.shared || !b.workspace || !v2Ctx->flushWs)
            return NV_GA107_UC_ERR_ARGUMENT;
        return (nvGa107FbFlushGpuCacheFull610(
                    &rt->session, &rt->core, in->aperture,
                    (in->actionFlags & NV_UC_FLUSH_ACT_WRITE_BACK) != 0u,
                    (in->actionFlags & NV_UC_FLUSH_ACT_INVALIDATE) != 0u,
                    (in->actionFlags & NV_UC_FLUSH_ACT_FB_FLUSH) != 0u,
                    b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity,
                    b.workspace, v2Ctx->flushWs) == NV_GSP_RM610_OK)
            ? NV_GA107_UC_OK : NV_GA107_UC_ERR_RUNTIME;
    }

    case NV_GA107_UC_SEL_PCIE_CONTROL: {
        if (inGc6) return NV_GA107_UC_ERR_RUNTIME;
        const auto *in = static_cast<const NVGa107UcPcieControlIn *>(inBuf);
        if (in->reserved0 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (!in->applyMask || (in->applyMask & ~NV_UC_PCIE_APPLY_VALID_MASK) != 0u ||
            in->enableAspm > 1u || !b.rmIo || !b.rmTiming || !b.rmBudget || !b.shared || !b.workspace)
            return NV_GA107_UC_ERR_ARGUMENT;
        if ((in->applyMask & NV_UC_PCIE_APPLY_SPEED_BIT) &&
            (in->speedCode < NV_GA107_PCIE_SPEED_GEN1_2500 || in->speedCode > NV_GA107_PCIE_SPEED_GEN4_16000))
            return NV_GA107_UC_ERR_ARGUMENT;
        if (in->applyMask & NV_UC_PCIE_APPLY_ASPM_BIT) {
            if (nvGa107BusControlAspm610(&rt->session, &rt->core, in->enableAspm != 0u,
                                         b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace) != NV_GSP_RM610_OK)
                return NV_GA107_UC_ERR_RUNTIME;
        }
        if (in->applyMask & NV_UC_PCIE_APPLY_SPEED_BIT) {
            if (nvGa107BusSetPcieSpeed610(&rt->session, &rt->core, in->speedCode,
                                          b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace) != NV_GSP_RM610_OK)
                return NV_GA107_UC_ERR_RUNTIME;
        }
        return NV_GA107_UC_OK;
    }

    case NV_GA107_UC_SEL_GC6_CONTROL: {
        const auto *in = static_cast<const NVGa107UcGc6ControlIn *>(inBuf);
        if ((in->flags & ~0x3u) != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (in->action > 1u || !v2Ctx->gc6State ||
            !b.rmIo || !b.rmTiming || !b.rmBudget || !b.shared || !b.workspace)
            return NV_GA107_UC_ERR_ARGUMENT;
        const bool isRtd3 = (in->flags & 1u) != 0u;
        const bool cutRail = (in->flags & 2u) != 0u;
        const auto st = (in->action == 1u)
            ? nvGa107Gc6Enter610(&rt->session, &rt->core, v2Ctx->gc6State,
                                 v2Ctx->activeClientCount, v2Ctx->anyClientQuarantined,
                                 in->flavorId, in->stepMask, isRtd3, cutRail,
                                 b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace)
            : nvGa107Gc6Exit610(&rt->session, &rt->core, v2Ctx->gc6State,
                                false, isRtd3,
                                b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace);
        if (st != NV_GSP_RM610_OK)
            return (st == NV_GSP_RM610_ERR_ARGUMENT) ? NV_GA107_UC_ERR_ARGUMENT : NV_GA107_UC_ERR_RUNTIME;

        NVGa107UcGc6ControlOut out = {};
        out.inGc6              = v2Ctx->gc6State->inGc6 ? 1u : 0u;
        out.lastExitWasRtd3Hot = v2Ctx->gc6State->lastExitWasRtd3Hot ? 1u : 0u;
        out.entryCount         = v2Ctx->gc6State->entryCount;
        out.exitCount          = v2Ctx->gc6State->exitCount;
        *static_cast<NVGa107UcGc6ControlOut *>(outBuf) = out;
        return NV_GA107_UC_OK;
    }

    default:
        return NV_GA107_UC_ERR_SELECTOR;
    }
}

#endif // NV_GA107_USER_CLIENT_V2610_HPP
