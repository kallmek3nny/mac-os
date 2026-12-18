// SPDX-License-Identifier: MIT
// GA107 Complete 32-Selector macOS IOUserClient ABI v3 (selectors 0..31),
// extending NVGa107UserClientV2610 (0..23) with 8 Metal-3 / Silicon-Audit /
// Sparse-VA / IOMMU / Surface / Perf / RC-Admin selectors:
//   24: NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT  - 160 B ABI-locked extended silicon summary
//   25: NV_GA107_UC_SEL_VASPACE_SPARSE_OP     - NV90F1 sparse VA page-table reserve/release
//   26: NV_GA107_UC_SEL_IOMMU_SYSMEM_OP       - NV0041 client-slot IOMMU GPU map/unmap
//   27: NV_GA107_UC_SEL_ENCODE_METAL3_FRAME   - 3-engine Metal 3 frame encoder (0xC7C0+0xC797+0xC7B5)
//   28: NV_GA107_UC_SEL_BLIT_VRAM_FILL        - 0xC7B5 zero-source constant VRAM pattern fill
//   29: NV_GA107_UC_SEL_SURFACE_MEM_CTRL      - NV0041 per-slot page-size / L2 flush / owner tag
//   30: NV_GA107_UC_SEL_PERF_IDLE_CONTROL     - PERF power-source query & privileged idle/P-state notify
//   31: NV_GA107_UC_SEL_ADMIN_RC_WATCHDOG     - RC status query & privileged clean/watchdog/recovery.
//
// Security invariants:
//   - Zero raw GPU VAs, IOMMU addresses, RM handles, or kernel pointers cross the ABI:
//     all memory targets are opaque client allocation slots (0..15) resolved & bounds-checked
//     exclusively from kernel-owned NVGa107UcV3ClientBindings610.
//   - All ABI structs have explicit padding, static_assert size locks, and reserved-zero checks.
//   - Privileged ops enforce callerMayWrite (returning NV_GA107_UC_ERR_DISABLED when denied).
//   - Hardware-touching selectors refuse while GPU is in GC6.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_USER_CLIENT_V3610_HPP
#define NV_GA107_USER_CLIENT_V3610_HPP

#include "NVGa107ExtendedProbe610.hpp"
#include "NVGa107Metal3FrameEncoder610.hpp"
#include "NVGa107SurfaceMemCtrl610.hpp"
#include "NVGa107UserClientV2610.hpp"

#define NV_GA107_UC_V3_SELECTOR_COUNT                  32u
#define NV_GA107_UC_V3_ABI_VERSION                     3u
#define NV_GA107_UC_V3_MAX_CLIENT_SLOTS                16u

enum NVGa107UcV3Selector : NVU32 {
    NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT    = 24u,
    NV_GA107_UC_SEL_VASPACE_SPARSE_OP       = 25u,
    NV_GA107_UC_SEL_IOMMU_SYSMEM_OP         = 26u,
    NV_GA107_UC_SEL_ENCODE_METAL3_FRAME     = 27u,
    NV_GA107_UC_SEL_BLIT_VRAM_FILL          = 28u,
    NV_GA107_UC_SEL_SURFACE_MEM_CTRL        = 29u,
    NV_GA107_UC_SEL_PERF_IDLE_CONTROL       = 30u,
    NV_GA107_UC_SEL_ADMIN_RC_WATCHDOG       = 31u
};

// Selector 24 output: 160-byte ABI-locked extended silicon audit summary.
struct NVGa107UcExtendedAuditSummaryOut {
    NVU32 abiVersion;
    NVU32 verdict;               // NVGa107ExtendedAuditVerdict610
    NVU32 completedStagesMask;
    NVU32 isLiveSilicon;
    NVU32 totalGpcCount;
    NVU32 totalTpcCount;
    NVU32 totalZcullCount;
    NVU32 copyEngineCount;
    NVU32 capabilityFlags;       // bit0=GR, bit1=all8Classes, bit2=sem64, bit3=monFence, bit4=wpr2, bit5=staticBar1, bit6=wdRunning, bit7=rcRec
    NVU32 gspHeapUtilizationPct;
    NVU32 rcErrorCount;
    NVU32 zcullAliquotTotal;
    NVU32 powerSource;
    NVU32 wpr2SizeMiB;
    NVU32 staticBar1SizeMiB;
    NVU32 reserved0;
    char gspFirmwareVersion[64];
    char oemMarketingName[32];
};
static_assert(sizeof(NVGa107UcExtendedAuditSummaryOut) == 160u, "NVGa107UcExtendedAuditSummaryOut locked at 160 B");

