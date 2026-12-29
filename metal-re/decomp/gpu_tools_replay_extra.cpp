/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * GPUToolsReplay.framework (_Block_byref_object_copy_, _CompareU64,
 * GTIntKeyedDictionary::count, GTVMBuffer::{bytes,length},
 * CompareGTMTLGPUAddressResource, GTShaderProfilerStreamData, DataSourceQueue).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

struct Vec3At30 { uint64_t pad[6]; uint64_t a, b, c; };
void gtre_block_byref_copy_30(Vec3At30 *dst, Vec3At30 *src) {
    dst->a = 0; dst->b = 0; dst->c = 0;
    uint64_t a = src->a, b = src->b;
    dst->a = a; dst->b = b;
    dst->c = src->c;
    src->a = 0; src->b = 0; src->c = 0;
}

void gtre_block_byref_copy_28(char *dst, char *src) {
    void *v = *(void **)(src + 0x28);
    *(void **)(dst + 0x28) = v;
    *(void **)(src + 0x28) = nullptr;
}

int gtre_compare_u64(const uint64_t *a, const uint64_t *b) {
    uint64_t x = *a, y = *b;
    if (x == y) return 0;
    return (x < y) ? -1 : 1;
}

uint64_t gtre_deref_8_18(const char *self) { return *(const uint64_t *)(*(const char *const *)(self + 8) + 0x18); }
uint64_t gtre_deref_8_20(const char *self) { return *(const uint64_t *)(*(const char *const *)(self + 8) + 0x20); }

char *gtre_vmbuf_bytes(const char *self) {
    const char *p = *(const char *const *)(self + 8);
    uint64_t base = *(const uint64_t *)(p + 0);
    uint64_t off  = *(const uint64_t *)(p + 0x18);
    return (char *)(off + base);
}

bool gtre_cmp_gpu_addr_lt(const uint64_t *a, const uint64_t *b) { return *a < *b; }

struct Pair64 { uint64_t a, b; };
Pair64 gtre_pair_b0(const char *self) {
    return { *(const uint64_t *)(self + 0xb0), *(const uint64_t *)(self + 0xb8) };
}

void gtre_set_range_b0(char *self, void *sel, uint8_t flag, uint64_t loc, uint64_t len) {
    (void)sel;
    self[0xc0] = flag;
    *(uint64_t *)(self + 0xb0) = loc;
    *(uint64_t *)(self + 0xb8) = len;
}

void gtre_add10_10(char *self) { *(uint64_t *)(self + 0x10) += 10ULL; }
}
