/* Instruction-matching C++ decompilation of remaining mlir::OpBuilder::create<Op>
 * 1-range, 2-range, ArrayRef<NamedAttribute>, and direct multi-arg overloads in
 * 26B131-arm64e MetalPerformanceShadersGraph.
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
union Slot40 { UnregAux e; Range16 r; };

extern char obf_op_name[] __attribute__((visibility("hidden")));
void *obf_get_ctx(void **loc);
RegOpPair obf_lookup(void *op_name, void *ctx);
__attribute__((noreturn, cold)) void obf_unreg_panic(OpState *st, UnregAux *a1, UnregAux *a2);
void obf_state_init(OpState *st, void *loc, void *name);
char *obf_create_op(void *b, OpState *st);
void obf_state_destroy(OpState *st);
void *obf_mk_r1(Range16 *out, void *arg, uint32_t n);
void *obf_mk_rv(Range16 *out, void *ptr, uint32_t n);

void obf_b_arr_4(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3, void *a4, Range16 attrs);
void obf_b_arr_3(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3, Range16 attrs);
void obf_b_arr_2(void *b, OpState *st, void *a0, void *a1, void *a2, Range16 attrs);
void obf_b_4(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3);
void obf_b_5(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3, void *a4);
void obf_b_6(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3, void *a4, void *a5);
void obf_b_7(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6);
void obf_b_3_w(void *b, OpState *st, void *a0, uint32_t w, void *z0, void *z1);
void obf_b_4_w(void *b, OpState *st, void *a0, void *a1, uint32_t w);
void obf_b_5_w(void *b, OpState *st, void *a0, void *a1, void *a2, uint32_t w);

#define OBF_EPI(b) \
    char *op = obf_create_op((b), &st); \
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == obf_op_name) ? op : nullptr; \
    obf_state_destroy(&st); \
    return ret

#define OBF_PRO2(b, loc) \
    void *local_loc = (loc); \
    void *ctx = obf_get_ctx(&local_loc); \
    RegOpPair rop = obf_lookup(obf_op_name, ctx); \
    Slot40 s1, s2; OpState st; \
    if (__builtin_expect(!rop.ok, 0)) { obf_unreg_panic(&st, &s1.e, &s2.e); } \
    obf_state_init(&st, (loc), rop.name)

#define OBF_PRO1(b, loc) \
    void *local_loc = (loc); \
    void *ctx = obf_get_ctx(&local_loc); \
    RegOpPair rop = obf_lookup(obf_op_name, ctx); \
    Slot40 s1; OpState st; \
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e2; obf_unreg_panic(&st, &s1.e, &e2); } \
    obf_state_init(&st, (loc), rop.name)

#define OBF_PRO0(b, loc) \
    void *local_loc = (loc); \
    void *ctx = obf_get_ctx(&local_loc); \
    RegOpPair rop = obf_lookup(obf_op_name, ctx); \
    OpState st; \
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; obf_unreg_panic(&st, &e1, &e2); } \
    obf_state_init(&st, (loc), rop.name)

/* 1. 2-range Slot40 + Range16{0,0} attrs (ob_73i x14, ob_72i x10, etc.) */
void *obf_rv2_a4_arr(void *b, void *loc, const VecHdr *a2, const VecHdr *a3, void *a4) {
    OBF_PRO2(b, loc);
    obf_mk_rv(&s1.r, a2->ptr, a2->sz);
    obf_mk_rv(&s2.r, a3->ptr, a3->sz);
    obf_b_arr_4(b, &st, s1.r.a, s1.r.b, s2.r.a, s2.r.b, a4, {nullptr, nullptr});
    OBF_EPI(b);
}
void *obf_rv2_a4_arr_rr(void *b, void *loc, const VecHdr *a2, const VecHdr *a3, void *a4) {
    OBF_PRO2(b, loc);
    obf_mk_rv(&s1.r, a2->ptr, a2->sz);
    void *rr = obf_mk_rv(&s2.r, a3->ptr, a3->sz);
    obf_b_arr_4(rr, &st, s1.r.a, s1.r.b, s2.r.a, s2.r.b, a4, {nullptr, nullptr});
    OBF_EPI(b);
}
void *obf_rv2_p4_arr(void *b, void *loc, const VecHdr *a2, const VecHdr *a3, void *const *a4) {
    OBF_PRO2(b, loc);
    obf_mk_rv(&s1.r, a2->ptr, a2->sz);
    obf_mk_rv(&s2.r, a3->ptr, a3->sz);
    obf_b_arr_4(b, &st, s1.r.a, s1.r.b, s2.r.a, s2.r.b, *a4, {nullptr, nullptr});
    OBF_EPI(b);
}
void *obf_rv2_p4_arr_rr(void *b, void *loc, const VecHdr *a2, const VecHdr *a3, void *const *a4) {
    OBF_PRO2(b, loc);
    obf_mk_rv(&s1.r, a2->ptr, a2->sz);
    void *rr = obf_mk_rv(&s2.r, a3->ptr, a3->sz);
    obf_b_arr_4(rr, &st, s1.r.a, s1.r.b, s2.r.a, s2.r.b, *a4, {nullptr, nullptr});
    OBF_EPI(b);
}
void *obf_rv2_0_z2(void *b, void *loc, const VecHdr *a2, const VecHdr *a3) {
    OBF_PRO2(b, loc);
    obf_mk_rv(&s1.r, a2->ptr, a2->sz);
    obf_mk_rv(&s2.r, a3->ptr, a3->sz);
    obf_b_6(b, &st, s1.r.a, s1.r.b, s2.r.a, s2.r.b, nullptr, nullptr);
    OBF_EPI(b);
}
void *obf_rv2_0_z2_rr(void *b, void *loc, const VecHdr *a2, const VecHdr *a3) {
    OBF_PRO2(b, loc);
    obf_mk_rv(&s1.r, a2->ptr, a2->sz);
    void *rr = obf_mk_rv(&s2.r, a3->ptr, a3->sz);
    obf_b_6(rr, &st, s1.r.a, s1.r.b, s2.r.a, s2.r.b, nullptr, nullptr);
    OBF_EPI(b);
}
void *obf_rv2_0(void *b, void *loc, const VecHdr *a2, const VecHdr *a3) {
    OBF_PRO2(b, loc);
    obf_mk_rv(&s1.r, a2->ptr, a2->sz);
    obf_mk_rv(&s2.r, a3->ptr, a3->sz);
    obf_b_4(b, &st, s1.r.a, s1.r.b, s2.r.a, s2.r.b);
    OBF_EPI(b);
}
void *obf_rv2_0_rr(void *b, void *loc, const VecHdr *a2, const VecHdr *a3) {
    OBF_PRO2(b, loc);
    obf_mk_rv(&s1.r, a2->ptr, a2->sz);
    void *rr = obf_mk_rv(&s2.r, a3->ptr, a3->sz);
    obf_b_4(rr, &st, s1.r.a, s1.r.b, s2.r.a, s2.r.b);
    OBF_EPI(b);
}
void *obf_r1_rv_a4_arr(void *b, void *loc, void *a2, const VecHdr *a3, void *a4) {
    OBF_PRO2(b, loc);
    obf_mk_r1(&s1.r, a2, 1U);
    obf_mk_rv(&s2.r, a3->ptr, a3->sz);
    obf_b_arr_4(b, &st, s1.r.a, s1.r.b, s2.r.a, s2.r.b, a4, {nullptr, nullptr});
    OBF_EPI(b);
}
void *obf_r1_rv_z2(void *b, void *loc, void *a2, const VecHdr *a3) {
    OBF_PRO2(b, loc);
    obf_mk_r1(&s1.r, a2, 1U);
    obf_mk_rv(&s2.r, a3->ptr, a3->sz);
    obf_b_6(b, &st, s1.r.a, s1.r.b, s2.r.a, s2.r.b, nullptr, nullptr);
    OBF_EPI(b);
}
void *obf_r1_rv_z2_rr(void *b, void *loc, void *a2, const VecHdr *a3) {
    OBF_PRO2(b, loc);
    obf_mk_r1(&s1.r, a2, 1U);
    void *rr = obf_mk_rv(&s2.r, a3->ptr, a3->sz);
    obf_b_6(rr, &st, s1.r.a, s1.r.b, s2.r.a, s2.r.b, nullptr, nullptr);
    OBF_EPI(b);
}

