/* Instruction-matching decompilation of 26B131-arm64e MTLSimImplementation.framework
 * (Apple's Metal Simulator host-side XPC runtime: MTLSimReplyAllocator,
 * MTLSimGlobalContext, MTLSimConnectionContext, MTLSimApplicationContext,
 * DeserializationContext, MTLAsyncWorkerQueues, BufferRegionIterator,
 * CPU/GPU error reporting, and libc++ container/shared_ptr helpers).
 */

#define nil ((id)0)
using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int64_t = long long;
using size_t = unsigned long;
using dispatch_once_t = long long;
using BOOL = bool;

__attribute__((objc_root_class))
@interface NSObject {
    Class isa;
}
- (instancetype)init;
- (void)dealloc;
@end

@protocol OS_xpc_object
@end
@protocol OS_dispatch_queue
@end

extern "C" {
void dispatch_release(id obj) noexcept;
void dispatch_once(dispatch_once_t *pred, const void *block);
id dispatch_queue_create(const char *label, id attr);
id dispatch_queue_attr_make_with_autorelease_frequency(id attr, uint32_t freq);
id dispatch_data_create(const void *buf, size_t size, id q, id destructor);
void *malloc_type_malloc(size_t sz, uint32_t type_id);
void *operator_new_typed(size_t sz, uint64_t type_id);
void operator_delete_raw(void *p);
void operator_delete_typed(void *p, uint64_t type_id);
void bzero(void *p, size_t n);
unsigned int sleep(unsigned int seconds);
void os_unfair_lock_lock(uint32_t *lock);
void os_unfair_lock_unlock(uint32_t *lock);
int __cxa_guard_acquire(uint64_t *guard);
void __cxa_guard_release(uint64_t *guard);
void __cxa_atexit(void (*dtor)(void *), void *arg, void *dso);
void *__cxa_begin_catch(void *ex);
[[noreturn]] void _ZSt9terminatev(void);
void *__cxa_allocate_exception(size_t sz);
void __cxa_free_exception(void *ex);
[[noreturn]] void __cxa_throw(void *ex, void *tinfo, void (*dtor)(void *));
void _Unwind_Resume(void *ex);
void objc_release(id obj);
id objc_retain(id obj);
void _Block_object_assign(void *dst, const void *src, int flags);
void _Block_object_dispose(const void *obj, int flags);
void CFRelease(void *cf);
void mach_port_deallocate(uint32_t task, uint32_t name);
BOOL os_log_type_enabled(id log, uint8_t type);
void _os_log_error_impl(void *dso, id log, uint8_t type, const char *fmt, void *buf, uint32_t sz);
[[noreturn]] void abort_with_reason(uint32_t ns, uint64_t code, const char *reason, uint64_t flags);
int snprintf(char *buf, size_t sz, const char *fmt, ...);

void xpc_connection_set_event_handler(id conn, const void *handler);
void xpc_connection_resume(id conn);
void xpc_connection_send_message(id conn, id msg);
id xpc_dictionary_create(const char *const *keys, const id *vals, size_t count);
id xpc_dictionary_create_reply(id msg);
uint64_t xpc_dictionary_get_uint64(id msg, const char *key);
void xpc_dictionary_set_uint64(id msg, const char *key, uint64_t val);
const void *xpc_dictionary_get_data(id msg, const char *key, size_t *outLen);
void xpc_release(id obj);
id xpc_retain(id obj);

id sim_create_device_for_id(id dev);
void sim_init_device(id dev);
id sim_create_deserializer(id dev, BOOL flag);
uint64_t objc_msgSend_featureProfile(id dev);
id objc_msgSend_functionWithRef(id deser, void *u, uint64_t ref);
void objc_msgSend_deleteObject(id deser, void *u, const void *data, size_t len);
void objc_msgSend_newOpWithReply(id deser, void *u, uint64_t a2, uint64_t a3, uint64_t a4);
void objc_msgSend_newOpAsync(id deser, void *u, uint64_t a2, uint64_t a3);
void objc_msgSend_newIOSurfaceTex(id deser, void *u, void *surf, uint64_t a3, uint64_t a4, uint64_t a5);
void objc_msgSend_newSharedEvent(id deser, void *u, uint32_t port, id hdl, uint64_t a4, uint64_t a5, uint64_t a6);
void objc_msgSend_newFunction(id deser, void *u, id lib, uint64_t a3, uint64_t a4, const void *ctx, uint64_t a6);
void sim_munmap_helper(void *addr, size_t len);
void sim_handle_event_impl(id ev);
void sim_global_ctx_init_cold(void);
void sim_async_worker_cold(void);
void sim_shared_weak_release_weak(void *cnt);
void sim_shared_weak_release_shared(void *cnt);
void sim_hash_table_dtor(void *ht);
void *sim_hash_table_find(void *ht, const uint32_t *key);
void sim_hash_table_erase(void *ht, void *it);
void sim_deque_push_back(void *dq, const uint32_t *val);
void sim_deque_dtor(void *dq) noexcept;
void sim_deque_add_back_cap(void *dq);
void *sim_hash_table_remove(void *ht, void *it);
void sim_hash_node_dtor(void *d, void *node);
void sim_worker_vec_push_slow(void *vec, id *q);
void sim_buffer_region_iter_next(void *iter);
void sim_buffer_region_ctor(void *br, void *tex, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5);
void sim_std_logic_error_ctor(void *self, const char *msg);
void sim_std_bad_array_new_length_ctor(void *self);
void sim_std_shared_weak_count_dtor(void *self);
void sim_shared_ptr_emplace_ctor(void *self);

extern id _dispatch_data_destructor_free;
extern uint32_t mach_task_self_;
extern id _os_log_default;
extern char __dso_handle;

__attribute__((visibility("hidden"))) extern dispatch_once_t g_globalCtxOnce;
__attribute__((visibility("hidden"))) extern void *g_globalCtx;
__attribute__((visibility("hidden"))) extern id g_simDevice;
__attribute__((visibility("hidden"))) extern uint64_t g_workerGuard;
__attribute__((visibility("hidden"))) extern char g_workerStorage[32];
__attribute__((visibility("hidden"))) extern char g_errorMsgBuf[4096];
__attribute__((visibility("hidden"))) extern const char *g_crashInfoStr;
__attribute__((visibility("hidden"))) extern const char s_globalCtxBlock[];
__attribute__((visibility("hidden"))) extern const char s_eventHandlerBlock[];
__attribute__((visibility("hidden"))) extern const char s_deserCtxStatic[];
}

