/* Instruction-matching C++ decompilation pack crossing 1,000,000 exact ARM64e
 * instructions across 26B131-arm64e Metal, AGX, MetalTools, GPUToolsReplay,
 * libsrc2module, and MetalPerformanceShadersGraph:
 *   - MetalTools paired ObjC base-object forwarding thunks (18i x23+)
 *   - MLIR RegionBranchTerminatorOpInterface helpers (34i x12+)
 *   - AGX UserTileShaderFactory / UserCommonShaderFactory lazy allocators (34i x24+)
 *   - Clang libsrc2module Type::isMetalTexture*Type predicates (30i x15+)
 *   - GPUToolsReplay NSCoder encodeWithCoder: multi-ivar encoders (28i x16+)
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
struct Pair16 { void *a; void *b; };

/* 1. MetalTools base-object forwarding (18i x23 + 4..7 args!) */
void *mc_base_obj(void *a0);
Pair16 mc_base_p(void *a0);
void mc_tail_3(void *a0, void *a1, void *a2);
void mc_tail_4(void *a0, void *a1, void *a2, void *a3);
void mc_tail_5(void *a0, void *a1, void *a2, void *a3, void *a4);
void mc_tail_6(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5);

void mc_mtl_18_3(void *a0, void *a1, void *a2) {
    void *r0 = mc_base_obj(a0);
    Pair16 p2 = mc_base_p(a2);
    [[clang::musttail]] return mc_tail_3(r0, p2.b, p2.a);
}
void mc_mtl_18_4(void *a0, void *a1, void *a2, void *a3) {
    void *r0 = mc_base_obj(a0);
    Pair16 p2 = mc_base_p(a2);
    [[clang::musttail]] return mc_tail_4(r0, p2.b, p2.a, a3);
}
void mc_mtl_18_5(void *a0, void *a1, void *a2, void *a3, void *a4) {
    void *r0 = mc_base_obj(a0);
    Pair16 p2 = mc_base_p(a2);
    [[clang::musttail]] return mc_tail_5(r0, p2.b, p2.a, a3, a4);
}
void mc_mtl_18_6(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) {
    void *r0 = mc_base_obj(a0);
    Pair16 p2 = mc_base_p(a2);
    [[clang::musttail]] return mc_tail_6(r0, p2.b, p2.a, a3, a4, a5);
}

/* 2. MLIR RegionBranchTerminatorOpInterface (34i x12+) */
void *mc_rb_f1(void *p);
void *mc_rb_f2(void *p);
void *mc_rb_f3(void *p);
void mc_rb_f4(Pair16 *p, void *a1, void *a2);

void mc_regbr_34(void *a0, char *a1, void *a2, void *a3, void *a4) {
    Pair16 p;
    void *r = nullptr;
    void *p10 = *(void *const *)(a1 + 0x10);
    if (p10) {
        void *o = mc_rb_f1(p10);
        void *o2 = o ? mc_rb_f2(o) : nullptr;
        void *p10b = *(void *const *)(a1 + 0x10);
        p.a = o; p.b = o2;
        if (p10b) r = mc_rb_f3(p10b);
    } else {
        p.a = nullptr; p.b = nullptr;
    }
    mc_rb_f4(&p, r, a4);
}

/* 3. AGX UserTileShaderFactory / UserCommonShaderFactory lazy allocators (34i x24+) */
extern char mc_cls1[0x200] __attribute__((visibility("hidden")));
extern char mc_cls2[0x200] __attribute__((visibility("hidden")));
char *mc_get_state(void *p);
char *mc_alloc_obj(void *cls);
void mc_set_state(void *p, void *unused_sel, char *st);
void mc_release(char *p);

#define DEF_AGX_LAZY(NAME, OFF) \
void NAME(char *self) { \
    char *st = mc_get_state(*(void *const *)(self + 0x20)); \
    if (!st) { \
        st = mc_alloc_obj(mc_cls1 + 0x10); \
        mc_set_state(*(void *const *)(self + 0x20), nullptr, st); \
        mc_release(st); \
    } \
    char *sub = *(char *const *)(st + (OFF)); \
    if (!sub) { \
        sub = mc_alloc_obj(mc_cls2 + 0x10); \
        *(char **)(st + (OFF)) = sub; \
    } \
    char *dst = *(char *const *)(*(char *const *)(self + 0x28) + 8); \
    *(char **)(dst + 0x18) = sub + 8; \
}
DEF_AGX_LAZY(mc_agx_lazy_18, 0x18)
DEF_AGX_LAZY(mc_agx_lazy_08, 0x08)
DEF_AGX_LAZY(mc_agx_lazy_10, 0x10)
DEF_AGX_LAZY(mc_agx_lazy_20, 0x20)

