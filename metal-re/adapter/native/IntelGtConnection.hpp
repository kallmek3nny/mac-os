// SPDX-License-Identifier: MIT
// IOAccelerator connection setup for x86_64 Tahoe 25G342.
#pragma once

namespace IntelGtConnection {
using U32 = unsigned int;
using U64 = unsigned long long;
enum : U32 { DisplayPipe = 4, Device = 5, Shared = 6, Queue = 8 };
enum : U32 { Page = 4096, Entries = 1024, RecordBytes = 16, RingBytes = Entries * RecordBytes };
constexpr U32 IntelPrivateBytes=40;

// IOAccelDeviceCreateWithAPIProperty reads one stamp immediately at creation.
// This synchronous adapter has a single, initially idle timeline.
struct Events {
    U64 stamps;
    U32 parameters[3], count;
    char description[64];
    U32 offsets[128];
};
struct Config {
    U32 flags, deviceFlags;
    U64 textureBytes, videoBytes;
    U32 acceleratorID, reserved;
    // IOAccelDevice+0x290 = sharedBytes, +0x298 = maxResourceBytes (IOAccelDeviceGetMaxResourceSize).
    U64 sharedBytes, maxResourceBytes, peerGroup;
    U32 peerIndex, peerCount;
};
struct DeviceInfo { U64 traceID, communicationPage; U32 length, reserved; };
struct SharedInfo { U64 clientID, state; };
struct GidGroup { U64 first, count; };
struct Ring { U64 consumer, producer, records; };
// IOAccelerator 73DFBA90, IOAccelCommandQueueCreateWithQoS, 0x7ff80f46d5b1.
// The path and QoS are descriptive only. They never establish ownership.
struct QueueInfo { char path[1024]; U32 qos; };
static_assert(sizeof(QueueInfo)==1028, "queue info layout");
// IOAcceleratorFamily2 is followed by the 25G342 Intel-specific query at
// 0x7ffb0c975013. IGAccelDevice::get_hw_info (0x140832b8) copies four spans.
// The field order is from the live MTLIGAccelDevice.hwInfo type encoding.
struct HardwareInfo {
    U32 revision, pchRevision, pciID, pchID, sku, eus;
    U32 shaderLimits[10];
    U32 maxMHz, minMHz, subslices, disabled, slices, l3KB, banks, fillRate, maxEU;
    U32 displayTiling, threadsPerEU, minPSD, maxPSD, fillPerSlice, flags, timestampHz;
    unsigned char workarounds[218], features[110], platform[192];
};
struct MemoryInfo { U64 scratchGPUAddress, sharedBytes; };
static_assert(sizeof(HardwareInfo)==648 && __builtin_offsetof(HardwareInfo,eus)==0x14 &&
              __builtin_offsetof(HardwareInfo,subslices)==0x48 &&
              __builtin_offsetof(HardwareInfo,workarounds)==0x80 &&
              __builtin_offsetof(HardwareInfo,features)==0x15a &&
              __builtin_offsetof(HardwareInfo,platform)==0x1c8, "IntelHwInfoRec layout");

// Only for this laptop's confirmed 9a68 rev 01, single-slice, DSS mask 1,
// L3 bank mask 0xf profile. See tgl-final-capture-2026-08-18-201412.txt
// lines 642–644 and 776–780. No Gen11 workaround bits or shader limits assumed.
inline HardwareInfo targetInfo() {
    HardwareInfo hw={};
    hw.revision=1;
    hw.pciID=0x9a688086;
    hw.eus=hw.maxEU=16;
    // fPixelShaderDispatchers (offset 0x3c, index 9): 1 PSD for our single
    // subslice; zero triggers divide-by-zero in MTLIGRenderPipelineState.
    hw.shaderLimits[9]=1;
    hw.maxMHz=1450;
    hw.minMHz=350;
    hw.subslices=hw.slices=1;
    hw.l3KB=1536;
    hw.banks=4;
    hw.threadsPerEU=7;
    hw.timestampHz=19200000;
    return hw;
}
static_assert(sizeof(Events)==600 && __builtin_offsetof(Events,offsets)==88, "event layout");
static_assert(sizeof(Config)==64 && __builtin_offsetof(Config,sharedBytes)==32, "device layout");
static_assert(sizeof(DeviceInfo)==24 && sizeof(SharedInfo)==16 && sizeof(Ring)==24, "client layouts");

// IOAcceleratorFamily2 6C4A16B1: IOAccelShared2::getDirtyRingAddresses
// initializes both cursors to 1. Consumer+4 holds the number of 16-byte slots.
struct SharedPages {
    U32 consumed, capacity;
    unsigned char state[Page-8];
    U32 produced;
    unsigned char padding[Page-4];
    unsigned char records[RingBytes];
};
static_assert(__builtin_offsetof(SharedPages,produced)==Page &&
              __builtin_offsetof(SharedPages,records)==2*Page && sizeof(SharedPages)==6*Page,
              "shared ring alignment");

struct Client {
    U32 type;
    U64 id;
    U64 userBase;
    U64 bytes;
    U64 sharedID;
    bool registered;
    // The read-only consumer page and writable pages may be mapped apart.
    U64 producerBase=0;
};
enum class Result { Success, Unsupported, Invalid, Unavailable };

inline U32 mappingBytes(U32 type) {
    return type==Device ? U32(Page) : type==Shared ? U32(sizeof(SharedPages)) : 0u;
}

inline bool ready(const Client &client) {
    if (!client.id) return false;
    if (client.type==Queue) return !client.userBase && !client.bytes;
    const U32 span=mappingBytes(client.type);
    if (!span || !client.userBase || (client.userBase&(Page-1)) || client.bytes!=span ||
        client.userBase>~0ULL-span) return false;
    if (!client.producerBase) return true;
    return client.type==Shared && !(client.producerBase&(Page-1)) &&
           client.producerBase<=~0ULL-(span-Page) &&
           (client.producerBase>=client.userBase+Page || client.producerBase+span-Page<=client.userBase);
}

// Both the replay and the IOKit owner check provider and task identity before
// handing these two live records to the queue. A binding is single-use.
inline bool connect(Client &queue, const Client &shared) {
    if (queue.type!=Queue || shared.type!=Shared || !ready(queue) || !ready(shared) ||
        queue.sharedID || queue.registered || queue.id==shared.id) return false;
    queue.sharedID=shared.id;
    return true;
}

inline bool registerCompletion(Client &queue, U32 selector, U32 count) {
    if (queue.type!=Queue || !ready(queue) || !queue.sharedID || queue.registered ||
        selector!=0 || count!=3) return false;
    queue.registered=true;
    return true;
}

inline bool initialize(U32 type, void *base, U64 bytes) {
    if (!base || !mappingBytes(type) || bytes!=mappingBytes(type) ||
        (reinterpret_cast<U64>(base)&(alignof(SharedPages)-1))) return false;
    __builtin_memset(base,0,bytes);
    if (type==Shared) {
        auto *pages=static_cast<SharedPages *>(base);
        pages->consumed=pages->produced=1;
        pages->capacity=Entries;
    }
    return true;
}

template<class T> inline Result reply(const T &value, void *out, U64 length) {
    if (!out || length!=sizeof(T)) return Result::Invalid;
    __builtin_memcpy(out,&value,sizeof(T));
    return Result::Success;
}

// The client types have different selector namespaces. Only return task mappings
// supplied by the connection owner. Never consume resource commands as work.
inline Result call(const Client &client, U32 selector, const void *in, U64 inBytes,
                   void *out, U64 outBytes) {
    if (!mappingBytes(client.type) && client.type!=Queue) return Result::Unsupported;
    if (!ready(client)) return Result::Unavailable;
    if (client.type==Queue) {
        // Selector 2: IOAccelCommandQueueSetPriorityAndBackground (12-byte input, 0 output;
        // called by CoreImage, QuartzCore, AppKit and WindowServer).
        if (selector==2) {
            if (!client.sharedID || !client.registered) return Result::Unavailable;
            return in && inBytes==12 && !outBytes ? Result::Success : Result::Invalid;
        }
        if (selector!=5) return Result::Unsupported;
        if (!client.sharedID || !client.registered) return Result::Unavailable;
        if (!in || inBytes!=sizeof(QueueInfo)) return Result::Invalid;
        return reply(client.id,out,outBytes);
    }
    if (client.type==Device && selector==9)
        return in && inBytes==16 && !outBytes ? Result::Success : Result::Invalid;
    // IOAccelSharedAllocateFenceMemory: Metal asserts that the reply equals the requested fence count.
    // Work runs one submission at a time in queue order, so a fence needs no backing memory here.
    if (client.type==Shared && selector==12) {
        U64 fences=0;
        if (!in || inBytes!=sizeof(fences)) return Result::Invalid;
        __builtin_memcpy(&fences,in,sizeof(fences));
        if (!fences || fences>65536u) return Result::Invalid;
        return reply(fences,out,outBytes);
    }
    if (inBytes) return Result::Invalid;
    if (client.type==Device) {
        switch (selector) {
            case 0: {
                Config cfg={};
                // Bit 10 = isLowPower, Bit 12 = hasUnifiedMemory (verified from MTLIOAccelDevice).
                cfg.flags=(1u<<10)|(1u<<12);
                cfg.textureBytes=256ULL*1024*1024;
                cfg.videoBytes=1536ULL*1024*1024;
                cfg.sharedBytes=1536ULL*1024*1024;
                cfg.maxResourceBytes=256ULL*1024*1024;
                return reply(cfg,out,outBytes);
            }
            case 1: {
                const char name[64]="IntelGt Tiger Lake (connection test)";
                return reply(name,out,outBytes);
            }
            case 2: {
                Events events={};
                events.stamps=client.userBase;
                // IGAccelResource::initClientShared zeroes five qwords at
                // ClientSharedRO + 0x108. The texture constructor uses +0x24.
                events.parameters[0]=IntelPrivateBytes;
                events.count=1;
                return reply(events,out,outBytes);
            }
            case 7: return reply(DeviceInfo{client.id,0,0,0},out,outBytes);
            case 0x18: return reply(targetInfo(),out,outBytes);
            default: return Result::Unsupported;
        }
    }
    if (selector==9) return reply(SharedInfo{client.id,client.userBase+8},out,outBytes);
    if (selector==10) {
        const U64 producer=client.producerBase ? client.producerBase : client.userBase+Page;
        return reply(Ring{client.userBase,producer,producer+Page},out,outBytes);
    }
    // This diagnostic client has no GPU virtual allocations or scratch address.
    if (selector==0x101) return reply(MemoryInfo{},out,outBytes);
    return Result::Unsupported;
}
} // namespace IntelGtConnection
