// SPDX-License-Identifier: MIT
// Normal-boot prefix: FWSEC -> GSP RISC-V preparation/LibOS -> SEC2 Booter.
// Stops at callback-observed Booter completion, NOT RM init or a GPU boot.
// No IOKit binding, direct MMIO, allocations, frees, retries or rescue resets.
//
// Source: kernel_gsp_tu102.c:546-572; GSP operations are owned by
// NVGspBootWriteList.hpp. The existing FWSEC and SEC2 runners own their stages.
// BCR=0x111 and mailbox calls are ISSUED, not acknowledged. OpenRM's
// SetRiscvMode only updates software tracking; no extra BCR/ACTIVE poll is added.
//
// Binding limit: host types cannot prove that an IOVA names the supplied bytes,
// that mappings are coherent/owned, or that a Radix3 tree contains the intended
// release. The caller supplies stable, prepared mappings, a cold-boot metadata
// page exactly matching wprImageInput, and a prepared opaque 4 KiB LibOS list.
// Mapping locations and host-authored inputs remain stable until their
// respective lifetimes end; firmware-owned metadata updates are not sampled
// or fabricated here. We compare every duplicated address/extent/initial
// metadata field we have, not invent DMA ownership.
// Radix3 imageBytes is NOT a contiguous span at its root-table address.
//
// POLICY: declared sysmem spans below are disjoint. LibOS/list-referenced
// backing is retained from BCR issue (before split mailbox publication), and
// stays retained even when this prefix succeeds: no GSP consumption proof is
// part of this milestone. WPR-referenced backing is retained from the first
// SEC2 metadata mailbox write. Child staging/metadata lifetimes remain visible.
// Results describe this attempt only and cannot clear an earlier quarantine.
// Callbacks provide ordered I/O and return normally; a hung callback cannot be
// preempted here. A shared checked timing adapter spans ALL child clock scopes.

#ifndef NV_GSP_BOOT_PREFIX_RUNNER_HPP
#define NV_GSP_BOOT_PREFIX_RUNNER_HPP

#define NV_GSP_PREFIX_NO_PLANNED_WRITE 0xffffffffu

#include "NVGspBootWriteList.hpp"
#include "NVGspFwsecFrtsRunner.hpp"
#include "NVGspBooterSec2Runner.hpp"
#include "NVGspWprGa107.hpp"
#include "NVGspWprImage.hpp"
#include "NVGspWprSysmem.hpp"
#include "NVGspWprBootUcode.hpp"
#include "NVGspWprBootDma.hpp"

enum NVGspPrepareRunStatus {
    NV_GSP_PREP_RUN_NOT_ATTEMPTED, NV_GSP_PREP_RUN_ACTIVE, NV_GSP_PREP_RUN_ISSUED,
    NV_GSP_PREP_RUN_DISABLED, NV_GSP_PREP_RUN_ERR_INPUT, NV_GSP_PREP_RUN_ERR_PLAN,
    NV_GSP_PREP_RUN_ERR_IO, NV_GSP_PREP_RUN_ERR_BUDGET, NV_GSP_PREP_RUN_ERR_ADDRESS,
    NV_GSP_PREP_RUN_ERR_VALUE, NV_GSP_PREP_RUN_ERR_READ, NV_GSP_PREP_RUN_ERR_CLOCK,
    NV_GSP_PREP_RUN_ERR_WAIT, NV_GSP_PREP_RUN_ERR_EVIDENCE, NV_GSP_PREP_RUN_ERR_ALIAS
};
struct NVGspPrepareRunResult {
    NVGspPrepareRunStatus status;
    NVU32 nextStep, lastStepIndex, faultStepIndex;
    NVGspBootPrepareOperation lastOperation, faultOperation;
    NVU32 lastRegister, lastReadRegister, lastReadValue, lastWriteValue;
    bool currentReadAvailable;
    NVGspWprU64 readCalls, writeCalls, clockCalls, delayCalls, lastClockSample, lastWaitElapsedUs;
    NVU32 lastWaitIterations, resetReadyLimitReached;
    bool waitIterationLimit;
    bool scrubObserved, bcrIssued, softwareRiscvMode;
    NVU32 libosMailboxIssuedMask;
    NVGspWprU64 libosListAddressIssued; // Full address when both mask bits are set.
};

static inline void nvGspPrepareRunFault(NVGspPrepareRunResult &r, NVGspPrepareRunStatus status)
{
    if (r.status != NV_GSP_PREP_RUN_ACTIVE && r.status != NV_GSP_PREP_RUN_NOT_ATTEMPTED) return;
    r.status = status; r.faultStepIndex = r.lastStepIndex; r.faultOperation = r.lastOperation;
}

