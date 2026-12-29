/* Instruction-matching decompilation of 26B131-arm64e SafeEjectGPU.framework
 * (Apple's external GPU safe ejection service: monotonic/continuous timebase
 * helpers, SafeEjectGPUCA CoreAnalytics logger & PCI vendor classifier,
 * GpuAppMetrics, SafeEjectGPUSession lifecycle, SafeEjectGPU preferences &
 * control methods, block copy/destroy helpers, and assertion cold handlers).
 */

#define nil ((id)0)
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

struct mach_timebase_info_data {
    uint32_t numer;
    uint32_t denom;
};

extern "C" {
uint64_t mach_absolute_time(void);
uint64_t mach_continuous_time(void);
int mach_timebase_info(mach_timebase_info_data *info);
void dispatch_once(dispatch_once_t *pred, const void *block);
void dispatch_source_cancel(id src);
void dispatch_release(id obj);
void objc_release(id obj);
id objc_getProperty(id self, SEL _cmd, long offset, BOOL atomic);
void objc_setProperty_atomic(id self, SEL _cmd, id val, long offset);
void *objc_autoreleasePoolPush(void);
void objc_autoreleasePoolPop(void *pool);
void _Block_object_assign(void *dst, const void *src, int flags);
void _Block_object_dispose(const void *obj, int flags);
void NSLog(id fmt, ...);
id CFPreferencesCopyValue(id key, id appID, id userName, id hostName);
id objc_autorelease(id obj);
[[noreturn]] void __assert_rtn(const char *func, const char *file, int line, const char *expr);

id objc_msgSend_getPropertyNSString(id self, void *u, uint32_t svc, id prop);
uint32_t objc_msgSend_getPropertyU32(id self, void *u, uint32_t svc, id prop);
void objc_msgSend_setObject_forKey(id dict, void *u, id obj, id key);
id objc_msgSend_numberWithUnsignedInt(Class cls, void *u, uint32_t val);
void objc_msgSend_gpuLogEvent(id self, void *u, id evName, uint32_t gpuId, uint64_t state, uint32_t kind, uint64_t dur);
void objc_msgSend_considerFlush(id self, void *u, BOOL force);
id objc_msgSend_retain(id obj);
uint64_t objc_msgSend_session_status_internal(id self);
uint64_t objc_msgSend_session_relaunch_internal(id self);
void objc_msgSend_relaunch_notify(id self);
void objc_msgSend_teardown(id self);
id objc_msgSend_initWithQueue_handler(id self, void *u, id q, id handler);
id objc_msgSend_objectForKey(id dict, void *u, id key);
id objc_msgSend_bundleWithIdentifier(Class cls, void *u, id ident);
id objc_msgSend_infoDictionary(id bundle);
void objc_msgSend_zrelaunch_internal(id self);

__attribute__((cold)) void seg_getTime_cold(void);
[[noreturn]] __attribute__((cold)) void seg_getTime_blk_cold1(void);
[[noreturn]] __attribute__((cold)) void seg_getTime_blk_cold2(void);
[[noreturn]] __attribute__((cold)) void seg_ns_blk_cold1(void);
[[noreturn]] __attribute__((cold)) void seg_ns_blk_cold2(void);
[[noreturn]] __attribute__((cold)) void seg_getPref_cold1(void);
[[noreturn]] __attribute__((cold)) void seg_fixedPref_cold1(void);
[[noreturn]] __attribute__((cold)) void seg_fixedPref_cold2(void);
void seg_outlined_once_0(void);

extern id kCFPreferencesCurrentUser;
extern id kCFPreferencesAnyHost;

__attribute__((visibility("hidden"))) extern Class s_clsNSNumber;
__attribute__((visibility("hidden"))) extern Class s_clsNSBundle;
__attribute__((visibility("hidden"))) extern dispatch_once_t g_timebaseOnce;
__attribute__((visibility("hidden"))) extern double g_timebaseScale;
__attribute__((visibility("hidden"))) extern double g_nsToAbstimeScale;
__attribute__((visibility("hidden"))) extern dispatch_once_t g_policyOnce;
__attribute__((visibility("hidden"))) extern dispatch_once_t g_prettyOnce;
__attribute__((visibility("hidden"))) extern id g_prettyDict;
__attribute__((visibility("hidden"))) extern dispatch_once_t g_appsOnce;
__attribute__((visibility("hidden"))) extern BOOL g_fallbackPolicy;

__attribute__((visibility("hidden"))) extern const void *const s_statusNames[5];
__attribute__((visibility("hidden"))) extern const char s_vendorAMD[];
__attribute__((visibility("hidden"))) extern const char s_vendorNVIDIA[];
__attribute__((visibility("hidden"))) extern const char s_vendorIntel[];
__attribute__((visibility("hidden"))) extern const char s_vendorUnknown[];
__attribute__((visibility("hidden"))) extern const char s_evAdd[];
__attribute__((visibility("hidden"))) extern const char s_evRemove[];
__attribute__((visibility("hidden"))) extern const char s_prettySource[];
__attribute__((visibility("hidden"))) extern const char s_logInitiate[];
__attribute__((visibility("hidden"))) extern const char s_logStatusUnknown[];
__attribute__((visibility("hidden"))) extern const char s_logStatusFmt[];
__attribute__((visibility("hidden"))) extern const char s_logRelaunch[];
__attribute__((visibility("hidden"))) extern const char s_logFinalize[];
__attribute__((visibility("hidden"))) extern const char s_logCancel[];
__attribute__((visibility("hidden"))) extern const char s_logNotInitiated[];
__attribute__((visibility("hidden"))) extern const char s_prefKey[];
__attribute__((visibility("hidden"))) extern const char s_prefApp1[];
__attribute__((visibility("hidden"))) extern const char s_prefApp2[];
__attribute__((visibility("hidden"))) extern const char s_defaultApp[];
__attribute__((visibility("hidden"))) extern const char s_blockOnce0[];
__attribute__((visibility("hidden"))) extern const char s_blockOnceTime[];
__attribute__((visibility("hidden"))) extern const char s_blockOncePretty[];
__attribute__((visibility("hidden"))) extern const char s_blockOnceApps[];
}

