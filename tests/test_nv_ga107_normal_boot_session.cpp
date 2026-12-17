// SPDX-License-Identifier: MIT
// Host-only end-to-end verification of NVGa107NormalBootSession.hpp:
// owner-held workspace, cold admission -> 610 init payload staging/validation ->
// prefix -> completion -> live 610 RPC handoff -> post-boot GET_GSP_STATIC_INFO,
// plus sticky cumulative DMA retention/quarantine obligations.
#include "NVGa107NormalBootSession.hpp"
#include "NVGspWprCandidate.hpp"
#include "nv_fwsec_test_fixture.hpp"
#include "nv_libos_test_fixture.hpp"
#include "nv_bootloader_test_fixture.hpp"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <memory>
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

static bool checkStatus(const char *label, NVGa107NormalBootSessionStatus got,
                        NVGa107NormalBootSessionStatus want)
{
    ++gChecks;
    if (got != want) {
        ++gFailures;
        std::printf("FAIL: %s got=%s want=%s\n", label,
                    nvGa107NormalBootSessionStatusName(got),
                    nvGa107NormalBootSessionStatusName(want));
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
    case 0x008241e0u: return 0u; // GSP FWSEC ID 9, fuse version 0
    case 0x00824148u: return 0u; // SEC2 Booter ID 3, fuse version 0
    default: return ~0u;
    }
}

struct SessionFixture {
    fwsec_test::Fixture fw;
    NVBootloaderTestFixture bootloader;
    std::vector<unsigned char> booter;
    std::vector<unsigned char> privateBooter;

    NVGa107BootFacts facts = {};
    NVGa107FwsecFuse fwsecFuse = {};
    NVVbiosAcquireOutcome capture = {};
    NVGa107NormalBootMapping mapping = {};
    NVGa107NormalBootPrefixSources sources = {};
    NVGspQueuePlan queue = {};
    std::vector<NVGspLibosU64> queuePages;
    std::vector<unsigned char> shared;
    std::vector<unsigned char> rmArgs;
    NVGspLibosMemoryRegion list[NV_GSP_LIBOS_INIT_MAX_REGIONS] = {};
    NVLibosTestLogs logs;
    NVGspLibos610Backing libos = {};

    NVGa107SystemInfo610Source sysInfo = {};
    static constexpr char kRegKey[] = "RmGspTest";
    NVGspRegistry610Entry regEntries[1] = {};

    bool ready = false;

