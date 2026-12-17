// SPDX-License-Identifier: MIT
// Host-only verification of NVGspRpc610Session.hpp: post-GSP_INIT_DONE
// 610.57.04 live RPC transport, TX free-space polling, wrap-around, async
// event interleaving, CONTINUATION_RECORD reassembly, and session poisoning.
#include "NVGspRpc610Session.hpp"
#include <cstdio>
#include <cstring>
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

static bool checkStatus(const char *label, NVGspRpc610Status got, NVGspRpc610Status want)
{
    ++gChecks;
    if (got != want) {
        ++gFailures;
        std::printf("FAIL: %s got=%s want=%s\n", label,
                    nvGspRpc610StatusName(got), nvGspRpc610StatusName(want));
        return false;
    }
    return true;
}

static NVU32 get32(const unsigned char *p)
{
    return (NVU32)p[0] | ((NVU32)p[1] << 8) | ((NVU32)p[2] << 16) | ((NVU32)p[3] << 24);
}

static void put32(unsigned char *p, NVU32 v)
{
    for (unsigned i = 0; i < 4; ++i) p[i] = static_cast<unsigned char>(v >> (8u * i));
}

static NVU32 xorChecksum(const std::vector<unsigned char> &buf, NVU32 len)
{
    NVU32 sum = 0u;
    const NVU32 padded = (len + 7u) & ~7u;
    for (NVU32 i = 0u; i < padded; i += 4u) sum ^= get32(buf.data() + i);
    return sum;
}

// Independent golden 610.57.04 wire record builder (no production encoder used).
static std::vector<unsigned char> buildWireRecord(
    NVU32 function, NVU32 rpcSequence, NVU32 transportSeq,
    NVU32 rpcResult, NVU32 rpcResultPrivate,
    const std::vector<unsigned char> &payload,
    bool corruptChecksum = false, bool badMctp = false, bool badSig = false)
{
    const NVU32 rpcBytes = 32u + static_cast<NVU32>(payload.size());
    const NVU32 totalBytes = 16u + rpcBytes;
    const NVU32 padded = (totalBytes + 4095u) & ~4095u;
    std::vector<unsigned char> out(padded, 0u);
    put32(out.data() + 0u, badMctp ? 0xdeadbeefu : 0xc0000001u);
    put32(out.data() + 4u, 0x2510de7eu);
    put32(out.data() + 8u, 0u);
    put32(out.data() + 12u, transportSeq);
    put32(out.data() + 16u, 0x03000000u);
    put32(out.data() + 20u, badSig ? 0x11223344u : 0x43505256u);
    put32(out.data() + 24u, rpcBytes);
    put32(out.data() + 28u, function);
    put32(out.data() + 32u, rpcResult);
    put32(out.data() + 36u, rpcResultPrivate);
    put32(out.data() + 40u, rpcSequence);
    put32(out.data() + 44u, 0u);
    if (!payload.empty()) std::memcpy(out.data() + 48u, payload.data(), payload.size());
    NVU32 csum = xorChecksum(out, totalBytes);
    if (corruptChecksum) csum ^= 0x10u;
    put32(out.data() + 8u, csum);
    return out;
}

static NVGspBootCompletionResult makeHealthyCompletion(const NVGspQueuePlan &layout,
                                                       NVU32 rxHeaderOffset = 32u)
{
    NVGspBootCompletionResult r = {};
    r.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE;
    r.stage = NV_GSP_COMPLETION_END;
    r.clockCalls = 12;
    r.lastClockSample = 5000;
    r.clockIssue = NV_GSP_PREFIX_CLOCK_NONE;
    r.sentRpcCount = 2;
    r.txWritePtr = 2;
    r.nextTxTransportSequence = 2;
    r.rxMessageCount = (layout.statusQueueBytes - 4096u) / 4096u;
    r.rxHeaderOffset = rxHeaderOffset;
    r.rxEntryOffset = 4096u;
    r.rxReadPtr = 1;
    r.nextRxTransportSequence = 1;
    r.statusLinked = true;
    r.initDoneObserved = true;
    r.initDoneSuccessful = true;
    r.initDoneConsumed = true;
    r.d3Hot = true;
    r.retainQueueBacking = true;
    r.retainPayloadResources = true;
    return r;
}

struct CapturedTxRecord {
    NVU32 mctp, nvdm, checksum, transportSeq;
    NVU32 version, signature, rpcBytes, function, rpcResult, rpcResultPrivate, rpcSequence;
    std::vector<unsigned char> payload;
};

struct CapturedEvent {
    NVU32 function, sequence;
    std::vector<unsigned char> payload;
};

struct RpcModel {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session session = {};
    std::vector<unsigned char> shared;
    std::vector<unsigned char> txScratch;
    std::vector<unsigned char> rxScratch;

    NVU32 gspTxReadPtr = 2u;
    NVU32 gspTxReadPtrAfterPolls = 0u;
    NVU32 advanceTxReadOnPoll = 0u;
    NVU32 txReadPolls = 0u;
    bool autoConsumeTxOnDoorbell = true;
    bool injectBadTxReadPtr = false;
    bool injectBadRxHead = false;
    bool injectOversizedRxRpcBytes = false;

    NVU32 rxProducer = 1u; // matches completion rxReadPtr == 1
    NVU32 rxVisibleProducer = 1u;
    NVU32 rxNextTransport = 1u;
    NVU32 partialHeadReads = 0u;
    NVU32 headReads = 0u;
    std::vector<std::vector<unsigned char>> rxPending;
    std::size_t rxNextIdx = 0u;
    bool rxInFlightPartial = false;

    std::vector<CapturedTxRecord> sentRecords;
    std::vector<CapturedEvent> dispatchedEvents;
    std::vector<char> opLog;

