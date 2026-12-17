// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107SharedOffload610.hpp:
//   - Pixel/stride/capacity/alignment validation (Tiger Lake 64B stride, BGRA8, 4K peer DMA)
//   - Dry-run pre-peer evaluation (NV_INTEL_COPY_PHASE_PEER_READY, zero IO)
//   - Live 1920x1080 BGRA8 frame offload via 0xC7B5 Copy Engine retiring fence ->
//     proving NV_INTEL_COPY_PHASE_RETIRED_FOR_INTEL and intelFlipAuthorized == true
//   - Stalled offload -> quarantining GA107 source/push/fence slots AND proving
//     NV_INTEL_HANDOFF_PHASE_UNCERTAIN_QUARANTINE with intelFlipAuthorized == false
//   - Event-tracker lockdown/RC blocking offload before hardware IO.
#include "NVGa107SharedOffload610.hpp"
#include <cstdio>
#include <memory>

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

struct OffloadCeHw {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u, targetPayload = 0u;
    NVU32 writes = 0u;
    bool stall = false;
    NVGspWprU64 now = 400000u;

    static NVU32 readUserd(void *ctx, NVU32, NVU32 *v) { *v = static_cast<OffloadCeHw *>(ctx)->gpGet; return 0u; }
    static NVU32 writeUserd(void *ctx, NVU32, NVU32 v) { auto &s = *static_cast<OffloadCeHw *>(ctx); ++s.writes; s.gpPut = v; return 0u; }
    static NVU32 writePush(void *ctx, NVU32, const NVU32 *dw, NVU32 n)
    {
        auto &s = *static_cast<OffloadCeHw *>(ctx);
        ++s.writes;
        if (n == NV_CE_SUBMIT610_FENCED_COPY_DWORDS) s.targetPayload = dw[17];
        return 0u;
    }
    static NVU32 writeGp(void *ctx, NVU32, NVGspWprU64) { ++static_cast<OffloadCeHw *>(ctx)->writes; return 0u; }
    static NVU32 readSem(void *ctx, NVU32 *v)
    {
        auto &s = *static_cast<OffloadCeHw *>(ctx);
        if (!s.stall) { s.sem = s.targetPayload; s.gpGet = s.gpPut; }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *ctx, NVU32, NVU32) { ++static_cast<OffloadCeHw *>(ctx)->writes; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *out) { *out = static_cast<OffloadCeHw *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 us) { static_cast<OffloadCeHw *>(ctx)->now += us; }
    NVGspCeSubmitIo610 io(bool w = true) { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, w}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 16u, 10000000ull}; }
};

static std::unique_ptr<NVGa107GpuRuntime610> makeReadyRuntime()
{
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    NVGspRpc610Session s = {};
    s.active = true;
    s.lastClockSample = 100000u;
    nvGa107RuntimeInit610(rt.get(), &s, 0xcaf00010u);
    rt->coreReady = true;
    rt->virtualMemAllocated = true;
    rt->ceChannelReady = true;
    rt->ceChannel.channelAllocated = rt->ceChannel.copyEngineAllocated = true;
    rt->ceChannel.channelBound = rt->ceChannel.channelScheduled = rt->ceChannel.workSubmitTokenReady = true;
    rt->ceChannel.gpFifoEntries = 64u;
    rt->ceChannel.workSubmitToken = 0x401u;
    rt->ceChannel.readiness.submitReady = true;

    // Slot 0: 1920x1080 BGRA8 render buffer (8 MiB = 8,388,608 > 8,294,400 bytes).
    rt->buffers[0].active = true;
    rt->buffers[0].mapping.gpuVa = 0x0000000400000000ull;
    rt->buffers[0].mapping.length = 8ull * 1024ull * 1024ull;
    // Slot 1: pushbuffer (64 KiB).
    rt->buffers[1].active = true;
    rt->buffers[1].mapping.gpuVa = 0x0000000401000000ull;
    rt->buffers[1].mapping.length = 64ull * 1024ull;
    // Slot 2: tracking semaphore (4 KiB).
    rt->buffers[2].active = true;
    rt->buffers[2].mapping.gpuVa = 0x0000000402000000ull;
    rt->buffers[2].mapping.length = 4096ull;
    return rt;
}

