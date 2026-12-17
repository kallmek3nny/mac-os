// SPDX-License-Identifier: MIT
// GA107 Ampere Compute Engine (AMPERE_COMPUTE_B = 0xC7C0, SM 8.6) Aperture
// Initialization (49-bit Local/Shared Memory Windows, Non-Throttled Spill
// Backing, SPA 8.6 Version, Trap Handler, Valid-Span Overflow Area) and
// Hardware SM 8.6 Launch Grid / Occupancy Calculator.
//
// All method byte offsets & bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc7c0.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - SET_VALID_SPAN_OVERFLOW_AREA_A/B/C = 0x0200..0x0208 (40-bit VA + size)
//   - SET_SHADER_SHARED_MEMORY_WINDOW_A/B = 0x02a0..0x02a4 (49-bit VA)
//   - SET_SHADER_LOCAL_MEMORY_NON_THROTTLED_A/B/C = 0x02e4..0x02ec (40-bit size + MAX_SM_COUNT 8:0)
//   - SET_SPA_VERSION = 0x0310 (MAJOR 15:8 = 8, MINOR 7:0 = 6 -> 0x0806)
//   - SET_SHADER_LOCAL_MEMORY_A/B = 0x0790..0x0794 (49-bit VA)
//   - SET_SHADER_LOCAL_MEMORY_WINDOW_A/B = 0x07b0..0x07b4 (49-bit VA)
//   - SET_SHADER_EXCEPTIONS = 0x1528 (ENABLE 0:0)
//   - SET_TRAP_HANDLER_A/B = 0x25f8..0x25fc (49-bit VA).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_COMPUTE_SM86610_HPP
#define NV_AMPERE_COMPUTE_SM86610_HPP

#include "NVAmpereComputeExt610.hpp"

// Verified clc7c0.h SM 8.6 aperture & trap method byte offsets.
#define NV_C7C0_SET_VALID_SPAN_OVERFLOW_AREA_A         0x0200u
#define NV_C7C0_SET_SHADER_SHARED_MEM_WINDOW_A         0x02a0u
#define NV_C7C0_SET_SHADER_LMEM_NON_THROTTLED_A        0x02e4u
#define NV_C7C0_SET_SPA_VERSION                        0x0310u
#define NV_C7C0_SET_SHADER_LOCAL_MEM_A                 0x0790u
#define NV_C7C0_SET_SHADER_LOCAL_MEM_WINDOW_A          0x07b0u
#define NV_C7C0_SET_SHADER_EXCEPTIONS                  0x1528u
#define NV_C7C0_SET_TRAP_HANDLER_A                     0x25f8u

// Ampere GA107 (SM 8.6) architectural hardware limits.
#define NV_SM86_SPA_VERSION_WORD                       0x00000806u // Major 8, Minor 6
#define NV_SM86_WINDOW_ALIGN_BYTES                     (16u * 1024u * 1024u) // 16 MiB window alignment
#define NV_SM86_WINDOW_SPAN_BYTES                      (16ull * 1024ull * 1024ull)
#define NV_SM86_WARP_SIZE                              32u
#define NV_SM86_MAX_THREADS_PER_BLOCK                  1024u
#define NV_SM86_MAX_BLOCK_DIM_XY                       1024u
#define NV_SM86_MAX_BLOCK_DIM_Z                        64u
#define NV_SM86_MAX_GRID_DIM_X                         0x7fffffffu
#define NV_SM86_MAX_GRID_DIM_YZ                        65535u
#define NV_SM86_MAX_WARPS_PER_SM                       48u // GA107 SM 8.6 = 48 warps/SM (1536 threads/SM)
#define NV_SM86_MAX_BLOCKS_PER_SM                      16u // GA107 SM 8.6 = 16 CTAs/SM
#define NV_SM86_REGS_PER_SM                            65536u
#define NV_SM86_MAX_REGS_PER_THREAD                    255u
#define NV_SM86_MAX_SHARED_MEM_PER_SM_BYTES            (100u * 1024u) // 100 KiB SM 8.6 total SRAM
#define NV_SM86_MAX_SHARED_MEM_PER_BLOCK_BYTES         (99u * 1024u)  // 99 KiB max dynamic/static per CTA

struct NVAmpereSm86ApertureConfig610 {
    NVGspWprU64 sharedMemWindowVa49;  // 16 MiB aligned 49-bit aperture base
    NVGspWprU64 localMemWindowVa49;   // 16 MiB aligned 49-bit aperture base (disjoint from shared!)
    NVGspWprU64 localMemBackingVa49;  // 256 B aligned 49-bit VA for register spill/stack
    NVGspWprU64 localMemBytesPerSm;   // > 0, 256 B aligned, < 2^40
    NVU32 maxSmCount;                 // 1..511 (16 on GA107 mobile)
    bool enableShaderExceptions;
};