    NVGspWprU64 now = 6000u;
    NVU32 ioCount = 0u;
    NVU32 failIoAt = 0u;
    NVU32 shortIoAt = 0u;
    NVU32 failClockAt = 0u;
    NVU32 rollbackClockAt = 0u;
    NVU32 failDispatchAt = 0u;
    NVU32 dispatchCount = 0u;
    NVU32 unhealthyAt = 0u;
    NVU32 serviceCount = 0u;
    NVU32 doorbellCount = 0u;
    NVU32 lastDoorbellReg = 0u;
    NVU32 lastDoorbellVal = ~0u;
    bool freezeDelay = false;

    explicit RpcModel(NVU32 statusBytes = 0u, NVU32 rxHdrOff = 32u)
    {
        nvGspBuildQueuePlan610(statusBytes, &layout);
        shared.assign(layout.sharedBytes, 0u);
        txScratch.assign(NV_GSP_QUEUE_ELEMENT_MAX_BYTES, 0xacu);
        rxScratch.assign(NV_GSP_QUEUE_ELEMENT_MAX_BYTES, 0xacu);
        const auto comp = makeHealthyCompletion(layout, rxHdrOff);
        nvGspRpc610InitFromCompletion(&layout, &comp, &session);
        // Seed shared memory headers matching completion end state.
        put32(shared.data() + layout.commandQueueOffset + 16u, session.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, session.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxVisibleProducer);
        put32(shared.data() + layout.statusQueueOffset + session.rxHeaderOffset, gspTxReadPtr);
    }

    void queueReply(NVU32 function, NVU32 rpcSeq, NVU32 rpcResult, NVU32 rpcPriv,
                    const std::vector<unsigned char> &payload,
                    bool badChecksum = false, bool badMctp = false, bool badSig = false,
                    bool wrongTransport = false)
    {
        const NVU32 tseq = wrongTransport ? (rxNextTransport + 5u) : rxNextTransport++;
        rxPending.push_back(buildWireRecord(function, rpcSeq, tseq, rpcResult, rpcPriv,
                                            payload, badChecksum, badMctp, badSig));
    }

    void decodeCommittedTx()
    {
        // Reconstruct the record(s) from gspTxReadPtr up to host txWritePtr.
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + session.txEntryOffset +
                                   gspTxReadPtr * NV_GSP_MSGQ_ENTRY_BYTES;
            const unsigned char *first = shared.data() + firstOff;
            const NVU32 rpcBytes = get32(first + 24u);
            const NVU32 totalBytes = 16u + rpcBytes;
            const NVU32 elements = (totalBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elements * 4096u, 0u);
            for (NVU32 e = 0u; e < elements; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % session.txMessageCount;
                const NVU32 off = layout.commandQueueOffset + session.txEntryOffset + slot * 4096u;
                std::memcpy(linear.data() + e * 4096u, shared.data() + off, 4096u);
            }
            CapturedTxRecord rec = {};
            rec.mctp = get32(linear.data() + 0u);
            rec.nvdm = get32(linear.data() + 4u);
            rec.checksum = xorChecksum(linear, totalBytes);
            rec.transportSeq = get32(linear.data() + 12u);
            rec.version = get32(linear.data() + 16u);
            rec.signature = get32(linear.data() + 20u);
            rec.rpcBytes = rpcBytes;
            rec.function = get32(linear.data() + 28u);
            rec.rpcResult = get32(linear.data() + 32u);
            rec.rpcResultPrivate = get32(linear.data() + 36u);
            rec.rpcSequence = get32(linear.data() + 40u);
            if (rpcBytes >= 32u) {
                rec.payload.assign(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            }
            sentRecords.push_back(rec);
            if (autoConsumeTxOnDoorbell) {
                gspTxReadPtr = (gspTxReadPtr + elements) % session.txMessageCount;
                put32(shared.data() + layout.statusQueueOffset + session.rxHeaderOffset, gspTxReadPtr);
            } else {
                // Stop scanning if we don't advance gspTxReadPtr yet.
                break;
            }
        }
    }

    void produceRxIfReady()
    {
        ++headReads;
        if (!rxInFlightPartial && rxNextIdx < rxPending.size()) {
            const auto &raw = rxPending[rxNextIdx++];
            const NVU32 elements = static_cast<NVU32>(raw.size()) / 4096u;
            for (NVU32 e = 0u; e < elements; ++e) {
                const NVU32 slot = (rxProducer + e) % session.rxMessageCount;
                const NVU32 off = layout.statusQueueOffset + session.rxEntryOffset + slot * 4096u;
                std::memcpy(shared.data() + off, raw.data() + e * 4096u, 4096u);
            }
            if (injectOversizedRxRpcBytes) {
                const NVU32 off = layout.statusQueueOffset + session.rxEntryOffset + rxProducer * 4096u;
                // Claim 65520 bytes (16 elements) on a status queue smaller or with impossible fit
                put32(shared.data() + off + 24u, NV_GSP_RPC610_MAX_RPC_BYTES);
            }
            if (elements > 1u && partialHeadReads > 0u) {
                rxVisibleProducer = (rxProducer + 1u) % session.rxMessageCount;
                rxInFlightPartial = true;
            } else {
                rxVisibleProducer = (rxProducer + elements) % session.rxMessageCount;
            }
            rxProducer = (rxProducer + elements) % session.rxMessageCount;
        } else if (rxInFlightPartial) {
            if (partialHeadReads > 0u) --partialHeadReads;
            if (partialHeadReads == 0u) {
                rxVisibleProducer = rxProducer;
                rxInFlightPartial = false;
            }
        }
        put32(shared.data() + layout.statusQueueOffset + 16u,
              injectBadRxHead ? session.rxMessageCount : rxVisibleProducer);
    }

    bool bumpIo(char kind)
    {
        opLog.push_back(kind);
        ++ioCount;
        if (rollbackClockAt && ioCount == rollbackClockAt) now = 1u;
        return failIoAt && ioCount == failIoAt;
    }

