//
// IntelGtWaBb.hpp
// Pure Tiger Lake Gen12 per-context workaround batch pages.
//
// Linux gives every Gen12 logical-ring context two pages past its engine-state
// image (intel_lrc.c:1082-1083), and lrc_update_regs() fills them whenever
// ce->wa_bb_page is set (intel_lrc.c:1556-1567):
//   - setup_indirect_ctx_bb() (:1462-1481) runs gen12_emit_indirect_ctx_rcs()
//     (:1347-1371) on RCS, or gen12_emit_indirect_ctx_xcs() (:1373-1387) on
//     every other class, into the first page, pads it with MI_NOOP to a
//     cacheline, writes the predicate-disable block at DG2_PREDICATE_RESULT_BB
//     and points value slots 0x15 and 0x17 at the batch
//     (lrc_setup_indirect_ctx(), :800-815);
//   - setup_per_ctx_bb() (:1443-1460) terminates the second page and points
//     value slot 0x13 at it (lrc_setup_bb_per_ctx(), :788-798).
// The engine-global wa_ctx batch is not a Gen12 path: lrc_init_wa_ctx() returns
// before building it for GRAPHICS_VER >= 11 (:1846-1848), and :1563-1564
// asserts the two never coexist. Linux does this for every Gen12 context,
// including the BCS0 context composed by IntelGtBringup::buildContext().
//
// This header composes both pages and the three slot values for one context at
// a caller-chosen GGTT address, and installs the slot values into a
// register-state page whose first block IntelGtLrc.hpp has already composed.
// igGtWaBbWriteBcs0Context() is the bounded, BCS0-only integration entry point:
// it derives the page index from Linux's COPY context size, checks the CPU
// reservation and contiguous GGTT mapping, then calls the page/slot owners.
//
// DEPENDENCY-FREE, same rule as every other header in phase0-kext/: one quoted
// sibling include, no IOKit types, no allocation, no MMIO, no sleeps.
//
// EVIDENCE. Every *_I915_* constant and emitted dword carries a file:LINE
// comment against the vendored Linux v6.12 copy in reference/i915. *_POLICY_*
// constants are this tree's choices and say why.
//
// BCS0 SOURCE FACTS (Linux v6.12, not hardware measurements):
//   - intel_engine_cs.c:50,269-271,335-339 gives COPY a two-page context,
//     INCLUDING its HWSP. intel_lrc.c:1076-1084 appends two workaround pages.
//     This driver has no CONFIG_DRM_I915_DEBUG_GEM redzone (:1078-1079), so
//     INDIRECT_CTX is page 2 and PER_CTX_BB page 3, never the pool's ring page.
//   - Aux-table invalidation DOES emit for TGL BCS0. gen8_engine_cs.c:173-174
//     selects GEN12_BCS0_AUX_INV; :196 requires !HAS_FLAT_CCS. i915_drv.h:733
//     reads has_flat_ccs, which tgl_info and its feature chain leave zero
//     (i915_pci.c:413-420,477-481,606-611,634-647).
//     gen8_engine_cs.c:207-218 emits eight
//     dwords, after the timestamp and restore-scratch commands on COPY
//     (intel_lrc.c:1376-1386). The register is an absolute primary-GT offset,
//     not BCS-relative; TGL has no extra/media GT GSI displacement
//     (i915_pci.c:642-647; intel_gt.c:904-932,958-965).
//   - intel_engine.h:33-34 defines CACHELINE_BYTES=64 and CACHELINE_DWORDS.
//   - NEEDS_FASTCOLOR_BLT_WABB (intel_gt.h:93-95) requires
//     intel_gt_needs_wa_16018031267(), IP 12.55..12.71 (intel_gt.c:1027-1031).
//     TGL is IP 12.0 (i915_pci.c:44-46,634-647), so its PER_CTX page holds
//     only the terminating MI_BATCH_BUFFER_END (intel_lrc.c:1454-1455).
//
// INCOMPLETE RAW HELPERS. The generic page/slot API predates BCS0 integration:
//   - RCS and other XCS classes still omit their aux-table invalidation. The
//     RCS batch is a partial rehearsal, NOT a complete runnable workaround
//     sequence. Only BCS0 is used by the bounded context writer below.
//   - The RCS-only IP/stepping branches below are retained as a rehearsal;
//     IS_GFX_GT_IP_RANGE/STEP (intel_gt.h:20-24,56-59) and IS_DG2/G11
//     (i915_drv.h:531,551-552) exclude the non-TGL paths at graphics IP 12.0:
//     Wa_18022495364 (:1360-1362, IP 12.0..12.10) is emitted on RCS;
//     Wa_16013000631 (:1354-1356, :1379-1384, DG2-G11) and Wa_16014892111
//     (:1364-1368, IP 12.70/12.71 or DG2) are not.
//   - The generic page writer accepts a caller-selected waBbPage and checks
//     only the PPHWSP/state-page minimum. The BCS0 context writer fixes the
//     source-derived page index and additionally checks backing/residency.
//
// A green host suite says every emitted dword and slot value matches the
// vendored source and that every refusal leaves the caller's span untouched.
// It does not say Tiger Lake runs the batch: nothing in this tree has submitted
// a context that carries these pages. RCS/other-XCS gaps remain as above.
//
#ifndef IntelGtWaBb_hpp
#define IntelGtWaBb_hpp

#include "IntelGtLrc.hpp"

// ---------------------------------------------------------------------------
// Geometry. Offsets are from the start of the context image,
// i915_ggtt_offset(ce->state), unless a comment says otherwise.
// ---------------------------------------------------------------------------

