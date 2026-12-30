/* Instruction-matching C++ decompilation of additional MLIR verifyInvariants,
 * op_definition_impl::verifyTraits (with named attribute checks, multi-arity
 * checks, interleaved &local_op checks, and inlined ODS operand/result checks)
 * in 26B131-arm64e MetalPerformanceShadersGraph.
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
struct LR { bool ok; };
LR vm_c0(void *op); LR vm_c1(void *op); LR vm_c2(void *op); LR vm_c3(void *op);
LR vm_c4(void *op); LR vm_c5(void *op); LR vm_c6(void *op); LR vm_c7(void *op);
LR vm_ck0(void *op, uint32_t k);
LR vm_ck1(void *op, uint32_t k);
LR vm_cr0(void **op_ptr);
LR vm_cr1(void **op_ptr);
LR vm_cattr(void *op, const char *s, uint32_t len);
extern const char vm_s_attr[] __attribute__((visibility("hidden")));
extern const char vm_s_operand[] __attribute__((visibility("hidden")));
extern const char vm_s_result[] __attribute__((visibility("hidden")));
extern const char vm_s_prop[] __attribute__((visibility("hidden")));

struct OpObj {
    uint64_t pad0[4];
    uint32_t pad20;
    uint32_t num_results;   // +0x24
    uint32_t f28;           // +0x28
    uint32_t flags2c;       // +0x2c
    uint64_t pad30[3];      // +0x30..0x47
    char *operands;         // +0x48
};
struct ValObj { uint64_t pad; uint64_t type_tagged; };
LR vm_ods_op0(OpObj *op, uint64_t ty, const char *kind, uint32_t klen, uint32_t idx);
LR vm_ods_op1(OpObj *op, uint64_t ty, const char *kind, uint32_t klen, uint32_t idx);
LR vm_ods_prop(OpObj *op, void *prop_ptr, const char *name, uint32_t nlen, uint32_t idx);
ValObj *vm_ods_res(char *res_base, uint64_t idx);

bool vm_attr_p2_km0_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km0_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km0_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p2_km0_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km0_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km0_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km0_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km0_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km0_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km0_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km0_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km0_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km0_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km0_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km0_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km0_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km0_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km0_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km0_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km0_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km0_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km0_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km0_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km1_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km1_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km1_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p2_km1_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km1_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km1_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km1_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km1_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km1_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km1_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km1_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km1_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km1_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km1_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km1_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km1_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km1_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km1_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km1_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km1_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km1_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km1_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km1_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km2_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km2_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km2_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p2_km2_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km2_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km2_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km2_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km2_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km2_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km2_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km2_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km2_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km2_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km2_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km2_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km2_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km2_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km2_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km2_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km2_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km2_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km2_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km2_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km3_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km3_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km3_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p2_km3_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km3_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km3_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km3_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km3_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km3_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km3_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km3_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km3_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km3_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km3_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km3_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km3_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km3_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km3_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km3_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km3_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km3_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km3_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km3_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km4_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km4_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km4_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p2_km4_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km4_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km4_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km4_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km4_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km4_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km4_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km4_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km4_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km4_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km4_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km4_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km4_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km4_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km4_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km4_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km4_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km4_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km4_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km4_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km11_l19_q0(void *op) {
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km11_l19_q1(void *op) {
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km11_l19_q2(void *op) {
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p2_km21_l19_q0(void *op) {
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p2_km21_l19_q1(void *op) {
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_attr_p2_km21_l19_q2(void *op) {
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km0_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km0_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km0_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p3_km0_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km0_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km0_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km0_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km0_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km0_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km0_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km0_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km0_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km0_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km0_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km0_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km0_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km0_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km0_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km0_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km0_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km0_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km0_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km0_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km1_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km1_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km1_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p3_km1_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km1_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km1_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km1_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km1_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km1_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km1_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km1_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km1_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km1_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km1_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km1_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km1_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km1_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km1_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km1_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km1_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km1_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km1_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km1_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km2_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km2_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km2_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p3_km2_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km2_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km2_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km2_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km2_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km2_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km2_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km2_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km2_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km2_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km2_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km2_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km2_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km2_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km2_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km2_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km2_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km2_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km2_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km2_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km3_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km3_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km3_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p3_km3_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km3_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km3_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km3_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km3_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km3_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km3_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km3_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km3_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km3_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km3_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km3_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km3_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km3_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km3_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km3_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km3_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km3_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km3_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km3_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km4_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km4_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km4_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p3_km4_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km4_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km4_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km4_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km4_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km4_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km4_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km4_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km4_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km4_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km4_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km4_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km4_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km4_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km4_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km4_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km4_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km4_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km4_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km4_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km11_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km11_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km11_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p3_km21_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p3_km21_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_attr_p3_km21_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km0_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km0_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km0_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_attr_p4_km0_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km0_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km0_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km0_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km0_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km0_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km0_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km0_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km0_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km0_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km0_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km0_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km0_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km0_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km0_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km0_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km0_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km0_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km0_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km0_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km1_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km1_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km1_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_attr_p4_km1_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km1_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km1_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km1_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km1_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km1_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km1_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km1_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km1_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km1_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km1_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km1_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km1_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km1_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km1_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km1_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km1_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km1_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km1_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km1_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km2_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km2_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km2_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_attr_p4_km2_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km2_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km2_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km2_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km2_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km2_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km2_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km2_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km2_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km2_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km2_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km2_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km2_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km2_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km2_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km2_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km2_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km2_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km2_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km2_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km3_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km3_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km3_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_attr_p4_km3_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km3_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km3_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km3_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km3_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km3_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km3_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km3_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km3_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km3_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km3_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km3_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km3_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km3_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km3_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km3_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km3_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km3_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km3_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km3_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km4_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km4_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km4_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_attr_p4_km4_l16_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km4_l16_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 16U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km4_l18_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km4_l18_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 18U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km4_l20_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km4_l20_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 20U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km4_l21_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km4_l21_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 21U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km4_l22_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km4_l22_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 22U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km4_l23_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km4_l23_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 23U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km4_l24_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km4_l24_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 24U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km4_l12_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km4_l12_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 12U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km4_l14_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km4_l14_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 14U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km4_l17_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km4_l17_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 17U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km11_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km11_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km11_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_attr_p4_km21_l19_q0(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_attr_p4_km21_l19_q1(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_attr_p4_km21_l19_q2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    if (!vm_cattr(op, vm_s_attr, 19U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_2k_0_0_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_0_1_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_0_1_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_0_1_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_0_1_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_0_1_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_0_2_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_0_2_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_0_2_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_0_2_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_0_2_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_0_3_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_0_3_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_0_3_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_0_3_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_0_3_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_0_4_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_0_4_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_0_4_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_0_4_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_0_4_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_1_0_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_1_0_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_1_0_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_1_0_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_1_0_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_1_1_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_1_1_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_1_1_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_1_1_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_1_1_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_1_2_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_1_2_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_1_2_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_1_2_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_1_2_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_1_3_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_1_3_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_1_3_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_1_3_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_1_3_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_1_4_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_1_4_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_1_4_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_1_4_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_1_4_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_2_0_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_2_0_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_2_0_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_2_0_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_2_0_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_2_1_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_2_1_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_2_1_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_2_1_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_2_1_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_2_2_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_2_2_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_2_2_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_2_2_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_2_2_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_2_3_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_2_3_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_2_3_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_2_3_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_2_3_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_2_4_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_2_4_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_2_4_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_2_4_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_2_4_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_3_0_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_3_0_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_3_0_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_3_0_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_3_0_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_3_1_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_3_1_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_3_1_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_3_1_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_3_1_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_3_2_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_3_2_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_3_2_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_3_2_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_3_2_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_3_3_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_3_3_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_3_3_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_3_3_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_3_3_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_3_4_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_3_4_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_3_4_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_3_4_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_3_4_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_4_0_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_4_0_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_4_0_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_4_0_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_4_0_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_4_1_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_4_1_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_4_1_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_4_1_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_4_1_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_4_2_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_4_2_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_4_2_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_4_2_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_4_2_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_4_3_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_4_3_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_4_3_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_4_3_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_4_3_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_4_4_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_2k_4_4_rq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_2k_4_4_rq2(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_2k_4_4_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c4(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_2k_4_4_rr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck1(op, 4U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p2_k0_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p2_k0_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p2_k0_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p2_k0_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_ext_p2_k1_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p2_k1_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p2_k1_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p2_k1_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_ext_p2_k2_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p2_k2_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p2_k2_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p2_k2_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_ext_p2_k3_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p2_k3_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p2_k3_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p2_k3_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_ext_p3_k0_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p3_k0_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p3_k0_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p3_k0_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_ext_p3_k1_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p3_k1_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p3_k1_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p3_k1_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_ext_p3_k2_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p3_k2_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p3_k2_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p3_k2_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_ext_p3_k3_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p3_k3_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p3_k3_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p3_k3_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_ext_p4_k0_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p4_k0_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p4_k0_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p4_k1_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p4_k1_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p4_k1_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p4_k2_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p4_k2_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p4_k2_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p4_k3_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p4_k3_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p4_k3_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p5_k0_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p5_k0_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p5_k0_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p5_k0_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_ext_p5_k1_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p5_k1_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p5_k1_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p5_k1_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_ext_p5_k2_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p5_k2_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p5_k2_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p5_k2_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_ext_p5_k3_rqr(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    local_op = op;
    return vm_cr1(&local_op).ok;
}
bool vm_ext_p5_k3_rq3(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    if (!vm_c5(op).ok) return false;
    if (!vm_c6(op).ok) return false;
    return vm_c7(op).ok;
}
bool vm_ext_p5_k3_rrq(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vm_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vm_cr1(&local_op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_ext_p5_k3_r(void *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    void *local_op = op;
    return vm_cr0(&local_op).ok;
}
bool vm_inl_p2_k0_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p2_k0_o1_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k0_o1_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k0_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p2_k0_o1_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k0_o1_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k0_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p2_k0_o2_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k0_o2_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k0_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p2_k0_o2_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k0_o2_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k0_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p2_k0_o3_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k0_o3_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k0_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p2_k0_o3_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k0_o3_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k1_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p2_k1_o1_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k1_o1_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k1_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p2_k1_o1_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k1_o1_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k1_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p2_k1_o2_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k1_o2_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k1_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p2_k1_o2_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k1_o2_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k1_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p2_k1_o3_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k1_o3_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k1_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p2_k1_o3_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k1_o3_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k2_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p2_k2_o1_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k2_o1_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k2_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p2_k2_o1_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k2_o1_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k2_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p2_k2_o2_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k2_o2_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k2_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p2_k2_o2_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k2_o2_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k2_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p2_k2_o3_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k2_o3_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k2_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p2_k2_o3_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c2(op).ok;
}
bool vm_inl_p2_k2_o3_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c2(op).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p2_k3_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p2_k3_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p2_k3_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p2_k3_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p2_k3_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p2_k3_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p2_k4_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p2_k4_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p2_k4_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p2_k4_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p2_k4_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p2_k4_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k0_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p3_k0_o1_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k0_o1_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k0_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k0_o1_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k0_o1_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k0_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p3_k0_o2_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k0_o2_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k0_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k0_o2_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k0_o2_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k0_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p3_k0_o3_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k0_o3_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k0_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k0_o3_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k0_o3_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k1_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p3_k1_o1_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k1_o1_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k1_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k1_o1_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k1_o1_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k1_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p3_k1_o2_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k1_o2_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k1_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k1_o2_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k1_o2_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k1_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p3_k1_o3_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k1_o3_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k1_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k1_o3_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k1_o3_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k2_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p3_k2_o1_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k2_o1_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k2_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k2_o1_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k2_o1_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k2_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p3_k2_o2_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k2_o2_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k2_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k2_o2_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k2_o2_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k2_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p3_k2_o3_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k2_o3_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k2_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k2_o3_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c3(op).ok;
}
bool vm_inl_p3_k2_o3_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c3(op).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p3_k3_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p3_k3_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k3_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p3_k3_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k3_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p3_k3_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k4_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p3_k4_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k4_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p3_k4_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p3_k4_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p3_k4_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k0_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p4_k0_o1_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k0_o1_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k0_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k0_o1_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k0_o1_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k0_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p4_k0_o2_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k0_o2_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k0_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k0_o2_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k0_o2_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k0_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p4_k0_o3_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k0_o3_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k0_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k0_o3_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k0_o3_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k1_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p4_k1_o1_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k1_o1_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k1_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k1_o1_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k1_o1_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k1_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p4_k1_o2_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k1_o2_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k1_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k1_o2_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k1_o2_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k1_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p4_k1_o3_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k1_o3_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k1_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k1_o3_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k1_o3_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k2_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p4_k2_o1_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k2_o1_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k2_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k2_o1_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k2_o1_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k2_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p4_k2_o2_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k2_o2_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k2_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k2_o2_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k2_o2_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k2_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p4_k2_o3_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k2_o3_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k2_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k2_o3_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c4(op).ok;
}
bool vm_inl_p4_k2_o3_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c4(op).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p4_k3_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p4_k3_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k3_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p4_k3_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k3_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p4_k3_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k4_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p4_k4_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k4_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p4_k4_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p4_k4_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p4_k4_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k0_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p5_k0_o1_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k0_o1_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k0_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k0_o1_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k0_o1_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k0_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p5_k0_o2_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k0_o2_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k0_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k0_o2_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k0_o2_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k0_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p5_k0_o3_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k0_o3_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k0_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k0_o3_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_c4(op).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k1_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p5_k1_o1_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k1_o1_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k1_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k1_o1_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k1_o1_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k1_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p5_k1_o2_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k1_o2_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k1_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k1_o2_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k1_o2_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k1_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p5_k1_o3_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k1_o3_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k1_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k1_o3_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 1U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k2_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p5_k2_o1_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k2_o1_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k2_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k2_o1_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k2_o1_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k2_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p5_k2_o2_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k2_o2_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k2_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k2_o2_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k2_o2_r1_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k2_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p5_k2_o3_r0_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k2_o3_r0_q2(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    if (!vm_c5(op).ok) return false;
    return vm_c6(op).ok;
}
bool vm_inl_p5_k2_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k2_o3_r1_q1(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 2U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return false;
    return vm_c5(op).ok;
}
bool vm_inl_p5_k3_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p5_k3_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k3_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p5_k3_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k3_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p5_k3_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 3U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k4_o1_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok;
}
bool vm_inl_p5_k4_o1_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k4_o2_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok;
}
bool vm_inl_p5_k4_o2_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
bool vm_inl_p5_k4_o3_r0_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    return vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok;
}
bool vm_inl_p5_k4_o3_r1_q0(OpObj *op) {
    if (!vm_c0(op).ok) return false;
    if (!vm_c1(op).ok) return false;
    if (!vm_c2(op).ok) return false;
    if (!vm_c3(op).ok) return false;
    if (!vm_ck0(op, 4U).ok) return false;
    uint64_t t0 = (*(const ValObj *const *)(op->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t0, vm_s_operand, 7U, 0U).ok) return false;
    uint64_t t1 = (*(const ValObj *const *)(op->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t1, vm_s_operand, 7U, 1U).ok) return false;
    uint64_t t2 = (*(const ValObj *const *)(op->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op, t2, vm_s_operand, 7U, 2U).ok) return false;
    char *rb = op->num_results ? ((char *)op - 0x10) : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    return vm_ods_op1(op, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok;
}
uint8_t vm_aicode_o1_pl5(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 5U, 0U).ok;
}
uint8_t vm_aicode_o1_pl6(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 6U, 0U).ok;
}
uint8_t vm_aicode_o1_pl7(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 7U, 0U).ok;
}
uint8_t vm_aicode_o1_pl8(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 8U, 0U).ok;
}
uint8_t vm_aicode_o1_pl9(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 9U, 0U).ok;
}
uint8_t vm_aicode_o1_pl10(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 10U, 0U).ok;
}
uint8_t vm_aicode_o1_pl11(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 11U, 0U).ok;
}
uint8_t vm_aicode_o1_pl12(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 12U, 0U).ok;
}
uint8_t vm_aicode_o1_pl13(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 13U, 0U).ok;
}
uint8_t vm_aicode_o1_pl14(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 14U, 0U).ok;
}
uint8_t vm_aicode_o1_pl15(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 15U, 0U).ok;
}
uint8_t vm_aicode_o1_pl16(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 16U, 0U).ok;
}
uint8_t vm_aicode_o1_pl17(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 17U, 0U).ok;
}
uint8_t vm_aicode_o1_pl18(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 18U, 0U).ok;
}
uint8_t vm_aicode_o1_pl20(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 20U, 0U).ok;
}
uint8_t vm_aicode_o2_pl5(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 5U, 0U).ok;
}
uint8_t vm_aicode_o2_pl6(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 6U, 0U).ok;
}
uint8_t vm_aicode_o2_pl7(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 7U, 0U).ok;
}
uint8_t vm_aicode_o2_pl8(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 8U, 0U).ok;
}
uint8_t vm_aicode_o2_pl9(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 9U, 0U).ok;
}
uint8_t vm_aicode_o2_pl10(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 10U, 0U).ok;
}
uint8_t vm_aicode_o2_pl11(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 11U, 0U).ok;
}
uint8_t vm_aicode_o2_pl12(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 12U, 0U).ok;
}
uint8_t vm_aicode_o2_pl13(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 13U, 0U).ok;
}
uint8_t vm_aicode_o2_pl14(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 14U, 0U).ok;
}
uint8_t vm_aicode_o2_pl15(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 15U, 0U).ok;
}
uint8_t vm_aicode_o2_pl16(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 16U, 0U).ok;
}
uint8_t vm_aicode_o2_pl17(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 17U, 0U).ok;
}
uint8_t vm_aicode_o2_pl18(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 18U, 0U).ok;
}
uint8_t vm_aicode_o2_pl20(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 20U, 0U).ok;
}
uint8_t vm_aicode_o3_pl5(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 5U, 0U).ok;
}
uint8_t vm_aicode_o3_pl6(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 6U, 0U).ok;
}
uint8_t vm_aicode_o3_pl7(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 7U, 0U).ok;
}
uint8_t vm_aicode_o3_pl8(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 8U, 0U).ok;
}
uint8_t vm_aicode_o3_pl9(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 9U, 0U).ok;
}
uint8_t vm_aicode_o3_pl10(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 10U, 0U).ok;
}
uint8_t vm_aicode_o3_pl11(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 11U, 0U).ok;
}
uint8_t vm_aicode_o3_pl12(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 12U, 0U).ok;
}
uint8_t vm_aicode_o3_pl13(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 13U, 0U).ok;
}
uint8_t vm_aicode_o3_pl14(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 14U, 0U).ok;
}
uint8_t vm_aicode_o3_pl15(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 15U, 0U).ok;
}
uint8_t vm_aicode_o3_pl16(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 16U, 0U).ok;
}
uint8_t vm_aicode_o3_pl17(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 17U, 0U).ok;
}
uint8_t vm_aicode_o3_pl18(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 18U, 0U).ok;
}
uint8_t vm_aicode_o3_pl20(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 20U, 0U).ok;
}
uint8_t vm_aicode_o4_pl5(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 5U, 0U).ok;
}
uint8_t vm_aicode_o4_pl6(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 6U, 0U).ok;
}
uint8_t vm_aicode_o4_pl7(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 7U, 0U).ok;
}
uint8_t vm_aicode_o4_pl8(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 8U, 0U).ok;
}
uint8_t vm_aicode_o4_pl9(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 9U, 0U).ok;
}
uint8_t vm_aicode_o4_pl10(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 10U, 0U).ok;
}
uint8_t vm_aicode_o4_pl11(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 11U, 0U).ok;
}
uint8_t vm_aicode_o4_pl12(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 12U, 0U).ok;
}
uint8_t vm_aicode_o4_pl13(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 13U, 0U).ok;
}
uint8_t vm_aicode_o4_pl14(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 14U, 0U).ok;
}
uint8_t vm_aicode_o4_pl15(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 15U, 0U).ok;
}
uint8_t vm_aicode_o4_pl16(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 16U, 0U).ok;
}
uint8_t vm_aicode_o4_pl17(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 17U, 0U).ok;
}
uint8_t vm_aicode_o4_pl18(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 18U, 0U).ok;
}
uint8_t vm_aicode_o4_pl20(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!vm_ods_op0(op0, t0, vm_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op1, t1, vm_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op2, t2, vm_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!vm_ods_op1(op3, t3, vm_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = vm_ods_res(rb, 0ULL);
    if (!vm_ods_op0(*self, rv->type_tagged & ~7ULL, vm_s_result, 6U, 0U).ok) return 0;
    OpObj *pop = *self;
    uint64_t f2c = pop->flags2c;
    uint64_t p0 = (uint64_t)((char *)pop + 0x40) + (((f2c >> 23) & 1ULL) << 4);
    uint64_t p1 = (p0 + ((f2c >> 21) & 0x7f8ULL) + 7ULL) & ~7ULL;
    void *prop_ptr = (void *)(p1 + ((uint64_t)pop->f28 << 5));
    return vm_ods_prop(pop, prop_ptr, vm_s_prop, 20U, 0U).ok;
}
}
