/* Instruction-matching C++ decompilation of 26B131-arm64e-MetalPerformanceShadersGraph.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char mgrl_gsym[];
extern v16u8 mgrl_gv16;
extern uint64_t mgrl_gu64;
extern uint32_t mgrl_gu32;
extern void *mgrl_gptr_slot;

void mgrl_t0(void *a);
void mgrl_t2_x(void *a, void *b);
void mgrl_t2_w(void *a, uint32_t b);
void mgrl_t3_xxx(void *a, void *u, void *c);
void mgrl_t3_xxw(void *a, void *u, uint32_t c);
void mgrl_t3_xxu(void *a, void *u, uint64_t c);
void mgrl_t4_xxxx(void *a, void *b, void *c, void *d);
void mgrl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void mgrl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void mgrl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void mgrl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void mgrl_blk_assign(void *dst, void *src, uint32_t flags);
void mgrl_blk_dispose(void *src, uint32_t flags);

void *mgrl_gptr(void) { return mgrl_gsym; }
uint64_t mgrl_gx0(void) { return mgrl_gu64; }
uint32_t mgrl_gw0(void) { return mgrl_gu32; }
void mgrl_gcall(void) { mgrl_t0(mgrl_gptr_slot); }
v16u8 mgrl_v16_zero(void) { return (v16u8){0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}; }
void mgrl_desc0(void *s, void *sel) { (void)sel; void *u; mgrl_t3_xxu(s, u, 0); }
void mgrl_w2_0(void *s, void *sel) { (void)sel; void *u; mgrl_t3_xxw(s, u, 0); }
void mgrl_x1_0(void *s) { mgrl_t2_x(s, nullptr); }
void mgrl_x4_0(void *s, void *a, void *b, void *c) { mgrl_t5_xxxxx(s, a, b, c, 0); }
void mgrl_w4_1(void *s, void *a, void *b, void *c) { mgrl_t5_xxxxw(s, a, b, c, 1); }
void mgrl_pt_0(const char *s) { mgrl_t0(*(void *const *)(s + 0x0)); }
void mgrl_pt_8(const char *s) { mgrl_t0(*(void *const *)(s + 0x8)); }
void mgrl_pt_10(const char *s) { mgrl_t0(*(void *const *)(s + 0x10)); }
void mgrl_pt_18(const char *s) { mgrl_t0(*(void *const *)(s + 0x18)); }
void mgrl_pt_20(const char *s) { mgrl_t0(*(void *const *)(s + 0x20)); }
void mgrl_pt_28(const char *s) { mgrl_t0(*(void *const *)(s + 0x28)); }
void mgrl_pt_30(const char *s) { mgrl_t0(*(void *const *)(s + 0x30)); }
void mgrl_pt_38(const char *s) { mgrl_t0(*(void *const *)(s + 0x38)); }
void mgrl_pt_40(const char *s) { mgrl_t0(*(void *const *)(s + 0x40)); }
void mgrl_pt_50(const char *s) { mgrl_t0(*(void *const *)(s + 0x50)); }
void mgrl_pt_58(const char *s) { mgrl_t0(*(void *const *)(s + 0x58)); }
void mgrl_pt_60(const char *s) { mgrl_t0(*(void *const *)(s + 0x60)); }
void mgrl_pt_68(const char *s) { mgrl_t0(*(void *const *)(s + 0x68)); }
void mgrl_pt_70(const char *s) { mgrl_t0(*(void *const *)(s + 0x70)); }
void mgrl_pt_90(const char *s) { mgrl_t0(*(void *const *)(s + 0x90)); }
void mgrl_pt_98(const char *s) { mgrl_t0(*(void *const *)(s + 0x98)); }
void mgrl_pt_c0(const char *s) { mgrl_t0(*(void *const *)(s + 0xc0)); }
void mgrl_pt_d8(const char *s) { mgrl_t0(*(void *const *)(s + 0xd8)); }
void mgrl_pt_220(const char *s) { mgrl_t0(*(void *const *)(s + 0x220)); }
void mgrl_pt_9a0(const char *s) { mgrl_t0(*(void *const *)(s + 0x9a0)); }
void mgrl_pt_9a8(const char *s) { mgrl_t0(*(void *const *)(s + 0x9a8)); }
void mgrl_pt_1d20(const char *s) { mgrl_t0(*(void *const *)(s + 0x1d20)); }
void mgrl_sub_8(char *s) { mgrl_t0(s - 0x8); }
void mgrl_sub_10(char *s) { mgrl_t0(s - 0x10); }
void mgrl_sub_20(char *s) { mgrl_t0(s - 0x20); }
void mgrl_sub_28(char *s) { mgrl_t0(s - 0x28); }
void mgrl_sub_30(char *s) { mgrl_t0(s - 0x30); }
void mgrl_sub_38(char *s) { mgrl_t0(s - 0x38); }
void mgrl_sub_40(char *s) { mgrl_t0(s - 0x40); }
void mgrl_sub_48(char *s) { mgrl_t0(s - 0x48); }
void mgrl_sub_50(char *s) { mgrl_t0(s - 0x50); }
void mgrl_sub_68(char *s) { mgrl_t0(s - 0x68); }
void mgrl_sub_70(char *s) { mgrl_t0(s - 0x70); }
void mgrl_sub_b8(char *s) { mgrl_t0(s - 0xb8); }
void mgrl_sub_e0(char *s) { mgrl_t0(s - 0xe0); }
void mgrl_sub_f0(char *s) { mgrl_t0(s - 0xf0); }
void mgrl_sub_150(char *s) { mgrl_t0(s - 0x150); }
void mgrl_sub_250(char *s) { mgrl_t0(s - 0x250); }
void mgrl_add_8(char *s) { mgrl_t0(s + 0x8); }
void mgrl_add_10(char *s) { mgrl_t0(s + 0x10); }
void mgrl_add_18(char *s) { mgrl_t0(s + 0x18); }
void mgrl_add_20(char *s) { mgrl_t0(s + 0x20); }
void mgrl_add_28(char *s) { mgrl_t0(s + 0x28); }
void mgrl_add_38(char *s) { mgrl_t0(s + 0x38); }
void mgrl_add_40(char *s) { mgrl_t0(s + 0x40); }
void mgrl_add_48(char *s) { mgrl_t0(s + 0x48); }
void mgrl_add_50(char *s) { mgrl_t0(s + 0x50); }
void mgrl_add_58(char *s) { mgrl_t0(s + 0x58); }
void mgrl_add_60(char *s) { mgrl_t0(s + 0x60); }
void mgrl_add_68(char *s) { mgrl_t0(s + 0x68); }
void mgrl_add_70(char *s) { mgrl_t0(s + 0x70); }
void mgrl_add_78(char *s) { mgrl_t0(s + 0x78); }
void mgrl_add_80(char *s) { mgrl_t0(s + 0x80); }
void mgrl_add_90(char *s) { mgrl_t0(s + 0x90); }
void mgrl_add_a0(char *s) { mgrl_t0(s + 0xa0); }
void mgrl_add_c8(char *s) { mgrl_t0(s + 0xc8); }
void mgrl_add_d0(char *s) { mgrl_t0(s + 0xd0); }
void mgrl_add_d8(char *s) { mgrl_t0(s + 0xd8); }
void mgrl_add_e0(char *s) { mgrl_t0(s + 0xe0); }
void mgrl_add_150(char *s) { mgrl_t0(s + 0x150); }
void mgrl_add_158(char *s) { mgrl_t0(s + 0x158); }
void mgrl_add_190(char *s) { mgrl_t0(s + 0x190); }
void mgrl_add_198(char *s) { mgrl_t0(s + 0x198); }
void mgrl_add_1c0(char *s) { mgrl_t0(s + 0x1c0); }
void mgrl_add_1d8(char *s) { mgrl_t0(s + 0x1d8); }
void mgrl_add_1f8(char *s) { mgrl_t0(s + 0x1f8); }
void mgrl_add_238(char *s) { mgrl_t0(s + 0x238); }
void mgrl_add_278(char *s) { mgrl_t0(s + 0x278); }
void mgrl_add_330(char *s) { mgrl_t0(s + 0x330); }
void mgrl_add_340(char *s) { mgrl_t0(s + 0x340); }
void mgrl_add_348(char *s) { mgrl_t0(s + 0x348); }
void mgrl_add_378(char *s) { mgrl_t0(s + 0x378); }
void mgrl_add_380(char *s) { mgrl_t0(s + 0x380); }
void mgrl_add_388(char *s) { mgrl_t0(s + 0x388); }
void mgrl_add_390(char *s) { mgrl_t0(s + 0x390); }
void mgrl_add_4c8(char *s) { mgrl_t0(s + 0x4c8); }
void mgrl_add_640(char *s) { mgrl_t0(s + 0x640); }
void mgrl_add_9b0(char *s) { mgrl_t0(s + 0x9b0); }
void mgrl_add_af0(char *s) { mgrl_t0(s + 0xaf0); }
void mgrl_add_d60(char *s) { mgrl_t0(s + 0xd60); }
void mgrl_sp_0(void *s, void *sel, void *v) { mgrl_t4_xxxw(s, sel, v, 0x0U); }
void mgrl_sp_1(void *s, void *sel, void *v) { mgrl_t4_xxxw(s, sel, v, 0x1U); }
void mgrl_sp_10(void *s, void *sel, void *v) { mgrl_t4_xxxw(s, sel, v, 0x10U); }
void mgrl_arcd_10(char *s) { mgrl_t2_x(s + 0x10, nullptr); }
void mgrl_arcs_20(char *s, void *sel, void *v) { (void)sel; mgrl_t2_x(s + 0x20, v); }
void mgrl_arcs_28(char *s, void *sel, void *v) { (void)sel; mgrl_t2_x(s + 0x28, v); }
void mgrl_bdisp_20_8(const char *s) { mgrl_blk_dispose(*(void *const *)(s + 0x20), 0x8U); }
void mgrl_bcopy_20_7(char *d, const char *s) { mgrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x7U); }
void mgrl_bcopy_20_8(char *d, const char *s) { mgrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x8U); }
}