    SessionFixture()
    {
        fw = fwsec_test::make(checkBool);
        fwsec_test::makeBaseRom(fw.rom);
        facts = nvGa107ObserveBootFacts(NV_GSP_GA107_PCI_VENDOR_ID, NV_GSP_GA107_PCI_DEVICE_ID,
                                        readStaticBootReg, nullptr);
        auto policy = nvVbiosAcquireDefaultPolicy();
        policy.useDebugFwsec = facts.useDebugFwsec;
        auto &attempt = capture.attempts[0];
        if (nvVbiosValidateImage(fw.rom.data(), static_cast<NVU32>(fw.rom.size()), &policy, &attempt) != NV_VBIOS_ACQ_OK)
            return;
        capture.attemptCount = 1u;
        capture.selected = 0u;
        capture.image = fw.rom.data();
        capture.imageBytes = attempt.imageBytes;
        fwsecFuse = nvGa107ObserveFwsecFuse(facts, capture, readStaticBootReg, nullptr);
        if (!bootloader.load(NV_FIRMWARE_DIR "/bootloader-570.144.bin")) return;

        NVGspWprCandidateInput wpr = {};
        wpr.factsPrepared = wpr.sysmemPrepared = true;
        wpr.facts.fbSizeBytes = fw.meta.fbSize;
        wpr.facts.vgaWorkspacePolicyOffset = fw.meta.gspFwWprEnd + NV_GSP_WPR_ALIGNMENT_BYTES;
        wpr.facts.mmuLockValid = true;
        wpr.facts.mmuLockLo = fw.meta.gspFwWprEnd;
        wpr.sysmem.radix3RootGpuAddress = 0x40000000ull;
        wpr.sysmem.radix3ImageBytes = 0x400000u;
        wpr.sysmem.bootGpuAddress = 0x30000000ull;
        wpr.sysmem.bootImageBytes = bootloader.plan.sourceBytes;
        wpr.sysmem.bootCodeOffset = bootloader.plan.monitorCodeOffset;
        wpr.sysmem.bootDataOffset = bootloader.plan.monitorDataOffset;
        wpr.sysmem.bootManifestOffset = bootloader.plan.manifestOffset;
        wpr.sysmem.valid = true;
        NVGspWprCandidatePlan cand = {};
        if (nvGspPlanGa107WprCandidate(&wpr, &cand) != NV_GSP_WPR_CANDIDATE_OK) return;
        sources.wprImageInput = cand.imageInput;
        sources.bootloader = bootloader.bind(sources.wprImageInput, wpr.sysmem.bootGpuAddress);
        sources.wprMetadata = cand.metadata;
        sources.wprMetadataDmaAddress = 0x234560000ull;
        sources.wprMetadataMappingBytes = NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES;
        sources.libosListDmaAddress = 0x345670000ull;
        sources.libosListMappingBytes = NV_GSP_LIBOS_INIT_LIST_BYTES;

        std::ifstream file(NV_FIRMWARE_DIR "/booter_load-570.144.bin", std::ios::binary);
        booter.assign(std::istreambuf_iterator<char>(file), {});
        NVGspBooterHsPlan hs = {};
        if (nvGspPlanBooterHs(booter.data(), booter.size(), &hs) != NV_GSP_BOOTER_HS_OK) return;
        NVGspBooterFuseReadPlan fusePlan = {};
        if (nvGspPlanGa107BooterFuseRead(NV_GSP_GA107_PCI_VENDOR_ID, NV_GSP_GA107_PCI_DEVICE_ID,
                                         facts.chipId0, facts.boot42, hs.ucodeId, &fusePlan) != NV_GSP_BOOTER_FUSE_OK)
            return;
        if (nvGspDecodeGa107BooterFuse(&fusePlan, readStaticBootReg(nullptr, fusePlan.registerOffset),
                                       &sources.planSources.booterFuse) != NV_GSP_BOOTER_FUSE_OK)
            return;
        privateBooter.resize(hs.firmwareBytes);
        NVGspBooterFusePatchPlan patch = {};
        if (nvGspBuildObservedBooterPrivateImage(booter.data(), booter.size(),
                                                 &sources.planSources.booterFuse,
                                                 privateBooter.data(), privateBooter.size(),
                                                 &patch) != NV_GSP_BOOTER_FUSE_PATCH_OK)
            return;
        sources.planSources.fwsecPrivateImage = fw.image.data();
        sources.planSources.fwsecPrivateImageBytes = static_cast<NVU32>(fw.image.size());
        sources.planSources.booterContainer = booter.data();
        sources.planSources.booterContainerBytes = booter.size();
        sources.planSources.booterPrivateImage = privateBooter.data();
        sources.planSources.booterPrivateImageBytes = hs.firmwareBytes;
        sources.planSources.wprMetaDmaAddress = sources.wprMetadataDmaAddress;

        mapping.fwsecDmaAddress = 0x123456780000ull;
        mapping.fwsecDmaBytes = fw.image.size();
        mapping.booterDmaAddress = 0x223456780000ull;
        mapping.booterDmaBytes = privateBooter.size();
        mapping.wprMetaDmaAddress = sources.wprMetadataDmaAddress;
        mapping.wprMetaDmaBytes = sources.wprMetadataMappingBytes;
        mapping.chipId0 = facts.chipId0;
        mapping.waitTimeoutUs = 1000u;
        mapping.bareMetalSilicon = true;
        mapping.fwsecCoherentSysmem = mapping.fwsecGpuContiguous = true;
        mapping.booterCoherentSysmem = mapping.booterGpuContiguous = true;
        mapping.wprMetaGpuContiguous = true;

        nvGspBuildQueuePlan610(0u, &queue);
        queuePages.resize(queue.pageTableEntryCount);
        for (std::size_t i = 0; i < queuePages.size(); ++i)
            queuePages[i] = 0x456780000ull + i * 0x3000ull;
        shared.assign(queue.sharedBytes, 0u);
        rmArgs.assign(NV_GSP_CACHED_ARGS_PAGE_BYTES, 0u);
        libos = {list, sizeof(list), sources.libosListDmaAddress,
                 rmArgs.data(), NV_GSP_CACHED_ARGS_PAGE_BYTES, sources.libosListDmaAddress + 4096u,
                 shared.data(), queue.sharedBytes, queuePages.data(), queue.pageTableEntryCount, {}};
        logs.bind(libos);

        NVGspCachedArgs610Input args = {};
        args.queue = queue;
        args.queueTableAddress = queuePages.front();
        NVGspLibosMailboxPlan mb = {};
        if (nvGspStageLibos610(args, libos, &mb) != NV_GSP_LIBOS_610_OK) return;

        // Seed peer status-queue header (SWAP_RX, rxHdrOff=32, entryOff=4096).
        const NVU32 producerCount = queue.statusQueueBytes / 4096u - 1u;
        const NVU32 statusHdr[] = {0u, queue.statusQueueBytes, 4096u, producerCount, 0u, 1u, 32u, 4096u};
        for (NVU32 i = 0u; i < 8u; ++i)
            put32(shared.data() + queue.statusQueueOffset + 4u * i, statusHdr[i]);

        sysInfo.boot = facts;
        sysInfo.pcie = {true, 0x10000000u, 0x00410c43u}; // FLR supported + readable link cap
        sysInfo.pciId = facts.pciVendorId | (facts.pciDeviceId << 16);
        sysInfo.pciSubsystem = 0x132b1462u;
        sysInfo.pciClassRevision = 0x030200a1u;
        sysInfo.pciDomain = 0u;
        sysInfo.pciBus = 1u;
        sysInfo.pciDevice = 0u;
        sysInfo.pciFunction = 0u;
        sysInfo.bar0 = 0x60000000ull;
        sysInfo.bar0Bytes = 0x01000000ull;
        sysInfo.bar1 = 0x4000000000ull;
        sysInfo.bar1Bytes = 0x100000000ull;
        sysInfo.bar3 = 0x4100000000ull;
        sysInfo.bar3Bytes = 0x02000000ull;
        sysInfo.maxUserVa = 0x00007fffffffffffuLL;
        sysInfo.hostPageSize = 4096u;
        sysInfo.sysTimerOffsetNs = 123456u;
        sysInfo.topologyKnown = true;
        sysInfo.behindBridge = false;

        regEntries[0] = {kRegKey, sizeof(kRegKey), NV_GSP_REGISTRY_610_DWORD, 1u, nullptr, 0u};
        ready = true;
    }

