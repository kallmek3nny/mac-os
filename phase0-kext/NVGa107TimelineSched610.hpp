// SPDX-License-Identifier: MIT
// GA107 Ampere Hardware 64-Bit Timeline Semaphore Encoders (AMPERE_CHANNEL_GPFIFO_A
// = 0xC56F) and Pipelined Multi-In-Flight Cross-Engine Ring Scheduler.
//
// All host-channel method offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc56f.h:
//   NVC56F_NOP            = 0x0008 (:74)
//   NVC56F_SEM_ADDR_LO    = 0x005c (:206, OFFSET 31:2 -> 4B/8B aligned)
//   NVC56F_SEM_ADDR_HI    = 0x0060 (:208, OFFSET 7:0 -> 40-bit VA ceiling)
//   NVC56F_SEM_PAYLOAD_LO = 0x0064 (:210)
//   NVC56F_SEM_PAYLOAD_HI = 0x0068 (:212)
//   NVC56F_SEM_EXECUTE    = 0x006c (:214-246:
//       OP[2:0]: ACQUIRE=0, RELEASE=1, ACQ_STRICT_GEQ=2, ACQ_CIRC_GEQ=3, REDUCTION=6
//       ACQUIRE_SWITCH_TSG[12]=1, RELEASE_WFI[20]=1, PAYLOAD_SIZE_64BIT[24]=1,
//       RELEASE_TIMESTAMP[25]=1, REDUCTION[30:27]: INC=6, UNSIGNED[31]=1)
//   NVC56F_WFI            = 0x0078 (:247-251: SCOPE_ALL=1).
//
// Enables GPU-to-GPU cross-engine synchronization (e.g. 3D 0xC797 signals
// 64-bit timeline S=N -> Copy Engine 0xC7B5 hardware-waits S>=N before PRIME
// offload -> CPU pipelines Frame N+1 without stalling!) with full quarantine
// safety if any in-flight ticket times out.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct BAR0 writes
// (doorbell ring routes strictly through audited nvGspCeRingDoorbell610!).

#ifndef NV_GA107_TIMELINE_SCHED610_HPP
#define NV_GA107_TIMELINE_SCHED610_HPP

#include "NVAmpereCompute610.hpp"
#include "NVGspCeSubmitRunner610.hpp"

// Verified clc56f.h GPFIFO host-channel method byte offsets (subchannel 0).
#define NV_C56F_HOST_SUBCHANNEL                    0u
#define NV_C56F_NOP                                0x0008u
#define NV_C56F_SEM_ADDR_LO                        0x005cu
#define NV_C56F_SEM_ADDR_HI                        0x0060u
#define NV_C56F_SEM_PAYLOAD_LO                     0x0064u
#define NV_C56F_SEM_PAYLOAD_HI                     0x0068u
#define NV_C56F_SEM_EXECUTE                        0x006cu
#define NV_C56F_WFI                                0x0078u

// Verified clc56f.h SEM_EXECUTE bitfields.
#define NV_C56F_SEM_OP_ACQUIRE                     0u
#define NV_C56F_SEM_OP_RELEASE                     1u
#define NV_C56F_SEM_OP_ACQ_STRICT_GEQ              2u
#define NV_C56F_SEM_OP_ACQ_CIRC_GEQ                3u
#define NV_C56F_SEM_OP_REDUCTION                   6u
#define NV_C56F_SEM_ACQUIRE_SWITCH_TSG_BIT         (1u << 12)
#define NV_C56F_SEM_RELEASE_WFI_BIT                (1u << 20)
#define NV_C56F_SEM_PAYLOAD_64BIT_BIT              (1u << 24)
#define NV_C56F_SEM_RELEASE_TIMESTAMP_BIT          (1u << 25)
#define NV_C56F_SEM_REDUCTION_INC_UNSIGNED         ((6u << 27) | (1u << 31))
#define NV_C56F_WFI_SCOPE_ALL                      1u

