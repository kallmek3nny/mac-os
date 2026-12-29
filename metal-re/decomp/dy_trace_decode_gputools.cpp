/* Instruction-matching C++ decompilation of GPUToolsReplay _DYTraceDecode_*
 * Metal API trace-stream packet decoders (tag-checked struct unpack + optional
 * extended-payload bounds verification) in 26B131-arm64e GPUToolsReplay.
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using vec16_t = uint64_t __attribute__((vector_size(16)));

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
extern const char dy_msg_len[] __attribute__((visibility("hidden")));
extern const char dy_ext_str[] __attribute__((visibility("hidden")));
void dy_report(uint32_t *ctx, const DYErr *e);
bool dy_check_ext(uint32_t *ctx, uint32_t a1, const char *s, void *a3, uint32_t a4, uint64_t a5, uint32_t a6);

static inline void emit_dy_err(uint32_t *ctx, const char *msg) {
    DYErr e;
    e.c0 = *ctx;
    e.c1 = 0x1f5U;
    __builtin_memcpy(&e.q0, &dy_err_q, 16);
    e.msg = msg;
    e.z0 = 0;
    e.z1 = 0;
    dy_report(ctx, &e);
}

void dy_dec_0(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x00", 4) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x10, buf + 0x30, 8);
    uint64_t needed = 0x14ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x38;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x1fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_1(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x40\x34\x6c\x00", 5) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 32);
    uint64_t needed = 0x30ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x54;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x3bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_2(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x74\x74\x74\x74\x74\x00", 8) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 8);
    __builtin_memcpy(out + 0x20, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x28, buf + 0x54, 8);
    __builtin_memcpy(out + 0x30, buf + 0x5c, 8);
    uint64_t needed = 0x40ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x64;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x4bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_3(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x00", 2) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    uint64_t needed = 0xcULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x30;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x17ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_4(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x64\x00", 3) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x8, buf + 0x30, 8);
    uint64_t needed = 0x14ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x38;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x1fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_5(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x40\x34\x64\x64\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 32);
    __builtin_memcpy(out + 0x28, buf + 0x54, 8);
    uint64_t needed = 0x38ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x5c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x43ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_6(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x40\x32\x64\x00", 5) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 16);
    uint64_t needed = 0x20ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x44;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_7(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x69\x00", 4) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x8, buf + 0x30, 4);
    uint64_t needed = 0x10ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x34;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x1bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_8(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x00", 4) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x8, buf + 0x30, 8);
    uint64_t needed = 0x14ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x38;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x1fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_9(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x77\x75\x6c\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    uint64_t needed = 0x20ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x44;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_10(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x77\x75\x6c\x75\x6c\x00", 8) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 8);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_11(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x00", 3) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x8, buf + 0x30, 8);
    uint64_t needed = 0x14ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x38;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x1fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_12(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x77\x00", 5) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    uint64_t needed = 0x20ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x44;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_13(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x77\x75\x73\x00", 7) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 2);
    uint64_t needed = 0x24ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x48;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_14(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x69\x75\x69\x75\x69\x75\x69\x00", 11) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 4);
    __builtin_memcpy(out + 0x14, buf + 0x44, 4);
    __builtin_memcpy(out + 0x18, buf + 0x48, 4);
    __builtin_memcpy(out + 0x1c, buf + 0x4c, 4);
    uint64_t needed = 0x2cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x50;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x37ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_15(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x75\x6c\x00", 8) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 8);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_16(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x74\x00", 4) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x8, buf + 0x30, 8);
    __builtin_memcpy(out + 0x10, buf + 0x38, 8);
    uint64_t needed = 0x1cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x40;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x27ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_17(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x75\x6c\x40\x33\x75\x6c\x74\x75\x6c\x75\x6c\x40\x33\x75\x6c\x00", 22) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x44, 8);
    __builtin_memcpy(out + 0x10, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x54, 8);
    __builtin_memcpy(out + 0x20, buf + 0x5c, 8);
    __builtin_memcpy(out + 0x28, buf + 0x64, 24);
    __builtin_memcpy(out + 0x40, buf + 0x7c, 8);
    __builtin_memcpy(out + 0x48, buf + 0x84, 8);
    __builtin_memcpy(out + 0x50, buf + 0x8c, 8);
    __builtin_memcpy(out + 0x58, buf + 0x94, 24);
    uint64_t needed = 0x88ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0xac;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x93ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_18(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x75\x6c\x40\x33\x75\x6c\x74\x75\x6c\x75\x6c\x40\x33\x75\x6c\x75\x6c\x00", 24) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x44, 8);
    __builtin_memcpy(out + 0x10, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x54, 8);
    __builtin_memcpy(out + 0x20, buf + 0x5c, 8);
    __builtin_memcpy(out + 0x28, buf + 0x64, 24);
    __builtin_memcpy(out + 0x40, buf + 0x7c, 8);
    __builtin_memcpy(out + 0x48, buf + 0x84, 8);
    __builtin_memcpy(out + 0x50, buf + 0x8c, 8);
    __builtin_memcpy(out + 0x58, buf + 0x94, 24);
    __builtin_memcpy(out + 0x70, buf + 0xac, 8);
    uint64_t needed = 0x90ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0xb4;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x9bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_19(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x74\x75\x6c\x75\x6c\x00", 10) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 8);
    uint64_t needed = 0x3cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x60;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x47ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_20(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x40\x33\x75\x6c\x40\x33\x75\x6c\x74\x75\x6c\x75\x6c\x75\x6c\x00", 22) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x44, 8);
    __builtin_memcpy(out + 0x10, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x54, 8);
    __builtin_memcpy(out + 0x20, buf + 0x5c, 24);
    __builtin_memcpy(out + 0x38, buf + 0x74, 24);
    __builtin_memcpy(out + 0x50, buf + 0x8c, 8);
    __builtin_memcpy(out + 0x58, buf + 0x94, 8);
    __builtin_memcpy(out + 0x60, buf + 0x9c, 8);
    __builtin_memcpy(out + 0x68, buf + 0xa4, 8);
    uint64_t needed = 0x88ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0xac;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x93ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_21(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x40\x33\x75\x6c\x40\x33\x75\x6c\x74\x75\x6c\x75\x6c\x75\x6c\x75\x6c\x00", 24) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x44, 8);
    __builtin_memcpy(out + 0x10, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x54, 8);
    __builtin_memcpy(out + 0x20, buf + 0x5c, 24);
    __builtin_memcpy(out + 0x38, buf + 0x74, 24);
    __builtin_memcpy(out + 0x50, buf + 0x8c, 8);
    __builtin_memcpy(out + 0x58, buf + 0x94, 8);
    __builtin_memcpy(out + 0x60, buf + 0x9c, 8);
    __builtin_memcpy(out + 0x68, buf + 0xa4, 8);
    __builtin_memcpy(out + 0x70, buf + 0xac, 8);
    uint64_t needed = 0x90ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0xb4;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x9bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_22(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x40\x33\x75\x6c\x40\x33\x75\x6c\x74\x75\x6c\x75\x6c\x40\x33\x75\x6c\x00", 24) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x44, 8);
    __builtin_memcpy(out + 0x10, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x54, 8);
    __builtin_memcpy(out + 0x20, buf + 0x5c, 24);
    __builtin_memcpy(out + 0x38, buf + 0x74, 24);
    __builtin_memcpy(out + 0x50, buf + 0x8c, 8);
    __builtin_memcpy(out + 0x58, buf + 0x94, 8);
    __builtin_memcpy(out + 0x60, buf + 0x9c, 8);
    __builtin_memcpy(out + 0x68, buf + 0xa4, 24);
    uint64_t needed = 0x98ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0xbc;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0xa3ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_23(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x74\x75\x6c\x75\x6c\x75\x6c\x75\x6c\x00", 16) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x44, 8);
    __builtin_memcpy(out + 0x18, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x20, buf + 0x54, 8);
    __builtin_memcpy(out + 0x28, buf + 0x5c, 8);
    __builtin_memcpy(out + 0x30, buf + 0x64, 8);
    __builtin_memcpy(out + 0x38, buf + 0x6c, 8);
    __builtin_memcpy(out + 0x40, buf + 0x74, 8);
    uint64_t needed = 0x58ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x7c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x63ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_24(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x40\x32\x75\x6c\x74\x75\x6c\x00", 10) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 16);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 8);
    uint64_t needed = 0x3cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x60;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x47ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_25(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x40\x33\x75\x6c\x40\x33\x75\x6c\x00", 10) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 24);
    __builtin_memcpy(out + 0x20, buf + 0x50, 24);
    uint64_t needed = 0x44ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x68;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x4fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_26(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x77\x40\x33\x75\x6c\x00", 8) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 24);
    uint64_t needed = 0x30ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x54;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x3bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_27(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x77\x00", 4) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x8, buf + 0x30, 8);
    uint64_t needed = 0x14ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x38;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x1fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_28(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x40\x32\x75\x6c\x75\x62\x00", 9) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 16);
    __builtin_memcpy(out + 0x20, buf + 0x50, 1);
    uint64_t needed = 0x30ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x54;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x3bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_29(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x00", 7) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 8);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_30(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x40\x32\x75\x6c\x00", 7) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 16);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_31(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    uint64_t needed = 0x20ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x44;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_32(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x00", 5) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    uint64_t needed = 0x20ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x44;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_33(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x40\x33\x75\x6c\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 24);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_34(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x75\x6c\x75\x77\x75\x6c\x00", 12) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 8);
    uint64_t needed = 0x3cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x60;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x47ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_35(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x75\x6c\x75\x77\x75\x6c\x75\x6c\x00", 14) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x44, 8);
    __builtin_memcpy(out + 0x18, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x20, buf + 0x54, 8);
    __builtin_memcpy(out + 0x28, buf + 0x5c, 8);
    __builtin_memcpy(out + 0x30, buf + 0x64, 8);
    uint64_t needed = 0x48ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x6c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x53ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_36(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x75\x77\x75\x6c\x75\x77\x00", 12) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 8);
    uint64_t needed = 0x3cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x60;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x47ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_37(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x40\x33\x75\x6c\x40\x33\x75\x6c\x40\x33\x75\x6c\x00", 14) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 24);
    __builtin_memcpy(out + 0x20, buf + 0x54, 24);
    __builtin_memcpy(out + 0x38, buf + 0x6c, 24);
    uint64_t needed = 0x60ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x84;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x6bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_38(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x77\x40\x33\x75\x6c\x40\x33\x75\x6c\x00", 12) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 24);
    __builtin_memcpy(out + 0x28, buf + 0x58, 24);
    uint64_t needed = 0x4cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x70;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x57ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_39(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x77\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    uint64_t needed = 0x20ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x44;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_40(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x75\x6c\x75\x6c\x00", 10) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    uint64_t needed = 0x34ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x58;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x3fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_41(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x75\x6c\x75\x6c\x75\x6c\x00", 12) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 8);
    uint64_t needed = 0x3cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x60;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x47ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_42(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x66\x66\x66\x66\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 4);
    __builtin_memcpy(out + 0xc, buf + 0x38, 4);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 4);
    __builtin_memcpy(out + 0x14, buf + 0x40, 4);
    uint64_t needed = 0x20ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x44;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_43(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x40\x38\x75\x62\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    uint64_t needed = 0x18ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x3c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x23ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_44(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x66\x66\x66\x00", 5) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 4);
    __builtin_memcpy(out + 0xc, buf + 0x38, 4);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 4);
    uint64_t needed = 0x1cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x40;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x27ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_45(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x66\x66\x00", 4) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x8, buf + 0x30, 4);
    __builtin_memcpy(out + 0xc, buf + 0x34, 4);
    uint64_t needed = 0x14ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x38;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x1fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_46(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x66\x00", 3) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x8, buf + 0x30, 4);
    uint64_t needed = 0x10ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x34;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x1bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_47(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x40\x34\x75\x6c\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 32);
    uint64_t needed = 0x30ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x54;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x3bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_48(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x69\x75\x69\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 4);
    __builtin_memcpy(out + 0xc, buf + 0x38, 4);
    uint64_t needed = 0x18ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x3c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x23ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_49(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x40\x36\x64\x00", 5) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 48);
    uint64_t needed = 0x40ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x64;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x4bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_50(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x77\x75\x77\x75\x77\x75\x6c\x75\x6c\x75\x6c\x00", 14) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x44, 8);
    __builtin_memcpy(out + 0x18, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x20, buf + 0x54, 8);
    __builtin_memcpy(out + 0x28, buf + 0x5c, 8);
    __builtin_memcpy(out + 0x30, buf + 0x64, 8);
    uint64_t needed = 0x48ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x6c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x53ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_51(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x69\x75\x69\x75\x69\x75\x69\x00", 10) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 4);
    __builtin_memcpy(out + 0xc, buf + 0x3c, 4);
    __builtin_memcpy(out + 0x10, buf + 0x40, 4);
    __builtin_memcpy(out + 0x14, buf + 0x44, 4);
    uint64_t needed = 0x24ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x48;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_52(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x69\x00", 3) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x8, buf + 0x30, 4);
    uint64_t needed = 0x10ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x34;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x1bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_53(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x74\x75\x6c\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 8);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_54(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x69\x00", 7) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 4);
    uint64_t needed = 0x24ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x48;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_55(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x74\x75\x6c\x75\x6c\x00", 8) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 8);
    __builtin_memcpy(out + 0x20, buf + 0x4c, 8);
    uint64_t needed = 0x30ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x54;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x3bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_56(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x74\x75\x6c\x00", 8) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 8);
    __builtin_memcpy(out + 0x20, buf + 0x4c, 8);
    uint64_t needed = 0x30ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x54;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x3bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_57(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x40\x33\x75\x6c\x40\x33\x75\x6c\x74\x75\x6c\x75\x6c\x40\x33\x75\x6c\x75\x6c\x00", 26) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x40, 8);
    __builtin_memcpy(out + 0x8, buf + 0x48, 8);
    __builtin_memcpy(out + 0x10, buf + 0x50, 8);
    __builtin_memcpy(out + 0x18, buf + 0x58, 8);
    __builtin_memcpy(out + 0x20, buf + 0x60, 24);
    __builtin_memcpy(out + 0x38, buf + 0x78, 24);
    __builtin_memcpy(out + 0x50, buf + 0x90, 8);
    __builtin_memcpy(out + 0x58, buf + 0x98, 8);
    __builtin_memcpy(out + 0x60, buf + 0xa0, 8);
    __builtin_memcpy(out + 0x68, buf + 0xa8, 24);
    __builtin_memcpy(out + 0x80, buf + 0xc0, 8);
    uint64_t needed = 0xa4ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0xc8;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0xafULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_58(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x40\x32\x75\x6c\x75\x69\x00", 9) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 16);
    __builtin_memcpy(out + 0x20, buf + 0x50, 4);
    uint64_t needed = 0x30ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x54;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x3bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_59(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x40\x36\x75\x6c\x40\x34\x64\x00", 14) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x44, 8);
    __builtin_memcpy(out + 0x18, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x20, buf + 0x54, 48);
    __builtin_memcpy(out + 0x50, buf + 0x84, 32);
    uint64_t needed = 0x80ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0xa4;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x8bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_60(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x40\x36\x75\x6c\x40\x34\x64\x75\x6c\x00", 16) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x44, 8);
    __builtin_memcpy(out + 0x18, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x20, buf + 0x54, 48);
    __builtin_memcpy(out + 0x50, buf + 0x84, 32);
    __builtin_memcpy(out + 0x70, buf + 0xa4, 8);
    uint64_t needed = 0x88ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0xac;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x93ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_61(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x40\x36\x75\x6c\x75\x6c\x75\x6c\x75\x69\x74\x75\x6c\x00", 16) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x44, 48);
    __builtin_memcpy(out + 0x40, buf + 0x74, 8);
    __builtin_memcpy(out + 0x48, buf + 0x7c, 8);
    __builtin_memcpy(out + 0x60, buf + 0x84, 4);
    __builtin_memcpy(out + 0x50, buf + 0x88, 8);
    __builtin_memcpy(out + 0x58, buf + 0x90, 8);
    uint64_t needed = 0x74ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x98;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x7fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_62(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x40\x36\x75\x6c\x75\x6c\x75\x6c\x00", 11) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 48);
    __builtin_memcpy(out + 0x40, buf + 0x70, 8);
    __builtin_memcpy(out + 0x48, buf + 0x78, 8);
    uint64_t needed = 0x5cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x80;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x67ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_63(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x77\x75\x77\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    uint64_t needed = 0x20ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x44;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_64(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x40\x32\x75\x6c\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 16);
    uint64_t needed = 0x20ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x44;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_65(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x74\x40\x34\x64\x75\x6c\x00", 10) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 32);
    __builtin_memcpy(out + 0x38, buf + 0x68, 8);
    uint64_t needed = 0x4cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x70;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x57ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_66(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x75\x6c\x00", 9) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    uint64_t needed = 0x34ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x58;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x3fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_67(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x77\x75\x77\x00", 7) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 8);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_68(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x77\x75\x69\x00", 7) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 4);
    uint64_t needed = 0x24ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x48;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x2fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_69(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x64\x00", 4) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x28, 8);
    __builtin_memcpy(out + 0x8, buf + 0x30, 8);
    __builtin_memcpy(out + 0x10, buf + 0x38, 8);
    uint64_t needed = 0x1cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x40;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x27ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_70(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x40\x33\x75\x6c\x00", 9) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 24);
    uint64_t needed = 0x3cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x60;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x47ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_71(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x66\x66\x75\x6c\x00", 7) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x18, buf + 0x3c, 4);
    __builtin_memcpy(out + 0x1c, buf + 0x40, 4);
    __builtin_memcpy(out + 0x10, buf + 0x44, 8);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_72(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x40\x36\x75\x6c\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 48);
    uint64_t needed = 0x40ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x64;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x4bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_73(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x74\x75\x6c\x00", 10) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 8);
    uint64_t needed = 0x3cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x60;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x47ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_74(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x75\x6c\x74\x75\x6c\x74\x75\x6c\x75\x6c\x75\x6c\x74\x75\x6c\x75\x6c\x00", 23) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x44, 8);
    __builtin_memcpy(out + 0x10, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x54, 8);
    __builtin_memcpy(out + 0x20, buf + 0x5c, 8);
    __builtin_memcpy(out + 0x28, buf + 0x64, 8);
    __builtin_memcpy(out + 0x30, buf + 0x6c, 8);
    __builtin_memcpy(out + 0x38, buf + 0x74, 8);
    __builtin_memcpy(out + 0x40, buf + 0x7c, 8);
    __builtin_memcpy(out + 0x48, buf + 0x84, 8);
    __builtin_memcpy(out + 0x50, buf + 0x8c, 8);
    __builtin_memcpy(out + 0x58, buf + 0x94, 8);
    __builtin_memcpy(out + 0x60, buf + 0x9c, 8);
    uint64_t needed = 0x80ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0xa4;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x8bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_75(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x75\x6c\x74\x75\x6c\x75\x6c\x6c\x75\x6c\x00", 16) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x44, 8);
    __builtin_memcpy(out + 0x18, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x20, buf + 0x54, 8);
    __builtin_memcpy(out + 0x28, buf + 0x5c, 8);
    __builtin_memcpy(out + 0x30, buf + 0x64, 8);
    __builtin_memcpy(out + 0x38, buf + 0x6c, 8);
    __builtin_memcpy(out + 0x40, buf + 0x74, 8);
    uint64_t needed = 0x58ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x7c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x63ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_76(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x75\x6c\x74\x75\x6c\x75\x6c\x75\x6c\x74\x75\x6c\x75\x6c\x00", 20) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x38, 8);
    __builtin_memcpy(out + 0x8, buf + 0x40, 8);
    __builtin_memcpy(out + 0x10, buf + 0x48, 8);
    __builtin_memcpy(out + 0x18, buf + 0x50, 8);
    __builtin_memcpy(out + 0x20, buf + 0x58, 8);
    __builtin_memcpy(out + 0x28, buf + 0x60, 8);
    __builtin_memcpy(out + 0x30, buf + 0x68, 8);
    __builtin_memcpy(out + 0x38, buf + 0x70, 8);
    __builtin_memcpy(out + 0x40, buf + 0x78, 8);
    __builtin_memcpy(out + 0x48, buf + 0x80, 8);
    __builtin_memcpy(out + 0x50, buf + 0x88, 8);
    uint64_t needed = 0x6cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x90;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x77ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_77(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x40\x32\x75\x6c\x00", 8) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 16);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_78(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x40\x33\x75\x6c\x40\x36\x75\x6c\x00", 10) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 24);
    __builtin_memcpy(out + 0x20, buf + 0x50, 48);
    uint64_t needed = 0x5cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x80;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x67ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_79(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x40\x33\x75\x6c\x40\x36\x75\x6c\x75\x69\x00", 12) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 24);
    __builtin_memcpy(out + 0x20, buf + 0x50, 48);
    __builtin_memcpy(out + 0x50, buf + 0x80, 4);
    uint64_t needed = 0x60ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x84;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x6bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_80(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x74\x75\x6c\x74\x75\x6c\x74\x75\x6c\x00", 13) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x44, 8);
    __builtin_memcpy(out + 0x18, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x20, buf + 0x54, 8);
    __builtin_memcpy(out + 0x28, buf + 0x5c, 8);
    __builtin_memcpy(out + 0x30, buf + 0x64, 8);
    __builtin_memcpy(out + 0x38, buf + 0x6c, 8);
    uint64_t needed = 0x50ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x74;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x5bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_81(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x75\x6c\x74\x75\x6c\x74\x75\x6c\x75\x6c\x75\x6c\x00", 18) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x38, 8);
    __builtin_memcpy(out + 0x8, buf + 0x40, 8);
    __builtin_memcpy(out + 0x10, buf + 0x48, 8);
    __builtin_memcpy(out + 0x18, buf + 0x50, 8);
    __builtin_memcpy(out + 0x20, buf + 0x58, 8);
    __builtin_memcpy(out + 0x28, buf + 0x60, 8);
    __builtin_memcpy(out + 0x30, buf + 0x68, 8);
    __builtin_memcpy(out + 0x38, buf + 0x70, 8);
    __builtin_memcpy(out + 0x40, buf + 0x78, 8);
    __builtin_memcpy(out + 0x48, buf + 0x80, 8);
    uint64_t needed = 0x64ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x88;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x6fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_82(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x75\x6c\x74\x75\x6c\x00", 11) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 8);
    uint64_t needed = 0x3cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x60;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x47ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_83(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x75\x6c\x74\x75\x6c\x75\x6c\x00", 13) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x44, 8);
    __builtin_memcpy(out + 0x18, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x20, buf + 0x54, 8);
    __builtin_memcpy(out + 0x28, buf + 0x5c, 8);
    __builtin_memcpy(out + 0x30, buf + 0x64, 8);
    uint64_t needed = 0x48ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x6c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x53ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_84(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x74\x75\x6c\x74\x75\x6c\x00", 12) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 8);
    __builtin_memcpy(out + 0x30, buf + 0x60, 8);
    uint64_t needed = 0x44ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x68;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x4fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_85(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x40\x33\x75\x6c\x40\x33\x75\x6c\x00", 13) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x44, 8);
    __builtin_memcpy(out + 0x18, buf + 0x4c, 24);
    __builtin_memcpy(out + 0x30, buf + 0x64, 24);
    uint64_t needed = 0x58ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x7c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x63ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_86(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x74\x75\x6c\x74\x75\x6c\x00", 10) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 8);
    uint64_t needed = 0x3cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x60;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x47ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_87(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x75\x6c\x75\x6c\x74\x75\x6c\x75\x6c\x75\x6c\x00", 15) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x44, 8);
    __builtin_memcpy(out + 0x18, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x20, buf + 0x54, 8);
    __builtin_memcpy(out + 0x28, buf + 0x5c, 8);
    __builtin_memcpy(out + 0x30, buf + 0x64, 8);
    __builtin_memcpy(out + 0x38, buf + 0x6c, 8);
    uint64_t needed = 0x50ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x74;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x5bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_88(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x6c\x74\x75\x6c\x00", 7) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 8);
    uint64_t needed = 0x28ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x4c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x33ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_89(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x75\x6c\x75\x6c\x00", 11) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 8);
    uint64_t needed = 0x3cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x60;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x47ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_90(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x75\x6c\x75\x69\x75\x6c\x00", 13) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x44, 8);
    __builtin_memcpy(out + 0x18, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x20, buf + 0x54, 8);
    __builtin_memcpy(out + 0x30, buf + 0x5c, 4);
    __builtin_memcpy(out + 0x28, buf + 0x60, 8);
    uint64_t needed = 0x44ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x68;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x4fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_91(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x75\x6c\x75\x69\x00", 11) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 4);
    uint64_t needed = 0x38ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x5c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x43ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_92(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x75\x69\x75\x6c\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x34, 4);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    uint64_t needed = 0x1cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x40;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x27ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_93(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x75\x6c\x74\x75\x6c\x75\x6c\x00", 12) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 8);
    __builtin_memcpy(out + 0x30, buf + 0x60, 8);
    uint64_t needed = 0x44ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x68;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x4fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_94(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x75\x6c\x40\x36\x75\x6c\x75\x6c\x75\x6c\x00", 13) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x34, 8);
    __builtin_memcpy(out + 0x8, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x10, buf + 0x44, 8);
    __builtin_memcpy(out + 0x18, buf + 0x4c, 48);
    __builtin_memcpy(out + 0x48, buf + 0x7c, 8);
    __builtin_memcpy(out + 0x50, buf + 0x84, 8);
    uint64_t needed = 0x68ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x8c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x73ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_95(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x74\x74\x75\x6c\x00", 7) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 8);
    __builtin_memcpy(out + 0x20, buf + 0x4c, 8);
    uint64_t needed = 0x30ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x54;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x3bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_96(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x74\x74\x74\x74\x75\x6c\x00", 9) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 8);
    __builtin_memcpy(out + 0x30, buf + 0x60, 8);
    uint64_t needed = 0x44ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x68;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x4fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_97(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x74\x74\x75\x6c\x74\x74\x75\x6c\x00", 11) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 8);
    __builtin_memcpy(out + 0x30, buf + 0x60, 8);
    __builtin_memcpy(out + 0x38, buf + 0x68, 8);
    uint64_t needed = 0x4cULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x70;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x57ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_98(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x74\x74\x74\x75\x6c\x00", 8) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 8);
    __builtin_memcpy(out + 0x10, buf + 0x3c, 8);
    __builtin_memcpy(out + 0x18, buf + 0x44, 8);
    __builtin_memcpy(out + 0x20, buf + 0x4c, 8);
    __builtin_memcpy(out + 0x28, buf + 0x54, 8);
    uint64_t needed = 0x38ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x5c;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x43ULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_99(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x74\x74\x74\x75\x6c\x74\x75\x6c\x00", 10) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x30, 8);
    __builtin_memcpy(out + 0x8, buf + 0x38, 8);
    __builtin_memcpy(out + 0x10, buf + 0x40, 8);
    __builtin_memcpy(out + 0x18, buf + 0x48, 8);
    __builtin_memcpy(out + 0x20, buf + 0x50, 8);
    __builtin_memcpy(out + 0x28, buf + 0x58, 8);
    __builtin_memcpy(out + 0x30, buf + 0x60, 8);
    uint64_t needed = 0x44ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x68;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x4fULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
void dy_dec_100(char *out, const char *buf, uint64_t len, const char **out_ext, uint32_t *err_ctx) {
    uint32_t flags = *(const uint32_t *)(buf + 0x20);
    if (err_ctx && __builtin_memcmp(buf + 0x24, "\x43\x40\x31\x36\x66\x00", 6) != 0) emit_dy_err(err_ctx, dy_msg_tag);
    __builtin_memcpy(out + 0x0, buf + 0x2c, 8);
    __builtin_memcpy(out + 0x8, buf + 0x34, 64);
    uint64_t needed = 0x50ULL;
    if (out_ext && (flags & 8U)) {
        if (!dy_check_ext(err_ctx, 1U, dy_ext_str, nullptr, 0U, 0ULL, 0x1f4U)) {
            const char *ext = buf + 0x74;
            needed = (((*(const uint64_t *)ext & 0xffffffffULL) << 3) + 0x5bULL) & 0xffffffffcULL;
            *out_ext = ext;
        }
    }
    if (err_ctx && needed > len) emit_dy_err(err_ctx, dy_msg_len);
}
}
