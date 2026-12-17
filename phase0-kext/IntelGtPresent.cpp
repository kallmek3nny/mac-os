// SPDX-License-Identifier: MIT
// GPU present path for IntelGtBringup: scanout scroll and a shadow back buffer.
// iggt-bringup=4 only, and only on an administrator client's explicit request:
// start() does nothing new at any stage.
//
// The back buffer is ordinary owned system memory with the borrowed scanout's
// exact geometry. Its pages are mapped for the device (IODMACommand), named by
// fresh private-PPGTT leaf tables hung from pd[33..] and mapped into the one
// client that opened it. The client draws with CPU stores; flushBackbufferRect32()
// makes BCS0 copy the damaged rectangle to the panel in one batch.
//
// No display register is written. No GGTT entry is written. The scanout pages
// stay owned by the firmware and the display engine. Every range, PTE and
// rectangle decision is IntelGtPresent.hpp's, which the host suite executes.
//
// CPU cache discipline -- CONSERVATIVE POLICY, not a measured requirement.
// The GPU leaves use fPatIndex, the UC entry claimEngine() found, exactly like
// every other surface this driver owns, while the client draws through an
// ordinary cached mapping. Every range the GPU is about to READ is CLFLUSHed
// first, through the kernel's own view, so the result does not depend on the
// cache mode the client chose or on how the GPU treats a UC page.
//
// Whether Tiger Lake needs that is NOT established here. Upstream i915
// documents shared-LLC platforms (which TGL is) as keeping GPU access coherent
// with the CPU cache even for I915_CACHE_NONE objects, and flushes them only
// because the DISPLAY engine reads memory directly (enum i915_cache_level in
// gem/i915_gem_object_types.h -- NOT vendored under reference/i915/, so this
// is a recollection, not a citation). If that holds, the flush below is pure
// cost: about 130,000 CLFLUSHes for a full 1080p rectangle. It stays until a
// hardware run shows a flush-free present is correct; the first measurement to
// take is iggt-blit --backbuffer-demo's milliseconds per flush.
#include "IntelGtBringup.hpp"
#include "IntelGtPresent.hpp"

#include <IOKit/IOMapper.h>
#include <mach/task.h>
#include <libkern/libkern.h>

#define IGPRESLOG(fmt, ...) IOLog("IntelGtPresent: " fmt "\n", ##__VA_ARGS__)

struct IntelGtPresentRuntimeState {
    IOBufferMemoryDescriptor *backing;  // the back buffer: noncontiguous sysmem
    IODMACommand *backDMA;
    IOBufferMemoryDescriptor *ptPool;   // plan.ptCount contiguous leaf tables
    IOMemoryMap *ptMap;                 // uncached CPU view of those tables
    IODMACommand *ptDMA;
    UInt8 *cpu;                         // kernel view of the back buffer
    UInt8 *ptCPU;
    UInt64 ptBus;
    UInt32 ptBytes;
    bool backDmaBound;
    bool ptPrepared;
    bool ptDmaBound;
    bool installed;   // pd[33..] may name the tables at ptBus
    bool unsafe;      // a PD clear was not proven; never free anything
    bool clientOpen;  // exactly one connection holds the buffer
    UInt32 flushes;
    IGGtPresentBackPlan plan;
    IGU64 pdEntries[IG_GTPR_MAX_PTS_POLICY_32];
};

