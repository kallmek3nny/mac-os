// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereComputeSm86610.hpp:
//   - SM 8.6 Compute aperture init (SPA 0x0806 + 49-bit Shared/Local Windows +
//     Non-Throttled spill backing + Shader Exceptions) with window overlap refusal
//   - 49-bit VA trap handler & 40-bit VA valid-span overflow area emitters
//   - SM 8.6 (GA107) grid/threadgroup bounds & warp/register/shared-mem occupancy calculator
//   - End-to-end fenced Compute stream execution!
#include "NVAmpereComputeSm86610.hpp"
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

struct Sm86HwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<Sm86HwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<Sm86HwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<Sm86HwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<Sm86HwSim *>(c);
        if (s.lastPush.size() >= 7u) { s.sem = s.lastPush[s.lastPush.size() - 2u]; s.gpGet = s.gpPut; }
        *v = s.sem; return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<Sm86HwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<Sm86HwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

int main()
{
    NVAmpereComputeStream610 s = {};
    NVAmpereSm86ApertureConfig610 ap = {
        0x0001000000000000ull, // 49-bit shared window (16 MiB aligned)
        0x0001000001000000ull, // 49-bit local window (disjoint, +16 MiB)
        0x0001000010000000ull, // 49-bit local backing (256B aligned)
        1024ull * 1024ull,     // 1 MiB per SM
        16u,                   // GA107 mobile: 16 SMs!
        true
    };

    // 1. SM 8.6 aperture init emits exact 17 dwords with SPA 0x0806 & 49-bit VA upper bits!
    nvC7c0StreamReset(&s);
    checkBool("nvC7c0EmitSm86ApertureInit emits 17 dwords (SPA 0x0806, 49-bit windows, 16 SMs, exceptions=1)",
              nvC7c0EmitSm86ApertureInit(&s, &ap) == NV_GSP_RM610_OK && s.count == 17u &&
              s.push[1] == NV_SM86_SPA_VERSION_WORD &&
              s.push[3] == 0x00010000u && s.push[4] == 0u &&
              s.push[6] == 0x00010000u && s.push[7] == 0x01000000u &&
              s.push[14] == 16u && s.push[16] == 1u);

    // 2. Overlapping Shared & Local memory windows refused!
    NVAmpereSm86ApertureConfig610 badAp = ap; badAp.localMemWindowVa49 = ap.sharedMemWindowVa49;
    checkBool("overlapping Shared & Local memory windows refused cleanly",
              nvC7c0EmitSm86ApertureInit(&s, &badAp) == NV_GSP_RM610_ERR_ARGUMENT);

    // 3. Unaligned (<16 MiB) shared or local memory window refused!
    badAp = ap; badAp.sharedMemWindowVa49 += 0x100000ull;
    const bool badSh = nvC7c0EmitSm86ApertureInit(&s, &badAp) == NV_GSP_RM610_ERR_ARGUMENT;
    badAp = ap; badAp.localMemWindowVa49 += 0x100000ull;
    const bool badLo = nvC7c0EmitSm86ApertureInit(&s, &badAp) == NV_GSP_RM610_ERR_ARGUMENT;
    checkBool("misaligned (<16 MiB) shared or local window refused", badSh && badLo);

    // 4. Invalid maxSmCount (0 or >511) or misaligned localMemBackingVa49 (<256B) refused!
    badAp = ap; badAp.maxSmCount = 0u;
    const bool sm0 = nvC7c0EmitSm86ApertureInit(&s, &badAp) == NV_GSP_RM610_ERR_ARGUMENT;
    badAp.maxSmCount = 512u;
    const bool sm512 = nvC7c0EmitSm86ApertureInit(&s, &badAp) == NV_GSP_RM610_ERR_ARGUMENT;
    badAp = ap; badAp.localMemBackingVa49 += 128u;
    const bool badBk = nvC7c0EmitSm86ApertureInit(&s, &badAp) == NV_GSP_RM610_ERR_ARGUMENT;
    checkBool("invalid maxSmCount (0/512) or misaligned backing VA refused", sm0 && sm512 && badBk);

    // 5. 49-bit VA trap handler (3 dwords: 0x25f8..0x25fc) + disable (0ull)!
    nvC7c0StreamReset(&s);
    checkBool("nvC7c0EmitTrapHandler emits 3 dwords for 49-bit VA & accepts 0ull disable",
              nvC7c0EmitTrapHandler(&s, 0x0001500000000100ull) == NV_GSP_RM610_OK && s.count == 3u &&
              s.push[1] == 0x00015000u && s.push[2] == 0x100u &&
              nvC7c0EmitTrapHandler(&s, 0ull) == NV_GSP_RM610_OK && s.count == 6u);

    // 6. Misaligned (<256B) or >49-bit trap handler VA refused!
    checkBool("misaligned (<256B) or >49-bit trap handler VA refused",
              nvC7c0EmitTrapHandler(&s, 0x0001500000000080ull) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitTrapHandler(&s, (1ull << 49)) == NV_GSP_RM610_ERR_ARGUMENT);

    // 7. Valid-span overflow area (4 dwords: 0x0200..0x0208, 40-bit 4KiB aligned).
    nvC7c0StreamReset(&s);
    checkBool("nvC7c0EmitValidSpanOverflowArea emits 4 dwords for 40-bit 4KiB-aligned VA",
              nvC7c0EmitValidSpanOverflowArea(&s, 0x001500001000ull, 65536u) == NV_GSP_RM610_OK &&
              s.count == 4u && s.push[1] == 0x15u && s.push[2] == 0x1000u && s.push[3] == 65536u);

    // 8. Misaligned (<4KiB), zero-size, or >40-bit overflow area refused!
    checkBool("misaligned (<4KiB), 0-size, or >40-bit valid-span overflow area refused",
              nvC7c0EmitValidSpanOverflowArea(&s, 0x001500000800ull, 4096u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitValidSpanOverflowArea(&s, 0x001500001000ull, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitValidSpanOverflowArea(&s, (1ull << 40), 4096u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 9. SM 8.6 Occupancy: 256 threads/block (8 warps), 32 regs/thread, 0 shared -> 6 blocks/SM = 48/48 warps = 100%!
    NVAmpereSm86LaunchConfig610 lc = {1024u, 1u, 1u, 256u, 1u, 1u, 0u, 32u};
    NVAmpereSm86Occupancy610 occ = {};
    checkBool("256 threads/block @ 32 regs/thread achieves 100% SM 8.6 occupancy (6 blocks, 48 warps/SM)",
              nvAmpereSm86ValidateLaunchConfig(&lc, &occ) && occ.valid &&
              occ.threadsPerBlock == 256u && occ.warpsPerBlock == 8u &&
              occ.maxActiveBlocksPerSm == 6u && occ.activeWarpsPerSm == 48u && occ.occupancyPercent == 100u);

    // 10. SM 8.6 Occupancy limited by registers (128 regs/thread -> max 16 warps/SM -> 2 blocks of 8 warps = 33%)!
    lc.regsPerThread = 128u;
    checkBool("256 threads/block @ 128 regs/thread register-limits to 2 blocks/SM (16/48 warps = 33%)",
              nvAmpereSm86ValidateLaunchConfig(&lc, &occ) && occ.maxActiveBlocksPerSm == 2u &&
              occ.activeWarpsPerSm == 16u && occ.occupancyPercent == 33u);

    // 11. SM 8.6 Occupancy limited by shared memory (48 KiB/block -> floor(100/48)=2 blocks/SM)!
    lc.regsPerThread = 32u; lc.sharedMemBytes = 48u * 1024u;
    checkBool("48 KiB shared mem/block limits GA107 SM 8.6 (100 KiB SRAM) to 2 blocks/SM",
              nvAmpereSm86ValidateLaunchConfig(&lc, &occ) && occ.maxActiveBlocksPerSm == 2u);

    // 12. 99 KiB shared mem/block (SM 8.6 maximum!) allows 1 block/SM; 100 KiB refused!
    lc.sharedMemBytes = 99u * 1024u;
    const bool ok99 = nvAmpereSm86ValidateLaunchConfig(&lc, &occ) && occ.maxActiveBlocksPerSm == 1u;
    lc.sharedMemBytes = 100u * 1024u;
    const bool bad100 = !nvAmpereSm86ValidateLaunchConfig(&lc, &occ);
    checkBool("99 KiB shared mem/block succeeds (1 block/SM) while 100 KiB exceeds SM 8.6 CTA cap", ok99 && bad100);

    // 13. Small CTA (32 threads = 1 warp) hits SM 8.6 16-block/SM cap (16 warps/SM = 33%)!
    NVAmpereSm86LaunchConfig610 tiny = {64u, 1u, 1u, 32u, 1u, 1u, 0u, 16u};
    checkBool("32-thread CTA caps at SM 8.6 16-blocks/SM ceiling (16/48 warps = 33%)",
              nvAmpereSm86ValidateLaunchConfig(&tiny, &occ) && occ.maxActiveBlocksPerSm == 16u && occ.occupancyPercent == 33u);

    // 14. Block size > 1024 threads (e.g. 32x32x2 = 2048) or blockZ > 64 refused!
    NVAmpereSm86LaunchConfig610 bigB = {1u, 1u, 1u, 32u, 32u, 2u, 0u, 32u};
    NVAmpereSm86LaunchConfig610 bigZ = {1u, 1u, 1u, 1u, 1u, 65u, 0u, 32u};
    checkBool("CTA > 1024 threads or blockZ > 64 refused cleanly",
              !nvAmpereSm86ValidateLaunchConfig(&bigB, &occ) && !nvAmpereSm86ValidateLaunchConfig(&bigZ, &occ));

    // 15. Grid bounds (gridY > 65535, gridZ > 65535, gridX > 0x7fffffff, or 0) refused!
    NVAmpereSm86LaunchConfig610 badG = {1u, 65536u, 1u, 32u, 1u, 1u, 0u, 32u};
    const bool gy = !nvAmpereSm86ValidateLaunchConfig(&badG, &occ);
    badG = {0x80000000u, 1u, 1u, 32u, 1u, 1u, 0u, 32u};
    const bool gx = !nvAmpereSm86ValidateLaunchConfig(&badG, &occ);
    badG = {0u, 1u, 1u, 32u, 1u, 1u, 0u, 32u};
    const bool gz = !nvAmpereSm86ValidateLaunchConfig(&badG, &occ);
    checkBool("out-of-range grid dimensions (gridX>=2^31, gridY>65535, 0) refused", gy && gx && gz);

    // 16. Registers per thread > 255 refused!
    NVAmpereSm86LaunchConfig610 badR = {1u, 1u, 1u, 32u, 1u, 1u, 0u, 256u};
    checkBool("regsPerThread > 255 refused cleanly", !nvAmpereSm86ValidateLaunchConfig(&badR, &occ));

    // 17. Impossible register pressure (1024 threads/block @ 255 regs/thread -> 0 blocks/SM) refused!
    NVAmpereSm86LaunchConfig610 impR = {1u, 1u, 1u, 1024u, 1u, 1u, 0u, 255u};
    checkBool("1024 threads/block @ 255 regs/thread (exceeds 65536 regs/SM) refused cleanly",
              !nvAmpereSm86ValidateLaunchConfig(&impR, &occ));

    // 18. Stream overflow returns ERR_SIZE cleanly!
    nvC7c0StreamReset(&s);
    s.count = NV_C7C0_STREAM_MAX_DWORDS - NV_C7C0_STREAM_FENCE_RESERVE_DWORDS - 8u;
    checkBool("stream overflow returns ERR_SIZE for 17-dword SM 8.6 aperture init",
              nvC7c0EmitSm86ApertureInit(&s, &ap) == NV_GSP_RM610_ERR_SIZE);

    // 19. End-to-end fenced execution of SM 8.6 Aperture Init + Trap Handler + Overflow Area + Inline QMD!
    NVAmpereComputeChannelState610 ch = {};
    ch.tsgAllocated = ch.channelAllocated = ch.computeObjAllocated = true;
    ch.channelBound = ch.channelScheduled = ch.workSubmitTokenReady = true;
    ch.gpFifoEntries = 64u; ch.workSubmitToken = 0x701u; ch.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    Sm86HwSim hw; const auto io = hw.io(); const auto tm = hw.timing(); const auto bd = Sm86HwSim::budget();
    nvC7c0StreamReset(&s);
    nvC7c0EmitSm86ApertureInit(&s, &ap);
    nvC7c0EmitTrapHandler(&s, 0x0001500000000100ull);
    nvC7c0EmitValidSpanOverflowArea(&s, 0x001500001000ull, 65536u);
    NVU32 qmd[NV_C7C0_INLINE_QMD_DWORDS] = {};
    nvC7c0EmitInlineQmdUploadAndDispatch(&s, 0x001234567800ull, qmd);
    const NVU32 bodyCount = s.count;
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("SM 8.6 Compute init + trap + overflow + inline QMD stream executes & retires fence 1",
              nvC7c0SubmitComputeStreamAndWait610(&ch, &st, &io, &tm, &bd, &s,
                                                  0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == bodyCount + NV_C7C0_STREAM_FENCE_RESERVE_DWORDS);

    // 20. Null pointers refused across all SM 8.6 Compute helpers!
    checkBool("null pointers refused cleanly across all SM 8.6 Compute helpers",
              nvC7c0EmitSm86ApertureInit(nullptr, &ap) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitSm86ApertureInit(&s, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitTrapHandler(nullptr, 0ull) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0EmitValidSpanOverflowArea(nullptr, 0x10000000ull, 4096u) == NV_GSP_RM610_ERR_ARGUMENT &&
              !nvAmpereSm86ValidateLaunchConfig(nullptr, &occ) &&
              !nvAmpereSm86ValidateLaunchConfig(&lc, nullptr));

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
