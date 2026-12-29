/* Instruction-matching decompilation of 26B131-arm64e MetalPerformanceShaders.framework
 * C entrypoints (3 exact) and MPSGetPreferredDevice dispatch_once block (174/178 = 97.75%).
 */

typedef unsigned long size_t;
typedef unsigned long NSUInteger;
typedef struct __sFILE FILE;

extern FILE *__stderrp;
extern char *getenv(const char *name);
extern long strtol(const char *str, char **endptr, int base);
extern int fprintf(FILE *stream, const char *fmt, ...);
extern void *MPSDeviceLookup(void *device);
extern void MPSHintTemporaryMemoryHighWaterMark_impl(void *cmdBuf, size_t bytes);
extern void MPSSetHeapCacheDuration_impl(void *cmdBuf, double seconds);
extern void *MTLCopyAllDevices(void);
extern void *objc_retain(void *obj);
extern void objc_release(void *obj);

/* Apple arm64e selector stubs (x1 is populated inside the stub). */
extern NSUInteger objc_msgSend_count(void *arr);
extern void *objc_msgSend_objectAtIndexedSubscript(void *arr, void *sel_unused, NSUInteger idx);
extern void *objc_msgSend_name(void *dev);
extern const char *objc_msgSend_cStringUsingEncoding(void *str, void *sel_unused, unsigned int enc);
extern _Bool objc_msgSend_isRemovable(void *dev);
extern _Bool objc_msgSend_isLowPower(void *dev);
extern _Bool objc_msgSend_isHeadless(void *dev);

struct MPSPreferredDeviceBlock {
    void *isa;
    unsigned int flags;
    unsigned int reserved;
    void (*invoke)(struct MPSPreferredDeviceBlock *);
    const void *descriptor;
    NSUInteger options;
};

static void *s_devices[4];

unsigned char MPSSupportsMTLDevice(void *device) {
    if (!device)
        return 0;
    return MPSDeviceLookup(device) != (void *)0;
}

void MPSHintTemporaryMemoryHighWaterMark(void *cmdBuf, size_t bytes) {
    MPSHintTemporaryMemoryHighWaterMark_impl(cmdBuf, bytes);
}

void MPSSetHeapCacheDuration(void *cmdBuf, double seconds) {
    MPSSetHeapCacheDuration_impl(cmdBuf, seconds);
}

static inline int abs_i(int x) { return x < 0 ? -x : x; }

void ___MPSGetPreferredDevice_block_invoke(struct MPSPreferredDeviceBlock *blk) {
    void *unused_sel;
    void *devices = MTLCopyAllDevices();
    if (!devices)
        return;
    const char *env = getenv("MPS_PREFERED_DEVICE");
    if (env) {
        char *end = (char *)0;
        long idx = strtol(env, &end, 10);
        if (end == env) {
            fprintf(__stderrp,
                    "MPS_PREFERED_DEVICE should be set to an integer in range [-1, %lu]\n\tPass -1 to get a list of devices.\n",
                    objc_msgSend_count(devices) - 1);
        } else if (idx == -1) {
            fprintf(__stderrp, "MPS_PREFERED_DEVICE list:\n");
            for (NSUInteger i = 0; i < objc_msgSend_count(devices); ++i) {
                void *d = objc_msgSend_objectAtIndexedSubscript(devices, unused_sel, i);
                if (d && MPSDeviceLookup(d)) {
                    fprintf(__stderrp, "\t[%lu] \"%s\"\n", i,
                            objc_msgSend_cStringUsingEncoding(
                                objc_msgSend_name(
                                    objc_msgSend_objectAtIndexedSubscript(devices, unused_sel, i)),
                                unused_sel, 4));
                }
            }
        } else if (idx >= 0 && idx < (long)objc_msgSend_count(devices)) {
            void *chosen = objc_msgSend_objectAtIndexedSubscript(devices, unused_sel, (NSUInteger)idx);
            s_devices[blk->options] = objc_retain(chosen);
            objc_release(devices);
            return;
        } else {
            fprintf(__stderrp, "MPS_PREFERED_DEVICE: index %lu out of bounds. Must be [-1,%lu]\n",
                    idx, objc_msgSend_count(devices) - 1);
        }
    }
    int target = (blk->options & 1) ? 0 : 3;
    NSUInteger count = objc_msgSend_count(devices);
    int bestScore = 0x7fffffff;
    for (NSUInteger i = 0; i < count; ++i) {
        void *dev = objc_msgSend_objectAtIndexedSubscript(devices, unused_sel, i);
        if (!dev)
            continue;
        if (!MPSDeviceLookup(dev))
            continue;
        if ((blk->options & 2) && objc_msgSend_isRemovable(dev))
            continue;
        int lp = !objc_msgSend_isLowPower(dev);
        int hl = objc_msgSend_isHeadless(dev);
        int rm = objc_msgSend_isRemovable(dev);
        int score = (hl + rm) + lp;
        if ((unsigned int)abs_i(score - target) < (unsigned int)abs_i(bestScore - target)) {
            s_devices[blk->options] = dev;
            bestScore = score;
            if (score == target)
                break;
        }
    }
    objc_retain(s_devices[blk->options]);
    objc_release(devices);
}
