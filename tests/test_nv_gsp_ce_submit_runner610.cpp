// SPDX-License-Identifier: MIT
// Host-only verification of NVGspCeSubmitRunner610.hpp:
//   - 20-dword (80-byte) C7B5 fenced copy pushbuffer composition & overlap refusals
//   - Dry rehearsal (allowWrites == false -> zero callbacks, full planned envelope)
//   - Exact write ordering: Pushbuffer -> FENCE_STORE -> GPFIFO -> FENCE_STORE ->
//     USERD.GPPut (+0x8c) -> FENCE_STORE -> BAR0 doorbell (0x00B80090 = token)
//   - Multi-job ring wrap-around + 32-bit semaphore wrap-around (0xffffffff -> 0)
//   - Ring-full non-poisoning refusal vs timeout/jump/IO poisoning + full quarantine.
#include "NVGspCeSubmitRunner610.hpp"
#include <cstdio>
#include <string>
#include <vector>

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

static bool checkStatus(const char *label, NVGspCeSubmit610Status got,
                        NVGspCeSubmit610Status want)
{
    ++gChecks;
    if (got != want) {
        ++gFailures;
        std::printf("FAIL: %s got=%s want=%s\n", label,
                    nvGspCeSubmit610StatusName(got),
                    nvGspCeSubmit610StatusName(want));
        return false;
    }
    return true;
}

static NVGspCeChannel610State makeReadyChannel(NVU32 gpEntries = 32u, NVU32 token = 0x1a7u)
{
    NVGspCeChannel610State ch = {};
    ch.hClient = 0xcaf00001u;
    ch.hCopyTsg = 0xcaf00005u;
    ch.hChannel = 0xcaf00011u;
    ch.hCopyEngine = 0xcaf00012u;
    ch.ceEngineType = nvGspRm610CopyEngineType(0u);
    ch.gpFifoOffset = 0x0000001000000000ull;
    ch.gpFifoEntries = gpEntries;
    ch.workSubmitToken = token;
    ch.channelAllocated = ch.copyEngineAllocated = ch.channelBound =
        ch.channelScheduled = ch.workSubmitTokenReady = true;
    ch.readiness = {true, true, true};
    return ch;
}

struct CeHwSim {
    NVU32 gpEntries = 32u;
    NVU32 gpGet = 0u;
    NVU32 gpPut = 0u;
    NVU32 semaphoreWord = 0u;
    NVU32 pendingFencePayload = 0u;
    NVU32 completeOnPoll = 1u;
    NVU32 pollsSinceDoorbell = 0u;
    bool neverComplete = false;
    bool injectFenceJump = false;
    bool injectBadGpGet = false;
    bool autoAdvanceGpGetOnComplete = true;

    NVU32 ioCount = 0u;
    NVU32 failWritePush = 0u;
    NVU32 failDoorbell = 0u;
    NVU32 lastDoorbellReg = 0u;
    NVU32 lastDoorbellVal = ~0u;
    NVU32 lastRingSlot = ~0u;
    NVGspWprU64 lastGpEntry = 0ull;
    std::vector<NVU32> lastPush;
    std::string trace;
    NVGspWprU64 now = 5000u;

    static NVU32 readUserd(void *ctx, NVU32 offset, NVU32 *valOut)
    {
        auto &s = *static_cast<CeHwSim *>(ctx);
        ++s.ioCount;
        s.trace += "R";
        if (offset != NV_CE_SUBMIT610_USERD_GPGET_OFFSET) return 1u;
        *valOut = s.injectBadGpGet ? s.gpEntries : s.gpGet;
        return 0u;
    }

    static NVU32 writeUserd(void *ctx, NVU32 offset, NVU32 val)
    {
        auto &s = *static_cast<CeHwSim *>(ctx);
        ++s.ioCount;
        s.trace += "U";
        if (offset != NV_CE_SUBMIT610_USERD_GPPUT_OFFSET) return 1u;
        s.gpPut = val;
        return 0u;
    }

    static NVU32 writePushbuffer(void *ctx, NVU32, const NVU32 *dwords, NVU32 count)
    {
        auto &s = *static_cast<CeHwSim *>(ctx);
        ++s.ioCount;
        s.trace += "P";
        if (s.failWritePush) return s.failWritePush;
        s.lastPush.assign(dwords, dwords + count);
        if (count == NV_CE_SUBMIT610_FENCED_COPY_DWORDS)
            s.pendingFencePayload = dwords[NV_SUBMIT_COPY_PUSH_DWORDS + 3u];
        return 0u;
    }

