/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * MetalPerformanceShadersGraph.framework (Apple's MLIR/MPSGraph Neural Engine
 * & Metal ML compiler: mlir::RegisteredOperationName::Model<Op>::copyProperties
 * & compareProperties across 8/16/24/32/40/48/56-byte op property structs,
 * mlir::RewritePatternSet::add<Op> PAC tail-call trampolines,
 * mlir::arith::ArithFastMathInterfaceTraits::getFastMathFlagsAttr,
 * mlir::StorageUniquer::BaseStorage comparators,
 * mlir::detail::FloatTypeInterfaceTraits, SelectLikeOpInterface,
 * BranchOpInterface, ANEC RegionPerformanceInterface,
 * push_back_vector::undo, TypedMLIRMemRefDescriptor<T,0>::updateShape,
 * and 4,841 pure-raw MLIR/MPSGraph accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

void mg_update_shape_0(void *self, const void *vec) { (void)self; (void)vec; }

void mg_copy_props_8(void *self, uint64_t *dst, const uint64_t *src) {
    (void)self;
    *dst = *src;
}

struct S16 { uint64_t w[2]; };
struct S24 { uint64_t w[3]; };
struct S32 { uint64_t w[4]; };
struct S40 { uint64_t w[5]; };
struct S48 { uint64_t w[6]; };
struct S56 { uint64_t w[7]; };

void mg_copy_props_16(void *self, S16 *dst, const S16 *src) { (void)self; *dst = *src; }
void mg_copy_props_24(void *self, S24 *dst, const S24 *src) { (void)self; *dst = *src; }
void mg_copy_props_32(void *self, S32 *dst, const S32 *src) { (void)self; *dst = *src; }
void mg_copy_props_40(void *self, S40 *dst, const S40 *src) { (void)self; *dst = *src; }
void mg_copy_props_48(void *self, S48 *dst, const S48 *src) { (void)self; *dst = *src; }
void mg_copy_props_56(void *self, S56 *dst, const S56 *src) { (void)self; *dst = *src; }

void mg_rewrite_pattern_tramp(const char *self, void *op, void *rewriter) {
    using Fn = void (*)(void *, void *);
    Fn fn = *(const Fn *)(self + 0x60);
    fn(op, rewriter);
}

bool mg_cmp_props_8_ba(void *self, const uint64_t *a, const uint64_t *b) {
    (void)self;
    uint64_t va = *a;
    uint64_t vb = *b;
    return vb == va;
}

bool mg_cmp_props_8_ab(void *self, const uint64_t *a, const uint64_t *b) {
    (void)self;
    uint64_t va = *a;
    uint64_t vb = *b;
    return va == vb;
}

bool mg_cmp_props_8_swap(void *self, const uint64_t *a, const uint64_t *b) {
    (void)self;
    uint64_t vb = *b;
    uint64_t va = *a;
    return vb == va;
}

void *mg_arith_fastmath_attr(void *self, const char *op) {
    (void)self;
    const char *base = op + 0x40;
    size_t idx = ((*(const uint32_t *)(op + 0x2c) >> 23) & 1U);
    return *(void *const *)(base + (idx << 4));
}

bool mg_storage_uniquer_cmp32(const uint32_t *const *ctx, const char *stor) {
    const uint32_t *p = *ctx;
    return *(const uint32_t *)(stor + 8) == *p;
}

bool mg_storage_uniquer_cmp64(const uint64_t *const *ctx, const char *stor) {
    uint64_t v = **ctx;
    return *(const uint64_t *)(stor + 8) == v;
}

void mg_push_back_undo(const char *self) {
    uint32_t *vec = *(uint32_t *const *)(*(const char *const *)(self + 8));
    vec[-1] -= 1U;
}

struct Pair64 { uint64_t a; uint64_t b; };
Pair64 mg_ret_pair_0(void) { return { 0, 0 }; }

struct LockOpt { uint8_t a; uint8_t pad[15]; uint8_t b; uint8_t pad2[15]; };
LockOpt mg_try_acquire_lock(void) {
    LockOpt r;
    r.a = 0;
    r.b = 0;
    return r;
}

void *mg_select_like_48_18(void *self, const char *op) {
    (void)self;
    const char *p = *(const char *const *)(op + 0x48);
    return *(void *const *)(p + 0x18);
}

bool mg_cmp_x2_x3(void *a, void *b, uint64_t c, uint64_t d) {
    (void)a; (void)b;
    return c == d;
}

float mg_ret_64f(void) { return 64.0f; }

char *mg_add_x0_10(char *p) { return p + 0x10; }
char *mg_add_x0_140(char *p) { return p + 0x140; }
char *mg_add_x0_158(char *p) { return p + 0x158; }
char *mg_add_x0_20(char *p) { return p + 0x20; }
char *mg_add_x0_28(char *p) { return p + 0x28; }
char *mg_add_x0_30(char *p) { return p + 0x30; }
char *mg_add_x0_318(char *p) { return p + 0x318; }
char *mg_add_x0_328(char *p) { return p + 0x328; }
char *mg_add_x0_340(char *p) { return p + 0x340; }
char *mg_add_x0_360(char *p) { return p + 0x360; }
char *mg_add_x0_378(char *p) { return p + 0x378; }
char *mg_add_x0_38(char *p) { return p + 0x38; }
char *mg_add_x0_40(char *p) { return p + 0x40; }
char *mg_add_x0_50(char *p) { return p + 0x50; }
char *mg_add_x0_58(char *p) { return p + 0x58; }
char *mg_add_x0_608(char *p) { return p + 0x608; }
char *mg_add_x0_650(char *p) { return p + 0x650; }
char *mg_add_x0_68(char *p) { return p + 0x68; }
char *mg_add_x0_78(char *p) { return p + 0x78; }
char *mg_add_x0_8(char *p) { return p + 0x8; }
char *mg_add_x0_820(char *p) { return p + 0x820; }
char *mg_add_x0_830(char *p) { return p + 0x830; }
char *mg_add_x0_868(char *p) { return p + 0x868; }
char *mg_add_x0_878(char *p) { return p + 0x878; }
char *mg_add_x0_a8(char *p) { return p + 0xa8; }
char *mg_add_x0_b8(char *p) { return p + 0xb8; }
char *mg_add_x0_e0(char *p) { return p + 0xe0; }
double mg_get_ldr_d0_10(const char *p) { return *(const double *)(p + 0x10); }
uint32_t mg_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t mg_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t mg_const_w0_10(void) { return (uint32_t)16LL; }
uint32_t mg_const_w0_101(void) { return (uint32_t)257LL; }
uint32_t mg_const_w0_18(void) { return (uint32_t)24LL; }
uint32_t mg_const_w0_2(void) { return (uint32_t)2LL; }
uint32_t mg_const_w0_20(void) { return (uint32_t)32LL; }
uint32_t mg_const_w0_28(void) { return (uint32_t)40LL; }
uint32_t mg_const_w0_3(void) { return (uint32_t)3LL; }
uint32_t mg_const_w0_30(void) { return (uint32_t)48LL; }
uint32_t mg_const_w0_38(void) { return (uint32_t)56LL; }
uint32_t mg_const_w0_4(void) { return (uint32_t)4LL; }
uint32_t mg_const_w0_40(void) { return (uint32_t)64LL; }
uint32_t mg_const_w0_400(void) { return (uint32_t)1024LL; }
uint32_t mg_const_w0_48(void) { return (uint32_t)72LL; }
uint32_t mg_const_w0_5(void) { return (uint32_t)5LL; }
uint32_t mg_const_w0_50(void) { return (uint32_t)80LL; }
uint32_t mg_const_w0_58(void) { return (uint32_t)88LL; }
uint32_t mg_const_w0_6(void) { return (uint32_t)6LL; }
uint32_t mg_const_w0_7(void) { return (uint32_t)7LL; }
uint32_t mg_const_w0_8(void) { return (uint32_t)8LL; }
uint32_t mg_const_w0_c(void) { return (uint32_t)12LL; }
uint32_t mg_const_w0_d(void) { return (uint32_t)13LL; }
uint32_t mg_const_w0_m1(void) { return (uint32_t)-1LL; }
uint32_t mg_get_ldr_w0_10(const char *p) { return *(const uint32_t *)(p + 0x10); }
uint32_t mg_get_ldr_w0_11bc(const char *p) { return *(const uint32_t *)(p + 0x11bc); }
uint32_t mg_get_ldr_w0_12c(const char *p) { return *(const uint32_t *)(p + 0x12c); }
uint32_t mg_get_ldr_w0_18(const char *p) { return *(const uint32_t *)(p + 0x18); }
uint32_t mg_get_ldr_w0_20(const char *p) { return *(const uint32_t *)(p + 0x20); }
uint32_t mg_get_ldr_w0_28(const char *p) { return *(const uint32_t *)(p + 0x28); }
uint32_t mg_get_ldr_w0_2854(const char *p) { return *(const uint32_t *)(p + 0x2854); }
uint32_t mg_get_ldr_w0_2e8(const char *p) { return *(const uint32_t *)(p + 0x2e8); }
uint32_t mg_get_ldr_w0_30(const char *p) { return *(const uint32_t *)(p + 0x30); }
uint32_t mg_get_ldr_w0_34(const char *p) { return *(const uint32_t *)(p + 0x34); }
uint32_t mg_get_ldr_w0_40(const char *p) { return *(const uint32_t *)(p + 0x40); }
uint32_t mg_get_ldr_w0_58(const char *p) { return *(const uint32_t *)(p + 0x58); }
uint32_t mg_get_ldr_w0_8(const char *p) { return *(const uint32_t *)(p + 0x8); }
uint32_t mg_get_ldr_w0_8c(const char *p) { return *(const uint32_t *)(p + 0x8c); }
uint32_t mg_get_ldr_w0_c(const char *p) { return *(const uint32_t *)(p + 0xc); }
uint32_t mg_get_ldr_w0_c0(const char *p) { return *(const uint32_t *)(p + 0xc0); }
uint32_t mg_get_ldr_w0_e0(const char *p) { return *(const uint32_t *)(p + 0xe0); }
uint32_t mg_get_ldr_w0_f0(const char *p) { return *(const uint32_t *)(p + 0xf0); }
uint64_t mg_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t mg_const_x0_400000000(void) { return (uint64_t)17179869184LL; }
uint64_t mg_get_ldr_x0_0(const char *p) { return *(const uint64_t *)(p + 0x0); }
uint64_t mg_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t mg_get_ldr_x0_108(const char *p) { return *(const uint64_t *)(p + 0x108); }
uint64_t mg_get_ldr_x0_140(const char *p) { return *(const uint64_t *)(p + 0x140); }
uint64_t mg_get_ldr_x0_150(const char *p) { return *(const uint64_t *)(p + 0x150); }
uint64_t mg_get_ldr_x0_170(const char *p) { return *(const uint64_t *)(p + 0x170); }
uint64_t mg_get_ldr_x0_18(const char *p) { return *(const uint64_t *)(p + 0x18); }
uint64_t mg_get_ldr_x0_1b8(const char *p) { return *(const uint64_t *)(p + 0x1b8); }
uint64_t mg_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t mg_get_ldr_x0_210(const char *p) { return *(const uint64_t *)(p + 0x210); }
uint64_t mg_get_ldr_x0_218(const char *p) { return *(const uint64_t *)(p + 0x218); }
uint64_t mg_get_ldr_x0_28(const char *p) { return *(const uint64_t *)(p + 0x28); }
uint64_t mg_get_ldr_x0_298(const char *p) { return *(const uint64_t *)(p + 0x298); }
uint64_t mg_get_ldr_x0_30(const char *p) { return *(const uint64_t *)(p + 0x30); }
uint64_t mg_get_ldr_x0_318(const char *p) { return *(const uint64_t *)(p + 0x318); }
uint64_t mg_get_ldr_x0_340(const char *p) { return *(const uint64_t *)(p + 0x340); }
uint64_t mg_get_ldr_x0_348(const char *p) { return *(const uint64_t *)(p + 0x348); }
uint64_t mg_get_ldr_x0_350(const char *p) { return *(const uint64_t *)(p + 0x350); }
uint64_t mg_get_ldr_x0_38(const char *p) { return *(const uint64_t *)(p + 0x38); }
uint64_t mg_get_ldr_x0_3e8(const char *p) { return *(const uint64_t *)(p + 0x3e8); }
uint64_t mg_get_ldr_x0_48(const char *p) { return *(const uint64_t *)(p + 0x48); }
uint64_t mg_get_ldr_x0_58(const char *p) { return *(const uint64_t *)(p + 0x58); }
uint64_t mg_get_ldr_x0_620(const char *p) { return *(const uint64_t *)(p + 0x620); }
uint64_t mg_get_ldr_x0_70(const char *p) { return *(const uint64_t *)(p + 0x70); }
uint64_t mg_get_ldr_x0_78(const char *p) { return *(const uint64_t *)(p + 0x78); }
uint64_t mg_get_ldr_x0_8(const char *p) { return *(const uint64_t *)(p + 0x8); }
uint64_t mg_get_ldr_x0_88(const char *p) { return *(const uint64_t *)(p + 0x88); }
uint64_t mg_get_ldr_x0_90(const char *p) { return *(const uint64_t *)(p + 0x90); }
uint64_t mg_id_x0(void *a, uint64_t b) { (void)a; return b; }
uint8_t mg_get_ldrb_w0_0(const char *p) { return *(const uint8_t *)(p + 0x0); }
uint8_t mg_get_ldrb_w0_110(const char *p) { return *(const uint8_t *)(p + 0x110); }
uint8_t mg_get_ldrb_w0_111(const char *p) { return *(const uint8_t *)(p + 0x111); }
uint8_t mg_get_ldrb_w0_115(const char *p) { return *(const uint8_t *)(p + 0x115); }
uint8_t mg_get_ldrb_w0_13d(const char *p) { return *(const uint8_t *)(p + 0x13d); }
uint8_t mg_get_ldrb_w0_148(const char *p) { return *(const uint8_t *)(p + 0x148); }
uint8_t mg_get_ldrb_w0_158(const char *p) { return *(const uint8_t *)(p + 0x158); }
uint8_t mg_get_ldrb_w0_18c(const char *p) { return *(const uint8_t *)(p + 0x18c); }
uint8_t mg_get_ldrb_w0_1c(const char *p) { return *(const uint8_t *)(p + 0x1c); }
uint8_t mg_get_ldrb_w0_25(const char *p) { return *(const uint8_t *)(p + 0x25); }
uint8_t mg_get_ldrb_w0_28(const char *p) { return *(const uint8_t *)(p + 0x28); }
uint8_t mg_get_ldrb_w0_29(const char *p) { return *(const uint8_t *)(p + 0x29); }
uint8_t mg_get_ldrb_w0_38(const char *p) { return *(const uint8_t *)(p + 0x38); }
uint8_t mg_get_ldrb_w0_50(const char *p) { return *(const uint8_t *)(p + 0x50); }
uint8_t mg_get_ldrb_w0_5d(const char *p) { return *(const uint8_t *)(p + 0x5d); }
uint8_t mg_get_ldrb_w0_7f1(const char *p) { return *(const uint8_t *)(p + 0x7f1); }
uint8_t mg_get_ldrb_w0_90(const char *p) { return *(const uint8_t *)(p + 0x90); }
uint8_t mg_get_ldrb_w0_98(const char *p) { return *(const uint8_t *)(p + 0x98); }
uint8_t mg_get_ldrb_w0_a9(const char *p) { return *(const uint8_t *)(p + 0xa9); }
uint8_t mg_get_ldrb_w0_ac(const char *p) { return *(const uint8_t *)(p + 0xac); }
uint8_t mg_get_ldrb_w0_ad(const char *p) { return *(const uint8_t *)(p + 0xad); }
uint8_t mg_get_ldrb_w0_b0(const char *p) { return *(const uint8_t *)(p + 0xb0); }
uint8_t mg_get_ldrb_w0_c9(const char *p) { return *(const uint8_t *)(p + 0xc9); }
void mg_set_str_w1_10(char *p, uint32_t v) { *(uint32_t *)(p + 0x10) = v; }
void mg_set_str_w1_2e8(char *p, uint32_t v) { *(uint32_t *)(p + 0x2e8) = v; }
void mg_set_str_w1_4(char *p, uint32_t v) { *(uint32_t *)(p + 0x4) = v; }
void mg_set_str_w1_8(char *p, uint32_t v) { *(uint32_t *)(p + 0x8) = v; }
void mg_set_str_w1_e0(char *p, uint32_t v) { *(uint32_t *)(p + 0xe0) = v; }
void mg_set_str_x1_0(char *p, uint64_t v) { *(uint64_t *)(p + 0x0) = v; }
void mg_set_str_x1_10(char *p, uint64_t v) { *(uint64_t *)(p + 0x10) = v; }
void mg_set_str_x1_18(char *p, uint64_t v) { *(uint64_t *)(p + 0x18) = v; }
void mg_set_str_x1_1b0(char *p, uint64_t v) { *(uint64_t *)(p + 0x1b0) = v; }
void mg_set_str_x1_1d50(char *p, uint64_t v) { *(uint64_t *)(p + 0x1d50) = v; }
void mg_set_str_x1_1f8(char *p, uint64_t v) { *(uint64_t *)(p + 0x1f8) = v; }
void mg_set_str_x1_218(char *p, uint64_t v) { *(uint64_t *)(p + 0x218) = v; }
void mg_set_str_x1_368(char *p, uint64_t v) { *(uint64_t *)(p + 0x368) = v; }
void mg_set_str_x1_3b0(char *p, uint64_t v) { *(uint64_t *)(p + 0x3b0) = v; }
void mg_set_str_x1_8(char *p, uint64_t v) { *(uint64_t *)(p + 0x8) = v; }
void mg_set_str_x1_8c8(char *p, uint64_t v) { *(uint64_t *)(p + 0x8c8) = v; }
void mg_set_str_x1_a0(char *p, uint64_t v) { *(uint64_t *)(p + 0xa0) = v; }
void mg_set_str_x1_d8(char *p, uint64_t v) { *(uint64_t *)(p + 0xd8) = v; }
void mg_set_strb_w1_0(char *p, uint8_t v) { *(uint8_t *)(p + 0x0) = v; }
void mg_set_strb_w1_10(char *p, uint8_t v) { *(uint8_t *)(p + 0x10) = v; }
void mg_set_strb_w1_11(char *p, uint8_t v) { *(uint8_t *)(p + 0x11) = v; }
void mg_set_strb_w1_28(char *p, uint8_t v) { *(uint8_t *)(p + 0x28) = v; }
void mg_set_strb_w1_29(char *p, uint8_t v) { *(uint8_t *)(p + 0x29) = v; }
void mg_set_strb_w1_c8(char *p, uint8_t v) { *(uint8_t *)(p + 0xc8) = v; }
void mg_set_strh_w1_0(char *p, uint16_t v) { *(uint16_t *)(p + 0x0) = v; }
void mg_zero_str_wzr_18(char *p) { *(uint32_t *)(p + 0x18) = 0; }
void mg_zero_str_wzr_1b8(char *p) { *(uint32_t *)(p + 0x1b8) = 0; }
void mg_zero_str_wzr_1c(char *p) { *(uint32_t *)(p + 0x1c) = 0; }
void mg_zero_str_wzr_20(char *p) { *(uint32_t *)(p + 0x20) = 0; }
void mg_zero_str_wzr_2c0(char *p) { *(uint32_t *)(p + 0x2c0) = 0; }
void mg_zero_str_wzr_30(char *p) { *(uint32_t *)(p + 0x30) = 0; }
void mg_zero_str_wzr_378(char *p) { *(uint32_t *)(p + 0x378) = 0; }
void mg_zero_str_wzr_38(char *p) { *(uint32_t *)(p + 0x38) = 0; }
void mg_zero_str_wzr_58(char *p) { *(uint32_t *)(p + 0x58) = 0; }
void mg_zero_str_wzr_60(char *p) { *(uint32_t *)(p + 0x60) = 0; }
void mg_zero_str_wzr_b0(char *p) { *(uint32_t *)(p + 0xb0) = 0; }
void mg_zero_str_xzr_0(char *p) { *(uint64_t *)(p + 0x0) = 0; }
void mg_zero_str_xzr_150(char *p) { *(uint64_t *)(p + 0x150) = 0; }
void mg_zero_str_xzr_18(char *p) { *(uint64_t *)(p + 0x18) = 0; }
void mg_zero_str_xzr_20(char *p) { *(uint64_t *)(p + 0x20) = 0; }
void mg_zero_str_xzr_7d0(char *p) { *(uint64_t *)(p + 0x7d0) = 0; }
void mg_zero_strb_wzr_110(char *p) { *(uint8_t *)(p + 0x110) = 0; }
void mg_zero_strb_wzr_148(char *p) { *(uint8_t *)(p + 0x148) = 0; }
void mg_zero_strb_wzr_150(char *p) { *(uint8_t *)(p + 0x150) = 0; }
void mg_zero_strb_wzr_158(char *p) { *(uint8_t *)(p + 0x158) = 0; }
}
