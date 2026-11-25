// SPDX-License-Identifier: MIT
// Pure Tiger Lake / Gen12 context-status-buffer decode and retirement policy.
#ifndef IntelGtCsb_hpp
#define IntelGtCsb_hpp

#include "IntelGtCmd.hpp"

// Source-backed by reference/i915/intel_lrc_reg.h and
// reference/i915/intel_execlists_submission.c (Linux v6.12 vendored in-tree).
#define IG_GTCSB_ENTRIES_I915_12                 12u
#define IG_GTCSB_PTR_MASK_I915_0xF               0xFu
#define IG_GTCSB_READ_PTR_SHIFT_I915_8            8u
#define IG_GTCSB_STATUS0_OFFSET_I915_0x370        0x370u
#define IG_GTCSB_STATUS6_OFFSET_I915_0x3C0        0x3C0u
#define IG_GTCSB_ENTRY_BYTES_I915_8               8u
#define IG_GTCSB_SPLIT_ENTRY_I915_6               6u
#define IG_GTCSB_CONTEXT_STATUS_PTR_I915_0x3A0    0x3A0u

#define IG_GTCSB_NEW_QUEUE_BIT_I915_0x1           0x1u
#define IG_GTCSB_CTX_ID_SHIFT_I915_15             15u
#define IG_GTCSB_CTX_ID_MASK_I915_0x7FF           0x7FFu
#define IG_GTCSB_IDLE_CTX_ID_I915_0x7FF           0x7FFu
#define IG_GTCSB_SWITCH_DETAIL_MASK_I915_0xF      0xFu
#define IG_GTCSB_SWITCH_DETAIL_COMPLETE_I915_0    0u
#define IG_GTCSB_SWITCH_DETAIL_PREEMPTED_I915_5   5u
#define IG_GTCSB_EXPECTED_ID_MAX_POLICY_0x7FE     0x7FEu

// Parse verdicts. Zero remains the caller's uninitialised sentinel.
#define IG_GTCSB_PARSE_NOT_ATTEMPTED              0u
#define IG_GTCSB_PARSE_OK                         1u
#define IG_GTCSB_PARSE_NULL_OUT                   2u
#define IG_GTCSB_PARSE_BAD_EXPECTED_ID            3u
#define IG_GTCSB_PARSE_UNAVAILABLE                4u
#define IG_GTCSB_PARSE_BAD_DETAIL                 5u
#define IG_GTCSB_PARSE_UNEXPECTED_TO              6u
#define IG_GTCSB_PARSE_UNEXPECTED_AWAY            7u
#define IG_GTCSB_PARSE_LIMIT                      8u

struct IGGtCsbEvent {
    IGU32 toContextId;
    IGU32 awayContextId;
    IGU32 switchDetail;
    bool newQueue;
};

static inline bool igGtCsbParseSucceeded(IGU32 verdict)
{
    return verdict == IG_GTCSB_PARSE_OK;
}

static inline const char *igGtCsbParseVerdictName(IGU32 verdict)
{
    switch (verdict) {
        case IG_GTCSB_PARSE_NOT_ATTEMPTED:   return "not attempted";
        case IG_GTCSB_PARSE_OK:              return "ok";
        case IG_GTCSB_PARSE_NULL_OUT:        return "null event output";
        case IG_GTCSB_PARSE_BAD_EXPECTED_ID: return "invalid expected context id";
        case IG_GTCSB_PARSE_UNAVAILABLE:     return "unavailable CSB entry";
        case IG_GTCSB_PARSE_BAD_DETAIL:      return "unsupported switch detail";
        case IG_GTCSB_PARSE_UNEXPECTED_TO:   return "unexpected switched-to context";
        case IG_GTCSB_PARSE_UNEXPECTED_AWAY: return "unexpected switched-away context";
        default:                             return "unknown CSB parse verdict";
    }
}

