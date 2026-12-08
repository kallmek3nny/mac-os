// SPDX-License-Identifier: MIT
// Bounded callback-only consumer of NVGspFwsecFrtsExec.hpp (t-ac0e59).
// No IOKit binding, allocation/free, physical MMIO primitive or rescue path.
//
// The plan remains the source of every operation/address/value. In particular,
// kernel_gsp_frts_tu102.c:480-525 passes NULL mailboxes and stops after HS
// failure; only successful halt reaches scratch(0x0e), WPR2 HI, then WPR2 LO.
// kernel_gsp_falcon_ga102.c:119-148 retires DMA once per REGION, not per block.
// See the plan header for full paths, HAL bindings and source/policy distinctions.
//
// POLICY: one synchronous attempt, private snapshots of the plan/I/O/budgets,
// and invocation-owned late facts. The caller keeps the validated firmware
// image, mappings and exclusive engine ownership stable. Callbacks provide
// ordered register access, return normally, and must not throw/reenter the
// attempt. A callback that never returns cannot be preempted by this interface.
// Use both monotonic time and iteration limits, as the SEC2 runner does.
// Delays are requests, not clock evidence. A matching sample after the deadline
// is recorded but cannot prove within-budget completion.
//
// write32 is void: counts/startIssued mean only CALLBACKS ISSUED, never hardware
// acceptance. Completion means callback-observed predicates, not a GPU boot or
// firmware authentication. Pending DMA retains the image. A failed attempt
// after STARTCPU also retains/quarantines it, even if the load DMA was idle:
// no source used here proves a failed FWSEC attempt retired every reference.
// A pre-start failure may retire only its explicitly observed idle DMA prefix.
// Results describe this attempt only: they cannot retire an earlier attempt's
// quarantine or authorize a retry with backing that may still be referenced.

#ifndef NV_GSP_FWSEC_FRTS_RUNNER_HPP
#define NV_GSP_FWSEC_FRTS_RUNNER_HPP

#include "NVGspFwsecFrtsExec.hpp"

enum NVFwsecFrtsRunStatus {
    NV_FWSEC_RUN_NOT_ATTEMPTED, NV_FWSEC_RUN_ACTIVE, NV_FWSEC_RUN_OBSERVED_COMPLETE,
    NV_FWSEC_RUN_WRITES_DISABLED, NV_FWSEC_RUN_ERR_ARGUMENT, NV_FWSEC_RUN_ERR_PLAN,
    NV_FWSEC_RUN_ERR_IO, NV_FWSEC_RUN_ERR_BUDGET, NV_FWSEC_RUN_ERR_ADDRESS,
    NV_FWSEC_RUN_ERR_WRITE_VALUE, NV_FWSEC_RUN_ERR_READ, NV_FWSEC_RUN_ERR_CLOCK,
    NV_FWSEC_RUN_ERR_POLL_LIMIT, NV_FWSEC_RUN_ERR_HALT_LIMIT,
    NV_FWSEC_RUN_ERR_FRTS, NV_FWSEC_RUN_ERR_WPR_HIGH, NV_FWSEC_RUN_ERR_WPR_LOW,
    NV_FWSEC_RUN_ERR_EVIDENCE, NV_FWSEC_RUN_ERR_SEQUENCE, NV_FWSEC_RUN_ERR_ALIAS,
    NV_FWSEC_RUN_STATUS_LIMIT
};

enum NVFwsecFrtsRunState {
    NV_FWSEC_RUN_IDLE, NV_FWSEC_RUN_EXECUTING, NV_FWSEC_RUN_STOPPED, NV_FWSEC_RUN_COMPLETED
};

enum NVFwsecFrtsWaitStop {
    NV_FWSEC_WAIT_NONE, NV_FWSEC_WAIT_PREDICATE, NV_FWSEC_WAIT_DEADLINE,
    NV_FWSEC_WAIT_ITERATIONS, NV_FWSEC_WAIT_UNREADABLE, NV_FWSEC_WAIT_CLOCK_ERROR
};