    static NVU32 writeGpfifoEntry(void *ctx, NVU32 slot, NVGspWprU64 entry)
    {
        auto &s = *static_cast<CeHwSim *>(ctx);
        ++s.ioCount;
        s.trace += "G";
        s.lastRingSlot = slot;
        s.lastGpEntry = entry;
        return 0u;
    }

    static NVU32 readSemaphore(void *ctx, NVU32 *valOut)
    {
        auto &s = *static_cast<CeHwSim *>(ctx);
        ++s.ioCount;
        s.trace += "M";
        ++s.pollsSinceDoorbell;
        if (s.injectFenceJump) {
            *valOut = s.semaphoreWord + s.gpEntries + 5u;
            return 0u;
        }
        if (!s.neverComplete && s.pollsSinceDoorbell >= s.completeOnPoll) {
            s.semaphoreWord = s.pendingFencePayload;
            if (s.autoAdvanceGpGetOnComplete) s.gpGet = s.gpPut;
        }
        *valOut = s.semaphoreWord;
        return 0u;
    }

    static NVU32 fence(void *ctx, NVGspBootCompletionFence kind)
    {
        auto &s = *static_cast<CeHwSim *>(ctx);
        ++s.ioCount;
        s.trace += (kind == NV_GSP_COMPLETION_FENCE_STORE) ? "S" : "F";
        return 0u;
    }

    static NVU32 write32(void *ctx, NVU32 bar0Reg, NVU32 value)
    {
        auto &s = *static_cast<CeHwSim *>(ctx);
        ++s.ioCount;
        s.trace += "D";
        s.lastDoorbellReg = bar0Reg;
        s.lastDoorbellVal = value;
        s.pollsSinceDoorbell = 0u;
        return s.failDoorbell;
    }

    static bool nowUs(void *ctx, NVGspWprU64 *out)
    {
        *out = static_cast<CeHwSim *>(ctx)->now;
        return true;
    }

    static void delayUs(void *ctx, NVU32 us) { static_cast<CeHwSim *>(ctx)->now += us; }

    NVGspCeSubmitIo610 io(bool allowWrites = true)
    {
        return {readUserd, writeUserd, writePushbuffer, writeGpfifoEntry,
                readSemaphore, fence, write32, this, allowWrites};
    }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 2000u, 32u, 20000000ull}; }
};

static NVGspCeSubmitJob610 makeJob()
{
    return {
        0x0000001010000000ull, // srcGpuVa
        0x0000001020000000ull, // dstPeerDma
        4096u,                 // copyBytes
        0x0000001030000000ull, // pushGpuVa
        0u,                    // pushOffsetBytes
        0x0000001040000000ull  // fenceGpuVa
    };
}

static void testComposeAndDryRehearsal()
{
    NVGspCeFencedCopyPlan610 plan = {};
    checkStatus("20-dword fenced copy plan composes cleanly",
                nvGspCeComposeFencedCopy610(0x0000001010000000ull, 0x0000001020000000ull,
                                            4096u, 0x0000001030000000ull,
                                            0x0000001040000000ull, 0x1234u, &plan),
                NV_CE_SUBMIT610_OBSERVED_COMPLETE);
    checkBool("fenced copy pushbuffer contains C7B5 copy + tracking semaphore release",
              plan.pushDwords == 20u && plan.pushBytes == 80u &&
              plan.push[1] == NV_GSP_RM_CLASS_AMPERE_DMA_COPY_B &&
              plan.push[17] == 0x1234u &&
              plan.push[19] == NV_FENCE_C7B5_LAUNCH_TRACKING_RELEASE &&
              ((plan.gpfifoEntry >> 42) & NV_SUBMIT_GPFIFO_LENGTH_DWORDS_MAX) == 20u);

    checkStatus("fence overlapping pushbuffer refused",
                nvGspCeComposeFencedCopy610(0x0000001010000000ull, 0x0000001020000000ull,
                                            4096u, 0x0000001030000000ull,
                                            0x0000001030000010ull, 1u, &plan),
                NV_CE_SUBMIT610_ERR_PLAN);
    checkStatus("fence overlapping source buffer refused",
                nvGspCeComposeFencedCopy610(0x0000001010000000ull, 0x0000001020000000ull,
                                            4096u, 0x0000001030000000ull,
                                            0x0000001010000100ull, 1u, &plan),
                NV_CE_SUBMIT610_ERR_PLAN);

    // Dry rehearsal makes ZERO callbacks and emits planned doorbell/token/pushbuffer.
    const auto ch = makeReadyChannel();
    NVGspCeSubmitState610 state = {};
    nvGspCeSubmitStateInit610(&state, 4000ull);
    CeHwSim sim;
    const auto ioDry = sim.io(false);
    const auto timing = sim.timing();
    const auto budget = CeHwSim::budget();
    const auto job = makeJob();
    NVGspCeSubmitResult610 res = {};
    checkStatus("dry rehearsal returns DISABLED with planned envelope",
                nvGspCeSubmitAndWait610(&ch, &state, &ioDry, &timing, &budget, &job, &res),
                NV_CE_SUBMIT610_DISABLED);
    checkBool("dry rehearsal made zero callbacks and reported exact doorbell + token",
              sim.ioCount == 0u && res.doorbellBar0Reg == NV_CE_SUBMIT610_DOORBELL_BAR0_REG &&
              res.workSubmitToken == ch.workSubmitToken && res.plan.pushDwords == 20u &&
              !state.faulted && !state.obligations.retainChannelBacking);
}

