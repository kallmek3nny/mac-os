//
//  test_intel_gt_render_context.cpp -- drives phase0-kext/IntelGtRenderContext.hpp,
//  the Tiger Lake Gen12 RCS0 logical-ring-context register-state list.
//
//  WHAT THIS SUITE CAN AND CANNOT ESTABLISH
//  ----------------------------------------
//  The expected layout below is a SECOND transcription of gen12_rcs_offsets
//  (reference/i915/intel_lrc.c:453-547) in bare literals, not a call back into
//  the header's own tables: edit a header table and these literals stay put. A
//  green run says the composed list matches that table slot for slot, the
//  cited init values land in the slots intel_lrc_reg.h and lrc_ring_*() name,
//  and every refusal leaves the caller's span untouched. It says nothing about
//  whether Tiger Lake accepts the image: nothing in this tree has submitted to
//  RCS0.
//
//  Section 4 is the negative control. Each walker sections 3 and 5 rely on is
//  fed a deliberately corrupted image and must report exactly that corruption,
//  so a walker that always answers zero cannot keep those sections green.
//
//  UNKNOWN values (R_PWR_CLK_STATE at slot 0x43, the workaround batch pointers
//  at 0x13/0x15/0x17) are expected ZERO only because the header leaves them
//  zero. That is a statement about the header, not about the hardware.
//
#include <cstdio>
#include <cstring>
#include "IntelGtRenderContext.hpp"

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

static void checkU64(const char *label, IGU64 got, IGU64 want)
{
    ++gChecks;
    if (got != want) {
        ++gFailures;
        std::printf("  FAIL %s: got 0x%016llX want 0x%016llX\n",
                    label, (unsigned long long)got, (unsigned long long)want);
    }
}

static const IGU32 kPageDwords  = 1024u;          // one 4 KiB state page
static const IGU32 kGuardDwords = 8u;
static const IGU32 kSpanDwords  = 1024u + 8u;
static const IGU32 kPoison      = 0xA5A5A5A5u;
static const IGU32 kRcsBase     = 0x00002000u;    // RENDER_RING_BASE
static const IGU32 kBltBase     = 0x00022000u;    // BLT_RING_BASE

static IGU32 gPage[1024u + 8u];
static IGU32 gCopy[1024u + 8u];

static void poison(IGU32 *span, IGU32 count)
{
    for (IGU32 i = 0u; i < count; ++i) span[i] = kPoison;
}

static IGU32 poisonCount(const IGU32 *span, IGU32 from, IGU32 to)
{
    IGU32 n = 0u;
    for (IGU32 i = from; i < to; ++i) {
        if (span[i] == kPoison) ++n;
    }
    return n;
}

static IGU32 nonZeroCount(const IGU32 *span, IGU32 from, IGU32 to)
{
    IGU32 n = 0u;
    for (IGU32 i = from; i < to; ++i) {
        if (span[i] != 0u) ++n;
    }
    return n;
}

// ---------------------------------------------------------------------------
// Second transcription of gen12_rcs_offsets, reference/i915/intel_lrc.c.
// ---------------------------------------------------------------------------
struct PairBlock { IGU32 headerSlot; IGU32 pairs; IGU32 header; IGU32 line; };
static const PairBlock kPairBlocks[5] = {
    { 0x01u, 13u, 0x11081019u, 455u },  // LRI(13, POSTED)
    { 0x21u,  9u, 0x11081011u, 471u },  // LRI(9, POSTED)
    { 0x34u,  3u, 0x11081005u, 482u },  // LRI(3, POSTED)
    { 0x41u,  1u, 0x11080001u, 488u },  // LRI(1, 0): no FORCE_POSTED
    { 0x51u, 51u, 0x11081065u, 492u },  // LRI(51, POSTED)
};

struct NopRun { IGU32 firstSlot; IGU32 count; IGU32 line; };
static const NopRun kNopRuns[5] = {
    { 0x00u,  1u, 454u },  // NOP(1)
    { 0x1Cu,  5u, 470u },  // NOP(5)
    { 0x3Bu,  6u, 487u },  // NOP(6)
    { 0x44u, 13u, 490u },  // NOP(3 + 9 + 1)
    { 0xB8u,  1u, 544u },  // NOP(1), then END at :546
};

