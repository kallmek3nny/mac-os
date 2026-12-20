// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107RootGpuDiscovery610.hpp:
//   - NV0000 GPU_GET_PROBED_IDS (0x214, 384 B) & GPU_GET_ATTACHED_IDS (0x201, 128 B)
//   - NV0000 GPU_GET_ID_INFO_V2 (0x205, 32 B), GET_INIT_STATUS (0x203, 8 B), GET_PCI_INFO (0x21b, 12 B)
//   - NV0000 GPU_GET_UUID_FROM_GPU_ID (0x275, 268 B) ASCII & Binary SHA1/SHA256
//   - NV0000 SYSTEM_GET_FEATURES (0x1f0, 4 B) & SYSTEM_GET_BUILD_VERSION_V2 (0x13e, 1032 B off-stack)!
#include "NVGa107RootGpuDiscovery610.hpp"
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
static void put16(unsigned char *p, NVU32 v)
{
    p[0] = static_cast<unsigned char>(v & 0xffu); p[1] = static_cast<unsigned char>((v >> 8) & 0xffu);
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

struct RootDiscRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 lastObj = 0u, lastUuidFlags = 0u;
    NVU32 badUuidLen = 0u;
    bool failBuildVer = false;

    RootDiscRmSim()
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
        core.hClient = 0xc1d00001u; core.rootAllocated = true;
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
            lastObj = get32(r.data() + 4u);
            const NVU32 cmd = get32(r.data() + 8u);
            NVU32 rmStatus = 0u;
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (cmd == NV0000_CTRL_CMD_GPU_GET_PROBED_IDS_610) {
                for (NVU32 i = 0u; i < 32u; ++i) {
                    put32(p + i * 4u, NV_GA107_ROOT_INVALID_GPU_ID);
                    put32(p + 128u + i * 4u, NV_GA107_ROOT_INVALID_GPU_ID);
                }
                put32(p + 0u, 0x00000100u); // GA107 at bus 1
                put32(p + 128u, 0x00000200u); // 1 excluded dummy
            } else if (cmd == NV0000_CTRL_CMD_GPU_GET_ATTACHED_IDS_610) {
                for (NVU32 i = 0u; i < 32u; ++i) put32(p + i * 4u, NV_GA107_ROOT_INVALID_GPU_ID);
                put32(p + 0u, 0x00000100u);
            } else if (cmd == NV0000_CTRL_CMD_GPU_GET_ID_INFO_V2_610) {
                put32(p + 4u, NV_GA107_GPU_ID_FLAG_IN_USE | NV_GA107_GPU_ID_FLAG_MOBILE);
                put32(p + 8u, 0u); put32(p + 12u, 0u); put32(p + 16u, 0u);
                put32(p + 20u, 0x107u); put32(p + 24u, 0u); put32(p + 28u, 0xffffffffu);
            } else if (cmd == NV0000_CTRL_CMD_GPU_GET_INIT_STATUS_610) {
                put32(p + 4u, 0u); // NV_OK
            } else if (cmd == NV0000_CTRL_CMD_GPU_GET_PCI_INFO_610) {
                put32(p + 4u, 0u); put16(p + 8u, 1u); put16(p + 10u, 0u);
            } else if (cmd == NV0000_CTRL_CMD_GPU_GET_UUID_FROM_GPU_ID_610) {
                lastUuidFlags = get32(p + 4u);
                if (badUuidLen != 0u) {
                    put32(p + 264u, badUuidLen);
                } else if ((lastUuidFlags & 0x3u) == NV_GA107_UUID_FMT_BINARY) {
                    const NVU32 n = (lastUuidFlags & NV_GA107_UUID_TYPE_SHA256) ? 32u : 16u;
                    for (NVU32 i = 0u; i < n; ++i) p[8u + i] = static_cast<unsigned char>(0xa0u + i);
                    put32(p + 264u, n);
                } else {
                    const char *u = "GPU-ga107-3050-mobile-610";
                    const NVU32 n = static_cast<NVU32>(std::strlen(u) + 1u);
                    std::memcpy(p + 8u, u, n);
                    put32(p + 264u, n);
                }
            } else if (cmd == NV0000_CTRL_CMD_SYSTEM_GET_FEATURES_610) {
                put32(p + 0u, NV_GA107_SYS_FEAT_UUID_MEM_SHARING);
            } else if (cmd == NV0000_CTRL_CMD_SYSTEM_GET_BUILD_VERSION_V2_610) {
                if (failBuildVer) rmStatus = 0x56u;
                else {
                    std::strcpy(reinterpret_cast<char *>(p + 0u), "610.57.04");
                    std::strcpy(reinterpret_cast<char *>(p + 256u), "610.57.04-open");
                    std::strcpy(reinterpret_cast<char *>(p + 512u), "r610_00");
                    put32(p + 1024u, 36105704u); put32(p + 1028u, 36105700u);
                }
            }

            put32(r.data() + 12u, rmStatus);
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<RootDiscRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<RootDiscRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<RootDiscRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    RootDiscRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto dws = std::make_unique<NVGa107RootDiscoveryWorkspace610>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = RootDiscRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. GPU_GET_PROBED_IDS targets hClient (works BEFORE device/subdevice allocation!) & reports probed + excluded counts!
    NVGa107RootGpuIdList610 probed = {};
    checkBool("NV0000 GPU_GET_PROBED_IDS targets hClient & returns 1 probed + 1 excluded GPU ID",
              nvGa107RootQueryGpuIds610(&rm.sess, &rm.core, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &probed) == NV_GSP_RM610_OK &&
              rm.lastObj == rm.core.hClient && probed.valid && probed.count == 1u &&
              probed.gpuIds[0] == 0x100u && probed.excludedCount == 1u);

    // 2. GPU_GET_ATTACHED_IDS enumerates attached GA107 GPU ID cleanly!
    NVGa107RootGpuIdList610 attached = {};
    checkBool("NV0000 GPU_GET_ATTACHED_IDS returns 1 attached GA107 GPU ID (0x100)",
              nvGa107RootQueryGpuIds610(&rm.sess, &rm.core, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &attached) == NV_GSP_RM610_OK &&
              attached.valid && attached.count == 1u && attached.gpuIds[0] == 0x100u && attached.excludedCount == 0u);

    // 3. GPU_GET_ID_INFO_V2 + GET_INIT_STATUS + GET_PCI_INFO decodes mobile flag, boardId, NV_OK init, and PCI 0000:01:00!
    NVGa107RootGpuInfo610 ginfo = {};
    checkBool("NV0000 ID_INFO_V2 + INIT_STATUS + PCI_INFO decodes mobile RTX 3050 at 0000:01:00",
              nvGa107RootQueryGpuInfoAndPci610(&rm.sess, &rm.core, 0x100u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ginfo) == NV_GSP_RM610_OK &&
              ginfo.valid && ginfo.inUse && ginfo.mobile && !ginfo.soc && ginfo.boardId == 0x107u &&
              ginfo.initStatusValid && ginfo.initRmStatus == 0u &&
              ginfo.pciInfoValid && ginfo.pciDomain == 0u && ginfo.pciBus == 1u && ginfo.pciSlot == 0u);

    // 4. GPU_GET_UUID_FROM_GPU_ID retrieves ASCII SHA1 UUID string cleanly!
    NVGa107RootGpuUuid610 uAscii = {};
    checkBool("NV0000 GPU_GET_UUID_FROM_GPU_ID retrieves ASCII SHA1 UUID",
              nvGa107RootQueryGpuUuid610(&rm.sess, &rm.core, 0x100u, false, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &uAscii) == NV_GSP_RM610_OK &&
              uAscii.valid && !uAscii.isBinary && !uAscii.isSha256 &&
              std::strcmp(reinterpret_cast<const char *>(uAscii.bytes), "GPU-ga107-3050-mobile-610") == 0);

    // 5. GPU_GET_UUID_FROM_GPU_ID retrieves Binary SHA1 (16 B) & Binary SHA256 (32 B) UUIDs!
    NVGa107RootGpuUuid610 uBin16 = {}, uBin32 = {};
    checkBool("NV0000 GPU_GET_UUID_FROM_GPU_ID retrieves Binary 16B SHA1 & 32B SHA256 UUIDs",
              nvGa107RootQueryGpuUuid610(&rm.sess, &rm.core, 0x100u, true, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &uBin16) == NV_GSP_RM610_OK &&
              uBin16.valid && uBin16.length == 16u && uBin16.bytes[0] == 0xa0u &&
              nvGa107RootQueryGpuUuid610(&rm.sess, &rm.core, 0x100u, true, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &uBin32) == NV_GSP_RM610_OK &&
              uBin32.valid && uBin32.length == 32u && uBin32.isSha256);

    // 6. Bogus UUID length (0 or >256) fails closed with ERR_WIRE_FORMAT!
    rm.badUuidLen = 257u;
    const bool uOver = nvGa107RootQueryGpuUuid610(&rm.sess, &rm.core, 0x100u, true, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &uBin16) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.badUuidLen = 0u;
    checkBool("oversized UUID length (>256) fails closed with ERR_WIRE_FORMAT", uOver);

    // 7. SYSTEM_GET_FEATURES + SYSTEM_GET_BUILD_VERSION_V2 (1032 B off-stack) decodes 610.57.04 branch & CL!
    NVGa107RootSystemBuild610 sys = {};
    checkBool("NV0000 SYSTEM_GET_FEATURES + BUILD_VERSION_V2 decodes 610.57.04 & CL 36105704",
              nvGa107RootQuerySystemBuild610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &sys) == NV_GSP_RM610_OK &&
              sys.featuresValid && !sys.sliSupported && sys.uuidMemSharingSupported &&
              sys.buildValid && std::strcmp(sys.driverVersion, "610.57.04") == 0 &&
              std::strcmp(sys.driverBranch, "r610_00") == 0 &&
              sys.changelistNumber == 36105704u && sys.officialChangelistNumber == 36105700u);

    // 8. BUILD_VERSION_V2 RM error propagates cleanly!
    rm.failBuildVer = true;
    checkBool("SYSTEM_GET_BUILD_VERSION_V2 RM failure propagates ERR_RM_STATUS",
              nvGa107RootQuerySystemBuild610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &sys) == NV_GSP_RM610_ERR_RM_STATUS);
    rm.failBuildVer = false;

    // 9. INVALID_GPU_ID (0xffffffff) refused on ID_INFO_V2 and UUID queries!
    checkBool("NV_GA107_ROOT_INVALID_GPU_ID (0xffffffff) refused with ERR_ARGUMENT",
              nvGa107RootQueryGpuInfoAndPci610(&rm.sess, &rm.core, NV_GA107_ROOT_INVALID_GPU_ID, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ginfo) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RootQueryGpuUuid610(&rm.sess, &rm.core, NV_GA107_ROOT_INVALID_GPU_ID, false, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &uAscii) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. Read-only IO refused across all 4 NV0000 root discovery helpers!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across all NV0000 root discovery calls",
              nvGa107RootQueryGpuIds610(&rm.sess, &rm.core, true, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &probed) != NV_GSP_RM610_OK &&
              nvGa107RootQueryGpuInfoAndPci610(&rm.sess, &rm.core, 0x100u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &ginfo) != NV_GSP_RM610_OK &&
              nvGa107RootQueryGpuUuid610(&rm.sess, &rm.core, 0x100u, false, false, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &uAscii) != NV_GSP_RM610_OK &&
              nvGa107RootQuerySystemBuild610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &sys) != NV_GSP_RM610_OK);

    // 11. Unallocated hClient (rootAllocated == false) refused across all 4 helpers!
    auto noRoot = rm.core; noRoot.rootAllocated = false;
    checkBool("rootAllocated==false refused across all NV0000 root calls",
              nvGa107RootQueryGpuIds610(&rm.sess, &noRoot, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &probed) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RootQueryGpuInfoAndPci610(&rm.sess, &noRoot, 0x100u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ginfo) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RootQueryGpuUuid610(&rm.sess, &noRoot, 0x100u, false, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &uAscii) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RootQuerySystemBuild610(&rm.sess, &noRoot, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &sys) == NV_GSP_RM610_ERR_ARGUMENT);

    // 12. Null off-stack discovery workspace refused cleanly!
    checkBool("null NVGa107RootDiscoveryWorkspace610 refused cleanly",
              nvGa107RootQueryGpuIds610(&rm.sess, &rm.core, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr, &probed) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RootQueryGpuUuid610(&rm.sess, &rm.core, 0x100u, false, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr, &uAscii) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RootQuerySystemBuild610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr, &sys) == NV_GSP_RM610_ERR_ARGUMENT);

    // 13. Null output pointers refused cleanly!
    checkBool("null output pointers refused cleanly",
              nvGa107RootQueryGpuIds610(&rm.sess, &rm.core, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RootQueryGpuInfoAndPci610(&rm.sess, &rm.core, 0x100u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RootQueryGpuUuid610(&rm.sess, &rm.core, 0x100u, false, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RootQuerySystemBuild610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 14. Null session or bootstrap workspace refused cleanly!
    checkBool("null session or bootstrap workspace refused cleanly",
              nvGa107RootQueryGpuIds610(nullptr, &rm.core, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &attached) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RootQueryGpuInfoAndPci610(&rm.sess, &rm.core, 0x100u, &io, &timing, &budget, rm.shared.data(), cap, nullptr, &ginfo) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. UUID flags encoding matches ctrl0000gpu.h exact bits (FORMAT 1:0, TYPE 2:2)!
    checkBool("UUID query flags encode FORMAT_BINARY (0x02) & TYPE_SHA256 (0x04)",
              NV_GA107_UUID_FMT_ASCII == 0u && NV_GA107_UUID_FMT_BINARY == 2u &&
              NV_GA107_UUID_TYPE_SHA1 == 0u && NV_GA107_UUID_TYPE_SHA256 == 4u &&
              rm.lastUuidFlags == (NV_GA107_UUID_FMT_BINARY | NV_GA107_UUID_TYPE_SHA1));

    // 16. 16-bit LE helper decodes PCI bus/slot cleanly!
    const unsigned char b2[2] = { 0x34u, 0x12u };
    checkBool("nvGa107RootGet16 decodes 16-bit LE accurately", nvGa107RootGet16(b2) == 0x1234u);

    // 17. Bounded C-string copy null-terminates even on non-terminated input!
    unsigned char rawStr[8] = { '6', '1', '0', '.', '5', '7', 'X', 'Y' };
    char dstStr[5] = {};
    nvGa107RootCopyCstr(dstStr, sizeof(dstStr), rawStr, sizeof(rawStr));
    checkBool("nvGa107RootCopyCstr bounds & null-terminates safely", std::strcmp(dstStr, "610.") == 0);

    // 18. Off-stack discovery workspace holds full 1032 B inBuf + 1032 B outBuf (2064 B)!
    checkBool("NVGa107RootDiscoveryWorkspace610 sized for off-stack 1032 B BUILD_VERSION_V2",
              sizeof(NVGa107RootDiscoveryWorkspace610) == 2u * NV_GA107_ROOT_BUILD_VER_V2_BYTES);

    // 19. Root GPU calls work with deviceAllocated==false && subdeviceAllocated==false (true early-boot order)!
    NVGa107RootGpuInfo610 ginfo2 = {};
    NVGa107RootSystemBuild610 sys2 = {};
    checkBool("NV0000 discovery runs cleanly before NV01_DEVICE/NV20_SUBDEVICE allocation",
              !rm.core.deviceAllocated && !rm.core.subdeviceAllocated &&
              nvGa107RootQueryGpuInfoAndPci610(&rm.sess, &rm.core, 0x100u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ginfo2) == NV_GSP_RM610_OK &&
              nvGa107RootQuerySystemBuild610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dws.get(), &sys2) == NV_GSP_RM610_OK &&
              ginfo2.valid && sys2.buildValid);

    // 20. Verified ctrl0000gpu/system LP64 wire sizes & command IDs pinned!
    checkBool("verified ctrl0000gpu/system LP64 wire sizes & command IDs pinned",
              NV0000_CTRL_CMD_GPU_GET_ATTACHED_IDS_610 == 0x201u &&
              NV0000_CTRL_CMD_GPU_GET_INIT_STATUS_610 == 0x203u &&
              NV0000_CTRL_CMD_GPU_GET_ID_INFO_V2_610 == 0x205u &&
              NV0000_CTRL_CMD_GPU_GET_PROBED_IDS_610 == 0x214u &&
              NV0000_CTRL_CMD_GPU_GET_PCI_INFO_610 == 0x21bu &&
              NV0000_CTRL_CMD_GPU_GET_UUID_FROM_GPU_ID_610 == 0x275u &&
              NV0000_CTRL_CMD_SYSTEM_GET_FEATURES_610 == 0x1f0u &&
              NV0000_CTRL_CMD_SYSTEM_GET_BUILD_VERSION_V2_610 == 0x13eu &&
              NV_GA107_ROOT_PROBED_IDS_BYTES == 384u &&
              NV_GA107_ROOT_UUID_PARAMS_BYTES == 268u &&
              NV_GA107_ROOT_BUILD_VER_V2_BYTES == 1032u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