/* ==================== MTLSimReplyAllocator (3/3 = 100%) ==================== */
@interface MTLSimReplyAllocator : NSObject {
    id _data;
}
- (void)dealloc;
- (void *)allocateOperationBytes:(size_t)len;
- (id)data;
@end

@implementation MTLSimReplyAllocator

- (void)dealloc {
    if (_data)
        dispatch_release(_data);
    [super dealloc];
}

- (void *)allocateOperationBytes:(size_t)len {
    void *buf = malloc_type_malloc(len, 0x043b9bacU);
    if (_data)
        dispatch_release(_data);
    _data = dispatch_data_create(buf, len, nil, _dispatch_data_destructor_free);
    return buf;
}

- (id)data {
    return _data;
}

@end

/* ==================== DeserializationContext (3/3 = 100%) ==================== */
@interface DeserializationContext : NSObject {
    id _deserializer;
}
- (instancetype)initWithDeserializer:(id)deser;
- (void)dealloc;
- (id)functionWithFunctionRef:(uint64_t)ref;
@end

@implementation DeserializationContext

- (instancetype)initWithDeserializer:(id)deser {
    self = [super init];
    _deserializer = objc_retain(deser);
    return self;
}

- (void)dealloc {
    objc_release(_deserializer);
    _deserializer = nil;
    [super dealloc];
}

- (id)functionWithFunctionRef:(uint64_t)ref {
    void *u;
    return objc_msgSend_functionWithRef(_deserializer, u, ref);
}

@end

struct SimGlobalHashTable {
    uint64_t ht[4];
    float maxLoad;
    uint32_t pad24;
    ~SimGlobalHashTable() noexcept;
};

/* ==================== MTLSimGlobalContext ==================== */
class MTLSimGlobalContext {
public:
    SimGlobalHashTable table;
    uint64_t dq[6];
    uint32_t nextId;
    uint32_t pad5c;
    id queue;

    MTLSimGlobalContext();
    ~MTLSimGlobalContext();
    static MTLSimGlobalContext *getGlobalContext();
};

MTLSimGlobalContext *MTLSimGlobalContext::getGlobalContext() {
    if (__builtin_expect(g_globalCtxOnce != -1, 0))
        sim_global_ctx_init_cold();
    return (MTLSimGlobalContext *)g_globalCtx;
}

