// Host tests for IntelGtWaBb.hpp. No IOKit, MMIO or GPU required.
//
// Every expected dword below is a BARE LITERAL worked out by hand from the
// vendored Linux v6.12 source in reference/i915, never from the header's own
// #defines: an accessor checked against its own #define passes under any value.
//
//   MI_LOAD_REGISTER_MEM_GEN8 | MI_SRM_LRM_GLOBAL_GTT | MI_LRI_LRM_CS_MMIO
//     = (0x29 << 23 | 2) | 1 << 22 | 1 << 19              = 0x14C80002
//     intel_gpu_commands.h:177, :163, :157
//   MI_LOAD_REGISTER_REG | MI_LRR_SOURCE_CS_MMIO | MI_LRI_LRM_CS_MMIO
//     = (0x2A << 23 | 1) | 1 << 18 | 1 << 19              = 0x150C0001
//     intel_gpu_commands.h:178, :179, :157
//   MI_LOAD_REGISTER_IMM(1) = 0x22 << 23 | (2 * 1 - 1)    = 0x11000001  (:155)
//   MI_STORE_DWORD_IMM_GEN4 | MI_USE_GGTT | (4 - 2)
//     = (0x20 << 23 | 2) | 1 << 22 | 2                    = 0x10400002
//     intel_gpu_commands.h:136, :139; intel_lrc.c:1048, :1058
//   MI_BATCH_BUFFER_END = 0x0A << 23                      = 0x05000000  (:62)
//   MI_BATCH_BUFFER_END | BIT(15)                         = 0x05008000  (intel_lrc.c:1054)
//   MI_SET_PREDICATE | MI_SET_PREDICATE_DISABLE = 0x01 << 23 = 0x00800000 (:43-44)
//   _MASKED_BIT_ENABLE(INSTRUCTION_STATE_CACHE_INVALIDATE)  = 0x00400040
//     intel_gt_regs.h:168 REG_BIT(6)
//   GEN8_RING_CS_GPR(0, 0) = 0x600, RING_CTX_TIMESTAMP(0) = 0x3A8,
//   RING_CMD_BUF_CCTL(0) = 0x084 (intel_engine_regs.h:238, :210, :67);
//   GEN12_CS_DEBUG_MODE2 = 0x20D8 (intel_gt_regs.h:167)
//   GEN12_CTX_RCS_INDIRECT_CTX_OFFSET_DEFAULT 0xD << 6     = 0x00000340
//     intel_lrc_reg.h:51, intel_lrc.c:774-775, :813-814
//
// Fixture: context image at GGTT 0x00200000, ce->wa_bb_page 0x10, so the
// INDIRECT_CTX page is at 0x00210000 and PER_CTX_BB at 0x00211000. Slot GGTT
// addresses are 0x00200000 + LRC_STATE_OFFSET 0x1000 + slot * 4:
//   CTX_TIMESTAMP 0x23          -> 0x0020108C
//   CMD_BUF_CCTL value 0xB6 + 1 -> 0x002012DC
//   GPR0 value 0x74 + 1         -> 0x002011D4
//
// What a green run does NOT say: that Tiger Lake executes these pages. Both
// Linux emitters end with gen12_emit_aux_table_inv() (intel_lrc.c:1358 RCS,
// :1386 XCS), which the header names UNKNOWN and does not emit, so the batch
// pinned here is the header's batch, not yet Linux's Tiger Lake batch.
// IG_GTWA_WRITE_BATCH_OVERSIZE is also unreachable through the public API on
// Tiger Lake: the padded RCS batch is exactly the 32-dword scratch, which
// testLengths() pins so a longer emitter cannot slip past unnoticed.
#include <cstdio>
#include <cstring>
#include "IntelGtWaBb.hpp"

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

#define POISON 0xA5A5A5A5u

// Two wa pages plus a guard the writer must never reach.
#define WA_SPAN_DWORDS   0x800u
#define WA_GUARD_DWORDS  16u
#define WA_TOTAL_DWORDS  (WA_SPAN_DWORDS + WA_GUARD_DWORDS)

