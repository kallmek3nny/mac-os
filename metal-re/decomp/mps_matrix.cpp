/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * MPSMatrix.framework (Apple Metal BLAS / GEMM matrix engine:
 * large-GEMM 1024x1024x1024 dispatch threshold, 24/32/48-byte matrix
 * descriptor array getters, and matrix accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

bool mmx_is_large_gemm(void *self, uint64_t m, uint64_t n, uint64_t k) {
    (void)self;
    return n > 1024ULL && k > 1024ULL && m > 1024ULL;
}

struct S24 { uint64_t w[3]; };
struct S32 { uint64_t w[4]; };
struct S48 { uint64_t w[6]; };

S24 mmx_get_s24_idx(const char *self, uint64_t idx) {
    const S24 *arr = *(const S24 *const *)(self + 8);
    return arr[idx];
}
S32 mmx_get_s32_idx(const char *self, uint64_t idx) {
    const S32 *arr = *(const S32 *const *)(self + 8);
    return arr[idx];
}
S48 mmx_get_s48_idx(const char *self, uint64_t idx) {
    const S48 *arr = *(const S48 *const *)(self + 8);
    return arr[idx];
}

float mmx_get_ldr_s0_10(const char *p) { return *(const float *)(p + 0x10); }
float mmx_get_ldr_s0_14(const char *p) { return *(const float *)(p + 0x14); }
float mmx_get_ldr_s0_8(const char *p) { return *(const float *)(p + 0x8); }
float mmx_get_ldr_s0_c(const char *p) { return *(const float *)(p + 0xc); }
uint32_t mmx_const_w0_0(void) { return (uint32_t)0LL; }
uint64_t mmx_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t mmx_get_ldr_x0_18(const char *p) { return *(const uint64_t *)(p + 0x18); }
uint64_t mmx_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t mmx_get_ldr_x0_28(const char *p) { return *(const uint64_t *)(p + 0x28); }
uint64_t mmx_get_ldr_x0_30(const char *p) { return *(const uint64_t *)(p + 0x30); }
uint64_t mmx_get_ldr_x0_38(const char *p) { return *(const uint64_t *)(p + 0x38); }
uint64_t mmx_get_ldr_x0_8(const char *p) { return *(const uint64_t *)(p + 0x8); }
void mmx_set2_str_x2_18(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x18) = v; }
void mmx_set_str_s0_10(char *p, float v) { *(float *)(p + 0x10) = v; }
void mmx_set_str_s0_14(char *p, float v) { *(float *)(p + 0x14) = v; }
void mmx_set_str_s0_8(char *p, float v) { *(float *)(p + 0x8) = v; }
void mmx_set_str_s0_c(char *p, float v) { *(float *)(p + 0xc) = v; }
}