MTLSimGlobalContext::MTLSimGlobalContext() {
    table.ht[0] = 0; table.ht[1] = 0; table.ht[2] = 0; table.ht[3] = 0;
    table.maxLoad = 1.0f;
    dq[0] = 0; dq[1] = 0; dq[2] = 0; dq[3] = 0; dq[4] = 0; dq[5] = 0;
    nextId = 1;
    queue = nil;
    queue = dispatch_queue_create("com.apple.MTLSimGlobalContext", nil);
}

MTLSimGlobalContext::~MTLSimGlobalContext() {
    dispatch_release(queue);
    sim_deque_dtor(&dq[0]);
}

/* ==================== MTLSimConnectionContext (4/4 = 100%) ==================== */
class MTLSimConnectionContext {
public:
    uint32_t pid;
    uint32_t pad4;
    id queue;
    void *appPtr;
    void *appCtrl;

    MTLSimConnectionContext();
    ~MTLSimConnectionContext();
    void init(uint32_t p);
};

MTLSimConnectionContext::MTLSimConnectionContext() {
    pid = 0;
    appPtr = nullptr;
    appCtrl = nullptr;
    queue = nil;
    id attr = dispatch_queue_attr_make_with_autorelease_frequency(nil, 1);
    queue = dispatch_queue_create("com.apple.MTLSimConnectionContext", attr);
}

MTLSimConnectionContext::~MTLSimConnectionContext() {
    dispatch_release(queue);
    if (appCtrl)
        sim_shared_weak_release_shared(appCtrl);
}

void MTLSimConnectionContext::init(uint32_t p) {
    pid = p;
}

/* ==================== MTLSimApplicationContext ==================== */
class MTLSimApplicationContext {
public:
    id deserializer;
    id device;
    uint32_t refId;

    MTLSimApplicationContext();
    ~MTLSimApplicationContext();
    uint64_t deviceFeatureProfile() const;
    id wait(id<OS_xpc_object> msg);
    id checkSomething(id<OS_xpc_object> msg);
    id deleteObject(id<OS_xpc_object> msg);
};

MTLSimApplicationContext::MTLSimApplicationContext() {
    refId = 0;
    device = sim_create_device_for_id(g_simDevice);
    sim_init_device(device);
    deserializer = sim_create_deserializer(device, 1);
}

uint64_t MTLSimApplicationContext::deviceFeatureProfile() const {
    return objc_msgSend_featureProfile(device);
}

id MTLSimApplicationContext::wait(id<OS_xpc_object> msg) {
    uint64_t secs = xpc_dictionary_get_uint64(msg, "seconds");
    if (secs) {
        uint32_t i = 1;
        do {
            sleep(1);
        } while (secs > i++);
    }
    return xpc_dictionary_create_reply(msg);
}

id MTLSimApplicationContext::checkSomething(id<OS_xpc_object> msg) {
    id reply = xpc_dictionary_create_reply(msg);
    xpc_dictionary_set_uint64(reply, "something", 0xc);
    return reply;
}

id MTLSimApplicationContext::deleteObject(id<OS_xpc_object> msg) {
    size_t len = 0;
    const void *data = xpc_dictionary_get_data(msg, "data", &len);
    void *u;
    objc_msgSend_deleteObject(deserializer, u, data, len);
    return nil;
}

/* ==================== MTLAsyncWorkerQueues (5/5 = 100%) ==================== */
class MTLAsyncWorkerQueues {
public:
    uint32_t lock;
    uint32_t pad4;
    id *beg;
    id *end;
    id *cap;

    static MTLAsyncWorkerQueues &singleton();
    id get_or_create();
    void recycle(id<OS_dispatch_queue> q);
    ~MTLAsyncWorkerQueues();
};

MTLAsyncWorkerQueues &MTLAsyncWorkerQueues::singleton() {
    if (__builtin_expect((__atomic_load_n((uint8_t *)&g_workerGuard, __ATOMIC_ACQUIRE) & 1) == 0, 0))
        sim_async_worker_cold();
    return *(MTLAsyncWorkerQueues *)g_workerStorage;
}

id MTLAsyncWorkerQueues::get_or_create() {
    os_unfair_lock_lock(&lock);
    id q = nil;
    if (beg != end) {
        q = *--end;
        os_unfair_lock_unlock(&lock);
        if (q)
            return q;
    } else {
        os_unfair_lock_unlock(&lock);
    }
    return dispatch_queue_create("com.apple.Metal.AsyncWorkerQueue", nil);
}

