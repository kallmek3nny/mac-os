// SPDX-License-Identifier: MIT
// Borrowed INHERITED scanout for IntelGtBringup (t-d0bcef). iggt-bringup=4 only.
//
// The firmware already presents pipe A plane 1 from pages its GGTT maps. This
// file samples that plane, READS the GGTT PTEs covering PLANE_SURF ..
// PLANE_SURF + extent (it never writes a GGTT PTE), copies their page addresses
// into fresh private-PPGTT leaf tables hung from pd[1..], and lets BCS0 fill
// rectangles of the presented surface with fixed Gen12 copy/fill encoders.
//
// No display register is written. The leaf tables are driver-owned; the
// scanout pages stay owned by the firmware and the display engine, so teardown
// clears the PD entries and frees the tables, never the pages they name.
// All range, PTE and rectangle arithmetic lives in IntelGtScanoutMap.hpp.
#include "IntelGtBringup.hpp"
#include "IntelGtBlitter.hpp"
#include "IntelGtScanoutMap.hpp"
#include "IntelGtScanoutLive.hpp"
#include "IntelGtScanoutUpload.hpp"
#include "IntelFbPresent.hpp"
#include "IntelGtPresent.hpp"

#include <mach/task.h>
#include <libkern/libkern.h>

#define IGSCANLOG(fmt, ...) IOLog("IntelGtScanout: " fmt "\n", ##__VA_ARGS__)

struct IntelGtScanoutRuntimeState {
    IOBufferMemoryDescriptor *ptPool;   // plan.ptCount contiguous leaf tables
    IOMemoryMap *ptMap;                 // uncached CPU view of those tables
    IODMACommand *ptDMA;
    UInt8 *ptCPU;
    UInt64 ptBus;
    UInt32 ptBytes;
    bool prepared;
    bool dmaBound;
    bool installed;   // pd[plan.firstPdIndex ..] may name the tables at ptBus
    bool unsafe;      // a PD restore was not proven; never free the tables
    bool presentOk;   // initial plane accepted; latched false if it later changes
    UInt32 width, height, strideBytes, bytesPerPixel;
    IGGtScanoutPlaneSample plane;
    IGGtScanU64 *ggttPtes; // immutable CPU snapshot; never exposed to the GPU
    UInt32 liveChecks;
    IGGtScanoutPlan plan;
    IGGtScanU64 pdEntries[IG_GTSCAN_MAX_PTS_POLICY_32];
};

namespace {
constexpr UInt32 PageBytes = IG_GTSCAN_PAGE_BYTES_POLICY_4096;
// Gen8+ GGTT PTE window at BAR0 + 8 MiB: the table installGGTT() scans.
constexpr UInt32 GgttTableOffset = 0x800000u;
// Fixed pages of IntelGtBringup's private 32-page pool (IntelGtBringup.cpp).
constexpr UInt32 FenceGpuAddress = 19u * PageBytes;
constexpr UInt32 SourceGpuAddress = 17u * PageBytes;
constexpr UInt32 PdPoolOffset = 22u * PageBytes;
constexpr UInt32 BatchPoolOffset = 24u * PageBytes;
// Pipe A plane 1, the group IntelFbPresentProbe samples (IG_PRESENT_PIPE/PLANE).
constexpr UInt32 ScanoutPipe = 0u;
constexpr UInt32 ScanoutPlane = 0u;
// start()'s one stage-4 rectangle, small and near the top-left corner. All
// ones is white in both XRGB8888 and XRGB2101010, so the colour does not
// depend on the open PLANE_CTL format decode (t-a7929c).
constexpr UInt32 ProbeX = 32u, ProbeY = 32u, ProbeWidth = 128u, ProbeHeight = 128u;
constexpr UInt32 ProbeColor = 0xFFFFFFFFu;
constexpr UInt32 ProbeSentinel = 0xFFD020B0u;
constexpr UInt32 ProbePixels = ProbeWidth*ProbeHeight;

inline void scanoutBarrier()
{
    __asm__ volatile("mfence" ::: "memory");
}

void releaseScanoutStorage(IntelGtScanoutRuntimeState *state)
{
    if (!state) return;
    // Clear each flag BEFORE its release so a re-entrant teardown is a no-op.
    // dmaBound implies ptDMA and prepared implies ptPool, as in cleanup().
    if (state->dmaBound) {
        state->dmaBound=false;
        state->ptDMA->clearMemoryDescriptor();
    }
    OSSafeReleaseNULL(state->ptDMA);
    if (state->ptMap) { state->ptMap->release(); state->ptMap=nullptr; }
    state->ptCPU=nullptr;
    if (state->prepared) {
        state->prepared=false;
        state->ptPool->complete(kIODirectionOutIn);
    }
    OSSafeReleaseNULL(state->ptPool);
    if (state->ggttPtes)
        IOFree(state->ggttPtes,(vm_size_t)state->plan.pageCount*sizeof(IGGtScanU64));
    IOFree(state,(vm_size_t)sizeof(*state));
}
}