namespace {
constexpr UInt32 PageBytes = IG_GTPR_PAGE_BYTES_POLICY_4096;
constexpr UInt8 IntelDmaAddressBits = 46;
constexpr UInt64 TableAddressMask = 0x00003ffffffff000ULL;
// Fixed pages of IntelGtBringup's private 32-page pool (IntelGtBringup.cpp).
constexpr UInt32 FenceGpuAddress = 19u * PageBytes;
constexpr UInt32 PdPoolOffset = 22u * PageBytes;
constexpr UInt32 BatchPoolOffset = 24u * PageBytes;
// CLFLUSH granularity. 64 bytes on every processor that carries a Gen12 GPU;
// a smaller real line size would only make this flush more often than needed.
constexpr UInt32 CacheLineBytes = 64u;

inline void presentBarrier()
{
    __asm__ volatile("mfence" ::: "memory");
}

// Write back and evict every cache line overlapping [start, start + bytes).
void flushCpuRange(const UInt8 *start, UInt32 bytes)
{
    if (!start || !bytes) return;
    const uintptr_t first=reinterpret_cast<uintptr_t>(start) & ~static_cast<uintptr_t>(CacheLineBytes-1u);
    const uintptr_t end=reinterpret_cast<uintptr_t>(start)+bytes;
    for (uintptr_t line=first; line<end; line+=CacheLineBytes)
        __asm__ volatile("clflush %0" : : "m"(*reinterpret_cast<const volatile char *>(line)));
}

// One rectangle of the back buffer, row by row, so a narrow damage rectangle
// does not pay for the whole width of every row it spans.
void flushCpuRect(const UInt8 *base, const IGGtPresentBackPlan &plan,
                  UInt32 x, UInt32 y, UInt32 width, UInt32 height)
{
    presentBarrier();
    for (UInt32 row=0; row<height; ++row)
        flushCpuRange(base+(size_t)(y+row)*plan.strideBytes+(size_t)x*IG_GTPR_BYTES_PER_PIXEL_4,
                      width*IG_GTPR_BYTES_PER_PIXEL_4);
    presentBarrier();
}

void releasePresentStorage(IntelGtPresentRuntimeState *state)
{
    if (!state) return;
    // Clear each flag BEFORE its release so a re-entrant teardown is a no-op.
    if (state->backDmaBound) {
        state->backDmaBound=false;
        state->backDMA->clearMemoryDescriptor();
    }
    OSSafeReleaseNULL(state->backDMA);
    if (state->ptDmaBound) {
        state->ptDmaBound=false;
        state->ptDMA->clearMemoryDescriptor();
    }
    OSSafeReleaseNULL(state->ptDMA);
    if (state->ptMap) { state->ptMap->release(); state->ptMap=nullptr; }
    state->ptCPU=nullptr;
    if (state->ptPrepared) {
        state->ptPrepared=false;
        state->ptPool->complete(kIODirectionOutIn);
    }
    OSSafeReleaseNULL(state->ptPool);
    // A client mapping holds its own reference on the descriptor, so the
    // pages outlive this release for as long as the client keeps them mapped.
    // No GPU translation names them any more: the caller cleared pd[33..].
    state->cpu=nullptr;
    OSSafeReleaseNULL(state->backing);
    IOFree(state,(vm_size_t)sizeof(*state));
}
}