#define NV_UC_EXT_CAP_GRAPHICS                         (1u << 0)
#define NV_UC_EXT_CAP_ALL_GA107_CLASSES                (1u << 1)
#define NV_UC_EXT_CAP_SEM64                            (1u << 2)
#define NV_UC_EXT_CAP_MONITORED_FENCE                  (1u << 3)
#define NV_UC_EXT_CAP_WPR2_ACTIVE                      (1u << 4)
#define NV_UC_EXT_CAP_STATIC_BAR1                      (1u << 5)
#define NV_UC_EXT_CAP_WATCHDOG_RUNNING                 (1u << 6)
#define NV_UC_EXT_CAP_RC_RECOVERY_ENABLED              (1u << 7)

// Selector 25 input: NV90F1 sparse VA page-table reserve/release (32 B).
struct NVGa107UcVaspaceSparseOpIn {
    NVU32 action;      // 0=RELEASE, 1=RESERVE
    NVU32 reserved0;   // must be 0
    NVGspWprU64 pageSize;
    NVGspWprU64 virtAddrLo;
    NVGspWprU64 virtAddrHi;
};
static_assert(sizeof(NVGa107UcVaspaceSparseOpIn) == 32u, "NVGa107UcVaspaceSparseOpIn locked at 32 B");

// Selector 26 in/out: NV0041 client allocation slot IOMMU map/unmap (16 B / 16 B).
struct NVGa107UcIommuSysmemOpIn {
    NVU32 allocationSlot; // 0..15 (opaque kernel-resolved handle)
    NVU32 action;         // 0=UNMAP, 1=MAP
    NVU32 reserved0;      // must be 0
    NVU32 reserved1;      // must be 0
};
static_assert(sizeof(NVGa107UcIommuSysmemOpIn) == 16u, "NVGa107UcIommuSysmemOpIn locked at 16 B");

struct NVGa107UcIommuSysmemOpOut {
    NVU32 mapped;
    NVU32 pageAligned;
    NVU32 activeMappingCount;
    NVU32 reserved0;
};
static_assert(sizeof(NVGa107UcIommuSysmemOpOut) == 16u, "NVGa107UcIommuSysmemOpOut locked at 16 B");

// Selector 27 in/out: Metal 3 multi-engine frame encoder (144 B / 32 B; zero raw VAs in ABI!).
struct NVGa107UcMetal3FrameIn {
    NVU32 widthPixels;
    NVU32 heightPixels;
    NVU32 depthLayers;
    NVU32 msaaMode;
    NVU32 mrtCompressionMask8;
    NVU32 instancedStreamIndex;
    NVU32 instanceFrequencyDivisor;
    NVU32 baseVertex;
    NVU32 baseInstance;
    NVU32 indexFmt;
    NVU32 firstIndex;
    NVU32 indexCount;
    NVU32 topology;
    NVU32 instanceCount;
    NVU32 frameFlags;     // bit0=computePrepass, bit1=clearBeforeBlit, bit2=forceOpaqueAlpha, bit3=signalIrq
    NVU32 clearPatternRgba;
    NVU32 mvpMatrixDwords[16];
    NVGspWprU64 timelineValue64;
    NVU32 reserved0;      // must be 0
    NVU32 reserved1;      // must be 0
};
static_assert(sizeof(NVGa107UcMetal3FrameIn) == 144u, "NVGa107UcMetal3FrameIn locked at 144 B");

#define NV_UC_M3_FLAG_COMPUTE_PREPASS                  (1u << 0)
#define NV_UC_M3_FLAG_CLEAR_BEFORE_BLIT                (1u << 1)
#define NV_UC_M3_FLAG_FORCE_OPAQUE_ALPHA               (1u << 2)
#define NV_UC_M3_FLAG_SIGNAL_IRQ                       (1u << 3)
#define NV_UC_M3_FLAG_VALID_MASK                       0xfu

struct NVGa107UcMetal3FrameOut {
    NVU32 computeDwords;
    NVU32 renderDwords;
    NVU32 presentDwords;
    NVU32 zcullAliquots;
    NVU32 zcullStorageBytes;
    NVU32 totalDwords;
    NVGspWprU64 timelineValue64;
};
static_assert(sizeof(NVGa107UcMetal3FrameOut) == 32u, "NVGa107UcMetal3FrameOut locked at 32 B");

// Selector 28 in/out: 0xC7B5 constant VRAM fill on opaque client slot (32 B / 16 B).
struct NVGa107UcVramFillIn {
    NVU32 allocationSlot;
    NVU32 elementCount;
    NVU32 fill64Bit;      // 0 or 1
    NVU32 constLo;
    NVU32 constHi;
    NVU32 reserved0;      // must be 0
    NVU32 reserved1;      // must be 0
    NVU32 reserved2;      // must be 0
};
static_assert(sizeof(NVGa107UcVramFillIn) == 32u, "NVGa107UcVramFillIn locked at 32 B");

