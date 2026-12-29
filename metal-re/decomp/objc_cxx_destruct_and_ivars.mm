/* Instruction-matching Objective-C++ decompilation of non-fragile ARM64e
 * Objective-C ABI routines across all 26B131-arm64e Metal, MPS, AGX, CoreAI,
 * and GPUTools frameworks: ARC .cxx_destruct chains (non-fragile ldrsw &
 * fixed-offset objc_storeStrong / objc_destroyWeak / C++ member destructors /
 * std::vector teardown up to 16 members), non-fragile multi-word struct
 * property getters & setters (simd_float4x4 64B, Quad32, MTLSize 24B, Pair16,
 * float4), non-fragile ivar property getters & setters, and non-fragile dealloc.
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v2u64 = uint64_t __attribute__((vector_size(16)));
using f32x4 = float __attribute__((ext_vector_type(4)));
struct Pair16 { uint64_t a, b; };
struct MTLSize24 { uint64_t w, h, d; };
struct Quad32 { v2u64 a, b; };
struct Mat4x4 { f32x4 c[4]; };

extern "C" {
struct objc_super { void *receiver; void *super_class; };
extern void *iv_cls __attribute__((visibility("hidden")));
extern const char *iv_sel __attribute__((visibility("hidden")));

extern int iv_o0 __attribute__((visibility("hidden")));
extern int iv_o1 __attribute__((visibility("hidden")));
extern int iv_o2 __attribute__((visibility("hidden")));
extern int iv_o3 __attribute__((visibility("hidden")));
extern int iv_o4 __attribute__((visibility("hidden")));
extern int iv_o5 __attribute__((visibility("hidden")));
extern int iv_o6 __attribute__((visibility("hidden")));
extern int iv_o7 __attribute__((visibility("hidden")));
extern int iv_o8 __attribute__((visibility("hidden")));
extern int iv_o9 __attribute__((visibility("hidden")));
extern int iv_o10 __attribute__((visibility("hidden")));
extern int iv_o11 __attribute__((visibility("hidden")));
extern int iv_o12 __attribute__((visibility("hidden")));
extern int iv_o13 __attribute__((visibility("hidden")));
extern int iv_o14 __attribute__((visibility("hidden")));
extern int iv_o15 __attribute__((visibility("hidden")));

void iv_store_strong(void *slot, void *val);
void iv_destroy_weak(void *slot);
void iv_load_weak(void *slot);
void iv_store_weak(void *slot, void *val);
void iv_rel(void *p);
void iv_free(void *p);
void *iv_ms0(struct objc_super *sup, const char *sel);
void *iv_getprop(void *self, void *cmd, long offset, signed char atomic);
void iv_setprop(void *self, void *cmd, void *val, long offset);
void iv_setprop5(void *self, void *cmd, void *val, long offset, signed char atomic);

/* Non-fragile ldrsw single-word getters & setters */
uint64_t iv_get_u64(const char *self) { return *(const uint64_t *)(self + iv_o0); }
uint32_t iv_get_u32(const char *self) { return *(const uint32_t *)(self + iv_o0); }
uint16_t iv_get_u16(const char *self) { return *(const uint16_t *)(self + iv_o0); }
uint8_t  iv_get_u8(const char *self)  { return *(const uint8_t *)(self + iv_o0); }
float    iv_get_f32(const char *self) { return *(const float *)(self + iv_o0); }
double   iv_get_f64(const char *self) { return *(const double *)(self + iv_o0); }
v2u64    iv_get_v128(const char *self){ return *(const v2u64 *)(self + iv_o0); }
uint32_t iv_get_bool(const char *self){ return *(const uint8_t *)(self + iv_o0) & 1U; }
const void *iv_addr(const char *self) { return self + iv_o0; }

/* Non-fragile ldrsw multi-word struct getters & setters (ldp/stp on add x8, x0, x8!) */
Pair16 iv_get_pair16(const char *self) { return *(const Pair16 *)(self + iv_o0); }
void   iv_set_pair16(char *self, void *cmd, Pair16 v) { (void)cmd; *(Pair16 *)(self + iv_o0) = v; }
MTLSize24 iv_get_size24(const char *self) { return *(const MTLSize24 *)(self + iv_o0); }
void   iv_set_size24(char *self, void *cmd, MTLSize24 v) { (void)cmd; *(MTLSize24 *)(self + iv_o0) = v; }
Quad32 iv_get_quad32(const char *self) { return *(const Quad32 *)(self + iv_o0); }
void   iv_set_quad32(char *self, void *cmd, Quad32 v) { (void)cmd; *(Quad32 *)(self + iv_o0) = v; }
Mat4x4 iv_get_mat44(const char *self) { return *(const Mat4x4 *)(self + iv_o0); }
void   iv_set_mat44(char *self, void *cmd, Mat4x4 v) { (void)cmd; *(Mat4x4 *)(self + iv_o0) = v; }

