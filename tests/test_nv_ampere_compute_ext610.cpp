// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereComputeExt610.hpp:
//   - Activate compute perf settings (0x12a8)
//   - 49-bit VA TIC/TSC texture & bindless CB pool binding + cache invalidation
//   - Compute shader cache invalidation (clc7c0.h = 0x1698) + optional WFI
//   - Inline 256-byte QMD upload (SET_INLINE_QMD_ADDRESS_A/B + LOAD_INLINE_QMD_DATA[0..63]) + PCAS2 launch
//   - 16-byte Compute GPU timestamp reports & conditional execution
//   - End-to-end fenced Compute stream execution & timeout quarantine!
#include "NVAmpereComputeExt610.hpp"
#include <cstdio>
#include <vector>

static int gChecks = 0, gFailures = 0;

static bool checkBool(const char *label, bool ok)
{
    ++gChecks;
    if (!ok) {
        ++gFailures;
        std::printf("FAIL: %s\n", label);
    }
    return ok;
}

struct CompExtHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    bool stall = false;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<CompExtHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<CompExtHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<CompExtHwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<CompExtHwSim *>(c);
        if (!s.stall && s.lastPush.size() >= 7u) {
            s.sem = s.lastPush[s.lastPush.size() - 2u];
            s.gpGet = s.gpPut;
        }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<CompExtHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<CompExtHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

