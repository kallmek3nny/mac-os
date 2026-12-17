// SPDX-License-Identifier: MIT
// GA107 610.57.04 Per-Allocation Surface/Memory RM_CONTROL Operations
// (NV04_MEMORY = 0x0041): Per-Surface GPU L2 Cache Flush, Backing Page-Size
// Verification, Framebuffer Compression Coverage & Acquire/Release, and
// Allocation Owner Tagging (SET_TAG / GET_TAG).
//
// All command IDs, LP64 struct sizes, and field offsets verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/ctrl0041.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV0041_CTRL_CMD_GET_SURFACE_COMPRESSION_COVERAGE (0x00410112): 16 B (hSubDevice, lineMin, lineMax, format)
//   - NV0041_CTRL_CMD_SURFACE_FLUSH_GPU_CACHE          (0x00410116): 4 B  (flags: bit0=WB, bit1=INV)
//   - NV0041_CTRL_CMD_GET_MEM_PAGE_SIZE                (0x00410118): 8 B  (pageSize @ 0)
//   - NV0041_CTRL_CMD_UPDATE_SURFACE_COMPRESSION       (0x00410119): 1 B  (bRelease @ 0)
//   - NV0041_CTRL_CMD_SET_TAG                          (0x00410120): 4 B  (tag @ 0)
//   - NV0041_CTRL_CMD_GET_TAG                          (0x00410121): 4 B  (tag @ 0).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_SURFACE_MEM_CTRL610_HPP
#define NV_GA107_SURFACE_MEM_CTRL610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 NV0041 RM_CONTROL command IDs.
#define NV0041_CTRL_CMD_GET_SURFACE_COMP_COVERAGE_610      0x00410112u
#define NV0041_CTRL_CMD_SURFACE_FLUSH_GPU_CACHE_610        0x00410116u
#define NV0041_CTRL_CMD_GET_MEM_PAGE_SIZE_610              0x00410118u
#define NV0041_CTRL_CMD_UPDATE_SURFACE_COMP_610            0x00410119u
#define NV0041_CTRL_CMD_SET_TAG_610                        0x00410120u
#define NV0041_CTRL_CMD_GET_TAG_610                        0x00410121u

// Verified LP64 wire payload sizes.
#define NV_GA107_SURF_COMP_COV_PARAMS_BYTES                16u
#define NV_GA107_SURF_FLUSH_CACHE_PARAMS_BYTES             4u
#define NV_GA107_MEM_PAGE_SIZE_PARAMS_BYTES                8u
#define NV_GA107_SURF_UPDATE_COMP_PARAMS_BYTES             1u
#define NV_GA107_MEM_TAG_PARAMS_BYTES                      4u

// Verified NV0041_CTRL_SURFACE_FLUSH_GPU_CACHE flags.
#define NV_GA107_SURF_FLUSH_WRITE_BACK_BIT                 (1u << 0)
#define NV_GA107_SURF_FLUSH_INVALIDATE_BIT                 (1u << 1)

struct NVGa107SurfaceCompressionInfo610 {
    NVU32 lineMin;
    NVU32 lineMax;
    NVU32 format;
    bool hasCompressionTags;
    bool valid;
};

static inline bool nvGa107PageSizeValid(NVGspWprU64 sz)
{
    return sz >= 4096ull && sz <= (512ull * 1024ull * 1024ull) && (sz & (sz - 1ull)) == 0ull;
}

// Per-allocation GPU L2 cache write-back and/or invalidate (0x00410116, 4 B on hMemory).
static inline NVGspRm610Status nvGa107SurfaceFlushGpuCache610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hMemory,
    bool writeBack, bool invalidate,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !hClient || !hMemory || (!writeBack && !invalidate) ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 fl = (writeBack ? NV_GA107_SURF_FLUSH_WRITE_BACK_BIT : 0u) |
                     (invalidate ? NV_GA107_SURF_FLUSH_INVALIDATE_BIT : 0u);
    unsigned char inBuf[NV_GA107_SURF_FLUSH_CACHE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_SURF_FLUSH_CACHE_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, fl);
    const NVGspRmControl610Request req = {
        hClient, hMemory, NV0041_CTRL_CMD_SURFACE_FLUSH_GPU_CACHE_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Query backing page size (4K / 64K / 2M / 512M) of an RM memory handle (0x00410118, 8 B).
static inline NVGspRm610Status nvGa107MemQueryPageSize610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hMemory,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGspWprU64 *pageSizeOut)
{
    if (!session || !hClient || !hMemory || !io || !timing || !budget || !shared || !ws || !pageSizeOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *pageSizeOut = 0ull;

    unsigned char inBuf[NV_GA107_MEM_PAGE_SIZE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_MEM_PAGE_SIZE_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        hClient, hMemory, NV0041_CTRL_CMD_GET_MEM_PAGE_SIZE_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVGspWprU64 pg = static_cast<NVGspWprU64>(nvGspRm610Get32(outBuf + 0u)) |
                           (static_cast<NVGspWprU64>(nvGspRm610Get32(outBuf + 4u)) << 32);
    if (!nvGa107PageSizeValid(pg)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    *pageSizeOut = pg;
    return NV_GSP_RM610_OK;
}

// Query GDDR6 framebuffer compression-tag coverage (0x00410112, 16 B on hMemory).
static inline NVGspRm610Status nvGa107SurfaceQueryCompression610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hSubdevice, NVU32 hMemory,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107SurfaceCompressionInfo610 *out)
{
    if (!session || !hClient || !hMemory || !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_SURF_COMP_COV_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_SURF_COMP_COV_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, hSubdevice);
    const NVGspRmControl610Request req = {
        hClient, hMemory, NV0041_CTRL_CMD_GET_SURFACE_COMP_COVERAGE_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->lineMin = nvGspRm610Get32(outBuf + 4u);
    out->lineMax = nvGspRm610Get32(outBuf + 8u);
    out->format  = nvGspRm610Get32(outBuf + 12u);
    if (out->format != 0u && out->lineMax < out->lineMin) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->hasCompressionTags = (out->format != 0u);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Acquire (releaseTags=false) or release (releaseTags=true) surface compression (0x00410119, 1 B).
static inline NVGspRm610Status nvGa107SurfaceUpdateCompression610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hMemory, bool releaseTags,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !hClient || !hMemory || !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_SURF_UPDATE_COMP_PARAMS_BYTES] = {static_cast<unsigned char>(releaseTags ? 1u : 0u)};
    unsigned char outBuf[NV_GA107_SURF_UPDATE_COMP_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        hClient, hMemory, NV0041_CTRL_CMD_UPDATE_SURFACE_COMP_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Set & get 32-bit owner/debug tag on an RM memory allocation (0x00410120 / 0x00410121, 4 B).
static inline NVGspRm610Status nvGa107MemSetTag610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hMemory, NVU32 tag,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !hClient || !hMemory || !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_MEM_TAG_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_MEM_TAG_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, tag);
    const NVGspRmControl610Request req = {
        hClient, hMemory, NV0041_CTRL_CMD_SET_TAG_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

static inline NVGspRm610Status nvGa107MemGetTag610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hMemory,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 *tagOut)
{
    if (!session || !hClient || !hMemory || !io || !timing || !budget || !shared || !ws || !tagOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *tagOut = 0u;

    unsigned char inBuf[NV_GA107_MEM_TAG_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_MEM_TAG_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        hClient, hMemory, NV0041_CTRL_CMD_GET_TAG_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    *tagOut = nvGspRm610Get32(outBuf + 0u);
    return NV_GSP_RM610_OK;
}

#endif // NV_GA107_SURFACE_MEM_CTRL610_HPP
