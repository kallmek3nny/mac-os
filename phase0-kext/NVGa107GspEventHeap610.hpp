// SPDX-License-Identifier: MIT
// GA107 610.57.04 GSP Firmware Features & RM Heap Pressure Telemetry + Live
// Asynchronous Event Notification Subscription (`cl2080_notification.h`,
// `ctrl2080event.h`, `ctrl2080gsp.h`) over RM_CONTROL (fn = 2).
//
// All command IDs, notifier indices, LP64 struct sizes, and field offsets
// verified directly against reference/open-gpu-kernel-modules using Clang
// `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV2080_CTRL_CMD_EVENT_SET_NOTIFICATION (0x20800301): 20 B
//       event@0, action@4 (0..2), bNotifyState@8, info32@12, info16@16
//   - NV2080_CTRL_CMD_EVENT_SET_TRIGGER      (0x20800302): 0 B
//   - NV2080_CTRL_CMD_GSP_GET_FEATURES       (0x20803601): 72 B
//       gspFeatures@0, bValid@4, bDefaultGspRmGpu@5, firmwareVersion[64]@6
//   - NV2080_CTRL_CMD_GSP_GET_RM_HEAP_STATS  (0x20803602): 88 B
//       gfid@0, managedSize@8, largestFreeChunkSize@16, current@24 (32 B), peak@56 (32 B).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_GSP_EVENT_HEAP610_HPP
#define NV_GA107_GSP_EVENT_HEAP610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 EVENT & GSP RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_EVENT_SET_NOTIFICATION_610         0x20800301u
#define NV2080_CTRL_CMD_EVENT_SET_TRIGGER_610              0x20800302u
#define NV2080_CTRL_CMD_GSP_GET_FEATURES_610               0x20803601u
#define NV2080_CTRL_CMD_GSP_GET_RM_HEAP_STATS_610          0x20803602u

// Verified LP64 wire payload sizes.
#define NV_GA107_EVENT_SET_NOTIF_PARAMS_BYTES              20u
#define NV_GA107_GSP_FEATURES_PARAMS_BYTES                 72u
#define NV_GA107_GSP_RM_HEAP_STATS_PARAMS_BYTES            88u

// Verified cl2080_notification.h notifier indices & actions.
#define NV_GA107_NOTIF_SW                                  0u
#define NV_GA107_NOTIF_THERMAL_HW                          4u
#define NV_GA107_NOTIF_GRAPHICS                            12u
#define NV_GA107_NOTIF_CE0                                 23u
#define NV_GA107_NOTIF_PSTATE_CHANGE                       33u
#define NV_GA107_NOTIF_RC_ERROR                            37u
#define NV_GA107_NOTIF_GPU_RECOVERY_ACTION                 192u
#define NV_GA107_NOTIF_MAXCOUNT                            200u

#define NV_GA107_EVENT_ACTION_DISABLE                      0u
#define NV_GA107_EVENT_ACTION_SINGLE                       1u
#define NV_GA107_EVENT_ACTION_REPEAT                       2u

#define NV_GA107_GSP_HEAP_PRESSURE_WARN_PCT                85u

struct NVGa107GspFeatures610 {
    NVU32 rawFeatures;
    bool uvmEnabled;
    bool defaultGspRmGpu;
    char firmwareVersion[64];
    bool valid;
};

struct NVGa107GspHeapSnapshot610 {
    NVGspWprU64 allocatedBytes;
    NVGspWprU64 usableBytes;
    NVGspWprU64 memTrackOverheadBytes;
    NVU32 allocationCount;
};

struct NVGa107GspRmHeapStats610 {
    NVGspWprU64 managedBytes;
    NVGspWprU64 largestFreeChunkBytes;
    NVGa107GspHeapSnapshot610 current;
    NVGa107GspHeapSnapshot610 peak;
    NVU32 currentUtilizationPct;
    bool highPressureWarning;
    bool valid;
};

static inline NVGspWprU64 nvGa107Get64Le(const unsigned char *p)
{
    return static_cast<NVGspWprU64>(nvGspRm610Get32(p + 0u)) |
           (static_cast<NVGspWprU64>(nvGspRm610Get32(p + 4u)) << 32);
}

static inline void nvGa107CopyAsciiVersion64(const unsigned char *src, char dst[64])
{
    NVU32 i = 0u;
    for (; i + 1u < 64u; ++i) {
        const unsigned char c = src[i];
        if (c == 0u) break;
        dst[i] = (c >= 0x20u && c <= 0x7eu) ? static_cast<char>(c) : '?';
    }
    dst[i] = '\0';
}