static const IGU32 kRcsOffsets[77] = {
    // :456-468
    0x244u, 0x034u, 0x030u, 0x038u, 0x03Cu, 0x168u, 0x140u,
    0x110u, 0x1C0u, 0x1C4u, 0x1C8u, 0x180u, 0x2B4u,
    // :472-480
    0x3A8u, 0x28Cu, 0x288u, 0x284u, 0x280u, 0x27Cu, 0x278u, 0x274u, 0x270u,
    // :483-485
    0x1B0u, 0x5A8u, 0x5ACu,
    // :489
    0x0C8u,
    // :493-543
    0x588u, 0x588u, 0x588u, 0x588u, 0x588u, 0x588u,
    0x028u, 0x09Cu, 0x0C0u, 0x178u, 0x17Cu, 0x358u, 0x170u,
    0x150u, 0x154u, 0x158u, 0x41Cu,
    0x600u, 0x604u, 0x608u, 0x60Cu, 0x610u, 0x614u, 0x618u, 0x61Cu,
    0x620u, 0x624u, 0x628u, 0x62Cu, 0x630u, 0x634u, 0x638u, 0x63Cu,
    0x640u, 0x644u, 0x648u, 0x64Cu, 0x650u, 0x654u, 0x658u, 0x65Cu,
    0x660u, 0x664u, 0x668u, 0x66Cu, 0x670u, 0x674u, 0x678u, 0x67Cu,
    0x068u, 0x084u,
};

struct SlotValue { IGU32 slot; IGU32 value; };

static const IGU64 kPml4[1]          = { 0x0000001234567000ull };
static const IGU64 kPml4Unaligned[1] = { 0x0000001234567008ull };
static const IGU64 kPml4High[1]      = { 0x0000400000000000ull };
static const IGU64 kPdps[4] = {
    0x0000000011111000ull, 0x0000000122222000ull,
    0x0000000233333000ull, 0x0000000344444000ull,
};

// Every non-zero value slot of the inhibited legacy64 image in section 3.
static const SlotValue kInhibitedValues[6] = {
    { 0x03u, 0x00090009u },  // CTX_CONTEXT_CONTROL, restore inhibited
    { 0x09u, 0x00ABC000u },  // CTX_RING_START
    { 0x0Bu, 0x00000001u },  // CTX_RING_CTL, one page, valid
    { 0x31u, 0x00000012u },  // CTX_PDP0_UDW <- PML4 upper (ASSIGN_CTX_PML4)
    { 0x33u, 0x34567000u },  // CTX_PDP0_LDW <- PML4 lower
    { 0x61u, 0x01000000u },  // RING_MI_MODE: masked clear of STOP_RING
};

// The same six plus one entry naming an OFFSET slot: a test-side mistake.
static const SlotValue kInhibitedPlusBogus[7] = {
    { 0x03u, 0x00090009u }, { 0x09u, 0x00ABC000u }, { 0x0Bu, 0x00000001u },
    { 0x31u, 0x00000012u }, { 0x33u, 0x34567000u }, { 0x61u, 0x01000000u },
    { 0x60u, 0x0000209Cu },
};

// Every non-zero value slot of the restore-allowed legacy32 image, section 5.
static const SlotValue kLegacy32Values[13] = {
    { 0x03u, 0x00090008u },  // CTX_CONTEXT_CONTROL, restore allowed
    { 0x05u, 0x00000020u },  // CTX_RING_HEAD
    { 0x07u, 0x00000018u },  // CTX_RING_TAIL
    { 0x09u, 0x00100000u },  // CTX_RING_START
    { 0x0Bu, 0x00001001u },  // CTX_RING_CTL, two pages, valid
    { 0x25u, 0x00000003u },  // CTX_PDP3_UDW
    { 0x27u, 0x44444000u },  // CTX_PDP3_LDW
    { 0x29u, 0x00000002u },  // CTX_PDP2_UDW
    { 0x2Bu, 0x33333000u },  // CTX_PDP2_LDW
    { 0x2Du, 0x00000001u },  // CTX_PDP1_UDW
    { 0x2Fu, 0x22222000u },  // CTX_PDP1_LDW
    { 0x33u, 0x11111000u },  // CTX_PDP0_LDW (PDP0_UDW stays zero)
    { 0x61u, 0x01000000u },  // RING_MI_MODE
};

// Offset slots that differ from base + the transcription.
static IGU32 offsetMismatches(const IGU32 *page, IGU32 base, bool verbose)
{
    IGU32 bad = 0u;
    IGU32 k = 0u;
    for (IGU32 b = 0u; b < 5u; ++b) {
        for (IGU32 p = 0u; p < kPairBlocks[b].pairs; ++p, ++k) {
            const IGU32 slot = kPairBlocks[b].headerSlot + 1u + p * 2u;
            const IGU32 want = base + kRcsOffsets[k];
            if (page[slot] != want) {
                ++bad;
                if (verbose) {
                    std::printf("    offset slot 0x%02X (block at :%u): got 0x%08X want 0x%08X\n",
                                (unsigned)slot, (unsigned)kPairBlocks[b].line,
                                (unsigned)page[slot], (unsigned)want);
                }
            }
        }
    }
    return bad;
}

