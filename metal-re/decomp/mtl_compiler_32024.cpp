/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * MTLCompiler-32024 (Apple's macOS 27 Metal 4 compiler daemon:
 * MTLBoundsCheck::checkAddressSpace(uint32_t), MTLCompilerObject::serializeLibraryReply
 * writer blocks, MetalModulePass::getEntryFunction, MakeMDResolver<ptr>,
 * llvm::function_ref<bool(Use&)>, and pure-raw Metal 4 compiler helpers).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

bool mc4_bounds_check_as_u32(uint32_t as) {
    return as == 8U || (as - 1U) < 2U;
}

void mc4_serialize_adv4(const char *blk) {
    char *wrap = *(char *const *)(blk + 0x20);
    char *st = *(char *const *)(wrap + 8);
    *(char **)(st + 0x18) += 4;
}

void mc4_serialize_write_u32(const char *blk, uint32_t val) {
    char *wrap = *(char *const *)(blk + 0x20);
    char *st = *(char *const *)(wrap + 8);
    uint32_t *dst = *(uint32_t *volatile *)(st + 0x18);
    *dst = val;
    *(char **)(st + 0x18) = *(char *volatile *)(st + 0x18) + 4;
}

void *mc4_module_pass_entry_fn(const char *self) {
    const char *md = *(const char *const *)(self + 0x80);
    if (!md) return nullptr;
    long long neg = -(long long)(uint64_t)(*(const uint32_t *)(md + 8));
    const char *fn = ((const char *const *)md)[neg];
    return *(void *const *)(fn + 0x80);
}

void mc4_md_resolver_ptr(const char *self, const char *const *arg) {
    const char *n = *arg;
    void *v = *(void *const *)(n + 0x80);
    *(void **)(*(char *const *)(self + 8)) = v;
}

bool mc4_use_not_in_pair(const void *const *const *pair, const char *use) {
    const void *u = *(const void *const *)(use + 0x18);
    if (u == *pair[0]) return false;
    return u != *pair[1];
}

uint32_t mc4_const_w0_0(void) { return (uint32_t)0LL; }
uint64_t mc4_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t mc4_id_x0(void *a, uint64_t b) { (void)a; return b; }
void mc4_set_str_x1_10(char *p, uint64_t v) { *(uint64_t *)(p + 0x10) = v; }
}
