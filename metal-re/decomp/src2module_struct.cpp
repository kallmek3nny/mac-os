/* Instruction-matching pure-raw 3..6-insn C++ decompilation of 26B131-arm64e-libsrc2module.macho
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
bool s2s_cmpi_ldr_w8_0_ne_6(const char *p) { return *(const uint32_t *)(p + 0x0) != (uint32_t)0x6; }
bool s2s_cmpi_ldr_w8_178_eq_0(const char *p) { return *(const uint32_t *)(p + 0x178) == (uint32_t)0x0; }
bool s2s_cmpi_ldr_w8_18_eq_13(const char *p) { return *(const uint32_t *)(p + 0x18) == (uint32_t)0x13; }
bool s2s_cmpi_ldr_w8_28_ne_13(const char *p) { return *(const uint32_t *)(p + 0x28) != (uint32_t)0x13; }
bool s2s_cmpi_ldr_w8_28_ne_1a(const char *p) { return *(const uint32_t *)(p + 0x28) != (uint32_t)0x1a; }
bool s2s_cmpi_ldr_w8_8_ne_0(const char *p) { return *(const uint32_t *)(p + 0x8) != (uint32_t)0x0; }
bool s2s_cmpi_ldr_x8_20_eq_0(const char *p) { return *(const uint64_t *)(p + 0x20) == (uint64_t)0x0; }
bool s2s_cmpi_ldr_x8_30_ne_0(const char *p) { return *(const uint64_t *)(p + 0x30) != (uint64_t)0x0; }
bool s2s_cmpi_ldr_x8_70_ne_0(const char *p) { return *(const uint64_t *)(p + 0x70) != (uint64_t)0x0; }
bool s2s_cmpi_ldrh_w8_10_ne_3d(const char *p) { return *(const uint16_t *)(p + 0x10) != (uint16_t)0x3d; }
uint32_t s2s_bfand_ldr_w8_8_1(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x8)) & 0x1U; }
uint32_t s2s_bflsr_ldrb_w8_1d_7(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x1d)) >> 7U; }
uint32_t s2s_bfubfx_ldrb_8_1_1(const char *p) { return ((uint32_t)(*(const uint8_t *)(p + 0x8)) >> 1U) & 0x1U; }
uint32_t s2s_pbfubfx_ldrb_78_4_3_1(const char *p) { const char *q = *(const char *const *)(p + 0x78); return ((uint32_t)(*(const uint8_t *)(q + 0x4)) >> 3U) & 0x1U; }
uint32_t s2s_pimpl_ldr_w0_0_0(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint32_t *)(q + 0x0); }
uint32_t s2s_pimpl_ldr_w0_10_18(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint32_t *)(q + 0x18); }
uint32_t s2s_pimpl_ldr_w0_40_ac(const char *p) { const char *q = *(const char *const *)(p + 0x40); return *(const uint32_t *)(q + 0xac); }
uint64_t s2s_bfadd_ldr_x8_0_18(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x0)) + 0x18ULL; }
uint64_t s2s_bfadd_ldr_x8_70_158(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x70)) + 0x158ULL; }
uint64_t s2s_bfand_ldr_x8_28_fffc(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x28)) & 0xfffffffffffffffcULL; }
uint64_t s2s_bfand_ldr_x8_40_fffc(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x40)) & 0xfffffffffffffffcULL; }
uint64_t s2s_bfand_ldr_x8_48_fffc(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x48)) & 0xfffffffffffffffcULL; }
uint64_t s2s_bfand_ldr_x8_60_fffc(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x60)) & 0xfffffffffffffffcULL; }
uint64_t s2s_bfand_ldr_x8_8_fffc(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) & 0xfffffffffffffffcULL; }
uint64_t s2s_bfand_ldr_x8_8_fffe(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x8)) & 0xfffffffffffffffeULL; }
uint64_t s2s_pimpl_ldr_x0_0_0(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x0); }
uint64_t s2s_pimpl_ldr_x0_0_8(const char *p) { const char *q = *(const char *const *)(p + 0x0); return *(const uint64_t *)(q + 0x8); }
uint64_t s2s_pimpl_ldr_x0_28_8(const char *p) { const char *q = *(const char *const *)(p + 0x28); return *(const uint64_t *)(q + 0x8); }
uint64_t s2s_pimpl_ldr_x0_698_8(const char *p) { const char *q = *(const char *const *)(p + 0x698); return *(const uint64_t *)(q + 0x8); }
uint64_t s2s_pimpl_ldr_x0_8_18(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x18); }
uint64_t s2s_pimpl_ldr_x0_8_20(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x20); }
uint64_t s2s_pimpl_ldr_x0_8_28(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x28); }
uint64_t s2s_pimpl_ldr_x0_8_8(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x8); }
void s2s_bfx0_ldrh_50_w1_3(char *p, uint32_t v) { uint16_t cur = *(const uint16_t *)(p + 0x50); *(uint16_t *)(p + 0x50) = (uint16_t)((cur & ~0x7U) | (v & 0x7U)); }
void s2s_pimpls2_str_w2_30_0(char *p, void *sel, uint32_t v) { (void)sel; char *q = *(char *const *)(p + 0x30); *(uint32_t *)(q + 0x0) = v; }
void s2s_pimpls2_str_w2_8_150(char *p, void *sel, uint32_t v) { (void)sel; char *q = *(char *const *)(p + 0x8); *(uint32_t *)(q + 0x150) = v; }
void s2s_rmw_add_w8_1118_1(char *p) { *(uint32_t *)(p + 0x1118) += 0x1; }
void s2s_rmw_add_w8_1e28_1(char *p) { *(uint32_t *)(p + 0x1e28) += 0x1; }
void s2s_rmw_add_w8_1e40_1(char *p) { *(uint32_t *)(p + 0x1e40) += 0x1; }
void s2s_rmw_sub_w8_1118_1(char *p) { *(uint32_t *)(p + 0x1118) -= 0x1; }
void s2s_rmw_sub_x8_728_8(char *p) { *(uint64_t *)(p + 0x728) -= 0x8; }
void s2s_z2_str_0_str_8(char *p) { *(uint64_t *)(p + 0x0) = 0; *(uint32_t *)(p + 0x8) = 0; }
}
