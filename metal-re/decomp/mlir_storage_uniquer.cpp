/* Instruction-matching C++ decompilation of MLIR StorageUniquer::get<Attr/Type>
 * and replaceImmediateSubElements callbacks (u32, ptr, 2-ptr, checked ptr, u64)
 * in 26B131-arm64e MetalPerformanceShadersGraph.
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char su_tid[] __attribute__((visibility("hidden")));
void *su_get_uniquer(void *ctx);
void *su_get_ctx(void **attr);
void su_init_fn(void) __attribute__((visibility("hidden")));
void su_eq_fn(void) __attribute__((visibility("hidden")));
void su_ctor_fn(void) __attribute__((visibility("hidden")));
struct LR { bool ok; };
LR su_verify_1(void *a0, void *a1, void *a2);
LR su_verify_2(void *a0, void *a1, uint32_t a2);
struct FnRef { void (*cb)(void); void *arg; };
struct CtxPair { void *tid; void *ctx; };
struct CtorCap { void *k; FnRef *f; };
struct EqCap { void *k; };
void *su_get_or_insert(void *uniquer, void *tid, uint32_t hash, void (*eq)(void), EqCap *eq_cap, void (*ctor)(void), CtorCap *ctor_cap);

static inline uint32_t hash_u32_mlir(uint32_t v) {
    uint64_t k = 0x9ddfea08eb382d69ULL;
    uint64_t seed = 0xff51afd7ed558ccdULL;
    uint64_t a = ((uint64_t)v << 3) | 4ULL;
    uint64_t b = (uint64_t)v ^ seed;
    uint64_t x = (a ^ b) * k;
    uint64_t y = (b ^ (x >> 47) ^ x) * k;
    return (uint32_t)((y ^ (y >> 47)) * k);
}

static inline uint32_t hash_ptr_mlir(uint64_t p) {
    uint64_t k = 0x9ddfea08eb382d69ULL;
    uint64_t seed = 0xff51afd7ed558ccdULL;
    uint32_t ph = ((uint32_t)p >> 4) ^ ((uint32_t)p >> 9);
    uint64_t a = (uint64_t)((ph << 3) + 8U);
    uint64_t x = (a ^ seed) * k;
    x ^= (x >> 47);
    uint64_t y = (x ^ seed) * k;
    return (uint32_t)((y ^ (y >> 47)) * k);
}

static inline uint32_t hash_2ptr_mlir(uint64_t p0, uint64_t p1) {
    uint64_t k = 0x9ddfea08eb382d69ULL;
    uint64_t seed = 0xff51afd7ed558ccdULL;
    uint32_t h0 = ((uint32_t)p0 >> 4) ^ ((uint32_t)p0 >> 9);
    uint32_t h1 = ((uint32_t)p1 >> 4) ^ ((uint32_t)p1 >> 9);
    uint64_t t = (uint64_t)(h1 + 16U);
    uint64_t rot = (t >> 16) | (t << 48);
    uint64_t x = ((rot ^ seed) ^ (uint64_t)h0) * k;
    uint64_t y = ((rot ^ (x >> 47)) ^ x) * k;
    uint32_t m = (uint32_t)((y ^ (y >> 47)) * k);
    return m ^ h1;
}

static inline uint32_t hash_u64_mlir(uint64_t v) {
    uint64_t k = 0x9ddfea08eb382d69ULL;
    uint64_t seed = 0xff51afd7ed558ccdULL;
    uint64_t a = (v << 3) + 8ULL;
    uint64_t x = (a ^ seed) * k;
    x ^= (x >> 47);
    uint64_t y = (x ^ seed) * k;
    return (uint32_t)((y ^ (y >> 47)) * k);
}

/* 1. 58i (x37 = 2,146i): Attr::get(ctx, uint32_t) */
void *su_u32_ctx_58(void *ctx, uint32_t flags) {
    FnRef init_ref; uint32_t key; EqCap eq_cap; CtorCap ctor_cap; CtxPair cp;
    void *uq = su_get_uniquer(ctx);
    cp.tid = su_tid; cp.ctx = ctx;
    init_ref.cb = su_init_fn; init_ref.arg = &cp;
    key = flags;
    uint32_t h = hash_u32_mlir(flags);
    ctor_cap.k = &key; eq_cap.k = &key; ctor_cap.f = &init_ref;
    return su_get_or_insert(uq, su_tid, h, su_eq_fn, &eq_cap, su_ctor_fn, &ctor_cap);
}