static inline bool igGtCsbExpectedContextIdOk(IGU32 contextId)
{
    // This bringup allocator uses 1..2046. Zero is deliberately not accepted so
    // an uninitialised fContextId cannot accidentally validate an event.
    return contextId >= 1u && contextId <= IG_GTCSB_EXPECTED_ID_MAX_POLICY_0x7FE;
}

static inline IGU32 igGtCsbContextId(IGU32 dword)
{
    return (dword >> IG_GTCSB_CTX_ID_SHIFT_I915_15) & IG_GTCSB_CTX_ID_MASK_I915_0x7FF;
}

static inline bool igGtCsbContextIdIsIdle(IGU32 contextId)
{
    return contextId == IG_GTCSB_IDLE_CTX_ID_I915_0x7FF;
}

static inline IGU32 igGtCsbWritePointer(IGU32 pointerWord)
{
    return pointerWord & IG_GTCSB_PTR_MASK_I915_0xF;
}

static inline bool igGtCsbWritePointerOk(IGU32 pointerWord)
{
    return igGtCsbWritePointer(pointerWord) < IG_GTCSB_ENTRIES_I915_12;
}

static inline IGU32 igGtCsbNextSlot(IGU32 slot)
{
    if (slot >= IG_GTCSB_ENTRIES_I915_12) return IG_GTCSB_ENTRIES_I915_12;
    return (slot + 1u) % IG_GTCSB_ENTRIES_I915_12;
}

// MMIO byte offset of the low dword for a Gen11+ 12-entry CSB slot, relative
// to the engine base. Entries 0..5 live at 0x370; 6..11 continue at 0x3c0.
static inline IGU32 igGtCsbSlotOffset(IGU32 slot)
{
    if (slot >= IG_GTCSB_ENTRIES_I915_12) return 0xFFFFFFFFu;
    if (slot < IG_GTCSB_SPLIT_ENTRY_I915_6) {
        return IG_GTCSB_STATUS0_OFFSET_I915_0x370 + slot * IG_GTCSB_ENTRY_BYTES_I915_8;
    }
    return IG_GTCSB_STATUS6_OFFSET_I915_0x3C0 +
           (slot - IG_GTCSB_SPLIT_ENTRY_I915_6) * IG_GTCSB_ENTRY_BYTES_I915_8;
}

// RING_CONTEXT_STATUS_PTR is a masked register. GEN11_CSB_READ_PTR_MASK is
// 0xF << 8; Intel's _MASKED_FIELD spelling places that mask in bits 16..31 and
// the chosen read pointer in bits 8..11. This exactly reproduces 0x0F000000 |
// (slot << 8) without leaving a magic word in the IOKit shell.
static inline IGU32 igGtCsbReadPointerAckWord(IGU32 slot)
{
    if (slot >= IG_GTCSB_ENTRIES_I915_12) return 0u;
    const IGU32 mask = IG_GTCSB_PTR_MASK_I915_0xF << IG_GTCSB_READ_PTR_SHIFT_I915_8;
    const IGU32 value = slot << IG_GTCSB_READ_PTR_SHIFT_I915_8;
    return (mask << 16) | value;
}

// Linux reset_csb_pointers() seeds both read and write pointers to the last
// Gen11+ entry and masks both fields with 0xFFFF in the upper half. Keeping the
// reset word here removes another raw scheduler constant from the IOKit shell.
static inline IGU32 igGtCsbResetPointerWord(void)
{
    const IGU32 reset = IG_GTCSB_ENTRIES_I915_12 - 1u;
    return 0xFFFF0000u |
           (reset << IG_GTCSB_READ_PTR_SHIFT_I915_8) |
           reset;
}

