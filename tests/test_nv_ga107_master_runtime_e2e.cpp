// SPDX-License-Identifier: MIT
// Master End-to-End macOS GA107 (RTX 3050 Mobile) Full-Stack Integration Suite:
// Exercises EVERY shipping GA107 driver layer together in a single cold-boot ->
// PCIe attach -> bus/ReBAR/clocks -> 40-bit GPU VA -> GDDR6 VRAM -> non-admin
// vs admin IOUserClient (IOExternalMethodArguments + IOLock + clientMemoryForType) ->
// NV3050MetalDevice (StagingRing + Blit 0xC7B5 + Compute 0xC7C0 + 3D 0xC797 +
// TIC/TSC + MRT/Stencil/MSAA + Timestamp/Occlusion Queries) -> Triple-Buffered
// Async GPU-to-GPU PRIME Swapchain (3 frames, 0 CPU stalls) -> live 3D hang ->
// MMU fault + RC channel recovery + GDDR6 VRAM unquarantine -> S3 sleep quiesce ->
// wake resume -> clean detach with ZERO leaked locks, maps, DMA, VRAM, or VA!
#ifdef _MSC_VER
#define __attribute__(x)
#endif
#include "NVGa107ServiceShell.hpp"
#include "NVGa107BusClock610.hpp"
#include "NVGa107GpuVaAllocator610.hpp"
#include "NVGa107PrimeSwapchain610.hpp"
#include "NVAmpere3dExt610.hpp"
#include "NVAmpereQuery610.hpp"
#include "../tools/nv3050-metal-bridge.hpp"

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

// ---------------------------------------------------------------------------
// Deterministic Apple IOKit host mocks for full-stack runtime verification
// ---------------------------------------------------------------------------
struct _IOLock { int depth; };
struct NVShimTask { int id; };
static NVShimTask gKernelTaskObj = {1};
static NVShimTask gUserTaskObj = {2};
task_t kernel_task = &gKernelTaskObj;

struct MasterIokitMock {
    int liveLocks = 0, lockOps = 0, unlockOps = 0;
    int liveMaps = 0, liveBuffers = 0, liveDmaCmds = 0, activeDmaBindings = 0;
    int pciRetains = 0, pciReleases = 0;
    bool grantAdmin = true;
    UInt64 nextIovm = 0x0000000100000000ull;

    void reset()
    {
        liveLocks = lockOps = unlockOps = liveMaps = liveBuffers = liveDmaCmds = activeDmaBindings = 0;
        pciRetains = pciReleases = 0;
        grantAdmin = true;
        nextIovm = 0x0000000100000000ull;
    }
} gIokit;

extern "C" {
IOLock *IOLockAlloc(void) { ++gIokit.liveLocks; return new _IOLock{0}; }
void IOLockFree(IOLock *l) { if (l) { --gIokit.liveLocks; delete l; } }
void IOLockLock(IOLock *l) { if (l) { ++l->depth; ++gIokit.lockOps; } }
void IOLockUnlock(IOLock *l) { if (l) { --l->depth; ++gIokit.unlockOps; } }
}

const char *IORegistryEntry::getName() const { return "NVGa107PCI"; }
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
IOPhysicalAddress IODeviceMemory::getPhysicalAddress() { return 0; }
IOReturn IOUserClient::clientHasPrivilege(void *tok, const char *p)
{
    return (tok && p && gIokit.grantAdmin) ? kIOReturnSuccess : kIOReturnNotPermitted;
}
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

class MasterMapper : public IOMapper {};
static MasterMapper gMasterMapper;
IOMapper *IOMapper::copyMapperForDevice(IOService *) { return &gMasterMapper; }

class MasterBufDesc : public IOBufferMemoryDescriptor {
public:
    std::vector<UInt8> data;
    int refs = 1;
    explicit MasterBufDesc(vm_size_t n) : data(n, 0u) { ++gIokit.liveBuffers; }
    void retain() const override { const_cast<MasterBufDesc *>(this)->refs++; }
    void release() const override
    {
        auto *self = const_cast<MasterBufDesc *>(this);
        if (--self->refs == 0) { --gIokit.liveBuffers; delete self; }
    }
    void *getBytesNoCopy() override { return data.data(); }
    IOByteCount getLength() const override { return data.size(); }
    IOByteCount getCapacity() const override { return data.size(); }
};
IOBufferMemoryDescriptor *IOBufferMemoryDescriptor::inTaskWithOptions(task_t, IOOptionBits, vm_size_t n, vm_offset_t)
{
    return new MasterBufDesc(n);
}

