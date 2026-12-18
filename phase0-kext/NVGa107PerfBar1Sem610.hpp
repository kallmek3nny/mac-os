// SPDX-License-Identifier: MIT
// GA107 610.57.04 Perf Power-Source / Idle / Aggressive P-State / PerfMon HW
// Reservation (`ctrl2080perf.h`) + Semaphore Surface Layout, Static BAR1 VRAM
// Aperture & Live WPR1/WPR2 Region Verification (`ctrl2080fb.h`) over
// RM_CONTROL (fn = 2).
//
// All command IDs, LP64 struct sizes, and field offsets verified directly
// against reference/open-gpu-kernel-modules using Clang
// `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV2080_CTRL_CMD_PERF_GET_POWERSTATE            (0x2080205a): 4 B (0=AC, 1=BATTERY)
//   - NV2080_CTRL_CMD_PERF_GPU_IS_IDLE               (0x20802089): 8 B (prevPstate@0, action@4)
//   - NV2080_CTRL_CMD_PERF_AGGRESSIVE_PSTATE_NOTIFY  (0x2080208f): 24 B
//       bGpuIsIdle@0, bRestoreToMax@1, idleTimeUs@8, busyTimeUs@16
//   - NV2080_CTRL_CMD_PERF_RESERVE_PERFMON_HW        (0x20802093): 1 B (bAcquire@0)
//   - NV2080_CTRL_CMD_FB_GET_SEMAPHORE_SURFACE_LAYOUT(0x20801352): 32 B
//       maxSubmittedOffset@0, monitoredThresholdOffset@8, size@16, caps@24
//   - NV2080_CTRL_CMD_FB_GET_STATIC_BAR1_INFO        (0x20801354): 24 B
//       bEnabled@0, bWriteCombined@1, startOffset@8, size@16
//   - NV2080_CTRL_CMD_FB_GET_WPR_REGION_INFO         (0x20801364): 40 B
//       wpr1Start@0, wpr1End@8, wpr2Start@16, wpr2End@24, fbRegionOfWpr2Start@32.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_PERF_BAR1_SEM610_HPP
#define NV_GA107_PERF_BAR1_SEM610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 PERF & FB RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_PERF_GET_POWERSTATE_610            0x2080205au
#define NV2080_CTRL_CMD_PERF_GPU_IS_IDLE_610               0x20802089u
#define NV2080_CTRL_CMD_PERF_AGGRESSIVE_PSTATE_NOTIFY_610  0x2080208fu
#define NV2080_CTRL_CMD_PERF_RESERVE_PERFMON_HW_610        0x20802093u

#define NV2080_CTRL_CMD_FB_GET_SEM_SURFACE_LAYOUT_610      0x20801352u
#define NV2080_CTRL_CMD_FB_GET_STATIC_BAR1_INFO_610        0x20801354u
#define NV2080_CTRL_CMD_FB_GET_WPR_REGION_INFO_610         0x20801364u

// Verified LP64 wire payload sizes & constants.
#define NV_GA107_PERF_POWERSTATE_PARAMS_BYTES              4u
#define NV_GA107_PERF_GPU_IS_IDLE_PARAMS_BYTES             8u
#define NV_GA107_PERF_AGG_PSTATE_PARAMS_BYTES              24u
#define NV_GA107_PERF_RESERVE_PERFMON_PARAMS_BYTES         1u
#define NV_GA107_FB_SEM_LAYOUT_PARAMS_BYTES                32u
#define NV_GA107_FB_STATIC_BAR1_PARAMS_BYTES               24u
#define NV_GA107_FB_WPR_REGION_PARAMS_BYTES                40u

#define NV_GA107_POWER_SOURCE_AC                           0u
#define NV_GA107_POWER_SOURCE_BATTERY                      1u
#define NV_GA107_GPU_IDLE_ACTION_TRUE                      1u
#define NV_GA107_GPU_IDLE_ACTION_FALSE                     2u

#define NV_GA107_SEM_CAP_MONITORED_FENCE                   0x00000001u
#define NV_GA107_SEM_CAP_64BIT_SEMAPHORES                  0x00000002u

struct NVGa107SemSurfaceLayout610 {
    NVGspWprU64 maxSubmittedValueOffset;
    NVGspWprU64 monitoredFenceThresholdOffset;
    NVGspWprU64 surfaceSizeBytes;
    NVU32 caps;
    bool monitoredFenceSupported;
    bool sem64Supported;
    bool valid;
};

struct NVGa107StaticBar1Info610 {
    bool enabled;
    bool writeCombined;
    NVGspWprU64 startOffset;
    NVGspWprU64 sizeBytes;
    bool valid;
};

struct NVGa107WprRegionInfo610 {
    NVGspWprU64 wpr1Start;
    NVGspWprU64 wpr1End;
    NVGspWprU64 wpr2Start;
    NVGspWprU64 wpr2End;
    NVGspWprU64 wpr2SizeBytes;
    NVGspWprU64 fbRegionOfWpr2Start;
    bool wpr2Active;
    bool valid;
};

static inline void nvGa107PbPut64(unsigned char *p, NVGspWprU64 v)
{
    nvGspRm610Put32(p + 0u, static_cast<NVU32>(v & 0xffffffffull));
    nvGspRm610Put32(p + 4u, static_cast<NVU32>(v >> 32));
}

static inline NVGspWprU64 nvGa107PbGet64(const unsigned char *p)
{
    return static_cast<NVGspWprU64>(nvGspRm610Get32(p + 0u)) |
           (static_cast<NVGspWprU64>(nvGspRm610Get32(p + 4u)) << 32);
}

