//
// IntelGtRenderContext.hpp
// Pure Tiger Lake Gen12 RCS0 logical-ring-context register state.
//
// igGtxRenderContextDescriptor (IntelGtExec.hpp) can already name an RCS0
// context, but nothing in this tree composes the register state behind it.
// IntelGtLrc.hpp owns the first context block and IntelGtPpgtt.hpp the PPGTT
// root block, for any engine; IntelGtBringup uses both for BCS0 only. This
// header composes the rest of the Gen12 render list, gen12_rcs_offsets in
// reference/i915/intel_lrc.c, with the values __lrc_init_regs() and
// lrc_update_regs() install, for a first (restore-inhibited) submission on the
// private four-level PPGTT IntelGtBringup builds.
//
// DEPENDENCY-FREE, same rule as every other header in phase0-kext/: one quoted
// sibling include, no IOKit types, no allocation, no MMIO, no sleeps. Nothing
// includes it yet: it is not wired to any submission path.
//
// EVIDENCE. Every *_I915_* constant and table entry carries a file:LINE
// comment against the vendored copy in reference/i915. The two blocks the
// render list shares with XCS are not respelled: gen12_rcs_offsets lines
// 454-468 carry the same NOP, posted LRI(13) and thirteen offsets that
// igGtLrcFirstBlockRegOffset() returns, and lines 470-480 the same NOP(5),
// posted LRI(9) and nine offsets as igGtPpgttSecondBlockRegOffset(), so the
// siblings compose them and the host suite pins the equality entry by entry.
//
// UNKNOWN. Left at zero and named here so a zero is not read as a measurement:
//   - R_PWR_CLK_STATE value (slot 0x43). lrc_update_regs() fills it from
//     intel_sseu_make_rpcs() (intel_lrc.c:1550-1551), whose body is not in
//     reference/i915. Zero is what the inhibit memset leaves (intel_lrc.c:937).
//   - OA state, i915_oa_init_reg_state() (intel_lrc.c:1553), not vendored.
//   - Everything after the register-state page: the RCS engine-state image and
//     the golden default_state a non-inhibited context restores from. Neither
//     the RCS context size nor default_state is cited anywhere in this tree, so
//     only an inhibitRestore=true image is a complete first submission.
//
// NOT COMPOSED HERE. The workaround batch pointers (value slots 0x13, 0x15,
// 0x17) stay zero in this image. Linux fills them when ce->wa_bb_page is set
// (intel_lrc.c:1556-1567): lrc_setup_bb_per_ctx() points 0x13 at the PER_CTX
// page (:788-798) and lrc_setup_indirect_ctx() points 0x15 and 0x17 at the
// INDIRECT_CTX batch (:800-815). IntelGtWaBb.hpp composes both pages and those
// three values from the vendored emitters and installs them into this page;
// its own UNKNOWN list (aux-table invalidation, page index) still applies.
//
// A green host suite says the composition matches the vendored table slot for
// slot and that every refusal leaves the caller's span untouched. It does not
// say Tiger Lake accepts the image: nothing in this tree has submitted to RCS0.
//
#ifndef IntelGtRenderContext_hpp
#define IntelGtRenderContext_hpp

#include "IntelGtLrc.hpp"

// ---------------------------------------------------------------------------
// gen12_rcs_offsets layout (intel_lrc.c:453-547) in dword slots from the start
// of the register-state page, the same origin IntelGtLrc.hpp and
// IntelGtPpgtt.hpp use, so slot 0 is the leading NOP. set_offsets()
// (intel_lrc.c:47-104) consumes the table: NOP(n) skips n dwords, and an LRI
// entry writes one header and then one register offset per pair, leaving each
// value dword to the init code.
//
//   slot  entry                         line   composed by
//   0x00  NOP(1)                        454    IntelGtLrc.hpp
//   0x01  LRI(13, POSTED) + 13 pairs    455    IntelGtLrc.hpp
//   0x1c  NOP(5)                        470    IntelGtPpgtt.hpp
//   0x21  LRI(9, POSTED) + 9 pairs      471    IntelGtPpgtt.hpp
//   0x34  LRI(3, POSTED) + 3 pairs      482    this header (third block)
//   0x3b  NOP(6)                        487    this header
//   0x41  LRI(1, 0) + 1 pair            488    this header (fourth block)
//   0x44  NOP(3 + 9 + 1)                490    this header
//   0x51  LRI(51, POSTED) + 51 pairs    492    this header (fifth block)
//   0xb8  NOP(1)                        544    this header
//   0xb9  END; close word if inhibited  546    this header
// ---------------------------------------------------------------------------

