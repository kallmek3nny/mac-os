// Host execution tests for IntelGtRegSemantics.hpp. No IOKit or real MMIO.
// Addresses and field expectations are independent literals from Linux v6.12:
// intel_engine_regs.h:66,73-80,103-106,192-209,232-235;
// intel_gt_regs.h:661,862,909,1562-1615; i915_reg.h:2599;
// i915_reg_defs.h:194; intel_lrc_reg.h:70-72.
// The callback journal, not just the returned bool, establishes which reads
// and stores occurred. Issuance and software-field readback are not completion.
#include <cstdio>
#include <cstring>
#include "IntelGtRegSemantics.hpp"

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
        std::printf("  FAIL %s: got 0x%08X want 0x%08X\n", label,
                    static_cast<unsigned>(got), static_cast<unsigned>(want));
    }
}

struct Access {
    char kind;
    IGU32 offset;
    IGU32 value;
};

struct Fixture {
    Access access[8] = {};
    IGU32 count = 0u;
    IGU32 sample = 0u;
    bool storeOk = true;

    void record(char kind, IGU32 offset, IGU32 value)
    {
        if (count < 8u) access[count] = {kind, offset, value};
        ++count;
    }
    static bool store(void *context, IGU32 offset, IGU32 value)
    {
        Fixture &f = *static_cast<Fixture *>(context);
        f.record('W', offset, value);
        return f.storeOk;
    }
    static IGU32 load(void *context, IGU32 offset)
    {
        Fixture &f = *static_cast<Fixture *>(context);
        f.record('R', offset, f.sample);
        return f.sample;
    }
    IGGtRegWriteIo io() { return {this, &store, &load}; }
};

static const IGU64 kBarBytes = 0x01000000ull;

static void event(const Fixture &f, IGU32 index, char kind, IGU32 offset, IGU32 value)
{
    check("journal entry exists", index < f.count && index < 8u);
    if (index >= f.count || index >= 8u) return;
    check("journal access kind", f.access[index].kind == kind);
    checkU32("journal exact offset", f.access[index].offset, offset);
    checkU32("journal exact value", f.access[index].value, value);
}

static IGGtRegWriteResult poisonedResult()
{
    return {igGtRegSemanticsRow(0u), 0xA5A5A5A5u, 0xA5A5A5A5u, true, true, true};
}

