/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * Metal.framework (Apple's core Metal API framework:
 * MTLCompilerScheduler::QOSToID, MTLRenderPipelineColorAttachmentDescriptorArrayInternal,
 * MTLVertexAttributeInternal::isActive, MTLTileRenderPipelineDescriptor
 * requiredThreadsPerThreadgroup, MTLGetPackFloatFunction lambdas,
 * MultiLevelBinaryFSCache, _MTLDevice constant samplers & tile function keys,
 * MTLPipelineLibrarySerializer, _Block_byref_object_copy_, and 2,800+ core
 * Metal descriptor & API getters/setters).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

int mfr_compiler_sched_qos_to_id(int qos) {
    if (qos <= 0x14) {
        if (qos == 0x00) return 0;
        if (qos == 0x09) return 1;
        return (qos == 0x11) ? 2 : -1;
    }
    if (qos == 0x15) return 3;
    if (qos == 0x21) return 5;
    return (qos == 0x19) ? 4 : -1;
}

void *mfr_arr_idx_8(const char *self, void *sel, size_t idx) {
    (void)sel;
    const void *const *arr = (const void *const *)(self + 8);
    return (void *)arr[idx];
}

struct F16B { uint64_t a, b; };
uint32_t mfr_pack_float_16(const F16B *src, F16B *dst) { *dst = *src; return 16U; }
uint32_t mfr_pack_float_4(const uint32_t *src, uint32_t *dst) { *dst = *src; return 4U; }

struct Vec3At30 { uint64_t pad[6]; uint64_t a, b, c; };
void mfr_block_byref_copy_30(Vec3At30 *dst, Vec3At30 *src) {
    dst->a = 0; dst->b = 0; dst->c = 0;
    uint64_t a = src->a, b = src->b;
    dst->a = a; dst->b = b;
    dst->c = src->c;
    src->a = 0; src->b = 0; src->c = 0;
}

uint32_t mfr_bit0_u8_8(const uint8_t *self) { return self[8] & 1U; }

uint32_t mfr_cache_zero_x2_x3(void *a, void *b, uint64_t *c, uint64_t *d) {
    (void)a; (void)b; *c = 0; *d = 0; return 0;
}
uint32_t mfr_cache_zero_x2(void *a, void *b, uint64_t *c) {
    (void)a; (void)b; *c = 0; return 0;
}
void *mfr_zero_x4_ret_null(void *a, void *b, void *c, void *d, uint64_t *e) {
    (void)a; (void)b; (void)c; (void)d; *e = 0; return nullptr;
}
void mfr_zero_x4_x3_x2(void *a, void *b, uint64_t *c, uint64_t *d, uint64_t *e) {
    (void)a; (void)b; *e = 0; *d = 0; *c = 0;
}

struct S24 { uint64_t a, b, c; };
S24 mfr_get_s24_20(const char *self) { return *(const S24 *)(self + 0x20); }
void mfr_set_s24_20(char *self, void *sel, const S24 *v) { (void)sel; *(S24 *)(self + 0x20) = *v; }

void *mfr_deref_8_8(const char *self) {
    const char *p = *(const char *const *)(self + 8);
    return *(void *const *)(p + 8);
}

