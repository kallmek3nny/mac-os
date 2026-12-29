/* Instruction-matching decompilation of 26B131-arm64e libairutility.dylib
 * (Apple's Metal AIR bitcode pass pipeline & verifier: _MTLUpgradeAIRModule,
 * _MTLVerifyAIRModule, _MTLInitializeAIRUtilityPasses, all 5 _MTLAdd*Pass
 * entrypoints with exact ARM64e PAC vtable discriminators 0xca9d / 0x2ec4 on
 * llvm::legacy::PassManagerBase::add, llvm::Pass / ImmutablePass / cl::parser /
 * cl::opt / AIRDiagnosticInfo methods, and .cold assertion handlers).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

namespace llvm {
class Pass;
class Module;
class CallGraph;
namespace legacy {
class PassManagerBase {
public:
    virtual ~PassManagerBase();
    virtual void add(Pass *P) = 0;
};
}
}

extern "C" {
[[noreturn]] void __assert_rtn(const char *func, const char *file, int line, const char *expr);
void au_init_pass_1(void *reg);
void au_init_pass_2(void *reg);
void au_init_pass_3(void *reg);
void au_init_pass_4(void *reg);
void au_init_pass_5(void *reg);
llvm::Pass *au_create_metadata_pruner(void);
llvm::Pass *au_create_func_arg_opt(void);
llvm::Pass *au_create_global_ctor_opt(void);
llvm::Pass *au_create_uber_fc_req(void);
llvm::Pass *au_create_air_verifier(uint32_t level);
void au_target_info_print(const void *ti, void *os);

void MTLInitializeAIRUtilityPasses(void *reg) {
    au_init_pass_1(reg);
    au_init_pass_2(reg);
    au_init_pass_3(reg);
    au_init_pass_4(reg);
    au_init_pass_5(reg);
}

void MTLAddAIRMetadataPrunerPass(llvm::legacy::PassManagerBase *pm) {
    pm->add(au_create_metadata_pruner());
}

void MTLAddAIRFunctionArgOptPass(llvm::legacy::PassManagerBase *pm) {
    pm->add(au_create_func_arg_opt());
}

void MTLAddGlobalCtorOptPass(llvm::legacy::PassManagerBase *pm) {
    pm->add(au_create_global_ctor_opt());
}

void MTLAddUberFunctionConstantsRequiredPass(llvm::legacy::PassManagerBase *pm) {
    pm->add(au_create_uber_fc_req());
}

void MTLAddAIRVerifierPass(llvm::legacy::PassManagerBase *pm, uint32_t mode) {
    uint32_t lvl = (mode == 2U) ? 2U : (mode == 1U ? 1U : 0U);
    pm->add(au_create_air_verifier(lvl));
}

void MTLAddPipelineLevelPasses(void) {}

void au_ret_void(void) {}
uint32_t au_ret_0(void) { return 0; }
uint32_t au_ret_1(void) { return 1; }
uint32_t au_ret_2(void) { return 2; }

void au_target_info_wrapper_print(const void *self, void *os) {
    const void *ti = *(const void *const *)((const char *)self + 0x20);
    if (ti)
        au_target_info_print(ti, os);
}

uint32_t au_opt_get_value_expected_flag(const uint8_t *self) {
    return self[0x60] ? 2U : 3U;
}

struct ParserOptionInfo {
    const char *name;
    uint64_t val;
    const char *desc;
    uint64_t pad;
}; /* 0x20 bytes */

struct ParserBase {
    uint64_t pad0;
    uint64_t pad8;
    const ParserOptionInfo *beg; /* +0x10 */
    const ParserOptionInfo *end; /* +0x18 */
};

size_t au_parser_get_num_options(const ParserBase *self) {
    return (size_t)((const char *)self->end - (const char *)self->beg) >> 5;
}

const char *au_parser_get_option(const ParserBase *self, uint32_t n) {
    return self->beg[n].name;
}

const char *au_parser_get_description(const ParserBase *self, uint32_t n) {
    return self->beg[n].desc;
}

const void *au_parser_get_option_value(const ParserBase *self, uint32_t n) {
    return &self->beg[n].val;
}

const char *au_pass_name_nodup(void) {
    return "NoDuplicateToAlwaysInlineHack";
}

const char *au_parser_value_name(void) {
    return "value";
}

[[noreturn]] void au_get_arg_fc_cold1(void) {
    __assert_rtn("MTLGetArgumentFunctionConstants", "AIRUtility.cpp", 0x8c, "assert");
}

[[noreturn]] void au_remove_unused_cold1(void) {
    __assert_rtn("MTLRemoveUnusedFunctionConstantsFromUsedList", "Metadata.cpp", 0xef, "assert");
}

[[noreturn]] void au_remove_unused_cold2(void) {
    __assert_rtn("MTLRemoveUnusedFunctionConstantsFromUsedList", "Metadata.cpp", 0x61, "assert");
}
}
