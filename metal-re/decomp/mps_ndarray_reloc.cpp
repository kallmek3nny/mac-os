/* Instruction-matching C++ decompilation of 26B131-arm64e-MPSNDArray.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char ndrl_gsym[];
extern v16u8 ndrl_gv16;
extern uint64_t ndrl_gu64;
extern uint32_t ndrl_gu32;
extern void *ndrl_gptr_slot;

void ndrl_t0(void *a);
void ndrl_t2_x(void *a, void *b);
void ndrl_t2_w(void *a, uint32_t b);
void ndrl_t3_xxx(void *a, void *u, void *c);
void ndrl_t3_xxw(void *a, void *u, uint32_t c);
void ndrl_t3_xxu(void *a, void *u, uint64_t c);
void ndrl_t4_xxxx(void *a, void *b, void *c, void *d);
void ndrl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void ndrl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void ndrl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void ndrl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void ndrl_blk_assign(void *dst, void *src, uint32_t flags);
void ndrl_blk_dispose(void *src, uint32_t flags);

void *ndrl_gptr(void) { return ndrl_gsym; }
v16u8 ndrl_gq0(void) { return ndrl_gv16; }
v16u8 ndrl_v16_ones(void) { return (v16u8){1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}; }
v16u8 ndrl_v16_zero(void) { return (v16u8){0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}; }
void ndrl_desc0(void *s, void *sel) { (void)sel; void *u; ndrl_t3_xxu(s, u, 0); }
void ndrl_x3_0(void *s, void *a, void *b) { ndrl_t4_xxxx(s, a, b, nullptr); }
void ndrl_sp_0(void *s, void *sel, void *v) { ndrl_t4_xxxw(s, sel, v, 0x0U); }
void ndrl_bdisp_20_3(const char *s) { ndrl_blk_dispose(*(void *const *)(s + 0x20), 0x3U); }
void ndrl_bcopy_20_3(char *d, const char *s) { ndrl_blk_assign(d + 0x20, *(void *const *)(s + 0x20), 0x3U); }
}
