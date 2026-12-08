// SPDX-License-Identifier: MIT
#ifndef NV_SHA256_HPP
#define NV_SHA256_HPP

static_assert(~0u == 0xffffffffu && static_cast<unsigned char>(-1) == 0xffu,
              "SHA-256 requires 32-bit unsigned int and 8-bit bytes");

static constexpr unsigned int NV_SHA256_DIGEST_BYTES = 32u;
static constexpr unsigned int NV_SHA256_MAX_BYTES = 64u * 1024u;

static inline unsigned int nvSha256RotateRight(unsigned int word, unsigned int bits)
{
    return (word >> bits) | (word << (32u - bits));
}

// SHA-256 compression, FIPS 180-4 sections 4.1.2, 4.2.2 and 6.2.2.
static inline void nvSha256Compress(unsigned int (&state)[8], const unsigned char *block)
{
    static constexpr unsigned int rounds[64] = {
        0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
        0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
        0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
        0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
        0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
        0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
        0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
        0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u,
    };

    unsigned int words[64];
    for (unsigned int i = 0; i < 16u; ++i) {
        const unsigned char *p = block + 4u * i;
        words[i] = (static_cast<unsigned int>(p[0]) << 24u) |
                   (static_cast<unsigned int>(p[1]) << 16u) |
                   (static_cast<unsigned int>(p[2]) << 8u) | p[3];
    }
    for (unsigned int i = 16u; i < 64u; ++i) {
        const unsigned int x = words[i - 15u];
        const unsigned int y = words[i - 2u];
        const unsigned int sigma0 = nvSha256RotateRight(x, 7u) ^ nvSha256RotateRight(x, 18u) ^ (x >> 3u);
        const unsigned int sigma1 = nvSha256RotateRight(y, 17u) ^ nvSha256RotateRight(y, 19u) ^ (y >> 10u);
        words[i] = words[i - 16u] + sigma0 + words[i - 7u] + sigma1;
    }

    unsigned int a = state[0], b = state[1], c = state[2], d = state[3];
    unsigned int e = state[4], f = state[5], g = state[6], h = state[7];
    for (unsigned int i = 0; i < 64u; ++i) {
        const unsigned int sum1 = nvSha256RotateRight(e, 6u) ^ nvSha256RotateRight(e, 11u) ^ nvSha256RotateRight(e, 25u);
        const unsigned int choose = (e & f) ^ (~e & g);
        const unsigned int t1 = h + sum1 + choose + rounds[i] + words[i];
        const unsigned int sum0 = nvSha256RotateRight(a, 2u) ^ nvSha256RotateRight(a, 13u) ^ nvSha256RotateRight(a, 22u);
        const unsigned int majority = (a & b) ^ (a & c) ^ (b & c);
        const unsigned int t2 = sum0 + majority;
        h = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
    }
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
    state[5] += f;
    state[6] += g;
    state[7] += h;
}

// Bounded one-shot SHA-256 over a readable byte span, with no allocation or
// platform dependencies. Null is allowed for an empty span. On refusal the
// digest is unchanged.
static inline bool nvSha256(const unsigned char *data, unsigned long long bytes,
                            unsigned char (&digest)[NV_SHA256_DIGEST_BYTES])
{
    if (bytes > NV_SHA256_MAX_BYTES || (!data && bytes))
        return false;

    unsigned int state[8] = {
        0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
        0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u,
    };
    const unsigned int size = static_cast<unsigned int>(bytes);
    unsigned int offset = 0u;
    for (; size - offset >= 64u; offset += 64u)
        nvSha256Compress(state, data + offset);

    // FIPS 180-4 section 5.1.1: pad with one bit, zeros and the bit length.
    unsigned char tail[128] = {};
    const unsigned int remaining = size - offset;
    for (unsigned int i = 0; i < remaining; ++i)
        tail[i] = data[offset + i];
    tail[remaining] = 0x80u;
    const unsigned int paddedBytes = remaining < 56u ? 64u : 128u;
    const unsigned long long bitLength = bytes * 8u;
    for (unsigned int i = 0; i < 8u; ++i)
        tail[paddedBytes - 1u - i] = static_cast<unsigned char>(bitLength >> (8u * i));
    for (unsigned int i = 0; i < paddedBytes; i += 64u)
        nvSha256Compress(state, tail + i);

    for (unsigned int i = 0; i < NV_SHA256_DIGEST_BYTES; ++i)
        digest[i] = static_cast<unsigned char>(state[i / 4u] >> (24u - 8u * (i % 4u)));
    return true;
}

#endif // NV_SHA256_HPP
