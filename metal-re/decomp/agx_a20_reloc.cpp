/* Instruction-matching C++ decompilation of 26B131-arm64e-AGXMetalG19P.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char a20rl_gsym[];
extern v16u8 a20rl_gv16;
extern uint64_t a20rl_gu64;
extern uint32_t a20rl_gu32;
extern void *a20rl_gptr_slot;

void a20rl_t0(void *a);
void a20rl_t2_x(void *a, void *b);
void a20rl_t2_w(void *a, uint32_t b);
void a20rl_t3_xxx(void *a, void *u, void *c);
void a20rl_t3_xxw(void *a, void *u, uint32_t c);
void a20rl_t3_xxu(void *a, void *u, uint64_t c);
void a20rl_t4_xxxx(void *a, void *b, void *c, void *d);
void a20rl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void a20rl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void a20rl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void a20rl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void a20rl_blk_assign(void *dst, void *src, uint32_t flags);
void a20rl_blk_dispose(void *src, uint32_t flags);

void *a20rl_gptr(void) { return a20rl_gsym; }
void a20rl_gcall(void) { a20rl_t0(a20rl_gptr_slot); }
void a20rl_dnrs(void *s, void *sel) { void *u; a20rl_t3_xxx(s, u, sel); }
void a20rl_desc0(void *s, void *sel) { (void)sel; void *u; a20rl_t3_xxu(s, u, 0); }
void a20rl_x3_0(void *s, void *a, void *b) { a20rl_t4_xxxx(s, a, b, nullptr); }
void a20rl_x4_0(void *s, void *a, void *b, void *c) { a20rl_t5_xxxxx(s, a, b, c, 0); }
void a20rl_w4_1(void *s, void *a, void *b, void *c) { a20rl_t5_xxxxw(s, a, b, c, 1); }
void a20rl_pt_8(const char *s) { a20rl_t0(*(void *const *)(s + 0x8)); }
void a20rl_pt_20(const char *s) { a20rl_t0(*(void *const *)(s + 0x20)); }
void a20rl_pt_28(const char *s) { a20rl_t0(*(void *const *)(s + 0x28)); }
void a20rl_pt_30(const char *s) { a20rl_t0(*(void *const *)(s + 0x30)); }
void a20rl_pt_38(const char *s) { a20rl_t0(*(void *const *)(s + 0x38)); }
void a20rl_pt_40(const char *s) { a20rl_t0(*(void *const *)(s + 0x40)); }
void a20rl_add_18(char *s) { a20rl_t0(s + 0x18); }
void a20rl_sp_50(void *s, void *sel, void *v) { a20rl_t4_xxxw(s, sel, v, 0x50U); }
void a20rl_arcs_18(char *s, void *sel, void *v) { (void)sel; a20rl_t2_x(s + 0x18, v); }
void a20rl_bdisp_20_3(const char *s) { a20rl_blk_dispose(*(void *const *)(s + 0x20), 0x3U); }
void a20rl_bdisp_20_7(const char *s) { a20rl_blk_dispose(*(void *const *)(s + 0x20), 0x7U); }
void a20rl_bdisp_20_8(const char *s) { a20rl_blk_dispose(*(void *const *)(s + 0x20), 0x8U); }
void a20rl_bdisp_28_83(const char *s) { a20rl_blk_dispose(*(void *const *)(s + 0x28), 0x83U); }
void a20rl_bcopy_20_3(char *d, const char *s) { a20rl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x3U); }
void a20rl_bcopy_20_7(char *d, const char *s) { a20rl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x7U); }
void a20rl_bcopy_20_8(char *d, const char *s) { a20rl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x8U); }
void a20rl_bcopy_28_83(char *d, const char *s) { a20rl_blk_assign(d + 0x28, *(void *const *)(s + 0x28), 0x83U); }
}
