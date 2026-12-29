/* Instruction-matching Objective-C++ decompilation of 26B131-arm64e
 * Metal.framework (core Metal API 4..14-insn methods:
 * _MTLResourceViewPool/_MTL4RenderCommandEncoder doesNotRecognizeSelector:,
 * _MTLDevice hardware limit getters (maxTextureWidth2D, maxBufferLength, etc.),
 * MTLIOAccelRenderCommandEncoder objc_msgSendSuper2 initializers,
 * MTLGPUBVHBuilder, std::__tree destroy, and MTLXPCCompilerConnection).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

struct ObjcSuper { void *receiver; void *super_class; };

extern "C" {
extern char mfd_s0[] __attribute__((visibility("hidden")));
extern char mfd_s1[] __attribute__((visibility("hidden")));
extern void *mfd_super_cls;
void mfd_dnrs_call(void *self, void *u, void *sel);
void mfd_fn2(void *a, void *b);
void mfd_fn1(void *a);
const char *mfd_get_limits(void *self, void *sel);
void *mfd_super_call(ObjcSuper *sup, const char *sel);
[[noreturn]] void mfd_noreturn(void);

/* x151 + x20: doesNotRecognizeSelector: returning 0ULL / 0U (8 insns) */
uint64_t mfd_dnrs_ret0_u64(void *self, void *sel) { void *u; mfd_dnrs_call(self, u, sel); return 0ULL; }
uint32_t mfd_dnrs_ret0_u32(void *self, void *sel) { void *u; mfd_dnrs_call(self, u, sel); return 0U; }

/* x66: MTLGPUBVHBuilder 2-global tail call (5 insns) */
void mfd_tail_2globals(void) { mfd_fn2(mfd_s0, mfd_s1); }

/* x57: objc_msgSendSuper2 forwarding initializer (14 insns) */
void *mfd_super_msg0(void *self, void *sel) {
    (void)sel;
    ObjcSuper sup = { self, mfd_super_cls };
    return mfd_super_call(&sup, mfd_s0);
}

/* x33: std::__tree root+8 stack-ptr wrapper (11 insns) */
void mfd_tree_wrap8(char *self) {
    char *p = self + 8;
    mfd_fn1(&p);
}

/* x14: noreturn block invoke (4 insns) */
[[noreturn]] void mfd_noreturn_wrap(void) { mfd_noreturn(); }

uint32_t mfd_lim_w_0(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x0); }
uint32_t mfd_lim_w_4(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x4); }
uint32_t mfd_lim_w_8(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x8); }
uint32_t mfd_lim_w_c(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xc); }
uint32_t mfd_lim_w_10(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x10); }
uint32_t mfd_lim_w_14(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x14); }
uint32_t mfd_lim_w_18(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x18); }
uint32_t mfd_lim_w_1c(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x1c); }
uint32_t mfd_lim_w_20(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x20); }
uint32_t mfd_lim_w_24(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x24); }
uint32_t mfd_lim_w_28(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x28); }
uint32_t mfd_lim_w_2c(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x2c); }
uint32_t mfd_lim_w_30(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x30); }
uint32_t mfd_lim_w_34(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x34); }
uint32_t mfd_lim_w_38(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x38); }
uint32_t mfd_lim_w_3c(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x3c); }
uint32_t mfd_lim_w_40(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x40); }
uint32_t mfd_lim_w_44(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x44); }
uint32_t mfd_lim_w_48(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x48); }
uint32_t mfd_lim_w_4c(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x4c); }
uint32_t mfd_lim_w_50(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x50); }
uint32_t mfd_lim_w_54(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x54); }
uint32_t mfd_lim_w_58(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x58); }
uint32_t mfd_lim_w_5c(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x5c); }
uint32_t mfd_lim_w_60(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x60); }
uint32_t mfd_lim_w_64(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x64); }
uint32_t mfd_lim_w_70(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x70); }
uint32_t mfd_lim_w_78(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x78); }
uint32_t mfd_lim_w_7c(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x7c); }
uint32_t mfd_lim_w_80(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x80); }
uint32_t mfd_lim_w_84(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x84); }
uint32_t mfd_lim_w_88(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x88); }
uint32_t mfd_lim_w_8c(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x8c); }
uint32_t mfd_lim_w_90(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x90); }
uint32_t mfd_lim_w_94(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x94); }
uint32_t mfd_lim_w_98(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x98); }
uint32_t mfd_lim_w_9c(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0x9c); }
uint32_t mfd_lim_w_a0(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xa0); }
uint32_t mfd_lim_w_a4(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xa4); }
uint32_t mfd_lim_w_a8(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xa8); }
uint32_t mfd_lim_w_ac(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xac); }
uint32_t mfd_lim_w_b0(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xb0); }
uint32_t mfd_lim_w_b4(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xb4); }
uint32_t mfd_lim_w_b8(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xb8); }
uint32_t mfd_lim_w_bc(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xbc); }
uint32_t mfd_lim_w_c0(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xc0); }
uint32_t mfd_lim_w_c4(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xc4); }
uint32_t mfd_lim_w_c8(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xc8); }
uint32_t mfd_lim_w_cc(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xcc); }
uint32_t mfd_lim_w_d0(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xd0); }
uint32_t mfd_lim_w_d4(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xd4); }
uint32_t mfd_lim_w_d8(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xd8); }
uint32_t mfd_lim_w_dc(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xdc); }
uint32_t mfd_lim_w_e0(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xe0); }
uint32_t mfd_lim_w_e4(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xe4); }
uint32_t mfd_lim_w_e8(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xe8); }
uint32_t mfd_lim_w_ec(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xec); }
uint32_t mfd_lim_w_f0(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xf0); }
uint32_t mfd_lim_w_f4(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xf4); }
uint32_t mfd_lim_w_f8(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xf8); }
uint32_t mfd_lim_w_fc(void *self, void *sel) { return *(const uint32_t *)(mfd_get_limits(self, sel) + 0xfc); }
}
