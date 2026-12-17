// SPDX-License-Identifier: MIT
// Linked ONLY into the standalone test executable. The replay owns one
// device/shared/queue triple, backed entirely by memory in that process
// plus live IOSurfaces when the plug-in wraps an external IOSurfaceID.
#include <IOKit/IOKitLib.h>
#include <IOSurface/IOSurface.h>
#include <mach/mach.h>
#include <mach/mach_time.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <sys/mman.h>
#include <dispatch/dispatch.h>
#include "IntelGtComputePlan.hpp"
#include "IntelGtRenderPlan.hpp"

using namespace IntelGtConnection;
extern bool transfer(const Transfer &op, const void *src, void *dst);
extern bool executeCompute(const ComputePlan &plan, unsigned char *const *bindingPtrs);
extern bool executeRender(const RenderPlan &plan, unsigned char *targetPixels,
                          const unsigned char *const *vsBufPtrs, const unsigned char *const *psTexPtrs);
namespace {
struct Slot {
    Client client;
    mach_port_t handle;
    bool open;
    unsigned calls;
};
Slot slots[3];
io_service_t target;
const char *failure;
bool triggered;
unsigned opened,closed;
unsigned optionalQueries;
IOAsyncCallback completion;
void *refcon;
struct Mapping {
    Region region;
    IOSurfaceRef surface=nullptr;
    void close() {
        if (surface) {
            IOSurfaceUnlock(surface,0,nullptr);
            CFRelease(surface);
            surface=nullptr;
        }
        if (region.cpu && munmap(region.cpu,region.bytes)) abort();
        region={};
    }
    bool readExternalRows(U64, U32, unsigned char *, U32, U32, U32) const { return false; }
    bool writeExternalRows(U64, U32, const unsigned char *, U32, U32, U32) const { return false; }
    bool readExternalDownsampled(U64, U32, U32, U32, U32, U32, unsigned char *, U32, U32, U32, unsigned char *) const { return false; }
};
bool openMapping(Mapping &map, U32 length) {
    void *p=mmap(nullptr,length,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0);
    if (p==MAP_FAILED) return false;
    map.region={static_cast<unsigned char *>(p),reinterpret_cast<U64>(p),length};
    return true;
}
bool openIOSurface(Mapping &map, const SurfaceRequest &req, unsigned char *&dataPtr, U64 &dataUser, U32 &actualBytes) {
    IOSurfaceRef surf=IOSurfaceLookup(req.surfaceID);
    if (!surf) return false;
    const size_t w=IOSurfaceGetWidth(surf), h=IOSurfaceGetHeight(surf);
    const size_t pitch=IOSurfaceGetBytesPerRow(surf), bpp=IOSurfaceGetBytesPerElement(surf);
    const size_t alloc=IOSurfaceGetAllocSize(surf);
    if (w!=req.width || h!=req.height || pitch!=req.pitch || bpp!=req.bpp ||
        alloc<req.allocBytes || alloc>PoolBytes) {
        CFRelease(surf);
        return false;
    }
    if (IOSurfaceLock(surf,0,nullptr)!=kIOReturnSuccess) {
        CFRelease(surf);
        return false;
    }
    auto *base=static_cast<unsigned char *>(IOSurfaceGetBaseAddress(surf));
    if (!base || !openMapping(map,Page)) {
        IOSurfaceUnlock(surf,0,nullptr);
        CFRelease(surf);
        return false;
    }
    map.surface=surf;
    dataPtr=base;
    dataUser=reinterpret_cast<U64>(base);
    actualBytes=U32(alloc);
    return true;
}
bool openUserPtr(Mapping &map, const UserPtrRequest &req, unsigned char *&dataPtr) {
    if (!req.userAddress || !req.allocBytes || !openMapping(map,Page)) return false;
    dataPtr=reinterpret_cast<unsigned char *>(req.userAddress);
    return true;
}
Storage<Mapping> pool;
Work work;
ComputePlan computePlan;
RenderPlan renderPlan;
unsigned destroyed;

void stopAt(const char *reason) {
    fprintf(stderr,"Unsupported replay operation: %s\n",reason);
    // Some Intel fixed allocators use the return value unconditionally.
    // A new request needs a counterpart before continuing into the driver.
    _Exit(10);
}

kern_return_t allocateBuffer(const void *in, size_t bytes, void *out, size_t *size) {
    if (!size) stopAt("buffer request");
    const U64 trace=0x200000001ULL+pool.bufferCount;
    if (in && bytes==IntelRequestBytes) {
        const U32 kind=readReqWord(in,0);
        if (kind==IOSurfaceKind) {
            if (pool.allocateSurface(in,bytes,out,*size,trace,openIOSurface)!=Result::Success)
                stopAt("iosurface request");
            return KERN_SUCCESS;
        }
        if (kind==UserPtrBufferKind || kind==UserPtrKind) {
            if (pool.allocateUserPtr(in,bytes,out,*size,trace,openUserPtr)!=Result::Success)
                stopAt("userptr request");
            return KERN_SUCCESS;
        }
    }
    if (pool.allocate(in,bytes,out,*size,trace,openMapping)!=Result::Success)
        stopAt("buffer request");
    return KERN_SUCCESS;
}

kern_return_t freeBuffer(U64 id) {
    if (pool.remove(false,id)!=Result::Success) return kIOReturnBadArgument;
    ++destroyed;
    return KERN_SUCCESS;
}

Slot *lookup(mach_port_t handle) {
    if (target && handle) for (auto &slot : slots) if (slot.handle==handle) return &slot;
    return nullptr;
}

bool fail(const char *stage) {
    if (strcmp(failure,stage)) return false;
    triggered=true;
    return true;
}

kern_return_t openClient(io_service_t service, task_port_t task, uint32_t type, io_connect_t *out) {
    if (!target || service!=target) return IOServiceOpen(service,task,type,out);
    if (!out || task!=mach_task_self()) return kIOReturnBadArgument;
    *out=IO_OBJECT_NULL;
    printf("open %u\n",type);
    for (auto &slot : slots) {
        auto &client=slot.client;
        if (client.type!=type || slot.handle) continue;
        if (mach_port_allocate(task,MACH_PORT_RIGHT_RECEIVE,&slot.handle)) return kIOReturnNoResources;
        if (client.bytes) {
            void *pages=mmap(nullptr,client.bytes,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0);
            if (pages==MAP_FAILED || !initialize(type,pages,client.bytes)) abort();
            client.userBase=reinterpret_cast<U64>(pages);
            if (mprotect(pages,Page,PROT_READ)) abort();
        }
        *out=slot.handle;
        slot.open=true;
        ++opened;
        return KERN_SUCCESS;
    }
    return kIOReturnUnsupported;
}

kern_return_t releaseClient(io_connect_t handle) {
    auto *slot=lookup(handle);
    if (!slot) return IOConnectRelease(handle);
    if (!slot->open) abort();
    printf("release %u\n",slot->client.type);
    slot->open=false;
    ++closed;
    if (slot->client.bytes && munmap(reinterpret_cast<void *>(slot->client.userBase),slot->client.bytes)) abort();
    return KERN_SUCCESS;
}

kern_return_t structures(mach_port_t port, uint32_t selector, const void *in, size_t bytes,
                         void *out, size_t *size) {
    auto *slot=lookup(port);
    if (!slot) return IOConnectCallStructMethod(port,selector,in,bytes,out,size);
    if (!slot->open) return kIOReturnNotReady;
    auto &client=slot->client;
    if (client.type==Device && selector==12 && bytes==24 && size && *size==24) {
        ++optionalQueries;
        return kIOReturnUnsupported;
    }
    printf("type %u selector %#x in=%zu out=%zu\n",client.type,selector,bytes,size ? *size : 0);
    if (client.type==Shared && !selector) return allocateBuffer(in,bytes,out,size);
    if (client.type==Shared && selector==0x101 && !bytes && size && *size==sizeof(MemoryInfo)) {
        const MemoryInfo memory={ScratchVA,PoolBytes};
        memcpy(out,&memory,sizeof(memory));
        return KERN_SUCCESS;
    }
    if ((client.type==Device && ((selector==2 && fail("events")) || (selector==0 && fail("config")))) ||
        (client.type==Shared && selector==10 && fail("ring"))) return kIOReturnNoMemory;
    auto result=call(client,selector,in,bytes,out,size ? *size : 0);
    if (result!=Result::Success) return kIOReturnUnsupported;
    if (selector<32) slot->calls|=1u<<selector;
    return KERN_SUCCESS;
}

kern_return_t storage(U64 length, void *out, size_t *size) {
    if (!size || pool.createList(length,out,*size,openMapping)!=Result::Success) stopAt("command storage");
    return KERN_SUCCESS;
}

kern_return_t scalars(mach_port_t port, uint32_t selector, const uint64_t *in, uint32_t count,
                      uint64_t *out, uint32_t *nout) {
    auto *slot=lookup(port);
    if (!slot) return IOConnectCallScalarMethod(port,selector,in,count,out,nout);
    if (!slot->open) return kIOReturnNotReady;
    if (slot->client.type==Shared && selector==4 && in && count==2 && out && nout && *nout==1) {
        U64 prev=2;
        if (pool.setPurgeable(in[0],in[1],prev)!=Result::Success) return kIOReturnBadArgument;
        out[0]=prev;
        return KERN_SUCCESS;
    }
    if (slot->client.type==Shared && selector==8 && in && count==1 && (!nout || !*nout))
        return pool.remove(true,in[0])==Result::Success ? KERN_SUCCESS : kIOReturnBadArgument;
    printf("unsupported scalar type %u selector %#x count=%u\n",slot->client.type,selector,count);
    return kIOReturnUnsupported;
}

// Under this executable's single-queue contract, all operations are validated
// before any writes. Return the framework's own two cookies via its registered
// callback, using the seven-word IOAccelFenceMachine completion layout.
kern_return_t submit(const void *data, size_t bytes) {
    if (!data || bytes!=sizeof(Submission) || !completion || !refcon) return kIOReturnBadArgument;
    Submission request;
    memcpy(&request,data,sizeof(request));
    bool ran=false;
    const U64 start=mach_absolute_time();
    if (work.prepare(request,pool)) {
        if (!work.run(pool,transfer)) return kIOReturnIOError;
        ran=true;
    } else if (planCompute(request,pool,computePlan)) {
        unsigned char *ptrs[ComputePlan::MaxBindings]={};
        for (U32 k=0;k<computePlan.bindingCount;++k) {
            const auto &b=computePlan.bindings[k];
            if (b.isDriverUniform) {
                U32 dlen=0;
                ptrs[k]=const_cast<unsigned char *>(pool.driverBytesOf(b.resID,dlen));
            } else {
                ptrs[k]=pool.bytesOf(b.resID);
            }
            if (!ptrs[k]) return kIOReturnIOError;
        }
        if (!executeCompute(computePlan,ptrs)) return kIOReturnIOError;
        ran=true;
    } else if (planRender(request,pool,renderPlan)) {
        unsigned char *targetPx=pool.bytesOf(renderPlan.targetID);
        const unsigned char *vsPtrs[RenderPlan::MaxDraws]={};
        const unsigned char *texPtrs[RenderPlan::MaxDraws]={};
        for (U32 d=0;d<renderPlan.drawCount;++d) {
            if (renderPlan.draws[d].vsBufID) {
                const auto *p=pool.bytesOf(renderPlan.draws[d].vsBufID);
                if (!p) return kIOReturnIOError;
                vsPtrs[d]=p+renderPlan.draws[d].vsBufOffset;
            }
            if (renderPlan.draws[d].psTexID) {
                const auto *p=pool.bytesOf(renderPlan.draws[d].psTexID);
                if (!p) return kIOReturnIOError;
                texPtrs[d]=p+renderPlan.draws[d].psTexOffset;
            }
        }
        if (!targetPx || !executeRender(renderPlan,targetPx,vsPtrs,texPtrs)) return kIOReturnIOError;
        ran=true;
    }
    if (!ran) {
        fprintf(stderr,"Unsupported command stream flags=%#x count=%u commands=%u segments=%u\n",
                request.flags,request.count,request.commands,request.segments);
        return kIOReturnUnsupported;
    }
    const U64 end=mach_absolute_time();
    auto callback=completion;
    auto context=refcon;
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0),^{
        for (U64 cookie : {request.scheduled,request.completed}) {
            const Notification message(cookie,start,end);
            void *args[7];
            for (int i=0;i<7;++i) args[i]=reinterpret_cast<void *>(message.words[i]);
            callback(context,KERN_SUCCESS,args,7);
        }
    });
    return KERN_SUCCESS;
}

