// SPDX-License-Identifier: MIT
#include "IntelGtBlitUserClient.hpp"
#include "IntelGtBringup.hpp"
#include "IntelGtBlitABI.h"
#include "IntelGtBlitTransport.hpp"
#include "IntelGtScanoutRect.hpp"

namespace {
class ClientCallLock {
public:
    explicit ClientCallLock(IOLock *lock) : fLock(lock) { IOLockLock(fLock); }
    ~ClientCallLock() { IOLockUnlock(fLock); }
    ClientCallLock(const ClientCallLock &) = delete;
    ClientCallLock &operator=(const ClientCallLock &) = delete;
private:
    IOLock *fLock;
};

IOReturn clientSurfaceResult(const IGGtClientSurfaceResult &result)
{
    switch (result.verdict) {
        case IG_GTCS_OK: return kIOReturnSuccess;
        case IG_GTCS_ERR_ARGUMENT: return kIOReturnBadArgument;
        case IG_GTCS_ERR_CLOSED: return kIOReturnNotReady;
        case IG_GTCS_ERR_NOT_OWNED: return kIOReturnNotPermitted;
        case IG_GTCS_ERR_NO_SLOT: return kIOReturnNoMemory;
        case IG_GTCS_ERR_OWNER: return (IOReturn)result.ownerStatus;
        case IG_GTCS_ERR_HANDLE: default: return kIOReturnIOError;
    }
}
}

