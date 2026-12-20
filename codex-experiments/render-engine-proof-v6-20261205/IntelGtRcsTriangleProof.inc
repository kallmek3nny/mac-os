// SPDX-License-Identifier: MIT
// Included by the isolated RCS candidate inside IntelGtBringup.cpp.
static inline bool igGtUseLlcCoherent(IOService *svc) {
    static int cached = -1;
    if (cached < 0) {
        UInt32 arg = 1u;
        PE_parse_boot_argn("iggt-llc-coherent", &arg, sizeof(arg));
        cached = (arg != 0u && svc && svc->getProperty("GTRcsWbMocsReady") == kOSBooleanTrue) ? 1 : 0;
        if (svc) svc->setProperty("GTRcsLlcCoherentActive", cached != 0);
    }
    return cached != 0;
}

static inline void igGtHighResFlushCpuRange(const UInt8 *start, UInt32 bytes) {
    if (!start || !bytes) return;
    __asm__ volatile("mfence" ::: "memory");
    const uintptr_t first=reinterpret_cast<uintptr_t>(start) & ~static_cast<uintptr_t>(63u);
    const uintptr_t end=reinterpret_cast<uintptr_t>(start)+bytes;
    for (uintptr_t line=first; line<end; line+=64u)
        __asm__ volatile(".byte 0x66; clflush %0" : : "m"(*reinterpret_cast<const volatile char *>(line)));
    __asm__ volatile("mfence" ::: "memory");
}

static inline UInt32 igGtFullColorFmtBpp(UInt32 fmt) {
    if (fmt==0u || (fmt>=0x0C0u && fmt<=0x0FFu)) return 4u;
    if (fmt>=0x080u && fmt<=0x0BFu) return 8u;
    if (fmt>=0x100u && fmt<=0x13Fu) return 2u;
    if (fmt>=0x140u && fmt<=0x17Fu) return 1u;
    return 16u;
}

static inline void igGtHighResFlushRect(const UInt8 *start, UInt32 pitch, UInt32 rowBytes, UInt32 rows) {
    if (!start || !pitch || !rowBytes || !rows) return;
    if (rowBytes>pitch) rowBytes=pitch;
    if (rowBytes>=(pitch>>1)) {
        igGtHighResFlushCpuRange(start,rows*pitch);
        return;
    }
    __asm__ volatile("mfence" ::: "memory");
    for (UInt32 y=0u; y<rows; ++y) {
        const uintptr_t rowStart=reinterpret_cast<uintptr_t>(start)+static_cast<uintptr_t>(y)*pitch;
        const uintptr_t first=rowStart & ~static_cast<uintptr_t>(63u);
        const uintptr_t end=rowStart+rowBytes;
        for (uintptr_t line=first; line<end; line+=64u)
            __asm__ volatile(".byte 0x66; clflush %0" : : "m"(*reinterpret_cast<const volatile char *>(line)));
    }
    __asm__ volatile("mfence" ::: "memory");
}

bool IntelGtBringup::allocateHighResPool() {
    if (!fCPU || fHighResPool) return false;
    fHighResPool=IOBufferMemoryDescriptor::inTaskWithOptions(
        kernel_task,kIODirectionInOut,(vm_size_t)IG_GTHR_EXTRA_BYTES,(vm_offset_t)4096u);
    if (!fHighResPool || fHighResPool->getCapacity()<(vm_size_t)IG_GTHR_EXTRA_BYTES) {
        setProperty("GTRcsHighResFailStage","pool-alloc");
        OSSafeReleaseNULL(fHighResPool);
        return false;
    }
    fHighResCPU=reinterpret_cast<UInt8 *>(fHighResPool->getBytesNoCopy());
    if (!fHighResCPU) {
        setProperty("GTRcsHighResFailStage","pool-va");
        OSSafeReleaseNULL(fHighResPool);
        return false;
    }
    bzero(fHighResCPU,IG_GTHR_EXTRA_BYTES);
    igGtHighResFlushCpuRange(fHighResCPU,IG_GTHR_EXTRA_BYTES);

    fHighResDMA=IODMACommand::withSpecification(&IODMACommand::OutputHost64,
        IGGtTigerLakeClientAddressBits,(UInt64)4096u,
        IODMACommand::kMapped,(UInt64)IG_GTHR_EXTRA_BYTES,4096u);
    if (!fHighResDMA) {
        setProperty("GTRcsHighResFailStage","dma-alloc");
        releaseHighResPool();
        return false;
    }
    const IOReturn bindRet=fHighResDMA->setMemoryDescriptor(fHighResPool,true);
    if (bindRet!=kIOReturnSuccess) {
        setProperty("GTRcsHighResFailStage","dma-bind");
        setProperty("GTRcsHighResFailCode",(UInt64)(UInt32)bindRet,32);
        releaseHighResPool();
        return false;
    }
    fHighResDMABound=true;

    UInt64 *pt=reinterpret_cast<UInt64 *>(fCPU+Pt);
    UInt64 offset=0u;
    UInt32 mappedPages=0u;
    while (offset<IG_GTHR_EXTRA_BYTES && mappedPages<IG_GTHR_EXTRA_PAGES) {
        IODMACommand::Segment64 seg={};
        UInt32 count=1u;
        const IOReturn segRet=fHighResDMA->gen64IOVMSegments(&offset,&seg,&count);
        if (segRet!=kIOReturnSuccess ||
            count!=1u || seg.fLength==0u || (seg.fLength & 4095u)!=0u ||
            (seg.fIOVMAddr & 4095u)!=0u ||
            !igGtTigerLakeClientDmaRangeOk(seg.fIOVMAddr,seg.fLength)) {
            setProperty("GTRcsHighResFailStage","dma-segments");
            setProperty("GTRcsHighResFailCode",(UInt64)(UInt32)segRet,32);
            setProperty("GTRcsHighResFailPage",mappedPages,32);
            releaseHighResPool();
            return false;
        }
        for (UInt64 sub=0u; sub<seg.fLength && mappedPages<IG_GTHR_EXTRA_PAGES; sub+=4096u) {
            const UInt64 leaf=igGtPpgttLeafEntry(seg.fIOVMAddr+sub,fPatIndex);
            if (!leaf) {
                setProperty("GTRcsHighResFailStage","leaf");
                setProperty("GTRcsHighResFailPage",mappedPages,32);
                releaseHighResPool();
                return false;
            }
            pt[PoolPages+mappedPages]=leaf;
            ++mappedPages;
        }
    }
    if (mappedPages!=IG_GTHR_EXTRA_PAGES || offset<IG_GTHR_EXTRA_BYTES) {
        setProperty("GTRcsHighResFailStage","page-count");
        setProperty("GTRcsHighResFailPage",mappedPages,32);
        releaseHighResPool();
        return false;
    }
    barrier();
    fHighResReady=true;
    setProperty("GTRcsHighResPoolReady",true);
    setProperty("GTRcsHighResPoolPages",mappedPages,32);
    setProperty(IGGT_HIGHRES_RENDER_CAPABILITY,true);
    return true;
}

void IntelGtBringup::releaseHighResPool() {
    fHighResReady=false;
    fHighResTexUploaded=false;
    if (fCPU) {
        UInt64 *pt=reinterpret_cast<UInt64 *>(fCPU+Pt);
        for (UInt32 i=0u; i<IG_GTHR_EXTRA_PAGES; ++i) pt[PoolPages+i]=0ull;
        barrier();
    }
    if (fHighResDMABound) {
        fHighResDMABound=false;
        fHighResDMA->clearMemoryDescriptor();
    }
    OSSafeReleaseNULL(fHighResDMA);
    fHighResCPU=nullptr;
    OSSafeReleaseNULL(fHighResPool);
}