#define NV_FWSEC_RUN_NO_STEP 0xffffffffu

struct NVFwsecFrtsRunResult {
    NVFwsecFrtsRunStatus status;
    NVFwsecFrtsRunState state;
    NVFwsecFrtsCompletion completion;
    NVU32 nextStep;
    NVU32 lastStepIndex;
    NVFwsecFrtsExecStep lastStep;
    NVU32 faultStepIndex;
    NVFwsecFrtsExecStep faultStep;
    NVU32 faultValue;
    bool faultReadAvailable;
    NVU32 lastRegister;
    NVU32 lastReadValue;
    NVU32 lastWriteValue;
    bool currentReadAvailable;
    NVGspWprU64 readCalls;
    NVGspWprU64 writeCalls;
    NVGspWprU64 clockCalls;
    NVGspWprU64 delayCalls;
    NVGspWprU64 requestedDelayUs;
    NVGspWprU64 lastClockSample;
    NVGspWprU64 lastWaitElapsedUs;
    NVU32 lastWaitIterations;
    NVFwsecFrtsWaitStop lastWaitStop;
    bool lastWaitPredicateObserved;
    NVU32 resetReadyLimitReached;
    NVU32 dmaCommandsIssued;
    NVU32 imemCommandsIssued;
    NVU32 dmemCommandsIssued;
    NVU32 dmaCommandsRetired; // only from successful per-region IDLE waits
    bool imemIdleObserved;
    bool dmemIdleObserved;
    bool allIssuedDmaIdleObserved;
    bool firmwareLoadComplete;
    bool startIssued;
    bool haltAttempted;
    bool haltObserved;
    bool haltWithinBudget;
    NVFwsecFrtsExecFacts lateFacts;
    NVU32 resultReadAttempts;
    NVU32 resultReadCount;
    NVFwsecFrtsResultRead resultReads[3];
    bool retainFirmware;
    bool quarantineFirmware;
    bool quarantineGsp;
    bool frtsStateUnproven;
};

static inline const char *nvFwsecFrtsRunStatusName(NVFwsecFrtsRunStatus status)
{
    switch (status) {
    case NV_FWSEC_RUN_NOT_ATTEMPTED:    return "not-attempted";
    case NV_FWSEC_RUN_ACTIVE:           return "active";
    case NV_FWSEC_RUN_OBSERVED_COMPLETE:return "callback-frts-predicates-observed";
    case NV_FWSEC_RUN_WRITES_DISABLED: return "writes-disabled";
    case NV_FWSEC_RUN_ERR_ARGUMENT:    return "null-argument";
    case NV_FWSEC_RUN_ERR_PLAN:        return "invalid-plan";
    case NV_FWSEC_RUN_ERR_IO:          return "missing-callback";
    case NV_FWSEC_RUN_ERR_BUDGET:      return "invalid-budget";
    case NV_FWSEC_RUN_ERR_ADDRESS:     return "fwsec-address-refused";
    case NV_FWSEC_RUN_ERR_WRITE_VALUE: return "falcon-control-value-refused";
    case NV_FWSEC_RUN_ERR_READ:        return "unavailable-read";
    case NV_FWSEC_RUN_ERR_CLOCK:       return "unavailable-or-backwards-clock";
    case NV_FWSEC_RUN_ERR_POLL_LIMIT:  return "required-poll-limit";
    case NV_FWSEC_RUN_ERR_HALT_LIMIT:  return "halt-limit-no-result-reads";
    case NV_FWSEC_RUN_ERR_FRTS:        return "fwsec-frts-error";
    case NV_FWSEC_RUN_ERR_WPR_HIGH:    return "wpr2-not-initialized";
    case NV_FWSEC_RUN_ERR_WPR_LOW:     return "wpr2-offset-mismatch";
    case NV_FWSEC_RUN_ERR_EVIDENCE:    return "inconsistent-evidence";
    case NV_FWSEC_RUN_ERR_SEQUENCE:    return "sequence-refused";
    case NV_FWSEC_RUN_ERR_ALIAS:       return "output-alias";
    default:                           return "unknown";
    }
}

