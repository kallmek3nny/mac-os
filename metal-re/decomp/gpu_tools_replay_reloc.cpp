/* Instruction-matching C++ decompilation of 26B131-arm64e-GPUToolsReplay.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char grrl_gsym[];
extern v16u8 grrl_gv16;
extern uint64_t grrl_gu64;
extern uint32_t grrl_gu32;
extern void *grrl_gptr_slot;

void grrl_t0(void *a);
void grrl_t2_x(void *a, void *b);
void grrl_t2_w(void *a, uint32_t b);
void grrl_t3_xxx(void *a, void *u, void *c);
void grrl_t3_xxw(void *a, void *u, uint32_t c);
void grrl_t3_xxu(void *a, void *u, uint64_t c);
void grrl_t4_xxxx(void *a, void *b, void *c, void *d);
void grrl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void grrl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void grrl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void grrl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void grrl_blk_assign(void *dst, void *src, uint32_t flags);
void grrl_blk_dispose(void *src, uint32_t flags);

void *grrl_gptr(void) { return grrl_gsym; }
void grrl_gcall(void) { grrl_t0(grrl_gptr_slot); }
void grrl_desc0(void *s, void *sel) { (void)sel; void *u; grrl_t3_xxu(s, u, 0); }
void grrl_x3_0(void *s, void *a, void *b) { grrl_t4_xxxx(s, a, b, nullptr); }
void grrl_pt_0(const char *s) { grrl_t0(*(void *const *)(s + 0x0)); }
void grrl_pt_8(const char *s) { grrl_t0(*(void *const *)(s + 0x8)); }
void grrl_pt_10(const char *s) { grrl_t0(*(void *const *)(s + 0x10)); }
void grrl_pt_18(const char *s) { grrl_t0(*(void *const *)(s + 0x18)); }
void grrl_pt_20(const char *s) { grrl_t0(*(void *const *)(s + 0x20)); }
void grrl_pt_28(const char *s) { grrl_t0(*(void *const *)(s + 0x28)); }
void grrl_pt_30(const char *s) { grrl_t0(*(void *const *)(s + 0x30)); }
void grrl_pt_38(const char *s) { grrl_t0(*(void *const *)(s + 0x38)); }
void grrl_pt_40(const char *s) { grrl_t0(*(void *const *)(s + 0x40)); }
void grrl_pt_48(const char *s) { grrl_t0(*(void *const *)(s + 0x48)); }
void grrl_pt_50(const char *s) { grrl_t0(*(void *const *)(s + 0x50)); }
void grrl_pt_58(const char *s) { grrl_t0(*(void *const *)(s + 0x58)); }
void grrl_pt_60(const char *s) { grrl_t0(*(void *const *)(s + 0x60)); }
void grrl_pt_68(const char *s) { grrl_t0(*(void *const *)(s + 0x68)); }
void grrl_pt_70(const char *s) { grrl_t0(*(void *const *)(s + 0x70)); }
void grrl_pt_78(const char *s) { grrl_t0(*(void *const *)(s + 0x78)); }
void grrl_pt_80(const char *s) { grrl_t0(*(void *const *)(s + 0x80)); }
void grrl_pt_88(const char *s) { grrl_t0(*(void *const *)(s + 0x88)); }
void grrl_pt_90(const char *s) { grrl_t0(*(void *const *)(s + 0x90)); }
void grrl_pt_98(const char *s) { grrl_t0(*(void *const *)(s + 0x98)); }
void grrl_pt_a0(const char *s) { grrl_t0(*(void *const *)(s + 0xa0)); }
void grrl_pt_a8(const char *s) { grrl_t0(*(void *const *)(s + 0xa8)); }
void grrl_pt_b0(const char *s) { grrl_t0(*(void *const *)(s + 0xb0)); }
void grrl_pt_b8(const char *s) { grrl_t0(*(void *const *)(s + 0xb8)); }
void grrl_pt_d0(const char *s) { grrl_t0(*(void *const *)(s + 0xd0)); }
void grrl_pt_d8(const char *s) { grrl_t0(*(void *const *)(s + 0xd8)); }
void grrl_pt_e0(const char *s) { grrl_t0(*(void *const *)(s + 0xe0)); }
void grrl_pt_f0(const char *s) { grrl_t0(*(void *const *)(s + 0xf0)); }
void grrl_pt_f8(const char *s) { grrl_t0(*(void *const *)(s + 0xf8)); }
void grrl_pt_108(const char *s) { grrl_t0(*(void *const *)(s + 0x108)); }
void grrl_pt_110(const char *s) { grrl_t0(*(void *const *)(s + 0x110)); }
void grrl_pt_118(const char *s) { grrl_t0(*(void *const *)(s + 0x118)); }
void grrl_pt_120(const char *s) { grrl_t0(*(void *const *)(s + 0x120)); }
void grrl_pt_128(const char *s) { grrl_t0(*(void *const *)(s + 0x128)); }
void grrl_pt_138(const char *s) { grrl_t0(*(void *const *)(s + 0x138)); }
void grrl_pt_140(const char *s) { grrl_t0(*(void *const *)(s + 0x140)); }
void grrl_pt_148(const char *s) { grrl_t0(*(void *const *)(s + 0x148)); }
void grrl_pt_150(const char *s) { grrl_t0(*(void *const *)(s + 0x150)); }
void grrl_pt_158(const char *s) { grrl_t0(*(void *const *)(s + 0x158)); }
void grrl_pt_160(const char *s) { grrl_t0(*(void *const *)(s + 0x160)); }
void grrl_pt_168(const char *s) { grrl_t0(*(void *const *)(s + 0x168)); }
void grrl_pt_170(const char *s) { grrl_t0(*(void *const *)(s + 0x170)); }
void grrl_pt_188(const char *s) { grrl_t0(*(void *const *)(s + 0x188)); }
void grrl_pt_1d0(const char *s) { grrl_t0(*(void *const *)(s + 0x1d0)); }
void grrl_pt_260(const char *s) { grrl_t0(*(void *const *)(s + 0x260)); }
void grrl_pt_270(const char *s) { grrl_t0(*(void *const *)(s + 0x270)); }
void grrl_sub_8(char *s) { grrl_t0(s - 0x8); }
void grrl_add_8(char *s) { grrl_t0(s + 0x8); }
void grrl_add_20(char *s) { grrl_t0(s + 0x20); }
void grrl_add_30(char *s) { grrl_t0(s + 0x30); }
void grrl_sp_0(void *s, void *sel, void *v) { grrl_t4_xxxw(s, sel, v, 0x0U); }
void grrl_sp_1(void *s, void *sel, void *v) { grrl_t4_xxxw(s, sel, v, 0x1U); }
void grrl_sp_8(void *s, void *sel, void *v) { grrl_t4_xxxw(s, sel, v, 0x8U); }
void grrl_sp_10(void *s, void *sel, void *v) { grrl_t4_xxxw(s, sel, v, 0x10U); }
void grrl_sp_18(void *s, void *sel, void *v) { grrl_t4_xxxw(s, sel, v, 0x18U); }
void grrl_sp_20(void *s, void *sel, void *v) { grrl_t4_xxxw(s, sel, v, 0x20U); }
void grrl_sp_28(void *s, void *sel, void *v) { grrl_t4_xxxw(s, sel, v, 0x28U); }
void grrl_sp_58(void *s, void *sel, void *v) { grrl_t4_xxxw(s, sel, v, 0x58U); }
void grrl_sp_78(void *s, void *sel, void *v) { grrl_t4_xxxw(s, sel, v, 0x78U); }
void grrl_sp_b8(void *s, void *sel, void *v) { grrl_t4_xxxw(s, sel, v, 0xb8U); }
void grrl_sp_c0(void *s, void *sel, void *v) { grrl_t4_xxxw(s, sel, v, 0xc0U); }
void grrl_arcd_8(char *s) { grrl_t2_x(s + 0x8, nullptr); }
void grrl_arcd_10(char *s) { grrl_t2_x(s + 0x10, nullptr); }
void grrl_arcd_18(char *s) { grrl_t2_x(s + 0x18, nullptr); }
void grrl_arcd_20(char *s) { grrl_t2_x(s + 0x20, nullptr); }
void grrl_arcd_28(char *s) { grrl_t2_x(s + 0x28, nullptr); }
void grrl_arcd_b8(char *s) { grrl_t2_x(s + 0xb8, nullptr); }
void grrl_arcd_158(char *s) { grrl_t2_x(s + 0x158, nullptr); }
void grrl_arcs_8(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x8, v); }
void grrl_arcs_10(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x10, v); }
void grrl_arcs_18(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x18, v); }
void grrl_arcs_20(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x20, v); }
void grrl_arcs_28(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x28, v); }
void grrl_arcs_30(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x30, v); }
void grrl_arcs_38(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x38, v); }
void grrl_arcs_40(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x40, v); }
void grrl_arcs_48(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x48, v); }
void grrl_arcs_50(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x50, v); }
void grrl_arcs_58(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x58, v); }
void grrl_arcs_b8(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0xb8, v); }
void grrl_arcs_e8(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0xe8, v); }
void grrl_arcs_f8(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0xf8, v); }
void grrl_arcs_120(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x120, v); }
void grrl_arcs_128(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x128, v); }
void grrl_arcs_130(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x130, v); }
void grrl_arcs_138(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x138, v); }
void grrl_arcs_210(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x210, v); }
void grrl_arcs_278(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x278, v); }
void grrl_arcs_280(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x280, v); }
void grrl_arcs_288(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x288, v); }
void grrl_arcs_290(char *s, void *sel, void *v) { (void)sel; grrl_t2_x(s + 0x290, v); }
void grrl_bdisp_20_3(const char *s) { grrl_blk_dispose(*(void *const *)(s + 0x20), 0x3U); }
void grrl_bdisp_20_8(const char *s) { grrl_blk_dispose(*(void *const *)(s + 0x20), 0x8U); }
void grrl_bdisp_28_83(const char *s) { grrl_blk_dispose(*(void *const *)(s + 0x28), 0x83U); }
void grrl_bcopy_20_3(char *d, const char *s) { grrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x3U); }
void grrl_bcopy_20_7(char *d, const char *s) { grrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x7U); }
void grrl_bcopy_20_8(char *d, const char *s) { grrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x8U); }
void grrl_bcopy_28_83(char *d, const char *s) { grrl_blk_assign(d + 0x28, *(void *const *)(s + 0x28), 0x83U); }
}
