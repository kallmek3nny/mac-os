//
//  IntelGtReset.hpp
//  Gen12 (Tiger Lake) ENGINE RECOVERY composition -- the layer that answers
//  "what does this driver do when the fence never fires?", which every header
//  beneath it declines to answer.
//
//  WHAT WAS MISSING
//  ----------------
//  IntelGtBlt.hpp composes packets saying what the engine would DO.
//  IntelGtBatch.hpp assembles those into a terminated batch buffer.
//  IntelGtRing.hpp writes an MI_BATCH_BUFFER_START into a circular buffer.
//  IntelGtExec.hpp judges whether a submission is admissible.
//  IntelGtFence.hpp composes the completion signal that would let this driver
//  learn the work finished.
//
//  All six describe the path where things WORK. None of them answers the
//  question that follows immediately from the fence layer existing at all: the
//  fence is a polled observation, so the driver's own code has to decide, at
//  some point, that the observation is never going to arrive. That decision has
//  no representation anywhere in this tree, and its absence is not symmetric
//  with the others -- a driver that cannot conclude "this did not finish" waits
//  forever on the one code path where the hardware is in the worst state, which
//  is exactly the path where waiting forever is least acceptable.
//
//  Worse, the two readings are INDISTINGUISHABLE from the fence alone.
//  igGtfSeqnoPassed() returning false means "not yet" and means "never", and
//  those call for opposite actions: keep polling, or stop the engine and
//  recover. handoff34 section 1's class one layer up -- a bool satisfied by two
//  categorically different states at once -- except here the two states are a
//  healthy in-flight submission and a hung engine.
//
//  WHAT THIS HEADER DOES AND DOES NOT DO
//  -------------------------------------
//  The original helpers compose and judge supplied register words; the
//  read-only IntelGtProbe consumes those judgments. The BCS0 executor below
//  additionally drives a bounded reset through caller-supplied I/O callbacks.
//  IntelGtBringup connects those callbacks to its opt-in hardware writer.
//  Host tests exercise the same executor against simulated registers.
//
//  THE CITED HALF
//  --------------
//  Registers, reset timings and the Tiger Lake double-reset sequence are
//  derived from reference/i915/. tools/check-registers.py verifies every I915
//  constant in this header, its value and its line citation. Poll intervals
//  and the stop budget are explicitly POLICY choices.
//
//  Where a value is composed from the sibling that owns it rather than spelled
//  as a literal, that is deliberate -- handoff37 section 2a. A wrong NAME is a
//  compile error clang points at; a wrong VALUE compiles cleanly and every gate
//  stays green over it.
//
//  Same rule as the nine headers before it: DEPENDENCY-FREE. No IOKit, no kernel
//  types or allocation. All includes are quoted dependency-free siblings;
//  the executor delegates waiting to its delay callback. IntelGtFence.hpp
//  includes IntelGtCmd.hpp, supplying IGU32 and the engine bases:
//  igGtrWaitVerdict() calls igGtfSeqnoPassed(), because the question "did the
//  fence pass" has exactly one owner and a second copy of that comparison here
//  would be a silent duplicate of a field layout. -I phase0-kext parses this
//  file standalone.
//
#ifndef IntelGtReset_hpp
#define IntelGtReset_hpp

#include "IntelGtFence.hpp"
#include "IntelGtLrc.hpp"
#include "IntelGtTeardown.hpp"
#include "IntelGtCsb.hpp"

// ---------------------------------------------------------------------------
// Register offsets -- CITED
// ---------------------------------------------------------------------------
//
// These are engine-relative, exactly like IG_GT_RING_TAIL_OFFSET_I915_0x30 and
// its siblings in IntelGtCmd.hpp: add an engine base to get an absolute offset.
// That is the same shape the ring registers already use, and it is the reason
// the composer below takes a base rather than embedding one.
#define IG_GTR_RESET_CTL_OFFSET_I915_0xD0    0xD0u  // intel_engine_regs.h:103 RING_RESET_CTL
#define IG_GTR_MI_MODE_OFFSET_I915_0x9C      0x9Cu  // intel_engine_regs.h:73 RING_MI_MODE

// RING_RESET_CTL bits. REG_BIT(n) is (1 << n) -- these three are the whole of
// that register this driver would ever touch.
#define IG_GTR_RESET_REQUEST_I915_BIT0       (1u << 0)  // intel_engine_regs.h:106 RESET_CTL_REQUEST_RESET
#define IG_GTR_RESET_READY_I915_BIT1         (1u << 1)  // intel_engine_regs.h:105 RESET_CTL_READY_TO_RESET
#define IG_GTR_RESET_CAT_ERROR_I915_BIT2     (1u << 2)  // intel_engine_regs.h:104 RESET_CTL_CAT_ERROR

// RING_MI_MODE bit 8. Setting it asks the engine to stop fetching commands,
// which is what has to happen BEFORE a reset request -- an engine still pulling
// from the ring can retire the very work the driver decided was hung.
#define IG_GTR_STOP_RING_I915_BIT8           (1u << 8)  // intel_engine_regs.h:78 STOP_RING

