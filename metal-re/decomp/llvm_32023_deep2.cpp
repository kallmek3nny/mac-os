/* Instruction-matching C++ decompilation of 26B131-arm64e libLLVM-32023.dylib
 * (llvm::Type::get*PtrTy context forwarders, llvm::object::ELFFile::notes,
 * llvm::DiagnosticPrinterRawOStream::operator<<, llvm::LazyValueInfo::~LazyValueInfo,
 * pure-raw llvm::LoopBase pair getters, _LLVMReplaceAllUsesWith, and SimplifyLShrInst).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
void l3d_fn1(void *a);
void l3d_fn2(void *a, void *b);
void l3d_fn2w(void *a, uint32_t b);
void l3d_fn3w(void *a, void *b, uint32_t c);
void l3d_fn5w(void *a, void *b, void *c, void *d, uint32_t e);

/* x6 (3 insns PURE RAW): LoopBase duplicate field at +8 */
struct Pair64 { uint64_t a, b; };
Pair64 l3d_raw_dup8(const char *self) { uint64_t v = *(const uint64_t *)(self + 8); return { v, v }; }
Pair64 l3d_raw_dup10(const char *self) { uint64_t v = *(const uint64_t *)(self + 0x10); return { v, v }; }

/* x7 (2 insns): _LLVMReplaceAllUsesWith */
void l3d_pass_w2_1(void *a, void *b) { l3d_fn3w(a, b, 1U); }
/* x6 (2 insns): SimplifyLShrInst */
void l3d_pass_w4_3(void *a, void *b, void *c, void *d) { l3d_fn5w(a, b, c, d, 3U); }

/* x6 (10 insns): LazyValueInfo::~LazyValueInfo */
void *l3d_dtor_call_ret_self(void *self) { l3d_fn1(self); return self; }
/* x7 (11 insns): DiagnosticPrinterRawOStream::operator<< */
void *l3d_diag_os_print(char *self, void *arg) { l3d_fn2(*(void *const *)(self + 8), arg); return self; }

/* x8 (11 insns): ELFFile::notes sret zero tail */
struct ElfNotesRet {
    uint64_t a, b, c, d, e, f;
};
ElfNotesRet l3d_elf_notes_sret(void *self, void *phdr, void *err) {
    ElfNotesRet r;
    void (*fn)(void *, void *, void *) = (void (*)(void *, void *, void *))l3d_fn3w;
    fn(self, phdr, err);
    r.d = 0ULL;
    r.e = 0ULL;
    r.f = 0ULL;
    return r;
}

void l3d_ptrty_320(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x320, as); }
void l3d_ptrty_338(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x338, as); }
void l3d_ptrty_350(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x350, as); }
void l3d_ptrty_380(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x380, as); }
void l3d_ptrty_398(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x398, as); }
void l3d_ptrty_3b0(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x3b0, as); }
void l3d_ptrty_3c8(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x3c8, as); }
void l3d_ptrty_3e0(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x3e0, as); }
void l3d_ptrty_3f8(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x3f8, as); }
void l3d_ptrty_410(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x410, as); }
void l3d_ptrty_428(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x428, as); }
void l3d_ptrty_440(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x440, as); }
void l3d_ptrty_658(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x658, as); }
void l3d_ptrty_670(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x670, as); }
void l3d_ptrty_688(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x688, as); }
void l3d_ptrty_6a0(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x6a0, as); }
void l3d_ptrty_6e8(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x6e8, as); }
void l3d_ptrty_700(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x700, as); }
void l3d_ptrty_718(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x718, as); }
void l3d_ptrty_730(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x730, as); }
void l3d_ptrty_748(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x748, as); }
void l3d_ptrty_760(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x760, as); }
void l3d_ptrty_778(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x778, as); }
void l3d_ptrty_790(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x790, as); }
void l3d_ptrty_7a8(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x7a8, as); }
void l3d_ptrty_7c0(char *const *ctx, uint32_t as) { l3d_fn2w(*ctx + 0x7c0, as); }
}
