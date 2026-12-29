/* Instruction-matching C++ decompilation of high-frequency short and medium
 * ARM64e routines across 26B131-arm64e AGX GPU drivers, MetalTools,
 * GPUToolsReplay, MetalPerformanceShadersGraph, CompositorServices,
 * ShaderGraph, libLLVM-32023, and libsrc2module: conditional-free thunks,
 * Swift/C++ metadata-pair and function-pointer tail-calls, Z3 sbuffer &
 * offset-vector destructors, AGX segment/factory/exception helpers,
 * GTMTLReplayObjectMap ARC lookups (26i/47i), GTReplayMTLFX forwarders,
 * two-step MLIR verifiers, and two-part member+self clear/destroy wrappers.
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
struct PtrPair { void *a; void *b; };
struct LogRes { uint8_t ok; };
extern char sm_ga[] __attribute__((visibility("hidden")));
extern char sm_gb[] __attribute__((visibility("hidden")));
extern void *sm_cls __attribute__((visibility("hidden")));
__attribute__((visibility("hidden"))) void sm_fn(void);

void sm_free(void *p);
void sm_t3(void *a, void *b, void (*f)(void));
void sm_t4(void *a, void *b, void *c, void (*f)(void));
void sm_agx_f1(void *p0, void *p1, void *a2, void *p3, void *a1);
void sm_agx_f2(void *p);
LogRes sm_l1(void *p);
LogRes sm_l2(void *p);
void *sm_exc(void *cls, void *sel, void *s1, void *s2, void *z);
void sm_throw(void *e);
void *sm_nsnum(void *cls);
void *sm_nsnum_u64(void *cls, void *sel, void *k);
void *sm_ret_ar(void *o);
void *sm_map_get(void *m, void *sel, void *k);
void *sm_map_entry(void *m, void *sel, void *k);
void sm_rel(void *o);
void sm_log_miss(void *k, void *e);
void *sm_autorel(void *o);
void sm_msg2(void *o, void *sel, void *v);
void sm_sub1(void *p);
void sm_sub2(void *p);
void sm_log3(void *o, void *sel, void *a);
void *sm_base(void *o);
void *sm_get_meta(void *g);

/* 4i: null-checked free thunk */
void sm_if_free_4(void *unused, void *p) { (void)unused; if (p) sm_free(p); }
/* 4i: { &global, nullptr } metadata pair */
PtrPair sm_pair_4(void) { return { sm_ga, nullptr }; }
/* 9i: 2-global + PAC fnptr tail call */
void sm_cs_9(void) { sm_t3(sm_ga, sm_gb, &sm_fn); }
/* 9i: metadata accessor pair */
PtrPair sm_cs_pair_9(void) { return { sm_get_meta(sm_ga), nullptr }; }
/* 10i: ShaderGraph 3-global + PAC fnptr tail call */
void sm_sg_10(void) { sm_t4(sm_ga, sm_gb + 0x10, sm_gb, &sm_fn); }
/* 15i: 2-step MLIR LogicalResult verifier */
bool sm_anec_15(void *op) {
    if (__builtin_expect((sm_l1(op).ok & 1U), 1)) return (bool)(sm_l2(op).ok & 1U);
    return false;
}
/* 17i: AGX unsupported exception throw */
void sm_agx_17(void) { void *sel; sm_throw(sm_exc(sm_cls, sel, sm_ga, sm_gb, nullptr)); }
/* 21i: MTLTools log + base-object forward */
void sm_tools_21(void *self, void *unused_sel, void *a2) {
    (void)unused_sel; void *sel;
    sm_log3(self, sel, a2);
    void *b0 = sm_base(self);
    void *b1 = sm_base(a2);
    sm_msg2(b0, sel, b1);
}
/* 8i PURE RAW: AGX::Segment 2-way pointer lookup */
void *sm_agx_8(char *self, const int *k) {
    void **arr = (void **)(self + 8);
    uint64_t idx = (*k == 0) ? 0ULL : 1ULL;
    return *(void **)arr[idx];
}

