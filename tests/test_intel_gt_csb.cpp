// Host tests for IntelGtCsb.hpp. No IOKit, MMIO or GPU required.
#include <cstdio>
#include <cstring>
#include <vector>
#include "IntelGtCsb.hpp"

static int gChecks = 0;
static int gFailures = 0;

static void check(const char *label, bool ok)
{
    ++gChecks;
    if (!ok) {
        ++gFailures;
        std::printf("  FAIL %s\n", label);
    }
}

static void checkU32(const char *label, IGU32 got, IGU32 want)
{
    ++gChecks;
    if (got != want) {
        ++gFailures;
        std::printf("  FAIL %s: got 0x%08X want 0x%08X\n",
                    label, (unsigned)got, (unsigned)want);
    }
}

static bool sameEvent(const IGGtCsbEvent &a, const IGGtCsbEvent &b)
{
    return a.toContextId == b.toContextId &&
           a.awayContextId == b.awayContextId &&
           a.switchDetail == b.switchDetail &&
           a.newQueue == b.newQueue;
}

static IGU32 idWord(IGU32 id)
{
    return (id & 0x7FFu) << 15;
}

static void testSourceBackedGeometry(void)
{
    std::printf("\n1. Gen11+ CSB geometry and pointer words\n");
    checkU32("entry count", IG_GTCSB_ENTRIES_I915_12, 12u);
    checkU32("pointer mask", IG_GTCSB_PTR_MASK_I915_0xF, 0xFu);

    checkU32("slot 0 offset", igGtCsbSlotOffset(0u), 0x370u);
    checkU32("slot 5 offset", igGtCsbSlotOffset(5u), 0x398u);
    checkU32("slot 6 offset", igGtCsbSlotOffset(6u), 0x3C0u);
    checkU32("slot 11 offset", igGtCsbSlotOffset(11u), 0x3E8u);
    checkU32("slot 12 refused", igGtCsbSlotOffset(12u), 0xFFFFFFFFu);

    checkU32("next slot 0", igGtCsbNextSlot(0u), 1u);
    checkU32("next slot wraps 11 to 0", igGtCsbNextSlot(11u), 0u);
    checkU32("bad next slot sentinel", igGtCsbNextSlot(12u), 12u);

    checkU32("write pointer low nibble", igGtCsbWritePointer(0xABCDEF0Bu), 11u);
    check("write pointer 11 accepted", igGtCsbWritePointerOk(0x0000000Bu));
    check("write pointer 12 refused", !igGtCsbWritePointerOk(0x0000000Cu));
    check("write pointer 15 refused", !igGtCsbWritePointerOk(0xFFFFFFFFu));

    checkU32("ACK slot 0", igGtCsbReadPointerAckWord(0u), 0x0F000000u);
    checkU32("ACK slot 11", igGtCsbReadPointerAckWord(11u), 0x0F000B00u);
    checkU32("ACK invalid slot refuses", igGtCsbReadPointerAckWord(12u), 0u);
    checkU32("reset pointers seed slot 11", igGtCsbResetPointerWord(), 0xFFFF0B0Bu);
}

static void testFieldDecode(void)
{
    std::printf("\n2. Tiger Lake CSB field decode\n");
    checkU32("context id shift", igGtCsbContextId(idWord(0x155u)), 0x155u);
    checkU32("idle context id", igGtCsbContextId(idWord(0x7FFu)), 0x7FFu);
    check("idle predicate", igGtCsbContextIdIsIdle(0x7FFu));
    check("non-idle predicate", !igGtCsbContextIdIsIdle(0x7FEu));
    check("expected id lower bound", igGtCsbExpectedContextIdOk(1u));
    check("expected id upper bound", igGtCsbExpectedContextIdOk(0x7FEu));
    check("expected id zero refused", !igGtCsbExpectedContextIdOk(0u));
    check("idle id cannot be expected", !igGtCsbExpectedContextIdOk(0x7FFu));
}

static void testCompletionAndNonCompletion(void)
{
    std::printf("\n3. retirement classification\n");
    const IGU32 expected = 42u;
    IGGtCsbEvent event = {0u,0u,0u,false};

    IGU32 verdict = igGtCsbParseTgl(idWord(0x7FFu), idWord(expected), expected, &event);
    checkU32("completion parses", verdict, IG_GTCSB_PARSE_OK);
    checkU32("completion to idle", event.toContextId, 0x7FFu);
    checkU32("completion away expected", event.awayContextId, expected);
    checkU32("completion detail zero", event.switchDetail, 0u);
    check("completion not new queue", !event.newQueue);
    check("completion retires", igGtCsbEventRetiresContext(event, expected));

    verdict = igGtCsbParseTgl(idWord(expected), idWord(0x7FFu), expected, &event);
    checkU32("switch-to parses", verdict, IG_GTCSB_PARSE_OK);
    check("switch-to does not retire", !igGtCsbEventRetiresContext(event, expected));

    verdict = igGtCsbParseTgl(idWord(0x7FFu) | 1u, idWord(expected), expected, &event);
    checkU32("new-queue completion-shaped entry parses", verdict, IG_GTCSB_PARSE_OK);
    check("new queue bit decoded", event.newQueue);
    check("new queue blocks retirement", !igGtCsbEventRetiresContext(event, expected));

    verdict = igGtCsbParseTgl(idWord(0x7FFu), idWord(expected) | 5u, expected, &event);
    checkU32("preempted entry parses", verdict, IG_GTCSB_PARSE_OK);
    checkU32("preempted detail", event.switchDetail, 5u);
    check("preemption does not retire", !igGtCsbEventRetiresContext(event, expected));

    verdict = igGtCsbParseTgl(idWord(expected), idWord(expected), expected, &event);
    checkU32("self-to-self parses", verdict, IG_GTCSB_PARSE_OK);
    check("self-to-self does not retire", !igGtCsbEventRetiresContext(event, expected));
}