bool IntelGtBringup::mapScanout(void)
{
    setProperty("GTScanoutMapped",false);
    setProperty("GTScanoutFillCompleted",false);
    setProperty("GTScanoutCopyCompleted",false);
    setProperty("GTScanoutMappingCurrent",false);

    // start() calls this only at stage 4, after the cold-engine claim, live PAT
    // discovery, private-PPGTT allocation and installGGTT() have succeeded and
    // BEFORE the first submit, so no context has ever walked pd[1..].
    if (fStage!=4 || !fOpened || !fMMIO || !fCPU || !fGGTTEntries || fScanoutRuntime) {
        setProperty("GTScanoutState","owner-precondition-refused");
        return false;
    }

    // Complete matching samples, including the live surface and source offset.
    // A programmed base alone can name a buffer that is not yet being scanned.
    IGGtScanoutPlaneSample first={}, second={};
    sampleScanout(&first);
    sampleScanout(&second);
    const UInt32 ctl=first.words[IG_GTSL_CTL], stride=first.words[IG_GTSL_STRIDE];
    const UInt32 size=first.words[IG_GTSL_SIZE], surf=first.words[IG_GTSL_SURFACE];
    // PLANE_SURF is an offset into the graphics address space the GGTT
    // describes, so that space is the aperture the extent must fit inside.
    const UInt64 aperture=(UInt64)fGGTTEntries*PageBytes;
    const UInt32 presentVerdict=igPresentVerdict(ctl,stride,size,surf,aperture);
    setProperty("GTScanoutPresentVerdict",(UInt64)presentVerdict,32);
    const UInt32 liveVerdict=igGtScanoutPlaneVerdict(&first,&second,aperture);
    setProperty("GTScanoutLiveVerdict",liveVerdict,32);
    setProperty("GTScanoutLiveVerdictName",igGtScanoutLiveVerdictName(liveVerdict));
    setProperty("GTScanoutControl",ctl,32);
    setProperty("GTScanoutSurface",surf,32);
    setProperty("GTScanoutLiveSurface",first.words[IG_GTSL_LIVE],32);
    setProperty("GTScanoutSourceOffset",first.words[IG_GTSL_OFFSET],32);
    setProperty("GTScanoutPosition",first.words[IG_GTSL_POSITION],32);
    setProperty("GTScanoutBgra8Supported",igGtScanoutBgra8(ctl));
    if (liveVerdict!=IG_GTSL_OK) {
        setProperty("GTScanoutState","initial-plane-observation-refused");
        return false;
    }

    const UInt32 width=igPresentWidth(ctl,stride,size,surf,aperture);
    const UInt32 height=igPresentHeight(ctl,stride,size,surf,aperture);
    const UInt32 strideBytes=igPresentBytesPerRow(ctl,stride,size,surf,aperture);
    const UInt32 bitsPerPixel=igPresentBitsPerPixel(ctl,stride,size,surf,aperture);
    const UInt32 baseOffset=igPresentBaseOffset(ctl,stride,size,surf,aperture);
    const UInt64 extent=igPresentExtentBytes(ctl,stride,size,surf,aperture);
    setProperty("GTScanoutWidth",(UInt64)width,32);
    setProperty("GTScanoutHeight",(UInt64)height,32);
    setProperty("GTScanoutBytesPerRow",(UInt64)strideBytes,32);
    setProperty("GTScanoutBitsPerPixel",(UInt64)bitsPerPixel,32);
    if (bitsPerPixel==IG_PRESENT_INVALID32 || (bitsPerPixel & 7u)!=0u) {
        setProperty("GTScanoutState","pixel-size-refused");
        return false;
    }

    IGGtScanoutPlan plan={};
    const UInt32 planVerdict=igGtScanoutPlanMap(
        baseOffset,extent,fGGTTEntries,fGGTTBase/PageBytes,PoolPages,&plan);
    setProperty("GTScanoutPlanVerdict",(UInt64)planVerdict,32);
    if (!igGtScanoutPlanSucceeded(planVerdict)) {
        setProperty("GTScanoutState","map-plan-refused");
        return false;
    }

    // Refuse here, before anything is allocated, a plane every fill would
    // refuse (for example a 64-bpp format or a stride the BLT cannot walk).
    IGGtScanoutFill geometry={};
    const UInt32 geometryVerdict=igGtScanoutFillRect32(
        &plan,width,height,strideBytes,bitsPerPixel/8u,0u,0u,1u,1u,&geometry);
    setProperty("GTScanoutGeometryVerdict",(UInt64)geometryVerdict,32);
    if (!igGtScanoutFillSucceeded(geometryVerdict)) {
        setProperty("GTScanoutState","fill-geometry-refused");
        return false;
    }

    // The window's PD slots must be exactly as allocateMemory() left them.
    volatile UInt64 *pd=reinterpret_cast<volatile UInt64 *>(fCPU+PdPoolOffset);
    if ((UInt64)plan.firstPdIndex+plan.ptCount>IG_GTSCAN_PT_LEAVES_GEN8_PLUS_512) {
        setProperty("GTScanoutState","pd-range-refused");
        return false;
    }
    for (UInt32 k=0;k<plan.ptCount;++k) {
        if (pd[plan.firstPdIndex+k]!=0ull) {
            setProperty("GTScanoutState","pd-range-occupied");
            return false;
        }
    }

    IntelGtScanoutRuntimeState *state=reinterpret_cast<IntelGtScanoutRuntimeState *>(
        IOMalloc((vm_size_t)sizeof(IntelGtScanoutRuntimeState)));
    if (!state) {
        setProperty("GTScanoutState","state-allocation-failed");
        return false;
    }
    bzero(state,sizeof(*state));
    fScanoutRuntime=state;
    // Only reached past the IG_PRESENT_OK refusal above. scanoutPlaneSize32()
    // still tests it so the GT-1k selector never trusts the call order.
    state->presentOk=(presentVerdict==IG_PRESENT_OK);
    state->plane=first;
    state->plan=plan;
    state->width=width;
    state->height=height;
    state->strideBytes=strideBytes;
    state->bytesPerPixel=bitsPerPixel/8u;
    state->ptBytes=plan.ptCount*PageBytes;

    // Leaf-table storage, allocated and mapped exactly like the pool in
    // allocateMemory(): physically contiguous, uncached, one DMA segment.
    state->ptPool=IOBufferMemoryDescriptor::inTaskWithPhysicalMask(kernel_task,
        kIODirectionOutIn|kIOMemoryPhysicallyContiguous,state->ptBytes,IGGtTigerLakeClientPageMask);
    if (!state->ptPool || state->ptPool->prepare(kIODirectionOutIn)!=kIOReturnSuccess) {
        setProperty("GTScanoutState","table-allocation-failed");
        releaseScanout();
        return false;
    }
    state->prepared=true;
    state->ptMap=state->ptPool->map(kIOMapAnywhere|kIOMapInhibitCache);
    if (!state->ptMap || state->ptMap->getLength()<state->ptBytes) {
        setProperty("GTScanoutState","table-map-failed");
        releaseScanout();
        return false;
    }
    state->ptCPU=reinterpret_cast<UInt8 *>(state->ptMap->getVirtualAddress());
    if (!state->ptCPU) {
        setProperty("GTScanoutState","table-map-failed");
        releaseScanout();
        return false;
    }
    bzero(state->ptCPU,state->ptBytes);
    state->ptDMA=IODMACommand::withSpecification(&IODMACommand::OutputHost64,
        IGGtTigerLakeClientAddressBits,state->ptBytes,IODMACommand::kMapped,state->ptBytes,PageBytes);
    if (!state->ptDMA ||
        state->ptDMA->setMemoryDescriptor(state->ptPool,true)!=kIOReturnSuccess) {
        setProperty("GTScanoutState","table-dma-bind-failed");
        releaseScanout();
        return false;
    }
    state->dmaBound=true;
    UInt64 dmaOffset=0; UInt32 segmentCount=1; IODMACommand::Segment64 seg={};
    if (state->ptDMA->gen64IOVMSegments(&dmaOffset,&seg,&segmentCount)!=kIOReturnSuccess ||
        segmentCount!=1 || seg.fLength<state->ptBytes || dmaOffset<state->ptBytes ||
        !igGtTigerLakeClientDmaRangeOk(seg.fIOVMAddr,state->ptBytes)) {
        setProperty("GTScanoutState","table-dma-segment-refused");
        releaseScanout();
        return false;
    }
    IOByteCount physicalBytes=0;
    const UInt64 physical=state->ptPool->getPhysicalSegment(0,&physicalBytes,kIOMemoryMapperNone);
    if (!physical || physicalBytes<state->ptBytes || physical!=seg.fIOVMAddr) {
        setProperty("GTScanoutState","table-dma-identity-unproven");
        releaseScanout();
        return false;
    }
    state->ptBus=seg.fIOVMAddr;

    // READ the GGTT PTEs naming the scanout pages. igGtScanoutPlanMap() proved
    // the run lies inside the table installGGTT() measured and misses the run
    // it reserved for the pool; this loop never stores to the GGTT.
    if ((UInt64)GgttTableOffset+
        ((UInt64)plan.firstGgttIndex+plan.pageCount)*sizeof(UInt64)>fBarBytes) {
        setProperty("GTScanoutState","ggtt-read-outside-bar");
        releaseScanout();
        return false;
    }
    const vm_size_t pteBytes=(vm_size_t)plan.pageCount*sizeof(IGGtScanU64);
    IGGtScanU64 *ggttPtes=reinterpret_cast<IGGtScanU64 *>(IOMalloc(pteBytes));
    if (!ggttPtes) {
        setProperty("GTScanoutState","pte-scratch-allocation-failed");
        releaseScanout();
        return false;
    }
    state->ggttPtes=ggttPtes;
    volatile UInt64 *ggtt=reinterpret_cast<volatile UInt64 *>(fMMIO+GgttTableOffset);
    for (UInt32 i=0;i<plan.pageCount;++i) {
        ggttPtes[i]=ggtt[plan.firstGgttIndex+i];
        const UInt64 address=ggttPtes[i] & IG_GTSCAN_GGTT_ADDR_MASK_I915_45_12;
        if (!igGtTigerLakeClientDmaRangeOk(address,PageBytes)) {
            setProperty("GTScanoutState","scanout-address-outside-client-range");
            releaseScanout();
            return false;
        }
    }
    scanoutBarrier();
    // fPatIndex is the existing UC entry claimEngine() found; Linux gives the
    // adopted initial framebuffer I915_CACHE_NONE, which is UC on TGL.
    const UInt32 leafVerdict=igGtScanoutBuildLeaves(
        ggttPtes,plan.pageCount,fPatIndex,
        reinterpret_cast<IGGtScanU64 *>(state->ptCPU),
        plan.ptCount*IG_GTSCAN_PT_LEAVES_GEN8_PLUS_512);
    setProperty("GTScanoutLeafVerdict",(UInt64)leafVerdict,32);
    if (!igGtScanoutPteSucceeded(leafVerdict)) {
        setProperty("GTScanoutState","ggtt-pte-refused");
        releaseScanout();
        return false;
    }
    scanoutBarrier();

    const UInt32 pdVerdict=igGtScanoutBuildPdEntries(
        &plan,state->ptBus,state->pdEntries,IG_GTSCAN_MAX_PTS_POLICY_32);
    setProperty("GTScanoutPdVerdict",(UInt64)pdVerdict,32);
    if (!igGtScanoutPteSucceeded(pdVerdict)) {
        setProperty("GTScanoutState","pd-entry-refused");
        releaseScanout();
        return false;
    }

    // Hang the tables from pd[1..]. From the first store on, releaseScanout()
    // must clear the whole window; every slot was proven zero above.
    state->installed=true;
    for (UInt32 k=0;k<plan.ptCount;++k) {
        const UInt32 slot=plan.firstPdIndex+k;
        pd[slot]=state->pdEntries[k];
        scanoutBarrier();
        if (pd[slot]!=state->pdEntries[k]) {
            setProperty("GTScanoutState","pd-readback-mismatch");
            releaseScanout();
            return false;
        }
    }

    if (!validateScanoutMapping()) {
        setProperty("GTScanoutState","mapping-changed-during-install");
        releaseScanout();
        return false;
    }
    setProperty("GTScanoutMapped",true);
    setProperty("GTScanoutPageCount",(UInt64)plan.pageCount,32);
    setProperty("GTScanoutTableCount",(UInt64)plan.ptCount,32);
    setProperty("GTScanoutState","inherited-scanout-borrowed-private-pd");
    IGSCANLOG("borrowed %u scanout page(s) through %u private table(s): %ux%u, %u bytes/row",
              plan.pageCount,plan.ptCount,width,height,strideBytes);
    return true;
}

