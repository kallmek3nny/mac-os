// SPDX-License-Identifier: MIT
// Executable, callback-only GA107 Ampere Copy-Engine (C56F + C7B5) submission
// and semaphore-completion runner over a submit-ready NVGspCeChannel610State.
//
// 610.57.04 source anchors (reference/open-gpu-kernel-modules):
//   src/common/sdk/nvidia/inc/class/clc56f.h:61-64:
//     AmpereAControlGPFifo: GPGet at +0x88, GPPut at +0x8c.
//   src/common/sdk/nvidia/inc/class/clc361.h:33 & clc561.h:27:
//     AMPERE_USERMODE_A (0xc561), NVC361_NOTIFY_CHANNEL_PENDING at +0x90.
//   src/common/inc/swref/published/turing/tu102/dev_vm.h:28 &
//   src/nvidia/src/kernel/gpu/arch/turing/kern_gpu_tu102.c:100:
//     NV_VIRTUAL_FUNCTION_FULL_PHYS_OFFSET base = 0x00B80000 -> BAR0 doorbell
//     NV_CE_SUBMIT610_DOORBELL_BAR0_REG = 0x00B80090.
//   NVAmpereSubmit.hpp (14-dword C7B5 coherent-sysmem sink copy pushbuffer) +
//   NVAmpereFence.hpp (6-dword C7B5 SYS_FLUSH one-word tracking semaphore release
//     and 64-bit monotonic extension via nvAmpereFenceExtendCompleted).
//
// Execution order per job:
//   1) Preflight (submitReady, not faulted, valid plan, non-aliasing, ring space).
//   2) Write 20-dword fenced copy pushbuffer -> FENCE_STORE.
//   3) Write 64-bit C56F GPFIFO entry at slot -> FENCE_STORE.
//   4) Mark DMA obligations retained BEFORE publishing USERD.GPPut (+0x8c).
//   5) Write USERD.GPPut = newGpPut -> FENCE_STORE.
//   6) Ring audited BAR0 doorbell 0x00B80090 with channel.workSubmitToken.
//   7) Poll host semaphore with FENCE_FULL + checked monotonic clock until
//      extended completion >= targetFence.
//
// On observed completion, src/dst transfer-buffer retention clears while the
// channel/pushbuffer/semaphore remain retained until teardown. On any IO,
// clock, fence-jump, timeout, or iteration fault after submission, the channel
// is poisoned and all backing (channel, pushbuffer, semaphore, src/dst) is
// quarantined until hardware reset.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GSP_CE_SUBMIT_RUNNER610_HPP
#define NV_GSP_CE_SUBMIT_RUNNER610_HPP

#include "NVGspCeChannel610.hpp"
#include "NVAmpereFence.hpp"

// clc56f.h:61-62; dev_vm.h:28; clc361.h:33; kern_gpu_tu102.c:100.
#define NV_CE_SUBMIT610_USERD_GPGET_OFFSET             0x00000088u
#define NV_CE_SUBMIT610_USERD_GPPUT_OFFSET             0x0000008cu
#define NV_CE_SUBMIT610_USERMODE_BAR0_BASE             0x00B80000u
#define NV_CE_SUBMIT610_NOTIFY_CHANNEL_PENDING_OFFSET  0x00000090u
#define NV_CE_SUBMIT610_DOORBELL_BAR0_REG \
    (NV_CE_SUBMIT610_USERMODE_BAR0_BASE + NV_CE_SUBMIT610_NOTIFY_CHANNEL_PENDING_OFFSET)

#define NV_CE_SUBMIT610_FENCED_COPY_DWORDS \
    (NV_SUBMIT_COPY_PUSH_DWORDS + NV_FENCE_TRACKING_PUSH_DWORDS)
#define NV_CE_SUBMIT610_FENCED_COPY_BYTES              (NV_CE_SUBMIT610_FENCED_COPY_DWORDS * 4u)

