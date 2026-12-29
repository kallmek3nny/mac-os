/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * libOpenImageDenoise_device_metal.dylib (OpenImageDenoise Metal GPU backend
 * device accessors & format/index predicates).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

bool oidn_idx_lt_3(void *self, uint32_t idx) {
    (void)self;
    return idx < 3U;
}

uint32_t oidn_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t oidn_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t oidn_const_w0_5(void) { return (uint32_t)5LL; }
uint32_t oidn_get_ldr_w0_50(const char *p) { return *(const uint32_t *)(p + 0x50); }
uint32_t oidn_get_ldr_w0_6c(const char *p) { return *(const uint32_t *)(p + 0x6c); }
uint64_t oidn_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t oidn_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t oidn_get_ldr_x0_38(const char *p) { return *(const uint64_t *)(p + 0x38); }
uint64_t oidn_get_ldr_x0_48(const char *p) { return *(const uint64_t *)(p + 0x48); }
uint64_t oidn_get_ldr_x0_50(const char *p) { return *(const uint64_t *)(p + 0x50); }
uint64_t oidn_get_ldr_x0_60(const char *p) { return *(const uint64_t *)(p + 0x60); }
uint64_t oidn_get_ldr_x0_a0(const char *p) { return *(const uint64_t *)(p + 0xa0); }
uint64_t oidn_get_ldr_x0_c8(const char *p) { return *(const uint64_t *)(p + 0xc8); }
uint8_t oidn_get_ldrb_w0_68(const char *p) { return *(const uint8_t *)(p + 0x68); }
}
