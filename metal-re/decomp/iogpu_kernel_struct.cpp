/* Instruction-matching pure-raw 3..6-insn C++ decompilation of IOGPUFamily.macho
 * (pimpl field getters/setters, bitfield extractors & setters, 16/24/32-byte
 * struct accessors, vector-length arithmetic, RMW counters, and comparisons).
 */

using int8_t = signed char;
using int16_t = short;
using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int64_t = long long;

struct Pair64 { uint64_t a, b; };
struct S16 { uint64_t w[2]; };
struct S24 { uint64_t w[3]; };
struct S32 { uint64_t w[4]; };

extern "C" {
bool iks_cmpi_ldr_w8_164_eq_0(const char *p) { return *(const uint32_t *)(p + 0x164) == (uint32_t)0x0; }
bool iks_cmpi_ldr_x8_88_ne_0(const char *p) { return *(const uint64_t *)(p + 0x88) != (uint64_t)0x0; }
uint32_t iks_bfand_ldr_w8_24_1(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x24)) & 0x1U; }
uint32_t iks_bfand_ldrb_w8_103_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x103)) & 0x1U; }
uint32_t iks_bfand_ldrb_w8_114_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x114)) & 0x1U; }
uint32_t iks_bfand_ldrb_w8_19d_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x19d)) & 0x1U; }
uint32_t iks_bfubfx_ldr_24_1_1(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x24)) >> 1U) & 0x1U; }
uint32_t iks_bfubfx_ldrh_10_5_1(const char *p) { return ((uint32_t)(*(const uint16_t *)(p + 0x10)) >> 5U) & 0x1U; }
uint32_t iks_c32_e00002bd(void) { return 0xe00002bdU; }
uint32_t iks_c32_e00002c2(void) { return 0xe00002c2U; }
uint32_t iks_c32_e00002eb(void) { return 0xe00002ebU; }
uint32_t iks_pimpl_ldr_w0_10_28(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint32_t *)(q + 0x28); }
uint64_t iks_pimpl_ldr_x0_10_148(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint64_t *)(q + 0x148); }
uint64_t iks_pimpl_ldr_x0_480_28(const char *p) { const char *q = *(const char *const *)(p + 0x480); return *(const uint64_t *)(q + 0x28); }
uint64_t iks_pimpl_ldr_x0_78_50(const char *p) { const char *q = *(const char *const *)(p + 0x78); return *(const uint64_t *)(q + 0x50); }
uint64_t iks_pimpl_ldr_x0_c0_148(const char *p) { const char *q = *(const char *const *)(p + 0xc0); return *(const uint64_t *)(q + 0x148); }
uint64_t iks_pimpl_ldr_x0_d8_0(const char *p) { const char *q = *(const char *const *)(p + 0xd8); return *(const uint64_t *)(q + 0x0); }
void iks_st2_strh_12_str_14(char *p, uint16_t a, uint32_t b) { *(uint16_t *)(p + 0x12) = a; *(uint32_t *)(p + 0x14) = b; }
void iks_stimm_strb_198_1(char *p) { *(uint8_t *)(p + 0x198) = (uint8_t)1; }
void iks_stimm_strb_4c_1(char *p) { *(uint8_t *)(p + 0x4c) = (uint8_t)1; }
}
