// SPDX-License-Identifier: MIT
// GA107 610.57.04 Robust-Channel (RC) Fault Diagnostics, Hardware Channel
// Stop/Reset Preemption, and Live Quarantine Recovery Orchestrator.
//
// All command IDs, struct sizes, and field offsets verified directly against
// reference/open-gpu-kernel-modules (610.57.04) with Clang LP64 `_Static_assert`:
//   - NVA06F_CTRL_CMD_STOP_CHANNEL       (0xa06f0112): 1 byte  (bImmediate)
//   - NV906F_CTRL_CMD_RESET_CHANNEL      (0x906f0102): 16 bytes (engineID, subdeviceInstance, resetReason, bIsRcPending)
//   - NV906F_CTRL_CMD_GET_MMU_FAULT_INFO (0x906f0106): 104 bytes (addrHi @ 0, addrLo @ 4, faultType @ 8, faultString[32] @ 12, shaderProgramVA[7] @ 48)
//   - NV2080_CTRL_CMD_RC_GET_ERROR_COUNT (0x20802205): 4 bytes (errorCount)
//   - NV2080_CTRL_CMD_RC_GET_WATCHDOG_INFO (0x20802209): 4 bytes (watchdogStatusFlags)
//   - kernel_channel.c:1884, 3007: both STOP_CHANNEL and RESET_CHANNEL route over
//     GSP_RM_CONTROL (fn = 2) targeting hObject = hChannel.
//
// Safety invariant: quarantine on a faulted channel and its referenced buffers is
// lifted ONLY AFTER GSP-RM returns NV_OK for BOTH STOP_CHANNEL(bImmediate=true)
// and RESET_CHANNEL, proving hardware has evicted the channel from its runlist.
// Buffer quarantine is lifted ONLY when NO other runtime channel remains faulted.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GA107_CHANNEL_RECOVERY610_HPP
#define NV_GA107_CHANNEL_RECOVERY610_HPP

#include "NVAmpere3d610.hpp"
#include "NVGa107CapsAndIntr610.hpp"
#include "NVGa107GpuRuntime610.hpp"

// Verified 610.57.04 RM_CONTROL command IDs.
#define NV906F_CTRL_CMD_RESET_CHANNEL_610              0x906f0102u
#define NV906F_CTRL_CMD_GET_MMU_FAULT_INFO_610         0x906f0106u
#define NVA06F_CTRL_CMD_STOP_CHANNEL_610               0xa06f0112u
#define NV2080_CTRL_CMD_RC_GET_ERROR_COUNT_610         0x20802205u
#define NV2080_CTRL_CMD_RC_GET_WATCHDOG_INFO_610       0x20802209u

// Verified LP64 wire payload sizes.
#define NV_GA107_STOP_CHANNEL_PARAMS_BYTES             1u
#define NV_GA107_RESET_CHANNEL_PARAMS_BYTES            16u
#define NV_GA107_MMU_FAULT_INFO_PARAMS_BYTES           104u
#define NV_GA107_RC_ERROR_COUNT_PARAMS_BYTES           4u
#define NV_GA107_RC_WATCHDOG_INFO_PARAMS_BYTES         4u

// Verified ctrl906f.h reset reasons (< ENUM_MAX = 4).
#define NV_GA107_RESET_REASON_DEFAULT                  0u
#define NV_GA107_RESET_REASON_VERIF                    1u
#define NV_GA107_RESET_REASON_MMU_FLT                  2u
#define NV_GA107_RESET_REASON_KILL_PROCESS             3u
#define NV_GA107_RESET_REASON_MAX                      4u

// Verified ctrl2080rc.h watchdog flags.
#define NV_GA107_RC_WATCHDOG_DISABLED_BIT              (1u << 0)
#define NV_GA107_RC_WATCHDOG_RUNNING_BIT               (1u << 1)
#define NV_GA107_RC_WATCHDOG_INITIALIZED_BIT           (1u << 2)

#define NV_GA107_MMU_FAULT_SHADER_TYPES                7u
#define NV_GA107_MMU_FAULT_STRING_BYTES                32u

enum NVGa107RecoveryEngine610 {
    NV_RECOVERY_ENG_CE      = 0u,
    NV_RECOVERY_ENG_COMPUTE = 1u,
    NV_RECOVERY_ENG_GR3D    = 2u
};

