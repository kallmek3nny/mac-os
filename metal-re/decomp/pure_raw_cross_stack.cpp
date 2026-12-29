/* Instruction-matching 100% PURE-RAW C++ decompilation across 26B131-arm64e
 * MetalPerformanceShadersGraph, libLLVM-32023, libLLVMContainer, libsrc2module,
 * AGXCompilerCore, Metal.framework, MetalTools, GPUToolsReplay, and AGX drivers:
 * llvm::object::Slice move ctor,
 * MLIR RegisteredOperationName::Model 36-byte copyProperties,
 * llvm::function_ref ccmp equality predicates, MemRefLayoutAttrInterface,
 * ElementsAttrInterface, RegionPerformanceInterface float constants,
 * CGPassManager/euf negative-offset MI thunks, and std::function flag setters.
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
/* MLIR MemRefLayoutAttrInterface / RegionOpCreator / ElementsAttrInterface */
void *prc_ldr_x1_0(const void *c, void *const *p) { (void)c; return *p; }
void *prc_ldr_x1_8(const void *c, const char *p) { (void)c; return *(void *const *)(p + 8); }
void *prc_ldr_x1_10(const void *c, const char *p) { (void)c; return *(void *const *)(p + 0x10); }
void *prc_ldr_x1_18(const void *c, const char *p) { (void)c; return *(void *const *)(p + 0x18); }
void *prc_ldr_x1_20(const void *c, const char *p) { (void)c; return *(void *const *)(p + 0x20); }
void *prc_ldr_x1_28(const void *c, const char *p) { (void)c; return *(void *const *)(p + 0x28); }
void *prc_ldr_x1_30(const void *c, const char *p) { (void)c; return *(void *const *)(p + 0x30); }
struct Pair64 { uint64_t a, b; };
Pair64 prc_ldp_x1_0(const void *c, const char *p)  { (void)c; return *(const Pair64 *)p; }
Pair64 prc_ldp_x1_8(const void *c, const char *p)  { (void)c; return *(const Pair64 *)(p + 8); }
Pair64 prc_ldp_x1_10(const void *c, const char *p) { (void)c; return *(const Pair64 *)(p + 0x10); }
Pair64 prc_ldp_x1_18(const void *c, const char *p) { (void)c; return *(const Pair64 *)(p + 0x18); }

/* subpaving / ret arg2, arg3 */
void *prc_ret_x2(void *a0, void *a1, void *a2) { (void)a0; (void)a1; return a2; }
void *prc_ret_x3(void *a0, void *a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; return a3; }

/* OpenCLDarwinGPU / Swift zero stores */
void prc_str_wzr_x2(void *a0, void *a1, uint32_t *p) { (void)a0; (void)a1; *p = 0U; }
void prc_str_xzr_x2(void *a0, void *a1, uint64_t *p) { (void)a0; (void)a1; *p = 0ULL; }
// Only the active word of an indirect result is set. The other variant
// models the space reserved by the caller without returning padding as data.
union BigZero1 { uint64_t value; uint64_t storage[3]; };
BigZero1 prc_str_xzr_x8(void) { BigZero1 result; result.value = 0; return result; }

/* RegionPerformanceInterface float constants */
float prc_fmov_1(void)  { return 1.0f; }
float prc_fmov_2(void)  { return 2.0f; }
float prc_fmov_4(void)  { return 4.0f; }
float prc_fmov_8(void)  { return 8.0f; }
float prc_fmov_16(void) { return 16.0f; }
float prc_fmov_32(void) { return 32.0f; }

/* MLIR RegisteredOperationName::Model 36-byte copyProperties (5 insns) */
struct __attribute__((packed, aligned(4))) Props36 { uint64_t q[4]; uint32_t tail; };
static_assert(sizeof(Props36) == 36);
void prc_copy_props_36(const void *c, Props36 *dst, const Props36 *src) { (void)c; *dst = *src; }
struct Props40 { uint64_t q[5]; };
void prc_copy_props_40(const void *c, Props40 *dst, const Props40 *src) { (void)c; *dst = *src; }
struct Props48 { uint64_t q[6]; };
void prc_copy_props_48(const void *c, Props48 *dst, const Props48 *src) { (void)c; *dst = *src; }

/* MLIR llvm::function_ref equality predicates (6 & 9 insns with ccmp!) */
struct KeyPair { uint64_t a; uint32_t b; };
bool prc_fref_eq_18_20(const KeyPair *const *ctx, const char *item) {
    const KeyPair *k = *ctx;
    return (*(const uint64_t *)(item + 0x18) == k->a) & (*(const uint32_t *)(item + 0x20) == k->b);
}
bool prc_fref_eq_8(const uint64_t *const *ctx, const char *item) {
    return *(const uint64_t *)(item + 8) == **ctx;
}
bool prc_fref_eq_10(const uint64_t *const *ctx, const char *item) {
    return *(const uint64_t *)(item + 0x10) == **ctx;
}
bool prc_fref_eq_18(const uint64_t *const *ctx, const char *item) {
    return *(const uint64_t *)(item + 0x18) == **ctx;
}

/* libLLVM-32023: llvm::object::Slice move ctor (10 insns RAW!) */
struct SliceVec { uint64_t a, b, c; };
void prc_llvm_slice_ctor(char *self, void *a1, uint32_t a2, uint32_t a3, SliceVec *src, uint32_t a5) {
    *(void **)self = a1;
    *(uint32_t *)(self + 8) = a2;
    *(uint32_t *)(self + 0xc) = a3;
    *(SliceVec *)(self + 0x10) = *src;
    src->b = 0ULL;
    src->c = 0ULL;
    src->a = 0ULL;
    *(uint32_t *)(self + 0x28) = a5;
}

