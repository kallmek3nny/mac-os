/* Instruction-matching C++ decompilation of MetalTools command-buffer /
 * encoder / device wrappers, clang::RecursiveASTVisitor helpers in
 * libsrc2module, AGX GenericBackendRia & Block byref helpers, MLIR 16-byte
 * initProperties (pure raw), and CompositorServices / ShaderGraph /
 * AccelerateGPU / libLLVM-32023 thunks across 26B131-arm64e.
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using vec16_t = uint64_t __attribute__((vector_size(16)));

extern "C" {
struct StrRef { const char *p; uint32_t n; };
extern const char ma_str[] __attribute__((visibility("hidden")));
extern char ma_ga[] __attribute__((visibility("hidden")));
extern char ma_gb[] __attribute__((visibility("hidden")));
extern void *ma_cls __attribute__((visibility("hidden")));

void *ma_base(void *o);
void ma_c4(void *o, void *s, void *a2, void *a3);
void ma_c5(void *o, void *s, void *a2, void *a3, void *a4);
void ma_c6(void *o, void *s, void *a2, void *a3, void *a4, void *a5);
void ma_log4(void *o, void *s, void *a2, void *a3);
void ma_log5(void *o, void *s, void *a2, void *a3, void *a4);
void *ma_new3(void *o, void *s, void *a2);
void *ma_new4(void *o, void *s, void *a2, void *a3);
void *ma_alloc(void *cls);
void *ma_init4(void *w, void *s, void *o, void *p);
void ma_rel(void *o);
uint32_t ma_align(void *p);
void ma_rav_tail(void *self, void *p, uint64_t sz);
bool ma_rav_v(void *self, void *p);
void ma_blk_assign(void *dst, void *src, int flags);
void ma_free(void *p);
void ma_t4_zero(int z0, void *a1, int z2, void *a3);
void ma_t3_g(void *a0, void *g1, void *g2);
void ma_ria4(void *a1, void *a2, void *a3, void *a4);
void ma_ria3z(void *a1, void *a2, void *a3, int z);
void ma_void_call(void);

/* MetalTools wrappers (22i, 24i, 22i, 25i, 27i, 24i, 28i) */
void ma_mtl4_22(void *self, void *us, void *a2, void *a3) { (void)us; void *s; void *b0 = ma_base(self); void *b1 = ma_base(a2); ma_c4(b0, s, b1, a3); }
void ma_mtl4_24(void *self, void *us, void *a2, void *a3, void *a4) { (void)us; void *s; void *b0 = ma_base(self); void *b1 = ma_base(a2); ma_c5(b0, s, b1, a3, a4); }
void ma_cnt_22(void *self, void *us, void *a2, void *a3, void *a4, void *a5) { (void)us; void *s; ma_c6(ma_base(self), s, a2, a3, a4, a5); }
void ma_cb_25(void *self, void *us, void *a2, void *a3) { (void)us; void *s; ma_log4(self, s, a2, a3); void *b0 = ma_base(self); void *b1 = ma_base(a2); ma_c4(b0, s, b1, a3); }
void ma_blit_27(void *self, void *us, void *a2, void *a3, void *a4) { (void)us; void *s; ma_log5(self, s, a2, a3, a4); void *b0 = ma_base(self); void *b1 = ma_base(a2); ma_c5(b0, s, b1, a3, a4); }
void *ma_tools_24(void *self, void *us, void *a2) {
    (void)us; void *s;
    void *o = ma_new3(ma_base(self), s, a2);
    if (!o) return nullptr;
    void *w = ma_init4(ma_alloc(ma_cls), s, o, self);
    ma_rel(o);
    return w;
}
void *ma_gpu_28(void *self, void *us, void *a2, void *a3) {
    (void)us; void *s;
    void *o = ma_new4(ma_base(self), s, a2, a3);
    if (!o) return nullptr;
    void *w = ma_init4(ma_alloc(ma_cls), s, o, self);
    ma_rel(o);
    return w;
}