void iv_set_u64(char *self, void *cmd, uint64_t v) { (void)cmd; *(uint64_t *)(self + iv_o0) = v; }
void iv_set_u32(char *self, void *cmd, uint32_t v) { (void)cmd; *(uint32_t *)(self + iv_o0) = v; }
void iv_set_u16(char *self, void *cmd, uint16_t v) { (void)cmd; *(uint16_t *)(self + iv_o0) = v; }
void iv_set_u8(char *self, void *cmd, uint8_t v)   { (void)cmd; *(uint8_t *)(self + iv_o0) = v; }
void iv_set_f32(char *self, void *cmd, float v)    { (void)cmd; *(float *)(self + iv_o0) = v; }
void iv_set_f64(char *self, void *cmd, double v)   { (void)cmd; *(double *)(self + iv_o0) = v; }

void *iv_getprop_atomic(void *s, void *c)    { return iv_getprop(s, c, iv_o0, 1); }
void *iv_getprop_nonatomic(void *s, void *c) { return iv_getprop(s, c, iv_o0, 0); }
void iv_setprop_4(void *s, void *c, void *v) { iv_setprop(s, c, v, iv_o0); }
void iv_setprop_5a(void *s, void *c, void *v){ iv_setprop5(s, c, v, iv_o0, 1); }
void iv_setprop_5n(void *s, void *c, void *v){ iv_setprop5(s, c, v, iv_o0, 0); }
void iv_arc_setter(char *self, void *cmd, void *v) { (void)cmd; iv_store_strong(self + iv_o0, v); }
void iv_weak_getter(char *self) { iv_load_weak(self + iv_o0); }
void iv_weak_setter(char *self, void *cmd, void *v) { (void)cmd; iv_store_weak(self + iv_o0, v); }

void iv_dealloc_rel_1(char *self, void *cmd) {
    (void)cmd;
    iv_rel(*(void *const *)(self + iv_o0));
    struct objc_super s = { self, iv_cls };
    iv_ms0(&s, iv_sel);
}

void iv_cxxd_vec_1(char *self) {
    void **v = (void **)(self + iv_o0);
    void *p = v[0];
    if (p) { v[1] = p; iv_free(p); }
}

void iv_cxxd_arc_1(char *s) { iv_store_strong(s + iv_o0, nullptr); }
void iv_cxxd_dtor_1(char *s) { iv_destroy_weak(s + iv_o0); }

