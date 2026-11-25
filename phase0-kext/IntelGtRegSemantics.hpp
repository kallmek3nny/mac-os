// SPDX-License-Identifier: MIT
//
//  IntelGtRegSemantics.hpp
//  Per-register write/readback semantics for every MMIO location the opt-in
//  Tiger Lake GT bring-up (IntelGtBringup.cpp) writes: forcewake, the GGTT
//  PTE window, BCS0 ring/context registers and the execlist submit queue.
//
//  WHY THIS TABLE EXISTS
//  ---------------------
//  intel-handoff45.md "Still open" item 3: a doorbell or write-only register
//  cannot be verified by demanding that its readback equal the write. One
//  generic write-then-compare applied to every register either refuses
//  correct writes (a masked register does not read back its enable half) or
//  accepts writes that prove nothing (the execlist submit queue keeps its
//  contents after submission, so a matching readback is equally consistent
//  with a load that never happened). Each row names the ONE verification
//  that is legitimate for that location and cites the vendored i915 line
//  that establishes it.
//
//  WHAT THIS HEADER DOES AND DOES NOT DO
//  -------------------------------------
//  One constant table, exact BCS0/absolute MMIO resolution, and a callback
//  writer used by IntelGtBringup::write32(). No MMIO dereference, allocation,
//  logging or waiting lives here. The primary-interrupt writer stays separate.
//  A successful store is ISSUED, not completed. Only PLAIN / MASKED_FIELD rows
//  with software-owned comparison bits can return READBACK_MATCHED; even that
//  does not establish a forcewake, reset, interrupt or submission completion.
//  IntelGtProbe.cpp and its write bans are untouched. Register/bit values and
//  row citations come from the vendored Linux v6.12 i915 sources only:
//  reference/i915/intel_gt_regs.h, reference/i915/intel_engine_regs.h,
//  reference/i915/intel_lrc_reg.h, reference/i915/i915_reg_defs.h,
//  reference/i915/i915_reg.h, reference/i915/intel_uncore.c,
//  reference/i915/intel_engine_cs.c, reference/i915/intel_ggtt.c,
//  reference/i915/intel_execlists_submission.c, reference/i915/i915_irq.c,
//  reference/i915/intel_gt_irq.c and reference/i915/intel_reset.c. Row
//  citations are "file:line" or "file:first-last", relative to that
//  directory.
//
//  SELF-CLEARING: ONE ROW, GEN6_GDRST
//  ----------------------------------
//  The kind exists because a bit that clears itself makes READBACK_EQUAL
//  refuse a correct write. One vendored sequence establishes it:
//  gen6_hw_domain_reset() stores the domain mask into GEN6_GDRST
//  (intel_reset.c:299) and then waits for those bits of the same register
//  to read 0 (intel_reset.c:302-305). That row, and only that row, is
//  SELF_CLEARING + POLL_CLEARED. No other register in this set is shown
//  to self-clear. EL_CTRL_LOAD in particular is written
//  (intel_execlists_submission.c:941) and no vendored line reads it back,
//  so whether it clears is UNKNOWN here; DOORBELL + INDIRECT_ONLY is the
//  classification that does not depend on the answer.
//
//  DELIBERATELY NOT ROWS
//  ---------------------
//  - FORCEWAKE_ACK_RENDER_GEN9 / FORCEWAKE_ACK_GT_GEN9 are only polled;
//    they appear as the ackOffset of the two request rows.
//  - GFX_FLSH_CNTL_GEN6 (intel_gt_regs.h:1478): gen8_ggtt_invalidate()
//    writes it only when needs_wc_ggtt_mapping() (intel_ggtt.c:223-225),
//    which is false from graphics version 11 (intel_ggtt.c:207-210). The
//    bring-up does not write it.
//  - RING_ELSP (intel_engine_regs.h:178): the bring-up never writes it; it
//    submits through the ctrl_reg branch of write_desc()
//    (intel_execlists_submission.c:728-730) and the control doorbell.
//
#ifndef IntelGtRegSemantics_hpp
#define IntelGtRegSemantics_hpp

