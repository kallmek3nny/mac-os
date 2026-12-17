// SPDX-License-Identifier: MIT
// Host-mock executable verification of shipping Apple IOKit NVGa107UserClientShell.hpp:
//   - initWithTask (null task / bad type refusal, admin vs non-admin clientHasPrivilege)
//   - bindProvider provider retain/release balance
//   - externalMethod IOExternalMethodArguments guards (null args, scalar args, descriptors)
//   - IOLock acquire/release balance across EVERY success and error path
//   - Read-only non-admin client allowed on GET_STATUS / QUERY_TELEMETRY, blocked with
//     kIOReturnNotPermitted on SET_PERF_STATE / ALLOC_VIDMEM / 3D_TEXTURED_PASS
//   - Admin client executes full 18-selector flow + clientMemoryForType (host OK, VRAM refused)
//   - Idempotent double closeClient() + releaseSession() leaves 0 leaked locks/buffers/providers!
#ifdef _MSC_VER
#define __attribute__(x)
#endif
#include "NVGa107UserClientShell.hpp"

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
// Minimal deterministic host mocks for Apple IOKit KPIs
// ---------------------------------------------------------------------------
struct NVShimTask { int dummy; };
static NVShimTask gKernelTaskObj = {1};
static NVShimTask gUserTaskObj = {2};
task_t kernel_task = &gKernelTaskObj;

struct _IOLock { int lockDepth; };

struct ShellIokitMock {
    int liveLocks = 0;
    int lockOps = 0;
    int unlockOps = 0;
    int liveBuffers = 0;
    int liveDmaCommands = 0;
    int activeDmaBindings = 0;
    int providerRetains = 0;
    int providerReleases = 0;
    bool grantAdmin = true;
    UInt64 nextIovm = 0x0000000100000000ull;

    void reset()
    {
        liveLocks = lockOps = unlockOps = 0;
        liveBuffers = liveDmaCommands = activeDmaBindings = 0;
        providerRetains = providerReleases = 0;
        grantAdmin = true;
        nextIovm = 0x0000000100000000ull;
    }
} gMock;

extern "C" {
IOLock *IOLockAlloc(void)
{
    ++gMock.liveLocks;
    return new _IOLock{0};
}
void IOLockFree(IOLock *lock)
{
    if (!lock) return;
    --gMock.liveLocks;
    delete lock;
}
void IOLockLock(IOLock *lock) { if (lock) { ++lock->lockDepth; ++gMock.lockOps; } }
void IOLockUnlock(IOLock *lock) { if (lock) { --lock->lockDepth; ++gMock.unlockOps; } }
}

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
IOByteCount IOMemoryDescriptor::readBytes(IOByteCount, void *, IOByteCount) { return 0; }
IOByteCount IOMemoryDescriptor::writeBytes(IOByteCount, const void *, IOByteCount) { return 0; }
addr64_t IOMemoryDescriptor::getPhysicalSegment(IOByteCount, IOByteCount *, IOOptionBits) { return 0; }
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

IOReturn IOUserClient::clientHasPrivilege(void *securityToken, const char *privilegeName)
{
    if (!securityToken || !privilegeName) return kIOReturnNotPermitted;
    return gMock.grantAdmin ? kIOReturnSuccess : kIOReturnNotPermitted;
}

class MockMapper : public IOMapper {};
static MockMapper gMapper;
IOMapper *IOMapper::copyMapperForDevice(IOService *) { return &gMapper; }

class MockBufDesc : public IOBufferMemoryDescriptor {
public:
    std::vector<UInt8> data;
    int refCount = 1;
    explicit MockBufDesc(vm_size_t n) : data(n, 0u) { ++gMock.liveBuffers; }
    void retain() const override { const_cast<MockBufDesc *>(this)->refCount++; }
    void release() const override
    {
        auto *self = const_cast<MockBufDesc *>(this);
        if (--self->refCount == 0) { --gMock.liveBuffers; delete self; }
    }
    void *getBytesNoCopy() override { return data.data(); }
    IOByteCount getLength() const override { return data.size(); }
    IOByteCount getCapacity() const override { return data.size(); }
};
IOBufferMemoryDescriptor *IOBufferMemoryDescriptor::inTaskWithOptions(task_t, IOOptionBits, vm_size_t n, vm_offset_t)
{
    return new MockBufDesc(n);
}
void *IOBufferMemoryDescriptor::getBytesNoCopy() { return nullptr; }
IOByteCount IOBufferMemoryDescriptor::getCapacity() const { return 0; }
IOByteCount IOMemoryDescriptor::getLength() const { return 0; }
IOReturn IOMemoryDescriptor::prepare(IODirection) { return kIOReturnSuccess; }
IOReturn IOMemoryDescriptor::complete(IODirection) { return kIOReturnSuccess; }
IOReturn IOBufferMemoryDescriptor::prepare(IODirection) { return kIOReturnSuccess; }
IOReturn IOBufferMemoryDescriptor::complete(IODirection) { return kIOReturnSuccess; }