// Single GSP-preparation store boundary. ENGINE requires a fresh readable RMW
// sample from this operation, not the raw 0/1 values in the old summary.
static inline bool nvGspPrepareRunStore(const NVGspBootIo &io,
    const NVGspBootPrepareOperation &op, NVU32 value, NVGspPrepareRunResult &r)
{
    const NVU32 absolute = op.reg;
    r.lastRegister = absolute; r.lastWriteValue = value;
    if (!io.write32) {
        nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_IO);
        return false;
    }
    if (!nvIsInGspAperture(absolute) || (absolute & 3u) != 0u) {
        nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_ADDRESS);
        return false;
    }
    if (!io.allowWrites) {
        nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_DISABLED);
        return false;
    }
    if (absolute == NV_PGSP_FALCON_ENGINE) {
        const NVU32 mask = NV_PGSP_FALCON_ENGINE_RESET_MASK << NV_PGSP_FALCON_ENGINE_RESET_SHIFT;
        if (op.kind != NV_GSP_PREP_RMW || op.mask != mask || (op.value & ~mask) ||
            !r.currentReadAvailable || r.lastReadRegister != absolute ||
            value != ((r.lastReadValue & ~mask) | op.value)) {
            nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_VALUE);
            return false;
        }
    } else if (absolute == nvGspRiscvReg(NV_PRISCV_RISCV_BCR_CTRL)) {
        if (op.name != NV_GSP_PREP_BCR || op.kind != NV_GSP_PREP_WRITE ||
            !r.scrubObserved || value != nvGspBootWriteListBcrSelectRiscv()) {
            nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_VALUE);
            return false;
        }
    } else if (absolute == NV_PGSP_FALCON_MAILBOX0 || absolute == NV_PGSP_FALCON_MAILBOX1) {
        if (op.kind != NV_GSP_PREP_WRITE || value != op.value || !r.softwareRiscvMode ||
            (absolute == NV_PGSP_FALCON_MAILBOX0 && (op.name != NV_GSP_PREP_MAILBOX0 || r.libosMailboxIssuedMask)) ||
            (absolute == NV_PGSP_FALCON_MAILBOX1 && (op.name != NV_GSP_PREP_MAILBOX1 || r.libosMailboxIssuedMask != 1))) {
            nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_VALUE);
            return false;
        }
    } else {
        nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_ADDRESS);
        return false;
    }
    if (r.status != NV_GSP_PREP_RUN_ACTIVE && r.status != NV_GSP_PREP_RUN_NOT_ATTEMPTED) return false;
    // Earliest possible publication, before a void callback can return.
    if (op.name == NV_GSP_PREP_BCR) r.bcrIssued = true;
    if (op.name == NV_GSP_PREP_MAILBOX0) {
        r.libosMailboxIssuedMask |= 1u;
        r.libosListAddressIssued = value;
    }
    if (op.name == NV_GSP_PREP_MAILBOX1) {
        r.libosMailboxIssuedMask |= 2u;
        r.libosListAddressIssued |= (NVGspWprU64)value << 32;
    }
    ++r.writeCalls;
    io.write32(io.ctx, absolute, value);
    return true;
}

static inline bool nvGspPrepareRunRead(const NVGspBootIo &io,
    NVU32 absolute, NVU32 *value, NVGspPrepareRunResult &r)
{
    r.lastRegister = absolute; r.currentReadAvailable = false;
    if (!io.read32 || !value) { nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_IO); return false; }
    if (!nvIsInGspAperture(absolute) || (absolute & 3u) ||
        (absolute != NV_PGSP_FALCON_ENGINE && absolute != nvGspFalconReg(NV_PFALCON_FALCON_HWCFG2))) {
        nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_ADDRESS); return false;
    }
    ++r.readCalls;
    *value = io.read32(io.ctx, absolute);
    r.lastReadRegister = absolute; r.lastReadValue = *value;
    if (!nvFwsecFrtsExecReadable(*value)) { nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_READ); return false; }
    r.currentReadAvailable = true;
    return true;
}

static inline bool nvGspPrepareRunTime(const NVGspRunTiming &timing, NVGspRunClockState &clock,
                                      NVGspWprU64 *now, NVGspPrepareRunResult &r)
{
    ++r.clockCalls;
    const auto status = nvGspRunSampleTime(timing, clock, now);
    r.lastClockSample = *now;
    if (status != NV_GSP_RUN_CLOCK_OK) { nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_CLOCK); return false; }
    return true;
}

static inline bool nvGspPrepareRunPoll(const NVGspBootPrepareOperation &op, const NVGspBootIo &io,
    const NVGspRunTiming &timing, const NVGspRunBudget &budget, NVGspRunClockState &clock,
    NVGspPrepareRunResult &r)
{
    NVGspWprU64 start = 0;
    r.lastWaitIterations = 0; r.lastWaitElapsedUs = 0; r.waitIterationLimit = false;
    if (!nvGspPrepareRunTime(timing, clock, &start, r)) return false;
    NVGspWprU64 now = start;
    for (NVU32 i = 0; i < budget.maxWaitIterations; ++i) {
        r.lastWaitElapsedUs = now - start;
        if (r.lastWaitElapsedUs > op.timeoutUs) break;
        ++r.lastWaitIterations;
        NVU32 value = 0;
        if (!nvGspPrepareRunRead(io, op.reg, &value, r) || !nvGspPrepareRunTime(timing, clock, &now, r)) return false;
        r.lastWaitElapsedUs = now - start;
        if ((value & op.mask) == op.value && r.lastWaitElapsedUs <= op.timeoutUs) return true;
        if (r.lastWaitElapsedUs >= op.timeoutUs) break;
        if (i + 1 == budget.maxWaitIterations) { r.waitIterationLimit = true; break; }
        const NVU32 remaining = op.timeoutUs - (NVU32)r.lastWaitElapsedUs;
        ++r.delayCalls;
        timing.delayUs(timing.ctx, remaining < budget.pollIntervalUs ? remaining : budget.pollIntervalUs);
        if (!nvGspPrepareRunTime(timing, clock, &now, r)) return false;
    }
    if (op.timeoutNonfatal) { ++r.resetReadyLimitReached; return true; }
    nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_WAIT);
    return false;
}