void IntelGtBringup::sampleScanout(IGGtScanoutPlaneSample *sample)
{
    if (!sample) return;
    for (UInt32 i=0; i<IG_GTSL_FIELDS; ++i)
        sample->words[i]=read32(igPlaneReg(ScanoutPipe,ScanoutPlane,igGtScanoutPlaneField(i)));
}

// Called under fQueueLock, or during startup before the service is published.
// Recheck the original pages as well as plane registers. A stale mapping is
// latched unusable; none of these observations grant ownership of a new buffer.
bool IntelGtBringup::validateScanoutMapping(void)
{
    IntelGtScanoutRuntimeState *state=fScanoutRuntime;
    UInt32 verdict=IG_GTSL_BAD_STATE;
    if (state) ++state->liveChecks;
    if (fStage==4 && fOpened && fMMIO && fCPU && state && state->installed &&
        state->presentOk && !state->unsafe && state->ptCPU && state->ggttPtes) {
        IGGtScanoutPlaneSample before={}, after={};
        sampleScanout(&before);
        verdict=igGtScanoutPlaneVerdict(&before,&before,(UInt64)fGGTTEntries*PageBytes);
        if (verdict==IG_GTSL_OK && !igGtScanoutPlaneEqual(before,state->plane))
            verdict=IG_GTSL_PLANE_CHANGED;
        const volatile UInt64 *pd=reinterpret_cast<volatile UInt64 *>(fCPU+PdPoolOffset);
        for (UInt32 i=0; verdict==IG_GTSL_OK && i<state->plan.ptCount; ++i)
            if (pd[state->plan.firstPdIndex+i]!=state->pdEntries[i]) verdict=IG_GTSL_TABLE_CHANGED;
        const volatile UInt64 *ggtt=reinterpret_cast<volatile UInt64 *>(fMMIO+GgttTableOffset);
        const volatile UInt64 *leaves=reinterpret_cast<volatile UInt64 *>(state->ptCPU);
        for (UInt32 i=0; verdict==IG_GTSL_OK && i<state->plan.pageCount; ++i) {
            const UInt64 pte=ggtt[state->plan.firstGgttIndex+i];
            if (pte!=state->ggttPtes[i]) verdict=IG_GTSL_PAGES_CHANGED;
            else if (!igGtScanoutPageMatches(pte,leaves[i],fPatIndex)) verdict=IG_GTSL_TABLE_CHANGED;
            if (verdict!=IG_GTSL_OK) setProperty("GTScanoutChangedPage",i,32);
        }
        scanoutBarrier();
        sampleScanout(&after);
        if (verdict==IG_GTSL_OK)
            verdict=igGtScanoutPlaneVerdict(&before,&after,(UInt64)fGGTTEntries*PageBytes);
    }
    if (state && verdict!=IG_GTSL_OK) state->presentOk=false;
    setProperty("GTScanoutLiveChecks",state?state->liveChecks:0u,32);
    setProperty("GTScanoutLiveVerdict",verdict,32);
    setProperty("GTScanoutLiveVerdictName",igGtScanoutLiveVerdictName(verdict));
    setProperty("GTScanoutMappingCurrent",verdict==IG_GTSL_OK);
    return verdict==IG_GTSL_OK;
}

