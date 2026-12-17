// SPDX-License-Identifier: MIT
// Host-mock end-to-end verification of the upgraded Apple IOKit 24-selector
// stack (NVGa107ServiceShell + NVGa107UserClientShell + NVGa107MappedDma)
// driven directly by the macOS userspace SDK (tools/nv3050-client.hpp) and
// Metal bridge (tools/nv3050-metal-bridge.hpp)!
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

const char *IORegistryEntry::getName() const { return "MockGA107"; }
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

class RecordingIOService : public IOService {
public:
    NVU32 strCount = 0u, u64Count = 0u, boolCount = 0u;
    std::string lastMarketingName;
    unsigned long long lastCudaCores = 0ull;
    bool sawHeadlessTrue = false;
    bool failOnKey = false;

    bool setProperty(const char *k, const char *v) override
    {
        if (failOnKey) return false;
        ++strCount;
        if (std::strcmp(k, "NVMarketingName") == 0) lastMarketingName = v;
        return true;
    }
    bool setProperty(const char *k, unsigned long long v, unsigned int bits) override
    {
        if (failOnKey || bits != 64u) return false;
        ++u64Count;
        if (std::strcmp(k, "NVCudaCores") == 0) lastCudaCores = v;
        return true;
    }
    bool setProperty(const char *k, bool v) override
    {
        if (failOnKey) return false;
        ++boolCount;
        if (std::strcmp(k, "NVHeadlessMuxless") == 0 && v) sawHeadlessTrue = true;
        return true;
    }
};

class MockPci : public IOPCIDevice {
public:
    void retain() const override { ++gPciRetains; }
    void release() const override { ++gPciReleases; }
};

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

struct IokitV2RmSim {
    NVGspQueuePlan layout = {};
    std::vector<unsigned char> shared;
    NVGa107GpuRuntime610 rt = {};
    NVAmpere3dChannelState610 gr3d = {};
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;
    NVU32 qosCalls = 0u, flushCalls = 0u, pcieCalls = 0u;

