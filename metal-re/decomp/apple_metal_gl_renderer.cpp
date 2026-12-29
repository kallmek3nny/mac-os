/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * AppleMetalGLRenderer.bundle (Apple's OpenGL-on-Metal driver: GLDFenceRec,
 * GLDQueryStagingBuffer, GLDContextRec drawable inversion & render state,
 * GLRTextureResource, GLRResource atomic refcounts, GLRDataBufferManager,
 * GLDTransformFeedbackMachine, glrConvertMultisampleCount, and GLD entrypoints).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

struct GLDFenceRec {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t submitted;  /* +0x0c */
    uint32_t busy;       /* +0x10 */
    uint32_t pad14[3];
    uint32_t completed;  /* +0x20 */
};

uint32_t gldGetFenceStatus(void *ctx, GLDFenceRec *f) {
    (void)ctx;
    if (!f || f->completed)
        return 3;
    if (f->submitted)
        return 0;
    uint32_t done = (f->busy == 0);
    f->completed = done;
    return done ? 3U : 1U;
}

uint32_t glr_fence_get_status(GLDFenceRec *f) {
    if (f->completed)
        return 3;
    if (f->submitted)
        return 0;
    uint32_t done = (f->busy == 0);
    f->completed = done;
    return done ? 3U : 1U;
}

void gldClearFence(void *ctx, GLDFenceRec *f) {
    (void)ctx;
    if (f)
        f->completed = 1;
}

struct GLDQueryStagingBuffer {
    uint8_t pad00[0x24];
    uint32_t count;      /* +0x24 */
    uint32_t capacity;   /* +0x28 */
    uint32_t pad2c;
    uint64_t *results;   /* +0x30 */
    uint32_t *types;     /* +0x38 */
};

bool glr_query_alloc_result_offset(GLDQueryStagingBuffer *self, uint32_t *outOff, uint32_t qtype) {
    uint32_t cur = self->count;
    uint32_t cap = self->capacity;
    if (cur != cap) {
        *outOff = cur << 3;
        uint32_t idx = self->count;
        self->results[idx] = 0;
        self->types[idx] = qtype;
        self->count = self->count + 1U;
    }
    return cur != cap;
}

struct DrawableAttachment {
    uint8_t pad00[0x30];
    uint8_t *texInfo;    /* +0x30 -> byte at +0x18 */
};

struct DrawableState {
    uint8_t pad00[0xc0];
    uint32_t invertMode; /* +0xc0 */
};

struct GLDFramebufferRec {
    uint8_t pad00[0x20];
    DrawableState *state;           /* +0x20 */
    DrawableAttachment **attachments; /* +0x28 */
};

struct GLDStateBlock {
    uint8_t pad00[0x3bc4];
    uint32_t clipPlanes; /* +0x3bc4 */
    uint8_t pad3bc8[0x3c54 - 0x3bc8];
    uint8_t primRestart; /* +0x3c54 */
};

struct GLDContextRec {
    uint8_t pad00[0x68];
    GLDStateBlock *state;    /* +0x68 */
    uint8_t pad70[0x10];
    uint32_t *drawableFlags; /* +0x80 */
    uint32_t errCode;        /* +0x88 */
    uint8_t pad8c[0x190 - 0x8c];
    GLDFramebufferRec *fb;   /* +0x190 */
    uint8_t pad198[0x884 - 0x198];
    uint8_t clipMask;        /* +0x884 */
    uint8_t pad885[0x9a8 - 0x885];
    uint32_t dirtyBits;      /* +0x9a8 */
    uint8_t pad9ac[0x13dc - 0x9ac];
    uint8_t primRestartEn;   /* +0x13dc */
};

bool glr_ctx_drawable_invert(const GLDContextRec *self) {
    GLDFramebufferRec *fb = self->fb;
    if (!fb)
        return false;
    uint32_t bit = fb->state->invertMode ? 0x10U : 0x20U;
    return (*self->drawableFlags & bit) != 0;
}

bool glr_ctx_drawable_invert_fb(const GLDContextRec *self, const GLDFramebufferRec *fb) {
    uint32_t bit = fb->state->invertMode ? 0x10U : 0x20U;
    return (*self->drawableFlags & bit) != 0;
}

bool glr_ctx_drawable_pbe_invert(const GLDContextRec *self, const GLDFramebufferRec *fb, uint32_t idx) {
    if (*self->drawableFlags)
        return false;
    return fb->attachments[idx]->texInfo[0x18] & 1U;
}

void glr_ctx_update_clip_planes(GLDContextRec *self) {
    self->clipMask = (uint8_t)self->state->clipPlanes;
    self->dirtyBits |= 8U;
}

struct GLRTextureResource {
    uint8_t pad00[0x30];
    uint32_t baseLevel;  /* +0x30 */
    uint32_t maxLevel;   /* +0x34 */
    uint8_t dirty;       /* +0x38 */
    uint8_t forceASTC;   /* +0x39 */
    uint8_t pad3a[2];
    uint32_t swizzleKey; /* +0x3c */
};

