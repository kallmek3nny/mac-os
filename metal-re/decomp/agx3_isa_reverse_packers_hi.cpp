/* Instruction-matching C++ decompilation of high-field-count Apple Silicon
 * AGX3/AGX4 GPU ISA reverse field packers (llvm::AGX3::unmapInstrSpecFields_*
 * for atomicdev 1,176i, fsel 1,179i, f32fma 1,111i, isel 1,109i, fself16 1,019i,
 * intersect_ray 1,004i, pack 987i, ldscs 953i, st 952i, iself16 944i, ldtg 944i,
 * fseli16 933i, pixinfo 920i, stscs 911i, sel 826i, imgwblk 823i, fgemm_sg 747i,
 * vseli32 723i) across 26B131-arm64e M6 (AGXMetalG18G) and A20 Pro (AGXMetalG19P).
 * 100% pure-raw ARM64e machine code (zero relocations, zero inline assembly).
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
static inline uint32_t agx3_hi_u(const Agx3FieldMap *m, uint64_t mk, int idx, char *base, int off) {
    bool has = (mk & (1ULL << (idx & 63))) != 0;
    if (has) *(T *)(base + off) = (T)m->f[idx];
    return has ? 1U : 0U;
}

template<typename T, uint64_t MASK>
static inline uint32_t agx3_hi_m(const Agx3FieldMap *m, uint64_t mk, int idx, char *base, int off) {
    bool has = (mk & (1ULL << (idx & 63))) != 0;
    if (has) *(T *)(base + off) = (T)(m->f[idx] & MASK);
    return has ? 1U : 0U;
}

template<typename T, int W>
static inline uint32_t agx3_hi_s(const Agx3FieldMap *m, uint64_t mk, int idx, char *base, int off) {
    bool has = (mk & (1ULL << (idx & 63))) != 0;
    if (has) {
        int16_t v = (int16_t)m->f[idx];
        *(T *)(base + off) = (T)(int32_t)((int16_t)(v << (16 - W)) >> (16 - W));
    }
    return has ? 1U : 0U;
}

static inline uint32_t agx3_hi_b(const Agx3FieldMap *m, uint64_t mk, int idx, char *base, int off) {
    bool has = (mk & (1ULL << (idx & 63))) != 0;
    if (has) *(bool *)(base + off) = (m->f[idx] != 0);
    return has ? 1U : 0U;
}

#define M(k)          mk = m->mask[(k) >> 6];
#define MV(k)         mk = *(const volatile uint64_t *)&m->mask[(k) >> 6];
#define HU8(k, o)     c += agx3_hi_u<uint8_t>(m, mk, k, out, o);
#define HU16(k, o)    c += agx3_hi_u<uint16_t>(m, mk, k, out, o);
#define HU32(k, o)    c += agx3_hi_u<uint32_t>(m, mk, k, out, o);
#define HU64(k, o)    c += agx3_hi_u<uint64_t>(m, mk, k, out, o);
#define HB(k, o)      c += agx3_hi_b(m, mk, k, out, o);
#define HM(k, T, X, o) c += agx3_hi_m<T, X##ULL>(m, mk, k, out, o);
#define HS(k, T, W, o) c += agx3_hi_s<T, W>(m, mk, k, out, o);

extern "C" {
uint32_t agx3_hi_vseli32(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HU32(13,28) M(14) HM(14,uint8_t,0x1,32) M(15) HU16(15,32)
    M(16) HM(16,uint16_t,0x1ff,32) M(17) HM(17,uint16_t,0x1ff,32) M(18) HM(18,uint32_t,0x1ffff,32) M(19) HM(19,uint16_t,0x1fff,32)
    M(20) HM(20,uint8_t,0x7f,32) M(21) HU32(21,32) M(22) HM(22,uint8_t,0xf,36) M(23) HU32(23,40)
    M(24) HU32(24,44) M(25) HB(25,48) M(26) HU32(26,52) M(27) HB(27,56)
    M(28) HB(28,57) M(29) HM(29,uint8_t,0x1,60) M(30) HU16(30,60) M(31) HM(31,uint16_t,0x1ff,60)
    M(32) HM(32,uint16_t,0x1ff,60) M(33) HM(33,uint32_t,0x1ffff,60) M(34) HM(34,uint16_t,0x1fff,60) M(35) HM(35,uint8_t,0x7f,60)
    M(36) HU32(36,60) M(37) HM(37,uint8_t,0xf,64) M(38) HU32(38,68) M(39) HU32(39,72)
    M(40) HB(40,76) M(41) HU32(41,80) M(42) HB(42,84) M(43) HM(43,uint8_t,0x1,88)
    M(44) HU16(44,88) M(45) HM(45,uint16_t,0x1ff,88) M(46) HM(46,uint16_t,0x1ff,88) M(47) HM(47,uint32_t,0x1ffff,88)
    M(48) HM(48,uint16_t,0x1fff,88) M(49) HM(49,uint8_t,0x7f,88) M(50) HU32(50,88) M(51) HM(51,uint8_t,0xf,92)
    M(52) HU32(52,96) M(53) HU32(53,100) M(54) HB(54,104) M(55) HU32(55,108)
    M(56) HB(56,112) M(57) HU32(57,116) M(58) HU32(58,120) M(59) HB(59,124)
    M(60) HB(60,125) M(61) HB(61,126) M(62) HB(62,127) M(63) HB(63,128)
    M(64) HB(64,129) M(65) HB(65,130) M(66) HB(66,131) M(67) HU32(67,132)
    M(68) HU32(68,136) M(69) HU32(69,140) M(70) HU32(70,144) M(71) HU32(71,148)
    M(72) HU32(72,152) M(73) HU32(73,156) M(74) HU32(74,160) M(75) HB(75,164)
    M(76) HM(76,uint8_t,0x1,165) MV(77) HM(77,uint8_t,0x3,166)
    return c;
}
uint32_t agx3_hi_fgemm_sg(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HU32(13,28) M(14) HM(14,uint16_t,0x1ff,32) M(15) HU32(15,36)
    M(16) HU32(16,40) M(17) HB(17,44) M(18) HB(18,45) M(19) HU32(19,48)
    M(20) HB(20,52) M(21) HU32(21,56) M(22) HU32(22,60) M(23) HU32(23,64)
    M(24) HM(24,uint8_t,0x7,68) M(25) HM(25,uint16_t,0x1ff,72) M(26) HU32(26,76) M(27) HU32(27,80)
    M(28) HB(28,84) M(29) HB(29,85) M(30) HU32(30,88) M(31) HB(31,92)
    M(32) HU32(32,96) M(33) HU32(33,100) M(34) HU32(34,104) M(35) HM(35,uint8_t,0x7,108)
    M(36) HU32(36,112) M(37) HU32(37,116) M(38) HU32(38,120) M(39) HB(39,124)
    M(40) HB(40,125) M(41) HB(41,126) M(42) HB(42,127) M(43) HB(43,128)
    M(44) HB(44,129) M(45) HB(45,130) M(46) HB(46,131) M(47) HB(47,132)
    M(48) HU32(48,136) M(49) HU32(49,140) M(50) HU32(50,144) M(51) HU32(51,148)
    M(52) HU32(52,152) M(53) HU32(53,156) M(54) HU32(54,160) M(55) HU32(55,164)
    M(56) HU32(56,168) M(57) HB(57,172) M(58) HU8(58,173) M(59) HU8(59,174)
    M(60) HU8(60,175) M(61) HU8(61,176) M(62) HU16(62,178) M(63) HU16(63,180)
    M(64) HU16(64,182) M(65) HM(65,uint16_t,0x1ff,184) M(66) HU32(66,188) M(67) HU32(67,192)
    M(68) HM(68,uint8_t,0x1,196) MV(69) HM(69,uint8_t,0x3,197) M(70) HB(70,198) M(71) HB(71,199)
    M(72) HM(72,uint16_t,0x1ff,200) M(73) HU32(73,204) M(74) HU32(74,208) M(75) HM(75,uint8_t,0x1,212)
    M(76) HM(76,uint8_t,0x3,213) M(77) HB(77,214) M(78) HB(78,215) M(79) HM(79,uint8_t,0x1,216)
    return c;
}
uint32_t agx3_hi_imgwblk(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HB(13,28) M(14) HU32(14,32) M(15) HB(15,36)
    M(16) HU32(16,40) M(17) HB(17,44) M(18) HB(18,45) M(19) HB(19,46)
    M(20) HB(20,47) M(21) HB(21,48) M(22) HB(22,49) M(23) HB(23,50)
    M(24) HB(24,51) M(25) HU32(25,52) M(26) HU32(26,56) M(27) HU32(27,60)
    M(28) HU32(28,64) M(29) HU32(29,68) M(30) HU32(30,72) M(31) HU32(31,76)
    M(32) HU32(32,80) M(33) HB(33,84) M(34) HB(34,85) M(35) HU32(35,88)
    M(36) HM(36,uint8_t,0x1,92) M(37) HU16(37,92) M(38) HM(38,uint16_t,0x1ff,92) M(39) HM(39,uint16_t,0x1ff,92)
    M(40) HM(40,uint32_t,0x1ffff,92) M(41) HM(41,uint16_t,0x1fff,92) M(42) HM(42,uint8_t,0x7f,92) M(43) HU32(43,92)
    M(44) HM(44,uint8_t,0xf,96) M(45) HU32(45,100) M(46) HU32(46,104) M(47) HB(47,108)
    M(48) HU32(48,112) M(49) HB(49,116) M(50) HM(50,uint8_t,0x1,120) M(51) HU16(51,120)
    M(52) HM(52,uint16_t,0x1ff,120) M(53) HM(53,uint16_t,0x1ff,120) M(54) HM(54,uint32_t,0x1ffff,120) M(55) HM(55,uint16_t,0x1fff,120)
    M(56) HM(56,uint8_t,0x7f,120) M(57) HU32(57,120) M(58) HM(58,uint8_t,0xf,124) M(59) HU32(59,128)
    M(60) HU32(60,132) M(61) HB(61,136) M(62) HU32(62,140) M(63) HB(63,144)
    M(64) HB(64,145) M(65) HU32(65,148) M(66) HU32(66,152) M(67) HU32(67,156)
    M(68) HU32(68,160) M(69) HU32(69,164) M(70) HU32(70,168) M(71) HU32(71,172)
    M(72) HU32(72,176) M(73) HB(73,180) M(74) HB(74,181) M(75) HM(75,uint8_t,0x1,184)
    MV(76) HU16(76,184) M(77) HM(77,uint16_t,0x1ff,184) M(78) HM(78,uint16_t,0x1ff,184) M(79) HM(79,uint32_t,0x1ffff,184)
    M(80) HM(80,uint16_t,0x1fff,184) M(81) HM(81,uint8_t,0x7f,184) MV(82) HU32(82,184) M(83) HM(83,uint8_t,0xf,188)
    MV(84) HU32(84,192) M(85) HU32(85,196) M(86) HB(86,200) M(87) HU32(87,204)
    M(88) HB(88,208)
    return c;
}
uint32_t agx3_hi_sel(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HU32(0,4) M(1) HM(1,uint8_t,0x1,8) M(2) HU16(2,8) M(3) HM(3,uint16_t,0x1ff,8)
    M(4) HM(4,uint16_t,0x1ff,8) M(5) HM(5,uint32_t,0x1ffff,8) M(6) HM(6,uint16_t,0x1fff,8) M(7) HM(7,uint8_t,0x7f,8)
    M(8) HU32(8,8) M(9) HM(9,uint8_t,0xf,12) M(10) HU32(10,16) M(11) HU32(11,20)
    M(12) HB(12,24) M(13) HU32(13,28) M(14) HU32(14,32) M(15) HM(15,uint8_t,0x1,8)
    M(16) HU16(16,8) M(17) HM(17,uint16_t,0x1ff,8) M(18) HM(18,uint16_t,0x1ff,8) M(19) HM(19,uint32_t,0x1ffff,8)
    M(20) HM(20,uint16_t,0x1fff,8) M(21) HM(21,uint8_t,0x7f,8) M(22) HU32(22,8) M(23) HM(23,uint8_t,0xf,12)
    M(24) HU32(24,16) M(25) HU32(25,20) M(26) HB(26,24) M(27) HU32(27,28)
    M(28) HU32(28,32) M(29) HB(29,36) M(30) HU32(30,40) M(31) HB(31,8)
    M(32) HM(32,uint8_t,0xf,9) M(33) HM(33,uint8_t,0x1,44) M(34) HU16(34,44) M(35) HM(35,uint16_t,0x1ff,44)
    M(36) HM(36,uint16_t,0x1ff,44) M(37) HM(37,uint32_t,0x1ffff,44) M(38) HM(38,uint16_t,0x1fff,44) M(39) HM(39,uint8_t,0x7f,44)
    M(40) HU32(40,44) M(41) HM(41,uint8_t,0xf,48) M(42) HU32(42,52) M(43) HU32(43,56)
    M(44) HB(44,60) M(45) HU32(45,64) M(46) HB(46,68) M(47) HB(47,69)
    M(48) HB(48,70) M(49) HB(49,71) M(50) HM(50,uint8_t,0x1,72) M(51) HU16(51,72)
    M(52) HM(52,uint16_t,0x1ff,72) M(53) HM(53,uint16_t,0x1ff,72) M(54) HM(54,uint32_t,0x1ffff,72) M(55) HM(55,uint16_t,0x1fff,72)
    M(56) HM(56,uint8_t,0x7f,72) M(57) HU32(57,72) M(58) HM(58,uint8_t,0xf,76) M(59) HU32(59,80)
    M(60) HU32(60,84) M(61) HB(61,88) M(62) HU32(62,92) M(63) HB(63,96)
    M(64) HB(64,97) M(65) HB(65,98) M(66) HB(66,99) M(67) HB(67,100)
    M(68) HM(68,uint8_t,0xf,101) MV(69) HU32(69,104) M(70) HB(70,108) M(71) HB(71,109)
    M(72) HB(72,110) M(73) HB(73,111) M(74) HB(74,112) M(75) HB(75,113)
    M(76) HB(76,114) M(77) HB(77,115) M(78) HU32(78,116) M(79) HU32(79,120)
    M(80) HU32(80,124) M(81) HU32(81,128) M(82) HU32(82,132) M(83) HU32(83,136)
    M(84) HU32(84,140) M(85) HU32(85,144) M(86) HB(86,148)
    return c;
}
uint32_t agx3_hi_stscs(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HB(13,28) M(14) HM(14,uint8_t,0x1,32) M(15) HU16(15,32)
    M(16) HM(16,uint16_t,0x1ff,32) M(17) HM(17,uint16_t,0x1ff,32) M(18) HM(18,uint32_t,0x1ffff,32) M(19) HM(19,uint16_t,0x1fff,32)
    M(20) HM(20,uint8_t,0x7f,32) M(21) HU32(21,32) M(22) HM(22,uint8_t,0xf,36) M(23) HU32(23,40)
    M(24) HU32(24,44) M(25) HB(25,48) M(26) HU32(26,52) M(27) HB(27,56)
    M(28) HB(28,57) M(29) HM(29,uint8_t,0x1,60) M(30) HU16(30,60) M(31) HM(31,uint16_t,0x1ff,60)
    M(32) HM(32,uint16_t,0x1ff,60) M(33) HM(33,uint32_t,0x1ffff,60) M(34) HM(34,uint16_t,0x1fff,60) M(35) HM(35,uint8_t,0x7f,60)
    M(36) HU32(36,60) M(37) HM(37,uint8_t,0xf,64) M(38) HU32(38,68) M(39) HU32(39,72)
    M(40) HB(40,76) M(41) HU32(41,80) M(42) HB(42,84) M(43) HB(43,88)
    M(44) HM(44,uint8_t,0x1,92) M(45) HU16(45,92) M(46) HM(46,uint16_t,0x1ff,92) M(47) HM(47,uint16_t,0x1ff,92)
    M(48) HM(48,uint32_t,0x1ffff,92) M(49) HM(49,uint16_t,0x1fff,92) M(50) HM(50,uint8_t,0x7f,92) M(51) HU32(51,92)
    M(52) HM(52,uint8_t,0xf,96) M(53) HU32(53,100) M(54) HU32(54,104) M(55) HB(55,108)
    M(56) HU32(56,112) M(57) HB(57,116) M(58) HU32(58,120) M(59) HU32(59,124)
    M(60) HB(60,128) M(61) HB(61,129) M(62) HB(62,130) M(63) HB(63,131)
    M(64) HB(64,132) M(65) HB(65,133) M(66) HB(66,134) M(67) HB(67,135)
    M(68) HM(68,uint8_t,0xf,136) MV(69) HM(69,uint8_t,0xf,137) M(70) HU32(70,140) M(71) HU16(71,144)
    M(72) HU32(72,148) M(73) HU32(73,152) M(74) HU32(74,156) M(75) HU32(75,160)
    M(76) HU32(76,164) M(77) HU32(77,168) M(78) HU32(78,172) M(79) HU32(79,176)
    M(80) HB(80,180) M(81) HM(81,uint8_t,0x1,181) M(82) HM(82,uint8_t,0x1,184) M(83) HU16(83,184)
    M(84) HM(84,uint16_t,0x1ff,184) M(85) HM(85,uint16_t,0x1ff,184) M(86) HM(86,uint32_t,0x1ffff,184) M(87) HM(87,uint16_t,0x1fff,184)
    M(88) HM(88,uint8_t,0x7f,184) M(89) HU32(89,184) M(90) HM(90,uint8_t,0xf,188) M(91) HU32(91,192)
    M(92) HU32(92,196) M(93) HB(93,200) M(94) HU32(94,204) M(95) HB(95,208)
    return c;
}
uint32_t agx3_hi_pixinfo(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HU32(13,28) M(14) HS(14,uint16_t,11,32) M(15) HS(15,uint16_t,11,34)
    M(16) HU32(16,36) M(17) HU32(17,40) M(18) HB(18,44) M(19) HB(19,45)
    M(20) HB(20,46) M(21) HB(21,47) M(22) HB(22,48) M(23) HB(23,49)
    M(24) HB(24,50) M(25) HB(25,51) M(26) HM(26,uint8_t,0xf,52) M(27) HM(27,uint8_t,0xf,53)
    M(28) HM(28,uint8_t,0x1,56) M(29) HU16(29,56) M(30) HM(30,uint16_t,0x1ff,56) M(31) HM(31,uint16_t,0x1ff,56)
    M(32) HM(32,uint32_t,0x1ffff,56) M(33) HM(33,uint16_t,0x1fff,56) M(34) HM(34,uint8_t,0x7f,56) M(35) HU32(35,56)
    M(36) HM(36,uint8_t,0xf,60) M(37) HU32(37,64) M(38) HU32(38,68) M(39) HB(39,72)
    M(40) HU32(40,76) M(41) HB(41,80) M(42) HM(42,uint8_t,0x1,84) M(43) HU16(43,84)
    M(44) HM(44,uint16_t,0x1ff,84) M(45) HM(45,uint16_t,0x1ff,84) M(46) HM(46,uint32_t,0x1ffff,84) M(47) HM(47,uint16_t,0x1fff,84)
    M(48) HM(48,uint8_t,0x7f,84) M(49) HU32(49,84) M(50) HM(50,uint8_t,0xf,88) M(51) HU32(51,92)
    M(52) HU32(52,96) M(53) HB(53,100) M(54) HU32(54,104) M(55) HB(55,108)
    M(56) HM(56,uint16_t,0x1ff,112) M(57) HM(57,uint8_t,0x1,116) M(58) HU16(58,116) M(59) HM(59,uint16_t,0x1ff,116)
    M(60) HM(60,uint16_t,0x1ff,116) M(61) HM(61,uint32_t,0x1ffff,116) M(62) HM(62,uint16_t,0x1fff,116) M(63) HM(63,uint8_t,0x7f,116)
    M(64) HU32(64,116) M(65) HM(65,uint8_t,0xf,120) MV(66) HU32(66,124) M(67) HU32(67,128)
    M(68) HB(68,132) M(69) HU32(69,136) M(70) HB(70,140) M(71) HU32(71,144)
    M(72) HU32(72,148) M(73) HU32(73,152) M(74) HU32(74,156) M(75) HU32(75,160)
    M(76) HU32(76,164) M(77) HU32(77,168) M(78) HU32(78,172) M(79) HB(79,176)
    M(80) HM(80,uint8_t,0x3,177) MV(81) HM(81,uint8_t,0x1,180) M(82) HU16(82,180) M(83) HM(83,uint16_t,0x1ff,180)
    M(84) HM(84,uint16_t,0x1ff,180) M(85) HM(85,uint32_t,0x1ffff,180) M(86) HM(86,uint16_t,0x1fff,180) M(87) HM(87,uint8_t,0x7f,180)
    M(88) HU32(88,180) M(89) HM(89,uint8_t,0xf,184) M(90) HU32(90,188) M(91) HU32(91,192)
    M(92) HB(92,196) M(93) HU32(93,200) M(94) HB(94,204)
    return c;
}
uint32_t agx3_hi_fseli16(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HU32(13,28) M(14) HM(14,uint8_t,0x1,32) M(15) HU16(15,32)
    M(16) HM(16,uint16_t,0x1ff,32) M(17) HM(17,uint16_t,0x1ff,32) M(18) HM(18,uint32_t,0x1ffff,32) M(19) HM(19,uint16_t,0x1fff,32)
    M(20) HM(20,uint8_t,0x7f,32) M(21) HU32(21,32) M(22) HM(22,uint8_t,0xf,36) M(23) HU32(23,40)
    M(24) HU32(24,44) M(25) HB(25,48) M(26) HU32(26,52) M(27) HB(27,56)
    M(28) HB(28,57) M(29) HB(29,58) M(30) HB(30,59) M(31) HM(31,uint8_t,0x1,60)
    M(32) HU16(32,60) M(33) HM(33,uint16_t,0x1ff,60) M(34) HM(34,uint16_t,0x1ff,60) M(35) HM(35,uint32_t,0x1ffff,60)
    M(36) HM(36,uint16_t,0x1fff,60) M(37) HM(37,uint8_t,0x7f,60) M(38) HU32(38,60) M(39) HM(39,uint8_t,0xf,64)
    M(40) HU32(40,68) M(41) HU32(41,72) M(42) HB(42,76) M(43) HU32(43,80)
    M(44) HB(44,84) M(45) HB(45,85) M(46) HB(46,86) M(47) HB(47,87)
    M(48) HM(48,uint8_t,0x1,88) M(49) HU16(49,88) M(50) HM(50,uint16_t,0x1ff,88) M(51) HM(51,uint16_t,0x1ff,88)
    M(52) HM(52,uint32_t,0x1ffff,88) M(53) HM(53,uint16_t,0x1fff,88) M(54) HM(54,uint8_t,0x7f,88) M(55) HU32(55,88)
    M(56) HM(56,uint8_t,0xf,92) M(57) HU32(57,96) M(58) HU32(58,100) M(59) HB(59,104)
    M(60) HU32(60,108) M(61) HB(61,112) M(62) HM(62,uint8_t,0x1,116) M(63) HU16(63,116)
    M(64) HM(64,uint16_t,0x1ff,116) M(65) HM(65,uint16_t,0x1ff,116) M(66) HM(66,uint32_t,0x1ffff,116) M(67) HM(67,uint16_t,0x1fff,116)
    M(68) HM(68,uint8_t,0x7f,116) MV(69) HU32(69,116) M(70) HM(70,uint8_t,0xf,120) MV(71) HU32(71,124)
    M(72) HU32(72,128) M(73) HB(73,132) M(74) HU32(74,136) M(75) HB(75,140)
    M(76) HU32(76,144) M(77) HU32(77,148) M(78) HB(78,152) M(79) HB(79,153)
    M(80) HB(80,154) M(81) HB(81,155) M(82) HB(82,156) M(83) HB(83,157)
    M(84) HB(84,158) M(85) HB(85,159) M(86) HU32(86,160) M(87) HU32(87,164)
    M(88) HU32(88,168) M(89) HU32(89,172) M(90) HU32(90,176) M(91) HU32(91,180)
    M(92) HU32(92,184) M(93) HU32(93,188) M(94) HU32(94,192) M(95) HB(95,196)
    M(96) HU32(96,200)
    return c;
}
uint32_t agx3_hi_iself16(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HU32(13,28) M(14) HB(14,32) M(15) HU32(15,36)
    M(16) HM(16,uint8_t,0x1,40) M(17) HU16(17,40) M(18) HM(18,uint16_t,0x1ff,40) M(19) HM(19,uint16_t,0x1ff,40)
    M(20) HM(20,uint32_t,0x1ffff,40) M(21) HM(21,uint16_t,0x1fff,40) M(22) HM(22,uint8_t,0x7f,40) M(23) HU32(23,40)
    M(24) HM(24,uint8_t,0xf,44) M(25) HU32(25,48) M(26) HU32(26,52) M(27) HB(27,56)
    M(28) HU32(28,60) M(29) HB(29,64) M(30) HB(30,65) M(31) HM(31,uint8_t,0x1,68)
    M(32) HU16(32,68) M(33) HM(33,uint16_t,0x1ff,68) M(34) HM(34,uint16_t,0x1ff,68) M(35) HM(35,uint32_t,0x1ffff,68)
    M(36) HM(36,uint16_t,0x1fff,68) M(37) HM(37,uint8_t,0x7f,68) M(38) HU32(38,68) M(39) HM(39,uint8_t,0xf,72)
    M(40) HU32(40,76) M(41) HU32(41,80) M(42) HB(42,84) M(43) HU32(43,88)
    M(44) HB(44,92) M(45) HB(45,93) M(46) HM(46,uint8_t,0x1,96) M(47) HU16(47,96)
    M(48) HM(48,uint16_t,0x1ff,96) M(49) HM(49,uint16_t,0x1ff,96) M(50) HM(50,uint32_t,0x1ffff,96) M(51) HM(51,uint16_t,0x1fff,96)
    M(52) HM(52,uint8_t,0x7f,96) M(53) HU32(53,96) M(54) HM(54,uint8_t,0xf,100) M(55) HU32(55,104)
    M(56) HU32(56,108) M(57) HB(57,112) M(58) HU32(58,116) M(59) HB(59,120)
    M(60) HB(60,121) M(61) HB(61,122) M(62) HB(62,123) M(63) HM(63,uint8_t,0x1,124)
    M(64) HU16(64,124) M(65) HM(65,uint16_t,0x1ff,124) M(66) HM(66,uint16_t,0x1ff,124) M(67) HM(67,uint32_t,0x1ffff,124)
    M(68) HM(68,uint16_t,0x1fff,124) M(69) HM(69,uint8_t,0x7f,124) MV(70) HU32(70,124) M(71) HM(71,uint8_t,0xf,128)
    MV(72) HU32(72,132) M(73) HU32(73,136) M(74) HB(74,140) M(75) HU32(75,144)
    M(76) HB(76,148) M(77) HB(77,149) M(78) HB(78,150) M(79) HB(79,151)
    M(80) HU32(80,152) M(81) HU32(81,156) M(82) HB(82,160) M(83) HB(83,161)
    M(84) HB(84,162) M(85) HB(85,163) M(86) HB(86,164) M(87) HB(87,165)
    M(88) HB(88,166) M(89) HB(89,167) M(90) HU32(90,168) M(91) HU32(91,172)
    M(92) HU32(92,176) M(93) HU32(93,180) M(94) HU32(94,184) M(95) HU32(95,188)
    M(96) HU32(96,192) M(97) HU32(97,196) M(98) HU32(98,200) M(99) HB(99,204)
    return c;
}
uint32_t agx3_hi_ldtg(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HU32(13,28) M(14) HM(14,uint8_t,0x1,32) M(15) HU16(15,32)
    M(16) HM(16,uint16_t,0x1ff,32) M(17) HM(17,uint16_t,0x1ff,32) M(18) HM(18,uint32_t,0x1ffff,32) M(19) HM(19,uint16_t,0x1fff,32)
    M(20) HM(20,uint8_t,0x7f,32) M(21) HU32(21,32) M(22) HM(22,uint8_t,0xf,36) M(23) HU32(23,40)
    M(24) HU32(24,44) M(25) HB(25,48) M(26) HU32(26,52) M(27) HB(27,56)
    M(28) HB(28,57) M(29) HM(29,uint8_t,0x1,60) M(30) HU16(30,60) M(31) HM(31,uint16_t,0x1ff,60)
    M(32) HM(32,uint16_t,0x1ff,60) M(33) HM(33,uint32_t,0x1ffff,60) M(34) HM(34,uint16_t,0x1fff,60) M(35) HM(35,uint8_t,0x7f,60)
    M(36) HU32(36,60) M(37) HM(37,uint8_t,0xf,64) M(38) HU32(38,68) M(39) HU32(39,72)
    M(40) HB(40,76) M(41) HU32(41,80) M(42) HB(42,84) M(43) HB(43,88)
    M(44) HM(44,uint8_t,0x1,92) M(45) HU16(45,92) M(46) HM(46,uint16_t,0x1ff,92) M(47) HM(47,uint16_t,0x1ff,92)
    M(48) HM(48,uint32_t,0x1ffff,92) M(49) HM(49,uint16_t,0x1fff,92) M(50) HM(50,uint8_t,0x7f,92) M(51) HU32(51,92)
    M(52) HM(52,uint8_t,0xf,96) M(53) HU32(53,100) M(54) HU32(54,104) M(55) HB(55,108)
    M(56) HU32(56,112) M(57) HB(57,116) M(58) HU32(58,120) M(59) HU32(59,124)
    M(60) HB(60,128) M(61) HB(61,129) M(62) HB(62,130) M(63) HB(63,131)
    M(64) HB(64,132) M(65) HB(65,133) M(66) HB(66,134) M(67) HB(67,135)
    M(68) HM(68,uint8_t,0xf,136) MV(69) HM(69,uint8_t,0xf,137) M(70) HU32(70,140) M(71) HU16(71,144)
    M(72) HU32(72,148) M(73) HU32(73,152) M(74) HU32(74,156) M(75) HU32(75,160)
    M(76) HU32(76,164) M(77) HU32(77,168) M(78) HU32(78,172) M(79) HU32(79,176)
    M(80) HB(80,180) M(81) HM(81,uint8_t,0x3,181) M(82) HM(82,uint8_t,0x1,182) M(83) HM(83,uint8_t,0x1,184)
    M(84) HU16(84,184) M(85) HM(85,uint16_t,0x1ff,184) M(86) HM(86,uint16_t,0x1ff,184) M(87) HM(87,uint32_t,0x1ffff,184)
    M(88) HM(88,uint16_t,0x1fff,184) M(89) HM(89,uint8_t,0x7f,184) M(90) HU32(90,184) M(91) HM(91,uint8_t,0xf,188)
    M(92) HU32(92,192) M(93) HU32(93,196) M(94) HB(94,200) M(95) HU32(95,204)
    M(96) HB(96,208)
    return c;
}
uint32_t agx3_hi_st(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HB(13,28) M(14) HM(14,uint8_t,0x1,32) M(15) HU16(15,32)
    M(16) HM(16,uint16_t,0x1ff,32) M(17) HM(17,uint16_t,0x1ff,32) M(18) HM(18,uint32_t,0x1ffff,32) M(19) HM(19,uint16_t,0x1fff,32)
    M(20) HM(20,uint8_t,0x7f,32) M(21) HU32(21,32) M(22) HM(22,uint8_t,0xf,36) M(23) HU32(23,40)
    M(24) HU32(24,44) M(25) HB(25,48) M(26) HU32(26,52) M(27) HB(27,56)
    M(28) HB(28,57) M(29) HM(29,uint8_t,0x1,60) M(30) HU16(30,60) M(31) HM(31,uint16_t,0x1ff,60)
    M(32) HM(32,uint16_t,0x1ff,60) M(33) HM(33,uint32_t,0x1ffff,60) M(34) HM(34,uint16_t,0x1fff,60) M(35) HM(35,uint8_t,0x7f,60)
    M(36) HU32(36,60) M(37) HM(37,uint8_t,0xf,64) M(38) HU32(38,68) M(39) HU32(39,72)
    M(40) HB(40,76) M(41) HU32(41,80) M(42) HB(42,84) M(43) HB(43,88)
    M(44) HM(44,uint8_t,0x1,92) M(45) HU16(45,92) M(46) HM(46,uint16_t,0x1ff,92) M(47) HM(47,uint16_t,0x1ff,92)
    M(48) HM(48,uint32_t,0x1ffff,92) M(49) HM(49,uint16_t,0x1fff,92) M(50) HM(50,uint8_t,0x7f,92) M(51) HU32(51,92)
    M(52) HM(52,uint8_t,0xf,96) M(53) HU32(53,100) M(54) HU32(54,104) M(55) HB(55,108)
    M(56) HU32(56,112) M(57) HB(57,116) M(58) HU32(58,120) M(59) HU32(59,124)
    M(60) HB(60,128) M(61) HB(61,129) M(62) HB(62,130) M(63) HB(63,131)
    M(64) HB(64,132) M(65) HB(65,133) M(66) HB(66,134) M(67) HB(67,135)
    M(68) HU32(68,136) M(69) HU32(69,140) M(70) HU32(70,144) M(71) HM(71,uint8_t,0xf,148)
    MV(72) HM(72,uint8_t,0xf,149) M(73) HU32(73,152) M(74) HU16(74,156) M(75) HU32(75,160)
    M(76) HU32(76,164) M(77) HU32(77,168) M(78) HU32(78,172) M(79) HU32(79,176)
    M(80) HU32(80,180) M(81) HU32(81,184) M(82) HU32(82,188) M(83) HU32(83,192)
    M(84) HB(84,196) M(85) HM(85,uint8_t,0x1,197) M(86) HU32(86,200) M(87) HM(87,uint8_t,0x1,204)
    MV(88) HU16(88,204) M(89) HM(89,uint16_t,0x1ff,204) M(90) HM(90,uint16_t,0x1ff,204) M(91) HM(91,uint32_t,0x1ffff,204)
    M(92) HM(92,uint16_t,0x1fff,204) M(93) HM(93,uint8_t,0x7f,204) MV(94) HU32(94,204) M(95) HM(95,uint8_t,0xf,208)
    MV(96) HU32(96,212) M(97) HU32(97,216) M(98) HB(98,220) M(99) HU32(99,224)
    M(100) HB(100,228)
    return c;
}
uint32_t agx3_hi_ldscs(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HU32(13,28) M(14) HM(14,uint8_t,0x1,32) M(15) HU16(15,32)
    M(16) HM(16,uint16_t,0x1ff,32) M(17) HM(17,uint16_t,0x1ff,32) M(18) HM(18,uint32_t,0x1ffff,32) M(19) HM(19,uint16_t,0x1fff,32)
    M(20) HM(20,uint8_t,0x7f,32) M(21) HU32(21,32) M(22) HM(22,uint8_t,0xf,36) M(23) HU32(23,40)
    M(24) HU32(24,44) M(25) HB(25,48) M(26) HU32(26,52) M(27) HB(27,56)
    M(28) HB(28,57) M(29) HM(29,uint8_t,0x1,60) M(30) HU16(30,60) M(31) HM(31,uint16_t,0x1ff,60)
    M(32) HM(32,uint16_t,0x1ff,60) M(33) HM(33,uint32_t,0x1ffff,60) M(34) HM(34,uint16_t,0x1fff,60) M(35) HM(35,uint8_t,0x7f,60)
    M(36) HU32(36,60) M(37) HM(37,uint8_t,0xf,64) M(38) HU32(38,68) M(39) HU32(39,72)
    M(40) HB(40,76) M(41) HU32(41,80) M(42) HB(42,84) M(43) HB(43,88)
    M(44) HM(44,uint8_t,0x1,92) M(45) HU16(45,92) M(46) HM(46,uint16_t,0x1ff,92) M(47) HM(47,uint16_t,0x1ff,92)
    M(48) HM(48,uint32_t,0x1ffff,92) M(49) HM(49,uint16_t,0x1fff,92) M(50) HM(50,uint8_t,0x7f,92) M(51) HU32(51,92)
    M(52) HM(52,uint8_t,0xf,96) M(53) HU32(53,100) M(54) HU32(54,104) M(55) HB(55,108)
    M(56) HU32(56,112) M(57) HB(57,116) M(58) HU32(58,120) M(59) HU32(59,124)
    M(60) HB(60,128) M(61) HB(61,129) M(62) HB(62,130) M(63) HB(63,131)
    M(64) HB(64,132) M(65) HB(65,133) M(66) HB(66,134) M(67) HB(67,135)
    M(68) HM(68,uint8_t,0xf,136) MV(69) HM(69,uint8_t,0xf,137) M(70) HU32(70,140) M(71) HU16(71,144)
    M(72) HU32(72,148) M(73) HU32(73,152) M(74) HU32(74,156) M(75) HU32(75,160)
    M(76) HU32(76,164) M(77) HU32(77,168) M(78) HU32(78,172) M(79) HU32(79,176)
    M(80) HB(80,180) M(81) HB(81,181) M(82) HM(82,uint8_t,0x3,182) M(83) HM(83,uint8_t,0x1,183)
    M(84) HM(84,uint8_t,0x1,184) M(85) HU16(85,184) M(86) HM(86,uint16_t,0x1ff,184) M(87) HM(87,uint16_t,0x1ff,184)
    M(88) HM(88,uint32_t,0x1ffff,184) M(89) HM(89,uint16_t,0x1fff,184) M(90) HM(90,uint8_t,0x7f,184) M(91) HU32(91,184)
    M(92) HM(92,uint8_t,0xf,188) M(93) HU32(93,192) M(94) HU32(94,196) M(95) HB(95,200)
    M(96) HU32(96,204) M(97) HB(97,208)
    return c;
}
uint32_t agx3_hi_pack(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HU32(13,28) M(14) HM(14,uint8_t,0x1,32) M(15) HU16(15,32)
    M(16) HM(16,uint16_t,0x1ff,32) M(17) HM(17,uint16_t,0x1ff,32) M(18) HM(18,uint32_t,0x1ffff,32) M(19) HM(19,uint16_t,0x1fff,32)
    M(20) HM(20,uint8_t,0x7f,32) M(21) HU32(21,32) M(22) HM(22,uint8_t,0xf,36) M(23) HU32(23,40)
    M(24) HU32(24,44) M(25) HB(25,48) M(26) HU32(26,52) M(27) HB(27,56)
    M(28) HB(28,57) M(29) HB(29,58) M(30) HB(30,59) M(31) HM(31,uint8_t,0x1,60)
    M(32) HU16(32,60) M(33) HM(33,uint16_t,0x1ff,60) M(34) HM(34,uint16_t,0x1ff,60) M(35) HM(35,uint32_t,0x1ffff,60)
    M(36) HM(36,uint16_t,0x1fff,60) M(37) HM(37,uint8_t,0x7f,60) M(38) HU32(38,60) M(39) HM(39,uint8_t,0xf,64)
    M(40) HU32(40,68) M(41) HU32(41,72) M(42) HB(42,76) M(43) HU32(43,80)
    M(44) HB(44,84) M(45) HB(45,85) M(46) HB(46,86) M(47) HB(47,87)
    M(48) HM(48,uint8_t,0x1,88) M(49) HU16(49,88) M(50) HM(50,uint16_t,0x1ff,88) M(51) HM(51,uint16_t,0x1ff,88)
    M(52) HM(52,uint32_t,0x1ffff,88) M(53) HM(53,uint16_t,0x1fff,88) M(54) HM(54,uint8_t,0x7f,88) M(55) HU32(55,88)
    M(56) HM(56,uint8_t,0xf,92) M(57) HU32(57,96) M(58) HU32(58,100) M(59) HB(59,104)
    M(60) HU32(60,108) M(61) HB(61,112) M(62) HB(62,113) M(63) HB(63,114)
    M(64) HB(64,115) M(65) HM(65,uint8_t,0x1,116) MV(66) HU16(66,116) M(67) HM(67,uint16_t,0x1ff,116)
    M(68) HM(68,uint16_t,0x1ff,116) M(69) HM(69,uint32_t,0x1ffff,116) M(70) HM(70,uint16_t,0x1fff,116) M(71) HM(71,uint8_t,0x7f,116)
    MV(72) HU32(72,116) M(73) HM(73,uint8_t,0xf,120) MV(74) HU32(74,124) M(75) HU32(75,128)
    M(76) HB(76,132) M(77) HU32(77,136) M(78) HB(78,140) M(79) HB(79,141)
    M(80) HB(80,142) M(81) HB(81,143) M(82) HU32(82,144) M(83) HU32(83,148)
    M(84) HB(84,152) M(85) HB(85,153) M(86) HB(86,154) M(87) HB(87,155)
    M(88) HB(88,156) M(89) HB(89,157) M(90) HB(90,158) M(91) HB(91,159)
    M(92) HU32(92,160) M(93) HU32(93,164) M(94) HU32(94,168) M(95) HU32(95,172)
    M(96) HU32(96,176) M(97) HU32(97,180) M(98) HU32(98,184) M(99) HU32(99,188)
    M(100) HU32(100,192) M(101) HU32(101,196) M(102) HB(102,200)
    return c;
}
uint32_t agx3_hi_intersect_ray(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HB(13,28) M(14) HU32(14,32) M(15) HM(15,uint8_t,0x1,36)
    M(16) HU16(16,36) M(17) HM(17,uint16_t,0x1ff,36) M(18) HM(18,uint16_t,0x1ff,36) M(19) HM(19,uint32_t,0x1ffff,36)
    M(20) HM(20,uint16_t,0x1fff,36) M(21) HM(21,uint8_t,0x7f,36) M(22) HU32(22,36) M(23) HM(23,uint8_t,0xf,40)
    M(24) HU32(24,44) M(25) HU32(25,48) M(26) HB(26,52) M(27) HU32(27,56)
    M(28) HB(28,60) M(29) HU32(29,64) M(30) HB(30,68) M(31) HB(31,69)
    M(32) HB(32,70) M(33) HB(33,71) M(34) HB(34,72) M(35) HB(35,73)
    M(36) HB(36,74) M(37) HB(37,75) M(38) HU32(38,76) M(39) HU32(39,80)
    M(40) HU32(40,84) M(41) HU32(41,88) M(42) HU32(42,92) M(43) HU32(43,96)
    M(44) HU32(44,100) M(45) HU32(45,104) M(46) HM(46,uint8_t,0x1,108) M(47) HU16(47,108)
    M(48) HM(48,uint16_t,0x1ff,108) M(49) HM(49,uint16_t,0x1ff,108) M(50) HM(50,uint32_t,0x1ffff,108) M(51) HM(51,uint16_t,0x1fff,108)
    M(52) HM(52,uint8_t,0x7f,108) M(53) HU32(53,108) M(54) HM(54,uint8_t,0xf,112) M(55) HU32(55,116)
    M(56) HU32(56,120) M(57) HB(57,124) M(58) HU32(58,128) M(59) HB(59,132)
    M(60) HM(60,uint8_t,0x1,136) M(61) HU16(61,136) M(62) HM(62,uint16_t,0x1ff,136) M(63) HM(63,uint16_t,0x1ff,136)
    M(64) HM(64,uint32_t,0x1ffff,136) M(65) HM(65,uint16_t,0x1fff,136) M(66) HM(66,uint8_t,0x7f,136) MV(67) HU32(67,136)
    M(68) HM(68,uint8_t,0xf,140) MV(69) HU32(69,144) M(70) HU32(70,148) M(71) HB(71,152)
    M(72) HU32(72,156) M(73) HB(73,160) M(74) HB(74,161) M(75) HM(75,uint8_t,0x1,164)
    MV(76) HU16(76,164) M(77) HM(77,uint16_t,0x1ff,164) M(78) HM(78,uint16_t,0x1ff,164) M(79) HM(79,uint32_t,0x1ffff,164)
    M(80) HM(80,uint16_t,0x1fff,164) M(81) HM(81,uint8_t,0x7f,164) MV(82) HU32(82,164) M(83) HM(83,uint8_t,0xf,168)
    MV(84) HU32(84,172) M(85) HU32(85,176) M(86) HB(86,180) M(87) HU32(87,184)
    M(88) HB(88,188) M(89) HM(89,uint8_t,0x1,192) MV(90) HU16(90,192) M(91) HM(91,uint16_t,0x1ff,192)
    M(92) HM(92,uint16_t,0x1ff,192) M(93) HM(93,uint32_t,0x1ffff,192) M(94) HM(94,uint16_t,0x1fff,192) M(95) HM(95,uint8_t,0x7f,192)
    MV(96) HU32(96,192) M(97) HM(97,uint8_t,0xf,196) MV(98) HU32(98,200) M(99) HU32(99,204)
    M(100) HB(100,208) M(101) HU32(101,212) M(102) HB(102,216) M(103) HB(103,220)
    return c;
}
uint32_t agx3_hi_fself16(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HU32(13,28) M(14) HB(14,32) M(15) HU32(15,36)
    M(16) HM(16,uint8_t,0x1,40) M(17) HU16(17,40) M(18) HM(18,uint16_t,0x1ff,40) M(19) HM(19,uint16_t,0x1ff,40)
    M(20) HM(20,uint32_t,0x1ffff,40) M(21) HM(21,uint16_t,0x1fff,40) M(22) HM(22,uint8_t,0x7f,40) M(23) HU32(23,40)
    M(24) HM(24,uint8_t,0xf,44) M(25) HU32(25,48) M(26) HU32(26,52) M(27) HB(27,56)
    M(28) HU32(28,60) M(29) HB(29,64) M(30) HB(30,65) M(31) HB(31,66)
    M(32) HB(32,67) M(33) HM(33,uint8_t,0x1,68) M(34) HU16(34,68) M(35) HM(35,uint16_t,0x1ff,68)
    M(36) HM(36,uint16_t,0x1ff,68) M(37) HM(37,uint32_t,0x1ffff,68) M(38) HM(38,uint16_t,0x1fff,68) M(39) HM(39,uint8_t,0x7f,68)
    M(40) HU32(40,68) M(41) HM(41,uint8_t,0xf,72) M(42) HU32(42,76) M(43) HU32(43,80)
    M(44) HB(44,84) M(45) HU32(45,88) M(46) HB(46,92) M(47) HB(47,93)
    M(48) HB(48,94) M(49) HB(49,95) M(50) HM(50,uint8_t,0x1,96) M(51) HU16(51,96)
    M(52) HM(52,uint16_t,0x1ff,96) M(53) HM(53,uint16_t,0x1ff,96) M(54) HM(54,uint32_t,0x1ffff,96) M(55) HM(55,uint16_t,0x1fff,96)
    M(56) HM(56,uint8_t,0x7f,96) M(57) HU32(57,96) M(58) HM(58,uint8_t,0xf,100) M(59) HU32(59,104)
    M(60) HU32(60,108) M(61) HB(61,112) M(62) HU32(62,116) M(63) HB(63,120)
    M(64) HB(64,121) M(65) HB(65,122) M(66) HB(66,123) M(67) HM(67,uint8_t,0x1,124)
    MV(68) HU16(68,124) M(69) HM(69,uint16_t,0x1ff,124) M(70) HM(70,uint16_t,0x1ff,124) M(71) HM(71,uint32_t,0x1ffff,124)
    M(72) HM(72,uint16_t,0x1fff,124) M(73) HM(73,uint8_t,0x7f,124) MV(74) HU32(74,124) M(75) HM(75,uint8_t,0xf,128)
    MV(76) HU32(76,132) M(77) HU32(77,136) M(78) HB(78,140) M(79) HU32(79,144)
    M(80) HB(80,148) M(81) HB(81,149) M(82) HB(82,150) M(83) HB(83,151)
    M(84) HU32(84,152) M(85) HU32(85,156) M(86) HB(86,160) M(87) HB(87,161)
    M(88) HB(88,162) M(89) HB(89,163) M(90) HB(90,164) M(91) HB(91,165)
    M(92) HB(92,166) M(93) HB(93,167) M(94) HU32(94,168) M(95) HU32(95,172)
    M(96) HU32(96,176) M(97) HU32(97,180) M(98) HU32(98,184) M(99) HU32(99,188)
    M(100) HU32(100,192) M(101) HU32(101,196) M(102) HU32(102,200) M(103) HB(103,204)
    M(104) HU32(104,208)
    return c;
}
uint32_t agx3_hi_isel(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HU32(0,4) M(1) HM(1,uint8_t,0x1,8) M(2) HU16(2,8) M(3) HM(3,uint16_t,0x1ff,8)
    M(4) HM(4,uint16_t,0x1ff,8) M(5) HM(5,uint32_t,0x1ffff,8) M(6) HM(6,uint16_t,0x1fff,8) M(7) HM(7,uint8_t,0x7f,8)
    M(8) HU32(8,8) M(9) HM(9,uint8_t,0xf,12) M(10) HU32(10,16) M(11) HU32(11,20)
    M(12) HB(12,24) M(13) HU32(13,28) M(14) HU32(14,32) M(15) HM(15,uint8_t,0x1,8)
    M(16) HU16(16,8) M(17) HM(17,uint16_t,0x1ff,8) M(18) HM(18,uint16_t,0x1ff,8) M(19) HM(19,uint32_t,0x1ffff,8)
    M(20) HM(20,uint16_t,0x1fff,8) M(21) HM(21,uint8_t,0x7f,8) M(22) HU32(22,8) M(23) HM(23,uint8_t,0xf,12)
    M(24) HU32(24,16) M(25) HU32(25,20) M(26) HB(26,24) M(27) HU32(27,28)
    M(28) HU32(28,32) M(29) HB(29,36) M(30) HU32(30,40) M(31) HB(31,8)
    M(32) HM(32,uint8_t,0xf,9) M(33) HM(33,uint8_t,0x1,44) M(34) HU16(34,44) M(35) HM(35,uint16_t,0x1ff,44)
    M(36) HM(36,uint16_t,0x1ff,44) M(37) HM(37,uint32_t,0x1ffff,44) M(38) HM(38,uint16_t,0x1fff,44) M(39) HM(39,uint8_t,0x7f,44)
    M(40) HU32(40,44) M(41) HM(41,uint8_t,0xf,48) M(42) HU32(42,52) M(43) HU32(43,56)
    M(44) HB(44,60) M(45) HU32(45,64) M(46) HB(46,68) M(47) HB(47,69)
    M(48) HM(48,uint8_t,0x1,72) M(49) HU16(49,72) M(50) HM(50,uint16_t,0x1ff,72) M(51) HM(51,uint16_t,0x1ff,72)
    M(52) HM(52,uint32_t,0x1ffff,72) M(53) HM(53,uint16_t,0x1fff,72) M(54) HM(54,uint8_t,0x7f,72) M(55) HU32(55,72)
    M(56) HM(56,uint8_t,0xf,76) M(57) HU32(57,80) M(58) HU32(58,84) M(59) HB(59,88)
    M(60) HU32(60,92) M(61) HB(61,96) M(62) HB(62,97) M(63) HM(63,uint8_t,0x1,100)
    M(64) HU16(64,100) M(65) HM(65,uint16_t,0x1ff,100) M(66) HM(66,uint16_t,0x1ff,100) M(67) HM(67,uint32_t,0x1ffff,100)
    M(68) HM(68,uint16_t,0x1fff,100) M(69) HM(69,uint8_t,0x7f,100) MV(70) HU32(70,100) M(71) HM(71,uint8_t,0xf,104)
    MV(72) HU32(72,108) M(73) HU32(73,112) M(74) HB(74,116) M(75) HU32(75,120)
    M(76) HB(76,124) M(77) HB(77,125) M(78) HB(78,126) M(79) HB(79,127)
    M(80) HM(80,uint8_t,0x1,128) MV(81) HU16(81,128) M(82) HM(82,uint16_t,0x1ff,128) M(83) HM(83,uint16_t,0x1ff,128)
    M(84) HM(84,uint32_t,0x1ffff,128) M(85) HM(85,uint16_t,0x1fff,128) M(86) HM(86,uint8_t,0x7f,128) MV(87) HU32(87,128)
    M(88) HM(88,uint8_t,0xf,132) MV(89) HU32(89,136) M(90) HU32(90,140) M(91) HB(91,144)
    M(92) HU32(92,148) M(93) HB(93,152) M(94) HB(94,153) M(95) HB(95,154)
    M(96) HB(96,155) M(97) HU32(97,156) M(98) HB(98,160) M(99) HB(99,161)
    M(100) HB(100,162) M(101) HB(101,163) M(102) HB(102,164) M(103) HB(103,165)
    M(104) HB(104,166) M(105) HB(105,167) M(106) HU32(106,168) M(107) HU32(107,172)
    M(108) HU32(108,176) M(109) HU32(109,180) M(110) HU32(110,184) M(111) HU32(111,188)
    M(112) HU32(112,192) M(113) HU32(113,196) M(114) HU32(114,200) M(115) HB(115,204)
    return c;
}
uint32_t agx3_hi_f32fma(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HU32(13,28) M(14) HB(14,32) M(15) HU32(15,36)
    M(16) HM(16,uint8_t,0x1,40) M(17) HU16(17,40) M(18) HM(18,uint16_t,0x1ff,40) M(19) HM(19,uint16_t,0x1ff,40)
    M(20) HM(20,uint32_t,0x1ffff,40) M(21) HM(21,uint16_t,0x1fff,40) M(22) HM(22,uint8_t,0x7f,40) M(23) HU32(23,40)
    M(24) HM(24,uint8_t,0xf,44) M(25) HU32(25,48) M(26) HU32(26,52) M(27) HB(27,56)
    M(28) HU32(28,60) M(29) HB(29,64) M(30) HB(30,65) M(31) HB(31,66)
    M(32) HB(32,67) M(33) HM(33,uint8_t,0x1,68) M(34) HU16(34,68) M(35) HM(35,uint16_t,0x1ff,68)
    M(36) HM(36,uint16_t,0x1ff,68) M(37) HM(37,uint32_t,0x1ffff,68) M(38) HM(38,uint16_t,0x1fff,68) M(39) HM(39,uint8_t,0x7f,68)
    M(40) HU32(40,68) M(41) HM(41,uint8_t,0xf,72) M(42) HU32(42,76) M(43) HU32(43,80)
    M(44) HB(44,84) M(45) HU32(45,88) M(46) HB(46,92) M(47) HB(47,93)
    M(48) HB(48,94) M(49) HB(49,95) M(50) HM(50,uint8_t,0x1,96) M(51) HU16(51,96)
    M(52) HM(52,uint16_t,0x1ff,96) M(53) HM(53,uint16_t,0x1ff,96) M(54) HM(54,uint32_t,0x1ffff,96) M(55) HM(55,uint16_t,0x1fff,96)
    M(56) HM(56,uint8_t,0x7f,96) M(57) HU32(57,96) M(58) HM(58,uint8_t,0xf,100) M(59) HU32(59,104)
    M(60) HU32(60,108) M(61) HB(61,112) M(62) HU32(62,116) M(63) HB(63,120)
    M(64) HB(64,121) M(65) HB(65,122) M(66) HB(66,123) M(67) HM(67,uint8_t,0x1,124)
    MV(68) HU16(68,124) M(69) HM(69,uint16_t,0x1ff,124) M(70) HM(70,uint16_t,0x1ff,124) M(71) HM(71,uint32_t,0x1ffff,124)
    M(72) HM(72,uint16_t,0x1fff,124) M(73) HM(73,uint8_t,0x7f,124) MV(74) HU32(74,124) M(75) HM(75,uint8_t,0xf,128)
    MV(76) HU32(76,132) M(77) HU32(77,136) M(78) HB(78,140) M(79) HU32(79,144)
    M(80) HB(80,148) M(81) HM(81,uint8_t,0x1,152) MV(82) HU16(82,152) M(83) HM(83,uint16_t,0x1ff,152)
    M(84) HM(84,uint16_t,0x1ff,152) M(85) HM(85,uint32_t,0x1ffff,152) M(86) HM(86,uint16_t,0x1fff,152) M(87) HM(87,uint8_t,0x7f,152)
    MV(88) HU32(88,152) M(89) HM(89,uint8_t,0xf,156) MV(90) HU32(90,160) M(91) HU32(91,164)
    M(92) HB(92,168) M(93) HU32(93,172) M(94) HB(94,176) M(95) HU32(95,180)
    M(96) HU32(96,184) M(97) HB(97,188) M(98) HB(98,189) M(99) HB(99,190)
    M(100) HB(100,191) M(101) HB(101,192) M(102) HB(102,193) M(103) HB(103,194)
    M(104) HB(104,195) M(105) HU32(105,196) M(106) HU32(106,200) M(107) HU32(107,204)
    M(108) HU32(108,208) M(109) HU32(109,212) M(110) HU32(110,216) M(111) HU32(111,220)
    M(112) HU32(112,224) M(113) HU32(113,228) M(114) HB(114,232) M(115) HU32(115,236)
    return c;
}
uint32_t agx3_hi_atomicdev(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HM(0,uint8_t,0x1,4) M(1) HU16(1,4) M(2) HM(2,uint16_t,0x1ff,4) M(3) HM(3,uint16_t,0x1ff,4)
    M(4) HM(4,uint32_t,0x1ffff,4) M(5) HM(5,uint16_t,0x1fff,4) M(6) HM(6,uint8_t,0x7f,4) M(7) HU32(7,4)
    M(8) HM(8,uint8_t,0xf,8) M(9) HU32(9,12) M(10) HU32(10,16) M(11) HB(11,20)
    M(12) HU32(12,24) M(13) HU32(13,28) M(14) HM(14,uint8_t,0x1,32) M(15) HU16(15,32)
    M(16) HM(16,uint16_t,0x1ff,32) M(17) HM(17,uint16_t,0x1ff,32) M(18) HM(18,uint32_t,0x1ffff,32) M(19) HM(19,uint16_t,0x1fff,32)
    M(20) HM(20,uint8_t,0x7f,32) M(21) HU32(21,32) M(22) HM(22,uint8_t,0xf,36) M(23) HU32(23,40)
    M(24) HU32(24,44) M(25) HB(25,48) M(26) HU32(26,52) M(27) HB(27,56)
    M(28) HM(28,uint8_t,0x1,60) M(29) HU16(29,60) M(30) HM(30,uint16_t,0x1ff,60) M(31) HM(31,uint16_t,0x1ff,60)
    M(32) HM(32,uint32_t,0x1ffff,60) M(33) HM(33,uint16_t,0x1fff,60) M(34) HM(34,uint8_t,0x7f,60) M(35) HU32(35,60)
    M(36) HM(36,uint8_t,0xf,64) M(37) HU32(37,68) M(38) HU32(38,72) M(39) HB(39,76)
    M(40) HU32(40,80) M(41) HB(41,84) M(42) HB(42,85) M(43) HM(43,uint8_t,0x1,88)
    M(44) HU16(44,88) M(45) HM(45,uint16_t,0x1ff,88) M(46) HM(46,uint16_t,0x1ff,88) M(47) HM(47,uint32_t,0x1ffff,88)
    M(48) HM(48,uint16_t,0x1fff,88) M(49) HM(49,uint8_t,0x7f,88) M(50) HU32(50,88) M(51) HM(51,uint8_t,0xf,92)
    M(52) HU32(52,96) M(53) HU32(53,100) M(54) HB(54,104) M(55) HU32(55,108)
    M(56) HB(56,112) M(57) HB(57,116) M(58) HM(58,uint8_t,0x1,120) M(59) HU16(59,120)
    M(60) HM(60,uint16_t,0x1ff,120) M(61) HM(61,uint16_t,0x1ff,120) M(62) HM(62,uint32_t,0x1ffff,120) M(63) HM(63,uint16_t,0x1fff,120)
    M(64) HM(64,uint8_t,0x7f,120) M(65) HU32(65,120) M(66) HM(66,uint8_t,0xf,124) M(67) HU32(67,128)
    M(68) HU32(68,132) M(69) HB(69,136) M(70) HU32(70,140) M(71) HB(71,144)
    M(72) HU32(72,148) M(73) HU32(73,152) M(74) HM(74,uint8_t,0xf,156) M(75) HM(75,uint8_t,0xf,157)
    M(76) HB(76,158) M(77) HB(77,159) M(78) HB(78,160) M(79) HB(79,161)
    M(80) HB(80,162) M(81) HB(81,163) M(82) HB(82,164) M(83) HB(83,165)
    M(84) HU32(84,168) M(85) HU32(85,172) M(86) HU32(86,176) M(87) HM(87,uint8_t,0x3,180)
    M(88) HU32(88,184) M(89) HB(89,188) M(90) HM(90,uint8_t,0xf,189) MV(91) HM(91,uint8_t,0xf,190)
    M(92) HU32(92,192) M(93) HU16(93,196) M(94) HU32(94,200) M(95) HU32(95,204)
    M(96) HU32(96,208) M(97) HU32(97,212) M(98) HU32(98,216) M(99) HU32(99,220)
    M(100) HU32(100,224) M(101) HU32(101,228) M(102) HB(102,232) M(103) HB(103,233)
    M(104) HU32(104,236) M(105) HM(105,uint8_t,0x3,240) M(106) HM(106,uint8_t,0x1,241) M(107) HM(107,uint8_t,0x1,244)
    M(108) HU16(108,244) M(109) HM(109,uint16_t,0x1ff,244) M(110) HM(110,uint16_t,0x1ff,244) M(111) HM(111,uint32_t,0x1ffff,244)
    M(112) HM(112,uint16_t,0x1fff,244) M(113) HM(113,uint8_t,0x7f,244) M(114) HU32(114,244) M(115) HM(115,uint8_t,0xf,248)
    M(116) HU32(116,252) M(117) HU32(117,256) M(118) HB(118,260) M(119) HU32(119,264)
    M(120) HB(120,268)
    return c;
}
uint32_t agx3_hi_fsel(uint32_t op, const Agx3FieldMap *m, char *out) {
    *(uint32_t *)out = op; uint32_t c = 0; uint64_t mk = 0;
    M(0) HU32(0,4) M(1) HM(1,uint8_t,0x1,8) M(2) HU16(2,8) M(3) HM(3,uint16_t,0x1ff,8)
    M(4) HM(4,uint16_t,0x1ff,8) M(5) HM(5,uint32_t,0x1ffff,8) M(6) HM(6,uint16_t,0x1fff,8) M(7) HM(7,uint8_t,0x7f,8)
    M(8) HU32(8,8) M(9) HM(9,uint8_t,0xf,12) M(10) HU32(10,16) M(11) HU32(11,20)
    M(12) HB(12,24) M(13) HU32(13,28) M(14) HU32(14,32) M(15) HM(15,uint8_t,0x1,8)
    M(16) HU16(16,8) M(17) HM(17,uint16_t,0x1ff,8) M(18) HM(18,uint16_t,0x1ff,8) M(19) HM(19,uint32_t,0x1ffff,8)
    M(20) HM(20,uint16_t,0x1fff,8) M(21) HM(21,uint8_t,0x7f,8) M(22) HU32(22,8) M(23) HM(23,uint8_t,0xf,12)
    M(24) HU32(24,16) M(25) HU32(25,20) M(26) HB(26,24) M(27) HU32(27,28)
    M(28) HU32(28,32) M(29) HB(29,36) M(30) HU32(30,40) M(31) HB(31,8)
    M(32) HM(32,uint8_t,0xf,9) M(33) HM(33,uint8_t,0x1,44) M(34) HU16(34,44) M(35) HM(35,uint16_t,0x1ff,44)
    M(36) HM(36,uint16_t,0x1ff,44) M(37) HM(37,uint32_t,0x1ffff,44) M(38) HM(38,uint16_t,0x1fff,44) M(39) HM(39,uint8_t,0x7f,44)
    M(40) HU32(40,44) M(41) HM(41,uint8_t,0xf,48) M(42) HU32(42,52) M(43) HU32(43,56)
    M(44) HB(44,60) M(45) HU32(45,64) M(46) HB(46,68) M(47) HB(47,69)
    M(48) HB(48,70) M(49) HB(49,71) M(50) HM(50,uint8_t,0x1,72) M(51) HU16(51,72)
    M(52) HM(52,uint16_t,0x1ff,72) M(53) HM(53,uint16_t,0x1ff,72) M(54) HM(54,uint32_t,0x1ffff,72) M(55) HM(55,uint16_t,0x1fff,72)
    M(56) HM(56,uint8_t,0x7f,72) M(57) HU32(57,72) M(58) HM(58,uint8_t,0xf,76) M(59) HU32(59,80)
    M(60) HU32(60,84) M(61) HB(61,88) M(62) HU32(62,92) M(63) HB(63,96)
    M(64) HB(64,97) M(65) HB(65,98) M(66) HB(66,99) M(67) HM(67,uint8_t,0x1,100)
    MV(68) HU16(68,100) M(69) HM(69,uint16_t,0x1ff,100) M(70) HM(70,uint16_t,0x1ff,100) M(71) HM(71,uint32_t,0x1ffff,100)
    M(72) HM(72,uint16_t,0x1fff,100) M(73) HM(73,uint8_t,0x7f,100) MV(74) HU32(74,100) M(75) HM(75,uint8_t,0xf,104)
    MV(76) HU32(76,108) M(77) HU32(77,112) M(78) HB(78,116) M(79) HU32(79,120)
    M(80) HB(80,124) M(81) HB(81,125) M(82) HB(82,126) M(83) HB(83,127)
    M(84) HM(84,uint8_t,0x1,128) MV(85) HU16(85,128) M(86) HM(86,uint16_t,0x1ff,128) M(87) HM(87,uint16_t,0x1ff,128)
    M(88) HM(88,uint32_t,0x1ffff,128) M(89) HM(89,uint16_t,0x1fff,128) M(90) HM(90,uint8_t,0x7f,128) MV(91) HU32(91,128)
    M(92) HM(92,uint8_t,0xf,132) MV(93) HU32(93,136) M(94) HU32(94,140) M(95) HB(95,144)
    M(96) HU32(96,148) M(97) HB(97,152) M(98) HB(98,153) M(99) HB(99,154)
    M(100) HB(100,155) M(101) HU32(101,156) M(102) HB(102,160) M(103) HB(103,161)
    M(104) HB(104,162) M(105) HB(105,163) M(106) HB(106,164) M(107) HB(107,165)
    M(108) HB(108,166) M(109) HB(109,167) M(110) HU32(110,168) M(111) HU32(111,172)
    M(112) HU32(112,176) M(113) HU32(113,180) M(114) HU32(114,184) M(115) HU32(115,188)
    M(116) HU32(116,192) M(117) HU32(117,196) M(118) HU32(118,200) M(119) HB(119,204)
    return c;
}
}
