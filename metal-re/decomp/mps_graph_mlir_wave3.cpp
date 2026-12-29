/* Instruction-matching C++ decompilation of 26B131-arm64e
 * MetalPerformanceShadersGraph.framework (MLIRContext::getOrLoadDialect sret
 * unique_ptr x13, std::map::~map x12, ANE ReshapeSwapInterface x13,
 * Z3 insert_map::undo x12, StorageUserBase +0x18 x10, SymbolOpInterface
 * setVisibility x63, InferTypeOpInterface stack-arg x28, TypedAttrInterfaceTraits
 * RAW x22, llvm::cl::opt +0x98 x33, Region::getContext, enum2bv_rewriter,
 * asserted_formulas, and SparseElementsAttr).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
void mg3_fn1(void *a);
void mg3_fn2(void *a, void *b);
void mg3_fn2w(void *a, uint32_t b);
void mg3_fn3(void *a, void *b, void *c);
void mg3_fn4(void *a, void *b, void *c, void *d);
uint32_t mg3_ret_u32_5(void *a, void *b, void *c, void *d, void *e);
void *mg3_alloc(uint32_t sz);

/* x22 (2 insns PURE RAW): TypedAttrInterfaceTraits */
void *mg3_raw_ldr_x1_38(const void *cptr, const char *attr) {
    (void)cptr;
    return *(void *const *)(attr + 0x38);
}

/* x63 (3 insns): SymbolOpInterface::{setPublic,setNested,setPrivate} */
void mg3_sym_set_vis0(const void *cptr, void *op) { (void)cptr; mg3_fn2w(op, 0U); }
void mg3_sym_set_vis1(const void *cptr, void *op) { (void)cptr; mg3_fn2w(op, 1U); }
void mg3_sym_set_vis2(const void *cptr, void *op) { (void)cptr; mg3_fn2w(op, 2U); }

/* x28 (4 insns): InferTypeOpInterface stack-arg tail forwarder */
void mg3_infer_stack_fwd(void *a0, void *a1, void *a2, void *a3, void *a4,
                         void *a5, void *a6, void *a7, void *s0, void *s1, void *s2) {
    (void)a1; (void)a2; (void)a5; (void)a6; (void)a7; (void)s0; (void)s1;
    mg3_fn4(a0, a3, a4, s2);
}

/* x20 (4 insns) + x13 (3 insns): llvm::cl::opt<T> at +0x98 */
void mg3_cl_opt_print_98(char *self, void *a1) { mg3_fn3(self + 0x98, self, a1); }
void mg3_cl_opt_width_98(char *self) { mg3_fn2(self + 0x98, self); }

/* x10 (4 insns): SparseElementsAttr __func swap +8 */
void mg3_swap_add8(char *self, void *a1) { mg3_fn2(a1, self + 8); }
/* x10 (3 insns): Region::getContext */
void mg3_deref10_add18(const char *self) { mg3_fn1(*(char *const *)(self + 0x10) + 0x18); }
/* x9 (3 insns): enum2bv_rewriter */
void mg3_deref0_addc8(char *const *self) { mg3_fn1(*self + 0xc8); }
/* x9 (3 insns): asserted_formulas */
void mg3_add20_deref1_8(char *self, const char *a1) { mg3_fn2(self + 0x20, *(void *const *)(a1 + 8)); }

/* x13 (17 insns): MLIRContext::getOrLoadDialect sret unique_ptr<Dialect> */
struct UniqueDialect {
    void *ptr;
    ~UniqueDialect();
};
UniqueDialect mg3_load_dialect_60(void *const *ctx) {
    void *c = *ctx;
    void *mem = mg3_alloc(0x60U);
    mg3_fn2(mem, c);
    UniqueDialect u;
    u.ptr = mem;
    return u;
}

/* x16 insns (x12): std::map::~map returning this */
void *mg3_map_dtor(char *self) {
    char *node_ptr = self + 8;
    void *root = *(void *const *)node_ptr;
    mg3_fn2(&node_ptr, root);
    return self;
}

/* x13 (13 insns): mlir::anec::detail::ReshapeSwapInterface::mutateOpForReshapeSwap */
uint32_t mg3_ane_reshape_swap(const void *cptr, void *op, void *a2, void *a3, void *a4, void *a5) {
    (void)cptr; (void)a3;
    void *a = op;
    return mg3_ret_u32_5(&a, op, a2, a4, a5) & 0xffU;
}

/* x12 (12 insns): Z3 insert_map::undo */
struct UndoPair { void *map; void *key; };
struct KeySlot16 { void *k; uint64_t pad; };
void mg3_z3_undo(const char *self) {
    const UndoPair *p = (const UndoPair *)(self + 8);
    void *m = p->map;
    KeySlot16 slot;
    slot.k = p->key;
    mg3_fn2(m, &slot);
}

/* x10 (12 insns): StorageUserBase +0x18 walk callback */
struct Pair16 { uint64_t a, b; };
struct Quad32 { Pair16 p0, p1; };
void mg3_fref_walk_18(void *ctx, const char *ty, Pair16 p0, Pair16 p1) {
    (void)ctx;
    void *a = *(void *const *)(ty + 0x18);
    Quad32 q = { p0, p1 };
    mg3_fn2(&q, a);
}
}
