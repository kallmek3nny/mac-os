// SPDX-License-Identifier: MIT
// End-to-end host integration test of the complete GA107 RTX 3050 610.57.04
// normal-boot through Copy-Engine DMA submission planning stack:
//   1. NVGa107BootBacking (17 provider-bound contiguous + paged DMA slots)
//   2. NVGa107NormalBootSession (real 610 Booter Load + bootloader, FWSEC ->
//      GSP prep -> SEC2 -> 610 init RPCs -> FALCON_OS -> SWAP_RX -> GSP_INIT_DONE)
//   3. Post-boot obligation-gated staging teardown (3 retired released, 14 pinned)
//   4. NVGspRpc610Session + NVGspRmBootstrap610 (StaticInfo 1600 B + WPR match,
//      Root -> Device -> Subdevice -> VASpace -> CE_GET_CAPS_V2 -> Copy TSG)
//   5. NVGspCeChannel610 (MAP_MEMORY_DMA -> C56F channel -> C7B5 Copy Engine ->
//      BIND -> SCHEDULE -> WORK_SUBMIT_TOKEN -> NVAmpereSubmit 14-dword copy plan)
//   6. Strict reverse-order teardown (UNMAP -> CE -> Channel -> TSG -> VASpace ->
//      Subdevice -> Device -> Root) while live GSP DMA backing stays pinned.
#include "NVGa107BootBacking.hpp"
#include "NVGspCeChannel610.hpp"
#include "NVGspWprCandidate.hpp"
#include "nv_fwsec_test_fixture.hpp"
#include "nv_bootloader_test_fixture.hpp"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <memory>
#include <set>
#include <vector>

#ifndef NV_FIRMWARE_DIR
#define NV_FIRMWARE_DIR "reference/ga107-firmware"
#endif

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

static NVU32 get32(const unsigned char *p)
{
    return (NVU32)p[0] | ((NVU32)p[1] << 8) | ((NVU32)p[2] << 16) | ((NVU32)p[3] << 24);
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
    put32(out.data() + 40u, rpcSequence);
    if (!payload.empty()) std::memcpy(out.data() + 48u, payload.data(), payload.size());
    NVU32 csum = 0u;
    const NVU32 aligned = (totalBytes + 7u) & ~7u;
    for (NVU32 i = 0u; i < aligned; i += 4u) csum ^= get32(out.data() + i);
    put32(out.data() + 8u, csum);
    return out;
}

static NVU32 readStaticBootReg(void *, NVU32 reg)
{
    if (reg == nvGspFalconReg(NV_PFALCON_FALCON_HWCFG)) return (128u << 9) | 256u;
    if (reg == nvSecFalconReg(NV_PFALCON_FALCON_HWCFG)) return (256u << 9) | 192u;
    if (reg == nvGspFalconReg(NV_PFALCON_FALCON_HWCFG2))
        return 1u << NV_PFALCON_FALCON_HWCFG2_RISCV_SHIFT;
    switch (reg) {
    case NV_PMC_BOOT_0: return 0x177000a1u;
    case NV_PMC_BOOT_42: return 0x177010a1u;
    case NV_GA107_GSP_DEBUG_DISABLE_REG: return 1u;
    case NV_GA107_BAR0_WIDTH_REG: return 0u;
    case 0x008241e0u: return 0u;
    case 0x00824148u: return 0u;
    default: return ~0u;
    }
}

struct FullStackDma {
    int providerToken = 0x10de25a2;
    int providerRetains = 0, providerReleases = 0;
    NVU32 syncCalls = 0u;
    NVGspWprU64 nextIova = 0x100000000ull;
    std::vector<std::unique_ptr<std::vector<unsigned char>>> buffers;
    std::set<void *> live;

