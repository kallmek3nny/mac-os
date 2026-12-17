// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107ChannelRecovery610.hpp:
//   - GET_MMU_FAULT_INFO (0x906f0106, 104 B): 64-bit fault VA, faultType, faultString, shaderProgramVA[7]
//   - STOP_CHANNEL (0xa06f0112, 1 B) + RESET_CHANNEL (0x906f0102, 16 B)
//   - RC_GET_ERROR_COUNT (0x20802205) + RC_GET_WATCHDOG_INFO (0x20802209)
//   - Live faulted 3D / CE / Compute channel recovery lifting quarantine ONLY after BOTH
//     STOP_CHANNEL and RESET_CHANNEL return NV_OK AND RM channel teardown succeeds
//   - Multi-channel quarantine retention when a second engine remains faulted
//   - Fail-closed quarantine pinning when STOP_CHANNEL or RESET_CHANNEL fails!
#include "NVGa107ChannelRecovery610.hpp"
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

static void put32(unsigned char *p, NVU32 v)
{
    p[0] = static_cast<unsigned char>(v & 0xffu);
    p[1] = static_cast<unsigned char>((v >> 8) & 0xffu);
    p[2] = static_cast<unsigned char>((v >> 16) & 0xffu);
    p[3] = static_cast<unsigned char>((v >> 24) & 0xffu);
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
    put32(out.data() + 0u, 0xc0000001u);
    put32(out.data() + 4u, 0x2510de7eu);
    put32(out.data() + 12u, tSeq);
    put32(out.data() + 16u, 0x03000000u);
    put32(out.data() + 20u, 0x43505256u);
    put32(out.data() + 24u, rpcBytes);
    put32(out.data() + 28u, fn);
    put32(out.data() + 32u, rpcRes);
    put32(out.data() + 40u, seq);
    if (!pl.empty()) std::memcpy(out.data() + 48u, pl.data(), pl.size());
    NVU32 csum = 0u;
    const NVU32 aligned = (totalBytes + 7u) & ~7u;
    for (NVU32 i = 0u; i < aligned; i += 4u) csum ^= get32(out.data() + i);
    put32(out.data() + 8u, csum);
    return out;
}