static NVGa107SharedSinkTarget610 make1080pSink()
{
    return {
        0x0000000280000000ull, // 4 KiB-aligned GA107 IOMMU peer DMA address of Intel scanout sink
        8ull * 1024ull * 1024ull,
        1920u, 1080u, 1920u * 4u, 4u,
        0x1111222233334444ull, // allocationToken
        1u,                    // contentGeneration
        true
    };
}

static void testValidationAndGeometry()
{
    const auto sink = make1080pSink();
    NVU32 bytes = 0u;
    checkBool("1920x1080 BGRA8 64B-aligned sink computes exact 8,294,400 bytes",
              nvGa107OffloadComputeFrameBytes610(&sink, &bytes) && bytes == 1920u * 1080u * 4u);

    auto badStride = sink;
    badStride.strideBytes = 1920u * 4u + 4u; // not 64B aligned!
    checkBool("non-64B-aligned linear stride refused",
              !nvGa107OffloadComputeFrameBytes610(&badStride, &bytes));

    auto shortStride = sink;
    shortStride.strideBytes = 1024u;
    checkBool("stride narrower than width*4 refused",
              !nvGa107OffloadComputeFrameBytes610(&shortStride, &bytes));

    auto badBpp = sink;
    badBpp.bytesPerPixel = 2u;
    checkBool("non-BGRA8 bytesPerPixel refused",
              !nvGa107OffloadComputeFrameBytes610(&badBpp, &bytes));

    auto unalignedPeer = sink;
    unalignedPeer.peerDmaAddress |= 0x100u;
    checkBool("unaligned (<4 KiB) peer DMA sink address refused",
              !nvGa107OffloadComputeFrameBytes610(&unalignedPeer, &bytes));

    auto smallCap = sink;
    smallCap.sinkCapacityBytes = 1920u * 1080u * 4u - 4096u;
    checkBool("sink capacity smaller than frameBytes refused",
              !nvGa107OffloadComputeFrameBytes610(&smallCap, &bytes));

    auto noToken = sink;
    noToken.allocationToken = 0ull;
    checkBool("zero allocationToken refused",
              !nvGa107OffloadComputeFrameBytes610(&noToken, &bytes));

    auto noGen = sink;
    noGen.contentGeneration = 0ull;
    checkBool("zero contentGeneration refused",
              !nvGa107OffloadComputeFrameBytes610(&noGen, &bytes));
}

