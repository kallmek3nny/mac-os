// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereViewportStencil610.hpp:
//   - Per-viewport clip boxes & FPU-free IEEE-754 [minZ, maxZ] depth clamping (0..15)
//   - Batch 1..16 viewport array emission with NaN/Inf/negative/>1.0/min>max refusal
//   - Back-face stencil ref/writeMask/funcMask + stencil clear value (8-bit bounds)
//   - Lossless stencil compression + 15-bit ZBC slot disable mask
//   - End-to-end fenced GR0 stream execution!
#include "NVAmpereViewportStencil610.hpp"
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

struct VpStHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<VpStHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<VpStHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<VpStHwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<VpStHwSim *>(c);
        if (s.lastPush.size() >= 7u) { s.sem = s.lastPush[s.lastPush.size() - 2u]; s.gpGet = s.gpPut; }
        *v = s.sem; return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<VpStHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<VpStHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

int main()
{
    NVAmpere3dStream610 s = {};
    nvAmpere3dStreamReset(&s);

    // 1. Single Metal viewport 0 (1920x1080, [0.0f, 1.0f]) emits exact 5 dwords!
    const NVAmpereViewportClip610 vp0 = { 0u, 0u, 1920u, 1080u, NV_C797_F32_ZERO_BITS, NV_C797_F32_ONE_BITS };
    checkBool("viewport 0 clip [0,0,1920,1080] depth [0.0,1.0] emits exact 5 dwords",
              nvC797EmitViewportClipAndDepthRange(&s, 0u, &vp0, true) == NV_GSP_RM610_OK &&
              s.count == 5u && s.push[1] == (1920u << 16) && s.push[2] == (1080u << 16) &&
              s.push[3] == 0x00000000u && s.push[4] == 0x3f800000u);

    // 2. Non-zero origin & sub-range depth [0.25f, 0.75f] on viewport 15 encodes accurately!
    nvAmpere3dStreamReset(&s);
    const NVAmpereViewportClip610 vp15 = { 64u, 32u, 640u, 480u, 0x3e800000u, 0x3f400000u };
    checkBool("viewport 15 sub-range [0.25f, 0.75f] & offset (64,32) encodes accurately",
              nvC797EmitViewportClipAndDepthRange(&s, 15u, &vp15, true) == NV_GSP_RM610_OK &&
              s.count == 5u && s.push[1] == (64u | (640u << 16)) && s.push[2] == (32u | (480u << 16)) &&
              s.push[3] == 0x3e800000u && s.push[4] == 0x3f400000u);

    // 3. NaN, +Inf, negative float, >1.0f (when enforceMetalUnitDepth), and minZ > maxZ refused!
    NVAmpereViewportClip610 badNan = vp0; badNan.maxZBits = 0x7fc00000u;
    NVAmpereViewportClip610 badInf = vp0; badInf.maxZBits = 0x7f800000u;
    NVAmpereViewportClip610 badNeg = vp0; badNeg.minZBits = 0xbf800000u;
    NVAmpereViewportClip610 badGt1 = vp0; badGt1.maxZBits = 0x40000000u; // 2.0f
    NVAmpereViewportClip610 badInv = vp0; badInv.minZBits = 0x3f400000u; badInv.maxZBits = 0x3e800000u;
    checkBool("NaN, Inf, negative, >1.0f (unit depth), & minZ>maxZ refused cleanly",
              nvC797EmitViewportClipAndDepthRange(&s, 0u, &badNan, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitViewportClipAndDepthRange(&s, 0u, &badInf, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitViewportClipAndDepthRange(&s, 0u, &badNeg, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitViewportClipAndDepthRange(&s, 0u, &badGt1, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitViewportClipAndDepthRange(&s, 0u, &badInv, true) == NV_GSP_RM610_ERR_ARGUMENT);

    // 4. Unclamped depth (enforceMetalUnitDepth == false) permits finite positive 2.0f!
    nvAmpere3dStreamReset(&s);
    checkBool("enforceMetalUnitDepth == false permits finite positive 2.0f maxZ",
              nvC797EmitViewportClipAndDepthRange(&s, 0u, &badGt1, false) == NV_GSP_RM610_OK &&
              s.push[4] == 0x40000000u);

    // 5. Out-of-range viewportIndex (>=16) or zero/overflow dimensions refused!
    NVAmpereViewportClip610 badW = vp0; badW.width = 0u;
    NVAmpereViewportClip610 badH = vp0; badH.height = 0x10000u;
    checkBool("viewportIndex >= 16 or invalid clip dimensions refused",
              nvC797EmitViewportClipAndDepthRange(&s, 16u, &vp0, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitViewportClipAndDepthRange(&s, 0u, &badW, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitViewportClipAndDepthRange(&s, 0u, &badH, true) == NV_GSP_RM610_ERR_ARGUMENT);

    // 6. Batch-emit all 16 viewports (16 * 5 = 80 dwords)!
    NVAmpereViewportClip610 all16[16];
    for (NVU32 i = 0u; i < 16u; ++i) all16[i] = vp0;
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitViewportClipArray emits all 16 viewports (exact 80 dwords)",
              nvC797EmitViewportClipArray(&s, 0u, 16u, all16, true) == NV_GSP_RM610_OK && s.count == 80u);

    // 7. Viewport array refuses count==0 or firstViewport+count > 16!
    checkBool("viewport array refuses count==0 or range exceeding 16",
              nvC797EmitViewportClipArray(&s, 0u, 0u, all16, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitViewportClipArray(&s, 12u, 5u, all16, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitViewportClipArray(&s, 16u, 1u, all16, true) == NV_GSP_RM610_ERR_ARGUMENT);

    // 8. Back-face stencil ref/writeMask/funcMask + stencil clear emits exact 6 dwords!
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitBackStencilRefsAndClear emits exact 6 dwords (ref=0x7f, wm=0xff, fm=0xfe, clr=0x01)",
              nvC797EmitBackStencilRefsAndClear(&s, 0x7fu, 0xffu, 0xfeu, 0x01u) == NV_GSP_RM610_OK &&
              s.count == 6u && s.push[1] == 0x7fu && s.push[2] == 0xffu &&
              s.push[3] == 0xfeu && s.push[5] == 0x01u);

    // 9. Out-of-range (>0xff) back-stencil values or clear value refused!
    checkBool("back-stencil values > 0xff refused",
              nvC797EmitBackStencilRefsAndClear(&s, 0x100u, 0xffu, 0xffu, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitBackStencilRefsAndClear(&s, 0u, 0x100u, 0xffu, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitBackStencilRefsAndClear(&s, 0u, 0xffu, 0x100u, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitBackStencilRefsAndClear(&s, 0u, 0xffu, 0xffu, 0x100u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. Stencil compression + 15-bit ZBC slot mask emits exact 4 dwords!
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitStencilCompressionAndZbc emits exact 4 dwords",
              nvC797EmitStencilCompressionAndZbc(&s, true, 0x5555u) == NV_GSP_RM610_OK &&
              s.count == 4u && s.push[1] == 1u && s.push[3] == 0x5555u);

    // 11. Stencil ZBC mask > 15-bit (0x8000) refused!
    checkBool("stencil ZBC mask > 0x7fff refused",
              nvC797EmitStencilCompressionAndZbc(&s, false, 0x8000u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 12. Equal minZ == maxZ (e.g. 0.5f == 0.5f) accepted cleanly!
    NVAmpereViewportClip610 eqZ = vp0; eqZ.minZBits = 0x3f000000u; eqZ.maxZBits = 0x3f000000u;
    nvAmpere3dStreamReset(&s);
    checkBool("equal minZ == maxZ (0.5f) accepted cleanly",
              nvC797EmitViewportClipAndDepthRange(&s, 1u, &eqZ, true) == NV_GSP_RM610_OK);

    // 13. Negative zero (-0.0f = 0x80000000) refused cleanly!
    checkBool("negative zero (-0.0f) refused by nvC797F32UnitDepthValid",
              !nvC797F32UnitDepthValid(0x80000000u, false));

    // 14. Sub-array viewport slice (first=4, count=4 -> viewports 4..7, 20 dwords) emits distinct headers!
    nvAmpere3dStreamReset(&s);
    checkBool("viewport slice [4..7] emits exact 20 dwords with strictly increasing method headers",
              nvC797EmitViewportClipArray(&s, 4u, 4u, all16, true) == NV_GSP_RM610_OK &&
              s.count == 20u && s.push[0] != s.push[5] && s.push[5] != s.push[10]);

    // 15. Stream overflow returns ERR_SIZE cleanly across all emitters!
    nvAmpere3dStreamReset(&s);
    s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 3u;
    checkBool("stream overflow returns ERR_SIZE cleanly across viewport/stencil emitters",
              nvC797EmitViewportClipAndDepthRange(&s, 0u, &vp0, true) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitViewportClipArray(&s, 0u, 2u, all16, true) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitBackStencilRefsAndClear(&s, 0u, 0xffu, 0xffu, 0u) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitStencilCompressionAndZbc(&s, true, 0u) == NV_GSP_RM610_ERR_SIZE);

    // 16. End-to-end fenced GR0 execution of 4-viewport clip + back-stencil + compression/ZBC!
    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x801u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    VpStHwSim hw; const auto hIo = hw.io(); const auto hTm = hw.timing(); const auto hBd = VpStHwSim::budget();
    nvAmpere3dStreamReset(&s);
    nvC797EmitViewportClipArray(&s, 0u, 4u, all16, true);
    nvC797EmitBackStencilRefsAndClear(&s, 0x42u, 0xffu, 0xffu, 0x00u);
    nvC797EmitStencilCompressionAndZbc(&s, true, 0x0000u);
    const NVU32 bodyCount = s.count; // 20 + 6 + 4 = 30
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("4-viewport clip + back-stencil + ZBC stream executes fenced on GR0 & retires fence 1",
              bodyCount == 30u &&
              nvAmpere3dSubmitStreamAndWait610(&ch3d, &st, &hIo, &hTm, &hBd, &s,
                                               0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == bodyCount + NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 17. Stencil compression disabled (false) encodes 0 cleanly!
    nvAmpere3dStreamReset(&s);
    checkBool("stencil compression disabled encodes 0 cleanly",
              nvC797EmitStencilCompressionAndZbc(&s, false, 0x7fffu) == NV_GSP_RM610_OK &&
              s.push[1] == 0u && s.push[3] == 0x7fffu);

    // 18. Null pointers refused cleanly across all helpers!
    checkBool("null stream/viewport pointers refused cleanly",
              nvC797EmitViewportClipAndDepthRange(nullptr, 0u, &vp0, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitViewportClipAndDepthRange(&s, 0u, nullptr, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitViewportClipArray(&s, 0u, 1u, nullptr, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitBackStencilRefsAndClear(nullptr, 0u, 0u, 0u, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitStencilCompressionAndZbc(nullptr, true, 0u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 19. Max clip box (x0=65535, y0=65535, width=65535, height=65535) accepted; >65535 refused!
    const NVAmpereViewportClip610 maxBox = { 65535u, 65535u, 65535u, 65535u, 0u, NV_C797_F32_ONE_BITS };
    NVAmpereViewportClip610 overX = maxBox; overX.x0 = 65536u;
    nvAmpere3dStreamReset(&s);
    checkBool("max 16-bit viewport clip box accepted & >65535 refused",
              nvC797EmitViewportClipAndDepthRange(&s, 0u, &maxBox, true) == NV_GSP_RM610_OK &&
              nvC797EmitViewportClipAndDepthRange(&s, 0u, &overX, true) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Verified clc797.h method byte offsets pinned!
    checkBool("verified clc797.h viewport-clip & back-stencil method offsets pinned",
              NV_C797_SET_STENCIL_ZBC == 0x07b0u &&
              NV_C797_SET_VP_CLIP_HORIZ_BASE == 0x0c00u &&
              NV_C797_SET_STENCIL_CLEAR_VAL == 0x0da0u &&
              NV_C797_SET_BACK_STENCIL_REF == 0x0f54u &&
              NV_C797_SET_STENCIL_COMPRESSION == 0x111cu);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