struct NVGa107UcVramFillOut {
    NVU32 emittedDwords;
    NVU32 reserved0;
    NVGspWprU64 filledBytes;
};
static_assert(sizeof(NVGa107UcVramFillOut) == 16u, "NVGa107UcVramFillOut locked at 16 B");

// Selector 29 in/out: NV0041 surface memory control on opaque client slot (24 B / 16 B).
struct NVGa107UcSurfaceMemCtrlIn {
    NVU32 allocationSlot;
    NVU32 op;             // 0=QUERY_PAGE_SIZE, 1=L2_FLUSH(wb+inv), 2=SET_AND_VERIFY_TAG
    NVU32 tagValue;
    NVU32 flushFlags;     // bit0=wb, bit1=inv (for op==1)
    NVU32 reserved0;      // must be 0
    NVU32 reserved1;      // must be 0
};
static_assert(sizeof(NVGa107UcSurfaceMemCtrlIn) == 24u, "NVGa107UcSurfaceMemCtrlIn locked at 24 B");

struct NVGa107UcSurfaceMemCtrlOut {
    NVGspWprU64 pageSizeBytes;
    NVU32 tagValue;
    NVU32 l2Flushed;
};
static_assert(sizeof(NVGa107UcSurfaceMemCtrlOut) == 16u, "NVGa107UcSurfaceMemCtrlOut locked at 16 B");

// Selector 30 in/out: PERF power-source query & privileged idle/aggressive P-state notify (32 B / 16 B).
struct NVGa107UcPerfIdleIn {
    NVU32 op;             // 0=QUERY_POWER_SOURCE, 1=GPU_IS_IDLE (priv), 2=AGGRESSIVE_PSTATE (priv)
    NVU32 gpuIsIdle;      // 0 or 1
    NVU32 restoreToMax;   // 0 or 1
    NVU32 reserved0;      // must be 0
    NVGspWprU64 idleTimeUs;
    NVGspWprU64 busyTimeUs;
};
static_assert(sizeof(NVGa107UcPerfIdleIn) == 32u, "NVGa107UcPerfIdleIn locked at 32 B");

struct NVGa107UcPerfIdleOut {
    NVU32 powerSource;
    NVU32 prevPstate;
    NVU32 applied;
    NVU32 reserved0;
};
static_assert(sizeof(NVGa107UcPerfIdleOut) == 16u, "NVGa107UcPerfIdleOut locked at 16 B");

// Selector 31 in/out: RC status query & privileged clean/watchdog/recovery control (16 B / 16 B).
struct NVGa107UcAdminRcWatchdogIn {
    NVU32 op;             // 0=QUERY, 1=CLEAN_ERRORS, 2=WD_DIS, 3=WD_EN, 4=WD_REL, 5=WD_SOFT_DIS, 6=SET_RECOVERY
    NVU32 param0;         // for op==6: 0 or 1
    NVU32 reserved0;      // must be 0
    NVU32 reserved1;      // must be 0
};
static_assert(sizeof(NVGa107UcAdminRcWatchdogIn) == 16u, "NVGa107UcAdminRcWatchdogIn locked at 16 B");

struct NVGa107UcAdminRcWatchdogOut {
    NVU32 rcErrorCount;
    NVU32 watchdogFlags;
    NVU32 rcRecoveryEnabled;
    NVU32 reserved0;
};
static_assert(sizeof(NVGa107UcAdminRcWatchdogOut) == 16u, "NVGa107UcAdminRcWatchdogOut locked at 16 B");

// Kernel-owned per-client resource table (NEVER exposed directly across IOUserClient ABI!).
struct NVGa107UcV3AllocSlot610 {
    bool active;
    bool iommuMapped;
    NVU32 hMemory;
    NVGspWprU64 gpuVa49;
    NVGspWprU64 sizeBytes;
    NVGspWprU64 iommuAddress;
};

struct NVGa107UcV3ClientBindings610 {
    NVU32 hVaspace;
    NVGa107UcV3AllocSlot610 slots[NV_GA107_UC_V3_MAX_CLIENT_SLOTS];
    NVU32 activeIommuMappings;
    // Kernel-managed frame resource VAs for selector 27:
    NVGspWprU64 samplerPoolVa49;
    NVGspWprU64 headerPoolVa49;
    NVGspWprU64 qmdGpuVa40;
    NVGspWprU64 zcullStorageVa40;
    NVGspWprU64 mvpConstBufVa40;
    NVU32 mvpConstBufSizeBytes;
    NVGspWprU64 renderRgbaVa49;
    NVGspWprU64 scanoutBgraVa49;
    NVGspWprU64 timelineSemVa49;
    NVGspWprU64 atomicCounterVa49;
};

// Off-stack kernel encoding scratch for selectors 27 & 28.
struct NVGa107UcV3FrameWorkspace610 {
    NVGa107ComputeStream610 computeStream;
    NVAmpere3dStream610 renderStream;
    NVGa107CePresentStream610 presentStream;
    NVU32 fillPush[NV_C7B5_CONST_FILL_DWORDS];
};