struct RecoveryRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session initSess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    bool failStopChannel = false;
    bool failResetChannel = false;
    bool failFree = false;
    NVU32 stopCount = 0u, resetCount = 0u, freeCount = 0u;
    NVU32 lastResetEngineId = 0u, lastResetReason = 99u;
    NVU32 lastStopImmediate = 99u;
    NVU32 rcErrorCount = 3u;
    NVU32 rcWatchdogFlags = NV_GA107_RC_WATCHDOG_RUNNING_BIT | NV_GA107_RC_WATCHDOG_INITIALIZED_BIT;

    RecoveryRmSim()
    {
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE;
        comp.stage = NV_GSP_COMPLETION_END;
        comp.clockCalls = 4u;
        comp.lastClockSample = 99000u;
        comp.sentRpcCount = 2u;
        comp.txWritePtr = 2u;
        comp.nextTxTransportSequence = 2u;
        comp.rxMessageCount = (layout.statusQueueBytes - 4096u) / 4096u;
        comp.rxHeaderOffset = 32u;
        comp.rxEntryOffset = 4096u;
        comp.rxReadPtr = 1u;
        comp.nextRxTransportSequence = 1u;
        comp.statusLinked = comp.initDoneObserved = comp.initDoneSuccessful = comp.initDoneConsumed = true;
        nvGspRpc610InitFromCompletion(&layout, &comp, &initSess);
        put32(shared.data() + layout.commandQueueOffset + 16u, initSess.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, initSess.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + initSess.rxHeaderOffset, gspTxReadPtr);
    }

    void enqueueRx(const std::vector<unsigned char> &raw)
    {
        const NVU32 elems = static_cast<NVU32>(raw.size()) / 4096u;
        for (NVU32 e = 0u; e < elems; ++e) {
            const NVU32 slot = (rxProducer + e) % initSess.rxMessageCount;
            std::memcpy(shared.data() + layout.statusQueueOffset + initSess.rxEntryOffset + slot * 4096u,
                        raw.data() + e * 4096u, 4096u);
        }
        rxProducer = (rxProducer + elems) % initSess.rxMessageCount;
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
    }

    void processTx()
    {
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + initSess.txEntryOffset + gspTxReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared.data() + firstOff + 24u);
            const NVU32 elems = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elems * 4096u, 0u);
            for (NVU32 e = 0u; e < elems; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % initSess.txMessageCount;
                std::memcpy(linear.data() + e * 4096u,
                            shared.data() + layout.commandQueueOffset + initSess.txEntryOffset + slot * 4096u, 4096u);
            }
            gspTxReadPtr = (gspTxReadPtr + elems) % initSess.txMessageCount;
            put32(shared.data() + layout.statusQueueOffset + initSess.rxHeaderOffset, gspTxReadPtr);

            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            std::vector<unsigned char> r(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            if (fn == NV_GSP_RPC610_FN_GSP_RM_CONTROL) {
                const NVU32 cmd = get32(r.data() + 8u);
                NVU32 status = 0u;
                unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;
                if (cmd == NV906F_CTRL_CMD_GET_MMU_FAULT_INFO_610) {
                    put32(p + 0u, 0x00000012u); // addrHi
                    put32(p + 4u, 0x34567000u); // addrLo
                    put32(p + 8u, 0x00000002u); // PDE/PTE fault
                    std::memcpy(p + 12u, "FAULT_PTE", 10u);
                    // Pixel shader VA at index 5 (offset 48 + 5*8 = 88)
                    put32(p + 88u, 0x00010800u);
                    put32(p + 92u, 0x00000013u);
                } else if (cmd == NVA06F_CTRL_CMD_STOP_CHANNEL_610) {
                    ++stopCount;
                    lastStopImmediate = p[0];
                    if (failStopChannel) status = 0x00000065u; // NV_ERR_TIMEOUT
                } else if (cmd == NV906F_CTRL_CMD_RESET_CHANNEL_610) {
                    ++resetCount;
                    lastResetEngineId = get32(p + 0u);
                    lastResetReason = get32(p + 8u);
                    if (failResetChannel) status = 0x0000001fu; // NV_ERR_GENERIC
                } else if (cmd == NV2080_CTRL_CMD_RC_GET_ERROR_COUNT_610) {
                    put32(p + 0u, rcErrorCount);
                } else if (cmd == NV2080_CTRL_CMD_RC_GET_WATCHDOG_INFO_610) {
                    put32(p + 0u, rcWatchdogFlags);
                }
                put32(r.data() + 12u, status);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                ++freeCount;
                put32(r.data() + 12u, failFree ? 0x0000001fu : 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            }
        }
    }

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<RecoveryRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<RecoveryRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<RecoveryRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