enum NVGspCeSubmit610Status {
    NV_CE_SUBMIT610_NOT_ATTEMPTED,
    NV_CE_SUBMIT610_OBSERVED_COMPLETE,
    NV_CE_SUBMIT610_DISABLED,
    NV_CE_SUBMIT610_ERR_INPUT,
    NV_CE_SUBMIT610_ERR_CHANNEL_NOT_READY,
    NV_CE_SUBMIT610_ERR_FAULTED,
    NV_CE_SUBMIT610_ERR_CALLBACK,
    NV_CE_SUBMIT610_ERR_BUDGET,
    NV_CE_SUBMIT610_ERR_ALIAS,
    NV_CE_SUBMIT610_ERR_PLAN,
    NV_CE_SUBMIT610_ERR_RING_FULL,
    NV_CE_SUBMIT610_ERR_GPGET_INVALID,
    NV_CE_SUBMIT610_ERR_IO,
    NV_CE_SUBMIT610_ERR_CLOCK,
    NV_CE_SUBMIT610_ERR_FENCE_JUMP,
    NV_CE_SUBMIT610_ERR_TIMEOUT,
    NV_CE_SUBMIT610_ERR_ITERATIONS
};

enum NVGspCeSubmit610Stage {
    NV_CE_SUBMIT610_STAGE_PREFLIGHT,
    NV_CE_SUBMIT610_STAGE_READ_GPGET,
    NV_CE_SUBMIT610_STAGE_WRITE_PUSHBUFFER,
    NV_CE_SUBMIT610_STAGE_WRITE_GPFIFO,
    NV_CE_SUBMIT610_STAGE_PUBLISH_GPPUT,
    NV_CE_SUBMIT610_STAGE_RING_DOORBELL,
    NV_CE_SUBMIT610_STAGE_WAIT_FENCE,
    NV_CE_SUBMIT610_STAGE_END
};

static inline const char *nvGspCeSubmit610StatusName(NVGspCeSubmit610Status s)
{
    switch (s) {
    case NV_CE_SUBMIT610_NOT_ATTEMPTED:         return "not-attempted";
    case NV_CE_SUBMIT610_OBSERVED_COMPLETE:     return "observed-complete";
    case NV_CE_SUBMIT610_DISABLED:              return "writes-disabled";
    case NV_CE_SUBMIT610_ERR_INPUT:             return "null-input";
    case NV_CE_SUBMIT610_ERR_CHANNEL_NOT_READY: return "channel-not-ready";
    case NV_CE_SUBMIT610_ERR_FAULTED:           return "channel-faulted";
    case NV_CE_SUBMIT610_ERR_CALLBACK:          return "missing-callback";
    case NV_CE_SUBMIT610_ERR_BUDGET:            return "budget";
    case NV_CE_SUBMIT610_ERR_ALIAS:             return "alias";
    case NV_CE_SUBMIT610_ERR_PLAN:              return "plan";
    case NV_CE_SUBMIT610_ERR_RING_FULL:         return "ring-full";
    case NV_CE_SUBMIT610_ERR_GPGET_INVALID:     return "invalid-gpget";
    case NV_CE_SUBMIT610_ERR_IO:                return "io";
    case NV_CE_SUBMIT610_ERR_CLOCK:             return "clock-or-deadline";
    case NV_CE_SUBMIT610_ERR_FENCE_JUMP:        return "fence-jump";
    case NV_CE_SUBMIT610_ERR_TIMEOUT:           return "fence-timeout";
    case NV_CE_SUBMIT610_ERR_ITERATIONS:        return "iteration-limit";
    default:                                    return "unknown";
    }
}

struct NVGspCeFencedCopyPlan610 {
    NVU32 push[NV_CE_SUBMIT610_FENCED_COPY_DWORDS];
    NVU32 pushDwords;
    NVU32 pushBytes;
    NVGspWprU64 srcGpuVa;
    NVGspWprU64 dstPeerDma;
    NVU32 copyBytes;
    NVGspWprU64 pushGpuVa;
    NVGspWprU64 fenceGpuVa;
    NVU32 fencePayload;
    NVGspWprU64 gpfifoEntry;
};

