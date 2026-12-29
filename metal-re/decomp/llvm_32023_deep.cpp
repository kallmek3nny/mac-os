/* Instruction-matching C++ decompilation of 26B131-arm64e
 * libLLVM-32023.dylib (llvm::ARMAttributeParser::* attribute parsers,
 * llvm::Attribute::getNameFromAttrKind, TargetLoweringObjectFileWasm
 * report_fatal_error, MemoryDepChecker::Dependence::isSafeForVectorization).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char l3d_str[];
extern const char *l3d_str_tbl[];
extern uint64_t l3d_len_tbl[];
extern uint32_t l3d_u32_tbl[];
[[noreturn]] void l3d_fatal_fn(const char *msg, bool genCrashDiag);
void l3d_parse_str_attr(void *self, const char *name, uint64_t tag, const char **tbl, uint32_t cnt);

/* x13: report_fatal_error noreturn (7 insns) */
[[noreturn]] void l3d_report_fatal(void) {
    l3d_fatal_fn(l3d_str, true);
}

/* x41+: ARMAttributeParser count=2,3,4,5,6,7,8 (7 insns each) */
void l3d_arm_attr_2(void *self, uint64_t tag) { l3d_parse_str_attr(self, l3d_str, tag, l3d_str_tbl, 2U); }
void l3d_arm_attr_3(void *self, uint64_t tag) { l3d_parse_str_attr(self, l3d_str, tag, l3d_str_tbl, 3U); }
void l3d_arm_attr_4(void *self, uint64_t tag) { l3d_parse_str_attr(self, l3d_str, tag, l3d_str_tbl, 4U); }
void l3d_arm_attr_5(void *self, uint64_t tag) { l3d_parse_str_attr(self, l3d_str, tag, l3d_str_tbl, 5U); }
void l3d_arm_attr_6(void *self, uint64_t tag) { l3d_parse_str_attr(self, l3d_str, tag, l3d_str_tbl, 6U); }

/* x14: llvm::Attribute::getNameFromAttrKind (7 insns) */
struct StrRef { const char *ptr; uint64_t len; };
StrRef l3d_attr_name_from_kind(uint32_t kind) {
    uint64_t len = l3d_len_tbl[kind];
    const char *ptr = l3d_str_tbl[kind];
    return { ptr, len };
}

/* x8: MemoryDepChecker::Dependence::isSafeForVectorization (4 insns) */
uint32_t l3d_u32_table_lookup(uint32_t kind) {
    return l3d_u32_tbl[kind];
}

struct StrRef2 { const char *ptr; uint64_t len; };
StrRef2 l3d_strref_1(void) { return { l3d_str, 1ULL }; }
StrRef2 l3d_strref_2(void) { return { l3d_str, 2ULL }; }
StrRef2 l3d_strref_3(void) { return { l3d_str, 3ULL }; }
StrRef2 l3d_strref_4(void) { return { l3d_str, 4ULL }; }
StrRef2 l3d_strref_5(void) { return { l3d_str, 5ULL }; }
StrRef2 l3d_strref_6(void) { return { l3d_str, 6ULL }; }
StrRef2 l3d_strref_7(void) { return { l3d_str, 7ULL }; }
StrRef2 l3d_strref_8(void) { return { l3d_str, 8ULL }; }
StrRef2 l3d_strref_9(void) { return { l3d_str, 9ULL }; }
StrRef2 l3d_strref_10(void) { return { l3d_str, 10ULL }; }
StrRef2 l3d_strref_11(void) { return { l3d_str, 11ULL }; }
StrRef2 l3d_strref_12(void) { return { l3d_str, 12ULL }; }
StrRef2 l3d_strref_13(void) { return { l3d_str, 13ULL }; }
StrRef2 l3d_strref_14(void) { return { l3d_str, 14ULL }; }
StrRef2 l3d_strref_15(void) { return { l3d_str, 15ULL }; }
StrRef2 l3d_strref_16(void) { return { l3d_str, 16ULL }; }
StrRef2 l3d_strref_17(void) { return { l3d_str, 17ULL }; }
StrRef2 l3d_strref_18(void) { return { l3d_str, 18ULL }; }
StrRef2 l3d_strref_19(void) { return { l3d_str, 19ULL }; }
StrRef2 l3d_strref_20(void) { return { l3d_str, 20ULL }; }
StrRef2 l3d_strref_21(void) { return { l3d_str, 21ULL }; }
StrRef2 l3d_strref_22(void) { return { l3d_str, 22ULL }; }
StrRef2 l3d_strref_23(void) { return { l3d_str, 23ULL }; }
StrRef2 l3d_strref_24(void) { return { l3d_str, 24ULL }; }
StrRef2 l3d_strref_25(void) { return { l3d_str, 25ULL }; }
StrRef2 l3d_strref_26(void) { return { l3d_str, 26ULL }; }
StrRef2 l3d_strref_27(void) { return { l3d_str, 27ULL }; }
StrRef2 l3d_strref_28(void) { return { l3d_str, 28ULL }; }
StrRef2 l3d_strref_29(void) { return { l3d_str, 29ULL }; }
StrRef2 l3d_strref_30(void) { return { l3d_str, 30ULL }; }
StrRef2 l3d_strref_31(void) { return { l3d_str, 31ULL }; }
StrRef2 l3d_strref_32(void) { return { l3d_str, 32ULL }; }
}