static void testExactLocations()
{
    std::printf("\n1. exact BCS0 and absolute locations; widths and BAR bounds\n");
    struct Location { IGU32 offset; const char *name; IGU32 relative; };
    const Location locations[] = {
        {0xA278u, "FORCEWAKE_RENDER_GEN9", 0xA278u},
        {0xA188u, "FORCEWAKE_GT_GEN9", 0xA188u},
        {0x22080u, "RING_HWS_PGA", 0x80u},
        {0x223A0u, "RING_CONTEXT_STATUS_PTR", 0x3A0u},
        {0x2229Cu, "RING_MODE_GEN7", 0x29Cu},
        {0x2209Cu, "RING_MI_MODE", 0x9Cu},
        {0x22510u, "RING_EXECLIST_SQ_CONTENTS", 0x510u},
        {0x22514u, "RING_EXECLIST_SQ_CONTENTS", 0x514u},
        {0x22518u, "RING_EXECLIST_SQ_CONTENTS", 0x518u},
        {0x2251Cu, "RING_EXECLIST_SQ_CONTENTS", 0x51Cu},
        {0x22550u, "RING_EXECLIST_CONTROL", 0x550u},
        {0x220A8u, "RING_IMR", 0xA8u},
        {0x190030u, "GEN11_RENDER_COPY_INTR_ENABLE", 0x190030u},
        {0x1900A0u, "GEN11_BCS_RSVD_INTR_MASK", 0x1900A0u},
        {0x190010u, "GEN11_GFX_MSTR_IRQ", 0x190010u},
        {0x190070u, "GEN11_IIR_REG_SELECTOR", 0x190070u},
        {0x190060u, "GEN11_INTR_IDENTITY_REG", 0x190060u},
        {0x190018u, "GEN11_GT_INTR_DW", 0x190018u},
        {0x220D0u, "RING_RESET_CTL", 0xD0u},
        {0x941Cu, "GEN6_GDRST", 0x941Cu},
    };
    for (const Location &l : locations) {
        const IGGtRegSemantics *row = igGtRegSemanticsForMmio(l.offset, 32u, kBarBytes);
        check(l.name, row != nullptr);
        if (!row) continue;
        check("exact named row", std::strcmp(row->i915Name, l.name) == 0);
        checkU32("row retains its own offset origin", row->offset, l.relative);
        checkU32("resolved width is 32", row->widthBits, 32u);
        check("last four bytes of BAR accepted",
              igGtRegSemanticsForMmio(l.offset, 32u, static_cast<IGU64>(l.offset) + 4u) == row);
        check("one byte short refused",
              igGtRegSemanticsForMmio(l.offset, 32u, static_cast<IGU64>(l.offset) + 3u) == nullptr);
    }
    const IGU32 badOffsets[] = {
        0u, 0x80u, 0x3A0u, 0x2080u, 0x1C0080u, 0x1C8080u, // wrong origin/engine
        0x22081u, 0x22082u, 0x22083u, 0xA279u, 0x22520u, // alignment / queue end
        0xD84u, 0x130044u, // ACK registers are not writable rows
        0x800000u, 0x800004u, // neither 32-bit half of the GGTT PTE window
        0xFFFFFFFCu, 0xFFFFFFFFu,
    };
    for (IGU32 offset : badOffsets)
        check("unknown/unaligned/wrong-origin location refused",
              igGtRegSemanticsForMmio(offset, 32u, ~0ull) == nullptr);
    const IGU32 widths[] = {0u, 8u, 16u, 64u, 128u};
    for (IGU32 width : widths)
        check("wrong-width access refused", igGtRegSemanticsForMmio(0x22080u, width, kBarBytes) == nullptr);
    check("64-bit PTE row is not an offset-zero MMIO row",
          igGtRegSemanticsForMmio(0u, 64u, kBarBytes) == nullptr);
    check("empty BAR refused", igGtRegSemanticsForMmio(0x941Cu, 32u, 0u) == nullptr);
}

static void testPlainReadback()
{
    std::printf("\n2. plain stores followed by exact same-location readback\n");
    const IGU32 offsets[] = {0x22080u, 0x220A8u};
    for (IGU32 offset : offsets) {
        Fixture f;
        f.sample = 0x12345000u;
        IGGtRegWriteIo io = f.io();
        IGGtRegWriteResult out = poisonedResult();
        const IGU32 verdict = igGtRegWrite32(&io, kBarBytes, offset, 0x12345000u, &out);
        checkU32("plain readback matches", verdict, IG_GTRS_WRITE_READBACK_MATCHED);
        check("matched write accepted", igGtRegWriteAccepted(verdict));
        check("store and read reported", out.storeAttempted && out.issued && out.readAttempted);
        checkU32("plain compare covers the full value", out.compareMask, 0xFFFFFFFFu);
        checkU32("plain sample retained", out.readback, 0x12345000u);
        checkU32("exactly two accesses", f.count, 2u);
        event(f, 0u, 'W', offset, 0x12345000u);
        event(f, 1u, 'R', offset, 0x12345000u);
    }
}