// intel_gtt.h:45,49 I915_GTT_PAGE_SIZE = I915_GTT_PAGE_SIZE_4K = BIT_ULL(12),
// the bound both setup functions check their batch against
// (intel_lrc.c:1457, :1471).
#define IG_GTWA_PAGE_BYTES_I915_0x1000              0x1000u
#define IG_GTWA_PAGE_DWORDS_I915_0x400              0x400u
// intel_lrc.c:1083 INDIRECT_CTX and PER_CTX_BB need separate pages, and
// context_wabb() puts PER_CTX_BB one page after INDIRECT_CTX (:1006-1007).
#define IG_GTWA_PAGE_COUNT_I915_2                   2u
#define IG_GTWA_SPAN_DWORDS_I915_0x800              0x800u
#define IG_GTWA_PER_CTX_FIRST_DWORD_I915_0x400      0x400u
// intel_lrc.h:23-27 LRC_PPHWSP_PN 0 and LRC_PPHWSP_SZ 1, so LRC_STATE_PN is 1
// and LRC_STATE_OFFSET one page. The wa pages may overlap neither page.
#define IG_GTWA_LRC_STATE_OFFSET_I915_0x1000        0x1000u
#define IG_GTWA_FIRST_WA_PAGE_I915_2                2u
// intel_engine_cs.c:50 GEN8_LR_CONTEXT_OTHER_SIZE (2 * PAGE_SIZE), returned
// for COPY_ENGINE_CLASS at :335-339. Includes the HWSP (:269-271).
// intel_lrc.c:1076-1084 then puts wa_bb_page at this size / PAGE_SIZE;
// POLICY: no optional Linux debug redzone in this driver's context backing.
#define IG_GTWA_BCS0_CONTEXT_PAGES_I915_2           2u
// intel_lrc.h:141 DG2_PREDICATE_RESULT_BB (2048): where setup_indirect_ctx_bb()
// writes the predicate-disable block (:1476), and the ceiling on the padded
// INDIRECT_CTX batch (:1475). In dwords from the INDIRECT_CTX page.
#define IG_GTWA_PREDICATE_BB_DWORD_I915_0x200       0x200u
// intel_lrc.h:140 DG2_PREDICATE_RESULT_WA (PAGE_SIZE - sizeof(u64)), in bytes
// from the INDIRECT_CTX page.
#define IG_GTWA_PREDICATE_RESULT_BYTES_I915_0xFF8   0xFF8u

// intel_engine.h:33 CACHELINE_BYTES, :34 CACHELINE_DWORDS (bytes / sizeof(u32)).
#define IG_GTWA_CACHELINE_BYTES_I915_64             64u
#define IG_GTWA_CACHELINE_DWORDS_I915_16            16u
// POLICY: every address the pages and slots carry is a single dword
// (intel_lrc.c:1264, :1049, :794-795, :809-810), so both pages must end at or
// below 4 GiB.
#define IG_GTWA_GGTT_CEILING_POLICY_0x100000000     0x100000000ull
// POLICY: private scratch for the INDIRECT_CTX batch, two cachelines, which is
// the padded BCS0 length (and the partial RCS rehearsal length). A longer
// batch is refused before caller memory is touched.
#define IG_GTWA_SCRATCH_DWORDS_POLICY_32            32u

// ---------------------------------------------------------------------------
// Context-image slots, in dwords from the start of the register-state page,
// the origin IntelGtLrc.hpp and IntelGtRenderContext.hpp use. Linux writes
// each value into regs[x + 1], the dword after the OFFSET slot x.
// ---------------------------------------------------------------------------

// intel_lrc.c:722-723 lrc_ring_wa_bb_per_ctx() = 0x12 for GRAPHICS_VER >= 12,
// every engine class
#define IG_GTWA_PER_CTX_SLOT_I915_0x12              0x12u
#define IG_GTWA_PER_CTX_VALUE_SLOT_I915_0x13        0x13u
// intel_lrc.c:738 lrc_ring_indirect_ptr() = wa_bb_per_ctx + 2
#define IG_GTWA_INDIRECT_PTR_SLOT_I915_0x14         0x14u
#define IG_GTWA_INDIRECT_PTR_VALUE_SLOT_I915_0x15   0x15u
// intel_lrc.c:749 lrc_ring_indirect_offset() = indirect_ptr + 2
#define IG_GTWA_INDIRECT_OFFSET_SLOT_I915_0x16      0x16u
#define IG_GTWA_INDIRECT_OFFSET_VALUE_SLOT_I915_0x17 0x17u
// intel_lrc.c:710-711 lrc_ring_gpr0() = 0x74 for GRAPHICS_VER 12 below 12.55
#define IG_GTWA_GPR0_SLOT_I915_0x74                 0x74u
// intel_lrc.c:763-764 lrc_ring_cmd_buf_cctl() = 0xb6 for RENDER_CLASS at
// GRAPHICS_VER 12 below 12.55; every other class has none (:761-762), which is
// why only the RCS emitter runs gen12_emit_cmd_buf_wa().
#define IG_GTWA_CMD_BUF_CCTL_SLOT_I915_0xB6         0xB6u
// intel_lrc_reg.h:20 CTX_TIMESTAMP (0x22 + 1), already a VALUE slot
#define IG_GTWA_CTX_TIMESTAMP_SLOT_I915_0x23        0x23u

// ---------------------------------------------------------------------------
// Registers. Engine-relative offsets are spelled with base 0, as the emitters
// do, because MI_LRI_LRM_CS_MMIO makes the command streamer add its own base.
// ---------------------------------------------------------------------------

// intel_engine_regs.h:120 RING_BB_PER_CTX_PTR(base) = base + 0x1c0;
// :121 PER_CTX_BB_FORCE BIT(2); :122 PER_CTX_BB_VALID BIT(0)
#define IG_GTWA_BB_PER_CTX_PTR_REG_I915_0x1C0       0x1C0u
#define IG_GTWA_PER_CTX_BB_FORCE_I915_0x4           0x4u
#define IG_GTWA_PER_CTX_BB_VALID_I915_0x1           0x1u
// intel_engine_regs.h:124 RING_INDIRECT_CTX(base) = base + 0x1c4
#define IG_GTWA_INDIRECT_CTX_REG_I915_0x1C4         0x1C4u
// intel_engine_regs.h:125 RING_INDIRECT_CTX_OFFSET(base) = base + 0x1c8
#define IG_GTWA_INDIRECT_CTX_OFFSET_REG_I915_0x1C8  0x1C8u
// intel_lrc_reg.h:51 GEN12_CTX_RCS_INDIRECT_CTX_OFFSET_DEFAULT 0xD.
// lrc_ring_indirect_offset_default() returns it for every engine class at
// GRAPHICS_VER >= 12 (intel_lrc.c:774-775): there is no separate XCS default.
#define IG_GTWA_INDIRECT_CTX_OFFSET_DEFAULT_I915_0xD 0xDu
// intel_lrc.c:814 the default is shifted left by 6
#define IG_GTWA_INDIRECT_CTX_OFFSET_SHIFT_I915_6    6u
// intel_engine_regs.h:238 GEN8_RING_CS_GPR(base, n) = base + 0x600 + n * 8
#define IG_GTWA_CS_GPR0_REG_I915_0x600              0x600u
// intel_engine_regs.h:210 RING_CTX_TIMESTAMP(base) = base + 0x3a8
#define IG_GTWA_CTX_TIMESTAMP_REG_I915_0x3A8        0x3A8u
// intel_engine_regs.h:67 RING_CMD_BUF_CCTL(base) = base + 0x84
#define IG_GTWA_CMD_BUF_CCTL_REG_I915_0x084         0x084u
// intel_gt_regs.h:167 GEN12_CS_DEBUG_MODE2 _MMIO(0x20d8), an absolute offset
#define IG_GTWA_CS_DEBUG_MODE2_REG_I915_0x20D8      0x20D8u
// intel_gt_regs.h:168 INSTRUCTION_STATE_CACHE_INVALIDATE REG_BIT(6)
#define IG_GTWA_STATE_CACHE_INVALIDATE_I915_0x40    0x40u
// intel_gt_regs.h:341 GEN12_BCS0_AUX_INV _MMIO(0x4248), absolute GT offset.
#define IG_GTWA_BCS0_AUX_INV_REG_I915_0x4248        0x4248u
// intel_gt_regs.h:353 AUX_INV REG_BIT(0)
#define IG_GTWA_AUX_INV_I915_0x1                   0x1u

