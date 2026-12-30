/* Instruction-matching C++ decompilation of mlir::OpBuilder::create<Op>
 * templates in 26B131-arm64e MetalPerformanceShadersGraph (scalar/Value/
 * OpResult/pair/range-constructor/default-arg build overloads with stack-
 * protected OperationState lifecycle and unregistered-op panic path).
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

extern char ob_op_name[] __attribute__((visibility("hidden")));
void *ob_get_ctx(void **loc);
RegOpPair ob_lookup(void *op_name, void *ctx);
__attribute__((noreturn, cold)) void ob_unreg_panic(OpState *st, UnregAux *a1, UnregAux *a2);
void ob_state_init(OpState *st, void *loc, void *name);
char *ob_create_op(void *b, OpState *st);
void ob_state_destroy(OpState *st);

/* Range/helper constructors */
void ob_mk_range1(Range16 *out, void *arg, uint32_t n);
void ob_mk_range_v(Range16 *out, void *ptr, uint32_t n);
Range16 ob_conv_range(void *arg);

/* Generic variadic-arity build sinks */
void ob_b0(void *b, OpState *st);
void ob_b1(void *b, OpState *st, uint64_t a0);
void ob_b2(void *b, OpState *st, uint64_t a0, uint64_t a1);
void ob_b3(void *b, OpState *st, uint64_t a0, uint64_t a1, uint64_t a2);
void ob_b4(void *b, OpState *st, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3);
void ob_b5(void *b, OpState *st, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4);
void ob_b6(void *b, OpState *st, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5);

/* Special range-ctor build sinks (OB_2, OB_7, OB_11, OB_12, OB_20, OB_21, OB_25) */
void ob_br_2(void *b, OpState *st, void *r0, void *r1, void *a3, uint32_t one, void *z0, void *z1);
void ob_br_11(void *b, OpState *st, void *r0, void *r1, void *a3, void *z0, void *z1);
void ob_br_12(void *b, OpState *st, void *r0, void *r1, void *r2, void *r3, void *a4, void *z0);
void ob_br_20(void *b, OpState *st, void *r0, void *r1, void *z0, void *z1);
void ob_br_25(void *b, OpState *st, void *r0, void *r1, void *a3);
void ob_br_7(void *b, OpState *st, void *p0, void *p1, void *r0, void *r1);

