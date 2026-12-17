// SPDX-License-Identifier: MIT
// Host-mock executable verification of shipping Apple IOKit NVGa107ServiceShell.hpp:
//   - attachPciAndMapBar0: NVIDIA vendor check, BAR0 >= 16 MiB enforcement,
//     setMemoryEnable/setBusMasterEnable, IODeviceMemory::map, PCI snapshot decode
//   - fillPowerStates: 2-state Apple IOPMPowerState table (SLEEP=0, ON=1)
//   - activateRuntime + canAcceptUserClient + handleInterrupt (W1C ack & 0xFFFFFFFF LINK_LOST)
//   - handleSetPowerState(SLEEP=0 -> SUSPENDED_CLEAN, ON=1 -> LIVE, quarantined -> refuses ON!)
//   - detachAndRelease: balanced IOLock, IOMemoryMap, and IOPCIDevice retain/release (0 leaks!).
#ifdef _MSC_VER
#define __attribute__(x)
#endif
#include "NVGa107ServiceShell.hpp"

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

struct _IOLock { int depth; };
struct NVShimTask { int dummy; };
static NVShimTask gKernelTaskObj = {1};
task_t kernel_task = &gKernelTaskObj;

struct ServiceMockCounters {
    int liveLocks = 0, lockOps = 0, unlockOps = 0;
    int liveMaps = 0, pciRetains = 0, pciReleases = 0;
    bool memEnabled = false, busMasterEnabled = false;
    bool failMap = false;
    void reset()
    {
        liveLocks = lockOps = unlockOps = liveMaps = pciRetains = pciReleases = 0;
        memEnabled = busMasterEnabled = failMap = false;
    }
} gSvcMock;

extern "C" {
IOLock *IOLockAlloc(void) { ++gSvcMock.liveLocks; return new _IOLock{0}; }
void IOLockFree(IOLock *l) { if (l) { --gSvcMock.liveLocks; delete l; } }
void IOLockLock(IOLock *l) { if (l) { ++l->depth; ++gSvcMock.lockOps; } }
void IOLockUnlock(IOLock *l) { if (l) { --l->depth; ++gSvcMock.unlockOps; } }
}

// Linker stubs for shim base classes.
const char *IORegistryEntry::getName() const { return "MockPCI"; }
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
IOReturn IOUserClient::clientHasPrivilege(void *, const char *) { return kIOReturnNotPermitted; }
UInt8 IOPCIDevice::configRead8(UInt8) { return 0; }
UInt16 IOPCIDevice::configRead16(UInt8) { return 0; }
UInt32 IOPCIDevice::configRead32(UInt8) { return 0; }
void IOPCIDevice::configWrite8(UInt8, UInt8) {}
void IOPCIDevice::configWrite16(UInt8, UInt16) {}
void IOPCIDevice::configWrite32(UInt8, UInt32) {}
bool IOPCIDevice::setMemoryEnable(bool) { return false; }
bool IOPCIDevice::setBusMasterEnable(bool) { return false; }
bool IOPCIDevice::setIOEnable(bool, bool) { return false; }
IOReturn IOPCIDevice::enablePCIPowerManagement(IOOptionBits) { return kIOReturnSuccess; }
IODeviceMemory *IOPCIDevice::getDeviceMemoryWithIndex(unsigned int) { return nullptr; }
IODeviceMemory *IOPCIDevice::getDeviceMemoryWithRegister(UInt8) { return nullptr; }
UInt32 IOPCIDevice::findPCICapability(UInt8, UInt8 *) { return 0; }
UInt8 IOPCIDevice::getBusNumber() { return 0; }
UInt8 IOPCIDevice::getDeviceNumber() { return 0; }
UInt8 IOPCIDevice::getFunctionNumber() { return 0; }

class MockMemMap : public IOMemoryMap {
public:
    MockMemMap() { ++gSvcMock.liveMaps; }
    void release() const override { --gSvcMock.liveMaps; delete const_cast<MockMemMap *>(this); }
};

class MockBar0 : public IODeviceMemory {
public:
    IOByteCount len = 16ull * 1024ull * 1024ull;
    IOPhysicalAddress phys = 0xa3000000ull;
    IOByteCount getLength() const override { return len; }
    IOPhysicalAddress getPhysicalAddress() override { return phys; }
    IOMemoryMap *map(IOOptionBits = 0) override { return gSvcMock.failMap ? nullptr : new MockMemMap(); }
};