static void testExecutionOrderRingWrapAndSemaphoreWrap()
{
    const auto ch = makeReadyChannel(32u, 0x000002b5u);
    NVGspCeSubmitState610 state = {};
    nvGspCeSubmitStateInit610(&state, 4000ull);
    CeHwSim sim;
    sim.completeOnPoll = 3u;
    const auto io = sim.io(true);
    const auto timing = sim.timing();
    const auto budget = CeHwSim::budget();
    const auto job = makeJob();

    NVGspCeSubmitResult610 res = {};
    checkStatus("first fenced copy job completes on poll 3",
                nvGspCeSubmitAndWait610(&ch, &state, &io, &timing, &budget, &job, &res),
                NV_CE_SUBMIT610_OBSERVED_COMPLETE);
    checkBool("exact store/fence/doorbell/poll order: R P S G S U S D F M F M F M",
              sim.trace == "RPSGSUSDFMFMFM" &&
              sim.lastDoorbellReg == 0x00B80090u &&
              sim.lastDoorbellVal == 0x000002b5u &&
              res.ringSlot == 0u && res.newGpPut == 1u &&
              res.pollAttempts == 3u && res.observedFenceValue == 1ull &&
              state.completedJobs == 1u && state.submittedJobs == 1u);
    checkBool("completed job cleared transfer-buffer retention while keeping channel/semaphore retained",
              !state.obligations.retainTransferBuffers &&
              !state.obligations.quarantineTransferBuffers &&
              state.obligations.retainChannelBacking &&
              state.obligations.retainSemaphore && !state.faulted);

    // Non-poisoning ring-full refusal: set gpGet = 2 while cpuPut = 1 -> nextPut(2) == gpGet!
    sim.gpGet = 2u;
    const NVU32 submittedBefore = state.submittedJobs;
    checkStatus("full GPFIFO ring refuses cleanly with ERR_RING_FULL without poisoning",
                nvGspCeSubmitAndWait610(&ch, &state, &io, &timing, &budget, &job, &res),
                NV_CE_SUBMIT610_ERR_RING_FULL);
    checkBool("ring-full refusal did not poison channel or advance submittedJobs",
              !state.faulted && state.submittedJobs == submittedBefore);

    // Run 40 consecutive jobs wrapping the 32-entry GPFIFO ring AND crossing 32-bit fence wrap!
    sim.gpGet = state.cpuPut;
    sim.completeOnPoll = 1u;
    state.nextFenceValue = 0xfffffffeull;
    state.completedFenceValue = 0xfffffffdull;
    sim.semaphoreWord = 0xfffffffdu;
    bool allWrappedOk = true;
    for (NVU32 i = 0u; i < 40u; ++i) {
        const auto st = nvGspCeSubmitAndWait610(&ch, &state, &io, &timing, &budget, &job, &res);
        if (st != NV_CE_SUBMIT610_OBSERVED_COMPLETE || res.observedFenceValue != 0xfffffffeull + i) {
            allWrappedOk = false;
            break;
        }
    }
    checkBool("40 jobs wrapped 32-slot GPFIFO ring and crossed 32-bit semaphore rollover seamlessly",
              allWrappedOk && state.cpuPut == ((1u + 40u) % 32u) &&
              state.completedFenceValue == 0xfffffffeull + 39ull && !state.faulted);
}

