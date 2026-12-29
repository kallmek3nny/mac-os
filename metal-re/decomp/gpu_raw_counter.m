/* Instruction-matching decompilation of 26B131-arm64e GPURawCounter.framework
 * (76 of 79 functions in the shipping framework: C API entrypoints, dispatch blocks,
 * _GPURawCounter, GPURawCounterSelect, _GPURawCounterSourceTrigger,
 * GPURawCounterSourceTriggerSelect, _GPURawCounterSource, and _GPURawCounterSourceGroup).
 */

#define nil ((id)0)
typedef unsigned int uint32_t;
typedef unsigned long size_t;
typedef unsigned long NSUInteger;
typedef long long dispatch_once_t;
typedef _Bool BOOL;
typedef struct objc_super { id receiver; Class super_class; } objc_super;

__attribute__((objc_root_class))
@interface NSObject {
    Class isa;
}
@end

extern void NSLog(id fmt, ...);
extern void *dispatch_queue_create(const char *label, void *attr);
extern void dispatch_sync(void *queue, const void *block);
extern void dispatch_once(dispatch_once_t *pred, const void *block);
extern void IOObjectRelease(uint32_t obj);

extern id objc_alloc(Class cls);
extern id objc_autorelease(id obj);
extern id objc_opt_new(Class cls);
extern void objc_release(id obj);
extern id objc_msgSendSuper2(struct objc_super *sup, SEL op);
extern id objc_getProperty(id self, SEL _cmd, long offset, BOOL atomic);
extern void objc_setProperty_atomic_copy(id self, SEL _cmd, id newValue, long offset);

/* Apple arm64e selector stubs (x1 is populated inside the stub). */
extern id objc_msgSend_copy(id obj);
extern id objc_msgSend_description(id obj);
extern id objc_msgSend_stringWithFormat(Class cls, void *sel_unused, id fmt, ...);
extern id objc_msgSend_initWithArray(id obj, void *sel_unused, id arr);
extern id objc_msgSend_initWithName_options(id obj, void *sel_unused, id name, id opts);
extern void objc_msgSend_doesNotRecognizeSelector(id obj, void *sel_unused, SEL s);
extern BOOL objc_msgSend_setEnabled(id obj, void *sel_unused, BOOL enabled);
extern BOOL objc_msgSend_requestTriggers(id obj, void *sel_unused, id triggers, NSUInteger *firstErr);
extern BOOL objc_msgSend_requestCounters(id obj, void *sel_unused, id counters, NSUInteger *firstErr);
extern BOOL objc_msgSend_ringBufferInfo(id obj, void *sel_unused, uint32_t idx, void **base, size_t *size, size_t *dataOff, size_t *dataSize);
extern BOOL objc_msgSend_drainRingBuffer(id obj, void *sel_unused, uint32_t idx, size_t dataSize);
extern BOOL objc_msgSend_postProcessRawData(id obj, void *sel_unused, void *src, size_t srcSize, size_t *srcRead, void *out, size_t outSize, size_t *outWritten, BOOL isLast);
extern BOOL objc_msgSend_postProcessRingBufferSource(id obj, void *sel_unused, void *src, size_t srcSize, size_t *srcRead, size_t srcWrite, void *out, size_t outSize, size_t *outRead, size_t *outWrite, BOOL isLast);
extern BOOL objc_msgSend_postProcessRingBufferIndex(id obj, void *sel_unused, uint32_t idx, void *src, size_t srcSize, size_t *srcRead, size_t srcWrite, void *out, size_t outSize, size_t *outRead, size_t *outWrite, BOOL isLast);
extern BOOL objc_msgSend_pollCounters(id obj, void *sel_unused, uint32_t idx, id block);
extern BOOL objc_msgSend_startSampling(id obj);
extern BOOL objc_msgSend_stopSampling(id obj);

extern id GRCCopyAllCounterSourceGroupWithError(id *outError);

__attribute__((visibility("hidden"))) extern Class s_superRawCounter;
__attribute__((visibility("hidden"))) extern Class s_superSelect;
__attribute__((visibility("hidden"))) extern Class s_superTrigger;
__attribute__((visibility("hidden"))) extern Class s_superTriggerSelect;
__attribute__((visibility("hidden"))) extern Class s_superSource;
__attribute__((visibility("hidden"))) extern Class s_superSourceGroup;
__attribute__((visibility("hidden"))) extern Class s_clsSelect;
__attribute__((visibility("hidden"))) extern Class s_clsTriggerSelect;
__attribute__((visibility("hidden"))) extern Class s_clsNSArray;
__attribute__((visibility("hidden"))) extern Class s_clsNSString;
__attribute__((visibility("hidden"))) extern SEL s_selInit;
__attribute__((visibility("hidden"))) extern SEL s_selDealloc;

