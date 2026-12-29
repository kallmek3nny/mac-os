/* Instruction-matching C++ decompilation of 26B131-arm64e libLLVMContainer.dylib
 * (pure-raw llvm::cl::parser<Enum>::{getOption,getDescription,getOptionValue} &
 * llvm::cl::opt<Enum>::getValueExpectedFlagDefault, ObjCARCAliasAnalysis,
 * GlobalOpt::getAnalysisUsage, cl::list::printOptionInfo, and llvm::Type::get*PtrTy).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char lc3_id __attribute__((visibility("hidden")));
void lc3_fn2(void *a, void *b);
void lc3_fn2w(void *a, uint32_t b);
void lc3_fn3(void *a, void *b, void *c);

/* x9 (5 insns PURE RAW): llvm::cl::opt<Enum>::getValueExpectedFlagDefault */
uint32_t lc3_raw_cl_opt_expected(const char *self) {
    return *(const uint8_t *)(self + 0x60) == 0U ? 3U : 2U;
}
/* x9 (4 insns PURE RAW): llvm::cl::parser<Enum>::getOption */
struct ClOptEntry32 { const char *name; const char *desc; uint64_t val[2]; };
const char *lc3_raw_cl_parser_opt(const char *self, uint32_t idx) {
    const ClOptEntry32 *arr = *(const ClOptEntry32 *const *)(self + 0x10);
    return arr[idx].name;
}
/* x9 (5 insns PURE RAW): llvm::cl::parser<Enum>::getDescription */
const char *lc3_raw_cl_parser_desc(const char *self, uint32_t idx) {
    const ClOptEntry32 *arr = *(const ClOptEntry32 *const *)(self + 0x10);
    return arr[idx].desc;
}
/* x9 (5 insns PURE RAW): llvm::cl::parser<Enum>::getOptionValue */
const void *lc3_raw_cl_parser_val(const char *self, uint32_t idx) {
    const ClOptEntry32 *arr = *(const ClOptEntry32 *const *)(self + 0x10);
    return &arr[idx].val[0];
}

/* x13 (3 insns): ObjCARCAliasAnalysis::initialize */
void lc3_add20_self(char *self) { lc3_fn2(self + 0x20, self); }
/* x10 (3 insns): ObjCARCAliasAnalysis thunk store byte 1 at [x1, #0x348] */
void lc3_set_au_348(void *self, char *au) {
    *(uint8_t *)(au + 0x348) = 1U;
    lc3_fn2(self, au);
}
/* x9 (4 insns): GlobalOpt::getAnalysisUsage */
void lc3_au_add_id(void *self, void *au) { (void)self; lc3_fn2(au, &lc3_id); }
/* x9 (4 insns): llvm::cl::list::printOptionInfo */
void lc3_cl_list_print_70(char *self, void *a1) { lc3_fn3(self + 0x70, self, a1); }

void lc3_ptrty_320(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x320, as); }
void lc3_ptrty_338(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x338, as); }
void lc3_ptrty_350(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x350, as); }
void lc3_ptrty_380(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x380, as); }
void lc3_ptrty_398(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x398, as); }
void lc3_ptrty_3b0(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x3b0, as); }
void lc3_ptrty_3c8(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x3c8, as); }
void lc3_ptrty_3e0(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x3e0, as); }
void lc3_ptrty_3f8(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x3f8, as); }
void lc3_ptrty_410(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x410, as); }
void lc3_ptrty_428(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x428, as); }
void lc3_ptrty_440(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x440, as); }
void lc3_ptrty_658(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x658, as); }
void lc3_ptrty_670(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x670, as); }
void lc3_ptrty_688(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x688, as); }
void lc3_ptrty_6a0(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x6a0, as); }
void lc3_ptrty_6e8(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x6e8, as); }
void lc3_ptrty_700(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x700, as); }
void lc3_ptrty_718(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x718, as); }
void lc3_ptrty_730(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x730, as); }
void lc3_ptrty_748(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x748, as); }
void lc3_ptrty_760(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x760, as); }
void lc3_ptrty_778(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x778, as); }
void lc3_ptrty_790(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x790, as); }
void lc3_ptrty_7a8(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x7a8, as); }
void lc3_ptrty_7c0(char *const *ctx, uint32_t as) { lc3_fn2w(*ctx + 0x7c0, as); }
}
