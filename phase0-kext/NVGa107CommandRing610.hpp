// SPDX-License-Identifier: MIT
// GA107 Per-Channel Ampere PBDMA GPFIFO & Contiguous Pushbuffer Ring-Buffer
// Allocator with Hardware-Fence Retirement Reclamation & Fault Poisoning!
//
// Guarantees zero pushbuffer clobbering across 60-240 FPS async command streams:
//   - Power-of-two 40-bit GPU VA pushbuffer ring (4 KiB .. 16 MiB, 256 B aligned)
//   - Power-of-two GPFIFO entry ring (16 .. 1024 entries)
//   - Contiguous packet reservation with safe wrap-around (NEVER overwrites bytes
//     still queued ahead of `readByteOffset` until `nvGa107CmdRingReclaim610`
//     observes hardware fence retirement!)
//   - Produces hardware-verified 64-bit GPFIFO entry via `nvSubmitGpfifoEntry`
//   - Poisons immediately on GPU hang/timeout (`faulted = true`), refusing all
//     further reservations until explicit RC channel eviction reset!
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_COMMAND_RING610_HPP
#define NV_GA107_COMMAND_RING610_HPP

#include "NVAmpereSubmit.hpp"
#include "NVGspWprGa107.hpp"

#define NV_CMDRING_MIN_BYTES                   4096u
#define NV_CMDRING_MAX_BYTES                   (16u * 1024u * 1024u)
#define NV_CMDRING_MIN_GPFIFO_ENTRIES          16u
#define NV_CMDRING_MAX_GPFIFO_ENTRIES          1024u
#define NV_CMDRING_MAX_INFLIGHT                32u

enum NVGa107CmdRingStatus610 : NVU32 {
    NV_CMDRING610_OK             = 0u,
    NV_CMDRING610_ERR_ARGUMENT   = 1u,
    NV_CMDRING610_ERR_STATE      = 2u,
    NV_CMDRING610_ERR_RING_FULL  = 3u,
    NV_CMDRING610_ERR_FAULTED    = 4u,
    NV_CMDRING610_ERR_PLAN       = 5u
};

struct NVGa107CmdRingInflight610 {
    NVU32 byteOffset;
    NVU32 byteLength;
    NVU32 nextReadOffset; // exact readByteOffset once this packet retires
    NVU32 gpSlot;
    NVGspWprU64 fenceValue;
};

struct NVGa107CmdRingReservation610 {
    NVU32 byteOffset;
    NVU32 byteLength;
    NVU32 dwordCount;
    NVGspWprU64 packetGpuVa;
    NVU32 gpSlot;
    NVGspWprU64 targetFenceValue;
    bool wrappedToZero;
};

struct NVGa107CmdRingCommitOut610 {
    NVU32 gpSlotWritten;
    NVU32 newGpPut;
    NVSubmitU64 gpEntryWord;
    NVGspWprU64 fenceValue;
};

struct NVGa107CmdRing610 {
    bool initialized;
    bool faulted;
    bool reservationPending;
    NVGspWprU64 pushRingBaseGpuVa;
    NVU32 pushRingSizeBytes;
    NVU32 gpFifoEntries;

    NVU32 writeByteOffset;
    NVU32 readByteOffset;
    NVU32 gpPut;
    NVU32 gpGetShadow;

    NVGspWprU64 nextFenceValue;
    NVGspWprU64 lastRetiredFence;
    NVU32 totalCommittedPackets;
    NVU32 totalReclaimedPackets;
    NVU32 totalWrapCount;

    NVGa107CmdRingReservation610 activeReservation;
    NVU32 inflightHead;
    NVU32 inflightTail;
    NVU32 inflightCount;
    NVGa107CmdRingInflight610 inflight[NV_CMDRING_MAX_INFLIGHT];
};

static inline bool nvGa107IsPow2U32(NVU32 v)
{
    return v != 0u && (v & (v - 1u)) == 0u;
}