    NVGa107NormalBootSessionInput makeInput(bool promGate = false) const
    {
        return {{&facts, &fwsecFuse, &capture, &mapping, &sources, &queue, &libos},
                &sysInfo, regEntries, 1u, promGate};
    }

    static NVGa107NormalBootSessionBudget makeBudget()
    {
        return {
            {{500u, 8u, NV_GSP_RUN_MAX_STEPS},
             {500u, 8u, NV_GSP_RUN_MAX_STEPS},
             {1000000u, 8u, NV_GSP_RUN_MAX_STEPS},
             10000000ull},
            {100u, 10u, 64u, 2000u, 20000000ull}
        };
    }
};

constexpr char SessionFixture::kRegKey[];

// Full simulated GPU + GSP-RM covering prefix (FWSEC/GSP/SEC2), completion
// (GSP_INIT_DONE), and post-boot 610 RPCs (GET_GSP_STATIC_INFO) on one clock.
struct FullGpuSim {
    SessionFixture &fix;
    std::map<NVU32, NVU32> regs = {
        {0x1103c0u, 0xa5a50020u}, {0x111668u, 0x111u},
        {0x110624u, 0x10000010u}, {0x110600u, 0xa5a50112u},
        {0x8403c0u, 0x55660002u}, {0x841668u, 0x111u},
        {0x840624u, 0x90u},       {0x840600u, 0x115u}
    };
    NVGspWprU64 now = 1000u;
    bool fwStarted = false, secStarted = false;
    bool failFwsecAfterFirstWrite = false;
    bool rejectExtraPayload = false;
    NVU32 prefixReads = 0u, prefixWrites = 0u;
    NVU32 compCalls = 0u, extraValidateCalls = 0u;
    NVU32 producer = 0u;
    NVU32 txReadPtr = 0u;
    NVU32 producerCount = 63u;
    std::vector<std::vector<unsigned char>> rxQueue;
    std::size_t rxIdx = 0u;

    explicit FullGpuSim(SessionFixture &f) : fix(f)
    {
        producerCount = fix.queue.statusQueueBytes / 4096u - 1u;
        // Queue GSP_INIT_DONE (d3Hot = 1) as the first status-queue record.
        rxQueue.push_back(buildWireRecord(NV_GSP_MSG_EVENT_GSP_INIT_DONE, 0u, 0u, 0u, {1u}));
    }