static inline void nvFwsecFrtsRunFault(NVFwsecFrtsRunResult &r, NVFwsecFrtsRunStatus status)
{
    if (r.status != NV_FWSEC_RUN_ACTIVE && r.status != NV_FWSEC_RUN_NOT_ATTEMPTED) return;
    r.status = status;
    r.faultStepIndex = r.lastStepIndex;
    r.faultStep = r.lastStep;
    r.faultValue = r.lastReadValue;
    r.faultReadAvailable = r.currentReadAvailable;
}

// Single audited writer; stock callback name/routing is preserved. No result
// register can pass this GSP-only guard. BCR can only select Falcon with zero.
static inline bool nvFwsecFrtsRunStore(const NVGspBootIo &io, NVU32 absolute,
                                      NVU32 value, NVFwsecFrtsRunResult &r)
{
    r.lastRegister = absolute;
    r.lastWriteValue = value;
    if (!io.write32) {
        nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_IO);
        return false;
    }
    if (!nvIsInGspAperture(absolute) || (absolute & 3u) != 0u) {
        nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_ADDRESS);
        return false;
    }
    if (!io.allowWrites) {
        nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_WRITES_DISABLED);
        return false;
    }
    if (absolute == NV_PGSP_FALCON_MAILBOX0 || absolute == NV_PGSP_FALCON_MAILBOX1) {
        nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_ADDRESS);
        return false;
    }
    if (absolute == nvGspRiscvReg(NV_PRISCV_RISCV_BCR_CTRL) && value != 0u) {
        nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_WRITE_VALUE);
        return false;
    }
    if ((absolute == nvGspFalconReg(NV_PFALCON_FALCON_CPUCTL) ||
         absolute == nvGspFalconReg(NV_PFALCON_FALCON_CPUCTL_ALIAS)) &&
        value != (1u << NV_PFALCON_FALCON_CPUCTL_STARTCPU_SHIFT)) {
        nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_WRITE_VALUE);
        return false;
    }
    if (r.status != NV_FWSEC_RUN_ACTIVE && r.status != NV_FWSEC_RUN_NOT_ATTEMPTED) return false;
    // Record possible references before invoking the void callback, not after
    // pretending it returned an acknowledgement.
    if (absolute == nvGspFalconReg(NV_PFALCON_FALCON_DMATRFCMD)) {
        if (r.lastStep.name != NV_FWSEC_STEP_DMA_LAUNCH ||
            (r.lastStep.region != 1 && r.lastStep.region != 2)) {
            nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_SEQUENCE);
            return false;
        }
        ++r.dmaCommandsIssued;
        if (r.lastStep.region == 1) ++r.imemCommandsIssued;
        else ++r.dmemCommandsIssued;
    }
    if (absolute == nvGspFalconReg(NV_PFALCON_FALCON_CPUCTL) ||
        absolute == nvGspFalconReg(NV_PFALCON_FALCON_CPUCTL_ALIAS)) r.startIssued = true;
    ++r.writeCalls;
    io.write32(io.ctx, absolute, value);
    return true;
}

