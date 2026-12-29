/* Instruction-matching decompilation of 26B131-arm64e AccelerateGPU.framework
 * (Apple's Metal-backed vImage/Accelerate GPU image processing runtime:
 * buffer management, command block execution lifecycle, ARGB8888/RGBA8888
 * alpha blending & premultiply dispatchers, and device family/buffer queries).
 */

#define nil ((id)0)
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;
using BOOL = bool;

struct gpu_image_buffer {
    id mtlBuffer;
    size_t height;
    size_t width;
    size_t rowBytes;
};

struct vImage_Buffer {
    void *data;
    size_t height;
    size_t width;
    size_t rowBytes;
};

struct gpu_pipelines {
    id pad[0x128 / 8];
    id alphaBlendARGB8888;                     /* +0x128 */
    id premultipliedAlphaBlendARGB8888;        /* +0x130 */
    id nonpremulToPremulARGB8888;              /* +0x138 */
    id premultipliedConstAlphaBlendARGB8888;   /* +0x140 */
    id premultiplyRGBA8888;                    /* +0x148 */
    id premultiplyARGB8888;                    /* +0x150 */
    id unpremultiplyRGBA8888;                  /* +0x158 */
    id unpremultiplyARGB8888;                  /* +0x160 */
};

struct gpu_session {
    id device;
    id commandQueue;
    gpu_pipelines *pipelines;
};

struct gpu_block_info {
    id commandBuffer;
    id computeEncoder;
    gpu_session *session;
};