#include "IntelGtCmd.hpp"

// i915_reg_defs.h:194 __MASKED_FIELD(mask, value) is ((mask) << 16 | (value)).
#define IG_GTRS_MASK_SHIFT_I915_16            16u
// i915_reg.h:311 BLT_RING_BASE. Engine-relative rows add this for BCS0.
#define IG_GTRS_BCS0_BASE_I915_0x22000        0x22000u

// Where a row's offset is measured from. Zero is the uninitialised sentinel.
#define IG_GTRS_BASE_INVALID                  0u
#define IG_GTRS_BASE_ABSOLUTE                 1u  // GT MMIO offset as-is
#define IG_GTRS_BASE_ENGINE                   2u  // add the engine mmio base
#define IG_GTRS_BASE_GGTT_PTE                 3u  // one 64-bit GGTT PTE entry
#define IG_GTRS_BASE_LIMIT                    4u

// What a store to the location means.
#define IG_GTRS_KIND_INVALID                  0u
#define IG_GTRS_KIND_PLAIN                    1u  // whole value is stored state
#define IG_GTRS_KIND_MASKED                   2u  // upper 16 bits enable lower 16
#define IG_GTRS_KIND_WRITE_ONLY               3u  // staged; never read upstream
#define IG_GTRS_KIND_DOORBELL                 4u  // the store is the trigger
#define IG_GTRS_KIND_SELF_CLEARING            5u  // hardware clears the store
#define IG_GTRS_KIND_WRITE_1_TO_CLEAR         6u  // a stored 1 acks a status bit
#define IG_GTRS_KIND_LIMIT                    7u

// The only verification a row permits.
//  READBACK_EQUAL  read the same location at the same width; compare all bits.
//  MASKED_FIELD    sel = write >> 16. Compare (read & sel & ~hwOwnedMask) with
//                  (write & sel & ~hwOwnedMask). Never compare the upper half
//                  of a readback, or any bit outside sel: it was not written.
//  ACK_REGISTER    never read the request register back; poll ackOffset
//                  (absolute) for the requested bit (IntelGtForcewake.hpp).
//  INDIRECT_ONLY   a readback is NOT evidence; only an effect elsewhere
//                  (execlist status, CSB entries) shows the write landed.
//                  For the interrupt rows that effect is the next sample of
//                  another register, and for a WRITE_1_TO_CLEAR row the
//                  hardware may set the acked bit again at any time
//                  (i915_irq.c:548-550), so neither "reads back as written"
//                  nor "reads back as 0" is evidence.
//  POLL_CLEARED    SELF_CLEARING only: poll the SAME location until every
//                  bit the store set reads 0 (intel_reset.c:302-305). A
//                  readback equal to the write means the request is still
//                  in flight, not that it failed or that it landed.
#define IG_GTRS_VERIFY_INVALID                0u
#define IG_GTRS_VERIFY_READBACK_EQUAL         1u
#define IG_GTRS_VERIFY_MASKED_FIELD           2u
#define IG_GTRS_VERIFY_ACK_REGISTER           3u
#define IG_GTRS_VERIFY_INDIRECT_ONLY          4u
#define IG_GTRS_VERIFY_POLL_CLEARED           5u
#define IG_GTRS_VERIFY_LIMIT                  6u

#define IG_GTRS_ROW_COUNT                     23u

struct IGGtRegSemantics {
    const char *i915Name;    // vendored symbol named at defineCite
    IGU32 base;              // IG_GTRS_BASE_*
    IGU32 offset;            // absolute, engine-relative, or 0 for a PTE
    IGU32 widthBits;         // 32 or 64
    IGU32 kind;              // IG_GTRS_KIND_*
    IGU32 verify;            // IG_GTRS_VERIFY_*
    IGU32 hwOwnedMask;       // low-half bits the hardware updates; never compared
    IGU32 ackOffset;         // absolute ack register for ACK_REGISTER, else 0
    const char *defineCite;  // where the offset (or the PTE store) is defined
    const char *kindCite;    // the upstream store that shows the kind
    const char *verifyCite;  // the line that justifies the verification
    const char *hwOwnedCite; // where hwOwnedMask comes from, or ""
};

