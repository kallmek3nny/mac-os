/* Instruction-matching C++ decompilation of Apple Silicon AGX3/AGX4 GPU ISA
 * reverse field packers (llvm::AGX3::mapInstrSpecFields_*(llvm_agx_gpu_e,
 * const USCInstrFieldValueMap&, USCInstr_u&)) across 26B131-arm64e M6
 * (AGXMetalG18G) and A20 Pro (AGXMetalG19P). Every routine compiles to 100%
 * pure-raw ARM64e machine code (zero relocations, zero inline assembly).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int16_t = short;
using int32_t = int;

struct Agx3FieldMap {
    uint64_t f[160];
    uint64_t mask[3];
};

template<typename T>
static inline uint32_t agx3_pack_u(const Agx3FieldMap *m, int idx, char *base, int off) {
    bool has = (m->mask[idx >> 6] & (1ULL << (idx & 63))) != 0;
    if (has) *(T *)(base + off) = (T)m->f[idx];
    return has ? 1U : 0U;
}

template<typename T, uint64_t MASK>
static inline uint32_t agx3_pack_m(const Agx3FieldMap *m, int idx, char *base, int off) {
    bool has = (m->mask[idx >> 6] & (1ULL << (idx & 63))) != 0;
    if (has) *(T *)(base + off) = (T)(m->f[idx] & MASK);
    return has ? 1U : 0U;
}

template<typename T, int W>
static inline uint32_t agx3_pack_s(const Agx3FieldMap *m, int idx, char *base, int off) {
    bool has = (m->mask[idx >> 6] & (1ULL << (idx & 63))) != 0;
    if (has) {
        int16_t v = (int16_t)m->f[idx];
        *(T *)(base + off) = (T)(int32_t)((int16_t)(v << (16 - W)) >> (16 - W));
    }
    return has ? 1U : 0U;
}

static inline uint32_t agx3_pack_b(const Agx3FieldMap *m, int idx, char *base, int off) {
    bool has = (m->mask[idx >> 6] & (1ULL << (idx & 63))) != 0;
    if (has) *(bool *)(base + off) = (m->f[idx] != 0);
    return has ? 1U : 0U;
}

#define PU8(k, o)     c += agx3_pack_u<uint8_t>(m, k, out, o);
#define PU16(k, o)    c += agx3_pack_u<uint16_t>(m, k, out, o);
#define PU32(k, o)    c += agx3_pack_u<uint32_t>(m, k, out, o);
#define PU64(k, o)    c += agx3_pack_u<uint64_t>(m, k, out, o);
#define PB(k, o)      c += agx3_pack_b(m, k, out, o);
#define PM(k, T, M, o) c += agx3_pack_m<T, M##ULL>(m, k, out, o);
#define PS(k, T, W, o) c += agx3_pack_s<T, W>(m, k, out, o);

extern "C" {
uint32_t agx3_pack_end(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PU32(0,4) PU32(1,8) PB(2,12) PB(3,13) PB(4,14) PB(5,15)
    PB(6,16) PB(7,17) PB(8,18) PB(9,19) PU32(10,20) PU32(11,24)
    PU32(12,28) PU32(13,32) PU32(14,36) PU32(15,40) PU32(16,44) PU32(17,48)
    PB(18,52)
    return c;
}
uint32_t agx3_pack_cndend(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PU32(0,4) PU32(1,8) PB(2,12) PB(3,13) PB(4,14) PB(5,15)
    PB(6,16) PB(7,17) PB(8,18) PB(9,19) PU16(10,20) PU32(11,24)
    PU32(12,28) PU32(13,32) PU32(14,36) PU32(15,40) PU32(16,44) PU32(17,48)
    PU32(18,52) PB(19,56)
    return c;
}
uint32_t agx3_pack_dbgrtn(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PU8(0,4) PU32(1,8) PU32(2,12) PB(3,16) PB(4,17) PB(5,18)
    PB(6,19) PB(7,20) PB(8,21) PB(9,22) PB(10,23) PU32(11,24)
    PU32(12,28) PU32(13,32) PU32(14,36) PU32(15,40) PU32(16,44) PU32(17,48)
    PU32(18,52) PB(19,56)
    return c;
}
uint32_t agx3_pack_nop(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PU32(0,4) PU32(1,8) PB(2,12) PB(3,13) PB(4,14) PB(5,15)
    PB(6,16) PB(7,17) PB(8,18) PB(9,19) PU32(10,20) PU32(11,24)
    PU32(12,28) PU32(13,32) PU32(14,36) PU32(15,40) PU32(16,44) PU32(17,48)
    PM(18,uint8_t,0x1,52) PB(19,53)
    return c;
}
uint32_t agx3_pack_brk(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PU8(0,4) PU32(1,8) PU32(2,12) PB(3,16) PB(4,17) PB(5,18)
    PB(6,19) PB(7,20) PB(8,21) PB(9,22) PB(10,23) PU32(11,24)
    PU32(12,28) PU32(13,32) PU32(14,36) PU32(15,40) PU32(16,44) PU32(17,48)
    PU32(18,52) PB(19,56) PB(20,57)
    return c;
}
uint32_t agx3_pack_cndret(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PU32(0,4) PU32(1,8) PB(2,12) PB(3,13) PB(4,14) PB(5,15)
    PB(6,16) PB(7,17) PB(8,18) PB(9,19) PB(10,20) PB(11,21)
    PU32(12,24) PU32(13,28) PU32(14,32) PU32(15,36) PU32(16,40) PU32(17,44)
    PU32(18,48) PU32(19,52) PB(20,56)
    return c;
}
uint32_t agx3_pack_b(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint64_t,0xffffffffffff,8) PU32(1,16) PU32(2,20) PB(3,24) PB(4,25) PB(5,26)
    PB(6,27) PB(7,28) PB(8,29) PB(9,30) PB(10,31) PB(11,32)
    PU32(12,36) PU32(13,40) PU32(14,44) PU32(15,48) PU32(16,52) PU32(17,56)
    PU32(18,60) PU32(19,64) PB(20,68)
    return c;
}
uint32_t agx3_pack_cndcf(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PB(0,4) PM(1,uint8_t,0xf,5) PU32(2,8) PU32(3,12) PB(4,16) PB(5,17)
    PB(6,18) PB(7,19) PB(8,20) PB(9,21) PB(10,22) PB(11,23)
    PU16(12,24) PU32(13,28) PU32(14,32) PU32(15,36) PU32(16,40) PU32(17,44)
    PU32(18,48) PU32(19,52) PU32(20,56) PB(21,60)
    return c;
}
uint32_t agx3_pack_setProfileCtl(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PU32(0,4) PU32(1,8) PB(2,12) PB(3,13) PB(4,14) PB(5,15)
    PB(6,16) PB(7,17) PB(8,18) PB(9,19) PU32(10,20) PU32(11,24)
    PU32(12,28) PU32(13,32) PU32(14,36) PU32(15,40) PU32(16,44) PU32(17,48)
    PU32(18,52) PU32(19,56) PU32(20,60) PU32(21,64) PB(22,68)
    return c;
}
uint32_t agx3_pack_specTPR(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PU32(0,4) PU32(1,8) PB(2,12) PB(3,13) PB(4,14) PB(5,15)
    PB(6,16) PB(7,17) PB(8,18) PB(9,19) PM(10,uint8_t,0x7f,20) PU32(11,24)
    PU32(12,28) PU32(13,32) PU32(14,36) PU32(15,40) PU32(16,44) PU32(17,48)
    PU32(18,52) PU32(19,56) PU16(20,60) PU16(21,62) PM(22,uint16_t,0xfff,64) PB(23,66)
    PU8(24,67) PU8(25,68)
    return c;
}
uint32_t agx3_pack_ldshdr(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint64_t,0xffffffffffff,8) PU32(1,16) PB(2,20) PU32(3,24) PB(4,28) PU32(5,32)
    PU32(6,36) PB(7,40) PB(8,41) PB(9,42) PB(10,43) PB(11,44)
    PB(12,45) PB(13,46) PB(14,47) PU32(15,48) PU32(16,52) PU32(17,56)
    PU32(18,60) PU32(19,64) PU32(20,68) PU32(21,72) PU32(22,76) PU32(23,80)
    PB(24,84) PM(25,uint8_t,0x3,85)
    return c;
}
uint32_t agx3_pack_specLM(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PU32(0,4) PU32(1,8) PB(2,12) PB(3,13) PB(4,14) PB(5,15)
    PB(6,16) PB(7,17) PB(8,18) PB(9,19) PU32(10,20) PU32(11,24)
    PU32(12,28) PU32(13,32) PU32(14,36) PU32(15,40) PU32(16,44) PU32(17,48)
    PU16(18,52) PU32(19,56) PU32(20,60) PU32(21,64) PU8(22,68) PM(23,uint8_t,0x1f,69)
    PB(24,72) PB(25,73) PB(26,74)
    return c;
}
uint32_t agx3_pack_msg(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PU32(0,4) PU32(1,8) PM(2,uint8_t,0xf,12) PU8(3,13) PU16(4,14) PU16(5,16)
    PU16(6,18) PU16(7,20) PU16(8,22) PU16(9,24) PU16(10,26) PB(11,28)
    PB(12,29) PB(13,30) PB(14,31) PB(15,32) PB(16,33) PB(17,34)
    PB(18,35) PU32(19,36) PU32(20,40) PU32(21,44) PU32(22,48) PU32(23,52)
    PU32(24,56) PU32(25,60) PU32(26,64) PM(27,uint32_t,0xffffff,68) PM(28,uint8_t,0x1,72) PB(29,73)
    return c;
}
uint32_t agx3_pack_clr(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PU32(14,32) PU32(15,36) PB(16,40) PB(17,41)
    PB(18,42) PB(19,43) PB(20,44) PB(21,45) PB(22,46) PB(23,47)
    PU32(24,48) PU32(25,52) PU32(26,56) PU32(27,60) PU32(28,64) PU32(29,68)
    PU32(30,72) PU32(31,76) PB(32,80)
    return c;
}
uint32_t agx3_pack_continue_ray(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PU32(14,32) PU32(15,36) PB(16,40) PB(17,41)
    PB(18,42) PB(19,43) PB(20,44) PB(21,45) PB(22,46) PB(23,47)
    PU32(24,48) PU32(25,52) PU32(26,56) PU32(27,60) PU32(28,64) PU32(29,68)
    PU32(30,72) PU32(31,76) PB(32,80)
    return c;
}
uint32_t agx3_pack_unpackflt(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint16_t,0x1ff,4) PU32(1,8) PU32(2,12) PB(3,16) PB(4,17) PU32(5,20)
    PM(6,uint16_t,0x1ff,24) PU32(7,28) PU32(8,32) PB(9,36) PB(10,37) PU32(11,40)
    PB(12,44) PU32(13,48) PU32(14,52) PB(15,56) PB(16,57) PB(17,58)
    PB(18,59) PB(19,60) PB(20,61) PB(21,62) PB(22,63) PU32(23,64)
    PU32(24,68) PU32(25,72) PU32(26,76) PU32(27,80) PU32(28,84) PU32(29,88)
    PU32(30,92) PU32(31,96) PB(32,100) PU16(33,102)
    return c;
}
uint32_t agx3_pack_ldimm(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PU32(14,32) PU32(15,36) PU32(16,40) PB(17,44)
    PB(18,45) PB(19,46) PB(20,47) PB(21,48) PB(22,49) PB(23,50)
    PB(24,51) PU32(25,52) PU32(26,56) PU32(27,60) PU32(28,64) PU32(29,68)
    PU32(30,72) PU32(31,76) PU32(32,80) PB(33,84)
    return c;
}
uint32_t agx3_pack_pixrel(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PM(14,uint16_t,0x3ff,32) PU32(15,36) PU32(16,40) PB(17,44)
    PB(18,45) PB(19,46) PB(20,47) PB(21,48) PB(22,49) PB(23,50)
    PB(24,51) PU32(25,52) PU32(26,56) PU32(27,60) PU32(28,64) PU32(29,68)
    PU32(30,72) PU32(31,76) PU32(32,80) PB(33,84)
    return c;
}
uint32_t agx3_pack_allocate_mxu(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PU32(14,32) PU32(15,36) PB(16,40) PB(17,41)
    PB(18,42) PB(19,43) PB(20,44) PB(21,45) PB(22,46) PB(23,47)
    PU32(24,48) PU32(25,52) PU32(26,56) PU32(27,60) PU32(28,64) PU32(29,68)
    PU32(30,72) PU32(31,76) PB(32,80) PB(33,81)
    return c;
}
uint32_t agx3_pack_unpackint(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint16_t,0x1ff,4) PU32(1,8) PU32(2,12) PB(3,16) PB(4,17) PU32(5,20)
    PM(6,uint16_t,0x1ff,24) PU32(7,28) PU32(8,32) PB(9,36) PB(10,37) PU32(11,40)
    PB(12,44) PU32(13,48) PU32(14,52) PB(15,56) PB(16,57) PB(17,58)
    PB(18,59) PB(19,60) PB(20,61) PB(21,62) PB(22,63) PU32(23,64)
    PU32(24,68) PU32(25,72) PU32(26,76) PU32(27,80) PU32(28,84) PU32(29,88)
    PU32(30,92) PU32(31,96) PB(32,100) PU16(33,102) PM(34,uint8_t,0x7,104)
    return c;
}
uint32_t agx3_pack_incStk(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PU32(14,32) PU32(15,36) PB(16,40) PB(17,41)
    PB(18,42) PB(19,43) PB(20,44) PB(21,45) PB(22,46) PB(23,47)
    PU16(24,48) PM(25,uint16_t,0xfff,50) PU32(26,52) PU32(27,56) PU32(28,60) PU32(29,64)
    PU32(30,68) PU32(31,72) PU32(32,76) PU32(33,80) PB(34,84)
    return c;
}
uint32_t agx3_pack_movmsk(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PU32(14,32) PU32(15,36) PU32(16,40) PB(17,44)
    PB(18,45) PB(19,46) PB(20,47) PB(21,48) PB(22,49) PB(23,50)
    PB(24,51) PU32(25,52) PU32(26,56) PU32(27,60) PU32(28,64) PU32(29,68)
    PU32(30,72) PU32(31,76) PU32(32,80) PU32(33,84) PB(34,88)
    return c;
}
uint32_t agx3_pack_initacc(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PU32(14,32) PB(15,36) PB(16,37) PB(17,38)
    PB(18,39) PB(19,40) PB(20,41) PB(21,42) PB(22,43) PB(23,44)
    PU32(24,48) PU32(25,52) PU32(26,56) PU32(27,60) PU32(28,64) PU32(29,68)
    PU32(30,72) PU32(31,76) PB(32,80) PM(33,uint16_t,0xfff,82) PM(34,uint8_t,0x1,84)
    return c;
}
uint32_t agx3_pack_packflt(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint16_t,0x1ff,4) PU32(1,8) PU32(2,12) PB(3,16) PB(4,17) PU32(5,20)
    PM(6,uint16_t,0x1ff,24) PU32(7,28) PU32(8,32) PB(9,36) PB(10,37) PU32(11,40)
    PB(12,44) PU32(13,48) PU32(14,52) PB(15,56) PB(16,57) PB(17,58)
    PB(18,59) PB(19,60) PB(20,61) PB(21,62) PB(22,63) PB(23,64)
    PU32(24,68) PU32(25,72) PU32(26,76) PU32(27,80) PU32(28,84) PU32(29,88)
    PU32(30,92) PU32(31,96) PU32(32,100) PU32(33,104) PB(34,108) PU16(35,110)
    return c;
}
uint32_t agx3_pack_srsave(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PU32(14,32) PU32(15,36) PU32(16,40) PU32(17,44)
    PB(18,48) PB(19,49) PB(20,50) PB(21,51) PB(22,52) PB(23,53)
    PB(24,54) PB(25,55) PB(26,56) PU32(27,60) PU32(28,64) PU32(29,68)
    PU32(30,72) PU32(31,76) PU32(32,80) PU32(33,84) PU32(34,88) PB(35,92)
    return c;
}
uint32_t agx3_pack_packint(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint16_t,0x1ff,4) PU32(1,8) PU32(2,12) PB(3,16) PB(4,17) PU32(5,20)
    PM(6,uint16_t,0x1ff,24) PU32(7,28) PU32(8,32) PB(9,36) PB(10,37) PU32(11,40)
    PB(12,44) PU32(13,48) PU32(14,52) PB(15,56) PB(16,57) PB(17,58)
    PB(18,59) PB(19,60) PB(20,61) PB(21,62) PB(22,63) PU32(23,64)
    PU32(24,68) PU32(25,72) PU32(26,76) PU32(27,80) PU32(28,84) PU32(29,88)
    PU32(30,92) PU32(31,96) PU32(32,100) PU32(33,104) PB(34,108) PU16(35,110)
    PM(36,uint8_t,0x7,112)
    return c;
}
uint32_t agx3_pack_srrestore(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PU32(0,4) PU32(1,8) PM(2,uint8_t,0x1,12) PU16(3,12) PM(4,uint16_t,0x1ff,12) PM(5,uint16_t,0x1ff,12)
    PM(6,uint32_t,0x1ffff,12) PM(7,uint16_t,0x1fff,12) PM(8,uint8_t,0x7f,12) PU32(9,12) PM(10,uint8_t,0xf,16) PU32(11,20)
    PU32(12,24) PB(13,28) PU32(14,32) PB(15,36) PU32(16,40) PU32(17,44)
    PB(18,48) PB(19,49) PB(20,50) PB(21,51) PB(22,52) PB(23,53)
    PB(24,54) PB(25,55) PB(26,56) PU32(27,60) PU32(28,64) PU32(29,68)
    PU32(30,72) PU32(31,76) PU32(32,80) PU32(33,84) PU32(34,88) PB(35,92)
    return c;
}
uint32_t agx3_pack_uvst(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PU32(14,32) PU32(15,36) PB(16,40) PB(17,41)
    PB(18,42) PB(19,43) PB(20,44) PB(21,45) PB(22,46) PB(23,47)
    PU32(24,48) PU32(25,52) PU32(26,56) PU32(27,60) PU32(28,64) PU32(29,68)
    PU32(30,72) PU32(31,76) PU32(32,80) PU32(33,84) PB(34,88) PB(35,89)
    return c;
}
uint32_t agx3_pack_pixwait(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PM(14,uint16_t,0x3ff,32) PU32(15,36) PU32(16,40) PU32(17,44)
    PB(18,48) PB(19,49) PB(20,50) PB(21,51) PB(22,52) PB(23,53)
    PB(24,54) PB(25,55) PU32(26,56) PU32(27,60) PU32(28,64) PU32(29,68)
    PU32(30,72) PU32(31,76) PU32(32,80) PU32(33,84) PB(34,88) PB(35,89)
    return c;
}
uint32_t agx3_pack_cndcall(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PB(14,29) PU32(15,32) PU32(16,36) PB(17,40)
    PB(18,41) PB(19,42) PB(20,43) PB(21,44) PB(22,45) PB(23,46)
    PB(24,47) PB(25,48) PB(26,49) PU32(27,52) PU32(28,56) PU32(29,60)
    PU32(30,64) PU32(31,68) PU32(32,72) PU32(33,76) PU32(34,80) PB(35,84)
    return c;
}
uint32_t agx3_pack_depthf(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PU32(14,32) PU32(15,36) PU32(16,40) PB(17,44)
    PB(18,45) PB(19,46) PB(20,47) PB(21,48) PB(22,49) PB(23,50)
    PB(24,51) PB(25,52) PB(26,53) PU32(27,56) PU32(28,60) PU32(29,64)
    PU32(30,68) PU32(31,72) PU32(32,76) PU32(33,80) PU32(34,84) PU32(35,88)
    PB(36,92)
    return c;
}
uint32_t agx3_pack_bu(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PM(14,uint64_t,0xffffffffffff,32) PU32(15,40) PU32(16,44) PB(17,48)
    PB(18,49) PB(19,50) PB(20,51) PB(21,52) PB(22,53) PB(23,54)
    PB(24,55) PB(25,56) PB(26,57) PU32(27,60) PU32(28,64) PU32(29,68)
    PU32(30,72) PU32(31,76) PU32(32,80) PU32(33,84) PU32(34,88) PB(35,92)
    PM(36,uint8_t,0x1f,93)
    return c;
}
uint32_t agx3_pack_barrier(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PU32(14,32) PU32(15,36) PB(16,40) PB(17,41)
    PB(18,42) PB(19,43) PB(20,44) PB(21,45) PB(22,46) PB(23,47)
    PB(24,48) PB(25,49) PB(26,50) PB(27,51) PB(28,52) PB(29,53)
    PU32(30,56) PU32(31,60) PU32(32,64) PU32(33,68) PU32(34,72) PU32(35,76)
    PU32(36,80) PU32(37,84) PU32(38,88) PB(39,92) PB(40,93) PB(41,94)
    PB(42,95)
    return c;
}
uint32_t agx3_pack_copy(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PU32(28,60) PU32(29,64)
    PB(30,68) PB(31,69) PB(32,70) PB(33,71) PB(34,72) PB(35,73)
    PB(36,74) PB(37,75) PU32(38,76) PU32(39,80) PU32(40,84) PU32(41,88)
    PU32(42,92) PU32(43,96) PU32(44,100) PU32(45,104) PB(46,108)
    return c;
}
uint32_t agx3_pack_allocate_uvb(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PU32(28,60) PU32(29,64)
    PB(30,68) PB(31,69) PB(32,70) PB(33,71) PB(34,72) PB(35,73)
    PB(36,74) PB(37,75) PU32(38,76) PU32(39,80) PU32(40,84) PU32(41,88)
    PU32(42,92) PU32(43,96) PU32(44,100) PU32(45,104) PB(46,108)
    return c;
}
uint32_t agx3_pack_itrcoords(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PU32(28,60) PU32(29,64)
    PB(30,68) PB(31,69) PB(32,70) PB(33,71) PB(34,72) PB(35,73)
    PB(36,74) PB(37,75) PU32(38,76) PU32(39,80) PU32(40,84) PU32(41,88)
    PU32(42,92) PU32(43,96) PU32(44,100) PU32(45,104) PU32(46,108) PB(47,112)
    return c;
}
uint32_t agx3_pack_cbs(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PU32(29,60)
    PU32(30,64) PB(31,68) PB(32,69) PB(33,70) PB(34,71) PB(35,72)
    PB(36,73) PB(37,74) PB(38,75) PU32(39,76) PU32(40,80) PU32(41,84)
    PU32(42,88) PU32(43,92) PU32(44,96) PU32(45,100) PU32(46,104) PB(47,108)
    return c;
}
uint32_t agx3_pack_uvsw(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PU32(28,60) PU32(29,64)
    PB(30,68) PB(31,69) PB(32,70) PB(33,71) PB(34,72) PB(35,73)
    PB(36,74) PB(37,75) PU32(38,76) PU32(39,80) PU32(40,84) PU32(41,88)
    PU32(42,92) PU32(43,96) PU32(44,100) PU32(45,104) PU32(46,108) PB(47,112)
    return c;
}
uint32_t agx3_pack_update_bvh(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PU32(0,4) PU32(1,8) PB(2,12) PB(3,13) PB(4,14) PB(5,15)
    PB(6,16) PB(7,17) PB(8,18) PB(9,19) PU32(10,20) PU32(11,24)
    PU32(12,28) PU32(13,32) PU32(14,36) PU32(15,40) PU32(16,44) PU32(17,48)
    PM(18,uint8_t,0x1,52) PU16(19,52) PM(20,uint16_t,0x1ff,52) PM(21,uint16_t,0x1ff,52) PM(22,uint32_t,0x1ffff,52) PM(23,uint16_t,0x1fff,52)
    PM(24,uint8_t,0x7f,52) PU32(25,52) PM(26,uint8_t,0xf,56) PU32(27,60) PU32(28,64) PB(29,68)
    PU32(30,72) PB(31,76) PM(32,uint8_t,0x1,80) PU16(33,80) PM(34,uint16_t,0x1ff,80) PM(35,uint16_t,0x1ff,80)
    PM(36,uint32_t,0x1ffff,80) PM(37,uint16_t,0x1fff,80) PM(38,uint8_t,0x7f,80) PU32(39,80) PM(40,uint8_t,0xf,84) PU32(41,88)
    PU32(42,92) PB(43,96) PU32(44,100) PB(45,104) PB(46,105) PB(47,108)
    return c;
}
uint32_t agx3_pack_unpack(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PU32(30,68) PU32(31,72) PB(32,76) PB(33,77) PB(34,78) PB(35,79)
    PB(36,80) PB(37,81) PB(38,82) PB(39,83) PU32(40,84) PU32(41,88)
    PU32(42,92) PU32(43,96) PU32(44,100) PU32(45,104) PU32(46,108) PU32(47,112)
    PU32(48,116) PB(49,120)
    return c;
}
uint32_t agx3_pack_f32fastdivstep1(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PB(29,58)
    PB(30,59) PU32(31,60) PU32(32,64) PB(33,68) PB(34,69) PB(35,70)
    PB(36,71) PB(37,72) PB(38,73) PB(39,74) PB(40,75) PU32(41,76)
    PU32(42,80) PU32(43,84) PU32(44,88) PU32(45,92) PU32(46,96) PU32(47,100)
    PU32(48,104) PB(49,108)
    return c;
}
uint32_t agx3_pack_ldacc(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PU32(28,60) PU32(29,64)
    PB(30,68) PB(31,69) PB(32,70) PB(33,71) PB(34,72) PB(35,73)
    PB(36,74) PB(37,75) PU32(38,76) PU32(39,80) PU32(40,84) PU32(41,88)
    PU32(42,92) PU32(43,96) PU32(44,100) PU32(45,104) PB(46,108) PM(47,uint8_t,0x1f,109)
    PM(48,uint8_t,0x1f,110) PM(49,uint8_t,0x1,111)
    return c;
}
uint32_t agx3_pack_int2flt(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PU32(31,68) PU32(32,72) PB(33,76) PB(34,77) PB(35,78)
    PB(36,79) PB(37,80) PB(38,81) PB(39,82) PB(40,83) PU32(41,84)
    PU32(42,88) PU32(43,92) PU32(44,96) PU32(45,100) PU32(46,104) PU32(47,108)
    PU32(48,112) PU32(49,116) PB(50,120)
    return c;
}
uint32_t agx3_pack_ldcfr(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PU32(28,60) PU32(29,64)
    PB(30,68) PB(31,69) PB(32,70) PB(33,71) PB(34,72) PB(35,73)
    PB(36,74) PB(37,75) PM(38,uint8_t,0xf,76) PM(39,uint8_t,0xf,77) PU32(40,80) PU32(41,84)
    PU32(42,88) PU32(43,92) PU32(44,96) PU32(45,100) PU32(46,104) PU32(47,108)
    PB(48,112) PM(49,uint8_t,0x3,113)
    return c;
}
uint32_t agx3_pack_normflt(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PU32(30,68) PU32(31,72) PB(32,76) PB(33,77) PB(34,78) PB(35,79)
    PB(36,80) PB(37,81) PB(38,82) PB(39,83) PU32(40,84) PM(41,uint8_t,0x1,88)
    PU32(42,92) PU32(43,96) PU32(44,100) PU32(45,104) PU32(46,108) PU32(47,112)
    PU32(48,116) PU32(49,120) PB(50,124)
    return c;
}
uint32_t agx3_pack_f642int(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PB(29,58)
    PB(30,59) PU32(31,60) PU32(32,64) PB(33,68) PB(34,69) PB(35,70)
    PB(36,71) PB(37,72) PB(38,73) PB(39,74) PB(40,75) PU32(41,76)
    PU32(42,80) PU32(43,84) PU32(44,88) PU32(45,92) PU32(46,96) PU32(47,100)
    PU32(48,104) PU32(49,108) PU32(50,112) PB(51,116)
    return c;
}
uint32_t agx3_pack_f32sinc(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PU32(33,68) PU32(34,72) PB(35,76)
    PB(36,77) PB(37,78) PB(38,79) PB(39,80) PB(40,81) PB(41,82)
    PB(42,83) PU32(43,84) PU32(44,88) PU32(45,92) PU32(46,96) PU32(47,100)
    PU32(48,104) PU32(49,108) PU32(50,112) PB(51,116)
    return c;
}
uint32_t agx3_pack_selp16(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PB(0,4) PM(1,uint8_t,0xf,5) PM(2,uint8_t,0x1,8) PU16(3,8) PM(4,uint16_t,0x1ff,8) PM(5,uint16_t,0x1ff,8)
    PM(6,uint32_t,0x1ffff,8) PM(7,uint16_t,0x1fff,8) PM(8,uint8_t,0x7f,8) PU32(9,8) PM(10,uint8_t,0xf,12) PU32(11,16)
    PU32(12,20) PB(13,24) PU32(14,28) PB(15,32) PM(16,uint8_t,0x1,36) PU16(17,36)
    PM(18,uint16_t,0x1ff,36) PM(19,uint16_t,0x1ff,36) PM(20,uint32_t,0x1ffff,36) PM(21,uint16_t,0x1fff,36) PM(22,uint8_t,0x7f,36) PU32(23,36)
    PM(24,uint8_t,0xf,40) PU32(25,44) PU32(26,48) PB(27,52) PU32(28,56) PB(29,60)
    PB(30,64) PM(31,uint8_t,0xf,65) PU32(32,68) PU32(33,72) PB(34,76) PB(35,77)
    PB(36,78) PB(37,79) PB(38,80) PB(39,81) PB(40,82) PB(41,83)
    PU32(42,84) PU32(43,88) PU32(44,92) PU32(45,96) PU32(46,100) PU32(47,104)
    PU32(48,108) PU32(49,112) PB(50,116)
    return c;
}
uint32_t agx3_pack_icmp(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PB(14,29) PM(15,uint8_t,0x1,32) PU16(16,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint16_t,0x1ff,32) PM(19,uint32_t,0x1ffff,32) PM(20,uint16_t,0x1fff,32) PM(21,uint8_t,0x7f,32) PU32(22,32) PM(23,uint8_t,0xf,36)
    PU32(24,40) PU32(25,44) PB(26,48) PU32(27,52) PB(28,56) PB(29,57)
    PB(30,60) PM(31,uint8_t,0xf,61) PU32(32,64) PU32(33,68) PB(34,72) PB(35,73)
    PB(36,74) PB(37,75) PB(38,76) PB(39,77) PB(40,78) PB(41,79)
    PU32(42,80) PU32(43,84) PU32(44,88) PU32(45,92) PU32(46,96) PU32(47,100)
    PU32(48,104) PU32(49,108) PU32(50,112) PB(51,116)
    return c;
}
uint32_t agx3_pack_f32dfdx(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PU32(33,68) PU32(34,72) PB(35,76)
    PB(36,77) PB(37,78) PB(38,79) PB(39,80) PB(40,81) PB(41,82)
    PB(42,83) PU32(43,84) PU32(44,88) PU32(45,92) PU32(46,96) PU32(47,100)
    PU32(48,104) PU32(49,108) PU32(50,112) PB(51,116) PU32(52,120)
    return c;
}
uint32_t agx3_pack_f64rint(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PU32(33,68) PU32(34,72) PB(35,76)
    PB(36,77) PB(37,78) PB(38,79) PB(39,80) PB(40,81) PB(41,82)
    PB(42,83) PU32(43,84) PU32(44,88) PU32(45,92) PU32(46,96) PU32(47,100)
    PU32(48,104) PU32(49,108) PU32(50,112) PU32(51,116) PB(52,120)
    return c;
}
uint32_t agx3_pack_flt2int(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PB(29,58)
    PB(30,59) PU32(31,60) PU32(32,64) PB(33,68) PB(34,69) PB(35,70)
    PB(36,71) PB(37,72) PB(38,73) PB(39,74) PB(40,75) PU32(41,76)
    PU32(42,80) PB(43,84) PU32(44,88) PU32(45,92) PU32(46,96) PU32(47,100)
    PU32(48,104) PU32(49,108) PU32(50,112) PU32(51,116) PB(52,120)
    return c;
}
uint32_t agx3_pack_fGeMM16x16x16(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint16_t,0x1ff,4) PU32(1,8) PU32(2,12) PB(3,16) PB(4,17) PU32(5,20)
    PB(6,24) PB(7,25) PM(8,uint16_t,0x1ff,28) PU32(9,32) PU32(10,36) PB(11,40)
    PB(12,41) PU32(13,44) PB(14,48) PU32(15,52) PU32(16,56) PU32(17,60)
    PM(18,uint8_t,0x7,64) PM(19,uint16_t,0x1ff,68) PU32(20,72) PU32(21,76) PB(22,80) PB(23,81)
    PU32(24,84) PB(25,88) PU32(26,92) PU32(27,96) PU32(28,100) PM(29,uint8_t,0x7,104)
    PU32(30,108) PU32(31,112) PU32(32,116) PB(33,120) PB(34,121) PB(35,122)
    PB(36,123) PB(37,124) PB(38,125) PB(39,126) PB(40,127) PU32(41,128)
    PU32(42,132) PU32(43,136) PU32(44,140) PU32(45,144) PU32(46,148) PU32(47,152)
    PU32(48,156) PB(49,160) PU8(50,161) PU8(51,162) PU8(52,163) PU8(53,164)
    return c;
}
uint32_t agx3_pack_f32rint(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PU32(33,68) PU32(34,72) PB(35,76)
    PB(36,77) PB(37,78) PB(38,79) PB(39,80) PB(40,81) PB(41,82)
    PB(42,83) PU32(43,84) PU32(44,88) PU32(45,92) PU32(46,96) PU32(47,100)
    PU32(48,104) PU32(49,108) PU32(50,112) PU32(51,116) PB(52,120) PU32(53,124)
    return c;
}
uint32_t agx3_pack_iGeMM16x16x16(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint16_t,0x1ff,4) PU32(1,8) PU32(2,12) PB(3,16) PB(4,17) PU32(5,20)
    PB(6,24) PB(7,25) PM(8,uint16_t,0x1ff,28) PU32(9,32) PU32(10,36) PB(11,40)
    PB(12,41) PU32(13,44) PB(14,48) PU32(15,52) PU32(16,56) PU32(17,60)
    PM(18,uint8_t,0x7,64) PM(19,uint16_t,0x1ff,68) PU32(20,72) PU32(21,76) PB(22,80) PB(23,81)
    PU32(24,84) PB(25,88) PU32(26,92) PU32(27,96) PU32(28,100) PM(29,uint8_t,0x7,104)
    PU32(30,108) PU32(31,112) PB(32,116) PB(33,117) PB(34,118) PB(35,119)
    PB(36,120) PB(37,121) PB(38,122) PB(39,123) PB(40,124) PU32(41,128)
    PU32(42,132) PU32(43,136) PU32(44,140) PU32(45,144) PU32(46,148) PU32(47,152)
    PU32(48,156) PU32(49,160) PU32(50,164) PB(51,168) PU8(52,169) PU8(53,170)
    PU8(54,171) PU8(55,172)
    return c;
}
uint32_t agx3_pack_fcmp(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PB(14,29) PB(15,30) PB(16,31) PM(17,uint8_t,0x1,32)
    PU16(18,32) PM(19,uint16_t,0x1ff,32) PM(20,uint16_t,0x1ff,32) PM(21,uint32_t,0x1ffff,32) PM(22,uint16_t,0x1fff,32) PM(23,uint8_t,0x7f,32)
    PU32(24,32) PM(25,uint8_t,0xf,36) PU32(26,40) PU32(27,44) PB(28,48) PU32(29,52)
    PB(30,56) PB(31,57) PB(32,58) PB(33,59) PB(34,60) PM(35,uint8_t,0xf,61)
    PU32(36,64) PU32(37,68) PB(38,72) PB(39,73) PB(40,74) PB(41,75)
    PB(42,76) PB(43,77) PB(44,78) PB(45,79) PU32(46,80) PU32(47,84)
    PU32(48,88) PU32(49,92) PU32(50,96) PU32(51,100) PU32(52,104) PU32(53,108)
    PU32(54,112) PB(55,116) PU32(56,120)
    return c;
}
uint32_t agx3_pack_iGeMM(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint16_t,0x1ff,4) PU32(1,8) PU32(2,12) PB(3,16) PB(4,17) PU32(5,20)
    PB(6,24) PB(7,25) PM(8,uint16_t,0x1ff,28) PU32(9,32) PU32(10,36) PB(11,40)
    PB(12,41) PU32(13,44) PB(14,48) PU32(15,52) PU32(16,56) PU32(17,60)
    PM(18,uint8_t,0x7,64) PM(19,uint16_t,0x1ff,68) PU32(20,72) PU32(21,76) PB(22,80) PB(23,81)
    PU32(24,84) PB(25,88) PU32(26,92) PU32(27,96) PU32(28,100) PM(29,uint8_t,0x7,104)
    PU32(30,108) PU32(31,112) PB(32,116) PB(33,117) PB(34,118) PB(35,119)
    PB(36,120) PB(37,121) PB(38,122) PB(39,123) PB(40,124) PU32(41,128)
    PU32(42,132) PU32(43,136) PU32(44,140) PU32(45,144) PU32(46,148) PU32(47,152)
    PU32(48,156) PU32(49,160) PU32(50,164) PB(51,168) PU8(52,169) PU8(53,170)
    PU8(54,171) PU8(55,172) PU16(56,174) PU16(57,176) PU16(58,178)
    return c;
}
uint32_t agx3_pack_bit_and(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PM(28,uint8_t,0x1,60) PU16(29,60)
    PM(30,uint16_t,0x1ff,60) PM(31,uint16_t,0x1ff,60) PM(32,uint32_t,0x1ffff,60) PM(33,uint16_t,0x1fff,60) PM(34,uint8_t,0x7f,60) PU32(35,60)
    PM(36,uint8_t,0xf,64) PU32(37,68) PU32(38,72) PB(39,76) PU32(40,80) PB(41,84)
    PU32(42,88) PU32(43,92) PB(44,96) PB(45,97) PB(46,98) PB(47,99)
    PB(48,100) PB(49,101) PB(50,102) PB(51,103) PU32(52,104) PU32(53,108)
    PU32(54,112) PU32(55,116) PU32(56,120) PU32(57,124) PU32(58,128) PU32(59,132)
    PB(60,136)
    return c;
}
uint32_t agx3_pack_qRedAND(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PM(28,uint8_t,0x1,60) PU16(29,60)
    PM(30,uint16_t,0x1ff,60) PM(31,uint16_t,0x1ff,60) PM(32,uint32_t,0x1ffff,60) PM(33,uint16_t,0x1fff,60) PM(34,uint8_t,0x7f,60) PU32(35,60)
    PM(36,uint8_t,0xf,64) PU32(37,68) PU32(38,72) PB(39,76) PU32(40,80) PB(41,84)
    PU32(42,88) PU32(43,92) PB(44,96) PB(45,97) PB(46,98) PB(47,99)
    PB(48,100) PB(49,101) PB(50,102) PB(51,103) PU32(52,104) PU32(53,108)
    PU32(54,112) PU32(55,116) PU32(56,120) PU32(57,124) PU32(58,128) PU32(59,132)
    PU32(60,136) PB(61,140)
    return c;
}
uint32_t agx3_pack_qRediadd(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PU32(43,88) PU32(44,92) PB(45,96) PB(46,97) PB(47,98)
    PB(48,99) PB(49,100) PB(50,101) PB(51,102) PB(52,103) PU32(53,104)
    PU32(54,108) PU32(55,112) PU32(56,116) PU32(57,120) PU32(58,124) PU32(59,128)
    PU32(60,132) PU32(61,136) PB(62,140)
    return c;
}
uint32_t agx3_pack_cmsk(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PB(43,85) PU32(44,88) PU32(45,92) PB(46,96) PB(47,97)
    PB(48,98) PB(49,99) PB(50,100) PB(51,101) PB(52,102) PB(53,103)
    PU32(54,104) PU32(55,108) PU32(56,112) PU32(57,116) PU32(58,120) PU32(59,124)
    PU32(60,128) PU32(61,132) PB(62,136)
    return c;
}
uint32_t agx3_pack_sra(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PU32(43,88) PU32(44,92) PB(45,96) PB(46,97) PB(47,98)
    PB(48,99) PB(49,100) PB(50,101) PB(51,102) PB(52,103) PU32(53,104)
    PU32(54,108) PU32(55,112) PU32(56,116) PU32(57,120) PU32(58,124) PU32(59,128)
    PU32(60,132) PB(61,136)
    return c;
}
uint32_t agx3_pack_igemm_sg(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint16_t,0x1ff,32) PU32(15,36) PU32(16,40) PB(17,44)
    PB(18,45) PU32(19,48) PB(20,52) PU32(21,56) PU32(22,60) PU32(23,64)
    PM(24,uint8_t,0x7,68) PM(25,uint16_t,0x1ff,72) PU32(26,76) PU32(27,80) PB(28,84) PB(29,85)
    PU32(30,88) PB(31,92) PU32(32,96) PU32(33,100) PU32(34,104) PM(35,uint8_t,0x7,108)
    PU32(36,112) PU32(37,116) PB(38,120) PB(39,121) PB(40,122) PB(41,123)
    PB(42,124) PB(43,125) PB(44,126) PB(45,127) PB(46,128) PU32(47,132)
    PU32(48,136) PU32(49,140) PU32(50,144) PU32(51,148) PU32(52,152) PU32(53,156)
    PU32(54,160) PU32(55,164) PB(56,168) PU8(57,169) PU8(58,170) PU8(59,171)
    PU8(60,172) PU16(61,174) PU16(62,176) PU16(63,178) PM(64,uint8_t,0x1,180)
    return c;
}
uint32_t agx3_pack_seli16(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PM(28,uint8_t,0x1,60) PU16(29,60)
    PM(30,uint16_t,0x1ff,60) PM(31,uint16_t,0x1ff,60) PM(32,uint32_t,0x1ffff,60) PM(33,uint16_t,0x1fff,60) PM(34,uint8_t,0x7f,60) PU32(35,60)
    PM(36,uint8_t,0xf,64) PU32(37,68) PU32(38,72) PB(39,76) PU32(40,80) PB(41,84)
    PB(42,88) PM(43,uint8_t,0xf,89) PU32(44,92) PU32(45,96) PB(46,100) PB(47,101)
    PB(48,102) PB(49,103) PB(50,104) PB(51,105) PB(52,106) PB(53,107)
    PU32(54,108) PU32(55,112) PU32(56,116) PU32(57,120) PU32(58,124) PU32(59,128)
    PU32(60,132) PU32(61,136) PB(62,140)
    return c;
}
uint32_t agx3_pack_f32interp(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PM(30,uint8_t,0x1,68) PU16(31,68) PM(32,uint16_t,0x1ff,68) PM(33,uint16_t,0x1ff,68) PM(34,uint32_t,0x1ffff,68) PM(35,uint16_t,0x1fff,68)
    PM(36,uint8_t,0x7f,68) PU32(37,68) PM(38,uint8_t,0xf,72) PU32(39,76) PU32(40,80) PB(41,84)
    PU32(42,88) PB(43,92) PU32(44,96) PU32(45,100) PB(46,104) PB(47,105)
    PB(48,106) PB(49,107) PB(50,108) PB(51,109) PB(52,110) PB(53,111)
    PU32(54,112) PU32(55,116) PU32(56,120) PU32(57,124) PU32(58,128) PU32(59,132)
    PU32(60,136) PU32(61,140) PU32(62,144) PB(63,148)
    return c;
}
uint32_t agx3_pack_iadd32(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PB(43,85) PU32(44,88) PU32(45,92) PB(46,96) PB(47,97)
    PB(48,98) PB(49,99) PB(50,100) PB(51,101) PB(52,102) PB(53,103)
    PB(54,104) PU32(55,108) PU32(56,112) PU32(57,116) PU32(58,120) PU32(59,124)
    PU32(60,128) PU32(61,132) PU32(62,136) PU32(63,140) PB(64,144)
    return c;
}
uint32_t agx3_pack_quadiballot(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PB(43,85) PU32(44,88) PU32(45,92) PB(46,96) PB(47,97)
    PB(48,98) PB(49,99) PB(50,100) PB(51,101) PB(52,102) PB(53,103)
    PU32(54,104) PB(55,108) PU32(56,112) PU32(57,116) PU32(58,120) PU32(59,124)
    PU32(60,128) PU32(61,132) PU32(62,136) PU32(63,140) PB(64,144)
    return c;
}
uint32_t agx3_pack_iadd(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PB(43,85) PU32(44,88) PB(45,92) PB(46,93) PB(47,94)
    PB(48,95) PB(49,96) PB(50,97) PB(51,98) PB(52,99) PB(53,100)
    PU32(54,104) PU32(55,108) PU32(56,112) PU32(57,116) PU32(58,120) PU32(59,124)
    PU32(60,128) PU32(61,132) PU32(62,136) PB(63,140)
    return c;
}
uint32_t agx3_pack_qRedf16add(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PM(15,uint8_t,0x1,36) PU16(16,36) PM(17,uint16_t,0x1ff,36)
    PM(18,uint16_t,0x1ff,36) PM(19,uint32_t,0x1ffff,36) PM(20,uint16_t,0x1fff,36) PM(21,uint8_t,0x7f,36) PU32(22,36) PM(23,uint8_t,0xf,40)
    PU32(24,44) PU32(25,48) PB(26,52) PU32(27,56) PB(28,60) PB(29,61)
    PB(30,62) PB(31,63) PM(32,uint8_t,0x1,64) PU16(33,64) PM(34,uint16_t,0x1ff,64) PM(35,uint16_t,0x1ff,64)
    PM(36,uint32_t,0x1ffff,64) PM(37,uint16_t,0x1fff,64) PM(38,uint8_t,0x7f,64) PU32(39,64) PM(40,uint8_t,0xf,68) PU32(41,72)
    PU32(42,76) PB(43,80) PU32(44,84) PB(45,88) PU32(46,92) PU32(47,96)
    PB(48,100) PB(49,101) PB(50,102) PB(51,103) PB(52,104) PB(53,105)
    PB(54,106) PB(55,107) PU32(56,108) PU32(57,112) PU32(58,116) PU32(59,120)
    PU32(60,124) PU32(61,128) PU32(62,132) PU32(63,136) PU32(64,140) PB(65,144)
    return c;
}
uint32_t agx3_pack_sttps(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PU32(43,88) PU32(44,92) PB(45,96) PB(46,97) PB(47,98)
    PB(48,99) PB(49,100) PB(50,101) PB(51,102) PB(52,103) PB(53,104)
    PM(54,uint8_t,0xf,105) PM(55,uint8_t,0xf,106) PU32(56,108) PU16(57,112) PU32(58,116) PU32(59,120)
    PU32(60,124) PU32(61,128) PU32(62,132) PU32(63,136) PU32(64,140) PU32(65,144)
    PB(66,148)
    return c;
}
uint32_t agx3_pack_f32rcp(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PM(33,uint8_t,0x1,68) PU16(34,68) PM(35,uint16_t,0x1ff,68)
    PM(36,uint16_t,0x1ff,68) PM(37,uint32_t,0x1ffff,68) PM(38,uint16_t,0x1fff,68) PM(39,uint8_t,0x7f,68) PU32(40,68) PM(41,uint8_t,0xf,72)
    PU32(42,76) PU32(43,80) PB(44,84) PU32(45,88) PB(46,92) PU32(47,96)
    PU32(48,100) PB(49,104) PB(50,105) PB(51,106) PB(52,107) PB(53,108)
    PB(54,109) PB(55,110) PB(56,111) PU32(57,112) PU32(58,116) PU32(59,120)
    PU32(60,124) PU32(61,128) PU32(62,132) PU32(63,136) PU32(64,140) PU32(65,144)
    PB(66,148) PU32(67,152)
    return c;
}
uint32_t agx3_pack_f32setexp(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PM(33,uint8_t,0x1,68) PU16(34,68) PM(35,uint16_t,0x1ff,68)
    PM(36,uint16_t,0x1ff,68) PM(37,uint32_t,0x1ffff,68) PM(38,uint16_t,0x1fff,68) PM(39,uint8_t,0x7f,68) PU32(40,68) PM(41,uint8_t,0xf,72)
    PU32(42,76) PU32(43,80) PB(44,84) PU32(45,88) PB(46,92) PB(47,93)
    PU32(48,96) PU32(49,100) PB(50,104) PB(51,105) PB(52,106) PB(53,107)
    PB(54,108) PB(55,109) PB(56,110) PB(57,111) PB(58,112) PU32(59,116)
    PU32(60,120) PU32(61,124) PU32(62,128) PU32(63,132) PU32(64,136) PU32(65,140)
    PU32(66,144) PB(67,148)
    return c;
}
uint32_t agx3_pack_ldptr(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PB(29,60)
    PM(30,uint8_t,0xf,61) PM(31,uint8_t,0x1,64) PU16(32,64) PM(33,uint16_t,0x1ff,64) PM(34,uint16_t,0x1ff,64) PM(35,uint32_t,0x1ffff,64)
    PM(36,uint16_t,0x1fff,64) PM(37,uint8_t,0x7f,64) PU32(38,64) PM(39,uint8_t,0xf,68) PU32(40,72) PU32(41,76)
    PB(42,80) PU32(43,84) PB(44,88) PU32(45,92) PU32(46,96) PB(47,100)
    PB(48,101) PB(49,102) PB(50,103) PB(51,104) PB(52,105) PB(53,106)
    PB(54,107) PB(55,108) PU32(56,112) PU32(57,116) PU32(58,120) PU32(59,124)
    PU32(60,128) PU32(61,132) PU32(62,136) PU32(63,140) PU32(64,144) PB(65,148)
    PU32(66,152) PU32(67,156)
    return c;
}
uint32_t agx3_pack_ldtps(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PU32(43,88) PU32(44,92) PB(45,96) PB(46,97) PB(47,98)
    PB(48,99) PB(49,100) PB(50,101) PB(51,102) PB(52,103) PB(53,104)
    PM(54,uint8_t,0xf,105) PM(55,uint8_t,0xf,106) PU32(56,108) PU16(57,112) PU32(58,116) PU32(59,120)
    PU32(60,124) PU32(61,128) PU32(62,132) PU32(63,136) PU32(64,140) PU32(65,144)
    PB(66,148) PB(67,149) PM(68,uint8_t,0x3,150)
    return c;
}
uint32_t agx3_pack_f32div(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PM(33,uint8_t,0x1,68) PU16(34,68) PM(35,uint16_t,0x1ff,68)
    PM(36,uint16_t,0x1ff,68) PM(37,uint32_t,0x1ffff,68) PM(38,uint16_t,0x1fff,68) PM(39,uint8_t,0x7f,68) PU32(40,68) PM(41,uint8_t,0xf,72)
    PU32(42,76) PU32(43,80) PB(44,84) PU32(45,88) PB(46,92) PB(47,93)
    PB(48,94) PB(49,95) PU32(50,96) PU32(51,100) PB(52,104) PB(53,105)
    PB(54,106) PB(55,107) PB(56,108) PB(57,109) PB(58,110) PB(59,111)
    PU32(60,112) PU32(61,116) PU32(62,120) PU32(63,124) PU32(64,128) PU32(65,132)
    PU32(66,136) PU32(67,140) PB(68,144)
    return c;
}
uint32_t agx3_pack_f64cmp(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PB(29,58)
    PB(30,59) PM(31,uint8_t,0x1,60) PU16(32,60) PM(33,uint16_t,0x1ff,60) PM(34,uint16_t,0x1ff,60) PM(35,uint32_t,0x1ffff,60)
    PM(36,uint16_t,0x1fff,60) PM(37,uint8_t,0x7f,60) PU32(38,60) PM(39,uint8_t,0xf,64) PU32(40,68) PU32(41,72)
    PB(42,76) PU32(43,80) PB(44,84) PB(45,85) PB(46,86) PB(47,87)
    PU32(48,88) PU32(49,92) PB(50,96) PB(51,97) PB(52,98) PB(53,99)
    PB(54,100) PB(55,101) PB(56,102) PB(57,103) PU32(58,104) PU32(59,108)
    PU32(60,112) PU32(61,116) PU32(62,120) PU32(63,124) PU32(64,128) PU32(65,132)
    PU32(66,136) PB(67,140)
    return c;
}
uint32_t agx3_pack_f16add(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PM(15,uint8_t,0x1,36) PU16(16,36) PM(17,uint16_t,0x1ff,36)
    PM(18,uint16_t,0x1ff,36) PM(19,uint32_t,0x1ffff,36) PM(20,uint16_t,0x1fff,36) PM(21,uint8_t,0x7f,36) PU32(22,36) PM(23,uint8_t,0xf,40)
    PU32(24,44) PU32(25,48) PB(26,52) PU32(27,56) PB(28,60) PB(29,61)
    PB(30,62) PB(31,63) PM(32,uint8_t,0x1,64) PU16(33,64) PM(34,uint16_t,0x1ff,64) PM(35,uint16_t,0x1ff,64)
    PM(36,uint32_t,0x1ffff,64) PM(37,uint16_t,0x1fff,64) PM(38,uint8_t,0x7f,64) PU32(39,64) PM(40,uint8_t,0xf,68) PU32(41,72)
    PU32(42,76) PB(43,80) PU32(44,84) PB(45,88) PB(46,89) PB(47,90)
    PB(48,91) PU32(49,92) PU32(50,96) PB(51,100) PB(52,101) PB(53,102)
    PB(54,103) PB(55,104) PB(56,105) PB(57,106) PB(58,107) PU32(59,108)
    PU32(60,112) PU32(61,116) PU32(62,120) PU32(63,124) PU32(64,128) PU32(65,132)
    PU32(66,136) PB(67,140)
    return c;
}
uint32_t agx3_pack_quadfballot(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PB(29,58)
    PB(30,59) PM(31,uint8_t,0x1,60) PU16(32,60) PM(33,uint16_t,0x1ff,60) PM(34,uint16_t,0x1ff,60) PM(35,uint32_t,0x1ffff,60)
    PM(36,uint16_t,0x1fff,60) PM(37,uint8_t,0x7f,60) PU32(38,60) PM(39,uint8_t,0xf,64) PU32(40,68) PU32(41,72)
    PB(42,76) PU32(43,80) PB(44,84) PB(45,85) PB(46,86) PB(47,87)
    PU32(48,88) PU32(49,92) PB(50,96) PB(51,97) PB(52,98) PB(53,99)
    PB(54,100) PB(55,101) PB(56,102) PB(57,103) PU32(58,104) PB(59,108)
    PU32(60,112) PU32(61,116) PU32(62,120) PU32(63,124) PU32(64,128) PU32(65,132)
    PU32(66,136) PU32(67,140) PB(68,144) PU32(69,148)
    return c;
}
uint32_t agx3_pack_fltnorm(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PB(29,58)
    PB(30,59) PM(31,uint8_t,0x1,60) PU16(32,60) PM(33,uint16_t,0x1ff,60) PM(34,uint16_t,0x1ff,60) PM(35,uint32_t,0x1ffff,60)
    PM(36,uint16_t,0x1fff,60) PM(37,uint8_t,0x7f,60) PU32(38,60) PM(39,uint8_t,0xf,64) PU32(40,68) PU32(41,72)
    PB(42,76) PU32(43,80) PB(44,84) PB(45,85) PB(46,86) PB(47,87)
    PU32(48,88) PU32(49,92) PB(50,96) PB(51,97) PB(52,98) PB(53,99)
    PB(54,100) PB(55,101) PB(56,102) PB(57,103) PU32(58,104) PM(59,uint8_t,0x1,108)
    PU32(60,112) PU32(61,116) PU32(62,120) PU32(63,124) PU32(64,128) PU32(65,132)
    PU32(66,136) PU32(67,140) PB(68,144)
    return c;
}
uint32_t agx3_pack_f32add(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PM(33,uint8_t,0x1,68) PU16(34,68) PM(35,uint16_t,0x1ff,68)
    PM(36,uint16_t,0x1ff,68) PM(37,uint32_t,0x1ffff,68) PM(38,uint16_t,0x1fff,68) PM(39,uint8_t,0x7f,68) PU32(40,68) PM(41,uint8_t,0xf,72)
    PU32(42,76) PU32(43,80) PB(44,84) PU32(45,88) PB(46,92) PB(47,93)
    PB(48,94) PB(49,95) PU32(50,96) PU32(51,100) PB(52,104) PB(53,105)
    PB(54,106) PB(55,107) PB(56,108) PB(57,109) PB(58,110) PB(59,111)
    PU32(60,112) PU32(61,116) PU32(62,120) PU32(63,124) PU32(64,128) PU32(65,132)
    PU32(66,136) PU32(67,140) PB(68,144) PU32(69,148)
    return c;
}
uint32_t agx3_pack_f64add(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PM(33,uint8_t,0x1,68) PU16(34,68) PM(35,uint16_t,0x1ff,68)
    PM(36,uint16_t,0x1ff,68) PM(37,uint32_t,0x1ffff,68) PM(38,uint16_t,0x1fff,68) PM(39,uint8_t,0x7f,68) PU32(40,68) PM(41,uint8_t,0xf,72)
    PU32(42,76) PU32(43,80) PB(44,84) PU32(45,88) PB(46,92) PB(47,93)
    PB(48,94) PB(49,95) PU32(50,96) PU32(51,100) PB(52,104) PB(53,105)
    PB(54,106) PB(55,107) PB(56,108) PB(57,109) PB(58,110) PB(59,111)
    PU32(60,112) PU32(61,116) PU32(62,120) PU32(63,124) PU32(64,128) PU32(65,132)
    PU32(66,136) PU32(67,140) PU32(68,144) PB(69,148)
    return c;
}
uint32_t agx3_pack_packhfp8(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PB(29,58)
    PB(30,59) PM(31,uint8_t,0x1,60) PU16(32,60) PM(33,uint16_t,0x1ff,60) PM(34,uint16_t,0x1ff,60) PM(35,uint32_t,0x1ffff,60)
    PM(36,uint16_t,0x1fff,60) PM(37,uint8_t,0x7f,60) PU32(38,60) PM(39,uint8_t,0xf,64) PU32(40,68) PU32(41,72)
    PB(42,76) PU32(43,80) PB(44,84) PB(45,85) PB(46,86) PB(47,87)
    PU32(48,88) PU32(49,92) PB(50,96) PB(51,97) PB(52,98) PB(53,99)
    PB(54,100) PB(55,101) PB(56,102) PB(57,103) PB(58,104) PU32(59,108)
    PM(60,uint8_t,0x1,112) PU32(61,116) PU32(62,120) PU32(63,124) PU32(64,128) PU32(65,132)
    PU32(66,136) PU32(67,140) PU32(68,144) PB(69,148)
    return c;
}
uint32_t agx3_pack_f32sincos_outcond(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PM(33,uint8_t,0x1,68) PU16(34,68) PM(35,uint16_t,0x1ff,68)
    PM(36,uint16_t,0x1ff,68) PM(37,uint32_t,0x1ffff,68) PM(38,uint16_t,0x1fff,68) PM(39,uint8_t,0x7f,68) PU32(40,68) PM(41,uint8_t,0xf,72)
    PU32(42,76) PU32(43,80) PB(44,84) PU32(45,88) PB(46,92) PB(47,93)
    PB(48,94) PB(49,95) PU32(50,96) PU32(51,100) PB(52,104) PB(53,105)
    PB(54,106) PB(55,107) PB(56,108) PB(57,109) PB(58,110) PB(59,111)
    PU32(60,112) PU32(61,116) PU32(62,120) PU32(63,124) PU32(64,128) PU32(65,132)
    PU32(66,136) PU32(67,140) PB(68,144) PU32(69,148) PB(70,152)
    return c;
}
uint32_t agx3_pack_self16(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PM(33,uint8_t,0x1,68) PU16(34,68) PM(35,uint16_t,0x1ff,68)
    PM(36,uint16_t,0x1ff,68) PM(37,uint32_t,0x1ffff,68) PM(38,uint16_t,0x1fff,68) PM(39,uint8_t,0x7f,68) PU32(40,68) PM(41,uint8_t,0xf,72)
    PU32(42,76) PU32(43,80) PB(44,84) PU32(45,88) PB(46,92) PB(47,93)
    PB(48,94) PB(49,95) PB(50,96) PM(51,uint8_t,0xf,97) PU32(52,100) PU32(53,104)
    PB(54,108) PB(55,109) PB(56,110) PB(57,111) PB(58,112) PB(59,113)
    PB(60,114) PB(61,115) PU32(62,116) PU32(63,120) PU32(64,124) PU32(65,128)
    PU32(66,132) PU32(67,136) PU32(68,140) PU32(69,144) PB(70,148)
    return c;
}
uint32_t agx3_pack_fGeMM(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint16_t,0x1ff,4) PU32(1,8) PU32(2,12) PB(3,16) PB(4,17) PU32(5,20)
    PB(6,24) PB(7,25) PM(8,uint16_t,0x1ff,28) PU32(9,32) PU32(10,36) PB(11,40)
    PB(12,41) PU32(13,44) PB(14,48) PU32(15,52) PU32(16,56) PU32(17,60)
    PM(18,uint8_t,0x7,64) PM(19,uint16_t,0x1ff,68) PU32(20,72) PU32(21,76) PB(22,80) PB(23,81)
    PU32(24,84) PB(25,88) PU32(26,92) PU32(27,96) PU32(28,100) PM(29,uint8_t,0x7,104)
    PU32(30,108) PU32(31,112) PU32(32,116) PB(33,120) PB(34,121) PB(35,122)
    PB(36,123) PB(37,124) PB(38,125) PB(39,126) PB(40,127) PB(41,128)
    PU32(42,132) PU32(43,136) PU32(44,140) PU32(45,144) PU32(46,148) PU32(47,152)
    PU32(48,156) PU32(49,160) PU32(50,164) PU32(51,168) PB(52,172) PU8(53,173)
    PU8(54,174) PU8(55,175) PU8(56,176) PU16(57,178) PU16(58,180) PU16(59,182)
    PM(60,uint16_t,0x1ff,184) PU32(61,188) PU32(62,192) PM(63,uint8_t,0x1,196) PM(64,uint8_t,0x3,197) PB(65,198)
    PB(66,199) PM(67,uint16_t,0x1ff,200) PU32(68,204) PU32(69,208) PM(70,uint8_t,0x1,212) PM(71,uint8_t,0x3,213)
    PB(72,214) PB(73,215)
    return c;
}
uint32_t agx3_pack_f32divroundstep1(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PM(28,uint8_t,0x1,60) PU16(29,60)
    PM(30,uint16_t,0x1ff,60) PM(31,uint16_t,0x1ff,60) PM(32,uint32_t,0x1ffff,60) PM(33,uint16_t,0x1fff,60) PM(34,uint8_t,0x7f,60) PU32(35,60)
    PM(36,uint8_t,0xf,64) PU32(37,68) PU32(38,72) PB(39,76) PU32(40,80) PB(41,84)
    PM(42,uint8_t,0x1,88) PU16(43,88) PM(44,uint16_t,0x1ff,88) PM(45,uint16_t,0x1ff,88) PM(46,uint32_t,0x1ffff,88) PM(47,uint16_t,0x1fff,88)
    PM(48,uint8_t,0x7f,88) PU32(49,88) PM(50,uint8_t,0xf,92) PU32(51,96) PU32(52,100) PB(53,104)
    PU32(54,108) PB(55,112) PU32(56,116) PU32(57,120) PB(58,124) PB(59,125)
    PB(60,126) PB(61,127) PB(62,128) PB(63,129) PB(64,130) PB(65,131)
    PU32(66,132) PU32(67,136) PU32(68,140) PU32(69,144) PU32(70,148) PU32(71,152)
    PU32(72,156) PU32(73,160) PB(74,164)
    return c;
}
uint32_t agx3_pack_extract(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PM(43,uint8_t,0x1,88) PU16(44,88) PM(45,uint16_t,0x1ff,88) PM(46,uint16_t,0x1ff,88) PM(47,uint32_t,0x1ffff,88)
    PM(48,uint16_t,0x1fff,88) PM(49,uint8_t,0x7f,88) PU32(50,88) PM(51,uint8_t,0xf,92) PU32(52,96) PU32(53,100)
    PB(54,104) PU32(55,108) PB(56,112) PM(57,uint8_t,0x1f,116) PU32(58,120) PU32(59,124)
    PB(60,128) PB(61,129) PB(62,130) PB(63,131) PB(64,132) PB(65,133)
    PB(66,134) PB(67,135) PU32(68,136) PU32(69,140) PU32(70,144) PU32(71,148)
    PU32(72,152) PU32(73,156) PU32(74,160) PU32(75,164) PB(76,168)
    return c;
}
uint32_t agx3_pack_imadd64(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PB(43,85) PM(44,uint8_t,0x1,88) PU16(45,88) PM(46,uint16_t,0x1ff,88) PM(47,uint16_t,0x1ff,88)
    PM(48,uint32_t,0x1ffff,88) PM(49,uint16_t,0x1fff,88) PM(50,uint8_t,0x7f,88) PU32(51,88) PM(52,uint8_t,0xf,92) PU32(53,96)
    PU32(54,100) PB(55,104) PU32(56,108) PB(57,112) PB(58,113) PU32(59,116)
    PU32(60,120) PB(61,124) PB(62,125) PB(63,126) PB(64,127) PB(65,128)
    PB(66,129) PB(67,130) PB(68,131) PU32(69,132) PU32(70,136) PU32(71,140)
    PU32(72,144) PU32(73,148) PU32(74,152) PU32(75,156) PU32(76,160) PB(77,164)
    return c;
}
uint32_t agx3_pack_imadd(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PB(43,85) PM(44,uint8_t,0x1,88) PU16(45,88) PM(46,uint16_t,0x1ff,88) PM(47,uint16_t,0x1ff,88)
    PM(48,uint32_t,0x1ffff,88) PM(49,uint16_t,0x1fff,88) PM(50,uint8_t,0x7f,88) PU32(51,88) PM(52,uint8_t,0xf,92) PU32(53,96)
    PU32(54,100) PB(55,104) PU32(56,108) PB(57,112) PB(58,113) PU32(59,116)
    PB(60,120) PB(61,121) PB(62,122) PB(63,123) PB(64,124) PB(65,125)
    PB(66,126) PB(67,127) PB(68,128) PU32(69,132) PU32(70,136) PU32(71,140)
    PU32(72,144) PU32(73,148) PU32(74,152) PU32(75,156) PU32(76,160) PB(77,164)
    return c;
}
uint32_t agx3_pack_icmp3(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PB(14,29) PM(15,uint8_t,0x1,32) PU16(16,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint16_t,0x1ff,32) PM(19,uint32_t,0x1ffff,32) PM(20,uint16_t,0x1fff,32) PM(21,uint8_t,0x7f,32) PU32(22,32) PM(23,uint8_t,0xf,36)
    PU32(24,40) PU32(25,44) PB(26,48) PU32(27,52) PB(28,56) PB(29,57)
    PM(30,uint8_t,0x1,60) PU16(31,60) PM(32,uint16_t,0x1ff,60) PM(33,uint16_t,0x1ff,60) PM(34,uint32_t,0x1ffff,60) PM(35,uint16_t,0x1fff,60)
    PM(36,uint8_t,0x7f,60) PU32(37,60) PM(38,uint8_t,0xf,64) PU32(39,68) PU32(40,72) PB(41,76)
    PU32(42,80) PB(43,84) PB(44,85) PB(45,88) PM(46,uint8_t,0xf,89) PU32(47,92)
    PU32(48,96) PB(49,100) PB(50,101) PB(51,102) PB(52,103) PB(53,104)
    PB(54,105) PB(55,106) PB(56,107) PU32(57,108) PU32(58,112) PU32(59,116)
    PU32(60,120) PU32(61,124) PU32(62,128) PU32(63,132) PU32(64,136) PB(65,140)
    PB(66,141) PB(67,142) PB(68,143) PB(69,144) PB(70,145) PB(71,146)
    PB(72,147) PB(73,148) PU32(74,152) PU32(75,156) PU32(76,160)
    return c;
}
uint32_t agx3_pack_iselp16(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PB(0,4) PM(1,uint8_t,0xf,5) PM(2,uint8_t,0x1,8) PU16(3,8) PM(4,uint16_t,0x1ff,8) PM(5,uint16_t,0x1ff,8)
    PM(6,uint32_t,0x1ffff,8) PM(7,uint16_t,0x1fff,8) PM(8,uint8_t,0x7f,8) PU32(9,8) PM(10,uint8_t,0xf,12) PU32(11,16)
    PU32(12,20) PB(13,24) PU32(14,28) PB(15,32) PB(16,33) PM(17,uint8_t,0x1,36)
    PU16(18,36) PM(19,uint16_t,0x1ff,36) PM(20,uint16_t,0x1ff,36) PM(21,uint32_t,0x1ffff,36) PM(22,uint16_t,0x1fff,36) PM(23,uint8_t,0x7f,36)
    PU32(24,36) PM(25,uint8_t,0xf,40) PU32(26,44) PU32(27,48) PB(28,52) PU32(29,56)
    PB(30,60) PB(31,61) PM(32,uint8_t,0x1,64) PU16(33,64) PM(34,uint16_t,0x1ff,64) PM(35,uint16_t,0x1ff,64)
    PM(36,uint32_t,0x1ffff,64) PM(37,uint16_t,0x1fff,64) PM(38,uint8_t,0x7f,64) PU32(39,64) PM(40,uint8_t,0xf,68) PU32(41,72)
    PU32(42,76) PB(43,80) PU32(44,84) PB(45,88) PM(46,uint8_t,0x1,92) PU16(47,92)
    PM(48,uint16_t,0x1ff,92) PM(49,uint16_t,0x1ff,92) PM(50,uint32_t,0x1ffff,92) PM(51,uint16_t,0x1fff,92) PM(52,uint8_t,0x7f,92) PU32(53,92)
    PM(54,uint8_t,0xf,96) PU32(55,100) PU32(56,104) PB(57,108) PU32(58,112) PB(59,116)
    PU32(60,120) PU32(61,124) PB(62,128) PB(63,129) PB(64,130) PB(65,131)
    PB(66,132) PB(67,133) PB(68,134) PB(69,135) PU32(70,136) PU32(71,140)
    PU32(72,144) PU32(73,148) PU32(74,152) PU32(75,156) PU32(76,160) PU32(77,164)
    PU32(78,168) PB(79,172)
    return c;
}
uint32_t agx3_pack_edgechk(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PB(43,85) PM(44,uint8_t,0x1,88) PU16(45,88) PM(46,uint16_t,0x1ff,88) PM(47,uint16_t,0x1ff,88)
    PM(48,uint32_t,0x1ffff,88) PM(49,uint16_t,0x1fff,88) PM(50,uint8_t,0x7f,88) PU32(51,88) PM(52,uint8_t,0xf,92) PU32(53,96)
    PU32(54,100) PB(55,104) PU32(56,108) PB(57,112) PB(58,113) PU32(59,116)
    PU32(60,120) PB(61,124) PB(62,125) PB(63,126) PB(64,127) PB(65,128)
    PB(66,129) PB(67,130) PB(68,131) PU32(69,132) PU32(70,136) PU32(71,140)
    PU32(72,144) PU32(73,148) PU32(74,152) PU32(75,156) PU32(76,160) PB(77,164)
    PM(78,uint8_t,0x1,165)
    return c;
}
uint32_t agx3_pack_imsub32(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PB(43,85) PM(44,uint8_t,0x1,88) PU16(45,88) PM(46,uint16_t,0x1ff,88) PM(47,uint16_t,0x1ff,88)
    PM(48,uint32_t,0x1ffff,88) PM(49,uint16_t,0x1fff,88) PM(50,uint8_t,0x7f,88) PU32(51,88) PM(52,uint8_t,0xf,92) PU32(53,96)
    PU32(54,100) PB(55,104) PU32(56,108) PB(57,112) PB(58,113) PU32(59,116)
    PU32(60,120) PB(61,124) PB(62,125) PB(63,126) PB(64,127) PB(65,128)
    PB(66,129) PB(67,130) PB(68,131) PB(69,132) PU32(70,136) PU32(71,140)
    PU32(72,144) PU32(73,148) PU32(74,152) PU32(75,156) PU32(76,160) PU32(77,164)
    PB(78,168)
    return c;
}
uint32_t agx3_pack_imadd32(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PB(43,85) PM(44,uint8_t,0x1,88) PU16(45,88) PM(46,uint16_t,0x1ff,88) PM(47,uint16_t,0x1ff,88)
    PM(48,uint32_t,0x1ffff,88) PM(49,uint16_t,0x1fff,88) PM(50,uint8_t,0x7f,88) PU32(51,88) PM(52,uint8_t,0xf,92) PU32(53,96)
    PU32(54,100) PB(55,104) PU32(56,108) PB(57,112) PB(58,113) PU32(59,116)
    PU32(60,120) PB(61,124) PB(62,125) PB(63,126) PB(64,127) PB(65,128)
    PB(66,129) PB(67,130) PB(68,131) PB(69,132) PU32(70,136) PU32(71,140)
    PU32(72,144) PU32(73,148) PU32(74,152) PU32(75,156) PU32(76,160) PU32(77,164)
    PB(78,168) PB(79,169)
    return c;
}
uint32_t agx3_pack_f32divroundstep2(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PM(30,uint8_t,0x1,68) PU16(31,68) PM(32,uint16_t,0x1ff,68) PM(33,uint16_t,0x1ff,68) PM(34,uint32_t,0x1ffff,68) PM(35,uint16_t,0x1fff,68)
    PM(36,uint8_t,0x7f,68) PU32(37,68) PM(38,uint8_t,0xf,72) PU32(39,76) PU32(40,80) PB(41,84)
    PU32(42,88) PB(43,92) PB(44,93) PB(45,94) PB(46,95) PM(47,uint8_t,0x1,96)
    PU16(48,96) PM(49,uint16_t,0x1ff,96) PM(50,uint16_t,0x1ff,96) PM(51,uint32_t,0x1ffff,96) PM(52,uint16_t,0x1fff,96) PM(53,uint8_t,0x7f,96)
    PU32(54,96) PM(55,uint8_t,0xf,100) PU32(56,104) PU32(57,108) PB(58,112) PU32(59,116)
    PB(60,120) PB(61,121) PB(62,122) PB(63,123) PU32(64,124) PU32(65,128)
    PB(66,132) PB(67,133) PB(68,134) PB(69,135) PB(70,136) PB(71,137)
    PB(72,138) PB(73,139) PU32(74,140) PU32(75,144) PU32(76,148) PU32(77,152)
    PU32(78,156) PU32(79,160) PU32(80,164) PU32(81,168) PB(82,172)
    return c;
}
uint32_t agx3_pack_f32fastdivstep2(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PM(33,uint8_t,0x1,68) PU16(34,68) PM(35,uint16_t,0x1ff,68)
    PM(36,uint16_t,0x1ff,68) PM(37,uint32_t,0x1ffff,68) PM(38,uint16_t,0x1fff,68) PM(39,uint8_t,0x7f,68) PU32(40,68) PM(41,uint8_t,0xf,72)
    PU32(42,76) PU32(43,80) PB(44,84) PU32(45,88) PB(46,92) PM(47,uint8_t,0x1,96)
    PU16(48,96) PM(49,uint16_t,0x1ff,96) PM(50,uint16_t,0x1ff,96) PM(51,uint32_t,0x1ffff,96) PM(52,uint16_t,0x1fff,96) PM(53,uint8_t,0x7f,96)
    PU32(54,96) PM(55,uint8_t,0xf,100) PU32(56,104) PU32(57,108) PB(58,112) PU32(59,116)
    PB(60,120) PB(61,121) PB(62,122) PB(63,123) PU32(64,124) PU32(65,128)
    PB(66,132) PB(67,133) PB(68,134) PB(69,135) PB(70,136) PB(71,137)
    PB(72,138) PB(73,139) PU32(74,140) PU32(75,144) PU32(76,148) PU32(77,152)
    PU32(78,156) PU32(79,160) PU32(80,164) PU32(81,168) PB(82,172)
    return c;
}
uint32_t agx3_pack_fcmp3(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PB(14,29) PB(15,30) PB(16,31) PM(17,uint8_t,0x1,32)
    PU16(18,32) PM(19,uint16_t,0x1ff,32) PM(20,uint16_t,0x1ff,32) PM(21,uint32_t,0x1ffff,32) PM(22,uint16_t,0x1fff,32) PM(23,uint8_t,0x7f,32)
    PU32(24,32) PM(25,uint8_t,0xf,36) PU32(26,40) PU32(27,44) PB(28,48) PU32(29,52)
    PB(30,56) PB(31,57) PB(32,58) PB(33,59) PM(34,uint8_t,0x1,60) PU16(35,60)
    PM(36,uint16_t,0x1ff,60) PM(37,uint16_t,0x1ff,60) PM(38,uint32_t,0x1ffff,60) PM(39,uint16_t,0x1fff,60) PM(40,uint8_t,0x7f,60) PU32(41,60)
    PM(42,uint8_t,0xf,64) PU32(43,68) PU32(44,72) PB(45,76) PU32(46,80) PB(47,84)
    PB(48,85) PB(49,86) PB(50,87) PB(51,88) PM(52,uint8_t,0xf,89) PU32(53,92)
    PU32(54,96) PB(55,100) PB(56,101) PB(57,102) PB(58,103) PB(59,104)
    PB(60,105) PB(61,106) PB(62,107) PU32(63,108) PU32(64,112) PU32(65,116)
    PU32(66,120) PU32(67,124) PU32(68,128) PU32(69,132) PU32(70,136) PB(71,140)
    PB(72,141) PB(73,142) PB(74,143) PB(75,144) PB(76,145) PB(77,146)
    PB(78,147) PB(79,148) PU32(80,152) PU32(81,156) PU32(82,160)
    return c;
}
uint32_t agx3_pack_f64powr(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PM(33,uint8_t,0x1,68) PU16(34,68) PM(35,uint16_t,0x1ff,68)
    PM(36,uint16_t,0x1ff,68) PM(37,uint32_t,0x1ffff,68) PM(38,uint16_t,0x1fff,68) PM(39,uint8_t,0x7f,68) PU32(40,68) PM(41,uint8_t,0xf,72)
    PU32(42,76) PU32(43,80) PB(44,84) PU32(45,88) PB(46,92) PB(47,93)
    PB(48,94) PB(49,95) PM(50,uint8_t,0x1,96) PU16(51,96) PM(52,uint16_t,0x1ff,96) PM(53,uint16_t,0x1ff,96)
    PM(54,uint32_t,0x1ffff,96) PM(55,uint16_t,0x1fff,96) PM(56,uint8_t,0x7f,96) PU32(57,96) PM(58,uint8_t,0xf,100) PU32(59,104)
    PU32(60,108) PB(61,112) PU32(62,116) PB(63,120) PB(64,121) PB(65,122)
    PB(66,123) PU32(67,124) PU32(68,128) PB(69,132) PB(70,133) PB(71,134)
    PB(72,135) PB(73,136) PB(74,137) PB(75,138) PB(76,139) PU32(77,140)
    PU32(78,144) PU32(79,148) PU32(80,152) PU32(81,156) PU32(82,160) PU32(83,164)
    PU32(84,168) PB(85,172)
    return c;
}
uint32_t agx3_pack_f16fma(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PM(15,uint8_t,0x1,36) PU16(16,36) PM(17,uint16_t,0x1ff,36)
    PM(18,uint16_t,0x1ff,36) PM(19,uint32_t,0x1ffff,36) PM(20,uint16_t,0x1fff,36) PM(21,uint8_t,0x7f,36) PU32(22,36) PM(23,uint8_t,0xf,40)
    PU32(24,44) PU32(25,48) PB(26,52) PU32(27,56) PB(28,60) PB(29,61)
    PB(30,62) PB(31,63) PM(32,uint8_t,0x1,64) PU16(33,64) PM(34,uint16_t,0x1ff,64) PM(35,uint16_t,0x1ff,64)
    PM(36,uint32_t,0x1ffff,64) PM(37,uint16_t,0x1fff,64) PM(38,uint8_t,0x7f,64) PU32(39,64) PM(40,uint8_t,0xf,68) PU32(41,72)
    PU32(42,76) PB(43,80) PU32(44,84) PB(45,88) PB(46,89) PB(47,90)
    PB(48,91) PM(49,uint8_t,0x1,92) PU16(50,92) PM(51,uint16_t,0x1ff,92) PM(52,uint16_t,0x1ff,92) PM(53,uint32_t,0x1ffff,92)
    PM(54,uint16_t,0x1fff,92) PM(55,uint8_t,0x7f,92) PU32(56,92) PM(57,uint8_t,0xf,96) PU32(58,100) PU32(59,104)
    PB(60,108) PU32(61,112) PB(62,116) PB(63,117) PB(64,118) PB(65,119)
    PU32(66,120) PU32(67,124) PB(68,128) PB(69,129) PB(70,130) PB(71,131)
    PB(72,132) PB(73,133) PB(74,134) PB(75,135) PU32(76,136) PU32(77,140)
    PU32(78,144) PU32(79,148) PU32(80,152) PU32(81,156) PU32(82,160) PU32(83,164)
    PB(84,168)
    return c;
}
uint32_t agx3_pack_fselp16(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PB(0,4) PM(1,uint8_t,0xf,5) PM(2,uint8_t,0x1,8) PU16(3,8) PM(4,uint16_t,0x1ff,8) PM(5,uint16_t,0x1ff,8)
    PM(6,uint32_t,0x1ffff,8) PM(7,uint16_t,0x1fff,8) PM(8,uint8_t,0x7f,8) PU32(9,8) PM(10,uint8_t,0xf,12) PU32(11,16)
    PU32(12,20) PB(13,24) PU32(14,28) PB(15,32) PB(16,33) PB(17,34)
    PB(18,35) PM(19,uint8_t,0x1,36) PU16(20,36) PM(21,uint16_t,0x1ff,36) PM(22,uint16_t,0x1ff,36) PM(23,uint32_t,0x1ffff,36)
    PM(24,uint16_t,0x1fff,36) PM(25,uint8_t,0x7f,36) PU32(26,36) PM(27,uint8_t,0xf,40) PU32(28,44) PU32(29,48)
    PB(30,52) PU32(31,56) PB(32,60) PB(33,61) PB(34,62) PB(35,63)
    PM(36,uint8_t,0x1,64) PU16(37,64) PM(38,uint16_t,0x1ff,64) PM(39,uint16_t,0x1ff,64) PM(40,uint32_t,0x1ffff,64) PM(41,uint16_t,0x1fff,64)
    PM(42,uint8_t,0x7f,64) PU32(43,64) PM(44,uint8_t,0xf,68) PU32(45,72) PU32(46,76) PB(47,80)
    PU32(48,84) PB(49,88) PM(50,uint8_t,0x1,92) PU16(51,92) PM(52,uint16_t,0x1ff,92) PM(53,uint16_t,0x1ff,92)
    PM(54,uint32_t,0x1ffff,92) PM(55,uint16_t,0x1fff,92) PM(56,uint8_t,0x7f,92) PU32(57,92) PM(58,uint8_t,0xf,96) PU32(59,100)
    PU32(60,104) PB(61,108) PU32(62,112) PB(63,116) PU32(64,120) PU32(65,124)
    PB(66,128) PB(67,129) PB(68,130) PB(69,131) PB(70,132) PB(71,133)
    PB(72,134) PB(73,135) PU32(74,136) PU32(75,140) PU32(76,144) PU32(77,148)
    PU32(78,152) PU32(79,156) PU32(80,160) PU32(81,164) PU32(82,168) PB(83,172)
    PU32(84,176)
    return c;
}
uint32_t agx3_pack_f32matmad4x4(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PM(33,uint8_t,0x1,68) PU16(34,68) PM(35,uint16_t,0x1ff,68)
    PM(36,uint16_t,0x1ff,68) PM(37,uint32_t,0x1ffff,68) PM(38,uint16_t,0x1fff,68) PM(39,uint8_t,0x7f,68) PU32(40,68) PM(41,uint8_t,0xf,72)
    PU32(42,76) PU32(43,80) PB(44,84) PU32(45,88) PB(46,92) PB(47,93)
    PB(48,94) PB(49,95) PM(50,uint8_t,0x1,96) PU16(51,96) PM(52,uint16_t,0x1ff,96) PM(53,uint16_t,0x1ff,96)
    PM(54,uint32_t,0x1ffff,96) PM(55,uint16_t,0x1fff,96) PM(56,uint8_t,0x7f,96) PU32(57,96) PM(58,uint8_t,0xf,100) PU32(59,104)
    PU32(60,108) PB(61,112) PU32(62,116) PB(63,120) PB(64,121) PB(65,122)
    PB(66,123) PU32(67,124) PU32(68,128) PB(69,132) PB(70,133) PB(71,134)
    PB(72,135) PB(73,136) PB(74,137) PB(75,138) PB(76,139) PU32(77,140)
    PU32(78,144) PU32(79,148) PU32(80,152) PU32(81,156) PU32(82,160) PU32(83,164)
    PU32(84,168) PB(85,172) PU32(86,176)
    return c;
}
uint32_t agx3_pack_f64fma(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PM(33,uint8_t,0x1,68) PU16(34,68) PM(35,uint16_t,0x1ff,68)
    PM(36,uint16_t,0x1ff,68) PM(37,uint32_t,0x1ffff,68) PM(38,uint16_t,0x1fff,68) PM(39,uint8_t,0x7f,68) PU32(40,68) PM(41,uint8_t,0xf,72)
    PU32(42,76) PU32(43,80) PB(44,84) PU32(45,88) PB(46,92) PB(47,93)
    PB(48,94) PB(49,95) PM(50,uint8_t,0x1,96) PU16(51,96) PM(52,uint16_t,0x1ff,96) PM(53,uint16_t,0x1ff,96)
    PM(54,uint32_t,0x1ffff,96) PM(55,uint16_t,0x1fff,96) PM(56,uint8_t,0x7f,96) PU32(57,96) PM(58,uint8_t,0xf,100) PU32(59,104)
    PU32(60,108) PB(61,112) PU32(62,116) PB(63,120) PB(64,121) PB(65,122)
    PB(66,123) PU32(67,124) PU32(68,128) PB(69,132) PB(70,133) PB(71,134)
    PB(72,135) PB(73,136) PB(74,137) PB(75,138) PB(76,139) PU32(77,140)
    PU32(78,144) PU32(79,148) PU32(80,152) PU32(81,156) PU32(82,160) PU32(83,164)
    PU32(84,168) PU32(85,172) PB(86,176)
    return c;
}
uint32_t agx3_pack_isel3i16(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PB(43,85) PM(44,uint8_t,0x1,88) PU16(45,88) PM(46,uint16_t,0x1ff,88) PM(47,uint16_t,0x1ff,88)
    PM(48,uint32_t,0x1ffff,88) PM(49,uint16_t,0x1fff,88) PM(50,uint8_t,0x7f,88) PU32(51,88) PM(52,uint8_t,0xf,92) PU32(53,96)
    PU32(54,100) PB(55,104) PU32(56,108) PB(57,112) PB(58,113) PU32(59,116)
    PU32(60,120) PB(61,124) PB(62,125) PB(63,126) PB(64,127) PB(65,128)
    PB(66,129) PB(67,130) PB(68,131) PU32(69,132) PU32(70,136) PU32(71,140)
    PU32(72,144) PU32(73,148) PU32(74,152) PU32(75,156) PU32(76,160) PB(77,164)
    PU32(78,168) PU32(79,172) PU32(80,176) PU32(81,180) PU32(82,184) PU32(83,188)
    PU32(84,192) PU32(85,196) PU32(86,200) PU32(87,204) PU32(88,208)
    return c;
}
uint32_t agx3_pack_f32sincos_rangesel(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PM(33,uint8_t,0x1,68) PU16(34,68) PM(35,uint16_t,0x1ff,68)
    PM(36,uint16_t,0x1ff,68) PM(37,uint32_t,0x1ffff,68) PM(38,uint16_t,0x1fff,68) PM(39,uint8_t,0x7f,68) PU32(40,68) PM(41,uint8_t,0xf,72)
    PU32(42,76) PU32(43,80) PB(44,84) PU32(45,88) PB(46,92) PB(47,93)
    PB(48,94) PB(49,95) PM(50,uint8_t,0x1,96) PU16(51,96) PM(52,uint16_t,0x1ff,96) PM(53,uint16_t,0x1ff,96)
    PM(54,uint32_t,0x1ffff,96) PM(55,uint16_t,0x1fff,96) PM(56,uint8_t,0x7f,96) PU32(57,96) PM(58,uint8_t,0xf,100) PU32(59,104)
    PU32(60,108) PB(61,112) PU32(62,116) PB(63,120) PB(64,121) PB(65,122)
    PB(66,123) PU32(67,124) PU32(68,128) PB(69,132) PB(70,133) PB(71,134)
    PB(72,135) PB(73,136) PB(74,137) PB(75,138) PB(76,139) PU32(77,140)
    PU32(78,144) PU32(79,148) PU32(80,152) PU32(81,156) PU32(82,160) PU32(83,164)
    PU32(84,168) PB(85,172) PU32(86,176) PB(87,180)
    return c;
}
uint32_t agx3_pack_iseli16(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PM(29,uint8_t,0x1,60)
    PU16(30,60) PM(31,uint16_t,0x1ff,60) PM(32,uint16_t,0x1ff,60) PM(33,uint32_t,0x1ffff,60) PM(34,uint16_t,0x1fff,60) PM(35,uint8_t,0x7f,60)
    PU32(36,60) PM(37,uint8_t,0xf,64) PU32(38,68) PU32(39,72) PB(40,76) PU32(41,80)
    PB(42,84) PB(43,85) PM(44,uint8_t,0x1,88) PU16(45,88) PM(46,uint16_t,0x1ff,88) PM(47,uint16_t,0x1ff,88)
    PM(48,uint32_t,0x1ffff,88) PM(49,uint16_t,0x1fff,88) PM(50,uint8_t,0x7f,88) PU32(51,88) PM(52,uint8_t,0xf,92) PU32(53,96)
    PU32(54,100) PB(55,104) PU32(56,108) PB(57,112) PM(58,uint8_t,0x1,116) PU16(59,116)
    PM(60,uint16_t,0x1ff,116) PM(61,uint16_t,0x1ff,116) PM(62,uint32_t,0x1ffff,116) PM(63,uint16_t,0x1fff,116) PM(64,uint8_t,0x7f,116) PU32(65,116)
    PM(66,uint8_t,0xf,120) PU32(67,124) PU32(68,128) PB(69,132) PU32(70,136) PB(71,140)
    PU32(72,144) PU32(73,148) PB(74,152) PB(75,153) PB(76,154) PB(77,155)
    PB(78,156) PB(79,157) PB(80,158) PB(81,159) PU32(82,160) PU32(83,164)
    PU32(84,168) PU32(85,172) PU32(86,176) PU32(87,180) PU32(88,184) PU32(89,188)
    PU32(90,192) PB(91,196)
    return c;
}
uint32_t agx3_pack_lstcol(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PB(13,28) PS(14,uint16_t,11,32) PS(15,uint16_t,11,34) PU32(16,36) PU32(17,40)
    PB(18,44) PB(19,45) PB(20,46) PB(21,47) PB(22,48) PB(23,49)
    PB(24,50) PB(25,51) PM(26,uint8_t,0xf,52) PM(27,uint8_t,0xf,53) PM(28,uint8_t,0x1,56) PU16(29,56)
    PM(30,uint16_t,0x1ff,56) PM(31,uint16_t,0x1ff,56) PM(32,uint32_t,0x1ffff,56) PM(33,uint16_t,0x1fff,56) PM(34,uint8_t,0x7f,56) PU32(35,56)
    PM(36,uint8_t,0xf,60) PU32(37,64) PU32(38,68) PB(39,72) PU32(40,76) PB(41,80)
    PM(42,uint8_t,0x1,84) PU16(43,84) PM(44,uint16_t,0x1ff,84) PM(45,uint16_t,0x1ff,84) PM(46,uint32_t,0x1ffff,84) PM(47,uint16_t,0x1fff,84)
    PM(48,uint8_t,0x7f,84) PU32(49,84) PM(50,uint8_t,0xf,88) PU32(51,92) PU32(52,96) PB(53,100)
    PU32(54,104) PB(55,108) PM(56,uint8_t,0x1,112) PU16(57,112) PM(58,uint16_t,0x1ff,112) PM(59,uint16_t,0x1ff,112)
    PM(60,uint32_t,0x1ffff,112) PM(61,uint16_t,0x1fff,112) PM(62,uint8_t,0x7f,112) PU32(63,112) PM(64,uint8_t,0xf,116) PU32(65,120)
    PU32(66,124) PB(67,128) PU32(68,132) PB(69,136) PU32(70,140) PU32(71,144)
    PU32(72,148) PU32(73,152) PU32(74,156) PU32(75,160) PU32(76,164) PU32(77,168)
    PB(78,172) PM(79,uint8_t,0x1,176) PU16(80,176) PM(81,uint16_t,0x1ff,176) PM(82,uint16_t,0x1ff,176) PM(83,uint32_t,0x1ffff,176)
    PM(84,uint16_t,0x1fff,176) PM(85,uint8_t,0x7f,176) PU32(86,176) PM(87,uint8_t,0xf,180) PU32(88,184) PU32(89,188)
    PB(90,192) PU32(91,196) PB(92,200)
    return c;
}
uint32_t agx3_pack_fsel3i16(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PB(28,57) PB(29,58)
    PB(30,59) PM(31,uint8_t,0x1,60) PU16(32,60) PM(33,uint16_t,0x1ff,60) PM(34,uint16_t,0x1ff,60) PM(35,uint32_t,0x1ffff,60)
    PM(36,uint16_t,0x1fff,60) PM(37,uint8_t,0x7f,60) PU32(38,60) PM(39,uint8_t,0xf,64) PU32(40,68) PU32(41,72)
    PB(42,76) PU32(43,80) PB(44,84) PB(45,85) PB(46,86) PB(47,87)
    PM(48,uint8_t,0x1,88) PU16(49,88) PM(50,uint16_t,0x1ff,88) PM(51,uint16_t,0x1ff,88) PM(52,uint32_t,0x1ffff,88) PM(53,uint16_t,0x1fff,88)
    PM(54,uint8_t,0x7f,88) PU32(55,88) PM(56,uint8_t,0xf,92) PU32(57,96) PU32(58,100) PB(59,104)
    PU32(60,108) PB(61,112) PB(62,113) PB(63,114) PB(64,115) PU32(65,116)
    PU32(66,120) PB(67,124) PB(68,125) PB(69,126) PB(70,127) PB(71,128)
    PB(72,129) PB(73,130) PB(74,131) PU32(75,132) PU32(76,136) PU32(77,140)
    PU32(78,144) PU32(79,148) PU32(80,152) PU32(81,156) PU32(82,160) PB(83,164)
    PU32(84,168) PU32(85,172) PU32(86,176) PU32(87,180) PU32(88,184) PU32(89,188)
    PU32(90,192) PU32(91,196) PU32(92,200) PU32(93,204) PU32(94,208)
    return c;
}
uint32_t agx3_pack_lldcol(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PS(14,uint16_t,11,32) PS(15,uint16_t,11,34) PU32(16,36) PU32(17,40)
    PB(18,44) PB(19,45) PB(20,46) PB(21,47) PB(22,48) PB(23,49)
    PB(24,50) PB(25,51) PM(26,uint8_t,0xf,52) PM(27,uint8_t,0xf,53) PM(28,uint8_t,0x1,56) PU16(29,56)
    PM(30,uint16_t,0x1ff,56) PM(31,uint16_t,0x1ff,56) PM(32,uint32_t,0x1ffff,56) PM(33,uint16_t,0x1fff,56) PM(34,uint8_t,0x7f,56) PU32(35,56)
    PM(36,uint8_t,0xf,60) PU32(37,64) PU32(38,68) PB(39,72) PU32(40,76) PB(41,80)
    PM(42,uint8_t,0x1,84) PU16(43,84) PM(44,uint16_t,0x1ff,84) PM(45,uint16_t,0x1ff,84) PM(46,uint32_t,0x1ffff,84) PM(47,uint16_t,0x1fff,84)
    PM(48,uint8_t,0x7f,84) PU32(49,84) PM(50,uint8_t,0xf,88) PU32(51,92) PU32(52,96) PB(53,100)
    PU32(54,104) PB(55,108) PM(56,uint8_t,0x1,112) PU16(57,112) PM(58,uint16_t,0x1ff,112) PM(59,uint16_t,0x1ff,112)
    PM(60,uint32_t,0x1ffff,112) PM(61,uint16_t,0x1fff,112) PM(62,uint8_t,0x7f,112) PU32(63,112) PM(64,uint8_t,0xf,116) PU32(65,120)
    PU32(66,124) PB(67,128) PU32(68,132) PB(69,136) PU32(70,140) PU32(71,144)
    PU32(72,148) PU32(73,152) PU32(74,156) PU32(75,160) PU32(76,164) PU32(77,168)
    PB(78,172) PM(79,uint8_t,0x3,173) PM(80,uint8_t,0x1,176) PU16(81,176) PM(82,uint16_t,0x1ff,176) PM(83,uint16_t,0x1ff,176)
    PM(84,uint32_t,0x1ffff,176) PM(85,uint16_t,0x1fff,176) PM(86,uint8_t,0x7f,176) PU32(87,176) PM(88,uint8_t,0xf,180) PU32(89,184)
    PU32(90,188) PB(91,192) PU32(92,196) PB(93,200)
    return c;
}
uint32_t agx3_pack_f32mul(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PB(14,32) PU32(15,36) PM(16,uint8_t,0x1,40) PU16(17,40)
    PM(18,uint16_t,0x1ff,40) PM(19,uint16_t,0x1ff,40) PM(20,uint32_t,0x1ffff,40) PM(21,uint16_t,0x1fff,40) PM(22,uint8_t,0x7f,40) PU32(23,40)
    PM(24,uint8_t,0xf,44) PU32(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PM(33,uint8_t,0x1,68) PU16(34,68) PM(35,uint16_t,0x1ff,68)
    PM(36,uint16_t,0x1ff,68) PM(37,uint32_t,0x1ffff,68) PM(38,uint16_t,0x1fff,68) PM(39,uint8_t,0x7f,68) PU32(40,68) PM(41,uint8_t,0xf,72)
    PU32(42,76) PU32(43,80) PB(44,84) PU32(45,88) PB(46,92) PB(47,93)
    PB(48,94) PB(49,95) PM(50,uint8_t,0x1,96) PU16(51,96) PM(52,uint16_t,0x1ff,96) PM(53,uint16_t,0x1ff,96)
    PM(54,uint32_t,0x1ffff,96) PM(55,uint16_t,0x1fff,96) PM(56,uint8_t,0x7f,96) PU32(57,96) PM(58,uint8_t,0xf,100) PU32(59,104)
    PU32(60,108) PB(61,112) PU32(62,116) PB(63,120) PM(64,uint8_t,0x1,124) PU16(65,124)
    PM(66,uint16_t,0x1ff,124) PM(67,uint16_t,0x1ff,124) PM(68,uint32_t,0x1ffff,124) PM(69,uint16_t,0x1fff,124) PM(70,uint8_t,0x7f,124) PU32(71,124)
    PM(72,uint8_t,0xf,128) PU32(73,132) PU32(74,136) PB(75,140) PU32(76,144) PB(77,148)
    PU32(78,152) PU32(79,156) PB(80,160) PB(81,161) PB(82,162) PB(83,163)
    PB(84,164) PB(85,165) PB(86,166) PB(87,167) PU32(88,168) PB(89,172)
    PU32(90,176) PU32(91,180) PU32(92,184) PU32(93,188) PU32(94,192) PU32(95,196)
    PU32(96,200) PU32(97,204) PB(98,208) PU32(99,212)
    return c;
}
uint32_t agx3_pack_fgemm_dd(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PU32(33,68) PM(34,uint8_t,0x7,72) PU32(35,76)
    PU32(36,80) PU32(37,84) PB(38,88) PM(39,uint8_t,0x1,92) PU16(40,92) PM(41,uint16_t,0x1ff,92)
    PM(42,uint16_t,0x1ff,92) PM(43,uint32_t,0x1ffff,92) PM(44,uint16_t,0x1fff,92) PM(45,uint8_t,0x7f,92) PU32(46,92) PM(47,uint8_t,0xf,96)
    PU32(48,100) PU32(49,104) PB(50,108) PU32(51,112) PB(52,116) PU32(53,120)
    PB(54,124) PB(55,125) PB(56,126) PB(57,127) PU32(58,128) PM(59,uint8_t,0x7,132)
    PU32(60,136) PU32(61,140) PU32(62,144) PB(63,148) PM(64,uint8_t,0x1,152) PU16(65,152)
    PM(66,uint16_t,0x1ff,152) PM(67,uint16_t,0x1ff,152) PM(68,uint32_t,0x1ffff,152) PM(69,uint16_t,0x1fff,152) PM(70,uint8_t,0x7f,152) PU32(71,152)
    PM(72,uint8_t,0xf,156) PU32(73,160) PU32(74,164) PB(75,168) PU32(76,172) PB(77,176)
    PU32(78,180) PU32(79,184) PB(80,188) PB(81,189) PB(82,190) PB(83,191)
    PB(84,192) PB(85,193) PB(86,194) PB(87,195) PB(88,196) PU32(89,200)
    PU32(90,204) PU32(91,208) PU32(92,212) PU32(93,216) PU32(94,220) PU32(95,224)
    PU32(96,228) PB(97,232) PU16(98,234) PU16(99,236) PU16(100,238) PM(101,uint8_t,0x7,240)
    PB(102,241)
    return c;
}
uint32_t agx3_pack_fconv_dd(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0;
    PM(0,uint8_t,0x1,4) PU16(1,4) PM(2,uint16_t,0x1ff,4) PM(3,uint16_t,0x1ff,4) PM(4,uint32_t,0x1ffff,4) PM(5,uint16_t,0x1fff,4)
    PM(6,uint8_t,0x7f,4) PU32(7,4) PM(8,uint8_t,0xf,8) PU32(9,12) PU32(10,16) PB(11,20)
    PU32(12,24) PU32(13,28) PM(14,uint8_t,0x1,32) PU16(15,32) PM(16,uint16_t,0x1ff,32) PM(17,uint16_t,0x1ff,32)
    PM(18,uint32_t,0x1ffff,32) PM(19,uint16_t,0x1fff,32) PM(20,uint8_t,0x7f,32) PU32(21,32) PM(22,uint8_t,0xf,36) PU32(23,40)
    PU32(24,44) PB(25,48) PU32(26,52) PB(27,56) PU32(28,60) PB(29,64)
    PB(30,65) PB(31,66) PB(32,67) PU32(33,68) PM(34,uint8_t,0x7,72) PU32(35,76)
    PU32(36,80) PU32(37,84) PB(38,88) PM(39,uint8_t,0x1,92) PU16(40,92) PM(41,uint16_t,0x1ff,92)
    PM(42,uint16_t,0x1ff,92) PM(43,uint32_t,0x1ffff,92) PM(44,uint16_t,0x1fff,92) PM(45,uint8_t,0x7f,92) PU32(46,92) PM(47,uint8_t,0xf,96)
    PU32(48,100) PU32(49,104) PB(50,108) PU32(51,112) PB(52,116) PU32(53,120)
    PB(54,124) PB(55,125) PB(56,126) PB(57,127) PU32(58,128) PM(59,uint8_t,0x7,132)
    PU32(60,136) PU32(61,140) PU32(62,144) PB(63,148) PM(64,uint8_t,0x1,152) PU16(65,152)
    PM(66,uint16_t,0x1ff,152) PM(67,uint16_t,0x1ff,152) PM(68,uint32_t,0x1ffff,152) PM(69,uint16_t,0x1fff,152) PM(70,uint8_t,0x7f,152) PU32(71,152)
    PM(72,uint8_t,0xf,156) PU32(73,160) PU32(74,164) PB(75,168) PU32(76,172) PB(77,176)
    PU32(78,180) PU32(79,184) PB(80,188) PB(81,189) PB(82,190) PB(83,191)
    PB(84,192) PB(85,193) PB(86,194) PB(87,195) PB(88,196) PU32(89,200)
    PU32(90,204) PU32(91,208) PU32(92,212) PU32(93,216) PU32(94,220) PU32(95,224)
    PU32(96,228) PB(97,232) PU16(98,234) PU16(99,236) PU16(100,238) PM(101,uint8_t,0x1f,240)
    PM(102,uint8_t,0x1f,241) PM(103,uint8_t,0xf,242) PM(104,uint8_t,0xf,243) PM(105,uint8_t,0x1,244) PM(106,uint8_t,0x7,245) PB(107,246)
    PB(108,247) PB(109,248)
    return c;
}
}
