// SPDX-License-Identifier: MIT
#pragma once
#include "IntelGtConnection.hpp"

namespace IntelGtConnection {
// IOAccelerator 73DFBA90 IOAccelResourceCreate and ioAccelResourceFinalize.
// Never follow an address from the request. Only plain, driver-owned buffers
// from the 25G342 Intel plug-in are eligible for this allocation path.
struct ResourceRequest {
    U32 kind;
    U32 reserved[7];
    U32 shape, options;
    U64 other[3];
    U64 external;
    U64 other2[2];
    U64 length;
    U64 parent;
};
struct ResourceReply {
    U64 gpu, data, shared, writable;
    U64 flags, resident, trace, allocation[2], reserved, gpuBytes;
};
struct ShmemReply { U64 address; U32 bytes, id; };
static_assert(sizeof(ShmemReply)==16, "command storage reply");
struct ResourceState {
    U64 events[32];
    U32 id, kind;
    U64 intelPrivate[5];
};
static_assert(sizeof(ResourceRequest)==104 && __builtin_offsetof(ResourceRequest,length)==0x58,
              "IOAccelNewResourceArgs prefix");
static_assert(sizeof(ResourceReply)==88 && __builtin_offsetof(ResourceReply,trace)==0x30,
              "IOAccelNewResourceReturnData");
static_assert(sizeof(ResourceState)==0x130 && __builtin_offsetof(ResourceState,id)==0x100 &&
              __builtin_offsetof(ResourceState,intelPrivate)==0x108,
              "resource identity");

enum : U32 { IntelRequestBytes=3784, MaxResources=128, PoolBytes=64*1024*1024 };

inline bool parseResource(const void *in, U64 bytes, ResourceRequest &args) {
    if (!in || bytes!=IntelRequestBytes) return false;
    __builtin_memcpy(&args,in,sizeof(args));
    const bool linear=args.shape==0x01000101 && (args.options==0x470 || args.options==0x430);
    const bool color=args.shape==0x04000101 && args.options==0x430;
    return !args.kind && (linear || color) && !args.external && args.length && args.length<=PoolBytes;
}

// One page of metadata followed by an independently owned data range.
// Event arrays contain eight entries each. An unused event has index -1.
inline void initResource(void *storage, U32 id) {
    auto *state=static_cast<ResourceState *>(storage);
    __builtin_memset(storage,0,Page);
    for (auto &event : state->events) event=0xffffffffu;
    state->id=id;
}

inline ResourceReply describeResource(U64 base, U64 gpu, U64 length, U64 trace) {
    ResourceReply result={};
    result.gpu=gpu;
    result.data=base+Page;
    result.shared=base;
    result.writable=base+Page/2;
    result.resident=result.gpuBytes=length;
    result.trace=result.allocation[0]=trace;
    return result;
}
} // namespace IntelGtConnection
