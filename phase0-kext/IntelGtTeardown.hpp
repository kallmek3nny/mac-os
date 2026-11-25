// SPDX-License-Identifier: MIT
//
//  IntelGtTeardown.hpp
//  Pure release/quarantine and sleep policy for the opt-in Tiger Lake BCS0
//  bring-up (IntelGtBringup.cpp), t-5110bd (INTEL-PM): may the engine and the
//  DMA it may reference be released, in which order, and may the system sleep.
//
//  WHY THIS HEADER EXISTS
//  ----------------------
//  INTEL-GT-BRINGUP.md:41: after the first submission DMA, forcewake and the
//  service stay retained until reboot, and sleep/wake or unload is unsafe.
//  submitBatch() marks the service quarantined at its first submission and
//  cleanup() then releases nothing. That is safe but permanent. This header
//  states the one condition under which a submitted engine may be released and
//  refuses everything else.
//
//  WHAT THIS HEADER DOES AND DOES NOT DO
//  -------------------------------------
//  Constants, verdicts and step orders only. No MMIO, no IOKit types, no call
//  sites: the shell samples the registers, passes the values in and walks the
//  step lists. Its one includer is IntelGtBringup.cpp. IntelGtProbe.cpp and
//  its write bans are untouched. Citations are "file:line" or
//  "file:first-last" in the vendored Linux v6.12 sources under reference/i915/.
//
//  THE VENDORED SEQUENCE
//  ---------------------
//  Stop: __intel_engine_stop_cs() (intel_engine_cs.c:1626-1653)
//    1. RING_MI_MODE <- _MASKED_BIT_ENABLE(STOP_RING)              :1634
//    2. Wa_22011802037 prefetch disable, ahead of a reset          :1636-1642
//    3. wait until RING_MI_MODE reports MODE_IDLE                  :1644-1648
//    4. one final posting read of RING_MI_MODE                     :1650-1651
//  intel_engine_stop_cs() (:1655-1692) gives step 3 the stop_timeout_ms
//  budget, 100 ms by default (:1668-1669), and on a timeout still succeeds
//  when RING_HEAD and RING_TAIL agree (:1681-1688).
//  intel_engine_cancel_stop_cs() clears STOP_RING again (:1694-1699).
//  Idle: the ring test at intel_engine_cs.c:1852-1860 -- masked RING_HEAD
//  equals masked RING_TAIL (:1853-1855) and MODE_IDLE is set (:1858-1860).
//  intel_engine_is_idle() is defined at :1895.
//  Park: execlists_park() (intel_execlists_submission.c:3271-3278) cancels
//  two software timers and resets a priority hint. No MMIO; nothing to port.
//  Interrupts: gen8_logical_ring_disable_irq() (:3266-3269) stores
//  ~irq_keep_mask into RING_IMR. Stages 1-4 never write RING_IMR (the GT-2
//  rows of IntelGtRegSemantics.hpp have no writer), so nothing to restore.
//  Release: execlists_release() (:3387-3395) runs execlists_shutdown()
//  (:3379-3385; :3383-3384 are timer and tasklet teardown), then
//  intel_engine_cleanup_common() (intel_engine_cs.c:1541) and
//  lrc_fini_wa_ctx().
//
//  STRICTER THAN i915, deliberately
//  --------------------------------
//  - i915 accepts a STOP_RING timeout with HEAD == TAIL (:1681-1688) because
//    its caller goes on to reset the engine. Release here needs BOTH MODE_IDLE
//    and an empty ring, as in :1852-1860, even following a proven BCS0 reset.
//    A timed-out wait is a quarantine.
//  - The STOP_RING bit must read back set. RING_MI_MODE is a MASKED /
//    MASKED_FIELD row of IntelGtRegSemantics.hpp, so bit 8 is the legitimate
//    proof the request landed; MODE_IDLE is that row's hwOwnedMask and is
//    judged on its own.
//  - An all-ones read (device gone, BAR not decoding) would pass both bit
//    tests, so any all-ones sample is refused first.
//  - Software must agree: either the last submission retired through the CSB
//    without a hang, or IntelGtReset.hpp proved reset and queue quiescence.
//    The second case aborts the job; it does not claim a CSB retirement.
//  - A failed idle verdict leaves STOP_RING requested. That bit halts the CS
//    (:1636-1638); clearing it would let a non-idle engine continue.
//
//  Reset-only prefetch disable and pending MI_FORCE_WAKE handling live in
//  IntelGtReset.hpp. This release path still independently proves idle.
//
//  REGISTER WRITES
//  ---------------
//  One, already a row of the t-4f24b2 table: RING_MI_MODE (MASKED,
//  MASKED_FIELD, hwOwnedMask MODE_IDLE). RING_HEAD and RING_TAIL are only
//  read. No display register is touched.
//
#ifndef IntelGtTeardown_hpp
#define IntelGtTeardown_hpp

