// SPDX-License-Identifier: MIT
// Host-only verification of NVFermi2dBlit610.hpp (FERMI_TWOD_A = 0x902D):
//   - RM_ALLOC of 0x902D child object on GR0 channel
//   - Subchannel 3 binding, SRCCOPY + SAFE_OVERLAP configuration
//   - Linear & Blocklinear (GOB) DST/SRC surface configuration (splitting cleanly
//     around 0x0240 INVALIDATE_TEXTURE_DATA_CACHE!)
//   - Hardware 2D clip rectangle & solid-color rectangle fills
//   - Format-converting 1:1 RGBA8->BGRA8 copy AND 2x bilinear stretch blit (32.32 fixed point)
//   - End-to-end fenced execution on Ampere GR0 stream!
#include "NVFermi2dBlit610.hpp"
#include <cstdio>
#include <cstring>
#include <memory>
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

struct TwoDHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<TwoDHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<TwoDHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<TwoDHwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<TwoDHwSim *>(c);
        if (s.lastPush.size() >= 7u) {
            s.sem = s.lastPush[s.lastPush.size() - 2u];
            s.gpGet = s.gpPut;
        }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<TwoDHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<TwoDHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

static void put32(unsigned char *p, NVU32 v)
{
    p[0] = static_cast<unsigned char>(v & 0xffu); p[1] = static_cast<unsigned char>((v >> 8) & 0xffu);
    p[2] = static_cast<unsigned char>((v >> 16) & 0xffu); p[3] = static_cast<unsigned char>((v >> 24) & 0xffu);
}
static NVU32 get32(const unsigned char *p)
{
    return static_cast<NVU32>(p[0]) | (static_cast<NVU32>(p[1]) << 8) |
           (static_cast<NVU32>(p[2]) << 16) | (static_cast<NVU32>(p[3]) << 24);
}
static std::vector<unsigned char> buildWire(NVU32 fn, NVU32 seq, NVU32 tSeq, NVU32 rpcRes,
                                            const std::vector<unsigned char> &pl)
{
    const NVU32 rpcBytes = 32u + static_cast<NVU32>(pl.size());
    const NVU32 totalBytes = 16u + rpcBytes;
    const NVU32 padded = (totalBytes + 4095u) & ~4095u;
    std::vector<unsigned char> out(padded, 0u);
    put32(out.data() + 0u, 0xc0000001u); put32(out.data() + 4u, 0x2510de7eu);
    put32(out.data() + 12u, tSeq); put32(out.data() + 16u, 0x03000000u);
    put32(out.data() + 20u, 0x43505256u); put32(out.data() + 24u, rpcBytes);
    put32(out.data() + 28u, fn); put32(out.data() + 32u, rpcRes); put32(out.data() + 40u, seq);
    if (!pl.empty()) std::memcpy(out.data() + 48u, pl.data(), pl.size());
    NVU32 csum = 0u;
    for (NVU32 i = 0u; i < ((totalBytes + 7u) & ~7u); i += 4u) csum ^= get32(out.data() + i);
    put32(out.data() + 8u, csum);
    return out;
}

