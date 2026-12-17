// SPDX-License-Identifier: MIT
// GA107 610.57.04 GPU L2 / Framebuffer Cache Flush & Invalidation, L2 Mode
// Inspection, Live GDDR6 FB Region Map & FBP/LTC/LTS Cache Topology over
// RM_CONTROL (fn = 2).
//
// All command IDs, LP64 struct sizes, and field offsets verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/ctrl2080/ctrl2080fb.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV2080_CTRL_CMD_FB_FLUSH_GPU_CACHE     (0x2080130e): 4024 B
//       addressArray[500] @ 0, addressArraySize @ 4000, addressAlign @ 4004,
//       memBlockSizeBytes @ 4008, flags @ 4016
//   - NV2080_CTRL_CMD_FB_GET_GPU_CACHE_INFO  (0x20801315): 16 B
//       powerState @ 0, writeMode @ 4, bypassMode @ 8, rcmState @ 12
//   - NV2080_CTRL_CMD_FB_GET_FB_REGION_INFO  (0x20801320): 904 B
//       numFBRegions @ 0, fbRegion[16] @ 8 (56 B each: base@0, limit@8, reserved@16,
//       performance@24, supportCompressed@28, supportISO@29, bProtected@30, regionTag@52)
//   - NV2080_CTRL_CMD_FB_GET_LTC_INFO_FOR_FBP(0x20801328): 20 B
//       fbpIndex @ 0, ltcMask @ 4, ltcCount @ 8, ltsMask @ 12, ltsCount @ 16.
//
// Stack-safe: uses caller-owned NVGa107FbCacheFlushWorkspace610 for the 4024-byte
// cache-flush wire payload so macOS kernel stack frames remain small!
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_FB_CACHE_FLUSH610_HPP
#define NV_GA107_FB_CACHE_FLUSH610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 NV2080 FB RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_FB_FLUSH_GPU_CACHE_610             0x2080130eu
#define NV2080_CTRL_CMD_FB_GET_GPU_CACHE_INFO_610          0x20801315u
#define NV2080_CTRL_CMD_FB_GET_FB_REGION_INFO_610          0x20801320u
#define NV2080_CTRL_CMD_FB_GET_LTC_INFO_FOR_FBP_610        0x20801328u

// Verified LP64 wire payload sizes & limits.
#define NV_GA107_FB_FLUSH_MAX_ADDRESSES                    500u
#define NV_GA107_FB_FLUSH_PARAMS_BYTES                     4024u
#define NV_GA107_FB_CACHE_INFO_PARAMS_BYTES                16u
#define NV_GA107_FB_REGION_ENTRY_BYTES                     56u
#define NV_GA107_FB_REGION_MAX_ENTRIES                     16u
#define NV_GA107_FB_REGION_INFO_PARAMS_BYTES               904u
#define NV_GA107_FB_LTC_INFO_PARAMS_BYTES                  20u
#define NV_GA107_FB_MAX_FBPS                               8u

// Verified ctrl2080fb.h FLUSH_GPU_CACHE flag bitfields.
#define NV_GA107_FB_FLUSH_APERTURE_VIDMEM                  0u
#define NV_GA107_FB_FLUSH_APERTURE_SYSMEM                  1u
#define NV_GA107_FB_FLUSH_APERTURE_PEER                    2u
#define NV_GA107_FB_FLUSH_FLAG_WRITE_BACK                  (1u << 2)
#define NV_GA107_FB_FLUSH_FLAG_INVALIDATE                  (1u << 3)
#define NV_GA107_FB_FLUSH_FLAG_MODE_FULL_CACHE             (1u << 4)
#define NV_GA107_FB_FLUSH_FLAG_FB_FLUSH                    (1u << 5)

// Verified ctrl2080fb.h region tags.
#define NV_GA107_FB_REGION_TAG_NONE                        0u
#define NV_GA107_FB_REGION_TAG_GSP_CARVEOUT                1u

// Off-stack workspace for 4024-byte NV2080_CTRL_FB_FLUSH_GPU_CACHE_PARAMS!
struct NVGa107FbCacheFlushWorkspace610 {
    unsigned char inBuf[NV_GA107_FB_FLUSH_PARAMS_BYTES];
    unsigned char outBuf[NV_GA107_FB_FLUSH_PARAMS_BYTES];
};

struct NVGa107GpuCacheInfo610 {
    NVU32 powerState; // 0 = ENABLED, 1 = DISABLED
    NVU32 writeMode;  // 0 = WRITETHROUGH, 1 = WRITEBACK
    NVU32 bypassMode; // 0 = DISABLED (normal caching), 1 = ENABLED
    NVU32 rcmState;   // 0 = FULL, 2 = REDUCED, 3 = ZERO_CACHE
    bool l2EnabledAndCaching;
    bool valid;
};

