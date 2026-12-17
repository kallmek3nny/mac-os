// SPDX-License-Identifier: MIT
// Host-only verification of NVAmperePipeline610.hpp:
//   - Shader stage binding (VS/PS enable + reg count + 40-bit 64B-aligned SPH VA + prefetch)
//   - Shader local memory configuration (40-bit 256B-aligned VA + window + per-warp budget)
//   - Inline constant buffer upload (full 16-dword 4x4 MVP matrix via LOAD_CONSTANT_BUFFER)
//   - Shader cache invalidation + WAIT_FOR_IDLE
//   - Full textured 3D render pass composition (with clc597tex TIC/TSC pool descriptors)
//     and fenced GPFIFO doorbell execution & quarantine rollback!
#include "NVAmperePipeline610.hpp"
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

struct PipelineHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u, lastPushDwords = 0u;
    std::vector<NVU32> capturedPush;
    bool stall = false;
    NVGspWprU64 now = 900000ull;

    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<PipelineHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<PipelineHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        auto &s = *static_cast<PipelineHwSim *>(c);
        s.lastPushDwords = n;
        s.capturedPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<PipelineHwSim *>(c);
        if (!s.stall && s.capturedPush.size() >= 7u) {
            // Final 7 dwords: WAIT_FOR_IDLE(2) + SET_REPORT_SEMAPHORE_A/B/C/D(5); PAYLOAD is at n - 2!
            s.sem = s.capturedPush[s.capturedPush.size() - 2u];
            s.gpGet = s.gpPut;
        }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<PipelineHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<PipelineHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

static NVAmpereTexturedRenderPass610 makeSamplePass()
{
    NVAmpereTexturedRenderPass610 p = {};
    p.rt0 = {0x0010000000ull, 1920u, 1080u, 1920u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8};
    p.hasDepthTarget = true;
    p.zt = {0x0011000000ull, 1920u, 1080u, NV_C797_ZT_FORMAT_ZF32, 0u};

    p.depthTestEnable = true;
    p.depthWriteEnable = true;
    p.depthFunc = NV_C797_DEPTH_FUNC_LEQUAL;

    p.blendEnable = true;
    p.blendSrcCoeff = NV_C797_BLEND_COEFF_SRC_ALPHA;
    p.blendDstCoeff = NV_C797_BLEND_COEFF_ONE_MINUS_SRC_ALPHA;
    p.cullEnable = true;
    p.frontFace = NV_C797_FRONT_FACE_CCW;
    p.cullFace = NV_C797_CULL_FACE_BACK;

    p.hasLocalMemory = true;
    p.localMem = {0x01000000u, 0x0012000000ull, 65536ull, 1024u};

    p.vs = {NV_C797_STAGE_VERTEX_B, true, 0x0013000040ull, 32u, NV_C797_BIND_GROUP_VERTEX, 4u};
    p.ps = {NV_C797_STAGE_PIXEL, true, 0x0013001080ull, 48u, NV_C797_BIND_GROUP_PIXEL, 8u};

    p.ticPoolGpuVa = 0x0014000000ull; p.ticMaxIndex = 64u;
    p.tscPoolGpuVa = 0x0014010000ull; p.tscMaxIndex = 32u;

    p.hasInlineVsUniforms = true;
    p.vsUniforms.cbGpuVa = 0x0015000000ull;
    p.vsUniforms.cbSizeBytes = 256u;
    p.vsUniforms.byteOffset = 0u;
    p.vsUniforms.dwordCount = 16u; // 4x4 identity MVP matrix!
    p.vsUniforms.dwords[0] = 0x3f800000u;
    p.vsUniforms.dwords[5] = 0x3f800000u;
    p.vsUniforms.dwords[10] = 0x3f800000u;
    p.vsUniforms.dwords[15] = 0x3f800000u;

    p.vsCbGpuVa = 0x0015000000ull; p.vsCbBytes = 256u;
    p.psCbGpuVa = 0x0015000100ull; p.psCbBytes = 256u;

    p.vbGpuVa = 0x0016000000ull; p.vbBytes = 4096ull; p.vbStrideBytes = 32u;
    p.attrCount = 2u;
    p.attrs[0] = {0u, 0u, 0u, NV_C797_ATTR_WIDTH_R32G32B32, NV_C797_ATTR_NUM_FLOAT};
    p.attrs[1] = {1u, 0u, 12u, NV_C797_ATTR_WIDTH_R32G32, NV_C797_ATTR_NUM_FLOAT};

    p.ibGpuVa = 0x0017000000ull; p.ibBytes = 1024ull;
    p.indexSizeCode = NV_C797_INDEX_SIZE_U16;
    p.primitiveOp = NV_C797_BEGIN_OP_TRIANGLES;
    p.firstIndex = 0u; p.indexCount = 36u;
    return p;
}

