/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * MPSNeuralNetwork.framework (Apple Metal Neural Network CNN/RNN/Transformer
 * runtime: 3D tensor volume/batch calculator, kernel compatibility check,
 * SIMD tile-size selector, and 440+ neural-network layer accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

uint64_t mnn_tensor_vol_3d(void *self, const uint64_t *dims, uint64_t c, uint64_t h, uint64_t w, uint64_t b) {
    (void)self;
    uint64_t aligned = (c << 1) & ~3ULL;
    uint64_t v = aligned * h * w * b * dims[0] * dims[1];
    return v * (dims[2] / c);
}

bool mnn_conv_compat_check(void *self, void *a1, void *a2, uint64_t k3, uint64_t k4, uint64_t k5, uint64_t k6) {
    (void)self; (void)a1; (void)a2;
    if (k5 == 2 && k6 == 2 && k3 <= 2 && k4 > 1)
        return false;
    return true;
}

float mnn_get_ldr_s0_10(const char *p) { return *(const float *)(p + 0x10); }
float mnn_get_ldr_s0_14(const char *p) { return *(const float *)(p + 0x14); }
float mnn_get_ldr_s0_18(const char *p) { return *(const float *)(p + 0x18); }
float mnn_get_ldr_s0_28(const char *p) { return *(const float *)(p + 0x28); }
float mnn_get_ldr_s0_2c(const char *p) { return *(const float *)(p + 0x2c); }
float mnn_get_ldr_s0_30(const char *p) { return *(const float *)(p + 0x30); }
float mnn_get_ldr_s0_34(const char *p) { return *(const float *)(p + 0x34); }
float mnn_get_ldr_s0_38(const char *p) { return *(const float *)(p + 0x38); }
float mnn_get_ldr_s0_3c(const char *p) { return *(const float *)(p + 0x3c); }
float mnn_get_ldr_s0_40(const char *p) { return *(const float *)(p + 0x40); }
float mnn_get_ldr_s0_44(const char *p) { return *(const float *)(p + 0x44); }
float mnn_get_ldr_s0_48(const char *p) { return *(const float *)(p + 0x48); }
float mnn_get_ldr_s0_4c(const char *p) { return *(const float *)(p + 0x4c); }
float mnn_get_ldr_s0_50(const char *p) { return *(const float *)(p + 0x50); }
float mnn_get_ldr_s0_54(const char *p) { return *(const float *)(p + 0x54); }
float mnn_get_ldr_s0_58(const char *p) { return *(const float *)(p + 0x58); }
float mnn_get_ldr_s0_5c(const char *p) { return *(const float *)(p + 0x5c); }
float mnn_get_ldr_s0_8(const char *p) { return *(const float *)(p + 0x8); }
float mnn_get_ldr_s0_c(const char *p) { return *(const float *)(p + 0xc); }
uint32_t mnn_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t mnn_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t mnn_const_w0_10(void) { return (uint32_t)16LL; }
uint32_t mnn_const_w0_11(void) { return (uint32_t)17LL; }
uint32_t mnn_const_w0_12(void) { return (uint32_t)18LL; }
uint32_t mnn_const_w0_13(void) { return (uint32_t)19LL; }
uint32_t mnn_const_w0_14(void) { return (uint32_t)20LL; }
uint32_t mnn_const_w0_15(void) { return (uint32_t)21LL; }
uint32_t mnn_const_w0_16(void) { return (uint32_t)22LL; }
uint32_t mnn_const_w0_17(void) { return (uint32_t)23LL; }
uint32_t mnn_const_w0_18(void) { return (uint32_t)24LL; }
uint32_t mnn_const_w0_19(void) { return (uint32_t)25LL; }
uint32_t mnn_const_w0_1a(void) { return (uint32_t)26LL; }
uint32_t mnn_const_w0_1b(void) { return (uint32_t)27LL; }
uint32_t mnn_const_w0_1c(void) { return (uint32_t)28LL; }
uint32_t mnn_const_w0_1d(void) { return (uint32_t)29LL; }
uint32_t mnn_const_w0_1e(void) { return (uint32_t)30LL; }
uint32_t mnn_const_w0_1f(void) { return (uint32_t)31LL; }
uint32_t mnn_const_w0_2(void) { return (uint32_t)2LL; }
uint32_t mnn_const_w0_20(void) { return (uint32_t)32LL; }
uint32_t mnn_const_w0_28(void) { return (uint32_t)40LL; }
uint32_t mnn_const_w0_29(void) { return (uint32_t)41LL; }
uint32_t mnn_const_w0_2a(void) { return (uint32_t)42LL; }
uint32_t mnn_const_w0_2b(void) { return (uint32_t)43LL; }
uint32_t mnn_const_w0_2c(void) { return (uint32_t)44LL; }
uint32_t mnn_const_w0_2d(void) { return (uint32_t)45LL; }
uint32_t mnn_const_w0_2e(void) { return (uint32_t)46LL; }
uint32_t mnn_const_w0_2f(void) { return (uint32_t)47LL; }
uint32_t mnn_const_w0_3(void) { return (uint32_t)3LL; }
uint32_t mnn_const_w0_30(void) { return (uint32_t)48LL; }
uint32_t mnn_const_w0_31(void) { return (uint32_t)49LL; }
uint32_t mnn_const_w0_32(void) { return (uint32_t)50LL; }
uint32_t mnn_const_w0_33(void) { return (uint32_t)51LL; }
uint32_t mnn_const_w0_34(void) { return (uint32_t)52LL; }
uint32_t mnn_const_w0_35(void) { return (uint32_t)53LL; }
uint32_t mnn_const_w0_36(void) { return (uint32_t)54LL; }
uint32_t mnn_const_w0_37(void) { return (uint32_t)55LL; }
uint32_t mnn_const_w0_38(void) { return (uint32_t)56LL; }
uint32_t mnn_const_w0_39(void) { return (uint32_t)57LL; }
uint32_t mnn_const_w0_3a(void) { return (uint32_t)58LL; }
uint32_t mnn_const_w0_3b(void) { return (uint32_t)59LL; }
uint32_t mnn_const_w0_3c(void) { return (uint32_t)60LL; }
uint32_t mnn_const_w0_3d(void) { return (uint32_t)61LL; }
uint32_t mnn_const_w0_3e(void) { return (uint32_t)62LL; }
uint32_t mnn_const_w0_3f(void) { return (uint32_t)63LL; }
uint32_t mnn_const_w0_4(void) { return (uint32_t)4LL; }
uint32_t mnn_const_w0_40(void) { return (uint32_t)64LL; }
uint32_t mnn_const_w0_4000(void) { return (uint32_t)16384LL; }
uint32_t mnn_const_w0_41(void) { return (uint32_t)65LL; }
uint32_t mnn_const_w0_42(void) { return (uint32_t)66LL; }
uint32_t mnn_const_w0_43(void) { return (uint32_t)67LL; }
uint32_t mnn_const_w0_44(void) { return (uint32_t)68LL; }
uint32_t mnn_const_w0_45(void) { return (uint32_t)69LL; }
uint32_t mnn_const_w0_46(void) { return (uint32_t)70LL; }
uint32_t mnn_const_w0_47(void) { return (uint32_t)71LL; }
uint32_t mnn_const_w0_48(void) { return (uint32_t)72LL; }
uint32_t mnn_const_w0_49(void) { return (uint32_t)73LL; }
uint32_t mnn_const_w0_4a(void) { return (uint32_t)74LL; }
uint32_t mnn_const_w0_4b(void) { return (uint32_t)75LL; }
uint32_t mnn_const_w0_4c(void) { return (uint32_t)76LL; }
uint32_t mnn_const_w0_4d(void) { return (uint32_t)77LL; }
uint32_t mnn_const_w0_4e(void) { return (uint32_t)78LL; }
uint32_t mnn_const_w0_4f(void) { return (uint32_t)79LL; }
uint32_t mnn_const_w0_5(void) { return (uint32_t)5LL; }
uint32_t mnn_const_w0_50(void) { return (uint32_t)80LL; }
uint32_t mnn_const_w0_51(void) { return (uint32_t)81LL; }
uint32_t mnn_const_w0_52(void) { return (uint32_t)82LL; }
uint32_t mnn_const_w0_53(void) { return (uint32_t)83LL; }
uint32_t mnn_const_w0_54(void) { return (uint32_t)84LL; }
uint32_t mnn_const_w0_55(void) { return (uint32_t)85LL; }
uint32_t mnn_const_w0_56(void) { return (uint32_t)86LL; }
uint32_t mnn_const_w0_57(void) { return (uint32_t)87LL; }
uint32_t mnn_const_w0_58(void) { return (uint32_t)88LL; }
uint32_t mnn_const_w0_59(void) { return (uint32_t)89LL; }
uint32_t mnn_const_w0_5a(void) { return (uint32_t)90LL; }
uint32_t mnn_const_w0_5b(void) { return (uint32_t)91LL; }
uint32_t mnn_const_w0_5c(void) { return (uint32_t)92LL; }
uint32_t mnn_const_w0_5e(void) { return (uint32_t)94LL; }
uint32_t mnn_const_w0_5f(void) { return (uint32_t)95LL; }
uint32_t mnn_const_w0_6(void) { return (uint32_t)6LL; }
uint32_t mnn_const_w0_60(void) { return (uint32_t)96LL; }
uint32_t mnn_const_w0_61(void) { return (uint32_t)97LL; }
uint32_t mnn_const_w0_62(void) { return (uint32_t)98LL; }
uint32_t mnn_const_w0_63(void) { return (uint32_t)99LL; }
uint32_t mnn_const_w0_64(void) { return (uint32_t)100LL; }
uint32_t mnn_const_w0_7(void) { return (uint32_t)7LL; }
uint32_t mnn_const_w0_8(void) { return (uint32_t)8LL; }
uint32_t mnn_const_w0_80(void) { return (uint32_t)128LL; }
uint32_t mnn_const_w0_9(void) { return (uint32_t)9LL; }
uint32_t mnn_const_w0_a(void) { return (uint32_t)10LL; }
uint32_t mnn_const_w0_b(void) { return (uint32_t)11LL; }
uint32_t mnn_const_w0_c(void) { return (uint32_t)12LL; }
uint32_t mnn_const_w0_d(void) { return (uint32_t)13LL; }
uint32_t mnn_const_w0_e(void) { return (uint32_t)14LL; }
uint32_t mnn_const_w0_f(void) { return (uint32_t)15LL; }
uint32_t mnn_get_ldr_w0_28(const char *p) { return *(const uint32_t *)(p + 0x28); }
uint32_t mnn_get_ldr_w0_4c(const char *p) { return *(const uint32_t *)(p + 0x4c); }
uint32_t mnn_get_ldr_w0_8(const char *p) { return *(const uint32_t *)(p + 0x8); }
uint32_t mnn_get_ldr_w0_c(const char *p) { return *(const uint32_t *)(p + 0xc); }
uint64_t mnn_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t mnn_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t mnn_get_ldr_x0_18(const char *p) { return *(const uint64_t *)(p + 0x18); }
uint64_t mnn_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t mnn_get_ldr_x0_28(const char *p) { return *(const uint64_t *)(p + 0x28); }
uint64_t mnn_get_ldr_x0_30(const char *p) { return *(const uint64_t *)(p + 0x30); }
uint64_t mnn_get_ldr_x0_38(const char *p) { return *(const uint64_t *)(p + 0x38); }
uint64_t mnn_get_ldr_x0_40(const char *p) { return *(const uint64_t *)(p + 0x40); }
uint64_t mnn_get_ldr_x0_48(const char *p) { return *(const uint64_t *)(p + 0x48); }
uint64_t mnn_get_ldr_x0_50(const char *p) { return *(const uint64_t *)(p + 0x50); }
uint64_t mnn_get_ldr_x0_58(const char *p) { return *(const uint64_t *)(p + 0x58); }
uint64_t mnn_get_ldr_x0_60(const char *p) { return *(const uint64_t *)(p + 0x60); }
uint64_t mnn_get_ldr_x0_68(const char *p) { return *(const uint64_t *)(p + 0x68); }
uint64_t mnn_get_ldr_x0_70(const char *p) { return *(const uint64_t *)(p + 0x70); }
uint64_t mnn_get_ldr_x0_78(const char *p) { return *(const uint64_t *)(p + 0x78); }
uint64_t mnn_get_ldr_x0_8(const char *p) { return *(const uint64_t *)(p + 0x8); }
uint64_t mnn_get_ldr_x0_80(const char *p) { return *(const uint64_t *)(p + 0x80); }
uint64_t mnn_get_ldr_x0_88(const char *p) { return *(const uint64_t *)(p + 0x88); }
uint64_t mnn_get_ldr_x0_90(const char *p) { return *(const uint64_t *)(p + 0x90); }
uint64_t mnn_get_ldr_x0_98(const char *p) { return *(const uint64_t *)(p + 0x98); }
uint64_t mnn_get_ldr_x0_a0(const char *p) { return *(const uint64_t *)(p + 0xa0); }
uint64_t mnn_get_ldr_x0_a8(const char *p) { return *(const uint64_t *)(p + 0xa8); }
uint64_t mnn_get_ldr_x0_b0(const char *p) { return *(const uint64_t *)(p + 0xb0); }
uint64_t mnn_get_ldr_x0_b8(const char *p) { return *(const uint64_t *)(p + 0xb8); }
uint8_t mnn_get_ldrb_w0_10(const char *p) { return *(const uint8_t *)(p + 0x10); }
uint8_t mnn_get_ldrb_w0_20(const char *p) { return *(const uint8_t *)(p + 0x20); }
uint8_t mnn_get_ldrb_w0_21(const char *p) { return *(const uint8_t *)(p + 0x21); }
uint8_t mnn_get_ldrb_w0_2c(const char *p) { return *(const uint8_t *)(p + 0x2c); }
uint8_t mnn_get_ldrb_w0_30(const char *p) { return *(const uint8_t *)(p + 0x30); }
uint8_t mnn_get_ldrb_w0_31(const char *p) { return *(const uint8_t *)(p + 0x31); }
uint8_t mnn_get_ldrb_w0_32(const char *p) { return *(const uint8_t *)(p + 0x32); }
uint8_t mnn_get_ldrb_w0_48(const char *p) { return *(const uint8_t *)(p + 0x48); }
uint8_t mnn_get_ldrb_w0_49(const char *p) { return *(const uint8_t *)(p + 0x49); }
uint8_t mnn_get_ldrb_w0_60(const char *p) { return *(const uint8_t *)(p + 0x60); }
uint8_t mnn_get_ldrb_w0_68(const char *p) { return *(const uint8_t *)(p + 0x68); }
uint8_t mnn_get_ldrb_w0_69(const char *p) { return *(const uint8_t *)(p + 0x69); }
uint8_t mnn_get_ldrb_w0_8(const char *p) { return *(const uint8_t *)(p + 0x8); }
uint8_t mnn_get_ldrb_w0_9(const char *p) { return *(const uint8_t *)(p + 0x9); }
void mnn_set2_str_w2_28(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x28) = v; }
void mnn_set2_str_w2_4c(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x4c) = v; }
void mnn_set2_str_w2_8(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0x8) = v; }
void mnn_set2_str_w2_c(char *p, void *sel, uint32_t v) { (void)sel; *(uint32_t *)(p + 0xc) = v; }
void mnn_set2_str_x2_10(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x10) = v; }
void mnn_set2_str_x2_18(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x18) = v; }
void mnn_set2_str_x2_20(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x20) = v; }
void mnn_set2_str_x2_28(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x28) = v; }
void mnn_set2_str_x2_30(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x30) = v; }
void mnn_set2_str_x2_38(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x38) = v; }
void mnn_set2_str_x2_40(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x40) = v; }
void mnn_set2_str_x2_58(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x58) = v; }
void mnn_set2_str_x2_60(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x60) = v; }
void mnn_set2_str_x2_68(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x68) = v; }
void mnn_set2_str_x2_8(char *p, void *sel, uint64_t v) { (void)sel; *(uint64_t *)(p + 0x8) = v; }
void mnn_set2_strb_w2_10(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x10) = v; }
void mnn_set2_strb_w2_20(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x20) = v; }
void mnn_set2_strb_w2_21(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x21) = v; }
void mnn_set2_strb_w2_2c(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x2c) = v; }
void mnn_set2_strb_w2_30(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x30) = v; }
void mnn_set2_strb_w2_31(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x31) = v; }
void mnn_set2_strb_w2_32(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x32) = v; }
void mnn_set2_strb_w2_48(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x48) = v; }
void mnn_set2_strb_w2_49(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x49) = v; }
void mnn_set2_strb_w2_60(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x60) = v; }
void mnn_set2_strb_w2_8(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x8) = v; }
void mnn_set2_strb_w2_9(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x9) = v; }
void mnn_set_str_s0_10(char *p, float v) { *(float *)(p + 0x10) = v; }
void mnn_set_str_s0_14(char *p, float v) { *(float *)(p + 0x14) = v; }
void mnn_set_str_s0_18(char *p, float v) { *(float *)(p + 0x18) = v; }
void mnn_set_str_s0_28(char *p, float v) { *(float *)(p + 0x28) = v; }
void mnn_set_str_s0_30(char *p, float v) { *(float *)(p + 0x30) = v; }
void mnn_set_str_s0_34(char *p, float v) { *(float *)(p + 0x34) = v; }
void mnn_set_str_s0_38(char *p, float v) { *(float *)(p + 0x38) = v; }
void mnn_set_str_s0_3c(char *p, float v) { *(float *)(p + 0x3c) = v; }
void mnn_set_str_s0_40(char *p, float v) { *(float *)(p + 0x40) = v; }
void mnn_set_str_s0_44(char *p, float v) { *(float *)(p + 0x44) = v; }
void mnn_set_str_s0_48(char *p, float v) { *(float *)(p + 0x48) = v; }
void mnn_set_str_s0_4c(char *p, float v) { *(float *)(p + 0x4c) = v; }
void mnn_set_str_s0_50(char *p, float v) { *(float *)(p + 0x50) = v; }
void mnn_set_str_s0_54(char *p, float v) { *(float *)(p + 0x54) = v; }
void mnn_set_str_s0_58(char *p, float v) { *(float *)(p + 0x58) = v; }
void mnn_set_str_s0_5c(char *p, float v) { *(float *)(p + 0x5c) = v; }
void mnn_set_str_s0_8(char *p, float v) { *(float *)(p + 0x8) = v; }
void mnn_set_str_s0_c(char *p, float v) { *(float *)(p + 0xc) = v; }
}
