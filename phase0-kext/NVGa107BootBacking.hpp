// SPDX-License-Identifier: MIT
// Single-owner, provider-bound DMA backing manager for one GA107 normal-boot
// generation. Reserves all contiguous and noncontiguous 4 KiB paged buffers
// (FWSEC, Booter, WPR metadata, 4 KiB signature, RISC-V bootloader, Radix3,
// LibOS list, RMARGS, 8 LibOS logs, and shared queue pages), enforces pairwise
// IOVA disjointness, binds directly to NVGspLibos610Backing and
// NVGa107NormalBootMapping, and gates teardown strictly on
// NVGa107BootObligations / nvGa107BootResourceReleasable().
//
// Dependency-free: no IOKit headers or heap allocation. Callers supply
// NVGa107DmaBackingOps (real IOKit NVGa107MappedDma / IODMACommand on macOS,
// mock allocator in host tests).

#ifndef NV_GA107_BOOT_BACKING_HPP
#define NV_GA107_BOOT_BACKING_HPP

#include "NVGa107NormalBootSession.hpp"

#define NV_GA107_BOOT_SIGNATURE_BYTES     4096u
#define NV_GA107_BOOT_SIGNATURE_ALIGN     256u
#define NV_GA107_BOOT_CONTIGUOUS_SLOTS    (7u + NV_GSP_LIBOS_610_LOG_COUNT)

enum NVGa107BootBackingStatus {
    NV_GA107_BACKING_NOT_ATTEMPTED,
    NV_GA107_BACKING_OK,
    NV_GA107_BACKING_ERR_ARGUMENT,
    NV_GA107_BACKING_ERR_CALLBACK,
    NV_GA107_BACKING_ERR_BUSY,
    NV_GA107_BACKING_ERR_PINNED,
    NV_GA107_BACKING_ERR_LAYOUT,
    NV_GA107_BACKING_ERR_PROVIDER,
    NV_GA107_BACKING_ERR_ALLOC_MAP,
    NV_GA107_BACKING_ERR_ALIGNMENT,
    NV_GA107_BACKING_ERR_OVERLAP,
    NV_GA107_BACKING_ERR_SYNC,
    NV_GA107_BACKING_ERR_NOT_READY
};

static inline const char *nvGa107BootBackingStatusName(NVGa107BootBackingStatus s)
{
    switch (s) {
    case NV_GA107_BACKING_NOT_ATTEMPTED: return "not-attempted";
    case NV_GA107_BACKING_OK:            return "ok";
    case NV_GA107_BACKING_ERR_ARGUMENT:  return "argument";
    case NV_GA107_BACKING_ERR_CALLBACK:  return "missing-callback";
    case NV_GA107_BACKING_ERR_BUSY:      return "generation-busy";
    case NV_GA107_BACKING_ERR_PINNED:    return "prior-obligations-pinned";
    case NV_GA107_BACKING_ERR_LAYOUT:    return "layout";
    case NV_GA107_BACKING_ERR_PROVIDER:  return "provider-retain";
    case NV_GA107_BACKING_ERR_ALLOC_MAP: return "alloc-or-map";
    case NV_GA107_BACKING_ERR_ALIGNMENT: return "alignment-or-bounds";
    case NV_GA107_BACKING_ERR_OVERLAP:   return "iova-overlap";
    case NV_GA107_BACKING_ERR_SYNC:      return "sync-failed";
    case NV_GA107_BACKING_ERR_NOT_READY: return "not-ready";
    default:                             return "unknown";
    }
}

struct NVGa107DmaBackingOps {
    // Return 0 on success; non-zero on failure.
    NVU32 (*retainProvider)(void *ctx, void *provider);
    void  (*releaseProvider)(void *ctx, void *provider);
    NVU32 (*allocMapContiguous)(void *ctx, void *provider, NVGspWprU64 bytes,
                                NVU32 alignment, void **handleOut,
                                unsigned char **cpuOut, NVGspWprU64 *iovaOut);
    NVU32 (*allocMapPaged)(void *ctx, void *provider, NVGspWprU64 bytes,
                           NVU32 maxPages, void **handleOut,
                           unsigned char **cpuOut, NVGspWprU64 *pagesOut,
                           NVU32 *pageCountOut);
    NVU32 (*syncOut)(void *ctx, void *handle);
    void  (*releaseMapping)(void *ctx, void *handle);
    void  *ctx;
};

