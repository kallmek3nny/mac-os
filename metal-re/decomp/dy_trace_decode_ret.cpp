/* Instruction-matching C++ decompilation of GPUToolsReplay _DYTraceDecode_*
 * return-value-checked Metal trace decoders (sp-0x70) in 26B131-arm64e.
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using vec16_t = uint64_t __attribute__((vector_size(16)));
using vec16_a8_t = uint64_t __attribute__((vector_size(16), aligned(8)));

extern "C" {
struct DYErr {
    uint32_t c0;
    uint32_t c1;
    uint64_t q0;
    uint64_t q1;
    const char *msg;
    uint64_t z0;
    uint64_t z1;
};
extern const vec16_t dy_err_q __attribute__((visibility("hidden")));
extern const char dy_msg_tag[] __attribute__((visibility("hidden")));
extern const char dy_msg_ret[] __attribute__((visibility("hidden")));
extern const char dy_msg_len[] __attribute__((visibility("hidden")));
extern const char dy_ext_str[] __attribute__((visibility("hidden")));
void dy_report(uint32_t *ctx, const DYErr *e);
bool dy_check_ext(uint32_t *ctx, uint32_t a1, const char *s, void *a3, uint32_t a4, uint64_t a5, uint32_t a6);
void *dy_decode_var(void *dst, const char *base, uint64_t *pos);

#define EMIT_DY_ERR(ctx, msg_expr) do { \
    DYErr _e; _e.c0 = *(ctx); _e.c1 = 0x1f5U; \
    *(vec16_a8_t *)&_e.q0 = dy_err_q; \
    _e.msg = (msg_expr); _e.z0 = 0; _e.z1 = 0; \
    dy_report((ctx), &_e); \
} while (0)

void dyr70_0(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x69\x00", 4) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x10, buf + 0x30, 8);
    __builtin_memcpy(out + 0x18, buf + 0x38, 4);
    if (err_ctx && __builtin_memcmp(buf + 0x3c, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x40, 8);
    uint64_t needed = 0x24ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x48;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_1(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x00", 3) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x10, buf + 0x30, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x38, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    uint64_t needed = 0x20ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x44;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2bULL) & 0xffffffff8ULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_2(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x30, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    uint64_t needed = 0x18ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x3c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x23ULL) & 0xffffffff8ULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_3(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x00", 4) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x8, buf + 0x30, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x38, "\x75\x69\x00", 3) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 4);
    uint64_t needed = 0x1cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x40;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x27ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_4(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x74\x00", 4) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x10, buf + 0x30, 8);
    __builtin_memcpy(out + 0x18, buf + 0x38, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x40, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x44, 8);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffff8ULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_5(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x30, "\x75\x77\x00", 3) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    uint64_t needed = 0x18ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x3c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x23ULL) & 0xffffffff8ULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_6(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x00", 4) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x10, buf + 0x30, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x38, "\x75\x6c\x00", 3) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    uint64_t needed = 0x20ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x44;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2bULL) & 0xffffffff8ULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_7(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x00", 4) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x10, buf + 0x30, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x38, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    uint64_t needed = 0x20ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x44;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2bULL) & 0xffffffff8ULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_8(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x30, "\x75\x69\x00", 3) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x34, 4);
    uint64_t needed = 0x14ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x38;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x1fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_9(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x77\x00", 4) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x8, buf + 0x30, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x38, "\x75\x69\x00", 3) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 4);
    uint64_t needed = 0x1cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x40;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x27ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_10(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x69\x00", 6) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x34, 8);
    __builtin_memcpy(out + 0x18, buf + 0x3c, 4);
    if (err_ctx && __builtin_memcmp(buf + 0x40, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x44, 8);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffff8ULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_11(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x69\x00", 4) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x10, buf + 0x30, 4);
    if (err_ctx && __builtin_memcmp(buf + 0x34, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    uint64_t needed = 0x1cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x40;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x27ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_12(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x69\x75\x77\x00", 6) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x34, 4);
    __builtin_memcpy(out + 0x10, buf + 0x38, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x40, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x44, 8);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffff8ULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_13(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x69\x75\x6c\x00", 6) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x34, 4);
    __builtin_memcpy(out + 0x10, buf + 0x38, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x40, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x44, 8);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffff8ULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_14(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x00", 6) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x34, 8);
    __builtin_memcpy(out + 0x20, buf + 0x3c, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x44, "\x40\x32\x75\x6c\x00", 5) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x4c, 16);
    uint64_t needed = 0x38ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x5c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x43ULL) & 0xffffffff8ULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_15(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x00", 5) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x34, 8);
    __builtin_memcpy(out + 0x18, buf + 0x3c, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x44, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x48, 8);
    uint64_t needed = 0x2cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x50;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x37ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_16(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x77\x00", 6) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x34, 8);
    __builtin_memcpy(out + 0x18, buf + 0x3c, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x44, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x48, 8);
    uint64_t needed = 0x2cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x50;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x37ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_17(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x74\x00", 5) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x34, 8);
    __builtin_memcpy(out + 0x18, buf + 0x3c, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x44, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x48, 8);
    uint64_t needed = 0x2cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x50;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x37ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_18(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x00", 6) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x34, 8);
    __builtin_memcpy(out + 0x18, buf + 0x3c, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x44, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x48, 8);
    uint64_t needed = 0x2cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x50;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x37ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_19(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x77\x75\x77\x00", 6) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x44, "\x75\x69\x00", 3) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x18, buf + 0x48, 4);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffff8ULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_20(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x30, "\x75\x6c\x00", 3) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    uint64_t needed = 0x18ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x3c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x23ULL) & 0xffffffff8ULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_21(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x00", 4) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x20, buf + 0x30, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x38, "\x40\x33\x75\x6c\x00", 5) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x40, 24);
    uint64_t needed = 0x34ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x58;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x3fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyr70_22(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x00", 5) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x34, 8);
    __builtin_memcpy(out + 0x18, buf + 0x3c, 8);
    if (err_ctx && __builtin_memcmp(buf + 0x44, "\x75\x77\x00", 3) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    __builtin_memcpy(out + 0x8, buf + 0x48, 8);
    uint64_t needed = 0x2cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x50;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x37ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
}