// Query active AC (0) vs Battery (1) power state (0x2080205a, 4 B).
static inline NVGspRm610Status nvGa107PerfQueryPowerState610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 *powerSourceOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !powerSourceOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *powerSourceOut = 0xffffffffu;

    unsigned char inBuf[NV_GA107_PERF_POWERSTATE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_PERF_POWERSTATE_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_PERF_GET_POWERSTATE_610,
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

    const NVU32 ps = nvGspRm610Get32(outBuf);
    if (ps > NV_GA107_POWER_SOURCE_BATTERY) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    *powerSourceOut = ps;
    return NV_GSP_RM610_OK;
}

// Notify GSP-RM GPU idle state transition (0x20802089, 8 B) & return prevPstate.
static inline NVGspRm610Status nvGa107PerfNotifyGpuIdle610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, bool gpuIsIdle,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 *prevPstateOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (prevPstateOut) *prevPstateOut = 0u;

    unsigned char inBuf[NV_GA107_PERF_GPU_IS_IDLE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_PERF_GPU_IS_IDLE_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 4u, gpuIsIdle ? NV_GA107_GPU_IDLE_ACTION_TRUE : NV_GA107_GPU_IDLE_ACTION_FALSE);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_PERF_GPU_IS_IDLE_610,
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
    if (prevPstateOut) *prevPstateOut = nvGspRm610Get32(outBuf + 0u);
    return NV_GSP_RM610_OK;
}

// Report aggressive P-state idle/busy window telemetry (0x2080208f, 24 B).
static inline NVGspRm610Status nvGa107PerfAggressivePstateNotify610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    bool gpuIsIdle, bool restoreToMax, NVGspWprU64 idleTimeUs, NVGspWprU64 busyTimeUs,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        (gpuIsIdle && restoreToMax) || !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_PERF_AGG_PSTATE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_PERF_AGG_PSTATE_PARAMS_BYTES] = {};
    inBuf[0u] = gpuIsIdle ? 1u : 0u;
    inBuf[1u] = restoreToMax ? 1u : 0u;
    nvGa107PbPut64(inBuf + 8u, idleTimeUs);
    nvGa107PbPut64(inBuf + 16u, busyTimeUs);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_PERF_AGGRESSIVE_PSTATE_NOTIFY_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Acquire or release hardware PerfMon profiling counters (0x20802093, 1 B).
static inline NVGspRm610Status nvGa107PerfReservePerfmonHw610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, bool acquire,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_PERF_RESERVE_PERFMON_PARAMS_BYTES] = {
        static_cast<unsigned char>(acquire ? 1u : 0u)
    };
    unsigned char outBuf[NV_GA107_PERF_RESERVE_PERFMON_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_PERF_RESERVE_PERFMON_HW_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Query hardware timeline semaphore surface layout & 64-bit/monitored-fence caps (0x20801352, 32 B).
static inline NVGspRm610Status nvGa107FbQuerySemaphoreSurfaceLayout610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107SemSurfaceLayout610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_FB_SEM_LAYOUT_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FB_SEM_LAYOUT_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FB_GET_SEM_SURFACE_LAYOUT_610,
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

    out->maxSubmittedValueOffset       = nvGa107PbGet64(outBuf + 0u);
    out->monitoredFenceThresholdOffset = nvGa107PbGet64(outBuf + 8u);
    out->surfaceSizeBytes              = nvGa107PbGet64(outBuf + 16u);
    out->caps                          = nvGspRm610Get32(outBuf + 24u);
    if (!out->surfaceSizeBytes || out->maxSubmittedValueOffset >= out->surfaceSizeBytes ||
        out->monitoredFenceThresholdOffset >= out->surfaceSizeBytes)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->monitoredFenceSupported = (out->caps & NV_GA107_SEM_CAP_MONITORED_FENCE) != 0u;
    out->sem64Supported = (out->caps & NV_GA107_SEM_CAP_64BIT_SEMAPHORES) != 0u;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query Static BAR1 direct CPU-visible VRAM window (0x20801354, 24 B).
static inline NVGspRm610Status nvGa107FbQueryStaticBar1Info610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107StaticBar1Info610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_FB_STATIC_BAR1_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FB_STATIC_BAR1_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FB_GET_STATIC_BAR1_INFO_610,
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

    out->enabled       = (outBuf[0u] != 0u);
    out->writeCombined = (outBuf[1u] != 0u);
    out->startOffset   = nvGa107PbGet64(outBuf + 8u);
    out->sizeBytes     = nvGa107PbGet64(outBuf + 16u);
    if (out->enabled && (!out->sizeBytes || (out->startOffset & 0xfffu) != 0ull || (out->sizeBytes & 0xfffu) != 0ull))
        return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Verify live WPR1 / WPR2 GSP firmware carveout boundaries (0x20801364, 40 B).
static inline NVGspRm610Status nvGa107FbQueryWprRegionInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107WprRegionInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_FB_WPR_REGION_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FB_WPR_REGION_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FB_GET_WPR_REGION_INFO_610,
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

    out->wpr1Start           = nvGa107PbGet64(outBuf + 0u);
    out->wpr1End             = nvGa107PbGet64(outBuf + 8u);
    out->wpr2Start           = nvGa107PbGet64(outBuf + 16u);
    out->wpr2End             = nvGa107PbGet64(outBuf + 24u);
    out->fbRegionOfWpr2Start = nvGa107PbGet64(outBuf + 32u);
    if (out->wpr1End < out->wpr1Start || out->wpr2End < out->wpr2Start)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->wpr2SizeBytes = out->wpr2End - out->wpr2Start;
    out->wpr2Active = (out->wpr2SizeBytes > 0ull);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

#endif // NV_GA107_PERF_BAR1_SEM610_HPP