// Under fQueueLock. Allocates, maps and installs the back buffer, or returns
// with fPresentRuntime == nullptr (or quarantined) and nothing installed.
IOReturn IntelGtBringup::installBackbuffer(void)
{
    setProperty("GTPresentBackbufferInstalled",false);
    if (fPresentRuntime) {
        setProperty("GTPresentState","already-present");
        return fPresentRuntime->unsafe ? kIOReturnNotReady : kIOReturnExclusiveAccess;
    }
    IGGtPresentTarget target={};
    if (!scanoutPresentTarget(&target) || !fPCI || !fOpened) {
        setProperty("GTPresentState","scanout-not-ready");
        return kIOReturnNotReady;
    }
    if (!validateScanoutMapping()) {
        setProperty("GTPresentState","scanout-mapping-changed");
        return kIOReturnNotReady;
    }

    IGGtPresentBackPlan plan={};
    const UInt32 planVerdict=igGtPresentPlanBackbuffer(
        target.width,target.height,target.strideBytes,target.bytesPerPixel,&plan);
    setProperty("GTPresentPlanVerdict",(UInt64)planVerdict,32);
    setProperty("GTPresentPlanVerdictName",igGtPresentPlanVerdictName(planVerdict));
    if (!igGtPresentPlanSucceeded(planVerdict)) {
        setProperty("GTPresentState","backbuffer-plan-refused");
        return kIOReturnUnsupported;
    }

    // The window's PD slots must be exactly as allocateMemory() left them.
    volatile UInt64 *pd=reinterpret_cast<volatile UInt64 *>(fCPU+PdPoolOffset);
    for (UInt32 k=0;k<plan.ptCount;++k) {
        if (pd[plan.firstPdIndex+k]!=0ull) {
            setProperty("GTPresentState","pd-range-occupied");
            return kIOReturnNotReady;
        }
    }

    IntelGtPresentRuntimeState *state=reinterpret_cast<IntelGtPresentRuntimeState *>(
        IOMalloc((vm_size_t)sizeof(IntelGtPresentRuntimeState)));
    if (!state) {
        setProperty("GTPresentState","state-allocation-failed");
        return kIOReturnNoMemory;
    }
    bzero(state,sizeof(*state));
    fPresentRuntime=state;
    state->plan=plan;
    state->ptBytes=plan.ptCount*PageBytes;

    // Fresh page-aligned system memory with no physical-contiguity request,
    // like the persistent arena (IntelGtBringupSurface.cpp), plus
    // kIOMemoryKernelUserShared: this buffer, unlike the arena, is mapped into
    // a user task, and that option is XNU's contract for such a buffer (whole
    // pages of its own, zero-filled).
    state->backing=IOBufferMemoryDescriptor::inTaskWithOptions(
        kernel_task,kIODirectionInOut|kIOMemoryKernelUserShared,
        (vm_size_t)plan.mappedBytes,(vm_offset_t)PageBytes);
    if (!state->backing || state->backing->getCapacity()<(vm_size_t)plan.mappedBytes) {
        setProperty("GTPresentState","backing-allocation-failed");
        releaseBackbuffer();
        return kIOReturnNoMemory;
    }
    state->cpu=reinterpret_cast<UInt8 *>(state->backing->getBytesNoCopy());
    if (!state->cpu) {
        setProperty("GTPresentState","backing-cpu-map-failed");
        releaseBackbuffer();
        return kIOReturnNoMemory;
    }
    // The client will map these pages: clear them so no stale kernel bytes
    // cross the boundary, and push the zeroes out of the CPU cache so a first
    // flush of an undrawn rectangle copies zeroes rather than old RAM.
    bzero(state->cpu,plan.mappedBytes);
    presentBarrier();
    flushCpuRange(state->cpu,plan.mappedBytes);
    presentBarrier();

    // With an IOMMU in front of the GPU the leaves must hold device-visible
    // addresses from ITS mapper. Without one (no iommu-parent) the default
    // specification is the one the pool itself is mapped through.
    IOMapper *mapper=IOMapper::copyMapperForDevice(fPCI);
    setProperty("GTPresentDeviceMapperPresent",mapper!=nullptr);
    state->backDMA=IODMACommand::withSpecification(
        &IODMACommand::OutputHost64,
        IntelDmaAddressBits,
        (UInt64)PageBytes,
        IODMACommand::kMapped,
        (UInt64)plan.mappedBytes,
        PageBytes,
        mapper);
    if (mapper) mapper->release();
    if (!state->backDMA ||
        state->backDMA->setMemoryDescriptor(state->backing,true)!=kIOReturnSuccess) {
        setProperty("GTPresentState","backing-dma-bind-failed");
        releaseBackbuffer();
        return kIOReturnDMAError;
    }
    state->backDmaBound=true;

    // Leaf-table storage, allocated and mapped exactly like the scanout
    // window's (IntelGtScanout.cpp): contiguous, uncached, one DMA segment.
    // Each acquisition is recorded in its own flag on the line after its
    // guard, the shape tools/check-prepare-balance.py audits, so the teardown
    // above releases exactly what was taken on every exit below.
    state->ptPool=IOBufferMemoryDescriptor::inTaskWithPhysicalMask(kernel_task,
        kIODirectionOutIn|kIOMemoryPhysicallyContiguous,state->ptBytes,TableAddressMask);
    if (!state->ptPool || state->ptPool->prepare(kIODirectionOutIn)!=kIOReturnSuccess) {
        setProperty("GTPresentState","table-allocation-failed");
        releaseBackbuffer();
        return kIOReturnNoMemory;
    }
    state->ptPrepared=true;
    state->ptMap=state->ptPool->map(kIOMapAnywhere|kIOMapInhibitCache);
    if (!state->ptMap || state->ptMap->getLength()<state->ptBytes) {
        setProperty("GTPresentState","table-map-failed");
        releaseBackbuffer();
        return kIOReturnNoMemory;
    }
    state->ptCPU=reinterpret_cast<UInt8 *>(state->ptMap->getVirtualAddress());
    if (!state->ptCPU) {
        setProperty("GTPresentState","table-map-failed");
        releaseBackbuffer();
        return kIOReturnNoMemory;
    }
    bzero(state->ptCPU,state->ptBytes);
    state->ptDMA=IODMACommand::withSpecification(&IODMACommand::OutputHost64,
        IntelDmaAddressBits,state->ptBytes,IODMACommand::kMapped,state->ptBytes,PageBytes);
    if (!state->ptDMA ||
        state->ptDMA->setMemoryDescriptor(state->ptPool,true)!=kIOReturnSuccess) {
        setProperty("GTPresentState","table-dma-bind-failed");
        releaseBackbuffer();
        return kIOReturnDMAError;
    }
    state->ptDmaBound=true;
    UInt64 tableOffset=0; UInt32 tableSegments=1; IODMACommand::Segment64 tableSeg={};
    if (state->ptDMA->gen64IOVMSegments(&tableOffset,&tableSeg,&tableSegments)!=kIOReturnSuccess ||
        tableSegments!=1 || tableSeg.fLength<state->ptBytes || tableOffset<state->ptBytes ||
        (tableSeg.fIOVMAddr & (PageBytes-1u)) ||
        tableSeg.fIOVMAddr>((1ULL<<IntelDmaAddressBits)-state->ptBytes)) {
        setProperty("GTPresentState","table-dma-segment-refused");
        releaseBackbuffer();
        return kIOReturnDMAError;
    }
    state->ptBus=tableSeg.fIOVMAddr;

    // The back buffer's device-visible pages. The three scratch arrays live
    // only inside this block and are freed on its single exit, before any
    // verdict is acted on.
    const vm_size_t dmaSegBytes=(vm_size_t)plan.pageCount*sizeof(IODMACommand::Segment64);
    const vm_size_t normalizedBytes=(vm_size_t)plan.pageCount*sizeof(IGGtPresentSegment);
    const vm_size_t pageListBytes=(vm_size_t)plan.pageCount*sizeof(IGU64);
    IODMACommand::Segment64 *dmaSeg=
        reinterpret_cast<IODMACommand::Segment64 *>(IOMalloc(dmaSegBytes));
    IGGtPresentSegment *normalized=
        reinterpret_cast<IGGtPresentSegment *>(IOMalloc(normalizedBytes));
    IGU64 *pages=reinterpret_cast<IGU64 *>(IOMalloc(pageListBytes));
    UInt32 flattenVerdict=IG_GTPR_MAP_NOT_ATTEMPTED;
    UInt32 leafVerdict=IG_GTPR_MAP_NOT_ATTEMPTED;
    UInt32 pdVerdict=IG_GTPR_MAP_NOT_ATTEMPTED;
    UInt32 segmentCount=plan.pageCount;
    UInt64 dmaOffset=0ull;
    IOReturn segRet=kIOReturnNoMemory;
    if (dmaSeg && normalized && pages) {
        bzero(dmaSeg,dmaSegBytes);
        bzero(normalized,normalizedBytes);
        bzero(pages,pageListBytes);
        segRet=state->backDMA->gen64IOVMSegments(&dmaOffset,dmaSeg,&segmentCount);
        if (segRet==kIOReturnSuccess && dmaOffset==(UInt64)plan.mappedBytes &&
            segmentCount>0u && segmentCount<=plan.pageCount) {
            for (UInt32 i=0;i<segmentCount;++i) {
                normalized[i].address=dmaSeg[i].fIOVMAddr;
                normalized[i].length=dmaSeg[i].fLength;
            }
            flattenVerdict=igGtPresentFlattenSegments(
                normalized,segmentCount,plan.pageCount,pages,plan.pageCount);
        } else {
            flattenVerdict=IG_GTPR_MAP_BAD_COUNT;
        }
        if (igGtPresentMapSucceeded(flattenVerdict)) {
            leafVerdict=igGtPresentBuildLeaves(pages,plan.pageCount,fPatIndex,
                reinterpret_cast<IGU64 *>(state->ptCPU),
                plan.ptCount*IG_GTSCAN_PT_LEAVES_GEN8_PLUS_512);
            presentBarrier();
        }
        if (igGtPresentMapSucceeded(leafVerdict))
            pdVerdict=igGtPresentBuildPdEntries(&plan,state->ptBus,state->pdEntries,
                                                IG_GTPR_MAX_PTS_POLICY_32);
    }
    if (pages) IOFree(pages,pageListBytes);
    if (normalized) IOFree(normalized,normalizedBytes);
    if (dmaSeg) IOFree(dmaSeg,dmaSegBytes);
    setProperty("GTPresentDmaSegmentIOReturn",(UInt64)(UInt32)segRet,32);
    setProperty("GTPresentDmaSegmentCount",(UInt64)segmentCount,32);
    setProperty("GTPresentFlattenVerdict",(UInt64)flattenVerdict,32);
    setProperty("GTPresentFlattenVerdictName",igGtPresentMapVerdictName(flattenVerdict));
    setProperty("GTPresentLeafVerdict",(UInt64)leafVerdict,32);
    setProperty("GTPresentPdVerdict",(UInt64)pdVerdict,32);
    if (!igGtPresentMapSucceeded(flattenVerdict) || !igGtPresentMapSucceeded(leafVerdict) ||
        !igGtPresentMapSucceeded(pdVerdict)) {
        setProperty("GTPresentState","backbuffer-mapping-refused");
        releaseBackbuffer();
        return kIOReturnDMAError;
    }

    // Hang the tables from pd[33..]. From the first store on, releaseBackbuffer()
    // must clear the whole window; every slot was proven zero above. The engine
    // is retired and fQueueLock excludes a submit, so no context is walking
    // this directory while it changes.
    state->installed=true;
    for (UInt32 k=0;k<plan.ptCount;++k) {
        const UInt32 slot=plan.firstPdIndex+k;
        pd[slot]=state->pdEntries[k];
        presentBarrier();
        if (pd[slot]!=state->pdEntries[k]) {
            setProperty("GTPresentState","pd-readback-mismatch");
            releaseBackbuffer();
            return kIOReturnIOError;
        }
    }
    setProperty("GTPresentBackbufferInstalled",true);
    setProperty("GTPresentBackbufferPages",(UInt64)plan.pageCount,32);
    setProperty("GTPresentBackbufferTables",(UInt64)plan.ptCount,32);
    setProperty("GTPresentBackbufferBytes",(UInt64)plan.mappedBytes,32);
    setProperty("GTPresentState","backbuffer-installed-private-pd");
    IGPRESLOG("back buffer %ux%u, %u bytes/row: %u page(s) through %u private table(s)",
              plan.width,plan.height,plan.strideBytes,plan.pageCount,plan.ptCount);
    return kIOReturnSuccess;
}

