/* Instruction-matching PURE-RAW C++ decompilation of compiler-generated
 * ___Block_byref_object_copy_ move helpers (std::unique_ptr & 32-byte move
 * constructors) across 26B131-arm64e Apple Silicon AGX drivers and frameworks.
 */

using uint64_t = unsigned long long;

extern "C" {
/* 4 insns RAW: unique_ptr move at +0x28 / +0x30 */
void byref_move_ptr_28(uint64_t *dst, uint64_t *src) { dst[5] = src[5]; src[5] = 0ULL; }
void byref_move_ptr_30(uint64_t *dst, uint64_t *src) { dst[6] = src[6]; src[6] = 0ULL; }

/* 6 insns RAW: 32-byte move at +0x30..+0x48 zeroing src+0x40 */
struct Quad32 { uint64_t a, b, c, d; };
void byref_move_32_30(char *dst, char *src) {
    Quad32 *d = (Quad32 *)(dst + 0x30);
    Quad32 *s = (Quad32 *)(src + 0x30);
    d->a = s->a; d->b = s->b;
    uint64_t c = s->c, dd = s->d;
    s->c = 0ULL;
    d->c = c; d->d = dd;
}
}
