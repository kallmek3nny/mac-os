/* Instruction-matching Objective-C++ decompilation across 26B131-arm64e
 * Metal.framework, MetalTools, MPSNDArray, GPUToolsTransport, GPUToolsReplay,
 * IOGPU.framework, MTLSimDriver, and the four Apple Silicon AGX drivers:
 * multi-ivar Objective-C dealloc (2-ivar 21-insn & 3-ivar 23-insn chains),
 * MTLAccelerationStructureDescriptor::{hash,copyWithZone:}, _MTL4CommitFeedback::logs,
 * _MTLDevice::newCounterHeapWithDescriptor:error:, MTLIndexTypeString,
 * MTLToolsComputeCommandEncoder::dispatchThreadgroups:threadsPerThreadgroup: (23-insn),
 * and MTLToolsDevice::newAccelerationStructureWithSize: (23-insn).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

struct MTLSize24 { uint64_t w, h, d; };

extern "C" {
struct objc_super { void *receiver; void *super_class; };
extern void *om_cls __attribute__((visibility("hidden")));
extern const char *om_sel __attribute__((visibility("hidden")));
extern void *om_def __attribute__((visibility("hidden")));
extern const char om_s0[] __attribute__((visibility("hidden")));
extern const char om_s1[] __attribute__((visibility("hidden")));
extern const char om_s2[] __attribute__((visibility("hidden")));

void *om_ms0(struct objc_super *sup, const char *sel);
void om_rel(void *p);
void *om_ret1(void *a);
void *om_ret2(void *a, void *b);
void *om_ret3(void *a, void *u, void *b);
void *om_ret4(void *a, void *u, void *b, void *c);
uint32_t om_hash_buf(const void *buf, uint32_t len);
void om_fn1(void *a);
void om_fn3(void *a, void *u, void *b);
void om_fn6(void *a, void *b, void *c, void *d, void *e, void *f);
void om_fn7(void *a, void *b, void *c, void *d, void *e, void *f, void *g);
void om_fn8(void *a, void *b, void *c, void *d, void *e, void *f, void *g, void *h);
void om_tdel(void *p, uint64_t tok);
void om_dispatch2x24(void *obj, void *u_sel, MTLSize24 a, MTLSize24 b);

/* Metal.framework: -[MTLAccelerationStructureDescriptor hash] (13 insns) */
uint64_t om_mtl_hash8(void *self, void *cmd) {
    (void)cmd;
    void *v = om_ret1(self);
    return (uint64_t)om_hash_buf(&v, 8U);
}

/* Metal.framework: -[MTLAccelerationStructureDescriptor copyWithZone:] (14 insns) */
void *om_mtl_copy_ivar8(const char *self, void *cmd) {
    (void)cmd;
    void *u;
    void *c = om_ret1(om_ret1((void *)self));
    om_fn3(c, u, *(void *const *)(self + 8));
    return c;
}

/* Metal.framework: -[_MTLDevice newCounterHeapWithDescriptor:error:] (8 insns) */
void *om_dev_unsupported_nil(void *self, void *cmd, void *a2, void *a3) {
    (void)a2;
    om_fn3(self, cmd, a3);
    return nullptr;
}

/* Metal.framework: -[_MTL4CommitFeedback logs] (6 insns) */
void *om_ivar40_or_def(const char *self, void *cmd) {
    (void)cmd;
    void *v = *(void *const *)(self + 0x40);
    return v ? v : om_def;
}

/* Metal.framework: MTLIndexTypeString (11 insns) */
const char *om_enum3_str(uint64_t v) {
    return v == 0ULL ? om_s0 : (v == 1ULL ? om_s1 : om_s2);
}

/* Metal.framework: typed-malloc D0Ev 0x000a1c40bd48d6d6 (5 insns) */
void om_tdel_a1c40(void *p) { om_tdel(p, 0x000a1c40bd48d6d6ULL); }

/* Metal.framework / MetalTools short arg-insert forwarders */
void om_ins0_arg5(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) { om_fn7(a0, a1, a2, a3, a4, nullptr, a5); }
void om_ins0_arg6(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6) { om_fn8(a0, a1, a2, a3, a4, a5, nullptr, a6); }
void om_set0_arg5(void *a0, void *a1, void *a2, void *a3, void *a4) { om_fn6(a0, a1, a2, a3, a4, nullptr); }
void om_set1_arg5(void *a0, void *a1, void *a2, void *a3, void *a4) { om_fn6(a0, a1, a2, a3, a4, (void *)1); }
void om_set00_arg45(void *a0, void *a1, void *a2, void *a3) { om_fn6(a0, a1, a2, a3, nullptr, nullptr); }
void om_ins2_arg3(void *a0, void *a1, void *a2, void *a3) { om_fn6(a0, a1, a2, (void *)2, a3, nullptr); }
void om_ins2_arg3_5(void *a0, void *a1, void *a2, void *a3) {
    void (*fn)(void *, void *, void *, uint32_t, void *) = (void (*)(void *, void *, void *, uint32_t, void *))om_fn6;
    fn(a0, a1, a2, 2U, a3);
}
void om_drop_arg0_1(void *a0, void *a1) { (void)a0; om_fn1(a1); }

