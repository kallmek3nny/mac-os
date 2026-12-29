/* Instruction-matching Objective-C++ decompilation of 26B131-arm64e
 * Metal.framework (core Metal API forwarding thunks, doesNotRecognizeSelector:,
 * formattedDescription:0, objc_setProperty_nonatomic* property setters,
 * pimpl delegation tail calls, MTLLibraryBuilder default-arg tail calls,
 * and constant address getters).
 */

#define nil ((id)0)
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char mfrl_global_sym[];
void mfrl_tail_0(void *a);
void mfrl_tail_dnrs(void *self, void *u, void *sel);
void mfrl_tail_desc0(void *self, void *u, uint64_t indent);
void mfrl_tail_setprop(void *self, void *sel, void *val, uint32_t off);
void mfrl_tail_lib5(void *self, void *a1, void *a2, void *a3, void *a4);

void *mfrl_get_global_ptr(void) { return mfrl_global_sym; }
void mfrl_dnrs(void *self, void *sel) { void *u; mfrl_tail_dnrs(self, u, sel); }
void mfrl_desc0(void *self, void *sel) { (void)sel; void *u; mfrl_tail_desc0(self, u, 0); }
void mfrl_lib_default_arg3(void *self, void *a1, void *a2, void *a3) { mfrl_tail_lib5(self, a1, a2, nullptr, a3); }

void mfrl_pimpl_tail_0(const char *self) { mfrl_tail_0(*(void *const *)(self + 0x0)); }
void mfrl_pimpl_tail_8(const char *self) { mfrl_tail_0(*(void *const *)(self + 0x8)); }
void mfrl_pimpl_tail_20(const char *self) { mfrl_tail_0(*(void *const *)(self + 0x20)); }
void mfrl_pimpl_tail_220(const char *self) { mfrl_tail_0(*(void *const *)(self + 0x220)); }
void mfrl_pimpl_tail_2a8(const char *self) { mfrl_tail_0(*(void *const *)(self + 0x2a8)); }
void mfrl_setprop_2(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x2U); }
void mfrl_setprop_3(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x3U); }
void mfrl_setprop_8(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x8U); }
void mfrl_setprop_10(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x10U); }
void mfrl_setprop_18(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x18U); }
void mfrl_setprop_20(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x20U); }
void mfrl_setprop_28(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x28U); }
void mfrl_setprop_30(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x30U); }
void mfrl_setprop_38(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x38U); }
void mfrl_setprop_40(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x40U); }
void mfrl_setprop_48(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x48U); }
void mfrl_setprop_50(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x50U); }
void mfrl_setprop_58(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x58U); }
void mfrl_setprop_60(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x60U); }
void mfrl_setprop_68(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x68U); }
void mfrl_setprop_70(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x70U); }
void mfrl_setprop_78(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x78U); }
void mfrl_setprop_80(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x80U); }
void mfrl_setprop_88(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x88U); }
void mfrl_setprop_90(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0x90U); }
void mfrl_setprop_b0(void *self, void *sel, void *val) { mfrl_tail_setprop(self, sel, val, 0xb0U); }
void mfrl_add_tail_8(char *self) { mfrl_tail_0(self + 0x8); }
void mfrl_add_tail_10(char *self) { mfrl_tail_0(self + 0x10); }
void mfrl_add_tail_18(char *self) { mfrl_tail_0(self + 0x18); }
void mfrl_add_tail_20(char *self) { mfrl_tail_0(self + 0x20); }
void mfrl_add_tail_30(char *self) { mfrl_tail_0(self + 0x30); }
void mfrl_add_tail_40(char *self) { mfrl_tail_0(self + 0x40); }
void mfrl_add_tail_48(char *self) { mfrl_tail_0(self + 0x48); }
void mfrl_add_tail_50(char *self) { mfrl_tail_0(self + 0x50); }
void mfrl_add_tail_58(char *self) { mfrl_tail_0(self + 0x58); }
void mfrl_add_tail_60(char *self) { mfrl_tail_0(self + 0x60); }
void mfrl_add_tail_78(char *self) { mfrl_tail_0(self + 0x78); }
void mfrl_add_tail_a8(char *self) { mfrl_tail_0(self + 0xa8); }
void mfrl_add_tail_1a0(char *self) { mfrl_tail_0(self + 0x1a0); }
void mfrl_add_tail_1a4(char *self) { mfrl_tail_0(self + 0x1a4); }
}