// ---------------------------------------------------------------------------
// Policy constants
// ---------------------------------------------------------------------------
//
// POLICY, not measured, and not citable: reference/i915/ describes the
// registers and says nothing about how long a driver should wait. Every number
// below is this project's own choice and is named so that it cannot be mistaken
// for a hardware fact.
//
// The poll budget is a COUNT, deliberately, not a duration. A duration would
// need a clock, and a clock is exactly the kind of dependency that would stop
// this header parsing standalone and stop the host suite driving it. The caller
// owns the delay between polls; this header owns the arithmetic over how many
// have happened.
#define IG_GTR_POLL_BUDGET_POLICY_200        200u

// The ready-bit poll budget after a reset request is SEPARATE from the
// completion budget and much smaller, because the two wait on different things:
// the first waits on submitted work whose length this driver does not know, and
// the second waits on a hardware handshake that either happens promptly or is
// not going to happen at all. One number for both would either abandon live
// work early or hang on a dead handshake.
#define IG_GTR_READY_BUDGET_POLICY_20        20u

// ---------------------------------------------------------------------------
// Wait verdicts -- why the fence was not observed to pass
// ---------------------------------------------------------------------------
//
// A bool is satisfied by every refusal at once (handoff34 section 1), and this
// is the family where that matters most in the whole GT stack: "the seqno did
// not pass" is the SAME bool for work still in flight and for an engine that
// will never retire it, and those two call for opposite next actions. Naming
// them apart is the entire content of this layer.
#define IG_GTR_WAIT_NOT_ATTEMPTED       0u  // caller's initialiser, never returned
#define IG_GTR_WAIT_PASSED              1u  // the seqno reached or passed the target
#define IG_GTR_WAIT_PENDING             2u  // not yet, and budget remains -- keep polling
#define IG_GTR_WAIT_TIMED_OUT           3u  // budget exhausted, seqno never passed
#define IG_GTR_WAIT_CAT_ERROR           4u  // engine reported a catastrophic error
#define IG_GTR_WAIT_LIMIT               5u

// An EQUALITY against PASSED, never a negation of a failure arm. handoff33
// section 2's reasoning: != TIMED_OUT is true for PENDING and for CAT_ERROR, so
// a negation would report an in-flight submission and a dead engine as
// completed work.
static inline bool igGtrWaitSucceeded(IGU32 verdict)
{
    return verdict == IG_GTR_WAIT_PASSED;
}

// Every value below the family's own limit has a name, and the value AT the
// limit answers the sentinel -- the pairing that forces whoever adds a sixth
// verdict to come back and extend this switch. handoff20 section 1's
// igModeVerdictName() defect is why this is written as a bounded family rather
// than as a switch with a default.
static inline const char *igGtrWaitVerdictName(IGU32 verdict)
{
    switch (verdict) {
        case IG_GTR_WAIT_NOT_ATTEMPTED: return "not-attempted";
        case IG_GTR_WAIT_PASSED:        return "passed";
        case IG_GTR_WAIT_PENDING:       return "pending";
        case IG_GTR_WAIT_TIMED_OUT:     return "timed-out";
        case IG_GTR_WAIT_CAT_ERROR:     return "cat-error";
        default:                        return "unknown";
    }
}

// ---------------------------------------------------------------------------
// Reset verdicts -- what happened when recovery was attempted
// ---------------------------------------------------------------------------
#define IG_GTR_RESET_NOT_ATTEMPTED      0u  // caller's initialiser, never returned
#define IG_GTR_RESET_READY              1u  // engine reported READY_TO_RESET
#define IG_GTR_RESET_NOT_READY          2u  // handshake budget exhausted
#define IG_GTR_RESET_BAD_ENGINE         3u  // engine base is not one this driver knows
#define IG_GTR_RESET_BAD_BUDGET         4u  // caller passed a zero budget
#define IG_GTR_RESET_LIMIT              5u

static inline bool igGtrResetSucceeded(IGU32 verdict)
{
    return verdict == IG_GTR_RESET_READY;
}

static inline const char *igGtrResetVerdictName(IGU32 verdict)
{
    switch (verdict) {
        case IG_GTR_RESET_NOT_ATTEMPTED: return "not-attempted";
        case IG_GTR_RESET_READY:         return "ready";
        case IG_GTR_RESET_NOT_READY:     return "not-ready";
        case IG_GTR_RESET_BAD_ENGINE:    return "bad-engine";
        case IG_GTR_RESET_BAD_BUDGET:    return "bad-budget";
        default:                         return "unknown";
    }
}