static inline bool nvGspBootPrepareBudgetValid(const NVGspBootPreparePlan &p, const NVGspRunBudget &budget)
{
    const NVU32 maxWait = p.scrubTimeoutUs > NV_GSP_BOOTER_EXEC_RESET_READY_BEST_EFFORT_US
        ? p.scrubTimeoutUs : NV_GSP_BOOTER_EXEC_RESET_READY_BEST_EFFORT_US;
    return nvGspRunBudgetValid(budget, NV_GSP_BOOT_PREP_STEP_COUNT, maxWait);
}

// Internal stage runner. The coordinator below supplies the invocation-local
// FWSEC sequencing gate; no caller-owned "FWSEC succeeded" flag is accepted.
static inline NVGspPrepareRunStatus nvGspRunBootPrepare(const NVGspBootPreparePlan *input,
    const NVGspBootIo *inputIo, const NVGspRunTiming *inputTiming, const NVGspRunBudget *inputBudget,
    NVGspPrepareRunResult *out)
{
    if (!input || !inputIo || !inputTiming || !inputBudget || !out) return NV_GSP_PREP_RUN_ERR_INPUT;
    if (nvFwsecFrtsAliases(out, sizeof(*out), input, sizeof(*input)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), inputIo, sizeof(*inputIo)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), inputTiming, sizeof(*inputTiming)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), inputBudget, sizeof(*inputBudget))) return NV_GSP_PREP_RUN_ERR_ALIAS;
    const NVGspBootPreparePlan plan = *input;
    const NVGspBootIo io = *inputIo; const NVGspRunTiming timing = *inputTiming; const NVGspRunBudget budget = *inputBudget;
    if (nvGspValidateBootPrepare(&plan) != NV_GSP_PREP_OK) return NV_GSP_PREP_RUN_ERR_PLAN;
    if (!io.read32 || !io.write32 || !timing.nowUs || !timing.delayUs) return NV_GSP_PREP_RUN_ERR_IO;
    if (!nvGspBootPrepareBudgetValid(plan, budget)) return NV_GSP_PREP_RUN_ERR_BUDGET;
    NVGspPrepareRunResult r = {};
    r.status = NV_GSP_PREP_RUN_ACTIVE; r.lastStepIndex = r.faultStepIndex = ~0u;
    NVGspRunClockState clock = {};
    if (!io.allowWrites) r.status = NV_GSP_PREP_RUN_DISABLED;
    else for (NVU32 i = 0; i < NV_GSP_BOOT_PREP_STEP_COUNT; ++i) {
        r.nextStep = r.lastStepIndex = i; r.currentReadAvailable = false;
        NVGspBootPrepareOperation op = {};
        if (nvGspBootPrepareOperationAt(&plan, i, &op) != NV_GSP_PREP_OK) {
            nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_PLAN); break;
        }
        r.lastOperation = op;
        // Also check between non-poll operations. A deadline or backwards clock
        // after BCR or MAILBOX0 must suppress the next publication/child stage.
        NVGspWprU64 operationTime = 0;
        if (!nvGspPrepareRunTime(timing, clock, &operationTime, r)) break;
        NVU32 value = 0; bool ok = true;
        switch (op.kind) {
        case NV_GSP_PREP_READ: ok = nvGspPrepareRunRead(io, op.reg, &value, r); break;
        case NV_GSP_PREP_RMW:
            ok = nvGspPrepareRunRead(io, op.reg, &value, r);
            if (ok) ok = nvGspPrepareRunTime(timing, clock, &operationTime, r);
            if (ok) ok = nvGspPrepareRunStore(io, op, (value & ~op.mask) | op.value, r);
            break;
        case NV_GSP_PREP_WRITE: ok = nvGspPrepareRunStore(io, op, op.value, r); break;
        case NV_GSP_PREP_POLL:
            ok = nvGspPrepareRunPoll(op, io, timing, budget, clock, r);
            if (ok && op.name == NV_GSP_PREP_SCRUB) r.scrubObserved = true;
            break;
        case NV_GSP_PREP_SOFTWARE_MODE:
            if (!r.bcrIssued) { nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_EVIDENCE); ok = false; }
            else r.softwareRiscvMode = true; // source software bookkeeping only
            break;
        default: nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_PLAN); ok = false; break;
        }
        if (!ok) break;
        r.nextStep = i + 1;
    }
    if (r.status == NV_GSP_PREP_RUN_ACTIVE) {
        if (r.scrubObserved && r.bcrIssued && r.softwareRiscvMode && r.libosMailboxIssuedMask == 3 &&
            r.nextStep == NV_GSP_BOOT_PREP_STEP_COUNT) r.status = NV_GSP_PREP_RUN_ISSUED;
        else nvGspPrepareRunFault(r, NV_GSP_PREP_RUN_ERR_EVIDENCE);
    }
    *out = r;
    return r.status;
}

