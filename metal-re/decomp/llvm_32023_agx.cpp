/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * libLLVM-32023.dylib (Apple's Metal 3 GPU LLVM/AGX compiler backend:
 * llvm::DomTreeUpdater::hasPendingUpdates, llvm::agxclauseanalyzer::InstrStream::
 * getSizeInPhysInstrs, llvm::RegionBase ctor, llvm::PassManager move ctor,
 * llvm::AnalysisManager default ctor, llvm::AGX::CompileRequest::getMaybeLoggingStream,
 * llvm::AGX::AGXCompiler move ctor, llvm::DirectedGraph::end, llvm::DominatorTreeBase::roots,
 * llvm::GenericCycle::children, llvm::DGNode::front, llvm::mca::CustomBehaviour,
 * CycleInfoWrapperPass::getAnalysisUsage, and pure-raw LLVM/AGX accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

struct AGXClause { uint64_t pad0; void **beg; void **end; };
struct AGXInstrStream { uint64_t pad0; AGXClause **beg; AGXClause **end; };

size_t l3_agx_clause_stream_phys_size(const AGXInstrStream *self) {
    AGXClause **it = self->beg;
    AGXClause **end = self->end;
    if (it == end) return 0;
    size_t total = 0;
    do {
        AGXClause *c = *it++;
        total += (size_t)(c->end - c->beg);
    } while (it != end);
    return total;
}

struct DomTreeUpdater {
    uint64_t pad00;
    uint32_t numUpdates;
    uint8_t pad0c[0x104];
    size_t appliedDT;
    size_t appliedPDT;
    void *dt;
    void *pdt;
};

bool l3_domtree_has_pending_updates(const DomTreeUpdater *self) {
    if (self->dt) {
        uint32_t n = self->numUpdates;
        if (self->appliedDT != n) return true;
    }
    if (self->pdt) {
        uint32_t n = self->numUpdates;
        return self->appliedPDT != n;
    }
    return false;
}

void *l3_deref_deref_0(void *const *const *p) { return **p; }
void *l3_deref_18_0(const char *p) { return **(void *const *const *)(p + 0x18); }

void l3_unique_ptr_move(void **dst, void **src) {
    void *v = *src;
    *src = nullptr;
    *dst = v;
}

struct AnalysisMgrHead {
    uint64_t a0, a1; uint32_t a2, pad0;
    uint64_t b0, b1; uint32_t b2, pad1;
    uint64_t c0, c1; uint32_t c2;
};
void l3_analysis_mgr_ctor(AnalysisMgrHead *self) {
    self->a0 = 0; self->a1 = 0; self->a2 = 0;
    self->b0 = 0; self->b1 = 0; self->b2 = 0;
    self->c0 = 0; self->c1 = 0; self->c2 = 0;
}

struct PtrCount { void **ptr; uint32_t count; };
void **l3_dg_end(const PtrCount *self) { return self->ptr + self->count; }

struct Pair64 { uint64_t a; uint64_t b; };
Pair64 l3_pair_20(const char *p) {
    return { *(const uint64_t *)(p + 0x20), *(const uint64_t *)(p + 0x28) };
}
Pair64 l3_ret_pair_0(void) { return { 0, 0 }; }

struct PtrRange { void **beg; void **end; };
PtrRange l3_domtree_roots(const PtrCount *self) {
    return { self->ptr, self->ptr + self->count };
}

struct Vec3 { uint64_t a, b, c; };
void l3_pass_mgr_move(Vec3 *dst, Vec3 *src) {
    dst->a = 0; dst->b = 0; dst->c = 0;
    uint64_t a = src->a, b = src->b;
    dst->a = a; dst->b = b;
    dst->c = src->c;
    src->a = 0; src->b = 0; src->c = 0;
}
Vec3 l3_ret_vec3_0(void) { return { 0, 0, 0 }; }

void l3_analysis_usage_preserves_all_a0(void *self, char *au) {
    (void)self;
    au[0xa0] = 1;
}

struct RegionBaseObj {
    uint64_t entryTag; /* +0x00 */
    void *parent;      /* +0x08 */
    void *ri;          /* +0x10 */
    void *dt;          /* +0x18 */
    void *exitBB;      /* +0x20 */
    uint64_t f28;      /* +0x28 */
    uint64_t f30;      /* +0x30 */
    uint64_t f38;      /* +0x38 */
    uint64_t *f40;     /* +0x40 */
    uint64_t f48;      /* +0x48 */
    uint64_t f50;      /* +0x50 */
};
void l3_region_base_ctor(RegionBaseObj *self, uint64_t entry, void *exitBB, void *ri, void *dt, void *parent) {
    self->entryTag = entry | 4ULL;
    self->parent = parent;
    self->ri = ri;
    self->dt = dt;
    self->exitBB = exitBB;
    self->f28 = 0;
    self->f30 = 0;
    self->f38 = 0;
    self->f50 = 0;
    self->f48 = 0;
    self->f40 = &self->f48;
}

char *l3_add_x0_10(char *p) { return p + 0x10; }
char *l3_add_x0_110(char *p) { return p + 0x110; }
char *l3_add_x0_18(char *p) { return p + 0x18; }
char *l3_add_x0_20(char *p) { return p + 0x20; }
char *l3_add_x0_28(char *p) { return p + 0x28; }
char *l3_add_x0_30(char *p) { return p + 0x30; }
char *l3_add_x0_38(char *p) { return p + 0x38; }
char *l3_add_x0_48(char *p) { return p + 0x48; }
char *l3_add_x0_8(char *p) { return p + 0x8; }
char *l3_add_x0_98(char *p) { return p + 0x98; }
char *l3_add_x0_c0(char *p) { return p + 0xc0; }
uint16_t l3_get_ldrh_w0_18(const char *p) { return *(const uint16_t *)(p + 0x18); }
uint16_t l3_get_ldrh_w0_2(const char *p) { return *(const uint16_t *)(p + 0x2); }
uint16_t l3_get_ldrh_w0_34(const char *p) { return *(const uint16_t *)(p + 0x34); }
uint32_t l3_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t l3_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t l3_const_w0_14(void) { return (uint32_t)20LL; }
uint32_t l3_const_w0_2(void) { return (uint32_t)2LL; }
uint32_t l3_const_w0_3(void) { return (uint32_t)3LL; }
uint32_t l3_const_w0_3c(void) { return (uint32_t)60LL; }
uint32_t l3_const_w0_3f(void) { return (uint32_t)63LL; }
uint32_t l3_const_w0_40(void) { return (uint32_t)64LL; }
uint32_t l3_const_w0_400(void) { return (uint32_t)1024LL; }
uint32_t l3_const_w0_5(void) { return (uint32_t)5LL; }
uint32_t l3_const_w0_52(void) { return (uint32_t)82LL; }
uint32_t l3_const_w0_72(void) { return (uint32_t)114LL; }
uint32_t l3_const_w0_7e(void) { return (uint32_t)126LL; }
uint32_t l3_const_w0_8(void) { return (uint32_t)8LL; }
uint32_t l3_const_w0_m1(void) { return (uint32_t)-1LL; }
uint32_t l3_get_ldr_w0_0(const char *p) { return *(const uint32_t *)(p + 0x0); }
uint32_t l3_get_ldr_w0_10(const char *p) { return *(const uint32_t *)(p + 0x10); }
uint32_t l3_get_ldr_w0_14(const char *p) { return *(const uint32_t *)(p + 0x14); }
uint32_t l3_get_ldr_w0_178(const char *p) { return *(const uint32_t *)(p + 0x178); }
uint32_t l3_get_ldr_w0_18(const char *p) { return *(const uint32_t *)(p + 0x18); }
uint32_t l3_get_ldr_w0_1c(const char *p) { return *(const uint32_t *)(p + 0x1c); }
uint32_t l3_get_ldr_w0_20(const char *p) { return *(const uint32_t *)(p + 0x20); }
uint32_t l3_get_ldr_w0_220(const char *p) { return *(const uint32_t *)(p + 0x220); }
uint32_t l3_get_ldr_w0_224(const char *p) { return *(const uint32_t *)(p + 0x224); }
uint32_t l3_get_ldr_w0_228(const char *p) { return *(const uint32_t *)(p + 0x228); }
uint32_t l3_get_ldr_w0_30(const char *p) { return *(const uint32_t *)(p + 0x30); }
uint32_t l3_get_ldr_w0_34(const char *p) { return *(const uint32_t *)(p + 0x34); }
uint32_t l3_get_ldr_w0_4(const char *p) { return *(const uint32_t *)(p + 0x4); }
uint32_t l3_get_ldr_w0_48(const char *p) { return *(const uint32_t *)(p + 0x48); }
uint32_t l3_get_ldr_w0_4c(const char *p) { return *(const uint32_t *)(p + 0x4c); }
uint32_t l3_get_ldr_w0_50(const char *p) { return *(const uint32_t *)(p + 0x50); }
uint32_t l3_get_ldr_w0_54(const char *p) { return *(const uint32_t *)(p + 0x54); }
uint32_t l3_get_ldr_w0_58(const char *p) { return *(const uint32_t *)(p + 0x58); }
uint32_t l3_get_ldr_w0_5c(const char *p) { return *(const uint32_t *)(p + 0x5c); }
uint32_t l3_get_ldr_w0_60(const char *p) { return *(const uint32_t *)(p + 0x60); }
uint32_t l3_get_ldr_w0_70(const char *p) { return *(const uint32_t *)(p + 0x70); }
uint32_t l3_get_ldr_w0_74(const char *p) { return *(const uint32_t *)(p + 0x74); }
uint32_t l3_get_ldr_w0_8(const char *p) { return *(const uint32_t *)(p + 0x8); }
uint32_t l3_get_ldr_w0_c(const char *p) { return *(const uint32_t *)(p + 0xc); }
uint32_t l3_id_w0(void *a, uint32_t b) { (void)a; return b; }
uint64_t l3_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t l3_const_x0_m1(void) { return (uint64_t)-1LL; }
uint64_t l3_const_x0_m1000(void) { return (uint64_t)-4096LL; }
uint64_t l3_const_x0_m2000(void) { return (uint64_t)-8192LL; }
uint64_t l3_get_ldr_x0_0(const char *p) { return *(const uint64_t *)(p + 0x0); }
uint64_t l3_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t l3_get_ldr_x0_148(const char *p) { return *(const uint64_t *)(p + 0x148); }
uint64_t l3_get_ldr_x0_18(const char *p) { return *(const uint64_t *)(p + 0x18); }
uint64_t l3_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t l3_get_ldr_x0_28(const char *p) { return *(const uint64_t *)(p + 0x28); }
uint64_t l3_get_ldr_x0_30(const char *p) { return *(const uint64_t *)(p + 0x30); }
uint64_t l3_get_ldr_x0_38(const char *p) { return *(const uint64_t *)(p + 0x38); }
uint64_t l3_get_ldr_x0_40(const char *p) { return *(const uint64_t *)(p + 0x40); }
uint64_t l3_get_ldr_x0_48(const char *p) { return *(const uint64_t *)(p + 0x48); }
uint64_t l3_get_ldr_x0_50(const char *p) { return *(const uint64_t *)(p + 0x50); }
uint64_t l3_get_ldr_x0_58(const char *p) { return *(const uint64_t *)(p + 0x58); }
uint64_t l3_get_ldr_x0_60(const char *p) { return *(const uint64_t *)(p + 0x60); }
uint64_t l3_get_ldr_x0_68(const char *p) { return *(const uint64_t *)(p + 0x68); }
uint64_t l3_get_ldr_x0_70(const char *p) { return *(const uint64_t *)(p + 0x70); }
uint64_t l3_get_ldr_x0_8(const char *p) { return *(const uint64_t *)(p + 0x8); }
uint64_t l3_get_ldr_x0_80(const char *p) { return *(const uint64_t *)(p + 0x80); }
uint64_t l3_get_ldr_x0_90(const char *p) { return *(const uint64_t *)(p + 0x90); }
uint64_t l3_get_ldr_x0_98(const char *p) { return *(const uint64_t *)(p + 0x98); }
uint64_t l3_get_ldr_x0_f0(const char *p) { return *(const uint64_t *)(p + 0xf0); }
uint64_t l3_id_x0(void *a, uint64_t b) { (void)a; return b; }
uint8_t l3_get_ldrb_w0_0(const char *p) { return *(const uint8_t *)(p + 0x0); }
uint8_t l3_get_ldrb_w0_10(const char *p) { return *(const uint8_t *)(p + 0x10); }
uint8_t l3_get_ldrb_w0_11(const char *p) { return *(const uint8_t *)(p + 0x11); }
uint8_t l3_get_ldrb_w0_12(const char *p) { return *(const uint8_t *)(p + 0x12); }
uint8_t l3_get_ldrb_w0_20(const char *p) { return *(const uint8_t *)(p + 0x20); }
uint8_t l3_get_ldrb_w0_24c(const char *p) { return *(const uint8_t *)(p + 0x24c); }
uint8_t l3_get_ldrb_w0_24d(const char *p) { return *(const uint8_t *)(p + 0x24d); }
uint8_t l3_get_ldrb_w0_28(const char *p) { return *(const uint8_t *)(p + 0x28); }
uint8_t l3_get_ldrb_w0_59(const char *p) { return *(const uint8_t *)(p + 0x59); }
uint8_t l3_get_ldrb_w0_a91(const char *p) { return *(const uint8_t *)(p + 0xa91); }
void l3_set_str_w1_0(char *p, uint32_t v) { *(uint32_t *)(p + 0x0) = v; }
void l3_set_str_w1_10(char *p, uint32_t v) { *(uint32_t *)(p + 0x10) = v; }
void l3_set_str_w1_228(char *p, uint32_t v) { *(uint32_t *)(p + 0x228) = v; }
void l3_set_str_w1_390(char *p, uint32_t v) { *(uint32_t *)(p + 0x390) = v; }
void l3_set_str_w1_4(char *p, uint32_t v) { *(uint32_t *)(p + 0x4) = v; }
void l3_set_str_w1_64(char *p, uint32_t v) { *(uint32_t *)(p + 0x64) = v; }
void l3_set_str_w1_8(char *p, uint32_t v) { *(uint32_t *)(p + 0x8) = v; }
void l3_set_str_w1_9c(char *p, uint32_t v) { *(uint32_t *)(p + 0x9c) = v; }
void l3_set_str_w1_c(char *p, uint32_t v) { *(uint32_t *)(p + 0xc) = v; }
void l3_set_str_x1_0(char *p, uint64_t v) { *(uint64_t *)(p + 0x0) = v; }
void l3_set_str_x1_128(char *p, uint64_t v) { *(uint64_t *)(p + 0x128) = v; }
void l3_set_str_x1_18(char *p, uint64_t v) { *(uint64_t *)(p + 0x18) = v; }
void l3_set_str_x1_20(char *p, uint64_t v) { *(uint64_t *)(p + 0x20) = v; }
void l3_set_str_x1_28(char *p, uint64_t v) { *(uint64_t *)(p + 0x28) = v; }
void l3_set_str_x1_30(char *p, uint64_t v) { *(uint64_t *)(p + 0x30) = v; }
void l3_set_str_x1_38(char *p, uint64_t v) { *(uint64_t *)(p + 0x38) = v; }
void l3_set_str_x1_398(char *p, uint64_t v) { *(uint64_t *)(p + 0x398) = v; }
void l3_set_str_x1_58(char *p, uint64_t v) { *(uint64_t *)(p + 0x58) = v; }
void l3_set_str_x1_8(char *p, uint64_t v) { *(uint64_t *)(p + 0x8) = v; }
void l3_set_str_x1_a70(char *p, uint64_t v) { *(uint64_t *)(p + 0xa70) = v; }
void l3_set_str_x1_c0(char *p, uint64_t v) { *(uint64_t *)(p + 0xc0) = v; }
void l3_set_str_x1_d0(char *p, uint64_t v) { *(uint64_t *)(p + 0xd0) = v; }
void l3_set_strb_w1_0(char *p, uint8_t v) { *(uint8_t *)(p + 0x0) = v; }
void l3_set_strb_w1_131(char *p, uint8_t v) { *(uint8_t *)(p + 0x131) = v; }
void l3_set_strb_w1_2(char *p, uint8_t v) { *(uint8_t *)(p + 0x2) = v; }
void l3_set_strb_w1_7c0(char *p, uint8_t v) { *(uint8_t *)(p + 0x7c0) = v; }
void l3_zero_str_wzr_0(char *p) { *(uint32_t *)(p + 0x0) = 0; }
void l3_zero_str_wzr_10(char *p) { *(uint32_t *)(p + 0x10) = 0; }
void l3_zero_str_wzr_1b0(char *p) { *(uint32_t *)(p + 0x1b0) = 0; }
void l3_zero_str_wzr_20(char *p) { *(uint32_t *)(p + 0x20) = 0; }
void l3_zero_str_wzr_8(char *p) { *(uint32_t *)(p + 0x8) = 0; }
void l3_zero_str_xzr_0(char *p) { *(uint64_t *)(p + 0x0) = 0; }
void l3_zero_str_xzr_398(char *p) { *(uint64_t *)(p + 0x398) = 0; }
void l3_zero_str_xzr_8(char *p) { *(uint64_t *)(p + 0x8) = 0; }
void l3_zero_strb_wzr_0(char *p) { *(uint8_t *)(p + 0x0) = 0; }
void l3_zero_strb_wzr_130(char *p) { *(uint8_t *)(p + 0x130) = 0; }
void l3_zero_strb_wzr_5e(char *p) { *(uint8_t *)(p + 0x5e) = 0; }
}