kern_return_t generic(mach_port_t port, uint32_t selector, const uint64_t *in, uint32_t count,
                      const void *data, size_t bytes, uint64_t *out, uint32_t *nout, void *reply, size_t *size) {
    auto *slot=lookup(port);
    if (!slot) return IOConnectCallMethod(port,selector,in,count,data,bytes,out,nout,reply,size);
    if (!slot->open) return kIOReturnNotReady;
    if (slot->client.type==Shared && selector==4 && in && count==2 && !bytes && out && nout && *nout==1) {
        U64 prev=2;
        if (pool.setPurgeable(in[0],in[1],prev)!=Result::Success) return kIOReturnBadArgument;
        out[0]=prev;
        return KERN_SUCCESS;
    }
    if (slot->client.type==Shared && selector==7 && in && count==1 && !bytes && (!nout || !*nout))
        return storage(in[0],reply,size);
    if (slot->client.type==Queue && selector==1 && slot->client.registered && !count &&
        (!nout || !*nout) && (!size || !*size)) return submit(data,bytes);
    if (slot->client.type==Shared && selector==1 && in && count==1 && !bytes &&
        (!nout || !*nout) && (!size || !*size)) return freeBuffer(in[0]);
    if (!count && (!nout || !*nout)) return structures(port,selector,data,bytes,reply,size);
    printf("unsupported type %u selector %#x scalar=%u/%u struct=%zu/%zu\n",slot->client.type,selector,
           count,nout ? *nout : 0,bytes,size ? *size : 0);
    return kIOReturnUnsupported;
}