bool IntelGtBringup::allocateClientArenaSlot(UInt32 idx) {
    if (!fCPU || idx>=IGGT_FULL_MAX_CLIENTS) return false;
    IntelGtClientArena &a=fClientArenas[idx];
    if (a.ready) return true;
    const UInt32 ptBytes=IGGT_FULL_ARENA_PT_COUNT*4096u;
    a.ptPool=IOBufferMemoryDescriptor::inTaskWithPhysicalMask(kernel_task,
        kIODirectionOutIn|kIOMemoryPhysicallyContiguous,ptBytes,IGGtTigerLakeClientPageMask);
    if (!a.ptPool || a.ptPool->prepare(kIODirectionOutIn)!=kIOReturnSuccess) {
        setProperty("GTRcsFullArenaFailStage","pt-alloc");
        OSSafeReleaseNULL(a.ptPool);
        return false;
    }
    a.ptPrepared=true;
    a.ptMap=a.ptPool->map(kIOMapAnywhere|kIOMapInhibitCache);
    if (!a.ptMap || a.ptMap->getLength()<ptBytes) {
        setProperty("GTRcsFullArenaFailStage","pt-map");
        freeClientArenaSlot(idx);
        return false;
    }
    a.ptCPU=reinterpret_cast<UInt8 *>(a.ptMap->getVirtualAddress());
    if (!a.ptCPU) {
        setProperty("GTRcsFullArenaFailStage","pt-va");
        freeClientArenaSlot(idx);
        return false;
    }
    bzero(a.ptCPU,ptBytes);
    a.ptDMA=IODMACommand::withSpecification(&IODMACommand::OutputHost64,
        IGGtTigerLakeClientAddressBits,ptBytes,IODMACommand::kMapped,ptBytes,4096u);
    if (!a.ptDMA || a.ptDMA->setMemoryDescriptor(a.ptPool,true)!=kIOReturnSuccess) {
        setProperty("GTRcsFullArenaFailStage","pt-dma-bind");
        freeClientArenaSlot(idx);
        return false;
    }
    a.ptDmaBound=true;
    UInt64 ptOff=0ull; UInt32 ptSegs=1u; IODMACommand::Segment64 ptSeg={};
    if (a.ptDMA->gen64IOVMSegments(&ptOff,&ptSeg,&ptSegs)!=kIOReturnSuccess ||
        ptSegs!=1u || ptSeg.fLength<ptBytes || ptOff<ptBytes ||
        (ptSeg.fIOVMAddr & 4095u)!=0u ||
        !igGtTigerLakeClientDmaRangeOk(ptSeg.fIOVMAddr,ptBytes)) {
        setProperty("GTRcsFullArenaFailStage","pt-dma-seg");
        freeClientArenaSlot(idx);
        return false;
    }
    a.ptBus=ptSeg.fIOVMAddr;

    // 24 MiB non-contiguous user-mappable shared GPU arena (1920x1080 color + TileY depth + textures + shaders).
    a.pool=IOBufferMemoryDescriptor::inTaskWithOptions(
        kernel_task,kIODirectionInOut|kIOMemoryKernelUserShared,
        (vm_size_t)IGGT_FULL_ARENA_BYTES,(vm_offset_t)4096u);
    if (!a.pool || a.pool->getCapacity()<(vm_size_t)IGGT_FULL_ARENA_BYTES) {
        setProperty("GTRcsFullArenaFailStage","arena-alloc");
        freeClientArenaSlot(idx);
        return false;
    }
    a.cpu=reinterpret_cast<UInt8 *>(a.pool->getBytesNoCopy());
    if (!a.cpu) {
        setProperty("GTRcsFullArenaFailStage","arena-va");
        freeClientArenaSlot(idx);
        return false;
    }
    bzero(a.cpu,IGGT_FULL_ARENA_BYTES);
    igGtHighResFlushCpuRange(a.cpu,IGGT_FULL_ARENA_BYTES);

    a.dma=IODMACommand::withSpecification(&IODMACommand::OutputHost64,
        IGGtTigerLakeClientAddressBits,(UInt64)4096u,
        IODMACommand::kMapped,(UInt64)IGGT_FULL_ARENA_BYTES,4096u);
    if (!a.dma) {
        setProperty("GTRcsFullArenaFailStage","arena-dma-alloc");
        freeClientArenaSlot(idx);
        return false;
    }
    const IOReturn bindRet=a.dma->setMemoryDescriptor(a.pool,true);
    if (bindRet!=kIOReturnSuccess) {
        setProperty("GTRcsFullArenaFailStage","arena-dma-bind");
        setProperty("GTRcsFullArenaFailCode",(UInt64)(UInt32)bindRet,32);
        freeClientArenaSlot(idx);
        return false;
    }
    a.dmaBound=true;

    UInt64 *leaves=reinterpret_cast<UInt64 *>(a.ptCPU);
    UInt64 offset=0ull;
    UInt32 mappedPages=0u;
    while (offset<IGGT_FULL_ARENA_BYTES && mappedPages<IGGT_FULL_ARENA_PAGES) {
        IODMACommand::Segment64 seg={};
        UInt32 count=1u;
        const IOReturn segRet=a.dma->gen64IOVMSegments(&offset,&seg,&count);
        if (segRet!=kIOReturnSuccess ||
            count!=1u || seg.fLength==0u || (seg.fLength & 4095u)!=0u ||
            (seg.fIOVMAddr & 4095u)!=0u ||
            !igGtTigerLakeClientDmaRangeOk(seg.fIOVMAddr,seg.fLength)) {
            setProperty("GTRcsFullArenaFailStage","arena-dma-seg");
            setProperty("GTRcsFullArenaFailCode",(UInt64)(UInt32)segRet,32);
            setProperty("GTRcsFullArenaFailPage",mappedPages,32);
            freeClientArenaSlot(idx);
            return false;
        }
        for (UInt64 sub=0ull; sub<seg.fLength && mappedPages<IGGT_FULL_ARENA_PAGES; sub+=4096ull) {
            const UInt64 leaf=igGtPpgttLeafEntry(seg.fIOVMAddr+sub,fPatIndex);
            if (!leaf) {
                setProperty("GTRcsFullArenaFailStage","arena-leaf");
                freeClientArenaSlot(idx);
                return false;
            }
            leaves[mappedPages++]=leaf;
        }
    }
    if (mappedPages!=IGGT_FULL_ARENA_PAGES || offset<IGGT_FULL_ARENA_BYTES) {
        setProperty("GTRcsFullArenaFailStage","arena-page-count");
        freeClientArenaSlot(idx);
        return false;
    }
    barrier();
    for (UInt32 k=0u; k<IGGT_FULL_ARENA_PT_COUNT; ++k) {
        const UInt64 pde=igGtPpgttTableEntry(a.ptBus+4096ull*k);
        if (!pde) {
            setProperty("GTRcsFullArenaFailStage","arena-pde");
            freeClientArenaSlot(idx);
            return false;
        }
        a.pdEntries[k]=pde;
    }
    a.ready=true;
    return true;
}

void IntelGtBringup::freeClientArenaSlot(UInt32 idx) {
    if (idx>=IGGT_FULL_MAX_CLIENTS) return;
    IntelGtClientArena &a=fClientArenas[idx];
    a.ready=false;
    a.inUse=false;
    for (UInt32 k=0u; k<IGGT_FULL_ARENA_PT_COUNT; ++k) a.pdEntries[k]=0ull;
    if (a.dmaBound) {
        a.dmaBound=false;
        a.dma->clearMemoryDescriptor();
    }
    OSSafeReleaseNULL(a.dma);
    if (a.ptDmaBound) {
        a.ptDmaBound=false;
        a.ptDMA->clearMemoryDescriptor();
    }
    OSSafeReleaseNULL(a.ptDMA);
    if (a.ptMap) { a.ptMap->release(); a.ptMap=nullptr; }
    a.ptCPU=nullptr;
    a.ptBus=0ull;
    if (a.ptPrepared) {
        a.ptPrepared=false;
        a.ptPool->complete(kIODirectionOutIn);
    }
    OSSafeReleaseNULL(a.ptPool);
    a.cpu=nullptr;
    OSSafeReleaseNULL(a.pool);
}

bool IntelGtBringup::allocateFullArena() {
    if (!fCPU || fFullArenaReady) return false;
    volatile UInt64 *pd=reinterpret_cast<volatile UInt64 *>(fCPU+Pd);
    for (UInt32 k=0u; k<IGGT_FULL_ARENA_PT_COUNT; ++k) {
        if (pd[IGGT_FULL_ARENA_FIRST_PD+k]!=0ull) {
            setProperty("GTRcsFullArenaFailStage","pd-occupied");
            return false;
        }
    }
    if (!allocateClientArenaSlot(0u)) return false;
    for (UInt32 k=0u; k<IGGT_FULL_ARENA_PT_COUNT; ++k)
        pd[IGGT_FULL_ARENA_FIRST_PD+k]=fClientArenas[0].pdEntries[k];
    barrier();
    fFullArenaInstalled=true;
    fFullArenaReady=true;
    setProperty("GTRcsFullArenaReady",true);
    setProperty("GTRcsFullArenaPages",(UInt64)IGGT_FULL_ARENA_PAGES,32);
    setProperty("GTRcsFullArenaMB",(UInt64)(IGGT_FULL_ARENA_BYTES/(1024u*1024u)),32);
    setProperty(IGGT_FULL_METAL_CAPABILITY,true);
    setProperty(IGGT_FULL_COMPUTE_CAPABILITY,true);
    return true;
}

void IntelGtBringup::releaseFullArena() {
    fFullArenaReady=false;
    fActiveFullArenaCPU=nullptr;
    if (fFullArenaInstalled && fCPU) {
        volatile UInt64 *pd=reinterpret_cast<volatile UInt64 *>(fCPU+Pd);
        for (UInt32 k=0u; k<IGGT_FULL_ARENA_PT_COUNT; ++k)
            pd[IGGT_FULL_ARENA_FIRST_PD+k]=0ull;
        barrier();
        fFullArenaInstalled=false;
    }
    for (UInt32 i=0u; i<IGGT_FULL_MAX_CLIENTS; ++i) freeClientArenaSlot(i);
}

