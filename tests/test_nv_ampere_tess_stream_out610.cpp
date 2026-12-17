// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereTessStreamOut610.hpp:
//   - Hardware Tessellation (domain, spacing, output primitives, LODs, patch size 1..32, cut height)
//   - Transform Feedback / Stream-Out buffers 0..3 (40-bit VA, offset/size/stride checks) + master enable
//   - 3D Shader Local Memory binding (256B aligned 40-bit VA, <256 GiB size, per-warp bytes)
//   - User Clip/Cull Planes 0..7 (exact bit i*4 encoding in SET_USER_CLIP_OP!) & Provoking Vertex
//   - End-to-end fenced execution on Ampere GR0 stream!
#include "NVAmpereTessStreamOut610.hpp"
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

struct TessHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<TessHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<TessHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<TessHwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<TessHwSim *>(c);
        if (s.lastPush.size() >= 7u) {
            s.sem = s.lastPush[s.lastPush.size() - 2u];
            s.gpGet = s.gpPut;
        }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<TessHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<TessHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

int main()
{
    const NVU32 kFloat4 = 0x40800000u; // 4.0f
    const NVU32 kFloat0 = 0x00000000u;
    const NVU32 kFloatNaN = 0x7fc00000u;
    NVAmpere3dStream610 s = {};

    // 1. Hardware tessellation config (QUAD, FRAC_EVEN, TRIANGLES_CCW, 4 control points, 10 dwords).
    NVAmpereTessConfig610 tc = {4u, NV_C797_TESS_DOMAIN_QUAD, NV_C797_TESS_SPACING_FRAC_EVEN,
                                NV_C797_TESS_OUT_TRIANGLES_CCW, {kFloat4, kFloat4, kFloat4, kFloat4}, 16u};
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitTessellationConfig encodes QUAD/FRAC_EVEN/CCW, 4 LODs, patch=4, cut=16 (10 dwords)",
              nvC797EmitTessellationConfig(&s, &tc) == NV_GSP_RM610_OK && s.count == 10u &&
              s.push[1] == (NV_C797_TESS_DOMAIN_QUAD | (NV_C797_TESS_SPACING_FRAC_EVEN << 4) | (NV_C797_TESS_OUT_TRIANGLES_CCW << 8)) &&
              s.push[2] == kFloat4 && s.push[7] == 4u && s.push[9] == 16u);

    // 2. Patch size 0 or >32, invalid domain/spacing/outPrim, cutHeight > 31 refused!
    NVAmpereTessConfig610 badTc = tc;
    checkBool("invalid tessellation patchSize (0/33), domain, spacing, outputPrim, cutHeight refused",
              (badTc.patchSize = 0u, nvC797EmitTessellationConfig(&s, &badTc) == NV_GSP_RM610_ERR_ARGUMENT) &&
              (badTc.patchSize = 33u, nvC797EmitTessellationConfig(&s, &badTc) == NV_GSP_RM610_ERR_ARGUMENT) &&
              (badTc = tc, badTc.domainType = 3u, nvC797EmitTessellationConfig(&s, &badTc) == NV_GSP_RM610_ERR_ARGUMENT) &&
              (badTc = tc, badTc.spacing = 3u, nvC797EmitTessellationConfig(&s, &badTc) == NV_GSP_RM610_ERR_ARGUMENT) &&
              (badTc = tc, badTc.outputPrimitives = 4u, nvC797EmitTessellationConfig(&s, &badTc) == NV_GSP_RM610_ERR_ARGUMENT) &&
              (badTc = tc, badTc.cutHeight = 32u, nvC797EmitTessellationConfig(&s, &badTc) == NV_GSP_RM610_ERR_ARGUMENT));

    // 3. Zero or NaN tessellation LOD refused!
    badTc = tc; badTc.outerLodFloatBits[2] = kFloat0;
    const bool zLod = nvC797EmitTessellationConfig(&s, &badTc) == NV_GSP_RM610_ERR_ARGUMENT;
    badTc.outerLodFloatBits[2] = kFloatNaN;
    const bool nanLod = nvC797EmitTessellationConfig(&s, &badTc) == NV_GSP_RM610_ERR_ARGUMENT;
    checkBool("zero or NaN tessellation LOD factor refused", zLod && nanLod);

    // 4. Stream-Out buffer slot 2 enabled (10 dwords: 0x03c0..0x03d0 + 0x0720..0x0728).
    NVAmpereStreamOutBuf610 sb = {2u, true, 0x001400001000ull, 65536u, 256u, 1u, 4u, 32u};
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitStreamOutBuffer slot 2 emits 10 dwords at exact 0x03c0 & 0x0720 offsets",
              nvC797EmitStreamOutBuffer(&s, &sb) == NV_GSP_RM610_OK && s.count == 10u &&
              s.push[0] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SO_BUF_ENABLE(2u), 5u) &&
              s.push[2] == 0x14u && s.push[3] == 0x1000u && s.push[4] == 65536u && s.push[5] == 256u &&
              s.push[6] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SO_CTRL_STREAM(2u), 3u) &&
              s.push[7] == 1u && s.push[8] == 4u && s.push[9] == 32u);

    // 5. Disabled Stream-Out buffer slot emits exact 2 dwords.
    NVAmpereStreamOutBuf610 sbOff = {}; sbOff.slot = 3u; sbOff.enable = false;
    nvAmpere3dStreamReset(&s);
    checkBool("disabled Stream-Out slot 3 emits 2 dwords",
              nvC797EmitStreamOutBuffer(&s, &sbOff) == NV_GSP_RM610_OK && s.count == 2u && s.push[1] == 0u);

    // 6. Stream-Out slot >= 4, misaligned VA/size/offset, offset >= size, stride < comp*4 refused!
    NVAmpereStreamOutBuf610 badSb = sb;
    checkBool("invalid Stream-Out slot, alignment, startOffset >= size, or undersized stride refused",
              (badSb.slot = 4u, nvC797EmitStreamOutBuffer(&s, &badSb) == NV_GSP_RM610_ERR_ARGUMENT) &&
              (badSb = sb, badSb.gpuVa = 0x1002ull, nvC797EmitStreamOutBuffer(&s, &badSb) == NV_GSP_RM610_ERR_ARGUMENT) &&
              (badSb = sb, badSb.startOffsetBytes = 65536u, nvC797EmitStreamOutBuffer(&s, &badSb) == NV_GSP_RM610_ERR_ARGUMENT) &&
              (badSb = sb, badSb.strideBytes = 12u, nvC797EmitStreamOutBuffer(&s, &badSb) == NV_GSP_RM610_ERR_ARGUMENT) &&
              (badSb = sb, badSb.componentCount = 0u, nvC797EmitStreamOutBuffer(&s, &badSb) == NV_GSP_RM610_ERR_ARGUMENT));

    // 7. Master Stream-Output enable/disable (2 dwords).
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitStreamOutputEnable toggles 0x0744 cleanly",
              nvC797EmitStreamOutputEnable(&s, true) == NV_GSP_RM610_OK && s.push[1] == 1u &&
              nvC797EmitStreamOutputEnable(&s, false) == NV_GSP_RM610_OK && s.push[3] == 0u);

    // 8. 3D Shader Local Memory binding (8 dwords: window + 40-bit VA + 38-bit size + per-warp bytes).
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitShaderLocalMemory3d emits 8 dwords (window + 0x0790..0x07a0)",
              nvC797EmitShaderLocalMemory3d(&s, 0x01000000u, 0x001600000100ull, 0x000100000000ull, 4096u) == NV_GSP_RM610_OK &&
              s.count == 8u && s.push[1] == 0x01000000u &&
              s.push[3] == 0x16u && s.push[4] == 0x100u &&
              s.push[5] == 1u && s.push[6] == 0u && s.push[7] == 4096u);

    // 9. Misaligned LMEM VA (<256B), size >= 2^38, or unaligned per-warp bytes refused!
    checkBool("misaligned LMEM VA/size/per-warp or >=256 GiB size refused",
              nvC797EmitShaderLocalMemory3d(&s, 0u, 0x001600000080ull, 4096ull, 256u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitShaderLocalMemory3d(&s, 0u, 0x001600000000ull, 1ull << 38, 256u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitShaderLocalMemory3d(&s, 0u, 0x001600000000ull, 4096ull, 128u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitShaderLocalMemory3d(&s, 0u, 0x001600000000ull, 0ull, 256u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. User clip & cull planes 0..7 encode exact bit i*4 in SET_USER_CLIP_OP + provoking vertex!
    nvAmpere3dStreamReset(&s);
    // Enable planes 0, 2, 7; set planes 2 and 7 to CULL (bits 8 and 28 in opWord!)
    checkBool("nvC797EmitUserClipAndProvokingVertex encodes plane i CULL at bit i*4 & FIRST provoking vertex",
              nvC797EmitUserClipAndProvokingVertex(&s, 0x85u, 0x84u, NV_C797_PROVOKING_FIRST) == NV_GSP_RM610_OK &&
              s.count == 6u && s.push[1] == 0x85u &&
              s.push[3] == ((1u << 8) | (1u << 28)) && s.push[5] == NV_C797_PROVOKING_FIRST);

    // 11. Out-of-range plane masks (>0xff) or provokingVertex (>1) refused!
    checkBool("plane mask >0xff or provokingVertex >1 refused",
              nvC797EmitUserClipAndProvokingVertex(&s, 0x100u, 0u, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitUserClipAndProvokingVertex(&s, 0xffu, 0x100u, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitUserClipAndProvokingVertex(&s, 0xffu, 0u, 2u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 12. Provoking vertex LAST accepted cleanly.
    nvAmpere3dStreamReset(&s);
    checkBool("provoking vertex LAST encodes 1 cleanly",
              nvC797EmitUserClipAndProvokingVertex(&s, 0u, 0u, NV_C797_PROVOKING_LAST) == NV_GSP_RM610_OK &&
              s.push[3] == 0u && s.push[5] == NV_C797_PROVOKING_LAST);

    // 13. All 4 Stream-Out buffer slots (0..3) map to exact 32-byte & 16-byte hardware strides!
    checkBool("Stream-Out slot 0..3 method addresses match clc797.h 32B & 16B strides",
              NV_C797_SET_SO_BUF_ENABLE(0u) == 0x0380u && NV_C797_SET_SO_BUF_ENABLE(3u) == 0x03e0u &&
              NV_C797_SET_SO_CTRL_STREAM(0u) == 0x0700u && NV_C797_SET_SO_CTRL_STREAM(3u) == 0x0730u);

    // 14. Stream overflow returns ERR_SIZE cleanly!
    s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 3u;
    checkBool("stream overflow returns ERR_SIZE for 10-dword tessellation packet",
              nvC797EmitTessellationConfig(&s, &tc) == NV_GSP_RM610_ERR_SIZE);

    // 15. End-to-end fenced execution of Tessellation + Stream-Out + LMEM + Clip/Cull on GR0!
    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x505u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    TessHwSim hw; const auto io = hw.io(); const auto tm = hw.timing(); const auto bd = TessHwSim::budget();
    nvAmpere3dStreamReset(&s);
    nvC797EmitTessellationConfig(&s, &tc);
    nvC797EmitStreamOutBuffer(&s, &sb);
    nvC797EmitStreamOutputEnable(&s, true);
    nvC797EmitShaderLocalMemory3d(&s, 0x01000000u, 0x001600000000ull, 0x00100000ull, 2048u);
    nvC797EmitUserClipAndProvokingVertex(&s, 0x0fu, 0x0cu, NV_C797_PROVOKING_FIRST);
    const NVU32 bodyCount = s.count;
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("full Tess+StreamOut+LMEM+ClipCull stream executes fenced on GR0 & retires fence 1",
              nvAmpere3dSubmitStreamAndWait610(&ch3d, &st, &io, &tm, &bd, &s,
                                               0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == bodyCount + NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 16. >40-bit Stream-Out VA refused!
    badSb = sb; badSb.gpuVa = (1ull << 40);
    checkBool(">40-bit Stream-Out buffer VA refused",
              nvC797EmitStreamOutBuffer(&s, &badSb) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. >40-bit Shader Local Memory VA refused!
    checkBool(">40-bit Shader Local Memory VA refused",
              nvC797EmitShaderLocalMemory3d(&s, 0u, (1ull << 40), 4096ull, 256u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. Stream-Out streamSelect > 3 or componentCount > 128 refused!
    badSb = sb; badSb.streamSelect = 4u;
    const bool badSel = nvC797EmitStreamOutBuffer(&s, &badSb) == NV_GSP_RM610_ERR_ARGUMENT;
    badSb = sb; badSb.componentCount = 129u; badSb.strideBytes = 516u;
    const bool badComp = nvC797EmitStreamOutBuffer(&s, &badSb) == NV_GSP_RM610_ERR_ARGUMENT;
    checkBool("Stream-Out streamSelect > 3 or componentCount > 128 refused", badSel && badComp);

    // 19. Default per-warp bytes >= 2^26 (64 MiB/warp hardware field max) refused!
    checkBool("per-warp LMEM size >= 2^26 refused",
              nvC797EmitShaderLocalMemory3d(&s, 0u, 0x001600000000ull, 0x08000000ull, 1u << 26) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Null pointers refused across all 5 Tess/StreamOut/LMEM/Clip emitters!
    checkBool("null pointers refused across all Tess/StreamOut/LMEM/Clip emitters",
              nvC797EmitTessellationConfig(nullptr, &tc) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitTessellationConfig(&s, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitStreamOutBuffer(nullptr, &sb) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitStreamOutBuffer(&s, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitStreamOutputEnable(nullptr, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitShaderLocalMemory3d(nullptr, 0u, 0x10000000ull, 4096ull, 256u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitUserClipAndProvokingVertex(nullptr, 0u, 0u, 0u) == NV_GSP_RM610_ERR_ARGUMENT);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
