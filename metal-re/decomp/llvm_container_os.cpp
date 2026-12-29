/* Instruction-matching pure-raw C++ (-Os) decompilation of 26B131-arm64e
 * libLLVMContainer.dylib (llvm::cl::opt & llvm::cl::parser<T> 32B & 40B option
 * tables, ARM64TTI::getAddressComputationCost, ELFObjectFile, DominatorTreeBase,
 * LoopInfoBase, and ConstantDataSequential::getElementType).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

uint32_t lco_cl_opt_val_expected(const char *self) {
    return (*(const uint8_t *)(self + 0x60) == 0) ? 3U : 2U;
}

struct ClOpt32 { const char *name; const char *desc; uint64_t val[2]; };
struct ClParser32 { uint64_t pad[2]; const ClOpt32 *beg; const ClOpt32 *end; };

const char *lco_cl_p32_option(const ClParser32 *self, uint32_t n) { return self->beg[n].name; }
const char *lco_cl_p32_desc(const ClParser32 *self, uint32_t n)   { return self->beg[n].desc; }
const void *lco_cl_p32_val(const ClParser32 *self, uint32_t n)    { return &self->beg[n].val; }

struct ClOpt40 { const char *name; const char *desc; uint64_t val[3]; };
struct ClParser40 { uint64_t pad[2]; const ClOpt40 *beg; const ClOpt40 *end; };

uint32_t lco_cl_p40_num_opts(const ClParser40 *self) { return (uint32_t)(self->end - self->beg); }
const char *lco_cl_p40_option(const ClParser40 *self, uint32_t n) { return self->beg[n].name; }
const char *lco_cl_p40_desc(const ClParser40 *self, uint32_t n)   { return self->beg[n].desc; }
const void *lco_cl_p40_val(const ClParser40 *self, uint32_t n)    { return &self->beg[n].val; }

bool lco_elf_is_zero_20(const void *self, const char *it) {
    (void)self;
    return *(const uint64_t *)(it + 0x20) == 0ULL;
}

uint32_t lco_arm64tti_addr_cost(const void *self, const uint8_t *ty, uint32_t isComplex) {
    (void)self;
    return (isComplex && ty[8] == 0x0fU) ? 10U : 1U;
}

void lco_domtree_ctor(char *self) {
    *(uint64_t *)(self + 0x00) = 0;
    *(uint32_t *)(self + 0x08) = 0;
    *(uint64_t *)(self + 0x10) = 0;
}

void lco_loopinfo_ctor(char *self) {
    *(uint64_t *)(self + 0x18) = 0;
    *(uint64_t *)(self + 0x20) = 0;
    *(uint64_t *)(self + 0x28) = 0;
    *(uint64_t *)(self + 0x00) = 0;
    *(uint64_t *)(self + 0x08) = 0;
    *(uint32_t *)(self + 0x10) = 0;
}

void *lco_const_data_seq_elem_ty(const char *self) {
    const char *p = *(const char *const *)(self + 0x10);
    const char *q = *(const char *const *)(p + 0x10);
    return *(void *const *)q;
}
}
