/* Instruction-matching C++ decompilation of AGX segment-address switches
 * (pure raw 32-insn), AGX Metal4To3 conversion helpers, CompositorServices
 * Swift/C++ tail-call thunks, GPUToolsReplay GTMTLReplayObjectMap &
 * GTReplayWrapperBase ARC methods, MLIR StorageUniquer function_ref wrappers,
 * EmitObjC::createOp, and GPU::*OpHandler::kernelDAGOp across 26B131-arm64e.
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
struct SegInner {
    uint32_t pad0;
    uint32_t off1;
    uint32_t off2;
    uint32_t off3;
    uint32_t pad10;
    uint32_t off4;
    char *base;
};
struct SegWrap {
    void *f0;
    void *const *f8;
    SegInner *const *f10;
};
struct FnRefCb { void (*fn)(void *, void *); void *ctx; };
struct FnRefPair { void *arg; const FnRefCb *cb; };
struct KvPair { void *k; void *v; };

extern void *agm_nsnumber_cls __attribute__((visibility("hidden")));
void *agm_get1(void *self);
void agm_tail2(void *self, void *v);
void *agm_uniquer_call(void *a1, void *a0);
void *agm_gpu_lookup(char *a1, void *k, void *zero);
void agm_gpu_tail(void *obj, void *t, void *a2, void *a3, void *a4);
void *agm_m4_get(void *p);
void agm_m4_s1(void *obj, void *sel, void *v);
void agm_m4_s2(void *obj, void *sel, void *v);
void agm_m4_s3(void *obj, void *sel, void *v);
void *agm_retain(void *o);
void agm_release(void *o);
void agm_msg_set(void *o, void *sel, void *v);
void *agm_nsnum_1(void *cls);
void *agm_nsnum_2(void *cls, void *sel, void *a3);
void *agm_ret_ar(void *o);
void agm_map_1(void *m, void *sel, void *k);
void agm_map_2(void *m, void *sel, void *v, void *k);
void *agm_new(uint64_t sz);
void agm_del(void *p);
void agm_op_ctor(void *obj, void *a0, void *a1);
void agm_map_ins(char *map, void *k, KvPair *kv __attribute__((noescape)));

/* 32i PURE RAW: AGX::Segment... 5-way segment address switch */
void *agm_agx_seg_32(const SegWrap *self, const int *kind) {
    int k = *kind;
    if (k == 0) return *self->f8;
    const SegInner *in = *self->f10;
    switch (k) {
        case 1: return in->base + in->off1;
        case 2: return in->base + in->off2;
        case 3: return in->base + in->off3;
        case 4: return in->base + in->off4;
        default: return nullptr;
    }
}

/* 15i: CompositorServices_MetalBinaryArchive get+tail2 thunk */
void agm_compserv_15(void *self) { agm_tail2(self, agm_get1(self)); }

/* 20i: llvm::function_ref<StorageUniquer...> callback wrapper */
void *agm_fnref_20(const FnRefPair *pair, void *a1) {
    void *res = agm_uniquer_call(a1, pair->arg);
    const FnRefCb *cb = pair->cb;
    if (cb->fn) cb->fn(cb->ctx, res);
    return res;
}