    static NVU32 prefixRead(void *ctx, NVU32 reg)
    {
        auto &s = *static_cast<FullGpuSim *>(ctx);
        ++s.prefixReads;
        if (s.failFwsecAfterFirstWrite && s.prefixWrites >= 1u) return ~0u;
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
        auto &s = *static_cast<FullGpuSim *>(ctx);
        ++s.prefixWrites;
        s.regs[reg] = val;
        if (reg == 0x110130u) s.fwStarted = true;
        if (reg == 0x840130u) {
            s.secStarted = true;
            s.regs[0x840040u] = 0u;
            s.regs[0x840044u] = 0x99u;
        }
    }

    static NVU32 compRead32(void *ctx, NVU32 reg, NVU32 *val)
    {
        auto &s = *static_cast<FullGpuSim *>(ctx);
        ++s.compCalls;
        *val = (reg == nvGspRiscvReg(NV_PRISCV_RISCV_CPUCTL)) ? 0x80u : 0u;
        return 0u;
    }

    static NVU32 compWrite32(void *ctx, NVU32 reg, NVU32 val)
    {
        auto &s = *static_cast<FullGpuSim *>(ctx);
        ++s.compCalls;
        s.regs[reg] = val;
        if (reg == NV_GSP_QUEUE_HEAD_BASE) {
            // Advance GSP's TX readPtr to match host's published writePtr.
            s.txReadPtr = get32(s.fix.shared.data() + s.fix.queue.commandQueueOffset + 16u);
            put32(s.fix.shared.data() + s.fix.queue.statusQueueOffset + 32u, s.txReadPtr);
        }
        return 0u;
    }

    static NVU32 readQueue(void *ctx, const unsigned char *shared, NVU32 off,
                           unsigned char *dst, NVU32 n, NVU32 *done)
    {
        auto &s = *static_cast<FullGpuSim *>(ctx);
        ++s.compCalls;
        if (off == s.fix.queue.statusQueueOffset + 16u && n == 4u && s.rxIdx < s.rxQueue.size()) {
            const auto &raw = s.rxQueue[s.rxIdx++];
            const NVU32 elements = static_cast<NVU32>(raw.size()) / 4096u;
            for (NVU32 e = 0u; e < elements; ++e) {
                const NVU32 slot = (s.producer + e) % s.producerCount;
                const NVU32 dstOff = s.fix.queue.statusQueueOffset + 4096u + slot * 4096u;
                std::memcpy(s.fix.shared.data() + dstOff, raw.data() + e * 4096u, 4096u);
            }
            s.producer = (s.producer + elements) % s.producerCount;
            put32(s.fix.shared.data() + s.fix.queue.statusQueueOffset + 16u, s.producer);
        }
        std::memcpy(dst, shared + off, n);
        *done = n;
        return 0u;
    }

    static NVU32 writeQueue(void *ctx, unsigned char *shared, NVU32 off,
                            const unsigned char *src, NVU32 n, NVU32 *done)
    {
        auto &s = *static_cast<FullGpuSim *>(ctx);
        ++s.compCalls;
        std::memcpy(shared + off, src, n);
        *done = n;
        return 0u;
    }

    static NVU32 fence(void *ctx, NVGspBootCompletionFence)
    {
        ++static_cast<FullGpuSim *>(ctx)->compCalls;
        return 0u;
    }

    static NVU32 dispatchEvent(void *ctx, const NVGspRpcResponsePlan *, const unsigned char *, NVU32)
    {
        ++static_cast<FullGpuSim *>(ctx)->compCalls;
        return 0u;
    }

    static NVU32 service(void *ctx, NVGspBootCompletionHealth *health)
    {
        ++static_cast<FullGpuSim *>(ctx)->compCalls;
        *health = NV_GSP_COMPLETION_HEALTHY;
        return 0u;
    }

    static NVU32 extraValidate(void *ctx, NVU32, const unsigned char *, NVU32)
    {
        auto &s = *static_cast<FullGpuSim *>(ctx);
        ++s.extraValidateCalls;
        return s.rejectExtraPayload ? 1u : 0u;
    }

    static bool nowUs(void *ctx, NVGspWprU64 *out)
    {
        *out = static_cast<FullGpuSim *>(ctx)->now;
        return true;
    }

    static void delayUs(void *ctx, NVU32 us)
    {
        static_cast<FullGpuSim *>(ctx)->now += us;
    }

    NVGa107NormalBootSessionIo makeSessionIo(bool allowWrites)
    {
        return {{prefixRead, prefixWrite, this, allowWrites},
                {compRead32, compWrite32, readQueue, writeQueue, fence, extraValidate,
                 dispatchEvent, service, this, allowWrites},
                allowWrites};
    }

    NVGspRpc610Io makeRpcIo(bool allowWrites)
    {
        return {compWrite32, readQueue, writeQueue, fence, dispatchEvent, service, this, allowWrites};
    }

