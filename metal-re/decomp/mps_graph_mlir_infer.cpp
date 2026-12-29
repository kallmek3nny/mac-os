/* Instruction-matching C++ decompilation of 26B131-arm64e
 * MetalPerformanceShadersGraph.framework (910x mlir::detail::
 * InferTypeOpInterfaceInterfaceTraits::Model<Op>::inferReturnTypes 10-arg tail
 * calls, 120x ___copy_helper_block_ea8_32s, 57x mlir::mps::MPSCostModel::
 * computeCost*, 39x FunctionOpInterfaceInterfaceTraits, 31x llvm::function_ref,
 * and 33x std::__1::__shared_ptr_emplace destructors).
 */

using uint64_t = unsigned long long;

extern "C" {
void mgi_fn1(void *a);
void mgi_fn2(void *a, void *b);
void mgi_fn2_f(void *a, float f);
void mgi_fn10(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3,
              uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
              uint64_t s0, uint64_t s1);

/* x910: InferTypeOpInterfaceInterfaceTraits::Model<Op>::inferReturnTypes (3 insns!) */
void mgi_infer_ret_types_10(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3,
                            uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                            uint64_t s0, uint64_t s1) {
    mgi_fn10(a0, a1, a2, a3, a4, a5, a6, a7, s0, s1);
}

/* x120: ___copy_helper_block_ea8_32s (2 insns!) */
void mgi_copy_helper_32s(void *dst, const char *src) {
    (void)dst;
    mgi_fn1(*(void *const *)(src + 0x20));
}

/* x57: mlir::mps::MPSCostModel::computeCost* (3 insns!) */
void mgi_cost_model_1f(void *self, void *op, void *dev) {
    (void)self; (void)op;
    mgi_fn2_f(dev, 1.0f);
}

/* x39: FunctionOpInterfaceInterfaceTraits (5 insns!) */
void mgi_func_iface_30_60_8(void *self, char *op) {
    (void)self;
    char *p = *(char *const *)(op + 0x30);
    char *q = *(char *const *)(p + 0x60);
    mgi_fn2(op, *(void *const *)(q + 8));
}

/* x31: llvm::function_ref<void(Attribute, S16, S16)> (12 insns!) */
struct Pair16 { uint64_t a, b; };
struct Quad32 { Pair16 p0, p1; };
void mgi_fref_attr_quad(void *ctx, const char *attr, Pair16 p0, Pair16 p1) {
    (void)ctx;
    Quad32 q = { p0, p1 };
    mgi_fn2(&q, *(void *const *)(attr + 8));
}
}
