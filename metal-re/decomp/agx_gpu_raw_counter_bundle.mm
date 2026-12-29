/* Instruction-matching decompilation of 26B131-arm64e AGXGPURawCounterBundle
 * (Apple Silicon AGX GPU raw counter plugin: complete PollPostProcessBuffer class
 * 8/8 methods, AGXGPURawCounterSourceGroup sampleMarker magic "GPWRCNTR", and
 * libc++ vector<const char*> slow-path growth & bad_array_new_length helper).
 */

#define nil ((id)0)
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

__attribute__((objc_root_class))
@interface NSObject {
    Class isa;
}
- (instancetype)init;
- (void)dealloc;
@end

@interface NSMutableData : NSObject
@end

extern "C" {
__attribute__((visibility("hidden"))) extern Class s_clsNSMutableData;
id objc_alloc(Class cls);
void objc_release(id obj);
id objc_msgSend_initWithLength(id obj, void *sel_unused, size_t len);
void objc_msgSend_reset(id obj);
void *operator_new_type(size_t sz, uint64_t type_id);
void operator_delete_raw(void *p);
void *memmove(void *dst, const void *src, size_t n);
[[noreturn]] void __cxa_throw_bad_array_new_length_impl(void);
}

@interface PollPostProcessBuffer : NSObject {
    uint32_t _srcBufferPrevOffset;
    uint32_t _srcBufferPrevSize;
    NSMutableData *_dstBuffer;
}
- (instancetype)init;
- (void)dealloc;
- (void)reset;
@property (nonatomic) uint32_t srcBufferPrevOffset;
@property (nonatomic) uint32_t srcBufferPrevSize;
@property (nonatomic, readonly) NSMutableData *dstBuffer;
@end

@implementation PollPostProcessBuffer

- (instancetype)init {
    self = [super init];
    if (self) {
        void *unused_sel;
        _dstBuffer = objc_msgSend_initWithLength(objc_alloc(s_clsNSMutableData), unused_sel, 0x100000);
        if (_dstBuffer) {
            objc_msgSend_reset(self);
        } else {
            objc_release(self);
            self = nil;
        }
    }
    return self;
}

- (void)dealloc {
    objc_release(_dstBuffer);
    [super dealloc];
}

- (void)reset {
    _srcBufferPrevOffset = 0;
    _srcBufferPrevSize = 0;
}

- (uint32_t)srcBufferPrevOffset {
    return _srcBufferPrevOffset;
}

- (void)setSrcBufferPrevOffset:(uint32_t)val {
    _srcBufferPrevOffset = val;
}

- (uint32_t)srcBufferPrevSize {
    return _srcBufferPrevSize;
}

- (void)setSrcBufferPrevSize:(uint32_t)val {
    _srcBufferPrevSize = val;
}

- (NSMutableData *)dstBuffer {
    return _dstBuffer;
}

@end

@interface AGXGPURawCounterSourceGroup : NSObject
- (uint64_t)sampleMarker;
@end

@implementation AGXGPURawCounterSourceGroup

- (uint64_t)sampleMarker {
    /* Little-endian ASCII "GPWRCNTR" */
    return 0x52544e4357525047ULL;
}

@end

namespace std {
[[noreturn]] __attribute__((noinline))
void __throw_bad_array_new_length() __attribute__((abi_tag("nqn220106")));

[[noreturn]] __attribute__((noinline))
void __throw_bad_array_new_length() {
    __cxa_throw_bad_array_new_length_impl();
}

inline namespace __1 {
template <class T> struct allocator {};

template <class T, class A>
class vector {
    T *__begin_;
    T *__end_;
    T *__cap_;
public:
    template <class... Args>
    T *__emplace_back_slow_path(Args &&...args);
};

template <>
template <>
const char **vector<const char *, allocator<const char *>>::__emplace_back_slow_path<const char *>(const char *&&val) {
    long cur_bytes = (char *)__end_ - (char *)__begin_;
    size_t new_size = (size_t)(cur_bytes >> 3) + 1;
    if (new_size > 0x1fffffffffffffffULL)
        std::__throw_bad_array_new_length();
    long cap_bytes = (char *)__cap_ - (char *)__begin_;
    size_t doubled = (size_t)(cap_bytes >> 2);
    size_t alloc_n = (doubled > new_size) ? doubled : new_size;
    if ((size_t)cap_bytes >= 0x7ffffffffffffff8ULL)
        alloc_n = 0x1fffffffffffffffULL;
    if (alloc_n > 0x1fffffffffffffffULL)
        std::__throw_bad_array_new_length();
    const char **buf = (const char **)operator_new_type(alloc_n << 3, 0x00050c00ee9192b6ULL);
    const char **slot = (const char **)((char *)buf + cur_bytes);
    const char **new_cap = buf + alloc_n;
    const char **new_end = slot;
    *new_end++ = val;
    const char **old_beg = __begin_;
    size_t copy_bytes = (size_t)((char *)__end_ - (char *)old_beg);
    const char **new_beg = slot - (copy_bytes >> 3);
    memmove(new_beg, old_beg, copy_bytes);
    __begin_ = new_beg;
    __end_ = new_end;
    __cap_ = new_cap;
    if (old_beg)
        operator_delete_raw(old_beg);
    return new_end;
}
}
}