// LRI headers that differ from the table, plus NOP slots that are not MI_NOOP.
static IGU32 framingMismatches(const IGU32 *page, bool verbose)
{
    IGU32 bad = 0u;
    for (IGU32 b = 0u; b < 5u; ++b) {
        const IGU32 slot = kPairBlocks[b].headerSlot;
        if (page[slot] != kPairBlocks[b].header) {
            ++bad;
            if (verbose) {
                std::printf("    header slot 0x%02X (:%u): got 0x%08X want 0x%08X\n",
                            (unsigned)slot, (unsigned)kPairBlocks[b].line,
                            (unsigned)page[slot], (unsigned)kPairBlocks[b].header);
            }
        }
    }
    for (IGU32 r = 0u; r < 5u; ++r) {
        for (IGU32 i = 0u; i < kNopRuns[r].count; ++i) {
            const IGU32 slot = kNopRuns[r].firstSlot + i;
            if (page[slot] != 0u) {
                ++bad;
                if (verbose) {
                    std::printf("    NOP slot 0x%02X (:%u): got 0x%08X want 0x00000000\n",
                                (unsigned)slot, (unsigned)kNopRuns[r].line,
                                (unsigned)page[slot]);
                }
            }
        }
    }
    return bad;
}

// Value slots that differ from want[] (zero where want[] is silent). An entry
// in want[] that names no value slot is itself counted as one mismatch.
static IGU32 valueMismatches(const IGU32 *page, const SlotValue *want,
                             IGU32 wantCount, bool verbose)
{
    IGU32 bad = 0u;
    IGU32 matched = 0u;
    for (IGU32 b = 0u; b < 5u; ++b) {
        for (IGU32 p = 0u; p < kPairBlocks[b].pairs; ++p) {
            const IGU32 slot = kPairBlocks[b].headerSlot + 2u + p * 2u;
            IGU32 expect = 0u;
            for (IGU32 i = 0u; i < wantCount; ++i) {
                if (want[i].slot == slot) { expect = want[i].value; ++matched; }
            }
            if (page[slot] != expect) {
                ++bad;
                if (verbose) {
                    std::printf("    value slot 0x%02X: got 0x%08X want 0x%08X\n",
                                (unsigned)slot, (unsigned)page[slot], (unsigned)expect);
                }
            }
        }
    }
    if (matched != wantCount) {
        ++bad;
        if (verbose) {
            std::printf("    %u of %u expectations name no value slot\n",
                        (unsigned)(wantCount - matched), (unsigned)wantCount);
        }
    }
    return bad;
}

static void testFixedWords(void)
{
    std::printf("\n1. fixed Gen12 RCS words\n");
    checkU32("state page is 1024 dwords", igGtcSlotCount(), 1024u);
    checkU32("LRI(3, POSTED) header", igGtRcsThirdBlockLriHeader(), 0x11081005u);
    checkU32("LRI(1, 0) header is not posted", igGtRcsFourthBlockLriHeader(), 0x11080001u);
    checkU32("LRI(51, POSTED) header", igGtRcsFifthBlockLriHeader(), 0x11081065u);
    checkU32("LRI(3) decodes 3 pairs", igGtcLriHeaderPairs(igGtRcsThirdBlockLriHeader()), 3u);
    checkU32("LRI(1) decodes 1 pair", igGtcLriHeaderPairs(igGtRcsFourthBlockLriHeader()), 1u);
    checkU32("LRI(51) decodes 51 pairs", igGtcLriHeaderPairs(igGtRcsFifthBlockLriHeader()), 51u);
    checkU32("STOP_RING masked clear", igGtRcsMiModeInitValue(), 0x01000000u);
    checkU32("inhibited list has the close word", igGtRcsImageDwords(true), 0xBAu);
    checkU32("restore-allowed list stops at END", igGtRcsImageDwords(false), 0xB9u);
    checkU32("R_PWR_CLK_STATE value slot (intel_lrc_reg.h:29)",
             IG_GTRCS_PWR_CLK_VALUE_SLOT_I915_0x43, 0x43u);
    checkU32("close slot", IG_GTRCS_CLOSE_SLOT_I915_0xB9, 0xB9u);
}