// ---------------------------------------------------------------------------
// MI encodings, intel_gpu_commands.h.
// ---------------------------------------------------------------------------

// :37 MI_INSTR(opcode, flags): the MI opcode sits at bit 23, above the flags
// and length field.
#define IG_GTWA_MI_OPCODE_SHIFT_I915_23             23u
// :42 MI_NOOP MI_INSTR(0, 0)
#define IG_GTWA_MI_OPCODE_NOOP_I915_0x00            0x00u
// :43 MI_SET_PREDICATE MI_INSTR(0x01, 0); :44 MI_SET_PREDICATE_DISABLE (0 << 0)
#define IG_GTWA_MI_OPCODE_SET_PREDICATE_I915_0x01   0x01u
#define IG_GTWA_MI_SET_PREDICATE_DISABLE_I915_0     0u
// :62 MI_BATCH_BUFFER_END MI_INSTR(0x0a, 0)
#define IG_GTWA_MI_OPCODE_BB_END_I915_0x0A          0x0Au
// intel_lrc.c:1054 MI_BATCH_BUFFER_END | BIT(15), the predicated end
#define IG_GTWA_MI_BB_END_PREDICATED_I915_0x8000    0x8000u
// :136 MI_STORE_DWORD_IMM_GEN4 MI_INSTR(0x20, 2); :139 MI_USE_GGTT (1 << 22)
#define IG_GTWA_MI_OPCODE_STORE_DWORD_IMM_I915_0x20 0x20u
#define IG_GTWA_MI_STORE_DWORD_IMM_LEN_I915_2       2u
#define IG_GTWA_MI_USE_GGTT_I915_0x400000           0x00400000u
// intel_lrc.c:1048, :1058 also OR in (4 - 2)
#define IG_GTWA_SDI_EXTRA_LEN_I915_2                2u
// :155 MI_LOAD_REGISTER_IMM(x) MI_INSTR(0x22, 2*(x)-1)
#define IG_GTWA_MI_OPCODE_LRI_I915_0x22             0x22u
// :157 MI_LRI_LRM_CS_MMIO REG_BIT(19)
#define IG_GTWA_MI_LRI_LRM_CS_MMIO_I915_0x80000     0x00080000u
// :158 MI_LRI_MMIO_REMAP_EN REG_BIT(17), used by gen12_emit_aux_table_inv().
#define IG_GTWA_MI_LRI_MMIO_REMAP_EN_I915_0x20000   0x00020000u
// :123 MI_SEMAPHORE_WAIT_TOKEN MI_INSTR(0x1c, 3)
#define IG_GTWA_MI_OPCODE_SEMAPHORE_WAIT_I915_0x1C  0x1Cu
#define IG_GTWA_MI_SEMAPHORE_WAIT_TOKEN_LEN_I915_3  3u
// :124 MI_SEMAPHORE_REGISTER_POLL (1 << 16), :125 MI_SEMAPHORE_POLL (1 << 15)
#define IG_GTWA_MI_SEMAPHORE_REGISTER_POLL_I915_0x10000 0x00010000u
#define IG_GTWA_MI_SEMAPHORE_POLL_I915_0x8000       0x00008000u
// :130 MI_SEMAPHORE_SAD_EQ_SDD (4 << 12)
#define IG_GTWA_MI_SEMAPHORE_SAD_EQ_SDD_I915_0x4000 0x00004000u
// :163 MI_SRM_LRM_GLOBAL_GTT (1<<22)
#define IG_GTWA_MI_SRM_LRM_GLOBAL_GTT_I915_0x400000 0x00400000u
// :177 MI_LOAD_REGISTER_MEM_GEN8 MI_INSTR(0x29, 2)
#define IG_GTWA_MI_OPCODE_LRM_I915_0x29             0x29u
#define IG_GTWA_MI_LRM_LEN_I915_2                   2u
// :178 MI_LOAD_REGISTER_REG MI_INSTR(0x2A, 1); :179 MI_LRR_SOURCE_CS_MMIO REG_BIT(18)
#define IG_GTWA_MI_OPCODE_LRR_I915_0x2A             0x2Au
#define IG_GTWA_MI_LRR_LEN_I915_1                   1u
#define IG_GTWA_MI_LRR_SOURCE_CS_MMIO_I915_0x40000  0x00040000u

// Dwords each emitter writes, one per *cs++ line.
#define IG_GTWA_TIMESTAMP_DWORDS_I915_10            10u   // intel_lrc.c:1260-1278
#define IG_GTWA_CMD_BUF_DWORDS_I915_7               7u    // intel_lrc.c:1304-1316
#define IG_GTWA_RESTORE_SCRATCH_DWORDS_I915_4       4u    // intel_lrc.c:1288-1294
#define IG_GTWA_STATE_CACHE_DWORDS_I915_3           3u    // intel_lrc.c:1341-1343
#define IG_GTWA_PREDICATE_DWORDS_I915_11            11u   // intel_lrc.c:1048-1063
#define IG_GTWA_AUX_INV_DWORDS_I915_8               8u    // gen8_engine_cs.c:207-218