/* 2. 60i (x38 = 2,280i): function_ref<Attr(Attr, ArrayRef)> u32 attr+8 */
void *su_u32_attr_60(void *unused, char *attr) {
    FnRef init_ref; uint32_t key; EqCap eq_cap; CtorCap ctor_cap; CtxPair cp;
    char *local_attr = attr;
    uint32_t flags = *(const uint32_t *)(attr + 8);
    void *ctx = su_get_ctx((void **)&local_attr);
    void *uq = su_get_uniquer(ctx);
    cp.tid = su_tid; cp.ctx = ctx;
    init_ref.cb = su_init_fn; init_ref.arg = &cp;
    key = flags;
    uint32_t h = hash_u32_mlir(flags);
    ctor_cap.k = &key; eq_cap.k = &key; ctor_cap.f = &init_ref;
    return su_get_or_insert(uq, su_tid, h, su_eq_fn, &eq_cap, su_ctor_fn, &ctor_cap);
}

/* 3. u32 with 1-byte load (attr+8 uint8_t) & u64 variants */
void *su_u8_ctx(void *ctx, uint8_t flags) {
    FnRef init_ref; uint8_t key; EqCap eq_cap; CtorCap ctor_cap; CtxPair cp;
    void *uq = su_get_uniquer(ctx);
    cp.tid = su_tid; cp.ctx = ctx;
    init_ref.cb = su_init_fn; init_ref.arg = &cp;
    key = flags;
    uint32_t h = hash_u32_mlir((uint32_t)flags);
    ctor_cap.k = &key; eq_cap.k = &key; ctor_cap.f = &init_ref;
    return su_get_or_insert(uq, su_tid, h, su_eq_fn, &eq_cap, su_ctor_fn, &ctor_cap);
}

void *su_ptr_ctx(void *ctx, void *val) {
    FnRef init_ref; void *key; EqCap eq_cap; CtorCap ctor_cap; CtxPair cp;
    void *uq = su_get_uniquer(ctx);
    cp.tid = su_tid; cp.ctx = ctx;
    init_ref.cb = su_init_fn; init_ref.arg = &cp;
    key = val;
    uint32_t h = hash_ptr_mlir((uint64_t)val);
    ctor_cap.k = &key; eq_cap.k = &key; ctor_cap.f = &init_ref;
    return su_get_or_insert(uq, su_tid, h, su_eq_fn, &eq_cap, su_ctor_fn, &ctor_cap);
}

/* 4. 64i (x6): getChecked(emitError, ctx, ptr) */
void *su_ptr_checked_64(void *a0, void *a1, void *ctx, void *val) {
    if (!su_verify_1(a0, a1, val).ok) return nullptr;
    FnRef init_ref; void *key; EqCap eq_cap; CtorCap ctor_cap; CtxPair cp;
    void *uq = su_get_uniquer(ctx);
    cp.tid = su_tid; cp.ctx = ctx;
    init_ref.cb = su_init_fn; init_ref.arg = &cp;
    key = val;
    uint32_t h = hash_ptr_mlir((uint64_t)val);
    ctor_cap.k = &key; eq_cap.k = &key; ctor_cap.f = &init_ref;
    return su_get_or_insert(uq, su_tid, h, su_eq_fn, &eq_cap, su_ctor_fn, &ctor_cap);
}

