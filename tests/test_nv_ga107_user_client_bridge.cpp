// SPDX-License-Identifier: MIT
// Executable host-mock runtime verification of the REAL shipping IOKit
// NVGa107UserClientBridge (in phase0-kext/NVGa107MappedDma.hpp) paired with
// NVGa107UserClientTransport.hpp, NVGa107GpuRuntime610.hpp, and stateful
// tests/kextshim/ mocks (IOBufferMemoryDescriptor, IOMapper, IODMACommand,
// IOPCIDevice):
//   - SEL_REGISTER_BUFFER (contiguous NVGa107MappedDma + multi-batch >32
//     segments noncontiguous NVGa107PagedDma) with zero-leak rollback on GSP
//     MAP_MEMORY_DMA failure
//   - retainBufferForClientMap (IOUserClient::clientMemoryForType refcount pin)
//   - kIODirectionOut pre-sync + kIODirectionIn post-sync around COPY_BUFFERS,
//     INIT_COMPUTE, and DISPATCH_COMPUTE
//   - SEL_UNREGISTER_BUFFER refusing quarantined slots while freeing clean ones
//   - closeClientAndTeardown releasing clean IOKit DMA allocations immediately
//     while keeping quarantined DMA buffers pinned (zero DMA use-after-free!).

#if defined(_MSC_VER) && !defined(__clang__)
#ifndef __attribute__
#define __attribute__(x)
#endif
#endif

#include "NVGa107MappedDma.hpp"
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
// Stateful in-memory IOKit shim implementation (matches tests/kextshim/)
// ---------------------------------------------------------------------------
task_t kernel_task = nullptr;

struct UcIokitMockState {
    int liveBuffers = 0;
    int liveMappers = 0;
    int liveDmaCommands = 0;
    int activeDmaBindings = 0;
    int syncOutCalls = 0;
    int syncInCalls = 0;
    int genSegmentsCalls = 0;
    bool injectMultiBatchPaged = true;
    UInt64 nextIova = 0x100000000ull;

    void reset() { *this = {}; }
};

static UcIokitMockState gMock;

class MockPciDevice : public IOPCIDevice {};

class MockMapper : public IOMapper {
public:
    MockMapper() { ++gMock.liveMappers; }
    ~MockMapper() override { --gMock.liveMappers; }
    void release() const override { delete this; }
};

class MockBufferDesc : public IOBufferMemoryDescriptor {
public:
    std::vector<UInt8> storage;
    vm_size_t len;
    mutable int refCount = 1;
    MockBufferDesc(vm_size_t bytes) : storage(bytes, 0), len(bytes) { ++gMock.liveBuffers; }
    ~MockBufferDesc() override { --gMock.liveBuffers; }
    void retain() const override { ++refCount; }
    void release() const override { if (--refCount == 0) delete this; }
    void *getBytesNoCopy() override { return storage.empty() ? nullptr : storage.data(); }
    vm_size_t getCapacity() const override { return len; }
    IOByteCount getLength() const override { return len; }
};

class MockDmaCommand : public IODMACommand {
public:
    UInt32 align;
    const IOMemoryDescriptor *bound = nullptr;
    std::vector<Segment64> segs;

    MockDmaCommand(UInt32 al) : align(al) { ++gMock.liveDmaCommands; }
    ~MockDmaCommand() override { --gMock.liveDmaCommands; }
    void release() const override { delete this; }

    IOReturn setMemoryDescriptor(const IOMemoryDescriptor *mem, bool) override
    {
        bound = mem;
        ++gMock.activeDmaBindings;
        const UInt64 bytes = mem->getLength();
        segs.clear();
        if (gMock.injectMultiBatchPaged && bytes >= 40u * 4096u) {
            const UInt64 pages = bytes / 4096u;
            for (UInt64 i = 0; i < pages; ++i) {
                segs.push_back({gMock.nextIova, 4096u});
                gMock.nextIova += 0x3000ull;
            }
            gMock.nextIova += 0x20000ull;
        } else {
            const UInt64 a = align ? align : 1u;
            UInt64 iova = (gMock.nextIova + a - 1ull) & ~(a - 1ull);
            gMock.nextIova = iova + ((bytes + 4095ull) & ~4095ull) + 0x20000ull;
            segs.push_back({iova, bytes});
        }
        return kIOReturnSuccess;
    }

    IOReturn clearMemoryDescriptor(bool) override
    {
        if (bound) {
            bound = nullptr;
            --gMock.activeDmaBindings;
        }
        return kIOReturnSuccess;
    }

    IOReturn gen64IOVMSegments(UInt64 *offset, Segment64 *outSegs, UInt32 *numSegments) override
    {
        ++gMock.genSegmentsCalls;
        if (!bound || !offset || !outSegs || !numSegments || !*numSegments)
            return kIOReturnBadArgument;
        UInt64 cursor = 0;
        UInt32 produced = 0;
        for (const auto &seg : segs) {
            if (cursor < *offset) { cursor += seg.fLength; continue; }
            if (produced >= *numSegments) break;
            outSegs[produced++] = seg;
            *offset += seg.fLength;
            cursor += seg.fLength;
        }
        *numSegments = produced;
        return kIOReturnSuccess;
    }

    IOReturn synchronize(IOOptionBits options) override
    {
        if (options == kIODirectionOut) ++gMock.syncOutCalls;
        else if (options == kIODirectionIn) ++gMock.syncInCalls;
        return kIOReturnSuccess;
    }
};

