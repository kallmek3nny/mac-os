// SPDX-License-Identifier: MIT
// GA107 Deterministic 40-Bit GPU Virtual Address Space Allocator (NV01_MEMORY_VIRTUAL)
// with Guard Pages, Isolated 3D/Compute Zones, Quarantine Pinning, and
// NVOS46_FLAGS_DMA_OFFSET_FIXED (bit 15 = 0x8000) MAP_MEMORY_DMA Integration.
//
// Hardware rationale:
//   Ampere 3D (AMPERE_B = 0xC797, clc797.h) and Compute (0xC7C0) encode upper VA
//   bits in 8-bit fields (ADDRESS_UPPER = 7:0 -> 40-bit VA ceiling < 1 TiB).
//   Managing fixed 40-bit GPU VAs in three isolated zones with 64 KiB guard gaps
//   guarantees by construction that shaders, TIC/TSC pools, CBs, pushbuffers,
//   vertex/index buffers, and render targets NEVER exceed 40 bits or overlap.
//
// All NVOS46 flags verified against reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/nvos.h:
//   NVOS46_FLAGS_ACCESS (1:0): RW=0, RO=1, WO=2 (:1975-1978)
//   NVOS46_FLAGS_PAGE_SIZE (11:8): DEFAULT=0, 4KB=1, BIG=2, HUGE=4 (:2037-2042)
//   NVOS46_FLAGS_DMA_OFFSET_FIXED (15:15): TRUE=1 (0x8000u) (:2095-2097).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GA107_GPU_VA_ALLOCATOR610_HPP
#define NV_GA107_GPU_VA_ALLOCATOR610_HPP

#include "NVGspMemory610.hpp"

// Hardware 40-bit ceiling enforced by Ampere 0xC797/0xC7C0 ADDRESS_UPPER (7:0).
#define NV_GA107_GPUVA_40BIT_LIMIT                (1ull << 40)
#define NV_GA107_GPUVA_MIN_ALIGN                  0x10000ull     // 64 KiB page alignment
#define NV_GA107_GPUVA_GUARD_BYTES                0x10000ull     // 64 KiB guard gap between allocations
#define NV_GA107_GPUVA_MAX_BLOCKS                 64u

// Default 40-bit isolated zone bounds (all strictly < 1 TiB).
#define NV_GA107_GPUVA_SHADER_BASE                0x0000000100000000ull
#define NV_GA107_GPUVA_SHADER_SIZE                0x0000000100000000ull // 4 GiB
#define NV_GA107_GPUVA_POOL_CMD_BASE              0x0000000200000000ull
#define NV_GA107_GPUVA_POOL_CMD_SIZE              0x0000000200000000ull // 8 GiB
#define NV_GA107_GPUVA_SURFACE_BASE               0x0000001000000000ull
#define NV_GA107_GPUVA_SURFACE_SIZE               0x000000ef00000000ull // 956 GiB (< 1 TiB)

// Verified nvos.h NVOS46_FLAGS encodings for MAP_MEMORY_DMA (fn = 14).
#define NV_GA107_NVOS46_ACCESS_RW                 0x0u
#define NV_GA107_NVOS46_ACCESS_RO                 0x1u
#define NV_GA107_NVOS46_ACCESS_WO                 0x2u
#define NV_GA107_NVOS46_PAGE_SIZE_DEFAULT         0x0u
#define NV_GA107_NVOS46_PAGE_SIZE_4KB             0x1u
#define NV_GA107_NVOS46_PAGE_SIZE_BIG             0x2u
#define NV_GA107_NVOS46_PAGE_SIZE_HUGE            0x4u
#define NV_GA107_NVOS46_DMA_OFFSET_FIXED_BIT      (1u << 15)

enum NVGa107GpuVaZone610 : NVU32 {
    NV_GPUVA_ZONE_SHADER   = 0u,
    NV_GPUVA_ZONE_POOL_CMD = 1u,
    NV_GPUVA_ZONE_SURFACE  = 2u,
    NV_GPUVA_ZONE_COUNT    = 3u
};

enum NVGa107GpuVaBlockState610 : NVU32 {
    NV_GPUVA_BLK_FREE        = 0u,
    NV_GPUVA_BLK_ALLOCATED   = 1u,
    NV_GPUVA_BLK_QUARANTINED = 2u
};

enum NVGa107GpuVaStatus610 : NVU32 {
    NV_GPUVA610_OK              = 0u,
    NV_GPUVA610_ERR_ARGUMENT    = 1u,
    NV_GPUVA610_ERR_STATE       = 2u,
    NV_GPUVA610_ERR_NO_SPACE    = 3u,
    NV_GPUVA610_ERR_TABLE_FULL  = 4u,
    NV_GPUVA610_ERR_NOT_FOUND   = 5u,
    NV_GPUVA610_ERR_QUARANTINED = 6u
};