struct NVGa107ContiguousDmaSlot {
    NVGa107BootDmaResource resource;
    void *handle;
    unsigned char *cpu;
    NVGspWprU64 iova;
    NVGspWprU64 bytes;
    NVU32 alignment;
    bool live;
};

struct NVGa107PagedDmaSlot {
    NVGa107BootDmaResource resource;
    void *handle;
    unsigned char *cpu;
    NVGspWprU64 *pages;
    NVU32 pageCount;
    NVU32 pageCapacity;
    NVGspWprU64 bytes;
    bool live;
};

struct NVGa107BootBackingRequest {
    void *provider;
    NVGspWprU64 fwsecImageBytes;
    NVGspWprU64 booterImageBytes;
    NVGspWprU64 bootloaderMappedBytes;
    NVGspWprU64 radix3TotalBytes;
    NVGspQueuePlan queuePlan;
    NVGspWprU64 *radix3PagesBuf;
    NVU32 radix3PagesCapacity;
    NVGspWprU64 *queuePagesBuf;
    NVU32 queuePagesCapacity;
};

struct NVGa107BootBacking {
    NVU32 generation;
    void *provider;
    bool providerRetained;
    bool active;
    bool syncedForBoot;

    // Contiguous slots bound to one PCI provider and generation.
    NVGa107ContiguousDmaSlot fwsec;
    NVGa107ContiguousDmaSlot booter;
    NVGa107ContiguousDmaSlot wprMeta;
    NVGa107ContiguousDmaSlot signature;
    NVGa107ContiguousDmaSlot bootloader;
    NVGa107ContiguousDmaSlot libosList;
    NVGa107ContiguousDmaSlot rmArgs;
    NVGa107ContiguousDmaSlot logs[NV_GSP_LIBOS_610_LOG_COUNT];

    // Noncontiguous 4 KiB paged slots.
    NVGa107PagedDmaSlot radix3;
    NVGa107PagedDmaSlot queueShared;

    NVGspQueuePlan queuePlan;
};

struct NVGa107BootBackingReleaseReport {
    NVU32 releasedSlots;
    NVU32 pinnedSlots;
    bool providerReleased;
    bool providerStillPinned;
};

static inline bool nvGa107DmaOpsValid(const NVGa107DmaBackingOps &ops)
{
    return ops.retainProvider && ops.releaseProvider && ops.allocMapContiguous &&
           ops.allocMapPaged && ops.syncOut && ops.releaseMapping;
}

static inline bool nvGa107BootBackingAnyLive(const NVGa107BootBacking &b)
{
    if (b.fwsec.live || b.booter.live || b.wprMeta.live || b.signature.live ||
        b.bootloader.live || b.libosList.live || b.rmArgs.live ||
        b.radix3.live || b.queueShared.live || b.providerRetained)
        return true;
    for (unsigned i = 0u; i < NV_GSP_LIBOS_610_LOG_COUNT; ++i)
        if (b.logs[i].live) return true;
    return false;
}

static inline bool nvGa107ContiguousSlotBoundsOk(const NVGa107ContiguousDmaSlot &slot,
                                                 NVGspWprU64 maxDmaLimit)
{
    if (!slot.live || !slot.handle || !slot.cpu || !slot.iova || !slot.bytes || !slot.alignment)
        return false;
    if ((slot.alignment & (slot.alignment - 1u)) != 0u) return false;
    if ((slot.iova & (slot.alignment - 1u)) != 0ull) return false;
    if (slot.bytes - 1ull > ~0ull - slot.iova) return false;
    if (maxDmaLimit && (slot.iova > maxDmaLimit || slot.bytes - 1ull > maxDmaLimit - slot.iova))
        return false;
    return true;
}

static inline bool nvGa107PagedSlotBoundsOk(const NVGa107PagedDmaSlot &slot)
{
    if (!slot.live || !slot.handle || !slot.cpu || !slot.pages || !slot.pageCount ||
        slot.pageCount > slot.pageCapacity ||
        (NVGspWprU64)slot.pageCount * NV_GSP_QUEUE_PAGE_BYTES != slot.bytes)
        return false;
    for (NVU32 i = 0u; i < slot.pageCount; ++i) {
        const NVGspWprU64 addr = slot.pages[i];
        if (!addr || (addr & (NV_GSP_QUEUE_PAGE_BYTES - 1u)) != 0ull ||
            NV_GSP_QUEUE_PAGE_BYTES - 1ull > ~0ull - addr)
            return false;
        for (NVU32 j = 0u; j < i; ++j)
            if (slot.pages[j] == addr) return false;
    }
    return true;
}

