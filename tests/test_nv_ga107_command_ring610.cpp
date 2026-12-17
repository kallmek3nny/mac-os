// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107CommandRing610.hpp:
//   - Power-of-two 40-bit VA pushbuffer + GPFIFO ring initialization & bounds checks
//   - Contiguous reservation, hardware GPFIFO entry generation, & monotonic fences
//   - Backpressure ERR_RING_FULL without clobbering unretired bytes on wrap-around!
//   - Partial & full fence-retirement reclamation unlocking wrapped wrap-to-zero space
//   - Reservation abort, fault poisoning, & RC-eviction-gated ring reset!
#include "NVGa107CommandRing610.hpp"
#include <cstdio>

static int gChecks = 0, gFailures = 0;

static bool checkBool(const char *label, bool ok)
{
    ++gChecks;
    if (!ok) {
        ++gFailures;
        std::printf("FAIL: %s\n", label);
    }
    return ok;
}

int main()
{
    NVGa107CmdRing610 ring = {};
    const NVGspWprU64 baseVa = 0x0018000000ull;

    // 1. Initialize 4 KiB pushbuffer ring + 16-entry GPFIFO cleanly.
    checkBool("nvGa107CmdRingInit610 initializes 4 KiB pushbuffer + 16-entry GPFIFO ring",
              nvGa107CmdRingInit610(&ring, baseVa, 4096u, 16u) == NV_CMDRING610_OK &&
              ring.initialized && !ring.faulted && ring.nextFenceValue == 1ull);

    // 2. Non-power-of-two size, misaligned VA (<256B), >40-bit VA, or out-of-range GPFIFO refused!
    NVGa107CmdRing610 bad = {};
    checkBool("invalid ring sizes, misaligned VA, >40-bit VA, and invalid GPFIFO counts refused",
              nvGa107CmdRingInit610(&bad, baseVa, 3000u, 16u) == NV_CMDRING610_ERR_ARGUMENT &&
              nvGa107CmdRingInit610(&bad, baseVa, 2048u, 16u) == NV_CMDRING610_ERR_ARGUMENT &&
              nvGa107CmdRingInit610(&bad, baseVa + 128u, 4096u, 16u) == NV_CMDRING610_ERR_ARGUMENT &&
              nvGa107CmdRingInit610(&bad, (1ull << 40), 4096u, 16u) == NV_CMDRING610_ERR_ARGUMENT &&
              nvGa107CmdRingInit610(&bad, baseVa, 4096u, 8u) == NV_CMDRING610_ERR_ARGUMENT &&
              nvGa107CmdRingInit610(&bad, baseVa, 4096u, 20u) == NV_CMDRING610_ERR_ARGUMENT);

    // 3. Reserve & commit Packet 1 (1536 bytes = 384 dwords @ offset 0) -> fence 1!
    NVGa107CmdRingReservation610 res = {};
    NVGa107CmdRingCommitOut610 com = {};
    checkBool("Packet 1 (1536 B @ 0) reserves & commits with exact 64-bit GPFIFO entry & fence 1",
              nvGa107CmdRingReserve610(&ring, 384u, &res) == NV_CMDRING610_OK &&
              res.byteOffset == 0u && res.packetGpuVa == baseVa && !res.wrappedToZero &&
              nvGa107CmdRingCommit610(&ring, &com) == NV_CMDRING610_OK &&
              com.gpSlotWritten == 0u && com.newGpPut == 1u && com.fenceValue == 1ull &&
              com.gpEntryWord != 0ull && ring.writeByteOffset == 1536u && ring.inflightCount == 1u);

    // 4. Reserve & commit Packet 2 (1536 bytes @ 1536) -> fence 2 (writeByteOffset = 3072)!
    checkBool("Packet 2 (1536 B @ 1536) commits cleanly to offset 3072 & fence 2",
              nvGa107CmdRingReserve610(&ring, 384u, &res) == NV_CMDRING610_OK &&
              res.byteOffset == 1536u &&
              nvGa107CmdRingCommit610(&ring, &com) == NV_CMDRING610_OK &&
              com.fenceValue == 2ull && ring.writeByteOffset == 3072u && ring.inflightCount == 2u);

    // 5. Packet 3 (1536 bytes) CANNOT fit in remaining 1024 B tail AND readByteOffset == 0 -> ERR_RING_FULL!
    checkBool("Packet 3 (1536 B) hits ERR_RING_FULL instead of clobbering unretired Packet 1 at offset 0!",
              nvGa107CmdRingReserve610(&ring, 384u, &res) == NV_CMDRING610_ERR_RING_FULL &&
              !ring.reservationPending);

    // 6. Reclaim Packet 1 (observedFence = 1) -> readByteOffset advances to 1536, freeing [0..1536)!
    checkBool("Reclaim(fence=1) retires Packet 1 cleanly and advances readByteOffset to 1536",
              nvGa107CmdRingReclaim610(&ring, 1ull) == 1u &&
              ring.readByteOffset == 1536u && ring.gpGetShadow == 1u && ring.inflightCount == 1u);

    // 7. Exact-sentinel test: 1536 B still won't wrap because `needBytes < readByteOffset` (1536 < 1536 is false)!
    checkBool("wrap sentinel preserves read!=write: 1536 B refused when readByteOffset==1536",
              nvGa107CmdRingReserve610(&ring, 384u, &res) == NV_CMDRING610_ERR_RING_FULL);

    // 8. Smaller Packet 3 (1024 B = 256 dwords) fits in tail [3072..4096) cleanly & wraps writeByteOffset to 0!
    checkBool("Packet 3 (1024 B) fills exact tail [3072..4096) and wraps writeByteOffset cleanly to 0",
              nvGa107CmdRingReserve610(&ring, 256u, &res) == NV_CMDRING610_OK &&
              res.byteOffset == 3072u && !res.wrappedToZero &&
              nvGa107CmdRingCommit610(&ring, &com) == NV_CMDRING610_OK &&
              ring.writeByteOffset == 0u && com.fenceValue == 3ull);

    // 9. Now w=0, r=1536 -> Packet 4 (1024 B) allocates cleanly at [0..1024) without touching [1536..4096)!
    checkBool("wrapped ring (w=0, r=1536) allocates Packet 4 (1024 B) at offset 0 cleanly",
              nvGa107CmdRingReserve610(&ring, 256u, &res) == NV_CMDRING610_OK &&
              res.byteOffset == 0u &&
              nvGa107CmdRingCommit610(&ring, &com) == NV_CMDRING610_OK &&
              ring.writeByteOffset == 1024u && com.fenceValue == 4ull);

    // 10. Packet 5 (512 B) refused because w+512 == r (1536), preserving sentinel gap!
    checkBool("Packet 5 (512 B) refused when w+512 == r (preserves sentinel gap)",
              nvGa107CmdRingReserve610(&ring, 128u, &res) == NV_CMDRING610_ERR_RING_FULL);

    // 11. Reclaim all remaining packets (observedFence = 4) -> inflightCount == 0!
    checkBool("Reclaim(fence=4) retires all 3 remaining packets cleanly (inflightCount==0)",
              nvGa107CmdRingReclaim610(&ring, 4ull) == 3u &&
              ring.inflightCount == 0u && ring.readByteOffset == ring.writeByteOffset);

    // 12. Explicit wrap-to-zero test: move w to 3584, then reserve 1024 B -> wraps cleanly to 0 & increments wrapCount!
    nvGa107CmdRingReserve610(&ring, 640u, &res); // 2560 B -> w becomes 3584
    nvGa107CmdRingCommit610(&ring, &com);        // fence 5
    nvGa107CmdRingReclaim610(&ring, 5ull);
    checkBool("idle ring with 512 B tail wraps 1024 B packet cleanly to offset 0 & increments totalWrapCount",
              nvGa107CmdRingReserve610(&ring, 256u, &res) == NV_CMDRING610_OK &&
              res.byteOffset == 0u && res.wrappedToZero &&
              nvGa107CmdRingCommit610(&ring, &com) == NV_CMDRING610_OK &&
              ring.totalWrapCount == 1u);
    nvGa107CmdRingReclaim610(&ring, com.fenceValue);

    // 13. Double reservation before commit refused with ERR_STATE!
    checkBool("overlapping second Reserve before Commit refused with ERR_STATE",
              nvGa107CmdRingReserve610(&ring, 16u, &res) == NV_CMDRING610_OK &&
              nvGa107CmdRingReserve610(&ring, 16u, &res) == NV_CMDRING610_ERR_STATE);

    // 14. Abort reservation clears pending state so next Reserve succeeds!
    checkBool("nvGa107CmdRingAbortReservation610 cancels pending reservation cleanly",
              nvGa107CmdRingAbortReservation610(&ring) == NV_CMDRING610_OK &&
              !ring.reservationPending &&
              nvGa107CmdRingReserve610(&ring, 16u, &res) == NV_CMDRING610_OK &&
              nvGa107CmdRingAbortReservation610(&ring) == NV_CMDRING610_OK);

    // 15. Commit without pending reservation refused with ERR_STATE!
    checkBool("Commit without pending reservation refused with ERR_STATE",
              nvGa107CmdRingCommit610(&ring, &com) == NV_CMDRING610_ERR_STATE);

    // 16. GPFIFO full (15 in-flight on 16-entry GPFIFO) triggers ERR_RING_FULL even with ample pushbuffer bytes!
    NVGa107CmdRing610 gpRing = {};
    nvGa107CmdRingInit610(&gpRing, baseVa, 65536u, 16u);
    bool fill15 = true;
    for (NVU32 i = 0u; i < 15u; ++i) {
        if (nvGa107CmdRingReserve610(&gpRing, 4u, &res) != NV_CMDRING610_OK ||
            nvGa107CmdRingCommit610(&gpRing, &com) != NV_CMDRING610_OK)
            fill15 = false;
    }
    checkBool("16-entry GPFIFO accepts 15 in-flight packets and returns ERR_RING_FULL on 16th",
              fill15 && nvGa107CmdRingReserve610(&gpRing, 4u, &res) == NV_CMDRING610_ERR_RING_FULL);

    // 17. Poisoning on GPU fault refuses all subsequent reservations with ERR_FAULTED!
    nvGa107CmdRingPoisonOnFault610(&gpRing);
    checkBool("nvGa107CmdRingPoisonOnFault610 refuses subsequent Reserve with ERR_FAULTED",
              gpRing.faulted &&
              nvGa107CmdRingReserve610(&gpRing, 4u, &res) == NV_CMDRING610_ERR_FAULTED);

    // 18. ResetAfterRc refuses if hardwareChannelEvicted == false!
    checkBool("nvGa107CmdRingResetAfterRc610 refuses when hardwareChannelEvicted == false",
              nvGa107CmdRingResetAfterRc610(&gpRing, false) == NV_CMDRING610_ERR_FAULTED &&
              gpRing.faulted);

    // 19. ResetAfterRc succeeds when hardwareChannelEvicted == true & preserves monotonic nextFenceValue!
    const NVGspWprU64 preResetNextFence = gpRing.nextFenceValue;
    checkBool("nvGa107CmdRingResetAfterRc610(evicted=true) clears fault, resets pointers & preserves monotonic fence!",
              nvGa107CmdRingResetAfterRc610(&gpRing, true) == NV_CMDRING610_OK &&
              !gpRing.faulted && gpRing.inflightCount == 0u &&
              gpRing.writeByteOffset == 0u && gpRing.gpPut == 0u &&
              gpRing.nextFenceValue == preResetNextFence &&
              nvGa107CmdRingReserve610(&gpRing, 4u, &res) == NV_CMDRING610_OK &&
              res.targetFenceValue == preResetNextFence);

    // 20. Null pointers & zero-dword/oversized reservations refused cleanly!
    checkBool("null pointers & zero/oversized packet reservations refused cleanly",
              nvGa107CmdRingInit610(nullptr, baseVa, 4096u, 16u) == NV_CMDRING610_ERR_ARGUMENT &&
              nvGa107CmdRingReserve610(&ring, 0u, &res) == NV_CMDRING610_ERR_ARGUMENT &&
              nvGa107CmdRingReserve610(&ring, 1024u, &res) == NV_CMDRING610_ERR_ARGUMENT &&
              nvGa107CmdRingCommit610(nullptr, &com) == NV_CMDRING610_ERR_ARGUMENT &&
              nvGa107CmdRingAbortReservation610(nullptr) == NV_CMDRING610_ERR_ARGUMENT &&
              nvGa107CmdRingResetAfterRc610(nullptr, true) == NV_CMDRING610_ERR_ARGUMENT);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