static void testMaskedFields()
{
    std::printf("\n3. selected software fields only; enable half and status excluded\n");
    struct Case { IGU32 offset; IGU32 write; IGU32 read; IGU32 mask; };
    const Case cases[] = {
        {0x2209Cu, 0x01000100u, 0xABCD3300u, 0x100u}, // STOP_RING set, MODE_IDLE live
        {0x2209Cu, 0x01000000u, 0xABCD3200u, 0x100u}, // STOP_RING clear
        {0x2209Cu, 0xFFFF0100u, 0x00000300u, 0xFDFFu}, // selecting MODE_IDLE cannot compare it
        {0x223A0u, 0xFFFF0B0Bu, 0xA5A50B04u, 0xFFF0u}, // CSB write pointer advanced
        {0x2229Cu, 0x00080008u, 0xAAAA8008u, 0x8u}, // unselected mode bits differ
        {0x2229Cu, 0x04000400u, 0xFFFF8408u, 0x400u}, // reset executor's prefetch disable
        {0x220D0u, 0x00070001u, 0xBEEF0007u, 0x1u}, // READY + CAT_ERROR are hardware-owned
    };
    for (const Case &c : cases) {
        Fixture f;
        f.sample = c.read;
        IGGtRegWriteIo io = f.io();
        IGGtRegWriteResult out = {};
        checkU32("masked software fields match",
                 igGtRegWrite32(&io, kBarBytes, c.offset, c.write, &out), IG_GTRS_WRITE_READBACK_MATCHED);
        checkU32("only selected software fields compared", out.compareMask, c.mask);
        checkU32("unmodified readback retained", out.readback, c.read);
        checkU32("masked sequence length", f.count, 2u);
        event(f, 0u, 'W', c.offset, c.write);
        event(f, 1u, 'R', c.offset, c.read);
    }
}

static void testIssuanceOnly()
{
    std::printf("\n4. doorbell / write-only / W1C / external-ACK / self-clear: store only\n");
    struct Write { IGU32 offset; IGU32 value; };
    const Write writes[] = {
        {0xA278u, 0x00010001u}, {0xA188u, 0x00010000u},
        {0x22510u, 0xFFFFFFFFu}, {0x22514u, 0x12345678u},
        {0x22518u, 0u}, {0x2251Cu, 0u}, {0x22550u, 1u},
        {0x190030u, 0x101u}, {0x1900A0u, 0xFFFFFFFFu},
        {0x190010u, 0x80000000u}, {0x190070u, 0x8000u},
        {0x190060u, 0x80000000u}, {0x190018u, 0x8000u},
        {0x941Cu, 4u},
    };
    for (const Write &w : writes) {
        Fixture f;
        f.sample = 0xFFFFFFFFu;
        IGGtRegWriteIo io = f.io();
        io.load = nullptr; // no read is required or even available
        IGGtRegWriteResult out = poisonedResult();
        const IGU32 verdict = igGtRegWrite32(&io, kBarBytes, w.offset, w.value, &out);
        checkU32("only issuance established", verdict, IG_GTRS_WRITE_ISSUED);
        check("issued write accepted for caller's next wait", igGtRegWriteAccepted(verdict));
        check("issuance is not readback verification", verdict != IG_GTRS_WRITE_READBACK_MATCHED);
        check("store occurred, no readback claimed", out.storeAttempted && out.issued && !out.readAttempted);
        checkU32("no comparison mask", out.compareMask, 0u);
        checkU32("no fabricated readback", out.readback, 0u);
        checkU32("single store only", f.count, 1u);
        event(f, 0u, 'W', w.offset, w.value);
    }
}

static void testCallerOwnedAcknowledgements()
{
    std::printf("\n5. wrong/missing ACKs and pending reset never become completion\n");
    const IGU32 samples[] = {0u, 1u, 4u, 0xFFFFFFFFu};
    const IGU32 offsets[] = {0xA278u, 0xA188u, 0x941Cu};
    for (IGU32 offset : offsets) {
        for (IGU32 sample : samples) {
            Fixture f;
            f.sample = sample;
            IGGtRegWriteIo io = f.io();
            IGGtRegWriteResult out = {};
            const IGU32 value = offset == 0x941Cu ? 4u : 0x00010001u;
            checkU32("ACK state cannot upgrade issuance",
                     igGtRegWrite32(&io, kBarBytes, offset, value, &out), IG_GTRS_WRITE_ISSUED);
            checkU32("neither request nor ACK nor GDRST polled", f.count, 1u);
            check("no completion read reported", !out.readAttempted);
            if (offset != 0x941Cu) {
                checkU32("correct caller-owned ACK address", out.row ? out.row->ackOffset : 0u,
                         offset == 0xA278u ? 0xD84u : 0x130044u);
            }
        }
    }
    Fixture f;
    f.sample = 1u; // REQUEST_RESET latched, but READY_TO_RESET is absent
    IGGtRegWriteIo io = f.io();
    IGGtRegWriteResult out = {};
    checkU32("RESET_CTL verifies request only",
             igGtRegWrite32(&io, kBarBytes, 0x220D0u, 0x00010001u, &out), IG_GTRS_WRITE_READBACK_MATCHED);
    checkU32("READY and CAT_ERROR excluded from request comparison", out.compareMask, 1u);
    check("matching request does not establish READY", (out.readback & 2u) == 0u);
    checkU32("no implicit bounded wait in the generic writer", f.count, 2u);
}

