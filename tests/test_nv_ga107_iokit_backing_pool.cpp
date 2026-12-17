// SPDX-License-Identifier: MIT
// Executable host-mock verification of the REAL shipping IOKit DMA layer in
// phase0-kext/NVGa107MappedDma.hpp (NVGa107MappedDma, NVGa107PagedDma, and
// NVGa107IokitBackingPool) driven directly through NVGa107BootBacking.hpp!
//
// Compiles NVGa107MappedDma.hpp verbatim against tests/kextshim/ and provides
// stateful in-memory mock implementations of IOBufferMemoryDescriptor,
// IOMapper, IODMACommand, and IOPCIDevice to verify exact refcount,
// setMemoryDescriptor/clearMemoryDescriptor balance, multi-batch (>32 segments)
// 4 KiB page flattening, rollback on failure, and obligation-gated teardown.

#if defined(_MSC_VER) && !defined(__clang__)
#ifndef __attribute__
#define __attribute__(x)
#endif
#endif

#include "NVGa107MappedDma.hpp"
#include <cstdio>
#include <cstring>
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

struct IokitMockState {
    int liveBuffers = 0;
    int liveMappers = 0;
    int liveDmaCommands = 0;
    int activeDmaBindings = 0;
    int pciRetains = 0;
    int pciReleases = 0;
    int syncOutCalls = 0;
    int genSegmentsCalls = 0;

    int allocCount = 0;
    int failBufferAt = 0;
    int failMapperAt = 0;
    int failBindAt = 0;
    int failSyncAt = 0;
    bool injectMisalignedSegment = false;
    bool injectMultiBatchPaged = false;
    bool injectTwoSegmentSplit = false;
    bool injectOverrunSegment = false;
    UInt64 nextIova = 0x100000000ull;

    void reset() { *this = {}; }
};

static IokitMockState gMock;

class MockPciDevice : public IOPCIDevice {
public:
    void retain() const override { ++gMock.pciRetains; }
    void release() const override { ++gMock.pciReleases; }
};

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
    MockBufferDesc(vm_size_t bytes) : storage(bytes, 0), len(bytes) { ++gMock.liveBuffers; }
    ~MockBufferDesc() override { --gMock.liveBuffers; }
    void release() const override { delete this; }
    void *getBytesNoCopy() override { return storage.empty() ? nullptr : storage.data(); }
    vm_size_t getCapacity() const override { return len; }
    IOByteCount getLength() const override { return len; }
};

class MockDmaCommand : public IODMACommand {
public:
    UInt64 maxTransfer;
    UInt32 align;
    const IOMemoryDescriptor *bound = nullptr;
    UInt64 baseIova = 0;
    std::vector<Segment64> segs;

    MockDmaCommand(UInt64 maxT, UInt32 al) : maxTransfer(maxT), align(al) { ++gMock.liveDmaCommands; }
    ~MockDmaCommand() override { --gMock.liveDmaCommands; }
    void release() const override { delete this; }

