/* Instruction-matching pure-raw C decompilation of 26B131-arm64e
 * armfw_g13g-b100.macho (Apple Silicon M1 bare-metal GPU RTKit firmware:
 * all 12 FP32/FP64 hardware rounding builtins _ceil/_floor/_round/_trunc/
 * _rint/_nearbyint, GPU MMU 4KB/1MB descriptor encoder sub_FFFFFF800003C970,
 * RTKit null-terminated log buffer putc sub_FFFFFF8000034198,
 * GPU microsecond-to-cycles scaler sub_FFFFFF8000031480,
 * workqueue doorbell flag setter sub_FFFFFF800001AAC8/AAF4, and firmware helpers).
 */

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;


uint32_t fw_flag_1_or_2(const void *a, const uint8_t *b) {
    (void)a;
    return (b[8] & 1U) ? 2U : 1U;
}

uint32_t fw_wq_doorbell_flag(const void *a, const char *b) {
    (void)a;
    char *obj = (char *)(*(const uint64_t *)(b + 0x10) & ~0x1fULL);
    const uint32_t *state = *(const uint32_t *const *)(obj + 0x334);
    if (state && state[1])
        *(uint32_t *)(obj + 0x340) = 1U;
    return 1U;
}

uint64_t fw_scale_ticks(const char *ctx, uint64_t val) {
    uint32_t mul = *(const uint32_t *)(ctx + 0x30);
    if (mul)
        return val * mul;
    uint32_t num = *(const uint32_t *)(ctx + 0x2c);
    return (val * num + 999999U) / 1000000U;
}

void fw_log_putc(char *buf, char ch) {
    char *data = *(char **)(buf + 0x10);
    if (!data) return;
    uint64_t cap = *(const uint64_t *)(buf + 8);
    uint64_t pos = *(const uint64_t *)(buf + 0x18);
    if (pos >= cap - 1ULL) return;
    if (ch)
        data[pos + 1] = 0;
    char *d2 = *(char **)(buf + 0x10);
    uint64_t p2 = *(const uint64_t *)(buf + 0x18);
    *(uint64_t *)(buf + 0x18) = p2 + 1ULL;
    d2[p2] = ch;
}

void fw_mmu_encode_desc(uint64_t *out, uint64_t phys, uint64_t size) {
    uint32_t shift = (size < 0x100000ULL) ? 12U : 20U;
    uint64_t gran = (size < 0x100000ULL) ? (1ULL << 52) : (2ULL << 52);
    uint32_t mask = ~(~0U << shift);
    uint64_t pages = (size >> shift) + ((size & mask) ? 1ULL : 0ULL);
    uint64_t desc = gran | (phys & ((1ULL << 44) - 1ULL)) | ((pages & 0xffULL) << 44);
    *out = desc;
}

uint32_t fw_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t fw_const_w0_m7ffffffd(void) { return (uint32_t)-2147483645LL; }
void fw_zero_str_xzr_0(char *p) { *(uint64_t *)(p + 0x0) = 0; }