    NVGspRunTiming makeTiming() { return {nowUs, delayUs, this}; }
};

static void testDryRehearsalAndPreMmioRefusals()
{
    SessionFixture fix;
    if (!checkBool("session fixture initialized from real 610 fixtures", fix.ready)) return;

    auto ws = std::make_unique<NVGa107NormalBootWorkspace>();
    NVGa107NormalBootSessionState state = {};
    NVGa107NormalBootSessionResult res = {};
    FullGpuSim sim(fix);
    const auto input = fix.makeInput(false);
    const auto ioDry = sim.makeSessionIo(false);
    const auto timing = sim.makeTiming();
    const auto budget = SessionFixture::makeBudget();

    checkStatus("dry rehearsal succeeds across all pre-execution stages",
                nvGa107RunNormalBootSession(&input, &ioDry, &timing, &budget, ws.get(), &state, &res),
                NV_GA107_BOOT_SESSION_DRY_REHEARSED);
    checkBool("dry rehearsal reports first planned FWSEC reset RMW and 610 payload sizes",
              res.firstPlannedFwsecWriteIndex == 1u &&
              res.firstPlannedFwsecWrite.kind == NV_FWSEC_OP_RMW &&
              res.firstPlannedFwsecWrite.reg == NV_PGSP_FALCON_ENGINE &&
              res.firstPlannedFwsecWrite.mask == 1u && res.firstPlannedFwsecWrite.value == 1u &&
              res.systemInfoBytes == NV_GSP_SYSTEM_INFO_610_BYTES && res.registryBytes > 8u &&
              !res.rpcSessionReady);
    checkBool("dry rehearsal issued zero callbacks and left every resource releasable",
              !sim.prefixReads && !sim.prefixWrites && !sim.compCalls && !state.enabledAttemptUsed &&
              !nvGa107BootProviderMustStayPinned(state.obligations) &&
              nvGa107BootResourceReleasable(state.obligations, NV_GA107_DMA_FWSEC_IMAGE) &&
              nvGa107BootResourceReleasable(state.obligations, NV_GA107_DMA_QUEUE_SHARED));

    // Dry rehearsal is repeatable.
    checkStatus("second dry rehearsal also succeeds",
                nvGa107RunNormalBootSession(&input, &ioDry, &timing, &budget, ws.get(), &state, &res),
                NV_GA107_BOOT_SESSION_DRY_REHEARSED);

    // Pre-MMIO refusals with allowWrites == true must issue zero callbacks and not consume attempt.
    const auto ioEn = sim.makeSessionIo(true);
    {
        auto badSys = fix.sysInfo;
        badSys.boot.chipId0 ^= 1u;
        auto badIn = input;
        badIn.systemInfoSource = &badSys;
        checkStatus("boot-facts mismatch between prefix and SystemInfo610 refused before MMIO",
                    nvGa107RunNormalBootSession(&badIn, &ioEn, &timing, &budget, ws.get(), &state, &res),
                    NV_GA107_BOOT_SESSION_ERR_IDENTITY_MISMATCH);
    }
    {
        auto badSys = fix.sysInfo;
        badSys.topologyKnown = false;
        auto badIn = input;
        badIn.systemInfoSource = &badSys;
        checkStatus("invalid SystemInfo610 refused before MMIO",
                    nvGa107RunNormalBootSession(&badIn, &ioEn, &timing, &budget, ws.get(), &state, &res),
                    NV_GA107_BOOT_SESSION_ERR_SYSTEM_INFO);
    }
    {
        auto badIn = input;
        badIn.registryEntryCount = 0u;
        checkStatus("empty 610 registry refused before MMIO",
                    nvGa107RunNormalBootSession(&badIn, &ioEn, &timing, &budget, ws.get(), &state, &res),
                    NV_GA107_BOOT_SESSION_ERR_REGISTRY);
    }
    {
        auto badBudget = budget;
        badBudget.completion.defaultRpcTimeoutUs = 0u;
        checkStatus("bad completion budget refused BEFORE prefix touches hardware",
                    nvGa107RunNormalBootSession(&input, &ioEn, &timing, &badBudget, ws.get(), &state, &res),
                    NV_GA107_BOOT_SESSION_ERR_COMPLETION_PREFLIGHT);
    }
    {
        // Independent PROM restore obligation persists even when an early stage refuses.
        NVGa107NormalBootSessionState promState = {};
        auto promIn = fix.makeInput(true);
        promIn.registryEntryCount = 0u;
        checkStatus("early refusal still preserves independent PROM gate restore obligation",
                    nvGa107RunNormalBootSession(&promIn, &ioEn, &timing, &budget, ws.get(), &promState, &res),
                    NV_GA107_BOOT_SESSION_ERR_REGISTRY);
        checkBool("PROM restore pins provider even when all DMA resources are releasable",
                  promState.obligations.promRestorePending &&
                  nvGa107BootProviderMustStayPinned(promState.obligations) &&
                  nvGa107BootResourceReleasable(promState.obligations, NV_GA107_DMA_FWSEC_IMAGE));
    }
    checkBool("all pre-MMIO refusals made zero callbacks and left enabledAttemptUsed false",
              !sim.prefixReads && !sim.prefixWrites && !sim.compCalls && !state.enabledAttemptUsed);

    // Additional pre-MMIO refusals: LibOS mismatch, prefix composition mismatch,
    // missing prefix write callback, alias, unknown resource enum, compact result size.
    {
        auto badLibos = fix.libos;
        badLibos.listAddress += 4096u;
        auto badIn = input;
        badIn.prefix.libos = &badLibos;
        checkStatus("detached LibOS list refused at LIBOS stage before MMIO",
                    nvGa107RunNormalBootSession(&badIn, &ioEn, &timing, &budget, ws.get(), &state, &res),
                    NV_GA107_BOOT_SESSION_ERR_LIBOS);
    }
    {
        auto badSrc = fix.sources;
        badSrc.planSources.wprMetaDmaAddress += NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES;
        auto badIn = input;
        badIn.prefix.sources = &badSrc;
        checkStatus("mismatched WPR metadata DMA address refused at PREFIX_COMPOSITION",
                    nvGa107RunNormalBootSession(&badIn, &ioEn, &timing, &budget, ws.get(), &state, &res),
                    NV_GA107_BOOT_SESSION_ERR_PREFIX_COMPOSITION);
    }
    {
        auto splitGate = ioDry;
        splitGate.completion.allowWrites = true;
        checkStatus("split-brain allowWrites between session and completion refused atomically",
                    nvGa107RunNormalBootSession(&input, &splitGate, &timing, &budget, ws.get(), &state, &res),
                    NV_GA107_BOOT_SESSION_ERR_INPUT);
    }
    {
        auto noPrefixWrite = ioEn;
        noPrefixWrite.prefix.write32 = nullptr;
        checkStatus("missing prefix write callback refused without consuming enabled attempt",
                    nvGa107RunNormalBootSession(&input, &noPrefixWrite, &timing, &budget, ws.get(), &state, &res),
                    NV_GA107_BOOT_SESSION_ERR_PREFIX_EXECUTION);
        checkBool("missing prefix callback did not consume enabledAttemptUsed",
                  res.prefixStatus == NV_GSP_PREFIX_ERR_IO && !state.enabledAttemptUsed);
    }
    {
        auto *aliasedOut = reinterpret_cast<NVGa107NormalBootSessionResult *>(ws.get());
        checkStatus("result aliasing workspace refused atomically with ERR_ALIAS",
                    nvGa107RunNormalBootSession(&input, &ioEn, &timing, &budget, ws.get(), &state, aliasedOut),
                    NV_GA107_BOOT_SESSION_ERR_ALIAS);
    }
    checkBool("unknown DMA resource enum conservatively treated as non-releasable",
              !nvGa107BootResourceReleasable(state.obligations, static_cast<NVGa107BootDmaResource>(99)));
    checkBool("session result struct stays compact while large buffers live in workspace",
              sizeof(NVGa107NormalBootSessionResult) < 1024u &&
              sizeof(NVGa107NormalBootWorkspace) > 256u * 1024u);
    checkBool("no callbacks after extended pre-MMIO refusal matrix",
              !sim.prefixReads && !sim.prefixWrites && !sim.compCalls && !state.enabledAttemptUsed);
}