// Linker stubs for shim base virtuals.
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
void IOService::free(void) {}
IOService *IOService::probe(IOService *, SInt32 *) { return this; }
bool IOService::start(IOService *) { return true; }
void IOService::stop(IOService *) {}
void IOService::registerService(IOOptionBits) {}
bool IOService::attach(IOService *) { return true; }
void IOService::detach(IOService *) {}
IOReturn IOService::newUserClient(task_t, void *, UInt32, OSDictionary *, IOUserClient **) { return kIOReturnUnsupported; }
bool IOService::terminate(IOOptionBits) { return true; }
IOService *IOService::getProvider(void) const { return nullptr; }
IOReturn IOService::getInterruptType(int, int *) { return kIOReturnUnsupported; }
void IOService::PMinit(void) {}
void IOService::PMstop(void) {}
void IOService::joinPMtree(IOService *) {}
IOReturn IOService::registerPowerDriver(IOService *, IOPMPowerState *, unsigned long) { return kIOReturnSuccess; }
IOReturn IOService::setPowerState(unsigned long, IOService *) { return kIOReturnSuccess; }
bool IOService::open(IOService *, IOOptionBits, void *) { return true; }
void IOService::close(IOService *, IOOptionBits) {}
IOMemoryMap *IOMemoryDescriptor::map(IOOptionBits) { return nullptr; }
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
IOBufferMemoryDescriptor *IOBufferMemoryDescriptor::inTaskWithOptions(task_t, IOOptionBits, vm_size_t cap, vm_offset_t)
{
    return new MockBufferDesc(cap);
}
IOMapper *IOMapper::copyMapperForDevice(IOService *) { return new MockMapper(); }
bool IODMACommand::OutputHost64(IODMACommand *, Segment64, void *, UInt32) { return true; }
IODMACommand *IODMACommand::withSpecification(SegmentFunction, UInt8, UInt64, MappingOptions, UInt64, UInt32 al, IOMapper *, void *)
{
    return new MockDmaCommand(al);
}
IOReturn IODMACommand::setMemoryDescriptor(const IOMemoryDescriptor *, bool) { return kIOReturnUnsupported; }
IOReturn IODMACommand::clearMemoryDescriptor(bool) { return kIOReturnUnsupported; }
IOReturn IODMACommand::gen64IOVMSegments(UInt64 *, Segment64 *, UInt32 *) { return kIOReturnUnsupported; }
IOReturn IODMACommand::synchronize(IOOptionBits) { return kIOReturnUnsupported; }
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

// ---------------------------------------------------------------------------
// Simulated 610 GSP-RM + CE/Compute hardware for full UserClient bridge runs
// ---------------------------------------------------------------------------
static NVU32 get32(const unsigned char *p)
{
    return (NVU32)p[0] | ((NVU32)p[1] << 8) | ((NVU32)p[2] << 16) | ((NVU32)p[3] << 24);
}
static NVGspWprU64 get64(const unsigned char *p)
{
    return (NVGspWprU64)get32(p) | ((NVGspWprU64)get32(p + 4) << 32);
}
static void put32(unsigned char *p, NVU32 v)
{
    for (unsigned i = 0; i < 4; ++i) p[i] = static_cast<unsigned char>(v >> (8u * i));
}
static void put64(unsigned char *p, NVGspWprU64 v)
{
    put32(p, static_cast<NVU32>(v & 0xffffffffull));
    put32(p + 4, static_cast<NVU32>(v >> 32));
}

static std::vector<unsigned char> buildWire(
    NVU32 fn, NVU32 seq, NVU32 tSeq, NVU32 rpcRes, const std::vector<unsigned char> &pl)
{
    const NVU32 rpcBytes = 32u + static_cast<NVU32>(pl.size());
    const NVU32 totalBytes = 16u + rpcBytes;
    const NVU32 padded = (totalBytes + 4095u) & ~4095u;
    std::vector<unsigned char> out(padded, 0u);
    put32(out.data() + 0u, 0xc0000001u);
    put32(out.data() + 4u, 0x2510de7eu);
    put32(out.data() + 12u, tSeq);
    put32(out.data() + 16u, 0x03000000u);
    put32(out.data() + 20u, 0x43505256u);
    put32(out.data() + 24u, rpcBytes);
    put32(out.data() + 28u, fn);
    put32(out.data() + 32u, rpcRes);
    put32(out.data() + 40u, seq);
    if (!pl.empty()) std::memcpy(out.data() + 48u, pl.data(), pl.size());
    NVU32 csum = 0u;
    const NVU32 aligned = (totalBytes + 7u) & ~7u;
    for (NVU32 i = 0u; i < aligned; i += 4u) csum ^= get32(out.data() + i);
    put32(out.data() + 8u, csum);
    return out;
}

struct BridgeRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session initSess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000u;
    NVGspWprU64 nextGpuVa = 0x0000000400000000ull;
    bool failNextMapDma = false;
    NVU32 lastAllocPteCount = 0u;

    BridgeRmSim()
    {
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE;
        comp.stage = NV_GSP_COMPLETION_END;
        comp.clockCalls = 4u;
        comp.lastClockSample = 99000u;
        comp.sentRpcCount = 2u;
        comp.txWritePtr = 2u;
        comp.nextTxTransportSequence = 2u;
        comp.rxMessageCount = (layout.statusQueueBytes - 4096u) / 4096u;
        comp.rxHeaderOffset = 32u;
        comp.rxEntryOffset = 4096u;
        comp.rxReadPtr = 1u;
        comp.nextRxTransportSequence = 1u;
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
            const std::vector<unsigned char> pl(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            if (fn == NV_GSP_RPC610_FN_ALLOC_MEMORY) {
                lastAllocPteCount = get32(pl.data() + 40u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, {}));
            } else if (fn == NV_GSP_RPC610_FN_MAP_MEMORY_DMA) {
                std::vector<unsigned char> r = pl;
                if (failNextMapDma) {
                    failNextMapDma = false;
                    put32(r.data() + 48u, 0x29u);
                } else {
                    const NVGspWprU64 len = get64(pl.data() + 24u);
                    put64(r.data() + 40u, nextGpuVa);
                    nextGpuVa += ((len + 0xffffull) & ~0xffffull);
                    put32(r.data() + 48u, 0u);
                }
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA) {
                std::vector<unsigned char> r = pl;
                put32(r.data() + 40u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                std::vector<unsigned char> r = pl;
                put32(r.data() + 12u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_UNLOADING_GUEST_DRIVER) {
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, {}));
            }
        }
    }

    static NVU32 write32(void *ctx, NVU32, NVU32) { static_cast<BridgeRmSim *>(ctx)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *o) { *o = static_cast<BridgeRmSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 u) { static_cast<BridgeRmSim *>(ctx)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {100u, 8u, 32u, 2000u, 20000000ull}; }
};