    static NVU32 retainProvider(void *ctx, void *p)
    {
        auto &d = *static_cast<FullStackDma *>(ctx);
        if (p != &d.providerToken) return 1u;
        ++d.providerRetains;
        return 0u;
    }
    static void releaseProvider(void *ctx, void *p)
    {
        auto &d = *static_cast<FullStackDma *>(ctx);
        if (p == &d.providerToken) ++d.providerReleases;
    }
    static NVU32 allocMapContig(void *ctx, void *p, NVGspWprU64 bytes, NVU32 align,
                                void **hOut, unsigned char **cpuOut, NVGspWprU64 *iovaOut)
    {
        auto &d = *static_cast<FullStackDma *>(ctx);
        if (p != &d.providerToken) return 1u;
        auto buf = std::make_unique<std::vector<unsigned char>>(static_cast<std::size_t>(bytes), static_cast<unsigned char>(0));
        const NVGspWprU64 aligned = (d.nextIova + align - 1ull) & ~(NVGspWprU64)(align - 1ull);
        d.nextIova = aligned + ((bytes + 4095ull) & ~4095ull) + 0x20000ull;
        void *h = buf.get();
        d.live.insert(h);
        *hOut = h;
        *cpuOut = buf->data();
        *iovaOut = aligned;
        d.buffers.push_back(std::move(buf));
        return 0u;
    }
    static NVU32 allocMapPaged(void *ctx, void *p, NVGspWprU64 bytes, NVU32 maxPages,
                               void **hOut, unsigned char **cpuOut, NVGspWprU64 *pagesOut,
                               NVU32 *countOut)
    {
        auto &d = *static_cast<FullStackDma *>(ctx);
        if (p != &d.providerToken) return 1u;
        const NVU32 count = static_cast<NVU32>(bytes / NV_GSP_QUEUE_PAGE_BYTES);
        if (count > maxPages) return 2u;
        auto buf = std::make_unique<std::vector<unsigned char>>(static_cast<std::size_t>(bytes), static_cast<unsigned char>(0));
        for (NVU32 i = 0u; i < count; ++i) {
            pagesOut[i] = d.nextIova;
            d.nextIova += 0x3000ull;
        }
        d.nextIova += 0x20000ull;
        void *h = buf.get();
        d.live.insert(h);
        *hOut = h;
        *cpuOut = buf->data();
        *countOut = count;
        d.buffers.push_back(std::move(buf));
        return 0u;
    }
    static NVU32 syncOut(void *ctx, void *h)
    {
        auto &d = *static_cast<FullStackDma *>(ctx);
        ++d.syncCalls;
        return d.live.count(h) ? 0u : 1u;
    }
    static void releaseMapping(void *ctx, void *h)
    {
        static_cast<FullStackDma *>(ctx)->live.erase(h);
    }
    NVGa107DmaBackingOps ops()
    {
        return {retainProvider, releaseProvider, allocMapContig, allocMapPaged,
                syncOut, releaseMapping, this};
    }
};

struct FullGa107HardwareSim {
    NVGspQueuePlan layout = {};
    unsigned char *shared = nullptr;
    NVGspWprMetaV1 wprMeta = {};

    std::map<NVU32, NVU32> regs = {
        {0x1103c0u, 0xa5a50020u}, {0x111668u, 0x111u},
        {0x110624u, 0x10000010u}, {0x110600u, 0xa5a50112u},
        {0x8403c0u, 0x55660002u}, {0x841668u, 0x111u},
        {0x840624u, 0x90u},       {0x840600u, 0x115u}
    };
    NVGspWprU64 now = 1000u;
    bool fwStarted = false, secStarted = false;
    bool bootDone = false;
    NVU32 txReadPtr = 0u;
    NVU32 rxProducer = 0u;
    NVU32 rxNextTransport = 0u;
    NVU32 producerCount = 63u;
    NVU32 txMessageCount = 63u;
    NVU32 workSubmitToken = 0x000003c9u;
    NVGspWprU64 mappedVaCursor = 0x0000001010000000ull;
    std::vector<NVU32> rpcLog;
    std::vector<NVU32> freedHandles;

    void enqueueRx(const std::vector<unsigned char> &raw)
    {
        const NVU32 elements = static_cast<NVU32>(raw.size()) / 4096u;
        for (NVU32 e = 0u; e < elements; ++e) {
            const NVU32 slot = (rxProducer + e) % producerCount;
            const NVU32 off = layout.statusQueueOffset + 4096u + slot * 4096u;
            std::memcpy(shared + off, raw.data() + e * 4096u, 4096u);
        }
        rxProducer = (rxProducer + elements) % producerCount;
        put32(shared + layout.statusQueueOffset + 16u, rxProducer);
    }

    std::vector<unsigned char> buildStaticInfoPayload() const
    {
        std::vector<unsigned char> p(NV_GSP_STATIC_INFO_610_BYTES, 0u);
        put32(p.data() + 320u, 1u);
        put64(p.data() + 328u + 0u, 0ull);
        put64(p.data() + 328u + 8u, wprMeta.fbSize - 1ull);
        p[1224u] = 1u;
        put64(p.data() + 1232u, 0x9988776655443322ull);
        put32(p.data() + 1324u, 0x0000001fu);
        put64(p.data() + 1344u, wprMeta.fbSize);
        const char *name = "NVIDIA GeForce RTX 3050 Laptop GPU";
        const char *sname = "GA107";
        std::memcpy(p.data() + 1352u, name, std::strlen(name) + 1u);
        std::memcpy(p.data() + 1416u, sname, std::strlen(sname) + 1u);
        p[1488u] = 1u;
        put64(p.data() + 1504u, 0x120000000ull);
        put64(p.data() + 1512u, 0x120010000ull);
        p[1520u] = 1u;
        put32(p.data() + 1544u, 0xc1d00001u);
        put32(p.data() + 1548u, 0xc1d00002u);
        put32(p.data() + 1552u, 0xc1d00003u);
        put64(p.data() + 1576u, wprMeta.nonWprHeapOffset);
        put64(p.data() + 1584u, wprMeta.frtsOffset);
        return p;
    }

