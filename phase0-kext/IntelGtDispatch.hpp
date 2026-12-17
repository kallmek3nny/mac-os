// SPDX-License-Identifier: MIT
// Pure Tiger Lake PPGTT batch dispatch into an already-retired/empty ring.
#ifndef IntelGtDispatch_hpp
#define IntelGtDispatch_hpp

#include "IntelGtRing.hpp"
#include "IntelGtMocs.hpp"

// intel_gpu_commands.h: MI_BATCH_PPGTT_HSW. The live Tiger Lake BCS0 path
// executes batches through its private PPGTT, so dropping this bit silently
// changes the address space while leaving a perfectly well-formed command.
#define IG_GTD_BB_START_PPGTT_I915_0x100 0x100u

static inline IGU32 igGtdPpgttBatchStartWord(void)
{
    return igGtMiBatchBufferStart() | IG_GTD_BB_START_PPGTT_I915_0x100;
}

static inline IGU32 igGtdComposePpgttBatchStart(IGU32 *packet, IGU32 capacity,
                                               IGU64 address, IGU32 *written)
{
    const IGU32 verdict = igGtqWriteBatchStart(packet, capacity, address, written);
    if (igGtqBatchSucceeded(verdict)) packet[0] = igGtdPpgttBatchStartWord();
    return verdict;
}

// Compose the existing three-dword BB_START packet, add the PPGTT selector,
// then hand the packet to IntelGtRing.hpp for wrap/padding/tail arithmetic.
//
// EMPTY RING is part of the function name and contract. The caller must have
// observed retirement before calling it, so HEAD == TAIL is the logical ring
// state even though no live HEAD MMIO read is needed. This is exactly the state
// IntelGtBringup has before each new synchronous copy request.
static inline IGU32 igGtdWritePpgttBatchStartToEmptyRing(
    IGU32 *ring,
    IGU32 ringDwords,
    IGU32 engine,
    IGU32 tailBytes,
    IGU64 batchAddress,
    IGU32 *outBatchVerdict,
    IGU32 *outTailBytes)
{
    IGU32 packet[IG_GT_MI_BB_START_DWORDS_POLICY_3];
    IGU32 batchVerdict;
    IGU32 written = 0u;

    if (outBatchVerdict != 0) { *outBatchVerdict = IG_GTQ_BATCH_NOT_ATTEMPTED; }
    if (outTailBytes != 0) { *outTailBytes = tailBytes; }

    batchVerdict = igGtdComposePpgttBatchStart(packet,
                                        IG_GT_MI_BB_START_DWORDS_POLICY_3,
                                        batchAddress,
                                        &written);
    if (outBatchVerdict != 0) { *outBatchVerdict = batchVerdict; }
    if (!igGtqBatchSucceeded(batchVerdict)) {
        return IG_GTR_RING_EMPTY_PAYLOAD;
    }

    return igGtrWriteWrapped(ring, ringDwords,
                             packet, written,
                              engine,
                              tailBytes, tailBytes,
                             outTailBytes);
}

// ---------------------------------------------------------------------------
// WHERE a synchronous submission is composed: always ring offset 0.
//
// Found by audit 2026-12-03, before any hardware run. The live caller used to
// carry the tail forward: every submitBatch() appended its fixed 36-dword
// (144-byte) packet where the previous one ended. A 4096-byte ring holds 28
// such packets and 64 bytes, so the 29th submission after start() began at
// byte 4032 and igGtrWriteWrapped() -- which wraps its cursor dword by dword --
// put the first 16 dwords at the end of the ring and the other 20 at the
// start. The MI_LOAD_REGISTER_IMM header landed in the ring's last dword with
// its register and value at bytes 0 and 4.
//
// A command may not straddle the end of a ring. Linux never lets one:
// intel_ring_begin() fills the remainder with MI_NOOP and restarts at 0
// (gt/intel_ring.c, not vendored here). The first 28 submissions would have
// passed; the 29th -- the first --backbuffer-demo, or a 28-row upload -- would
// have hung the parser or executed an LRI assembled from two unrelated places.
//
// The queue is strictly synchronous: a new submission is composed only after
// the previous context was switched out and its CSB retirement observed, and
// every descriptor carries FORCE_RESTORE. So the ring is EMPTY at each
// submission and the simplest correct layout is the one with no wrap at all:
// compose at offset 0 and name head = 0, tail = packet length in the saved
// context image. Linux rewrites both slots the same way when it repositions a
// context (reference/i915/intel_lrc.c:1544-1545, with CTX_DESC_FORCE_RESTORE
// at :1569; a rewound tail forces a restore at
// reference/i915/intel_execlists_submission.c:702-707).
//
// POLICY: this project's choice of layout, not a hardware constant.
// ---------------------------------------------------------------------------
#define IG_GTD_SUBMIT_RING_START_POLICY_0 0u

// True when a packet of packetBytes stored at startBytes ends at or before the
// end of the ring, i.e. no command in it can straddle the wrap.
static inline bool igGtdPacketContiguous(IGU32 ringBytes, IGU32 startBytes,
                                         IGU32 packetBytes)
{
    return packetBytes != 0u && startBytes < ringBytes &&
           packetBytes <= ringBytes - startBytes;
}

// One atomic ring operation: source-backed BCS0 context cache prefix followed
// by the existing private-PPGTT BB_START. The live synchronous caller supplies
// head == tail only after retirement; the ring owner still checks capacity and
// natural wrap. This function never edits the owned batch it points at.
static inline IGU32 igGtdWriteBcs0MocsBatchStartToRing(
    IGU32 *ring, IGU32 ringDwords, IGU32 headBytes, IGU32 tailBytes,
    IGU64 batchAddress, const IGGtMocsState *cache,
    IGU32 *outCacheVerdict, IGU32 *outBatchVerdict, IGU32 *outTailBytes)
{
    if (outCacheVerdict) *outCacheVerdict = IG_GTM_NOT_ATTEMPTED;
    if (outBatchVerdict) *outBatchVerdict = IG_GTQ_BATCH_NOT_ATTEMPTED;
    if (outTailBytes) *outTailBytes = tailBytes;
    IGU32 packet[IG_GTM_BLIT_PREFIX_DWORDS + IG_GT_MI_BB_START_DWORDS_POLICY_3];
    IGU32 prefixWords = 0u, batchWords = 0u;
    const IGU32 prefix = igGtMocsWriteBlitPrefix(packet, IG_GTM_BLIT_PREFIX_DWORDS,
                                                cache, &prefixWords);
    if (outCacheVerdict) *outCacheVerdict = prefix;
    if (!igGtMocsSucceeded(prefix)) return IG_GTR_RING_EMPTY_PAYLOAD;
    const IGU32 batch = igGtdComposePpgttBatchStart(packet + prefixWords,
                                                   IG_GT_MI_BB_START_DWORDS_POLICY_3,
                                                   batchAddress, &batchWords);
    if (outBatchVerdict) *outBatchVerdict = batch;
    if (!igGtqBatchSucceeded(batch)) return IG_GTR_RING_EMPTY_PAYLOAD;
    return igGtrWriteWrapped(ring, ringDwords, packet, prefixWords + batchWords,
                              IG_GT_ENGINE_BLT, headBytes, tailBytes, outTailBytes);
}

#endif // IntelGtDispatch_hpp
