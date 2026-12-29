/* Instruction-matching C++ decompilation of 26B131-arm64e
 * MetalPerformanceShadersGraph.framework (PURE-RAW 34-insn & 41-insn
 * mlir::RegisteredOperationName::Model<Op>::hashProperties (llvm::hash_value /
 * hash_combine CityHash/Murmur64 across 104 MLIR ops),
 * mlir::RegisteredOperationName::Model<Op>::{getInherentAttr, setInherentAttr},
 * mlir::detail::FunctionOpInterfaceInterfaceTraits::cloneTypeWith,
 * mlir::detail::SymbolOpInterfaceInterfaceTraits::setName, and Z3 SMT solver
 * inf_rational::~inf_rational & obj_map::key_data::~key_data).
 */

using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

static inline uint64_t llvm_hash_16_to_64(uint64_t a, uint64_t b) {
    const uint64_t kMul = 0x9ddfea08eb382d69ULL;
    uint64_t x = (a ^ b) * kMul;
    x ^= (x >> 47);
    uint64_t y = (b ^ x) * kMul;
    y ^= (y >> 47);
    return y * kMul;
}

static inline uint64_t llvm_hash_u64_short(uint64_t v) {
    const uint64_t kSeedPlus8 = 0xff51afd7ed558ccdULL;
    uint64_t lo = (uint64_t)(uint32_t)v;
    uint64_t hi = v >> 32;
    return llvm_hash_16_to_64(kSeedPlus8 + (lo << 3), hi);
}

extern "C" {
extern char mgx_str[] __attribute__((visibility("hidden")));
extern char mgx_rat_mgr[] __attribute__((visibility("hidden")));
void *mgx_fn1_ret(void *a);
void *mgx_fn2_ret(void *a, void *b);
void mgx_fn2(void *a, void *b);
void mgx_fn3(void *a, void *b, void *c);
void mgx_fn4(void *a, void *b, void *c, void *d);
void *mgx_fn5_ret(void *a, void *b, void *c, void *d, void *e);
struct PairU64 { uint64_t a, b; };
PairU64 mgx_str_attr_val(void *a);
struct OptAttr { uint64_t val; uint64_t ok; };
OptAttr mgx_get_inherent_impl(void *ctx, void *props, void *s0, void *s1);

/* x78: PURE-RAW 34-insn mlir::RegisteredOperationName::Model<Op>::hashProperties (1-field)! */
uint64_t mgx_hash_props_1(void *self, const uint64_t *props) {
    (void)self;
    const uint64_t kSeedPlus8 = 0xff51afd7ed558ccdULL;
    uint64_t h0 = llvm_hash_u64_short(props[0]);
    uint64_t lo = ((uint64_t)(uint32_t)h0 << 3) + 8ULL;
    uint64_t hi = (h0 >> 32) ^ kSeedPlus8;
    return llvm_hash_16_to_64(lo, hi);
}

/* x26: PURE-RAW 41-insn mlir::RegisteredOperationName::Model<Op>::hashProperties (2-field)! */
uint64_t mgx_hash_props_2(void *self, const uint64_t *props) {
    (void)self;
    const uint64_t kSeedPlus8 = 0xff51afd7ed558ccdULL;
    uint64_t h0 = llvm_hash_u64_short(props[0]);
    uint64_t h1 = llvm_hash_u64_short(props[1]);
    uint64_t t = h1 + 16ULL;
    uint64_t rot = (t >> 16) | (t << 48);
    return llvm_hash_16_to_64(h0 ^ kSeedPlus8, rot) ^ h1;
}

/* x150: 22-insn mlir::RegisteredOperationName::Model<Op>::getInherentAttr */
struct Slot16 { uint64_t a, b; };
OptAttr mgx_model_get_inherent_attr(void *self, char *op, void *s0, void *s1) {
    (void)self;
    void *ctx = mgx_fn1_ret(op + 0x18);
    size_t idx = (*(const uint32_t *)(op + 0x2c) >> 23) & 1U;
    void *props = (Slot16 *)(op + 0x40) + idx;
    OptAttr r = mgx_get_inherent_impl(ctx, props, s0, s1);
    r.ok &= 0xffULL;
    return r;
}

/* x169: 24-insn mlir::RegisteredOperationName::Model<Op>::setInherentAttr */
void mgx_model_set_inherent_attr(void *self, char *op, void *strAttr, void *val) {
    (void)self;
    size_t idx = (*(const uint32_t *)(op + 0x2c) >> 23) & 1U;
    void *props = (Slot16 *)(op + 0x40) + idx;
    void *slot = strAttr;
    PairU64 sv = mgx_str_attr_val(&slot);
    mgx_fn4(props, (void *)sv.a, (void *)sv.b, val);
}

/* x21: 25-insn mlir::detail::SymbolOpInterfaceInterfaceTraits::Model<Op>::setName */
struct SymStrBuf {
    const char *s;
    uint64_t len;
    uint64_t pad1, pad2;
    uint16_t tag;
    uint16_t pad3[3];
};
void mgx_sym_iface_set_name(void *self, char *op, void *name) {
    (void)self;
    void *ctx = mgx_fn1_ret(op + 0x18);
    SymStrBuf b;
    b.tag = 0x105U;
    b.s = mgx_str;
    b.len = 8ULL;
    void *attr = mgx_fn2_ret(ctx, &b);
    mgx_fn3(op, attr, name);
}

/* x14: 25-insn mlir::detail::FunctionOpInterfaceInterfaceTraits::Model<Op>::cloneTypeWith */
void *mgx_func_iface_clone_type(void *self, void *op, void *a2, void *a3, void *a4, void *a5) {
    (void)self;
    void *slot1;
    void *slot0 = op;
    slot1 = mgx_fn1_ret(&slot0);
    return mgx_fn5_ret(&slot1, a2, a3, a4, a5);
}

/* x9: 27-insn Z3 inf_rational::~inf_rational */
void *mgx_inf_rational_dtor(char *self) {
    void *m0 = *(void *volatile *)mgx_rat_mgr;
    mgx_fn2(m0, self + 0x20);
    mgx_fn2(m0, self + 0x30);
    void *m1 = *(void *volatile *)mgx_rat_mgr;
    mgx_fn2(m1, self);
    mgx_fn2(m1, self + 0x10);
    return self;
}

/* x11: 27-insn Z3 obj_map<expr, bv::interval>::key_data::~key_data */
void *mgx_interval_key_dtor(char *self) {
    void *m0 = *(void *volatile *)mgx_rat_mgr;
    mgx_fn2(m0, self + 0x48);
    mgx_fn2(m0, self + 0x58);
    void *m1 = *(void *volatile *)mgx_rat_mgr;
    mgx_fn2(m1, self + 0x28);
    mgx_fn2(m1, self + 0x38);
    return self;
}
}
