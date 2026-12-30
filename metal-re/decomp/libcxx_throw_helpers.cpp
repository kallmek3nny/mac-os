/* Instruction-matching C++ decompilation of libc++ exception throw helpers
 * (std::__throw_length_error, __throw_out_of_range, __throw_runtime_error,
 * __throw_invalid_argument, __throw_bad_array_new_length) across 26B131-arm64e
 * Metal, AGX, GPUTools, MetalTools, LLVM, and MLIR binaries.
 */

struct __attribute__((visibility("default"))) ExtErr16 {
    void *msg_ref;
    ExtErr16(const char *msg);
    virtual ~ExtErr16();
};
struct __attribute__((visibility("default"))) ExtErr08 {
    ExtErr08();
    virtual ~ExtErr08();
};
struct __attribute__((visibility("default"))) ExtErr24 {
    void *a;
    void *b;
    ExtErr24(const char *msg);
    virtual ~ExtErr24();
};
struct __attribute__((visibility("default"))) ExtErr32 {
    void *a;
    void *b;
    void *c;
    ExtErr32(const char *msg);
    virtual ~ExtErr32();
};

extern "C" {
__attribute__((noreturn)) void lx_throw_err16_msg(const char *msg) {
    throw ExtErr16(msg);
}
__attribute__((noreturn)) void lx_throw_err08(void) {
    throw ExtErr08();
}
__attribute__((noreturn)) void lx_throw_err24_msg(const char *msg) {
    throw ExtErr24(msg);
}
__attribute__((noreturn)) void lx_throw_err32_msg(const char *msg) {
    throw ExtErr32(msg);
}
}