static inline bool nvGa107BootBackingDisjoint(const NVGa107BootBacking &b)
{
    const NVGa107ContiguousDmaSlot *contig[NV_GA107_BOOT_CONTIGUOUS_SLOTS] = {
        &b.fwsec, &b.booter, &b.wprMeta, &b.signature, &b.bootloader, &b.libosList, &b.rmArgs,
        &b.logs[0], &b.logs[1], &b.logs[2], &b.logs[3],
        &b.logs[4], &b.logs[5], &b.logs[6], &b.logs[7]
    };

    // Pairwise IOVA and CPU disjointness across all contiguous slots.
    for (NVU32 i = 0u; i < NV_GA107_BOOT_CONTIGUOUS_SLOTS; ++i) {
        const NVGspBootPrefixSpan si = {contig[i]->iova, contig[i]->bytes};
        for (NVU32 j = 0u; j < i; ++j) {
            const NVGspBootPrefixSpan sj = {contig[j]->iova, contig[j]->bytes};
            if (nvGspBootPrefixSpansOverlap(si, sj) ||
                nvFwsecFrtsAliases(contig[i]->cpu, contig[i]->bytes, contig[j]->cpu, contig[j]->bytes))
                return false;
        }
        if (nvFwsecFrtsAliases(contig[i]->cpu, contig[i]->bytes, b.radix3.cpu, b.radix3.bytes) ||
            nvFwsecFrtsAliases(contig[i]->cpu, contig[i]->bytes, b.queueShared.cpu, b.queueShared.bytes))
            return false;
    }
    if (nvFwsecFrtsAliases(b.radix3.cpu, b.radix3.bytes, b.queueShared.cpu, b.queueShared.bytes))
        return false;

    // Every paged Radix3 page must be disjoint from every contiguous slot and every queue page.
    for (NVU32 p = 0u; p < b.radix3.pageCount; ++p) {
        const NVGspBootPrefixSpan rp = {b.radix3.pages[p], NV_GSP_QUEUE_PAGE_BYTES};
        for (NVU32 i = 0u; i < NV_GA107_BOOT_CONTIGUOUS_SLOTS; ++i) {
            const NVGspBootPrefixSpan si = {contig[i]->iova, contig[i]->bytes};
            if (nvGspBootPrefixSpansOverlap(rp, si)) return false;
        }
        for (NVU32 q = 0u; q < b.queueShared.pageCount; ++q) {
            if (b.queueShared.pages[q] == b.radix3.pages[p]) return false;
        }
    }
    // Every paged queue page must be disjoint from every contiguous slot.
    for (NVU32 q = 0u; q < b.queueShared.pageCount; ++q) {
        const NVGspBootPrefixSpan qp = {b.queueShared.pages[q], NV_GSP_QUEUE_PAGE_BYTES};
        for (NVU32 i = 0u; i < NV_GA107_BOOT_CONTIGUOUS_SLOTS; ++i) {
            const NVGspBootPrefixSpan si = {contig[i]->iova, contig[i]->bytes};
            if (nvGspBootPrefixSpansOverlap(qp, si)) return false;
        }
    }
    return true;
}

static inline void nvGa107BootBackingRollbackFresh(NVGa107BootBacking &b,
                                                   const NVGa107DmaBackingOps &ops)
{
    NVGa107ContiguousDmaSlot *contig[NV_GA107_BOOT_CONTIGUOUS_SLOTS] = {
        &b.fwsec, &b.booter, &b.wprMeta, &b.signature, &b.bootloader, &b.libosList, &b.rmArgs,
        &b.logs[0], &b.logs[1], &b.logs[2], &b.logs[3],
        &b.logs[4], &b.logs[5], &b.logs[6], &b.logs[7]
    };
    for (NVU32 i = 0u; i < NV_GA107_BOOT_CONTIGUOUS_SLOTS; ++i) {
        if (contig[i]->live) {
            void *h = contig[i]->handle;
            *contig[i] = {};
            ops.releaseMapping(ops.ctx, h);
        }
    }
    if (b.radix3.live) {
        void *h = b.radix3.handle;
        b.radix3 = {};
        ops.releaseMapping(ops.ctx, h);
    }
    if (b.queueShared.live) {
        void *h = b.queueShared.handle;
        b.queueShared = {};
        ops.releaseMapping(ops.ctx, h);
    }
    if (b.providerRetained) {
        void *p = b.provider;
        b.providerRetained = false;
        b.provider = nullptr;
        ops.releaseProvider(ops.ctx, p);
    }
    b.active = false;
    b.syncedForBoot = false;
}