static inline bool nvGspCeRangesOverlap64(NVGspWprU64 a, NVGspWprU64 aBytes,
                                          NVGspWprU64 b, NVGspWprU64 bBytes)
{
    if (!aBytes || !bBytes) return false;
    if (aBytes - 1ull > ~0ull - a || bBytes - 1ull > ~0ull - b) return true;
    return a < b + bBytes && b < a + aBytes;
}

// Compose one atomic 20-dword (80-byte) C7B5 coherent-sysmem sink copy +
// SYS_FLUSH one-word tracking semaphore release pushbuffer and its 64-bit C56F
// GPFIFO entry. Performs zero IO.
static inline NVGspCeSubmit610Status nvGspCeComposeFencedCopy610(
    NVGspWprU64 srcGpuVa,
    NVGspWprU64 dstPeerDma,
    NVU32 copyBytes,
    NVGspWprU64 pushGpuVa,
    NVGspWprU64 fenceGpuVa,
    NVU32 fencePayload,
    NVGspCeFencedCopyPlan610 *out)
{
    if (!out) return NV_CE_SUBMIT610_ERR_INPUT;

    NVAmpereSubmissionPlan copySub = {};
    if (nvAmperePlanCopySubmission(srcGpuVa, dstPeerDma, copyBytes, pushGpuVa, &copySub) !=
        NV_SUBMIT_PLAN_OK)
        return NV_CE_SUBMIT610_ERR_PLAN;

    NVAmpereFencePlan fencePlan = {};
    if (nvAmperePlanTrackingFence(fenceGpuVa, fencePayload, &fencePlan) != NV_FENCE_PLAN_OK)
        return NV_CE_SUBMIT610_ERR_PLAN;

    // Ensure GPU VA spaces for pushbuffer, semaphore, and source are disjoint.
    if (nvGspCeRangesOverlap64(pushGpuVa, NV_CE_SUBMIT610_FENCED_COPY_BYTES, fenceGpuVa, 4ull) ||
        nvGspCeRangesOverlap64(srcGpuVa, copyBytes, fenceGpuVa, 4ull) ||
        nvGspCeRangesOverlap64(srcGpuVa, copyBytes, pushGpuVa, NV_CE_SUBMIT610_FENCED_COPY_BYTES))
        return NV_CE_SUBMIT610_ERR_PLAN;

    NVSubmitU64 gpEntry = 0ull;
    if (nvSubmitGpfifoEntry(pushGpuVa, NV_CE_SUBMIT610_FENCED_COPY_BYTES, &gpEntry) !=
        NV_SUBMIT_PLAN_OK)
        return NV_CE_SUBMIT610_ERR_PLAN;

    NVGspCeFencedCopyPlan610 staged = {};
    for (NVU32 i = 0u; i < NV_SUBMIT_COPY_PUSH_DWORDS; ++i)
        staged.push[i] = copySub.push[i];
    for (NVU32 i = 0u; i < NV_FENCE_TRACKING_PUSH_DWORDS; ++i)
        staged.push[NV_SUBMIT_COPY_PUSH_DWORDS + i] = fencePlan.push[i];
    staged.pushDwords = NV_CE_SUBMIT610_FENCED_COPY_DWORDS;
    staged.pushBytes = NV_CE_SUBMIT610_FENCED_COPY_BYTES;
    staged.srcGpuVa = srcGpuVa;
    staged.dstPeerDma = dstPeerDma;
    staged.copyBytes = copyBytes;
    staged.pushGpuVa = pushGpuVa;
    staged.fenceGpuVa = fenceGpuVa;
    staged.fencePayload = fencePayload;
    staged.gpfifoEntry = gpEntry;
    *out = staged;
    return NV_CE_SUBMIT610_OBSERVED_COMPLETE;
}