void MTLAsyncWorkerQueues::recycle(id<OS_dispatch_queue> q) {
    os_unfair_lock_lock(&lock);
    if (end >= cap) {
        sim_worker_vec_push_slow(&beg, (id *)&q);
    } else {
        *end++ = q;
    }
    os_unfair_lock_unlock(&lock);
}

MTLAsyncWorkerQueues::~MTLAsyncWorkerQueues() {
    if (beg) {
        end = beg;
        operator_delete_raw(beg);
    }
}

/* ==================== BufferRegionIterator (5/5 + Next/Delete) ==================== */
struct BufferRegion {
    uint8_t pad[0xd8];
    size_t size;
};

class BufferRegionIterator {
public:
    const BufferRegion *region;   /* +0x00 */
    void *src;                    /* +0x08 */
    uint64_t f10;                 /* +0x10 */
    uint64_t f18;                 /* +0x18 */
    uint64_t f20;                 /* +0x20 */
    void *dst;                    /* +0x28 */
    uint64_t f30;                 /* +0x30 */
    uint64_t f38;                 /* +0x38 */
    uint64_t f40;                 /* +0x40 */
    int64_t remaining;            /* +0x48 */

    BufferRegionIterator(const BufferRegion &r);
    bool valid() const;
    size_t getSize() const;
    void *getSrc() const;
    void *getDst() const;
};

BufferRegionIterator::BufferRegionIterator(const BufferRegion &r) {
    region = &r;
    f10 = 0;
    f30 = 0;
    remaining = 0;
}

bool BufferRegionIterator::valid() const {
    return remaining > 0;
}

size_t BufferRegionIterator::getSize() const {
    return region->size;
}

void *BufferRegionIterator::getSrc() const {
    return src;
}

void *BufferRegionIterator::getDst() const {
    return dst;
}

struct SimIteratorWrapper {
    void *curSrc;       /* +0x00 */
    void *curDst;       /* +0x08 */
    size_t curSize;     /* +0x10 */
    uint8_t pad[0x118 - 0x18];
    BufferRegionIterator iter;  /* +0x118 */
};

