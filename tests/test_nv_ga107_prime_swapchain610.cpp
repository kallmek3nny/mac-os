// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107PrimeSwapchain610.hpp:
//   - Triple-buffered GDDR6 backbuffer init & distinct-VA / Intel-sink validation
//   - 3 back-to-back async frames submitted with ZERO CPU stalls (3D -> CE GPU timeline chain!)
//   - Chained CE pushbuffer contains exact clc56f WAIT(3D=frameId) -> 0xC7B5 DMA -> SIGNAL(CE=frameId)
//   - 4th acquire paces cleanly on backbuffer[0] retirement & authorizes Tiger Lake flip!
//   - GPU hang during 4th acquire or drain quarantines swapchain cleanly!
#include "NVGa107PrimeSwapchain610.hpp"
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

struct SwapchainHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, hwSem = 0u, doorbells = 0u;
    bool failDoorbell = false;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 500000ull;

    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<SwapchainHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<SwapchainHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<SwapchainHwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v) { *v = static_cast<SwapchainHwSim *>(c)->hwSem; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *c, NVU32, NVU32)
    {
        auto &s = *static_cast<SwapchainHwSim *>(c);
        if (s.failDoorbell) return 1u;
        ++s.doorbells;
        return 0u;
    }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<SwapchainHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<SwapchainHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

static NVGa107SwapchainConfig610 makeConfig()
{
    NVGa107SwapchainConfig610 c = {};
    c.width = 1920u; c.height = 1080u; c.strideBytes = 1920u * 4u;
    c.colorFormat = NV_C797_COLOR_FORMAT_A8R8G8B8;
    c.renderSemGpuVa = 0x0020000000ull;
    c.presentSemGpuVa = 0x0020000010ull;
    c.gpFifoEntries3d = 16u; c.workSubmitToken3d = 0x503u;
    c.gpFifoEntriesCe = 16u; c.workSubmitTokenCe = 0x501u;
    c.intelSink = {0x0000000280000000ull, 8ull * 1024ull * 1024ull,
                   1920u, 1080u, 1920u * 4u, 4u, 0xabcdef1234567890ull, 1u, true};
    for (NVU32 i = 0u; i < 3u; ++i) {
        c.buffers[i].gpuVa = 0x0010000000ull + i * 0x01000000ull;
        c.buffers[i].renderPushVa = 0x0021000000ull + i * 0x1000ull;
        c.buffers[i].renderPushOffset = i * 0x1000u;
        c.buffers[i].presentPushVa = 0x0022000000ull + i * 0x1000ull;
        c.buffers[i].presentPushOffset = i * 0x1000u;
    }
    return c;
}

static NVAmpereTexturedRenderPass610 makePassTemplate()
{
    NVAmpereTexturedRenderPass610 p = {};
    p.rt0 = {0x0010000000ull, 1920u, 1080u, 1920u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8};
    p.depthFunc = NV_C797_DEPTH_FUNC_LEQUAL;
    p.blendSrcCoeff = NV_C797_BLEND_COEFF_ONE; p.blendDstCoeff = NV_C797_BLEND_COEFF_ZERO;
    p.frontFace = NV_C797_FRONT_FACE_CCW; p.cullFace = NV_C797_CULL_FACE_BACK;
    p.vs = {NV_C797_STAGE_VERTEX_B, true, 0x0013000040ull, 32u, NV_C797_BIND_GROUP_VERTEX, 0u};
    p.ps = {NV_C797_STAGE_PIXEL, true, 0x0013001080ull, 48u, NV_C797_BIND_GROUP_PIXEL, 0u};
    p.ticPoolGpuVa = 0x0014000000ull; p.ticMaxIndex = 16u;
    p.tscPoolGpuVa = 0x0014010000ull; p.tscMaxIndex = 16u;
    p.vbGpuVa = 0x0016000000ull; p.vbBytes = 4096ull; p.vbStrideBytes = 32u;
    p.attrCount = 1u;
    p.attrs[0] = {0u, 0u, 0u, NV_C797_ATTR_WIDTH_R32G32B32, NV_C797_ATTR_NUM_FLOAT};
    p.ibGpuVa = 0x0017000000ull; p.ibBytes = 1024ull;
    p.indexSizeCode = NV_C797_INDEX_SIZE_U16;
    p.primitiveOp = NV_C797_BEGIN_OP_TRIANGLES; p.indexCount = 36u;
    return p;
}

