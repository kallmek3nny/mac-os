/* Instruction-matching decompilation of 26B131-arm64e AGXGPURawCounter.dylib
 * (Apple Silicon AGX hardware performance counter driver across all 11 GPU
 * generations G10/G11/G12/G13(M1)/G14(M2)/G14X/G15/G16/HAL200(M3)/HAL300(M4-M5)/HAL400(M6):
 * sample header parsers & magic token validators, ring buffer state arithmetic,
 * SourceImpl/SourceAPSImpl configuration & post-processing, and StackAllocator).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {
void *memcpy(void *dst, const void *src, size_t n);
size_t strlen(const char *s);
int strcmp(const char *a, const char *b);
void bzero(void *p, size_t n);
void free(void *p);
void *malloc_type_malloc(size_t sz, uint64_t type_id);
int malloc_type_posix_memalign(void **memptr, size_t align, size_t sz, uint32_t type_id);
void operator_delete_typed(void *p, uint64_t type_id);
void agx_rb_invalidate_cache(void *hdr, uint32_t len);
void objc_release(void *obj);
void *objc_retain(void *obj);
[[noreturn]] void agx_throw_bad_optional_access_impl(const char *msg);
long CFArrayGetCount(const void *arr);
void CFArrayApplyFunction(const void *arr, long loc, long len, void *applier, void *ctx);

__attribute__((visibility("hidden"))) extern void *g_agxGrcInstance;
__attribute__((visibility("hidden"))) extern uint64_t g_parserStateG11;
__attribute__((visibility("hidden"))) extern uint64_t g_parserStateG12;
__attribute__((visibility("hidden"))) extern uint64_t g_parserStateG13;
__attribute__((visibility("hidden"))) extern uint64_t g_parserStateG14;
__attribute__((visibility("hidden"))) extern uint64_t g_parserStateG14X;
__attribute__((visibility("hidden"))) extern uint64_t g_parserStateG15;
__attribute__((visibility("hidden"))) extern uint64_t g_parserStateG16;
__attribute__((visibility("hidden"))) extern uint64_t g_parserStateHAL200;
__attribute__((visibility("hidden"))) extern uint64_t g_parserStateHAL300;
__attribute__((visibility("hidden"))) extern uint64_t g_parserStateHAL400;

/* ==================== AGXGPURawCounter singleton & buffer constraints ==================== */
void *agx_grc_instance(void) {
    return g_agxGrcInstance;
}

uint32_t agx_grc_source_buf_min_size(const void *self) {
    (void)self;
    return 0x8000;
}

uint32_t agx_grc_source_buf_size_align(const void *self) {
    (void)self;
    return 0x4000;
}

/* ==================== RingBufferImpl ==================== */
struct RingBufHeader {
    void *base;       /* +0x00 */
    uint32_t startOff;/* +0x08 */
    uint32_t pad0c;
    uint64_t pad10;
    uint32_t size;    /* +0x18 */
    uint32_t pad1c;
    uint64_t readPtr; /* +0x20 */
    uint64_t pad28;
    uint64_t writePtr;/* +0x30 */
};

struct RingBufImpl {
    void *vptr;
    uint64_t f08;
    uint64_t f10;
    RingBufHeader *hdr; /* +0x18 */
};

void *agx_rb_base(const RingBufImpl *self) {
    return self->hdr->base;
}

uint32_t agx_rb_size(const RingBufImpl *self) {
    return self->hdr->size;
}

bool agx_rb_state(const RingBufImpl *self, uint32_t *outOffset, uint32_t *outSize) {
    agx_rb_invalidate_cache(self->hdr, 0x40);
    RingBufHeader *h = self->hdr;
    *outOffset = (uint32_t)h->readPtr - h->startOff;
    uint64_t sz = h->size;
    uint64_t diff = (h->writePtr + sz) - h->readPtr;
    *outSize = (uint32_t)(diff % sz);
    return true;
}

/* ==================== StackAllocator ==================== */
struct StackAllocator {
    uint8_t initialized; /* +0x00 */
    uint8_t pad1[3];
    uint32_t align;      /* +0x04 */
    void *buf;           /* +0x08 */
    uint64_t capacity;   /* +0x10 */
    uint64_t used;       /* +0x18 */
};

