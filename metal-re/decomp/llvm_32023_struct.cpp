/* Instruction-matching pure-raw 3..6-insn C++ decompilation of 26B131-arm64e-libLLVM-32023.macho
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
Pair64 l3s_pair_0(const char *p) { return { *(const uint64_t *)(p + 0x0), *(const uint64_t *)(p + 0x8) }; }
Pair64 l3s_pair_10(const char *p) { return { *(const uint64_t *)(p + 0x10), *(const uint64_t *)(p + 0x18) }; }
Pair64 l3s_pair_38(const char *p) { return { *(const uint64_t *)(p + 0x38), *(const uint64_t *)(p + 0x40) }; }
Pair64 l3s_pair_40(const char *p) { return { *(const uint64_t *)(p + 0x40), *(const uint64_t *)(p + 0x48) }; }
Pair64 l3s_pair_68(const char *p) { return { *(const uint64_t *)(p + 0x68), *(const uint64_t *)(p + 0x70) }; }
S32 l3s_get32_10(const char *p) { return *(const S32 *)(p + 0x10); }
bool l3s_cmpi_ldr_w8_10_eq_1(const char *p) { return *(const uint32_t *)(p + 0x10) == (uint32_t)0x1; }
bool l3s_cmpi_ldr_w8_20_eq_0(const char *p) { return *(const uint32_t *)(p + 0x20) == (uint32_t)0x0; }
bool l3s_cmpi_ldr_w8_220_eq_1(const char *p) { return *(const uint32_t *)(p + 0x220) == (uint32_t)0x1; }
bool l3s_cmpi_ldr_w8_24_hi_181(const char *p) { return *(const uint32_t *)(p + 0x24) > (uint32_t)0x181; }
bool l3s_cmpi_ldr_w8_28_eq_2(const char *p) { return *(const uint32_t *)(p + 0x28) == (uint32_t)0x2; }
bool l3s_cmpi_ldr_w8_28_eq_3(const char *p) { return *(const uint32_t *)(p + 0x28) == (uint32_t)0x3; }
bool l3s_cmpi_ldr_w8_28_eq_4(const char *p) { return *(const uint32_t *)(p + 0x28) == (uint32_t)0x4; }
bool l3s_cmpi_ldr_w8_28_hi_1(const char *p) { return *(const uint32_t *)(p + 0x28) > (uint32_t)0x1; }
bool l3s_cmpi_ldr_w8_28_hi_3(const char *p) { return *(const uint32_t *)(p + 0x28) > (uint32_t)0x3; }
bool l3s_cmpi_ldr_w8_28_ne_0(const char *p) { return *(const uint32_t *)(p + 0x28) != (uint32_t)0x0; }
bool l3s_cmpi_ldr_w8_3c_eq_1(const char *p) { return *(const uint32_t *)(p + 0x3c) == (uint32_t)0x1; }
bool l3s_cmpi_ldr_w8_40_eq_0(const char *p) { return *(const uint32_t *)(p + 0x40) == (uint32_t)0x0; }
bool l3s_cmpi_ldr_w8_40_eq_1(const char *p) { return *(const uint32_t *)(p + 0x40) == (uint32_t)0x1; }
bool l3s_cmpi_ldr_w8_40_eq_2(const char *p) { return *(const uint32_t *)(p + 0x40) == (uint32_t)0x2; }
bool l3s_cmpi_ldr_w8_40_eq_3(const char *p) { return *(const uint32_t *)(p + 0x40) == (uint32_t)0x3; }
bool l3s_cmpi_ldr_w8_40_eq_4(const char *p) { return *(const uint32_t *)(p + 0x40) == (uint32_t)0x4; }
bool l3s_cmpi_ldr_w8_40_hi_1(const char *p) { return *(const uint32_t *)(p + 0x40) > (uint32_t)0x1; }
bool l3s_cmpi_ldr_w8_40_hi_4(const char *p) { return *(const uint32_t *)(p + 0x40) > (uint32_t)0x4; }
bool l3s_cmpi_ldr_w8_40_ne_0(const char *p) { return *(const uint32_t *)(p + 0x40) != (uint32_t)0x0; }
bool l3s_cmpi_ldr_w8_8_eq_0(const char *p) { return *(const uint32_t *)(p + 0x8) == (uint32_t)0x0; }
bool l3s_cmpi_ldr_w8_8_eq_1(const char *p) { return *(const uint32_t *)(p + 0x8) == (uint32_t)0x1; }
bool l3s_cmpi_ldr_w8_8_eq_b(const char *p) { return *(const uint32_t *)(p + 0x8) == (uint32_t)0xb; }
bool l3s_cmpi_ldr_w8_8_hi_3(const char *p) { return *(const uint32_t *)(p + 0x8) > (uint32_t)0x3; }
bool l3s_cmpi_ldr_w8_8_hi_ff(const char *p) { return *(const uint32_t *)(p + 0x8) > (uint32_t)0xff; }
bool l3s_cmpi_ldr_w8_8_ne_0(const char *p) { return *(const uint32_t *)(p + 0x8) != (uint32_t)0x0; }
bool l3s_cmpi_ldr_w8_e0_eq_8(const char *p) { return *(const uint32_t *)(p + 0xe0) == (uint32_t)0x8; }
bool l3s_cmpi_ldr_x8_0_eq_0(const char *p) { return *(const uint64_t *)(p + 0x0) == (uint64_t)0x0; }
bool l3s_cmpi_ldr_x8_0_ne_0(const char *p) { return *(const uint64_t *)(p + 0x0) != (uint64_t)0x0; }
bool l3s_cmpi_ldr_x8_18_eq_8(const char *p) { return *(const uint64_t *)(p + 0x18) == (uint64_t)0x8; }
bool l3s_cmpi_ldr_x8_20_eq_0(const char *p) { return *(const uint64_t *)(p + 0x20) == (uint64_t)0x0; }
bool l3s_cmpi_ldr_x8_30_ne_0(const char *p) { return *(const uint64_t *)(p + 0x30) != (uint64_t)0x0; }
bool l3s_cmpi_ldr_x8_38_ne_0(const char *p) { return *(const uint64_t *)(p + 0x38) != (uint64_t)0x0; }
bool l3s_cmpi_ldr_x8_50_eq_0(const char *p) { return *(const uint64_t *)(p + 0x50) == (uint64_t)0x0; }
bool l3s_cmpi_ldr_x8_60_ne_0(const char *p) { return *(const uint64_t *)(p + 0x60) != (uint64_t)0x0; }
bool l3s_cmpi_ldr_x8_68_ne_0(const char *p) { return *(const uint64_t *)(p + 0x68) != (uint64_t)0x0; }
bool l3s_cmpi_ldr_x8_88_ne_0(const char *p) { return *(const uint64_t *)(p + 0x88) != (uint64_t)0x0; }
bool l3s_cmpi_ldr_x8_8_eq_0(const char *p) { return *(const uint64_t *)(p + 0x8) == (uint64_t)0x0; }
bool l3s_cmpi_ldrb_w8_10_eq_16(const char *p) { return *(const uint8_t *)(p + 0x10) == (uint8_t)0x16; }
bool l3s_cmpi_ldrb_w8_10_eq_c(const char *p) { return *(const uint8_t *)(p + 0x10) == (uint8_t)0xc; }
bool l3s_cmpi_ldrb_w8_10_lo_15(const char *p) { return *(const uint8_t *)(p + 0x10) < (uint8_t)0x15; }
bool l3s_cmpi_ldrb_w8_11_hi_fd(const char *p) { return *(const uint8_t *)(p + 0x11) > (uint8_t)0xfd; }
bool l3s_cmpi_ldrb_w8_3c_eq_0(const char *p) { return *(const uint8_t *)(p + 0x3c) == (uint8_t)0x0; }
bool l3s_cmpi_ldrb_w8_c_eq_1(const char *p) { return *(const uint8_t *)(p + 0xc) == (uint8_t)0x1; }
bool l3s_cmpi_ldrh_w8_18_eq_f(const char *p) { return *(const uint16_t *)(p + 0x18) == (uint16_t)0xf; }
bool l3s_cmpr_ldr_x8_8_eq_x1(const char *p, uint64_t v) { return *(const uint64_t *)(p + 0x8) == v; }
int64_t l3s_veclen_asr_90_4(const char *p) { int64_t a = *(const int64_t *)(p + 0x90); int64_t b = *(const int64_t *)(p + 0x98); return (b - a) >> 4; }
uint16_t l3s_pimpl_ldrh_w0_0_2(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint16_t *)(q + 0x2); }
uint32_t l3s_bfadd_ldr_w8_50_1(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x50)) + 0x1U; }
uint32_t l3s_bfand_ldr_w8_10_1(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x10)) & 0x1U; }
uint32_t l3s_bfand_ldr_w8_14_ffff(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x14)) & 0x7ffffffU; }
uint32_t l3s_bfand_ldrb_w8_2_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x2)) & 0x1U; }
uint32_t l3s_bfand_ldrb_w8_4f_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x4f)) & 0x1U; }
uint32_t l3s_bfand_ldrb_w8_50_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x50)) & 0x1U; }
uint32_t l3s_bfand_ldrh_w8_0_1(const char *p) { return (uint32_t)(*(const uint16_t *)(p + 0x0)) & 0x1U; }
uint32_t l3s_bfand_ldrh_w8_12_1(const char *p) { return (uint32_t)(*(const uint16_t *)(p + 0x12)) & 0x1U; }
uint32_t l3s_bflsr_ldr_w8_8_8(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x8)) >> 8U; }
uint32_t l3s_bflsr_ldr_w8_f0_1f(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0xf0)) >> 31U; }
uint32_t l3s_bflsr_ldrb_w8_0_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x0)) >> 1U; }
uint32_t l3s_bflsr_ldrb_w8_11_7(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x11)) >> 7U; }
uint32_t l3s_bflsr_ldrb_w8_8_7(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x8)) >> 7U; }
uint32_t l3s_bflsr_ldrb_w8_c_7(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0xc)) >> 7U; }
uint32_t l3s_bflsr_ldrb_w8_e0_7(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0xe0)) >> 7U; }
uint32_t l3s_bflsr_ldrh_w8_0_a(const char *p) { return (uint32_t)(*(const uint16_t *)(p + 0x0)) >> 10U; }
uint32_t l3s_bfsub_ldr_w8_c_1(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0xc)) - 0x1U; }
uint32_t l3s_bfubfx_ldr_20_4_2(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x20)) >> 4U) & 0x3U; }
uint32_t l3s_bfubfx_ldr_20_6_2(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x20)) >> 6U) & 0x3U; }
uint32_t l3s_bfubfx_ldr_20_8_2(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x20)) >> 8U) & 0x3U; }
uint32_t l3s_bfubfx_ldr_20_a_3(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x20)) >> 10U) & 0x7U; }
uint32_t l3s_bfubfx_ldr_8_9_1(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x8)) >> 9U) & 0x1U; }
uint32_t l3s_bfubfx_ldr_8_a_1(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x8)) >> 10U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_0_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x0)) >> 2U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_11_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x11)) >> 2U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_11_3_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x11)) >> 3U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_11_4_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x11)) >> 4U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_11_5_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x11)) >> 5U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_11_6_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x11)) >> 6U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_4f_1_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x4f)) >> 1U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_4f_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x4f)) >> 2U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_4f_3_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x4f)) >> 3U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_4f_4_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x4f)) >> 4U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_4f_5_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x4f)) >> 5U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_50_1_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x50)) >> 1U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_8_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x8)) >> 2U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_8_6_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x8)) >> 6U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_c_6_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0xc)) >> 6U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_d_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0xd)) >> 2U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_d_3_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0xd)) >> 3U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_d_4_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0xd)) >> 4U) & 0x1U; }
uint32_t l3s_bfubfx_ldrb_e4_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0xe4)) >> 2U) & 0x1U; }
uint32_t l3s_bfubfx_ldrh_0_8_1(const char *p) { return ((uint32_t)(*(const uint16_t *)(p + 0x0)) >> 8U) & 0x1U; }
uint32_t l3s_bfubfx_ldrh_0_9_1(const char *p) { return ((uint32_t)(*(const uint16_t *)(p + 0x0)) >> 9U) & 0x1U; }
uint32_t l3s_bfubfx_ldrh_12_1_1(const char *p) { return ((uint32_t)(*(const uint16_t *)(p + 0x12)) >> 1U) & 0x1U; }
uint32_t l3s_bfubfx_ldrh_12_2_3(const char *p) { return ((uint32_t)(*(const uint16_t *)(p + 0x12)) >> 2U) & 0x7U; }
uint32_t l3s_bfubfx_ldrh_12_2_a(const char *p) { return ((uint32_t)(*(const uint16_t *)(p + 0x12)) >> 2U) & 0x3ffU; }
uint32_t l3s_bfubfx_ldrh_12_3_1(const char *p) { return ((uint32_t)(*(const uint16_t *)(p + 0x12)) >> 3U) & 0x1U; }
uint32_t l3s_bfubfx_ldrh_12_4_4(const char *p) { return ((uint32_t)(*(const uint16_t *)(p + 0x12)) >> 4U) & 0xfU; }
uint32_t l3s_bfubfx_ldrh_12_4_a(const char *p) { return ((uint32_t)(*(const uint16_t *)(p + 0x12)) >> 4U) & 0x3ffU; }
uint32_t l3s_bfubfx_ldrh_12_5_3(const char *p) { return ((uint32_t)(*(const uint16_t *)(p + 0x12)) >> 5U) & 0x7U; }
uint32_t l3s_pbfand_ldr_0_4_3f(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x4) & 0x3fU; }
uint32_t l3s_pbfand_ldrb_0_2_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x2) & 0x1U; }
uint32_t l3s_pbfand_ldrb_0_3_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x3) & 0x1U; }
uint32_t l3s_pbfand_ldrb_0_7_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x7) & 0x1U; }
uint32_t l3s_pbfubfx_ldr_0_0_1a_3(const char *p) { const char *q = *(const char *const *)(p + 0x0); return ((uint32_t)(*(const uint32_t *)(q + 0x0)) >> 26U) & 0x7U; }
uint32_t l3s_pbfubfx_ldr_0_4_8_6(const char *p) { const char *q = *(const char *const *)(p + 0x0); return ((uint32_t)(*(const uint32_t *)(q + 0x4)) >> 8U) & 0x3fU; }
uint32_t l3s_pbfubfx_ldr_20_30_2_1(const char *p) { const char *q = *(const char *const *)(p + 0x20); return ((uint32_t)(*(const uint32_t *)(q + 0x30)) >> 2U) & 0x1U; }
uint32_t l3s_pbfubfx_ldrb_0_2_1_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return ((uint32_t)(*(const uint8_t *)(q + 0x2)) >> 1U) & 0x1U; }
uint32_t l3s_pbfubfx_ldrb_0_2_2_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return ((uint32_t)(*(const uint8_t *)(q + 0x2)) >> 2U) & 0x1U; }
uint32_t l3s_pbfubfx_ldrb_0_2_3_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return ((uint32_t)(*(const uint8_t *)(q + 0x2)) >> 3U) & 0x1U; }
uint32_t l3s_pbfubfx_ldrb_0_2_4_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return ((uint32_t)(*(const uint8_t *)(q + 0x2)) >> 4U) & 0x1U; }
uint32_t l3s_pbfubfx_ldrb_0_2_5_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return ((uint32_t)(*(const uint8_t *)(q + 0x2)) >> 5U) & 0x1U; }
uint32_t l3s_pbfubfx_ldrb_0_2_6_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return ((uint32_t)(*(const uint8_t *)(q + 0x2)) >> 6U) & 0x1U; }
uint32_t l3s_pbfubfx_ldrb_0_3_1_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return ((uint32_t)(*(const uint8_t *)(q + 0x3)) >> 1U) & 0x1U; }
uint32_t l3s_pbfubfx_ldrb_0_3_5_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return ((uint32_t)(*(const uint8_t *)(q + 0x3)) >> 5U) & 0x1U; }
uint32_t l3s_pbfubfx_ldrb_0_3_6_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return ((uint32_t)(*(const uint8_t *)(q + 0x3)) >> 6U) & 0x1U; }
uint32_t l3s_pbfubfx_ldrb_0_4_6_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return ((uint32_t)(*(const uint8_t *)(q + 0x4)) >> 6U) & 0x1U; }
uint32_t l3s_pbfubfx_ldrb_0_5_6_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return ((uint32_t)(*(const uint8_t *)(q + 0x5)) >> 6U) & 0x1U; }
uint32_t l3s_pimpl_ldr_w0_0_10(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x10); }
uint32_t l3s_pimpl_ldr_w0_0_30(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x30); }
uint32_t l3s_pimpl_ldr_w0_0_4(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x4); }
uint32_t l3s_pimpl_ldr_w0_0_8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x8); }
uint32_t l3s_pimpl_ldr_w0_30_8(const char *p) { const char *q = *(const char *const *)(p + 0x30); return *(const uint32_t *)(q + 0x8); }
uint32_t l3s_pimpl_ldr_w0_70_228(const char *p) { const char *q = *(const char *const *)(p + 0x70); return *(const uint32_t *)(q + 0x228); }
uint32_t l3s_pimpl_ldr_w0_70_c(const char *p) { const char *q = *(const char *const *)(p + 0x70); return *(const uint32_t *)(q + 0xc); }
uint64_t l3s_bfadd_ldr_x8_0_10(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x10ULL; }
uint64_t l3s_bfadd_ldr_x8_0_18(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x18ULL; }
uint64_t l3s_bfadd_ldr_x8_0_270(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x270ULL; }
uint64_t l3s_bfadd_ldr_x8_0_628(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x628ULL; }
uint64_t l3s_bfadd_ldr_x8_0_640(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x640ULL; }
uint64_t l3s_bfadd_ldr_x8_0_658(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x658ULL; }
uint64_t l3s_bfadd_ldr_x8_0_670(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x670ULL; }
uint64_t l3s_bfadd_ldr_x8_0_688(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x688ULL; }
uint64_t l3s_bfadd_ldr_x8_0_6a0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x6a0ULL; }
uint64_t l3s_bfadd_ldr_x8_0_6b8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x6b8ULL; }
uint64_t l3s_bfadd_ldr_x8_0_6d0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x6d0ULL; }
uint64_t l3s_bfadd_ldr_x8_0_6e8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x6e8ULL; }
uint64_t l3s_bfadd_ldr_x8_0_700(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x700ULL; }
uint64_t l3s_bfadd_ldr_x8_0_718(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x718ULL; }
uint64_t l3s_bfadd_ldr_x8_0_730(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x730ULL; }
uint64_t l3s_bfadd_ldr_x8_0_748(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x748ULL; }
uint64_t l3s_bfadd_ldr_x8_0_760(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x760ULL; }
uint64_t l3s_bfadd_ldr_x8_0_778(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x778ULL; }
uint64_t l3s_bfadd_ldr_x8_0_790(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x790ULL; }
uint64_t l3s_bfadd_ldr_x8_0_7a8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x7a8ULL; }
uint64_t l3s_bfadd_ldr_x8_0_7c0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x7c0ULL; }
uint64_t l3s_bfadd_ldr_x8_0_7d8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x7d8ULL; }
uint64_t l3s_bfadd_ldr_x8_0_b8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0xb8ULL; }
uint64_t l3s_bfadd_ldr_x8_0_d0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0xd0ULL; }
uint64_t l3s_bfand_ldr_x8_8_fff8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) & 0xfffffffffffffff8ULL; }
uint64_t l3s_bfsub_ldr_x8_50_18(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x50)) - 0x18ULL; }
uint64_t l3s_pimpl_ldr_x0_0_10(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x10); }
uint64_t l3s_pimpl_ldr_x0_0_18(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x18); }
uint64_t l3s_pimpl_ldr_x0_0_38(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x38); }
uint64_t l3s_pimpl_ldr_x0_0_40(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x40); }
uint64_t l3s_pimpl_ldr_x0_0_48(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x48); }
uint64_t l3s_pimpl_ldr_x0_0_8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x8); }
uint64_t l3s_pimpl_ldr_x0_0_80(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x80); }
uint64_t l3s_pimpl_ldr_x0_10_0(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint64_t *)(q + 0x0); }
uint64_t l3s_pimpl_ldr_x0_18_20(const char *p) { const char *q = *(const char *const *)(p + 0x18); return *(const uint64_t *)(q + 0x20); }
uint64_t l3s_pimpl_ldr_x0_20_0(const char *p) { const char *q = *(const char *const *)(p + 0x20); return *(const uint64_t *)(q + 0x0); }
uint64_t l3s_pimpl_ldr_x0_20_10(const char *p) { const char *q = *(const char *const *)(p + 0x20); return *(const uint64_t *)(q + 0x10); }
uint64_t l3s_pimpl_ldr_x0_28_38(const char *p) { const char *q = *(const char *const *)(p + 0x28); return *(const uint64_t *)(q + 0x38); }
uint64_t l3s_pimpl_ldr_x0_38_28(const char *p) { const char *q = *(const char *const *)(p + 0x38); return *(const uint64_t *)(q + 0x28); }
uint64_t l3s_pimpl_ldr_x0_40_8(const char *p) { const char *q = *(const char *const *)(p + 0x40); return *(const uint64_t *)(q + 0x8); }
uint64_t l3s_pimpl_ldr_x0_8_0(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x0); }
uint8_t l3s_pimpl_ldrb_w0_0_0(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x0); }
uint8_t l3s_pimpl_ldrb_w0_0_1(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x1); }
uint8_t l3s_pimpl_ldrb_w0_0_3c8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x3c8); }
uint8_t l3s_pimpl_ldrb_w0_0_4a(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x4a); }
uint8_t l3s_pimpl_ldrb_w0_0_4a0(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x4a0); }
uint8_t l3s_pimpl_ldrb_w0_0_51(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x51); }
uint8_t l3s_pimpl_ldrb_w0_0_6(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x6); }
uint8_t l3s_pimpl_ldrb_w0_0_78(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x78); }
uint8_t l3s_pimpl_ldrb_w0_0_a68(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0xa68); }
uint8_t l3s_pimpl_ldrb_w0_10_15(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint8_t *)(q + 0x15); }
uint8_t l3s_pimpl_ldrb_w0_a0_18(const char *p) { const char *q = *(const char *const *)(p + 0xa0); return *(const uint8_t *)(q + 0x18); }
void l3s_bfi_ldr_20_w1_8_2(char *p, uint32_t v) { uint32_t cur = *(const uint32_t *)(p + 0x20); *(uint32_t *)(p + 0x20) = (uint32_t)((cur & ~0x300U) | ((v & 0x3U) << 8U)); }
void l3s_bfi_ldrb_11_w1_1_31(char *p, uint32_t v) { uint8_t cur = *(const uint8_t *)(p + 0x11); *(uint8_t *)(p + 0x11) = (uint8_t)((cur & ~0xfffffffeU) | ((v & 0x7fffffffU) << 1U)); }
void l3s_pimpls1_str_w1_90_0(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x90); *(uint32_t *)(q + 0x0) = v; }
void l3s_pimpls1_str_x1_0_8(char *p, uint64_t v) { char *q = *(char *const *)(p + 0x0); *(uint64_t *)(q + 0x8) = v; }
void l3s_pimpls1_str_x1_0_a70(char *p, uint64_t v) { char *q = *(char *const *)(p + 0x0); *(uint64_t *)(q + 0xa70) = v; }
void l3s_pimpls1_strb_w1_0_3c8(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x0); *(uint8_t *)(q + 0x3c8) = v; }
void l3s_pimpls1_strb_w1_0_51(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x0); *(uint8_t *)(q + 0x51) = v; }
void l3s_pimpls1_strb_w1_0_78(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x0); *(uint8_t *)(q + 0x78) = v; }
void l3s_pimpls1_strb_w1_0_a68(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x0); *(uint8_t *)(q + 0xa68) = v; }
void l3s_rmw_add_w8_10_1(char *p) { *(uint32_t *)(p + 0x10) += 0x1; }
void l3s_rmw_add_w8_8_1(char *p) { *(uint32_t *)(p + 0x8) += 0x1; }
void l3s_rmw_sub_w8_8_1(char *p) { *(uint32_t *)(p + 0x8) -= 0x1; }
void l3s_st2_str_0_strb_8(char *p, uint64_t a, uint8_t b) { *(uint64_t *)(p + 0x0) = a; *(uint8_t *)(p + 0x8) = b; }
void l3s_st2_strb_0_strb_1(char *p, uint8_t a, uint8_t b) { *(uint8_t *)(p + 0x0) = a; *(uint8_t *)(p + 0x1) = b; }
void l3s_st2_strb_120_strb_121(char *p, uint8_t a, uint8_t b) { *(uint8_t *)(p + 0x120) = a; *(uint8_t *)(p + 0x121) = b; }
void l3s_stimm_str_0_m1(char *p) { *(uint32_t *)(p + 0x0) = (uint32_t)-1; }
void l3s_stimm_strb_0_1(char *p) { *(uint8_t *)(p + 0x0) = (uint8_t)1; }
void l3s_stimm_strb_160_1(char *p) { *(uint8_t *)(p + 0x160) = (uint8_t)1; }
void l3s_stimm_strb_50_1(char *p) { *(uint8_t *)(p + 0x50) = (uint8_t)1; }
void l3s_stimm_strb_5d_1(char *p) { *(uint8_t *)(p + 0x5d) = (uint8_t)1; }
void l3s_z2_str_0_str_8(char *p) { *(uint32_t *)(p + 0x0) = 0; *(uint32_t *)(p + 0x8) = 0; }
}