struct BridgeHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u, targetPayload = 0u;
    bool stall = false;
    NVGspWprU64 now = 500000u;

    static NVU32 readUserd(void *ctx, NVU32, NVU32 *v) { *v = static_cast<BridgeHwSim *>(ctx)->gpGet; return 0u; }
    static NVU32 writeUserd(void *ctx, NVU32, NVU32 v) { static_cast<BridgeHwSim *>(ctx)->gpPut = v; return 0u; }
    static NVU32 writePush(void *ctx, NVU32, const NVU32 *dw, NVU32 n)
    {
        auto &s = *static_cast<BridgeHwSim *>(ctx);
        if (n == NV_CE_SUBMIT610_FENCED_COPY_DWORDS) s.targetPayload = dw[17];
        else if (n == NV_C7C0_FENCED_INIT_PUSH_DWORDS) s.targetPayload = dw[20];
        else if (n == NV_C7C0_QMD_DISPATCH_PUSH_DWORDS) s.targetPayload = dw[11];
        else if (n == NV_C797_CLEAR_PUSH_DWORDS) s.targetPayload = dw[31];
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *ctx, NVU32 *v)
    {
        auto &s = *static_cast<BridgeHwSim *>(ctx);
        if (!s.stall) { s.sem = s.targetPayload; s.gpGet = s.gpPut; }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *o) { *o = static_cast<BridgeHwSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 u) { static_cast<BridgeHwSim *>(ctx)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 16u, 10000000ull}; }
};

static void setupReadyRuntime(NVGa107GpuRuntime610 *rt, const NVGspRpc610Session &sess)
{
    nvGa107RuntimeInit610(rt, &sess, 0xcaf00010u);
    rt->core.hClient = 0xcaf00001u;
    rt->core.hDevice = 0xcaf00002u;
    rt->core.hSubdevice = 0xcaf00003u;
    rt->core.hVaspace = 0xcaf00004u;
    rt->core.hCopyTsg = 0xcaf00005u;
    rt->core.rootAllocated = rt->core.deviceAllocated = rt->core.subdeviceAllocated =
        rt->core.vaspaceAllocated = rt->core.copyTsgAllocated = true;
    rt->coreReady = true;
    rt->virtualMemAllocated = true;
    rt->virtualMemLimit = 0x000000ffffffffffull;
    rt->staticInfo.fbLength = 0x100000000ull;

    rt->ceChannelReady = true;
    rt->ceChannel.hClient = rt->core.hClient;
    rt->ceChannel.hChannel = 0xcaf00021u;
    rt->ceChannel.hCopyEngine = 0xcaf00022u;
    rt->ceChannel.channelAllocated = rt->ceChannel.copyEngineAllocated = true;
    rt->ceChannel.channelBound = rt->ceChannel.channelScheduled = rt->ceChannel.workSubmitTokenReady = true;
    rt->ceChannel.gpFifoEntries = 64u;
    rt->ceChannel.workSubmitToken = 0x501u;
    rt->ceChannel.readiness.submitReady = true;

    rt->computeChannelReady = true;
    rt->computeChannel.hClient = rt->core.hClient;
    rt->computeChannel.hComputeTsg = 0xcaf00031u;
    rt->computeChannel.hChannel = 0xcaf00032u;
    rt->computeChannel.hComputeObj = 0xcaf00033u;
    rt->computeChannel.tsgAllocated = rt->computeChannel.channelAllocated = rt->computeChannel.computeObjAllocated = true;
    rt->computeChannel.channelBound = rt->computeChannel.channelScheduled = rt->computeChannel.workSubmitTokenReady = true;
    rt->computeChannel.gpFifoEntries = 64u;
    rt->computeChannel.workSubmitToken = 0x502u;
    rt->computeChannel.readiness.submitReady = true;
}

