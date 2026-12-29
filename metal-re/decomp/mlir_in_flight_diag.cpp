/* Instruction-matching C++ decompilation of MLIR RegisteredOperationName::Model
 * InFlightDiagnostic error-emission & full destructor teardown (80i stack-protected),
 * MPSGraph GPU::*OpHandler::kernelDAGOp 2-operand dispatch (37i), and Apple Silicon
 * AGXFamilyCommandBuffer CFPreferences flag checks (37i) across 26B131-arm64e.
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

struct InFlightDiag {
    void *impl;
    uint64_t pad0[2];
    void *sv1_beg;
    uint32_t sv1_sz;
    uint32_t sv1_cap;
    uint64_t sv1_in[12];
    void **v1_beg;
    void **v1_end;
    void **v1_cap;
    void **v2_beg;
    void **v2_end;
    void **v2_cap;
    void *sv2_beg;
    uint32_t sv2_sz;
    uint32_t sv2_cap;
    uint8_t active;
    uint8_t pad_end[7];
};

extern const char mifd_msg[] __attribute__((visibility("hidden")));
void mifd_append(InFlightDiag *d, const char *s);
void mifd_report(InFlightDiag *d);
void mifd_free(void *p);
void mifd_del(void *p);
void mifd_del_note(void *p);
void *mifd_note_dtor(void *p);

/* 80i (-O2 -fstack-protector-strong): MLIR Model<Op> InFlightDiagnostic emitter & full destructor */
bool mlir_in_flight_diag_80(void *a0, void *a1, void *a2, void *a3,
                            InFlightDiag (*emit_fn)(void *ctx), void *ctx) {
    (void)a0; (void)a1; (void)a2; (void)a3;
    InFlightDiag d = emit_fn(ctx);
    mifd_append(&d, mifd_msg);
    if (d.impl) mifd_report(&d);
    if (d.active == 1U) {
        if (d.sv2_beg != &d.active) mifd_free(d.sv2_beg);
        void **b2 = d.v2_beg;
        if (b2) {
            void **e2 = d.v2_end;
            void **p = b2;
            if (b2 != e2) {
                do { e2 = (void **)mifd_note_dtor(e2 - 1); } while (e2 != b2);
                p = d.v2_beg;
            }
            d.v2_end = b2;
            mifd_del(p);
        }
        void **b1 = d.v1_beg;
        if (b1) {
            void **e1 = d.v1_end;
            void **p = b1;
            if (b1 != e1) {
                do {
                    void *item = *--e1;
                    *e1 = nullptr;
                    if (item) mifd_del_note(item);
                } while (e1 != b1);
                p = d.v1_beg;
            }
            d.v1_end = b1;
            mifd_del(p);
        }
        if (d.sv1_beg != d.sv1_in) mifd_free(d.sv1_beg);
    }
    return false;
}

/* 37i (-O2): MPSGraph GPU::AddOpHandler::kernelDAGOp (2-operand lookup + tail) */
void *mifd_gpu_lu(char *a1, void *k, void *z);
void mifd_gpu_tail(void *obj, void *r0, void *r1, void *a2, void *a3, void *a4);
void mifd_gpu_add_37(char *self, char *a1, void *a2, void *a3, void *a4) {
    char *p18 = *(char *const *)(self + 0x18);
    void *r0 = mifd_gpu_lu(a1, *(void *const *)(*(char *const *)(p18 + 0x48) + 0x18), nullptr);
    void *r1 = mifd_gpu_lu(a1, *(void *const *)(*(char *const *)(p18 + 0x48) + 0x38), nullptr);
    mifd_gpu_tail(*(void *const *)(a1 + 0x50), r0, r1, a2, a3, a4);
}

/* 37i (-O2): AGXFamilyCommandBuffer CFPreferences boolean preference check */
extern void *mifd_cf_k1;
extern void *mifd_cf_k2;
extern char mifd_cf_s1[] __attribute__((visibility("hidden")));
extern char mifd_cf_s2[] __attribute__((visibility("hidden")));
void mifd_cf_sync(void *s1, void *k1, void *k2);
void *mifd_cf_copy(void *s2, void *s1, void *k1, void *k2);
uint32_t mifd_cf_bool(void *v);
void mifd_cf_rel(void *v);
bool mifd_agx_cb_37(void) {
    void *k1 = mifd_cf_k1;
    void *k2 = mifd_cf_k2;
    mifd_cf_sync(mifd_cf_s1, k1, k2);
    void *v = mifd_cf_copy(mifd_cf_s2, mifd_cf_s1, k1, k2);
    if (!v) return false;
    bool res = mifd_cf_bool(v) != 0U;
    mifd_cf_rel(v);
    return res;
}

}
