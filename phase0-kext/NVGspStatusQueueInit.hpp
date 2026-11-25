// SPDX-License-Identifier: MIT
// Pure model of NVIDIA GspStatusQueueInit(), defined at
// reference/open-gpu-kernel-modules/src/nvidia/src/kernel/gpu/gsp/
// message_queue_cpu.c:339-415. kgspBootstrap_TU102() calls it on normal boot
// only (gsp/arch/turing/kernel_gsp_tu102.c:609-612), inside
// NV_ASSERT_OK_OR_RETURN, so any non-NV_OK status aborts bootstrap; resume and
// GC6 exit skip it because GSP-RM restores queue state (:606-607). No MMIO,
// fence, shared-memory or queue-pointer writes happen here, and nothing here
// sets NVGspQueueBackingStatusQueueInitializedByHost.
#ifndef NV_GSP_STATUS_QUEUE_INIT_HPP
#define NV_GSP_STATUS_QUEUE_INIT_HPP

#include "NVGspQueueInit.hpp"

using NVGspStatusInitU32 = unsigned int;

// GspStatusQueueInit(): 4 s default (message_queue_cpu.c:345, with
// GPU_TIMEOUT_FLAGS_DEFAULT at :346); emulation/simulation maxes the timeout
// out at NV_U32_MAX (:350-356) and adds GPU_TIMEOUT_FLAGS_BYPASS_THREAD_STATE
// (:363); gpuSetTimeout() arms both (:366). NV_U32_MAX us is a bounded
// deadline of about 71.6 min, not an unbounded wait.
#define NV_GSP_STATUS_QUEUE_INIT_TIMEOUT_US           4000000u
#define NV_GSP_STATUS_QUEUE_INIT_EMU_SIM_TIMEOUT_US   0xffffffffu

#define NV_GSP_STATUS_QUEUE_INIT_NOT_ATTEMPTED        0u
#define NV_GSP_STATUS_QUEUE_INIT_LINKED               1u
#define NV_GSP_STATUS_QUEUE_INIT_PENDING              2u
#define NV_GSP_STATUS_QUEUE_INIT_TIMEOUT              3u
#define NV_GSP_STATUS_QUEUE_INIT_RESET_REQUIRED       4u
#define NV_GSP_STATUS_QUEUE_INIT_NULL_OUTPUT          5u
#define NV_GSP_STATUS_QUEUE_INIT_NULL_ATTEMPTS        6u
#define NV_GSP_STATUS_QUEUE_INIT_BAD_REGISTERS        7u
#define NV_GSP_STATUS_QUEUE_INIT_LIMIT                8u

struct NVGspStatusQueueInitPolicy {
    NVGspStatusInitU32 timeoutUs;
    bool bypassThreadState;
};

// One loop iteration's observed inputs, in source order: the status-queue
// header snapshot msgqRxLink() reads after portAtomicMemoryFenceFull(), the
// elapsed time gpuCheckTimeout() sees after osSpinLoop(), and the
// kgspHealthCheck_HAL() result. A null peerHeader models an unreadable header
// and is rejected like a not-yet-initialized one. elapsedUs and gspHealthy are
// ignored when that iteration links, because the source returns before
// sampling them.
struct NVGspStatusQueueAttempt {
    const NVGspInitU32 *peerHeader;
    NVGspStatusInitU32 elapsedUs;
    bool gspHealthy;
};

struct NVGspStatusQueueInitResult {
    NVGspStatusInitU32 verdict;
    NVGspStatusInitU32 linkAttempts;     // msgqRxLink() calls, each after a full fence
    NVGspStatusInitU32 lastLinkVerdict;  // NV_GSP_QUEUE_INIT_* of the last attempt
    NVGspStatusInitU32 logDumps;         // kgspDumpGspLogs() calls
    bool cleanupQueue;                   // _gspMsgQueueCleanup() on failure exit
    bool resetThreadStateTimeout;        // threadStateResetTimeout() after link
    NVGspStatusQueueInitPolicy policy;
    NVGspQueueRxLinkPlan link;           // valid only when verdict == LINKED
};

static inline bool nvGspStatusQueueInitSucceeded(NVGspStatusInitU32 verdict)
{
    return verdict == NV_GSP_STATUS_QUEUE_INIT_LINKED;
}

static inline bool nvGspStatusQueueInitTerminal(NVGspStatusInitU32 verdict)
{
    return verdict != NV_GSP_STATUS_QUEUE_INIT_NOT_ATTEMPTED &&
           verdict != NV_GSP_STATUS_QUEUE_INIT_PENDING &&
           verdict < NV_GSP_STATUS_QUEUE_INIT_LIMIT;
}

static inline const char *nvGspStatusQueueInitVerdictName(NVGspStatusInitU32 verdict)
{
    switch (verdict) {
        case NV_GSP_STATUS_QUEUE_INIT_NOT_ATTEMPTED:  return "not-attempted";
        case NV_GSP_STATUS_QUEUE_INIT_LINKED:         return "linked";
        case NV_GSP_STATUS_QUEUE_INIT_PENDING:        return "pending";
        case NV_GSP_STATUS_QUEUE_INIT_TIMEOUT:        return "timeout";
        case NV_GSP_STATUS_QUEUE_INIT_RESET_REQUIRED: return "reset-required";
        case NV_GSP_STATUS_QUEUE_INIT_NULL_OUTPUT:    return "null-output";
        case NV_GSP_STATUS_QUEUE_INIT_NULL_ATTEMPTS:  return "null-attempts";
        case NV_GSP_STATUS_QUEUE_INIT_BAD_REGISTERS:  return "bad-registers";
        default:                                      return "unknown";
    }
}

