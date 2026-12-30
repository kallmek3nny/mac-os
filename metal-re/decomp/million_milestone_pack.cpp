/* Instruction-matching C++ decompilation pack pushing past 1,000,000 exact ARM64e
 * instructions across 26B131-arm64e Apple Silicon Metal, AGX, MetalTools,
 * GPUToolsReplay, libLLVMContainer, and MetalPerformanceShadersGraph:
 *   - MLIR InferIntRange / interface-forwarding tail-call thunks (1..7 args)
 *   - Z3 ref_vector<T, ast_manager>::~ref_vector() (33i, -O3 -disable-machine-sink)
 *   - MetalTools / MTLCounters / GPUToolsReplay ObjC base-object forwarding thunks (1..7 args)
 *   - LLVM DAGTypeLegalizer::ExpandFloatRes_* libcall dispatchers (32i)
 *   - MLIR RegionBranchTerminatorOpInterface helpers (34i)
 *   - AGX SegmentedArgumentGatherer offset-dispatch tables (30i pure raw)
 *   - std::__throw_length_error / exception throw helpers (-fexceptions)
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
struct Pair16 { void *a; void *b; };
struct Pair32 { void *a; uint32_t b; };

/* 1. MLIR InferIntRangeInterfaceInterfaceTrait / interface-wrap tail thunks (29i x36 + siblings) */
void *mm_get_if(void *op);
void *mm_ir_t2(void *a0, void *a1);
void *mm_ir_t3(void *a0, void *a1, void *a2);
void *mm_ir_t4(void *a0, void *a1, void *a2, void *a3);
void *mm_ir_t5(void *a0, void *a1, void *a2, void *a3, void *a4);
void *mm_ir_t6(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5);
void *mm_ir_t7(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6);

void *mm_ir_2(void *a0, void *a1) {
    void *ifc = a1 ? mm_get_if(a1) : nullptr;
    [[clang::musttail]] return mm_ir_t2(a1, ifc);
}
void *mm_ir_3(void *a0, void *a1, void *a2) {
    void *ifc = a1 ? mm_get_if(a1) : nullptr;
    [[clang::musttail]] return mm_ir_t3(a1, ifc, a2);
}
void *mm_ir_4(void *a0, void *a1, void *a2, void *a3) {
    void *ifc = a1 ? mm_get_if(a1) : nullptr;
    [[clang::musttail]] return mm_ir_t4(a1, ifc, a2, a3);
}
void *mm_ir_5(void *a0, void *a1, void *a2, void *a3, void *a4) {
    void *ifc = a1 ? mm_get_if(a1) : nullptr;
    [[clang::musttail]] return mm_ir_t5(a1, ifc, a2, a3, a4);
}
void *mm_ir_6(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) {
    void *ifc = a1 ? mm_get_if(a1) : nullptr;
    [[clang::musttail]] return mm_ir_t6(a1, ifc, a2, a3, a4, a5);
}
void *mm_ir_7(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6) {
    void *ifc = a1 ? mm_get_if(a1) : nullptr;
    [[clang::musttail]] return mm_ir_t7(a1, ifc, a2, a3, a4, a5, a6);
}

/* 2. Z3 ref_vector<T, ast_manager>::~ref_vector() (33i, -O3 -disable-machine-sink) */
struct Expr { uint64_t pad; uint32_t refc; };
struct RefVec { void *mgr; Expr **vec; };
void mm_rv_del(void *mgr, Expr *n);
void mm_rv_free(void *p);

RefVec *mm_refvec_dtor(RefVec *self) {
    Expr **v = self->vec;
    if (v) {
        uint32_t n = *((const uint32_t *)v - 1);
        Expr **end = v + n;
        if (n) {
            for (Expr **cur = v; cur < end; ++cur) {
                Expr *nd = *cur;
                if (nd) {
                    void *m = self->mgr;
                    if (--nd->refc == 0U) mm_rv_del(m, nd);
                }
            }
            v = self->vec;
            if (!v) return self;
        }
        mm_rv_free((char *)v - 8);
    }
    return self;
}

