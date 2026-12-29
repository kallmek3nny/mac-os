/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * MPSBenchmarkLoop.framework (Apple Metal Performance Shaders benchmark loop:
 * kpc_time_diff, initCounterStats, archString, vector count & 24-byte metric
 * descriptor accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int64_t = long long;
using size_t = unsigned long;

extern "C" {

extern const char mbl_arch_str[];
const char *mbl_get_arch_string(void) { return mbl_arch_str; }

double mbl_kpc_time_diff(const double *a, const double *b) {
    return b[1] - a[1];
}

struct PtrVec { void **beg; void **end; };
int64_t mbl_vec_count_8(const PtrVec *const *self) {
    const PtrVec *v = self[1];
    return (int64_t)(v->end - v->beg);
}

struct S24 { uint64_t a, b, c; };
S24 mbl_get_s24_10(const char *self) { return *(const S24 *)(self + 0x10); }
void mbl_set_s24_10(char *self, void *sel, const S24 *v) { (void)sel; *(S24 *)(self + 0x10) = *v; }
S24 mbl_get_s24_28(const char *self) { return *(const S24 *)(self + 0x28); }
void mbl_set_s24_28(char *self, void *sel, const S24 *v) { (void)sel; *(S24 *)(self + 0x28) = *v; }

double mbl_get_ldr_d0_10(const char *p) { return *(const double *)(p + 0x10); }
double mbl_get_ldr_d0_28(const char *p) { return *(const double *)(p + 0x28); }
double mbl_get_ldr_d0_30(const char *p) { return *(const double *)(p + 0x30); }
double mbl_get_ldr_d0_38(const char *p) { return *(const double *)(p + 0x38); }
uint32_t mbl_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t mbl_const_w0_1(void) { return (uint32_t)1LL; }
uint64_t mbl_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t mbl_get_ldr_x0_110(const char *p) { return *(const uint64_t *)(p + 0x110); }
uint64_t mbl_get_ldr_x0_18(const char *p) { return *(const uint64_t *)(p + 0x18); }
uint64_t mbl_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t mbl_get_ldr_x0_28(const char *p) { return *(const uint64_t *)(p + 0x28); }
uint64_t mbl_get_ldr_x0_30(const char *p) { return *(const uint64_t *)(p + 0x30); }
uint64_t mbl_get_ldr_x0_38(const char *p) { return *(const uint64_t *)(p + 0x38); }
uint64_t mbl_get_ldr_x0_40(const char *p) { return *(const uint64_t *)(p + 0x40); }
uint64_t mbl_get_ldr_x0_48(const char *p) { return *(const uint64_t *)(p + 0x48); }
uint64_t mbl_get_ldr_x0_50(const char *p) { return *(const uint64_t *)(p + 0x50); }
uint64_t mbl_get_ldr_x0_58(const char *p) { return *(const uint64_t *)(p + 0x58); }
uint64_t mbl_get_ldr_x0_60(const char *p) { return *(const uint64_t *)(p + 0x60); }
uint64_t mbl_get_ldr_x0_68(const char *p) { return *(const uint64_t *)(p + 0x68); }
uint64_t mbl_get_ldr_x0_78(const char *p) { return *(const uint64_t *)(p + 0x78); }
uint64_t mbl_get_ldr_x0_8(const char *p) { return *(const uint64_t *)(p + 0x8); }
uint64_t mbl_get_ldr_x0_80(const char *p) { return *(const uint64_t *)(p + 0x80); }
uint64_t mbl_get_ldr_x0_88(const char *p) { return *(const uint64_t *)(p + 0x88); }
uint64_t mbl_get_ldr_x0_90(const char *p) { return *(const uint64_t *)(p + 0x90); }
uint8_t mbl_get_ldrb_w0_3a(const char *p) { return *(const uint8_t *)(p + 0x3a); }
uint8_t mbl_get_ldrb_w0_3b(const char *p) { return *(const uint8_t *)(p + 0x3b); }
uint8_t mbl_get_ldrb_w0_3c(const char *p) { return *(const uint8_t *)(p + 0x3c); }
uint8_t mbl_get_ldrb_w0_d8(const char *p) { return *(const uint8_t *)(p + 0xd8); }
uint8_t mbl_get_ldrb_w0_d9(const char *p) { return *(const uint8_t *)(p + 0xd9); }
uint8_t mbl_get_ldrb_w0_da(const char *p) { return *(const uint8_t *)(p + 0xda); }
void mbl_set2_str_x2_10(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x10) = v; }
void mbl_set2_str_x2_18(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x18) = v; }
void mbl_set2_str_x2_20(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x20) = v; }
void mbl_set2_str_x2_40(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x40) = v; }
void mbl_set2_str_x2_8(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x8) = v; }
void mbl_set2_strb_w2_3b(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x3b) = v; }
void mbl_set2_strb_w2_d8(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xd8) = v; }
void mbl_set2_strb_w2_d9(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xd9) = v; }
void mbl_set2_strb_w2_da(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xda) = v; }
}
