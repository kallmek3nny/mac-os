/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * libGLDPlugin32023.dylib (Apple's OpenGL-to-Metal-AIR shader compiler plugin:
 * outputBindingNeedsAirVertexOutput, GLDShader binding list / forceLinkBuiltIns /
 * stage attribute accumulators, llvm::compat::getCalledFunction, and helpers).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

bool gldp_output_needs_air_vout(const uint32_t *tok) {
    uint32_t kind = *tok >> 8;
    return (0x20030U >> kind) & 1U;
}

bool gldp_shader_force_link_builtins(uint8_t *self) {
    self[0x9c4] = 1;
    return false;
}

void gldp_tcs_attr_lambda(const void *self, const uint8_t *const *tok, uint32_t *fmt, const size_t *sz) {
    (void)fmt;
    char *shader = *(char *const *)((const char *)self + 8);
    if ((*tok)[1] & 0x40U)
        *(uint32_t *)(shader + 0xa24) += (uint32_t)*sz;
    else
        *(uint32_t *)(shader + 0xa20) += (uint32_t)*sz;
}

void gldp_tes_attr_lambda(const void *self, const uint8_t *const *tok, uint32_t *fmt, const size_t *sz) {
    (void)fmt;
    char *shader = *(char *const *)((const char *)self + 8);
    if ((*tok)[1] & 0x40U)
        *(uint32_t *)(shader + 0xa94) += (uint32_t)*sz;
    else
        *(uint32_t *)(shader + 0xa90) += (uint32_t)*sz;
}

void gldp_vs_attr_lambda(const void *self, const void *tok, void *fmt, const size_t *sz) {
    (void)tok; (void)fmt;
    char *shader = *(char *const *)((const char *)self + 8);
    *(uint32_t *)(shader + 0xa10) += (uint32_t)*sz;
}

void gldp_gs_attr_lambda(const void *self, const void *tok, void *fmt, const size_t *sz) {
    (void)tok; (void)fmt;
    char *shader = *(char *const *)((const char *)self + 8);
    *(uint32_t *)(shader + 0xa1c) += (uint32_t)*sz;
}

bool gldp_char_traits_eq(char a, char b) {
    return a == b;
}

int gldp_func_ptr_call(const void *self, void *const *arg) {
    int (*fn)(void *) = *(int (**)(void *))((const char *)self + 8);
    return fn(*arg);
}

void *gldp_get_called_func(const char *callInst) {
    return *(void *const *)(callInst - 0x20);
}

void *gldp_vs_entry_lambda(const void *self, void *a1, void *const *a2) {
    (void)self; (void)a1;
    return *a2;
}

uint32_t gldp_ret_0(void) { return 0; }
uint32_t gldp_ret_1(void) { return 1; }
}