static IGU32 gPages[WA_TOTAL_DWORDS];
static IGU32 gPagesB[WA_TOTAL_DWORDS];

static const IGU64 kCtx = 0x00200000ull;
static const IGU32 kPage = 0x10u;

static void poison(IGU32 *span, IGU32 count)
{
    for (IGU32 i = 0; i < count; ++i) span[i] = POISON;
}

static bool allValue(const IGU32 *span, IGU32 from, IGU32 to, IGU32 value)
{
    for (IGU32 i = from; i < to; ++i) {
        if (span[i] != value) return false;
    }
    return true;
}

static bool sameSpan(const IGU32 *a, const IGU32 *b, IGU32 count)
{
    for (IGU32 i = 0; i < count; ++i) {
        if (a[i] != b[i]) return false;
    }
    return true;
}

static void checkDwords(const char *label, const IGU32 *got,
                        const IGU32 *want, IGU32 count)
{
    for (IGU32 i = 0; i < count; ++i) {
        char l[96];
        std::snprintf(l, sizeof(l), "%s dword %u", label, (unsigned)i);
        checkU32(l, got[i], want[i]);
    }
}

static void poisonSlots(IGGtWaBbSlots *s)
{
    s->perCtxValue = POISON;
    s->indirectCtxValue = POISON;
    s->indirectCtxOffsetValue = POISON;
}

static bool slotsZero(const IGGtWaBbSlots *s)
{
    return s->perCtxValue == 0u && s->indirectCtxValue == 0u &&
           s->indirectCtxOffsetValue == 0u;
}

// gen12_emit_timestamp_wa() intel_lrc.c:1260-1278, ten dwords, both classes.
#define TIMESTAMP_WA_DWORDS_0x200000                                  \
    0x14C80002u, 0x00000600u, 0x0020108Cu, 0x00000000u, /* :1260-1266 */ \
    0x150C0001u, 0x00000600u, 0x000003A8u,              /* :1268-1272 */ \
    0x150C0001u, 0x00000600u, 0x000003A8u               /* :1274-1278 */

// gen12_emit_indirect_ctx_rcs() :1350-1362 on Tiger Lake, before padding.
static const IGU32 kRcsBatch[24] = {
    TIMESTAMP_WA_DWORDS_0x200000,
    // gen12_emit_cmd_buf_wa() :1304-1316
    0x14C80002u, 0x00000600u, 0x002012DCu, 0x00000000u,
    0x150C0001u, 0x00000600u, 0x00000084u,
    // gen12_emit_restore_scratch() :1288-1294
    0x14C80002u, 0x00000600u, 0x002011D4u, 0x00000000u,
    // gen12_invalidate_state_cache() :1341-1343, Wa_18022495364
    0x11000001u, 0x000020D8u, 0x00400040u,
};

// gen12_emit_indirect_ctx_xcs() :1376-1377 on Tiger Lake, before padding.
static const IGU32 kXcsBatch[14] = {
    TIMESTAMP_WA_DWORDS_0x200000,
    // gen12_emit_restore_scratch() :1288-1294
    0x14C80002u, 0x00000600u, 0x002011D4u, 0x00000000u,
};

// setup_predicate_disable_wa() :1048-1063 at dword 0x200 of the INDIRECT_CTX
// page, for lrc_indirect_bb() = 0x00210000; + DG2_PREDICATE_RESULT_WA 0xFF8.
static const IGU32 kPredicate[11] = {
    0x10400002u, 0x00210FF8u, 0x00000000u, 0x00000000u, // :1048-1051
    0x05008000u,                                         // :1054
    0x00800000u,                                         // :1055
    0x10400002u, 0x00210FF8u, 0x00000000u, 0x00000001u, // :1058-1061
    0x05000000u,                                         // :1063
};

