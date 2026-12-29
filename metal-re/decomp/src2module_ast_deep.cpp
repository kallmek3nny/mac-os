/* Instruction-matching C++ decompilation of 26B131-arm64e libsrc2module.dylib
 * (clang::ASTContext map setters across member offsets and
 * DarwinTargetInfo::isValidSectionSpecifier 20-insn wrappers).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
void *s2d_map_op(void *map, void *key_ptr);
struct BigRet { uint64_t a, b, c; };
BigRet s2d_parse_sec(const char *p, uint64_t n, void *a, void *b, void *c, void *d, void *e);

/* x9 (20 insns): DarwinTargetInfo::isValidSectionSpecifier */
struct StrRef { const char *p; uint64_t n; };
BigRet s2d_darwin_sec_spec(const void *self, const char *p, uint64_t n) {
    (void)self;
    StrRef seg = { nullptr, 0ULL };
    StrRef sec = { nullptr, 0ULL };
    uint32_t taa = 0U;
    uint32_t stub = 0U;
    uint8_t has_taa = 0U;
    return s2d_parse_sec(p, n, &seg, &sec, &taa, &has_taa, &stub);
}

void s2d_ast_set_430(char *self, void *key, void *val) {
    void *k = key;
    char *slot = (char *)s2d_map_op(self + 0x430, &k);
    *(void **)(slot + 8) = val;
}
void s2d_ast_set_460(char *self, void *key, void *val) {
    void *k = key;
    char *slot = (char *)s2d_map_op(self + 0x460, &k);
    *(void **)(slot + 8) = val;
}
void s2d_ast_set_478(char *self, void *key, void *val) {
    void *k = key;
    char *slot = (char *)s2d_map_op(self + 0x478, &k);
    *(void **)(slot + 8) = val;
}
void s2d_ast_set_5c0(char *self, void *key, void *val) {
    void *k = key;
    char *slot = (char *)s2d_map_op(self + 0x5c0, &k);
    *(void **)(slot + 8) = val;
}
void s2d_ast_set_5d8(char *self, void *key, void *val) {
    void *k = key;
    char *slot = (char *)s2d_map_op(self + 0x5d8, &k);
    *(void **)(slot + 8) = val;
}
void s2d_ast_set_5f0(char *self, void *key, void *val) {
    void *k = key;
    char *slot = (char *)s2d_map_op(self + 0x5f0, &k);
    *(void **)(slot + 8) = val;
}
void s2d_ast_set_608(char *self, void *key, void *val) {
    void *k = key;
    char *slot = (char *)s2d_map_op(self + 0x608, &k);
    *(void **)(slot + 8) = val;
}
}