void agx_stack_alloc_init(StackAllocator *self, uint64_t size, uint32_t unused) {
    (void)unused;
    self->initialized = 1;
    self->align = 8;
    uint64_t aligned = (size + 7) & 0x1fffffff8ULL;
    self->capacity = aligned;
    self->used = 0;
    malloc_type_posix_memalign(&self->buf, 8, aligned, 0xa8f00397U);
    bzero(self->buf, self->capacity);
}

/* ==================== SourceImpl ==================== */
struct AGXDeviceInfo {
    uint8_t pad0[0x18];
    char devName[0x44]; /* +0x18 */
    uint32_t gpuGen;    /* +0x5c */
    uint32_t subRev;    /* +0x60 */
    uint32_t pad64;
    uint32_t revMask;   /* +0x68 */
    uint32_t pad6c;
    void *obj70;        /* +0x70 */
    uint8_t pad78[0x2ac - 0x78];
    uint32_t postProcMinSize; /* +0x2ac */
    bool sampling;      /* +0x2b0 */
};

struct SourceExtra {
    uint8_t pad0[0x38];
    uint32_t flagMode;  /* +0x38 */
};

struct SourceImpl {
    void *vptr;
    AGXDeviceInfo *owner;      /* +0x08 */
    const char *name;          /* +0x10 */
    uint32_t nameLen;          /* +0x18 */
    uint32_t pad1c;
    uint32_t sourceType;       /* +0x20 */
    uint32_t capsMask;         /* +0x24 */
    uint8_t pad28[0x1854 - 0x28];
    uint8_t enabled;           /* +0x1854 */
    uint8_t pad1855[3];
    uint32_t kernelCfgWord;    /* +0x1858 */
    uint32_t triggers;         /* +0x185c */
    uint32_t flags;            /* +0x1860 */
    uint32_t pad1864;
    uint64_t counterCount;     /* +0x1868 */
    uint64_t bufferSize;       /* +0x1870 */
    uint8_t pad1878[0x18];
    uint32_t ringBufferNum;    /* +0x1890 */
    uint32_t pad1894;
    SourceExtra *extra;        /* +0x1898 */
    uint8_t pad18a0[0x40];
    uint8_t kernelCfgByte;     /* +0x18e0 */
};

AGXDeviceInfo *agx_src_owner(const SourceImpl *self) {
    return self->owner;
}

uint32_t agx_src_get_source_type(const SourceImpl *self) {
    return self->sourceType;
}

char *agx_src_copy_name(const SourceImpl *self) {
    char *dst = (char *)malloc_type_malloc((uint32_t)(self->nameLen + 1), 0x0100004077774924ULL);
    return (char *)memcpy(dst, self->name, (uint32_t)(self->nameLen + 1));
}

bool agx_src_set_enabled(SourceImpl *self, bool en) {
    if (en) {
        if (!self->counterCount || !self->triggers) {
            self->enabled = 0;
            return false;
        }
    } else {
        self->triggers &= 0x7fffffffU;
    }
    self->enabled = en;
    return true;
}

bool agx_src_is_enabled(const SourceImpl *self) {
    return self->enabled != 0;
}

int agx_src_add_counter_cmp(void *blk, const char *key, const char *const *elem) {
    (void)blk;
    return strcmp(key, *elem);
}

bool agx_src_add_event_select_list(const void *self) {
    (void)self;
    return false;
}

uint32_t agx_src_get_event_selects_max(const void *self) {
    (void)self;
    return ~0U;
}

uint32_t agx_src_available_triggers(const SourceImpl *self) {
    uint32_t caps = self->capsMask;
    uint32_t mask = 7;
    if (caps & 0x5eU) {
        if (self->owner->gpuGen > 0xcU)
            mask = 0xf;
    }
    if (caps & 0x18U)
        mask &= ~2U;
    return mask;
}

uint32_t agx_src_triggers(const SourceImpl *self) {
    return self->triggers;
}

uint32_t agx_src_available_flags(const SourceImpl *self) {
    return self->extra->flagMode ? 0x27U : 1U;
}

uint32_t agx_src_flags(const SourceImpl *self) {
    return self->flags;
}

