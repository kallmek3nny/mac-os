/* Instruction-matching decompilation of 26B131-arm64e libGPUSupportMercury.dylib
 * (Apple's core GPU driver runtime: pixel/alpha/depth format decoders, GLD object
 * lifecycle & fence management, context/queue resource synchronization, memory
 * plugin management, NOP/GST performance counter stubs, and IOData logging).
 */

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned long size_t;
typedef _Bool bool;

extern void free(void *p);
extern void *malloc_type_calloc(size_t count, size_t size, uint32_t type_id);
extern __attribute__((noreturn)) void gpum_abort_oom(void);
extern int gpum_wait_resource_impl(void *res, int sync);
extern int gpum_check_resource_impl(void *res, int sync);
extern int gpum_flush_ctx_resource_impl(void *ctxObj, void *res, int sync, void *flushFn, void *ctx);
extern int gpum_test_ctx_resource_impl(void *ctxObj, void *res, int sync, void *flushFn, void *ctx);
extern int gpum_finish_ctx_resource_impl(void *ctxObj, void *res, int sync, void *flushFn, void *ctx);
extern int gpum_test_queue_resource_impl(void *qObj, void *res, int sync, void *flushFn, void *q);
extern int gpum_flush_queue_resource_impl(void *qObj, void *res, int sync, void *flushFn, void *q);
extern int gpum_finish_queue_resource_impl(void *qObj, void *res, int sync, void *flushFn, void *q);
extern void gpum_flush_memory_impl(void *a, uint64_t b);
extern void gpum_reclaim_ctx_impl(void *ctxObj);
extern int gpum_wait_ctx_impl(void *ctxObj);
extern void gpum_destroy_query_alloc_impl(void *alloc);
extern void gldReclaimTexture(void *ctx, void *tex);
extern void gldClearFence(void *ctx, void *fence);
extern void gldDestroyMemoryPlugin(void *ctx, void *plugin);
extern void gldReclaimVertexArray(void *ctx, void *va);
extern void gpumDeleteCachedProgram(void *shared, void *prog, void *node);
extern int gpumCompTestFence(void *q, void *fence);
extern int gpumAcquireFenceOnQueue_inner(void *q, uint32_t *fenceIdx, void *arg);
extern void gstctxGroupOp_impl(void *ctx, uint32_t group, uint32_t op, void *arg);
extern void _os_log_fault_impl(void *dso, void *log, uint8_t type, const char *fmt, void *buf, uint32_t sz);

extern void *_os_log_default;
extern char __dso_handle;

typedef struct GldVTable {
    void *pad00[0x48 / 8];
    void (*destroyFramebuffer)(void *ctx, void *fb);     /* +0x48 */
    void *pad50;
    void (*destroyVertexArray)(void *ctx, void *va);     /* +0x58 */
    void *pad60;
    void (*destroyTexture)(void *ctx, void *tex);        /* +0x68 */
    void *pad70;
    void (*destroySampler)(void *ctx, void *samp);       /* +0x78 */
    void *pad80;
    void (*destroyBuffer)(void *ctx, void *buf);         /* +0x88 */
    void *pad90[3];
    void (*destroyComputeModule)(void *ctx, void *mod);  /* +0xa8 */
    void *padb0;
    void (*destroyComputeProgram)(void *ctx, void *prg); /* +0xb8 */
    void *padc0;
    void (*destroyKernel)(void *ctx, void *a1, void *k); /* +0xc8 */
    void *padd0[3];
    void (*destroyQueryAlloc)(void *ctx);                /* +0xe8 */
    void *padf0[12];
    void (*updateTFState)(void *ctx, void *a1);          /* +0x150 */
    void *pad158[13];
    int (*setFenceOnQueue)(void *q, void *fence);        /* +0x1c0 */
    void (*flushContext)(void *ctx, uint32_t mode);      /* +0x1c8 */
    void (*flushQueue)(void *q);                         /* +0x1d0 */
} GldVTable;

typedef struct GldShared {
    uint8_t pad00[0x90];
    size_t programSize;   /* +0x90 */
    uint8_t pad98[0x12c - 0x98];
    uint32_t lastError;   /* +0x12c */
} GldShared;

