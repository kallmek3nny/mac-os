// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereInstancedMsaaCond610.hpp:
//   - Predicated / conditional rendering (SET_RENDER_ENABLE_A/B/C, CONTROL, OVERRIDE)
//   - Per-stream instancing & frequency divisor + global baseVertex / baseInstance
//   - Compact instanced vertex-array & U8/U16/U32 indexed draws (FIRST + NON_INC SUBSEQUENT)
//   - MSAA 1x/2x/4x/8x/16x raster & programmable 4-bit sample positions packing
//   - Shader exception control & full fenced GR0 stream execution!
#include "NVAmpereInstancedMsaaCond610.hpp"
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

struct InstMsaaHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<InstMsaaHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<InstMsaaHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<InstMsaaHwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<InstMsaaHwSim *>(c);
        if (s.lastPush.size() >= 7u) { s.sem = s.lastPush[s.lastPush.size() - 2u]; s.gpGet = s.gpPut; }
        *v = s.sem; return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<InstMsaaHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<InstMsaaHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

int main()
{
    NVAmpere3dStream610 s = {};
    nvAmpere3dStreamReset(&s);

    // 1. Conditional rendering with 16B-aligned 40-bit predicate VA emits exact 8 dwords!
    checkBool("nvC797EmitRenderEnablePredicate encodes CONDITIONAL + 40-bit VA + CB-cond + override",
              nvC797EmitRenderEnablePredicate(&s, NV_C797_RENDER_ENABLE_CONDITIONAL, 0x001600001010ull,
                                              true, NV_C797_RENDER_OVERRIDE_USE_ENABLE) == NV_GSP_RM610_OK &&
              s.count == 8u && s.push[1] == 0x16u && s.push[2] == 0x1010u &&
              s.push[3] == NV_C797_RENDER_ENABLE_CONDITIONAL && s.push[5] == 1u && s.push[7] == 0u);

    // 2. Unconditional TRUE clears predicate VA to 0 without requiring a valid address!
    nvAmpere3dStreamReset(&s);
    checkBool("unconditional TRUE mode zeros predicate VA cleanly",
              nvC797EmitRenderEnablePredicate(&s, NV_C797_RENDER_ENABLE_TRUE, 0ull, false,
                                              NV_C797_RENDER_OVERRIDE_ALWAYS) == NV_GSP_RM610_OK &&
              s.push[1] == 0u && s.push[2] == 0u && s.push[3] == 1u && s.push[7] == 1u);

    // 3. Conditional mode refuses unaligned (<16B), zero, or >40-bit predicate VA, or bad mode/override!
    checkBool("conditional render refuses misaligned/zero/>40-bit VA or invalid mode/override",
              nvC797EmitRenderEnablePredicate(&s, NV_C797_RENDER_ENABLE_CONDITIONAL, 0ull, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitRenderEnablePredicate(&s, NV_C797_RENDER_ENABLE_IF_EQUAL, 0x001600001008ull, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitRenderEnablePredicate(&s, NV_C797_RENDER_ENABLE_IF_NOT_EQUAL, (1ull << 40), false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitRenderEnablePredicate(&s, 5u, 0ull, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitRenderEnablePredicate(&s, 1u, 0ull, false, 3u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 4. Vertex stream instancing enable (stream 1, divisor 2) & disable (stream 0) emit exact 4 dwords!
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitVertexStreamInstance configures instanced stream 1 (div=2) & non-instanced stream 0",
              nvC797EmitVertexStreamInstance(&s, 1u, true, 2u) == NV_GSP_RM610_OK &&
              nvC797EmitVertexStreamInstance(&s, 0u, false, 99u) == NV_GSP_RM610_OK &&
              s.count == 8u && s.push[1] == 1u && s.push[3] == 2u && s.push[5] == 0u && s.push[7] == 0u);

    // 5. Stream >= 16 or instanced with frequencyDivisor == 0 refused!
    checkBool("streamIndex >= 16 or instanced divisor == 0 refused",
              nvC797EmitVertexStreamInstance(&s, 16u, true, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitVertexStreamInstance(&s, 0u, true, 0u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 6. Global baseVertex & baseInstance emit exact 3 dwords!
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitGlobalBaseVertexInstance emits exact 3 dwords (baseV=128, baseI=16)",
              nvC797EmitGlobalBaseVertexInstance(&s, 128u, 16u) == NV_GSP_RM610_OK &&
              s.count == 3u && s.push[1] == 128u && s.push[2] == 16u);

    // 7. Instanced vertex-array draw (4 instances, 36 verts, TRIANGLES=4) emits FIRST + NON_INC 3x SUBSEQUENT (6 dwords)!
    nvAmpere3dStreamReset(&s);
    const NVU32 expVaWord = 10u | (36u << 16) | (4u << 28);
    checkBool("4-instance vertex-array draw emits FIRST + 3x SUBSEQUENT (exact 6 dwords)",
              nvC797EmitInstancedVertexArrayDraw(&s, 10u, 36u, 4u, 4u) == NV_GSP_RM610_OK &&
              s.count == 6u && s.push[1] == expVaWord && s.push[3] == expVaWord && s.push[5] == expVaWord);

    // 8. Single-instance vertex-array draw omits SUBSEQUENT (exact 2 dwords)!
    nvAmpere3dStreamReset(&s);
    checkBool("1-instance vertex-array draw omits SUBSEQUENT (exact 2 dwords)",
              nvC797EmitInstancedVertexArrayDraw(&s, 0u, 3u, 4u, 1u) == NV_GSP_RM610_OK && s.count == 2u);

    // 9. Instanced indexed draws for U8 / U16 / U32 select distinct hardware methods!
    nvAmpere3dStreamReset(&s);
    const bool ib8Ok  = nvC797EmitInstancedIndexBufferDraw(&s, NV_C797_IDX_FMT_U8,  0u, 6u, 4u, 2u) == NV_GSP_RM610_OK;
    const NVU32 h8 = s.push[0];
    nvAmpere3dStreamReset(&s);
    const bool ib16Ok = nvC797EmitInstancedIndexBufferDraw(&s, NV_C797_IDX_FMT_U16, 0u, 6u, 4u, 2u) == NV_GSP_RM610_OK;
    const NVU32 h16 = s.push[0];
    nvAmpere3dStreamReset(&s);
    const bool ib32Ok = nvC797EmitInstancedIndexBufferDraw(&s, NV_C797_IDX_FMT_U32, 0u, 6u, 4u, 3u) == NV_GSP_RM610_OK;
    const NVU32 h32 = s.push[0];
    checkBool("U8 / U16 / U32 instanced indexed draws emit distinct method headers & exact counts",
              ib8Ok && ib16Ok && ib32Ok && h8 != h16 && h16 != h32 && s.count == 5u);

    // 10. Invalid draw bounds (count==0, count>0xfff, start>0xffff, topo>0xe, inst==0 or >64, fmt>2) refused!
    checkBool("invalid draw count/start/topology/instanceCount/indexFmt refused",
              nvC797EmitInstancedVertexArrayDraw(&s, 0u, 0u, 4u, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitInstancedVertexArrayDraw(&s, 0u, 0x1000u, 4u, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitInstancedVertexArrayDraw(&s, 0x10000u, 3u, 4u, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitInstancedVertexArrayDraw(&s, 0u, 3u, 0x0fu, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitInstancedVertexArrayDraw(&s, 0u, 3u, 4u, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitInstancedVertexArrayDraw(&s, 0u, 3u, 4u, 65u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitInstancedIndexBufferDraw(&s, 3u, 0u, 3u, 4u, 1u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 11. Programmable 4x MSAA (2X2) packs 16 4-bit (x,y) sample coordinates into exact 9 dwords!
    NVAmpereSamplePos610 pos[16] = {};
    for (NVU32 i = 0u; i < 16u; ++i) { pos[i].x4 = i; pos[i].y4 = 15u - i; }
    nvAmpere3dStreamReset(&s);
    const NVU32 expW0 = (0u) | (15u << 4) | (1u << 8) | (14u << 12) | (2u << 16) | (13u << 20) | (3u << 24) | (12u << 28);
    checkBool("nvC797EmitMsaaRasterAndSamplePositions packs 4x MSAA + 16 sample coords into 9 dwords",
              nvC797EmitMsaaRasterAndSamplePositions(&s, NV_C797_MSAA_2X2, pos) == NV_GSP_RM610_OK &&
              s.count == 9u && s.push[1] == NV_C797_MSAA_2X2 && s.push[3] == NV_C797_MSAA_2X2 &&
              s.push[5] == expW0);

    // 12. All 5 valid MSAA modes (1X1, 2X2, 4X2_D3D, 2X1_D3D, 4X4) accepted; invalid mode (1/3/7) refused!
    checkBool("valid MSAA modes accepted; unsupported modes (1, 3, 7) refused",
              nvC797MsaaModeValid(NV_C797_MSAA_1X1) && nvC797MsaaModeValid(NV_C797_MSAA_2X2) &&
              nvC797MsaaModeValid(NV_C797_MSAA_4X2_D3D) && nvC797MsaaModeValid(NV_C797_MSAA_2X1_D3D) &&
              nvC797MsaaModeValid(NV_C797_MSAA_4X4) &&
              !nvC797MsaaModeValid(1u) && !nvC797MsaaModeValid(3u) && !nvC797MsaaModeValid(7u));

    // 13. Out-of-range sample position (>15) refused!
    pos[7].x4 = 16u;
    const bool badPx = nvC797EmitMsaaRasterAndSamplePositions(&s, NV_C797_MSAA_2X2, pos) == NV_GSP_RM610_ERR_ARGUMENT;
    pos[7].x4 = 7u; pos[15].y4 = 16u;
    const bool badPy = nvC797EmitMsaaRasterAndSamplePositions(&s, NV_C797_MSAA_2X2, pos) == NV_GSP_RM610_ERR_ARGUMENT;
    pos[15].y4 = 0u;
    checkBool("sample coordinate > 15 refused cleanly", badPx && badPy);

    // 14. Shader exceptions enable/disable emits exact 2 dwords!
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitShaderExceptionsEnable encodes true/false cleanly",
              nvC797EmitShaderExceptionsEnable(&s, true) == NV_GSP_RM610_OK &&
              nvC797EmitShaderExceptionsEnable(&s, false) == NV_GSP_RM610_OK &&
              s.count == 4u && s.push[1] == 1u && s.push[3] == 0u);

    // 15. Stream overflow returns ERR_SIZE cleanly across all emitters!
    nvAmpere3dStreamReset(&s);
    s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 1u;
    checkBool("stream overflow returns ERR_SIZE across Cond/Inst/MSAA/Exceptions emitters",
              nvC797EmitRenderEnablePredicate(&s, 1u, 0ull, false, 0u) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitVertexStreamInstance(&s, 0u, true, 1u) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitGlobalBaseVertexInstance(&s, 0u, 0u) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitInstancedVertexArrayDraw(&s, 0u, 3u, 4u, 2u) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitInstancedIndexBufferDraw(&s, NV_C797_IDX_FMT_U16, 0u, 3u, 4u, 2u) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitMsaaRasterAndSamplePositions(&s, NV_C797_MSAA_1X1, pos) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitShaderExceptionsEnable(&s, true) == NV_GSP_RM610_ERR_SIZE);

    // 16. Max 64-instance draw emits exact 2 + 1 + 63 = 66 dwords!
    nvAmpere3dStreamReset(&s);
    checkBool("max 64-instance draw emits exact 66 dwords",
              nvC797EmitInstancedIndexBufferDraw(&s, NV_C797_IDX_FMT_U32, 0u, 36u, 4u, 64u) == NV_GSP_RM610_OK &&
              s.count == 66u);

    // 17. End-to-end fenced GR0 stream: predicate + 4x MSAA + instanced stream + baseVertex + 8-instance draw!
    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x801u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    InstMsaaHwSim hw; const auto hIo = hw.io(); const auto hTm = hw.timing(); const auto hBd = InstMsaaHwSim::budget();
    nvAmpere3dStreamReset(&s);
    nvC797EmitShaderExceptionsEnable(&s, true);
    nvC797EmitRenderEnablePredicate(&s, NV_C797_RENDER_ENABLE_CONDITIONAL, 0x001600001010ull, false, 0u);
    nvC797EmitMsaaRasterAndSamplePositions(&s, NV_C797_MSAA_2X2, pos);
    nvC797EmitVertexStreamInstance(&s, 1u, true, 1u);
    nvC797EmitGlobalBaseVertexInstance(&s, 64u, 0u);
    nvC797EmitInstancedIndexBufferDraw(&s, NV_C797_IDX_FMT_U16, 0u, 36u, 4u, 8u);
    const NVU32 bodyCount = s.count;
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("predicated 4x MSAA 8-instance indexed draw executes fenced on GR0 & retires fence 1",
              nvAmpere3dSubmitStreamAndWait610(&ch3d, &st, &hIo, &hTm, &hBd, &s,
                                               0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == bodyCount + NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 18. All 16 vertex stream slots (0..15) configure instancing cleanly!
    nvAmpere3dStreamReset(&s);
    bool all16 = true;
    for (NVU32 i = 0u; i < 16u; ++i) {
        if (nvC797EmitVertexStreamInstance(&s, i, true, i + 1u) != NV_GSP_RM610_OK) all16 = false;
    }
    checkBool("all 16 vertex streams (0..15) configure instancing cleanly", all16 && s.count == 64u);

    // 19. Null pointers refused cleanly across all helpers!
    checkBool("null stream/positions pointers refused cleanly",
              nvC797EmitRenderEnablePredicate(nullptr, 1u, 0ull, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitVertexStreamInstance(nullptr, 0u, true, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitGlobalBaseVertexInstance(nullptr, 0u, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitInstancedVertexArrayDraw(nullptr, 0u, 3u, 4u, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitInstancedIndexBufferDraw(nullptr, 0u, 0u, 3u, 4u, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitMsaaRasterAndSamplePositions(&s, NV_C797_MSAA_1X1, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitShaderExceptionsEnable(nullptr, true) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Verified clc797.h method byte offsets pinned!
    checkBool("verified clc797.h Cond/Instanced/MSAA/Exceptions offsets pinned",
              NV_C797_SET_RENDER_ENABLE_CONTROL == 0x030cu &&
              NV_C797_SET_ANTI_ALIAS_RASTER == 0x0fb8u &&
              NV_C797_SET_ANTI_ALIAS_SAMPLE_POS_0 == 0x11e0u &&
              NV_C797_DRAW_VA_INST_FIRST == 0x1214u &&
              NV_C797_SET_GLOBAL_BASE_VERTEX_IDX == 0x1434u &&
              NV_C797_SET_RENDER_ENABLE_A == 0x1550u &&
              NV_C797_SET_ANTI_ALIAS == 0x15d0u &&
              NV_C797_DRAW_IB32_INST_FIRST == 0x17e4u &&
              NV_C797_SET_VERTEX_STREAM_INST_A_BASE == 0x1880u &&
              NV_C797_SET_VERTEX_STREAM_A_FREQ_BASE == 0x1c0cu);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