IOMemoryDescriptor *IntelGtBringup::acquireClientArena(SInt32 *outSlot) {
    if (!fQueueLock || !outSlot) return nullptr;
    *outSlot=-1;
    IOLockLock(fQueueLock);
    IOMemoryDescriptor *result=nullptr;
    if (fRcsTriangleRequested && fFullArenaReady && fRuntimeWindowOpen && !fFaulted) {
        if (!fFullMetalMultiClient) {
            if (fClientArenas[0].ready && fClientArenas[0].pool) {
                fClientArenas[0].pool->retain();
                result=fClientArenas[0].pool;
                *outSlot=0;
            }
        } else {
            for (UInt32 s=0u; s<IGGT_FULL_MAX_CLIENTS; ++s) {
                if (!fClientArenas[s].inUse) {
                    if (allocateClientArenaSlot(s) && fClientArenas[s].pool) {
                        fClientArenas[s].inUse=true;
                        fClientArenas[s].pool->retain();
                        result=fClientArenas[s].pool;
                        *outSlot=(SInt32)s;
                    }
                    break;
                }
            }
        }
    }
    IOLockUnlock(fQueueLock);
    return result;
}

void IntelGtBringup::releaseClientArena(SInt32 slot) {
    if (!fQueueLock || slot<0 || slot>=(SInt32)IGGT_FULL_MAX_CLIENTS) return;
    IOLockLock(fQueueLock);
    if (fFullMetalMultiClient) {
        fClientArenas[slot].inUse=false;
        if (slot>1 && !fFaulted) freeClientArenaSlot((UInt32)slot);
    }
    IOLockUnlock(fQueueLock);
}

IOReturn IntelGtBringup::runTriangleProof(UInt32 draw) {
    if (draw > 1u) return kIOReturnBadArgument;

    IOLockLock(fQueueLock);
    UInt64 now=0;
    clock_get_uptime(&now);
    if (!fRcsTriangleRequested || fRcsRenderPasses != 0u || !fRuntimeWindowOpen ||
        now>=fRuntimeDeadline || fFaulted || !fCompleted) {
        IOLockUnlock(fQueueLock);
        return kIOReturnNotReady;
    }

    fRcsTriangleDrawReq=nullptr;
    fRcsTriangleDrawResp=nullptr;
    fRcsRenderPassReq=nullptr;
    fRcsRenderPassResp=nullptr;
    fRcsHighResReq=nullptr;
    fRcsHighResResp=nullptr;
    fRcsFullRenderReq=nullptr;
    fRcsFullComputeReq=nullptr;
    fRcsHighResPresentActive=false;
    setProperty("GTRcsTriangleDrawRequested",draw!=0u);
    setProperty("GTRcsTriangleSetupPassed",false);
    setProperty("GTRcsTriangleDrawPassed",false);
    const bool setup=(fRcsClaimed || claimRcsComputeEngine()) && runRcsComputeProof(0u);
    setProperty("GTRcsTriangleSetupPassed",setup);
    if (setup && draw) clock_get_uptime(&now);
    const bool drawn=setup && draw && now<fRuntimeDeadline && runRcsComputeProof(1u);
    setProperty("GTRcsTriangleDrawPassed",drawn);

    fRuntimeWindowOpen=false;
    fFaulted=true;
    const bool released=releaseOwnedEngine("RCS triangle proof") && fWakeReleaseVerified;
    setProperty("GTRcsTriangleReleased",released);
    setProperty("GTExperimentalRuntimeReleased",released);
    setProperty("GTExperimentalRuntimeState",released ? "triangle-released" :
                                                        "triangle-release-unverified");
    if (released) {
        dropIdleSleepAssertion();
        setProperty("GTTeardownIdleSleepAssertion",false);
    }
    IOLockUnlock(fQueueLock);
    return setup && (!draw || drawn) && released ? kIOReturnSuccess : kIOReturnIOError;
}

IOReturn IntelGtBringup::runTriangleDraw(const IgGtTriangleDrawRequest &request,
                                         IgGtTriangleDrawResponse &response) {
    IGU32 validatedVertices[3][6];
    if (!igGtRcsTriangleRgbValidateRequest(&request,validatedVertices))
        return kIOReturnBadArgument;

    IOLockLock(fQueueLock);
    UInt64 now=0;
    clock_get_uptime(&now);
    if (!fRcsTriangleRequested || !fRuntimeWindowOpen || now>=fRuntimeDeadline ||
        fFaulted || !fCompleted) {
        IOLockUnlock(fQueueLock);
        return kIOReturnNotReady;
    }

    bzero(&response,sizeof(response));
    fRcsTriangleDrawReq=&request;
    fRcsTriangleDrawResp=&response;
    fRcsRenderPassReq=nullptr;
    fRcsRenderPassResp=nullptr;
    fRcsHighResReq=nullptr;
    fRcsHighResResp=nullptr;
    fRcsFullRenderReq=nullptr;
    fRcsFullComputeReq=nullptr;
    fRcsHighResPresentActive=false;
    setProperty("GTRcsTriangleDrawRequested",true);
    setProperty("GTRcsTriangleRgbRequested",true);
    setProperty("GTRcsTriangleDrawPassed",false);
    const bool drawn=(fRcsClaimed || claimRcsComputeEngine()) && runRcsComputeProof(fRcsRenderPasses);
    setProperty("GTRcsTriangleDrawPassed",drawn);
    fRcsTriangleDrawReq=nullptr;
    fRcsTriangleDrawResp=nullptr;

    fRuntimeWindowOpen=false;
    fFaulted=true;
    const bool released=releaseOwnedEngine("RCS RGB triangle draw") && fWakeReleaseVerified;
    setProperty("GTRcsTriangleReleased",released);
    setProperty("GTExperimentalRuntimeReleased",released);
    setProperty("GTExperimentalRuntimeState",released ? "triangle-released" :
                                                        "triangle-release-unverified");
    if (released) {
        dropIdleSleepAssertion();
        setProperty("GTTeardownIdleSleepAssertion",false);
    }
    if (!drawn || !released) bzero(&response,sizeof(response));
    IOLockUnlock(fQueueLock);
    return drawn && released ? kIOReturnSuccess : kIOReturnIOError;
}

IOReturn IntelGtBringup::runRenderPass(const IgGtRenderPassRequest &request,
                                       IgGtRenderPassResponse &response) {
    if (!igGtRcsRenderPassValidate(&request)) return kIOReturnBadArgument;

    IOLockLock(fQueueLock);
    UInt64 now=0;
    clock_get_uptime(&now);
    if (!fRcsTriangleRequested || fRcsRenderPasses>=IGGT_RENDER_PASS_LIMIT ||
        !fRuntimeWindowOpen || now>=fRuntimeDeadline || fFaulted || !fCompleted) {
        IOLockUnlock(fQueueLock);
        return kIOReturnNotReady;
    }

    bzero(&response,sizeof(response));
    fRcsTriangleDrawReq=nullptr;
    fRcsTriangleDrawResp=nullptr;
    fRcsRenderPassReq=&request;
    fRcsRenderPassResp=&response;
    fRcsHighResReq=nullptr;
    fRcsHighResResp=nullptr;
    fRcsFullRenderReq=nullptr;
    fRcsFullComputeReq=nullptr;
    fRcsHighResPresentActive=false;
    setProperty("GTRcsRenderPassRequested",true);
    setProperty("GTRcsRenderPassDraws",request.drawCount,32);
    setProperty("GTRcsRenderPassVertices",request.vertexCount,32);
    setProperty("GTRcsRenderPassFlags",request.flags,32);
    setProperty("GTRcsRenderPassPassed",false);
    const bool passed=(fRcsClaimed || claimRcsComputeEngine()) && runRcsComputeProof(fRcsRenderPasses);
    fRcsRenderPassReq=nullptr;
    fRcsRenderPassResp=nullptr;

    const bool releaseNow=!passed ||
        (request.flags & IGGT_RENDER_FLAG_RELEASE_AFTER)!=0u ||
        (fRcsRenderPasses+1u>=IGGT_RENDER_PASS_LIMIT);
    if (!releaseNow && stopRcsComputeEngine()) {
        ++fRcsRenderPasses;
        setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
        setProperty("GTRcsRenderPassPassed",true);
        setProperty("GTExperimentalRuntimeState","render-idle");
        IOLockUnlock(fQueueLock);
        return kIOReturnSuccess;
    }

    fRuntimeWindowOpen=false;
    fFaulted=true;
    const bool released=releaseOwnedEngine("RCS 3D render pass session") && fWakeReleaseVerified;
    if (passed && released) {
        ++fRcsRenderPasses;
        setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
    } else {
        bzero(&response,sizeof(response));
    }
    setProperty("GTRcsRenderPassPassed",passed && released);
    setProperty("GTRcsTriangleReleased",released);
    setProperty("GTExperimentalRuntimeReleased",released);
    setProperty("GTExperimentalRuntimeState",released ? "render-released" :
                                                        "render-release-unverified");
    if (released) {
        dropIdleSleepAssertion();
        setProperty("GTTeardownIdleSleepAssertion",false);
    }
    IOLockUnlock(fQueueLock);
    return passed && released ? kIOReturnSuccess : kIOReturnIOError;
}

