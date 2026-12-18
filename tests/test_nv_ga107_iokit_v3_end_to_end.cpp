// SPDX-License-Identifier: MIT
// Host-mock vertical end-to-end verification of the complete 32-selector
// Apple IOKit ABI v3 stack:
//   NV3050MetalDevice + NVGa107Client (tools/nv3050-metal-bridge.hpp, nv3050-client.hpp)
//     -> IOExternalMethodArguments -> NVGa107UserClientSession::externalMethod (bindProviderV3)
//     -> NVGa107UserClientBridge::handleV3Method (IOLock + clientHasPrivilege + orchestrator)
//     -> NVGa107BootOrchestrator610 + NVGa107ServiceShell::publishExtendedAuditSummary!
#ifdef _MSC_VER
#define __attribute__(x)
#endif
#include "NVGa107ServiceShell.hpp"
#include "nv3050-metal-bridge.hpp"

#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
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

struct _IOLock { int depth; };
struct NVShimTask { int dummy; };
static NVShimTask gKernelTaskObj = {1};
task_t kernel_task = &gKernelTaskObj;

static int gLiveLocks = 0, gLockOps = 0, gUnlockOps = 0, gPciRetains = 0, gPciReleases = 0;
static bool gAdminPrivilege = false;

extern "C" {
IOLock *IOLockAlloc(void) { ++gLiveLocks; return new _IOLock{0}; }
void IOLockFree(IOLock *l) { if (l) { --gLiveLocks; delete l; } }
void IOLockLock(IOLock *l) { if (l) { ++l->depth; ++gLockOps; } }
void IOLockUnlock(IOLock *l) { if (l) { --l->depth; ++gUnlockOps; } }
}