// Ordered as the bring-up stages them: wake, map, engine init, submit.
// The 32-bit writer below uses this table for permitted comparisons. Forcewake
// ACK, engine readiness, reset completion and CSB retirement remain caller-owned
// waits. GGTT PTEs belong to their separate 64-bit mapping path.
//
// A function, not a file-scope static const array: a file-scope table is an
// unused const variable when this header is parsed alone, which
// -Wunused-const-variable turns into a hard error under -Werror (the
// standalone HDRFLAGS syntax check caught exactly that at this table;
// IntelPlaneProgram.hpp follows the same rule). The table holds literals
// only, so it is constant-initialised and needs no runtime guard. An index
// past the table returns a null pointer rather than a row, so an off-by-one
// walk cannot yield a register.
static inline const IGGtRegSemantics *igGtRegSemanticsRow(IGU32 index)
{
    static const IGGtRegSemantics table[IG_GTRS_ROW_COUNT] = {
        // Wake. fw_set()/fw_clear() store _MASKED_BIT_ENABLE/_DISABLE into
        // reg_set; acquisition is judged on the ack register, never the
        // request.
        { "FORCEWAKE_RENDER_GEN9", IG_GTRS_BASE_ABSOLUTE, 0xA278u, 32u,
          IG_GTRS_KIND_MASKED, IG_GTRS_VERIFY_ACK_REGISTER, 0x0u, 0xD84u,
          "intel_gt_regs.h:909", "intel_uncore.c:125-126",
          "intel_gt_regs.h:59", "" },
        { "FORCEWAKE_GT_GEN9", IG_GTRS_BASE_ABSOLUTE, 0xA188u, 32u,
          IG_GTRS_KIND_MASKED, IG_GTRS_VERIFY_ACK_REGISTER, 0x0u, 0x130044u,
          "intel_gt_regs.h:862", "intel_uncore.c:125-126",
          "intel_gt_regs.h:1500", "" },
        // Map. gen8_set_pte() is a whole-entry writeq; the mapping is uncached
        // from version 11 (intel_ggtt.c:207-210), which is what makes the
        // readback check named at :204-205 meaningful.
        { "gen8_set_pte", IG_GTRS_BASE_GGTT_PTE, 0x0u, 64u,
          IG_GTRS_KIND_PLAIN, IG_GTRS_VERIFY_READBACK_EQUAL, 0x0u, 0x0u,
          "intel_ggtt.c:430", "intel_ggtt.c:430-433",
          "intel_ggtt.c:204-205", "" },
        // Engine init, BCS0-relative. RING_HWS_PGA is an unmasked store
        // followed by a posting read; upstream never compares, so equality is
        // the reading of a plain register rather than an upstream assertion,
        // and a mismatch is a refusal rather than a diagnosis.
        { "RING_HWS_PGA", IG_GTRS_BASE_ENGINE, 0x80u, 32u,
          IG_GTRS_KIND_PLAIN, IG_GTRS_VERIFY_READBACK_EQUAL, 0x0u, 0x0u,
          "intel_engine_regs.h:66", "intel_execlists_submission.c:2947-2949",
          "intel_execlists_submission.c:2950", "" },
        // The CSB write pointer (GEN11_CSB_WRITE_PTR_MASK) is advanced by the
        // hardware: after a reset it starts writing CSB entry [0]
        // (intel_execlists_submission.c:2823-2830). Only the read pointer is
        // ours.
        { "RING_CONTEXT_STATUS_PTR", IG_GTRS_BASE_ENGINE, 0x3A0u, 32u,
          IG_GTRS_KIND_MASKED, IG_GTRS_VERIFY_MASKED_FIELD, 0xFu, 0x0u,
          "intel_engine_regs.h:209", "intel_execlists_submission.c:2818-2819",
          "i915_reg_defs.h:194", "intel_lrc_reg.h:72" },
        // Upstream sets GEN11_GFX_DISABLE_LEGACY_MODE as a masked bit. BCS0
        // recovery also sets GEN12_GFX_PREFETCH_DISABLE (bit 10), as required
        // by Wa_22011802037 (intel_engine_cs.c:1636-1642). Both fields are
        // checked as masked configuration and restored before releasing DMA.
        { "RING_MODE_GEN7", IG_GTRS_BASE_ENGINE, 0x29Cu, 32u,
          IG_GTRS_KIND_MASKED, IG_GTRS_VERIFY_MASKED_FIELD, 0x0u, 0x0u,
          "intel_engine_regs.h:192", "intel_execlists_submission.c:2940-2943",
          "i915_reg_defs.h:194", "" },
        // MODE_IDLE (bit 9) is engine status, set by the hardware after
        // STOP_RING and read at intel_engine_cs.c:1859.
        { "RING_MI_MODE", IG_GTRS_BASE_ENGINE, 0x9Cu, 32u,
          IG_GTRS_KIND_MASKED, IG_GTRS_VERIFY_MASKED_FIELD, 0x200u, 0x0u,
          "intel_engine_regs.h:73", "intel_execlists_submission.c:2945",
          "i915_reg_defs.h:194", "intel_engine_regs.h:77" },
        // Submit. write_desc() stores port n at submit_reg + n * 2 dwords, low
        // dword then high (:729-730), and the queue is not cleared after it is
        // submitted (:926-927), so its readback cannot show that a load
        // happened.
        { "RING_EXECLIST_SQ_CONTENTS", IG_GTRS_BASE_ENGINE, 0x510u, 32u,
          IG_GTRS_KIND_WRITE_ONLY, IG_GTRS_VERIFY_INDIRECT_ONLY, 0x0u, 0x0u,
          "intel_engine_regs.h:232", "intel_execlists_submission.c:729",
          "intel_execlists_submission.c:926-927", "" },
        { "RING_EXECLIST_SQ_CONTENTS", IG_GTRS_BASE_ENGINE, 0x514u, 32u,
          IG_GTRS_KIND_WRITE_ONLY, IG_GTRS_VERIFY_INDIRECT_ONLY, 0x0u, 0x0u,
          "intel_engine_regs.h:232", "intel_execlists_submission.c:730",
          "intel_execlists_submission.c:926-927", "" },
        { "RING_EXECLIST_SQ_CONTENTS", IG_GTRS_BASE_ENGINE, 0x518u, 32u,
          IG_GTRS_KIND_WRITE_ONLY, IG_GTRS_VERIFY_INDIRECT_ONLY, 0x0u, 0x0u,
          "intel_engine_regs.h:232", "intel_execlists_submission.c:729",
          "intel_execlists_submission.c:926-927", "" },
        { "RING_EXECLIST_SQ_CONTENTS", IG_GTRS_BASE_ENGINE, 0x51Cu, 32u,
          IG_GTRS_KIND_WRITE_ONLY, IG_GTRS_VERIFY_INDIRECT_ONLY, 0x0u, 0x0u,
          "intel_engine_regs.h:232", "intel_execlists_submission.c:730",
          "intel_execlists_submission.c:926-927", "" },
        // EL_CTRL_LOAD is the trigger; the evidence is the CSB update the
        // reset path checks for (:2835).
        { "RING_EXECLIST_CONTROL", IG_GTRS_BASE_ENGINE, 0x550u, 32u,
          IG_GTRS_KIND_DOORBELL, IG_GTRS_VERIFY_INDIRECT_ONLY, 0x0u, 0x0u,
          "intel_engine_regs.h:234", "intel_execlists_submission.c:941",
          "intel_execlists_submission.c:2835", "" },
        // Stage 5 (GT-2, iggt-bringup=5): the BCS0 interrupt.
        // Tiger Lake takes gen11_irq_handler()
        // (i915_irq.c:560-593), and BCS0 is bank 0, bit GEN11_BCS
        // (intel_gt_regs.h:1571), so every indexed row is instance 0.
        //
        // Engine mask, BCS0-relative. gen8_logical_ring_enable_irq() stores
        // ~(irq_enable_mask | irq_keep_mask), an unmasked value, and posts a
        // read of the same register; the disable path stores ~irq_keep_mask
        // (:3268). cleanup() restores what it changed.
        { "RING_IMR", IG_GTRS_BASE_ENGINE, 0xA8u, 32u,
          IG_GTRS_KIND_PLAIN, IG_GTRS_VERIFY_READBACK_EQUAL, 0x0u, 0x0u,
          "intel_engine_regs.h:80", "intel_execlists_submission.c:3261-3262",
          "intel_execlists_submission.c:3263", "" },
        // GT engine-class enable and BCS mask. gen11_gt_irq_reset() stores 0
        // and ~0 (intel_gt_irq.c:218, :227); postinstall stores the enable
        // and the unmask below. No vendored line reads either back, so the
        // evidence is the BCS bit in the next GEN11_GT_INTR_DW sample.
        { "GEN11_RENDER_COPY_INTR_ENABLE", IG_GTRS_BASE_ABSOLUTE, 0x190030u,
          32u, IG_GTRS_KIND_WRITE_ONLY, IG_GTRS_VERIFY_INDIRECT_ONLY, 0x0u,
          0x0u, "intel_gt_regs.h:1588", "intel_gt_irq.c:293",
          "intel_gt_irq.c:157", "" },
        { "GEN11_BCS_RSVD_INTR_MASK", IG_GTRS_BASE_ABSOLUTE, 0x1900A0u, 32u,
          IG_GTRS_KIND_WRITE_ONLY, IG_GTRS_VERIFY_INDIRECT_ONLY, 0x0u, 0x0u,
          "intel_gt_regs.h:1615", "intel_gt_irq.c:302",
          "intel_gt_irq.c:157", "" },
        // Master, SHARED by GT and display. Bit 31 (GEN11_MASTER_IRQ,
        // i915_reg.h:2600) is the enable; the bits below it are level
        // indications, GEN11_GT_DW_IRQ(bank) for GT and GEN11_DISPLAY_IRQ for
        // the display (i915_reg.h:2603-2604), which light up again while the
        // master is off (i915_irq.c:546-551). The DG1 handler acks them by
        // writing the sample back (:636-637), which is the WRITE_1_TO_CLEAR
        // evidence. GT-2 makes only the two stores gen11_irq_handler() makes:
        // 0 on entry (:544) and GEN11_MASTER_IRQ on exit (:557, :586).
        // GEN11_DISPLAY_IRQ is the display's bit: GT-2 reads and ignores it,
        // never acks it, and writes no display IER/IMR.
        { "GEN11_GFX_MSTR_IRQ", IG_GTRS_BASE_ABSOLUTE, 0x190010u, 32u,
          IG_GTRS_KIND_WRITE_1_TO_CLEAR, IG_GTRS_VERIFY_INDIRECT_ONLY,
          0x10000u, 0x0u, "i915_reg.h:2599", "i915_irq.c:636-637",
          "i915_irq.c:546-552", "i915_reg.h:2603" },
        // Selector and identity, bank 0. Writing BIT(bit) to the selector
        // latches that source into the identity register, which is polled
        // for GEN11_INTR_DATA_VALID (:46-50) and then acked by writing that
        // bit back (:58-59).
        { "GEN11_IIR_REG_SELECTOR", IG_GTRS_BASE_ABSOLUTE, 0x190070u, 32u,
          IG_GTRS_KIND_DOORBELL, IG_GTRS_VERIFY_INDIRECT_ONLY, 0x0u, 0x0u,
          "intel_gt_regs.h:1612", "intel_gt_irq.c:40",
          "intel_gt_irq.c:48", "" },
        { "GEN11_INTR_IDENTITY_REG", IG_GTRS_BASE_ABSOLUTE, 0x190060u, 32u,
          IG_GTRS_KIND_WRITE_1_TO_CLEAR, IG_GTRS_VERIFY_INDIRECT_ONLY, 0x0u,
          0x0u, "intel_gt_regs.h:1598", "intel_gt_irq.c:58-59",
          "intel_gt_irq.c:48", "" },
        // Bank 0 status. Sampled once per interrupt (:157); once every
        // source in it is served, the sample is written back to clear it
        // (:165-166).
        { "GEN11_GT_INTR_DW", IG_GTRS_BASE_ABSOLUTE, 0x190018u, 32u,
          IG_GTRS_KIND_WRITE_1_TO_CLEAR, IG_GTRS_VERIFY_INDIRECT_ONLY, 0x0u,
          0x0u, "intel_gt_regs.h:1562", "intel_gt_irq.c:166",
          "intel_gt_irq.c:157", "" },
        // Reset (INTEL-RESET, t-2f4e93): the callback-based executor in
        // IntelGtReset.hpp writes these through IntelGtBringup::write32().
        //
        // Ready-for-reset handshake, BCS0-relative.
        // gen8_engine_reset_prepare() reads RING_RESET_CTL into reg
        // (intel_reset.c:566, :573), stores
        // _MASKED_BIT_ENABLE(RESET_CTL_REQUEST_RESET) (:585, :592) and waits
        // up to 700 us for the hardware to set READY_TO_RESET (:586-587,
        // :593-594); gen8_engine_reset_cancel() drops the request with
        // _MASKED_BIT_DISABLE (:606-608). As for RING_MI_MODE, the field
        // written is the masked request and the hardware-owned bit is the
        // handshake waited on, so READY_TO_RESET is never compared.
        // CAT_ERROR (bit 2, intel_engine_regs.h:104) is hardware-set and cleared
        // (:574-583) too. Exclude it even if a mask selects it; the bring-up
        // does not take the CAT_ERROR bypass.
        { "RING_RESET_CTL", IG_GTRS_BASE_ENGINE, 0xD0u, 32u,
          IG_GTRS_KIND_MASKED, IG_GTRS_VERIFY_MASKED_FIELD, 0x6u, 0x0u,
          "intel_engine_regs.h:103", "intel_reset.c:592",
          "i915_reg_defs.h:194", "intel_engine_regs.h:104-105" },
        // Domain reset, absolute. gen6_hw_domain_reset() stores the domain
        // mask (intel_reset.c:299) and waits up to 2 ms for every requested
        // bit to read 0 (:302-305): the store starts the reset and the
        // hardware clears it, so a readback equal to the write means
        // "still resetting". GDRST is outside the GT power well, so neither
        // the store nor the poll takes forcewake (:294-296). Below
        // IP_VER(12, 70), Tiger Lake included, the store and poll run twice
        // (:291, :298-306), then everything settles for 50 us (:316). The
        // bring-up stores GEN11_GRDOM_BLT only (intel_gt_regs.h:698), the
        // BCS0 reset domain (intel_engine_cs.c:403), and never
        // GEN11_GRDOM_FULL (intel_gt_regs.h:670).
        { "GEN6_GDRST", IG_GTRS_BASE_ABSOLUTE, 0x941Cu, 32u,
          IG_GTRS_KIND_SELF_CLEARING, IG_GTRS_VERIFY_POLL_CLEARED, 0x0u,
          0x0u, "intel_gt_regs.h:661", "intel_reset.c:299",
          "intel_reset.c:302-305", "" },
        // TGL COPY engine default: wa_masked_field_set expands to a masked
        // register operation (intel_workarounds.c:323-327).
        { "RING_CMD_CCTL", IG_GTRS_BASE_ENGINE, 0xC4u, 32u,
          IG_GTRS_KIND_MASKED, IG_GTRS_VERIFY_MASKED_FIELD, 0x0u, 0x0u,
          "intel_engine_regs.h:86", "intel_workarounds.c:2193-2196",
          "i915_reg_defs.h:194", "" },
        // BLIT_CCTL is unmasked (wa_write_clr_set, :246-249). Its normal
        // context update uses LRI; this MMIO row is for stopped-engine restore.
        // The generic WA application reads back at :1759-1764 and verifies the
        // selected fields. Whole-value equality here is deliberately stricter:
        // restoration must preserve every bit of the validated cold sample.
        { "BLIT_CCTL", IG_GTRS_BASE_ENGINE, 0x204u, 32u,
          IG_GTRS_KIND_PLAIN, IG_GTRS_VERIFY_READBACK_EQUAL, 0x0u, 0x0u,
          "intel_engine_regs.h:136", "intel_workarounds.c:873-876",
          "intel_workarounds.c:1759-1764", "" },
    };

    if (index >= IG_GTRS_ROW_COUNT)
        return nullptr;
    return &table[index];
}

