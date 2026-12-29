/* Instruction-matching pure-raw 3..6-insn C++ decompilation of 26B131-arm64e-GPUToolsReplay.macho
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
S24 grs_get24_10(const char *p) { return *(const S24 *)(p + 0x10); }
S24 grs_get24_18(const char *p) { return *(const S24 *)(p + 0x18); }
bool grs_cmpi_ldr_x8_48_ne_0(const char *p) { return *(const uint64_t *)(p + 0x48) != (uint64_t)0x0; }
bool grs_cmpi_ldr_x8_f8_ne_0(const char *p) { return *(const uint64_t *)(p + 0xf8) != (uint64_t)0x0; }
bool grs_cmpr_ldr_x8_18_ls_x1(const char *p, uint64_t v) { return *(const uint64_t *)(p + 0x18) <= v; }
uint32_t grs_bfand_ldrb_w8_dc_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0xdc)) & 0x1U; }
uint32_t grs_bfand_ldrb_w8_dd_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0xdd)) & 0x1U; }
uint32_t grs_bfand_ldrb_w8_de_1(const char *p) { return (uint32_t)(*(const uint8_t *)(p + 0xde)) & 0x1U; }
uint64_t grs_pimpl_ldr_x0_8_10(const char *p) { const char *q = *(const char *const *)(p + 0x8); return *(const uint64_t *)(q + 0x10); }
void grs_set24_10(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0x10) = *v; }
void grs_set24_18(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0x18) = *v; }
void grs_z2_str_28_str_30(char *p) { *(uint32_t *)(p + 0x28) = 0; *(uint32_t *)(p + 0x30) = 0; }
}
