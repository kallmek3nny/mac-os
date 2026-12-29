/* Instruction-matching C++ decompilation of GPUToolsReplay _DYTraceDecode_*
 * variable-payload Metal trace decoders (sp-0x90) in 26B131-arm64e.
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

void dyv90_0(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x74\x55\x00", 4) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x10, buf + 0x30, 8);
    pos = 0x14ULL;
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    if (err_ctx && __builtin_memcmp(p + aligned, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x5ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off;
            *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyv90_1(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x55\x00", 3) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    pos = 0xcULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    if (err_ctx && __builtin_memcmp(p + aligned, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x5ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off;
            *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyv90_2(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x53\x00", 3) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    pos = 0xcULL;
    *(void **)(out + 0x10) = dy_decode_var(out + 0x10, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    if (err_ctx && __builtin_memcmp(p + aligned, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x5ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off;
            *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
void dyv90_3(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint64_t pos;
    const char *p = buf + 0x24;
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(p, "\x43\x75\x6c\x55\x00", 5) != 0) EMIT_DY_ERR(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x34, 8);
    pos = 0x18ULL;
    *(void **)(out + 0x18) = dy_decode_var(out + 0x18, p, &pos);
    uint64_t aligned = (pos + 3ULL) & ~3ULL;
    if (err_ctx && __builtin_memcmp(p + aligned, "\x74\x00", 2) != 0) EMIT_DY_ERR(err_ctx, dy_msg_ret);
    uint64_t val_off = (aligned + 0x5ULL) & ~3ULL;
    uint64_t end_off = val_off + 0x8ULL;
    *(uint64_t *)(out + 0x8) = *(const uint64_t *)(p + val_off);
    if (out_ext && (flags & 8U)) {
        uint64_t ext_sz = 0ULL;
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = p + end_off;
            *out_ext = ext;
            ext_sz = ((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 8ULL;
        }
        end_off = (val_off + ext_sz + 0xbULL) & ~3ULL;
    }
    if (err_ctx && end_off > len) EMIT_DY_ERR(err_ctx, dy_msg_len);
}
}
