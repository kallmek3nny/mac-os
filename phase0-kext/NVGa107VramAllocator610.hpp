// SPDX-License-Identifier: MIT
// Host-owned GA107 (RTX 3050 Mobile) GDDR6 VRAM physical block allocator &
// 610.57.04 NV01_MEMORY_LIST_FBMEM (0x82) runtime bridge.
//
// Source anchor (reference/open-gpu-kernel-modules 610.57.04):
//   src/nvidia/src/kernel/mem_mgr/video_mem.c:988:
//     On GSP clients (IS_GSP_CLIENT(pGpu)), the host does NOT issue ALLOC_VIDMEM;
//     the host allocates GDDR6 VRAM from usable (!protectedRegion) FB regions
//     reported by GspStaticConfigInfo and registers the physical VRAM range with
//     GSP-RM via NV_VGPU_MSG_FUNCTION_ALLOC_MEMORY (fn=4) with
//     hClass = NV01_MEMORY_LIST_FBMEM (0x82) + NVOS02_FLAGS_LOCATION_VIDMEM,
//     then maps it into GPU VA space via MAP_MEMORY_DMA (fn=14).
//
// Safety invariants:
//   - Zero heap allocation (fixed 64-block table with free-block coalescing).
//   - Enforces 64 KiB minimum alignment and strictly rejects any allocation
//     overlapping a protected (WPR / FRTS / GSP carveout) FB region.
//   - Quarantined VRAM blocks are NEVER returned to the free list.
//   - Automatic VRAM block rollback if GSP ALLOC_MEMORY / MAP_MEMORY_DMA fails.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GA107_VRAM_ALLOCATOR610_HPP
#define NV_GA107_VRAM_ALLOCATOR610_HPP

#include "NVGa107GpuRuntime610.hpp"

#define NV_GA107_VRAM_PAGE_BYTES           0x10000ull // 64 KiB GPU big-page alignment
#define NV_GA107_VRAM_MAX_BLOCKS           64u
#define NV_GA107_VRAM_MAX_PROTECTED_SPANS  NV_GSP_STATIC_INFO_610_MAX_FB_REGIONS

enum NVGa107VramStatus610 {
    NV_VRAM610_OK = 0,
    NV_VRAM610_ERR_ARGUMENT,
    NV_VRAM610_ERR_STATE,
    NV_VRAM610_ERR_NO_SPACE,
    NV_VRAM610_ERR_TABLE_FULL,
    NV_VRAM610_ERR_NOT_FOUND,
    NV_VRAM610_ERR_QUARANTINED,
    NV_VRAM610_ERR_PROTECTED_OVERLAP
};

enum NVGa107VramBlockState610 {
    NV_VRAM_BLK_FREE = 0,
    NV_VRAM_BLK_ALLOCATED,
    NV_VRAM_BLK_QUARANTINED
};

struct NVGa107VramBlock610 {
    NVGspWprU64 base;
    NVGspWprU64 size;
    NVGa107VramBlockState610 state;
};

struct NVGa107VramSpan610 {
    NVGspWprU64 base;
    NVGspWprU64 size;
};

struct NVGa107VramAllocator610 {
    bool initialized;
    NVGspWprU64 fbLength;
    NVGspWprU64 totalUsableBytes;
    NVGspWprU64 allocatedBytes;
    NVGspWprU64 quarantinedBytes;
    NVU32 blockCount;
    NVGa107VramBlock610 blocks[NV_GA107_VRAM_MAX_BLOCKS];
    NVU32 protectedCount;
    NVGa107VramSpan610 protectedSpans[NV_GA107_VRAM_MAX_PROTECTED_SPANS];
};

static inline bool nvGa107VramSpansOverlap610(
    NVGspWprU64 aBase, NVGspWprU64 aSize, NVGspWprU64 bBase, NVGspWprU64 bSize)
{
    if (!aSize || !bSize) return false;
    if (aSize - 1ull > ~0ull - aBase || bSize - 1ull > ~0ull - bBase) return true;
    return aBase < bBase + bSize && bBase < aBase + aSize;
}

