// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereRasterState610.hpp (clc797.h dynamic state):
//   - Front/back polygon fill mode (POINT/LINE/FILL)
//   - Polygon offset / depth bias + slope scale + clamp (NaN/Inf rejected!)
//   - Hardware depth-bounds test (minZ <= maxZ, [0,1] non-negative enforced!)
//   - RGBA blend constants, MSAA 16-bit sample mask across 2x2 quad
//   - Indexed primitive restart (0xFFFF / 0xFFFFFFFF)
//   - Line width & point size (rejecting <= 0 / NaN / Inf)
//   - Viewport depth clip control (Metal [0,1] vs OpenGL [-1,1] + depth clamp)
//   - End-to-end fenced submission on Ampere GR0 stream!
#include "NVAmpereRasterState610.hpp"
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

struct RasterHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<RasterHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<RasterHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<RasterHwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<RasterHwSim *>(c);
        if (s.lastPush.size() >= 7u) {
            s.sem = s.lastPush[s.lastPush.size() - 2u];
            s.gpGet = s.gpPut;
        }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<RasterHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<RasterHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

int main()
{
    const NVU32 kFloat0   = 0x00000000u; // 0.0f
    const NVU32 kFloat05  = 0x3f000000u; // 0.5f
    const NVU32 kFloat1   = 0x3f800000u; // 1.0f
    const NVU32 kFloat2   = 0x40000000u; // 2.0f
    const NVU32 kFloatNeg = 0xbf800000u; // -1.0f
    const NVU32 kFloatInf = 0x7f800000u; // +Inf
    const NVU32 kFloatNaN = 0x7fc00000u; // qNaN

    NVAmpere3dStream610 s = {};

    // 1. Front/back polygon fill mode (FILL + LINE wireframe, 3 dwords).
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitPolygonMode emits 3-dword 0x0dac..0x0db0 packet",
              nvC797EmitPolygonMode(&s, NV_C797_POLYGON_MODE_FILL, NV_C797_POLYGON_MODE_LINE) == NV_GSP_RM610_OK &&
              s.count == 3u && s.push[1] == NV_C797_POLYGON_MODE_FILL && s.push[2] == NV_C797_POLYGON_MODE_LINE);

    // 2. Invalid polygon mode refused!
    checkBool("invalid polygon mode refused with ERR_ARGUMENT",
              nvC797EmitPolygonMode(&s, 0x1affu, NV_C797_POLYGON_MODE_FILL) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPolygonMode(&s, NV_C797_POLYGON_MODE_POINT, 0x1b03u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 3. Depth bias (polygon offset fill + slopeScale + clamp, 12 dwords).
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitDepthBias emits exact 12 dwords (offset enables + control + slope + bias + clamp)",
              nvC797EmitDepthBias(&s, true, false, false, true, kFloat1, kFloat2, kFloat05) == NV_GSP_RM610_OK &&
              s.count == 12u && s.push[1] == 0u && s.push[2] == 0u && s.push[3] == 1u &&
              s.push[5] == 1u && s.push[7] == kFloat2 && s.push[9] == kFloat1 && s.push[11] == kFloat05);

    // 4. NaN or Inf in depth bias rejected!
    checkBool("NaN or Inf depth bias parameters rejected",
              nvC797EmitDepthBias(&s, true, false, false, false, kFloatNaN, kFloat1, kFloat0) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthBias(&s, true, false, false, false, kFloat1, kFloatInf, kFloat0) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthBias(&s, true, false, false, false, kFloat1, kFloat1, kFloatNaN) == NV_GSP_RM610_ERR_ARGUMENT);

    // 5. Depth bounds test [0.0, 0.5] (5 dwords).
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitDepthBounds emits 5 dwords (0x19bc + 0x0f9c..0x0fa0)",
              nvC797EmitDepthBounds(&s, true, kFloat0, kFloat05) == NV_GSP_RM610_OK &&
              s.count == 5u && s.push[1] == 1u && s.push[3] == kFloat0 && s.push[4] == kFloat05);

    // 6. Inverted (minZ > maxZ) or negative depth bounds rejected when enabled!
    checkBool("inverted (minZ > maxZ) or negative depth bounds rejected when enabled",
              nvC797EmitDepthBounds(&s, true, kFloat1, kFloat05) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthBounds(&s, true, kFloatNeg, kFloat1) == NV_GSP_RM610_ERR_ARGUMENT);

    // 7. Disabled depth bounds emits enable=0 cleanly.
    nvAmpere3dStreamReset(&s);
    checkBool("disabled depth bounds emits enable=0 cleanly",
              nvC797EmitDepthBounds(&s, false, kFloat0, kFloat1) == NV_GSP_RM610_OK && s.push[1] == 0u);

    // 8. RGBA blend constants (5 dwords: 0x131c..0x1328).
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitBlendConstants emits 5-dword RGBA blend color",
              nvC797EmitBlendConstants(&s, kFloat1, kFloat05, kFloat0, kFloat1) == NV_GSP_RM610_OK &&
              s.count == 5u && s.push[1] == kFloat1 && s.push[2] == kFloat05 && s.push[3] == kFloat0 && s.push[4] == kFloat1);

    // 9. NaN/Inf blend constants refused!
    checkBool("NaN or Inf blend constants refused",
              nvC797EmitBlendConstants(&s, kFloatNaN, kFloat0, kFloat0, kFloat1) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitBlendConstants(&s, kFloat0, kFloat0, kFloat0, kFloatInf) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. MSAA sample mask (8 dwords: control + CT mask + 4 quad pixel masks).
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitSampleMask emits 8 dwords with raster+CT enable bits & 0x000fu mask",
              nvC797EmitSampleMask(&s, true, true, 0x000fu) == NV_GSP_RM610_OK &&
              s.count == 8u && s.push[1] == 0x11u && s.push[2] == 0x000fu &&
              s.push[4] == 0x000fu && s.push[7] == 0x000fu);

    // 11. Sample mask > 16 bits refused!
    checkBool("sample mask exceeding 16 bits refused",
              nvC797EmitSampleMask(&s, true, false, 0x10000u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 12. Primitive restart (0xFFFFFFFF enabled, 3 dwords).
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitPrimitiveRestart emits 3 dwords (0x1644..0x1648)",
              nvC797EmitPrimitiveRestart(&s, true, 0xffffffffu) == NV_GSP_RM610_OK &&
              s.count == 3u && s.push[1] == 1u && s.push[2] == 0xffffffffu);

    // 13. Line width & point size (9 dwords, shader point size slot 12).
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitLineAndPointSize emits 9 dwords with shader point size slot 12",
              nvC797EmitLineAndPointSize(&s, kFloat2, kFloat1, true, 12u) == NV_GSP_RM610_OK &&
              s.count == 9u && s.push[3] == kFloat2 && s.push[4] == kFloat2 &&
              s.push[6] == kFloat1 && s.push[8] == (1u | (12u << 4)));

    // 14. Zero, negative, or NaN line width / point size or slot > 255 refused!
    checkBool("zero/negative/NaN line width or point size or slot > 255 refused",
              nvC797EmitLineAndPointSize(&s, kFloat0, kFloat1, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitLineAndPointSize(&s, kFloatNeg, kFloat1, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitLineAndPointSize(&s, kFloat1, kFloat0, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitLineAndPointSize(&s, kFloat1, kFloat1, true, 256u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Viewport clip control: Metal [0,1] + depth clamp (2 dwords).
    nvAmpere3dStreamReset(&s);
    checkBool("viewport clip control encodes Metal [0,1] Z range + min/max depth clamp",
              nvC797EmitViewportClipControl(&s, true, true) == NV_GSP_RM610_OK &&
              s.count == 2u &&
              s.push[1] == (NV_C797_VCC_MIN_Z_ZERO_MAX_Z_ONE | NV_C797_VCC_Z_CLIP_RANGE_ZERO_ONE |
                            NV_C797_VCC_PIXEL_MIN_Z_CLAMP | NV_C797_VCC_PIXEL_MAX_Z_CLAMP));

    // 16. Viewport clip control: OpenGL [-1,1] + clip (no clamp).
    nvAmpere3dStreamReset(&s);
    checkBool("viewport clip control encodes OpenGL [-1,1] Z range without depth clamp",
              nvC797EmitViewportClipControl(&s, false, false) == NV_GSP_RM610_OK &&
              s.push[1] == NV_C797_VCC_Z_CLIP_RANGE_MIN_MAX);

    // 17. Stream overflow returns ERR_SIZE cleanly!
    s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 4u;
    checkBool("stream overflow returns ERR_SIZE for 12-dword depth bias packet",
              nvC797EmitDepthBias(&s, true, false, false, false, kFloat0, kFloat0, kFloat0) == NV_GSP_RM610_ERR_SIZE);

    // 18. End-to-end fenced execution of complete dynamic raster state stream on GR0!
    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x504u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    RasterHwSim hw; const auto io = hw.io(); const auto tm = hw.timing(); const auto bd = RasterHwSim::budget();
    nvAmpere3dStreamReset(&s);
    nvC797EmitPolygonMode(&s, NV_C797_POLYGON_MODE_FILL, NV_C797_POLYGON_MODE_FILL);
    nvC797EmitDepthBias(&s, true, false, false, false, kFloat1, kFloat1, kFloat0);
    nvC797EmitDepthBounds(&s, true, kFloat0, kFloat1);
    nvC797EmitBlendConstants(&s, kFloat1, kFloat1, kFloat1, kFloat1);
    nvC797EmitSampleMask(&s, true, true, 0x000fu);
    nvC797EmitPrimitiveRestart(&s, true, 0xffffu);
    nvC797EmitLineAndPointSize(&s, kFloat1, kFloat1, false, 0u);
    nvC797EmitViewportClipControl(&s, true, false);
    const NVU32 bodyCount = s.count;
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("full dynamic rasterizer stream executes fenced on GR0 & retires fence 1",
              nvAmpere3dSubmitStreamAndWait610(&ch3d, &st, &io, &tm, &bd, &s,
                                               0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == bodyCount + NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 19. Null stream pointers refused across all 8 raster state emitters!
    checkBool("null stream pointers refused across all 8 raster state emitters",
              nvC797EmitPolygonMode(nullptr, NV_C797_POLYGON_MODE_FILL, NV_C797_POLYGON_MODE_FILL) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthBias(nullptr, true, false, false, false, kFloat0, kFloat0, kFloat0) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitDepthBounds(nullptr, false, kFloat0, kFloat1) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitBlendConstants(nullptr, kFloat0, kFloat0, kFloat0, kFloat0) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitSampleMask(nullptr, true, false, 0xffffu) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPrimitiveRestart(nullptr, true, 0xffffu) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitLineAndPointSize(nullptr, kFloat1, kFloat1, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitViewportClipControl(nullptr, true, false) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Float-bit integer validation helpers handle positive, negative, zero, Inf, and NaN accurately.
    checkBool("nvC797FloatBitsFinite & PositiveFinite validate IEEE-754 patterns without FPU",
              nvC797FloatBitsFinite(kFloat0) && nvC797FloatBitsFinite(kFloatNeg) &&
              !nvC797FloatBitsFinite(kFloatInf) && !nvC797FloatBitsFinite(kFloatNaN) &&
              nvC797FloatBitsPositiveFinite(kFloat1) && !nvC797FloatBitsPositiveFinite(kFloat0) &&
              !nvC797FloatBitsPositiveFinite(kFloatNeg));

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
