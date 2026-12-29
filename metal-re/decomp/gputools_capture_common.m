/* Instruction-matching decompilation of shared GPUToolsCapture modules in
 * 26B131-arm64e-GPUToolsCaptureODIE.macho and 26B131-arm64e-GPUToolsCaptureCoreAI.macho
 * (Apple's Metal/ML capture bridge & service classes, Swift value/memory helpers,
 * ARC block copy/destroy helpers, and GTCoreLog logging subsystem).
 */

#define nil ((id)0)
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef long long dispatch_once_t;
typedef unsigned long size_t;
typedef _Bool BOOL;

__attribute__((objc_root_class))
@interface NSObject {
    Class isa;
}
@end

extern void objc_copyWeak(id *dst, id *src);
extern void objc_destroyWeak(id *obj);
extern id objc_retain(id obj);
extern void objc_release(id obj);
extern id objc_retainAutoreleasedReturnValue(id obj);
extern void objc_storeStrong(id *loc, id val);
extern void dispatch_once(dispatch_once_t *pred, const void *block);
extern size_t malloc_size(const void *ptr);

extern BOOL objc_msgSend_isCaptureActive(id obj);
extern uint64_t objc_msgSend_registerObserver(id obj, void *u, id obs);
extern void objc_msgSend_deregisterObserver(id obj, void *u, uint64_t handle);
extern void objc_msgSend_deregisterObserversForConn(id obj, void *u, id conn);
extern void objc_msgSend_notifyInferenceEvent(id obs, void *u, id ev);
extern void objc_msgSend_notifyError(id obs, void *u, id err);
extern id objc_msgSend_standardUserDefaults(Class cls);
extern BOOL objc_msgSend_boolForKey(id defaults, void *u, id key);

extern void *gt_core_log_get_entry(uint32_t tag);
extern void *gt_swift_odie_type_metadata(void);
extern void *swift_allocObject(void *meta, size_t size, size_t alignMask);
extern id objc_allocWithZone(Class cls);
extern id objc_msgSend_init(id obj);
extern __attribute__((cold)) void gt_core_log_init_cold_call(void);

__attribute__((visibility("hidden"))) extern Class s_clsNSUserDefaults;
__attribute__((visibility("hidden"))) extern Class s_clsBridge;
__attribute__((visibility("hidden"))) extern BOOL g_coreLogUseOsLog;
__attribute__((visibility("hidden"))) extern dispatch_once_t g_coreLogOnce;
__attribute__((visibility("hidden"))) extern const char s_coreLogBlock[];

/* ==================== Capture Bridge (ODIE & CoreAI) ==================== */
@interface GTCaptureBridgeBase : NSObject {
    id _f08;
    id _service; /* +0x10 */
}
- (BOOL)isCaptureActive;
@end

@implementation GTCaptureBridgeBase

- (BOOL)isCaptureActive {
    return objc_msgSend_isCaptureActive(_service);
}

- (void)gt_bridge_cxx_destruct {
    objc_storeStrong(&_service, nil);
    objc_storeStrong(&_f08, nil);
}

@end

/* ==================== Capture Service Impl (ODIE & CoreAI) ==================== */
@interface GTCaptureServiceImplBase : NSObject {
    id _f08;
    id _f10;
    id _observers; /* +0x18 */
    id _active;    /* +0x20 */
}
- (BOOL)isCaptureActive;
- (uint64_t)registerObserver:(id)obs;
- (void)deregisterObserver:(uint64_t)handle;
- (void)deregisterObserversForConnection:(id)conn;
@end

@implementation GTCaptureServiceImplBase

- (BOOL)isCaptureActive {
    return _active != nil;
}

- (uint64_t)registerObserver:(id)obs {
    void *u;
    return objc_msgSend_registerObserver(_observers, u, obs);
}

- (void)deregisterObserver:(uint64_t)handle {
    void *u;
    objc_msgSend_deregisterObserver(_observers, u, handle);
}

- (void)deregisterObserversForConnection:(id)conn {
    void *u;
    objc_msgSend_deregisterObserversForConn(_observers, u, conn);
}

- (void)gt_service_cxx_destruct {
    objc_storeStrong(&_active, nil);
    objc_storeStrong(&_observers, nil);
    objc_storeStrong(&_f10, nil);
    objc_storeStrong(&_f08, nil);
}

@end

/* ==================== ARC Block & Swift Helpers ==================== */
void __copy_helper_block_8_32w(void *dst, void *src) {
    objc_copyWeak((id *)((char *)dst + 0x20), (id *)((char *)src + 0x20));
}

void __destroy_helper_block_8_32w(void *src) {
    objc_destroyWeak((id *)((char *)src + 0x20));
}

void __copy_helper_block_8_32s(void *dst, const void *src) {
    (void)dst;
    objc_retain(*(id const *)((const char *)src + 0x20));
}

void __destroy_helper_block_8_32s(const void *src) {
    objc_release(*(id const *)((const char *)src + 0x20));
}

void gt_notify_inference_block(const void *blk, id obs) {
    void *u;
    objc_msgSend_notifyInferenceEvent(obs, u, *(id const *)((const char *)blk + 0x20));
}

void gt_notify_error_block(const void *blk, id obs) {
    void *u;
    objc_msgSend_notifyError(obs, u, *(id const *)((const char *)blk + 0x20));
}

void *__swift_memcpy4_4(void *dst, const void *src) {
    *(uint32_t *)dst = *(const uint32_t *)src;
    return dst;
}

void __swift_noop_void_return(void) {}

size_t _swift_stdlib_malloc_size(const void *ptr) {
    return malloc_size(ptr);
}

typedef struct DebugMLCaptureObj {
    uint64_t header[2];
    void *f10;
    uint32_t lock;
    uint32_t pad1c;
    id bridge;
} DebugMLCaptureObj;

DebugMLCaptureObj *CreateDebugMLCapture(void) {
    DebugMLCaptureObj *obj = (DebugMLCaptureObj *)swift_allocObject(gt_swift_odie_type_metadata(), 0x28, 7);
    obj->lock = 0;
    id b = objc_msgSend_init(objc_allocWithZone(s_clsBridge));
    obj->bridge = b;
    obj->f10 = (void *)0;
    return obj;
}

/* ==================== GTCoreLog Subsystem ==================== */
typedef struct GTCoreLogEntry {
    void *osLog;
    id defaultsKey; /* +0x08 */
} GTCoreLogEntry;

BOOL GTCoreLogUseOsLog(void) {
    return g_coreLogUseOsLog;
}

__attribute__((noinline))
BOOL GTCoreLog_enabled(const GTCoreLogEntry *entry) {
    if (!entry->defaultsKey)
        return 1;
    id defs = objc_retainAutoreleasedReturnValue(objc_msgSend_standardUserDefaults(s_clsNSUserDefaults));
    void *u;
    BOOL en = objc_msgSend_boolForKey(defs, u, entry->defaultsKey);
    objc_release(defs);
    return en;
}

BOOL GTCoreLogTagEnabled(uint32_t tag) {
    if (tag == 0x1bU)
        return 1;
    if (tag > 0x19U)
        return 0;
    return GTCoreLog_enabled((const GTCoreLogEntry *)gt_core_log_get_entry(tag));
}

void GTCoreLogUseStandardOutputStreams(BOOL useStdout) {
    g_coreLogUseOsLog = !useStdout;
}

void gt_core_log_init_cold1(void) {
    dispatch_once(&g_coreLogOnce, s_coreLogBlock);
}