// Dependency-free: IGU32 is the only shared name this header needs, so it is
// declared here instead of including IntelGtCmd.hpp. IntelGtCmd.hpp and
// IntelDisplay.hpp declare the same typedef with the identical underlying
// type, so including either of them alongside this header is a legal C++
// redeclaration (see IntelGtCmd.hpp:63).
typedef unsigned int IGU32;

// BCS0-relative offsets; the shell adds the engine base (i915_reg.h:311).
#define IG_GTTD_RING_TAIL_OFFSET_I915_0x30        0x30u       // intel_engine_regs.h:12
#define IG_GTTD_TAIL_ADDR_MASK_I915_0x1FFFF8      0x001FFFF8u // intel_engine_regs.h:13
#define IG_GTTD_RING_HEAD_OFFSET_I915_0x34        0x34u       // intel_engine_regs.h:14
#define IG_GTTD_HEAD_ADDR_MASK_I915_0x1FFFFC      0x001FFFFCu // intel_engine_regs.h:17
#define IG_GTTD_RING_MI_MODE_OFFSET_I915_0x9C     0x9Cu       // intel_engine_regs.h:73
#define IG_GTTD_MODE_IDLE_BIT_I915_0x200          0x200u      // intel_engine_regs.h:77
#define IG_GTTD_STOP_RING_BIT_I915_0x100          0x100u      // intel_engine_regs.h:78
#define IG_GTTD_MASK_SHIFT_I915_16                16u         // i915_reg_defs.h:194
#define IG_GTTD_ALL_ONES_READ                     0xFFFFFFFFu
// 100 polls of 1 ms: the 100 ms default stop budget (intel_engine_cs.c:1668-1669).
#define IG_GTTD_IDLE_POLLS_POLICY_100             100u

// What the shell knows without touching hardware. A caller that cannot state a
// field truthfully must pass the value that refuses.
struct IGGtTeardownState {
    bool engineClaimed;     // claimEngine() changed BCS0 state (fEngineChanged)
    bool submitted;         // at least one EL_CTRL_LOAD was stored; cleared by
                            // the shell only after the release list has ended
    bool submissionPending; // fSubmissionPending
    bool retired;           // fRetired: the last CSB retirement was observed
    bool hangObserved;      // fence/CSB timeout or a failed doorbell store; NOT
                            // the stop() refuse-new-work latch, and not a copy
                            // mismatch after a retired submission
    bool restoreUncertain;  // a scanout or surface PPGTT restore already failed
    bool forcewakeHeld;     // fRenderWake || fGTWake
    bool dmaHeld;           // fPool or fDMA still held
    bool resetQuiesced;     // both BCS0 reset acks, queue reset and idle verified;
                            // permits teardown, never reports job completion
};

// Pre-check verdicts. Zero remains the caller's uninitialised sentinel.
#define IG_GTTD_PRE_NOT_ATTEMPTED                 0u
#define IG_GTTD_PRE_RELEASE_UNSUBMITTED           1u  // nothing ran: release directly
#define IG_GTTD_PRE_STOP_AND_SAMPLE               2u  // submitted and retired: prove idle
#define IG_GTTD_PRE_NULL_STATE                    3u
#define IG_GTTD_PRE_QUARANTINE_RESTORE            4u
#define IG_GTTD_PRE_QUARANTINE_HANG               5u
#define IG_GTTD_PRE_QUARANTINE_PENDING            6u
#define IG_GTTD_PRE_QUARANTINE_INCONSISTENT       7u
#define IG_GTTD_PRE_LIMIT                         8u

static inline IGU32 igGtTeardownPrecheck(const IGGtTeardownState *s)
{
    if (!s) return IG_GTTD_PRE_NULL_STATE;
    if (s->restoreUncertain) return IG_GTTD_PRE_QUARANTINE_RESTORE;
    if (!s->submitted) {
        // Nothing ran, so a pending, unretired or hung submission is a
        // contradiction, not a state to release from.
        if (s->submissionPending || !s->retired || s->hangObserved || s->resetQuiesced)
            return IG_GTTD_PRE_QUARANTINE_INCONSISTENT;
        return IG_GTTD_PRE_RELEASE_UNSUBMITTED;
    }
    if (!s->engineClaimed) return IG_GTTD_PRE_QUARANTINE_INCONSISTENT;
    if (s->resetQuiesced) {
        if (s->submissionPending) return IG_GTTD_PRE_QUARANTINE_INCONSISTENT;
        return IG_GTTD_PRE_STOP_AND_SAMPLE;
    }
    if (s->hangObserved) return IG_GTTD_PRE_QUARANTINE_HANG;
    if (s->submissionPending || !s->retired) return IG_GTTD_PRE_QUARANTINE_PENDING;
    return IG_GTTD_PRE_STOP_AND_SAMPLE;
}

