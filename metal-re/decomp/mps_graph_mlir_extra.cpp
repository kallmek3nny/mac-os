/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * MetalPerformanceShadersGraph.framework (mlir::RegisteredOperationName 36B
 * copyProperties, mlir::StorageUniquer 12B key comparator,
 * mlir::CallOpInterface::setCallee, mlir::DialectRegistry::addExtension PAC braaz,
 * mlir::LoopLikeOpInterface, llvm::concat_iterator, set_ptr_trail::undo,
 * union_find::undo, OpFoldResult equality, and Swift "MPSGraph" literal).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

struct S36 { uint64_t w[4]; uint32_t tail; };
void mge_copy_props_36(void *self, S36 *dst, const S36 *src) { (void)self; *dst = *src; }

struct LoopOpt { uint8_t a; uint8_t pad[0x3f]; uint8_t b; uint8_t pad2[7]; };
LoopOpt mge_loop_like_none(void) {
    LoopOpt r;
    r.a = 0;
    r.b = 0;
    return r;
}

void mge_set_flag_c0(const char *self) {
    char *p = *(char *const *)(self + 8);
    p[0xc0] = 1;
}

struct Key12 { uint64_t a; uint32_t b; };
bool mge_storage_uniquer_cmp12(const Key12 *const *ctx, const char *stor) {
    const Key12 *k = *ctx;
    return *(const uint64_t *)(stor + 0x18) == k->a && *(const uint32_t *)(stor + 0x20) == k->b;
}

bool mge_cmp_x1_x2(void *self, uint64_t a, uint64_t b) { (void)self; return a == b; }
void mge_set_ptr_trail_undo(const char *self) { *(void **)(*(char *const *)(self + 8)) = nullptr; }

struct SwiftStr { uint64_t lo; uint64_t hi; };
SwiftStr mge_str_mpsgraph(void) { return { 0x687061724753504dULL, 0xe800000000000000ULL }; }

void *mge_concat_it_0(const uint64_t *self) { return (self[0] == self[2]) ? nullptr : (void *)self[0]; }
void *mge_concat_it_1(const uint64_t *self) { return (self[1] == self[3]) ? nullptr : (void *)self[1]; }

void mge_call_op_set_callee(void *self, char *op, void *val) {
    (void)self;
    char *base = op + 0x40;
    size_t off = (((*(const uint32_t *)(op + 0x2c) >> 19) & 0x10U) | 8U);
    *(void **)(base + off) = val;
}

void mge_dialect_ext_tramp(const char *self, void *a, void *b) {
    using Fn = void (*)(void *, void *);
    Fn fn = *(const Fn *)(self + 0x48);
    fn(a, b);
}
}
