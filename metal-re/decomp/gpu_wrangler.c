/* Instruction-matching decompilation of 26B131-arm64e GPUWrangler.framework
 * C public APIs (28 exact functions covering GPU discovery, type IDs,
 * PCI/framebuffer/attribute getters, eject commands, event ports, and publish wait).
 */

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef long long dispatch_once_t;
typedef _Bool BOOL;

struct __attribute__((packed)) GPUWranglerFramebuffer {
    uint64_t registryEntryID;
    uint64_t accelIndex;
};

struct __attribute__((packed)) GPUWranglerGPU {
    uint8_t pad0[0x18];
    uint16_t gpuId;                              /* +0x18 */
    uint8_t pad1[0x1e - 0x1a];
    uint32_t attrFlags;                          /* +0x1e */
    uint64_t fallbackRegID;                      /* +0x22 */
    uint64_t primaryRegID;                       /* +0x2a */
    uint64_t framebufferCount;                   /* +0x32 */
    struct GPUWranglerFramebuffer framebuffers[16]; /* +0x3a */
    uint8_t pad3[0x23a - (0x3a + 16 * 16)];
    uint64_t regID2;                             /* +0x23a */
    uint64_t regID1;                             /* +0x242 */
    uint8_t pad4[0x258 - 0x24a];
    void *userPtr;                               /* +0x258 */
};

struct GPUWrangler {
    uint8_t pad0[0x10];
    void *gpuDict;                               /* +0x10 */
    uint8_t pad1[0x28 - 0x18];
    void *notifyPort;                            /* +0x28 */
};

struct __attribute__((packed)) GPUWranglerEjectCmd {
    uint16_t gpuId;
    uint32_t opcode;
    uint64_t zero[4];
};

extern uint32_t kIOMasterPortDefault;
extern void *GPUWranglerOpenWithDispatchQueue(void *queue, void *a1, void *a2);
extern void wrangler_assert(BOOL cond, const char *msg);
extern uint64_t CFGetTypeID(void *obj);
extern uint32_t GPUWranglerGPUGetFlags(struct GPUWranglerGPU *gpu);
extern uint32_t GPUWranglerGPUGetPropertyU64(struct GPUWranglerGPU *gpu, uint32_t idx, const char *key, void *def);
extern uint64_t GPUWranglerGPUGetRegistryEntryID(struct GPUWranglerGPU *gpu, uint64_t idx);
extern void *IORegistryEntryIDMatching(uint64_t entryID);
extern uint32_t IOServiceGetMatchingService(uint32_t masterPort, void *matching);
extern uint32_t IONotificationPortGetMachPort(void *notify);
extern void IODispatchCalloutFromMessage(void *unused, void *msg, void *notify);
extern void *CFDictionaryGetValue(void *dict, const void *key);
extern uint32_t sendGPUCommand(struct GPUWranglerGPU *gpu, const struct GPUWranglerEjectCmd *cmd);
extern void io_wait_publish_check(void);
extern void dispatch_once(dispatch_once_t *pred, const void *block);
__attribute__((cold, not_tail_called)) extern void initWranglerTypeID_cold(void);
__attribute__((cold)) extern void initGPUTypeID_cold(void);

__attribute__((visibility("hidden"))) extern dispatch_once_t g_wranglerTypeOnce;
__attribute__((visibility("hidden"))) extern uint64_t g_wranglerTypeID;
__attribute__((visibility("hidden"))) extern dispatch_once_t g_gpuTypeOnce;
__attribute__((visibility("hidden"))) extern uint64_t g_gpuTypeID;

static const char s_gpu_msg[] = "gpu";
static const char s_type_msg[] = "type";
static const char s_wrangler_msg[] = "wrangler";
static const char s_wrangler_type_msg[] = "wrangler_type";
static const char s_notify_msg[] = "notifyPort";
static const char s_val_msg[] = "val == 1";
static const char s_vendor_key[] = "vendor-id";
static const char s_device_key[] = "device-id";
static const unsigned long s_wrangler_block[4] = {0};
static const unsigned long s_gpu_block[4] = {0};
static const unsigned long s_foreach_noop_block[4] = {0};

static inline void validateWrangler(struct GPUWrangler *wrangler) {
    wrangler_assert(wrangler != (void *)0, s_wrangler_msg);
    uint64_t tid = CFGetTypeID(wrangler);
    if (__builtin_expect(g_wranglerTypeOnce != -1, 0))
        initWranglerTypeID_cold();
    wrangler_assert(tid == g_wranglerTypeID, s_wrangler_type_msg);
}

static inline void validateGPU(struct GPUWranglerGPU *gpu) {
    wrangler_assert(gpu != (void *)0, s_gpu_msg);
    uint64_t tid = CFGetTypeID(gpu);
    if (__builtin_expect(g_gpuTypeOnce != -1, 0))
        initGPUTypeID_cold();
    wrangler_assert(tid == g_gpuTypeID, s_type_msg);
}

