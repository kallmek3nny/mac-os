// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpere3dState610.hpp:
//   - Full AMPERE_B (0xC797) 3D pipeline state encoding for a textured,
//     depth-tested, alpha-blended, back-face-culled, MVP-uniform-bound,
//     indexed 3D cube pass (36 U16 indices, 24 vertices, ZF32 depth buffer,
//     TIC/TSC pools, A8R8G8B8 1080p pitch render target)
//   - Atomic bounds/alignment/overflow refusals on every emitter
//   - Fenced GPFIFO submission through the shared audited doorbell executor.
#include "NVAmpere3dState610.hpp"
#include <cstdio>
#include <string>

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

struct State3dHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u, targetPayload = 0u, lastDwords = 0u;
    NVU32 bellReg = 0u, bellVal = ~0u;
    NVGspWprU64 now = 80000u;
    std::string trace;

    static NVU32 readUserd(void *ctx, NVU32, NVU32 *v) { auto &s = *static_cast<State3dHwSim *>(ctx); s.trace += "R"; *v = s.gpGet; return 0u; }
    static NVU32 writeUserd(void *ctx, NVU32, NVU32 v) { auto &s = *static_cast<State3dHwSim *>(ctx); s.trace += "U"; s.gpPut = v; return 0u; }
    static NVU32 writePush(void *ctx, NVU32, const NVU32 *dw, NVU32 n)
    {
        auto &s = *static_cast<State3dHwSim *>(ctx);
        s.trace += "P";
        s.lastDwords = n;
        if (n >= 2u) s.targetPayload = dw[n - 2u]; // SET_REPORT_SEMAPHORE_C is penultimate dword!
        return 0u;
    }
    static NVU32 writeGp(void *ctx, NVU32, NVGspWprU64) { static_cast<State3dHwSim *>(ctx)->trace += "G"; return 0u; }
    static NVU32 readSem(void *ctx, NVU32 *v)
    {
        auto &s = *static_cast<State3dHwSim *>(ctx);
        s.trace += "M";
        s.sem = s.targetPayload;
        s.gpGet = s.gpPut;
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *ctx, NVGspBootCompletionFence k) { static_cast<State3dHwSim *>(ctx)->trace += (k == NV_GSP_COMPLETION_FENCE_STORE) ? "S" : "F"; return 0u; }
    static NVU32 write32(void *ctx, NVU32 r, NVU32 v) { auto &s = *static_cast<State3dHwSim *>(ctx); s.trace += "D"; s.bellReg = r; s.bellVal = v; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *o) { *o = static_cast<State3dHwSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 u) { static_cast<State3dHwSim *>(ctx)->now += u; }
    NVGspCeSubmitIo610 io(bool w = true) { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, w}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 16u, 10000000ull}; }
};

