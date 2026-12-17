// TGL BCS0 inherited MOCS, command defaults, context prefix and restoration.
// Host-only callback journals; expected words are independent v6.12 literals.
#include <cstdio>
#include <vector>
#include "IntelGtMocs.hpp"
#include "IntelGtExperimentalCache.hpp"
#include "IntelGtDispatch.hpp"
#include "IntelGtRegSemantics.hpp"

static int gChecks = 0, gFailures = 0;
static void check(const char *name, bool ok)
{
    ++gChecks;
    if (!ok) { ++gFailures; std::printf("FAIL %s\n", name); }
}
static void checkU32(const char *name, IGU32 got, IGU32 want)
{
    ++gChecks;
    if (got != want) {
        ++gFailures;
        std::printf("FAIL %s: %08x != %08x\n", name, got, want);
    }
}

struct Op {
    char kind;
    IGU32 reg, value;
    bool cmdDirty, blitDirty;
};

struct Fixture {
    IGGtMocsState state = {};
    IGU32 control = 5u, l3 = 0x00100030u;
    IGU32 command = 0xBEEF8123u, blit = 0xA5A5F1E3u;
    IGU32 reads = 0u, writes = 0u;
    IGU32 overrideRead = 0u, overrideValue = 0u, failWrite = 0u;
    bool applyFailedWrite = true;
    bool unexpected = false;
    std::vector<Op> ops;
    void clearLog() { ops.clear(); reads = writes = 0u; overrideRead = failWrite = 0u; }
    static IGU32 load(void *p, IGU32 reg)
    {
        Fixture &f = *static_cast<Fixture *>(p);
        IGU32 value = 0xFFFFFFFFu;
        switch (reg) {
        case 0x400Cu: value = f.control; break;
        case 0xB024u: value = f.l3; break;
        case 0x220C4u: value = f.command; break;
        case 0x22204u: value = f.blit; break;
        default: f.unexpected = true; break;
        }
        if (++f.reads == f.overrideRead) value = f.overrideValue;
        f.ops.push_back({'R', reg, value, f.state.commandAttempted, f.state.blitMayHaveRun});
        return value;
    }
    static bool rawStore(void *p, IGU32 reg, IGU32 value)
    {
        Fixture &f = *static_cast<Fixture *>(p);
        ++f.writes;
        f.ops.push_back({'W', reg, value, f.state.commandAttempted, f.state.blitMayHaveRun});
        const bool accepted = f.writes != f.failWrite;
        if (accepted || f.applyFailedWrite) {
            if (reg == 0x220C4u) {
                const IGU32 mask = value >> 16;
                f.command = (f.command & ~mask) | (value & mask);
            } else if (reg == 0x22204u) {
                f.blit = value;
            } else {
                f.unexpected = true;
            }
        }
        return accepted;
    }
    static bool store(void *p, IGU32 reg, IGU32 value)
    {
        // The same semantic writer as Bringup::write32, with fake ordered I/O.
        const IGGtRegWriteIo io = {p, &rawStore, &load};
        IGGtRegWriteResult result = {};
        return igGtRegWriteAccepted(igGtRegWrite32(&io, 0x1000000ull, reg, value, &result));
    }
    IGGtMocsIo io() { return {this, &load, &store}; }
    void prepared()
    {
        const IGGtMocsIo callbacks = io();
        checkU32("prepare fixture", igGtMocsPrepare(&callbacks, true, &state), IG_GTM_OK);
    }
    void applied()
    {
        prepared();
        const IGGtMocsIo callbacks = io();
        checkU32("apply fixture", igGtMocsApplyCommand(&callbacks, true, &state), IG_GTM_OK);
        clearLog();
    }
};

static void op(const Fixture &f, std::size_t n, char kind, IGU32 reg, IGU32 value)
{
    check("journal item exists", n < f.ops.size());
    if (n >= f.ops.size()) return;
    check("journal kind", f.ops[n].kind == kind);
    checkU32("journal register", f.ops[n].reg, reg);
    checkU32("journal value", f.ops[n].value, value);
}