// Writer verdicts.
#define IG_GTWA_WRITE_NOT_ATTEMPTED                 0u
#define IG_GTWA_WRITE_OK                            1u
#define IG_GTWA_WRITE_NULL_SPAN                     2u
#define IG_GTWA_WRITE_SPAN_TOO_SHORT                3u
#define IG_GTWA_WRITE_NULL_SLOTS                    4u
#define IG_GTWA_WRITE_BAD_ENGINE                    5u
#define IG_GTWA_WRITE_BAD_CONTEXT_ADDRESS           6u
#define IG_GTWA_WRITE_BAD_WA_PAGE                   7u
#define IG_GTWA_WRITE_ABOVE_GGTT_CEILING            8u
#define IG_GTWA_WRITE_BATCH_OVERSIZE                9u
#define IG_GTWA_WRITE_BLOCK_NOT_COMPOSED            10u
#define IG_GTWA_WRITE_BAD_SLOTS                     11u
#define IG_GTWA_WRITE_NOT_GGTT_RESIDENT              12u
#define IG_GTWA_WRITE_LIMIT                         13u

// The three value-slot dwords one context needs.
typedef struct IGGtWaBbSlots {
    IGU32 perCtxValue;              // value slot 0x13
    IGU32 indirectCtxValue;         // value slot 0x15
    IGU32 indirectCtxOffsetValue;   // value slot 0x17
} IGGtWaBbSlots;

static inline bool igGtWaBbSucceeded(IGU32 verdict)
{
    return verdict == IG_GTWA_WRITE_OK;
}

static inline const char *igGtWaBbVerdictName(IGU32 verdict)
{
    switch (verdict) {
    case IG_GTWA_WRITE_NOT_ATTEMPTED:       return "not attempted";
    case IG_GTWA_WRITE_OK:                  return "ok";
    case IG_GTWA_WRITE_NULL_SPAN:           return "null span";
    case IG_GTWA_WRITE_SPAN_TOO_SHORT:      return "span too short";
    case IG_GTWA_WRITE_NULL_SLOTS:          return "null slot values";
    case IG_GTWA_WRITE_BAD_ENGINE:          return "invalid engine";
    case IG_GTWA_WRITE_BAD_CONTEXT_ADDRESS: return "context address unaligned or above 4 GiB";
    case IG_GTWA_WRITE_BAD_WA_PAGE:         return "wa page overlaps the pphwsp or state page";
    case IG_GTWA_WRITE_ABOVE_GGTT_CEILING:  return "wa pages end above 4 GiB";
    case IG_GTWA_WRITE_BATCH_OVERSIZE:      return "indirect batch longer than its scratch";
    case IG_GTWA_WRITE_BLOCK_NOT_COMPOSED:  return "first context block not composed for this engine";
    case IG_GTWA_WRITE_BAD_SLOTS:           return "slot values not composed by this header";
    case IG_GTWA_WRITE_NOT_GGTT_RESIDENT:   return "context and wa pages not fully GGTT resident";
    default:                                return "unknown wa bb verdict";
    }
}

// ---------------------------------------------------------------------------
// Dword encoders.
// ---------------------------------------------------------------------------

static inline IGU32 igGtWaMiInstr(IGU32 opcode, IGU32 flags)
{
    return (opcode << IG_GTWA_MI_OPCODE_SHIFT_I915_23) | flags;
}

static inline IGU32 igGtWaMiNoop(void)
{
    return igGtWaMiInstr(IG_GTWA_MI_OPCODE_NOOP_I915_0x00, 0u);
}

static inline IGU32 igGtWaMiBatchBufferEnd(void)
{
    return igGtWaMiInstr(IG_GTWA_MI_OPCODE_BB_END_I915_0x0A, 0u);
}

// intel_lrc.c:1260-1262, :1288-1290, :1304-1306
static inline IGU32 igGtWaLrmHeader(void)
{
    return igGtWaMiInstr(IG_GTWA_MI_OPCODE_LRM_I915_0x29,
                         IG_GTWA_MI_LRM_LEN_I915_2) |
           IG_GTWA_MI_SRM_LRM_GLOBAL_GTT_I915_0x400000 |
           IG_GTWA_MI_LRI_LRM_CS_MMIO_I915_0x80000;
}

// intel_lrc.c:1268-1270, :1274-1276, :1312-1314
static inline IGU32 igGtWaLrrHeader(void)
{
    return igGtWaMiInstr(IG_GTWA_MI_OPCODE_LRR_I915_0x2A,
                         IG_GTWA_MI_LRR_LEN_I915_1) |
           IG_GTWA_MI_LRR_SOURCE_CS_MMIO_I915_0x40000 |
           IG_GTWA_MI_LRI_LRM_CS_MMIO_I915_0x80000;
}

// intel_lrc.c:1341 MI_LOAD_REGISTER_IMM(1) with no CS_MMIO flag, so the
// register offset after it is absolute.
static inline IGU32 igGtWaLriOneHeader(void)
{
    return igGtWaMiInstr(IG_GTWA_MI_OPCODE_LRI_I915_0x22, 2u * 1u - 1u);
}

// intel_lrc.c:1048, :1058
static inline IGU32 igGtWaStoreDwordGgttHeader(void)
{
    return igGtWaMiInstr(IG_GTWA_MI_OPCODE_STORE_DWORD_IMM_I915_0x20,
                         IG_GTWA_MI_STORE_DWORD_IMM_LEN_I915_2) |
           IG_GTWA_MI_USE_GGTT_I915_0x400000 |
           IG_GTWA_SDI_EXTRA_LEN_I915_2;
}

// GGTT address of a slot in the saved register-state page:
// i915_ggtt_offset(ce->state) + LRC_STATE_OFFSET + slot * sizeof(u32)
// (intel_lrc.c:1264-1265, :1292-1293, :1308-1309).
static inline IGU32 igGtWaStateSlotGgtt(IGU32 contextGgtt, IGU32 slot)
{
    return contextGgtt + IG_GTWA_LRC_STATE_OFFSET_I915_0x1000 + slot * 4u;
}