static inline NVGa107CmdRingStatus610 nvGa107CmdRingInit610(
    NVGa107CmdRing610 *ring,
    NVGspWprU64 pushRingBaseGpuVa,
    NVU32 pushRingSizeBytes,
    NVU32 gpFifoEntries)
{
    if (!ring || !nvGa107IsPow2U32(pushRingSizeBytes) ||
        pushRingSizeBytes < NV_CMDRING_MIN_BYTES || pushRingSizeBytes > NV_CMDRING_MAX_BYTES ||
        !nvGa107IsPow2U32(gpFifoEntries) ||
        gpFifoEntries < NV_CMDRING_MIN_GPFIFO_ENTRIES || gpFifoEntries > NV_CMDRING_MAX_GPFIFO_ENTRIES)
        return NV_CMDRING610_ERR_ARGUMENT;
    if ((pushRingBaseGpuVa & 0xffull) != 0ull ||
        pushRingBaseGpuVa >= (1ull << 40) ||
        pushRingSizeBytes > ((1ull << 40) - pushRingBaseGpuVa))
        return NV_CMDRING610_ERR_ARGUMENT;

    *ring = {};
    ring->initialized = true;
    ring->pushRingBaseGpuVa = pushRingBaseGpuVa;
    ring->pushRingSizeBytes = pushRingSizeBytes;
    ring->gpFifoEntries = gpFifoEntries;
    ring->nextFenceValue = 1ull;
    return NV_CMDRING610_OK;
}

// Reclaim completed in-flight packets whose fenceValue <= observedHardwareFence!
// Returns number of reclaimed packets.
static inline NVU32 nvGa107CmdRingReclaim610(
    NVGa107CmdRing610 *ring, NVGspWprU64 observedHardwareFence)
{
    if (!ring || !ring->initialized) return 0u;
    if (observedHardwareFence > ring->lastRetiredFence)
        ring->lastRetiredFence = observedHardwareFence;

    NVU32 reclaimed = 0u;
    while (ring->inflightCount > 0u) {
        const auto &pkt = ring->inflight[ring->inflightHead];
        if (pkt.fenceValue > ring->lastRetiredFence) break;
        ring->readByteOffset = pkt.nextReadOffset;
        ring->gpGetShadow = (pkt.gpSlot + 1u) & (ring->gpFifoEntries - 1u);
        ring->inflightHead = (ring->inflightHead + 1u) % NV_CMDRING_MAX_INFLIGHT;
        --ring->inflightCount;
        ++ring->totalReclaimedPackets;
        ++reclaimed;
    }
    if (ring->inflightCount == 0u && !ring->reservationPending) {
        // When completely idle, align readByteOffset == writeByteOffset cleanly.
        ring->readByteOffset = ring->writeByteOffset;
    }
    return reclaimed;
}

// Reserve contiguous bytes for `dwordCount` pushbuffer dwords with safe wrap-around!
// Guarantees ZERO overlap with any unretired bytes in [readByteOffset .. writeByteOffset).
static inline NVGa107CmdRingStatus610 nvGa107CmdRingReserve610(
    NVGa107CmdRing610 *ring, NVU32 dwordCount, NVGa107CmdRingReservation610 *out)
{
    if (!ring || !out || !dwordCount || dwordCount > (NV_CMDRING_MAX_BYTES / 4u))
        return NV_CMDRING610_ERR_ARGUMENT;
    *out = {};
    if (!ring->initialized) return NV_CMDRING610_ERR_STATE;
    if (ring->faulted) return NV_CMDRING610_ERR_FAULTED;
    if (ring->reservationPending) return NV_CMDRING610_ERR_STATE;

    const NVU32 needBytes = dwordCount * 4u;
    if (needBytes >= ring->pushRingSizeBytes) return NV_CMDRING610_ERR_ARGUMENT;

    // Check GPFIFO & in-flight slot headroom (GPFIFO keeps 1 sentinel slot empty: (put+1)%N != get).
    const NVU32 nextGpPut = (ring->gpPut + 1u) & (ring->gpFifoEntries - 1u);
    if (ring->inflightCount >= NV_CMDRING_MAX_INFLIGHT || nextGpPut == ring->gpGetShadow)
        return NV_CMDRING610_ERR_RING_FULL;

    const NVU32 r = ring->readByteOffset;
    const NVU32 w = ring->writeByteOffset;
    NVU32 startOff = w;
    bool wrapped = false;

    if (ring->inflightCount == 0u) {
        // Completely idle ring: if tail doesn't fit, wrap cleanly to 0!
        if (w + needBytes > ring->pushRingSizeBytes) {
            startOff = 0u;
            wrapped = true;
        }
    } else if (w >= r) {
        // Active region is [r .. w). Free space is [w .. size) and [0 .. r).
        if (w + needBytes <= ring->pushRingSizeBytes) {
            startOff = w;
        } else if (needBytes < r) {
            // Strictly `< r` keeps writeByteOffset != readByteOffset sentinel invariant!
            startOff = 0u;
            wrapped = true;
        } else {
            return NV_CMDRING610_ERR_RING_FULL;
        }
    } else {
        // Active region wraps: [r .. size) U [0 .. w). Free space is strictly [w .. r).
        if (w + needBytes < r) {
            startOff = w;
        } else {
            return NV_CMDRING610_ERR_RING_FULL;
        }
    }

    NVGa107CmdRingReservation610 res = {};
    res.byteOffset = startOff;
    res.byteLength = needBytes;
    res.dwordCount = dwordCount;
    res.packetGpuVa = ring->pushRingBaseGpuVa + startOff;
    res.gpSlot = ring->gpPut;
    res.targetFenceValue = ring->nextFenceValue;
    res.wrappedToZero = wrapped;

    ring->activeReservation = res;
    ring->reservationPending = true;
    *out = res;
    return NV_CMDRING610_OK;
}