static const double kNanosPerSec = 1e9;

extern "C" {
__attribute__((noinline))
double seg_getTime_impl(uint64_t (*clockFn)(void)) {
    if (__builtin_expect(g_timebaseOnce != -1, 0))
        seg_getTime_cold();
    double t = (double)clockFn();
    return (g_timebaseScale * t) / kNanosPerSec;
}

__attribute__((noinline))
id seg_getDataBase_impl(void) {
    id user = kCFPreferencesCurrentUser;
    id host = kCFPreferencesAnyHost;
    id val = CFPreferencesCopyValue((id)s_prefKey, (id)s_prefApp1, user, host);
    if (!val)
        val = CFPreferencesCopyValue((id)s_prefKey, (id)s_prefApp2, user, host);
    return objc_autorelease(val);
}
}

double GetCurrentTime(void) {
    return seg_getTime_impl(mach_absolute_time);
}

double GetCurrentTimeContinuous(void) {
    return seg_getTime_impl(mach_continuous_time);
}

extern "C" {

void seg_getTime_block_invoke(void) {
    mach_timebase_info_data info;
    if (mach_timebase_info(&info))
        seg_getTime_blk_cold1();
    if (!info.denom)
        seg_getTime_blk_cold2();
    g_timebaseScale = (double)info.numer / (double)info.denom;
}

void seg_ns_to_abstime_block_invoke(void) {
    mach_timebase_info_data info;
    if (mach_timebase_info(&info))
        seg_ns_blk_cold1();
    if (!info.denom)
        seg_ns_blk_cold2();
    g_nsToAbstimeScale = (double)info.denom / (double)info.numer;
}

void __copy_helper_block_e8_32o40o(void *dst, const void *src) {
    _Block_object_assign((char *)dst + 0x20, *(void *const *)((const char *)src + 0x20), 3);
    _Block_object_assign((char *)dst + 0x28, *(void *const *)((const char *)src + 0x28), 3);
}

void __destroy_helper_block_e8_32o40o(const void *src) {
    _Block_object_dispose(*(void *const *)((const char *)src + 0x28), 3);
    _Block_object_dispose(*(void *const *)((const char *)src + 0x20), 3);
}

void __copy_helper_block_e8_32o40o48o(void *dst, const void *src) {
    _Block_object_assign((char *)dst + 0x20, *(void *const *)((const char *)src + 0x20), 3);
    _Block_object_assign((char *)dst + 0x28, *(void *const *)((const char *)src + 0x28), 3);
    _Block_object_assign((char *)dst + 0x30, *(void *const *)((const char *)src + 0x30), 3);
}

void __destroy_helper_block_e8_32o40o48o(const void *src) {
    _Block_object_dispose(*(void *const *)((const char *)src + 0x30), 3);
    _Block_object_dispose(*(void *const *)((const char *)src + 0x28), 3);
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

void __destroy_helper_block_e8_32b(const void *src) {
    _Block_object_dispose(*(void *const *)((const char *)src + 0x20), 7);
}

void __destroy_helper_block_e8_32o(const void *src) {
    _Block_object_dispose(*(void *const *)((const char *)src + 0x20), 3);
}

void seg_gpuAppMetrics_block4(const void *blk) {
    void *u;
    objc_msgSend_considerFlush(*(id const *)((const char *)blk + 0x20), u, 0);
}

void seg_prettyDeviceName_block(void) {
    g_prettyDict = (id)s_prettySource;
    objc_msgSend_retain((id)s_prettySource);
}

void seg_session_relaunch_block(const void *blk) {
    objc_msgSend_relaunch_notify(*(id const *)((const char *)blk + 0x20));
}

void seg_zrelaunch_block(const void *blk) {
    objc_msgSend_zrelaunch_internal(*(id const *)((const char *)blk + 0x20));
}

void OUTLINED_FUNCTION_0(void) {
    dispatch_once(&g_policyOnce, s_blockOnce0);
}

void seg_cold_getTime(void) {
    dispatch_once(&g_timebaseOnce, s_blockOnceTime);
}

void seg_cold_policy(void) {
    seg_outlined_once_0();
}

void seg_cold_pretty(void) {
    dispatch_once(&g_prettyOnce, s_blockOncePretty);
}

void seg_cold_apps_once(void) {
    dispatch_once(&g_appsOnce, s_blockOnceApps);
}

#define SEG_COLD_ASSERT(name, line) \
[[noreturn]] void name(void) { __assert_rtn(#name, "SafeEjectGPU.mm", (line), "assert"); }

SEG_COLD_ASSERT(seg_cold_getTime_1, 0x19)
SEG_COLD_ASSERT(seg_cold_getTime_2, 0x1a)
SEG_COLD_ASSERT(seg_cold_dict_1, 0x3ae)
SEG_COLD_ASSERT(seg_cold_dict_2, 0x3af)
SEG_COLD_ASSERT(seg_cold_relaunchGPU_1, 0x471)
SEG_COLD_ASSERT(seg_cold_relaunchGPU_2, 0x443)
SEG_COLD_ASSERT(seg_cold_relaunchGPU_3, 0x441)
SEG_COLD_ASSERT(seg_cold_openEvent_1, 0xb6)
SEG_COLD_ASSERT(seg_cold_relaunchPID_1, 0x4da)
SEG_COLD_ASSERT(seg_cold_relaunchPID_2, 0x4a9)
SEG_COLD_ASSERT(seg_cold_relaunchPID_3, 0x4a7)
SEG_COLD_ASSERT(seg_cold_relaunch_1, 0x582)
SEG_COLD_ASSERT(seg_cold_apps_1, 0x151)
SEG_COLD_ASSERT(seg_cold_apps_5, 0xea)
SEG_COLD_ASSERT(seg_cold_apps_6, 0xe9)
SEG_COLD_ASSERT(seg_cold_init_1, 0x63b)
SEG_COLD_ASSERT(seg_cold_setPref_1, 0x797)
SEG_COLD_ASSERT(seg_cold_getPref_1, 0x7b9)
SEG_COLD_ASSERT(seg_cold_evalPrefApp_1, 0x7c9)
SEG_COLD_ASSERT(seg_cold_evalPrefApp_2, 0x7c8)
SEG_COLD_ASSERT(seg_cold_evalPrefBnd_1, 0x7db)
SEG_COLD_ASSERT(seg_cold_fixedPref_1, 0x7f1)
SEG_COLD_ASSERT(seg_cold_fixedPref_2, 0x7f0)
SEG_COLD_ASSERT(seg_cold_zrelaunch_1, 0x8e8)
SEG_COLD_ASSERT(seg_cold_ns_1, 0x143)
SEG_COLD_ASSERT(seg_cold_ns_2, 0x144)
}

@interface SafeEjectGPUCA : NSObject
- (void)addPropertyString:(uint32_t)svc toDictionary:(id)dict propertyName:(id)name;
- (void)addPropertyNumber:(uint32_t)svc toDictionary:(id)dict propertyName:(id)name;
- (id)gpuVendorNameForId:(uint32_t)vendorId;
- (void)GPULogAdd:(uint32_t)gpuId;
- (void)GPULogRemove:(uint32_t)gpuId ejectState:(uint64_t)state duration:(uint64_t)dur;
@end

@implementation SafeEjectGPUCA

- (void)addPropertyString:(uint32_t)svc toDictionary:(id)dict propertyName:(id)name {
    void *u;
    id str = objc_msgSend_getPropertyNSString(self, u, svc, name);
    if (str)
        objc_msgSend_setObject_forKey(dict, u, str, name);
}

- (void)addPropertyNumber:(uint32_t)svc toDictionary:(id)dict propertyName:(id)name {
    void *u;
    uint32_t v = objc_msgSend_getPropertyU32(self, u, svc, name);
    id num = objc_msgSend_numberWithUnsignedInt(s_clsNSNumber, u, v);
    if (num)
        objc_msgSend_setObject_forKey(dict, u, num, name);
}

- (id)gpuVendorNameForId:(uint32_t)vendorId {
    if (vendorId == 0x1002)
        return (id)s_vendorAMD;
    if (vendorId == 0x8086)
        return (id)s_vendorIntel;
    if (vendorId == 0x10de)
        return (id)s_vendorNVIDIA;
    return (id)s_vendorUnknown;
}

- (void)GPULogAdd:(uint32_t)gpuId {
    void *u;
    objc_msgSend_gpuLogEvent(self, u, (id)s_evAdd, gpuId, 0, 1, 0);
}

- (void)GPULogRemove:(uint32_t)gpuId ejectState:(uint64_t)state duration:(uint64_t)dur {
    void *u;
    objc_msgSend_gpuLogEvent(self, u, (id)s_evRemove, gpuId, state, 2, dur);
}

@end

@interface GpuAppMetrics : NSObject {
    uint64_t _pad[4];
    id _fAppsArray;      /* +0x28 */
    id _src1;            /* +0x30 */
    id _src2;            /* +0x38 */
}
- (void)daemonExit;
- (void)dealloc;
@property (atomic, retain) id fAppsArray;
@end

@implementation GpuAppMetrics

- (void)daemonExit {
    dispatch_source_cancel(_src1);
    dispatch_source_cancel(_src2);
    void *u;
    objc_msgSend_considerFlush(self, u, 1);
}

- (void)dealloc {
    if (_src1)
        dispatch_release(_src1);
    if (_src2)
        dispatch_release(_src2);
    if (_fAppsArray) {
        objc_release(_fAppsArray);
        _fAppsArray = nil;
    }
    [super dealloc];
}

- (id)fAppsArray {
    return objc_getProperty(self, _cmd, 0x28, 1);
}

- (void)setFAppsArray:(id)val {
    objc_setProperty_atomic(self, _cmd, val, 0x28);
}

@end

@interface SafeEjectGPUSession : NSObject {
    uint64_t _pad0[2];
    uint64_t _gpuId;         /* +0x18 */
    uint64_t _pad1;          /* +0x20 */
    id _obj28;               /* +0x28 */
    id _obj30;               /* +0x30 */
    id _obj38;               /* +0x38 */
    uint64_t _pad2[3];       /* +0x40..+0x50 */
    unsigned char _initiated; /* +0x58 */
    id _obj60;               /* +0x60 */
    uint64_t _pad3;          /* +0x68 */
    unsigned char _active;   /* +0x70 */
}
- (void)getEnclosureInfo;
- (void)dealloc;
- (uint64_t)_status;
- (uint64_t)initiate;
- (uint64_t)status;
- (uint64_t)relaunch;
- (uint64_t)finalize;
- (uint64_t)cancel;
@end

@implementation SafeEjectGPUSession

- (void)getEnclosureInfo {}

- (void)dealloc {
    if (_obj28) { objc_release(_obj28); _obj28 = nil; }
    if (_obj60) { objc_release(_obj60); _obj60 = nil; }
    if (_obj30) { objc_release(_obj30); _obj30 = nil; }
    if (_obj38) { objc_release(_obj38); _obj38 = nil; }
    [super dealloc];
}

- (uint64_t)_status {
    return 0;
}

- (uint64_t)initiate {
    NSLog((id)s_logInitiate);
    return objc_msgSend_session_status_internal(self);
}

- (uint64_t)status {
    void *pool = objc_autoreleasePoolPush();
    uint64_t st = objc_msgSend_session_status_internal(self);
    const void *name = (st <= 4) ? s_statusNames[st] : (const void *)s_logStatusUnknown;
    NSLog((id)s_logStatusFmt, name, st);
    objc_autoreleasePoolPop(pool);
    return st;
}

- (uint64_t)relaunch {
    NSLog((id)s_logRelaunch);
    void *pool = objc_autoreleasePoolPush();
    uint64_t r = objc_msgSend_session_relaunch_internal(self);
    objc_autoreleasePoolPop(pool);
    return r;
}

- (uint64_t)finalize {
    NSLog((id)s_logFinalize);
    if (__builtin_expect((_initiated & 1) != 0, 1)) {
        _active = 0;
    } else {
        NSLog((id)s_logNotInitiated, _gpuId);
    }
    return objc_msgSend_session_status_internal(self);
}

- (uint64_t)cancel {
    NSLog((id)s_logCancel);
    if (__builtin_expect((_initiated & 1) != 0, 1)) {
        _active = 0;
    } else {
        NSLog((id)s_logNotInitiated, _gpuId);
    }
    return objc_msgSend_session_status_internal(self);
}

@end

@interface SafeEjectGPU : NSObject {
    id _queue;          /* +0x08 */
    uint64_t _pad10;    /* +0x10 */
    id _handler;        /* +0x18 */
    uint64_t _pad20;    /* +0x20 */
    BOOL _zactive;      /* +0x28 */
}
- (void)teardown;
- (instancetype)init;
+ (void)fallbackGPUEjectPolicy:(BOOL)val;
- (void)dealloc;
- (void)gpuAppMetricsStart;
- (void)gpuAppMetricsEnd;
+ (id)getPref:(id)pref forApp:(id)app;
+ (BOOL)fixedPref:(id)pref forApp:(id)app;
- (void)zcancel;
@end

@implementation SafeEjectGPU

- (void)teardown {
    if (_queue) {
        dispatch_release(_queue);
        _queue = nil;
    }
    if (_handler) {
        objc_release(_handler);
        _handler = nil;
    }
}

- (instancetype)init {
    void *u;
    return objc_msgSend_initWithQueue_handler(self, u, nil, nil);
}

+ (void)fallbackGPUEjectPolicy:(BOOL)val {
    g_fallbackPolicy = val;
}

- (void)dealloc {
    objc_msgSend_teardown(self);
    [super dealloc];
}

- (void)gpuAppMetricsStart {}
- (void)gpuAppMetricsEnd {}

+ (id)getPref:(id)pref forApp:(id)app {
    if (!pref)
        seg_getPref_cold1();
    id key = app ? app : (id)s_defaultApp;
    void *u;
    id db = seg_getDataBase_impl();
    id appDict = objc_msgSend_objectForKey(db, u, key);
    return objc_msgSend_objectForKey(appDict, u, pref);
}

+ (BOOL)fixedPref:(id)pref forApp:(id)app {
    if (!pref)
        seg_fixedPref_cold2();
    if (!app)
        seg_fixedPref_cold1();
    void *u;
    id bundle = objc_msgSend_bundleWithIdentifier(s_clsNSBundle, u, app);
    id info = objc_msgSend_infoDictionary(bundle);
    return objc_msgSend_objectForKey(info, u, pref) != nil;
}

- (void)zcancel {
    _zactive = 0;
}

@end