// Decode one stable Tiger Lake CSB qword. Refusals are atomic: `out` is not
// touched unless the entire event belongs to the currently submitted context
// (or to the hardware's idle context) and the switch-detail value is one of the
// TGL values documented by the vendored i915 source (0..5).
static inline IGU32 igGtCsbParseTgl(IGU32 lower,
                                    IGU32 upper,
                                    IGU32 expectedContextId,
                                    IGGtCsbEvent *out)
{
    if (out == 0) return IG_GTCSB_PARSE_NULL_OUT;
    if (!igGtCsbExpectedContextIdOk(expectedContextId)) {
        return IG_GTCSB_PARSE_BAD_EXPECTED_ID;
    }
    // An all-ones MMIO read is the IOKit shell's unavailable sentinel. Refuse
    // either half, not just the pair, so a failed high-dword read cannot look
    // like an idle context paired with a valid low dword.
    if (lower == 0xFFFFFFFFu || upper == 0xFFFFFFFFu) {
        return IG_GTCSB_PARSE_UNAVAILABLE;
    }

    const IGU32 detail = upper & IG_GTCSB_SWITCH_DETAIL_MASK_I915_0xF;
    if (detail > IG_GTCSB_SWITCH_DETAIL_PREEMPTED_I915_5) {
        return IG_GTCSB_PARSE_BAD_DETAIL;
    }

    const IGU32 toId = igGtCsbContextId(lower);
    const IGU32 awayId = igGtCsbContextId(upper);
    if (toId != expectedContextId && !igGtCsbContextIdIsIdle(toId)) {
        return IG_GTCSB_PARSE_UNEXPECTED_TO;
    }
    if (awayId != expectedContextId && !igGtCsbContextIdIsIdle(awayId)) {
        return IG_GTCSB_PARSE_UNEXPECTED_AWAY;
    }

    IGGtCsbEvent event;
    event.toContextId = toId;
    event.awayContextId = awayId;
    event.switchDetail = detail;
    event.newQueue = (lower & IG_GTCSB_NEW_QUEUE_BIT_I915_0x1) != 0u;
    *out = event;
    return IG_GTCSB_PARSE_OK;
}

// The synchronous BCS0 queue is retired only after the submitted context was
// switched AWAY, the engine switched TO idle, this was not a new-queue event,
// and the switch detail says context complete. A fence by itself is not enough
// because the context image may still be live in hardware.
static inline bool igGtCsbEventRetiresContext(const IGGtCsbEvent &event,
                                              IGU32 expectedContextId)
{
    if (!igGtCsbExpectedContextIdOk(expectedContextId)) return false;
    return event.awayContextId == expectedContextId &&
           event.toContextId == IG_GTCSB_IDLE_CTX_ID_I915_0x7FF &&
           !event.newQueue &&
           event.switchDetail == IG_GTCSB_SWITCH_DETAIL_COMPLETE_I915_0;
}

// Stale and torn CSB reads (t-13433d, TGL CSB ordering errata).
//
// i915 v6.12 csb_read() (intel_execlists_submission.c:1785-1808) treats an
// all-ones qword as "not yet written": the GPU can publish the CSB write
// pointer before the entry itself is globally observable (icl:HSDES#1806554093,
// tgl:HSDES#22011248461). wa_csb_read() (:1752, called at :1801) then waits a
// BOUNDED 10 us for the entry to land (tgl,dg1:HSDES#22011327657); it never
// spins. This shell reads the entry over MMIO, where all-ones is also the
// failed-read sentinel, and a pair whose re-read differs is torn. Note that an
// all-ones low dword decodes as the idle context id 0x7FF, so it must be
// refused before any field decode. Both cases retry the SAME slot (never
// skipped, never interpreted) at most IG_GTCSB_STALE_RETRY_LIMIT_POLICY_10
// times; the next stale read is a fault. The limit is policy, not an i915
// value: each retry costs one sleepForInterrupt() step (<= 1 ms), so the worst
// case is about 10 ms per slot, well inside the 1000-step retirement bound.
#define IG_GTCSB_STALE_RETRY_LIMIT_POLICY_10      10u

// Read actions. Zero remains the caller's uninitialised sentinel.
#define IG_GTCSB_READ_NOT_ATTEMPTED               0u
#define IG_GTCSB_READ_CONSUME                     1u
#define IG_GTCSB_READ_RETRY                       2u
#define IG_GTCSB_READ_FAULT_STALE                 3u
#define IG_GTCSB_READ_FAULT_NULL_COUNTER          4u
#define IG_GTCSB_READ_LIMIT                       5u

