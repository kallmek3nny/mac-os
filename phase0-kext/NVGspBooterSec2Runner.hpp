// SPDX-License-Identifier: MIT
// Sequential, callback-only SEC2 Booter runner (t-a18bdb). No IOKit binding.
//
// NVGspBooterExecSequencePlan.hpp owns every ordered operation and its NVIDIA
// citations; this file interprets that plan, not a second register sequence.
// NVGspBoot.hpp:290-305 supplies the existing read32/write32/ctx/allowWrites ABI.
// write32 returns void: a callback invocation is an ISSUED request, never an
// acknowledgement that a device accepted it. OBSERVED_COMPLETE means only that
// this attempt's callbacks supplied the required idle/halt/mailbox predicates.
// It does not attest that callbacks reached hardware or that GSP booted.
//
// Source behavior retained:
// - kernel_falcon_ga102.c:201-224: RESET_READY timeout is nonfatal.
// - kernel_gsp_falcon_ga102.c:119-148: FULL and IDLE are different predicates.
// - kernel_gsp_falcon_ga102.c:286-298: failed halt still gets mailbox readback.
// - kernel_gsp_booter_tu102.c:66-75: halt failure outranks mailbox0 == 0.
// The paths above are under src/nvidia/src/kernel/gpu/ in NVIDIA open RM;
// falcon is arch/ampere, gsp is arch/ampere or arch/turing respectively.
//
// Local POLICY: synchronous single attempt; caller retains exclusive ownership
// of the mappings/engine and callbacks return normally. Copy the validated plan
// and I/O configuration before any callback. Fresh late facts live on this
// invocation's stack; no resume API or caller-supplied facts exist. Every wait
// has BOTH a monotonic-clock bound and an iteration bound, even if time stalls.
// A sample arriving AFTER the deadline cannot prove haltWithinBudget (at the
// deadline the predicate wins). Delay requests are verified against the clock;
// requesting a delay does not prove time elapsed. A callback which never returns
// cannot be preempted by this synchronous interface.
//
// No backing is freed. Legacy progress.bootStarted / firmwareDmaSubmitted mean
// commands ISSUED in the compatibility projection, not hardware execution.
// Retention comes from the existing lifetime owners. Unclassified failures add
// conservative quarantine flags without inventing a legacy timeout event.

#ifndef NV_GSP_BOOTER_SEC2_RUNNER_HPP
#define NV_GSP_BOOTER_SEC2_RUNNER_HPP

#include "NVGspBoot.hpp"
#include "NVGspBooterTransactionLifetime.hpp"

enum NVGspBooterSec2RunStatus {
    NV_GSP_SEC2_RUN_NOT_ATTEMPTED,
    NV_GSP_SEC2_RUN_ACTIVE,
    NV_GSP_SEC2_RUN_OBSERVED_COMPLETE,
    NV_GSP_SEC2_RUN_WRITES_DISABLED,
    NV_GSP_SEC2_RUN_ERR_ARGUMENT,
    NV_GSP_SEC2_RUN_ERR_PLAN,
    NV_GSP_SEC2_RUN_ERR_IO,
    NV_GSP_SEC2_RUN_ERR_BUDGET,
    NV_GSP_SEC2_RUN_ERR_ADDRESS,
    NV_GSP_SEC2_RUN_ERR_WRITE_VALUE,
    NV_GSP_SEC2_RUN_ERR_READ,
    NV_GSP_SEC2_RUN_ERR_CLOCK,
    NV_GSP_SEC2_RUN_ERR_DELAY_LIMIT,
    NV_GSP_SEC2_RUN_ERR_POLL_LIMIT,
    NV_GSP_SEC2_RUN_ERR_HALT_LIMIT,
    NV_GSP_SEC2_RUN_ERR_MAILBOX,
    NV_GSP_SEC2_RUN_ERR_EVIDENCE,
    NV_GSP_SEC2_RUN_ERR_SEQUENCE,
    NV_GSP_SEC2_RUN_ERR_ALIAS,
    NV_GSP_SEC2_RUN_STATUS_LIMIT
};

enum NVGspBooterSec2RunState {
    NV_GSP_SEC2_RUN_IDLE, NV_GSP_SEC2_RUN_EXECUTING,
    NV_GSP_SEC2_RUN_HALT_READBACK, NV_GSP_SEC2_RUN_STOPPED,
    NV_GSP_SEC2_RUN_COMPLETED
};

enum NVGspBooterSec2WaitStop {
    NV_GSP_SEC2_WAIT_NONE, NV_GSP_SEC2_WAIT_PREDICATE,
    NV_GSP_SEC2_WAIT_DEADLINE, NV_GSP_SEC2_WAIT_ITERATIONS,
    NV_GSP_SEC2_WAIT_UNREADABLE, NV_GSP_SEC2_WAIT_CLOCK_ERROR
};

