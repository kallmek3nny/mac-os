/* Instruction-matching C++ decompilation of mlir::OpBuilder::create<Op>
 * range-constructor and high-arity overloads in 26B131-arm64e
 * MetalPerformanceShadersGraph (Slot40 union layout for TypeRange/ValueRange
 * temporaries sharing stack storage with the cold unregistered-op path).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
struct RegOpPair { void *name; bool ok; };
struct OpState { uint64_t data[38]; };
struct UnregAux { uint64_t data[5]; };
struct Range16 { void *a; void *b; };
struct VecHdr { void *ptr; uint32_t sz; };
struct Pair16 { void *a; void *b; };
union Slot40 { UnregAux e1; Range16 r; };

extern char obr_op_name[] __attribute__((visibility("hidden")));
void *obr_get_ctx(void **loc);
RegOpPair obr_lookup(void *op_name, void *ctx);
__attribute__((noreturn, cold)) void obr_unreg_panic(OpState *st, UnregAux *a1, UnregAux *a2);
void obr_state_init(OpState *st, void *loc, void *name);
char *obr_create_op(void *b, OpState *st);
void obr_state_destroy(OpState *st);
void *obr_mk_r1(Range16 *out, void *arg, uint32_t n);
void obr_mk_rv(Range16 *out, void *ptr, uint32_t n);
void obr_mk_rp(Range16 *out, void *a, void *b);

void obr_b_x0_6(void *x0, OpState *st, void *r0, void *r1, void *a3, uint32_t k, void *z0, void *z1);
void obr_b_x0_5(void *x0, OpState *st, void *r0, void *r1, void *a3, uint32_t k, void *z0);
void obr_b_x0_4(void *x0, OpState *st, void *r0, void *r1, void *a3, uint32_t k);
void obr_b_x0_3(void *x0, OpState *st, void *r0, void *r1, void *a3);
void obr_b_x0_2(void *x0, OpState *st, void *r0, void *r1);

void obr_b_2(void *b, OpState *st, void *a0, void *a1);
void obr_b_3(void *b, OpState *st, void *a0, void *a1, void *a2);
void obr_b_4(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3);
void obr_b_5(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3, void *a4);
void obr_b_6(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3, void *a4, void *a5);
void obr_b_7(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6);
void obr_b_8(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7);

#define OBR_PROLOGUE(builder, loc) \
    void *local_loc = (loc); \
    void *ctx = obr_get_ctx(&local_loc); \
    RegOpPair rop = obr_lookup(obr_op_name, ctx); \
    Slot40 s40; \
    OpState st; \
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e2; obr_unreg_panic(&st, &s40.e1, &e2); } \
    obr_state_init(&st, (loc), rop.name)

#define OBR_EPILOGUE(builder) \
    char *op = obr_create_op((builder), &st); \
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == obr_op_name) ? op : nullptr; \
    obr_state_destroy(&st); \
    return ret

/* 1. Single-arg range ctor variants (OB_2 x56 etc.) */
void *obr_r1_1z2(void *b, void *loc, void *a2, void *a3) {
    OBR_PROLOGUE(b, loc);
    void *rr = obr_mk_r1(&s40.r, a2, 1U);
    obr_b_x0_6(rr, &st, s40.r.a, s40.r.b, a3, 1U, nullptr, nullptr);
    OBR_EPILOGUE(b);
}
void *obr_r1_0z2(void *b, void *loc, void *a2) {
    OBR_PROLOGUE(b, loc);
    obr_mk_r1(&s40.r, a2, 1U);
    obr_b_4(b, &st, s40.r.a, s40.r.b, nullptr, nullptr);
    OBR_EPILOGUE(b);
}
void *obr_r1_p1z2(void *b, void *loc, void *a2, void *const *a3) {
    OBR_PROLOGUE(b, loc);
    obr_mk_r1(&s40.r, a2, 1U);
    obr_b_5(b, &st, s40.r.a, s40.r.b, *a3, nullptr, nullptr);
    OBR_EPILOGUE(b);
}
void *obr_r1_a3(void *b, void *loc, void *a2, void *a3) {
    OBR_PROLOGUE(b, loc);
    obr_mk_r1(&s40.r, a2, 1U);
    obr_b_3(b, &st, s40.r.a, s40.r.b, a3);
    OBR_EPILOGUE(b);
}