// Exact 32-bit register lookup, never a range/nearest-row match. Engine rows
// refer only to the BCS0 instance owned by this bring-up. The PTE row describes
// writeq() (intel_ggtt.c:430-433), not MMIO offset zero or either 32-bit half of
// a PTE, so it is excluded regardless of the requested width.
static inline const IGGtRegSemantics *igGtRegSemanticsForMmio(
    IGU32 offset, IGU32 widthBits, IGU64 barBytes)
{
    if (widthBits != 32u || (offset & 3u) || (IGU64)offset + 4u > barBytes)
        return nullptr;
    const IGGtRegSemantics *found = nullptr;
    for (IGU32 i = 0u; i < IG_GTRS_ROW_COUNT; ++i) {
        const IGGtRegSemantics *row = igGtRegSemanticsRow(i);
        if (!row || row->widthBits != widthBits) continue;
        IGU64 address = row->offset;
        if (row->base == IG_GTRS_BASE_ENGINE)
            address += IG_GTRS_BCS0_BASE_I915_0x22000;
        else if (row->base != IG_GTRS_BASE_ABSOLUTE)
            continue;
        if (address != offset) continue;
        if (found) return nullptr;
        found = row;
    }
    return found;
}

#define IG_GTRS_WRITE_NOT_ATTEMPTED           0u
#define IG_GTRS_WRITE_ISSUED                  1u
#define IG_GTRS_WRITE_READBACK_MATCHED        2u
#define IG_GTRS_WRITE_BAD_IO                  3u
#define IG_GTRS_WRITE_BAD_LOCATION            4u
#define IG_GTRS_WRITE_BAD_SEMANTICS           5u
#define IG_GTRS_WRITE_STORE_FAILED            6u
#define IG_GTRS_WRITE_READBACK_UNAVAILABLE    7u
#define IG_GTRS_WRITE_READBACK_MISMATCH       8u
#define IG_GTRS_WRITE_LIMIT                  9u