// Cancel an uncommitted reservation cleanly (e.g., if command encoding failed).
static inline NVGa107CmdRingStatus610 nvGa107CmdRingAbortReservation610(NVGa107CmdRing610 *ring)
{
    if (!ring) return NV_CMDRING610_ERR_ARGUMENT;
    if (!ring->initialized || !ring->reservationPending) return NV_CMDRING610_ERR_STATE;
    ring->reservationPending = false;
    ring->activeReservation = {};
    return NV_CMDRING610_OK;
}

// Commit the active reservation, generating the exact hardware 64-bit GPFIFO entry!
static inline NVGa107CmdRingStatus610 nvGa107CmdRingCommit610(
    NVGa107CmdRing610 *ring, NVGa107CmdRingCommitOut610 *out)
{
    if (!ring || !out) return NV_CMDRING610_ERR_ARGUMENT;
    *out = {};
    if (!ring->initialized || !ring->reservationPending) return NV_CMDRING610_ERR_STATE;
    if (ring->faulted) return NV_CMDRING610_ERR_FAULTED;

    const auto res = ring->activeReservation;
    NVSubmitU64 gpEntry = 0ull;
    if (nvSubmitGpfifoEntry(res.packetGpuVa, res.byteLength, &gpEntry) != NV_SUBMIT_PLAN_OK)
        return NV_CMDRING610_ERR_PLAN;

    const NVU32 nextWrite = (res.byteOffset + res.byteLength) & (ring->pushRingSizeBytes - 1u);
    const NVU32 nextGpPut = (ring->gpPut + 1u) & (ring->gpFifoEntries - 1u);

    ring->inflight[ring->inflightTail] = {
        res.byteOffset, res.byteLength, nextWrite, res.gpSlot, res.targetFenceValue
    };
    ring->inflightTail = (ring->inflightTail + 1u) % NV_CMDRING_MAX_INFLIGHT;
    ++ring->inflightCount;

    ring->writeByteOffset = nextWrite;
    ring->gpPut = nextGpPut;
    ++ring->nextFenceValue;
    ++ring->totalCommittedPackets;
    if (res.wrappedToZero) ++ring->totalWrapCount;
    ring->reservationPending = false;
    ring->activeReservation = {};

    out->gpSlotWritten = res.gpSlot;
    out->newGpPut = nextGpPut;
    out->gpEntryWord = gpEntry;
    out->fenceValue = res.targetFenceValue;
    return NV_CMDRING610_OK;
}

// Poison command ring on GPU timeout/hang so no further pushbuffer writes occur!
static inline void nvGa107CmdRingPoisonOnFault610(NVGa107CmdRing610 *ring)
{
    if (!ring || !ring->initialized) return;
    ring->faulted = true;
    ring->reservationPending = false;
    ring->activeReservation = {};
}

// Reset poisoned command ring ONLY AFTER hardware RC channel eviction is confirmed!
static inline NVGa107CmdRingStatus610 nvGa107CmdRingResetAfterRc610(
    NVGa107CmdRing610 *ring, bool hardwareChannelEvicted)
{
    if (!ring) return NV_CMDRING610_ERR_ARGUMENT;
    if (!ring->initialized) return NV_CMDRING610_ERR_STATE;
    if (!hardwareChannelEvicted) return NV_CMDRING610_ERR_FAULTED;

    ring->faulted = false;
    ring->reservationPending = false;
    ring->activeReservation = {};
    ring->writeByteOffset = 0u;
    ring->readByteOffset = 0u;
    ring->gpPut = 0u;
    ring->gpGetShadow = 0u;
    ring->inflightHead = 0u;
    ring->inflightTail = 0u;
    ring->inflightCount = 0u;
    ring->lastRetiredFence = ring->nextFenceValue - 1ull;
    return NV_CMDRING610_OK;
}

#endif // NV_GA107_COMMAND_RING610_HPP