using NVGspBooterSec2NowUs = NVGspRunNowUsFn;
using NVGspBooterSec2DelayUs = NVGspRunDelayUsFn;
using NVGspBooterSec2RunTiming = NVGspRunTiming;

// Admission/iteration caps are host policy, not hardware or NVIDIA timeouts.
#define NV_GSP_SEC2_RUN_MAX_ITERATIONS NV_GSP_RUN_MAX_WAIT_ITERATIONS
#define NV_GSP_SEC2_RUN_MAX_STEPS      NV_GSP_RUN_MAX_STEPS
#define NV_GSP_SEC2_RUN_NO_STEP        0xffffffffu

using NVGspBooterSec2RunBudget = NVGspRunBudget;

struct NVGspBooterSec2RunResult {
    NVGspBooterSec2RunStatus status;
    NVGspBooterSec2RunState state;
    NVU32 nextStep;
    NVU32 lastStepIndex;
    NVGspBooterSec2Step lastStep;
    NVU32 faultStepIndex;
    NVGspBooterSec2Step faultStep; // first failure, survives diagnostic readback
    NVU32 faultValue;
    bool faultReadAvailable;
    NVU32 lastRegister;           // last requested callback register
    NVU32 lastReadValue;
    NVU32 lastWriteValue;
    bool currentReadAvailable;
    NVGspBooterHsU64 readCalls;
    NVGspBooterHsU64 writeCalls;
    NVGspBooterHsU64 clockCalls;
    NVGspBooterHsU64 delayCalls;
    NVGspBooterHsU64 requestedDelayUs;
    NVGspBooterHsU64 lastClockSample;
    NVGspBooterHsU64 lastWaitElapsedUs;
    NVU32 lastWaitIterations;
    NVGspBooterSec2WaitStop lastWaitStop;
    bool lastWaitPredicateObserved; // readable match, independently of valid/in-budget time
    NVU32 resetReadyLimitReached;
    NVU32 dmaCommandsIssued;
    NVU32 dmaIdleObserved;          // DMA waits accepted within both runner bounds
    bool firmwareLoadComplete;
    NVU32 wprMailboxIssuedMask;
    bool startIssued;
    bool runningObservedAfterStart;
    bool haltAttempted;
    bool haltObserved;            // readable HALTED, even if too late
    bool haltWithinBudget;
    NVGspBooterSec2PollResult haltVerdict;
    bool mailbox0Attempted;
    bool mailbox1Attempted;
    bool mailbox0Available;
    bool mailbox1Available;
    NVU32 mailbox0Value;
    NVU32 mailbox1Value;
    NVU32 mailbox0Step;
    NVU32 mailbox1Step;
    NVGspBooterSec2Facts lateFacts;
    NVGspBooterTransactionProgress progress;
    NVGspBooterRecoveryPlan recovery;
    NVGspBooterSuccessRetirementPlan success;
    NVGspBooterTransactionLifetimePlan lifetime;
    bool recoveryAvailable;
    bool successAvailable;
    bool lifetimeAvailable;
    bool retainFirmware;
    bool retainWprMeta;
    bool quarantineFirmware;
    bool quarantineWprMeta;
    bool quarantineSec2;
};

static inline const char *nvGspBooterSec2RunStatusName(NVGspBooterSec2RunStatus status)
{
    switch (status) {
    case NV_GSP_SEC2_RUN_NOT_ATTEMPTED:    return "not-attempted";
    case NV_GSP_SEC2_RUN_ACTIVE:           return "active";
    case NV_GSP_SEC2_RUN_OBSERVED_COMPLETE:return "completion-predicates-observed";
    case NV_GSP_SEC2_RUN_WRITES_DISABLED: return "writes-disabled";
    case NV_GSP_SEC2_RUN_ERR_ARGUMENT:    return "null-argument";
    case NV_GSP_SEC2_RUN_ERR_PLAN:        return "invalid-plan";
    case NV_GSP_SEC2_RUN_ERR_IO:          return "missing-callback";
    case NV_GSP_SEC2_RUN_ERR_BUDGET:      return "invalid-budget";
    case NV_GSP_SEC2_RUN_ERR_ADDRESS:     return "sec2-address-refused";
    case NV_GSP_SEC2_RUN_ERR_WRITE_VALUE: return "sec2-control-value-refused";
    case NV_GSP_SEC2_RUN_ERR_READ:        return "unavailable-read";
    case NV_GSP_SEC2_RUN_ERR_CLOCK:       return "unavailable-or-backwards-clock";
    case NV_GSP_SEC2_RUN_ERR_DELAY_LIMIT: return "delay-not-observed-within-iteration-limit";
    case NV_GSP_SEC2_RUN_ERR_POLL_LIMIT:  return "required-poll-limit";
    case NV_GSP_SEC2_RUN_ERR_HALT_LIMIT:  return "halt-limit-readback-is-diagnostic";
    case NV_GSP_SEC2_RUN_ERR_MAILBOX:     return "booter-mailbox-failure";
    case NV_GSP_SEC2_RUN_ERR_EVIDENCE:    return "inconsistent-completion-evidence";
    case NV_GSP_SEC2_RUN_ERR_SEQUENCE:    return "sequence-refused";
    case NV_GSP_SEC2_RUN_ERR_ALIAS:       return "output-alias";
    default:                             return "unknown";
    }
}