// Pushbuffer dword counts for host-channel timeline commands.
#define NV_C56F_TIMELINE_OP_DWORDS                 6u // INC header + ADDR_LO/HI + PAYLOAD_LO/HI + EXECUTE
#define NV_C56F_WFI_DWORDS                         2u
#define NV_GA107_TIMELINE_MAX_IN_FLIGHT            8u

// ---------------------------------------------------------------------------
// 1. Hardware 64-bit Timeline Semaphore Pushbuffer Encoders (clc56f.h)
// ---------------------------------------------------------------------------

// Emit 6-dword GPU-to-GPU 64-bit timeline ACQUIRE (wait until *semVa >= targetVal).
// Sets ACQUIRE_SWITCH_TSG=1 so the GPU scheduler yields cleanly without deadlocking!
static inline bool nvC56fEmitTimelineWait64(
    NVGspWprU64 semGpuVa, NVGspWprU64 targetValue, bool switchTsg,
    NVU32 outDwords[NV_C56F_TIMELINE_OP_DWORDS])
{
    if (!outDwords || !nvAmpereComputeVa40Valid(semGpuVa, 8ull, 8u)) return false;
    outDwords[0] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C56F_HOST_SUBCHANNEL, NV_C56F_SEM_ADDR_LO, 5u);
    outDwords[1] = static_cast<NVU32>(semGpuVa & 0xfffffffcu);
    outDwords[2] = static_cast<NVU32>((semGpuVa >> 32) & 0xffu);
    outDwords[3] = static_cast<NVU32>(targetValue & 0xffffffffull);
    outDwords[4] = static_cast<NVU32>(targetValue >> 32);
    outDwords[5] = NV_C56F_SEM_OP_ACQ_STRICT_GEQ |
                   (switchTsg ? NV_C56F_SEM_ACQUIRE_SWITCH_TSG_BIT : 0u) |
                   NV_C56F_SEM_PAYLOAD_64BIT_BIT;
    return true;
}

// Emit 6-dword GPU-to-GPU / GPU-to-CPU 64-bit timeline RELEASE (writes targetValue
// after optional WFI and optional 64-bit PTIMER timestamp in bytes [8..15]!).
static inline bool nvC56fEmitTimelineSignal64(
    NVGspWprU64 semGpuVa, NVGspWprU64 signalValue, bool waitForIdle, bool writeTimestamp,
    NVU32 outDwords[NV_C56F_TIMELINE_OP_DWORDS])
{
    const NVGspWprU64 span = writeTimestamp ? 16ull : 8ull;
    const NVU32 align = writeTimestamp ? 16u : 8u;
    if (!outDwords || !nvAmpereComputeVa40Valid(semGpuVa, span, align)) return false;
    outDwords[0] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C56F_HOST_SUBCHANNEL, NV_C56F_SEM_ADDR_LO, 5u);
    outDwords[1] = static_cast<NVU32>(semGpuVa & 0xfffffffcu);
    outDwords[2] = static_cast<NVU32>((semGpuVa >> 32) & 0xffu);
    outDwords[3] = static_cast<NVU32>(signalValue & 0xffffffffull);
    outDwords[4] = static_cast<NVU32>(signalValue >> 32);
    outDwords[5] = NV_C56F_SEM_OP_RELEASE |
                   (waitForIdle ? NV_C56F_SEM_RELEASE_WFI_BIT : 0u) |
                   NV_C56F_SEM_PAYLOAD_64BIT_BIT |
                   (writeTimestamp ? NV_C56F_SEM_RELEASE_TIMESTAMP_BIT : 0u);
    return true;
}

// Emit 6-dword atomic unsigned 32-bit hardware semaphore increment (REDUCTION_INC).
static inline bool nvC56fEmitAtomicIncrement32(
    NVGspWprU64 semGpuVa, NVU32 outDwords[NV_C56F_TIMELINE_OP_DWORDS])
{
    if (!outDwords || !nvAmpereComputeVa40Valid(semGpuVa, 4ull, 4u)) return false;
    outDwords[0] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C56F_HOST_SUBCHANNEL, NV_C56F_SEM_ADDR_LO, 5u);
    outDwords[1] = static_cast<NVU32>(semGpuVa & 0xfffffffcu);
    outDwords[2] = static_cast<NVU32>((semGpuVa >> 32) & 0xffu);
    outDwords[3] = 0u;
    outDwords[4] = 0u;
    outDwords[5] = NV_C56F_SEM_OP_REDUCTION | NV_C56F_SEM_REDUCTION_INC_UNSIGNED;
    return true;
}