// Owner-held views. Both remain stable, and the mapped view and IOVA must
// come from one retained allocation.
struct NVGspWprBootloaderBacking {
    const unsigned char *container;
    NVU32 containerBytes;
    const unsigned char *mapped;
    NVU32 mappedBytes;
    NVGspWprU64 iova;
};

struct NVGspBootPrefixBindings {
    NVGspWprImageInput wprImageInput;
    NVGspWprMetaV1 wprMetadata; // initial cold-page snapshot, not a verified GPU result
    NVGspWprU64 wprMetadataDmaAddress, wprMetadataMappingBytes;
    NVGspWprU64 libosListDmaAddress, libosListMappingBytes;
    NVGspWprBootloaderBacking bootloader;
};
struct NVGspBootPrefixInput {
    NVFwsecFrtsExecPlan fwsec;
    NVGspBootPreparePlan gsp;
    NVGspBooterSec2Plan sec2;
    NVGspBootPrefixBindings bindings;
};
struct NVGspBootPrefixBudget {
    NVGspRunBudget fwsec, gsp, sec2;
    NVGspWprU64 maxElapsedUs;
};
enum NVGspBootPrefixStage { NV_GSP_PREFIX_PREFLIGHT, NV_GSP_PREFIX_FWSEC, NV_GSP_PREFIX_GSP, NV_GSP_PREFIX_SEC2, NV_GSP_PREFIX_END };
enum NVGspBootPrefixStatus {
    NV_GSP_PREFIX_NOT_ATTEMPTED, NV_GSP_PREFIX_ACTIVE, NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION,
    NV_GSP_PREFIX_DISABLED, NV_GSP_PREFIX_ERR_INPUT, NV_GSP_PREFIX_ERR_FWSEC_PLAN,
    NV_GSP_PREFIX_ERR_GSP_PLAN, NV_GSP_PREFIX_ERR_SEC2_PLAN, NV_GSP_PREFIX_ERR_METADATA,
    NV_GSP_PREFIX_ERR_BINDING, NV_GSP_PREFIX_ERR_MAPPING, NV_GSP_PREFIX_ERR_BUDGET,
    NV_GSP_PREFIX_ERR_IO, NV_GSP_PREFIX_ERR_ALIAS, NV_GSP_PREFIX_ERR_CLOCK,
    NV_GSP_PREFIX_ERR_FWSEC, NV_GSP_PREFIX_ERR_GSP, NV_GSP_PREFIX_ERR_SEC2,
    NV_GSP_PREFIX_ERR_WPR2_READ, NV_GSP_PREFIX_ERR_WPR2_UP
};
enum NVGspBootPrefixClockIssue {
    NV_GSP_PREFIX_CLOCK_NONE, NV_GSP_PREFIX_CLOCK_UNAVAILABLE,
    NV_GSP_PREFIX_CLOCK_BACKWARDS, NV_GSP_PREFIX_CLOCK_DEADLINE
};

static inline const char *nvGspBootPrefixStatusName(NVGspBootPrefixStatus status)
{
    switch (status) {
    case NV_GSP_PREFIX_NOT_ATTEMPTED: return "not-attempted";
    case NV_GSP_PREFIX_ACTIVE: return "active";
    case NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION: return "sec2-completion-observed-not-rm-init";
    case NV_GSP_PREFIX_DISABLED: return "writes-disabled";
    case NV_GSP_PREFIX_ERR_INPUT: return "null-input";
    case NV_GSP_PREFIX_ERR_FWSEC_PLAN: return "fwsec-plan";
    case NV_GSP_PREFIX_ERR_GSP_PLAN: return "gsp-preparation-plan";
    case NV_GSP_PREFIX_ERR_SEC2_PLAN: return "sec2-plan";
    case NV_GSP_PREFIX_ERR_METADATA: return "cold-boot-metadata-mismatch";
    case NV_GSP_PREFIX_ERR_BINDING: return "component-binding-mismatch";
    case NV_GSP_PREFIX_ERR_MAPPING: return "mapping-range-or-overlap";
    case NV_GSP_PREFIX_ERR_BUDGET: return "invalid-budget";
    case NV_GSP_PREFIX_ERR_IO: return "missing-callback";
    case NV_GSP_PREFIX_ERR_ALIAS: return "output-alias";
    case NV_GSP_PREFIX_ERR_CLOCK: return "global-clock-or-deadline";
    case NV_GSP_PREFIX_ERR_FWSEC: return "fwsec-failed";
    case NV_GSP_PREFIX_ERR_GSP: return "gsp-preparation-failed";
    case NV_GSP_PREFIX_ERR_SEC2: return "sec2-failed";
    case NV_GSP_PREFIX_ERR_WPR2_READ: return "initial-wpr2-unreadable";
    case NV_GSP_PREFIX_ERR_WPR2_UP: return "initial-wpr2-up";
    default: return "unknown";
    }
}
struct NVGspBootPrefixClock {
    NVGspRunTiming source;
    NVGspRunClockState monotonic;
    NVGspWprU64 maxElapsedUs, first, last, samples, delayRequests;
    bool started;
    NVGspBootPrefixClockIssue issue;
};