static inline NVGa107BootBackingStatus nvGa107AllocContigSlot(
    const NVGa107DmaBackingOps &ops, void *provider, NVGa107BootDmaResource resource,
    NVGspWprU64 bytes, NVU32 alignment, NVGspWprU64 maxDmaLimit,
    NVGa107ContiguousDmaSlot &slot)
{
    void *handle = nullptr;
    unsigned char *cpu = nullptr;
    NVGspWprU64 iova = 0ull;
    if (ops.allocMapContiguous(ops.ctx, provider, bytes, alignment, &handle, &cpu, &iova) != 0u)
        return NV_GA107_BACKING_ERR_ALLOC_MAP;
    slot = {resource, handle, cpu, iova, bytes, alignment, true};
    if (!nvGa107ContiguousSlotBoundsOk(slot, maxDmaLimit))
        return NV_GA107_BACKING_ERR_ALIGNMENT;
    return NV_GA107_BACKING_OK;
}

// Reserve and map every DMA buffer for one GA107 normal-boot generation under a
// single retained PCI provider. Refuses if any prior generation still has live
// mappings or pinned obligations. Rolls back completely on any error.
static inline NVGa107BootBackingStatus nvGa107BootBackingReserve(
    NVGa107BootBacking *backing,
    const NVGa107BootObligations *priorObligations,
    const NVGa107BootBackingRequest *req,
    const NVGa107DmaBackingOps *ops)
{
    if (!backing || !priorObligations || !req || !ops)
        return NV_GA107_BACKING_ERR_ARGUMENT;
    if (!nvGa107DmaOpsValid(*ops)) return NV_GA107_BACKING_ERR_CALLBACK;
    if (backing->active || nvGa107BootBackingAnyLive(*backing))
        return NV_GA107_BACKING_ERR_BUSY;
    if (nvGa107BootProviderMustStayPinned(*priorObligations))
        return NV_GA107_BACKING_ERR_PINNED;

    if (!req->provider || !req->fwsecImageBytes || !req->booterImageBytes ||
        !req->bootloaderMappedBytes || !req->radix3TotalBytes ||
        (req->radix3TotalBytes & (NV_GSP_QUEUE_PAGE_BYTES - 1u)) != 0ull ||
        !req->radix3PagesBuf || !req->queuePagesBuf ||
        !nvGspQueuePlan610Valid(req->queuePlan) || !nvGspQueueMemoryLayoutValid(&req->queuePlan))
        return NV_GA107_BACKING_ERR_LAYOUT;

    const NVGspWprU64 radix3PagesNeeded64 = req->radix3TotalBytes / NV_GSP_QUEUE_PAGE_BYTES;
    if (!radix3PagesNeeded64 || radix3PagesNeeded64 > req->radix3PagesCapacity ||
        req->queuePlan.pageTableEntryCount > req->queuePagesCapacity)
        return NV_GA107_BACKING_ERR_LAYOUT;
    const NVU32 radix3PagesNeeded = static_cast<NVU32>(radix3PagesNeeded64);

    if (ops->retainProvider(ops->ctx, req->provider) != 0u)
        return NV_GA107_BACKING_ERR_PROVIDER;

    const NVU32 prevGen = backing->generation;
    *backing = {};
    backing->generation = prevGen;
    backing->provider = req->provider;
    backing->providerRetained = true;
    backing->queuePlan = req->queuePlan;

    NVGa107BootBackingStatus st = NV_GA107_BACKING_OK;
    st = nvGa107AllocContigSlot(*ops, req->provider, NV_GA107_DMA_FWSEC_IMAGE,
                                req->fwsecImageBytes, NV_FWSEC_EXEC_BLOCK_BYTES,
                                nvFwsecFrtsExecDmaLimit(), backing->fwsec);
    if (st == NV_GA107_BACKING_OK)
        st = nvGa107AllocContigSlot(*ops, req->provider, NV_GA107_DMA_BOOTER_IMAGE,
                                    req->booterImageBytes, NV_GSP_BOOTER_EXEC_DMA_BLOCK_BYTES,
                                    nvGspBooterSec2DmaLimit(), backing->booter);
    if (st == NV_GA107_BACKING_OK)
        st = nvGa107AllocContigSlot(*ops, req->provider, NV_GA107_DMA_WPR_METADATA,
                                    NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES, NV_GSP_WPR_SYSMEM_PAGE_BYTES,
                                    0ull, backing->wprMeta);
    if (st == NV_GA107_BACKING_OK)
        st = nvGa107AllocContigSlot(*ops, req->provider, NV_GA107_DMA_WPR_BACKING,
                                    NV_GA107_BOOT_SIGNATURE_BYTES, NV_GA107_BOOT_SIGNATURE_ALIGN,
                                    0ull, backing->signature);
    if (st == NV_GA107_BACKING_OK)
        st = nvGa107AllocContigSlot(*ops, req->provider, NV_GA107_DMA_WPR_BACKING,
                                    req->bootloaderMappedBytes, NV_GSP_WPR_SYSMEM_PAGE_BYTES,
                                    0ull, backing->bootloader);
    if (st == NV_GA107_BACKING_OK)
        st = nvGa107AllocContigSlot(*ops, req->provider, NV_GA107_DMA_LIBOS_LIST,
                                    NV_GSP_LIBOS_INIT_LIST_BYTES, NV_GSP_LIBOS_INIT_LIST_BYTES,
                                    0ull, backing->libosList);
    if (st == NV_GA107_BACKING_OK)
        st = nvGa107AllocContigSlot(*ops, req->provider, NV_GA107_DMA_LIBOS_BACKING,
                                    NV_GSP_CACHED_ARGS_PAGE_BYTES, NV_GSP_QUEUE_PAGE_BYTES,
                                    0ull, backing->rmArgs);
    for (unsigned i = 0u; st == NV_GA107_BACKING_OK && i < NV_GSP_LIBOS_610_LOG_COUNT; ++i) {
        st = nvGa107AllocContigSlot(*ops, req->provider, NV_GA107_DMA_LIBOS_BACKING,
                                    NV_GSP_LIBOS_610_LOGS[i].bytes, NV_GSP_QUEUE_PAGE_BYTES,
                                    0ull, backing->logs[i]);
    }
    if (st == NV_GA107_BACKING_OK) {
        void *h = nullptr;
        unsigned char *cpu = nullptr;
        NVU32 count = 0u;
        if (ops->allocMapPaged(ops->ctx, req->provider, req->radix3TotalBytes,
                               radix3PagesNeeded, &h, &cpu, req->radix3PagesBuf, &count) != 0u) {
            st = NV_GA107_BACKING_ERR_ALLOC_MAP;
        } else {
            backing->radix3 = {NV_GA107_DMA_WPR_BACKING, h, cpu, req->radix3PagesBuf,
                               count, req->radix3PagesCapacity, req->radix3TotalBytes, true};
            if (count != radix3PagesNeeded || !nvGa107PagedSlotBoundsOk(backing->radix3))
                st = NV_GA107_BACKING_ERR_ALIGNMENT;
        }
    }
    if (st == NV_GA107_BACKING_OK) {
        void *h = nullptr;
        unsigned char *cpu = nullptr;
        NVU32 count = 0u;
        if (ops->allocMapPaged(ops->ctx, req->provider, req->queuePlan.sharedBytes,
                               req->queuePlan.pageTableEntryCount, &h, &cpu,
                               req->queuePagesBuf, &count) != 0u) {
            st = NV_GA107_BACKING_ERR_ALLOC_MAP;
        } else {
            backing->queueShared = {NV_GA107_DMA_QUEUE_SHARED, h, cpu, req->queuePagesBuf,
                                    count, req->queuePagesCapacity, req->queuePlan.sharedBytes, true};
            if (count != req->queuePlan.pageTableEntryCount ||
                !nvGa107PagedSlotBoundsOk(backing->queueShared))
                st = NV_GA107_BACKING_ERR_ALIGNMENT;
        }
    }
    if (st == NV_GA107_BACKING_OK && !nvGa107BootBackingDisjoint(*backing))
        st = NV_GA107_BACKING_ERR_OVERLAP;

    if (st != NV_GA107_BACKING_OK) {
        nvGa107BootBackingRollbackFresh(*backing, *ops);
        return st;
    }

    backing->generation = prevGen + 1u;
    backing->active = true;
    backing->syncedForBoot = false;
    return NV_GA107_BACKING_OK;
}