OSDefineMetaClassAndStructors(IntelGtBlitUserClient, IOUserClient);
bool IntelGtBlitUserClient::initWithTask(task_t task, void *securityID,
                                      UInt32 type, OSDictionary *properties) {
    fOwner=nullptr;
    fCallLock=nullptr;
    fOwnsBackbuffer=false;
    const bool supportedType=igGtClientSurfacesInit(&fSurfaces,type);
    // Experimental privileged GPU backend is administrator-only. Kernel
    // validates the fixed ABI again; no entitlement grants arbitrary MMIO.
    if (!supportedType || clientHasPrivilege(task,kIOClientPrivilegeAdministrator)!=kIOReturnSuccess) return false;
    if (!IOUserClient::initWithTask(task,securityID,type,properties)) return false;
    fCallLock=IOLockAlloc();
    return fCallLock!=nullptr;
}
bool IntelGtBlitUserClient::start(IOService *provider) {
    if (!fCallLock) return false;
    if (!IOUserClient::start(provider)) return false;
    fOwner=OSDynamicCast(IntelGtBringup,provider);
    if (!fOwner) return false;
    fOwner->retain();
    return true;
}
void IntelGtBlitUserClient::free() {
    // IOKit holds a reference for each active call. Final free therefore has
    // no concurrent callers, including on partial init/start failure. Retry
    // only scoped entries whose earlier close-time release failed. Legacy
    // allocations intentionally outlive their connection.
    if (fCallLock) IOLockLock(fCallLock);
    const IOReturn backbuffer=closeOwnedBackbuffer();
    if (backbuffer!=kIOReturnSuccess)
        IOLog("IntelGtBlitUserClient: back buffer left to the owner's teardown: 0x%x\n",
              (unsigned int)backbuffer);
    const IOReturn result=closeSurfaces();
    if (result!=kIOReturnSuccess)
        IOLog("IntelGtBlitUserClient: could not release %u scoped surface handle(s): 0x%x\n",
              (unsigned int)igGtClientSurfacesCount(&fSurfaces),(unsigned int)result);
    if (fCallLock) {
        IOLockUnlock(fCallLock);
        IOLockFree(fCallLock);
        fCallLock=nullptr;
    }
    // The provider owns the backing and its quarantine/teardown policy even
    // when a final release was refused. Never free its GPU memory here.
    if (fOwner) { fOwner->release(); fOwner=nullptr; }
    IOUserClient::free();
}
IOReturn IntelGtBlitUserClient::clientClose() {
    if (fCallLock) IOLockLock(fCallLock);
    // A failed back-buffer release (faulted engine) is the owner's to finish
    // behind its stopped-engine proof; it does not fail the close.
    (void)closeOwnedBackbuffer();
    const IOReturn result=closeSurfaces();
    if (fCallLock) IOLockUnlock(fCallLock);
    // Termination/provider callbacks must run outside our lock.
    terminate();
    return result;
}
IOReturn IntelGtBlitUserClient::releaseOwnedSurface(UInt64 handle) {
    return clientSurfaceResult(igGtClientSurfacesFree(&fSurfaces,(IGSurfaceU64)handle,
        [this](IGSurfaceU64 owned) {
            return fOwner ? fOwner->freePersistentSurface((UInt64)owned) : kIOReturnNotReady;
        }));
}
IOReturn IntelGtBlitUserClient::closeSurfaces() {
    // Caller holds fCallLock (or is tearing down a failed initialization).
    // Legacy close only stops admission. For scoped cleanup, the owner acquires
    // fQueueLock itself and refuses unretired/faulted/unsafe state. Keep those
    // failed handles for the next close/final-free attempt.
    return clientSurfaceResult(igGtClientSurfacesClose(&fSurfaces,
        [this](IGSurfaceU64 handle) {
            return fOwner ? fOwner->freePersistentSurface((UInt64)handle) : kIOReturnNotReady;
        }));
}
IOReturn IntelGtBlitUserClient::externalMethod(UInt32 selector,
    IOExternalMethodArguments *args, IOExternalMethodDispatch *, OSObject *, void *) {
    if (!fCallLock) return kIOReturnNotReady;
    // Lock order: connection -> owner's queue -> owner's IRQ lock. The owner
    // never calls back into the connection while holding those locks. Keep
    // admission, ownership checks, owner calls and response staging atomic
    // against close; a call already admitted finishes before reclamation.
    ClientCallLock callLock(fCallLock);
    if (!fOwner || !igGtClientSurfacesIsOpen(&fSurfaces)) return kIOReturnNotReady;
    if (!args || args->scalarInputCount || args->scalarOutputCount ||
        args->asyncWakePort || args->asyncReferenceCount || args->structureVariableOutputData)
        return kIOReturnBadArgument;
    IGGtBlitMethodShape shape={};
    if (!igGtBlitMethodShape(selector,&shape)) return kIOReturnUnsupported;
    IOMemoryDescriptor *inputDescriptor=args->structureInputDescriptor;
    IOMemoryDescriptor *outputDescriptor=args->structureOutputDescriptor;
    const IGGtBlitTransportBuffers buffers={
        args->structureInput!=nullptr,args->structureOutput!=nullptr,
        inputDescriptor!=nullptr,outputDescriptor!=nullptr,
        args->structureInputSize,args->structureOutputSize,
        inputDescriptor ? inputDescriptor->getLength() : 0,
        outputDescriptor ? outputDescriptor->getLength() : 0,
        args->structureOutputDescriptorSize
    };
    if (!igGtBlitTransportPlan(selector,&buffers,&shape)) return kIOReturnBadArgument;

    // XNU lends these descriptors for one call. Stage their bytes into the
    // existing fixed ABI; the GPU never sees a userspace descriptor or address.
    // Apple requires prepare/complete for readBytes/writeBytes, with opposite
    // directions for request and response (see transport source provenance).
    void *inputStorage=nullptr;
    void *outputStorage=nullptr;
    bool inputPrepared=false;
    bool outputPrepared=false;
    UInt64 allocatedHandle=0;
    IOReturn result=kIOReturnSuccess;
    IOExternalMethodArguments local=*args;
    local.structureInputDescriptor=nullptr;
    local.structureOutputDescriptor=nullptr;
    local.structureOutputDescriptorSize=0;
    local.structureInputSize=shape.inputBytes;
    local.structureOutputSize=shape.outputBytes;
    do {
        if (inputDescriptor) {
            inputStorage=IOMalloc(shape.inputBytes);
            if (!inputStorage) { result=kIOReturnNoMemory; break; }
            if ((result=inputDescriptor->prepare(kIODirectionOut))!=kIOReturnSuccess) {
                break;
            }
            inputPrepared=true;
            if (inputDescriptor->readBytes(0,inputStorage,shape.inputBytes)!=shape.inputBytes) {
                result=kIOReturnIOError; break;
            }
            local.structureInput=inputStorage;
        }
        if (outputDescriptor) {
            outputStorage=IOMalloc(shape.outputBytes);
            if (!outputStorage) { result=kIOReturnNoMemory; break; }
            bzero(outputStorage,shape.outputBytes);
            if ((result=outputDescriptor->prepare(kIODirectionIn))!=kIOReturnSuccess) {
                break;
            }
            outputPrepared=true;
            local.structureOutput=outputStorage;
        }
        result=dispatchMethod(selector,&local);
        if (result==kIOReturnSuccess && selector==IGGT_SURFACE_ALLOC32_SELECTOR)
            allocatedHandle=static_cast<IgGtSurfaceAlloc32Response *>(local.structureOutput)->handle;
        if (result==kIOReturnSuccess && outputDescriptor &&
            outputDescriptor->writeBytes(0,outputStorage,shape.outputBytes)!=shape.outputBytes)
            result=kIOReturnIOError;
    } while (false);

    if (outputPrepared) {
        outputPrepared=false;
        const IOReturn completed=outputDescriptor->complete(kIODirectionIn);
        if (result==kIOReturnSuccess) result=completed;
    }
    if (inputPrepared) {
        inputPrepared=false;
        const IOReturn completed=inputDescriptor->complete(kIODirectionOut);
        if (result==kIOReturnSuccess) result=completed;
    }
    if (result!=kIOReturnSuccess && allocatedHandle) {
        // A failed descriptor copy/complete must not strand an unpublished
        // allocation. Scoped rollback failures stay tracked for close/free;
        // legacy failures remain owner-held with their global lifetime.
        // Preserve the original transport error rather than claiming success.
        const IOReturn released=releaseOwnedSurface(allocatedHandle);
        if (released!=kIOReturnSuccess)
            IOLog("IntelGtBlitUserClient: allocation remains owner-held after rollback error 0x%x\n",
                  (unsigned int)released);
        static_cast<IgGtSurfaceAlloc32Response *>(local.structureOutput)->handle=0;
    }
    if (outputStorage) IOFree(outputStorage,shape.outputBytes);
    if (inputStorage) IOFree(inputStorage,shape.inputBytes);
    if (result==kIOReturnSuccess) {
        if (outputDescriptor) args->structureOutputDescriptorSize=shape.outputBytes;
        else args->structureOutputSize=shape.outputBytes;
    }
    return result;
}

