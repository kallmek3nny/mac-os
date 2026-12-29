/* Instruction-matching pure-raw 3..6-insn C++ decompilation of AGXCompilerCore.macho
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
bool acs_cmpi_ldr_w8_15ac_ne_0(const char *p) { return *(const uint32_t *)(p + 0x15ac) != (uint32_t)0x0; }
bool acs_cmpi_ldr_w8_1a6c_ne_0(const char *p) { return *(const uint32_t *)(p + 0x1a6c) != (uint32_t)0x0; }
bool acs_cmpi_ldr_w8_2c_lo_8(const char *p) { return *(const uint32_t *)(p + 0x2c) < (uint32_t)0x8; }
bool acs_cmpi_ldr_x8_1a70_ne_0(const char *p) { return *(const uint64_t *)(p + 0x1a70) != (uint64_t)0x0; }
bool acs_cmpi_ldr_x8_2850_eq_0(const char *p) { return *(const uint64_t *)(p + 0x2850) == (uint64_t)0x0; }
uint32_t acs_bfand_ldr_w8_60_1(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x60)) & 0x1U; }
uint32_t acs_bfand_ldr_w8_68_1(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x68)) & 0x1U; }
uint32_t acs_bfubfx_ldr_12d8_13_1(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x12d8)) >> 19U) & 0x1U; }
uint32_t acs_bfubfx_ldrh_1328_8_1(const char *p) { return ((uint32_t)(*(const uint16_t *)(p + 0x1328)) >> 8U) & 0x1U; }
uint32_t acs_c32_7a120(void) { return 0x7a120U; }
uint32_t acs_pbfand_ldr_1398_10_1(const char *p) { const char *q = *(const char *const *)(p + 0x1398); return *(const uint32_t *)(q + 0x10) & 0x1U; }
uint32_t acs_pbfand_ldrb_12d0_11_1(const char *p) { const char *q = *(const char *const *)(p + 0x12d0); return *(const uint8_t *)(q + 0x11) & 0x1U; }
uint32_t acs_pbfand_ldrb_2848_59_1(const char *p) { const char *q = *(const char *const *)(p + 0x2848); return *(const uint8_t *)(q + 0x59) & 0x1U; }
uint32_t acs_pbfubfx_ldr_12d0_10_3_2(const char *p) { const char *q = *(const char *const *)(p + 0x12d0); return ((uint32_t)(*(const uint32_t *)(q + 0x10)) >> 3U) & 0x3U; }
uint32_t acs_pbfubfx_ldr_12d0_c_4_3(const char *p) { const char *q = *(const char *const *)(p + 0x12d0); return ((uint32_t)(*(const uint32_t *)(q + 0xc)) >> 4U) & 0x7U; }
uint32_t acs_pbfubfx_ldr_1a20_3c_4_3(const char *p) { const char *q = *(const char *const *)(p + 0x1a20); return ((uint32_t)(*(const uint32_t *)(q + 0x3c)) >> 4U) & 0x7U; }
uint32_t acs_pbfubfx_ldr_1a20_44_4_2(const char *p) { const char *q = *(const char *const *)(p + 0x1a20); return ((uint32_t)(*(const uint32_t *)(q + 0x44)) >> 4U) & 0x3U; }
uint32_t acs_pbfubfx_ldr_28_0_4_3(const char *p) { const char *q = *(const char *const *)(p + 0x28); return ((uint32_t)(*(const uint32_t *)(q + 0x0)) >> 4U) & 0x7U; }
uint32_t acs_pbfubfx_ldrb_10_45_1_1(const char *p) { const char *q = *(const char *const *)(p + 0x10); return ((uint32_t)(*(const uint8_t *)(q + 0x45)) >> 1U) & 0x1U; }
uint32_t acs_pbfubfx_ldrb_12d0_10_1_1(const char *p) { const char *q = *(const char *const *)(p + 0x12d0); return ((uint32_t)(*(const uint8_t *)(q + 0x10)) >> 1U) & 0x1U; }
uint32_t acs_pbfubfx_ldrb_12d0_10_5_1(const char *p) { const char *q = *(const char *const *)(p + 0x12d0); return ((uint32_t)(*(const uint8_t *)(q + 0x10)) >> 5U) & 0x1U; }
uint32_t acs_pbfubfx_ldrb_12d0_11_1_1(const char *p) { const char *q = *(const char *const *)(p + 0x12d0); return ((uint32_t)(*(const uint8_t *)(q + 0x11)) >> 1U) & 0x1U; }
uint32_t acs_pbfubfx_ldrb_1398_10_5_1(const char *p) { const char *q = *(const char *const *)(p + 0x1398); return ((uint32_t)(*(const uint8_t *)(q + 0x10)) >> 5U) & 0x1U; }
uint32_t acs_pbfubfx_ldrb_1a20_44_2_1(const char *p) { const char *q = *(const char *const *)(p + 0x1a20); return ((uint32_t)(*(const uint8_t *)(q + 0x44)) >> 2U) & 0x1U; }
uint32_t acs_pbfubfx_ldrb_1a20_44_6_1(const char *p) { const char *q = *(const char *const *)(p + 0x1a20); return ((uint32_t)(*(const uint8_t *)(q + 0x44)) >> 6U) & 0x1U; }
uint32_t acs_pbfubfx_ldrb_1a20_45_1_1(const char *p) { const char *q = *(const char *const *)(p + 0x1a20); return ((uint32_t)(*(const uint8_t *)(q + 0x45)) >> 1U) & 0x1U; }
uint32_t acs_pbfubfx_ldrb_1a28_2_3_1(const char *p) { const char *q = *(const char *const *)(p + 0x1a28); return ((uint32_t)(*(const uint8_t *)(q + 0x2)) >> 3U) & 0x1U; }
uint32_t acs_pbfubfx_ldrb_2848_59_1_1(const char *p) { const char *q = *(const char *const *)(p + 0x2848); return ((uint32_t)(*(const uint8_t *)(q + 0x59)) >> 1U) & 0x1U; }
uint64_t acs_pimpl_ldr_x0_698_98(const char *p) { const char *q = *(const char *const *)(p + 0x698); return *(const uint64_t *)(q + 0x98); }
uint64_t acs_pimpl_ldr_x0_698_a0(const char *p) { const char *q = *(const char *const *)(p + 0x698); return *(const uint64_t *)(q + 0xa0); }
}
