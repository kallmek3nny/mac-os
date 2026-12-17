// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107TimelineSched610.hpp:
//   - clc56f.h 64-bit hardware timeline WAIT (ACQ_STRICT_GEQ | SWITCH_TSG | 64BIT)
//   - clc56f.h 64-bit hardware timeline SIGNAL (RELEASE | WFI | 64BIT | optional TIMESTAMP)
//   - clc56f.h atomic 32-bit REDUCTION_INC and host WFI encoders
//   - Triple-buffered pipelined multi-in-flight async ring (3 concurrent submissions
//     before waiting, out-of-band GPU retirement reclaiming ring slots, cross-engine
//     3D->CE GPU-to-GPU dependency chaining, and timeout quarantine pinning!).
#include "NVGa107TimelineSched610.hpp"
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

struct AsyncRingHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, hwTimeline = 0u, doorbells = 0u;
    bool failDoorbell = false;
    NVGspWprU64 now = 100000ull;

    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<AsyncRingHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<AsyncRingHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *, NVU32, const NVU32 *, NVU32) { return 0u; }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v) { *v = static_cast<AsyncRingHwSim *>(c)->hwTimeline; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *c, NVU32, NVU32)
    {
        auto &s = *static_cast<AsyncRingHwSim *>(c);
        if (s.failDoorbell) return 1u;
        ++s.doorbells;
        return 0u;
    }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<AsyncRingHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<AsyncRingHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io(bool allowWrites = true) { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, allowWrites}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