static inline void nvGspBooterSec2RunFault(NVGspBooterSec2RunResult &r,
                                           NVGspBooterSec2RunStatus status)
{
    if (r.status != NV_GSP_SEC2_RUN_ACTIVE && r.status != NV_GSP_SEC2_RUN_NOT_ATTEMPTED)
        return; // preserve the first failure across halt diagnostic readback
    r.status = status;
    r.faultStepIndex = r.lastStepIndex;
    r.faultStep = r.lastStep;
    r.faultValue = status == NV_GSP_SEC2_RUN_ERR_MAILBOX ? r.mailbox0Value : r.lastReadValue;
    r.faultReadAvailable = status == NV_GSP_SEC2_RUN_ERR_MAILBOX ? r.mailbox0Available : r.currentReadAvailable;
}

// The ONE store boundary in this runner. Keep the explicit checks before the
// callback; tests/test_nv_gsp_booter_sec2_runner_shape.py audits their dominance.
// The stock write-ban gate still follows this SAME write32 callback member to
// its existing guarded installation. This header installs no hardware callback.
static inline bool nvGspBooterSec2RunStore(const NVGspBootIo &io,
    NVU32 absolute, NVU32 value, NVGspBooterSec2RunResult &r)
{
    r.lastRegister = absolute;
    r.lastWriteValue = value;
    if (!io.write32) {
        nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_IO);
        return false;
    }
    if (!nvIsInSecAperture(absolute) || (absolute & 3u) != 0u) {
        nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_ADDRESS);
        return false;
    }
    if (!io.allowWrites) {
        nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_WRITES_DISABLED);
        return false;
    }
    if (r.status != NV_GSP_SEC2_RUN_ACTIVE && r.status != NV_GSP_SEC2_RUN_NOT_ATTEMPTED)
        return false;
    if (absolute == nvSecRiscvReg(NV_PRISCV_RISCV_BCR_CTRL) && value != 0u) {
        nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_WRITE_VALUE);
        return false;
    }
    if ((absolute == nvSecFalconReg(NV_PFALCON_FALCON_CPUCTL) ||
         absolute == nvSecFalconReg(NV_PFALCON_FALCON_CPUCTL_ALIAS)) &&
        value != (1u << NV_PFALCON_FALCON_CPUCTL_STARTCPU_SHIFT)) {
        nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_WRITE_VALUE);
        return false;
    }

    // Set possible-reference evidence BEFORE calling a void writer. None of
    // these fields asserts completion, acknowledgement, or device execution.
    if (absolute == nvSecFalconReg(NV_PFALCON_FALCON_DMATRFCMD)) {
        ++r.dmaCommandsIssued;
        r.progress.firmwareDmaSubmitted = true;
        r.progress.allFirmwareDmaIdleObserved = false;
    }
    if (absolute == nvSecFalconReg(NV_PFALCON_FALCON_MAILBOX0)) r.wprMailboxIssuedMask |= 1u;
    if (absolute == nvSecFalconReg(NV_PFALCON_FALCON_MAILBOX1)) r.wprMailboxIssuedMask |= 2u;
    r.progress.wprMetaAddressPublished = r.wprMailboxIssuedMask != 0;
    if (absolute == nvSecFalconReg(NV_PFALCON_FALCON_CPUCTL) ||
        absolute == nvSecFalconReg(NV_PFALCON_FALCON_CPUCTL_ALIAS)) {
        r.startIssued = true;
        r.progress.bootStarted = true; // compatibility: STARTCPU was issued
    }
    ++r.writeCalls;
    io.write32(io.ctx, absolute, value);
    if (absolute == nvSecFalconReg(NV_PFALCON_FALCON_RM))
        r.progress.resetSequenceCompleted = true; // software sequence completed
    return true;
}

