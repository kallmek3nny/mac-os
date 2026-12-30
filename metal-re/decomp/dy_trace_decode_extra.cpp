/* Instruction-matching C++ decompilation of remaining GPUToolsReplay
 * _DYTraceDecode_* decoders (void-return var, post-load var, and sscanf-array
 * decoders, sp-0x90) in 26B131-arm64e.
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
extern const char dy_fmt_str[] __attribute__((visibility("hidden")));
void dy_report(uint32_t *ctx, const DYErr *e);
bool dy_check_ext(uint32_t *ctx, uint32_t a1, const char *s, void *a3, uint32_t a4, uint64_t a5, uint32_t a6);
void *dy_decode_var(void *dst, const char *base, uint64_t *pos);
int dy_sscanf(const char *s, const char *fmt, ...);
uint64_t dy_strlen(const char *s);

#define EMIT_DY_ERR(ctx, msg_expr) do { \
    DYErr _e; _e.c0 = *(ctx); _e.c1 = 0x1f5U; \
    *(vec16_a8_t *)&_e.q0 = dy_err_q; \
    _e.msg = (msg_expr); _e.z0 = 0; _e.z1 = 0; \
    dy_report((ctx), &_e); \
} while (0)

void dyx_v_0(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x40\x36\x75\x6c\x75\x6c\x55\x3c\x62\x3e\x75\x6c\x00", 14) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x28, buf + 0x5c, 16);
    __builtin_memcpy(out + 0x38, buf + 0x6c, 8);
    pos = 0x50ULL;
    *(void **)(out + 0x40) = dy_decode_var(out + 0x40, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x48) = *(const uint64_t *)(p + aligned + 0x0);
    uint64_t end_off = aligned + 0x8ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_1(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x53\x00", 3) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    pos = 0xcULL;
    *(void **)(out + 0x8) = dy_decode_var(out + 0x8, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    uint64_t end_off = aligned;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (end_off + ext_sz + 3ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_2(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x53\x40\x32\x75\x6c\x00", 7) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x8) = dy_decode_var(out + 0x8, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(vec16_a8_t *)(out + 0x10) = *(const vec16_a8_t *)(p + aligned + 0x0);
    uint64_t end_off = aligned + 0x10ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x13ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_3(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x53\x55\x3c\x62\x3e\x74\x00", 8) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x8, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0xdULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_4(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x53\x55\x74\x00", 5) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x8, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0xdULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_5(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x53\x75\x6c\x00", 5) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x8, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0xdULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_6(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x53\x75\x6c\x74\x74\x00", 7) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x3);
    *(uint64_t *)(out + 0x28) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0xb, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x10ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_7(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x38, 8);
    pos = 0x1cULL;
    *(void **)(out + 0x8) = dy_decode_var(out + 0x8, p, &pos);
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x30) = *(const uint64_t *)(p + aligned + 0x18);
    *(uint64_t *)(out + 0x38) = *(const uint64_t *)(p + aligned + 0x20);
    uint64_t end_off = aligned + 0x28ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x2bULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_8(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x00", 3) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    pos = 0xcULL;
    *(void **)(out + 0x8) = dy_decode_var(out + 0x8, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    uint64_t end_off = aligned;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (end_off + ext_sz + 3ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_9(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x00", 6) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x8) = dy_decode_var(out + 0x8, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    uint64_t end_off = aligned;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (end_off + ext_sz + 3ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_10(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x40\x31\x37", 8) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x3c, 8);
    pos = 0x20ULL;
    *(void **)(out + 0x8) = dy_decode_var(out + 0x8, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x1a8) = *(const uint64_t *)(p + aligned + 0x198);
    uint64_t end_off = aligned + 0x1a0ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x1a3ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_11(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x55\x3c\x62\x3e\x74\x00", 11) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    pos = 0x14ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x8, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0xdULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_12(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x55\x3c\x62\x3e\x75\x6c\x00", 12) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    pos = 0x14ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x8, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0xdULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_13(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x74\x00", 7) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x8, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0xdULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_14(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x75\x62\x00", 8) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint8_t *)(out + 0x18) = *(const uint8_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x1, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x6ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_15(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x75\x6c\x00", 8) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x8, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0xdULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_16(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x75\x6c\x40\x36\x75\x6c\x75\x6c\x00", 14) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    pos = 0x18ULL;
    *(void **)(out + 0x8) = dy_decode_var(out + 0x8, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x10) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x48) = *(const uint64_t *)(p + aligned + 0x38);
    uint64_t end_off = aligned + 0x40ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x43ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_17(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x75\x6c\x55\x74\x00", 10) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    pos = 0x14ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x3);
    *(uint64_t *)(out + 0x28) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0xb, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x10ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_18(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x75\x6c\x55\x75\x6c\x75\x6c\x00", 13) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    pos = 0x18ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x3);
    *(uint64_t *)(out + 0x28) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x30) = *(const uint64_t *)(p + aligned + 0x8);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x10, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x15ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_19(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x75\x6c\x74\x55\x75\x6c\x75\x6c\x00", 14) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    pos = 0x18ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x3);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x8);
    *(uint64_t *)(out + 0x30) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x38) = *(const uint64_t *)(p + aligned + 0x8);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x10, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x15ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_20(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x75\x6c\x74\x75\x6c\x00", 11) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    pos = 0x14ULL;
    *(void **)(out + 0x8) = dy_decode_var(out + 0x8, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x10) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x8);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x10);
    uint64_t end_off = aligned + 0x18ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x1bULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_21(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x75\x6c\x75\x6c\x00", 10) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    pos = 0x14ULL;
    *(void **)(out + 0x8) = dy_decode_var(out + 0x8, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x10) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x8);
    uint64_t end_off = aligned + 0x10ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x13ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_22(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x75\x6c\x75\x6c\x00", 10) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    pos = 0x14ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x8);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x10, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x15ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_23(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x75\x6c\x75\x6c\x74\x00", 11) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    pos = 0x14ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x8);
    *(uint64_t *)(out + 0x28) = *(const uint64_t *)(p + aligned + 0x10);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x18, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x1dULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_24(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x75\x6c\x75\x6c\x75\x6c\x00", 12) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    pos = 0x14ULL;
    *(void **)(out + 0x8) = dy_decode_var(out + 0x8, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x10) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x8);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x10);
    uint64_t end_off = aligned + 0x18ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x1bULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_25(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x3c\x62\x3e\x75\x6c\x75\x6c\x75\x77\x00", 12) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    pos = 0x14ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x8);
    *(uint64_t *)(out + 0x28) = *(const uint64_t *)(p + aligned + 0x10);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x18, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x1dULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_26(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x40\x32\x75\x6c\x00", 7) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x8) = dy_decode_var(out + 0x8, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(vec16_a8_t *)(out + 0x10) = *(const vec16_a8_t *)(p + aligned + 0x0);
    uint64_t end_off = aligned + 0x10ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x13ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_27(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x55\x00", 4) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    pos = 0xcULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    if (err_ctx && __builtin_memcmp(p + aligned + 0x0, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x5ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_28(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x55\x3c\x62\x3e\x74\x00", 8) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x8, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0xdULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_29(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x55\x69\x00", 5) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint32_t *)(out + 0x20) = *(const uint32_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x4, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x9ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_30(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x55\x75\x6c\x00", 6) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x8, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0xdULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_31(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x74\x00", 4) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    pos = 0xcULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x8, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0xdULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_32(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x74\x74\x74\x00", 6) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2a, 8);
    pos = 0xeULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x8);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x10);
    uint64_t end_off = aligned + 0x18ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x1bULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_33(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x75\x69\x00", 5) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint32_t *)(out + 0x18) = *(const uint32_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x4, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x9ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_34(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x75\x6c\x00", 5) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x8, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0xdULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_35(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x75\x6c\x55\x3c\x62\x3e\x74\x00", 10) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    pos = 0x14ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x3);
    *(uint64_t *)(out + 0x28) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0xb, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x10ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_36(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x75\x6c\x74\x00", 6) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x8);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x10, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x15ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_37(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x75\x6c\x74\x74\x00", 7) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x28) = *(const uint64_t *)(p + aligned + 0x10);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x18, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x1dULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_38(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x75\x6c\x75\x6c\x00", 7) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    pos = 0x10ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x8);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x10, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x15ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_39(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x69\x55\x75\x6c\x00", 6) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x34, 4);
    pos = 0x14ULL;
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x8, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0xdULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_40(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x40\x32\x75\x6c\x55\x00", 8) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 16);
    pos = 0x28ULL;
    *(void **)(out + 0x28) = dy_decode_var(out + 0x28, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    uint64_t end_off = aligned;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (end_off + ext_sz + 3ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_41(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x40\x32\x75\x6c\x74\x75\x6c\x55\x3c\x62\x3e\x00", 14) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x44, 16);
    __builtin_memcpy(out + 0x20, buf + 0x54, 8);
    __builtin_memcpy(out + 0x28, buf + 0x5c, 8);
    pos = 0x40ULL;
    *(void **)(out + 0x30) = dy_decode_var(out + 0x30, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    uint64_t end_off = aligned;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (end_off + ext_sz + 3ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_42(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x55\x00", 4) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x8, buf + 0x30, 8);
    pos = 0x14ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    uint64_t end_off = aligned;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (end_off + ext_sz + 3ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_43(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x55\x3c\x62\x3e\x55\x00", 8) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    pos = 0x18ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    uint64_t end_off = aligned;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (end_off + ext_sz + 3ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_44(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x55\x3c\x62\x3e\x75\x6c\x75\x6c\x00", 11) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    pos = 0x1cULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x8);
    uint64_t end_off = aligned + 0x10ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x13ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_45(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x55\x40\x32\x75\x6c\x00", 8) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    pos = 0x18ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(vec16_a8_t *)(out + 0x18) = *(const vec16_a8_t *)(p + aligned + 0x0);
    uint64_t end_off = aligned + 0x10ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x13ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_46(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x55\x53\x00", 5) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x34, 8);
    pos = 0x18ULL;
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    *(void **)(out + 0x20) = dy_decode_var(out + 0x20, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    if (err_ctx && __builtin_memcmp(p + aligned + 0x0, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x5ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_47(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x55\x74\x00", 5) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x34, 8);
    pos = 0x18ULL;
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x0);
    if (err_ctx && __builtin_memcmp(p + aligned + 0x8, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0xdULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_48(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x55\x74\x40\x32\x75\x6c\x75\x6c\x00", 11) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    pos = 0x1cULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    *(vec16_a8_t *)(out + 0x20) = *(const vec16_a8_t *)(p + aligned + 0x8);
    *(uint64_t *)(out + 0x30) = *(const uint64_t *)(p + aligned + 0x18);
    uint64_t end_off = aligned + 0x20ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x23ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_49(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x55\x74\x74\x00", 6) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    pos = 0x18ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x8);
    uint64_t end_off = aligned + 0x10ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x13ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_50(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x55\x74\x74\x75\x6c\x00", 8) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    pos = 0x18ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x8);
    *(uint64_t *)(out + 0x28) = *(const uint64_t *)(p + aligned + 0x10);
    uint64_t end_off = aligned + 0x18ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x1bULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_51(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x55\x74\x74\x75\x6c\x75\x6c\x00", 10) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    pos = 0x1cULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x8);
    *(uint64_t *)(out + 0x28) = *(const uint64_t *)(p + aligned + 0x10);
    *(uint64_t *)(out + 0x30) = *(const uint64_t *)(p + aligned + 0x18);
    uint64_t end_off = aligned + 0x20ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x23ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_52(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x55\x74\x75\x6c\x00", 7) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    pos = 0x18ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x0);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x8);
    uint64_t end_off = aligned + 0x10ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x13ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_53(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x55\x74\x75\x6c\x55\x00", 8) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    pos = 0x18ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + aligned + 0x3);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + aligned + 0x8);
    uint64_t end_off = aligned + 0x10ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0x13ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_54(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x74\x75\x6c\x55\x00", 7) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 8);
    pos = 0x28ULL;
    *(void **)(out + 0x20) = dy_decode_var(out + 0x20, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    uint64_t end_off = aligned;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (end_off + ext_sz + 3ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_55(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x74\x75\x6c\x55\x55\x00", 8) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 8);
    pos = 0x28ULL;
    *(void **)(out + 0x28) = dy_decode_var(out + 0x28, p, &pos);
    *(void **)(out + 0x30) = dy_decode_var(out + 0x30, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    uint64_t end_off = aligned;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (end_off + ext_sz + 3ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_56(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x75\x6c\x55\x3c\x62\x3e", 8) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x38, 8);
    __builtin_memcpy(out + 0x8, buf + 0x40, 8);
    __builtin_memcpy(out + 0x10, buf + 0x48, 8);
    pos = 0x2cULL;
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    *(void **)(out + 0x20) = dy_decode_var(out + 0x20, p, &pos);
    *(void **)(out + 0x28) = dy_decode_var(out + 0x28, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    *(uint64_t *)(out + 0x30) = *(const uint64_t *)(p + aligned + 0x0);
    uint64_t end_off = aligned + 0x8ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (aligned + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_57(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x75\x77\x55\x55\x00", 7) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    pos = 0x20ULL;
    *(void **)(out + 0x20) = dy_decode_var(out + 0x20, p, &pos);
    *(void **)(out + 0x28) = dy_decode_var(out + 0x28, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    uint64_t end_off = aligned;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (end_off + ext_sz + 3ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_58(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x75\x6c\x55\x3c\x62\x3e\x00", 8) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    pos = 0x18ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    uint64_t end_off = aligned;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (end_off + ext_sz + 3ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_v_59(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x75\x77\x55\x55\x00", 6) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    pos = 0x18ULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    uint64_t end_off = aligned;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (end_off + ext_sz + 3ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_s_0(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t cnt = 0ULL;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    dy_sscanf(p, dy_fmt_str, &cnt);
    uint64_t slen = dy_strlen(p);
    uint64_t base_off = (slen & ~3ULL) + 4ULL;
    *(uint64_t *)(out + 0x0) = *(const uint64_t *)(p + base_off);
    uint64_t arr_off = base_off + 8ULL;
    *(const char **)(out + 0x8) = p + arr_off;
    uint64_t cur = arr_off + (cnt << 0);
    uint64_t end_off = cur + 0x0ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (cur + ext_sz + 0x3ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_s_1(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t cnt = 0ULL;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    dy_sscanf(p, dy_fmt_str, &cnt);
    uint64_t slen = dy_strlen(p);
    uint64_t base_off = (slen & ~3ULL) + 4ULL;
    *(uint64_t *)(out + 0x0) = *(const uint64_t *)(p + base_off);
    uint64_t arr_off = base_off + 8ULL;
    *(const char **)(out + 0x8) = p + arr_off;
    uint64_t cur = arr_off + (cnt << 3);
    *(uint64_t *)(out + 0x10) = *(const uint64_t *)(p + cur + 0x0);
    uint64_t end_off = cur + 0x8ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (cur + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_s_2(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t cnt = 0ULL;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    dy_sscanf(p, dy_fmt_str, &cnt);
    uint64_t slen = dy_strlen(p);
    uint64_t base_off = (slen & ~3ULL) + 4ULL;
    *(uint64_t *)(out + 0x0) = *(const uint64_t *)(p + base_off);
    uint64_t arr_off = base_off + 8ULL;
    *(const char **)(out + 0x8) = p + arr_off;
    uint64_t cur = arr_off + (cnt << 3);
    *(uint64_t *)(out + 0x10) = *(const uint64_t *)(p + cur + 0x0);
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + cur + 0x8);
    uint64_t end_off = cur + 0x10ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (cur + ext_sz + 0x13ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_s_3(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t cnt = 0ULL;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    dy_sscanf(p, dy_fmt_str, &cnt);
    uint64_t slen = dy_strlen(p);
    uint64_t base_off = (slen & ~3ULL) + 4ULL;
    *(uint64_t *)(out + 0x0) = *(const uint64_t *)(p + base_off);
    uint64_t arr_off = base_off + 8ULL;
    *(const char **)(out + 0x8) = p + arr_off;
    uint64_t cur = arr_off + (cnt << 3);
    *(uint64_t *)(out + 0x10) = *(const uint64_t *)(p + cur + 0x0);
    *(uint64_t *)(out + 0x18) = *(const uint64_t *)(p + cur + 0x8);
    *(uint64_t *)(out + 0x20) = *(const uint64_t *)(p + cur + 0x10);
    uint64_t end_off = cur + 0x18ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (cur + ext_sz + 0x1bULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyx_s_4(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t cnt = 0ULL;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    dy_sscanf(p, dy_fmt_str, &cnt);
    uint64_t slen = dy_strlen(p);
    uint64_t base_off = (slen & ~3ULL) + 4ULL;
    *(uint64_t *)(out + 0x0) = *(const uint64_t *)(p + base_off);
    uint64_t arr_off = base_off + 8ULL;
    *(const char **)(out + 0x8) = p + arr_off;
    uint64_t cur = arr_off + (cnt << 3);
    *(vec16_a8_t *)(out + 0x10) = *(const vec16_a8_t *)(p + cur + 0x0);
    uint64_t end_off = cur + 0x10ULL;
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off; *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (cur + ext_sz + 0x13ULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
}