class MockGa107Pci : public IOPCIDevice {
public:
    UInt16 vendor = 0x10deu, device = 0x25a2u, subVendor = 0x1462u, subDevice = 0x1514u;
    UInt8 rev = 0xa1u, bus = 1u, dev = 0u, func = 0u;
    MockBar0 bar0;
    bool hasBar0 = true;

    void retain() const override { ++gSvcMock.pciRetains; }
    void release() const override { ++gSvcMock.pciReleases; }
    UInt8 configRead8(UInt8 off) override { return (off == kIOPCIConfigRevisionID) ? rev : 0u; }
    UInt16 configRead16(UInt8 off) override
    {
        if (off == kIOPCIConfigVendorID) return vendor;
        if (off == kIOPCIConfigDeviceID) return device;
        if (off == kIOPCIConfigSubSystemVendorID) return subVendor;
        if (off == kIOPCIConfigSubSystemID) return subDevice;
        return 0u;
    }
    bool setMemoryEnable(bool e) override { gSvcMock.memEnabled = e; return true; }
    bool setBusMasterEnable(bool e) override { gSvcMock.busMasterEnabled = e; return true; }
    IODeviceMemory *getDeviceMemoryWithIndex(unsigned int idx) override { return (idx == 0u && hasBar0) ? &bar0 : nullptr; }
    UInt8 getBusNumber() override { return bus; }
    UInt8 getDeviceNumber() override { return dev; }
    UInt8 getFunctionNumber() override { return func; }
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

struct SvcRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session initSess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    SvcRmSim() { reset(); }
    void reset()
    {
        gspTxReadPtr = 2u; rxProducer = 1u; rxNextTransport = 1u; now = 100000ull;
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
        nvGspRpc610InitFromCompletion(&layout, &comp, &initSess);
        put32(shared.data() + layout.commandQueueOffset + 16u, initSess.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, initSess.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + initSess.rxHeaderOffset, gspTxReadPtr);
    }
    void enqueueRx(const std::vector<unsigned char> &raw)
    {
        const NVU32 elems = static_cast<NVU32>(raw.size()) / 4096u;
        for (NVU32 e = 0u; e < elems; ++e) {
            const NVU32 slot = (rxProducer + e) % initSess.rxMessageCount;
            std::memcpy(shared.data() + layout.statusQueueOffset + initSess.rxEntryOffset + slot * 4096u,
                        raw.data() + e * 4096u, 4096u);
        }
        rxProducer = (rxProducer + elems) % initSess.rxMessageCount;
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
    }
    void processTx()
    {
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + initSess.txEntryOffset + gspTxReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared.data() + firstOff + 24u);
            const NVU32 elems = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elems * 4096u, 0u);
            for (NVU32 e = 0u; e < elems; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % initSess.txMessageCount;
                std::memcpy(linear.data() + e * 4096u,
                            shared.data() + layout.commandQueueOffset + initSess.txEntryOffset + slot * 4096u, 4096u);
            }
            gspTxReadPtr = (gspTxReadPtr + elems) % initSess.txMessageCount;
            put32(shared.data() + layout.statusQueueOffset + initSess.rxHeaderOffset, gspTxReadPtr);
            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            std::vector<unsigned char> r(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            if (fn == NV_GSP_RPC610_FN_FREE) {
                put32(r.data() + 12u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_UNLOADING_GUEST_DRIVER) {
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, {}));
            }
        }
    }
    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<SvcRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<SvcRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<SvcRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