static void testEncoders(void)
{
    std::printf("\n1. MI encoders and GGTT arithmetic\n");
    checkU32("MI_NOOP", igGtWaMiNoop(), 0x00000000u);
    checkU32("MI_BATCH_BUFFER_END", igGtWaMiBatchBufferEnd(), 0x05000000u);
    checkU32("LRM GGTT CS_MMIO header", igGtWaLrmHeader(), 0x14C80002u);
    checkU32("LRR source CS_MMIO header", igGtWaLrrHeader(), 0x150C0001u);
    checkU32("LRI(1) absolute header", igGtWaLriOneHeader(), 0x11000001u);
    checkU32("SDI GGTT (4 - 2) header", igGtWaStoreDwordGgttHeader(), 0x10400002u);
    checkU32("CTX_TIMESTAMP slot GGTT",
             igGtWaStateSlotGgtt(0x00200000u, 0x23u), 0x0020108Cu);
    checkU32("GPR0 value slot GGTT",
             igGtWaStateSlotGgtt(0x00200000u, 0x75u), 0x002011D4u);
    checkU64("INDIRECT_CTX page GGTT",
             igGtWaBbIndirectGgtt(0x00200000ull, 0x10u), 0x00210000ull);
    checkU64("page index does not wrap at 32 bits",
             igGtWaBbIndirectGgtt(0ull, 0xFFFFFFFFu), 0x00000FFFFFFFF000ull);
}

static void testLengths(void)
{
    std::printf("\n2. batch lengths and cacheline padding\n");
    checkU32("RCS emits 10 + 7 + 4 + 3", igGtWaBbEmitDwords(IG_GT_ENGINE_RENDER), 24u);
    checkU32("BCS emits 10 + 4", igGtWaBbEmitDwords(IG_GT_ENGINE_BLT), 14u);
    checkU32("bad engine emits nothing", igGtWaBbEmitDwords(99u), 0u);
    checkU32("pad 0", igGtWaBbPaddedDwords(0u), 0u);
    checkU32("pad 1", igGtWaBbPaddedDwords(1u), 16u);
    checkU32("pad 14", igGtWaBbPaddedDwords(14u), 16u);
    checkU32("pad 16", igGtWaBbPaddedDwords(16u), 16u);
    checkU32("pad 17", igGtWaBbPaddedDwords(17u), 32u);
    checkU32("pad 24", igGtWaBbPaddedDwords(24u), 32u);
    checkU32("RCS padded batch fills the 32-dword scratch exactly",
             igGtWaBbIndirectDwords(IG_GT_ENGINE_RENDER), 32u);
    checkU32("BCS padded batch", igGtWaBbIndirectDwords(IG_GT_ENGINE_BLT), 16u);
    checkU32("bad engine padded batch", igGtWaBbIndirectDwords(99u), 0u);
}

static void testVerdictNames(void)
{
    std::printf("\n3. verdict names\n");
    static const char kUnknown[] = "unknown wa bb verdict";
    checkU32("verdict limit", IG_GTWA_WRITE_LIMIT, 12u);
    checkU32("ok verdict value", IG_GTWA_WRITE_OK, 1u);
    check("ok name", std::strcmp(igGtWaBbVerdictName(1u), "ok") == 0);
    for (IGU32 v = 0u; v < 12u; ++v) {
        char l[64];
        std::snprintf(l, sizeof(l), "verdict %u has its own name", (unsigned)v);
        check(l, std::strcmp(igGtWaBbVerdictName(v), kUnknown) != 0);
        for (IGU32 w = v + 1u; w < 12u; ++w) {
            std::snprintf(l, sizeof(l), "verdicts %u and %u differ",
                          (unsigned)v, (unsigned)w);
            check(l, std::strcmp(igGtWaBbVerdictName(v),
                                 igGtWaBbVerdictName(w)) != 0);
        }
    }
    check("limit is unknown", std::strcmp(igGtWaBbVerdictName(12u), kUnknown) == 0);
    check("all-ones is unknown",
          std::strcmp(igGtWaBbVerdictName(0xFFFFFFFFu), kUnknown) == 0);
    check("ok succeeds", igGtWaBbSucceeded(1u));
    check("not attempted does not succeed", !igGtWaBbSucceeded(0u));
    check("null span does not succeed", !igGtWaBbSucceeded(2u));
}