void glr_tex_set_base_max_level(GLRTextureResource *self, uint32_t base, uint32_t maxL) {
    if (base != self->baseLevel) {
        self->baseLevel = base;
        self->dirty = 1;
    }
    if (maxL != self->maxLevel) {
        self->maxLevel = maxL;
        self->dirty = 1;
    }
}

void glr_tex_set_swizzle_key(GLRTextureResource *self, uint32_t key) {
    if (self->swizzleKey != key) {
        self->swizzleKey = key;
        self->dirty = 1;
    }
}

void glr_tex_set_force_astc_lp(GLRTextureResource *self, bool force) {
    if (self->forceASTC != (uint8_t)force) {
        self->forceASTC = (uint8_t)force;
        self->dirty = 1;
    }
}

struct GLDBufferRec {
    uint8_t pad00[0x20];
    uint32_t *flagsPtr; /* +0x20 */
    void *memPlugin;    /* +0x28 */
};

void gldGetMemoryPlugin(void *ctx, GLDBufferRec *buf, void **outPlugin) {
    (void)ctx;
    void *p = buf->memPlugin;
    if (p) {
        buf->memPlugin = nullptr;
        *buf->flagsPtr |= 1U;
    }
    *outPlugin = p;
}

void gldSetMemoryPlugin(void *ctx, GLDBufferRec *buf, void *plugin) {
    (void)ctx;
    buf->memPlugin = plugin;
    *buf->flagsPtr &= ~1U;
}

void *glr_buf_get_mem_plugin(const GLDBufferRec *self) {
    return self->memPlugin;
}

void gldGetBufferAllocationIdentifiers(void *ctx, uint32_t *outCount) {
    (void)ctx;
    *outCount = 0;
}

void gldGetTextureAllocationIdentifiers(void *ctx, uint32_t *outCount) {
    (void)ctx;
    *outCount = 0;
}

uint32_t glr_convert_multisample_count(uint8_t n) {
    if (n < 2) return 1;
    if (n == 2) return 2;
    if (n <= 4) return 4;
    return 0;
}

struct GLRResource {
    uint64_t pad00;
    uint32_t refCount; /* +0x08 */
    uint32_t usage;    /* +0x0c */
    uint32_t busy;     /* +0x10 */
};

void glr_obj_retain(GLRResource *self) {
    __atomic_fetch_add(&self->refCount, 1U, __ATOMIC_RELAXED);
}

void glr_res_inc_usage(GLRResource *self) {
    __atomic_fetch_add(&self->usage, 1U, __ATOMIC_RELAXED);
}

bool glr_res_dec_usage(GLRResource *self) {
    return __atomic_fetch_sub(&self->usage, 1U, __ATOMIC_RELAXED) == 1U;
}

void glr_res_inc_busy(GLRResource *self) {
    __atomic_fetch_add(&self->busy, 1U, __ATOMIC_RELAXED);
}

bool glr_res_dec_busy(GLRResource *self) {
    return __atomic_fetch_sub(&self->busy, 1U, __ATOMIC_RELAXED) == 1U;
}

bool glr_res_test_idle(const GLRResource *self) {
    return self->busy == 0;
}

bool glr_depth_stencil_key_eq(const uint64_t *a, const uint64_t *b) {
    return *a == *b;
}

struct GLRDataBufferManager {
    uint8_t pad00[0x110];
    size_t sizeA;        /* +0x110 */
    size_t sizeB;        /* +0x118 */
    size_t maxSize;      /* +0x120 */
    uint64_t f128;       /* +0x128 */
    uint32_t f130;       /* +0x130 */
    uint32_t pad134;
    uint64_t z[4];       /* +0x138..+0x150 */
    void *ctx;           /* +0x158 */
    size_t align;        /* +0x160 */
};

void glr_dbm_init(GLRDataBufferManager *self, void *ctx, size_t sz, size_t maxSz, size_t align) {
    self->sizeA = sz;
    self->sizeB = sz;
    self->maxSize = maxSz;
    self->f130 = 0;
    self->ctx = ctx;
    self->align = align;
}

void glr_dbm_reset(GLRDataBufferManager *self) {
    self->f128 = 0;
    self->z[0] = 0;
    self->z[1] = 0;
    self->z[2] = 0;
    self->z[3] = 0;
}

uint32_t gldGetError(GLDContextRec *ctx) {
    uint32_t e = ctx->errCode;
    ctx->errCode = 0;
    return e;
}

uint32_t gldObjectUnpurgeable(void *a0, void *a1, void *a2, void *a3, uint32_t *outState) {
    (void)a0; (void)a1; (void)a2; (void)a3;
    *outState = 1;
    return 0x8a19U;
}

uint32_t gldObjectPurgeable(void) { return 0x8a19U; }

void *glr_send_event_block_invoke(const void *blk) {
    return *(void *const *)((const char *)blk + 0x20);
}

void glr_tf_machine_ctor(uint64_t *self) {
    self[1] = 0;
    self[2] = 0;
}

uint32_t glr_ret_0(void) { return 0; }
uint32_t glr_ret_1(void) { return 1; }
void *glr_ret_null(void) { return nullptr; }
}