static void testNoSoftwareFields()
{
    std::printf("\n6. empty or hardware-only masks cannot produce vacuous verification\n");
    struct Write { IGU32 offset; IGU32 value; };
    const Write writes[] = {
        {0x2229Cu, 0u}, {0x2209Cu, 0x02000000u},
        {0x223A0u, 0x000F000Fu}, {0x220D0u, 0x00060006u},
    };
    for (const Write &w : writes) {
        Fixture f;
        IGGtRegWriteIo io = f.io();
        io.load = nullptr;
        IGGtRegWriteResult out = {};
        checkU32("zero comparison mask yields issuance only",
                 igGtRegWrite32(&io, kBarBytes, w.offset, w.value, &out), IG_GTRS_WRITE_ISSUED);
        checkU32("no software-owned selection", out.compareMask, 0u);
        checkU32("no unnecessary read", f.count, 1u);
        check("no readback claimed", !out.readAttempted);
    }
}

static void testReadbackFailures()
{
    std::printf("\n7. software mismatch and conservative all-ones refusal after issuance\n");
    struct Case { IGU32 offset; IGU32 write; IGU32 read; IGU32 verdict; };
    const Case cases[] = {
        {0x22080u, 0x12345000u, 0x12346000u, IG_GTRS_WRITE_READBACK_MISMATCH},
        {0x220A8u, 0xFFFFFEFEu, 0xFFFFFEFFu, IG_GTRS_WRITE_READBACK_MISMATCH},
        {0x220A8u, 0xFFFFFFFFu, 0xFFFFFFFFu, IG_GTRS_WRITE_READBACK_UNAVAILABLE},
        {0x22080u, 0x12345000u, 0xFFFFFFFFu, IG_GTRS_WRITE_READBACK_UNAVAILABLE},
        {0x2209Cu, 0x01000100u, 0xFFFFFFFFu, IG_GTRS_WRITE_READBACK_UNAVAILABLE},
        {0x223A0u, 0x0F000B00u, 0xFFFFFFFFu, IG_GTRS_WRITE_READBACK_UNAVAILABLE},
        {0x2209Cu, 0x01000100u, 0x200u, IG_GTRS_WRITE_READBACK_MISMATCH},
        {0x220D0u, 0x00010001u, 0x2u, IG_GTRS_WRITE_READBACK_MISMATCH},
    };
    for (const Case &c : cases) {
        Fixture f;
        f.sample = c.read;
        IGGtRegWriteIo io = f.io();
        IGGtRegWriteResult out = {};
        const IGU32 verdict = igGtRegWrite32(&io, kBarBytes, c.offset, c.write, &out);
        checkU32("readback failure classified", verdict, c.verdict);
        check("readback failure not accepted", !igGtRegWriteAccepted(verdict));
        check("failed verification does not erase issuance", out.storeAttempted && out.issued && out.readAttempted);
        checkU32("failed sample retained", out.readback, c.read);
        checkU32("no retry or extra side effect", f.count, 2u);
        event(f, 0u, 'W', c.offset, c.write);
        event(f, 1u, 'R', c.offset, c.read);
    }
}