struct NVGspCeSubmitObligations610 {
    bool retainChannelBacking;
    bool retainPushbuffer;
    bool retainSemaphore;
    bool retainTransferBuffers;
    bool quarantineChannel;
    bool quarantinePushbuffer;
    bool quarantineSemaphore;
    bool quarantineTransferBuffers;
};

struct NVGspCeSubmitState610 {
    NVU32 cpuPut;
    NVU32 lastObservedGpuGet;
    NVGspWprU64 nextFenceValue;
    NVGspWprU64 completedFenceValue;
    NVU32 submittedJobs;
    NVU32 completedJobs;
    NVGspWprU64 lastClockSample;
    bool initialized;
    bool faulted;
    NVGspCeSubmitObligations610 obligations;
};

static inline void nvGspCeSubmitStateInit610(NVGspCeSubmitState610 *state,
                                             NVGspWprU64 initialClockSample = 0ull)
{
    if (!state) return;
    *state = {};
    state->nextFenceValue = 1ull;
    state->lastClockSample = initialClockSample;
    state->initialized = true;
}

// Callback table: BAR0 doorbell routes strictly through the audited `write32`
// member; host-sysmem/USERD writes use distinct non-*32 names so the stock
// write-ban gate distinguishes host memory from BAR0 MMIO.
struct NVGspCeSubmitIo610 {
    NVU32 (*readUserd)(void *ctx, NVU32 offset, NVU32 *valOut);
    NVU32 (*writeUserd)(void *ctx, NVU32 offset, NVU32 val);
    NVU32 (*writePushbuffer)(void *ctx, NVU32 pushOffsetBytes, const NVU32 *dwords, NVU32 dwordCount);
    NVU32 (*writeGpfifoEntry)(void *ctx, NVU32 slot, NVGspWprU64 entry);
    NVU32 (*readSemaphore)(void *ctx, NVU32 *valOut);
    NVU32 (*fence)(void *ctx, NVGspBootCompletionFence kind);
    NVU32 (*write32)(void *ctx, NVU32 bar0Reg, NVU32 value);
    void *ctx;
    bool allowWrites;
};

struct NVGspCeSubmitBudget610 {
    NVU32 pollIntervalUs;
    NVU32 timeoutUs;
    NVU32 maxPollAttempts;
    NVGspWprU64 maxElapsedUs;
};

struct NVGspCeSubmitJob610 {
    NVGspWprU64 srcGpuVa;
    NVGspWprU64 dstPeerDma;
    NVU32 copyBytes;
    NVGspWprU64 pushGpuVa;
    NVU32 pushOffsetBytes;
    NVGspWprU64 fenceGpuVa;
};

struct NVGspCeSubmitResult610 {
    NVGspCeSubmit610Status status;
    NVGspCeSubmit610Stage stage;
    NVU32 nativeStatus;
    NVGspCeFencedCopyPlan610 plan;
    NVU32 ringSlot;
    NVU32 newGpPut;
    NVU32 observedGpuGet;
    NVU32 doorbellBar0Reg;
    NVU32 workSubmitToken;
    NVGspWprU64 targetFenceValue;
    NVGspWprU64 observedFenceValue;
    NVU32 pollAttempts;
    NVGspWprU64 fenceCalls;
    NVGspWprU64 clockCalls;
    NVGspWprU64 delayCalls;
    NVGspWprU64 elapsedUs;
    NVGspWprU64 waitElapsedUs;
    NVGspBootPrefixClockIssue clockIssue;
    bool gpPutPublished;
    bool doorbellIssued;
    bool channelPoisoned;
    NVGspCeSubmitObligations610 obligations;
};