    static NVU32 write32(void *ctx, NVU32 reg, NVU32 val)
    {
        auto &m = *static_cast<RpcModel *>(ctx);
        m.lastDoorbellReg = reg;
        m.lastDoorbellVal = val;
        ++m.doorbellCount;
        if (m.bumpIo('D')) return 0x77u;
        m.decodeCommittedTx();
        return 0u;
    }

    static NVU32 readQueue(void *ctx, const unsigned char *s, NVU32 off,
                           unsigned char *dst, NVU32 n, NVU32 *done)
    {
        auto &m = *static_cast<RpcModel *>(ctx);
        if (m.bumpIo('R')) return 0x88u;
        if (off == m.layout.statusQueueOffset + 16u && n == 4u) {
            m.produceRxIfReady();
        } else if (off == m.layout.statusQueueOffset + m.session.rxHeaderOffset && n == 4u) {
            ++m.txReadPolls;
            if (m.advanceTxReadOnPoll && m.txReadPolls >= m.advanceTxReadOnPoll) {
                m.gspTxReadPtr = m.gspTxReadPtrAfterPolls;
                put32(m.shared.data() + m.layout.statusQueueOffset + m.session.rxHeaderOffset, m.gspTxReadPtr);
            }
            if (m.injectBadTxReadPtr) {
                put32(m.shared.data() + m.layout.statusQueueOffset + m.session.rxHeaderOffset,
                      m.session.txMessageCount);
            }
        }
        if (m.shortIoAt && m.ioCount == m.shortIoAt) {
            *done = n > 1u ? n - 1u : 0u;
            return 0u;
        }
        std::memcpy(dst, s + off, n);
        *done = n;
        return 0u;
    }

    static NVU32 writeQueue(void *ctx, unsigned char *s, NVU32 off,
                            const unsigned char *src, NVU32 n, NVU32 *done)
    {
        auto &m = *static_cast<RpcModel *>(ctx);
        if (m.bumpIo('W')) return 0x99u;
        if (m.shortIoAt && m.ioCount == m.shortIoAt) {
            *done = n > 1u ? n - 1u : 0u;
            return 0u;
        }
        std::memcpy(s + off, src, n);
        *done = n;
        return 0u;
    }

    static NVU32 fence(void *ctx, NVGspBootCompletionFence kind)
    {
        auto &m = *static_cast<RpcModel *>(ctx);
        return m.bumpIo(kind == NV_GSP_COMPLETION_FENCE_STORE ? 'S' : 'F') ? 0x55u : 0u;
    }

    static NVU32 dispatchEvent(void *ctx, const NVGspRpcResponsePlan *plan,
                               const unsigned char *data, NVU32 bytes)
    {
        auto &m = *static_cast<RpcModel *>(ctx);
        ++m.dispatchCount;
        if (m.bumpIo('E')) return 0x66u;
        if (m.failDispatchAt && m.dispatchCount == m.failDispatchAt) return 0x67u;
        CapturedEvent ev = {};
        ev.function = plan->function;
        ev.sequence = plan->sequence;
        if (data && bytes) ev.payload.assign(data, data + bytes);
        m.dispatchedEvents.push_back(ev);
        return 0u;
    }

    static NVU32 service(void *ctx, NVGspBootCompletionHealth *health)
    {
        auto &m = *static_cast<RpcModel *>(ctx);
        ++m.serviceCount;
        if (m.bumpIo('H')) return 0x44u;
        if (m.unhealthyAt && m.serviceCount == m.unhealthyAt) {
            *health = NV_GSP_COMPLETION_RESET_REQUIRED;
            return 0u;
        }
        *health = NV_GSP_COMPLETION_HEALTHY;
        return 0u;
    }

    static bool nowUs(void *ctx, NVGspWprU64 *out)
    {
        auto &m = *static_cast<RpcModel *>(ctx);
        if (m.failClockAt && m.ioCount >= m.failClockAt) return false;
        *out = m.now;
        return true;
    }

    static void delayUs(void *ctx, NVU32 us)
    {
        auto &m = *static_cast<RpcModel *>(ctx);
        if (!m.freezeDelay) m.now += us;
    }

    NVGspRpc610Io io(bool allowWrites = true)
    {
        return {write32, readQueue, writeQueue, fence, dispatchEvent, service, this, allowWrites};
    }

    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }

    static NVGspRpc610Budget budget()
    {
        return {100u, 16u, 64u, 2000u, 20000000ull};
    }
};

static void testInitFromCompletion()
{
    NVGspQueuePlan layout = {};
    nvGspBuildQueuePlan610(0u, &layout);
    const auto good = makeHealthyCompletion(layout, 32u);

    NVGspRpc610Session s = {};
    checkStatus("init from healthy completion succeeds",
                nvGspRpc610InitFromCompletion(&layout, &good, &s), NV_GSP_RPC610_OK);
    checkBool("init carries exact live cursors and header offset",
              s.active && !s.faulted && !s.quarantineQueue &&
              s.txWritePtr == 2u && s.nextTxTransportSequence == 2u &&
              s.rxReadPtr == 1u && s.nextRxTransportSequence == 1u &&
              s.rxHeaderOffset == 32u && s.rxEntryOffset == 4096u &&
              s.nextRpcSequence == 0u && s.lastClockSample == 5000u && s.d3Hot);

    NVGspRpc610Session sentinel = {};
    sentinel.txWritePtr = 0x55u;
    auto bad = good;
    bad.status = NV_GSP_COMPLETION_DISABLED;
    checkStatus("non-init-done completion refused",
                nvGspRpc610InitFromCompletion(&layout, &bad, &sentinel), NV_GSP_RPC610_ERR_COMPLETION);
    checkBool("init refusal leaves output untouched", sentinel.txWritePtr == 0x55u && !sentinel.active);

    bad = good;
    bad.quarantineQueue = true;
    checkStatus("quarantined completion refused",
                nvGspRpc610InitFromCompletion(&layout, &bad, &sentinel), NV_GSP_RPC610_ERR_COMPLETION);

    bad = good;
    bad.rxHeaderOffset = 16u;
    checkStatus("rxHeaderOffset overlapping TX header refused",
                nvGspRpc610InitFromCompletion(&layout, &bad, &sentinel), NV_GSP_RPC610_ERR_LAYOUT);

    bad = good;
    bad.rxHeaderOffset = 33u;
    checkStatus("unaligned rxHeaderOffset refused",
                nvGspRpc610InitFromCompletion(&layout, &bad, &sentinel), NV_GSP_RPC610_ERR_LAYOUT);

    bad = good;
    bad.rxHeaderOffset = 4096u;
    checkStatus("rxHeaderOffset colliding with rxEntryOffset refused",
                nvGspRpc610InitFromCompletion(&layout, &bad, &sentinel), NV_GSP_RPC610_ERR_LAYOUT);
}