static const char s_nslog_fmt[32] = "Error: %@";
static const char s_desc_fmt[32] = "name = %@, options = %@";
static const unsigned long s_release_block[4] = {0};
static const unsigned long s_once_block[4] = {0};
static dispatch_once_t s_dispatch_once_token;
static void *copyAllCounterSourceDispatchQueue;
__attribute__((visibility("hidden"))) extern id allSourceManagers;

id GRCCopyAllCounterSourceGroup(void) {
    id err = nil;
    id ret = GRCCopyAllCounterSourceGroupWithError(&err);
    if (err)
        NSLog((id)s_nslog_fmt, err);
    return ret;
}

void __GRCCopyAllCounterSourceGroupWithError_block_invoke(void) {
    copyAllCounterSourceDispatchQueue =
        dispatch_queue_create("com.GPURawCounter.CopyAllCounterSourceDispatchQueue", (void *)0);
}

void GRCReleaseAllCounterSourceGroup(void) {
    if (copyAllCounterSourceDispatchQueue)
        dispatch_sync(copyAllCounterSourceDispatchQueue, s_release_block);
}

void __GRCReleaseAllCounterSourceGroup_block_invoke(void) {
    objc_release(allSourceManagers);
    allSourceManagers = nil;
}

void GRCCopyAllCounterSourceGroupWithError_cold_1(void) {
    dispatch_once(&s_dispatch_once_token, s_once_block);
}

/* ========================================================================= */
/* _GPURawCounter                                                            */
/* ========================================================================= */
@interface _GPURawCounter : NSObject {
    id _name;
    id _description;
    NSUInteger _counterValueType;
    id _subEventList;
}
- (instancetype)initWithName:(id)name description:(id)desc valueType:(NSUInteger)vt;
- (instancetype)initWithName:(id)name description:(id)desc valueType:(NSUInteger)vt subEventList:(id)list;
- (void)dealloc;
- (id)name;
- (id)description;
- (NSUInteger)counterValueType;
- (id)subEventList;
@end

@implementation _GPURawCounter
- (instancetype)initWithName:(id)name description:(id)desc valueType:(NSUInteger)vt {
    struct objc_super sup = { self, s_superRawCounter };
    _GPURawCounter *obj = objc_msgSendSuper2(&sup, s_selInit);
    if (obj) {
        obj->_name = objc_msgSend_copy(name);
        obj->_description = objc_msgSend_copy(desc);
        obj->_counterValueType = vt;
        obj->_subEventList = nil;
    }
    return obj;
}
- (instancetype)initWithName:(id)name description:(id)desc valueType:(NSUInteger)vt subEventList:(id)list {
    void *unused_sel;
    struct objc_super sup = { self, s_superRawCounter };
    _GPURawCounter *obj = objc_msgSendSuper2(&sup, s_selInit);
    if (obj) {
        obj->_name = objc_msgSend_copy(name);
        obj->_description = objc_msgSend_copy(desc);
        obj->_counterValueType = vt;
        obj->_subEventList = nil;
        if (list)
            obj->_subEventList = objc_msgSend_initWithArray(objc_alloc(s_clsNSArray), unused_sel, list);
    }
    return obj;
}
- (void)dealloc {
    objc_release(_name);
    objc_release(_description);
    objc_release(_subEventList);
    struct objc_super sup = { self, s_superRawCounter };
    objc_msgSendSuper2(&sup, s_selDealloc);
}
- (id)name { return objc_getProperty(self, _cmd, 8, 1); }
- (id)description { return objc_getProperty(self, _cmd, 16, 1); }
- (NSUInteger)counterValueType { return _counterValueType; }
- (id)subEventList { return objc_getProperty(self, _cmd, 32, 1); }
@end

/* ========================================================================= */
/* GPURawCounterSelect                                                       */
/* ========================================================================= */
@interface GPURawCounterSelect : NSObject {
    id _name;
    id _options;
}
- (instancetype)initWithName:(id)name options:(id)options;
- (void)dealloc;
+ (instancetype)selectWithName:(id)name options:(id)options;
- (id)description;
- (id)name;
- (id)options;
@end

