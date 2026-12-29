/* Instruction-matching C++ decompilation of 26B131-arm64e
 * MetalPerformanceShadersGraph.framework (GPU::BaseCumulativeOpHandler::kernelDAGOp
 * 30-insn handlers, Z3 bv::interval::~interval 27-insn dtors, pure-raw Z3
 * union_find::{mk_var_trail,merge_trail}::undo, and
 * mlir::ConversionTarget::addDynamicallyLegalOp 18-insn callbacks).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char mgz_mpq_mgr_buf[] __attribute__((visibility("hidden")));
void *mgz_ret1(void *a);
uint32_t mgz_ret2_u32(void *a, void *b);
void *mgz_ret3(void *a, void *b, void *c);
void mgz_fn5(void *a, void *b, void *c, uint64_t d, const char *e);
void mgz_del_mpq(void *mgr, void *val);

/* x11 (30 insns): GPU::BaseCumulativeOpHandler<Op>::kernelDAGOp */
void mgz_cumul_dag(char *self, char *dag, void *vec, uint64_t dt, const char *name) {
    char *p = *(char *const *)(self + 0x18);
    char *q = *(char *const *)(p + 0x48);
    void *a = mgz_ret3(dag, *(void *const *)(q + 0x18), nullptr);
    mgz_fn5(*(void *const *)(dag + 0x50), a, vec, dt, name);
    *(void **)(dag + 0x68) = *(void *const *)(self + 0x18);
}

/* x9 (27 insns): Z3 bv::interval::~interval */
void *mgz_bv_interval_dtor(char *self) {
    void *m1 = *(void *volatile *)mgz_mpq_mgr_buf;
    mgz_del_mpq(m1, self + 0x40);
    mgz_del_mpq(m1, self + 0x50);
    void *m2 = *(void *volatile *)mgz_mpq_mgr_buf;
    mgz_del_mpq(m2, self + 0x20);
    mgz_del_mpq(m2, self + 0x30);
    return self;
}

/* x10 (13 insns PURE RAW): Z3 union_find::mk_var_trail::undo */
struct UfCore { uint64_t pad[2]; uint32_t *find; uint32_t *sz; uint32_t *next; };
void mgz_raw_uf_mkvar_undo(const char *self) {
    const UfCore *uf = *(const UfCore *const *)(self + 8);
    uint32_t *a = uf->find;
    uint32_t *b = uf->sz;
    a[-1] -= 1U;
    b[-1] -= 1U;
    uf->next[-1] -= 1U;
}

/* x7 (15 insns PURE RAW): Z3 union_find::merge_trail::undo */
void mgz_raw_uf_merge_undo(const char *self) {
    const UfCore *uf = *(const UfCore *const *)(self + 8);
    uint32_t v = *(const uint32_t *)(self + 0x10);
    uint32_t *find = uf->find;
    uint32_t *sz = uf->sz;
    uint32_t r = find[v];
    sz[r] -= sz[v];
    find[v] = v;
    uint32_t *next = uf->next;
    uint32_t nv = next[v];
    uint32_t nr = next[r];
    next[v] = nr;
    next[r] = nv;
}

/* x9 (18 insns): mlir::ConversionTarget::addDynamicallyLegalOp callback */
uint32_t mgz_dyn_legal_cb(const char *self, void *const *op_ptr) {
    void *op = *op_ptr;
    void *ctx = *(void *const *)(self + 8);
    void *casted = mgz_ret1(&op);
    return mgz_ret2_u32(ctx, casted) | 0x100U;
}
}
