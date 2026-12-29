/* Instruction-matching C++ decompilation of Apple Silicon AGX3/AGX4 GPU ISA
 * instruction-specification field unpackers (llvm::AGX3::mapInstrSpecFields_*)
 * across 26B131-arm64e M3 (G15G), M4 (G16G), M5 (G17G), M6 (G18G), A20 Pro
 * (G19P), and AGXCompilerCore — control-flow (end/update_node/deallocate_mxu,
 * cndret, nop, cndend, dbgrtn, brk, cndcf/cndef/cndlt/cndst), profiling
 * (setProfileCtl), shader-core (specTPR, specLM), and pack/unpack (unpackflt,
 * unpackint, packflt, packint). Every routine compiles to 100% pure-raw ARM64e
 * + NEON SIMD (zero relocations).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

struct Agx3Out {
    uint64_t f[160];
    uint64_t mask[3];
};

/* 1. end / update_node / deallocate_mxu (40i RAW @ -O2) */
struct Agx3End {
    uint32_t pad0;
    uint32_t u0[2];
    bool b0[4];
    bool b1[4];
    uint32_t u1[8];
    uint8_t last;
};
void agx3_map_end_40(const Agx3End *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    for (int i = 0; i < 2; ++i) o->f[i] = s->u0[i];
    for (int i = 0; i < 4; ++i) o->f[2 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[6 + i] = s->b1[i];
    for (int i = 0; i < 8; ++i) o->f[10 + i] = s->u1[i];
    uint8_t last = s->last;
    o->mask[0] = 0x7ffffULL;
    o->f[18] = last;
}

/* 2. cndret (41i RAW @ -O2) */
struct Agx3Cndret {
    uint32_t pad0;
    uint32_t u0[2];
    bool b0[4];
    bool b1[4];
    uint8_t c0, c1;
    uint16_t pad16;
    uint32_t u1[8];
    uint8_t last;
};
void agx3_map_cndret_41(const Agx3Cndret *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    for (int i = 0; i < 2; ++i) o->f[i] = s->u0[i];
    for (int i = 0; i < 4; ++i) o->f[2 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[6 + i] = s->b1[i];
    o->f[10] = s->c0; o->f[11] = s->c1;
    for (int i = 0; i < 8; ++i) o->f[12 + i] = s->u1[i];
    uint8_t last = s->last;
    o->mask[0] = 0x1fffffULL;
    o->f[20] = last;
}

/* 3. nop (41i RAW @ -O2) */
struct Agx3Nop {
    uint32_t pad0;
    uint32_t u0[2];
    bool b0[4];
    bool b1[4];
    uint32_t u1[8];
    uint8_t c0, c1;
};
void agx3_map_nop_41(const Agx3Nop *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    for (int i = 0; i < 2; ++i) o->f[i] = s->u0[i];
    for (int i = 0; i < 4; ++i) o->f[2 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[6 + i] = s->b1[i];
    for (int i = 0; i < 8; ++i) o->f[10 + i] = s->u1[i];
    o->mask[0] = 0xfffffULL;
    o->f[18] = s->c0; o->f[19] = s->c1;
}

/* 4. cndend (42i RAW @ -O2) */
struct Agx3Cndend {
    uint32_t pad0;
    uint32_t u0[2];
    bool b0[4];
    bool b1[4];
    uint16_t h0;
    uint16_t pad16;
    uint32_t u1[8];
    uint8_t last;
};
void agx3_map_cndend_42(const Agx3Cndend *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    for (int i = 0; i < 2; ++i) o->f[i] = s->u0[i];
    for (int i = 0; i < 4; ++i) o->f[2 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[6 + i] = s->b1[i];
    o->f[10] = s->h0;
    for (int i = 0; i < 8; ++i) o->f[11 + i] = s->u1[i];
    uint8_t last = s->last;
    o->mask[0] = 0xfffffULL;
    o->f[19] = last;
}

/* 5. dbgrtn (44i RAW @ -O2) */
struct Agx3Dbgrtn {
    uint32_t pad0;
    uint8_t c0;
    uint8_t pad5[3];
    uint32_t u0[2];
    bool b0[4];
    bool b1[4];
    uint32_t u1[8];
    uint8_t last;
};
void agx3_map_dbgrtn_44(const Agx3Dbgrtn *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    o->f[0] = s->c0;
    for (int i = 0; i < 2; ++i) o->f[1 + i] = s->u0[i];
    for (int i = 0; i < 4; ++i) o->f[3 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[7 + i] = s->b1[i];
    for (int i = 0; i < 8; ++i) o->f[11 + i] = s->u1[i];
    uint8_t last = s->last;
    o->mask[0] = 0xfffffULL;
    o->f[19] = last;
}

/* 6. brk (45i RAW @ -O2 -misched-prera-direction=bottomup) */
struct Agx3Brk {
    uint32_t pad0;
    uint8_t c0;
    uint8_t pad5[3];
    uint32_t u0[2];
    bool b0[4];
    bool b1[4];
    uint32_t u1[8];
    uint8_t last0, last1;
};
void agx3_map_brk_45(const Agx3Brk *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    o->f[0] = s->c0;
    for (int i = 0; i < 2; ++i) o->f[1 + i] = s->u0[i];
    for (int i = 0; i < 4; ++i) o->f[3 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[7 + i] = s->b1[i];
    for (int i = 0; i < 8; ++i) o->f[11 + i] = s->u1[i];
    o->mask[0] = 0x1fffffULL;
    o->f[19] = s->last0; o->f[20] = s->last1;
}

/* 7. setProfileCtl (45i RAW @ -O2) */
struct Agx3SetProfileCtl {
    uint32_t pad0;
    uint32_t u0[2];
    bool b0[4];
    bool b1[4];
    uint32_t u1[12];
    uint8_t last;
};
void agx3_map_setProfileCtl_45(const Agx3SetProfileCtl *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    for (int i = 0; i < 2; ++i) o->f[i] = s->u0[i];
    for (int i = 0; i < 4; ++i) o->f[2 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[6 + i] = s->b1[i];
    for (int i = 0; i < 12; ++i) o->f[10 + i] = s->u1[i];
    uint8_t last = s->last;
    o->mask[0] = 0x7fffffULL;
    o->f[22] = last;
}

/* 8. cndcf / cndef / cndlt / cndst (47i RAW @ -O2) */
struct Agx3Cndcf {
    uint32_t pad0;
    uint8_t c0, c1;
    uint16_t pad6;
    uint32_t u0[2];
    bool b0[4];
    bool b1[4];
    uint16_t h0;
    uint16_t pad1a;
    uint32_t u1[8];
    uint8_t last;
};
void agx3_map_cndcf_47(const Agx3Cndcf *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    o->f[0] = s->c0; o->f[1] = s->c1;
    for (int i = 0; i < 2; ++i) o->f[2 + i] = s->u0[i];
    for (int i = 0; i < 4; ++i) o->f[4 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[8 + i] = s->b1[i];
    o->f[12] = s->h0;
    for (int i = 0; i < 8; ++i) o->f[13 + i] = s->u1[i];
    uint8_t last = s->last;
    o->mask[0] = 0x3fffffULL;
    o->f[21] = last;
}

/* 9. specTPR (51i RAW @ -O2) */
struct Agx3SpecTPR {
    uint32_t pad0;
    uint32_t u0[2];
    bool b0[4];
    bool b1[4];
    uint8_t c0;
    uint8_t pad15[3];
    uint32_t u1[8];
    uint32_t w38;
    uint16_t h3c, h3e, h40;
    uint8_t c42, c43, c44;
};
void agx3_map_specTPR_51(const Agx3SpecTPR *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    for (int i = 0; i < 2; ++i) o->f[i] = s->u0[i];
    for (int i = 0; i < 4; ++i) o->f[2 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[6 + i] = s->b1[i];
    o->f[10] = s->c0;
    for (int i = 0; i < 8; ++i) o->f[11 + i] = s->u1[i];
    o->f[19] = s->w38; o->f[20] = s->h3c;
    o->f[21] = s->h3e; o->f[22] = s->h40;
    o->f[23] = s->c42; o->f[24] = s->c43;
    uint8_t last = s->c44;
    o->mask[0] = 0x3ffffffULL;
    o->f[25] = last;
}

/* 10. specLM (52i RAW @ -O2 -misched-prera-direction=bottomup) */
struct Agx3SpecLM {
    uint32_t pad0;
    uint32_t u0[2];
    bool b0[4];
    bool b1[4];
    uint32_t u1[8];
    uint16_t h34;
    uint16_t pad36;
    uint32_t u2[3];
    uint8_t c44, c45;
    uint16_t pad46;
    uint8_t c48, c49, c4a;
};
void agx3_map_specLM_52(const Agx3SpecLM *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    for (int i = 0; i < 2; ++i) o->f[i] = s->u0[i];
    for (int i = 0; i < 4; ++i) o->f[2 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[6 + i] = s->b1[i];
    for (int i = 0; i < 8; ++i) o->f[10 + i] = s->u1[i];
    o->f[18] = s->h34;
    for (int i = 0; i < 3; ++i) o->f[19 + i] = s->u2[i];
    o->f[22] = s->c44; o->f[23] = s->c45; o->f[24] = s->c48;
    o->mask[0] = 0x7ffffffULL;
    o->f[25] = s->c49; o->f[26] = s->c4a;
}

/* 11. unpackflt (65i RAW @ -O2) & 12. unpackint (66i RAW @ -O2) */
struct Agx3Unpack {
    uint32_t pad0;
    uint16_t h4; uint16_t pad6;
    uint32_t u0[2];
    uint8_t c10, c11; uint16_t pad12;
    uint32_t w14;
    uint16_t h18; uint16_t pad1a;
    uint32_t u1[2];
    uint8_t c24, c25; uint16_t pad26;
    uint32_t w28;
    uint8_t c2c; uint8_t pad2d[3];
    uint32_t u2[2];
    bool b0[4];
    bool b1[4];
    uint32_t u3[8];
    uint32_t w60;
    uint8_t c64; uint8_t pad65;
    uint16_t h66;
    uint8_t c68;
};
void agx3_map_unpackflt_65(const Agx3Unpack *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    o->f[0] = s->h4;
    for (int i = 0; i < 2; ++i) o->f[1 + i] = s->u0[i];
    o->f[3] = s->c10; o->f[4] = s->c11; o->f[5] = s->w14; o->f[6] = s->h18;
    for (int i = 0; i < 2; ++i) o->f[7 + i] = s->u1[i];
    o->f[9] = s->c24; o->f[10] = s->c25; o->f[11] = s->w28; o->f[12] = s->c2c;
    for (int i = 0; i < 2; ++i) o->f[13 + i] = s->u2[i];
    for (int i = 0; i < 4; ++i) o->f[15 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[19 + i] = s->b1[i];
    for (int i = 0; i < 8; ++i) o->f[23 + i] = s->u3[i];
    o->f[31] = s->w60; o->f[32] = s->c64;
    uint16_t last = s->h66;
    o->mask[0] = 0x3ffffffffULL;
    o->f[33] = last;
}
void agx3_map_unpackint_66(const Agx3Unpack *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    o->f[0] = s->h4;
    for (int i = 0; i < 2; ++i) o->f[1 + i] = s->u0[i];
    o->f[3] = s->c10; o->f[4] = s->c11; o->f[5] = s->w14; o->f[6] = s->h18;
    for (int i = 0; i < 2; ++i) o->f[7 + i] = s->u1[i];
    o->f[9] = s->c24; o->f[10] = s->c25; o->f[11] = s->w28; o->f[12] = s->c2c;
    for (int i = 0; i < 2; ++i) o->f[13 + i] = s->u2[i];
    for (int i = 0; i < 4; ++i) o->f[15 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[19 + i] = s->b1[i];
    for (int i = 0; i < 8; ++i) o->f[23 + i] = s->u3[i];
    o->f[31] = s->w60; o->f[32] = s->c64;
    o->mask[0] = 0x7ffffffffULL;
    o->f[33] = s->h66; o->f[34] = s->c68;
}

/* 13. packflt (68i RAW @ -O2) */
struct Agx3PackFlt {
    uint32_t pad0;
    uint16_t h4; uint16_t pad6;
    uint32_t u0[2];
    uint8_t c10, c11; uint16_t pad12;
    uint32_t w14; uint16_t h18; uint16_t pad1a;
    uint32_t u1[2];
    uint8_t c24, c25; uint16_t pad26;
    uint32_t w28; uint8_t c2c; uint8_t pad2d[3];
    uint32_t u2[2];
    bool b0[4]; bool b1[4];
    uint8_t c40; uint8_t pad41[3];
    uint32_t u3[10];
    uint8_t c6c; uint8_t pad6d;
    uint16_t h6e;
};
void agx3_map_packflt_68(const Agx3PackFlt *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    o->f[0] = s->h4;
    for (int i = 0; i < 2; ++i) o->f[1 + i] = s->u0[i];
    o->f[3] = s->c10; o->f[4] = s->c11; o->f[5] = s->w14; o->f[6] = s->h18;
    for (int i = 0; i < 2; ++i) o->f[7 + i] = s->u1[i];
    o->f[9] = s->c24; o->f[10] = s->c25; o->f[11] = s->w28; o->f[12] = s->c2c;
    for (int i = 0; i < 2; ++i) o->f[13 + i] = s->u2[i];
    for (int i = 0; i < 4; ++i) o->f[15 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[19 + i] = s->b1[i];
    o->f[23] = s->c40;
    for (int i = 0; i < 10; ++i) o->f[24 + i] = s->u3[i];
    o->mask[0] = 0xfffffffffULL;
    o->f[34] = s->c6c; o->f[35] = s->h6e;
}

/* 14. packint (69i RAW @ -O2) */
struct Agx3PackInt {
    uint32_t pad0;
    uint16_t h4; uint16_t pad6;
    uint32_t u0[2];
    uint8_t c10, c11; uint16_t pad12;
    uint32_t w14; uint16_t h18; uint16_t pad1a;
    uint32_t u1[2];
    uint8_t c24, c25; uint16_t pad26;
    uint32_t w28; uint8_t c2c; uint8_t pad2d[3];
    uint32_t u2[2];
    bool b0[4]; bool b1[4];
    uint32_t u3[11];
    uint8_t c6c; uint8_t pad6d;
    uint16_t h6e; uint8_t c70;
};
void agx3_map_packint_69(const Agx3PackInt *s, Agx3Out *o) {
    o->mask[1] = 0; o->mask[2] = 0;
    o->f[0] = s->h4;
    for (int i = 0; i < 2; ++i) o->f[1 + i] = s->u0[i];
    o->f[3] = s->c10; o->f[4] = s->c11; o->f[5] = s->w14; o->f[6] = s->h18;
    for (int i = 0; i < 2; ++i) o->f[7 + i] = s->u1[i];
    o->f[9] = s->c24; o->f[10] = s->c25; o->f[11] = s->w28; o->f[12] = s->c2c;
    for (int i = 0; i < 2; ++i) o->f[13 + i] = s->u2[i];
    for (int i = 0; i < 4; ++i) o->f[15 + i] = s->b0[i];
    for (int i = 0; i < 4; ++i) o->f[19 + i] = s->b1[i];
    for (int i = 0; i < 11; ++i) o->f[23 + i] = s->u3[i];
    o->f[34] = s->c6c;
    o->mask[0] = 0x1fffffffffULL;
    o->f[35] = s->h6e; o->f[36] = s->c70;
}

}