extern "C" {
bool NextIterator(SimIteratorWrapper *w) {
    sim_buffer_region_iter_next(&w->iter);
    w->curSrc = w->iter.src;
    w->curDst = w->iter.dst;
    w->curSize = w->iter.region->size;
    return w->iter.remaining > 0;
}

void DeleteIterator(void *p) {
    if (p)
        operator_delete_typed(p, 0x010e0c4041f282e4ULL);
}

void init_with_xpc_connection(id conn, id dev) {
    g_simDevice = dev;
    xpc_retain(conn);
    xpc_connection_set_event_handler(conn, s_eventHandlerBlock);
    xpc_connection_resume(conn);
}

void __init_with_xpc_connection_block_invoke(void *blk, id ev) {
    (void)blk;
    sim_handle_event_impl(ev);
}

void sim_global_ctx_block_invoke(void) {
    auto *ctx = (MTLSimGlobalContext *)operator_new_typed(0x68, 0x010a0c406ed7de96ULL);
    ctx->table.ht[0] = 0; ctx->table.ht[1] = 0; ctx->table.ht[2] = 0; ctx->table.ht[3] = 0;
    ctx->table.maxLoad = 1.0f;
    ctx->dq[0] = 0; ctx->dq[1] = 0; ctx->dq[2] = 0; ctx->dq[3] = 0; ctx->dq[4] = 0; ctx->dq[5] = 0;
    ctx->nextId = 1;
    id q = dispatch_queue_create("com.apple.MTLSimGlobalContext", nil);
    g_globalCtx = ctx;
    ctx->queue = q;
}

struct RelAppBlock {
    uint8_t pad[0x20];
    MTLSimGlobalContext *ctx;
    uint32_t appId;
};

void sim_release_app_block_invoke(RelAppBlock *blk) {
    MTLSimGlobalContext *ctx = blk->ctx;
    void *it = sim_hash_table_find(ctx, &blk->appId);
    if (it) {
        sim_hash_table_erase(ctx, it);
        sim_deque_push_back(&ctx->dq[0], &blk->appId);
    }
}

void sim_new_buffer_block_invoke(void *blk, void *addr, size_t len) {
    (void)blk;
    sim_munmap_helper(addr, len);
}

void sim_new_op_reply_block_invoke(const void *blk, uint64_t reply, uint64_t a2, uint64_t a3) {
    id deser = *(id *)*(void *const *)((const char *)blk + 0x20);
    void *u;
    objc_msgSend_newOpWithReply(deser, u, a2, a3, reply);
}

void sim_new_op_async_block_invoke(const void *blk, uint64_t a1, uint64_t a2) {
    id deser = *(id *)*(void *const *)((const char *)blk + 0x20);
    void *u;
    objc_msgSend_newOpAsync(deser, u, a1, a2);
}

void sim_new_iosurface_block_invoke(const void *blk, uint64_t a1, uint64_t a2, uint64_t a3) {
    id deser = *(id *)*(void *const *)((const char *)blk + 0x20);
    void *surf = *(void *const *)((const char *)blk + 0x28);
    void *u;
    objc_msgSend_newIOSurfaceTex(deser, u, surf, a2, a3, a1);
    CFRelease(*(void *const *)((const char *)blk + 0x28));
}

void sim_new_shared_event_hdl_block_invoke(const void *blk, uint64_t a1, uint64_t a2, uint64_t a3) {
    id hdl = *(id const *)((const char *)blk + 0x20);
    id deser = *(id *)*(void *const *)((const char *)blk + 0x28);
    uint32_t port = *(const uint32_t *)((const char *)blk + 0x30);
    void *u;
    objc_msgSend_newSharedEvent(deser, u, port, hdl, a2, a3, a1);
    mach_port_deallocate(mach_task_self_, *(const uint32_t *)((const char *)blk + 0x30));
}

void sim_new_shared_event_port_block_invoke(const void *blk, uint64_t a1, uint64_t a2, uint64_t a3) {
    id deser = *(id *)*(void *const *)((const char *)blk + 0x20);
    uint32_t port = *(const uint32_t *)((const char *)blk + 0x28);
    void *u;
    objc_msgSend_newSharedEvent(deser, u, port, nil, a2, a3, a1);
    mach_port_deallocate(mach_task_self_, *(const uint32_t *)((const char *)blk + 0x28));
}

void sim_notif_block_invoke_2(const void *blk, uint64_t val) {
    id dict = xpc_dictionary_create(nullptr, nullptr, 0);
    xpc_dictionary_set_uint64(dict, "eventType", 0x10);
    xpc_dictionary_set_uint64(dict, "listener", (uint32_t)val);
    xpc_connection_send_message(*(id const *)((const char *)blk + 0x20), dict);
    xpc_release(dict);
}

void sim_new_function_block_invoke(const void *blk, uint64_t a1, uint64_t a2, uint64_t a3) {
    id lib = *(id const *)((const char *)blk + 0x20);
    id deser = *(id *)*(void *const *)((const char *)blk + 0x28);
    void *u;
    objc_msgSend_newFunction(deser, u, lib, a2, a3, s_deserCtxStatic, a1);
    dispatch_release(*(id const *)((const char *)blk + 0x20));
}

[[noreturn]] void __clang_call_terminate(void *ex) {
    __cxa_begin_catch(ex);
    _ZSt9terminatev();
}

void __destroy_helper_block_e8_32r(const void *src) {
    _Block_object_dispose(*(void *const *)((const char *)src + 0x20), 8);
}

void __destroy_helper_block_e8_32o(const void *src) {
    _Block_object_dispose(*(void *const *)((const char *)src + 0x20), 3);
}

using u128_vec __attribute__((vector_size(16))) = uint64_t;

void sim_byref_copy_30(void *dst, void *src) {
    *(u128_vec *)((char *)dst + 0x30) = *(const u128_vec *)((const char *)src + 0x30);
    *(uint64_t *)((char *)src + 0x30) = 0;
    *(uint64_t *)((char *)src + 0x38) = 0;
}

void sim_byref_dispose_30(const void *src) {
    void *ctrl = *(void *const *)((const char *)src + 0x38);
    if (ctrl)
        sim_shared_weak_release_shared(ctrl);
}

void sim_byref_dispose_obj(const void *src) {
    _Block_object_dispose(*(void *const *)((const char *)src + 0x28), 0x83);
}

void __copy_helper_block_e8_32o40r48r(void *dst, const void *src) {
    _Block_object_assign((char *)dst + 0x20, *(void *const *)((const char *)src + 0x20), 3);
    _Block_object_assign((char *)dst + 0x28, *(void *const *)((const char *)src + 0x28), 8);
    _Block_object_assign((char *)dst + 0x30, *(void *const *)((const char *)src + 0x30), 8);
}

void __destroy_helper_block_e8_32o40r48r(const void *src) {
    _Block_object_dispose(*(void *const *)((const char *)src + 0x30), 8);
    _Block_object_dispose(*(void *const *)((const char *)src + 0x28), 8);
    _Block_object_dispose(*(void *const *)((const char *)src + 0x20), 3);
}

void __copy_helper_block_e8_32o40o48o56o(void *dst, const void *src) {
    _Block_object_assign((char *)dst + 0x20, *(void *const *)((const char *)src + 0x20), 3);
    _Block_object_assign((char *)dst + 0x28, *(void *const *)((const char *)src + 0x28), 3);
    _Block_object_assign((char *)dst + 0x30, *(void *const *)((const char *)src + 0x30), 3);
    _Block_object_assign((char *)dst + 0x38, *(void *const *)((const char *)src + 0x38), 3);
}

void __destroy_helper_block_e8_32o40o48o56o(const void *src) {
    _Block_object_dispose(*(void *const *)((const char *)src + 0x38), 3);
    _Block_object_dispose(*(void *const *)((const char *)src + 0x30), 3);
    _Block_object_dispose(*(void *const *)((const char *)src + 0x28), 3);
    _Block_object_dispose(*(void *const *)((const char *)src + 0x20), 3);
}

__attribute__((noinline))
void OUTLINED_FUNCTION_0(void) {
    dispatch_once(&g_globalCtxOnce, s_globalCtxBlock);
}

void sim_handle_event_cold1(void) {
    OUTLINED_FUNCTION_0();
}

void sim_worker_singleton_cold1(void) {
    if (__cxa_guard_acquire(&g_workerGuard)) {
        auto *w = (MTLAsyncWorkerQueues *)g_workerStorage;
        w->lock = 0;
        w->end = nullptr;
        w->cap = nullptr;
        w->beg = nullptr;
        __cxa_atexit([](void *p) { ((MTLAsyncWorkerQueues *)p)->~MTLAsyncWorkerQueues(); }, w, &__dso_handle);
        __cxa_guard_release(&g_workerGuard);
    }
}

[[noreturn]] void sim_cpu_error(const char *msg) {
    (void)msg;
    if (os_log_type_enabled(_os_log_default, 0x10)) {
        struct __attribute__((packed)) {
            uint32_t hdr;
            const char *str;
        } buf = { 0x08200102U, g_errorMsgBuf };
        _os_log_error_impl(&__dso_handle, _os_log_default, 0x10, "%{public}s", &buf, 0xc);
    }
    abort_with_reason(0x15, 0x64, g_errorMsgBuf, 0);
}

[[noreturn]] void sim_gpu_error(const char *msg) {
    (void)msg;
    if (os_log_type_enabled(_os_log_default, 0x10)) {
        struct __attribute__((packed)) {
            uint32_t hdr;
            const char *str;
        } buf = { 0x08200102U, g_errorMsgBuf };
        _os_log_error_impl(&__dso_handle, _os_log_default, 0x10, "%{public}s", &buf, 0xc);
    }
    abort_with_reason(0x15, 0x65, g_errorMsgBuf, 0);
}

}