struct NVGa107GpuVaBlock610 {
    NVGspWprU64 base;
    NVGspWprU64 size;        // includes trailing guard gap when allocated/quarantined
    NVGspWprU64 usableBytes; // requested rounded size excluding guard gap
    NVGa107GpuVaZone610 zone;
    NVGa107GpuVaBlockState610 state;
};

struct NVGa107GpuVaAllocator610 {
    bool initialized;
    NVGspWprU64 virtualLimit;
    NVGspWprU64 totalFreeBytes;
    NVGspWprU64 allocatedBytes;
    NVGspWprU64 quarantinedBytes;
    NVU32 blockCount;
    NVGa107GpuVaBlock610 blocks[NV_GA107_GPUVA_MAX_BLOCKS];
};

static inline NVU32 nvGa107MakeFixedMapDmaFlags610(NVU32 accessMode, NVU32 pageSizeMode)
{
    return (accessMode & 0x3u) |
           ((pageSizeMode & 0xfu) << 8) |
           NV_GA107_NVOS46_DMA_OFFSET_FIXED_BIT;
}

static inline NVGa107GpuVaStatus610 nvGa107GpuVaInit610(
    NVGa107GpuVaAllocator610 *alloc,
    NVGspWprU64 virtualLimit = NV_GA107_GPUVA_40BIT_LIMIT)
{
    if (!alloc) return NV_GPUVA610_ERR_ARGUMENT;
    *alloc = {};
    if (virtualLimit < NV_GA107_GPUVA_SURFACE_BASE + 0x10000000ull ||
        virtualLimit > NV_GA107_GPUVA_40BIT_LIMIT)
        return NV_GPUVA610_ERR_ARGUMENT;

    const NVGspWprU64 surfSize = (virtualLimit - NV_GA107_GPUVA_SURFACE_BASE) &
                                 ~(NV_GA107_GPUVA_MIN_ALIGN - 1ull);
    alloc->blocks[0] = {NV_GA107_GPUVA_SHADER_BASE, NV_GA107_GPUVA_SHADER_SIZE, 0ull,
                        NV_GPUVA_ZONE_SHADER, NV_GPUVA_BLK_FREE};
    alloc->blocks[1] = {NV_GA107_GPUVA_POOL_CMD_BASE, NV_GA107_GPUVA_POOL_CMD_SIZE, 0ull,
                        NV_GPUVA_ZONE_POOL_CMD, NV_GPUVA_BLK_FREE};
    alloc->blocks[2] = {NV_GA107_GPUVA_SURFACE_BASE, surfSize, 0ull,
                        NV_GPUVA_ZONE_SURFACE, NV_GPUVA_BLK_FREE};
    alloc->blockCount = 3u;
    alloc->virtualLimit = virtualLimit;
    alloc->totalFreeBytes = NV_GA107_GPUVA_SHADER_SIZE + NV_GA107_GPUVA_POOL_CMD_SIZE + surfSize;
    alloc->initialized = true;
    return NV_GPUVA610_OK;
}