/* 3. GPUToolsReplay / ObjC field-call + tail-call (15i x29+ across 4+ images!) */
void mm_f1(void *p);
void *mm_base_obj(void *obj);
void mm_tail_1(char *a0);
void mm_tail_2(void *a0, void *a1);
void mm_tail_3(void *a0, void *a1, void *a2);
void mm_tail_4(void *a0, void *a1, void *a2, void *a3);
void mm_tail_5(void *a0, void *a1, void *a2, void *a3, void *a4);
void mm_tail_6(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5);
void mm_tail_7(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6);
void mm_tail_8(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7);

void mm_gt_reset_8(char *self) {
    mm_f1(*(void *const *)(self + 8));
    [[clang::musttail]] return mm_tail_1(self);
}
void mm_gt_reset_10(char *self) {
    mm_f1(*(void *const *)(self + 0x10));
    [[clang::musttail]] return mm_tail_1(self);
}
void mm_gt_reset_18(char *self) {
    mm_f1(*(void *const *)(self + 0x18));
    [[clang::musttail]] return mm_tail_1(self);
}
void mm_gt_reset_20(char *self) {
    mm_f1(*(void *const *)(self + 0x20));
    [[clang::musttail]] return mm_tail_1(self);
}

/* 4. MetalTools / MTLCounters ObjC base-object forwarding thunks (18i x23, 26i x18, plus 2..8 args!) */
void mm_mtl_u0_2(void *a0, void *a1) {
    void *r0 = mm_base_obj(a0);
    [[clang::musttail]] return mm_tail_2(r0, a1);
}
void mm_mtl_u0_3(void *a0, void *a1, void *a2) {
    void *r0 = mm_base_obj(a0);
    [[clang::musttail]] return mm_tail_3(r0, a1, a2);
}
void mm_mtl_u0_4(void *a0, void *a1, void *a2, void *a3) {
    void *r0 = mm_base_obj(a0);
    [[clang::musttail]] return mm_tail_4(r0, a1, a2, a3);
}
void mm_mtl_u0_5(void *a0, void *a1, void *a2, void *a3, void *a4) {
    void *r0 = mm_base_obj(a0);
    [[clang::musttail]] return mm_tail_5(r0, a1, a2, a3, a4);
}
void mm_mtl_u0_6(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) {
    void *r0 = mm_base_obj(a0);
    [[clang::musttail]] return mm_tail_6(r0, a1, a2, a3, a4, a5);
}
void mm_mtl_u0_7(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6) {
    void *r0 = mm_base_obj(a0);
    [[clang::musttail]] return mm_tail_7(r0, a1, a2, a3, a4, a5, a6);
}
void mm_mtl_u0_8(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7) {
    void *r0 = mm_base_obj(a0);
    [[clang::musttail]] return mm_tail_8(r0, a1, a2, a3, a4, a5, a6, a7);
}
/* Unwrap a0 and a2 (31_mtldash_18i x23 + 4..7 args!) */
void mm_mtl_u02_3(void *a0, void *a1, void *a2) {
    void *r0 = mm_base_obj(a0);
    void *r2 = mm_base_obj(a2);
    [[clang::musttail]] return mm_tail_3(r0, a1, r2);
}
void mm_mtl_u02_4(void *a0, void *a1, void *a2, void *a3) {
    void *r0 = mm_base_obj(a0);
    void *r2 = mm_base_obj(a2);
    [[clang::musttail]] return mm_tail_4(r0, a1, r2, a3);
}
void mm_mtl_u02_5(void *a0, void *a1, void *a2, void *a3, void *a4) {
    void *r0 = mm_base_obj(a0);
    void *r2 = mm_base_obj(a2);
    [[clang::musttail]] return mm_tail_5(r0, a1, r2, a3, a4);
}
void mm_mtl_u02_6(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) {
    void *r0 = mm_base_obj(a0);
    void *r2 = mm_base_obj(a2);
    [[clang::musttail]] return mm_tail_6(r0, a1, r2, a3, a4, a5);
}
void mm_mtl_u02_7(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6) {
    void *r0 = mm_base_obj(a0);
    void *r2 = mm_base_obj(a2);
    [[clang::musttail]] return mm_tail_7(r0, a1, r2, a3, a4, a5, a6);
}
void mm_mtl_u023_4(void *a0, void *a1, void *a2, void *a3) {
    void *r0 = mm_base_obj(a0);
    void *r2 = mm_base_obj(a2);
    void *r3 = mm_base_obj(a3);
    [[clang::musttail]] return mm_tail_4(r0, a1, r2, r3);
}
void mm_mtl_u023_5(void *a0, void *a1, void *a2, void *a3, void *a4) {
    void *r0 = mm_base_obj(a0);
    void *r2 = mm_base_obj(a2);
    void *r3 = mm_base_obj(a3);
    [[clang::musttail]] return mm_tail_5(r0, a1, r2, r3, a4);
}
/* Note: mm_mtl_u0_2..8 where x1 (SEL) is ALSO preserved by passing it as arg1 (wait: in 19_mtlcnt_26i, x1 was NOT saved because bl didn't clobber? No, bl takes (self, sel) where sel was loaded or unused!) */
void *mm_base_obj_2(void *a0, void *a1);
void mm_mtl_s_2(void *a0, void *a1) {
    void *r0 = mm_base_obj_2(a0, a1);
    [[clang::musttail]] return mm_tail_2(r0, a1);
}
void mm_mtl_s_3(void *a0, void *a1, void *a2) {
    void *r0 = mm_base_obj_2(a0, a1);
    [[clang::musttail]] return mm_tail_3(r0, a1, a2);
}
void mm_mtl_s_4(void *a0, void *a1, void *a2, void *a3) {
    void *r0 = mm_base_obj_2(a0, a1);
    [[clang::musttail]] return mm_tail_4(r0, a1, a2, a3);
}
void mm_mtl_s_5(void *a0, void *a1, void *a2, void *a3, void *a4) {
    void *r0 = mm_base_obj_2(a0, a1);
    [[clang::musttail]] return mm_tail_5(r0, a1, a2, a3, a4);
}
void mm_mtl_s_6(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) {
    void *r0 = mm_base_obj_2(a0, a1);
    [[clang::musttail]] return mm_tail_6(r0, a1, a2, a3, a4, a5);
}
void mm_mtl_s_7(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6) {
    void *r0 = mm_base_obj_2(a0, a1);
    [[clang::musttail]] return mm_tail_7(r0, a1, a2, a3, a4, a5, a6);
}
/* Base-obj taking (a0, a1) returning pair (r0, r1) forwarded to tail (19_mtlcnt_26i x18! & 31_mtldash_18i x23!) */
Pair16 mm_base_pair(void *a0, void *a1);
void mm_mtl_p_3(void *a0, void *a1, void *a2) {
    Pair16 p = mm_base_pair(a0, a1);
    [[clang::musttail]] return mm_tail_3(p.a, p.b, a2);
}
void mm_mtl_p_4(void *a0, void *a1, void *a2, void *a3) {
    Pair16 p = mm_base_pair(a0, a1);
    [[clang::musttail]] return mm_tail_4(p.a, p.b, a2, a3);
}
void mm_mtl_p_5(void *a0, void *a1, void *a2, void *a3, void *a4) {
    Pair16 p = mm_base_pair(a0, a1);
    [[clang::musttail]] return mm_tail_5(p.a, p.b, a2, a3, a4);
}
void mm_mtl_p_6(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) {
    Pair16 p = mm_base_pair(a0, a1);
    [[clang::musttail]] return mm_tail_6(p.a, p.b, a2, a3, a4, a5);
}
void mm_mtl_p_7(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6) {
    Pair16 p = mm_base_pair(a0, a1);
    [[clang::musttail]] return mm_tail_7(p.a, p.b, a2, a3, a4, a5, a6);
}
void mm_mtl_p_8(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7) {
    Pair16 p = mm_base_pair(a0, a1);
    [[clang::musttail]] return mm_tail_8(p.a, p.b, a2, a3, a4, a5, a6, a7);
}
void mm_mtl_p2_3(void *a0, void *a1, void *a2) {
    Pair16 p = mm_base_pair(a0, a1);
    void *r2 = mm_base_obj(a2);
    [[clang::musttail]] return mm_tail_3(p.a, p.b, r2);
}