static void testFaultQuarantineAndPoisoning()
{
    const auto ch = makeReadyChannel(32u, 0x1a7u);
    const auto job = makeJob();
    const auto budget = CeHwSim::budget();

    // 1. Semaphore timeout quarantines everything and poisons channel.
    {
        NVGspCeSubmitState610 state = {};
        nvGspCeSubmitStateInit610(&state, 4000ull);
        CeHwSim sim;
        sim.neverComplete = true;
        const auto io = sim.io(true);
        const auto timing = sim.timing();
        NVGspCeSubmitResult610 res = {};
        checkStatus("stalled semaphore times out with ERR_TIMEOUT",
                    nvGspCeSubmitAndWait610(&ch, &state, &io, &timing, &budget, &job, &res),
                    NV_CE_SUBMIT610_ERR_TIMEOUT);
        checkBool("timeout quarantined channel, pushbuffer, semaphore, and transfer buffers",
                  res.doorbellIssued && res.channelPoisoned && state.faulted &&
                  state.obligations.quarantineChannel &&
                  state.obligations.quarantinePushbuffer &&
                  state.obligations.quarantineSemaphore &&
                  state.obligations.quarantineTransferBuffers &&
                  state.obligations.retainTransferBuffers);

        const NVU32 ioBefore = sim.ioCount;
        checkStatus("follow-up job on poisoned channel refused with ERR_FAULTED",
                    nvGspCeSubmitAndWait610(&ch, &state, &io, &timing, &budget, &job, &res),
                    NV_CE_SUBMIT610_ERR_FAULTED);
        checkBool("poisoned refusal issued zero callbacks", sim.ioCount == ioBefore);
    }

    // 2. Spurious impossible fence jump triggers ERR_FENCE_JUMP + full quarantine.
    {
        NVGspCeSubmitState610 state = {};
        nvGspCeSubmitStateInit610(&state, 4000ull);
        CeHwSim sim;
        sim.injectFenceJump = true;
        const auto io = sim.io(true);
        const auto timing = sim.timing();
        NVGspCeSubmitResult610 res = {};
        checkStatus("impossible semaphore jump rejected as ERR_FENCE_JUMP",
                    nvGspCeSubmitAndWait610(&ch, &state, &io, &timing, &budget, &job, &res),
                    NV_CE_SUBMIT610_ERR_FENCE_JUMP);
        checkBool("fence jump poisoned channel and quarantined all backing",
                  state.faulted && state.obligations.quarantineTransferBuffers);
    }

    // 3. Out-of-range USERD.GPGet triggers ERR_GPGET_INVALID + poison before any write.
    {
        NVGspCeSubmitState610 state = {};
        nvGspCeSubmitStateInit610(&state, 4000ull);
        CeHwSim sim;
        sim.injectBadGpGet = true;
        const auto io = sim.io(true);
        const auto timing = sim.timing();
        NVGspCeSubmitResult610 res = {};
        checkStatus("out-of-range GPGet rejected as ERR_GPGET_INVALID",
                    nvGspCeSubmitAndWait610(&ch, &state, &io, &timing, &budget, &job, &res),
                    NV_CE_SUBMIT610_ERR_GPGET_INVALID);
        checkBool("bad GPGet poisoned channel before publishing GPPut or doorbell",
                  state.faulted && !res.gpPutPublished && !res.doorbellIssued);
    }

    // 4. Doorbell IO error triggers ERR_IO + full quarantine.
    {
        NVGspCeSubmitState610 state = {};
        nvGspCeSubmitStateInit610(&state, 4000ull);
        CeHwSim sim;
        sim.failDoorbell = 0x55u;
        const auto io = sim.io(true);
        const auto timing = sim.timing();
        NVGspCeSubmitResult610 res = {};
        checkStatus("doorbell IO failure returns ERR_IO",
                    nvGspCeSubmitAndWait610(&ch, &state, &io, &timing, &budget, &job, &res),
                    NV_CE_SUBMIT610_ERR_IO);
        checkBool("doorbell failure preserved nativeStatus and quarantined transfer buffers",
                  res.nativeStatus == 0x55u && res.gpPutPublished && !res.doorbellIssued &&
                  state.obligations.quarantineTransferBuffers);
    }
}

int main()
{
    testComposeAndDryRehearsal();
    testExecutionOrderRingWrapAndSemaphoreWrap();
    testFaultQuarantineAndPoisoning();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