IOReturn IntelGtBringup::runHighResRenderPass(const IgGtHighResPassRequest &request,
                                              IgGtHighResPassResponse *fullOut,
                                              IgGtHighResPresentResponse *presOut) {
    IOLockLock(fQueueLock);
    UInt64 now=0;
    clock_get_uptime(&now);
    if (!fRcsTriangleRequested || !fHighResReady || !fHighResCPU ||
        fRcsRenderPasses>=IGGT_HIGHRES_PASS_LIMIT ||
        !fRuntimeWindowOpen || now>=fRuntimeDeadline || fFaulted || !fCompleted) {
        IOLockUnlock(fQueueLock);
        return kIOReturnNotReady;
    }
    if (!igGtRcsHighResValidateRequest(&request,fHighResTexUploaded)) {
        IOLockUnlock(fQueueLock);
        return kIOReturnBadArgument;
    }

    const bool wantPresent=(request.flags & IGGT_HIGHRES_FLAG_PRESENT_SCANOUT)!=0u;
    if (presOut && !wantPresent) {
        IOLockUnlock(fQueueLock);
        return kIOReturnBadArgument;
    }

    IgGtRcsScanoutPresentSpec presentSpec={};
    UInt32 scanW=0u, scanH=0u;
    if (wantPresent) {
        IGGtPresentTarget target={};
        IGGtScanoutFill fill={};
        if (!scanoutPresentTarget(&target) || !validateScanoutMapping()) {
            IOLockUnlock(fQueueLock);
            return kIOReturnNotReady;
        }
        if (igGtScanoutFillRect32(&target.plan,target.width,target.height,
                                  target.strideBytes,target.bytesPerPixel,
                                  request.presentX,request.presentY,
                                  request.presentWidth,request.presentHeight,&fill)!=IG_GTSCAN_FILL_OK ||
            (fill.gpuAddress & 63u)!=0u || (target.strideBytes & 63u)!=0u) {
            IOLockUnlock(fQueueLock);
            return kIOReturnBadArgument;
        }
        presentSpec.dstGpuAddr=fill.gpuAddress;
        presentSpec.dstPitchBytes=target.strideBytes;
        presentSpec.dstWidth=request.presentWidth;
        presentSpec.dstHeight=request.presentHeight;
        presentSpec.linearFilter=(request.flags & IGGT_HIGHRES_FLAG_PRESENT_LINEAR)!=0u;
        scanW=target.width;
        scanH=target.height;
    }

    if (fullOut) bzero(fullOut,sizeof(*fullOut));
    if (presOut) bzero(presOut,sizeof(*presOut));
    fRcsTriangleDrawReq=nullptr;
    fRcsTriangleDrawResp=nullptr;
    fRcsRenderPassReq=nullptr;
    fRcsRenderPassResp=nullptr;
    fRcsHighResReq=&request;
    fRcsHighResResp=fullOut;
    fRcsHighResPresentAddr=presentSpec.dstGpuAddr;
    fRcsHighResPresentPitch=presentSpec.dstPitchBytes;
    fRcsHighResPresentW=presentSpec.dstWidth;
    fRcsHighResPresentH=presentSpec.dstHeight;
    fRcsHighResPresentLinear=presentSpec.linearFilter;
    fRcsHighResPresentActive=wantPresent;
    setProperty("GTRcsHighResPassRequested",true);
    setProperty("GTRcsHighResLivePresentActive",wantPresent);
    const bool passed=(fRcsClaimed || claimRcsComputeEngine()) && runRcsComputeProof(fRcsRenderPasses);
    fRcsHighResReq=nullptr;
    fRcsHighResResp=nullptr;
    fRcsFullRenderReq=nullptr;
    fRcsFullComputeReq=nullptr;
    fRcsHighResPresentActive=false;

    if (passed && (request.flags & IGGT_RENDER_FLAG_TEX_ENABLE)!=0u &&
        (request.flags & IGGT_HIGHRES_FLAG_KEEP_TEXTURE)==0u) {
        fHighResTexUploaded=true;
    }

    const UInt32 completedIndex=fRcsRenderPasses+1u;
    if (passed) {
        if (fullOut) {
            fullOut->presented=wantPresent ? 1u : 0u;
            fullOut->presentX=wantPresent ? request.presentX : 0u;
            fullOut->presentY=wantPresent ? request.presentY : 0u;
            fullOut->presentWidth=wantPresent ? request.presentWidth : 0u;
            fullOut->presentHeight=wantPresent ? request.presentHeight : 0u;
            fullOut->passIndex=completedIndex;
        }
        if (presOut) {
            presOut->width=request.width;
            presOut->height=request.height;
            presOut->presented=1u;
            presOut->presentX=request.presentX;
            presOut->presentY=request.presentY;
            presOut->presentWidth=request.presentWidth;
            presOut->presentHeight=request.presentHeight;
            presOut->scanoutWidth=scanW;
            presOut->scanoutHeight=scanH;
            presOut->passIndex=completedIndex;
        }
    }

    const bool releaseNow=!passed ||
        (request.flags & IGGT_RENDER_FLAG_RELEASE_AFTER)!=0u ||
        (completedIndex>=IGGT_HIGHRES_PASS_LIMIT);
    if (!releaseNow && stopRcsComputeEngine()) {
        fRcsRenderPasses=completedIndex;
        setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
        setProperty("GTRcsRenderPassPassed",true);
        setProperty("GTExperimentalRuntimeState","render-idle");
        IOLockUnlock(fQueueLock);
        return kIOReturnSuccess;
    }

    fRuntimeWindowOpen=false;
    fFaulted=true;
    const bool released=releaseOwnedEngine("RCS high-res 3D session") && fWakeReleaseVerified;
    if (passed && released) {
        fRcsRenderPasses=completedIndex;
        setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
    } else {
        if (fullOut) bzero(fullOut,sizeof(*fullOut));
        if (presOut) bzero(presOut,sizeof(*presOut));
    }
    setProperty("GTRcsRenderPassPassed",passed && released);
    setProperty("GTRcsTriangleReleased",released);
    setProperty("GTExperimentalRuntimeReleased",released);
    setProperty("GTExperimentalRuntimeState",released ? "render-released" :
                                                        "render-release-unverified");
    if (released) {
        dropIdleSleepAssertion();
        setProperty("GTTeardownIdleSleepAssertion",false);
    }
    IOLockUnlock(fQueueLock);
    return passed && released ? kIOReturnSuccess : kIOReturnIOError;
}