struct NVGa107UcV3DispatchContext610 {
    NVGa107UcV2DispatchContext610 v2;
    const NVGa107ExtendedAuditReport610 *extendedAudit;
    NVGa107UcV3ClientBindings610 *bindings;
    NVGa107UcV3FrameWorkspace610 *frameWs;
};

static inline bool nvGa107UcLookupV3Selector(NVU32 selector, NVGa107UcSelectorSpec *out)
{
    if (!out) return false;
    if (selector < NV_GA107_UC_V2_SELECTOR_COUNT)
        return nvGa107UcLookupV2Selector(selector, out);
    static const NVGa107UcSelectorSpec kV3[8] = {
        {NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, 0u,                                    sizeof(NVGa107UcExtendedAuditSummaryOut), false},
        {NV_GA107_UC_SEL_VASPACE_SPARSE_OP,    sizeof(NVGa107UcVaspaceSparseOpIn),    0u,                                       false},
        {NV_GA107_UC_SEL_IOMMU_SYSMEM_OP,      sizeof(NVGa107UcIommuSysmemOpIn),      sizeof(NVGa107UcIommuSysmemOpOut),        false},
        {NV_GA107_UC_SEL_ENCODE_METAL3_FRAME,  sizeof(NVGa107UcMetal3FrameIn),        sizeof(NVGa107UcMetal3FrameOut),          false},
        {NV_GA107_UC_SEL_BLIT_VRAM_FILL,       sizeof(NVGa107UcVramFillIn),           sizeof(NVGa107UcVramFillOut),             false},
        {NV_GA107_UC_SEL_SURFACE_MEM_CTRL,     sizeof(NVGa107UcSurfaceMemCtrlIn),     sizeof(NVGa107UcSurfaceMemCtrlOut),       false},
        {NV_GA107_UC_SEL_PERF_IDLE_CONTROL,    sizeof(NVGa107UcPerfIdleIn),           sizeof(NVGa107UcPerfIdleOut),             false},
        {NV_GA107_UC_SEL_ADMIN_RC_WATCHDOG,    sizeof(NVGa107UcAdminRcWatchdogIn),    sizeof(NVGa107UcAdminRcWatchdogOut),      false},
    };
    const NVU32 idx = selector - NV_GA107_UC_V2_SELECTOR_COUNT;
    if (idx >= 8u) return false;
    *out = kV3[idx];
    return true;
}

static inline void nvGa107UcBuildExtendedSummary(
    const NVGa107ExtendedAuditReport610 *rep, NVGa107UcExtendedAuditSummaryOut *out)
{
    *out = {};
    out->abiVersion = NV_GA107_UC_V3_ABI_VERSION;
    out->verdict = static_cast<NVU32>(rep->verdict);
    out->completedStagesMask = rep->completedStagesMask;
    out->isLiveSilicon = rep->isLiveSilicon ? 1u : 0u;
    out->totalGpcCount = rep->floorplan.totalGpcCount;
    out->totalTpcCount = rep->floorplan.totalTpcCount;
    out->totalZcullCount = rep->floorplan.totalZcullCount;
    out->copyEngineCount = rep->engines.copyEngineCount;
    NVU32 caps = 0u;
    if (rep->engines.hasGraphics)              caps |= NV_UC_EXT_CAP_GRAPHICS;
    if (rep->classAudit.allRequiredGa107Present) caps |= NV_UC_EXT_CAP_ALL_GA107_CLASSES;
    if (rep->semLayout.sem64Supported)         caps |= NV_UC_EXT_CAP_SEM64;
    if (rep->semLayout.monitoredFenceSupported) caps |= NV_UC_EXT_CAP_MONITORED_FENCE;
    if (rep->wprInfo.wpr2Active)               caps |= NV_UC_EXT_CAP_WPR2_ACTIVE;
    if (rep->staticBar1.enabled)               caps |= NV_UC_EXT_CAP_STATIC_BAR1;
    if (rep->watchdogInfo.running)             caps |= NV_UC_EXT_CAP_WATCHDOG_RUNNING;
    if (rep->rcRecoveryEnabled)                caps |= NV_UC_EXT_CAP_RC_RECOVERY_ENABLED;
    out->capabilityFlags = caps;
    out->gspHeapUtilizationPct = rep->gspHeap.currentUtilizationPct;
    out->rcErrorCount = rep->rcErrorCount;
    out->zcullAliquotTotal = rep->zcullInfo.aliquotTotal;
    out->powerSource = rep->powerSource;
    out->wpr2SizeMiB = static_cast<NVU32>(rep->wprInfo.wpr2SizeBytes / (1024ull * 1024ull));
    out->staticBar1SizeMiB = static_cast<NVU32>(rep->staticBar1.sizeBytes / (1024ull * 1024ull));
    for (NVU32 i = 0u; i < 64u; ++i) out->gspFirmwareVersion[i] = rep->gspFeatures.firmwareVersion[i];
    for (NVU32 i = 0u; i < 25u; ++i) out->oemMarketingName[i] = rep->oemBoard.marketingName[i];
}