// ---------------------------------------------------------------------------
// Register offset composition
// ---------------------------------------------------------------------------
//
// The engine base is VALIDATED rather than trusted. An unrecognised base
// composes a plausible absolute offset into whatever block happens to live
// there, and this project has already been burned once by exactly that shape --
// the NVIDIA side's per-engine translators exist because the RISC-V block sits
// one page above the Falcon block, so a wrong base reads and writes real
// hardware silently rather than faulting (see CLAUDE.md, "Address translation
// is per-engine on purpose").
//
// The four bases are the ones IntelGtCmd.hpp already owns, composed from those
// constants rather than respelled -- handoff37 section 2a. A wrong name is a
// compile error; a wrong literal is a silent write to the wrong engine.
static inline bool igGtrEngineBaseKnown(IGU32 engineBase)
{
    return engineBase == IG_GT_RENDER_RING_BASE_I915_0x02000
           || engineBase == IG_GT_BLT_RING_BASE_I915_0x22000
           || engineBase == IG_GT_BSD_RING_BASE_I915_0x1C0000
           || engineBase == IG_GT_VEBOX_RING_BASE_I915_0x1C8000;
}

// Returns the absolute MMIO offset of RING_RESET_CTL for an engine, or
// IG_GT_BASE_INVALID for a base this driver does not recognise. The sentinel is
// the one IntelGtCmd.hpp already owns and igGtRingReg() already answers with,
// rather than a second spelling of the same idea -- two sentinels for one
// refusal drift apart, and a caller checking the wrong one treats a refusal as
// an address. Refusing rather than composing is the same direction every
// accessor in this tree takes: a refused offset is loud, and a plausible wrong
// one scribbles.
static inline IGU32 igGtrResetCtlOffset(IGU32 engineBase)
{
    if (!igGtrEngineBaseKnown(engineBase)) {
        return IG_GT_BASE_INVALID;
    }
    return engineBase + IG_GTR_RESET_CTL_OFFSET_I915_0xD0;
}

static inline IGU32 igGtrMiModeOffset(IGU32 engineBase)
{
    if (!igGtrEngineBaseKnown(engineBase)) {
        return IG_GT_BASE_INVALID;
    }
    return engineBase + IG_GTR_MI_MODE_OFFSET_I915_0x9C;
}

// ---------------------------------------------------------------------------
// Register value composition
// ---------------------------------------------------------------------------
//
// The value a reset request would carry, and the value that would stop the ring.
// Composed from the cited bit constants, never spelled -- a hand-written 0x1
// here reads as "request reset" and would still be 0x1 if the bit moved.
static inline IGU32 igGtrResetRequestValue(void)
{
    return IG_GTR_RESET_REQUEST_I915_BIT0;
}

static inline IGU32 igGtrStopRingValue(void)
{
    return IG_GTR_STOP_RING_I915_BIT8;
}

// ---------------------------------------------------------------------------
// Register readback decode
// ---------------------------------------------------------------------------
//
// A refused read answers all-ones (IG_MMIO_INVALID's convention, handoff24), and
// all-ones has every bit set -- so a naive bit test on a refused read reports
// READY_TO_RESET and CAT_ERROR simultaneously. That is the fabricated-publication
// class (handoff18 section 1d) aimed at the one decision in this layer that
// would stop the driver waiting, so the refusal is tested FIRST and separately
// rather than folded into the bit tests.
static inline bool igGtrRegisterRefused(IGU32 value)
{
    return value == 0xFFFFFFFFu;
}

// Both accessors answer false on a refused read. False is the safe direction for
// each: "not ready" keeps the driver from proceeding into a reset the hardware
// never acknowledged, and "no cat error" keeps a refused read from being
// reported as a hardware fault that did not happen.
static inline bool igGtrReportsReadyToReset(IGU32 resetCtl)
{
    if (igGtrRegisterRefused(resetCtl)) {
        return false;
    }
    return (resetCtl & IG_GTR_RESET_READY_I915_BIT1) != 0u;
}

static inline bool igGtrReportsCatError(IGU32 resetCtl)
{
    if (igGtrRegisterRefused(resetCtl)) {
        return false;
    }
    return (resetCtl & IG_GTR_RESET_CAT_ERROR_I915_BIT2) != 0u;
}

// ---------------------------------------------------------------------------
// The wait judgement
// ---------------------------------------------------------------------------
//
// This is the function the whole header exists for. Given the seqno the fence
// layer observed, the target it was composed against, how many polls have
// happened, the budget, and the engine's RESET_CTL word, it says which of the
// five states the wait is in.
//
// ORDER IS THE CONTENT, and it is not the intuitive order.
//
// CAT_ERROR is tested BEFORE the seqno, because a catastrophic error is a fact
// about the engine while a passed seqno is a fact about one submission -- and an
// engine in cat-error can have a stale seqno store in memory from work that
// completed before it died. Testing the seqno first would report that dead
// engine as a healthy completion and send the driver on to submit more work to
// it.
//
// The seqno is then tested BEFORE the budget, because work that finished on the
// last possible poll finished. Testing the budget first turns a successful
// submission into a spurious engine reset, which is the expensive direction:
// resetting a healthy engine destroys every other context on it.
static inline IGU32 igGtrWaitVerdict(IGU32 observedSeqno, IGU32 targetSeqno,
                                     IGU32 pollsDone, IGU32 pollBudget,
                                     IGU32 resetCtl)
{
    if (igGtrReportsCatError(resetCtl)) {
        return IG_GTR_WAIT_CAT_ERROR;
    }

    if (igGtfSeqnoPassed(observedSeqno, targetSeqno)) {
        return IG_GTR_WAIT_PASSED;
    }

    if (pollsDone >= pollBudget) {
        return IG_GTR_WAIT_TIMED_OUT;
    }

    return IG_GTR_WAIT_PENDING;
}