uint64_t agx_src_buffer_size(const SourceImpl *self) {
    return self->bufferSize;
}

uint32_t agx_src_ring_buffer_num(const SourceImpl *self) {
    return self->ringBufferNum;
}

uint8_t agx_generate_sample_type(uint64_t headerWord, uint8_t *outFlag) {
    if ((~headerWord & 0xc000ULL) == 0) {
        return (headerWord & 0xfULL) ? 0xe : 6;
    }
    uint32_t lo = (uint32_t)(headerWord & 0xfULL);
    if ((lo - 1U) <= 1U) {
        *outFlag = ((headerWord & 0xfULL) == 1ULL);
        return (uint8_t)((((uint32_t)headerWord >> 13) & 6U) + lo - 1U);
    }
    return 0xe;
}

struct SamplerControlRec {
    uint8_t pad0[0x10];
    uint32_t word10;
    uint8_t byte14;
};

void agx_src_fill_kernel_cfg(SourceImpl *self, SamplerControlRec *rec) {
    rec->word10 = self->kernelCfgWord;
    rec->byte14 = self->kernelCfgByte;
}

void agx_src_flush_ring_buffers(void) {}

/* ==================== AGXGPURawCounterImpl ==================== */
char *agx_impl_copy_device_name(const AGXDeviceInfo *self) {
    uint32_t len = (uint32_t)strlen(self->devName) + 1U;
    char *dst = (char *)malloc_type_malloc(len, 0x0100004077774924ULL);
    if (!dst)
        return nullptr;
    return (char *)memcpy(dst, self->devName, len);
}

int agx_impl_init_cmp(void *blk, const char *const *a, const char *const *b) {
    (void)blk;
    return strcmp(*a, *b);
}

uint32_t agx_impl_available_flags(const AGXDeviceInfo *self) {
    uint32_t gen = self->gpuGen;
    uint32_t f_hi = 0;
    if (gen >= 0xeU)
        f_hi = (self->subRev > 1U) ? 0x20U : 0U;
    uint32_t f_mid = (gen > 0xcU) ? 0xeU : 6U;
    uint32_t f_lo = (gen > 0xaU) ? 0x50U : 0x40U;
    return f_lo | f_mid | f_hi;
}

uint32_t agx_impl_post_process_min_size(const AGXDeviceInfo *self) {
    return self->postProcMinSize;
}

bool agx_impl_is_sampling(const AGXDeviceInfo *self) {
    return self->sampling;
}

[[noreturn]] void agx_throw_bad_optional_access(void) {
    agx_throw_bad_optional_access_impl("bad_optional_access was thrown in -fno-exceptions mode");
}

struct InitCtx {
    uint64_t pad0;
    uint64_t pad8;
    void **callbacks; /* +0x10 */
    uint64_t pad18;
    uint64_t pad20;
    const void **curKey; /* +0x28 */
};

void agx_init_lambda_3(const void *key, const void *arr, InitCtx *ctx) {
    long n = CFArrayGetCount(arr);
    ctx->curKey = &key;
    CFArrayApplyFunction(arr, 0, (uint32_t)n, ctx->callbacks[1], ctx);
    ctx->curKey = nullptr;
}

void agx_init_lambda_4(const void *key, const void *arr, InitCtx *ctx) {
    long n = CFArrayGetCount(arr);
    ctx->curKey = &key;
    CFArrayApplyFunction(arr, 0, (uint32_t)n, ctx->callbacks[2], ctx);
    ctx->curKey = nullptr;
}

/* ==================== SourceAPSImpl & RingBufferAPSImpl ==================== */
struct RingBufAPSImpl {
    void *vptr;
    uint64_t f08;
    uint64_t f10;
    void *base;    /* +0x18 */
    uint32_t size; /* +0x20 */
};

void *agx_aps_rb_base(const RingBufAPSImpl *self) {
    return self->base;
}

uint32_t agx_aps_rb_size(const RingBufAPSImpl *self) {
    return self->size;
}

uint32_t agx_aps_available_triggers(const void *self) {
    (void)self;
    return 0x30;
}