static inline bool nvGspBooterSec2RunRead(const NVGspBootIo &io,
    NVU32 absolute, NVU32 *value, NVGspBooterSec2RunResult &r)
{
    r.lastRegister = absolute;
    r.currentReadAvailable = false;
    if (!io.read32 || !value) {
        nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_IO);
        return false;
    }
    if (!nvIsInSecAperture(absolute) || (absolute & 3u) != 0u) {
        nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_ADDRESS);
        return false;
    }
    ++r.readCalls;
    *value = io.read32(io.ctx, absolute);
    r.lastReadValue = *value;
    if (!nvGspBooterSec2Readable(*value)) {
        nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_READ);
        return false;
    }
    r.currentReadAvailable = true;
    return true;
}

using NVGspBooterSec2RunClockState = NVGspRunClockState;

static inline bool nvGspBooterSec2RunTime(const NVGspBooterSec2RunTiming &timing,
    NVGspBooterSec2RunClockState &clock, NVGspBooterHsU64 *now,
    NVGspBooterSec2RunResult &r)
{
    NVGspBooterHsU64 sample = 0;
    ++r.clockCalls;
    const NVGspRunClockStatus status = nvGspRunSampleTime(timing, clock, &sample);
    r.lastClockSample = sample;
    if (status != NV_GSP_RUN_CLOCK_OK) {
        r.lastWaitStop = NV_GSP_SEC2_WAIT_CLOCK_ERROR;
        nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_CLOCK);
        return false;
    }
    *now = sample;
    return true;
}

static inline void nvGspBooterSec2RunDelayRequest(const NVGspBooterSec2RunTiming &timing,
    NVU32 us, NVGspBooterSec2RunResult &r)
{
    ++r.delayCalls;
    r.requestedDelayUs += us;
    timing.delayUs(timing.ctx, us);
}

static inline NVGspBooterSec2PollResult nvGspBooterSec2RunWaitLimit(
    const NVGspBooterSec2Step &step)
{
    if (step.onTimeout == NV_GSP_SEC2_IGNORE_TIMEOUT) return NV_GSP_SEC2_POLL_NONFATAL_TIMEOUT;
    if (step.onTimeout == NV_GSP_SEC2_READBACK_THEN_ABORT) return NV_GSP_SEC2_POLL_HALT_TIMEOUT;
    return NV_GSP_SEC2_POLL_FATAL_TIMEOUT;
}

static inline NVGspBooterSec2PollResult nvGspBooterSec2RunPoll(
    const NVGspBooterSec2Step &step, const NVGspBootIo &io,
    const NVGspBooterSec2RunTiming &timing, const NVGspBooterSec2RunBudget &budget,
    NVGspBooterSec2RunClockState &clock, NVGspBooterSec2RunResult &r)
{
    r.lastWaitIterations = 0;
    r.lastWaitElapsedUs = 0;
    r.lastWaitStop = NV_GSP_SEC2_WAIT_NONE;
    r.lastWaitPredicateObserved = false;
    NVGspBooterHsU64 start = 0;
    if (!nvGspBooterSec2RunTime(timing, clock, &start, r)) return NV_GSP_SEC2_POLL_INVALID;
    NVGspBooterHsU64 now = start;
    for (NVU32 i = 0; i < budget.maxWaitIterations; ++i) {
        r.lastWaitElapsedUs = now - start; // monotonic; no deadline addition can overflow
        if (r.lastWaitElapsedUs > step.timeoutUs) {
            r.lastWaitStop = NV_GSP_SEC2_WAIT_DEADLINE;
            return nvGspBooterSec2RunWaitLimit(step);
        }
        ++r.lastWaitIterations;
        NVU32 value = 0;
        if (!nvGspBooterSec2RunRead(io, step.reg, &value, r)) {
            r.lastWaitStop = NV_GSP_SEC2_WAIT_UNREADABLE;
            return NV_GSP_SEC2_POLL_UNREADABLE;
        }
        r.lastWaitPredicateObserved = (value & step.mask) == step.value;
        const bool waitingForHalt = step.onTimeout == NV_GSP_SEC2_READBACK_THEN_ABORT;
        if (waitingForHalt && r.lastWaitPredicateObserved) r.haltObserved = true;
        if (!nvGspBooterSec2RunTime(timing, clock, &now, r)) return NV_GSP_SEC2_POLL_INVALID;
        r.lastWaitElapsedUs = now - start;
        if (waitingForHalt && r.startIssued && !r.lastWaitPredicateObserved &&
            r.lastWaitElapsedUs <= step.timeoutUs)
            r.runningObservedAfterStart = true;
        const NVGspBooterSec2PollResult verdict =
            nvGspBooterSec2JudgePoll(step, value, r.lastWaitElapsedUs);
        if (verdict == NV_GSP_SEC2_POLL_SATISFIED) {
            if (r.lastWaitElapsedUs <= step.timeoutUs) {
                r.lastWaitStop = NV_GSP_SEC2_WAIT_PREDICATE;
                return verdict;
            }
        }
        if (r.lastWaitElapsedUs >= step.timeoutUs) {
            r.lastWaitStop = NV_GSP_SEC2_WAIT_DEADLINE;
            return nvGspBooterSec2RunWaitLimit(step);
        }
        if (i + 1 == budget.maxWaitIterations) {
            r.lastWaitStop = NV_GSP_SEC2_WAIT_ITERATIONS;
            return nvGspBooterSec2RunWaitLimit(step);
        }
        const NVU32 remaining = step.timeoutUs - (NVU32)r.lastWaitElapsedUs;
        const NVU32 delay = remaining < budget.pollIntervalUs ? remaining : budget.pollIntervalUs;
        nvGspBooterSec2RunDelayRequest(timing, delay, r);
        if (!nvGspBooterSec2RunTime(timing, clock, &now, r)) return NV_GSP_SEC2_POLL_INVALID;
    }
    return NV_GSP_SEC2_POLL_INVALID; // nonzero iteration count is a preflight invariant
}