static void geometry()
{
    std::printf("\n1. UC3 registers, odd L3 lane, encodings and semantic rows\n");
    checkU32("global UC3", igGtMocsGlobalReg(3u), 0x400Cu);
    checkU32("L3 UC3 register", igGtMocsL3Reg(3u), 0xB024u);
    checkU32("odd lane is high", igGtMocsL3Lane(0x0010ABCDu, 3u), 0x10u);
    checkU32("even lane is low", igGtMocsL3Lane(0x0010ABCDu, 2u), 0xABCDu);
    checkU32("last global index", igGtMocsGlobalReg(63u), 0x40FCu);
    checkU32("last L3 pair", igGtMocsL3Reg(63u), 0xB09Cu);
    checkU32("index 64 refused", igGtMocsGlobalReg(64u), 0xFFFFFFFFu);
    checkU32("invalid L3 index refused", igGtMocsL3Reg(0xFFFFFFFFu), 0xFFFFFFFFu);
    checkU32("invalid lane refused", igGtMocsL3Lane(0u, 64u), 0xFFFFFFFFu);
    checkU32("CMD register", igGtMocsCommandReg(), 0x220C4u);
    checkU32("BLIT register", igGtMocsBlitReg(), 0x22204u);
    checkU32("index 3 shifts to MOCS value 6 in both CMD fields", igGtMocsCommandFields(), 0x306u);
    checkU32("masked CMD store", igGtMocsCommandWord(0x306u), 0x3FFF0306u);
    checkU32("BLIT unrelated bits preserved", igGtMocsBlitWord(0xA5A5F1E3u), 0xA5A58686u);
    checkU32("CMD restore ignores sampled enable half", igGtMocsCommandWord(0xBEEF8123u), 0x3FFF0123u);
    const IGGtRegSemantics *cmd = igGtRegSemanticsForMmio(0x220C4u, 32u, 0x1000000ull);
    const IGGtRegSemantics *blit = igGtRegSemanticsForMmio(0x22204u, 32u, 0x1000000ull);
    check("CMD classified masked", cmd && cmd->kind == IG_GTRS_KIND_MASKED && cmd->verify == IG_GTRS_VERIFY_MASKED_FIELD);
    check("BLIT stopped restore classified plain", blit && blit->kind == IG_GTRS_KIND_PLAIN && blit->verify == IG_GTRS_VERIFY_READBACK_EQUAL);
    check("global MOCS never writable", !igGtRegSemanticsForMmio(0x400Cu, 32u, 0x1000000ull));
    check("global L3 table never writable", !igGtRegSemanticsForMmio(0xB024u, 32u, 0x1000000ull));
    Fixture f;
    check("generic writer refuses global MOCS", !Fixture::store(&f, 0x400Cu, 5u));
    check("generic writer refuses global L3", !Fixture::store(&f, 0xB024u, 0x10u));
    check("refused global writes have no I/O", f.ops.empty());
}

static void preparation()
{
    std::printf("\n2. stable cold capture and stage-2 no-store/no-restore behavior\n");
    Fixture f;
    f.prepared();
    checkU32("capture reads exactly two snapshots", f.reads, 8u);
    checkU32("capture never writes", f.writes, 0u);
    for (std::size_t i = 0; i < 2; ++i) {
        op(f, i * 4, 'R', 0x400Cu, 5u);
        op(f, i * 4 + 1, 'R', 0xB024u, 0x00100030u);
        op(f, i * 4 + 2, 'R', 0x220C4u, 0xBEEF8123u);
        op(f, i * 4 + 3, 'R', 0x22204u, 0xA5A5F1E3u);
    }
    check("valid snapshot, no changed state", f.state.valid && !igGtMocsNeedsRestore(&f.state) && !igGtMocsReady(&f.state));
    checkU32("saved CMD", f.state.saved.command, 0xBEEF8123u);
    checkU32("saved BLIT", f.state.saved.blit, 0xA5A5F1E3u);
    f.clearLog();
    checkU32("stage 2 cleanup needs no hardware proof", igGtMocsRestore(nullptr, false, false, false, &f.state), IG_GTM_OK);
    check("stage 2 cleanup does no I/O", f.ops.empty());
    const IGGtMocsIo io = f.io();
    checkU32("cannot silently replace snapshot", igGtMocsPrepare(&io, true, &f.state), IG_GTM_BAD_STATE);
    check("second capture does no I/O", f.ops.empty());
}