bool IntelGtBringup::releaseScanout(void)
{
    IntelGtScanoutRuntimeState *state=fScanoutRuntime;
    if (!state) return true;
    if (state->unsafe) return false;

    if (state->installed) {
        if (!fCPU) {
            state->unsafe=true;
            setProperty("GTScanoutReleaseState","restore-pd-unavailable-quarantined");
            return false;
        }
        volatile UInt64 *pd=reinterpret_cast<volatile UInt64 *>(fCPU+PdPoolOffset);
        bool cleared=true;
        for (UInt32 k=0;k<state->plan.ptCount;++k) {
            const UInt32 slot=state->plan.firstPdIndex+k;
            pd[slot]=0ull;
            scanoutBarrier();
            if (pd[slot]!=0ull) cleared=false;
        }
        if (!cleared) {
            // A PD slot may still name these tables. Keep them alive.
            state->unsafe=true;
            setProperty("GTScanoutReleaseState","restore-pd-refused-quarantined");
            setProperty("GTScanoutQuarantined",true);
            return false;
        }
        state->installed=false;
        setProperty("GTScanoutMapped",false);
        setProperty("GTScanoutMappingCurrent",false);
    }

    releaseScanoutStorage(state);
    fScanoutRuntime=nullptr;
    setProperty("GTScanoutReleaseState","released-private-pd-cleared");
    return true;
}