IOReturn IntelGtBringup::runFullRenderPass(const IgGtFullRenderRequest &request,
                                           IgGtFullRenderResponse &response,
                                           SInt32 clientSlot, bool isAdmin) {
    IOLockLock(fQueueLock);
    UInt64 now=0;
    clock_get_uptime(&now);
    const UInt32 slot=(clientSlot>=0 && clientSlot<(SInt32)IGGT_FULL_MAX_CLIENTS) ? (UInt32)clientSlot : 0u;
    const bool expired=!fFullMetalMultiClient &&
        (now>=fRuntimeDeadline || fRcsRenderPasses>=IGGT_FULL_PASS_LIMIT);
    if (!fRcsTriangleRequested || !fFullArenaReady || !fClientArenas[slot].ready || !fClientArenas[slot].cpu ||
        !fRuntimeWindowOpen || expired || fFaulted || !fCompleted) {
        IOLockUnlock(fQueueLock);
        return kIOReturnNotReady;
    }
    const bool wantPresent=(request.flags & IGGT_HIGHRES_FLAG_PRESENT_SCANOUT)!=0u;
    if (wantPresent && !isAdmin) {
        // Non-root desktop apps render into their own IOSurface/CAMetalLayer, never raw eDP scanout.
        IOLockUnlock(fQueueLock);
        return kIOReturnNotPrivileged;
    }
    UInt8 *arenaCpu=fClientArenas[slot].cpu;
    if ((request.flags & IGGT_FULL_FLAG_FLUSH_CODE)!=0u && request.flushCodeBytes!=0u &&
        request.flushCodeOffset<=IGGT_FULL_CODE_BYTES &&
        request.flushCodeBytes<=IGGT_FULL_CODE_BYTES-request.flushCodeOffset) {
        const UInt32 codeAvail=IGGT_FULL_CODE_BYTES-request.flushCodeOffset;
        const UInt32 codeFlush=(request.flushCodeBytes+128u<=codeAvail) ? (request.flushCodeBytes+128u) : codeAvail;
        igGtHighResFlushCpuRange(arenaCpu+IGGT_FULL_CODE_OFFSET+request.flushCodeOffset,codeFlush);
    }
    const IGU32 *codeHeap=reinterpret_cast<const IGU32 *>(arenaCpu+IGGT_FULL_CODE_OFFSET);
    if (!igGtRcsFullValidateRenderRequest(&request,codeHeap)) {
        IOLockUnlock(fQueueLock);
        return kIOReturnBadArgument;
    }

    IgGtRcsScanoutPresentSpec presentSpec={};
    UInt32 scanW=0u, scanH=0u;
    fQuietFastPath=(fRcsRenderPasses>0u);
    if (wantPresent) {
        IGGtPresentTarget target={};
        IGGtScanoutFill fill={};
        if (!scanoutPresentTarget(&target) || !validateScanoutMapping()) {
            fQuietFastPath=false;
            IOLockUnlock(fQueueLock);
            return kIOReturnNotReady;
        }
        if (igGtScanoutFillRect32(&target.plan,target.width,target.height,
                                  target.strideBytes,target.bytesPerPixel,
                                  request.presentX,request.presentY,
                                  request.presentWidth,request.presentHeight,&fill)!=IG_GTSCAN_FILL_OK ||
            (fill.gpuAddress & 63u)!=0u || (target.strideBytes & 63u)!=0u) {
            fQuietFastPath=false;
            IOLockUnlock(fQueueLock);
            return kIOReturnBadArgument;
        }
        presentSpec.dstGpuAddr=fill.gpuAddress;
        presentSpec.dstPitchBytes=target.strideBytes;
        presentSpec.dstWidth=request.presentWidth;
        presentSpec.dstHeight=request.presentHeight;
        presentSpec.linearFilter=(request.flags & IGGT_HIGHRES_FLAG_PRESENT_LINEAR)!=0u;
        scanW=target.width;
        scanH=target.height;
    }

    // Swap per-client isolated PPGTT PD entries pd[16..27] for this submission!
    volatile UInt64 *pd=reinterpret_cast<volatile UInt64 *>(fCPU+Pd);
    for (UInt32 k=0u; k<IGGT_FULL_ARENA_PT_COUNT; ++k)
        pd[IGGT_FULL_ARENA_FIRST_PD+k]=fClientArenas[slot].pdEntries[k];
    barrier();
    fActiveFullArenaCPU=arenaCpu;

    bzero(&response,sizeof(response));
    fRcsTriangleDrawReq=nullptr;
    fRcsTriangleDrawResp=nullptr;
    fRcsRenderPassReq=nullptr;
    fRcsRenderPassResp=nullptr;
    fRcsHighResReq=nullptr;
    fRcsHighResResp=nullptr;
    fRcsFullRenderReq=&request;
    fRcsFullComputeReq=nullptr;
    fRcsHighResPresentAddr=presentSpec.dstGpuAddr;
    fRcsHighResPresentPitch=presentSpec.dstPitchBytes;
    fRcsHighResPresentW=presentSpec.dstWidth;
    fRcsHighResPresentH=presentSpec.dstHeight;
    fRcsHighResPresentLinear=presentSpec.linearFilter;
    fRcsHighResPresentActive=wantPresent;
    fQuietFastPath=(fRcsRenderPasses>0u);
    if (!fQuietFastPath) setProperty("GTRcsFullMetalPassRequested",true);
    const bool passed=(fRcsClaimed || claimRcsComputeEngine()) && runRcsComputeProof(fRcsRenderPasses);
    fRcsFullRenderReq=nullptr;
    fRcsHighResPresentActive=false;
    fActiveFullArenaCPU=nullptr;

    const UInt32 completedIndex=fRcsRenderPasses+1u;
    if (passed) {
        response.width=request.width;
        response.height=request.height;
        response.pitchBytes=igGtRcsFullRtPitchBytes(request.width,request.colorFormat);
        response.presented=wantPresent ? 1u : 0u;
        response.presentX=wantPresent ? request.presentX : 0u;
        response.presentY=wantPresent ? request.presentY : 0u;
        response.presentWidth=wantPresent ? request.presentWidth : 0u;
        response.presentHeight=wantPresent ? request.presentHeight : 0u;
        response.scanoutWidth=scanW;
        response.scanoutHeight=scanH;
        response.passIndex=completedIndex;
        response.fenceValue=fRcsSequence;
    }

    const bool releaseNow=!passed ||
        (!fFullMetalMultiClient && ((request.flags & IGGT_RENDER_FLAG_RELEASE_AFTER)!=0u ||
                                    completedIndex>=IGGT_FULL_PASS_LIMIT));
    if (!releaseNow && stopRcsComputeEngine()) {
        fRcsRenderPasses=completedIndex;
        if (!fQuietFastPath || (fRcsRenderPasses & 63u)==0u) {
            setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
            setProperty("GTRcsRenderPassPassed",true);
            setProperty("GTExperimentalRuntimeState","render-idle");
        }
        fQuietFastPath=false;
        IOLockUnlock(fQueueLock);
        return kIOReturnSuccess;
    }
    fQuietFastPath=false;

    fRuntimeWindowOpen=false;
    fFaulted=true;
    const bool released=releaseOwnedEngine("RCS Full Metal session") && fWakeReleaseVerified;
    if (passed && released) {
        fRcsRenderPasses=completedIndex;
        setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
    } else {
        bzero(&response,sizeof(response));
    }
    setProperty("GTRcsRenderPassPassed",passed && released);
    setProperty("GTRcsTriangleReleased",released);
    setProperty("GTExperimentalRuntimeReleased",released);
    setProperty("GTExperimentalRuntimeState",released ? "render-released" :
                                                        "render-release-unverified");
    if (released) {
        dropIdleSleepAssertion();
        setProperty("GTTeardownIdleSleepAssertion",false);
    }
    IOLockUnlock(fQueueLock);
    return passed && released ? kIOReturnSuccess : kIOReturnIOError;
}

IOReturn IntelGtBringup::runFullCompute(const IgGtFullComputeRequest &request,
                                        IgGtFullComputeResponse &response,
                                        SInt32 clientSlot) {
    IOLockLock(fQueueLock);
    UInt64 now=0;
    clock_get_uptime(&now);
    const UInt32 slot=(clientSlot>=0 && clientSlot<(SInt32)IGGT_FULL_MAX_CLIENTS) ? (UInt32)clientSlot : 0u;
    const bool expired=!fFullMetalMultiClient &&
        (now>=fRuntimeDeadline || fRcsRenderPasses>=IGGT_FULL_PASS_LIMIT);
    if (!fRcsTriangleRequested || !fFullArenaReady || !fClientArenas[slot].ready || !fClientArenas[slot].cpu ||
        !fRuntimeWindowOpen || expired || fFaulted || !fCompleted) {
        IOLockUnlock(fQueueLock);
        return kIOReturnNotReady;
    }
    UInt8 *arenaCpu=fClientArenas[slot].cpu;
    if ((request.flags & IGGT_FULL_FLAG_FLUSH_CODE)!=0u &&
        request.csCodeOffset<=IGGT_FULL_CODE_BYTES &&
        request.csCodeBytes<=IGGT_FULL_CODE_BYTES-request.csCodeOffset) {
        const UInt32 codeAvail=IGGT_FULL_CODE_BYTES-request.csCodeOffset;
        const UInt32 codeFlush=(request.csCodeBytes+128u<=codeAvail) ? (request.csCodeBytes+128u) : codeAvail;
        igGtHighResFlushCpuRange(arenaCpu+IGGT_FULL_CODE_OFFSET+request.csCodeOffset,codeFlush);
    }
    const IGU32 *codeHeap=reinterpret_cast<const IGU32 *>(arenaCpu+IGGT_FULL_CODE_OFFSET);
    if (!igGtRcsFullValidateComputeRequest(&request,codeHeap)) {
        IOLockUnlock(fQueueLock);
        return kIOReturnBadArgument;
    }

    volatile UInt64 *pd=reinterpret_cast<volatile UInt64 *>(fCPU+Pd);
    for (UInt32 k=0u; k<IGGT_FULL_ARENA_PT_COUNT; ++k)
        pd[IGGT_FULL_ARENA_FIRST_PD+k]=fClientArenas[slot].pdEntries[k];
    barrier();
    fActiveFullArenaCPU=arenaCpu;

    bzero(&response,sizeof(response));
    fRcsTriangleDrawReq=nullptr;
    fRcsTriangleDrawResp=nullptr;
    fRcsRenderPassReq=nullptr;
    fRcsRenderPassResp=nullptr;
    fRcsHighResReq=nullptr;
    fRcsHighResResp=nullptr;
    fRcsFullRenderReq=nullptr;
    fRcsFullComputeReq=&request;
    fRcsHighResPresentActive=false;
    fQuietFastPath=(fRcsRenderPasses>0u);
    if (!fQuietFastPath) setProperty("GTRcsFullComputeRequested",true);
    const bool passed=(fRcsClaimed || claimRcsComputeEngine()) && runRcsComputeProof(fRcsRenderPasses);
    fRcsFullComputeReq=nullptr;
    fActiveFullArenaCPU=nullptr;

    const UInt32 completedIndex=fRcsRenderPasses+1u;
    if (passed) {
        const UInt32 gz=request.groupCountZ ? request.groupCountZ : 1u;
        response.groupsExecuted=request.groupCountX*request.groupCountY*gz;
        response.passIndex=completedIndex;
        response.fenceValue=fRcsSequence;
    }

    const bool releaseNow=!passed ||
        (!fFullMetalMultiClient && ((request.flags & IGGT_RENDER_FLAG_RELEASE_AFTER)!=0u ||
                                    completedIndex>=IGGT_FULL_PASS_LIMIT));
    if (!releaseNow && stopRcsComputeEngine()) {
        fRcsRenderPasses=completedIndex;
        if (!fQuietFastPath || (fRcsRenderPasses & 63u)==0u) {
            setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
            setProperty("GTRcsFullComputePassed",true);
            setProperty("GTExperimentalRuntimeState","render-idle");
        }
        fQuietFastPath=false;
        IOLockUnlock(fQueueLock);
        return kIOReturnSuccess;
    }
    fQuietFastPath=false;

    fRuntimeWindowOpen=false;
    fFaulted=true;
    const bool released=releaseOwnedEngine("RCS Full Compute session") && fWakeReleaseVerified;
    if (passed && released) {
        fRcsRenderPasses=completedIndex;
        setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
    } else {
        bzero(&response,sizeof(response));
    }
    setProperty("GTRcsFullComputePassed",passed && released);
    setProperty("GTRcsTriangleReleased",released);
    setProperty("GTExperimentalRuntimeReleased",released);
    setProperty("GTExperimentalRuntimeState",released ? "render-released" :
                                                        "render-release-unverified");
    if (released) {
        dropIdleSleepAssertion();
        setProperty("GTTeardownIdleSleepAssertion",false);
    }
    IOLockUnlock(fQueueLock);
    return passed && released ? kIOReturnSuccess : kIOReturnIOError;
}

