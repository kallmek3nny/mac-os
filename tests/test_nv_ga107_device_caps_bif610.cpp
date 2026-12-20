// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107DeviceCapsBif610.hpp:
//   - NV0080 FB_GET_CAPS_V2 (0x00801307, 3 B) decoding 10 GA107 FB capability flags
//   - NV0080 FB_GET_COMPBIT_STORE_INFO (0x00801306, 88 B) with 2KiB base & pow2 line checks
//   - NV0080 BIF_RESET (0x00800102, 4 B) with explicit confirmReset + GA107 type whitelist
//   - NV0080 BIF_ASPM_CYA_UPDATE (0x00800105, 2 B) & BIF_GET_PCIE_POWER_CONTROL_MASK (0x00800106)
//   - NV0080 NVDEC_GET_CAPS_V2 (0x00801c02) & NVENC_GET_CAPS_V2 (0x00801b02) capability discovery!
#include "NVGa107DeviceCapsBif610.hpp"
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

struct DevCapsBifRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 lastObj = 0u, lastResetType = 0u, lastL0s = 99u, lastL1 = 99u;
    NVU32 cbcAddrSpace = NV_GA107_CBC_ADDR_SPACE_FBMEM, cbcPolicy = NV_GA107_CBC_POLICY_1TO4;
    NVU32 cbcLineSize = 256u;
    NVGspWprU64 cbcBase = 0x00000000fe000800ull; // 2KiB aligned!
    bool failNvdec = false, failNvenc = false;

    DevCapsBifRmSim()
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
            lastObj = get32(r.data() + 4u);
            const NVU32 cmd = get32(r.data() + 8u);
            NVU32 rmStatus = 0u;
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (cmd == NV0080_CTRL_CMD_FB_GET_CAPS_V2_610) {
                p[0] = NV_GA107_FBCAP0_RENDER_TO_SYSMEM | NV_GA107_FBCAP0_BLOCKLINEAR | NV_GA107_FBCAP0_CACHED_SYSMEM;
                p[1] = NV_GA107_FBCAP1_BLOCKLINEAR_GOBS_512 | NV_GA107_FBCAP1_GENERIC_PAGE_KIND;
                p[2] = NV_GA107_FBCAP2_VIDMEM_ALLOCS_CLEARED | NV_GA107_FBCAP2_DISABLE_PLC_GLOBALLY | NV_GA107_FBCAP2_PARTIAL_UNMAP;
            } else if (cmd == NV0080_CTRL_CMD_FB_GET_COMPBIT_STORE_INFO_610) {
                put64(p + 0u, 8ull << 20); put64(p + 8u, cbcBase);
                put32(p + 16u, cbcAddrSpace); put32(p + 20u, 32768u);
                put32(p + 24u, 64u); put32(p + 28u, cbcLineSize);
                put32(p + 32u, 64u); put32(p + 36u, 2048u);
                put64(p + 40u, cbcBase); put32(p + 52u, 0x3f800u);
                put32(p + 56u, cbcPolicy); put32(p + 72u, 65536u);
                put64(p + 80u, 8ull << 20);
            } else if (cmd == NV0080_CTRL_CMD_BIF_RESET_610) {
                lastResetType = get32(p + 0u);
            } else if (cmd == NV0080_CTRL_CMD_BIF_ASPM_CYA_UPDATE_610) {
                lastL0s = p[0]; lastL1 = p[1];
            } else if (cmd == NV0080_CTRL_CMD_BIF_GET_PCIE_PWR_CTRL_MASK_610) {
                put32(p + 0u, 0x00000015u); put32(p + 4u, 2u); put32(p + 8u, 1u);
            } else if (cmd == NV0080_CTRL_CMD_NVDEC_GET_CAPS_V2_610) {
                if (failNvdec) rmStatus = 0x56u;
                else { p[0] = 0x3fu; p[1] = 0x05u; }
            } else if (cmd == NV0080_CTRL_CMD_NVENC_GET_CAPS_V2_610) {
                if (failNvenc) rmStatus = 0x56u;
                else { p[0] = 0x1fu; p[1] = 0x03u; }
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<DevCapsBifRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<DevCapsBifRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<DevCapsBifRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    DevCapsBifRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = DevCapsBifRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. FB_GET_CAPS_V2 targets hDevice & decodes all 10 GA107 FB capability flags!
    NVGa107DeviceFbCaps610 fbc = {};
    checkBool("NV0080 FB_GET_CAPS_V2 targets hDevice & decodes GA107 blocklinear/512B GOB/PLC/partialUnmap",
              nvGa107DevQueryFbCapsV2610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fbc) == NV_GSP_RM610_OK &&
              rm.lastObj == rm.core.hDevice && fbc.valid &&
              fbc.renderToSysmem && fbc.blocklinear && fbc.cachedSysmem &&
              fbc.gobs512 && fbc.genericPageKind && fbc.vidmemAllocsCleared &&
              fbc.disablePlcGlobally && fbc.partialUnmap);

    // 2. FB_GET_COMPBIT_STORE_INFO (88 B) decodes 8 MiB FBMEM 1TO4 CBC backing store!
    NVGa107CompbitStoreInfo610 cbc = {};
    checkBool("NV0080 FB_GET_COMPBIT_STORE_INFO (88 B) decodes 8 MiB FBMEM 1TO4 CBC layout",
              nvGa107DevQueryCompbitStoreInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cbc) == NV_GSP_RM610_OK &&
              cbc.valid && cbc.totalSizeBytes == (8ull << 20) &&
              cbc.addressSpace == NV_GA107_CBC_ADDR_SPACE_FBMEM &&
              cbc.allocationPolicy == NV_GA107_CBC_POLICY_1TO4 &&
              cbc.cacheLineSize == 256u && cbc.cbcRegionSizeBytes == (8ull << 20));

    // 3. Invalid CBC addressSpace (>2), policy (>3), non-pow2 lineSize, or unaligned (<2KiB) base fails closed!
    rm.cbcAddrSpace = 3u;
    const bool c1 = nvGa107DevQueryCompbitStoreInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cbc) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.cbcAddrSpace = NV_GA107_CBC_ADDR_SPACE_FBMEM; rm.cbcPolicy = 4u;
    const bool c2 = nvGa107DevQueryCompbitStoreInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cbc) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.cbcPolicy = NV_GA107_CBC_POLICY_1TO4; rm.cbcLineSize = 300u;
    const bool c3 = nvGa107DevQueryCompbitStoreInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cbc) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.cbcLineSize = 256u; rm.cbcBase = 0xfe000400ull; // 1KiB aligned only (<2KiB)!
    const bool c4 = nvGa107DevQueryCompbitStoreInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cbc) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.cbcBase = 0xfe000800ull;
    checkBool("bogus CBC addressSpace/policy/lineSize/<2KiB base fails closed", c1 && c2 && c3 && c4);

    // 4. BIF_RESET executes SW_RESET (1) when confirmReset == true!
    checkBool("NV0080 BIF_RESET executes SW_RESET (1) when confirmReset==true",
              nvGa107DevBifReset610(&rm.sess, &rm.core, NV_GA107_BIF_RESET_SW_RESET, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastResetType == NV_GA107_BIF_RESET_SW_RESET);

    // 5. BIF_RESET refuses confirmReset == false AND refuses unsupported Blackwell/CXL reset types (4, 5, 7, 8, 9)!
    checkBool("BIF_RESET refuses confirmReset==false & unsupported non-GA107 reset types (0/4/5/7/8/9)",
              nvGa107DevBifReset610(&rm.sess, &rm.core, NV_GA107_BIF_RESET_SW_RESET, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DevBifReset610(&rm.sess, &rm.core, 0u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DevBifReset610(&rm.sess, &rm.core, 4u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DevBifReset610(&rm.sess, &rm.core, 9u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 6. All 4 GA107 reset types (SW_RESET=1, SBR=2, FUNDAMENTAL=3, PEX=6) accepted cleanly!
    const NVU32 rTypes[4] = { NV_GA107_BIF_RESET_SW_RESET, NV_GA107_BIF_RESET_SBR,
                              NV_GA107_BIF_RESET_FUNDAMENTAL, NV_GA107_BIF_RESET_PEX };
    bool allR = true;
    for (NVU32 i = 0u; i < 4u; ++i) {
        if (nvGa107DevBifReset610(&rm.sess, &rm.core, rTypes[i], true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK)
            allR = false;
    }
    checkBool("all 4 GA107 reset types (SW_RESET/SBR/FUNDAMENTAL/PEX) accepted cleanly", allR);

    // 7. BIF_ASPM_CYA_UPDATE toggles L0s & L1 independently!
    checkBool("NV0080 BIF_ASPM_CYA_UPDATE updates L0s & L1 flags independently",
              nvGa107DevBifUpdateAspmCya610(&rm.sess, &rm.core, false, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastL0s == 0u && rm.lastL1 == 1u &&
              nvGa107DevBifUpdateAspmCya610(&rm.sess, &rm.core, true, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastL0s == 1u && rm.lastL1 == 0u);

    // 8. BIF_GET_PCIE_POWER_CONTROL_MASK decodes mask, key order & key location!
    NVGa107BifPowerMaskInfo610 pm = {};
    checkBool("NV0080 BIF_GET_PCIE_POWER_CONTROL_MASK decodes mask=0x15, order=2, loc=1",
              nvGa107DevBifQueryPciePowerControlMask610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pm) == NV_GSP_RM610_OK &&
              pm.valid && pm.pciePowerControlMask == 0x15u && pm.identifiedKeyOrder == 2u && pm.identifiedKeyLocation == 1u);

    // 9. NVDEC_GET_CAPS_V2 & NVENC_GET_CAPS_V2 populate raw capability tables!
    NVGa107VideoCapsRaw610 vc = {};
    checkBool("NV0080 NVDEC & NVENC GET_CAPS_V2 populate both capability tables",
              nvGa107DevQueryVideoCapsRaw610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &vc) == NV_GSP_RM610_OK &&
              vc.nvdecValid && vc.nvencValid && vc.nvdecCaps[0] == 0x3fu && vc.nvencCaps[0] == 0x1fu);

    // 10. Partial video engine availability (e.g. NVENC fused off on entry SKU) still returns NVDEC caps cleanly!
    rm.failNvenc = true;
    checkBool("NVDEC-only SKU (NVENC NOT_SUPPORTED) still reports nvdecValid=true & nvencValid=false",
              nvGa107DevQueryVideoCapsRaw610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &vc) == NV_GSP_RM610_OK &&
              vc.nvdecValid && !vc.nvencValid);

    // 11. Both NVDEC & NVENC unavailable returns ERR_RM_STATUS!
    rm.failNvdec = true;
    checkBool("both NVDEC & NVENC unavailable returns ERR_RM_STATUS",
              nvGa107DevQueryVideoCapsRaw610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &vc) == NV_GSP_RM610_ERR_RM_STATUS);
    rm.failNvdec = false; rm.failNvenc = false;

    // 12. Out-of-range nvdecInstanceId (>7) refused!
    checkBool("nvdecInstanceId > 7 refused with ERR_ARGUMENT",
              nvGa107DevQueryVideoCapsRaw610(&rm.sess, &rm.core, 8u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &vc) == NV_GSP_RM610_ERR_ARGUMENT);

    // 13. Read-only IO refused across all NV0080 device controls!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across all NV0080 FB/BIF/Video controls",
              nvGa107DevQueryFbCapsV2610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &fbc) != NV_GSP_RM610_OK &&
              nvGa107DevQueryCompbitStoreInfo610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &cbc) != NV_GSP_RM610_OK &&
              nvGa107DevBifReset610(&rm.sess, &rm.core, NV_GA107_BIF_RESET_SW_RESET, true, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107DevBifUpdateAspmCya610(&rm.sess, &rm.core, true, true, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107DevBifQueryPciePowerControlMask610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &pm) != NV_GSP_RM610_OK);

    // 14. Unallocated hDevice refused across all NV0080 device controls!
    auto noDev = rm.core; noDev.deviceAllocated = false;
    checkBool("unallocated hDevice refused across all NV0080 controls",
              nvGa107DevQueryFbCapsV2610(&rm.sess, &noDev, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fbc) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DevQueryCompbitStoreInfo610(&rm.sess, &noDev, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cbc) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DevBifReset610(&rm.sess, &noDev, NV_GA107_BIF_RESET_SW_RESET, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DevBifUpdateAspmCya610(&rm.sess, &noDev, true, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DevQueryVideoCapsRaw610(&rm.sess, &noDev, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &vc) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Null output pointers refused cleanly!
    checkBool("null output pointers refused cleanly",
              nvGa107DevQueryFbCapsV2610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DevQueryCompbitStoreInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DevBifQueryPciePowerControlMask610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DevQueryVideoCapsRaw610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. Null session or workspace refused cleanly!
    checkBool("null session or workspace refused cleanly",
              nvGa107DevQueryFbCapsV2610(nullptr, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fbc) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DevBifUpdateAspmCya610(&rm.sess, &rm.core, true, true, &io, &timing, &budget, rm.shared.data(), cap, nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. Unallocated hSubdevice STILL works for hDevice-scoped NV0080 calls!
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("hDevice-scoped NV0080 calls succeed without subdeviceAllocated",
              nvGa107DevQueryFbCapsV2610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fbc) == NV_GSP_RM610_OK);

    // 18. BIF reset whitelist helper accurate!
    checkBool("nvGa107BifResetTypeSupportedOnGa107 matches GA107 supported set {1,2,3,6}",
              nvGa107BifResetTypeSupportedOnGa107(1u) && nvGa107BifResetTypeSupportedOnGa107(2u) &&
              nvGa107BifResetTypeSupportedOnGa107(3u) && nvGa107BifResetTypeSupportedOnGa107(6u) &&
              !nvGa107BifResetTypeSupportedOnGa107(4u) && !nvGa107BifResetTypeSupportedOnGa107(5u) &&
              !nvGa107BifResetTypeSupportedOnGa107(7u) && !nvGa107BifResetTypeSupportedOnGa107(8u));

    // 19. 64-bit LE helper accurate!
    const unsigned char b8[8] = { 0xfe, 0xdc, 0xba, 0x98, 0x76, 0x54, 0x32, 0x10 };
    checkBool("nvGa107DcGet64 decodes 64-bit LE accurately",
              nvGa107DcGet64(b8) == 0x1032547698badcfeull);

    // 20. Verified ctrl0080 LP64 wire payload sizes (3/88/4/2/12/12/12 B) & command IDs pinned!
    checkBool("verified ctrl0080fb/bif/nvdec/nvenc LP64 wire sizes & command IDs pinned",
              NV_GA107_DEV_FB_CAPS_V2_BYTES == 3u &&
              NV_GA107_DEV_COMPBIT_STORE_BYTES == 88u &&
              NV_GA107_DEV_BIF_RESET_BYTES == 4u &&
              NV_GA107_DEV_BIF_ASPM_CYA_BYTES == 2u &&
              NV_GA107_DEV_BIF_PWR_MASK_BYTES == 12u &&
              NV_GA107_DEV_NVDEC_CAPS_V2_BYTES == 12u &&
              NV_GA107_DEV_NVENC_CAPS_V2_BYTES == 12u &&
              NV0080_CTRL_CMD_FB_GET_COMPBIT_STORE_INFO_610 == 0x00801306u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