class MasterDmaCmd : public IODMACommand {
public:
    const IOMemoryDescriptor *bound = nullptr;
    UInt64 iovmBase = 0;
    MasterDmaCmd() { ++gIokit.liveDmaCmds; }
    void release() const override { --gIokit.liveDmaCmds; delete const_cast<MasterDmaCmd *>(this); }
    IOReturn setMemoryDescriptor(const IOMemoryDescriptor *m, bool) override
    {
        bound = m;
        iovmBase = gIokit.nextIovm;
        gIokit.nextIovm += ((m->getLength() + 0xffffull) & ~0xffffull);
        ++gIokit.activeDmaBindings;
        return kIOReturnSuccess;
    }
    IOReturn clearMemoryDescriptor(bool) override
    {
        if (bound) { bound = nullptr; --gIokit.activeDmaBindings; }
        return kIOReturnSuccess;
    }
    IOReturn gen64IOVMSegments(UInt64 *off, Segment64 *segs, UInt32 *cnt) override
    {
        if (!bound || !off || !segs || !cnt || !*cnt) return kIOReturnBadArgument;
        const UInt64 len = bound->getLength();
        segs[0].fIOVMAddr = iovmBase + *off;
        segs[0].fLength = len - *off;
        *off = len;
        *cnt = 1u;
        return kIOReturnSuccess;
    }
    IOReturn synchronize(IOOptionBits) override { return kIOReturnSuccess; }
};
bool IODMACommand::OutputHost64(IODMACommand *, Segment64, void *, UInt32) { return true; }
IODMACommand *IODMACommand::withSpecification(SegmentFunction, UInt8, UInt64, MappingOptions, UInt64, UInt32, IOMapper *, void *)
{
    return new MasterDmaCmd();
}
IOReturn IODMACommand::setMemoryDescriptor(const IOMemoryDescriptor *, bool) { return kIOReturnError; }
IOReturn IODMACommand::clearMemoryDescriptor(bool) { return kIOReturnError; }
IOReturn IODMACommand::gen64IOVMSegments(UInt64 *, Segment64 *, UInt32 *) { return kIOReturnError; }
IOReturn IODMACommand::synchronize(IOOptionBits) { return kIOReturnError; }

class MasterMemMap : public IOMemoryMap {
public:
    MasterMemMap() { ++gIokit.liveMaps; }
    void release() const override { --gIokit.liveMaps; delete const_cast<MasterMemMap *>(this); }
};
class MasterBar0 : public IODeviceMemory {
public:
    IOByteCount getLength() const override { return 16ull * 1024ull * 1024ull; }
    IOPhysicalAddress getPhysicalAddress() override { return 0xa3000000ull; }
    IOMemoryMap *map(IOOptionBits = 0) override { return new MasterMemMap(); }
};
class MasterPci : public IOPCIDevice {
public:
    MasterBar0 bar0;
    void retain() const override { ++gIokit.pciRetains; }
    void release() const override { ++gIokit.pciReleases; }
    UInt8 configRead8(UInt8 off) override { return (off == kIOPCIConfigRevisionID) ? 0xa1u : 0u; }
    UInt16 configRead16(UInt8 off) override
    {
        if (off == kIOPCIConfigVendorID) return 0x10deu;
        if (off == kIOPCIConfigDeviceID) return 0x25a2u;
        if (off == kIOPCIConfigSubSystemVendorID) return 0x1462u;
        if (off == kIOPCIConfigSubSystemID) return 0x1514u;
        return 0u;
    }
    bool setMemoryEnable(bool) override { return true; }
    bool setBusMasterEnable(bool) override { return true; }
    IODeviceMemory *getDeviceMemoryWithIndex(unsigned int idx) override { return idx == 0u ? &bar0 : nullptr; }
    UInt8 getBusNumber() override { return 1u; }
};

// ---------------------------------------------------------------------------
// Simulated GA107 610.57.04 GSP-RM + BAR0 + 3D/CE/Compute hardware
// ---------------------------------------------------------------------------
static void put32(unsigned char *p, NVU32 v)
{
    p[0] = static_cast<unsigned char>(v & 0xffu); p[1] = static_cast<unsigned char>((v >> 8) & 0xffu);
    p[2] = static_cast<unsigned char>((v >> 16) & 0xffu); p[3] = static_cast<unsigned char>((v >> 24) & 0xffu);
}
static void put64(unsigned char *p, NVGspWprU64 v) { put32(p, static_cast<NVU32>(v & 0xffffffffull)); put32(p + 4u, static_cast<NVU32>(v >> 32)); }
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

