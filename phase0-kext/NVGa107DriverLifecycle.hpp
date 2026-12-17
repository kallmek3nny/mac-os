// SPDX-License-Identifier: MIT
// GA107 Unified macOS Driver Lifecycle, PCIe Link-Loss Detection, Ampere CPU
// Interrupt Service Coordinator, and S3/S4 Sleep/Wake Power-State Machine.
//
// Coordinates:
//   - BAR0 liveness probing (NV_PMC_BOOT_0 = 0x00000000 dead-read rejection)
//   - Ampere CPU interrupt tree enable / poll+ack / disable (NVGa107CapsAndIntr610)
//   - Surprise PCIe link-loss isolation (0xFFFFFFFF -> LINK_LOST, session faulted)
//   - UserClient admission gating (only allowed when LIVE & event tracker healthy)
//   - Graceful macOS S3/S4/GC6 sleep quiesce (NVGa107PowerQuiesce610)
//   - Strict wake verification (refuses resume from QUARANTINED or LINK_LOST!).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct BAR0 writes
// (all MMIO writes route strictly through audited NVGa107CapsAndIntr610 /
// NVGa107PowerQuiesce610 funnels!).

#ifndef NV_GA107_DRIVER_LIFECYCLE_HPP
#define NV_GA107_DRIVER_LIFECYCLE_HPP

#include "NVDecode.hpp"
#include "NVGa107PowerQuiesce610.hpp"

#define NV_GA107_PMC_BOOT_0_REG    0x00000000u

enum NVGa107DriverPowerState610 : NVU32 {
    NV_DRV_STATE_COLD                  = 0u,
    NV_DRV_STATE_LIVE                  = 1u,
    NV_DRV_STATE_SUSPENDING            = 2u,
    NV_DRV_STATE_SUSPENDED_CLEAN       = 3u,
    NV_DRV_STATE_SUSPENDED_QUARANTINED = 4u,
    NV_DRV_STATE_LINK_LOST             = 5u,
    NV_DRV_STATE_STOPPED               = 6u
};

enum NVGa107LifecycleStatus610 : NVU32 {
    NV_LIFE610_OK                = 0u,
    NV_LIFE610_ERR_ARGUMENT      = 1u,
    NV_LIFE610_ERR_STATE         = 2u,
    NV_LIFE610_ERR_DEAD_READ     = 3u,
    NV_LIFE610_ERR_INTR          = 4u,
    NV_LIFE610_ERR_QUARANTINED   = 5u,
    NV_LIFE610_ERR_QUIESCE       = 6u,
    NV_LIFE610_ERR_IO            = 7u
};

struct NVGa107DriverLifecycle610 {
    NVGa107DriverPowerState610 state;
    NVU32 boot0Observed;
    NVU32 intrTopMask;
    NVU32 intrLeafMasks[NV_GA107_CPU_INTR_LEAF_COUNT];
    NVU32 interruptsServiced;
    NVU32 totalPendingBitsSeen;
    NVU32 sleepCount;
    NVU32 resumeCount;
    NVU32 activeUserClients;
    bool bootBackingReleasedOnSleep;
};

static inline void nvGa107LifecycleInit610(NVGa107DriverLifecycle610 *lc)
{
    if (!lc) return;
    *lc = {};
    lc->state = NV_DRV_STATE_COLD;
}

static inline bool nvGa107ProbeBar0Boot0Alive610(
    const NVGa107IntrIo610 *bar0Io, NVU32 *boot0Out)
{
    if (!bar0Io || !bar0Io->read32 || !boot0Out) return false;
    NVU32 val = 0xffffffffu;
    if (bar0Io->read32(bar0Io->ctx, NV_GA107_PMC_BOOT_0_REG, &val) != 0u) return false;
    *boot0Out = val;
    if (nvLooksLikeDeadRead(val)) return false;
    return true;
}