IOReturn IntelGtBringup::fillScanoutRect32(UInt32 x, UInt32 y, UInt32 w, UInt32 h,
                                           UInt32 color)
{
    if (!w || !h || !fQueueLock)
        return kIOReturnBadArgument;

    IOLockLock(fQueueLock);
    IOReturn result=kIOReturnNotReady;
    IntelGtScanoutRuntimeState *state=fScanoutRuntime;
    if (fStage==4 && fCompleted && fRetired && !fFaulted && fCPU &&
        state && state->presentOk && state->installed && !state->unsafe) {
        IGGtScanoutFill fill={};
        const UInt32 fillVerdict=igGtScanoutFillRect32(
            &state->plan,state->width,state->height,state->strideBytes,
            state->bytesPerPixel,x,y,w,h,&fill);
        setProperty("GTScanoutFillVerdict",(UInt64)fillVerdict,32);
        if (!igGtScanoutFillSucceeded(fillVerdict)) {
            result=kIOReturnBadArgument;
        } else if (!validateScanoutMapping()) {
            result=kIOReturnNotReady;
        } else {
            // 2026-12-03: the page-aligned window base plus real (x, y), not
            // fill.gpuAddress rebased to the pixel. Gen8+ wants a linear base
            // cacheline aligned; the rebased address was aligned only when x
            // was a multiple of 16. igGtScanoutFillRect32() above remains the
            // bounds judgement; its rebased address is no longer blitted.
            const GTBlitSurface32 dest={state->plan.gpuBase,state->plan.mappedBytes,fill.pitch};
            if (++fSequence==0u) ++fSequence;
            if (!gtEncodeFill32(reinterpret_cast<UInt32 *>(fCPU+BatchPoolOffset),16,
                                dest,fill.width,fill.height,color,
                                FenceGpuAddress,fSequence,x,y)) {
                result=kIOReturnBadArgument;
            } else if (!submitBatch(fSequence)) {
                fFaulted=true;
                result=kIOReturnIOError;
            } else if (!validateScanoutMapping()) {
                result=kIOReturnNotReady;
            } else {
                result=kIOReturnSuccess;
            }
        }
    }
    IOLockUnlock(fQueueLock);
    return result;
}