struct MasterRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session initSess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull, nextVa = 0x0010000000ull;
    NVU32 pstateMask = 0x0100u;

    MasterRmSim() { reset(); }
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
            if (fn == NV_GSP_RPC610_FN_ALLOC_MEMORY) {
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, {}));
            } else if (fn == NV_GSP_RPC610_FN_MAP_MEMORY_DMA) {
                const NVU32 flags = get32(r.data() + 32u);
                if ((flags & NV_GA107_NVOS46_DMA_OFFSET_FIXED_BIT) == 0u) {
                    const NVGspWprU64 len = static_cast<NVGspWprU64>(get32(r.data() + 24u)) |
                                            (static_cast<NVGspWprU64>(get32(r.data() + 28u)) << 32);
                    put64(r.data() + 40u, nextVa);
                    nextVa += ((len + 0xffffull) & ~0xffffull);
                }
                put32(r.data() + 48u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA) {
                put32(r.data() + 40u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                put32(r.data() + 12u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_UNLOADING_GUEST_DRIVER) {
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, {}));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_CONTROL) {
                const NVU32 cmd = get32(r.data() + 8u);
                put32(r.data() + 12u, 0u);
                unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;
                if (cmd == NV2080_CTRL_CMD_BUS_GET_PCI_INFO_610) {
                    put32(p, 0x25a210deu); put32(p + 4u, 0x15141462u); put32(p + 8u, 0xa1u); put32(p + 12u, 0x25a2u);
                } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PCI_BAR_INFO_610) {
                    put32(p, 2u);
                    put64(p + 16u, 16ull * 1024ull * 1024ull);
                    put64(p + 40u, 4096ull * 1024ull * 1024ull);
                } else if (cmd == NV2080_CTRL_CMD_BUS_GET_INFO_V2_610) {
                    put32(p, 5u);
                    for (NVU32 i = 0u; i < 5u; ++i) {
                        const NVU32 idx = get32(p + 4u + i * 8u);
                        NVU32 val = 0u;
                        if (idx == NV_GA107_BUS_INFO_IDX_TYPE) val = 2u;
                        else if (idx == NV_GA107_BUS_INFO_IDX_PCIE_GPU_LINK_CAPS) val = 4u | (8u << 4);
                        else if (idx == NV_GA107_BUS_INFO_IDX_PCIE_GPU_LINK_CTRL_STATUS) val = (4u | (8u << 4)) << 16;
                        put32(p + 8u + i * 8u, val);
                    }
                } else if (cmd == NV2080_CTRL_CMD_PERF_GET_CURRENT_PSTATE_610) {
                    put32(p, pstateMask);
                } else if (cmd == NV2080_CTRL_CMD_PERF_BOOST_610) {
                    pstateMask = ((get32(p) & 0x3u) == NV_GA107_PERF_BOOST_CMD_TO_MAX) ? 0x0001u : 0x0100u;
                } else if (cmd == NV2080_CTRL_CMD_THERMAL_SYSTEM_EXECUTE_V2_610) {
                    for (NVU32 i = 0u; i < 4u; ++i) {
                        unsigned char *ins = p + 24u + i * 44u;
                        const NVU32 op = get32(ins + 8u);
                        put32(ins, 0u); put32(ins + 4u, 1u);
                        if (op == NV_GA107_THERMAL_OP_SENSORS_AVAILABLE) put32(ins + 12u, 2u);
                        else if (op == NV_GA107_THERMAL_OP_SENSOR_TARGET) put32(ins + 16u, NV_GA107_THERMAL_TARGET_GPU);
                        else if (op == NV_GA107_THERMAL_OP_SENSOR_READING_RANGE) { put32(ins + 16u, 0u); put32(ins + 20u, 105u); }
                        else if (op == NV_GA107_THERMAL_OP_SENSOR_READING) put32(ins + 16u, 54u);
                    }
                    put32(p + 16u, 4u);
                } else if (cmd == NV906F_CTRL_CMD_GET_MMU_FAULT_INFO_610) {
                    put32(p + 0u, 0x00000010u); put32(p + 4u, 0x00080000u);
                    put32(p + 8u, 2u); std::memcpy(p + 12u, "FAULT_PDE", 10u);
                }
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            }
        }
    }
    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<MasterRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<MasterRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<MasterRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