static inline const char *igGtCsbReadActionName(IGU32 action)
{
    switch (action) {
        case IG_GTCSB_READ_NOT_ATTEMPTED:      return "not attempted";
        case IG_GTCSB_READ_CONSUME:            return "consume";
        case IG_GTCSB_READ_RETRY:              return "retry same slot";
        case IG_GTCSB_READ_FAULT_STALE:        return "stale entry retry limit reached";
        case IG_GTCSB_READ_FAULT_NULL_COUNTER: return "null retry counter";
        default:                               return "unknown CSB read action";
    }
}

// True when a CSB pair cannot be trusted yet: either half is all-ones (not yet
// written, or a failed MMIO read), or the re-read of either half differs.
static inline bool igGtCsbEntryStale(IGU32 lower,
                                     IGU32 upper,
                                     IGU32 lowerAgain,
                                     IGU32 upperAgain)
{
    if (lower == 0xFFFFFFFFu || upper == 0xFFFFFFFFu) return true;
    return lower != lowerAgain || upper != upperAgain;
}

// One read attempt on the slot at the current CSB head. `retries` is the
// caller-owned count of consecutive stale reads of that slot. CONSUME resets
// it to zero; RETRY increments it; at the limit the verdict is FAULT_STALE and
// the counter is left unchanged, so a caller that ignored the fault would keep
// faulting rather than start a fresh retry budget.
static inline IGU32 igGtCsbEntryReadAction(IGU32 lower,
                                           IGU32 upper,
                                           IGU32 lowerAgain,
                                           IGU32 upperAgain,
                                           IGU32 *retries)
{
    if (retries == 0) return IG_GTCSB_READ_FAULT_NULL_COUNTER;
    if (!igGtCsbEntryStale(lower, upper, lowerAgain, upperAgain)) {
        *retries = 0u;
        return IG_GTCSB_READ_CONSUME;
    }
    if (*retries >= IG_GTCSB_STALE_RETRY_LIMIT_POLICY_10) {
        return IG_GTCSB_READ_FAULT_STALE;
    }
    ++*retries;
    return IG_GTCSB_READ_RETRY;
}

// The existing bring-up wait used 1000 outer polls. A frozen tail in a
// 12-entry ring names at most 11 unconsumed entries, so the total-entry cap
// below is derived from that same maximum work, not a new hardware limit.
// Keeping an explicit local counter also bounds the inner drain independently
// of callback-provided data. A retirement on the final allowed entry wins.
#define IG_GTCSB_WAIT_POLLS_POLICY_1000          1000u
#define IG_GTCSB_WAIT_ENTRY_LIMIT_POLICY        \
    (IG_GTCSB_WAIT_POLLS_POLICY_1000 * (IG_GTCSB_ENTRIES_I915_12 - 1u))

#define IG_GTCSB_WAIT_NOT_ATTEMPTED              0u
#define IG_GTCSB_WAIT_RETIRED                    1u
#define IG_GTCSB_WAIT_BAD_IO                     2u
#define IG_GTCSB_WAIT_BAD_CONTEXT                3u
#define IG_GTCSB_WAIT_BAD_HEAD                   4u
#define IG_GTCSB_WAIT_POINTER_UNAVAILABLE        5u
#define IG_GTCSB_WAIT_BAD_TAIL                   6u
#define IG_GTCSB_WAIT_STALE                      7u
#define IG_GTCSB_WAIT_PARSE_FAILED               8u
#define IG_GTCSB_WAIT_ACK_FAILED                 9u
#define IG_GTCSB_WAIT_ENTRY_LIMIT                10u
#define IG_GTCSB_WAIT_TIMEOUT                    11u
#define IG_GTCSB_WAIT_LIMIT                      12u

