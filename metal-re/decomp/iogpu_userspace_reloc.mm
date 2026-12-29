/* Instruction-matching Objective-C++ decompilation of IOGPU.macho
 * (ObjC pimpl/wrapper delegation tail calls, doesNotRecognizeSelector:,
 * formattedDescription:0, objc_setProperty_nonatomic* property setters,
 * C++ this-adjusting thunks, and constant global/selector getters).
 */

#define nil ((id)0)
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char iorl_global_sym[];
void iorl_tail_0(void *a);
void iorl_tail_dnrs(void *self, void *u, void *sel);
void iorl_tail_desc0(void *self, void *u, uint64_t indent);
void iorl_tail_setprop(void *self, void *sel, void *val, uint32_t off);
void iorl_tail_arg3_0(void *self, void *a1, void *a2, void *a3);
void iorl_tail_arg4_0(void *self, void *a1, void *a2, void *a3, void *a4);
void iorl_tail_arg2_1(void *self, void *a1, uint32_t v);

void *iorl_get_global_ptr(void) { return iorl_global_sym; }
void iorl_dnrs(void *self, void *sel) { void *u; iorl_tail_dnrs(self, u, sel); }
void iorl_desc0(void *self, void *sel) { (void)sel; void *u; iorl_tail_desc0(self, u, 0); }
void iorl_fwd_x3_0(void *self, void *a1, void *a2) { iorl_tail_arg3_0(self, a1, a2, nullptr); }
void iorl_fwd_x4_0(void *self, void *a1, void *a2, void *a3) { iorl_tail_arg4_0(self, a1, a2, a3, nullptr); }
void iorl_fwd_w2_1(void *self, void *a1) { iorl_tail_arg2_1(self, a1, 1U); }

void iorl_pimpl_8(const char *self) { iorl_tail_0(*(void *const *)(self + 0x8)); }
void iorl_pimpl_28(const char *self) { iorl_tail_0(*(void *const *)(self + 0x28)); }
void iorl_add_18(char *self) { iorl_tail_0(self + 0x18); }
}