int main()
{
    const auto cfg = makeConfig();
    const auto pass = makePassTemplate();
    NVGa107PrimeSwapchain610 sc = {};

    // 1. Initialize triple-buffered swapchain cleanly.
    checkBool("triple-buffered PRIME swapchain initializes cleanly (1920x1080 BGRA8)",
              nvGa107PrimeSwapchainInit610(&sc, &cfg) == NV_SWAP610_OK && sc.initialized &&
              sc.frameBytes == 1920ull * 1080ull * 4ull);

    // 2. Duplicate backbuffer VA, matching render/present semaphores, & mismatched Intel sink rejected!
    NVGa107PrimeSwapchain610 badSc = {};
    auto dupBb = cfg; dupBb.buffers[2].gpuVa = dupBb.buffers[0].gpuVa;
    auto dupSem = cfg; dupSem.presentSemGpuVa = dupSem.renderSemGpuVa;
    auto badSink = cfg; badSink.intelSink.widthPixels = 1280u;
    checkBool("init rejects duplicate backbuffer VA, aliased semaphores, & mismatched Intel sink",
              nvGa107PrimeSwapchainInit610(&badSc, &dupBb) == NV_SWAP610_ERR_ARGUMENT &&
              nvGa107PrimeSwapchainInit610(&badSc, &dupSem) == NV_SWAP610_ERR_ARGUMENT &&
              nvGa107PrimeSwapchainInit610(&badSc, &badSink) == NV_SWAP610_ERR_ARGUMENT);

    // 3. Verify chained CE pushbuffer encoding (WAIT + 0xC7B5 DMA + SIGNAL = 21 dwords!).
    NVU32 ceChain[NV_GA107_SWAPCHAIN_CE_CHAIN_DWORDS] = {};
    checkBool("chained CE PRIME pushbuffer encodes exact 21-dword WAIT -> 0xC7B5 DMA -> SIGNAL",
              nvGa107BuildChainedPrimeCopyPush610(cfg.renderSemGpuVa, cfg.presentSemGpuVa, 7ull,
                                                  cfg.buffers[0].gpuVa, cfg.intelSink.peerDmaAddress,
                                                  1920u * 1080u * 4u, ceChain) &&
              ceChain[3] == 7u &&
              (ceChain[5] & 0x7u) == NV_C56F_SEM_OP_ACQ_STRICT_GEQ &&
              ceChain[14] == NV_GA107_SWAPCHAIN_CE_LAUNCH_FLAGS &&
              ceChain[18] == 7u &&
              (ceChain[20] & 0x7u) == NV_C56F_SEM_OP_RELEASE);

    // 4. Pipeline 3 full 1080p frames (slots 0, 1, 2) with ZERO CPU stalls!
    SwapchainHwSim hw3d, hwCe;
    const auto io3d = hw3d.io(), ioCe = hwCe.io();
    const auto t3d = hw3d.timing(), tCe = hwCe.timing();
    const auto bCe = SwapchainHwSim::budget();

    NVU32 s0 = 99u, s1 = 99u, s2 = 99u;
    NVGa107SwapchainPresentReport610 r0 = {}, r1 = {}, r2 = {};
    checkBool("Frames 1..3 acquire slots 0, 1, 2 & pipeline 3D+CE async with 0 CPU wait stalls!",
              nvGa107PrimeSwapchainAcquire610(&sc, &io3d, &ioCe, &tCe, &bCe, &s0) == NV_SWAP610_OK && s0 == 0u &&
              nvGa107PrimeSwapchainSubmitFrame610(&sc, s0, &pass, &io3d, &t3d, &ioCe, &tCe, &r0) == NV_SWAP610_OK &&
              nvGa107PrimeSwapchainAcquire610(&sc, &io3d, &ioCe, &tCe, &bCe, &s1) == NV_SWAP610_OK && s1 == 1u &&
              nvGa107PrimeSwapchainSubmitFrame610(&sc, s1, &pass, &io3d, &t3d, &ioCe, &tCe, &r1) == NV_SWAP610_OK &&
              nvGa107PrimeSwapchainAcquire610(&sc, &io3d, &ioCe, &tCe, &bCe, &s2) == NV_SWAP610_OK && s2 == 2u &&
              nvGa107PrimeSwapchainSubmitFrame610(&sc, s2, &pass, &io3d, &t3d, &ioCe, &tCe, &r2) == NV_SWAP610_OK &&
              r0.frameId == 1ull && r1.frameId == 2ull && r2.frameId == 3ull &&
              hw3d.doorbells == 3u && hwCe.doorbells == 3u && sc.cpuWaitStalls == 0u &&
              sc.ringCe.tickets[2].waitDependencyValue == 3ull);

    // 5. Submitting to an already in-flight backbuffer slot refused with ERR_BUSY!
    NVGa107SwapchainPresentReport610 rBusy = {};
    checkBool("submitting to an in-flight backbuffer slot returns ERR_BUSY",
              nvGa107PrimeSwapchainSubmitFrame610(&sc, 0u, &pass, &io3d, &t3d, &ioCe, &tCe, &rBusy) == NV_SWAP610_ERR_BUSY);

    // 6. Before CE retires Frame 1, Intel flip authorization is 0!
    NVGspWprU64 authFrame = 99ull;
    checkBool("Intel flip authorization stays 0 while CE offload is still in flight",
              nvGa107PrimeSwapchainPollPresent610(&sc, &io3d, &ioCe, &authFrame) == NV_SWAP610_OK &&
              authFrame == 0ull && sc.framesPresented == 0u);

    // 7. GPU retires Frame 1 on both 3D & CE -> poll authorizes Intel flip for Frame 1 & frees slot 0!
    hw3d.hwSem = 1u; hwCe.hwSem = 1u;
    checkBool("retiring Frame 1 authorizes Intel scanout flip=1 and frees backbuffer slot 0",
              nvGa107PrimeSwapchainPollPresent610(&sc, &io3d, &ioCe, &authFrame) == NV_SWAP610_OK &&
              authFrame == 1ull && sc.framesPresented == 1u && !sc.buffers[0].inFlight &&
              sc.buffers[1].inFlight && sc.buffers[2].inFlight);

    // 8. Frame 4 wraps cleanly back onto slot 0 with 0 stalls!
    NVU32 s3 = 99u;
    NVGa107SwapchainPresentReport610 r3 = {};
    checkBool("Frame 4 wraps cleanly onto reclaimed slot 0 with 0 stalls",
              nvGa107PrimeSwapchainAcquire610(&sc, &io3d, &ioCe, &tCe, &bCe, &s3) == NV_SWAP610_OK && s3 == 0u &&
              nvGa107PrimeSwapchainSubmitFrame610(&sc, s3, &pass, &io3d, &t3d, &ioCe, &tCe, &r3) == NV_SWAP610_OK &&
              r3.frameId == 4ull && sc.framesSubmitted == 4u && sc.cpuWaitStalls == 0u);

    // 9. GPU retires Frames 2..4 -> drain succeeds cleanly with all 3 backbuffers idle!
    hw3d.hwSem = 4u; hwCe.hwSem = 4u;
    checkBool("drain retires Frames 2..4 cleanly with all 3 backbuffers idle & flipAuthorized=4",
              nvGa107PrimeSwapchainDrain610(&sc, &io3d, &ioCe, &tCe, &bCe) == NV_SWAP610_OK &&
              sc.highestRetiredPresentFrameId == 4ull && sc.framesPresented == 4u &&
              !sc.buffers[0].inFlight && !sc.buffers[1].inFlight && !sc.buffers[2].inFlight && !sc.quarantined);

    // 10. Frame 5 submitted -> CE doorbell failure after 3D submit quarantines swapchain conservatively!
    NVU32 s4 = 99u;
    nvGa107PrimeSwapchainAcquire610(&sc, &io3d, &ioCe, &tCe, &bCe, &s4);
    hwCe.failDoorbell = true;
    checkBool("CE doorbell failure after 3D doorbell ring quarantines swapchain conservatively",
              nvGa107PrimeSwapchainSubmitFrame610(&sc, s4, &pass, &io3d, &t3d, &ioCe, &tCe, &r3) == NV_SWAP610_ERR_SUBMIT &&
              sc.quarantined);
    hwCe.failDoorbell = false;

    // 11. Quarantined swapchain refuses future acquire, submit, and drain!
    checkBool("quarantined swapchain refuses future acquire, submit, and drain",
              nvGa107PrimeSwapchainAcquire610(&sc, &io3d, &ioCe, &tCe, &bCe, &s4) == NV_SWAP610_ERR_QUARANTINED &&
              nvGa107PrimeSwapchainSubmitFrame610(&sc, 0u, &pass, &io3d, &t3d, &ioCe, &tCe, &r3) == NV_SWAP610_ERR_QUARANTINED &&
              nvGa107PrimeSwapchainDrain610(&sc, &io3d, &ioCe, &tCe, &bCe) == NV_SWAP610_ERR_QUARANTINED);

    // 12. Timeout when all 3 backbuffers remain hung on CE triggers CPU wait stall -> timeout -> quarantine!
    NVGa107PrimeSwapchain610 stallSc = {};
    nvGa107PrimeSwapchainInit610(&stallSc, &cfg);
    SwapchainHwSim s3d, sCe;
    const auto sio3d = s3d.io(), sioCe = sCe.io();
    const auto st3d = s3d.timing(), stCe = sCe.timing();
    for (NVU32 i = 0u; i < 3u; ++i) {
        NVU32 idx = 0u; NVGa107SwapchainPresentReport610 rr = {};
        nvGa107PrimeSwapchainAcquire610(&stallSc, &sio3d, &sioCe, &stCe, &bCe, &idx);
        nvGa107PrimeSwapchainSubmitFrame610(&stallSc, idx, &pass, &sio3d, &st3d, &sioCe, &stCe, &rr);
    }
    NVU32 idxHang = 0u;
    checkBool("4th acquire with hung CE records cpuWaitStalls=1, times out, & quarantines swapchain",
              nvGa107PrimeSwapchainAcquire610(&stallSc, &sio3d, &sioCe, &stCe, &bCe, &idxHang) == NV_SWAP610_ERR_TIMEOUT &&
              stallSc.cpuWaitStalls == 1u && stallSc.quarantined);

    // 13. Drain on fresh swapchain with 0 frames submitted succeeds immediately!
    NVGa107PrimeSwapchain610 emptySc = {};
    nvGa107PrimeSwapchainInit610(&emptySc, &cfg);
    checkBool("drain on fresh 0-frame swapchain succeeds cleanly",
              nvGa107PrimeSwapchainDrain610(&emptySc, &sio3d, &sioCe, &stCe, &bCe) == NV_SWAP610_OK);

    // 14. Drain timeout on hung Frame 1 quarantines swapchain!
    NVU32 idxOne = 0u; NVGa107SwapchainPresentReport610 rOne = {};
    nvGa107PrimeSwapchainAcquire610(&emptySc, &sio3d, &sioCe, &stCe, &bCe, &idxOne);
    nvGa107PrimeSwapchainSubmitFrame610(&emptySc, idxOne, &pass, &sio3d, &st3d, &sioCe, &stCe, &rOne);
    checkBool("drain timeout on hung Frame 1 returns ERR_TIMEOUT and quarantines swapchain",
              nvGa107PrimeSwapchainDrain610(&emptySc, &sio3d, &sioCe, &stCe, &bCe) == NV_SWAP610_ERR_TIMEOUT &&
              emptySc.quarantined);

    // 15. Uninitialized swapchain refused across acquire/submit/poll/drain.
    NVGa107PrimeSwapchain610 uninit = {};
    checkBool("uninitialized swapchain returns ERR_STATE across acquire/submit/poll/drain",
              nvGa107PrimeSwapchainAcquire610(&uninit, &io3d, &ioCe, &tCe, &bCe, &s0) == NV_SWAP610_ERR_STATE &&
              nvGa107PrimeSwapchainSubmitFrame610(&uninit, 0u, &pass, &io3d, &t3d, &ioCe, &tCe, &r0) == NV_SWAP610_ERR_STATE &&
              nvGa107PrimeSwapchainPollPresent610(&uninit, &io3d, &ioCe, &authFrame) == NV_SWAP610_ERR_STATE &&
              nvGa107PrimeSwapchainDrain610(&uninit, &io3d, &ioCe, &tCe, &bCe) == NV_SWAP610_ERR_STATE);

    // 16. Invalid backbuffer index (>=3) refused with ERR_BUSY.
    NVGa107PrimeSwapchain610 fresh = {};
    nvGa107PrimeSwapchainInit610(&fresh, &cfg);
    checkBool("out-of-range backbuffer index (>=3) refused",
              nvGa107PrimeSwapchainSubmitFrame610(&fresh, 3u, &pass, &io3d, &t3d, &ioCe, &tCe, &r0) == NV_SWAP610_ERR_BUSY);

    // 17. Unaligned semaphore VA (<16B) rejected by init.
    auto badSemAlign = cfg; badSemAlign.renderSemGpuVa += 8u;
    checkBool("unaligned (<16B) timestamped semaphore VA rejected by init",
              nvGa107PrimeSwapchainInit610(&badSc, &badSemAlign) == NV_SWAP610_ERR_ARGUMENT);

    // 18. Unaligned stride (<256B) or undersized Intel sink surface rejected.
    auto badStride = cfg; badStride.strideBytes = 1920u * 4u + 64u; badStride.intelSink.strideBytes = badStride.strideBytes;
    auto smallSink = cfg; smallSink.intelSink.sinkCapacityBytes = 1024ull;
    checkBool("unaligned stride (<256B) and undersized Intel sink rejected",
              nvGa107PrimeSwapchainInit610(&badSc, &badStride) == NV_SWAP610_ERR_ARGUMENT &&
              nvGa107PrimeSwapchainInit610(&badSc, &smallSink) == NV_SWAP610_ERR_ARGUMENT);

    // 19. Null pointers refused cleanly across swapchain APIs.
    checkBool("null pointers refused cleanly across swapchain APIs",
              nvGa107PrimeSwapchainInit610(nullptr, &cfg) == NV_SWAP610_ERR_ARGUMENT &&
              nvGa107PrimeSwapchainAcquire610(&fresh, &io3d, &ioCe, &tCe, &bCe, nullptr) == NV_SWAP610_ERR_ARGUMENT &&
              nvGa107PrimeSwapchainSubmitFrame610(&fresh, 0u, nullptr, &io3d, &t3d, &ioCe, &tCe, &r0) == NV_SWAP610_ERR_ARGUMENT &&
              nvGa107PrimeSwapchainPollPresent610(nullptr, &io3d, &ioCe, &authFrame) == NV_SWAP610_ERR_ARGUMENT &&
              nvGa107PrimeSwapchainDrain610(nullptr, &io3d, &ioCe, &tCe, &bCe) == NV_SWAP610_ERR_ARGUMENT);

    // 20. 3D stream pushbuffer captured on hw3d ends with clc56f 64-bit TIMELINE_SIGNAL(WFI|64BIT|TIMESTAMP)!
    checkBool("captured 3D pushbuffer ends with clc56f 64-bit timestamped TIMELINE_SIGNAL",
              hw3d.lastPush.size() > NV_C56F_TIMELINE_OP_DWORDS &&
              hw3d.lastPush[hw3d.lastPush.size() - 1u] ==
                  (NV_C56F_SEM_OP_RELEASE | NV_C56F_SEM_RELEASE_WFI_BIT |
                   NV_C56F_SEM_PAYLOAD_64BIT_BIT | NV_C56F_SEM_RELEASE_TIMESTAMP_BIT));

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