// An exact read-only whitelist, not an enlargement of the GSP write aperture.
// Names AND kinds AND addresses must match the plan's three result operations.
static inline NVU32 nvFwsecFrtsRunResultReadIndex(const NVFwsecFrtsExecStep &s)
{
    if (s.name == NV_FWSEC_STEP_FRTS_ERROR && s.kind == NV_FWSEC_OP_READ_EQUAL &&
        s.reg == NV_PBUS_VBIOS_SCRATCH(0x0e)) return 0;
    if (s.name == NV_FWSEC_STEP_WPR_HIGH && s.kind == NV_FWSEC_OP_READ_NONZERO &&
        s.reg == NV_PFB_PRI_MMU_WPR2_ADDR_HI) return 1;
    if (s.name == NV_FWSEC_STEP_WPR_LOW && s.kind == NV_FWSEC_OP_READ_EQUAL &&
        s.reg == NV_PFB_PRI_MMU_WPR2_ADDR_LO) return 2;
    return NV_FWSEC_RUN_NO_STEP;
}

static inline bool nvFwsecFrtsRunRead(const NVGspBootIo &io, const NVFwsecFrtsExecStep &s,
                                     NVU32 *value, NVFwsecFrtsRunResult &r)
{
    const NVU32 absolute = s.reg;
    r.lastRegister = absolute;
    r.currentReadAvailable = false;
    if (!io.read32 || !value) {
        nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_IO);
        return false;
    }
    const bool inGsp = nvIsInGspAperture(absolute);
    const NVU32 resultIndex = nvFwsecFrtsRunResultReadIndex(s);
    if ((absolute & 3u) != 0u || absolute == NV_PGSP_FALCON_MAILBOX0 ||
        absolute == NV_PGSP_FALCON_MAILBOX1 || (!inGsp && resultIndex == NV_FWSEC_RUN_NO_STEP)) {
        nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_ADDRESS);
        return false;
    }
    if (!inGsp && (!r.haltWithinBudget || !r.firmwareLoadComplete || !r.startIssued ||
                   resultIndex != r.resultReadCount)) {
        nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_EVIDENCE);
        return false;
    }
    if (r.status != NV_FWSEC_RUN_ACTIVE && r.status != NV_FWSEC_RUN_NOT_ATTEMPTED) return false;
    ++r.readCalls;
    *value = io.read32(io.ctx, absolute);
    r.lastReadValue = *value;
    if (!nvFwsecFrtsExecReadable(*value)) {
        nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_READ);
        return false;
    }
    r.currentReadAvailable = true;
    return true;
}

static inline bool nvFwsecFrtsRunTime(const NVGspRunTiming &timing,
    NVGspRunClockState &clock, NVGspWprU64 *now, NVFwsecFrtsRunResult &r)
{
    ++r.clockCalls;
    NVGspWprU64 sample = 0;
    const NVGspRunClockStatus status = nvGspRunSampleTime(timing, clock, &sample);
    r.lastClockSample = sample;
    if (status != NV_GSP_RUN_CLOCK_OK) {
        r.lastWaitStop = NV_FWSEC_WAIT_CLOCK_ERROR;
        nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_CLOCK);
        return false;
    }
    *now = sample;
    return true;
}

enum NVFwsecFrtsPoll { NV_FWSEC_POLL_MATCHED, NV_FWSEC_POLL_LIMIT, NV_FWSEC_POLL_ERROR };