static void testLayout(void)
{
    std::printf("\n2. gen12_rcs_offsets layout\n");
    unsigned seen[0xB9];
    std::memset(seen, 0, sizeof(seen));
    bool inside = true;
    IGU32 pairs = 0u;
    for (IGU32 r = 0u; r < 5u; ++r) {
        for (IGU32 i = 0u; i < kNopRuns[r].count; ++i) {
            const IGU32 slot = kNopRuns[r].firstSlot + i;
            if (slot < 0xB9u) { ++seen[slot]; } else { inside = false; }
        }
    }
    for (IGU32 b = 0u; b < 5u; ++b) {
        const IGU32 last = kPairBlocks[b].headerSlot + kPairBlocks[b].pairs * 2u;
        if (last >= 0xB9u) { inside = false; continue; }
        for (IGU32 slot = kPairBlocks[b].headerSlot; slot <= last; ++slot) {
            ++seen[slot];
        }
        pairs += kPairBlocks[b].pairs;
    }
    bool once = true;
    for (IGU32 slot = 0u; slot < 0xB9u; ++slot) {
        if (seen[slot] != 1u) { once = false; }
    }
    check("transcribed layout stays inside slots 0x00..0xB8", inside);
    check("every slot 0x00..0xB8 is framed exactly once", once);
    checkU32("transcription holds 77 pairs", pairs, 77u);

    IGU32 k = 0u;
    for (IGU32 b = 0u; b < 5u; ++b) {
        IGU32 bad = 0u;
        for (IGU32 p = 0u; p < kPairBlocks[b].pairs; ++p, ++k) {
            const IGU32 slot = kPairBlocks[b].headerSlot + 1u + p * 2u;
            if (igGtRcsOffsetAtSlot(slot) != kRcsOffsets[k]) { ++bad; }
        }
        char label[80];
        std::snprintf(label, sizeof(label),
                      "igGtRcsOffsetAtSlot matches the block at intel_lrc.c:%u",
                      (unsigned)kPairBlocks[b].line);
        checkU32(label, bad, 0u);
    }

    IGU32 xcsBad = 0u;
    for (IGU32 p = 0u; p < 13u; ++p) {
        if (igGtRcsOffsetAtSlot(2u + p * 2u) != igGtLrcFirstBlockRegOffset(p)) ++xcsBad;
    }
    checkU32("first block is IntelGtLrc.hpp's, entry by entry", xcsBad, 0u);
    IGU32 ppgttBad = 0u;
    for (IGU32 p = 0u; p < 9u; ++p) {
        if (igGtRcsOffsetAtSlot(0x22u + p * 2u) != igGtPpgttSecondBlockRegOffset(p)) ++ppgttBad;
    }
    checkU32("PPGTT block is IntelGtPpgtt.hpp's, entry by entry", ppgttBad, 0u);

    // Slots Linux addresses by index (intel_lrc.c lrc_ring_*() for GRAPHICS_VER 12).
    struct Named { const char *label; IGU32 constant; IGU32 slot; IGU32 offset; };
    static const Named kNamed[7] = {
        { "wa_bb_per_ctx slot 0x12 is BB_PER_CTX_PTR", IG_GTRCS_WA_BB_PER_CTX_SLOT_I915_0x12,  0x12u, 0x1C0u },
        { "indirect_ptr slot 0x14 is INDIRECT_CTX",    IG_GTRCS_INDIRECT_PTR_SLOT_I915_0x14,    0x14u, 0x1C4u },
        { "indirect_offset slot 0x16",                 IG_GTRCS_INDIRECT_OFFSET_SLOT_I915_0x16, 0x16u, 0x1C8u },
        { "R_PWR_CLK_STATE offset slot 0x42",          IG_GTRCS_FOURTH_OFFSET_SLOT_I915_0x42,   0x42u, 0x0C8u },
        { "mi_mode slot 0x60 is RING_MI_MODE",         IG_GTRCS_MI_MODE_SLOT_I915_0x60,         0x60u, 0x09Cu },
        { "bb_offset slot 0x70",                       IG_GTRCS_BB_OFFSET_SLOT_I915_0x70,       0x70u, 0x158u },
        { "gpr0 slot 0x74",                            IG_GTRCS_GPR0_SLOT_I915_0x74,            0x74u, 0x600u },
    };
    for (IGU32 i = 0u; i < 7u; ++i) {
        char label[96];
        std::snprintf(label, sizeof(label), "%s (constant)", kNamed[i].label);
        checkU32(label, kNamed[i].constant, kNamed[i].slot);
        std::snprintf(label, sizeof(label), "%s (offset)", kNamed[i].label);
        checkU32(label, igGtRcsOffsetAtSlot(kNamed[i].slot), kNamed[i].offset);
    }
    checkU32("RING_MI_MODE offset constant", IG_GTRCS_MI_MODE_REG_OFFSET_I915_0x09C, 0x09Cu);
    checkU32("STOP_RING bit", IG_GTRCS_STOP_RING_I915_0x100, 0x100u);

    // Headers, NOPs, value slots and slots past END name no register.
    static const IGU32 kNotOffset[16] = {
        0x00u, 0x01u, 0x03u, 0x1Cu, 0x21u, 0x34u, 0x3Bu, 0x41u,
        0x43u, 0x44u, 0x51u, 0x61u, 0xB8u, 0xB9u, 0x3FFu, 0xFFFFFFFFu,
    };
    IGU32 named = 0u;
    for (IGU32 i = 0u; i < 16u; ++i) {
        if (igGtRcsOffsetAtSlot(kNotOffset[i]) != IG_GTC_OFFSET_INVALID) {
            ++named;
            std::printf("    slot 0x%X names offset 0x%X\n", (unsigned)kNotOffset[i],
                        (unsigned)igGtRcsOffsetAtSlot(kNotOffset[i]));
        }
    }
    checkU32("16 non-offset slots answer IG_GTC_OFFSET_INVALID", named, 0u);
    checkU32("third block pair 3 invalid", igGtRcsThirdBlockRegOffset(3u), IG_GTC_OFFSET_INVALID);
    checkU32("fifth block pair 51 invalid", igGtRcsFifthBlockRegOffset(51u), IG_GTC_OFFSET_INVALID);

    IGU32 pair = 99u;
    check("slot 0x60 is fifth-block pair", igGtRcsPairIndex(0x60u, 0x52u, 51u, &pair));
    checkU32("slot 0x60 is pair 7", pair, 7u);
    pair = 99u;
    check("slot 0xB6 is fifth-block pair", igGtRcsPairIndex(0xB6u, 0x52u, 51u, &pair));
    checkU32("slot 0xB6 is pair 50", pair, 50u);
    check("value slot 0x61 is not a pair start", !igGtRcsPairIndex(0x61u, 0x52u, 51u, &pair));
    check("header slot 0x51 is not a pair start", !igGtRcsPairIndex(0x51u, 0x52u, 51u, &pair));
    check("slot 0xB8 is past the block", !igGtRcsPairIndex(0xB8u, 0x52u, 51u, &pair));
}