void *su_u32_checked(void *a0, void *a1, void *ctx, uint32_t val) {
    if (!su_verify_2(a0, a1, val).ok) return nullptr;
    FnRef init_ref; uint32_t key; EqCap eq_cap; CtorCap ctor_cap; CtxPair cp;
    void *uq = su_get_uniquer(ctx);
    cp.tid = su_tid; cp.ctx = ctx;
    init_ref.cb = su_init_fn; init_ref.arg = &cp;
    key = val;
    uint32_t h = hash_u32_mlir(val);
    ctor_cap.k = &key; eq_cap.k = &key; ctor_cap.f = &init_ref;
    return su_get_or_insert(uq, su_tid, h, su_eq_fn, &eq_cap, su_ctor_fn, &ctor_cap);
}

/* 5. 66i (x6): CallSiteLoc::get(a, b) / 2-ptr key */
struct PtrPair { void *a; void *b; };
void *su_2ptr_66(void *a, void *b) {
    FnRef init_ref; PtrPair key; EqCap eq_cap; CtorCap ctor_cap; CtxPair cp;
    void *local_a = a;
    void *ctx = su_get_ctx(&local_a);
    void *uq = su_get_uniquer(ctx);
    cp.tid = su_tid; cp.ctx = ctx;
    init_ref.cb = su_init_fn; init_ref.arg = &cp;
    void *la = local_a;
    key.a = la; key.b = b;
    uint32_t h = hash_2ptr_mlir((uint64_t)la, (uint64_t)b);
    ctor_cap.k = &key; eq_cap.k = &key; ctor_cap.f = &init_ref;
    return su_get_or_insert(uq, su_tid, h, su_eq_fn, &eq_cap, su_ctor_fn, &ctor_cap);
}

void *su_2ptr_ctx(void *ctx, void *a, void *b) {
    FnRef init_ref; PtrPair key; EqCap eq_cap; CtorCap ctor_cap; CtxPair cp;
    void *uq = su_get_uniquer(ctx);
    cp.tid = su_tid; cp.ctx = ctx;
    init_ref.cb = su_init_fn; init_ref.arg = &cp;
    key.a = a; key.b = b;
    uint32_t h = hash_2ptr_mlir((uint64_t)a, (uint64_t)b);
    ctor_cap.k = &key; eq_cap.k = &key; ctor_cap.f = &init_ref;
    return su_get_or_insert(uq, su_tid, h, su_eq_fn, &eq_cap, su_ctor_fn, &ctor_cap);
}

void *su_ptr_attr(void *unused, char *attr) {
    FnRef init_ref; void *key; EqCap eq_cap; CtorCap ctor_cap; CtxPair cp;
    char *local_attr = attr;
    void *val = *(void *const *)(attr + 8);
    void *ctx = su_get_ctx((void **)&local_attr);
    void *uq = su_get_uniquer(ctx);
    cp.tid = su_tid; cp.ctx = ctx;
    init_ref.cb = su_init_fn; init_ref.arg = &cp;
    key = val;
    uint32_t h = hash_ptr_mlir((uint64_t)val);
    ctor_cap.k = &key; eq_cap.k = &key; ctor_cap.f = &init_ref;
    return su_get_or_insert(uq, su_tid, h, su_eq_fn, &eq_cap, su_ctor_fn, &ctor_cap);
}

void *su_u64_ctx(void *ctx, uint64_t val) {
    FnRef init_ref; uint64_t key; EqCap eq_cap; CtorCap ctor_cap; CtxPair cp;
    void *uq = su_get_uniquer(ctx);
    cp.tid = su_tid; cp.ctx = ctx;
    init_ref.cb = su_init_fn; init_ref.arg = &cp;
    key = val;
    uint32_t h = hash_u64_mlir(val);
    ctor_cap.k = &key; eq_cap.k = &key; ctor_cap.f = &init_ref;
    return su_get_or_insert(uq, su_tid, h, su_eq_fn, &eq_cap, su_ctor_fn, &ctor_cap);
}
}