static inline NVFwsecFrtsPoll nvFwsecFrtsRunPoll(const NVFwsecFrtsExecStep &step,
    const NVGspBootIo &io, const NVGspRunTiming &timing, const NVGspRunBudget &budget,
    NVGspRunClockState &clock, NVFwsecFrtsRunResult &r)
{
    r.lastWaitElapsedUs = 0;
    r.lastWaitIterations = 0;
    r.lastWaitStop = NV_FWSEC_WAIT_NONE;
    r.lastWaitPredicateObserved = false;
    NVGspWprU64 start = 0;
    if (!nvFwsecFrtsRunTime(timing, clock, &start, r)) return NV_FWSEC_POLL_ERROR;
    NVGspWprU64 now = start;
    for (NVU32 i = 0; i < budget.maxWaitIterations; ++i) {
        r.lastWaitElapsedUs = now - start; // no overflowing absolute deadline
        if (r.lastWaitElapsedUs > step.timeoutUs) {
            r.lastWaitStop = NV_FWSEC_WAIT_DEADLINE;
            return NV_FWSEC_POLL_LIMIT;
        }
        ++r.lastWaitIterations;
        NVU32 value = 0;
        if (!nvFwsecFrtsRunRead(io, step, &value, r)) {
            r.lastWaitStop = NV_FWSEC_WAIT_UNREADABLE;
            return NV_FWSEC_POLL_ERROR;
        }
        r.lastWaitPredicateObserved = (value & step.mask) == step.value;
        if (step.name == NV_FWSEC_STEP_HALT && r.lastWaitPredicateObserved) r.haltObserved = true;
        if (!nvFwsecFrtsRunTime(timing, clock, &now, r)) return NV_FWSEC_POLL_ERROR;
        r.lastWaitElapsedUs = now - start;
        if (r.lastWaitPredicateObserved && r.lastWaitElapsedUs <= step.timeoutUs) {
            r.lastWaitStop = NV_FWSEC_WAIT_PREDICATE;
            return NV_FWSEC_POLL_MATCHED;
        }
        if (r.lastWaitElapsedUs >= step.timeoutUs) {
            r.lastWaitStop = NV_FWSEC_WAIT_DEADLINE;
            return NV_FWSEC_POLL_LIMIT;
        }
        if (i + 1 == budget.maxWaitIterations) {
            r.lastWaitStop = NV_FWSEC_WAIT_ITERATIONS;
            return NV_FWSEC_POLL_LIMIT;
        }
        const NVU32 remaining = step.timeoutUs - (NVU32)r.lastWaitElapsedUs;
        const NVU32 delay = remaining < budget.pollIntervalUs ? remaining : budget.pollIntervalUs;
        ++r.delayCalls;
        r.requestedDelayUs += delay; // worst-case sum checked in budget preflight
        timing.delayUs(timing.ctx, delay);
        if (!nvFwsecFrtsRunTime(timing, clock, &now, r)) return NV_FWSEC_POLL_ERROR;
    }
    return NV_FWSEC_POLL_ERROR;
}

static inline bool nvFwsecFrtsRunBudgetValid(const NVGspRunBudget &budget,
                                            NVU32 stepCount, NVU32 maxWaitUs)
{
    return nvGspRunBudgetValid(budget, stepCount, maxWaitUs);
}