char *prc_sub_8(char *p) { return p - 0x8; }
void *prc_ldur_neg_8(const char *p) { return *(void *const *)(p - 0x8); }
char *prc_sub_10(char *p) { return p - 0x10; }
void *prc_ldur_neg_10(const char *p) { return *(void *const *)(p - 0x10); }
char *prc_sub_18(char *p) { return p - 0x18; }
void *prc_ldur_neg_18(const char *p) { return *(void *const *)(p - 0x18); }
char *prc_sub_20(char *p) { return p - 0x20; }
void *prc_ldur_neg_20(const char *p) { return *(void *const *)(p - 0x20); }
char *prc_sub_28(char *p) { return p - 0x28; }
void *prc_ldur_neg_28(const char *p) { return *(void *const *)(p - 0x28); }
char *prc_sub_30(char *p) { return p - 0x30; }
void *prc_ldur_neg_30(const char *p) { return *(void *const *)(p - 0x30); }
char *prc_sub_38(char *p) { return p - 0x38; }
void *prc_ldur_neg_38(const char *p) { return *(void *const *)(p - 0x38); }
char *prc_sub_40(char *p) { return p - 0x40; }
void *prc_ldur_neg_40(const char *p) { return *(void *const *)(p - 0x40); }
char *prc_sub_48(char *p) { return p - 0x48; }
void *prc_ldur_neg_48(const char *p) { return *(void *const *)(p - 0x48); }
char *prc_sub_50(char *p) { return p - 0x50; }
void *prc_ldur_neg_50(const char *p) { return *(void *const *)(p - 0x50); }
char *prc_sub_60(char *p) { return p - 0x60; }
void *prc_ldur_neg_60(const char *p) { return *(void *const *)(p - 0x60); }
void prc_set_b1_8_0(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x0) = 1U; }
void prc_set_b1_8_8(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x8) = 1U; }
void prc_set_b1_8_10(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x10) = 1U; }
void prc_set_b1_8_18(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x18) = 1U; }
void prc_set_b1_8_20(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x20) = 1U; }
void prc_set_b1_8_28(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x28) = 1U; }
void prc_set_b1_8_30(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x30) = 1U; }
void prc_set_b1_8_38(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x38) = 1U; }
void prc_set_b1_8_40(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x40) = 1U; }
void prc_set_b1_8_48(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x48) = 1U; }
void prc_set_b1_8_50(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x50) = 1U; }
void prc_set_b1_8_58(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x58) = 1U; }
void prc_set_b1_8_60(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x60) = 1U; }
void prc_set_b1_8_68(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x68) = 1U; }
void prc_set_b1_8_70(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x70) = 1U; }
void prc_set_b1_8_78(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x78) = 1U; }
void prc_set_b1_8_80(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x80) = 1U; }
void prc_set_b1_8_88(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x88) = 1U; }
void prc_set_b1_8_90(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x90) = 1U; }
void prc_set_b1_8_98(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x98) = 1U; }
void prc_set_b1_8_a0(const char *self) { *(*(uint8_t *const *)(self + 8) + 0xa0) = 1U; }
void prc_set_b1_8_a8(const char *self) { *(*(uint8_t *const *)(self + 8) + 0xa8) = 1U; }
void prc_set_b1_8_b0(const char *self) { *(*(uint8_t *const *)(self + 8) + 0xb0) = 1U; }
void prc_set_b1_8_b8(const char *self) { *(*(uint8_t *const *)(self + 8) + 0xb8) = 1U; }
void prc_set_b1_8_c0(const char *self) { *(*(uint8_t *const *)(self + 8) + 0xc0) = 1U; }
void prc_set_b1_8_c8(const char *self) { *(*(uint8_t *const *)(self + 8) + 0xc8) = 1U; }
void prc_set_b1_8_d0(const char *self) { *(*(uint8_t *const *)(self + 8) + 0xd0) = 1U; }
void prc_set_b1_8_d8(const char *self) { *(*(uint8_t *const *)(self + 8) + 0xd8) = 1U; }
void prc_set_b1_8_e0(const char *self) { *(*(uint8_t *const *)(self + 8) + 0xe0) = 1U; }
void prc_set_b1_8_e8(const char *self) { *(*(uint8_t *const *)(self + 8) + 0xe8) = 1U; }
void prc_set_b1_8_f0(const char *self) { *(*(uint8_t *const *)(self + 8) + 0xf0) = 1U; }
void prc_set_b1_8_f8(const char *self) { *(*(uint8_t *const *)(self + 8) + 0xf8) = 1U; }
void prc_set_b1_8_100(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x100) = 1U; }
void prc_set_b1_8_108(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x108) = 1U; }
void prc_set_b1_8_110(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x110) = 1U; }
void prc_set_b1_8_118(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x118) = 1U; }
void prc_set_b1_8_120(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x120) = 1U; }
void prc_set_b1_8_128(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x128) = 1U; }
void prc_set_b1_8_130(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x130) = 1U; }
void prc_set_b1_8_138(const char *self) { *(*(uint8_t *const *)(self + 8) + 0x138) = 1U; }
}