// Everything outside the batch and the predicate block, for a write at
// kCtx/kPage: INDIRECT_CTX page cleared, PER_CTX_BB terminated, the rest of the
// PER_CTX_BB page and the guard left as the caller supplied them.
static void checkPageFrame(const char *label, const IGU32 *pages, IGU32 padded)
{
    char l[96];
    std::snprintf(l, sizeof(l), "%s NOOP padding", label);
    check(l, allValue(pages, padded == 32u ? 24u : 14u, padded, 0x00000000u));
    std::snprintf(l, sizeof(l), "%s page cleared up to 0x200", label);
    check(l, allValue(pages, padded, 0x200u, 0x00000000u));
    std::snprintf(l, sizeof(l), "%s predicate block", label);
    checkDwords(l, pages + 0x200u, kPredicate, 11u);
    std::snprintf(l, sizeof(l), "%s page cleared after predicate", label);
    check(l, allValue(pages, 0x20Bu, 0x400u, 0x00000000u));
    std::snprintf(l, sizeof(l), "%s PER_CTX_BB terminator", label);
    checkU32(l, pages[0x400u], 0x05000000u);
    std::snprintf(l, sizeof(l), "%s PER_CTX_BB tail untouched", label);
    check(l, allValue(pages, 0x401u, 0x800u, POISON));
    std::snprintf(l, sizeof(l), "%s guard untouched", label);
    check(l, allValue(pages, 0x800u, WA_TOTAL_DWORDS, POISON));
}

static void testRcsPages(void)
{
    std::printf("\n4. RCS0 workaround pages\n");
    poison(gPages, WA_TOTAL_DWORDS);
    IGGtWaBbSlots slots;
    poisonSlots(&slots);
    IGU32 padded = POISON;
    const IGU32 verdict = igGtWaBbWritePages(gPages, WA_SPAN_DWORDS,
                                             IG_GT_ENGINE_RENDER, kCtx, kPage,
                                             &slots, &padded);
    checkU32("RCS pages succeed", verdict, IG_GTWA_WRITE_OK);
    checkU32("RCS padded length", padded, 32u);
    checkDwords("RCS batch", gPages, kRcsBatch, 24u);
    checkPageFrame("RCS", gPages, 32u);
    // lrc_setup_bb_per_ctx() :794-797: 0x00211000 | FORCE 0x4 | VALID 0x1
    checkU32("RCS slot 0x13 PER_CTX_BB", slots.perCtxValue, 0x00211005u);
    // lrc_setup_indirect_ctx() :809-810: 0x00210000 | 128 bytes / 64
    checkU32("RCS slot 0x15 INDIRECT_CTX", slots.indirectCtxValue, 0x00210002u);
    checkU32("RCS slot 0x17 INDIRECT_CTX_OFFSET", slots.indirectCtxOffsetValue,
             0x00000340u);
}