// Emit 2-dword host-channel WFI (SCOPE_ALL).
static inline bool nvC56fEmitHostWfi(NVU32 outDwords[NV_C56F_WFI_DWORDS])
{
    if (!outDwords) return false;
    outDwords[0] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C56F_HOST_SUBCHANNEL, NV_C56F_WFI, 1u);
    outDwords[1] = NV_C56F_WFI_SCOPE_ALL;
    return true;
}

// ---------------------------------------------------------------------------
// 2. Pipelined Multi-In-Flight Ring Scheduler (up to 8 concurrent submissions)
// ---------------------------------------------------------------------------

enum NVGa107TimelineStatus610 : NVU32 {
    NV_SCHED610_OK             = 0u,
    NV_SCHED610_ERR_ARGUMENT   = 1u,
    NV_SCHED610_ERR_STATE      = 2u,
    NV_SCHED610_ERR_RING_FULL  = 3u,
    NV_SCHED610_ERR_IO         = 4u,
    NV_SCHED610_ERR_TIMEOUT    = 5u,
    NV_SCHED610_ERR_FAULTED    = 6u,
    NV_SCHED610_ERR_DISABLED   = 7u
};

struct NVGa107TimelineTicket610 {
    bool active;
    NVGspWprU64 timelineValue;
    NVU32 gpFifoSlot;
    NVU32 pushSlotOffsetBytes;
    NVGspWprU64 submittedAtUs;
    NVGspWprU64 waitDependencyValue; // optional upstream cross-engine timeline value
};

struct NVGa107InFlightRing610 {
    bool initialized;
    bool faulted;
    NVU32 gpFifoEntries;
    NVU32 cpuPut;
    NVU32 lastObservedGpuGet;
    NVU32 workSubmitToken;
    NVU32 maxInFlight; // 1..NV_GA107_TIMELINE_MAX_IN_FLIGHT
    NVGspWprU64 nextTimelineValue;
    NVGspWprU64 completedTimelineValue;
    NVU32 totalSubmitted;
    NVU32 totalRetired;
    NVU32 activeCount;
    NVGa107TimelineTicket610 tickets[NV_GA107_TIMELINE_MAX_IN_FLIGHT];
    NVGspCeSubmitObligations610 obligations;
};

static inline NVGa107TimelineStatus610 nvGa107InFlightRingInit610(
    NVGa107InFlightRing610 *ring,
    NVU32 gpFifoEntries, NVU32 workSubmitToken, NVU32 maxInFlight)
{
    if (!ring || !gpFifoEntries || (gpFifoEntries & (gpFifoEntries - 1u)) != 0u ||
        gpFifoEntries < 4u || !maxInFlight || maxInFlight > NV_GA107_TIMELINE_MAX_IN_FLIGHT ||
        maxInFlight >= gpFifoEntries)
        return NV_SCHED610_ERR_ARGUMENT;
    *ring = {};
    ring->initialized = true;
    ring->gpFifoEntries = gpFifoEntries;
    ring->workSubmitToken = workSubmitToken;
    ring->maxInFlight = maxInFlight;
    ring->nextTimelineValue = 1ull;
    return NV_SCHED610_OK;
}