static void testPrefixFaultStickyObligations()
{
    SessionFixture fix;
    if (!checkBool("prefix-fault fixture initialized", fix.ready)) return;
    auto ws = std::make_unique<NVGa107NormalBootWorkspace>();
    NVGa107NormalBootSessionState state = {};
    NVGa107NormalBootSessionResult res = {};
    FullGpuSim sim(fix);
    sim.failFwsecAfterFirstWrite = true;
    const auto input = fix.makeInput(false);
    const auto ioEn = sim.makeSessionIo(true);
    const auto timing = sim.makeTiming();
    const auto budget = SessionFixture::makeBudget();

    checkStatus("FWSEC read fault stops at PREFIX_EXECUTION without invoking completion",
                nvGa107RunNormalBootSession(&input, &ioEn, &timing, &budget, ws.get(), &state, &res),
                NV_GA107_BOOT_SESSION_ERR_PREFIX_EXECUTION);
    checkBool("prefix fault quarantined GSP, locked attempt, and skipped completion",
              res.stage == NV_GA107_BOOT_SESSION_STAGE_PREFIX_EXECUTION &&
              res.prefixStatus == NV_GSP_PREFIX_ERR_FWSEC && !sim.compCalls &&
              state.enabledAttemptUsed && state.obligations.quarantineGsp &&
              nvGa107BootProviderMustStayPinned(state.obligations));

    // A later dry call MUST NEVER clear sticky obligations.
    const auto ioDry = sim.makeSessionIo(false);
    checkStatus("later dry rehearsal succeeds without clearing prior quarantine",
                nvGa107RunNormalBootSession(&input, &ioDry, &timing, &budget, ws.get(), &state, &res),
                NV_GA107_BOOT_SESSION_DRY_REHEARSED);
    checkBool("sticky GSP quarantine survived later dry rehearsal",
              state.obligations.quarantineGsp && res.obligations.quarantineGsp);

    // Reusing the same state for an enabled call is refused with ERR_REUSED.
    const NVU32 writesBefore = sim.prefixWrites;
    checkStatus("reusing attempted session refused with ERR_REUSED",
                nvGa107RunNormalBootSession(&input, &ioEn, &timing, &budget, ws.get(), &state, &res),
                NV_GA107_BOOT_SESSION_ERR_REUSED);
    checkBool("ERR_REUSED issued zero new writes", sim.prefixWrites == writesBefore);

    // Fresh enabledAttemptUsed=false state carrying prior quarantine is refused with ERR_QUARANTINED.
    NVGa107NormalBootSessionState qState = {};
    qState.obligations.quarantineSec2 = true;
    checkStatus("prior engine quarantine blocks enabled run with ERR_QUARANTINED",
                nvGa107RunNormalBootSession(&input, &ioEn, &timing, &budget, ws.get(), &qState, &res),
                NV_GA107_BOOT_SESSION_ERR_QUARANTINED);
}