@implementation GPURawCounterSelect
- (instancetype)initWithName:(id)name options:(id)options {
    struct objc_super sup = { self, s_superSelect };
    GPURawCounterSelect *obj = objc_msgSendSuper2(&sup, s_selInit);
    if (obj) {
        obj->_name = objc_msgSend_copy(name);
        obj->_options = objc_msgSend_copy(options);
    }
    return obj;
}
- (void)dealloc {
    objc_release(_name);
    objc_release(_options);
    struct objc_super sup = { self, s_superSelect };
    objc_msgSendSuper2(&sup, s_selDealloc);
}
+ (instancetype)selectWithName:(id)name options:(id)options {
    void *unused_sel;
    id alloc = objc_alloc(s_clsSelect);
    id obj = objc_msgSend_initWithName_options(alloc, unused_sel, name, options);
    return objc_autorelease(obj);
}
- (id)description {
    void *unused_sel;
    return objc_msgSend_stringWithFormat(s_clsNSString, unused_sel, (id)s_desc_fmt, _name, objc_msgSend_description(_options));
}
- (id)name { return objc_getProperty(self, _cmd, 8, 1); }
- (id)options { return objc_getProperty(self, _cmd, 16, 1); }
@end

/* ========================================================================= */
/* _GPURawCounterSourceTrigger                                               */
/* ========================================================================= */
@interface _GPURawCounterSourceTrigger : NSObject {
    id _name;
    id _description;
    id _options;
}
- (instancetype)initWithName:(id)name description:(id)desc options:(id)options;
- (void)dealloc;
- (id)name;
- (id)description;
- (id)options;
@end

@implementation _GPURawCounterSourceTrigger
- (instancetype)initWithName:(id)name description:(id)desc options:(id)options {
    struct objc_super sup = { self, s_superTrigger };
    _GPURawCounterSourceTrigger *obj = objc_msgSendSuper2(&sup, s_selInit);
    if (obj) {
        obj->_name = objc_msgSend_copy(name);
        obj->_description = objc_msgSend_copy(desc);
        obj->_options = objc_msgSend_copy(options);
    }
    return obj;
}
- (void)dealloc {
    objc_release(_name);
    objc_release(_description);
    objc_release(_options);
    struct objc_super sup = { self, s_superTrigger };
    objc_msgSendSuper2(&sup, s_selDealloc);
}
- (id)name { return objc_getProperty(self, _cmd, 8, 1); }
- (id)description { return objc_getProperty(self, _cmd, 16, 1); }
- (id)options { return objc_getProperty(self, _cmd, 24, 1); }
@end

/* ========================================================================= */
/* GPURawCounterSourceTriggerSelect                                          */
/* ========================================================================= */
@interface GPURawCounterSourceTriggerSelect : NSObject {
    id _name;
    id _options;
}
- (instancetype)initWithName:(id)name options:(id)options;
- (void)dealloc;
+ (instancetype)selectWithName:(id)name options:(id)options;
- (id)description;
- (id)name;
- (id)options;
@end

@implementation GPURawCounterSourceTriggerSelect
- (instancetype)initWithName:(id)name options:(id)options {
    struct objc_super sup = { self, s_superTriggerSelect };
    GPURawCounterSourceTriggerSelect *obj = objc_msgSendSuper2(&sup, s_selInit);
    if (obj) {
        obj->_name = objc_msgSend_copy(name);
        obj->_options = objc_msgSend_copy(options);
    }
    return obj;
}
- (void)dealloc {
    objc_release(_name);
    objc_release(_options);
    struct objc_super sup = { self, s_superTriggerSelect };
    objc_msgSendSuper2(&sup, s_selDealloc);
}
+ (instancetype)selectWithName:(id)name options:(id)options {
    void *unused_sel;
    id alloc = objc_alloc(s_clsTriggerSelect);
    id obj = objc_msgSend_initWithName_options(alloc, unused_sel, name, options);
    return objc_autorelease(obj);
}
- (id)description {
    void *unused_sel;
    return objc_msgSend_stringWithFormat(s_clsNSString, unused_sel, (id)s_desc_fmt, _name, objc_msgSend_description(_options));
}
- (id)name { return objc_getProperty(self, _cmd, 8, 1); }
- (id)options { return objc_getProperty(self, _cmd, 16, 1); }
@end