static void testRefusalsAtomic(void)
{
    std::printf("\n4. refusal paths are atomic\n");
    const IGU32 expected = 42u;
    const IGGtCsbEvent poison = {0x11111111u,0x22222222u,0x33333333u,true};
    IGGtCsbEvent out;

    out = poison;
    checkU32("null output refused",
             igGtCsbParseTgl(0u,0u,expected,0), IG_GTCSB_PARSE_NULL_OUT);

    out = poison;
    checkU32("expected id zero refused",
             igGtCsbParseTgl(0u,0u,0u,&out), IG_GTCSB_PARSE_BAD_EXPECTED_ID);
    check("bad expected leaves output untouched", sameEvent(out,poison));

    out = poison;
    checkU32("all-ones low refused",
             igGtCsbParseTgl(0xFFFFFFFFu,idWord(expected),expected,&out),
             IG_GTCSB_PARSE_UNAVAILABLE);
    check("all-ones low leaves output untouched", sameEvent(out,poison));

    out = poison;
    checkU32("all-ones high refused",
             igGtCsbParseTgl(idWord(expected),0xFFFFFFFFu,expected,&out),
             IG_GTCSB_PARSE_UNAVAILABLE);
    check("all-ones high leaves output untouched", sameEvent(out,poison));

    out = poison;
    checkU32("reserved detail 6 refused",
             igGtCsbParseTgl(idWord(0x7FFu),idWord(expected)|6u,expected,&out),
             IG_GTCSB_PARSE_BAD_DETAIL);
    check("bad detail leaves output untouched", sameEvent(out,poison));

    out = poison;
    checkU32("foreign to-context refused",
             igGtCsbParseTgl(idWord(7u),idWord(expected),expected,&out),
             IG_GTCSB_PARSE_UNEXPECTED_TO);
    check("foreign to leaves output untouched", sameEvent(out,poison));

    out = poison;
    checkU32("foreign away-context refused",
             igGtCsbParseTgl(idWord(expected),idWord(7u),expected,&out),
             IG_GTCSB_PARSE_UNEXPECTED_AWAY);
    check("foreign away leaves output untouched", sameEvent(out,poison));
}

static void testVerdictFamily(void)
{
    std::printf("\n5. verdict family\n");
    check("only OK succeeds", igGtCsbParseSucceeded(IG_GTCSB_PARSE_OK));
    for (IGU32 v = 0u; v < IG_GTCSB_PARSE_LIMIT; ++v) {
        if (v != IG_GTCSB_PARSE_OK) {
            check("non-OK verdict refuses", !igGtCsbParseSucceeded(v));
        }
        check("every in-range verdict has a name",
              std::strcmp(igGtCsbParseVerdictName(v), "unknown CSB parse verdict") != 0);
    }
}

struct CsbReadRow {
    const char *label;
    IGU32 lower;
    IGU32 upper;
    IGU32 lowerAgain;
    IGU32 upperAgain;
    IGU32 retriesIn;
    IGU32 wantAction;
    IGU32 wantRetriesOut;
};