// Single audited BAR0 doorbell boundary: ONLY NV_CE_SUBMIT610_DOORBELL_BAR0_REG
// (0x00B80090) with the channel's exact workSubmitToken, guarded by allowWrites.
static inline NVU32 nvGspCeRingDoorbell610(const NVGspCeSubmitIo610 &io,
                                           NVU32 bar0Reg, NVU32 token,
                                           NVGspCeSubmit610Status &statusOut)
{
    if (bar0Reg != NV_CE_SUBMIT610_DOORBELL_BAR0_REG) {
        statusOut = NV_CE_SUBMIT610_ERR_INPUT;
        return 1u;
    }
    if (!io.allowWrites) {
        statusOut = NV_CE_SUBMIT610_DISABLED;
        return 1u;
    }
    return io.write32(io.ctx, bar0Reg, token);
}

static inline void nvGspCeQuarantineAll610(NVGspCeSubmitState610 &state,
                                           NVGspCeSubmitResult610 &res)
{
    state.faulted = true;
    state.obligations.retainChannelBacking = true;
    state.obligations.retainPushbuffer = true;
    state.obligations.retainSemaphore = true;
    state.obligations.retainTransferBuffers = true;
    state.obligations.quarantineChannel = true;
    state.obligations.quarantinePushbuffer = true;
    state.obligations.quarantineSemaphore = true;
    state.obligations.quarantineTransferBuffers = true;
    res.channelPoisoned = true;
}

