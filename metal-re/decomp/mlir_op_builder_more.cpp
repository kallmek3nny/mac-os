/* Instruction-matching C++ decompilation of additional mlir::OpBuilder::create<Op>
 * overloads (Pair16/TypeRange/ValueRange/multi-arg) in 26B131-arm64e
 * MetalPerformanceShadersGraph.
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

extern char obm_op_name[] __attribute__((visibility("hidden")));
void *obm_get_ctx(void **loc);
RegOpPair obm_lookup(void *op_name, void *ctx);
__attribute__((noreturn, cold)) void obm_unreg_panic(OpState *st, UnregAux *a1, UnregAux *a2);
void obm_state_init(OpState *st, void *loc, void *name);
char *obm_create_op(void *b, OpState *st);
void obm_state_destroy(OpState *st);
void obm_mk_r1(Range16 *out, void *arg, uint32_t n);
void obm_mk_rv(Range16 *out, void *ptr, uint32_t n);

void obm_b_3(void *b, OpState *st, void *a0, void *a1, void *a2);
void obm_b_4(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3);
void obm_b_5(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3, void *a4);
void obm_b_6(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3, void *a4, void *a5);
void obm_b_7(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6);
void obm_b_8(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7);
void obm_b_6_w(void *b, OpState *st, void *a0, void *a1, void *a2, void *a3, uint32_t a4, void *a5);
void obm_b_5_w(void *b, OpState *st, void *a0, void *a1, void *a2, uint32_t a3, void *a4);

#define OBM_PRO(b, loc) \
    void *local_loc = (loc); \
    void *ctx = obm_get_ctx(&local_loc); \
    RegOpPair rop = obm_lookup(obm_op_name, ctx); \
    Slot40 s40; \
    OpState st; \
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e2; obm_unreg_panic(&st, &s40.e1, &e2); } \
    obm_state_init(&st, (loc), rop.name)

#define OBM_EPI(b) \
    char *op = obm_create_op((b), &st); \
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == obm_op_name) ? op : nullptr; \
    obm_state_destroy(&st); \
    return ret

/* 1. 7_obOrOp_66 (x55 = 3,630i!): mk_r1(a2, 1) + Pair16 *a3 + 2 nulls */
void *obm_r1_pair_z2(void *b, void *loc, void *a2, const Pair16 *a3) {
    OBM_PRO(b, loc);
    obm_mk_r1(&s40.r, a2, 1U);
    void *p0 = a3->a, *p1 = a3->b;
    obm_b_6(b, &st, s40.r.a, s40.r.b, p0, p1, nullptr, nullptr);
    OBM_EPI(b);
}
void *obm_r1_pair_z0(void *b, void *loc, void *a2, const Pair16 *a3) {
    OBM_PRO(b, loc);
    obm_mk_r1(&s40.r, a2, 1U);
    void *p0 = a3->a, *p1 = a3->b;
    obm_b_4(b, &st, s40.r.a, s40.r.b, p0, p1);
    OBM_EPI(b);
}
void *obm_r1_pair_a4_z2(void *b, void *loc, void *a2, const Pair16 *a3, void *const *a4) {
    OBM_PRO(b, loc);
    obm_mk_r1(&s40.r, a2, 1U);
    void *p0 = a3->a, *p1 = a3->b, *v4 = *a4;
    obm_b_7(b, &st, s40.r.a, s40.r.b, p0, p1, v4, nullptr, nullptr);
    OBM_EPI(b);
}
void *obm_r1_p3_p4_z2(void *b, void *loc, void *a2, void *const *a3, void *const *a4) {
    OBM_PRO(b, loc);
    obm_mk_r1(&s40.r, a2, 1U);
    void *v3 = *a3, *v4 = *a4;
    obm_b_6(b, &st, s40.r.a, s40.r.b, v3, v4, nullptr, nullptr);
    OBM_EPI(b);
}
void *obm_r1_p3_z0(void *b, void *loc, void *a2, void *const *a3) {
    OBM_PRO(b, loc);
    obm_mk_r1(&s40.r, a2, 1U);
    void *v3 = *a3;
    obm_b_3(b, &st, s40.r.a, s40.r.b, v3);
    OBM_EPI(b);
}
void *obm_r1_pair_a4d(void *b, void *loc, void *a2, const Pair16 *a3, void *a4) {
    OBM_PRO(b, loc);
    obm_mk_r1(&s40.r, a2, 1U);
    void *p0 = a3->a, *p1 = a3->b;
    obm_b_5(b, &st, s40.r.a, s40.r.b, p0, p1, a4);
    OBM_EPI(b);
}
void *obm_r1_a3_w_z1(void *b, void *loc, void *a2, void *a3, const uint32_t *a4) {
    OBM_PRO(b, loc);
    obm_mk_r1(&s40.r, a2, 1U);
    obm_b_5_w(b, &st, s40.r.a, s40.r.b, a3, *a4, nullptr);
    OBM_EPI(b);
}
void *obm_rv_pair_z2(void *b, void *loc, const VecHdr *a2, const Pair16 *a3) {
    OBM_PRO(b, loc);
    obm_mk_rv(&s40.r, a2->ptr, a2->sz);
    void *p0 = a3->a, *p1 = a3->b;
    obm_b_6(b, &st, s40.r.a, s40.r.b, p0, p1, nullptr, nullptr);
    OBM_EPI(b);
}
void *obm_rv_pair_z0(void *b, void *loc, const VecHdr *a2, const Pair16 *a3) {
    OBM_PRO(b, loc);
    obm_mk_rv(&s40.r, a2->ptr, a2->sz);
    void *p0 = a3->a, *p1 = a3->b;
    obm_b_4(b, &st, s40.r.a, s40.r.b, p0, p1);
    OBM_EPI(b);
}
void *obm_rv_p3_p4_z2(void *b, void *loc, const VecHdr *a2, void *const *a3, void *const *a4) {
    OBM_PRO(b, loc);
    obm_mk_rv(&s40.r, a2->ptr, a2->sz);
    void *v3 = *a3, *v4 = *a4;
    obm_b_6(b, &st, s40.r.a, s40.r.b, v3, v4, nullptr, nullptr);
    OBM_EPI(b);
}
void *obm_rv_p3_p4_z0(void *b, void *loc, const VecHdr *a2, void *const *a3, void *const *a4) {
    OBM_PRO(b, loc);
    obm_mk_rv(&s40.r, a2->ptr, a2->sz);
    void *v3 = *a3, *v4 = *a4;
    obm_b_4(b, &st, s40.r.a, s40.r.b, v3, v4);
    OBM_EPI(b);
}
void *obm_rv_a3_z1(void *b, void *loc, const VecHdr *a2, void *a3) {
    OBM_PRO(b, loc);
    obm_mk_rv(&s40.r, a2->ptr, a2->sz);
    obm_b_4(b, &st, s40.r.a, s40.r.b, a3, nullptr);
    OBM_EPI(b);
}
void *obm_rv_p3_z1(void *b, void *loc, const VecHdr *a2, void *const *a3) {
    OBM_PRO(b, loc);
    obm_mk_rv(&s40.r, a2->ptr, a2->sz);
    obm_b_4(b, &st, s40.r.a, s40.r.b, *a3, nullptr);
    OBM_EPI(b);
}
void *obm_rv_a3_a4_z2(void *b, void *loc, const VecHdr *a2, void *a3, void *a4) {
    OBM_PRO(b, loc);
    obm_mk_rv(&s40.r, a2->ptr, a2->sz);
    obm_b_6(b, &st, s40.r.a, s40.r.b, a3, a4, nullptr, nullptr);
    OBM_EPI(b);
}
/* Direct multi-arg without Slot40 */
#define OBM_PRO_NO40(b, loc) \
    void *local_loc = (loc); \
    void *ctx = obm_get_ctx(&local_loc); \
    RegOpPair rop = obm_lookup(obm_op_name, ctx); \
    OpState st; \
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; obm_unreg_panic(&st, &e1, &e2); } \
    obm_state_init(&st, (loc), rop.name)