int main()
{
    // 1. Hardware 64-bit timeline WAIT encoder (clc56f.h).
    NVU32 waitDw[NV_C56F_TIMELINE_OP_DWORDS] = {};
    checkBool("nvC56fEmitTimelineWait64 encodes exact clc56f.h 40-bit VA, 64-bit payload, & ACQ_STRICT_GEQ|SWITCH_TSG|64BIT",
              nvC56fEmitTimelineWait64(0x001234567800ull, 0x0000000200000007ull, true, waitDw) &&
              waitDw[0] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C56F_HOST_SUBCHANNEL, NV_C56F_SEM_ADDR_LO, 5u) &&
              waitDw[1] == 0x34567800u && waitDw[2] == 0x12u &&
              waitDw[3] == 7u && waitDw[4] == 2u &&
              waitDw[5] == (NV_C56F_SEM_OP_ACQ_STRICT_GEQ | NV_C56F_SEM_ACQUIRE_SWITCH_TSG_BIT | NV_C56F_SEM_PAYLOAD_64BIT_BIT));

    // 2. Hardware 64-bit timeline SIGNAL encoder (with WFI + PTIMER timestamp, requires 16B alignment!).
    NVU32 sigDw[NV_C56F_TIMELINE_OP_DWORDS] = {};
    checkBool("nvC56fEmitTimelineSignal64 encodes RELEASE|WFI|64BIT|TIMESTAMP with 16B VA alignment",
              nvC56fEmitTimelineSignal64(0x001234567810ull, 42ull, true, true, sigDw) &&
              sigDw[1] == 0x34567810u && sigDw[3] == 42u && sigDw[4] == 0u &&
              sigDw[5] == (NV_C56F_SEM_OP_RELEASE | NV_C56F_SEM_RELEASE_WFI_BIT |
                           NV_C56F_SEM_PAYLOAD_64BIT_BIT | NV_C56F_SEM_RELEASE_TIMESTAMP_BIT));

    // 3. Misaligned / >40-bit timeline semaphore addresses refused fail-closed!
    checkBool("unaligned (<8B wait / <16B timestamped signal) and >40-bit semaphore VAs refused",
              !nvC56fEmitTimelineWait64(0x10000004ull, 1ull, true, waitDw) &&
              !nvC56fEmitTimelineSignal64(0x10000008ull, 1ull, true, true, sigDw) &&
              !nvC56fEmitTimelineWait64(1ull << 40, 1ull, true, waitDw) &&
              !nvC56fEmitTimelineSignal64(1ull << 40, 1ull, true, false, sigDw));

    // 4. Atomic 32-bit increment & host WFI encoders.
    NVU32 incDw[NV_C56F_TIMELINE_OP_DWORDS] = {};
    NVU32 wfiDw[NV_C56F_WFI_DWORDS] = {};
    checkBool("atomic REDUCTION_INC and host WFI SCOPE_ALL encode cleanly",
              nvC56fEmitAtomicIncrement32(0x0010000004ull, incDw) &&
              incDw[5] == (NV_C56F_SEM_OP_REDUCTION | NV_C56F_SEM_REDUCTION_INC_UNSIGNED) &&
              nvC56fEmitHostWfi(wfiDw) && wfiDw[1] == NV_C56F_WFI_SCOPE_ALL);

    // 5. Triple-buffered in-flight ring initialization & argument guards.
    NVGa107InFlightRing610 ring = {};
    checkBool("ring init rejects non-power-of-two GPFIFO, maxInFlight==0, or maxInFlight>=gpFifoEntries",
              nvGa107InFlightRingInit610(&ring, 6u, 0x501u, 3u) == NV_SCHED610_ERR_ARGUMENT &&
              nvGa107InFlightRingInit610(&ring, 16u, 0x501u, 0u) == NV_SCHED610_ERR_ARGUMENT &&
              nvGa107InFlightRingInit610(&ring, 4u, 0x501u, 4u) == NV_SCHED610_ERR_ARGUMENT &&
              nvGa107InFlightRingInit610(&ring, 16u, 0x501u, 3u) == NV_SCHED610_OK &&
              ring.initialized && ring.maxInFlight == 3u);

    // 6. Pipeline 3 concurrent frames WITHOUT blocking on the GPU!
    AsyncRingHwSim hw;
    const auto io = hw.io(true);
    const auto timing = hw.timing();
    const auto budget = AsyncRingHwSim::budget();
    NVGspWprU64 t1 = 0, t2 = 0, t3 = 0, t4 = 0;
    checkBool("triple-buffered ring pipelines 3 concurrent async frames without CPU blocking",
              nvGa107InFlightSubmitAsync610(&ring, &io, &timing, sigDw, 6u, 0x0010000000ull, 0u, 0ull, &t1) == NV_SCHED610_OK &&
              nvGa107InFlightSubmitAsync610(&ring, &io, &timing, sigDw, 6u, 0x0010001000ull, 0x1000u, 0ull, &t2) == NV_SCHED610_OK &&
              nvGa107InFlightSubmitAsync610(&ring, &io, &timing, sigDw, 6u, 0x0010002000ull, 0x2000u, 0ull, &t3) == NV_SCHED610_OK &&
              t1 == 1ull && t2 == 2ull && t3 == 3ull &&
              ring.activeCount == 3u && hw.doorbells == 3u && ring.cpuPut == 3u);

    // 7. 4th async submit while all 3 frames are still in flight returns ERR_RING_FULL!
    checkBool("4th concurrent submit on full triple-buffered ring returns ERR_RING_FULL without ringing doorbell",
              nvGa107InFlightSubmitAsync610(&ring, &io, &timing, sigDw, 6u, 0x0010003000ull, 0x3000u, 0ull, &t4) == NV_SCHED610_ERR_RING_FULL &&
              hw.doorbells == 3u);

    // 8. GPU retires Frames 1 & 2 -> pollRetired reclaims 2 slots -> Frame 4 submits immediately!
    hw.hwTimeline = 2u;
    hw.gpGet = 2u;
    NVU32 retiredNow = 0u;
    checkBool("GPU retiring frames 1..2 reclaims 2 slots and lets Frame 4 submit immediately",
              nvGa107InFlightPollRetired610(&ring, &io, &retiredNow) == NV_SCHED610_OK &&
              retiredNow == 2u && ring.activeCount == 1u && ring.completedTimelineValue == 2ull &&
              nvGa107InFlightSubmitAsync610(&ring, &io, &timing, sigDw, 6u, 0x0010003000ull, 0x3000u, 2ull, &t4) == NV_SCHED610_OK &&
              t4 == 4ull && ring.activeCount == 2u && ring.totalSubmitted == 4u);

    // 9. Already-retired timeline wait returns OK immediately without spinning!
    const NVGspWprU64 beforeWait = hw.now;
    checkBool("waiting for already-retired ticket (2) returns OK with 0 delay",
              nvGa107InFlightWaitForTimeline610(&ring, &io, &timing, &budget, 2ull) == NV_SCHED610_OK &&
              hw.now == beforeWait);

    // 10. Cross-engine 3D -> CE GPU-to-GPU dependency chaining:
    //     3D ring signals timeline 10 -> CE ring builds WAIT(10) + SIGNAL(1) & submits with waitDep=10!
    NVGa107InFlightRing610 ceRing = {};
    nvGa107InFlightRingInit610(&ceRing, 16u, 0x502u, 4u);
    AsyncRingHwSim ceHw;
    const auto ceIo = ceHw.io(true);
    const auto ceTiming = ceHw.timing();
    NVU32 chainedPush[12] = {};
    nvC56fEmitTimelineWait64(0x0020000000ull, 10ull, true, chainedPush);
    nvC56fEmitTimelineSignal64(0x0020000100ull, 1ull, true, false, chainedPush + 6);
    NVGspWprU64 ceTicket = 0ull;
    checkBool("cross-engine CE pushbuffer chains GPU WAIT(3D=10) + SIGNAL(CE=1) cleanly",
              nvGa107InFlightSubmitAsync610(&ceRing, &ceIo, &ceTiming, chainedPush, 12u,
                                            0x0021000000ull, 0u, 10ull, &ceTicket) == NV_SCHED610_OK &&
              ceTicket == 1ull && ceRing.tickets[0].waitDependencyValue == 10ull);

    // 11. GPU retires Frame 4 on primary ring -> wait returns OK and activeCount drops to 0!
    hw.hwTimeline = 4u;
    checkBool("waitForTimeline(4) retires remaining frames 3..4 cleanly (activeCount == 0)",
              nvGa107InFlightWaitForTimeline610(&ring, &io, &timing, &budget, 4ull) == NV_SCHED610_OK &&
              ring.activeCount == 0u && ring.totalRetired == 4u && !ring.faulted);

    // 12. Timeout on stalled GPU poisons ring and raises channel/pushbuffer/transfer quarantine!
    NVGspWprU64 t5 = 0ull;
    nvGa107InFlightSubmitAsync610(&ring, &io, &timing, sigDw, 6u, 0x0010004000ull, 0x4000u, 0ull, &t5);
    checkBool("stalled GPU timeout poisons ring & raises full quarantine obligations",
              nvGa107InFlightWaitForTimeline610(&ring, &io, &timing, &budget, t5) == NV_SCHED610_ERR_TIMEOUT &&
              ring.faulted && ring.obligations.quarantineChannel &&
              ring.obligations.quarantinePushbuffer && ring.obligations.quarantineTransferBuffers);

    // 13. Faulted ring refuses subsequent async submits and waits fail-closed!
    NVGspWprU64 t6 = 0ull;
    checkBool("poisoned ring refuses future submits and waits with ERR_FAULTED",
              nvGa107InFlightSubmitAsync610(&ring, &io, &timing, sigDw, 6u, 0x0010005000ull, 0x5000u, 0ull, &t6) == NV_SCHED610_ERR_FAULTED &&
              nvGa107InFlightWaitForTimeline610(&ring, &io, &timing, &budget, t5) == NV_SCHED610_ERR_FAULTED);

    // 14. Read-only IO (allowWrites=false) refuses async submit with ERR_DISABLED.
    NVGa107InFlightRing610 roRing = {};
    nvGa107InFlightRingInit610(&roRing, 16u, 0x503u, 2u);
    const auto roIo = hw.io(false);
    checkBool("allowWrites=false refuses async submit with ERR_DISABLED",
              nvGa107InFlightSubmitAsync610(&roRing, &roIo, &timing, sigDw, 6u, 0x0010000000ull, 0u, 0ull, &t6) == NV_SCHED610_ERR_DISABLED);

    // 15. Doorbell failure poisons ring immediately!
    hw.failDoorbell = true;
    checkBool("failed doorbell write returns ERR_IO and quarantines ring",
              nvGa107InFlightSubmitAsync610(&roRing, &io, &timing, sigDw, 6u, 0x0010000000ull, 0u, 0ull, &t6) == NV_SCHED610_ERR_IO &&
              roRing.faulted && roRing.obligations.quarantineChannel);
    hw.failDoorbell = false;

    // 16. Uninitialized ring refused across poll/submit/wait.
    NVGa107InFlightRing610 uninit = {};
    checkBool("uninitialized ring refused with ERR_STATE across poll/submit/wait",
              nvGa107InFlightPollRetired610(&uninit, &io, &retiredNow) == NV_SCHED610_ERR_STATE &&
              nvGa107InFlightSubmitAsync610(&uninit, &io, &timing, sigDw, 6u, 0x0010000000ull, 0u, 0ull, &t6) == NV_SCHED610_ERR_STATE &&
              nvGa107InFlightWaitForTimeline610(&uninit, &io, &timing, &budget, 1ull) == NV_SCHED610_ERR_STATE);

    // 17. Null output/pointer guards on encoders & ring helpers.
    checkBool("null pointers refused cleanly across encoders & ring scheduler",
              !nvC56fEmitTimelineWait64(0x10000000ull, 1ull, true, nullptr) &&
              !nvC56fEmitTimelineSignal64(0x10000000ull, 1ull, true, false, nullptr) &&
              !nvC56fEmitAtomicIncrement32(0x10000000ull, nullptr) &&
              !nvC56fEmitHostWfi(nullptr) &&
              nvGa107InFlightSubmitAsync610(&ceRing, &ceIo, &ceTiming, sigDw, 6u, 0x0010000000ull, 0u, 0ull, nullptr) == NV_SCHED610_ERR_ARGUMENT);

    // 18. Non-timestamped 64-bit signal allows 8-byte alignment (e.g. offset +8).
    checkBool("non-timestamped 64-bit timeline signal accepts 8B alignment and clears TIMESTAMP bit",
              nvC56fEmitTimelineSignal64(0x001234567808ull, 99ull, false, false, sigDw) &&
              (sigDw[5] & NV_C56F_SEM_RELEASE_TIMESTAMP_BIT) == 0u &&
              (sigDw[5] & NV_C56F_SEM_RELEASE_WFI_BIT) == 0u);

    // 19. Wait with switchTsg=false clears ACQUIRE_SWITCH_TSG_BIT.
    checkBool("timeline wait with switchTsg=false clears ACQUIRE_SWITCH_TSG_BIT",
              nvC56fEmitTimelineWait64(0x001234567800ull, 5ull, false, waitDw) &&
              (waitDw[5] & NV_C56F_SEM_ACQUIRE_SWITCH_TSG_BIT) == 0u);

    // 20. Zero timeline wait target refused by waitForTimeline.
    checkBool("zero targetTimelineValue refused by nvGa107InFlightWaitForTimeline610",
              nvGa107InFlightWaitForTimeline610(&ceRing, &ceIo, &ceTiming, &budget, 0ull) == NV_SCHED610_ERR_ARGUMENT);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