struct SvcBar0Sim {
    NVU32 boot0 = 0x177000a1u, top = 0x1u, leaf0 = 0x3u;
    bool linkLost = false;
    static NVU32 rd(void *c, NVU32 reg, NVU32 *v)
    {
        auto &b = *static_cast<SvcBar0Sim *>(c);
        if (b.linkLost) { *v = 0xffffffffu; return 0u; }
        if (reg == NV_GA107_PMC_BOOT_0_REG) *v = b.boot0;
        else if (reg == NV_GA107_CPU_INTR_TOP0) *v = b.top;
        else if (reg == NV_GA107_CPU_INTR_LEAF_BASE) *v = b.leaf0;
        else if (reg == NV_PGSP_FALCON_MAILBOX0_REG) *v = NV_GSP_LIBOS_PROCESSOR_SUSPENDED_BIT;
        else *v = 0u;
        return 0u;
    }
    static NVU32 wr(void *c, NVU32 reg, NVU32 v)
    {
        auto &b = *static_cast<SvcBar0Sim *>(c);
        if (reg == NV_GA107_CPU_INTR_LEAF_BASE) b.leaf0 &= ~v;
        return 0u;
    }
    NVGa107IntrIo610 io() { return {rd, wr, this, true}; }
};

static void initRt(NVGa107GpuRuntime610 *rt, const NVGspRpc610Session &s)
{
    nvGa107RuntimeInit610(rt, &s, 0xcaf00010u);
    rt->coreReady = rt->core.rootAllocated = rt->core.deviceAllocated = rt->core.subdeviceAllocated = true;
    rt->core.hClient = 0xc1d00001u; rt->core.hDevice = 0xc1d00002u; rt->core.hSubdevice = 0xc1d00003u;
}