struct IGGtCsbWaitIo {
    void *context;
    // Ordered MMIO reads: the Linux pointer-before-entry ordering uses rmb()
    // (intel_execlists_submission.c:1875). Bringup's read32 supplies a barrier.
    IGU32 (*read32)(void *, IGU32);
    bool (*ack)(void *, IGU32, IGU32);
    void (*sleep)(void *);
};

struct IGGtCsbWaitResult {
    IGU32 verdict;
    IGU32 head;             // last ACCEPTED ACK, not the candidate slot
    IGU32 consumed;         // entries whose ACK was accepted
    IGU32 polls;
    IGU32 pointerWord;
    IGU32 slot;             // candidate, or ENTRIES if none was read
    IGU32 lower;
    IGU32 upper;
    IGU32 lowerAgain;
    IGU32 upperAgain;
    IGU32 readAction;
    IGU32 staleRetries;
    IGU32 parseVerdict;
    IGU32 ackWord;
    bool ackAttempted;      // for the latest candidate only
    bool ackAccepted;
    bool retired;
};

static inline bool igGtCsbWaitSucceeded(IGU32 verdict)
{
    return verdict == IG_GTCSB_WAIT_RETIRED;
}

static inline const char *igGtCsbWaitVerdictName(IGU32 verdict)
{
    switch (verdict) {
    case IG_GTCSB_WAIT_NOT_ATTEMPTED:       return "not attempted";
    case IG_GTCSB_WAIT_RETIRED:             return "acknowledged context retirement";
    case IG_GTCSB_WAIT_BAD_IO:              return "invalid CSB callbacks or output";
    case IG_GTCSB_WAIT_BAD_CONTEXT:         return "invalid expected context id";
    case IG_GTCSB_WAIT_BAD_HEAD:            return "invalid CSB head";
    case IG_GTCSB_WAIT_POINTER_UNAVAILABLE: return "CSB pointer unavailable";
    case IG_GTCSB_WAIT_BAD_TAIL:            return "invalid CSB write pointer";
    case IG_GTCSB_WAIT_STALE:               return "CSB stale retry limit reached";
    case IG_GTCSB_WAIT_PARSE_FAILED:        return "CSB event refused";
    case IG_GTCSB_WAIT_ACK_FAILED:          return "CSB acknowledgement not accepted";
    case IG_GTCSB_WAIT_ENTRY_LIMIT:         return "CSB consumed-entry limit reached";
    case IG_GTCSB_WAIT_TIMEOUT:             return "CSB retirement poll limit reached";
    default:                               return "unknown CSB wait verdict";
    }
}