const char *IORegistryEntry::getName() const { return "MockGA107V3"; }
bool IORegistryEntry::setProperty(const char *, OSObject *) { return true; }
bool IORegistryEntry::setProperty(const char *, const char *) { return true; }
bool IORegistryEntry::setProperty(const char *, bool) { return true; }
bool IORegistryEntry::setProperty(const char *, unsigned long long, unsigned int) { return true; }
bool IORegistryEntry::setProperty(const char *, void *, unsigned int) { return true; }
OSObject *IORegistryEntry::getProperty(const char *) const { return nullptr; }
OSObject *IORegistryEntry::copyProperty(const char *) const { return nullptr; }
void IORegistryEntry::removeProperty(const char *) {}
bool IOService::init(OSDictionary *) { return true; }
void IOService::free() {}
IOService *IOService::probe(IOService *, SInt32 *) { return this; }
bool IOService::start(IOService *) { return true; }
void IOService::stop(IOService *) {}
void IOService::registerService(IOOptionBits) {}
bool IOService::attach(IOService *) { return true; }
void IOService::detach(IOService *) {}
IOReturn IOService::newUserClient(task_t, void *, UInt32, OSDictionary *, IOUserClient **) { return kIOReturnUnsupported; }
bool IOService::terminate(IOOptionBits) { return true; }
IOService *IOService::getProvider() const { return nullptr; }
IOReturn IOService::getInterruptType(int, int *) { return kIOReturnUnsupported; }
void IOService::PMinit() {}
void IOService::PMstop() {}
void IOService::joinPMtree(IOService *) {}
IOReturn IOService::registerPowerDriver(IOService *, IOPMPowerState *, unsigned long) { return kIOReturnSuccess; }
IOReturn IOService::setPowerState(unsigned long, IOService *) { return kIOReturnSuccess; }
bool IOService::open(IOService *, IOOptionBits, void *) { return true; }
void IOService::close(IOService *, IOOptionBits) {}
IOMemoryMap *IOMemoryDescriptor::map(IOOptionBits) { return nullptr; }
IOVirtualAddress IOMemoryMap::getVirtualAddress() { return 0; }
IOByteCount IOMemoryMap::getLength() { return 0; }
IOPhysicalAddress IOMemoryMap::getPhysicalAddress() { return 0; }
IOByteCount IOMemoryDescriptor::getLength() const { return 0; }
IOByteCount IOMemoryDescriptor::readBytes(IOByteCount, void *, IOByteCount) { return 0; }
IOByteCount IOMemoryDescriptor::writeBytes(IOByteCount, const void *, IOByteCount) { return 0; }
IOReturn IOMemoryDescriptor::prepare(IODirection) { return kIOReturnSuccess; }
IOReturn IOMemoryDescriptor::complete(IODirection) { return kIOReturnSuccess; }
addr64_t IOMemoryDescriptor::getPhysicalSegment(IOByteCount, IOByteCount *, IOOptionBits) { return 0; }
void *IOBufferMemoryDescriptor::getBytesNoCopy() { return nullptr; }
vm_size_t IOBufferMemoryDescriptor::getCapacity() const { return 0; }
IOReturn IOBufferMemoryDescriptor::prepare(IODirection) { return kIOReturnSuccess; }
IOReturn IOBufferMemoryDescriptor::complete(IODirection) { return kIOReturnSuccess; }
IOBufferMemoryDescriptor *IOBufferMemoryDescriptor::inTaskWithOptions(task_t, IOOptionBits, vm_size_t, vm_offset_t) { return nullptr; }
IOMapper *IOMapper::copyMapperForDevice(IOService *) { return nullptr; }
bool IODMACommand::OutputHost64(IODMACommand *, Segment64, void *, UInt32) { return true; }
IODMACommand *IODMACommand::withSpecification(SegmentFunction, UInt8, UInt64, MappingOptions, UInt64, UInt32, IOMapper *, void *) { return nullptr; }
IOReturn IODMACommand::setMemoryDescriptor(const IOMemoryDescriptor *, bool) { return kIOReturnUnsupported; }
IOReturn IODMACommand::clearMemoryDescriptor(bool) { return kIOReturnUnsupported; }
IOReturn IODMACommand::gen64IOVMSegments(UInt64 *, Segment64 *, UInt32 *) { return kIOReturnUnsupported; }
IOReturn IODMACommand::synchronize(IOOptionBits) { return kIOReturnUnsupported; }
IOPhysicalAddress IODeviceMemory::getPhysicalAddress() { return 0; }
IOReturn IOUserClient::clientHasPrivilege(void *, const char *) { return gAdminPrivilege ? kIOReturnSuccess : kIOReturnNotPermitted; }
UInt8 IOPCIDevice::configRead8(UInt8) { return 0; }
UInt16 IOPCIDevice::configRead16(UInt8) { return 0; }
UInt32 IOPCIDevice::configRead32(UInt8) { return 0; }
void IOPCIDevice::configWrite8(UInt8, UInt8) {}
void IOPCIDevice::configWrite16(UInt8, UInt16) {}
void IOPCIDevice::configWrite32(UInt8, UInt32) {}
bool IOPCIDevice::setMemoryEnable(bool) { return true; }
bool IOPCIDevice::setBusMasterEnable(bool) { return true; }
bool IOPCIDevice::setIOEnable(bool, bool) { return true; }
IOReturn IOPCIDevice::enablePCIPowerManagement(IOOptionBits) { return kIOReturnSuccess; }
IODeviceMemory *IOPCIDevice::getDeviceMemoryWithIndex(unsigned int) { return nullptr; }
IODeviceMemory *IOPCIDevice::getDeviceMemoryWithRegister(UInt8) { return nullptr; }
UInt32 IOPCIDevice::findPCICapability(UInt8, UInt8 *) { return 0; }
UInt8 IOPCIDevice::getBusNumber() { return 1u; }
UInt8 IOPCIDevice::getDeviceNumber() { return 0u; }
UInt8 IOPCIDevice::getFunctionNumber() { return 0u; }

struct MockPciDevice : public IOPCIDevice {
    void retain() const override { ++gPciRetains; }
    void release() const override { ++gPciReleases; }
};

