// SPDX-License-Identifier: MIT
// Master End-to-End GA107 (RTX 3050 Mobile) 610.57.04 Full-Stack Pipeline Suite.
//
// Drives EVERY production GA107 layer together in one continuous lifecycle:
//   1. Real IOKit NVGa107IokitBackingPool (17 DMA slots) + NVGa107BootBacking + LibOS staging
//   2. Ampere CPU Interrupt Tree (0x00B81000..0x00B81640) disable -> unmask -> poll/ack
//   3. NVGa107GpuRuntime610 Core RM Bootstrap + NV01_MEMORY_VIRTUAL (0x70) + NVGspEventTracker610
//   4. Live 610.57.04 Capability Discovery (GPU_GET_ENGINES_V2, GR_GET_INFO_V2, FB_GET_INFO_V2)
//   5. Host GDDR6 VRAM Allocator (4 GiB minus protected WPR2) -> 8 MiB 1080p render target (0x82)
//   6. Concrete IOKit NVGa107UserClientBridge allocating host staging/push/fence/QMD DMA buffers
//   7. Copy-Engine (0xC7B5) upload host -> GDDR6 VRAM via SEL_COPY_BUFFERS (with DMA cache sync)
//   8. Compute-Engine (0xC7C0 SM 8.6) bring-up + live-SM-count context init + QMD dispatch
//   9. 3D Graphics Engine (0xC797 AMPERE_B) bring-up + 1080p BGRA8 clear + triangle draw into GDDR6
//  10. PRIME Shared-Surface Offload (NVGa107SharedOffload610) GDDR6 -> Tiger Lake Intel scanout sink
//      proving NV_INTEL_HANDOFF_PHASE_NVIDIA_RETIRED & intelFlipAuthorized == true
//  11. Full reverse-order teardown asserting ZERO leaked RM handles, GDDR6 bytes, or IOKit objects!

#if defined(_MSC_VER) && !defined(__clang__)
#ifndef __attribute__
#define __attribute__(x)
#endif
#endif

#include "NVAmpere3d610.hpp"
#include "NVGa107CapsAndIntr610.hpp"
#include "NVGa107MappedDma.hpp"
#include "NVGa107SharedOffload610.hpp"
#include "NVGa107VramAllocator610.hpp"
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

struct E2eIokitMock {
    int liveBuffers = 0;
    int liveMappers = 0;
    int liveDmaCommands = 0;
    int activeDmaBindings = 0;
    int pciRetains = 0;
    int pciReleases = 0;
    int syncOutCalls = 0;
    int syncInCalls = 0;
    UInt64 nextIova = 0x100000000ull;
};

static E2eIokitMock gIokit;

class MockPciDevice : public IOPCIDevice {
public:
    void retain() const override { ++gIokit.pciRetains; }
    void release() const override { ++gIokit.pciReleases; }
};

class MockMapper : public IOMapper {
public:
    MockMapper() { ++gIokit.liveMappers; }
    ~MockMapper() override { --gIokit.liveMappers; }
    void release() const override { delete this; }
};

class MockBufferDesc : public IOBufferMemoryDescriptor {
public:
    std::vector<UInt8> storage;
    vm_size_t len;
    mutable int refs = 1;
    MockBufferDesc(vm_size_t bytes) : storage(bytes, 0), len(bytes) { ++gIokit.liveBuffers; }
    ~MockBufferDesc() override { --gIokit.liveBuffers; }
    void retain() const override { ++refs; }
    void release() const override { if (--refs == 0) delete this; }
    void *getBytesNoCopy() override { return storage.empty() ? nullptr : storage.data(); }
    vm_size_t getCapacity() const override { return len; }
    IOByteCount getLength() const override { return len; }
};

class MockDmaCommand : public IODMACommand {
public:
    UInt32 align;
    const IOMemoryDescriptor *bound = nullptr;
    std::vector<Segment64> segs;
    MockDmaCommand(UInt32 al) : align(al) { ++gIokit.liveDmaCommands; }
    ~MockDmaCommand() override { --gIokit.liveDmaCommands; }
    void release() const override { delete this; }

    IOReturn setMemoryDescriptor(const IOMemoryDescriptor *mem, bool) override
    {
        bound = mem;
        ++gIokit.activeDmaBindings;
        const UInt64 bytes = mem->getLength();
        segs.clear();
        const UInt64 a = align ? align : 1u;
        const UInt64 iova = (gIokit.nextIova + a - 1ull) & ~(a - 1ull);
        gIokit.nextIova = iova + ((bytes + 4095ull) & ~4095ull) + 0x20000ull;
        segs.push_back({iova, bytes});
        return kIOReturnSuccess;
    }

    IOReturn clearMemoryDescriptor(bool) override
    {
        if (bound) { bound = nullptr; --gIokit.activeDmaBindings; }
        return kIOReturnSuccess;
    }

