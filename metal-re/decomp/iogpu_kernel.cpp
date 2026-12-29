/* Instruction-matching decompilation of 26B131-arm64e IOGPUFamily.kext kernel subsystems:
 * IOGPU, IOGPUMemory (ARMv8.3-A ldadda/ldapr/ldaddl lock-free residency), IOGPUVirtualMemory,
 * IOGPUResource, IOGPUSurfaceMTL, IOGPUCommandQueue, IOGPUScheduler, IOGPUDeviceUserClient,
 * and IOGPUAllocationInfo.
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {
__attribute__((visibility("hidden"))) extern uint32_t gIOGPUWiredLimitOverrideMB;
extern uint64_t vm_page_size;
}

class IOGPU {
public:
    uint8_t pad0[0x118];
    uint64_t defaultWiredBytes;
    uint8_t pad1[0x310 - 0x120];
    uint64_t maxWiredBytes;

    uint64_t calcMaxGPUPhysicalMemoryInternalBytes(uint64_t);
};

uint64_t IOGPU::calcMaxGPUPhysicalMemoryInternalBytes(uint64_t) {
    uint64_t lim;
    if (gIOGPUWiredLimitOverrideMB != 0) {
        uint64_t ov = (uint64_t)gIOGPUWiredLimitOverrideMB << 20;
        lim = ov < maxWiredBytes ? ov : maxWiredBytes;
    } else {
        lim = defaultWiredBytes;
    }
    uint64_t ps = vm_page_size;
    return ((lim >> 3) + ps - 1) & -ps;
}

struct SurfaceLimits {
    uint8_t pad[0x260];
    uint16_t maxW;
    uint16_t maxH;
};

class IOGPUSurfaceMTL {
public:
    uint8_t pad[0x2f8];
    SurfaceLimits *limits;

    bool isSurfaceSizeSupported(short w, short h);
};

bool IOGPUSurfaceMTL::isSurfaceSizeSupported(short w, short h) {
    SurfaceLimits *l = limits;
    if (w > l->maxW)
        return false;
    return h <= l->maxH;
}

class IOGPUResource {
public:
    uint8_t pad0[0x10];
    uint8_t objType;
    uint8_t pad1[0x30 - 0x11];
    IOGPUResource *parent;
    uint8_t pad2[0x78 - 0x38];
    uint64_t residentSize;

    uint64_t getResidentSize();
};

uint64_t IOGPUResource::getResidentSize() {
    IOGPUResource *r = this;
    uint8_t t;
    while ((t = r->objType) == 0x82u) {
        r = r->parent;
    }
    if (t == 0x40u)
        return 0;
    if ((t & 0xfu) == 0u)
        return r->residentSize;
    return 0;
}

class IOGPUCommandQueue {
public:
    uint8_t pad0[0x44c];
    uint32_t priority;
    uint32_t subPriority;

    bool isOpportunisticWorkload() const;
};

bool IOGPUCommandQueue::isOpportunisticWorkload() const {
    switch (priority) {
    case 2:
        return true;
    case 1:
        return subPriority == 4u;
    default:
        return false;
    }
}

class IOGPUVirtualMemory {
public:
    uint8_t pad0[0x35];
    uint8_t purgeState;
    uint8_t pad1[0x90 - 0x36];
    uint32_t keyId;
    uint32_t pad2;
    void *descriptors;
    uint32_t numDescriptors;
    uint32_t active;

    int set_purgeable(uint32_t state, uint32_t *outPrev);
    void *get_memory_descriptors(uint32_t key, uint32_t flags, uint32_t *outCount);
};

int IOGPUVirtualMemory::set_purgeable(uint32_t, uint32_t *outPrev) {
    if (active == 0)
        return (int)0xe00002bd;
    if (outPrev)
        *outPrev = purgeState;
    return (int)0xe00002c7;
}

void *IOGPUVirtualMemory::get_memory_descriptors(uint32_t key, uint32_t, uint32_t *outCount) {
    if (key != keyId)
        return nullptr;
    *outCount = numDescriptors;
    return descriptors;
}

class IOGPUMemory {
public:
    uint8_t pad0[0x24];
    uint32_t refState;
    uint64_t residencyMask;
    uint8_t pad1[0x70 - 0x30];
    uint64_t key;

    int prepareMemorySlow(uint32_t flags, bool wait, uint64_t mask);
    int prepareMemory();
    int prepareMemory(uint32_t flags, bool wait, uint64_t mask);
    int prepareMemory(uint32_t flags, bool wait);
    int prepareMemory(uint64_t mask);
    int prepareMemoryQuick();
    int prepareMemoryQuick(uint64_t mask);
};

int IOGPUMemory::prepareMemory() {
    uint32_t prev = __atomic_fetch_add(&refState, 4u, __ATOMIC_ACQUIRE);
    uint64_t mask = __atomic_load_n(&residencyMask, __ATOMIC_ACQUIRE);
    if ((prev & 1u) != 0 && (mask & 0xfULL) != 0)
        return 0;
    return prepareMemorySlow(0, true, 0xfULL);
}

int IOGPUMemory::prepareMemory(uint32_t flags, bool wait, uint64_t reqMask) {
    uint32_t prev = __atomic_fetch_add(&refState, 4u, __ATOMIC_ACQUIRE);
    uint64_t mask = __atomic_load_n(&residencyMask, __ATOMIC_ACQUIRE);
    if ((prev & 1u) != 0 && (mask & reqMask) != 0)
        return 0;
    return prepareMemorySlow(flags, wait, reqMask);
}

int IOGPUMemory::prepareMemory(uint32_t flags, bool wait) {
    uint32_t prev = __atomic_fetch_add(&refState, 4u, __ATOMIC_ACQUIRE);
    uint64_t mask = __atomic_load_n(&residencyMask, __ATOMIC_ACQUIRE);
    if ((prev & 1u) != 0 && (mask & 0xfULL) != 0)
        return 0;
    return prepareMemorySlow(flags, wait, 0xfULL);
}

int IOGPUMemory::prepareMemory(uint64_t reqMask) {
    uint32_t prev = __atomic_fetch_add(&refState, 4u, __ATOMIC_ACQUIRE);
    uint64_t mask = __atomic_load_n(&residencyMask, __ATOMIC_ACQUIRE);
    if ((prev & 1u) != 0 && (mask & reqMask) != 0)
        return 0;
    return prepareMemorySlow(0, true, reqMask);
}

int IOGPUMemory::prepareMemoryQuick() {
    uint32_t prev = __atomic_fetch_add(&refState, 4u, __ATOMIC_ACQUIRE);
    uint64_t mask = __atomic_load_n(&residencyMask, __ATOMIC_ACQUIRE);
    if ((prev & 1u) != 0 && (mask & 0xfULL) != 0)
        return 0;
    __atomic_fetch_sub(&refState, 4u, __ATOMIC_RELEASE);
    return (int)0xe00002be;
}

int IOGPUMemory::prepareMemoryQuick(uint64_t reqMask) {
    uint32_t prev = __atomic_fetch_add(&refState, 4u, __ATOMIC_ACQUIRE);
    uint64_t mask = __atomic_load_n(&residencyMask, __ATOMIC_ACQUIRE);
    if ((prev & 1u) != 0 && (mask & reqMask) != 0)
        return 0;
    __atomic_fetch_sub(&refState, 4u, __ATOMIC_RELEASE);
    return (int)0xe00002be;
}

struct IOExternalMethodArguments {
    uint8_t pad0[0x20];
    const uint64_t *scalarInput;
    uint8_t pad1[0x58 - 0x28];
    uint8_t *structureOutput;
};

struct IOGPUDeviceShmem {
    int createShmem(uint32_t size, uint32_t type, void *outBase, void *outId, void *outSize);
};

class IOGPUDeviceUserClient {
public:
    uint8_t pad[0x120];
    IOGPUDeviceShmem *device;

    static int s_create_shmem(IOGPUDeviceUserClient *target, void *reference, IOExternalMethodArguments *args);
};

int IOGPUDeviceUserClient::s_create_shmem(IOGPUDeviceUserClient *target, void *, IOExternalMethodArguments *args) {
    const uint64_t *in = args->scalarInput;
    uint32_t size = (uint32_t)in[0];
    uint32_t type = (uint32_t)in[1];
    uint8_t *out = args->structureOutput;
    return target->device->createShmem(size, type, out, out + 8, out + 12);
}

class IOGPUWorkQueue {
public:
    uint8_t pad0[0x30];
    IOGPUWorkQueue *next;
    uint8_t pad1[0x78 - 0x38];
    uint64_t deadline;
};

class IOGPUScheduler {
public:
    uint8_t pad0[0x170];
    IOGPUWorkQueue *head;

    void work_completed(uint64_t now, uint64_t delta, IOGPUWorkQueue *completed);
};

void IOGPUScheduler::work_completed(uint64_t now, uint64_t delta, IOGPUWorkQueue *completed) {
    for (IOGPUWorkQueue *q = head; q != nullptr; q = q->next) {
        if (q != completed) {
            uint64_t nextTs = q->deadline + delta;
            q->deadline = nextTs < now ? nextTs : now;
        }
    }
}

struct AllocNode {
    AllocNode *next;
    uint64_t key;
    void *value;
};

class IOGPUAllocationInfo {
public:
    uint8_t pad[0x18];
    AllocNode *buckets[128];

    void *lookupAllocation(IOGPUMemory *mem);
};

void *IOGPUAllocationInfo::lookupAllocation(IOGPUMemory *mem) {
    uint32_t h = 0;
    uint64_t v = (uint64_t)mem;
    for (size_t i = 0; i < 8; ++i) {
        h += (uint8_t)v;
        h += h << 10;
        h ^= h >> 6;
        v >>= 8;
    }
    h += h << 3;
    h ^= h >> 11;
    AllocNode *node = buckets[h & 0x7fu];
    while (node != nullptr) {
        if (node->key == mem->key)
            return node->value;
        node = node->next;
    }
    return nullptr;
}
