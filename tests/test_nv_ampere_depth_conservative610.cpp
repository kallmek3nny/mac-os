// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereDepthConservative610.hpp:
//   - Full layered Depth/Stencil Target across all 11 Metal 3 / clc797 formats
//   - Depth test/write/func + FPU-free IEEE-754 Depth-Bounds [min..max] rejecting NaN/Inf/inverted
//   - ZCULL Reverse-Z direction/format, serialization, ROP bypass & subregion allocation rejecting holes 13..14
//   - End-to-end fenced GR0 execution!
#include "NVAmpereDepthConservative610.hpp"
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

struct DepthZcullHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<DepthZcullHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<DepthZcullHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<DepthZcullHwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<DepthZcullHwSim *>(c);
        if (s.lastPush.size() >= 7u) { s.sem = s.lastPush[s.lastPush.size() - 2u]; s.gpGet = s.gpPut; }
        *v = s.sem; return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<DepthZcullHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<DepthZcullHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

int main()
{
    NVAmpere3dStream610 s = {};
    nvAmpere3dStreamReset(&s);

    // 1. Layered 2048x2048 4-cascade shadow-map Depth32Float_Stencil8 (ZF32_X24S8) emits exact 16 dwords!
    const NVAmpereDepthStencilTargetDesc610 csmZt = {
        true, 0x001400002000ull, 2048u, 2048u, NV_C797_ZT_FMT_ZF32_X24S8,
        4u, 4u, 33554432u, 1u, true
    };
    checkBool("layered 4-cascade ZF32_X24S8 depth/stencil target emits exact 16 dwords",
              nvC797EmitDepthStencilTargetFull(&s, &csmZt) == NV_GSP_RM610_OK &&
              s.count == 16u && s.push[1] == 0x14u && s.push[2] == 0x2000u &&
              s.push[3] == NV_C797_ZT_FMT_ZF32_X24S8 && s.push[4] == (4u << 4) &&
              s.push[5] == (33554432u >> 2) && s.push[9] == 4u &&
              s.push[11] == 1u && s.push[13] == 1u && s.push[15] == 1u);

    // 2. Single-layer Z24S8 sets ARRAY_SIZE_IS_ONE bit (1<<16) in SET_ZT_SIZE_C!
    const NVAmpereDepthStencilTargetDesc610 singleZt = {
        true, 0x001402000000ull, 1920u, 1080u, NV_C797_ZT_FMT_Z24S8,
        4u, 1u, 0u, 0u, false
    };
    nvAmpere3dStreamReset(&s);
    checkBool("single-layer Z24S8 sets ARRAY_SIZE_IS_ONE bit (1<<16) & Z-compress=0",
              nvC797EmitDepthStencilTargetFull(&s, &singleZt) == NV_GSP_RM610_OK &&
              s.push[9] == (1u | (1u << 16)) && s.push[15] == 0u);

    // 3. Disabled ZT emits compact 2 dwords (SET_ZT_SELECT = 0)!
    const NVAmpereDepthStencilTargetDesc610 disZt = {};
    nvAmpere3dStreamReset(&s);
    checkBool("disabled ZT emits compact 2 dwords (SET_ZT_SELECT=0)",
              nvC797EmitDepthStencilTargetFull(&s, &disZt) == NV_GSP_RM610_OK &&
              s.count == 2u && s.push[1] == 0u);

    // 4. All 11 verified clc797 ZT formats accepted; unknown formats (0, 0x12, 0x1a, 0x20) rejected!
    const NVU32 fmts[11] = {
        NV_C797_ZT_FMT_ZF32, NV_C797_ZT_FMT_Z16, NV_C797_ZT_FMT_Z24S8, NV_C797_ZT_FMT_X8Z24,
        NV_C797_ZT_FMT_S8Z24, NV_C797_ZT_FMT_S8, NV_C797_ZT_FMT_V8Z24, NV_C797_ZT_FMT_ZF32_X24S8,
        NV_C797_ZT_FMT_X8Z24_X16V8S8, NV_C797_ZT_FMT_ZF32_X16V8X8, NV_C797_ZT_FMT_ZF32_X16V8S8
    };
    bool allZt = true;
    for (NVU32 i = 0u; i < 11u; ++i) if (!nvC797ZtFormatValid(fmts[i])) allZt = false;
    checkBool("all 11 clc797 ZT formats accepted; invalid codes (0/0x12/0x1a/0x20) rejected",
              allZt && !nvC797ZtFormatValid(0u) && !nvC797ZtFormatValid(0x12u) &&
              !nvC797ZtFormatValid(0x1au) && !nvC797ZtFormatValid(0x20u));

    // 5. Layered ZT with 0 or non-256B-aligned arraySlicePitchBytes, or baseLayer >= layers refused!
    NVAmpereDepthStencilTargetDesc610 badS0 = csmZt; badS0.arraySlicePitchBytes = 0u;
    NVAmpereDepthStencilTargetDesc610 badSu = csmZt; badSu.arraySlicePitchBytes = 128u;
    NVAmpereDepthStencilTargetDesc610 badL  = csmZt; badL.baseLayerOffset = 4u;
    checkBool("layered ZT refuses 0/unaligned arraySlicePitchBytes & baseLayer >= layers",
              nvC797EmitDepthStencilTargetFull(&s, &badS0) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthStencilTargetFull(&s, &badSu) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthStencilTargetFull(&s, &badL) == NV_GSP_RM610_ERR_ARGUMENT);

    // 6. Misaligned (<256B) ZT VA, >40-bit VA, or blockHeightLog2 > 5 refused!
    NVAmpereDepthStencilTargetDesc610 badVa = singleZt; badVa.gpuVa40 = 0x100080ull;
    NVAmpereDepthStencilTargetDesc610 badG  = singleZt; badG.blockHeightLog2 = 6u;
    checkBool("<256B ZT VA or blockHeightLog2 > 5 refused",
              nvC797EmitDepthStencilTargetFull(&s, &badVa) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthStencilTargetFull(&s, &badG) == NV_GSP_RM610_ERR_ARGUMENT);

    // 7. Depth test/write/func (OGL_GEQUAL Reverse-Z!) + Depth Bounds [0.1..0.9] + PostZ PS IMask emits exact 13 dwords!
    const NVAmpereDepthBoundsControl610 revZ = {
        true, true, 0x206u, // OGL_GEQUAL
        true, 0x3dcccccdU, 0x3f666666U, // 0.1f .. 0.9f
        true
    };
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitDepthControlAndBounds emits exact 13 dwords for Reverse-Z + [0.1,0.9] bounds",
              nvC797EmitDepthControlAndBounds(&s, &revZ) == NV_GSP_RM610_OK &&
              s.count == 13u && s.push[1] == 1u && s.push[3] == 0x3dcccccdU &&
              s.push[4] == 0x3f666666U && s.push[6] == 1u && s.push[8] == 1u &&
              s.push[10] == 0x206u && s.push[12] == 1u);

    // 8. Depth bounds rejects NaN, +Inf, and inverted [0.9..0.1] when depthBoundsTestEnable == true!
    NVAmpereDepthBoundsControl610 badNan = revZ; badNan.depthBoundsMinBits = 0x7fc00000U;
    NVAmpereDepthBoundsControl610 badInf = revZ; badInf.depthBoundsMaxBits = 0x7f800000U;
    NVAmpereDepthBoundsControl610 badInv = revZ; badInv.depthBoundsMinBits = 0x3f666666U; badInv.depthBoundsMaxBits = 0x3dcccccdU;
    checkBool("depth bounds test rejects NaN, +Inf & min > max FPU-free",
              nvC797EmitDepthControlAndBounds(&s, &badNan) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthControlAndBounds(&s, &badInf) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthControlAndBounds(&s, &badInv) == NV_GSP_RM610_ERR_ARGUMENT);

    // 9. Signed zero (-0.0f <= +0.0f) accepted; invalid depthFunc (0, 9, 0x208) refused!
    NVAmpereDepthBoundsControl610 negZero = revZ; negZero.depthBoundsMinBits = 0x80000000U; negZero.depthBoundsMaxBits = 0x00000000U;
    NVAmpereDepthBoundsControl610 badFn0 = revZ; badFn0.depthFunc = 0u;
    NVAmpereDepthBoundsControl610 badFn9 = revZ; badFn9.depthFunc = 9u;
    NVAmpereDepthBoundsControl610 badFnO = revZ; badFnO.depthFunc = 0x208u;
    nvAmpere3dStreamReset(&s);
    checkBool("-0.0f <= +0.0f accepted; invalid depthFunc (0/9/0x208) refused",
              nvC797EmitDepthControlAndBounds(&s, &negZero) == NV_GSP_RM610_OK &&
              nvC797EmitDepthControlAndBounds(&s, &badFn0) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthControlAndBounds(&s, &badFn9) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthControlAndBounds(&s, &badFnO) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. ZCULL Reverse-Z (ZDIR_GREATER + ZFMT_ZF32_1) + Serialization + ROP Bypass + Subregion emits 12 dwords!
    const NVAmpereZcullPipelineConfig610 zcCfg = {
        true, true, true, false, 7u,
        true, 3u,
        NV_C797_ZCULL_ZDIR_GREATER, NV_C797_ZCULL_ZFMT_ZF32_1,
        true, 0x001234u, 2u, 512u, NV_C797_ZCULL_SUBREG_FMT_ZS_16X16_4X4, true
    };
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitZcullPipelineAndSubregion emits exact 12 dwords for Reverse-Z + subregions",
              nvC797EmitZcullPipelineAndSubregion(&s, &zcCfg) == NV_GSP_RM610_OK &&
              s.count == 12u && s.push[1] == 1u &&
              s.push[3] == (1u | (1u << 4) | (7u << 12)) &&
              s.push[4] == (1u | (0x001234u << 4)) &&
              s.push[6] == (2u | (512u << 8) | (1u << 24)) &&
              s.push[7] == 1u &&
              s.push[9] == (1u | (3u << 4)) &&
              s.push[11] == (1u | (3u << 16)));

    // 11. ZCULL subregion format enum holes 13 (0x0d) and 14 (0x0e) rejected cleanly; 0..12 and 15 (NONE) accepted!
    bool subOk = true;
    for (NVU32 f = 0u; f <= 12u; ++f) if (!nvC797ZtSubregionFormatValid(f)) subOk = false;
    checkBool("ZCULL subregion format accepts 0..12 & 15 (NONE), rejects holes 13, 14 & >=16",
              subOk && nvC797ZtSubregionFormatValid(15u) &&
              !nvC797ZtSubregionFormatValid(13u) && !nvC797ZtSubregionFormatValid(14u) &&
              !nvC797ZtSubregionFormatValid(16u));

    // 12. Invalid ZCULL threshold (>15), zdir (>1), zformat (>3), or serialization (>3) refused!
    NVAmpereZcullPipelineConfig610 b1 = zcCfg; b1.ropBypassThreshold = 16u;
    NVAmpereZcullPipelineConfig610 b2 = zcCfg; b2.zdir = 2u;
    NVAmpereZcullPipelineConfig610 b3 = zcCfg; b3.zformat = 4u;
    NVAmpereZcullPipelineConfig610 b4 = zcCfg; b4.serializationApplied = 4u;
    checkBool("out-of-range ZCULL bypass threshold/zdir/zformat/serialization refused",
              nvC797EmitZcullPipelineAndSubregion(&s, &b1) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitZcullPipelineAndSubregion(&s, &b2) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitZcullPipelineAndSubregion(&s, &b3) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitZcullPipelineAndSubregion(&s, &b4) == NV_GSP_RM610_ERR_ARGUMENT);

    // 13. Invalid ZCULL subregion format (13/14) or normalizedAliquots (>24-bit) refused!
    NVAmpereZcullPipelineConfig610 b5 = zcCfg; b5.subregionFormat = 13u;
    NVAmpereZcullPipelineConfig610 b6 = zcCfg; b6.normalizedAliquots = 0x01000000u;
    checkBool("ZCULL subregion format hole 13 or >24-bit normalizedAliquots refused",
              nvC797EmitZcullPipelineAndSubregion(&s, &b5) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitZcullPipelineAndSubregion(&s, &b6) == NV_GSP_RM610_ERR_ARGUMENT);

    // 14. All 8 D3D depth compare funcs (1..8) and all 8 OGL funcs (0x200..0x207) accepted!
    bool allDf = true;
    for (NVU32 i = 1u; i <= 8u; ++i) if (!nvC797ZtDepthFuncValid(i)) allDf = false;
    for (NVU32 i = 0x200u; i <= 0x207u; ++i) if (!nvC797ZtDepthFuncValid(i)) allDf = false;
    checkBool("all 8 D3D (1..8) and all 8 OGL (0x200..0x207) depth funcs accepted", allDf);

    // 15. Stream overflow returns ERR_SIZE cleanly across all 3 emitters!
    nvAmpere3dStreamReset(&s);
    s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 1u;
    checkBool("stream overflow returns ERR_SIZE cleanly across ZT/DepthCtl/ZCULL emitters",
              nvC797EmitDepthStencilTargetFull(&s, &disZt) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitDepthStencilTargetFull(&s, &csmZt) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitDepthControlAndBounds(&s, &revZ) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitZcullPipelineAndSubregion(&s, &zcCfg) == NV_GSP_RM610_ERR_SIZE);

    // 16. End-to-end fenced GR0 execution: layered ZF32_X24S8 + Reverse-Z depth bounds + ZCULL subregion!
    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x901u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    DepthZcullHwSim hw; const auto hIo = hw.io(); const auto hTm = hw.timing(); const auto hBd = DepthZcullHwSim::budget();
    nvAmpere3dStreamReset(&s);
    nvC797EmitDepthStencilTargetFull(&s, &csmZt);
    nvC797EmitDepthControlAndBounds(&s, &revZ);
    nvC797EmitZcullPipelineAndSubregion(&s, &zcCfg);
    const NVU32 bodyCount = s.count; // 16 + 13 + 12 = 41
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("41-dw layered ZT + Reverse-Z bounds + ZCULL subregion executes fenced on GR0",
              bodyCount == 41u &&
              nvAmpere3dSubmitStreamAndWait610(&ch3d, &st, &hIo, &hTm, &hBd, &s,
                                               0x001a000000ull, 0u, 0x001b000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == bodyCount + NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 17. Width/height > 32768 or arrayLayers > 2048 refused!
    NVAmpereDepthStencilTargetDesc610 badW = singleZt; badW.widthPixels = 32769u;
    NVAmpereDepthStencilTargetDesc610 badA = csmZt; badA.arrayLayers = 2049u;
    checkBool("ZT width > 32768 or arrayLayers > 2048 refused",
              nvC797EmitDepthStencilTargetFull(&s, &badW) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthStencilTargetFull(&s, &badA) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. Stencil-only S8 (0x17) target emits cleanly!
    NVAmpereDepthStencilTargetDesc610 s8Only = singleZt; s8Only.hwFormat = NV_C797_ZT_FMT_S8;
    nvAmpere3dStreamReset(&s);
    checkBool("Metal Stencil8-only (0x17) ZT emits cleanly",
              nvC797EmitDepthStencilTargetFull(&s, &s8Only) == NV_GSP_RM610_OK &&
              s.push[3] == NV_C797_ZT_FMT_S8);

    // 19. Null pointers refused cleanly across all 3 emitters!
    checkBool("null pointers refused cleanly across all 3 emitters",
              nvC797EmitDepthStencilTargetFull(nullptr, &singleZt) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthStencilTargetFull(&s, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthControlAndBounds(nullptr, &revZ) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthControlAndBounds(&s, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitZcullPipelineAndSubregion(nullptr, &zcCfg) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitZcullPipelineAndSubregion(&s, nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Verified clc797.h ZT, depth-bounds & ZCULL pipeline method offsets pinned!
    checkBool("verified clc797.h ZT/depth-bounds/ZCULL offsets pinned",
              NV_C797_ZCULL_VIS_PRIM_OPT == 0x02bcu &&
              NV_C797_ZCULL_ROP_BYPASS == 0x02e4u &&
              NV_C797_ZCULL_SUBREGION_ALLOC == 0x02f8u &&
              NV_C797_ZCULL_SERIALIZATION == 0x0da8u &&
              NV_C797_ZCULL_DIR_FORMAT == 0x0dbcu &&
              NV_C797_ZT_POST_Z_PS_IMASK == 0x0f1cu &&
              NV_C797_ZT_DEPTH_BOUNDS_MIN == 0x0f9cu &&
              NV_C797_ZT_FULL_BASE == 0x0fe0u &&
              NV_C797_ZT_FULL_LAYER == 0x179cu &&
              NV_C797_ZT_Z_COMPRESSION == 0x19ccu);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