static void testStaleReadTable(void)
{
    std::printf("\n6. stale and torn reads retry a bounded number of times\n");
    const IGU32 expected = 42u;
    const IGU32 ones = 0xFFFFFFFFu;
    const IGU32 limit = IG_GTCSB_STALE_RETRY_LIMIT_POLICY_10;
    const IGU32 idle = idWord(0x7FFu);
    const IGU32 away = idWord(expected);
    const CsbReadRow rows[] = {
        {"valid completion consumed",     idle, away, idle, away, 0u,
         IG_GTCSB_READ_CONSUME, 0u},
        {"valid entry resets retries",    idle, away, idle, away, limit,
         IG_GTCSB_READ_CONSUME, 0u},
        {"valid switch-to consumed",      away, idle, away, idle, 0u,
         IG_GTCSB_READ_CONSUME, 0u},
        {"idle-ctx pair consumed",        idle, idle, idle, idle, 3u,
         IG_GTCSB_READ_CONSUME, 0u},
        {"all-ones pair retried",         ones, ones, ones, ones, 0u,
         IG_GTCSB_READ_RETRY, 1u},
        {"all-ones low retried",          ones, away, ones, away, 0u,
         IG_GTCSB_READ_RETRY, 1u},
        {"all-ones high retried",         idle, ones, idle, ones, 0u,
         IG_GTCSB_READ_RETRY, 1u},
        {"all-ones last retry allowed",   ones, ones, ones, ones, limit - 1u,
         IG_GTCSB_READ_RETRY, limit},
        {"all-ones at limit faults",      ones, ones, ones, ones, limit,
         IG_GTCSB_READ_FAULT_STALE, limit},
        {"torn low retried",              idle, away, idle | 1u, away, 0u,
         IG_GTCSB_READ_RETRY, 1u},
        {"torn high retried",             idle, away, idle, away | 5u, 0u,
         IG_GTCSB_READ_RETRY, 1u},
        {"all-ones re-read is torn",      idle, away, ones, ones, 0u,
         IG_GTCSB_READ_RETRY, 1u},
        {"torn at limit faults",          idle, away, idle, away | 5u, limit,
         IG_GTCSB_READ_FAULT_STALE, limit},
        {"corrupt counter faults",        ones, ones, ones, ones, ones,
         IG_GTCSB_READ_FAULT_STALE, ones},
    };
    char label[160];
    for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); ++i) {
        const CsbReadRow &r = rows[i];
        IGU32 retries = r.retriesIn;
        const IGU32 action = igGtCsbEntryReadAction(r.lower, r.upper,
                                                    r.lowerAgain, r.upperAgain,
                                                    &retries);
        std::snprintf(label, sizeof(label), "%s: action", r.label);
        checkU32(label, action, r.wantAction);
        std::snprintf(label, sizeof(label), "%s: retries", r.label);
        checkU32(label, retries, r.wantRetriesOut);
    }
    checkU32("null retry counter faults",
             igGtCsbEntryReadAction(idle, away, idle, away, 0),
             IG_GTCSB_READ_FAULT_NULL_COUNTER);
    check("stale predicate: valid pair is stable",
          !igGtCsbEntryStale(idle, away, idle, away));
    check("stale predicate: all-ones pair is stale",
          igGtCsbEntryStale(ones, ones, ones, ones));
}

struct CsbEntryRow {
    const char *label;
    IGU32 lower;
    IGU32 upper;
    IGU32 wantVerdict;
    bool wantRetires;
};

static void testEntryClassTable(void)
{
    std::printf("\n7. valid, idle-ctx and all-ones entries end to end\n");
    const IGU32 expected = 42u;
    const IGU32 ones = 0xFFFFFFFFu;
    const IGU32 idle = idWord(0x7FFu);
    const IGU32 mine = idWord(expected);
    const CsbEntryRow rows[] = {
        {"valid completion",           idle,      mine,      IG_GTCSB_PARSE_OK, true},
        {"valid switch-to",            mine,      idle,      IG_GTCSB_PARSE_OK, false},
        {"valid lite-restore",         mine | 1u, mine,      IG_GTCSB_PARSE_OK, false},
        {"idle-ctx both halves",       idle,      idle,      IG_GTCSB_PARSE_OK, false},
        {"idle-ctx new queue",         idle | 1u, idle,      IG_GTCSB_PARSE_OK, false},
        {"idle-ctx preempted",         idle,      idle | 5u, IG_GTCSB_PARSE_OK, false},
        {"all-ones not yet written",   ones,      ones,      IG_GTCSB_PARSE_UNAVAILABLE, false},
        {"all-ones low only",          ones,      mine,      IG_GTCSB_PARSE_UNAVAILABLE, false},
        {"all-ones high only",         idle,      ones,      IG_GTCSB_PARSE_UNAVAILABLE, false},
    };
    char label[160];
    for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); ++i) {
        const CsbEntryRow &r = rows[i];
        IGU32 retries = 0u;
        const IGU32 action = igGtCsbEntryReadAction(r.lower, r.upper,
                                                    r.lower, r.upper, &retries);
        const bool stable = r.lower != ones && r.upper != ones;
        std::snprintf(label, sizeof(label), "%s: read action", r.label);
        checkU32(label, action,
                 stable ? IG_GTCSB_READ_CONSUME : IG_GTCSB_READ_RETRY);

        IGGtCsbEvent event = {0u, 0u, 0u, false};
        const IGU32 verdict = igGtCsbParseTgl(r.lower, r.upper, expected, &event);
        std::snprintf(label, sizeof(label), "%s: verdict", r.label);
        checkU32(label, verdict, r.wantVerdict);
        const bool retires = igGtCsbParseSucceeded(verdict) &&
                             igGtCsbEventRetiresContext(event, expected);
        std::snprintf(label, sizeof(label), "%s: retirement", r.label);
        check(label, retires == r.wantRetires);
    }
    // Why all-ones must be refused before decode: its id field reads as idle.
    checkU32("all-ones low decodes as the idle id",
             igGtCsbContextId(ones), IG_GTCSB_IDLE_CTX_ID_I915_0x7FF);
}

struct CsbSequenceRow {
    const char *label;
    IGU32 staleReads;   // stale reads before the entry lands; all-ones = never
    IGU32 wantAction;
    IGU32 wantCalls;
};