    IOReturn gen64IOVMSegments(UInt64 *offset, Segment64 *outSegs, UInt32 *numSegments) override
    {
        if (!bound || !offset || !outSegs || !numSegments || !*numSegments) return kIOReturnBadArgument;
        if (*offset >= segs[0].fLength) { *numSegments = 0u; return kIOReturnSuccess; }
        outSegs[0] = segs[0];
        *offset += segs[0].fLength;
        *numSegments = 1u;
        return kIOReturnSuccess;
    }

    IOReturn synchronize(IOOptionBits options) override
    {
        if (options == kIODirectionOut) ++gIokit.syncOutCalls;
        else if (options == kIODirectionIn) ++gIokit.syncInCalls;
        return kIOReturnSuccess;
    }
};

// Base shim virtual definitions.
const char *IORegistryEntry::getName() const { return "GA107"; }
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
IOBufferMemoryDescriptor *IOBufferMemoryDescriptor::inTaskWithOptions(task_t, IOOptionBits, vm_size_t cap, vm_offset_t) { return new MockBufferDesc(cap); }
IOMapper *IOMapper::copyMapperForDevice(IOService *) { return new MockMapper(); }
bool IODMACommand::OutputHost64(IODMACommand *, Segment64, void *, UInt32) { return true; }
IODMACommand *IODMACommand::withSpecification(SegmentFunction, UInt8, UInt64, MappingOptions, UInt64, UInt32 al, IOMapper *, void *) { return new MockDmaCommand(al); }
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
// Unified GA107 GSP-RM + Interrupt + Engine Hardware Simulator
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