static void testXcsPages(void)
{
    std::printf("\n5. BCS0 workaround pages\n");
    poison(gPages, WA_TOTAL_DWORDS);
    IGGtWaBbSlots slots;
    poisonSlots(&slots);
    IGU32 padded = POISON;
    const IGU32 verdict = igGtWaBbWritePages(gPages, WA_SPAN_DWORDS,
                                             IG_GT_ENGINE_BLT, kCtx, kPage,
                                             &slots, &padded);
    checkU32("BCS pages succeed", verdict, IG_GTWA_WRITE_OK);
    checkU32("BCS padded length", padded, 16u);
    checkDwords("BCS batch", gPages, kXcsBatch, 14u);
    checkPageFrame("BCS", gPages, 16u);
    checkU32("BCS slot 0x13 PER_CTX_BB", slots.perCtxValue, 0x00211005u);
    // 64 bytes / 64
    checkU32("BCS slot 0x15 INDIRECT_CTX", slots.indirectCtxValue, 0x00210001u);
    checkU32("BCS slot 0x17 INDIRECT_CTX_OFFSET", slots.indirectCtxOffsetValue,
             0x00000340u);

    // A null length out-pointer is allowed and changes nothing else.
    poison(gPagesB, WA_TOTAL_DWORDS);
    IGGtWaBbSlots again;
    poisonSlots(&again);
    checkU32("null length out-pointer accepted",
             igGtWaBbWritePages(gPagesB, WA_SPAN_DWORDS, IG_GT_ENGINE_BLT,
                                kCtx, kPage, &again, 0),
             IG_GTWA_WRITE_OK);
    check("same pages without length out-pointer",
          sameSpan(gPages, gPagesB, WA_TOTAL_DWORDS));
    checkU32("same slot 0x15 without length out-pointer",
             again.indirectCtxValue, 0x00210001u);

    // Every other XCS class runs the same emitter (intel_lrc.c:1559-1561).
    const IGU32 others[2] = { IG_GT_ENGINE_BSD, IG_GT_ENGINE_VEBOX };
    for (IGU32 k = 0u; k < 2u; ++k) {
        const IGU32 engine = others[k];
        char l[80];
        poison(gPagesB, WA_TOTAL_DWORDS);
        IGGtWaBbSlots s;
        poisonSlots(&s);
        const IGU32 v = igGtWaBbWritePages(gPagesB, WA_SPAN_DWORDS, engine,
                                           kCtx, kPage, &s, 0);
        if (igGtEngineBase(engine) == IG_GT_BASE_INVALID) {
            std::snprintf(l, sizeof(l), "engine %u without base refused", (unsigned)engine);
            checkU32(l, v, IG_GTWA_WRITE_BAD_ENGINE);
            std::snprintf(l, sizeof(l), "engine %u refusal untouched", (unsigned)engine);
            check(l, allValue(gPagesB, 0u, WA_TOTAL_DWORDS, POISON));
        } else {
            std::snprintf(l, sizeof(l), "engine %u pages succeed", (unsigned)engine);
            checkU32(l, v, IG_GTWA_WRITE_OK);
            std::snprintf(l, sizeof(l), "engine %u pages equal BCS0", (unsigned)engine);
            check(l, sameSpan(gPages, gPagesB, WA_TOTAL_DWORDS));
            std::snprintf(l, sizeof(l), "engine %u slot 0x15", (unsigned)engine);
            checkU32(l, s.indirectCtxValue, 0x00210001u);
        }
    }
}

static void testGgttBounds(void)
{
    std::printf("\n6. last 4 GiB pages and the first wa page\n");
    // Context 0xFFFFC000, wa page 2: INDIRECT_CTX 0xFFFFE000, PER_CTX_BB
    // 0xFFFFF000, ending exactly at 4 GiB.
    poison(gPages, WA_TOTAL_DWORDS);
    IGGtWaBbSlots slots;
    poisonSlots(&slots);
    IGU32 padded = 0u;
    checkU32("pages ending at 4 GiB accepted",
             igGtWaBbWritePages(gPages, WA_SPAN_DWORDS, IG_GT_ENGINE_BLT,
                                0xFFFFC000ull, 2u, &slots, &padded),
             IG_GTWA_WRITE_OK);
    checkU32("top timestamp slot GGTT", gPages[2], 0xFFFFD08Cu);
    checkU32("top GPR0 slot GGTT", gPages[12], 0xFFFFD1D4u);
    checkU32("top predicate address", gPages[0x201], 0xFFFFEFF8u);
    checkU32("top second predicate address", gPages[0x207], 0xFFFFEFF8u);
    checkU32("top slot 0x13", slots.perCtxValue, 0xFFFFF005u);
    checkU32("top slot 0x15", slots.indirectCtxValue, 0xFFFFE001u);
    checkU32("top slot 0x17", slots.indirectCtxOffsetValue, 0x00000340u);
}

