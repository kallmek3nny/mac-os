/* Instruction-matching C++ decompilation of 26B131-arm64e
 * libLLVMContainer.dylib (__throw_bad_array_new_length noreturn stubs,
 * llvm::report_fatal_error wrappers, llvm::cl::opt::printOptionInfo,
 * MachineFunctionAnalysis::getAnalysisUsage, ObjCARCAliasAnalysis::
 * getAdjustedAnalysisPointer).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char lcd_msg[];
extern char lcd_id[];
[[noreturn]] void lcd_throw_fn(void);
[[noreturn]] void lcd_fatal_fn(const char *msg, bool genCrashDiag);
void lcd_print_opt_info(void *parser, const void *opt, void *os);
void lcd_add_req(void *au, void *id);

/* x263: noreturn throw stub (4 insns) */
[[noreturn]] void lcd_throw_stub(void) {
    lcd_throw_fn();
}

/* x38: MCJIT / LLVM report_fatal_error noreturn (7 insns) */
[[noreturn]] void lcd_report_fatal(void) {
    lcd_fatal_fn(lcd_msg, true);
}

/* x25: llvm::cl::opt::printOptionInfo (4 insns) */
void lcd_cl_print_opt_info(char *self, void *os) {
    lcd_print_opt_info(self + 0x58, self, os);
}

/* x20: MachineFunctionAnalysis::getAnalysisUsage (6 insns) */
void lcd_mf_analysis_usage(const void *self, char *au) {
    (void)self;
    au[0x348] = 1;
    lcd_add_req(au, lcd_id);
}

/* x13: ObjCARCAliasAnalysis::getAdjustedAnalysisPointer (8 insns) */
char *lcd_objcarc_adjusted_ptr(char *self, const void *id) {
    return (id == lcd_id) ? (self + 0x20) : self;
}

struct StrRef2 { const char *ptr; uint64_t len; };
StrRef2 lcd_strref_1(void) { return { lcd_msg, 1ULL }; }
StrRef2 lcd_strref_2(void) { return { lcd_msg, 2ULL }; }
StrRef2 lcd_strref_3(void) { return { lcd_msg, 3ULL }; }
StrRef2 lcd_strref_4(void) { return { lcd_msg, 4ULL }; }
StrRef2 lcd_strref_5(void) { return { lcd_msg, 5ULL }; }
StrRef2 lcd_strref_6(void) { return { lcd_msg, 6ULL }; }
StrRef2 lcd_strref_7(void) { return { lcd_msg, 7ULL }; }
StrRef2 lcd_strref_8(void) { return { lcd_msg, 8ULL }; }
StrRef2 lcd_strref_9(void) { return { lcd_msg, 9ULL }; }
StrRef2 lcd_strref_10(void) { return { lcd_msg, 10ULL }; }
StrRef2 lcd_strref_11(void) { return { lcd_msg, 11ULL }; }
StrRef2 lcd_strref_12(void) { return { lcd_msg, 12ULL }; }
StrRef2 lcd_strref_13(void) { return { lcd_msg, 13ULL }; }
StrRef2 lcd_strref_14(void) { return { lcd_msg, 14ULL }; }
StrRef2 lcd_strref_15(void) { return { lcd_msg, 15ULL }; }
StrRef2 lcd_strref_16(void) { return { lcd_msg, 16ULL }; }
StrRef2 lcd_strref_17(void) { return { lcd_msg, 17ULL }; }
StrRef2 lcd_strref_18(void) { return { lcd_msg, 18ULL }; }
StrRef2 lcd_strref_19(void) { return { lcd_msg, 19ULL }; }
StrRef2 lcd_strref_20(void) { return { lcd_msg, 20ULL }; }
StrRef2 lcd_strref_21(void) { return { lcd_msg, 21ULL }; }
StrRef2 lcd_strref_22(void) { return { lcd_msg, 22ULL }; }
StrRef2 lcd_strref_23(void) { return { lcd_msg, 23ULL }; }
StrRef2 lcd_strref_24(void) { return { lcd_msg, 24ULL }; }
StrRef2 lcd_strref_25(void) { return { lcd_msg, 25ULL }; }
StrRef2 lcd_strref_26(void) { return { lcd_msg, 26ULL }; }
StrRef2 lcd_strref_27(void) { return { lcd_msg, 27ULL }; }
StrRef2 lcd_strref_28(void) { return { lcd_msg, 28ULL }; }
StrRef2 lcd_strref_29(void) { return { lcd_msg, 29ULL }; }
StrRef2 lcd_strref_30(void) { return { lcd_msg, 30ULL }; }
StrRef2 lcd_strref_31(void) { return { lcd_msg, 31ULL }; }
StrRef2 lcd_strref_32(void) { return { lcd_msg, 32ULL }; }
}