struct NVGa107FbRegionEntry610 {
    NVGspWprU64 base;
    NVGspWprU64 limit;
    NVGspWprU64 sizeBytes;
    NVGspWprU64 reservedBytes;
    NVU32 performance;
    NVU32 regionTag;
    bool supportCompressed;
    bool supportIso;
    bool isProtected;
};

struct NVGa107FbRegionMap610 {
    NVU32 regionCount;
    NVGa107FbRegionEntry610 regions[NV_GA107_FB_REGION_MAX_ENTRIES];
    NVGspWprU64 totalUsableBytes;
    NVGspWprU64 totalReservedBytes;
    NVGspWprU64 gspCarveoutBytes;
    bool valid;
};

struct NVGa107FbLtcTopology610 {
    NVU32 fbpMask;
    NVU32 fbpCount;
    NVU32 totalLtcCount;
    NVU32 totalLtsCount;
    NVU32 ltcCountPerFbp[NV_GA107_FB_MAX_FBPS];
    NVU32 ltsCountPerFbp[NV_GA107_FB_MAX_FBPS];
    bool valid;
};

// Full-cache GPU L2 write-back / invalidate / FB_FLUSH (0x2080130e, FLUSH_MODE_FULL_CACHE).
static inline NVGspRm610Status nvGa107FbFlushGpuCacheFull610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 aperture, bool writeBack, bool invalidate, bool fbFlush,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107FbCacheFlushWorkspace610 *flushWs)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        aperture > NV_GA107_FB_FLUSH_APERTURE_PEER ||
        (!writeBack && !invalidate && !fbFlush) ||
        !io || !timing || !budget || !shared || !ws || !flushWs)
        return NV_GSP_RM610_ERR_ARGUMENT;

    *flushWs = {};
    NVU32 flags = (aperture & 0x3u) | NV_GA107_FB_FLUSH_FLAG_MODE_FULL_CACHE;
    if (writeBack)  flags |= NV_GA107_FB_FLUSH_FLAG_WRITE_BACK;
    if (invalidate) flags |= NV_GA107_FB_FLUSH_FLAG_INVALIDATE;
    if (fbFlush)    flags |= NV_GA107_FB_FLUSH_FLAG_FB_FLUSH;
    nvGspRm610Put32(flushWs->inBuf + 4016u, flags);

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FB_FLUSH_GPU_CACHE_610,
        NV_GSP_RM_RPC_FLAGS_NONE, flushWs->inBuf, sizeof(flushWs->inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, flushWs->outBuf, sizeof(flushWs->outBuf), &hdr, &rpc);
}

// Address-array GPU L2 cache flush for up to 500 physical blocks (0x2080130e).
static inline NVGspRm610Status nvGa107FbFlushGpuCacheAddresses610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 aperture, const NVGspWprU64 *addresses, NVU32 addressCount,
    NVU32 addressAlignShift, NVGspWprU64 blockSizeBytes,
    bool writeBack, bool invalidate, bool fbFlush,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107FbCacheFlushWorkspace610 *flushWs)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        aperture > NV_GA107_FB_FLUSH_APERTURE_PEER ||
        !addresses || !addressCount || addressCount > NV_GA107_FB_FLUSH_MAX_ADDRESSES ||
        !blockSizeBytes || (!writeBack && !invalidate && !fbFlush) ||
        !io || !timing || !budget || !shared || !ws || !flushWs)
        return NV_GSP_RM610_ERR_ARGUMENT;

    *flushWs = {};
    for (NVU32 i = 0u; i < addressCount; ++i) {
        nvGspRm610Put32(flushWs->inBuf + i * 8u + 0u, static_cast<NVU32>(addresses[i] & 0xffffffffull));
        nvGspRm610Put32(flushWs->inBuf + i * 8u + 4u, static_cast<NVU32>(addresses[i] >> 32));
    }
    nvGspRm610Put32(flushWs->inBuf + 4000u, addressCount);
    nvGspRm610Put32(flushWs->inBuf + 4004u, addressAlignShift);
    nvGspRm610Put32(flushWs->inBuf + 4008u, static_cast<NVU32>(blockSizeBytes & 0xffffffffull));
    nvGspRm610Put32(flushWs->inBuf + 4012u, static_cast<NVU32>(blockSizeBytes >> 32));
    NVU32 flags = (aperture & 0x3u); // FLUSH_MODE_ADDRESS_ARRAY = 0
    if (writeBack)  flags |= NV_GA107_FB_FLUSH_FLAG_WRITE_BACK;
    if (invalidate) flags |= NV_GA107_FB_FLUSH_FLAG_INVALIDATE;
    if (fbFlush)    flags |= NV_GA107_FB_FLUSH_FLAG_FB_FLUSH;
    nvGspRm610Put32(flushWs->inBuf + 4016u, flags);

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FB_FLUSH_GPU_CACHE_610,
        NV_GSP_RM_RPC_FLAGS_NONE, flushWs->inBuf, sizeof(flushWs->inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, flushWs->outBuf, sizeof(flushWs->outBuf), &hdr, &rpc);
}