/* Short thunks & pure raw */
void ma_arr_5(char *self) { ma_t4_zero(0, *(void *const *)(self + 0x10), 0, self); }
void ma_meta_5(void *a0) { ma_t3_g(a0, ma_ga, ma_gb); }
void ma_ria4_5(void *s, void *a1, void *a2, void *a3, void *a4) { (void)s; ma_ria4(a1, a2, a3, a4); }
void ma_ria3z_5(void *s, void *a1, void *a2, void *a3) { (void)s; ma_ria3z(a1, a2, a3, 0); }
void ma_wrap_6(void) { ma_void_call(); }
void ma_init16_6(void *s, void *n, vec16_t *dst, const vec16_t *src) {
    (void)s; (void)n;
    if (src) { *dst = *src; return; }
    *dst = (vec16_t){ 0ULL, 0ULL };
}
bool ma_ret_true_2(void) { return true; }

StrRef ma_strref_4(void) { return { ma_str, 0x4U }; }
StrRef ma_strref_5(void) { return { ma_str, 0x5U }; }
StrRef ma_strref_7(void) { return { ma_str, 0x7U }; }
StrRef ma_strref_9(void) { return { ma_str, 0x9U }; }
StrRef ma_strref_a(void) { return { ma_str, 0xaU }; }
StrRef ma_strref_b(void) { return { ma_str, 0xbU }; }
StrRef ma_strref_c(void) { return { ma_str, 0xcU }; }
StrRef ma_strref_d(void) { return { ma_str, 0xdU }; }
StrRef ma_strref_11(void) { return { ma_str, 0x11U }; }
StrRef ma_strref_12(void) { return { ma_str, 0x12U }; }
StrRef ma_strref_13(void) { return { ma_str, 0x13U }; }
StrRef ma_strref_16(void) { return { ma_str, 0x16U }; }
StrRef ma_strref_17(void) { return { ma_str, 0x17U }; }
StrRef ma_strref_19(void) { return { ma_str, 0x19U }; }
StrRef ma_strref_1a(void) { return { ma_str, 0x1aU }; }
StrRef ma_strref_20(void) { return { ma_str, 0x20U }; }
StrRef ma_strref_29(void) { return { ma_str, 0x29U }; }
StrRef ma_strref_2a(void) { return { ma_str, 0x2aU }; }
StrRef ma_strref_2c(void) { return { ma_str, 0x2cU }; }
StrRef ma_strref_2d(void) { return { ma_str, 0x2dU }; }
StrRef ma_strref_2f(void) { return { ma_str, 0x2fU }; }
StrRef ma_strref_30(void) { return { ma_str, 0x30U }; }
StrRef ma_strref_32(void) { return { ma_str, 0x32U }; }
StrRef ma_strref_34(void) { return { ma_str, 0x34U }; }
StrRef ma_strref_35(void) { return { ma_str, 0x35U }; }
StrRef ma_strref_38(void) { return { ma_str, 0x38U }; }
StrRef ma_strref_39(void) { return { ma_str, 0x39U }; }
StrRef ma_strref_3a(void) { return { ma_str, 0x3aU }; }
StrRef ma_strref_3b(void) { return { ma_str, 0x3bU }; }
StrRef ma_strref_3c(void) { return { ma_str, 0x3cU }; }
StrRef ma_strref_3f(void) { return { ma_str, 0x3fU }; }
StrRef ma_strref_40(void) { return { ma_str, 0x40U }; }
StrRef ma_strref_41(void) { return { ma_str, 0x41U }; }
StrRef ma_strref_42(void) { return { ma_str, 0x42U }; }
StrRef ma_strref_43(void) { return { ma_str, 0x43U }; }
StrRef ma_strref_44(void) { return { ma_str, 0x44U }; }
StrRef ma_strref_45(void) { return { ma_str, 0x45U }; }
StrRef ma_strref_46(void) { return { ma_str, 0x46U }; }
StrRef ma_strref_48(void) { return { ma_str, 0x48U }; }
StrRef ma_strref_49(void) { return { ma_str, 0x49U }; }
StrRef ma_strref_4b(void) { return { ma_str, 0x4bU }; }
StrRef ma_strref_4d(void) { return { ma_str, 0x4dU }; }
StrRef ma_strref_4f(void) { return { ma_str, 0x4fU }; }
StrRef ma_strref_51(void) { return { ma_str, 0x51U }; }
StrRef ma_strref_52(void) { return { ma_str, 0x52U }; }
StrRef ma_strref_5a(void) { return { ma_str, 0x5aU }; }
StrRef ma_strref_72(void) { return { ma_str, 0x72U }; }
StrRef ma_strref_7b(void) { return { ma_str, 0x7bU }; }
StrRef ma_strref_7d(void) { return { ma_str, 0x7dU }; }
StrRef ma_strref_81(void) { return { ma_str, 0x81U }; }
StrRef ma_strref_87(void) { return { ma_str, 0x87U }; }
StrRef ma_strref_8b(void) { return { ma_str, 0x8bU }; }
StrRef ma_strref_c6(void) { return { ma_str, 0xc6U }; }
StrRef ma_strref_e8(void) { return { ma_str, 0xe8U }; }
StrRef ma_strref_27e(void) { return { ma_str, 0x27eU }; }
void ma_outstr_1(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x1U; }
void ma_outstr_2(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x2U; }
void ma_outstr_3(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x3U; }
void ma_outstr_4(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x4U; }
void ma_outstr_8(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x8U; }
void ma_outstr_10(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x10U; }
void ma_outstr_1f(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x1fU; }
void ma_outstr_20(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x20U; }
void ma_outstr_2c(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x2cU; }
void ma_outstr_41(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x41U; }
void ma_outstr_46(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x46U; }
void ma_outstr_60(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x60U; }
void ma_outstr_72(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x72U; }
void ma_outstr_73(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x73U; }
void ma_outstr_8c(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x8cU; }
void ma_outstr_a0(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0xa0U; }
void ma_outstr_e2(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0xe2U; }
void ma_outstr_e5(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0xe5U; }
void ma_outstr_197(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x197U; }
void ma_outstr_22d(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x22dU; }
void ma_outstr_298(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x298U; }
void ma_outstr_299(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x299U; }
void ma_outstr_2ac(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x2acU; }
void ma_outstr_355(void *s, const char **p, uint32_t *n) { (void)s; *p = ma_str; *n = 0x355U; }
bool ma_rav21_18_20(void *self, char *a1) { if (!ma_rav_v(self, *(void *const *)(a1 + 0x18))) return false; return ma_rav_v(self, *(void *const *)(a1 + 0x20)); }
bool ma_rav21_20_28(void *self, char *a1) { if (!ma_rav_v(self, *(void *const *)(a1 + 0x20))) return false; return ma_rav_v(self, *(void *const *)(a1 + 0x28)); }
bool ma_rav21_28_20(void *self, char *a1) { if (!ma_rav_v(self, *(void *const *)(a1 + 0x28))) return false; return ma_rav_v(self, *(void *const *)(a1 + 0x20)); }
void ma_byref6_10(char *self) { char *p = *(char *const *)(self + 0x10); if (p) { *(char **)(self + 0x18) = p; ma_free(p); } }
void ma_byref6_18(char *self) { char *p = *(char *const *)(self + 0x18); if (p) { *(char **)(self + 0x20) = p; ma_free(p); } }
void ma_byref6_28(char *self) { char *p = *(char *const *)(self + 0x28); if (p) { *(char **)(self + 0x30) = p; ma_free(p); } }
void ma_byref6_30(char *self) { char *p = *(char *const *)(self + 0x30); if (p) { *(char **)(self + 0x38) = p; ma_free(p); } }
}
