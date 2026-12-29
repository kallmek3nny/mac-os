/* Instruction-matching C++ decompilation of AGXMetal13_3.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char m1rl_gsym[];
extern v16u8 m1rl_gv16;
extern uint64_t m1rl_gu64;
extern uint32_t m1rl_gu32;
extern void *m1rl_gptr_slot;

void m1rl_t0(void *a);
void m1rl_t2_x(void *a, void *b);
void m1rl_t2_w(void *a, uint32_t b);
void m1rl_t3_xxx(void *a, void *u, void *c);
void m1rl_t3_xxw(void *a, void *u, uint32_t c);
void m1rl_t3_xxu(void *a, void *u, uint64_t c);
void m1rl_t4_xxxx(void *a, void *b, void *c, void *d);
void m1rl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void m1rl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void m1rl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void m1rl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void m1rl_blk_assign(void *dst, void *src, uint32_t flags);
void m1rl_blk_dispose(void *src, uint32_t flags);

void *m1rl_gptr(void) { return m1rl_gsym; }
void m1rl_gcall(void) { m1rl_t0(m1rl_gptr_slot); }
void m1rl_w4_1(void *s, void *a, void *b, void *c) { m1rl_t5_xxxxw(s, a, b, c, 1); }
void m1rl_pt_8(const char *s) { m1rl_t0(*(void *const *)(s + 0x8)); }
void m1rl_pt_20(const char *s) { m1rl_t0(*(void *const *)(s + 0x20)); }
void m1rl_pt_28(const char *s) { m1rl_t0(*(void *const *)(s + 0x28)); }
void m1rl_pt_30(const char *s) { m1rl_t0(*(void *const *)(s + 0x30)); }
void m1rl_pt_38(const char *s) { m1rl_t0(*(void *const *)(s + 0x38)); }
void m1rl_pt_40(const char *s) { m1rl_t0(*(void *const *)(s + 0x40)); }
void m1rl_add_18(char *s) { m1rl_t0(s + 0x18); }
void m1rl_add_20(char *s) { m1rl_t0(s + 0x20); }
void m1rl_sp_50(void *s, void *sel, void *v) { m1rl_t4_xxxw(s, sel, v, 0x50U); }
void m1rl_arcs_18(char *s, void *sel, void *v) { (void)sel; m1rl_t2_x(s + 0x18, v); }
void m1rl_bdisp_20_3(const char *s) { m1rl_blk_dispose(*(void *const *)(s + 0x20), 0x3U); }
void m1rl_bdisp_20_7(const char *s) { m1rl_blk_dispose(*(void *const *)(s + 0x20), 0x7U); }
void m1rl_bdisp_20_8(const char *s) { m1rl_blk_dispose(*(void *const *)(s + 0x20), 0x8U); }
void m1rl_bdisp_28_83(const char *s) { m1rl_blk_dispose(*(void *const *)(s + 0x28), 0x83U); }
void m1rl_bcopy_20_3(char *d, const char *s) { m1rl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x3U); }
void m1rl_bcopy_20_7(char *d, const char *s) { m1rl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x7U); }
void m1rl_bcopy_20_8(char *d, const char *s) { m1rl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x8U); }
void m1rl_bcopy_28_83(char *d, const char *s) { m1rl_blk_assign(d + 0x28, *(void *const *)(s + 0x28), 0x83U); }
}
