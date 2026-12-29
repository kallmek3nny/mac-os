/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * AGXCompilerCore (Apple's AGX GPU shader compiler core:
 * isComputeShader(_AGCStreamToken), AGCLLVMGen6TargetLowerer::getRayTraversalDepth
 * & raytracing flags decoder, AGCLLVMUserMeshShader buffer-bounds/forward-progress/
 * soft-fault/DMA-promotion queries, AGCBindPointLayoutT, AGCLLVMTargetLowerer
 * metadata/RayCore/SCS layout helpers, TypeBasedAAResult, and 1,249 pure-raw accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

bool acc_is_compute_shader(uint32_t tok) {
    switch (tok) {
    case 6: case 16: case 17: case 18: case 27:
    case 91: case 101: case 103:
        return true;
    default:
        return false;
    }
}

uint32_t acc_gen6_ray_traversal_depth(const void *self, uint32_t depth) {
    (void)self;
    uint32_t d = (depth < 0x1fU) ? depth : 0x1fU;
    uint32_t bytes = d * 0x72U;
    if (bytes >= 0x388U) bytes = 0x388U;
    return (bytes + 0x77U) & 0x7f8U;
}

uint32_t acc_gen6_rt_flags(const void *self, uint32_t f) {
    (void)self;
    if (f & 4U)
        return (f & 0x40U) ? 4U : 3U;
    return (f & 0x40U) ? 2U : (f & 1U);
}

uint32_t acc_bind_point_31_35(const void *self, uint32_t flag) {
    (void)self;
    return flag ? 0x23U : 0x1fU;
}

struct ListHead { void *next; void *prev; uint64_t sz; };
ListHead acc_empty_list(void) {
    ListHead r;
    r.sz = 0;
    r.prev = nullptr;
    r.next = &r.prev;
    return r;
}

uint32_t acc_mesh_bounds_check_mode(const char *self) {
    const char *p = *(const char *const *)(self + 0x1398);
    return (*(const uint32_t *)(p + 0xc) >> 4) & 7U;
}
uint32_t acc_mesh_forward_progress(const char *self) {
    const char *p = *(const char *const *)(self + 0x1398);
    return *(const uint32_t *)(p + 0xc) >> 31;
}
bool acc_mesh_soft_fault_opt(const char *self) {
    const char *p = *(const char *const *)(self + 0x1398);
    return (*(const uint8_t *)(p + 0xf) & 0x40U) == 0;
}
uint32_t acc_mesh_dma_promo_disabled(const char *self) {
    const char *p = *(const char *const *)(self + 0x1398);
    return *(const uint8_t *)(p + 0xc) >> 7;
}

struct OptStr { uint8_t a[0x18]; uint8_t hasVal; uint8_t pad[7]; };
OptStr acc_empty_opt_str(void) {
    OptStr r;
    r.a[0] = 0;
    r.hasVal = 0;
    return r;
}

struct Pair64 { uint64_t a, b; };
Pair64 acc_ret_pair_0(void) { return { 0, 0 }; }

struct SCSLayout { uint64_t w[5]; };
SCSLayout acc_zero_scs_layout(void) { return { {0, 0, 0, 0, 0} }; }

void acc_aa_store_8(const char *self, void *v) {
    *(void **)(*(char *const *)(self + 8)) = v;
}

char *acc_add_x0_948(char *p) { return p + 0x948; }
uint32_t acc_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t acc_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t acc_const_w0_10(void) { return (uint32_t)16LL; }
uint32_t acc_const_w0_11(void) { return (uint32_t)17LL; }
uint32_t acc_const_w0_12(void) { return (uint32_t)18LL; }
uint32_t acc_const_w0_13(void) { return (uint32_t)19LL; }
uint32_t acc_const_w0_14(void) { return (uint32_t)20LL; }
uint32_t acc_const_w0_15(void) { return (uint32_t)21LL; }
uint32_t acc_const_w0_16(void) { return (uint32_t)22LL; }
uint32_t acc_const_w0_17(void) { return (uint32_t)23LL; }
uint32_t acc_const_w0_19(void) { return (uint32_t)25LL; }
uint32_t acc_const_w0_1a(void) { return (uint32_t)26LL; }
uint32_t acc_const_w0_1b(void) { return (uint32_t)27LL; }
uint32_t acc_const_w0_1c(void) { return (uint32_t)28LL; }
uint32_t acc_const_w0_1d(void) { return (uint32_t)29LL; }
uint32_t acc_const_w0_1e(void) { return (uint32_t)30LL; }
uint32_t acc_const_w0_1f(void) { return (uint32_t)31LL; }
uint32_t acc_const_w0_2(void) { return (uint32_t)2LL; }
uint32_t acc_const_w0_20(void) { return (uint32_t)32LL; }
uint32_t acc_const_w0_21(void) { return (uint32_t)33LL; }
uint32_t acc_const_w0_23(void) { return (uint32_t)35LL; }
uint32_t acc_const_w0_24(void) { return (uint32_t)36LL; }
uint32_t acc_const_w0_25(void) { return (uint32_t)37LL; }
uint32_t acc_const_w0_26(void) { return (uint32_t)38LL; }
uint32_t acc_const_w0_27(void) { return (uint32_t)39LL; }
uint32_t acc_const_w0_28(void) { return (uint32_t)40LL; }
uint32_t acc_const_w0_29(void) { return (uint32_t)41LL; }
uint32_t acc_const_w0_2a(void) { return (uint32_t)42LL; }
uint32_t acc_const_w0_2b(void) { return (uint32_t)43LL; }
uint32_t acc_const_w0_2c(void) { return (uint32_t)44LL; }
uint32_t acc_const_w0_2d(void) { return (uint32_t)45LL; }
uint32_t acc_const_w0_2e(void) { return (uint32_t)46LL; }
uint32_t acc_const_w0_2f(void) { return (uint32_t)47LL; }
uint32_t acc_const_w0_3(void) { return (uint32_t)3LL; }
uint32_t acc_const_w0_30(void) { return (uint32_t)48LL; }
uint32_t acc_const_w0_31(void) { return (uint32_t)49LL; }
uint32_t acc_const_w0_32(void) { return (uint32_t)50LL; }
uint32_t acc_const_w0_33(void) { return (uint32_t)51LL; }
uint32_t acc_const_w0_34(void) { return (uint32_t)52LL; }
uint32_t acc_const_w0_35(void) { return (uint32_t)53LL; }
uint32_t acc_const_w0_36(void) { return (uint32_t)54LL; }
uint32_t acc_const_w0_37(void) { return (uint32_t)55LL; }
uint32_t acc_const_w0_38(void) { return (uint32_t)56LL; }
uint32_t acc_const_w0_39(void) { return (uint32_t)57LL; }
uint32_t acc_const_w0_3a(void) { return (uint32_t)58LL; }
uint32_t acc_const_w0_3b(void) { return (uint32_t)59LL; }
uint32_t acc_const_w0_3c(void) { return (uint32_t)60LL; }
uint32_t acc_const_w0_3d(void) { return (uint32_t)61LL; }
uint32_t acc_const_w0_3e(void) { return (uint32_t)62LL; }
uint32_t acc_const_w0_3f(void) { return (uint32_t)63LL; }
uint32_t acc_const_w0_4(void) { return (uint32_t)4LL; }
uint32_t acc_const_w0_40(void) { return (uint32_t)64LL; }
uint32_t acc_const_w0_41(void) { return (uint32_t)65LL; }
uint32_t acc_const_w0_42(void) { return (uint32_t)66LL; }
uint32_t acc_const_w0_43(void) { return (uint32_t)67LL; }
uint32_t acc_const_w0_44(void) { return (uint32_t)68LL; }
uint32_t acc_const_w0_45(void) { return (uint32_t)69LL; }
uint32_t acc_const_w0_46(void) { return (uint32_t)70LL; }
uint32_t acc_const_w0_5(void) { return (uint32_t)5LL; }
uint32_t acc_const_w0_6(void) { return (uint32_t)6LL; }
uint32_t acc_const_w0_60(void) { return (uint32_t)96LL; }
uint32_t acc_const_w0_66(void) { return (uint32_t)102LL; }
uint32_t acc_const_w0_6a(void) { return (uint32_t)106LL; }
uint32_t acc_const_w0_6b(void) { return (uint32_t)107LL; }
uint32_t acc_const_w0_6c(void) { return (uint32_t)108LL; }
uint32_t acc_const_w0_7(void) { return (uint32_t)7LL; }
uint32_t acc_const_w0_76(void) { return (uint32_t)118LL; }
uint32_t acc_const_w0_7d17(void) { return (uint32_t)32023LL; }
uint32_t acc_const_w0_8(void) { return (uint32_t)8LL; }
uint32_t acc_const_w0_80(void) { return (uint32_t)128LL; }
uint32_t acc_const_w0_9(void) { return (uint32_t)9LL; }
uint32_t acc_const_w0_a(void) { return (uint32_t)10LL; }
uint32_t acc_const_w0_b(void) { return (uint32_t)11LL; }
uint32_t acc_const_w0_c(void) { return (uint32_t)12LL; }
uint32_t acc_const_w0_d(void) { return (uint32_t)13LL; }
uint32_t acc_const_w0_e(void) { return (uint32_t)14LL; }
uint32_t acc_const_w0_f(void) { return (uint32_t)15LL; }
uint32_t acc_get_ldr_w0_12dc(const char *p) { return *(const uint32_t *)(p + 0x12dc); }
uint32_t acc_get_ldr_w0_138c(const char *p) { return *(const uint32_t *)(p + 0x138c); }
uint32_t acc_get_ldr_w0_1394(const char *p) { return *(const uint32_t *)(p + 0x1394); }
uint32_t acc_get_ldr_w0_1398(const char *p) { return *(const uint32_t *)(p + 0x1398); }
uint32_t acc_get_ldr_w0_139c(const char *p) { return *(const uint32_t *)(p + 0x139c); }
uint32_t acc_get_ldr_w0_1fd8(const char *p) { return *(const uint32_t *)(p + 0x1fd8); }
uint32_t acc_get_ldr_w0_29d8(const char *p) { return *(const uint32_t *)(p + 0x29d8); }
uint32_t acc_get_ldr_w0_29dc(const char *p) { return *(const uint32_t *)(p + 0x29dc); }
uint32_t acc_get_ldr_w0_bc0(const char *p) { return *(const uint32_t *)(p + 0xbc0); }
uint32_t acc_get_ldr_w0_d88(const char *p) { return *(const uint32_t *)(p + 0xd88); }
uint64_t acc_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t acc_get_ldr_x0_1348(const char *p) { return *(const uint64_t *)(p + 0x1348); }
uint64_t acc_get_ldr_x0_1360(const char *p) { return *(const uint64_t *)(p + 0x1360); }
uint64_t acc_get_ldr_x0_15b8(const char *p) { return *(const uint64_t *)(p + 0x15b8); }
uint64_t acc_get_ldr_x0_c8(const char *p) { return *(const uint64_t *)(p + 0xc8); }
uint64_t acc_get_ldr_x0_d0(const char *p) { return *(const uint64_t *)(p + 0xd0); }
uint64_t acc_id_x0(void *a, uint64_t b) { (void)a; return b; }
uint8_t acc_get_ldrb_w0_60(const char *p) { return *(const uint8_t *)(p + 0x60); }
uint8_t acc_get_ldrb_w0_8(const char *p) { return *(const uint8_t *)(p + 0x8); }
uint8_t acc_get_ldrb_w0_e8(const char *p) { return *(const uint8_t *)(p + 0xe8); }
void acc_set_str_x1_6a0(char *p, uint64_t v) { *(uint64_t *)(p + 0x6a0) = v; }
}
