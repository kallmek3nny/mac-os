/* Instruction-matching C++ decompilation of 26B131-arm64e MTLCompiler-32024
 * (std::__tree destroy wrappers, typed-malloc D0Ev deleting destructors,
 * std::basic_string noreturn throw helpers, MTLBoundsCheck metadata helpers,
 * MTLCompilerObject::buildSpecializedFunction, MTLAddressSpaceCheckPass::getPassName).
 */

using uint64_t = unsigned long long;

extern "C" {
extern char mc4d_s0[] __attribute__((visibility("hidden")));
extern char mc4d_s1[] __attribute__((visibility("hidden")));
void mc4d_fn1(void *a);
void mc4d_fn2(void *a, void *b);
void mc4d_tdel(void *p, uint64_t tok);
[[noreturn]] void mc4d_throw1(const char *msg);

/* x8: std::__tree root+8 stack-ptr wrapper (11 insns) */
void mc4d_tree_wrap8(char *self) {
    char *p = self + 8;
    mc4d_fn1(&p);
}

/* x3: basic_string throw length error (6 insns) */
[[noreturn]] void mc4d_throw_str(void) { mc4d_throw1(mc4d_s0); }

/* x2: MTLBoundsCheck::getVisibleFunctionsMetadata (3 insns) */
void mc4d_pass_str1(void *self) { mc4d_fn2(self, mc4d_s0); }

/* x2: MTLCompilerObject::buildSpecializedFunction (5 insns) */
void mc4d_tail_2globals(void) { mc4d_fn2(mc4d_s0, mc4d_s1); }

/* typed-malloc D0Ev (5 insns) */
void mc4d_tdel_1(void *p) { mc4d_tdel(p, 0x00091c40c859b4a5ULL); }
void mc4d_tdel_2(void *p) { mc4d_tdel(p, 0x000a1c40bd48d6d6ULL); }

/* StringRef pass names */
struct StrRef { const char *p; uint64_t n; };
StrRef mc4d_pass_name_24(void) { return { mc4d_s0, 24ULL }; }
}