// Non-blocking poll: reads the 32-bit (or lower 32-bit monotonic) hardware timeline
// semaphore via `io->readSemaphore` and retires all in-flight tickets <= observed!
static inline NVGa107TimelineStatus610 nvGa107InFlightPollRetired610(
    NVGa107InFlightRing610 *ring,
    const NVGspCeSubmitIo610 *io,
    NVU32 *retiredNowOut)
{
    if (!ring || !io || !io->readSemaphore) return NV_SCHED610_ERR_ARGUMENT;
    if (retiredNowOut) *retiredNowOut = 0u;
    if (!ring->initialized) return NV_SCHED610_ERR_STATE;

    NVU32 hwVal32 = 0u;
    if (io->readSemaphore(io->ctx, &hwVal32) != 0u) return NV_SCHED610_ERR_IO;
    if (io->readUserd) {
        NVU32 gpGet = 0u;
        if (io->readUserd(io->ctx, 0x88u, &gpGet) == 0u && gpGet < ring->gpFifoEntries)
            ring->lastObservedGpuGet = gpGet;
    }

    const NVGspWprU64 observed = hwVal32;
    if (observed > ring->completedTimelineValue)
        ring->completedTimelineValue = observed;

    NVU32 retired = 0u;
    for (NVU32 i = 0u; i < ring->maxInFlight; ++i) {
        if (ring->tickets[i].active &&
            ring->tickets[i].timelineValue <= ring->completedTimelineValue) {
            ring->tickets[i] = {};
            --ring->activeCount;
            ++ring->totalRetired;
            ++retired;
        }
    }
    if (retiredNowOut) *retiredNowOut = retired;
    return NV_SCHED610_OK;
}

// Non-blocking async submission onto the hardware GPFIFO ring:
//   - Polls retired tickets first to reclaim slots
//   - Refuses if faulted, disabled, or ring is at maxInFlight capacity
//   - Writes pushbuffer dwords + GPFIFO entry + USERD GPPut + memory fence +
//     audited BAR0 doorbell (nvGspCeRingDoorbell610)
//   - Returns immediately with the assigned 64-bit timeline ticket!
static inline NVGa107TimelineStatus610 nvGa107InFlightSubmitAsync610(
    NVGa107InFlightRing610 *ring,
    const NVGspCeSubmitIo610 *io,
    const NVGspRunTiming *timing,
    const NVU32 *pushDwords, NVU32 pushDwordCount,
    NVGspWprU64 pushGpuVa, NVU32 pushOffsetBytes,
    NVGspWprU64 waitDependencyValue,
    NVGspWprU64 *assignedTimelineOut)
{
    if (!ring || !io || !timing || !pushDwords || !pushDwordCount || !assignedTimelineOut)
        return NV_SCHED610_ERR_ARGUMENT;
    *assignedTimelineOut = 0ull;
    if (!ring->initialized) return NV_SCHED610_ERR_STATE;
    if (ring->faulted) return NV_SCHED610_ERR_FAULTED;
    if (!io->allowWrites) return NV_SCHED610_ERR_DISABLED;
    if (!io->writePushbuffer || !io->writeGpfifoEntry || !io->writeUserd ||
        !io->fence || !io->write32 || !io->readSemaphore || !timing->nowUs)
        return NV_SCHED610_ERR_ARGUMENT;

    // Reclaim any already-completed tickets before checking ring capacity.
    (void)nvGa107InFlightPollRetired610(ring, io, nullptr);
    if (ring->activeCount >= ring->maxInFlight) return NV_SCHED610_ERR_RING_FULL;

    NVU32 freeIdx = ring->maxInFlight;
    for (NVU32 i = 0u; i < ring->maxInFlight; ++i) {
        if (!ring->tickets[i].active) { freeIdx = i; break; }
    }
    if (freeIdx >= ring->maxInFlight) return NV_SCHED610_ERR_RING_FULL;

    NVSubmitU64 gpEntry = 0ull;
    if (nvSubmitGpfifoEntry(pushGpuVa, pushDwordCount * 4u, &gpEntry) != NV_SUBMIT_PLAN_OK)
        return NV_SCHED610_ERR_ARGUMENT;

    NVGspWprU64 nowUs = 0ull;
    if (!timing->nowUs(timing->ctx, &nowUs)) return NV_SCHED610_ERR_IO;

    const NVU32 gpSlot = ring->cpuPut;
    const NVU32 nextPut = (ring->cpuPut + 1u) % ring->gpFifoEntries;

    if (io->writePushbuffer(io->ctx, pushOffsetBytes, pushDwords, pushDwordCount) != 0u)
        return NV_SCHED610_ERR_IO;
    if (io->writeGpfifoEntry(io->ctx, gpSlot, gpEntry) != 0u)
        return NV_SCHED610_ERR_IO;
    if (io->fence(io->ctx, NV_GSP_COMPLETION_FENCE_STORE) != 0u)
        return NV_SCHED610_ERR_IO;
    if (io->writeUserd(io->ctx, 0x8cu, nextPut) != 0u)
        return NV_SCHED610_ERR_IO;
    if (io->fence(io->ctx, NV_GSP_COMPLETION_FENCE_STORE) != 0u)
        return NV_SCHED610_ERR_IO;

    // Audited BAR0 doorbell write funnel (single write32 path!).
    NVGspCeSubmit610Status dbStatus = NV_CE_SUBMIT610_NOT_ATTEMPTED;
    if (nvGspCeRingDoorbell610(*io, NV_CE_SUBMIT610_DOORBELL_BAR0_REG,
                               ring->workSubmitToken, dbStatus) != 0u) {
        ring->faulted = true;
        ring->obligations.quarantineChannel = true;
        ring->obligations.quarantinePushbuffer = true;
        return NV_SCHED610_ERR_IO;
    }

    const NVGspWprU64 ticketVal = ring->nextTimelineValue++;
    ring->cpuPut = nextPut;
    ring->tickets[freeIdx] = {true, ticketVal, gpSlot, pushOffsetBytes, nowUs, waitDependencyValue};
    ++ring->activeCount;
    ++ring->totalSubmitted;
    *assignedTimelineOut = ticketVal;
    return NV_SCHED610_OK;
}