    IokitV2RmSim()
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
        NVGspRpc610Session s = {};
        nvGspRpc610InitFromCompletion(&layout, &comp, &s);
        nvGa107RuntimeInit610(&rt, &s, 0xc1d00005u);
        put32(shared.data() + layout.commandQueueOffset + 16u, rt.session.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, rt.session.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + rt.session.rxHeaderOffset, gspTxReadPtr);
        rt.core.hClient = 0xc1d00001u; rt.core.hDevice = 0xc1d00002u; rt.core.hSubdevice = 0xc1d00003u;
        rt.core.rootAllocated = rt.core.deviceAllocated = rt.core.subdeviceAllocated = true;
        rt.coreReady = true;
        rt.ceChannel.hCopyTsg = 0xc1d00010u; rt.computeChannel.hComputeTsg = 0xc1d00020u; gr3d.h3dTsg = 0xc1d00030u;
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
            if (cmd == NVA06C_CTRL_CMD_SET_INTERLEAVE_LEVEL_610) ++qosCalls;
            else if (cmd == NV2080_CTRL_CMD_FB_FLUSH_GPU_CACHE_610) ++flushCalls;
            else if (cmd == NV2080_CTRL_CMD_BUS_CONTROL_ASPM_610 || cmd == NV2080_CTRL_CMD_BUS_SET_PCIE_SPEED_610) ++pcieCalls;
            else if (cmd == NV2080_CTRL_CMD_GC6_EXIT_610) p[6u] = 1u;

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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<IokitV2RmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<IokitV2RmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<IokitV2RmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

// Transport bridging userspace NVGa107Client directly into Apple NVGa107UserClientSession::externalMethod!
static NVGa107UcStatus sessionCallBridge(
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
    const IOReturn ret = sess->externalMethod(selector, &args);
    if (ret == kIOReturnSuccess) return NV_GA107_UC_OK;
    if (ret == kIOReturnNotPermitted) return NV_GA107_UC_ERR_DISABLED;
    if (ret == kIOReturnUnsupported) return NV_GA107_UC_ERR_SELECTOR;
    if (ret == kIOReturnBadArgument) return NV_GA107_UC_ERR_ARGUMENT;
    return NV_GA107_UC_ERR_RUNTIME;
}

int main()
{
    // 1. Build a complete GA107 DeviceDescriptor & publish all 20 typed keys via NVGa107ServiceCore!
    NVGa107DeviceDescriptor610 desc = {};
    desc.abiVersion = NV_GA107_DEVICE_EXPORT_ABI_VERSION;
    desc.probeVerdict = NV_PROBE_VERDICT_GO_FULL_GA107;
    desc.completedStagesMask = NV_PROBE_STAGE_ALL_MASK;
    desc.flags = NV_DEV_DESC_FLAG_IS_GA107 | NV_DEV_DESC_FLAG_ECC_HEALTHY |
                 NV_DEV_DESC_FLAG_FULL_DUPLEX_CE | NV_DEV_DESC_FLAG_L2_CACHING | NV_DEV_DESC_FLAG_UEFI_PRESENT;
    desc.registryId = 0x10de5566778899aaull;
    desc.totalUsableVramBytes = 3800ull * 1024ull * 1024ull;
    desc.sm86Count = 16u; desc.cudaCores = 2048u;
    desc.pcieCurrentGen = 4u; desc.pcieCurrentWidth = 8u;
    desc.asyncUploadCopyIdx = 2u; desc.asyncPrimeReadCopyIdx = 3u;
    std::strcpy(desc.marketingName, "NVIDIA GeForce RTX 3050 Laptop GPU");
    std::strcpy(desc.shortName, "GA107");
    std::strcpy(desc.uuidString, "GPU-10de25a2-1122-3344-5566-778899aabbcc");
    std::strcpy(desc.chipSku, "GN20-P0");

    RecordingIOService svc;
    NVU32 pubCount = 0u;
    checkBool("NVGa107ServiceCore::publishHardwareProfile publishes exact 20 typed IORegistry keys",
              NVGa107ServiceCore::publishHardwareProfile(&svc, &desc, &pubCount) &&
              pubCount == 20u && (svc.strCount + svc.u64Count + svc.boolCount) == 20u &&
              svc.lastMarketingName == "NVIDIA GeForce RTX 3050 Laptop GPU" &&
              svc.lastCudaCores == 2048ull && svc.sawHeadlessTrue);

    // 2. publishHardwareProfile fails closed if IOService::setProperty returns false or descriptor invalid!
    svc.failOnKey = true;
    const bool failProp = !NVGa107ServiceCore::publishHardwareProfile(&svc, &desc, &pubCount);
    svc.failOnKey = false;
    auto badDesc = desc; badDesc.completedStagesMask = 0x3u;
    checkBool("publishHardwareProfile fails closed on setProperty failure, incomplete desc, or null",
              failProp && !NVGa107ServiceCore::publishHardwareProfile(&svc, &badDesc) &&
              !NVGa107ServiceCore::publishHardwareProfile(nullptr, &desc));

    // Set up simulated GSP-RM & 24-selector V2 context.
    auto sim = std::make_unique<IokitV2RmSim>();
    auto rmWs = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto flushWs = std::make_unique<NVGa107FbCacheFlushWorkspace610>();
    auto bridgeWs = std::make_unique<NVGa107UcBridgeWorkspace>();
    const auto io = sim->io(); const auto tm = sim->timing(); const auto bd = IokitV2RmSim::budget();
    NVGa107Gc6State610 gc6 = {};

    NVGa107UcV2DispatchContext610 v2Ctx = {};
    v2Ctx.full.ext.base.rt = &sim->rt;
    v2Ctx.full.ext.base.rmIo = &io;
    v2Ctx.full.ext.base.rmTiming = &tm;
    v2Ctx.full.ext.base.rmBudget = &bd;
    v2Ctx.full.ext.base.shared = sim->shared.data();
    v2Ctx.full.ext.base.sharedCapacity = static_cast<NVU32>(sim->shared.size());
    v2Ctx.full.ext.base.workspace = rmWs.get();
    v2Ctx.full.ext.base.callerMayWrite = true; // Kernel allows writes if caller is admin!
    v2Ctx.full.ext.gr3dChannel = &sim->gr3d;
    v2Ctx.deviceDesc = &desc;
    v2Ctx.flushWs = flushWs.get();
    v2Ctx.gc6State = &gc6;

    MockPci pci;
    NVGa107UserClientSession unprivSess;
    gAdminPrivilege = false;
    checkBool("unprivileged UserClientSession initializes & binds 24-selector V2 context",
              unprivSess.initWithTask(kernel_task, nullptr, 0u) && !unprivSess.callerMayWrite() &&
              unprivSess.bindProviderV2(&pci, &v2Ctx, bridgeWs.get()) && gPciRetains == 1);

    // 4. Drive NV3050MetalDevice DIRECTLY through unprivileged NVGa107UserClientSession!
    NVGa107Client unprivClient({sessionCallBridge, &unprivSess});
    unsigned char ticPool[64] = {}, tscPool[64] = {};
    NV3050MetalDevice unprivDev;
    checkBool("NV3050MetalDevice auto-loads 336B DeviceDescriptor & 64B MetalLimits over unprivileged IOKit session!",
              unprivDev.initialize(unprivClient, 0u, ticPool, 2u, 1u, tscPool, 2u, 2u, 3u) &&
              unprivDev.hasDeviceDescriptor() && unprivDev.hasMetalLimits() &&
              std::strcmp(unprivDev.deviceName(), "NVIDIA GeForce RTX 3050 Laptop GPU") == 0 &&
              std::strcmp(unprivDev.uuidString(), "GPU-10de25a2-1122-3344-5566-778899aabbcc") == 0 &&
              unprivDev.registryID() == 0x10de5566778899aaull &&
              (unprivDev.metalLimits().featureFlags & NV_UC_METAL_FLAG_RAYTRACING) != 0u);

    // 5. Unprivileged MetalDevice MAY set BACKGROUND_COMPUTE QoS cleanly through IOKit!
    checkBool("unprivileged NV3050MetalDevice sets BACKGROUND_COMPUTE QoS cleanly through IOKit",
              unprivDev.setQosProfile(1u, NV_TSG_QOS_BACKGROUND_COMPUTE) == NV_GA107_UC_OK &&
              sim->qosCalls == 1u);

    // 6. Unprivileged MetalDevice DENIED INTERACTIVE_UI QoS & L2 cache flush (mapped to kIOReturnNotPermitted)!
    checkBool("unprivileged NV3050MetalDevice denied INTERACTIVE_UI QoS & L2 flush via Apple privilege check",
              unprivDev.setQosProfile(2u, NV_TSG_QOS_INTERACTIVE_UI) == NV_GA107_UC_ERR_DISABLED &&
              unprivDev.flushL2Cache() == NV_GA107_UC_ERR_DISABLED);

    // 7. Unprivileged client denied PCIe control & GC6 control!
    NVGa107UcGc6ControlOut gcOut = {};
    checkBool("unprivileged NVGa107Client denied PCIe control & GC6 control through IOKit",
              unprivClient.setPcieControl(NV_UC_PCIE_APPLY_ASPM_BIT, false, 0u) == NV_GA107_UC_ERR_DISABLED &&
              unprivClient.controlGc6(true, NV_GA107_GC6_FLAVOR_OPTIMUS, NV_GA107_GC6_STEP_ALL_MASK, true, true, &gcOut) == NV_GA107_UC_ERR_DISABLED);

    // 8. Release unprivileged session cleanly -> balanced PCI retain/release!
    unprivSess.releaseSession();
    checkBool("unprivileged session releases cleanly with balanced PCI & IOLock counts",
              gPciRetains == 1 && gPciReleases == 1 && gLiveLocks == 0 && gLockOps == gUnlockOps);

    // 9. Open privileged (admin) UserClientSession & bind V2 context!
    NVGa107UserClientSession adminSess;
    gAdminPrivilege = true;
    checkBool("admin UserClientSession initializes with callerMayWrite=true & binds V2 context",
              adminSess.initWithTask(kernel_task, nullptr, 0u) && adminSess.callerMayWrite() &&
              adminSess.bindProviderV2(&pci, &v2Ctx, bridgeWs.get()));

    NVGa107Client adminClient({sessionCallBridge, &adminSess});
    NV3050MetalDevice adminDev;
    adminDev.initialize(adminClient, 0u, ticPool, 2u, 1u, tscPool, 2u, 2u, 3u);

    // 10. Admin MetalDevice sets INTERACTIVE_UI QoS on GR3D TSG!
    checkBool("admin NV3050MetalDevice sets INTERACTIVE_UI QoS on GR3D TSG through IOKit",
              adminDev.setQosProfile(2u, NV_TSG_QOS_INTERACTIVE_UI) == NV_GA107_UC_OK &&
              sim->qosCalls == 2u);

    // 11. Admin MetalDevice flushes GPU L2/FB cache through IOKit!
    checkBool("admin NV3050MetalDevice flushes GPU L2/FB cache through IOKit",
              adminDev.flushL2Cache() == NV_GA107_UC_OK && sim->flushCalls == 1u);

    // 12. Admin client disables PCIe ASPM & locks Gen4 speed through IOKit!
    checkBool("admin NVGa107Client disables ASPM & locks Gen4 speed through IOKit",
              adminClient.setPcieControl(NV_UC_PCIE_APPLY_ASPM_BIT | NV_UC_PCIE_APPLY_SPEED_BIT,
                                         false, NV_GA107_PCIE_SPEED_GEN4_16000) == NV_GA107_UC_OK &&
              sim->pcieCalls == 2u);

    // 13. Admin client enters laptop RTD3/GC6 deep sleep through IOKit!
    checkBool("admin NVGa107Client enters RTD3/GC6 deep sleep through IOKit -> inGc6==1",
              adminClient.controlGc6(true, NV_GA107_GC6_FLAVOR_OPTIMUS, NV_GA107_GC6_STEP_ALL_MASK,
                                     true, true, &gcOut) == NV_GA107_UC_OK &&
              gcOut.inGc6 == 1u && gcOut.entryCount == 1u);

    // 14. While in GC6, active-GPU selectors blocked through IOKit while cached descriptor stays readable!
    NVGa107UcStatusOut stOut = {};
    NVGa107DeviceDescriptor610 dOut = {};
    checkBool("GC6 blocks GET_STATUS & L2 flush through IOKit while cached descriptor stays readable",
              adminClient.queryStatus(&stOut) == NV_GA107_UC_ERR_RUNTIME &&
              adminDev.flushL2Cache() == NV_GA107_UC_ERR_RUNTIME &&
              adminClient.queryDeviceDescriptor(&dOut) == NV_GA107_UC_OK);

    // 15. Admin client exits RTD3/GC6 cleanly & restores GET_STATUS!
    checkBool("admin NVGa107Client exits RTD3/GC6 cleanly & restores GET_STATUS",
              adminClient.controlGc6(false, NV_GA107_GC6_FLAVOR_OPTIMUS, 0u, true, false, &gcOut) == NV_GA107_UC_OK &&
              gcOut.inGc6 == 0u && gcOut.lastExitWasRtd3Hot == 1u &&
              adminClient.queryStatus(&stOut) == NV_GA107_UC_OK);

    // 16. Scalar args still rejected by Apple IOUserClient shell (strict struct-only ABI)!
    IOExternalMethodArguments badScalar = {};
    badScalar.scalarInputCount = 1u;
    checkBool("IOUserClient shell rejects scalar arguments with kIOReturnBadArgument",
              adminSess.externalMethod(NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR, &badScalar) == kIOReturnBadArgument);

    // 17. Descriptor-backed args rejected by Apple IOUserClient shell with kIOReturnUnsupported!
    IOExternalMethodArguments badDescArg = {};
    IOMemoryDescriptor fakeDesc;
    badDescArg.structureOutputDescriptor = &fakeDesc;
    checkBool("IOUserClient shell rejects descriptor-backed args with kIOReturnUnsupported",
              adminSess.externalMethod(NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR, &badDescArg) == kIOReturnUnsupported);

    // 18. Out-of-range selector 24 returns kIOReturnUnsupported!
    IOExternalMethodArguments emptyArg = {};
    checkBool("selector 24 returns kIOReturnUnsupported through IOUserClient shell",
              adminSess.externalMethod(24u, &emptyArg) == kIOReturnUnsupported);

    // 19. Double bindProviderV2 refused cleanly without leaking PCI retain!
    checkBool("double bindProviderV2 refused cleanly",
              !adminSess.bindProviderV2(&pci, &v2Ctx, bridgeWs.get()));

    // 20. Final admin session teardown leaves 0 live locks, balanced lock/unlock & balanced PCI refs!
    adminSess.releaseSession();
    checkBool("final session teardown leaves 0 live locks & strictly balanced lock/PCI refcounts",
              gLiveLocks == 0 && gLockOps == gUnlockOps && gLockOps > 0 &&
              gPciRetains == 2 && gPciReleases == 2);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