// Query live GPU L2 cache power/write-back/bypass/RCM state (0x20801315).
static inline NVGspRm610Status nvGa107FbGetGpuCacheInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107GpuCacheInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_FB_CACHE_INFO_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FB_CACHE_INFO_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FB_GET_GPU_CACHE_INFO_610,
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

    out->powerState = nvGspRm610Get32(outBuf + 0u);
    out->writeMode  = nvGspRm610Get32(outBuf + 4u);
    out->bypassMode = nvGspRm610Get32(outBuf + 8u);
    out->rcmState   = nvGspRm610Get32(outBuf + 12u);
    out->l2EnabledAndCaching = (out->powerState == 0u && out->bypassMode == 0u && out->rcmState != 3u);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query live GDDR6 FB region map (0x20801320, 904 B) & compute usable/carveout totals.
static inline NVGspRm610Status nvGa107FbGetRegionInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107FbRegionMap610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_FB_REGION_INFO_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FB_REGION_INFO_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FB_GET_FB_REGION_INFO_610,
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

    const NVU32 n = nvGspRm610Get32(outBuf + 0u);
    if (!n || n > NV_GA107_FB_REGION_MAX_ENTRIES) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->regionCount = n;

    for (NVU32 i = 0u; i < n; ++i) {
        const unsigned char *e = outBuf + 8u + i * NV_GA107_FB_REGION_ENTRY_BYTES;
        NVGa107FbRegionEntry610 r = {};
        r.base = static_cast<NVGspWprU64>(nvGspRm610Get32(e + 0u)) |
                 (static_cast<NVGspWprU64>(nvGspRm610Get32(e + 4u)) << 32);
        r.limit = static_cast<NVGspWprU64>(nvGspRm610Get32(e + 8u)) |
                  (static_cast<NVGspWprU64>(nvGspRm610Get32(e + 12u)) << 32);
        r.reservedBytes = static_cast<NVGspWprU64>(nvGspRm610Get32(e + 16u)) |
                          (static_cast<NVGspWprU64>(nvGspRm610Get32(e + 20u)) << 32);
        if (r.limit < r.base) return NV_GSP_RM610_ERR_WIRE_FORMAT;
        r.sizeBytes = (r.limit - r.base) + 1ull;
        r.performance = nvGspRm610Get32(e + 24u);
        r.supportCompressed = (e[28u] != 0u);
        r.supportIso = (e[29u] != 0u);
        r.isProtected = (e[30u] != 0u);
        r.regionTag = nvGspRm610Get32(e + 52u);
        out->regions[i] = r;

        if (r.regionTag == NV_GA107_FB_REGION_TAG_GSP_CARVEOUT) {
            out->gspCarveoutBytes += r.sizeBytes;
        } else if (!r.isProtected) {
            out->totalUsableBytes += (r.sizeBytes > r.reservedBytes) ? (r.sizeBytes - r.reservedBytes) : 0ull;
            out->totalReservedBytes += r.reservedBytes;
        }
    }
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query live L2 Cache (LTC/LTS) slice topology across all enabled FBPs (0x20801328).
static inline NVGspRm610Status nvGa107FbGetLtcTopology610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 fbpMask,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107FbLtcTopology610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !fbpMask || (fbpMask & ~((1u << NV_GA107_FB_MAX_FBPS) - 1u)) != 0u ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};
    out->fbpMask = fbpMask;

    for (NVU32 f = 0u; f < NV_GA107_FB_MAX_FBPS; ++f) {
        if ((fbpMask & (1u << f)) == 0u) continue;
        unsigned char inBuf[NV_GA107_FB_LTC_INFO_PARAMS_BYTES] = {};
        unsigned char outBuf[NV_GA107_FB_LTC_INFO_PARAMS_BYTES] = {};
        inBuf[0u] = static_cast<unsigned char>(f);
        const NVGspRmControl610Request req = {
            core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FB_GET_LTC_INFO_FOR_FBP_610,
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

        const NVU32 ltcCnt = nvGspRm610Get32(outBuf + 8u);
        const NVU32 ltsCnt = nvGspRm610Get32(outBuf + 16u);
        out->ltcCountPerFbp[f] = ltcCnt;
        out->ltsCountPerFbp[f] = ltsCnt;
        out->totalLtcCount += ltcCnt;
        out->totalLtsCount += ltsCnt;
        ++out->fbpCount;
    }
    out->valid = (out->totalLtcCount > 0u && out->totalLtsCount > 0u);
    return out->valid ? NV_GSP_RM610_OK : NV_GSP_RM610_ERR_WIRE_FORMAT;
}

#endif // NV_GA107_FB_CACHE_FLUSH610_HPP