static inline const char *igGtTeardownPreVerdictName(IGU32 verdict)
{
    switch (verdict) {
        case IG_GTTD_PRE_NOT_ATTEMPTED:           return "not attempted";
        case IG_GTTD_PRE_RELEASE_UNSUBMITTED:     return "release: never submitted";
        case IG_GTTD_PRE_STOP_AND_SAMPLE:         return "stop ring and prove idle";
        case IG_GTTD_PRE_NULL_STATE:              return "null teardown state";
        case IG_GTTD_PRE_QUARANTINE_RESTORE:      return "quarantine: PPGTT restore uncertain";
        case IG_GTTD_PRE_QUARANTINE_HANG:         return "quarantine: hang observed";
        case IG_GTTD_PRE_QUARANTINE_PENDING:      return "quarantine: submission not retired";
        case IG_GTTD_PRE_QUARANTINE_INCONSISTENT: return "quarantine: inconsistent state";
        default:                                  return "unknown teardown pre-check verdict";
    }
}

// _MASKED_BIT_ENABLE(STOP_RING): mask in bits 16..31, value in 0..15
// (i915_reg_defs.h:194), the store at intel_engine_cs.c:1634. 0x01000100.
static inline IGU32 igGtTeardownStopRingWord(void)
{
    return (IG_GTTD_STOP_RING_BIT_I915_0x100 << IG_GTTD_MASK_SHIFT_I915_16) |
           IG_GTTD_STOP_RING_BIT_I915_0x100;
}

// Samples taken by the stop phase, after the STOP_RING request.
struct IGGtTeardownIdleSample {
    bool idleWaitOk; // the bounded MODE_IDLE poll ended with the bit set
    IGU32 miMode;    // RING_MI_MODE from the posting read after that poll
    IGU32 ringHead;  // raw RING_HEAD
    IGU32 ringTail;  // raw RING_TAIL
};

#define IG_GTTD_IDLE_NOT_ATTEMPTED                0u
#define IG_GTTD_IDLE_PROVEN                       1u
#define IG_GTTD_IDLE_NULL_SAMPLE                  2u
#define IG_GTTD_IDLE_DEVICE_GONE                  3u
#define IG_GTTD_IDLE_WAIT_TIMEOUT                 4u
#define IG_GTTD_IDLE_STOP_NOT_LATCHED             5u
#define IG_GTTD_IDLE_NOT_IDLE                     6u
#define IG_GTTD_IDLE_RING_NOT_EMPTY               7u
#define IG_GTTD_IDLE_LIMIT                        8u

static inline IGU32 igGtTeardownIdleVerdict(const IGGtTeardownIdleSample *s)
{
    if (!s) return IG_GTTD_IDLE_NULL_SAMPLE;
    if (s->miMode == IG_GTTD_ALL_ONES_READ || s->ringHead == IG_GTTD_ALL_ONES_READ ||
        s->ringTail == IG_GTTD_ALL_ONES_READ)
        return IG_GTTD_IDLE_DEVICE_GONE;
    if (!s->idleWaitOk) return IG_GTTD_IDLE_WAIT_TIMEOUT;
    if (!(s->miMode & IG_GTTD_STOP_RING_BIT_I915_0x100)) return IG_GTTD_IDLE_STOP_NOT_LATCHED;
    if (!(s->miMode & IG_GTTD_MODE_IDLE_BIT_I915_0x200)) return IG_GTTD_IDLE_NOT_IDLE;
    if ((s->ringHead & IG_GTTD_HEAD_ADDR_MASK_I915_0x1FFFFC) !=
        (s->ringTail & IG_GTTD_TAIL_ADDR_MASK_I915_0x1FFFF8))
        return IG_GTTD_IDLE_RING_NOT_EMPTY;
    return IG_GTTD_IDLE_PROVEN;
}