static inline NVGspCeSubmit610Status nvGspCeSubmitAndWait610(
    const NVGspCeChannel610State *channel,
    NVGspCeSubmitState610 *state,
    const NVGspCeSubmitIo610 *inputIo,
    const NVGspRunTiming *inputTiming,
    const NVGspCeSubmitBudget610 *inputBudget,
    const NVGspCeSubmitJob610 *job,
    NVGspCeSubmitResult610 *out)
{
    if (!out) return NV_CE_SUBMIT610_ERR_INPUT;
    NVGspCeSubmitResult610 res = {};
    res.status = NV_CE_SUBMIT610_NOT_ATTEMPTED;
    res.stage = NV_CE_SUBMIT610_STAGE_PREFLIGHT;
    res.doorbellBar0Reg = NV_CE_SUBMIT610_DOORBELL_BAR0_REG;

    if (!channel || !state || !inputIo || !inputTiming || !inputBudget || !job) {
        res.status = NV_CE_SUBMIT610_ERR_INPUT;
        *out = res;
        return res.status;
    }
    if (nvFwsecFrtsAliases(out, sizeof(*out), state, sizeof(*state)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), channel, sizeof(*channel)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), inputIo, sizeof(*inputIo)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), inputTiming, sizeof(*inputTiming)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), inputBudget, sizeof(*inputBudget)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), job, sizeof(*job)) ||
        nvFwsecFrtsAliases(state, sizeof(*state), channel, sizeof(*channel)) ||
        nvFwsecFrtsAliases(state, sizeof(*state), job, sizeof(*job))) {
        res.status = NV_CE_SUBMIT610_ERR_ALIAS;
        *out = res;
        return res.status;
    }

    res.obligations = state->obligations;
    if (!state->initialized || state->nextFenceValue == 0ull ||
        !channel->channelAllocated || !channel->copyEngineAllocated ||
        !channel->channelBound || !channel->channelScheduled ||
        !channel->workSubmitTokenReady || !channel->readiness.submitReady ||
        channel->gpFifoEntries < 2u || state->cpuPut >= channel->gpFifoEntries) {
        res.status = NV_CE_SUBMIT610_ERR_CHANNEL_NOT_READY;
        *out = res;
        return res.status;
    }
    if (state->faulted || state->obligations.quarantineChannel) {
        res.status = NV_CE_SUBMIT610_ERR_FAULTED;
        *out = res;
        return res.status;
    }

    const NVGspCeSubmitIo610 io = *inputIo;
    const NVGspRunTiming timing = *inputTiming;
    const NVGspCeSubmitBudget610 budget = *inputBudget;
    if (!io.readUserd || !io.writeUserd || !io.writePushbuffer || !io.writeGpfifoEntry ||
        !io.readSemaphore || !io.fence || !io.write32 || !timing.nowUs || !timing.delayUs) {
        res.status = NV_CE_SUBMIT610_ERR_CALLBACK;
        *out = res;
        return res.status;
    }
    if (!budget.timeoutUs || !budget.maxElapsedUs || !budget.pollIntervalUs ||
        budget.pollIntervalUs > budget.timeoutUs ||
        !budget.maxPollAttempts || budget.maxPollAttempts > NV_GSP_RUN_MAX_WAIT_ITERATIONS) {
        res.status = NV_CE_SUBMIT610_ERR_BUDGET;
        *out = res;
        return res.status;
    }

    const NVGspWprU64 targetFence = state->nextFenceValue;
    const NVU32 targetPayload = static_cast<NVU32>(targetFence & 0xffffffffull);
    if (nvGspCeComposeFencedCopy610(job->srcGpuVa, job->dstPeerDma, job->copyBytes,
                                    job->pushGpuVa, job->fenceGpuVa, targetPayload,
                                    &res.plan) != NV_CE_SUBMIT610_OBSERVED_COMPLETE) {
        res.status = NV_CE_SUBMIT610_ERR_PLAN;
        *out = res;
        return res.status;
    }
    res.workSubmitToken = channel->workSubmitToken;
    res.targetFenceValue = targetFence;

    if (!io.allowWrites) {
        res.status = NV_CE_SUBMIT610_DISABLED;
        *out = res;
        return res.status;
    }

    NVGspBootPrefixClock clock = {};
    clock.source = timing;
    clock.maxElapsedUs = budget.maxElapsedUs;
    if (state->lastClockSample) {
        clock.monotonic.sampled = true;
        clock.monotonic.previous = state->lastClockSample;
    }

    auto tick = [&]() -> bool {
        NVGspWprU64 now = 0ull;
        return nvGspBootPrefixNow(&clock, &now);
    };

    do {
        if (!tick()) {
            res.status = NV_CE_SUBMIT610_ERR_CLOCK;
            break;
        }

        // 1. Read USERD.GPGet (+0x88) and plan one GPFIFO enqueue slot.
        res.stage = NV_CE_SUBMIT610_STAGE_READ_GPGET;
        NVU32 gpuGet = ~0u;
        res.nativeStatus = io.readUserd(io.ctx, NV_CE_SUBMIT610_USERD_GPGET_OFFSET, &gpuGet);
        if (res.nativeStatus != 0u) {
            res.status = NV_CE_SUBMIT610_ERR_IO;
            break;
        }
        if (gpuGet >= channel->gpFifoEntries) {
            res.status = NV_CE_SUBMIT610_ERR_GPGET_INVALID;
            nvGspCeQuarantineAll610(*state, res);
            break;
        }
        res.observedGpuGet = gpuGet;
        state->lastObservedGpuGet = gpuGet;

        NVAmpereRingWritePlan ring = {};
        const NVChannelU32 ringVerdict = nvAmperePlanOneGpfifoWrite(
            channel->gpFifoEntries, state->cpuPut, gpuGet, res.plan.gpfifoEntry, &ring);
        if (ringVerdict != NV_CHANNEL_RING_OK) {
            res.status = (ringVerdict == NV_CHANNEL_RING_FULL)
                ? NV_CE_SUBMIT610_ERR_RING_FULL : NV_CE_SUBMIT610_ERR_PLAN;
            break;
        }
        res.ringSlot = ring.slot;
        res.newGpPut = ring.newGpPut;

        // 2. Write 20-dword pushbuffer + FENCE_STORE.
        res.stage = NV_CE_SUBMIT610_STAGE_WRITE_PUSHBUFFER;
        if (!tick()) { res.status = NV_CE_SUBMIT610_ERR_CLOCK; break; }
        res.nativeStatus = io.writePushbuffer(io.ctx, job->pushOffsetBytes,
                                              res.plan.push, res.plan.pushDwords);
        if (res.nativeStatus != 0u) {
            res.status = NV_CE_SUBMIT610_ERR_IO;
            nvGspCeQuarantineAll610(*state, res);
            break;
        }
        ++res.fenceCalls;
        res.nativeStatus = io.fence(io.ctx, NV_GSP_COMPLETION_FENCE_STORE);
        if (res.nativeStatus != 0u) {
            res.status = NV_CE_SUBMIT610_ERR_IO;
            nvGspCeQuarantineAll610(*state, res);
            break;
        }

        // 3. Write 64-bit GPFIFO entry at ring.slot + FENCE_STORE.
        res.stage = NV_CE_SUBMIT610_STAGE_WRITE_GPFIFO;
        if (!tick()) { res.status = NV_CE_SUBMIT610_ERR_CLOCK; nvGspCeQuarantineAll610(*state, res); break; }
        res.nativeStatus = io.writeGpfifoEntry(io.ctx, ring.slot, ring.entry);
        if (res.nativeStatus != 0u) {
            res.status = NV_CE_SUBMIT610_ERR_IO;
            nvGspCeQuarantineAll610(*state, res);
            break;
        }
        ++res.fenceCalls;
        res.nativeStatus = io.fence(io.ctx, NV_GSP_COMPLETION_FENCE_STORE);
        if (res.nativeStatus != 0u) {
            res.status = NV_CE_SUBMIT610_ERR_IO;
            nvGspCeQuarantineAll610(*state, res);
            break;
        }

        // 4. Retain all DMA backing BEFORE publishing USERD.GPPut (+0x8c) + FENCE_STORE.
        res.stage = NV_CE_SUBMIT610_STAGE_PUBLISH_GPPUT;
        state->obligations.retainChannelBacking = true;
        state->obligations.retainPushbuffer = true;
        state->obligations.retainSemaphore = true;
        state->obligations.retainTransferBuffers = true;
        if (!tick()) { res.status = NV_CE_SUBMIT610_ERR_CLOCK; nvGspCeQuarantineAll610(*state, res); break; }
        res.nativeStatus = io.writeUserd(io.ctx, NV_CE_SUBMIT610_USERD_GPPUT_OFFSET, ring.newGpPut);
        if (res.nativeStatus != 0u) {
            res.status = NV_CE_SUBMIT610_ERR_IO;
            nvGspCeQuarantineAll610(*state, res);
            break;
        }
        res.gpPutPublished = true;
        state->cpuPut = ring.newGpPut;
        ++state->nextFenceValue;
        ++state->submittedJobs;

        ++res.fenceCalls;
        res.nativeStatus = io.fence(io.ctx, NV_GSP_COMPLETION_FENCE_STORE);
        if (res.nativeStatus != 0u) {
            res.status = NV_CE_SUBMIT610_ERR_IO;
            nvGspCeQuarantineAll610(*state, res);
            break;
        }

        // 5. Ring audited BAR0 doorbell 0x00B80090 with workSubmitToken.
        res.stage = NV_CE_SUBMIT610_STAGE_RING_DOORBELL;
        if (!tick()) { res.status = NV_CE_SUBMIT610_ERR_CLOCK; nvGspCeQuarantineAll610(*state, res); break; }
        NVGspCeSubmit610Status bellSt = NV_CE_SUBMIT610_NOT_ATTEMPTED;
        res.nativeStatus = nvGspCeRingDoorbell610(io, NV_CE_SUBMIT610_DOORBELL_BAR0_REG,
                                                  channel->workSubmitToken, bellSt);
        if (res.nativeStatus != 0u) {
            res.status = (bellSt != NV_CE_SUBMIT610_NOT_ATTEMPTED) ? bellSt : NV_CE_SUBMIT610_ERR_IO;
            nvGspCeQuarantineAll610(*state, res);
            break;
        }
        res.doorbellIssued = true;

        // 6. Poll semaphore until extended 64-bit completion reaches targetFence.
        res.stage = NV_CE_SUBMIT610_STAGE_WAIT_FENCE;
        if (!tick()) { res.status = NV_CE_SUBMIT610_ERR_CLOCK; nvGspCeQuarantineAll610(*state, res); break; }
        const NVGspWprU64 waitStart = clock.last;
        const NVGspWprU64 maxJump = channel->gpFifoEntries;

        bool completed = false;
        for (NVU32 attempt = 0u; attempt < budget.maxPollAttempts; ++attempt) {
            ++res.pollAttempts;
            ++res.fenceCalls;
            res.nativeStatus = io.fence(io.ctx, NV_GSP_COMPLETION_FENCE_FULL);
            if (res.nativeStatus != 0u) {
                res.status = NV_CE_SUBMIT610_ERR_IO;
                nvGspCeQuarantineAll610(*state, res);
                break;
            }
            NVU32 rawSem = 0u;
            res.nativeStatus = io.readSemaphore(io.ctx, &rawSem);
            if (res.nativeStatus != 0u) {
                res.status = NV_CE_SUBMIT610_ERR_IO;
                nvGspCeQuarantineAll610(*state, res);
                break;
            }
            if (!tick()) {
                res.status = NV_CE_SUBMIT610_ERR_CLOCK;
                nvGspCeQuarantineAll610(*state, res);
                break;
            }
            NVFenceU64 extended = 0ull;
            if (nvAmpereFenceExtendCompleted(state->completedFenceValue, rawSem,
                                             maxJump, &extended) != NV_FENCE_PLAN_OK) {
                res.status = NV_CE_SUBMIT610_ERR_FENCE_JUMP;
                nvGspCeQuarantineAll610(*state, res);
                break;
            }
            state->completedFenceValue = extended;
            res.observedFenceValue = extended;
            res.waitElapsedUs = clock.last - waitStart;
            if (extended >= targetFence) {
                completed = true;
                break;
            }
            if (res.waitElapsedUs >= budget.timeoutUs) {
                res.status = NV_CE_SUBMIT610_ERR_TIMEOUT;
                nvGspCeQuarantineAll610(*state, res);
                break;
            }
            if (attempt + 1u == budget.maxPollAttempts) {
                res.status = NV_CE_SUBMIT610_ERR_ITERATIONS;
                nvGspCeQuarantineAll610(*state, res);
                break;
            }
            const NVU32 rem = budget.timeoutUs - static_cast<NVU32>(res.waitElapsedUs);
            ++res.delayCalls;
            nvGspBootPrefixDelay(&clock, rem < budget.pollIntervalUs ? rem : budget.pollIntervalUs);
            if (!tick()) {
                res.status = NV_CE_SUBMIT610_ERR_CLOCK;
                nvGspCeQuarantineAll610(*state, res);
                break;
            }
        }
        if (completed) {
            // Transfer is flushed (SYS_FLUSH) and retired by semaphore release.
            if (!state->obligations.quarantineTransferBuffers)
                state->obligations.retainTransferBuffers = false;
            ++state->completedJobs;
            res.stage = NV_CE_SUBMIT610_STAGE_END;
            res.status = NV_CE_SUBMIT610_OBSERVED_COMPLETE;
        }
    } while (false);

    res.clockCalls = clock.samples;
    res.clockIssue = clock.issue;
    if (clock.started) {
        state->lastClockSample = clock.last;
        if (clock.last >= clock.first) res.elapsedUs = clock.last - clock.first;
    }
    res.obligations = state->obligations;
    *out = res;
    return res.status;
}

#endif // NV_GSP_CE_SUBMIT_RUNNER610_HPP