static void testBridgeEndToEndAndRollback()
{
    gMock.reset();
    MockPciDevice pci;
    BridgeRmSim rm;
    BridgeHwSim ceHw, compHw;
    auto rmWs = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto ucWs = std::make_unique<NVGa107UcBridgeWorkspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    auto bridge = std::make_unique<NVGa107UserClientBridge>();
    setupReadyRuntime(rt.get(), rm.initSess);

    const auto rmIo = rm.io();
    const auto rmTiming = rm.timing();
    const auto rmBudget = BridgeRmSim::budget();
    const auto ceIo = ceHw.io(), compIo = compHw.io();
    const auto ceTiming = ceHw.timing(), compTiming = compHw.timing();
    const auto hwBudget = BridgeHwSim::budget();

    NVGa107UcDispatchContext610 ctx = {
        rt.get(), &rmIo, &rmTiming, &rmBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
        rmWs.get(), &ceIo, &ceTiming, &compIo, &compTiming, &hwBudget, true
    };

    // 1. Register contiguous sysmem (slot 0, 16 KiB) and 48-page noncontiguous paged sysmem (slot 1, 192 KiB >32 segs!).
    const NVGa107UcRegisterBufferIn regContig = {16384ull, (NV_GSP_OS02_COH_CACHED << 2), 0u};
    NVGa107UcRegisterBufferOut out0 = {}, out1 = {}, out2 = {}, out3 = {}, out4 = {};
    checkBool("SEL_REGISTER_BUFFER contiguous allocates IOKit DMA + maps GPU VA (slot 0)",
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER,
                                           &regContig, sizeof(regContig), &out0, sizeof(out0)) == NV_GA107_UC_OK &&
              out0.slot == 0u && out0.gpuVa != 0ull && rm.lastAllocPteCount == 1u &&
              gMock.liveBuffers == 1 && gMock.liveDmaCommands == 1 && gMock.liveMappers == 0);

    const NVGa107UcRegisterBufferIn regPaged = {48ull * 4096ull, 0x02u | (NV_GSP_OS02_COH_CACHED << 2), 0u};
    checkBool("SEL_REGISTER_BUFFER 48-page noncontiguous flattens multi-batch IOMMU segments (slot 1)",
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER,
                                           &regPaged, sizeof(regPaged), &out1, sizeof(out1)) == NV_GA107_UC_OK &&
              out1.slot == 1u && rm.lastAllocPteCount == 48u && gMock.genSegmentsCalls >= 3 &&
              gMock.liveBuffers == 2 && gMock.liveDmaCommands == 2);

    // 2. Reject vidmem flag, unaligned size, oversized (>16 MiB), and non-zero reserved with zero leak!
    const NVGa107UcRegisterBufferIn badVid = {4096ull, 0x01u, 0u};
    const NVGa107UcRegisterBufferIn badAlign = {4097ull, 0u, 0u};
    const NVGa107UcRegisterBufferIn badBig = {32ull * 1024ull * 1024ull, 0u, 0u};
    const NVGa107UcRegisterBufferIn badRes = {4096ull, 0u, 1u};
    NVGa107UcRegisterBufferOut badOut = {};
    checkBool("vidmem flag, non-4K size, >16MiB size, and non-zero reserved all refused with zero leak",
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &badVid, sizeof(badVid), &badOut, sizeof(badOut)) == NV_GA107_UC_ERR_ARGUMENT &&
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &badAlign, sizeof(badAlign), &badOut, sizeof(badOut)) == NV_GA107_UC_ERR_ARGUMENT &&
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &badBig, sizeof(badBig), &badOut, sizeof(badOut)) == NV_GA107_UC_ERR_ARGUMENT &&
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &badRes, sizeof(badRes), &badOut, sizeof(badOut)) == NV_GA107_UC_ERR_RESERVED &&
              gMock.liveBuffers == 2 && gMock.liveDmaCommands == 2);

    // 3. GSP MAP_MEMORY_DMA failure rolls back IOKit DMA allocation with ZERO leak!
    rm.failNextMapDma = true;
    checkBool("GSP MAP_MEMORY_DMA failure rolls back IOKit buffer & DMA command cleanly",
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER,
                                           &regContig, sizeof(regContig), &badOut, sizeof(badOut)) == NV_GA107_UC_ERR_RUNTIME &&
              gMock.liveBuffers == 2 && gMock.liveDmaCommands == 2 && gMock.activeDmaBindings == 2);

    // 4. Register push (slot 2), fence (slot 3), and QMD (slot 4) buffers.
    const NVGa107UcRegisterBufferIn reg4k = {4096ull, (NV_GSP_OS02_COH_CACHED << 2), 0u};
    checkBool("slots 2, 3, 4 register cleanly (5 active IOKit DMA buffers total)",
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &reg4k, sizeof(reg4k), &out2, sizeof(out2)) == NV_GA107_UC_OK &&
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &reg4k, sizeof(reg4k), &out3, sizeof(out3)) == NV_GA107_UC_OK &&
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &reg4k, sizeof(reg4k), &out4, sizeof(out4)) == NV_GA107_UC_OK &&
              bridge->activeBackingCount() == 5u && gMock.liveBuffers == 5 && gMock.liveDmaCommands == 5);

    // 5. retainBufferForClientMap retains descriptor for userspace mmap (keeps alive until client releases).
    IOMemoryDescriptor *mappedDesc = nullptr;
    IOMemoryDescriptor *badDesc = nullptr;
    checkBool("retainBufferForClientMap retains slot 0 descriptor and rejects invalid slot",
              bridge->retainBufferForClientMap(0u, &mappedDesc) == kIOReturnSuccess && mappedDesc != nullptr &&
              bridge->slotCpuBytes(0u) != nullptr &&
              bridge->retainBufferForClientMap(31u, &badDesc) == kIOReturnBadArgument && badDesc == nullptr);
    mappedDesc->release(); // simulate userspace munmap

    // 6. COPY_BUFFERS pre-syncs 4 slots OUT, executes CE copy, and post-syncs 2 slots IN!
    const NVGa107UcCopyBuffersIn cpIn = {0u, 1u, 0ull, 0ull, 4096u, 2u, 0u, 3u, 0ull, 0u, 0u};
    NVGa107UcSubmitOut subOut = {};
    checkBool("SEL_COPY_BUFFERS syncs DMA caches OUT->run->IN and completes fence 1",
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_COPY_BUFFERS,
                                           &cpIn, sizeof(cpIn), &subOut, sizeof(subOut)) == NV_GA107_UC_OK &&
              subOut.observedFenceValue == 1ull && gMock.syncOutCalls == 4 && gMock.syncInCalls == 2);

    // 7. INIT_COMPUTE + DISPATCH_COMPUTE sync DMA caches and retire fences 1 & 2!
    const NVGa107UcInitComputeIn initIn = {
        0x1000000000ull, 0x2000000000ull, 0x3000000000ull, 0x100000ull,
        16u, 0u, 2u, 0x100u, 3u, 0u, 0x100ull
    };
    const NVGa107UcDispatchComputeIn dispIn = {4u, 2u, 0ull, 0x200u, 3u, 0x100ull, 0u, 0u};
    checkBool("SEL_INIT_COMPUTE and SEL_DISPATCH_COMPUTE sync DMA caches and retire fences 1 & 2",
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_INIT_COMPUTE,
                                           &initIn, sizeof(initIn), &subOut, sizeof(subOut)) == NV_GA107_UC_OK &&
              subOut.observedFenceValue == 1ull &&
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_DISPATCH_COMPUTE,
                                           &dispIn, sizeof(dispIn), &subOut, sizeof(subOut)) == NV_GA107_UC_OK &&
              subOut.observedFenceValue == 2ull && gMock.syncOutCalls == 9 && gMock.syncInCalls == 4);

    // 8. SEL_UNREGISTER_BUFFER releases slot 4's IOKit DMA objects cleanly!
    const NVGa107UcUnregisterBufferIn unreg4 = {4u, 0u};
    NVGa107UcSimpleOut uOut = {};
    checkBool("SEL_UNREGISTER_BUFFER frees GSP mapping and releases slot 4 IOKit DMA objects",
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_UNREGISTER_BUFFER,
                                           &unreg4, sizeof(unreg4), &uOut, sizeof(uOut)) == NV_GA107_UC_OK &&
              bridge->activeBackingCount() == 4u && gMock.liveBuffers == 4 && gMock.liveDmaCommands == 4);

    // 9. Clean closeClientAndTeardown frees all remaining 4 buffers + channels + core with ZERO leaks!
    NVGa107RuntimeTeardownReport610 tdRep = {};
    checkBool("clean closeClientAndTeardown releases all IOKit buffers, DMA commands, and bindings",
              bridge->closeClientAndTeardown(&ctx, &tdRep) == kIOReturnSuccess &&
              tdRep.freedChannels == 2u && tdRep.freedBuffers == 4u &&
              tdRep.virtualMemFreed && tdRep.coreFreed &&
              bridge->activeBackingCount() == 0u &&
              gMock.liveBuffers == 0 && gMock.liveMappers == 0 &&
              gMock.liveDmaCommands == 0 && gMock.activeDmaBindings == 0);
}

