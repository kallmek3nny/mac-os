/* Instruction-matching C++ decompilation of 26B131-arm64e
 * libsrc2module.dylib (clang::*Attr::printPretty across 140+ Clang attributes,
 * clang::AlignedAttr::getSpelling, clang::comments::ParamCommandComment,
 * and Clang/MSL StringRef constant name getters).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char s2d_str0[] __attribute__((visibility("hidden")));
extern char s2d_str1[] __attribute__((visibility("hidden")));
extern const char *s2d_str_tbl[] __attribute__((visibility("hidden")));
void s2d_os_write(void *os, const char *s);

/* x96: clang::*Attr::printPretty constant string (4 insns) */
void s2d_attr_print_pretty(const void *self, void *os) {
    (void)self;
    s2d_os_write(os, s2d_str0);
}

/* x25: clang::AlwaysInlineAttr::printPretty 2-spelling select (10 insns) */
void s2d_attr_print_pretty_2(const uint8_t *self, void *os) {
    const char *s = ((self[0x12] & 0xfU) == 0U) ? s2d_str1 : s2d_str0;
    s2d_os_write(os, s);
}

/* x17: clang::CDeclAttr::printPretty table lookup (8 insns) */
void s2d_attr_print_pretty_tbl(const uint8_t *self, void *os) {
    s2d_os_write(os, s2d_str_tbl[self[0x12] & 0xfU]);
}

/* x15: clang::comments::ParamCommandComment string table lookup (4 insns) */
const char *s2d_ptr_table_lookup(uint32_t idx) {
    return s2d_str_tbl[idx];
}

/* x11: clang::AlignedAttr::getSpelling (6 insns) */
const char *s2d_attr_get_spelling(const uint8_t *self) {
    return s2d_str_tbl[self[0x12] & 0xfU];
}

struct StrRef { const char *ptr; uint64_t len; };

StrRef s2d_strref_1(void) { return { s2d_str0, 1ULL }; }
StrRef s2d_strref_2(void) { return { s2d_str0, 2ULL }; }
StrRef s2d_strref_3(void) { return { s2d_str0, 3ULL }; }
StrRef s2d_strref_4(void) { return { s2d_str0, 4ULL }; }
StrRef s2d_strref_5(void) { return { s2d_str0, 5ULL }; }
StrRef s2d_strref_6(void) { return { s2d_str0, 6ULL }; }
StrRef s2d_strref_7(void) { return { s2d_str0, 7ULL }; }
StrRef s2d_strref_8(void) { return { s2d_str0, 8ULL }; }
StrRef s2d_strref_9(void) { return { s2d_str0, 9ULL }; }
StrRef s2d_strref_10(void) { return { s2d_str0, 10ULL }; }
StrRef s2d_strref_11(void) { return { s2d_str0, 11ULL }; }
StrRef s2d_strref_12(void) { return { s2d_str0, 12ULL }; }
StrRef s2d_strref_13(void) { return { s2d_str0, 13ULL }; }
StrRef s2d_strref_14(void) { return { s2d_str0, 14ULL }; }
StrRef s2d_strref_15(void) { return { s2d_str0, 15ULL }; }
StrRef s2d_strref_16(void) { return { s2d_str0, 16ULL }; }
StrRef s2d_strref_17(void) { return { s2d_str0, 17ULL }; }
StrRef s2d_strref_18(void) { return { s2d_str0, 18ULL }; }
StrRef s2d_strref_19(void) { return { s2d_str0, 19ULL }; }
StrRef s2d_strref_20(void) { return { s2d_str0, 20ULL }; }
StrRef s2d_strref_21(void) { return { s2d_str0, 21ULL }; }
StrRef s2d_strref_22(void) { return { s2d_str0, 22ULL }; }
StrRef s2d_strref_23(void) { return { s2d_str0, 23ULL }; }
StrRef s2d_strref_24(void) { return { s2d_str0, 24ULL }; }
StrRef s2d_strref_25(void) { return { s2d_str0, 25ULL }; }
StrRef s2d_strref_26(void) { return { s2d_str0, 26ULL }; }
StrRef s2d_strref_27(void) { return { s2d_str0, 27ULL }; }
StrRef s2d_strref_28(void) { return { s2d_str0, 28ULL }; }
StrRef s2d_strref_29(void) { return { s2d_str0, 29ULL }; }
StrRef s2d_strref_30(void) { return { s2d_str0, 30ULL }; }
StrRef s2d_strref_31(void) { return { s2d_str0, 31ULL }; }
StrRef s2d_strref_32(void) { return { s2d_str0, 32ULL }; }
}
