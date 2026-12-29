/* Instruction-matching C++ decompilation of 26B131-arm64e-libsrc2module.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char s2rl_gsym[];
extern v16u8 s2rl_gv16;
extern uint64_t s2rl_gu64;
extern uint32_t s2rl_gu32;
extern void *s2rl_gptr_slot;

void s2rl_t0(void *a);
void s2rl_t2_x(void *a, void *b);
void s2rl_t2_w(void *a, uint32_t b);
void s2rl_t3_xxx(void *a, void *u, void *c);
void s2rl_t3_xxw(void *a, void *u, uint32_t c);
void s2rl_t3_xxu(void *a, void *u, uint64_t c);
void s2rl_t4_xxxx(void *a, void *b, void *c, void *d);
void s2rl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void s2rl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void s2rl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void s2rl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void s2rl_blk_assign(void *dst, void *src, uint32_t flags);
void s2rl_blk_dispose(void *src, uint32_t flags);

void *s2rl_gptr(void) { return s2rl_gsym; }
void s2rl_desc0(void *s, void *sel) { (void)sel; void *u; s2rl_t3_xxu(s, u, 0); }
void s2rl_w2_0(void *s, void *sel) { (void)sel; void *u; s2rl_t3_xxw(s, u, 0); }
void s2rl_x1_0(void *s) { s2rl_t2_x(s, nullptr); }
void s2rl_pt_0(const char *s) { s2rl_t0(*(void *const *)(s + 0x0)); }
void s2rl_pt_8(const char *s) { s2rl_t0(*(void *const *)(s + 0x8)); }
void s2rl_pt_18(const char *s) { s2rl_t0(*(void *const *)(s + 0x18)); }
void s2rl_pt_20(const char *s) { s2rl_t0(*(void *const *)(s + 0x20)); }
void s2rl_pt_28(const char *s) { s2rl_t0(*(void *const *)(s + 0x28)); }
void s2rl_pt_38(const char *s) { s2rl_t0(*(void *const *)(s + 0x38)); }
void s2rl_pt_60(const char *s) { s2rl_t0(*(void *const *)(s + 0x60)); }
void s2rl_pt_78(const char *s) { s2rl_t0(*(void *const *)(s + 0x78)); }
void s2rl_pt_1f0(const char *s) { s2rl_t0(*(void *const *)(s + 0x1f0)); }
void s2rl_pt_4c8(const char *s) { s2rl_t0(*(void *const *)(s + 0x4c8)); }
void s2rl_pt_1de0(const char *s) { s2rl_t0(*(void *const *)(s + 0x1de0)); }
void s2rl_sub_8(char *s) { s2rl_t0(s - 0x8); }
void s2rl_sub_10(char *s) { s2rl_t0(s - 0x10); }
void s2rl_sub_18(char *s) { s2rl_t0(s - 0x18); }
void s2rl_sub_28(char *s) { s2rl_t0(s - 0x28); }
void s2rl_sub_30(char *s) { s2rl_t0(s - 0x30); }
void s2rl_sub_38(char *s) { s2rl_t0(s - 0x38); }
void s2rl_add_10(char *s) { s2rl_t0(s + 0x10); }
void s2rl_add_28(char *s) { s2rl_t0(s + 0x28); }
void s2rl_add_30(char *s) { s2rl_t0(s + 0x30); }
void s2rl_add_38(char *s) { s2rl_t0(s + 0x38); }
void s2rl_add_58(char *s) { s2rl_t0(s + 0x58); }
void s2rl_add_b8(char *s) { s2rl_t0(s + 0xb8); }
void s2rl_add_150(char *s) { s2rl_t0(s + 0x150); }
void s2rl_add_168(char *s) { s2rl_t0(s + 0x168); }
void s2rl_add_3f8(char *s) { s2rl_t0(s + 0x3f8); }
void s2rl_add_428(char *s) { s2rl_t0(s + 0x428); }
void s2rl_add_458(char *s) { s2rl_t0(s + 0x458); }
void s2rl_add_488(char *s) { s2rl_t0(s + 0x488); }
void s2rl_add_4b8(char *s) { s2rl_t0(s + 0x4b8); }
void s2rl_add_528(char *s) { s2rl_t0(s + 0x528); }
void s2rl_add_610(char *s) { s2rl_t0(s + 0x610); }
void s2rl_add_640(char *s) { s2rl_t0(s + 0x640); }
void s2rl_add_828(char *s) { s2rl_t0(s + 0x828); }
void s2rl_add_960(char *s) { s2rl_t0(s + 0x960); }
void s2rl_sp_0(void *s, void *sel, void *v) { s2rl_t4_xxxw(s, sel, v, 0x0U); }
void s2rl_sp_45(void *s, void *sel, void *v) { s2rl_t4_xxxw(s, sel, v, 0x45U); }
void s2rl_sp_46(void *s, void *sel, void *v) { s2rl_t4_xxxw(s, sel, v, 0x46U); }
}
