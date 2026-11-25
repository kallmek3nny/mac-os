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