int main()
{
    // 1. Shader stage encoder positive + negative guards.
    NVAmpere3dStream610 s = {};
    nvAmpere3dStreamReset(&s);
    const NVAmpereShaderStageConfig610 vs = {NV_C797_STAGE_VERTEX_B, true, 0x002200000040ull, 40u, 0u, 6u};
    checkBool("enabled VS stage encodes 8 dwords with exact clc797 method offsets and 40-bit SPH VA",
              nvAmpere3dEmitShaderStage(&s, &vs) == NV_GSP_RM610_OK && s.count == 8u &&
              s.push[0] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_PIPELINE_SHADER(1u), 1u) &&
              s.push[1] == (1u | (1u << 4)) &&
              s.push[3] == 40u && s.push[4] == 0u && s.push[5] == 0x22u && s.push[6] == 0x40u && s.push[7] == 6u);

    const NVAmpereShaderStageConfig610 offGeom = {NV_C797_STAGE_GEOMETRY, false, 0ull, 0u, 0u, 0u};
    checkBool("disabled Geometry stage emits 2-dword ENABLE_FALSE packet",
              nvAmpere3dEmitShaderStage(&s, &offGeom) == NV_GSP_RM610_OK && s.count == 10u &&
              s.push[8] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_PIPELINE_SHADER(4u), 1u) &&
              s.push[9] == (4u << 4));

    auto badSph = vs; badSph.sphGpuVa |= 32u; // not 64B aligned!
    checkBool("unaligned SPH VA (<64B) refused", nvAmpere3dEmitShaderStage(&s, &badSph) == NV_GSP_RM610_ERR_ARGUMENT);
    auto va41 = vs; va41.sphGpuVa = (1ull << 40);
    checkBool(">40-bit SPH VA refused (prevents silent A_UPPER truncation)",
              nvAmpere3dEmitShaderStage(&s, &va41) == NV_GSP_RM610_ERR_ARGUMENT);
    auto badRegs = vs; badRegs.registerCount = 256u;
    checkBool("registerCount == 0 or >255 refused",
              nvAmpere3dEmitShaderStage(&s, &badRegs) == NV_GSP_RM610_ERR_ARGUMENT &&
              ([&]() { badRegs.registerCount = 0u; return nvAmpere3dEmitShaderStage(&s, &badRegs) == NV_GSP_RM610_ERR_ARGUMENT; })());

    // 2. Shader local memory encoder + guards.
    nvAmpere3dStreamReset(&s);
    const NVAmpereLocalMemConfig610 lmem = {0x01000000u, 0x001000000000ull, 131072ull, 2048u};
    checkBool("shader local memory emits 8-dword WINDOW + LOCAL_MEMORY_A..E sequence",
              nvAmpere3dEmitShaderLocalMemory(&s, &lmem) == NV_GSP_RM610_OK && s.count == 8u &&
              s.push[1] == 0x01000000u && s.push[3] == 0x10u && s.push[6] == 131072u && s.push[7] == 2048u);
    auto badLmem = lmem; badLmem.sizeBytes = 128ull;
    checkBool("unaligned local memory size (<256B) refused",
              nvAmpere3dEmitShaderLocalMemory(&s, &badLmem) == NV_GSP_RM610_ERR_ARGUMENT);

    // 3. Inline constant buffer uniform upload (16 dwords = 4x4 MVP matrix!).
    nvAmpere3dStreamReset(&s);
    NVAmpereInlineCbUpload610 up = {0x0015000000ull, 256u, 64u, 16u, {}};
    for (NVU32 i = 0u; i < 16u; ++i) up.dwords[i] = 0x100u + i;
    checkBool("16-dword inline CB upload emits 22 dwords (SELECTOR + OFFSET + LOAD_CB_DATA[0..15])",
              nvAmpere3dEmitInlineCbUpload(&s, &up) == NV_GSP_RM610_OK && s.count == 22u &&
              s.push[4] == 64u && s.push[6] == 0x100u && s.push[21] == 0x10fu);

    auto overUp = up; overUp.byteOffset = 224u; // 224 + 64 = 288 > 256!
    checkBool("inline CB upload overflowing cbSizeBytes refused",
              nvAmpere3dEmitInlineCbUpload(&s, &overUp) == NV_GSP_RM610_ERR_ARGUMENT);
    auto unalignedOff = up; unalignedOff.byteOffset = 2u;
    checkBool("unaligned inline CB byteOffset (!=4B) refused",
              nvAmpere3dEmitInlineCbUpload(&s, &unalignedOff) == NV_GSP_RM610_ERR_ARGUMENT);
    auto tooMany = up; tooMany.dwordCount = 17u;
    checkBool("inline CB upload >16 dwords or 0 dwords refused",
              nvAmpere3dEmitInlineCbUpload(&s, &tooMany) == NV_GSP_RM610_ERR_ARGUMENT &&
              ([&]() { tooMany.dwordCount = 0u; return nvAmpere3dEmitInlineCbUpload(&s, &tooMany) == NV_GSP_RM610_ERR_ARGUMENT; })());

    // 4. Shader cache invalidation + WAIT_FOR_IDLE.
    nvAmpere3dStreamReset(&s);
    checkBool("cache invalidation with WAIT_FOR_IDLE emits 4 dwords",
              nvAmpere3dEmitInvalidateShaderCaches(&s, NV_C797_INV_SHADER_ALL, true) == NV_GSP_RM610_OK &&
              s.count == 4u && s.push[3] == NV_C797_INV_SHADER_ALL);
    checkBool("zero or unknown shader cache mask refused",
              nvAmpere3dEmitInvalidateShaderCaches(&s, 0u, false) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitInvalidateShaderCaches(&s, 0x80000000u, false) == NV_GSP_RM610_ERR_ARGUMENT);

    // 5. Build valid TIC/TSC descriptors alongside full textured 3D render pass composition!
    NVAmpereTexHeader tic = {};
    NVAmpereTexSampler tsc = {};
    const NVAmpereSamplerConfig sampCfg = {
        NV_C597_SAMP_ADDR_CLAMP_TO_EDGE, NV_C597_SAMP_ADDR_CLAMP_TO_EDGE, NV_C597_SAMP_ADDR_CLAMP_TO_EDGE,
        NV_C597_SAMP_MAG_LINEAR, NV_C597_SAMP_MIN_LINEAR, NV_C597_SAMP_MIP_NONE,
        NV_C597_SAMP_ANISO_1X, false, 0u, true, false, 0u, 0u, {0u, 0u, 0u, 0u}
    };
    const auto pass = makeSamplePass();
    NVAmpere3dStream610 fullStream = {};
    checkBool("full textured 3D render pass (RT0+ZT+LMem+VS/PS+TIC/TSC+MVP CB+VB/IB+Draw) fits in 256-dword stream",
              nvAmpereBuildPitchBgra8TexHeader(0x0014500000ull, 512u, 512u, 2048u, true, true, &tic) == NV_GSP_RM610_OK &&
              nvAmpereBuildTexSampler(&sampCfg, &tsc) == NV_GSP_RM610_OK &&
              nvAmpere3dComposeTexturedRenderPass610(&pass, &fullStream) == NV_GSP_RM610_OK &&
              fullStream.count > 120u &&
              fullStream.count <= NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 6. Missing VS or PS stage refused by textured render pass composer.
    auto noPs = pass; noPs.ps.enable = false;
    auto wrongStage = pass; wrongStage.vs.stage = NV_C797_STAGE_GEOMETRY;
    checkBool("render pass missing VS/PS or mismatched stage ID refused",
              nvAmpere3dComposeTexturedRenderPass610(&noPs, &fullStream) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dComposeTexturedRenderPass610(&wrongStage, &fullStream) == NV_GSP_RM610_ERR_ARGUMENT);

    // 7. End-to-end fenced GPFIFO doorbell execution of the full textured render pass!
    NVAmpere3dChannelState610 ch = {};
    ch.tsgAllocated = ch.channelAllocated = ch.obj3dAllocated = true;
    ch.channelBound = ch.channelScheduled = ch.workSubmitTokenReady = true;
    ch.gpFifoEntries = 64u; ch.workSubmitToken = 0x701u; ch.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {};
    nvGspCeSubmitStateInit610(&st, 900000ull);
    PipelineHwSim hw;
    const auto io = hw.io();
    const auto timing = hw.timing();
    const auto budget = PipelineHwSim::budget();
    NVAmpereComputeDispatchResult610 res = {};

    checkBool("fenced textured render pass submits via GPFIFO doorbell and retires fence 1",
              nvAmpere3dSubmitTexturedRenderPass610(&ch, &st, &io, &timing, &budget,
                                                    0x0019000000ull, 0u, 0x0018000000ull, &pass, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPushDwords == fullStream.count + NV_C797_STREAM_FENCE_RESERVE_DWORDS &&
              !st.faulted);

    // 8. Second pass advances fence to 2!
    checkBool("second textured render pass advances hardware fence to 2",
              nvAmpere3dSubmitTexturedRenderPass610(&ch, &st, &io, &timing, &budget,
                                                    0x0019000000ull, 0x1000u, 0x0018000000ull, &pass, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 2ull && st.completedJobs == 2u);

    // 9. Stalled GPU during textured render pass times out and quarantines channel!
    hw.stall = true;
    checkBool("stalled GPU during textured render pass times out and poisons/quarantines channel",
              nvAmpere3dSubmitTexturedRenderPass610(&ch, &st, &io, &timing, &budget,
                                                    0x0019000000ull, 0x2000u, 0x0018000000ull, &pass, &res) == NV_CE_SUBMIT610_ERR_TIMEOUT &&
              st.faulted && st.obligations.quarantineChannel);

    // 10. Subsequent submission on poisoned channel fails closed immediately.
    hw.stall = false;
    checkBool("poisoned 3D channel refuses subsequent textured render pass",
              nvAmpere3dSubmitTexturedRenderPass610(&ch, &st, &io, &timing, &budget,
                                                    0x0019000000ull, 0x3000u, 0x0018000000ull, &pass, &res) == NV_CE_SUBMIT610_ERR_FAULTED);

    // 11. Null arguments refused cleanly.
    checkBool("null pass or submitState refused cleanly",
              nvAmpere3dSubmitTexturedRenderPass610(&ch, &st, &io, &timing, &budget,
                                                    0x0019000000ull, 0u, 0x0018000000ull, nullptr, &res) == NV_CE_SUBMIT610_ERR_INPUT &&
              nvAmpere3dSubmitTexturedRenderPass610(&ch, nullptr, &io, &timing, &budget,
                                                    0x0019000000ull, 0u, 0x0018000000ull, &pass, &res) == NV_CE_SUBMIT610_ERR_INPUT);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