static void testDryAndPreflightRefusals()
{
    RpcModel m;
    const std::vector<unsigned char> reqData = {1, 2, 3, 4};
    std::vector<unsigned char> resp(256, 0xee);
    const NVGspRpc610Request req = {NV_GSP_RPC610_FN_GSP_RM_CONTROL, reqData.data(), 4u, true, false};
    const auto ioDry = m.io(false);
    const auto timing = m.timing();
    const auto budget = RpcModel::budget();

    NVGspRpc610CallResult res = {};
    checkStatus("writes-disabled dry call stops atomically",
                nvGspRpc610Call(&m.session, &ioDry, &timing, &budget,
                                m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                &req, resp.data(), static_cast<NVU32>(resp.size()), &res),
                NV_GSP_RPC610_DISABLED);
    checkBool("dry call makes zero callbacks and leaves session healthy",
              m.ioCount == 0u && !m.session.faulted && res.txRecordsPlanned == 1u && resp[0] == 0xee);

    // GetStaticInfo dry call must NOT zero requestScratch.
    std::vector<unsigned char> reqScratch(256, 0x77u);
    checkStatus("GetStaticInfo dry call refuses cleanly",
                nvGspRpc610GetStaticInfo(&m.session, &ioDry, &timing, &budget,
                                         m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                         m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                         m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                         reqScratch.data(), 256u, resp.data(), 256u, &res),
                NV_GSP_RPC610_DISABLED);
    checkBool("GetStaticInfo dry call leaves requestScratch untouched", reqScratch[0] == 0x77u && m.ioCount == 0u);

    // Invalid request function (event range or CONTINUATION_RECORD).
    const auto ioEn = m.io(true);
    auto badReq = req;
    badReq.function = NV_GSP_RPC610_FN_CONTINUATION_RECORD;
    checkStatus("direct CONTINUATION_RECORD function refused",
                nvGspRpc610Call(&m.session, &ioEn, &timing, &budget,
                                m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                &badReq, resp.data(), static_cast<NVU32>(resp.size()), &res),
                NV_GSP_RPC610_ERR_REQUEST);
    badReq.function = NV_GSP_RPC610_EVENT_FIRST;
    checkStatus("event function number refused as request",
                nvGspRpc610Call(&m.session, &ioEn, &timing, &budget,
                                m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                &badReq, resp.data(), static_cast<NVU32>(resp.size()), &res),
                NV_GSP_RPC610_ERR_REQUEST);

    // Alias refusal: responseBuf aliasing request payload.
    std::vector<unsigned char> aliased(64, 0x11u);
    const NVGspRpc610Request aliasReq = {NV_GSP_RPC610_FN_GSP_RM_ALLOC, aliased.data(), 64u, true, false};
    checkStatus("response aliasing payload refused before IO",
                nvGspRpc610Call(&m.session, &ioEn, &timing, &budget,
                                m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                &aliasReq, aliased.data(), 64u, &res),
                NV_GSP_RPC610_ERR_ALIAS);
    checkBool("preflight refusals make zero callbacks", m.ioCount == 0u);
}

