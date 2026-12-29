/* Instruction-matching Objective-C++ decompilation of 26B131-arm64e
 * Metal.framework, MetalTools, MPSNDArray, GPUToolsTransport, GPUToolsReplay,
 * and Apple Silicon AGX drivers: Objective-C dealloc (release ivar +
 * objc_msgSendSuper2), init + helper, initWith*: + ivar store,
 * std::__1::__shared_ptr_pointer::__get_deleter, MTLBVHGeometryDescriptor,
 * MTLMeshRenderPipelineDescriptor, _MTLDynamicLibrary, MTLIOMemoryInfo,
 * MTLRenderPipelineColorAttachmentDescriptorArrayInternal (pure raw),
 * MTLGPUDebugLibrary, and MTLGPUDebugDevice.
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
struct objc_super { void *receiver; void *super_class; };
extern void *ol_cls __attribute__((visibility("hidden")));
extern const char *ol_sel __attribute__((visibility("hidden")));
extern void *ol_fallback __attribute__((visibility("hidden")));
extern const char ol_ti[] __attribute__((visibility("hidden")));

void *ol_ms0(struct objc_super *sup, const char *sel);
void *ol_ms1(struct objc_super *sup, const char *sel, void *a2);
void ol_fn1(void *a);
void ol_fn2(void *a, void *b);
void ol_fn3(void *a, void *b, void *c);
void ol_fn4(void *a, void *b, void *c, void *d);
void ol_fn5(void *a, void *b, void *c, void *d, void *e);
void ol_fn6(void *a, void *b, void *c, void *d, void *e, void *f);
uint32_t ol_ti_eq(const void *a, const void *b);

/* 19-insn init + call */
void *ol_init_call(void *self, void *cmd) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    void *r = ol_ms0(&s, ol_sel);
    ol_fn1(r);
    return r;
}

/* 18-insn dealloc: call(self) + super dealloc */
void ol_dealloc_call_self(void *self, void *cmd) {
    (void)cmd;
    ol_fn1(self);
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}

/* 16-insn std::__1::__shared_ptr_pointer::__get_deleter */
void *ol_get_deleter_18(char *self, const void *ti) {
    char *res = self + 0x18;
    return ol_ti_eq(ti, ol_ti) == 0U ? nullptr : res;
}

/* Metal.framework helpers */
void ol_add_data_source(void *self, void *cmd, void *a2) { (void)self; (void)cmd; ol_fn1(a2); }
void ol_set_fallback(void *self, void *cmd, void *v) { ol_fn3(self, cmd, v ? v : ol_fallback); }
void ol_ins_zero_arg3(void *self, void *cmd, void *a2, void *a3) { ol_fn5(self, cmd, a2, nullptr, a3); }
void ol_ins_zero_arg4(void *self, void *cmd, void *a2, void *a3, void *a4) { ol_fn6(self, cmd, a2, a3, nullptr, a4); }
void *ol_arr_sub_8(const char *self, void *cmd, uint64_t idx) {
    (void)cmd;
    return *(void *const *)(self + 8 + idx * 8);
}