// Synchronize every owned mapping outbound (CPU -> device) before boot MMIO.
static inline NVGa107BootBackingStatus nvGa107BootBackingSyncForBoot(
    NVGa107BootBacking *backing, const NVGa107DmaBackingOps *ops)
{
    if (!backing || !ops) return NV_GA107_BACKING_ERR_ARGUMENT;
    if (!nvGa107DmaOpsValid(*ops)) return NV_GA107_BACKING_ERR_CALLBACK;
    if (!backing->active) return NV_GA107_BACKING_ERR_NOT_READY;

    const NVGa107ContiguousDmaSlot *contig[NV_GA107_BOOT_CONTIGUOUS_SLOTS] = {
        &backing->fwsec, &backing->booter, &backing->wprMeta, &backing->signature,
        &backing->bootloader, &backing->libosList, &backing->rmArgs,
        &backing->logs[0], &backing->logs[1], &backing->logs[2], &backing->logs[3],
        &backing->logs[4], &backing->logs[5], &backing->logs[6], &backing->logs[7]
    };
    for (NVU32 i = 0u; i < NV_GA107_BOOT_CONTIGUOUS_SLOTS; ++i) {
        if (!contig[i]->live || ops->syncOut(ops->ctx, contig[i]->handle) != 0u)
            return NV_GA107_BACKING_ERR_SYNC;
    }
    if (!backing->radix3.live || ops->syncOut(ops->ctx, backing->radix3.handle) != 0u ||
        !backing->queueShared.live || ops->syncOut(ops->ctx, backing->queueShared.handle) != 0u)
        return NV_GA107_BACKING_ERR_SYNC;

    backing->syncedForBoot = true;
    return NV_GA107_BACKING_OK;
}

