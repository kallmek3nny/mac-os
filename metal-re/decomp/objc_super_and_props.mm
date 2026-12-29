/* Instruction-matching Objective-C++ decompilation shared across 26B131-arm64e
 * MetalTools, MPSNDArray, GPUToolsTransport, GPUToolsReplay, and the four
 * Apple Silicon GPU drivers (AGXMetalG18G M6, AGXMetalG19P A20 Pro,
 * AGXMetalG17P A19 Pro, AGXMetal13_3 M1): objc_msgSendSuper2 forwarding,
 * objc_getProperty accessors, MPSNDArray SIMD/kernel/ivar accessors,
 * MTLCountersDevice / MTLTelemetryDevice / MTLGPUDebugRenderCommandEncoder,
 * GTStashSessionDescriptor, GTContinuation, and AccelerationStructureViewer.
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int64_t = long long;
using v2u64 = uint64_t __attribute__((vector_size(16)));

extern "C" {
struct objc_super { void *receiver; void *super_class; };
extern void *osup_cls __attribute__((visibility("hidden")));
extern const char *osup_sel __attribute__((visibility("hidden")));
extern void *osup_cls2 __attribute__((visibility("hidden")));
extern char osup_key[] __attribute__((visibility("hidden")));
extern const v2u64 osup_vec0 __attribute__((visibility("hidden")));
extern const int osup_ivars[2] __attribute__((visibility("hidden")));

void *osup_ms0(struct objc_super *sup, const char *sel);
void *osup_ms1(struct objc_super *sup, const char *sel, void *a2);
void *osup_ms2(struct objc_super *sup, const char *sel, void *a2, void *a3);
void *osup_ms3(struct objc_super *sup, const char *sel, void *a2, void *a3, void *a4);
void *osup_ms4(struct objc_super *sup, const char *sel, void *a2, void *a3, void *a4, void *a5);
void *osup_ms5(struct objc_super *sup, const char *sel, void *a2, void *a3, void *a4, void *a5, void *a6);
void *objc_getProperty(void *self, void *cmd, long offset, signed char atomic);
void osup_fn1(void *a);
void osup_fn2(void *a, void *b);
void osup_fn3(void *a, void *b, void *c);
void osup_fn4(void *a, void *b, void *c, void *d);
void osup_fn5(void *a, void *b, void *c, void *d, void *e);
void *osup_fn6_u32(void *a, void *b, void *c, uint32_t d, void *e, void *f);

/* 14-insn objc_msgSendSuper2 (0..5 forwarded args — exact ABI match!) */
void *osup_super_0(void *self, void *cmd) {
    (void)cmd;
    struct objc_super s = { self, osup_cls };
    return osup_ms0(&s, osup_sel);
}
void *osup_super_1(void *self, void *cmd, void *a2) {
    (void)cmd;
    struct objc_super s = { self, osup_cls };
    return osup_ms1(&s, osup_sel, a2);
}
void *osup_super_2(void *self, void *cmd, void *a2, void *a3) {
    (void)cmd;
    struct objc_super s = { self, osup_cls };
    return osup_ms2(&s, osup_sel, a2, a3);
}
void *osup_super_3(void *self, void *cmd, void *a2, void *a3, void *a4) {
    (void)cmd;
    struct objc_super s = { self, osup_cls };
    return osup_ms3(&s, osup_sel, a2, a3, a4);
}
void *osup_super_4(void *self, void *cmd, void *a2, void *a3, void *a4, void *a5) {
    (void)cmd;
    struct objc_super s = { self, osup_cls };
    return osup_ms4(&s, osup_sel, a2, a3, a4, a5);
}
void *osup_super_5(void *self, void *cmd, void *a2, void *a3, void *a4, void *a5, void *a6) {
    (void)cmd;
    struct objc_super s = { self, osup_cls };
    return osup_ms5(&s, osup_sel, a2, a3, a4, a5, a6);
}

/* MetalTools: -[MTLCountersDevice newRenderPipelineStateWith*Descriptor:error:] (12 insns) */
void *osup_mtlc_new_rps(void *self, void *cmd, void *desc, void *err) {
    void *refl = nullptr;
    return osup_fn6_u32(self, cmd, desc, 0x20000U, &refl, err);
}
/* MetalTools: -[MTLTelemetryDevice newRenderPipelineState...] (2 insns) */
void osup_mtl_mask_20000(void *self, void *cmd, void *desc, uint64_t opts) {
    osup_fn4(self, cmd, desc, (void *)(opts & ~0x20000ULL));
}
/* MetalTools: -[MTLGPUDebugRenderCommandEncoder setVertexBufferOffset:atIndex:] (3 insns) */
void osup_mtl_insert_neg1(void *self, void *cmd, void *a2, void *a3) {
    osup_fn5(self, cmd, a2, (void *)(int64_t)-1, a3);
}

