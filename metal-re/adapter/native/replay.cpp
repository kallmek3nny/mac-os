// SPDX-License-Identifier: MIT
// Linked ONLY into the standalone test executable. The replay owns one
// device/shared/queue triple, backed entirely by memory in that process.
#include <IOKit/IOKitLib.h>
#include <mach/mach.h>
#include <mach/mach_time.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <sys/mman.h>
#include <dispatch/dispatch.h>
#include "IntelGtBlitPlan.hpp"

using namespace IntelGtConnection;
extern bool transfer(const Transfer &op, const void *src, void *dst);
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
struct Allocation { void *storage; U64 bytes; };
Allocation resources[MaxResources];
Allocation commandPages[32];
unsigned created,destroyed;
unsigned createdPages;
U64 used;
// The test address space starts with a scratch page. Buffer VAs follow it.
constexpr U64 virtualBase=0x100000000ULL;
alignas(Page) unsigned char scratch[Page];

void stopAt(const char *reason) {
    fprintf(stderr,"Unsupported replay operation: %s\n",reason);
    // Some Intel fixed allocators use the return value unconditionally.
    // A new request needs a counterpart before continuing into the driver.
    _Exit(10);
}

kern_return_t allocateBuffer(const void *in, size_t bytes, void *out, size_t *size) {
    ResourceRequest args={};
    const bool accepted=parseResource(in,bytes,args);
    printf("buffer %u kind=%#x shape=%#x options=%#x external=%d length=%llu\n",created+1,
           args.kind,args.shape,args.options,!!args.external,args.length);
    if (!accepted || !out || !size || *size!=sizeof(ResourceReply)) stopAt("buffer request");
    const U64 length=(args.length+Page-1)&~U64(Page-1);
    if (created==MaxResources || length>PoolBytes-used) stopAt("buffer budget");
    auto &item=resources[created];
    item.bytes=length+Page;
    item.storage=mmap(nullptr,item.bytes,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0);
    if (item.storage==MAP_FAILED) stopAt("mmap");
    initResource(item.storage,++created);
    // This virtual range exists only in the test's address model. It is never
    // submitted to hardware. The CPU address is an actual mapping in this task.
    auto response=describeResource(reinterpret_cast<U64>(item.storage),virtualBase+Page+used,
                                   length,0x200000000ULL+created);
    used+=length;
    memcpy(out,&response,sizeof(response));
    return KERN_SUCCESS;
}

kern_return_t freeBuffer(U64 id) {
    if (!id || id>created || !resources[id-1].storage) return kIOReturnBadArgument;
    auto &item=resources[id-1];
    if (munmap(item.storage,item.bytes)) abort();
    item={};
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
        const MemoryInfo memory={virtualBase,PoolBytes};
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
    if (createdPages>=32 || !length || length>PoolBytes-used || !out || !size || *size!=sizeof(ShmemReply))
        stopAt("command storage");
    auto &item=commandPages[createdPages];
    item.bytes=(length+Page-1)&~U64(Page-1);
    item.storage=mmap(nullptr,item.bytes,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0);
    if (item.storage==MAP_FAILED) stopAt("command mapping");
    ShmemReply result{reinterpret_cast<U64>(item.storage),U32(item.bytes),++createdPages};
    used+=item.bytes;
    printf("command storage %u bytes=%u\n",result.id,result.bytes);
    memcpy(out,&result,sizeof(result));
    return KERN_SUCCESS;
}

kern_return_t scalars(mach_port_t port, uint32_t selector, const uint64_t *in, uint32_t count,
                      uint64_t *out, uint32_t *nout) {
    auto *slot=lookup(port);
    if (!slot) return IOConnectCallScalarMethod(port,selector,in,count,out,nout);
    if (!slot->open) return kIOReturnNotReady;
    if (slot->client.type==Shared && selector==8 && in && count==1 && (!nout || !*nout) &&
        in[0] && in[0]<=createdPages && commandPages[in[0]-1].storage) {
        auto &item=commandPages[in[0]-1];
        if (munmap(item.storage,item.bytes)) abort();
        item={};
        return KERN_SUCCESS;
    }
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
    if (request.count!=1 || !request.scheduled || !request.completed ||
        !request.commands || request.commands>createdPages || !request.segments ||
        request.segments>createdPages || request.commands==request.segments) return kIOReturnBadArgument;
    const auto &list=commandPages[request.segments-1];
    const auto &commands=commandPages[request.commands-1];
    BlitPlan plan={};
    auto sizeOf=[](U32 id)->U64 {
        return id && id<=created && resources[id-1].storage ? resources[id-1].bytes-Page : 0;
    };
    if (!planBlits(list.storage,list.bytes,commands.storage,commands.bytes,sizeOf,plan)) {
        fprintf(stderr,"Unsupported command stream\n");
        return kIOReturnUnsupported;
    }
    auto pointer=[](Range r) { return static_cast<unsigned char *>(resources[r.id-1].storage)+Page+r.offset; };
    const U64 start=mach_absolute_time();
    for (U32 i=0;i<plan.count;++i) {
        const auto &op=plan.ops[i];
        if (!transfer(op,op.src.id ? pointer(op.src) : nullptr,pointer(op.dst))) return kIOReturnIOError;
    }
    const U64 end=mach_absolute_time();
    auto callback=completion;
    auto context=refcon;
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0),^{
        for (U64 cookie : {request.scheduled,request.completed}) {
            void *args[]={reinterpret_cast<void *>(cookie),nullptr,reinterpret_cast<void *>(start),
                reinterpret_cast<void *>(start>>32),reinterpret_cast<void *>(end),reinterpret_cast<void *>(end>>32),nullptr};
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
    opened=closed=created=destroyed=optionalQueries=0;
    used=0;
    memset(scratch,0,sizeof(scratch));
    target=port;
}

bool finishReplay(bool requireQueue, bool intel) {
    if (optionalQueries) printf("Unsupported 24-byte device queries=%u\n",optionalQueries);
    if (intel) {
        // The vendor device retains its startup heaps. Only the OS may
        // reclaim outstanding mappings at process exit. Keep the model live.
        printf("Intel plug-in before process exit: open=%u released=%u buffers=%u released=%u bytes=%llu\n",
               opened,closed,created,destroyed,used);
        return opened==3 && slots[2].client.registered && slots[2].calls==(1u<<5) && created>=9;
    }
    target=0;
    bool valid=opened && opened==closed && (!*failure || triggered) && created==destroyed;
    if (created) printf("buffers=%u released=%u mapped data=%llu\n",created,destroyed,used);
    if (requireQueue) valid=valid && opened==3 && slots[0].calls==((1u<<9)|(1u<<7)|7u) &&
        slots[1].calls==((1u<<9)|(1u<<10)) && slots[2].calls==(1u<<5);
    for (auto &slot : slots) {
        if (slot.handle && mach_port_mod_refs(mach_task_self(),slot.handle,MACH_PORT_RIGHT_RECEIVE,-1)) valid=false;
    }
    printf("%s fault=%s opened=%u released=%u\n",valid ? "PASS" : "FAIL",*failure ? failure : "none",opened,closed);
    return valid;
}
