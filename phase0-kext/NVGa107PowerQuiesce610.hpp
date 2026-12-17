// SPDX-License-Identifier: MIT
// GA107 (RTX 3050 Mobile) 610.57.04 Graceful GSP-RM Unload, macOS Power-State
// Sleep/Quiesce Sequence, and Boot-DMA Obligation Retirement Gate.
//
// 610.57.04 source anchors (reference/open-gpu-kernel-modules):
//   inc/kernel/vgpu/rpc_global_enums.h:57:
//     NV_VGPU_MSG_FUNCTION_UNLOADING_GUEST_DRIVER = 47.
//   generated/g_rpc-structures.h:315-320 + Clang x86_64 LP64 dump:
//     rpc_unloading_guest_driver_v1F_07: sizeof=8, align=4:
//       bInPMTransition=+0 (u8), bGc6Entering=+1 (u8), newLevel=+4 (u32).
//   ctrl/ctrl2080/ctrl2080gpu.h:403-408 & src/nvidia/src/kernel/gpu/gsp/kernel_gsp.c:5215-5241:
//     LEVEL_0 = 0 (normal unload), LEVEL_3 = 3 (S3 suspend/sleep),
//     LEVEL_7 = 7 (S4 hibernate).
//   src/nvidia/src/kernel/gpu/gsp/arch/turing/kernel_gsp_tu102.c:333-358:
//     _kgspIsProcessorSuspended reads NV_PGSP_FALCON_MAILBOX0 (0x00110040)
//     and checks LIBOS_INTERRUPT_PROCESSOR_SUSPENDED = 0x80000000.
//     CRITICAL SAFETY HARDENING: we explicitly reject 0xFFFFFFFF dead reads
//     BEFORE testing bit 31 so an unreachable PCIe BAR0 never falsely reports
//     GSP suspended!
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GA107_POWER_QUIESCE610_HPP
#define NV_GA107_POWER_QUIESCE610_HPP

#include "NVAmpere3d610.hpp"
#include "NVGa107BootBacking.hpp"
#include "NVGa107CapsAndIntr610.hpp"
#include "NVGa107GpuRuntime610.hpp"

// 610.57.04 RPC ID, Clang LP64 struct size, power levels, & GSP mailbox register.
#define NV_GSP_RPC610_FN_UNLOADING_GUEST_DRIVER      47u
#define NV_GSP_RM_UNLOADING_GUEST_DRIVER_BYTES       8u

#define NV_GSP_PM_LEVEL_NORMAL_UNLOAD                0u
#define NV_GSP_PM_LEVEL_SUSPEND_S3                   3u
#define NV_GSP_PM_LEVEL_HIBERNATE_S4                 7u

#define NV_PGSP_FALCON_MAILBOX0_REG                  0x00110040u
#define NV_GSP_LIBOS_PROCESSOR_SUSPENDED_BIT         0x80000000u

enum NVGa107UnloadMode610 {
    NV_GSP_UNLOAD_NORMAL = 0,
    NV_GSP_UNLOAD_SUSPEND_S3,
    NV_GSP_UNLOAD_HIBERNATE_S4,
    NV_GSP_UNLOAD_GC6_ENTER
};

enum NVGa107QuiesceStatus610 {
    NV_QUIESCE610_NOT_ATTEMPTED = 0,
    NV_QUIESCE610_OK,
    NV_QUIESCE610_DISABLED,
    NV_QUIESCE610_ERR_ARGUMENT,
    NV_QUIESCE610_ERR_BUDGET,
    NV_QUIESCE610_ERR_QUARANTINED,
    NV_QUIESCE610_ERR_INTR,
    NV_QUIESCE610_ERR_UNLOAD_RPC,
    NV_QUIESCE610_ERR_DEAD_READ,
    NV_QUIESCE610_ERR_SUSPEND_TIMEOUT,
    NV_QUIESCE610_ERR_IO,
    NV_QUIESCE610_ERR_CLOCK
};

struct NVGa107QuiesceBudget610 {
    NVU32 pollIntervalUs;
    NVU32 suspendTimeoutUs;
    NVU32 maxPollAttempts;
    NVGspWprU64 maxElapsedUs;
};

