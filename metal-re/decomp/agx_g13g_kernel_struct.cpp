/* Instruction-matching pure-raw 3..6-insn C++ decompilation of AGXG13G.macho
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
bool gks_cmpi_ldr_w8_118_ne_0(const char *p) { return *(const uint32_t *)(p + 0x118) != (uint32_t)0x0; }
uint32_t gks_bfand_ldrb_w8_270_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x270)) & 0x1U; }
uint32_t gks_bfand_ldrb_w8_908_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0x908)) & 0x1U; }
uint32_t gks_c32_e00002bc(void) { return 0xe00002bcU; }
uint32_t gks_c32_e00002e7(void) { return 0xe00002e7U; }
uint32_t gks_pbfand_ldrb_280_5c2_1(const char *p) { const char *q = *(const char *const *)(p + 0x280); return *(const uint8_t *)(q + 0x5c2) & 0x1U; }
uint32_t gks_pbfubfx_ldr_10_610_13_1(const char *p) { const char *q = *(const char *const *)(p + 0x10); return ((uint32_t)(*(const uint32_t *)(q + 0x610)) >> 19U) & 0x1U; }
uint32_t gks_pimpl_ldr_w0_348_44(const char *p) { const char *q = *(const char *const *)(p + 0x348); return *(const uint32_t *)(q + 0x44); }
uint32_t gks_pimpl_ldr_w0_348_48(const char *p) { const char *q = *(const char *const *)(p + 0x348); return *(const uint32_t *)(q + 0x48); }
uint32_t gks_pimpl_ldr_w0_348_9c8(const char *p) { const char *q = *(const char *const *)(p + 0x348); return *(const uint32_t *)(q + 0x9c8); }
uint32_t gks_pimpl_ldr_w0_348_9d0(const char *p) { const char *q = *(const char *const *)(p + 0x348); return *(const uint32_t *)(q + 0x9d0); }
uint32_t gks_pimpl_ldr_w0_348_9d4(const char *p) { const char *q = *(const char *const *)(p + 0x348); return *(const uint32_t *)(q + 0x9d4); }
uint32_t gks_pimpl_ldr_w0_348_e0c(const char *p) { const char *q = *(const char *const *)(p + 0x348); return *(const uint32_t *)(q + 0xe0c); }
uint32_t gks_pimpl_ldr_w0_348_e30(const char *p) { const char *q = *(const char *const *)(p + 0x348); return *(const uint32_t *)(q + 0xe30); }
uint32_t gks_pimpl_ldr_w0_60_30(const char *p) { const char *q = *(const char *const *)(p + 0x60); return *(const uint32_t *)(q + 0x30); }
uint32_t gks_pimpl_ldr_w0_60_44(const char *p) { const char *q = *(const char *const *)(p + 0x60); return *(const uint32_t *)(q + 0x44); }
uint32_t gks_pimpl_ldr_w0_60_4c(const char *p) { const char *q = *(const char *const *)(p + 0x60); return *(const uint32_t *)(q + 0x4c); }
uint32_t gks_pimpl_ldr_w0_8d8_0(const char *p) { const char *q = *(const char *const *)(p + 0x8d8); return *(const uint32_t *)(q + 0x0); }
uint64_t gks_bfadd_ldr_x8_10_10(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x10)) + 0x10ULL; }
uint64_t gks_bfadd_ldr_x8_10_20(const char *p) { return (uint64_t)(*(const uint64_t *)(p + 0x10)) + 0x20ULL; }
uint64_t gks_pimpl_ldr_x0_348_a00(const char *p) { const char *q = *(const char *const *)(p + 0x348); return *(const uint64_t *)(q + 0xa00); }
uint64_t gks_pimpl_ldr_x0_68_0(const char *p) { const char *q = *(const char *const *)(p + 0x68); return *(const uint64_t *)(q + 0x0); }
uint64_t gks_pimpl_ldr_x0_910_4bf0(const char *p) { const char *q = *(const char *const *)(p + 0x910); return *(const uint64_t *)(q + 0x4bf0); }
uint64_t gks_pimpl_ldr_x0_918_5d0(const char *p) { const char *q = *(const char *const *)(p + 0x918); return *(const uint64_t *)(q + 0x5d0); }
void gks_pimpls1_str_w1_348_0(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x0) = v; }
void gks_pimpls1_str_w1_348_14(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x14) = v; }
void gks_pimpls1_str_w1_348_1c(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x1c) = v; }
void gks_pimpls1_str_w1_348_24(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x24) = v; }
void gks_pimpls1_str_w1_348_28(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x28) = v; }
void gks_pimpls1_str_w1_348_44(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x44) = v; }
void gks_pimpls1_str_w1_348_48(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x48) = v; }
void gks_pimpls1_str_w1_348_998(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x998) = v; }
void gks_pimpls1_str_w1_348_99c(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x99c) = v; }
void gks_pimpls1_str_w1_348_9a0(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x9a0) = v; }
void gks_pimpls1_str_w1_348_9a4(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x9a4) = v; }
void gks_pimpls1_str_w1_348_9c4(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x9c4) = v; }
void gks_pimpls1_str_w1_348_9c8(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x9c8) = v; }
void gks_pimpls1_str_w1_348_9cc(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x9cc) = v; }
void gks_pimpls1_str_w1_348_9d0(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x9d0) = v; }
void gks_pimpls1_str_w1_348_9d4(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x9d4) = v; }
void gks_pimpls1_str_w1_348_9d8(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0x9d8) = v; }
void gks_pimpls1_str_w1_348_c(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0xc) = v; }
void gks_pimpls1_str_w1_348_e0c(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0xe0c) = v; }
void gks_pimpls1_str_w1_348_e10(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0xe10) = v; }
void gks_pimpls1_str_w1_348_e14(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0xe14) = v; }
void gks_pimpls1_str_w1_348_e18(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x348); *(uint32_t *)(q + 0xe18) = v; }
void gks_pimpls1_str_w1_8_0(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x8); *(uint32_t *)(q + 0x0) = v; }
void gks_pimpls1_str_w1_8_10(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x8); *(uint32_t *)(q + 0x10) = v; }
void gks_pimpls1_str_w1_8_20(char *p, uint32_t v) { char *q = *(char *const *)(p + 0x8); *(uint32_t *)(q + 0x20) = v; }
}