void *sm_sbuf15_10(char **self) {
    char *p = *self;
    if (p != (char *)self + 0x10 && p != nullptr) sm_free(p);
    return self;
}
void *sm_idgen14_8(char *self) {
    char *p = *(char *const *)(self + 0x8);
    if (p) sm_free(p - 8);
    return self;
}
void *sm_idgen14_10(char *self) {
    char *p = *(char *const *)(self + 0x10);
    if (p) sm_free(p - 8);
    return self;
}
void *sm_idgen14_18(char *self) {
    char *p = *(char *const *)(self + 0x18);
    if (p) sm_free(p - 8);
    return self;
}
void *sm_idgen14_20(char *self) {
    char *p = *(char *const *)(self + 0x20);
    if (p) sm_free(p - 8);
    return self;
}
void sm_bpi15_18(char *self) {
    sm_sub1(self + 0x18);
    sm_sub2(self);
}
void sm_bpi15_20(char *self) {
    sm_sub1(self + 0x20);
    sm_sub2(self);
}
void sm_bpi15_28(char *self) {
    sm_sub1(self + 0x28);
    sm_sub2(self);
}
void sm_bpi15_30(char *self) {
    sm_sub1(self + 0x30);
    sm_sub2(self);
}
void sm_bpi15_38(char *self) {
    sm_sub1(self + 0x38);
    sm_sub2(self);
}
void sm_bpi15_40(char *self) {
    sm_sub1(self + 0x40);
    sm_sub2(self);
}
void *sm_gt26_10(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m = *(void *const *)(self + 0x10);
    void *k = sm_ret_ar(sm_nsnum(cls));
    void *v = sm_ret_ar(sm_map_get(m, sel, k));
    sm_rel(k);
    return sm_autorel(v);
}
void *sm_gt26_28(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m = *(void *const *)(self + 0x28);
    void *k = sm_ret_ar(sm_nsnum(cls));
    void *v = sm_ret_ar(sm_map_get(m, sel, k));
    sm_rel(k);
    return sm_autorel(v);
}
void *sm_gt26_30(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m = *(void *const *)(self + 0x30);
    void *k = sm_ret_ar(sm_nsnum(cls));
    void *v = sm_ret_ar(sm_map_get(m, sel, k));
    sm_rel(k);
    return sm_autorel(v);
}
void *sm_gt26_38(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m = *(void *const *)(self + 0x38);
    void *k = sm_ret_ar(sm_nsnum(cls));
    void *v = sm_ret_ar(sm_map_get(m, sel, k));
    sm_rel(k);
    return sm_autorel(v);
}
void *sm_gt26_68(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m = *(void *const *)(self + 0x68);
    void *k = sm_ret_ar(sm_nsnum(cls));
    void *v = sm_ret_ar(sm_map_get(m, sel, k));
    sm_rel(k);
    return sm_autorel(v);
}
void *sm_gt26_a8(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m = *(void *const *)(self + 0xa8);
    void *k = sm_ret_ar(sm_nsnum(cls));
    void *v = sm_ret_ar(sm_map_get(m, sel, k));
    sm_rel(k);
    return sm_autorel(v);
}
void *sm_gt26_f8(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m = *(void *const *)(self + 0xf8);
    void *k = sm_ret_ar(sm_nsnum(cls));
    void *v = sm_ret_ar(sm_map_get(m, sel, k));
    sm_rel(k);
    return sm_autorel(v);
}
void *sm_gt26_120(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m = *(void *const *)(self + 0x120);
    void *k = sm_ret_ar(sm_nsnum(cls));
    void *v = sm_ret_ar(sm_map_get(m, sel, k));
    sm_rel(k);
    return sm_autorel(v);
}
void *sm_gt26_130(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m = *(void *const *)(self + 0x130);
    void *k = sm_ret_ar(sm_nsnum(cls));
    void *v = sm_ret_ar(sm_map_get(m, sel, k));
    sm_rel(k);
    return sm_autorel(v);
}
void *sm_gt26_158(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m = *(void *const *)(self + 0x158);
    void *k = sm_ret_ar(sm_nsnum(cls));
    void *v = sm_ret_ar(sm_map_get(m, sel, k));
    sm_rel(k);
    return sm_autorel(v);
}
void *sm_gt26_190(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m = *(void *const *)(self + 0x190);
    void *k = sm_ret_ar(sm_nsnum(cls));
    void *v = sm_ret_ar(sm_map_get(m, sel, k));
    sm_rel(k);
    return sm_autorel(v);
}
void *sm_gt26_198(char *self, void *unused_sel) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m = *(void *const *)(self + 0x198);
    void *k = sm_ret_ar(sm_nsnum(cls));
    void *v = sm_ret_ar(sm_map_get(m, sel, k));
    sm_rel(k);
    return sm_autorel(v);
}
void *sm_gt47_8_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x8);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_20_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x20);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_40_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x40);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_48_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x48);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_50_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x50);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_58_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x58);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_70_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x70);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_78_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x78);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_80_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x80);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_88_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x88);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_90_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x90);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_98_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x98);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_b0_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0xb0);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_b8_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0xb8);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_c0_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0xc0);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_c8_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0xc8);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_d0_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0xd0);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_d8_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0xd8);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_e0_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0xe0);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_e8_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0xe8);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_f0_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0xf0);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_f8_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0xf8);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_110_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x110);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_118_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x118);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_128_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x128);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_138_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x138);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_148_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x148);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_150_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x150);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_168_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x168);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_170_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x170);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_178_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x178);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_180_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x180);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_188_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x188);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_1a0_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x1a0);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_1a8_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x1a8);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_1b0_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x1b0);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_1c0_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x1c0);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_1c8_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x1c8);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_1d0_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x1d0);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_1d8_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x1d8);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_1e0_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x1e0);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_1e8_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x1e8);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_1f0_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x1f0);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_1f8_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x1f8);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void *sm_gt47_200_208(char *self, void *unused_sel, void *key) {
    (void)unused_sel; void *sel;
    void *cls = sm_cls;
    void *m0 = *(void *const *)(self + 0x200);
    void *k0 = sm_ret_ar(sm_nsnum_u64(cls, sel, key));
    void *v = sm_ret_ar(sm_map_get(m0, sel, k0));
    sm_rel(k0);
    if (!v) {
        void *m1 = *(void *const *)(self + 0x208);
        void *k1 = sm_ret_ar(sm_nsnum_u64(sm_cls, sel, key));
        void *e = sm_map_entry(m1, sel, k1);
        sm_rel(k1);
        sm_log_miss(key, e);
    }
    return sm_autorel(v);
}
void sm_gtfx17_8_10(char *self, void *unused_sel, void *a2) {
    (void)unused_sel; void *sel;
    sm_msg2(*(void *const *)(self + 0x8), sel, a2);
    sm_msg2(*(void *const *)(self + 0x10), sel, a2);
}
void sm_agx19_28_30_40_38(char *self, void *a1, void *a2) {
    sm_agx_f1(*(void *const *)(self + 0x28), *(void *const *)(self + 0x30), a2, self + 0x40, a1);
    sm_agx_f2(**(void *const *const *)(self + 0x38));
}
}