typedef struct GldContext {
    GldShared *shared;     /* +0x00 */
    GldVTable *vt;         /* +0x08 */
    GldShared *shared2;    /* +0x10 */
    uint8_t pad18[0x10];
    void *queueObj;        /* +0x28 */
    uint8_t pad30[0x10];
    void *ctxObj;          /* +0x40 */
    uint8_t pad48[0x2c];
    uint32_t errCode;      /* +0x74 */
    uint8_t pad78[0x128 - 0x78];
    uint8_t vaFlags;       /* +0x128 */
    uint8_t pad129[0x470 - 0x129];
    uint32_t *fenceTable;  /* +0x470 */
    uint64_t pad478;
    uint32_t *fenceBitmap; /* +0x480 */
    uint8_t pad488[0x938 - 0x488];
    void **queryBufAlloc;  /* +0x938 */
    uint8_t pad940[0x1198 - 0x940];
    uint32_t *ctxFenceTab; /* +0x1198 */
} GldContext;

typedef struct GldFence {
    GldContext *ctx;   /* +0x00 */
    GldContext *queue; /* +0x08 */
    uint32_t slot;     /* +0x10 */
    uint8_t cleared;   /* +0x14 */
} GldFence;

typedef struct MemPluginInner {
    uint16_t f00;
    uint8_t pad02[0xa];
    uint16_t f0c;
    uint8_t pad0e[0xa];
    uint32_t state;    /* +0x18 */
    uint8_t dirty;     /* +0x1c */
} MemPluginInner;

typedef struct MemPluginOwner {
    uint8_t pad00[0x104];
    uint32_t kind;     /* +0x104 */
} MemPluginOwner;

typedef struct MemPlugin {
    void *res;             /* +0x00 */
    MemPluginOwner *owner; /* +0x08 */
    MemPluginInner *inner; /* +0x10 */
} MemPlugin;

typedef struct GldBufferObj {
    uint64_t f00;
    uint32_t *flagsPtr; /* +0x08 */
    MemPlugin *plugin;  /* +0x10 */
} GldBufferObj;

typedef struct ProgCtxNode {
    GldContext *ctx;
    struct ProgCtxNode *next;
} ProgCtxNode;

typedef struct GldProgramObj {
    uint64_t f00;
    uint64_t f08;
    ProgCtxNode *ctxList; /* +0x10 */
} GldProgramObj;

int gpumDestroyPixelFormat(void *pf) {
    if (pf)
        free(pf);
    return 0;
}

uint32_t gpusAlphaSize(uint32_t mask) {
    if (mask & 0x400U) return 1;
    if (mask & 0x40000U) return 2;
    if (mask & 0x80U) return 4;
    if (mask & 0x9a928U) return 8;
    if (mask & 0x200000U) return 12;
    if (mask & 0x2800000U) return 16;
    return (mask & 0x8000000U) ? 32 : 0;
}

uint32_t gpusDepthSize(uint32_t mask) {
    if (mask & 0x1000U) return 32;
    if (mask & 0x800U) return 24;
    if (mask & 0x400U) return 16;
    return (mask & 0x80U) ? 8 : 0;
}

uint32_t gpusPixelSize(uint32_t mask) {
    if (mask & 0x3cU) return 8;
    if (mask & 0x3fc0U) return 16;
    if (mask & 0xfc000U) return 32;
    if (mask & 0x3f00000U) return 64;
    if (mask & 0xc000000U) return 128;
    if (mask & 0x30000000U) return 256;
    return 0;
}

__attribute__((noinline))
void gldFlushContext(GldContext *ctx) {
    ctx->vt->flushContext(ctx, 2);
}

uint32_t gldGetError(GldContext *ctx) {
    uint32_t err = ctx->errCode;
    ctx->errCode = 0;
    if (err)
        return err;
    GldShared *sh = ctx->shared2;
    err = sh->lastError;
    sh->lastError = 0;
    return err;
}

int gldCreateProgram(GldContext *ctx, void **outProg, uint64_t a2, uint64_t a3) {
    uint64_t *p = (uint64_t *)malloc_type_calloc(1, ctx->shared->programSize, 0x2934f877U);
    if (!p)
        gpum_abort_oom();
    p[0] = a2;
    p[1] = a3;
    *outProg = p;
    return 0;
}

