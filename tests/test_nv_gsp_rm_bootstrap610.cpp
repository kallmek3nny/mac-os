// SPDX-License-Identifier: MIT
// Host-only verification of NVGspRmBootstrap610.hpp:
//   - 1600-byte 610.57.04 GspStaticConfigInfo parser & WPR cross-check
//   - GSP_RM_ALLOC, GSP_RM_CONTROL (incl. COPYOUT_ON_ERROR and large continuation),
//     and FREE wire codecs
//   - Full post-GSP_INIT_DONE RM bootstrap (StaticInfo -> Root -> Device ->
//     Subdevice -> VASpace -> CE_GET_CAPS_V2 -> Copy-Engine TSG) and strict
//     reverse-order teardown over NVGspRpc610Session.
#include "NVGspRmBootstrap610.hpp"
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

static bool checkStatus(const char *label, NVGspRm610Status got, NVGspRm610Status want)
{
    ++gChecks;
    if (got != want) {
        ++gFailures;
        std::printf("FAIL: %s got=%s want=%s\n", label,
                    nvGspRm610StatusName(got), nvGspRm610StatusName(want));
        return false;
    }
    return true;
}

static NVU32 get32(const unsigned char *p)
{
    return (NVU32)p[0] | ((NVU32)p[1] << 8) | ((NVU32)p[2] << 16) | ((NVU32)p[3] << 24);
}

static void put16(unsigned char *p, NVU32 v)
{
    p[0] = static_cast<unsigned char>(v & 0xffu);
    p[1] = static_cast<unsigned char>((v >> 8) & 0xffu);
}

static void put32(unsigned char *p, NVU32 v)
{
    for (unsigned i = 0; i < 4; ++i) p[i] = static_cast<unsigned char>(v >> (8u * i));
}

static void put64(unsigned char *p, NVGspWprU64 v)
{
    put32(p, static_cast<NVU32>(v & 0xffffffffull));
    put32(p + 4u, static_cast<NVU32>(v >> 32));
}

static std::vector<unsigned char> buildWireRecord(
    NVU32 function, NVU32 rpcSequence, NVU32 transportSeq, NVU32 rpcResult,
    const std::vector<unsigned char> &payload)
{
    const NVU32 rpcBytes = 32u + static_cast<NVU32>(payload.size());
    const NVU32 totalBytes = 16u + rpcBytes;
    const NVU32 padded = (totalBytes + 4095u) & ~4095u;
    std::vector<unsigned char> out(padded, 0u);
    put32(out.data() + 0u, 0xc0000001u);
    put32(out.data() + 4u, 0x2510de7eu);
    put32(out.data() + 12u, transportSeq);
    put32(out.data() + 16u, 0x03000000u);
    put32(out.data() + 20u, 0x43505256u);
    put32(out.data() + 24u, rpcBytes);
    put32(out.data() + 28u, function);
    put32(out.data() + 32u, rpcResult);
    put32(out.data() + 36u, 0u);
    put32(out.data() + 40u, rpcSequence);
    put32(out.data() + 44u, 0u);
    if (!payload.empty()) std::memcpy(out.data() + 48u, payload.data(), payload.size());
    NVU32 csum = 0u;
    const NVU32 aligned = (totalBytes + 7u) & ~7u;
    for (NVU32 i = 0u; i < aligned; i += 4u) csum ^= get32(out.data() + i);
    put32(out.data() + 8u, csum);
    return out;
}