// BCS0's synchronous wait, with one frozen tail per outer poll and natural
// modulo wrap as in process_csb() (intel_execlists_submission.c:1817-2047).
// Read four entry dwords exactly once in low/high/low/high order, then use the
// existing read-action helper and sole TGL parser. Stale entries yield to the
// caller's sleepForInterrupt step without ACK or head movement.
//
// Committing only after an accepted ACK is this driver's ownership policy.
// A failed ACK may have issued a store, but proves neither consumption nor
// retirement. The caller retains fault/reset ownership on every failure.
// Local head/counters, rather than callback-visible diagnostics, drive bounds.
static inline IGU32 igGtCsbWaitBcs0(const IGGtCsbWaitIo *io,
                                    IGU32 expectedContextId, IGU32 initialHead,
                                    IGGtCsbWaitResult *out)
{
    if (!out) return IG_GTCSB_WAIT_BAD_IO;
    *out = IGGtCsbWaitResult{};
    out->head = initialHead;
    out->slot = IG_GTCSB_ENTRIES_I915_12;
    if (!io || !io->context || !io->read32 || !io->ack || !io->sleep)
        return out->verdict = IG_GTCSB_WAIT_BAD_IO;
    if (!igGtCsbExpectedContextIdOk(expectedContextId))
        return out->verdict = IG_GTCSB_WAIT_BAD_CONTEXT;
    if (initialHead >= IG_GTCSB_ENTRIES_I915_12)
        return out->verdict = IG_GTCSB_WAIT_BAD_HEAD;

    const IGGtCsbWaitIo ops = *io;
    const IGU32 base = IG_GT_BLT_RING_BASE_I915_0x22000;
    const IGU32 pointerOffset = base + IG_GTCSB_CONTEXT_STATUS_PTR_I915_0x3A0;
    IGU32 head = initialHead, consumed = 0u, staleRetries = 0u;
    for (IGU32 poll = 0u; poll < IG_GTCSB_WAIT_POLLS_POLICY_1000; ++poll) {
        out->polls = poll + 1u;
        const IGU32 pointer = ops.read32(ops.context, pointerOffset);
        out->pointerWord = pointer;
        if (pointer == 0xFFFFFFFFu)
            return out->verdict = IG_GTCSB_WAIT_POINTER_UNAVAILABLE;
        if (!igGtCsbWritePointerOk(pointer))
            return out->verdict = IG_GTCSB_WAIT_BAD_TAIL;
        const IGU32 tail = igGtCsbWritePointer(pointer);
        while (head != tail) {
            const IGU32 slot = igGtCsbNextSlot(head);
            const IGU32 relative = igGtCsbSlotOffset(slot);
            if (slot >= IG_GTCSB_ENTRIES_I915_12 || relative == 0xFFFFFFFFu)
                return out->verdict = IG_GTCSB_WAIT_BAD_HEAD;
            out->slot = slot;
            out->parseVerdict = IG_GTCSB_PARSE_NOT_ATTEMPTED;
            out->ackWord = 0u;
            out->ackAttempted = out->ackAccepted = false;
            const IGU32 offset = base + relative;
            const IGU32 lower = ops.read32(ops.context, offset);
            const IGU32 upper = ops.read32(ops.context, offset + 4u);
            const IGU32 lowerAgain = ops.read32(ops.context, offset);
            const IGU32 upperAgain = ops.read32(ops.context, offset + 4u);
            out->lower = lower; out->upper = upper;
            out->lowerAgain = lowerAgain; out->upperAgain = upperAgain;
            out->readAction = igGtCsbEntryReadAction(lower, upper, lowerAgain,
                                                     upperAgain, &staleRetries);
            out->staleRetries = staleRetries;
            if (out->readAction == IG_GTCSB_READ_RETRY) break;
            if (out->readAction != IG_GTCSB_READ_CONSUME)
                return out->verdict = IG_GTCSB_WAIT_STALE;

            IGGtCsbEvent event = {};
            out->parseVerdict = igGtCsbParseTgl(lower, upper, expectedContextId, &event);
            if (!igGtCsbParseSucceeded(out->parseVerdict))
                return out->verdict = IG_GTCSB_WAIT_PARSE_FAILED;
            const IGU32 ackWord = igGtCsbReadPointerAckWord(slot);
            if (!ackWord) return out->verdict = IG_GTCSB_WAIT_BAD_HEAD;
            out->ackWord = ackWord;
            out->ackAttempted = true;
            const bool accepted = ops.ack(ops.context, pointerOffset, ackWord);
            out->ackAccepted = accepted;
            if (!accepted) return out->verdict = IG_GTCSB_WAIT_ACK_FAILED;

            // This is the only head/retirement commit point.
            head = slot;
            ++consumed;
            out->head = head;
            out->consumed = consumed;
            if (igGtCsbEventRetiresContext(event, expectedContextId)) {
                out->retired = true;
                return out->verdict = IG_GTCSB_WAIT_RETIRED;
            }
            if (consumed >= IG_GTCSB_WAIT_ENTRY_LIMIT_POLICY)
                return out->verdict = IG_GTCSB_WAIT_ENTRY_LIMIT;
        }
        ops.sleep(ops.context);
    }
    return out->verdict = IG_GTCSB_WAIT_TIMEOUT;
}

#endif // IntelGtCsb_hpp