// intel_lrc.c:482 LRI(3, POSTED)
#define IG_GTRCS_THIRD_LRI_SLOT_I915_0x34          0x34u
#define IG_GTRCS_THIRD_FIRST_PAIR_SLOT_I915_0x35   0x35u
#define IG_GTRCS_THIRD_PAIR_COUNT_I915_3           3u
// intel_lrc.c:487 NOP(6)
#define IG_GTRCS_THIRD_NOP_FIRST_SLOT_I915_0x3B    0x3Bu
#define IG_GTRCS_THIRD_NOP_COUNT_I915_6            6u
// intel_lrc.c:488 LRI(1, 0) -- the one NON-posted LRI in the table
#define IG_GTRCS_FOURTH_LRI_SLOT_I915_0x41         0x41u
#define IG_GTRCS_FOURTH_OFFSET_SLOT_I915_0x42      0x42u
#define IG_GTRCS_FOURTH_PAIR_COUNT_I915_1          1u
// intel_lrc_reg.h:29 CTX_R_PWR_CLK_STATE (0x42 + 1)
#define IG_GTRCS_PWR_CLK_VALUE_SLOT_I915_0x43      0x43u
// intel_lrc.c:489 REG(0x0c8); intel_engine_regs.h:88 GEN8_R_PWR_CLK_STATE
#define IG_GTRCS_PWR_CLK_REG_OFFSET_I915_0x0C8     0x0C8u
// intel_lrc.c:490 NOP(3 + 9 + 1)
#define IG_GTRCS_FOURTH_NOP_FIRST_SLOT_I915_0x44   0x44u
#define IG_GTRCS_FOURTH_NOP_COUNT_I915_13          13u
// intel_lrc.c:492 LRI(51, POSTED)
#define IG_GTRCS_FIFTH_LRI_SLOT_I915_0x51          0x51u
#define IG_GTRCS_FIFTH_FIRST_PAIR_SLOT_I915_0x52   0x52u
#define IG_GTRCS_FIFTH_PAIR_COUNT_I915_51          51u
// intel_lrc.c:544 NOP(1)
#define IG_GTRCS_TAIL_NOP_SLOT_I915_0xB8           0xB8u
// intel_lrc.c:546 END. set_offsets(..., close) writes the close word here
// (intel_lrc.c:98-103), and __lrc_init_regs() passes close = inhibit (:939).
#define IG_GTRCS_CLOSE_SLOT_I915_0xB9              0xB9u
#define IG_GTRCS_LIST_DWORDS_I915_0xB9             0xB9u
#define IG_GTRCS_CLOSED_DWORDS_I915_0xBA           0xBAu

// Slots Linux addresses by index instead of through the table. Each is the
// OFFSET slot of a pair; its value is the next dword.
// intel_lrc.c:681-682 lrc_ring_mi_mode() for GRAPHICS_VER 12
#define IG_GTRCS_MI_MODE_SLOT_I915_0x60            0x60u
// intel_lrc.c:695-696 lrc_ring_bb_offset() for GRAPHICS_VER 12
#define IG_GTRCS_BB_OFFSET_SLOT_I915_0x70          0x70u
// intel_lrc.c:710-711 lrc_ring_gpr0() for GRAPHICS_VER 12
#define IG_GTRCS_GPR0_SLOT_I915_0x74               0x74u
// intel_lrc.c:722-723 lrc_ring_wa_bb_per_ctx() for GRAPHICS_VER 12
#define IG_GTRCS_WA_BB_PER_CTX_SLOT_I915_0x12      0x12u
// intel_lrc.c:738 lrc_ring_indirect_ptr() = wa_bb_per_ctx + 2
#define IG_GTRCS_INDIRECT_PTR_SLOT_I915_0x14       0x14u
// intel_lrc.c:749 lrc_ring_indirect_offset() = indirect_ptr + 2
#define IG_GTRCS_INDIRECT_OFFSET_SLOT_I915_0x16    0x16u