IOReturn IntelGtBringup::copyScanoutRect32(const void *pixels, UInt32 sourceBytes,
                                         UInt32 x, UInt32 y, UInt32 w, UInt32 h, UInt32 pitch)
{
    if (!pixels || !fQueueLock) return kIOReturnBadArgument;
    IOLockLock(fQueueLock);
    IOReturn result=kIOReturnNotReady;
    IGGtScanoutUploadResult upload={};
    setProperty("GTScanoutCopyCompleted",false);
    IntelGtScanoutRuntimeState *state=fScanoutRuntime;
    if (fStage==4 && fCompleted && fRetired && !fFaulted && fCPU &&
        state && state->presentOk && state->installed && !state->unsafe) {
        const IGGtScanoutUploadInput input={static_cast<const unsigned char *>(pixels),
            x,y,w,h,pitch,sourceBytes};
        const IGGtScanoutUploadTarget target={state->plan,state->width,state->height,
            state->strideBytes,state->plane.words[IG_GTSL_CTL]};
        const IGGtScanoutUploadStorage storage={fCPU+SourceGpuAddress,PageBytes,SourceGpuAddress,
            reinterpret_cast<UInt32 *>(fCPU+BatchPoolOffset),16u,FenceGpuAddress,&fSequence};
        const IGGtScanoutUploadIo io={this,
            [](void *context)->bool {
                return static_cast<IntelGtBringup *>(context)->validateScanoutMapping();
            },
            [](void *context,IGU32 sequence)->bool {
                return static_cast<IntelGtBringup *>(context)->submitBatch(sequence);
            }};
        const UInt32 verdict=igGtScanoutUpload32(&input,&target,&storage,&io,&upload);
        if (verdict==IG_GTSU_OK) result=kIOReturnSuccess;
        else if (verdict==IG_GTSU_BAD_INPUT || verdict==IG_GTSU_BAD_TARGET) result=kIOReturnBadArgument;
        else if (verdict==IG_GTSU_MAPPING_CHANGED) result=kIOReturnNotReady;
        else result=kIOReturnIOError;
        if (verdict==IG_GTSU_SUBMIT_FAILED) fFaulted=true;
    }
    setProperty("GTScanoutCopyVerdict",upload.verdict,32);
    setProperty("GTScanoutCopyVerdictName",igGtScanoutUploadVerdictName(upload.verdict));
    setProperty("GTScanoutCopyDetail",upload.detail,32);
    setProperty("GTScanoutCopyRows",upload.rowsCompleted,32);
    setProperty("GTScanoutCopyBands",upload.bandsCompleted,32);
    setProperty("GTScanoutCopyBytes",upload.pixelBytesCompleted,32);
    setProperty("GTScanoutCopyIOReturn",(UInt32)result,32);
    setProperty("GTScanoutCopyCompleted",result==kIOReturnSuccess);
    IOLockUnlock(fQueueLock);
    return result;
}

