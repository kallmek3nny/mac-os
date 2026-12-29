/* Instruction-matching decompilation of 26B131-arm64e MetalMetrics.framework
 * service lifecycle, listener registration, singleton dispatch, and per-frame dispatch
 * (7 exact functions + 2 @synchronized fast-enumeration near-matches).
 */

#define nil ((id)0)
typedef unsigned long NSUInteger;
typedef long long dispatch_once_t;
typedef struct objc_super { id receiver; Class super_class; } objc_super;
typedef id (*IMP_fn)(id, SEL);

typedef struct {
    NSUInteger state;
    id *itemsPtr;
    NSUInteger *mutationsPtr;
    NSUInteger extra[5];
} NSFastEnumerationState;

__attribute__((objc_root_class))
@interface NSObject { Class isa; }
@end

__attribute__((nothrow)) extern id objc_retain(id obj);
__attribute__((nothrow)) extern void objc_release(id obj);
__attribute__((nothrow)) extern id objc_alloc(Class cls);
__attribute__((nothrow)) extern id objc_opt_new(Class cls);
__attribute__((nothrow)) extern id objc_storeWeak(id *loc, id obj);
__attribute__((nothrow)) extern void objc_storeStrong(id *loc, id obj);
__attribute__((nothrow)) extern id objc_loadWeakRetained(id *loc);
__attribute__((nothrow)) extern id objc_retainAutoreleasedReturnValue(id obj);
__attribute__((nothrow)) extern id objc_retainAutoreleaseReturnValue(id obj);
__attribute__((nothrow)) extern int objc_sync_enter(id obj);
__attribute__((nothrow)) extern int objc_sync_exit(id obj);
__attribute__((cold)) extern void dispatch_once(dispatch_once_t *pred, const void *block);

extern id objc_msgSendSuper2(struct objc_super *sup, SEL op);
extern void objc_enumerationMutation(id obj);
extern SEL NSSelectorFromString(id str);
extern Class NSClassFromString(id str);
extern const void *objc_msgSend_bytes(id bundle);
extern IMP_fn objc_msgSend_methodForSelector(id obj, void *sel_unused, SEL s);
extern void objc_msgSend_setDelegate(id obj, void *sel_unused, id del);
extern void objc_msgSend_setTargetLayer(id obj, void *sel_unused, id layer);
extern id objc_msgSend_init_layer(id obj, void *sel_unused, id listener, id layer);
extern void objc_msgSend_addObject(id arr, void *sel_unused, id obj);
extern void objc_msgSend_removeObject(id arr, void *sel_unused, id obj);
extern id objc_msgSend_initWithBundle(id obj, void *sel_unused, id bundle);
extern id objc_msgSend_listener(id obj);
extern id objc_msgSend_layer(id obj);
extern void objc_msgSend_metricsUpdated(id listener, void *sel_unused, id layer, id metrics);
extern NSUInteger objc_msgSend_countByEnumerating(id arr, void *sel_unused, NSFastEnumerationState *st, id *buf, NSUInteger len);

__attribute__((visibility("hidden"))) extern Class s_listenerSuperClass;
__attribute__((visibility("hidden"))) extern Class s_serviceSuperClass;
__attribute__((visibility("hidden"))) extern Class s_perFrameSuperClass;
__attribute__((visibility("hidden"))) extern Class s_mutableArrayClass;
__attribute__((visibility("hidden"))) extern Class s_serviceClassRef;
__attribute__((visibility("hidden"))) extern Class s_listenerObjClass;
__attribute__((visibility("hidden"))) extern Class s_perFrameObjClass;
__attribute__((visibility("hidden"))) extern SEL s_selInit;

static const unsigned long s_blockLiteral[4] = {0};
static const char s_selNameStr[32] = "sharedService";
static const char s_clsNameStr[32] = "MTLMetricsServiceInternal";
static dispatch_once_t s_once;
static id s_shared;
static id s_internalService;

static inline void ensureInternalService(void) {
    void *unused_sel;
    if (!s_internalService) {
        SEL sel = NSSelectorFromString((id)s_selNameStr);
        Class cls = NSClassFromString((id)s_clsNameStr);
        if (cls) {
            IMP_fn imp = objc_msgSend_methodForSelector((id)cls, unused_sel, sel);
            id svc = objc_retainAutoreleasedReturnValue(imp((id)cls, sel));
            id old = s_internalService;
            s_internalService = svc;
            objc_release(old);
        }
    }
}

@interface MTLMetricsMetricListenerObject : NSObject {
    id _listener;
    id _layer;
}
- (instancetype)init:(id)listener layer:(id)layer;
@end

@implementation MTLMetricsMetricListenerObject
- (instancetype)init:(id)listener layer:(id)layer {
    id r1 = objc_retain(listener);
    id r2 = objc_retain(layer);
    struct objc_super sup = { self, s_listenerSuperClass };
    id obj = objc_msgSendSuper2(&sup, s_selInit);
    if (obj) {
        objc_storeWeak((id *)((char *)obj + 8), r1);
        objc_storeWeak((id *)((char *)obj + 16), r2);
    }
    objc_release(r2);
    objc_release(r1);
    return obj;
}
@end

@interface MTLMetricsService_Impl : NSObject {
    id _listeners;
    id _targetLayer;
}
+ (instancetype)sharedService;
- (instancetype)init;
- (void)setTargetLayer:(id)layer;
- (void)registerPerFrameMetricsListener:(id)listener;
- (void)removePerFrameMetricsListener:(id)listener;
- (void)metricsUpdatedForLayer:(id)layer metrics:(id)metrics;
@end

@implementation MTLMetricsService_Impl