static void testInhibitedImage(void)
{
    std::printf("\n3. inhibited RCS0 image, legacy64 PML4\n");
    poison(gPage, kSpanDwords);
    IGU32 sibling = 99u;
    IGU32 written = 99u;
    const IGU32 verdict = igGtRcsWriteImage(gPage, kPageDwords, 0x1000u,
                                            0x00ABC000ull, 0u, 0u, true,
                                            IG_GTX_CTXDESC_LEGACY64_I915_3,
                                            kPml4, 1u, &sibling, &written);
    checkU32("inhibited image succeeds", verdict, IG_GTRCS_WRITE_OK);
    checkU32("no sibling verdict on success", sibling, 0u);
    checkU32("inhibited list is 0xBA dwords", written, 0xBAu);
    checkU32("all 77 offset slots are 0x2000 + the vendored offset",
             offsetMismatches(gPage, kRcsBase, true), 0u);
    checkU32("all 5 LRI headers and 26 NOPs match the table",
             framingMismatches(gPage, true), 0u);
    checkU32("only the 6 cited value slots are non-zero",
             valueMismatches(gPage, kInhibitedValues, 6u, true), 0u);
    checkU32("RING_MI_MODE register at slot 0x60", gPage[0x60], 0x0000209Cu);
    checkU32("STOP_RING cleared at slot 0x61", gPage[0x61], 0x01000000u);
    checkU32("R_PWR_CLK_STATE register at slot 0x42", gPage[0x42], 0x000020C8u);
    checkU32("R_PWR_CLK_STATE value UNKNOWN, left zero", gPage[0x43], 0u);
    checkU32("PDP3_UDW unused for legacy64", gPage[0x25], 0u);
    checkU32("close word at slot 0xB9", gPage[0xB9], 0x05000001u);
    checkU32("rest of the state page zeroed", nonZeroCount(gPage, 0xBAu, kPageDwords), 0u);
    checkU32("guard after the page untouched",
             poisonCount(gPage, kPageDwords, kSpanDwords), kGuardDwords);
    std::memcpy(gCopy, gPage, sizeof(gPage));
}