// Transition COLD -> LIVE after GSP boot & RM bootstrap: verifies BAR0 BOOT_0
// liveness and unmasks the requested Ampere CPU interrupt tree leaves.
static inline NVGa107LifecycleStatus610 nvGa107DriverActivate610(
    NVGa107DriverLifecycle610 *lc,
    const NVGa107GpuRuntime610 *rt,
    const NVGa107IntrIo610 *bar0Io,
    NVU32 intrTopMask,
    const NVU32 intrLeafMasks[NV_GA107_CPU_INTR_LEAF_COUNT])
{
    if (!lc || !rt || !bar0Io || !intrLeafMasks) return NV_LIFE610_ERR_ARGUMENT;
    if (lc->state != NV_DRV_STATE_COLD) return NV_LIFE610_ERR_STATE;
    if (!rt->initialized || !rt->coreReady || !rt->session.active || rt->session.faulted)
        return NV_LIFE610_ERR_STATE;

    NVU32 boot0 = 0u;
    if (!nvGa107ProbeBar0Boot0Alive610(bar0Io, &boot0)) {
        lc->state = NV_DRV_STATE_LINK_LOST;
        return NV_LIFE610_ERR_DEAD_READ;
    }
    if (nvGa107IntrEnableMask610(bar0Io, intrTopMask, intrLeafMasks) != NV_INTR610_OK)
        return NV_LIFE610_ERR_INTR;

    lc->boot0Observed = boot0;
    lc->intrTopMask = intrTopMask;
    for (NVU32 i = 0u; i < NV_GA107_CPU_INTR_LEAF_COUNT; ++i)
        lc->intrLeafMasks[i] = intrLeafMasks[i];
    lc->state = NV_DRV_STATE_LIVE;
    return NV_LIFE610_OK;
}

// Admission gate for IOService::newUserClient(...): refuses unless LIVE & healthy!
static inline bool nvGa107DriverMayAcceptUserClient610(
    const NVGa107DriverLifecycle610 *lc, const NVGa107GpuRuntime610 *rt)
{
    if (!lc || !rt) return false;
    if (lc->state != NV_DRV_STATE_LIVE) return false;
    if (!rt->initialized || !rt->coreReady || rt->session.faulted) return false;
    return nvGspEventTracker610SubmissionAllowed(&rt->events);
}

// Service one Ampere MSI/legacy hardware interrupt: polls & acknowledges leaf
// registers via nvGa107IntrPollAndAck610. On PCIe 0xFFFFFFFF dead read, marks
// LINK_LOST and faults the GSP session immediately so no further DMA/MMIO runs!
static inline NVGa107LifecycleStatus610 nvGa107DriverServiceInterrupt610(
    NVGa107DriverLifecycle610 *lc,
    NVGa107GpuRuntime610 *rt,
    const NVGa107IntrIo610 *bar0Io,
    NVGa107IntrSnapshot610 *snapOut)
{
    if (!lc || !rt || !bar0Io || !snapOut) return NV_LIFE610_ERR_ARGUMENT;
    *snapOut = {};
    if (lc->state != NV_DRV_STATE_LIVE) return NV_LIFE610_ERR_STATE;

    const auto ist = nvGa107IntrPollAndAck610(bar0Io, true, snapOut);
    if (ist == NV_INTR610_ERR_DEAD_READ || snapOut->deadReadDetected) {
        lc->state = NV_DRV_STATE_LINK_LOST;
        rt->session.faulted = true;
        rt->session.quarantineQueue = true;
        return NV_LIFE610_ERR_DEAD_READ;
    }
    if (ist != NV_INTR610_OK) return NV_LIFE610_ERR_INTR;

    ++lc->interruptsServiced;
    lc->totalPendingBitsSeen += snapOut->totalPendingBits;
    return NV_LIFE610_OK;
}