static void testPageRefusalsAreAtomic(void)
{
    std::printf("\n7. page refusals are atomic\n");
    IGGtWaBbSlots slots;
    IGU32 padded = 99u;

    poisonSlots(&slots);
    padded = 99u;
    checkU32("null pages refused",
             igGtWaBbWritePages(0, WA_SPAN_DWORDS, IG_GT_ENGINE_BLT, kCtx,
                                kPage, &slots, &padded),
             IG_GTWA_WRITE_NULL_SPAN);
    check("null pages slots zeroed", slotsZero(&slots));
    checkU32("null pages length zeroed", padded, 0u);

    poison(gPages, WA_TOTAL_DWORDS);
    padded = 99u;
    checkU32("null slots refused",
             igGtWaBbWritePages(gPages, WA_SPAN_DWORDS, IG_GT_ENGINE_BLT,
                                kCtx, kPage, 0, &padded),
             IG_GTWA_WRITE_NULL_SLOTS);
    check("null slots untouched", allValue(gPages, 0u, WA_TOTAL_DWORDS, POISON));
    checkU32("null slots length zeroed", padded, 0u);

#define REFUSE_PAGES(label, want, count, engine, ctx, page) \
    do { \
        poison(gPages, WA_TOTAL_DWORDS); poisonSlots(&slots); padded = 99u; \
        checkU32(label, igGtWaBbWritePages(gPages, count, engine, ctx, page, \
                    &slots, &padded), want); \
        check(label " untouched", allValue(gPages, 0u, WA_TOTAL_DWORDS, POISON)); \
        check(label " slots zeroed", slotsZero(&slots)); \
        checkU32(label " length zeroed", padded, 0u); \
    } while (0)

    REFUSE_PAGES("short span", IG_GTWA_WRITE_SPAN_TOO_SHORT,
                 0x7FFu, IG_GT_ENGINE_BLT, kCtx, kPage);
    REFUSE_PAGES("bad engine", IG_GTWA_WRITE_BAD_ENGINE,
                 WA_SPAN_DWORDS, 99u, kCtx, kPage);
    REFUSE_PAGES("unaligned context", IG_GTWA_WRITE_BAD_CONTEXT_ADDRESS,
                 WA_SPAN_DWORDS, IG_GT_ENGINE_BLT, 0x00200004ull, kPage);
    REFUSE_PAGES("context at 4 GiB", IG_GTWA_WRITE_BAD_CONTEXT_ADDRESS,
                 WA_SPAN_DWORDS, IG_GT_ENGINE_BLT, 0x100000000ull, kPage);
    REFUSE_PAGES("wa page 0 is the PPHWSP", IG_GTWA_WRITE_BAD_WA_PAGE,
                 WA_SPAN_DWORDS, IG_GT_ENGINE_BLT, kCtx, 0u);
    REFUSE_PAGES("wa page 1 is the state page", IG_GTWA_WRITE_BAD_WA_PAGE,
                 WA_SPAN_DWORDS, IG_GT_ENGINE_RENDER, kCtx, 1u);
    REFUSE_PAGES("pages one page past 4 GiB", IG_GTWA_WRITE_ABOVE_GGTT_CEILING,
                 WA_SPAN_DWORDS, IG_GT_ENGINE_BLT, 0xFFFFD000ull, 2u);
    REFUSE_PAGES("huge page index", IG_GTWA_WRITE_ABOVE_GGTT_CEILING,
                 WA_SPAN_DWORDS, IG_GT_ENGINE_RENDER, 0ull, 0xFFFFFFFFu);

#undef REFUSE_PAGES
}

static void testSlotValues(void)
{
    std::printf("\n8. slot values without pages\n");
    checkU32("null slots refused",
             igGtWaBbSlotValues(IG_GT_ENGINE_BLT, kCtx, kPage, 0),
             IG_GTWA_WRITE_NULL_SLOTS);

    IGGtWaBbSlots slots;
    poisonSlots(&slots);
    checkU32("RCS slot values succeed",
             igGtWaBbSlotValues(IG_GT_ENGINE_RENDER, kCtx, kPage, &slots),
             IG_GTWA_WRITE_OK);
    checkU32("RCS 0x13", slots.perCtxValue, 0x00211005u);
    checkU32("RCS 0x15", slots.indirectCtxValue, 0x00210002u);
    checkU32("RCS 0x17", slots.indirectCtxOffsetValue, 0x00000340u);

    poisonSlots(&slots);
    checkU32("BCS slot values succeed",
             igGtWaBbSlotValues(IG_GT_ENGINE_BLT, kCtx, kPage, &slots),
             IG_GTWA_WRITE_OK);
    checkU32("BCS 0x13", slots.perCtxValue, 0x00211005u);
    checkU32("BCS 0x15", slots.indirectCtxValue, 0x00210001u);
    checkU32("BCS 0x17", slots.indirectCtxOffsetValue, 0x00000340u);

    poisonSlots(&slots);
    checkU32("bad wa page refused",
             igGtWaBbSlotValues(IG_GT_ENGINE_BLT, kCtx, 1u, &slots),
             IG_GTWA_WRITE_BAD_WA_PAGE);
    check("bad wa page slots zeroed", slotsZero(&slots));
    poisonSlots(&slots);
    checkU32("bad engine refused",
             igGtWaBbSlotValues(99u, kCtx, kPage, &slots),
             IG_GTWA_WRITE_BAD_ENGINE);
    check("bad engine slots zeroed", slotsZero(&slots));
}