+ (instancetype)sharedService {
    if (__builtin_expect(s_once != -1, 0))
        dispatch_once(&s_once, s_blockLiteral);
    return objc_retainAutoreleaseReturnValue(s_shared);
}

- (instancetype)init {
    void *unused_sel;
    struct objc_super sup = { self, s_serviceSuperClass };
    MTLMetricsService_Impl *obj = objc_msgSendSuper2(&sup, s_selInit);
    if (obj) {
        id arr = objc_opt_new(s_mutableArrayClass);
        id old = obj->_listeners;
        obj->_listeners = arr;
        objc_release(old);
        ensureInternalService();
        objc_msgSend_setDelegate(s_internalService, unused_sel, obj);
    }
    return obj;
}

- (void)setTargetLayer:(id)layer {
    void *unused_sel;
    id r = objc_retain(layer);
    objc_storeWeak(&self->_targetLayer, r);
    ensureInternalService();
    objc_msgSend_setTargetLayer(s_internalService, unused_sel, r);
    objc_release(r);
}

- (void)registerPerFrameMetricsListener:(id)listener {
    void *unused_sel;
    id r = objc_retain(listener);
    MTLMetricsService_Impl *lock = objc_retain(self);
    @synchronized (lock) {
        id alloc = objc_alloc(s_listenerObjClass);
        id layer = objc_loadWeakRetained(&lock->_targetLayer);
        id obj = objc_msgSend_init_layer(alloc, unused_sel, r, layer);
        objc_release(layer);
        objc_msgSend_addObject(lock->_listeners, unused_sel, obj);
        objc_release(obj);
    }
    objc_release(lock);
    objc_release(r);
}

- (void)removePerFrameMetricsListener:(id)listener {
    void *unused_sel;
    id r = objc_retain(listener);
    MTLMetricsService_Impl *lock = objc_retain(self);
    @synchronized (lock) {
        NSFastEnumerationState st = {0};
        id stackbuf[16];
        id arr = objc_retain(lock->_listeners);
        NSUInteger cnt = objc_msgSend_countByEnumerating(arr, unused_sel, &st, stackbuf, 16);
        if (cnt) {
            NSUInteger mut = *st.mutationsPtr;
            do {
                for (NSUInteger i = 0; i < cnt; ++i) {
                    if (*st.mutationsPtr != mut)
                        objc_enumerationMutation(arr);
                    id item = st.itemsPtr[i];
                    id cur = objc_retainAutoreleasedReturnValue(objc_msgSend_listener(item));
                    _Bool eq = (cur == r);
                    objc_release(cur);
                    if (eq) {
                        objc_msgSend_removeObject(lock->_listeners, unused_sel, item);
                        goto done;
                    }
                }
                cnt = objc_msgSend_countByEnumerating(arr, unused_sel, &st, stackbuf, 16);
            } while (cnt);
        }
    done:
        objc_release(arr);
    }
    objc_release(lock);
    objc_release(r);
}

- (void)metricsUpdatedForLayer:(id)layer metrics:(id)metrics {
    void *unused_sel;
    id m = objc_retain(metrics);
    MTLMetricsService_Impl *lock = objc_retain(self);
    @synchronized (lock) {
        id pf = objc_msgSend_initWithBundle(objc_alloc(s_perFrameObjClass), unused_sel, m);
        NSFastEnumerationState st = {0};
        id stackbuf[16];
        id arr = objc_retain(lock->_listeners);
        NSUInteger cnt = objc_msgSend_countByEnumerating(arr, unused_sel, &st, stackbuf, 16);
        if (cnt) {
            NSUInteger mut = *st.mutationsPtr;
            do {
                for (NSUInteger i = 0; i < cnt; ++i) {
                    if (*st.mutationsPtr != mut)
                        objc_enumerationMutation(arr);
                    id item = st.itemsPtr[i];
                    id l1 = objc_retainAutoreleasedReturnValue(objc_msgSend_layer(item));
                    objc_release(l1);
                    if (l1) {
                        id l2 = objc_retainAutoreleasedReturnValue(objc_msgSend_layer(item));
                        objc_release(l2);
                        if (l2 == layer) {
                            id lsn = objc_retainAutoreleasedReturnValue(objc_msgSend_listener(item));
                            id lay = objc_retainAutoreleasedReturnValue(objc_msgSend_layer(item));
                            objc_msgSend_metricsUpdated(lsn, unused_sel, lay, pf);
                            objc_release(lay);
                            objc_release(lsn);
                        }
                    }
                }
                cnt = objc_msgSend_countByEnumerating(arr, unused_sel, &st, stackbuf, 16);
            } while (cnt);
        }
        objc_release(arr);
        objc_release(pf);
    }
    objc_release(lock);
    objc_release(m);
}

@end

void __39__MTLMetricsService_Impl_sharedService__block_invoke(void) {
    id obj = objc_opt_new(s_serviceClassRef);
    id old = s_shared;
    s_shared = obj;
    objc_release(old);
}

@interface MTLMetricsPerFrameMetrics_Impl : NSObject {
    id _bundle;
}
- (instancetype)initWithBundle:(id)bundle;
@end

@implementation MTLMetricsPerFrameMetrics_Impl
- (instancetype)initWithBundle:(id)bundle {
    id b = objc_retain(bundle);
    id ret;
    if (b && objc_msgSend_bytes(b)) {
        struct objc_super sup = { self, s_perFrameSuperClass };
        self = objc_msgSendSuper2(&sup, s_selInit);
        if (self)
            objc_storeStrong((id *)((char *)self + 8), bundle);
        self = objc_retain(self);
        ret = self;
    } else {
        ret = nil;
    }
    objc_release(b);
    objc_release(self);
    return ret;
}
@end