static inline bool nvGspBootPrefixNow(void *ctx, unsigned long long *out)
{
    NVGspBootPrefixClock &c = *(NVGspBootPrefixClock *)ctx;
    if (c.issue != NV_GSP_PREFIX_CLOCK_NONE) return false;
    ++c.samples;
    const NVGspRunClockStatus status = nvGspRunSampleTime(c.source, c.monotonic, out);
    c.last = *out;
    if (status != NV_GSP_RUN_CLOCK_OK) {
        c.issue = status == NV_GSP_RUN_CLOCK_BACKWARDS ? NV_GSP_PREFIX_CLOCK_BACKWARDS : NV_GSP_PREFIX_CLOCK_UNAVAILABLE;
        return false;
    }
    if (!c.started) { c.first = *out; c.started = true; }
    if (*out - c.first > c.maxElapsedUs) { c.issue = NV_GSP_PREFIX_CLOCK_DEADLINE; return false; }
    return true;
}

static inline void nvGspBootPrefixDelay(void *ctx, NVU32 us)
{
    NVGspBootPrefixClock &c = *(NVGspBootPrefixClock *)ctx;
    if (c.issue != NV_GSP_PREFIX_CLOCK_NONE) return;
    ++c.delayRequests;
    c.source.delayUs(c.source.ctx, us);
}

struct NVGspBootPrefixResult {
    NVGspBootPrefixStatus status;
    NVGspBootPrefixStage stage;
    bool fwsecAttempted, gspAttempted, sec2Attempted;
    NVFwsecFrtsRunResult fwsec;
    NVGspPrepareRunResult gsp;
    NVGspBooterSec2RunResult sec2;
    NVGspBootPrefixClockIssue clockIssue;
    NVGspWprU64 clockSamples, lastClockSample, elapsedUs;
    bool retainFwsecFirmware, retainBooterFirmware, retainWprMetadata;
    bool retainLibosList, retainLibosReferencedBacking, retainWprReferencedBacking;
    bool quarantineFwsecFirmware, quarantineBooterFirmware, quarantineWprMetadata;
    bool quarantineLibos, quarantineWprReferencedBacking, quarantineGsp, quarantineSec2;
    // Present on NV_GSP_PREFIX_DISABLED only. For RMW, value is the field
    // replacement under mask; the full word requires a fresh register read.
    NVU32 firstPlannedFwsecWriteIndex;
    NVFwsecFrtsExecStep firstPlannedFwsecWrite;
    const unsigned char *bootloaderContainer; // Held by the owner through completion.
    NVU32 bootloaderContainerBytes;
};

struct NVGspBootPrefixSpan { NVGspWprU64 address, bytes; };
static inline bool nvGspBootPrefixSpanValid(const NVGspBootPrefixSpan &s)
{
    return s.address && s.bytes && s.bytes - 1 <= ~0ull - s.address;
}
static inline bool nvGspBootPrefixSpansOverlap(const NVGspBootPrefixSpan &a, const NVGspBootPrefixSpan &b)
{
    return a.address <= b.address ? b.address - a.address < a.bytes : a.address - b.address < b.bytes;
}

static inline NVGspBootPrefixStatus nvGspBootPrefixValidateBootloader(const NVGspBootPrefixBindings &b)
{
    const auto &loader = b.bootloader;
    const auto &meta = b.wprMetadata;
    NVGspWprBootUcodePlan plan = {};
    if (!nvGspIsGa107Bootloader610(loader.container, loader.containerBytes) ||
        nvGspPlanWprBootUcode(loader.container, loader.containerBytes, &plan) != NV_GSP_WPR_BOOT_OK ||
        meta.sizeOfBootloader != plan.sourceBytes || meta.bootloaderCodeOffset != plan.monitorCodeOffset ||
        meta.bootloaderDataOffset != plan.monitorDataOffset || meta.bootloaderManifestOffset != plan.manifestOffset)
        return NV_GSP_PREFIX_ERR_METADATA;
    NVGspWprBootDmaPlan dma = {};
    if (!loader.mapped || loader.iova != meta.sysmemAddrOfBootloader ||
        nvGspPlanWprBootDma(loader.iova, loader.mappedBytes, plan.sourceBytes, plan.allocationBytes, &dma) != NV_GSP_WPR_BOOT_DMA_OK ||
        nvFwsecFrtsAliases(loader.mapped, loader.mappedBytes, loader.container, loader.containerBytes))
        return NV_GSP_PREFIX_ERR_MAPPING;
    for (NVU32 i = 0; i < plan.sourceBytes; ++i)
        if (loader.mapped[i] != loader.container[plan.sourceOffset + i]) return NV_GSP_PREFIX_ERR_METADATA;
    for (NVU32 i = plan.sourceBytes; i < loader.mappedBytes; ++i)
        if (loader.mapped[i]) return NV_GSP_PREFIX_ERR_METADATA;
    return NV_GSP_PREFIX_ACTIVE;
}

