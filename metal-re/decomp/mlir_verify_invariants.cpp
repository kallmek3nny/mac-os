/* Instruction-matching C++ decompilation of MLIR mlir::Op<...>::verifyInvariantsImpl,
 * op_definition_impl::verifyTraits, and ODS operand/result type verifiers in
 * 26B131-arm64e MetalPerformanceShadersGraph (and LLVM/MLIR binaries).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
struct LR { bool ok; };
LR vi_c0(void *op);
LR vi_c1(void *op);
LR vi_c2(void *op);
LR vi_c3(void *op);
LR vi_c4(void *op);
LR vi_c5(void *op);
LR vi_c6(void *op);
LR vi_c7(void *op);
LR vi_ck0(void *op, uint32_t k);
LR vi_ck1(void *op, uint32_t k);
LR vi_cr0(void **op_ptr);
LR vi_cr1(void **op_ptr);
LR vi_cr2(void **op_ptr);

struct OpObj {
    uint64_t pad0[4];
    uint32_t pad20;
    uint32_t num_results;
    uint64_t pad28[4];
    char *operands;
};
struct OpFlags {
    uint8_t pad0[0x2e];
    uint8_t flags2e;
    uint8_t pad2f[0x15];
    uint32_t count44;
};
struct ValObj { uint64_t pad; uint64_t type_tagged; };
extern const char vi_s_operand[] __attribute__((visibility("hidden")));
extern const char vi_s_result[] __attribute__((visibility("hidden")));
LR ods_chk_op0(OpObj *op, uint64_t ty, const char *kind, uint32_t klen, uint32_t idx);
LR ods_chk_op1(OpObj *op, uint64_t ty, const char *kind, uint32_t klen, uint32_t idx);
LR ods_chk_op2(OpObj *op, uint64_t ty, const char *kind, uint32_t klen, uint32_t idx);
LR ods_chk_attr(OpObj **self);
ValObj *ods_get_res(char *res_base, uint64_t idx);

bool vi_dir_2(void *op) {
    if (!vi_c0(op).ok) return false;
    return vi_c1(op).ok;
}
bool vi_dir_3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    return vi_c2(op).ok;
}
bool vi_dir_4(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_dir_5(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_dir_6(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_dir_7(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    if (!vi_c5(op).ok) return false;
    return vi_c6(op).ok;
}
bool vi_dir_8(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    if (!vi_c5(op).ok) return false;
    if (!vi_c6(op).ok) return false;
    return vi_c7(op).ok;
}
bool vi_dirk_2_p0_k1(void *op) {
    if (!vi_ck0(op, 1U).ok) return false;
    return vi_c1(op).ok;
}
bool vi_dirk_2_p1_k1(void *op) {
    if (!vi_c0(op).ok) return false;
    return vi_ck0(op, 1U).ok;
}
bool vi_dirk_2_p0_k2(void *op) {
    if (!vi_ck0(op, 2U).ok) return false;
    return vi_c1(op).ok;
}
bool vi_dirk_2_p1_k2(void *op) {
    if (!vi_c0(op).ok) return false;
    return vi_ck0(op, 2U).ok;
}
bool vi_dirk_2_p0_k3(void *op) {
    if (!vi_ck0(op, 3U).ok) return false;
    return vi_c1(op).ok;
}
bool vi_dirk_2_p1_k3(void *op) {
    if (!vi_c0(op).ok) return false;
    return vi_ck0(op, 3U).ok;
}
bool vi_dirk_2_p0_k4(void *op) {
    if (!vi_ck0(op, 4U).ok) return false;
    return vi_c1(op).ok;
}
bool vi_dirk_2_p1_k4(void *op) {
    if (!vi_c0(op).ok) return false;
    return vi_ck0(op, 4U).ok;
}
bool vi_dirk_2_p0_k5(void *op) {
    if (!vi_ck0(op, 5U).ok) return false;
    return vi_c1(op).ok;
}
bool vi_dirk_2_p1_k5(void *op) {
    if (!vi_c0(op).ok) return false;
    return vi_ck0(op, 5U).ok;
}
bool vi_dirk_3_p1_k1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    return vi_c2(op).ok;
}
bool vi_dirk_3_p2_k1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    return vi_ck0(op, 1U).ok;
}
bool vi_dirk_3_p1_k2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    return vi_c2(op).ok;
}
bool vi_dirk_3_p2_k2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    return vi_ck0(op, 2U).ok;
}
bool vi_dirk_3_p1_k3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    return vi_c2(op).ok;
}
bool vi_dirk_3_p2_k3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    return vi_ck0(op, 3U).ok;
}
bool vi_dirk_3_p1_k4(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    return vi_c2(op).ok;
}
bool vi_dirk_3_p2_k4(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    return vi_ck0(op, 4U).ok;
}
bool vi_dirk_3_p1_k5(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 5U).ok) return false;
    return vi_c2(op).ok;
}
bool vi_dirk_3_p2_k5(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    return vi_ck0(op, 5U).ok;
}
bool vi_dirk_4_p2_k1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    return vi_c3(op).ok;
}
bool vi_dirk_4_p3_k1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    return vi_ck0(op, 1U).ok;
}
bool vi_dirk_4_p2_k2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    return vi_c3(op).ok;
}
bool vi_dirk_4_p3_k2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    return vi_ck0(op, 2U).ok;
}
bool vi_dirk_4_p2_k3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    return vi_c3(op).ok;
}
bool vi_dirk_4_p3_k3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    return vi_ck0(op, 3U).ok;
}
bool vi_dirk_4_p2_k4(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    return vi_c3(op).ok;
}
bool vi_dirk_4_p3_k4(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    return vi_ck0(op, 4U).ok;
}
bool vi_dirk_4_p2_k5(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 5U).ok) return false;
    return vi_c3(op).ok;
}
bool vi_dirk_4_p3_k5(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    return vi_ck0(op, 5U).ok;
}
bool vi_dirk_5_p3_k1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    return vi_c4(op).ok;
}
bool vi_dirk_5_p4_k1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_ck0(op, 1U).ok;
}
bool vi_dirk_5_p3_k2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    return vi_c4(op).ok;
}
bool vi_dirk_5_p4_k2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_ck0(op, 2U).ok;
}
bool vi_dirk_5_p3_k3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    return vi_c4(op).ok;
}
bool vi_dirk_5_p4_k3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_ck0(op, 3U).ok;
}
bool vi_dirk_5_p3_k4(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    return vi_c4(op).ok;
}
bool vi_dirk_5_p4_k4(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_ck0(op, 4U).ok;
}
bool vi_dirk_5_p3_k5(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 5U).ok) return false;
    return vi_c4(op).ok;
}
bool vi_dirk_5_p4_k5(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_ck0(op, 5U).ok;
}
bool vi_dirk_6_p4_k1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    return vi_c5(op).ok;
}
bool vi_dirk_6_p5_k1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_ck0(op, 1U).ok;
}
bool vi_dirk_6_p4_k2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    return vi_c5(op).ok;
}
bool vi_dirk_6_p5_k2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_ck0(op, 2U).ok;
}
bool vi_dirk_6_p4_k3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    return vi_c5(op).ok;
}
bool vi_dirk_6_p5_k3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_ck0(op, 3U).ok;
}
bool vi_dirk_6_p4_k4(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    return vi_c5(op).ok;
}
bool vi_dirk_6_p5_k4(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_ck0(op, 4U).ok;
}
bool vi_dirk_6_p4_k5(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 5U).ok) return false;
    return vi_c5(op).ok;
}
bool vi_dirk_6_p5_k5(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_ck0(op, 5U).ok;
}
bool vi_ref_p1_k0_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p1_k0_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c1(op).ok;
}
bool vi_ref_p1_k0_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c1(op).ok) return false;
    return vi_c2(op).ok;
}
bool vi_ref_p1_k0_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p1_k0_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p1_k0_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c1(op).ok;
}
bool vi_ref_p2_k0_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p2_k0_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c2(op).ok;
}
bool vi_ref_p2_k0_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c2(op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p2_k0_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p2_k0_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p2_k0_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c2(op).ok;
}
bool vi_ref_p2_k1_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p2_k1_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c2(op).ok;
}
bool vi_ref_p2_k1_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c2(op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p2_k1_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p2_k1_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p2_k1_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c2(op).ok;
}
bool vi_ref_p2_k2_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p2_k2_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c2(op).ok;
}
bool vi_ref_p2_k2_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c2(op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p2_k2_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p2_k2_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p2_k2_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c2(op).ok;
}
bool vi_ref_p2_k3_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p2_k3_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c2(op).ok;
}
bool vi_ref_p2_k3_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c2(op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p2_k3_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p2_k3_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p2_k3_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c2(op).ok;
}
bool vi_ref_p2_k4_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p2_k4_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c2(op).ok;
}
bool vi_ref_p2_k4_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c2(op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p2_k4_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p2_k4_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p2_k4_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c2(op).ok;
}
bool vi_ref_p2_k5_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 5U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p2_k5_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 5U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c2(op).ok;
}
bool vi_ref_p2_k6_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 6U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p2_k6_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 6U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c2(op).ok;
}
bool vi_ref_p3_k0_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p3_k0_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p3_k0_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p3_k0_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p3_k0_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p3_k0_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p3_k1_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p3_k1_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p3_k1_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p3_k1_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p3_k1_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p3_k1_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p3_k2_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p3_k2_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p3_k2_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p3_k2_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p3_k2_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p3_k2_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p3_k3_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p3_k3_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p3_k3_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p3_k3_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p3_k3_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p3_k3_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p3_k4_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p3_k4_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p3_k4_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c3(op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p3_k4_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p3_k4_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p3_k4_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p3_k5_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 5U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p3_k5_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 5U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p3_k6_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 6U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p3_k6_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 6U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c3(op).ok;
}
bool vi_ref_p4_k0_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p4_k0_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p4_k0_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p4_k0_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c4(op).ok) return false;
    if (!vi_c5(op).ok) return false;
    return vi_c6(op).ok;
}
bool vi_ref_p4_k0_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p4_k0_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p4_k1_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p4_k1_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p4_k1_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p4_k1_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c4(op).ok) return false;
    if (!vi_c5(op).ok) return false;
    return vi_c6(op).ok;
}
bool vi_ref_p4_k1_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p4_k1_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p4_k2_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p4_k2_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p4_k2_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p4_k2_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c4(op).ok) return false;
    if (!vi_c5(op).ok) return false;
    return vi_c6(op).ok;
}
bool vi_ref_p4_k2_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p4_k2_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p4_k3_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p4_k3_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p4_k3_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p4_k3_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c4(op).ok) return false;
    if (!vi_c5(op).ok) return false;
    return vi_c6(op).ok;
}
bool vi_ref_p4_k3_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p4_k3_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p4_k4_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p4_k4_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p4_k4_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c4(op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p4_k4_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c4(op).ok) return false;
    if (!vi_c5(op).ok) return false;
    return vi_c6(op).ok;
}
bool vi_ref_p4_k4_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p4_k4_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p4_k5_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 5U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p4_k5_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 5U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p4_k6_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 6U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p4_k6_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 6U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c4(op).ok;
}
bool vi_ref_p5_k0_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p5_k0_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p5_k0_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c5(op).ok) return false;
    return vi_c6(op).ok;
}
bool vi_ref_p5_k0_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c5(op).ok) return false;
    if (!vi_c6(op).ok) return false;
    return vi_c7(op).ok;
}
bool vi_ref_p5_k0_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p5_k0_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p5_k1_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p5_k1_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p5_k1_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c5(op).ok) return false;
    return vi_c6(op).ok;
}
bool vi_ref_p5_k1_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c5(op).ok) return false;
    if (!vi_c6(op).ok) return false;
    return vi_c7(op).ok;
}
bool vi_ref_p5_k1_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p5_k1_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p5_k2_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p5_k2_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p5_k2_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c5(op).ok) return false;
    return vi_c6(op).ok;
}
bool vi_ref_p5_k2_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c5(op).ok) return false;
    if (!vi_c6(op).ok) return false;
    return vi_c7(op).ok;
}
bool vi_ref_p5_k2_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p5_k2_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p5_k3_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p5_k3_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p5_k3_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c5(op).ok) return false;
    return vi_c6(op).ok;
}
bool vi_ref_p5_k3_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c5(op).ok) return false;
    if (!vi_c6(op).ok) return false;
    return vi_c7(op).ok;
}
bool vi_ref_p5_k3_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p5_k3_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p5_k4_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p5_k4_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p5_k4_r1_q2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c5(op).ok) return false;
    return vi_c6(op).ok;
}
bool vi_ref_p5_k4_r1_q3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    if (!vi_c5(op).ok) return false;
    if (!vi_c6(op).ok) return false;
    return vi_c7(op).ok;
}
bool vi_ref_p5_k4_r2_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    return vi_cr1(&local_op).ok;
}
bool vi_ref_p5_k4_r2_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    local_op = op;
    if (!vi_cr1(&local_op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p5_k5_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 5U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p5_k5_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 5U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref_p5_k6_r1_q0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 6U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref_p5_k6_r1_q1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 6U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    return vi_c5(op).ok;
}
bool vi_ref2k_p3_k1_1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    if (!vi_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p3_k1_2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    if (!vi_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p3_k1_3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    if (!vi_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p3_k2_1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    if (!vi_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p3_k2_2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    if (!vi_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p3_k2_3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    if (!vi_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p3_k3_1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    if (!vi_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p3_k3_2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    if (!vi_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p3_k3_3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    if (!vi_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p3_k4_1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    if (!vi_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p3_k4_2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    if (!vi_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p3_k4_3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    if (!vi_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p4_k1_1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    if (!vi_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p4_k1_2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    if (!vi_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p4_k1_3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    if (!vi_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p4_k2_1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    if (!vi_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p4_k2_2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    if (!vi_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p4_k2_3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    if (!vi_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p4_k3_1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    if (!vi_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p4_k3_2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    if (!vi_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p4_k3_3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    if (!vi_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p4_k4_1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    if (!vi_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p4_k4_2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    if (!vi_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p4_k4_3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    if (!vi_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p5_k1_1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    if (!vi_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p5_k1_2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    if (!vi_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p5_k1_3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    if (!vi_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p5_k2_1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    if (!vi_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p5_k2_2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    if (!vi_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p5_k2_3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    if (!vi_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p5_k3_1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    if (!vi_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p5_k3_2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    if (!vi_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p5_k3_3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    if (!vi_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p5_k4_1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    if (!vi_ck1(op, 1U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p5_k4_2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    if (!vi_ck1(op, 2U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_ref2k_p5_k4_3(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 4U).ok) return false;
    if (!vi_ck1(op, 3U).ok) return false;
    void *local_op = op;
    return vi_cr0(&local_op).ok;
}
bool vi_flg_p3_k0_t1_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k0_t1_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k0_t1_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k0_t2_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k0_t2_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k0_t2_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k0_t3_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k0_t3_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k0_t3_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k0_t4_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k0_t4_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k0_t4_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k1_t1_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k1_t1_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k1_t1_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k1_t2_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k1_t2_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k1_t2_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k1_t3_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k1_t3_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k1_t3_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k1_t4_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k1_t4_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k1_t4_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k2_t1_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k2_t1_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k2_t1_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k2_t2_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k2_t2_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k2_t2_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k2_t3_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k2_t3_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k2_t3_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k2_t4_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k2_t4_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k2_t4_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k3_t1_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k3_t1_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k3_t1_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k3_t2_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k3_t2_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k3_t2_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k3_t3_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k3_t3_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k3_t3_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p3_k3_t4_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p3_k3_t4_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p3_k3_t4_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k0_t1_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k0_t1_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k0_t1_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k0_t2_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k0_t2_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k0_t2_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k0_t3_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k0_t3_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k0_t3_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k0_t4_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k0_t4_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k0_t4_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k1_t1_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k1_t1_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k1_t1_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k1_t2_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k1_t2_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k1_t2_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k1_t3_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k1_t3_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k1_t3_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k1_t4_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k1_t4_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k1_t4_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k2_t1_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k2_t1_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k2_t1_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k2_t2_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k2_t2_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k2_t2_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k2_t3_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k2_t3_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k2_t3_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k2_t4_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k2_t4_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k2_t4_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k3_t1_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k3_t1_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k3_t1_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k3_t2_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k3_t2_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k3_t2_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k3_t3_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k3_t3_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k3_t3_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p4_k3_t4_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p4_k3_t4_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p4_k3_t4_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k0_t1_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k0_t1_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k0_t1_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k0_t2_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k0_t2_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k0_t2_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k0_t3_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k0_t3_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k0_t3_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k0_t4_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k0_t4_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k0_t4_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_c4(op).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k1_t1_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k1_t1_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k1_t1_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k1_t2_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k1_t2_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k1_t2_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k1_t3_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k1_t3_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k1_t3_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k1_t4_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k1_t4_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k1_t4_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 1U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k2_t1_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k2_t1_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k2_t1_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k2_t2_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k2_t2_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k2_t2_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k2_t3_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k2_t3_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k2_t3_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k2_t4_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k2_t4_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k2_t4_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 2U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k3_t1_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k3_t1_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k3_t1_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 1U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k3_t2_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k3_t2_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k3_t2_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 2U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k3_t3_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k3_t3_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k3_t3_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 3U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
bool vi_flg_p5_k3_t4_tk0(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_c7(op).ok;
    }
    return true;
}
bool vi_flg_p5_k3_t4_tk1(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 1U).ok;
    }
    return true;
}
bool vi_flg_p5_k3_t4_tk2(void *op) {
    if (!vi_c0(op).ok) return false;
    if (!vi_c1(op).ok) return false;
    if (!vi_c2(op).ok) return false;
    if (!vi_c3(op).ok) return false;
    if (!vi_ck0(op, 3U).ok) return false;
    void *local_op = op;
    if (!vi_cr0(&local_op).ok) return false;
    const OpFlags *f = (const OpFlags *)op;
    if ((f->flags2e & 0x80U) && f->count44 >= 4U) {
        return vi_ck1(op, 2U).ok;
    }
    return true;
}
uint8_t vi_ods_u8_o0_r1(OpObj **self) {
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    return ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
bool vi_ods_bool_o0_r1(OpObj **self) {
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    return ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
uint8_t vi_ods_u8_o0_r2(OpObj **self) {
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    if (!ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return 0;
    OpObj *rop1 = *self;
    char *rp1 = (char *)rop1 - 0x10;
    char *rb1 = rop1->num_results ? rp1 : nullptr;
    ValObj *rv1 = ods_get_res(rb1, 1ULL);
    return ods_chk_op0(*self, rv1->type_tagged & ~7ULL, vi_s_result, 6U, 1U).ok;
}
bool vi_ods_bool_o0_r2(OpObj **self) {
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    if (!ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return false;
    OpObj *rop1 = *self;
    char *rp1 = (char *)rop1 - 0x10;
    char *rb1 = rop1->num_results ? rp1 : nullptr;
    ValObj *rv1 = ods_get_res(rb1, 1ULL);
    return ods_chk_op0(*self, rv1->type_tagged & ~7ULL, vi_s_result, 6U, 1U).ok;
}
uint8_t vi_ods_u8_o1_r0(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    return ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok;
}
bool vi_ods_bool_o1_r0(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    return ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok;
}
uint8_t vi_ods_u8_o1_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    return ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
bool vi_ods_bool_o1_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    return ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
uint8_t vi_ods_u8_o1_r2(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    if (!ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return 0;
    OpObj *rop1 = *self;
    char *rp1 = (char *)rop1 - 0x10;
    char *rb1 = rop1->num_results ? rp1 : nullptr;
    ValObj *rv1 = ods_get_res(rb1, 1ULL);
    return ods_chk_op0(*self, rv1->type_tagged & ~7ULL, vi_s_result, 6U, 1U).ok;
}
bool vi_ods_bool_o1_r2(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    if (!ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return false;
    OpObj *rop1 = *self;
    char *rp1 = (char *)rop1 - 0x10;
    char *rb1 = rop1->num_results ? rp1 : nullptr;
    ValObj *rv1 = ods_get_res(rb1, 1ULL);
    return ods_chk_op0(*self, rv1->type_tagged & ~7ULL, vi_s_result, 6U, 1U).ok;
}
uint8_t vi_ods_u8_o2_r0(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    return ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok;
}
bool vi_ods_bool_o2_r0(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    return ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok;
}
uint8_t vi_ods_u8_o2_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    return ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
bool vi_ods_bool_o2_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return false;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    return ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
uint8_t vi_ods_u8_o2_r2(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    if (!ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return 0;
    OpObj *rop1 = *self;
    char *rp1 = (char *)rop1 - 0x10;
    char *rb1 = rop1->num_results ? rp1 : nullptr;
    ValObj *rv1 = ods_get_res(rb1, 1ULL);
    return ods_chk_op0(*self, rv1->type_tagged & ~7ULL, vi_s_result, 6U, 1U).ok;
}
bool vi_ods_bool_o2_r2(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return false;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    if (!ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return false;
    OpObj *rop1 = *self;
    char *rp1 = (char *)rop1 - 0x10;
    char *rb1 = rop1->num_results ? rp1 : nullptr;
    ValObj *rv1 = ods_get_res(rb1, 1ULL);
    return ods_chk_op0(*self, rv1->type_tagged & ~7ULL, vi_s_result, 6U, 1U).ok;
}
uint8_t vi_ods_u8_o3_r0(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    return ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok;
}
bool vi_ods_bool_o3_r0(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return false;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    return ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok;
}
uint8_t vi_ods_u8_o3_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    return ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
bool vi_ods_bool_o3_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return false;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return false;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    return ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
uint8_t vi_ods_u8_o3_r2(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    if (!ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return 0;
    OpObj *rop1 = *self;
    char *rp1 = (char *)rop1 - 0x10;
    char *rb1 = rop1->num_results ? rp1 : nullptr;
    ValObj *rv1 = ods_get_res(rb1, 1ULL);
    return ods_chk_op0(*self, rv1->type_tagged & ~7ULL, vi_s_result, 6U, 1U).ok;
}
bool vi_ods_bool_o3_r2(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return false;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return false;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    if (!ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return false;
    OpObj *rop1 = *self;
    char *rp1 = (char *)rop1 - 0x10;
    char *rb1 = rop1->num_results ? rp1 : nullptr;
    ValObj *rv1 = ods_get_res(rb1, 1ULL);
    return ods_chk_op0(*self, rv1->type_tagged & ~7ULL, vi_s_result, 6U, 1U).ok;
}
uint8_t vi_ods_u8_o4_r0(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    return ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok;
}
bool vi_ods_bool_o4_r0(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return false;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return false;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    return ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok;
}
uint8_t vi_ods_u8_o4_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    return ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
bool vi_ods_bool_o4_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return false;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return false;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return false;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    return ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
uint8_t vi_ods_u8_o4_r2(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    if (!ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return 0;
    OpObj *rop1 = *self;
    char *rp1 = (char *)rop1 - 0x10;
    char *rb1 = rop1->num_results ? rp1 : nullptr;
    ValObj *rv1 = ods_get_res(rb1, 1ULL);
    return ods_chk_op0(*self, rv1->type_tagged & ~7ULL, vi_s_result, 6U, 1U).ok;
}
bool vi_ods_bool_o4_r2(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return false;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return false;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return false;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    if (!ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return false;
    OpObj *rop1 = *self;
    char *rp1 = (char *)rop1 - 0x10;
    char *rb1 = rop1->num_results ? rp1 : nullptr;
    ValObj *rv1 = ods_get_res(rb1, 1ULL);
    return ods_chk_op0(*self, rv1->type_tagged & ~7ULL, vi_s_result, 6U, 1U).ok;
}
uint8_t vi_ods_u8_o5_r0(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return 0;
    OpObj *op4 = *self;
    uint64_t t4 = (*(const ValObj *const *)(op4->operands + 0x98))->type_tagged & ~7ULL;
    return ods_chk_op1(op4, t4, vi_s_operand, 7U, 4U).ok;
}
bool vi_ods_bool_o5_r0(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return false;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return false;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return false;
    OpObj *op4 = *self;
    uint64_t t4 = (*(const ValObj *const *)(op4->operands + 0x98))->type_tagged & ~7ULL;
    return ods_chk_op1(op4, t4, vi_s_operand, 7U, 4U).ok;
}
uint8_t vi_ods_u8_o5_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return 0;
    OpObj *op4 = *self;
    uint64_t t4 = (*(const ValObj *const *)(op4->operands + 0x98))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op4, t4, vi_s_operand, 7U, 4U).ok) return 0;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    return ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
bool vi_ods_bool_o5_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return false;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return false;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return false;
    OpObj *op4 = *self;
    uint64_t t4 = (*(const ValObj *const *)(op4->operands + 0x98))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op4, t4, vi_s_operand, 7U, 4U).ok) return false;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    return ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
uint8_t vi_ods_u8_o5_r2(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return 0;
    OpObj *op4 = *self;
    uint64_t t4 = (*(const ValObj *const *)(op4->operands + 0x98))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op4, t4, vi_s_operand, 7U, 4U).ok) return 0;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    if (!ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return 0;
    OpObj *rop1 = *self;
    char *rp1 = (char *)rop1 - 0x10;
    char *rb1 = rop1->num_results ? rp1 : nullptr;
    ValObj *rv1 = ods_get_res(rb1, 1ULL);
    return ods_chk_op0(*self, rv1->type_tagged & ~7ULL, vi_s_result, 6U, 1U).ok;
}
bool vi_ods_bool_o5_r2(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return false;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return false;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return false;
    OpObj *op4 = *self;
    uint64_t t4 = (*(const ValObj *const *)(op4->operands + 0x98))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op4, t4, vi_s_operand, 7U, 4U).ok) return false;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    if (!ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return false;
    OpObj *rop1 = *self;
    char *rp1 = (char *)rop1 - 0x10;
    char *rb1 = rop1->num_results ? rp1 : nullptr;
    ValObj *rv1 = ods_get_res(rb1, 1ULL);
    return ods_chk_op0(*self, rv1->type_tagged & ~7ULL, vi_s_result, 6U, 1U).ok;
}
uint8_t vi_ods_u8_o6_r0(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return 0;
    OpObj *op4 = *self;
    uint64_t t4 = (*(const ValObj *const *)(op4->operands + 0x98))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op4, t4, vi_s_operand, 7U, 4U).ok) return 0;
    OpObj *op5 = *self;
    uint64_t t5 = (*(const ValObj *const *)(op5->operands + 0xb8))->type_tagged & ~7ULL;
    return ods_chk_op1(op5, t5, vi_s_operand, 7U, 5U).ok;
}
bool vi_ods_bool_o6_r0(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return false;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return false;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return false;
    OpObj *op4 = *self;
    uint64_t t4 = (*(const ValObj *const *)(op4->operands + 0x98))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op4, t4, vi_s_operand, 7U, 4U).ok) return false;
    OpObj *op5 = *self;
    uint64_t t5 = (*(const ValObj *const *)(op5->operands + 0xb8))->type_tagged & ~7ULL;
    return ods_chk_op1(op5, t5, vi_s_operand, 7U, 5U).ok;
}
uint8_t vi_ods_u8_o6_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return 0;
    OpObj *op4 = *self;
    uint64_t t4 = (*(const ValObj *const *)(op4->operands + 0x98))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op4, t4, vi_s_operand, 7U, 4U).ok) return 0;
    OpObj *op5 = *self;
    uint64_t t5 = (*(const ValObj *const *)(op5->operands + 0xb8))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op5, t5, vi_s_operand, 7U, 5U).ok) return 0;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    return ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
bool vi_ods_bool_o6_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return false;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return false;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return false;
    OpObj *op4 = *self;
    uint64_t t4 = (*(const ValObj *const *)(op4->operands + 0x98))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op4, t4, vi_s_operand, 7U, 4U).ok) return false;
    OpObj *op5 = *self;
    uint64_t t5 = (*(const ValObj *const *)(op5->operands + 0xb8))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op5, t5, vi_s_operand, 7U, 5U).ok) return false;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    return ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
uint8_t vi_ods_u8_o6_r2(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return 0;
    OpObj *op4 = *self;
    uint64_t t4 = (*(const ValObj *const *)(op4->operands + 0x98))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op4, t4, vi_s_operand, 7U, 4U).ok) return 0;
    OpObj *op5 = *self;
    uint64_t t5 = (*(const ValObj *const *)(op5->operands + 0xb8))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op5, t5, vi_s_operand, 7U, 5U).ok) return 0;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    if (!ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return 0;
    OpObj *rop1 = *self;
    char *rp1 = (char *)rop1 - 0x10;
    char *rb1 = rop1->num_results ? rp1 : nullptr;
    ValObj *rv1 = ods_get_res(rb1, 1ULL);
    return ods_chk_op0(*self, rv1->type_tagged & ~7ULL, vi_s_result, 6U, 1U).ok;
}
bool vi_ods_bool_o6_r2(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return false;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return false;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return false;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return false;
    OpObj *op4 = *self;
    uint64_t t4 = (*(const ValObj *const *)(op4->operands + 0x98))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op4, t4, vi_s_operand, 7U, 4U).ok) return false;
    OpObj *op5 = *self;
    uint64_t t5 = (*(const ValObj *const *)(op5->operands + 0xb8))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op5, t5, vi_s_operand, 7U, 5U).ok) return false;
    OpObj *rop0 = *self;
    char *rp0 = (char *)rop0 - 0x10;
    char *rb0 = rop0->num_results ? rp0 : nullptr;
    ValObj *rv0 = ods_get_res(rb0, 0ULL);
    if (!ods_chk_op0(*self, rv0->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return false;
    OpObj *rop1 = *self;
    char *rp1 = (char *)rop1 - 0x10;
    char *rb1 = rop1->num_results ? rp1 : nullptr;
    ValObj *rv1 = ods_get_res(rb1, 1ULL);
    return ods_chk_op0(*self, rv1->type_tagged & ~7ULL, vi_s_result, 6U, 1U).ok;
}
uint8_t vi_ods_pre_o1_r1(OpObj **self) {
    if (!ods_chk_attr(self).ok) return 0;
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = ods_get_res(rb, 0ULL);
    return ods_chk_op0(*self, rv->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
uint8_t vi_ods_post_o1_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = ods_get_res(rb, 0ULL);
    if (!ods_chk_op0(*self, rv->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return 0;
    return ods_chk_attr(self).ok;
}
uint8_t vi_ods_pre_o2_r1(OpObj **self) {
    if (!ods_chk_attr(self).ok) return 0;
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = ods_get_res(rb, 0ULL);
    return ods_chk_op0(*self, rv->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
uint8_t vi_ods_post_o2_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = ods_get_res(rb, 0ULL);
    if (!ods_chk_op0(*self, rv->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return 0;
    return ods_chk_attr(self).ok;
}
uint8_t vi_ods_pre_o3_r1(OpObj **self) {
    if (!ods_chk_attr(self).ok) return 0;
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = ods_get_res(rb, 0ULL);
    return ods_chk_op0(*self, rv->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
uint8_t vi_ods_post_o3_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = ods_get_res(rb, 0ULL);
    if (!ods_chk_op0(*self, rv->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return 0;
    return ods_chk_attr(self).ok;
}
uint8_t vi_ods_pre_o4_r1(OpObj **self) {
    if (!ods_chk_attr(self).ok) return 0;
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = ods_get_res(rb, 0ULL);
    return ods_chk_op0(*self, rv->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok;
}
uint8_t vi_ods_post_o4_r1(OpObj **self) {
    OpObj *op0 = *self;
    uint64_t t0 = (*(const ValObj *const *)(op0->operands + 0x18))->type_tagged & ~7ULL;
    if (!ods_chk_op0(op0, t0, vi_s_operand, 7U, 0U).ok) return 0;
    OpObj *op1 = *self;
    uint64_t t1 = (*(const ValObj *const *)(op1->operands + 0x38))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op1, t1, vi_s_operand, 7U, 1U).ok) return 0;
    OpObj *op2 = *self;
    uint64_t t2 = (*(const ValObj *const *)(op2->operands + 0x58))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op2, t2, vi_s_operand, 7U, 2U).ok) return 0;
    OpObj *op3 = *self;
    uint64_t t3 = (*(const ValObj *const *)(op3->operands + 0x78))->type_tagged & ~7ULL;
    if (!ods_chk_op1(op3, t3, vi_s_operand, 7U, 3U).ok) return 0;
    OpObj *rop = *self;
    char *rp = (char *)rop - 0x10;
    char *rb = rop->num_results ? rp : nullptr;
    ValObj *rv = ods_get_res(rb, 0ULL);
    if (!ods_chk_op0(*self, rv->type_tagged & ~7ULL, vi_s_result, 6U, 0U).ok) return 0;
    return ods_chk_attr(self).ok;
}
}