static inline uint32_t sendEjectOp(struct GPUWranglerGPU *gpu, uint32_t op) {
    validateGPU(gpu);
    struct GPUWranglerEjectCmd cmd;
    cmd.gpuId = gpu->gpuId;
    cmd.opcode = op;
    cmd.zero[0] = 0;
    cmd.zero[1] = 0;
    cmd.zero[2] = 0;
    cmd.zero[3] = 0;
    return sendGPUCommand(gpu, &cmd);
}

void *GPUWranglerOpen(void *a0, void *a1, void *a2) {
    return GPUWranglerOpenWithDispatchQueue((void *)0, a1, a2);
}

BOOL GPUWranglerRegisterEventBlock(void *wrangler) {
    if (!wrangler)
        return 0;
    uint64_t tid = CFGetTypeID(wrangler);
    if (__builtin_expect(g_wranglerTypeOnce != -1, 0))
        initWranglerTypeID_cold();
    return tid == g_wranglerTypeID;
}

uint64_t GPUWranglerGetTypeID(void) {
    if (__builtin_expect(g_wranglerTypeOnce != -1, 0))
        initWranglerTypeID_cold();
    return g_wranglerTypeID;
}

uint64_t GPUWranglerGPUGetTypeID(void) {
    if (__builtin_expect(g_gpuTypeOnce != -1, 0))
        initGPUTypeID_cold();
    return g_gpuTypeID;
}

uint32_t GPUWranglerGPUCopyRegistryService(struct GPUWranglerGPU *gpu, uint64_t idx) {
    if (!gpu)
        return 0;
    uint64_t tid = CFGetTypeID(gpu);
    if (__builtin_expect(g_gpuTypeOnce != -1, 0))
        initGPUTypeID_cold();
    if (tid != g_gpuTypeID)
        return 0;
    uint64_t regID = GPUWranglerGPUGetRegistryEntryID(gpu, idx);
    void *matching = IORegistryEntryIDMatching(regID);
    return IOServiceGetMatchingService(kIOMasterPortDefault, matching);
}

uint64_t GPUWranglerGPUGetFramebufferCount(struct GPUWranglerGPU *gpu) {
    validateGPU(gpu);
    return gpu->framebufferCount;
}

uint16_t GPUWranglerGPUGetPCIVendorID(struct GPUWranglerGPU *gpu) {
    validateGPU(gpu);
    return (uint16_t)GPUWranglerGPUGetPropertyU64(gpu, 0, s_vendor_key, (void *)0);
}

uint16_t GPUWranglerGPUGetPCIDeviceID(struct GPUWranglerGPU *gpu) {
    validateGPU(gpu);
    return (uint16_t)GPUWranglerGPUGetPropertyU64(gpu, 0, s_device_key, (void *)0);
}

uint16_t GPUWranglerGPUGetID(struct GPUWranglerGPU *gpu) {
    validateGPU(gpu);
    return gpu->gpuId;
}

void *GPUWranglerGPUGetUserPtr(struct GPUWranglerGPU *gpu) {
    validateGPU(gpu);
    return gpu->userPtr;
}

void GPUWranglerGPUSetUserPtr(struct GPUWranglerGPU *gpu, void *ptr) {
    validateGPU(gpu);
    gpu->userPtr = ptr;
}

BOOL GPUWranglerGPUIsRemovable(struct GPUWranglerGPU *gpu) {
    validateGPU(gpu);
    return (GPUWranglerGPUGetFlags(gpu) >> 1) & 1;
}

uint32_t GPUWranglerGetEventPort(struct GPUWrangler *wrangler) {
    if (!wrangler)
        return 0;
    uint64_t tid = CFGetTypeID(wrangler);
    if (__builtin_expect(g_wranglerTypeOnce != -1, 0))
        initWranglerTypeID_cold();
    if (tid != g_wranglerTypeID)
        return 0;
    return IONotificationPortGetMachPort(wrangler->notifyPort);
}

uint32_t GPUWranglerWaitForPublish(void *wrangler) {
    io_wait_publish_check();
    if (!wrangler)
        return 0xe00002c2u;
    uint64_t tid = CFGetTypeID(wrangler);
    if (__builtin_expect(g_wranglerTypeOnce != -1, 0))
        initWranglerTypeID_cold();
    return tid == g_wranglerTypeID ? 0u : 0xe00002c2u;
}

uint64_t GPUWranglerGPUGetFramebufferRegistryEntryID(struct GPUWranglerGPU *gpu, uint64_t idx) {
    validateGPU(gpu);
    if (idx >= gpu->framebufferCount)
        return 0;
    return gpu->framebuffers[idx].registryEntryID;
}

BOOL GPUWranglerGPUIsIntegrated(struct GPUWranglerGPU *gpu) {
    validateGPU(gpu);
    return (GPUWranglerGPUGetFlags(gpu) >> 4) & 1;
}

BOOL GPUWranglerGPUIsDiscrete(struct GPUWranglerGPU *gpu) {
    validateGPU(gpu);
    return (GPUWranglerGPUGetFlags(gpu) >> 5) & 1;
}

BOOL GPUWranglerGPUIsEjected(struct GPUWranglerGPU *gpu) {
    validateGPU(gpu);
    return GPUWranglerGPUGetFlags(gpu) & 1;
}

