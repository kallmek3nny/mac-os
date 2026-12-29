/* Instruction-matching C++ decompilation of 26B131-arm64e
 * MetalPerformanceShadersGraph.framework (SymbolOpInterface visibility
 * predicates x84, RegionBranchOpInterface x30, ANECompilerVerifierInterface x29,
 * CallableOpInterface x49, Z3 bv::solver x22, placement::TensorToMemref x20,
 * Z3 datalog::context x18, and mlir::FlatSymbolRefAttr::getValue x14).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern const char mgs_str[] __attribute__((visibility("hidden")));
uint32_t mgs_get_vis(void *op);
void mgs_fn2(void *a, void *b);
void mgs_fn3(void *a, void *b, void *c);
void mgs_fn4(void *a, void *b, void *c, void *d);
void mgs_fn4_w1(char *a, uint32_t b, void *c, void *d);
void mgs_fn4_w3(void *a, const char *b, void *c, uint32_t d);
void *mgs_ret1(void *a);

/* x84 (9 insns): SymbolOpInterface::{isPublic,isNested,isPrivate,isOptionalSymbol} */
bool mgs_sym_vis_eq0(const void *cptr, void *op) { (void)cptr; return mgs_get_vis(op) == 0U; }
bool mgs_sym_vis_eq1(const void *cptr, void *op) { (void)cptr; return mgs_get_vis(op) == 1U; }
bool mgs_sym_vis_eq2(const void *cptr, void *op) { (void)cptr; return mgs_get_vis(op) == 2U; }
bool mgs_sym_vis_ne0(const void *cptr, void *op) { (void)cptr; return mgs_get_vis(op) != 0U; }

/* x30 (11 insns): RegionBranchOpInterfaceInterfaceTraits::Model<Op> */
void mgs_region_branch(const void *cptr, void *op, void *a2, void *a3) {
    (void)cptr; (void)a2;
    void *a = op;
    mgs_fn3(&a, op, a3);
}
void mgs_region_branch_2(const void *cptr, void *op, void *a2, void *a3) {
    (void)cptr;
    void *a = op;
    mgs_fn3(&a, a2, a3);
}

/* x29 (5 insns): ANECompilerVerifierInterface */
void mgs_ane_verifier(const void *cptr, void *a1, void *a2, void *a3, void *a4) {
    (void)cptr;
    mgs_fn4(a2, a3, a1, a4);
}

/* x49 (5 insns): CallableOpInterface +0x30 -> +0x60 -> +{0, 0x10, 0x20, 0x28, 0x30} */
void mgs_callable_off0(const void *cptr, char *op) {
    (void)cptr;
    char *p = *(char *const *)(op + 0x30);
    char *q = *(char *const *)(p + 0x60);
    mgs_fn2(op, *(void *const *)q);
}
void mgs_callable_off10(const void *cptr, char *op) {
    (void)cptr;
    char *p = *(char *const *)(op + 0x30);
    char *q = *(char *const *)(p + 0x60);
    mgs_fn2(op, *(void *const *)(q + 0x10));
}
void mgs_callable_off20(const void *cptr, char *op) {
    (void)cptr;
    char *p = *(char *const *)(op + 0x30);
    char *q = *(char *const *)(p + 0x60);
    mgs_fn2(op, *(void *const *)(q + 0x20));
}
void mgs_callable_off28(const void *cptr, char *op) {
    (void)cptr;
    char *p = *(char *const *)(op + 0x30);
    char *q = *(char *const *)(p + 0x60);
    mgs_fn2(op, *(void *const *)(q + 0x28));
}
void mgs_callable_off30(const void *cptr, char *op) {
    (void)cptr;
    char *p = *(char *const *)(op + 0x30);
    char *q = *(char *const *)(p + 0x60);
    mgs_fn2(op, *(void *const *)(q + 0x30));
}

/* x22 (6 insns): Z3 bv::solver lambda */
void mgs_bv_solver_110(const char *self, const uint32_t *a1, void *const *a2, void *const *a3) {
    char *s = *(char *const *)(self + 8);
    mgs_fn4_w1(s + 0x110, *a1, *a2, *a3);
}

/* x20 (8 insns): mlir::placement::TensorToMemref::getShape */
struct OptPtr { void *p; bool ok; };
OptPtr mgs_opt_ptr_ret(void *a) {
    void *r = mgs_ret1(a);
    return { r, r != nullptr };
}

/* x18 (6 insns): Z3 datalog::context::output_profile */
void mgs_dl_profile(const char *self) {
    void **p = *(void ***)(self + 0x20);
    void *first = *p++;
    mgs_fn4_w3(first, mgs_str, p, 0U);
}

/* x14 (11 insns): mlir::FlatSymbolRefAttr::getValue */
void *mgs_flat_sym_val(void *a) {
    void *r = mgs_ret1(a);
    return mgs_ret1(&r);
}
}
