// SPDX-License-Identifier: MIT
// GA107 610.57.04 TSG Quality-of-Service Scheduling (Timeslice, Interleave
// Priority, Hardware Preemption), FIFO Channel Preemptive Removal / Fault-Bit
// Clear, and GR Context-Switch Preemption Telemetry over RM_CONTROL (fn = 2).
//
// All command IDs, LP64 struct sizes, and field offsets verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/
//   {ctrla06c.h, ctrl2080/ctrl2080fifo.h, ctrl2080/ctrl2080gr.h}
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NVA06C_CTRL_CMD_SET_TIMESLICE        (0xa06c0103): 8 B  (timesliceUs @ 0)
//   - NVA06C_CTRL_CMD_GET_TIMESLICE        (0xa06c0104): 8 B  (timesliceUs @ 0)
//   - NVA06C_CTRL_CMD_PREEMPT              (0xa06c0105): 8 B  (bWait@0, bManualTimeout@1, timeoutUs@4)
//   - NVA06C_CTRL_CMD_GET_INFO             (0xa06c0106): 4 B  (tsgID @ 0)
//   - NVA06C_CTRL_CMD_SET_INTERLEAVE_LEVEL (0xa06c0107): 4 B  (tsgInterleaveLevel @ 0: 0..2)
//   - NV2080_CTRL_CMD_FIFO_CHANNEL_PREEMPTIVE_REMOVAL (0x2080110a): 4 B (hChannel @ 0)
//   - NV2080_CTRL_CMD_FIFO_CLEAR_FAULTED_BIT          (0x20801113): 12 B (engineType, vChid, faultType)
//   - NV2080_CTRL_CMD_GR_GET_CTXSW_STATS              (0x20801215): 32 B (hChannel, flags, 6 counters).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_TSG_PREEMPT610_HPP
#define NV_GA107_TSG_PREEMPT610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 TSG / FIFO / GR RM_CONTROL command IDs.
#define NVA06C_CTRL_CMD_SET_TIMESLICE_610                  0xa06c0103u
#define NVA06C_CTRL_CMD_GET_TIMESLICE_610                  0xa06c0104u
#define NVA06C_CTRL_CMD_PREEMPT_610                        0xa06c0105u
#define NVA06C_CTRL_CMD_GET_INFO_610                       0xa06c0106u
#define NVA06C_CTRL_CMD_SET_INTERLEAVE_LEVEL_610           0xa06c0107u
#define NV2080_CTRL_CMD_FIFO_PREEMPTIVE_REMOVAL_610        0x2080110au
#define NV2080_CTRL_CMD_FIFO_CLEAR_FAULTED_BIT_610         0x20801113u
#define NV2080_CTRL_CMD_GR_GET_CTXSW_STATS_610             0x20801215u

// Verified LP64 wire payload sizes.
#define NV_GA107_TSG_TIMESLICE_PARAMS_BYTES                8u
#define NV_GA107_TSG_PREEMPT_PARAMS_BYTES                  8u
#define NV_GA107_TSG_GET_INFO_PARAMS_BYTES                 4u
#define NV_GA107_TSG_INTERLEAVE_PARAMS_BYTES               4u
#define NV_GA107_FIFO_PREEMPT_REMOVE_PARAMS_BYTES          4u
#define NV_GA107_FIFO_CLEAR_FAULTED_PARAMS_BYTES           12u
#define NV_GA107_GR_CTXSW_STATS_PARAMS_BYTES               32u

// Verified constants from ctrla06c.h & ctrl2080fifo.h.
#define NV_GA107_TSG_PREEMPT_MAX_TIMEOUT_US                1000000u // 1 second
#define NV_GA107_TSG_MAX_TIMESLICE_US                      10000000ull
#define NV_GA107_TSG_INTERLEAVE_LOW                        0u
#define NV_GA107_TSG_INTERLEAVE_MEDIUM                     1u
#define NV_GA107_TSG_INTERLEAVE_HIGH                       2u
#define NV_GA107_FIFO_FAULT_TYPE_ENGINE                    1u
#define NV_GA107_FIFO_FAULT_TYPE_PBDMA                     2u
#define NV_GA107_FIFO_ENGINE_TYPE_GR0                      1u

