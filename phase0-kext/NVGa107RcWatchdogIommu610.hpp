// SPDX-License-Identifier: MIT
// GA107 610.57.04 Robust-Channel (RC) Error History V2, Watchdog / Recovery /
// TDR GPU-Reset Controls (`ctrl2080rc.h`) & NV0041 System-Memory IOMMU GPU VAS
// Mapping (`ctrl0041.h`) over RM_CONTROL (fn = 2).
//
// All command IDs, LP64 struct sizes, and field offsets verified directly
// against reference/open-gpu-kernel-modules using Clang
// `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV2080_CTRL_CMD_RC_GET_ERROR_COUNT          (0x20802205): 4 B
//   - NV2080_CTRL_CMD_RC_GET_ERROR_V2             (0x20802213): 8200 B (off-stack workspace!)
//       whichBuffer@0, outputRecordSize@4, recordBuffer[8192]@8
//   - NV2080_CTRL_CMD_RC_SET_CLEAN_ERROR_HISTORY  (0x20802207): 0 B
//   - NV2080_CTRL_CMD_RC_GET_WATCHDOG_INFO        (0x20802209): 4 B (flags 1=DIS,2=RUN,4=INIT)
//   - NV2080_CTRL_CMD_RC_DISABLE/ENABLE/RELEASE/SOFT_DISABLE_WATCHDOG
//       (0x2080220a / 0x2080220b / 0x2080220c / 0x20802210): 0 B
//   - NV2080_CTRL_CMD_SET/GET_RC_RECOVERY         (0x2080220d / 0x2080220e): 4 B
//   - NV2080_CTRL_CMD_TDR_SET_TIMEOUT_STATE       (0x2080220f): 8 B (cmd@0, status@4)
//   - NV0041_CTRL_CMD_MAP_MEMORY_FOR_GPU_ACCESS   (0x00410122): 16 B (hSubdevice@0, address@8)
//   - NV0041_CTRL_CMD_UNMAP_MEMORY_FOR_GPU_ACCESS (0x00410153): 4 B (hSubdevice@0).
//
// Stack-safe: 8200-byte RC_GET_ERROR_V2 payload lives in caller-owned
// NVGa107RcErrorWorkspace610 off the macOS kernel stack.
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_RC_WATCHDOG_IOMMU610_HPP
#define NV_GA107_RC_WATCHDOG_IOMMU610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 RC & NV0041 IOMMU RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_RC_GET_ERROR_COUNT_610             0x20802205u
#define NV2080_CTRL_CMD_RC_SET_CLEAN_ERROR_HISTORY_610     0x20802207u
#define NV2080_CTRL_CMD_RC_GET_WATCHDOG_INFO_610           0x20802209u
#define NV2080_CTRL_CMD_RC_DISABLE_WATCHDOG_610            0x2080220au
#define NV2080_CTRL_CMD_RC_ENABLE_WATCHDOG_610             0x2080220bu
#define NV2080_CTRL_CMD_RC_RELEASE_WATCHDOG_REQUESTS_610   0x2080220cu
#define NV2080_CTRL_CMD_SET_RC_RECOVERY_610                0x2080220du
#define NV2080_CTRL_CMD_GET_RC_RECOVERY_610                0x2080220eu
#define NV2080_CTRL_CMD_TDR_SET_TIMEOUT_STATE_610          0x2080220fu
#define NV2080_CTRL_CMD_RC_SOFT_DISABLE_WATCHDOG_610       0x20802210u
#define NV2080_CTRL_CMD_RC_GET_ERROR_V2_610                0x20802213u

#define NV0041_CTRL_CMD_MAP_MEMORY_FOR_GPU_ACCESS_610      0x00410122u
#define NV0041_CTRL_CMD_UNMAP_MEMORY_FOR_GPU_ACCESS_610    0x00410153u

// Verified LP64 wire payload sizes & flags.
#define NV_GA107_RC_ERROR_BUF_BYTES                        8192u
#define NV_GA107_RC_GET_ERROR_V2_PARAMS_BYTES              8200u
#define NV_GA107_TDR_PARAMS_BYTES                          8u
#define NV_GA107_IOMMU_MAP_PARAMS_BYTES                    16u
#define NV_GA107_IOMMU_UNMAP_PARAMS_BYTES                  4u

