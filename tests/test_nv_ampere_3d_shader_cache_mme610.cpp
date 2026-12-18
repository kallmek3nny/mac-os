// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpere3dShaderCacheMme610.hpp:
//   - Full 6-stage 0xC797 pipeline shader binding (Vertex-A..Pixel, 256B 40-bit VA, regs, prefetch)
//   - 3D shader cache barriers (WFI vs NO_WFI bit-mask differentiation) & icache prefetch
//   - FP32 NaN/F2I shader control, shader-based culling & layered RT slice selection
//   - MME macro loader (start-addr table + NON_INC instruction RAM burst) + shadow RAM/scratch
//   - End-to-end fenced GR0 stream execution!
#include "NVAmpere3dShaderCacheMme610.hpp"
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

struct ShaderMmeHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<ShaderMmeHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<ShaderMmeHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<ShaderMmeHwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<ShaderMmeHwSim *>(c);
        if (s.lastPush.size() >= 7u) { s.sem = s.lastPush[s.lastPush.size() - 2u]; s.gpGet = s.gpPut; }
        *v = s.sem; return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<ShaderMmeHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<ShaderMmeHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

int main()
{
    NVAmpere3dStream610 s = {};
    nvAmpere3dStreamReset(&s);

    // 1. Bind enabled Pixel Shader (stage 5) with 64 regs, binding group 4, 16 prefetch blocks (8 dwords)!
    const NVAmpere3dPipelineStageDesc610 ps = {
        NV_C797_PIPE_STAGE_PIXEL, true, 0x001700004100ull, 64u, 4u, 16u
    };
    checkBool("enabled Pixel Shader (stage 5) emits exact 8 dwords with 40-bit VA, regs & prefetch",
              nvC797EmitPipelineShaderStage(&s, &ps) == NV_GSP_RM610_OK &&
              s.count == 8u && s.push[1] == (1u | (5u << 4)) &&
              s.push[3] == 64u && s.push[4] == 4u && s.push[5] == 0x17u &&
              s.push[6] == 0x4100u && s.push[7] == 16u);

    // 2. Disabled Geometry Shader (stage 4) emits compact 2 dwords without requiring VA/regs!
    const NVAmpere3dPipelineStageDesc610 gsOff = { NV_C797_PIPE_STAGE_GEOMETRY, false, 0ull, 0u, 0u, 0u };
    nvAmpere3dStreamReset(&s);
    checkBool("disabled Geometry Shader (stage 4) emits exact 2 dwords",
              nvC797EmitPipelineShaderStage(&s, &gsOff) == NV_GSP_RM610_OK &&
              s.count == 2u && s.push[1] == (4u << 4));

    // 3. All 6 hardware shader stages (0..5) bind cleanly in one stream (48 dwords)!
    nvAmpere3dStreamReset(&s);
    bool all6 = true;
    for (NVU32 stg = 0u; stg <= NV_C797_PIPE_STAGE_MAX; ++stg) {
        const NVAmpere3dPipelineStageDesc610 d = { stg, true, 0x001700001000ull + stg * 0x1000ull, 32u, stg, 8u };
        if (nvC797EmitPipelineShaderStage(&s, &d) != NV_GSP_RM610_OK) all6 = false;
    }
    checkBool("all 6 Ampere 3D shader stages (0..5) emit 48 dwords cleanly", all6 && s.count == 48u);

    // 4. Invalid stage (>5), regs (0 or >255), bindingGroup (>7), prefetch (>127), or <256B/>40b VA refused!
    NVAmpere3dPipelineStageDesc610 badStg = ps; badStg.stageIndex = 6u;
    NVAmpere3dPipelineStageDesc610 badReg0 = ps; badReg0.registerCount = 0u;
    NVAmpere3dPipelineStageDesc610 badRegH = ps; badRegH.registerCount = 256u;
    NVAmpere3dPipelineStageDesc610 badGrp = ps; badGrp.bindingGroup = 8u;
    NVAmpere3dPipelineStageDesc610 badPf = ps; badPf.prefetchBlocks = 128u;
    NVAmpere3dPipelineStageDesc610 badVa = ps; badVa.programVa40 = 0x001700004080ull;
    NVAmpere3dPipelineStageDesc610 badVa41 = ps; badVa41.programVa40 = (1ull << 40);
    checkBool("invalid stage/regs/bindingGroup/prefetch/VA refused cleanly",
              nvC797EmitPipelineShaderStage(&s, &badStg) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPipelineShaderStage(&s, &badReg0) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPipelineShaderStage(&s, &badRegH) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPipelineShaderStage(&s, &badGrp) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPipelineShaderStage(&s, &badPf) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPipelineShaderStage(&s, &badVa) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPipelineShaderStage(&s, &badVa41) == NV_GSP_RM610_ERR_ARGUMENT);

    // 5. 3D shader cache WFI invalidation accepts full WFI mask (including LOCKS & FLUSH_DATA, 4 dwords)!
    nvAmpere3dStreamReset(&s);
    checkBool("WFI 3D shader cache invalidation accepts full mask + icache prefetch (4 dwords)",
              nvC797Emit3dShaderCacheBarrier(&s, NV_C797_3D_INV_WFI_MASK, false, true) == NV_GSP_RM610_OK &&
              s.count == 4u && s.push[1] == NV_C797_3D_INV_WFI_MASK && s.push[3] == 1u);

    // 6. NO_WFI invalidation accepts INSTRUCTION|DATA|CONSTANT and rejects FLUSH_DATA/LOCKS bits!
    nvAmpere3dStreamReset(&s);
    checkBool("NO_WFI invalidation accepts NOWFI mask & rejects WFI-only FLUSH_DATA/LOCKS bits",
              nvC797Emit3dShaderCacheBarrier(&s, NV_C797_3D_INV_NOWFI_MASK, true, false) == NV_GSP_RM610_OK &&
              nvC797Emit3dShaderCacheBarrier(&s, NV_C797_3D_INV_FLUSH_DATA, true, false) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797Emit3dShaderCacheBarrier(&s, NV_C797_3D_INV_LOCKS, true, false) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797Emit3dShaderCacheBarrier(&s, 0u, false, false) == NV_GSP_RM610_ERR_ARGUMENT);

    // 7. Shader control (FP64 NaN + F2I indefinite), shader-based cull & RT layer 5 (GS selects) encode exact 6 dwords!
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitShaderControlAndRtLayer encodes NaN/cull/RT-layer bits (6 dwords)",
              nvC797EmitShaderControlAndRtLayer(&s, true, true, true, true, 5u, true) == NV_GSP_RM610_OK &&
              s.count == 6u && s.push[1] == 0x6u && s.push[3] == 0x3u && s.push[5] == (5u | (1u << 16)));

    // 8. Out-of-range RT layer (>0xffff) refused!
    checkBool("rtLayerIndex16 > 0xffff refused cleanly",
              nvC797EmitShaderControlAndRtLayer(&s, false, false, false, false, 0x10000u, false) == NV_GSP_RM610_ERR_ARGUMENT);

    // 9. MME macro loader emits start-addr ptr/val + instr ptr + NON_INC 8-word burst (6 + 8 = 14 dwords)!
    const NVU32 macro[8] = { 0x01u, 0x02u, 0x03u, 0x04u, 0x05u, 0x06u, 0x07u, 0x08u };
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitLoadMmeMacro loads 8-word macro into slot 12 @ offset 0x40 (exact 14 dwords)",
              nvC797EmitLoadMmeMacro(&s, 12u, 0x40u, macro, 8u) == NV_GSP_RM610_OK &&
              s.count == 14u && s.push[1] == 12u && s.push[2] == 0x40u && s.push[4] == 0x40u &&
              s.push[6] == 0x01u && s.push[13] == 0x08u);

    // 10. MME macro loader refuses 0 words, >64 words, slot >= 256, or instrOffset > 0xfff!
    checkBool("MME macro loader refuses invalid wordCount, macroSlot, or instrRamWordOffset",
              nvC797EmitLoadMmeMacro(&s, 0u, 0u, macro, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitLoadMmeMacro(&s, 0u, 0u, macro, 65u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitLoadMmeMacro(&s, 256u, 0u, macro, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitLoadMmeMacro(&s, 0u, 0x1000u, macro, 1u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 11. MME shadow RAM mode (TRACK_FILTER=1) + scratch reg 7 emits exact 4 dwords!
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitMmeShadowControlAndScratch encodes mode=1 & scratch[7]=0xcafebabe (4 dwords)",
              nvC797EmitMmeShadowControlAndScratch(&s, NV_C797_MME_SHADOW_MODE_TRACK_FILTER, 7u, 0xcafebabeu) == NV_GSP_RM610_OK &&
              s.count == 4u && s.push[1] == 1u && s.push[3] == 0xcafebabeu);

    // 12. Invalid MME shadow mode (>3) or scratch index (>255) refused!
    checkBool("invalid MME shadowMode (>3) or scratchIndex (>255) refused",
              nvC797EmitMmeShadowControlAndScratch(&s, 4u, 0u, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitMmeShadowControlAndScratch(&s, 0u, 256u, 0u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 13. All 4 MME shadow modes (TRACK/TRACK_FILTER/PASSTHROUGH/REPLAY) accepted cleanly!
    bool allModes = true;
    for (NVU32 m = 0u; m <= NV_C797_MME_SHADOW_MODE_REPLAY; ++m) {
        nvAmpere3dStreamReset(&s);
        if (nvC797EmitMmeShadowControlAndScratch(&s, m, 0u, 0u) != NV_GSP_RM610_OK) allModes = false;
    }
    checkBool("all 4 MME shadow RAM control modes (0..3) accepted", allModes);

    // 14. Max 64-word MME macro loads cleanly (6 + 64 = 70 dwords)!
    NVU32 bigMacro[64] = {};
    for (NVU32 i = 0u; i < 64u; ++i) bigMacro[i] = 0xa0000000u + i;
    nvAmpere3dStreamReset(&s);
    checkBool("max 64-word MME macro emits exact 70 dwords",
              nvC797EmitLoadMmeMacro(&s, 255u, 0xfffu, bigMacro, 64u) == NV_GSP_RM610_OK && s.count == 70u);

    // 15. Stream overflow returns ERR_SIZE cleanly across all 5 emitters!
    nvAmpere3dStreamReset(&s);
    s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 1u;
    checkBool("stream overflow returns ERR_SIZE across pipeline/cache/control/MME emitters",
              nvC797EmitPipelineShaderStage(&s, &gsOff) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitPipelineShaderStage(&s, &ps) == NV_GSP_RM610_ERR_SIZE &&
              nvC797Emit3dShaderCacheBarrier(&s, NV_C797_3D_INV_INSTRUCTION, false, true) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitShaderControlAndRtLayer(&s, false, false, false, false, 0u, false) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitLoadMmeMacro(&s, 0u, 0u, macro, 2u) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitMmeShadowControlAndScratch(&s, 0u, 0u, 0u) == NV_GSP_RM610_ERR_SIZE);

    // 16. End-to-end fenced GR0 execution: load MME macro + shadow scratch + VP/FP bind + cache barrier + shader ctrl!
    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x801u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    ShaderMmeHwSim hw; const auto hIo = hw.io(); const auto hTm = hw.timing(); const auto hBd = ShaderMmeHwSim::budget();
    const NVAmpere3dPipelineStageDesc610 vs = { NV_C797_PIPE_STAGE_VERTEX_B, true, 0x001700001000ull, 48u, 0u, 8u };
    nvAmpere3dStreamReset(&s);
    nvC797EmitLoadMmeMacro(&s, 1u, 0x00u, macro, 8u);
    nvC797EmitMmeShadowControlAndScratch(&s, NV_C797_MME_SHADOW_MODE_TRACK, 0u, 0x1234u);
    nvC797EmitPipelineShaderStage(&s, &vs);
    nvC797EmitPipelineShaderStage(&s, &ps);
    nvC797Emit3dShaderCacheBarrier(&s, NV_C797_3D_INV_WFI_MASK, false, true);
    nvC797EmitShaderControlAndRtLayer(&s, true, true, false, false, 0u, false);
    const NVU32 bodyCount = s.count; // 14 + 4 + 8 + 8 + 4 + 6 = 44
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("full MME macro + VP/FP bind + shader cache barrier executes fenced on GR0 & retires fence 1",
              bodyCount == 44u &&
              nvAmpere3dSubmitStreamAndWait610(&ch3d, &st, &hIo, &hTm, &hBd, &s,
                                               0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == bodyCount + NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 17. Distinct MME scratch register headers for scratch 0 vs scratch 255!
    nvAmpere3dStreamReset(&s);
    nvC797EmitMmeShadowControlAndScratch(&s, 0u, 0u, 1u);
    nvC797EmitMmeShadowControlAndScratch(&s, 0u, 255u, 2u);
    checkBool("MME shadow scratch indices 0 & 255 emit distinct method headers",
              s.count == 8u && s.push[2] != s.push[6]);

    // 18. Zero prefetchBlocks (0) allowed for tiny shaders!
    NVAmpere3dPipelineStageDesc610 tinyVs = vs; tinyVs.prefetchBlocks = 0u;
    nvAmpere3dStreamReset(&s);
    checkBool("prefetchBlocks == 0 accepted cleanly",
              nvC797EmitPipelineShaderStage(&s, &tinyVs) == NV_GSP_RM610_OK && s.push[7] == 0u);

    // 19. Null pointers refused cleanly across all 5 emitters!
    checkBool("null stream/desc/macro pointers refused cleanly",
              nvC797EmitPipelineShaderStage(nullptr, &ps) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitPipelineShaderStage(&s, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797Emit3dShaderCacheBarrier(nullptr, NV_C797_3D_INV_INSTRUCTION, false, false) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitShaderControlAndRtLayer(nullptr, false, false, false, false, 0u, false) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitLoadMmeMacro(nullptr, 0u, 0u, macro, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitLoadMmeMacro(&s, 0u, 0u, nullptr, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitMmeShadowControlAndScratch(nullptr, 0u, 0u, 0u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Verified clc797.h method byte offsets pinned!
    checkBool("verified clc797.h MME, shader cache, RT layer & pipeline stage offsets pinned",
              NV_C797_LOAD_MME_INSTR_RAM_PTR == 0x0114u &&
              NV_C797_SET_MME_SHADOW_RAM_CTRL == 0x0124u &&
              NV_C797_INVALIDATE_3D_SHADER_CACHES == 0x021cu &&
              NV_C797_SET_3D_SHADER_CACHE_CTRL == 0x0d94u &&
              NV_C797_INVALIDATE_3D_SHADER_NO_WFI == 0x0da4u &&
              NV_C797_SET_RT_LAYER == 0x15ccu &&
              NV_C797_SET_SHADER_CONTROL == 0x1690u &&
              NV_C797_SET_PIPELINE_BINDING(0) == 0x2010u &&
              NV_C797_SET_MME_SHADOW_SCRATCH(0) == 0x3400u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