static inline const char *igGtTeardownIdleVerdictName(IGU32 verdict)
{
    switch (verdict) {
        case IG_GTTD_IDLE_NOT_ATTEMPTED:    return "not attempted";
        case IG_GTTD_IDLE_PROVEN:           return "idle proven";
        case IG_GTTD_IDLE_NULL_SAMPLE:      return "null idle sample";
        case IG_GTTD_IDLE_DEVICE_GONE:      return "all-ones read: device gone";
        case IG_GTTD_IDLE_WAIT_TIMEOUT:     return "MODE_IDLE wait timed out";
        case IG_GTTD_IDLE_STOP_NOT_LATCHED: return "STOP_RING did not read back";
        case IG_GTTD_IDLE_NOT_IDLE:         return "MODE_IDLE clear";
        case IG_GTTD_IDLE_RING_NOT_EMPTY:   return "RING_HEAD differs from RING_TAIL";
        default:                            return "unknown teardown idle verdict";
    }
}

// The only two ways to release. Everything else is a quarantine.
static inline bool igGtTeardownMayRelease(IGU32 preVerdict, IGU32 idleVerdict)
{
    if (preVerdict == IG_GTTD_PRE_RELEASE_UNSUBMITTED) return true;
    return preVerdict == IG_GTTD_PRE_STOP_AND_SAMPLE && idleVerdict == IG_GTTD_IDLE_PROVEN;
}

#define IG_GTTD_STEP_END                          0u
// Stop phase, only after IG_GTTD_PRE_STOP_AND_SAMPLE. Its samples feed
// igGtTeardownIdleVerdict().
#define IG_GTTD_STEP_REQUEST_STOP_RING            1u  // intel_engine_cs.c:1634
#define IG_GTTD_STEP_WAIT_MODE_IDLE               2u  // intel_engine_cs.c:1644-1648
#define IG_GTTD_STEP_POSTING_READ_MI_MODE         3u  // intel_engine_cs.c:1650-1651
#define IG_GTTD_STEP_SAMPLE_HEAD_TAIL             4u  // intel_engine_cs.c:1853-1854
// Release phase, only after igGtTeardownMayRelease().
#define IG_GTTD_STEP_RESTORE_IRQ_MASKS            5u
#define IG_GTTD_STEP_RESTORE_ENGINE_REGS          6u
#define IG_GTTD_STEP_RELEASE_SCANOUT_PD           7u
#define IG_GTTD_STEP_RELEASE_SURFACE_PPGTT        8u
#define IG_GTTD_STEP_RESTORE_GGTT                 9u
#define IG_GTTD_STEP_RELEASE_DMA                 10u
#define IG_GTTD_STEP_RESTORE_PCI_COMMAND         11u
#define IG_GTTD_STEP_RELEASE_FORCEWAKE           12u
#define IG_GTTD_STEP_UNMAP_BAR                   13u
#define IG_GTTD_STEP_CLOSE_PCI                   14u
#define IG_GTTD_STEP_LIMIT                       15u

#define IG_GTTD_STOP_STEP_COUNT                   4u
#define IG_GTTD_RELEASE_STEP_COUNT               10u

static inline IGU32 igGtTeardownStopStep(IGU32 index)
{
    switch (index) {
        case 0u: return IG_GTTD_STEP_REQUEST_STOP_RING;
        case 1u: return IG_GTTD_STEP_WAIT_MODE_IDLE;
        case 2u: return IG_GTTD_STEP_POSTING_READ_MI_MODE;
        case 3u: return IG_GTTD_STEP_SAMPLE_HEAD_TAIL;
        default: return IG_GTTD_STEP_END;
    }
}

// Release order. It is cleanup()'s order as of t-5110bd
// (IntelGtBringup.cpp:480-530), written down so the shell and the suite share
// one list: the interrupt masks first, then the engine registers, while
// forcewake and the BAR are held, so HWS and the CSB pointer stop naming the
// pool (restoring the saved STOP_RING bit plays the part of
// intel_engine_cancel_stop_cs(), intel_engine_cs.c:1698);
// the private PD entries while fCPU still maps the root; then the GGTT PTEs,
// the DMA and the PCI command word; forcewake after the last engine and GGTT
// store; the BAR and the PCI open last. A step whose resource is not held is a
// no-op, as in cleanup() today. A step that fails ends the walk in quarantine.
static inline IGU32 igGtTeardownReleaseStep(IGU32 index)
{
    switch (index) {
        case 0u: return IG_GTTD_STEP_RESTORE_IRQ_MASKS;
        case 1u: return IG_GTTD_STEP_RESTORE_ENGINE_REGS;
        case 2u: return IG_GTTD_STEP_RELEASE_SCANOUT_PD;
        case 3u: return IG_GTTD_STEP_RELEASE_SURFACE_PPGTT;
        case 4u: return IG_GTTD_STEP_RESTORE_GGTT;
        case 5u: return IG_GTTD_STEP_RELEASE_DMA;
        case 6u: return IG_GTTD_STEP_RESTORE_PCI_COMMAND;
        case 7u: return IG_GTTD_STEP_RELEASE_FORCEWAKE;
        case 8u: return IG_GTTD_STEP_UNMAP_BAR;
        case 9u: return IG_GTTD_STEP_CLOSE_PCI;
        default: return IG_GTTD_STEP_END;
    }
}