/* ========================================================================= */
/* _GPURawCounterSource                                                      */
/* ========================================================================= */
@interface _GPURawCounterSource : NSObject {
    id _name;
    id _sourceGroup;
    id _options;
    id _features;
}
- (instancetype)initWithSourceGroup:(id)group name:(id)name;
- (void)dealloc;
- (BOOL)setEnabled:(BOOL)enabled;
- (BOOL)setEnabled:(BOOL)enabled error:(id *)err;
- (BOOL)isEnabled;
- (id)availableTriggers;
- (id)selectedTriggers;
- (BOOL)requestTriggers:(id)triggers firstErrorIndex:(NSUInteger *)idx;
- (BOOL)requestTriggers:(id)triggers firstErrorIndex:(NSUInteger *)idx error:(id *)err;
- (id)availableCounters;
- (id)selectedCounters;
- (BOOL)requestCounters:(id)counters firstErrorIndex:(NSUInteger *)idx;
- (BOOL)requestCounters:(id)counters firstErrorIndex:(NSUInteger *)idx error:(id *)err;
- (uint32_t)ringBufferNum;
- (BOOL)ringBufferInfoAtIndex:(uint32_t)idx base:(void **)base size:(size_t *)size dataOffset:(size_t *)off dataSize:(size_t *)dsz;
- (BOOL)ringBufferInfoAtIndex:(uint32_t)idx base:(void **)base size:(size_t *)size dataOffset:(size_t *)off dataSize:(size_t *)dsz error:(id *)err;
- (BOOL)drainRingBufferAtIndex:(uint32_t)idx dataSize:(size_t)dsz;
- (BOOL)drainRingBufferAtIndex:(uint32_t)idx dataSize:(size_t)dsz error:(id *)err;
- (void)flushRingBuffers;
- (void)resetRawDataPostProcessor;
- (BOOL)postProcessRawDataWithSource:(void *)src sourceSize:(size_t)ssz sourceRead:(size_t *)sr output:(void *)out outputSize:(size_t)osz outputWritten:(size_t *)ow isLast:(BOOL)last;
- (BOOL)postProcessRawDataWithSource:(void *)src sourceSize:(size_t)ssz sourceRead:(size_t *)sr output:(void *)out outputSize:(size_t)osz outputWritten:(size_t *)ow isLast:(BOOL)last error:(id *)err;
- (BOOL)postProcessRawDataWithRingBufferSource:(void *)src sourceSize:(size_t)ssz sourceRead:(size_t *)sr sourceWrite:(size_t)sw output:(void *)out outputSize:(size_t)osz outputRead:(size_t *)or_ outputWrite:(size_t *)ow isLast:(BOOL)last;
- (BOOL)postProcessRawDataWithRingBufferSource:(void *)src sourceSize:(size_t)ssz sourceRead:(size_t *)sr sourceWrite:(size_t)sw output:(void *)out outputSize:(size_t)osz outputRead:(size_t *)or_ outputWrite:(size_t *)ow isLast:(BOOL)last error:(id *)err;
- (BOOL)postProcessRawDataWithRingBufferIndex:(uint32_t)idx source:(void *)src sourceSize:(size_t)ssz sourceRead:(size_t *)sr sourceWrite:(size_t)sw output:(void *)out outputSize:(size_t)osz outputRead:(size_t *)or_ outputWrite:(size_t *)ow isLast:(BOOL)last;
- (BOOL)postProcessRawDataWithRingBufferIndex:(uint32_t)idx source:(void *)src sourceSize:(size_t)ssz sourceRead:(size_t *)sr sourceWrite:(size_t)sw output:(void *)out outputSize:(size_t)osz outputRead:(size_t *)or_ outputWrite:(size_t *)ow isLast:(BOOL)last error:(id *)err;
- (BOOL)pollCountersAtBufferIndex:(uint32_t)idx withBlock:(id)block;
- (BOOL)pollCountersAtBufferIndex:(uint32_t)idx withBlock:(id)block error:(id *)err;
- (id)name;
- (id)sourceGroup;
- (id)options;
- (void)setOptions:(id)opts;
- (id)features;
@end