struct NVGa107QuiesceResult610 {
    NVGa107QuiesceStatus610 status;
    NVGa107RuntimeTeardownReport610 runtimeTeardown;
    bool graphicsChannelFreed;
    bool graphicsChannelPinned;
    bool interruptsDisabled;
    bool unloadRpcSent;
    bool unloadRpcSucceeded;
    bool gspSuspendObserved;
    bool deadReadDetected;
    NVU32 lastMailbox0;
    NVU32 suspendPollAttempts;
    bool gspBootBackingReleaseAuthorized;
    NVGa107BootObligations remainingBootObligations;
};

static inline bool nvGspBuildUnloadingGuestDriver610(
    NVGa107UnloadMode610 mode,
    unsigned char out[NV_GSP_RM_UNLOADING_GUEST_DRIVER_BYTES])
{
    if (!out) return false;
    for (NVU32 i = 0u; i < NV_GSP_RM_UNLOADING_GUEST_DRIVER_BYTES; ++i) out[i] = 0u;

    bool inPm = false;
    bool gc6 = false;
    NVU32 level = NV_GSP_PM_LEVEL_NORMAL_UNLOAD;
    switch (mode) {
    case NV_GSP_UNLOAD_NORMAL:
        inPm = false; gc6 = false; level = NV_GSP_PM_LEVEL_NORMAL_UNLOAD;
        break;
    case NV_GSP_UNLOAD_SUSPEND_S3:
        inPm = true; gc6 = false; level = NV_GSP_PM_LEVEL_SUSPEND_S3;
        break;
    case NV_GSP_UNLOAD_HIBERNATE_S4:
        inPm = true; gc6 = false; level = NV_GSP_PM_LEVEL_HIBERNATE_S4;
        break;
    case NV_GSP_UNLOAD_GC6_ENTER:
        inPm = true; gc6 = true; level = NV_GSP_PM_LEVEL_SUSPEND_S3;
        break;
    default:
        return false;
    }
    out[0u] = inPm ? 1u : 0u;
    out[1u] = gc6 ? 1u : 0u;
    nvGspRm610Put32(out + 4u, level);
    return true;
}

static inline NVGspRm610Status nvGspRmSendUnloadingGuestDriver610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmBootstrap610Workspace *workspace,
    NVGa107UnloadMode610 mode,
    NVGspRpc610CallResult *rpcOut)
{
    if (!session || !io || !timing || !budget || !shared || !workspace || !rpcOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!io->allowWrites) return NV_GSP_RM610_DISABLED;
    if (!nvGspBuildUnloadingGuestDriver610(mode, workspace->reqBuf))
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVGspRpc610Request req = {
        NV_GSP_RPC610_FN_UNLOADING_GUEST_DRIVER,
        workspace->reqBuf,
        NV_GSP_RM_UNLOADING_GUEST_DRIVER_BYTES,
        true,
        false
    };
    const auto st = nvGspRpc610Call(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &req, workspace->respBuf, sizeof(workspace->respBuf), rpcOut);
    if (st == NV_GSP_RPC610_DISABLED) return NV_GSP_RM610_DISABLED;
    if (st != NV_GSP_RPC610_OK) return NV_GSP_RM610_ERR_RPC_TRANSPORT;
    if (rpcOut->rpcResult != 0u) return NV_GSP_RM610_ERR_RM_STATUS;
    return NV_GSP_RM610_OK;
}