// intel_engine_regs.h:73 RING_MI_MODE(base) = base + 0x9c
#define IG_GTRCS_MI_MODE_REG_OFFSET_I915_0x09C     0x09Cu
// intel_engine_regs.h:78 STOP_RING = REG_BIT(8)
#define IG_GTRCS_STOP_RING_I915_0x100              0x100u

// Writer verdicts. A sibling refusal is reported as the block it came from,
// with the sibling's own verdict available through outSiblingVerdict.
#define IG_GTRCS_WRITE_NOT_ATTEMPTED               0u
#define IG_GTRCS_WRITE_OK                          1u
#define IG_GTRCS_WRITE_NULL_SPAN                   2u
#define IG_GTRCS_WRITE_SPAN_TOO_SHORT              3u
#define IG_GTRCS_WRITE_FIRST_BLOCK_REFUSED         4u
#define IG_GTRCS_WRITE_ROOT_BLOCK_REFUSED          5u
#define IG_GTRCS_WRITE_LIMIT                       6u

static inline bool igGtRcsWriteSucceeded(IGU32 verdict)
{
    return verdict == IG_GTRCS_WRITE_OK;
}

static inline const char *igGtRcsWriteVerdictName(IGU32 verdict)
{
    switch (verdict) {
    case IG_GTRCS_WRITE_NOT_ATTEMPTED:       return "not attempted";
    case IG_GTRCS_WRITE_OK:                  return "ok";
    case IG_GTRCS_WRITE_NULL_SPAN:           return "null context span";
    case IG_GTRCS_WRITE_SPAN_TOO_SHORT:      return "context span shorter than a state page";
    case IG_GTRCS_WRITE_FIRST_BLOCK_REFUSED: return "first context block refused";
    case IG_GTRCS_WRITE_ROOT_BLOCK_REFUSED:  return "ppgtt root block refused";
    default:                                 return "unknown rcs write verdict";
    }
}

// Length of the composed list: the close word is present only when inhibited.
static inline IGU32 igGtRcsImageDwords(bool inhibitRestore)
{
    return inhibitRestore ? IG_GTRCS_CLOSED_DWORDS_I915_0xBA
                          : IG_GTRCS_LIST_DWORDS_I915_0xB9;
}

// Third block offsets. None of the three has a name in reference/i915; the
// table entry is the only evidence for each.
static inline IGU32 igGtRcsThirdBlockRegOffset(IGU32 pair)
{
    switch (pair) {
    case 0u: return 0x1B0u;   // intel_lrc.c:483 REG(0x1b0)
    case 1u: return 0x5A8u;   // intel_lrc.c:484 REG16(0x5a8)
    case 2u: return 0x5ACu;   // intel_lrc.c:485 REG16(0x5ac)
    default: return IG_GTC_OFFSET_INVALID;
    }
}

