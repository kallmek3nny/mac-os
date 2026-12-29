/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * libGPUCompilerImpl-32023.dylib (Apple's Metal AIR lowering & runtime linker:
 * llvm::airnt::Packer::shouldOptimizeExternalReferences,
 * llvm::airnt::TranslatorPlugin::toBitcodeVersion,
 * llvm::air::ArchiveWriter::getLinkerMemberSize, llvm::air::MetalType constructors,
 * llvm::air::MetalDefinedSymb::getAIRVersion, llvm::airstitcher::Use::{getOperandNo,
 * isControlDep}, llvm::air::AIRInfoFinder::reset, _AIRNTGet* opaque defaults,
 * and pure-raw AIR compiler accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

bool gci_airnt_should_opt_ext_refs(const char *self) {
    uint32_t a = *(const uint32_t *)(self + 0x68);
    if ((a & ~1U) == 2U) return true;
    uint32_t b = *(const uint32_t *)(self + 0x6c);
    if ((b & ~1U) == 2U) return true;
    uint32_t c = *(const uint32_t *)(self + 0x70);
    if ((c & ~1U) == 2U) return true;
    uint32_t d = *(const uint32_t *)(self + 0x74);
    return (d & ~1U) == 2U;
}

uint32_t gci_airnt_to_bitcode_version(const void *self, uint32_t v) {
    (void)self;
    uint32_t hi = (v == 0xf3eU) ? 4U : ((v == 0x7919U) ? 5U : 6U);
    uint32_t lo = (v == 0xe10U) ? 1U : ((v == 0xe76U) ? 2U : 3U);
    return ((int)v > 0xf3d) ? hi : lo;
}

void gci_airnt_get_ver_default(void *a, uint32_t *b, uint32_t *c, uint32_t *d) {
    (void)a; *b = 0; *c = 0; *d = 0;
}
void gci_airnt_get_impls_default(void *a, void *b, void *c, uint64_t *d, uint64_t *e) {
    (void)a; (void)b; (void)c; *d = 0; *e = 0;
}
void gci_airnt_get_archs_default(void *a, uint64_t *b, uint64_t *c, uint64_t *d) {
    (void)a; *b = 0; *c = 0; *d = 0;
}

size_t gci_archive_linker_member_size(void *self, void *a1, size_t s1, void *a3, size_t s2) {
    (void)self; (void)a1; (void)a3;
    if (s2 == 0) return 0;
    return ((s1 + 0x43UL) & ~7UL) + (s2 & ~7UL) + 8UL;
}

struct MetalTypeRet { uint64_t a, b, c, d, e; };
MetalTypeRet gci_metal_type_inline(uint32_t kind) {
    MetalTypeRet r;
    r.a = (uint64_t)kind << 1;
    return r;
}
MetalTypeRet gci_metal_type_inline_ptr1(uint64_t a, uint64_t b, uint64_t c) {
    MetalTypeRet r;
    r.a = 0x478ULL; r.b = b; r.c = a; r.e = c;
    return r;
}
MetalTypeRet gci_metal_type_inline_ptr2(uint64_t a, uint64_t b, uint64_t c, uint64_t d) {
    MetalTypeRet r;
    r.a = 0x78ULL; r.b = c; r.c = a; r.d = b; r.e = d;
    return r;
}
MetalTypeRet gci_metal_type_array(uint64_t a, uint64_t b, uint64_t c) {
    MetalTypeRet r;
    r.a = a | 1ULL; r.b = b; r.e = c;
    return r;
}

struct Pair64 { uint64_t a, b; };
Pair64 gci_metal_defined_symb_air_ver(const char *const *self) {
    const char *p = *self;
    return { *(const uint64_t *)(p + 0x50), *(const uint64_t *)(p + 0x58) };
}

uint32_t gci_airstitcher_use_opno(const char *self) {
    const char *user = *(const char *const *)(self + 8);
    const char *base = *(const char *const *)(user + 0x18);
    return (uint32_t)(((uint64_t)self - (uint64_t)base) >> 5);
}

bool gci_airstitcher_use_is_ctrl_dep(const char *self) {
    const char *user = *(const char *const *)(self + 8);
    const char *base = *(const char *const *)(user + 0x18);
    uint32_t opno = (uint32_t)(((uint64_t)self - (uint64_t)base) >> 5);
    return *(const uint32_t *)(user + 0x30) <= opno;
}

void gci_air_info_finder_reset(char *self) {
    *(uint32_t *)(self + 0x80) = 0;
    *(uint32_t *)(self + 0xb0) = 0;
    *(uint32_t *)(self + 0x8) = 0;
    *(uint32_t *)(self + 0xd0) = 0;
    *(uint32_t *)(self + 0x170) = 0;
    *(uint32_t *)(self + 0x1a0) = 0;
    *(uint32_t *)(self + 0x1d0) = 0;
    *(uint32_t *)(self + 0x200) = 0;
}

uint32_t gci_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t gci_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t gci_const_w0_409(void) { return (uint32_t)1033LL; }
uint32_t gci_const_w0_e10(void) { return (uint32_t)3600LL; }
uint64_t gci_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t gci_const_x0_m2(void) { return (uint64_t)-2LL; }
uint64_t gci_get_ldr_x0_0(const char *p) { return *(const uint64_t *)(p + 0x0); }
}