// lrc_indirect_bb() (intel_lrc.c:1040-1043) with context_wa_bb_offset()
// (:987-990): the INDIRECT_CTX page. PER_CTX_BB is the page after it.
static inline IGU64 igGtWaBbIndirectGgtt(IGU64 contextGgtt, IGU32 waBbPage)
{
    return contextGgtt + (IGU64)waBbPage * IG_GTWA_PAGE_BYTES_I915_0x1000;
}

// ---------------------------------------------------------------------------
// Emitters. Each mirrors its Linux function: it writes at cs and returns the
// dword after the last one it wrote. contextGgtt is i915_ggtt_offset(ce->state).
// ---------------------------------------------------------------------------

// gen12_emit_timestamp_wa() (intel_lrc.c:1257-1281)
static inline IGU32 *igGtWaEmitTimestamp(IGU32 contextGgtt, IGU32 *cs)
{
    *cs++ = igGtWaLrmHeader();                             // :1260-1262
    *cs++ = IG_GTWA_CS_GPR0_REG_I915_0x600;                // :1263
    *cs++ = igGtWaStateSlotGgtt(contextGgtt,
                                IG_GTWA_CTX_TIMESTAMP_SLOT_I915_0x23); // :1264-1265
    *cs++ = 0u;                                            // :1266
    *cs++ = igGtWaLrrHeader();                             // :1268-1270
    *cs++ = IG_GTWA_CS_GPR0_REG_I915_0x600;                // :1271
    *cs++ = IG_GTWA_CTX_TIMESTAMP_REG_I915_0x3A8;          // :1272
    *cs++ = igGtWaLrrHeader();                             // :1274-1276
    *cs++ = IG_GTWA_CS_GPR0_REG_I915_0x600;                // :1277
    *cs++ = IG_GTWA_CTX_TIMESTAMP_REG_I915_0x3A8;          // :1278
    return cs;
}

// gen12_emit_restore_scratch() (intel_lrc.c:1283-1297)
static inline IGU32 *igGtWaEmitRestoreScratch(IGU32 contextGgtt, IGU32 *cs)
{
    *cs++ = igGtWaLrmHeader();                             // :1288-1290
    *cs++ = IG_GTWA_CS_GPR0_REG_I915_0x600;                // :1291
    *cs++ = igGtWaStateSlotGgtt(contextGgtt,
                                IG_GTWA_GPR0_SLOT_I915_0x74 + 1u); // :1292-1293
    *cs++ = 0u;                                            // :1294
    return cs;
}

// gen12_emit_cmd_buf_wa() (intel_lrc.c:1299-1319), RCS only
static inline IGU32 *igGtWaEmitCmdBuf(IGU32 contextGgtt, IGU32 *cs)
{
    *cs++ = igGtWaLrmHeader();                             // :1304-1306
    *cs++ = IG_GTWA_CS_GPR0_REG_I915_0x600;                // :1307
    *cs++ = igGtWaStateSlotGgtt(contextGgtt,
                                IG_GTWA_CMD_BUF_CCTL_SLOT_I915_0xB6 + 1u); // :1308-1309
    *cs++ = 0u;                                            // :1310
    *cs++ = igGtWaLrrHeader();                             // :1312-1314
    *cs++ = IG_GTWA_CS_GPR0_REG_I915_0x600;                // :1315
    *cs++ = IG_GTWA_CMD_BUF_CCTL_REG_I915_0x084;           // :1316
    return cs;
}

// gen12_invalidate_state_cache() (intel_lrc.c:1338-1345), Wa_18022495364
static inline IGU32 *igGtWaEmitInvalidateStateCache(IGU32 *cs)
{
    *cs++ = igGtWaLriOneHeader();                          // :1341
    *cs++ = IG_GTWA_CS_DEBUG_MODE2_REG_I915_0x20D8;        // :1342
    *cs++ = igGtLrcMaskedEnable(IG_GTWA_STATE_CACHE_INVALIDATE_I915_0x40); // :1343
    return cs;
}

// Partial gen12_emit_indirect_ctx_rcs() rehearsal (intel_lrc.c:1347-1371).
static inline IGU32 *igGtWaEmitIndirectCtxRcs(IGU32 contextGgtt, IGU32 *cs)
{
    cs = igGtWaEmitTimestamp(contextGgtt, cs);             // :1350
    cs = igGtWaEmitCmdBuf(contextGgtt, cs);                // :1351
    cs = igGtWaEmitRestoreScratch(contextGgtt, cs);        // :1352
    // :1354-1356 Wa_16013000631 is DG2-G11 only: not emitted.
    // :1358 gen12_emit_aux_table_inv(): still omitted for RCS (see top).
    cs = igGtWaEmitInvalidateStateCache(cs);               // :1360-1362
    // :1364-1368 Wa_16014892111 is IP 12.70/12.71 or DG2: not emitted.
    return cs;
}

// gen12_emit_aux_table_inv() (gen8_engine_cs.c:199-221), TGL BCS0 only.
// The LRI and semaphore address are absolute primary-GT offsets. Neither
// MI_LRI_LRM_CS_MMIO nor the BCS engine base belongs in this sequence.
static inline IGU32 *igGtWaEmitAuxTableInvBcs0(IGU32 *cs)
{
    *cs++ = igGtWaLriOneHeader() | IG_GTWA_MI_LRI_MMIO_REMAP_EN_I915_0x20000;
    *cs++ = IG_GTWA_BCS0_AUX_INV_REG_I915_0x4248;
    *cs++ = IG_GTWA_AUX_INV_I915_0x1;
    *cs++ = igGtWaMiInstr(IG_GTWA_MI_OPCODE_SEMAPHORE_WAIT_I915_0x1C,
                         IG_GTWA_MI_SEMAPHORE_WAIT_TOKEN_LEN_I915_3) |
            IG_GTWA_MI_SEMAPHORE_REGISTER_POLL_I915_0x10000 |
            IG_GTWA_MI_SEMAPHORE_POLL_I915_0x8000 |
            IG_GTWA_MI_SEMAPHORE_SAD_EQ_SDD_I915_0x4000;
    *cs++ = 0u;
    *cs++ = IG_GTWA_BCS0_AUX_INV_REG_I915_0x4248;
    *cs++ = 0u;
    *cs++ = 0u;
    return cs;
}

