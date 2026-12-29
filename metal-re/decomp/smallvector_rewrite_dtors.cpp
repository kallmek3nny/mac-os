/* Instruction-matching C++ decompilation of two-member llvm::SmallVector
 * destructors (including mlir::RewritePattern D1Ev/D0Ev pairs with 16-byte
 * SmallVectorBase headers) across 26B131-arm64e Metal/LLVM/MLIR images.
 */

extern "C" {
void svrw_free(void *p);
void svrw_base_dtor(void *p);

void *svrw_19_50_60_20_30(char *self) {
    char *in0 = self + 0x60;
    void *p0 = *(void *const *)(self + 0x50);
    if (p0 != in0) svrw_free(p0);
    void *p1 = *(void *const *)(self + 0x20);
    if (p1 != self + 0x30) svrw_free(p1);
    return self;
}
void svrw_23_50_60_20_30(char *self) {
    char *in0 = self + 0x60;
    void *p0 = *(void *const *)(self + 0x50);
    if (p0 != in0) svrw_free(p0);
    void *p1 = *(void *const *)(self + 0x20);
    if (p1 != self + 0x30) svrw_free(p1);
    svrw_base_dtor(self);
}
}