IOReturn IntelGtBringup::scanoutPlaneSize32(UInt32 *outWidth, UInt32 *outHeight)
{
    if (!outWidth || !outHeight || !fQueueLock)
        return kIOReturnBadArgument;
    *outWidth=0u;
    *outHeight=0u;

    // Same lock and stage as fillScanoutRect32(), which re-checks the rectangle
    // against these numbers. Stage 5 does not map the inherited scanout.
    IOLockLock(fQueueLock);
    IOReturn result=kIOReturnNotReady;
    const IntelGtScanoutRuntimeState *state=fScanoutRuntime;
    if (fStage==4 && state && state->presentOk && state->installed && !state->unsafe) {
        *outWidth=state->width;
        *outHeight=state->height;
        result=kIOReturnSuccess;
    }
    IOLockUnlock(fQueueLock);
    return result;
}


// Under fQueueLock. The present path's (IntelGtPresent.cpp) only view of the
// borrowed scanout: the same preconditions as fillScanoutRect32(), then the
// plan and visible geometry mapScanout() recorded. The state struct stays
// private to this file.
bool IntelGtBringup::scanoutPresentTarget(IGGtPresentTarget *out)
{
    if (!out) return false;
    const IntelGtScanoutRuntimeState *state=fScanoutRuntime;
    if (fStage!=4 || !fCompleted || !fRetired || fFaulted || !fCPU ||
        !state || !state->presentOk || !state->installed || state->unsafe)
        return false;
    IGGtPresentTarget target={};
    target.plan=state->plan;
    target.width=state->width;
    target.height=state->height;
    target.strideBytes=state->strideBytes;
    target.bytesPerPixel=state->bytesPerPixel;
    if (!igGtPresentTargetOk(&target)) return false;
    *out=target;
    return true;
}
bool IntelGtBringup::drawScanoutProbe(void)
{
    // start() calls this once at stage 4, after submitCopy() has completed and
    // retired the self-test copy. Later mapping loss may fail after a GPU write.
    const IOReturn ret=fScanoutPixelProof ? proveScanoutPixels() :
        fillScanoutRect32(ProbeX,ProbeY,ProbeWidth,ProbeHeight,ProbeColor);
    setProperty("GTScanoutFillIOReturn",(UInt64)(UInt32)ret,32);
    const bool done=(ret==kIOReturnSuccess);
    setProperty("GTScanoutFillCompleted",done);
    if (done) {
        IGSCANLOG("BCS0 filled %ux%u at (%u,%u) of the inherited scanout; fence and CSB retired",
                  ProbeWidth,ProbeHeight,ProbeX,ProbeY);
    }
    return done;
}