extern "C" {
void *objc_autoreleasePoolPush(void);
void objc_autoreleasePoolPop(void *pool);
id objc_retain(id obj);
void objc_release(id obj);
id objc_retainAutoreleasedReturnValue(id obj);
void free(void *p);
void *malloc_type_calloc(size_t count, size_t size, uint64_t type_id);
void _Block_object_assign(void *dst, const void *src, int flags);
void *objc_msgSend_contents(id buf);
id objc_msgSend_commandBuffer(id queue);
id objc_msgSend_computeCommandEncoderWithDispatchType(id cb, void *sel_unused, uint64_t dispatchType);
void objc_msgSend_endEncoding(id enc);
void objc_msgSend_commit(id cb);
void objc_msgSend_waitUntilCompleted(id cb);
void objc_msgSend_setBytes_length_atIndex(id enc, void *sel_unused, const void *bytes, size_t len, size_t idx);
size_t objc_msgSend_maxBufferLength(id dev);
uint64_t agpu_get_family_flags(id dev);

void gpuImageBlend_helper(id pso, id enc, void *a, void *b, void *c);
void gpuImagePremultiplyUnpremultiply_helper(id pso, id enc, void *a, void *b);

void gpuImageBufferDestroy(gpu_image_buffer *buf) {
    id obj = buf->mtlBuffer;
    buf->mtlBuffer = nil;
    objc_release(obj);
    free(buf);
}

void gpuImageBufferGetInfo(gpu_image_buffer *buf, vImage_Buffer *out) {
    out->data = objc_msgSend_contents(buf->mtlBuffer);
    out->height = buf->height;
    out->width = buf->width;
    out->rowBytes = buf->rowBytes;
}

size_t gpuImageBufferGetHeight(const gpu_image_buffer *buf) {
    return buf->height;
}

size_t gpuImageBufferGetWidth(const gpu_image_buffer *buf) {
    return buf->width;
}

size_t gpuImageBufferGetRowBytes(const gpu_image_buffer *buf) {
    return buf->rowBytes;
}

void *gpuImageBufferGetData(const gpu_image_buffer *buf) {
    return objc_msgSend_contents(buf->mtlBuffer);
}

gpu_session *gpuBlockInfoGetSession(const gpu_block_info *blk) {
    return blk->session;
}

gpu_block_info *gpuExecuteBlockBegin(gpu_session *session) {
    void *pool = objc_autoreleasePoolPush();
    auto *blk = (gpu_block_info *)malloc_type_calloc(1, sizeof(gpu_block_info), 0x000a0040114afa65ULL);
    blk->session = session;

    id cb = objc_retainAutoreleasedReturnValue(objc_msgSend_commandBuffer(session->commandQueue));
    id oldCb = blk->commandBuffer;
    blk->commandBuffer = cb;
    objc_release(oldCb);

    void *unused_sel;
    id enc = objc_retainAutoreleasedReturnValue(
        objc_msgSend_computeCommandEncoderWithDispatchType(blk->commandBuffer, unused_sel, 0));
    id oldEnc = blk->computeEncoder;
    blk->computeEncoder = enc;
    objc_release(oldEnc);

    objc_autoreleasePoolPop(pool);
    return blk;
}

void gpuExecuteBlockEnd(gpu_block_info *blk) {
    void *pool = objc_autoreleasePoolPush();
    objc_msgSend_endEncoding(blk->computeEncoder);
    objc_msgSend_commit(blk->commandBuffer);
    objc_msgSend_waitUntilCompleted(blk->commandBuffer);

    id oldCb = blk->commandBuffer;
    blk->commandBuffer = nil;
    objc_release(oldCb);

    id oldEnc = blk->computeEncoder;
    blk->computeEncoder = nil;
    objc_release(oldEnc);

    free(blk);
    objc_autoreleasePoolPop(pool);
}

struct CompletionBlockLayout {
    void *isa;
    int flags;
    int reserved;
    void (*invoke)(void *);
    void *descriptor;
    void (^handler)(void);
};

void __gpuExecuteBlockEndWithCompletionHandler_block_invoke(CompletionBlockLayout *blk) {
    blk->handler();
}

void __copy_helper_block_ea8_32b(void *dst, const void *src) {
    _Block_object_assign((char *)dst + 0x20, *(void *const *)((const char *)src + 0x20), 7);
}

void __destroy_helper_block_ea8_32s(const void *src) {
    objc_release(*(id const *)((const char *)src + 0x20));
}

long gpuImageAlphaBlend_ARGB8888(gpu_block_info *blk, void *a, void *b, void *c) {
    gpuImageBlend_helper(blk->session->pipelines->alphaBlendARGB8888, blk->computeEncoder, a, b, c);
    return 0;
}

long gpuImagePremultipliedAlphaBlend_ARGB8888(gpu_block_info *blk, void *a, void *b, void *c) {
    gpuImageBlend_helper(blk->session->pipelines->premultipliedAlphaBlendARGB8888, blk->computeEncoder, a, b, c);
    return 0;
}

long gpuImageNonpremultipliedToPremultiplied_ARGB8888(gpu_block_info *blk, void *a, void *b, void *c) {
    gpuImageBlend_helper(blk->session->pipelines->nonpremulToPremulARGB8888, blk->computeEncoder, a, b, c);
    return 0;
}

long gpuImagePremultipliedConstAlphaBlend_ARGB8888(gpu_block_info *blk, void *a, void *b, void *c, float alpha) {
    id pso = objc_retain(blk->session->pipelines->premultipliedConstAlphaBlendARGB8888);
    void *unused_sel;
    objc_msgSend_setBytes_length_atIndex(blk->computeEncoder, unused_sel, &alpha, sizeof(alpha), 5);
    gpuImageBlend_helper(pso, blk->computeEncoder, a, b, c);
    objc_release(pso);
    return 0;
}

BOOL gpuIsAppleFamily(id dev) {
    return (agpu_get_family_flags(dev) & 0x78000000ULL) != 0;
}

size_t gpuMaxBufferLength(id dev) {
    return objc_msgSend_maxBufferLength(dev);
}

long gpuImagePremultiplyData_ARGB8888(gpu_block_info *blk, void *a, void *b) {
    gpuImagePremultiplyUnpremultiply_helper(blk->session->pipelines->premultiplyARGB8888, blk->computeEncoder, a, b);
    return 0;
}

long gpuImagePremultiplyData_RGBA8888(gpu_block_info *blk, void *a, void *b) {
    gpuImagePremultiplyUnpremultiply_helper(blk->session->pipelines->premultiplyRGBA8888, blk->computeEncoder, a, b);
    return 0;
}

long gpuImageUnpremultiplyData_ARGB8888(gpu_block_info *blk, void *a, void *b) {
    gpuImagePremultiplyUnpremultiply_helper(blk->session->pipelines->unpremultiplyARGB8888, blk->computeEncoder, a, b);
    return 0;
}

long gpuImageUnpremultiplyData_RGBA8888(gpu_block_info *blk, void *a, void *b) {
    gpuImagePremultiplyUnpremultiply_helper(blk->session->pipelines->unpremultiplyRGBA8888, blk->computeEncoder, a, b);
    return 0;
}
}