static inline const char *igGtTeardownStepName(IGU32 step)
{
    switch (step) {
        case IG_GTTD_STEP_END:                   return "end";
        case IG_GTTD_STEP_REQUEST_STOP_RING:     return "request STOP_RING";
        case IG_GTTD_STEP_WAIT_MODE_IDLE:        return "wait for MODE_IDLE";
        case IG_GTTD_STEP_POSTING_READ_MI_MODE:  return "posting read RING_MI_MODE";
        case IG_GTTD_STEP_SAMPLE_HEAD_TAIL:      return "sample RING_HEAD/RING_TAIL";
        case IG_GTTD_STEP_RESTORE_IRQ_MASKS:     return "restore BCS0 interrupt masks";
        case IG_GTTD_STEP_RESTORE_ENGINE_REGS:   return "restore BCS0 registers";
        case IG_GTTD_STEP_RELEASE_SCANOUT_PD:    return "release scanout PD entries";
        case IG_GTTD_STEP_RELEASE_SURFACE_PPGTT: return "release surface PPGTT leaves";
        case IG_GTTD_STEP_RESTORE_GGTT:          return "restore GGTT PTEs";
        case IG_GTTD_STEP_RELEASE_DMA:           return "release DMA";
        case IG_GTTD_STEP_RESTORE_PCI_COMMAND:   return "restore PCI command";
        case IG_GTTD_STEP_RELEASE_FORCEWAKE:     return "release forcewake";
        case IG_GTTD_STEP_UNMAP_BAR:             return "unmap BAR";
        case IG_GTTD_STEP_CLOSE_PCI:             return "close PCI";
        default:                                 return "unknown teardown step";
    }
}

// Sleep. IntelGtBringup::setPowerState() re-acquires nothing on wake: no
// forcewake, no GGTT rewrite, no BCS0 reinitialisation, and a power-down
// latches the queue off. Sleep is therefore allowed only when nothing is held.
#define IG_GTTD_SLEEP_NOT_ATTEMPTED               0u
#define IG_GTTD_SLEEP_ALLOW                       1u
#define IG_GTTD_SLEEP_REFUSE_NULL                 2u
#define IG_GTTD_SLEEP_REFUSE_QUARANTINED          3u
#define IG_GTTD_SLEEP_REFUSE_SUBMITTED            4u
#define IG_GTTD_SLEEP_REFUSE_ENGINE_OWNED         5u
#define IG_GTTD_SLEEP_REFUSE_RESOURCES            6u
#define IG_GTTD_SLEEP_LIMIT                       7u

static inline IGU32 igGtTeardownSleepVerdict(const IGGtTeardownState *s)
{
    if (!s) return IG_GTTD_SLEEP_REFUSE_NULL;
    if (s->restoreUncertain || s->hangObserved || s->resetQuiesced)
        return IG_GTTD_SLEEP_REFUSE_QUARANTINED;
    if (s->submitted || s->submissionPending || !s->retired) return IG_GTTD_SLEEP_REFUSE_SUBMITTED;
    if (s->engineClaimed) return IG_GTTD_SLEEP_REFUSE_ENGINE_OWNED;
    if (s->forcewakeHeld || s->dmaHeld) return IG_GTTD_SLEEP_REFUSE_RESOURCES;
    return IG_GTTD_SLEEP_ALLOW;
}

static inline const char *igGtTeardownSleepVerdictName(IGU32 verdict)
{
    switch (verdict) {
        case IG_GTTD_SLEEP_NOT_ATTEMPTED:       return "not attempted";
        case IG_GTTD_SLEEP_ALLOW:               return "sleep allowed: nothing held";
        case IG_GTTD_SLEEP_REFUSE_NULL:         return "refuse: null teardown state";
        case IG_GTTD_SLEEP_REFUSE_QUARANTINED:  return "refuse: quarantined until reboot";
        case IG_GTTD_SLEEP_REFUSE_SUBMITTED:    return "refuse: submitted and not released";
        case IG_GTTD_SLEEP_REFUSE_ENGINE_OWNED: return "refuse: BCS0 still claimed";
        case IG_GTTD_SLEEP_REFUSE_RESOURCES:    return "refuse: forcewake or DMA held";
        default:                                return "unknown teardown sleep verdict";
    }
}

#endif // IntelGtTeardown_hpp