static inline NVGspStatusQueueInitPolicy nvGspStatusQueueInitPolicy(bool emulationOrSimulation)
{
    NVGspStatusQueueInitPolicy policy = {};
    policy.timeoutUs = emulationOrSimulation
        ? NV_GSP_STATUS_QUEUE_INIT_EMU_SIM_TIMEOUT_US
        : NV_GSP_STATUS_QUEUE_INIT_TIMEOUT_US;
    policy.bypassThreadState = emulationOrSimulation;
    return policy;
}

// Replay GspStatusQueueInit() over recorded per-iteration observations. Source
// order per iteration (message_queue_cpu.c:369-404): full fence (:372),
// msgqRxLink() (:374-375; success returns NV_OK at once, :377-390, after
// threadStateResetTimeout() only when the bypass flag is set, :386-387),
// osSpinLoop() (:392), gpuCheckTimeout() (:394-396; expiry breaks with its
// status), kgspDumpGspLogs() (:398), kgspHealthCheck_HAL() (:399-403; failure
// breaks with NV_ERR_RESET_REQUIRED). So the first link attempt always runs
// even past the deadline, and a timeout outranks an unhealthy GSP in the same
// iteration. The source cleans up only when nRet < 0 (:406-412); this model
// treats every rejected link as negative, so every failure exit after an
// attempt requests _gspMsgQueueCleanup(). A layout msgqRxLink() can never
// accept is retried until the deadline, as in the source (:369 has no retry
// cap); lastLinkVerdict shows why.
// elapsedUs >= timeoutUs is this model's deadline test; the exact boundary
// tick is pinned by host tests, not quoted from gpuCheckTimeout().
// Exhausted observations without an exit yield PENDING. *out is written on
// every path once out is non-null.
static inline NVGspStatusInitU32 nvGspReplayStatusQueueInit(
    const NVGspQueuePlan *layout,
    NVGspInitU32 queueIndex,
    bool emulationOrSimulation,
    const NVGspStatusQueueAttempt *attempts,
    NVGspStatusInitU32 attemptCount,
    NVGspStatusQueueInitResult *out)
{
    if (!out) return NV_GSP_STATUS_QUEUE_INIT_NULL_OUTPUT;

    NVGspStatusQueueInitResult staged = {};
    staged.policy = nvGspStatusQueueInitPolicy(emulationOrSimulation);
    staged.lastLinkVerdict = NV_GSP_QUEUE_INIT_NOT_ATTEMPTED;

    // The source does no register lookup here: before its retry loop,
    // GspStatusQueueInit() (message_queue_cpu.c) only sets its timeout
    // (4000000 us, or NV_U32_MAX plus GPU_TIMEOUT_FLAGS_BYPASS_THREAD_STATE
    // under emulation/simulation) via gpuSetTimeout(). This check is a
    // model-local precondition: a queue index with no planned registers is
    // rejected before any link attempt, so it returns with no cleanup.
    NVGspQueueRegisters regs = {};
    if (nvGspPlanQueueRegisters(queueIndex, &regs) != NV_GSP_QUEUE_REGS_OK) {
        staged.verdict = NV_GSP_STATUS_QUEUE_INIT_BAD_REGISTERS;
        *out = staged;
        return staged.verdict;
    }
    if (!attempts && attemptCount) {
        staged.verdict = NV_GSP_STATUS_QUEUE_INIT_NULL_ATTEMPTS;
        *out = staged;
        return staged.verdict;
    }

    for (NVGspStatusInitU32 i = 0u; i < attemptCount; ++i) {
        const NVGspStatusQueueAttempt &attempt = attempts[i];
        ++staged.linkAttempts;

        NVGspQueueRxLinkPlan link = {};
        staged.lastLinkVerdict =
            nvGspPlanQueueRxLink(layout, queueIndex, attempt.peerHeader, &link);
        if (staged.lastLinkVerdict == NV_GSP_QUEUE_INIT_OK) {
            staged.verdict = NV_GSP_STATUS_QUEUE_INIT_LINKED;
            staged.resetThreadStateTimeout = staged.policy.bypassThreadState;
            staged.link = link;
            *out = staged;
            return staged.verdict;
        }

        if (attempt.elapsedUs >= staged.policy.timeoutUs) {
            staged.verdict = NV_GSP_STATUS_QUEUE_INIT_TIMEOUT;
            staged.cleanupQueue = true;
            *out = staged;
            return staged.verdict;
        }

        ++staged.logDumps;
        if (!attempt.gspHealthy) {
            staged.verdict = NV_GSP_STATUS_QUEUE_INIT_RESET_REQUIRED;
            staged.cleanupQueue = true;
            *out = staged;
            return staged.verdict;
        }
    }

    staged.verdict = NV_GSP_STATUS_QUEUE_INIT_PENDING;
    *out = staged;
    return staged.verdict;
}

#endif // NV_GSP_STATUS_QUEUE_INIT_HPP
