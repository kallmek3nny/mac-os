/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * libsrc2module.dylib (Apple's Metal Shading Language Clang frontend:
 * clang::DeclContext::containsDecl, llvm::array_pod_sort_comparator<u32/u64>,
 * clang::TagDecl & TypedefNameDecl redeclaration chain accessors,
 * ARM64TargetInfo::getEHDataRegisterNumber, MachO::IsUnwindTablesDefault,
 * UsingDirectiveDecl::getSourceRange, TargetInfo::getGCCAddlRegNames,
 * and pure-raw Clang/MSL AST accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

struct DeclCtxNode { uint64_t pad00; uint64_t nextInCtx; uint64_t dcPtr; };
struct DeclCtx { uint8_t pad00[0x18]; const DeclCtxNode *lastDecl; };

bool s2m_declctx_contains_decl(const DeclCtx *self, const DeclCtxNode *d) {
    uint64_t raw = d->dcPtr;
    const DeclCtx *dc = (const DeclCtx *)(raw & ~3ULL);
    if (raw & 2ULL)
        dc = *(const DeclCtx *const *)((const char *)dc + 8);
    if (dc != self)
        return false;
    if (d->nextInCtx <= 3ULL)
        return d == self->lastDecl;
    return true;
}

void s2m_target_gcc_addl_reg_names(const void *self, void **outPtr, uint32_t *outCnt) {
    (void)self;
    *outPtr = nullptr;
    *outCnt = 0;
}

bool s2m_macho_unwind_tables_default(const char *self) {
    return *(const uint32_t *)(self + 0x28) == 0x14U;
}

int s2m_pod_cmp_u32(const uint32_t *a, const uint32_t *b) {
    uint32_t x = *a, y = *b;
    if (x == y) return 0;
    return (x < y) ? -1 : 1;
}

int s2m_pod_cmp_u64(const uint64_t *a, const uint64_t *b) {
    uint64_t x = *a, y = *b;
    if (x == y) return 0;
    return (x < y) ? -1 : 1;
}

void *s2m_redecl_next_58(const char *self) {
    return (void *)(*(const uint64_t *)(self + 0x58) & ~3ULL);
}
void *s2m_redecl_prev_58(const char *self) {
    uint64_t v = *(const uint64_t *)(self + 0x58);
    return (v & 2ULL) ? nullptr : (void *)(v & ~3ULL);
}
void *s2m_redecl_next_38(const char *self) {
    return (void *)(*(const uint64_t *)(self + 0x38) & ~3ULL);
}
void *s2m_redecl_prev_38(const char *self) {
    uint64_t v = *(const uint64_t *)(self + 0x38);
    return (v & 2ULL) ? nullptr : (void *)(v & ~3ULL);
}

int s2m_arm64_eh_data_reg(const void *self, uint32_t regNo) {
    (void)self;
    if (regNo == 0) return 0;
    return (regNo == 1) ? 1 : -1;
}

uint64_t s2m_using_dir_src_range(const char *self) {
    uint64_t lo = *(const uint32_t *)(self + 0x28);
    uint64_t hi = *(const uint32_t *)(self + 0x18);
    return lo | (hi << 32);
}

bool s2m_nacl_check_cc(const void *self, uint32_t cc) {
    (void)self;
    return cc != 9U && cc != 0U;
}

char *s2m_add_x0_10(char *p) { return p + 0x10; }
char *s2m_add_x0_158(char *p) { return p + 0x158; }
char *s2m_add_x0_160(char *p) { return p + 0x160; }
char *s2m_add_x0_18(char *p) { return p + 0x18; }
uint16_t s2m_get_ldrh_w0_2(const char *p) { return *(const uint16_t *)(p + 0x2); }
uint32_t s2m_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t s2m_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t s2m_const_w0_19(void) { return (uint32_t)25LL; }
uint32_t s2m_const_w0_1d(void) { return (uint32_t)29LL; }
uint32_t s2m_const_w0_1f(void) { return (uint32_t)31LL; }
uint32_t s2m_const_w0_2(void) { return (uint32_t)2LL; }
uint32_t s2m_const_w0_20(void) { return (uint32_t)32LL; }
uint32_t s2m_const_w0_3(void) { return (uint32_t)3LL; }
uint32_t s2m_const_w0_4(void) { return (uint32_t)4LL; }
uint32_t s2m_const_w0_5(void) { return (uint32_t)5LL; }
uint32_t s2m_const_w0_7(void) { return (uint32_t)7LL; }
uint32_t s2m_const_w0_d(void) { return (uint32_t)13LL; }
uint32_t s2m_const_w0_m1(void) { return (uint32_t)-1LL; }
uint32_t s2m_get_ldr_w0_10(const char *p) { return *(const uint32_t *)(p + 0x10); }
uint32_t s2m_get_ldr_w0_1c(const char *p) { return *(const uint32_t *)(p + 0x1c); }
uint32_t s2m_get_ldr_w0_e0(const char *p) { return *(const uint32_t *)(p + 0xe0); }
uint64_t s2m_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t s2m_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t s2m_get_ldr_x0_1e8(const char *p) { return *(const uint64_t *)(p + 0x1e8); }
uint64_t s2m_get_ldr_x0_28(const char *p) { return *(const uint64_t *)(p + 0x28); }
uint64_t s2m_get_ldr_x0_30(const char *p) { return *(const uint64_t *)(p + 0x30); }
uint64_t s2m_get_ldr_x0_3d10(const char *p) { return *(const uint64_t *)(p + 0x3d10); }
uint64_t s2m_get_ldr_x0_3d78(const char *p) { return *(const uint64_t *)(p + 0x3d78); }
uint64_t s2m_get_ldr_x0_48(const char *p) { return *(const uint64_t *)(p + 0x48); }
uint64_t s2m_get_ldr_x0_50(const char *p) { return *(const uint64_t *)(p + 0x50); }
uint64_t s2m_get_ldr_x0_58(const char *p) { return *(const uint64_t *)(p + 0x58); }
uint64_t s2m_get_ldr_x0_8(const char *p) { return *(const uint64_t *)(p + 0x8); }
uint64_t s2m_get_ldr_x0_c8(const char *p) { return *(const uint64_t *)(p + 0xc8); }
uint8_t s2m_get_ldrb_w0_43(const char *p) { return *(const uint8_t *)(p + 0x43); }
uint8_t s2m_get_ldrb_w0_44(const char *p) { return *(const uint8_t *)(p + 0x44); }
void s2m_set_str_x1_10(char *p, uint64_t v) { *(uint64_t *)(p + 0x10) = v; }
void s2m_set_str_x1_18(char *p, uint64_t v) { *(uint64_t *)(p + 0x18) = v; }
void s2m_set_str_x1_48(char *p, uint64_t v) { *(uint64_t *)(p + 0x48) = v; }
void s2m_set_str_x1_58(char *p, uint64_t v) { *(uint64_t *)(p + 0x58) = v; }
void s2m_set_str_x1_68(char *p, uint64_t v) { *(uint64_t *)(p + 0x68) = v; }
void s2m_set_str_x1_b8(char *p, uint64_t v) { *(uint64_t *)(p + 0xb8) = v; }
void s2m_zero_str_xzr_0(char *p) { *(uint64_t *)(p + 0x0) = 0; }
void s2m_zero_str_xzr_50(char *p) { *(uint64_t *)(p + 0x50) = 0; }
void s2m_zero_str_xzr_68(char *p) { *(uint64_t *)(p + 0x68) = 0; }
void s2m_zero_str_xzr_8(char *p) { *(uint64_t *)(p + 0x8) = 0; }
}