void *obm_d_pair_p_p(void *b, void *loc, const Pair16 *a2, void *const *a3, void *const *a4) {
    OBM_PRO_NO40(b, loc);
    obm_b_4(b, &st, a2->a, a2->b, *a3, *a4);
    OBM_EPI(b);
}
void *obm_d_p_pair(void *b, void *loc, void *const *a2, const Pair16 *a3) {
    OBM_PRO_NO40(b, loc);
    obm_b_3(b, &st, *a2, a3->a, a3->b);
    OBM_EPI(b);
}
void *obm_d_p_pair_p(void *b, void *loc, void *const *a2, const Pair16 *a3, void *const *a4) {
    OBM_PRO_NO40(b, loc);
    obm_b_4(b, &st, *a2, a3->a, a3->b, *a4);
    OBM_EPI(b);
}
void *obm_d_pair_pair(void *b, void *loc, const Pair16 *a2, const Pair16 *a3) {
    OBM_PRO_NO40(b, loc);
    obm_b_4(b, &st, a2->a, a2->b, a3->a, a3->b);
    OBM_EPI(b);
}
void *obm_d_p_pair_pair(void *b, void *loc, void *const *a2, const Pair16 *a3, const Pair16 *a4) {
    OBM_PRO_NO40(b, loc);
    obm_b_5(b, &st, *a2, a3->a, a3->b, a4->a, a4->b);
    OBM_EPI(b);
}
void *obm_d_p_p_pair(void *b, void *loc, void *const *a2, void *const *a3, const Pair16 *a4) {
    OBM_PRO_NO40(b, loc);
    obm_b_4(b, &st, *a2, *a3, a4->a, a4->b);
    OBM_EPI(b);
}
void *obm_d_6pair(void *b, void *loc, const Pair16 *a2, const Pair16 *a3, const Pair16 *a4) {
    OBM_PRO_NO40(b, loc);
    obm_b_6(b, &st, a2->a, a2->b, a3->a, a3->b, a4->a, a4->b);
    OBM_EPI(b);
}
}
