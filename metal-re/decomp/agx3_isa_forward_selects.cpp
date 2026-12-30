/* Instruction-matching C++ decompilation of Apple Silicon AGX3/AGX4 GPU ISA
 * multi-operand forward field unpackers (llvm::AGX3::mapInstrSpecFields_* for
 * srrestore, update_bvh, selp16/selp32, iselp16/iselp32, fselp16/fselp32)
 * across 26B131-arm64e M3 (G15G_B0), M4 (G16G_B0), M5 (G17G / G17P-encoder),
 * M6 (G18G), and A20 Pro (G19P). 100% pure-raw ARM64e + NEON SIMD (zero
 * relocations, zero inline assembly).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
typedef uint64_t __attribute__((may_alias)) m64;

struct Agx3Out {
    uint64_t f[160];
    uint64_t mask[3];
    __attribute__((always_inline)) inline m64 *mp() { return (m64 *)((char *)this + 0x500); }
    __attribute__((always_inline)) inline void set_ma(int idx, uint64_t v) { mp()[idx >> 6] |= (1ULL << (idx & 63)); f[idx] = v; }
    __attribute__((always_inline)) inline void set(int idx, uint64_t v) { mask[idx >> 6] |= (1ULL << (idx & 63)); f[idx] = v; }
};

struct Agx3RegOp {
    union { uint8_t b0; uint16_t h0; uint32_t w0; } u;
    uint8_t b4;
    uint8_t pad5[3];
    uint32_t tag;
    uint32_t w0c;
    bool b10;
    uint8_t pad11[3];
};

__attribute__((always_inline))
static inline void map_op(const Agx3RegOp &op, Agx3Out *o, int base) {
    if (op.tag == 0U) o->set_ma(base + 0, op.u.b0);
    if (op.tag == 1U) o->set_ma(base + 1, op.u.h0);
    if (op.tag == 2U) o->set_ma(base + 2, op.u.h0);
    if (op.tag == 3U) o->set_ma(base + 3, op.u.h0);
    if (op.tag == 4U) o->set_ma(base + 4, op.u.w0);
    if (op.tag == 5U) o->set_ma(base + 5, op.u.h0);
    if (op.tag == 6U) o->set_ma(base + 6, op.u.b0);
    if (op.tag == 7U) o->set_ma(base + 7, op.u.w0);
    if (op.tag == 7U) o->set(base + 8, op.b4);
    o->set(base + 9, op.tag);
    o->set(base + 10, op.w0c);
    o->set(base + 11, op.b10);
}

extern "C" {

/* 1. srrestore (137i PURE RAW) */
struct Agx3SrRestore {
    uint32_t pad0;
    uint32_t pre[2];
    Agx3RegOp op;
    uint32_t w20;
    uint8_t c24; uint8_t pad25[3];
    uint32_t u0[2];
    bool b0[4]; bool b1[4];
    uint8_t c38; uint8_t pad39[3];
    uint32_t u1[8];
    uint8_t last;
};
void agx3_fwd_srrestore(const Agx3SrRestore *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    o->mp()[0] = 3ULL;
    for (int i = 0; i < 2; ++i) o->f[i] = s->pre[i];
    map_op(s->op, o, 2);
    o->set(14, s->w20); o->set(15, s->c24);
    for (int i = 0; i < 2; ++i) o->set(16 + i, s->u0[i]);
    for (int i = 0; i < 4; ++i) o->set(18 + i, s->b0[i]);
    for (int i = 0; i < 4; ++i) o->set(22 + i, s->b1[i]);
    o->set(26, s->c38);
    for (int i = 0; i < 8; ++i) o->set(27 + i, s->u1[i]);
    o->set(35, s->last);
}