static std::vector<unsigned char> makeGoldenStaticInfoWire()
{
    std::vector<unsigned char> buf(NV_GSP_STATIC_INFO_610_BYTES, 0u);
    put32(buf.data() + 320u, 2u); // numFBRegions
    // Region 0: usable VRAM 0 .. 0x0fffffffull
    put64(buf.data() + 328u + 0u, 0ull);
    put64(buf.data() + 328u + 8u, 0x0fffffffull);
    put32(buf.data() + 328u + 24u, 100u);
    buf[328u + 28u] = 1u; // supportCompressed
    buf[328u + 29u] = 1u; // supportISO
    buf[328u + 30u] = 0u; // bProtected
    put32(buf.data() + 328u + 52u, 1u);
    // Region 1: WPR protected 0x10000000 .. 0x123ffffff
    put64(buf.data() + 328u + 56u + 0u, 0x10000000ull);
    put64(buf.data() + 328u + 56u + 8u, 0x123ffffffull);
    buf[328u + 56u + 30u] = 1u; // bProtected
    put32(buf.data() + 328u + 56u + 52u, 2u);

    buf[1224u] = 1u; // bPdiValid
    put64(buf.data() + 1232u, 0x0102030405060708ull);
    put32(buf.data() + 1324u, 0x0000001fu); // engineCaps[0]
    put32(buf.data() + 1328u, 0x00000003u); // engineCaps[1]
    put32(buf.data() + 1332u, 0x00000000u); // engineCaps[2]
    buf[1336u] = 0u; // poisonFuseEnabled
    put64(buf.data() + 1344u, 0x124000000ull); // fb_length
    const char *longName = "NVIDIA GeForce RTX 3050 Laptop GPU";
    const char *shortName = "GA107-M";
    std::memcpy(buf.data() + 1352u, longName, std::strlen(longName) + 1u);
    std::memcpy(buf.data() + 1416u, shortName, std::strlen(shortName) + 1u);
    buf[1488u] = 1u; // bIsMobile
    put16(buf.data() + 1494u, 35u);
    put16(buf.data() + 1496u, 100u);
    put64(buf.data() + 1504u, 0x120000000ull); // bar1PdeBase
    put64(buf.data() + 1512u, 0x120010000ull); // bar2PdeBase
    buf[1520u] = 1u; // bVbiosValid
    put32(buf.data() + 1524u, 0x1462u);
    put32(buf.data() + 1528u, 0x132bu);
    put32(buf.data() + 1532u, 0x94070200u);
    put32(buf.data() + 1536u, 0x00000051u);
    put32(buf.data() + 1544u, 0xc1d00001u); // hInternalClient
    put32(buf.data() + 1548u, 0xc1d00002u); // hInternalDevice
    put32(buf.data() + 1552u, 0xc1d00003u); // hInternalSubdevice
    buf[1559u] = 1u; // bIsGpuUefi
    buf[1560u] = 1u; // bIsEfiInit
    put32(buf.data() + 1564u, 0x11111111u);
    put32(buf.data() + 1568u, 0x22222222u);
    put32(buf.data() + 1572u, 0x33333333u);
    put64(buf.data() + 1576u, 0x122000000ull); // nonWprHeapOffset
    put64(buf.data() + 1584u, 0x123400000ull); // frtsOffset
    buf[1592u] = 0u; // bBusResetRequired
    return buf;
}

struct CapturedRmOp {
    NVU32 rpcFn;
    NVU32 rpcSeq;
    NVU32 hClient, hParent, hObject, hClassOrCmd;
    std::vector<unsigned char> rawPayload;
};