struct NVGa107MmuFaultInfo610 {
    bool valid;
    NVGspWprU64 faultGpuVa;
    NVU32 faultType;
    char faultString[NV_GA107_MMU_FAULT_STRING_BYTES];
    NVGspWprU64 shaderProgramVa[NV_GA107_MMU_FAULT_SHADER_TYPES];
};

struct NVGa107RcDiagnostics610 {
    NVU32 errorCount;
    NVU32 watchdogStatusFlags;
    bool valid;
};

struct NVGa107ChannelRecoveryResult610 {
    NVGspRm610Status status;
    NVGa107MmuFaultInfo610 mmuFault;
    bool stopChannelSucceeded;
    bool resetChannelSucceeded;
    bool hardwareEvicted;
    bool channelTornDown;
    bool bufferQuarantineCleared;
    NVU32 unquarantinedBufferCount;
};

// Query hardware MMU fault info on a faulted channel (clears RM's cached fault).
static inline NVGspRm610Status nvGa107QueryMmuFaultInfo610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hChannel,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107MmuFaultInfo610 *out)
{
    if (!session || !hClient || !hChannel || !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inParams[NV_GA107_MMU_FAULT_INFO_PARAMS_BYTES] = {};
    unsigned char outParams[NV_GA107_MMU_FAULT_INFO_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        hClient, hChannel, NV906F_CTRL_CMD_GET_MMU_FAULT_INFO_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inParams, sizeof(inParams)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outParams, sizeof(outParams), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outParams)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    NVGa107MmuFaultInfo610 info = {};
    const NVU32 hi = nvGspRm610Get32(outParams + 0u);
    const NVU32 lo = nvGspRm610Get32(outParams + 4u);
    info.faultGpuVa = (static_cast<NVGspWprU64>(hi) << 32) | lo;
    info.faultType = nvGspRm610Get32(outParams + 8u);
    for (NVU32 i = 0u; i < NV_GA107_MMU_FAULT_STRING_BYTES; ++i)
        info.faultString[i] = static_cast<char>(outParams[12u + i]);
    info.faultString[NV_GA107_MMU_FAULT_STRING_BYTES - 1u] = '\0';
    for (NVU32 i = 0u; i < NV_GA107_MMU_FAULT_SHADER_TYPES; ++i) {
        const NVU32 sLo = nvGspRm610Get32(outParams + 48u + i * 8u);
        const NVU32 sHi = nvGspRm610Get32(outParams + 52u + i * 8u);
        info.shaderProgramVa[i] = (static_cast<NVGspWprU64>(sHi) << 32) | sLo;
    }
    info.valid = true;
    *out = info;
    return NV_GSP_RM610_OK;
}

// Evict a channel from the Ampere hardware runlist via NVA06F_CTRL_CMD_STOP_CHANNEL.
static inline NVGspRm610Status nvGa107StopChannel610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hChannel, bool immediate,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !hClient || !hChannel || !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inParams[NV_GA107_STOP_CHANNEL_PARAMS_BYTES] = {
        static_cast<unsigned char>(immediate ? 1u : 0u)
    };
    unsigned char outParams[NV_GA107_STOP_CHANNEL_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        hClient, hChannel, NVA06F_CTRL_CMD_STOP_CHANNEL_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inParams, sizeof(inParams)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outParams, sizeof(outParams), &hdr, &rpc);
}

// Reset a faulted channel & its hardware engine via NV906F_CTRL_CMD_RESET_CHANNEL.
static inline NVGspRm610Status nvGa107ResetChannel610(
    NVGspRpc610Session *session, NVU32 hClient, NVU32 hChannel,
    NVU32 engineId, NVU32 resetReason, bool rcPending,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !hClient || !hChannel || !engineId ||
        resetReason >= NV_GA107_RESET_REASON_MAX || !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inParams[NV_GA107_RESET_CHANNEL_PARAMS_BYTES] = {};
    unsigned char outParams[NV_GA107_RESET_CHANNEL_PARAMS_BYTES] = {};
    nvGspRm610Put32(inParams + 0u, engineId);
    nvGspRm610Put32(inParams + 4u, 0u); // subdeviceInstance = 0
    nvGspRm610Put32(inParams + 8u, resetReason);
    inParams[12u] = rcPending ? 1u : 0u;

    const NVGspRmControl610Request req = {
        hClient, hChannel, NV906F_CTRL_CMD_RESET_CHANNEL_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inParams, sizeof(inParams)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outParams, sizeof(outParams), &hdr, &rpc);
}