static void testNegativeControls(void)
{
    std::printf("\n4. negative controls: the walkers see corruption\n");
    check("baseline copy is clean",
          offsetMismatches(gCopy, kRcsBase, false) == 0u &&
          framingMismatches(gCopy, false) == 0u &&
          valueMismatches(gCopy, kInhibitedValues, 6u, false) == 0u);

    std::memcpy(gPage, gCopy, sizeof(gCopy));
    gPage[0x60] = 0x00002098u;
    checkU32("one wrong offset is one mismatch",
             offsetMismatches(gPage, kRcsBase, false), 1u);

    std::memcpy(gPage, gCopy, sizeof(gCopy));
    const IGU32 t = gPage[0x52];
    gPage[0x52] = gPage[0x5E];
    gPage[0x5E] = t;
    checkU32("two swapped offsets are two mismatches",
             offsetMismatches(gPage, kRcsBase, false), 2u);

    checkU32("BLT base mismatches all 77 offset slots",
             offsetMismatches(gCopy, kBltBase, false), 77u);

    std::memcpy(gPage, gCopy, sizeof(gCopy));
    gPage[0x41] = 0x11081001u;
    checkU32("posted LRI(1) header is caught", framingMismatches(gPage, false), 1u);

    std::memcpy(gPage, gCopy, sizeof(gCopy));
    gPage[0x3B] = 0x05000000u;
    checkU32("non-NOP inside NOP(6) is caught", framingMismatches(gPage, false), 1u);

    std::memcpy(gPage, gCopy, sizeof(gCopy));
    gPage[0x43] = 0x00000001u;
    checkU32("non-zero UNKNOWN value is caught",
             valueMismatches(gPage, kInhibitedValues, 6u, false), 1u);

    std::memcpy(gPage, gCopy, sizeof(gCopy));
    gPage[0x61] = 0u;
    checkU32("missing STOP_RING clear is caught",
             valueMismatches(gPage, kInhibitedValues, 6u, false), 1u);

    checkU32("expectation naming an offset slot is caught",
             valueMismatches(gCopy, kInhibitedPlusBogus, 7u, false), 1u);
}

static void testRestoreAllowedImage(void)
{
    std::printf("\n5. restore-allowed RCS0 image, legacy32 PDPs, poisoned page\n");
    poison(gPage, kSpanDwords);
    IGU32 sibling = 99u;
    IGU32 written = 99u;
    const IGU32 verdict = igGtRcsWriteImage(gPage, kPageDwords, 0x2000u,
                                            0x00100000ull, 0x20u, 0x18u, false,
                                            IG_GTX_CTXDESC_LEGACY32_I915_1,
                                            kPdps, 4u, &sibling, &written);
    checkU32("restore-allowed image succeeds", verdict, IG_GTRCS_WRITE_OK);
    checkU32("no sibling verdict", sibling, 0u);
    checkU32("restore-allowed list is 0xB9 dwords", written, 0xB9u);
    checkU32("no poison left in list slots 0x00..0xB8", poisonCount(gPage, 0u, 0xB9u), 0u);
    checkU32("all 77 offset slots match", offsetMismatches(gPage, kRcsBase, true), 0u);
    checkU32("headers and NOPs overwrite poison", framingMismatches(gPage, true), 0u);
    checkU32("only the 13 cited value slots are non-zero",
             valueMismatches(gPage, kLegacy32Values, 13u, true), 0u);
    checkU32("close slot 0xB9 left alone", gPage[0xB9], kPoison);
    checkU32("rest of page left alone",
             poisonCount(gPage, 0xBAu, kPageDwords), kPageDwords - 0xBAu);
    checkU32("guard untouched",
             poisonCount(gPage, kPageDwords, kSpanDwords), kGuardDwords);
}

static void testLongSpan(void)
{
    std::printf("\n6. inhibit zeroes one state page, not the whole span\n");
    poison(gPage, kSpanDwords);
    IGU32 written = 0u;
    const IGU32 verdict = igGtRcsWriteImage(gPage, kSpanDwords, 0x1000u,
                                            0x00ABC000ull, 0u, 0u, true,
                                            IG_GTX_CTXDESC_LEGACY64_I915_3,
                                            kPml4, 1u, 0, &written);
    checkU32("long span accepted", verdict, IG_GTRCS_WRITE_OK);
    checkU32("long span still writes 0xBA dwords", written, 0xBAu);
    checkU32("last state-page dword zeroed", gPage[kPageDwords - 1u], 0u);
    checkU32("dwords past the state page untouched",
             poisonCount(gPage, kPageDwords, kSpanDwords), kGuardDwords);
}