#define NV_GA107_WD_FLAG_DISABLED                          0x00000001u
#define NV_GA107_WD_FLAG_RUNNING                           0x00000002u
#define NV_GA107_WD_FLAG_INITIALIZED                       0x00000004u

#define NV_GA107_WD_OP_DISABLE                             0u
#define NV_GA107_WD_OP_ENABLE                              1u
#define NV_GA107_WD_OP_RELEASE_REQUESTS                    2u
#define NV_GA107_WD_OP_SOFT_DISABLE                        3u

#define NV_GA107_TDR_CMD_GPU_RESET_BEGIN                   0u
#define NV_GA107_TDR_CMD_GPU_RESET_END                     1u

// Off-stack workspace for 8200-byte NV2080_CTRL_RC_GET_ERROR_V2_PARAMS!
struct NVGa107RcErrorWorkspace610 {
    unsigned char inBuf[NV_GA107_RC_GET_ERROR_V2_PARAMS_BYTES];
    unsigned char outBuf[NV_GA107_RC_GET_ERROR_V2_PARAMS_BYTES];
};

struct NVGa107RcWatchdogInfo610 {
    NVU32 rawFlags;
    bool disabled;
    bool running;
    bool initialized;
    bool valid;
};

// Query recorded RC error count (0x20802205, 4 B).
static inline NVGspRm610Status nvGa107RcQueryErrorCount610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 *errorCountOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !errorCountOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *errorCountOut = 0u;

    unsigned char inBuf[4] = {};
    unsigned char outBuf[4] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_RC_GET_ERROR_COUNT_610,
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
    *errorCountOut = nvGspRm610Get32(outBuf);
    return NV_GSP_RM610_OK;
}

// Fetch one RC error record via 8200-byte multi-element RPC in off-stack workspace (0x20802213).
static inline NVGspRm610Status nvGa107RcGetErrorV2610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 whichBuffer,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107RcErrorWorkspace610 *rcWs,
    unsigned char *recordOut, NVU32 recordCap, NVU32 *recordSizeOut, NVU32 *copiedBytesOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !rcWs || !recordSizeOut || !copiedBytesOut ||
        (recordCap != 0u && !recordOut))
        return NV_GSP_RM610_ERR_ARGUMENT;
    *recordSizeOut = 0u;
    *copiedBytesOut = 0u;

    *rcWs = {};
    nvGspRm610Put32(rcWs->inBuf + 0u, whichBuffer);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_RC_GET_ERROR_V2_610,
        NV_GSP_RM_RPC_FLAGS_NONE, rcWs->inBuf, sizeof(rcWs->inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, rcWs->outBuf, sizeof(rcWs->outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(rcWs->outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVU32 recSz = nvGspRm610Get32(rcWs->outBuf + 4u);
    if (recSz > NV_GA107_RC_ERROR_BUF_BYTES) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    *recordSizeOut = recSz;
    const NVU32 copyN = (recSz < recordCap) ? recSz : recordCap;
    for (NVU32 i = 0u; i < copyN; ++i)
        recordOut[i] = rcWs->outBuf[8u + i];
    *copiedBytesOut = copyN;
    return NV_GSP_RM610_OK;
}

// Clear accumulated RC error history (0x20802207, 0 B).
static inline NVGspRm610Status nvGa107RcCleanErrorHistory610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_RC_SET_CLEAN_ERROR_HISTORY_610,
        NV_GSP_RM_RPC_FLAGS_NONE, nullptr, 0u
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, nullptr, 0u, &hdr, &rpc);
}

// Query live RC watchdog state flags (0x20802209, 4 B).
static inline NVGspRm610Status nvGa107RcQueryWatchdogInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107RcWatchdogInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[4] = {};
    unsigned char outBuf[4] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_RC_GET_WATCHDOG_INFO_610,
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

    out->rawFlags = nvGspRm610Get32(outBuf);
    out->disabled = (out->rawFlags & NV_GA107_WD_FLAG_DISABLED) != 0u;
    out->running = (out->rawFlags & NV_GA107_WD_FLAG_RUNNING) != 0u;
    out->initialized = (out->rawFlags & NV_GA107_WD_FLAG_INITIALIZED) != 0u;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Control RC watchdog lifecycle (DISABLE / ENABLE / RELEASE_REQUESTS / SOFT_DISABLE, 0 B).