struct RmServerSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session session = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u;
    NVU32 rxProducer = 1u;
    NVU32 rxNextTransport = 1u;
    NVGspWprU64 now = 10000u;
    NVU32 ioCount = 0u;

    std::vector<unsigned char> staticInfoWire;
    std::vector<CapturedRmOp> ops;
    std::vector<NVU32> freedHandles;
    NVU32 failAllocClass = 0u;
    NVU32 failAllocRmStatus = 0x0000001fu;
    NVU32 failCtrlCmd = 0u;
    NVU32 failCtrlRmStatus = 0x00000040u;
    NVU32 failFreeHandle = 0u;
    bool poisonOnFreeHandle = false;
    unsigned char ceCapsReply[2] = {0x55u, 0xaau};

    // Pending large continuation assembly on simulated GSP side
    bool inLargeCtrl = false;
    NVU32 largeFirstSeq = 0u;
    NVU32 largeExpectedTotal = 0u;
    std::vector<unsigned char> largeAccum;

    RmServerSim()
    {
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE;
        comp.stage = NV_GSP_COMPLETION_END;
        comp.clockCalls = 8u;
        comp.lastClockSample = 9000u;
        comp.sentRpcCount = 2u;
        comp.txWritePtr = 2u;
        comp.nextTxTransportSequence = 2u;
        comp.rxMessageCount = (layout.statusQueueBytes - 4096u) / 4096u;
        comp.rxHeaderOffset = 32u;
        comp.rxEntryOffset = 4096u;
        comp.rxReadPtr = 1u;
        comp.nextRxTransportSequence = 1u;
        comp.statusLinked = comp.initDoneObserved = comp.initDoneSuccessful = comp.initDoneConsumed = true;
        nvGspRpc610InitFromCompletion(&layout, &comp, &session);
        put32(shared.data() + layout.commandQueueOffset + 16u, session.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, session.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + session.rxHeaderOffset, gspTxReadPtr);
        staticInfoWire = makeGoldenStaticInfoWire();
    }

    void enqueueRx(const std::vector<unsigned char> &raw)
    {
        const NVU32 elements = static_cast<NVU32>(raw.size()) / 4096u;
        for (NVU32 e = 0u; e < elements; ++e) {
            const NVU32 slot = (rxProducer + e) % session.rxMessageCount;
            const NVU32 off = layout.statusQueueOffset + session.rxEntryOffset + slot * 4096u;
            std::memcpy(shared.data() + off, raw.data() + e * 4096u, 4096u);
        }
        rxProducer = (rxProducer + elements) % session.rxMessageCount;
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
    }

    void handleIncomingTx()
    {
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + session.txEntryOffset + gspTxReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared.data() + firstOff + 24u);
            const NVU32 elements = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elements * 4096u, 0u);
            for (NVU32 e = 0u; e < elements; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % session.txMessageCount;
                const NVU32 off = layout.commandQueueOffset + session.txEntryOffset + slot * 4096u;
                std::memcpy(linear.data() + e * 4096u, shared.data() + off, 4096u);
            }
            gspTxReadPtr = (gspTxReadPtr + elements) % session.txMessageCount;
            put32(shared.data() + layout.statusQueueOffset + session.rxHeaderOffset, gspTxReadPtr);

            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            const std::vector<unsigned char> payload(linear.data() + 48u, linear.data() + 16u + rpcBytes);

            if (fn == NV_GSP_RPC610_FN_GET_GSP_STATIC_INFO) {
                ops.push_back({fn, seq, 0u, 0u, 0u, 0u, payload});
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, staticInfoWire));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_ALLOC) {
                const NVU32 hClient = get32(payload.data() + 0u);
                const NVU32 hParent = get32(payload.data() + 4u);
                const NVU32 hObject = get32(payload.data() + 8u);
                const NVU32 hClass = get32(payload.data() + 12u);
                ops.push_back({fn, seq, hClient, hParent, hObject, hClass, payload});
                std::vector<unsigned char> reply = payload;
                const NVU32 rmSt = (failAllocClass && hClass == failAllocClass) ? failAllocRmStatus : 0u;
                put32(reply.data() + 16u, rmSt);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_CONTROL) {
                const NVU32 paramsSize = get32(payload.data() + 16u);
                const NVU32 totalNeeded = NV_GSP_RM_CONTROL_610_HEADER_BYTES + paramsSize;
                if (totalNeeded > payload.size()) {
                    inLargeCtrl = true;
                    largeFirstSeq = seq;
                    largeExpectedTotal = totalNeeded;
                    largeAccum = payload;
                } else {
                    const NVU32 hClient = get32(payload.data() + 0u);
                    const NVU32 hObject = get32(payload.data() + 4u);
                    const NVU32 cmd = get32(payload.data() + 8u);
                    ops.push_back({fn, seq, hClient, 0u, hObject, cmd, payload});
                    std::vector<unsigned char> reply = payload;
                    const NVU32 rmSt = (failCtrlCmd && cmd == failCtrlCmd) ? failCtrlRmStatus : 0u;
                    put32(reply.data() + 12u, rmSt);
                    if (cmd == NV_GSP_RM_CTRL_CMD_CE_GET_CAPS_V2 && reply.size() >= 48u) {
                        reply[44u] = ceCapsReply[0];
                        reply[45u] = ceCapsReply[1];
                    } else if (reply.size() > 40u) {
                        reply[40u] ^= 0xffu; // mutate payload to test copyout / copyout-on-error
                    }
                    enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
                }
            } else if (fn == NV_GSP_RPC610_FN_CONTINUATION_RECORD && inLargeCtrl) {
                largeAccum.insert(largeAccum.end(), payload.begin(), payload.end());
                if (largeAccum.size() >= largeExpectedTotal) {
                    inLargeCtrl = false;
                    // Transform last byte so caller sees round-tripped large control reply!
                    largeAccum.back() ^= 0x5au;
                    put32(largeAccum.data() + 12u, 0u);
                    NVU32 off = 0u;
                    NVU32 rseq = largeFirstSeq;
                    bool first = true;
                    while (off < largeAccum.size()) {
                        const NVU32 rem = static_cast<NVU32>(largeAccum.size()) - off;
                        const NVU32 chunk = rem <= NV_GSP_RPC610_MAX_RECORD_PAYLOAD_BYTES
                            ? rem : NV_GSP_RPC610_MAX_RECORD_PAYLOAD_BYTES;
                        const std::vector<unsigned char> slice(largeAccum.begin() + off,
                                                               largeAccum.begin() + off + chunk);
                        enqueueRx(buildWireRecord(first ? NV_GSP_RPC610_FN_GSP_RM_CONTROL
                                                        : NV_GSP_RPC610_FN_CONTINUATION_RECORD,
                                                  rseq++, rxNextTransport++, 0u, slice));
                        first = false;
                        off += chunk;
                    }
                }
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                const NVU32 hClient = get32(payload.data() + 0u);
                const NVU32 hObject = get32(payload.data() + 8u);
                ops.push_back({fn, seq, hClient, 0u, hObject, 0u, payload});
                freedHandles.push_back(hObject);
                if (poisonOnFreeHandle && hObject == failFreeHandle) {
                    // Send corrupt checksum to trigger transport fault mid-teardown.
                    auto bad = buildWireRecord(fn, seq, rxNextTransport++, 0u, payload);
                    bad[8u] ^= 0x80u;
                    enqueueRx(bad);
                } else {
                    std::vector<unsigned char> reply = payload;
                    const NVU32 rmSt = (failFreeHandle && hObject == failFreeHandle) ? 0x00000033u : 0u;
                    put32(reply.data() + 12u, rmSt);
                    enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
                }
            }
        }
    }

    static NVU32 write32(void *ctx, NVU32, NVU32)
    {
        auto &s = *static_cast<RmServerSim *>(ctx);
        ++s.ioCount;
        s.handleIncomingTx();
        return 0u;
    }

    static NVU32 readQueue(void *ctx, const unsigned char *buf, NVU32 off,
                           unsigned char *dst, NVU32 n, NVU32 *done)
    {
        ++static_cast<RmServerSim *>(ctx)->ioCount;
        std::memcpy(dst, buf + off, n);
        *done = n;
        return 0u;
    }

    static NVU32 writeQueue(void *ctx, unsigned char *buf, NVU32 off,
                            const unsigned char *src, NVU32 n, NVU32 *done)
    {
        ++static_cast<RmServerSim *>(ctx)->ioCount;
        std::memcpy(buf + off, src, n);
        *done = n;
        return 0u;
    }

    static NVU32 fence(void *ctx, NVGspBootCompletionFence)
    {
        ++static_cast<RmServerSim *>(ctx)->ioCount;
        return 0u;
    }

    static NVU32 dispatchEvent(void *ctx, const NVGspRpcResponsePlan *, const unsigned char *, NVU32)
    {
        ++static_cast<RmServerSim *>(ctx)->ioCount;
        return 0u;
    }

    static NVU32 service(void *ctx, NVGspBootCompletionHealth *health)
    {
        ++static_cast<RmServerSim *>(ctx)->ioCount;
        *health = NV_GSP_COMPLETION_HEALTHY;
        return 0u;
    }

    static bool nowUs(void *ctx, NVGspWprU64 *out)
    {
        *out = static_cast<RmServerSim *>(ctx)->now;
        return true;
    }

    static void delayUs(void *ctx, NVU32 us) { static_cast<RmServerSim *>(ctx)->now += us; }

    NVGspRpc610Io io(bool allowWrites = true)
    {
        return {write32, readQueue, writeQueue, fence, dispatchEvent, service, this, allowWrites};
    }

    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {100u, 8u, 32u, 2000u, 20000000ull}; }
};

