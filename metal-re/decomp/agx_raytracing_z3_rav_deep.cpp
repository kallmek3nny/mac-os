/* Instruction-matching C++ decompilation of AGX UserPipelineFactory,
 * AGX RayTracingGPUBuilderGen1, agxsTwiddleAddressCompressed, AGX
 * IndirectRenderCommand exception stubs, Z3 2-vector / rational-vector /
 * obj_map destructors, std::vector<T>::vector(size_t), llvm::StringSwitch::Cases,
 * clang::RecursiveASTVisitor helpers, and MLIR 16-byte initProperties across
 * 26B131-arm64e.
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
struct ObjMap { char *data; uint32_t cap; };
extern void *p5_cls __attribute__((visibility("hidden")));
extern char p5_s1[] __attribute__((visibility("hidden")));
extern char p5_s2[] __attribute__((visibility("hidden")));
extern const char p5_fmt[] __attribute__((visibility("hidden")));
extern void *p5_mgr __attribute__((visibility("hidden")));

void *p5_opt(void *o);
void *p5_lookup(void *o, void *k);
void *p5_pipe_build(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7, void *s0, void *s1);
void p5_rel(void *o);
void p5_dealloc(void *p);
void p5_mpq_del(void *mgr, void *q);
void *p5_ss1(void *self, void *a1, void *a4);
void *p5_ss2(void *self, void *a, void *b);
uint32_t p5_align(void *p);
void p5_rav_tail(void *self, void *p, uint64_t sz);
bool p5_rav1(void *self, void *p);
bool p5_rav_has(void *p);
void *p5_rav_get(void *p);
bool p5_rav2(void *self, void *p);
void p5_valloc(void *self, uint64_t n);
void *p5_exc(void *cls, void *sel, void *s1, void *s2, void *z);
void p5_throw(void *e);
void p5_twiddle_tail(void *a0, void *a1, uint32_t a2, uint32_t a3, void *a4, void *a5, uint32_t a6, uint32_t a7, uint32_t s0, uint32_t s1, void *s2, void *s3, void *s4);
int p5_snprintf(char *buf, uint64_t n, const char *fmt, ...);
void p5_rt_log(void *obj, const char *buf);

/* 32i: AGX UserPipelineFactory */
void p5_agx_pipe_32(char *self) {
    char *p58 = *(char *const *)(self + 0x58);
    void *t = p5_lookup(p5_opt(*(void *const *)(self + 0x20)), *(void *const *)(self + 0x28));
    void *res = p5_pipe_build(*(void *const *)(p58 + 0x20),
        *(void *const *)(self + 0x28), *(void *const *)(self + 0x30),
        *(void *const *)(self + 0x38), t,
        *(void *const *)(self + 0x60), *(void *const *)(self + 0x68),
        nullptr, *(void *const *)(self + 0x40), *(void *const *)(self + 0x48));
    char *p50 = *(char *const *)(self + 0x50);
    char *p8 = *(char *const *)(p50 + 8);
    *(void **)(p8 + 0x28) = res;
    p5_rel(*(void *const *)(self + 0x28));
}

/* 23i: llvm::StringSwitch::Cases */
void *p5_strsw_23(void *self, void *a1, void *a2, void *a3, void *a4) {
    return p5_ss2(p5_ss2(p5_ss1(self, a1, a4), a2, a4), a3, a4);
}

/* 15i: AGX IndirectRenderCommand unsupported return nil */
void *p5_agx_exc_15(void) {
    void *sel;
    p5_throw(p5_exc(p5_cls, sel, p5_s1, p5_s2, nullptr));
    return nullptr;
}

/* 28i: Z3 obj_map::~obj_map */
void *p5_objmap_28(ObjMap *self) {
    char *d = self->data;
    if (d) {
        uint32_t n = self->cap;
        if (n) {
            char *cur = d;
            do {
                char *v = *(char *const *)(cur + 8);
                if (v) p5_dealloc(v - 8);
                cur += 0x10;
            } while (--n);
        }
        p5_dealloc(d);
        self->data = nullptr;
    }
    return self;
}

