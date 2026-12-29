/* Instruction-matching C++ decompilation of 26B131-arm64e AGXCompilerCore
 * (AGCLLVMGen5TargetConfig, AGCLLVMPassThroughObjectShader destructor & SSO
 * wrapper string, AGCLLVMUserObjectShaderBase, and pure-raw AGCBindPointLayoutT).
 */

using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern const char accm_str22[22] __attribute__((visibility("hidden")));
void accm_fn1(void *a);
void accm_fn2(void *a, void *b);
void accm_fn3w(void *a, void *b, uint32_t c);

/* x10 (3 insns): AGCLLVMGen5TargetConfig::createGeometry... */
void accm_drop_self_2(void *self, void *a1, void *a2) { (void)self; accm_fn2(a1, a2); }
/* x8 (2 insns): AGCLLVMUserObjectShaderBase::buildDispatch... */
void accm_pass_w2_1(void *a0, void *a1) { accm_fn3w(a0, a1, 1U); }
/* x9 (11 insns): AGCLLVMPassThroughObjectShader::~AGCLLVMPassThroughObjectShader */
void *accm_dtor_add70(char *self) { accm_fn1(self + 0x70); return self; }
/* x6 (5 insns RAW): AGCBindPointLayoutT */
uint32_t accm_bind_1f_23(const void *self, uint32_t k) { (void)self; return k ? 0x23U : 0x1fU; }
/* x6 (2 insns RAW): AGCBindPointLayoutT add 0x3e */
uint32_t accm_bind_add3e(const void *self, uint32_t k) { (void)self; return k + 0x3eU; }
/* x7 (9 insns): 22-byte SSO std::string copy */
struct SsoStr { char data[22]; uint16_t tag; };
SsoStr accm_sso_copy22(void) {
    SsoStr s;
    __builtin_memcpy(s.data, accm_str22, 22);
    s.tag = 0x1600U;
    return s;
}
}
