/* Instruction-matching pure-raw 3..6-insn C++ decompilation of 26B131-arm64e-AGXMetalG19P.macho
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
S24 a20s_get24_58(const char *p) { return *(const S24 *)(p + 0x58); }
uint32_t a20s_c32_16e3600(void) { return 0x16e3600U; }
uint64_t a20s_pimpl_ldr_x0_10_18(const char *p) { const char *q = *(const char *const *)(p + 0x10); return *(const uint64_t *)(q + 0x18); }
void a20s_set24_58(char *p, void *sel, const S24 *v) { (void)sel; *(S24 *)(p + 0x58) = *v; }
}
