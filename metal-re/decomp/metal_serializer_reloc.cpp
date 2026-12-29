/* Instruction-matching C++ decompilation of 26B131-arm64e-MetalSerializer.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char msrl_gsym[];
extern v16u8 msrl_gv16;
extern uint64_t msrl_gu64;
extern uint32_t msrl_gu32;
extern void *msrl_gptr_slot;

void msrl_t0(void *a);
void msrl_t2_x(void *a, void *b);
void msrl_t2_w(void *a, uint32_t b);
void msrl_t3_xxx(void *a, void *u, void *c);
void msrl_t3_xxw(void *a, void *u, uint32_t c);
void msrl_t3_xxu(void *a, void *u, uint64_t c);
void msrl_t4_xxxx(void *a, void *b, void *c, void *d);
void msrl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void msrl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void msrl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void msrl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void msrl_blk_assign(void *dst, void *src, uint32_t flags);
void msrl_blk_dispose(void *src, uint32_t flags);

void *msrl_gptr(void) { return msrl_gsym; }
void msrl_dnrs(void *s, void *sel) { void *u; msrl_t3_xxx(s, u, sel); }
void msrl_x3_0(void *s, void *a, void *b) { msrl_t4_xxxx(s, a, b, nullptr); }
void msrl_x4_0(void *s, void *a, void *b, void *c) { msrl_t5_xxxxx(s, a, b, c, 0); }
void msrl_pt_8(const char *s) { msrl_t0(*(void *const *)(s + 0x8)); }
void msrl_pt_10(const char *s) { msrl_t0(*(void *const *)(s + 0x10)); }
void msrl_pt_20(const char *s) { msrl_t0(*(void *const *)(s + 0x20)); }
void msrl_pt_28(const char *s) { msrl_t0(*(void *const *)(s + 0x28)); }
void msrl_sp_0(void *s, void *sel, void *v) { msrl_t4_xxxw(s, sel, v, 0x0U); }
void msrl_sp_134(void *s, void *sel, void *v) { msrl_t4_xxxw(s, sel, v, 0x134U); }
void msrl_sp_135(void *s, void *sel, void *v) { msrl_t4_xxxw(s, sel, v, 0x135U); }
void msrl_bdisp_20_7(const char *s) { msrl_blk_dispose(*(void *const *)(s + 0x20), 0x7U); }
void msrl_bdisp_20_8(const char *s) { msrl_blk_dispose(*(void *const *)(s + 0x20), 0x8U); }
void msrl_bdisp_28_83(const char *s) { msrl_blk_dispose(*(void *const *)(s + 0x28), 0x83U); }
void msrl_bcopy_20_7(char *d, const char *s) { msrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x7U); }
void msrl_bcopy_20_8(char *d, const char *s) { msrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x8U); }
void msrl_bcopy_28_83(char *d, const char *s) { msrl_blk_assign(d + 0x28, *(void *const *)(s + 0x28), 0x83U); }
}