// Fifth block offsets, one case per table line (intel_lrc.c:493-543).
static inline IGU32 igGtRcsFifthBlockRegOffset(IGU32 pair)
{
    switch (pair) {
    case 0u:  return 0x588u;  // intel_lrc.c:493 REG16(0x588)
    case 1u:  return 0x588u;  // intel_lrc.c:494 REG16(0x588)
    case 2u:  return 0x588u;  // intel_lrc.c:495 REG16(0x588)
    case 3u:  return 0x588u;  // intel_lrc.c:496 REG16(0x588)
    case 4u:  return 0x588u;  // intel_lrc.c:497 REG16(0x588)
    case 5u:  return 0x588u;  // intel_lrc.c:498 REG16(0x588)
    case 6u:  return 0x028u;  // intel_lrc.c:499 REG(0x028)
    case 7u:  return 0x09Cu;  // intel_lrc.c:500 REG(0x09c) RING_MI_MODE
    case 8u:  return 0x0C0u;  // intel_lrc.c:501 REG(0x0c0)
    case 9u:  return 0x178u;  // intel_lrc.c:502 REG(0x178)
    case 10u: return 0x17Cu;  // intel_lrc.c:503 REG(0x17c)
    case 11u: return 0x358u;  // intel_lrc.c:504 REG16(0x358)
    case 12u: return 0x170u;  // intel_lrc.c:505 REG(0x170)
    case 13u: return 0x150u;  // intel_lrc.c:506 REG(0x150)
    case 14u: return 0x154u;  // intel_lrc.c:507 REG(0x154)
    case 15u: return 0x158u;  // intel_lrc.c:508 REG(0x158) bb_offset slot
    case 16u: return 0x41Cu;  // intel_lrc.c:509 REG16(0x41c)
    case 17u: return 0x600u;  // intel_lrc.c:510 REG16(0x600) gpr0 slot
    case 18u: return 0x604u;  // intel_lrc.c:511 REG16(0x604)
    case 19u: return 0x608u;  // intel_lrc.c:512 REG16(0x608)
    case 20u: return 0x60Cu;  // intel_lrc.c:513 REG16(0x60c)
    case 21u: return 0x610u;  // intel_lrc.c:514 REG16(0x610)
    case 22u: return 0x614u;  // intel_lrc.c:515 REG16(0x614)
    case 23u: return 0x618u;  // intel_lrc.c:516 REG16(0x618)
    case 24u: return 0x61Cu;  // intel_lrc.c:517 REG16(0x61c)
    case 25u: return 0x620u;  // intel_lrc.c:518 REG16(0x620)
    case 26u: return 0x624u;  // intel_lrc.c:519 REG16(0x624)
    case 27u: return 0x628u;  // intel_lrc.c:520 REG16(0x628)
    case 28u: return 0x62Cu;  // intel_lrc.c:521 REG16(0x62c)
    case 29u: return 0x630u;  // intel_lrc.c:522 REG16(0x630)
    case 30u: return 0x634u;  // intel_lrc.c:523 REG16(0x634)
    case 31u: return 0x638u;  // intel_lrc.c:524 REG16(0x638)
    case 32u: return 0x63Cu;  // intel_lrc.c:525 REG16(0x63c)
    case 33u: return 0x640u;  // intel_lrc.c:526 REG16(0x640)
    case 34u: return 0x644u;  // intel_lrc.c:527 REG16(0x644)
    case 35u: return 0x648u;  // intel_lrc.c:528 REG16(0x648)
    case 36u: return 0x64Cu;  // intel_lrc.c:529 REG16(0x64c)
    case 37u: return 0x650u;  // intel_lrc.c:530 REG16(0x650)
    case 38u: return 0x654u;  // intel_lrc.c:531 REG16(0x654)
    case 39u: return 0x658u;  // intel_lrc.c:532 REG16(0x658)
    case 40u: return 0x65Cu;  // intel_lrc.c:533 REG16(0x65c)
    case 41u: return 0x660u;  // intel_lrc.c:534 REG16(0x660)
    case 42u: return 0x664u;  // intel_lrc.c:535 REG16(0x664)
    case 43u: return 0x668u;  // intel_lrc.c:536 REG16(0x668)
    case 44u: return 0x66Cu;  // intel_lrc.c:537 REG16(0x66c)
    case 45u: return 0x670u;  // intel_lrc.c:538 REG16(0x670)
    case 46u: return 0x674u;  // intel_lrc.c:539 REG16(0x674)
    case 47u: return 0x678u;  // intel_lrc.c:540 REG16(0x678)
    case 48u: return 0x67Cu;  // intel_lrc.c:541 REG16(0x67c)
    case 49u: return 0x068u;  // intel_lrc.c:542 REG(0x068)
    case 50u: return 0x084u;  // intel_lrc.c:543 REG(0x084)
    default:  return IG_GTC_OFFSET_INVALID;
    }
}