bool IntelGtBringup::stageTriangleImage() {
    static_assert(IG_GTRT_VERTEX_VA==Source && IG_GTRT_TARGET_VA==Dest &&
                  IG_GTRT_FENCE_VA==Fence && IG_GTRT_BATCH_VA==Batch &&
                  IG_GTRT_SURFACE_VA==SurfaceState && IG_GTRT_DYNAMIC_VA==DynamicState &&
                  IG_GTR3D_UNIFORM_VA==IndirectObject && IG_GTRT_KERNEL_VA==Kernel &&
                  IG_GTR3D_TEX_VA+4096u<=PoolBytes,
                  "3D render image must match private PPGTT pool layout");
    if (fRcsFullComputeReq) {
        if (!fFullArenaReady || !fActiveFullArenaCPU) return false;
        IGU32 batchWords=0u;
        if (!igGtRcsFullWriteComputeImage(
                reinterpret_cast<UInt32 *>(fCPU),PoolBytes,
                reinterpret_cast<UInt32 *>(fActiveFullArenaCPU),IGGT_FULL_ARENA_BYTES,
                fRcsFullComputeReq,fRcsSequence,&batchWords))
            return false;
        const bool llcCoh=igGtUseLlcCoherent(this);
        if (!llcCoh) {
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DATA_OFFSET+fRcsFullComputeReq->inBufOffset,
                                     fRcsFullComputeReq->inBufBytes);
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DATA_OFFSET+fRcsFullComputeReq->outBufOffset,
                                     fRcsFullComputeReq->outBufBytes);
            if ((fRcsFullComputeReq->flags & IGGT_FULL_COMPUTE_BIND_TEX)!=0u) {
                const bool texTileY=(fRcsFullComputeReq->flags & IGGT_FULL_COMPUTE_TEX_TILEY)!=0u;
                const UInt32 texBaseOff=(fRcsFullComputeReq->flags & IGGT_FULL_COMPUTE_TEX_EXTENDED)
                    ? IGGT_FULL_COMPUTE_TEX_EXT_OFFSET : IGGT_FULL_TEX_OFFSET;
                if (fRcsFullComputeReq->texWidth!=0u && fRcsFullComputeReq->texHeight!=0u) {
                    const UInt32 texRows=texTileY ? ((fRcsFullComputeReq->texHeight+31u)&~31u) : fRcsFullComputeReq->texHeight;
                    igGtHighResFlushCpuRange(fActiveFullArenaCPU+texBaseOff+fRcsFullComputeReq->texOffset,
                                             fRcsFullComputeReq->texPitchBytes*texRows);
                }
                if (fRcsFullComputeReq->texInWidth!=0u && fRcsFullComputeReq->texInHeight!=0u) {
                    const UInt32 inRows=texTileY ? ((fRcsFullComputeReq->texInHeight+31u)&~31u) : fRcsFullComputeReq->texInHeight;
                    igGtHighResFlushCpuRange(fActiveFullArenaCPU+texBaseOff+fRcsFullComputeReq->texInOffset,
                                             fRcsFullComputeReq->texInPitchBytes*inRows);
                }
                if (fRcsFullComputeReq->texIn2Width!=0u && fRcsFullComputeReq->texIn2Height!=0u) {
                    const UInt32 in2Rows=texTileY ? ((fRcsFullComputeReq->texIn2Height+31u)&~31u) : fRcsFullComputeReq->texIn2Height;
                    igGtHighResFlushCpuRange(fActiveFullArenaCPU+texBaseOff+fRcsFullComputeReq->texIn2Offset,
                                             fRcsFullComputeReq->texIn2PitchBytes*in2Rows);
                }
            }
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET,256u);
            const UInt32 uniFlushBytes=((fRcsFullComputeReq->flags & IGGT_FULL_COMPUTE_RAW_INDIRECT)!=0u)
                ? fRcsFullComputeReq->indirectDataBytes : 256u;
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_UNI_OFFSET,uniFlushBytes);
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_SURF_OFFSET,768u);
        } else {
            __asm__ volatile("sfence" ::: "memory");
        }
        igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_BATCH_OFFSET,batchWords*4u);
        return true;
    }
    const UInt32 l3=read32(0xB134u);
    const bool l3Ready=igGtRcsTriangleL3Ready(l3) && read32(0xB134u)==l3;
    const UInt32 gtMode=read32(0x7008u);
    const bool gtModeReady=gtMode!=0xFFFFFFFFu && (gtMode&(1u<<10))==0u && read32(0x7008u)==gtMode;
    const UInt32 ffMode2=read32(0x6604u);
    if (!fQuietFastPath || !l3Ready || !gtModeReady) {
        setProperty("GTRcsTriangleL3Allocation",l3,32);
        setProperty("GTRcsTriangleL3Ready",l3Ready);
        setProperty("GTRcsTriangleGtMode",gtMode,32);
        setProperty("GTRcsTriangleGtModeReady",gtModeReady);
        setProperty("GTRcsTriangleFfMode2",ffMode2,32);
    }
    if (!l3Ready || !gtModeReady) return false;
    if (fRcsFullRenderReq) {
        if (!fFullArenaReady || !fActiveFullArenaCPU) return false;
        if (!fQuietFastPath) {
            setProperty("GTRcsTriangleDrawWidth",fRcsFullRenderReq->width,32);
            setProperty("GTRcsTriangleDrawHeight",fRcsFullRenderReq->height,32);
            setProperty("GTRcsTriangleDrawClearColor",fRcsFullRenderReq->clearColor,32);
        }
        IgGtRcsScanoutPresentSpec presentSpec={
            fRcsHighResPresentAddr,fRcsHighResPresentPitch,
            fRcsHighResPresentW,fRcsHighResPresentH,fRcsHighResPresentLinear
        };
        IGU32 batchWords=0u;
        if (!igGtRcsFullWriteRenderImage(
                reinterpret_cast<UInt32 *>(fCPU),PoolBytes,
                reinterpret_cast<UInt32 *>(fActiveFullArenaCPU),IGGT_FULL_ARENA_BYTES,
                fRcsFullRenderReq,
                fRcsHighResPresentActive ? &presentSpec : nullptr,
                fRcsSequence,l3,&batchWords))
            return false;
        const bool gpuClear=(fRcsFullRenderReq->loadAction==IGGT_LOAD_ACTION_CLEAR) &&
                            ((fRcsFullRenderReq->flags & IGGT_FULL_FLAG_GPU_CLEAR)!=0u);
        const bool rt1En=(fRcsFullRenderReq->flags & IGGT_FULL_FLAG_RT1_ENABLE)!=0u;
        const bool rt1Clr=rt1En && ((fRcsFullRenderReq->flags & IGGT_FULL_FLAG_RT1_CLEAR)!=0u);
        const bool stEn=(fRcsFullRenderReq->flags & IGGT_FULL_FLAG_STENCIL_ENABLE)!=0u;
        const bool stClr=stEn && ((fRcsFullRenderReq->flags & IGGT_FULL_FLAG_STENCIL_CLEAR)!=0u);
        const bool llcCoh=igGtUseLlcCoherent(this);
        if (!llcCoh) {
            if (!gpuClear) {
                const UInt32 rtPitch=igGtRcsFullRtPitchBytes(fRcsFullRenderReq->width,fRcsFullRenderReq->colorFormat);
                const UInt32 colorRowBytes=fRcsFullRenderReq->width*igGtFullColorFmtBpp(fRcsFullRenderReq->colorFormat);
                igGtHighResFlushRect(fActiveFullArenaCPU+IGGT_FULL_COLOR_OFFSET,
                                     rtPitch,colorRowBytes,fRcsFullRenderReq->height);
                if (fRcsFullRenderReq->loadAction==IGGT_LOAD_ACTION_CLEAR &&
                    (fRcsFullRenderReq->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE)!=0u) {
                    const UInt32 dPitch=(fRcsFullRenderReq->width<=1920u) ? IGGT_FULL_PITCH_BYTES : ((fRcsFullRenderReq->width*4u+127u)&~127u);
                    const UInt32 alignedRows=(fRcsFullRenderReq->height+31u)&~31u;
                    igGtHighResFlushRect(fActiveFullArenaCPU+IGGT_FULL_DEPTH_OFFSET,
                                         dPitch,fRcsFullRenderReq->width*4u,alignedRows);
                }
            }
            if (rt1En && !rt1Clr) {
                const UInt32 rt1Fmt=fRcsFullRenderReq->rt1Format ? fRcsFullRenderReq->rt1Format : IGGT_SURF_FMT_RG16_FLOAT;
                const UInt32 rt1Pitch=igGtRcsFullRt1PitchBytes(fRcsFullRenderReq->width,rt1Fmt);
                igGtHighResFlushRect(fActiveFullArenaCPU+IGGT_FULL_DEPTH_OFFSET,
                                     rt1Pitch,fRcsFullRenderReq->width*igGtFullColorFmtBpp(rt1Fmt),fRcsFullRenderReq->height);
            }
            if (stClr) {
                const UInt32 sPitch=igGtRcsFullStencilPitchBytes(fRcsFullRenderReq->width);
                const UInt32 alignedRows=(fRcsFullRenderReq->height+31u)&~31u;
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+fRcsFullRenderReq->stencilOffset,
                                         alignedRows*sPitch);
            }
            if (gpuClear) {
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DATA_OFFSET+
                                         IG_GTFM_CLEAR_QUAD_VERT*sizeof(IgGtRenderVertex3DBits),128u);
            }
            if (fRcsHighResPresentActive || rt1Clr) {
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DATA_OFFSET+
                                         IG_GTFM_PRESENT_QUAD_VERT*sizeof(IgGtRenderVertex3DBits),128u);
            }
            if (fRcsFullRenderReq->flushVertBytes!=0u) {
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DATA_OFFSET,
                                         fRcsFullRenderReq->flushVertBytes);
            }
            if ((fRcsFullRenderReq->flags & IGGT_FULL_FLAG_FLUSH_TEX)!=0u &&
                fRcsFullRenderReq->flushTexBytes!=0u) {
                const UInt32 texBaseOff = fRcsFullRenderReq->texBaseOffset
                    ? fRcsFullRenderReq->texBaseOffset
                    : ((fRcsFullRenderReq->flags & IGGT_FULL_FLAG_TEX_EXTENDED)
                        ? IGGT_FULL_TEX_EXT_OFFSET : IGGT_FULL_TEX_OFFSET);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+texBaseOff+fRcsFullRenderReq->flushTexOffset,
                                         fRcsFullRenderReq->flushTexBytes);
            }
            const UInt32 nDr=fRcsFullRenderReq->drawCount;
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET,128u);
            if (nDr) {
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTHR_BLEND_BASE_OFFSET,nDr*64u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTHR_SCISSOR_BASE_OFFSET,nDr*32u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTHR_SAMPLER_BASE_OFFSET,nDr*32u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTHR_SFCLIP_BASE_OFFSET,nDr*64u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTHR_CCVP_BASE_OFFSET,nDr*32u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTFM_SAMPLER4_BASE,nDr*64u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTFM_CC_BASE,nDr*64u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_UNI_OFFSET,nDr*IG_GTFM_UNI_STRIDE);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_SURF_OFFSET,nDr*IG_GTFM_SURF_STRIDE);
            }
            if (gpuClear || rt1Clr) {
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTFM_CLR_BLEND_OFF,0x100u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_SURF_OFFSET+IG_GTFM_CLR_SURF_BASE,0x100u);
            }
            if (fRcsHighResPresentActive) {
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTFM_PRES_BLEND_OFF,0x100u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_SURF_OFFSET+IG_GTFM_PRES_SURF_BASE,0x100u);
            }
        } else {
            __asm__ volatile("sfence" ::: "memory");
        }
        if (!fQuietFastPath)
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_CODE_OFFSET,4096u);
        igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_BATCH_OFFSET,batchWords*4u);
        if (gpuClear || rt1Clr || fRcsHighResPresentActive)
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_UNI_OFFSET+IG_GTFM_IDENT_MVP_OFF,64u);
        return true;
    }
    if (fRcsHighResReq) {
        if (!fHighResReady || !fHighResCPU) return false;
        setProperty("GTRcsTriangleDrawWidth",fRcsHighResReq->width,32);
        setProperty("GTRcsTriangleDrawHeight",fRcsHighResReq->height,32);
        setProperty("GTRcsTriangleDrawClearColor",fRcsHighResReq->clearColor,32);
        IgGtRcsScanoutPresentSpec presentSpec={
            fRcsHighResPresentAddr,fRcsHighResPresentPitch,
            fRcsHighResPresentW,fRcsHighResPresentH,fRcsHighResPresentLinear
        };
        if (!igGtRcsHighResWriteSessionImage(
                reinterpret_cast<UInt32 *>(fCPU),PoolBytes,
                reinterpret_cast<UInt32 *>(fHighResCPU),IG_GTHR_EXTRA_BYTES,
                fRcsHighResReq,
                fRcsHighResPresentActive ? &presentSpec : nullptr,
                fRcsSequence,l3,fHighResTexUploaded))
            return false;
        igGtHighResFlushCpuRange(fHighResCPU,0x40000u);
        if ((fRcsHighResReq->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE)!=0u)
            igGtHighResFlushCpuRange(fHighResCPU+0x40000u,0x40000u);
        if ((fRcsHighResReq->flags & IGGT_RENDER_FLAG_TEX_ENABLE)!=0u &&
            (fRcsHighResReq->flags & IGGT_HIGHRES_FLAG_KEEP_TEXTURE)==0u)
            igGtHighResFlushCpuRange(fHighResCPU+0x80000u,fRcsHighResReq->texHeight*IG_GTHR_PITCH_BYTES);
        igGtHighResFlushCpuRange(fHighResCPU+(IG_GTHR_VERTEX_VA-IG_GTHR_BASE_BYTES),
                                 IG_GTHR_EXTRA_BYTES-(IG_GTHR_VERTEX_VA-IG_GTHR_BASE_BYTES));
        return true;
    }
    if (fRcsRenderPassReq) {
        setProperty("GTRcsTriangleDrawWidth",fRcsRenderPassReq->width,32);
        setProperty("GTRcsTriangleDrawHeight",fRcsRenderPassReq->height,32);
        setProperty("GTRcsTriangleDrawClearColor",fRcsRenderPassReq->clearColor,32);
        return igGtRcsRenderPassWriteImage(reinterpret_cast<UInt32 *>(fCPU),PoolBytes,
                                           fRcsRenderPassReq,fRcsSequence,l3);
    }
    if (fRcsTriangleDrawReq) {
        setProperty("GTRcsTriangleDrawWidth",fRcsTriangleDrawReq->width,32);
        setProperty("GTRcsTriangleDrawHeight",fRcsTriangleDrawReq->height,32);
        setProperty("GTRcsTriangleDrawClearColor",fRcsTriangleDrawReq->clearColor,32);
        return igGtRcsTriangleRgbWriteImage(reinterpret_cast<UInt32 *>(fCPU),PoolBytes,
                                            fRcsTriangleDrawReq,fRcsSequence,l3);
    }
    const auto mode=fRcsProofJobIndex ? IG_GTRT_DRAW : IG_GTRT_SETUP_ONLY;
    return igGtRcsTriangleWriteImage(reinterpret_cast<UInt32 *>(fCPU),PoolBytes,
                                     mode,fRcsSequence,l3);
}

