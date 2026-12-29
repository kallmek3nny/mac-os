/* Instruction-matching pure-raw 3..6-insn C++ decompilation of 26B131-arm64e-MetalPerformanceShadersGraph.macho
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
Pair64 mgs_pair_0(const char *p) { return { *(const uint64_t *)(p + 0x0), *(const uint64_t *)(p + 0x8) }; }
Pair64 mgs_pair_10(const char *p) { return { *(const uint64_t *)(p + 0x10), *(const uint64_t *)(p + 0x18) }; }
Pair64 mgs_pair_20(const char *p) { return { *(const uint64_t *)(p + 0x20), *(const uint64_t *)(p + 0x28) }; }
Pair64 mgs_pair_30(const char *p) { return { *(const uint64_t *)(p + 0x30), *(const uint64_t *)(p + 0x38) }; }
Pair64 mgs_pair_8(const char *p) { return { *(const uint64_t *)(p + 0x8), *(const uint64_t *)(p + 0x10) }; }
bool mgs_cmpi_ldr_w8_1fc_ne_0(const char *p) { return *(const uint32_t *)(p + 0x1fc) != (uint32_t)0x0; }
bool mgs_cmpi_ldr_w8_30_eq_0(const char *p) { return *(const uint32_t *)(p + 0x30) == (uint32_t)0x0; }
bool mgs_cmpi_ldr_w8_40_hi_1(const char *p) { return *(const uint32_t *)(p + 0x40) > (uint32_t)0x1; }
bool mgs_cmpi_ldr_w8_44_ne_0(const char *p) { return *(const uint32_t *)(p + 0x44) != (uint32_t)0x0; }
bool mgs_cmpi_ldr_w8_8_eq_0(const char *p) { return *(const uint32_t *)(p + 0x8) == (uint32_t)0x0; }
bool mgs_cmpi_ldr_w8_8_eq_1(const char *p) { return *(const uint32_t *)(p + 0x8) == (uint32_t)0x1; }
bool mgs_cmpi_ldr_w8_8c_eq_0(const char *p) { return *(const uint32_t *)(p + 0x8c) == (uint32_t)0x0; }
bool mgs_cmpi_ldr_w8_c_ne_0(const char *p) { return *(const uint32_t *)(p + 0xc) != (uint32_t)0x0; }
bool mgs_cmpi_ldr_x8_0_eq_0(const char *p) { return *(const uint64_t *)(p + 0x0) == (uint64_t)0x0; }
bool mgs_cmpi_ldr_x8_100_ne_0(const char *p) { return *(const uint64_t *)(p + 0x100) != (uint64_t)0x0; }
bool mgs_cmpi_ldr_x8_120_ne_0(const char *p) { return *(const uint64_t *)(p + 0x120) != (uint64_t)0x0; }
bool mgs_cmpi_ldr_x8_158_ne_0(const char *p) { return *(const uint64_t *)(p + 0x158) != (uint64_t)0x0; }
bool mgs_cmpi_ldr_x8_18_ne_0(const char *p) { return *(const uint64_t *)(p + 0x18) != (uint64_t)0x0; }
bool mgs_cmpi_ldr_x8_20_ne_0(const char *p) { return *(const uint64_t *)(p + 0x20) != (uint64_t)0x0; }
bool mgs_cmpi_ldr_x8_28_ne_0(const char *p) { return *(const uint64_t *)(p + 0x28) != (uint64_t)0x0; }
bool mgs_cmpi_ldr_x8_e0_ne_0(const char *p) { return *(const uint64_t *)(p + 0xe0) != (uint64_t)0x0; }
bool mgs_cmpr_ldr_w8_10_eq_w1(const char *p, uint32_t v) { return *(const uint32_t *)(p + 0x10) == v; }
bool mgs_cmpr_ldr_x8_8_eq_x1(const char *p, uint64_t v) { return *(const uint64_t *)(p + 0x8) == v; }
float mgs_pimpl_ldr_s0_118_38(const char *p) { const char *q = *(const char *const *)(p + 0x118); return *(const float *)(q + 0x38); }
float mgs_pimpl_ldr_s0_140_38(const char *p) { const char *q = *(const char *const *)(p + 0x140); return *(const float *)(q + 0x38); }
uint16_t mgs_pimpl_ldrh_w0_0_8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint16_t *)(q + 0x8); }
uint32_t mgs_bfand_ldr_w8_4_ffff(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x4)) & 0x7fffffffU; }
uint32_t mgs_bfand_ldrb_w8_10_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x10)) & 0x1U; }
uint32_t mgs_bfubfx_ldrb_18_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x18)) >> 2U) & 0x1U; }
uint32_t mgs_bfubfx_ldrh_a_c_1(const char *p) { return ((uint32_t)(*(const uint16_t *)(p + 0xa)) >> 12U) & 0x1U; }
uint32_t mgs_c32_1352639(void) { return 0x1352639U; }
uint32_t mgs_pbfand_ldr_0_8_3fffffff(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x8) & 0x3fffffffU; }
uint32_t mgs_pbfubfx_ldrb_e8_73_5_1(const char *p) { const char *q = *(const char *const *)(p + 0xe8); return ((uint32_t)(*(const uint8_t *)(q + 0x73)) >> 5U) & 0x1U; }
uint32_t mgs_pbfubfx_ldrb_f8_73_5_1(const char *p) { const char *q = *(const char *const *)(p + 0xf8); return ((uint32_t)(*(const uint8_t *)(q + 0x73)) >> 5U) & 0x1U; }
uint32_t mgs_pimpl_ldr_w0_0_0(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x0); }
uint32_t mgs_pimpl_ldr_w0_0_10(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x10); }
uint32_t mgs_pimpl_ldr_w0_0_14(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x14); }
uint32_t mgs_pimpl_ldr_w0_0_18(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x18); }
uint32_t mgs_pimpl_ldr_w0_0_1c(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x1c); }
uint32_t mgs_pimpl_ldr_w0_0_28(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x28); }
uint32_t mgs_pimpl_ldr_w0_0_4(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x4); }
uint32_t mgs_pimpl_ldr_w0_0_44(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x44); }
uint32_t mgs_pimpl_ldr_w0_0_8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x8); }
uint32_t mgs_pimpl_ldr_w0_0_98(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x98); }
uint32_t mgs_pimpl_ldr_w0_0_b8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0xb8); }
uint32_t mgs_pimpl_ldr_w0_0_c(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0xc); }
uint32_t mgs_pimpl_ldr_w0_10_190(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint32_t *)(q + 0x190); }
uint32_t mgs_pimpl_ldr_w0_10_8(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint32_t *)(q + 0x8); }
uint32_t mgs_pimpl_ldr_w0_18_190(const char *p) { const char *q = *(const char *const *)(p + 0x18); return *(const uint32_t *)(q + 0x190); }
uint32_t mgs_pimpl_ldr_w0_20_0(const char *p) { const char *q = *(const char *const *)(p + 0x20); return *(const uint32_t *)(q + 0x0); }
uint32_t mgs_pimpl_ldr_w0_20_24(const char *p) { const char *q = *(const char *const *)(p + 0x20); return *(const uint32_t *)(q + 0x24); }
uint32_t mgs_pimpl_ldr_w0_20_8(const char *p) { const char *q = *(const char *const *)(p + 0x20); return *(const uint32_t *)(q + 0x8); }
uint32_t mgs_pimpl_ldr_w0_40_c(const char *p) { const char *q = *(const char *const *)(p + 0x40); return *(const uint32_t *)(q + 0xc); }
uint32_t mgs_pimpl_ldr_w0_48_8(const char *p) { const char *q = *(const char *const *)(p + 0x48); return *(const uint32_t *)(q + 0x8); }
uint32_t mgs_pimpl_ldr_w0_8_0(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint32_t *)(q + 0x0); }
uint32_t mgs_pimpl_ldr_w0_8_10(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint32_t *)(q + 0x10); }
uint32_t mgs_pimpl_ldr_w0_8_208(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint32_t *)(q + 0x208); }
uint32_t mgs_pimpl_ldr_w0_8_8(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint32_t *)(q + 0x8); }
uint32_t mgs_pimpl_ldr_w0_90_8(const char *p) { const char *q = *(const char *const *)(p + 0x90); return *(const uint32_t *)(q + 0x8); }
uint32_t mgs_pimpl_ldr_w0_9a0_190(const char *p) { const char *q = *(const char *const *)(p + 0x9a0); return *(const uint32_t *)(q + 0x190); }
uint32_t mgs_pimpl_ldr_w0_9a8_190(const char *p) { const char *q = *(const char *const *)(p + 0x9a8); return *(const uint32_t *)(q + 0x190); }
uint64_t mgs_bfadd_ldr_x8_0_10(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x10ULL; }
uint64_t mgs_bfadd_ldr_x8_0_100(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x100ULL; }
uint64_t mgs_bfadd_ldr_x8_0_108(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x108ULL; }
uint64_t mgs_bfadd_ldr_x8_0_110(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x110ULL; }
uint64_t mgs_bfadd_ldr_x8_0_118(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x118ULL; }
uint64_t mgs_bfadd_ldr_x8_0_160(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x160ULL; }
uint64_t mgs_bfadd_ldr_x8_0_180(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x180ULL; }
uint64_t mgs_bfadd_ldr_x8_0_188(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x188ULL; }
uint64_t mgs_bfadd_ldr_x8_0_20(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x20ULL; }
uint64_t mgs_bfadd_ldr_x8_0_230(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x230ULL; }
uint64_t mgs_bfadd_ldr_x8_0_28(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x28ULL; }
uint64_t mgs_bfadd_ldr_x8_0_280(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x280ULL; }
uint64_t mgs_bfadd_ldr_x8_0_2a8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x2a8ULL; }
uint64_t mgs_bfadd_ldr_x8_0_40(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x40ULL; }
uint64_t mgs_bfadd_ldr_x8_0_78(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x78ULL; }
uint64_t mgs_bfadd_ldr_x8_0_90(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x90ULL; }
uint64_t mgs_bfadd_ldr_x8_10_20(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x10)) + 0x20ULL; }
uint64_t mgs_bfadd_ldr_x8_10_40(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x10)) + 0x40ULL; }
uint64_t mgs_bfadd_ldr_x8_10_48(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x10)) + 0x48ULL; }
uint64_t mgs_bfadd_ldr_x8_10_50(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x10)) + 0x50ULL; }
uint64_t mgs_bfadd_ldr_x8_10_8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x10)) + 0x8ULL; }
uint64_t mgs_bfadd_ldr_x8_10_a8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x10)) + 0xa8ULL; }
uint64_t mgs_bfadd_ldr_x8_10_c0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x10)) + 0xc0ULL; }
uint64_t mgs_bfadd_ldr_x8_18_10(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x18)) + 0x10ULL; }
uint64_t mgs_bfadd_ldr_x8_18_20(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x18)) + 0x20ULL; }
uint64_t mgs_bfadd_ldr_x8_18_48(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x18)) + 0x48ULL; }
uint64_t mgs_bfadd_ldr_x8_18_a8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x18)) + 0xa8ULL; }
uint64_t mgs_bfadd_ldr_x8_18_c0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x18)) + 0xc0ULL; }
uint64_t mgs_bfadd_ldr_x8_2d8_8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x2d8)) + 0x8ULL; }
uint64_t mgs_bfadd_ldr_x8_2d8_b0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x2d8)) + 0xb0ULL; }
uint64_t mgs_bfadd_ldr_x8_2d8_c8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x2d8)) + 0xc8ULL; }
uint64_t mgs_bfadd_ldr_x8_50_340(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x50)) + 0x340ULL; }
uint64_t mgs_bfadd_ldr_x8_50_868(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x50)) + 0x868ULL; }
uint64_t mgs_bfadd_ldr_x8_8_220(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0x220ULL; }
uint64_t mgs_bfadd_ldr_x8_8_40(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0x40ULL; }
uint64_t mgs_bfadd_ldr_x8_8_48(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0x48ULL; }
uint64_t mgs_bfadd_ldr_x8_8_4c0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0x4c0ULL; }
uint64_t mgs_bfadd_ldr_x8_8_548(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0x548ULL; }
uint64_t mgs_bfadd_ldr_x8_8_560(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0x560ULL; }
uint64_t mgs_bfadd_ldr_x8_8_568(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0x568ULL; }
uint64_t mgs_bfadd_ldr_x8_8_5c8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0x5c8ULL; }
uint64_t mgs_bfadd_ldr_x8_8_600(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0x600ULL; }
uint64_t mgs_bfadd_ldr_x8_8_688(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0x688ULL; }
uint64_t mgs_bfadd_ldr_x8_8_6a0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0x6a0ULL; }
uint64_t mgs_bfadd_ldr_x8_8_80(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0x80ULL; }
uint64_t mgs_bfadd_ldr_x8_8_c0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0xc0ULL; }
uint64_t mgs_bfadd_ldr_x8_8_f0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0xf0ULL; }
uint64_t mgs_bfadd_ldr_x8_90_8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x90)) + 0x8ULL; }
uint64_t mgs_bfadd_ldr_x8_9a0_20(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x9a0)) + 0x20ULL; }
uint64_t mgs_bfadd_ldr_x8_9a0_48(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x9a0)) + 0x48ULL; }
uint64_t mgs_bfadd_ldr_x8_9a0_a8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x9a0)) + 0xa8ULL; }
uint64_t mgs_bfadd_ldr_x8_9a0_c0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x9a0)) + 0xc0ULL; }
uint64_t mgs_bfadd_ldr_x8_9a8_20(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x9a8)) + 0x20ULL; }
uint64_t mgs_bfadd_ldr_x8_9a8_48(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x9a8)) + 0x48ULL; }
uint64_t mgs_bfadd_ldr_x8_9a8_a8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x9a8)) + 0xa8ULL; }
uint64_t mgs_bfadd_ldr_x8_9a8_c0(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x9a8)) + 0xc0ULL; }
uint64_t mgs_bfand_ldr_x8_0_fff8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) & 0xfffffffffffffff8ULL; }
uint64_t mgs_bfand_ldr_x8_18_fff8(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x18)) & 0xfffffffffffffff8ULL; }
uint64_t mgs_pimpl_ldr_x0_0_0(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x0); }
uint64_t mgs_pimpl_ldr_x0_0_10(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x10); }
uint64_t mgs_pimpl_ldr_x0_0_18(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x18); }
uint64_t mgs_pimpl_ldr_x0_0_1a0(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x1a0); }
uint64_t mgs_pimpl_ldr_x0_0_1a8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x1a8); }
uint64_t mgs_pimpl_ldr_x0_0_1b0(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x1b0); }
uint64_t mgs_pimpl_ldr_x0_0_1b8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x1b8); }
uint64_t mgs_pimpl_ldr_x0_0_1c0(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x1c0); }
uint64_t mgs_pimpl_ldr_x0_0_1c8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x1c8); }
uint64_t mgs_pimpl_ldr_x0_0_1d0(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x1d0); }
uint64_t mgs_pimpl_ldr_x0_0_1d8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x1d8); }
uint64_t mgs_pimpl_ldr_x0_0_1f8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x1f8); }
uint64_t mgs_pimpl_ldr_x0_0_20(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x20); }
uint64_t mgs_pimpl_ldr_x0_0_260(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x260); }
uint64_t mgs_pimpl_ldr_x0_0_268(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x268); }
uint64_t mgs_pimpl_ldr_x0_0_270(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x270); }
uint64_t mgs_pimpl_ldr_x0_0_278(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x278); }
uint64_t mgs_pimpl_ldr_x0_0_28(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x28); }
uint64_t mgs_pimpl_ldr_x0_0_30(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x30); }
uint64_t mgs_pimpl_ldr_x0_0_40(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x40); }
uint64_t mgs_pimpl_ldr_x0_0_4a0(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x4a0); }
uint64_t mgs_pimpl_ldr_x0_0_68(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x68); }
uint64_t mgs_pimpl_ldr_x0_0_8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x8); }
uint64_t mgs_pimpl_ldr_x0_10_10(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint64_t *)(q + 0x10); }
uint64_t mgs_pimpl_ldr_x0_10_18(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint64_t *)(q + 0x18); }
uint64_t mgs_pimpl_ldr_x0_10_48(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint64_t *)(q + 0x48); }
uint64_t mgs_pimpl_ldr_x0_10_70(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint64_t *)(q + 0x70); }
uint64_t mgs_pimpl_ldr_x0_268_0(const char *p) { const char *q = *(const char *const *)(p + 0x268); return *(const uint64_t *)(q + 0x0); }
uint64_t mgs_pimpl_ldr_x0_30_0(const char *p) { const char *q = *(const char *const *)(p + 0x30); return *(const uint64_t *)(q + 0x0); }
uint64_t mgs_pimpl_ldr_x0_30_8(const char *p) { const char *q = *(const char *const *)(p + 0x30); return *(const uint64_t *)(q + 0x8); }
uint64_t mgs_pimpl_ldr_x0_8_0(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x0); }
uint64_t mgs_pimpl_ldr_x0_8_10(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x10); }
uint64_t mgs_pimpl_ldr_x0_8_18(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x18); }
uint64_t mgs_pimpl_ldr_x0_8_20(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x20); }
uint64_t mgs_pimpl_ldr_x0_8_358(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x358); }
uint64_t mgs_pimpl_ldr_x0_8_4b0(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x4b0); }
uint8_t mgs_pimpl_ldrb_w0_0_18(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x18); }
uint8_t mgs_pimpl_ldrb_w0_0_28(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x28); }
uint8_t mgs_pimpl_ldrb_w0_0_29(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x29); }
uint8_t mgs_pimpl_ldrb_w0_0_2a(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x2a); }
uint8_t mgs_pimpl_ldrb_w0_0_2b(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x2b); }
uint8_t mgs_pimpl_ldrb_w0_0_30(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x30); }
uint8_t mgs_pimpl_ldrb_w0_0_4(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x4); }
uint8_t mgs_pimpl_ldrb_w0_0_8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0x8); }
uint8_t mgs_pimpl_ldrb_w0_0_c(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint8_t *)(q + 0xc); }
uint8_t mgs_pimpl_ldrb_w0_10_c7(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint8_t *)(q + 0xc7); }
uint8_t mgs_pimpl_ldrb_w0_a0_1d8(const char *p) { const char *q = *(const char *const *)(p + 0xa0); return *(const uint8_t *)(q + 0x1d8); }
void mgs_pimpls1_str_w1_0_44(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x0); *(uint32_t *)(q + 0x44) = v; }
void mgs_pimpls1_str_w1_8_208(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x8); *(uint32_t *)(q + 0x208) = v; }
void mgs_pimpls1_str_x1_0_0(char *p, uint64_t v) { char *q = *(char *const *)(p + 0x0); *(uint64_t *)(q + 0x0) = v; }
void mgs_pimpls1_str_x1_0_2480(char *p, uint64_t v) { char *q = *(char *const *)(p + 0x0); *(uint64_t *)(q + 0x2480) = v; }
void mgs_pimpls1_str_x1_0_298(char *p, uint64_t v) { char *q = *(char *const *)(p + 0x0); *(uint64_t *)(q + 0x298) = v; }
void mgs_pimpls1_str_x1_0_c0(char *p, uint64_t v) { char *q = *(char *const *)(p + 0x0); *(uint64_t *)(q + 0xc0) = v; }
void mgs_pimpls1_str_x1_8_4b0(char *p, uint64_t v) { char *q = *(char *const *)(p + 0x8); *(uint64_t *)(q + 0x4b0) = v; }
void mgs_pimpls1_strb_w1_0_18(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x0); *(uint8_t *)(q + 0x18) = v; }
void mgs_pimpls1_strb_w1_0_28(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x0); *(uint8_t *)(q + 0x28) = v; }
void mgs_pimpls1_strb_w1_0_2a(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x0); *(uint8_t *)(q + 0x2a) = v; }
void mgs_pimpls1_strb_w1_0_8(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x0); *(uint8_t *)(q + 0x8) = v; }
void mgs_pimpls1_strb_w1_0_98(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x0); *(uint8_t *)(q + 0x98) = v; }
void mgs_pimpls1_strb_w1_0_99(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x0); *(uint8_t *)(q + 0x99) = v; }
void mgs_pimpls1_strb_w1_0_9a(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x0); *(uint8_t *)(q + 0x9a) = v; }
void mgs_pimpls1_strb_w1_0_9b(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x0); *(uint8_t *)(q + 0x9b) = v; }
void mgs_pimpls1_strb_w1_0_9c(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x0); *(uint8_t *)(q + 0x9c) = v; }
void mgs_pimpls1_strb_w1_0_9d(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x0); *(uint8_t *)(q + 0x9d) = v; }
void mgs_pimpls1_strb_w1_10_0(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x10); *(uint8_t *)(q + 0x0) = v; }
void mgs_pimpls1_strb_w1_90_18(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x90); *(uint8_t *)(q + 0x18) = v; }
void mgs_pimpls1_strb_w1_90_19(char *p, uint8_t v) { char *q = *(char *const *)(p + 0x90); *(uint8_t *)(q + 0x19) = v; }
void mgs_pimplz_str_wzr_10_190(char *p) { char *q = *(char *const *)(p + 0x10); *(uint32_t *)(q + 0x190) = 0; }
void mgs_pimplz_str_wzr_10_a8(char *p) { char *q = *(char *const *)(p + 0x10); *(uint32_t *)(q + 0xa8) = 0; }
void mgs_pimplz_strb_wzr_28_c0(char *p) { char *q = *(char *const *)(p + 0x28); *(uint8_t *)(q + 0xc0) = 0; }
void mgs_pimplz_strb_wzr_8_0(char *p) { char *q = *(char *const *)(p + 0x8); *(uint8_t *)(q + 0x0) = 0; }
void mgs_rmw_add_w8_128_1(char *p) { *(uint32_t *)(p + 0x128) += 0x1; }
void mgs_rmw_add_w8_18_1(char *p) { *(uint32_t *)(p + 0x18) += 0x1; }
void mgs_rmw_add_w8_198_1(char *p) { *(uint32_t *)(p + 0x198) += 0x1; }
void mgs_rmw_add_w8_1c30_1(char *p) { *(uint32_t *)(p + 0x1c30) += 0x1; }
void mgs_rmw_add_w8_68_1(char *p) { *(uint32_t *)(p + 0x68) += 0x1; }
void mgs_rmw_add_w8_98_2(char *p) { *(uint32_t *)(p + 0x98) += 0x2; }
void mgs_rmw_sub_w8_98_2(char *p) { *(uint32_t *)(p + 0x98) -= 0x2; }
void mgs_st2_str_8_str_10(char *p, uint64_t a, uint32_t b) { *(uint64_t *)(p + 0x8) = a; *(uint32_t *)(p + 0x10) = b; }
void mgs_stimm_str_2c_m1(char *p) { *(uint32_t *)(p + 0x2c) = (uint32_t)-1; }
void mgs_stimm_str_38_m1(char *p) { *(uint32_t *)(p + 0x38) = (uint32_t)-1; }
void mgs_stimm_strb_1c_1(char *p) { *(uint8_t *)(p + 0x1c) = (uint8_t)1; }
void mgs_stimm_strb_38_1(char *p) { *(uint8_t *)(p + 0x38) = (uint8_t)1; }
void mgs_stimm_strb_9c_1(char *p) { *(uint8_t *)(p + 0x9c) = (uint8_t)1; }
void mgs_stimm_strb_e8_1(char *p) { *(uint8_t *)(p + 0xe8) = (uint8_t)1; }
void mgs_z2_str_0_str_8(char *p) { *(uint64_t *)(p + 0x0) = 0; *(uint32_t *)(p + 0x8) = 0; }
void mgs_z2_str_100_str_108(char *p) { *(uint64_t *)(p + 0x100) = 0; *(uint32_t *)(p + 0x108) = 0; }
void mgs_z2_str_18_str_28(char *p) { *(uint64_t *)(p + 0x18) = 0; *(uint64_t *)(p + 0x28) = 0; }
void mgs_z2_str_20_str_10(char *p) { *(uint64_t *)(p + 0x20) = 0; *(uint64_t *)(p + 0x10) = 0; }
void mgs_z2_str_28_str_38(char *p) { *(uint64_t *)(p + 0x28) = 0; *(uint64_t *)(p + 0x38) = 0; }
}