static void testPreflightAndStoreFailures()
{
    std::printf("\n8. preflight refuses before callbacks; failed store never reads\n");
    const IGU32 offsets[] = {0u, 0x80u, 0x2080u, 0x22081u, 0x22520u, 0xD84u, 0x800000u, 0x800004u, 0xFFFFFFFCu};
    for (IGU32 offset : offsets) {
        Fixture f;
        IGGtRegWriteIo io = f.io();
        IGGtRegWriteResult out = poisonedResult();
        checkU32("bad location rejected", igGtRegWrite32(&io, kBarBytes, offset, 0u, &out), IG_GTRS_WRITE_BAD_LOCATION);
        checkU32("no callbacks for a bad location", f.count, 0u);
        check("bad-location outputs cleared", !out.row && !out.compareMask && !out.readback &&
              !out.storeAttempted && !out.issued && !out.readAttempted);
    }
    Fixture f;
    IGGtRegWriteIo io = f.io();
    IGGtRegWriteResult out = {};
    checkU32("truncated BAR rejected before store",
             igGtRegWrite32(&io, 0x22083ull, 0x22080u, 0u, &out), IG_GTRS_WRITE_BAD_LOCATION);
    checkU32("truncated BAR has no callbacks", f.count, 0u);
    checkU32("null result rejected", igGtRegWrite32(&io, kBarBytes, 0x22550u, 1u, nullptr), IG_GTRS_WRITE_BAD_IO);
    checkU32("null IO rejected", igGtRegWrite32(nullptr, kBarBytes, 0x22550u, 1u, &out), IG_GTRS_WRITE_BAD_IO);
    IGGtRegWriteIo bad = io;
    bad.context = nullptr;
    checkU32("null context rejected", igGtRegWrite32(&bad, kBarBytes, 0x22550u, 1u, &out), IG_GTRS_WRITE_BAD_IO);
    bad = io;
    bad.store = nullptr;
    checkU32("null store rejected", igGtRegWrite32(&bad, kBarBytes, 0x22550u, 1u, &out), IG_GTRS_WRITE_BAD_IO);
    bad = io;
    bad.load = nullptr;
    checkU32("missing plain readback callback rejected before store",
             igGtRegWrite32(&bad, kBarBytes, 0x22080u, 0x12345000u, &out), IG_GTRS_WRITE_BAD_IO);
    checkU32("missing masked readback callback rejected before store",
             igGtRegWrite32(&bad, kBarBytes, 0x2209Cu, 0x01000100u, &out), IG_GTRS_WRITE_BAD_IO);
    checkU32("all callback refusals precede any side effect", f.count, 0u);
    check("callback failure has no issuance", !out.storeAttempted && !out.issued && !out.readAttempted);

    f.storeOk = false;
    checkU32("store failure propagated",
             igGtRegWrite32(&io, kBarBytes, 0x22080u, 0x12345000u, &out), IG_GTRS_WRITE_STORE_FAILED);
    check("store failure reports attempt, not proven issuance", out.storeAttempted && !out.issued && !out.readAttempted);
    checkU32("failed store is not read back", f.count, 1u);
    event(f, 0u, 'W', 0x22080u, 0x12345000u);
}

static void testVerdicts()
{
    std::printf("\n9. accepted verdicts are issuance or readback only\n");
    checkU32("write verdict limit", IG_GTRS_WRITE_LIMIT, 9u);
    for (IGU32 value = 0u; value <= 9u; ++value) {
        check("only issued and readback-matched are accepted", igGtRegWriteAccepted(value) == (value == 1u || value == 2u));
        check("defined verdicts are named",
              (std::strcmp(igGtRegWriteVerdictName(value), "unknown-write-verdict") != 0) == (value < 9u));
    }
    check("all-ones verdict refused", !igGtRegWriteAccepted(0xFFFFFFFFu));
}

int main()
{
    std::printf("IntelGtRegSemantics.hpp -- BCS0 semantic MMIO writer\n");
    testExactLocations();
    testPlainReadback();
    testMaskedFields();
    testIssuanceOnly();
    testCallerOwnedAcknowledgements();
    testNoSoftwareFields();
    testReadbackFailures();
    testPreflightAndStoreFailures();
    testVerdicts();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