static void testInstallSlots(void)
{
    std::printf("\n9. installing slot values into a composed first block\n");
    IGU32 reg[64];
    IGU32 before[64];
    IGU32 written = 0u;

    poison(reg, 64u);
    checkU32("BCS0 first block composed",
             igGtLrcWriteFirstBlock(reg, 64u, IG_GT_ENGINE_BLT, 0x1000u,
                                    0x00ABC000ull, 0u, 0u, true, &written),
             IG_GTLRC_WRITE_OK);
    // The first block names the three registers and leaves their values zero.
    checkU32("BCS slot 0x12 RING_BB_PER_CTX_PTR", reg[0x12], 0x000221C0u);
    checkU32("BCS slot 0x13 starts zero", reg[0x13], 0u);
    checkU32("BCS slot 0x14 RING_INDIRECT_CTX", reg[0x14], 0x000221C4u);
    checkU32("BCS slot 0x15 starts zero", reg[0x15], 0u);
    checkU32("BCS slot 0x16 RING_INDIRECT_CTX_OFFSET", reg[0x16], 0x000221C8u);
    checkU32("BCS slot 0x17 starts zero", reg[0x17], 0u);

    IGGtWaBbSlots slots;
    checkU32("BCS slot values",
             igGtWaBbSlotValues(IG_GT_ENGINE_BLT, kCtx, kPage, &slots),
             IG_GTWA_WRITE_OK);
    std::memcpy(before, reg, sizeof(reg));
    checkU32("BCS install at the 28-dword minimum",
             igGtWaBbInstallSlots(reg, 28u, IG_GT_ENGINE_BLT, &slots),
             IG_GTWA_WRITE_OK);
    checkU32("BCS installed 0x13", reg[0x13], 0x00211005u);
    checkU32("BCS installed 0x15", reg[0x15], 0x00210001u);
    checkU32("BCS installed 0x17", reg[0x17], 0x00000340u);
    bool othersSame = true;
    for (IGU32 i = 0u; i < 64u; ++i) {
        if (i == 0x13u || i == 0x15u || i == 0x17u) continue;
        if (reg[i] != before[i]) othersSame = false;
    }
    check("BCS install writes only 0x13, 0x15 and 0x17", othersSame);

    poison(reg, 64u);
    checkU32("RCS0 first block composed",
             igGtLrcWriteFirstBlock(reg, 64u, IG_GT_ENGINE_RENDER, 0x2000u,
                                    0x00100000ull, 0u, 0u, false, &written),
             IG_GTLRC_WRITE_OK);
    checkU32("RCS slot 0x12 RING_BB_PER_CTX_PTR", reg[0x12], 0x000021C0u);
    checkU32("RCS slot 0x14 RING_INDIRECT_CTX", reg[0x14], 0x000021C4u);
    checkU32("RCS slot 0x16 RING_INDIRECT_CTX_OFFSET", reg[0x16], 0x000021C8u);
    checkU32("RCS slot values",
             igGtWaBbSlotValues(IG_GT_ENGINE_RENDER, kCtx, kPage, &slots),
             IG_GTWA_WRITE_OK);
    checkU32("RCS install",
             igGtWaBbInstallSlots(reg, 64u, IG_GT_ENGINE_RENDER, &slots),
             IG_GTWA_WRITE_OK);
    checkU32("RCS installed 0x13", reg[0x13], 0x00211005u);
    checkU32("RCS installed 0x15", reg[0x15], 0x00210002u);
    checkU32("RCS installed 0x17", reg[0x17], 0x00000340u);
}