static void captureRefusals()
{
    std::printf("\n3. unavailable, stale and mismatched inheritance refuses before stores\n");
    for (IGU32 nth = 1u; nth <= 8u; ++nth) {
        Fixture f;
        f.overrideRead = nth; f.overrideValue = 0xFFFFFFFFu;
        const IGGtMocsIo io = f.io();
        checkU32("all-ones snapshot refused", igGtMocsPrepare(&io, true, &f.state), IG_GTM_UNAVAILABLE);
        check("unavailable capture publishes no valid state", !f.state.valid && !igGtMocsNeedsRestore(&f.state));
        checkU32("unavailable capture writes nothing", f.writes, 0u);
    }
    for (IGU32 nth : {5u, 6u, 7u, 8u}) {
        Fixture f;
        f.overrideRead = nth; f.overrideValue = 0u;
        const IGGtMocsIo io = f.io();
        checkU32("changed second snapshot refused", igGtMocsPrepare(&io, true, &f.state), IG_GTM_UNSTABLE);
        check("stale capture has no restore obligation", !igGtMocsNeedsRestore(&f.state));
        checkU32("stale capture writes nothing", f.writes, 0u);
    }
    Fixture control;
    control.control = 4u;
    IGGtMocsIo io = control.io();
    checkU32("wrong UC control refused", igGtMocsPrepare(&io, true, &control.state), IG_GTM_WRONG_CONTROL);
    Fixture lane;
    lane.l3 = 0x00300010u; // low lane looks UC, requested high lane is WB
    io = lane.io();
    checkU32("wrong high lane refused", igGtMocsPrepare(&io, true, &lane.state), IG_GTM_WRONG_L3CC);
    Fixture other;
    other.l3 = 0x0010FFFFu;
    other.prepared();
    check("unrelated low lane does not define UC3", other.state.valid);
    Fixture unowned;
    io = unowned.io();
    checkU32("unowned capture refused", igGtMocsPrepare(&io, false, &unowned.state), IG_GTM_NOT_OWNED);
    check("ownership refusal precedes reads", unowned.ops.empty());
    checkU32("null callbacks refused", igGtMocsPrepare(nullptr, true, &unowned.state), IG_GTM_BAD_IO);
}