/* 2. VecHdr range ctor variants (OB_4 x17, OB_9 x12, OB_13 x9, OB_14 x8) */
void *obr_rv_0(void *b, void *loc, const VecHdr *a2) {
    OBR_PROLOGUE(b, loc);
    obr_mk_rv(&s40.r, a2->ptr, a2->sz);
    obr_b_2(b, &st, s40.r.a, s40.r.b);
    OBR_EPILOGUE(b);
}
void *obr_rv_0z2(void *b, void *loc, const VecHdr *a2) {
    OBR_PROLOGUE(b, loc);
    obr_mk_rv(&s40.r, a2->ptr, a2->sz);
    obr_b_4(b, &st, s40.r.a, s40.r.b, nullptr, nullptr);
    OBR_EPILOGUE(b);
}
void *obr_rv_a3(void *b, void *loc, const VecHdr *a2, void *a3) {
    OBR_PROLOGUE(b, loc);
    obr_mk_rv(&s40.r, a2->ptr, a2->sz);
    obr_b_3(b, &st, s40.r.a, s40.r.b, a3);
    OBR_EPILOGUE(b);
}
void *obr_rv_a3z2(void *b, void *loc, const VecHdr *a2, void *a3) {
    OBR_PROLOGUE(b, loc);
    obr_mk_rv(&s40.r, a2->ptr, a2->sz);
    obr_b_5(b, &st, s40.r.a, s40.r.b, a3, nullptr, nullptr);
    OBR_EPILOGUE(b);
}
void *obr_rv_p3(void *b, void *loc, const VecHdr *a2, void *const *a3) {
    OBR_PROLOGUE(b, loc);
    obr_mk_rv(&s40.r, a2->ptr, a2->sz);
    obr_b_3(b, &st, s40.r.a, s40.r.b, *a3);
    OBR_EPILOGUE(b);
}
void *obr_rv_p3z2(void *b, void *loc, const VecHdr *a2, void *const *a3) {
    OBR_PROLOGUE(b, loc);
    obr_mk_rv(&s40.r, a2->ptr, a2->sz);
    obr_b_5(b, &st, s40.r.a, s40.r.b, *a3, nullptr, nullptr);
    OBR_EPILOGUE(b);
}
void *obr_p_rv(void *b, void *loc, void *const *a2, const VecHdr *a3) {
    OBR_PROLOGUE(b, loc);
    void *v0 = *a2;
    obr_mk_rv(&s40.r, a3->ptr, a3->sz);
    obr_b_3(b, &st, v0, s40.r.a, s40.r.b);
    OBR_EPILOGUE(b);
}
void *obr_p_rv_z2(void *b, void *loc, void *const *a2, const VecHdr *a3) {
    OBR_PROLOGUE(b, loc);
    void *v0 = *a2;
    obr_mk_rv(&s40.r, a3->ptr, a3->sz);
    obr_b_5(b, &st, v0, s40.r.a, s40.r.b, nullptr, nullptr);
    OBR_EPILOGUE(b);
}
void *obr_p_rp(void *b, void *loc, void *const *a2, const Pair16 *a3) {
    OBR_PROLOGUE(b, loc);
    void *v0 = *a2;
    obr_mk_rp(&s40.r, a3->a, a3->b);
    obr_b_3(b, &st, v0, s40.r.a, s40.r.b);
    OBR_EPILOGUE(b);
}
void *obr_p_rp_z2(void *b, void *loc, void *const *a2, const Pair16 *a3) {
    OBR_PROLOGUE(b, loc);
    void *v0 = *a2;
    obr_mk_rp(&s40.r, a3->a, a3->b);
    obr_b_5(b, &st, v0, s40.r.a, s40.r.b, nullptr, nullptr);
    OBR_EPILOGUE(b);
}