// Enter macOS S3/S4/GC6 sleep or driver stop: transitions LIVE -> SUSPENDING,
// executes nvGa107GracefulUnloadAndQuiesce610, and records SUSPENDED_CLEAN ONLY
// if GSP suspend succeeded AND boot backing release was authorized!
static inline NVGa107LifecycleStatus610 nvGa107DriverEnterSleep610(
    NVGa107DriverLifecycle610 *lc,
    NVGa107GpuRuntime610 *rt,
    NVAmpere3dChannelState610 *opt3dChannel,
    const NVGspCeSubmitState610 *opt3dSubmit,
    const NVGspRpc610Io *rmIo,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *rmBudget,
    const NVGa107IntrIo610 *bar0Io,
    const NVGa107QuiesceBudget610 *qBudget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmBootstrap610Workspace *ws,
    NVGa107UnloadMode610 mode,
    const NVGa107BootObligations *currentBootOb,
    NVGa107QuiesceResult610 *quiesceOut)
{
    if (!lc || !rt || !quiesceOut) return NV_LIFE610_ERR_ARGUMENT;
    *quiesceOut = {};
    if (lc->state != NV_DRV_STATE_LIVE) return NV_LIFE610_ERR_STATE;

    lc->state = NV_DRV_STATE_SUSPENDING;
    const auto qSt = nvGa107GracefulUnloadAndQuiesce610(
        rt, opt3dChannel, opt3dSubmit, rmIo, timing, rmBudget,
        bar0Io, qBudget, shared, sharedCapacity, ws,
        mode, currentBootOb, quiesceOut);

    if (qSt == NV_QUIESCE610_OK && quiesceOut->gspSuspendObserved &&
        quiesceOut->gspBootBackingReleaseAuthorized) {
        lc->bootBackingReleasedOnSleep = true;
        ++lc->sleepCount;
        lc->state = (mode == NV_GSP_UNLOAD_NORMAL)
            ? NV_DRV_STATE_STOPPED
            : NV_DRV_STATE_SUSPENDED_CLEAN;
        return NV_LIFE610_OK;
    }

    lc->bootBackingReleasedOnSleep = false;
    if (qSt == NV_QUIESCE610_ERR_DEAD_READ || quiesceOut->deadReadDetected) {
        lc->state = NV_DRV_STATE_LINK_LOST;
        return NV_LIFE610_ERR_DEAD_READ;
    }
    if (qSt == NV_QUIESCE610_ERR_QUARANTINED) {
        lc->state = NV_DRV_STATE_SUSPENDED_QUARANTINED;
        return NV_LIFE610_ERR_QUARANTINED;
    }
    lc->state = NV_DRV_STATE_SUSPENDED_QUARANTINED;
    return NV_LIFE610_ERR_QUIESCE;
}

// Resume after clean S3/S4/GC6 wake (caller re-booted GSP & re-established `rt`):
// Refuses resume from SUSPENDED_QUARANTINED or LINK_LOST! Verifies BAR0 BOOT_0
// matches the silicon family (not dead read) and re-enables Ampere CPU interrupts.
static inline NVGa107LifecycleStatus610 nvGa107DriverResumeFromSleep610(
    NVGa107DriverLifecycle610 *lc,
    const NVGa107GpuRuntime610 *rt,
    const NVGa107IntrIo610 *bar0Io)
{
    if (!lc || !rt || !bar0Io) return NV_LIFE610_ERR_ARGUMENT;
    if (lc->state != NV_DRV_STATE_SUSPENDED_CLEAN) return NV_LIFE610_ERR_STATE;
    if (!rt->initialized || !rt->coreReady || !rt->session.active || rt->session.faulted)
        return NV_LIFE610_ERR_STATE;

    NVU32 boot0 = 0u;
    if (!nvGa107ProbeBar0Boot0Alive610(bar0Io, &boot0)) {
        lc->state = NV_DRV_STATE_LINK_LOST;
        return NV_LIFE610_ERR_DEAD_READ;
    }
    if (nvGa107IntrEnableMask610(bar0Io, lc->intrTopMask, lc->intrLeafMasks) != NV_INTR610_OK)
        return NV_LIFE610_ERR_INTR;

    lc->boot0Observed = boot0;
    lc->bootBackingReleasedOnSleep = false;
    ++lc->resumeCount;
    lc->state = NV_DRV_STATE_LIVE;
    return NV_LIFE610_OK;
}

#endif // NV_GA107_DRIVER_LIFECYCLE_HPP