static void application()
{
    std::printf("\n4. command default uses semantic store with pre-store obligation\n");
    Fixture f;
    f.prepared(); f.clearLog();
    const IGGtMocsIo io = f.io();
    checkU32("apply command", igGtMocsApplyCommand(&io, true, &f.state), IG_GTM_OK);
    checkU32("one command write only", f.writes, 1u);
    op(f, 8u, 'W', 0x220C4u, 0x3FFF0306u);
    check("restore obligation predates command store", f.ops.size() > 8u && f.ops[8].cmdDirty && !f.ops[8].blitDirty);
    checkU32("unrelated CMD low-half bit preserved", f.command, 0xBEEF8306u);
    checkU32("BLIT is not directly programmed during setup", f.blit, 0xA5A5F1E3u);
    check("applied state ready", igGtMocsReady(&f.state) && igGtMocsNeedsRestore(&f.state));
    checkU32("global MOCS unchanged", f.control, 5u);
    checkU32("global L3 unchanged", f.l3, 0x00100030u);
    check("no unexpected register", !f.unexpected);

    for (IGU32 failure = 0u; failure < 3u; ++failure) {
        Fixture bad;
        bad.prepared(); bad.clearLog();
        if (!failure) bad.failWrite = 1u;
        else { bad.overrideRead = failure == 1u ? 9u : 10u; bad.overrideValue = 0u; }
        const IGGtMocsIo badIo = bad.io();
        checkU32("failed command application classified", igGtMocsApplyCommand(&badIo, true, &bad.state),
             failure == 2u ? IG_GTM_READBACK_FAILED : IG_GTM_STORE_FAILED);
        check("failed attempt still needs restore", bad.state.commandAttempted && !bad.state.commandReady);
        bad.clearLog();
        checkU32("failed setup not retried", igGtMocsApplyCommand(&badIo, true, &bad.state), IG_GTM_BAD_STATE);
        check("no second programming attempt", bad.ops.empty());
        checkU32("failed first store can restore under stopped proof", igGtMocsRestore(&badIo, true, true, true, &bad.state), IG_GTM_OK);
        checkU32("only command default restored", bad.writes, 1u);
        checkU32("original command fields restored", bad.command, 0xBEEF8123u);
    }
    Fixture changed;
    changed.prepared(); changed.clearLog(); changed.blit ^= 1u;
    const IGGtMocsIo changedIo = changed.io();
    checkU32("changed cold engine sample refused", igGtMocsApplyCommand(&changedIo, true, &changed.state), IG_GTM_SNAPSHOT_CHANGED);
    check("changed snapshot did not become a store", !changed.state.commandAttempted && changed.writes == 0u);
    for (IGU32 failure = 0u; failure < 3u; ++failure) {
        Fixture bad; bad.prepared(); bad.clearLog();
        if (failure == 0u) bad.control = 4u;
        if (failure == 1u) { bad.overrideRead = 5u; bad.overrideValue = 4u; }
        if (failure == 2u) { bad.overrideRead = 2u; bad.overrideValue = 0xFFFFFFFFu; }
        const IGGtMocsIo badIo = bad.io();
        checkU32("apply revalidates inherited UC before any store", igGtMocsApplyCommand(&badIo, true, &bad.state),
             failure == 0u ? IG_GTM_WRONG_CONTROL : failure == 1u ? IG_GTM_UNSTABLE : IG_GTM_UNAVAILABLE);
        check("refused revalidation has no attempted change", !bad.state.commandAttempted && !bad.writes);
    }
}

static const IGU32 kBarrier[14] = {
    0x02800101u, 0x13254002u, 0xD0u, 0u, 0u,
    0x11020001u, 0x4248u, 1u, 0x0E01C003u, 0u, 0x4248u, 0u, 0u, 0x02800100u,
};

static void expectedPacket(IGU32 *out)
{
    for (IGU32 i = 0u; i < 14u; ++i) out[i] = kBarrier[i];
    out[14] = 0u; out[15] = 0x11000001u; out[16] = 0x22204u;
    out[17] = 0xA5A58686u; out[18] = 0u;
    for (IGU32 i = 0u; i < 14u; ++i) out[19u + i] = kBarrier[i];
    out[33] = 0x18800101u; out[34] = 0x18000u; out[35] = 0u;
}

static void poison(IGU32 *ring) { for (IGU32 i = 0u; i < 1040u; ++i) ring[i] = 0xA5A5A5A5u; }
static bool untouched(const IGU32 *ring)
{
    for (IGU32 i = 0u; i < 1040u; ++i) if (ring[i] != 0xA5A5A5A5u) return false;
    return true;
}

