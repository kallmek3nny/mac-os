/* Instruction-matching C++ decompilation of AGXCompilerCore.macho
 * (ObjC/C++ forwarding thunks, MI this-adjustment thunks, pimpl delegations,
 * ARC ivar setters & .cxx_destruct, objc_setProperty, Block byref helpers,
 * and global/TypeID/SIMD constant accessors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v16u8 = uint8_t __attribute__((vector_size(16)));

extern "C" {
extern char acrl_gsym[];
extern v16u8 acrl_gv16;
extern uint64_t acrl_gu64;
extern uint32_t acrl_gu32;
extern void *acrl_gptr_slot;

void acrl_t0(void *a);
void acrl_t2_x(void *a, void *b);
void acrl_t2_w(void *a, uint32_t b);
void acrl_t3_xxx(void *a, void *u, void *c);
void acrl_t3_xxw(void *a, void *u, uint32_t c);
void acrl_t3_xxu(void *a, void *u, uint64_t c);
void acrl_t4_xxxx(void *a, void *b, void *c, void *d);
void acrl_t4_xxxw(void *a, void *b, void *c, uint32_t d);
void acrl_t5_xxxxx(void *a, void *b, void *c, void *d, uint64_t e);
void acrl_t5_xxxxw(void *a, void *b, void *c, void *d, uint32_t e);
void acrl_t6_xxxxxx(void *a, void *b, void *c, void *d, uint64_t e, void *f);
void acrl_blk_assign(void *dst, void *src, uint32_t flags);
void acrl_blk_dispose(void *src, uint32_t flags);

void *acrl_gptr(void) { return acrl_gsym; }
void acrl_w2_0(void *s, void *sel) { (void)sel; void *u; acrl_t3_xxw(s, u, 0); }
void acrl_pt_8(const char *s) { acrl_t0(*(void *const *)(s + 0x8)); }
void acrl_add_8(char *s) { acrl_t0(s + 0x8); }
void acrl_add_10(char *s) { acrl_t0(s + 0x10); }
void acrl_add_18(char *s) { acrl_t0(s + 0x18); }
void acrl_add_20(char *s) { acrl_t0(s + 0x20); }
}
