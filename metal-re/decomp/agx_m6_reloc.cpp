/* Instruction-matching C++ decompilation of 26B131-arm64e-AGXMetalG18G.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char m6rl_gsym[];
extern v16u8 m6rl_gv16;
extern uint64_t m6rl_gu64;
extern uint32_t m6rl_gu32;
extern void *m6rl_gptr_slot;

void m6rl_t0(void *a);
void m6rl_t2_x(void *a, void *b);
void m6rl_t2_w(void *a, uint32_t b);
void m6rl_t3_xxx(void *a, void *u, void *c);
void m6rl_t3_xxw(void *a, void *u, uint32_t c);
void m6rl_t3_xxu(void *a, void *u, uint64_t c);
void m6rl_t4_xxxx(void *a, void *b, void *c, void *d);
void m6rl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void m6rl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void m6rl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void m6rl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void m6rl_blk_assign(void *dst, void *src, uint32_t flags);
void m6rl_blk_dispose(void *src, uint32_t flags);

void *m6rl_gptr(void) { return m6rl_gsym; }
void m6rl_gcall(void) { m6rl_t0(m6rl_gptr_slot); }
void m6rl_dnrs(void *s, void *sel) { void *u; m6rl_t3_xxx(s, u, sel); }
void m6rl_desc0(void *s, void *sel) { (void)sel; void *u; m6rl_t3_xxu(s, u, 0); }
void m6rl_x3_0(void *s, void *a, void *b) { m6rl_t4_xxxx(s, a, b, nullptr); }
void m6rl_x4_0(void *s, void *a, void *b, void *c) { m6rl_t5_xxxxx(s, a, b, c, 0); }
void m6rl_w4_1(void *s, void *a, void *b, void *c) { m6rl_t5_xxxxw(s, a, b, c, 1); }
void m6rl_pt_8(const char *s) { m6rl_t0(*(void *const *)(s + 0x8)); }
void m6rl_pt_20(const char *s) { m6rl_t0(*(void *const *)(s + 0x20)); }
void m6rl_pt_28(const char *s) { m6rl_t0(*(void *const *)(s + 0x28)); }
void m6rl_pt_30(const char *s) { m6rl_t0(*(void *const *)(s + 0x30)); }
void m6rl_pt_38(const char *s) { m6rl_t0(*(void *const *)(s + 0x38)); }
void m6rl_pt_40(const char *s) { m6rl_t0(*(void *const *)(s + 0x40)); }
void m6rl_add_18(char *s) { m6rl_t0(s + 0x18); }
void m6rl_sp_50(void *s, void *sel, void *v) { m6rl_t4_xxxw(s, sel, v, 0x50U); }
void m6rl_arcs_18(char *s, void *sel, void *v) { (void)sel; m6rl_t2_x(s + 0x18, v); }
void m6rl_bdisp_20_3(const char *s) { m6rl_blk_dispose(*(void *const *)(s + 0x20), 0x3U); }
void m6rl_bdisp_20_7(const char *s) { m6rl_blk_dispose(*(void *const *)(s + 0x20), 0x7U); }
void m6rl_bdisp_20_8(const char *s) { m6rl_blk_dispose(*(void *const *)(s + 0x20), 0x8U); }
void m6rl_bdisp_28_83(const char *s) { m6rl_blk_dispose(*(void *const *)(s + 0x28), 0x83U); }
void m6rl_bcopy_20_3(char *d, const char *s) { m6rl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x3U); }
void m6rl_bcopy_20_7(char *d, const char *s) { m6rl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x7U); }
void m6rl_bcopy_20_8(char *d, const char *s) { m6rl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x8U); }
void m6rl_bcopy_28_83(char *d, const char *s) { m6rl_blk_assign(d + 0x28, *(void *const *)(s + 0x28), 0x83U); }
}