// The composer and the runner must agree on which GPU mappings can coexist.
static inline NVGspBootPrefixStatus nvGspBootPrefixValidateBindings(const NVGspBootPrefixInput &in)
{
    const auto &b = in.bindings; const auto &m = b.wprMetadata;
    NVGspWprMetaV1 expected = {};
    if (nvGspBuildColdBootWprMeta(&b.wprImageInput, &expected) != NV_GSP_WPR_IMAGE_OK)
        return NV_GSP_PREFIX_ERR_METADATA;
    const unsigned char *have = (const unsigned char *)&m, *want = (const unsigned char *)&expected;
    static_assert(sizeof(NVGspWprMetaV1) == NV_GSP_WPR_META_V1_BYTES, "WPR V1 ABI");
    for (NVU32 i = 0; i < sizeof(m); ++i) if (have[i] != want[i]) return NV_GSP_PREFIX_ERR_METADATA;
    // Regenerate the GA107 placement from the captured boundaries and sizes.
    // Re-serializing the supplied layout alone would validate the same bad offsets twice.
    NVGspGa107WprInput ga107Input = {};
    ga107Input.fbSize = b.wprImageInput.framebufferBytes;
    ga107Input.vgaWorkspaceOffset = b.wprImageInput.vgaWorkspaceOffset;
    ga107Input.mmuLockValid = b.wprImageInput.mmuLockValid;
    ga107Input.mmuLockLo = b.wprImageInput.mmuLockLo;
    ga107Input.bootloaderSize = b.wprImageInput.bootloaderBytes;
    ga107Input.radix3ElfSize = b.wprImageInput.radix3ElfBytes;
    NVGspGa107WprPlan expectedGa107 = {};
    if (nvGspPlanGa107ColdBootWpr(&ga107Input, &expectedGa107) != NV_GSP_GA107_WPR_POLICY_OK)
        return NV_GSP_PREFIX_ERR_METADATA;
    NVGspWprImageInput expectedImage = b.wprImageInput;
    expectedImage.layout = expectedGa107.layout;
    NVGspWprMetaV1 expectedGa107Metadata = {};
    if (nvGspBuildColdBootWprMeta(&expectedImage, &expectedGa107Metadata) != NV_GSP_WPR_IMAGE_OK)
        return NV_GSP_PREFIX_ERR_METADATA;
    const unsigned char *expectedBytes = (const unsigned char *)&expectedGa107Metadata;
    for (NVU32 i = 0; i < sizeof(m); ++i)
        if (have[i] != expectedBytes[i]) return NV_GSP_PREFIX_ERR_METADATA;
    const auto bootloader = nvGspBootPrefixValidateBootloader(b);
    if (bootloader != NV_GSP_PREFIX_ACTIVE) return bootloader;
    const NVGspWprU64 sec2Argument = ((NVGspWprU64)in.sec2.sequence.mailbox1Input << 32) | in.sec2.sequence.mailbox0Input;
    if (in.fwsec.runtime.chipId0 != in.gsp.chipId0 || in.gsp.chipId0 != in.sec2.inputs.chipId0 ||
        m.frtsOffset != in.fwsec.frtsOffset || m.frtsSize != NV_GSP_GA107_FRTS_BYTES ||
        sec2Argument != b.wprMetadataDmaAddress || in.sec2.inputs.wprMetaDmaBytes != b.wprMetadataMappingBytes ||
        in.gsp.writes.libosListGpuAddress != b.libosListDmaAddress)
        return NV_GSP_PREFIX_ERR_BINDING;
    if (b.wprMetadataMappingBytes < NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES ||
        (b.wprMetadataMappingBytes & (NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES - 1)) ||
        b.libosListMappingBytes < NV_GSP_LIBOS_INIT_LIST_BYTES ||
        (b.wprMetadataDmaAddress & (NV_GSP_WPR_SYSMEM_PAGE_BYTES - 1)) ||
        (b.libosListDmaAddress & (NV_GSP_LIBOS_INIT_LIST_BYTES - 1)) ||
        (m.sysmemAddrOfBootloader & (NV_GSP_WPR_SYSMEM_PAGE_BYTES - 1)) ||
        (m.sysmemAddrOfRadix3Elf & (NV_GSP_WPR_SYSMEM_PAGE_BYTES - 1)))
        return NV_GSP_PREFIX_ERR_MAPPING;
    // Strict disjointness is local policy. FRTS is an FB OFFSET, so it is NOT
    // compared to these system-memory IOVAs. Only one Radix3 ROOT page is known.
    const NVGspBootPrefixSpan spans[] = {
        {in.fwsec.runtime.imageDmaAddress, in.fwsec.runtime.imageDmaBytes},
        {in.sec2.inputs.firmwareDmaAddress, in.sec2.inputs.firmwareDmaBytes},
        {b.wprMetadataDmaAddress, b.wprMetadataMappingBytes},
        {b.libosListDmaAddress, b.libosListMappingBytes},
        {b.bootloader.iova, b.bootloader.mappedBytes},
        {m.sysmemAddrOfRadix3Elf, NV_GSP_WPR_SYSMEM_PAGE_BYTES},
        {m.sysmemAddrOfSignature, m.sizeOfSignature},
        {m.sysmemAddrOfCrashReportQueue, m.sizeOfCrashReportQueue}
    };
    for (NVU32 i = 0; i < sizeof(spans)/sizeof(spans[0]); ++i) {
        if (i >= 6 && !spans[i].address && !spans[i].bytes) continue;
        if (!nvGspBootPrefixSpanValid(spans[i])) return NV_GSP_PREFIX_ERR_MAPPING;
        for (NVU32 j = 0; j < i; ++j)
            if (spans[j].bytes && nvGspBootPrefixSpansOverlap(spans[i], spans[j])) return NV_GSP_PREFIX_ERR_MAPPING;
    }
    return NV_GSP_PREFIX_ACTIVE;
}