static inline NVGspRm610Status nvGa107RcControlWatchdog610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 wdOp,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        wdOp > NV_GA107_WD_OP_SOFT_DISABLE || !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVU32 cmd = NV2080_CTRL_CMD_RC_DISABLE_WATCHDOG_610;
    if (wdOp == NV_GA107_WD_OP_ENABLE) cmd = NV2080_CTRL_CMD_RC_ENABLE_WATCHDOG_610;
    else if (wdOp == NV_GA107_WD_OP_RELEASE_REQUESTS) cmd = NV2080_CTRL_CMD_RC_RELEASE_WATCHDOG_REQUESTS_610;
    else if (wdOp == NV_GA107_WD_OP_SOFT_DISABLE) cmd = NV2080_CTRL_CMD_RC_SOFT_DISABLE_WATCHDOG_610;

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, cmd, NV_GSP_RM_RPC_FLAGS_NONE, nullptr, 0u
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, nullptr, 0u, &hdr, &rpc);
}

// Query or update Robust Channel recovery enable flag (0x2080220e / 0x2080220d, 4 B).
static inline NVGspRm610Status nvGa107RcGetRecoveryState610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    bool *enabledOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !enabledOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *enabledOut = false;

    unsigned char inBuf[4] = {};
    unsigned char outBuf[4] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GET_RC_RECOVERY_610,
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
    *enabledOut = (nvGspRm610Get32(outBuf) != 0u);
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGa107RcSetRecoveryState610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, bool enable,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[4] = {};
    unsigned char outBuf[4] = {};
    nvGspRm610Put32(inBuf, enable ? 1u : 0u);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_SET_RC_RECOVERY_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Report TDR GPU reset begin/end state to GSP-RM (0x2080220f, 8 B).
static inline NVGspRm610Status nvGa107RcReportTdrResetState610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 tdrCmd, bool resetSucceeded,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        tdrCmd > NV_GA107_TDR_CMD_GPU_RESET_END || !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_TDR_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_TDR_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, tdrCmd);
    nvGspRm610Put32(inBuf + 4u, resetSucceeded ? 1u : 0u);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_TDR_SET_TIMEOUT_STATE_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Map an NV01_MEMORY system-memory allocation into GA107 IOMMU VAS (0x00410122, 16 B).
static inline NVGspRm610Status nvGa107MemMapForGpuAccess610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 hMemory,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGspWprU64 *gpuIommuAddressOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !hMemory || !io || !timing || !budget || !shared || !ws || !gpuIommuAddressOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *gpuIommuAddressOut = 0ull;

    unsigned char inBuf[NV_GA107_IOMMU_MAP_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_IOMMU_MAP_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, core->hSubdevice);
    const NVGspRmControl610Request req = {
        core->hClient, hMemory, NV0041_CTRL_CMD_MAP_MEMORY_FOR_GPU_ACCESS_610,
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

    const NVGspWprU64 addr = static_cast<NVGspWprU64>(nvGspRm610Get32(outBuf + 8u)) |
                             (static_cast<NVGspWprU64>(nvGspRm610Get32(outBuf + 12u)) << 32);
    if (!addr || (addr & 0xfffu) != 0ull) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    *gpuIommuAddressOut = addr;
    return NV_GSP_RM610_OK;
}

// Unmap an NV01_MEMORY system-memory allocation from GA107 IOMMU VAS (0x00410153, 4 B).
static inline NVGspRm610Status nvGa107MemUnmapForGpuAccess610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 hMemory,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !hMemory || !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_IOMMU_UNMAP_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_IOMMU_UNMAP_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, core->hSubdevice);
    const NVGspRmControl610Request req = {
        core->hClient, hMemory, NV0041_CTRL_CMD_UNMAP_MEMORY_FOR_GPU_ACCESS_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

#endif // NV_GA107_RC_WATCHDOG_IOMMU610_HPP
