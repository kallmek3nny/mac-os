/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * MPSImage.framework (Apple Metal image processing kernels:
 * convolution tile-size selector, aligned feature-channel count,
 * 0.8f threshold constant, and 60+ image filter accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

float mi_ret_08f(void) { return 0.8f; }

uint64_t mi_align_ch4(void *self, uint64_t ch) {
    (void)self;
    return ((ch >> 4) & 0xffffffffffffffcULL) + 4ULL;
}

uint64_t mi_tile_factor_2_or_4(void *self, uint64_t w, uint64_t h, uint32_t flag) {
    (void)self;
    bool big = (w > 5ULL) && (flag != 0U) && (h > 5ULL);
    return big ? 4ULL : 2ULL;
}

float mi_get_ldr_s0_24(const char *p) { return *(const float *)(p + 0x24); }
float mi_get_ldr_s0_30(const char *p) { return *(const float *)(p + 0x30); }
float mi_get_ldr_s0_40(const char *p) { return *(const float *)(p + 0x40); }
float mi_get_ldr_s0_44(const char *p) { return *(const float *)(p + 0x44); }
float mi_get_ldr_s0_50(const char *p) { return *(const float *)(p + 0x50); }
float mi_get_ldr_s0_8(const char *p) { return *(const float *)(p + 0x8); }
float mi_get_ldr_s0_c(const char *p) { return *(const float *)(p + 0xc); }
uint32_t mi_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t mi_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t mi_const_w0_3(void) { return (uint32_t)3LL; }
uint32_t mi_const_w0_4(void) { return (uint32_t)4LL; }
uint32_t mi_const_w0_7f(void) { return (uint32_t)127LL; }
uint64_t mi_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t mi_get_ldr_x0_18(const char *p) { return *(const uint64_t *)(p + 0x18); }
uint64_t mi_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t mi_get_ldr_x0_28(const char *p) { return *(const uint64_t *)(p + 0x28); }
uint64_t mi_get_ldr_x0_30(const char *p) { return *(const uint64_t *)(p + 0x30); }
uint64_t mi_get_ldr_x0_38(const char *p) { return *(const uint64_t *)(p + 0x38); }
uint64_t mi_get_ldr_x0_40(const char *p) { return *(const uint64_t *)(p + 0x40); }
uint64_t mi_get_ldr_x0_48(const char *p) { return *(const uint64_t *)(p + 0x48); }
uint64_t mi_get_ldr_x0_58(const char *p) { return *(const uint64_t *)(p + 0x58); }
uint8_t mi_get_ldrb_w0_20(const char *p) { return *(const uint8_t *)(p + 0x20); }
uint8_t mi_get_ldrb_w0_8(const char *p) { return *(const uint8_t *)(p + 0x8); }
uint8_t mi_get_ldrb_w0_9(const char *p) { return *(const uint8_t *)(p + 0x9); }
void mi_set2_str_x2_10(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x10) = v; }
void mi_set2_str_x2_18(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x18) = v; }
void mi_set2_str_x2_20(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x20) = v; }
void mi_set2_str_x2_28(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x28) = v; }
void mi_set2_str_x2_30(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x30) = v; }
void mi_set2_str_x2_38(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x38) = v; }
void mi_set2_str_x2_40(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x40) = v; }
void mi_set2_str_x2_48(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x48) = v; }
void mi_set2_str_x2_58(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x58) = v; }
void mi_set2_strb_w2_20(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x20) = v; }
void mi_set2_strb_w2_8(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x8) = v; }
void mi_set2_strb_w2_9(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x9) = v; }
void mi_set_str_s0_24(char *p, float v) { *(float *)(p + 0x24) = v; }
void mi_set_str_s0_30(char *p, float v) { *(float *)(p + 0x30) = v; }
void mi_set_str_s0_40(char *p, float v) { *(float *)(p + 0x40) = v; }
void mi_set_str_s0_44(char *p, float v) { *(float *)(p + 0x44) = v; }
void mi_set_str_s0_50(char *p, float v) { *(float *)(p + 0x50) = v; }
void mi_set_str_s0_8(char *p, float v) { *(float *)(p + 0x8) = v; }
void mi_set_str_s0_c(char *p, float v) { *(float *)(p + 0xc) = v; }
}
