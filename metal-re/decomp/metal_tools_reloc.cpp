/* Instruction-matching C++ decompilation of 26B131-arm64e-MetalTools.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char mtrl_gsym[];
extern v16u8 mtrl_gv16;
extern uint64_t mtrl_gu64;
extern uint32_t mtrl_gu32;
extern void *mtrl_gptr_slot;

void mtrl_t0(void *a);
void mtrl_t2_x(void *a, void *b);
void mtrl_t2_w(void *a, uint32_t b);
void mtrl_t3_xxx(void *a, void *u, void *c);
void mtrl_t3_xxw(void *a, void *u, uint32_t c);
void mtrl_t3_xxu(void *a, void *u, uint64_t c);
void mtrl_t4_xxxx(void *a, void *b, void *c, void *d);
void mtrl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void mtrl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void mtrl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void mtrl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void mtrl_blk_assign(void *dst, void *src, uint32_t flags);
void mtrl_blk_dispose(void *src, uint32_t flags);

void *mtrl_gptr(void) { return mtrl_gsym; }
void mtrl_gcall(void) { mtrl_t0(mtrl_gptr_slot); }
void mtrl_desc0(void *s, void *sel) { (void)sel; void *u; mtrl_t3_xxu(s, u, 0); }
void mtrl_x3_0(void *s, void *a, void *b) { mtrl_t4_xxxx(s, a, b, nullptr); }
void mtrl_x4_0(void *s, void *a, void *b, void *c) { mtrl_t5_xxxxx(s, a, b, c, 0); }
void mtrl_w4_1(void *s, void *a, void *b, void *c) { mtrl_t5_xxxxw(s, a, b, c, 1); }
void mtrl_x3_x1(void *s, void *sel, void *a) { void *u; mtrl_t4_xxxx(s, u, a, sel); }
void mtrl_m5_m4(void *s, void *a, void *b, void *c, void *d) { mtrl_t6_xxxxxx(s, a, b, c, ~0ULL, d); }
void mtrl_pt_8(const char *s) { mtrl_t0(*(void *const *)(s + 0x8)); }
void mtrl_pt_20(const char *s) { mtrl_t0(*(void *const *)(s + 0x20)); }
void mtrl_add_b8(char *s) { mtrl_t0(s + 0xb8); }
void mtrl_add_c0(char *s) { mtrl_t0(s + 0xc0); }
void mtrl_add_c8(char *s) { mtrl_t0(s + 0xc8); }
void mtrl_sp_1(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x1U); }
void mtrl_sp_2(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x2U); }
void mtrl_sp_3(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x3U); }
void mtrl_sp_4(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x4U); }
void mtrl_sp_8(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x8U); }
void mtrl_sp_10(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x10U); }
void mtrl_sp_18(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x18U); }
void mtrl_sp_20(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x20U); }
void mtrl_sp_28(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x28U); }
void mtrl_sp_30(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x30U); }
void mtrl_sp_38(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x38U); }
void mtrl_sp_40(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x40U); }
void mtrl_sp_48(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x48U); }
void mtrl_sp_58(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x58U); }
void mtrl_sp_60(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x60U); }
void mtrl_sp_68(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x68U); }
void mtrl_sp_70(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x70U); }
void mtrl_sp_78(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x78U); }
void mtrl_sp_90(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0x90U); }
void mtrl_sp_b8(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0xb8U); }
void mtrl_sp_d0(void *s, void *sel, void *v) { mtrl_t4_xxxw(s, sel, v, 0xd0U); }
void mtrl_bdisp_20_3(const char *s) { mtrl_blk_dispose(*(void *const *)(s + 0x20), 0x3U); }
void mtrl_bdisp_20_7(const char *s) { mtrl_blk_dispose(*(void *const *)(s + 0x20), 0x7U); }
void mtrl_bdisp_28_83(const char *s) { mtrl_blk_dispose(*(void *const *)(s + 0x28), 0x83U); }
void mtrl_bcopy_20_3(char *d, const char *s) { mtrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x3U); }
void mtrl_bcopy_20_7(char *d, const char *s) { mtrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x7U); }
void mtrl_bcopy_28_83(char *d, const char *s) { mtrl_blk_assign(d + 0x28, *(void *const *)(s + 0x28), 0x83U); }
}