static inline bool nvGspBooterSec2RunDelay(const NVGspBooterSec2Step &step,
    const NVGspBooterSec2RunTiming &timing, const NVGspBooterSec2RunBudget &budget,
    NVGspBooterSec2RunClockState &clock, NVGspBooterSec2RunResult &r)
{
    r.lastWaitIterations = 0;
    r.lastWaitElapsedUs = 0;
    r.lastWaitStop = NV_GSP_SEC2_WAIT_NONE;
    r.lastWaitPredicateObserved = false;
    NVGspBooterHsU64 start = 0;
    if (!nvGspBooterSec2RunTime(timing, clock, &start, r)) return false;
    NVGspBooterHsU64 now = start;
    for (NVU32 i = 0; i < budget.maxWaitIterations; ++i) {
        ++r.lastWaitIterations;
        const NVU32 remaining = step.timeoutUs - (NVU32)(now - start);
        const NVU32 delay = remaining < budget.pollIntervalUs ? remaining : budget.pollIntervalUs;
        nvGspBooterSec2RunDelayRequest(timing, delay, r);
        if (!nvGspBooterSec2RunTime(timing, clock, &now, r)) return false;
        r.lastWaitElapsedUs = now - start;
        if (r.lastWaitElapsedUs >= step.timeoutUs) {
            r.lastWaitStop = NV_GSP_SEC2_WAIT_PREDICATE;
            r.lastWaitPredicateObserved = true;
            return true;
        }
    }
    r.lastWaitStop = NV_GSP_SEC2_WAIT_ITERATIONS;
    nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_DELAY_LIMIT);
    return false;
}