/* 3. Two VecHdr range ctors (OB_5 x14 73i, OB_10 x10 72i) */
void *obr_rv2_0(void *b, void *loc, const VecHdr *a2, const VecHdr *a3) {
    OBR_PROLOGUE(b, loc);
    Range16 r2;
    obr_mk_rv(&s40.r, a2->ptr, a2->sz);
    obr_mk_rv(&r2, a3->ptr, a3->sz);
    obr_b_4(b, &st, s40.r.a, s40.r.b, r2.a, r2.b);
    OBR_EPILOGUE(b);
}
void *obr_rv2_z2(void *b, void *loc, const VecHdr *a2, const VecHdr *a3) {
    OBR_PROLOGUE(b, loc);
    Range16 r2;
    obr_mk_rv(&s40.r, a2->ptr, a2->sz);
    obr_mk_rv(&r2, a3->ptr, a3->sz);
    obr_b_6(b, &st, s40.r.a, s40.r.b, r2.a, r2.b, nullptr, nullptr);
    OBR_EPILOGUE(b);
}
void *obr_rv2_a4(void *b, void *loc, const VecHdr *a2, const VecHdr *a3, void *a4) {
    OBR_PROLOGUE(b, loc);
    Range16 r2;
    obr_mk_rv(&s40.r, a2->ptr, a2->sz);
    obr_mk_rv(&r2, a3->ptr, a3->sz);
    obr_b_5(b, &st, s40.r.a, s40.r.b, r2.a, r2.b, a4);
    OBR_EPILOGUE(b);
}
void *obr_rv2_a4z1(void *b, void *loc, const VecHdr *a2, const VecHdr *a3, void *a4) {
    OBR_PROLOGUE(b, loc);
    Range16 r2;
    obr_mk_rv(&s40.r, a2->ptr, a2->sz);
    obr_mk_rv(&r2, a3->ptr, a3->sz);
    obr_b_6(b, &st, s40.r.a, s40.r.b, r2.a, r2.b, a4, nullptr);
    OBR_EPILOGUE(b);
}
void *obr_rv2_p4(void *b, void *loc, const VecHdr *a2, const VecHdr *a3, void *const *a4) {
    OBR_PROLOGUE(b, loc);
    Range16 r2;
    obr_mk_rv(&s40.r, a2->ptr, a2->sz);
    obr_mk_rv(&r2, a3->ptr, a3->sz);
    obr_b_5(b, &st, s40.r.a, s40.r.b, r2.a, r2.b, *a4);
    OBR_EPILOGUE(b);
}

/* 4. 6-arg direct (OB_15 x7 72i) */
void *obr_d6(void *b, void *loc, void *const *a2, void *const *a3, void *const *a4, void *const *a5, void *const *a6, void *const *a7) {
    void *local_loc = loc;
    void *ctx = obr_get_ctx(&local_loc);
    RegOpPair rop = obr_lookup(obr_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; obr_unreg_panic(&st, &e1, &e2); }
    obr_state_init(&st, loc, rop.name);
    obr_b_6(b, &st, *a2, *a3, *a4, *a5, *a6, *a7);
    OBR_EPILOGUE(b);
}
void *obr_d5_p_w(void *b, void *loc, void *const *a2, void *const *a3, void *const *a4, void *const *a5, uint32_t *a6) {
    void *local_loc = loc;
    void *ctx = obr_get_ctx(&local_loc);
    RegOpPair rop = obr_lookup(obr_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; obr_unreg_panic(&st, &e1, &e2); }
    obr_state_init(&st, loc, rop.name);
    obr_b_5(b, &st, *a2, *a3, *a4, *a5, (void *)(uint64_t)*a6);
    OBR_EPILOGUE(b);
}
}