// Query subdevice RC error count and watchdog state (0x20802205 + 0x20802209).
static inline NVGspRm610Status nvGa107QueryRcDiagnostics610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107RcDiagnostics610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inErr[NV_GA107_RC_ERROR_COUNT_PARAMS_BYTES] = {};
    unsigned char outErr[NV_GA107_RC_ERROR_COUNT_PARAMS_BYTES] = {};
    const NVGspRmControl610Request reqErr = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_RC_GET_ERROR_COUNT_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inErr, sizeof(inErr)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &reqErr, outErr, sizeof(outErr), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outErr)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    unsigned char inWd[NV_GA107_RC_WATCHDOG_INFO_PARAMS_BYTES] = {};
    unsigned char outWd[NV_GA107_RC_WATCHDOG_INFO_PARAMS_BYTES] = {};
    const NVGspRmControl610Request reqWd = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_RC_GET_WATCHDOG_INFO_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inWd, sizeof(inWd)
    };
    hdr = {};
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &reqWd, outWd, sizeof(outWd), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outWd)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->errorCount = nvGspRm610Get32(outErr);
    out->watchdogStatusFlags = nvGspRm610Get32(outWd);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Helper: lifts buffer quarantine ONLY if NO engine channel on the runtime remains faulted!
static inline NVU32 nvGa107ClearBufferQuarantineIfAllChannelsHealthy610(
    NVGa107GpuRuntime610 *rt, const NVGspCeSubmitState610 *opt3dSubmit)
{
    if (!rt) return 0u;
    if (rt->session.faulted) return 0u;
    if (rt->ceSubmit.faulted || rt->ceSubmit.obligations.quarantineChannel) return 0u;
    if (rt->computeSubmit.faulted || rt->computeSubmit.obligations.quarantineChannel) return 0u;
    if (opt3dSubmit && (opt3dSubmit->faulted || opt3dSubmit->obligations.quarantineChannel)) return 0u;

    NVU32 cleared = 0u;
    for (NVU32 i = 0u; i < NV_GA107_RUNTIME_MAX_BUFFERS; ++i) {
        if (rt->buffers[i].active && rt->buffers[i].quarantined) {
            rt->buffers[i].quarantined = false;
            ++cleared;
        }
    }
    return cleared;
}

