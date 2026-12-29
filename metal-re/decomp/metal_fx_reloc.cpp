/* Instruction-matching C++ decompilation of 26B131-arm64e-MetalFX.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char fxrl_gsym[];
extern v16u8 fxrl_gv16;
extern uint64_t fxrl_gu64;
extern uint32_t fxrl_gu32;
extern void *fxrl_gptr_slot;

void fxrl_t0(void *a);
void fxrl_t2_x(void *a, void *b);
void fxrl_t2_w(void *a, uint32_t b);
void fxrl_t3_xxx(void *a, void *u, void *c);
void fxrl_t3_xxw(void *a, void *u, uint32_t c);
void fxrl_t3_xxu(void *a, void *u, uint64_t c);
void fxrl_t4_xxxx(void *a, void *b, void *c, void *d);
void fxrl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void fxrl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void fxrl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void fxrl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void fxrl_blk_assign(void *dst, void *src, uint32_t flags);
void fxrl_blk_dispose(void *src, uint32_t flags);

void fxrl_pt_20(const char *s) { fxrl_t0(*(void *const *)(s + 0x20)); }
void fxrl_pt_90(const char *s) { fxrl_t0(*(void *const *)(s + 0x90)); }
void fxrl_pt_a0(const char *s) { fxrl_t0(*(void *const *)(s + 0xa0)); }
void fxrl_pt_c0(const char *s) { fxrl_t0(*(void *const *)(s + 0xc0)); }
void fxrl_pt_c8(const char *s) { fxrl_t0(*(void *const *)(s + 0xc8)); }
void fxrl_pt_d0(const char *s) { fxrl_t0(*(void *const *)(s + 0xd0)); }
void fxrl_pt_e8(const char *s) { fxrl_t0(*(void *const *)(s + 0xe8)); }
void fxrl_pt_1e0(const char *s) { fxrl_t0(*(void *const *)(s + 0x1e0)); }
void fxrl_add_28(char *s) { fxrl_t0(s + 0x28); }
void fxrl_arcd_20(char *s) { fxrl_t2_x(s + 0x20, nullptr); }
void fxrl_arcd_70(char *s) { fxrl_t2_x(s + 0x70, nullptr); }
void fxrl_arcs_28(char *s, void *sel, void *v) { (void)sel; fxrl_t2_x(s + 0x28, v); }
void fxrl_arcs_70(char *s, void *sel, void *v) { (void)sel; fxrl_t2_x(s + 0x70, v); }
void fxrl_bdisp_20_8(const char *s) { fxrl_blk_dispose(*(void *const *)(s + 0x20), 0x8U); }
void fxrl_bcopy_20_8(char *d, const char *s) { fxrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x8U); }
}
