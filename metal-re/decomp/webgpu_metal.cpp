/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * WebGPU.framework (Apple's Metal-backed WebGPU implementation: adapter/device
 * limits, feature queries, buffer/queryset validity, depth-stencil copy aspect
 * validation, Queue::writeWillCompletelyClear, TextureOrTextureView refcounting,
 * RenderBundleEncoder vertex-instance helpers, span::subspan, and alignment math).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

bool wgpu_queue_write_completely_clear(
    uint32_t dim, uint32_t w, uint32_t tw, uint32_t h, uint32_t th, uint32_t d, uint32_t td) {
    if (dim == 2U)
        return (w == tw) && (h == th) && (d == td);
    if (dim == 1U)
        return (w == tw) && (h == th);
    if (dim == 0U)
        return (w == tw);
    return false;
}

struct WebGPUDevice {
    uint8_t pad00[0x50];
    uint8_t limits[0xa0]; /* +0x50..+0xef (160 B) */
    uint32_t *features;   /* +0xf0 */
    uint32_t capFeat;     /* +0xf8 */
    uint32_t numFeat;     /* +0xfc */
};

bool wgpu_device_has_feature(const WebGPUDevice *self, uint32_t feat) {
    uint32_t n = self->numFeat;
    if (!n)
        return false;
    const uint32_t *arr = self->features;
    for (size_t i = 0; i < n; ++i) {
        if (arr[i] == feat)
            return true;
    }
    return false;
}

struct WGPULimits160 {
    uint8_t bytes[0xa0];
};

struct WebGPUAdapter {
    uint8_t pad00[0x20];
    WGPULimits160 limits; /* +0x20 */
};

bool wgpu_adapter_get_limits(const WebGPUAdapter *adapter, WGPULimits160 *out) {
    __builtin_memcpy(out, &adapter->limits, sizeof(WGPULimits160));
    return true;
}

bool wgpu_device_get_limits(const WebGPUDevice *dev, WGPULimits160 *out) {
    __builtin_memcpy(out, &dev->limits, sizeof(WGPULimits160));
    return true;
}

struct WebGPUQuerySet {
    uint8_t pad00[0x20];
    void *counterBuf;    /* +0x20 */
    void *visBuf;        /* +0x28 */
    uint8_t pad30[0x10];
    uint8_t destroyed;   /* +0x40 */
};

bool wgpu_queryset_is_valid(const WebGPUQuerySet *self) {
    if (self->destroyed & 1U)
        return true;
    if (self->counterBuf)
        return true;
    return self->visBuf != nullptr;
}

struct WebGPUBuffer {
    uint8_t pad00[0x18];
    void *mtlBuf;        /* +0x18 */
    uint8_t pad20[0x1c];
    uint8_t state;       /* +0x3c */
};

bool wgpu_buffer_is_valid(const WebGPUBuffer *self) {
    if (self->state == 4U)
        return true;
    return self->mtlBuf != nullptr;
}

struct RefObj {
    void *vptr;
    uint32_t refCount; /* +0x08 */
};

struct TextureOrTextureView {
    RefObj *tex;
    RefObj *view;
};

void wgpu_tex_or_view_copy_ctor(TextureOrTextureView *dst, const TextureOrTextureView *src) {
    RefObj *t = src->tex;
    if (t) t->refCount++;
    dst->tex = t;
    RefObj *v = src->view;
    if (v) v->refCount++;
    dst->view = v;
}

struct ByteSpan {
    uint8_t *ptr;
    size_t len;
};

ByteSpan wgpu_span_subspan(const ByteSpan *self, size_t off, size_t count) {
    size_t rem = self->len - off;
    if (self->len < off)
        __builtin_trap();
    if (count == ~0ULL)
        count = rem;
    else if (count > rem)
        __builtin_trap();
    return { self->ptr + off, count };
}

struct VertexBufEntry {
    uint64_t pad[4];
    uint64_t count; /* +0x20 */
}; /* 0x28 bytes */

struct RenderBundleEnc {
    uint8_t pad00[0xc8];
    VertexBufEntry *bufs; /* +0xc8 */
    uint32_t cap;         /* +0xd0 */
    uint32_t size;        /* +0xd4 */
};

struct RBBlock {
    uint8_t pad00[0x20];
    const RenderBundleEnc *enc;
};

uint64_t wgpu_rbe_min_vertex_block(const RBBlock *blk, uint32_t idx) {
    const RenderBundleEnc *e = blk->enc;
    if (e->size <= idx)
        return 0;
    return e->bufs[idx].count;
}

bool wgpu_tex_valid_ds_copy_dst(uint32_t fmt, uint32_t aspect) {
    if ((fmt - 0x26U) < 2U)
        return true;
    if (fmt == 0x29U || fmt == 0x2bU)
        return aspect == 1U;
    return false;
}

struct CallableAsync {
    void *vptr;
    void (*cb)(uint32_t status, void *pipe, void *msg, void *userdata); /* +0x08 */
    void *userdata; /* +0x10 */
};

void wgpu_callable_async_call(const CallableAsync *self, uint32_t status, void **pipeRef, void *msg) {
    void *p = *pipeRef;
    *pipeRef = nullptr;
    self->cb(status, p, msg, self->userdata);
}
}