/* 2. 1-range Slot40 with rr = obf_mk_rv (ob_65i x9, ob_61i x5, etc.) */
void *obf_rv1_a3_z2_rr(void *b, void *loc, const VecHdr *a2, void *a3) {
    OBF_PRO1(b, loc);
    void *rr = obf_mk_rv(&s1.r, a2->ptr, a2->sz);
    obf_b_5(rr, &st, s1.r.a, s1.r.b, a3, nullptr, nullptr);
    OBF_EPI(b);
}
void *obf_rv1_0_z2_rr(void *b, void *loc, const VecHdr *a2) {
    OBF_PRO1(b, loc);
    void *rr = obf_mk_rv(&s1.r, a2->ptr, a2->sz);
    obf_b_4(rr, &st, s1.r.a, s1.r.b, nullptr, nullptr);
    OBF_EPI(b);
}
void *obf_rv1_p3_z2_rr(void *b, void *loc, const VecHdr *a2, void *const *a3) {
    OBF_PRO1(b, loc);
    void *rr = obf_mk_rv(&s1.r, a2->ptr, a2->sz);
    obf_b_5(rr, &st, s1.r.a, s1.r.b, *a3, nullptr, nullptr);
    OBF_EPI(b);
}
void *obf_rv1_0_rr(void *b, void *loc, const VecHdr *a2) {
    OBF_PRO1(b, loc);
    void *rr = obf_mk_rv(&s1.r, a2->ptr, a2->sz);
    obf_b_4(rr, &st, s1.r.a, s1.r.b, nullptr, nullptr);
    OBF_EPI(b);
}
void *obf_r1_a3_z2_rr(void *b, void *loc, void *a2, void *a3) {
    OBF_PRO1(b, loc);
    void *rr = obf_mk_r1(&s1.r, a2, 1U);
    obf_b_5(rr, &st, s1.r.a, s1.r.b, a3, nullptr, nullptr);
    OBF_EPI(b);
}
void *obf_r1_0_z2_rr(void *b, void *loc, void *a2) {
    OBF_PRO1(b, loc);
    void *rr = obf_mk_r1(&s1.r, a2, 1U);
    obf_b_4(rr, &st, s1.r.a, s1.r.b, nullptr, nullptr);
    OBF_EPI(b);
}
void *obf_r1_pair_z2_rr(void *b, void *loc, void *a2, const Pair16 *a3) {
    OBF_PRO1(b, loc);
    void *rr = obf_mk_r1(&s1.r, a2, 1U);
    void *p0 = a3->a, *p1 = a3->b;
    obf_b_6(rr, &st, s1.r.a, s1.r.b, p0, p1, nullptr, nullptr);
    OBF_EPI(b);
}

