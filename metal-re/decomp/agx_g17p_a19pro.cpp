/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * AGXMetalG17P (Apple Silicon A19 Pro HAL200 GPU driver:
 * AGX::SegmentedArgumentBuffer lambdas, _Block_byref_object_copy_,
 * GenericBackendRia<1..3>::{getBVHSize,getLeafType}, AGX::BlitContext<HAL200>,
 * -[AGXG17FamilyDevice maxIndirectTextures] (500,000), AGX::GeometrySharedKey,
 * and 322 pure-raw A19 Pro HAL200 accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

void *g17_seg_argbuf_sel(const char *self, const uint32_t *idx) {
    const char *base = self + 8;
    size_t off = (*idx == 0) ? 0UL : 8UL;
    const void *const *slot = *(const void *const *const *)(base + off);
    return *(void *const *)slot;
}

void *g17_seg_argbuf_deref8(const char *self) {
    return **(void *const *const *)(self + 8);
}

struct Vec3At30 { uint64_t pad[6]; uint64_t a, b, c; };
void g17_block_byref_copy_30(Vec3At30 *dst, Vec3At30 *src) {
    dst->a = 0; dst->b = 0; dst->c = 0;
    uint64_t a = src->a, b = src->b;
    dst->a = a; dst->b = b;
    dst->c = src->c;
    src->a = 0; src->b = 0; src->c = 0;
}

struct Pair64 { uint64_t a, b; };
Pair64 g17_blit_range(const void *self, uint64_t base, uint64_t len) {
    (void)self;
    return { base, base + len };
}

uint64_t g17_ria_get_bvh_size(const void *self, const char *hdr, uint64_t fallback) {
    (void)self;
    uint64_t sz = *(const uint64_t *)(hdr + 0x48);
    return sz ? sz : fallback;
}

uint32_t g17_ria_get_leaf_type(const void *self, const char *hdr) {
    (void)self;
    uint64_t off = *(const uint64_t *)(hdr + 0x70);
    return *(const uint32_t *)(hdr + off + 0x40);
}

uint32_t g17_max_indirect_textures(void) { return 500000U; }

uint32_t g17_geom_shared_key_bit0_68(const char *self) {
    return *(const uint32_t *)(self + 0x68) & 1U;
}

uint32_t g17_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t g17_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t g17_const_w0_10(void) { return (uint32_t)16LL; }
uint32_t g17_const_w0_2(void) { return (uint32_t)2LL; }
uint32_t g17_const_w0_20(void) { return (uint32_t)32LL; }
uint32_t g17_const_w0_3(void) { return (uint32_t)3LL; }
uint32_t g17_const_w0_30(void) { return (uint32_t)48LL; }
uint32_t g17_const_w0_3f8(void) { return (uint32_t)1016LL; }
uint32_t g17_const_w0_3fff8(void) { return (uint32_t)262136LL; }
uint32_t g17_const_w0_40(void) { return (uint32_t)64LL; }
uint32_t g17_const_w0_7d17(void) { return (uint32_t)32023LL; }
uint32_t g17_const_w0_8(void) { return (uint32_t)8LL; }
uint32_t g17_const_w0_80(void) { return (uint32_t)128LL; }
uint32_t g17_const_w0_8000(void) { return (uint32_t)32768LL; }
uint32_t g17_const_w0_b(void) { return (uint32_t)11LL; }
uint32_t g17_const_w0_m1(void) { return (uint32_t)-1LL; }
uint32_t g17_get_ldr_w0_18(const char *p) { return *(const uint32_t *)(p + 0x18); }
uint64_t g17_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t g17_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t g17_get_ldr_x0_18(const char *p) { return *(const uint64_t *)(p + 0x18); }
uint64_t g17_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t g17_get_ldr_x0_410(const char *p) { return *(const uint64_t *)(p + 0x410); }
uint64_t g17_get_ldr_x0_418(const char *p) { return *(const uint64_t *)(p + 0x418); }
uint64_t g17_get_ldr_x0_4a30(const char *p) { return *(const uint64_t *)(p + 0x4a30); }
uint64_t g17_get_ldr_x0_4a38(const char *p) { return *(const uint64_t *)(p + 0x4a38); }
uint64_t g17_get_ldr_x0_50(const char *p) { return *(const uint64_t *)(p + 0x50); }
uint64_t g17_get_ldr_x0_8(const char *p) { return *(const uint64_t *)(p + 0x8); }
uint64_t g17_get_ldr_x0_818(const char *p) { return *(const uint64_t *)(p + 0x818); }
uint64_t g17_get_ldr_x0_820(const char *p) { return *(const uint64_t *)(p + 0x820); }
uint64_t g17_id_x0(void *a, uint64_t b) { (void)a; return b; }
uint8_t g17_get_ldrb_w0_14(const char *p) { return *(const uint8_t *)(p + 0x14); }
uint8_t g17_get_ldrb_w0_15(const char *p) { return *(const uint8_t *)(p + 0x15); }
uint8_t g17_get_ldrb_w0_1c(const char *p) { return *(const uint8_t *)(p + 0x1c); }
uint8_t g17_get_ldrb_w0_1d(const char *p) { return *(const uint8_t *)(p + 0x1d); }
uint8_t g17_get_ldrb_w0_48(const char *p) { return *(const uint8_t *)(p + 0x48); }
uint8_t g17_get_ldrb_w0_49(const char *p) { return *(const uint8_t *)(p + 0x49); }
uint8_t g17_get_ldrb_w0_60(const char *p) { return *(const uint8_t *)(p + 0x60); }
uint8_t g17_get_ldrb_w0_e8(const char *p) { return *(const uint8_t *)(p + 0xe8); }
void g17_set_str_w1_234(char *p, uint32_t v) { *(uint32_t *)(p + 0x234) = v; }
void g17_zero_str_xzr_10(char *p) { *(uint64_t *)(p + 0x10) = 0; }
void g17_zero_str_xzr_8(char *p) { *(uint64_t *)(p + 0x8) = 0; }
}