static void testBridgeQuarantinePinnedAcrossClientClose()
{
    gMock.reset();
    MockPciDevice pci;
    BridgeRmSim rm;
    BridgeHwSim ceHw, compHw;
    ceHw.stall = true;
    auto rmWs = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto ucWs = std::make_unique<NVGa107UcBridgeWorkspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    auto bridge = std::make_unique<NVGa107UserClientBridge>();
    setupReadyRuntime(rt.get(), rm.initSess);

    const auto rmIo = rm.io();
    const auto rmTiming = rm.timing();
    const auto rmBudget = BridgeRmSim::budget();
    const auto ceIo = ceHw.io(), compIo = compHw.io();
    const auto ceTiming = ceHw.timing(), compTiming = compHw.timing();
    const auto hwBudget = BridgeHwSim::budget();

    NVGa107UcDispatchContext610 ctx = {
        rt.get(), &rmIo, &rmTiming, &rmBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
        rmWs.get(), &ceIo, &ceTiming, &compIo, &compTiming, &hwBudget, true
    };

    const NVGa107UcRegisterBufferIn reg4k = {4096ull, (NV_GSP_OS02_COH_CACHED << 2), 0u};
    NVGa107UcRegisterBufferOut out = {};
    for (int i = 0; i < 5; ++i)
        bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &reg4k, sizeof(reg4k), &out, sizeof(out));
    checkBool("5 client buffers allocated before stalled copy",
              gMock.liveBuffers == 5 && gMock.liveDmaCommands == 5);

    // Stall COPY_BUFFERS on slots 0, 1, 2, 3 -> quarantines slots 0..3 while slot 4 stays clean!
    const NVGa107UcCopyBuffersIn cpIn = {0u, 1u, 0ull, 0ull, 4096u, 2u, 0u, 3u, 0ull, 0u, 0u};
    NVGa107UcSubmitOut subOut = {};
    checkBool("stalled COPY_BUFFERS fails and poisons CE channel",
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_COPY_BUFFERS,
                                           &cpIn, sizeof(cpIn), &subOut, sizeof(subOut)) == NV_GA107_UC_ERR_RUNTIME &&
              subOut.channelPoisoned == 1u);

    // SEL_UNREGISTER_BUFFER on quarantined slot 0 must NOT release IOKit DMA backing!
    const NVGa107UcUnregisterBufferIn unreg0 = {0u, 0u};
    NVGa107UcSimpleOut uOut = {};
    checkBool("SEL_UNREGISTER_BUFFER refuses quarantined slot 0 and keeps IOKit DMA pinned",
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_UNREGISTER_BUFFER,
                                           &unreg0, sizeof(unreg0), &uOut, sizeof(uOut)) == NV_GA107_UC_ERR_RUNTIME &&
              uOut.runtimeStatus == NV_RT610_ERR_QUARANTINED &&
              gMock.liveBuffers == 5 && gMock.liveDmaCommands == 5);

    // clientClose releases ONLY clean slot 4 (5 -> 4 buffers) and returns kIOReturnBusy while
    // keeping quarantined slots 0..3 pinned in both GSP and IOKit!
    NVGa107RuntimeTeardownReport610 tdRep = {};
    checkBool("closeClientAndTeardown frees clean slot 4 while pinning 4 quarantined IOKit DMA buffers",
              bridge->closeClientAndTeardown(&ctx, &tdRep) == kIOReturnBusy &&
              tdRep.freedChannels == 1u && tdRep.pinnedChannels == 1u &&
              tdRep.freedBuffers == 1u && tdRep.pinnedBuffers == 4u &&
              bridge->activeBackingCount() == 4u &&
              gMock.liveBuffers == 4 && gMock.liveDmaCommands == 4 && gMock.activeDmaBindings == 4);

    // Read-only client queries (GET_STATUS) still work and report 4 quarantined buffers!
    ctx.callerMayWrite = false;
    NVGa107UcStatusOut stOut = {};
    checkBool("GET_STATUS after quarantined close reports 4 active & 4 quarantined buffers",
              bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_GET_STATUS,
                                           nullptr, 0u, &stOut, sizeof(stOut)) == NV_GA107_UC_OK &&
              stOut.activeBuffers == 4u && stOut.quarantinedBuffers == 4u);

    // Clean up quarantined mock slots after GPU reset simulation (avoid host leak in test exit).
    for (UInt32 i = 0u; i < 4u; ++i) {
        rt->buffers[i].quarantined = false;
        rt->buffers[i].active = false;
    }
    rt->ceSubmit.faulted = false;
    rt->ceSubmit.obligations.quarantineChannel = false;
    ctx.callerMayWrite = true;
    checkBool("post-reset final teardown drains remaining 4 pinned IOKit DMA slots cleanly",
              bridge->closeClientAndTeardown(&ctx, &tdRep) == kIOReturnSuccess &&
              gMock.liveBuffers == 0 && gMock.liveDmaCommands == 0 && gMock.activeDmaBindings == 0);

    // Edge guard checks.
    checkBool("null args refused by retainBufferForClientMap and closeClientAndTeardown",
              bridge->retainBufferForClientMap(0u, nullptr) == kIOReturnBadArgument &&
              bridge->closeClientAndTeardown(nullptr, &tdRep) == kIOReturnBadArgument);
    checkBool("slotCpuBytes returns nullptr for inactive/out-of-range slots",
              bridge->slotCpuBytes(0u) == nullptr && bridge->slotCpuBytes(99u) == nullptr);
    checkBool("read-only caller blocked from SEL_REGISTER_BUFFER with ERR_DISABLED",
              ([&]() {
                  ctx.callerMayWrite = false;
                  return bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER,
                                                      &reg4k, sizeof(reg4k), &out, sizeof(out)) == NV_GA107_UC_ERR_DISABLED;
              })());
    checkBool("GET_EVENT_SUMMARY passes cleanly through bridge",
              ([&]() {
                  NVGa107UcEventSummaryOut ev = {};
                  return bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_GET_EVENT_SUMMARY,
                                                      nullptr, 0u, &ev, sizeof(ev)) == NV_GA107_UC_OK;
              })());
    checkBool("POP_POST_EVENT passes cleanly through bridge",
              ([&]() {
                  NVGa107UcPopPostEventOut pop = {};
                  return bridge->handleExternalMethod(&pci, &ctx, ucWs.get(), NV_GA107_UC_SEL_POP_POST_EVENT,
                                                      nullptr, 0u, &pop, sizeof(pop)) == NV_GA107_UC_OK &&
                         pop.hasEvent == 0u;
              })());
}

