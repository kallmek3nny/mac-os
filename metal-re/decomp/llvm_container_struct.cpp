/* Instruction-matching pure-raw 3..6-insn C++ decompilation of 26B131-arm64e-libLLVMContainer.macho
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
Pair64 lcs_pair_48(const char *p) { return { *(const uint64_t *)(p + 0x48), *(const uint64_t *)(p + 0x50) }; }
Pair64 lcs_pair_68(const char *p) { return { *(const uint64_t *)(p + 0x68), *(const uint64_t *)(p + 0x70) }; }
bool lcs_cmpi_ldr_w8_18_eq_9(const char *p) { return *(const uint32_t *)(p + 0x18) == (uint32_t)0x9; }
bool lcs_cmpi_ldr_w8_20_eq_8(const char *p) { return *(const uint32_t *)(p + 0x20) == (uint32_t)0x8; }
bool lcs_cmpi_ldr_w8_28_eq_0(const char *p) { return *(const uint32_t *)(p + 0x28) == (uint32_t)0x0; }
bool lcs_cmpi_ldr_w8_28_eq_1(const char *p) { return *(const uint32_t *)(p + 0x28) == (uint32_t)0x1; }
bool lcs_cmpi_ldr_w8_28_eq_1a(const char *p) { return *(const uint32_t *)(p + 0x28) == (uint32_t)0x1a; }
bool lcs_cmpi_ldr_w8_28_eq_2(const char *p) { return *(const uint32_t *)(p + 0x28) == (uint32_t)0x2; }
bool lcs_cmpi_ldr_w8_28_eq_3(const char *p) { return *(const uint32_t *)(p + 0x28) == (uint32_t)0x3; }
bool lcs_cmpi_ldr_w8_28_eq_4(const char *p) { return *(const uint32_t *)(p + 0x28) == (uint32_t)0x4; }
bool lcs_cmpi_ldr_w8_28_eq_5(const char *p) { return *(const uint32_t *)(p + 0x28) == (uint32_t)0x5; }
bool lcs_cmpi_ldr_w8_28_eq_6(const char *p) { return *(const uint32_t *)(p + 0x28) == (uint32_t)0x6; }
bool lcs_cmpi_ldr_w8_28_eq_9(const char *p) { return *(const uint32_t *)(p + 0x28) == (uint32_t)0x9; }
bool lcs_cmpi_ldr_w8_28_eq_e(const char *p) { return *(const uint32_t *)(p + 0x28) == (uint32_t)0xe; }
bool lcs_cmpi_ldr_w8_28_hi_1(const char *p) { return *(const uint32_t *)(p + 0x28) > (uint32_t)0x1; }
bool lcs_cmpi_ldr_w8_28_hi_4(const char *p) { return *(const uint32_t *)(p + 0x28) > (uint32_t)0x4; }
bool lcs_cmpi_ldr_w8_28_ne_0(const char *p) { return *(const uint32_t *)(p + 0x28) != (uint32_t)0x0; }
bool lcs_cmpi_ldr_w8_38_eq_0(const char *p) { return *(const uint32_t *)(p + 0x38) == (uint32_t)0x0; }
bool lcs_cmpi_ldr_w8_8_hi_ff(const char *p) { return *(const uint32_t *)(p + 0x8) > (uint32_t)0xff; }
bool lcs_cmpi_ldr_x8_20_ne_0(const char *p) { return *(const uint64_t *)(p + 0x20) != (uint64_t)0x0; }
bool lcs_cmpi_ldr_x8_40_ne_0(const char *p) { return *(const uint64_t *)(p + 0x40) != (uint64_t)0x0; }
bool lcs_cmpi_ldr_x8_58_ne_0(const char *p) { return *(const uint64_t *)(p + 0x58) != (uint64_t)0x0; }
bool lcs_cmpi_ldr_x8_60_ne_0(const char *p) { return *(const uint64_t *)(p + 0x60) != (uint64_t)0x0; }
bool lcs_cmpi_ldrb_w8_8_eq_1(const char *p) { return *(const uint8_t *)(p + 0x8) == (uint8_t)0x1; }
bool lcs_cmpi_ldrb_w8_8_eq_5(const char *p) { return *(const uint8_t *)(p + 0x8) == (uint8_t)0x5; }
bool lcs_cmpi_ldrb_w8_c_eq_1(const char *p) { return *(const uint8_t *)(p + 0xc) == (uint8_t)0x1; }
bool lcs_cmpi_ldrh_w8_18_eq_b(const char *p) { return *(const uint16_t *)(p + 0x18) == (uint16_t)0xb; }
bool lcs_cmpr_ldr_x8_8_eq_x1(const char *p, uint64_t v) { return *(const uint64_t *)(p + 0x8) == v; }
uint32_t lcs_bfand_ldr_w8_44_f(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x44)) & 0xfU; }
uint32_t lcs_bfand_ldrb_w8_200_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x200)) & 0x1U; }
uint32_t lcs_bfand_ldrb_w8_68_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x68)) & 0x1U; }
uint32_t lcs_bfand_ldrh_w8_a_1(const char *p) { return (uint32_t)(*(const uint16_t *)(p + 0xa)) & 0x1U; }
uint32_t lcs_bflsr_ldr_w8_30_1(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x30)) >> 1U; }
uint32_t lcs_bflsr_ldr_w8_30_1f(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x30)) >> 31U; }
uint32_t lcs_bflsr_ldr_w8_8_8(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x8)) >> 8U; }
uint32_t lcs_bflsr_ldrb_w8_20_7(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x20)) >> 7U; }
uint32_t lcs_bflsr_ldrb_w8_9_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x9)) >> 1U; }
uint32_t lcs_bflsr_ldrh_w8_a_2(const char *p) { return (uint32_t)(*(const uint16_t *)(p + 0xa)) >> 2U; }
uint32_t lcs_bfsub_ldr_w8_30_1(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x30)) - 0x1U; }
uint32_t lcs_bfsub_ldr_w8_c_1(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0xc)) - 0x1U; }
uint32_t lcs_bfubfx_ldr_34_5_2(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x34)) >> 5U) & 0x3U; }
uint32_t lcs_bfubfx_ldr_44_4_4(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x44)) >> 4U) & 0xfU; }
uint32_t lcs_bfubfx_ldr_44_8_2(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x44)) >> 8U) & 0x3U; }
uint32_t lcs_bfubfx_ldr_44_a_6(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x44)) >> 10U) & 0x3fU; }
uint32_t lcs_bfubfx_ldr_8_9_1(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x8)) >> 9U) & 0x1U; }
uint32_t lcs_bfubfx_ldrb_24_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x24)) >> 2U) & 0x1U; }
uint32_t lcs_bfubfx_ldrb_68_1_3(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x68)) >> 1U) & 0x7U; }
uint32_t lcs_bfubfx_ldrb_68_4_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x68)) >> 4U) & 0x1U; }
uint32_t lcs_bfubfx_ldrb_9_1_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x9)) >> 1U) & 0x1U; }
uint32_t lcs_bfubfx_ldrb_9_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x9)) >> 2U) & 0x1U; }
uint32_t lcs_bfubfx_ldrb_9_3_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x9)) >> 3U) & 0x1U; }
uint32_t lcs_bfubfx_ldrb_9_4_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x9)) >> 4U) & 0x1U; }
uint32_t lcs_bfubfx_ldrb_9_5_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x9)) >> 5U) & 0x1U; }
uint32_t lcs_pbfubfx_ldr_20_30_2_1(const char *p) { const char *q = *(const char *const *)(p + 0x20); return ((uint32_t)(*(const uint32_t *)(q + 0x30)) >> 2U) & 0x1U; }
uint32_t lcs_pbfubfx_ldrb_30_7d_5_1(const char *p) { const char *q = *(const char *const *)(p + 0x30); return ((uint32_t)(*(const uint8_t *)(q + 0x7d)) >> 5U) & 0x1U; }
uint32_t lcs_pimpl_ldr_w0_0_18(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x18); }
uint32_t lcs_pimpl_ldr_w0_0_8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x8); }
uint32_t lcs_pimpl_ldr_w0_108_10(const char *p) { const char *q = *(const char *const *)(p + 0x108); return *(const uint32_t *)(q + 0x10); }
uint32_t lcs_pimpl_ldr_w0_48_148(const char *p) { const char *q = *(const char *const *)(p + 0x48); return *(const uint32_t *)(q + 0x148); }
uint32_t lcs_pimpl_ldr_w0_8_20(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint32_t *)(q + 0x20); }
uint64_t lcs_bfadd_ldr_x8_0_2f0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x2f0ULL; }
uint64_t lcs_bfadd_ldr_x8_0_308(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x308ULL; }
uint64_t lcs_bfadd_ldr_x8_0_320(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x320ULL; }
uint64_t lcs_bfadd_ldr_x8_0_338(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x338ULL; }
uint64_t lcs_bfadd_ldr_x8_0_350(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x350ULL; }
uint64_t lcs_bfadd_ldr_x8_0_368(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x368ULL; }
uint64_t lcs_bfadd_ldr_x8_0_380(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x380ULL; }
uint64_t lcs_bfadd_ldr_x8_0_398(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x398ULL; }
uint64_t lcs_bfadd_ldr_x8_0_3b0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x3b0ULL; }
uint64_t lcs_bfadd_ldr_x8_0_3c8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x3c8ULL; }
uint64_t lcs_bfadd_ldr_x8_0_3e0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x3e0ULL; }
uint64_t lcs_bfadd_ldr_x8_0_3f8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x3f8ULL; }
uint64_t lcs_bfadd_ldr_x8_0_410(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x410ULL; }
uint64_t lcs_bfadd_ldr_x8_0_428(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x428ULL; }
uint64_t lcs_bfadd_ldr_x8_0_440(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x440ULL; }
uint64_t lcs_bfadd_ldr_x8_0_8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x8ULL; }
uint64_t lcs_bfadd_ldr_x8_0_88(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x88ULL; }
uint64_t lcs_pimpl_ldr_x0_0_40(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x40); }
uint64_t lcs_pimpl_ldr_x0_0_48(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x48); }
uint64_t lcs_pimpl_ldr_x0_0_50(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x50); }
uint64_t lcs_pimpl_ldr_x0_0_58(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x58); }
uint64_t lcs_pimpl_ldr_x0_0_8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x8); }
uint64_t lcs_pimpl_ldr_x0_20_0(const char *p) { const char *q = *(const char *const *)(p + 0x20); return *(const uint64_t *)(q + 0x0); }
uint64_t lcs_pimpl_ldr_x0_28_18(const char *p) { const char *q = *(const char *const *)(p + 0x28); return *(const uint64_t *)(q + 0x18); }
uint64_t lcs_pimpl_ldr_x0_8_0(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x0); }
uint64_t lcs_veclen_lsr_10_5(const char *p) { uint64_t a = *(const uint64_t *)(p + 0x10); uint64_t b = *(const uint64_t *)(p + 0x18); return (b - a) >> 5; }
uint8_t lcs_pimpl_ldrb_w0_0_32(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x32); }
uint8_t lcs_pimpl_ldrb_w0_0_e98(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0xe98); }
void lcs_bfi_ldr_34_w1_5_2(char *p, uint32_t v) { uint32_t cur = *(const uint32_t *)(p + 0x34); *(uint32_t *)(p + 0x34) = (uint32_t)((cur & ~0x60U) | ((v & 0x3U) << 5U)); }
void lcs_bfi_ldrh_a_w1_2_30(char *p, uint32_t v) { uint16_t cur = *(const uint16_t *)(p + 0xa); *(uint16_t *)(p + 0xa) = (uint16_t)((cur & ~0xfffffffcU) | ((v & 0x3fffffffU) << 2U)); }
void lcs_pimpls1_str_w1_8_230(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x8); *(uint32_t *)(q + 0x230) = v; }
void lcs_rmw_add_w8_8_1(char *p) { *(uint32_t *)(p + 0x8) += 0x1; }
void lcs_rmw_sub_x8_20_4(char *p) { *(uint64_t *)(p + 0x20) -= 0x4; }
void lcs_st2_strb_18_strb_19(char *p, uint8_t a, uint8_t b) { *(uint8_t *)(p + 0x18) = a; *(uint8_t *)(p + 0x19) = b; }
void lcs_stimm_strb_18_1(char *p) { *(uint8_t *)(p + 0x18) = (uint8_t)1; }
void lcs_stimm_strb_1a9_1(char *p) { *(uint8_t *)(p + 0x1a9) = (uint8_t)1; }
void lcs_stimm_strb_59_1(char *p) { *(uint8_t *)(p + 0x59) = (uint8_t)1; }
void lcs_stimm_strb_8_1(char *p) { *(uint8_t *)(p + 0x8) = (uint8_t)1; }
void lcs_stimm_strb_9_1(char *p) { *(uint8_t *)(p + 0x9) = (uint8_t)1; }
}