// Whether a verdict means the driver should recover the engine. An EQUALITY set
// rather than !igGtrWaitSucceeded(), because that negation is TRUE for PENDING
// -- and resetting an engine with work legitimately still in flight is the one
// action this layer exists to prevent.
static inline bool igGtrWaitDemandsRecovery(IGU32 verdict)
{
    return verdict == IG_GTR_WAIT_TIMED_OUT
           || verdict == IG_GTR_WAIT_CAT_ERROR;
}

// ---------------------------------------------------------------------------
// The reset handshake judgement
// ---------------------------------------------------------------------------
//
// A zero budget is REFUSED rather than treated as "already exhausted". Those
// two readings differ: a zero budget is a bug in the caller, and reporting it
// as NOT_READY would blame the hardware for a driver defect -- handoff22
// section 1's ordering argument, where the bug somebody can go and fix must win
// over the fact about the machine.
//
// The engine check runs FIRST for the same reason one level up: an unrecognised
// base means every offset this call would have used was wrong, so nothing read
// through it says anything about readiness.
static inline IGU32 igGtrResetVerdict(IGU32 engineBase, IGU32 resetCtl,
                                      IGU32 pollsDone, IGU32 readyBudget)
{
    if (!igGtrEngineBaseKnown(engineBase)) {
        return IG_GTR_RESET_BAD_ENGINE;
    }

    if (readyBudget == 0u) {
        return IG_GTR_RESET_BAD_BUDGET;
    }

    if (igGtrReportsReadyToReset(resetCtl)) {
        return IG_GTR_RESET_READY;
    }

    if (pollsDone >= readyBudget) {
        return IG_GTR_RESET_NOT_READY;
    }

    // Budget remains and the handshake has not landed. NOT_READY is the honest
    // answer for a caller that has not finished polling -- there is deliberately
    // no PENDING arm here, because unlike the wait above, a reset handshake that
    // has not completed is never a state the driver proceeds from.
    return IG_GTR_RESET_NOT_READY;
}

// ---------------------------------------------------------------------------
// BCS0 recovery executor. The callbacks are the I/O boundary: the same bounded
// sequence runs with simulated registers in the host suite and with MMIO in
// IntelGtBringup. It resets only an exclusively owned, submission-disabled
// BCS0. A successful reset aborts the failed job; it does not complete or replay
// it. STOP_RING and prefetch-disable remain asserted for teardown.
//
// Linux v6.12 reference sequence:
//   intel_execlists_submission.c:2968-3005 disables submission, stops CS and
//     drains pending MI_FORCE_WAKE requests before reset.
//   intel_reset.c:1679-1690 enables Wa_22011802037 on Tiger Lake (12.0).
//   intel_engine_cs.c:1634-1651 stops CS and disables prefetch; :1701-1767
//     selects MSG_IDLE_BCS and waits for the masked pending power domains.
//   intel_reset.c:563-609 requests READY_TO_RESET and cancels that request;
//     :269-318 repeats the domain reset twice, polls for clear, settles 50 us.
//   intel_engine_cs.c:403 assigns GEN11_GRDOM_BLT to BCS0. No FULL mask,
//     forced reset on timeout, or CAT_ERROR handshake bypass is used here.
//   intel_execlists_submission.c:2807-2846 resets the CSB pointers, and
//     :2931-2950 restores the HWS. The callback rebuilds only this queue.
// ---------------------------------------------------------------------------
#define IG_GTR_RING_MODE_OFFSET_I915_0x29C       0x29Cu // intel_engine_regs.h:192 RING_MODE_GEN7
#define IG_GTR_HWS_OFFSET_I915_0x80              0x80u // intel_engine_regs.h:66 RING_HWS_PGA
#define IG_GTR_PREFETCH_DISABLE_I915_BIT10      (1u << 10) // intel_engine_regs.h:199 GEN12_GFX_PREFETCH_DISABLE
#define IG_GTR_GDRST_I915_0x941C                0x941Cu // intel_gt_regs.h:661 GEN6_GDRST
#define IG_GTR_BCS_DOMAIN_I915_BIT2             (1u << 2) // intel_gt_regs.h:698 GEN11_GRDOM_BLT
#define IG_GTR_MSG_IDLE_BCS_I915_0x800C          0x800Cu // intel_gt_regs.h:890 MSG_IDLE_BCS
#define IG_GTR_PENDING_FW_MASK_I915_0x3E00       0x3E00u // intel_gt_regs.h:901 MSG_IDLE_FW_MASK
#define IG_GTR_PENDING_FW_SHIFT_I915_9          9u // intel_gt_regs.h:902 MSG_IDLE_FW_SHIFT
#define IG_GTR_PWRGT_STATUS_I915_0xA2A0         0xA2A0u // intel_gt_regs.h:913 GEN9_PWRGT_DOMAIN_STATUS
#define IG_GTR_READY_TIMEOUT_US_I915_700        700u // intel_reset.c:594 __intel_wait_for_register_fw timeout
#define IG_GTR_DOMAIN_TIMEOUT_US_I915_2000      2000u // intel_reset.c:304 __intel_wait_for_register_fw timeout
#define IG_GTR_FW_TIMEOUT_US_I915_5000          5000u // intel_engine_cs.c:1744 __intel_wait_for_register_fw timeout
#define IG_GTR_DOMAIN_PASSES_I915_2             2u // intel_reset.c:291 pre-12.70 reset loops
#define IG_GTR_SETTLE_US_I915_50                50u // intel_reset.c:316 udelay
#define IG_GTR_FW_DELAY_US_I915_1               1u // intel_engine_cs.c:1739 udelay
#define IG_GTR_POLL_US_POLICY_10                10u
#define IG_GTR_STOP_POLL_US_POLICY_1000          1000u
#define IG_GTR_STOP_TIMEOUT_US_POLICY_100000    100000u

