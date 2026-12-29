/* Instruction-matching C++ decompilation of 26B131-arm64e-libLLVMContainer.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char lcrl_gsym[];
extern v16u8 lcrl_gv16;
extern uint64_t lcrl_gu64;
extern uint32_t lcrl_gu32;
extern void *lcrl_gptr_slot;

void lcrl_t0(void *a);
void lcrl_t2_x(void *a, void *b);
void lcrl_t2_w(void *a, uint32_t b);
void lcrl_t3_xxx(void *a, void *u, void *c);
void lcrl_t3_xxw(void *a, void *u, uint32_t c);
void lcrl_t3_xxu(void *a, void *u, uint64_t c);
void lcrl_t4_xxxx(void *a, void *b, void *c, void *d);
void lcrl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void lcrl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void lcrl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void lcrl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void lcrl_blk_assign(void *dst, void *src, uint32_t flags);
void lcrl_blk_dispose(void *src, uint32_t flags);

void *lcrl_gptr(void) { return lcrl_gsym; }
void lcrl_desc0(void *s, void *sel) { (void)sel; void *u; lcrl_t3_xxu(s, u, 0); }
void lcrl_w2_0(void *s, void *sel) { (void)sel; void *u; lcrl_t3_xxw(s, u, 0); }
void lcrl_w1_0(void *s) { lcrl_t2_w(s, 0); }
void lcrl_x4_0(void *s, void *a, void *b, void *c) { lcrl_t5_xxxxx(s, a, b, c, 0); }
void lcrl_w4_1(void *s, void *a, void *b, void *c) { lcrl_t5_xxxxw(s, a, b, c, 1); }
void lcrl_pt_0(const char *s) { lcrl_t0(*(void *const *)(s + 0x0)); }
void lcrl_pt_8(const char *s) { lcrl_t0(*(void *const *)(s + 0x8)); }
void lcrl_pt_10(const char *s) { lcrl_t0(*(void *const *)(s + 0x10)); }
void lcrl_pt_20(const char *s) { lcrl_t0(*(void *const *)(s + 0x20)); }
void lcrl_pt_28(const char *s) { lcrl_t0(*(void *const *)(s + 0x28)); }
void lcrl_pt_30(const char *s) { lcrl_t0(*(void *const *)(s + 0x30)); }
void lcrl_pt_50(const char *s) { lcrl_t0(*(void *const *)(s + 0x50)); }
void lcrl_pt_110(const char *s) { lcrl_t0(*(void *const *)(s + 0x110)); }
void lcrl_sub_20(char *s) { lcrl_t0(s - 0x20); }
void lcrl_sub_40(char *s) { lcrl_t0(s - 0x40); }
void lcrl_sub_b0(char *s) { lcrl_t0(s - 0xb0); }
void lcrl_sub_158(char *s) { lcrl_t0(s - 0x158); }
void lcrl_add_20(char *s) { lcrl_t0(s + 0x20); }
void lcrl_add_28(char *s) { lcrl_t0(s + 0x28); }
void lcrl_add_38(char *s) { lcrl_t0(s + 0x38); }
void lcrl_add_48(char *s) { lcrl_t0(s + 0x48); }
void lcrl_add_50(char *s) { lcrl_t0(s + 0x50); }
void lcrl_add_90(char *s) { lcrl_t0(s + 0x90); }
void lcrl_add_c0(char *s) { lcrl_t0(s + 0xc0); }
void lcrl_add_160(char *s) { lcrl_t0(s + 0x160); }
void lcrl_add_180(char *s) { lcrl_t0(s + 0x180); }
void lcrl_bdisp_8_0(const char *s) { lcrl_blk_dispose(*(void *const *)(s + 0x8), 0x0U); }
}
