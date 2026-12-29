/* Instruction-matching C++ decompilation of 26B131-arm64e-MTLSimDriver.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char sdrl_gsym[];
extern v16u8 sdrl_gv16;
extern uint64_t sdrl_gu64;
extern uint32_t sdrl_gu32;
extern void *sdrl_gptr_slot;

void sdrl_t0(void *a);
void sdrl_t2_x(void *a, void *b);
void sdrl_t2_w(void *a, uint32_t b);
void sdrl_t3_xxx(void *a, void *u, void *c);
void sdrl_t3_xxw(void *a, void *u, uint32_t c);
void sdrl_t3_xxu(void *a, void *u, uint64_t c);
void sdrl_t4_xxxx(void *a, void *b, void *c, void *d);
void sdrl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void sdrl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void sdrl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void sdrl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void sdrl_blk_assign(void *dst, void *src, uint32_t flags);
void sdrl_blk_dispose(void *src, uint32_t flags);

void *sdrl_gptr(void) { return sdrl_gsym; }
void sdrl_gcall(void) { sdrl_t0(sdrl_gptr_slot); }
v16u8 sdrl_v16_zero(void) { return (v16u8){0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}; }
void sdrl_dnrs(void *s, void *sel) { void *u; sdrl_t3_xxx(s, u, sel); }
void sdrl_desc0(void *s, void *sel) { (void)sel; void *u; sdrl_t3_xxu(s, u, 0); }
void sdrl_w4_1(void *s, void *a, void *b, void *c) { sdrl_t5_xxxxw(s, a, b, c, 1); }
void sdrl_sp_1(void *s, void *sel, void *v) { sdrl_t4_xxxw(s, sel, v, 0x1U); }
void sdrl_sp_2(void *s, void *sel, void *v) { sdrl_t4_xxxw(s, sel, v, 0x2U); }
void sdrl_sp_3(void *s, void *sel, void *v) { sdrl_t4_xxxw(s, sel, v, 0x3U); }
void sdrl_sp_20(void *s, void *sel, void *v) { sdrl_t4_xxxw(s, sel, v, 0x20U); }
void sdrl_bdisp_20_3(const char *s) { sdrl_blk_dispose(*(void *const *)(s + 0x20), 0x3U); }
void sdrl_bdisp_20_8(const char *s) { sdrl_blk_dispose(*(void *const *)(s + 0x20), 0x8U); }
void sdrl_bdisp_28_83(const char *s) { sdrl_blk_dispose(*(void *const *)(s + 0x28), 0x83U); }
void sdrl_bcopy_20_3(char *d, const char *s) { sdrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x3U); }
void sdrl_bcopy_20_8(char *d, const char *s) { sdrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x8U); }
void sdrl_bcopy_28_83(char *d, const char *s) { sdrl_blk_assign(d + 0x28, *(void *const *)(s + 0x28), 0x83U); }
}