@implementation _GPURawCounterSource
- (instancetype)initWithSourceGroup:(id)group name:(id)name {
    struct objc_super sup = { self, s_superSource };
    _GPURawCounterSource *obj = objc_msgSendSuper2(&sup, s_selInit);
    if (obj) {
        obj->_name = objc_msgSend_copy(name);
        obj->_sourceGroup = group;
        obj->_options = nil;
    }
    return obj;
}
- (void)dealloc {
    objc_release(_name);
    _sourceGroup = nil;
    objc_release(_options);
    struct objc_super sup = { self, s_superSource };
    objc_msgSendSuper2(&sup, s_selDealloc);
}
- (BOOL)setEnabled:(BOOL)enabled {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return 0;
}
- (BOOL)setEnabled:(BOOL)enabled error:(id *)err {
    void *unused_sel;
    return objc_msgSend_setEnabled(self, unused_sel, enabled);
}
- (BOOL)isEnabled {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return 0;
}
- (id)availableTriggers {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return objc_autorelease(objc_opt_new(s_clsNSArray));
}
- (id)selectedTriggers {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return nil;
}
- (BOOL)requestTriggers:(id)triggers firstErrorIndex:(NSUInteger *)idx {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    if (idx) *idx = 0;
    return 0;
}
- (BOOL)requestTriggers:(id)triggers firstErrorIndex:(NSUInteger *)idx error:(id *)err {
    void *unused_sel;
    return objc_msgSend_requestTriggers(self, unused_sel, triggers, idx);
}
- (id)availableCounters {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return objc_autorelease(objc_opt_new(s_clsNSArray));
}
- (id)selectedCounters {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return nil;
}
- (BOOL)requestCounters:(id)counters firstErrorIndex:(NSUInteger *)idx {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    if (idx) *idx = 0;
    return 0;
}
- (BOOL)requestCounters:(id)counters firstErrorIndex:(NSUInteger *)idx error:(id *)err {
    void *unused_sel;
    return objc_msgSend_requestCounters(self, unused_sel, counters, idx);
}
- (uint32_t)ringBufferNum {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return 0;
}
- (BOOL)ringBufferInfoAtIndex:(uint32_t)idx base:(void **)base size:(size_t *)size dataOffset:(size_t *)off dataSize:(size_t *)dsz {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return 0;
}
- (BOOL)ringBufferInfoAtIndex:(uint32_t)idx base:(void **)base size:(size_t *)size dataOffset:(size_t *)off dataSize:(size_t *)dsz error:(id *)err {
    void *unused_sel;
    return objc_msgSend_ringBufferInfo(self, unused_sel, idx, base, size, off, dsz);
}
- (BOOL)drainRingBufferAtIndex:(uint32_t)idx dataSize:(size_t)dsz {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return 0;
}
- (BOOL)drainRingBufferAtIndex:(uint32_t)idx dataSize:(size_t)dsz error:(id *)err {
    void *unused_sel;
    return objc_msgSend_drainRingBuffer(self, unused_sel, idx, dsz);
}
- (void)flushRingBuffers {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
}
- (void)resetRawDataPostProcessor {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
}
- (BOOL)postProcessRawDataWithSource:(void *)src sourceSize:(size_t)ssz sourceRead:(size_t *)sr output:(void *)out outputSize:(size_t)osz outputWritten:(size_t *)ow isLast:(BOOL)last {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return 0;
}
- (BOOL)postProcessRawDataWithSource:(void *)src sourceSize:(size_t)ssz sourceRead:(size_t *)sr output:(void *)out outputSize:(size_t)osz outputWritten:(size_t *)ow isLast:(BOOL)last error:(id *)err {
    void *unused_sel;
    return objc_msgSend_postProcessRawData(self, unused_sel, src, ssz, sr, out, osz, ow, last);
}
- (BOOL)postProcessRawDataWithRingBufferSource:(void *)src sourceSize:(size_t)ssz sourceRead:(size_t *)sr sourceWrite:(size_t)sw output:(void *)out outputSize:(size_t)osz outputRead:(size_t *)or_ outputWrite:(size_t *)ow isLast:(BOOL)last {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return 0;
}
- (BOOL)postProcessRawDataWithRingBufferSource:(void *)src sourceSize:(size_t)ssz sourceRead:(size_t *)sr sourceWrite:(size_t)sw output:(void *)out outputSize:(size_t)osz outputRead:(size_t *)or_ outputWrite:(size_t *)ow isLast:(BOOL)last error:(id *)err {
    void *unused_sel;
    return objc_msgSend_postProcessRingBufferSource(self, unused_sel, src, ssz, sr, sw, out, osz, or_, ow, last);
}
- (BOOL)postProcessRawDataWithRingBufferIndex:(uint32_t)idx source:(void *)src sourceSize:(size_t)ssz sourceRead:(size_t *)sr sourceWrite:(size_t)sw output:(void *)out outputSize:(size_t)osz outputRead:(size_t *)or_ outputWrite:(size_t *)ow isLast:(BOOL)last {
    void *unused_sel;
    if (idx == 0)
        return objc_msgSend_postProcessRingBufferSource(self, unused_sel, src, ssz, sr, sw, out, osz, or_, ow, last);
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return 0;
}
- (BOOL)postProcessRawDataWithRingBufferIndex:(uint32_t)idx source:(void *)src sourceSize:(size_t)ssz sourceRead:(size_t *)sr sourceWrite:(size_t)sw output:(void *)out outputSize:(size_t)osz outputRead:(size_t *)or_ outputWrite:(size_t *)ow isLast:(BOOL)last error:(id *)err {
    void *unused_sel;
    return objc_msgSend_postProcessRingBufferIndex(self, unused_sel, idx, src, ssz, sr, sw, out, osz, or_, ow, last);
}
- (BOOL)pollCountersAtBufferIndex:(uint32_t)idx withBlock:(id)block {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return 0;
}
- (BOOL)pollCountersAtBufferIndex:(uint32_t)idx withBlock:(id)block error:(id *)err {
    void *unused_sel;
    return objc_msgSend_pollCounters(self, unused_sel, idx, block);
}
- (id)name { return _name; }
- (id)sourceGroup { return _sourceGroup; }
- (id)options { return objc_getProperty(self, _cmd, 24, 1); }
- (void)setOptions:(id)opts { objc_setProperty_atomic_copy(self, _cmd, opts, 24); }
- (id)features { return objc_getProperty(self, _cmd, 32, 1); }
@end