// gen12_emit_indirect_ctx_xcs() (intel_lrc.c:1373-1387) on Tiger Lake.
// Complete for COPY only; the other XCS aux sequences remain unimplemented.
static inline IGU32 *igGtWaEmitIndirectCtxXcs(IGU32 contextGgtt,
                                             IGU32 engine, IGU32 *cs)
{
    cs = igGtWaEmitTimestamp(contextGgtt, cs);             // :1376
    cs = igGtWaEmitRestoreScratch(contextGgtt, cs);        // :1377
    // :1379-1384 Wa_16013000631 is DG2-G11 compute only: not emitted.
    // :1386: BCS0 has a valid AUX_INV register and TGL has no flat CCS.
    if (engine == IG_GT_ENGINE_BLT) { cs = igGtWaEmitAuxTableInvBcs0(cs); }
    return cs;
}

// setup_predicate_disable_wa() (intel_lrc.c:1045-1067). indirectGgtt is
// lrc_indirect_bb(ce).
static inline IGU32 *igGtWaEmitPredicateDisable(IGU32 indirectGgtt, IGU32 *cs)
{
    *cs++ = igGtWaStoreDwordGgttHeader();                  // :1048
    *cs++ = indirectGgtt + IG_GTWA_PREDICATE_RESULT_BYTES_I915_0xFF8; // :1049
    *cs++ = 0u;                                            // :1050
    *cs++ = 0u;                                            // :1051 no predication
    *cs++ = igGtWaMiBatchBufferEnd() |
            IG_GTWA_MI_BB_END_PREDICATED_I915_0x8000;      // :1054
    *cs++ = igGtWaMiInstr(IG_GTWA_MI_OPCODE_SET_PREDICATE_I915_0x01, 0u) |
            IG_GTWA_MI_SET_PREDICATE_DISABLE_I915_0;       // :1055
    *cs++ = igGtWaStoreDwordGgttHeader();                  // :1058
    *cs++ = indirectGgtt + IG_GTWA_PREDICATE_RESULT_BYTES_I915_0xFF8; // :1059
    *cs++ = 0u;                                            // :1060
    *cs++ = 1u;                                            // :1061 predicate next BB
    *cs++ = igGtWaMiBatchBufferEnd();                      // :1063
    return cs;
}

// ---------------------------------------------------------------------------
// Lengths and request checks.
// ---------------------------------------------------------------------------

// Dwords the engine's emitter writes before padding, or 0 for a bad engine.
static inline IGU32 igGtWaBbEmitDwords(IGU32 engine)
{
    if (igGtEngineBase(engine) == IG_GT_BASE_INVALID) { return 0u; }
    if (engine == IG_GT_ENGINE_RENDER) {
        return IG_GTWA_TIMESTAMP_DWORDS_I915_10 + IG_GTWA_CMD_BUF_DWORDS_I915_7 +
               IG_GTWA_RESTORE_SCRATCH_DWORDS_I915_4 +
               IG_GTWA_STATE_CACHE_DWORDS_I915_3;
    }
    return IG_GTWA_TIMESTAMP_DWORDS_I915_10 + IG_GTWA_RESTORE_SCRATCH_DWORDS_I915_4 +
           (engine == IG_GT_ENGINE_BLT ? IG_GTWA_AUX_INV_DWORDS_I915_8 : 0u);
}

// intel_lrc.c:1472-1473 pads with MI_NOOP up to the next cacheline. The page
// is page aligned, so pointer alignment equals alignment from its start.
static inline IGU32 igGtWaBbPaddedDwords(IGU32 dwords)
{
    const IGU32 line = IG_GTWA_CACHELINE_DWORDS_I915_16;
    return ((dwords + line - 1u) / line) * line;
}

// The padded INDIRECT_CTX length setup_indirect_ctx_bb() reports through
// value slot 0x15 (:1478-1480), or 0 for a bad engine.
static inline IGU32 igGtWaBbIndirectDwords(IGU32 engine)
{
    return igGtWaBbPaddedDwords(igGtWaBbEmitDwords(engine));
}

// Every refusal the slot and page writers share. contextGgtt is the GGTT
// address of the context image, PPHWSP first; waBbPage is ce->wa_bb_page.
static inline IGU32 igGtWaBbCheckRequest(IGU32 engine,
                                         IGU64 contextGgtt,
                                         IGU32 waBbPage)
{
    if (igGtEngineBase(engine) == IG_GT_BASE_INVALID) {
        return IG_GTWA_WRITE_BAD_ENGINE;
    }
    if (!igGtIsPageAligned(contextGgtt) ||
        contextGgtt >= IG_GTWA_GGTT_CEILING_POLICY_0x100000000) {
        return IG_GTWA_WRITE_BAD_CONTEXT_ADDRESS;
    }
    if (waBbPage < IG_GTWA_FIRST_WA_PAGE_I915_2) {
        return IG_GTWA_WRITE_BAD_WA_PAGE;
    }
    const IGU64 end = igGtWaBbIndirectGgtt(contextGgtt, waBbPage) +
                      (IGU64)IG_GTWA_PAGE_COUNT_I915_2 *
                      IG_GTWA_PAGE_BYTES_I915_0x1000;
    if (end > IG_GTWA_GGTT_CEILING_POLICY_0x100000000) {
        return IG_GTWA_WRITE_ABOVE_GGTT_CEILING;
    }
    // intel_lrc.c:1471 and :1475 bound the batch by a page and by
    // DG2_PREDICATE_RESULT_BB; the scratch bound is this header's own.
    const IGU32 padded = igGtWaBbIndirectDwords(engine);
    if (padded > IG_GTWA_SCRATCH_DWORDS_POLICY_32 ||
        padded > IG_GTWA_PREDICATE_BB_DWORD_I915_0x200) {
        return IG_GTWA_WRITE_BATCH_OVERSIZE;
    }
    return IG_GTWA_WRITE_OK;
}

// Fill the three slot values for a batch of indirectDwords at indirectGgtt.
static inline void igGtWaBbComposeSlots(IGU32 indirectGgtt,
                                        IGU32 indirectDwords,
                                        IGGtWaBbSlots *out)
{
    // setup_per_ctx_bb() :1458-1459 into lrc_setup_bb_per_ctx() :794-797
    out->perCtxValue = (indirectGgtt + IG_GTWA_PAGE_BYTES_I915_0x1000) |
                       IG_GTWA_PER_CTX_BB_FORCE_I915_0x4 |
                       IG_GTWA_PER_CTX_BB_VALID_I915_0x1;
    // setup_indirect_ctx_bb() :1478-1480 into lrc_setup_indirect_ctx() :809-810
    out->indirectCtxValue = indirectGgtt |
                            ((indirectDwords * 4u) /
                              IG_GTWA_CACHELINE_BYTES_I915_64);
    // lrc_setup_indirect_ctx() :813-814
    out->indirectCtxOffsetValue = IG_GTWA_INDIRECT_CTX_OFFSET_DEFAULT_I915_0xD
                                  << IG_GTWA_INDIRECT_CTX_OFFSET_SHIFT_I915_6;
}

