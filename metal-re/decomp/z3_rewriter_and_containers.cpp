/* Instruction-matching C++ decompilation of Z3 rewriter_tpl::process_var<false>,
 * rewriter_tpl::operator(), obj_map::~obj_map, and vector<pair<u32, rational>>::~vector
 * in 26B131-arm64e MetalPerformanceShadersGraph.
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
struct Expr {
    uint32_t id;
    uint16_t kind;
    uint16_t pad06;
    uint32_t refc;
    uint32_t pad0c;
    uint32_t var_idx;
    uint8_t pad14[10];
    uint8_t flags1e;
};
struct Frame { uint64_t a; uint32_t flags; uint32_t pad; };
struct ObjRef { Expr *p; void *mgr; };
struct Rew {
    uint64_t pad00;
    void *mgr;
    uint8_t mode;
    uint8_t pad11[7];
    uint64_t *lim_ptr;
    uint64_t lim_val;
    Frame *fstack;
    void *mgr_30;
    Expr **res_vec;
    uint64_t pad40[2];
    void *mgr_50;
    Expr **proof_vec;
    uint64_t pad60[5];
    char *stk_88;
    uint64_t pad90[2];
    Expr **bindings;
    char sh_base[0x168];
    uint32_t *deltas;
};

void z3_expand_res(Expr ***vec);
Expr *z3_cache_find(void *cache, Expr *e, uint32_t delta);
void z3_shift(void *sh, Expr *e, uint32_t a2, uint32_t delta, uint32_t a4, ObjRef *out);
void z3_push_res(void *mgr30_vec, Expr *e);
void z3_cache_ins(Rew *self, Expr *e, uint32_t delta, Expr *val);
void z3_objref_dtor(ObjRef *r);
void z3_del_node(void *mgr, Expr *n);
void z3_rew_reset(Rew *self);
void z3_rew_main_1(Rew *self, void *a1, void *a2, void *a3);
void z3_rew_main_0(Rew *self, void *a1, void *a2, void *a3);

static inline void z3_vec_push_expr(Expr ***vp, Expr *e) {
    Expr **v = *vp;
    if (!v || *((const uint32_t *)v - 1) == *((const uint32_t *)v - 2)) {
        z3_expand_res(vp);
        v = *vp;
    }
    uint32_t sz = *((uint32_t *)v - 1);
    v[sz] = e;
    *((uint32_t *)v - 1) = sz + 1U;
}

/* 123i (-O3): rewriter_tpl<Cfg>::process_var<false>(var*) */
void z3_rew_process_var0(Rew *self, Expr *v) {
    Expr **b = self->bindings;
    if (b) {
        uint32_t vidx = v->var_idx;
        uint32_t n = *((const uint32_t *)b - 1);
        if (vidx < n) {
            uint32_t slot = n - 1U - vidx;
            Expr *val = b[slot];
            if (val) {
                if (val->kind != 0 || !(val->flags1e & 1U)) {
                    uint32_t delta = n - self->deltas[slot];
                    if (delta != 0U) {
                        Expr *cached = z3_cache_find((void *)self->lim_val, val, delta);
                        if (cached) {
                            ++cached->refc;
                            z3_vec_push_expr(&self->res_vec, cached);
                        } else {
                            ObjRef tmp = { nullptr, self->mgr };
                            z3_shift(&self->sh_base[0], val, 0U, delta, 0U, &tmp);
                            z3_push_res(&self->mgr_30, tmp.p);
                            z3_cache_ins(self, val, delta, tmp.p);
                            z3_objref_dtor(&tmp);
                        }
                        Frame *fs = self->fstack;
                        if (fs) {
                            uint32_t fn = *((const uint32_t *)fs - 1);
                            if (fn) fs[fn - 1U].flags |= 2U;
                        }
                        return;
                    }
                }
                ++val->refc;
                z3_vec_push_expr(&self->res_vec, val);
                Frame *fs = self->fstack;
                if (fs) {
                    uint32_t fn = *((const uint32_t *)fs - 1);
                    if (fn) fs[fn - 1U].flags |= 2U;
                }
                return;
            }
        }
    }
    ++v->refc;
    z3_vec_push_expr(&self->res_vec, v);
}