static void testDryLiveStallAndEventGating()
{
    const auto sink = make1080pSink();
    const auto budget = OffloadCeHw::budget();

    // 1. Dry mode (allowWrites=false): zero hardware IO, PEER_READY phase, flip NOT authorized.
    {
        auto rt = makeReadyRuntime();
        OffloadCeHw hw;
        const auto ioDry = hw.io(false);
        const auto timing = hw.timing();
        NVGa107SharedOffloadResult610 res = {};
        checkBool("dry offload returns DISABLED with zero IO and PEER_READY lifetime phase",
                  nvGa107OffloadFrameToIntelSink610(rt.get(), &ioDry, &timing, &budget,
                      0u, 0ull, 1u, 0u, 2u, 0ull, &sink, &res) == NV_RT610_DISABLED &&
                  hw.writes == 0u && res.copyLifetimeVerdict == NV_INTEL_COPY_OK &&
                  res.copyLifetime.phase == NV_INTEL_COPY_PHASE_PEER_READY &&
                  !res.intelFlipAuthorized);
    }

    // 2. Unvalidated peer mapping refused with ERR_STATE.
    {
        auto rt = makeReadyRuntime();
        OffloadCeHw hw;
        const auto io = hw.io(true);
        const auto timing = hw.timing();
        auto unval = sink;
        unval.peerMappingValidated = false;
        NVGa107SharedOffloadResult610 res = {};
        checkBool("unvalidated peer mapping refused with ERR_STATE before IO",
                  nvGa107OffloadFrameToIntelSink610(rt.get(), &io, &timing, &budget,
                      0u, 0ull, 1u, 0u, 2u, 0ull, &unval, &res) == NV_RT610_ERR_STATE &&
                  hw.writes == 0u && !res.intelFlipAuthorized);
    }

    // 3. Live 1920x1080 BGRA8 frame offload -> retired fence -> intelFlipAuthorized == true!
    {
        auto rt = makeReadyRuntime();
        OffloadCeHw hw;
        const auto io = hw.io(true);
        const auto timing = hw.timing();
        NVGa107SharedOffloadResult610 res = {};
        checkBool("live 1080p BGRA8 offload succeeds and authorizes Intel scanout handoff",
                  nvGa107OffloadFrameToIntelSink610(rt.get(), &io, &timing, &budget,
                      0u, 0ull, 1u, 0u, 2u, 0ull, &sink, &res) == NV_RT610_OK &&
                  res.frameBytes == 1920u * 1080u * 4u &&
                  res.ceSubmit.observedFenceValue == 1ull &&
                  res.copyLifetimeVerdict == NV_INTEL_COPY_OK &&
                  res.copyLifetime.phase == NV_INTEL_COPY_PHASE_RETIRED_FOR_INTEL &&
                  res.copyLifetime.completionProven &&
                  res.handoffVerdict == NV_INTEL_HANDOFF_OK &&
                  res.handoff.phase == NV_INTEL_HANDOFF_PHASE_NVIDIA_RETIRED &&
                  res.handoff.intelHandoffAuthorized &&
                  res.handoff.intelMappingMayBegin &&
                  res.intelFlipAuthorized &&
                  !rt->buffers[0].quarantined);

        // Consecutive second frame (contentGeneration = 2, fence = 2)!
        auto frame2 = sink;
        frame2.contentGeneration = 2u;
        NVGa107SharedOffloadResult610 res2 = {};
        checkBool("second consecutive 1080p offload retires fence 2 with generation 2 identity",
                  nvGa107OffloadFrameToIntelSink610(rt.get(), &io, &timing, &budget,
                      0u, 0ull, 1u, 0x100u, 2u, 0ull, &frame2, &res2) == NV_RT610_OK &&
                  res2.ceSubmit.observedFenceValue == 2ull &&
                  res2.handoff.identity.contentGeneration == 2u &&
                  res2.intelFlipAuthorized);

        // Source offset overflowing buffer length refused with ERR_BOUNDS.
        NVGa107SharedOffloadResult610 badOff = {};
        checkBool("source offset exceeding 8 MiB buffer length refused with ERR_BOUNDS",
                  nvGa107OffloadFrameToIntelSink610(rt.get(), &io, &timing, &budget,
                      0u, 512ull * 1024ull, 1u, 0u, 2u, 0ull, &sink, &badOff) == NV_RT610_ERR_BOUNDS &&
                  !badOff.intelFlipAuthorized);
    }

    // 4. Stalled offload -> quarantines slots 0..2 AND evaluates UNCERTAIN_QUARANTINE handoff!
    {
        auto rt = makeReadyRuntime();
        OffloadCeHw hw;
        hw.stall = true;
        const auto io = hw.io(true);
        const auto timing = hw.timing();
        NVGa107SharedOffloadResult610 res = {};
        checkBool("stalled 1080p offload quarantines GA107 buffers AND blocks Intel handoff",
                  nvGa107OffloadFrameToIntelSink610(rt.get(), &io, &timing, &budget,
                      0u, 0ull, 1u, 0u, 2u, 0ull, &sink, &res) == NV_RT610_ERR_SUBMIT &&
                  !res.intelFlipAuthorized &&
                  rt->ceSubmit.faulted &&
                  rt->buffers[0].quarantined && rt->buffers[1].quarantined && rt->buffers[2].quarantined &&
                  res.copyLifetimeVerdict == NV_INTEL_COPY_OK &&
                  res.copyLifetime.phase == NV_INTEL_COPY_PHASE_UNCERTAIN_QUARANTINE &&
                  res.copyLifetime.quarantineSinkBacking &&
                  res.copyLifetime.quarantinePeerMapping &&
                  res.handoffVerdict == NV_INTEL_HANDOFF_OK &&
                  res.handoff.phase == NV_INTEL_HANDOFF_PHASE_UNCERTAIN_QUARANTINE &&
                  !res.handoff.intelHandoffAuthorized &&
                  res.handoff.quarantineSharedBacking &&
                  res.handoff.quarantinePeerMapping);

        // Subsequent offload on quarantined slot immediately refused with ERR_QUARANTINED.
        NVGa107SharedOffloadResult610 res2 = {};
        checkBool("offload on quarantined source buffer refused with ERR_QUARANTINED",
                  nvGa107OffloadFrameToIntelSink610(rt.get(), &io, &timing, &budget,
                      0u, 0ull, 1u, 0u, 2u, 0ull, &sink, &res2) == NV_RT610_ERR_QUARANTINED &&
                  !res2.intelFlipAuthorized);
    }

    // 5. Active GSP lockdown / RC fault blocks offload with ERR_EVENT_BLOCKED before IO.
    {
        auto rt = makeReadyRuntime();
        rt->events.rcFaulted = true;
        OffloadCeHw hw;
        const auto io = hw.io(true);
        const auto timing = hw.timing();
        NVGa107SharedOffloadResult610 res = {};
        checkBool("active RC fault blocks offload with ERR_EVENT_BLOCKED and zero IO",
                  nvGa107OffloadFrameToIntelSink610(rt.get(), &io, &timing, &budget,
                      0u, 0ull, 1u, 0u, 2u, 0ull, &sink, &res) == NV_RT610_ERR_EVENT_BLOCKED &&
                  hw.writes == 0u && !res.intelFlipAuthorized);
    }

    // 6. Edge checks: bad slot index, null output, null target, inactive slot, uninitialized rt.
    {
        auto rt = makeReadyRuntime();
        OffloadCeHw hw;
        const auto io = hw.io(true);
        const auto timing = hw.timing();
        NVGa107SharedOffloadResult610 res = {};
        checkBool("null output pointer returns ERR_ARGUMENT cleanly",
                  nvGa107OffloadFrameToIntelSink610(rt.get(), &io, &timing, &budget,
                      0u, 0ull, 1u, 0u, 2u, 0ull, &sink, nullptr) == NV_RT610_ERR_ARGUMENT);
        checkBool("null target pointer returns ERR_ARGUMENT cleanly",
                  nvGa107OffloadFrameToIntelSink610(rt.get(), &io, &timing, &budget,
                      0u, 0ull, 1u, 0u, 2u, 0ull, nullptr, &res) == NV_RT610_ERR_ARGUMENT);
        checkBool("out-of-range slot index returns ERR_BAD_SLOT cleanly",
                  nvGa107OffloadFrameToIntelSink610(rt.get(), &io, &timing, &budget,
                      99u, 0ull, 1u, 0u, 2u, 0ull, &sink, &res) == NV_RT610_ERR_BAD_SLOT);
        checkBool("inactive buffer slot returns ERR_BAD_SLOT cleanly",
                  nvGa107OffloadFrameToIntelSink610(rt.get(), &io, &timing, &budget,
                      5u, 0ull, 1u, 0u, 2u, 0ull, &sink, &res) == NV_RT610_ERR_BAD_SLOT);
        auto empty = std::make_unique<NVGa107GpuRuntime610>();
        checkBool("uninitialized runtime returns ERR_STATE cleanly",
                  nvGa107OffloadFrameToIntelSink610(empty.get(), &io, &timing, &budget,
                      0u, 0ull, 1u, 0u, 2u, 0ull, &sink, &res) == NV_RT610_ERR_STATE);
    }
}

int main()
{
    testValidationAndGeometry();
    testDryLiveStallAndEventGating();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