struct Refusal {
    const char *label;
    IGU32 count;
    IGU32 ringBytes;
    IGU64 ringStart;
    IGU32 head;
    IGU32 tail;
    IGU32 mode;
    const IGU64 *roots;
    IGU32 rootCount;
    IGU32 want;
    IGU32 wantSibling;
};

static void testRefusalsAreAtomic(void)
{
    std::printf("\n7. refusals are atomic\n");
    IGU32 sibling = 99u;
    IGU32 written = 99u;
    checkU32("null span refused",
             igGtRcsWriteImage(0, kPageDwords, 0x1000u, 0x00ABC000ull, 0u, 0u,
                               true, IG_GTX_CTXDESC_LEGACY64_I915_3, kPml4, 1u,
                               &sibling, &written),
             IG_GTRCS_WRITE_NULL_SPAN);
    checkU32("null span sibling zero", sibling, 0u);
    checkU32("null span count zero", written, 0u);

    static const Refusal kCases[14] = {
        { "span one dword short", 1023u, 0x1000u, 0x00ABC000ull, 0u, 0u, 3u, kPml4, 1u,
          IG_GTRCS_WRITE_SPAN_TOO_SHORT, 0u },
        { "zero-byte ring", 1024u, 0u, 0x00ABC000ull, 0u, 0u, 3u, kPml4, 1u,
          IG_GTRCS_WRITE_FIRST_BLOCK_REFUSED, IG_GTLRC_WRITE_BAD_RING },
        { "misaligned ring start", 1024u, 0x1000u, 0x00ABC004ull, 0u, 0u, 3u, kPml4, 1u,
          IG_GTRCS_WRITE_FIRST_BLOCK_REFUSED, IG_GTLRC_WRITE_BAD_START },
        { "ring start above 4 GiB", 1024u, 0x1000u, 0x100000000ull, 0u, 0u, 3u, kPml4, 1u,
          IG_GTRCS_WRITE_FIRST_BLOCK_REFUSED, IG_GTLRC_WRITE_BAD_START },
        { "head outside ring", 1024u, 0x1000u, 0x00ABC000ull, 0x1000u, 0u, 3u, kPml4, 1u,
          IG_GTRCS_WRITE_FIRST_BLOCK_REFUSED, IG_GTLRC_WRITE_HEAD_OUT_OF_RING },
        { "tail outside ring", 1024u, 0x1000u, 0x00ABC000ull, 0u, 0x1000u, 3u, kPml4, 1u,
          IG_GTRCS_WRITE_FIRST_BLOCK_REFUSED, IG_GTLRC_WRITE_TAIL_OUT_OF_RING },
        { "tail not qword aligned", 1024u, 0x1000u, 0x00ABC000ull, 0u, 4u, 3u, kPml4, 1u,
          IG_GTRCS_WRITE_FIRST_BLOCK_REFUSED, IG_GTLRC_WRITE_TAIL_UNALIGNED },
        { "address mode 2", 1024u, 0x1000u, 0x00ABC000ull, 0u, 0u, 2u, kPml4, 1u,
          IG_GTRCS_WRITE_ROOT_BLOCK_REFUSED, IG_GTPG_ROOT_BAD_MODE },
        { "legacy64 given four roots", 1024u, 0x1000u, 0x00ABC000ull, 0u, 0u, 3u, kPdps, 4u,
          IG_GTRCS_WRITE_ROOT_BLOCK_REFUSED, IG_GTPG_ROOT_BAD_COUNT },
        { "legacy32 given one root", 1024u, 0x1000u, 0x00ABC000ull, 0u, 0u, 1u, kPml4, 1u,
          IG_GTRCS_WRITE_ROOT_BLOCK_REFUSED, IG_GTPG_ROOT_BAD_COUNT },
        { "null root array", 1024u, 0x1000u, 0x00ABC000ull, 0u, 0u, 3u, 0, 1u,
          IG_GTRCS_WRITE_ROOT_BLOCK_REFUSED, IG_GTPG_ROOT_NULL_SPAN },
        { "unaligned PML4", 1024u, 0x1000u, 0x00ABC000ull, 0u, 0u, 3u, kPml4Unaligned, 1u,
          IG_GTRCS_WRITE_ROOT_BLOCK_REFUSED, IG_GTPG_ROOT_BAD_ADDRESS },
        { "PML4 above the 46-bit DMA policy", 1024u, 0x1000u, 0x00ABC000ull, 0u, 0u, 3u,
          kPml4High, 1u, IG_GTRCS_WRITE_ROOT_BLOCK_REFUSED, IG_GTPG_ROOT_BAD_ADDRESS },
        { "first block judged before roots", 1024u, 0u, 0x00ABC000ull, 0u, 0u, 2u, kPml4, 1u,
          IG_GTRCS_WRITE_FIRST_BLOCK_REFUSED, IG_GTLRC_WRITE_BAD_RING },
    };
    for (IGU32 i = 0u; i < 14u; ++i) {
        const Refusal &c = kCases[i];
        poison(gPage, kSpanDwords);
        sibling = 99u;
        written = 99u;
        const IGU32 verdict = igGtRcsWriteImage(gPage, c.count, c.ringBytes,
                                                c.ringStart, c.head, c.tail, true,
                                                c.mode, c.roots, c.rootCount,
                                                &sibling, &written);
        char label[96];
        std::snprintf(label, sizeof(label), "%s refused", c.label);
        checkU32(label, verdict, c.want);
        std::snprintf(label, sizeof(label), "%s sibling verdict", c.label);
        checkU32(label, sibling, c.wantSibling);
        std::snprintf(label, sizeof(label), "%s count zero", c.label);
        checkU32(label, written, 0u);
        std::snprintf(label, sizeof(label), "%s leaves span untouched", c.label);
        checkU32(label, poisonCount(gPage, 0u, kSpanDwords), kSpanDwords);
    }
}

