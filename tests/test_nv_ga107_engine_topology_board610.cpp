// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107EngineTopologyBoard610.hpp:
//   - Simulation info check (0x20800119, live silicon vs FMODEL)
//   - Active engine enumeration GET_ENGINES_V2 (0x20800170, 340 B, GR/COPY0..3/NVDEC0/NVENC0/SEC2/SW)
//   - Harvested GA107 GPC / per-GPC TPC / per-GPC ZCULL floorplan walk (0x20800137/38/39)
//   - OEM InfoROM board identity (0x2080013f, 136 B) with ASCII sanitization!
#include "NVGa107EngineTopologyBoard610.hpp"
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

struct EngTopoBoardRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 simType = NV_GA107_SIM_TYPE_NONE;
    NVU32 engCountOverride = 0u;
    NVU32 gpcMask = 0x03u; // GA107: 2 GPCs!
    NVU32 tpcMask0 = 0x1fu, tpcMask1 = 0x1fu; // 5 + 5 = 10 TPCs = 20 SMs!
    NVU32 zcullMask0 = 0x1fu, zcullMask1 = 0x1fu;

    EngTopoBoardRmSim()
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

            if (cmd == NV2080_CTRL_CMD_GPU_GET_SIMULATION_INFO_610) {
                put32(p, simType);
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_ENGINES_V2_610) {
                const NVU32 list[9] = {
                    NV_GA107_ENG_GRAPHICS, NV_GA107_ENG_COPY0, NV_GA107_ENG_COPY1,
                    NV_GA107_ENG_COPY2, NV_GA107_ENG_COPY3, NV_GA107_ENG_NVDEC0,
                    NV_GA107_ENG_NVENC0, NV_GA107_ENG_SEC2, NV_GA107_ENG_SW
                };
                put32(p, engCountOverride ? engCountOverride : 9u);
                for (NVU32 i = 0u; i < 9u; ++i) put32(p + 4u + i * 4u, list[i]);
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_FERMI_GPC_INFO_610) {
                put32(p, gpcMask);
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_FERMI_TPC_INFO_610) {
                const NVU32 g = get32(p);
                put32(p + 4u, (g == 0u) ? tpcMask0 : ((g == 1u) ? tpcMask1 : 0u));
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_FERMI_ZCULL_INFO_610) {
                const NVU32 g = get32(p);
                put32(p + 4u, (g == 0u) ? zcullMask0 : ((g == 1u) ? zcullMask1 : 0u));
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_OEM_BOARD_INFO_610) {
                put32(p + 0u, 0x20220615u);
                std::memcpy(p + 4u, "RTX 3050 Laptop GPU", 19u);
                std::memcpy(p + 28u, "GA107SN0001", 11u);
                p[44u] = 'S'; // Samsung GDDR6
                std::memcpy(p + 71u, "900-1G142-0000-000", 18u);
                std::memcpy(p + 91u, "A01", 3u);
                p[94u] = 'P'; // Production
                std::memcpy(p + 95u, "699-1G142-0000-000", 18u);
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<EngTopoBoardRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<EngTopoBoardRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<EngTopoBoardRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    EngTopoBoardRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = EngTopoBoardRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. Live silicon simulation check (type == 0) reports isLiveSilicon == true!
    NVU32 simT = 99u; bool liveSi = false;
    checkBool("GET_SIMULATION_INFO == 0 reports live silicon",
              nvGa107GpuQuerySimulationInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &simT, &liveSi) == NV_GSP_RM610_OK &&
              simT == 0u && liveSi);

    // 2. FMODEL simulation (type == 3) reports isLiveSilicon == false!
    rm.simType = 3u;
    checkBool("GET_SIMULATION_INFO == 3 (FMODEL) reports isLiveSilicon == false",
              nvGa107GpuQuerySimulationInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &simT, &liveSi) == NV_GSP_RM610_OK &&
              simT == 3u && !liveSi);
    rm.simType = 0u;

    // 3. GET_ENGINES_V2 discovers GR0, 4 Copy Engines, NVDEC0, NVENC0, SEC2 & SW!
    NVGa107EngineInventory610 eng = {};
    checkBool("GET_ENGINES_V2 decodes 9 active GA107 engines (GR + 4 CE + NVDEC0 + NVENC0 + SEC2 + SW)",
              nvGa107GpuQueryEnginesV2610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &eng) == NV_GSP_RM610_OK &&
              eng.valid && eng.engineCount == 9u && eng.hasGraphics && eng.copyEngineCount == 4u &&
              eng.hasNvdec0 && eng.hasNvenc0 && eng.hasSec2 && eng.hasSw);

    // 4. Out-of-bounds engineCount (>84) fails closed with ERR_WIRE_FORMAT!
    rm.engCountOverride = NV_GA107_GPU_MAX_ENGINES + 1u;
    checkBool("GET_ENGINES_V2 engineCount > 84 fails closed with ERR_WIRE_FORMAT",
              nvGa107GpuQueryEnginesV2610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &eng) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.engCountOverride = 0u;

    // 5. Harvested GA107 floorplan (2 GPCs x 5 TPCs = 10 TPCs, 10 ZCULLs) decoded!
    NVGa107GpcFloorplan610 fp = {};
    checkBool("GPC/TPC/ZCULL walk decodes 2 GPCs, 10 TPCs (20 SMs), 10 ZCULL banks",
              nvGa107GpuQueryGpcTpcZcullFloorplan610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_OK &&
              fp.valid && fp.gpcMask == 0x3u && fp.totalGpcCount == 2u &&
              fp.totalTpcCount == 10u && fp.totalZcullCount == 10u);

    // 6. Harvested 16-SM GA107 SKU (4 TPCs per GPC = 8 TPCs) decoded accurately!
    rm.tpcMask0 = 0x0fu; rm.tpcMask1 = 0x0fu;
    checkBool("harvested 16-SM GA107 SKU (4+4 TPCs) decoded accurately",
              nvGa107GpuQueryGpcTpcZcullFloorplan610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_OK &&
              fp.totalTpcCount == 8u && fp.tpcMaskPerGpc[0] == 0x0fu && fp.tpcMaskPerGpc[1] == 0x0fu);
    rm.tpcMask0 = 0x1fu; rm.tpcMask1 = 0x1fu;

    // 7. Zero gpcMask fails closed!
    rm.gpcMask = 0u;
    checkBool("zero gpcMask fails closed with ERR_WIRE_FORMAT",
              nvGa107GpuQueryGpcTpcZcullFloorplan610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.gpcMask = 0x3u;

    // 8. Zero totalTpcCount (all TPCs fused off) fails closed!
    rm.tpcMask0 = 0u; rm.tpcMask1 = 0u;
    checkBool("zero totalTpcCount fails closed with ERR_WIRE_FORMAT",
              nvGa107GpuQueryGpcTpcZcullFloorplan610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.tpcMask0 = 0x1fu; rm.tpcMask1 = 0x1fu;

    // 9. OEM InfoROM board identity decodes marketing name, serial, Samsung GDDR6, part numbers & rev!
    NVGa107OemBoardInfo610 oem = {};
    checkBool("GET_OEM_BOARD_INFO (136 B) decodes RTX 3050 Laptop GPU, Samsung GDDR6, rev A01, prod 'P'",
              nvGa107GpuQueryOemBoardInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &oem) == NV_GSP_RM610_OK &&
              oem.valid && oem.buildDateBcd == 0x20220615u &&
              std::strcmp(oem.marketingName, "RTX 3050 Laptop GPU") == 0 &&
              std::strcmp(oem.serialNumber, "GA107SN0001") == 0 &&
              oem.memoryManufacturer == 'S' &&
              std::strcmp(oem.productPartNumber, "900-1G142-0000-000") == 0 &&
              std::strcmp(oem.boardRevision, "A01") == 0 &&
              oem.boardType == 'P' &&
              std::strcmp(oem.board699PartNumber, "699-1G142-0000-000") == 0);

    // 10. Popcount helper matches known bitmasks!
    checkBool("nvGa107TopoPopcount32 accurate across 0, 0x1f, 0x55555555, 0xffffffff",
              nvGa107TopoPopcount32(0u) == 0u && nvGa107TopoPopcount32(0x1fu) == 5u &&
              nvGa107TopoPopcount32(0x55555555u) == 16u && nvGa107TopoPopcount32(0xffffffffu) == 32u);

    // 11. Sanitizer replaces non-printable ASCII control characters with '?'!
    const unsigned char raw[5] = {'A', 0x07u, '0', '1', 0u};
    char clean[6] = {};
    nvGa107CopySanitizedField(raw, 4u, clean);
    checkBool("nvGa107CopySanitizedField replaces non-printable control chars with '?'",
              std::strcmp(clean, "A?01") == 0);

    // 12. Read-only IO refused across all 4 discovery RPCs!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across simulation/engines/floorplan/OEM RPCs",
              nvGa107GpuQuerySimulationInfo610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &simT, &liveSi) != NV_GSP_RM610_OK &&
              nvGa107GpuQueryEnginesV2610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &eng) != NV_GSP_RM610_OK &&
              nvGa107GpuQueryGpcTpcZcullFloorplan610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &fp) != NV_GSP_RM610_OK &&
              nvGa107GpuQueryOemBoardInfo610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &oem) != NV_GSP_RM610_OK);

    // 13. Unallocated subdevice refused across all 4 discovery RPCs!
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused across all 4 discovery RPCs",
              nvGa107GpuQuerySimulationInfo610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &simT, &liveSi) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GpuQueryEnginesV2610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &eng) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GpuQueryGpcTpcZcullFloorplan610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GpuQueryOemBoardInfo610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &oem) == NV_GSP_RM610_ERR_ARGUMENT);

    // 14. Null output pointers refused cleanly!
    checkBool("null output pointers refused cleanly",
              nvGa107GpuQuerySimulationInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr, &liveSi) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GpuQuerySimulationInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &simT, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GpuQueryEnginesV2610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GpuQueryGpcTpcZcullFloorplan610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GpuQueryOemBoardInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Null session or workspace refused cleanly!
    checkBool("null session or workspace refused cleanly",
              nvGa107GpuQueryEnginesV2610(nullptr, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &eng) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GpuQueryOemBoardInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, nullptr, &oem) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. Single-GPC harvested mask (gpcMask == 0x2, only GPC 1 enabled) skips GPC 0 cleanly!
    rm.gpcMask = 0x02u;
    checkBool("non-contiguous gpcMask == 0x02 queries only GPC 1 cleanly",
              nvGa107GpuQueryGpcTpcZcullFloorplan610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_OK &&
              fp.totalGpcCount == 1u && fp.tpcMaskPerGpc[0] == 0u && fp.tpcMaskPerGpc[1] == 0x1fu && fp.totalTpcCount == 5u);
    rm.gpcMask = 0x03u;

    // 17. Unterminated full-length OEM marketingName (24 non-null chars) null-terminates safely at [24]!
    const unsigned char full24[24] = {
        '0','1','2','3','4','5','6','7','8','9','A','B',
        'C','D','E','F','G','H','I','J','K','L','M','N'
    };
    char out25[25] = {};
    nvGa107CopySanitizedField(full24, 24u, out25);
    checkBool("full-length 24-char field safely null-terminates at index 24",
              std::strlen(out25) == 24u && out25[23] == 'N' && out25[24] == '\0');

    // 18. Engine inventory populates raw engines[] array accurately!
    checkBool("engine inventory preserves raw engines[0..8] list",
              nvGa107GpuQueryEnginesV2610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &eng) == NV_GSP_RM610_OK &&
              eng.engines[0] == NV_GA107_ENG_GRAPHICS && eng.engines[5] == NV_GA107_ENG_NVDEC0 &&
              eng.engines[6] == NV_GA107_ENG_NVENC0 && eng.engines[7] == NV_GA107_ENG_SEC2);

    // 19. Verified cl2080_notification.h engine type constants pinned!
    checkBool("verified cl2080_notification.h engine IDs pinned",
              NV_GA107_ENG_GRAPHICS == 0x01u && NV_GA107_ENG_COPY0 == 0x09u &&
              NV_GA107_ENG_COPY3 == 0x0cu && NV_GA107_ENG_NVDEC0 == 0x13u &&
              NV_GA107_ENG_NVENC0 == 0x1bu && NV_GA107_ENG_SW == 0x22u &&
              NV_GA107_ENG_SEC2 == 0x26u && NV_GA107_GPU_MAX_ENGINES == 0x54u);

    // 20. Verified ctrl2080gpu.h LP64 wire payload sizes (340 B / 136 B) & command IDs pinned!
    checkBool("verified ctrl2080gpu.h LP64 wire sizes & command IDs pinned",
              NV_GA107_GPU_ENGINES_V2_PARAMS_BYTES == 340u &&
              NV_GA107_GPU_OEM_BOARD_PARAMS_BYTES == 136u &&
              NV2080_CTRL_CMD_GPU_GET_ENGINES_V2_610 == 0x20800170u &&
              NV2080_CTRL_CMD_GPU_GET_OEM_BOARD_INFO_610 == 0x2080013fu);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