int main()
{
    NVAmpereComputeStream610 s = {};

    // 1. Activate compute perf settings (2 dwords).
    nvC7c0StreamReset(&s);
    checkBool("nvC7c0EmitActivatePerfSettings emits 2-dword 0x12a8 packet",
              nvC7c0EmitActivatePerfSettings(&s, true) == NV_GSP_RM610_OK && s.count == 2u &&
              s.push[0] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_ACTIVATE_PERF_SETTINGS, 1u) &&
              s.push[1] == 1u);

    // 2. 49-bit VA TIC/TSC + bindless CB slot + cache invalidation (14 dwords).
    nvC7c0StreamReset(&s);
    checkBool("nvC7c0EmitTextureAndBindlessPools encodes full 49-bit VA TIC/TSC + bindless slot 3",
              nvC7c0EmitTextureAndBindlessPools(&s, 0x0001a00000000020ull, 128u,
                                                0x0001b00000000040ull, 64u, 3u) == NV_GSP_RM610_OK &&
              s.count == 14u && s.push[1] == 0x0001a000u && s.push[2] == 0x20u && s.push[3] == 128u &&
              s.push[5] == 0x0001b000u && s.push[9] == 3u);

    // 3. Invalid bindless CB slot (>7), unaligned TIC/TSC VA (<32B), or 0 maxIndex refused.
    checkBool("invalid bindless slot (>7), misaligned pool VA (<32B), and 0 maxIndex refused",
              nvC7c0EmitTextureAndBindlessPools(&s, 0x10000000ull, 16u, 0x20000000ull, 16u, 8u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitTextureAndBindlessPools(&s, 0x10000010ull, 16u, 0x20000000ull, 16u, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitTextureAndBindlessPools(&s, 0x10000000ull, 0u, 0x20000000ull, 16u, 0u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 4. Compute shader cache invalidation uses clc7c0.h 0x1698 (distinct from 3D 0x0da4!).
    nvC7c0StreamReset(&s);
    checkBool("compute shader cache invalidation uses exact clc7c0.h offset 0x1698 + optional WFI",
              nvC7c0EmitInvalidateShaderCaches(&s, NV_C7C0_INV_SHADER_ALL, true) == NV_GSP_RM610_OK &&
              s.count == 4u &&
              s.push[2] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_INVALIDATE_SHADER_CACHES_NO_WFI, 1u) &&
              s.push[3] == NV_C7C0_INV_SHADER_ALL);

    checkBool("zero or unknown compute shader cache mask refused",
              nvC7c0EmitInvalidateShaderCaches(&s, 0u, false) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitInvalidateShaderCaches(&s, 0x80000000u, false) == NV_GSP_RM610_ERR_ARGUMENT);

    // 5. Inline 256-byte QMD upload + PCAS2 dispatch (72 dwords!).
    NVU32 qmd[NV_C7C0_INLINE_QMD_DWORDS] = {};
    for (NVU32 i = 0u; i < NV_C7C0_INLINE_QMD_DWORDS; ++i) qmd[i] = 0xc7c00000u | i;
    nvC7c0StreamReset(&s);
    const NVGspWprU64 qmdVa = 0x001234567800ull; // 40-bit VA, 256B aligned!
    checkBool("inline 256-byte QMD upload & dispatch emits exact 72 dwords with va>>8 and PCAS2",
              nvC7c0EmitInlineQmdUploadAndDispatch(&s, qmdVa, qmd) == NV_GSP_RM610_OK &&
              s.count == 72u &&
              s.push[1] == 0u && s.push[2] == static_cast<NVU32>(qmdVa >> 8) &&
              s.push[4] == qmd[0] && s.push[67] == qmd[63] &&
              s.push[69] == static_cast<NVU32>(qmdVa >> 8) &&
              s.push[71] == NV_C7C0_PCAS2_INVALIDATE_PREFETCH_COPY_SCHED);

    // 6. Unaligned QMD VA (<256B) and >40-bit QMD VA refused!
    checkBool("unaligned (<256B) and >40-bit inline QMD VAs refused",
              nvC7c0EmitInlineQmdUploadAndDispatch(&s, 0x001234567880ull, qmd) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitInlineQmdUploadAndDispatch(&s, 1ull << 40, qmd) == NV_GSP_RM610_ERR_ARGUMENT);

    // 7. 16-byte Compute GPU timestamp report (4-word PTIMER record, 16B aligned).
    nvC7c0StreamReset(&s);
    checkBool("compute timestamp report emits 5 dwords with 4-word PTIMER encoding",
              nvC7c0EmitTimestampReport(&s, 0x001500000010ull, 0x77u) == NV_GSP_RM610_OK &&
              s.count == 5u && s.push[1] == 0x15u && s.push[2] == 0x10u && s.push[3] == 0x77u && s.push[4] == 0u);
    checkBool("misaligned (<16B) compute timestamp VA refused",
              nvC7c0EmitTimestampReport(&s, 0x001500000008ull, 1u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 8. Conditional compute execution (SET_RENDER_ENABLE_A/B/C).
    nvC7c0StreamReset(&s);
    checkBool("compute conditional enable emits 4 dwords for CONDITIONAL & 2 dwords for TRUE",
              nvC7c0EmitConditionalEnable(&s, 2u, 0x001500000020ull) == NV_GSP_RM610_OK && s.count == 4u &&
              nvC7c0EmitConditionalEnable(&s, 1u, 0ull) == NV_GSP_RM610_OK && s.count == 6u);
    checkBool("invalid conditional mode (>4) or misaligned predicate VA refused",
              nvC7c0EmitConditionalEnable(&s, 5u, 0x001500000020ull) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitConditionalEnable(&s, 2u, 0x001500000028ull) == NV_GSP_RM610_ERR_ARGUMENT);

    // 9. End-to-end fenced execution of a full Compute stream (Perf + TIC/TSC + CacheInv + TS_Start + Inline QMD + TS_End)!
    NVAmpereComputeChannelState610 ch = {};
    ch.tsgAllocated = ch.channelAllocated = ch.computeObjAllocated = true;
    ch.channelBound = ch.channelScheduled = ch.workSubmitTokenReady = true;
    ch.gpFifoEntries = 64u; ch.workSubmitToken = 0x502u; ch.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {};
    nvGspCeSubmitStateInit610(&st, 100000ull);
    CompExtHwSim hw;
    const auto io = hw.io(); const auto timing = hw.timing(); const auto budget = CompExtHwSim::budget();

    nvC7c0StreamReset(&s);
    nvC7c0EmitActivatePerfSettings(&s, true);
    nvC7c0EmitTextureAndBindlessPools(&s, 0x0014000000ull, 32u, 0x0014010000ull, 16u, 0u);
    nvC7c0EmitInvalidateShaderCaches(&s, NV_C7C0_INV_SHADER_ALL, false);
    nvC7c0EmitTimestampReport(&s, 0x001500000000ull, 1u);
    nvC7c0EmitInlineQmdUploadAndDispatch(&s, qmdVa, qmd);
    nvC7c0EmitTimestampReport(&s, 0x001500000010ull, 2u);
    const NVU32 bodyCount = s.count;

    NVAmpereComputeDispatchResult610 res = {};
    checkBool("full Compute stream (Perf+TIC/TSC+Inv+TS+InlineQMD+TS) executes via GPFIFO & retires fence 1",
              nvC7c0SubmitComputeStreamAndWait610(&ch, &st, &io, &timing, &budget, &s,
                                                  0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull && s.finalized &&
              hw.lastPush.size() == bodyCount + NV_C7C0_STREAM_FENCE_RESERVE_DWORDS);

    // 10. Resubmitting an already-finalized stream refused with ERR_INPUT.
    checkBool("already-finalized compute stream refused cleanly",
              nvC7c0SubmitComputeStreamAndWait610(&ch, &st, &io, &timing, &budget, &s,
                                                  0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_ERR_INPUT);

    // 11. Overlapping pushbuffer & fence VA rejected with ERR_PLAN!
    nvC7c0StreamReset(&s);
    nvC7c0EmitActivatePerfSettings(&s, true);
    checkBool("overlapping pushbuffer and fence VA rejected with ERR_PLAN",
              nvC7c0SubmitComputeStreamAndWait610(&ch, &st, &io, &timing, &budget, &s,
                                                  0x0018000000ull, 0u, 0x0018000008ull, &res) == NV_CE_SUBMIT610_ERR_PLAN);

    // 12. Stalled GPU timeout poisons compute submit state & raises quarantine obligations!
    hw.stall = true;
    checkBool("stalled GPU timeout during Compute stream poisons channel & raises quarantine",
              nvC7c0SubmitComputeStreamAndWait610(&ch, &st, &io, &timing, &budget, &s,
                                                  0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_ERR_TIMEOUT &&
              st.faulted && st.obligations.quarantineChannel);

    // 13. Poisoned channel refuses subsequent Compute stream!
    hw.stall = false;
    nvC7c0StreamReset(&s);
    nvC7c0EmitActivatePerfSettings(&s, true);
    checkBool("poisoned compute channel refuses subsequent stream with ERR_FAULTED",
              nvC7c0SubmitComputeStreamAndWait610(&ch, &st, &io, &timing, &budget, &s,
                                                  0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_ERR_FAULTED);

    // 14. Empty stream refused with ERR_INPUT.
    nvC7c0StreamReset(&s);
    NVGspCeSubmitState610 freshSt = {}; nvGspCeSubmitStateInit610(&freshSt, 100000ull);
    checkBool("empty compute stream refused with ERR_INPUT",
              nvC7c0SubmitComputeStreamAndWait610(&ch, &freshSt, &io, &timing, &budget, &s,
                                                  0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_ERR_INPUT);

    // 15. Stream overflow refuses 72-dword inline QMD cleanly.
    s.count = NV_C7C0_STREAM_MAX_DWORDS - NV_C7C0_STREAM_FENCE_RESERVE_DWORDS - 10u;
    checkBool("stream overflow returns ERR_SIZE for 72-dword inline QMD",
              nvC7c0EmitInlineQmdUploadAndDispatch(&s, qmdVa, qmd) == NV_GSP_RM610_ERR_SIZE);

    // 16. Null pointer guards across all Compute Ext helpers.
    checkBool("null pointers refused across all Compute Ext emitters & submitter",
              nvC7c0EmitActivatePerfSettings(nullptr, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitTextureAndBindlessPools(nullptr, 0x10000000ull, 1u, 0x20000000ull, 1u, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitInvalidateShaderCaches(nullptr, NV_C7C0_INV_SHADER_ALL, false) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitInlineQmdUploadAndDispatch(nullptr, qmdVa, qmd) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitInlineQmdUploadAndDispatch(&s, qmdVa, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitTimestampReport(nullptr, 0x001500000000ull, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitConditionalEnable(nullptr, 1u, 0ull) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0SubmitComputeStreamAndWait610(&ch, &freshSt, &io, &timing, &budget, &s,
                                                  0x0018000000ull, 0u, 0x0019000000ull, nullptr) == NV_CE_SUBMIT610_ERR_INPUT);

    // 17. Activate perf settings disable emits 0.
    nvC7c0StreamReset(&s);
    checkBool("nvC7c0EmitActivatePerfSettings(false) emits 0",
              nvC7c0EmitActivatePerfSettings(&s, false) == NV_GSP_RM610_OK && s.push[1] == 0u);

    // 18. Invalidate without WFI emits 2 dwords.
    nvC7c0StreamReset(&s);
    checkBool("nvC7c0EmitInvalidateShaderCaches(waitForIdle=false) emits 2 dwords",
              nvC7c0EmitInvalidateShaderCaches(&s, NV_C7C0_INV_SHADER_DATA_BIT, false) == NV_GSP_RM610_OK &&
              s.count == 2u && s.push[1] == NV_C7C0_INV_SHADER_DATA_BIT);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