struct IGGtRegWriteIo {
    void *context;
    // The store includes the platform ordering barrier. True means issued,
    // not completed; false does not prove that hardware was untouched.
    bool (*store)(void *, IGU32, IGU32);
    IGU32 (*load)(void *, IGU32);
};

struct IGGtRegWriteResult {
    const IGGtRegSemantics *row;
    IGU32 compareMask;
    IGU32 readback;
    bool storeAttempted;
    bool issued;
    bool readAttempted;
};

static inline bool igGtRegWriteAccepted(IGU32 verdict)
{
    return verdict == IG_GTRS_WRITE_ISSUED || verdict == IG_GTRS_WRITE_READBACK_MATCHED;
}

static inline const char *igGtRegWriteVerdictName(IGU32 verdict)
{
    switch (verdict) {
    case IG_GTRS_WRITE_NOT_ATTEMPTED:        return "not-attempted";
    case IG_GTRS_WRITE_ISSUED:               return "issued-completion-not-checked";
    case IG_GTRS_WRITE_READBACK_MATCHED:     return "software-field-readback-matched";
    case IG_GTRS_WRITE_BAD_IO:               return "invalid-write-callbacks";
    case IG_GTRS_WRITE_BAD_LOCATION:         return "unknown-unaligned-outside-or-wrong-width-register";
    case IG_GTRS_WRITE_BAD_SEMANTICS:        return "unsupported-register-semantics";
    case IG_GTRS_WRITE_STORE_FAILED:         return "store-callback-failed";
    case IG_GTRS_WRITE_READBACK_UNAVAILABLE: return "readback-unavailable-or-all-ones-configuration";
    case IG_GTRS_WRITE_READBACK_MISMATCH:    return "software-field-readback-mismatch";
    default:                                return "unknown-write-verdict";
    }
}