static void testInstallRefusalsAreAtomic(void)
{
    std::printf("\n10. install refusals are atomic\n");
    IGU32 reg[64];
    IGU32 before[64];
    IGU32 written = 0u;
    IGGtWaBbSlots good;
    checkU32("good BCS slot values",
             igGtWaBbSlotValues(IG_GT_ENGINE_BLT, kCtx, kPage, &good),
             IG_GTWA_WRITE_OK);

    checkU32("null state page refused",
             igGtWaBbInstallSlots(0, 64u, IG_GT_ENGINE_BLT, &good),
             IG_GTWA_WRITE_NULL_SPAN);

#define REFUSE_INSTALL(label, want, count, engine, slotsPtr) \
    do { \
        poison(reg, 64u); \
        checkU32(label " block", igGtLrcWriteFirstBlock(reg, 64u, \
                    IG_GT_ENGINE_BLT, 0x1000u, 0x00ABC000ull, 0u, 0u, true, \
                    &written), IG_GTLRC_WRITE_OK); \
        std::memcpy(before, reg, sizeof(reg)); \
        checkU32(label, igGtWaBbInstallSlots(reg, count, engine, slotsPtr), want); \
        check(label " untouched", sameSpan(reg, before, 64u)); \
    } while (0)

    REFUSE_INSTALL("short state page", IG_GTWA_WRITE_SPAN_TOO_SHORT,
                   27u, IG_GT_ENGINE_BLT, &good);
    REFUSE_INSTALL("null slot values", IG_GTWA_WRITE_NULL_SLOTS,
                   64u, IG_GT_ENGINE_BLT, 0);
    REFUSE_INSTALL("bad engine", IG_GTWA_WRITE_BAD_ENGINE,
                   64u, 99u, &good);
    REFUSE_INSTALL("BCS block installed as RCS", IG_GTWA_WRITE_BLOCK_NOT_COMPOSED,
                   64u, IG_GT_ENGINE_RENDER, &good);

    IGGtWaBbSlots bad = good;
    bad.perCtxValue = 0x00211004u;
    REFUSE_INSTALL("PER_CTX_BB_VALID clear", IG_GTWA_WRITE_BAD_SLOTS,
                   64u, IG_GT_ENGINE_BLT, &bad);
    bad = good;
    bad.indirectCtxValue = 0x00210000u;
    REFUSE_INSTALL("zero INDIRECT_CTX size", IG_GTWA_WRITE_BAD_SLOTS,
                   64u, IG_GT_ENGINE_BLT, &bad);
    bad = good;
    bad.indirectCtxOffsetValue = 0x00000380u;
    REFUSE_INSTALL("offset default 0xE", IG_GTWA_WRITE_BAD_SLOTS,
                   64u, IG_GT_ENGINE_BLT, &bad);
    bad = good;
    bad.indirectCtxOffsetValue = 0u;
    REFUSE_INSTALL("offset default zero", IG_GTWA_WRITE_BAD_SLOTS,
                   64u, IG_GT_ENGINE_BLT, &bad);

#undef REFUSE_INSTALL

    // A page nobody composed holds no RING_BB_PER_CTX_PTR at slot 0x12.
    poison(reg, 64u);
    checkU32("uncomposed page refused",
             igGtWaBbInstallSlots(reg, 64u, IG_GT_ENGINE_BLT, &good),
             IG_GTWA_WRITE_BLOCK_NOT_COMPOSED);
    check("uncomposed page untouched", allValue(reg, 0u, 64u, POISON));
}

int main(void)
{
    std::printf("IntelGtWaBb.hpp -- Tiger Lake Gen12 per-context wa batch pages\n");
    testEncoders();
    testLengths();
    testVerdictNames();
    testRcsPages();
    testXcsPages();
    testGgttBounds();
    testPageRefusalsAreAtomic();
    testSlotValues();
    testInstallSlots();
    testInstallRefusalsAreAtomic();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
