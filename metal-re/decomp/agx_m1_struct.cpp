/* Instruction-matching pure-raw 3..6-insn C++ decompilation of AGXMetal13_3.macho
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
S24 m1s_get24_58(const char *p) { return *(const S24 *)(p + 0x58); }
bool m1s_cmpi_ldr_w8_2c_lo_8(const char *p) { return *(const uint32_t *)(p + 0x2c) < (uint32_t)0x8; }
bool m1s_cmpi_ldr_w8_2fc4_ne_0(const char *p) { return *(const uint32_t *)(p + 0x2fc4) != (uint32_t)0x0; }
bool m1s_cmpi_ldr_x8_39b8_ne_0(const char *p) { return *(const uint64_t *)(p + 0x39b8) != (uint64_t)0x0; }
uint32_t m1s_bfand_ldr_w8_60_1(const char *p) { return (uint32_t)(*(const uint32_t *)(p + 0x60)) & 0x1U; }
uint32_t m1s_c32_16e3600(void) { return 0x16e3600U; }
uint32_t m1s_c32_7a120(void) { return 0x7a120U; }
uint64_t m1s_pimpl_ldr_x0_10_18(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint64_t *)(q + 0x18); }
uint64_t m1s_pimpl_ldr_x0_18_218(const char *p) { const char *q = *(const char *const *)(p + 0x18); return *(const uint64_t *)(q + 0x218); }
void m1s_set24_58(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0x58) = *v; }
}