/* 2. update_bvh (218i PURE RAW) */
struct Agx3UpdateBvh {
    uint32_t pad0;
    uint32_t u0[2]; bool b0[4]; bool b1[4]; uint32_t u1[8];
    Agx3RegOp op0; uint32_t w48; bool b4c; uint8_t p4d[3];
    Agx3RegOp op1; uint32_t w64; bool b68, b69; uint16_t p6a; bool b6c;
};
void agx3_fwd_update_bvh(const Agx3UpdateBvh *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    for (int i = 0; i < 2; ++i) o->f[i] = s->u0[i];
    for (int i = 0; i < 4; ++i) o->f[2 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[6 + i] = s->b1[i];
    for (int i = 0; i < 6; ++i) o->f[10 + i] = s->u1[i];
    o->mp()[0] = 0x3ffffULL;
    o->f[16] = s->u1[6]; o->f[17] = s->u1[7];
    map_op(s->op0, o, 18); o->set(30, s->w48); o->set(31, s->b4c);
    map_op(s->op1, o, 32); o->set(44, s->w64); o->set(45, s->b68); o->set(46, s->b69); o->set(47, s->b6c);
}

/* 3. selp16 / selp32 (223i PURE RAW) */
struct Agx3Selp {
    uint32_t pad0; bool b04; uint8_t c05; uint16_t p06;
    Agx3RegOp op0; uint32_t w1c; bool b20; uint8_t p21[3];
    Agx3RegOp op1; uint32_t w38; bool b3c; uint8_t p3d[3];
    bool b40; uint8_t c41; uint16_t p42;
    uint32_t u0[2]; bool b0[4]; bool b1[4]; uint32_t u1[8]; bool last;
};
void agx3_fwd_selp(const Agx3Selp *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    uint8_t a0 = s->b04, a1 = s->c05;
    o->mp()[0] = 3ULL;
    o->f[0] = a0; o->f[1] = a1;
    map_op(s->op0, o, 2); o->set(14, s->w1c); o->set(15, s->b20);
    map_op(s->op1, o, 16); o->set(28, s->w38); o->set(29, s->b3c);
    o->set(30, s->b40); o->set(31, s->c41);
    for (int i = 0; i < 2; ++i) o->set(32 + i, s->u0[i]);
    for (int i = 0; i < 4; ++i) o->set(34 + i, s->b0[i]);
    for (int i = 0; i < 4; ++i) o->set(38 + i, s->b1[i]);
    for (int i = 0; i < 8; ++i) o->set(42 + i, s->u1[i]);
    o->set(50, s->last);
}

/* 4. iselp16 / iselp32 (400i PURE RAW) */
struct Agx3Iselp {
    uint32_t pad0; bool b04; uint8_t c05; uint16_t p06;
    Agx3RegOp op0; uint32_t w1c; bool b20, b21; uint16_t p22;
    Agx3RegOp op1; uint32_t w38; bool b3c, b3d; uint16_t p3e;
    Agx3RegOp op2; uint32_t w54; bool b58; uint8_t p59[3];
    Agx3RegOp op3; uint32_t w70; bool b74; uint8_t p75[3];
    uint32_t u0[2]; bool b0[4]; bool b1[4]; uint32_t u1[8]; uint32_t wa8; bool last;
};
void agx3_fwd_iselp(const Agx3Iselp *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    uint8_t a0 = s->b04, a1 = s->c05;
    o->mp()[0] = 3ULL;
    o->f[0] = a0; o->f[1] = a1;
    map_op(s->op0, o, 2); o->set(14, s->w1c); o->set(15, s->b20); o->set(16, s->b21);
    map_op(s->op1, o, 17); o->set(29, s->w38); o->set(30, s->b3c); o->set(31, s->b3d);
    map_op(s->op2, o, 32); o->set(44, s->w54); o->set(45, s->b58);
    map_op(s->op3, o, 46); o->set(58, s->w70); o->set(59, s->b74);
    for (int i = 0; i < 2; ++i) o->set(60 + i, s->u0[i]);
    for (int i = 0; i < 4; ++i) o->set(62 + i, s->b0[i]);
    for (int i = 0; i < 4; ++i) o->set(66 + i, s->b1[i]);
    for (int i = 0; i < 8; ++i) o->set(70 + i, s->u1[i]);
    o->set(78, s->wa8); o->set(79, s->last);
}

/* 5. fselp16 / fselp32 (415i PURE RAW) */
struct Agx3Fselp {
    uint32_t pad0; bool b04; uint8_t c05; uint16_t p06;
    Agx3RegOp op0; uint32_t w1c; bool b20[4];
    Agx3RegOp op1; uint32_t w38; bool b3c[4];
    Agx3RegOp op2; uint32_t w54; bool b58; uint8_t p59[3];
    Agx3RegOp op3; uint32_t w70; bool b74; uint8_t p75[3];
    uint32_t u0[2]; bool b0[4]; bool b1[4]; uint32_t u1[8]; uint32_t wa8; bool last; uint8_t pad_ad[3]; uint32_t wb0;
};
void agx3_fwd_fselp(const Agx3Fselp *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    uint8_t a0 = s->b04, a1 = s->c05;
    o->mp()[0] = 3ULL;
    o->f[0] = a0; o->f[1] = a1;
    map_op(s->op0, o, 2); o->set(14, s->w1c); for (int i = 0; i < 4; ++i) o->set(15 + i, s->b20[i]);
    map_op(s->op1, o, 19); o->set(31, s->w38); for (int i = 0; i < 4; ++i) o->set(32 + i, s->b3c[i]);
    map_op(s->op2, o, 36); o->set(48, s->w54); o->set(49, s->b58);
    map_op(s->op3, o, 50); o->set(62, s->w70); o->set(63, s->b74);
    for (int i = 0; i < 2; ++i) o->set(64 + i, s->u0[i]);
    for (int i = 0; i < 4; ++i) o->set(66 + i, s->b0[i]);
    for (int i = 0; i < 4; ++i) o->set(70 + i, s->b1[i]);
    for (int i = 0; i < 8; ++i) o->set(74 + i, s->u1[i]);
    o->set(82, s->wa8); o->set(83, s->last); o->set(84, s->wb0);
}

/* 6. sel (516i PURE RAW) */
struct Agx3SelDst {
    uint32_t kind;
    union {
        struct { Agx3RegOp op; uint32_t w14; uint32_t w18; } k0;
        struct { Agx3RegOp op; uint32_t w14; uint32_t w18; bool b1c; uint8_t p1d[3]; uint32_t w20; } k1;
        struct { bool b0; uint8_t c1; } k2;
    } u;
};
__attribute__((always_inline))
static inline void map_sel_dst(const Agx3SelDst &d, Agx3Out *o) {
    uint32_t k = d.kind;
    o->mp()[0] = 1ULL;
    o->f[0] = k;
    if (d.kind == 0U && d.u.k0.op.tag == 0U) o->set_ma(1, d.u.k0.op.u.b0);
    if (d.kind == 0U && d.u.k0.op.tag == 1U) o->set_ma(2, d.u.k0.op.u.h0);
    if (d.kind == 0U && d.u.k0.op.tag == 2U) o->set_ma(3, d.u.k0.op.u.h0);
    if (d.kind == 0U && d.u.k0.op.tag == 3U) o->set_ma(4, d.u.k0.op.u.h0);
    if (d.kind == 0U && d.u.k0.op.tag == 4U) o->set_ma(5, d.u.k0.op.u.w0);
    if (d.kind == 0U && d.u.k0.op.tag == 5U) o->set_ma(6, d.u.k0.op.u.h0);
    if (d.kind == 0U && d.u.k0.op.tag == 6U) o->set_ma(7, d.u.k0.op.u.b0);
    if (d.kind == 0U && d.u.k0.op.tag == 7U) o->set_ma(8, d.u.k0.op.u.w0);
    uint32_t dk0 = d.kind; uint32_t t0 = d.u.k0.op.tag;
    if (dk0 == 0U && t0 == 7U) o->set_ma(9, d.u.k0.op.b4);
    if (d.kind == 0U) o->set_ma(10, t0);
    if (d.kind == 0U) o->set_ma(11, d.u.k0.op.w0c);
    if (d.kind == 0U) o->set_ma(12, d.u.k0.op.b10);
    if (d.kind == 0U) o->set_ma(13, d.u.k0.w14);
    if (d.kind == 0U) o->set_ma(14, d.u.k0.w18);

    if (d.kind == 1U && d.u.k1.op.tag == 0U) o->set_ma(15, d.u.k1.op.u.b0);
    if (d.kind == 1U && d.u.k1.op.tag == 1U) o->set_ma(16, d.u.k1.op.u.h0);
    if (d.kind == 1U && d.u.k1.op.tag == 2U) o->set_ma(17, d.u.k1.op.u.h0);
    if (d.kind == 1U && d.u.k1.op.tag == 3U) o->set_ma(18, d.u.k1.op.u.h0);
    if (d.kind == 1U && d.u.k1.op.tag == 4U) o->set_ma(19, d.u.k1.op.u.w0);
    if (d.kind == 1U && d.u.k1.op.tag == 5U) o->set_ma(20, d.u.k1.op.u.h0);
    if (d.kind == 1U && d.u.k1.op.tag == 6U) o->set_ma(21, d.u.k1.op.u.b0);
    if (d.kind == 1U && d.u.k1.op.tag == 7U) o->set_ma(22, d.u.k1.op.u.w0);
    uint32_t dk1 = d.kind; uint32_t t1 = d.u.k1.op.tag;
    if (dk1 == 1U && t1 == 7U) o->set_ma(23, d.u.k1.op.b4);
    if (d.kind == 1U) o->set_ma(24, t1);
    if (d.kind == 1U) o->set_ma(25, d.u.k1.op.w0c);
    if (d.kind == 1U) o->set_ma(26, d.u.k1.op.b10);
    if (d.kind == 1U) o->set_ma(27, d.u.k1.w14);
    if (d.kind == 1U) o->set_ma(28, d.u.k1.w18);
    if (d.kind == 1U) o->set_ma(29, d.u.k1.b1c);
    if (d.kind == 1U) o->set_ma(30, d.u.k1.w20);

    if (d.kind == 2U) o->set_ma(31, d.u.k2.b0);
    if (d.kind == 2U) o->set_ma(32, d.u.k2.c1);
}
struct Agx3Sel {
    uint32_t pad0; Agx3SelDst dst;
    Agx3RegOp op0; uint32_t w40; bool b44[4];
    Agx3RegOp op1; uint32_t w5c; bool b60[4];
    bool b64; uint8_t c65; uint16_t p66;
    uint32_t w68; bool b0[4]; bool b1[4]; uint32_t u1[8]; bool last;
};
void agx3_fwd_sel(const Agx3Sel *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    map_sel_dst(s->dst, o);
    map_op(s->op0, o, 33); o->set(45, s->w40); for (int i = 0; i < 4; ++i) o->set(46 + i, s->b44[i]);
    map_op(s->op1, o, 50); o->set(62, s->w5c); for (int i = 0; i < 4; ++i) o->set(63 + i, s->b60[i]);
    o->set(67, s->b64); o->set(68, s->c65); o->set(69, s->w68);
    o->mp()[1] = 0x3ffULL;
    for (int i = 0; i < 4; ++i) o->f[70 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[74 + i] = s->b1[i];
    o->mp()[1] = 0xffffULL;
    for (int i = 0; i < 6; ++i) o->f[78 + i] = s->u1[i];
    o->mp()[1] = 0x3fffffULL;
    o->f[84] = s->u1[6]; o->f[85] = s->u1[7];
    uint8_t last = s->last;
    o->mp()[1] = 0x7fffffULL;
    o->f[86] = last;
}
}