void *p5_vec_ctor_sh0(char **self, uint64_t n) {
    self[0] = nullptr; self[1] = nullptr; self[2] = nullptr;
    if (n) {
        p5_valloc(self, n);
        char *p = self[1];
        __builtin_memset(p, 0, n << 0);
        self[1] = p + (n << 0);
    }
    return self;
}
void *p5_vec_ctor_sh1(char **self, uint64_t n) {
    self[0] = nullptr; self[1] = nullptr; self[2] = nullptr;
    if (n) {
        p5_valloc(self, n);
        char *p = self[1];
        __builtin_memset(p, 0, n << 1);
        self[1] = p + (n << 1);
    }
    return self;
}
void *p5_vec_ctor_sh2(char **self, uint64_t n) {
    self[0] = nullptr; self[1] = nullptr; self[2] = nullptr;
    if (n) {
        p5_valloc(self, n);
        char *p = self[1];
        __builtin_memset(p, 0, n << 2);
        self[1] = p + (n << 2);
    }
    return self;
}
void *p5_vec_ctor_sh3(char **self, uint64_t n) {
    self[0] = nullptr; self[1] = nullptr; self[2] = nullptr;
    if (n) {
        p5_valloc(self, n);
        char *p = self[1];
        __builtin_memset(p, 0, n << 3);
        self[1] = p + (n << 3);
    }
    return self;
}
void *p5_vec_ctor_sh4(char **self, uint64_t n) {
    self[0] = nullptr; self[1] = nullptr; self[2] = nullptr;
    if (n) {
        p5_valloc(self, n);
        char *p = self[1];
        __builtin_memset(p, 0, n << 4);
        self[1] = p + (n << 4);
    }
    return self;
}
void *p5_vec_ctor_sh5(char **self, uint64_t n) {
    self[0] = nullptr; self[1] = nullptr; self[2] = nullptr;
    if (n) {
        p5_valloc(self, n);
        char *p = self[1];
        __builtin_memset(p, 0, n << 5);
        self[1] = p + (n << 5);
    }
    return self;
}
void p5_rav25_20(void *self, char *a1, uint64_t a2) { void *p = *(void *const *)(a1 + 0x20); uint64_t al = p5_align(p); p5_rav_tail(self, p, ((a2 + al + 3ULL) / al) * al); }
bool p5_rav28_20(void *self, char *a1) { if (!p5_rav1(self, *(void *const *)(a1 + 0x20))) return false; void *x = p5_rav_has(a1) ? p5_rav_get(a1) : nullptr; return p5_rav2(self, x); }
bool p5_rav28_30(void *self, char *a1) { if (!p5_rav1(self, *(void *const *)(a1 + 0x30))) return false; void *x = p5_rav_has(a1) ? p5_rav_get(a1) : nullptr; return p5_rav2(self, x); }
void *p5_z3_2v_8_0(char *self) { char *p0 = *(char *const *)(self + 0x8); if (p0) p5_dealloc(p0 - 8); char *p1 = *(char *const *)(self + 0x0); if (p1) p5_dealloc(p1 - 8); return self; }
void *p5_z3_2v_10_8(char *self) { char *p0 = *(char *const *)(self + 0x10); if (p0) p5_dealloc(p0 - 8); char *p1 = *(char *const *)(self + 0x8); if (p1) p5_dealloc(p1 - 8); return self; }
void *p5_z3_2v_18_10(char *self) { char *p0 = *(char *const *)(self + 0x18); if (p0) p5_dealloc(p0 - 8); char *p1 = *(char *const *)(self + 0x10); if (p1) p5_dealloc(p1 - 8); return self; }
void *p5_z3_2v_20_18(char *self) { char *p0 = *(char *const *)(self + 0x20); if (p0) p5_dealloc(p0 - 8); char *p1 = *(char *const *)(self + 0x18); if (p1) p5_dealloc(p1 - 8); return self; }
void *p5_z3_2v_a0_98(char *self) { char *p0 = *(char *const *)(self + 0xa0); if (p0) p5_dealloc(p0 - 8); char *p1 = *(char *const *)(self + 0x98); if (p1) p5_dealloc(p1 - 8); return self; }
void p5_twiddle_2_1(void *a0, void *a1, uint32_t a2, uint32_t a3, void *a4, void *a5, uint32_t a6, uint32_t a7, uint32_t s0, uint32_t s1, void *s2, void *s3, void *s4) {
    if (!a0 || !a1) return;
    p5_twiddle_tail(a0, a1, (a2 + 3U) >> 2, (a3 + 1U) >> 1, a4, a5, a6 >> 2, a7 >> 1, (s0 + 3U) >> 2, (s1 + 1U) >> 1, s2, s3, s4);
}
void p5_twiddle_2_2(void *a0, void *a1, uint32_t a2, uint32_t a3, void *a4, void *a5, uint32_t a6, uint32_t a7, uint32_t s0, uint32_t s1, void *s2, void *s3, void *s4) {
    if (!a0 || !a1) return;
    p5_twiddle_tail(a0, a1, (a2 + 3U) >> 2, (a3 + 3U) >> 2, a4, a5, a6 >> 2, a7 >> 2, (s0 + 3U) >> 2, (s1 + 3U) >> 2, s2, s3, s4);
}
void p5_twiddle_3_2(void *a0, void *a1, uint32_t a2, uint32_t a3, void *a4, void *a5, uint32_t a6, uint32_t a7, uint32_t s0, uint32_t s1, void *s2, void *s3, void *s4) {
    if (!a0 || !a1) return;
    p5_twiddle_tail(a0, a1, (a2 + 7U) >> 3, (a3 + 3U) >> 2, a4, a5, a6 >> 3, a7 >> 2, (s0 + 7U) >> 3, (s1 + 3U) >> 2, s2, s3, s4);
}
void p5_twiddle_3_3(void *a0, void *a1, uint32_t a2, uint32_t a3, void *a4, void *a5, uint32_t a6, uint32_t a7, uint32_t s0, uint32_t s1, void *s2, void *s3, void *s4) {
    if (!a0 || !a1) return;
    p5_twiddle_tail(a0, a1, (a2 + 7U) >> 3, (a3 + 7U) >> 3, a4, a5, a6 >> 3, a7 >> 3, (s0 + 7U) >> 3, (s1 + 7U) >> 3, s2, s3, s4);
}
void p5_agx_rt_20_30_28(char *self) {
    char buf[0x100];
    p5_snprintf(buf, 0x100ULL, p5_fmt, *(void *const *)(self + 0x20), *(const uint32_t *)(self + 0x30));
    p5_rt_log(*(void *const *)(self + 0x28), buf);
}
}