IOReturn IntelGtBlitUserClient::dispatchMethod(UInt32 selector, IOExternalMethodArguments *args) {
    if (!fOwner || !args || args->scalarInputCount || args->scalarOutputCount ||
        !args->structureInput || !args->structureOutput || args->asyncWakePort ||
        args->structureInputDescriptor || args->structureOutputDescriptor) return kIOReturnBadArgument;

    if (selector==IGGT_COPY32_SELECTOR) {
        if (args->structureInputSize!=sizeof(IgGtCopy32Request) ||
            args->structureOutputSize!=sizeof(IgGtCopy32Response)) return kIOReturnBadArgument;
        const auto *req=static_cast<const IgGtCopy32Request *>(args->structureInput);
        auto *response=static_cast<IgGtCopy32Response *>(args->structureOutput);
        if (!req->width || !req->height || !req->pitch || req->bytes>IGGT_COPY32_MAX_BYTES)
            return kIOReturnBadArgument;
        UInt64 row=(UInt64)req->width*4;
        UInt64 used=(UInt64)(req->height-1)*req->pitch+row;
        if (row>req->pitch || used>req->bytes || used>IGGT_COPY32_MAX_BYTES)
            return kIOReturnBadArgument;
        bzero(response,sizeof(*response));
        return fOwner->copySurface32(req->pixels,response->pixels,req->width,req->height,
                                    req->pitch,req->bytes,IGGT_COPY32_MAX_BYTES);
    }

    if (selector==IGGT_FILL32_SELECTOR) {
        if (args->structureInputSize!=sizeof(IgGtFill32Request) ||
            args->structureOutputSize!=sizeof(IgGtFill32Response)) return kIOReturnBadArgument;
        const auto *req=static_cast<const IgGtFill32Request *>(args->structureInput);
        auto *response=static_cast<IgGtFill32Response *>(args->structureOutput);
        if (!req->width || !req->height || !req->pitch || req->bytes>IGGT_FILL32_MAX_BYTES)
            return kIOReturnBadArgument;
        UInt64 row=(UInt64)req->width*4;
        UInt64 used=(UInt64)(req->height-1)*req->pitch+row;
        if (row>req->pitch || used>req->bytes || used>IGGT_FILL32_MAX_BYTES)
            return kIOReturnBadArgument;
        bzero(response,sizeof(*response));
        return fOwner->fillSurface32(response->pixels,req->width,req->height,
                                    req->pitch,IGGT_FILL32_MAX_BYTES,req->color);
    }

    if (selector==IGGT_SURFACE_ALLOC32_SELECTOR) {
        if (args->structureInputSize!=sizeof(IgGtSurfaceAlloc32Request) ||
            args->structureOutputSize!=sizeof(IgGtSurfaceAlloc32Response)) return kIOReturnBadArgument;
        const auto *req=static_cast<const IgGtSurfaceAlloc32Request *>(args->structureInput);
        auto *response=static_cast<IgGtSurfaceAlloc32Response *>(args->structureOutput);
        if (req->reserved) return kIOReturnBadArgument;
        bzero(response,sizeof(*response));
        IGSurfaceU64 handle=0;
        const IOReturn result=clientSurfaceResult(igGtClientSurfacesAllocate(
            &fSurfaces,&handle,[this,req](IGSurfaceU64 *out) {
                UInt64 allocated=0;
                const IOReturn allocatedResult=fOwner->allocatePersistentSurface32(
                    req->width,req->height,req->pitch,&allocated);
                if (allocatedResult==kIOReturnSuccess) *out=(IGSurfaceU64)allocated;
                return allocatedResult;
            }));
        if (result==kIOReturnSuccess) response->handle=handle;
        return result;
    }

    if (selector==IGGT_SURFACE_FREE_SELECTOR) {
        if (args->structureInputSize!=sizeof(IgGtSurfaceFreeRequest) ||
            args->structureOutputSize!=sizeof(IgGtSurfaceFreeResponse)) return kIOReturnBadArgument;
        const auto *req=static_cast<const IgGtSurfaceFreeRequest *>(args->structureInput);
        auto *response=static_cast<IgGtSurfaceFreeResponse *>(args->structureOutput);
        bzero(response,sizeof(*response));
        const IOReturn result=releaseOwnedSurface(req->handle);
        if (result==kIOReturnSuccess) response->released=1u;
        return result;
    }

    if (selector==IGGT_SURFACE_FILL32_SELECTOR) {
        if (args->structureInputSize!=sizeof(IgGtSurfaceFill32Request) ||
            args->structureOutputSize!=sizeof(IgGtSurfaceFill32Response)) return kIOReturnBadArgument;
        const auto *req=static_cast<const IgGtSurfaceFill32Request *>(args->structureInput);
        auto *response=static_cast<IgGtSurfaceFill32Response *>(args->structureOutput);
        if (req->reserved) return kIOReturnBadArgument;
        bzero(response,sizeof(*response));
        const IOReturn result=clientSurfaceResult(igGtClientSurfacesFill(
            &fSurfaces,req->handle,[this,req]() {
                return fOwner->fillPersistentSurface32(req->handle,req->color);
            }));
        if (result==kIOReturnSuccess) response->completed=1u;
        return result;
    }

    if (selector==IGGT_SURFACE_COPY32_SELECTOR) {
        if (args->structureInputSize!=sizeof(IgGtSurfaceCopy32Request) ||
            args->structureOutputSize!=sizeof(IgGtSurfaceCopy32Response)) return kIOReturnBadArgument;
        const auto *req=static_cast<const IgGtSurfaceCopy32Request *>(args->structureInput);
        auto *response=static_cast<IgGtSurfaceCopy32Response *>(args->structureOutput);
        bzero(response,sizeof(*response));
        const IOReturn result=clientSurfaceResult(igGtClientSurfacesCopy(
            &fSurfaces,req->sourceHandle,req->destinationHandle,[this,req]() {
                return fOwner->copyPersistentSurface32(req->sourceHandle,req->destinationHandle);
            }));
        if (result==kIOReturnSuccess) response->completed=1u;
        return result;
    }

    if (selector==IGGT_SCANOUT_FILL32_SELECTOR) {
        // GT-1k (t-619d61): fill one rectangle of the inherited pipe A plane 1
        // scanout. Refused unless iggt-bringup=4 mapped an IG_PRESENT_OK sample
        // (scanoutPlaneSize32) and the rectangle lies inside it; never clipped.
        if (args->structureInputSize!=sizeof(IgGtScanoutFill32Request) ||
            args->structureOutputSize!=sizeof(IgGtScanoutFill32Response)) return kIOReturnBadArgument;
        const auto *req=static_cast<const IgGtScanoutFill32Request *>(args->structureInput);
        auto *response=static_cast<IgGtScanoutFill32Response *>(args->structureOutput);
        if (req->reserved) return kIOReturnBadArgument;
        bzero(response,sizeof(*response));
        UInt32 planeWidth=0u, planeHeight=0u;
        const IOReturn ready=fOwner->scanoutPlaneSize32(&planeWidth,&planeHeight);
        if (ready!=kIOReturnSuccess) return ready;
        if (!igScanoutRectInside(igScanoutRectVerdict(planeWidth,planeHeight,
                                                      req->x,req->y,req->width,req->height)))
            return kIOReturnBadArgument;
        const IOReturn result=fOwner->fillScanoutRect32(req->x,req->y,req->width,req->height,
                                                        req->color);
        if (result==kIOReturnSuccess) response->completed=1u;
        return result;
    }

    if (selector==IGGT_SCANOUT_COPY32_SELECTOR) {
        if (args->structureInputSize!=sizeof(IgGtScanoutCopy32Request) ||
            args->structureOutputSize!=sizeof(IgGtScanoutCopy32Response)) return kIOReturnBadArgument;
        const auto *req=static_cast<const IgGtScanoutCopy32Request *>(args->structureInput);
        auto *response=static_cast<IgGtScanoutCopy32Response *>(args->structureOutput);
        if (req->reserved || req->bytes>IGGT_COPY32_MAX_BYTES) return kIOReturnBadArgument;
        bzero(response,sizeof(*response));
        const IOReturn result=fOwner->copyScanoutRect32(req->pixels,req->bytes,
            req->x,req->y,req->width,req->height,req->pitch);
        if (result==kIOReturnSuccess) response->completed=1u;
        return result;
    }

    if (selector==IGGT_SCANOUT_SCROLL32_SELECTOR) {
        // One GPU batch moving a rectangle of the inherited scanout. The owner
        // judges both rectangles against the mapped plane and never clips.
        if (args->structureInputSize!=sizeof(IgGtScanoutScroll32Request) ||
            args->structureOutputSize!=sizeof(IgGtScanoutScroll32Response)) return kIOReturnBadArgument;
        const auto *req=static_cast<const IgGtScanoutScroll32Request *>(args->structureInput);
        auto *response=static_cast<IgGtScanoutScroll32Response *>(args->structureOutput);
        if (req->reserved0 || req->reserved1) return kIOReturnBadArgument;
        bzero(response,sizeof(*response));
        bool overlapped=false;
        const IOReturn result=fOwner->scrollScanoutRect32(req->srcX,req->srcY,req->dstX,req->dstY,
                                                          req->width,req->height,&overlapped);
        if (result==kIOReturnSuccess) {
            response->completed=1u;
            response->overlapped=overlapped ? 1u : 0u;
        }
        return result;
    }

    if (selector==IGGT_BACKBUFFER_OPEN_SELECTOR) {
        if (args->structureInputSize!=sizeof(IgGtBackbufferOpenRequest) ||
            args->structureOutputSize!=sizeof(IgGtBackbufferOpenResponse)) return kIOReturnBadArgument;
        const auto *req=static_cast<const IgGtBackbufferOpenRequest *>(args->structureInput);
        auto *response=static_cast<IgGtBackbufferOpenResponse *>(args->structureOutput);
        if (req->reserved0 || req->reserved1) return kIOReturnBadArgument;
        bzero(response,sizeof(*response));
        if (fOwnsBackbuffer) return kIOReturnExclusiveAccess;
        UInt32 width=0u, height=0u, pitch=0u, bytes=0u;
        const IOReturn result=fOwner->openBackbuffer32(&width,&height,&pitch,&bytes);
        if (result==kIOReturnSuccess) {
            fOwnsBackbuffer=true;
            response->width=width;
            response->height=height;
            response->pitch=pitch;
            response->bytes=bytes;
        }
        return result;
    }

    if (selector==IGGT_BACKBUFFER_FLUSH32_SELECTOR) {
        if (args->structureInputSize!=sizeof(IgGtBackbufferFlush32Request) ||
            args->structureOutputSize!=sizeof(IgGtBackbufferFlush32Response)) return kIOReturnBadArgument;
        const auto *req=static_cast<const IgGtBackbufferFlush32Request *>(args->structureInput);
        auto *response=static_cast<IgGtBackbufferFlush32Response *>(args->structureOutput);
        if (req->reserved0 || req->reserved1) return kIOReturnBadArgument;
        bzero(response,sizeof(*response));
        // Only the connection that opened the buffer may flush it.
        if (!fOwnsBackbuffer) return kIOReturnNotPermitted;
        const IOReturn result=fOwner->flushBackbufferRect32(req->x,req->y,req->width,req->height);
        if (result==kIOReturnSuccess) response->completed=1u;
        return result;
    }

    if (selector==IGGT_BACKBUFFER_CLOSE_SELECTOR) {
        if (args->structureInputSize!=sizeof(IgGtBackbufferCloseRequest) ||
            args->structureOutputSize!=sizeof(IgGtBackbufferCloseResponse)) return kIOReturnBadArgument;
        const auto *req=static_cast<const IgGtBackbufferCloseRequest *>(args->structureInput);
        auto *response=static_cast<IgGtBackbufferCloseResponse *>(args->structureOutput);
        if (req->reserved0 || req->reserved1) return kIOReturnBadArgument;
        bzero(response,sizeof(*response));
        if (!fOwnsBackbuffer) return kIOReturnNotPermitted;
        const IOReturn result=closeOwnedBackbuffer();
        if (result==kIOReturnSuccess) response->released=1u;
        return result;
    }

    return kIOReturnUnsupported;
}