IOReturn IntelGtBringup::proveScanoutPixels(void)
{
    // Called in start(), before the service or any user client is published.
    const IntelGtScanoutRuntimeState *state=fScanoutRuntime;
    if (!state || !igGtScanoutBgra8(state->plane.words[IG_GTSL_CTL])) {
        setProperty("GTScanoutPixelProofState","xrgb8888-plane-required");
        return kIOReturnNotReady;
    }
    IGGtScanoutFill bordered={};
    const UInt32 geometry=igGtScanoutFillRect32(&state->plan,state->width,state->height,
        state->strideBytes,state->bytesPerPixel,ProbeX-1u,ProbeY-1u,
        ProbeWidth+2u,ProbeHeight+2u,&bordered);
    if (!igGtScanoutFillSucceeded(geometry) || !validateScanoutMapping()) {
        setProperty("GTScanoutPixelProofState","border-or-mapping-refused");
        return kIOReturnNotReady;
    }
    const UInt64 start=(UInt64)state->plan.firstGgttIndex*PageBytes+
        bordered.gpuAddress-state->plan.gpuBase;
    const UInt64 base=start & ~(UInt64)(PageBytes-1u);
    const UInt64 span=start-base+(UInt64)(ProbeHeight+1u)*bordered.pitch+(ProbeWidth+2u)*4u;
    const UInt64 length=(span+PageBytes-1u)&~(UInt64)(PageBytes-1u);
    IODeviceMemory *bar=fPCI->getDeviceMemoryWithRegister(kIOPCIConfigBaseAddress2);
    const UInt64 apertureBytes=bar ? bar->getLength() : 0u;
    if (!bar || base>apertureBytes || length>apertureBytes-base) {
        setProperty("GTScanoutPixelProofState","bar2-aperture-unavailable");
        return kIOReturnNotReady;
    }
    IOMemoryMap *aperture=bar->createMappingInTask(kernel_task,0,
        kIOMapAnywhere|kIOMapInhibitCache|kIOMapReadOnly,base,length);
    if (!aperture || aperture->getLength()<length || !aperture->getVirtualAddress()) {
        if (aperture) aperture->release();
        setProperty("GTScanoutPixelProofState","bar2-read-only-map-failed");
        return kIOReturnNotReady;
    }
    const auto *pixels=reinterpret_cast<const volatile UInt32 *>(
        aperture->getVirtualAddress()+start-base);
    const auto sample=[&](UInt32 color,IGGtScanoutPixelSample *out)->bool {
        scanoutBarrier();
        return igGtScanoutSamplePixels(pixels,(length-(start-base))/4u,
            bordered.pitch/4u,ProbeWidth,ProbeHeight,color,out) && validateScanoutMapping();
    };
    const auto copyColor=[this](UInt32 color)->IOReturn {
        const UInt32 bytes=ProbePixels*sizeof(UInt32);
        UInt32 *source=reinterpret_cast<UInt32 *>(IOMalloc(bytes));
        if (!source) return kIOReturnNoMemory;
        for (UInt32 i=0; i<ProbePixels; ++i) source[i]=color;
        const IOReturn result=copyScanoutRect32(source,bytes,ProbeX,ProbeY,
            ProbeWidth,ProbeHeight,ProbeWidth*sizeof(UInt32));
        IOFree(source,bytes);
        return result;
    };
    IOReturn result=kIOReturnNotReady;
    const char *verdict="baseline-mapping-changed";
    IGGtScanoutPixelSample before={}, sentinel={}, white={};
    bool fallback=false;
    bool borderStable=false;
    bool mappingCurrent=false;
    bool whiteAttempted=false;
    if (sample(ProbeSentinel,&before)) {
        setProperty("GTScanoutPixelProofBaselineMatches",before.matching,32);
        if (before.matching==ProbePixels) {
            // The first pass has to prove a color transition. An already
            // uniform baseline would not distinguish a successful store.
            verdict="sentinel-already-present";
        } else {
            result=fillScanoutRect32(ProbeX,ProbeY,ProbeWidth,ProbeHeight,ProbeSentinel);
            verdict="sentinel-fill-failed";
            if (result==kIOReturnSuccess) {
                mappingCurrent=sample(ProbeSentinel,&sentinel);
                borderStable=mappingCurrent && sentinel.borderHash==before.borderHash;
                setProperty("GTScanoutPixelProofFillMatches",sentinel.matching,32);
                if (borderStable && sentinel.matching!=ProbePixels) {
                    fallback=true;
                    result=copyColor(ProbeSentinel);
                    mappingCurrent=result==kIOReturnSuccess && sample(ProbeSentinel,&sentinel);
                    borderStable=mappingCurrent && sentinel.borderHash==before.borderHash;
                }
                setProperty("GTScanoutPixelProofSentinelMatches",sentinel.matching,32);
                verdict=!mappingCurrent ? "sentinel-mapping-or-write-failed" :
                    !borderStable ? "sentinel-border-changed" : "sentinel-pixels-mismatched";
                if (borderStable && sentinel.matching==ProbePixels) {
                    whiteAttempted=true;
                    result=fallback ? copyColor(ProbeColor) :
                        fillScanoutRect32(ProbeX,ProbeY,ProbeWidth,ProbeHeight,ProbeColor);
                    verdict="white-write-failed";
                    if (result==kIOReturnSuccess) {
                        mappingCurrent=sample(ProbeColor,&white);
                        borderStable=mappingCurrent && white.borderHash==before.borderHash;
                        verdict=!mappingCurrent ? "white-mapping-changed" : !borderStable ? "white-border-changed" :
                            white.matching==ProbePixels ? "verified" : "white-pixels-mismatched";
                    }
                }
            }
        }
    }
    aperture->release();
    const bool proved=borderStable && sentinel.matching==ProbePixels &&
        white.matching==ProbePixels && result==kIOReturnSuccess;
    setProperty("GTScanoutPixelProofState",verdict);
    setProperty("GTScanoutPixelProofExpectedPixels",ProbePixels,32);
    setProperty("GTScanoutPixelProofWhiteMatches",white.matching,32);
    setProperty("GTScanoutPixelProofWhiteAttempted",whiteAttempted);
    setProperty("GTScanoutPixelProofMappingCurrentAtRead",mappingCurrent);
    setProperty("GTScanoutPixelProofBorderStable",borderStable);
    setProperty("GTScanoutPixelProofUsedCopy",fallback);
    setProperty("GTScanoutPixelProofPassed",proved);
    return proved ? kIOReturnSuccess : result==kIOReturnSuccess ? kIOReturnIOError : result;
}