enum NVGa107TsgQosProfile610 : NVU32 {
    NV_TSG_QOS_BACKGROUND_COMPUTE = 0u, // LOW interleave, 16 ms timeslice
    NV_TSG_QOS_STANDARD_3D        = 1u, // MEDIUM interleave, 4 ms timeslice
    NV_TSG_QOS_INTERACTIVE_UI     = 2u  // HIGH interleave, 1 ms timeslice
};

struct NVGa107GrCtxswStats610 {
    NVU32 saveCnt;
    NVU32 restoreCnt;
    NVU32 wfiSaveCnt;
    NVU32 ctaSaveCnt;
    NVU32 cilpSaveCnt;
    NVU32 gfxpSaveCnt;
    bool valid;
};

// Set TSG scheduling timeslice in microseconds (0xa06c0103).
static inline NVGspRm610Status nvGa107TsgSetTimeslice610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hTsg, NVGspWprU64 timesliceUs,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !hClient || !hTsg || !timesliceUs || timesliceUs > NV_GA107_TSG_MAX_TIMESLICE_US ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_TSG_TIMESLICE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_TSG_TIMESLICE_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, static_cast<NVU32>(timesliceUs & 0xffffffffull));
    nvGspRm610Put32(inBuf + 4u, static_cast<NVU32>(timesliceUs >> 32));
    const NVGspRmControl610Request req = {
        hClient, hTsg, NVA06C_CTRL_CMD_SET_TIMESLICE_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Query active TSG scheduling timeslice in microseconds (0xa06c0104).
static inline NVGspRm610Status nvGa107TsgGetTimeslice610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hTsg,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGspWprU64 *timesliceUsOut)
{
    if (!session || !hClient || !hTsg || !io || !timing || !budget || !shared || !ws || !timesliceUsOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *timesliceUsOut = 0ull;

    unsigned char inBuf[NV_GA107_TSG_TIMESLICE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_TSG_TIMESLICE_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        hClient, hTsg, NVA06C_CTRL_CMD_GET_TIMESLICE_610,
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
    *timesliceUsOut = static_cast<NVGspWprU64>(nvGspRm610Get32(outBuf + 0u)) |
                      (static_cast<NVGspWprU64>(nvGspRm610Get32(outBuf + 4u)) << 32);
    return (*timesliceUsOut != 0ull) ? NV_GSP_RM610_OK : NV_GSP_RM610_ERR_WIRE_FORMAT;
}

// Set TSG runlist interleave priority level (LOW=0, MEDIUM=1, HIGH=2) via 0xa06c0107.
static inline NVGspRm610Status nvGa107TsgSetInterleave610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hTsg, NVU32 interleaveLevel,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !hClient || !hTsg || interleaveLevel > NV_GA107_TSG_INTERLEAVE_HIGH ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_TSG_INTERLEAVE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_TSG_INTERLEAVE_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, interleaveLevel);
    const NVGspRmControl610Request req = {
        hClient, hTsg, NVA06C_CTRL_CMD_SET_INTERLEAVE_LEVEL_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Query hardware TSG ID (0xa06c0106).
static inline NVGspRm610Status nvGa107TsgGetInfo610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hTsg,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 *tsgIdOut)
{
    if (!session || !hClient || !hTsg || !io || !timing || !budget || !shared || !ws || !tsgIdOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *tsgIdOut = 0u;

    unsigned char inBuf[NV_GA107_TSG_GET_INFO_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_TSG_GET_INFO_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        hClient, hTsg, NVA06C_CTRL_CMD_GET_INFO_610,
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
    *tsgIdOut = nvGspRm610Get32(outBuf + 0u);
    return NV_GSP_RM610_OK;
}

// Preempt a TSG off hardware (0xa06c0105), capping manual timeoutUs at 1,000,000 us!
static inline NVGspRm610Status nvGa107TsgPreempt610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hTsg,
    bool waitComplete, bool manualTimeout, NVU32 timeoutUs,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !hClient || !hTsg || !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (manualTimeout && (!timeoutUs || timeoutUs > NV_GA107_TSG_PREEMPT_MAX_TIMEOUT_US))
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_TSG_PREEMPT_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_TSG_PREEMPT_PARAMS_BYTES] = {};
    inBuf[0u] = waitComplete ? 1u : 0u;
    inBuf[1u] = manualTimeout ? 1u : 0u;
    nvGspRm610Put32(inBuf + 4u, manualTimeout ? timeoutUs : 0u);
    const NVGspRmControl610Request req = {
        hClient, hTsg, NVA06C_CTRL_CMD_PREEMPT_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Apply a macOS GPU QoS scheduling profile (interleave priority + timeslice) to a TSG.
static inline NVGspRm610Status nvGa107ApplyTsgQosProfile610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hTsg, NVGa107TsgQosProfile610 profile,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    NVU32 interleave = NV_GA107_TSG_INTERLEAVE_MEDIUM;
    NVGspWprU64 timesliceUs = 4000ull;
    if (profile == NV_TSG_QOS_BACKGROUND_COMPUTE) {
        interleave = NV_GA107_TSG_INTERLEAVE_LOW;
        timesliceUs = 16000ull;
    } else if (profile == NV_TSG_QOS_INTERACTIVE_UI) {
        interleave = NV_GA107_TSG_INTERLEAVE_HIGH;
        timesliceUs = 1000ull;
    } else if (profile != NV_TSG_QOS_STANDARD_3D) {
        return NV_GSP_RM610_ERR_ARGUMENT;
    }

    const auto st1 = nvGa107TsgSetInterleave610(session, hClient, hTsg, interleave,
                                                io, timing, budget, shared, sharedCapacity, ws);
    if (st1 != NV_GSP_RM610_OK) return st1;
    return nvGa107TsgSetTimeslice610(session, hClient, hTsg, timesliceUs,
                                     io, timing, budget, shared, sharedCapacity, ws);
}

// Preemptively remove a channel from its GPU runlist & initiate RC recovery (0x2080110a).
static inline NVGspRm610Status nvGa107FifoPreemptiveRemoveChannel610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 hChannel,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated || !hChannel ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_FIFO_PREEMPT_REMOVE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FIFO_PREEMPT_REMOVE_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, hChannel);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FIFO_PREEMPTIVE_REMOVAL_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Clear ENGINE or PBDMA faulted bit and reschedule a recovered channel (0x20801113).
static inline NVGspRm610Status nvGa107FifoClearFaultedBit610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 engineType, NVU32 vChid, NVU32 faultType,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        (faultType != NV_GA107_FIFO_FAULT_TYPE_ENGINE && faultType != NV_GA107_FIFO_FAULT_TYPE_PBDMA) ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_FIFO_CLEAR_FAULTED_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FIFO_CLEAR_FAULTED_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, engineType);
    nvGspRm610Put32(inBuf + 4u, vChid);
    nvGspRm610Put32(inBuf + 8u, faultType);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FIFO_CLEAR_FAULTED_BIT_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Query live GR context-switch save/restore/WFI/CTA/CILP/GfxP preemption stats (0x20801215).
static inline NVGspRm610Status nvGa107GrGetCtxswStats610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 hTsgOrChannel, bool resetCounters,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107GrCtxswStats610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated || !hTsgOrChannel ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_GR_CTXSW_STATS_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_GR_CTXSW_STATS_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, hTsgOrChannel);
    nvGspRm610Put32(inBuf + 4u, resetCounters ? 1u : 0u);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GR_GET_CTXSW_STATS_610,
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

    out->saveCnt    = nvGspRm610Get32(outBuf + 8u);
    out->restoreCnt = nvGspRm610Get32(outBuf + 12u);
    out->wfiSaveCnt = nvGspRm610Get32(outBuf + 16u);
    out->ctaSaveCnt = nvGspRm610Get32(outBuf + 20u);
    out->cilpSaveCnt = nvGspRm610Get32(outBuf + 24u);
    out->gfxpSaveCnt = nvGspRm610Get32(outBuf + 28u);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

#endif // NV_GA107_TSG_PREEMPT610_HPP