struct RecordingService : public IOService {
    std::vector<std::string> keys;
    std::string gspFw;
    unsigned long long verdictVal = 99ull, wpr2MiB = 0ull;
    bool setProperty(const char *k, const char *v) override
    {
        keys.emplace_back(k);
        if (std::strcmp(k, "NVExtGspFirmwareVersion") == 0) gspFw = v;
        return true;
    }
    bool setProperty(const char *k, bool) override { keys.emplace_back(k); return true; }
    bool setProperty(const char *k, unsigned long long v, unsigned int) override
    {
        keys.emplace_back(k);
        if (std::strcmp(k, "NVExtAuditVerdict") == 0) verdictVal = v;
        if (std::strcmp(k, "NVExtWpr2SizeMiB") == 0) wpr2MiB = v;
        return true;
    }
};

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

struct V3E2ERmSim {
    NVGspQueuePlan layout = {};
    NVGa107GpuRuntime610 rt = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;
    NVU32 storedTag = 0u, rcErr = 1u, wdFlags = NV_GA107_WD_FLAG_RUNNING | NV_GA107_WD_FLAG_INITIALIZED;

    V3E2ERmSim()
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

            if (cmd == NV2080_CTRL_CMD_GPU_GET_SIMULATION_INFO_610) put32(p, 0u);
            else if (cmd == NV2080_CTRL_CMD_GPU_GET_ENGINES_V2_610) { put32(p, 2u); put32(p + 4u, 1u); put32(p + 8u, 9u); }
            else if (cmd == NV2080_CTRL_CMD_GPU_GET_FERMI_GPC_INFO_610) put32(p, 3u);
            else if (cmd == NV2080_CTRL_CMD_GPU_GET_FERMI_TPC_INFO_610 || cmd == NV2080_CTRL_CMD_GPU_GET_FERMI_ZCULL_INFO_610) put32(p + 4u, 0x1fu);
            else if (cmd == NV0080_CTRL_CMD_GPU_GET_CLASSLIST_V2_610) {
                const NVU32 cls[8] = { 0xc797u, 0xc7c0u, 0xc7b5u, 0x902du, 0xc56fu, 0xa06cu, 0x90f1u, 0xc561u };
                put32(p, 8u); for (NVU32 i = 0u; i < 8u; ++i) put32(p + 4u + i * 4u, cls[i]);
            }
            else if (cmd == NV0080_CTRL_CMD_GPU_GET_NUM_SUBDEVICES_610) put32(p, 1u);
            else if (cmd == NV0080_CTRL_CMD_FIFO_GET_CAPS_V2_610) { p[0u] = 3u; p[1u] = 5u; }
            else if (cmd == NV0080_CTRL_CMD_FIFO_GET_ENGINE_CTX_PROPS_610) { put32(p + 4u, 256u); put32(p + 8u, 65536u); }
            else if (cmd == NV0080_CTRL_CMD_FIFO_GET_LATENCY_BUF_SIZE_610) { put32(p + 4u, 64u); put32(p + 8u, 256u); }
            else if (cmd == NV2080_CTRL_CMD_GSP_GET_FEATURES_610) { put32(p, 1u); p[4u] = 1u; p[5u] = 1u; std::memcpy(p + 6u, "610.57.04-GA107", 15u); }
            else if (cmd == NV2080_CTRL_CMD_GSP_GET_RM_HEAP_STATS_610) {
                const NVGspWprU64 m = 64ull << 20, a = 16ull << 20;
                put64(p + 8u, m); put64(p + 16u, m - a); put64(p + 24u, a); put64(p + 32u, a);
                put64(p + 56u, a); put64(p + 64u, a);
            }
            else if (cmd == NV2080_CTRL_CMD_GR_GET_ZCULL_INFO_610) {
                put32(p + 0u, 16u); put32(p + 4u, 32u); put32(p + 8u, 1024u); put32(p + 12u, 4096u);
                put32(p + 16u, 32u); put32(p + 20u, 32u); put32(p + 24u, 64u); put32(p + 28u, 62u);
            }
            else if (cmd == NV2080_CTRL_CMD_PERF_GET_POWERSTATE_610) put32(p, 0u);
            else if (cmd == NV2080_CTRL_CMD_PERF_GPU_IS_IDLE_610) put32(p, 8u);
            else if (cmd == NV2080_CTRL_CMD_FB_GET_SEM_SURFACE_LAYOUT_610) { put64(p + 0u, 16ull); put64(p + 8u, 32ull); put64(p + 16u, 64ull); put32(p + 24u, 3u); }
            else if (cmd == NV2080_CTRL_CMD_FB_GET_STATIC_BAR1_INFO_610) { p[0u] = 1u; p[1u] = 1u; put64(p + 16u, 256ull << 20); }
            else if (cmd == NV2080_CTRL_CMD_FB_GET_WPR_REGION_INFO_610) { put64(p + 16u, 0xf0000000ull); put64(p + 24u, 0xfc000000ull); put64(p + 32u, 0xf0000000ull); }
            else if (cmd == NV2080_CTRL_CMD_RC_GET_ERROR_COUNT_610) put32(p, rcErr);
            else if (cmd == NV2080_CTRL_CMD_RC_SET_CLEAN_ERROR_HISTORY_610) rcErr = 0u;
            else if (cmd == NV2080_CTRL_CMD_RC_GET_WATCHDOG_INFO_610) put32(p, wdFlags);
            else if (cmd == NV2080_CTRL_CMD_GET_RC_RECOVERY_610) put32(p, 1u);
            else if (cmd == NV0041_CTRL_CMD_MAP_MEMORY_FOR_GPU_ACCESS_610) put64(p + 8u, 0x280400000ull);
            else if (cmd == NV0041_CTRL_CMD_GET_MEM_PAGE_SIZE_610) put64(p, 65536ull);
            else if (cmd == NV0041_CTRL_CMD_SET_TAG_610) storedTag = get32(p);
            else if (cmd == NV0041_CTRL_CMD_GET_TAG_610) put32(p, storedTag);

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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<V3E2ERmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<V3E2ERmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<V3E2ERmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

static NVGa107UcStatus ioReturnToUcStatus(IOReturn kr)
{
    if (kr == kIOReturnSuccess) return NV_GA107_UC_OK;
    if (kr == kIOReturnUnsupported) return NV_GA107_UC_ERR_SELECTOR;
    if (kr == kIOReturnBadArgument) return NV_GA107_UC_ERR_ARGUMENT;
    if (kr == kIOReturnNotPermitted) return NV_GA107_UC_ERR_DISABLED;
    return NV_GA107_UC_ERR_RUNTIME;
}

static NVGa107UcStatus sessionTransportCall(
    void *ctx, NVU32 selector,
    const void *inBuf, NVU32 inBytes,
    void *outBuf, NVU32 outBytes)
{
    auto *sess = static_cast<NVGa107UserClientSession *>(ctx);
    IOExternalMethodArguments args = {};
    args.structureInput = inBuf;
    args.structureInputSize = inBytes;
    args.structureOutput = outBuf;
    args.structureOutputSize = outBytes;
    return ioReturnToUcStatus(sess->externalMethod(selector, &args));
}

int main()
{
    auto sim = std::make_unique<V3E2ERmSim>();
    auto probeWs = std::make_unique<NVGa107ExtendedProbeWorkspace610>();
    auto bridgeWs = std::make_unique<NVGa107UcBridgeWorkspace>();
    auto frameWs = std::make_unique<NVGa107UcV3FrameWorkspace610>();
    auto vram = std::make_unique<NVGa107VramAllocator610>();
    NVGspStaticInfo610 si = {};
    si.fbLength = 0x100000000ull; si.numFbRegions = 1u;
    si.fbRegions[0] = {0x00100000ull, 0xefffffffull, 100u, 1u, true, true, false};
    nvGa107VramInitFromStaticInfo610(vram.get(), &si);
    auto ctxMgr = std::make_unique<NVGa107ContextManager610>();
    nvGa107CtxMgrInit610(ctxMgr.get(), vram.get(), 256ull << 20);

    auto orch = std::make_unique<NVGa107BootOrchestrator610>();
    nvGa107OrchestratorInit610(orch.get(), ctxMgr.get());

    auto rmIo = sim->io(); auto rmTm = sim->timing(); auto rmBd = V3E2ERmSim::budget();
    const NVU32 cap = static_cast<NVU32>(sim->shared.size());
    NVGa107IntrVectorTable610 vecs = {};
    nvGa107IntrVectorTableInit610(&vecs);
    vecs.cpuDoorbellVector = 156u; vecs.gr0NotifVector = 128u;
    vecs.staticVectorsValid = vecs.engineVectorsValid = true;
    const NVGa107ExtendedAuditOptions610 aOpts = {0u, true, false};

    // 1. Orchestrator bring-up succeeds (DEGRADED_RC_ERRORS_PENDING because rcErr==1 initially)!
    sim->rcErr = 0u;
    checkBool("orchestrator bring-up enters LIVE_FULL_METAL3",
              nvGa107OrchestratorBringUp610(orch.get(), &sim->rt.session, &sim->rt.core, &aOpts, &vecs, 0x177000a1u,
                                            &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, probeWs.get()) == NV_ORCH_OK &&
              orch->state == NV_ORCH_STATE_LIVE_FULL_METAL3);

    // 2. NVGa107ServiceCore::publishExtendedAuditSummary publishes all 10 IORegistry telemetry keys!
    RecordingService mockSvc;
    NVU32 pubCnt = 0u;
    checkBool("NVGa107ServiceCore::publishExtendedAuditSummary publishes all 10 extended IORegistry keys",
              NVGa107ServiceCore::publishExtendedAuditSummary(&mockSvc, &orch->auditReport, &pubCnt) &&
              pubCnt == 10u && mockSvc.keys.size() == 10u &&
              mockSvc.gspFw == "610.57.04-GA107" && mockSvc.verdictVal == 0ull && mockSvc.wpr2MiB == 192ull);

    // 3. Open admin Apple IOUserClient session & bindProviderV3 with live orchestrator!
    MockPciDevice mockPci;
    NVGa107DeviceDescriptor610 devDesc = {};
    devDesc.abiVersion = NV_GA107_DEVICE_EXPORT_ABI_VERSION;
    devDesc.totalUsableVramBytes = 3840ull << 20; devDesc.sm86Count = 20u; devDesc.tpcCount = 10u;
    sim->rt.initialized = true; sim->rt.coreReady = true;

    NVGa107UcV3ClientBindings610 bind = {};
    bind.hVaspace = 0xc1d00040u;
    bind.slots[0] = { true, false, 0xc1d09001u, 0x0001000000000000ull, 65536ull, 0ull };
    bind.samplerPoolVa49 = 0x0001800000001000ull; bind.headerPoolVa49 = 0x0001800000100000ull;
    bind.qmdGpuVa40 = 0x001200004100ull; bind.zcullStorageVa40 = 0x001500001000ull;
    bind.mvpConstBufVa40 = 0x001400002100ull; bind.mvpConstBufSizeBytes = 4096u;
    bind.renderRgbaVa49 = 0x0001000000000000ull; bind.scanoutBgraVa49 = 0x0001000010000000ull;
    bind.timelineSemVa49 = 0x0001b00000000010ull; bind.atomicCounterVa49 = 0x0001d00000000008ull;

    NVGa107UcV3DispatchContext610 v3Ctx = {};
    v3Ctx.v2.full.ext.base.rt = &sim->rt;
    v3Ctx.v2.full.ext.base.rmIo = &rmIo; v3Ctx.v2.full.ext.base.rmTiming = &rmTm; v3Ctx.v2.full.ext.base.rmBudget = &rmBd;
    v3Ctx.v2.full.ext.base.shared = sim->shared.data(); v3Ctx.v2.full.ext.base.sharedCapacity = cap;
    v3Ctx.v2.full.ext.base.workspace = &probeWs->rmWs; v3Ctx.v2.full.ext.base.callerMayWrite = true;
    v3Ctx.v2.deviceDesc = &devDesc;
    v3Ctx.bindings = &bind; v3Ctx.frameWs = frameWs.get();

    gAdminPrivilege = true;
    NVGa107UserClientSession adminSess;
    checkBool("admin NVGa107UserClientSession initWithTask + bindProviderV3 succeeds",
              adminSess.initWithTask(kernel_task, &gKernelTaskObj, 0u) &&
              adminSess.bindProviderV3(&mockPci, &v3Ctx, bridgeWs.get(), orch.get()) &&
              adminSess.isBound() && adminSess.callerMayWrite());

    NVGa107ClientTransport adminTx = { sessionTransportCall, &adminSess };
    NVGa107Client client(adminTx);
    unsigned char ticBuf[128] = {}, tscBuf[128] = {};
    NV3050MetalDevice metalDev;
    const bool devInitOk = metalDev.initialize(client, 0u, ticBuf, 4u, 1u, tscBuf, 4u, 2u, 3u) &&
                           metalDev.hasDeviceDescriptor() && metalDev.hasMetalLimits();

    // 4. Userspace NV3050MetalDevice initializes across v1(0)+v2(18,19) & queries v3(24) extended audit!
    NVGa107UcExtendedAuditSummaryOut sum = {};
    checkBool("NV3050MetalDevice initializes (sel 0,18,19) & queryExtendedAudit (sel 24) returns READY",
              devInitOk && metalDev.queryExtendedAudit(&sum) == NV_GA107_UC_OK &&
              sum.abiVersion == 3u && sum.verdict == 0u && sum.wpr2SizeMiB == 192u &&
              std::strcmp(sum.gspFirmwareVersion, "610.57.04-GA107") == 0);

    // 5. Metal 3 sparse VA reserve + release round-trip through NV3050MetalDevice!
    checkBool("NV3050MetalDevice sparse VA reserve & release (2 MiB) succeed through IOUserClient",
              metalDev.reserveSparseVaRange(NV_GA107_VAS_PAGE_2M, 0x20000000ull, 0x203fffffull) == NV_GA107_UC_OK &&
              metalDev.releaseSparseVaRange(NV_GA107_VAS_PAGE_2M, 0x20000000ull, 0x203fffffull) == NV_GA107_UC_OK);

    // 6. Metal 3 IOMMU map & unmap on client slot 0 succeed through IOUserClient!
    NVGa107UcIommuSysmemOpOut iomOut = {};
    checkBool("NV3050MetalDevice IOMMU map & unmap on slot 0 succeed cleanly",
              metalDev.mapSysmemIommu(0u, &iomOut) == NV_GA107_UC_OK && iomOut.mapped == 1u && iomOut.pageAligned == 1u &&
              metalDev.unmapSysmemIommu(0u, &iomOut) == NV_GA107_UC_OK && iomOut.mapped == 0u);

    // 7. Full 169-dword Metal 3 multi-engine frame encoded through NV3050MetalDevice!
    NVGa107UcMetal3FrameIn m3In = {};
    m3In.widthPixels = 1920u; m3In.heightPixels = 1080u; m3In.depthLayers = 1u;
    m3In.msaaMode = NV_C797_MSAA_2X2; m3In.mrtCompressionMask8 = 0x01u;
    m3In.instancedStreamIndex = 1u; m3In.instanceFrequencyDivisor = 1u;
    m3In.indexFmt = NV_C797_IDX_FMT_U16; m3In.indexCount = 36u; m3In.topology = 4u; m3In.instanceCount = 8u;
    m3In.frameFlags = NV_UC_M3_FLAG_VALID_MASK; m3In.timelineValue64 = 99ull;
    NVGa107UcMetal3FrameOut m3Out = {};
    checkBool("NV3050MetalDevice::encodeMetal3Frame emits 169 total dwords (33+101+35)",
              metalDev.encodeMetal3Frame(m3In, &m3Out) == NV_GA107_UC_OK &&
              m3Out.computeDwords == 33u && m3Out.renderDwords == 101u && m3Out.presentDwords == 35u &&
              m3Out.totalDwords == 169u && m3Out.timelineValue64 == 99ull);

    // 8. Hardware 0xC7B5 constant VRAM fill via NV3050MetalDevice succeeds & enforces slot bounds!
    NVGa107UcVramFillOut vfOut = {};
    checkBool("NV3050MetalDevice::fillVramBuffer succeeds within 64KiB slot & refuses overflow",
              metalDev.fillVramBuffer(0u, 512u, true, 0x11u, 0x22u, &vfOut) == NV_GA107_UC_OK &&
              vfOut.emittedDwords == NV_C7B5_CONST_FILL_DWORDS && vfOut.filledBytes == 4096ull &&
              metalDev.fillVramBuffer(0u, 9000u, true, 0u, 0u, &vfOut) == NV_GA107_UC_ERR_ARGUMENT);

    // 9. Surface L2 flush & owner tag round-trip via NV3050MetalDevice!
    NVGa107UcSurfaceMemCtrlOut smOut = {};
    checkBool("NV3050MetalDevice flushSurfaceL2 & tagSurface (0x4d544c33) succeed",
              metalDev.flushSurfaceL2(0u, &smOut) == NV_GA107_UC_OK && smOut.l2Flushed == 1u &&
              metalDev.tagSurface(0u, 0x4d544c33u, &smOut) == NV_GA107_UC_OK && smOut.tagValue == 0x4d544c33u);

    // 10. NVGa107Client admin PERF idle & RC clean succeed on admin session!
    sim->rcErr = 3u;
    const NVGa107UcPerfIdleIn piIn = {1u, 0u, 0u, 0u, 0ull, 0ull};
    NVGa107UcPerfIdleOut piOut = {};
    const NVGa107UcAdminRcWatchdogIn rcClean = {1u, 0u, 0u, 0u};
    NVGa107UcAdminRcWatchdogOut rcOut = {};
    checkBool("admin NVGa107Client executes PERF idle notify & RC error history clean",
              client.perfIdleControl(piIn, &piOut) == NV_GA107_UC_OK && piOut.applied == 1u &&
              client.adminRcWatchdog(rcClean, &rcOut) == NV_GA107_UC_OK && rcOut.rcErrorCount == 0u);

    // 11. Non-admin Apple IOUserClient session denied (kIOReturnNotPermitted -> ERR_DISABLED) on selectors 30 & 31 mutations!
    gAdminPrivilege = false;
    NVGa107UserClientSession userSess;
    userSess.initWithTask(kernel_task, &gKernelTaskObj, 0u);
    userSess.bindProviderV3(&mockPci, &v3Ctx, bridgeWs.get(), orch.get());
    NVGa107Client userClient({ sessionTransportCall, &userSess });
    const NVGa107UcPerfIdleIn qPs = {0u, 0u, 0u, 0u, 0ull, 0ull};
    checkBool("non-admin session permits selector 30 power-source query & denies privileged mutations",
              userClient.perfIdleControl(qPs, &piOut) == NV_GA107_UC_OK &&
              userClient.perfIdleControl(piIn, &piOut) == NV_GA107_UC_ERR_DISABLED &&
              userClient.adminRcWatchdog(rcClean, &rcOut) == NV_GA107_UC_ERR_DISABLED);

    // 12. Orchestrator EnterSleep immediately blocks Metal 3 frame via IOUserClient while permitting cached selector 24!
    checkBool("orchestrator EnterSleep blocks Metal 3 frame over IOUserClient & preserves cached audit query",
              nvGa107OrchestratorEnterSleep610(orch.get(), &sim->rt.session, &sim->rt.core, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, &probeWs->rmWs) == NV_ORCH_OK &&
              metalDev.encodeMetal3Frame(m3In, &m3Out) == NV_GA107_UC_ERR_RUNTIME &&
              metalDev.queryExtendedAudit(&sum) == NV_GA107_UC_OK);

    // 13. Orchestrator Wake immediately restores Metal 3 frame submission over IOUserClient!
    checkBool("orchestrator Wake restores Metal 3 frame submission over IOUserClient",
              nvGa107OrchestratorWake610(orch.get(), 0x177000a1u, &sim->rt.session, &sim->rt.core, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, &probeWs->rmWs) == NV_ORCH_OK &&
              metalDev.encodeMetal3Frame(m3In, &m3Out) == NV_GA107_UC_OK && m3Out.totalDwords == 169u);

    // 14. Scalar arguments rejected at IOUserClient::externalMethod boundary (kIOReturnBadArgument)!
    IOExternalMethodArguments badScalar = {}; badScalar.scalarInputCount = 1u;
    checkBool("IOExternalMethodArguments with scalarInputCount != 0 rejected",
              adminSess.externalMethod(NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, &badScalar) == kIOReturnBadArgument);

    // 15. Structure descriptor arguments rejected at IOUserClient::externalMethod boundary (kIOReturnUnsupported)!
    IOMemoryDescriptor fakeDesc;
    IOExternalMethodArguments badDesc = {}; badDesc.structureInputDescriptor = &fakeDesc;
    checkBool("IOExternalMethodArguments with structureInputDescriptor rejected",
              adminSess.externalMethod(NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, &badDesc) == kIOReturnUnsupported);

    // 16. Selector >= 32 returns kIOReturnUnsupported (NV_GA107_UC_ERR_SELECTOR)!
    IOExternalMethodArguments sel32 = {};
    checkBool("selector 32 returns kIOReturnUnsupported",
              adminSess.externalMethod(32u, &sel32) == kIOReturnUnsupported);

    // 17. Orchestrator dispatchedUcCalls & blockedUcCalls telemetry counters advanced accurately!
    checkBool("orchestrator recorded dispatched & blocked UserClient v3 calls",
              orch->dispatchedUcCalls >= 10u && orch->blockedUcCalls >= 3u);

    // 18. Orchestrator Shutdown blocks all subsequent IOUserClient calls cleanly!
    checkBool("orchestrator Shutdown blocks subsequent IOUserClient calls",
              nvGa107OrchestratorShutdown610(orch.get(), &sim->rt.session, &sim->rt.core, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, &probeWs->rmWs) == NV_ORCH_OK &&
              metalDev.queryExtendedAudit(&sum) == NV_GA107_UC_ERR_RUNTIME);

    // 19. Null arguments refused by publishExtendedAuditSummary!
    checkBool("publishExtendedAuditSummary refuses null IOService or report",
              !NVGa107ServiceCore::publishExtendedAuditSummary(nullptr, &orch->auditReport, &pubCnt) &&
              !NVGa107ServiceCore::publishExtendedAuditSummary(&mockSvc, nullptr, &pubCnt));

    // 20. Clean releaseSession frees all IOLocks, balances lock/unlock & PCI retain/release!
    adminSess.releaseSession();
    userSess.releaseSession();
    checkBool("releaseSession leaves 0 live IOLocks, balanced lock/unlock & balanced PCI retain/release",
              gLiveLocks == 0 && gLockOps == gUnlockOps && gLockOps > 0 &&
              gPciRetains == gPciReleases && gPciRetains == 2);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
