/* Instruction-matching C++ decompilation of 26B131-arm64e
 * MetalPerformanceShadersGraph.framework (Z3 mpq_mgr multi-field destructors:
 * bv2real_util::bvr_sig 27-insn, lp::bound_analyzer_on_row 41-insn,
 * sls::arith_clausal 34-insn, diff_logic_bounds 34-insn, old_interval 27-insn;
 * mlir::func::FuncOp::parse 18-insn with paciza callback; and pure-raw
 * TypedMLIRMemRefDescriptor::updateShape rank 1 & rank 2).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char mzp_mpq_mgr[] __attribute__((visibility("hidden")));
void mzp_del_mpq(void *mgr, void *val);
void mzp_parse_cb(void);
void mzp_parse_func(void *parser, void *state, uint32_t flag, void *a3, void (*cb)(void),
                    uint8_t *out_flag, void *a6, void *a7);

/* x6 (27 insns): bv2real_util::bvr_sig::~bvr_sig */
void *mzp_bvr_sig_dtor(char *self) {
    void *m0 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m0, self + 0x28);
    mzp_del_mpq(m0, self + 0x38);
    void *m1 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m1, self + 0x8);
    mzp_del_mpq(m1, self + 0x18);
    return self;
}

/* x2 (41 insns): lp::bound_analyzer_on_row::~bound_analyzer_on_row */
void *mzp_bound_analyzer_dtor(char *self) {
    void *m0 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m0, self + 0x78);
    mzp_del_mpq(m0, self + 0x88);
    void *m1 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m1, self + 0x58);
    mzp_del_mpq(m1, self + 0x68);
    void *m2 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m2, self + 0x38);
    mzp_del_mpq(m2, self + 0x48);
    void *m3 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m3, self + 0x18);
    mzp_del_mpq(m3, self + 0x28);
    return self;
}

/* x1 (27 insns): obj_map<func_decl, bvr_sig>::key_data::~key_data */
void *mzp_bvr_key_dtor(char *self) {
    void *m0 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m0, self + 0x30);
    mzp_del_mpq(m0, self + 0x40);
    void *m1 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m1, self + 0x10);
    mzp_del_mpq(m1, self + 0x20);
    return self;
}

/* x1 (27 insns): old_interval::~old_interval */
void *mzp_old_interval_dtor(char *self) {
    void *m0 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m0, self + 0x38);
    mzp_del_mpq(m0, self + 0x48);
    void *m1 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m1, self + 0x10);
    mzp_del_mpq(m1, self + 0x20);
    return self;
}

/* x1 (34 insns): sls::arith_clausal<rational>::~arith_clausal */
void *mzp_arith_clausal_dtor(char *self) {
    void *m0 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m0, self + 0x90);
    mzp_del_mpq(m0, self + 0xa0);
    void *m1 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m1, self + 0x50);
    mzp_del_mpq(m1, self + 0x60);
    void *m2 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m2, self + 0x30);
    mzp_del_mpq(m2, self + 0x40);
    return self;
}

/* x1 (34 insns): diff_logic_bounds<rational>::~diff_logic_bounds */
void *mzp_dl_bounds_rat_dtor(char *self) {
    void *m0 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m0, self + 0x50);
    mzp_del_mpq(m0, self + 0x60);
    void *m1 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m1, self + 0x30);
    mzp_del_mpq(m1, self + 0x40);
    void *m2 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m2, self + 0x10);
    mzp_del_mpq(m2, self + 0x20);
    return self;
}

/* x1 (34 insns): diff_logic_bounds<inf_int_rational>::~diff_logic_bounds */
void *mzp_dl_bounds_inf_dtor(char *self) {
    void *m0 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m0, self + 0x60);
    mzp_del_mpq(m0, self + 0x70);
    void *m1 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m1, self + 0x38);
    mzp_del_mpq(m1, self + 0x48);
    void *m2 = *(void *volatile *)mzp_mpq_mgr;
    mzp_del_mpq(m2, self + 0x10);
    mzp_del_mpq(m2, self + 0x20);
    return self;
}

/* x15 (18 insns): mlir::func::FuncOp::parse (paciza function-pointer callback) */
void mzp_func_op_parse(void *parser, const char *state) {
    const char *p = *(const char *const *)(state + 8);
    const char *q = *(const char *const *)(p + 0x60);
    void *a6 = *(void *const *)q;
    void *a3 = *(void *const *)(q + 8);
    void *a7 = *(void *const *)(q + 0x18);
    uint8_t flag;
    mzp_parse_func(parser, (void *)state, 0U, a3, mzp_parse_cb, &flag, a6, a7);
}

/* x7 (5 insns RAW w/ -misched=ilpmin): TypedMLIRMemRefDescriptor<T, 1>::updateShape */
void mzp_update_shape_1(uint64_t *d, const uint64_t *const *vec) {
    uint64_t s0 = (*vec)[0];
    d[8] = s0;
    d[9] = 1ULL;
}

/* x7 (9 insns RAW w/ -pre-RA-sched=fast): TypedMLIRMemRefDescriptor<T, 2>::updateShape */
void mzp_update_shape_2(volatile uint64_t *d, const volatile uint64_t *const *vec) {
    const volatile uint64_t *v = *vec;
    uint64_t s1 = v[1];
    d[9] = s1;
    d[11] = 1ULL;
    uint64_t s0 = v[0];
    d[8] = s0;
    d[10] = s1;
}
}
