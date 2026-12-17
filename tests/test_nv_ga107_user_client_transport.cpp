// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107UserClientTransport.hpp:
//   - Fixed-width selector ABI sizes & offsets across 8 selectors
//   - Unknown selector, wrong struct size, non-zero reserved field, and
//     unprivileged write-selector refusals
//   - End-to-end dispatch of GET_STATUS, COPY_BUFFERS, INIT_COMPUTE,
//     DISPATCH_COMPUTE, GET_EVENT_SUMMARY, and POP_POST_EVENT into a live
//     NVGa107GpuRuntime610 instance.
#include "NVGa107UserClientTransport.hpp"
#include <cstddef>
#include <cstdio>
#include <cstring>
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

struct UcEngineSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u, targetPayload = 0u;
    NVGspWprU64 now = 500000u;

    static NVU32 readUserd(void *ctx, NVU32, NVU32 *v) { *v = static_cast<UcEngineSim *>(ctx)->gpGet; return 0u; }
    static NVU32 writeUserd(void *ctx, NVU32, NVU32 v) { static_cast<UcEngineSim *>(ctx)->gpPut = v; return 0u; }
    static NVU32 writePush(void *ctx, NVU32, const NVU32 *dw, NVU32 n)
    {
        auto &s = *static_cast<UcEngineSim *>(ctx);
        if (n == NV_CE_SUBMIT610_FENCED_COPY_DWORDS) s.targetPayload = dw[17];
        else if (n == NV_C7C0_FENCED_INIT_PUSH_DWORDS) s.targetPayload = dw[20];
        else if (n == NV_C7C0_QMD_DISPATCH_PUSH_DWORDS) s.targetPayload = dw[11];
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *ctx, NVU32 *v)
    {
        auto &s = *static_cast<UcEngineSim *>(ctx);
        s.sem = s.targetPayload;
        s.gpGet = s.gpPut;
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *out) { *out = static_cast<UcEngineSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 us) { static_cast<UcEngineSim *>(ctx)->now += us; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
};

static void testAbiTableAndValidation()
{
    NVGa107UcSelectorSpec spec = {};
    checkBool("all 8 selectors resolve cleanly with exact expected byte sizes",
              nvGa107UcLookupSelector(NV_GA107_UC_SEL_GET_STATUS, &spec) && spec.expectedInBytes == 0u && spec.expectedOutBytes == 40u && !spec.requiresWritePrivilege &&
              nvGa107UcLookupSelector(NV_GA107_UC_SEL_REGISTER_BUFFER, &spec) && spec.expectedInBytes == 16u && spec.expectedOutBytes == 24u && spec.requiresWritePrivilege &&
              nvGa107UcLookupSelector(NV_GA107_UC_SEL_UNREGISTER_BUFFER, &spec) && spec.expectedInBytes == 8u && spec.expectedOutBytes == 8u && spec.requiresWritePrivilege &&
              nvGa107UcLookupSelector(NV_GA107_UC_SEL_COPY_BUFFERS, &spec) && spec.expectedInBytes == 56u && spec.expectedOutBytes == 24u && spec.requiresWritePrivilege &&
              nvGa107UcLookupSelector(NV_GA107_UC_SEL_INIT_COMPUTE, &spec) && spec.expectedInBytes == 64u && spec.expectedOutBytes == 24u && spec.requiresWritePrivilege &&
              nvGa107UcLookupSelector(NV_GA107_UC_SEL_DISPATCH_COMPUTE, &spec) && spec.expectedInBytes == 40u && spec.expectedOutBytes == 24u && spec.requiresWritePrivilege &&
              nvGa107UcLookupSelector(NV_GA107_UC_SEL_GET_EVENT_SUMMARY, &spec) && spec.expectedInBytes == 0u && spec.expectedOutBytes == 312u && !spec.requiresWritePrivilege &&
              nvGa107UcLookupSelector(NV_GA107_UC_SEL_POP_POST_EVENT, &spec) && spec.expectedInBytes == 0u && spec.expectedOutBytes == 40u && !spec.requiresWritePrivilege);

    checkBool("out-of-range selector NV_GA107_UC_SELECTOR_COUNT rejected",
              !nvGa107UcLookupSelector(NV_GA107_UC_SELECTOR_COUNT, &spec) &&
              nvGa107UcValidateCall(NV_GA107_UC_SELECTOR_COUNT, nullptr, 0u, nullptr, 0u, true, nullptr) == NV_GA107_UC_ERR_SELECTOR);

    NVGa107UcStatusOut stOut = {};
    checkBool("wrong output size refused with ERR_SIZE",
              nvGa107UcValidateCall(NV_GA107_UC_SEL_GET_STATUS, nullptr, 0u, &stOut, sizeof(stOut) - 4u, false, nullptr) == NV_GA107_UC_ERR_SIZE);
    checkBool("null output buffer refused with ERR_ARGUMENT",
              nvGa107UcValidateCall(NV_GA107_UC_SEL_GET_STATUS, nullptr, 0u, nullptr, sizeof(stOut), false, nullptr) == NV_GA107_UC_ERR_ARGUMENT);

    NVGa107UcCopyBuffersIn cpIn = {};
    NVGa107UcSubmitOut subOut = {};
    checkBool("write-privileged selector denied to read-only client with ERR_DISABLED",
              nvGa107UcValidateCall(NV_GA107_UC_SEL_COPY_BUFFERS, &cpIn, sizeof(cpIn), &subOut, sizeof(subOut), false, nullptr) == NV_GA107_UC_ERR_DISABLED);

    // Explicit offset checks pin struct layout stability.
    checkBool("key struct offsets match fixed 64-bit alignment ABI",
              offsetof(NVGa107UcStatusOut, virtualMemLimit) == 24u &&
              offsetof(NVGa107UcStatusOut, fbLength) == 32u &&
              offsetof(NVGa107UcCopyBuffersIn, srcOffset) == 8u &&
              offsetof(NVGa107UcCopyBuffersIn, fenceOffset) == 40u &&
              offsetof(NVGa107UcInitComputeIn, fenceOffset) == 56u &&
              offsetof(NVGa107UcEventSummaryOut, lastXidText) == 56u);
}