// Execute the full ordered macOS stop() / setPowerState(sleep) quiesce sequence:
//   1. Teardown optional 3D channel (unless quarantined)
//   2. Teardown GPU runtime (Compute -> Copy -> buffers -> virtual -> core RM)
//   3. Disable Ampere CPU interrupt tree (TOP0_EN_CLEAR -> LEAF_EN_CLEAR)
//   4. Send UNLOADING_GUEST_DRIVER (fn=47) over live 610 RPC queue
//   5. Poll NV_PGSP_FALCON_MAILBOX0 (0x00110040) for PROCESSOR_SUSPENDED
//      (0x80000000), explicitly rejecting 0xFFFFFFFF dead reads!
//   6. Authorize releasing live GSP boot DMA backing ONLY when all steps
//      succeeded with zero quarantined channels/buffers (preserving any
//      independent promRestorePending obligation!).
static inline NVGa107QuiesceStatus610 nvGa107GracefulUnloadAndQuiesce610(
    NVGa107GpuRuntime610 *rt,
    NVAmpere3dChannelState610 *opt3dChannel,
    const NVGspCeSubmitState610 *opt3dSubmit,
    const NVGspRpc610Io *rmIo,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *rmBudget,
    const NVGa107IntrIo610 *bar0Io,
    const NVGa107QuiesceBudget610 *qBudget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmBootstrap610Workspace *workspace,
    NVGa107UnloadMode610 mode,
    const NVGa107BootObligations *currentBootObligations,
    NVGa107QuiesceResult610 *out)
{
    if (!out) return NV_QUIESCE610_ERR_ARGUMENT;
    NVGa107QuiesceResult610 res = {};
    res.status = NV_QUIESCE610_NOT_ATTEMPTED;
    // Start conservatively: retain every currently-held boot obligation until proven safe!
    if (currentBootObligations) res.remainingBootObligations = *currentBootObligations;
    else {
        res.remainingBootObligations.retainWprReferencedBacking = true;
        res.remainingBootObligations.retainLibosList = true;
        res.remainingBootObligations.retainLibosReferencedBacking = true;
        res.remainingBootObligations.retainQueueBacking = true;
    }

    if (!rt || !rmIo || !timing || !rmBudget || !bar0Io || !qBudget || !shared || !workspace ||
        !bar0Io->read32 || !bar0Io->write32 || !timing->nowUs || !timing->delayUs) {
        res.status = NV_QUIESCE610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }
    if (!qBudget->pollIntervalUs || !qBudget->suspendTimeoutUs || !qBudget->maxElapsedUs ||
        qBudget->pollIntervalUs > qBudget->suspendTimeoutUs ||
        !qBudget->maxPollAttempts || qBudget->maxPollAttempts > NV_GSP_RUN_MAX_WAIT_ITERATIONS) {
        res.status = NV_QUIESCE610_ERR_BUDGET;
        *out = res;
        return res.status;
    }
    if (!rmIo->allowWrites || !bar0Io->allowWrites) {
        res.status = NV_QUIESCE610_DISABLED;
        *out = res;
        return res.status;
    }

    // 1. Optional 3D channel teardown (skip if quarantined!).
    bool hasQuarantine = false;
    if (opt3dChannel && (opt3dChannel->obj3dAllocated || opt3dChannel->channelAllocated ||
                         opt3dChannel->tsgAllocated)) {
        const bool q3d = opt3dSubmit && (opt3dSubmit->faulted || opt3dSubmit->obligations.quarantineChannel);
        if (q3d) {
            res.graphicsChannelPinned = true;
            hasQuarantine = true;
        } else {
            NVGspRmTeardown610Result td3d = {};
            const auto st3 = nvGspTeardownGa107GraphicsChannel610(
                &rt->session, rmIo, timing, rmBudget, shared, sharedCapacity,
                opt3dChannel, workspace, &td3d);
            if (st3 == NV_GSP_RM610_OK && td3d.remainingCount == 0u) {
                res.graphicsChannelFreed = true;
            } else {
                res.graphicsChannelPinned = true;
                hasQuarantine = true;
            }
        }
    }

    // 2. Runtime teardown (Compute -> Copy -> buffers -> virtual -> core RM).
    const auto rtTd = nvGa107RuntimeTeardown610(
        rt, rmIo, timing, rmBudget, shared, sharedCapacity, workspace, &res.runtimeTeardown);
    if (rtTd == NV_RT610_ERR_QUARANTINED || res.runtimeTeardown.pinnedChannels ||
        res.runtimeTeardown.pinnedBuffers) {
        hasQuarantine = true;
    }

    // 3. Mask Ampere CPU interrupt tree before suspending GSP.
    if (nvGa107IntrDisableAll610(bar0Io) != NV_INTR610_OK) {
        res.status = NV_QUIESCE610_ERR_INTR;
        *out = res;
        return res.status;
    }
    res.interruptsDisabled = true;

    // 4. Send UNLOADING_GUEST_DRIVER (fn=47) if session is still alive & unfaulted.
    if (!rt->session.active || rt->session.faulted) {
        res.status = hasQuarantine ? NV_QUIESCE610_ERR_QUARANTINED : NV_QUIESCE610_ERR_UNLOAD_RPC;
        *out = res;
        return res.status;
    }
    res.unloadRpcSent = true;
    NVGspRpc610CallResult unloadRpc = {};
    const auto ust = nvGspRmSendUnloadingGuestDriver610(
        &rt->session, rmIo, timing, rmBudget, shared, sharedCapacity,
        workspace, mode, &unloadRpc);
    if (ust != NV_GSP_RM610_OK) {
        rt->session.faulted = true;
        rt->session.quarantineQueue = true;
        res.status = NV_QUIESCE610_ERR_UNLOAD_RPC;
        *out = res;
        return res.status;
    }
    res.unloadRpcSucceeded = true;

    // 5. Poll NV_PGSP_FALCON_MAILBOX0 (0x00110040) for LIBOS_INTERRUPT_PROCESSOR_SUSPENDED.
    NVGspBootPrefixClock clock = {};
    clock.source = *timing;
    clock.maxElapsedUs = qBudget->maxElapsedUs;
    if (rt->session.lastClockSample) {
        clock.monotonic.sampled = true;
        clock.monotonic.previous = rt->session.lastClockSample;
    }
    NVGspWprU64 now = 0ull;
    if (!nvGspBootPrefixNow(&clock, &now)) {
        rt->session.faulted = true;
        res.status = NV_QUIESCE610_ERR_CLOCK;
        *out = res;
        return res.status;
    }
    const NVGspWprU64 waitStart = clock.last;
    bool suspended = false;
    for (NVU32 attempt = 0u; attempt < qBudget->maxPollAttempts; ++attempt) {
        ++res.suspendPollAttempts;
        NVU32 mb0 = 0u;
        if (bar0Io->read32(bar0Io->ctx, NV_PGSP_FALCON_MAILBOX0_REG, &mb0) != 0u) {
            rt->session.faulted = true;
            res.status = NV_QUIESCE610_ERR_IO;
            *out = res;
            return res.status;
        }
        res.lastMailbox0 = mb0;
        if (mb0 == 0xffffffffu) {
            res.deadReadDetected = true;
            rt->session.faulted = true;
            rt->session.quarantineQueue = true;
            res.status = NV_QUIESCE610_ERR_DEAD_READ;
            *out = res;
            return res.status;
        }
        if ((mb0 & NV_GSP_LIBOS_PROCESSOR_SUSPENDED_BIT) != 0u) {
            suspended = true;
            break;
        }
        if (!nvGspBootPrefixNow(&clock, &now)) {
            rt->session.faulted = true;
            res.status = NV_QUIESCE610_ERR_CLOCK;
            *out = res;
            return res.status;
        }
        const NVGspWprU64 elapsed = clock.last - waitStart;
        if (elapsed >= qBudget->suspendTimeoutUs || attempt + 1u == qBudget->maxPollAttempts) {
            rt->session.faulted = true;
            rt->session.quarantineQueue = true;
            res.status = NV_QUIESCE610_ERR_SUSPEND_TIMEOUT;
            *out = res;
            return res.status;
        }
        const NVU32 rem = qBudget->suspendTimeoutUs - static_cast<NVU32>(elapsed);
        nvGspBootPrefixDelay(&clock, rem < qBudget->pollIntervalUs ? rem : qBudget->pollIntervalUs);
        if (!nvGspBootPrefixNow(&clock, &now)) {
            rt->session.faulted = true;
            res.status = NV_QUIESCE610_ERR_CLOCK;
            *out = res;
            return res.status;
        }
    }

    res.gspSuspendObserved = suspended;
    rt->session.active = false;
    if (clock.started) rt->session.lastClockSample = clock.last;

    // 6. Authorize releasing live GSP boot DMA backing ONLY when zero channels/buffers
    //    are quarantined AND GSP processor suspend was genuinely observed!
    if (suspended && !hasQuarantine && rtTd == NV_RT610_OK) {
        res.gspBootBackingReleaseAuthorized = true;
        res.remainingBootObligations.retainWprReferencedBacking = false;
        res.remainingBootObligations.retainLibosList = false;
        res.remainingBootObligations.retainLibosReferencedBacking = false;
        res.remainingBootObligations.retainQueueBacking = false;
        res.status = NV_QUIESCE610_OK;
    } else {
        res.status = NV_QUIESCE610_ERR_QUARANTINED;
    }
    *out = res;
    return res.status;
}

#endif // NV_GA107_POWER_QUIESCE610_HPP