static inline void nvGspBooterSec2RunFinish(const NVGspBooterSec2Plan &plan,
                                           NVGspBooterSec2RunResult &r)
{
    // The legacy progress type can express an ordered readable prefix only.
    // Preserve a readable mailbox1 after an unavailable mailbox0 in raw result
    // fields, but do not invent mailbox0Observed to force it into that type.
    r.progress.mailbox0Observed = r.mailbox0Available;
    r.progress.mailbox1Observed = r.mailbox0Available && r.mailbox1Available;
    r.progress.mailboxReadbackAfterHalt = r.haltWithinBudget && r.mailbox0Available;
    r.progress.mailbox0BeforeMailbox1Readback = r.mailbox0Available && r.mailbox1Available &&
                                               r.mailbox0Step < r.mailbox1Step;
    r.progress.haltObservedWithinBudget = r.haltWithinBudget;
    const NVGspBooterRecoveryPlan *recovery = 0;
    const NVGspBooterSuccessRetirementPlan *success = 0;
    if (r.status == NV_GSP_SEC2_RUN_OBSERVED_COMPLETE) {
        NVGspBooterSuccessObservation obs = {};
        obs.allFirmwareDmaIdleObserved = r.firmwareLoadComplete;
        obs.wprMetaAddressPublished = r.wprMailboxIssuedMask == 3;
        obs.bootStarted = r.startIssued;
        obs.haltObserved = r.haltObserved;
        obs.haltWithinBudget = r.haltWithinBudget;
        obs.mailbox0Observed = r.mailbox0Available;
        obs.mailbox0Value = r.mailbox0Value;
        obs.mailbox1Observed = r.mailbox1Available;
        obs.mailboxReadbackAfterHalt = r.progress.mailboxReadbackAfterHalt;
        obs.mailbox0BeforeMailbox1Readback = r.progress.mailbox0BeforeMailbox1Readback;
        r.successAvailable = nvGspPlanGa107BooterSuccessRetirement(
            &plan.sequence, &obs, &r.success) == NV_GSP_BOOTER_SUCCESS_RETIREMENT_OK;
        if (r.successAvailable) success = &r.success;
        else r.status = NV_GSP_SEC2_RUN_ERR_EVIDENCE;
    } else {
        NVGspBooterRecoveryObservation obs = {};
        if (r.status == NV_GSP_SEC2_RUN_ERR_HALT_LIMIT && r.startIssued) {
            obs.event = NV_GSP_BOOTER_RECOVERY_EVENT_BOOT_HALT_TIMEOUT;
            obs.mailbox0Observed = r.mailbox0Available;
            obs.mailbox0Value = r.mailbox0Available ? r.mailbox0Value : 0;
        } else if (r.status == NV_GSP_SEC2_RUN_ERR_MAILBOX) {
            obs.event = NV_GSP_BOOTER_RECOVERY_EVENT_MAILBOX0_FAILURE;
            obs.haltProven = r.haltWithinBudget;
            obs.mailbox0Observed = r.mailbox0Available;
            obs.mailbox0Value = r.mailbox0Value;
        } else if (r.status == NV_GSP_SEC2_RUN_ERR_POLL_LIMIT) {
            if (r.faultStep.region && r.dmaCommandsIssued) {
                obs.event = NV_GSP_BOOTER_RECOVERY_EVENT_FIRMWARE_DMA_TIMEOUT;
                obs.laterDmaIdleObserved = r.progress.allFirmwareDmaIdleObserved;
            } else if (!r.progress.resetSequenceCompleted &&
                       r.faultStep.reg == nvSecRiscvReg(NV_PRISCV_RISCV_BCR_CTRL)) {
                obs.event = NV_GSP_BOOTER_RECOVERY_EVENT_CORE_SELECT_TIMEOUT;
            } else if (!r.progress.resetSequenceCompleted &&
                       r.faultStep.reg == nvSecFalconReg(NV_PFALCON_FALCON_HWCFG2)) {
                obs.event = NV_GSP_BOOTER_RECOVERY_EVENT_MEMORY_SCRUB_TIMEOUT;
            }
        }
        if (obs.event) {
            r.recoveryAvailable = nvGspPlanGa107BooterRecovery(&plan.sequence, &obs,
                                      &r.recovery) == NV_GSP_BOOTER_RECOVERY_OK;
            if (r.recoveryAvailable) recovery = &r.recovery;
        }
    }
    r.lifetimeAvailable = nvGspPlanGa107BooterTransactionLifetime(&plan.sequence, &r.progress,
        recovery, success, &r.lifetime) == NV_GSP_BOOTER_TXN_OK;
    if (!r.lifetimeAvailable) {
        // A projection failure must never turn into backing-release evidence.
        r.status = NV_GSP_SEC2_RUN_ERR_EVIDENCE;
        r.retainFirmware = r.dmaCommandsIssued != 0;
        r.retainWprMeta = r.wprMailboxIssuedMask != 0;
    } else {
        r.retainFirmware = r.lifetime.firmwareStagingMayStillBeReferenced;
        r.retainWprMeta = r.lifetime.wprMetaMayStillBeReferenced;
    }
    const bool failed = r.status != NV_GSP_SEC2_RUN_OBSERVED_COMPLETE;
    r.quarantineFirmware = failed && r.retainFirmware;
    r.quarantineWprMeta = failed && r.retainWprMeta;
    r.quarantineSec2 = failed && r.writeCalls != 0;
    r.state = failed ? NV_GSP_SEC2_RUN_STOPPED : NV_GSP_SEC2_RUN_COMPLETED;
}

// Invalid preflight (including aliased output) leaves *out untouched and makes
// ZERO callbacks. A valid dry-run produces a stopped result, also with zero
// callbacks. Once execution begins, every terminal result publishes diagnostics.
static inline bool nvGspBooterSec2RunBudgetValid(const NVGspRunBudget &budget, NVU32 stepCount)
{
    return nvGspRunBudgetValid(budget, stepCount, NV_GSP_BOOTER_EXEC_BOOT_HALT_TIMEOUT_US);
}