// Preflight refusals leave *out untouched and make zero callbacks. Successful
// preflight publishes a result even for dry run, which also makes zero callbacks.
static inline NVFwsecFrtsRunStatus nvFwsecFrtsRun(
    const NVFwsecFrtsExecPlan *inputPlan, const NVGspBootIo *inputIo,
    const NVGspRunTiming *inputTiming, const NVGspRunBudget *inputBudget,
    NVFwsecFrtsRunResult *out)
{
    if (!inputPlan || !inputIo || !inputTiming || !inputBudget || !out) return NV_FWSEC_RUN_ERR_ARGUMENT;
    if (nvFwsecFrtsAliases(out, sizeof(*out), inputPlan, sizeof(*inputPlan)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), inputIo, sizeof(*inputIo)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), inputTiming, sizeof(*inputTiming)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), inputBudget, sizeof(*inputBudget))) return NV_FWSEC_RUN_ERR_ALIAS;
    const NVFwsecFrtsExecPlan plan = *inputPlan;
    const NVGspBootIo io = *inputIo;
    const NVGspRunTiming timing = *inputTiming;
    const NVGspRunBudget budget = *inputBudget;
    if (nvFwsecFrtsExecValidate(&plan) != NV_FWSEC_EXEC_OK) return NV_FWSEC_RUN_ERR_PLAN;
    if (!io.read32 || !io.write32 || !timing.nowUs || !timing.delayUs) return NV_FWSEC_RUN_ERR_IO;
    const NVU32 maxWaitUs = plan.runtime.waitTimeoutUs > NV_FWSEC_EXEC_RESET_READY_US
        ? plan.runtime.waitTimeoutUs : NV_FWSEC_EXEC_RESET_READY_US;
    if (!nvFwsecFrtsRunBudgetValid(budget, plan.stepCount, maxWaitUs)) return NV_FWSEC_RUN_ERR_BUDGET;

    NVFwsecFrtsRunResult r = {};
    r.status = NV_FWSEC_RUN_ACTIVE;
    r.state = NV_FWSEC_RUN_EXECUTING;
    r.completion = NV_FWSEC_COMPLETION_PENDING;
    r.lastStepIndex = r.faultStepIndex = NV_FWSEC_RUN_NO_STEP;
    NVGspRunClockState clock = {};
    if (!io.allowWrites) r.status = NV_FWSEC_RUN_WRITES_DISABLED;
    else for (NVU32 i = 0; i < plan.stepCount; ++i) {
        r.nextStep = i;
        r.lastStepIndex = i;
        r.currentReadAvailable = false;
        NVFwsecFrtsExecStep step = {};
        if (nvFwsecFrtsExecutionStep(&plan, i, &r.lateFacts, &step) != NV_FWSEC_EXEC_OK) {
            nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_SEQUENCE);
            break;
        }
        r.lastStep = step;
        NVU32 value = 0;
        NVGspWprU64 writeTime = 0;
        bool advance = true;
        switch (step.kind) {
        case NV_FWSEC_OP_READ:
            advance = nvFwsecFrtsRunRead(io, step, &value, r);
            if (advance) switch (step.name) {
            case NV_FWSEC_STEP_CAPTURE_HWCFG2: r.lateFacts.hwcfg2Read = true; r.lateFacts.hwcfg2 = value; break;
            case NV_FWSEC_STEP_CAPTURE_BCR: r.lateFacts.bcrRead = true; r.lateFacts.bcr = value; break;
            case NV_FWSEC_STEP_CAPTURE_CPUCTL: r.lateFacts.cpuctlRead = true; r.lateFacts.cpuctl = value; break;
            default: break; // propagation reads cannot seed late facts
            }
            break;
        case NV_FWSEC_OP_RMW:
            advance = nvFwsecFrtsRunRead(io, step, &value, r);
            if (advance) advance = nvFwsecFrtsRunTime(timing, clock, &writeTime, r) &&
                nvFwsecFrtsRunStore(io, step.reg, (value & ~step.mask) | step.value, r);
            break;
        case NV_FWSEC_OP_WRITE:
            advance = nvFwsecFrtsRunTime(timing, clock, &writeTime, r) &&
                nvFwsecFrtsRunStore(io, step.reg, step.value, r);
            break;
        case NV_FWSEC_OP_POLL_EQUAL: {
            const bool halt = step.name == NV_FWSEC_STEP_HALT;
            if (halt) r.haltAttempted = true;
            const NVFwsecFrtsPoll poll = nvFwsecFrtsRunPoll(step, io, timing, budget, clock, r);
            if (poll == NV_FWSEC_POLL_MATCHED) {
                if (halt) r.haltWithinBudget = true;
                if (step.name == NV_FWSEC_STEP_DMA_IDLE) {
                    const bool imem = step.region == 1;
                    const NVU32 imemCount = plan.imemBytes / NV_FWSEC_EXEC_BLOCK_BYTES;
                    const NVU32 dmemCount = plan.prepared.dmemBytes / NV_FWSEC_EXEC_BLOCK_BYTES;
                    if ((imem && (r.imemIdleObserved || r.imemCommandsIssued != imemCount || r.dmemCommandsIssued)) ||
                        (!imem && (step.region != 2 || !r.imemIdleObserved || r.dmemIdleObserved ||
                                   r.imemCommandsIssued != imemCount || r.dmemCommandsIssued != dmemCount ||
                                   r.dmaCommandsIssued != imemCount + dmemCount))) {
                        nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_EVIDENCE);
                        advance = false;
                    } else {
                        if (imem) r.imemIdleObserved = true;
                        else r.dmemIdleObserved = true;
                        r.dmaCommandsRetired = r.dmaCommandsIssued;
                        r.firmwareLoadComplete = r.imemIdleObserved && r.dmemIdleObserved;
                    }
                }
            } else if (poll == NV_FWSEC_POLL_LIMIT && step.timeoutNonfatal) {
                ++r.resetReadyLimitReached;
            } else {
                if (halt) r.completion = NV_FWSEC_COMPLETION_HS_FAILED;
                nvFwsecFrtsRunFault(r, halt ? NV_FWSEC_RUN_ERR_HALT_LIMIT : NV_FWSEC_RUN_ERR_POLL_LIMIT);
                advance = false; // FWSEC has NO post-failure mailbox/result reads
            }
            break;
        }
        case NV_FWSEC_OP_READ_EQUAL: case NV_FWSEC_OP_READ_NONZERO: {
            if (r.resultReadCount >= 3) {
                nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_SEQUENCE);
                advance = false;
                break;
            }
            ++r.resultReadAttempts;
            advance = nvFwsecFrtsRunRead(io, step, &value, r);
            if (!advance) {
                if (r.status == NV_FWSEC_RUN_ERR_READ) r.completion = NV_FWSEC_COMPLETION_UNREADABLE;
                break;
            }
            r.resultReads[r.resultReadCount++] = {step.name, value};
            r.completion = nvFwsecFrtsObserveCompletion(&plan, NV_FWSEC_HS_HALTED_IN_BUDGET,
                r.firmwareLoadComplete, r.resultReads, r.resultReadCount);
            if (r.completion == NV_FWSEC_COMPLETION_OK) {
                if (i + 1 == plan.stepCount) r.status = NV_FWSEC_RUN_OBSERVED_COMPLETE;
                else nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_SEQUENCE);
            } else if (r.completion != NV_FWSEC_COMPLETION_PENDING) {
                nvFwsecFrtsRunFault(r, r.completion == NV_FWSEC_COMPLETION_FRTS_ERROR ? NV_FWSEC_RUN_ERR_FRTS :
                    r.completion == NV_FWSEC_COMPLETION_WPR_ABSENT ? NV_FWSEC_RUN_ERR_WPR_HIGH :
                    r.completion == NV_FWSEC_COMPLETION_WPR_MISMATCH ? NV_FWSEC_RUN_ERR_WPR_LOW : NV_FWSEC_RUN_ERR_EVIDENCE);
                advance = false;
            }
            break;
        }
        case NV_FWSEC_OP_SKIP: break;
        default: nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_SEQUENCE); advance = false; break;
        }
        if (!advance) break;
        r.nextStep = i + 1;
        if (r.status != NV_FWSEC_RUN_ACTIVE) break;
    }
    if (r.status == NV_FWSEC_RUN_ACTIVE) nvFwsecFrtsRunFault(r, NV_FWSEC_RUN_ERR_SEQUENCE);
    const bool complete = r.status == NV_FWSEC_RUN_OBSERVED_COMPLETE;
    r.allIssuedDmaIdleObserved = r.dmaCommandsIssued != 0 && r.dmaCommandsRetired == r.dmaCommandsIssued;
    r.retainFirmware = r.dmaCommandsRetired < r.dmaCommandsIssued || (r.startIssued && !complete);
    r.quarantineFirmware = !complete && r.retainFirmware;
    r.quarantineGsp = !complete && r.writeCalls != 0;
    r.frtsStateUnproven = r.startIssued && !complete;
    r.state = complete ? NV_FWSEC_RUN_COMPLETED : NV_FWSEC_RUN_STOPPED;
    *out = r;
    return r.status;
}

#endif // NV_GSP_FWSEC_FRTS_RUNNER_HPP
