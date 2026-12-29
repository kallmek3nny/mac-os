/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * CompositorServices_MetalBinaryArchive (Apple Vision Pro spatial compositor
 * Metal binary archive descriptor: Swift small-string constants "glow_count",
 * "texture_layout", "is_foveated", "pixel_format", "_0", enum tag/equality
 * witnesses, and pure-raw accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

struct SwiftStr { uint64_t lo; uint64_t hi; };
SwiftStr csm_str_glow_count(void)     { return { 0x756f635f776f6c67ULL, 0xea0000000000746eULL }; }
SwiftStr csm_str_texture_layout(void) { return { 0x5f65727574786574ULL, 0xee0074756f79616cULL }; }
SwiftStr csm_str_is_foveated(void)    { return { 0x6165766f665f7369ULL, 0xeb00000000646574ULL }; }
SwiftStr csm_str_pixel_format(void)   { return { 0x6f665f6c65786970ULL, 0xec00000074616d72ULL }; }
SwiftStr csm_str_u0(void)             { return { 0x305fULL, 0xe200000000000000ULL }; }

bool csm_eq_u8_ptr(const uint8_t *a, const uint8_t *b) { return *a == *b; }

struct OptPair { uint64_t v; uint32_t isNone; };
OptPair csm_opt_none(void) { return { 0, 1 }; }

uint32_t csm_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t csm_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t csm_const_w0_21(void) { return (uint32_t)33LL; }
uint32_t csm_const_w0_35(void) { return (uint32_t)53LL; }
uint8_t csm_get_ldrb_w0_0(const char *p) { return *(const uint8_t *)(p + 0x0); }
uint8_t csm_get_ldrb_w0_8(const char *p) { return *(const uint8_t *)(p + 0x8); }
void csm_set_strb_w1_0(char *p, uint8_t v) { *(uint8_t *)(p + 0x0) = v; }
void csm_set_strb_w1_8(char *p, uint8_t v) { *(uint8_t *)(p + 0x8) = v; }
}