static void testStaleSequencesTerminate(void)
{
    std::printf("\n8. a stale slot lands late or faults, never spins\n");
    const IGU32 expected = 42u;
    const IGU32 ones = 0xFFFFFFFFu;
    const IGU32 limit = IG_GTCSB_STALE_RETRY_LIMIT_POLICY_10;
    const IGU32 idle = idWord(0x7FFu);
    const IGU32 mine = idWord(expected);
    const CsbSequenceRow rows[] = {
        {"lands immediately",               0u,         IG_GTCSB_READ_CONSUME,     1u},
        {"lands after 3 stale reads",       3u,         IG_GTCSB_READ_CONSUME,     4u},
        {"lands on the last allowed retry", limit,      IG_GTCSB_READ_CONSUME,     limit + 1u},
        {"lands one read too late",         limit + 1u, IG_GTCSB_READ_FAULT_STALE, limit + 1u},
        {"never lands",                     ones,       IG_GTCSB_READ_FAULT_STALE, limit + 1u},
    };
    char label[160];
    for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); ++i) {
        const CsbSequenceRow &r = rows[i];
        IGU32 retries = 0u;
        IGU32 action = IG_GTCSB_READ_NOT_ATTEMPTED;
        IGU32 calls = 0u;
        IGU32 lower = ones, upper = ones;
        // Harness bound far above the policy limit: a regression that retried
        // forever fails here instead of hanging the host test.
        while (calls < 1000u) {
            const bool landed = calls >= r.staleReads;
            lower = landed ? idle : ones;
            upper = landed ? mine : ones;
            action = igGtCsbEntryReadAction(lower, upper, lower, upper, &retries);
            ++calls;
            if (action != IG_GTCSB_READ_RETRY) break;
        }
        std::snprintf(label, sizeof(label), "%s: final action", r.label);
        checkU32(label, action, r.wantAction);
        std::snprintf(label, sizeof(label), "%s: read count", r.label);
        checkU32(label, calls, r.wantCalls);
        if (action == IG_GTCSB_READ_CONSUME) {
            IGGtCsbEvent event = {0u, 0u, 0u, false};
            const IGU32 verdict = igGtCsbParseTgl(lower, upper, expected, &event);
            std::snprintf(label, sizeof(label), "%s: landed entry retires", r.label);
            check(label, igGtCsbParseSucceeded(verdict) &&
                         igGtCsbEventRetiresContext(event, expected));
        }
    }
}

static void testReadActionFamily(void)
{
    std::printf("\n9. read action family\n");
    for (IGU32 a = 0u; a < IG_GTCSB_READ_LIMIT; ++a) {
        check("every in-range read action has a name",
              std::strcmp(igGtCsbReadActionName(a), "unknown CSB read action") != 0);
    }
    check("out-of-range read action is unknown",
          std::strcmp(igGtCsbReadActionName(IG_GTCSB_READ_LIMIT),
                      "unknown CSB read action") == 0);
}

// A register-file model for the actual callback wait. This supplies synthetic
// event words; event interpretation remains solely in igGtCsbParseTgl(). The
// journal also snapshots helper-owned progress *inside* each ACK callback.
struct WaitTrace {
    char kind;
    IGU32 offset;
    IGU32 value;
    IGU32 head;
    IGU32 consumed;
    bool retired;
};

struct WaitSlot {
    IGU32 lower = idWord(42u);
    IGU32 upper = idWord(0x7FFu);
    IGU32 staleAttempts = 0u;
    IGU32 staleKind = 0u;
};

struct WaitFixture {
    WaitSlot slots[12];
    IGU32 attempts[12] = {};
    IGU32 words[12] = {};
    std::vector<WaitTrace> trace;
    std::vector<IGU32> pointerScript;
    IGGtCsbWaitResult *progress = nullptr;
    IGU32 head = 11u;
    IGU32 tail = 0u;
    IGU32 pointerReads = 0u;
    IGU32 entryReads = 0u;
    IGU32 acks = 0u;
    IGU32 accepted = 0u;
    IGU32 sleeps = 0u;
    IGU32 readyPoll = 1u;
    IGU32 failAck = 0u;
    IGU32 completeAt = 0u;
    bool advancingTail = false;
    bool applyFailedAck = false;
    bool badAccess = false;
    bool badCommit = false;