    void serviceCommandQueue()
    {
        const NVU32 hostWp = get32(shared + layout.commandQueueOffset + 16u);
        while (txReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + 4096u + txReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared + firstOff + 24u);
            const NVU32 elements = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elements * 4096u, 0u);
            for (NVU32 e = 0u; e < elements; ++e) {
                const NVU32 slot = (txReadPtr + e) % txMessageCount;
                std::memcpy(linear.data() + e * 4096u,
                            shared + layout.commandQueueOffset + 4096u + slot * 4096u, 4096u);
            }
            txReadPtr = (txReadPtr + elements) % txMessageCount;
            put32(shared + layout.statusQueueOffset + 32u, txReadPtr);

            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            const std::vector<unsigned char> payload(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            rpcLog.push_back(fn);

            if (!bootDone) {
                // Boot init RPCs (72, 73) are async; after SET_REGISTRY emit GSP_INIT_DONE!
                if (fn == NV_GSP_INIT_RPC_FN_SET_REGISTRY) {
                    bootDone = true;
                    enqueueRx(buildWireRecord(NV_GSP_MSG_EVENT_GSP_INIT_DONE, 0u, rxNextTransport++, 0u, {1u}));
                }
                continue;
            }
            if (fn == NV_GSP_RPC610_FN_GET_GSP_STATIC_INFO) {
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, buildStaticInfoPayload()));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_ALLOC) {
                std::vector<unsigned char> reply = payload;
                put32(reply.data() + 16u, 0u);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_CONTROL) {
                std::vector<unsigned char> reply = payload;
                const NVU32 cmd = get32(payload.data() + 8u);
                put32(reply.data() + 12u, 0u);
                if (cmd == NV_GSP_RM_CTRL_CMD_CE_GET_CAPS_V2 && reply.size() >= 48u) {
                    reply[44u] = 0x77u;
                    reply[45u] = 0x01u;
                } else if (cmd == NV_GSP_RM_CTRL_CMD_GET_WORK_SUBMIT_TOKEN && reply.size() >= 44u) {
                    put32(reply.data() + 40u, workSubmitToken);
                }
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_MAP_MEMORY_DMA) {
                std::vector<unsigned char> reply = payload;
                put64(reply.data() + 40u, mappedVaCursor);
                mappedVaCursor += 0x10000000ull;
                put32(reply.data() + 48u, 0u);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA) {
                std::vector<unsigned char> reply = payload;
                put32(reply.data() + 40u, 0u);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                std::vector<unsigned char> reply = payload;
                freedHandles.push_back(get32(payload.data() + 8u));
                put32(reply.data() + 12u, 0u);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            }
        }
    }

    static NVU32 prefixRead(void *ctx, NVU32 reg)
    {
        auto &s = *static_cast<FullGa107HardwareSim *>(ctx);
        if (reg == 0x1100f4u || reg == 0x8400f4u) return 0x80000400u;
        if ((reg == 0x111668u || reg == 0x841668u) && s.regs[reg] == 0u) return 1u;
        if (reg == 0x110118u || reg == 0x840118u) return 2u;
        if (reg == 0x110100u) return 0x40u | (s.fwStarted ? 0x10u : 0u);
        if (reg == 0x840100u) return 0x40u | (s.secStarted ? 0x10u : 0u);
        if (reg == 0x1438u) return 0u;
        if (reg == 0x1fa828u) return s.fwStarted ? 0x10u : 0u;
        if (reg == 0x1fa824u) return s.fwStarted ? 0x0123400fu : 0u;
        return s.regs[reg];
    }
    static void prefixWrite(void *ctx, NVU32 reg, NVU32 val)
    {
        auto &s = *static_cast<FullGa107HardwareSim *>(ctx);
        s.regs[reg] = val;
        if (reg == 0x110130u) s.fwStarted = true;
        if (reg == 0x840130u) {
            s.secStarted = true;
            s.regs[0x840040u] = 0u;
            s.regs[0x840044u] = 0x99u;
        }
    }
    static NVU32 compRead32(void *, NVU32 reg, NVU32 *val)
    {
        *val = (reg == nvGspRiscvReg(NV_PRISCV_RISCV_CPUCTL)) ? 0x80u : 0u;
        return 0u;
    }
    static NVU32 compWrite32(void *ctx, NVU32 reg, NVU32 val)
    {
        auto &s = *static_cast<FullGa107HardwareSim *>(ctx);
        s.regs[reg] = val;
        if (reg == NV_GSP_QUEUE_HEAD_BASE) s.serviceCommandQueue();
        return 0u;
    }
    static NVU32 readQueue(void *, const unsigned char *b, NVU32 off, unsigned char *dst, NVU32 n, NVU32 *d)
    {
        std::memcpy(dst, b + off, n);
        *d = n;
        return 0u;
    }
    static NVU32 writeQueue(void *, unsigned char *b, NVU32 off, const unsigned char *src, NVU32 n, NVU32 *d)
    {
        std::memcpy(b + off, src, n);
        *d = n;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 dispatchEvent(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 service(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *out) { *out = static_cast<FullGa107HardwareSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 us) { static_cast<FullGa107HardwareSim *>(ctx)->now += us; }
};

static void runFullGa107Pipeline()
{
    // Stage 0: Load real 610.57.04 Booter Load + bootloader fixtures and synthetic VBIOS.
    auto fw = fwsec_test::make(checkBool);
    fwsec_test::makeBaseRom(fw.rom);
    const auto facts = nvGa107ObserveBootFacts(NV_GSP_GA107_PCI_VENDOR_ID, NV_GSP_GA107_PCI_DEVICE_ID,
                                               readStaticBootReg, nullptr);
    checkBool("observed GA107 silicon boot facts", facts.targetConfirmed);

    auto vpolicy = nvVbiosAcquireDefaultPolicy();
    vpolicy.useDebugFwsec = facts.useDebugFwsec;
    NVVbiosAcquireOutcome capture = {};
    if (!checkBool("VBIOS chain & FWSEC V3 lookup succeeded",
                   nvVbiosValidateImage(fw.rom.data(), static_cast<NVU32>(fw.rom.size()),
                                        &vpolicy, &capture.attempts[0]) == NV_VBIOS_ACQ_OK))
        return;
    capture.attemptCount = 1u;
    capture.selected = 0u;
    capture.image = fw.rom.data();
    capture.imageBytes = capture.attempts[0].imageBytes;
    const auto fwsecFuse = nvGa107ObserveFwsecFuse(facts, capture, readStaticBootReg, nullptr);

    NVBootloaderTestFixture bootloader;
    if (!checkBool("real 610.57.04 bootloader fixture loaded",
                   bootloader.load(NV_FIRMWARE_DIR "/bootloader-570.144.bin")))
        return;
    std::ifstream file(NV_FIRMWARE_DIR "/booter_load-570.144.bin", std::ios::binary);
    const std::vector<unsigned char> booter(std::istreambuf_iterator<char>(file), {});
    NVGspBooterHsPlan hs = {};
    if (!checkBool("real 610.57.04 Booter Load parsed",
                   nvGspPlanBooterHs(booter.data(), booter.size(), &hs) == NV_GSP_BOOTER_HS_OK))
        return;
    NVGspBooterFuseReadPlan fusePlan = {};
    NVGspBooterFuseObservation booterFuse = {};
    checkBool("SEC2 Booter fuse observed",
              nvGspPlanGa107BooterFuseRead(NV_GSP_GA107_PCI_VENDOR_ID, NV_GSP_GA107_PCI_DEVICE_ID,
                                           facts.chipId0, facts.boot42, hs.ucodeId, &fusePlan) == NV_GSP_BOOTER_FUSE_OK &&
              nvGspDecodeGa107BooterFuse(&fusePlan, readStaticBootReg(nullptr, fusePlan.registerOffset),
                                         &booterFuse) == NV_GSP_BOOTER_FUSE_OK);
    std::vector<unsigned char> privateBooter(hs.firmwareBytes);
    NVGspBooterFusePatchPlan patch = {};
    checkBool("private Booter Load image patched",
              nvGspBuildObservedBooterPrivateImage(booter.data(), booter.size(), &booterFuse,
                                                   privateBooter.data(), privateBooter.size(),
                                                   &patch) == NV_GSP_BOOTER_FUSE_PATCH_OK);

    // Stage 1: Single-owner DMA backing reservation (17 slots under 1 PCI provider).
    FullStackDma dma;
    const auto dmaOps = dma.ops();
    NVGspQueuePlan queuePlan = {};
    nvGspBuildQueuePlan610(0u, &queuePlan);
    std::vector<NVGspWprU64> radix3Pages(16u, 0ull);
    std::vector<NVGspWprU64> queuePages(queuePlan.pageTableEntryCount, 0ull);
    const NVGa107BootBackingRequest backingReq = {
        &dma.providerToken,
        fw.image.size(),
        privateBooter.size(),
        bootloader.plan.allocationBytes,
        16u * NV_GSP_QUEUE_PAGE_BYTES,
        queuePlan,
        radix3Pages.data(), static_cast<NVU32>(radix3Pages.size()),
        queuePages.data(), static_cast<NVU32>(queuePages.size())
    };
    NVGa107BootBacking backing = {};
    NVGa107NormalBootSessionState sessionState = {};
    if (!checkBool("single-owner DMA backing reserved all 17 slots cleanly",
                   nvGa107BootBackingReserve(&backing, &sessionState.obligations, &backingReq, &dmaOps) ==
                       NV_GA107_BACKING_OK &&
                   backing.active && dma.live.size() == 17u))
        return;

    // Bind LibOS610 + NormalBootMapping directly from owned DMA slots and stage cold LibOS!
    NVGspLibos610Backing libos = {};
    NVGa107NormalBootMapping mapping = {};
    checkBool("LibOS610 and NormalBootMapping bound directly from owned backing",
              nvGa107BootBackingBindLibos610(&backing, &libos) == NV_GA107_BACKING_OK &&
              nvGa107BootBackingFillMapping(&backing, facts.chipId0, 1000u, &mapping) == NV_GA107_BACKING_OK);

    NVGspCachedArgs610Input cachedArgs = {};
    cachedArgs.queue = queuePlan;
    cachedArgs.queueTableAddress = backing.queueShared.pages[0];
    NVGspLibosMailboxPlan mb = {};
    checkBool("production nvGspStageLibos610 staged owned LibOS/queue/logs",
              nvGspStageLibos610(cachedArgs, libos, &mb) == NV_GSP_LIBOS_610_OK);

    // Seed peer SWAP_RX status header into owned queueShared backing.
    const NVU32 producerCount = queuePlan.statusQueueBytes / 4096u - 1u;
    const NVU32 statusHdr[] = {0u, queuePlan.statusQueueBytes, 4096u, producerCount, 0u, 1u, 32u, 4096u};
    for (NVU32 i = 0u; i < 8u; ++i)
        put32(backing.queueShared.cpu + queuePlan.statusQueueOffset + 4u * i, statusHdr[i]);

    // Build WPR candidate from owned Radix3 root + owned bootloader IOVA!
    NVGspWprCandidateInput wprIn = {};
    wprIn.factsPrepared = wprIn.sysmemPrepared = true;
    wprIn.facts.fbSizeBytes = fw.meta.fbSize;
    wprIn.facts.vgaWorkspacePolicyOffset = fw.meta.gspFwWprEnd + NV_GSP_WPR_ALIGNMENT_BYTES;
    wprIn.facts.mmuLockValid = true;
    wprIn.facts.mmuLockLo = fw.meta.gspFwWprEnd;
    wprIn.sysmem.radix3RootGpuAddress = backing.radix3.pages[0];
    wprIn.sysmem.radix3ImageBytes = 0x400000u;
    wprIn.sysmem.bootGpuAddress = backing.bootloader.iova;
    wprIn.sysmem.bootImageBytes = bootloader.plan.sourceBytes;
    wprIn.sysmem.bootCodeOffset = bootloader.plan.monitorCodeOffset;
    wprIn.sysmem.bootDataOffset = bootloader.plan.monitorDataOffset;
    wprIn.sysmem.bootManifestOffset = bootloader.plan.manifestOffset;
    wprIn.sysmem.valid = true;
    NVGspWprCandidatePlan cand = {};
    if (!checkBool("WPR candidate built over owned Radix3 + bootloader IOVAs",
                   nvGspPlanGa107WprCandidate(&wprIn, &cand) == NV_GSP_WPR_CANDIDATE_OK))
        return;

    NVGa107NormalBootPrefixSources sources = {};
    sources.planSources = {
        fw.image.data(), static_cast<NVU32>(fw.image.size()),
        booter.data(), booter.size(),
        privateBooter.data(), hs.firmwareBytes,
        booterFuse, backing.wprMeta.iova
    };
    sources.wprImageInput = cand.imageInput;
    sources.wprMetadata = cand.metadata;
    sources.wprMetadataDmaAddress = backing.wprMeta.iova;
    sources.wprMetadataMappingBytes = backing.wprMeta.bytes;
    sources.libosListDmaAddress = backing.libosList.iova;
    sources.libosListMappingBytes = backing.libosList.bytes;
    sources.bootloader = bootloader.bind(sources.wprImageInput, backing.bootloader.iova);

    checkBool("outbound sync covered all 17 owned DMA slots before boot",
              nvGa107BootBackingSyncForBoot(&backing, &dmaOps) == NV_GA107_BACKING_OK &&
              dma.syncCalls == 17u);

    // Stage 2: Execute complete normal boot session -> GSP_INIT_DONE + live 610 RPC session!
    NVGa107SystemInfo610Source sysInfo = {};
    sysInfo.boot = facts;
    sysInfo.pcie = {true, 0x10000000u, 0x00410c43u};
    sysInfo.pciId = facts.pciVendorId | (facts.pciDeviceId << 16);
    sysInfo.pciSubsystem = 0x132b1462u;
    sysInfo.pciClassRevision = 0x030200a1u;
    sysInfo.pciBus = 1u;
    sysInfo.bar0 = 0x60000000ull; sysInfo.bar0Bytes = 0x01000000ull;
    sysInfo.bar1 = 0x4000000000ull; sysInfo.bar1Bytes = 0x100000000ull;
    sysInfo.bar3 = 0x4100000000ull; sysInfo.bar3Bytes = 0x02000000ull;
    sysInfo.maxUserVa = 0x00007fffffffffffuLL;
    sysInfo.hostPageSize = 4096u;
    sysInfo.topologyKnown = true;

    static constexpr char kRegName[] = "RmGspEnable";
    const NVGspRegistry610Entry regEntry = {kRegName, sizeof(kRegName), NV_GSP_REGISTRY_610_DWORD, 1u, nullptr, 0u};
    const NVGa107NormalBootSessionInput bootIn = {
        {&facts, &fwsecFuse, &capture, &mapping, &sources, &queuePlan, &libos},
        &sysInfo, &regEntry, 1u, false
    };

    FullGa107HardwareSim sim;
    sim.layout = queuePlan;
    sim.shared = backing.queueShared.cpu;
    sim.wprMeta = sources.wprMetadata;
    sim.producerCount = producerCount;

    const NVGa107NormalBootSessionIo bootIo = {
        {FullGa107HardwareSim::prefixRead, FullGa107HardwareSim::prefixWrite, &sim, true},
        {FullGa107HardwareSim::compRead32, FullGa107HardwareSim::compWrite32,
         FullGa107HardwareSim::readQueue, FullGa107HardwareSim::writeQueue,
         FullGa107HardwareSim::fence, nullptr, FullGa107HardwareSim::dispatchEvent,
         FullGa107HardwareSim::service, &sim, true},
        true
    };
    const NVGspRunTiming timing = {FullGa107HardwareSim::nowUs, FullGa107HardwareSim::delayUs, &sim};
    const NVGa107NormalBootSessionBudget bootBudget = {
        {{500u, 8u, NV_GSP_RUN_MAX_STEPS},
         {500u, 8u, NV_GSP_RUN_MAX_STEPS},
         {1000000u, 8u, NV_GSP_RUN_MAX_STEPS},
         10000000ull},
        {100u, 10u, 64u, 2000u, 20000000ull}
    };

    auto bootWs = std::make_unique<NVGa107NormalBootWorkspace>();
    NVGa107NormalBootSessionResult bootRes = {};
    if (!checkBool("normal boot session reached OBSERVED_INIT_DONE with live 610 RPC session",
                   nvGa107RunNormalBootSession(&bootIn, &bootIo, &timing, &bootBudget,
                                               bootWs.get(), &sessionState, &bootRes) ==
                       NV_GA107_BOOT_SESSION_OBSERVED_INIT_DONE &&
                   bootRes.rpcSessionReady))
        return;

    // Stage 3: Post-boot obligation-gated teardown releases 3 staging slots, keeps 14 + provider pinned!
    NVGa107BootBackingReleaseReport postBootRel = {};
    checkBool("post-boot backing teardown released 3 staging slots and pinned 14 live slots + provider",
              nvGa107BootBackingReleaseEligible(&backing, &sessionState.obligations, &dmaOps, &postBootRel) ==
                  NV_GA107_BACKING_OK &&
              postBootRel.releasedSlots == 3u && postBootRel.pinnedSlots == 14u &&
              postBootRel.providerStillPinned && dma.live.size() == 14u && dma.providerReleases == 0);

    // Stage 4: Core RM bootstrap over the live handed-off 610 RPC session!
    NVGspRpc610Session rpc = bootRes.rpcSession;
    const NVGspRpc610Io rpcIo = {
        FullGa107HardwareSim::compWrite32, FullGa107HardwareSim::readQueue,
        FullGa107HardwareSim::writeQueue, FullGa107HardwareSim::fence,
        FullGa107HardwareSim::dispatchEvent, FullGa107HardwareSim::service, &sim, true
    };
    const NVGspRpc610Budget rpcBudget = {100u, 8u, 32u, 2000u, 20000000ull};
    auto rmWs = std::make_unique<NVGspRmBootstrap610Workspace>();

    const NVGspRmBootstrap610Config rmCfg = {
        0xcaf00001u, 0xcaf00002u, 0xcaf00003u, 0xcaf00004u, 0xcaf00005u,
        100u, "NV3050Probe", 0x100000000ull, 0u, true, true, &sources.wprMetadata
    };
    NVGspRmBootstrap610Result rmRes = {};
    if (!checkBool("RM core bootstrap succeeded with WPR match, CE caps, and Copy TSG",
                   nvGspBootstrapGa107RmCore610(&rpc, &rpcIo, &timing, &rpcBudget,
                                                backing.queueShared.cpu,
                                                static_cast<NVU32>(backing.queueShared.bytes),
                                                &rmCfg, rmWs.get(), &rmRes) == NV_GSP_RM610_OK &&
                   rmRes.staticInfoValid && rmRes.ceCapsObserved &&
                   rmRes.ceCapsTbl[0] == 0x77u && nvGspRm610AllocatedCount(rmRes.handles) == 5u))
        return;

    // Stage 5: Map pushbuffer + src GPU VA, bring up CE channel (C56F + C7B5), plan real 4 KiB DMA copy!
    NVGspWprU64 pushGpuVa = 0ull, srcGpuVa = 0ull;
    NVU32 rmSt = ~0u;
    NVGspRpc610CallResult rpcCall = {};
    const NVGspMapMemoryDma610Request mapPush = {
        rmCfg.hClient, rmCfg.hDevice, rmCfg.hVaspace, 0xcaf00020u, 0ull, 4096ull, 0u, 0u, 0ull
    };
    const NVGspMapMemoryDma610Request mapSrc = {
        rmCfg.hClient, rmCfg.hDevice, rmCfg.hVaspace, 0xcaf00021u, 0ull, 4096ull, 0u, 0u, 0ull
    };
    checkBool("MAP_MEMORY_DMA mapped pushbuffer and src buffers into GPU VASpace",
              nvGspRmMapMemoryDma610(&rpc, &rpcIo, &timing, &rpcBudget,
                                     backing.queueShared.cpu, static_cast<NVU32>(backing.queueShared.bytes),
                                     rmWs.get(), &mapPush, &pushGpuVa, &rmSt, &rpcCall) == NV_GSP_RM610_OK &&
              nvGspRmMapMemoryDma610(&rpc, &rpcIo, &timing, &rpcBudget,
                                     backing.queueShared.cpu, static_cast<NVU32>(backing.queueShared.bytes),
                                     rmWs.get(), &mapSrc, &srcGpuVa, &rmSt, &rpcCall) == NV_GSP_RM610_OK &&
              pushGpuVa == 0x0000001010000000ull && srcGpuVa == 0x0000001020000000ull);

    const NVGspCeChannel610Config chCfg = {
        0xcaf00011u, 0xcaf00012u, 0u, 0u, 0xcaf00010u,
        0x0000001000000000ull, 1024u, 0ull, 0u, 100u,
        true, true, true, true
    };
    NVGspCeChannel610Result chRes = {};
    if (!checkBool("CE channel bring-up reached submitReady with work-submit token",
                   nvGspBringupGa107CeChannel610(&rpc, &rpcIo, &timing, &rpcBudget,
                                                 backing.queueShared.cpu,
                                                 static_cast<NVU32>(backing.queueShared.bytes),
                                                 &rmRes.handles, &chCfg, rmWs.get(), &chRes) == NV_GSP_RM610_OK &&
                   chRes.channel.readiness.submitReady &&
                   chRes.channel.workSubmitToken == sim.workSubmitToken))
        return;

    NVGspCeCopySubmitPlan610 copyPlan = {};
    checkBool("full-stack C7B5 copy submission planned directly from live CE channel",
              nvGspPlanCeChannelCopy610(&chRes.channel, srcGpuVa, 0x0000001030000000ull,
                                        4096u, pushGpuVa, 0u, 0u, &copyPlan) == NV_GSP_RM610_OK &&
              copyPlan.submission.pushDwords == NV_SUBMIT_COPY_PUSH_DWORDS &&
              copyPlan.submission.push[1] == NV_GSP_RM_CLASS_AMPERE_DMA_COPY_B &&
              copyPlan.ringWrite.slot == 0u && copyPlan.ringWrite.newGpPut == 1u &&
              copyPlan.workSubmitToken == sim.workSubmitToken);

    // Stage 6: Full reverse-order RM teardown (UNMAP -> CE -> Channel -> TSG -> VASpace -> Subdev -> Dev -> Root)!
    const NVGspUnmapMemoryDma610Request unmapSrc = {
        rmCfg.hClient, rmCfg.hDevice, rmCfg.hVaspace, 0xcaf00021u, 0u, srcGpuVa, 4096ull
    };
    const NVGspUnmapMemoryDma610Request unmapPush = {
        rmCfg.hClient, rmCfg.hDevice, rmCfg.hVaspace, 0xcaf00020u, 0u, pushGpuVa, 4096ull
    };
    checkBool("UNMAP_MEMORY_DMA unmapped src and pushbuffer cleanly",
              nvGspRmUnmapMemoryDma610(&rpc, &rpcIo, &timing, &rpcBudget,
                                       backing.queueShared.cpu, static_cast<NVU32>(backing.queueShared.bytes),
                                       rmWs.get(), &unmapSrc, &rmSt, &rpcCall) == NV_GSP_RM610_OK &&
              nvGspRmUnmapMemoryDma610(&rpc, &rpcIo, &timing, &rpcBudget,
                                       backing.queueShared.cpu, static_cast<NVU32>(backing.queueShared.bytes),
                                       rmWs.get(), &unmapPush, &rmSt, &rpcCall) == NV_GSP_RM610_OK);

    NVGspRmTeardown610Result ceTd = {}, rmTd = {};
    checkBool("CE channel reverse teardown freed C7B5 then C56F",
              nvGspTeardownGa107CeChannel610(&rpc, &rpcIo, &timing, &rpcBudget,
                                             backing.queueShared.cpu, static_cast<NVU32>(backing.queueShared.bytes),
                                             &chRes.channel, rmWs.get(), &ceTd) == NV_GSP_RM610_OK &&
              ceTd.freedCount == 2u && ceTd.remainingCount == 0u);
    checkBool("RM core reverse teardown freed TSG, VASpace, Subdevice, Device, Root",
              nvGspTeardownGa107RmCore610(&rpc, &rpcIo, &timing, &rpcBudget,
                                          backing.queueShared.cpu, static_cast<NVU32>(backing.queueShared.bytes),
                                          &rmRes.handles, rmWs.get(), &rmTd) == NV_GSP_RM610_OK &&
              rmTd.freedCount == 5u && rmTd.remainingCount == 0u);

    checkBool("all 7 RM handles freed in exact strict reverse dependency order",
              sim.freedHandles.size() == 7u &&
              sim.freedHandles[0] == chCfg.hCopyEngine &&
              sim.freedHandles[1] == chCfg.hChannel &&
              sim.freedHandles[2] == rmCfg.hCopyTsg &&
              sim.freedHandles[3] == rmCfg.hVaspace &&
              sim.freedHandles[4] == rmCfg.hSubdevice &&
              sim.freedHandles[5] == rmCfg.hDevice &&
              sim.freedHandles[6] == rmCfg.hClient);
    checkBool("live GSP DMA backing (14 slots) and PCI provider remain pinned until hardware retirement",
              dma.live.size() == 14u && backing.providerRetained && dma.providerReleases == 0 &&
              !rpc.faulted);
    checkBool("complete 25-RPC wire trace ran over one continuous 610 session without faults",
              sim.rpcLog.size() == 25u &&
              sim.rpcLog[0] == NV_GSP_INIT_RPC_FN_GSP_SET_SYSTEM_INFO &&
              sim.rpcLog[1] == NV_GSP_INIT_RPC_FN_SET_REGISTRY &&
              sim.rpcLog[2] == NV_GSP_RPC610_FN_GET_GSP_STATIC_INFO &&
              sim.rpcLog.back() == NV_GSP_RPC610_FN_FREE &&
              rpc.nextRpcSequence == 23u);
    checkBool("re-attempting DMA reserve while live GSP backing is pinned is refused",
              nvGa107BootBackingReserve(&backing, &sessionState.obligations, &backingReq, &dmaOps) ==
                  NV_GA107_BACKING_ERR_BUSY);
}

int main()
{
    runFullGa107Pipeline();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