// ---------------------------------------------------------------------------
// Public entry points.
// ---------------------------------------------------------------------------

// The slot values alone, without composing the pages. outSlots is zeroed first.
static inline IGU32 igGtWaBbSlotValues(IGU32 engine,
                                       IGU64 contextGgtt,
                                       IGU32 waBbPage,
                                       IGGtWaBbSlots *outSlots)
{
    if (outSlots == 0) { return IG_GTWA_WRITE_NULL_SLOTS; }
    outSlots->perCtxValue = 0u;
    outSlots->indirectCtxValue = 0u;
    outSlots->indirectCtxOffsetValue = 0u;

    const IGU32 check = igGtWaBbCheckRequest(engine, contextGgtt, waBbPage);
    if (!igGtWaBbSucceeded(check)) { return check; }

    igGtWaBbComposeSlots((IGU32)igGtWaBbIndirectGgtt(contextGgtt, waBbPage),
                         igGtWaBbIndirectDwords(engine), outSlots);
    return IG_GTWA_WRITE_OK;
}

// Compose both workaround pages into pages[0, IG_GTWA_SPAN_DWORDS_I915_0x800):
// INDIRECT_CTX in the first page, PER_CTX_BB in the second. pages is the CPU
// view of the two pages at GGTT contextGgtt + waBbPage * 4 KiB.
//
// The INDIRECT_CTX page is cleared first, as lrc_init_state() does
// (intel_lrc.c:1030-1031); then the padded batch and the predicate-disable
// block at dword 0x200 are written. Of the PER_CTX page only dword 0 is
// written: Linux clears one page and setup_per_ctx_bb() writes only the
// terminator, so the rest of that page is left as the caller supplied it.
//
// Every refusal returns before any pages dword is written. outSlots receives
// the three value-slot dwords and outIndirectDwords the padded batch length;
// both are zeroed first.
static inline IGU32 igGtWaBbWritePages(IGU32 *pages,
                                       IGU32 dwordCount,
                                       IGU32 engine,
                                       IGU64 contextGgtt,
                                       IGU32 waBbPage,
                                       IGGtWaBbSlots *outSlots,
                                       IGU32 *outIndirectDwords)
{
    if (outIndirectDwords != 0) { *outIndirectDwords = 0u; }
    if (outSlots != 0) {
        outSlots->perCtxValue = 0u;
        outSlots->indirectCtxValue = 0u;
        outSlots->indirectCtxOffsetValue = 0u;
    }
    if (pages == 0) { return IG_GTWA_WRITE_NULL_SPAN; }
    if (dwordCount < IG_GTWA_SPAN_DWORDS_I915_0x800) {
        return IG_GTWA_WRITE_SPAN_TOO_SHORT;
    }
    if (outSlots == 0) { return IG_GTWA_WRITE_NULL_SLOTS; }

    const IGU32 check = igGtWaBbCheckRequest(engine, contextGgtt, waBbPage);
    if (!igGtWaBbSucceeded(check)) { return check; }

    const IGU32 ctx = (IGU32)contextGgtt;
    const IGU32 indirect = (IGU32)igGtWaBbIndirectGgtt(contextGgtt, waBbPage);

    IGU32 scratch[IG_GTWA_SCRATCH_DWORDS_POLICY_32];
    for (IGU32 i = 0u; i < IG_GTWA_SCRATCH_DWORDS_POLICY_32; ++i) {
        scratch[i] = 0u;
    }

    // intel_lrc.c:1559-1561 picks the RCS emitter for RENDER_CLASS only.
    IGU32 *cs = scratch;
    if (engine == IG_GT_ENGINE_RENDER) {
        cs = igGtWaEmitIndirectCtxRcs(ctx, cs);
    } else {
        cs = igGtWaEmitIndirectCtxXcs(ctx, engine, cs);
    }
    IGU32 used = (IGU32)(cs - scratch);
    if (used != igGtWaBbEmitDwords(engine)) {
        return IG_GTWA_WRITE_BATCH_OVERSIZE;
    }
    // intel_lrc.c:1472-1473
    const IGU32 padded = igGtWaBbPaddedDwords(used);
    while (used < padded) { scratch[used++] = igGtWaMiNoop(); }

    // Validation is complete. Nothing above this point writes caller memory.
    for (IGU32 i = 0u; i < IG_GTWA_PAGE_DWORDS_I915_0x400; ++i) {
        pages[i] = 0u;
    }
    for (IGU32 i = 0u; i < padded; ++i) { pages[i] = scratch[i]; }
    // intel_lrc.c:1476
    igGtWaEmitPredicateDisable(indirect,
                               pages + IG_GTWA_PREDICATE_BB_DWORD_I915_0x200);
    // intel_lrc.c:1454-1455 PER_CTX_BB must manually terminate.
    pages[IG_GTWA_PER_CTX_FIRST_DWORD_I915_0x400] = igGtWaMiBatchBufferEnd();

    igGtWaBbComposeSlots(indirect, padded, outSlots);
    if (outIndirectDwords != 0) { *outIndirectDwords = padded; }
    return IG_GTWA_WRITE_OK;
}