/* MPSNDArray: dimensionsNotToBeBroadcast (3 insns) */
v2u64 osup_load_q0(void *self, void *cmd) { (void)self; (void)cmd; return osup_vec0; }
/* MPSNDArray: +[MPSNDArray... supportsPrefixForDevice:] (5 insns) */
void osup_supports_prefix(void *self, void *cmd, const char *dev) {
    (void)self;
    osup_fn4(osup_cls, cmd, *(void *const *)(dev + 0xac0), nullptr);
}
/* MPSNDArray: stridesAtSourceIndex: (6 insns) */
struct QuadVec { v2u64 a, b, c, d; };
QuadVec osup_strides_q1_zero(void *self, void *cmd, uint64_t idx) {
    (void)self; (void)cmd; (void)idx;
    v2u64 z = { 0ULL, 0ULL };
    return { osup_vec0, z, z, z };
}
/* MPSNDArray: kernelSizes (9 insns ldpsw) */
struct Pair64 { uint64_t a, b; };
Pair64 osup_pair_ldpsw(const char *self, void *cmd) {
    (void)cmd;
    int o0 = osup_ivars[0];
    int o1 = osup_ivars[1];
    return { *(const uint64_t *)(self + o0), *(const uint64_t *)(self + o1) };
}
/* MPSNDArray / GPUToolsReplay pure RAW */
uint32_t osup_ret_0(void) { return 0U; }
uint32_t osup_ret_1(void) { return 1U; }
uint32_t osup_ldr_w0_4(const uint32_t *p) { return p[1]; }

/* GPUToolsTransport: -[GTStashSessionDescriptor encodeWithCoder:] (6 insns) */
void osup_encode_ivar8(const char *self, void *cmd, void *coder) {
    osup_fn4(coder, cmd, *(void *const *)(self + 8), osup_key);
}
/* GPUToolsReplay: DataSourceError::~DataSourceError (11 insns) */
void *osup_dtor_rel8(char *self) {
    osup_fn1(*(void *const *)(self + 8));
    return self;
}
/* GPUToolsReplay: -[GTContinuation init] (13 insns) */
void *osup_gt_init_fail(void *self, void *cmd) {
    osup_fn3(self, cmd, cmd);
    osup_fn1(self);
    return nullptr;
}