// Bounded wait for a specific timeline ticket to retire; on timeout, poisons the
// ring and raises quarantine obligations so no in-flight GPU buffers can be freed!
static inline NVGa107TimelineStatus610 nvGa107InFlightWaitForTimeline610(
    NVGa107InFlightRing610 *ring,
    const NVGspCeSubmitIo610 *io,
    const NVGspRunTiming *timing,
    const NVGspCeSubmitBudget610 *budget,
    NVGspWprU64 targetTimelineValue)
{
    if (!ring || !io || !timing || !budget || !targetTimelineValue ||
        !timing->nowUs || !timing->delayUs || !budget->maxPollAttempts || !budget->timeoutUs)
        return NV_SCHED610_ERR_ARGUMENT;
    if (!ring->initialized) return NV_SCHED610_ERR_STATE;
    if (ring->completedTimelineValue >= targetTimelineValue) return NV_SCHED610_OK;
    if (ring->faulted) return NV_SCHED610_ERR_FAULTED;

    NVGspWprU64 startUs = 0ull;
    if (!timing->nowUs(timing->ctx, &startUs)) return NV_SCHED610_ERR_IO;

    for (NVU32 attempt = 0u; attempt < budget->maxPollAttempts; ++attempt) {
        const auto pst = nvGa107InFlightPollRetired610(ring, io, nullptr);
        if (pst != NV_SCHED610_OK) {
            ring->faulted = true;
            ring->obligations.quarantineChannel = true;
            ring->obligations.quarantinePushbuffer = true;
            return pst;
        }
        if (ring->completedTimelineValue >= targetTimelineValue)
            return NV_SCHED610_OK;

        NVGspWprU64 curUs = 0ull;
        if (!timing->nowUs(timing->ctx, &curUs) || curUs < startUs) {
            ring->faulted = true;
            ring->obligations.quarantineChannel = true;
            return NV_SCHED610_ERR_IO;
        }
        if (curUs - startUs >= budget->timeoutUs) break;
        timing->delayUs(timing->ctx, budget->pollIntervalUs);
    }

    ring->faulted = true;
    ring->obligations.quarantineChannel = true;
    ring->obligations.quarantinePushbuffer = true;
    ring->obligations.quarantineTransferBuffers = true;
    return NV_SCHED610_ERR_TIMEOUT;
}

#endif // NV_GA107_TIMELINE_SCHED610_HPP