struct MasterGspSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session initSess = {};
    NVGspEventTracker610 *tracker = nullptr;
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000u;
    NVGspWprU64 nextGpuVa = 0x0000000400000000ull;
    NVU32 nextToken = 0x800u;
    NVU32 totalRpcs = 0u;
    std::vector<NVU32> activeHandles;

    // Interrupt tree state
    NVU32 intrTop = 0x00000001u;
    NVU32 intrLeaf[NV_GA107_CPU_INTR_LEAF_COUNT] = {0x00000004u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};

    MasterGspSim()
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

    void removeHandle(NVU32 h)
    {
        for (size_t i = 0; i < activeHandles.size(); ++i) {
            if (activeHandles[i] == h) { activeHandles.erase(activeHandles.begin() + i); return; }
        }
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

            ++totalRpcs;
            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            std::vector<unsigned char> r(linear.data() + 48u, linear.data() + 16u + rpcBytes);

            if (fn == NV_GSP_RPC610_FN_GET_GSP_STATIC_INFO) {
                std::vector<unsigned char> cfg(NV_GSP_STATIC_INFO_610_BYTES, 0u);
                put32(cfg.data() + 320u, 2u); // 2 FB regions: usable 0x100000..0xefffffff, protected WPR2 0xf0000000..0xf7ffffff
                put64(cfg.data() + 328u + 0u, 0x00100000ull);
                put64(cfg.data() + 328u + 8u, 0xefffffffull);
                put64(cfg.data() + 328u + 56u + 0u, 0xf0000000ull);
                put64(cfg.data() + 328u + 56u + 8u, 0xf7ffffffull);
                cfg[328u + 56u + 30u] = 1u; // bProtected
                put64(cfg.data() + 1344u, 0x100000000ull);
                std::memcpy(cfg.data() + 1352u, "NVIDIA GeForce RTX 3050 Laptop GPU", 35u);
                std::memcpy(cfg.data() + 1416u, "GA107-M", 8u);
                cfg[1488u] = 1u;
                put64(cfg.data() + 1504u, 0xf8000000ull);
                put64(cfg.data() + 1512u, 0xf8010000ull);
                cfg[1520u] = 1u;
                put32(cfg.data() + 1544u, 0xc1d00001u);
                put32(cfg.data() + 1548u, 0xc1d00002u);
                put32(cfg.data() + 1552u, 0xc1d00003u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, cfg));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_ALLOC) {
                activeHandles.push_back(get32(r.data() + 8u));
                put32(r.data() + 16u, 0u);
                const NVU32 hCls = get32(r.data() + 12u);
                if (hCls == NV_GSP_RM_CLASS_NV01_MEMORY_VIRTUAL &&
                    r.size() >= NV_GSP_RM_ALLOC_610_HEADER_BYTES + NV_GSP_RM_VIRTUAL_ALLOC_PARAMS_BYTES)
                    put64(r.data() + NV_GSP_RM_ALLOC_610_HEADER_BYTES + 8u, 0x000000ffffffffffull);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_CONTROL) {
                const NVU32 cmd = get32(r.data() + 8u);
                put32(r.data() + 12u, 0u);
                unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;
                if (cmd == NV_GSP_RM_CTRL_CMD_GET_WORK_SUBMIT_TOKEN && r.size() >= 44u) {
                    put32(p, nextToken++);
                } else if (cmd == NV_GSP_RM_CTRL_CMD_GPU_GET_ENGINES_V2) {
                    const NVU32 engs[] = {NV_GSP_ENG610_GR0, NV_GSP_ENG610_COPY0, NV_GSP_ENG610_COPY0 + 2u};
                    put32(p + 0u, 3u);
                    for (NVU32 i = 0u; i < 3u; ++i) put32(p + 4u + i * 4u, engs[i]);
                } else if (cmd == NV_GSP_RM_CTRL_CMD_GR_GET_INFO_V2) {
                    const NVU32 n = get32(p + 0u);
                    for (NVU32 i = 0u; i < n; ++i) {
                        const NVU32 idx = get32(p + 4u + i * 8u);
                        NVU32 val = 0u;
                        if (idx == NV_GSP_GR_INFO_SHADER_PIPE_COUNT) val = 2u;
                        else if (idx == NV_GSP_GR_INFO_SHADER_PIPE_SUB_COUNT) val = 16u;
                        else if (idx == NV_GSP_GR_INFO_SM_VERSION) val = 0x0806u;
                        else if (idx == NV_GSP_GR_INFO_MAX_WARPS_PER_SM) val = 48u;
                        else if (idx == NV_GSP_GR_INFO_MAX_THREADS_PER_WARP) val = 32u;
                        put32(p + 8u + i * 8u, val);
                    }
                } else if (cmd == NV_GSP_RM_CTRL_CMD_FB_GET_INFO_V2) {
                    const NVU32 n = get32(p + 0u);
                    for (NVU32 i = 0u; i < n; ++i) {
                        const NVU32 idx = get32(p + 4u + i * 8u);
                        NVU32 val = 0u;
                        if (idx == NV_GSP_FB_INFO_RAM_SIZE) val = 4194304u;
                        else if (idx == NV_GSP_FB_INFO_TOTAL_RAM_SIZE) val = 4194304u;
                        else if (idx == NV_GSP_FB_INFO_HEAP_SIZE) val = 4063232u;
                        else if (idx == NV_GSP_FB_INFO_BUS_WIDTH) val = 128u;
                        else if (idx == NV_GSP_FB_INFO_RAM_TYPE) val = 17u;
                        else if (idx == NV_GSP_FB_INFO_L2CACHE_SIZE) val = 2097152u;
                        put32(p + 8u + i * 8u, val);
                    }
                }
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_ALLOC_MEMORY) {
                activeHandles.push_back(get32(r.data() + 8u));
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, {}));
            } else if (fn == NV_GSP_RPC610_FN_MAP_MEMORY_DMA) {
                const NVGspWprU64 len = get64(r.data() + 24u);
                put64(r.data() + 40u, nextGpuVa);
                nextGpuVa += ((len + 0xffffull) & ~0xffffull);
                put32(r.data() + 48u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA) {
                put32(r.data() + 40u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                removeHandle(get32(r.data() + 8u));
                put32(r.data() + 12u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            }
        }
    }

    static NVU32 write32Rpc(void *ctx, NVU32, NVU32) { static_cast<MasterGspSim *>(ctx)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *ctx, const NVGspRpcResponsePlan *p, const unsigned char *b, NVU32 n)
    {
        auto *tr = static_cast<MasterGspSim *>(ctx)->tracker;
        return tr ? nvGspEventTracker610Handle(tr, p, b, n) : 0u;
    }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *o) { *o = static_cast<MasterGspSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 u) { static_cast<MasterGspSim *>(ctx)->now += u; }

    static NVU32 intrRead32(void *ctx, NVU32 reg, NVU32 *val)
    {
        auto &s = *static_cast<MasterGspSim *>(ctx);
        if (reg == NV_GA107_CPU_INTR_TOP0) { *val = s.intrTop; return 0u; }
        if (reg >= NV_GA107_CPU_INTR_LEAF_BASE && reg < NV_GA107_CPU_INTR_LEAF_BASE + 32u) {
            *val = s.intrLeaf[(reg - NV_GA107_CPU_INTR_LEAF_BASE) / 4u];
            return 0u;
        }
        return 1u;
    }
    static NVU32 intrWrite32(void *ctx, NVU32 reg, NVU32 val)
    {
        auto &s = *static_cast<MasterGspSim *>(ctx);
        if (reg >= NV_GA107_CPU_INTR_LEAF_BASE && reg < NV_GA107_CPU_INTR_LEAF_BASE + 32u)
            s.intrLeaf[(reg - NV_GA107_CPU_INTR_LEAF_BASE) / 4u] &= ~val;
        return 0u;
    }

    NVGspRpc610Io rmIo() { return {write32Rpc, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming rmTiming() { return {nowUs, delayUs, this}; }
    NVGa107IntrIo610 intrIo() { return {intrRead32, intrWrite32, this, true}; }
    static NVGspRpc610Budget rmBudget() { return {100u, 8u, 32u, 2000u, 20000000ull}; }
};

struct MasterEngineHw {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u, targetPayload = 0u;
    NVU32 doorbells = 0u;
    NVGspWprU64 now = 500000u;

    static NVU32 readUserd(void *ctx, NVU32, NVU32 *v) { *v = static_cast<MasterEngineHw *>(ctx)->gpGet; return 0u; }
    static NVU32 writeUserd(void *ctx, NVU32, NVU32 v) { static_cast<MasterEngineHw *>(ctx)->gpPut = v; return 0u; }
    static NVU32 writePush(void *ctx, NVU32, const NVU32 *dw, NVU32 n)
    {
        auto &s = *static_cast<MasterEngineHw *>(ctx);
        if (n == NV_CE_SUBMIT610_FENCED_COPY_DWORDS) s.targetPayload = dw[17];
        else if (n == NV_C7C0_FENCED_INIT_PUSH_DWORDS) s.targetPayload = dw[20];
        else if (n == NV_C7C0_QMD_DISPATCH_PUSH_DWORDS) s.targetPayload = dw[11];
        else if (n == NV_C797_CLEAR_PUSH_DWORDS) s.targetPayload = dw[31];
        else if (n == NV_C797_DRAW_PUSH_DWORDS) s.targetPayload = dw[52];
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *ctx, NVU32 *v)
    {
        auto &s = *static_cast<MasterEngineHw *>(ctx);
        s.sem = s.targetPayload;
        s.gpGet = s.gpPut;
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *ctx, NVU32, NVU32) { ++static_cast<MasterEngineHw *>(ctx)->doorbells; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *o) { *o = static_cast<MasterEngineHw *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 u) { static_cast<MasterEngineHw *>(ctx)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 16u, 10000000ull}; }
};