// Under fQueueLock, or from cleanup() after the engine was proven stopped.
// Same contract as releaseScanout(): true means nothing of ours is installed
// and everything was freed; false means quarantined, nothing freed.
bool IntelGtBringup::releaseBackbuffer(void)
{
    IntelGtPresentRuntimeState *state=fPresentRuntime;
    if (!state) return true;
    if (state->unsafe) return false;

    if (state->installed) {
        if (!fCPU) {
            state->unsafe=true;
            setProperty("GTPresentState","restore-pd-unavailable-quarantined");
            return false;
        }
        volatile UInt64 *pd=reinterpret_cast<volatile UInt64 *>(fCPU+PdPoolOffset);
        bool cleared=true;
        for (UInt32 k=0;k<state->plan.ptCount;++k) {
            const UInt32 slot=state->plan.firstPdIndex+k;
            pd[slot]=0ull;
            presentBarrier();
            if (pd[slot]!=0ull) cleared=false;
        }
        if (!cleared) {
            // A PD slot may still name these tables. Keep everything alive.
            state->unsafe=true;
            setProperty("GTPresentState","restore-pd-refused-quarantined");
            setProperty("GTPresentQuarantined",true);
            return false;
        }
        state->installed=false;
        setProperty("GTPresentBackbufferInstalled",false);
    }

    releasePresentStorage(state);
    fPresentRuntime=nullptr;
    setProperty("GTPresentState","released-private-pd-cleared");
    return true;
}