// set_offsets (intel_lrc.c:75-79): POSTED adds MI_LRI_FORCE_POSTED, and
// GRAPHICS_VER >= 11 adds MI_LRI_LRM_CS_MMIO to every header.
static inline IGU32 igGtRcsThirdBlockLriHeader(void)
{
    return igGtcLriHeader(IG_GTRCS_THIRD_PAIR_COUNT_I915_3) |
           IG_GTPG_LRI_LRM_CS_MMIO_I915_0x80000 |
           IG_GTPG_LRI_FORCE_POSTED_I915_0x1000;
}

// LRI(1, 0) carries no POSTED flag, so no MI_LRI_FORCE_POSTED.
static inline IGU32 igGtRcsFourthBlockLriHeader(void)
{
    return igGtcLriHeader(IG_GTRCS_FOURTH_PAIR_COUNT_I915_1) |
           IG_GTPG_LRI_LRM_CS_MMIO_I915_0x80000;
}

static inline IGU32 igGtRcsFifthBlockLriHeader(void)
{
    return igGtcLriHeader(IG_GTRCS_FIFTH_PAIR_COUNT_I915_51) |
           IG_GTPG_LRI_LRM_CS_MMIO_I915_0x80000 |
           IG_GTPG_LRI_FORCE_POSTED_I915_0x1000;
}

// __reset_stop_ring (intel_lrc.c:909-918) clears STOP_RING and sets its mask
// bit. On the zeroed value slot of a new context that is a masked disable.
static inline IGU32 igGtRcsMiModeInitValue(void)
{
    return igGtLrcMaskedDisable(IG_GTRCS_STOP_RING_I915_0x100);
}

// True when slot is the OFFSET slot of pair *outPair in a block whose first
// pair starts at firstPairSlot. Value slots and slots outside answer false.
static inline bool igGtRcsPairIndex(IGU32 slot,
                                    IGU32 firstPairSlot,
                                    IGU32 pairCount,
                                    IGU32 *outPair)
{
    if (slot < firstPairSlot) { return false; }
    const IGU32 rel = slot - firstPairSlot;
    if (rel >= pairCount * 2u) { return false; }
    if ((rel % 2u) != 0u) { return false; }
    *outPair = rel / 2u;
    return true;
}

// The engine-relative register offset the composed list places at slot, or
// IG_GTC_OFFSET_INVALID for a header, NOP, value or out-of-list slot.
static inline IGU32 igGtRcsOffsetAtSlot(IGU32 slot)
{
    IGU32 pair = 0u;
    if (igGtRcsPairIndex(slot, IG_GTLRC_FIRST_PAIR_SLOT_I915_2,
                         IG_GTLRC_FIRST_PAIR_COUNT_I915_13, &pair)) {
        return igGtLrcFirstBlockRegOffset(pair);
    }
    if (igGtRcsPairIndex(slot, IG_GTPG_LRC_FIRST_PAIR_SLOT_I915_0x22,
                         IG_GTPG_LRC_PAIR_COUNT_I915_9, &pair)) {
        return igGtPpgttSecondBlockRegOffset(pair);
    }
    if (igGtRcsPairIndex(slot, IG_GTRCS_THIRD_FIRST_PAIR_SLOT_I915_0x35,
                         IG_GTRCS_THIRD_PAIR_COUNT_I915_3, &pair)) {
        return igGtRcsThirdBlockRegOffset(pair);
    }
    if (slot == IG_GTRCS_FOURTH_OFFSET_SLOT_I915_0x42) {
        return IG_GTRCS_PWR_CLK_REG_OFFSET_I915_0x0C8;
    }
    if (igGtRcsPairIndex(slot, IG_GTRCS_FIFTH_FIRST_PAIR_SLOT_I915_0x52,
                         IG_GTRCS_FIFTH_PAIR_COUNT_I915_51, &pair)) {
        return igGtRcsFifthBlockRegOffset(pair);
    }
    return IG_GTC_OFFSET_INVALID;
}