kern_return_t linkClient(io_connect_t queue, io_connect_t shared) {
    auto *q=lookup(queue), *s=lookup(shared);
    if (!q && !s) return IOConnectAddClient(queue,shared);
    if (!q || !s || !q->open || !s->open || fail("link") || !connect(q->client,s->client))
        return kIOReturnBadArgument;
    puts("linked queue to shared client");
    return KERN_SUCCESS;
}

kern_return_t notify(mach_port_t port, uint32_t selector, mach_port_t wake, uint64_t *refs, uint32_t nrefs,
                     const uint64_t *in, uint32_t count, uint64_t *out, uint32_t *nout) {
    auto *slot=lookup(port);
    if (!slot) return IOConnectCallAsyncScalarMethod(port,selector,wake,refs,nrefs,in,count,out,nout);
    if (!slot->open || !wake || !refs || count || (nout && *nout) || fail("notify") ||
        !registerCompletion(slot->client,selector,nrefs)) return kIOReturnBadArgument;
    completion=reinterpret_cast<IOAsyncCallback>(refs[1]);
    refcon=reinterpret_cast<void *>(refs[2]);
    puts("registered queue completion");
    return KERN_SUCCESS;
}

// The test supplies the IOKit boundary to IOAccelerator.framework. Calls to
// other services retain their normal implementation, including registry reads.
#define REPLAY_STUB(replacement,original) \
    static_assert(__is_same(decltype(&replacement),decltype(&original)),"IOKit signature"); \
    __attribute__((used,section("__DATA,__interpose"))) \
    static const struct { decltype(&replacement) test; decltype(&original) api; } \
        stub_##original={&replacement,&original}