static inline bool nvGa107VramOverlapsProtected610(
    const NVGa107VramAllocator610 *vram, NVGspWprU64 base, NVGspWprU64 size)
{
    if (!vram) return true;
    for (NVU32 i = 0u; i < vram->protectedCount; ++i) {
        if (nvGa107VramSpansOverlap610(base, size, vram->protectedSpans[i].base,
                                       vram->protectedSpans[i].size))
            return true;
    }
    return false;
}

static inline void nvGa107VramCoalesceFree610(NVGa107VramAllocator610 *vram)
{
    if (!vram || vram->blockCount < 2u) return;
    NVU32 i = 0u;
    while (i + 1u < vram->blockCount) {
        auto &cur = vram->blocks[i];
        const auto &nxt = vram->blocks[i + 1u];
        if (cur.state == NV_VRAM_BLK_FREE && nxt.state == NV_VRAM_BLK_FREE &&
            cur.base + cur.size == nxt.base &&
            !nvGa107VramOverlapsProtected610(vram, cur.base, cur.size + nxt.size)) {
            cur.size += nxt.size;
            for (NVU32 j = i + 1u; j + 1u < vram->blockCount; ++j)
                vram->blocks[j] = vram->blocks[j + 1u];
            --vram->blockCount;
            vram->blocks[vram->blockCount] = {};
        } else {
            ++i;
        }
    }
}

// Initialize the physical GDDR6 allocator directly from GspStaticConfigInfo.
// Keeps ONLY non-protected regions aligned to 64 KiB and records all protected
// (WPR / FRTS / carveout) regions as forbidden spans.
static inline NVGa107VramStatus610 nvGa107VramInitFromStaticInfo610(
    NVGa107VramAllocator610 *vram, const NVGspStaticInfo610 *info)
{
    if (!vram || !info) return NV_VRAM610_ERR_ARGUMENT;
    *vram = {};
    if (!info->fbLength || !info->numFbRegions ||
        info->numFbRegions > NV_GSP_STATIC_INFO_610_MAX_FB_REGIONS)
        return NV_VRAM610_ERR_ARGUMENT;

    vram->fbLength = info->fbLength;

    // 1. Collect all protected regions first so usable regions can be checked against them.
    for (NVU32 i = 0u; i < info->numFbRegions; ++i) {
        const auto &r = info->fbRegions[i];
        if (r.limit < r.base) return NV_VRAM610_ERR_ARGUMENT;
        const NVGspWprU64 spanSize = (r.limit - r.base) + 1ull;
        if (!spanSize || r.base >= info->fbLength || spanSize > info->fbLength - r.base)
            return NV_VRAM610_ERR_ARGUMENT;
        if (r.protectedRegion) {
            if (vram->protectedCount < NV_GA107_VRAM_MAX_PROTECTED_SPANS) {
                vram->protectedSpans[vram->protectedCount++] = {r.base, spanSize};
            }
        }
    }

    // 2. Collect usable (!protectedRegion) 64 KiB-aligned regions, sorted by base address.
    for (NVU32 i = 0u; i < info->numFbRegions; ++i) {
        const auto &r = info->fbRegions[i];
        if (r.protectedRegion) continue;
        const NVGspWprU64 rawEnd = r.limit + 1ull;
        const NVGspWprU64 alignedBase = (r.base + NV_GA107_VRAM_PAGE_BYTES - 1ull) &
                                        ~(NV_GA107_VRAM_PAGE_BYTES - 1ull);
        const NVGspWprU64 alignedEnd = rawEnd & ~(NV_GA107_VRAM_PAGE_BYTES - 1ull);
        if (alignedBase < r.base || alignedEnd <= alignedBase) continue;
        const NVGspWprU64 size = alignedEnd - alignedBase;
        if (nvGa107VramOverlapsProtected610(vram, alignedBase, size))
            return NV_VRAM610_ERR_PROTECTED_OVERLAP;
        if (vram->blockCount >= NV_GA107_VRAM_MAX_BLOCKS)
            return NV_VRAM610_ERR_TABLE_FULL;

        // Insertion-sort by base and reject overlapping usable regions.
        NVU32 pos = vram->blockCount;
        for (NVU32 j = 0u; j < vram->blockCount; ++j) {
            if (nvGa107VramSpansOverlap610(alignedBase, size, vram->blocks[j].base, vram->blocks[j].size))
                return NV_VRAM610_ERR_ARGUMENT;
            if (alignedBase < vram->blocks[j].base) { pos = j; break; }
        }
        for (NVU32 j = vram->blockCount; j > pos; --j)
            vram->blocks[j] = vram->blocks[j - 1u];
        vram->blocks[pos] = {alignedBase, size, NV_VRAM_BLK_FREE};
        ++vram->blockCount;
        vram->totalUsableBytes += size;
    }

    if (vram->blockCount == 0u || vram->totalUsableBytes == 0ull)
        return NV_VRAM610_ERR_NO_SPACE;

    nvGa107VramCoalesceFree610(vram);
    vram->initialized = true;
    return NV_VRAM610_OK;
}