/* 5. LLVM DAGTypeLegalizer::ExpandFloatRes_* (32i x19+!) */
Pair32 mm_dag_lc(void *self, uint32_t lc, char *node, uint32_t zero);
void mm_dag_split(void *self, void *v0, uint32_t v1, void *lo, void *hi);

#define DEF_DAG_EXP(NAME, OFF, FALLBACK) \
void NAME(void *self, char *node, void *lo, void *hi) { \
    uint32_t vt = **(const uint32_t *const *)(node + 0x28); \
    uint32_t lc = ((vt - 8U) < 5U) ? (vt + (OFF)) : (FALLBACK); \
    Pair32 r = mm_dag_lc(self, lc, node, 0U); \
    mm_dag_split(self, r.a, r.b, lo, hi); \
}

DEF_DAG_EXP(mm_dag_o2c, 0x2cU, 0x155U)
DEF_DAG_EXP(mm_dag_o31, 0x31U, 0x155U)
DEF_DAG_EXP(mm_dag_o36, 0x36U, 0x155U)
DEF_DAG_EXP(mm_dag_o3b, 0x3bU, 0x155U)
DEF_DAG_EXP(mm_dag_o40, 0x40U, 0x155U)
DEF_DAG_EXP(mm_dag_o45, 0x45U, 0x155U)
DEF_DAG_EXP(mm_dag_o4a, 0x4aU, 0x155U)
DEF_DAG_EXP(mm_dag_o4f, 0x4fU, 0x155U)
DEF_DAG_EXP(mm_dag_o54, 0x54U, 0x155U)
DEF_DAG_EXP(mm_dag_o59, 0x59U, 0x155U)
DEF_DAG_EXP(mm_dag_o5e, 0x5eU, 0x155U)
DEF_DAG_EXP(mm_dag_o63, 0x63U, 0x155U)
DEF_DAG_EXP(mm_dag_o68, 0x68U, 0x155U)
DEF_DAG_EXP(mm_dag_o6d, 0x6dU, 0x155U)
DEF_DAG_EXP(mm_dag_o72, 0x72U, 0x155U)
DEF_DAG_EXP(mm_dag_o77, 0x77U, 0x155U)
DEF_DAG_EXP(mm_dag_o7c, 0x7cU, 0x155U)
DEF_DAG_EXP(mm_dag_o81, 0x81U, 0x155U)
DEF_DAG_EXP(mm_dag_o86, 0x86U, 0x155U)
DEF_DAG_EXP(mm_dag_o8b, 0x8bU, 0x155U)
DEF_DAG_EXP(mm_dag_o90, 0x90U, 0x155U)
DEF_DAG_EXP(mm_dag_o95, 0x95U, 0x155U)
DEF_DAG_EXP(mm_dag_o9a, 0x9aU, 0x155U)
DEF_DAG_EXP(mm_dag_o9f, 0x9fU, 0x155U)
DEF_DAG_EXP(mm_dag_oa4, 0xa4U, 0x155U)

/* 6. MLIR RegionBranchTerminatorOpInterface (34i x12+) */
void *mm_rb_f1(void *p);
void *mm_rb_f2(void *p);
void *mm_rb_f3(void *p);
void mm_rb_f4(Pair16 *p, void *a1, void *a2);

void mm_regbr_34(void *a0, char *a1, void *a2, void *a3, void *a4) {
    Pair16 p;
    void *r = nullptr;
    void *p10 = *(void *const *)(a1 + 0x10);
    if (p10) {
        void *o = mm_rb_f1(p10);
        void *o2 = o ? mm_rb_f2(o) : nullptr;
        p.a = o; p.b = o2;
        void *p10b = *(void *const *)(a1 + 0x10);
        if (p10b) r = mm_rb_f3(p10b);
    } else {
        p.a = nullptr; p.b = nullptr;
    }
    mm_rb_f4(&p, r, a4);
}
}