/* MetalTools: -[MTLToolsComputeCommandEncoder dispatchThreadgroups:threadsPerThreadgroup:] (23 insns!) */
void om_dispatch_2x_size24(void *self, void *cmd, MTLSize24 g, MTLSize24 t) {
    (void)cmd;
    void *u;
    om_dispatch2x24(om_ret1(self), u, g, t);
}

/* MetalTools: -[MTLToolsDevice newAccelerationStructureWithSize:] (23 insns!) */
void *om_tools_wrap_factory(void *self, void *cmd, void *arg) {
    (void)cmd;
    void *u;
    void *inner = om_ret3(om_ret1(self), u, arg);
    void *obj = om_ret1(om_cls);
    void *wrapped = om_ret4(obj, u, inner, self);
    om_rel(inner);
    return wrapped;
}

void om_dealloc2_8_10(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x8));
    om_rel(*(void *const *)(self + 0x10));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc2_8_18(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x8));
    om_rel(*(void *const *)(self + 0x18));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc2_8_20(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x8));
    om_rel(*(void *const *)(self + 0x20));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc2_8_28(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x8));
    om_rel(*(void *const *)(self + 0x28));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc2_8_78(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x8));
    om_rel(*(void *const *)(self + 0x78));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc2_10_8(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x10));
    om_rel(*(void *const *)(self + 0x8));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc2_10_18(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x10));
    om_rel(*(void *const *)(self + 0x18));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc2_10_20(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x10));
    om_rel(*(void *const *)(self + 0x20));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc2_18_20(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x18));
    om_rel(*(void *const *)(self + 0x20));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc2_18_38(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x18));
    om_rel(*(void *const *)(self + 0x38));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc2_20_18(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x20));
    om_rel(*(void *const *)(self + 0x18));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc2_20_28(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x20));
    om_rel(*(void *const *)(self + 0x28));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc2_28_58(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x28));
    om_rel(*(void *const *)(self + 0x58));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc2_58_68(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x58));
    om_rel(*(void *const *)(self + 0x68));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc2_b8_d0(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0xb8));
    om_rel(*(void *const *)(self + 0xd0));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc3_8_10_18(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x8));
    om_rel(*(void *const *)(self + 0x10));
    om_rel(*(void *const *)(self + 0x18));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc3_8_40_48(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x8));
    om_rel(*(void *const *)(self + 0x40));
    om_rel(*(void *const *)(self + 0x48));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc3_8_b0_10(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x8));
    om_rel(*(void *const *)(self + 0xb0));
    om_rel(*(void *const *)(self + 0x10));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc3_10_8_18(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x10));
    om_rel(*(void *const *)(self + 0x8));
    om_rel(*(void *const *)(self + 0x18));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc3_20_8_50(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x20));
    om_rel(*(void *const *)(self + 0x8));
    om_rel(*(void *const *)(self + 0x50));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc3_20_38_40(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x20));
    om_rel(*(void *const *)(self + 0x38));
    om_rel(*(void *const *)(self + 0x40));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc3_28_8_10(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x28));
    om_rel(*(void *const *)(self + 0x8));
    om_rel(*(void *const *)(self + 0x10));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc3_30_10_18(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x30));
    om_rel(*(void *const *)(self + 0x10));
    om_rel(*(void *const *)(self + 0x18));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc3_40_48_78(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x40));
    om_rel(*(void *const *)(self + 0x48));
    om_rel(*(void *const *)(self + 0x78));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc3_40_58_80(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x40));
    om_rel(*(void *const *)(self + 0x58));
    om_rel(*(void *const *)(self + 0x80));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc3_40_60_78(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x40));
    om_rel(*(void *const *)(self + 0x60));
    om_rel(*(void *const *)(self + 0x78));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
void om_dealloc3_40_68_88(char *self, void *cmd) {
    (void)cmd;
    om_rel(*(void *const *)(self + 0x40));
    om_rel(*(void *const *)(self + 0x68));
    om_rel(*(void *const *)(self + 0x88));
    struct objc_super s = { self, om_cls };
    om_ms0(&s, om_sel);
}
}