static void setupFaultedRuntime(NVGa107GpuRuntime610 *rt, const NVGspRpc610Session &sess,
                                NVAmpere3dChannelState610 *ch3d, NVGspCeSubmitState610 *st3d)
{
    nvGa107RuntimeInit610(rt, &sess, 0xcaf00010u);
    rt->coreReady = rt->core.rootAllocated = rt->core.deviceAllocated = rt->core.subdeviceAllocated = true;
    rt->core.hClient = 0xc1d00001u;
    rt->core.hDevice = 0xc1d00002u;
    rt->core.hSubdevice = 0xc1d00003u;
    rt->ceChannel.hClient = rt->core.hClient;
    rt->ceChannel.hChannel = 0xcaf00022u;
    rt->ceChannel.hCopyEngine = 0xcaf00023u;
    rt->ceChannel.channelAllocated = rt->ceChannel.copyEngineAllocated = rt->ceChannelReady = true;
    nvGspCeSubmitStateInit610(&rt->ceSubmit, 1000ull);

    rt->computeChannel.hClient = rt->core.hClient;
    rt->computeChannel.hComputeTsg = 0xcaf00031u;
    rt->computeChannel.hChannel = 0xcaf00032u;
    rt->computeChannel.hComputeObj = 0xcaf00033u;
    rt->computeChannel.tsgAllocated = rt->computeChannel.channelAllocated = rt->computeChannel.computeObjAllocated = true;
    rt->computeChannelReady = rt->computeContextInitialized = true;
    nvGspCeSubmitStateInit610(&rt->computeSubmit, 1000ull);

    *ch3d = {};
    ch3d->hClient = rt->core.hClient;
    ch3d->h3dTsg = 0xcaf00041u;
    ch3d->hChannel = 0xcaf00042u;
    ch3d->h3dObj = 0xcaf00043u;
    ch3d->tsgAllocated = ch3d->channelAllocated = ch3d->obj3dAllocated = true;
    nvGspCeSubmitStateInit610(st3d, 1000ull);

    rt->buffers[0].active = true; rt->buffers[0].quarantined = true;
    rt->buffers[1].active = true; rt->buffers[1].quarantined = true;
}