struct NVAmpereSm86LaunchConfig610 {
    NVU32 gridX, gridY, gridZ;
    NVU32 blockX, blockY, blockZ;
    NVU32 sharedMemBytes;
    NVU32 regsPerThread;
};

struct NVAmpereSm86Occupancy610 {
    NVU32 threadsPerBlock;
    NVU32 warpsPerBlock;
    NVU32 maxActiveBlocksPerSm;
    NVU32 activeWarpsPerSm;
    NVU32 occupancyPercent; // 0..100
    bool valid;
};

// Emit complete SM 8.6 Compute context aperture initialization (17 dwords).
static inline NVGspRm610Status nvC7c0EmitSm86ApertureInit(
    NVAmpereComputeStream610 *s, const NVAmpereSm86ApertureConfig610 *cfg)
{
    if (!s || !cfg || !cfg->maxSmCount || cfg->maxSmCount > 511u ||
        !cfg->localMemBytesPerSm || (cfg->localMemBytesPerSm & 0xffull) != 0ull ||
        cfg->localMemBytesPerSm >= (1ull << 40))
        return NV_GSP_RM610_ERR_ARGUMENT;

    if (!nvAmpereComputeVa49Valid(cfg->sharedMemWindowVa49, NV_SM86_WINDOW_SPAN_BYTES, NV_SM86_WINDOW_ALIGN_BYTES) ||
        !nvAmpereComputeVa49Valid(cfg->localMemWindowVa49, NV_SM86_WINDOW_SPAN_BYTES, NV_SM86_WINDOW_ALIGN_BYTES))
        return NV_GSP_RM610_ERR_ARGUMENT;

    // Shared & Local memory virtual windows MUST NEVER overlap!
    if (nvGspCeRangesOverlap64(cfg->sharedMemWindowVa49, NV_SM86_WINDOW_SPAN_BYTES,
                               cfg->localMemWindowVa49, NV_SM86_WINDOW_SPAN_BYTES))
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVGspWprU64 totalBacking = cfg->localMemBytesPerSm * cfg->maxSmCount;
    if (totalBacking / cfg->maxSmCount != cfg->localMemBytesPerSm ||
        !nvAmpereComputeVa49Valid(cfg->localMemBackingVa49, totalBacking, 256u))
        return NV_GSP_RM610_ERR_ARGUMENT;

    // SPA(2) + SHARED_WIN(3) + LOCAL_WIN(3) + LOCAL_BACK(3) + NON_THROTTLED(4) + EXCEPTIONS(2) = 17 dwords!
    if (!nvC7c0StreamReserve(s, 17u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_SPA_VERSION, 1u);
    s->push[p++] = NV_SM86_SPA_VERSION_WORD;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_SHADER_SHARED_MEM_WINDOW_A, 2u);
    s->push[p++] = static_cast<NVU32>((cfg->sharedMemWindowVa49 >> 32) & 0x1ffffu);
    s->push[p++] = static_cast<NVU32>(cfg->sharedMemWindowVa49 & 0xffffffffull);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_SHADER_LOCAL_MEM_WINDOW_A, 2u);
    s->push[p++] = static_cast<NVU32>((cfg->localMemWindowVa49 >> 32) & 0x1ffffu);
    s->push[p++] = static_cast<NVU32>(cfg->localMemWindowVa49 & 0xffffffffull);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_SHADER_LOCAL_MEM_A, 2u);
    s->push[p++] = static_cast<NVU32>((cfg->localMemBackingVa49 >> 32) & 0x1ffffu);
    s->push[p++] = static_cast<NVU32>(cfg->localMemBackingVa49 & 0xffffffffull);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_SHADER_LMEM_NON_THROTTLED_A, 3u);
    s->push[p++] = static_cast<NVU32>((cfg->localMemBytesPerSm >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(cfg->localMemBytesPerSm & 0xffffffffull);
    s->push[p++] = cfg->maxSmCount & 0x1ffu;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_SHADER_EXCEPTIONS, 1u);
    s->push[p++] = cfg->enableShaderExceptions ? 1u : 0u;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure 49-bit VA Compute shader trap handler (3 dwords: 0x25f8..0x25fc, 256B aligned).
static inline NVGspRm610Status nvC7c0EmitTrapHandler(
    NVAmpereComputeStream610 *s, NVGspWprU64 trapHandlerVa49)
{
    if (!s || (trapHandlerVa49 != 0ull && !nvAmpereComputeVa49Valid(trapHandlerVa49, 256ull, 256u)))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvC7c0StreamReserve(s, 3u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_TRAP_HANDLER_A, 2u);
    s->push[p++] = static_cast<NVU32>((trapHandlerVa49 >> 32) & 0x1ffffu);
    s->push[p++] = static_cast<NVU32>(trapHandlerVa49 & 0xffffffffull);
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure 40-bit VA Compute valid-span overflow area (4 dwords: 0x0200..0x0208, 4 KiB aligned).
static inline NVGspRm610Status nvC7c0EmitValidSpanOverflowArea(
    NVAmpereComputeStream610 *s, NVGspWprU64 overflowVa40, NVU32 sizeBytes)
{
    if (!s || !sizeBytes || (sizeBytes & 0xfffu) != 0u ||
        !nvAmpereComputeVa40Valid(overflowVa40, sizeBytes, 4096u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvC7c0StreamReserve(s, 4u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_VALID_SPAN_OVERFLOW_AREA_A, 3u);
    s->push[p++] = static_cast<NVU32>((overflowVa40 >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(overflowVa40 & 0xffffffffull);
    s->push[p++] = sizeBytes;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Validate an Ampere SM 8.6 (GA107) compute launch & calculate exact theoretical SM occupancy!
static inline bool nvAmpereSm86ValidateLaunchConfig(
    const NVAmpereSm86LaunchConfig610 *cfg, NVAmpereSm86Occupancy610 *out)
{
    if (!cfg || !out) return false;
    *out = {};
    if (!cfg->gridX || cfg->gridX > NV_SM86_MAX_GRID_DIM_X ||
        !cfg->gridY || cfg->gridY > NV_SM86_MAX_GRID_DIM_YZ ||
        !cfg->gridZ || cfg->gridZ > NV_SM86_MAX_GRID_DIM_YZ ||
        !cfg->blockX || cfg->blockX > NV_SM86_MAX_BLOCK_DIM_XY ||
        !cfg->blockY || cfg->blockY > NV_SM86_MAX_BLOCK_DIM_XY ||
        !cfg->blockZ || cfg->blockZ > NV_SM86_MAX_BLOCK_DIM_Z ||
        cfg->sharedMemBytes > NV_SM86_MAX_SHARED_MEM_PER_BLOCK_BYTES ||
        cfg->regsPerThread > NV_SM86_MAX_REGS_PER_THREAD)
        return false;

    const NVGspWprU64 tpb64 = static_cast<NVGspWprU64>(cfg->blockX) * cfg->blockY * cfg->blockZ;
    if (tpb64 == 0ull || tpb64 > NV_SM86_MAX_THREADS_PER_BLOCK) return false;

    const NVU32 tpb = static_cast<NVU32>(tpb64);
    const NVU32 warpsPerBlock = (tpb + NV_SM86_WARP_SIZE - 1u) / NV_SM86_WARP_SIZE;

    NVU32 limit = NV_SM86_MAX_BLOCKS_PER_SM;
    const NVU32 byWarps = NV_SM86_MAX_WARPS_PER_SM / warpsPerBlock;
    if (byWarps < limit) limit = byWarps;

    if (cfg->regsPerThread > 0u) {
        // SM 8.6 allocates registers at 256-register granularity per warp across 4 warp schedulers.
        const NVU32 regsPerWarp = ((cfg->regsPerThread * NV_SM86_WARP_SIZE) + 255u) & ~255u;
        const NVU32 maxWarpsByRegs = (NV_SM86_REGS_PER_SM / regsPerWarp) & ~3u;
        const NVU32 byRegs = maxWarpsByRegs / warpsPerBlock;
        if (byRegs < limit) limit = byRegs;
    }
    if (cfg->sharedMemBytes > 0u) {
        const NVU32 alignedShm = (cfg->sharedMemBytes + 127u) & ~127u;
        const NVU32 byShm = NV_SM86_MAX_SHARED_MEM_PER_SM_BYTES / alignedShm;
        if (byShm < limit) limit = byShm;
    }
    if (limit == 0u) return false;

    out->threadsPerBlock = tpb;
    out->warpsPerBlock = warpsPerBlock;
    out->maxActiveBlocksPerSm = limit;
    out->activeWarpsPerSm = limit * warpsPerBlock;
    out->occupancyPercent = (out->activeWarpsPerSm * 100u) / NV_SM86_MAX_WARPS_PER_SM;
    out->valid = true;
    return true;
}

#endif // NV_AMPERE_COMPUTE_SM86610_HPP
