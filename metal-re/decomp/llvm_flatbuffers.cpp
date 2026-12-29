/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * libllvm-flatbuffers.dylib (Apple's Metal binary metadata FlatBuffers parser:
 * FNV-1 / FNV-1a 32-bit & 64-bit hashes, EnumDef ReverseLookup/Distance/Min/Max,
 * Parser token & feature checks, and HideAppleInternal).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int64_t = long long;
using size_t = unsigned long;

extern "C" {

struct EnumVal {
    uint8_t pad00[0x88];
    int64_t value; /* +0x88 */
};

struct EnumDef {
    uint8_t pad00[0x94];
    uint8_t isUnion;   /* +0x94 */
    uint8_t pad95[3];
    int baseType;      /* +0x98 */
    uint8_t pad9c[0x34];
    EnumVal **valsBeg; /* +0xd0 */
    EnumVal **valsEnd; /* +0xd8 */
};

EnumVal *fb_enum_reverse_lookup(const EnumDef *self, int64_t val, bool skipUnionNone) {
    size_t skip = (skipUnionNone && self->isUnion) ? 1 : 0;
    EnumVal **it = self->valsBeg + skip;
    EnumVal **end = self->valsEnd;
    for (; it != end; ++it) {
        if ((*it)->value == val)
            return *it;
    }
    return nullptr;
}

uint64_t fb_enum_distance(const EnumDef *self, const EnumVal *a, const EnumVal *b) {
    if (self->baseType == 10 || self->baseType == -3) {
        uint64_t ua = (uint64_t)a->value;
        uint64_t ub = (uint64_t)b->value;
        return (ua > ub) ? (ua - ub) : (ub - ua);
    }
    int64_t sa = a->value;
    int64_t sb = b->value;
    return (uint64_t)((sa > sb) ? (sa - sb) : (sb - sa));
}

EnumVal *fb_enum_min_value(const EnumDef *self) {
    return (self->valsBeg == self->valsEnd) ? nullptr : self->valsBeg[0];
}

EnumVal *fb_enum_max_value(const EnumDef *self) {
    return (self->valsBeg == self->valsEnd) ? nullptr : self->valsEnd[-1];
}

uint32_t fb_hash_fnv1_u32(const char *s) {
    uint32_t h = 0x811c9dc5U;
    for (uint8_t c; (c = (uint8_t)*s) != 0; ++s)
        h = (h * 0x01000193U) ^ c;
    return h;
}

uint32_t fb_hash_fnv1a_u32(const char *s) {
    uint32_t h = 0x811c9dc5U;
    for (uint8_t c; (c = (uint8_t)*s) != 0; ++s)
        h = (h ^ c) * 0x01000193U;
    return h;
}

uint64_t fb_hash_fnv1_u64(const char *s) {
    uint64_t h = 0xcbf29ce484222645ULL;
    for (uint8_t c; (c = (uint8_t)*s) != 0; ++s)
        h = (h * 0x00000100000001b3ULL) ^ (uint64_t)c;
    return h;
}

uint64_t fb_hash_fnv1a_u64(const char *s) {
    uint64_t h = 0xcbf29ce484222645ULL;
    for (uint8_t c; (c = (uint8_t)*s) != 0; ++s)
        h = (h ^ (uint64_t)c) * 0x00000100000001b3ULL;
    return h;
}

struct FBParser {
    uint8_t pad00[0x14];
    int token;          /* +0x14 */
    uint8_t pad18[0x448];
    uint64_t langFlags; /* +0x460 */
};

bool fb_parser_is(const FBParser *self, int tok) {
    return tok == self->token;
}

bool fb_parser_supports_adv_array(const FBParser *self) {
    return (self->langFlags & ~0x5abULL) == 0;
}

bool fb_parser_supports_adv_union(const FBParser *self) {
    uint64_t f = self->langFlags;
    return f != 0 && (f & ~0x1835bULL) == 0;
}

bool fb_hide_apple_internal(void) { return false; }
}