int main()
{
    RecoveryRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    NVAmpere3dChannelState610 ch3d = {};
    NVGspCeSubmitState610 st3d = {};
    setupFaultedRuntime(rt.get(), rm.initSess, &ch3d, &st3d);

    const auto io = rm.io();
    const auto timing = rm.timing();
    const auto budget = RecoveryRmSim::budget();

    // 1. RC diagnostics query reads error count + watchdog flags.
    NVGa107RcDiagnostics610 rcDiag = {};
    checkBool("RC diagnostics queries errorCount=3 and RUNNING|INITIALIZED watchdog flags",
              nvGa107QueryRcDiagnostics610(&rt->session, &rt->core, &io, &timing, &budget,
                                           rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                           ws.get(), &rcDiag) == NV_GSP_RM610_OK &&
              rcDiag.valid && rcDiag.errorCount == 3u &&
              (rcDiag.watchdogStatusFlags & NV_GA107_RC_WATCHDOG_RUNNING_BIT) != 0u &&
              (rcDiag.watchdogStatusFlags & NV_GA107_RC_WATCHDOG_INITIALIZED_BIT) != 0u);

    // 2. Direct MMU fault info readout decodes 64-bit fault VA, faultString, & pixel shader PC.
    NVGa107MmuFaultInfo610 mmu = {};
    checkBool("MMU fault info decodes 64-bit fault VA, FAULT_PTE string, and pixel shaderProgramVA[5]",
              nvGa107QueryMmuFaultInfo610(&rt->session, rt->core.hClient, ch3d.hChannel,
                                          &io, &timing, &budget, rm.shared.data(),
                                          static_cast<NVU32>(rm.shared.size()), ws.get(), &mmu) == NV_GSP_RM610_OK &&
              mmu.valid && mmu.faultGpuVa == 0x0000001234567000ull && mmu.faultType == 2u &&
              std::strcmp(mmu.faultString, "FAULT_PTE") == 0 &&
              mmu.shaderProgramVa[5] == 0x0000001300010800ull);

    // 3. Fail-closed: if STOP_CHANNEL fails, 3D channel & buffers STAY quarantined!
    st3d.faulted = true;
    st3d.obligations.quarantineChannel = true;
    rm.failStopChannel = true;
    NVGa107ChannelRecoveryResult610 rec = {};
    checkBool("failed STOP_CHANNEL keeps 3D channel and all buffers quarantined (fail-closed)",
              nvGa107RecoverFaultedChannel610(rt.get(), &ch3d, &st3d, &io, &timing, &budget,
                                              rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                              ws.get(), NV_RECOVERY_ENG_GR3D,
                                              NV_GA107_RESET_REASON_MMU_FLT, &rec) == NV_GSP_RM610_ERR_RM_STATUS &&
              !rec.stopChannelSucceeded && !rec.hardwareEvicted &&
              st3d.faulted && st3d.obligations.quarantineChannel &&
              rt->buffers[0].quarantined && rt->buffers[1].quarantined &&
              ch3d.channelAllocated);
    rm.failStopChannel = false;

    // 4. Fail-closed: if STOP_CHANNEL succeeds but RESET_CHANNEL fails, quarantine stays intact!
    rm.failResetChannel = true;
    checkBool("failed RESET_CHANNEL keeps 3D channel and all buffers quarantined (fail-closed)",
              nvGa107RecoverFaultedChannel610(rt.get(), &ch3d, &st3d, &io, &timing, &budget,
                                              rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                              ws.get(), NV_RECOVERY_ENG_GR3D,
                                              NV_GA107_RESET_REASON_MMU_FLT, &rec) == NV_GSP_RM610_ERR_RM_STATUS &&
              rec.stopChannelSucceeded && !rec.resetChannelSucceeded && !rec.hardwareEvicted &&
              st3d.faulted && rt->buffers[0].quarantined && ch3d.channelAllocated);
    rm.failResetChannel = false;

    // 5. Fail-closed: if RM channel FREE fails after reset, channel re-quarantines and buffers stay pinned!
    rm.failFree = true;
    checkBool("failed RM handle teardown re-quarantines 3D channel & retains buffer quarantine",
              nvGa107RecoverFaultedChannel610(rt.get(), &ch3d, &st3d, &io, &timing, &budget,
                                              rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                              ws.get(), NV_RECOVERY_ENG_GR3D,
                                              NV_GA107_RESET_REASON_MMU_FLT, &rec) == NV_GSP_RM610_ERR_RM_STATUS &&
              rec.hardwareEvicted && !rec.channelTornDown &&
              st3d.faulted && st3d.obligations.quarantineChannel &&
              rt->buffers[0].quarantined && rt->buffers[1].quarantined);
    rm.failFree = false;

    // 6. Multi-channel safety: if BOTH 3D and CE are faulted, recovering 3D alone clears 3D
    //    quarantine & frees 3D handles, but KEEPS buffers quarantined until CE is also recovered!
    rt->ceSubmit.faulted = true;
    rt->ceSubmit.obligations.quarantineChannel = true;
    checkBool("recovering faulted 3D while CE is still faulted frees 3D channel but keeps buffers quarantined",
              nvGa107RecoverFaultedChannel610(rt.get(), &ch3d, &st3d, &io, &timing, &budget,
                                              rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                              ws.get(), NV_RECOVERY_ENG_GR3D,
                                              NV_GA107_RESET_REASON_MMU_FLT, &rec) == NV_GSP_RM610_OK &&
              rec.hardwareEvicted && rec.channelTornDown && !rec.bufferQuarantineCleared &&
              rec.unquarantinedBufferCount == 0u &&
              rec.mmuFault.valid && rec.mmuFault.faultGpuVa == 0x0000001234567000ull &&
              !st3d.faulted && !ch3d.channelAllocated && !ch3d.obj3dAllocated && !ch3d.tsgAllocated &&
              rm.lastStopImmediate == 1u && rm.lastResetEngineId == NV_GSP_ENG610_GR0 &&
              rm.lastResetReason == NV_GA107_RESET_REASON_MMU_FLT &&
              rt->buffers[0].quarantined && rt->buffers[1].quarantined);

    // 7. Now recovering the remaining faulted CE channel lifts quarantine on BOTH buffers!
    checkBool("recovering remaining faulted CE channel tears down CE & lifts buffer quarantine on both slots",
              nvGa107RecoverFaultedChannel610(rt.get(), &ch3d, &st3d, &io, &timing, &budget,
                                              rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                              ws.get(), NV_RECOVERY_ENG_CE,
                                              NV_GA107_RESET_REASON_DEFAULT, &rec) == NV_GSP_RM610_OK &&
              rec.hardwareEvicted && rec.channelTornDown && rec.bufferQuarantineCleared &&
              rec.unquarantinedBufferCount == 2u &&
              rm.lastResetEngineId == NV_GSP_ENG610_COPY0 &&
              !rt->ceSubmit.faulted && !rt->ceChannelReady && !rt->ceChannel.channelAllocated &&
              !rt->buffers[0].quarantined && !rt->buffers[1].quarantined);

    // 8. Compute channel recovery works identically and clears computeChannelReady & computeContextInitialized.
    rt->computeSubmit.faulted = true;
    rt->computeSubmit.obligations.quarantineChannel = true;
    rt->buffers[0].quarantined = true;
    checkBool("recovering faulted Compute channel frees TSG/channel/obj & clears buffer quarantine",
              nvGa107RecoverFaultedChannel610(rt.get(), &ch3d, &st3d, &io, &timing, &budget,
                                              rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                              ws.get(), NV_RECOVERY_ENG_COMPUTE,
                                              NV_GA107_RESET_REASON_KILL_PROCESS, &rec) == NV_GSP_RM610_OK &&
              rec.hardwareEvicted && rec.channelTornDown && rec.bufferQuarantineCleared &&
              rec.unquarantinedBufferCount == 1u &&
              !rt->computeSubmit.faulted && !rt->computeChannelReady && !rt->computeContextInitialized &&
              !rt->buffers[0].quarantined);

    // 9. Already-freed channel recovery cleanly refused.
    checkBool("recovering an already-freed channel returns ERR_ARGUMENT",
              nvGa107RecoverFaultedChannel610(rt.get(), &ch3d, &st3d, &io, &timing, &budget,
                                              rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                              ws.get(), NV_RECOVERY_ENG_GR3D,
                                              NV_GA107_RESET_REASON_DEFAULT, &rec) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. Invalid resetReason (>=4) and invalid engine enum refused cleanly.
    checkBool("invalid resetReason (>=4) and unknown engine refused",
              nvGa107ResetChannel610(&rt->session, rt->core.hClient, 0xcaf00099u, NV_GSP_ENG610_GR0,
                                     NV_GA107_RESET_REASON_MAX, false, &io, &timing, &budget,
                                     rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                     ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RecoverFaultedChannel610(rt.get(), &ch3d, &st3d, &io, &timing, &budget,
                                              rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                              ws.get(), static_cast<NVGa107RecoveryEngine610>(9u),
                                              NV_GA107_RESET_REASON_DEFAULT, &rec) == NV_GSP_RM610_ERR_ARGUMENT);

    // 11. Session faulted refuses buffer quarantine clearing even when channels look clean.
    rt->buffers[0].quarantined = true;
    rt->session.faulted = true;
    checkBool("faulted GSP session prevents clearing buffer quarantine",
              nvGa107ClearBufferQuarantineIfAllChannelsHealthy610(rt.get(), &st3d) == 0u &&
              rt->buffers[0].quarantined);
    rt->session.faulted = false;

    // 12. Direct STOP_CHANNEL with bImmediate=false transmits 0 byte.
    checkBool("STOP_CHANNEL(immediate=false) transmits bImmediate=0",
              nvGa107StopChannel610(&rt->session, rt->core.hClient, 0xcaf00099u, false,
                                    &io, &timing, &budget, rm.shared.data(),
                                    static_cast<NVU32>(rm.shared.size()), ws.get()) == NV_GSP_RM610_OK &&
              rm.lastStopImmediate == 0u);

    // 13. Read-only IO refuses STOP_CHANNEL and RESET_CHANNEL.
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refuses STOP_CHANNEL, RESET_CHANNEL, and RC diagnostics",
              nvGa107StopChannel610(&rt->session, rt->core.hClient, 0xcaf00099u, true,
                                    &roIo, &timing, &budget, rm.shared.data(),
                                    static_cast<NVU32>(rm.shared.size()), ws.get()) != NV_GSP_RM610_OK &&
              nvGa107ResetChannel610(&rt->session, rt->core.hClient, 0xcaf00099u, NV_GSP_ENG610_GR0,
                                     NV_GA107_RESET_REASON_DEFAULT, false, &roIo, &timing, &budget,
                                     rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get()) != NV_GSP_RM610_OK &&
              nvGa107QueryRcDiagnostics610(&rt->session, &rt->core, &roIo, &timing, &budget,
                                           rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                           ws.get(), &rcDiag) != NV_GSP_RM610_OK);

    // 14. Verified LP64 wire payload sizes pinned.
    checkBool("verified LP64 wire sizes (1/16/104/4/4 B) pinned",
              NV_GA107_STOP_CHANNEL_PARAMS_BYTES == 1u &&
              NV_GA107_RESET_CHANNEL_PARAMS_BYTES == 16u &&
              NV_GA107_MMU_FAULT_INFO_PARAMS_BYTES == 104u &&
              NV_GA107_RC_ERROR_COUNT_PARAMS_BYTES == 4u &&
              NV_GA107_RC_WATCHDOG_INFO_PARAMS_BYTES == 4u);

    // 15. Null output pointers refused cleanly.
    checkBool("null output pointers refused across recovery APIs",
              nvGa107QueryMmuFaultInfo610(&rt->session, rt->core.hClient, 1u, &io, &timing, &budget,
                                          rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                          ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryRcDiagnostics610(&rt->session, &rt->core, &io, &timing, &budget,
                                           rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                           ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RecoverFaultedChannel610(rt.get(), &ch3d, &st3d, &io, &timing, &budget,
                                              rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                              ws.get(), NV_RECOVERY_ENG_CE, 0u, nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. Zero engineId refused by nvGa107ResetChannel610.
    checkBool("zero engineId refused by nvGa107ResetChannel610",
              nvGa107ResetChannel610(&rt->session, rt->core.hClient, 1u, 0u, 0u, false,
                                     &io, &timing, &budget, rm.shared.data(),
                                     static_cast<NVU32>(rm.shared.size()), ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. Uninitialized runtime refused by nvGa107RecoverFaultedChannel610.
    NVGa107GpuRuntime610 blankRt = {};
    checkBool("uninitialized runtime refused by nvGa107RecoverFaultedChannel610",
              nvGa107RecoverFaultedChannel610(&blankRt, &ch3d, &st3d, &io, &timing, &budget,
                                              rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                              ws.get(), NV_RECOVERY_ENG_CE, 0u, &rec) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. Unallocated subdevice refused by nvGa107QueryRcDiagnostics610.
    auto badCore = rt->core; badCore.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused by nvGa107QueryRcDiagnostics610",
              nvGa107QueryRcDiagnostics610(&rt->session, &badCore, &io, &timing, &budget,
                                           rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                           ws.get(), &rcDiag) == NV_GSP_RM610_ERR_ARGUMENT);

    // 19. Missing opt3dChannel/opt3dSubmit refused for GR3D recovery.
    checkBool("null opt3dChannel or opt3dSubmit refused for GR3D recovery",
              nvGa107RecoverFaultedChannel610(rt.get(), nullptr, &st3d, &io, &timing, &budget,
                                              rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                              ws.get(), NV_RECOVERY_ENG_GR3D, 0u, &rec) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RecoverFaultedChannel610(rt.get(), &ch3d, nullptr, &io, &timing, &budget,
                                              rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                              ws.get(), NV_RECOVERY_ENG_GR3D, 0u, &rec) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Watchdog disabled bit decodes accurately.
    rm.rcWatchdogFlags = NV_GA107_RC_WATCHDOG_DISABLED_BIT;
    checkBool("RC watchdog DISABLED bit decodes accurately",
              nvGa107QueryRcDiagnostics610(&rt->session, &rt->core, &io, &timing, &budget,
                                           rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                           ws.get(), &rcDiag) == NV_GSP_RM610_OK &&
              rcDiag.watchdogStatusFlags == NV_GA107_RC_WATCHDOG_DISABLED_BIT);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