static inline NVGspBootPrefixStatus nvGspBootPrefixValidate(const NVGspBootPrefixInput &in,
                                                           const NVGspBootPrefixBudget &budget)
{
    if (nvFwsecFrtsExecValidate(&in.fwsec) != NV_FWSEC_EXEC_OK) return NV_GSP_PREFIX_ERR_FWSEC_PLAN;
    if (nvGspValidateBootPrepare(&in.gsp) != NV_GSP_PREP_OK) return NV_GSP_PREFIX_ERR_GSP_PLAN;
    if (nvGspBooterSec2Validate(&in.sec2) != NV_GSP_BOOTER_SEC2_OK) return NV_GSP_PREFIX_ERR_SEC2_PLAN;
    const auto bindings = nvGspBootPrefixValidateBindings(in);
    if (bindings != NV_GSP_PREFIX_ACTIVE) return bindings;
    const NVU32 fwWait = in.fwsec.runtime.waitTimeoutUs > NV_FWSEC_EXEC_RESET_READY_US ?
        in.fwsec.runtime.waitTimeoutUs : NV_FWSEC_EXEC_RESET_READY_US;
    if (!budget.maxElapsedUs || !nvFwsecFrtsRunBudgetValid(budget.fwsec, in.fwsec.stepCount, fwWait) ||
        !nvGspBootPrepareBudgetValid(in.gsp, budget.gsp) ||
        !nvGspBooterSec2RunBudgetValid(budget.sec2, in.sec2.stepCount)) return NV_GSP_PREFIX_ERR_BUDGET;
    return NV_GSP_PREFIX_ACTIVE; // admission only, no execution evidence
}

static inline void nvGspBootPrefixFinish(NVGspBootPrefixResult &r, const NVGspBootPrefixClock &clock)
{
    r.clockIssue = clock.issue; r.clockSamples = clock.samples; r.lastClockSample = clock.last;
    if (clock.started && clock.last >= clock.first) r.elapsedUs = clock.last - clock.first;
    if (clock.issue != NV_GSP_PREFIX_CLOCK_NONE) r.status = NV_GSP_PREFIX_ERR_CLOCK;
    const bool failed = r.status != NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION;
    r.retainFwsecFirmware = r.fwsecAttempted && r.fwsec.retainFirmware;
    r.retainBooterFirmware = r.sec2Attempted && r.sec2.retainFirmware;
    r.retainWprMetadata = r.sec2Attempted && (r.sec2.retainWprMeta || (failed && r.sec2.wprMailboxIssuedMask));
    r.retainLibosList = r.gspAttempted && (r.gsp.bcrIssued || r.gsp.libosMailboxIssuedMask);
    r.retainLibosReferencedBacking = r.retainLibosList;
    r.retainWprReferencedBacking = r.sec2Attempted && r.sec2.wprMailboxIssuedMask != 0;
    r.quarantineFwsecFirmware = failed && r.retainFwsecFirmware;
    r.quarantineBooterFirmware = failed && r.retainBooterFirmware;
    r.quarantineWprMetadata = failed && r.retainWprMetadata;
    r.quarantineLibos = failed && r.retainLibosList;
    r.quarantineWprReferencedBacking = failed && r.retainWprReferencedBacking;
    r.quarantineGsp = failed && (r.fwsec.writeCalls || r.gsp.writeCalls);
    r.quarantineSec2 = failed && r.sec2.writeCalls != 0;
}

// Inspect the same indexed FWSEC plan the runner consumes, without supplying
// late facts or claiming that a read or poll succeeded. The normal prefix
// always starts with FWSEC; if it cannot describe a first store without late
// facts, fail the rehearsal rather than reporting a later stage's store.
static inline bool nvGspBootPrefixDescribeFirstWrite(const NVFwsecFrtsExecPlan &plan,
                                                     NVGspBootPrefixResult &result)
{
    for (NVU32 index = 0; index < plan.stepCount; ++index) {
        NVFwsecFrtsExecStep step = {};
        if (nvFwsecFrtsExecutionStep(&plan, index, nullptr, &step) != NV_FWSEC_EXEC_OK)
            return false;
        if (step.kind != NV_FWSEC_OP_WRITE && step.kind != NV_FWSEC_OP_RMW)
            continue;
        result.firstPlannedFwsecWriteIndex = index;
        result.firstPlannedFwsecWrite = step;
        return true;
    }
    return false;
}