/* ==================== libc++ helpers in MTLSimImplementation ==================== */
struct SplitBuf {
    uint32_t **first;
    uint32_t **begin;
    uint32_t **end;
    uint32_t **cap;
    ~SplitBuf();
};

SplitBuf::~SplitBuf() {
    uint32_t **b = begin;
    uint32_t **e = end;
    if (b != e) {
        size_t diff = ((size_t)((char *)b - (char *)e) + 7) & ~7ULL;
        end = (uint32_t **)((char *)e + diff);
    }
    if (first)
        operator_delete_raw(first);
}

struct HashNode {
    HashNode *next;
    uint64_t hash;
    uint32_t key;
    uint32_t pad14;
    void *ptr;
    void *ctrl;
};

struct HashTable {
    void **buckets;
    size_t bucketCount;
    HashNode *firstNode;
    size_t size;
    ~HashTable();
};

HashTable::~HashTable() {
    HashNode *cur = firstNode;
    while (cur) {
        HashNode *nxt = cur->next;
        if (cur->ctrl)
            sim_shared_weak_release_weak(cur->ctrl);
        operator_delete_raw(cur);
        cur = nxt;
    }
    void **b = buckets;
    buckets = nullptr;
    if (b)
        operator_delete_raw(b);
}

extern "C" {

struct HashNodeDeleter {
    void *alloc;
    bool valueConstructed;
};

void sim_hash_node_dtor_impl(HashNodeDeleter *d, HashNode *node) {
    if (d->valueConstructed) {
        if (node->ctrl)
            sim_shared_weak_release_weak(node->ctrl);
    }
    if (node)
        operator_delete_raw(node);
}

struct DequeU32 {
    uint32_t **first;
    uint32_t **begin;
    uint32_t **end;
    uint32_t **cap;
    size_t start;
    size_t count;
};

bool sim_deque_maybe_remove_back_spare(DequeU32 *dq, bool keep_one) {
    uint32_t **b = dq->begin;
    uint32_t **e = dq->end;
    size_t cap_elems = (e == b) ? 0 : (((size_t)((char *)e - (char *)b) << 7) - 1);
    size_t back_spare = cap_elems - (dq->start + dq->count);
    size_t threshold = keep_one ? 0x800 : 0x400;
    if (back_spare < threshold)
        return false;
    operator_delete_raw(e[-1]);
    dq->end = dq->end - 1;
    return true;
}

void sim_deque_push_back_impl(DequeU32 *dq, const uint32_t *val) {
    uint32_t **b = dq->begin;
    uint32_t **e = dq->end;
    size_t cap_elems = (e == b) ? 0 : (((size_t)((char *)e - (char *)b) << 7) - 1);
    if (cap_elems == dq->start + dq->count)
        sim_deque_add_back_cap(dq);
    uint32_t **blocks = dq->begin;
    size_t idx = dq->start + dq->count;
    blocks[idx >> 10][idx & 0x3ff] = *val;
    dq->count = dq->count + 1;
}

struct VecChar {
    char *beg;
    char *end;
    char *cap;
};

[[noreturn]] void sim_vec_char_throw_len_impl(void);
[[noreturn]] void sim_throw_len_err(const char *msg);
[[noreturn]] void sim_throw_bad_arr_new_len(void);

void sim_vec_char_vallocate(VecChar *v, size_t n) {
    if ((int64_t)n < 0)
        sim_vec_char_throw_len_impl();
    char *p = (char *)operator_new_typed(n, 0x01000c0077774924ULL);
    v->beg = p;
    v->end = p;
    v->cap = p + n;
}

VecChar *sim_vec_char_ctor(VecChar *v, size_t n) {
    v->beg = nullptr;
    v->end = nullptr;
    v->cap = nullptr;
    if (n) {
        sim_vec_char_vallocate(v, n);
        char *dst = v->end;
        char *new_end = dst + n;
        bzero(dst, n);
        v->end = new_end;
    }
    return v;
}

struct AllocRes {
    void *ptr;
    size_t count;
};

AllocRes sim_alloc_at_least_queue(void *alloc, size_t n) {
    (void)alloc;
    if (n > 0x1fffffffffffffffULL)
        sim_throw_bad_arr_new_len();
    return { operator_new_typed(n << 3, 0x00080c00b8603338ULL), n };
}

AllocRes sim_alloc_at_least_u32ptr(void *alloc, size_t n) {
    (void)alloc;
    if (n > 0x1fffffffffffffffULL)
        sim_throw_bad_arr_new_len();
    return { operator_new_typed(n << 3, 0x00010c00436913f5ULL), n };
}

}

struct SharedPtrOut {
    void *ptr;
    void *ctrl;
    ~SharedPtrOut();
};

extern "C" {
SharedPtrOut sim_allocate_shared_app(void *alloc) {
    (void)alloc;
    char *mem = (char *)operator_new_typed(0x30, 0x01081c00ed926357ULL);
    sim_shared_ptr_emplace_ctor(mem);
    SharedPtrOut out;
    out.ptr = mem + 0x18;
    out.ctrl = mem;
    return out;
}

void sim_emplace_on_zero_shared(char *self) {
    ((MTLSimApplicationContext *)(self + 0x18))->~MTLSimApplicationContext();
}

void sim_emplace_on_zero_shared_weak(void *self) {
    operator_delete_raw(self);
}

[[noreturn]] void sim_vec_char_throw_len_body(void) {
    sim_throw_len_err("vector");
}
}