uint32_t agx_aps_available_flags(const SourceImpl *self) {
    AGXDeviceInfo *o = self->owner;
    uint32_t gen = o->gpuGen;
    if (gen == 0x11U && o->revMask > 7U)
        return 0x18;
    return (gen > 0x11U) ? 0x18U : 8U;
}

bool agx_aps_post_process_data(
    void *self, uint32_t idx, const uint8_t *src, uint64_t srcSz,
    uint64_t *srcRead, uint8_t *dst, uint64_t dstSz, uint64_t *dstWritten, bool isLast) {
    (void)self; (void)idx; (void)isLast;
    if (!src || !srcRead || !dst || !dstSz || !dstWritten)
        return false;
    if (((uint32_t)dstSz | (uint32_t)srcSz) & 7U)
        return false;
    uint64_t n = (srcSz < dstSz) ? srcSz : dstSz;
    memcpy(dst, src, n);
    *srcRead = n;
    *dstWritten = n;
    return true;
}

void agx_aps_post_process_reset(void) {}

void __copy_helper_block_ea8_32s40s(void *dst, const void *src) {
    (void)dst;
    objc_retain(*(void *const *)((const char *)src + 0x20));
    objc_retain(*(void *const *)((const char *)src + 0x28));
}

void __destroy_helper_block_ea8_32s40s(const void *src) {
    objc_release(*(void *const *)((const char *)src + 0x28));
    objc_release(*(void *const *)((const char *)src + 0x20));
}

void __copy_helper_block_ea8_32s(void *dst, const void *src) {
    (void)dst;
    objc_retain(*(void *const *)((const char *)src + 0x20));
}

void __destroy_helper_block_ea8_32s(const void *src) {
    objc_release(*(void *const *)((const char *)src + 0x20));
}

/* ==================== All 11 AGX Generation Sample Header Parsers (G10..HAL400 / M6) ==================== */
using u128_v __attribute__((vector_size(16))) = uint64_t;

uint32_t agx_g10_parse_sample_hdr(const void *src, void *dst, uint64_t *unused) {
    (void)unused;
    __builtin_memcpy(dst, src, 32);
    return 0x20;
}

uint32_t agx_g10_hdr_size(void) { return 0x20; }
bool agx_g10_has_magic(uint64_t w) { return (w >> 48) == 0xfeedULL; }

uint32_t agx_g11_hdr_size(void) { return 0x50; }
uint32_t agx_gen_hdr_size_60(void) { return 0x60; }
uint32_t agx_g14x_hdr_size_inherited(void) { return 0x38; }

bool agx_gen_has_magic_64(uint64_t w) {
    return w == 0xfeedcba987654321ULL;
}

bool agx_g14x_has_magic_bmpr(uint64_t w) {
    return (w & 0x00016f0fffff3fffULL) == 0x00014b0987650321ULL;
}

void agx_g11_reset_parser(uint64_t v) { g_parserStateG11 = v; }
void agx_g12_reset_parser(uint64_t v) { g_parserStateG12 = v; }
void agx_g13_reset_parser(uint64_t v) { g_parserStateG13 = v; }
void agx_g14_reset_parser(uint64_t v) { g_parserStateG14 = v; }
void agx_g14x_reset_parser(uint64_t v) { g_parserStateG14X = v; }
void agx_g15_reset_parser(uint64_t v) { g_parserStateG15 = v; }
void agx_g16_reset_parser(uint64_t v) { g_parserStateG16 = v; }
void agx_hal200_reset_parser(uint64_t v) { g_parserStateHAL200 = v; }
void agx_hal300_reset_parser(uint64_t v) { g_parserStateHAL300 = v; }
void agx_hal400_reset_parser(uint64_t v) { g_parserStateHAL400 = v; }
}

/* ==================== AGXGPURawCounterImpl D1/D0 ==================== */
class AGXGPURawCounterImpl {
public:
    uint8_t pad0[0x70];
    void *obj70;

    ~AGXGPURawCounterImpl();
};

AGXGPURawCounterImpl::~AGXGPURawCounterImpl() {
    objc_release(obj70);
}

extern "C" void agx_impl_dtor_d0(AGXGPURawCounterImpl *self) {
    objc_release(self->obj70);
    operator_delete_typed(self, 0x010a1c40fb9215c4ULL);
}
