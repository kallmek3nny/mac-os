// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107ClassListFifo610.hpp:
//   - NV0080_CTRL_CMD_GPU_GET_CLASSLIST_V2 (0x00800292, 804 B) verifying all 8
//     required GA107 hardware classes (C797/C7C0/C7B5/902D/C56F/A06C/90F1/C461)
//   - Missing required class detection & zero/>200 classList fail-closed guards
//   - Subdevice count & consumer GeForce vs Quadro/Titan brand decoding
//   - FIFO caps V2, GR context save props, latency buffer size, & runlist stop/start!
#include "NVGa107ClassListFifo610.hpp"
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

struct ClassFifoRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 classCountOverride = 0u;
    bool omitComputeClass = false;
    NVU32 numSubdevs = 1u, brandMask = 0u;
    NVU32 grCtxAlign = 4096u, grCtxSize = 0x280000u;
    NVU32 lastStopEng = 0u, lastStartEng = 0u, lastTargetObj = 0u;

    ClassFifoRmSim()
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
            lastTargetObj = get32(r.data() + 4u);
            const NVU32 cmd = get32(r.data() + 8u);
            put32(r.data() + 12u, 0u);
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (cmd == NV0080_CTRL_CMD_GPU_GET_CLASSLIST_V2_610) {
                const NVU32 classes[8] = {
                    NV_CLASS_ID_AMPERE_B_3D,
                    omitComputeClass ? 0x00001234u : NV_CLASS_ID_AMPERE_COMPUTE_B,
                    NV_CLASS_ID_AMPERE_DMA_COPY_B, NV_CLASS_ID_FERMI_TWOD_A,
                    NV_CLASS_ID_AMPERE_CHANNEL_GPFIFO_A, NV_CLASS_ID_KEPLER_CHANNEL_GROUP_A,
                    NV_CLASS_ID_FERMI_VASPACE_A, NV_CLASS_ID_TURING_USERMODE_A
                };
                put32(p + 0u, classCountOverride ? classCountOverride : 8u);
                for (NVU32 i = 0u; i < 8u; ++i) put32(p + 4u + i * 4u, classes[i]);
            } else if (cmd == NV0080_CTRL_CMD_GPU_GET_NUM_SUBDEVICES_610) {
                put32(p + 0u, numSubdevs);
            } else if (cmd == NV0080_CTRL_CMD_GPU_GET_BRAND_CAPS_610) {
                put32(p + 0u, brandMask);
            } else if (cmd == NV0080_CTRL_CMD_FIFO_GET_CAPS_V2_610) {
                p[0u] = NV_GA107_FIFO_CAP0_PCI_PB | NV_GA107_FIFO_CAP0_VID_PB | NV_GA107_FIFO_CAP0_USERD_IN_SYSMEM;
                p[1u] = NV_GA107_FIFO_CAP1_MULTI_VAS_PER_TSG;
            } else if (cmd == NV0080_CTRL_CMD_FIFO_GET_ENGINE_CTX_PROPS_610) {
                put32(p + 4u, grCtxAlign); put32(p + 8u, grCtxSize);
            } else if (cmd == NV0080_CTRL_CMD_FIFO_GET_LATENCY_BUF_SIZE_610) {
                put32(p + 4u, 64u); put32(p + 8u, 128u);
            } else if (cmd == NV0080_CTRL_CMD_FIFO_STOP_RUNLIST_610) {
                lastStopEng = get32(p + 0u);
            } else if (cmd == NV0080_CTRL_CMD_FIFO_START_RUNLIST_610) {
                lastStartEng = get32(p + 0u);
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<ClassFifoRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<ClassFifoRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<ClassFifoRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    ClassFifoRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = ClassFifoRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. Complete GA107 classlist confirms all 8 required hardware classes present!
    NVGa107ClassListAudit610 cl = {};
    checkBool("GET_CLASSLIST_V2 targets hDevice & confirms all 8 required GA107 hardware classes",
              nvGa107QuerySupportedClassList610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cl) == NV_GSP_RM610_OK &&
              rm.lastTargetObj == rm.core.hDevice && cl.valid && cl.numClasses == 8u &&
              cl.hasAmpere3d_C797 && cl.hasAmpereCompute_C7C0 && cl.hasAmpereCopy_C7B5 &&
              cl.hasFermi2d_902D && cl.hasAmpereGpfifo_C56F && cl.hasChannelGroup_A06C &&
              cl.hasVaspace_90F1 && cl.hasUsermodeDoorbell && cl.allRequiredGa107Present);

    // 2. Missing AMPERE_COMPUTE_B (0xC7C0) clears allRequiredGa107Present!
    rm.omitComputeClass = true;
    checkBool("missing 0xC7C0 Compute class clears allRequiredGa107Present cleanly",
              nvGa107QuerySupportedClassList610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cl) == NV_GSP_RM610_OK &&
              !cl.hasAmpereCompute_C7C0 && !cl.allRequiredGa107Present);
    rm.omitComputeClass = false;

    // 3. Oversized (>200) classlist count fails closed (ERR_WIRE_FORMAT)!
    rm.classCountOverride = 201u;
    checkBool("numClasses > 200 fails closed (ERR_WIRE_FORMAT)",
              nvGa107QuerySupportedClassList610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cl) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.classCountOverride = 0u;

    // 4. Consumer GeForce RTX 3050 Mobile brand (mask=0) + 1 subdevice decoded accurately!
    NVGa107DeviceBrandInfo610 br = {};
    checkBool("single-GPU GeForce RTX 3050 Mobile reports numSubDevices==1 & isConsumerGeForce==true",
              nvGa107QueryNumSubdevicesAndBrand610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &br) == NV_GSP_RM610_OK &&
              br.valid && br.numSubDevices == 1u && br.isConsumerGeForce && !br.isQuadro && !br.isTitan);

    // 5. Quadro brand bit (bit 0) sets isQuadro=true, isConsumerGeForce=false!
    rm.brandMask = 1u;
    checkBool("Quadro brand bit sets isQuadro==true & isConsumerGeForce==false",
              nvGa107QueryNumSubdevicesAndBrand610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &br) == NV_GSP_RM610_OK &&
              br.isQuadro && !br.isConsumerGeForce);
    rm.brandMask = 0u;

    // 6. Zero subdevices fails closed!
    rm.numSubdevs = 0u;
    checkBool("numSubDevices == 0 fails closed (ERR_WIRE_FORMAT)",
              nvGa107QueryNumSubdevicesAndBrand610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &br) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.numSubdevs = 1u;

    // 7. FIFO caps V2 + GR context save props + latency buffer size decoded accurately!
    NVGa107FifoCapsAndProps610 fp = {};
    checkBool("FIFO caps V2, GR ctx props (align=4K, size=2.5 MiB) & latency buffer (64/128) decode cleanly",
              nvGa107FifoQueryCapsAndCtxProps610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_OK &&
              fp.valid && fp.supportPciPushbuf && fp.supportVidPushbuf && fp.userdInSysmem &&
              fp.multiVasPerTsg && fp.grCtxAlignment == 4096u && fp.grCtxSizeBytes == 0x280000u &&
              fp.latencyGpEntries == 64u && fp.latencyPbEntries == 128u);

    // 8. Zero GR context alignment or size fails closed!
    rm.grCtxAlign = 0u;
    const bool zAl = nvGa107FifoQueryCapsAndCtxProps610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.grCtxAlign = 4096u; rm.grCtxSize = 0u;
    const bool zSz = nvGa107FifoQueryCapsAndCtxProps610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.grCtxSize = 0x280000u;
    checkBool("zero GR context alignment or size fails closed (ERR_WIRE_FORMAT)", zAl && zSz);

    // 9. STOP_RUNLIST (0x00801711) & START_RUNLIST (0x00801712) dispatch cleanly on hDevice!
    checkBool("FIFO STOP_RUNLIST & START_RUNLIST dispatch exact engineId2080 on hDevice",
              nvGa107FifoSetRunlistState610(&rm.sess, &rm.core, 1u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastStopEng == 1u && rm.lastTargetObj == rm.core.hDevice &&
              nvGa107FifoSetRunlistState610(&rm.sess, &rm.core, 1u, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastStartEng == 1u);

    // 10. Zero engineId refused in STOP/START runlist!
    checkBool("engineId == 0 refused in nvGa107FifoSetRunlistState610",
              nvGa107FifoSetRunlistState610(&rm.sess, &rm.core, 0u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 11. Read-only IO refused across all 4 ClassList/Brand/FIFO RPC wrappers!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across ClassList/Brand/FIFO RPCs",
              nvGa107QuerySupportedClassList610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &cl) != NV_GSP_RM610_OK &&
              nvGa107QueryNumSubdevicesAndBrand610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &br) != NV_GSP_RM610_OK &&
              nvGa107FifoQueryCapsAndCtxProps610(&rm.sess, &rm.core, 1u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &fp) != NV_GSP_RM610_OK &&
              nvGa107FifoSetRunlistState610(&rm.sess, &rm.core, 1u, true, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK);

    // 12. Unallocated hDevice refused across all NV0080 RPCs!
    auto noDev = rm.core; noDev.deviceAllocated = false;
    checkBool("unallocated hDevice refused cleanly",
              nvGa107QuerySupportedClassList610(&rm.sess, &noDev, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cl) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryNumSubdevicesAndBrand610(&rm.sess, &noDev, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &br) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoQueryCapsAndCtxProps610(&rm.sess, &noDev, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoSetRunlistState610(&rm.sess, &noDev, 1u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 13. Null output pointers refused cleanly!
    checkBool("null output pointers refused cleanly",
              nvGa107QuerySupportedClassList610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryNumSubdevicesAndBrand610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoQueryCapsAndCtxProps610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 14. Null session refused cleanly!
    checkBool("null session refused cleanly",
              nvGa107QuerySupportedClassList610(nullptr, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cl) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoSetRunlistState610(nullptr, &rm.core, 1u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. NVS & Titan brand bits decode distinctly.
    rm.brandMask = 2u;
    const bool nvsOk = nvGa107QueryNumSubdevicesAndBrand610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &br) == NV_GSP_RM610_OK && br.isNvs && !br.isConsumerGeForce;
    rm.brandMask = 4u;
    const bool titOk = nvGa107QueryNumSubdevicesAndBrand610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &br) == NV_GSP_RM610_OK && br.isTitan && !br.isConsumerGeForce;
    rm.brandMask = 0u;
    checkBool("NVS (bit 1) and Titan (bit 2) brand flags decode accurately", nvsOk && titOk);

    // 16. COPY2 runlist stop/start works for CE engineId 0x17.
    checkBool("CE COPY2 runlist stop & start work cleanly",
              nvGa107FifoSetRunlistState610(&rm.sess, &rm.core, 0x17u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastStopEng == 0x17u &&
              nvGa107FifoSetRunlistState610(&rm.sess, &rm.core, 0x17u, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastStartEng == 0x17u);

    // 17. Unallocated root client refused cleanly.
    auto noRoot = rm.core; noRoot.rootAllocated = false;
    checkBool("unallocated root client refused cleanly",
              nvGa107QuerySupportedClassList610(&rm.sess, &noRoot, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cl) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. Null workspace refused cleanly.
    checkBool("null workspace refused cleanly",
              nvGa107QuerySupportedClassList610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, nullptr, &cl) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoQueryCapsAndCtxProps610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, nullptr, &fp) == NV_GSP_RM610_ERR_ARGUMENT);

    // 19. All 8 GA107 hardware class ID constants pinned accurately.
    checkBool("all 8 GA107 class ID constants pinned accurately",
              NV_CLASS_ID_AMPERE_B_3D == 0xc797u && NV_CLASS_ID_AMPERE_COMPUTE_B == 0xc7c0u &&
              NV_CLASS_ID_AMPERE_DMA_COPY_B == 0xc7b5u && NV_CLASS_ID_FERMI_TWOD_A == 0x902du &&
              NV_CLASS_ID_AMPERE_CHANNEL_GPFIFO_A == 0xc56fu && NV_CLASS_ID_KEPLER_CHANNEL_GROUP_A == 0xa06cu &&
              NV_CLASS_ID_FERMI_VASPACE_A == 0x90f1u && NV_CLASS_ID_TURING_USERMODE_A == 0xc461u);

    // 20. Verified LP64 wire payload sizes (804/4/4/12/12/4/2 B) pinned!
    checkBool("verified ctrl0080gpu/fifo LP64 sizes (804/4/4/12/12/4/2 B) pinned",
              NV_GA107_CLASSLIST_V2_PARAMS_BYTES == 804u &&
              NV_GA107_GPU_NUM_SUBDEV_PARAMS_BYTES == 4u &&
              NV_GA107_GPU_BRAND_CAPS_PARAMS_BYTES == 4u &&
              NV_GA107_FIFO_ENGINE_CTX_PROPS_BYTES == 12u &&
              NV_GA107_FIFO_LATENCY_BUF_BYTES == 12u &&
              NV_GA107_FIFO_RUNLIST_CTRL_BYTES == 4u &&
              NV_GA107_FIFO_CAPS_V2_BYTES == 2u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
