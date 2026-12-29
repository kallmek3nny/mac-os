/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * MPSHost.framework (Apple MPS Host quantization descriptor indexers,
 * initializer, tensor count, and 55+ host runtime accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int64_t = long long;

extern "C" {

int64_t mh_get_zp_idx(const uint8_t *self) {
    if (!self) return -1;
    return self[0x18] ? 1 : -1;
}

int64_t mh_get_minval_idx(const uint8_t *self) {
    if (!self || self[0x19] != 1) return -1;
    return self[0x18] ? 2 : 1;
}

void *mh_quant_desc_init(char *self) {
    *(uint32_t *)(self + 8) = 0x20000008U;
    *(uint64_t *)(self + 0x10) = 1ULL;
    return self;
}

int64_t mh_quant_input_count(const uint8_t *self) {
    if (!self) return 0;
    return (int64_t)self[0x18] + (int64_t)self[0x19] + 1;
}

uint32_t mh_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t mh_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t mh_get_ldr_w0_70(const char *p) { return *(const uint32_t *)(p + 0x70); }
uint32_t mh_get_ldr_w0_8(const char *p) { return *(const uint32_t *)(p + 0x8); }
uint32_t mh_get_ldr_w0_c(const char *p) { return *(const uint32_t *)(p + 0xc); }
uint64_t mh_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t mh_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t mh_get_ldr_x0_18(const char *p) { return *(const uint64_t *)(p + 0x18); }
uint64_t mh_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t mh_get_ldr_x0_28(const char *p) { return *(const uint64_t *)(p + 0x28); }
uint64_t mh_get_ldr_x0_30(const char *p) { return *(const uint64_t *)(p + 0x30); }
uint64_t mh_get_ldr_x0_38(const char *p) { return *(const uint64_t *)(p + 0x38); }
uint64_t mh_get_ldr_x0_40(const char *p) { return *(const uint64_t *)(p + 0x40); }
uint64_t mh_get_ldr_x0_48(const char *p) { return *(const uint64_t *)(p + 0x48); }
uint64_t mh_get_ldr_x0_50(const char *p) { return *(const uint64_t *)(p + 0x50); }
uint64_t mh_get_ldr_x0_60(const char *p) { return *(const uint64_t *)(p + 0x60); }
uint8_t mh_get_ldrb_w0_18(const char *p) { return *(const uint8_t *)(p + 0x18); }
uint8_t mh_get_ldrb_w0_19(const char *p) { return *(const uint8_t *)(p + 0x19); }
uint8_t mh_get_ldrb_w0_74(const char *p) { return *(const uint8_t *)(p + 0x74); }
void mh_set2_str_w2_70(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x70) = v; }
void mh_set2_str_w2_8(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x8) = v; }
void mh_set2_str_w2_c(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0xc) = v; }
void mh_set2_str_x2_10(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x10) = v; }
void mh_set2_str_x2_18(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x18) = v; }
void mh_set2_str_x2_20(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x20) = v; }
void mh_set2_str_x2_28(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x28) = v; }
void mh_set2_str_x2_30(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x30) = v; }
void mh_set2_str_x2_38(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x38) = v; }
void mh_set2_str_x2_40(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x40) = v; }
void mh_set2_str_x2_48(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x48) = v; }
void mh_set2_str_x2_50(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x50) = v; }
void mh_set2_str_x2_60(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x60) = v; }
void mh_set2_strb_w2_18(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x18) = v; }
void mh_set2_strb_w2_19(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x19) = v; }
void mh_set2_strb_w2_74(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x74) = v; }
}
