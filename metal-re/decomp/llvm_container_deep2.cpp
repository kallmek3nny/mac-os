/* Instruction-matching C++ decompilation of 26B131-arm64e libLLVMContainer.dylib
 * (llvm::cl::opt<T>::getOptionWidth, llvm::object::ELFObjectFile::getRelocationAddress,
 * llvm::objcarc::ObjCARCAliasAnalysis::getAdjustedAnalysisPointer,
 * llvm::TargetLowering::DAGCombinerInfo, llvm::MCAsmParserExtension::HandleDirective,
 * ObjCARCExpand::getAnalysisUsage, and X86TargetLowering::createFastISel).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char lc2_id __attribute__((visibility("hidden")));
extern const char lc2_s0[] __attribute__((visibility("hidden")));
extern const char lc2_s1[] __attribute__((visibility("hidden")));
void lc2_fn1(void *a);
void lc2_fn2(void *a, void *b);
void lc2_fn6(void *a, const char *b, const char *c, uint32_t d, uint32_t e, uint32_t f);
uint64_t lc2_elf_reloc_addr(const void *self, uint64_t dr);
void *lc2_err_success(void);

/* x25: llvm::cl::opt<T>::getOptionWidth (3 insns) */
void lc2_cl_opt_width_58(char *self) { lc2_fn2(self + 0x58, self); }
/* x13: llvm::TargetLowering::DAGCombinerInfo (3 insns) */
void lc2_dag_add20(char *const *p) { lc2_fn1(*p + 0x20); }
/* x11: ObjCARCExpand::getAnalysisUsage (2 insns) */
void lc2_drop_self_1(void *self, void *a1) { (void)self; lc2_fn1(a1); }
/* x11: X86TargetLowering::createFastISel (3 insns) */
void lc2_drop_self_2(void *self, void *a1, void *a2) { (void)self; lc2_fn2(a1, a2); }
/* x13: llvm::objcarc::ObjCARCAliasAnalysis::getAdjustedAnalysisPointer (8 insns) */
char *lc2_adj_ptr_20(char *self, const void *id) {
    return self + (id == &lc2_id ? 0x20 : 0);
}
/* x16: llvm::object::ELFObjectFile::getRelocationAddress (13 insns) */
struct ErrPair { uint64_t code; void *cat; };
ErrPair lc2_elf_get_reloc_addr(const void *self, uint64_t dr, uint64_t *out) {
    *out = lc2_elf_reloc_addr(self, dr);
    void *cat = lc2_err_success();
    return { 0ULL, cat };
}

void lc2_mc_dir_0(void *self) { lc2_fn6(self, lc2_s0, lc2_s1, 0x0U, 0x0U, 0x0U); }
void lc2_mc_dir_1(void *self) { lc2_fn6(self, lc2_s0, lc2_s1, 0x2U, 0x0U, 0x0U); }
void lc2_mc_dir_2(void *self) { lc2_fn6(self, lc2_s0, lc2_s1, 0x3U, 0x4U, 0x0U); }
void lc2_mc_dir_3(void *self) { lc2_fn6(self, lc2_s0, lc2_s1, 0x4U, 0x8U, 0x0U); }
void lc2_mc_dir_4(void *self) { lc2_fn6(self, lc2_s0, lc2_s1, 0x6U, 0x4U, 0x0U); }
void lc2_mc_dir_5(void *self) { lc2_fn6(self, lc2_s0, lc2_s1, 0x7U, 0x4U, 0x0U); }
void lc2_mc_dir_6(void *self) { lc2_fn6(self, lc2_s0, lc2_s1, 0x9U, 0x4U, 0x0U); }
void lc2_mc_dir_7(void *self) { lc2_fn6(self, lc2_s0, lc2_s1, 0xaU, 0x4U, 0x0U); }
void lc2_mc_dir_8(void *self) { lc2_fn6(self, lc2_s0, lc2_s1, 0xeU, 0x10U, 0x0U); }
void lc2_mc_dir_9(void *self) { lc2_fn6(self, lc2_s0, lc2_s1, 0x11U, 0x0U, 0x0U); }
void lc2_mc_dir_10(void *self) { lc2_fn6(self, lc2_s0, lc2_s1, 0x13U, 0x0U, 0x0U); }
void lc2_mc_dir_11(void *self) { lc2_fn6(self, lc2_s0, lc2_s1, 0x15U, 0x0U, 0x0U); }
void lc2_mc_dir_12(void *self) { lc2_fn6(self, lc2_s0, lc2_s1, 0x10000000U, 0x0U, 0x0U); }
}