    void record(char kind, IGU32 offset, IGU32 value)
    {
        trace.push_back({kind, offset, value, progress ? progress->head : 0xFFFFFFFFu,
                         progress ? progress->consumed : 0xFFFFFFFFu,
                         progress && progress->retired});
    }
    void completion(IGU32 slot)
    {
        slots[slot].lower = idWord(0x7FFu);
        slots[slot].upper = idWord(42u);
    }
    static IGU32 read(void *context, IGU32 offset)
    {
        WaitFixture &f = *static_cast<WaitFixture *>(context);
        IGU32 value = 0xFFFFFFFFu;
        if (offset == 0x223A0u) {
            ++f.pointerReads;
            if (!f.pointerScript.empty()) {
                std::size_t index = f.pointerReads - 1u;
                if (index >= f.pointerScript.size()) index = f.pointerScript.size() - 1u;
                value = f.pointerScript[index];
            } else if (f.pointerReads < f.readyPoll) {
                value = f.head;
            } else {
                value = f.advancingTail ? (f.head + 11u) % 12u : f.tail;
            }
        } else {
            ++f.entryReads;
            IGU32 slot = 12u, low = 0u;
            // Independent literal MMIO layout, including the hole at 0x3A0.
            if (offset >= 0x22370u && offset < 0x223A0u && !(offset & 3u)) {
                slot = (offset - 0x22370u) / 8u;
                low = 0x22370u + slot * 8u;
            } else if (offset >= 0x223C0u && offset < 0x223F0u && !(offset & 3u)) {
                slot = 6u + (offset - 0x223C0u) / 8u;
                low = 0x223C0u + (slot - 6u) * 8u;
            }
            if (slot == 12u) {
                f.badAccess = true;
            } else {
                const IGU32 word = f.words[slot]++ % 4u;
                if (offset != low + (word % 2u) * 4u) f.badAccess = true;
                const WaitSlot &s = f.slots[slot];
                const bool complete = f.completeAt && f.accepted + 1u == f.completeAt;
                const IGU32 lower = complete ? idWord(0x7FFu) : s.lower;
                const IGU32 upper = complete ? idWord(42u) : s.upper;
                value = (word & 1u) ? upper : lower;
                if (f.attempts[slot] < s.staleAttempts) {
                    if (s.staleKind == 1u ||
                        (s.staleKind == 2u && !(word & 1u)) ||
                        (s.staleKind == 3u && (word & 1u)) ||
                        (s.staleKind == 6u && word >= 2u)) value = 0xFFFFFFFFu;
                    if (s.staleKind == 4u && word == 2u) value ^= 1u;
                    if (s.staleKind == 5u && word == 3u) value ^= 1u;
                }
                if (word == 3u) ++f.attempts[slot];
            }
        }
        f.record('R', offset, value);
        return value;
    }
    static bool ack(void *context, IGU32 offset, IGU32 value)
    {
        WaitFixture &f = *static_cast<WaitFixture *>(context);
        ++f.acks;
        const IGU32 slot = (value >> 8) & 0xFu;
        if (offset != 0x223A0u || slot >= 12u ||
            value != (0x0F000000u | (slot << 8)) || slot != (f.head + 1u) % 12u)
            f.badAccess = true;
        if (!f.progress || f.progress->head != f.head || f.progress->consumed != f.accepted ||
            f.progress->retired || f.progress->parseVerdict != IG_GTCSB_PARSE_OK ||
            f.progress->readAction != IG_GTCSB_READ_CONSUME || !f.progress->ackAttempted ||
            f.progress->ackAccepted) f.badCommit = true;
        f.record('A', offset, value);
        const bool accepted = !f.failAck || f.acks != f.failAck;
        if (accepted || f.applyFailedAck) f.head = slot;
        if (accepted) ++f.accepted;
        return accepted;
    }
    static void sleep(void *context)
    {
        WaitFixture &f = *static_cast<WaitFixture *>(context);
        ++f.sleeps;
        f.record('S', 0u, 0u);
    }
    IGGtCsbWaitIo io() { return {this, &read, &ack, &sleep}; }
};

static IGU32 runWait(WaitFixture &f, IGGtCsbWaitResult &out,
                      IGU32 head = 11u, IGU32 expected = 42u)
{
    f.head = head;
    f.progress = &out;
    IGGtCsbWaitIo io = f.io();
    return igGtCsbWaitBcs0(&io, expected, head, &out);
}

static void waitTrace(const WaitFixture &f, std::size_t index, char kind,
                       IGU32 offset, IGU32 value, IGU32 head, IGU32 consumed)
{
    check("journal entry exists", index < f.trace.size());
    if (index >= f.trace.size()) return;
    const WaitTrace &t = f.trace[index];
    check("journal operation order", t.kind == kind);
    checkU32("journal exact register", t.offset, offset);
    checkU32("journal exact word", t.value, value);
    checkU32("visible accepted head at callback", t.head, head);
    checkU32("visible accepted count at callback", t.consumed, consumed);
    check("retirement not committed before ACK callback returns", !t.retired);
}

static void entryTrace(const WaitFixture &f, std::size_t index, IGU32 slot,
                        IGU32 lower, IGU32 upper, IGU32 head, IGU32 consumed)
{
    const IGU32 low = slot < 6u ? 0x22370u + slot * 8u : 0x223C0u + (slot - 6u) * 8u;
    waitTrace(f, index, 'R', low, lower, head, consumed);
    waitTrace(f, index + 1u, 'R', low + 4u, upper, head, consumed);
    waitTrace(f, index + 2u, 'R', low, lower, head, consumed);
    waitTrace(f, index + 3u, 'R', low + 4u, upper, head, consumed);
    waitTrace(f, index + 4u, 'A', 0x223A0u, 0x0F000000u | (slot << 8), head, consumed);
}