// Bind one owned generation directly to NVGspLibos610Backing.
static inline NVGa107BootBackingStatus nvGa107BootBackingBindLibos610(
    const NVGa107BootBacking *backing, NVGspLibos610Backing *out)
{
    if (!backing || !out) return NV_GA107_BACKING_ERR_ARGUMENT;
    if (!backing->active || !backing->libosList.live || !backing->rmArgs.live ||
        !backing->queueShared.live)
        return NV_GA107_BACKING_ERR_NOT_READY;
    NVGspLibos610Backing staged = {};
    staged.list = reinterpret_cast<NVGspLibosMemoryRegion *>(backing->libosList.cpu);
    staged.listBytes = static_cast<NVGspLibosU32>(backing->libosList.bytes);
    staged.listAddress = backing->libosList.iova;
    staged.rmArgs = backing->rmArgs.cpu;
    staged.rmArgsBytes = static_cast<NVGspLibosU32>(backing->rmArgs.bytes);
    staged.rmArgsAddress = backing->rmArgs.iova;
    staged.shared = backing->queueShared.cpu;
    staged.sharedBytes = static_cast<NVGspLibosU32>(backing->queueShared.bytes);
    staged.queuePages = backing->queueShared.pages;
    staged.queuePageCount = backing->queueShared.pageCount;
    for (unsigned i = 0u; i < NV_GSP_LIBOS_610_LOG_COUNT; ++i) {
        if (!backing->logs[i].live) return NV_GA107_BACKING_ERR_NOT_READY;
        staged.logs[i] = {backing->logs[i].cpu, backing->logs[i].iova,
                          static_cast<NVGspLibosU32>(backing->logs[i].bytes)};
    }
    *out = staged;
    return NV_GA107_BACKING_OK;
}

