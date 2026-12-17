// Host-side checks for the TGL RCS context and per-context workaround packet.
// Passing proves only source-derived packet construction, not GPU execution.
#include <cstdio>
#include "IntelGtRenderContext.hpp"
#include "IntelGtWaBb.hpp"

static unsigned checks;
static unsigned failures;

static void check32(const char *name, IGU32 got, IGU32 want)
{
    if (got != want) {
        ++checks;
        ++failures;
        std::printf("FAIL %s: got 0x%08X want 0x%08X\n",
                    name, (unsigned)got, (unsigned)want);
        return;
    }
    ++checks;
}

int main()
{
    IGU32 context[1024] = {};
    const IGU64 pml4[1] = { 0x0000000034567000ull };
    IGU32 sibling = 0xFFFFFFFFu;
    IGU32 contextWords = 0u;
    const IGU32 contextResult = igGtRcsWriteImage(
        context, 1024u, 0x1000u, 0x00ABC000ull, 0u, 0u, true,
        IG_GTX_CTXDESC_LEGACY64_I915_3, pml4, 1u, &sibling, &contextWords);
    check32("RCS context compose succeeds", contextResult, IG_GTRCS_WRITE_OK);
    check32("RCS context list length", contextWords, 0xBAu);
    check32("R_PWR_CLK_STATE register offset", context[0x42], 0x000020C8u);
    check32("TGL RPCS value enables the fused render slice", context[0x43], 0x80041000u);

    IGU32 waPages[2048] = {};
    IGGtWaBbSlots slots = {};
    IGU32 indirectWords = 0u;
    const IGU32 waResult = igGtWaBbWritePages(
        waPages, 2048u, IG_GT_ENGINE_RENDER, 0x00100000ull, 14u,
        &slots, &indirectWords);
    check32("RCS workaround pages compose", waResult, IG_GTWA_WRITE_OK);
    check32("RCS indirect batch is 32 dwords", indirectWords, 32u);
    check32("RCS indirect batch size calculation", igGtWaBbEmitDwords(IG_GT_ENGINE_RENDER), 32u);

    // gen12_emit_aux_table_inv(): eight literal dwords on RCS0, after the three
    // RCS-specific setup emitters and before Wa_18022495364.
    const IGU32 aux[8] = {
        0x11020001u, 0x00004208u, 0x00000001u, 0x0E01C003u,
        0x00000000u, 0x00004208u, 0x00000000u, 0x00000000u
    };
    for (IGU32 i = 0u; i < 8u; ++i) {
        char label[64];
        std::snprintf(label, sizeof(label), "RCS AUX invalidate dword %u", (unsigned)i);
        check32(label, waPages[21u + i], aux[i]);
    }
    check32("RCS AUX invalidation uses CCS register, not BCS0", waPages[22], 0x4208u);
    check32("RCS state-cache workaround follows AUX invalidation", waPages[29], 0x11000001u);
    check32("RCS state-cache register", waPages[30], 0x20D8u);
    check32("RCS state-cache masked enable", waPages[31], 0x00400040u);
    check32("RCS indirect page follows 14-page render context",
            (IGU32)igGtWaBbIndirectGgtt(0x00100000ull, 14u), 0x0010E000u);

    std::printf("RCS host packet checks: %u checks, %u failures\n", checks, failures);
    return failures == 0u ? 0 : 1;
}