REPLAY_STUB(openClient,IOServiceOpen);
REPLAY_STUB(releaseClient,IOConnectRelease);
REPLAY_STUB(structures,IOConnectCallStructMethod);
REPLAY_STUB(generic,IOConnectCallMethod);
REPLAY_STUB(scalars,IOConnectCallScalarMethod);
REPLAY_STUB(linkClient,IOConnectAddClient);
REPLAY_STUB(notify,IOConnectCallAsyncScalarMethod);
} // namespace

void startReplay(io_service_t port, const char *fault) {
    unsigned i=0;
    for (auto type : {Device,Shared,Queue}) {
        slots[i]={{type,0x100000000ULL+type,0,mappingBytes(type),0,false},0,false,0};
        ++i;
    }
    failure=fault;
    triggered=false;
    completion=nullptr;
    refcon=nullptr;
    opened=closed=destroyed=optionalQueries=0;
    pool.reset();
    target=port;
}

bool finishReplay(bool requireQueue, bool intel) {
    if (optionalQueries) printf("Unsupported 24-byte device queries=%u\n",optionalQueries);
    if (intel) {
        // The vendor device retains its startup heaps. Only the OS may
        // reclaim outstanding mappings at process exit. Keep the model live.
        printf("Intel plug-in before process exit: open=%u released=%u buffers=%u released=%u live bytes=%u\n",
               opened,closed,pool.bufferCount,destroyed,pool.used);
        return opened==3 && slots[2].client.registered && slots[2].calls==(1u<<5) && pool.bufferCount>=7;
    }
    target=0;
    bool valid=opened && opened==closed && (!*failure || triggered) && pool.bufferCount==destroyed && !pool.used;
    if (requireQueue) valid=valid && opened==3 && slots[0].calls==((1u<<9)|(1u<<7)|7u) &&
        slots[1].calls==((1u<<9)|(1u<<10)) && slots[2].calls==(1u<<5);
    for (auto &slot : slots) {
        if (slot.handle && mach_port_mod_refs(mach_task_self(),slot.handle,MACH_PORT_RIGHT_RECEIVE,-1)) valid=false;
    }
    printf("%s fault=%s opened=%u released=%u\n",valid ? "PASS" : "FAIL",*failure ? failure : "none",opened,closed);
    return valid;
}
