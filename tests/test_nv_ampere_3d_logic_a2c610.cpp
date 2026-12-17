// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpere3dLogicA2c610.hpp:
//   - All 16 hardware Color Logic Ops (0x1500 CLEAR .. 0x150F SET) + out-of-range refusal
//   - MSAA Alpha-To-Coverage dither footprints (1X1/2X2/1X1_VIRTUAL) & override flags
//   - Unified Atomic 3D (0xC797) -> PRIME 2D (0x902D) Blocklinear RGBA8 -> Linear BGRA8
//     resolve composer (with ROP WFI + L1/L2 tex cache invalidation + overlap refusal)
//   - Full end-to-end fenced execution on GR0 stream!
#include "NVAmpere3dLogicA2c610.hpp"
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

struct LogicA2cHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<LogicA2cHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<LogicA2cHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<LogicA2cHwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<LogicA2cHwSim *>(c);
        if (s.lastPush.size() >= 7u) {
            s.sem = s.lastPush[s.lastPush.size() - 2u];
            s.gpGet = s.gpPut;
        }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<LogicA2cHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<LogicA2cHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

int main()
{
    NVAmpere3dStream610 s = {};

    // 1. All 16 hardware Logic Ops (0x1500..0x150F) accepted cleanly!
    bool all16Ok = true;
    for (NVU32 op = NV_C797_LOGIC_OP_CLEAR; op <= NV_C797_LOGIC_OP_SET; ++op) {
        nvAmpere3dStreamReset(&s);
        if (nvC797EmitLogicOp(&s, true, op) != NV_GSP_RM610_OK || s.count != 3u ||
            s.push[1] != 1u || s.push[2] != op)
            all16Ok = false;
    }
    checkBool("all 16 hardware Color Logic Ops (0x1500..0x150F) emit 3 dwords accurately", all16Ok);

    // 2. Disabled Logic Op emits enable=0 cleanly.
    nvAmpere3dStreamReset(&s);
    checkBool("disabled Logic Op emits enable=0 & COPY func",
              nvC797EmitLogicOp(&s, false, NV_C797_LOGIC_OP_COPY) == NV_GSP_RM610_OK &&
              s.push[1] == 0u && s.push[2] == NV_C797_LOGIC_OP_COPY);

    // 3. Out-of-range Logic Op (<0x1500 or >0x150F) refused!
    checkBool("out-of-range Logic Op (<0x1500 or >0x150F) refused",
              nvC797EmitLogicOp(&s, true, 0x14ffu) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitLogicOp(&s, true, 0x1510u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 4. MSAA Alpha-To-Coverage 2x2 dither + AA + PS_SAMPLE_MASK qualifiers (4 dwords).
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitAlphaToCoverage encodes 2x2 dither & both override qualifiers (4 dwords)",
              nvC797EmitAlphaToCoverage(&s, NV_C797_A2C_DITHER_2X2, true, true) == NV_GSP_RM610_OK &&
              s.count == 4u && s.push[1] == NV_C797_A2C_DITHER_2X2 && s.push[3] == 3u);

    // 5. All 3 valid A2C dither footprints accepted; >2 refused!
    nvAmpere3dStreamReset(&s);
    checkBool("all 3 A2C dither modes (0/1/2) accepted & >2 refused",
              nvC797EmitAlphaToCoverage(&s, NV_C797_A2C_DITHER_1X1, false, false) == NV_GSP_RM610_OK &&
              nvC797EmitAlphaToCoverage(&s, NV_C797_A2C_DITHER_1X1_VIRTUAL, true, false) == NV_GSP_RM610_OK &&
              nvC797EmitAlphaToCoverage(&s, 3u, true, true) == NV_GSP_RM610_ERR_ARGUMENT);

    // 6. Atomic 3D Blocklinear RGBA8 -> PRIME Linear BGRA8 resolve emits exact 49 dwords!
    NVFermi2dSurface610 srcRt = {};
    srcRt.gpuVa = 0x001200000000ull; srcRt.width = 1920u; srcRt.height = 1080u;
    srcRt.format = NV_902D_FMT_A8B8G8R8; srcRt.blocklinear = true;
    srcRt.blockHeightLog2 = 4u; srcRt.depth = 1u;

    NVFermi2dSurface610 dstPrime = {};
    dstPrime.gpuVa = 0x001300000000ull; dstPrime.width = 1920u; dstPrime.height = 1080u;
    dstPrime.pitchBytes = 1920u * 4u; dstPrime.format = NV_902D_FMT_A8R8G8B8;
    dstPrime.blocklinear = false; dstPrime.depth = 1u;

    nvAmpere3dStreamReset(&s);
    checkBool("nvAmpereEmit3dToPrime2dResolve610 emits exact 49 dwords (3D WFI + 0x902D bind/dst/src+inv/blit + 2D WFI)",
              nvAmpereEmit3dToPrime2dResolve610(&s, &srcRt, &dstPrime, false) == NV_GSP_RM610_OK &&
              s.count == 49u &&
              s.push[0] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_WAIT_FOR_IDLE, 1u) &&
              s.push[47] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_WAIT_FOR_IDLE, 1u));

    // 7. PRIME destination MUST be Linear (blocklinear destination refused!).
    NVFermi2dSurface610 badDst = dstPrime; badDst.blocklinear = true; badDst.blockHeightLog2 = 4u;
    checkBool("blocklinear PRIME destination refused cleanly",
              nvAmpereEmit3dToPrime2dResolve610(&s, &srcRt, &badDst, false) == NV_GSP_RM610_ERR_ARGUMENT);

    // 8. PRIME destination MUST be BGRA8 (A8R8G8B8; RGBA8 destination refused!).
    badDst = dstPrime; badDst.format = NV_902D_FMT_A8B8G8R8;
    checkBool("non-BGRA8 PRIME destination refused cleanly",
              nvAmpereEmit3dToPrime2dResolve610(&s, &srcRt, &badDst, false) == NV_GSP_RM610_ERR_ARGUMENT);

    // 9. Overlapping 3D RT & PRIME destination GPU VA rejected cleanly!
    NVFermi2dSurface610 ovDst = dstPrime; ovDst.gpuVa = srcRt.gpuVa + 0x10000ull;
    checkBool("overlapping 3D RT and PRIME destination GPU VA rejected cleanly",
              nvAmpereEmit3dToPrime2dResolve610(&s, &srcRt, &ovDst, false) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. Scaled resolve (720p Blocklinear FP16 3D RT -> 1080p Linear BGRA8 PRIME) with bilinear filter!
    NVFermi2dSurface610 src720Fp16 = {};
    src720Fp16.gpuVa = 0x001400000000ull; src720Fp16.width = 1280u; src720Fp16.height = 720u;
    src720Fp16.format = NV_902D_FMT_RF16_GF16_BF16_AF16; src720Fp16.blocklinear = true;
    src720Fp16.blockHeightLog2 = 4u; src720Fp16.depth = 1u;
    nvAmpere3dStreamReset(&s);
    checkBool("720p Blocklinear RGBA16F -> 1080p Linear BGRA8 bilinear PRIME resolve succeeds (49 dwords)",
              nvAmpereEmit3dToPrime2dResolve610(&s, &src720Fp16, &dstPrime, true) == NV_GSP_RM610_OK &&
              s.count == 49u);

    // 11. Linear RGBA8 3D RT -> Linear BGRA8 PRIME resolve also succeeds cleanly!
    NVFermi2dSurface610 srcLin = dstPrime; srcLin.gpuVa = 0x001500000000ull; srcLin.format = NV_902D_FMT_A8B8G8R8;
    nvAmpere3dStreamReset(&s);
    checkBool("Linear RGBA8 -> Linear BGRA8 PRIME resolve succeeds (49 dwords)",
              nvAmpereEmit3dToPrime2dResolve610(&s, &srcLin, &dstPrime, false) == NV_GSP_RM610_OK &&
              s.count == 49u);

    // 12. Overlapping linear-to-linear VA also rejected cleanly!
    ovDst = dstPrime; ovDst.gpuVa = srcLin.gpuVa + 4096ull;
    checkBool("overlapping Linear src and dst VA rejected cleanly",
              nvAmpereEmit3dToPrime2dResolve610(&s, &srcLin, &ovDst, false) == NV_GSP_RM610_ERR_ARGUMENT);

    // 13. Stream overflow refuses 49-dword resolve cleanly with ERR_SIZE!
    nvAmpere3dStreamReset(&s);
    s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 20u;
    checkBool("stream overflow returns ERR_SIZE for 49-dword resolve",
              nvAmpereEmit3dToPrime2dResolve610(&s, &srcRt, &dstPrime, false) == NV_GSP_RM610_ERR_SIZE);

    // 14. End-to-end atomic multi-engine GR0 submission: 3D Clear + LogicOp + A2C + 0x902D PRIME Resolve!
    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x506u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    LogicA2cHwSim hw; const auto io = hw.io(); const auto tm = hw.timing(); const auto bd = LogicA2cHwSim::budget();
    nvAmpere3dStreamReset(&s);
    nvC797EmitLogicOp(&s, true, NV_C797_LOGIC_OP_XOR);
    nvC797EmitAlphaToCoverage(&s, NV_C797_A2C_DITHER_2X2, true, true);
    nvAmpereEmit3dToPrime2dResolve610(&s, &srcRt, &dstPrime, false);
    const NVU32 bodyCount = s.count;
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("atomic 0xC797 (LogicOp+A2C) -> 0x902D PRIME BGRA8 resolve executes & retires fence 1",
              nvAmpere3dSubmitStreamAndWait610(&ch3d, &st, &io, &tm, &bd, &s,
                                               0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == bodyCount + NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 15. Verify L1+L2 texture data cache invalidation (0x0240 = 2) is inside the emitted resolve stream!
    bool sawTexInv = false;
    const NVU32 invHdr = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_INVALIDATE_TEXTURE_DATA_CACHE, 1u);
    for (size_t i = 0u; i + 1u < hw.lastPush.size(); ++i) {
        if (hw.lastPush[i] == invHdr && hw.lastPush[i + 1u] == NV_902D_INV_TEX_CACHE_L1_AND_L2)
            sawTexInv = true;
    }
    checkBool("atomic resolve stream explicitly emits 0x902D L1+L2 texture cache invalidation", sawTexInv);

    // 16. Verify 0xC797 WAIT_FOR_IDLE precedes 0x902D SET_OBJECT in the submitted pushbuffer!
    size_t pos3dWfi = 9999u, pos2dObj = 9999u;
    const NVU32 hdr3dWfi = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_WAIT_FOR_IDLE, 1u);
    const NVU32 hdr2dObj = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_SET_OBJECT, 1u);
    for (size_t i = 0u; i < hw.lastPush.size(); ++i) {
        if (pos3dWfi == 9999u && hw.lastPush[i] == hdr3dWfi) pos3dWfi = i;
        if (pos2dObj == 9999u && hw.lastPush[i] == hdr2dObj) pos2dObj = i;
    }
    checkBool("0xC797 WAIT_FOR_IDLE strictly precedes 0x902D SET_OBJECT", pos3dWfi < pos2dObj && pos2dObj < hw.lastPush.size());

    // 17. Invalid source surface (misaligned blocklinear VA) rejected by resolve!
    NVFermi2dSurface610 badSrc = srcRt; badSrc.gpuVa = 0x001200000100ull;
    nvAmpere3dStreamReset(&s);
    checkBool("misaligned blocklinear source surface refused by resolve",
              nvAmpereEmit3dToPrime2dResolve610(&s, &badSrc, &dstPrime, false) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. LogicOp stream overflow returns ERR_SIZE cleanly!
    s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 1u;
    checkBool("LogicOp stream overflow returns ERR_SIZE cleanly",
              nvC797EmitLogicOp(&s, true, NV_C797_LOGIC_OP_COPY) == NV_GSP_RM610_ERR_SIZE);

    // 19. AlphaToCoverage stream overflow returns ERR_SIZE cleanly!
    checkBool("AlphaToCoverage stream overflow returns ERR_SIZE cleanly",
              nvC797EmitAlphaToCoverage(&s, NV_C797_A2C_DITHER_1X1, false, false) == NV_GSP_RM610_ERR_SIZE);

    // 20. Null pointers refused across all 3 functions!
    checkBool("null pointers refused cleanly across LogicOp, A2C & 3D->PRIME resolve",
              nvC797EmitLogicOp(nullptr, true, NV_C797_LOGIC_OP_COPY) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitAlphaToCoverage(nullptr, NV_C797_A2C_DITHER_1X1, false, false) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpereEmit3dToPrime2dResolve610(nullptr, &srcRt, &dstPrime, false) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpereEmit3dToPrime2dResolve610(&s, nullptr, &dstPrime, false) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpereEmit3dToPrime2dResolve610(&s, &srcRt, nullptr, false) == NV_GSP_RM610_ERR_ARGUMENT);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