static inline NVGspBooterSec2RunStatus nvGspRunBooterSec2(
    const NVGspBooterSec2Plan *inputPlan, const NVGspBootIo *inputIo,
    const NVGspBooterSec2RunTiming *inputTiming, const NVGspBooterSec2RunBudget *inputBudget,
    NVGspBooterSec2RunResult *out)
{
    if (!inputPlan || !inputIo || !inputTiming || !inputBudget || !out)
        return NV_GSP_SEC2_RUN_ERR_ARGUMENT;
    if (nvGspBooterPatchRangesOverlap((const unsigned char *)out, sizeof(*out),
                                     (const unsigned char *)inputPlan, sizeof(*inputPlan)) ||
        nvGspBooterPatchRangesOverlap((const unsigned char *)out, sizeof(*out),
                                     (const unsigned char *)inputIo, sizeof(*inputIo)) ||
        nvGspBooterPatchRangesOverlap((const unsigned char *)out, sizeof(*out),
                                     (const unsigned char *)inputTiming, sizeof(*inputTiming)) ||
        nvGspBooterPatchRangesOverlap((const unsigned char *)out, sizeof(*out),
                                     (const unsigned char *)inputBudget, sizeof(*inputBudget)))
        return NV_GSP_SEC2_RUN_ERR_ALIAS;
    const NVGspBooterSec2Plan plan = *inputPlan;
    const NVGspBootIo io = *inputIo;
    const NVGspBooterSec2RunTiming timing = *inputTiming;
    const NVGspBooterSec2RunBudget budget = *inputBudget;
    if (nvGspBooterSec2Validate(&plan) != NV_GSP_BOOTER_SEC2_OK)
        return NV_GSP_SEC2_RUN_ERR_PLAN;
    if (!io.read32 || !io.write32 || !timing.nowUs || !timing.delayUs)
        return NV_GSP_SEC2_RUN_ERR_IO;
    if (!nvGspBooterSec2RunBudgetValid(budget, plan.stepCount))
        return NV_GSP_SEC2_RUN_ERR_BUDGET;

    NVGspBooterSec2RunResult r = {};
    r.status = NV_GSP_SEC2_RUN_ACTIVE;
    r.state = NV_GSP_SEC2_RUN_EXECUTING;
    r.lastStepIndex = r.faultStepIndex = NV_GSP_SEC2_RUN_NO_STEP;
    r.mailbox0Step = r.mailbox1Step = NV_GSP_SEC2_RUN_NO_STEP;
    r.haltVerdict = NV_GSP_SEC2_POLL_INVALID;
    NVGspBooterSec2RunClockState clock = {};
    bool diagnosticTail = false;
    if (!io.allowWrites) {
        r.status = NV_GSP_SEC2_RUN_WRITES_DISABLED;
    } else for (NVU32 i = 0; i < plan.stepCount; ++i) {
        r.nextStep = i;
        r.lastStepIndex = i;
        r.currentReadAvailable = false;
        NVGspBooterSec2Step step = {};
        if (nvGspBooterSec2StepAt(&plan, i, &r.lateFacts, &step) != NV_GSP_BOOTER_SEC2_OK) {
            nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_SEQUENCE);
            break;
        }
        r.lastStep = step;
        const bool mailboxRead = step.kind == NV_GSP_SEC2_READ32 &&
            (step.capture == NV_GSP_SEC2_RESULT_MAILBOX0 || step.capture == NV_GSP_SEC2_RESULT_MAILBOX1);
        if (diagnosticTail && !mailboxRead && step.kind != NV_GSP_SEC2_CHECK_STATUS) {
            nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_SEQUENCE);
            break; // no store or further wait after failed halt/readback
        }
        bool advance = true;
        NVU32 value = 0;
        NVGspBooterHsU64 writeTime = 0;
        switch (step.kind) {
        case NV_GSP_SEC2_READ32: {
            const bool read = nvGspBooterSec2RunRead(io, step.reg, &value, r);
            if (mailboxRead) {
                if (step.capture == NV_GSP_SEC2_RESULT_MAILBOX0) {
                    r.mailbox0Attempted = true; r.mailbox0Available = read;
                    r.mailbox0Value = value; r.mailbox0Step = i;
                } else {
                    r.mailbox1Attempted = true; r.mailbox1Available = read;
                    r.mailbox1Value = value; r.mailbox1Step = i;
                }
                if (!read) diagnosticTail = true; // still attempt the other planned read
            } else if (!read) {
                advance = false;
            } else switch (step.capture) {
            case NV_GSP_SEC2_AFTER_RESET_HWCFG2:
                r.lateFacts.afterResetHwcfg2 = value;
                r.lateFacts.afterResetHwcfg2Read = true; break;
            case NV_GSP_SEC2_AFTER_RESET_BCR:
                r.lateFacts.afterResetBcr = value;
                r.lateFacts.afterResetBcrRead = true; break;
            case NV_GSP_SEC2_BEFORE_START_CPUCTL:
                r.lateFacts.beforeStartCpuctl = value;
                r.lateFacts.beforeStartCpuctlRead = true;
                if (nvFalconIsHalted(value)) {
                    // A fast run can leave HALTED set throughout sampling.
                    // Establish the pre-start argument before using a changed
                    // status as evidence that this start actually ran.
                    const NVU32 offsets[] = {NV_PFALCON_FALCON_MAILBOX0, NV_PFALCON_FALCON_MAILBOX1};
                    const NVU32 arguments[] = {plan.sequence.mailbox0Input, plan.sequence.mailbox1Input};
                    for (NVU32 word = 0; word < 2; ++word) {
                        r.lastStep.reg = nvSecFalconReg(offsets[word]);
                        r.lastStep.value = arguments[word];
                        if (!nvGspBooterSec2RunRead(io, r.lastStep.reg, &value, r)) {
                            advance = false;
                            break;
                        }
                        if (value != arguments[word]) {
                            nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_EVIDENCE);
                            advance = false;
                            break;
                        }
                    }
                }
                break;
            default: break; // diagnostic reads do not seed completion facts
            }
            break;
        }
        case NV_GSP_SEC2_RMW32:
            advance = nvGspBooterSec2RunRead(io, step.reg, &value, r) &&
                nvGspBooterSec2RunTime(timing, clock, &writeTime, r) &&
                nvGspBooterSec2RunStore(io, step.reg, (value & ~step.mask) | step.value, r);
            break;
        case NV_GSP_SEC2_WRITE32:
            advance = nvGspBooterSec2RunTime(timing, clock, &writeTime, r) &&
                nvGspBooterSec2RunStore(io, step.reg, step.value, r);
            break;
        case NV_GSP_SEC2_POLL32: {
            const bool halt = step.onTimeout == NV_GSP_SEC2_READBACK_THEN_ABORT;
            if (halt) r.haltAttempted = true;
            const NVGspBooterSec2PollResult poll = nvGspBooterSec2RunPoll(step, io, timing, budget, clock, r);
            if (halt) {
                r.haltVerdict = poll;
                r.haltWithinBudget = poll == NV_GSP_SEC2_POLL_SATISFIED;
                r.state = NV_GSP_SEC2_RUN_HALT_READBACK;
                if (!r.haltWithinBudget) {
                    nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_HALT_LIMIT);
                    diagnosticTail = true;
                }
            } else if (poll == NV_GSP_SEC2_POLL_NONFATAL_TIMEOUT) {
                ++r.resetReadyLimitReached;
            } else if (poll != NV_GSP_SEC2_POLL_SATISFIED) {
                nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_POLL_LIMIT);
                advance = false;
            }
            if (poll == NV_GSP_SEC2_POLL_SATISFIED && step.region &&
                step.mask == (NV_PFALCON_FALCON_DMATRFCMD_IDLE_MASK << NV_PFALCON_FALCON_DMATRFCMD_IDLE_SHIFT)) {
                if (r.dmaIdleObserved + 1 != r.dmaCommandsIssued) {
                    nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_EVIDENCE);
                    advance = false;
                } else {
                    ++r.dmaIdleObserved;
                    r.progress.allFirmwareDmaIdleObserved = true; // all ISSUED commands idle
                    r.firmwareLoadComplete = r.dmaIdleObserved ==
                        plan.sequence.secureImemTransferCount + plan.sequence.dmemTransferCount;
                }
            }
            break;
        }
        case NV_GSP_SEC2_DELAY_US:
            advance = nvGspBooterSec2RunDelay(step, timing, budget, clock, r);
            break;
        case NV_GSP_SEC2_SKIP: break;
        case NV_GSP_SEC2_CHECK_STATUS:
            if (r.status == NV_GSP_SEC2_RUN_ACTIVE) {
                const NVGspBooterSec2Completion completion = nvGspBooterSec2JudgeCompletion(
                    r.haltVerdict, r.mailbox0Available, r.mailbox0Value, r.mailbox1Available, r.mailbox1Value);
                if (!r.firmwareLoadComplete || r.wprMailboxIssuedMask != 3 || !r.startIssued || !r.haltAttempted)
                    nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_EVIDENCE);
                else if (nvFalconIsHalted(r.lateFacts.beforeStartCpuctl) &&
                         !r.runningObservedAfterStart && r.mailbox0Value == plan.sequence.mailbox0Input)
                    nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_EVIDENCE);
                else if (completion == NV_GSP_SEC2_COMPLETION_MAILBOX_FAILURE)
                    nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_MAILBOX);
                else if (completion != NV_GSP_SEC2_COMPLETION_OK)
                    nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_EVIDENCE);
                else r.status = NV_GSP_SEC2_RUN_OBSERVED_COMPLETE;
            }
            break;
        default:
            nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_SEQUENCE);
            advance = false; break;
        }
        if (!advance) break;
        r.nextStep = i + 1;
    }
    if (r.status == NV_GSP_SEC2_RUN_ACTIVE) nvGspBooterSec2RunFault(r, NV_GSP_SEC2_RUN_ERR_SEQUENCE);
    nvGspBooterSec2RunFinish(plan, r);
    *out = r;
    return r.status;
}

#endif // NV_GSP_BOOTER_SEC2_RUNNER_HPP