#define IG_GTR_RECOVERY_NOT_ATTEMPTED           0u
#define IG_GTR_RECOVERY_OK                      1u
#define IG_GTR_RECOVERY_BAD_IO                  2u
#define IG_GTR_RECOVERY_NOT_OWNED               3u
#define IG_GTR_RECOVERY_RESET_BUSY              4u
#define IG_GTR_RECOVERY_WRITE_FAILED            5u
#define IG_GTR_RECOVERY_DEVICE_GONE             6u
#define IG_GTR_RECOVERY_TIMEOUT                 7u
#define IG_GTR_RECOVERY_CAT_ERROR               8u
#define IG_GTR_RECOVERY_READBACK                9u
#define IG_GTR_RECOVERY_REINIT_FAILED          10u
#define IG_GTR_RECOVERY_POSTCHECK_FAILED       11u
#define IG_GTR_RECOVERY_LIMIT                 12u

#define IG_GTR_PHASE_PREFLIGHT                  0u
#define IG_GTR_PHASE_STOP                       1u
#define IG_GTR_PHASE_PENDING_FW                 2u
#define IG_GTR_PHASE_READY                      3u
#define IG_GTR_PHASE_DOMAIN                     4u
#define IG_GTR_PHASE_CANCEL                     5u
#define IG_GTR_PHASE_RESTOP                     6u
#define IG_GTR_PHASE_REINIT                     7u
#define IG_GTR_PHASE_POSTCHECK                  8u
#define IG_GTR_PHASE_DONE                       9u

struct IGGtBcsResetIo {
    void *context;
    IGU32 (*read32)(void *, IGU32);
    bool (*write32)(void *, IGU32, IGU32);
    void (*delayUs)(void *, IGU32);
    bool (*reinitializeQueue)(void *);
};

struct IGGtBcsResetResult {
    IGU32 verdict;
    IGU32 phase;
    IGU32 offset;
    IGU32 value;
    IGU32 domainPasses;
    IGU32 pendingFwMask;
    bool requestTouched;
    bool requestCancelled;
    bool queueReinitialized;
};

static inline const char *igGtrRecoveryVerdictName(IGU32 verdict)
{
    switch (verdict) {
    case IG_GTR_RECOVERY_NOT_ATTEMPTED:    return "not-attempted";
    case IG_GTR_RECOVERY_OK:               return "reset-and-stopped";
    case IG_GTR_RECOVERY_BAD_IO:           return "invalid-reset-io";
    case IG_GTR_RECOVERY_NOT_OWNED:        return "queue-not-owned-or-not-stopped";
    case IG_GTR_RECOVERY_RESET_BUSY:       return "another-reset-pending";
    case IG_GTR_RECOVERY_WRITE_FAILED:     return "reset-write-failed";
    case IG_GTR_RECOVERY_DEVICE_GONE:      return "reset-register-unreadable";
    case IG_GTR_RECOVERY_TIMEOUT:          return "reset-poll-timeout";
    case IG_GTR_RECOVERY_CAT_ERROR:        return "cat-error-bypass-unsupported";
    case IG_GTR_RECOVERY_READBACK:         return "reset-write-readback-mismatch";
    case IG_GTR_RECOVERY_REINIT_FAILED:    return "queue-reinitialization-failed";
    case IG_GTR_RECOVERY_POSTCHECK_FAILED: return "post-reset-engine-not-empty";
    default:                             return "unknown";
    }
}

static inline IGU32 igGtrBcsResetRead(const IGGtBcsResetIo &io, IGU32 offset,
                                     IGGtBcsResetResult *r)
{
    r->offset = offset;
    r->value = io.read32(io.context, offset);
    return igGtrRegisterRefused(r->value) ? IG_GTR_RECOVERY_DEVICE_GONE
                                         : IG_GTR_RECOVERY_OK;
}

