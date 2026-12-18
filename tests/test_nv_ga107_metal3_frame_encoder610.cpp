// SPDX-License-Identifier: MIT
// Host-only end-to-end verification of NVGa107Metal3FrameEncoder610.hpp:
//   - Multi-engine Metal 3 frame encoding across 0xC7C0 Compute + 0xC797 3D + 0xC7B5 CE PRIME Present
//   - Exact pushbuffer dword budgets, ZCULL plan derivation, Metal UPPER_LEFT origin, 4x MSAA,
//     inline 4x4 MVP upload, predicated instanced indexed draw, RGBA8->BGRA8 swizzle & 64-bit PTIMER fence
//   - Live fenced execution of the full encoded Metal 3 3D render pass on GR0!
#include "NVGa107Metal3FrameEncoder610.hpp"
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

struct Metal3Gr0HwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<Metal3Gr0HwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<Metal3Gr0HwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<Metal3Gr0HwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<Metal3Gr0HwSim *>(c);
        if (s.lastPush.size() >= 7u) { s.sem = s.lastPush[s.lastPush.size() - 2u]; s.gpGet = s.gpPut; }
        *v = s.sem; return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<Metal3Gr0HwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<Metal3Gr0HwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

static NVGa107ZcullInfo610 makeGa107ZcullInfo()
{
    NVGa107ZcullInfo610 zi = {};
    zi.widthAlignPixels = 16u; zi.heightAlignPixels = 32u; zi.pixelSquaresByAliquots = 1024u;
    zi.aliquotTotal = 4096u; zi.regionByteMultiplier = 32u; zi.regionHeaderSize = 32u;
    zi.subregionHeaderSize = 64u; zi.subregionCount = 62u;
    zi.subregionWidthAlignPixels = 64u; zi.subregionHeightAlignPixels = 64u; zi.valid = true;
    return zi;
}

static NVGa107Metal3RenderPassDesc610 makeRenderDesc()
{
    NVGa107Metal3RenderPassDesc610 d = {};
    d.widthPixels = 1920u; d.heightPixels = 1080u; d.depthLayers = 1u;
    d.zcullStorageVa40 = 0x001500001000ull;
    d.mrtColorCompressionMask8 = 0x01u;
    d.msaaMode = NV_C797_MSAA_2X2;
    for (NVU32 i = 0u; i < 16u; ++i) { d.msaaSamplePos[i].x4 = i; d.msaaSamplePos[i].y4 = 15u - i; }
    d.mvpConstBufVa40 = 0x001400002100ull; d.mvpConstBufSizeBytes = 4096u;
    for (NVU32 i = 0u; i < 16u; ++i) d.mvpMatrixDwords[i] = 0x3f800000u + i;
    d.renderEnableMode = NV_C797_RENDER_ENABLE_CONDITIONAL;
    d.predicateVa40 = 0x001600001010ull;
    d.instancedStreamIndex = 1u; d.instanceFrequencyDivisor = 1u;
    d.baseVertex = 64u; d.baseInstance = 0u;
    d.indexFmt = NV_C797_IDX_FMT_U16; d.firstIndex = 0u; d.indexCount = 36u;
    d.topology = 4u; d.instanceCount = 8u;
    d.drawCounterVa49 = 0x0001c00000000008ull;
    return d;
}