static inline NVGa107VramStatus610 nvGa107VramAllocBlock610(
    NVGa107VramAllocator610 *vram,
    NVGspWprU64 requestedBytes,
    NVGspWprU64 alignmentBytes,
    NVGspWprU64 *outBase,
    NVGspWprU64 *outAlignedBytes)
{
    if (!vram || !outBase || !outAlignedBytes) return NV_VRAM610_ERR_ARGUMENT;
    *outBase = 0ull;
    *outAlignedBytes = 0ull;
    if (!vram->initialized) return NV_VRAM610_ERR_STATE;
    if (!requestedBytes) return NV_VRAM610_ERR_ARGUMENT;

    const NVGspWprU64 align = alignmentBytes ? alignmentBytes : NV_GA107_VRAM_PAGE_BYTES;
    if (align < NV_GA107_VRAM_PAGE_BYTES || (align & (align - 1ull)) != 0ull)
        return NV_VRAM610_ERR_ARGUMENT;
    if (requestedBytes > ~0ull - (NV_GA107_VRAM_PAGE_BYTES - 1ull))
        return NV_VRAM610_ERR_ARGUMENT;
    const NVGspWprU64 size = (requestedBytes + NV_GA107_VRAM_PAGE_BYTES - 1ull) &
                             ~(NV_GA107_VRAM_PAGE_BYTES - 1ull);

    for (NVU32 i = 0u; i < vram->blockCount; ++i) {
        if (vram->blocks[i].state != NV_VRAM_BLK_FREE) continue;
        const NVGspWprU64 blkBase = vram->blocks[i].base;
        const NVGspWprU64 blkEnd = blkBase + vram->blocks[i].size;
        if (blkBase > ~0ull - (align - 1ull)) continue;
        const NVGspWprU64 candBase = (blkBase + align - 1ull) & ~(align - 1ull);
        if (candBase >= blkEnd || size > blkEnd - candBase) continue;
        if (nvGa107VramOverlapsProtected610(vram, candBase, size))
            return NV_VRAM610_ERR_PROTECTED_OVERLAP;

        const NVGspWprU64 lead = candBase - blkBase;
        const NVGspWprU64 trail = blkEnd - (candBase + size);
        const NVU32 extraBlocks = (lead ? 1u : 0u) + (trail ? 1u : 0u);
        if (vram->blockCount + extraBlocks > NV_GA107_VRAM_MAX_BLOCKS)
            return NV_VRAM610_ERR_TABLE_FULL;

        if (extraBlocks > 0u) {
            for (NVU32 j = vram->blockCount + extraBlocks - 1u; j >= i + extraBlocks; --j)
                vram->blocks[j] = vram->blocks[j - extraBlocks];
            vram->blockCount += extraBlocks;
        }
        NVU32 cur = i;
        if (lead) {
            vram->blocks[cur++] = {blkBase, lead, NV_VRAM_BLK_FREE};
        }
        vram->blocks[cur++] = {candBase, size, NV_VRAM_BLK_ALLOCATED};
        if (trail) {
            vram->blocks[cur] = {candBase + size, trail, NV_VRAM_BLK_FREE};
        }
        vram->allocatedBytes += size;
        *outBase = candBase;
        *outAlignedBytes = size;
        return NV_VRAM610_OK;
    }
    return NV_VRAM610_ERR_NO_SPACE;
}