static void testBridgeExtendedMethodsAndSleepQuiesce()
{
    gMock.reset();
    MockPciDevice pci;
    BridgeRmSim rm;
    BridgeHwSim ceHw, gr3dHw;
    auto rmWs = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto ucWs = std::make_unique<NVGa107UcBridgeWorkspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    auto bridge = std::make_unique<NVGa107UserClientBridge>();
    auto vram = std::make_unique<NVGa107VramAllocator610>();
    NVGa107UcExtState610 extState = {};
    setupReadyRuntime(rt.get(), rm.initSess);

    NVGspStaticInfo610 sInfo = {};
    sInfo.fbLength = 0x100000000ull; sInfo.numFbRegions = 1u;
    sInfo.fbRegions[0] = {0x00100000ull, 0xefffffffull, 100u, 1u, true, true, false};
    nvGa107VramInitFromStaticInfo610(vram.get(), &sInfo);

    NVAmpere3dChannelState610 ch3d = {};
    ch3d.hClient = rt->core.hClient; ch3d.h3dTsg = 0xcaf00041u; ch3d.hChannel = 0xcaf00042u; ch3d.h3dObj = 0xcaf00043u;
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x503u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st3d = {};
    nvGspCeSubmitStateInit610(&st3d, 99000ull);

    const NVGa107SharedSinkTarget610 intelSink = {
        0x0000000280000000ull, 8ull * 1024ull * 1024ull,
        1920u, 1080u, 1920u * 4u, 4u, 0xabcdef1234567890ull, 1u, true
    };
    const auto rmIo = rm.io();
    const auto rmTiming = rm.timing();
    const auto rmBudget = BridgeRmSim::budget();
    const auto ceIo = ceHw.io(), gr3dIo = gr3dHw.io();
    const auto ceTiming = ceHw.timing(), gr3dTiming = gr3dHw.timing();
    const auto hwBudget = BridgeHwSim::budget();

    NVGa107UcExtDispatchContext610 extCtx = {};
    extCtx.base = {rt.get(), &rmIo, &rmTiming, &rmBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                   rmWs.get(), &ceIo, &ceTiming, nullptr, nullptr, &hwBudget, true};
    extCtx.extState = &extState;
    extCtx.vram = vram.get();
    extCtx.gr3dChannel = &ch3d;
    extCtx.gr3dSubmit = &st3d;
    extCtx.gr3dIo = &gr3dIo;
    extCtx.gr3dTiming = &gr3dTiming;
    extCtx.kernelIntelSink = &intelSink;

    // 1. Allocate 8 MiB GDDR6 VRAM RT (slot 0) + 2 host DMA buffers (push slot 1, fence slot 2) via handleExtendedMethod!
    const NVGa107UcAllocVidmemIn allocRt = {8ull * 1024ull * 1024ull, 0x100000ull, NV_GSP_OS02_COH_UNCACHED, 0u};
    const NVGa107UcRegisterBufferIn reg4k = {4096ull, (NV_GSP_OS02_COH_CACHED << 2), 0u};
    NVGa107UcAllocVidmemOut rtOut = {};
    NVGa107UcRegisterBufferOut pushOut = {}, fenceOut = {};
    checkBool("handleExtendedMethod allocates GDDR6 VRAM RT (slot 0) + host DMA push/fence (slots 1..2)",
              bridge->handleExtendedMethod(&pci, &extCtx, ucWs.get(), NV_GA107_UC_SEL_ALLOC_VIDMEM, &allocRt, sizeof(allocRt), &rtOut, sizeof(rtOut)) == NV_GA107_UC_OK &&
              bridge->handleExtendedMethod(&pci, &extCtx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &reg4k, sizeof(reg4k), &pushOut, sizeof(pushOut)) == NV_GA107_UC_OK &&
              bridge->handleExtendedMethod(&pci, &extCtx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &reg4k, sizeof(reg4k), &fenceOut, sizeof(fenceOut)) == NV_GA107_UC_OK &&
              rtOut.slot == 0u && pushOut.slot == 1u && fenceOut.slot == 2u &&
              gMock.liveBuffers == 2 && vram->allocatedBytes == 8ull * 1024ull * 1024ull);

    // 1b. Cross-ownership refusal: SEL_UNREGISTER_BUFFER on a VRAM slot MUST fail (must use SEL_FREE_VIDMEM)!
    const NVGa107UcUnregisterBufferIn badUnreg = {rtOut.slot, 0u};
    checkBool("handleExtendedMethod refuses SEL_UNREGISTER_BUFFER on GDDR6 VRAM slot (prevents VRAM leak)",
              bridge->handleExtendedMethod(&pci, &extCtx, ucWs.get(), NV_GA107_UC_SEL_UNREGISTER_BUFFER,
                                           &badUnreg, sizeof(badUnreg), nullptr, 0u) == NV_GA107_UC_ERR_ARGUMENT &&
              vram->allocatedBytes == 8ull * 1024ull * 1024ull && extState.isVidmemSlot[0]);

    // 2. SEL_3D_CLEAR via handleExtendedMethod syncs ONLY host push/fence (not VRAM RT!) & retires fence 1!
    const NVGa107Uc3dClearIn clrIn = {
        rtOut.slot, 1920u, 1080u, 1920u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8,
        pushOut.slot, 0u, fenceOut.slot, 0ull, {0u, 0u, 0x3f800000u, 0x3f800000u}, 0u, 0u
    };
    NVGa107UcSubmitOut subOut = {};
    checkBool("handleExtendedMethod SEL_3D_CLEAR syncs host push/fence (skipping VRAM RT) & completes fence 1",
              bridge->handleExtendedMethod(&pci, &extCtx, ucWs.get(), NV_GA107_UC_SEL_3D_CLEAR, &clrIn, sizeof(clrIn), &subOut, sizeof(subOut)) == NV_GA107_UC_OK &&
              subOut.observedFenceValue == 1ull && gMock.syncOutCalls == 2 && gMock.syncInCalls == 1);

    // 3. SEL_OFFLOAD_TO_INTEL via handleExtendedMethod copies GDDR6 RT0 -> Tiger Lake sink & authorizes flip!
    const NVGa107UcOffloadIn offIn = {rtOut.slot, pushOut.slot, 0ull, 0x200u, fenceOut.slot, 0x100ull, 1ull, 0u, 0u};
    NVGa107UcOffloadOut offOut = {};
    checkBool("handleExtendedMethod SEL_OFFLOAD_TO_INTEL authorizes Tiger Lake scanout flip",
              bridge->handleExtendedMethod(&pci, &extCtx, ucWs.get(), NV_GA107_UC_SEL_OFFLOAD_TO_INTEL, &offIn, sizeof(offIn), &offOut, sizeof(offOut)) == NV_GA107_UC_OK &&
              offOut.intelFlipAuthorized == 1u && gMock.syncOutCalls == 4 && gMock.syncInCalls == 2);

    // 4. quiesceForSleepOrUnload returns GDDR6 VRAM, tears down 3D+runtime, masks interrupts,
    //    sends UNLOADING_GUEST_DRIVER(S3), observes GSP suspend, & releases all host IOKit DMA objects!
    struct Bar0SuspendMock {
        static NVU32 rd(void *, NVU32 reg, NVU32 *v) { *v = (reg == NV_PGSP_FALCON_MAILBOX0_REG) ? NV_GSP_LIBOS_PROCESSOR_SUSPENDED_BIT : 0u; return 0u; }
        static NVU32 wr(void *, NVU32, NVU32) { return 0u; }
    };
    const NVGa107IntrIo610 bar0Io = {Bar0SuspendMock::rd, Bar0SuspendMock::wr, nullptr, true};
    const NVGa107QuiesceBudget610 qBudget = {100u, 1000u, 16u, 10000000ull};
    NVGa107BootObligations bootOb = {};
    bootOb.retainWprReferencedBacking = bootOb.retainLibosList =
        bootOb.retainLibosReferencedBacking = bootOb.retainQueueBacking = true;
    NVGa107QuiesceResult610 qRes = {};
    checkBool("quiesceForSleepOrUnload returns GDDR6 VRAM, suspends GSP, & leaves 0 leaked IOKit objects",
              bridge->quiesceForSleepOrUnload(&extCtx, &ch3d, &st3d, &bar0Io, &qBudget,
                                              NV_GSP_UNLOAD_SUSPEND_S3, &bootOb, &qRes) == kIOReturnSuccess &&
              qRes.gspSuspendObserved && qRes.gspBootBackingReleaseAuthorized &&
              vram->allocatedBytes == 0ull && !extState.isVidmemSlot[0] &&
              bridge->activeBackingCount() == 0u &&
              gMock.liveBuffers == 0 && gMock.liveDmaCommands == 0 && gMock.activeDmaBindings == 0);
}