void *ob_d_0(void *builder, void *loc) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b0(builder, &st);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_p(void *builder, void *loc, uint64_t *a0) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b1(builder, &st, *a0);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_p_z1(void *builder, void *loc, uint64_t *a0) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b2(builder, &st, *a0, 0ULL);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_r(void *builder, void *loc, char **a0) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b1(builder, &st, (uint64_t)(*a0 - 0x10));
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_pp(void *builder, void *loc, uint64_t *a0, uint64_t *a1) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b2(builder, &st, *a0, *a1);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_pp_z1(void *builder, void *loc, uint64_t *a0, uint64_t *a1) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, *a0, *a1, 0ULL);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_pr(void *builder, void *loc, uint64_t *a0, char **a1) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b2(builder, &st, *a0, (uint64_t)(*a1 - 0x10));
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_pr_z1(void *builder, void *loc, uint64_t *a0, char **a1) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, *a0, (uint64_t)(*a1 - 0x10), 0ULL);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_rp(void *builder, void *loc, char **a0, uint64_t *a1) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b2(builder, &st, (uint64_t)(*a0 - 0x10), *a1);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_rr(void *builder, void *loc, char **a0, char **a1) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b2(builder, &st, (uint64_t)(*a0 - 0x10), (uint64_t)(*a1 - 0x10));
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_ppp(void *builder, void *loc, uint64_t *a0, uint64_t *a1, uint64_t *a2) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, *a0, *a1, *a2);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_ppr(void *builder, void *loc, uint64_t *a0, uint64_t *a1, char **a2) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, *a0, *a1, (uint64_t)(*a2 - 0x10));
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_prp(void *builder, void *loc, uint64_t *a0, char **a1, uint64_t *a2) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, *a0, (uint64_t)(*a1 - 0x10), *a2);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_prr(void *builder, void *loc, uint64_t *a0, char **a1, char **a2) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, *a0, (uint64_t)(*a1 - 0x10), (uint64_t)(*a2 - 0x10));
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_prr_z1(void *builder, void *loc, uint64_t *a0, char **a1, char **a2) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b4(builder, &st, *a0, (uint64_t)(*a1 - 0x10), (uint64_t)(*a2 - 0x10), 0ULL);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_rpp(void *builder, void *loc, char **a0, uint64_t *a1, uint64_t *a2) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, (uint64_t)(*a0 - 0x10), *a1, *a2);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_rpr(void *builder, void *loc, char **a0, uint64_t *a1, char **a2) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, (uint64_t)(*a0 - 0x10), *a1, (uint64_t)(*a2 - 0x10));
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_rrr(void *builder, void *loc, char **a0, char **a1, char **a2) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, (uint64_t)(*a0 - 0x10), (uint64_t)(*a1 - 0x10), (uint64_t)(*a2 - 0x10));
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_pppp(void *builder, void *loc, uint64_t *a0, uint64_t *a1, uint64_t *a2, uint64_t *a3) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b4(builder, &st, *a0, *a1, *a2, *a3);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_pppp_z1(void *builder, void *loc, uint64_t *a0, uint64_t *a1, uint64_t *a2, uint64_t *a3) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b5(builder, &st, *a0, *a1, *a2, *a3, 0ULL);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_rppp(void *builder, void *loc, char **a0, uint64_t *a1, uint64_t *a2, uint64_t *a3) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b4(builder, &st, (uint64_t)(*a0 - 0x10), *a1, *a2, *a3);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_rrrr(void *builder, void *loc, char **a0, char **a1, char **a2, char **a3) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b4(builder, &st, (uint64_t)(*a0 - 0x10), (uint64_t)(*a1 - 0x10), (uint64_t)(*a2 - 0x10), (uint64_t)(*a3 - 0x10));
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_ppppp(void *builder, void *loc, uint64_t *a0, uint64_t *a1, uint64_t *a2, uint64_t *a3, uint64_t *a4) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b5(builder, &st, *a0, *a1, *a2, *a3, *a4);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_ppppp_z1(void *builder, void *loc, uint64_t *a0, uint64_t *a1, uint64_t *a2, uint64_t *a3, uint64_t *a4) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b6(builder, &st, *a0, *a1, *a2, *a3, *a4, 0ULL);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_ppppr(void *builder, void *loc, uint64_t *a0, uint64_t *a1, uint64_t *a2, uint64_t *a3, char **a4) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b5(builder, &st, *a0, *a1, *a2, *a3, (uint64_t)(*a4 - 0x10));
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_q(void *builder, void *loc, uint64_t *a0) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b2(builder, &st, a0[0], a0[1]);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_q_z2(void *builder, void *loc, uint64_t *a0) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b4(builder, &st, a0[0], a0[1], 0ULL, 0ULL);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_pq(void *builder, void *loc, uint64_t *a0, uint64_t *a1) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, *a0, a1[0], a1[1]);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_pq_z1(void *builder, void *loc, uint64_t *a0, uint64_t *a1) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b4(builder, &st, *a0, a1[0], a1[1], 0ULL);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_qp(void *builder, void *loc, uint64_t *a0, uint64_t *a1) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, a0[0], a0[1], *a1);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_rq(void *builder, void *loc, char **a0, uint64_t *a1) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, (uint64_t)(*a0 - 0x10), a1[0], a1[1]);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_qq_z2(void *builder, void *loc, uint64_t *a0, uint64_t *a1) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b6(builder, &st, a0[0], a0[1], a1[0], a1[1], 0ULL, 0ULL);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_ppq(void *builder, void *loc, uint64_t *a0, uint64_t *a1, uint64_t *a2) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b4(builder, &st, *a0, *a1, a2[0], a2[1]);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_pw(void *builder, void *loc, uint64_t *a0, uint32_t *a1) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b2(builder, &st, *a0, (uint64_t)*a1);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_ppb(void *builder, void *loc, uint64_t *a0, uint64_t *a1, uint8_t *a2) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, *a0, *a1, (uint64_t)*a2);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_ppw(void *builder, void *loc, uint64_t *a0, uint64_t *a1, uint32_t *a2) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, *a0, *a1, (uint64_t)*a2);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_pppb(void *builder, void *loc, uint64_t *a0, uint64_t *a1, uint64_t *a2, uint8_t *a3) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b4(builder, &st, *a0, *a1, *a2, (uint64_t)*a3);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_ppbb(void *builder, void *loc, uint64_t *a0, uint64_t *a1, uint8_t *a2, uint8_t *a3) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b4(builder, &st, *a0, *a1, (uint64_t)*a2, (uint64_t)*a3);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_pww(void *builder, void *loc, uint64_t *a0, uint32_t *a1, uint32_t *a2) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b3(builder, &st, *a0, (uint64_t)*a1, (uint64_t)*a2);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_w(void *builder, void *loc, uint32_t *a0) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b1(builder, &st, (uint64_t)*a0);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_d_ppppw(void *builder, void *loc, uint64_t *a0, uint64_t *a1, uint64_t *a2, uint64_t *a3, uint32_t *a4) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    ob_b5(builder, &st, *a0, *a1, *a2, *a3, (uint64_t)*a4);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
void *ob_sp_7(void *builder, void *loc, void *const *a2, void *a3) {
    void *local_loc = loc;
    void *ctx = ob_get_ctx(&local_loc);
    RegOpPair rop = ob_lookup(ob_op_name, ctx);
    OpState st;
    if (__builtin_expect(!rop.ok, 0)) { UnregAux e1, e2; ob_unreg_panic(&st, &e1, &e2); }
    ob_state_init(&st, loc, rop.name);
    void *p0 = a2[0], *p1 = a2[1];
    Range16 r = ob_conv_range(a3);
    ob_br_7(builder, &st, p0, p1, r.a, r.b);
    char *op = ob_create_op(builder, &st);
    void *ret = (*(void *const *)(*(char *const *)(op + 0x30) + 0x10) == ob_op_name) ? op : nullptr;
    ob_state_destroy(&st);
    return ret;
}
}
