/* Instruction-matching C++ decompilation of 26B131-arm64e libsrc2module.dylib
 * (clang::AlwaysInlineAttr::printPretty, clang::CDeclAttr::printPretty,
 * clang::AlignedAttr::getSpelling, clang::ASTContext::getBaseElementType,
 * clang::ASTContext::setTemplateOrSpecializationInfo,
 * clang::RecursiveASTVisitor::TraverseFunctionNoProtoTypeLoc,
 * DarwinTargetInfo, and clang::TemplateTemplateParmDecl).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern const char s2m_s0[] __attribute__((visibility("hidden")));
extern const char s2m_s1[] __attribute__((visibility("hidden")));
extern const char *const s2m_tbl[] __attribute__((visibility("hidden")));
void s2m_fn2(void *a, const void *b);
void s2m_fn3w(void *a, void *b, uint32_t c);
void s2m_fn5(void *a, void *b, void *c, void *d, void *e);
void *s2m_ret1(void *a);
void *s2m_ret2(void *a, void *b);
void s2m_fn3(void *a, void *b, void *c);

/* x25: clang::AlwaysInlineAttr::printPretty (10 insns) */
void s2m_attr_print_2way(const char *attr, void *os) {
    uint8_t idx = *(const uint8_t *)(attr + 0x12) & 0xfU;
    s2m_fn2(os, idx == 0 ? s2m_s0 : s2m_s1);
}
/* x17: clang::CDeclAttr::printPretty (8 insns) */
void s2m_attr_print_tbl(const char *attr, void *os) {
    uint8_t idx = *(const uint8_t *)(attr + 0x12) & 0xfU;
    s2m_fn2(os, s2m_tbl[idx]);
}
/* x11: clang::AlignedAttr::getSpelling (6 insns) */
const char *s2m_attr_get_spelling(const char *attr) {
    uint8_t idx = *(const uint8_t *)(attr + 0x12) & 0xfU;
    return s2m_tbl[idx];
}
/* x13: clang::ASTContext::getBaseElementType (2 insns) */
void s2m_ast_base_elem(void *self, const char *ty) {
    s2m_fn2(self, *(void *const *)(ty + 0x20));
}
/* x10: clang::TemplateTemplateParmDecl (2 insns) */
void s2m_trunc_w2(void *a, void *b, uint64_t c) {
    s2m_fn3w(a, b, (uint32_t)c);
}
/* x10: DarwinTargetInfo (5 insns) */
void s2m_darwin_target(char *self, void *a1, void *a2, void *a3) {
    s2m_fn5(a3, a1, a2, self + 0xb0, self + 0xc0);
}
/* x8: clang::ASTContext::setTemplateOrSpecializationInfo (15 insns) */
void s2m_ast_set_tmpl(char *self, void *key, void *val) {
    void *k = key;
    char *slot = (char *)s2m_ret2(self + 0x5c0, &k);
    *(void **)(slot + 8) = val;
}
/* x9: clang::RecursiveASTVisitor::TraverseFunctionNoProtoTypeLoc (18 insns) */
struct TypeLocPair { char *ty; void *data; };
void s2m_rav_traverse(void *self, TypeLocPair tl) {
    void *inner = *(void *const *)(tl.ty + 0x18);
    void *next_data = s2m_ret1(&tl);
    s2m_fn3(self, inner, next_data);
}
}