static void testStaticInfoParserAndCodecs()
{
    const auto wire = makeGoldenStaticInfoWire();
    NVGspStaticInfo610 info = {};
    checkStatus("1600-byte golden GspStaticConfigInfo parses cleanly",
                nvGspParseStaticInfo610(wire.data(), static_cast<NVU32>(wire.size()), &info),
                NV_GSP_RM610_OK);
    checkBool("parsed GspStaticConfigInfo extracts exact fields",
              info.numFbRegions == 2u && info.fbRegions[0].limit == 0x0fffffffull &&
              info.fbRegions[1].protectedRegion && info.pdiValid && info.pdi == 0x0102030405060708ull &&
              info.engineCaps[0] == 0x1fu && !info.poisonFuseEnabled &&
              info.fbLength == 0x124000000ull && info.isMobile &&
              std::strcmp(info.gpuName, "NVIDIA GeForce RTX 3050 Laptop GPU") == 0 &&
              std::strcmp(info.gpuShortName, "GA107-M") == 0 &&
              info.bar1PdeBase == 0x120000000ull && info.bar2PdeBase == 0x120010000ull &&
              info.vbiosValid && info.vbiosSubVendor == 0x1462u && info.vbiosSubDevice == 0x132bu &&
              info.hInternalClient == 0xc1d00001u && info.hInternalDevice == 0xc1d00002u &&
              info.hInternalSubdevice == 0xc1d00003u && info.isGpuUefi && info.isEfiInit &&
              info.nonWprHeapOffset == 0x122000000ull && info.frtsOffset == 0x123400000ull &&
              !info.busResetRequired);

    NVGspWprMetaV1 wpr = {};
    wpr.fbSize = 0x124000000ull;
    wpr.frtsOffset = 0x123400000ull;
    wpr.nonWprHeapOffset = 0x122000000ull;
    checkBool("WPR cross-check accepts matching layout", nvGspStaticInfo610MatchesWpr(info, wpr));
    wpr.frtsOffset += 0x100000ull;
    checkBool("WPR cross-check rejects drifted frtsOffset", !nvGspStaticInfo610MatchesWpr(info, wpr));

    NVGspStaticInfo610 untouched = {};
    untouched.fbLength = 0x5555ull;
    checkStatus("wrong GspStaticConfigInfo byte length refused atomically",
                nvGspParseStaticInfo610(wire.data(), NV_GSP_STATIC_INFO_610_BYTES - 8u, &untouched),
                NV_GSP_RM610_ERR_SIZE);
    checkBool("size refusal leaves output untouched", untouched.fbLength == 0x5555ull);

    auto badBool = wire;
    badBool[1488u] = 2u;
    checkStatus("non-boolean NvBool byte refused as wire format error",
                nvGspParseStaticInfo610(badBool.data(), static_cast<NVU32>(badBool.size()), &untouched),
                NV_GSP_RM610_ERR_WIRE_FORMAT);

    auto badRegion = wire;
    put64(badRegion.data() + 328u + 0u, 0x20000000ull); // base > limit
    checkStatus("inverted FB region bounds refused",
                nvGspParseStaticInfo610(badRegion.data(), static_cast<NVU32>(badRegion.size()), &untouched),
                NV_GSP_RM610_ERR_WIRE_FORMAT);

    auto badName = wire;
    for (NVU32 i = 0u; i < 64u; ++i) badName[1352u + i] = 'A'; // no NUL terminator
    checkStatus("unterminated gpuNameString refused",
                nvGspParseStaticInfo610(badName.data(), static_cast<NVU32>(badName.size()), &untouched),
                NV_GSP_RM610_ERR_WIRE_FORMAT);

    // Wire codec unit checks (alloc, control, free, param builders).
    unsigned char buf[256] = {};
    NVU32 written = 0u;
    unsigned char ceParams[NV_GSP_RM_CE_ALLOC_PARAMS_BYTES] = {};
    checkStatus("CE alloc params encoder succeeds",
                nvGspBuildAllocCopyEngineParams610(nvGspRm610CopyEngineType(0u), ceParams),
                NV_GSP_RM610_OK);
    checkBool("CE alloc params match NVB0B5_ALLOCATION_PARAMETERS",
              get32(ceParams) == 1u && get32(ceParams + 4u) == 0x09u);

    const NVGspRmAlloc610Request badRoot = {
        0x100u, 0x100u, 0x200u, NV_GSP_RM_CLASS_ROOT_CLIENT, 0u, nullptr, 0u
    };
    checkStatus("root client alloc requiring hClient == hObject refuses mismatch",
                nvGspEncodeRmAlloc610(badRoot, buf, sizeof(buf), &written),
                NV_GSP_RM610_ERR_ARGUMENT);

    const NVGspRmControl610Request badCtrl = {0x100u, 0x200u, 0x20802a03u, 0u, ceParams, 0u};
    checkStatus("control with non-null params and zero size refused",
                nvGspEncodeRmControl610(badCtrl, buf, sizeof(buf), &written),
                NV_GSP_RM610_ERR_ARGUMENT);

    unsigned char sched[NV_GSP_RM_GPFIFO_SCHEDULE_PARAMS_BYTES] = {};
    checkStatus("GPFIFO schedule params encoder succeeds",
                nvGspBuildGpfifoScheduleParams610(true, false, true, sched),
                NV_GSP_RM610_OK);
    checkBool("GPFIFO schedule wire bytes exact", sched[0] == 1u && sched[1] == 0u && sched[2] == 1u);
}