// Query live GSP firmware features & build version string (0x20803601, 72 B).
static inline NVGspRm610Status nvGa107GspQueryFeatures610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107GspFeatures610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_GSP_FEATURES_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_GSP_FEATURES_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GSP_GET_FEATURES_610,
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

    if (outBuf[4u] == 0u) return NV_GSP_RM610_ERR_WIRE_FORMAT; // bValid == NV_FALSE
    out->rawFeatures = nvGspRm610Get32(outBuf + 0u);
    out->uvmEnabled = (out->rawFeatures & 1u) != 0u;
    out->defaultGspRmGpu = (outBuf[5u] != 0u);
    nvGa107CopyAsciiVersion64(outBuf + 6u, out->firmwareVersion);
    out->valid = (out->firmwareVersion[0] != '\0');
    return out->valid ? NV_GSP_RM610_OK : NV_GSP_RM610_ERR_WIRE_FORMAT;
}

// Query live GSP-RM firmware heap utilization & detect >=85% memory pressure (0x20803602, 88 B).
static inline NVGspRm610Status nvGa107GspQueryRmHeapStats610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107GspRmHeapStats610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_GSP_RM_HEAP_STATS_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_GSP_RM_HEAP_STATS_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GSP_GET_RM_HEAP_STATS_610,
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

    out->managedBytes          = nvGa107Get64Le(outBuf + 8u);
    out->largestFreeChunkBytes = nvGa107Get64Le(outBuf + 16u);
    out->current.allocatedBytes        = nvGa107Get64Le(outBuf + 24u);
    out->current.usableBytes           = nvGa107Get64Le(outBuf + 32u);
    out->current.memTrackOverheadBytes = nvGa107Get64Le(outBuf + 40u);
    out->current.allocationCount       = nvGspRm610Get32(outBuf + 48u);
    out->peak.allocatedBytes           = nvGa107Get64Le(outBuf + 56u);
    out->peak.usableBytes              = nvGa107Get64Le(outBuf + 64u);
    out->peak.memTrackOverheadBytes    = nvGa107Get64Le(outBuf + 72u);
    out->peak.allocationCount          = nvGspRm610Get32(outBuf + 80u);

    if (!out->managedBytes || out->current.allocatedBytes > out->managedBytes ||
        out->peak.allocatedBytes > out->managedBytes)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->currentUtilizationPct = static_cast<NVU32>(
        (out->current.allocatedBytes * 100ull) / out->managedBytes);
    out->highPressureWarning = (out->currentUtilizationPct >= NV_GA107_GSP_HEAP_PRESSURE_WARN_PCT);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Subscribe/disable one NV2080 hardware event notifier (0x20800301, 20 B).
static inline NVGspRm610Status nvGa107EventSetNotification610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 notifierIndex, NVU32 action,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        notifierIndex >= NV_GA107_NOTIF_MAXCOUNT || action > NV_GA107_EVENT_ACTION_REPEAT ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_EVENT_SET_NOTIF_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_EVENT_SET_NOTIF_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, notifierIndex);
    nvGspRm610Put32(inBuf + 4u, action);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_EVENT_SET_NOTIFICATION_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Subscribe or unsubscribe all 5 core GA107 driver event notifiers (GR, RC, Thermal, PState, Recovery).
static inline NVGspRm610Status nvGa107EventConfigureCoreDriverSet610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, bool enableRepeat,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 *configuredCountOut)
{
    if (configuredCountOut) *configuredCountOut = 0u;
    const NVU32 kCore[5] = {
        NV_GA107_NOTIF_GRAPHICS,
        NV_GA107_NOTIF_RC_ERROR,
        NV_GA107_NOTIF_THERMAL_HW,
        NV_GA107_NOTIF_PSTATE_CHANGE,
        NV_GA107_NOTIF_GPU_RECOVERY_ACTION
    };
    const NVU32 act = enableRepeat ? NV_GA107_EVENT_ACTION_REPEAT : NV_GA107_EVENT_ACTION_DISABLE;
    for (NVU32 i = 0u; i < 5u; ++i) {
        const auto st = nvGa107EventSetNotification610(
            session, core, kCore[i], act, io, timing, budget, shared, sharedCapacity, ws);
        if (st != NV_GSP_RM610_OK) return st;
        if (configuredCountOut) ++(*configuredCountOut);
    }
    return NV_GSP_RM610_OK;
}

// Trigger a software self-test event notification on the subdevice (0x20800302, 0 B).
static inline NVGspRm610Status nvGa107EventTriggerSw610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_EVENT_SET_TRIGGER_610,
        NV_GSP_RM_RPC_FLAGS_NONE, nullptr, 0u
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, nullptr, 0u, &hdr, &rpc);
}

#endif // NV_GA107_GSP_EVENT_HEAP610_HPP