// Preflight slot values and a register-state page whose first block is already
// composed by igGtLrcWriteFirstBlock() or igGtRcsWriteImage(); both leave value
// slots 0x13, 0x15 and 0x17 zero. Refuses, before writing, unless the three
// OFFSET slots hold this engine's RING_BB_PER_CTX_PTR, RING_INDIRECT_CTX and
// RING_INDIRECT_CTX_OFFSET, and unless slots looks like igGtWaBbSlotValues()
// output: PER_CTX_BB_VALID set, a non-zero INDIRECT_CTX size (:806) and the
// Gen12 offset default (:813-814).
static inline IGU32 igGtWaBbCheckInstallSlots(const IGU32 *regState,
                                         IGU32 dwordCount,
                                         IGU32 engine,
                                         const IGGtWaBbSlots *slots)
{
    if (regState == 0) { return IG_GTWA_WRITE_NULL_SPAN; }
    if (dwordCount < IG_GTLRC_FIRST_BLOCK_DWORDS_I915_28) {
        return IG_GTWA_WRITE_SPAN_TOO_SHORT;
    }
    if (slots == 0) { return IG_GTWA_WRITE_NULL_SLOTS; }
    const IGU32 base = igGtEngineBase(engine);
    if (base == IG_GT_BASE_INVALID) { return IG_GTWA_WRITE_BAD_ENGINE; }
    if (regState[IG_GTWA_PER_CTX_SLOT_I915_0x12] !=
            base + IG_GTWA_BB_PER_CTX_PTR_REG_I915_0x1C0 ||
        regState[IG_GTWA_INDIRECT_PTR_SLOT_I915_0x14] !=
            base + IG_GTWA_INDIRECT_CTX_REG_I915_0x1C4 ||
        regState[IG_GTWA_INDIRECT_OFFSET_SLOT_I915_0x16] !=
            base + IG_GTWA_INDIRECT_CTX_OFFSET_REG_I915_0x1C8) {
        return IG_GTWA_WRITE_BLOCK_NOT_COMPOSED;
    }
    if ((slots->perCtxValue & IG_GTWA_PER_CTX_BB_VALID_I915_0x1) == 0u ||
        (slots->indirectCtxValue % IG_GTWA_PAGE_BYTES_I915_0x1000) == 0u ||
        slots->indirectCtxOffsetValue !=
            (IG_GTWA_INDIRECT_CTX_OFFSET_DEFAULT_I915_0xD
             << IG_GTWA_INDIRECT_CTX_OFFSET_SHIFT_I915_6)) {
        return IG_GTWA_WRITE_BAD_SLOTS;
    }

    return IG_GTWA_WRITE_OK;
}

// Install only after the shared, read-only preflight has accepted the block.
static inline IGU32 igGtWaBbInstallSlots(IGU32 *regState,
                                         IGU32 dwordCount,
                                         IGU32 engine,
                                         const IGGtWaBbSlots *slots)
{
    const IGU32 check = igGtWaBbCheckInstallSlots(regState, dwordCount, engine, slots);
    if (!igGtWaBbSucceeded(check)) { return check; }
    regState[IG_GTWA_PER_CTX_VALUE_SLOT_I915_0x13] = slots->perCtxValue;
    regState[IG_GTWA_INDIRECT_PTR_VALUE_SLOT_I915_0x15] = slots->indirectCtxValue;
    regState[IG_GTWA_INDIRECT_OFFSET_VALUE_SLOT_I915_0x17] =
        slots->indirectCtxOffsetValue;
    return IG_GTWA_WRITE_OK;
}

// Compose into an EXCLUSIVELY context-reserved CPU span, starting at the HWSP.
// ggttMappedPages is the caller's already-installed contiguous GGTT prefix at
// contextGgtt, not a requested mapping count. Both pages must be resident before
// we expose their pointers. The caller owns the span and supplies non-aliasing
// output storage, just as for the raw page/slot writers.
//
// Linux's two-page COPY image already includes the HWSP; append INDIRECT_CTX
// and PER_CTX_BB at pages 2 and 3 (intel_engine_cs.c:50,269-271,335-339;
// intel_lrc.c:1076-1084). No Linux debug redzone is allocated here.
// All refusal checks run before either pages or slots are changed.
static inline IGU32 igGtWaBbWriteBcs0Context(IGU32 *context,
                                            IGU32 contextDwordCount,
                                            IGU64 contextGgtt,
                                            IGU32 ggttMappedPages,
                                            IGGtWaBbSlots *outSlots,
                                            IGU32 *outIndirectDwords)
{
    if (outIndirectDwords != 0) { *outIndirectDwords = 0u; }
    if (outSlots != 0) {
        outSlots->perCtxValue = 0u;
        outSlots->indirectCtxValue = 0u;
        outSlots->indirectCtxOffsetValue = 0u;
    }
    if (context == 0) { return IG_GTWA_WRITE_NULL_SPAN; }
    const IGU32 waPage = IG_GTWA_BCS0_CONTEXT_PAGES_I915_2;
    const IGU32 endPage = waPage + IG_GTWA_PAGE_COUNT_I915_2;
    if (contextDwordCount < endPage * IG_GTWA_PAGE_DWORDS_I915_0x400) {
        return IG_GTWA_WRITE_SPAN_TOO_SHORT;
    }
    if (outSlots == 0) { return IG_GTWA_WRITE_NULL_SLOTS; }
    if (ggttMappedPages < endPage) { return IG_GTWA_WRITE_NOT_GGTT_RESIDENT; }

    IGGtWaBbSlots slots;
    IGU32 verdict = igGtWaBbSlotValues(IG_GT_ENGINE_BLT, contextGgtt, waPage, &slots);
    if (!igGtWaBbSucceeded(verdict)) { return verdict; }
    IGU32 *const regs = context + IG_GTWA_LRC_STATE_OFFSET_I915_0x1000 / 4u;
    verdict = igGtWaBbCheckInstallSlots(regs, IG_GTWA_PAGE_DWORDS_I915_0x400,
                                       IG_GT_ENGINE_BLT, &slots);
    if (!igGtWaBbSucceeded(verdict)) { return verdict; }

    IGU32 written = 0u;
    verdict = igGtWaBbWritePages(context + waPage * IG_GTWA_PAGE_DWORDS_I915_0x400,
                                 IG_GTWA_SPAN_DWORDS_I915_0x800,
                                 IG_GT_ENGINE_BLT, contextGgtt, waPage, &slots, &written);
    if (!igGtWaBbSucceeded(verdict)) { return verdict; }
    // Same preflight inputs under the caller's exclusive ownership: cannot
    // newly refuse after writing pages. Use the existing slot writer owner.
    verdict = igGtWaBbInstallSlots(regs, IG_GTWA_PAGE_DWORDS_I915_0x400,
                                    IG_GT_ENGINE_BLT, &slots);
    if (!igGtWaBbSucceeded(verdict)) { return verdict; }
    *outSlots = slots;
    if (outIndirectDwords != 0) { *outIndirectDwords = written; }
    return IG_GTWA_WRITE_OK;
}

#endif // IntelGtWaBb_hpp