static inline IGU32 igGtrBcsResetWrite(const IGGtBcsResetIo &io, IGU32 offset,
                                      IGU32 value, IGGtBcsResetResult *r)
{
    r->offset = offset;
    r->value = value;
    return io.write32(io.context, offset, value) ? IG_GTR_RECOVERY_OK
                                                : IG_GTR_RECOVERY_WRITE_FAILED;
}

// Only fixed, nonzero intervals below call this helper. Sample at the deadline
// too: an acknowledgement on the last sample still succeeds. All-ones is tested
// before the mask, including on a wait for a set bit.
static inline IGU32 igGtrBcsResetWait(const IGGtBcsResetIo &io, IGU32 offset,
                                     IGU32 mask, IGU32 wanted, IGU32 timeoutUs,
                                     IGU32 intervalUs, IGU32 forbiddenMask,
                                     IGU32 forbiddenVerdict, IGGtBcsResetResult *r)
{
    if (!intervalUs) return IG_GTR_RECOVERY_BAD_IO;
    IGU32 elapsed = 0u;
    for (;;) {
        IGU32 v = igGtrBcsResetRead(io, offset, r);
        if (v != IG_GTR_RECOVERY_OK) return v;
        if (r->value & forbiddenMask) return forbiddenVerdict;
        if ((r->value & mask) == wanted) return IG_GTR_RECOVERY_OK;
        if (elapsed == timeoutUs) return IG_GTR_RECOVERY_TIMEOUT;
        IGU32 step = timeoutUs - elapsed;
        if (step > intervalUs) step = intervalUs;
        io.delayUs(io.context, step);
        elapsed += step;
    }
}

static inline IGU32 igGtrBcsStopForReset(const IGGtBcsResetIo &io,
                                        IGGtBcsResetResult *r)
{
    const IGU32 base = IG_GT_BLT_RING_BASE_I915_0x22000;
    IGU32 v = igGtrBcsResetWrite(io, base + IG_GTR_MI_MODE_OFFSET_I915_0x9C,
                                 igGtLrcMaskedEnable(IG_GTR_STOP_RING_I915_BIT8), r);
    if (v != IG_GTR_RECOVERY_OK) return v;
    v = igGtrBcsResetWrite(io, base + IG_GTR_RING_MODE_OFFSET_I915_0x29C,
                           igGtLrcMaskedEnable(IG_GTR_PREFETCH_DISABLE_I915_BIT10), r);
    if (v != IG_GTR_RECOVERY_OK) return v;
    v = igGtrBcsResetRead(io, base + IG_GTR_RING_MODE_OFFSET_I915_0x29C, r);
    if (v != IG_GTR_RECOVERY_OK) return v;
    if (!(r->value & IG_GTR_PREFETCH_DISABLE_I915_BIT10)) return IG_GTR_RECOVERY_READBACK;
    const IGU32 stopped = IG_GTR_STOP_RING_I915_BIT8 | IG_GTTD_MODE_IDLE_BIT_I915_0x200;
    return igGtrBcsResetWait(io, base + IG_GTR_MI_MODE_OFFSET_I915_0x9C,
                             stopped, stopped, IG_GTR_STOP_TIMEOUT_US_POLICY_100000,
                             IG_GTR_STOP_POLL_US_POLICY_1000, 0u, 0u, r);
}

// Read both halves of MSG_IDLE's pending+enable pair (intel_engine_cs.c:1731).
static inline IGU32 igGtrBcsPendingFwMask(IGU32 sample)
{
    if (igGtrRegisterRefused(sample)) return 0xFFFFFFFFu;
    return (sample & (sample >> 16) & IG_GTR_PENDING_FW_MASK_I915_0x3E00) >>
           IG_GTR_PENDING_FW_SHIFT_I915_9;
}

