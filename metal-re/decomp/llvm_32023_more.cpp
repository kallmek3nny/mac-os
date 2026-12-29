/* Instruction-matching C++ decompilation of 26B131-arm64e libLLVM-32023.dylib
 * (AnalysisManager 16-byte pair store RAW, getDefaultMaxUses global u32 getters,
 * llvm::Type::get*PtrTy context-offset tail calls, SimplifyFAddInst/SimplifyUnOp,
 * DominanceFrontierBase, RegionBase, DependenceGraphInfo SSO StringRef RAW,
 * LoopBase RAW, and DominatorTreeBase).
 */

using int8_t = signed char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern uint32_t l3m_u32_glob __attribute__((visibility("hidden")));
void l3m_t1(void *a);
void l3m_t2(void *a, void *b);
void l3m_t3w(void *a, void *b, uint32_t c);
void l3m_t4(void *a, void *b, void *c, void *d);

/* x24: AnalysisManager stp x1, x2, [x0]; ret (2 insns PURE RAW!) */
void l3m_stp_x1_x2(uint64_t *dst, uint64_t a, uint64_t b) { dst[0] = a; dst[1] = b; }

/* x18: getDefaultMaxUsesToExploreForCaptureTracking (3 insns reloc) */
uint32_t l3m_get_glob_u32(void) { return l3m_u32_glob; }

/* x11: SimplifyFAddInst (2 insns reloc) */
void l3m_trunc_w2(void *a, void *b, uint64_t c) { l3m_t3w(a, b, (uint32_t)c); }

/* x10: DominanceFrontierBase (3 insns reloc) */
void l3m_domfront_28(void *self, char *a1, void *a2) { (void)self; l3m_t2(a1 + 0x28, a2); }

/* x10: RegionBase sret swap (3 insns reloc) */
struct Big3 { uint64_t a, b, c; };
Big3 l3m_sret_swap_call(void *self) { Big3 r; l3m_t2(&r, self); return r; }

/* x8: SimplifyUnOp drop-arg0 (2 insns reloc) */
void l3m_drop_arg0(void *a0, void *a1) { (void)a0; l3m_t1(a1); }

/* x8: LoopBase duplicate field pair (3 insns PURE RAW!) */
struct Pair64 { uint64_t a, b; };
Pair64 l3m_dup_10(const char *self) { uint64_t v = *(const uint64_t *)(self + 0x10); return { v, v }; }

/* x7: DominatorTreeBase insert-null-arg1 (4 insns reloc) */
void l3m_ins_null_arg1(void *self, void *a1, void *a2) { l3m_t4(self, nullptr, a1, a2); }

/* x9: DependenceGraphInfo SSO std::string -> StringRef (9 insns PURE RAW!) */
struct StdStr { char *ptr; uint64_t len; uint64_t cap; };
struct StrRef { const char *p; uint64_t n; };
StrRef l3m_sso_str_at8(const char *self) {
    const char *s = self + 8;
    int8_t tag = *(const int8_t *)(s + 0x17);
    const char *ptr = (tag < 0) ? *(const char *const *)s : s;
    uint64_t len = (tag < 0) ? *(const uint64_t *)(s + 8) : (uint64_t)(uint32_t)(int)tag;
    return { ptr, len };
}

}
