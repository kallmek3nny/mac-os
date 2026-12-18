// SPDX-License-Identifier: MIT
// Host-only verification of NVAmperePerMrtBlendPrim610.hpp:
//   - Independent per-MRT (0..7) blend equations & dual-source SRC1_COLOR/SRC1_ALPHA
//   - Rejection of clc797.h invalid blend factor holes (0, 12, 13, >19) and ops (0, >5)
//   - Blend optimization controls (ALLOW_FLOAT_PIXEL_KILLS, ITERATED_BLEND_OPT)
//   - FPU-free IEEE-754 line width & point size validation + provoking vertex
//   - End-to-end fenced GR0 stream execution!
#include "NVAmperePerMrtBlendPrim610.hpp"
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

struct MrtBlendHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<MrtBlendHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<MrtBlendHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<MrtBlendHwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<MrtBlendHwSim *>(c);
        if (s.lastPush.size() >= 7u) { s.sem = s.lastPush[s.lastPush.size() - 2u]; s.gpGet = s.gpPut; }
        *v = s.sem; return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<MrtBlendHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<MrtBlendHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

int main()
{
    NVAmpere3dStream610 s = {};
    nvAmpere3dStreamReset(&s);

    // 1. Per-target blend enable + blend optimizations emit exact 6 dwords!
    checkBool("nvC797EmitBlendPerTargetModeAndOpt emits exact 6 dwords",
              nvC797EmitBlendPerTargetModeAndOpt(&s, true, true, NV_C797_ITER_BLEND_OPT_SRC_ALPHA_0) == NV_GSP_RM610_OK &&
              s.count == 6u && s.push[1] == 1u && s.push[3] == 1u && s.push[5] == 2u);

    // 2. Out-of-range iteratedOptMode (>3) refused!
    checkBool("iteratedOptMode > 3 refused cleanly",
              nvC797EmitBlendPerTargetModeAndOpt(&s, true, false, 4u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 3. MRT 0 separate color/alpha alpha-blend emits exact 10 dwords!
    const NVAmpereMrtBlendDesc610 stdAlpha = {
        true, true,
        NV_C797_BLEND_D3D_OP_ADD, NV_C797_BLEND_D3D_FACTOR_SRC_ALPHA, NV_C797_BLEND_D3D_FACTOR_INV_SRC_ALPHA,
        NV_C797_BLEND_D3D_OP_MAX, NV_C797_BLEND_D3D_FACTOR_ONE, NV_C797_BLEND_D3D_FACTOR_ONE
    };
    nvAmpere3dStreamReset(&s);
    checkBool("MRT 0 separate color/alpha blend emits exact 10 dwords",
              nvC797EmitMrtBlendConfig(&s, 0u, &stdAlpha) == NV_GSP_RM610_OK &&
              s.count == 10u && s.push[1] == 1u && s.push[3] == 1u &&
              s.push[4] == NV_C797_BLEND_D3D_OP_ADD && s.push[7] == NV_C797_BLEND_D3D_OP_MAX);

    // 4. MRT 7 dual-source blending (SRC1_COLOR / INV_SRC1_ALPHA) encodes accurately!
    const NVAmpereMrtBlendDesc610 dualSrc = {
        true, true,
        NV_C797_BLEND_D3D_OP_ADD, NV_C797_BLEND_D3D_FACTOR_ONE, NV_C797_BLEND_D3D_FACTOR_INV_SRC1_COLOR,
        NV_C797_BLEND_D3D_OP_ADD, NV_C797_BLEND_D3D_FACTOR_ONE, NV_C797_BLEND_D3D_FACTOR_INV_SRC1_ALPHA
    };
    nvAmpere3dStreamReset(&s);
    checkBool("MRT 7 dual-source blend (INV_SRC1_COLOR / INV_SRC1_ALPHA) encodes accurately",
              nvC797EmitMrtBlendConfig(&s, 7u, &dualSrc) == NV_GSP_RM610_OK &&
              s.count == 10u && s.push[6] == NV_C797_BLEND_D3D_FACTOR_INV_SRC1_COLOR &&
              s.push[9] == NV_C797_BLEND_D3D_FACTOR_INV_SRC1_ALPHA);

    // 5. Disabled MRT blend omits 7 equation dwords (exact 2 dwords)!
    const NVAmpereMrtBlendDesc610 disabled = {};
    nvAmpere3dStreamReset(&s);
    checkBool("disabled MRT blend emits compact 2 dwords (SET_BLEND=0)",
              nvC797EmitMrtBlendConfig(&s, 3u, &disabled) == NV_GSP_RM610_OK &&
              s.count == 2u && s.push[1] == 0u);

    // 6. Coupled color+alpha (separateAlpha==false) mirrors colorOp/factors into alpha slots automatically!
    const NVAmpereMrtBlendDesc610 coupled = {
        true, false,
        NV_C797_BLEND_D3D_OP_SUBTRACT, NV_C797_BLEND_D3D_FACTOR_ONE, NV_C797_BLEND_D3D_FACTOR_ONE,
        0u, 0u, 0u
    };
    nvAmpere3dStreamReset(&s);
    checkBool("separateAlpha==false mirrors colorOp/factors into alpha slots",
              nvC797EmitMrtBlendConfig(&s, 1u, &coupled) == NV_GSP_RM610_OK &&
              s.push[3] == 0u && s.push[7] == NV_C797_BLEND_D3D_OP_SUBTRACT &&
              s.push[8] == NV_C797_BLEND_D3D_FACTOR_ONE && s.push[9] == NV_C797_BLEND_D3D_FACTOR_ONE);

    // 7. MRT index >= 8 refused!
    checkBool("mrtIndex >= 8 refused cleanly",
              nvC797EmitMrtBlendConfig(&s, 8u, &stdAlpha) == NV_GSP_RM610_ERR_ARGUMENT);

    // 8. Invalid blend op (0 or 6) & factor holes (0, 12, 13, 20) refused!
    NVAmpereMrtBlendDesc610 badOp = stdAlpha; badOp.colorOp = 6u;
    NVAmpereMrtBlendDesc610 badF12 = stdAlpha; badF12.colorDstFactor = 12u;
    NVAmpereMrtBlendDesc610 badF13 = stdAlpha; badF13.alphaDstFactor = 13u;
    NVAmpereMrtBlendDesc610 badF20 = stdAlpha; badF20.colorSrcFactor = 20u;
    checkBool("invalid blend ops & factor holes (0, 12, 13, 20) refused",
              !nvC797D3dBlendOpValid(0u) && !nvC797D3dBlendFactorValid(0u) &&
              nvC797EmitMrtBlendConfig(&s, 0u, &badOp) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitMrtBlendConfig(&s, 0u, &badF12) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitMrtBlendConfig(&s, 0u, &badF13) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitMrtBlendConfig(&s, 0u, &badF20) == NV_GSP_RM610_ERR_ARGUMENT);

    // 9. All 17 valid D3D/Metal blend factors (1..11, 14..19) & all 5 ops (1..5) accepted!
    bool allValid = true;
    for (NVU32 op = 1u; op <= 5u; ++op) if (!nvC797D3dBlendOpValid(op)) allValid = false;
    for (NVU32 f = 1u; f <= 11u; ++f) if (!nvC797D3dBlendFactorValid(f)) allValid = false;
    for (NVU32 f = 14u; f <= 19u; ++f) if (!nvC797D3dBlendFactorValid(f)) allValid = false;
    checkBool("all 5 blend ops & all 17 portable D3D/Metal blend factors accepted", allValid);

    // 10. All 8 independent MRT slots (0..7) emit distinct method bases in one stream (80 dwords)!
    nvAmpere3dStreamReset(&s);
    bool all8 = true;
    for (NVU32 i = 0u; i < NV_C797_MAX_COLOR_TARGETS; ++i) {
        if (nvC797EmitMrtBlendConfig(&s, i, &stdAlpha) != NV_GSP_RM610_OK) all8 = false;
    }
    checkBool("all 8 independent MRT slots (0..7) emit 80 dwords with distinct headers",
              all8 && s.count == 80u && s.push[2] != s.push[12] && s.push[62] != s.push[72]);

    // 11. Primitive size (lineWidth=2.0f, pointSize=8.0f) + provoking LAST emits exact 6 dwords!
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitPrimitiveSizeAndProvoking encodes 2.0f/8.0f + PROVOKING_LAST (6 dwords)",
              nvC797EmitPrimitiveSizeAndProvoking(&s, 0x40000000u, 0x41000000u, NV_C797_PROVOKING_VERTEX_LAST) == NV_GSP_RM610_OK &&
              s.count == 6u && s.push[1] == 0x40000000u && s.push[3] == 0x41000000u && s.push[5] == 1u);

    // 12. Primitive size rejects 0.0f, negative, NaN, Inf, >1024.0f & bad provokingVertex (>1)!
    checkBool("primitive size refuses 0, negative, NaN, Inf, >1024.0f & provokingVertex > 1",
              nvC797EmitPrimitiveSizeAndProvoking(&s, 0u, NV_C797_PRIM_SIZE_ONE_F32_BITS, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPrimitiveSizeAndProvoking(&s, 0xbf800000u, NV_C797_PRIM_SIZE_ONE_F32_BITS, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPrimitiveSizeAndProvoking(&s, NV_C797_PRIM_SIZE_ONE_F32_BITS, 0x7fc00000u, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPrimitiveSizeAndProvoking(&s, NV_C797_PRIM_SIZE_ONE_F32_BITS, 0x7f800000u, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPrimitiveSizeAndProvoking(&s, 0x44802000u, NV_C797_PRIM_SIZE_ONE_F32_BITS, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPrimitiveSizeAndProvoking(&s, NV_C797_PRIM_SIZE_ONE_F32_BITS, NV_C797_PRIM_SIZE_ONE_F32_BITS, 2u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 13. Exact upper bound 1024.0f (0x44800000) accepted cleanly!
    nvAmpere3dStreamReset(&s);
    checkBool("exact 1024.0f max line/point size accepted cleanly",
              nvC797EmitPrimitiveSizeAndProvoking(&s, NV_C797_PRIM_SIZE_MAX_F32_BITS, NV_C797_PRIM_SIZE_MAX_F32_BITS, NV_C797_PROVOKING_VERTEX_FIRST) == NV_GSP_RM610_OK);

    // 14. Stream overflow returns ERR_SIZE cleanly across all 3 emitters!
    nvAmpere3dStreamReset(&s);
    s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 1u;
    checkBool("stream overflow returns ERR_SIZE cleanly across per-MRT blend & primitive emitters",
              nvC797EmitBlendPerTargetModeAndOpt(&s, true, false, 0u) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitMrtBlendConfig(&s, 0u, &disabled) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitMrtBlendConfig(&s, 0u, &stdAlpha) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitPrimitiveSizeAndProvoking(&s, NV_C797_PRIM_SIZE_ONE_F32_BITS, NV_C797_PRIM_SIZE_ONE_F32_BITS, 0u) == NV_GSP_RM610_ERR_SIZE);

    // 15. End-to-end fenced GR0 execution of mixed 4-MRT blend (enabled + dual-source + disabled) + primitive state!
    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x801u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    MrtBlendHwSim hw; const auto hIo = hw.io(); const auto hTm = hw.timing(); const auto hBd = MrtBlendHwSim::budget();
    nvAmpere3dStreamReset(&s);
    nvC797EmitBlendPerTargetModeAndOpt(&s, true, true, NV_C797_ITER_BLEND_OPT_SRC_RGBA_0000);
    nvC797EmitMrtBlendConfig(&s, 0u, &stdAlpha);
    nvC797EmitMrtBlendConfig(&s, 1u, &dualSrc);
    nvC797EmitMrtBlendConfig(&s, 2u, &disabled);
    nvC797EmitPrimitiveSizeAndProvoking(&s, NV_C797_PRIM_SIZE_ONE_F32_BITS, 0x40800000u, NV_C797_PROVOKING_VERTEX_FIRST);
    const NVU32 bodyCount = s.count; // 6 + 10 + 10 + 2 + 6 = 34
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("mixed per-MRT blend + dual-source + primitive state executes fenced on GR0 & retires fence 1",
              bodyCount == 34u &&
              nvAmpere3dSubmitStreamAndWait610(&ch3d, &st, &hIo, &hTm, &hBd, &s,
                                               0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == bodyCount + NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 16. All 4 iterated blend opt modes (0..3) accepted!
    bool allOpt = true;
    for (NVU32 m = 0u; m <= NV_C797_ITER_BLEND_OPT_SRC_RGBA_0001; ++m) {
        nvAmpere3dStreamReset(&s);
        if (nvC797EmitBlendPerTargetModeAndOpt(&s, true, false, m) != NV_GSP_RM610_OK) allOpt = false;
    }
    checkBool("all 4 iterated blend optimization modes (0..3) accepted", allOpt);

    // 17. Blend factor CONSTANT/BLEND_FACTOR (14/15) encodes cleanly!
    const NVAmpereMrtBlendDesc610 constBlend = {
        true, false,
        NV_C797_BLEND_D3D_OP_ADD, NV_C797_BLEND_D3D_FACTOR_BLEND_FACTOR, NV_C797_BLEND_D3D_FACTOR_INV_BLEND_FACTOR,
        0u, 0u, 0u
    };
    nvAmpere3dStreamReset(&s);
    checkBool("constant blend factors (14/15) encode accurately",
              nvC797EmitMrtBlendConfig(&s, 2u, &constBlend) == NV_GSP_RM610_OK &&
              s.push[5] == NV_C797_BLEND_D3D_FACTOR_BLEND_FACTOR &&
              s.push[6] == NV_C797_BLEND_D3D_FACTOR_INV_BLEND_FACTOR);

    // 18. Disabled per-target blend mode encodes 0 cleanly!
    nvAmpere3dStreamReset(&s);
    checkBool("perTargetEnable=false encodes 0 cleanly",
              nvC797EmitBlendPerTargetModeAndOpt(&s, false, false, NV_C797_ITER_BLEND_OPT_NEVER) == NV_GSP_RM610_OK &&
              s.push[1] == 0u && s.push[3] == 0u && s.push[5] == 0u);

    // 19. Null pointers refused cleanly across all 3 emitters!
    checkBool("null stream/desc pointers refused cleanly",
              nvC797EmitBlendPerTargetModeAndOpt(nullptr, true, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitMrtBlendConfig(nullptr, 0u, &stdAlpha) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitMrtBlendConfig(&s, 0u, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPrimitiveSizeAndProvoking(nullptr, NV_C797_PRIM_SIZE_ONE_F32_BITS, NV_C797_PRIM_SIZE_ONE_F32_BITS, 0u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Verified clc797.h method byte offsets pinned!
    checkBool("verified clc797.h per-MRT blend, blend-opt & primitive offsets pinned",
              NV_C797_SET_ITERATED_BLEND_OPT == 0x02f4u &&
              NV_C797_SET_BLEND_OPT_CONTROL == 0x0fdcu &&
              NV_C797_SET_BLEND_STATE_PER_TARGET == 0x12e4u &&
              NV_C797_SET_LINE_WIDTH_FLOAT == 0x13b0u &&
              NV_C797_SET_POINT_SIZE == 0x1518u &&
              NV_C797_SET_PROVOKING_VERTEX == 0x1684u &&
              NV_C797_SET_BLEND_PER_TARGET_BASE == 0x1e00u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