static inline IGU32 igGtrBcsResetDomains(const IGGtBcsResetIo &io,
                                        IGGtBcsResetResult *r)
{
    IGU32 v = igGtrBcsResetRead(io, IG_GTR_GDRST_I915_0x941C, r);
    if (v != IG_GTR_RECOVERY_OK) return v;
    if (r->value) return IG_GTR_RECOVERY_RESET_BUSY;

    r->phase = IG_GTR_PHASE_STOP;
    v = igGtrBcsStopForReset(io, r);
    if (v != IG_GTR_RECOVERY_OK) return v;

    r->phase = IG_GTR_PHASE_PENDING_FW;
    v = igGtrBcsResetRead(io, IG_GTR_MSG_IDLE_BCS_I915_0x800C, r);
    if (v != IG_GTR_RECOVERY_OK) return v;
    r->pendingFwMask = igGtrBcsPendingFwMask(r->value);
    if (r->pendingFwMask) {
        io.delayUs(io.context, IG_GTR_FW_DELAY_US_I915_1);
        v = igGtrBcsResetWait(io, IG_GTR_PWRGT_STATUS_I915_0xA2A0,
                              r->pendingFwMask, r->pendingFwMask,
                              IG_GTR_FW_TIMEOUT_US_I915_5000, IG_GTR_POLL_US_POLICY_10,
                              0u, 0u, r);
        io.delayUs(io.context, IG_GTR_FW_DELAY_US_I915_1);
        if (v != IG_GTR_RECOVERY_OK) return v;
    }

    r->phase = IG_GTR_PHASE_READY;
    const IGU32 ctl = igGtrResetCtlOffset(IG_GT_BLT_RING_BASE_I915_0x22000);
    v = igGtrBcsResetRead(io, ctl, r);
    if (v != IG_GTR_RECOVERY_OK) return v;
    if (igGtrReportsCatError(r->value)) return IG_GTR_RECOVERY_CAT_ERROR;
    r->requestTouched = true; // cancellation is owed even if the request fails
    if (!igGtrReportsReadyToReset(r->value)) {
        v = igGtrBcsResetWrite(io, ctl, igGtLrcMaskedEnable(IG_GTR_RESET_REQUEST_I915_BIT0), r);
        if (v != IG_GTR_RECOVERY_OK) return v;
        v = igGtrBcsResetWait(io, ctl, IG_GTR_RESET_READY_I915_BIT1,
                              IG_GTR_RESET_READY_I915_BIT1, IG_GTR_READY_TIMEOUT_US_I915_700,
                              IG_GTR_POLL_US_POLICY_10, IG_GTR_RESET_CAT_ERROR_I915_BIT2,
                              IG_GTR_RECOVERY_CAT_ERROR, r);
        if (v != IG_GTR_RECOVERY_OK) return v;
    }

    r->phase = IG_GTR_PHASE_DOMAIN;
    for (IGU32 pass = 0u; pass < IG_GTR_DOMAIN_PASSES_I915_2; ++pass) {
        v = igGtrBcsResetRead(io, IG_GTR_GDRST_I915_0x941C, r);
        if (v != IG_GTR_RECOVERY_OK || r->value) {
            if (v == IG_GTR_RECOVERY_OK) v = IG_GTR_RECOVERY_RESET_BUSY;
            break;
        }
        v = igGtrBcsResetWrite(io, IG_GTR_GDRST_I915_0x941C, IG_GTR_BCS_DOMAIN_I915_BIT2, r);
        if (v != IG_GTR_RECOVERY_OK) break;
        v = igGtrBcsResetWait(io, IG_GTR_GDRST_I915_0x941C, IG_GTR_BCS_DOMAIN_I915_BIT2,
                              0u, IG_GTR_DOMAIN_TIMEOUT_US_I915_2000, IG_GTR_POLL_US_POLICY_10,
                              ~IG_GTR_BCS_DOMAIN_I915_BIT2, IG_GTR_RECOVERY_RESET_BUSY, r);
        if (v != IG_GTR_RECOVERY_OK) break;
        ++r->domainPasses;
    }
    io.delayUs(io.context, IG_GTR_SETTLE_US_I915_50);
    return v;
}