static void testSyncAsyncInterleavedAndWrap()
{
    RpcModel m;
    const auto io = m.io(true);
    const auto timing = m.timing();
    const auto budget = RpcModel::budget();

    // Queue an interleaved async event (0x1026) BEFORE the sync GET_GSP_STATIC_INFO reply.
    const std::vector<unsigned char> asyncBody = {0xaa, 0xbb, 0xcc, 0xdd};
    std::vector<unsigned char> staticReply(512u);
    for (std::size_t i = 0; i < staticReply.size(); ++i)
        staticReply[i] = static_cast<unsigned char>((i * 7u + 3u) & 0xffu);
    m.queueReply(0x1026u, 0u, 0u, 0u, asyncBody);
    m.queueReply(NV_GSP_RPC610_FN_GET_GSP_STATIC_INFO, 0u, 0u, 0u, staticReply);

    std::vector<unsigned char> reqScratch(512u, 0x5au);
    std::vector<unsigned char> resp(512u, 0u);
    NVGspRpc610CallResult res = {};
    checkStatus("GET_GSP_STATIC_INFO single-record with interleaved async event succeeds",
                nvGspRpc610GetStaticInfo(&m.session, &io, &timing, &budget,
                                         m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                         m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                         m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                         reqScratch.data(), 512u, resp.data(), 512u, &res),
                NV_GSP_RPC610_OK);
    checkBool("GetStaticInfo zeroed requestScratch and produced golden 610 wire frame",
              reqScratch[0] == 0u && reqScratch[511] == 0u && m.sentRecords.size() == 1u &&
              m.sentRecords[0].mctp == 0xc0000001u && m.sentRecords[0].nvdm == 0x2510de7eu &&
              m.sentRecords[0].checksum == 0u && m.sentRecords[0].transportSeq == 2u &&
              m.sentRecords[0].version == 0x03000000u && m.sentRecords[0].signature == 0x43505256u &&
              m.sentRecords[0].function == NV_GSP_RPC610_FN_GET_GSP_STATIC_INFO &&
              m.sentRecords[0].rpcResult == 0xffffffffu && m.sentRecords[0].rpcResultPrivate == 0xffffffffu &&
              m.sentRecords[0].rpcSequence == 0u && m.sentRecords[0].rpcBytes == 544u);
    checkBool("doorbell targeted only NV_GSP_QUEUE_HEAD_BASE with zero",
              m.doorbellCount == 1u && m.lastDoorbellReg == NV_GSP_QUEUE_HEAD_BASE && m.lastDoorbellVal == 0u);
    checkBool("async event dispatched and static info payload matched byte-for-byte",
              res.rxAsyncDispatched == 1u && m.dispatchedEvents.size() == 1u &&
              m.dispatchedEvents[0].function == 0x1026u && m.dispatchedEvents[0].payload == asyncBody &&
              res.responseCopiedBytes == 512u && resp == staticReply && m.session.nextRpcSequence == 1u);

    // Single-record async RPC must use sequence 0 and NOT increment nextRpcSequence.
    const std::vector<unsigned char> asyncReqBytes = {0x11, 0x22, 0x33};
    const NVGspRpc610Request asyncReq = {NV_GSP_RPC610_FN_FREE, asyncReqBytes.data(), 3u, false, false};
    checkStatus("single-record async RPC succeeds",
                nvGspRpc610Call(&m.session, &io, &timing, &budget,
                                m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                &asyncReq, nullptr, 0u, &res),
                NV_GSP_RPC610_OK);
    checkBool("single-record async RPC used seq 0 and preserved nextRpcSequence",
              m.sentRecords.size() == 2u && m.sentRecords[1].rpcSequence == 0u &&
              m.sentRecords[1].transportSeq == 3u && m.session.nextRpcSequence == 1u && !res.responseObserved);

    // Matched non-zero rpc_result reports ERR_RPC_RESULT WITHOUT poisoning the session.
    m.queueReply(NV_GSP_RPC610_FN_GSP_RM_ALLOC, 1u, 0x00000056u, 0x1234u, {0xfe});
    const NVGspRpc610Request allocReq = {NV_GSP_RPC610_FN_GSP_RM_ALLOC, asyncReqBytes.data(), 3u, true, false};
    checkStatus("matched RM error returns ERR_RPC_RESULT",
                nvGspRpc610Call(&m.session, &io, &timing, &budget,
                                m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                &allocReq, resp.data(), 64u, &res),
                NV_GSP_RPC610_ERR_RPC_RESULT);
    checkBool("matched RM error preserves codes and keeps session healthy",
              res.rpcResult == 0x56u && res.rpcResultPrivate == 0x1234u &&
              !m.session.faulted && !res.sessionPoisoned && m.session.nextRpcSequence == 2u);

    // Drive TX + RX ring wrap-around over 70 consecutive RPCs (queue has 63 slots).
    bool wrapAllOk = true;
    for (NVU32 i = 0u; i < 70u; ++i) {
        const std::vector<unsigned char> body = {static_cast<unsigned char>(i), 0x42u};
        m.queueReply(NV_GSP_RPC610_FN_GSP_RM_CONTROL, 2u + i, 0u, 0u, body);
        const NVGspRpc610Request wrapReq = {NV_GSP_RPC610_FN_GSP_RM_CONTROL, body.data(), 2u, true, false};
        if (nvGspRpc610Call(&m.session, &io, &timing, &budget,
                            m.shared.data(), static_cast<NVU32>(m.shared.size()),
                            m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                            m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                            &wrapReq, resp.data(), 64u, &res) != NV_GSP_RPC610_OK ||
            res.responseCopiedBytes != 2u || resp[0] != static_cast<unsigned char>(i)) {
            wrapAllOk = false;
            break;
        }
    }
    checkBool("70 back-to-back RPCs wrap both TX and RX 63-slot rings cleanly",
              wrapAllOk && m.session.nextRpcSequence == 72u && m.session.txWritePtr == 12u &&
              m.session.rxReadPtr == 11u);
}