static void dispatch()
{
    std::printf("\n5. fresh inheritance and atomic barrier/LRI/BB_START ring prefix\n");
    Fixture f; f.applied();
    const IGGtMocsIo io = f.io();
    checkU32("fresh inherited UC before dispatch", igGtMocsValidateDispatch(&io, true, &f.state), IG_GTM_OK);
    checkU32("dispatch inheritance read count", f.reads, 4u);
    checkU32("dispatch inheritance makes no stores", f.writes, 0u);
    f.clearLog(); f.overrideRead = 3u; f.overrideValue = 4u;
    checkU32("stale global control blocks dispatch", igGtMocsValidateDispatch(&io, true, &f.state), IG_GTM_UNSTABLE);
    f.clearLog(); f.l3 = 0x00300010u;
    checkU32("changed UC lane blocks dispatch", igGtMocsValidateDispatch(&io, true, &f.state), IG_GTM_WRONG_L3CC);
    f.l3 = 0x00101234u; f.clearLog();
    checkU32("stable unrelated L3 lane permitted", igGtMocsValidateDispatch(&io, true, &f.state), IG_GTM_OK);
    f.clearLog();
    checkU32("disabled queue cannot dispatch", igGtMocsValidateDispatch(&io, false, &f.state), IG_GTM_BAD_STATE);
    check("disabled queue causes no reads", f.ops.empty());

    IGU32 ring[1040], expected[36]; expectedPacket(expected);
    for (IGU32 start : {0u, 4088u}) {
        poison(ring);
        IGU32 cache = 99u, batch = 99u, tail = 99u;
        checkU32("prefixed ring write", igGtdWriteBcs0MocsBatchStartToRing(ring, 1024u, start, start,
             0x18000ull, &f.state, &cache, &batch, &tail), IG_GTR_RING_OK);
        checkU32("prefix composed", cache, IG_GTM_OK);
        checkU32("existing BB_START composed", batch, IG_GTQ_BATCH_OK);
        checkU32("144-byte tail movement", tail, start == 0u ? 144u : 136u);
        for (IGU32 i = 0u; i < 36u; ++i)
            checkU32("source-backed ordered packet word", ring[(start / 4u + i) % 1024u], expected[i]);
        bool rest = true;
        for (IGU32 i = 0u; i < 1040u; ++i) {
            const IGU32 relative = (i + 1024u - start / 4u) % 1024u;
            if (i >= 1024u || relative >= 36u) rest = rest && ring[i] == 0xA5A5A5A5u;
        }
        check("ring remainder and guard preserved", rest);
    }
    check("composing DMA does not itself mark BLIT executed", !f.state.blitMayHaveRun && f.ops.empty());

    //  The live path's layout (2026-12-03). submitBatch() used to carry the
    //  tail, which is the start == 4088 shape above generalised: with a real
    //  4096-byte ring and this 144-byte packet, the 29th consecutive
    //  submission is the first whose packet does not fit before the ring end.
    //  That arithmetic is pinned here from bare literals, then the policy that
    //  replaces it: every submission composed at offset 0 is contiguous.
    {
        IGU32 carried = 0u, firstSplit = 0u;
        for (IGU32 n = 1u; n <= 64u && firstSplit == 0u; ++n) {
            if (!igGtdPacketContiguous(4096u, carried, 144u)) firstSplit = n;
            carried = (carried + 144u) % 4096u;
        }
        checkU32("a carried tail first splits a packet on submission 29", firstSplit, 29u);
        check("28 packets end at byte 4032", igGtdPacketContiguous(4096u, 27u * 144u, 144u));
        check("the 29th would start at 4032 and need 4176", !igGtdPacketContiguous(4096u, 4032u, 144u));
        check("a packet ending exactly at the ring end is contiguous", igGtdPacketContiguous(4096u, 3952u, 144u));
        check("one byte past is not", !igGtdPacketContiguous(4096u, 3956u, 144u));
        check("an empty packet is not a packet", !igGtdPacketContiguous(4096u, 0u, 0u));
        check("a start at the ring end is refused", !igGtdPacketContiguous(4096u, 4096u, 8u));
        check("a packet larger than the ring is refused", !igGtdPacketContiguous(4096u, 0u, 4104u));
        check("start + length cannot wrap 32 bits", !igGtdPacketContiguous(4096u, 4088u, 0xFFFFFFF8u));
        checkU32("the policy start is offset 0", IG_GTD_SUBMIT_RING_START_POLICY_0, 0u);
        bool every = true;
        for (IGU32 n = 0u; n < 100u; ++n) {
            poison(ring);
            IGU32 c2 = 99u, b2 = 99u, t2 = 99u;
            every = every && igGtdWriteBcs0MocsBatchStartToRing(ring, 1024u,
                IG_GTD_SUBMIT_RING_START_POLICY_0, IG_GTD_SUBMIT_RING_START_POLICY_0,
                0x18000ull, &f.state, &c2, &b2, &t2) == IG_GTR_RING_OK;
            every = every && t2 == 144u &&
                    igGtdPacketContiguous(4096u, IG_GTD_SUBMIT_RING_START_POLICY_0, t2);
            for (IGU32 i = 0u; i < 36u; ++i) every = every && ring[i] == expected[i];
            for (IGU32 i = 36u; i < 1040u; ++i) every = every && ring[i] == 0xA5A5A5A5u;
        }
        check("100 submissions at the policy start: same 36 dwords at 0, tail 144, nothing else written", every);
    }
    IGU32 cache, batch, tail;
    poison(ring);
    checkU32("exact free capacity accepted", igGtdWriteBcs0MocsBatchStartToRing(ring, 1024u, 208u, 0u,
         0x18000ull, &f.state, &cache, &batch, &tail), IG_GTR_RING_OK);
    poison(ring);
    checkU32("eight bytes short capacity refused", igGtdWriteBcs0MocsBatchStartToRing(ring, 1024u, 200u, 0u,
         0x18000ull, &f.state, &cache, &batch, &tail), IG_GTR_RING_NOT_ADMISSIBLE);
    check("capacity refusal atomic", untouched(ring)); checkU32("capacity refusal tail", tail, 0u);
    checkU32("bad batch address refused after local prefix", igGtdWriteBcs0MocsBatchStartToRing(ring, 1024u, 0u, 0u,
         0x18002ull, &f.state, &cache, &batch, &tail), IG_GTR_RING_EMPTY_PAYLOAD);
    checkU32("batch refusal propagated", batch, IG_GTQ_BATCH_ADDR_UNALIGNED);
    check("batch refusal atomic", untouched(ring));
    f.state.commandReady = false;
    checkU32("unready cache refuses ring write", igGtdWriteBcs0MocsBatchStartToRing(ring, 1024u, 0u, 0u,
         0x18000ull, &f.state, &cache, &batch, &tail), IG_GTR_RING_EMPTY_PAYLOAD);
    checkU32("cache refusal propagated", cache, IG_GTM_BAD_STATE);
    check("cache refusal atomic", untouched(ring));
    check("unready state cannot mark dispatch", !igGtMocsNoteDispatch(&f.state));
    f.state.commandReady = true;
    IGU32 written = 99u;
    checkU32("short prefix refused", igGtMocsWriteBlitPrefix(ring, 32u, &f.state, &written), IG_GTM_SHORT_SPAN);
    checkU32("short prefix reports zero", written, 0u); check("short prefix atomic", untouched(ring));
    check("dispatch obligation recorded before load", igGtMocsNoteDispatch(&f.state) && f.state.blitMayHaveRun);
}