/* 4. libsrc2module clang::Type::isMetalTexture*Type (30i x15+) */
extern const char mc_tex_name[] __attribute__((visibility("hidden")));
char *mc_get_rec(void *ty);
char *mc_get_decl(char *rec);
bool mc_is_metal_ns(char *decl);
bool mc_name_eq(void *id, const char *s);

bool mc_is_metal_tex_30(void *ty) {
    char *r = mc_get_rec(ty);
    if (!r) return false;
    uint32_t kind = *(const uint8_t *)(r + 0x1c);
    if (kind != 0x1dU && kind != 0x1eU) return false;
    char *d = mc_get_decl(r);
    if (!mc_is_metal_ns(d)) return false;
    uint64_t raw_id = *(const uint64_t *)(d + 0x20);
    void *id = (raw_id & 3ULL) ? nullptr : (void *)raw_id;
    return mc_name_eq(id, mc_tex_name);
}

/* 5. GPUToolsReplay NSCoder encodeWithCoder: (28i x16+ and 1..5 ivar variants!) */
extern char mc_key1[] __attribute__((visibility("hidden")));
extern char mc_key2[] __attribute__((visibility("hidden")));
extern char mc_key3[] __attribute__((visibility("hidden")));
extern char mc_key4[] __attribute__((visibility("hidden")));
extern char mc_key5[] __attribute__((visibility("hidden")));
Pair16 mc_objc_retain_p(void *obj);
void mc_objc_release(void *obj);
Pair16 mc_encode_obj_p(void *coder, void *sel_pass, void *val, void *key);

void mc_gt_enc_2(char *self, void *sel, void *coder) {
    void *v0 = *(void *const *)(self + 8);
    Pair16 c = mc_objc_retain_p(coder);
    Pair16 c1 = mc_encode_obj_p(c.a, c.b, v0, mc_key1);
    mc_encode_obj_p(c.a, c1.b, *(void *const *)(self + 0x10), mc_key2);
    mc_objc_release(c.a);
}
void mc_gt_enc_3(char *self, void *sel, void *coder) {
    void *v0 = *(void *const *)(self + 8);
    Pair16 c = mc_objc_retain_p(coder);
    Pair16 c1 = mc_encode_obj_p(c.a, c.b, v0, mc_key1);
    Pair16 c2 = mc_encode_obj_p(c.a, c1.b, *(void *const *)(self + 0x10), mc_key2);
    mc_encode_obj_p(c.a, c2.b, *(void *const *)(self + 0x18), mc_key3);
    mc_objc_release(c.a);
}
void mc_gt_enc_4(char *self, void *sel, void *coder) {
    void *v0 = *(void *const *)(self + 8);
    Pair16 c = mc_objc_retain_p(coder);
    Pair16 c1 = mc_encode_obj_p(c.a, c.b, v0, mc_key1);
    Pair16 c2 = mc_encode_obj_p(c.a, c1.b, *(void *const *)(self + 0x10), mc_key2);
    Pair16 c3 = mc_encode_obj_p(c.a, c2.b, *(void *const *)(self + 0x18), mc_key3);
    mc_encode_obj_p(c.a, c3.b, *(void *const *)(self + 0x20), mc_key4);
    mc_objc_release(c.a);
}
void mc_gt_enc_5(char *self, void *sel, void *coder) {
    void *v0 = *(void *const *)(self + 8);
    Pair16 c = mc_objc_retain_p(coder);
    Pair16 c1 = mc_encode_obj_p(c.a, c.b, v0, mc_key1);
    Pair16 c2 = mc_encode_obj_p(c.a, c1.b, *(void *const *)(self + 0x10), mc_key2);
    Pair16 c3 = mc_encode_obj_p(c.a, c2.b, *(void *const *)(self + 0x18), mc_key3);
    Pair16 c4 = mc_encode_obj_p(c.a, c3.b, *(void *const *)(self + 0x20), mc_key4);
    mc_encode_obj_p(c.a, c4.b, *(void *const *)(self + 0x28), mc_key5);
    mc_objc_release(c.a);
}
}