// Allocate a 40-bit aligned GPU VA inside the requested zone with a trailing 64 KiB guard gap.
static inline NVGa107GpuVaStatus610 nvGa107GpuVaAlloc610(
    NVGa107GpuVaAllocator610 *alloc,
    NVGa107GpuVaZone610 zone,
    NVGspWprU64 requestedBytes,
    NVGspWprU64 alignmentBytes,
    NVGspWprU64 *vaOut,
    NVGspWprU64 *alignedBytesOut)
{
    if (!alloc || !vaOut || !alignedBytesOut) return NV_GPUVA610_ERR_ARGUMENT;
    *vaOut = 0ull;
    *alignedBytesOut = 0ull;
    if (!alloc->initialized) return NV_GPUVA610_ERR_STATE;
    if (static_cast<NVU32>(zone) >= static_cast<NVU32>(NV_GPUVA_ZONE_COUNT) || !requestedBytes)
        return NV_GPUVA610_ERR_ARGUMENT;

    const NVGspWprU64 align = alignmentBytes ? alignmentBytes : NV_GA107_GPUVA_MIN_ALIGN;
    if ((align & (align - 1ull)) != 0ull || align < NV_GA107_GPUVA_MIN_ALIGN ||
        align > 0x40000000ull)
        return NV_GPUVA610_ERR_ARGUMENT;
    if (requestedBytes > NV_GA107_GPUVA_40BIT_LIMIT - NV_GA107_GPUVA_MIN_ALIGN - NV_GA107_GPUVA_GUARD_BYTES)
        return NV_GPUVA610_ERR_ARGUMENT;

    const NVGspWprU64 usable = (requestedBytes + NV_GA107_GPUVA_MIN_ALIGN - 1ull) &
                               ~(NV_GA107_GPUVA_MIN_ALIGN - 1ull);
    const NVGspWprU64 totalWithGuard = usable + NV_GA107_GPUVA_GUARD_BYTES;

    for (NVU32 i = 0u; i < alloc->blockCount; ++i) {
        if (alloc->blocks[i].zone != zone || alloc->blocks[i].state != NV_GPUVA_BLK_FREE)
            continue;
        const NVGspWprU64 blkBase = alloc->blocks[i].base;
        const NVGspWprU64 blkEnd = blkBase + alloc->blocks[i].size;
        const NVGspWprU64 cand = (blkBase + align - 1ull) & ~(align - 1ull);
        if (cand < blkBase || cand >= blkEnd || totalWithGuard > blkEnd - cand) continue;
        if (cand + usable > NV_GA107_GPUVA_40BIT_LIMIT) continue;

        const NVGspWprU64 lead = cand - blkBase;
        const NVGspWprU64 trail = blkEnd - (cand + totalWithGuard);
        const NVU32 extra = (lead ? 1u : 0u) + (trail ? 1u : 0u);
        if (alloc->blockCount + extra > NV_GA107_GPUVA_MAX_BLOCKS)
            return NV_GPUVA610_ERR_TABLE_FULL;

        if (extra > 0u) {
            for (NVU32 j = alloc->blockCount + extra - 1u; j >= i + extra; --j)
                alloc->blocks[j] = alloc->blocks[j - extra];
            alloc->blockCount += extra;
        }
        NVU32 cur = i;
        if (lead) {
            alloc->blocks[cur++] = {blkBase, lead, 0ull, zone, NV_GPUVA_BLK_FREE};
        }
        alloc->blocks[cur++] = {cand, totalWithGuard, usable, zone, NV_GPUVA_BLK_ALLOCATED};
        if (trail) {
            alloc->blocks[cur] = {cand + totalWithGuard, trail, 0ull, zone, NV_GPUVA_BLK_FREE};
        }
        alloc->totalFreeBytes -= totalWithGuard;
        alloc->allocatedBytes += usable;
        *vaOut = cand;
        *alignedBytesOut = usable;
        return NV_GPUVA610_OK;
    }
    return NV_GPUVA610_ERR_NO_SPACE;
}

static inline NVGa107GpuVaStatus610 nvGa107GpuVaQuarantine610(
    NVGa107GpuVaAllocator610 *alloc, NVGspWprU64 gpuVa)
{
    if (!alloc) return NV_GPUVA610_ERR_ARGUMENT;
    if (!alloc->initialized) return NV_GPUVA610_ERR_STATE;
    for (NVU32 i = 0u; i < alloc->blockCount; ++i) {
        if (alloc->blocks[i].base == gpuVa) {
            if (alloc->blocks[i].state == NV_GPUVA_BLK_QUARANTINED) return NV_GPUVA610_OK;
            if (alloc->blocks[i].state != NV_GPUVA_BLK_ALLOCATED) return NV_GPUVA610_ERR_NOT_FOUND;
            alloc->blocks[i].state = NV_GPUVA_BLK_QUARANTINED;
            alloc->allocatedBytes -= alloc->blocks[i].usableBytes;
            alloc->quarantinedBytes += alloc->blocks[i].usableBytes;
            return NV_GPUVA610_OK;
        }
    }
    return NV_GPUVA610_ERR_NOT_FOUND;
}

static inline NVGa107GpuVaStatus610 nvGa107GpuVaUnquarantine610(
    NVGa107GpuVaAllocator610 *alloc, NVGspWprU64 gpuVa)
{
    if (!alloc) return NV_GPUVA610_ERR_ARGUMENT;
    if (!alloc->initialized) return NV_GPUVA610_ERR_STATE;
    for (NVU32 i = 0u; i < alloc->blockCount; ++i) {
        if (alloc->blocks[i].base == gpuVa) {
            if (alloc->blocks[i].state == NV_GPUVA_BLK_ALLOCATED) return NV_GPUVA610_OK;
            if (alloc->blocks[i].state != NV_GPUVA_BLK_QUARANTINED) return NV_GPUVA610_ERR_NOT_FOUND;
            alloc->blocks[i].state = NV_GPUVA_BLK_ALLOCATED;
            alloc->quarantinedBytes -= alloc->blocks[i].usableBytes;
            alloc->allocatedBytes += alloc->blocks[i].usableBytes;
            return NV_GPUVA610_OK;
        }
    }
    return NV_GPUVA610_ERR_NOT_FOUND;
}