static void restoration()
{
    std::printf("\n6. stopped-engine restoration, reset loss and sticky uncertainty\n");
    for (IGU32 mask = 0u; mask < 7u; ++mask) {
        Fixture f; f.applied(); igGtMocsNoteDispatch(&f.state);
        const IGGtMocsIo io = f.io();
        checkU32("incomplete teardown proof refused", igGtMocsRestore(&io, (mask & 1u) != 0u,
             (mask & 2u) != 0u, (mask & 4u) != 0u, &f.state), IG_GTM_UNSAFE_RESTORE);
        check("unsafe restore has no I/O and retains obligations", f.ops.empty() && f.state.commandAttempted && f.state.blitMayHaveRun);
    }
    for (bool reset : {false, true}) {
        Fixture f; f.applied(); igGtMocsNoteDispatch(&f.state);
        f.blit = reset ? 0u : 0xA5A58686u;
        if (reset) f.command = 0u;
        const IGGtMocsIo io = f.io();
        checkU32("restore under stopped proof", igGtMocsRestore(&io, true, true, true, &f.state),
             reset ? IG_GTM_RESTORE_UNCERTAIN : IG_GTM_OK);
        // A reset that loses unrelated CMD bit 15 cannot be repaired by writing
        // reserved bits: fail closed instead of claiming the old sample restored.
        if (reset) {
            check("reset mismatch quarantined", f.state.restoreUncertain && f.state.commandAttempted);
        } else {
            checkU32("BLIT exact old value", f.blit, 0xA5A5F1E3u);
            checkU32("CMD old value", f.command, 0xBEEF8123u);
            op(f, 0u, 'W', 0x22204u, 0xA5A5F1E3u);
            op(f, 3u, 'W', 0x220C4u, 0x3FFF0123u);
            check("obligations clear only after accepted readbacks", !igGtMocsNeedsRestore(&f.state) && !f.state.valid && !igGtMocsReady(&f.state));
        }
        check("restore never touches global tables", f.control == 5u && f.l3 == 0x00100030u && !f.unexpected);
    }
    for (IGU32 failed = 1u; failed <= 2u; ++failed) {
        Fixture f; f.applied(); igGtMocsNoteDispatch(&f.state);
        f.blit = 0xA5A58686u; f.failWrite = failed;
        const IGGtMocsIo io = f.io();
        checkU32("restore failure quarantined", igGtMocsRestore(&io, true, true, true, &f.state), IG_GTM_RESTORE_UNCERTAIN);
        check("uncertainty sticky", f.state.restoreUncertain && !f.state.commandReady && f.state.commandAttempted);
        check("only verified BLIT restoration clears its flag", f.state.blitMayHaveRun == (failed == 1u));
        f.clearLog();
        checkU32("uncertain restore not replayed", igGtMocsRestore(&io, true, true, true, &f.state), IG_GTM_RESTORE_UNCERTAIN);
        check("quarantine repeats no I/O", f.ops.empty());
    }
    Fixture reset;
    reset.command = 0x123u; // reserved CMD bits are zero
    reset.applied(); igGtMocsNoteDispatch(&reset.state);
    reset.command = reset.blit = 0u;
    const IGGtMocsIo resetIo = reset.io();
    checkU32("reset-lost defaults restore without replay", igGtMocsRestore(&resetIo, true, true, true, &reset.state), IG_GTM_OK);
    checkU32("reset restore command fields", reset.command, 0x123u);
    checkU32("reset restore blit snapshot", reset.blit, 0xA5A5F1E3u);
    checkU32("reset recovery emits only two cache stores", reset.writes, 2u);
    check("reset restoration leaves dispatch disabled", !igGtMocsReady(&reset.state));
    Fixture unreadable;
    unreadable.applied(); igGtMocsNoteDispatch(&unreadable.state);
    unreadable.overrideRead = 1u; unreadable.overrideValue = 0xFFFFFFFFu;
    const IGGtMocsIo unreadableIo = unreadable.io();
    checkU32("unavailable restore readback quarantines", igGtMocsRestore(&unreadableIo, true, true, true, &unreadable.state), IG_GTM_RESTORE_UNCERTAIN);
    check("unavailable restore retains both obligations", unreadable.state.commandAttempted && unreadable.state.blitMayHaveRun && unreadable.state.restoreUncertain);
    Fixture dirty; dirty.applied();
    checkU32("unsubmitted dirty engine still needs stop proof",
         igGtMocsReleasePrecheck(&dirty.state, IG_GTTD_PRE_RELEASE_UNSUBMITTED), IG_GTTD_PRE_STOP_AND_SAMPLE);
    check("unsubmitted dirty engine cannot skip idle proof",
          !igGtTeardownMayRelease(igGtMocsReleasePrecheck(&dirty.state, IG_GTTD_PRE_RELEASE_UNSUBMITTED), IG_GTTD_IDLE_NOT_ATTEMPTED));
    for (IGU32 pre = 0u; pre <= IG_GTTD_PRE_LIMIT; ++pre) {
        if (pre == IG_GTTD_PRE_RELEASE_UNSUBMITTED) continue;
        checkU32("other teardown verdicts preserved", igGtMocsReleasePrecheck(&dirty.state, pre), pre);
    }
}