int gldCreateFence(GldContext *ctx, GldFence **outFence) {
    (void)ctx;
    GldFence *f = (GldFence *)malloc_type_calloc(1, sizeof(GldFence), 0x2934f877U);
    if (!f)
        gpum_abort_oom();
    f->ctx = (GldContext *)0;
    f->queue = (GldContext *)0;
    f->cleared = 1;
    f->slot = ~0U;
    *outFence = f;
    return 0;
}

int gldDestroyFramebuffer(GldContext *ctx, void *fb) {
    ctx->vt->destroyFramebuffer(ctx, fb);
    free(fb);
    return 0;
}

int gldDestroyTexture(GldContext *ctx, void *tex) {
    ctx->vt->destroyTexture(ctx, tex);
    gldReclaimTexture(ctx, tex);
    free(tex);
    return 0;
}

int gpusWaitResource(void *res, int async) {
    return gpum_wait_resource_impl(res, async == 0);
}

int gldDestroySampler(GldContext *ctx, void *samp) {
    ctx->vt->destroySampler(ctx, samp);
    free(samp);
    return 0;
}

int gldDestroyFence(GldContext *ctx, void *fence) {
    gldClearFence(ctx, fence);
    free(fence);
    return 0;
}

void gldGetMemoryPlugin(GldContext *ctx, GldBufferObj *buf, MemPlugin **outPlugin) {
    (void)ctx;
    if (!buf)
        return;
    MemPlugin *p = buf->plugin;
    buf->plugin = (MemPlugin *)0;
    *outPlugin = p;
    if (!p)
        return;
    *buf->flagsPtr |= 1U;
    MemPluginOwner *owner = p->owner;
    if (!owner)
        return;
    if (owner->kind != 0xc0U)
        return;
    MemPluginInner *in = p->inner;
    if (in->state != 1U)
        return;
    in->f00 = 0;
    in->f0c = 0;
}

void gldUnbindBuffer(GldContext *ctx, GldBufferObj *buf) {
    if (!buf)
        return;
    MemPlugin *p = buf->plugin;
    if (!p)
        return;
    MemPluginInner *in = p->inner;
    if (!in)
        return;
    if (in->state != 1U)
        ctx->vt->flushContext(ctx, 2);
}

int gldDestroyBuffer(GldContext *ctx, GldBufferObj *buf) {
    ctx->vt->destroyBuffer(ctx, buf);
    if (buf->plugin)
        gldDestroyMemoryPlugin(ctx, buf->plugin);
    free(buf);
    return 0;
}

__attribute__((noinline))
int gpusCheckResource(void *res, int async) {
    return gpum_check_resource_impl(res, async == 0);
}

int gldTestMemoryPlugin(GldContext *ctx, MemPlugin *p) {
    (void)ctx;
    if (p->res)
        return gpusCheckResource(p->res, 0);
    return 1;
}

void gldSetMemoryPlugin(GldContext *ctx, GldBufferObj *buf, MemPlugin *p) {
    (void)ctx;
    if (!buf)
        return;
    MemPluginOwner *owner = p->owner;
    MemPluginInner *in = p->inner;
    buf->plugin = p;
    if (!in)
        return;
    in->dirty = 1;
    if (owner->kind == 0xc0U) {
        in->f0c = 0;
        in->f00 = 0;
    }
    *buf->flagsPtr &= ~1U;
}

int gldDestroyProgram(GldContext *ctx, void *prog) {
    (void)ctx;
    free(prog);
    return 0;
}

int gldDestroyVertexArray(GldContext *ctx, void *va) {
    gldReclaimVertexArray(ctx, va);
    ctx->vt->destroyVertexArray(ctx, va);
    free(va);
    return 0;
}

void gpuiCleanContextFromProgram(GldContext *ctx, GldProgramObj *prog) {
    ProgCtxNode *n = prog->ctxList;
    while (n) {
        if (ctx == n->ctx) {
            gpumDeleteCachedProgram(ctx->shared2, prog, n);
            return;
        }
        n = n->next;
    }
}