static void testWaitSuccessAndWrap()
{
    std::printf("\n10. actual read/parse/ACK/commit sequence and natural wrap\n");
    WaitFixture f;
    f.tail = 1u;
    f.completion(1u);
    IGGtCsbWaitResult out = {};
    checkU32("11 -> 0 wrap drains successfully", runWait(f, out, 10u), IG_GTCSB_WAIT_RETIRED);
    checkU32("accepted head is completion slot", out.head, 1u);
    checkU32("three entries accepted", out.consumed, 3u);
    checkU32("one tail snapshot", out.polls, 1u);
    checkU32("no sleep on immediate retirement", f.sleeps, 0u);
    checkU32("exact journal length", static_cast<IGU32>(f.trace.size()), 16u);
    waitTrace(f, 0u, 'R', 0x223A0u, 1u, 10u, 0u);
    entryTrace(f, 1u, 11u, idWord(42u), idWord(0x7FFu), 10u, 0u);
    entryTrace(f, 6u, 0u, idWord(42u), idWord(0x7FFu), 11u, 1u);
    entryTrace(f, 11u, 1u, idWord(0x7FFu), idWord(42u), 0u, 2u);
    check("retirement and accepted ACK reported", out.retired && out.ackAttempted && out.ackAccepted);
    check("parse precedes every ACK, which precedes commit", !f.badCommit && !f.badAccess);

    WaitFixture split;
    split.tail = 6u;
    split.completion(6u);
    checkU32("5 -> 6 crosses the split register banks", runWait(split, out, 4u), IG_GTCSB_WAIT_RETIRED);
    entryTrace(split, 1u, 5u, idWord(42u), idWord(0x7FFu), 4u, 0u);
    entryTrace(split, 6u, 6u, idWord(0x7FFu), idWord(42u), 5u, 1u);
    check("split-bank sequence valid", !split.badAccess && !split.badCommit);
}

static void testWaitStaleSequences()
{
    std::printf("\n11. all-ones and torn entries retry the same slot, then fault\n");
    for (IGU32 kind = 1u; kind <= 6u; ++kind) {
        WaitFixture f;
        f.completion(0u);
        f.slots[0].staleKind = kind;
        f.slots[0].staleAttempts = 0xFFFFFFFFu;
        IGGtCsbWaitResult out = {};
        checkU32("stale/torn stream faults", runWait(f, out), IG_GTCSB_WAIT_STALE);
        checkU32("ten retries, then the eleventh observation faults", out.polls, 11u);
        checkU32("one sleep per allowed retry", f.sleeps, 10u);
        checkU32("one double-read per attempt", f.entryReads, 44u);
        checkU32("same slot attempted eleven times", f.attempts[0], 11u);
        checkU32("no ACK on any stale word", f.acks, 0u);
        checkU32("accepted head does not advance", out.head, 11u);
        checkU32("no consumed entries", out.consumed, 0u);
        checkU32("parser not called on stale/torn entry", out.parseVerdict, IG_GTCSB_PARSE_NOT_ATTEMPTED);
        checkU32("retry limit retained", out.staleRetries, 10u);
        checkU32("read failure retained", out.readAction, IG_GTCSB_READ_FAULT_STALE);
        check("stale entry cannot retire", !out.retired && !out.ackAttempted && !out.ackAccepted);
        check("four-read order valid", !f.badAccess);
    }
    WaitFixture late;
    late.completion(0u);
    late.slots[0].staleKind = 4u;
    late.slots[0].staleAttempts = 10u;
    IGGtCsbWaitResult out = {};
    checkU32("entry landing on final retry accepted", runWait(late, out), IG_GTCSB_WAIT_RETIRED);
    checkU32("final-retry sleep count", late.sleeps, 10u);
    checkU32("final-retry pointer samples", late.pointerReads, 11u);
    checkU32("stability resets retries", out.staleRetries, 0u);
    checkU32("only stable entry ACKed", late.acks, 1u);
    check("late commit follows ACK", !late.badCommit);

    WaitFixture each;
    each.tail = 1u;
    each.completion(1u);
    each.slots[0].staleKind = each.slots[1].staleKind = 1u;
    each.slots[0].staleAttempts = each.slots[1].staleAttempts = 10u;
    checkU32("accepted progress gives next slot its own retry budget", runWait(each, out), IG_GTCSB_WAIT_RETIRED);
    checkU32("two independent stale budgets", each.sleeps, 20u);
    checkU32("next slot first attempted in the progress poll", each.pointerReads, 21u);
    checkU32("exact two-slot double reads", each.entryReads, 88u);
    checkU32("two stable entries consumed", out.consumed, 2u);
    check("per-slot commits valid", !each.badAccess && !each.badCommit);

    WaitFixture partial;
    partial.tail = 1u;
    partial.slots[1].staleKind = 1u;
    partial.slots[1].staleAttempts = 0xFFFFFFFFu;
    checkU32("later stale slot preserves accepted progress", runWait(partial, out), IG_GTCSB_WAIT_STALE);
    checkU32("partial accepted head", out.head, 0u);
    checkU32("partial accepted count", out.consumed, 1u);
    checkU32("later candidate distinguished from accepted head", out.slot, 1u);
    check("earlier ACK is not attributed to stale candidate", !out.ackAttempted && !out.ackAccepted && !out.retired);
}