static void experimentalBootstrap()
{
    std::printf("\n7. experimental cache profile and ownership prerequisites\n");
    for (IGU32 stage=1; stage<=5; ++stage) {
        check("headless mode is stage 2 only",igGtExperimentalCacheAllowed(stage,1)==(stage==2));
        check("firmware-display mode is stages 2 through 4",
              igGtExperimentalCacheAllowed(stage,2)==(stage>=2 && stage<=4));
        check("unknown modes are refused",!igGtExperimentalCacheAllowed(stage,3));
    }
    checkU32("PAT 3 UC",IG_GTEX_CACHE_TARGET[0],0u);
    checkU32("MOCS 3 UC",IG_GTEX_CACHE_TARGET[1],0x05u);
    checkU32("L3 MOCS 3 UC preserves neighboring lane",IG_GTEX_CACHE_TARGET[2],0x00100013u);
    check("GuC must be in reset",igGtExperimentalGucInReset(1u));
    check("live GuC refused",!igGtExperimentalGucInReset(0x80000000u));
    check("unreadable GuC refused",!igGtExperimentalGucInReset(~0u));
    check("initial cold ring accepted",igGtExperimentalColdRing(0,0x200,0,0,0,0));
    check("configured ring refused",!igGtExperimentalColdRing(1,0x200,0,0,0,0));
    check("busy engine refused",!igGtExperimentalColdRing(0,0,0,0,0,0));
    check("ring mode configured refused",!igGtExperimentalColdRing(0,0x200,8,0,0,0));
    check("queued work refused even when idle",!igGtExperimentalColdRing(0,0x200,0,0,8,0));
    check("active execlist refused even with empty ring",!igGtExperimentalColdRing(0,0x200,0,0,0,0x4000));
    check("all-ones MMIO samples refused",!igGtExperimentalColdRing(0,0x200,0,0,0,~0u));
}

