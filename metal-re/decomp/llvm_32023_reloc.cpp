/* Instruction-matching C++ decompilation of 26B131-arm64e-libLLVM-32023.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char l3rl_gsym[];
extern v16u8 l3rl_gv16;
extern uint64_t l3rl_gu64;
extern uint32_t l3rl_gu32;
extern void *l3rl_gptr_slot;

void l3rl_t0(void *a);
void l3rl_t2_x(void *a, void *b);
void l3rl_t2_w(void *a, uint32_t b);
void l3rl_t3_xxx(void *a, void *u, void *c);
void l3rl_t3_xxw(void *a, void *u, uint32_t c);
void l3rl_t3_xxu(void *a, void *u, uint64_t c);
void l3rl_t4_xxxx(void *a, void *b, void *c, void *d);
void l3rl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void l3rl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void l3rl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void l3rl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void l3rl_blk_assign(void *dst, void *src, uint32_t flags);
void l3rl_blk_dispose(void *src, uint32_t flags);

void *l3rl_gptr(void) { return l3rl_gsym; }
uint64_t l3rl_gx0(void) { return l3rl_gu64; }
uint32_t l3rl_gw0(void) { return l3rl_gu32; }
void l3rl_dnrs(void *s, void *sel) { void *u; l3rl_t3_xxx(s, u, sel); }
void l3rl_w2_0(void *s, void *sel) { (void)sel; void *u; l3rl_t3_xxw(s, u, 0); }
void l3rl_x1_0(void *s) { l3rl_t2_x(s, nullptr); }
void l3rl_w1_0(void *s) { l3rl_t2_w(s, 0); }
void l3rl_x3_0(void *s, void *a, void *b) { l3rl_t4_xxxx(s, a, b, nullptr); }
void l3rl_x4_0(void *s, void *a, void *b, void *c) { l3rl_t5_xxxxx(s, a, b, c, 0); }
void l3rl_w4_1(void *s, void *a, void *b, void *c) { l3rl_t5_xxxxw(s, a, b, c, 1); }
void l3rl_pt_0(const char *s) { l3rl_t0(*(void *const *)(s + 0x0)); }
void l3rl_pt_8(const char *s) { l3rl_t0(*(void *const *)(s + 0x8)); }
void l3rl_pt_20(const char *s) { l3rl_t0(*(void *const *)(s + 0x20)); }
void l3rl_pt_28(const char *s) { l3rl_t0(*(void *const *)(s + 0x28)); }
void l3rl_pt_38(const char *s) { l3rl_t0(*(void *const *)(s + 0x38)); }
void l3rl_pt_40(const char *s) { l3rl_t0(*(void *const *)(s + 0x40)); }
void l3rl_pt_f8(const char *s) { l3rl_t0(*(void *const *)(s + 0xf8)); }
void l3rl_pt_110(const char *s) { l3rl_t0(*(void *const *)(s + 0x110)); }
void l3rl_sub_8(char *s) { l3rl_t0(s - 0x8); }
void l3rl_add_8(char *s) { l3rl_t0(s + 0x8); }
void l3rl_add_10(char *s) { l3rl_t0(s + 0x10); }
void l3rl_add_18(char *s) { l3rl_t0(s + 0x18); }
void l3rl_add_20(char *s) { l3rl_t0(s + 0x20); }
void l3rl_add_28(char *s) { l3rl_t0(s + 0x28); }
void l3rl_add_30(char *s) { l3rl_t0(s + 0x30); }
void l3rl_add_40(char *s) { l3rl_t0(s + 0x40); }
void l3rl_add_50(char *s) { l3rl_t0(s + 0x50); }
void l3rl_add_60(char *s) { l3rl_t0(s + 0x60); }
void l3rl_add_70(char *s) { l3rl_t0(s + 0x70); }
void l3rl_add_80(char *s) { l3rl_t0(s + 0x80); }
void l3rl_add_90(char *s) { l3rl_t0(s + 0x90); }
void l3rl_add_a0(char *s) { l3rl_t0(s + 0xa0); }
void l3rl_add_f8(char *s) { l3rl_t0(s + 0xf8); }
void l3rl_add_110(char *s) { l3rl_t0(s + 0x110); }
void l3rl_add_1f0(char *s) { l3rl_t0(s + 0x1f0); }
void l3rl_add_230(char *s) { l3rl_t0(s + 0x230); }
void l3rl_add_2b0(char *s) { l3rl_t0(s + 0x2b0); }
void l3rl_sp_0(void *s, void *sel, void *v) { l3rl_t4_xxxw(s, sel, v, 0x0U); }
void l3rl_sp_1(void *s, void *sel, void *v) { l3rl_t4_xxxw(s, sel, v, 0x1U); }
void l3rl_sp_3(void *s, void *sel, void *v) { l3rl_t4_xxxw(s, sel, v, 0x3U); }
}
