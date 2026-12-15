// SPDX-License-Identifier: MIT
// Discovery-only IOAccelerator transport for x86_64 Tahoe 25G342.
#pragma once

namespace IntelGtConnection {
using U32 = unsigned int;
using U64 = unsigned long long;
enum : U32 { Device = 5, Shared = 6, Queue = 8 };
enum : U32 { Page = 4096, Entries = 1024, RecordBytes = 16, RingBytes = Entries * RecordBytes };

// IOAccelDeviceCreateWithAPIProperty reads one stamp immediately at creation.
// This adapter has a single, initially idle timeline. It accepts no submissions.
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
    U64 sharedBytes, vendor, peerGroup;
    U32 peerIndex, peerCount;
};
struct DeviceInfo { U64 traceID, communicationPage; U32 length, reserved; };
struct SharedInfo { U64 clientID, state; };
struct Ring { U64 consumer, producer, records; };
// IOAccelerator 73DFBA90, IOAccelCommandQueueCreateWithQoS, 0x7ff80f46d5b1.
// The path and QoS are descriptive only. They never establish ownership.
struct QueueInfo { char path[1024]; U32 qos; };
static_assert(sizeof(QueueInfo)==1028, "queue info layout");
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
};
enum class Result { Success, Unsupported, Invalid, Unavailable };

inline U32 mappingBytes(U32 type) {
    return type==Device ? U32(Page) : type==Shared ? U32(sizeof(SharedPages)) : 0u;
}

inline bool ready(const Client &client) {
    if (!client.id) return false;
    if (client.type==Queue) return !client.userBase && !client.bytes;
    const U32 span=mappingBytes(client.type);
    return span && client.userBase && !(client.userBase&(Page-1)) && client.bytes==span &&
           client.userBase<=~0ULL-span;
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
        if (selector!=5) return Result::Unsupported;
        if (!client.sharedID || !client.registered) return Result::Unavailable;
        if (!in || inBytes!=sizeof(QueueInfo)) return Result::Invalid;
        return reply(client.id,out,outBytes);
    }
    if (client.type==Device && selector==9)
        return in && inBytes==16 && !outBytes ? Result::Success : Result::Invalid;
    if (inBytes) return Result::Invalid;
    if (client.type==Device) {
        switch (selector) {
            case 0: return reply(Config{},out,outBytes);
            case 1: {
                const char name[64]="IntelGt Tiger Lake (connection test)";
                return reply(name,out,outBytes);
            }
            case 2: {
                Events events={};
                events.stamps=client.userBase;
                events.count=1;
                return reply(events,out,outBytes);
            }
            case 7: return reply(DeviceInfo{client.id,0,0,0},out,outBytes);
            default: return Result::Unsupported;
        }
    }
    if (selector==9) return reply(SharedInfo{client.id,client.userBase+8},out,outBytes);
    if (selector==10) return reply(Ring{client.userBase,client.userBase+Page,client.userBase+2*Page},out,outBytes);
    return Result::Unsupported;
}
} // namespace IntelGtConnection