int main()
{
    // 1. Power state table conforms to Apple IOPMPowerState v1.
    IOPMPowerState states[NV_GA107_PM_STATE_COUNT] = {};
    NVGa107ServiceCore::fillPowerStates(states);
    checkBool("fillPowerStates populates 2-state Apple IOPMPowerState v1 table (SLEEP=0, ON=1)",
              states[0].version == kIOPMPowerStateVersion1 && states[0].capabilityFlags == 0ul &&
              states[1].version == kIOPMPowerStateVersion1 &&
              (states[1].capabilityFlags & (kIOPMDeviceUsable | kIOPMPowerOn)) == (kIOPMDeviceUsable | kIOPMPowerOn));

    gSvcMock.reset();
    MockGa107Pci pci;
    SvcRmSim rm;
    SvcBar0Sim bar0;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    initRt(rt.get(), rm.initSess);

    // 2. Non-NVIDIA PCI vendor rejected cleanly.
    pci.vendor = 0x8086u;
    {
        NVGa107ServiceCore s;
        checkBool("attachPciAndMapBar0 rejects non-NVIDIA vendor (0x8086) with 0 leaks",
                  !s.attachPciAndMapBar0(&pci) && gSvcMock.liveLocks == 0 && gSvcMock.liveMaps == 0);
    }
    pci.vendor = 0x10deu;

    // 3. Dead 0xFFFF deviceId rejected.
    pci.device = 0xffffu;
    {
        NVGa107ServiceCore s;
        checkBool("attachPciAndMapBar0 rejects dead 0xFFFF PCI deviceId", !s.attachPciAndMapBar0(&pci));
    }
    pci.device = 0x25a2u;

    // 4. Undersized BAR0 (<16 MiB) rejected cleanly.
    pci.bar0.len = 4ull * 1024ull * 1024ull;
    {
        NVGa107ServiceCore s;
        checkBool("attachPciAndMapBar0 rejects BAR0 < 16 MiB", !s.attachPciAndMapBar0(&pci));
    }
    pci.bar0.len = 16ull * 1024ull * 1024ull;

    // 5. Missing BAR0 or failed map() rejected cleanly.
    pci.hasBar0 = false;
    {
        NVGa107ServiceCore s;
        checkBool("attachPciAndMapBar0 rejects missing BAR0", !s.attachPciAndMapBar0(&pci));
    }
    pci.hasBar0 = true;
    gSvcMock.failMap = true;
    {
        NVGa107ServiceCore s;
        checkBool("attachPciAndMapBar0 handles failed BAR0 map() cleanly with 0 leaks",
                  !s.attachPciAndMapBar0(&pci) && gSvcMock.liveLocks == 0 && gSvcMock.liveMaps == 0);
    }
    gSvcMock.failMap = false;

    // 6. Full attach, activate, IRQ service, sleep, wake, and detach lifecycle!
    NVGa107ServiceCore svc;
    checkBool("attachPciAndMapBar0 enables memory+bus-master, maps 16 MiB BAR0, & decodes GA107 PCI info",
              svc.attachPciAndMapBar0(&pci) && gSvcMock.memEnabled && gSvcMock.busMasterEnabled &&
              svc.pciInfo().valid && svc.pciInfo().vendorId == 0x10deu && svc.pciInfo().deviceId == 0x25a2u &&
              svc.pciInfo().bar0Length == 16ull * 1024ull * 1024ull && svc.pciInfo().bar0Phys == 0xa3000000ull &&
              svc.bar0Map() != nullptr && gSvcMock.liveMaps == 1 && gSvcMock.liveLocks == 1);

    checkBool("double attachPciAndMapBar0 refused cleanly", !svc.attachPciAndMapBar0(&pci));
    checkBool("canAcceptUserClient is false before activateRuntime (COLD)", !svc.canAcceptUserClient(rt.get()));

    const auto bar0Io = bar0.io();
    const NVU32 leafMasks[NV_GA107_CPU_INTR_LEAF_COUNT] = {0x3u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};
    checkBool("activateRuntime transitions COLD -> LIVE and opens UserClient admission",
              svc.activateRuntime(rt.get(), &bar0Io, 0x1u, leafMasks) == NV_LIFE610_OK &&
              svc.powerState() == NV_DRV_STATE_LIVE && svc.canAcceptUserClient(rt.get()));

    NVGa107IntrSnapshot610 snap = {};
    checkBool("handleInterrupt polls & W1C-acks pending Ampere leaf interrupts under IOLock",
              svc.handleInterrupt(rt.get(), &bar0Io, &snap) == NV_LIFE610_OK &&
              snap.totalPendingBits == 2u && bar0.leaf0 == 0u && svc.lifecycle().interruptsServiced == 1u);

    // 7. macOS setPowerState(SLEEP=0) -> SUSPENDED_CLEAN, returning kIOPMAckImplied!
    const auto rmIo = rm.io(); const auto rmTiming = rm.timing(); const auto rmBudget = SvcRmSim::budget();
    const NVGa107QuiesceBudget610 qBudget = {100u, 1000u, 16u, 10000000ull};
    NVGa107BootObligations bootOb = {};
    bootOb.retainWprReferencedBacking = bootOb.retainLibosList =
        bootOb.retainLibosReferencedBacking = bootOb.retainQueueBacking = true;
    NVGa107QuiesceResult610 qRes = {};
    NVGa107LifecycleStatus610 pmSt = NV_LIFE610_ERR_STATE;
    checkBool("handleSetPowerState(SLEEP=0) quiesces GPU into SUSPENDED_CLEAN & returns kIOPMAckImplied",
              svc.handleSetPowerState(NV_GA107_PM_STATE_SLEEP, rt.get(), nullptr, nullptr,
                                      &rmIo, &rmTiming, &rmBudget, &bar0Io, &qBudget,
                                      rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                      ws.get(), &bootOb, &qRes, &pmSt) == kIOPMAckImplied &&
              pmSt == NV_LIFE610_OK && svc.powerState() == NV_DRV_STATE_SUSPENDED_CLEAN &&
              !svc.canAcceptUserClient(rt.get()));

    // 8. macOS setPowerState(ON=1) -> resumes cleanly back to LIVE!
    rm.reset(); initRt(rt.get(), rm.initSess);
    checkBool("handleSetPowerState(ON=1) resumes cleanly from SUSPENDED_CLEAN -> LIVE",
              svc.handleSetPowerState(NV_GA107_PM_STATE_ON, rt.get(), nullptr, nullptr,
                                      &rmIo, &rmTiming, &rmBudget, &bar0Io, &qBudget,
                                      rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                      ws.get(), &bootOb, &qRes, &pmSt) == kIOPMAckImplied &&
              pmSt == NV_LIFE610_OK && svc.powerState() == NV_DRV_STATE_LIVE &&
              svc.lifecycle().resumeCount == 1u && svc.canAcceptUserClient(rt.get()));

    // 9. Redundant setPowerState(ON=1) while LIVE is a clean no-op.
    checkBool("redundant setPowerState(ON=1) while already LIVE succeeds as no-op",
              svc.handleSetPowerState(NV_GA107_PM_STATE_ON, rt.get(), nullptr, nullptr,
                                      &rmIo, &rmTiming, &rmBudget, &bar0Io, &qBudget,
                                      rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                      ws.get(), &bootOb, &qRes, &pmSt) == kIOPMAckImplied &&
              pmSt == NV_LIFE610_OK && svc.lifecycle().resumeCount == 1u);

    // 10. Invalid powerStateOrdinal (>=2) reports ERR_ARGUMENT while acknowledging PM.
    checkBool("out-of-range powerStateOrdinal (>=2) reports ERR_ARGUMENT",
              svc.handleSetPowerState(9ul, rt.get(), nullptr, nullptr,
                                      &rmIo, &rmTiming, &rmBudget, &bar0Io, &qBudget,
                                      rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                      ws.get(), &bootOb, &qRes, &pmSt) == kIOPMAckImplied &&
              pmSt == NV_LIFE610_ERR_ARGUMENT);

    // 11. Surprise PCIe link loss in handleInterrupt -> LINK_LOST -> refuses ON resume!
    bar0.linkLost = true;
    checkBool("PCIe 0xFFFFFFFF in handleInterrupt isolates LINK_LOST & refuses setPowerState(ON)",
              svc.handleInterrupt(rt.get(), &bar0Io, &snap) == NV_LIFE610_ERR_DEAD_READ &&
              svc.powerState() == NV_DRV_STATE_LINK_LOST &&
              !svc.canAcceptUserClient(rt.get()) &&
              svc.handleSetPowerState(NV_GA107_PM_STATE_ON, rt.get(), nullptr, nullptr,
                                      &rmIo, &rmTiming, &rmBudget, &bar0Io, &qBudget,
                                      rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                      ws.get(), &bootOb, &qRes, &pmSt) == kIOPMAckImplied &&
              pmSt == NV_LIFE610_ERR_STATE);
    bar0.linkLost = false;

    // 12. detachAndRelease (idempotent double call) frees BAR0 map, IOLock, & PCI retain cleanly!
    svc.detachAndRelease();
    svc.detachAndRelease();
    checkBool("idempotent detachAndRelease leaves 0 locks, 0 BAR0 maps, balanced locks & PCI retains",
              svc.powerState() == NV_DRV_STATE_STOPPED && svc.bar0Map() == nullptr &&
              !svc.pciInfo().valid && gSvcMock.liveLocks == 0 && gSvcMock.liveMaps == 0 &&
              gSvcMock.lockOps == gSvcMock.unlockOps && gSvcMock.pciRetains == gSvcMock.pciReleases);

    // 13. Post-detach methods fail closed with ERR_STATE.
    checkBool("post-detach activateRuntime, handleInterrupt, and canAcceptUserClient fail closed",
              svc.activateRuntime(rt.get(), &bar0Io, 0x1u, leafMasks) == NV_LIFE610_ERR_STATE &&
              svc.handleInterrupt(rt.get(), &bar0Io, &snap) == NV_LIFE610_ERR_STATE &&
              !svc.canAcceptUserClient(rt.get()));

    // 14. Null PCI device refused by attachPciAndMapBar0.
    NVGa107ServiceCore nullSvc;
    checkBool("attachPciAndMapBar0 refuses null IOPCIDevice", !nullSvc.attachPciAndMapBar0(nullptr));

    // 15. Unattached handleSetPowerState fails closed with ERR_STATE.
    checkBool("unattached handleSetPowerState reports ERR_STATE & kIOPMAckImplied",
              nullSvc.handleSetPowerState(NV_GA107_PM_STATE_SLEEP, rt.get(), nullptr, nullptr,
                                          &rmIo, &rmTiming, &rmBudget, &bar0Io, &qBudget,
                                          rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                          ws.get(), &bootOb, &qRes, &pmSt) == kIOPMAckImplied &&
              pmSt == NV_LIFE610_ERR_STATE);

    // 16. Zero deviceId (0x0000) rejected & fillPowerStates(nullptr) is a safe no-op.
    pci.device = 0u;
    NVGa107ServiceCore::fillPowerStates(nullptr);
    checkBool("zero PCI deviceId (0x0000) rejected cleanly", !nullSvc.attachPciAndMapBar0(&pci));

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
