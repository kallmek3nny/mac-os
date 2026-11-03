// Host tests for IntelGtCsb.hpp. No IOKit, MMIO or GPU required.
#include <cstdio>
#include <cstring>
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
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