// Caller holds fCallLock (or is tearing down a failed initialization). The
// connection stops owning the buffer whatever the owner answers: a refusal
// means the owner kept it installed for its own stopped-engine teardown, and a
// second close from here could never succeed where the first did not.
IOReturn IntelGtBlitUserClient::closeOwnedBackbuffer() {
    if (!fOwnsBackbuffer) return kIOReturnSuccess;
    fOwnsBackbuffer=false;
    return fOwner ? fOwner->closeBackbuffer() : kIOReturnNotReady;
}

// IOConnectMapMemory64(IGGT_BACKBUFFER_MEMORY_TYPE). IOUserClient maps the
// returned descriptor into the calling task and consumes the reference. The
// cache mode of that mapping is the caller's choice (XNU keeps the user's
// option bits); correctness does not depend on it because the owner CLFLUSHes
// every rectangle before the GPU reads it.
IOReturn IntelGtBlitUserClient::clientMemoryForType(UInt32 type, IOOptionBits *options,
                                                    IOMemoryDescriptor **memory) {
    if (!options || !memory) return kIOReturnBadArgument;
    *memory=nullptr;
    *options=0;
    if (!fCallLock) return kIOReturnNotReady;
    ClientCallLock callLock(fCallLock);
    if (!fOwner || !igGtClientSurfacesIsOpen(&fSurfaces)) return kIOReturnNotReady;
    if (type!=IGGT_BACKBUFFER_MEMORY_TYPE) return kIOReturnUnsupported;
    if (!fOwnsBackbuffer) return kIOReturnNotPermitted;
    IOMemoryDescriptor *descriptor=fOwner->copyBackbufferMemory();
    if (!descriptor) return kIOReturnNotReady;
    *memory=descriptor;
    return kIOReturnSuccess;
}
