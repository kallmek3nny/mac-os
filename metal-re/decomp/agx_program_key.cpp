/* Instruction-matching C++ decompilation of AGX::ProgramKey<StreamToken, Arch>
 * serialization methods across 26B131-arm64e Apple Silicon GPU drivers (M1..M6/A20 Pro).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
struct PKVec { uint32_t *begin; uint32_t *end; uint32_t *cap; };
struct ProgKey { uint64_t pad0; uint8_t tag; uint8_t pad9[7]; PKVec vec; };
uint32_t *pk_slow_push(PKVec *v, uint32_t val);

#define DEF_PK52(NAME, OR_IMM, W1_IMM) \
void NAME(ProgKey *self, uint32_t **out_ptr, uint64_t *out_bytes) { \
    PKVec *v = &self->vec; \
    uint32_t *b = v->begin; \
    v->end = b; \
    uint32_t w0 = (uint32_t)self->tag | (OR_IMM); \
    uint32_t *cap = v->cap; \
    uint32_t *e = b; \
    if (__builtin_expect(e < cap, 1)) { \
        *e++ = w0; \
    } else { \
        e = pk_slow_push(v, w0); \
        cap = v->cap; \
    } \
    v->end = e; \
    if (__builtin_expect(e < cap, 1)) { \
        *e++ = (W1_IMM); \
    } else { \
        e = pk_slow_push(v, (W1_IMM)); \
    } \
    v->end = e; \
    uint32_t *beg2 = v->begin; \
    *out_ptr = beg2; \
    *out_bytes = (uint64_t)((char *)v->end - (char *)beg2); \
}

DEF_PK52(agx_pk52_100_60, 0x100U, 0x60U)
DEF_PK52(agx_pk52_100_40, 0x100U, 0x40U)
DEF_PK52(agx_pk52_100_80, 0x100U, 0x80U)
DEF_PK52(agx_pk52_200_60, 0x200U, 0x60U)
}