int gpuiDestroyQueryBufferClientAlloc(GldContext *ctx) {
    void **qba = ctx->queryBufAlloc;
    if (qba[0]) {
        gpum_destroy_query_alloc_impl(qba[0]);
        qba = ctx->queryBufAlloc;
        qba[0] = (void *)0;
        qba[1] = (void *)0;
        qba[2] = (void *)0;
    }
    ctx->vt->destroyQueryAlloc(ctx);
    return 0;
}

int gpusFlushContextResource(GldContext *ctx, void *res, int async) {
    return gpum_flush_ctx_resource_impl(ctx->ctxObj, res, async == 0, (void *)gldFlushContext, ctx);
}

void gpusPPParameterOffset(const uint64_t *desc, uint32_t *outOff, uint32_t *outSize) {
    uint64_t w = *desc;
    *outSize = 4;
    if ((w & 0x1f00ULL) == 0xe00ULL) {
        *outOff = ((uint32_t)(w >> 14)) & 0x3fffcU;
        *outSize = ((uint32_t)(w >> 30)) & 0x1cU;
    }
}

void gldReclaimBuffer(void) {}

void gldFlushMemoryPlugin(GldContext *ctx, MemPlugin *p) {
    MemPluginInner *in = p->inner;
    if (in && in->state != 1U)
        ctx->vt->flushContext(ctx, 2);
}

void *__abort_calloc(size_t sz) {
    void *p = malloc_type_calloc(1, sz, 0x2934f877U);
    if (!p)
        gpum_abort_oom();
    return p;
}

void gpumCompDestroyFence(GldContext *q, GldFence *f) {
    uint32_t slot = f->slot;
    q->fenceBitmap[slot >> 5] &= ~(1U << (slot & 31U));
    free(f);
}

int gpumCompGetFenceStatus(GldContext *q, GldFence *f, uint32_t *outStatus) {
    int done = gpumCompTestFence(q, f);
    *outStatus = done ? 1U : 3U;
    return done != 0;
}

int gpumCompGetFenceProfilingInfo(void) { return 0; }

int gldDestroyComputeModule(GldContext *ctx, void *mod) {
    ctx->vt->destroyComputeModule(ctx, mod);
    free(mod);
    return 0;
}

int gldDestroyComputeProgram(GldContext *ctx, void *prg) {
    ctx->vt->destroyComputeProgram(ctx, prg);
    free(prg);
    return 0;
}

int gldDestroyKernel(GldContext *ctx, void *a1, void *k) {
    ctx->vt->destroyKernel(ctx, a1, k);
    free(k);
    return 0;
}

void gldReclaimContext(GldContext *ctx) {
    ctx->vt->flushContext(ctx, 2);
    gpum_reclaim_ctx_impl(ctx->ctxObj);
}

int gldDestroyDevice(void) { return 0; }

__attribute__((noinline))
void gpumAcquireFenceOnQueue(GldContext *q, GldFence *f) {
    if (q == f->queue)
        return;
    gldClearFence(q, f);
    if (gpumAcquireFenceOnQueue_inner(q, &f->slot, (void *)0))
        f->queue = q;
}

void gpumAcquireFenceOnQueueNolock(GldContext *q, GldFence *f, void *arg) {
    if (q == f->queue)
        return;
    gldClearFence(q, f);
    if (gpumAcquireFenceOnQueue_inner(q, &f->slot, arg))
        f->queue = q;
}

int gpumSetFenceOnQueue(GldContext *q, GldFence *f) {
    int ok = q->vt->setFenceOnQueue(q, f);
    if (ok) {
        f->cleared = 0;
        q->fenceTable[(size_t)f->slot * 4] = 1;
    }
    return ok;
}

int gldSetFenceOnQueue(GldContext *q, GldFence *f) {
    gpumAcquireFenceOnQueue(q, f);
    int ok = q->vt->setFenceOnQueue(q, f);
    if (ok) {
        f->cleared = 0;
        q->fenceTable[(size_t)f->slot * 4] = 1;
    }
    return ok;
}

void gldFlushFenceOnQueue(GldContext *q, GldFence *f) {
    if (f->cleared)
        return;
    GldContext *fq = f->queue;
    if (fq != q)
        return;
    if (fq->fenceTable[(size_t)f->slot * 4])
        fq->vt->flushQueue(fq);
}

void gldWaitForFenceOnContext(void) {}