static void testContinuationRecordsAndErrorDrain()
{
    RpcModel m;
    const auto io = m.io(true);
    const auto timing = m.timing();
    const auto budget = RpcModel::budget();

    // 140,000-byte payload spans 3 records: 65488 + 65488 + 9024.
    const NVU32 largeBytes = 140000u;
    std::vector<unsigned char> largeReq(largeBytes);
    std::vector<unsigned char> largeReply(largeBytes);
    for (NVU32 i = 0u; i < largeBytes; ++i) {
        largeReq[i] = static_cast<unsigned char>((i * 13u + 5u) & 0xffu);
        largeReply[i] = static_cast<unsigned char>((i * 29u + 11u) & 0xffu);
    }
    const std::vector<unsigned char> chunk0(largeReply.begin(), largeReply.begin() + 65488);
    const std::vector<unsigned char> chunk1(largeReply.begin() + 65488, largeReply.begin() + 130976);
    const std::vector<unsigned char> chunk2(largeReply.begin() + 130976, largeReply.end());
    // Interleave an async event right between continuation chunk 1 and chunk 2!
    m.queueReply(NV_GSP_RPC610_FN_GSP_RM_CONTROL, 0u, 0u, 0u, chunk0);
    m.queueReply(NV_GSP_RPC610_FN_CONTINUATION_RECORD, 1u, 0u, 0u, chunk1);
    m.queueReply(0x1006u, 0u, 0u, 0u, {0xde, 0xad});
    m.queueReply(NV_GSP_RPC610_FN_CONTINUATION_RECORD, 2u, 0u, 0u, chunk2);
    // Also exercise partial-record visibility on multi-element RX.
    m.partialHeadReads = 2u;

    std::vector<unsigned char> resp(largeBytes, 0u);
    const NVGspRpc610Request req = {NV_GSP_RPC610_FN_GSP_RM_CONTROL, largeReq.data(), largeBytes, true, true};
    NVGspRpc610CallResult res = {};
    checkStatus("3-record bidirectional CONTINUATION_RECORD RPC succeeds",
                nvGspRpc610Call(&m.session, &io, &timing, &budget,
                                m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                &req, resp.data(), largeBytes, &res),
                NV_GSP_RPC610_OK);
    checkBool("all 3 TX records carried consecutive sequences and exact chunk payloads",
              m.sentRecords.size() == 3u &&
              m.sentRecords[0].function == NV_GSP_RPC610_FN_GSP_RM_CONTROL && m.sentRecords[0].rpcSequence == 0u &&
              m.sentRecords[1].function == NV_GSP_RPC610_FN_CONTINUATION_RECORD && m.sentRecords[1].rpcSequence == 1u &&
              m.sentRecords[2].function == NV_GSP_RPC610_FN_CONTINUATION_RECORD && m.sentRecords[2].rpcSequence == 2u &&
              m.sentRecords[0].payload.size() == 65488u && m.sentRecords[2].payload.size() == 9024u);
    checkBool("reassembled 140000-byte reply matches golden bytes with interleaved event & partial wait",
              res.rxContinuationRecords == 2u && res.rxAsyncDispatched == 1u &&
              res.rxPartialRecords >= 1u && res.responseCopiedBytes == largeBytes && resp == largeReply);

    // Multi-record error result: must drain continuation replies BEFORE returning ERR_RPC_RESULT.
    const NVU32 twoRecBytes = 70000u;
    std::vector<unsigned char> req2(twoRecBytes, 0x33u), resp2(twoRecBytes, 0u);
    m.queueReply(NV_GSP_RPC610_FN_GET_GSP_STATIC_INFO, 3u, 0x0000001fu, 0x77u, std::vector<unsigned char>(65488u, 0u));
    m.queueReply(NV_GSP_RPC610_FN_CONTINUATION_RECORD, 4u, 0u, 0u, std::vector<unsigned char>(4512u, 0u));
    // Queue a healthy follow-up RPC (seq 5) to prove the RX queue stayed synchronized!
    m.queueReply(NV_GSP_RPC610_FN_FREE, 5u, 0u, 0u, {0x99u});
    const NVGspRpc610Request errLarge = {NV_GSP_RPC610_FN_GET_GSP_STATIC_INFO, req2.data(), twoRecBytes, true, true};
    checkStatus("multi-record error result returns ERR_RPC_RESULT after draining continuation",
                nvGspRpc610Call(&m.session, &io, &timing, &budget,
                                m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                &errLarge, resp2.data(), twoRecBytes, &res),
                NV_GSP_RPC610_ERR_RPC_RESULT);
    checkBool("continuation record drained before reporting RM error",
              res.rxContinuationRecords == 1u && res.rpcResult == 0x1fu && !m.session.faulted);

    const NVGspRpc610Request nextReq = {NV_GSP_RPC610_FN_FREE, req2.data(), 4u, true, false};
    checkStatus("follow-up RPC after drained multi-record error succeeds",
                nvGspRpc610Call(&m.session, &io, &timing, &budget,
                                m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                &nextReq, resp2.data(), 64u, &res),
                NV_GSP_RPC610_OK);
    checkBool("follow-up RPC received exact synchronized payload", res.responseCopiedBytes == 1u && resp2[0] == 0x99u);
}