// All component plans, bindings, and budgets are checked BEFORE any callback.
// Only local child return values from this invocation unlock the next stage.
static inline NVGspBootPrefixStatus nvGspRunNormalBootPrefix(const NVGspBootPrefixInput *input,
    const NVGspBootIo *inputIo, const NVGspRunTiming *inputTiming,
    const NVGspBootPrefixBudget *inputBudget, NVGspBootPrefixResult *out)
{
    if (!input || !inputIo || !inputTiming || !inputBudget || !out) return NV_GSP_PREFIX_ERR_INPUT;
    if (nvFwsecFrtsAliases(out, sizeof(*out), input, sizeof(*input)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), inputIo, sizeof(*inputIo)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), inputTiming, sizeof(*inputTiming)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), inputBudget, sizeof(*inputBudget)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), input->bindings.bootloader.container, input->bindings.bootloader.containerBytes) ||
        nvFwsecFrtsAliases(out, sizeof(*out), input->bindings.bootloader.mapped, input->bindings.bootloader.mappedBytes))
        return NV_GSP_PREFIX_ERR_ALIAS;
    const NVGspBootPrefixInput p = *input;
    const NVGspBootIo io = *inputIo; const NVGspRunTiming timing = *inputTiming;
    const NVGspBootPrefixBudget budget = *inputBudget;
    const NVGspBootPrefixStatus admitted = nvGspBootPrefixValidate(p, budget);
    if (admitted != NV_GSP_PREFIX_ACTIVE) return admitted;
    if (!io.read32 || !io.write32 || !timing.nowUs || !timing.delayUs) return NV_GSP_PREFIX_ERR_IO;
    NVGspBootPrefixResult r = {};
    r.status = NV_GSP_PREFIX_ACTIVE;
    r.firstPlannedFwsecWriteIndex = NV_GSP_PREFIX_NO_PLANNED_WRITE;
    NVGspBootPrefixClock clock = {}; clock.source = timing; clock.maxElapsedUs = budget.maxElapsedUs;
    const NVGspRunTiming checked = {nvGspBootPrefixNow, nvGspBootPrefixDelay, &clock};
    NVGspWprU64 boundary = 0;
    if (!io.allowWrites) {
        if (!nvGspBootPrefixDescribeFirstWrite(p.fwsec, r)) return NV_GSP_PREFIX_ERR_FWSEC_PLAN;
        r.status = NV_GSP_PREFIX_DISABLED;
    }
    else do {
        if (!nvGspBootPrefixNow(&clock, &boundary)) break;
        // Normal cold boot requires WPR2 down before the FWSEC reset. Read
        // both halves under the same device ownership as the following writes.
        const NVU32 wprHigh = io.read32(io.ctx, NV_PFB_PRI_MMU_WPR2_ADDR_HI);
        const NVU32 wprLow = io.read32(io.ctx, NV_PFB_PRI_MMU_WPR2_ADDR_LO);
        if (!nvFwsecFrtsExecReadable(wprHigh) || !nvFwsecFrtsExecReadable(wprLow))
            return NV_GSP_PREFIX_ERR_WPR2_READ;
        if (!nvWpr2BootAllowed(wprLow, wprHigh, false))
            return NV_GSP_PREFIX_ERR_WPR2_UP;
        r.stage = NV_GSP_PREFIX_FWSEC;
        r.fwsecAttempted = true;
        const NVFwsecFrtsRunStatus fw = nvFwsecFrtsRun(&p.fwsec, &io, &checked, &budget.fwsec, &r.fwsec);
        if (fw != NV_FWSEC_RUN_OBSERVED_COMPLETE || r.fwsec.status != fw || !r.fwsec.haltWithinBudget ||
            !r.fwsec.firmwareLoadComplete || r.fwsec.completion != NV_FWSEC_COMPLETION_OK) {
            r.status = NV_GSP_PREFIX_ERR_FWSEC; break;
        }
        // Child clocks reset locally; this boundary sample must not.
        if (!nvGspBootPrefixNow(&clock, &boundary)) break;
        r.stage = NV_GSP_PREFIX_GSP; r.gspAttempted = true;
        const NVGspPrepareRunStatus prep = nvGspRunBootPrepare(&p.gsp, &io, &checked, &budget.gsp, &r.gsp);
        if (prep != NV_GSP_PREP_RUN_ISSUED || r.gsp.status != prep || !r.gsp.scrubObserved ||
            !r.gsp.bcrIssued || !r.gsp.softwareRiscvMode || r.gsp.libosMailboxIssuedMask != 3) {
            r.status = NV_GSP_PREFIX_ERR_GSP; break;
        }
        if (!nvGspBootPrefixNow(&clock, &boundary)) break;
        r.stage = NV_GSP_PREFIX_SEC2; r.sec2Attempted = true;
        const NVGspBooterSec2RunStatus sec = nvGspRunBooterSec2(&p.sec2, &io, &checked, &budget.sec2, &r.sec2);
        if (sec != NV_GSP_SEC2_RUN_OBSERVED_COMPLETE || r.sec2.status != sec || !r.sec2.successAvailable ||
            !r.sec2.haltWithinBudget || !r.sec2.firmwareLoadComplete) {
            r.status = NV_GSP_PREFIX_ERR_SEC2; break;
        }
        if (!nvGspBootPrefixNow(&clock, &boundary)) break;
        r.status = NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION; r.stage = NV_GSP_PREFIX_END;
        r.bootloaderContainer = p.bindings.bootloader.container;
        r.bootloaderContainerBytes = p.bindings.bootloader.containerBytes;
    } while (false);
    nvGspBootPrefixFinish(r, clock);
    *out = r;
    return r.status;
}

#endif // NV_GSP_BOOT_PREFIX_RUNNER_HPP