bool IntelGtBringup::checkTriangleReadback(bool completed, const volatile UInt32 *fence) {
    const UInt32 entry=fence[IG_GTRT_ENTRY_MARKER/sizeof(UInt32)];
    const UInt32 state=fence[IG_GTRT_STATE_MARKER/sizeof(UInt32)];
    const UInt32 flush=fence[IG_GTRT_FLUSH_MARKER/sizeof(UInt32)];
    const bool markers=completed && entry==fRcsSequence && state==fRcsSequence;
    if (!fQuietFastPath || !fRcsRetired || !markers) {
        setProperty("GTRcsTriangleEntryCheckpoint",entry,32);
        setProperty("GTRcsTriangleStateCheckpoint",state,32);
        setProperty("GTRcsTriangleFlushCheckpoint",flush,32);
        setProperty("GTRcsTriangleMarkersPassed",markers);
    }
    if (!fRcsRetired || !markers) return false;

    if (fRcsFullComputeReq) {
        const bool ok=(flush==fRcsSequence);
        if (ok && fActiveFullArenaCPU) {
            if (!igGtUseLlcCoherent(this)) {
                igGtHighResFlushCpuRange(
                    fActiveFullArenaCPU+IGGT_FULL_DATA_OFFSET+fRcsFullComputeReq->outBufOffset,
                    fRcsFullComputeReq->outBufBytes);
                if ((fRcsFullComputeReq->flags & IGGT_FULL_COMPUTE_BIND_TEX)!=0u) {
                    const bool texTileY=(fRcsFullComputeReq->flags & IGGT_FULL_COMPUTE_TEX_TILEY)!=0u;
                    const UInt32 texBaseOff=(fRcsFullComputeReq->flags & IGGT_FULL_COMPUTE_TEX_EXTENDED)
                        ? IGGT_FULL_COMPUTE_TEX_EXT_OFFSET : IGGT_FULL_TEX_OFFSET;
                    if (fRcsFullComputeReq->texWidth!=0u && fRcsFullComputeReq->texHeight!=0u) {
                        const UInt32 texRows=texTileY ? ((fRcsFullComputeReq->texHeight+31u)&~31u) : fRcsFullComputeReq->texHeight;
                        igGtHighResFlushCpuRange(
                            fActiveFullArenaCPU+texBaseOff+fRcsFullComputeReq->texOffset,
                            fRcsFullComputeReq->texPitchBytes*texRows);
                    }
                    if (fRcsFullComputeReq->texInWidth!=0u && fRcsFullComputeReq->texInHeight!=0u) {
                        const UInt32 inRows=texTileY ? ((fRcsFullComputeReq->texInHeight+31u)&~31u) : fRcsFullComputeReq->texInHeight;
                        igGtHighResFlushCpuRange(
                            fActiveFullArenaCPU+texBaseOff+fRcsFullComputeReq->texInOffset,
                            fRcsFullComputeReq->texInPitchBytes*inRows);
                    }
                    if (fRcsFullComputeReq->texIn2Width!=0u && fRcsFullComputeReq->texIn2Height!=0u) {
                        const UInt32 in2Rows=texTileY ? ((fRcsFullComputeReq->texIn2Height+31u)&~31u) : fRcsFullComputeReq->texIn2Height;
                        igGtHighResFlushCpuRange(
                            fActiveFullArenaCPU+texBaseOff+fRcsFullComputeReq->texIn2Offset,
                            fRcsFullComputeReq->texIn2PitchBytes*in2Rows);
                    }
                }
            } else {
                __asm__ volatile("lfence" ::: "memory");
            }
        }
        if (!fQuietFastPath || !ok) setProperty("GTRcsTriangleReadbackPassed",ok);
        return ok;
    }

    if (fRcsFullRenderReq) {
        const bool ok=(flush==fRcsSequence);
        if (ok && fActiveFullArenaCPU) {
            if (!igGtUseLlcCoherent(this)) {
                if ((fRcsFullRenderReq->flags & IGGT_FULL_FLAG_READBACK_COLOR)!=0u) {
                    const UInt32 rtPitch=igGtRcsFullRtPitchBytes(fRcsFullRenderReq->width,fRcsFullRenderReq->colorFormat);
                    const UInt32 colorRowBytes=fRcsFullRenderReq->width*igGtFullColorFmtBpp(fRcsFullRenderReq->colorFormat);
                    igGtHighResFlushRect(
                        fActiveFullArenaCPU+IGGT_FULL_COLOR_OFFSET,
                        rtPitch,colorRowBytes,fRcsFullRenderReq->height);
                }
                if ((fRcsFullRenderReq->flags & IGGT_FULL_FLAG_RT1_ENABLE)!=0u &&
                    (fRcsFullRenderReq->flags & IGGT_FULL_FLAG_READBACK_RT1)!=0u) {
                    const UInt32 rt1Fmt=fRcsFullRenderReq->rt1Format ? fRcsFullRenderReq->rt1Format : IGGT_SURF_FMT_RG16_FLOAT;
                    const UInt32 rt1Pitch=igGtRcsFullRt1PitchBytes(fRcsFullRenderReq->width,rt1Fmt);
                    igGtHighResFlushRect(
                        fActiveFullArenaCPU+IGGT_FULL_DEPTH_OFFSET,
                        rt1Pitch,fRcsFullRenderReq->width*igGtFullColorFmtBpp(rt1Fmt),fRcsFullRenderReq->height);
                }
            } else {
                __asm__ volatile("lfence" ::: "memory");
            }
        }
        if (!fQuietFastPath || !ok) {
            setProperty("GTRcsTrianglePaddingMismatches",(UInt64)0u,32);
            setProperty("GTRcsTriangleReadbackPassed",ok);
        }
        return ok;
    }

    if (fRcsHighResReq) {
        if (fRcsHighResResp || fRcsHighResReq->width<IG_GTHR_MAX_DIM || fRcsHighResReq->height<IG_GTHR_MAX_DIM)
            igGtHighResFlushCpuRange(fHighResCPU,0x40000u);
        IGU32 padBad=0u;
        const volatile UInt32 *hiTarget=reinterpret_cast<const volatile UInt32 *>(fHighResCPU);
        const bool passed=igGtRcsHighResReadbackColor(
            hiTarget,IG_GTHR_EXTRA_BYTES/sizeof(UInt32),
            fRcsHighResReq->width,fRcsHighResReq->height,fRcsHighResResp,&padBad);
        setProperty("GTRcsTrianglePaddingMismatches",padBad,32);
        setProperty("GTRcsTriangleReadbackPassed",passed);
        if (!passed) fail("RCS high-res 3D: target row padding modified outside bounds");
        return passed;
    }

    const volatile UInt32 *target=reinterpret_cast<const volatile UInt32 *>(fCPU+Dest);
    if (fRcsRenderPassReq && fRcsRenderPassResp) {
        IGU32 padBad=0u;
        const bool passed=igGtRcsRenderPassReadback(
            target,IG_GTRT_TARGET_DWORDS,fRcsRenderPassReq->width,
            fRcsRenderPassReq->height,fRcsRenderPassResp,&padBad);
        UInt32 nonClear=0u;
        if (passed) {
            const UInt32 count=fRcsRenderPassReq->width*fRcsRenderPassReq->height;
            for (UInt32 i=0u; i<count; ++i)
                if (fRcsRenderPassResp->pixels[i]!=fRcsRenderPassReq->clearColor) ++nonClear;
        }
        setProperty("GTRcsTrianglePaddingMismatches",padBad,32);
        setProperty("GTRcsTriangleDrawNonClearPixels",nonClear,32);
        setProperty("GTRcsTriangleReadbackPassed",passed);
        if (!passed) fail("RCS 3D render pass: target row padding or tail modified outside bounds");
        return passed;
    }

    if (fRcsTriangleDrawReq && fRcsTriangleDrawResp) {
        IGU32 padBad=0u;
        const bool passed=igGtRcsTriangleRgbReadback(
            target,IG_GTRT_TARGET_DWORDS,fRcsTriangleDrawReq->width,
            fRcsTriangleDrawReq->height,fRcsTriangleDrawResp,&padBad);
        UInt32 nonClear=0u;
        if (passed) {
            const UInt32 count=fRcsTriangleDrawReq->width*fRcsTriangleDrawReq->height;
            for (UInt32 i=0u; i<count; ++i)
                if (fRcsTriangleDrawResp->pixels[i]!=fRcsTriangleDrawReq->clearColor) ++nonClear;
        }
        setProperty("GTRcsTrianglePaddingMismatches",padBad,32);
        setProperty("GTRcsTriangleDrawNonClearPixels",nonClear,32);
        setProperty("GTRcsTriangleReadbackPassed",passed);
        if (!passed) fail("RCS RGB triangle: target row padding or tail modified outside bounds");
        return passed;
    }

    UInt32 redPixels=0u, clearPixels=0u, otherPixels=0u, paddingMismatches=0u;
    for (UInt32 i=0u; i<IG_GTRT_TARGET_DWORDS; ++i) {
        const UInt32 row=i/IG_GTRT_ROW_DWORDS;
        const UInt32 col=i%IG_GTRT_ROW_DWORDS;
        const UInt32 word=target[i];
        if (row<IG_GTRT_HEIGHT && col<IG_GTRT_WIDTH) {
            if (word==IG_GTRT_DRAW_BGRA) ++redPixels;
            else if (word==IG_GTRT_CLEAR_BGRA) ++clearPixels;
            else ++otherPixels;
        } else if (word!=IG_GTRT_PADDING) {
            ++paddingMismatches;
        }
    }
    setProperty("GTRcsTriangleRedPixels",redPixels,32);
    setProperty("GTRcsTriangleClearPixels",clearPixels,32);
    setProperty("GTRcsTriangleOtherPixels",otherPixels,32);
    setProperty("GTRcsTrianglePaddingMismatches",paddingMismatches,32);

    IgGtRcsTriangleMismatch mismatch={};
    const bool passed=igGtRcsTriangleCheckTarget(
        target,IG_GTRT_TARGET_DWORDS,&mismatch,fRcsProofJobIndex!=0u);
    setProperty("GTRcsTriangleReadbackPassed",passed);
    if (!passed) {
        setProperty("GTRcsTriangleMismatchOffset",mismatch.byteOffset,32);
        setProperty("GTRcsTriangleMismatchExpected",mismatch.expected,32);
        setProperty("GTRcsTriangleMismatchActual",mismatch.actual,32);
        fail("RCS triangle: target or padding did not match the reference");
    }
    return passed;
}