IOReturn IntelGtBringup::openBackbuffer32(UInt32 *outWidth, UInt32 *outHeight,
                                          UInt32 *outPitch, UInt32 *outBytes)
{
    if (!outWidth || !outHeight || !outPitch || !outBytes || !fQueueLock)
        return kIOReturnBadArgument;
    *outWidth=0u; *outHeight=0u; *outPitch=0u; *outBytes=0u;

    IOLockLock(fQueueLock);
    const IOReturn result=installBackbuffer();
    if (result==kIOReturnSuccess && fPresentRuntime) {
        fPresentRuntime->clientOpen=true;
        *outWidth=fPresentRuntime->plan.width;
        *outHeight=fPresentRuntime->plan.height;
        *outPitch=fPresentRuntime->plan.strideBytes;
        *outBytes=fPresentRuntime->plan.mappedBytes;
    }
    setProperty("GTPresentOpenIOReturn",(UInt64)(UInt32)result,32);
    IOLockUnlock(fQueueLock);
    return result;
}

IOReturn IntelGtBringup::closeBackbuffer(void)
{
    if (!fQueueLock) return kIOReturnBadArgument;
    IOLockLock(fQueueLock);
    IOReturn result=kIOReturnSuccess;
    IntelGtPresentRuntimeState *state=fPresentRuntime;
    if (state) {
        state->clientOpen=false;
        // The PD may only change while no batch can be walking it. After a
        // fault the engine's state is unknown: leave everything installed for
        // cleanup(), which runs behind the stopped-engine proof.
        if (!fRetired || fFaulted || fSubmissionPending) result=kIOReturnBusy;
        else if (!releaseBackbuffer()) result=kIOReturnNotReady;
    }
    setProperty("GTPresentCloseIOReturn",(UInt64)(UInt32)result,32);
    IOLockUnlock(fQueueLock);
    return result;
}