static void testRuntimeDispatchSelectors()
{
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    NVGspRpc610Session fakeSess = {};
    fakeSess.active = true;
    fakeSess.lastClockSample = 100000u;
    nvGa107RuntimeInit610(rt.get(), &fakeSess, 0xcaf00010u);
    rt->coreReady = true;
    rt->virtualMemAllocated = true;
    rt->virtualMemLimit = 0x000000ffffffffffull;
    rt->staticInfo.fbLength = 0x100000000ull;

    // Populate 5 active registered GPU buffers.
    for (NVU32 i = 0u; i < 5u; ++i) {
        rt->buffers[i].active = true;
        rt->buffers[i].mapping.gpuVa = 0x0000000400000000ull + i * 0x10000ull;
        rt->buffers[i].mapping.length = 0x10000ull;
        rt->buffers[i].mapping.memoryAllocated = true;
        rt->buffers[i].mapping.dmaMapped = true;
    }

    // Mark CE and Compute channels ready for submission.
    rt->ceChannelReady = true;
    rt->ceChannel.channelAllocated = rt->ceChannel.copyEngineAllocated = true;
    rt->ceChannel.channelBound = rt->ceChannel.channelScheduled = rt->ceChannel.workSubmitTokenReady = true;
    rt->ceChannel.gpFifoEntries = 64u;
    rt->ceChannel.workSubmitToken = 0x301u;
    rt->ceChannel.readiness.submitReady = true;

    rt->computeChannelReady = true;
    rt->computeChannel.tsgAllocated = rt->computeChannel.channelAllocated = rt->computeChannel.computeObjAllocated = true;
    rt->computeChannel.channelBound = rt->computeChannel.channelScheduled = rt->computeChannel.workSubmitTokenReady = true;
    rt->computeChannel.gpFifoEntries = 64u;
    rt->computeChannel.workSubmitToken = 0x302u;
    rt->computeChannel.readiness.submitReady = true;

    UcEngineSim ceSim, compSim;
    const auto ceIo = ceSim.io(), compIo = compSim.io();
    const auto ceTiming = ceSim.timing(), compTiming = compSim.timing();
    const NVGspCeSubmitBudget610 hwBudget = {100u, 1000u, 16u, 10000000ull};
    NVGa107UcDispatchContext610 ctx = {};
    ctx.rt = rt.get();
    ctx.ceIo = &ceIo;
    ctx.ceTiming = &ceTiming;
    ctx.computeIo = &compIo;
    ctx.computeTiming = &compTiming;
    ctx.hwBudget = &hwBudget;
    ctx.callerMayWrite = true;

    // 1. GET_STATUS reports exact runtime state and buffer count.
    NVGa107UcStatusOut stOut = {};
    checkBool("SEL_GET_STATUS reports ABI v1, core/CE/compute ready, 5 buffers, 4 GiB VRAM",
              nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_GET_STATUS, nullptr, 0u, &stOut, sizeof(stOut)) == NV_GA107_UC_OK &&
              stOut.abiVersion == NV_GA107_UC_ABI_VERSION &&
              (stOut.flags & 0x07u) == 0x07u && (stOut.flags & 0xf8u) == 0u &&
              stOut.activeBuffers == 5u && stOut.quarantinedBuffers == 0u &&
              stOut.fbLength == 0x100000000ull);

    // 2. SEL_REGISTER_BUFFER directly through runtime dispatcher is refused (must go via kernel DMA).
    NVGa107UcRegisterBufferIn regIn = {4096ull, 0u, 0u};
    NVGa107UcRegisterBufferOut regOut = {};
    checkBool("SEL_REGISTER_BUFFER refuses direct userspace dispatch without kernel DMA wrapper",
              nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_REGISTER_BUFFER, &regIn, sizeof(regIn), &regOut, sizeof(regOut)) == NV_GA107_UC_ERR_ARGUMENT);

    // 3. Non-zero reserved field in COPY_BUFFERS refused with ERR_RESERVED.
    NVGa107UcCopyBuffersIn cpIn = {0u, 1u, 0ull, 0ull, 0x1000u, 2u, 0u, 3u, 0ull, 1u, 0u};
    NVGa107UcSubmitOut subOut = {};
    checkBool("COPY_BUFFERS with non-zero reserved field refused with ERR_RESERVED",
              nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_COPY_BUFFERS, &cpIn, sizeof(cpIn), &subOut, sizeof(subOut)) == NV_GA107_UC_ERR_RESERVED);

    // 4. Valid COPY_BUFFERS executes and completes fence 1.
    cpIn.reserved0 = 0u;
    checkBool("valid COPY_BUFFERS executes CE submission and returns fence 1",
              nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_COPY_BUFFERS, &cpIn, sizeof(cpIn), &subOut, sizeof(subOut)) == NV_GA107_UC_OK &&
              subOut.runtimeStatus == NV_RT610_OK && subOut.observedFenceValue == 1ull && subOut.channelPoisoned == 0u);

    // 5. DISPATCH_COMPUTE before INIT_COMPUTE returns ERR_RUNTIME (NV_RT610_ERR_STATE).
    NVGa107UcDispatchComputeIn dispIn = {4u, 2u, 0ull, 0x100u, 3u, 0x100ull, 0u, 0u};
    checkBool("DISPATCH_COMPUTE before INIT_COMPUTE refused with runtime ERR_STATE",
              nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_DISPATCH_COMPUTE, &dispIn, sizeof(dispIn), &subOut, sizeof(subOut)) == NV_GA107_UC_ERR_RUNTIME &&
              subOut.runtimeStatus == NV_RT610_ERR_STATE);

    // 6. INIT_COMPUTE reserved guard + valid SM 8.6 init -> followed by DISPATCH_COMPUTE!
    NVGa107UcInitComputeIn initIn = {
        0x1000000000ull, 0x2000000000ull, 0x3000000000ull, 0x100000ull,
        16u, 0u, 2u, 0x200u, 3u, 9u, 0x100ull
    };
    checkBool("INIT_COMPUTE with non-zero reserved field refused with ERR_RESERVED",
              nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_INIT_COMPUTE, &initIn, sizeof(initIn), &subOut, sizeof(subOut)) == NV_GA107_UC_ERR_RESERVED);
    initIn.reserved = 0u;
    checkBool("valid INIT_COMPUTE completes fence 1 and sets computeContextInitialized",
              nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_INIT_COMPUTE, &initIn, sizeof(initIn), &subOut, sizeof(subOut)) == NV_GA107_UC_OK &&
              subOut.observedFenceValue == 1ull && rt->computeContextInitialized);
    checkBool("valid DISPATCH_COMPUTE completes fence 2 after INIT_COMPUTE",
              nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_DISPATCH_COMPUTE, &dispIn, sizeof(dispIn), &subOut, sizeof(subOut)) == NV_GA107_UC_OK &&
              subOut.observedFenceValue == 2ull);
    checkBool("DISPATCH_COMPUTE with non-zero reserved1 refused with ERR_RESERVED",
              ([&]() {
                  auto bad = dispIn;
                  bad.reserved1 = 7u;
                  return nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_DISPATCH_COMPUTE, &bad, sizeof(bad), &subOut, sizeof(subOut)) == NV_GA107_UC_ERR_RESERVED;
              })());

    // 7. GET_STATUS now reflects completed jobs & computeCtxInit bit!
    checkBool("SEL_GET_STATUS reflects 1 CE job, 2 compute jobs, and computeCtxInit flag",
              nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_GET_STATUS, nullptr, 0u, &stOut, sizeof(stOut)) == NV_GA107_UC_OK &&
              (stOut.flags & (1u << 3)) != 0u && stOut.ceCompletedJobs == 1u && stOut.computeCompletedJobs == 2u);

    // 8. Inject POST_EVENT and OS_ERROR_LOG -> verify SEL_GET_EVENT_SUMMARY & SEL_POP_POST_EVENT!
    NVGspRpcResponsePlan postPlan = {};
    postPlan.function = NV_GSP_EVENT610_POST_EVENT;
    unsigned char postRaw[29] = {};
    postRaw[0] = 0x11u;
    postRaw[4] = 0x22u;
    postRaw[12] = 0x55u;
    nvGspEventTracker610Handle(&rt->events, &postPlan, postRaw, sizeof(postRaw));

    NVGspRpcResponsePlan xidPlan = {};
    xidPlan.function = NV_GSP_EVENT610_OS_ERROR_LOG;
    unsigned char xidRaw[272] = {};
    xidRaw[0] = 31u;
    xidRaw[12] = 9u;
    std::memcpy(xidRaw + 16u, "GA107 MMU Fault", 16u);
    nvGspEventTracker610Handle(&rt->events, &xidPlan, xidRaw, sizeof(xidRaw));

    NVGa107UcEventSummaryOut evOut = {};
    checkBool("SEL_GET_EVENT_SUMMARY surfaces Xid 31 text and 1 pending POST_EVENT",
              nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_GET_EVENT_SUMMARY, nullptr, 0u, &evOut, sizeof(evOut)) == NV_GA107_UC_OK &&
              evOut.totalEvents == 2u && evOut.osErrorLogCount == 1u &&
              evOut.lastXidExceptType == 31u && evOut.lastXidChid == 9u &&
              evOut.pendingPostEvents == 1u && std::strcmp(evOut.lastXidText, "GA107 MMU Fault") == 0);

    NVGa107UcPopPostEventOut popOut = {};
    checkBool("SEL_POP_POST_EVENT pops FIFO event cleanly",
              nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_POP_POST_EVENT, nullptr, 0u, &popOut, sizeof(popOut)) == NV_GA107_UC_OK &&
              popOut.hasEvent == 1u && popOut.remainingCount == 0u &&
              popOut.hClient == 0x11u && popOut.hEvent == 0x22u && popOut.data == 0x55u);
    checkBool("SEL_POP_POST_EVENT on empty ring reports hasEvent=0",
              nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_POP_POST_EVENT, nullptr, 0u, &popOut, sizeof(popOut)) == NV_GA107_UC_OK &&
              popOut.hasEvent == 0u && popOut.remainingCount == 0u);

    // 9. Read-only client can still call GET_STATUS / GET_EVENT_SUMMARY / POP_POST_EVENT, not COPY/COMPUTE!
    ctx.callerMayWrite = false;
    checkBool("read-only client allowed on GET_STATUS and blocked on COPY_BUFFERS",
              nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_GET_STATUS, nullptr, 0u, &stOut, sizeof(stOut)) == NV_GA107_UC_OK &&
              nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_COPY_BUFFERS, &cpIn, sizeof(cpIn), &subOut, sizeof(subOut)) == NV_GA107_UC_ERR_DISABLED);
    checkBool("UNREGISTER_BUFFER with non-zero reserved refused when callerMayWrite=true",
              ([&]() {
                  ctx.callerMayWrite = true;
                  NVGa107UcUnregisterBufferIn uIn = {0u, 3u};
                  NVGa107UcSimpleOut uOut = {};
                  return nvGa107UcDispatchRuntimeCall610(&ctx, NV_GA107_UC_SEL_UNREGISTER_BUFFER, &uIn, sizeof(uIn), &uOut, sizeof(uOut)) == NV_GA107_UC_ERR_RESERVED;
              })());
    checkBool("null context refused with ERR_ARGUMENT",
              nvGa107UcDispatchRuntimeCall610(nullptr, NV_GA107_UC_SEL_GET_STATUS, nullptr, 0u, &stOut, sizeof(stOut)) == NV_GA107_UC_ERR_ARGUMENT);
}

int main()
{
    testAbiTableAndValidation();
    testRuntimeDispatchSelectors();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