static void experimentalTransaction()
{
    std::printf("\n8. experimental cache transaction journals partial writes\n");
    struct Fixture {
        IGU32 words[3] = {3u,0x31u,0x00170013u};
        IGU32 refuseAfterStore = 3u;
        std::vector<IGU32> stores;
    } f;
    const IGGtExperimentalCacheIo io={&f,
        [](void *context, IGU32 offset)->IGU32 {
            auto &state=*static_cast<Fixture *>(context);
            for (IGU32 i=0; i<IG_GTEX_CACHE_COUNT; ++i)
                if (IG_GTEX_CACHE_REGS[i]==offset) return state.words[i];
            return ~0u;
        },
        [](void *context, IGU32 index, bool restore)->bool {
            auto &state=*static_cast<Fixture *>(context);
            state.stores.push_back(index+(restore ? 16u : 0u));
            state.words[index]=restore ? IG_GTEX_FIRMWARE[index] : IG_GTEX_CACHE_TARGET[index];
            return index!=state.refuseAfterStore || restore;
        }};
    IGU32 pending=0;
    f.refuseAfterStore=1;
    check("failed issued store is journaled",igGtExperimentalCacheApply(io,pending)==
          IGGtExperimentalCacheVerdict::writeUnverified && pending==3);
    check("partial apply restores both attempted words",igGtExperimentalCacheRestore(io,pending));
    check("partial apply leaves third word alone and restores in reverse",
          f.stores==std::vector<IGU32>({0,1,17,16}));

    f=Fixture{};
    check("complete apply records all three words",igGtExperimentalCacheApply(io,pending)==
          IGGtExperimentalCacheVerdict::applied && pending==7);
    f.words[1]=0x777u;
    check("foreign cache word prevents verified restore",!igGtExperimentalCacheRestore(io,pending));
    check("foreign cache word stays intact while others restore",
          f.words[1]==0x777u && pending==2 && f.stores==std::vector<IGU32>({0,1,2,18,16}));
    f.words[1]=IG_GTEX_FIRMWARE[1];
    check("already-restored word consumes obligation without a store",
          igGtExperimentalCacheRestore(io,pending) && f.stores.size()==5);

    f=Fixture{};
    f.words[1]=0x777u;
    check("snapshot drift refuses before touching changed word",igGtExperimentalCacheApply(io,pending)==
          IGGtExperimentalCacheVerdict::snapshotChanged && pending==1);
    check("snapshot-drift rollback",igGtExperimentalCacheRestore(io,pending) &&
          f.stores==std::vector<IGU32>({0,16}));
}

int main()
{
    geometry(); preparation(); captureRefusals(); application(); dispatch(); restoration();
    experimentalBootstrap();
    experimentalTransaction();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