static void runMasterFullStackPipeline()
{
    MockPciDevice pci;
    MasterGspSim gsp;
    MasterEngineHw ceHw, compHw, gr3dHw;
    auto bootPool = std::make_unique<NVGa107IokitBackingPool>();
    auto rmWs = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto ucWs = std::make_unique<NVGa107UcBridgeWorkspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    auto ucBridge = std::make_unique<NVGa107UserClientBridge>();
    auto vram = std::make_unique<NVGa107VramAllocator610>();

    // Stage 1: Reserve 17-slot IOKit boot DMA backing + stage 610 LibOS chain + sync.
    NVGspQueuePlan qPlan = {};
    nvGspBuildQueuePlan610(0u, &qPlan);
    std::vector<NVGspWprU64> r3Pages(16u, 0ull), qPages(qPlan.pageTableEntryCount, 0ull);
    const NVGa107BootBackingRequest bReq = {
        &pci, 0x800u, 0xf000u, 0x4000u, 16u * 4096u, qPlan,
        r3Pages.data(), 16u, qPages.data(), static_cast<NVU32>(qPages.size())
    };
    const NVGa107BootObligations cleanOb = {};
    const auto poolOps = bootPool->makeOps();
    NVGa107BootBacking bootBacking = {};
    NVGspLibos610Backing libos = {};
    NVGspCachedArgs610Input cachedArgs = {};
    cachedArgs.queue = qPlan;
    NVGspLibosMailboxPlan mb = {};
    checkBool("Stage 1: 17-slot IOKit boot DMA backing reserves, stages 610 LibOS, and syncs cleanly",
              nvGa107BootBackingReserve(&bootBacking, &cleanOb, &bReq, &poolOps) == NV_GA107_BACKING_OK &&
              ([&]() { cachedArgs.queueTableAddress = bootBacking.queueShared.pages[0]; return true; })() &&
              nvGa107BootBackingBindLibos610(&bootBacking, &libos) == NV_GA107_BACKING_OK &&
              nvGspStageLibos610(cachedArgs, libos, &mb) == NV_GSP_LIBOS_610_OK &&
              nvGa107BootBackingSyncForBoot(&bootBacking, &poolOps) == NV_GA107_BACKING_OK &&
              gIokit.liveBuffers == 17 && gIokit.pciRetains == 1);

    // Stage 2: Ampere CPU Interrupt Tree setup & W1C ack.
    const auto intrIo = gsp.intrIo();
    const NVU32 leafMasks[NV_GA107_CPU_INTR_LEAF_COUNT] = {0x00000004u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};
    NVGa107IntrSnapshot610 intrSnap = {};
    checkBool("Stage 2: Ampere CPU interrupt tree disables, unmasks GSP leaf, and W1C-acks pending bit",
              nvGa107IntrDisableAll610(&intrIo) == NV_INTR610_OK &&
              nvGa107IntrEnableMask610(&intrIo, 0x00000001u, leafMasks) == NV_INTR610_OK &&
              nvGa107IntrPollAndAck610(&intrIo, true, &intrSnap) == NV_INTR610_OK &&
              intrSnap.leafAcked[0] == 0x04u && gsp.intrLeaf[0] == 0u);

    // Stage 3: Runtime init + Core RM bootstrap + NV01_MEMORY_VIRTUAL (0x70).
    nvGa107RuntimeInit610(rt.get(), &gsp.initSess, 0xcaf00010u);
    gsp.tracker = &rt->events;
    const auto rmIo = gsp.rmIo();
    const auto rmTiming = gsp.rmTiming();
    const auto rmBudget = MasterGspSim::rmBudget();
    const NVGspRmBootstrap610Config coreCfg = {
        0xcaf00001u, 0xcaf00002u, 0xcaf00003u, 0xcaf00004u, 0xcaf00005u,
        1u, "ga107-e2e", 0x000000ffffffffffull, 0u, false, true, nullptr
    };
    NVGspRmBootstrap610Result coreRes = {};
    checkBool("Stage 3: Core RM bootstrap + NV01_MEMORY_VIRTUAL (0x70) succeed",
              nvGa107RuntimeBootstrapCore610(rt.get(), &rmIo, &rmTiming, &rmBudget,
                  gsp.shared.data(), static_cast<NVU32>(gsp.shared.size()),
                  &coreCfg, rmWs.get(), &coreRes, nullptr) == NV_RT610_OK &&
              rt->coreReady && rt->virtualMemAllocated);

    // Stage 4: Live 610 capability discovery (engines, SM 8.6 count, GDDR6 specs).
    NVGa107EngineRoster610 roster = {};
    NVGa107GrCaps610 grCaps = {};
    NVGa107FbCaps610 fbCaps = {};
    NVGspRpc610CallResult rpcRes = {};
    checkBool("Stage 4: Live capability queries discover GR0, COPY0/2, 16 SM 8.6 units, 4 GiB GDDR6",
              nvGspQueryGa107Engines610(&rt->session, &rmIo, &rmTiming, &rmBudget,
                  gsp.shared.data(), static_cast<NVU32>(gsp.shared.size()), &rt->core, rmWs.get(),
                  &roster, nullptr, &rpcRes) == NV_GSP_RM610_OK &&
              nvGspQueryGa107GrInfo610(&rt->session, &rmIo, &rmTiming, &rmBudget,
                  gsp.shared.data(), static_cast<NVU32>(gsp.shared.size()), &rt->core, rmWs.get(),
                  &grCaps, nullptr, &rpcRes) == NV_GSP_RM610_OK &&
              nvGspQueryGa107FbInfo610(&rt->session, &rmIo, &rmTiming, &rmBudget,
                  gsp.shared.data(), static_cast<NVU32>(gsp.shared.size()), &rt->core, rmWs.get(),
                  &fbCaps, nullptr, &rpcRes) == NV_GSP_RM610_OK &&
              roster.hasGr0 && roster.copyEngineCount == 2u &&
              grCaps.shaderPipeSubCount == 16u && grCaps.smVersion == 0x0806u &&
              fbCaps.ramSizeKiB == 4194304u);

    // Stage 5: Host GDDR6 VRAM allocator initializes from GspStaticConfigInfo & allocates 8 MiB 1080p RT!
    NVU32 vramSlot = 99u;
    NVGspWprU64 vramGpuVa = 0ull, vramFbBase = 0ull;
    NVGspMapToGpuVaResult610 mapRes = {};
    checkBool("Stage 5: Host GDDR6 allocator carves 8 MiB 1080p render target and maps NV01_MEMORY_LIST_FBMEM (0x82)",
              nvGa107VramInitFromStaticInfo610(vram.get(), &rt->staticInfo) == NV_VRAM610_OK &&
              nvGa107RuntimeAllocVidmem610(rt.get(), vram.get(), &rmIo, &rmTiming, &rmBudget,
                  gsp.shared.data(), static_cast<NVU32>(gsp.shared.size()), rmWs.get(),
                  8ull * 1024ull * 1024ull, 0x100000ull, NV_GSP_OS02_COH_UNCACHED,
                  &vramSlot, &vramGpuVa, &vramFbBase, &mapRes) == NV_RT610_OK &&
              vramSlot == 0u && vram->allocatedBytes == 8ull * 1024ull * 1024ull);

    // Stage 6: Bring up Copy-Engine (0xC7B5), Compute-Engine (0xC7C0), and 3D-Engine (0xC797) channels!
    const auto ceIo = ceHw.io(), compIo = compHw.io(), gr3dIo = gr3dHw.io();
    const auto ceTiming = ceHw.timing(), compTiming = compHw.timing(), gr3dTiming = gr3dHw.timing();
    const auto hwBudget = MasterEngineHw::budget();
    NVGa107UcDispatchContext610 ucCtx = {
        rt.get(), &rmIo, &rmTiming, &rmBudget, gsp.shared.data(), static_cast<NVU32>(gsp.shared.size()),
        rmWs.get(), &ceIo, &ceTiming, &compIo, &compTiming, &hwBudget, true
    };
    // Allocate 4 host DMA client buffers via IOKit UserClientBridge: hostSrc (slot 1), push (slot 2), fence (slot 3), qmd (slot 4).
    const NVGa107UcRegisterBufferIn rStage = {64ull * 1024ull, (NV_GSP_OS02_COH_CACHED << 2), 0u};
    const NVGa107UcRegisterBufferIn r4k = {4096ull, (NV_GSP_OS02_COH_CACHED << 2), 0u};
    NVGa107UcRegisterBufferOut oHost = {}, oPush = {}, oFence = {}, oQmd = {};
    checkBool("Stage 6a: IOKit UserClientBridge allocates & maps host staging, push, fence, and QMD DMA buffers",
              ucBridge->handleExternalMethod(&pci, &ucCtx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &rStage, sizeof(rStage), &oHost, sizeof(oHost)) == NV_GA107_UC_OK &&
              ucBridge->handleExternalMethod(&pci, &ucCtx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &r4k, sizeof(r4k), &oPush, sizeof(oPush)) == NV_GA107_UC_OK &&
              ucBridge->handleExternalMethod(&pci, &ucCtx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &r4k, sizeof(r4k), &oFence, sizeof(oFence)) == NV_GA107_UC_OK &&
              ucBridge->handleExternalMethod(&pci, &ucCtx, ucWs.get(), NV_GA107_UC_SEL_REGISTER_BUFFER, &r4k, sizeof(r4k), &oQmd, sizeof(oQmd)) == NV_GA107_UC_OK &&
              oHost.slot == 1u && oPush.slot == 2u && oFence.slot == 3u && oQmd.slot == 4u &&
              gIokit.liveBuffers == 21);

    const NVGspCeChannel610Config ceCfg = {
        0xcaf00021u, 0xcaf00022u, 0u, 0u, rt->buffers[1].mapping.hMemory,
        0x100000000ull, 64u, 0ull, roster.firstCopyEngineIndex, 1u, true, true, true, true
    };
    NVGspCeChannel610Result ceRes = {};
    const NVAmpereComputeChannelConfig610 compCfg = {
        0xcaf00031u, 0xcaf00032u, 0xcaf00033u, 0u, 0u, rt->buffers[1].mapping.hMemory,
        0x200000000ull, 64u, 0ull, 1u, true, true, true, true
    };
    NVAmpereComputeBringupResult610 compRes = {};
    const NVAmpere3dChannelConfig610 gr3dCfg = {
        0xcaf00041u, 0xcaf00042u, 0xcaf00043u, 0u, 0u, rt->buffers[1].mapping.hMemory,
        0x300000000ull, 64u, 0ull, 1u, true, true, true, true
    };
    NVAmpere3dBringupResult610 gr3dRes = {};
    checkBool("Stage 6b: Copy (0xC7B5), Compute (0xC7C0), and 3D (0xC797) channels all bring up cleanly",
              nvGa107RuntimeBringupCopyChannel610(rt.get(), &rmIo, &rmTiming, &rmBudget,
                  gsp.shared.data(), static_cast<NVU32>(gsp.shared.size()), &ceCfg, rmWs.get(), &ceRes) == NV_RT610_OK &&
              nvGa107RuntimeBringupComputeChannel610(rt.get(), &rmIo, &rmTiming, &rmBudget,
                  gsp.shared.data(), static_cast<NVU32>(gsp.shared.size()), &compCfg, rmWs.get(), &compRes) == NV_RT610_OK &&
              nvGspBringupGa107GraphicsChannel610(&rt->session, &rmIo, &rmTiming, &rmBudget,
                  gsp.shared.data(), static_cast<NVU32>(gsp.shared.size()), &rt->core, &gr3dCfg, rmWs.get(), &gr3dRes) == NV_GSP_RM610_OK);

    // Stage 7: Copy-Engine upload host staging (slot 1) -> GDDR6 VRAM (slot 0) via UserClientBridge!
    const NVGa107UcCopyBuffersIn upIn = {oHost.slot, vramSlot, 0ull, 0ull, 16384u, oPush.slot, 0u, oFence.slot, 0ull, 0u, 0u};
    NVGa107UcSubmitOut ucSubOut = {};
    checkBool("Stage 7: Copy-Engine uploads 16 KiB host sysmem -> GDDR6 VRAM with DMA cache sync",
              ucBridge->handleExternalMethod(&pci, &ucCtx, ucWs.get(), NV_GA107_UC_SEL_COPY_BUFFERS,
                                             &upIn, sizeof(upIn), &ucSubOut, sizeof(ucSubOut)) == NV_GA107_UC_OK &&
              ucSubOut.observedFenceValue == 1ull && ceHw.doorbells == 1u);

    // Stage 8: Compute-Engine SM 8.6 context init (using live grCaps.shaderPipeSubCount=16!) + QMD dispatch!
    const NVGa107UcInitComputeIn initCompIn = {
        0x1000000000ull, 0x2000000000ull, 0x3000000000ull, 0x100000ull,
        grCaps.shaderPipeSubCount, grCaps.smVersion, oPush.slot, 0x100u, oFence.slot, 0u, 0x100ull
    };
    const NVGa107UcDispatchComputeIn qmdIn = {oQmd.slot, oPush.slot, 0ull, 0x200u, oFence.slot, 0x100ull, 0u, 0u};
    checkBool("Stage 8: Compute SM 8.6 init (16 SMs) + QMD dispatch retire fences 1 & 2",
              ucBridge->handleExternalMethod(&pci, &ucCtx, ucWs.get(), NV_GA107_UC_SEL_INIT_COMPUTE,
                                             &initCompIn, sizeof(initCompIn), &ucSubOut, sizeof(ucSubOut)) == NV_GA107_UC_OK &&
              ucSubOut.observedFenceValue == 1ull &&
              ucBridge->handleExternalMethod(&pci, &ucCtx, ucWs.get(), NV_GA107_UC_SEL_DISPATCH_COMPUTE,
                                             &qmdIn, sizeof(qmdIn), &ucSubOut, sizeof(ucSubOut)) == NV_GA107_UC_OK &&
              ucSubOut.observedFenceValue == 2ull && compHw.doorbells == 2u);

    // Stage 9: 3D Graphics Engine (0xC797) 1080p BGRA8 clear + triangle draw directly into GDDR6 VRAM RT!
    NVGspCeSubmitState610 gr3dState = {};
    nvGspCeSubmitStateInit610(&gr3dState, gsp.initSess.lastClockSample);
    const NVAmpere3dColorTarget rt1080 = {vramGpuVa, 1920u, 1080u, 1920u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8};
    const NVU32 clearBlue[4] = {0x3dcccccd, 0x3e4ccccd, 0x3f4ccccd, 0x3f800000u};
    const NVAmpere3dDrawConfig triDraw = {
        rt1080, {0x44700000u, 0xc4070000u, 0x3f800000u}, {0x44700000u, 0x44070000u, 0u},
        0x600000100ull, 24u, 0x600001000ull, 32u, NV_C797_BEGIN_OP_TRIANGLES, 0u, 3u
    };
    NVAmpereComputeDispatchResult610 gr3dOut = {};
    checkBool("Stage 9: 3D Engine (0xC797) executes 1080p BGRA8 clear + triangle draw into GDDR6 VRAM",
              nvAmpere3dSubmitClearAndWait610(&gr3dRes.channel, &gr3dState, &gr3dIo, &gr3dTiming, &hwBudget,
                  &rt1080, clearBlue, oPush.gpuVa + 0x400u, 0x400u, oFence.gpuVa + 0x200u, &gr3dOut) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              gr3dOut.observedFenceValue == 1ull &&
              nvAmpere3dSubmitDrawAndWait610(&gr3dRes.channel, &gr3dState, &gr3dIo, &gr3dTiming, &hwBudget,
                  &triDraw, oPush.gpuVa + 0x600u, 0x600u, oFence.gpuVa + 0x200u, &gr3dOut) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              gr3dOut.observedFenceValue == 2ull && gr3dHw.doorbells == 2u);

    // Stage 10: PRIME Shared-Surface Offload GDDR6 VRAM (slot 0) -> Tiger Lake Intel scanout sink!
    const NVGa107SharedSinkTarget610 intelSink = {
        0x0000000280000000ull, 8ull * 1024ull * 1024ull,
        1920u, 1080u, 1920u * 4u, 4u,
        0xabcd000012340001ull, 1u, true
    };
    NVGa107SharedOffloadResult610 offloadRes = {};
    checkBool("Stage 10: PRIME offload copies 1080p BGRA8 GDDR6 -> Tiger Lake sink and authorizes Intel flip",
              nvGa107OffloadFrameToIntelSink610(rt.get(), &ceIo, &ceTiming, &hwBudget,
                  vramSlot, 0ull, oPush.slot, 0x800u, oFence.slot, 0ull, &intelSink, &offloadRes) == NV_RT610_OK &&
              offloadRes.frameBytes == 1920u * 1080u * 4u &&
              offloadRes.ceSubmit.observedFenceValue == 2ull &&
              offloadRes.copyLifetime.phase == NV_INTEL_COPY_PHASE_RETIRED_FOR_INTEL &&
              offloadRes.handoff.phase == NV_INTEL_HANDOFF_PHASE_NVIDIA_RETIRED &&
              offloadRes.intelFlipAuthorized && ceHw.doorbells == 2u);

    // Stage 11: UserClient GET_STATUS verifies full live job & buffer counters before teardown.
    NVGa107UcStatusOut statusOut = {};
    checkBool("Stage 11: SEL_GET_STATUS reports 5 buffers (1 GDDR6 + 4 host), 2 CE jobs, 2 Compute jobs",
              ucBridge->handleExternalMethod(&pci, &ucCtx, ucWs.get(), NV_GA107_UC_SEL_GET_STATUS,
                                             nullptr, 0u, &statusOut, sizeof(statusOut)) == NV_GA107_UC_OK &&
              statusOut.activeBuffers == 5u && statusOut.quarantinedBuffers == 0u &&
              statusOut.ceCompletedJobs == 2u && statusOut.computeCompletedJobs == 2u);

    // Stage 12: Strict reverse-order full-stack teardown!
    NVGspRmTeardown610Result td3d = {}, tdVram = {};
    NVGa107RuntimeTeardownReport610 tdRt = {};
    NVGa107BootBackingReleaseReport bootRep = {};
    checkBool("Stage 12a: 3D channel and GDDR6 VRAM buffer tear down cleanly returning 8 MiB to pool",
              nvGspTeardownGa107GraphicsChannel610(&rt->session, &rmIo, &rmTiming, &rmBudget,
                  gsp.shared.data(), static_cast<NVU32>(gsp.shared.size()), &gr3dRes.channel, rmWs.get(), &td3d) == NV_GSP_RM610_OK &&
              td3d.freedCount == 3u &&
              nvGa107RuntimeFreeVidmem610(rt.get(), vram.get(), &rmIo, &rmTiming, &rmBudget,
                  gsp.shared.data(), static_cast<NVU32>(gsp.shared.size()), rmWs.get(),
                  vramSlot, vramFbBase, &tdVram) == NV_RT610_OK &&
              vram->allocatedBytes == 0ull && vram->blockCount == 1u);

    checkBool("Stage 12b: UserClient close tears down Compute/Copy/4 host buffers/VirtualMem/Core RM",
              ucBridge->closeClientAndTeardown(&ucCtx, &tdRt) == kIOReturnSuccess &&
              tdRt.freedChannels == 2u && tdRt.freedBuffers == 4u &&
              tdRt.virtualMemFreed && tdRt.coreFreed &&
              ucBridge->activeBackingCount() == 0u && gsp.activeHandles.empty());

    checkBool("Stage 12c: Interrupt disable + 17-slot boot backing release leave ZERO leaked IOKit objects",
              nvGa107IntrDisableAll610(&intrIo) == NV_INTR610_OK &&
              nvGa107BootBackingReleaseEligible(&bootBacking, &cleanOb, &poolOps, &bootRep) == NV_GA107_BACKING_OK &&
              bootRep.releasedSlots == 17u && bootRep.providerReleased &&
              gIokit.liveBuffers == 0 && gIokit.liveMappers == 0 &&
              gIokit.liveDmaCommands == 0 && gIokit.activeDmaBindings == 0 &&
              gIokit.pciRetains == 1 && gIokit.pciReleases == 1);

    // Additional accounting assertions to lock exact pipeline throughput.
    checkBool("Total 610.57.04 RPC round-trips >= 45 across full boot-to-offload-to-teardown lifecycle",
              gsp.totalRpcs >= 45u);
    checkBool("Exact DMA cache sync accounting: 17 boot + 8 UserClient OUT, 3 UserClient IN (skipping VRAM slot 0)",
              gIokit.syncOutCalls == 25 && gIokit.syncInCalls == 3);
    checkBool("All 3 GPU engines rang BAR0 doorbell 0x00B80090 (2 CE + 2 Compute + 2 3D = 6 jobs)",
              ceHw.doorbells == 2u && compHw.doorbells == 2u && gr3dHw.doorbells == 2u);
    checkBool("Event tracker recorded 0 faults, 0 Xids, and kept submission allowed throughout",
              nvGspEventTracker610SubmissionAllowed(&rt->events) && !rt->events.rcFaulted && !rt->events.fatalGspEventObserved);
    checkBool("VRAM allocator preserved 1 protected WPR2 span and 0 quarantined bytes",
              vram->protectedCount == 1u && vram->quarantinedBytes == 0ull);
    checkBool("Boot backing generation reached 1 and marked inactive after final release",
              bootBacking.generation == 1u && !bootBacking.active);
    checkBool("Zero RM handles leaked across entire 45+ RPC lifecycle",
              gsp.activeHandles.empty());
}

int main()
{
    runMasterFullStackPipeline();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
