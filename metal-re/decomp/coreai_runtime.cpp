/* Instruction-matching C++ decompilation of 26B131-arm64e CoreAIRuntime.framework
 * (Apple's CoreAI neural/Metal runtime: Swift foreign-type metadata accessors
 * $s3__C7MTLSizeVMa / $s3__C8CVBufferCMa / etc., plus pure-raw runtime accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

extern char cai_meta_cache[];
extern char cai_meta_desc[];
void *swift_getForeignTypeMetadata(uint64_t req, void *cache, void *desc);

void *cai_foreign_type_meta_accessor(uint64_t req) {
    return swift_getForeignTypeMetadata(req, cai_meta_cache, cai_meta_desc);
}

uint32_t cai_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t cai_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t cai_const_w0_100(void) { return (uint32_t)256LL; }
uint32_t cai_const_w0_2(void) { return (uint32_t)2LL; }
uint32_t cai_const_w0_3(void) { return (uint32_t)3LL; }
uint32_t cai_const_w0_4(void) { return (uint32_t)4LL; }
uint32_t cai_const_w0_5(void) { return (uint32_t)5LL; }
uint32_t cai_const_w0_7(void) { return (uint32_t)7LL; }
uint32_t cai_const_w0_7c(void) { return (uint32_t)124LL; }
uint32_t cai_const_w0_7d(void) { return (uint32_t)125LL; }
uint32_t cai_const_w0_7f(void) { return (uint32_t)127LL; }
uint32_t cai_const_w0_8(void) { return (uint32_t)8LL; }
uint32_t cai_const_w0_f(void) { return (uint32_t)15LL; }
uint32_t cai_const_w0_ff(void) { return (uint32_t)255LL; }
uint64_t cai_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t cai_id_x0(void *a, uint64_t b) { (void)a; return b; }
uint8_t cai_get_ldrb_w0_0(const char *p) { return *(const uint8_t *)(p + 0x0); }
uint8_t cai_get_ldrb_w0_8(const char *p) { return *(const uint8_t *)(p + 0x8); }
void cai_set_strb_w1_0(char *p, uint8_t v) { *(uint8_t *)(p + 0x0) = v; }
void cai_set_strb_w1_10(char *p, uint8_t v) { *(uint8_t *)(p + 0x10) = v; }
void cai_set_strb_w1_18(char *p, uint8_t v) { *(uint8_t *)(p + 0x18) = v; }
void cai_set_strb_w1_20(char *p, uint8_t v) { *(uint8_t *)(p + 0x20) = v; }
void cai_set_strb_w1_30(char *p, uint8_t v) { *(uint8_t *)(p + 0x30) = v; }
void cai_set_strb_w1_8(char *p, uint8_t v) { *(uint8_t *)(p + 0x8) = v; }

struct CaiMetaResp { void *meta; uint64_t state; };
CaiMetaResp cai_type_meta_accessor(void) { return { cai_meta_desc, 0ULL }; }
}