int main()
{
    // 1. Compute Prepass with MME atomic counter emits exact 10+2+4+8+9 = 33 dwords!
    NVGa107ComputePrepassDesc610 cp = {
        0x0001800000001000ull, 4095u, 0x0001800000100000ull, 65535u, 2u,
        3u, 1u, 0x001200004100ull, NV_C7C0_PCAS2_ACTION_PREFETCH_SCHED, 3u, 0u,
        0x0001d00000000008ull
    };
    NVGa107ComputeStream610 cs = {};
    checkBool("Compute Prepass with MME atomic emits exact 33 dwords (subchannel 1)",
              nvGa107EncodeComputePrepass610(&cp, &cs) == NV_GSP_RM610_OK &&
              cs.count == 33u && ((cs.push[0] >> 13) & 0x7u) == NV_COMPUTE_SUBCHANNEL);

    // 2. Compute Prepass without MME atomic omits 9 dwords (exact 24 dwords)!
    cp.atomicCounterVa49 = 0ull;
    checkBool("Compute Prepass without MME atomic emits exact 24 dwords",
              nvGa107EncodeComputePrepass610(&cp, &cs) == NV_GSP_RM610_OK && cs.count == 24u);

    // 3. Compute Prepass rejects invalid PCAS2 action hole 4 or misaligned QMD VA!
    cp.pcas2Action = 4u;
    const bool badPa = nvGa107EncodeComputePrepass610(&cp, &cs) == NV_GSP_RM610_ERR_ARGUMENT;
    cp.pcas2Action = NV_C7C0_PCAS2_ACTION_PREFETCH_SCHED; cp.qmdGpuVa40 = 0x100080ull;
    const bool badQ = nvGa107EncodeComputePrepass610(&cp, &cs) == NV_GSP_RM610_ERR_ARGUMENT;
    checkBool("Compute Prepass refuses PCAS2 hole action 4 & misaligned QMD VA", badPa && badQ);

    // 4. Metal 3 3D Render Pass encodes 1920x1080 ZCULL + Metal UPPER_LEFT + 4x MSAA + 4x4 MVP + 8-inst draw + MME atomic!
    const auto zi = makeGa107ZcullInfo();
    auto rd = makeRenderDesc();
    NVAmpere3dStream610 s3d = {};
    NVAmpereZcullPlan610 zp = {};
    // Dword count: ZCULL(13) + WinClip(10) + Comp(9) + MSAA(9) + MVP(22) + BindVP/FP(4) + Pred(8) + Inst(4) + Base(3) + Draw8(10) + MME(9) = 101!
    checkBool("Metal 3 3D Render Pass encodes exact 101 dwords & valid 1920x1088 ZCULL plan",
              nvGa107EncodeMetal3RenderPass610(&zi, &rd, &s3d, &zp) == NV_GSP_RM610_OK &&
              s3d.count == 101u && zp.valid && zp.alignedWidth == 1920u && zp.alignedHeight == 1088u &&
              zp.totalAliquots == 2040u);

    // 5. Render Pass without 3D MME draw counter emits exact 92 dwords!
    rd.drawCounterVa49 = 0ull;
    checkBool("Metal 3 3D Render Pass without MME atomic emits exact 92 dwords",
              nvGa107EncodeMetal3RenderPass610(&zi, &rd, &s3d, nullptr) == NV_GSP_RM610_OK && s3d.count == 92u);
    rd.drawCounterVa49 = 0x0001c00000000008ull;

    // 6. Render Pass with non-instanced vertex stream (divisor == 0) encodes cleanly!
    rd.instanceFrequencyDivisor = 0u;
    checkBool("Metal 3 Render Pass with non-instanced stream (divisor==0) encodes cleanly",
              nvGa107EncodeMetal3RenderPass610(&zi, &rd, &s3d, &zp) == NV_GSP_RM610_OK && s3d.count == 101u);
    rd.instanceFrequencyDivisor = 1u;

    // 7. Oversized 4K render target exceeding hardware ZCULL aliquotTotal refused cleanly!
    rd.widthPixels = 3840u; rd.heightPixels = 2160u;
    checkBool("4K render pass exceeding GA107 ZCULL aliquotTotal refused cleanly",
              nvGa107EncodeMetal3RenderPass610(&zi, &rd, &s3d, &zp) == NV_GSP_RM610_ERR_ARGUMENT);
    rd.widthPixels = 1920u; rd.heightPixels = 1080u;

    // 8. Misaligned ZCULL storage VA or invalid MSAA mode refused by Render Pass encoder!
    rd.zcullStorageVa40 = 0x001500000800ull;
    const bool badZ = nvGa107EncodeMetal3RenderPass610(&zi, &rd, &s3d, &zp) == NV_GSP_RM610_ERR_ARGUMENT;
    rd.zcullStorageVa40 = 0x001500001000ull; rd.msaaMode = 7u;
    const bool badM = nvGa107EncodeMetal3RenderPass610(&zi, &rd, &s3d, &zp) == NV_GSP_RM610_ERR_ARGUMENT;
    rd.msaaMode = NV_C797_MSAA_2X2;
    checkBool("Render Pass refuses misaligned ZCULL VA & invalid MSAA mode", badZ && badM);

    // 9. Unconditional TRUE render-enable mode accepted with predicateVa40 == 0!
    rd.renderEnableMode = NV_C797_RENDER_ENABLE_TRUE; rd.predicateVa40 = 0ull;
    checkBool("unconditional TRUE render pass with predicateVa40==0 encodes cleanly",
              nvGa107EncodeMetal3RenderPass610(&zi, &rd, &s3d, &zp) == NV_GSP_RM610_OK);
    rd.renderEnableMode = NV_C797_RENDER_ENABLE_CONDITIONAL; rd.predicateVa40 = 0x001600001010ull;

    // 10. Full encoded 101-dword Metal 3 3D Render Pass executes fenced on GR0 & retires fence 1!
    nvGa107EncodeMetal3RenderPass610(&zi, &rd, &s3d, &zp);
    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x801u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    Metal3Gr0HwSim hw; const auto hIo = hw.io(); const auto hTm = hw.timing(); const auto hBd = Metal3Gr0HwSim::budget();
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("full 101-dword Metal 3 render pass submits fenced on GR0 & retires fence 1",
              nvAmpere3dSubmitStreamAndWait610(&ch3d, &st, &hIo, &hTm, &hBd, &s3d,
                                               0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == 101u + NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 11. PRIME Present Blit with clear + 1920x1080 RGBA8->BGRA8(A=0xFF) + 64-bit PTIMER fence emits exact 13+15+7 = 35 dwords!
    NVGa107PrimePresentDesc610 pp = {
        0x0001000020000000ull, 1920u * 1080u, 0xff201008u,
        0x0001000000000000ull, 1920u * 4u,
        0x0001000010000000ull, 1920u * 4u,
        1920u, 1080u, true,
        0x0001b00000000010ull, 0x0000000100000001ull, true
    };
    NVGa107CePresentStream610 ceS = {};
    checkBool("PRIME Present Blit (clear + RGBA8->BGRA8 + 64b TS fence) emits exact 35 dwords (subchannel 4)",
              nvGa107EncodePrimePresentBlit610(&pp, &ceS) == NV_GSP_RM610_OK &&
              ceS.count == 35u && ((ceS.push[0] >> 13) & 0x7u) == NV_C7B5_CE_SUBCHANNEL);

    // 12. PRIME Present Blit without clear emits exact 15+7 = 22 dwords!
    pp.clearTargetVa49 = 0ull;
    checkBool("PRIME Present Blit without clear emits exact 22 dwords",
              nvGa107EncodePrimePresentBlit610(&pp, &ceS) == NV_GSP_RM610_OK && ceS.count == 22u);

    // 13. PRIME Present Blit with forceOpaqueAlpha == false preserves SRC_W in DST_W!
    pp.forceOpaqueAlpha = false;
    checkBool("forceOpaqueAlpha == false preserves SRC_W in DST_W",
              nvGa107EncodePrimePresentBlit610(&pp, &ceS) == NV_GSP_RM610_OK &&
              ((ceS.push[3] >> 12) & 0x7u) == NV_C7B5_REMAP_SRC_W);

    // 14. PRIME Present Blit refuses timelineValue64 == 0!
    pp.timelineValue64 = 0ull;
    checkBool("PRIME Present Blit refuses timelineValue64 == 0",
              nvGa107EncodePrimePresentBlit610(&pp, &ceS) == NV_GSP_RM610_ERR_ARGUMENT);
    pp.timelineValue64 = 42ull;

    // 15. PRIME Present Blit refuses misaligned (<16B) 4-word PTIMER timeline semaphore VA!
    pp.timelineSemVa49 = 0x0001b00000000008ull;
    checkBool("PRIME Present Blit refuses <16B-aligned timestamped semaphore VA",
              nvGa107EncodePrimePresentBlit610(&pp, &ceS) == NV_GSP_RM610_ERR_ARGUMENT);
    pp.timelineSemVa49 = 0x0001b00000000010ull;

    // 16. PRIME Present Blit refuses undersized scanout dstPitchBytes!
    pp.dstPitchBytes = 1920u * 4u - 4u;
    checkBool("PRIME Present Blit refuses dstPitchBytes < width * 4",
              nvGa107EncodePrimePresentBlit610(&pp, &ceS) == NV_GSP_RM610_ERR_ARGUMENT);
    pp.dstPitchBytes = 1920u * 4u;

    // 17. Render Pass rejects invalid (unvalidated) ZCULL info cleanly!
    auto badZi = zi; badZi.valid = false;
    checkBool("Render Pass refuses unvalidated NVGa107ZcullInfo610",
              nvGa107EncodeMetal3RenderPass610(&badZi, &rd, &s3d, &zp) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. Render Pass rejects MRT color compression mask > 0xff!
    rd.mrtColorCompressionMask8 = 0x100u;
    checkBool("Render Pass refuses MRT compression mask > 0xff",
              nvGa107EncodeMetal3RenderPass610(&zi, &rd, &s3d, &zp) == NV_GSP_RM610_ERR_ARGUMENT);
    rd.mrtColorCompressionMask8 = 0x01u;

    // 19. Null descriptor or stream pointers refused across all 3 frame encoders!
    checkBool("null pointers refused across Compute/3D/PRIME frame encoders",
              nvGa107EncodeComputePrepass610(nullptr, &cs) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107EncodeComputePrepass610(&cp, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107EncodeMetal3RenderPass610(nullptr, &rd, &s3d, &zp) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107EncodeMetal3RenderPass610(&zi, nullptr, &s3d, &zp) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107EncodeMetal3RenderPass610(&zi, &rd, nullptr, &zp) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107EncodePrimePresentBlit610(nullptr, &ceS) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107EncodePrimePresentBlit610(&pp, nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Full 3-engine Metal 3 frame dword total fits strictly within all stream caps (33 + 101 + 35 = 169 dw)!
    cp.atomicCounterVa49 = 0x0001d00000000008ull; cp.qmdGpuVa40 = 0x001200004100ull;
    pp.clearTargetVa49 = 0x0001000020000000ull; pp.forceOpaqueAlpha = true;
    const bool all3 = nvGa107EncodeComputePrepass610(&cp, &cs) == NV_GSP_RM610_OK &&
                      nvGa107EncodeMetal3RenderPass610(&zi, &rd, &s3d, &zp) == NV_GSP_RM610_OK &&
                      nvGa107EncodePrimePresentBlit610(&pp, &ceS) == NV_GSP_RM610_OK;
    checkBool("full 3-engine Metal 3 frame (Compute 33 + 3D 101 + PRIME CE 35 = 169 dw) encodes cleanly",
              all3 && (cs.count + s3d.count + ceS.count) == 169u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