static void testWaitParseAndAckFailures()
{
    std::printf("\n12. parse refusals and failed ACK never commit the candidate\n");
    const IGU32 lowers[] = {idWord(7u), idWord(0x7FFu), idWord(0x7FFu)};
    const IGU32 uppers[] = {idWord(42u), idWord(7u), idWord(42u) | 6u};
    const IGU32 verdicts[] = {IG_GTCSB_PARSE_UNEXPECTED_TO, IG_GTCSB_PARSE_UNEXPECTED_AWAY, IG_GTCSB_PARSE_BAD_DETAIL};
    for (IGU32 i = 0u; i < 3u; ++i) {
        WaitFixture f;
        f.tail = 1u;
        f.slots[1].lower = lowers[i]; f.slots[1].upper = uppers[i];
        IGGtCsbWaitResult out = {};
        checkU32("bad event stops the actual wait", runWait(f, out), IG_GTCSB_WAIT_PARSE_FAILED);
        checkU32("sole decoder's refusal retained", out.parseVerdict, verdicts[i]);
        checkU32("only preceding valid event ACKed", f.acks, 1u);
        checkU32("only preceding accepted head committed", out.head, 0u);
        checkU32("partial progress count", out.consumed, 1u);
        check("foreign/corrupt candidate neither ACKed nor retired", !out.ackAttempted && !out.retired);
        check("pre-failure commit order valid", !f.badCommit);
    }
    for (IGU32 failed = 1u; failed <= 2u; ++failed) {
        WaitFixture f;
        f.tail = failed - 1u;
        f.completion(f.tail);
        f.failAck = failed;
        f.applyFailedAck = true; // a store may have issued despite failed verification
        IGGtCsbWaitResult out = {};
        checkU32("failed ACK stops retirement", runWait(f, out), IG_GTCSB_WAIT_ACK_FAILED);
        checkU32("failed slot not committed", out.head, failed == 1u ? 11u : 0u);
        checkU32("failed ACK not counted as consumed", out.consumed, failed - 1u);
        checkU32("failed candidate retained", out.slot, failed - 1u);
        checkU32("failed candidate was parsed before ACK", out.parseVerdict, IG_GTCSB_PARSE_OK);
        check("failed ACK distinguished from accepted ACK", out.ackAttempted && !out.ackAccepted);
        check("completion-shaped failed ACK cannot retire", !out.retired);
        check("no premature head or retirement in ACK callback", !f.badCommit);
        checkU32("ACK failure does not sleep or retry", f.sleeps, 0u);
    }
}

static void testWaitBoundsAndNonRetirement()
{
    std::printf("\n13. outer-poll and total-entry bounds; only a true retirement succeeds\n");
    checkU32("existing outer poll policy", IG_GTCSB_WAIT_POLLS_POLICY_1000, 1000u);
    checkU32("entry cap derived from 1000 x 11", IG_GTCSB_WAIT_ENTRY_LIMIT_POLICY, 11000u);
    WaitFixture empty;
    empty.tail = 11u;
    IGGtCsbWaitResult out = {};
    checkU32("empty CSB cannot turn a completed fence into retirement", runWait(empty, out), IG_GTCSB_WAIT_TIMEOUT);
    checkU32("empty timeout samples exactly 1000 times", empty.pointerReads, 1000u);
    checkU32("empty timeout preserves 1000 sleep steps", empty.sleeps, 1000u);
    checkU32("empty timeout reads no entries", empty.entryReads, 0u);
    check("empty timeout neither consumes nor retires", !out.consumed && !out.retired && !out.ackAttempted);
    checkU32("no candidate sentinel", out.slot, 12u);

    WaitFixture notRetired;
    notRetired.tail = 2u;
    notRetired.completion(0u); notRetired.slots[0].lower |= 1u; // new queue
    notRetired.completion(1u); notRetired.slots[1].upper |= 5u; // preempted
    notRetired.slots[2].lower = notRetired.slots[2].upper = idWord(0x7FFu);
    checkU32("new queue, preemption and idle->idle cannot retire", runWait(notRetired, out), IG_GTCSB_WAIT_TIMEOUT);
    checkU32("valid nonretiring events consumed", out.consumed, 3u);
    checkU32("nonretiring accepted head retained", out.head, 2u);
    check("no retirement inferred from valid ACKs", !out.retired);
    checkU32("nonretiring wait still bounded", notRetired.pointerReads, 1000u);

    WaitFixture lastPoll;
    lastPoll.readyPoll = 1000u;
    lastPoll.completion(0u);
    checkU32("retirement on final outer poll wins", runWait(lastPoll, out), IG_GTCSB_WAIT_RETIRED);
    checkU32("final outer poll sampled", out.polls, 1000u);
    checkU32("no sleep after final-poll retirement", lastPoll.sleeps, 999u);

    for (bool retire : {false, true}) {
        WaitFixture f;
        f.advancingTail = true; // every snapshot advertises eleven more events
        if (retire) f.completeAt = 11000u;
        checkU32("adversarial tail has a hard accepted-entry bound", runWait(f, out, 0u),
                 retire ? IG_GTCSB_WAIT_RETIRED : IG_GTCSB_WAIT_ENTRY_LIMIT);
        checkU32("at most 11000 accepted entries", out.consumed, 11000u);
        checkU32("no extra ACK past the cap", f.acks, 11000u);
        checkU32("one double-read per accepted entry", f.entryReads, 44000u);
        checkU32("one frozen snapshot per poll", f.pointerReads, 1000u);
        checkU32("no extra sleep at terminal result", f.sleeps, 999u);
        checkU32("wrap remains normal at the cap", out.head, 8u);
        check("only cap-boundary completion can retire", out.retired == retire);
        check("all cap-boundary ACKs follow validation and precede commit", !f.badAccess && !f.badCommit);
    }
}