static void testBridgeQuarantined3dQuiescePinsVramAndDma()
{
    gMock.reset();
    MockPciDevice pci;
    BridgeRmSim rm;
    BridgeHwSim gr3dHw;
    auto rmWs = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto ucWs = std::make_unique<NVGa107UcBridgeWorkspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    auto bridge = std::make_unique<NVGa107UserClientBridge>();
    auto vram = std::make_unique<NVGa107VramAllocator610>();
    NVGa107UcExtState610 extState = {};
    setupReadyRuntime(rt.get(), rm.initSess);

    NVGspStaticInfo610 sInfo = {};
    sInfo.fbLength = 0x100000000ull; sInfo.numFbRegions = 1u;
    sInfo.fbRegions[0] = {0x00100000ull, 0xefffffffull, 100u, 1u, true, true, false};
    nvGa107VramInitFromStaticInfo610(vram.get(), &sInfo);

    NVAmpere3dChannelState610 ch3d = {};
    ch3d.hClient = rt->core.hClient; ch3d.h3dTsg = 0xcaf00051u; ch3d.hChannel = 0xcaf00052u; ch3d.h3dObj = 0xcaf00053u;
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x504u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st3d = {};
    nvGspCeSubmitStateInit610(&st3d, 1000ull);
    gr3dHw.stall = true;

    const auto rmIo = rm.io();
    const auto rmTiming = rm.timing();
    const auto rmBudget = BridgeRmSim::budget();
    const auto gr3dIo = gr3dHw.io();
    const auto gr3dTiming = gr3dHw.timing();
    const auto hwBudget = BridgeHwSim::budget();
    NVGa107UcExtDispatchContext610 extCtx = {};
    extCtx.base = {rt.get(), &rmIo, &rmTiming, &rmBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                   rmWs.get(), nullptr, nullptr, nullptr, nullptr, &hwBudget, true};
    extCtx.extState = &extState;
    extCtx.vram = vram.get();
    extCtx.gr3dChannel = &ch3d;
    extCtx.gr3dSubmit = &st3d;
    extCtx.gr3dIo = &gr3dIo;
    extCtx.gr3dTiming = &gr3dTiming;

    const NVGa107UcAllocVidmemIn allocRt = {4ull * 1024ull * 1024ull, 0x100000ull, NV_GSP_OS02_COH_UNCACHED, 0u};
    const NVGa107UcRegisterBufferIn reg4k = {4096ull, (NV_GSP_OS02_COH_CACHED << 2), 0u};
    NVGa107UcAllocVidmemOut rtOut = {};
    NVGa107UcRegisterBufferOut pushOut = {}, fenceOut = {};
    bridge->handleExtendedMethod(&pci, &extCtx, ucWs.get(), NV_GA107_UC_SEL_ALLOC_VIDMEM, &allocRt, sizeof(allocRt), &rtOut, sizeof(rtOut));
    bridge->handleExtendedMethod(&pci, &extCtx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &reg4k, sizeof(reg4k), &pushOut, sizeof(pushOut));
    bridge->handleExtendedMethod(&pci, &extCtx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &reg4k, sizeof(reg4k), &fenceOut, sizeof(fenceOut));

    // Real 3D timeout poisons st3d and quarantines RT + push + fence slots!
    const NVGa107Uc3dClearIn clrIn = {
        rtOut.slot, 640u, 480u, 640u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8,
        pushOut.slot, 0u, fenceOut.slot, 0ull, {0u, 0u, 0u, 0x3f800000u}, 0u, 0u
    };
    NVGa107UcSubmitOut subOut = {};
    bridge->handleExtendedMethod(&pci, &extCtx, ucWs.get(), NV_GA107_UC_SEL_3D_CLEAR, &clrIn, sizeof(clrIn), &subOut, sizeof(subOut));

    struct Bar0SuspendMock {
        static NVU32 rd(void *, NVU32 reg, NVU32 *v) { *v = (reg == NV_PGSP_FALCON_MAILBOX0_REG) ? NV_GSP_LIBOS_PROCESSOR_SUSPENDED_BIT : 0u; return 0u; }
        static NVU32 wr(void *, NVU32, NVU32) { return 0u; }
    };
    const NVGa107IntrIo610 bar0Io = {Bar0SuspendMock::rd, Bar0SuspendMock::wr, nullptr, true};
    const NVGa107QuiesceBudget610 qBudget = {100u, 1000u, 16u, 10000000ull};
    NVGa107BootObligations bootOb = {};
    bootOb.retainWprReferencedBacking = bootOb.retainLibosList =
        bootOb.retainLibosReferencedBacking = bootOb.retainQueueBacking = true;
    NVGa107QuiesceResult610 qQuar = {};
    checkBool("quiesceForSleepOrUnload after real 3D timeout returns Busy, pins GDDR6 VRAM + host DMA, & retains boot obligations",
              st3d.faulted &&
              bridge->quiesceForSleepOrUnload(&extCtx, &ch3d, &st3d, &bar0Io, &qBudget,
                                              NV_GSP_UNLOAD_SUSPEND_S3, &bootOb, &qQuar) == kIOReturnBusy &&
              vram->allocatedBytes == 4ull * 1024ull * 1024ull &&
              extState.isVidmemSlot[0] && rt->buffers[0].active &&
              bridge->activeBackingCount() == 2u && gMock.liveBuffers == 2 &&
              !qQuar.gspBootBackingReleaseAuthorized);
}

int main()
{
    testBridgeEndToEndAndRollback();
    testBridgeQuarantinePinnedAcrossClientClose();
    testBridgeExtendedMethodsAndSleepQuiesce();
    testBridgeQuarantined3dQuiescePinsVramAndDma();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
