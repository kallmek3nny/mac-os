/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * libLLVMContainer.dylib (Apple's GPU LLVM core: llvm::LLLexer::getNextChar,
 * llvm::LLLexer::SkipLineComment, llvm::cl::opt & llvm::cl::parser<T> option
 * descriptor methods, llvm::object::ELFObjectFile iterators,
 * llvm::TargetSelectionDAGInfo, llvm::ObjectSizeOffsetVisitor,
 * llvm::BasicBlock::getContext, getAnalysisUsage, and pure-raw LLVM accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

struct MemBuf { uint64_t pad00[2]; const char *bufEnd; };
struct LLLexer { const char *curPtr; const MemBuf *buf; };

int lc_lllexer_get_next_char(LLLexer *self) {
    const char *p = self->curPtr;
    self->curPtr = p + 1;
    uint8_t c = (uint8_t)*p;
    if (c == 0) {
        if (p == self->buf->bufEnd) {
            self->curPtr = p;
            return -1;
        }
        return 0;
    }
    return c;
}

void lc_lllexer_skip_line_comment(LLLexer *self) {
    const char *p = self->curPtr;
    while (true) {
        uint8_t c = (uint8_t)*p;
        if (c == '\n' || c == '\r')
            return;
        const char *next = p + 1;
        self->curPtr = next;
        if (*p == 0 && p == self->buf->bufEnd) {
            self->curPtr = p;
            return;
        }
        p = next;
    }
}

void lc_analysis_usage_preserves_all_348(const void *self, char *au) {
    (void)self;
    au[0x348] = 1;
}

struct Pair64 { uint64_t a; uint64_t b; };
Pair64 lc_ret_pair_0(void) { return { 0, 0 }; }

uint32_t lc_cl_opt_val_expected(const char *self) {
    return (*(const uint8_t *)(self + 0x60) == 0) ? 3U : 2U;
}

struct ClOptionEntry {
    const char *name;
    const char *desc;
    uint64_t val[2];
};
struct ClParser {
    uint64_t pad00[2];
    const ClOptionEntry *beg;
    const ClOptionEntry *end;
};

const char *lc_cl_parser_get_option(const ClParser *self, uint32_t n) {
    return self->beg[n].name;
}
const char *lc_cl_parser_get_desc(const ClParser *self, uint32_t n) {
    return self->beg[n].desc;
}
const void *lc_cl_parser_get_opt_val(const ClParser *self, uint32_t n) {
    return &self->beg[n].val;
}
size_t lc_cl_parser_get_num_opts(const ClParser *self) {
    return ((uint64_t)self->end - (uint64_t)self->beg) >> 5;
}

void lc_elf_inc_idx4(const void *self, char *it) {
    (void)self;
    *(uint32_t *)(it + 4) += 1U;
}
bool lc_elf_is_zero_14(const void *self, const char *it) {
    (void)self;
    return *(const uint32_t *)(it + 0x14) == 0U;
}

struct SDValPair {
    uint64_t n0; uint32_t r0; uint32_t pad0;
    uint64_t n1; uint32_t r1; uint32_t pad1;
};
SDValPair lc_sd_ret_zero_pair(void) { SDValPair r; r.n0 = 0; r.r0 = 0; r.n1 = 0; r.r1 = 0; return r; }

struct SizeOffRes {
    uint32_t w0; uint32_t p0; uint64_t v0;
    uint32_t w1; uint32_t p1; uint64_t v1;
};
SizeOffRes lc_obj_size_unknown(void) {
    SizeOffRes r;
    r.w0 = 1;
    r.w1 = 1;
    return r;
}

void *lc_bb_get_context(const char *self) {
    return **(void *const *const *)(self + 0x10);
}

char *lc_add_x0_10(char *p) { return p + 0x10; }
char *lc_add_x0_108(char *p) { return p + 0x108; }
char *lc_add_x0_158(char *p) { return p + 0x158; }
char *lc_add_x0_170(char *p) { return p + 0x170; }
char *lc_add_x0_18(char *p) { return p + 0x18; }
char *lc_add_x0_1b0(char *p) { return p + 0x1b0; }
char *lc_add_x0_1b8(char *p) { return p + 0x1b8; }
char *lc_add_x0_1e8(char *p) { return p + 0x1e8; }
char *lc_add_x0_20(char *p) { return p + 0x20; }
char *lc_add_x0_210(char *p) { return p + 0x210; }
char *lc_add_x0_270(char *p) { return p + 0x270; }
char *lc_add_x0_2a0(char *p) { return p + 0x2a0; }
char *lc_add_x0_30(char *p) { return p + 0x30; }
char *lc_add_x0_310(char *p) { return p + 0x310; }
char *lc_add_x0_360(char *p) { return p + 0x360; }
char *lc_add_x0_38(char *p) { return p + 0x38; }
char *lc_add_x0_388(char *p) { return p + 0x388; }
char *lc_add_x0_390(char *p) { return p + 0x390; }
char *lc_add_x0_398(char *p) { return p + 0x398; }
char *lc_add_x0_40(char *p) { return p + 0x40; }
char *lc_add_x0_448(char *p) { return p + 0x448; }
char *lc_add_x0_48(char *p) { return p + 0x48; }
char *lc_add_x0_490(char *p) { return p + 0x490; }
char *lc_add_x0_4d8(char *p) { return p + 0x4d8; }
char *lc_add_x0_538(char *p) { return p + 0x538; }
char *lc_add_x0_58(char *p) { return p + 0x58; }
char *lc_add_x0_638(char *p) { return p + 0x638; }
char *lc_add_x0_68(char *p) { return p + 0x68; }
char *lc_add_x0_78(char *p) { return p + 0x78; }
char *lc_add_x0_8(char *p) { return p + 0x8; }
char *lc_add_x0_80(char *p) { return p + 0x80; }
char *lc_add_x0_a0(char *p) { return p + 0xa0; }
char *lc_add_x0_c0(char *p) { return p + 0xc0; }
char *lc_add_x0_e8(char *p) { return p + 0xe8; }
uint16_t lc_get_ldrh_w0_28(const char *p) { return *(const uint16_t *)(p + 0x28); }
uint16_t lc_get_ldrh_w0_34(const char *p) { return *(const uint16_t *)(p + 0x34); }
uint32_t lc_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t lc_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t lc_const_w0_10000(void) { return (uint32_t)65536LL; }
uint32_t lc_const_w0_13(void) { return (uint32_t)19LL; }
uint32_t lc_const_w0_14(void) { return (uint32_t)20LL; }
uint32_t lc_const_w0_15(void) { return (uint32_t)21LL; }
uint32_t lc_const_w0_1d(void) { return (uint32_t)29LL; }
uint32_t lc_const_w0_2(void) { return (uint32_t)2LL; }
uint32_t lc_const_w0_20(void) { return (uint32_t)32LL; }
uint32_t lc_const_w0_3(void) { return (uint32_t)3LL; }
uint32_t lc_const_w0_4(void) { return (uint32_t)4LL; }
uint32_t lc_const_w0_400(void) { return (uint32_t)1024LL; }
uint32_t lc_const_w0_5(void) { return (uint32_t)5LL; }
uint32_t lc_const_w0_6(void) { return (uint32_t)6LL; }
uint32_t lc_const_w0_7(void) { return (uint32_t)7LL; }
uint32_t lc_const_w0_8(void) { return (uint32_t)8LL; }
uint32_t lc_const_w0_80000(void) { return (uint32_t)524288LL; }
uint32_t lc_const_w0_da(void) { return (uint32_t)218LL; }
uint32_t lc_const_w0_e(void) { return (uint32_t)14LL; }
uint32_t lc_const_w0_f(void) { return (uint32_t)15LL; }
uint32_t lc_const_w0_fff(void) { return (uint32_t)4095LL; }
uint32_t lc_const_w0_m1(void) { return (uint32_t)-1LL; }
uint32_t lc_get_ldr_w0_0(const char *p) { return *(const uint32_t *)(p + 0x0); }
uint32_t lc_get_ldr_w0_14(const char *p) { return *(const uint32_t *)(p + 0x14); }
uint32_t lc_get_ldr_w0_150(const char *p) { return *(const uint32_t *)(p + 0x150); }
uint32_t lc_get_ldr_w0_18(const char *p) { return *(const uint32_t *)(p + 0x18); }
uint32_t lc_get_ldr_w0_20(const char *p) { return *(const uint32_t *)(p + 0x20); }
uint32_t lc_get_ldr_w0_28(const char *p) { return *(const uint32_t *)(p + 0x28); }
uint32_t lc_get_ldr_w0_2c(const char *p) { return *(const uint32_t *)(p + 0x2c); }
uint32_t lc_get_ldr_w0_30(const char *p) { return *(const uint32_t *)(p + 0x30); }
uint32_t lc_get_ldr_w0_34(const char *p) { return *(const uint32_t *)(p + 0x34); }
uint32_t lc_get_ldr_w0_4(const char *p) { return *(const uint32_t *)(p + 0x4); }
uint32_t lc_get_ldr_w0_48(const char *p) { return *(const uint32_t *)(p + 0x48); }
uint32_t lc_get_ldr_w0_68(const char *p) { return *(const uint32_t *)(p + 0x68); }
uint32_t lc_get_ldr_w0_8(const char *p) { return *(const uint32_t *)(p + 0x8); }
uint32_t lc_get_ldr_w0_80(const char *p) { return *(const uint32_t *)(p + 0x80); }
uint32_t lc_get_ldr_w0_c(const char *p) { return *(const uint32_t *)(p + 0xc); }
uint64_t lc_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t lc_get_ldr_x0_0(const char *p) { return *(const uint64_t *)(p + 0x0); }
uint64_t lc_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t lc_get_ldr_x0_108(const char *p) { return *(const uint64_t *)(p + 0x108); }
uint64_t lc_get_ldr_x0_110(const char *p) { return *(const uint64_t *)(p + 0x110); }
uint64_t lc_get_ldr_x0_148(const char *p) { return *(const uint64_t *)(p + 0x148); }
uint64_t lc_get_ldr_x0_168(const char *p) { return *(const uint64_t *)(p + 0x168); }
uint64_t lc_get_ldr_x0_18(const char *p) { return *(const uint64_t *)(p + 0x18); }
uint64_t lc_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t lc_get_ldr_x0_258(const char *p) { return *(const uint64_t *)(p + 0x258); }
uint64_t lc_get_ldr_x0_28(const char *p) { return *(const uint64_t *)(p + 0x28); }
uint64_t lc_get_ldr_x0_30(const char *p) { return *(const uint64_t *)(p + 0x30); }
uint64_t lc_get_ldr_x0_38(const char *p) { return *(const uint64_t *)(p + 0x38); }
uint64_t lc_get_ldr_x0_388(const char *p) { return *(const uint64_t *)(p + 0x388); }
uint64_t lc_get_ldr_x0_40(const char *p) { return *(const uint64_t *)(p + 0x40); }
uint64_t lc_get_ldr_x0_48(const char *p) { return *(const uint64_t *)(p + 0x48); }
uint64_t lc_get_ldr_x0_50(const char *p) { return *(const uint64_t *)(p + 0x50); }
uint64_t lc_get_ldr_x0_58(const char *p) { return *(const uint64_t *)(p + 0x58); }
uint64_t lc_get_ldr_x0_5c70(const char *p) { return *(const uint64_t *)(p + 0x5c70); }
uint64_t lc_get_ldr_x0_70(const char *p) { return *(const uint64_t *)(p + 0x70); }
uint64_t lc_get_ldr_x0_78(const char *p) { return *(const uint64_t *)(p + 0x78); }
uint64_t lc_get_ldr_x0_8(const char *p) { return *(const uint64_t *)(p + 0x8); }
uint64_t lc_get_ldr_x0_80(const char *p) { return *(const uint64_t *)(p + 0x80); }
uint64_t lc_get_ldr_x0_90(const char *p) { return *(const uint64_t *)(p + 0x90); }
uint64_t lc_get_ldr_x0_98(const char *p) { return *(const uint64_t *)(p + 0x98); }
uint64_t lc_get_ldr_x0_a8(const char *p) { return *(const uint64_t *)(p + 0xa8); }
uint64_t lc_get_ldr_x0_b8(const char *p) { return *(const uint64_t *)(p + 0xb8); }
uint64_t lc_get_ldr_x0_e8(const char *p) { return *(const uint64_t *)(p + 0xe8); }
uint64_t lc_id_x0(void *a, uint64_t b) { (void)a; return b; }
uint8_t lc_get_ldrb_w0_1bd(const char *p) { return *(const uint8_t *)(p + 0x1bd); }
uint8_t lc_get_ldrb_w0_1c(const char *p) { return *(const uint8_t *)(p + 0x1c); }
uint8_t lc_get_ldrb_w0_20(const char *p) { return *(const uint8_t *)(p + 0x20); }
uint8_t lc_get_ldrb_w0_2a(const char *p) { return *(const uint8_t *)(p + 0x2a); }
uint8_t lc_get_ldrb_w0_2b(const char *p) { return *(const uint8_t *)(p + 0x2b); }
uint8_t lc_get_ldrb_w0_2c(const char *p) { return *(const uint8_t *)(p + 0x2c); }
uint8_t lc_get_ldrb_w0_3c(const char *p) { return *(const uint8_t *)(p + 0x3c); }
uint8_t lc_get_ldrb_w0_3d(const char *p) { return *(const uint8_t *)(p + 0x3d); }
uint8_t lc_get_ldrb_w0_3e(const char *p) { return *(const uint8_t *)(p + 0x3e); }
uint8_t lc_get_ldrb_w0_430(const char *p) { return *(const uint8_t *)(p + 0x430); }
uint8_t lc_get_ldrb_w0_60(const char *p) { return *(const uint8_t *)(p + 0x60); }
void lc_set_str_w1_0(char *p, uint32_t v) { *(uint32_t *)(p + 0x0) = v; }
void lc_set_str_w1_1b8(char *p, uint32_t v) { *(uint32_t *)(p + 0x1b8) = v; }
void lc_set_str_w1_20(char *p, uint32_t v) { *(uint32_t *)(p + 0x20) = v; }
void lc_set_str_w1_24(char *p, uint32_t v) { *(uint32_t *)(p + 0x24) = v; }
void lc_set_str_w1_4(char *p, uint32_t v) { *(uint32_t *)(p + 0x4) = v; }
void lc_set_str_w1_48(char *p, uint32_t v) { *(uint32_t *)(p + 0x48) = v; }
void lc_set_str_x1_0(char *p, uint64_t v) { *(uint64_t *)(p + 0x0) = v; }
void lc_set_str_x1_128(char *p, uint64_t v) { *(uint64_t *)(p + 0x128) = v; }
void lc_set_str_x1_1c8(char *p, uint64_t v) { *(uint64_t *)(p + 0x1c8) = v; }
void lc_set_str_x1_20(char *p, uint64_t v) { *(uint64_t *)(p + 0x20) = v; }
void lc_set_str_x1_38(char *p, uint64_t v) { *(uint64_t *)(p + 0x38) = v; }
void lc_set_str_x1_388(char *p, uint64_t v) { *(uint64_t *)(p + 0x388) = v; }
void lc_set_str_x1_48(char *p, uint64_t v) { *(uint64_t *)(p + 0x48) = v; }
void lc_set_str_x1_8(char *p, uint64_t v) { *(uint64_t *)(p + 0x8) = v; }
void lc_set_str_x1_e0(char *p, uint64_t v) { *(uint64_t *)(p + 0xe0) = v; }
void lc_set_strb_w1_1bd(char *p, uint8_t v) { *(uint8_t *)(p + 0x1bd) = v; }
void lc_set_strb_w1_3c(char *p, uint8_t v) { *(uint8_t *)(p + 0x3c) = v; }
void lc_set_strb_w1_3d(char *p, uint8_t v) { *(uint8_t *)(p + 0x3d) = v; }
void lc_set_strb_w1_3e(char *p, uint8_t v) { *(uint8_t *)(p + 0x3e) = v; }
void lc_set_strb_w1_9(char *p, uint8_t v) { *(uint8_t *)(p + 0x9) = v; }
void lc_set_strb_w1_d0(char *p, uint8_t v) { *(uint8_t *)(p + 0xd0) = v; }
void lc_zero_str_wzr_0(char *p) { *(uint32_t *)(p + 0x0) = 0; }
void lc_zero_str_xzr_0(char *p) { *(uint64_t *)(p + 0x0) = 0; }
void lc_zero_str_xzr_10(char *p) { *(uint64_t *)(p + 0x10) = 0; }
void lc_zero_str_xzr_128(char *p) { *(uint64_t *)(p + 0x128) = 0; }
void lc_zero_str_xzr_388(char *p) { *(uint64_t *)(p + 0x388) = 0; }
void lc_zero_strb_wzr_5a(char *p) { *(uint8_t *)(p + 0x5a) = 0; }
void lc_zero_strb_wzr_e8(char *p) { *(uint8_t *)(p + 0xe8) = 0; }
}