// Live hardware fault recovery orchestrator for CE, Compute, or 3D channels:
//   1. Reads MMU fault info (best-effort) before resetting so crash diagnostics survive.
//   2. Evicts hung channel via STOP_CHANNEL(bImmediate=true) + RESET_CHANNEL.
//   3. ONLY if BOTH succeed: clears channel fault/obligations, frees the faulted channel
//      handles via RM teardown, and lifts buffer quarantine if all engines are now healthy!
//   4. If either RPC fails: leaves every fault/quarantine flag intact (fail-closed!).
static inline NVGspRm610Status nvGa107RecoverFaultedChannel610(
    NVGa107GpuRuntime610 *rt,
    NVAmpere3dChannelState610 *opt3dChannel,
    NVGspCeSubmitState610 *opt3dSubmit,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107RecoveryEngine610 engine, NVU32 resetReason,
    NVGa107ChannelRecoveryResult610 *out)
{
    if (!out) return NV_GSP_RM610_ERR_ARGUMENT;
    NVGa107ChannelRecoveryResult610 res = {};
    res.status = NV_GSP_RM610_ERR_ARGUMENT;
    if (!rt || !rt->initialized || !rt->coreReady || !io || !timing || !budget ||
        !shared || !ws || resetReason >= NV_GA107_RESET_REASON_MAX) {
        *out = res;
        return res.status;
    }

    NVU32 hChannel = 0u;
    NVU32 engineId = 0u;
    NVGspCeSubmitState610 *targetSubmit = nullptr;
    if (engine == NV_RECOVERY_ENG_CE) {
        if (!rt->ceChannel.channelAllocated) { *out = res; return res.status; }
        hChannel = rt->ceChannel.hChannel;
        engineId = NV_GSP_ENG610_COPY0;
        targetSubmit = &rt->ceSubmit;
    } else if (engine == NV_RECOVERY_ENG_COMPUTE) {
        if (!rt->computeChannel.channelAllocated) { *out = res; return res.status; }
        hChannel = rt->computeChannel.hChannel;
        engineId = NV_GSP_ENG610_GR0;
        targetSubmit = &rt->computeSubmit;
    } else if (engine == NV_RECOVERY_ENG_GR3D) {
        if (!opt3dChannel || !opt3dSubmit || !opt3dChannel->channelAllocated) { *out = res; return res.status; }
        hChannel = opt3dChannel->hChannel;
        engineId = NV_GSP_ENG610_GR0;
        targetSubmit = opt3dSubmit;
    } else {
        *out = res;
        return res.status;
    }

    // 1. Best-effort MMU fault readout before reset clears RM's fault record.
    (void)nvGa107QueryMmuFaultInfo610(
        &rt->session, rt->core.hClient, hChannel, io, timing, budget,
        shared, sharedCapacity, ws, &res.mmuFault);

    // 2. Evict channel immediately from hardware runlist, then reset channel & engine.
    const auto stopSt = nvGa107StopChannel610(
        &rt->session, rt->core.hClient, hChannel, true, io, timing, budget,
        shared, sharedCapacity, ws);
    if (stopSt != NV_GSP_RM610_OK) {
        res.status = stopSt;
        *out = res;
        return res.status;
    }
    res.stopChannelSucceeded = true;

    const bool rcPending = rt->events.rcFaulted || (rt->events.rcTriggeredCount > 0u);
    const auto resetSt = nvGa107ResetChannel610(
        &rt->session, rt->core.hClient, hChannel, engineId, resetReason, rcPending,
        io, timing, budget, shared, sharedCapacity, ws);
    if (resetSt != NV_GSP_RM610_OK) {
        res.status = resetSt;
        *out = res;
        return res.status;
    }
    res.resetChannelSucceeded = true;
    res.hardwareEvicted = true;

    // 3. Hardware eviction confirmed by GSP-RM: safe to lift this channel's quarantine
    //    and tear down the faulted channel handles cleanly!
    targetSubmit->faulted = false;
    targetSubmit->obligations = {};

    NVGspRmTeardown610Result td = {};
    NVGspRm610Status tdSt = NV_GSP_RM610_ERR_ARGUMENT;
    if (engine == NV_RECOVERY_ENG_CE) {
        tdSt = nvGspTeardownGa107CeChannel610(
            &rt->session, io, timing, budget, shared, sharedCapacity, &rt->ceChannel, ws, &td);
        if (tdSt == NV_GSP_RM610_OK && td.remainingCount == 0u) {
            rt->ceChannelReady = false;
            res.channelTornDown = true;
        }
    } else if (engine == NV_RECOVERY_ENG_COMPUTE) {
        tdSt = nvGspTeardownGa107ComputeChannel610(
            &rt->session, io, timing, budget, shared, sharedCapacity, &rt->computeChannel, ws, &td);
        if (tdSt == NV_GSP_RM610_OK && td.remainingCount == 0u) {
            rt->computeChannelReady = false;
            rt->computeContextInitialized = false;
            res.channelTornDown = true;
        }
    } else {
        tdSt = nvGspTeardownGa107GraphicsChannel610(
            &rt->session, io, timing, budget, shared, sharedCapacity, opt3dChannel, ws, &td);
        if (tdSt == NV_GSP_RM610_OK && td.remainingCount == 0u) {
            res.channelTornDown = true;
        }
    }
    if (!res.channelTornDown) {
        // Re-quarantine conservatively if RM handle teardown failed!
        targetSubmit->faulted = true;
        targetSubmit->obligations.quarantineChannel = true;
        res.status = (tdSt != NV_GSP_RM610_OK) ? tdSt : NV_GSP_RM610_ERR_RM_STATUS;
        *out = res;
        return res.status;
    }

    // 4. Lift buffer quarantine ONLY if NO other engine channel remains faulted.
    const NVU32 cleared = nvGa107ClearBufferQuarantineIfAllChannelsHealthy610(rt, opt3dSubmit);
    res.unquarantinedBufferCount = cleared;
    res.bufferQuarantineCleared =
        (!rt->session.faulted && !rt->ceSubmit.faulted && !rt->computeSubmit.faulted &&
         !(opt3dSubmit && opt3dSubmit->faulted));
    if (res.bufferQuarantineCleared && !rt->events.fatalGspEventObserved &&
        !rt->events.lockdownEngaged && !rt->events.recoveryActionRequired) {
        rt->events.rcFaulted = false;
        rt->events.mmuFaultObserved = false;
    }
    res.status = NV_GSP_RM610_OK;
    *out = res;
    return res.status;
}

#endif // NV_GA107_CHANNEL_RECOVERY610_HPP