struct MasterHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u, targetPayload = 0u, doorbells = 0u;
    bool stall = false, autoRetire = true;
    NVGspWprU64 now = 500000ull;

    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<MasterHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<MasterHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        auto &s = *static_cast<MasterHwSim *>(c);
        if (n == NV_CE_SUBMIT610_FENCED_COPY_DWORDS) s.targetPayload = dw[17];
        else if (n == NV_C7C0_FENCED_INIT_PUSH_DWORDS) s.targetPayload = dw[20];
        else if (n == NV_C7C0_QMD_DISPATCH_PUSH_DWORDS) s.targetPayload = dw[11];
        else if (n >= 7u) s.targetPayload = dw[n - 2u];
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<MasterHwSim *>(c);
        if (s.autoRetire && !s.stall) { s.sem = s.targetPayload; s.gpGet = s.gpPut; }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *c, NVU32, NVU32) { ++static_cast<MasterHwSim *>(c)->doorbells; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<MasterHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<MasterHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

struct MasterBar0Sim {
    NVU32 leaf0 = 0x5u;
    static NVU32 rd(void *c, NVU32 reg, NVU32 *v)
    {
        auto &b = *static_cast<MasterBar0Sim *>(c);
        if (reg == NV_GA107_PMC_BOOT_0_REG) *v = 0x177000a1u;
        else if (reg == NV_GA107_CPU_INTR_TOP0) *v = 0x1u;
        else if (reg == NV_GA107_CPU_INTR_LEAF_BASE) *v = b.leaf0;
        else if (reg == NV_PGSP_FALCON_MAILBOX0_REG) *v = NV_GSP_LIBOS_PROCESSOR_SUSPENDED_BIT;
        else *v = 0u;
        return 0u;
    }
    static NVU32 wr(void *c, NVU32 reg, NVU32 v)
    {
        auto &b = *static_cast<MasterBar0Sim *>(c);
        if (reg == NV_GA107_CPU_INTR_LEAF_BASE) b.leaf0 &= ~v;
        return 0u;
    }
    NVGa107IntrIo610 io() { return {rd, wr, this, true}; }
};

static NVGa107UcStatus shellTransport(void *c, NVU32 sel, const void *inB, NVU32 inN, void *outB, NVU32 outN)
{
    auto *sess = static_cast<NVGa107UserClientSession *>(c);
    IOExternalMethodArguments a = {};
    a.version = 1u; a.selector = sel;
    a.structureInput = inB; a.structureInputSize = inN;
    a.structureOutput = outB; a.structureOutputSize = outN;
    const IOReturn kr = sess->externalMethod(sel, &a);
    if (kr == kIOReturnSuccess) return NV_GA107_UC_OK;
    if (kr == kIOReturnNotPermitted) return NV_GA107_UC_ERR_DISABLED;
    if (kr == kIOReturnUnsupported) return NV_GA107_UC_ERR_SELECTOR;
    if (kr == kIOReturnBadArgument) return NV_GA107_UC_ERR_ARGUMENT;
    return NV_GA107_UC_ERR_RUNTIME;
}

static void setupChannels(NVGa107GpuRuntime610 *rt, const NVGspRpc610Session &sess,
                          NVAmpere3dChannelState610 *ch3d, NVGspCeSubmitState610 *st3d)
{
    nvGa107RuntimeInit610(rt, &sess, 0xcaf00010u);
    rt->coreReady = rt->virtualMemAllocated = true;
    rt->core.hClient = 0xc1d00001u; rt->core.hDevice = 0xc1d00002u; rt->core.hSubdevice = 0xc1d00003u;
    rt->core.rootAllocated = rt->core.deviceAllocated = rt->core.subdeviceAllocated = true;
    rt->ceChannel.hClient = rt->core.hClient; rt->ceChannel.hChannel = 0xcaf00022u; rt->ceChannel.hCopyEngine = 0xcaf00023u;
    rt->ceChannel.channelAllocated = rt->ceChannel.copyEngineAllocated = true;
    rt->ceChannel.channelBound = rt->ceChannel.channelScheduled = rt->ceChannel.workSubmitTokenReady = true;
    rt->ceChannel.gpFifoEntries = 64u; rt->ceChannel.workSubmitToken = 0x501u; rt->ceChannel.readiness.submitReady = true;
    rt->ceChannelReady = true; nvGspCeSubmitStateInit610(&rt->ceSubmit, 1000ull);

    rt->computeChannel.hClient = rt->core.hClient; rt->computeChannel.hComputeTsg = 0xcaf00031u;
    rt->computeChannel.hChannel = 0xcaf00032u; rt->computeChannel.hComputeObj = 0xcaf00033u;
    rt->computeChannel.tsgAllocated = rt->computeChannel.channelAllocated = rt->computeChannel.computeObjAllocated = true;
    rt->computeChannel.channelBound = rt->computeChannel.channelScheduled = rt->computeChannel.workSubmitTokenReady = true;
    rt->computeChannel.gpFifoEntries = 64u; rt->computeChannel.workSubmitToken = 0x502u; rt->computeChannel.readiness.submitReady = true;
    rt->computeChannelReady = true; nvGspCeSubmitStateInit610(&rt->computeSubmit, 1000ull);

    *ch3d = {};
    ch3d->hClient = rt->core.hClient; ch3d->h3dTsg = 0xcaf00041u; ch3d->hChannel = 0xcaf00042u; ch3d->h3dObj = 0xcaf00043u;
    ch3d->tsgAllocated = ch3d->channelAllocated = ch3d->obj3dAllocated = true;
    ch3d->channelBound = ch3d->channelScheduled = ch3d->workSubmitTokenReady = true;
    ch3d->gpFifoEntries = 64u; ch3d->workSubmitToken = 0x503u; ch3d->readiness.submitReady = true;
    nvGspCeSubmitStateInit610(st3d, 1000ull);
}

int main()
{
    gIokit.reset();
    MasterPci pci;
    MasterRmSim rm;
    MasterBar0Sim bar0;
    MasterHwSim ceHw, compHw, gr3dHw;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto ucWs = std::make_unique<NVGa107UcBridgeWorkspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    auto vram = std::make_unique<NVGa107VramAllocator610>();
    auto gpuVa = std::make_unique<NVGa107GpuVaAllocator610>();
    NVGa107UcExtState610 extState = {};
    NVAmpere3dChannelState610 ch3d = {};
    NVGspCeSubmitState610 st3d = {};
    setupChannels(rt.get(), rm.initSess, &ch3d, &st3d);

    const auto rmIo = rm.io(); const auto rmTiming = rm.timing(); const auto rmBudget = MasterRmSim::budget();
    const auto bar0Io = bar0.io();
    const auto ceIo = ceHw.io(); const auto compIo = compHw.io(); const auto gr3dIo = gr3dHw.io();
    const auto ceTiming = ceHw.timing(); const auto compTiming = compHw.timing(); const auto gr3dTiming = gr3dHw.timing();
    const auto hwBudget = MasterHwSim::budget();

    // Stage 1: Apple IOService PCIe attach + BAR0 map + runtime activate + IRQ ack!
    NVGa107ServiceCore svc;
    const NVU32 leafMasks[NV_GA107_CPU_INTR_LEAF_COUNT] = {0x5u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};
    NVGa107IntrSnapshot610 irqSnap = {};
    checkBool("Stage 1: IOService attaches GA107 PCI, maps 16 MiB BAR0, activates LIVE, & acks MSI IRQ",
              svc.attachPciAndMapBar0(&pci) &&
              svc.activateRuntime(rt.get(), &bar0Io, 0x1u, leafMasks) == NV_LIFE610_OK &&
              svc.handleInterrupt(rt.get(), &bar0Io, &irqSnap) == NV_LIFE610_OK &&
              irqSnap.totalPendingBits == 2u && svc.canAcceptUserClient(rt.get()));

    // Stage 2: Bus/PCIe/4 GiB ReBAR1 discovery + 40-bit fixed GPU VA + GDDR6 VRAM pool init!
    NVGa107BusPciInfo610 busPci = {};
    NVGa107BusBarTopology610 busBar = {};
    NVGa107PcieLinkInfo610 pcieLink = {};
    NVGspStaticInfo610 sInfo = {};
    sInfo.fbLength = 0x100000000ull; sInfo.numFbRegions = 1u;
    sInfo.fbRegions[0] = {0x00100000ull, 0xefffffffull, 100u, 1u, true, true, false};
    checkBool("Stage 2: Bus/BAR/PCIe Gen4 x8 discovery + 4 GiB ReBAR1 + 40-bit VA + GDDR6 VRAM init",
              nvGa107QueryBusPciInfo610(&rt->session, &rt->core, &rmIo, &rmTiming, &rmBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &busPci) == NV_GSP_RM610_OK &&
              nvGa107QueryBusBarInfo610(&rt->session, &rt->core, &rmIo, &rmTiming, &rmBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &busBar) == NV_GSP_RM610_OK &&
              nvGa107QueryPcieLinkInfo610(&rt->session, &rt->core, &rmIo, &rmTiming, &rmBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &pcieLink) == NV_GSP_RM610_OK &&
              busBar.resizableBar1 && pcieLink.curLinkSpeedGen == 4u && pcieLink.curLinkWidthLanes == 8u &&
              nvGa107VramInitFromStaticInfo610(vram.get(), &sInfo) == NV_VRAM610_OK &&
              nvGa107GpuVaInit610(gpuVa.get()) == NV_GPUVA610_OK);

    // Stage 3: Fixed 40-bit SHADER zone MAP_MEMORY_DMA verification!
    const NVGspWprU64 pagePhys[1] = {0x0000000180000000ull};
    const NVGspAllocMemoryList610Input fixedAlloc = {
        rt->core.hClient, rt->core.hDevice, 0xcaf09901u, NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM,
        nvGspMakeOs02Flags610(false, false, NV_GSP_OS02_COH_CACHED), 0u, 0u, 0x10000ull, pagePhys, 1u
    };
    NVGspMapToGpuVaResult610 fixedMap = {};
    NVGspRmTeardown610Result fixedTd = {};
    const bool fixedMapOk = nvGa107AllocAndMapFixedGpuVa610(
        gpuVa.get(), NV_GPUVA_ZONE_SHADER, 0x10000ull, NV_GA107_NVOS46_ACCESS_RO,
        NV_GA107_NVOS46_PAGE_SIZE_DEFAULT, &rt->session, &rmIo, &rmTiming, &rmBudget,
        rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
        ws->reqBuf, sizeof(ws->reqBuf), ws.get(), &fixedAlloc, rt->hVirtualMem, &fixedMap) == NV_GSP_RM610_OK;
    const NVGspWprU64 mappedVa = fixedMap.mapping.gpuVa;
    checkBool("Stage 3: 40-bit fixed-VA SHADER zone mapping & reverse unmap/free leaves 0 VA leaked",
              fixedMapOk && mappedVa == NV_GA107_GPUVA_SHADER_BASE &&
              nvGspUnmapAndFreeMemory610(&rt->session, &rmIo, &rmTiming, &rmBudget, rm.shared.data(),
                                         static_cast<NVU32>(rm.shared.size()), ws.get(), &fixedMap.mapping, 0u, &fixedTd) == NV_GSP_RM610_OK &&
              nvGa107GpuVaFree610(gpuVa.get(), mappedVa) == NV_GPUVA610_OK &&
              gpuVa->allocatedBytes == 0ull);

    // Stage 4: Bind Full 18-selector UserClient dispatch context + open Admin IOUserClientSession!
    const NVGa107SharedSinkTarget610 intelSink = {
        0x0000000280000000ull, 8ull * 1024ull * 1024ull,
        1920u, 1080u, 1920u * 4u, 4u, 0xabcdef1234567890ull, 1u, true
    };
    NVGa107UcFullDispatchContext610 fullCtx = {};
    fullCtx.ext.base = {rt.get(), &rmIo, &rmTiming, &rmBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                        ws.get(), &ceIo, &ceTiming, &compIo, &compTiming, &hwBudget, true};
    fullCtx.ext.extState = &extState; fullCtx.ext.vram = vram.get();
    fullCtx.ext.gr3dChannel = &ch3d; fullCtx.ext.gr3dSubmit = &st3d;
    fullCtx.ext.gr3dIo = &gr3dIo; fullCtx.ext.gr3dTiming = &gr3dTiming;
    fullCtx.ext.kernelIntelSink = &intelSink;
    fullCtx.mutableGr3dChannel = &ch3d;

    // Non-admin read-only probe first!
    {
        gIokit.grantAdmin = false;
        auto roSess = std::make_unique<NVGa107UserClientSession>();
        roSess->initWithTask(&gUserTaskObj, &gUserTaskObj, 0u);
        roSess->bindProvider(&pci, &fullCtx, ucWs.get());
        const NVGa107Client roClient({shellTransport, roSess.get()});
        NVGa107UcTelemetryOut tel = {};
        checkBool("Stage 4: Non-admin IOUserClient reads telemetry (P8, 54 C) & is blocked on boostToMax",
                  roClient.queryTelemetry(&tel) == NV_GA107_UC_OK && tel.currentPstateLevel == 8u &&
                  tel.gpuTempC == 54 && roClient.boostToMax(true, 60u) == NV_GA107_UC_ERR_DISABLED);
        roSess->releaseSession();
    }

    // Admin IOUserClientSession driving NV3050MetalDevice across ALL 3 engines!
    gIokit.grantAdmin = true;
    auto adminSess = std::make_unique<NVGa107UserClientSession>();
    checkBool("Stage 5: Admin IOUserClientSession initializes & binds provider cleanly",
              adminSess->initWithTask(&gUserTaskObj, &gUserTaskObj, 0u) &&
              adminSess->bindProvider(&pci, &fullCtx, ucWs.get()));

    const NVGa107Client client({shellTransport, adminSess.get()});

    // Allocate 9 host DMA slots via real IOKit IOUserClient (slots 0..8)!
    NVGa107UcRegisterBufferOut hostSlots[9] = {};
    bool hostAllocOk = true;
    for (int i = 0; i < 9; ++i) {
        if (client.allocateHostBuffer(8192ull, (NV_GSP_OS02_COH_CACHED << 2), &hostSlots[i]) != NV_GA107_UC_OK)
            hostAllocOk = false;
    }
    checkBool("Stage 6: Admin allocates 9 host DMA slots (SPH/TIC/TSC/CBs/VB/IB/Push/Fence) via IOUserClient",
              hostAllocOk && gIokit.liveBuffers == 9 && gIokit.liveDmaCmds == 9);

    // Map TIC & TSC host slots to userspace via clientMemoryForType!
    IOOptionBits mapOpts = 0u;
    IOMemoryDescriptor *ticDesc = nullptr, *tscDesc = nullptr;
    checkBool("Stage 7: clientMemoryForType maps host TIC/TSC pool descriptors to userspace",
              adminSess->clientMemoryForType(hostSlots[1].slot, &mapOpts, &ticDesc) == kIOReturnSuccess &&
              adminSess->clientMemoryForType(hostSlots[2].slot, &mapOpts, &tscDesc) == kIOReturnSuccess &&
              ticDesc != nullptr && tscDesc != nullptr);
    auto *ticCpu = adminSess->bridge().slotCpuBytes(hostSlots[1].slot);
    auto *tscCpu = adminSess->bridge().slotCpuBytes(hostSlots[2].slot);

    // Stage 8: Initialize NV3050MetalDevice + boost to P0 + allocate GDDR6 RT0 & ZT + TIC/TSC!
    NV3050MetalDevice dev;
    checkBool("Stage 8: NV3050MetalDevice initializes & boosts GA107 P8 -> P0",
              dev.initialize(client, hostSlots[1].slot, ticCpu, 64u, hostSlots[2].slot, tscCpu, 32u,
                             hostSlots[7].slot, hostSlots[8].slot) &&
              dev.beginWorkloadBoost(120u) == NV_GA107_UC_OK && rm.pstateMask == 0x0001u);

    auto rt0 = dev.createRenderTargetBgra8(1920u, 1080u, true);
    auto zt0 = dev.createDepthTargetZf32(1920u, 1080u);
    auto samp0 = dev.createLinearSampler(NV_C597_SAMP_ANISO_16X, true);
    checkBool("Stage 9: MetalDevice allocates GDDR6 RT0 + ZT + writes live 32B clc597tex TIC & 16x TSC",
              rt0.valid && zt0.valid && samp0.valid && vram->allocatedBytes >= 15ull * 1024ull * 1024ull);

    // Stage 10: StagingRing + Blit (0xC7B5) + Compute (0xC7C0) + 3D Textured Pass (0xC797) + PRIME!
    NV3050StagingRing ring;
    NVU32 stgOff = 0u; unsigned char *stgPtr = nullptr;
    NVGa107UcSubmitOut subOut = {};
    NVGa107UcOffloadOut offOut = {};
    NV3050BlitEncoder blit(&dev);
    NV3050ComputeEncoder comp(&dev);
    NVU32 mvp[16] = {}; mvp[0] = mvp[5] = mvp[10] = mvp[15] = 0x3f800000u;
    NV3050RenderPassEncoder enc(&dev);
    enc.setRenderTarget(rt0).setDepthTarget(zt0, true, true).setBlendAndCull(true, true)
       .setShaders(hostSlots[0].slot, 0x40u, 32u, 0x400u, 48u)
       .setConstantBuffers(hostSlots[3].slot, 256u, hostSlots[4].slot, 256u)
       .setUniformMatrix4x4(mvp)
       .setGeometry(hostSlots[5].slot, 32u, hostSlots[6].slot, NV_C797_INDEX_SIZE_U16);
    checkBool("Stage 10: All 3 Ampere engines (Blit 0xC7B5 + Compute 0xC7C0 + 3D 0xC797) + PRIME succeed",
              ring.init(hostSlots[5].slot, adminSess->bridge().slotCpuBytes(hostSlots[5].slot), 4096u) &&
              ring.allocate(256u, 256u, &stgOff, &stgPtr) &&
              blit.copyBuffer(hostSlots[5].slot, 0ull, hostSlots[6].slot, 0ull, 256u, &subOut) == NV_GA107_UC_OK &&
              comp.initializeContext(0x0002000000ull, 0x0003000000ull, 0x0004000000ull, 65536ull,
                                     16u, NV_C7C0_SPA_VERSION_GA107_SM86, &subOut) == NV_GA107_UC_OK &&
              comp.dispatchQmd(hostSlots[3].slot, 0ull, &subOut) == NV_GA107_UC_OK &&
              enc.drawIndexedAndCommit(NV_C797_BEGIN_OP_TRIANGLES, 0u, 36u, &subOut) == NV_GA107_UC_OK &&
              enc.presentToIntel(rt0.backing.slot, 1ull, &offOut) == NV_GA107_UC_OK &&
              offOut.intelFlipAuthorized == 1u);

    // Stage 11: Extended 3D MRT/Stencil/MSAA + GPU Timestamp/Occlusion/Conditional Query stream composition!
    NVAmpere3dStream610 advStream = {};
    nvAmpere3dStreamReset(&advStream);
    const NVAmpere3dColorTarget mrt2[2] = {
        {rt0.backing.gpuVa, 1920u, 1080u, 1920u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8},
        {zt0.backing.gpuVa, 1920u, 1080u, 1920u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8}
    };
    const NVAmpere3dStencilState610 stencil = {
        true, NV_C797_STENCIL_OP_KEEP, NV_C797_STENCIL_OP_KEEP, NV_C797_STENCIL_OP_REPLACE,
        NV_C797_DEPTH_FUNC_ALWAYS, 1u, 0xffu, 0xffu, false, 0u, 0u, 0u, 0u
    };
    const NVAmpereQueryReport16B qStart = {0u, 0u, 1000u, 0u}, qEnd = {50000u, 0u, 4201000u, 0u};
    NVGspWprU64 gpuMsNs = 0ull;
    checkBool("Stage 11: Extended 3D (MRT2 + Stencil + 4x MSAA + Timestamp + Occlusion + Conditional) composes cleanly",
              nvAmpere3dEmitTimestampReport(&advStream, 0x001200000000ull, 1u, false) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitMrtColorTargets(&advStream, mrt2, 2u) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitColorWriteMask(&advStream, 0u, true, true, true, true) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitStencilState(&advStream, &stencil) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitAntiAliasMode(&advStream, NV_C797_AA_MODE_2X2) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitBeginOcclusionQuery(&advStream, true) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitRenderEnable(&advStream, NV_C797_RENDER_ENABLE_CONDITIONAL, 0x001200000020ull) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitEndOcclusionQuery(&advStream, 0x001200000010ull, true) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitTimestampReport(&advStream, 0x001200000030ull, 2u, true) == NV_GSP_RM610_OK &&
              nvAmpereComputeGpuElapsedNs(&qStart, &qEnd, &gpuMsNs) && gpuMsNs == 4200000ull);

    // Stage 12: Triple-buffered async GPU-to-GPU PRIME Swapchain (3 back-to-back frames, 0 CPU stalls)!
    MasterHwSim sc3dHw, scCeHw;
    sc3dHw.autoRetire = scCeHw.autoRetire = false;
    const auto sc3dIo = sc3dHw.io(), scCeIo = scCeHw.io();
    const auto sc3dT = sc3dHw.timing(), scCeT = scCeHw.timing();
    NVGa107SwapchainConfig610 scCfg = {};
    scCfg.width = 1920u; scCfg.height = 1080u; scCfg.strideBytes = 1920u * 4u;
    scCfg.colorFormat = NV_C797_COLOR_FORMAT_A8R8G8B8;
    scCfg.renderSemGpuVa = 0x0020000000ull; scCfg.presentSemGpuVa = 0x0020000010ull;
    scCfg.gpFifoEntries3d = 16u; scCfg.workSubmitToken3d = 0x503u;
    scCfg.gpFifoEntriesCe = 16u; scCfg.workSubmitTokenCe = 0x501u;
    scCfg.intelSink = intelSink;
    for (NVU32 i = 0u; i < 3u; ++i) {
        scCfg.buffers[i] = {0x0030000000ull + i * 0x01000000ull, 0x0021000000ull + i * 0x1000ull, i * 0x1000u,
                            0x0022000000ull + i * 0x1000ull, i * 0x1000u, 0ull, false};
    }
    NVGa107PrimeSwapchain610 sc = {};
    NVAmpereTexturedRenderPass610 scPass = {};
    scPass.depthFunc = NV_C797_DEPTH_FUNC_LEQUAL;
    scPass.blendSrcCoeff = NV_C797_BLEND_COEFF_ONE; scPass.blendDstCoeff = NV_C797_BLEND_COEFF_ZERO;
    scPass.frontFace = NV_C797_FRONT_FACE_CCW; scPass.cullFace = NV_C797_CULL_FACE_BACK;
    scPass.vs = {NV_C797_STAGE_VERTEX_B, true, 0x0013000040ull, 32u, NV_C797_BIND_GROUP_VERTEX, 0u};
    scPass.ps = {NV_C797_STAGE_PIXEL, true, 0x0013001080ull, 48u, NV_C797_BIND_GROUP_PIXEL, 0u};
    scPass.ticPoolGpuVa = 0x0014000000ull; scPass.ticMaxIndex = 16u;
    scPass.tscPoolGpuVa = 0x0014010000ull; scPass.tscMaxIndex = 16u;
    scPass.vbGpuVa = 0x0016000000ull; scPass.vbBytes = 4096ull; scPass.vbStrideBytes = 32u;
    scPass.attrCount = 1u; scPass.attrs[0] = {0u, 0u, 0u, NV_C797_ATTR_WIDTH_R32G32B32, NV_C797_ATTR_NUM_FLOAT};
    scPass.ibGpuVa = 0x0017000000ull; scPass.ibBytes = 1024ull; scPass.indexSizeCode = NV_C797_INDEX_SIZE_U16;
    scPass.primitiveOp = NV_C797_BEGIN_OP_TRIANGLES; scPass.indexCount = 36u;

    nvGa107PrimeSwapchainInit610(&sc, &scCfg);
    bool pipeOk = true;
    for (NVU32 f = 0u; f < 3u; ++f) {
        NVU32 idx = 0u; NVGa107SwapchainPresentReport610 rep = {};
        if (nvGa107PrimeSwapchainAcquire610(&sc, &sc3dIo, &scCeIo, &scCeT, &hwBudget, &idx) != NV_SWAP610_OK ||
            nvGa107PrimeSwapchainSubmitFrame610(&sc, idx, &scPass, &sc3dIo, &sc3dT, &scCeIo, &scCeT, &rep) != NV_SWAP610_OK)
            pipeOk = false;
    }
    sc3dHw.sem = 3u; scCeHw.sem = 3u;
    checkBool("Stage 12: Triple-buffered async PRIME swapchain pipelines 3 frames (0 stalls) & drains cleanly",
              pipeOk && sc.cpuWaitStalls == 0u &&
              nvGa107PrimeSwapchainDrain610(&sc, &sc3dIo, &scCeIo, &scCeT, &hwBudget) == NV_SWAP610_OK &&
              sc.framesPresented == 3u && sc.highestRetiredPresentFrameId == 3ull);

    // Stage 13: Live 3D GPU hang -> quarantine -> RC recovery -> FAULT_PDE readout + VRAM unquarantine!
    gr3dHw.stall = true;
    const auto hangSt = enc.drawIndexedAndCommit(NV_C797_BEGIN_OP_TRIANGLES, 0u, 36u, &subOut);
    gr3dHw.stall = false;
    NVGa107UcRecoverChannelOut recOut = {};
    checkBool("Stage 13: Live 3D hang quarantines RT0 -> recoverFrom3dHang captures FAULT_PDE & lifts quarantine",
              hangSt == NV_GA107_UC_ERR_RUNTIME && st3d.faulted &&
              dev.destroyTexture(&rt0) == NV_GA107_UC_ERR_RUNTIME && vram->quarantinedBytes > 0ull &&
              dev.recoverFrom3dHang(&recOut) == NV_GA107_UC_OK &&
              recOut.hardwareEvicted == 1u && recOut.bufferQuarantineCleared == 1u &&
              std::strcmp(recOut.mmuFaultString, "FAULT_PDE") == 0 &&
              vram->quarantinedBytes == 0ull);

    // Stage 14: Destroy textures, clear boost, release client memory maps, close UserClient!
    checkBool("Stage 14: Post-recovery texture free returns 100% GDDR6 VRAM & clears boost back to P8",
              dev.destroyTexture(&rt0) == NV_GA107_UC_OK &&
              dev.destroyTexture(&zt0) == NV_GA107_UC_OK &&
              vram->allocatedBytes == 0ull && vram->quarantinedBytes == 0ull &&
              dev.endWorkloadBoost() == NV_GA107_UC_OK && rm.pstateMask == 0x0100u);

    ticDesc->release();
    tscDesc->release();
    NVGa107RuntimeTeardownReport610 ucTd = {};
    checkBool("Stage 15: IOUserClientSession::closeClient & releaseSession free all 9 host DMA objects",
              adminSess->closeClient(&ucTd) == kIOReturnSuccess &&
              (adminSess->releaseSession(), true) &&
              gIokit.liveBuffers == 0 && gIokit.liveDmaCmds == 0 && gIokit.activeDmaBindings == 0);

    // Stage 16: macOS S3 Sleep -> Wake -> Final Detach with ZERO leaked resources!
    rm.reset(); setupChannels(rt.get(), rm.initSess, &ch3d, &st3d);
    const NVGa107QuiesceBudget610 qBudget = {100u, 1000u, 16u, 10000000ull};
    NVGa107BootObligations bootOb = {};
    bootOb.retainWprReferencedBacking = bootOb.retainLibosList =
        bootOb.retainLibosReferencedBacking = bootOb.retainQueueBacking = true;
    NVGa107QuiesceResult610 qRes = {};
    NVGa107LifecycleStatus610 pmSt = NV_LIFE610_ERR_STATE;
    checkBool("Stage 16: macOS S3 sleep quiesces GPU cleanly into SUSPENDED_CLEAN",
              svc.handleSetPowerState(NV_GA107_PM_STATE_SLEEP, rt.get(), &ch3d, &st3d,
                                      &rmIo, &rmTiming, &rmBudget, &bar0Io, &qBudget,
                                      rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                      ws.get(), &bootOb, &qRes, &pmSt) == kIOPMAckImplied &&
              pmSt == NV_LIFE610_OK && svc.powerState() == NV_DRV_STATE_SUSPENDED_CLEAN &&
              qRes.gspBootBackingReleaseAuthorized);

    rm.reset(); setupChannels(rt.get(), rm.initSess, &ch3d, &st3d);
    checkBool("Stage 17: macOS Wake resumes GPU cleanly back to LIVE",
              svc.handleSetPowerState(NV_GA107_PM_STATE_ON, rt.get(), nullptr, nullptr,
                                      &rmIo, &rmTiming, &rmBudget, &bar0Io, &qBudget,
                                      rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                      ws.get(), &bootOb, &qRes, &pmSt) == kIOPMAckImplied &&
              pmSt == NV_LIFE610_OK && svc.powerState() == NV_DRV_STATE_LIVE &&
              svc.lifecycle().resumeCount == 1u);

    svc.detachAndRelease();
    checkBool("Stage 18: Final IOService detach leaves 0 locks, 0 BAR0 maps, balanced locks & PCI retains",
              gIokit.liveLocks == 0 && gIokit.liveMaps == 0 && gIokit.liveBuffers == 0 &&
              gIokit.liveDmaCmds == 0 && gIokit.activeDmaBindings == 0 &&
              gIokit.lockOps == gIokit.unlockOps && gIokit.pciRetains == gIokit.pciReleases);

    // Stage 19-20: Verify clean zero-leak accounting across VRAM and GPU VA pools.
    checkBool("Stage 19: GDDR6 VRAM pool ends at 0 allocated & 0 quarantined bytes",
              vram->allocatedBytes == 0ull && vram->quarantinedBytes == 0ull);
    checkBool("Stage 20: 40-bit GPU VA pool ends at 0 allocated, 0 quarantined, & 3 intact zones",
              gpuVa->allocatedBytes == 0ull && gpuVa->quarantinedBytes == 0ull && gpuVa->blockCount == 3u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
