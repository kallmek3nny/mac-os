/* Instruction-matching decompilation of 26B131-arm64e
 * libAppleParavirtCompilerPluginIOGPUFamily.dylib init, cold assert/log paths,
 * terminate handler, and libc++ basic_string length-error helper (14 exact functions).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;
typedef float f32x2 __attribute__((vector_size(8)));

extern "C" {
struct os_log_s;
extern struct os_log_s _os_log_default;
__attribute__((visibility("hidden"))) extern char __dso_handle;
__attribute__((visibility("hidden"))) extern const f32x2 s_os_log_hdr;
void *_Znam(size_t n);
bool os_log_type_enabled(struct os_log_s *log, uint8_t type);
void _os_log_error_impl(void *dso, struct os_log_s *log, uint8_t type, const char *fmt, void *buf, uint32_t size);
[[noreturn]] void __assert_rtn(const char *func, const char *file, int line, const char *expr);
void init_cold_log(void);
void *__cxa_begin_catch(void *ex);
[[noreturn]] void _ZSt9terminatev(void);
[[noreturn]] void _ZNSt3__120__throw_length_errorB9nqe220106EPKc(const char *msg);
}

struct AppleParavirtCompilerTargetInfo {
    uint64_t targetWord;
};

class AppleParavirtCompiler {
public:
    void *vtable;
    void *reply;
    void *target;
    uint64_t targetWord;

    bool init(const AppleParavirtCompilerTargetInfo *info);
};

bool AppleParavirtCompiler::init(const AppleParavirtCompilerTargetInfo *info) {
    targetWord = info->targetWord;
    void *buf = _Znam(1);
    target = buf;
    if (!buf) {
        if (os_log_type_enabled(&_os_log_default, 0x10))
            init_cold_log();
        __assert_rtn("init", "AppleParavirtCompiler.cpp", 0x53, "target != nullptr");
    }
    return true;
}

static const char s_cold_msg[] = "AppleParavirtCompilerTargetInfo";
static const char s_cold_fmt[] = "Failed to allocate target: %s";

struct __attribute__((packed)) alignas(16) OsLogBuf {
    float hdr;
    const char *msg;
};

extern "C" {
void pv_init_cold_1(void) {
    OsLogBuf buf;
    f32x2 v = s_os_log_hdr;
    buf.hdr = v[0];
    buf.msg = s_cold_msg;
    _os_log_error_impl(&__dso_handle, &_os_log_default, 0x10, s_cold_fmt, &buf, 12);
}

[[noreturn]] void __clang_call_terminate(void *ex) {
    __cxa_begin_catch(ex);
    _ZSt9terminatev();
}

[[noreturn]] void pv_build_cold_1(void) { __assert_rtn("buildRequestWithOptions", "AppleParavirtCompiler.cpp", 255, "assert1"); }
[[noreturn]] void pv_build_cold_2(void) { __assert_rtn("buildRequestWithOptions", "AppleParavirtCompiler.cpp", 269, "assert2"); }
[[noreturn]] void pv_build_cold_3(void) { __assert_rtn("buildRequestWithOptions", "AppleParavirtCompiler.cpp", 104, "assert3"); }
[[noreturn]] void pv_build_cold_4(void) { __assert_rtn("buildRequestWithOptions", "AppleParavirtCompiler.cpp", 90, "assert4"); }
[[noreturn]] void pv_build_cold_5(void) { __assert_rtn("buildRequestWithOptions", "AppleParavirtCompiler.cpp", 1162, "assert5"); }
[[noreturn]] void pv_build_cold_6(void) { __assert_rtn("buildRequestWithOptions", "AppleParavirtCompiler.cpp", 173, "assert6"); }
[[noreturn]] void pv_build_cold_7(void) { __assert_rtn("buildRequestWithOptions", "AppleParavirtCompiler.cpp", 168, "assert7"); }
[[noreturn]] void pv_build_cold_8(void) { __assert_rtn("buildRequestWithOptions", "AppleParavirtCompiler.cpp", 140, "assert8"); }
[[noreturn]] void pv_build_cold_9(void) { __assert_rtn("buildRequestWithOptions", "AppleParavirtCompiler.cpp", 120, "assert9"); }
[[noreturn]] void pv_twine_cold_1(void) { __assert_rtn("Twine", "Twine.h", 278, "isValid()"); }
}

namespace std {
inline namespace __1 {
template <class C> struct char_traits {};
template <class C> struct allocator {};
template <class C, class T, class A>
class basic_string {
public:
    [[noreturn]] void __throw_length_error() const __attribute__((abi_tag("nqe220106")));
};
template <>
[[noreturn]] void basic_string<char, char_traits<char>, allocator<char>>::__throw_length_error() const {
    _ZNSt3__120__throw_length_errorB9nqe220106EPKc("basic_string");
}
}
}
