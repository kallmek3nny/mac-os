/* Instruction-matching C++ decompilation of 26B131-arm64e-GPUToolsTransport.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char gtrl_gsym[];
extern v16u8 gtrl_gv16;
extern uint64_t gtrl_gu64;
extern uint32_t gtrl_gu32;
extern void *gtrl_gptr_slot;

void gtrl_t0(void *a);
void gtrl_t2_x(void *a, void *b);
void gtrl_t2_w(void *a, uint32_t b);
void gtrl_t3_xxx(void *a, void *u, void *c);
void gtrl_t3_xxw(void *a, void *u, uint32_t c);
void gtrl_t3_xxu(void *a, void *u, uint64_t c);
void gtrl_t4_xxxx(void *a, void *b, void *c, void *d);
void gtrl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void gtrl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void gtrl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void gtrl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void gtrl_blk_assign(void *dst, void *src, uint32_t flags);
void gtrl_blk_dispose(void *src, uint32_t flags);

void *gtrl_gptr(void) { return gtrl_gsym; }
void gtrl_x1_0(void *s) { gtrl_t2_x(s, nullptr); }
void gtrl_x4_0(void *s, void *a, void *b, void *c) { gtrl_t5_xxxxx(s, a, b, c, 0); }
void gtrl_pt_8(const char *s) { gtrl_t0(*(void *const *)(s + 0x8)); }
void gtrl_pt_20(const char *s) { gtrl_t0(*(void *const *)(s + 0x20)); }
void gtrl_pt_28(const char *s) { gtrl_t0(*(void *const *)(s + 0x28)); }
void gtrl_add_8(char *s) { gtrl_t0(s + 0x8); }
void gtrl_add_20(char *s) { gtrl_t0(s + 0x20); }
void gtrl_sp_8(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x8U); }
void gtrl_sp_10(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x10U); }
void gtrl_sp_18(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x18U); }
void gtrl_sp_20(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x20U); }
void gtrl_sp_28(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x28U); }
void gtrl_sp_30(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x30U); }
void gtrl_sp_38(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x38U); }
void gtrl_sp_40(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x40U); }
void gtrl_sp_48(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x48U); }
void gtrl_sp_50(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x50U); }
void gtrl_sp_58(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x58U); }
void gtrl_sp_60(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x60U); }
void gtrl_sp_68(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x68U); }
void gtrl_sp_70(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x70U); }
void gtrl_sp_78(void *s, void *sel, void *v) { gtrl_t4_xxxw(s, sel, v, 0x78U); }
void gtrl_arcd_8(char *s) { gtrl_t2_x(s + 0x8, nullptr); }
void gtrl_arcd_10(char *s) { gtrl_t2_x(s + 0x10, nullptr); }
void gtrl_arcd_18(char *s) { gtrl_t2_x(s + 0x18, nullptr); }
void gtrl_arcd_20(char *s) { gtrl_t2_x(s + 0x20, nullptr); }
void gtrl_arcd_28(char *s) { gtrl_t2_x(s + 0x28, nullptr); }
void gtrl_arcd_30(char *s) { gtrl_t2_x(s + 0x30, nullptr); }
void gtrl_arcd_38(char *s) { gtrl_t2_x(s + 0x38, nullptr); }
void gtrl_arcd_40(char *s) { gtrl_t2_x(s + 0x40, nullptr); }
void gtrl_arcs_8(char *s, void *sel, void *v) { (void)sel; gtrl_t2_x(s + 0x8, v); }
void gtrl_arcs_10(char *s, void *sel, void *v) { (void)sel; gtrl_t2_x(s + 0x10, v); }
void gtrl_arcs_18(char *s, void *sel, void *v) { (void)sel; gtrl_t2_x(s + 0x18, v); }
void gtrl_arcs_20(char *s, void *sel, void *v) { (void)sel; gtrl_t2_x(s + 0x20, v); }
void gtrl_arcs_28(char *s, void *sel, void *v) { (void)sel; gtrl_t2_x(s + 0x28, v); }
void gtrl_arcs_30(char *s, void *sel, void *v) { (void)sel; gtrl_t2_x(s + 0x30, v); }
void gtrl_arcs_38(char *s, void *sel, void *v) { (void)sel; gtrl_t2_x(s + 0x38, v); }
void gtrl_arcs_40(char *s, void *sel, void *v) { (void)sel; gtrl_t2_x(s + 0x40, v); }
void gtrl_arcs_48(char *s, void *sel, void *v) { (void)sel; gtrl_t2_x(s + 0x48, v); }
void gtrl_bdisp_20_8(const char *s) { gtrl_blk_dispose(*(void *const *)(s + 0x20), 0x8U); }
void gtrl_bcopy_20_7(char *d, const char *s) { gtrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x7U); }
void gtrl_bcopy_20_8(char *d, const char *s) { gtrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x8U); }
}