// The descriptor a client maps, retained for the caller, or nullptr. Only the
// connection that opened the buffer asks (IntelGtBlitUserClient checks).
IOMemoryDescriptor *IntelGtBringup::copyBackbufferMemory(void)
{
    if (!fQueueLock) return nullptr;
    IOMemoryDescriptor *memory=nullptr;
    IOLockLock(fQueueLock);
    IntelGtPresentRuntimeState *state=fPresentRuntime;
    if (state && state->installed && state->clientOpen && !state->unsafe && state->backing) {
        memory=state->backing;
        memory->retain();
    }
    IOLockUnlock(fQueueLock);
    return memory;
}

IOReturn IntelGtBringup::flushBackbufferRect32(UInt32 x, UInt32 y, UInt32 w, UInt32 h)
{
    if (!w || !h || !fQueueLock) return kIOReturnBadArgument;

    IOLockLock(fQueueLock);
    IOReturn result=kIOReturnNotReady;
    UInt32 verdict=IG_GTPR_OP_NOT_ATTEMPTED;
    IntelGtPresentRuntimeState *state=fPresentRuntime;
    IGGtPresentTarget target={};
    if (state && state->installed && state->clientOpen && !state->unsafe && state->cpu &&
        scanoutPresentTarget(&target)) {
        UInt32 offset=0u, bytes=0u;
        IGU32 *batch=reinterpret_cast<IGU32 *>(fCPU+BatchPoolOffset);
        IGU32 dryRun[IG_GTPR_BATCH_DWORDS_POLICY_16]={};
        // Judge the request completely before any side effect: a refused
        // rectangle costs neither a cache flush nor a sequence number.
        verdict=igGtPresentEncodeFlush32(dryRun,IG_GTPR_BATCH_DWORDS_POLICY_16,
                                         &state->plan,&target,x,y,w,h,FenceGpuAddress,1u);
        if (!igGtPresentOpComposed(verdict) ||
            !igGtPresentFlushByteRange(&state->plan,x,y,w,h,&offset,&bytes)) {
            result=kIOReturnBadArgument;
        } else if (!validateScanoutMapping()) {
            result=kIOReturnNotReady;
        } else {
            flushCpuRect(state->cpu,state->plan,x,y,w,h);
            if (++fSequence==0u) ++fSequence;
            verdict=igGtPresentEncodeFlush32(batch,IG_GTPR_BATCH_DWORDS_POLICY_16,
                                             &state->plan,&target,x,y,w,h,
                                             FenceGpuAddress,fSequence);
            if (!igGtPresentOpComposed(verdict)) {
                result=kIOReturnBadArgument;
            } else if (!submitBatch(fSequence)) {
                fFaulted=true;
                result=kIOReturnIOError;
            } else if (!validateScanoutMapping()) {
                result=kIOReturnNotReady;
            } else {
                ++state->flushes;
                result=kIOReturnSuccess;
            }
        }
        setProperty("GTPresentFlushes",(UInt64)state->flushes,32);
    }
    setProperty("GTPresentFlushVerdict",(UInt64)verdict,32);
    setProperty("GTPresentFlushVerdictName",igGtPresentOpVerdictName(verdict));
    setProperty("GTPresentFlushIOReturn",(UInt64)(UInt32)result,32);
    IOLockUnlock(fQueueLock);
    return result;
}