static void testWaitPreflightAndPointerFailures()
{
    std::printf("\n14. invalid heads, ids, pointers and callbacks refuse safely\n");
    for (IGU32 head : {12u, 15u, 0xFFFFFFFFu}) {
        WaitFixture f;
        IGGtCsbWaitResult out = {};
        out.retired = true;
        checkU32("invalid head refused", runWait(f, out, head), IG_GTCSB_WAIT_BAD_HEAD);
        checkU32("invalid head not normalized into a valid slot", out.head, head);
        check("head refusal precedes all callbacks", f.trace.empty());
        check("head refusal clears old retirement output", !out.retired);
    }
    for (IGU32 id : {0u, 0x7FFu, 0xFFFFFFFFu}) {
        WaitFixture f;
        IGGtCsbWaitResult out = {};
        checkU32("invalid submitted context refused", runWait(f, out, 11u, id), IG_GTCSB_WAIT_BAD_CONTEXT);
        check("context refusal precedes all callbacks", f.trace.empty());
    }
    for (IGU32 pointer : {12u, 13u, 14u, 15u, 0xFFFFFFFFu}) {
        WaitFixture f;
        f.pointerScript = {pointer};
        IGGtCsbWaitResult out = {};
        checkU32("invalid tail/pointer refused", runWait(f, out),
                 pointer == 0xFFFFFFFFu ? IG_GTCSB_WAIT_POINTER_UNAVAILABLE : IG_GTCSB_WAIT_BAD_TAIL);
        checkU32("bad pointer sampled only once", f.pointerReads, 1u);
        checkU32("bad pointer retained", out.pointerWord, pointer);
        checkU32("bad pointer reads no entry", f.entryReads, 0u);
        checkU32("bad pointer ACKs nothing", f.acks, 0u);
        checkU32("bad pointer keeps accepted head", out.head, 11u);
        check("bad pointer cannot retire", !out.retired);
    }
    WaitFixture packed;
    packed.pointerScript = {0xA5A50B00u};
    packed.completion(0u);
    IGGtCsbWaitResult out = {};
    checkU32("only documented low write-pointer bits select tail", runWait(packed, out), IG_GTCSB_WAIT_RETIRED);

    WaitFixture laterBad;
    laterBad.pointerScript = {0u, 0xFFFFFFFFu};
    checkU32("pointer failure after progress retains accepted head", runWait(laterBad, out), IG_GTCSB_WAIT_POINTER_UNAVAILABLE);
    checkU32("progress survives later pointer failure", out.head, 0u);
    checkU32("earlier accepted entry survives failure", out.consumed, 1u);
    check("later pointer failure not retirement", !out.retired);

    WaitFixture f;
    f.progress = &out;
    IGGtCsbWaitIo io = f.io();
    checkU32("null result refused", igGtCsbWaitBcs0(&io, 42u, 11u, nullptr), IG_GTCSB_WAIT_BAD_IO);
    checkU32("null IO refused", igGtCsbWaitBcs0(nullptr, 42u, 11u, &out), IG_GTCSB_WAIT_BAD_IO);
    for (IGU32 missing = 0u; missing < 4u; ++missing) {
        IGGtCsbWaitIo bad = io;
        if (missing == 0u) bad.context = nullptr;
        if (missing == 1u) bad.read32 = nullptr;
        if (missing == 2u) bad.ack = nullptr;
        if (missing == 3u) bad.sleep = nullptr;
        checkU32("missing callback refused", igGtCsbWaitBcs0(&bad, 42u, 11u, &out), IG_GTCSB_WAIT_BAD_IO);
    }
    check("all IO preflight refusals have zero callbacks", f.trace.empty());
    check("bad IO result not retired", !out.retired && !out.ackAttempted && !out.ackAccepted);
    checkU32("bad IO preserves input head", out.head, 11u);
    for (IGU32 verdict = 0u; verdict <= 12u; ++verdict) {
        check("only acknowledged retirement succeeds", igGtCsbWaitSucceeded(verdict) == (verdict == 1u));
        check("wait verdict naming bounded",
              (std::strcmp(igGtCsbWaitVerdictName(verdict), "unknown CSB wait verdict") != 0) == (verdict < 12u));
    }
}

int main(void)
{
    std::printf("IntelGtCsb.hpp -- Tiger Lake CSB decode/retirement\n");
    testSourceBackedGeometry();
    testFieldDecode();
    testCompletionAndNonCompletion();
    testRefusalsAtomic();
    testVerdictFamily();
    testStaleReadTable();
    testEntryClassTable();
    testStaleSequencesTerminate();
    testReadActionFamily();
    testWaitSuccessAndWrap();
    testWaitStaleSequences();
    testWaitParseAndAckFailures();
    testWaitBoundsAndNonRetirement();
    testWaitPreflightAndPointerFailures();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