void iv_nf_aa(char *s) { iv_store_strong(s + iv_o0, nullptr); iv_store_strong(s + iv_o1, nullptr); }
void iv_nf_aaa(char *s) { iv_store_strong(s + iv_o0, nullptr); iv_store_strong(s + iv_o1, nullptr); iv_store_strong(s + iv_o2, nullptr); }
void iv_nf_aaaaaaaa(char *s) { iv_store_strong(s + iv_o0, nullptr); iv_store_strong(s + iv_o1, nullptr); iv_store_strong(s + iv_o2, nullptr); iv_store_strong(s + iv_o3, nullptr); iv_store_strong(s + iv_o4, nullptr); iv_store_strong(s + iv_o5, nullptr); iv_store_strong(s + iv_o6, nullptr); iv_store_strong(s + iv_o7, nullptr); }
void iv_nf_aaaaaaaaaaaaaa(char *s) { iv_store_strong(s + iv_o0, nullptr); iv_store_strong(s + iv_o1, nullptr); iv_store_strong(s + iv_o2, nullptr); iv_store_strong(s + iv_o3, nullptr); iv_store_strong(s + iv_o4, nullptr); iv_store_strong(s + iv_o5, nullptr); iv_store_strong(s + iv_o6, nullptr); iv_store_strong(s + iv_o7, nullptr); iv_store_strong(s + iv_o8, nullptr); iv_store_strong(s + iv_o9, nullptr); iv_store_strong(s + iv_o10, nullptr); iv_store_strong(s + iv_o11, nullptr); iv_store_strong(s + iv_o12, nullptr); iv_store_strong(s + iv_o13, nullptr); }
void iv_nf_aawaaaaw(char *s) { iv_store_strong(s + iv_o0, nullptr); iv_store_strong(s + iv_o1, nullptr); iv_destroy_weak(s + iv_o2); iv_store_strong(s + iv_o3, nullptr); iv_store_strong(s + iv_o4, nullptr); iv_store_strong(s + iv_o5, nullptr); iv_store_strong(s + iv_o6, nullptr); iv_destroy_weak(s + iv_o7); }
void iv_nf_wa(char *s) { iv_destroy_weak(s + iv_o0); iv_store_strong(s + iv_o1, nullptr); }
void iv_nf_waa(char *s) { iv_destroy_weak(s + iv_o0); iv_store_strong(s + iv_o1, nullptr); iv_store_strong(s + iv_o2, nullptr); }
void iv_nf_ww(char *s) { iv_destroy_weak(s + iv_o0); iv_destroy_weak(s + iv_o1); }
void iv_nf_www(char *s) { iv_destroy_weak(s + iv_o0); iv_destroy_weak(s + iv_o1); iv_destroy_weak(s + iv_o2); }
void iv_nf_wwww(char *s) { iv_destroy_weak(s + iv_o0); iv_destroy_weak(s + iv_o1); iv_destroy_weak(s + iv_o2); iv_destroy_weak(s + iv_o3); }
void iv_nf_wwwwwwwwwww(char *s) { iv_destroy_weak(s + iv_o0); iv_destroy_weak(s + iv_o1); iv_destroy_weak(s + iv_o2); iv_destroy_weak(s + iv_o3); iv_destroy_weak(s + iv_o4); iv_destroy_weak(s + iv_o5); iv_destroy_weak(s + iv_o6); iv_destroy_weak(s + iv_o7); iv_destroy_weak(s + iv_o8); iv_destroy_weak(s + iv_o9); iv_destroy_weak(s + iv_o10); }
void iv_fix_arc_0(char *s) { iv_store_strong(s + 0x10, nullptr); iv_store_strong(s + 0x8, nullptr); }
void iv_fix_arc_1(char *s) { iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x8, nullptr); }
void iv_fix_arc_2(char *s) { iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x10, nullptr); }
void iv_fix_arc_3(char *s) { iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x10, nullptr); iv_store_strong(s + 0x8, nullptr); }
void iv_fix_arc_4(char *s) { iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x8, nullptr); }
void iv_fix_arc_5(char *s) { iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x10, nullptr); }
void iv_fix_arc_6(char *s) { iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x10, nullptr); iv_store_strong(s + 0x8, nullptr); }
void iv_fix_arc_7(char *s) { iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); }
void iv_fix_arc_8(char *s) { iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x8, nullptr); }
void iv_fix_arc_9(char *s) { iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x10, nullptr); }
void iv_fix_arc_10(char *s) { iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x10, nullptr); iv_store_strong(s + 0x8, nullptr); }
void iv_fix_arc_11(char *s) { iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x10, nullptr); }
void iv_fix_arc_12(char *s) { iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); }
void iv_fix_arc_13(char *s) { iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); }
void iv_fix_arc_14(char *s) { iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x10, nullptr); }
void iv_fix_arc_15(char *s) { iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x10, nullptr); iv_store_strong(s + 0x8, nullptr); }
void iv_fix_arc_16(char *s) { iv_store_strong(s + 0x30, nullptr); iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); }
void iv_fix_arc_17(char *s) { iv_store_strong(s + 0x30, nullptr); iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x10, nullptr); iv_store_strong(s + 0x8, nullptr); }
void iv_fix_arc_18(char *s) { iv_store_strong(s + 0x38, nullptr); iv_store_strong(s + 0x18, nullptr); }
void iv_fix_arc_19(char *s) { iv_store_strong(s + 0x38, nullptr); iv_store_strong(s + 0x30, nullptr); iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x10, nullptr); iv_store_strong(s + 0x8, nullptr); }
void iv_fix_arc_20(char *s) { iv_store_strong(s + 0x38, nullptr); iv_store_strong(s + 0x30, nullptr); iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); }
void iv_fix_arc_21(char *s) { iv_store_strong(s + 0x38, nullptr); iv_store_strong(s + 0x30, nullptr); iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x10, nullptr); iv_store_strong(s + 0x8, nullptr); }
void iv_fix_arc_22(char *s) { iv_store_strong(s + 0x40, nullptr); iv_store_strong(s + 0x30, nullptr); iv_store_strong(s + 0x28, nullptr); }
void iv_fix_arc_23(char *s) { iv_store_strong(s + 0x48, nullptr); iv_store_strong(s + 0x38, nullptr); iv_store_strong(s + 0x30, nullptr); iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x10, nullptr); }
void iv_fix_arc_24(char *s) { iv_store_strong(s + 0x48, nullptr); iv_store_strong(s + 0x40, nullptr); iv_store_strong(s + 0x38, nullptr); iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x10, nullptr); iv_store_strong(s + 0x8, nullptr); }
void iv_fix_arc_25(char *s) { iv_store_strong(s + 0x48, nullptr); iv_store_strong(s + 0x40, nullptr); iv_store_strong(s + 0x38, nullptr); iv_store_strong(s + 0x30, nullptr); iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x10, nullptr); }
void iv_fix_arc_26(char *s) { iv_store_strong(s + 0x50, nullptr); iv_store_strong(s + 0x48, nullptr); iv_store_strong(s + 0x40, nullptr); iv_store_strong(s + 0x38, nullptr); iv_store_strong(s + 0x30, nullptr); iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); }
void iv_fix_arc_27(char *s) { iv_store_strong(s + 0x58, nullptr); iv_store_strong(s + 0x50, nullptr); iv_store_strong(s + 0x48, nullptr); iv_store_strong(s + 0x40, nullptr); iv_store_strong(s + 0x38, nullptr); iv_store_strong(s + 0x30, nullptr); iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); }
void iv_fix_arc_28(char *s) { iv_store_strong(s + 0x58, nullptr); iv_store_strong(s + 0x50, nullptr); iv_store_strong(s + 0x48, nullptr); iv_store_strong(s + 0x40, nullptr); iv_store_strong(s + 0x38, nullptr); iv_store_strong(s + 0x30, nullptr); iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); }
void iv_fix_arc_29(char *s) { iv_store_strong(s + 0x60, nullptr); iv_store_strong(s + 0x58, nullptr); iv_store_strong(s + 0x50, nullptr); iv_store_strong(s + 0x48, nullptr); iv_store_strong(s + 0x40, nullptr); iv_store_strong(s + 0x30, nullptr); iv_store_strong(s + 0x10, nullptr); }
void iv_fix_arc_30(char *s) { iv_store_strong(s + 0x68, nullptr); iv_store_strong(s + 0x60, nullptr); iv_store_strong(s + 0x58, nullptr); iv_store_strong(s + 0x40, nullptr); iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); iv_store_strong(s + 0x10, nullptr); iv_store_strong(s + 0x8, nullptr); }
void iv_fix_arc_31(char *s) { iv_store_strong(s + 0x78, nullptr); iv_store_strong(s + 0x70, nullptr); iv_store_strong(s + 0x68, nullptr); iv_store_strong(s + 0x60, nullptr); iv_store_strong(s + 0x58, nullptr); iv_store_strong(s + 0x50, nullptr); iv_store_strong(s + 0x40, nullptr); iv_store_strong(s + 0x38, nullptr); iv_store_strong(s + 0x30, nullptr); iv_store_strong(s + 0x28, nullptr); iv_store_strong(s + 0x20, nullptr); iv_store_strong(s + 0x18, nullptr); }
void iv_fix_arc_32(char *s) { iv_store_strong(s + 0x98, nullptr); iv_store_strong(s + 0x78, nullptr); }
void iv_fix_arc_33(char *s) { iv_store_strong(s + 0xa0, nullptr); iv_store_strong(s + 0x98, nullptr); iv_store_strong(s + 0x90, nullptr); iv_store_strong(s + 0x88, nullptr); iv_store_strong(s + 0x80, nullptr); iv_store_strong(s + 0x78, nullptr); iv_store_strong(s + 0x70, nullptr); iv_store_strong(s + 0x68, nullptr); iv_store_strong(s + 0x60, nullptr); iv_store_strong(s + 0x58, nullptr); iv_store_strong(s + 0x50, nullptr); iv_store_strong(s + 0x48, nullptr); iv_store_strong(s + 0x40, nullptr); iv_store_strong(s + 0x10, nullptr); iv_store_strong(s + 0x8, nullptr); }
void iv_fix_arc_34(char *s) { iv_store_strong(s + 0xc0, nullptr); iv_store_strong(s + 0xb8, nullptr); }
void iv_fix_dtor_0(char *s) { iv_destroy_weak(s + 0x78); iv_destroy_weak(s + 0x48); iv_destroy_weak(s + 0x8); }
void iv_fix_dtor_1(char *s) { iv_destroy_weak(s + 0x88); iv_destroy_weak(s + 0x58); iv_destroy_weak(s + 0x18); }
void iv_fix_dtor_2(char *s) { iv_destroy_weak(s + 0xc0); iv_destroy_weak(s + 0xb8); iv_destroy_weak(s + 0x18); }
void iv_fix_dtor_3(char *s) { iv_destroy_weak(s + 0xc8); iv_destroy_weak(s + 0xc0); iv_destroy_weak(s + 0xb8); iv_destroy_weak(s + 0x18); }
}
