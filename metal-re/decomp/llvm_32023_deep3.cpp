/* Instruction-matching C++ decompilation of 26B131-arm64e libLLVM-32023.dylib
 * (llvm::RegionBase<RegionTraits<Function>>::~RegionBase 21-insn destructors,
 * _LLVMAddAttributeAtIndex 14-insn C API wrappers, and
 * llvm::PrintModulePass::PrintModulePass 12-insn constructors).
 */

using uint64_t = unsigned long long;

extern "C" {
void l3x_fn1(void *a);
void *l3x_ret0(void);
void *l3x_add_attr(void *slot, void *ctx, uint64_t idx, void *attr);

/* x8 (21 insns): llvm::RegionBase::~RegionBase */
void *l3x_region_dtor(char *self) {
    void **head = (void **)(self + 0x48);
    l3x_fn1(*head);
    *(void **)(self + 0x40) = head;
    *(void **)(self + 0x50) = nullptr;
    *head = nullptr;
    char *tree = self + 0x28;
    l3x_fn1(&tree);
    return self;
}

/* x6 (14 insns): _LLVMAddAttributeAtIndex */
void l3x_add_attr_at_idx(char *fn, uint64_t idx, void *attr) {
    void *ctx = **(void *const *const *)fn;
    void **slot = (void **)(fn + 0x70);
    *slot = l3x_add_attr(slot, ctx, idx, attr);
}

/* x6 (12 insns): llvm::PrintModulePass::PrintModulePass */
void *l3x_print_mod_ctor(uint64_t *self) {
    self[0] = (uint64_t)l3x_ret0();
    self[1] = 0ULL;
    self[2] = 0ULL;
    self[3] = 0ULL;
    return self;
}
}
