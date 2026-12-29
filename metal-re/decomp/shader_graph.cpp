/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * ShaderGraph.framework (Apple's Metal/RealityKit ShaderGraph compiler:
 * NodePersonality enum layout tag & wui, simd_half4x4 extra-inhabitant witness,
 * Platform/MetalDataType.Layout/LightSpillNodeFeatures/FunctionNodeID equality,
 * SGOutput.CodingKeys, NodeDefinition.SemanticType, and pure-raw accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int64_t = long long;
using size_t = unsigned long;

extern "C" {

uint32_t sg_node_personality_tag(const int64_t *p) {
    int64_t v = *p;
    uint64_t uv = (uint64_t)v;
    uint32_t lo = (uint32_t)(uv >> 60); uint32_t hi = (uint32_t)(uv >> 3) + 8U; return (v < 0) ? hi : lo;
}

void sg_node_personality_wui(uint64_t *dst, uint32_t tag) {
    if (tag >= 8U) {
        *dst = (1ULL << 63) | ((uint64_t)(tag - 8U) << 3);
    } else {
        *dst = (*dst & 0x0ffffffffffffff8ULL) | ((uint64_t)tag << 60);
    }
}

uint32_t sg_simd_half4x4_wet(const char *p, uint32_t numEmpty) {
    if (numEmpty == 0U) return 0U;
    if (*(const uint8_t *)(p + 0x20) == 0U) return 0U;
    return *(const uint32_t *)p + 1U;
}

struct OptPair { uint64_t val; uint32_t isNone; };
OptPair sg_opt_none_u64(void) { return { 0, 1 }; }

struct Pair64 { uint64_t a; uint64_t b; };
Pair64 sg_ret_pair_0(void) { return { 0, 0 }; }

bool sg_eq_u8_ptr(const uint8_t *a, const uint8_t *b) { return *a == *b; }
bool sg_eq_u64_ptr(const uint64_t *a, const uint64_t *b) { return *a == *b; }
bool sg_eq_u64_val(uint64_t a, uint64_t b) { return a == b; }
bool sg_eq_u8_val(uint32_t a, uint32_t b) { return (a & 0xffU) == (b & 0xffU); }

uint32_t sg_opt_node_tag(const uint64_t *p) {
    uint64_t v = p[1];
    uint64_t lim = 0xffffffffULL;
    uint64_t m = (v < lim) ? v : lim;
    return (uint32_t)m + 1U;
}

uint32_t sg_tag_10_mask1(const uint8_t *p) { return p[0x10] & 1U; }
uint32_t sg_tag_40_mask1f(const uint8_t *p) { return p[0x40] & 0x1fU; }

struct Trip64 { uint64_t a, b, c; };
Trip64 sg_make_trip64(uint64_t a, uint64_t b, uint64_t c) { return { a, b, c }; }
}

extern "C" {
uint32_t sg_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t sg_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t sg_const_w0_2(void) { return (uint32_t)2LL; }
uint32_t sg_const_w0_3(void) { return (uint32_t)3LL; }
uint32_t sg_const_w0_4(void) { return (uint32_t)4LL; }
uint32_t sg_const_w0_5(void) { return (uint32_t)5LL; }
uint32_t sg_const_w0_7(void) { return (uint32_t)7LL; }
uint64_t sg_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t sg_id_x0(void *a, uint64_t b) { (void)a; return b; }
uint8_t sg_get_ldrb_w0_0(const char *p) { return *(const uint8_t *)(p + 0x0); }
uint8_t sg_get_ldrb_w0_40(const char *p) { return *(const uint8_t *)(p + 0x40); }
uint8_t sg_get_ldrb_w0_c8(const char *p) { return *(const uint8_t *)(p + 0xc8); }
void sg_set_strb_w1_0(char *p, uint8_t v) { *(uint8_t *)(p + 0x0) = v; }
void sg_set_strb_w1_10(char *p, uint8_t v) { *(uint8_t *)(p + 0x10) = v; }
void sg_set_strb_w1_18(char *p, uint8_t v) { *(uint8_t *)(p + 0x18) = v; }
void sg_set_strb_w1_40(char *p, uint8_t v) { *(uint8_t *)(p + 0x40) = v; }
void sg_set_strb_w1_48(char *p, uint8_t v) { *(uint8_t *)(p + 0x48) = v; }
void sg_set_strb_w1_58(char *p, uint8_t v) { *(uint8_t *)(p + 0x58) = v; }
void sg_set_strb_w1_8(char *p, uint8_t v) { *(uint8_t *)(p + 0x8) = v; }
void sg_zero_strb_wzr_140(char *p) { *(uint8_t *)(p + 0x140) = 0; }
void sg_zero_strb_wzr_c8(char *p) { *(uint8_t *)(p + 0xc8) = 0; }
}