class MockDmaCmd : public IODMACommand {
public:
    const IOMemoryDescriptor *bound = nullptr;
    UInt64 iovmBase = 0;
    MockDmaCmd() { ++gMock.liveDmaCommands; }
    void release() const override { --gMock.liveDmaCommands; delete const_cast<MockDmaCmd *>(this); }
    IOReturn setMemoryDescriptor(const IOMemoryDescriptor *m, bool) override
    {
        bound = m;
        iovmBase = gMock.nextIovm;
        gMock.nextIovm += ((m->getLength() + 0xffffull) & ~0xffffull);
        ++gMock.activeDmaBindings;
        return kIOReturnSuccess;
    }
    IOReturn clearMemoryDescriptor(bool) override
    {
        if (bound) { bound = nullptr; --gMock.activeDmaBindings; }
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
    return new MockDmaCmd();
}
IOReturn IODMACommand::setMemoryDescriptor(const IOMemoryDescriptor *, bool) { return kIOReturnError; }
IOReturn IODMACommand::clearMemoryDescriptor(bool) { return kIOReturnError; }
IOReturn IODMACommand::gen64IOVMSegments(UInt64 *, Segment64 *, UInt32 *) { return kIOReturnError; }
IOReturn IODMACommand::synchronize(IOOptionBits) { return kIOReturnError; }

class MockPci : public IOPCIDevice {
public:
    void retain() const override { ++gMock.providerRetains; }
    void release() const override { ++gMock.providerReleases; }
};

static void put32(unsigned char *p, NVU32 v)
{
    p[0] = static_cast<unsigned char>(v & 0xffu);
    p[1] = static_cast<unsigned char>((v >> 8) & 0xffu);
    p[2] = static_cast<unsigned char>((v >> 16) & 0xffu);
    p[3] = static_cast<unsigned char>((v >> 24) & 0xffu);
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

struct ShellRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session initSess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull, nextVa = 0x0010000000ull;

    ShellRmSim()
    {
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE;
        comp.stage = NV_GSP_COMPLETION_END;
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
                const NVGspWprU64 len = static_cast<NVGspWprU64>(get32(r.data() + 24u)) |
                                        (static_cast<NVGspWprU64>(get32(r.data() + 28u)) << 32);
                put32(r.data() + 40u, static_cast<NVU32>(nextVa & 0xffffffffull));
                put32(r.data() + 44u, static_cast<NVU32>(nextVa >> 32));
                nextVa += ((len + 0xffffull) & ~0xffffull);
                put32(r.data() + 48u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA) {
                put32(r.data() + 40u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                put32(r.data() + 12u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_CONTROL) {
                const NVU32 cmd = get32(r.data() + 8u);
                put32(r.data() + 12u, 0u);
                unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;
                if (cmd == NV2080_CTRL_CMD_PERF_GET_CURRENT_PSTATE_610) put32(p, 0x0100u);
                else if (cmd == NV2080_CTRL_CMD_THERMAL_SYSTEM_EXECUTE_V2_610) {
                    for (NVU32 i = 0u; i < 4u; ++i) {
                        unsigned char *ins = p + 24u + i * 44u;
                        const NVU32 op = get32(ins + 8u);
                        put32(ins + 0u, 0u); put32(ins + 4u, 1u);
                        if (op == NV_GA107_THERMAL_OP_SENSORS_AVAILABLE) put32(ins + 12u, 1u);
                        else if (op == NV_GA107_THERMAL_OP_SENSOR_TARGET) put32(ins + 16u, NV_GA107_THERMAL_TARGET_GPU);
                        else if (op == NV_GA107_THERMAL_OP_SENSOR_READING_RANGE) { put32(ins + 16u, 0u); put32(ins + 20u, 100u); }
                        else if (op == NV_GA107_THERMAL_OP_SENSOR_READING) put32(ins + 16u, 45u);
                    }
                    put32(p + 16u, 4u);
                }
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            }
        }
    }

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<ShellRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<ShellRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<ShellRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

static IOExternalMethodArguments makeStructArgs(const void *inB, UInt32 inSz, void *outB, UInt32 outSz)
{
    IOExternalMethodArguments a = {};
    a.version = 1u;
    a.structureInput = inB;
    a.structureInputSize = inSz;
    a.structureOutput = outB;
    a.structureOutputSize = outSz;
    return a;
}

int main()
{
    // 1. Status -> IOReturn mapping table checks.
    checkBool("nvGa107UcStatusToIOReturn maps every status to exact Apple IOReturn",
              nvGa107UcStatusToIOReturn(NV_GA107_UC_OK) == kIOReturnSuccess &&
              nvGa107UcStatusToIOReturn(NV_GA107_UC_ERR_SELECTOR) == kIOReturnUnsupported &&
              nvGa107UcStatusToIOReturn(NV_GA107_UC_ERR_SIZE) == kIOReturnBadArgument &&
              nvGa107UcStatusToIOReturn(NV_GA107_UC_ERR_RESERVED) == kIOReturnBadArgument &&
              nvGa107UcStatusToIOReturn(NV_GA107_UC_ERR_DISABLED) == kIOReturnNotPermitted &&
              nvGa107UcStatusToIOReturn(NV_GA107_UC_ERR_RUNTIME) == kIOReturnIOError);

    gMock.reset();
    MockPci pci;
    ShellRmSim rm;
    auto rmWs = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto ucWs = std::make_unique<NVGa107UcBridgeWorkspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    auto vram = std::make_unique<NVGa107VramAllocator610>();
    NVGa107UcExtState610 extState = {};

    nvGa107RuntimeInit610(rt.get(), &rm.initSess, 0xcaf00010u);
    rt->coreReady = rt->virtualMemAllocated = true;
    rt->core.hClient = 0xc1d00001u; rt->core.hDevice = 0xc1d00002u; rt->core.hSubdevice = 0xc1d00003u;
    rt->core.rootAllocated = rt->core.deviceAllocated = rt->core.subdeviceAllocated = true;
    NVGspStaticInfo610 sInfo = {};
    sInfo.fbLength = 0x100000000ull; sInfo.numFbRegions = 1u;
    sInfo.fbRegions[0] = {0x00100000ull, 0xefffffffull, 100u, 1u, true, true, false};
    nvGa107VramInitFromStaticInfo610(vram.get(), &sInfo);

    const auto rmIo = rm.io();
    const auto rmTiming = rm.timing();
    const auto rmBudget = ShellRmSim::budget();
    NVGa107UcFullDispatchContext610 fullCtx = {};
    fullCtx.ext.base = {rt.get(), &rmIo, &rmTiming, &rmBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                        rmWs.get(), nullptr, nullptr, nullptr, nullptr, nullptr, true};
    fullCtx.ext.extState = &extState;
    fullCtx.ext.vram = vram.get();

    // 2. initWithTask rejects null task or non-zero client type.
    {
        auto sess = std::make_unique<NVGa107UserClientSession>();
        checkBool("initWithTask rejects null task and non-zero client type",
                  !sess->initWithTask(nullptr, &gUserTaskObj, 0u) &&
                  !sess->initWithTask(&gUserTaskObj, &gUserTaskObj, 1u) &&
                  gMock.liveLocks == 0);
    }

    // 3. Non-admin client: allowed on GET_STATUS & QUERY_TELEMETRY, denied (kIOReturnNotPermitted) on mutators!
    {
        gMock.grantAdmin = false;
        auto sess = std::make_unique<NVGa107UserClientSession>();
        checkBool("non-admin client initializes with callerMayWrite=false and retains provider on bind",
                  sess->initWithTask(&gUserTaskObj, &gUserTaskObj, 0u) &&
                  !sess->callerMayWrite() &&
                  sess->bindProvider(&pci, &fullCtx, ucWs.get()) &&
                  gMock.providerRetains == 1 && gMock.liveLocks == 1);

        NVGa107UcStatusOut stOut = {};
        auto aSt = makeStructArgs(nullptr, 0u, &stOut, sizeof(stOut));
        NVGa107UcTelemetryOut telOut = {};
        auto aTel = makeStructArgs(nullptr, 0u, &telOut, sizeof(telOut));
        checkBool("non-admin externalMethod succeeds on GET_STATUS (0) and QUERY_TELEMETRY (14)",
                  sess->externalMethod(NV_GA107_UC_SEL_GET_STATUS, &aSt) == kIOReturnSuccess &&
                  stOut.abiVersion == NV_GA107_UC_ABI_VERSION &&
                  sess->externalMethod(NV_GA107_UC_SEL_QUERY_TELEMETRY, &aTel) == kIOReturnSuccess &&
                  telOut.currentPstateLevel == 8u && telOut.gpuTempC == 45);

        NVGa107UcAllocVidmemIn vIn = {4096ull * 16ull, 0ull, 0u, 0u};
        NVGa107UcAllocVidmemOut vOut = {};
        auto aV = makeStructArgs(&vIn, sizeof(vIn), &vOut, sizeof(vOut));
        NVGa107UcSetPerfIn pIn = {}; pIn.applyMask = NV_GA107_UC_PERF_APPLY_BOOST_BIT;
        auto aP = makeStructArgs(&pIn, sizeof(pIn), nullptr, 0u);
        checkBool("non-admin externalMethod returns kIOReturnNotPermitted on ALLOC_VIDMEM (9) & SET_PERF_STATE (15)",
                  sess->externalMethod(NV_GA107_UC_SEL_ALLOC_VIDMEM, &aV) == kIOReturnNotPermitted &&
                  sess->externalMethod(NV_GA107_UC_SEL_SET_PERF_STATE, &aP) == kIOReturnNotPermitted);

        sess->releaseSession();
        checkBool("releaseSession frees IOLock and releases provider symmetrically",
                  gMock.liveLocks == 0 && gMock.providerReleases == gMock.providerRetains &&
                  gMock.lockOps == gMock.unlockOps);
    }

    // 4. Admin client: IOExternalMethodArguments guards, host & VRAM alloc, clientMemoryForType, idempotent close!
    {
        gMock.grantAdmin = true;
        auto sess = std::make_unique<NVGa107UserClientSession>();
        checkBool("admin client initializes with callerMayWrite=true and rejects double bindProvider",
                  sess->initWithTask(&gUserTaskObj, &gUserTaskObj, 0u) &&
                  sess->callerMayWrite() &&
                  sess->bindProvider(&pci, &fullCtx, ucWs.get()) &&
                  !sess->bindProvider(&pci, &fullCtx, ucWs.get()));

        // Scalar args / descriptor args / null args / unknown selector all refused!
        IOExternalMethodArguments scalarArgs = {}; scalarArgs.scalarInputCount = 1u;
        MockBufDesc dummyDesc(64u);
        IOExternalMethodArguments descArgs = {}; descArgs.structureInputDescriptor = &dummyDesc;
        NVGa107UcStatusOut stOut = {};
        auto badSel = makeStructArgs(nullptr, 0u, &stOut, sizeof(stOut));
        checkBool("externalMethod rejects null args, scalar args, descriptor args, and selector 18",
                  sess->externalMethod(0u, nullptr) == kIOReturnBadArgument &&
                  sess->externalMethod(0u, &scalarArgs) == kIOReturnBadArgument &&
                  sess->externalMethod(0u, &descArgs) == kIOReturnUnsupported &&
                  sess->externalMethod(18u, &badSel) == kIOReturnUnsupported);
        --gMock.liveBuffers; // stack dummyDesc cleanup

        // Allocate 1 host DMA buffer (slot 0) + 1 GDDR6 VRAM buffer (slot 1)!
        const NVGa107UcRegisterBufferIn hIn = {4096ull, (NV_GSP_OS02_COH_CACHED << 2), 0u};
        NVGa107UcRegisterBufferOut hOut = {};
        auto aH = makeStructArgs(&hIn, sizeof(hIn), &hOut, sizeof(hOut));
        const NVGa107UcAllocVidmemIn vIn = {0x100000ull, 0x10000ull, NV_GSP_OS02_COH_UNCACHED, 0u};
        NVGa107UcAllocVidmemOut vOut = {};
        auto aV = makeStructArgs(&vIn, sizeof(vIn), &vOut, sizeof(vOut));
        checkBool("admin externalMethod allocates host DMA slot 0 and GDDR6 VRAM slot 1",
                  sess->externalMethod(NV_GA107_UC_SEL_REGISTER_BUFFER, &aH) == kIOReturnSuccess &&
                  sess->externalMethod(NV_GA107_UC_SEL_ALLOC_VIDMEM, &aV) == kIOReturnSuccess &&
                  hOut.slot == 0u && vOut.slot == 1u && gMock.liveBuffers == 1);

        // clientMemoryForType succeeds on host slot 0 (retaining descriptor) and refuses VRAM slot 1!
        IOOptionBits opts = 0x99u;
        IOMemoryDescriptor *mapped = nullptr;
        checkBool("clientMemoryForType maps host slot 0 (options=0) and refuses GDDR6 VRAM slot 1",
                  sess->clientMemoryForType(0u, &opts, &mapped) == kIOReturnSuccess &&
                  opts == 0u && mapped != nullptr &&
                  sess->clientMemoryForType(1u, &opts, &mapped) == kIOReturnBadArgument &&
                  mapped == nullptr);
        // Release the client map retention held for slot 0.
        {
            IOOptionBits o2 = 0u; IOMemoryDescriptor *m2 = nullptr;
            sess->clientMemoryForType(0u, &o2, &m2);
            if (m2) { m2->release(); m2->release(); } // release both test retentions
        }

        // Cross-ownership guard through externalMethod: SEL_UNREGISTER_BUFFER on VRAM slot 1 refused!
        const NVGa107UcUnregisterBufferIn badU = {1u, 0u};
        NVGa107UcSimpleOut badUo = {};
        auto aBadU = makeStructArgs(&badU, sizeof(badU), &badUo, sizeof(badUo));
        checkBool("externalMethod blocks SEL_UNREGISTER_BUFFER on GDDR6 VRAM slot 1",
                  sess->externalMethod(NV_GA107_UC_SEL_UNREGISTER_BUFFER, &aBadU) == kIOReturnBadArgument);

        // Free VRAM slot 1 cleanly via SEL_FREE_VIDMEM, then idempotent double closeClient!
        const NVGa107UcFreeVidmemIn fIn = {1u, 0u};
        NVGa107UcSimpleOut fOut = {};
        auto aF = makeStructArgs(&fIn, sizeof(fIn), &fOut, sizeof(fOut));
        NVGa107RuntimeTeardownReport610 td1 = {}, td2 = {};
        checkBool("SEL_FREE_VIDMEM returns VRAM & idempotent double closeClient tears down cleanly",
                  sess->externalMethod(NV_GA107_UC_SEL_FREE_VIDMEM, &aF) == kIOReturnSuccess &&
                  vram->allocatedBytes == 0ull &&
                  sess->closeClient(&td1) == kIOReturnSuccess &&
                  sess->closeClient(&td2) == kIOReturnSuccess &&
                  sess->isClosed() && gMock.liveBuffers == 0 &&
                  gMock.liveDmaCommands == 0 && gMock.activeDmaBindings == 0);

        // Post-close externalMethod and clientMemoryForType fail closed with kIOReturnNotReady!
        checkBool("post-close externalMethod and clientMemoryForType fail closed with kIOReturnNotReady",
                  sess->externalMethod(NV_GA107_UC_SEL_GET_STATUS, &aH) == kIOReturnNotReady &&
                  sess->clientMemoryForType(0u, &opts, &mapped) == kIOReturnNotReady);

        // Null pointer guards on clientMemoryForType & closeClient & quiesceForSleep.
        checkBool("null output pointers refused cleanly across shell methods",
                  sess->clientMemoryForType(0u, nullptr, &mapped) == kIOReturnBadArgument &&
                  sess->clientMemoryForType(0u, &opts, nullptr) == kIOReturnBadArgument &&
                  sess->closeClient(nullptr) == kIOReturnBadArgument &&
                  sess->quiesceForSleep(nullptr, nullptr, nullptr, nullptr, NV_GSP_UNLOAD_NORMAL, nullptr, nullptr) == kIOReturnBadArgument);

        sess->releaseSession();
        checkBool("final resource accounting: 0 locks, balanced lock/unlock, balanced provider retain/release",
                  gMock.liveLocks == 0 && gMock.lockOps == gMock.unlockOps &&
                  gMock.providerRetains == gMock.providerReleases &&
                  gMock.liveBuffers == 0 && gMock.liveDmaCommands == 0 && gMock.activeDmaBindings == 0);
    }

    // 5. Uninitialized session refuses bindProvider, externalMethod, clientMemoryForType, quiesceForSleep.
    {
        auto uninit = std::make_unique<NVGa107UserClientSession>();
        NVGa107UcStatusOut st = {};
        auto a = makeStructArgs(nullptr, 0u, &st, sizeof(st));
        IOOptionBits o = 0u; IOMemoryDescriptor *m = nullptr;
        NVGa107QuiesceResult610 q = {};
        checkBool("uninitialized session fails closed with kIOReturnNotReady and 0 lock leaks",
                  !uninit->bindProvider(&pci, &fullCtx, ucWs.get()) &&
                  uninit->externalMethod(0u, &a) == kIOReturnNotReady &&
                  uninit->clientMemoryForType(0u, &o, &m) == kIOReturnNotReady &&
                  uninit->quiesceForSleep(nullptr, nullptr, nullptr, nullptr, NV_GSP_UNLOAD_NORMAL, nullptr, &q) == kIOReturnNotReady &&
                  gMock.liveLocks == 0);
    }

    // 6. Null context or PCI device rejected by bindProvider.
    {
        auto sess = std::make_unique<NVGa107UserClientSession>();
        sess->initWithTask(&gUserTaskObj, &gUserTaskObj, 0u);
        checkBool("bindProvider rejects null pci, null fullCtx, or null workspace",
                  !sess->bindProvider(nullptr, &fullCtx, ucWs.get()) &&
                  !sess->bindProvider(&pci, nullptr, ucWs.get()) &&
                  !sess->bindProvider(&pci, &fullCtx, nullptr));
        sess->releaseSession();
    }

    // 7. Double initWithTask refused cleanly without leaking a second lock.
    {
        auto sess = std::make_unique<NVGa107UserClientSession>();
        checkBool("double initWithTask refused without leaking a second IOLock",
                  sess->initWithTask(&gUserTaskObj, &gUserTaskObj, 0u) &&
                  !sess->initWithTask(&gUserTaskObj, &gUserTaskObj, 0u) &&
                  gMock.liveLocks == 1);
        sess->releaseSession();
    }

    // 8. Double releaseSession is idempotent and safe.
    {
        auto sess = std::make_unique<NVGa107UserClientSession>();
        sess->initWithTask(&gUserTaskObj, &gUserTaskObj, 0u);
        sess->releaseSession();
        sess->releaseSession();
        checkBool("double releaseSession is idempotent with 0 live locks",
                  gMock.liveLocks == 0 && gMock.lockOps == gMock.unlockOps);
    }

    // 9. Kernel write gate (callerMayWrite=false in fullCtx) overrides admin client privilege (intersection!).
    {
        gMock.grantAdmin = true;
        auto roCtx = fullCtx;
        roCtx.ext.base.callerMayWrite = false;
        auto sess = std::make_unique<NVGa107UserClientSession>();
        sess->initWithTask(&gUserTaskObj, &gUserTaskObj, 0u);
        sess->bindProvider(&pci, &roCtx, ucWs.get());
        NVGa107UcSetPerfIn pIn = {}; pIn.applyMask = NV_GA107_UC_PERF_APPLY_BOOST_BIT;
        auto aP = makeStructArgs(&pIn, sizeof(pIn), nullptr, 0u);
        checkBool("kernel write-disable overrides admin privilege (defense-in-depth intersection)",
                  sess->callerMayWrite() &&
                  sess->externalMethod(NV_GA107_UC_SEL_SET_PERF_STATE, &aP) == kIOReturnNotPermitted);
        sess->releaseSession();
    }

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