void agm_gtmap22_8(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x8);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_10(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x10);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_18(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x18);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_20(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x20);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_28(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x28);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_30(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x30);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_38(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x38);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_40(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x40);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_48(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x48);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_50(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x50);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_58(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x58);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_60(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x60);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_68(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x68);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_70(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x70);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_78(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x78);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_80(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x80);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_88(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x88);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_90(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x90);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_98(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x98);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_b0(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xb0);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_b8(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xb8);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_c0(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xc0);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_c8(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xc8);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_d0(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xd0);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_d8(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xd8);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_e0(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xe0);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_e8(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xe8);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_f0(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xf0);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_110(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x110);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_118(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x118);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_120(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x120);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_128(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x128);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_138(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x138);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_148(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x148);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_150(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x150);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_158(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x158);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_160(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x160);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_168(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x168);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_170(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x170);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_178(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x178);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_180(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x180);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_188(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x188);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_190(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x190);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_198(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x198);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_1a0(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1a0);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_1a8(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1a8);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_1b0(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1b0);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_1b8(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1b8);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_1c8(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1c8);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_1d8(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1d8);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_1e0(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1e0);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_1e8(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1e8);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_1f0(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1f0);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_1f8(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1f8);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap22_208(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x208);
    void *k = agm_ret_ar(agm_nsnum_1(cls));
    agm_map_1(m, sel, k);
    agm_release(k);
}
void agm_gtmap32_8(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x8);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_10(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x10);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_18(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x18);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_28(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x28);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_30(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x30);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_38(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x38);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_40(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x40);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_48(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x48);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_50(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x50);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_58(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x58);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_60(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x60);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_68(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x68);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_70(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x70);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_78(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x78);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_80(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x80);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_90(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x90);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_98(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x98);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_a8(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xa8);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_b0(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xb0);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_b8(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xb8);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_c0(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xc0);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_c8(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xc8);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_d0(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xd0);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_d8(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xd8);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_e0(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xe0);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_e8(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xe8);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_f0(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0xf0);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_110(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x110);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_128(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x128);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_130(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x130);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_138(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x138);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_148(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x148);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_150(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x150);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_160(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x160);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_168(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x168);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_170(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x170);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_178(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x178);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_180(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x180);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_188(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x188);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_190(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x190);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_198(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x198);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_1a0(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1a0);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_1b0(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1b0);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_1b8(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1b8);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_1c0(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1c0);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_1c8(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1c8);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_1d0(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1d0);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_1d8(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1d8);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_1e0(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1e0);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_1e8(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1e8);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_1f0(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1f0);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_1f8(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x1f8);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtmap32_200(char *self, void *unused_sel, void *a2, void *a3) {
    (void)unused_sel; void *sel;
    void *cls = agm_nsnumber_cls;
    void *m = *(void *const *)(self + 0x200);
    void *v = agm_retain(a2);
    void *k = agm_ret_ar(agm_nsnum_2(cls, sel, a3));
    agm_map_2(m, sel, v, k);
    agm_release(v);
    agm_release(k);
}
void agm_gtwrap25_8_10(char *self, void *unused_sel, void *a2) {
    (void)unused_sel; void *sel;
    void *p0 = *(void *const *)(self + 0x8);
    void *v = agm_retain(a2);
    agm_msg_set(p0, sel, v);
    agm_msg_set(*(void *const *)(self + 0x10), sel, v);
    agm_release(v);
}
void agm_m4to3_20(char *self, void *a1, void *a2, void *a3) {
    void *sel;
    agm_m4_s1(agm_m4_get(*(void *const *)(self + 0x20)), sel, a1);
    agm_m4_s2(agm_m4_get(*(void *const *)(self + 0x20)), sel, a2);
    agm_m4_s3(agm_m4_get(*(void *const *)(self + 0x20)), sel, a3);
}
void agm_gpu28_18_48_18_50(char *self, char *a1, void *a2, void *a3, void *a4) {
    char *p0 = *(char *const *)(self + 0x18);
    char *p1 = *(char *const *)(p0 + 0x48);
    void *t = agm_gpu_lookup(a1, *(void *const *)(p1 + 0x18), nullptr);
    agm_gpu_tail(*(void *const *)(a1 + 0x50), t, a2, a3, a4);
}
void agm_emit35_18_b0(char *self, void *a1) {
    void *p = agm_new(0x18ULL);
    agm_op_ctor(p, self, a1);
    KvPair kv = { a1, p };
    agm_map_ins(self + 0xb0, a1, &kv);
    if (kv.v) agm_del(kv.v);
}
}