/* 3. Direct OpBuilder::create without Slot40 (ob_61i x7, ob_61b x5, ob_65i x4, etc.) */
void *obf_d_a2_1_z2(void *b, void *loc, void *a2) {
    OBF_PRO0(b, loc);
    obf_b_3_w(b, &st, a2, 1U, nullptr, nullptr);
    OBF_EPI(b);
}
void *obf_d_a2_0_z2(void *b, void *loc, void *a2) {
    OBF_PRO0(b, loc);
    obf_b_3_w(b, &st, a2, 0U, nullptr, nullptr);
    OBF_EPI(b);
}
void *obf_d_p2_p3_0(void *b, void *loc, void *const *a2, void *const *a3) {
    OBF_PRO0(b, loc);
    obf_b_4_w(b, &st, *a2, *a3, 0U);
    OBF_EPI(b);
}
void *obf_d_p2_p3_1(void *b, void *loc, void *const *a2, void *const *a3) {
    OBF_PRO0(b, loc);
    obf_b_4_w(b, &st, *a2, *a3, 1U);
    OBF_EPI(b);
}
void *obf_d_p2_p3_p4_0(void *b, void *loc, void *const *a2, void *const *a3, void *const *a4) {
    OBF_PRO0(b, loc);
    obf_b_5_w(b, &st, *a2, *a3, *a4, 0U);
    OBF_EPI(b);
}
void *obf_d_p2_p3_p4_1(void *b, void *loc, void *const *a2, void *const *a3, void *const *a4) {
    OBF_PRO0(b, loc);
    obf_b_5_w(b, &st, *a2, *a3, *a4, 1U);
    OBF_EPI(b);
}
void *obf_d_p2_p3_p4_arr(void *b, void *loc, void *const *a2, void *const *a3, void *const *a4) {
    OBF_PRO0(b, loc);
    obf_b_arr_2(b, &st, *a2, *a3, *a4, {nullptr, nullptr});
    OBF_EPI(b);
}
void *obf_d_p2_p3_p4_p5_arr(void *b, void *loc, void *const *a2, void *const *a3, void *const *a4, void *const *a5) {
    OBF_PRO0(b, loc);
    obf_b_arr_3(b, &st, *a2, *a3, *a4, *a5, {nullptr, nullptr});
    OBF_EPI(b);
}
void *obf_d_p2_p3_p4_z2(void *b, void *loc, void *const *a2, void *const *a3, void *const *a4) {
    OBF_PRO0(b, loc);
    obf_b_5(b, &st, *a2, *a3, *a4, nullptr, nullptr);
    OBF_EPI(b);
}
void *obf_d_p2_p3_z2(void *b, void *loc, void *const *a2, void *const *a3) {
    OBF_PRO0(b, loc);
    obf_b_4(b, &st, *a2, *a3, nullptr, nullptr);
    OBF_EPI(b);
}
void *obf_d_p2_p3_p4_p5_z2(void *b, void *loc, void *const *a2, void *const *a3, void *const *a4, void *const *a5) {
    OBF_PRO0(b, loc);
    obf_b_6(b, &st, *a2, *a3, *a4, *a5, nullptr, nullptr);
    OBF_EPI(b);
}
void *obf_d_p2_p3_p4_p5_p6_z2(void *b, void *loc, void *const *a2, void *const *a3, void *const *a4, void *const *a5, void *const *a6) {
    OBF_PRO0(b, loc);
    obf_b_7(b, &st, *a2, *a3, *a4, *a5, *a6, nullptr, nullptr);
    OBF_EPI(b);
}
}
