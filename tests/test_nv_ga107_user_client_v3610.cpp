// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107UserClientV3610.hpp (32-selector macOS
// IOUserClient ABI v3: selectors 0..31):
//   - Selector 24 (160 B extended audit summary), 25 (NV90F1 sparse VA reserve/release),
//     26 (NV0041 client-slot IOMMU map/unmap with zero VA leak), 27 (3-engine Metal 3 frame),
//     28 (0xC7B5 VRAM fill with slot bounds check), 29 (NV0041 page size/L2 flush/tag),
//     30 (PERF power/idle/aggressive P-state), 31 (RC status/clean/watchdog/recovery)
//   - Privilege gating (NV_GA107_UC_ERR_DISABLED), GC6 gating, reserved-zero enforcement!
#include "NVGa107UserClientV3610.hpp"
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

struct UcV3RmSim {
    NVGspQueuePlan layout = {};
    NVGa107GpuRuntime610 rt = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 rcErrors = 2u, wdFlags = NV_GA107_WD_FLAG_RUNNING | NV_GA107_WD_FLAG_INITIALIZED, rcRec = 1u;
    NVU32 storedTag = 0u, sparseOps = 0u;

    UcV3RmSim()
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
        nvGspRpc610InitFromCompletion(&layout, &comp, &rt.session);
        put32(shared.data() + layout.commandQueueOffset + 16u, rt.session.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, rt.session.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + rt.session.rxHeaderOffset, gspTxReadPtr);
        rt.core.hClient = 0xc1d00001u; rt.core.hDevice = 0xc1d00002u; rt.core.hSubdevice = 0xc1d00003u;
        rt.core.rootAllocated = rt.core.deviceAllocated = rt.core.subdeviceAllocated = true;
    }

    void processTx()
    {
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + rt.session.txEntryOffset + gspTxReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared.data() + firstOff + 24u);
            const NVU32 elems = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elems * 4096u, 0u);
            for (NVU32 e = 0u; e < elems; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % rt.session.txMessageCount;
                std::memcpy(linear.data() + e * 4096u,
                            shared.data() + layout.commandQueueOffset + rt.session.txEntryOffset + slot * 4096u, 4096u);
            }
            gspTxReadPtr = (gspTxReadPtr + elems) % rt.session.txMessageCount;
            put32(shared.data() + layout.statusQueueOffset + rt.session.rxHeaderOffset, gspTxReadPtr);

            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            std::vector<unsigned char> r(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            const NVU32 cmd = get32(r.data() + 8u);
            put32(r.data() + 12u, 0u);
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (cmd == NV90F1_CTRL_CMD_VASPACE_RESERVE_ENTRIES_610 || cmd == NV90F1_CTRL_CMD_VASPACE_RELEASE_ENTRIES_610) {
                ++sparseOps;
            } else if (cmd == NV0041_CTRL_CMD_MAP_MEMORY_FOR_GPU_ACCESS_610) {
                put64(p + 8u, 0x0000000280400000ull);
            } else if (cmd == NV0041_CTRL_CMD_GET_MEM_PAGE_SIZE_610) {
                put64(p + 0u, 65536ull);
            } else if (cmd == NV0041_CTRL_CMD_SET_TAG_610) {
                storedTag = get32(p);
            } else if (cmd == NV0041_CTRL_CMD_GET_TAG_610) {
                put32(p, storedTag);
            } else if (cmd == NV2080_CTRL_CMD_PERF_GET_POWERSTATE_610) {
                put32(p, NV_GA107_POWER_SOURCE_AC);
            } else if (cmd == NV2080_CTRL_CMD_PERF_GPU_IS_IDLE_610) {
                put32(p, 8u);
            } else if (cmd == NV2080_CTRL_CMD_RC_GET_ERROR_COUNT_610) {
                put32(p, rcErrors);
            } else if (cmd == NV2080_CTRL_CMD_RC_SET_CLEAN_ERROR_HISTORY_610) {
                rcErrors = 0u;
            } else if (cmd == NV2080_CTRL_CMD_RC_GET_WATCHDOG_INFO_610) {
                put32(p, wdFlags);
            } else if (cmd == NV2080_CTRL_CMD_RC_DISABLE_WATCHDOG_610) {
                wdFlags = NV_GA107_WD_FLAG_DISABLED | NV_GA107_WD_FLAG_INITIALIZED;
            } else if (cmd == NV2080_CTRL_CMD_RC_ENABLE_WATCHDOG_610) {
                wdFlags = NV_GA107_WD_FLAG_RUNNING | NV_GA107_WD_FLAG_INITIALIZED;
            } else if (cmd == NV2080_CTRL_CMD_GET_RC_RECOVERY_610) {
                put32(p, rcRec);
            } else if (cmd == NV2080_CTRL_CMD_SET_RC_RECOVERY_610) {
                rcRec = get32(p);
            }

            const auto raw = buildWire(fn, seq, rxNextTransport++, 0u, r);
            const NVU32 re = static_cast<NVU32>(raw.size()) / 4096u;
            for (NVU32 e = 0u; e < re; ++e) {
                const NVU32 slot = (rxProducer + e) % rt.session.rxMessageCount;
                std::memcpy(shared.data() + layout.statusQueueOffset + rt.session.rxEntryOffset + slot * 4096u,
                            raw.data() + e * 4096u, 4096u);
            }
            rxProducer = (rxProducer + re) % rt.session.rxMessageCount;
            put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        }
    }

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<UcV3RmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<UcV3RmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<UcV3RmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    auto sim = std::make_unique<UcV3RmSim>();
    auto rmWs = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto frameWs = std::make_unique<NVGa107UcV3FrameWorkspace610>();
    auto rmIo = sim->io(); auto rmTm = sim->timing(); auto rmBd = UcV3RmSim::budget();
    NVGa107Gc6State610 gc6 = {};

    NVGa107ExtendedAuditReport610 audit = {};
    audit.verdict = NV_GA107_EXT_VERDICT_READY_FULL_ACCEL;
    audit.completedStagesMask = 0xffu; audit.isLiveSilicon = true;
    audit.engines.hasGraphics = true; audit.engines.copyEngineCount = 4u;
    audit.floorplan.totalGpcCount = 2u; audit.floorplan.totalTpcCount = 10u; audit.floorplan.totalZcullCount = 10u;
    audit.classAudit.allRequiredGa107Present = true;
    audit.semLayout.sem64Supported = true; audit.semLayout.monitoredFenceSupported = true;
    audit.wprInfo.wpr2Active = true; audit.wprInfo.wpr2SizeBytes = 192ull * 1024ull * 1024ull;
    audit.staticBar1.enabled = true; audit.staticBar1.sizeBytes = 256ull * 1024ull * 1024ull;
    audit.watchdogInfo.running = true; audit.rcRecoveryEnabled = true;
    audit.gspHeap.currentUtilizationPct = 25u;
    std::memcpy(audit.gspFeatures.firmwareVersion, "610.57.04-GA107", 16u);
    std::memcpy(audit.oemBoard.marketingName, "RTX 3050 Mobile", 16u);
    audit.zcullInfo.widthAlignPixels = 16u; audit.zcullInfo.heightAlignPixels = 32u;
    audit.zcullInfo.pixelSquaresByAliquots = 1024u; audit.zcullInfo.aliquotTotal = 4096u;
    audit.zcullInfo.regionByteMultiplier = 32u; audit.zcullInfo.regionHeaderSize = 32u;
    audit.zcullInfo.subregionHeaderSize = 64u; audit.zcullInfo.valid = true;

    NVGa107UcV3ClientBindings610 bind = {};
    bind.hVaspace = 0xc1d00040u;
    bind.slots[0] = { true, false, 0xc1d09001u, 0x0001000000000000ull, 65536ull, 0ull };
    bind.samplerPoolVa49 = 0x0001800000001000ull; bind.headerPoolVa49 = 0x0001800000100000ull;
    bind.qmdGpuVa40 = 0x001200004100ull; bind.zcullStorageVa40 = 0x001500001000ull;
    bind.mvpConstBufVa40 = 0x001400002100ull; bind.mvpConstBufSizeBytes = 4096u;
    bind.renderRgbaVa49 = 0x0001000000000000ull; bind.scanoutBgraVa49 = 0x0001000010000000ull;
    bind.timelineSemVa49 = 0x0001b00000000010ull; bind.atomicCounterVa49 = 0x0001d00000000008ull;

    NVGa107UcV3DispatchContext610 ctx = {};
    ctx.v2.full.ext.base.rt = &sim->rt;
    ctx.v2.full.ext.base.rmIo = &rmIo;
    ctx.v2.full.ext.base.rmTiming = &rmTm;
    ctx.v2.full.ext.base.rmBudget = &rmBd;
    ctx.v2.full.ext.base.shared = sim->shared.data();
    ctx.v2.full.ext.base.sharedCapacity = static_cast<NVU32>(sim->shared.size());
    ctx.v2.full.ext.base.workspace = rmWs.get();
    ctx.v2.full.ext.base.callerMayWrite = true;
    ctx.v2.gc6State = &gc6;
    ctx.extendedAudit = &audit;
    ctx.bindings = &bind;
    ctx.frameWs = frameWs.get();

    // 1. Selector lookup covers all 32 selectors (0..31) & refuses >= 32!
    NVGa107UcSelectorSpec sp = {};
    bool all32 = true;
    for (NVU32 s = 0u; s < NV_GA107_UC_V3_SELECTOR_COUNT; ++s) {
        if (!nvGa107UcLookupV3Selector(s, &sp) || sp.selector != s) all32 = false;
    }
    checkBool("nvGa107UcLookupV3Selector covers all 32 selectors (0..31) & refuses 32",
              all32 && !nvGa107UcLookupV3Selector(32u, &sp));

    // 2. Selector 24 returns 160-byte ABI-locked extended audit summary!
    NVGa107UcExtendedAuditSummaryOut sum = {};
    checkBool("selector 24 returns 160 B extended audit summary with READY verdict & 610.57.04-GA107",
              nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, nullptr, 0u, &sum, sizeof(sum)) == NV_GA107_UC_OK &&
              sum.abiVersion == 3u && sum.verdict == 0u && sum.totalTpcCount == 10u &&
              sum.wpr2SizeMiB == 192u && sum.staticBar1SizeMiB == 256u &&
              (sum.capabilityFlags & NV_UC_EXT_CAP_ALL_GA107_CLASSES) != 0u &&
              std::strcmp(sum.gspFirmwareVersion, "610.57.04-GA107") == 0);

    // 3. Selector 25 reserves & releases 2 MiB sparse VA range cleanly!
    NVGa107UcVaspaceSparseOpIn spIn = { 1u, 0u, NV_GA107_VAS_PAGE_2M, 0x20000000ull, 0x203fffffull };
    const bool rsvOk = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_VASPACE_SPARSE_OP, &spIn, sizeof(spIn), nullptr, 0u) == NV_GA107_UC_OK;
    spIn.action = 0u;
    const bool relOk = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_VASPACE_SPARSE_OP, &spIn, sizeof(spIn), nullptr, 0u) == NV_GA107_UC_OK;
    checkBool("selector 25 reserves & releases 2 MiB sparse VA range cleanly", rsvOk && relOk && sim->sparseOps == 2u);

    // 4. Selector 25 rejects reserved0 != 0 or misaligned sparse VA!
    spIn.reserved0 = 1u;
    const bool spRes = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_VASPACE_SPARSE_OP, &spIn, sizeof(spIn), nullptr, 0u) == NV_GA107_UC_ERR_RESERVED;
    spIn.reserved0 = 0u; spIn.virtAddrLo = 0x20001000ull;
    const bool spMis = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_VASPACE_SPARSE_OP, &spIn, sizeof(spIn), nullptr, 0u) == NV_GA107_UC_ERR_ARGUMENT;
    checkBool("selector 25 refuses reserved0 != 0 & misaligned sparse VA", spRes && spMis);

    // 5. Selector 26 maps & unmaps client slot 0 into IOMMU without leaking raw address!
    NVGa107UcIommuSysmemOpIn ioIn = { 0u, 1u, 0u, 0u };
    NVGa107UcIommuSysmemOpOut ioOut = {};
    const bool mOk = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_IOMMU_SYSMEM_OP, &ioIn, sizeof(ioIn), &ioOut, sizeof(ioOut)) == NV_GA107_UC_OK &&
                     ioOut.mapped == 1u && ioOut.pageAligned == 1u && ioOut.activeMappingCount == 1u &&
                     bind.slots[0].iommuAddress == 0x0000000280400000ull;
    ioIn.action = 0u;
    const bool uOk = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_IOMMU_SYSMEM_OP, &ioIn, sizeof(ioIn), &ioOut, sizeof(ioOut)) == NV_GA107_UC_OK &&
                     ioOut.mapped == 0u && ioOut.activeMappingCount == 0u;
    checkBool("selector 26 maps & unmaps client slot 0 via NV0041 IOMMU with zero VA leak", mOk && uOk);

    // 6. Selector 26 rejects double-unmap or inactive allocation slot 5!
    const bool dblU = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_IOMMU_SYSMEM_OP, &ioIn, sizeof(ioIn), &ioOut, sizeof(ioOut)) == NV_GA107_UC_ERR_ARGUMENT;
    ioIn.allocationSlot = 5u; ioIn.action = 1u;
    const bool inact = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_IOMMU_SYSMEM_OP, &ioIn, sizeof(ioIn), &ioOut, sizeof(ioOut)) == NV_GA107_UC_ERR_ARGUMENT;
    checkBool("selector 26 refuses double-unmap & inactive slot 5", dblU && inact);

    // 7. Selector 27 encodes complete 169-dword 3-engine Metal 3 frame from kernel-side bindings!
    NVGa107UcMetal3FrameIn m3In = {};
    m3In.widthPixels = 1920u; m3In.heightPixels = 1080u; m3In.depthLayers = 1u;
    m3In.msaaMode = NV_C797_MSAA_2X2; m3In.mrtCompressionMask8 = 0x01u;
    m3In.instancedStreamIndex = 1u; m3In.instanceFrequencyDivisor = 1u;
    m3In.indexFmt = NV_C797_IDX_FMT_U16; m3In.indexCount = 36u; m3In.topology = 4u; m3In.instanceCount = 8u;
    m3In.frameFlags = NV_UC_M3_FLAG_VALID_MASK; m3In.clearPatternRgba = 0xff102030u;
    m3In.timelineValue64 = 77ull;
    NVGa107UcMetal3FrameOut m3Out = {};
    checkBool("selector 27 encodes full 169-dword Metal 3 frame (33 compute + 101 3D + 35 PRIME)",
              nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_ENCODE_METAL3_FRAME, &m3In, sizeof(m3In), &m3Out, sizeof(m3Out)) == NV_GA107_UC_OK &&
              m3Out.computeDwords == 33u && m3Out.renderDwords == 101u && m3Out.presentDwords == 35u &&
              m3Out.totalDwords == 169u && m3Out.zcullAliquots == 2040u && m3Out.timelineValue64 == 77ull);

    // 8. Selector 27 rejects unknown frameFlags bits or reserved != 0!
    m3In.frameFlags = 0x10u;
    const bool badMf = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_ENCODE_METAL3_FRAME, &m3In, sizeof(m3In), &m3Out, sizeof(m3Out)) == NV_GA107_UC_ERR_ARGUMENT;
    m3In.frameFlags = NV_UC_M3_FLAG_FORCE_OPAQUE_ALPHA; m3In.reserved1 = 1u;
    const bool badMr = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_ENCODE_METAL3_FRAME, &m3In, sizeof(m3In), &m3Out, sizeof(m3Out)) == NV_GA107_UC_ERR_RESERVED;
    m3In.reserved1 = 0u;
    checkBool("selector 27 refuses invalid frameFlags & reserved != 0", badMf && badMr);

    // 9. Selector 28 encodes 0xC7B5 constant VRAM fill within slot 0 bounds (65536 B)!
    NVGa107UcVramFillIn vfIn = { 0u, 1024u, 1u, 0x11223344u, 0x55667788u, 0u, 0u, 0u };
    NVGa107UcVramFillOut vfOut = {};
    checkBool("selector 28 encodes 64-bit C7B5 VRAM fill (8192 B <= 65536 B slot)",
              nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_BLIT_VRAM_FILL, &vfIn, sizeof(vfIn), &vfOut, sizeof(vfOut)) == NV_GA107_UC_OK &&
              vfOut.emittedDwords == NV_C7B5_CONST_FILL_DWORDS && vfOut.filledBytes == 8192ull);

    // 10. Selector 28 refuses fill exceeding kernel-tracked slot.sizeBytes!
    vfIn.elementCount = 8193u; // 8193 * 8 = 65544 > 65536!
    checkBool("selector 28 refuses VRAM fill exceeding slot.sizeBytes (65544 > 65536)",
              nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_BLIT_VRAM_FILL, &vfIn, sizeof(vfIn), &vfOut, sizeof(vfOut)) == NV_GA107_UC_ERR_ARGUMENT);

    // 11. Selector 29 queries page size (64 KiB), flushes L2, and sets+verifies owner tag on slot 0!
    NVGa107UcSurfaceMemCtrlIn smIn = { 0u, 0u, 0u, 0u, 0u, 0u };
    NVGa107UcSurfaceMemCtrlOut smOut = {};
    const bool psOk = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_SURFACE_MEM_CTRL, &smIn, sizeof(smIn), &smOut, sizeof(smOut)) == NV_GA107_UC_OK &&
                      smOut.pageSizeBytes == 65536ull;
    smIn.op = 1u; smIn.flushFlags = 3u;
    const bool flOk = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_SURFACE_MEM_CTRL, &smIn, sizeof(smIn), &smOut, sizeof(smOut)) == NV_GA107_UC_OK &&
                      smOut.l2Flushed == 1u;
    smIn.op = 2u; smIn.tagValue = 0x4d544c33u;
    const bool tgOk = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_SURFACE_MEM_CTRL, &smIn, sizeof(smIn), &smOut, sizeof(smOut)) == NV_GA107_UC_OK &&
                      smOut.tagValue == 0x4d544c33u;
    checkBool("selector 29 runs NV0041 page-size (64K), L2 flush & owner-tag verify cleanly", psOk && flOk && tgOk);

    // 12. Selector 30 queries power source (unprivileged OK) & rejects idle/P-state notify for unprivileged caller!
    ctx.v2.full.ext.base.callerMayWrite = false;
    NVGa107UcPerfIdleIn pfIn = { 0u, 0u, 0u, 0u, 0ull, 0ull };
    NVGa107UcPerfIdleOut pfOut = {};
    const bool qPsOk = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_PERF_IDLE_CONTROL, &pfIn, sizeof(pfIn), &pfOut, sizeof(pfOut)) == NV_GA107_UC_OK &&
                       pfOut.powerSource == NV_GA107_POWER_SOURCE_AC;
    pfIn.op = 1u; pfIn.gpuIsIdle = 1u;
    const bool denyIdle = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_PERF_IDLE_CONTROL, &pfIn, sizeof(pfIn), &pfOut, sizeof(pfOut)) == NV_GA107_UC_ERR_DISABLED;
    checkBool("selector 30 permits unprivileged power-source query & denies unprivileged idle notify", qPsOk && denyIdle);

    // 13. Selector 30 succeeds on privileged GPU_IS_IDLE & AGGRESSIVE_PSTATE_NOTIFY!
    ctx.v2.full.ext.base.callerMayWrite = true;
    const bool idleOk = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_PERF_IDLE_CONTROL, &pfIn, sizeof(pfIn), &pfOut, sizeof(pfOut)) == NV_GA107_UC_OK &&
                        pfOut.prevPstate == 8u && pfOut.applied == 1u;
    pfIn.op = 2u; pfIn.gpuIsIdle = 1u; pfIn.restoreToMax = 0u; pfIn.idleTimeUs = 50000ull;
    const bool aggOk = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_PERF_IDLE_CONTROL, &pfIn, sizeof(pfIn), &pfOut, sizeof(pfOut)) == NV_GA107_UC_OK &&
                       pfOut.applied == 1u;
    checkBool("selector 30 executes privileged GPU_IS_IDLE & AGGRESSIVE_PSTATE_NOTIFY cleanly", idleOk && aggOk);

    // 14. Selector 31 allows unprivileged query (op=0) & denies unprivileged RC clean/watchdog (op>=1)!
    ctx.v2.full.ext.base.callerMayWrite = false;
    NVGa107UcAdminRcWatchdogIn rcIn = { 0u, 0u, 0u, 0u };
    NVGa107UcAdminRcWatchdogOut rcOut = {};
    const bool rcQ = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_ADMIN_RC_WATCHDOG, &rcIn, sizeof(rcIn), &rcOut, sizeof(rcOut)) == NV_GA107_UC_OK &&
                     rcOut.rcErrorCount == 2u && rcOut.rcRecoveryEnabled == 1u;
    rcIn.op = 1u;
    const bool rcDeny = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_ADMIN_RC_WATCHDOG, &rcIn, sizeof(rcIn), &rcOut, sizeof(rcOut)) == NV_GA107_UC_ERR_DISABLED;
    checkBool("selector 31 permits unprivileged RC status query & denies unprivileged clean", rcQ && rcDeny);

    // 15. Selector 31 privileged clean -> error count 0, disable watchdog -> DISABLED, toggle recovery!
    ctx.v2.full.ext.base.callerMayWrite = true;
    const bool cOk = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_ADMIN_RC_WATCHDOG, &rcIn, sizeof(rcIn), &rcOut, sizeof(rcOut)) == NV_GA107_UC_OK && rcOut.rcErrorCount == 0u;
    rcIn.op = 2u; // WD_DISABLE
    const bool wdOk = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_ADMIN_RC_WATCHDOG, &rcIn, sizeof(rcIn), &rcOut, sizeof(rcOut)) == NV_GA107_UC_OK && (rcOut.watchdogFlags & NV_GA107_WD_FLAG_DISABLED) != 0u;
    rcIn.op = 6u; rcIn.param0 = 0u;
    const bool recOk = nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_ADMIN_RC_WATCHDOG, &rcIn, sizeof(rcIn), &rcOut, sizeof(rcOut)) == NV_GA107_UC_OK && rcOut.rcRecoveryEnabled == 0u;
    checkBool("selector 31 executes privileged RC clean, watchdog disable & recovery toggle", cOk && wdOk && recOk);

    // 16. GC6 deep sleep blocks hardware selectors (25..31) while still permitting cached selector 24!
    gc6.inGc6 = true;
    spIn.action = 1u; spIn.virtAddrLo = 0x20000000ull;
    vfIn.elementCount = 16u;
    checkBool("inGc6==true permits cached selector 24 & blocks hardware selectors 25/27/28/31",
              nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, nullptr, 0u, &sum, sizeof(sum)) == NV_GA107_UC_OK &&
              nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_VASPACE_SPARSE_OP, &spIn, sizeof(spIn), nullptr, 0u) == NV_GA107_UC_ERR_RUNTIME &&
              nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_ENCODE_METAL3_FRAME, &m3In, sizeof(m3In), &m3Out, sizeof(m3Out)) == NV_GA107_UC_ERR_RUNTIME &&
              nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_BLIT_VRAM_FILL, &vfIn, sizeof(vfIn), &vfOut, sizeof(vfOut)) == NV_GA107_UC_ERR_RUNTIME &&
              nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_ADMIN_RC_WATCHDOG, &rcIn, sizeof(rcIn), &rcOut, sizeof(rcOut)) == NV_GA107_UC_ERR_RUNTIME);
    gc6.inGc6 = false;

    // 17. Selectors < 24 forward cleanly to v2 dispatcher (e.g. wrong size on selector 18 returns ERR_SIZE)!
    checkBool("selectors < 24 forward cleanly to nvGa107UcDispatchV2Call610",
              nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR, nullptr, 0u, &sum, 16u) == NV_GA107_UC_ERR_SIZE);

    // 18. Unknown selector (>=32) returns ERR_SELECTOR; wrong struct size returns ERR_SIZE!
    checkBool("selector >= 32 returns ERR_SELECTOR & mismatched struct size returns ERR_SIZE",
              nvGa107UcDispatchV3Call610(&ctx, 32u, nullptr, 0u, nullptr, 0u) == NV_GA107_UC_ERR_SELECTOR &&
              nvGa107UcDispatchV3Call610(&ctx, NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, nullptr, 0u, &sum, 12u) == NV_GA107_UC_ERR_SIZE);

    // 19. Null context refused cleanly!
    checkBool("null v3 context refused with ERR_ARGUMENT",
              nvGa107UcDispatchV3Call610(nullptr, NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, nullptr, 0u, &sum, sizeof(sum)) == NV_GA107_UC_ERR_ARGUMENT);

    // 20. ABI-locked fixed struct sizes pinned!
    checkBool("all 11 v3 ABI struct sizes locked accurately",
              sizeof(NVGa107UcExtendedAuditSummaryOut) == 160u &&
              sizeof(NVGa107UcVaspaceSparseOpIn) == 32u &&
              sizeof(NVGa107UcIommuSysmemOpIn) == 16u &&
              sizeof(NVGa107UcIommuSysmemOpOut) == 16u &&
              sizeof(NVGa107UcMetal3FrameIn) == 144u &&
              sizeof(NVGa107UcMetal3FrameOut) == 32u &&
              sizeof(NVGa107UcVramFillIn) == 32u &&
              sizeof(NVGa107UcVramFillOut) == 16u &&
              sizeof(NVGa107UcSurfaceMemCtrlIn) == 24u &&
              sizeof(NVGa107UcPerfIdleIn) == 32u &&
              sizeof(NVGa107UcAdminRcWatchdogIn) == 16u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