static inline NVGa107GpuVaStatus610 nvGa107GpuVaFree610(
    NVGa107GpuVaAllocator610 *alloc, NVGspWprU64 gpuVa)
{
    if (!alloc) return NV_GPUVA610_ERR_ARGUMENT;
    if (!alloc->initialized) return NV_GPUVA610_ERR_STATE;
    for (NVU32 i = 0u; i < alloc->blockCount; ++i) {
        if (alloc->blocks[i].base != gpuVa) continue;
        if (alloc->blocks[i].state == NV_GPUVA_BLK_QUARANTINED)
            return NV_GPUVA610_ERR_QUARANTINED;
        if (alloc->blocks[i].state != NV_GPUVA_BLK_ALLOCATED)
            return NV_GPUVA610_ERR_NOT_FOUND;

        alloc->allocatedBytes -= alloc->blocks[i].usableBytes;
        alloc->totalFreeBytes += alloc->blocks[i].size;
        alloc->blocks[i].usableBytes = 0ull;
        alloc->blocks[i].state = NV_GPUVA_BLK_FREE;

        // Coalesce with adjacent FREE blocks in the SAME zone!
        if (i + 1u < alloc->blockCount &&
            alloc->blocks[i + 1u].zone == alloc->blocks[i].zone &&
            alloc->blocks[i + 1u].state == NV_GPUVA_BLK_FREE &&
            alloc->blocks[i].base + alloc->blocks[i].size == alloc->blocks[i + 1u].base) {
            alloc->blocks[i].size += alloc->blocks[i + 1u].size;
            for (NVU32 j = i + 1u; j + 1u < alloc->blockCount; ++j)
                alloc->blocks[j] = alloc->blocks[j + 1u];
            --alloc->blockCount;
        }
        if (i > 0u &&
            alloc->blocks[i - 1u].zone == alloc->blocks[i].zone &&
            alloc->blocks[i - 1u].state == NV_GPUVA_BLK_FREE &&
            alloc->blocks[i - 1u].base + alloc->blocks[i - 1u].size == alloc->blocks[i].base) {
            alloc->blocks[i - 1u].size += alloc->blocks[i].size;
            for (NVU32 j = i; j + 1u < alloc->blockCount; ++j)
                alloc->blocks[j] = alloc->blocks[j + 1u];
            --alloc->blockCount;
        }
        return NV_GPUVA610_OK;
    }
    return NV_GPUVA610_ERR_NOT_FOUND;
}

// Allocate a fixed 40-bit GPU VA from `alloc`, register physical backing via
// ALLOC_MEMORY (fn=4), and map it at that exact 40-bit VA via MAP_MEMORY_DMA
// (fn=14) with NVOS46_FLAGS_DMA_OFFSET_FIXED. Rolls back VA on any failure!
static inline NVGspRm610Status nvGa107AllocAndMapFixedGpuVa610(
    NVGa107GpuVaAllocator610 *alloc,
    NVGa107GpuVaZone610 zone,
    NVGspWprU64 alignmentBytes,
    NVU32 accessMode,
    NVU32 pageSizeMode,
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    unsigned char *allocReqBuf, NVU32 allocReqCap,
    NVGspRmBootstrap610Workspace *ws,
    const NVGspAllocMemoryList610Input *allocIn,
    NVU32 hDma,
    NVGspMapToGpuVaResult610 *out)
{
    if (!alloc || !allocIn || !out) return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};
    NVGspWprU64 fixedVa = 0ull, alignedBytes = 0ull;
    const auto vst = nvGa107GpuVaAlloc610(alloc, zone, allocIn->length, alignmentBytes,
                                         &fixedVa, &alignedBytes);
    if (vst != NV_GPUVA610_OK) return NV_GSP_RM610_ERR_SIZE;

    const NVU32 mapFlags = nvGa107MakeFixedMapDmaFlags610(accessMode, pageSizeMode);
    const auto st = nvGspMapMemoryToGpuVa610(
        session, io, timing, budget, shared, sharedCapacity,
        allocReqBuf, allocReqCap, ws, allocIn, hDma, mapFlags, fixedVa, out);
    if (st != NV_GSP_RM610_OK) {
        (void)nvGa107GpuVaFree610(alloc, fixedVa);
        return st;
    }
    if (out->mapping.gpuVa != fixedVa || out->mapping.gpuVa + alignedBytes > NV_GA107_GPUVA_40BIT_LIMIT) {
        // Guard against misbehaving firmware returning an out-of-range VA!
        NVGspRmTeardown610Result td = {};
        (void)nvGspUnmapAndFreeMemory610(
            session, io, timing, budget, shared, sharedCapacity, ws, &out->mapping, 0u, &td);
        (void)nvGa107GpuVaFree610(alloc, fixedVa);
        return NV_GSP_RM610_ERR_WIRE_FORMAT;
    }
    return NV_GSP_RM610_OK;
}

#endif // NV_GA107_GPU_VA_ALLOCATOR610_HPP