// Populate NVGa107NormalBootMapping directly from the owned generation's IOVAs.
static inline NVGa107BootBackingStatus nvGa107BootBackingFillMapping(
    const NVGa107BootBacking *backing, NVU32 chipId0, NVU32 waitTimeoutUs,
    NVGa107NormalBootMapping *out)
{
    if (!backing || !out || !waitTimeoutUs) return NV_GA107_BACKING_ERR_ARGUMENT;
    if (!backing->active || !backing->fwsec.live || !backing->booter.live || !backing->wprMeta.live)
        return NV_GA107_BACKING_ERR_NOT_READY;
    NVGa107NormalBootMapping staged = {};
    staged.fwsecDmaAddress = backing->fwsec.iova;
    staged.fwsecDmaBytes = backing->fwsec.bytes;
    staged.booterDmaAddress = backing->booter.iova;
    staged.booterDmaBytes = backing->booter.bytes;
    staged.wprMetaDmaAddress = backing->wprMeta.iova;
    staged.wprMetaDmaBytes = backing->wprMeta.bytes;
    staged.chipId0 = chipId0;
    staged.waitTimeoutUs = waitTimeoutUs;
    staged.bareMetalSilicon = true;
    staged.fwsecCoherentSysmem = staged.fwsecGpuContiguous = true;
    staged.booterCoherentSysmem = staged.booterGpuContiguous = true;
    staged.wprMetaGpuContiguous = true;
    *out = staged;
    return NV_GA107_BACKING_OK;
}

// Obligation-gated teardown: releases ONLY mappings whose resource class is
// currently releasable according to nvGa107BootResourceReleasable(obligations).
// Keeps retained or quarantined mappings AND the PCI provider pinned until
// matching retirement evidence clears those obligations.
static inline NVGa107BootBackingStatus nvGa107BootBackingReleaseEligible(
    NVGa107BootBacking *backing,
    const NVGa107BootObligations *obligations,
    const NVGa107DmaBackingOps *ops,
    NVGa107BootBackingReleaseReport *reportOut)
{
    if (!backing || !obligations || !ops || !reportOut)
        return NV_GA107_BACKING_ERR_ARGUMENT;
    if (!nvGa107DmaOpsValid(*ops)) return NV_GA107_BACKING_ERR_CALLBACK;

    NVGa107BootBackingReleaseReport rep = {};
    NVGa107ContiguousDmaSlot *contig[NV_GA107_BOOT_CONTIGUOUS_SLOTS] = {
        &backing->fwsec, &backing->booter, &backing->wprMeta, &backing->signature,
        &backing->bootloader, &backing->libosList, &backing->rmArgs,
        &backing->logs[0], &backing->logs[1], &backing->logs[2], &backing->logs[3],
        &backing->logs[4], &backing->logs[5], &backing->logs[6], &backing->logs[7]
    };
    for (NVU32 i = 0u; i < NV_GA107_BOOT_CONTIGUOUS_SLOTS; ++i) {
        if (!contig[i]->live) continue;
        if (nvGa107BootResourceReleasable(*obligations, contig[i]->resource)) {
            void *h = contig[i]->handle;
            *contig[i] = {};
            ops->releaseMapping(ops->ctx, h);
            ++rep.releasedSlots;
        } else {
            ++rep.pinnedSlots;
        }
    }
    NVGa107PagedDmaSlot *paged[2] = {&backing->radix3, &backing->queueShared};
    for (NVU32 i = 0u; i < 2u; ++i) {
        if (!paged[i]->live) continue;
        if (nvGa107BootResourceReleasable(*obligations, paged[i]->resource)) {
            void *h = paged[i]->handle;
            *paged[i] = {};
            ops->releaseMapping(ops->ctx, h);
            ++rep.releasedSlots;
        } else {
            ++rep.pinnedSlots;
        }
    }

    if (rep.releasedSlots > 0u) {
        backing->active = false;
        backing->syncedForBoot = false;
    }

    if (backing->providerRetained) {
        if (rep.pinnedSlots == 0u && !nvGa107BootProviderMustStayPinned(*obligations)) {
            void *p = backing->provider;
            backing->providerRetained = false;
            backing->provider = nullptr;
            backing->active = false;
            backing->syncedForBoot = false;
            ops->releaseProvider(ops->ctx, p);
            rep.providerReleased = true;
        } else {
            rep.providerStillPinned = true;
        }
    }

    *reportOut = rep;
    return NV_GA107_BACKING_OK;
}

#endif // NV_GA107_BOOT_BACKING_HPP