static void testFull3dCubePipelineStreamAndSubmit()
{
    NVAmpere3dStream610 s = {};
    nvAmpere3dStreamReset(&s);

    // 1. 1080p linear pitch BGRA8 color target (19 dwords).
    const NVAmpere3dColorTarget rt = {0x500000000ull, 1920u, 1080u, 1920u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8};
    checkBool("color target emits 19 dwords",
              nvAmpere3dStreamBeginColorTarget(&s, &rt) == NV_GSP_RM610_OK && s.count == 19u);

    // 2. ZF32 depth target (11 dwords) + depth test/write LEQUAL (6 dwords).
    const NVAmpere3dDepthTarget zt = {0x501000000ull, 1920u, 1080u, NV_C797_ZT_FORMAT_ZF32, 4u};
    checkBool("ZF32 depth target + LEQUAL depth state emit 17 dwords",
              nvAmpere3dEmitDepthTarget(&s, &zt) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitDepthState(&s, true, true, NV_C797_DEPTH_FUNC_LEQUAL) == NV_GSP_RM610_OK &&
              s.count == 36u);

    // 3. Combined RGBA + Depth clear (9 dwords).
    const NVU32 clearBlue[4] = {0x3dcccccd, 0x3e4ccccd, 0x3f4ccccd, 0x3f800000u};
    checkBool("combined color+depth clear emits 9 dwords with RGBA|Z mask 0x3D",
              nvAmpere3dEmitClearColorAndDepth(&s, clearBlue, 0x3f800000u, true, true) == NV_GSP_RM610_OK &&
              s.count == 45u && s.push[44] == (NV_C797_CLEAR_SURFACE_RGBA_MRT0 | NV_C797_CLEAR_SURFACE_Z_BIT));

    // 4. Alpha blending (SRC_ALPHA / ONE_MINUS_SRC_ALPHA) + CCW back-face culling (15 dwords).
    checkBool("alpha blend + CCW back-face cull emits 15 dwords",
              nvAmpere3dEmitBlendAndCull(&s, true, NV_C797_BLEND_COEFF_SRC_ALPHA,
                  NV_C797_BLEND_COEFF_ONE_MINUS_SRC_ALPHA, true,
                  NV_C797_FRONT_FACE_CCW, NV_C797_CULL_FACE_BACK) == NV_GSP_RM610_OK &&
              s.count == 60u && s.push[59] == NV_C797_CULL_FACE_BACK);

    // 5. Vertex attributes: pos (vec3 float @ +0), normal (vec3 float @ +12), uv (vec2 float @ +24) + stream 0 (stride 32B).
    checkBool("3 vertex attributes + interleaved 32B vertex stream emit 13 dwords",
              nvAmpere3dEmitVertexAttribute(&s, 0u, 0u, 0u, NV_C797_ATTR_WIDTH_R32G32B32, NV_C797_ATTR_NUM_FLOAT) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitVertexAttribute(&s, 1u, 0u, 12u, NV_C797_ATTR_WIDTH_R32G32B32, NV_C797_ATTR_NUM_FLOAT) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitVertexAttribute(&s, 2u, 0u, 24u, NV_C797_ATTR_WIDTH_R32G32, NV_C797_ATTR_NUM_FLOAT) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitVertexStream(&s, 0u, 32u, 0x502000000ull, 24u * 32u) == NV_GSP_RM610_OK &&
              s.count == 73u);

    // 6. MVP + lighting constant buffers for Vertex (group 0, slot 0) & Pixel (group 4, slot 0) (12 dwords).
    checkBool("VS + PS 256B constant buffers emit 12 dwords",
              nvAmpere3dEmitConstantBuffer(&s, NV_C797_BIND_GROUP_VERTEX, 0u, 0x502010000ull, 256u) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitConstantBuffer(&s, NV_C797_BIND_GROUP_PIXEL, 0u, 0x502010100ull, 256u) == NV_GSP_RM610_OK &&
              s.count == 85u);

    // 7. TIC & TSC texture/sampler pools + cache invalidation (11 dwords).
    checkBool("TIC/TSC texture & sampler pools + cache invalidate emit 11 dwords",
              nvAmpere3dEmitTexturePools(&s, 0x502020000ull, 256u, 0x502030000ull, 64u) == NV_GSP_RM610_OK &&
              s.count == 96u);

    // 8. Indexed 3D cube draw: 36 U16 indices (72 bytes) (15 dwords).
    checkBool("36-index U16 indexed cube draw emits 15 dwords",
              nvAmpere3dEmitIndexedDraw(&s, 0x502040000ull, 72ull, NV_C797_INDEX_SIZE_U16,
                  NV_C797_BEGIN_OP_TRIANGLES, 0u, 36u) == NV_GSP_RM610_OK &&
              s.count == 111u && s.push[108] == 36u);

    // 9. Submit finalized 118-dword (111 + 7 fence) 3D cube command buffer through audited doorbell executor!
    NVAmpere3dChannelState610 ch = {};
    ch.tsgAllocated = ch.channelAllocated = ch.obj3dAllocated = true;
    ch.channelBound = ch.channelScheduled = ch.workSubmitTokenReady = true;
    ch.gpFifoEntries = 64u;
    ch.workSubmitToken = 0x999u;
    ch.readiness.submitReady = true;

    NVGspCeSubmitState610 st = {};
    nvGspCeSubmitStateInit610(&st, 50000ull);
    State3dHwSim hw;
    const auto io = hw.io(true);
    const auto timing = hw.timing();
    const auto budget = State3dHwSim::budget();
    NVAmpereComputeDispatchResult610 dRes = {};
    checkBool("finalized 118-dword textured/lit/depth-tested 3D cube stream submits & retires fence 1",
              nvAmpere3dSubmitStreamAndWait610(&ch, &st, &io, &timing, &budget, &s,
                  0x400000000ull, 0u, 0x400010000ull, &dRes) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              s.finalized && s.count == 118u && hw.lastDwords == 118u &&
              hw.trace == "RPSGSUSDFM" && hw.bellReg == 0x00B80090u && hw.bellVal == 0x999u &&
              dRes.observedFenceValue == 1ull);

    // 10. Resubmitting already-finalized stream refused with ERR_INPUT!
    checkBool("re-submitting finalized stream refused cleanly with ERR_INPUT",
              nvAmpere3dSubmitStreamAndWait610(&ch, &st, &io, &timing, &budget, &s,
                  0x400000400ull, 0x400u, 0x400010000ull, &dRes) == NV_CE_SUBMIT610_ERR_INPUT);
    checkBool("emitting into finalized stream refused cleanly with ERR_SIZE",
              nvAmpere3dEmitDepthState(&s, true, true, NV_C797_DEPTH_FUNC_LESS) == NV_GSP_RM610_ERR_SIZE);
}

