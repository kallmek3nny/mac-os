// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereRenderTargetZbc610.hpp:
//   - MRT 0..7 Blocklinear, Pitch & Layered 2D-Array / 3D Volume color targets
//   - Complete Metal 3 pixel format validation (BGRA8, RGBA8, sRGB, RGBA16F, RGBA32F, RGB10A2, RG11B10F, etc.)
//   - Clear-rect [xMin..xMax, yMin..yMax] & fast ZCULL region clear
//   - All 5 Ampere ROP L2 cache eviction policies & fenced GR0 stream execution!
#include "NVAmpereRenderTargetZbc610.hpp"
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

struct RtZbcHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<RtZbcHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<RtZbcHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<RtZbcHwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<RtZbcHwSim *>(c);
        if (s.lastPush.size() >= 7u) { s.sem = s.lastPush[s.lastPush.size() - 2u]; s.gpGet = s.gpPut; }
        *v = s.sem; return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<RtZbcHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<RtZbcHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

int main()
{
    NVAmpere3dStream610 s = {};
    nvAmpere3dStreamReset(&s);

    // 1. Blocklinear 1920x1080 BGRA8_SRGB 6-layer cubemap MRT 0 emits exact 10 dwords!
    const NVAmpereColorTargetDesc610 blCube = {
        true, 0x001300001000ull, 1920u, 1080u, NV_C797_RT_FMT_BGRA8_SRGB,
        false, 4u, 0u, 6u, false, 8388608u, 2u
    };
    checkBool("blocklinear 1920x1080 BGRA8_SRGB 6-layer MRT 0 emits exact 10 dwords",
              nvC797EmitColorTargetFull(&s, 0u, &blCube) == NV_GSP_RM610_OK &&
              s.count == 10u && s.push[1] == 0x13u && s.push[2] == 0x1000u &&
              s.push[3] == 1920u && s.push[4] == 1080u && s.push[5] == NV_C797_RT_FMT_BGRA8_SRGB &&
              s.push[6] == (4u << 4) && s.push[7] == 6u && s.push[8] == (8388608u >> 2) && s.push[9] == 2u);

    // 2. Pitch 1920x1080 BGRA8_UNORM PRIME linear MRT 1 sets LAYOUT_PITCH (bit 12) cleanly!
    const NVAmpereColorTargetDesc610 pitchRt = {
        true, 0x001300400000ull, 1920u * 4u, 1080u, NV_C797_RT_FMT_BGRA8_UNORM,
        true, 0u, 0u, 1u, false, 0u, 0u
    };
    nvAmpere3dStreamReset(&s);
    checkBool("pitch 1920x1080 BGRA8_UNORM MRT 1 sets LAYOUT_PITCH bit (1<<12)",
              nvC797EmitColorTargetFull(&s, 1u, &pitchRt) == NV_GSP_RM610_OK &&
              s.count == 10u && s.push[6] == (1u << 12));

    // 3. 3D Volume HDR RGBA16_FLOAT MRT 2 sets THIRD_DIMENSION_DEFINES_DEPTH_SIZE (bit 16)!
    const NVAmpereColorTargetDesc610 vol3d = {
        true, 0x001300800000ull, 256u, 256u, NV_C797_RT_FMT_RGBA16_FLOAT,
        false, 3u, 2u, 64u, true, 524288u, 0u
    };
    nvAmpere3dStreamReset(&s);
    checkBool("3D volume RGBA16_FLOAT MRT 2 sets blockHeight=3, blockDepth=2 & 3D-depth bit (1<<16)",
              nvC797EmitColorTargetFull(&s, 2u, &vol3d) == NV_GSP_RM610_OK &&
              s.push[6] == ((3u << 4) | (2u << 8) | (1u << 16)));

    // 4. Disabled MRT emits compact 2 dwords (FORMAT=0)!
    const NVAmpereColorTargetDesc610 disabled = {};
    nvAmpere3dStreamReset(&s);
    checkBool("disabled MRT 7 emits compact 2 dwords (FORMAT=DISABLED)",
              nvC797EmitColorTargetFull(&s, 7u, &disabled) == NV_GSP_RM610_OK &&
              s.count == 2u && s.push[1] == NV_C797_RT_FMT_DISABLED);

    // 5. All 12 verified Metal 3 pixel formats accepted; unknown format (0x99) & DISABLED (0) rejected on enabled RT!
    const NVU32 fmts[12] = {
        NV_C797_RT_FMT_B8G8R8A8_UNORM, NV_C797_RT_FMT_RGBA32_FLOAT, NV_C797_RT_FMT_RGBA16_FLOAT,
        NV_C797_RT_FMT_BGRA8_UNORM, NV_C797_RT_FMT_BGRA8_SRGB, NV_C797_RT_FMT_RGB10A2_UNORM,
        NV_C797_RT_FMT_RGBA8_UNORM, NV_C797_RT_FMT_RGBA8_SRGB, NV_C797_RT_FMT_RG16_FLOAT,
        NV_C797_RT_FMT_RG11B10_FLOAT, NV_C797_RT_FMT_R32_FLOAT, NV_C797_RT_FMT_R8_UNORM
    };
    bool allF = true;
    for (NVU32 i = 0u; i < 12u; ++i) if (!nvC797ColorTargetFormatValid(fmts[i])) allF = false;
    checkBool("all 12 Metal 3 RT pixel formats accepted; 0x00 and 0x99 rejected",
              allF && !nvC797ColorTargetFormatValid(0u) && !nvC797ColorTargetFormatValid(0x99u));

    // 6. Pitch RT with non-64B-aligned stride refused; blocklinear with GOB log2 > 5 refused!
    NVAmpereColorTargetDesc610 badP = pitchRt; badP.widthOrPitchBytes = 100u;
    NVAmpereColorTargetDesc610 badG = blCube; badG.blockHeightLog2 = 6u;
    checkBool("unaligned pitch stride (<64B) & blockHeightLog2 > 5 refused",
              nvC797EmitColorTargetFull(&s, 0u, &badP) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitColorTargetFull(&s, 0u, &badG) == NV_GSP_RM610_ERR_ARGUMENT);

    // 7. Layered RT (>1 layer) with zero or non-256B-aligned arraySlicePitchBytes, or baseLayer >= layers refused!
    NVAmpereColorTargetDesc610 badS0 = blCube; badS0.arraySlicePitchBytes = 0u;
    NVAmpereColorTargetDesc610 badSu = blCube; badSu.arraySlicePitchBytes = 128u;
    NVAmpereColorTargetDesc610 badL  = blCube; badL.baseLayerOffset = 6u;
    checkBool("layered RT refuses 0/unaligned arraySlicePitchBytes & baseLayer >= layers",
              nvC797EmitColorTargetFull(&s, 0u, &badS0) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitColorTargetFull(&s, 0u, &badSu) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitColorTargetFull(&s, 0u, &badL) == NV_GSP_RM610_ERR_ARGUMENT);

    // 8. MRT index >= 8, misaligned (<256B) VA, or >40-bit VA refused!
    NVAmpereColorTargetDesc610 badVa = pitchRt; badVa.gpuVa40 = 0x100080ull;
    NVAmpereColorTargetDesc610 overVa = pitchRt; overVa.gpuVa40 = (1ull << 40);
    checkBool("mrtIndex >= 8, <256B VA, or >40-bit VA refused",
              nvC797EmitColorTargetFull(&s, 8u, &pitchRt) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitColorTargetFull(&s, 0u, &badVa) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitColorTargetFull(&s, 0u, &overVa) == NV_GSP_RM610_ERR_ARGUMENT);

    // 9. Clear-rect [10..1919, 20..1079] + ZCULL fast-clear (Z + Stencil + Rect + Conservative + Array layer 3) emits 5 dwords!
    nvAmpere3dStreamReset(&s);
    const NVU32 expZc = 1u | (1u << 1) | (1u << 2) | (1u << 3) | (1u << 4) | (3u << 5);
    checkBool("nvC797EmitClearRectAndZcullClear emits exact 5 dwords with all ZCULL flags",
              nvC797EmitClearRectAndZcullClear(&s, 10u, 1919u, 20u, 1079u, true, true, true, true, true, 3u) == NV_GSP_RM610_OK &&
              s.count == 5u && s.push[1] == (10u | (1919u << 16)) && s.push[2] == (20u | (1079u << 16)) &&
              s.push[4] == expZc);

    // 10. Clear-rect refuses inverted bounds (xMin > xMax / yMin > yMax), >0xffff, or neither Z nor Stencil enabled!
    checkBool("clear-rect refuses inverted coords, >0xffff, or (!clearZ && !clearStencil)",
              nvC797EmitClearRectAndZcullClear(&s, 100u, 50u, 0u, 100u, true, false, true, false, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitClearRectAndZcullClear(&s, 0u, 100u, 200u, 100u, true, false, true, false, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitClearRectAndZcullClear(&s, 0u, 0x10000u, 0u, 100u, true, false, true, false, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitClearRectAndZcullClear(&s, 0u, 100u, 0u, 100u, false, false, true, false, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 11. ROP L2 cache eviction policies emit exact 9 dwords with policies shifted into bits 5:4!
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitRopL2CachePolicies encodes all 5 ROP L2 policies (9 dwords)",
              nvC797EmitRopL2CachePolicies(&s, NV_C797_ROPL2_EVICT_FIRST, NV_C797_ROPL2_EVICT_NORMAL,
                                           NV_C797_ROPL2_EVICT_LAST, NV_C797_ROPL2_EVICT_LAST, NV_C797_ROPL2_EVICT_NORMAL) == NV_GSP_RM610_OK &&
              s.count == 9u && s.push[1] == (0u << 4) && s.push[3] == (1u << 4) &&
              s.push[5] == (2u << 4) && s.push[7] == (2u << 4) && s.push[8] == (1u << 4));

    // 12. Invalid ROP L2 policy (>2) refused!
    checkBool("ROP L2 eviction policy > 2 refused cleanly",
              nvC797EmitRopL2CachePolicies(&s, 3u, 1u, 1u, 1u, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitRopL2CachePolicies(&s, 1u, 1u, 1u, 1u, 3u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 13. All 8 MRT slots (0..7) configure cleanly in one stream (80 dwords) with distinct headers!
    nvAmpere3dStreamReset(&s);
    bool all8 = true;
    for (NVU32 i = 0u; i < NV_C797_RT_MAX_SLOTS; ++i) {
        if (nvC797EmitColorTargetFull(&s, i, &pitchRt) != NV_GSP_RM610_OK) all8 = false;
    }
    checkBool("all 8 MRT slots (0..7) emit 80 dwords with distinct method headers",
              all8 && s.count == 80u && s.push[0] != s.push[10] && s.push[60] != s.push[70]);

    // 14. Clear ZCULL with useArrayIndex == false masks out rtArrayIndex bits!
    nvAmpere3dStreamReset(&s);
    checkBool("useArrayIndex == false ignores rtArrayIndex16 bits in CLEAR_ZCULL_REGION",
              nvC797EmitClearRectAndZcullClear(&s, 0u, 100u, 0u, 100u, true, false, false, false, false, 15u) == NV_GSP_RM610_OK &&
              s.push[4] == 1u);

    // 15. Stream overflow returns ERR_SIZE cleanly across all 3 emitters!
    nvAmpere3dStreamReset(&s);
    s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 1u;
    checkBool("stream overflow returns ERR_SIZE cleanly across MRT/ZCULL-clear/ROPL2 emitters",
              nvC797EmitColorTargetFull(&s, 0u, &disabled) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitColorTargetFull(&s, 0u, &pitchRt) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitClearRectAndZcullClear(&s, 0u, 10u, 0u, 10u, true, false, true, false, false, 0u) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitRopL2CachePolicies(&s, 1u, 1u, 1u, 1u, 1u) == NV_GSP_RM610_ERR_SIZE);

    // 16. End-to-end fenced GR0 execution: 2 MRTs (blocklinear + pitch) + ZCULL fast clear + ROP L2 policies!
    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x801u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    RtZbcHwSim hw; const auto hIo = hw.io(); const auto hTm = hw.timing(); const auto hBd = RtZbcHwSim::budget();
    nvAmpere3dStreamReset(&s);
    nvC797EmitColorTargetFull(&s, 0u, &blCube);
    nvC797EmitColorTargetFull(&s, 1u, &pitchRt);
    nvC797EmitClearRectAndZcullClear(&s, 0u, 1919u, 0u, 1079u, true, true, true, false, false, 0u);
    nvC797EmitRopL2CachePolicies(&s, 1u, 1u, 2u, 2u, 2u);
    const NVU32 bodyCount = s.count; // 10 + 10 + 5 + 9 = 34
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("2-MRT + ZCULL fast-clear + ROP L2 policy stream executes fenced on GR0 & retires fence 1",
              bodyCount == 34u &&
              nvAmpere3dSubmitStreamAndWait610(&ch3d, &st, &hIo, &hTm, &hBd, &s,
                                               0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == bodyCount + NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 17. Height > 32768 or depthOrArrayLayers > 2048 refused!
    NVAmpereColorTargetDesc610 badH = pitchRt; badH.heightPixels = 32769u;
    NVAmpereColorTargetDesc610 badD = blCube; badD.depthOrArrayLayers = 2049u;
    checkBool("height > 32768 or depthOrArrayLayers > 2048 refused",
              nvC797EmitColorTargetFull(&s, 0u, &badH) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitColorTargetFull(&s, 0u, &badD) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. Blocklinear max GOB depth log2 == 5 accepted & 6 refused!
    NVAmpereColorTargetDesc610 okD5 = vol3d; okD5.blockDepthLog2 = 5u;
    NVAmpereColorTargetDesc610 badD6 = vol3d; badD6.blockDepthLog2 = 6u;
    nvAmpere3dStreamReset(&s);
    checkBool("blockDepthLog2 == 5 accepted & 6 refused",
              nvC797EmitColorTargetFull(&s, 0u, &okD5) == NV_GSP_RM610_OK &&
              nvC797EmitColorTargetFull(&s, 0u, &badD6) == NV_GSP_RM610_ERR_ARGUMENT);

    // 19. Null pointers refused cleanly across all 3 emitters!
    checkBool("null stream/desc pointers refused cleanly",
              nvC797EmitColorTargetFull(nullptr, 0u, &pitchRt) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitColorTargetFull(&s, 0u, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitClearRectAndZcullClear(nullptr, 0u, 10u, 0u, 10u, true, false, true, false, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitRopL2CachePolicies(nullptr, 1u, 1u, 1u, 1u, 1u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Verified clc797.h MRT, clear-rect, ZCULL clear & ROP L2 method offsets pinned!
    checkBool("verified clc797.h MRT/clear-rect/ZCULL-clear/ROPL2 offsets pinned",
              NV_C797_ROPL2_PREFETCH_READ == 0x0218u &&
              NV_C797_MRT_BASE(0) == 0x0800u &&
              NV_C797_MRT_BASE(7) == 0x09c0u &&
              NV_C797_SET_CLEAR_RECT_HORIZ == 0x0d6cu &&
              NV_C797_ROPL2_NONINT_READ == 0x10fcu &&
              NV_C797_ROPL2_INT_READ == 0x1290u &&
              NV_C797_CLEAR_ZCULL_REGION == 0x12c8u &&
              NV_C797_ROPL2_NONINT_WRITE == 0x12d8u &&
              NV_C797_ROPL2_INT_WRITE == 0x12dcu);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