static void testTxSpacePollingAndFaultPoisoning()
{
    // 1. TX queue full -> poll peer rxHeaderOffset until GSP consumes entries -> succeed.
    {
        RpcModel m;
        // Fill TX virtually: txWritePtr = 62, txReadPtrCached = 0 => 0 free slots (63 total, 1 reserved).
        m.session.txWritePtr = 62u;
        m.session.txReadPtrCached = 0u;
        m.gspTxReadPtr = 0u;
        m.autoConsumeTxOnDoorbell = false;
        m.advanceTxReadOnPoll = 3u;
        m.gspTxReadPtrAfterPolls = 4u;
        put32(m.shared.data() + m.layout.commandQueueOffset + 16u, 62u);
        put32(m.shared.data() + m.layout.statusQueueOffset + m.session.rxHeaderOffset, 0u);
        m.queueReply(NV_GSP_RPC610_FN_FREE, 0u, 0u, 0u, {0x5au});
        const auto io = m.io(true);
        const auto timing = m.timing();
        const auto budget = RpcModel::budget();
        const unsigned char p = 1u;
        unsigned char out[8] = {};
        const NVGspRpc610Request req = {NV_GSP_RPC610_FN_FREE, &p, 1u, true, false};
        NVGspRpc610CallResult res = {};
        checkStatus("TX free-space wait polls SWAP_RX peer readPtr and succeeds",
                    nvGspRpc610Call(&m.session, &io, &timing, &budget,
                                    m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                    m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                    m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                    &req, out, sizeof(out), &res),
                    NV_GSP_RPC610_OK);
        checkBool("TX wait polled 3 times and updated cached readPtr",
                  res.txWaitAttempts == 3u && m.session.txReadPtrCached == 4u && out[0] == 0x5au);
    }

    // 2. Out-of-range peer txReadPtr poisons session.
    {
        RpcModel m;
        m.session.txWritePtr = 62u;
        m.session.txReadPtrCached = 0u;
        m.injectBadTxReadPtr = true;
        const auto io = m.io(true);
        const auto timing = m.timing();
        const auto budget = RpcModel::budget();
        const unsigned char p = 1u;
        unsigned char out[8] = {};
        const NVGspRpc610Request req = {NV_GSP_RPC610_FN_FREE, &p, 1u, true, false};
        NVGspRpc610CallResult res = {};
        checkStatus("out-of-range txReadPtr fails with ERR_TX_POINTER",
                    nvGspRpc610Call(&m.session, &io, &timing, &budget,
                                    m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                    m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                    m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                    &req, out, sizeof(out), &res),
                    NV_GSP_RPC610_ERR_TX_POINTER);
        checkBool("bad txReadPtr poisoned session and quarantined queue",
                  m.session.faulted && m.session.quarantineQueue && res.sessionPoisoned);
        const NVU32 before = m.ioCount;
        checkStatus("poisoned session refuses follow-up call with zero IO",
                    nvGspRpc610Call(&m.session, &io, &timing, &budget,
                                    m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                    m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                    m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                    &req, out, sizeof(out), &res),
                    NV_GSP_RPC610_ERR_FAULTED);
        checkBool("poisoned refusal issued zero callbacks", m.ioCount == before);
    }

    // 2b. TX full timeout when peer txReadPtr never advances.
    {
        RpcModel m;
        m.session.txWritePtr = 62u;
        m.session.txReadPtrCached = 0u;
        m.autoConsumeTxOnDoorbell = false;
        put32(m.shared.data() + m.layout.commandQueueOffset + 16u, 62u);
        put32(m.shared.data() + m.layout.statusQueueOffset + m.session.rxHeaderOffset, 0u);
        const auto io = m.io(true);
        const auto timing = m.timing();
        auto budget = RpcModel::budget();
        budget.defaultRpcTimeoutUs = 1000000u;
        budget.pollIntervalUs = 500000u;
        budget.maxTxWaitAttempts = 5u;
        const unsigned char p = 1u;
        unsigned char out[8] = {};
        const NVGspRpc610Request req = {NV_GSP_RPC610_FN_FREE, &p, 1u, true, false};
        NVGspRpc610CallResult res = {};
        checkStatus("persistent TX full times out with ERR_TX_FULL_TIMEOUT",
                    nvGspRpc610Call(&m.session, &io, &timing, &budget,
                                    m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                    m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                    m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                    &req, out, sizeof(out), &res),
                    NV_GSP_RPC610_ERR_TX_FULL_TIMEOUT);
        checkBool("TX full timeout poisoned session", m.session.faulted && res.sessionPoisoned);
    }

    // 2c. Multi-record async RPC advances nextRpcSequence across all chunks,
    //     and single-record reply exceeding responseCapacity consumes cleanly.
    {
        RpcModel m;
        const auto io = m.io(true);
        const auto timing = m.timing();
        const auto budget = RpcModel::budget();
        std::vector<unsigned char> asyncLarge(70000u, 0x22u);
        const NVGspRpc610Request reqAsyncLarge = {NV_GSP_RPC610_FN_GSP_RM_CONTROL, asyncLarge.data(), 70000u, false, false};
        NVGspRpc610CallResult res = {};
        checkStatus("multi-record async RPC succeeds",
                    nvGspRpc610Call(&m.session, &io, &timing, &budget,
                                    m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                    m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                    m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                    &reqAsyncLarge, nullptr, 0u, &res),
                    NV_GSP_RPC610_OK);
        checkBool("multi-record async sent primary + CONTINUATION_RECORD and advanced sequence by 2",
                  m.sentRecords.size() == 2u &&
                  m.sentRecords[0].function == NV_GSP_RPC610_FN_GSP_RM_CONTROL && m.sentRecords[0].rpcSequence == 0u &&
                  m.sentRecords[1].function == NV_GSP_RPC610_FN_CONTINUATION_RECORD && m.sentRecords[1].rpcSequence == 1u &&
                  m.session.nextRpcSequence == 2u);

        // Multi-record GET_GSP_STATIC_INFO (> 65488 bytes -> automatic continuation).
        const NVU32 bigStatic = 70000u;
        std::vector<unsigned char> staticReq(bigStatic, 0x99u), staticResp(bigStatic, 0u), golden(bigStatic);
        for (NVU32 i = 0u; i < bigStatic; ++i) golden[i] = static_cast<unsigned char>((i * 5u + 1u) & 0xffu);
        m.queueReply(NV_GSP_RPC610_FN_GET_GSP_STATIC_INFO, 2u, 0u, 0u,
                     std::vector<unsigned char>(golden.begin(), golden.begin() + 65488));
        m.queueReply(NV_GSP_RPC610_FN_CONTINUATION_RECORD, 3u, 0u, 0u,
                     std::vector<unsigned char>(golden.begin() + 65488, golden.end()));
        checkStatus("multi-record GetStaticInfo automatically uses continuation and reassembles",
                    nvGspRpc610GetStaticInfo(&m.session, &io, &timing, &budget,
                                             m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                             m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                             m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                             staticReq.data(), bigStatic, staticResp.data(), bigStatic, &res),
                    NV_GSP_RPC610_OK);
        checkBool("multi-record GetStaticInfo zeroed request and matched 70000-byte reply",
                  staticReq[0] == 0u && staticReq[bigStatic - 1u] == 0u &&
                  res.rxContinuationRecords == 1u && staticResp == golden && m.session.nextRpcSequence == 4u);

        // Single-record reply larger than responseCapacity reports ERR_RESPONSE_CAPACITY
        // while keeping RX synchronized for the next RPC.
        m.queueReply(NV_GSP_RPC610_FN_FREE, 4u, 0u, 0u, std::vector<unsigned char>(64u, 0xabu));
        m.queueReply(NV_GSP_RPC610_FN_FREE, 5u, 0u, 0u, {0x3cu});
        unsigned char tinyOut[8] = {};
        const unsigned char p = 1u;
        const NVGspRpc610Request smallReq = {NV_GSP_RPC610_FN_FREE, &p, 1u, true, false};
        checkStatus("oversized single-record reply reports ERR_RESPONSE_CAPACITY",
                    nvGspRpc610Call(&m.session, &io, &timing, &budget,
                                    m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                    m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                    m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                    &smallReq, tinyOut, sizeof(tinyOut), &res),
                    NV_GSP_RPC610_ERR_RESPONSE_CAPACITY);
        checkBool("response capacity overflow consumed record and kept session healthy",
                  res.responseBytes == 64u && res.responseCopiedBytes == 0u && !m.session.faulted);
        checkStatus("follow-up RPC after response capacity overflow stays synchronized",
                    nvGspRpc610Call(&m.session, &io, &timing, &budget,
                                    m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                    m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                    m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                    &smallReq, tinyOut, sizeof(tinyOut), &res),
                    NV_GSP_RPC610_OK);
        checkBool("synchronized follow-up read exact byte", tinyOut[0] == 0x3cu);
    }

    // 2d. Oversized RX record claiming >= rxMessageCount elements fails immediately without timeout.
    {
        RpcModel m(65536u, 32u); // status queue has 15 slots; 65520 bytes claims 16 elements!
        m.injectOversizedRxRpcBytes = true;
        m.queueReply(NV_GSP_RPC610_FN_FREE, 0u, 0u, 0u, {1});
        const auto io = m.io(true);
        const auto timing = m.timing();
        const auto budget = RpcModel::budget();
        const unsigned char p = 1u;
        unsigned char out[8] = {};
        const NVGspRpc610Request req = {NV_GSP_RPC610_FN_FREE, &p, 1u, true, false};
        NVGspRpc610CallResult res = {};
        checkStatus("RX record claiming >= rxMessageCount elements fails immediately as ERR_RECORD",
                    nvGspRpc610Call(&m.session, &io, &timing, &budget,
                                    m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                    m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                    m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                    &req, out, sizeof(out), &res),
                    NV_GSP_RPC610_ERR_RECORD);
        checkBool("impossible RX record size did not spin as partial record",
                  res.rxReceiveAttempts == 1u && res.rxPartialRecords == 0u && m.session.faulted);
    }

    // 3. Checksum error, wrong transport sequence, unexpected non-event reply, unhealthy service,
    //    bad RX head, pending rpc_result, short IO, clock rollback.
    struct FaultCase {
        const char *name;
        NVGspRpc610Status want;
        int mode;
    };
    const FaultCase cases[] = {
        {"bad RX checksum poisons session", NV_GSP_RPC610_ERR_CHECKSUM, 0},
        {"stale/wrong RX transport sequence poisons session", NV_GSP_RPC610_ERR_TRANSPORT_SEQUENCE, 1},
        {"unexpected non-event reply poisons session", NV_GSP_RPC610_ERR_UNEXPECTED_REPLY, 2},
        {"pending rpc_result in reply rejected as invalid record", NV_GSP_RPC610_ERR_RECORD, 3},
        {"corrupt MCTP header rejected as invalid record", NV_GSP_RPC610_ERR_RECORD, 4},
        {"corrupt VRPC signature rejected as invalid record", NV_GSP_RPC610_ERR_RECORD, 5},
        {"out-of-range RX head rejected", NV_GSP_RPC610_ERR_RX_POINTER, 6},
        {"unhealthy service fails with ERR_HEALTH", NV_GSP_RPC610_ERR_HEALTH, 7},
        {"short queue IO fails with ERR_SHORT_IO", NV_GSP_RPC610_ERR_SHORT_IO, 8},
        {"clock rollback fails with ERR_CLOCK", NV_GSP_RPC610_ERR_CLOCK, 9},
        {"RX timeout fails with ERR_RX_TIMEOUT", NV_GSP_RPC610_ERR_RX_TIMEOUT, 10},
        {"failed async event dispatch fails with ERR_DISPATCH", NV_GSP_RPC610_ERR_DISPATCH, 11},
    };
    for (const auto &tc : cases) {
        RpcModel m;
        auto budget = RpcModel::budget();
        switch (tc.mode) {
        case 0: m.queueReply(NV_GSP_RPC610_FN_FREE, 0u, 0u, 0u, {1}, true); break;
        case 1: m.queueReply(NV_GSP_RPC610_FN_FREE, 0u, 0u, 0u, {1}, false, false, false, true); break;
        case 2: m.queueReply(NV_GSP_RPC610_FN_GSP_RM_ALLOC, 0u, 0u, 0u, {1}); break;
        case 3: m.queueReply(NV_GSP_RPC610_FN_FREE, 0u, 0xffffffffu, 0u, {1}); break;
        case 4: m.queueReply(NV_GSP_RPC610_FN_FREE, 0u, 0u, 0u, {1}, false, true); break;
        case 5: m.queueReply(NV_GSP_RPC610_FN_FREE, 0u, 0u, 0u, {1}, false, false, true); break;
        case 6: m.injectBadRxHead = true; break;
        case 7: m.unhealthyAt = 1u; break;
        case 8: m.shortIoAt = 1u; break;
        case 9: m.rollbackClockAt = 1u; break;
        case 10: budget.defaultRpcTimeoutUs = 200u; budget.pollIntervalUs = 100u; budget.maxReceiveAttempts = 10u; break;
        case 11: m.queueReply(0x1026u, 0u, 0u, 0u, {1}); m.failDispatchAt = 1u; break;
        default: break;
        }
        const auto io = m.io(true);
        const auto timing = m.timing();
        const unsigned char p = 1u;
        unsigned char out[16] = {};
        const NVGspRpc610Request req = {NV_GSP_RPC610_FN_FREE, &p, 1u, true, false};
        NVGspRpc610CallResult res = {};
        const auto got = nvGspRpc610Call(&m.session, &io, &timing, &budget,
                                         m.shared.data(), static_cast<NVU32>(m.shared.size()),
                                         m.txScratch.data(), static_cast<NVU32>(m.txScratch.size()),
                                         m.rxScratch.data(), static_cast<NVU32>(m.rxScratch.size()),
                                         &req, out, sizeof(out), &res);
        checkStatus(tc.name, got, tc.want);
        checkBool(tc.name, m.session.faulted && m.session.quarantineQueue && res.sessionPoisoned);
    }
}

int main()
{
    testInitFromCompletion();
    testDryAndPreflightRefusals();
    testSyncAsyncInterleavedAndWrap();
    testContinuationRecordsAndErrorDrain();
    testTxSpacePollingAndFaultPoisoning();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