char *mfr_add_x0_10(char *p) { return p + 0x10; }
char *mfr_add_x0_190(char *p) { return p + 0x190; }
char *mfr_add_x0_20(char *p) { return p + 0x20; }
char *mfr_add_x0_210(char *p) { return p + 0x210; }
char *mfr_add_x0_30(char *p) { return p + 0x30; }
char *mfr_add_x0_38(char *p) { return p + 0x38; }
char *mfr_add_x0_54(char *p) { return p + 0x54; }
char *mfr_add_x0_8(char *p) { return p + 0x8; }
char *mfr_add_x0_98(char *p) { return p + 0x98; }
double mfr_get_ldr_d0_60(const char *p) { return *(const double *)(p + 0x60); }
float mfr_get_ldr_s0_10(const char *p) { return *(const float *)(p + 0x10); }
float mfr_get_ldr_s0_14(const char *p) { return *(const float *)(p + 0x14); }
float mfr_get_ldr_s0_18(const char *p) { return *(const float *)(p + 0x18); }
float mfr_get_ldr_s0_1c(const char *p) { return *(const float *)(p + 0x1c); }
float mfr_get_ldr_s0_20(const char *p) { return *(const float *)(p + 0x20); }
float mfr_get_ldr_s0_24(const char *p) { return *(const float *)(p + 0x24); }
float mfr_get_ldr_s0_38(const char *p) { return *(const float *)(p + 0x38); }
float mfr_get_ldr_s0_40(const char *p) { return *(const float *)(p + 0x40); }
float mfr_get_ldr_s0_50(const char *p) { return *(const float *)(p + 0x50); }
float mfr_get_ldr_s0_60(const char *p) { return *(const float *)(p + 0x60); }
float mfr_get_ldr_s0_64(const char *p) { return *(const float *)(p + 0x64); }
float mfr_get_ldr_s0_68(const char *p) { return *(const float *)(p + 0x68); }
float mfr_get_ldr_s0_6c(const char *p) { return *(const float *)(p + 0x6c); }
float mfr_get_ldr_s0_70(const char *p) { return *(const float *)(p + 0x70); }
float mfr_get_ldr_s0_74(const char *p) { return *(const float *)(p + 0x74); }
float mfr_get_ldr_s0_78(const char *p) { return *(const float *)(p + 0x78); }
float mfr_get_ldr_s0_7c(const char *p) { return *(const float *)(p + 0x7c); }
float mfr_get_ldr_s0_c(const char *p) { return *(const float *)(p + 0xc); }
float mfr_get_ldr_s0_f8(const char *p) { return *(const float *)(p + 0xf8); }
uint16_t mfr_get_ldrh_w0_18(const char *p) { return *(const uint16_t *)(p + 0x18); }
uint16_t mfr_get_ldrh_w0_22(const char *p) { return *(const uint16_t *)(p + 0x22); }
uint16_t mfr_get_ldrh_w0_28(const char *p) { return *(const uint16_t *)(p + 0x28); }
uint16_t mfr_get_ldrh_w0_2a(const char *p) { return *(const uint16_t *)(p + 0x2a); }
uint16_t mfr_get_ldrh_w0_78(const char *p) { return *(const uint16_t *)(p + 0x78); }
uint16_t mfr_get_ldrh_w0_a8(const char *p) { return *(const uint16_t *)(p + 0xa8); }
uint16_t mfr_get_ldrh_w0_aa(const char *p) { return *(const uint16_t *)(p + 0xaa); }
uint16_t mfr_get_ldrh_w0_ac(const char *p) { return *(const uint16_t *)(p + 0xac); }
uint32_t mfr_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t mfr_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t mfr_const_w0_10000(void) { return (uint32_t)65536LL; }
uint32_t mfr_const_w0_1ff(void) { return (uint32_t)511LL; }
uint32_t mfr_const_w0_2(void) { return (uint32_t)2LL; }
uint32_t mfr_const_w0_200(void) { return (uint32_t)512LL; }
uint32_t mfr_const_w0_2000(void) { return (uint32_t)8192LL; }
uint32_t mfr_const_w0_3(void) { return (uint32_t)3LL; }
uint32_t mfr_const_w0_38(void) { return (uint32_t)56LL; }
uint32_t mfr_const_w0_4(void) { return (uint32_t)4LL; }
uint32_t mfr_const_w0_40(void) { return (uint32_t)64LL; }
uint32_t mfr_const_w0_4000(void) { return (uint32_t)16384LL; }
uint32_t mfr_const_w0_5(void) { return (uint32_t)5LL; }
uint32_t mfr_const_w0_6(void) { return (uint32_t)6LL; }
uint32_t mfr_const_w0_7(void) { return (uint32_t)7LL; }
uint32_t mfr_const_w0_7fe00000(void) { return (uint32_t)2145386496LL; }
uint32_t mfr_const_w0_8(void) { return (uint32_t)8LL; }
uint32_t mfr_const_w0_9(void) { return (uint32_t)9LL; }
uint32_t mfr_const_w0_a(void) { return (uint32_t)10LL; }
uint32_t mfr_const_w0_b(void) { return (uint32_t)11LL; }
uint32_t mfr_const_w0_eda(void) { return (uint32_t)3802LL; }
uint32_t mfr_const_w0_m1(void) { return (uint32_t)-1LL; }
uint32_t mfr_const_w0_m200000(void) { return (uint32_t)-2097152LL; }
uint32_t mfr_get_ldr_w0_0(const char *p) { return *(const uint32_t *)(p + 0x0); }
uint32_t mfr_get_ldr_w0_10(const char *p) { return *(const uint32_t *)(p + 0x10); }
uint32_t mfr_get_ldr_w0_118(const char *p) { return *(const uint32_t *)(p + 0x118); }
uint32_t mfr_get_ldr_w0_11c(const char *p) { return *(const uint32_t *)(p + 0x11c); }
uint32_t mfr_get_ldr_w0_130(const char *p) { return *(const uint32_t *)(p + 0x130); }
uint32_t mfr_get_ldr_w0_14(const char *p) { return *(const uint32_t *)(p + 0x14); }
uint32_t mfr_get_ldr_w0_168(const char *p) { return *(const uint32_t *)(p + 0x168); }
uint32_t mfr_get_ldr_w0_16c(const char *p) { return *(const uint32_t *)(p + 0x16c); }
uint32_t mfr_get_ldr_w0_178(const char *p) { return *(const uint32_t *)(p + 0x178); }
uint32_t mfr_get_ldr_w0_18(const char *p) { return *(const uint32_t *)(p + 0x18); }
uint32_t mfr_get_ldr_w0_1c(const char *p) { return *(const uint32_t *)(p + 0x1c); }
uint32_t mfr_get_ldr_w0_1f4(const char *p) { return *(const uint32_t *)(p + 0x1f4); }
uint32_t mfr_get_ldr_w0_20(const char *p) { return *(const uint32_t *)(p + 0x20); }
uint32_t mfr_get_ldr_w0_20c(const char *p) { return *(const uint32_t *)(p + 0x20c); }
uint32_t mfr_get_ldr_w0_24(const char *p) { return *(const uint32_t *)(p + 0x24); }
uint32_t mfr_get_ldr_w0_28(const char *p) { return *(const uint32_t *)(p + 0x28); }
uint32_t mfr_get_ldr_w0_298(const char *p) { return *(const uint32_t *)(p + 0x298); }
uint32_t mfr_get_ldr_w0_2c(const char *p) { return *(const uint32_t *)(p + 0x2c); }
uint32_t mfr_get_ldr_w0_30(const char *p) { return *(const uint32_t *)(p + 0x30); }
uint32_t mfr_get_ldr_w0_34(const char *p) { return *(const uint32_t *)(p + 0x34); }
uint32_t mfr_get_ldr_w0_38(const char *p) { return *(const uint32_t *)(p + 0x38); }
uint32_t mfr_get_ldr_w0_3c(const char *p) { return *(const uint32_t *)(p + 0x3c); }
uint32_t mfr_get_ldr_w0_40(const char *p) { return *(const uint32_t *)(p + 0x40); }
uint32_t mfr_get_ldr_w0_44(const char *p) { return *(const uint32_t *)(p + 0x44); }
uint32_t mfr_get_ldr_w0_48(const char *p) { return *(const uint32_t *)(p + 0x48); }
uint32_t mfr_get_ldr_w0_4c(const char *p) { return *(const uint32_t *)(p + 0x4c); }
uint32_t mfr_get_ldr_w0_58(const char *p) { return *(const uint32_t *)(p + 0x58); }
uint32_t mfr_get_ldr_w0_64(const char *p) { return *(const uint32_t *)(p + 0x64); }
uint32_t mfr_get_ldr_w0_68(const char *p) { return *(const uint32_t *)(p + 0x68); }
uint32_t mfr_get_ldr_w0_70(const char *p) { return *(const uint32_t *)(p + 0x70); }
uint32_t mfr_get_ldr_w0_8(const char *p) { return *(const uint32_t *)(p + 0x8); }
uint32_t mfr_get_ldr_w0_9c(const char *p) { return *(const uint32_t *)(p + 0x9c); }
uint32_t mfr_get_ldr_w0_a0(const char *p) { return *(const uint32_t *)(p + 0xa0); }
uint32_t mfr_get_ldr_w0_b8(const char *p) { return *(const uint32_t *)(p + 0xb8); }
uint32_t mfr_get_ldr_w0_bc(const char *p) { return *(const uint32_t *)(p + 0xbc); }
uint32_t mfr_get_ldr_w0_c(const char *p) { return *(const uint32_t *)(p + 0xc); }
uint32_t mfr_get_ldr_w0_c0(const char *p) { return *(const uint32_t *)(p + 0xc0); }
uint32_t mfr_get_ldr_w0_c4(const char *p) { return *(const uint32_t *)(p + 0xc4); }
uint32_t mfr_get_ldr_w0_c8(const char *p) { return *(const uint32_t *)(p + 0xc8); }
uint32_t mfr_get_ldr_w0_cc(const char *p) { return *(const uint32_t *)(p + 0xcc); }
uint32_t mfr_get_ldr_w0_d0(const char *p) { return *(const uint32_t *)(p + 0xd0); }
uint32_t mfr_get_ldr_w0_d8(const char *p) { return *(const uint32_t *)(p + 0xd8); }
uint64_t mfr_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t mfr_const_x0_m1(void) { return (uint64_t)-1LL; }
uint64_t mfr_get_ldr_x0_0(const char *p) { return *(const uint64_t *)(p + 0x0); }
uint64_t mfr_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t mfr_get_ldr_x0_100(const char *p) { return *(const uint64_t *)(p + 0x100); }
uint64_t mfr_get_ldr_x0_108(const char *p) { return *(const uint64_t *)(p + 0x108); }
uint64_t mfr_get_ldr_x0_110(const char *p) { return *(const uint64_t *)(p + 0x110); }
uint64_t mfr_get_ldr_x0_118(const char *p) { return *(const uint64_t *)(p + 0x118); }
uint64_t mfr_get_ldr_x0_120(const char *p) { return *(const uint64_t *)(p + 0x120); }
uint64_t mfr_get_ldr_x0_128(const char *p) { return *(const uint64_t *)(p + 0x128); }
uint64_t mfr_get_ldr_x0_130(const char *p) { return *(const uint64_t *)(p + 0x130); }
uint64_t mfr_get_ldr_x0_138(const char *p) { return *(const uint64_t *)(p + 0x138); }
uint64_t mfr_get_ldr_x0_140(const char *p) { return *(const uint64_t *)(p + 0x140); }
uint64_t mfr_get_ldr_x0_148(const char *p) { return *(const uint64_t *)(p + 0x148); }
uint64_t mfr_get_ldr_x0_150(const char *p) { return *(const uint64_t *)(p + 0x150); }
uint64_t mfr_get_ldr_x0_158(const char *p) { return *(const uint64_t *)(p + 0x158); }
uint64_t mfr_get_ldr_x0_160(const char *p) { return *(const uint64_t *)(p + 0x160); }
uint64_t mfr_get_ldr_x0_18(const char *p) { return *(const uint64_t *)(p + 0x18); }
uint64_t mfr_get_ldr_x0_180(const char *p) { return *(const uint64_t *)(p + 0x180); }
uint64_t mfr_get_ldr_x0_188(const char *p) { return *(const uint64_t *)(p + 0x188); }
uint64_t mfr_get_ldr_x0_190(const char *p) { return *(const uint64_t *)(p + 0x190); }
uint64_t mfr_get_ldr_x0_198(const char *p) { return *(const uint64_t *)(p + 0x198); }
uint64_t mfr_get_ldr_x0_1a0(const char *p) { return *(const uint64_t *)(p + 0x1a0); }
uint64_t mfr_get_ldr_x0_1a8(const char *p) { return *(const uint64_t *)(p + 0x1a8); }
uint64_t mfr_get_ldr_x0_1b0(const char *p) { return *(const uint64_t *)(p + 0x1b0); }
uint64_t mfr_get_ldr_x0_1b8(const char *p) { return *(const uint64_t *)(p + 0x1b8); }
uint64_t mfr_get_ldr_x0_1c0(const char *p) { return *(const uint64_t *)(p + 0x1c0); }
uint64_t mfr_get_ldr_x0_1c8(const char *p) { return *(const uint64_t *)(p + 0x1c8); }
uint64_t mfr_get_ldr_x0_1d0(const char *p) { return *(const uint64_t *)(p + 0x1d0); }
uint64_t mfr_get_ldr_x0_1d8(const char *p) { return *(const uint64_t *)(p + 0x1d8); }
uint64_t mfr_get_ldr_x0_1e0(const char *p) { return *(const uint64_t *)(p + 0x1e0); }
uint64_t mfr_get_ldr_x0_1e8(const char *p) { return *(const uint64_t *)(p + 0x1e8); }
uint64_t mfr_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t mfr_get_ldr_x0_200(const char *p) { return *(const uint64_t *)(p + 0x200); }
uint64_t mfr_get_ldr_x0_208(const char *p) { return *(const uint64_t *)(p + 0x208); }
uint64_t mfr_get_ldr_x0_210(const char *p) { return *(const uint64_t *)(p + 0x210); }
uint64_t mfr_get_ldr_x0_218(const char *p) { return *(const uint64_t *)(p + 0x218); }
uint64_t mfr_get_ldr_x0_220(const char *p) { return *(const uint64_t *)(p + 0x220); }
uint64_t mfr_get_ldr_x0_228(const char *p) { return *(const uint64_t *)(p + 0x228); }
uint64_t mfr_get_ldr_x0_240(const char *p) { return *(const uint64_t *)(p + 0x240); }
uint64_t mfr_get_ldr_x0_248(const char *p) { return *(const uint64_t *)(p + 0x248); }
uint64_t mfr_get_ldr_x0_250(const char *p) { return *(const uint64_t *)(p + 0x250); }
uint64_t mfr_get_ldr_x0_258(const char *p) { return *(const uint64_t *)(p + 0x258); }
uint64_t mfr_get_ldr_x0_260(const char *p) { return *(const uint64_t *)(p + 0x260); }
uint64_t mfr_get_ldr_x0_268(const char *p) { return *(const uint64_t *)(p + 0x268); }
uint64_t mfr_get_ldr_x0_278(const char *p) { return *(const uint64_t *)(p + 0x278); }
uint64_t mfr_get_ldr_x0_28(const char *p) { return *(const uint64_t *)(p + 0x28); }
uint64_t mfr_get_ldr_x0_280(const char *p) { return *(const uint64_t *)(p + 0x280); }
uint64_t mfr_get_ldr_x0_290(const char *p) { return *(const uint64_t *)(p + 0x290); }
uint64_t mfr_get_ldr_x0_2a0(const char *p) { return *(const uint64_t *)(p + 0x2a0); }
uint64_t mfr_get_ldr_x0_2a8(const char *p) { return *(const uint64_t *)(p + 0x2a8); }
uint64_t mfr_get_ldr_x0_2b0(const char *p) { return *(const uint64_t *)(p + 0x2b0); }
uint64_t mfr_get_ldr_x0_2b8(const char *p) { return *(const uint64_t *)(p + 0x2b8); }
uint64_t mfr_get_ldr_x0_2c0(const char *p) { return *(const uint64_t *)(p + 0x2c0); }
uint64_t mfr_get_ldr_x0_2d8(const char *p) { return *(const uint64_t *)(p + 0x2d8); }
uint64_t mfr_get_ldr_x0_2e0(const char *p) { return *(const uint64_t *)(p + 0x2e0); }
uint64_t mfr_get_ldr_x0_2e8(const char *p) { return *(const uint64_t *)(p + 0x2e8); }
uint64_t mfr_get_ldr_x0_2f0(const char *p) { return *(const uint64_t *)(p + 0x2f0); }
uint64_t mfr_get_ldr_x0_2f8(const char *p) { return *(const uint64_t *)(p + 0x2f8); }
uint64_t mfr_get_ldr_x0_30(const char *p) { return *(const uint64_t *)(p + 0x30); }
uint64_t mfr_get_ldr_x0_300(const char *p) { return *(const uint64_t *)(p + 0x300); }
uint64_t mfr_get_ldr_x0_308(const char *p) { return *(const uint64_t *)(p + 0x308); }
uint64_t mfr_get_ldr_x0_38(const char *p) { return *(const uint64_t *)(p + 0x38); }
uint64_t mfr_get_ldr_x0_40(const char *p) { return *(const uint64_t *)(p + 0x40); }
uint64_t mfr_get_ldr_x0_48(const char *p) { return *(const uint64_t *)(p + 0x48); }
uint64_t mfr_get_ldr_x0_50(const char *p) { return *(const uint64_t *)(p + 0x50); }
uint64_t mfr_get_ldr_x0_58(const char *p) { return *(const uint64_t *)(p + 0x58); }
uint64_t mfr_get_ldr_x0_60(const char *p) { return *(const uint64_t *)(p + 0x60); }
uint64_t mfr_get_ldr_x0_68(const char *p) { return *(const uint64_t *)(p + 0x68); }
uint64_t mfr_get_ldr_x0_70(const char *p) { return *(const uint64_t *)(p + 0x70); }
uint64_t mfr_get_ldr_x0_78(const char *p) { return *(const uint64_t *)(p + 0x78); }
uint64_t mfr_get_ldr_x0_8(const char *p) { return *(const uint64_t *)(p + 0x8); }
uint64_t mfr_get_ldr_x0_80(const char *p) { return *(const uint64_t *)(p + 0x80); }
uint64_t mfr_get_ldr_x0_88(const char *p) { return *(const uint64_t *)(p + 0x88); }
uint64_t mfr_get_ldr_x0_90(const char *p) { return *(const uint64_t *)(p + 0x90); }
uint64_t mfr_get_ldr_x0_98(const char *p) { return *(const uint64_t *)(p + 0x98); }
uint64_t mfr_get_ldr_x0_a0(const char *p) { return *(const uint64_t *)(p + 0xa0); }
uint64_t mfr_get_ldr_x0_a8(const char *p) { return *(const uint64_t *)(p + 0xa8); }
uint64_t mfr_get_ldr_x0_b0(const char *p) { return *(const uint64_t *)(p + 0xb0); }
uint64_t mfr_get_ldr_x0_b8(const char *p) { return *(const uint64_t *)(p + 0xb8); }
uint64_t mfr_get_ldr_x0_c0(const char *p) { return *(const uint64_t *)(p + 0xc0); }
uint64_t mfr_get_ldr_x0_c8(const char *p) { return *(const uint64_t *)(p + 0xc8); }
uint64_t mfr_get_ldr_x0_d0(const char *p) { return *(const uint64_t *)(p + 0xd0); }
uint64_t mfr_get_ldr_x0_d8(const char *p) { return *(const uint64_t *)(p + 0xd8); }
uint64_t mfr_get_ldr_x0_e0(const char *p) { return *(const uint64_t *)(p + 0xe0); }
uint64_t mfr_get_ldr_x0_e8(const char *p) { return *(const uint64_t *)(p + 0xe8); }
uint64_t mfr_get_ldr_x0_f0(const char *p) { return *(const uint64_t *)(p + 0xf0); }
uint64_t mfr_get_ldr_x0_f8(const char *p) { return *(const uint64_t *)(p + 0xf8); }
uint8_t mfr_get_ldrb_w0_10(const char *p) { return *(const uint8_t *)(p + 0x10); }
uint8_t mfr_get_ldrb_w0_108(const char *p) { return *(const uint8_t *)(p + 0x108); }
uint8_t mfr_get_ldrb_w0_11(const char *p) { return *(const uint8_t *)(p + 0x11); }
uint8_t mfr_get_ldrb_w0_110(const char *p) { return *(const uint8_t *)(p + 0x110); }
uint8_t mfr_get_ldrb_w0_12(const char *p) { return *(const uint8_t *)(p + 0x12); }
uint8_t mfr_get_ldrb_w0_13(const char *p) { return *(const uint8_t *)(p + 0x13); }
uint8_t mfr_get_ldrb_w0_14(const char *p) { return *(const uint8_t *)(p + 0x14); }
uint8_t mfr_get_ldrb_w0_15(const char *p) { return *(const uint8_t *)(p + 0x15); }
uint8_t mfr_get_ldrb_w0_16(const char *p) { return *(const uint8_t *)(p + 0x16); }
uint8_t mfr_get_ldrb_w0_17(const char *p) { return *(const uint8_t *)(p + 0x17); }
uint8_t mfr_get_ldrb_w0_17c(const char *p) { return *(const uint8_t *)(p + 0x17c); }
uint8_t mfr_get_ldrb_w0_17d(const char *p) { return *(const uint8_t *)(p + 0x17d); }
uint8_t mfr_get_ldrb_w0_18(const char *p) { return *(const uint8_t *)(p + 0x18); }
uint8_t mfr_get_ldrb_w0_19(const char *p) { return *(const uint8_t *)(p + 0x19); }
uint8_t mfr_get_ldrb_w0_1a(const char *p) { return *(const uint8_t *)(p + 0x1a); }
uint8_t mfr_get_ldrb_w0_1b(const char *p) { return *(const uint8_t *)(p + 0x1b); }
uint8_t mfr_get_ldrb_w0_1c(const char *p) { return *(const uint8_t *)(p + 0x1c); }
uint8_t mfr_get_ldrb_w0_1d(const char *p) { return *(const uint8_t *)(p + 0x1d); }
uint8_t mfr_get_ldrb_w0_1e(const char *p) { return *(const uint8_t *)(p + 0x1e); }
uint8_t mfr_get_ldrb_w0_1f(const char *p) { return *(const uint8_t *)(p + 0x1f); }
uint8_t mfr_get_ldrb_w0_20(const char *p) { return *(const uint8_t *)(p + 0x20); }
uint8_t mfr_get_ldrb_w0_201(const char *p) { return *(const uint8_t *)(p + 0x201); }
uint8_t mfr_get_ldrb_w0_208(const char *p) { return *(const uint8_t *)(p + 0x208); }
uint8_t mfr_get_ldrb_w0_21(const char *p) { return *(const uint8_t *)(p + 0x21); }
uint8_t mfr_get_ldrb_w0_22(const char *p) { return *(const uint8_t *)(p + 0x22); }
uint8_t mfr_get_ldrb_w0_23(const char *p) { return *(const uint8_t *)(p + 0x23); }
uint8_t mfr_get_ldrb_w0_24(const char *p) { return *(const uint8_t *)(p + 0x24); }
uint8_t mfr_get_ldrb_w0_25(const char *p) { return *(const uint8_t *)(p + 0x25); }
uint8_t mfr_get_ldrb_w0_26(const char *p) { return *(const uint8_t *)(p + 0x26); }
uint8_t mfr_get_ldrb_w0_27(const char *p) { return *(const uint8_t *)(p + 0x27); }
uint8_t mfr_get_ldrb_w0_270(const char *p) { return *(const uint8_t *)(p + 0x270); }
uint8_t mfr_get_ldrb_w0_271(const char *p) { return *(const uint8_t *)(p + 0x271); }
uint8_t mfr_get_ldrb_w0_278(const char *p) { return *(const uint8_t *)(p + 0x278); }
uint8_t mfr_get_ldrb_w0_279(const char *p) { return *(const uint8_t *)(p + 0x279); }
uint8_t mfr_get_ldrb_w0_28(const char *p) { return *(const uint8_t *)(p + 0x28); }
uint8_t mfr_get_ldrb_w0_288(const char *p) { return *(const uint8_t *)(p + 0x288); }
uint8_t mfr_get_ldrb_w0_289(const char *p) { return *(const uint8_t *)(p + 0x289); }
uint8_t mfr_get_ldrb_w0_29(const char *p) { return *(const uint8_t *)(p + 0x29); }
uint8_t mfr_get_ldrb_w0_2a(const char *p) { return *(const uint8_t *)(p + 0x2a); }
uint8_t mfr_get_ldrb_w0_2a0(const char *p) { return *(const uint8_t *)(p + 0x2a0); }
uint8_t mfr_get_ldrb_w0_2b(const char *p) { return *(const uint8_t *)(p + 0x2b); }
uint8_t mfr_get_ldrb_w0_2c(const char *p) { return *(const uint8_t *)(p + 0x2c); }
uint8_t mfr_get_ldrb_w0_2d(const char *p) { return *(const uint8_t *)(p + 0x2d); }
uint8_t mfr_get_ldrb_w0_2e(const char *p) { return *(const uint8_t *)(p + 0x2e); }
uint8_t mfr_get_ldrb_w0_2f(const char *p) { return *(const uint8_t *)(p + 0x2f); }
uint8_t mfr_get_ldrb_w0_30(const char *p) { return *(const uint8_t *)(p + 0x30); }
uint8_t mfr_get_ldrb_w0_31(const char *p) { return *(const uint8_t *)(p + 0x31); }
uint8_t mfr_get_ldrb_w0_32(const char *p) { return *(const uint8_t *)(p + 0x32); }
uint8_t mfr_get_ldrb_w0_33(const char *p) { return *(const uint8_t *)(p + 0x33); }
uint8_t mfr_get_ldrb_w0_34(const char *p) { return *(const uint8_t *)(p + 0x34); }
uint8_t mfr_get_ldrb_w0_35(const char *p) { return *(const uint8_t *)(p + 0x35); }
uint8_t mfr_get_ldrb_w0_36(const char *p) { return *(const uint8_t *)(p + 0x36); }
uint8_t mfr_get_ldrb_w0_37(const char *p) { return *(const uint8_t *)(p + 0x37); }
uint8_t mfr_get_ldrb_w0_38(const char *p) { return *(const uint8_t *)(p + 0x38); }
uint8_t mfr_get_ldrb_w0_39(const char *p) { return *(const uint8_t *)(p + 0x39); }
uint8_t mfr_get_ldrb_w0_3a(const char *p) { return *(const uint8_t *)(p + 0x3a); }
uint8_t mfr_get_ldrb_w0_3b(const char *p) { return *(const uint8_t *)(p + 0x3b); }
uint8_t mfr_get_ldrb_w0_3c(const char *p) { return *(const uint8_t *)(p + 0x3c); }
uint8_t mfr_get_ldrb_w0_3d(const char *p) { return *(const uint8_t *)(p + 0x3d); }
uint8_t mfr_get_ldrb_w0_3e(const char *p) { return *(const uint8_t *)(p + 0x3e); }
uint8_t mfr_get_ldrb_w0_3f(const char *p) { return *(const uint8_t *)(p + 0x3f); }
uint8_t mfr_get_ldrb_w0_4(const char *p) { return *(const uint8_t *)(p + 0x4); }
uint8_t mfr_get_ldrb_w0_40(const char *p) { return *(const uint8_t *)(p + 0x40); }
uint8_t mfr_get_ldrb_w0_41(const char *p) { return *(const uint8_t *)(p + 0x41); }
uint8_t mfr_get_ldrb_w0_42(const char *p) { return *(const uint8_t *)(p + 0x42); }
uint8_t mfr_get_ldrb_w0_43(const char *p) { return *(const uint8_t *)(p + 0x43); }
uint8_t mfr_get_ldrb_w0_44(const char *p) { return *(const uint8_t *)(p + 0x44); }
uint8_t mfr_get_ldrb_w0_440(const char *p) { return *(const uint8_t *)(p + 0x440); }
uint8_t mfr_get_ldrb_w0_45(const char *p) { return *(const uint8_t *)(p + 0x45); }
uint8_t mfr_get_ldrb_w0_46(const char *p) { return *(const uint8_t *)(p + 0x46); }
uint8_t mfr_get_ldrb_w0_47(const char *p) { return *(const uint8_t *)(p + 0x47); }
uint8_t mfr_get_ldrb_w0_48(const char *p) { return *(const uint8_t *)(p + 0x48); }
uint8_t mfr_get_ldrb_w0_49(const char *p) { return *(const uint8_t *)(p + 0x49); }
uint8_t mfr_get_ldrb_w0_4a(const char *p) { return *(const uint8_t *)(p + 0x4a); }
uint8_t mfr_get_ldrb_w0_4b(const char *p) { return *(const uint8_t *)(p + 0x4b); }
uint8_t mfr_get_ldrb_w0_4c(const char *p) { return *(const uint8_t *)(p + 0x4c); }
uint8_t mfr_get_ldrb_w0_4d(const char *p) { return *(const uint8_t *)(p + 0x4d); }
uint8_t mfr_get_ldrb_w0_4e(const char *p) { return *(const uint8_t *)(p + 0x4e); }
uint8_t mfr_get_ldrb_w0_4f(const char *p) { return *(const uint8_t *)(p + 0x4f); }
uint8_t mfr_get_ldrb_w0_5(const char *p) { return *(const uint8_t *)(p + 0x5); }
uint8_t mfr_get_ldrb_w0_50(const char *p) { return *(const uint8_t *)(p + 0x50); }
uint8_t mfr_get_ldrb_w0_51(const char *p) { return *(const uint8_t *)(p + 0x51); }
uint8_t mfr_get_ldrb_w0_52(const char *p) { return *(const uint8_t *)(p + 0x52); }
uint8_t mfr_get_ldrb_w0_53(const char *p) { return *(const uint8_t *)(p + 0x53); }
uint8_t mfr_get_ldrb_w0_54(const char *p) { return *(const uint8_t *)(p + 0x54); }
uint8_t mfr_get_ldrb_w0_55(const char *p) { return *(const uint8_t *)(p + 0x55); }
uint8_t mfr_get_ldrb_w0_56(const char *p) { return *(const uint8_t *)(p + 0x56); }
uint8_t mfr_get_ldrb_w0_57(const char *p) { return *(const uint8_t *)(p + 0x57); }
uint8_t mfr_get_ldrb_w0_58(const char *p) { return *(const uint8_t *)(p + 0x58); }
uint8_t mfr_get_ldrb_w0_59(const char *p) { return *(const uint8_t *)(p + 0x59); }
uint8_t mfr_get_ldrb_w0_5a(const char *p) { return *(const uint8_t *)(p + 0x5a); }
uint8_t mfr_get_ldrb_w0_5b(const char *p) { return *(const uint8_t *)(p + 0x5b); }
uint8_t mfr_get_ldrb_w0_5c(const char *p) { return *(const uint8_t *)(p + 0x5c); }
uint8_t mfr_get_ldrb_w0_5d(const char *p) { return *(const uint8_t *)(p + 0x5d); }
uint8_t mfr_get_ldrb_w0_5e(const char *p) { return *(const uint8_t *)(p + 0x5e); }
uint8_t mfr_get_ldrb_w0_5f(const char *p) { return *(const uint8_t *)(p + 0x5f); }
uint8_t mfr_get_ldrb_w0_6(const char *p) { return *(const uint8_t *)(p + 0x6); }
uint8_t mfr_get_ldrb_w0_60(const char *p) { return *(const uint8_t *)(p + 0x60); }
uint8_t mfr_get_ldrb_w0_61(const char *p) { return *(const uint8_t *)(p + 0x61); }
uint8_t mfr_get_ldrb_w0_62(const char *p) { return *(const uint8_t *)(p + 0x62); }
uint8_t mfr_get_ldrb_w0_63(const char *p) { return *(const uint8_t *)(p + 0x63); }
uint8_t mfr_get_ldrb_w0_64(const char *p) { return *(const uint8_t *)(p + 0x64); }
uint8_t mfr_get_ldrb_w0_65(const char *p) { return *(const uint8_t *)(p + 0x65); }
uint8_t mfr_get_ldrb_w0_66(const char *p) { return *(const uint8_t *)(p + 0x66); }
uint8_t mfr_get_ldrb_w0_67(const char *p) { return *(const uint8_t *)(p + 0x67); }
uint8_t mfr_get_ldrb_w0_68(const char *p) { return *(const uint8_t *)(p + 0x68); }
uint8_t mfr_get_ldrb_w0_69(const char *p) { return *(const uint8_t *)(p + 0x69); }
uint8_t mfr_get_ldrb_w0_6a(const char *p) { return *(const uint8_t *)(p + 0x6a); }
uint8_t mfr_get_ldrb_w0_6b(const char *p) { return *(const uint8_t *)(p + 0x6b); }
uint8_t mfr_get_ldrb_w0_6c(const char *p) { return *(const uint8_t *)(p + 0x6c); }
uint8_t mfr_get_ldrb_w0_6d(const char *p) { return *(const uint8_t *)(p + 0x6d); }
uint8_t mfr_get_ldrb_w0_6e(const char *p) { return *(const uint8_t *)(p + 0x6e); }
uint8_t mfr_get_ldrb_w0_6f(const char *p) { return *(const uint8_t *)(p + 0x6f); }
uint8_t mfr_get_ldrb_w0_7(const char *p) { return *(const uint8_t *)(p + 0x7); }
uint8_t mfr_get_ldrb_w0_70(const char *p) { return *(const uint8_t *)(p + 0x70); }
uint8_t mfr_get_ldrb_w0_71(const char *p) { return *(const uint8_t *)(p + 0x71); }
uint8_t mfr_get_ldrb_w0_72(const char *p) { return *(const uint8_t *)(p + 0x72); }
uint8_t mfr_get_ldrb_w0_73(const char *p) { return *(const uint8_t *)(p + 0x73); }
uint8_t mfr_get_ldrb_w0_74(const char *p) { return *(const uint8_t *)(p + 0x74); }
uint8_t mfr_get_ldrb_w0_75(const char *p) { return *(const uint8_t *)(p + 0x75); }
uint8_t mfr_get_ldrb_w0_76(const char *p) { return *(const uint8_t *)(p + 0x76); }
uint8_t mfr_get_ldrb_w0_77(const char *p) { return *(const uint8_t *)(p + 0x77); }
uint8_t mfr_get_ldrb_w0_78(const char *p) { return *(const uint8_t *)(p + 0x78); }
uint8_t mfr_get_ldrb_w0_79(const char *p) { return *(const uint8_t *)(p + 0x79); }
uint8_t mfr_get_ldrb_w0_7a(const char *p) { return *(const uint8_t *)(p + 0x7a); }
uint8_t mfr_get_ldrb_w0_7b(const char *p) { return *(const uint8_t *)(p + 0x7b); }
uint8_t mfr_get_ldrb_w0_7c(const char *p) { return *(const uint8_t *)(p + 0x7c); }
uint8_t mfr_get_ldrb_w0_7d(const char *p) { return *(const uint8_t *)(p + 0x7d); }
uint8_t mfr_get_ldrb_w0_7e(const char *p) { return *(const uint8_t *)(p + 0x7e); }
uint8_t mfr_get_ldrb_w0_7f(const char *p) { return *(const uint8_t *)(p + 0x7f); }
uint8_t mfr_get_ldrb_w0_8(const char *p) { return *(const uint8_t *)(p + 0x8); }
uint8_t mfr_get_ldrb_w0_80(const char *p) { return *(const uint8_t *)(p + 0x80); }
uint8_t mfr_get_ldrb_w0_81(const char *p) { return *(const uint8_t *)(p + 0x81); }
uint8_t mfr_get_ldrb_w0_82(const char *p) { return *(const uint8_t *)(p + 0x82); }
uint8_t mfr_get_ldrb_w0_83(const char *p) { return *(const uint8_t *)(p + 0x83); }
uint8_t mfr_get_ldrb_w0_84(const char *p) { return *(const uint8_t *)(p + 0x84); }
uint8_t mfr_get_ldrb_w0_85(const char *p) { return *(const uint8_t *)(p + 0x85); }
uint8_t mfr_get_ldrb_w0_86(const char *p) { return *(const uint8_t *)(p + 0x86); }
uint8_t mfr_get_ldrb_w0_87(const char *p) { return *(const uint8_t *)(p + 0x87); }
uint8_t mfr_get_ldrb_w0_88(const char *p) { return *(const uint8_t *)(p + 0x88); }
uint8_t mfr_get_ldrb_w0_89(const char *p) { return *(const uint8_t *)(p + 0x89); }
uint8_t mfr_get_ldrb_w0_8a(const char *p) { return *(const uint8_t *)(p + 0x8a); }
uint8_t mfr_get_ldrb_w0_8b(const char *p) { return *(const uint8_t *)(p + 0x8b); }
uint8_t mfr_get_ldrb_w0_8c(const char *p) { return *(const uint8_t *)(p + 0x8c); }
uint8_t mfr_get_ldrb_w0_8d(const char *p) { return *(const uint8_t *)(p + 0x8d); }
uint8_t mfr_get_ldrb_w0_8e(const char *p) { return *(const uint8_t *)(p + 0x8e); }
uint8_t mfr_get_ldrb_w0_8f(const char *p) { return *(const uint8_t *)(p + 0x8f); }
uint8_t mfr_get_ldrb_w0_9(const char *p) { return *(const uint8_t *)(p + 0x9); }
uint8_t mfr_get_ldrb_w0_90(const char *p) { return *(const uint8_t *)(p + 0x90); }
uint8_t mfr_get_ldrb_w0_91(const char *p) { return *(const uint8_t *)(p + 0x91); }
uint8_t mfr_get_ldrb_w0_92(const char *p) { return *(const uint8_t *)(p + 0x92); }
uint8_t mfr_get_ldrb_w0_93(const char *p) { return *(const uint8_t *)(p + 0x93); }
uint8_t mfr_get_ldrb_w0_94(const char *p) { return *(const uint8_t *)(p + 0x94); }
uint8_t mfr_get_ldrb_w0_95(const char *p) { return *(const uint8_t *)(p + 0x95); }
uint8_t mfr_get_ldrb_w0_96(const char *p) { return *(const uint8_t *)(p + 0x96); }
uint8_t mfr_get_ldrb_w0_97(const char *p) { return *(const uint8_t *)(p + 0x97); }
uint8_t mfr_get_ldrb_w0_98(const char *p) { return *(const uint8_t *)(p + 0x98); }
uint8_t mfr_get_ldrb_w0_99(const char *p) { return *(const uint8_t *)(p + 0x99); }
uint8_t mfr_get_ldrb_w0_9a(const char *p) { return *(const uint8_t *)(p + 0x9a); }
uint8_t mfr_get_ldrb_w0_9b(const char *p) { return *(const uint8_t *)(p + 0x9b); }
uint8_t mfr_get_ldrb_w0_9c(const char *p) { return *(const uint8_t *)(p + 0x9c); }
uint8_t mfr_get_ldrb_w0_9d(const char *p) { return *(const uint8_t *)(p + 0x9d); }
uint8_t mfr_get_ldrb_w0_9e(const char *p) { return *(const uint8_t *)(p + 0x9e); }
uint8_t mfr_get_ldrb_w0_9f(const char *p) { return *(const uint8_t *)(p + 0x9f); }
uint8_t mfr_get_ldrb_w0_a(const char *p) { return *(const uint8_t *)(p + 0xa); }
uint8_t mfr_get_ldrb_w0_a0(const char *p) { return *(const uint8_t *)(p + 0xa0); }
uint8_t mfr_get_ldrb_w0_a1(const char *p) { return *(const uint8_t *)(p + 0xa1); }
uint8_t mfr_get_ldrb_w0_a2(const char *p) { return *(const uint8_t *)(p + 0xa2); }
uint8_t mfr_get_ldrb_w0_a3(const char *p) { return *(const uint8_t *)(p + 0xa3); }
uint8_t mfr_get_ldrb_w0_a4(const char *p) { return *(const uint8_t *)(p + 0xa4); }
uint8_t mfr_get_ldrb_w0_a5(const char *p) { return *(const uint8_t *)(p + 0xa5); }
uint8_t mfr_get_ldrb_w0_a6(const char *p) { return *(const uint8_t *)(p + 0xa6); }
uint8_t mfr_get_ldrb_w0_a7(const char *p) { return *(const uint8_t *)(p + 0xa7); }
uint8_t mfr_get_ldrb_w0_a8(const char *p) { return *(const uint8_t *)(p + 0xa8); }
uint8_t mfr_get_ldrb_w0_a9(const char *p) { return *(const uint8_t *)(p + 0xa9); }
uint8_t mfr_get_ldrb_w0_aa(const char *p) { return *(const uint8_t *)(p + 0xaa); }
uint8_t mfr_get_ldrb_w0_ab(const char *p) { return *(const uint8_t *)(p + 0xab); }
uint8_t mfr_get_ldrb_w0_ac(const char *p) { return *(const uint8_t *)(p + 0xac); }
uint8_t mfr_get_ldrb_w0_ad(const char *p) { return *(const uint8_t *)(p + 0xad); }
uint8_t mfr_get_ldrb_w0_ae(const char *p) { return *(const uint8_t *)(p + 0xae); }
uint8_t mfr_get_ldrb_w0_af(const char *p) { return *(const uint8_t *)(p + 0xaf); }
uint8_t mfr_get_ldrb_w0_b(const char *p) { return *(const uint8_t *)(p + 0xb); }
uint8_t mfr_get_ldrb_w0_b0(const char *p) { return *(const uint8_t *)(p + 0xb0); }
uint8_t mfr_get_ldrb_w0_b1(const char *p) { return *(const uint8_t *)(p + 0xb1); }
uint8_t mfr_get_ldrb_w0_b2(const char *p) { return *(const uint8_t *)(p + 0xb2); }
uint8_t mfr_get_ldrb_w0_b3(const char *p) { return *(const uint8_t *)(p + 0xb3); }
uint8_t mfr_get_ldrb_w0_b4(const char *p) { return *(const uint8_t *)(p + 0xb4); }
uint8_t mfr_get_ldrb_w0_b5(const char *p) { return *(const uint8_t *)(p + 0xb5); }
uint8_t mfr_get_ldrb_w0_b6(const char *p) { return *(const uint8_t *)(p + 0xb6); }
uint8_t mfr_get_ldrb_w0_b7(const char *p) { return *(const uint8_t *)(p + 0xb7); }
uint8_t mfr_get_ldrb_w0_b8(const char *p) { return *(const uint8_t *)(p + 0xb8); }
uint8_t mfr_get_ldrb_w0_b9(const char *p) { return *(const uint8_t *)(p + 0xb9); }
uint8_t mfr_get_ldrb_w0_ba(const char *p) { return *(const uint8_t *)(p + 0xba); }
uint8_t mfr_get_ldrb_w0_bb(const char *p) { return *(const uint8_t *)(p + 0xbb); }
uint8_t mfr_get_ldrb_w0_bc(const char *p) { return *(const uint8_t *)(p + 0xbc); }
uint8_t mfr_get_ldrb_w0_bd(const char *p) { return *(const uint8_t *)(p + 0xbd); }
uint8_t mfr_get_ldrb_w0_be(const char *p) { return *(const uint8_t *)(p + 0xbe); }
uint8_t mfr_get_ldrb_w0_bf(const char *p) { return *(const uint8_t *)(p + 0xbf); }
uint8_t mfr_get_ldrb_w0_c(const char *p) { return *(const uint8_t *)(p + 0xc); }
uint8_t mfr_get_ldrb_w0_c0(const char *p) { return *(const uint8_t *)(p + 0xc0); }
uint8_t mfr_get_ldrb_w0_c1(const char *p) { return *(const uint8_t *)(p + 0xc1); }
uint8_t mfr_get_ldrb_w0_c2(const char *p) { return *(const uint8_t *)(p + 0xc2); }
uint8_t mfr_get_ldrb_w0_c3(const char *p) { return *(const uint8_t *)(p + 0xc3); }
uint8_t mfr_get_ldrb_w0_c4(const char *p) { return *(const uint8_t *)(p + 0xc4); }
uint8_t mfr_get_ldrb_w0_c5(const char *p) { return *(const uint8_t *)(p + 0xc5); }
uint8_t mfr_get_ldrb_w0_c6(const char *p) { return *(const uint8_t *)(p + 0xc6); }
uint8_t mfr_get_ldrb_w0_c7(const char *p) { return *(const uint8_t *)(p + 0xc7); }
uint8_t mfr_get_ldrb_w0_c8(const char *p) { return *(const uint8_t *)(p + 0xc8); }
uint8_t mfr_get_ldrb_w0_c9(const char *p) { return *(const uint8_t *)(p + 0xc9); }
uint8_t mfr_get_ldrb_w0_ca(const char *p) { return *(const uint8_t *)(p + 0xca); }
uint8_t mfr_get_ldrb_w0_cb(const char *p) { return *(const uint8_t *)(p + 0xcb); }
uint8_t mfr_get_ldrb_w0_cc(const char *p) { return *(const uint8_t *)(p + 0xcc); }
uint8_t mfr_get_ldrb_w0_cd(const char *p) { return *(const uint8_t *)(p + 0xcd); }
uint8_t mfr_get_ldrb_w0_ce(const char *p) { return *(const uint8_t *)(p + 0xce); }
uint8_t mfr_get_ldrb_w0_cf(const char *p) { return *(const uint8_t *)(p + 0xcf); }
uint8_t mfr_get_ldrb_w0_d(const char *p) { return *(const uint8_t *)(p + 0xd); }
uint8_t mfr_get_ldrb_w0_d0(const char *p) { return *(const uint8_t *)(p + 0xd0); }
uint8_t mfr_get_ldrb_w0_d1(const char *p) { return *(const uint8_t *)(p + 0xd1); }
uint8_t mfr_get_ldrb_w0_d2(const char *p) { return *(const uint8_t *)(p + 0xd2); }
uint8_t mfr_get_ldrb_w0_d3(const char *p) { return *(const uint8_t *)(p + 0xd3); }
uint8_t mfr_get_ldrb_w0_d4(const char *p) { return *(const uint8_t *)(p + 0xd4); }
uint8_t mfr_get_ldrb_w0_d5(const char *p) { return *(const uint8_t *)(p + 0xd5); }
uint8_t mfr_get_ldrb_w0_d6(const char *p) { return *(const uint8_t *)(p + 0xd6); }
uint8_t mfr_get_ldrb_w0_d7(const char *p) { return *(const uint8_t *)(p + 0xd7); }
uint8_t mfr_get_ldrb_w0_d8(const char *p) { return *(const uint8_t *)(p + 0xd8); }
uint8_t mfr_get_ldrb_w0_d9(const char *p) { return *(const uint8_t *)(p + 0xd9); }
uint8_t mfr_get_ldrb_w0_da(const char *p) { return *(const uint8_t *)(p + 0xda); }
uint8_t mfr_get_ldrb_w0_db(const char *p) { return *(const uint8_t *)(p + 0xdb); }
uint8_t mfr_get_ldrb_w0_dc(const char *p) { return *(const uint8_t *)(p + 0xdc); }
uint8_t mfr_get_ldrb_w0_dd(const char *p) { return *(const uint8_t *)(p + 0xdd); }
uint8_t mfr_get_ldrb_w0_de(const char *p) { return *(const uint8_t *)(p + 0xde); }
uint8_t mfr_get_ldrb_w0_df(const char *p) { return *(const uint8_t *)(p + 0xdf); }
uint8_t mfr_get_ldrb_w0_e(const char *p) { return *(const uint8_t *)(p + 0xe); }
uint8_t mfr_get_ldrb_w0_e0(const char *p) { return *(const uint8_t *)(p + 0xe0); }
uint8_t mfr_get_ldrb_w0_e1(const char *p) { return *(const uint8_t *)(p + 0xe1); }
uint8_t mfr_get_ldrb_w0_e2(const char *p) { return *(const uint8_t *)(p + 0xe2); }
uint8_t mfr_get_ldrb_w0_e3(const char *p) { return *(const uint8_t *)(p + 0xe3); }
uint8_t mfr_get_ldrb_w0_e4(const char *p) { return *(const uint8_t *)(p + 0xe4); }
uint8_t mfr_get_ldrb_w0_e5(const char *p) { return *(const uint8_t *)(p + 0xe5); }
uint8_t mfr_get_ldrb_w0_e6(const char *p) { return *(const uint8_t *)(p + 0xe6); }
uint8_t mfr_get_ldrb_w0_e7(const char *p) { return *(const uint8_t *)(p + 0xe7); }
uint8_t mfr_get_ldrb_w0_e8(const char *p) { return *(const uint8_t *)(p + 0xe8); }
uint8_t mfr_get_ldrb_w0_e9(const char *p) { return *(const uint8_t *)(p + 0xe9); }
uint8_t mfr_get_ldrb_w0_ea(const char *p) { return *(const uint8_t *)(p + 0xea); }
uint8_t mfr_get_ldrb_w0_eb(const char *p) { return *(const uint8_t *)(p + 0xeb); }
uint8_t mfr_get_ldrb_w0_ec(const char *p) { return *(const uint8_t *)(p + 0xec); }
uint8_t mfr_get_ldrb_w0_ed(const char *p) { return *(const uint8_t *)(p + 0xed); }
uint8_t mfr_get_ldrb_w0_ee(const char *p) { return *(const uint8_t *)(p + 0xee); }
uint8_t mfr_get_ldrb_w0_ef(const char *p) { return *(const uint8_t *)(p + 0xef); }
uint8_t mfr_get_ldrb_w0_f(const char *p) { return *(const uint8_t *)(p + 0xf); }
uint8_t mfr_get_ldrb_w0_f0(const char *p) { return *(const uint8_t *)(p + 0xf0); }
uint8_t mfr_get_ldrb_w0_f1(const char *p) { return *(const uint8_t *)(p + 0xf1); }
uint8_t mfr_get_ldrb_w0_f2(const char *p) { return *(const uint8_t *)(p + 0xf2); }
uint8_t mfr_get_ldrb_w0_f3(const char *p) { return *(const uint8_t *)(p + 0xf3); }
uint8_t mfr_get_ldrb_w0_f4(const char *p) { return *(const uint8_t *)(p + 0xf4); }
uint8_t mfr_get_ldrb_w0_f5(const char *p) { return *(const uint8_t *)(p + 0xf5); }
uint8_t mfr_get_ldrb_w0_f6(const char *p) { return *(const uint8_t *)(p + 0xf6); }
uint8_t mfr_get_ldrb_w0_f8(const char *p) { return *(const uint8_t *)(p + 0xf8); }
uint8_t mfr_get_ldrb_w0_f9(const char *p) { return *(const uint8_t *)(p + 0xf9); }
void mfr_set2_str_w2_10(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x10) = v; }
void mfr_set2_str_w2_118(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x118) = v; }
void mfr_set2_str_w2_11c(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x11c) = v; }
void mfr_set2_str_w2_130(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x130) = v; }
void mfr_set2_str_w2_14(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x14) = v; }
void mfr_set2_str_w2_18(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x18) = v; }
void mfr_set2_str_w2_20c(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x20c) = v; }
void mfr_set2_str_w2_28(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x28) = v; }
void mfr_set2_str_w2_298(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x298) = v; }
void mfr_set2_str_w2_2c(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x2c) = v; }
void mfr_set2_str_w2_38(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x38) = v; }
void mfr_set2_str_w2_3c(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x3c) = v; }
void mfr_set2_str_w2_40(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x40) = v; }
void mfr_set2_str_w2_44(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x44) = v; }
void mfr_set2_str_w2_4c(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x4c) = v; }
void mfr_set2_str_w2_64(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x64) = v; }
void mfr_set2_str_w2_68(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x68) = v; }
void mfr_set2_str_w2_70(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x70) = v; }
void mfr_set2_str_w2_8(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x8) = v; }
void mfr_set2_str_w2_9c(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x9c) = v; }
void mfr_set2_str_w2_a0(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0xa0) = v; }
void mfr_set2_str_w2_c(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0xc) = v; }
void mfr_set2_str_x2_10(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x10) = v; }
void mfr_set2_str_x2_100(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x100) = v; }
void mfr_set2_str_x2_108(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x108) = v; }
void mfr_set2_str_x2_110(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x110) = v; }
void mfr_set2_str_x2_118(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x118) = v; }
void mfr_set2_str_x2_120(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x120) = v; }
void mfr_set2_str_x2_138(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x138) = v; }
void mfr_set2_str_x2_140(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x140) = v; }
void mfr_set2_str_x2_148(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x148) = v; }
void mfr_set2_str_x2_18(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x18) = v; }
void mfr_set2_str_x2_188(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x188) = v; }
void mfr_set2_str_x2_190(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x190) = v; }
void mfr_set2_str_x2_198(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x198) = v; }
void mfr_set2_str_x2_1a0(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x1a0) = v; }
void mfr_set2_str_x2_1a8(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x1a8) = v; }
void mfr_set2_str_x2_1b0(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x1b0) = v; }
void mfr_set2_str_x2_1b8(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x1b8) = v; }
void mfr_set2_str_x2_1c0(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x1c0) = v; }
void mfr_set2_str_x2_20(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x20) = v; }
void mfr_set2_str_x2_218(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x218) = v; }
void mfr_set2_str_x2_260(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x260) = v; }
void mfr_set2_str_x2_268(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x268) = v; }
void mfr_set2_str_x2_278(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x278) = v; }
void mfr_set2_str_x2_28(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x28) = v; }
void mfr_set2_str_x2_280(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x280) = v; }
void mfr_set2_str_x2_2a0(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x2a0) = v; }
void mfr_set2_str_x2_2b8(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x2b8) = v; }
void mfr_set2_str_x2_2c0(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x2c0) = v; }
void mfr_set2_str_x2_2e0(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x2e0) = v; }
void mfr_set2_str_x2_2e8(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x2e8) = v; }
void mfr_set2_str_x2_2f0(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x2f0) = v; }
void mfr_set2_str_x2_2f8(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x2f8) = v; }
void mfr_set2_str_x2_30(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x30) = v; }
void mfr_set2_str_x2_300(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x300) = v; }
void mfr_set2_str_x2_308(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x308) = v; }
void mfr_set2_str_x2_38(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x38) = v; }
void mfr_set2_str_x2_40(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x40) = v; }
void mfr_set2_str_x2_48(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x48) = v; }
void mfr_set2_str_x2_50(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x50) = v; }
void mfr_set2_str_x2_58(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x58) = v; }
void mfr_set2_str_x2_60(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x60) = v; }
void mfr_set2_str_x2_68(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x68) = v; }
void mfr_set2_str_x2_70(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x70) = v; }
void mfr_set2_str_x2_78(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x78) = v; }
void mfr_set2_str_x2_8(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x8) = v; }
void mfr_set2_str_x2_80(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x80) = v; }
void mfr_set2_str_x2_88(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x88) = v; }
void mfr_set2_str_x2_90(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x90) = v; }
void mfr_set2_str_x2_98(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x98) = v; }
void mfr_set2_str_x2_a0(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0xa0) = v; }
void mfr_set2_str_x2_a8(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0xa8) = v; }
void mfr_set2_str_x2_b0(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0xb0) = v; }
void mfr_set2_str_x2_b8(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0xb8) = v; }
void mfr_set2_str_x2_c0(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0xc0) = v; }
void mfr_set2_str_x2_c8(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0xc8) = v; }
void mfr_set2_str_x2_d0(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0xd0) = v; }
void mfr_set2_str_x2_d8(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0xd8) = v; }
void mfr_set2_str_x2_e0(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0xe0) = v; }
void mfr_set2_str_x2_e8(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0xe8) = v; }
void mfr_set2_str_x2_f0(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0xf0) = v; }
void mfr_set2_strb_w2_10(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x10) = v; }
void mfr_set2_strb_w2_11(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x11) = v; }
void mfr_set2_strb_w2_110(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x110) = v; }
void mfr_set2_strb_w2_12(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x12) = v; }
void mfr_set2_strb_w2_129(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x129) = v; }
void mfr_set2_strb_w2_13(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x13) = v; }
void mfr_set2_strb_w2_18(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x18) = v; }
void mfr_set2_strb_w2_1c(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x1c) = v; }
void mfr_set2_strb_w2_1d(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x1d) = v; }
void mfr_set2_strb_w2_20(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x20) = v; }
void mfr_set2_strb_w2_201(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x201) = v; }
void mfr_set2_strb_w2_202(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x202) = v; }
void mfr_set2_strb_w2_208(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x208) = v; }
void mfr_set2_strb_w2_21(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x21) = v; }
void mfr_set2_strb_w2_270(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x270) = v; }
void mfr_set2_strb_w2_271(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x271) = v; }
void mfr_set2_strb_w2_28(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x28) = v; }
void mfr_set2_strb_w2_288(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x288) = v; }
void mfr_set2_strb_w2_289(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x289) = v; }
void mfr_set2_strb_w2_29(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x29) = v; }
void mfr_set2_strb_w2_2a(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x2a) = v; }
void mfr_set2_strb_w2_2a1(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x2a1) = v; }
void mfr_set2_strb_w2_30(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x30) = v; }
void mfr_set2_strb_w2_38(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x38) = v; }
void mfr_set2_strb_w2_40(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x40) = v; }
void mfr_set2_strb_w2_41(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x41) = v; }
void mfr_set2_strb_w2_42(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x42) = v; }
void mfr_set2_strb_w2_48(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x48) = v; }
void mfr_set2_strb_w2_50(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x50) = v; }
void mfr_set2_strb_w2_51(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x51) = v; }
void mfr_set2_strb_w2_52(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x52) = v; }
void mfr_set2_strb_w2_53(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x53) = v; }
void mfr_set2_strb_w2_54(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x54) = v; }
void mfr_set2_strb_w2_55(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x55) = v; }
void mfr_set2_strb_w2_56(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x56) = v; }
void mfr_set2_strb_w2_57(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x57) = v; }
void mfr_set2_strb_w2_58(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x58) = v; }
void mfr_set2_strb_w2_59(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x59) = v; }
void mfr_set2_strb_w2_5a(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x5a) = v; }
void mfr_set2_strb_w2_5b(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x5b) = v; }
void mfr_set2_strb_w2_5c(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x5c) = v; }
void mfr_set2_strb_w2_5d(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x5d) = v; }
void mfr_set2_strb_w2_5e(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x5e) = v; }
void mfr_set2_strb_w2_60(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x60) = v; }
void mfr_set2_strb_w2_61(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x61) = v; }
void mfr_set2_strb_w2_68(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x68) = v; }
void mfr_set2_strb_w2_74(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x74) = v; }
void mfr_set2_strb_w2_8(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x8) = v; }
void mfr_set2_strb_w2_80(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x80) = v; }
void mfr_set2_strb_w2_9(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x9) = v; }
void mfr_set2_strb_w2_90(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x90) = v; }
void mfr_set2_strb_w2_91(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x91) = v; }
void mfr_set2_strb_w2_98(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x98) = v; }
void mfr_set2_strb_w2_99(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x99) = v; }
void mfr_set2_strb_w2_9a(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x9a) = v; }
void mfr_set2_strb_w2_9b(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x9b) = v; }
void mfr_set2_strb_w2_a(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xa) = v; }
void mfr_set2_strb_w2_a0(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xa0) = v; }
void mfr_set2_strb_w2_b(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xb) = v; }
void mfr_set2_strb_w2_b0(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xb0) = v; }
void mfr_set2_strb_w2_c(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xc) = v; }
void mfr_set2_strb_w2_c0(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xc0) = v; }
void mfr_set2_strb_w2_c8(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xc8) = v; }
void mfr_set2_strb_w2_d(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xd) = v; }
void mfr_set2_strb_w2_d0(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xd0) = v; }
void mfr_set2_strb_w2_d1(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xd1) = v; }
void mfr_set2_strb_w2_e(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xe) = v; }
void mfr_set2_strb_w2_e8(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xe8) = v; }
void mfr_set2_strb_w2_f(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xf) = v; }
void mfr_set2_strb_w2_f8(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xf8) = v; }
void mfr_set2_strb_w2_f9(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0xf9) = v; }
void mfr_set_str_d0_60(char *p, double v) { *(double *)(p + 0x60) = v; }
void mfr_set_str_s0_10(char *p, float v) { *(float *)(p + 0x10) = v; }
void mfr_set_str_s0_14(char *p, float v) { *(float *)(p + 0x14) = v; }
void mfr_set_str_s0_18(char *p, float v) { *(float *)(p + 0x18) = v; }
void mfr_set_str_s0_1c(char *p, float v) { *(float *)(p + 0x1c) = v; }
void mfr_set_str_s0_20(char *p, float v) { *(float *)(p + 0x20) = v; }
void mfr_set_str_s0_24(char *p, float v) { *(float *)(p + 0x24) = v; }
void mfr_set_str_s0_40(char *p, float v) { *(float *)(p + 0x40) = v; }
void mfr_set_str_s0_50(char *p, float v) { *(float *)(p + 0x50) = v; }
void mfr_set_str_s0_60(char *p, float v) { *(float *)(p + 0x60) = v; }
void mfr_set_str_s0_64(char *p, float v) { *(float *)(p + 0x64) = v; }
void mfr_set_str_s0_68(char *p, float v) { *(float *)(p + 0x68) = v; }
void mfr_set_str_s0_6c(char *p, float v) { *(float *)(p + 0x6c) = v; }
void mfr_set_str_s0_70(char *p, float v) { *(float *)(p + 0x70) = v; }
void mfr_set_str_s0_74(char *p, float v) { *(float *)(p + 0x74) = v; }
void mfr_set_str_s0_78(char *p, float v) { *(float *)(p + 0x78) = v; }
void mfr_set_str_s0_7c(char *p, float v) { *(float *)(p + 0x7c) = v; }
void mfr_set_str_s0_c(char *p, float v) { *(float *)(p + 0xc) = v; }
void mfr_set_str_s0_f8(char *p, float v) { *(float *)(p + 0xf8) = v; }
void mfr_set_str_w1_168(char *p, uint32_t v) { *(uint32_t *)(p + 0x168) = v; }
void mfr_set_str_w1_16c(char *p, uint32_t v) { *(uint32_t *)(p + 0x16c) = v; }
void mfr_set_str_w1_178(char *p, uint32_t v) { *(uint32_t *)(p + 0x178) = v; }
void mfr_set_str_w1_b8(char *p, uint32_t v) { *(uint32_t *)(p + 0xb8) = v; }
void mfr_set_str_w1_bc(char *p, uint32_t v) { *(uint32_t *)(p + 0xbc) = v; }
void mfr_set_str_w1_c0(char *p, uint32_t v) { *(uint32_t *)(p + 0xc0) = v; }
void mfr_set_str_w1_c4(char *p, uint32_t v) { *(uint32_t *)(p + 0xc4) = v; }
void mfr_set_str_w1_c8(char *p, uint32_t v) { *(uint32_t *)(p + 0xc8) = v; }
void mfr_set_str_w1_cc(char *p, uint32_t v) { *(uint32_t *)(p + 0xcc) = v; }
void mfr_set_str_x1_130(char *p, uint64_t v) { *(uint64_t *)(p + 0x130) = v; }
void mfr_set_str_x1_18(char *p, uint64_t v) { *(uint64_t *)(p + 0x18) = v; }
void mfr_set_str_x1_a8(char *p, uint64_t v) { *(uint64_t *)(p + 0xa8) = v; }
void mfr_set_str_x1_d8(char *p, uint64_t v) { *(uint64_t *)(p + 0xd8) = v; }
void mfr_set_str_x1_f0(char *p, uint64_t v) { *(uint64_t *)(p + 0xf0) = v; }
void mfr_set_str_x1_f8(char *p, uint64_t v) { *(uint64_t *)(p + 0xf8) = v; }
void mfr_set_strb_w1_108(char *p, uint8_t v) { *(uint8_t *)(p + 0x108) = v; }
void mfr_set_strb_w1_17c(char *p, uint8_t v) { *(uint8_t *)(p + 0x17c) = v; }
void mfr_set_strb_w1_17d(char *p, uint8_t v) { *(uint8_t *)(p + 0x17d) = v; }
void mfr_set_strb_w1_4(char *p, uint8_t v) { *(uint8_t *)(p + 0x4) = v; }
void mfr_set_strb_w1_5(char *p, uint8_t v) { *(uint8_t *)(p + 0x5) = v; }
void mfr_set_strb_w1_6(char *p, uint8_t v) { *(uint8_t *)(p + 0x6) = v; }
void mfr_set_strb_w1_7(char *p, uint8_t v) { *(uint8_t *)(p + 0x7) = v; }
}
