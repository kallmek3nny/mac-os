/* Instruction-matching C++ decompilation of 26B131-arm64e libLLVMContainer.dylib
 * (llvm::object::ELFObjectFile<ELFType<{LE,BE},{32,64}>>::{isSectionVirtual,
 * getSectionAddress,getSectionSize,getSectionAlignment}, TargetRegisterInfo &
 * single-field destructors, and CGPassManager::getAnalysisUsage).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char lce_id __attribute__((visibility("hidden")));
void *lce_err_ok(void);
void lce_fn1(void *a);
void lce_fn2(void *a, void *b);

struct ErrPair { uint64_t code; void *cat; };

/* ELFObjectFile::isSectionVirtual (LE: 12 insns, BE: 13 insns) */
ErrPair lce_elf_virt_le(const void *self, const char *sec, uint8_t *out) {
    (void)self;
    *out = (*(const uint32_t *)(sec + 4) == 8U);
    return { 0ULL, lce_err_ok() };
}
ErrPair lce_elf_virt_be(const void *self, const char *sec, uint8_t *out) {
    (void)self;
    *out = (__builtin_bswap32(*(const uint32_t *)(sec + 4)) == 8U);
    return { 0ULL, lce_err_ok() };
}
/* ELFObjectFile::getSection{Address,Size,Alignment} (LE/BE 32/64: 10..11 insns) */
ErrPair lce_elf_u32_le_c(const void *s, const char *sec, uint64_t *o)  { (void)s; *o = *(const uint32_t *)(sec + 0xc); return { 0ULL, lce_err_ok() }; }
ErrPair lce_elf_u32_le_14(const void *s, const char *sec, uint64_t *o) { (void)s; *o = *(const uint32_t *)(sec + 0x14); return { 0ULL, lce_err_ok() }; }
ErrPair lce_elf_u32_le_20(const void *s, const char *sec, uint64_t *o) { (void)s; *o = *(const uint32_t *)(sec + 0x20); return { 0ULL, lce_err_ok() }; }
ErrPair lce_elf_u32_be_c(const void *s, const char *sec, uint64_t *o)  { (void)s; *o = __builtin_bswap32(*(const uint32_t *)(sec + 0xc)); return { 0ULL, lce_err_ok() }; }
ErrPair lce_elf_u32_be_14(const void *s, const char *sec, uint64_t *o) { (void)s; *o = __builtin_bswap32(*(const uint32_t *)(sec + 0x14)); return { 0ULL, lce_err_ok() }; }
ErrPair lce_elf_u32_be_20(const void *s, const char *sec, uint64_t *o) { (void)s; *o = __builtin_bswap32(*(const uint32_t *)(sec + 0x20)); return { 0ULL, lce_err_ok() }; }
ErrPair lce_elf_u64_le_10(const void *s, const char *sec, uint64_t *o) { (void)s; *o = *(const uint64_t *)(sec + 0x10); return { 0ULL, lce_err_ok() }; }
ErrPair lce_elf_u64_le_20(const void *s, const char *sec, uint64_t *o) { (void)s; *o = *(const uint64_t *)(sec + 0x20); return { 0ULL, lce_err_ok() }; }
ErrPair lce_elf_u64_le_30(const void *s, const char *sec, uint64_t *o) { (void)s; *o = *(const uint64_t *)(sec + 0x30); return { 0ULL, lce_err_ok() }; }
ErrPair lce_elf_u64_be_10(const void *s, const char *sec, uint64_t *o) { (void)s; *o = __builtin_bswap64(*(const uint64_t *)(sec + 0x10)); return { 0ULL, lce_err_ok() }; }
ErrPair lce_elf_u64_be_20(const void *s, const char *sec, uint64_t *o) { (void)s; *o = __builtin_bswap64(*(const uint64_t *)(sec + 0x20)); return { 0ULL, lce_err_ok() }; }
ErrPair lce_elf_u64_be_30(const void *s, const char *sec, uint64_t *o) { (void)s; *o = __builtin_bswap64(*(const uint64_t *)(sec + 0x30)); return { 0ULL, lce_err_ok() }; }

/* x6 (14 insns): CGPassManager::getAnalysisUsage */
void lce_cg_au(const void *self, char *au) {
    (void)self;
    lce_fn2(au, &lce_id);
    *(uint8_t *)(au + 0x348) = 1U;
}

void *lce_dtor_ldr_8(char *self) { lce_fn1(*(void *const *)(self + 0x8)); return self; }
void *lce_dtor_ldr_98(char *self) { lce_fn1(*(void *const *)(self + 0x98)); return self; }
}