void gpuiFlushFence(GldContext *ctx, GldFence *f) {
    if (f->cleared)
        return;
    GldContext *fc = f->ctx;
    if (fc != ctx)
        return;
    if (fc->ctxFenceTab[(size_t)f->slot * 4])
        fc->vt->flushContext(fc, 2);
}

void gldReclaimFramebuffer(void) {}
void gldDiscardFramebuffer(void) {}

int gldUpdateTransformFeedbackState(GldContext *ctx, void *a1) {
    ctx->vt->updateTFState(ctx, a1);
    return 0;
}

void gldWaitForContext(GldContext *ctx) {
    while (gpum_wait_ctx_impl(ctx->ctxObj) == (int)0xe00002d6U) {}
}

void gldFinishContext(GldContext *ctx) {
    ctx->vt->flushContext(ctx, 2);
    while (gpum_wait_ctx_impl(ctx->ctxObj) == (int)0xe00002d6U) {}
}

int gpusTestContextResource(GldContext *ctx, void *res, int async) {
    return gpum_test_ctx_resource_impl(ctx->ctxObj, res, async == 0, (void *)gldFlushContext, ctx);
}

int gpusFinishContextResource(GldContext *ctx, void *res, int async) {
    return gpum_finish_ctx_resource_impl(ctx->ctxObj, res, async == 0, (void *)gldFlushContext, ctx);
}

int gpusFinishQueueResourceUsingFlushFunc(GldContext *q, void *res, int async, void *flushFn) {
    if (!flushFn)
        flushFn = (void *)q->vt->flushQueue;
    return gpum_finish_queue_resource_impl(q->queueObj, res, async == 0, flushFn, q);
}

int gpusTestQueueResource(GldContext *q, void *res, int async) {
    return gpum_test_queue_resource_impl(q->queueObj, res, async == 0, (void *)q->vt->flushQueue, q);
}

int gpusFlushQueueResource(GldContext *q, void *res, int async) {
    return gpum_flush_queue_resource_impl(q->queueObj, res, async == 0, (void *)q->vt->flushQueue, q);
}

int gpusFinishQueueResource(GldContext *q, void *res, int async) {
    return gpum_finish_queue_resource_impl(q->queueObj, res, async == 0, (void *)q->vt->flushQueue, q);
}

void gldFinishBufferCPUAccess(void) {}
void gpusFlushMemoryForOut(void *a, uint64_t b) { gpum_flush_memory_impl(a, b); }
void gpusFlushMemoryForIn(void *a, uint64_t b) { gpum_flush_memory_impl(a, b); }

int gldIsTextureResident(GldContext *ctx, const void *const *tex) {
    (void)ctx;
    return tex[3] != (const void *)0;
}

int gldCopyTextureData(void) { return 0; }

/* ==================== NOP & GST Performance Counter Drivers ==================== */
int nopctxInitialize(void) { return 0; }
int nopctxShutdown(void) { return 0; }
int nopctxGetInfo(void *ctx, uint32_t sel) { (void)ctx; return (sel == 0x1001U) ? 0 : 0x10040; }
int nopctxGetGroupInfo(void) { return 0x10040; }
int nopctxGetCtrInfo(void) { return 0x10040; }
int nopctxGetCtrState(void) { return 0x10040; }
int nopctxSetCtrState(void) { return 0x10040; }
int nopctxClearCtrState(void) { return 0x10040; }
int nopctxAllOp(void *ctx, uint32_t op) { (void)ctx; return ((op - 0x1002U) < 3U) ? 0 : 0x10040; }
int nopctxGroupOp(void *ctx, uint32_t grp, uint32_t op) { (void)ctx; (void)grp; return ((op - 0x1002U) < 3U) ? 0 : 0x10040; }
int nopctxGetCtrData(void) { return 0x10040; }
int gstIsDriver(void) { return 1; }

void gstctxAllOp(void *ctx, uint32_t op, void *arg) {
    gstctxGroupOp_impl(ctx, 0, op, arg);
}

void gpum_init_iodata_cold1(void) {
    uint16_t buf = 0;
    _os_log_fault_impl(&__dso_handle, _os_log_default, 0x11, "gpumInitializeIOData failed", &buf, 2);
}
