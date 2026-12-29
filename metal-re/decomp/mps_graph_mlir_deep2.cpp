/* Instruction-matching C++ decompilation of 26B131-arm64e
 * MetalPerformanceShadersGraph.framework (llvm::function_ref walk/uniquer/parser
 * callbacks, mlir::detail::CallableOpInterfaceInterfaceTraits::Model<Op>::
 * getArgumentTypes, OffsetSizeAndStrideOpInterfaceInterfaceTraits::Model<Op>::
 * {isDynamicOffset,getStaticOffset}, and Z3 gparams_register_modules lambdas).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int64_t = long long;

extern "C" {
void mg2_fn0(void);
void mg2_fn1(void *a);
void mg2_fn2(void *a, void *b);
void *mg2_alloc(uint32_t sz);
void *mg2_ret1(void *a);
void *mg2_ret2(void *a, void *b);

/* x31 (12 insns): StorageUserBase::getWalkImmediateSubElementsFn */
struct Pair16 { uint64_t a, b; };
struct Quad32 { Pair16 p0, p1; };
void mg2_fref_walk_sub(void *ctx, const char *attr, Pair16 p0, Pair16 p1) {
    (void)ctx;
    void *a = *(void *const *)(attr + 8);
    Quad32 q = { p0, p1 };
    mg2_fn2(&q, a);
}

/* x31 (13 insns): TypeUniquer::getWithTypeID */
struct PairPtr { void *a; void *const *b; };
void mg2_fref_uniquer(const PairPtr *ctx, void **dst) {
    *dst = mg2_ret2(ctx->a, *ctx->b);
}

/* x28 (13 insns): CallableOpInterface::getArgumentTypes */
void *mg2_callable_arg_types(const void *cptr, void *op) {
    (void)cptr;
    void *r;
    void *a = op;
    r = mg2_ret1(&a);
    return mg2_ret1(&r);
}

/* x15 (17 insns): OffsetSizeAndStrideOpInterface::isDynamicOffset */
bool mg2_oss_is_dyn(const void *cptr, void *op, uint32_t idx) {
    (void)cptr;
    void *a = op;
    const int64_t *arr = (const int64_t *)mg2_ret1(&a);
    return arr[idx] == (-0x7fffffffffffffffLL - 1LL);
}

/* x15 (14 insns): OffsetSizeAndStrideOpInterface::getStaticOffset */
int64_t mg2_oss_get_static(const void *cptr, void *op, uint32_t idx) {
    (void)cptr;
    void *a = op;
    const int64_t *arr = (const int64_t *)mg2_ret1(&a);
    return arr[idx];
}

/* x14 (14 insns): AsmParser::parseCustomAttributeWithFallback */
bool mg2_parse_custom_attr(void *const *ctx, void **out) {
    void *v = mg2_ret1(*ctx);
    bool ok = (v != nullptr);
    *out = v;
    return ok;
}

/* x18 (13 insns): Z3 gparams_register_modules lambdas */
void *mg2_z3_gparams_reg(void) {
    void *p = mg2_alloc(8U);
    mg2_fn1(p);
    mg2_fn0();
    return p;
}
}