static void testLiveControlCopyoutAndLargeContinuation()
{
    RmServerSim sim;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = sim.io(true);
    const auto timing = sim.timing();
    const auto budget = RmServerSim::budget();

    // 1. Control error WITHOUT COPYOUT_ON_ERROR must leave paramsOut untouched.
    sim.failCtrlCmd = 0x20801111u;
    const unsigned char inData[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    unsigned char outNoCopy[8] = {0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa};
    NVGspRmControl610Request req = {0x10u, 0x20u, 0x20801111u, NV_GSP_RM_RPC_FLAGS_NONE, inData, 8u};
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpcRes = {};
    checkStatus("control error without COPYOUT_ON_ERROR returns ERR_RM_STATUS",
                nvGspRmControl610(&sim.session, &io, &timing, &budget,
                                  sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                  ws->reqBuf, sizeof(ws->reqBuf),
                                  ws->respBuf, sizeof(ws->respBuf),
                                  ws->txScratch, sizeof(ws->txScratch),
                                  ws->rxScratch, sizeof(ws->rxScratch),
                                  &req, outNoCopy, sizeof(outNoCopy), &hdr, &rpcRes),
                NV_GSP_RM610_ERR_RM_STATUS);
    checkBool("error without COPYOUT_ON_ERROR skipped copyout and preserved RM status",
              hdr.status == sim.failCtrlRmStatus && outNoCopy[0] == 0xaau && !sim.session.faulted);

    // 2. Control error WITH COPYOUT_ON_ERROR copies modified payload out while still returning ERR_RM_STATUS.
    req.rmapiRpcFlags = NV_GSP_RM_RPC_FLAGS_COPYOUT_ON_ERROR;
    unsigned char outWithCopy[8] = {};
    checkStatus("control error with COPYOUT_ON_ERROR returns ERR_RM_STATUS",
                nvGspRmControl610(&sim.session, &io, &timing, &budget,
                                  sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                  ws->reqBuf, sizeof(ws->reqBuf),
                                  ws->respBuf, sizeof(ws->respBuf),
                                  ws->txScratch, sizeof(ws->txScratch),
                                  ws->rxScratch, sizeof(ws->rxScratch),
                                  &req, outWithCopy, sizeof(outWithCopy), &hdr, &rpcRes),
                NV_GSP_RM610_ERR_RM_STATUS);
    checkBool("COPYOUT_ON_ERROR copied GSP reply payload out",
              outWithCopy[0] == static_cast<unsigned char>(1u ^ 0xffu) && outWithCopy[1] == 2u);

    // 3. Large >64 KiB GSP_RM_CONTROL automatically uses bidirectional CONTINUATION_RECORD.
    sim.failCtrlCmd = 0u;
    const NVU32 bigParams = 70000u;
    std::vector<unsigned char> bigIn(bigParams, 0x33u);
    std::vector<unsigned char> bigOut(bigParams, 0u);
    std::vector<unsigned char> bigReqBuf(bigParams + 64u, 0u);
    std::vector<unsigned char> bigRespBuf(bigParams + 64u, 0u);
    const NVGspRmControl610Request bigReq = {
        0x10u, 0x20u, 0x20802222u, NV_GSP_RM_RPC_FLAGS_NONE, bigIn.data(), bigParams
    };
    checkStatus("70000-byte GSP_RM_CONTROL round-trips over CONTINUATION_RECORD",
                nvGspRmControl610(&sim.session, &io, &timing, &budget,
                                  sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                  bigReqBuf.data(), static_cast<NVU32>(bigReqBuf.size()),
                                  bigRespBuf.data(), static_cast<NVU32>(bigRespBuf.size()),
                                  ws->txScratch, sizeof(ws->txScratch),
                                  ws->rxScratch, sizeof(ws->rxScratch),
                                  &bigReq, bigOut.data(), bigParams, &hdr, &rpcRes),
                NV_GSP_RM610_OK);
    checkBool("large control reassembled 2 records and observed mutated tail byte",
              rpcRes.txRecordsSent == 2u && rpcRes.rxContinuationRecords == 1u &&
              bigOut[0] == 0x33u && bigOut.back() == static_cast<unsigned char>(0x33u ^ 0x5au));
}

static void testCoreBootstrapPartialFailureAndReverseTeardown()
{
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto budget = RmServerSim::budget();

    NVGspWprMetaV1 wpr = {};
    wpr.fbSize = 0x124000000ull;
    wpr.frtsOffset = 0x123400000ull;
    wpr.nonWprHeapOffset = 0x122000000ull;

    const NVGspRmBootstrap610Config cfg = {
        0xcaf00001u, 0xcaf00002u, 0xcaf00003u, 0xcaf00004u, 0xcaf00005u,
        42u, "NV3050Probe", 0x100000000ull, 0u, true, true, &wpr
    };

    // 1. Dry mode refuses with zero callbacks and zero allocated handles.
    {
        RmServerSim sim;
        const auto ioDry = sim.io(false);
        const auto timing = sim.timing();
        NVGspRmBootstrap610Result res = {};
        checkStatus("dry RM bootstrap returns DISABLED",
                    nvGspBootstrapGa107RmCore610(&sim.session, &ioDry, &timing, &budget,
                                                 sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                 &cfg, ws.get(), &res),
                    NV_GSP_RM610_DISABLED);
        checkBool("dry bootstrap issued zero callbacks and zero handles",
                  sim.ioCount == 0u && nvGspRm610AllocatedCount(res.handles) == 0u);
    }

    // 2. Poisoned GPU / WPR mismatch refuses BEFORE allocating any RM handle.
    {
        RmServerSim sim;
        sim.staticInfoWire[1336u] = 1u; // poisonFuseEnabled
        const auto io = sim.io(true);
        const auto timing = sim.timing();
        NVGspRmBootstrap610Result res = {};
        checkStatus("poisoned GPU refused at STATIC_INFO before allocating root",
                    nvGspBootstrapGa107RmCore610(&sim.session, &io, &timing, &budget,
                                                 sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                 &cfg, ws.get(), &res),
                    NV_GSP_RM610_ERR_GPU_UNHEALTHY);
        checkBool("poison refusal allocated zero RM handles",
                  res.staticInfoValid && sim.ops.size() == 1u &&
                  nvGspRm610AllocatedCount(res.handles) == 0u);
    }
    {
        RmServerSim sim;
        auto badWpr = wpr;
        badWpr.frtsOffset += 0x1000u;
        auto badCfg = cfg;
        badCfg.expectedWprMeta = &badWpr;
        const auto io = sim.io(true);
        const auto timing = sim.timing();
        NVGspRmBootstrap610Result res = {};
        checkStatus("WPR offset mismatch refused before allocating root",
                    nvGspBootstrapGa107RmCore610(&sim.session, &io, &timing, &budget,
                                                 sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                 &badCfg, ws.get(), &res),
                    NV_GSP_RM610_ERR_WPR_MISMATCH);
    }

    // 3. Partial bootstrap failure (VASpace fails): only Root/Device/Subdevice
    //    are marked allocated, and teardown frees ONLY those 3 in reverse order!
    {
        RmServerSim sim;
        sim.failAllocClass = NV_GSP_RM_CLASS_FERMI_VASPACE_A;
        const auto io = sim.io(true);
        const auto timing = sim.timing();
        NVGspRmBootstrap610Result res = {};
        checkStatus("VASpace alloc failure stops cleanly at ALLOC_VASPACE",
                    nvGspBootstrapGa107RmCore610(&sim.session, &io, &timing, &budget,
                                                 sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                 &cfg, ws.get(), &res),
                    NV_GSP_RM610_ERR_RM_STATUS);
        checkBool("partial handles accurately track root+device+subdevice only",
                  res.stage == NV_GSP_RM_BOOT_STAGE_ALLOC_VASPACE &&
                  res.handles.rootAllocated && res.handles.deviceAllocated &&
                  res.handles.subdeviceAllocated && !res.handles.vaspaceAllocated &&
                  !res.handles.copyTsgAllocated);

        NVGspRmTeardown610Result td = {};
        checkStatus("teardown after partial failure succeeds",
                    nvGspTeardownGa107RmCore610(&sim.session, &io, &timing, &budget,
                                                sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                &res.handles, ws.get(), &td),
                    NV_GSP_RM610_OK);
        checkBool("teardown freed only 3 handles in strict reverse order",
                  td.freedCount == 3u && td.remainingCount == 0u &&
                  sim.freedHandles.size() == 3u &&
                  sim.freedHandles[0] == cfg.hSubdevice &&
                  sim.freedHandles[1] == cfg.hDevice &&
                  sim.freedHandles[2] == cfg.hClient);
    }

    // 4. Full successful GA107 RM core bootstrap + full 5-handle reverse teardown!
    {
        RmServerSim sim;
        const auto io = sim.io(true);
        const auto timing = sim.timing();
        NVGspRmBootstrap610Result res = {};
        checkStatus("full GA107 RM core bootstrap succeeds through CE caps and TSG",
                    nvGspBootstrapGa107RmCore610(&sim.session, &io, &timing, &budget,
                                                 sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                 &cfg, ws.get(), &res),
                    NV_GSP_RM610_OK);
        checkBool("all 5 handles allocated and CE caps observed in exact OpenRM order",
                  res.stage == NV_GSP_RM_BOOT_STAGE_COMPLETE && res.staticInfoValid &&
                  res.ceCapsObserved && res.ceCapsTbl[0] == 0x55u && res.ceCapsTbl[1] == 0xaau &&
                  nvGspRm610AllocatedCount(res.handles) == 5u && sim.ops.size() == 7u &&
                  sim.ops[0].rpcFn == NV_GSP_RPC610_FN_GET_GSP_STATIC_INFO &&
                  sim.ops[1].hClassOrCmd == NV_GSP_RM_CLASS_ROOT_CLIENT &&
                  sim.ops[2].hClassOrCmd == NV_GSP_RM_CLASS_DEVICE_0 &&
                  sim.ops[3].hClassOrCmd == NV_GSP_RM_CLASS_SUBDEVICE_0 &&
                  sim.ops[4].hClassOrCmd == NV_GSP_RM_CLASS_FERMI_VASPACE_A &&
                  sim.ops[5].hClassOrCmd == NV_GSP_RM_CTRL_CMD_CE_GET_CAPS_V2 &&
                  sim.ops[6].hClassOrCmd == NV_GSP_RM_CLASS_KEPLER_CHANNEL_GROUP_A);

        // Mid-teardown transport poison stops immediately and preserves remaining flags!
        sim.failFreeHandle = cfg.hSubdevice;
        sim.poisonOnFreeHandle = true;
        NVGspRmTeardown610Result td = {};
        checkStatus("transport fault during teardown stops immediately",
                    nvGspTeardownGa107RmCore610(&sim.session, &io, &timing, &budget,
                                                sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                &res.handles, ws.get(), &td),
                    NV_GSP_RM610_ERR_RPC_TRANSPORT);
        checkBool("poisoned teardown stopped after freeing TSG+VASpace and kept 3 remaining flags",
                  td.freedCount == 2u && td.remainingCount == 3u && sim.session.faulted &&
                  !res.handles.copyTsgAllocated && !res.handles.vaspaceAllocated &&
                  res.handles.subdeviceAllocated && res.handles.deviceAllocated &&
                  res.handles.rootAllocated && sim.freedHandles.size() == 3u);
    }
}

int main()
{
    testStaticInfoParserAndCodecs();
    testLiveControlCopyoutAndLargeContinuation();
    testCoreBootstrapPartialFailureAndReverseTeardown();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