static void testOutputsAndDescriptor(void)
{
    std::printf("\n8. optional outputs, descriptor pairing, verdict names\n");
    poison(gPage, kSpanDwords);
    checkU32("null out pointers accepted",
             igGtRcsWriteImage(gPage, kPageDwords, 0x1000u, 0x00ABC000ull, 0u, 0u,
                               true, IG_GTX_CTXDESC_LEGACY64_I915_3, kPml4, 1u, 0, 0),
             IG_GTRCS_WRITE_OK);
    checkU32("and still writes the close word", gPage[0xB9], 0x05000001u);

    // intel_lrc.c:1521-1526: the descriptor and init_ppgtt_regs() take the same
    // i915_vm_is_4lvl() branch, so legacy64 roots pair with a legacy64
    // descriptor. RCS0 is class 0 instance 0, so the plain descriptor names it.
    const IGU64 desc = igGtxRenderContextDescriptor(0x1000ull, 1u,
                                                    IG_GTX_CTXDESC_LEGACY64_I915_3, true);
    checkU64("RCS0 legacy64 descriptor", desc, 0x000000200000111Dull);
    checkU32("descriptor addressing mode field is legacy64",
             (IGU32)((desc >> 3) & 0x3ull), 3u);
    checkU32("RCS0 descriptor high carries no engine class",
             igGtxDescriptorHigh(desc), 0x00000020u);
    checkU32("RCS0 legacy32 descriptor low dword",
             igGtxDescriptorLow(igGtxRenderContextDescriptor(0x1000ull, 1u,
                                IG_GTX_CTXDESC_LEGACY32_I915_1, true)),
             0x0000110Du);

    IGU32 unnamed = 0u;
    for (IGU32 v = 0u; v < IG_GTRCS_WRITE_LIMIT; ++v) {
        if (std::strcmp(igGtRcsWriteVerdictName(v), "unknown rcs write verdict") == 0) {
            ++unnamed;
        }
    }
    checkU32("every verdict below LIMIT has a name", unnamed, 0u);
    check("LIMIT is unnamed",
          std::strcmp(igGtRcsWriteVerdictName(IG_GTRCS_WRITE_LIMIT),
                      "unknown rcs write verdict") == 0);
    check("OK succeeds", igGtRcsWriteSucceeded(IG_GTRCS_WRITE_OK));
    check("NOT_ATTEMPTED does not succeed",
          !igGtRcsWriteSucceeded(IG_GTRCS_WRITE_NOT_ATTEMPTED));
    check("ROOT_BLOCK_REFUSED does not succeed",
          !igGtRcsWriteSucceeded(IG_GTRCS_WRITE_ROOT_BLOCK_REFUSED));
}

int main(void)
{
    std::printf("IntelGtRenderContext.hpp -- Tiger Lake RCS0 register-state list\n");
    testFixedWords();
    testLayout();
    testInhibitedImage();
    testNegativeControls();
    testRestoreAllowedImage();
    testLongSpan();
    testRefusalsAreAtomic();
    testOutputsAndDescriptor();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
