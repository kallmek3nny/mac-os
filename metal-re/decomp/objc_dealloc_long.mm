/* Instruction-matching Objective-C++ decompilation of multi-ivar Objective-C
 * dealloc methods (2..12 ivar releases + objc_msgSendSuper2) across 26B131-arm64e
 * Metal.framework, MetalTools, AGX drivers, MPSNDArray, and GPUTools.
 */

extern "C" {
struct objc_super { void *receiver; void *super_class; };
extern void *dl_cls __attribute__((visibility("hidden")));
extern const char *dl_sel __attribute__((visibility("hidden")));
void dl_rel(void *p);
void *dl_ms0(struct objc_super *sup, const char *sel);

void dl_multi_8_10_18_20(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x8));
    dl_rel(*(void *const *)(self + 0x10));
    dl_rel(*(void *const *)(self + 0x18));
    dl_rel(*(void *const *)(self + 0x20));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_8_10_18_20_28(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x8));
    dl_rel(*(void *const *)(self + 0x10));
    dl_rel(*(void *const *)(self + 0x18));
    dl_rel(*(void *const *)(self + 0x20));
    dl_rel(*(void *const *)(self + 0x28));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_8_50_10_18_30_40_38_48(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x8));
    dl_rel(*(void *const *)(self + 0x50));
    dl_rel(*(void *const *)(self + 0x10));
    dl_rel(*(void *const *)(self + 0x18));
    dl_rel(*(void *const *)(self + 0x30));
    dl_rel(*(void *const *)(self + 0x40));
    dl_rel(*(void *const *)(self + 0x38));
    dl_rel(*(void *const *)(self + 0x48));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_10_8_18_20_30_38_40_48_50(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x10));
    dl_rel(*(void *const *)(self + 0x8));
    dl_rel(*(void *const *)(self + 0x18));
    dl_rel(*(void *const *)(self + 0x20));
    dl_rel(*(void *const *)(self + 0x30));
    dl_rel(*(void *const *)(self + 0x38));
    dl_rel(*(void *const *)(self + 0x40));
    dl_rel(*(void *const *)(self + 0x48));
    dl_rel(*(void *const *)(self + 0x50));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_10_18_20_40(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x10));
    dl_rel(*(void *const *)(self + 0x18));
    dl_rel(*(void *const *)(self + 0x20));
    dl_rel(*(void *const *)(self + 0x40));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_10_20_8_28_18(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x10));
    dl_rel(*(void *const *)(self + 0x20));
    dl_rel(*(void *const *)(self + 0x8));
    dl_rel(*(void *const *)(self + 0x28));
    dl_rel(*(void *const *)(self + 0x18));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_10_20_30_40_50_60_70_80(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x10));
    dl_rel(*(void *const *)(self + 0x20));
    dl_rel(*(void *const *)(self + 0x30));
    dl_rel(*(void *const *)(self + 0x40));
    dl_rel(*(void *const *)(self + 0x50));
    dl_rel(*(void *const *)(self + 0x60));
    dl_rel(*(void *const *)(self + 0x70));
    dl_rel(*(void *const *)(self + 0x80));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_10_28_30_38_8(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x10));
    dl_rel(*(void *const *)(self + 0x28));
    dl_rel(*(void *const *)(self + 0x30));
    dl_rel(*(void *const *)(self + 0x38));
    dl_rel(*(void *const *)(self + 0x8));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_10_40_58_60(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x10));
    dl_rel(*(void *const *)(self + 0x40));
    dl_rel(*(void *const *)(self + 0x58));
    dl_rel(*(void *const *)(self + 0x60));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_18_20_28_30(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x18));
    dl_rel(*(void *const *)(self + 0x20));
    dl_rel(*(void *const *)(self + 0x28));
    dl_rel(*(void *const *)(self + 0x30));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_18_30_38_a8_b0_28_48_50_58_40_10_98_d0_f8(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x18));
    dl_rel(*(void *const *)(self + 0x30));
    dl_rel(*(void *const *)(self + 0x38));
    dl_rel(*(void *const *)(self + 0xa8));
    dl_rel(*(void *const *)(self + 0xb0));
    dl_rel(*(void *const *)(self + 0x28));
    dl_rel(*(void *const *)(self + 0x48));
    dl_rel(*(void *const *)(self + 0x50));
    dl_rel(*(void *const *)(self + 0x58));
    dl_rel(*(void *const *)(self + 0x40));
    dl_rel(*(void *const *)(self + 0x10));
    dl_rel(*(void *const *)(self + 0x98));
    dl_rel(*(void *const *)(self + 0xd0));
    dl_rel(*(void *const *)(self + 0xf8));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_20_38_50_78(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x20));
    dl_rel(*(void *const *)(self + 0x38));
    dl_rel(*(void *const *)(self + 0x50));
    dl_rel(*(void *const *)(self + 0x78));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_30_18_20_28_8_68_40_48_58_60_70_78_10(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x30));
    dl_rel(*(void *const *)(self + 0x18));
    dl_rel(*(void *const *)(self + 0x20));
    dl_rel(*(void *const *)(self + 0x28));
    dl_rel(*(void *const *)(self + 0x8));
    dl_rel(*(void *const *)(self + 0x68));
    dl_rel(*(void *const *)(self + 0x40));
    dl_rel(*(void *const *)(self + 0x48));
    dl_rel(*(void *const *)(self + 0x58));
    dl_rel(*(void *const *)(self + 0x60));
    dl_rel(*(void *const *)(self + 0x70));
    dl_rel(*(void *const *)(self + 0x78));
    dl_rel(*(void *const *)(self + 0x10));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_30_38_d8_e0(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x30));
    dl_rel(*(void *const *)(self + 0x38));
    dl_rel(*(void *const *)(self + 0xd8));
    dl_rel(*(void *const *)(self + 0xe0));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_48_8_10_20_28_38(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x48));
    dl_rel(*(void *const *)(self + 0x8));
    dl_rel(*(void *const *)(self + 0x10));
    dl_rel(*(void *const *)(self + 0x20));
    dl_rel(*(void *const *)(self + 0x28));
    dl_rel(*(void *const *)(self + 0x38));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
void dl_multi_50_38_48_100_70_88_90_98_a0_b8_c8_e0(char *self, void *cmd) {
    (void)cmd;
    dl_rel(*(void *const *)(self + 0x50));
    dl_rel(*(void *const *)(self + 0x38));
    dl_rel(*(void *const *)(self + 0x48));
    dl_rel(*(void *const *)(self + 0x100));
    dl_rel(*(void *const *)(self + 0x70));
    dl_rel(*(void *const *)(self + 0x88));
    dl_rel(*(void *const *)(self + 0x90));
    dl_rel(*(void *const *)(self + 0x98));
    dl_rel(*(void *const *)(self + 0xa0));
    dl_rel(*(void *const *)(self + 0xb8));
    dl_rel(*(void *const *)(self + 0xc8));
    dl_rel(*(void *const *)(self + 0xe0));
    struct objc_super s = { self, dl_cls };
    dl_ms0(&s, dl_sel);
}
}