static inline NVGa107VramStatus610 nvGa107VramQuarantineBlock610(
    NVGa107VramAllocator610 *vram, NVGspWprU64 fbBase)
{
    if (!vram) return NV_VRAM610_ERR_ARGUMENT;
    if (!vram->initialized) return NV_VRAM610_ERR_STATE;
    for (NVU32 i = 0u; i < vram->blockCount; ++i) {
        if (vram->blocks[i].base == fbBase) {
            if (vram->blocks[i].state == NV_VRAM_BLK_QUARANTINED) return NV_VRAM610_OK;
            if (vram->blocks[i].state != NV_VRAM_BLK_ALLOCATED) return NV_VRAM610_ERR_NOT_FOUND;
            vram->blocks[i].state = NV_VRAM_BLK_QUARANTINED;
            vram->allocatedBytes -= vram->blocks[i].size;
            vram->quarantinedBytes += vram->blocks[i].size;
            return NV_VRAM610_OK;
        }
    }
    return NV_VRAM610_ERR_NOT_FOUND;
}

// Restore a quarantined physical GDDR6 block back to ALLOCATED ONLY after
// GSP-RM confirms hardware channel eviction/reset via STOP_CHANNEL + RESET_CHANNEL.
static inline NVGa107VramStatus610 nvGa107VramUnquarantineBlock610(
    NVGa107VramAllocator610 *vram, NVGspWprU64 fbBase)
{
    if (!vram) return NV_VRAM610_ERR_ARGUMENT;
    if (!vram->initialized) return NV_VRAM610_ERR_STATE;
    for (NVU32 i = 0u; i < vram->blockCount; ++i) {
        if (vram->blocks[i].base == fbBase) {
            if (vram->blocks[i].state == NV_VRAM_BLK_ALLOCATED) return NV_VRAM610_OK;
            if (vram->blocks[i].state != NV_VRAM_BLK_QUARANTINED) return NV_VRAM610_ERR_NOT_FOUND;
            vram->blocks[i].state = NV_VRAM_BLK_ALLOCATED;
            vram->quarantinedBytes -= vram->blocks[i].size;
            vram->allocatedBytes += vram->blocks[i].size;
            return NV_VRAM610_OK;
        }
    }
    return NV_VRAM610_ERR_NOT_FOUND;
}

static inline NVGa107VramStatus610 nvGa107VramFreeBlock610(
    NVGa107VramAllocator610 *vram, NVGspWprU64 fbBase)
{
    if (!vram) return NV_VRAM610_ERR_ARGUMENT;
    if (!vram->initialized) return NV_VRAM610_ERR_STATE;
    for (NVU32 i = 0u; i < vram->blockCount; ++i) {
        if (vram->blocks[i].base == fbBase) {
            if (vram->blocks[i].state == NV_VRAM_BLK_QUARANTINED)
                return NV_VRAM610_ERR_QUARANTINED;
            if (vram->blocks[i].state != NV_VRAM_BLK_ALLOCATED)
                return NV_VRAM610_ERR_NOT_FOUND;
            vram->allocatedBytes -= vram->blocks[i].size;
            vram->blocks[i].state = NV_VRAM_BLK_FREE;
            nvGa107VramCoalesceFree610(vram);
            return NV_VRAM610_OK;
        }
    }
    return NV_VRAM610_ERR_NOT_FOUND;
}