void *osup_getprop_8(void *s, void *c) { return objc_getProperty(s, c, 0x8, 1); }
void *osup_getprop_na_8(void *s, void *c) { return objc_getProperty(s, c, 0x8, 0); }
void *osup_getprop_10(void *s, void *c) { return objc_getProperty(s, c, 0x10, 1); }
void *osup_getprop_na_10(void *s, void *c) { return objc_getProperty(s, c, 0x10, 0); }
void *osup_getprop_18(void *s, void *c) { return objc_getProperty(s, c, 0x18, 1); }
void *osup_getprop_na_18(void *s, void *c) { return objc_getProperty(s, c, 0x18, 0); }
void *osup_getprop_20(void *s, void *c) { return objc_getProperty(s, c, 0x20, 1); }
void *osup_getprop_na_20(void *s, void *c) { return objc_getProperty(s, c, 0x20, 0); }
void *osup_getprop_28(void *s, void *c) { return objc_getProperty(s, c, 0x28, 1); }
void *osup_getprop_na_28(void *s, void *c) { return objc_getProperty(s, c, 0x28, 0); }
void *osup_getprop_30(void *s, void *c) { return objc_getProperty(s, c, 0x30, 1); }
void *osup_getprop_na_30(void *s, void *c) { return objc_getProperty(s, c, 0x30, 0); }
void *osup_getprop_38(void *s, void *c) { return objc_getProperty(s, c, 0x38, 1); }
void *osup_getprop_na_38(void *s, void *c) { return objc_getProperty(s, c, 0x38, 0); }
void *osup_getprop_40(void *s, void *c) { return objc_getProperty(s, c, 0x40, 1); }
void *osup_getprop_na_40(void *s, void *c) { return objc_getProperty(s, c, 0x40, 0); }
void *osup_getprop_48(void *s, void *c) { return objc_getProperty(s, c, 0x48, 1); }
void *osup_getprop_na_48(void *s, void *c) { return objc_getProperty(s, c, 0x48, 0); }
void *osup_getprop_50(void *s, void *c) { return objc_getProperty(s, c, 0x50, 1); }
void *osup_getprop_na_50(void *s, void *c) { return objc_getProperty(s, c, 0x50, 0); }
void *osup_getprop_58(void *s, void *c) { return objc_getProperty(s, c, 0x58, 1); }
void *osup_getprop_na_58(void *s, void *c) { return objc_getProperty(s, c, 0x58, 0); }
void *osup_getprop_60(void *s, void *c) { return objc_getProperty(s, c, 0x60, 1); }
void *osup_getprop_na_60(void *s, void *c) { return objc_getProperty(s, c, 0x60, 0); }
void *osup_getprop_68(void *s, void *c) { return objc_getProperty(s, c, 0x68, 1); }
void *osup_getprop_na_68(void *s, void *c) { return objc_getProperty(s, c, 0x68, 0); }
void *osup_getprop_70(void *s, void *c) { return objc_getProperty(s, c, 0x70, 1); }
void *osup_getprop_na_70(void *s, void *c) { return objc_getProperty(s, c, 0x70, 0); }
void *osup_getprop_78(void *s, void *c) { return objc_getProperty(s, c, 0x78, 1); }
void *osup_getprop_na_78(void *s, void *c) { return objc_getProperty(s, c, 0x78, 0); }
void *osup_getprop_80(void *s, void *c) { return objc_getProperty(s, c, 0x80, 1); }
void *osup_getprop_na_80(void *s, void *c) { return objc_getProperty(s, c, 0x80, 0); }
void *osup_getprop_88(void *s, void *c) { return objc_getProperty(s, c, 0x88, 1); }
void *osup_getprop_na_88(void *s, void *c) { return objc_getProperty(s, c, 0x88, 0); }
void *osup_getprop_90(void *s, void *c) { return objc_getProperty(s, c, 0x90, 1); }
void *osup_getprop_na_90(void *s, void *c) { return objc_getProperty(s, c, 0x90, 0); }
void *osup_getprop_98(void *s, void *c) { return objc_getProperty(s, c, 0x98, 1); }
void *osup_getprop_na_98(void *s, void *c) { return objc_getProperty(s, c, 0x98, 0); }
void *osup_getprop_a0(void *s, void *c) { return objc_getProperty(s, c, 0xa0, 1); }
void *osup_getprop_na_a0(void *s, void *c) { return objc_getProperty(s, c, 0xa0, 0); }
void *osup_getprop_a8(void *s, void *c) { return objc_getProperty(s, c, 0xa8, 1); }
void *osup_getprop_na_a8(void *s, void *c) { return objc_getProperty(s, c, 0xa8, 0); }
void *osup_getprop_b0(void *s, void *c) { return objc_getProperty(s, c, 0xb0, 1); }
void *osup_getprop_na_b0(void *s, void *c) { return objc_getProperty(s, c, 0xb0, 0); }
void *osup_getprop_b8(void *s, void *c) { return objc_getProperty(s, c, 0xb8, 1); }
void *osup_getprop_na_b8(void *s, void *c) { return objc_getProperty(s, c, 0xb8, 0); }
void *osup_getprop_c0(void *s, void *c) { return objc_getProperty(s, c, 0xc0, 1); }
void *osup_getprop_na_c0(void *s, void *c) { return objc_getProperty(s, c, 0xc0, 0); }
void *osup_getprop_c8(void *s, void *c) { return objc_getProperty(s, c, 0xc8, 1); }
void *osup_getprop_na_c8(void *s, void *c) { return objc_getProperty(s, c, 0xc8, 0); }
void *osup_getprop_d0(void *s, void *c) { return objc_getProperty(s, c, 0xd0, 1); }
void *osup_getprop_na_d0(void *s, void *c) { return objc_getProperty(s, c, 0xd0, 0); }
void *osup_getprop_d8(void *s, void *c) { return objc_getProperty(s, c, 0xd8, 1); }
void *osup_getprop_na_d8(void *s, void *c) { return objc_getProperty(s, c, 0xd8, 0); }
void *osup_getprop_e0(void *s, void *c) { return objc_getProperty(s, c, 0xe0, 1); }
void *osup_getprop_na_e0(void *s, void *c) { return objc_getProperty(s, c, 0xe0, 0); }
void *osup_getprop_e8(void *s, void *c) { return objc_getProperty(s, c, 0xe8, 1); }
void *osup_getprop_na_e8(void *s, void *c) { return objc_getProperty(s, c, 0xe8, 0); }
void *osup_getprop_f0(void *s, void *c) { return objc_getProperty(s, c, 0xf0, 1); }
void *osup_getprop_na_f0(void *s, void *c) { return objc_getProperty(s, c, 0xf0, 0); }
void *osup_getprop_f8(void *s, void *c) { return objc_getProperty(s, c, 0xf8, 1); }
void *osup_getprop_na_f8(void *s, void *c) { return objc_getProperty(s, c, 0xf8, 0); }
void *osup_getprop_100(void *s, void *c) { return objc_getProperty(s, c, 0x100, 1); }
void *osup_getprop_na_100(void *s, void *c) { return objc_getProperty(s, c, 0x100, 0); }
}