static void testStateValidationGuards()
{
    NVAmpere3dStream610 s = {};
    nvAmpere3dStreamReset(&s);

    const NVAmpere3dDepthTarget badZtFmt = {0x501000000ull, 640u, 480u, 0u, 0u};
    checkBool("unsupported depth format refused",
              nvAmpere3dEmitDepthTarget(&s, &badZtFmt) == NV_GSP_RM610_ERR_ARGUMENT && s.count == 0u);
    const NVAmpere3dDepthTarget badZtAlign = {0x501000080ull, 640u, 480u, NV_C797_ZT_FORMAT_Z24S8, 0u};
    checkBool("unaligned (<256B) depth target VA refused",
              nvAmpere3dEmitDepthTarget(&s, &badZtAlign) == NV_GSP_RM610_ERR_ARGUMENT);
    checkBool("out-of-range depth func refused",
              nvAmpere3dEmitDepthState(&s, true, true, 0x100u) == NV_GSP_RM610_ERR_ARGUMENT);
    checkBool("clear with neither color nor Z enabled refused",
              nvAmpere3dEmitClearColorAndDepth(&s, nullptr, 0u, false, false) == NV_GSP_RM610_ERR_ARGUMENT);
    checkBool("invalid frontFace / cullFace refused",
              nvAmpere3dEmitBlendAndCull(&s, false, NV_C797_BLEND_COEFF_ONE, NV_C797_BLEND_COEFF_ZERO,
                  true, 0x123u, NV_C797_CULL_FACE_BACK) == NV_GSP_RM610_ERR_ARGUMENT);
    checkBool("vertex attr >= 32 or stream >= 32 refused",
              nvAmpere3dEmitVertexAttribute(&s, 32u, 0u, 0u, 1u, 7u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitVertexStream(&s, 32u, 16u, 0x500000000ull, 64u) == NV_GSP_RM610_ERR_ARGUMENT);
    checkBool("constant buffer non-256B size or >64 KiB or bad bind group refused",
              nvAmpere3dEmitConstantBuffer(&s, 0u, 0u, 0x500000000ull, 128u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitConstantBuffer(&s, 0u, 0u, 0x500000000ull, 65536u + 256u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitConstantBuffer(&s, 5u, 0u, 0x500000000ull, 256u) == NV_GSP_RM610_ERR_ARGUMENT);
    checkBool("unaligned TIC/TSC texture pool VA (<32B) refused",
              nvAmpere3dEmitTexturePools(&s, 0x500000010ull, 16u, 0x500010000ull, 16u) == NV_GSP_RM610_ERR_ARGUMENT);
    checkBool("indexed draw exceeding index buffer byte length refused",
              nvAmpere3dEmitIndexedDraw(&s, 0x500000000ull, 64ull, NV_C797_INDEX_SIZE_U16,
                  NV_C797_BEGIN_OP_TRIANGLES, 0u, 36u) == NV_GSP_RM610_ERR_ARGUMENT);
    checkBool("empty stream refused by nvAmpere3dSubmitStreamAndWait610",
              ([&]() {
                  NVAmpere3dChannelState610 ch = {};
                  NVGspCeSubmitState610 st = {};
                  State3dHwSim hw;
                  const auto io = hw.io(true);
                  const auto timing = hw.timing();
                  const auto budget = State3dHwSim::budget();
                  NVAmpereComputeDispatchResult610 r = {};
                  return nvAmpere3dSubmitStreamAndWait610(&ch, &st, &io, &timing, &budget, &s,
                             0x400000000ull, 0u, 0x400010000ull, &r) == NV_CE_SUBMIT610_ERR_INPUT;
              })());
    checkBool("stream capacity overflow refused cleanly leaving stream uncorrupted",
              ([&]() {
                  s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 1u;
                  const NVU32 before = s.count;
                  return nvAmpere3dEmitDepthState(&s, true, true, NV_C797_DEPTH_FUNC_LESS) == NV_GSP_RM610_ERR_SIZE &&
                         s.count == before;
              })());
}

int main()
{
    testFull3dCubePipelineStreamAndSubmit();
    testStateValidationGuards();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