struct TwoDRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u, lastAllocClass = 0u;
    NVGspWprU64 now = 100000ull;
    TwoDRmSim()
    {
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE; comp.stage = NV_GSP_COMPLETION_END;
        comp.clockCalls = 4u; comp.lastClockSample = 99000u; comp.sentRpcCount = 2u;
        comp.txWritePtr = 2u; comp.nextTxTransportSequence = 2u;
        comp.rxMessageCount = (layout.statusQueueBytes - 4096u) / 4096u;
        comp.rxHeaderOffset = 32u; comp.rxEntryOffset = 4096u;
        comp.rxReadPtr = 1u; comp.nextRxTransportSequence = 1u;
        comp.statusLinked = comp.initDoneObserved = comp.initDoneSuccessful = comp.initDoneConsumed = true;
        nvGspRpc610InitFromCompletion(&layout, &comp, &sess);
        put32(shared.data() + layout.commandQueueOffset + 16u, sess.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, sess.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + sess.rxHeaderOffset, gspTxReadPtr);
    }
    void processTx()
    {
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + sess.txEntryOffset + gspTxReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared.data() + firstOff + 24u);
            const NVU32 elems = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elems * 4096u, 0u);
            for (NVU32 e = 0u; e < elems; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % sess.txMessageCount;
                std::memcpy(linear.data() + e * 4096u,
                            shared.data() + layout.commandQueueOffset + sess.txEntryOffset + slot * 4096u, 4096u);
            }
            gspTxReadPtr = (gspTxReadPtr + elems) % sess.txMessageCount;
            put32(shared.data() + layout.statusQueueOffset + sess.rxHeaderOffset, gspTxReadPtr);
            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            std::vector<unsigned char> r(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            lastAllocClass = get32(r.data() + 12u);
            put32(r.data() + 20u, 0u); // status = NV_OK
            const auto raw = buildWire(fn, seq, rxNextTransport++, 0u, r);
            const NVU32 re = static_cast<NVU32>(raw.size()) / 4096u;
            for (NVU32 e = 0u; e < re; ++e) {
                const NVU32 slot = (rxProducer + e) % sess.rxMessageCount;
                std::memcpy(shared.data() + layout.statusQueueOffset + sess.rxEntryOffset + slot * 4096u,
                            raw.data() + e * 4096u, 4096u);
            }
            rxProducer = (rxProducer + re) % sess.rxMessageCount;
            put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        }
    }
    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<TwoDRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<TwoDRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<TwoDRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    // 1. RM_ALLOC allocates FERMI_TWOD_A (0x902D) object cleanly on GR0 channel!
    TwoDRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto rmIo = rm.io(); const auto rmTm = rm.timing(); const auto rmBd = TwoDRmSim::budget();
    checkBool("nvFermi2dAllocObject610 allocates class 0x902D via GSP RM_ALLOC",
              nvFermi2dAllocObject610(&rm.sess, 0xc1d00001u, 0xc1d00020u, 0xc1d0002du,
                                      &rmIo, &rmTm, &rmBd, rm.shared.data(),
                                      static_cast<NVU32>(rm.shared.size()), ws.get()) == NV_GSP_RM610_OK &&
              rm.lastAllocClass == NV_CLASS_FERMI_TWOD_A);

    // 2. Pixel format BPP lookup covers all supported 1/2/4/8/16 BPP formats & refuses unknown.
    checkBool("nvFermi2dFormatBpp returns exact BPP (1/2/4/8/16) and 0 for unknown format",
              nvFermi2dFormatBpp(NV_902D_FMT_Y8) == 1u &&
              nvFermi2dFormatBpp(NV_902D_FMT_R5G6B5) == 2u &&
              nvFermi2dFormatBpp(NV_902D_FMT_A8R8G8B8) == 4u &&
              nvFermi2dFormatBpp(NV_902D_FMT_A8B8G8R8) == 4u &&
              nvFermi2dFormatBpp(NV_902D_FMT_RF16_GF16_BF16_AF16) == 8u &&
              nvFermi2dFormatBpp(NV_902D_FMT_RF32_GF32_BF32_AF32) == 16u &&
              nvFermi2dFormatBpp(0x01u) == 0u);

    // 3. Bind FERMI_TWOD_A onto GR0 subchannel 3 (6 dwords: SET_OBJECT + SRCCOPY + SAFE_OVERLAP).
    NVAmpere3dStream610 s = {};
    nvAmpere3dStreamReset(&s);
    checkBool("nvFermi2dEmitBindObject610 binds 0x902D on subchannel 3 with SRCCOPY & SAFE_OVERLAP",
              nvFermi2dEmitBindObject610(&s) == NV_GSP_RM610_OK && s.count == 6u &&
              s.push[0] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_SET_OBJECT, 1u) &&
              s.push[1] == NV_CLASS_FERMI_TWOD_A && s.push[3] == NV_902D_OP_SRCCOPY && s.push[5] == 1u);

    // 4. Configure Blocklinear RGBA8 source surface (1920x1080, 16-GOB height, L1+L2 tex cache invalidation).
    NVFermi2dSurface610 srcBlk = {};
    srcBlk.gpuVa = 0x001200000000ull; srcBlk.width = 1920u; srcBlk.height = 1080u;
    srcBlk.format = NV_902D_FMT_A8B8G8R8; srcBlk.blocklinear = true;
    srcBlk.blockHeightLog2 = 4u; srcBlk.blockDepthLog2 = 0u; srcBlk.depth = 1u;
    nvAmpere3dStreamReset(&s);
    checkBool("nvFermi2dEmitSetSrcSurface610 splits cleanly around 0x0240 INVALIDATE_TEXTURE_DATA_CACHE (13 dwords)",
              nvFermi2dEmitSetSrcSurface610(&s, &srcBlk, true) == NV_GSP_RM610_OK && s.count == 13u &&
              s.push[0] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_SET_SRC_FORMAT, 4u) &&
              s.push[1] == NV_902D_FMT_A8B8G8R8 && s.push[2] == NV_902D_LAYOUT_BLOCKLINEAR && s.push[3] == (4u << 4) &&
              s.push[5] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_INVALIDATE_TEXTURE_DATA_CACHE, 1u) &&
              s.push[6] == NV_902D_INV_TEX_CACHE_L1_AND_L2 &&
              s.push[7] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_SET_SRC_PITCH, 5u) &&
              s.push[11] == 0x12u && s.push[12] == 0u);

    // 5. Configure Linear BGRA8 destination surface (1920x1080, pitch 7680 B = 64B aligned, 11 dwords).
    NVFermi2dSurface610 dstLin = {};
    dstLin.gpuVa = 0x001300000000ull; dstLin.width = 1920u; dstLin.height = 1080u;
    dstLin.pitchBytes = 1920u * 4u; dstLin.format = NV_902D_FMT_A8R8G8B8;
    dstLin.blocklinear = false; dstLin.depth = 1u;
    nvAmpere3dStreamReset(&s);
    checkBool("nvFermi2dEmitSetDstSurface610 emits 11-dword contiguous 0x0200..0x0224 linear BGRA8 target",
              nvFermi2dEmitSetDstSurface610(&s, &dstLin) == NV_GSP_RM610_OK && s.count == 11u &&
              s.push[1] == NV_902D_FMT_A8R8G8B8 && s.push[2] == NV_902D_LAYOUT_PITCH &&
              s.push[6] == 7680u && s.push[7] == 1920u && s.push[8] == 1080u && s.push[9] == 0x13u);

    // 6. 1:1 Blocklinear RGBA8 -> Linear BGRA8 copy uses CORNER + POINT + duDx=1.0, dvDy=1.0!
    const NVFermi2dBlitRect610 full1to1 = {0u, 0u, 1920u, 1080u, 0u, 0u, 1920u, 1080u, false};
    nvAmpere3dStreamReset(&s);
    checkBool("1:1 format-converting blit encodes ORIGIN_CORNER|POINT and exact 1.0 fixed-point duDx/dvDy",
              nvFermi2dEmitBlitCopyOrScale610(&s, &srcBlk, &dstLin, &full1to1) == NV_GSP_RM610_OK &&
              s.count == 15u &&
              s.push[1] == (NV_902D_SAMPLE_ORIGIN_CORNER | NV_902D_SAMPLE_FILTER_POINT) &&
              s.push[7] == 0u && s.push[8] == 1u &&   // DU_DX = 1.0
              s.push[9] == 0u && s.push[10] == 1u &&  // DV_DY = 1.0
              s.push[11] == 0u && s.push[12] == 0u && s.push[13] == 0u && s.push[14] == 0u);

    // 7. 2x Bilinear upscale (960x540 -> 1920x1080) encodes CENTER|BILINEAR, duDx=0.5 (0x80000000), half-step srcX0=0.25!
    const NVFermi2dBlitRect610 up2x = {0u, 0u, 960u, 540u, 0u, 0u, 1920u, 1080u, true};
    nvAmpere3dStreamReset(&s);
    checkBool("2x bilinear upscale encodes ORIGIN_CENTER|BILINEAR, duDx=0.5, and centered 0.25 src tap",
              nvFermi2dEmitBlitCopyOrScale610(&s, &srcBlk, &dstLin, &up2x) == NV_GSP_RM610_OK &&
              s.push[1] == (NV_902D_SAMPLE_ORIGIN_CENTER | NV_902D_SAMPLE_FILTER_BILINEAR) &&
              s.push[7] == 0x80000000u && s.push[8] == 0u &&  // DU_DX = 0.5
              s.push[9] == 0x80000000u && s.push[10] == 0u && // DV_DY = 0.5
              s.push[11] == 0x40000000u && s.push[12] == 0u && // SRC_X0 = 0.25
              s.push[13] == 0x40000000u && s.push[14] == 0u);  // SRC_Y0 = 0.25

    // 8. 2x Point downscale (1920x1080 -> 960x540) encodes duDx=2.0, dvDy=2.0!
    const NVFermi2dBlitRect610 dn2x = {0u, 0u, 1920u, 1080u, 0u, 0u, 960u, 540u, false};
    nvAmpere3dStreamReset(&s);
    checkBool("2x point downscale encodes exact 2.0 fixed-point duDx & dvDy",
              nvFermi2dEmitBlitCopyOrScale610(&s, &srcBlk, &dstLin, &dn2x) == NV_GSP_RM610_OK &&
              s.push[7] == 0u && s.push[8] == 2u && s.push[9] == 0u && s.push[10] == 2u);

    // 9. Hardware 2D clip rectangle (6 dwords: enable=1 and enable=0).
    nvAmpere3dStreamReset(&s);
    checkBool("nvFermi2dEmitClipRect610 emits 6-dword 0x0280..0x0290 clip enable/disable",
              nvFermi2dEmitClipRect610(&s, true, 16u, 32u, 640u, 480u) == NV_GSP_RM610_OK && s.count == 6u &&
              s.push[1] == 16u && s.push[2] == 32u && s.push[3] == 640u && s.push[4] == 480u && s.push[5] == 1u &&
              nvFermi2dEmitClipRect610(&s, false, 0u, 0u, 0u, 0u) == NV_GSP_RM610_OK && s.count == 12u);

    // 10. Hardware 2D solid rectangle fill (9 dwords: RECTS + format + color + x0/y0/x1/y1).
    nvAmpere3dStreamReset(&s);
    checkBool("nvFermi2dEmitSolidRectFill610 emits 9-dword RECTS fill (x0,y0)->(x0+w,y0+h)",
              nvFermi2dEmitSolidRectFill610(&s, NV_902D_FMT_A8R8G8B8, 0xff112233u, 10u, 20u, 100u, 50u) == NV_GSP_RM610_OK &&
              s.count == 9u && s.push[1] == NV_902D_PRIM_MODE_RECTS &&
              s.push[2] == NV_902D_FMT_A8R8G8B8 && s.push[3] == 0xff112233u &&
              s.push[5] == 10u && s.push[6] == 20u && s.push[7] == 110u && s.push[8] == 70u);

    // 11. Misaligned linear pitch (<64B) or pitch < width*bpp refused!
    NVFermi2dSurface610 badLin = dstLin; badLin.pitchBytes = 1920u * 4u + 4u;
    checkBool("unaligned (<64B) or undersized linear surface pitch refused",
              nvFermi2dEmitSetDstSurface610(&s, &badLin) == NV_GSP_RM610_ERR_ARGUMENT &&
              (badLin.pitchBytes = 1024u, nvFermi2dEmitSetDstSurface610(&s, &badLin) == NV_GSP_RM610_ERR_ARGUMENT));

    // 12. Blocklinear VA misaligned (<512B GOB) or heightLog2 > 5 refused!
    NVFermi2dSurface610 badBlk = srcBlk; badBlk.gpuVa = 0x001200000100ull;
    checkBool("misaligned (<512B) blocklinear VA & heightLog2>5 refused",
              nvFermi2dEmitSetSrcSurface610(&s, &badBlk, false) == NV_GSP_RM610_ERR_ARGUMENT &&
              (badBlk.gpuVa = srcBlk.gpuVa, badBlk.blockHeightLog2 = 6u,
               nvFermi2dEmitSetSrcSurface610(&s, &badBlk, false) == NV_GSP_RM610_ERR_ARGUMENT));

    // 13. Out-of-bounds blit rectangle (srcX+srcW > src.width or dstY+dstH > dst.height) refused!
    const NVFermi2dBlitRect610 oobSrc = {100u, 0u, 1900u, 100u, 0u, 0u, 100u, 100u, false};
    const NVFermi2dBlitRect610 oobDst = {0u, 0u, 100u, 100u, 0u, 1000u, 100u, 100u, false};
    checkBool("out-of-bounds src or dst blit rectangle refused cleanly",
              nvFermi2dEmitBlitCopyOrScale610(&s, &srcBlk, &dstLin, &oobSrc) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvFermi2dEmitBlitCopyOrScale610(&s, &srcBlk, &dstLin, &oobDst) == NV_GSP_RM610_ERR_ARGUMENT);

    // 14. Zero width/height in blit rect or solid fill or enabled clip refused!
    const NVFermi2dBlitRect610 zeroRect = {0u, 0u, 0u, 100u, 0u, 0u, 100u, 100u, false};
    checkBool("zero dimensions refused across blit, solid fill, and enabled clip",
              nvFermi2dEmitBlitCopyOrScale610(&s, &srcBlk, &dstLin, &zeroRect) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvFermi2dEmitSolidRectFill610(&s, NV_902D_FMT_A8R8G8B8, 0u, 0u, 0u, 0u, 10u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvFermi2dEmitClipRect610(&s, true, 0u, 0u, 0u, 10u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Solid fill coordinate overflow (x + w > MAX_SURFACE_DIM) refused!
    checkBool("solid fill coordinate overflow beyond 65536 refused",
              nvFermi2dEmitSolidRectFill610(&s, NV_902D_FMT_A8R8G8B8, 0u, 65000u, 0u, 1000u, 10u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. SRC surface without cache invalidation emits exact 11 dwords.
    nvAmpere3dStreamReset(&s);
    checkBool("nvFermi2dEmitSetSrcSurface610(invalidate=false) emits exact 11 dwords",
              nvFermi2dEmitSetSrcSurface610(&s, &srcBlk, false) == NV_GSP_RM610_OK && s.count == 11u);

    // 17. Layer >= depth refused on surface validation.
    NVFermi2dSurface610 badLayer = dstLin; badLayer.depth = 2u; badLayer.layer = 2u;
    checkBool("layer >= depth refused in nvFermi2dSurfaceValid", !nvFermi2dSurfaceValid(&badLayer));

    // 18. >40-bit VA refused on surface validation.
    NVFermi2dSurface610 hiVa = dstLin; hiVa.gpuVa = (1ull << 40);
    checkBool(">40-bit VA refused in nvFermi2dSurfaceValid", !nvFermi2dSurfaceValid(&hiVa));

    // 19. End-to-end fenced execution of complete 2D pipeline (Bind + Dst + Src + Clip + Fill + Blit) on GR0!
    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x503u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    TwoDHwSim hw; const auto hwIo = hw.io(); const auto hwTm = hw.timing(); const auto hwBd = TwoDHwSim::budget();
    nvAmpere3dStreamReset(&s);
    nvFermi2dEmitBindObject610(&s);
    nvFermi2dEmitSetDstSurface610(&s, &dstLin);
    nvFermi2dEmitSetSrcSurface610(&s, &srcBlk, true);
    nvFermi2dEmitClipRect610(&s, true, 0u, 0u, 1920u, 1080u);
    nvFermi2dEmitSolidRectFill610(&s, NV_902D_FMT_A8R8G8B8, 0xff000000u, 0u, 0u, 1920u, 1080u);
    nvFermi2dEmitBlitCopyOrScale610(&s, &srcBlk, &dstLin, &full1to1);
    const NVU32 bodyCount = s.count;
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("complete 0x902D 2D pipeline executes fenced on GR0 & retires fence 1",
              nvAmpere3dSubmitStreamAndWait610(&ch3d, &st, &hwIo, &hwTm, &hwBd, &s,
                                               0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == bodyCount + NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 20. Null pointer guards across all FERMI_TWOD_A APIs.
    checkBool("null pointers refused across all NVFermi2dBlit610 helpers",
              nvFermi2dAllocObject610(nullptr, 1u, 2u, 3u, &rmIo, &rmTm, &rmBd, rm.shared.data(), 4096u, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvFermi2dEmitBindObject610(nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvFermi2dEmitSetDstSurface610(nullptr, &dstLin) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvFermi2dEmitSetSrcSurface610(nullptr, &srcBlk, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvFermi2dEmitClipRect610(nullptr, true, 0u, 0u, 1u, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvFermi2dEmitSolidRectFill610(nullptr, NV_902D_FMT_A8R8G8B8, 0u, 0u, 0u, 1u, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvFermi2dEmitBlitCopyOrScale610(nullptr, &srcBlk, &dstLin, &full1to1) == NV_GSP_RM610_ERR_ARGUMENT);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
