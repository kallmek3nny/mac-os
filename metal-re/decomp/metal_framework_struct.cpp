/* Instruction-matching pure-raw 3..6-insn C++ decompilation of Metal.macho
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
Pair64 mfs_pair_18(const char *p) { return { *(const uint64_t *)(p + 0x18), *(const uint64_t *)(p + 0x20) }; }
Pair64 mfs_pair_28(const char *p) { return { *(const uint64_t *)(p + 0x28), *(const uint64_t *)(p + 0x30) }; }
Pair64 mfs_pair_30(const char *p) { return { *(const uint64_t *)(p + 0x30), *(const uint64_t *)(p + 0x38) }; }
Pair64 mfs_pair_50(const char *p) { return { *(const uint64_t *)(p + 0x50), *(const uint64_t *)(p + 0x58) }; }
Pair64 mfs_pair_68(const char *p) { return { *(const uint64_t *)(p + 0x68), *(const uint64_t *)(p + 0x70) }; }
Pair64 mfs_pair_78(const char *p) { return { *(const uint64_t *)(p + 0x78), *(const uint64_t *)(p + 0x80) }; }
Pair64 mfs_pair_88(const char *p) { return { *(const uint64_t *)(p + 0x88), *(const uint64_t *)(p + 0x90) }; }
Pair64 mfs_pair_98(const char *p) { return { *(const uint64_t *)(p + 0x98), *(const uint64_t *)(p + 0xa0) }; }
Pair64 mfs_pair_a8(const char *p) { return { *(const uint64_t *)(p + 0xa8), *(const uint64_t *)(p + 0xb0) }; }
Pair64 mfs_pair_b8(const char *p) { return { *(const uint64_t *)(p + 0xb8), *(const uint64_t *)(p + 0xc0) }; }
S24 mfs_get24_10(const char *p) { return *(const S24 *)(p + 0x10); }
S24 mfs_get24_150(const char *p) { return *(const S24 *)(p + 0x150); }
S24 mfs_get24_170(const char *p) { return *(const S24 *)(p + 0x170); }
S24 mfs_get24_28(const char *p) { return *(const S24 *)(p + 0x28); }
S24 mfs_get24_2c0(const char *p) { return *(const S24 *)(p + 0x2c0); }
S24 mfs_get24_50(const char *p) { return *(const S24 *)(p + 0x50); }
S24 mfs_get24_68(const char *p) { return *(const S24 *)(p + 0x68); }
S24 mfs_get24_8(const char *p) { return *(const S24 *)(p + 0x8); }
S24 mfs_get24_80(const char *p) { return *(const S24 *)(p + 0x80); }
S24 mfs_get24_98(const char *p) { return *(const S24 *)(p + 0x98); }
S24 mfs_get24_e0(const char *p) { return *(const S24 *)(p + 0xe0); }
S24 mfs_get24_e8(const char *p) { return *(const S24 *)(p + 0xe8); }
S32 mfs_get32_50(const char *p) { return *(const S32 *)(p + 0x50); }
bool mfs_cmpi_ldr_x8_18_eq_0(const char *p) { return *(const uint64_t *)(p + 0x18) == (uint64_t)0x0; }
bool mfs_cmpi_ldr_x8_8_eq_0(const char *p) { return *(const uint64_t *)(p + 0x8) == (uint64_t)0x0; }
bool mfs_cmpi_ldr_x8_8_ne_0(const char *p) { return *(const uint64_t *)(p + 0x8) != (uint64_t)0x0; }
bool mfs_cmpi_ldr_x8_b0_hi_1(const char *p) { return *(const uint64_t *)(p + 0xb0) > (uint64_t)0x1; }
bool mfs_cmpi_ldr_x8_c0_ne_0(const char *p) { return *(const uint64_t *)(p + 0xc0) != (uint64_t)0x0; }
uint32_t mfs_bfand_ldr_w8_20_1(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x20)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_10_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x10)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_111_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x111)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_112_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x112)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_115_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x115)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_11_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x11)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_129_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x129)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_18_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x18)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_202_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x202)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_20_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x20)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_28_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x28)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_2a1_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x2a1)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_40_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x40)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_42_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x42)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_48_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x48)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_60_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x60)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_61_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x61)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_62_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x62)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_98_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x98)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_9_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x9)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_a1_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0xa1)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_a_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0xa)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_b_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0xb)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_c_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0xc)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_d_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0xd)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_e_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0xe)) & 0x1U; }
uint32_t mfs_bfand_ldrb_w8_f_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0xf)) & 0x1U; }
uint32_t mfs_bflsr_ldrb_w8_111_7(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x111)) >> 7U; }
uint32_t mfs_bflsr_ldrb_w8_114_7(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x114)) >> 7U; }
uint32_t mfs_bflsr_ldrb_w8_11_7(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x11)) >> 7U; }
uint32_t mfs_bflsr_ldrb_w8_44_7(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x44)) >> 7U; }
uint32_t mfs_bflsr_ldrb_w8_47_7(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x47)) >> 7U; }
uint32_t mfs_bflsr_ldrb_w8_a2_7(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0xa2)) >> 7U; }
uint32_t mfs_bfubfx_ldr_110_11_8(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x110)) >> 17U) & 0xffU; }
uint32_t mfs_bfubfx_ldr_44_e_8(const char *p) { return ((uint32_t)(*(const uint32_t *)(p + 0x44)) >> 14U) & 0xffU; }
uint32_t mfs_bfubfx_ldrb_110_4_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x110)) >> 4U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_111_1_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x111)) >> 1U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_111_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x111)) >> 2U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_111_5_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x111)) >> 5U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_111_6_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x111)) >> 6U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_113_4_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x113)) >> 4U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_114_4_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x114)) >> 4U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_114_5_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x114)) >> 5U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_114_6_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x114)) >> 6U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_12_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x12)) >> 2U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_12_6_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x12)) >> 6U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_13_1_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x13)) >> 1U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_13_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x13)) >> 2U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_20_1_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x20)) >> 1U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_20_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x20)) >> 2U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_44_4_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x44)) >> 4U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_44_5_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x44)) >> 5U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_44_6_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x44)) >> 6U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_45_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x45)) >> 2U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_45_3_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x45)) >> 3U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_45_4_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x45)) >> 4U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_45_5_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x45)) >> 5U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_47_1_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x47)) >> 1U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_47_6_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x47)) >> 6U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_48_1_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x48)) >> 1U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_48_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x48)) >> 2U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_48_3_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x48)) >> 3U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_48_4_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x48)) >> 4U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_49_1_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x49)) >> 1U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_49_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x49)) >> 2U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_8_1_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x8)) >> 1U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_8_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x8)) >> 2U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_a1_1_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0xa1)) >> 1U) & 0x1U; }
uint32_t mfs_bfubfx_ldrb_a1_2_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0xa1)) >> 2U) & 0x1U; }
uint32_t mfs_c32_24d7c1e6(void) { return 0x24d7c1e6U; }
uint32_t mfs_c32_44517db3(void) { return 0x44517db3U; }
uint32_t mfs_pbfand_ldrb_10_48_1(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint8_t *)(q + 0x48) & 0x1U; }
uint32_t mfs_pbfubfx_ldrb_10_48_1_1(const char *p) { const char *q = *(const char *const *)(p + 0x10); return ((uint32_t)(*(const uint8_t *)(q + 0x48)) >> 1U) & 0x1U; }
uint32_t mfs_pbfubfx_ldrb_10_48_2_1(const char *p) { const char *q = *(const char *const *)(p + 0x10); return ((uint32_t)(*(const uint8_t *)(q + 0x48)) >> 2U) & 0x1U; }
uint32_t mfs_pimpl_ldr_w0_10_38(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint32_t *)(q + 0x38); }
uint32_t mfs_pimpl_ldr_w0_10_3c(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint32_t *)(q + 0x3c); }
uint32_t mfs_pimpl_ldr_w0_10_4(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint32_t *)(q + 0x4); }
uint32_t mfs_pimpl_ldr_w0_10_8(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint32_t *)(q + 0x8); }
uint32_t mfs_pimpl_ldr_w0_8_0(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint32_t *)(q + 0x0); }
uint64_t mfs_bfadd_ldr_x8_8_18(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) + 0x18ULL; }
uint64_t mfs_bfand_ldr_x8_110_3(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x110)) & 0x3ULL; }
uint64_t mfs_bfand_ldr_x8_30_f(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x30)) & 0xfULL; }
uint64_t mfs_bfand_ldr_x8_38_f(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x38)) & 0xfULL; }
uint64_t mfs_bfand_ldr_x8_80_f(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x80)) & 0xfULL; }
uint64_t mfs_bfand_ldr_x8_8_3(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) & 0x3ULL; }
uint64_t mfs_bflsr_ldr_x8_8_2a(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) >> 42ULL; }
uint64_t mfs_pimpl_ldr_x0_10_40(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint64_t *)(q + 0x40); }
uint64_t mfs_pimpl_ldr_x0_18_0(const char *p) { const char *q = *(const char *const *)(p + 0x18); return *(const uint64_t *)(q + 0x0); }
uint64_t mfs_pimpl_ldr_x0_18_10(const char *p) { const char *q = *(const char *const *)(p + 0x18); return *(const uint64_t *)(q + 0x10); }
uint64_t mfs_pimpl_ldr_x0_18_18(const char *p) { const char *q = *(const char *const *)(p + 0x18); return *(const uint64_t *)(q + 0x18); }
uint64_t mfs_pimpl_ldr_x0_18_28(const char *p) { const char *q = *(const char *const *)(p + 0x18); return *(const uint64_t *)(q + 0x28); }
uint64_t mfs_pimpl_ldr_x0_18_30(const char *p) { const char *q = *(const char *const *)(p + 0x18); return *(const uint64_t *)(q + 0x30); }
uint64_t mfs_pimpl_ldr_x0_18_38(const char *p) { const char *q = *(const char *const *)(p + 0x18); return *(const uint64_t *)(q + 0x38); }
uint64_t mfs_pimpl_ldr_x0_18_40(const char *p) { const char *q = *(const char *const *)(p + 0x18); return *(const uint64_t *)(q + 0x40); }
uint64_t mfs_pimpl_ldr_x0_18_48(const char *p) { const char *q = *(const char *const *)(p + 0x18); return *(const uint64_t *)(q + 0x48); }
uint64_t mfs_pimpl_ldr_x0_18_50(const char *p) { const char *q = *(const char *const *)(p + 0x18); return *(const uint64_t *)(q + 0x50); }
uint64_t mfs_pimpl_ldr_x0_18_8(const char *p) { const char *q = *(const char *const *)(p + 0x18); return *(const uint64_t *)(q + 0x8); }
uint64_t mfs_pimpl_ldr_x0_8_0(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x0); }
uint64_t mfs_pimpl_ldr_x0_8_10(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x10); }
uint8_t mfs_pimpl_ldrb_w0_18_20(const char *p) { const char *q = *(const char *const *)(p + 0x18); return *(const uint8_t *)(q + 0x20); }
void mfs_bfi_ldr_10_w2_12_3(char *p, void *sel, uint32_t v) { (void)sel; uint32_t cur = *(const uint32_t *)(p + 0x10); *(uint32_t *)(p + 0x10) = (uint32_t)((cur & ~0x7000U) | ((v & 0x7U) << 12U)); }
void mfs_bfi_ldr_10_w2_16_2(char *p, void *sel, uint32_t v) { (void)sel; uint32_t cur = *(const uint32_t *)(p + 0x10); *(uint32_t *)(p + 0x10) = (uint32_t)((cur & ~0x30000U) | ((v & 0x3U) << 16U)); }
void mfs_bfi_ldr_10_w2_19_3(char *p, void *sel, uint32_t v) { (void)sel; uint32_t cur = *(const uint32_t *)(p + 0x10); *(uint32_t *)(p + 0x10) = (uint32_t)((cur & ~0x380000U) | ((v & 0x7U) << 19U)); }
void mfs_bfi_ldr_10_w2_23_2(char *p, void *sel, uint32_t v) { (void)sel; uint32_t cur = *(const uint32_t *)(p + 0x10); *(uint32_t *)(p + 0x10) = (uint32_t)((cur & ~0x1800000U) | ((v & 0x3U) << 23U)); }
void mfs_bfi_ldr_10_w2_6_3(char *p, void *sel, uint32_t v) { (void)sel; uint32_t cur = *(const uint32_t *)(p + 0x10); *(uint32_t *)(p + 0x10) = (uint32_t)((cur & ~0x1c0U) | ((v & 0x7U) << 6U)); }
void mfs_bfi_ldr_10_w2_9_3(char *p, void *sel, uint32_t v) { (void)sel; uint32_t cur = *(const uint32_t *)(p + 0x10); *(uint32_t *)(p + 0x10) = (uint32_t)((cur & ~0xe00U) | ((v & 0x7U) << 9U)); }
void mfs_pimpls2_str_x2_18_0(char *p, void *sel, uint64_t v) { (void)sel; char *q = *(char *const *)(p + 0x18); *(uint64_t *)(q + 0x0) = v; }
void mfs_pimpls2_str_x2_18_18(char *p, void *sel, uint64_t v) { (void)sel; char *q = *(char *const *)(p + 0x18); *(uint64_t *)(q + 0x18) = v; }
void mfs_pimpls2_str_x2_18_28(char *p, void *sel, uint64_t v) { (void)sel; char *q = *(char *const *)(p + 0x18); *(uint64_t *)(q + 0x28) = v; }
void mfs_pimpls2_str_x2_18_38(char *p, void *sel, uint64_t v) { (void)sel; char *q = *(char *const *)(p + 0x18); *(uint64_t *)(q + 0x38) = v; }
void mfs_pimpls2_str_x2_18_40(char *p, void *sel, uint64_t v) { (void)sel; char *q = *(char *const *)(p + 0x18); *(uint64_t *)(q + 0x40) = v; }
void mfs_pimpls2_str_x2_18_48(char *p, void *sel, uint64_t v) { (void)sel; char *q = *(char *const *)(p + 0x18); *(uint64_t *)(q + 0x48) = v; }
void mfs_pimpls2_str_x2_18_50(char *p, void *sel, uint64_t v) { (void)sel; char *q = *(char *const *)(p + 0x18); *(uint64_t *)(q + 0x50) = v; }
void mfs_pimpls2_strb_w2_18_20(char *p, void *sel, uint8_t v) { (void)sel; char *q = *(char *const *)(p + 0x18); *(uint8_t *)(q + 0x20) = v; }
void mfs_set24_150(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0x150) = *v; }
void mfs_set24_170(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0x170) = *v; }
void mfs_set24_28(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0x28) = *v; }
void mfs_set24_2c0(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0x2c0) = *v; }
void mfs_set24_50(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0x50) = *v; }
void mfs_set24_68(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0x68) = *v; }
void mfs_set24_8(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0x8) = *v; }
void mfs_set24_80(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0x80) = *v; }
void mfs_set24_98(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0x98) = *v; }
void mfs_set24_e0(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0xe0) = *v; }
void mfs_set24_e8(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0xe8) = *v; }
void mfs_st2_str_170_str_174(char *p, uint32_t a, uint32_t b) { *(uint32_t *)(p + 0x170) = a; *(uint32_t *)(p + 0x174) = b; }
}
