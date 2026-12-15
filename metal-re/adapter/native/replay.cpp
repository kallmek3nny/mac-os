// SPDX-License-Identifier: MIT
// Linked ONLY into the standalone test executable. The replay owns one
// device/shared/queue triple, backed entirely by memory in that process.
#include <IOKit/IOKitLib.h>
#include <mach/mach.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <sys/mman.h>
#include "IntelGtConnection.hpp"

using namespace IntelGtConnection;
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
    printf("type %u selector %#x in=%zu out=%zu\n",client.type,selector,bytes,size ? *size : 0);
    if ((client.type==Device && ((selector==2 && fail("events")) || (selector==0 && fail("config")))) ||
        (client.type==Shared && selector==10 && fail("ring"))) return kIOReturnNoMemory;
    auto result=call(client,selector,in,bytes,out,size ? *size : 0);
    if (result!=Result::Success) return kIOReturnUnsupported;
    if (selector<32) slot->calls|=1u<<selector;
    return KERN_SUCCESS;
}

kern_return_t generic(mach_port_t port, uint32_t selector, const uint64_t *in, uint32_t count,
                      const void *data, size_t bytes, uint64_t *out, uint32_t *nout, void *reply, size_t *size) {
    auto *slot=lookup(port);
    if (!slot) return IOConnectCallMethod(port,selector,in,count,data,bytes,out,nout,reply,size);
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
    opened=closed=0;
    target=port;
}

bool finishReplay(bool requireQueue) {
    target=0;
    bool valid=opened && opened==closed && (!*failure || triggered);
    if (requireQueue) valid=valid && opened==3 && slots[0].calls==((1u<<9)|(1u<<7)|7u) &&
        slots[1].calls==((1u<<9)|(1u<<10)) && slots[2].calls==(1u<<5);
    for (auto &slot : slots) {
        if (slot.handle && mach_port_mod_refs(mach_task_self(),slot.handle,MACH_PORT_RIGHT_RECEIVE,-1)) valid=false;
    }
    printf("%s fault=%s opened=%u released=%u\n",valid ? "PASS" : "FAIL",*failure ? failure : "none",opened,closed);
    return valid;
}