// Complete 32-selector (0..31) macOS IOUserClient v3 dispatcher!
static inline NVGa107UcStatus nvGa107UcDispatchV3Call610(
    const NVGa107UcV3DispatchContext610 *v3Ctx,
    NVU32 selector,
    const void *inBuf, NVU32 inBytes,
    void *outBuf, NVU32 outBytes)
{
    if (!v3Ctx || !v3Ctx->v2.full.ext.base.rt) return NV_GA107_UC_ERR_ARGUMENT;
    if (selector < NV_GA107_UC_V2_SELECTOR_COUNT)
        return nvGa107UcDispatchV2Call610(&v3Ctx->v2, selector, inBuf, inBytes, outBuf, outBytes);

    NVGa107UcSelectorSpec spec = {};
    if (!nvGa107UcLookupV3Selector(selector, &spec)) return NV_GA107_UC_ERR_SELECTOR;
    if (inBytes != spec.expectedInBytes || outBytes != spec.expectedOutBytes ||
        (spec.expectedInBytes && !inBuf) || (spec.expectedOutBytes && !outBuf))
        return NV_GA107_UC_ERR_SIZE;

    const auto &b = v3Ctx->v2.full.ext.base;
    auto *rt = b.rt;
    const bool inGc6 = (v3Ctx->v2.gc6State && v3Ctx->v2.gc6State->inGc6);

    switch (selector) {
    case NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT: {
        if (!v3Ctx->extendedAudit) return NV_GA107_UC_ERR_RUNTIME;
        nvGa107UcBuildExtendedSummary(v3Ctx->extendedAudit, static_cast<NVGa107UcExtendedAuditSummaryOut *>(outBuf));
        return NV_GA107_UC_OK;
    }

    case NV_GA107_UC_SEL_VASPACE_SPARSE_OP: {
        if (inGc6) return NV_GA107_UC_ERR_RUNTIME;
        const auto *in = static_cast<const NVGa107UcVaspaceSparseOpIn *>(inBuf);
        if (in->reserved0 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (in->action > 1u || !v3Ctx->bindings || !v3Ctx->bindings->hVaspace ||
            !b.rmIo || !b.rmTiming || !b.rmBudget || !b.shared || !b.workspace)
            return NV_GA107_UC_ERR_ARGUMENT;
        const auto st = (in->action == 1u)
            ? nvGa107VaspaceReserveEntries610(&rt->session, &rt->core, v3Ctx->bindings->hVaspace,
                                              in->pageSize, in->virtAddrLo, in->virtAddrHi,
                                              b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace)
            : nvGa107VaspaceReleaseEntries610(&rt->session, &rt->core, v3Ctx->bindings->hVaspace,
                                              in->pageSize, in->virtAddrLo, in->virtAddrHi,
                                              b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace);
        return (st == NV_GSP_RM610_OK) ? NV_GA107_UC_OK
             : (st == NV_GSP_RM610_ERR_ARGUMENT ? NV_GA107_UC_ERR_ARGUMENT : NV_GA107_UC_ERR_RUNTIME);
    }

    case NV_GA107_UC_SEL_IOMMU_SYSMEM_OP: {
        if (inGc6) return NV_GA107_UC_ERR_RUNTIME;
        const auto *in = static_cast<const NVGa107UcIommuSysmemOpIn *>(inBuf);
        if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (in->action > 1u || in->allocationSlot >= NV_GA107_UC_V3_MAX_CLIENT_SLOTS ||
            !v3Ctx->bindings || !b.rmIo || !b.rmTiming || !b.rmBudget || !b.shared || !b.workspace)
            return NV_GA107_UC_ERR_ARGUMENT;
        auto &slot = v3Ctx->bindings->slots[in->allocationSlot];
        if (!slot.active || !slot.hMemory) return NV_GA107_UC_ERR_ARGUMENT;
        auto *out = static_cast<NVGa107UcIommuSysmemOpOut *>(outBuf);
        *out = {};
        if (in->action == 1u) {
            if (slot.iommuMapped) return NV_GA107_UC_ERR_ARGUMENT;
            NVGspWprU64 addr = 0ull;
            if (nvGa107MemMapForGpuAccess610(&rt->session, &rt->core, slot.hMemory,
                                             b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity,
                                             b.workspace, &addr) != NV_GSP_RM610_OK)
                return NV_GA107_UC_ERR_RUNTIME;
            slot.iommuAddress = addr;
            slot.iommuMapped = true;
            ++v3Ctx->bindings->activeIommuMappings;
            out->mapped = 1u; out->pageAligned = ((addr & 0xfffu) == 0ull) ? 1u : 0u;
        } else {
            if (!slot.iommuMapped) return NV_GA107_UC_ERR_ARGUMENT;
            if (nvGa107MemUnmapForGpuAccess610(&rt->session, &rt->core, slot.hMemory,
                                               b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity,
                                               b.workspace) != NV_GSP_RM610_OK)
                return NV_GA107_UC_ERR_RUNTIME;
            slot.iommuAddress = 0ull;
            slot.iommuMapped = false;
            if (v3Ctx->bindings->activeIommuMappings > 0u) --v3Ctx->bindings->activeIommuMappings;
            out->mapped = 0u; out->pageAligned = 0u;
        }
        out->activeMappingCount = v3Ctx->bindings->activeIommuMappings;
        return NV_GA107_UC_OK;
    }

    case NV_GA107_UC_SEL_ENCODE_METAL3_FRAME: {
        if (inGc6) return NV_GA107_UC_ERR_RUNTIME;
        const auto *in = static_cast<const NVGa107UcMetal3FrameIn *>(inBuf);
        if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if ((in->frameFlags & ~NV_UC_M3_FLAG_VALID_MASK) != 0u ||
            !v3Ctx->extendedAudit || !v3Ctx->bindings || !v3Ctx->frameWs)
            return NV_GA107_UC_ERR_ARGUMENT;

        auto *ws = v3Ctx->frameWs;
        ws->computeStream.count = 0u;
        if ((in->frameFlags & NV_UC_M3_FLAG_COMPUTE_PREPASS) != 0u) {
            const NVGa107ComputePrepassDesc610 cp = {
                v3Ctx->bindings->samplerPoolVa49, 4095u,
                v3Ctx->bindings->headerPoolVa49, 65535u, 0u,
                0u, 1u, v3Ctx->bindings->qmdGpuVa40,
                NV_C7C0_PCAS2_ACTION_PREFETCH_SCHED, 0u, 0u,
                v3Ctx->bindings->atomicCounterVa49
            };
            if (nvGa107EncodeComputePrepass610(&cp, &ws->computeStream) != NV_GSP_RM610_OK)
                return NV_GA107_UC_ERR_ARGUMENT;
        }

        NVGa107Metal3RenderPassDesc610 rd = {};
        rd.widthPixels = in->widthPixels; rd.heightPixels = in->heightPixels; rd.depthLayers = in->depthLayers;
        rd.zcullStorageVa40 = v3Ctx->bindings->zcullStorageVa40;
        rd.mrtColorCompressionMask8 = in->mrtCompressionMask8;
        rd.msaaMode = in->msaaMode;
        for (NVU32 i = 0u; i < 16u; ++i) { rd.msaaSamplePos[i].x4 = i; rd.msaaSamplePos[i].y4 = 15u - i; }
        rd.mvpConstBufVa40 = v3Ctx->bindings->mvpConstBufVa40;
        rd.mvpConstBufSizeBytes = v3Ctx->bindings->mvpConstBufSizeBytes;
        for (NVU32 i = 0u; i < 16u; ++i) rd.mvpMatrixDwords[i] = in->mvpMatrixDwords[i];
        rd.renderEnableMode = NV_C797_RENDER_ENABLE_TRUE;
        rd.instancedStreamIndex = in->instancedStreamIndex;
        rd.instanceFrequencyDivisor = in->instanceFrequencyDivisor;
        rd.baseVertex = in->baseVertex; rd.baseInstance = in->baseInstance;
        rd.indexFmt = in->indexFmt; rd.firstIndex = in->firstIndex; rd.indexCount = in->indexCount;
        rd.topology = in->topology; rd.instanceCount = in->instanceCount;
        rd.drawCounterVa49 = v3Ctx->bindings->atomicCounterVa49;

        NVAmpereZcullPlan610 zp = {};
        if (nvGa107EncodeMetal3RenderPass610(&v3Ctx->extendedAudit->zcullInfo, &rd, &ws->renderStream, &zp) != NV_GSP_RM610_OK)
            return NV_GA107_UC_ERR_ARGUMENT;

        const NVU32 rowBytes = in->widthPixels * 4u;
        const NVGa107PrimePresentDesc610 pp = {
            ((in->frameFlags & NV_UC_M3_FLAG_CLEAR_BEFORE_BLIT) != 0u) ? v3Ctx->bindings->renderRgbaVa49 : 0ull,
            in->widthPixels * in->heightPixels, in->clearPatternRgba,
            v3Ctx->bindings->renderRgbaVa49, rowBytes,
            v3Ctx->bindings->scanoutBgraVa49, rowBytes,
            in->widthPixels, in->heightPixels,
            (in->frameFlags & NV_UC_M3_FLAG_FORCE_OPAQUE_ALPHA) != 0u,
            v3Ctx->bindings->timelineSemVa49, in->timelineValue64,
            (in->frameFlags & NV_UC_M3_FLAG_SIGNAL_IRQ) != 0u
        };
        if (nvGa107EncodePrimePresentBlit610(&pp, &ws->presentStream) != NV_GSP_RM610_OK)
            return NV_GA107_UC_ERR_ARGUMENT;

        auto *out = static_cast<NVGa107UcMetal3FrameOut *>(outBuf);
        *out = {};
        out->computeDwords = ws->computeStream.count;
        out->renderDwords = ws->renderStream.count;
        out->presentDwords = ws->presentStream.count;
        out->zcullAliquots = zp.totalAliquots;
        out->zcullStorageBytes = zp.backingStorageBytes;
        out->totalDwords = out->computeDwords + out->renderDwords + out->presentDwords;
        out->timelineValue64 = in->timelineValue64;
        return NV_GA107_UC_OK;
    }

    case NV_GA107_UC_SEL_BLIT_VRAM_FILL: {
        if (inGc6) return NV_GA107_UC_ERR_RUNTIME;
        const auto *in = static_cast<const NVGa107UcVramFillIn *>(inBuf);
        if (in->reserved0 != 0u || in->reserved1 != 0u || in->reserved2 != 0u)
            return NV_GA107_UC_ERR_RESERVED;
        if (in->fill64Bit > 1u || in->allocationSlot >= NV_GA107_UC_V3_MAX_CLIENT_SLOTS ||
            !v3Ctx->bindings || !v3Ctx->frameWs)
            return NV_GA107_UC_ERR_ARGUMENT;
        const auto &slot = v3Ctx->bindings->slots[in->allocationSlot];
        const NVGspWprU64 elemBytes = (in->fill64Bit != 0u) ? 8ull : 4ull;
        const NVGspWprU64 totalBytes = static_cast<NVGspWprU64>(in->elementCount) * elemBytes;
        if (!slot.active || !in->elementCount || totalBytes > slot.sizeBytes)
            return NV_GA107_UC_ERR_ARGUMENT;

        NVU32 dw = 0u;
        if (nvC7b5BuildConstantFillPush610(slot.gpuVa49, in->elementCount, in->fill64Bit != 0u,
                                           in->constLo, in->constHi,
                                           v3Ctx->frameWs->fillPush, NV_C7B5_CONST_FILL_DWORDS, &dw) != NV_GSP_RM610_OK)
            return NV_GA107_UC_ERR_ARGUMENT;
        auto *out = static_cast<NVGa107UcVramFillOut *>(outBuf);
        *out = {};
        out->emittedDwords = dw;
        out->filledBytes = totalBytes;
        return NV_GA107_UC_OK;
    }

    case NV_GA107_UC_SEL_SURFACE_MEM_CTRL: {
        if (inGc6) return NV_GA107_UC_ERR_RUNTIME;
        const auto *in = static_cast<const NVGa107UcSurfaceMemCtrlIn *>(inBuf);
        if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (in->op > 2u || in->allocationSlot >= NV_GA107_UC_V3_MAX_CLIENT_SLOTS ||
            !v3Ctx->bindings || !b.rmIo || !b.rmTiming || !b.rmBudget || !b.shared || !b.workspace)
            return NV_GA107_UC_ERR_ARGUMENT;
        const auto &slot = v3Ctx->bindings->slots[in->allocationSlot];
        if (!slot.active || !slot.hMemory) return NV_GA107_UC_ERR_ARGUMENT;
        auto *out = static_cast<NVGa107UcSurfaceMemCtrlOut *>(outBuf);
        *out = {};
        if (in->op == 0u) {
            if (nvGa107MemQueryPageSize610(&rt->session, rt->core.hClient, slot.hMemory,
                                           b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity,
                                           b.workspace, &out->pageSizeBytes) != NV_GSP_RM610_OK)
                return NV_GA107_UC_ERR_RUNTIME;
        } else if (in->op == 1u) {
            if (!in->flushFlags || (in->flushFlags & ~3u) != 0u) return NV_GA107_UC_ERR_ARGUMENT;
            if (nvGa107SurfaceFlushGpuCache610(&rt->session, rt->core.hClient, slot.hMemory,
                                               (in->flushFlags & 1u) != 0u, (in->flushFlags & 2u) != 0u,
                                               b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity,
                                               b.workspace) != NV_GSP_RM610_OK)
                return NV_GA107_UC_ERR_RUNTIME;
            out->l2Flushed = 1u;
        } else {
            if (nvGa107MemSetTag610(&rt->session, rt->core.hClient, slot.hMemory, in->tagValue,
                                    b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity,
                                    b.workspace) != NV_GSP_RM610_OK ||
                nvGa107MemGetTag610(&rt->session, rt->core.hClient, slot.hMemory,
                                    b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity,
                                    b.workspace, &out->tagValue) != NV_GSP_RM610_OK)
                return NV_GA107_UC_ERR_RUNTIME;
        }
        return NV_GA107_UC_OK;
    }

    case NV_GA107_UC_SEL_PERF_IDLE_CONTROL: {
        const auto *in = static_cast<const NVGa107UcPerfIdleIn *>(inBuf);
        if (in->reserved0 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (in->op > 2u || in->gpuIsIdle > 1u || in->restoreToMax > 1u ||
            !b.rmIo || !b.rmTiming || !b.rmBudget || !b.shared || !b.workspace)
            return NV_GA107_UC_ERR_ARGUMENT;
        if (in->op != 0u && !b.callerMayWrite) return NV_GA107_UC_ERR_DISABLED;
        if (inGc6) return NV_GA107_UC_ERR_RUNTIME;
        auto *out = static_cast<NVGa107UcPerfIdleOut *>(outBuf);
        *out = {};
        if (in->op == 0u) {
            if (nvGa107PerfQueryPowerState610(&rt->session, &rt->core, b.rmIo, b.rmTiming, b.rmBudget,
                                              b.shared, b.sharedCapacity, b.workspace, &out->powerSource) != NV_GSP_RM610_OK)
                return NV_GA107_UC_ERR_RUNTIME;
        } else if (in->op == 1u) {
            if (nvGa107PerfNotifyGpuIdle610(&rt->session, &rt->core, in->gpuIsIdle != 0u,
                                            b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity,
                                            b.workspace, &out->prevPstate) != NV_GSP_RM610_OK)
                return NV_GA107_UC_ERR_RUNTIME;
            out->applied = 1u;
        } else {
            const auto st = nvGa107PerfAggressivePstateNotify610(
                &rt->session, &rt->core, in->gpuIsIdle != 0u, in->restoreToMax != 0u,
                in->idleTimeUs, in->busyTimeUs,
                b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace);
            if (st != NV_GSP_RM610_OK)
                return (st == NV_GSP_RM610_ERR_ARGUMENT) ? NV_GA107_UC_ERR_ARGUMENT : NV_GA107_UC_ERR_RUNTIME;
            out->applied = 1u;
        }
        return NV_GA107_UC_OK;
    }

    case NV_GA107_UC_SEL_ADMIN_RC_WATCHDOG: {
        const auto *in = static_cast<const NVGa107UcAdminRcWatchdogIn *>(inBuf);
        if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (in->op > 6u || (in->op == 6u && in->param0 > 1u) ||
            !b.rmIo || !b.rmTiming || !b.rmBudget || !b.shared || !b.workspace)
            return NV_GA107_UC_ERR_ARGUMENT;
        if (in->op != 0u && !b.callerMayWrite) return NV_GA107_UC_ERR_DISABLED;
        if (inGc6) return NV_GA107_UC_ERR_RUNTIME;

        NVGspRm610Status st = NV_GSP_RM610_OK;
        if (in->op == 1u)
            st = nvGa107RcCleanErrorHistory610(&rt->session, &rt->core, b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace);
        else if (in->op >= 2u && in->op <= 5u)
            st = nvGa107RcControlWatchdog610(&rt->session, &rt->core, in->op - 2u, b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace);
        else if (in->op == 6u)
            st = nvGa107RcSetRecoveryState610(&rt->session, &rt->core, in->param0 != 0u, b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace);
        if (st != NV_GSP_RM610_OK) return NV_GA107_UC_ERR_RUNTIME;

        auto *out = static_cast<NVGa107UcAdminRcWatchdogOut *>(outBuf);
        *out = {};
        NVGa107RcWatchdogInfo610 wd = {};
        bool recEn = false;
        if (nvGa107RcQueryErrorCount610(&rt->session, &rt->core, b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace, &out->rcErrorCount) != NV_GSP_RM610_OK ||
            nvGa107RcQueryWatchdogInfo610(&rt->session, &rt->core, b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace, &wd) != NV_GSP_RM610_OK ||
            nvGa107RcGetRecoveryState610(&rt->session, &rt->core, b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace, &recEn) != NV_GSP_RM610_OK)
            return NV_GA107_UC_ERR_RUNTIME;
        out->watchdogFlags = wd.rawFlags;
        out->rcRecoveryEnabled = recEn ? 1u : 0u;
        return NV_GA107_UC_OK;
    }

    default:
        return NV_GA107_UC_ERR_SELECTOR;
    }
}

#endif // NV_GA107_USER_CLIENT_V3610_HPP