    IOReturn setMemoryDescriptor(const IOMemoryDescriptor *mem, bool) override
    {
        if (gMock.failBindAt && gMock.allocCount == gMock.failBindAt)
            return kIOReturnNoMemory;
        bound = mem;
        ++gMock.activeDmaBindings;
        const UInt64 bytes = mem->getLength();
        segs.clear();
        if (gMock.injectTwoSegmentSplit && bytes >= 8192u) {
            segs.push_back({gMock.nextIova, 4096u});
            segs.push_back({gMock.nextIova + 0x5000ull, bytes - 4096u});
            gMock.nextIova += 0x20000ull;
        } else if (gMock.injectMultiBatchPaged && bytes >= 40u * 4096u) {
            // Split into 1-page noncontiguous segments (>32 segments -> multiple batches!).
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
            if (gMock.injectMisalignedSegment) iova |= 1ull;
            const UInt64 segLen = gMock.injectOverrunSegment ? (bytes + 4096u) : bytes;
            segs.push_back({iova, segLen});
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
            if (cursor < *offset) {
                cursor += seg.fLength;
                continue;
            }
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
        if (gMock.failSyncAt && gMock.syncOutCalls == gMock.failSyncAt)
            return kIOReturnIOError;
        return kIOReturnSuccess;
    }
};

// Base shim virtual definitions needed by linker on Windows.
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
IOBufferMemoryDescriptor *IOBufferMemoryDescriptor::inTaskWithOptions(
    task_t, IOOptionBits, vm_size_t capacity, vm_offset_t)
{
    ++gMock.allocCount;
    if (gMock.failBufferAt && gMock.allocCount == gMock.failBufferAt)
        return nullptr;
    return new MockBufferDesc(capacity);
}

IOMapper *IOMapper::copyMapperForDevice(IOService *)
{
    if (gMock.failMapperAt && gMock.allocCount == gMock.failMapperAt)
        return nullptr;
    return new MockMapper();
}

bool IODMACommand::OutputHost64(IODMACommand *, Segment64, void *, UInt32) { return true; }
IODMACommand *IODMACommand::withSpecification(
    SegmentFunction, UInt8, UInt64, MappingOptions, UInt64 maxTransferSize,
    UInt32 alignment, IOMapper *, void *)
{
    return new MockDmaCommand(maxTransferSize, alignment);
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
// Tests exercising REAL NVGa107MappedDma, NVGa107PagedDma, NVGa107IokitBackingPool
// ---------------------------------------------------------------------------

static void testPagedDmaMultiBatchAndRefusals()
{
    gMock.reset();
    MockPciDevice pci;

    // 1. Multi-batch paged mapping: 64 noncontiguous 4 KiB segments (> kSegmentBatch=32 -> 2 batches!).
    {
        gMock.injectMultiBatchPaged = true;
        NVGa107PagedDma paged;
        std::vector<UInt64> pages(64u, 0ull);
        UInt32 pageCount = 0u;
        checkBool("NVGa107PagedDma allocates 64-page buffer",
                  paged.allocate(64u * 4096u) == kIOReturnSuccess && paged.cpuBytes() != nullptr);
        checkBool("NVGa107PagedDma flattens 64 noncontiguous segments across 2 gen64IOVMSegments batches",
                  paged.map(&pci, pages.data(), 64u, &pageCount) == kIOReturnSuccess &&
                  pageCount == 64u && gMock.genSegmentsCalls == 2 &&
                  pages[0] != 0ull && pages[1] == pages[0] + 0x3000ull &&
                  pages[63] == pages[0] + 63ull * 0x3000ull && gMock.liveMappers == 0);
        checkBool("NVGa107PagedDma synchronize(kIODirectionOut) succeeds",
                  paged.synchronize(kIODirectionOut) == kIOReturnSuccess && gMock.syncOutCalls == 1);
        checkBool("NVGa107PagedDma rejects invalid synchronize direction",
                  paged.synchronize(kIODirectionInOut) == kIOReturnBadArgument);
        paged.release();
        checkBool("NVGa107PagedDma release leaves zero buffers, mappers, commands, or bindings",
                  gMock.liveBuffers == 0 && gMock.liveMappers == 0 &&
                  gMock.liveDmaCommands == 0 && gMock.activeDmaBindings == 0);
    }

    // 2. Non-4K size, missing mapper, bind failure, and misaligned segment all roll back with zero leaks!
    {
        gMock.reset();
        NVGa107PagedDma paged;
        checkBool("non-4K byte size refused by NVGa107PagedDma::allocate",
                  paged.allocate(4097u) == kIOReturnBadArgument && gMock.liveBuffers == 0);

        gMock.failMapperAt = 1;
        std::vector<UInt64> pages(4u, 0ull);
        UInt32 count = 0u;
        checkBool("missing IOMapper rolls back backing cleanly",
                  paged.allocate(4u * 4096u) == kIOReturnSuccess &&
                  paged.map(&pci, pages.data(), 4u, &count) == kIOReturnNoDevice &&
                  gMock.liveBuffers == 0 && gMock.liveMappers == 0 && gMock.liveDmaCommands == 0);

        gMock.reset();
        gMock.failBindAt = 1;
        checkBool("setMemoryDescriptor failure rolls back DMA command and buffer with zero bindings",
                  paged.allocate(4u * 4096u) == kIOReturnSuccess &&
                  paged.map(&pci, pages.data(), 4u, &count) == kIOReturnNoMemory &&
                  gMock.liveBuffers == 0 && gMock.liveDmaCommands == 0 && gMock.activeDmaBindings == 0);

        gMock.reset();
        gMock.injectMisalignedSegment = true;
        checkBool("misaligned paged IOVA segment rolls back cleanly",
                  paged.allocate(4u * 4096u) == kIOReturnSuccess &&
                  paged.map(&pci, pages.data(), 4u, &count) == kIOReturnIOError &&
                  gMock.liveBuffers == 0 && gMock.liveDmaCommands == 0 && gMock.activeDmaBindings == 0);

        gMock.reset();
        gMock.injectOverrunSegment = true;
        checkBool("overrunning segment length rolls back cleanly",
                  paged.allocate(4u * 4096u) == kIOReturnSuccess &&
                  paged.map(&pci, pages.data(), 4u, &count) == kIOReturnIOError &&
                  gMock.liveBuffers == 0 && gMock.liveDmaCommands == 0 && gMock.activeDmaBindings == 0);
    }
}

static void testIokitBackingPoolEndToEndWithBootBacking()
{
    gMock.reset();
    gMock.injectMultiBatchPaged = true;
    MockPciDevice pci;

    NVGspQueuePlan queuePlan = {};
    nvGspBuildQueuePlan610(0u, &queuePlan);
    std::vector<NVGspWprU64> r3Pages(40u, 0ull);
    std::vector<NVGspWprU64> qPages(queuePlan.pageTableEntryCount, 0ull);
    const NVGa107BootBackingRequest req = {
        &pci, 0x800u, 0xf000u, 0x4000u, 40u * 4096u,
        queuePlan, r3Pages.data(), static_cast<NVU32>(r3Pages.size()),
        qPages.data(), static_cast<NVU32>(qPages.size())
    };
    const NVGa107BootObligations clean = {};

    // 1. Mid-reservation failure at slot 12 rolls back ALL 11 prior IOKit objects + PCI retain!
    {
        gMock.failBufferAt = 12;
        NVGa107IokitBackingPool pool;
        const auto ops = pool.makeOps();
        NVGa107BootBacking backing = {};
        checkBool("mid-reservation IOKit failure returns ERR_ALLOC_MAP",
                  nvGa107BootBackingReserve(&backing, &clean, &req, &ops) == NV_GA107_BACKING_ERR_ALLOC_MAP);
        checkBool("IOKit rollback leaked zero buffers, mappers, DMA commands, bindings, or PCI retains",
                  gMock.liveBuffers == 0 && gMock.liveMappers == 0 &&
                  gMock.liveDmaCommands == 0 && gMock.activeDmaBindings == 0 &&
                  gMock.pciRetains == 1 && gMock.pciReleases == 1);
    }

    // 2. Full 17-slot reservation through real NVGa107IokitBackingPool -> LibOS staging -> sync ->
    //    obligation-gated partial teardown -> PROM pin -> final clean retirement!
    gMock.reset();
    gMock.injectMultiBatchPaged = true;
    NVGa107IokitBackingPool pool;
    const auto ops = pool.makeOps();
    NVGa107BootBacking backing = {};

    checkBool("full 17-slot reserve through NVGa107IokitBackingPool succeeds",
              nvGa107BootBackingReserve(&backing, &clean, &req, &ops) == NV_GA107_BACKING_OK &&
              backing.active && backing.generation == 1u);
    checkBool("exact IOKit object accounting: 17 buffers, 17 DMA commands, 17 bindings, 0 mappers, 1 PCI retain",
              gMock.liveBuffers == 17 && gMock.liveDmaCommands == 17 &&
              gMock.activeDmaBindings == 17 && gMock.liveMappers == 0 &&
              gMock.pciRetains == 1 && gMock.pciReleases == 0);

    NVGspLibos610Backing libos = {};
    NVGspCachedArgs610Input cachedArgs = {};
    cachedArgs.queue = queuePlan;
    cachedArgs.queueTableAddress = backing.queueShared.pages[0];
    NVGspLibosMailboxPlan mb = {};
    checkBool("production nvGspStageLibos610 stages directly into IOKit-backed buffers",
              nvGa107BootBackingBindLibos610(&backing, &libos) == NV_GA107_BACKING_OK &&
              nvGspStageLibos610(cachedArgs, libos, &mb) == NV_GSP_LIBOS_610_OK &&
              nvGspLibos610BackingMatches(queuePlan, libos));

    checkBool("syncForBoot calls IODMACommand::synchronize(kIODirectionOut) on all 17 slots",
              nvGa107BootBackingSyncForBoot(&backing, &ops) == NV_GA107_BACKING_OK &&
              gMock.syncOutCalls == 17);

    // Post-boot obligations: release 3 staging slots, pin 14 live slots + PCI provider!
    NVGa107BootObligations postBoot = {};
    postBoot.retainWprReferencedBacking = true;
    postBoot.retainLibosList = true;
    postBoot.retainLibosReferencedBacking = true;
    postBoot.retainQueueBacking = true;
    NVGa107BootBackingReleaseReport rep = {};
    checkBool("post-boot releaseEligible frees exactly 3 IOKit DMA slots and pins 14 + PCI",
              nvGa107BootBackingReleaseEligible(&backing, &postBoot, &ops, &rep) == NV_GA107_BACKING_OK &&
              rep.releasedSlots == 3u && rep.pinnedSlots == 14u && rep.providerStillPinned &&
              gMock.liveBuffers == 14 && gMock.liveDmaCommands == 14 &&
              gMock.activeDmaBindings == 14 && gMock.pciReleases == 0);

    // Independent PROM restore keeps PCI provider retained even when all 14 DMA slots free!
    NVGa107BootObligations promOnly = {};
    promOnly.promRestorePending = true;
    checkBool("PROM-only obligation frees remaining 14 IOKit DMA slots while pinning PCI provider",
              nvGa107BootBackingReleaseEligible(&backing, &promOnly, &ops, &rep) == NV_GA107_BACKING_OK &&
              rep.releasedSlots == 14u && rep.pinnedSlots == 0u && rep.providerStillPinned &&
              gMock.liveBuffers == 0 && gMock.liveDmaCommands == 0 &&
              gMock.activeDmaBindings == 0 && gMock.pciReleases == 0);

    // Final retirement releases PCI provider cleanly and allows generation 2 reuse of the same pool!
    checkBool("final retirement releases PCI provider with exact 1:1 retain/release balance",
              nvGa107BootBackingReleaseEligible(&backing, &clean, &ops, &rep) == NV_GA107_BACKING_OK &&
              rep.providerReleased && !rep.providerStillPinned &&
              gMock.pciRetains == 1 && gMock.pciReleases == 1);

    checkBool("static pool reuses all 17 slots cleanly for generation 2 and tears down leak-free",
              nvGa107BootBackingReserve(&backing, &clean, &req, &ops) == NV_GA107_BACKING_OK &&
              backing.generation == 2u && gMock.liveBuffers == 17 &&
              nvGa107BootBackingReleaseEligible(&backing, &clean, &ops, &rep) == NV_GA107_BACKING_OK &&
              rep.releasedSlots == 17u && rep.providerReleased &&
              gMock.liveBuffers == 0 && gMock.liveMappers == 0 &&
              gMock.liveDmaCommands == 0 && gMock.activeDmaBindings == 0 &&
              gMock.pciRetains == 2 && gMock.pciReleases == 2);
}

static void testContiguousMappedDmaAndSyncFailure()
{
    gMock.reset();
    MockPciDevice pci;
    NVGa107MappedDma contig;

    checkBool("NVGa107MappedDma rejects zero size and non-power-of-two alignment",
              contig.allocate(0u, 4096u) == kIOReturnBadArgument &&
              contig.allocate(4096u, 3000u) == kIOReturnBadArgument &&
              gMock.liveBuffers == 0);

    // Non-contiguous 2-segment split is refused and rolled back cleanly.
    gMock.injectTwoSegmentSplit = true;
    checkBool("NVGa107MappedDma refuses 2-segment non-contiguous mapping with zero leak",
              contig.allocate(8192u, 4096u) == kIOReturnSuccess &&
              contig.map(&pci) == kIOReturnIOError &&
              gMock.liveBuffers == 0 && gMock.liveDmaCommands == 0 && gMock.activeDmaBindings == 0);

    // Misaligned contiguous segment is refused and rolled back cleanly.
    gMock.reset();
    gMock.injectMisalignedSegment = true;
    checkBool("NVGa107MappedDma refuses misaligned contiguous IOVA with zero leak",
              contig.allocate(4096u, 4096u) == kIOReturnSuccess &&
              contig.map(&pci) == kIOReturnIOError &&
              gMock.liveBuffers == 0 && gMock.liveDmaCommands == 0 && gMock.activeDmaBindings == 0);

    // Valid contiguous allocation + double-allocate/map refusal + synchronize failure propagation.
    gMock.reset();
    checkBool("NVGa107MappedDma contiguous alloc/map/re-alloc-guard succeeds",
              contig.allocate(0x10000u, 0x10000u) == kIOReturnSuccess &&
              contig.allocate(4096u, 4096u) == kIOReturnNotPermitted &&
              contig.map(&pci) == kIOReturnSuccess &&
              contig.map(&pci) == kIOReturnNotPermitted &&
              (contig.iovmAddress() & 0xffffull) == 0ull &&
              contig.allocationBytes() == 0x10000u);
    gMock.failSyncAt = 1;
    checkBool("NVGa107MappedDma propagates synchronize(kIODirectionOut) IO error",
              contig.synchronize(kIODirectionOut) == kIOReturnIOError);
    contig.release();
    checkBool("NVGa107MappedDma release leaves zero leaked IOKit objects",
              gMock.liveBuffers == 0 && gMock.liveMappers == 0 &&
              gMock.liveDmaCommands == 0 && gMock.activeDmaBindings == 0);
}

int main()
{
    testContiguousMappedDmaAndSyncFailure();
    testPagedDmaMultiBatchAndRefusals();
    testIokitBackingPoolEndToEndWithBootBacking();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
