/* Instruction-matching C++ decompilation of 26B131-arm64e-MetalKit.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char mkrl_gsym[];
extern v16u8 mkrl_gv16;
extern uint64_t mkrl_gu64;
extern uint32_t mkrl_gu32;
extern void *mkrl_gptr_slot;

void mkrl_t0(void *a);
void mkrl_t2_x(void *a, void *b);
void mkrl_t2_w(void *a, uint32_t b);
void mkrl_t3_xxx(void *a, void *u, void *c);
void mkrl_t3_xxw(void *a, void *u, uint32_t c);
void mkrl_t3_xxu(void *a, void *u, uint64_t c);
void mkrl_t4_xxxx(void *a, void *b, void *c, void *d);
void mkrl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void mkrl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void mkrl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void mkrl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void mkrl_blk_assign(void *dst, void *src, uint32_t flags);
void mkrl_blk_dispose(void *src, uint32_t flags);

uint64_t mkrl_gx0(void) { return mkrl_gu64; }
void mkrl_gcall(void) { mkrl_t0(mkrl_gptr_slot); }
void mkrl_desc0(void *s, void *sel) { (void)sel; void *u; mkrl_t3_xxu(s, u, 0); }
void mkrl_w2_0(void *s, void *sel) { (void)sel; void *u; mkrl_t3_xxw(s, u, 0); }
void mkrl_x1_0(void *s) { mkrl_t2_x(s, nullptr); }
void mkrl_pt_20(const char *s) { mkrl_t0(*(void *const *)(s + 0x20)); }
void mkrl_sp_28(void *s, void *sel, void *v) { mkrl_t4_xxxw(s, sel, v, 0x28U); }
void mkrl_sp_30(void *s, void *sel, void *v) { mkrl_t4_xxxw(s, sel, v, 0x30U); }
void mkrl_arcd_8(char *s) { mkrl_t2_x(s + 0x8, nullptr); }
void mkrl_bdisp_20_3(const char *s) { mkrl_blk_dispose(*(void *const *)(s + 0x20), 0x3U); }
void mkrl_bdisp_20_7(const char *s) { mkrl_blk_dispose(*(void *const *)(s + 0x20), 0x7U); }
void mkrl_bdisp_20_8(const char *s) { mkrl_blk_dispose(*(void *const *)(s + 0x20), 0x8U); }
void mkrl_bdisp_28_83(const char *s) { mkrl_blk_dispose(*(void *const *)(s + 0x28), 0x83U); }
void mkrl_bcopy_20_3(char *d, const char *s) { mkrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x3U); }
void mkrl_bcopy_20_7(char *d, const char *s) { mkrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x7U); }
void mkrl_bcopy_20_8(char *d, const char *s) { mkrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x8U); }
void mkrl_bcopy_28_83(char *d, const char *s) { mkrl_blk_assign(d + 0x28, *(void *const *)(s + 0x28), 0x83U); }
}
