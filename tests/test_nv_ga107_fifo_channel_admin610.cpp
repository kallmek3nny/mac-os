// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107FifoChannelAdmin610.hpp:
//   - Physical channel capacity & active usage (0x20801108, 8 B)
//   - Channel instance block, RAMFC & fault method buffer backing (0x2080110c, 112 B)
//   - USERD aperture & caching attribute discovery (0x2080110d, 8 B)
//   - GR context-switch timeout watchdog config (0x20801110, 8 B)
//   - Runlist scheduling policy & restore default (0x20801115, 8 B)!
#include "NVGa107FifoChannelAdmin610.hpp"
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
    p[0] = static_cast<unsigned char>(v & 0xffu); p[1] = static_cast<unsigned char>((v >> 8) & 0xffu);
    p[2] = static_cast<unsigned char>((v >> 16) & 0xffu); p[3] = static_cast<unsigned char>((v >> 24) & 0xffu);
}
static void put64(unsigned char *p, NVGspWprU64 v)
{
    put32(p + 0u, static_cast<NVU32>(v & 0xffffffffull));
    put32(p + 4u, static_cast<NVU32>(v >> 32));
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

struct FifoAdminRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 maxCh = 2048u, inUseCh = 12u;
    NVU32 instAp = NV_GA107_FIFO_MEM_APERTURE_VIDMEM, mbCnt = 2u;
    NVGspWprU64 instSz = 4096ull;
    NVU32 userdAp = NV_GA107_USERD_APERTURE_SYSMEM, userdAttr = NV_GA107_USERD_ATTR_WRITECOMBINED;
    NVU32 lastTimeout = 0u, lastTimeoutEn = 99u, lastSchedFlags = 99u, lastSchedPol = 99u;

    FifoAdminRmSim()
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
        core.hClient = 0xc1d00001u; core.hDevice = 0xc1d00002u; core.hSubdevice = 0xc1d00003u;
        core.rootAllocated = core.deviceAllocated = core.subdeviceAllocated = true;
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
            const NVU32 cmd = get32(r.data() + 8u);
            put32(r.data() + 12u, 0u);
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (cmd == NV2080_CTRL_CMD_FIFO_GET_PHYS_CH_COUNT_610) {
                put32(p + 0u, maxCh); put32(p + 4u, inUseCh);
            } else if (cmd == NV2080_CTRL_CMD_FIFO_GET_CH_MEM_INFO_610) {
                unsigned char *cm = p + 8u;
                put32(cm + 0u, instAp); put64(cm + 8u, 0x00000000e0100000ull); put64(cm + 16u, instSz);
                put32(cm + 24u, NV_GA107_FIFO_MEM_APERTURE_VIDMEM); put64(cm + 32u, 0x00000000e0100200ull); put64(cm + 40u, 512ull);
                put32(cm + 48u, NV_GA107_FIFO_MEM_APERTURE_SYSMEM_COH); put64(cm + 56u, 0x100400000ull); put64(cm + 64u, 8192ull);
                put32(cm + 72u, NV_GA107_FIFO_MEM_APERTURE_SYSMEM_COH); put64(cm + 80u, 0x100402000ull); put64(cm + 88u, 8192ull);
                put32(cm + 96u, mbCnt);
            } else if (cmd == NV2080_CTRL_CMD_FIFO_GET_USERD_LOCATION_610) {
                put32(p + 0u, userdAp); put32(p + 4u, userdAttr);
            } else if (cmd == NV2080_CTRL_CMD_FIFO_CONFIG_CTXSW_TIMEOUT_610) {
                lastTimeout = get32(p + 0u); lastTimeoutEn = p[4u];
            } else if (cmd == NV2080_CTRL_CMD_FIFO_RUNLIST_SCHED_POLICY_610) {
                lastSchedFlags = get32(p + 0u); lastSchedPol = get32(p + 4u);
            }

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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<FifoAdminRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<FifoAdminRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<FifoAdminRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    FifoAdminRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = FifoAdminRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. GET_PHYSICAL_CHANNEL_COUNT decodes 2048 max / 12 in-use / 2036 available!
    NVGa107FifoChannelCapacity610 cc = {};
    checkBool("GET_PHYSICAL_CHANNEL_COUNT decodes 2048 max / 12 in-use / 2036 available",
              nvGa107FifoQueryPhysicalChannelCount610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cc) == NV_GSP_RM610_OK &&
              cc.valid && cc.maxPhysicalChannels == 2048u && cc.channelsInUse == 12u && cc.channelsAvailable == 2036u);

    // 2. Bogus channel counts (max==0 or inUse > max) fail closed!
    rm.inUseCh = 2049u;
    const bool overC = nvGa107FifoQueryPhysicalChannelCount610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cc) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.maxCh = 0u; rm.inUseCh = 0u;
    const bool zeroC = nvGa107FifoQueryPhysicalChannelCount610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cc) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.maxCh = 2048u; rm.inUseCh = 12u;
    checkBool("inUse > max or max == 0 fails closed with ERR_WIRE_FORMAT", overC && zeroC);

    // 3. GET_CHANNEL_MEM_INFO decodes instBlock (VIDMEM 4KiB), RAMFC & 2 SYSMEM_COH method buffers!
    NVGa107FifoChannelMemInfo610 mi = {};
    checkBool("GET_CHANNEL_MEM_INFO (112 B) decodes instBlock, RAMFC & 2 method buffers",
              nvGa107FifoQueryChannelMemInfo610(&rm.sess, &rm.core, 0xc1d00050u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &mi) == NV_GSP_RM610_OK &&
              mi.valid && mi.instBlock.aperture == NV_GA107_FIFO_MEM_APERTURE_VIDMEM &&
              mi.instBlock.sizeBytes == 4096ull && mi.ramfc.sizeBytes == 512ull &&
              mi.methodBufCount == 2u && mi.methodBufs[0].aperture == NV_GA107_FIFO_MEM_APERTURE_SYSMEM_COH &&
              mi.methodBufs[1].physBase == 0x100402000ull);

    // 4. Invalid instBlock aperture (INVALID=0), zero instSize, or methodBufCount > 2 fails closed!
    rm.instAp = NV_GA107_FIFO_MEM_APERTURE_INVALID;
    const bool badAp = nvGa107FifoQueryChannelMemInfo610(&rm.sess, &rm.core, 0xc1d00050u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &mi) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.instAp = NV_GA107_FIFO_MEM_APERTURE_VIDMEM; rm.mbCnt = 3u;
    const bool badMb = nvGa107FifoQueryChannelMemInfo610(&rm.sess, &rm.core, 0xc1d00050u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &mi) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.mbCnt = 2u; rm.instSz = 0ull;
    const bool badSz = nvGa107FifoQueryChannelMemInfo610(&rm.sess, &rm.core, 0xc1d00050u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &mi) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.instSz = 4096ull;
    checkBool("invalid instBlock aperture/size or methodBufCount > 2 fails closed", badAp && badMb && badSz);

    // 5. Zero hChannel refused on GET_CHANNEL_MEM_INFO!
    checkBool("zero hChannel refused with ERR_ARGUMENT",
              nvGa107FifoQueryChannelMemInfo610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &mi) == NV_GSP_RM610_ERR_ARGUMENT);

    // 6. GET_USERD_LOCATION decodes SYSMEM + WRITECOMBINED & VIDMEM + UNCACHED!
    NVGa107FifoUserdLocation610 ul = {};
    const bool sysOk = nvGa107FifoQueryUserdLocation610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ul) == NV_GSP_RM610_OK &&
                       ul.valid && ul.inSysmem && ul.attribute == NV_GA107_USERD_ATTR_WRITECOMBINED;
    rm.userdAp = NV_GA107_USERD_APERTURE_VIDMEM; rm.userdAttr = NV_GA107_USERD_ATTR_UNCACHED;
    const bool vidOk = nvGa107FifoQueryUserdLocation610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ul) == NV_GSP_RM610_OK &&
                       ul.valid && !ul.inSysmem && ul.attribute == NV_GA107_USERD_ATTR_UNCACHED;
    checkBool("GET_USERD_LOCATION decodes SYSMEM/WC & VIDMEM/UC accurately", sysOk && vidOk);

    // 7. Out-of-range USERD aperture (>1) or attribute (>2) fails closed!
    rm.userdAp = 2u;
    const bool badU1 = nvGa107FifoQueryUserdLocation610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ul) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.userdAp = 0u; rm.userdAttr = 3u;
    const bool badU2 = nvGa107FifoQueryUserdLocation610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ul) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.userdAttr = NV_GA107_USERD_ATTR_CACHED;
    checkBool("out-of-range USERD aperture (>1) or attribute (>2) fails closed", badU1 && badU2);

    // 8. CONFIG_CTXSW_TIMEOUT enables 2000000 us watchdog & disables with 0 us cleanly!
    checkBool("CONFIG_CTXSW_TIMEOUT enables 2s watchdog & disables cleanly",
              nvGa107FifoConfigCtxswTimeout610(&rm.sess, &rm.core, 2000000u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastTimeout == 2000000u && rm.lastTimeoutEn == 1u &&
              nvGa107FifoConfigCtxswTimeout610(&rm.sess, &rm.core, 0u, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastTimeout == 0u && rm.lastTimeoutEn == 0u);

    // 9. Enabling CTXSW timeout with timeoutUs == 0 refused!
    checkBool("enableTimeout=true with timeoutUs==0 refused with ERR_ARGUMENT",
              nvGa107FifoConfigCtxswTimeout610(&rm.sess, &rm.core, 0u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. RUNLIST_SET_SCHED_POLICY sets INTERLEAVED (1) & restores DEFAULT (0, restore=true)!
    checkBool("RUNLIST_SET_SCHED_POLICY applies INTERLEAVED (1) & restores default",
              nvGa107FifoSetRunlistSchedPolicy610(&rm.sess, &rm.core, NV_GA107_RUNLIST_SCHED_CHANNEL_INTERLEAVED, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastSchedFlags == 0u && rm.lastSchedPol == 1u &&
              nvGa107FifoSetRunlistSchedPolicy610(&rm.sess, &rm.core, NV_GA107_RUNLIST_SCHED_DEFAULT, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastSchedFlags == 1u && rm.lastSchedPol == 0u);

    // 11. Invalid scheduling policy (>2) refused!
    checkBool("schedPolicy > 2 refused with ERR_ARGUMENT",
              nvGa107FifoSetRunlistSchedPolicy610(&rm.sess, &rm.core, 3u, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 12. INTERLEAVED_WDDM (2) accepted cleanly!
    checkBool("INTERLEAVED_WDDM (2) policy accepted cleanly",
              nvGa107FifoSetRunlistSchedPolicy610(&rm.sess, &rm.core, NV_GA107_RUNLIST_SCHED_CHANNEL_INTERLEAVED_WDDM, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastSchedPol == 2u);

    // 13. Channel with 0 method buffers (e.g. CE channel) accepted cleanly!
    rm.mbCnt = 0u;
    checkBool("channel with methodBufCount == 0 accepted cleanly",
              nvGa107FifoQueryChannelMemInfo610(&rm.sess, &rm.core, 0xc1d00051u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &mi) == NV_GSP_RM610_OK &&
              mi.methodBufCount == 0u);
    rm.mbCnt = 2u;

    // 14. Read-only IO refused across all 5 FIFO admin RPCs!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across all 5 FIFO admin RPCs",
              nvGa107FifoQueryPhysicalChannelCount610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &cc) != NV_GSP_RM610_OK &&
              nvGa107FifoQueryChannelMemInfo610(&rm.sess, &rm.core, 0xc1d00050u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &mi) != NV_GSP_RM610_OK &&
              nvGa107FifoQueryUserdLocation610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &ul) != NV_GSP_RM610_OK &&
              nvGa107FifoConfigCtxswTimeout610(&rm.sess, &rm.core, 1000u, true, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107FifoSetRunlistSchedPolicy610(&rm.sess, &rm.core, 0u, false, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK);

    // 15. Unallocated subdevice refused across all 5 FIFO admin RPCs!
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused across all 5 FIFO admin RPCs",
              nvGa107FifoQueryPhysicalChannelCount610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cc) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoQueryChannelMemInfo610(&rm.sess, &noSub, 0xc1d00050u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &mi) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoQueryUserdLocation610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ul) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoConfigCtxswTimeout610(&rm.sess, &noSub, 1000u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoSetRunlistSchedPolicy610(&rm.sess, &noSub, 0u, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. Null output pointers refused cleanly!
    checkBool("null output pointers refused cleanly",
              nvGa107FifoQueryPhysicalChannelCount610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoQueryChannelMemInfo610(&rm.sess, &rm.core, 0xc1d00050u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoQueryUserdLocation610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. Null session or workspace refused cleanly!
    checkBool("null session or workspace refused cleanly",
              nvGa107FifoConfigCtxswTimeout610(nullptr, &rm.core, 1000u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoSetRunlistSchedPolicy610(&rm.sess, &rm.core, 0u, false, &io, &timing, &budget, rm.shared.data(), cap, nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. Saturated physical channels (inUse == maxCh) reports channelsAvailable == 0 cleanly!
    rm.inUseCh = rm.maxCh;
    checkBool("saturated channels (inUse == maxCh) reports 0 available cleanly",
              nvGa107FifoQueryPhysicalChannelCount610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cc) == NV_GSP_RM610_OK &&
              cc.channelsAvailable == 0u);
    rm.inUseCh = 12u;

    // 19. Aperture helper rejects out-of-range aperture code (>3)!
    unsigned char badBlk[24] = {}; put32(badBlk, 4u);
    NVGa107FifoMemBlock610 blk = {};
    checkBool("nvGa107FaDecodeMemBlock rejects unknown aperture > 3",
              !nvGa107FaDecodeMemBlock(badBlk, &blk));

    // 20. Verified ctrl2080fifo.h LP64 wire payload sizes (8/112/8/8/8 B) & command IDs pinned!
    checkBool("verified ctrl2080fifo.h LP64 wire sizes & command IDs pinned",
              NV_GA107_FIFO_PHYS_CH_COUNT_PARAMS_BYTES == 8u &&
              NV_GA107_FIFO_CH_MEM_INFO_PARAMS_BYTES == 112u &&
              NV_GA107_FIFO_USERD_LOC_PARAMS_BYTES == 8u &&
              NV_GA107_FIFO_CTXSW_TIMEOUT_PARAMS_BYTES == 8u &&
              NV_GA107_FIFO_SCHED_POLICY_PARAMS_BYTES == 8u &&
              NV2080_CTRL_CMD_FIFO_GET_CH_MEM_INFO_610 == 0x2080110cu &&
              NV2080_CTRL_CMD_FIFO_RUNLIST_SCHED_POLICY_610 == 0x20801115u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
