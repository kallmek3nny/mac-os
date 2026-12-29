/* Instruction-matching C++ decompilation of MLIR RegisteredOperationName::Model<Op>
 * hooks (verifyInvariants, verifyRegionInvariants, foldHook, printAssembly,
 * setInherentAttr, initProperties, compareProperties) and ANEShapeInterface
 * traits in 26B131-arm64e MetalPerformanceShadersGraph.
 */

using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

struct UniqueFnVtbl {
    uint64_t (*call_ret)(void *storage, void *a1, void *a2, void *a3, void *a4);
    void (*move)(void *dst, void *src);
    void (*destroy)(void *storage);
};
struct UniqueFnVoidVtbl {
    void (*call_void)(void *storage, void *a1, void *a2, void *a3);
    void (*move)(void *dst, void *src);
    void (*destroy)(void *storage);
};
struct UniqueFnStorage {
    uint64_t buf[3];
    uint64_t cb;
};
struct NamedAttrList {
    void *begin;
    uint64_t size_cap;
    uint64_t inline_buf[9];
};
struct AneLayout6 {
    uint32_t a;
    uint16_t b;
};

extern UniqueFnVtbl mlir_vtbl_ret __attribute__((visibility("hidden")));
extern UniqueFnVoidVtbl mlir_vtbl_void __attribute__((visibility("hidden")));
extern const uint32_t mlir_ane_dim_tbl[] __attribute__((visibility("hidden")));
__attribute__((visibility("hidden"))) void mlir_verify_cb(void *op);

void mlir_ufn_dealloc(void *p, uint64_t sz, uint64_t al);
void mlir_nal_init(NamedAttrList *l, void *dict);
void *mlir_nal_set(NamedAttrList *l, void *name, void *val);
void *mlir_get_ctx(void *op_loc);
void *mlir_nal_get_dict(NamedAttrList *l, void *ctx);
void mlir_free(void *p);
void mlir_ane_tail1(void *ctx);
void mlir_ane_tail3(void *a0, void *a1, void *a2);
uint64_t mlir_ane_def_layout(void *ctx);
uint64_t mlir_ane_lookup_dim(AneLayout6 *lay, void *a1, void *a2);

/* 52i: RegisteredOperationName::Model<Op>::verifyInvariants / verifyRegionInvariants */
uint64_t mlir_model_verify_52(void *self, void *a1, void *a2, void *a3, void *a4) {
    (void)self;
    UniqueFnStorage st;
    st.buf[0] = (uint64_t)&mlir_verify_cb;
    st.cb = ((uint64_t)&mlir_vtbl_ret) | 2ULL;
    uint64_t r = mlir_vtbl_ret.call_ret(st.buf, a1, a2, a3, a4);
    uint64_t cb = st.cb;
    if (cb >= 8ULL) {
        if (cb & 4ULL) {
            void (*destroy)(void *) = ((UniqueFnVtbl *)(cb & ~7ULL))->destroy;
            void *p = (cb & 2ULL) ? (void *)st.buf : (void *)st.buf[0];
            destroy(p);
        }
        if (!(cb & 2ULL)) {
            mlir_ufn_dealloc((void *)st.buf[0], st.buf[1], st.buf[2]);
        }
    }
    return r;
}

/* 48i: RegisteredOperationName::Model<Op>::foldHook / unique_function ret wrapper */
uint64_t mlir_model_fold_48(void *self, void *a1, void *a2, void *a3, void *a4) {
    (void)self;
    UniqueFnStorage st;
    st.cb = ((uint64_t)&mlir_vtbl_ret) | 2ULL;
    uint64_t r = mlir_vtbl_ret.call_ret(st.buf, a1, a2, a3, a4);
    uint64_t cb = st.cb;
    if (cb >= 8ULL) {
        if (cb & 4ULL) {
            void (*destroy)(void *) = ((UniqueFnVtbl *)(cb & ~7ULL))->destroy;
            void *p = (cb & 2ULL) ? (void *)st.buf : (void *)st.buf[0];
            destroy(p);
        }
        if (!(cb & 2ULL)) {
            mlir_ufn_dealloc((void *)st.buf[0], st.buf[1], st.buf[2]);
        }
    }
    return r;
}

/* 42i: RegisteredOperationName::Model<Op>::printAssembly */
void mlir_model_print_42(void *self, void *a1, void *a2, void *a3) {
    (void)self;
    UniqueFnStorage st;
    st.cb = ((uint64_t)&mlir_vtbl_void) | 2ULL;
    mlir_vtbl_void.call_void(st.buf, a1, a2, a3);
    uint64_t cb = st.cb;
    if (cb >= 8ULL) {
        if (cb & 4ULL) {
            void (*destroy)(void *) = ((UniqueFnVoidVtbl *)(cb & ~7ULL))->destroy;
            void *p = (cb & 2ULL) ? (void *)st.buf : (void *)st.buf[0];
            destroy(p);
        }
        if (!(cb & 2ULL)) {
            mlir_ufn_dealloc((void *)st.buf[0], st.buf[1], st.buf[2]);
        }
    }
}

/* 46i: RegisteredOperationName::Model<Op>::setInherentAttr (NamedAttrList) */
void mlir_model_set_inherent_46(void *self, char *op, void *name, void *val) {
    (void)self;
    NamedAttrList list;
    mlir_nal_init(&list, *(void *const *)(op + 0x38));
    if (val != mlir_nal_set(&list, name, val)) {
        void *ctx = mlir_get_ctx(op + 0x18);
        *(void **)(op + 0x38) = mlir_nal_get_dict(&list, ctx);
    }
    if (list.begin != list.inline_buf) {
        mlir_free(list.begin);
    }
}

/* 11i, 18i, 27i: ANEShapeInterfaceInterfaceTraits::Model<Op> */
void mlir_ane_shape_11(const void *cptr, char *op) {
    (void)cptr;
    mlir_ane_tail1(mlir_get_ctx(op + 0x18));
}
void mlir_ane_shape_18(const void *cptr, char *op, void *a2, void *a3) {
    (void)cptr;
    void *ctx = mlir_get_ctx(op + 0x18);
    mlir_ane_tail3(a2, a3, ctx);
}
uint32_t mlir_ane_shape_27(const void *cptr, char *op, void *a2, void *a3) {
    (void)cptr;
    uint64_t raw = mlir_ane_def_layout(mlir_get_ctx(op + 0x18));
    AneLayout6 lay;
    uint16_t hi = (uint16_t)(raw >> 32);
    lay.a = (uint32_t)raw;
    lay.b = hi;
    uint64_t res = mlir_ane_lookup_dim(&lay, a2, a3);
    if (res & (1ULL << 32)) return mlir_ane_dim_tbl[(uint32_t)res];
    return 5U;
}

/* 6i raw: RegisteredOperationName::Model<Op>::initProperties (1-slot) */
void mlir_init_props_6(void *self, void *name, uint64_t *dst, const uint64_t *src) {
    (void)self;
    (void)name;
    if (src) {
        *dst = *src;
        return;
    }
    *dst = 0ULL;
}

/* 11i raw: RegisteredOperationName::Model<Op>::compareProperties (2-slot) */
bool mlir_cmp_props_11(void *self, const uint64_t *a, const uint64_t *b) {
    (void)self;
    uint64_t a0 = a[0], b0 = b[0];
    if (__builtin_expect(b0 == a0, 0)) {
        uint64_t a1 = a[1], b1 = b[1];
        return b1 == a1;
    }
    return false;
}

}