void ol_dealloc_rel_8(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x8));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_8(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x8) = val;
    return r;
}
void ol_store_strong_8(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x8, val); }
void ol_dealloc_rel_10(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x10));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_10(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x10) = val;
    return r;
}
void ol_store_strong_10(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x10, val); }
void ol_dealloc_rel_18(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x18));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_18(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x18) = val;
    return r;
}
void ol_store_strong_18(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x18, val); }
void ol_dealloc_rel_20(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x20));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_20(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x20) = val;
    return r;
}
void ol_store_strong_20(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x20, val); }
void ol_dealloc_rel_28(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x28));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_28(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x28) = val;
    return r;
}
void ol_store_strong_28(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x28, val); }
void ol_dealloc_rel_30(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x30));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_30(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x30) = val;
    return r;
}
void ol_store_strong_30(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x30, val); }
void ol_dealloc_rel_38(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x38));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_38(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x38) = val;
    return r;
}
void ol_store_strong_38(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x38, val); }
void ol_dealloc_rel_40(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x40));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_40(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x40) = val;
    return r;
}
void ol_store_strong_40(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x40, val); }
void ol_dealloc_rel_48(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x48));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_48(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x48) = val;
    return r;
}
void ol_store_strong_48(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x48, val); }
void ol_dealloc_rel_50(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x50));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_50(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x50) = val;
    return r;
}
void ol_store_strong_50(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x50, val); }
void ol_dealloc_rel_58(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x58));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_58(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x58) = val;
    return r;
}
void ol_store_strong_58(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x58, val); }
void ol_dealloc_rel_60(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x60));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_60(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x60) = val;
    return r;
}
void ol_store_strong_60(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x60, val); }
void ol_dealloc_rel_68(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x68));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_68(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x68) = val;
    return r;
}
void ol_store_strong_68(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x68, val); }
void ol_dealloc_rel_70(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x70));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_70(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x70) = val;
    return r;
}
void ol_store_strong_70(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x70, val); }
void ol_dealloc_rel_78(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x78));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_78(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x78) = val;
    return r;
}
void ol_store_strong_78(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x78, val); }
void ol_dealloc_rel_80(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x80));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_80(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x80) = val;
    return r;
}
void ol_store_strong_80(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x80, val); }
void ol_dealloc_rel_88(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x88));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_88(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x88) = val;
    return r;
}
void ol_store_strong_88(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x88, val); }
void ol_dealloc_rel_90(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x90));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_90(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x90) = val;
    return r;
}
void ol_store_strong_90(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x90, val); }
void ol_dealloc_rel_98(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x98));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_98(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x98) = val;
    return r;
}
void ol_store_strong_98(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x98, val); }
void ol_dealloc_rel_a0(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0xa0));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_a0(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0xa0) = val;
    return r;
}
void ol_store_strong_a0(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0xa0, val); }
void ol_dealloc_rel_a8(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0xa8));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_a8(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0xa8) = val;
    return r;
}
void ol_store_strong_a8(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0xa8, val); }
void ol_dealloc_rel_b0(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0xb0));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_b0(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0xb0) = val;
    return r;
}
void ol_store_strong_b0(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0xb0, val); }
void ol_dealloc_rel_b8(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0xb8));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_b8(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0xb8) = val;
    return r;
}
void ol_store_strong_b8(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0xb8, val); }
void ol_dealloc_rel_c0(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0xc0));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_c0(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0xc0) = val;
    return r;
}
void ol_store_strong_c0(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0xc0, val); }
void ol_dealloc_rel_c8(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0xc8));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_c8(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0xc8) = val;
    return r;
}
void ol_store_strong_c8(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0xc8, val); }
void ol_dealloc_rel_d0(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0xd0));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_d0(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0xd0) = val;
    return r;
}
void ol_store_strong_d0(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0xd0, val); }
void ol_dealloc_rel_d8(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0xd8));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_d8(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0xd8) = val;
    return r;
}
void ol_store_strong_d8(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0xd8, val); }
void ol_dealloc_rel_e0(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0xe0));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_e0(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0xe0) = val;
    return r;
}
void ol_store_strong_e0(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0xe0, val); }
void ol_dealloc_rel_e8(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0xe8));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_e8(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0xe8) = val;
    return r;
}
void ol_store_strong_e8(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0xe8, val); }
void ol_dealloc_rel_f0(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0xf0));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_f0(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0xf0) = val;
    return r;
}
void ol_store_strong_f0(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0xf0, val); }
void ol_dealloc_rel_f8(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0xf8));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_f8(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0xf8) = val;
    return r;
}
void ol_store_strong_f8(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0xf8, val); }
void ol_dealloc_rel_100(char *self, void *cmd) {
    (void)cmd;
    ol_fn1(*(void *const *)(self + 0x100));
    struct objc_super s = { self, ol_cls };
    ol_ms0(&s, ol_sel);
}
void *ol_init_store_100(void *self, void *cmd, void *val) {
    (void)cmd;
    struct objc_super s = { self, ol_cls };
    char *r = (char *)ol_ms0(&s, ol_sel);
    *(void **)(r + 0x100) = val;
    return r;
}
void ol_store_strong_100(char *self, void *cmd, void *val) { (void)cmd; ol_fn2(self + 0x100, val); }
}