// Allocate physical GDDR6 VRAM from `vram` AND register + map it into GPU VA
// space on `rt` via NV01_MEMORY_LIST_FBMEM (0x82) + MAP_MEMORY_DMA. Rolls back
// the GDDR6 physical block automatically if GSP registration fails!
static inline NVGa107RuntimeStatus610 nvGa107RuntimeAllocVidmem610(
    NVGa107GpuRuntime610 *rt,
    NVGa107VramAllocator610 *vram,
    const NVGspRpc610Io *rmIo,
    const NVGspRunTiming *rmTiming,
    const NVGspRpc610Budget *rmBudget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmBootstrap610Workspace *workspace,
    NVGspWprU64 requestedBytes,
    NVGspWprU64 alignmentBytes,
    NVU32 coherency,
    NVU32 *outSlot,
    NVGspWprU64 *outGpuVa,
    NVGspWprU64 *outFbBase,
    NVGspMapToGpuVaResult610 *mapOut)
{
    if (!rt || !vram || !rmIo || !rmTiming || !rmBudget || !shared || !workspace ||
        !outSlot || !outGpuVa || !outFbBase || !mapOut)
        return NV_RT610_ERR_ARGUMENT;
    *outSlot = NV_GA107_RUNTIME_MAX_BUFFERS;
    *outGpuVa = 0ull;
    *outFbBase = 0ull;
    if (!rt->initialized || !rt->coreReady || !rt->virtualMemAllocated || !vram->initialized)
        return NV_RT610_ERR_STATE;
    if (!nvGspEventTracker610SubmissionAllowed(&rt->events))
        return NV_RT610_ERR_EVENT_BLOCKED;

    NVGspWprU64 fbBase = 0ull;
    NVGspWprU64 alignedBytes = 0ull;
    const auto vst = nvGa107VramAllocBlock610(vram, requestedBytes, alignmentBytes,
                                              &fbBase, &alignedBytes);
    if (vst != NV_VRAM610_OK) return NV_RT610_ERR_TABLE_FULL;

    const NVU32 os02 = nvGspMakeOs02Flags610(true, false, coherency);
    const auto st = nvGa107RuntimeRegisterBuffer610(
        rt, rmIo, rmTiming, rmBudget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf), workspace,
        NV_GSP_RM_CLASS_MEMORY_LIST_FBMEM, os02, alignedBytes,
        &fbBase, 1u, 0u, 0ull, outSlot, outGpuVa, mapOut);
    if (st != NV_RT610_OK) {
        nvGa107VramFreeBlock610(vram, fbBase);
        return st;
    }
    *outFbBase = fbBase;
    return NV_RT610_OK;
}

// Unmap & free a GDDR6 VRAM buffer from GSP-RM and return its physical block
// to `vram`. If the slot was quarantined by a stalled GPU job, quarantines the
// physical GDDR6 block too so it is NEVER reallocated!
static inline NVGa107RuntimeStatus610 nvGa107RuntimeFreeVidmem610(
    NVGa107GpuRuntime610 *rt,
    NVGa107VramAllocator610 *vram,
    const NVGspRpc610Io *rmIo,
    const NVGspRunTiming *rmTiming,
    const NVGspRpc610Budget *rmBudget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmBootstrap610Workspace *workspace,
    NVU32 slot,
    NVGspWprU64 fbBase,
    NVGspRmTeardown610Result *tdOut)
{
    if (!rt || !vram || !rmIo || !rmTiming || !rmBudget || !shared || !workspace || !tdOut)
        return NV_RT610_ERR_ARGUMENT;
    if (slot >= NV_GA107_RUNTIME_MAX_BUFFERS || !rt->buffers[slot].active)
        return NV_RT610_ERR_BAD_SLOT;
    if (rt->buffers[slot].quarantined) {
        nvGa107VramQuarantineBlock610(vram, fbBase);
        return NV_RT610_ERR_QUARANTINED;
    }

    const auto st = nvGa107RuntimeUnregisterBuffer610(
        rt, rmIo, rmTiming, rmBudget, shared, sharedCapacity, workspace, slot, tdOut);
    if (st != NV_RT610_OK) return st;

    const auto fst = nvGa107VramFreeBlock610(vram, fbBase);
    return fst == NV_VRAM610_OK ? NV_RT610_OK : NV_RT610_ERR_STATE;
}

#endif // NV_GA107_VRAM_ALLOCATOR610_HPP