IOReturn IntelGtBringup::scrollScanoutRect32(UInt32 srcX, UInt32 srcY,
                                             UInt32 dstX, UInt32 dstY,
                                             UInt32 w, UInt32 h, bool *outOverlapped)
{
    if (outOverlapped) *outOverlapped=false;
    if (!w || !h || !fQueueLock) return kIOReturnBadArgument;

    IOLockLock(fQueueLock);
    IOReturn result=kIOReturnNotReady;
    UInt32 verdict=IG_GTPR_OP_NOT_ATTEMPTED;
    IGGtPresentTarget target={};
    if (scanoutPresentTarget(&target)) {
        IGU32 *batch=reinterpret_cast<IGU32 *>(fCPU+BatchPoolOffset);
        IGU32 dryRun[IG_GTPR_BATCH_DWORDS_POLICY_16]={};
        verdict=igGtPresentEncodeScroll32(dryRun,IG_GTPR_BATCH_DWORDS_POLICY_16,&target,
                                          srcX,srcY,dstX,dstY,w,h,FenceGpuAddress,1u);
        const bool overlapped=igGtPresentScrollOverlaps(srcX,srcY,dstX,dstY,w,h);
        if (verdict==IG_GTPR_OP_NOTHING_TO_DO) {
            // Nothing to move and nothing submitted; not an error.
            result=kIOReturnSuccess;
        } else if (!igGtPresentOpComposed(verdict)) {
            result=kIOReturnBadArgument;
        } else if (!validateScanoutMapping()) {
            result=kIOReturnNotReady;
        } else {
            if (++fSequence==0u) ++fSequence;
            verdict=igGtPresentEncodeScroll32(batch,IG_GTPR_BATCH_DWORDS_POLICY_16,&target,
                                              srcX,srcY,dstX,dstY,w,h,
                                              FenceGpuAddress,fSequence);
            if (!igGtPresentOpComposed(verdict)) {
                result=kIOReturnBadArgument;
            } else if (!submitBatch(fSequence)) {
                fFaulted=true;
                result=kIOReturnIOError;
            } else if (!validateScanoutMapping()) {
                result=kIOReturnNotReady;
            } else {
                if (outOverlapped) *outOverlapped=overlapped;
                result=kIOReturnSuccess;
            }
        }
        // The overlapping form rests on documented, not witnessed, behaviour
        // (IntelGtPresent.hpp). Publish which form the last scroll used.
        setProperty("GTPresentScrollOverlapped",overlapped);
    }
    setProperty("GTPresentScrollVerdict",(UInt64)verdict,32);
    setProperty("GTPresentScrollVerdictName",igGtPresentOpVerdictName(verdict));
    setProperty("GTPresentScrollIOReturn",(UInt64)(UInt32)result,32);
    IOLockUnlock(fQueueLock);
    return result;
}
