/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * MPSRayIntersector.framework (Apple Metal raytracing intersector:
 * MPSRayDataTypeStride, BVH ceiling division & node count helpers,
 * ray payload byte-size & flag packers, and raytracer accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

uint64_t mri_ray_data_type_stride(uint64_t t) {
    return (t == 3ULL) ? 24ULL : 32ULL;
}

uint32_t mri_ceil_div_18(const char *self, uint32_t n) {
    uint32_t d = *(const uint32_t *)(self + 0x18);
    return (n + d - 1U) / d;
}

uint32_t mri_data_type_bytes(uint32_t bits) {
    if (bits == 0x10U) return 2U;
    return (bits == 0x20U) ? 4U : 1U;
}

uint64_t mri_pack_3flags(void *a, void *b, uint32_t f0, uint32_t f1, uint32_t f2) {
    (void)a; (void)b;
    uint64_t r = (f1 ? 2ULL : 0ULL) | (f0 & 1ULL);
    return r | (f2 ? 4ULL : 0ULL);
}

uint32_t mri_scale_ray_buf(const char *self, uint64_t count) {
    double scale = 1.0;
    if (*(const uint32_t *)(self + 0x34) == 0U && *(const uint32_t *)(self + 4) == 3U)
        scale = 2.0;
    return (uint32_t)(scale * (double)count);
}

uint32_t mri_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t mri_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t mri_const_w0_200000(void) { return (uint32_t)2097152LL; }
uint32_t mri_get_ldr_w0_8(const char *p) { return *(const uint32_t *)(p + 0x8); }
uint64_t mri_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t mri_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t mri_get_ldr_x0_18(const char *p) { return *(const uint64_t *)(p + 0x18); }
uint64_t mri_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t mri_get_ldr_x0_28(const char *p) { return *(const uint64_t *)(p + 0x28); }
uint64_t mri_get_ldr_x0_30(const char *p) { return *(const uint64_t *)(p + 0x30); }
uint64_t mri_get_ldr_x0_38(const char *p) { return *(const uint64_t *)(p + 0x38); }
uint64_t mri_get_ldr_x0_40(const char *p) { return *(const uint64_t *)(p + 0x40); }
uint64_t mri_get_ldr_x0_48(const char *p) { return *(const uint64_t *)(p + 0x48); }
uint64_t mri_get_ldr_x0_8(const char *p) { return *(const uint64_t *)(p + 0x8); }
uint8_t mri_get_ldrb_w0_40(const char *p) { return *(const uint8_t *)(p + 0x40); }
uint8_t mri_get_ldrb_w0_41(const char *p) { return *(const uint8_t *)(p + 0x41); }
uint8_t mri_get_ldrb_w0_42(const char *p) { return *(const uint8_t *)(p + 0x42); }
void mri_set2_str_w2_8(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x8) = v; }
void mri_set2_str_x2_10(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x10) = v; }
void mri_set2_str_x2_18(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x18) = v; }
void mri_set2_str_x2_20(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x20) = v; }
void mri_set2_str_x2_28(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x28) = v; }
void mri_set2_str_x2_30(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x30) = v; }
void mri_set2_str_x2_38(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x38) = v; }
void mri_set2_str_x2_8(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x8) = v; }
}
