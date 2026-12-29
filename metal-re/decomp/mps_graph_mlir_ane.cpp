/* Instruction-matching C++ decompilation of 26B131-arm64e
 * MetalPerformanceShadersGraph.framework (Apple Neural Engine compiler
 * mlir::anec::detail::ANEShapeInterfaceInterfaceTraits::Model<Op>::
 * {getDimFromIndex,getIndexFromDim} across 120 ANE ops, llvm::detail::
 * UniqueFunctionBase::CallImpl across 247 MLIR ops, and Z3 SMT solver
 * rational::~rational / std::pair<unsigned, rational>::~pair).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char mga_rat_mgr_raw[] __attribute__((visibility("hidden")));
void *mga_fn1_ret(void *a);
void mga_fn2(void *a, void *b);
void mga_fn4(void *a, void *b, void *c, void *d);

/* x247: llvm::detail::UniqueFunctionBase::CallImpl (20 insns) */
void mga_unique_fn_print_asm(void *self, void *op, void *printer, void *a3, void *a4) {
    (void)self;
    mga_fn4(op, printer, a3, a4);
    void *slot = op;
    mga_fn2(&slot, printer);
}

/* x120 + x120: mlir::anec::ANEShapeInterface::{getDimFromIndex, getIndexFromDim} (22 insns each!) */
struct __attribute__((packed)) AneDimInfo6 { uint32_t lo; uint16_t hi; };
struct AneOptU64 { uint64_t val; uint64_t ok; };

uint64_t mga_ane_get_info_raw(void *a);
uint64_t mga_ane_dim_from_idx(const AneDimInfo6 *d, uint64_t a, uint64_t b);
AneOptU64 mga_ane_idx_from_dim(const AneDimInfo6 *d, uint64_t a, uint64_t b);

uint64_t mga_ane_shape_get_dim(void *self, char *op, uint64_t idx, uint64_t extra) {
    (void)self;
    uint64_t raw = mga_ane_get_info_raw(mga_fn1_ret(op + 0x18));
    AneDimInfo6 d;
    uint16_t hi = (uint16_t)(raw >> 32);
    d.lo = (uint32_t)raw;
    d.hi = hi;
    return mga_ane_dim_from_idx(&d, idx, extra) & 0xffffffffffULL;
}

AneOptU64 mga_ane_shape_get_idx(void *self, char *op, uint64_t dim, uint64_t extra) {
    (void)self;
    uint64_t raw = mga_ane_get_info_raw(mga_fn1_ret(op + 0x18));
    AneDimInfo6 d;
    uint16_t hi = (uint16_t)(raw >> 32);
    d.lo = (uint32_t)raw;
    d.hi = hi;
    AneOptU64 r = mga_ane_idx_from_dim(&d, dim, extra);
    r.ok &= 0xffULL;
    return r;
}

/* x26 + x35: Z3 SMT solver rational::~rational & pair<u32, rational>::~pair (18 insns each!) */
void *mga_rational_dtor(char *self) {
    void *mgr = *(void *const *)mga_rat_mgr_raw;
    mga_fn2(mgr, self);
    mga_fn2(mgr, self + 0x10);
    return self;
}

void *mga_pair_rational_dtor(char *self) {
    void *mgr = *(void *const *)mga_rat_mgr_raw;
    mga_fn2(mgr, self + 8);
    mga_fn2(mgr, self + 0x18);
    return self;
}
}