static inline IGU32 igGtrRecoverBcs0(const IGGtBcsResetIo *io, bool engineOwned,
                                    bool submissionDisabled, IGU32 hwsGgtt,
                                    IGGtBcsResetResult *out)
{
    if (!out) return IG_GTR_RECOVERY_BAD_IO;
    *out = IGGtBcsResetResult{};
    if (!io || !io->context || !io->read32 || !io->write32 || !io->delayUs ||
        !io->reinitializeQueue || !hwsGgtt || !igGtIsPageAligned(hwsGgtt))
        return out->verdict = IG_GTR_RECOVERY_BAD_IO;
    if (!engineOwned || !submissionDisabled) return out->verdict = IG_GTR_RECOVERY_NOT_OWNED;

    out->verdict = igGtrBcsResetDomains(*io, out);
    if (out->requestTouched) {
        // Always cancel our request. Preserve the original failure location if
        // cancellation also fails, but expose whether cleanup was confirmed.
        IGGtBcsResetResult cancel = *out;
        cancel.phase = IG_GTR_PHASE_CANCEL;
        const IGU32 ctl = igGtrResetCtlOffset(IG_GT_BLT_RING_BASE_I915_0x22000);
        IGU32 v = igGtrBcsResetWrite(*io, ctl,
                                    igGtLrcMaskedDisable(IG_GTR_RESET_REQUEST_I915_BIT0), &cancel);
        if (v == IG_GTR_RECOVERY_OK) v = igGtrBcsResetRead(*io, ctl, &cancel);
        if (v == IG_GTR_RECOVERY_OK && (cancel.value & IG_GTR_RESET_REQUEST_I915_BIT0))
            v = IG_GTR_RECOVERY_READBACK;
        out->requestCancelled = v == IG_GTR_RECOVERY_OK;
        if (out->verdict == IG_GTR_RECOVERY_OK && v != IG_GTR_RECOVERY_OK) {
            *out = cancel;
            out->verdict = v;
        }
    }
    if (out->verdict != IG_GTR_RECOVERY_OK) return out->verdict;

    // Reset clears engine state. Reassert stop/prefetch-disable before editing
    // the ring or the context backing; do not open a window for old work to run.
    out->phase = IG_GTR_PHASE_RESTOP;
    out->verdict = igGtrBcsStopForReset(*io, out);
    if (out->verdict != IG_GTR_RECOVERY_OK) return out->verdict;
    out->phase = IG_GTR_PHASE_REINIT;
    if (!io->reinitializeQueue(io->context))
        return out->verdict = IG_GTR_RECOVERY_REINIT_FAILED;
    const IGU32 base = IG_GT_BLT_RING_BASE_I915_0x22000;
    IGU32 v = igGtrBcsResetWrite(*io, base + IG_GTR_HWS_OFFSET_I915_0x80, hwsGgtt, out);
    if (v != IG_GTR_RECOVERY_OK) return out->verdict = v;
    v = igGtrBcsResetRead(*io, base + IG_GTR_HWS_OFFSET_I915_0x80, out);
    if (v != IG_GTR_RECOVERY_OK) return out->verdict = v;
    if (out->value != hwsGgtt) return out->verdict = IG_GTR_RECOVERY_READBACK;
    // reset_csb_pointers() posts the seed twice (:2818-2820, :2842-2844).
    // With the engine stopped and no new descriptor, both pointers must stay
    // at the last entry. MMIO CSB contents are read-only and are not poisoned.
    const IGU32 csb = base + IG_GTCSB_CONTEXT_STATUS_PTR_I915_0x3A0;
    const IGU32 seed = igGtCsbResetPointerWord();
    const IGU32 fields = IG_GTCSB_PTR_MASK_I915_0xF |
        (IG_GTCSB_PTR_MASK_I915_0xF << IG_GTCSB_READ_PTR_SHIFT_I915_8);
    for (IGU32 i = 0u; i < 2u; ++i) {
        v = igGtrBcsResetWrite(*io, csb, seed, out);
        if (v != IG_GTR_RECOVERY_OK) return out->verdict = v;
        v = igGtrBcsResetRead(*io, csb, out);
        if (v != IG_GTR_RECOVERY_OK) return out->verdict = v;
        if ((out->value & fields) != (seed & fields))
            return out->verdict = IG_GTR_RECOVERY_READBACK;
    }
    out->queueReinitialized = true;

    out->phase = IG_GTR_PHASE_POSTCHECK;
    IGGtTeardownIdleSample idle = {};
    idle.idleWaitOk = true;
    v = igGtrBcsResetRead(*io, base + IG_GTR_MI_MODE_OFFSET_I915_0x9C, out);
    if (v != IG_GTR_RECOVERY_OK) return out->verdict = v;
    idle.miMode = out->value;
    v = igGtrBcsResetRead(*io, base + IG_GTTD_RING_HEAD_OFFSET_I915_0x34, out);
    if (v != IG_GTR_RECOVERY_OK) return out->verdict = v;
    idle.ringHead = out->value;
    v = igGtrBcsResetRead(*io, base + IG_GTTD_RING_TAIL_OFFSET_I915_0x30, out);
    if (v != IG_GTR_RECOVERY_OK) return out->verdict = v;
    idle.ringTail = out->value;
    if (igGtTeardownIdleVerdict(&idle) != IG_GTTD_IDLE_PROVEN ||
        (idle.ringHead & IG_GTTD_HEAD_ADDR_MASK_I915_0x1FFFFC) ||
        (idle.ringTail & IG_GTTD_TAIL_ADDR_MASK_I915_0x1FFFF8))
        return out->verdict = IG_GTR_RECOVERY_POSTCHECK_FAILED;
    out->phase = IG_GTR_PHASE_DONE;
    return out->verdict;
}

// Reset the private empty-ring image only after the hardware handshake. Atomic
// refusal on malformed spans/slots. HWS and CSB MMIO reinitialization are the
// executor's responsibility; this helper neither rings the doorbell nor fences.
static inline bool igGtrResetBcsQueueImage(IGU32 *state, IGU32 stateDwords,
                                          IGU32 *ring, IGU32 ringDwords)
{
    if (!state || !ring || stateDwords < IG_GTLRC_FIRST_BLOCK_DWORDS_I915_28 ||
        ringDwords != 4096u / sizeof(IGU32)) return false;
    const IGU32 head = IG_GTLRC_RING_HEAD_VALUE_SLOT_I915_0x05;
    const IGU32 tail = IG_GTLRC_RING_TAIL_VALUE_SLOT_I915_0x07;
    const IGU32 base = IG_GT_BLT_RING_BASE_I915_0x22000;
    if (state[head - 1u] != base + IG_GTTD_RING_HEAD_OFFSET_I915_0x34 ||
        state[tail - 1u] != base + IG_GTTD_RING_TAIL_OFFSET_I915_0x30) return false;
    for (IGU32 i = 0u; i < ringDwords; ++i) ring[i] = 0u;
    state[head] = state[tail] = 0u;
    state[IG_GTLRC_CONTEXT_CONTROL_VALUE_SLOT_I915_0x03] = igGtLrcContextControl(true);
    return true;
}

#endif // IntelGtReset_hpp