// One store, followed by at most one legitimate readback. ACK_REGISTER and
// POLL_CLEARED belong to the caller's bounded waits (intel_uncore.c:124-126;
// intel_reset.c:299-305,592-594). INDIRECT_ONLY has no same-location evidence.
// A masked write selecting no software bits also reports issuance only.
// POLICY: all-ones reads remain conservatively unavailable, even for a valid
// all-masked RING_IMR, because this interface cannot distinguish those cases.
// The caller owns stable mapping and non-aliasing callback/result storage.
static inline IGU32 igGtRegWrite32(const IGGtRegWriteIo *io, IGU64 barBytes,
                                   IGU32 offset, IGU32 value, IGGtRegWriteResult *out)
{
    if (!out) return IG_GTRS_WRITE_BAD_IO;
    *out = IGGtRegWriteResult{};
    out->row = igGtRegSemanticsForMmio(offset, 32u, barBytes);
    if (!out->row) return IG_GTRS_WRITE_BAD_LOCATION;
    if (!io || !io->context || !io->store) return IG_GTRS_WRITE_BAD_IO;

    const IGGtRegSemantics &row = *out->row;
    switch (row.verify) {
    case IG_GTRS_VERIFY_READBACK_EQUAL:
        if (row.kind != IG_GTRS_KIND_PLAIN || row.hwOwnedMask)
            return IG_GTRS_WRITE_BAD_SEMANTICS;
        out->compareMask = ~0u;
        break;
    case IG_GTRS_VERIFY_MASKED_FIELD:
        if (row.kind != IG_GTRS_KIND_MASKED) return IG_GTRS_WRITE_BAD_SEMANTICS;
        out->compareMask = (value >> IG_GTRS_MASK_SHIFT_I915_16) & ~row.hwOwnedMask;
        break;
    case IG_GTRS_VERIFY_ACK_REGISTER:
        if (row.kind != IG_GTRS_KIND_MASKED || !row.ackOffset)
            return IG_GTRS_WRITE_BAD_SEMANTICS;
        break;
    case IG_GTRS_VERIFY_INDIRECT_ONLY:
        if (row.kind != IG_GTRS_KIND_WRITE_ONLY && row.kind != IG_GTRS_KIND_DOORBELL &&
            row.kind != IG_GTRS_KIND_WRITE_1_TO_CLEAR) return IG_GTRS_WRITE_BAD_SEMANTICS;
        break;
    case IG_GTRS_VERIFY_POLL_CLEARED:
        if (row.kind != IG_GTRS_KIND_SELF_CLEARING) return IG_GTRS_WRITE_BAD_SEMANTICS;
        break;
    default:
        return IG_GTRS_WRITE_BAD_SEMANTICS;
    }
    if (out->compareMask && !io->load) return IG_GTRS_WRITE_BAD_IO;

    out->storeAttempted = true;
    if (!io->store(io->context, offset, value)) return IG_GTRS_WRITE_STORE_FAILED;
    out->issued = true;
    if (!out->compareMask) return IG_GTRS_WRITE_ISSUED;
    out->readAttempted = true;
    out->readback = io->load(io->context, offset);
    if (out->readback == 0xFFFFFFFFu) return IG_GTRS_WRITE_READBACK_UNAVAILABLE;
    if ((out->readback & out->compareMask) != (value & out->compareMask))
        return IG_GTRS_WRITE_READBACK_MISMATCH;
    return IG_GTRS_WRITE_READBACK_MATCHED;
}

#endif // IntelGtRegSemantics_hpp