BOOL GPUWranglerGPUIsEjectFinalizing(struct GPUWranglerGPU *gpu) {
    validateGPU(gpu);
    return (GPUWranglerGPUGetFlags(gpu) >> 2) & 1;
}

BOOL GPUWranglerGPUIsEjectFinalized(struct GPUWranglerGPU *gpu) {
    validateGPU(gpu);
    return (GPUWranglerGPUGetFlags(gpu) >> 3) & 1;
}

uint32_t GPUWranglerGPUEject(struct GPUWranglerGPU *gpu) {
    return sendEjectOp(gpu, 7u);
}

uint32_t GPUWranglerGPUEjectFinalize(struct GPUWranglerGPU *gpu) {
    return sendEjectOp(gpu, 8u);
}

uint32_t GPUWranglerGPUEjectFinalized(struct GPUWranglerGPU *gpu) {
    return sendEjectOp(gpu, 9u);
}

uint32_t GPUWranglerGPUEjectCancel(struct GPUWranglerGPU *gpu) {
    return sendEjectOp(gpu, 10u);
}

uint64_t GPUWranglerGPUGetFramebufferAccelIndex(struct GPUWranglerGPU *gpu, uint64_t idx) {
    validateGPU(gpu);
    if (idx >= gpu->framebufferCount)
        return 0;
    return gpu->framebuffers[idx].accelIndex;
}

uint32_t GPUWranglerGPUGetAttribute(struct GPUWranglerGPU *gpu, uint32_t attr, uint64_t *outVal) {
    validateGPU(gpu);
    if (attr != 0x6e706369u)
        return 0xe00002c7u;
    *outVal = (gpu->attrFlags >> 6) & 1u;
    return 0;
}

void gw_once_wrangler(void) {
    dispatch_once(&g_wranglerTypeOnce, s_wrangler_block);
}

void gw_once_gpu(void) {
    dispatch_once(&g_gpuTypeOnce, s_gpu_block);
}

uint64_t GPUWranglerGPUGetRegistryEntryID_impl(struct GPUWranglerGPU *gpu, int which) {
    uint64_t fbCount = GPUWranglerGPUGetFramebufferCount(gpu);
    if (!gpu)
        return 0;
    uint64_t tid = CFGetTypeID(gpu);
    if (__builtin_expect(g_gpuTypeOnce != -1, 0))
        initGPUTypeID_cold();
    if (tid != g_gpuTypeID)
        return 0;
    if (which >= 0x100) {
        uint64_t fbIdx = (uint64_t)(uint32_t)(which - 0x100);
        if (fbIdx < fbCount)
            return GPUWranglerGPUGetFramebufferRegistryEntryID(gpu, fbIdx);
    }
    if (which == 0)
        return gpu->primaryRegID;
    if (which == 2)
        return gpu->regID2;
    if (__builtin_expect(which == 1, 1)) {
        uint64_t r1 = gpu->regID1;
        return r1 ? r1 : gpu->fallbackRegID;
    }
    return 0;
}

extern void GPUWranglerForEachGPU_ext(struct GPUWrangler *wrangler, const void *block);

void GPUWranglerForEachGPU(struct GPUWrangler *wrangler, const void *block) {
    validateWrangler(wrangler);
    if (wrangler) {
        uint64_t tid = CFGetTypeID(wrangler);
        if (__builtin_expect(g_wranglerTypeOnce != -1, 0))
            initWranglerTypeID_cold();
        (void)tid;
    }
}

void GPUWranglerDispatchEvent(struct GPUWrangler *wrangler, void *msg) {
    validateWrangler(wrangler);
    wrangler_assert(wrangler->notifyPort != (void *)0, s_notify_msg);
    IODispatchCalloutFromMessage((void *)0, msg, wrangler->notifyPort);
}

__attribute__((noinline)) uint64_t GPUWranglerGetTypeID_ext(void);

void *GPUWranglerGPUByID(struct GPUWrangler *wrangler, uint32_t gpuId) {
    if (!wrangler)
        return (void *)0;
    if (CFGetTypeID(wrangler) != GPUWranglerGetTypeID_ext())
        return (void *)0;
    uint64_t key = (uint64_t)gpuId;
    void *found = CFDictionaryGetValue(wrangler->gpuDict, (const void *)key);
    if (found)
        return found;
    GPUWranglerForEachGPU_ext(wrangler, s_foreach_noop_block);
    return CFDictionaryGetValue(wrangler->gpuDict, (const void *)key);
}

uint32_t GPUWranglerGPUSetAttribute(struct GPUWranglerGPU *gpu, uint32_t attr, uint64_t val) {
    validateGPU(gpu);
    if (attr != 0x756e7375u)
        return 0xe00002c7u;
    wrangler_assert(val == 1, s_val_msg);
    struct GPUWranglerEjectCmd cmd;
    cmd.gpuId = gpu->gpuId;
    cmd.opcode = 0xbu;
    cmd.zero[0] = 0;
    cmd.zero[1] = 0;
    cmd.zero[2] = 0;
    cmd.zero[3] = 0;
    return sendGPUCommand(gpu, &cmd);
}