static void testCompletionFaultAccumulatesUnionObligations()
{
    SessionFixture fix;
    if (!checkBool("completion-fault fixture initialized", fix.ready)) return;
    auto ws = std::make_unique<NVGa107NormalBootWorkspace>();
    NVGa107NormalBootSessionState state = {};
    NVGa107NormalBootSessionResult res = {};
    FullGpuSim sim(fix);
    sim.rejectExtraPayload = true;
    const auto input = fix.makeInput(false);
    const auto ioEn = sim.makeSessionIo(true);
    const auto timing = sim.makeTiming();
    const auto budget = SessionFixture::makeBudget();

    checkStatus("completion payload rejection stops at COMPLETION_EXECUTION",
                nvGa107RunNormalBootSession(&input, &ioEn, &timing, &budget, ws.get(), &state, &res),
                NV_GA107_BOOT_SESSION_ERR_COMPLETION_EXECUTION);
    checkBool("obligations accumulate union of prefix retains + completion queue quarantine",
              res.prefixStatus == NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION &&
              res.completionStatus == NV_GSP_COMPLETION_ERR_PAYLOAD &&
              sim.extraValidateCalls == 1u && !res.rpcSessionReady &&
              state.obligations.retainWprReferencedBacking &&
              state.obligations.retainLibosList &&
              state.obligations.retainLibosReferencedBacking &&
              state.obligations.retainQueueBacking &&
              state.obligations.quarantineQueue &&
              !nvGa107BootResourceReleasable(state.obligations, NV_GA107_DMA_WPR_BACKING) &&
              !nvGa107BootResourceReleasable(state.obligations, NV_GA107_DMA_QUEUE_SHARED) &&
              nvGa107BootResourceReleasable(state.obligations, NV_GA107_DMA_FWSEC_IMAGE) &&
              nvGa107BootResourceReleasable(state.obligations, NV_GA107_DMA_BOOTER_IMAGE));
}