/* 96i (-O3 -mllvm -disable-machine-sink): rewriter_tpl<Cfg>::operator() */
void z3_rew_call_96(Rew *self, void *a1, void *a2, void *a3) {
    Frame *s28 = self->fstack;
    if (s28) {
        if (*((uint32_t *)s28 - 1) == 0U && self->lim_val == *self->lim_ptr) goto dispatch;
        *((uint32_t *)s28 - 1) = 0U;
    } else if (self->lim_val == *self->lim_ptr) {
        goto dispatch;
    }
    {
        Expr **v38 = self->res_vec;
        if (v38) {
            uint32_t n = *((const uint32_t *)v38 - 1);
            Expr **end = v38 + n;
            if (n) {
                for (Expr **cur = v38; cur < end; ++cur) {
                    Expr *nd = *cur;
                    if (nd) {
                        void *m = self->mgr_30;
                        if (--nd->refc == 0U) z3_del_node(m, nd);
                    }
                }
                v38 = self->res_vec;
                if (!v38) goto do_v58;
            }
            *((uint32_t *)v38 - 1) = 0U;
        }
    do_v58:
        Expr **v58 = self->proof_vec;
        if (v58) {
            uint32_t n = *((const uint32_t *)v58 - 1);
            Expr **end = v58 + n;
            if (n) {
                for (Expr **cur = v58; cur < end; ++cur) {
                    Expr *nd = *cur;
                    if (nd) {
                        void *m = self->mgr_50;
                        if (--nd->refc == 0U) z3_del_node(m, nd);
                    }
                }
                v58 = self->proof_vec;
                if (!v58) goto do_s88;
            }
            *((uint32_t *)v58 - 1) = 0U;
        }
    do_s88:
        char *s88 = self->stk_88;
        if (s88) *((uint32_t *)s88 - 1) = 0U;
        z3_rew_reset(self);
    }
dispatch:
    if (self->mode == 1U) {
        [[clang::musttail]] return z3_rew_main_1(self, a1, a2, a3);
    } else {
        [[clang::musttail]] return z3_rew_main_0(self, a1, a2, a3);
    }
}

/* 28i (-O2 -mllvm -disable-lsr): obj_map<K, ptr_vector<V>>::~obj_map() */
struct Z3OM { char *data; uint32_t cap; };
void z3_dealloc(void *p);
Z3OM *z3_objmap_dtor_28(Z3OM *self) {
    char *d = self->data;
    if (d) {
        uint32_t c = self->cap;
        if (c) {
            char *cur = d;
            do {
                char *v = *(char *const *)(cur + 8);
                if (v) z3_dealloc(v - 8);
                cur += 0x10;
            } while (--c);
        }
        z3_dealloc(d);
    }
    self->data = nullptr;
    return self;
}

/* 32i (-O3 -mllvm -disable-lsr): vector<pair<u32, rational>>::~vector() */
struct Z3Vec { char *data; };
extern char z3_rat_mgr_raw[8] __attribute__((visibility("hidden")));
void z3_rat_del(void *mgr, void *r);
Z3Vec *z3_vec_dtor_32(Z3Vec *self) {
    char *d = self->data;
    if (d) {
        uint32_t n = *(const uint32_t *)(d - 4);
        if (n) {
            do {
                void *m = *(void *const *)z3_rat_mgr_raw;
                z3_rat_del(m, d + 8);
                z3_rat_del(m, d + 0x18);
                d += 0x28;
            } while (--n);
            d = self->data;
        }
        z3_dealloc(d - 8);
    }
    return self;
}
}
