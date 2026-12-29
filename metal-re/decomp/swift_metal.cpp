/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * libswiftMetal.dylib (Apple Swift Metal overlay: _MTLSizeMake,
 * ___swift_memcpy8_8, _$sypWOb Any existential copy, _$sSo17MTLSamplePositionawet
 * extra-inhabitant witness, and pure-raw accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

struct MTLSize { uint64_t w, h, d; };
MTLSize sm_mtl_size_make(uint64_t w, uint64_t h) { return { w, h, 0 }; }

void sm_memcpy8_8(uint64_t *dst, const uint64_t *src) { *dst = *src; }

struct Any32 { uint64_t w[4]; };
Any32 *sm_any_copy(const Any32 *src, Any32 *dst) { *dst = *src; return dst; }

uint32_t sm_sample_pos_wet(const char *p, uint32_t numEmpty) {
    if (numEmpty == 0U) return 0U;
    if (*(const uint8_t *)(p + 8) == 0U) return 0U;
    return *(const uint32_t *)p + 1U;
}

uint32_t sm_const_w0_2(void) { return (uint32_t)2LL; }
uint64_t sm_const_x0_0(void) { return (uint64_t)0LL; }
}