static void testFullEndToEndBootAndPostBootRpc()
{
    SessionFixture fix;
    if (!checkBool("end-to-end fixture initialized", fix.ready)) return;
    auto ws = std::make_unique<NVGa107NormalBootWorkspace>();
    NVGa107NormalBootSessionState state = {};
    NVGa107NormalBootSessionResult res = {};
    FullGpuSim sim(fix);

    // Queue a live post-GSP_INIT_DONE GET_GSP_STATIC_INFO reply right behind GSP_INIT_DONE!
    std::vector<unsigned char> staticInfoReply(1024u);
    for (std::size_t i = 0; i < staticInfoReply.size(); ++i)
        staticInfoReply[i] = static_cast<unsigned char>((i * 17u + 9u) & 0xffu);
    sim.rxQueue.push_back(buildWireRecord(NV_GSP_RPC610_FN_GET_GSP_STATIC_INFO, 0u, 1u, 0u, staticInfoReply));

    const auto input = fix.makeInput(false);
    const auto ioEn = sim.makeSessionIo(true);
    const auto timing = sim.makeTiming();
    const auto budget = SessionFixture::makeBudget();

    checkStatus("full end-to-end GA107 normal boot reaches OBSERVED_INIT_DONE",
                nvGa107RunNormalBootSession(&input, &ioEn, &timing, &budget, ws.get(), &state, &res),
                NV_GA107_BOOT_SESSION_OBSERVED_INIT_DONE);
    checkBool("canonical payload validator ran for both init RPCs and live RPC session handed off",
              res.stage == NV_GA107_BOOT_SESSION_STAGE_COMPLETE &&
              res.prefixStatus == NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION &&
              res.completionStatus == NV_GSP_COMPLETION_OBSERVED_INIT_DONE &&
              res.rpcHandoffStatus == NV_GSP_RPC610_OK &&
              sim.extraValidateCalls == 2u && res.rpcSessionReady &&
              res.rpcSession.active && !res.rpcSession.faulted &&
              res.rpcSession.txWritePtr == 2u && res.rpcSession.rxReadPtr == 1u &&
              res.rpcSession.rxHeaderOffset == 32u && res.rpcSession.d3Hot);
    checkBool("post-boot obligations retain live WPR/LibOS/queue backing while staging is releasable",
              nvGa107BootResourceReleasable(state.obligations, NV_GA107_DMA_FWSEC_IMAGE) &&
              nvGa107BootResourceReleasable(state.obligations, NV_GA107_DMA_BOOTER_IMAGE) &&
              nvGa107BootResourceReleasable(state.obligations, NV_GA107_DMA_WPR_METADATA) &&
              !nvGa107BootResourceReleasable(state.obligations, NV_GA107_DMA_WPR_BACKING) &&
              !nvGa107BootResourceReleasable(state.obligations, NV_GA107_DMA_LIBOS_LIST) &&
              !nvGa107BootResourceReleasable(state.obligations, NV_GA107_DMA_LIBOS_BACKING) &&
              !nvGa107BootResourceReleasable(state.obligations, NV_GA107_DMA_QUEUE_SHARED) &&
              !nvGa107BootResourceReleasable(state.obligations, NV_GA107_DMA_PAYLOAD_RESOURCES) &&
              nvGa107BootProviderMustStayPinned(state.obligations));

    // Immediately drive GET_GSP_STATIC_INFO over the handed-off 610 RPC session!
    NVGspRpc610Session rpc = res.rpcSession;
    const auto rpcIo = sim.makeRpcIo(true);
    const NVGspRpc610Budget rpcBudget = {100u, 8u, 32u, 2000u, 20000000ull};
    std::vector<unsigned char> reqScratch(1024u, 0xffu);
    std::vector<unsigned char> respBuf(1024u, 0u);
    NVGspRpc610CallResult rpcRes = {};
    const auto rpcStatus = nvGspRpc610GetStaticInfo(
        &rpc, &rpcIo, &timing, &rpcBudget,
        fix.shared.data(), static_cast<NVU32>(fix.shared.size()),
        ws->txScratch, sizeof(ws->txScratch),
        ws->rxScratch, sizeof(ws->rxScratch),
        reqScratch.data(), 1024u, respBuf.data(), 1024u, &rpcRes);
    checkBool("post-INIT_DONE GET_GSP_STATIC_INFO succeeded seamlessly on handed-off 610 session",
              rpcStatus == NV_GSP_RPC610_OK && rpcRes.responseCopiedBytes == 1024u &&
              respBuf == staticInfoReply && rpc.nextRpcSequence == 1u &&
              rpc.txWritePtr == 3u && rpc.rxReadPtr == 2u);
}

int main()
{
    testDryRehearsalAndPreMmioRefusals();
    testPrefixFaultStickyObligations();
    testCompletionFaultAccumulatesUnionObligations();
    testFullEndToEndBootAndPostBootRpc();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