// Compose the complete Gen12 RCS0 register-state list into the first
// igGtcSlotCount() dwords of a context's register-state page.
//
// ringBytes, ringStart, ringHead, ringTail and inhibitRestore are judged by
// igGtLrcWriteFirstBlock(), and addressMode, roots and rootCount by
// igGtPpgttWriteLrcRootBlock(), exactly as for BCS0. For the private PPGTT
// IntelGtBringup builds, pass IG_GTX_CTXDESC_LEGACY64_I915_3 with its single
// PML4 bus address: init_ppgtt_regs() (intel_lrc.c:885-898) stores that in
// PDP0 alone through ASSIGN_CTX_PML4 (intel_lrc_reg.h:40-45). Pass the same
// addressMode to igGtxRenderContextDescriptor(): intel_lrc.c:1521-1526 picks
// legacy64 on the same i915_vm_is_4lvl() test init_ppgtt_regs() uses (:887).
//
// Both shared blocks are composed into a private scratch first, so a refusal
// from either sibling returns before any caller dword is written.
// outSiblingVerdict receives the refusing sibling's own verdict: an
// IG_GTLRC_WRITE_* value for FIRST_BLOCK_REFUSED, an IG_GTPG_ROOT_* value for
// ROOT_BLOCK_REFUSED, and zero otherwise. outDwordsWritten receives the list
// length, igGtRcsImageDwords(inhibitRestore).
//
// With inhibitRestore the whole state page is zeroed first, as
// intel_lrc.c:936-937 does, and the close word is written. Without it only the
// list slots are written, every value slot without a cited init value is
// zeroed (the siblings' rule), and the close slot is left alone.
static inline IGU32 igGtRcsWriteImage(IGU32 *dwords,
                                      IGU32 dwordCount,
                                      IGU32 ringBytes,
                                      IGU64 ringStart,
                                      IGU32 ringHead,
                                      IGU32 ringTail,
                                      bool inhibitRestore,
                                      IGU32 addressMode,
                                      const IGU64 *roots,
                                      IGU32 rootCount,
                                      IGU32 *outSiblingVerdict,
                                      IGU32 *outDwordsWritten)
{
    if (outSiblingVerdict != 0) { *outSiblingVerdict = 0u; }
    if (outDwordsWritten != 0) { *outDwordsWritten = 0u; }
    if (dwords == 0) { return IG_GTRCS_WRITE_NULL_SPAN; }
    if (dwordCount < igGtcSlotCount()) { return IG_GTRCS_WRITE_SPAN_TOO_SHORT; }

    IGU32 scratch[IG_GTPG_LRC_REQUIRED_DWORDS_I915_0x34];
    for (IGU32 i = 0u; i < IG_GTPG_LRC_REQUIRED_DWORDS_I915_0x34; ++i) {
        scratch[i] = 0u;
    }

    const IGU32 first = igGtLrcWriteFirstBlock(
        scratch, IG_GTPG_LRC_REQUIRED_DWORDS_I915_0x34, IG_GT_ENGINE_RENDER,
        ringBytes, ringStart, ringHead, ringTail, inhibitRestore, 0);
    if (!igGtLrcWriteSucceeded(first)) {
        if (outSiblingVerdict != 0) { *outSiblingVerdict = first; }
        return IG_GTRCS_WRITE_FIRST_BLOCK_REFUSED;
    }

    const IGU32 root = igGtPpgttWriteLrcRootBlock(
        scratch, IG_GTPG_LRC_REQUIRED_DWORDS_I915_0x34, IG_GT_ENGINE_RENDER,
        addressMode, roots, rootCount, 0);
    if (!igGtPpgttRootSucceeded(root)) {
        if (outSiblingVerdict != 0) { *outSiblingVerdict = root; }
        return IG_GTRCS_WRITE_ROOT_BLOCK_REFUSED;
    }

    // Validation is complete. Nothing above this point writes caller memory.
    const IGU32 base = igGtEngineBase(IG_GT_ENGINE_RENDER);

    if (inhibitRestore) {
        // intel_lrc.c:936-937: an inhibited context starts from a zeroed page.
        for (IGU32 i = 0u; i < igGtcSlotCount(); ++i) { dwords[i] = 0u; }
    }
    for (IGU32 i = 0u; i < IG_GTPG_LRC_REQUIRED_DWORDS_I915_0x34; ++i) {
        dwords[i] = scratch[i];
    }

    dwords[IG_GTRCS_THIRD_LRI_SLOT_I915_0x34] = igGtRcsThirdBlockLriHeader();
    for (IGU32 pair = 0u; pair < IG_GTRCS_THIRD_PAIR_COUNT_I915_3; ++pair) {
        const IGU32 slot = IG_GTRCS_THIRD_FIRST_PAIR_SLOT_I915_0x35 + pair * 2u;
        dwords[slot] = base + igGtRcsThirdBlockRegOffset(pair);
        dwords[slot + 1u] = 0u;
    }
    for (IGU32 i = 0u; i < IG_GTRCS_THIRD_NOP_COUNT_I915_6; ++i) {
        dwords[IG_GTRCS_THIRD_NOP_FIRST_SLOT_I915_0x3B + i] = igGtMiNoop();
    }

    dwords[IG_GTRCS_FOURTH_LRI_SLOT_I915_0x41] = igGtRcsFourthBlockLriHeader();
    dwords[IG_GTRCS_FOURTH_OFFSET_SLOT_I915_0x42] =
        base + IG_GTRCS_PWR_CLK_REG_OFFSET_I915_0x0C8;
    // UNKNOWN: intel_sseu_make_rpcs() is not vendored (intel_lrc.c:1550-1551).
    dwords[IG_GTRCS_PWR_CLK_VALUE_SLOT_I915_0x43] = 0u;
    for (IGU32 i = 0u; i < IG_GTRCS_FOURTH_NOP_COUNT_I915_13; ++i) {
        dwords[IG_GTRCS_FOURTH_NOP_FIRST_SLOT_I915_0x44 + i] = igGtMiNoop();
    }

    dwords[IG_GTRCS_FIFTH_LRI_SLOT_I915_0x51] = igGtRcsFifthBlockLriHeader();
    for (IGU32 pair = 0u; pair < IG_GTRCS_FIFTH_PAIR_COUNT_I915_51; ++pair) {
        const IGU32 slot = IG_GTRCS_FIFTH_FIRST_PAIR_SLOT_I915_0x52 + pair * 2u;
        dwords[slot] = base + igGtRcsFifthBlockRegOffset(pair);
        dwords[slot + 1u] = 0u;
    }

    // intel_lrc.c:909-918 __reset_stop_ring() on the RING_MI_MODE value.
    dwords[IG_GTRCS_MI_MODE_SLOT_I915_0x60 + 1u] = igGtRcsMiModeInitValue();
    // intel_lrc.c:859-861 init_common_regs() clears the BB offset value.
    dwords[IG_GTRCS_BB_OFFSET_SLOT_I915_0x70 + 1u] = 0u;

    dwords[IG_GTRCS_TAIL_NOP_SLOT_I915_0xB8] = igGtMiNoop();
    if (inhibitRestore) {
        dwords[IG_GTRCS_CLOSE_SLOT_I915_0xB9] = igGtLrcCloseWord();
    }

    if (outDwordsWritten != 0) {
        *outDwordsWritten = igGtRcsImageDwords(inhibitRestore);
    }
    return IG_GTRCS_WRITE_OK;
}

#endif // IntelGtRenderContext_hpp