/* ========================================================================= */
/* _GPURawCounterSourceGroup                                                 */
/* ========================================================================= */
@interface _GPURawCounterSourceGroup : NSObject {
    uint32_t _acceleratorPort;
    id _name;
    id _sourceList;
    id _options;
    id _features;
}
- (instancetype)initWithAcceleratorPort:(uint32_t)port;
- (void)dealloc;
- (NSUInteger)sampleMarker;
- (BOOL)startSampling;
- (BOOL)startSamplingWithError:(id *)err;
- (BOOL)stopSampling;
- (BOOL)stopSamplingWithError:(id *)err;
- (id)subDivideCounterList:(id)list withOptions:(id)opts;
- (id)name;
- (id)sourceList;
- (uint32_t)acceleratorPort;
- (id)options;
- (void)setOptions:(id)opts;
- (id)features;
@end

@implementation _GPURawCounterSourceGroup
- (instancetype)initWithAcceleratorPort:(uint32_t)port {
    struct objc_super sup = { self, s_superSourceGroup };
    _GPURawCounterSourceGroup *obj = objc_msgSendSuper2(&sup, s_selInit);
    if (obj) {
        obj->_acceleratorPort = port;
        if (!port) {
            objc_release(obj);
            return nil;
        }
    }
    return obj;
}
- (void)dealloc {
    if (_acceleratorPort) {
        IOObjectRelease(_acceleratorPort);
        _acceleratorPort = 0;
    }
    objc_release(_options);
    struct objc_super sup = { self, s_superSourceGroup };
    objc_msgSendSuper2(&sup, s_selDealloc);
}
- (NSUInteger)sampleMarker {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return 0;
}
- (BOOL)startSampling {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return 0;
}
- (BOOL)startSamplingWithError:(id *)err {
    return objc_msgSend_startSampling(self);
}
- (BOOL)stopSampling {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return 0;
}
- (BOOL)stopSamplingWithError:(id *)err {
    return objc_msgSend_stopSampling(self);
}
- (id)subDivideCounterList:(id)list withOptions:(id)opts {
    void *unused_sel;
    objc_msgSend_doesNotRecognizeSelector(self, unused_sel, _cmd);
    return nil;
}
- (id)name { return _name; }
- (id)sourceList { return _sourceList; }
- (uint32_t)acceleratorPort { return _acceleratorPort; }
- (id)options { return objc_getProperty(self, _cmd, 32, 1); }
- (void)setOptions:(id)opts { objc_setProperty_atomic_copy(self, _cmd, opts, 32); }
- (id)features { return objc_getProperty(self, _cmd, 40, 1); }
@end
