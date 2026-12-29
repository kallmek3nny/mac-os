/* Instruction-matching Objective-C++ decompilation of compiler-generated
 * Objective-C Block copy/destroy helper routines (___copy_helper_block_{e8,ea8,a8,8}_*
 * and ___destroy_helper_block_{e8,ea8,a8,8}_*) across 26B131-arm64e Apple Silicon
 * AGX drivers, Metal.framework, MetalTools, GPUToolsReplay, GPUToolsTransport,
 * MetalPerformanceShadersGraph, MPSNDArray, MetalFX, MetalKit, MTLSimDriver,
 * IOGPU.framework, and MetalSerializer.
 */

using uint32_t = unsigned int;

extern "C" {
void _Block_object_assign(void *dst, const void *src, uint32_t flags);
void _Block_object_dispose(const void *src, uint32_t flags);
void objc_retain(void *obj);
void objc_release(void *obj);
void objc_storeStrong(void *slot, void *val);
void objc_copyWeak(void *dst, void *src);
void objc_destroyWeak(void *slot);

void blkh_copy_32b40b(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 7U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 7U);
}
void blkh_copy_32b40b48r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 7U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 7U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
}
void blkh_copy_32b40b48w(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 7U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 7U);
    objc_copyWeak(dst + 0x30, (char *)src + 0x30);
}
void blkh_copy_32b40r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 7U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
}
void blkh_copy_32b40r48r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 7U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
}
void blkh_copy_32b40r48r56r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 7U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
}
void blkh_copy_32b40r48r56r64r72r80r88r96r104r112r120r128r136r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 7U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 8U);
    _Block_object_assign(dst + 0x60, *(void *const *)(src + 0x60), 8U);
    _Block_object_assign(dst + 0x68, *(void *const *)(src + 0x68), 8U);
    _Block_object_assign(dst + 0x70, *(void *const *)(src + 0x70), 8U);
    _Block_object_assign(dst + 0x78, *(void *const *)(src + 0x78), 8U);
    _Block_object_assign(dst + 0x80, *(void *const *)(src + 0x80), 8U);
    _Block_object_assign(dst + 0x88, *(void *const *)(src + 0x88), 8U);
}
void blkh_copy_32o40b(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 7U);
}
void blkh_copy_32o40b48b(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 7U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 7U);
}
void blkh_copy_32o40b48r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 7U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
}
void blkh_copy_32o40o(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
}
void blkh_copy_32o40o48b(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 7U);
}
void blkh_copy_32o40o48b56b(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 7U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 7U);
}
void blkh_copy_32o40o48b56b64r72r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 7U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 7U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
}
void blkh_copy_32o40o48b56r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 7U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
}
void blkh_copy_32o40o48b56w(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 7U);
    objc_copyWeak(dst + 0x38, (char *)src + 0x38);
}
void blkh_copy_32o40o48o(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
}
void blkh_copy_32o40o48o56b(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 7U);
}
void blkh_copy_32o40o48o56b64r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 7U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
}
void blkh_copy_32o40o48o56b64r72r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 7U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
}
void blkh_copy_32o40o48o56o(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
}
void blkh_copy_32o40o48o56o64b(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 7U);
}
void blkh_copy_32o40o48o56o64b72b(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 7U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 7U);
}
void blkh_copy_32o40o48o56o64b72b80b88b96b104r112r120r128r136r144r152r160r168r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 7U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 7U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 7U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 7U);
    _Block_object_assign(dst + 0x60, *(void *const *)(src + 0x60), 7U);
    _Block_object_assign(dst + 0x68, *(void *const *)(src + 0x68), 8U);
    _Block_object_assign(dst + 0x70, *(void *const *)(src + 0x70), 8U);
    _Block_object_assign(dst + 0x78, *(void *const *)(src + 0x78), 8U);
    _Block_object_assign(dst + 0x80, *(void *const *)(src + 0x80), 8U);
    _Block_object_assign(dst + 0x88, *(void *const *)(src + 0x88), 8U);
    _Block_object_assign(dst + 0x90, *(void *const *)(src + 0x90), 8U);
    _Block_object_assign(dst + 0x98, *(void *const *)(src + 0x98), 8U);
    _Block_object_assign(dst + 0xa0, *(void *const *)(src + 0xa0), 8U);
    _Block_object_assign(dst + 0xa8, *(void *const *)(src + 0xa8), 8U);
}
void blkh_copy_32o40o48o56o64b72b80b88b96r104r112r120r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 7U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 7U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 7U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 7U);
    _Block_object_assign(dst + 0x60, *(void *const *)(src + 0x60), 8U);
    _Block_object_assign(dst + 0x68, *(void *const *)(src + 0x68), 8U);
    _Block_object_assign(dst + 0x70, *(void *const *)(src + 0x70), 8U);
    _Block_object_assign(dst + 0x78, *(void *const *)(src + 0x78), 8U);
}
void blkh_copy_32o40o48o56o64b72r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 7U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
}
void blkh_copy_32o40o48o56o64b72r80r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 7U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
}
void blkh_copy_32o40o48o56o64o(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
}
void blkh_copy_32o40o48o56o64o72b(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 7U);
}
void blkh_copy_32o40o48o56o64o72b80b88b96b104r112r120r128r136r144r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 7U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 7U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 7U);
    _Block_object_assign(dst + 0x60, *(void *const *)(src + 0x60), 7U);
    _Block_object_assign(dst + 0x68, *(void *const *)(src + 0x68), 8U);
    _Block_object_assign(dst + 0x70, *(void *const *)(src + 0x70), 8U);
    _Block_object_assign(dst + 0x78, *(void *const *)(src + 0x78), 8U);
    _Block_object_assign(dst + 0x80, *(void *const *)(src + 0x80), 8U);
    _Block_object_assign(dst + 0x88, *(void *const *)(src + 0x88), 8U);
    _Block_object_assign(dst + 0x90, *(void *const *)(src + 0x90), 8U);
}
void blkh_copy_32o40o48o56o64o72b80r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 7U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
}
void blkh_copy_32o40o48o56o64o72o(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 3U);
}
void blkh_copy_32o40o48o56o64o72o80b(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 3U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 7U);
}
void blkh_copy_32o40o48o56o64o72o80b88b96r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 3U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 7U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 7U);
    _Block_object_assign(dst + 0x60, *(void *const *)(src + 0x60), 8U);
}
void blkh_copy_32o40o48o56o64o72o80b88r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 3U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 7U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 8U);
}
void blkh_copy_32o40o48o56o64o72o80o(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 3U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 3U);
}
void blkh_copy_32o40o48o56o64o72o80o88b(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 3U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 3U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 7U);
}
void blkh_copy_32o40o48o56o64o72o80o88b96b104b112b120r128r136r144r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 3U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 3U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 7U);
    _Block_object_assign(dst + 0x60, *(void *const *)(src + 0x60), 7U);
    _Block_object_assign(dst + 0x68, *(void *const *)(src + 0x68), 7U);
    _Block_object_assign(dst + 0x70, *(void *const *)(src + 0x70), 7U);
    _Block_object_assign(dst + 0x78, *(void *const *)(src + 0x78), 8U);
    _Block_object_assign(dst + 0x80, *(void *const *)(src + 0x80), 8U);
    _Block_object_assign(dst + 0x88, *(void *const *)(src + 0x88), 8U);
    _Block_object_assign(dst + 0x90, *(void *const *)(src + 0x90), 8U);
}
void blkh_copy_32o40o48o56o64o72o80o88b96r104r112r120r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 3U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 3U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 7U);
    _Block_object_assign(dst + 0x60, *(void *const *)(src + 0x60), 8U);
    _Block_object_assign(dst + 0x68, *(void *const *)(src + 0x68), 8U);
    _Block_object_assign(dst + 0x70, *(void *const *)(src + 0x70), 8U);
    _Block_object_assign(dst + 0x78, *(void *const *)(src + 0x78), 8U);
}
void blkh_copy_32o40o48o56o64o72o80o88o96b104b112b120b128r136r144r152r160r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 3U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 3U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 3U);
    _Block_object_assign(dst + 0x60, *(void *const *)(src + 0x60), 7U);
    _Block_object_assign(dst + 0x68, *(void *const *)(src + 0x68), 7U);
    _Block_object_assign(dst + 0x70, *(void *const *)(src + 0x70), 7U);
    _Block_object_assign(dst + 0x78, *(void *const *)(src + 0x78), 7U);
    _Block_object_assign(dst + 0x80, *(void *const *)(src + 0x80), 8U);
    _Block_object_assign(dst + 0x88, *(void *const *)(src + 0x88), 8U);
    _Block_object_assign(dst + 0x90, *(void *const *)(src + 0x90), 8U);
    _Block_object_assign(dst + 0x98, *(void *const *)(src + 0x98), 8U);
    _Block_object_assign(dst + 0xa0, *(void *const *)(src + 0xa0), 8U);
}
void blkh_copy_32o40o48o56o64o72o80o88o96o104b112b120b128b136b144r152r160r168r176r184r192r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 3U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 3U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 3U);
    _Block_object_assign(dst + 0x60, *(void *const *)(src + 0x60), 3U);
    _Block_object_assign(dst + 0x68, *(void *const *)(src + 0x68), 7U);
    _Block_object_assign(dst + 0x70, *(void *const *)(src + 0x70), 7U);
    _Block_object_assign(dst + 0x78, *(void *const *)(src + 0x78), 7U);
    _Block_object_assign(dst + 0x80, *(void *const *)(src + 0x80), 7U);
    _Block_object_assign(dst + 0x88, *(void *const *)(src + 0x88), 7U);
    _Block_object_assign(dst + 0x90, *(void *const *)(src + 0x90), 8U);
    _Block_object_assign(dst + 0x98, *(void *const *)(src + 0x98), 8U);
    _Block_object_assign(dst + 0xa0, *(void *const *)(src + 0xa0), 8U);
    _Block_object_assign(dst + 0xa8, *(void *const *)(src + 0xa8), 8U);
    _Block_object_assign(dst + 0xb0, *(void *const *)(src + 0xb0), 8U);
    _Block_object_assign(dst + 0xb8, *(void *const *)(src + 0xb8), 8U);
    _Block_object_assign(dst + 0xc0, *(void *const *)(src + 0xc0), 8U);
}
void blkh_copy_32o40o48o56o64o72o80o88o96o104o112o120o128b136r144r152r160r168r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 3U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 3U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 3U);
    _Block_object_assign(dst + 0x60, *(void *const *)(src + 0x60), 3U);
    _Block_object_assign(dst + 0x68, *(void *const *)(src + 0x68), 3U);
    _Block_object_assign(dst + 0x70, *(void *const *)(src + 0x70), 3U);
    _Block_object_assign(dst + 0x78, *(void *const *)(src + 0x78), 3U);
    _Block_object_assign(dst + 0x80, *(void *const *)(src + 0x80), 7U);
    _Block_object_assign(dst + 0x88, *(void *const *)(src + 0x88), 8U);
    _Block_object_assign(dst + 0x90, *(void *const *)(src + 0x90), 8U);
    _Block_object_assign(dst + 0x98, *(void *const *)(src + 0x98), 8U);
    _Block_object_assign(dst + 0xa0, *(void *const *)(src + 0xa0), 8U);
    _Block_object_assign(dst + 0xa8, *(void *const *)(src + 0xa8), 8U);
}
void blkh_copy_32o40o48o56o64o72o80r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 3U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
}
void blkh_copy_32o40o48o56o64o72o80r88r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 3U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 8U);
}
void blkh_copy_32o40o48o56o64o72r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 3U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
}
void blkh_copy_32o40o48o56o64r72r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
}
void blkh_copy_32o40o48o56o64r72r80r88r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 8U);
}
void blkh_copy_32o40o48o56o64r72r80r88r96r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 8U);
    _Block_object_assign(dst + 0x60, *(void *const *)(src + 0x60), 8U);
}
void blkh_copy_32o40o48o56r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
}
void blkh_copy_32o40o48o56r64r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
}
void blkh_copy_32o40o48o56r64r72r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
}
void blkh_copy_32o40o48o56r64r72r80r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
}
void blkh_copy_32o40o48r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
}
void blkh_copy_32o40o48r56r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
}
void blkh_copy_32o40o48r56r64r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
}
void blkh_copy_32o40o48r56r64r72r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
}
void blkh_copy_32o40o48r56r64r72r80r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
}
void blkh_copy_32o40o48r56r64r72r80r88r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 8U);
}
void blkh_copy_32o40r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
}
void blkh_copy_32o40r48r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
}
void blkh_copy_32o40r48r56r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
}
void blkh_copy_32o40r48r56r64r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
}
void blkh_copy_32r40r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 8U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
}
void blkh_copy_32r40r48r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 8U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
}
void blkh_copy_32r40r48r56r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 8U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
}
void blkh_copy_32r40r48r56r64r72r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 8U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
}
void blkh_copy_32r40r48r56r64r72r80r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 8U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
}
void blkh_copy_32r40r48r56r64r72r80r88r96r104r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 8U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 8U);
    _Block_object_assign(dst + 0x60, *(void *const *)(src + 0x60), 8U);
    _Block_object_assign(dst + 0x68, *(void *const *)(src + 0x68), 8U);
}
void blkh_copy_32r40r48r56r64r72r80r88r96r104r112r120r(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 8U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 8U);
    _Block_object_assign(dst + 0x60, *(void *const *)(src + 0x60), 8U);
    _Block_object_assign(dst + 0x68, *(void *const *)(src + 0x68), 8U);
    _Block_object_assign(dst + 0x70, *(void *const *)(src + 0x70), 8U);
    _Block_object_assign(dst + 0x78, *(void *const *)(src + 0x78), 8U);
}
void blkh_copy_32s(char *dst, const char *src) {
    (void)dst;
    objc_retain(*(void *const *)(src + 0x20));
}
void blkh_copy_32s40b(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 7U);
}
void blkh_copy_32s40b48b(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 7U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 7U);
}
void blkh_copy_32s40b48r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 7U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
}
void blkh_copy_32s40b48r56r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 7U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
}
void blkh_copy_32s40b48w(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 7U);
    objc_copyWeak(dst + 0x30, (char *)src + 0x30);
}
void blkh_copy_32s40r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
}
void blkh_copy_32s40r48r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
}
void blkh_copy_32s40r48r56r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
}
void blkh_copy_32s40r48r56r64r72r80r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
}
void blkh_copy_32s40r48r56r64r72r80r88r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 8U);
}
void blkh_copy_32s40r48r56r64r72r80r88r96r104r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 8U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 8U);
    _Block_object_assign(dst + 0x60, *(void *const *)(src + 0x60), 8U);
    _Block_object_assign(dst + 0x68, *(void *const *)(src + 0x68), 8U);
}
void blkh_copy_32s40s(char *dst, const char *src) {
    (void)dst;
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
}
void blkh_copy_32s40s48b(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 7U);
}
void blkh_copy_32s40s48b56b(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 7U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 7U);
}
void blkh_copy_32s40s48b56r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 7U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
}
void blkh_copy_32s40s48b56r64r72r80r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 7U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
}
void blkh_copy_32s40s48b56w(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 7U);
    objc_copyWeak(dst + 0x38, (char *)src + 0x38);
}
void blkh_copy_32s40s48r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
}
void blkh_copy_32s40s48r56r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
}
void blkh_copy_32s40s48r56r64r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 8U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
}
void blkh_copy_32s40s48s(char *dst, const char *src) {
    (void)dst;
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
}
void blkh_copy_32s40s48s56b(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 7U);
}
void blkh_copy_32s40s48s56r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
}
void blkh_copy_32s40s48s56r64r72r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
}
void blkh_copy_32s40s48s56r64r72r80r88r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 8U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 8U);
}
void blkh_copy_32s40s48s56s(char *dst, const char *src) {
    (void)dst;
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
    objc_retain(*(void *const *)(src + 0x38));
}
void blkh_copy_32s40s48s56s64b(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
    objc_retain(*(void *const *)(src + 0x38));
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 7U);
}
void blkh_copy_32s40s48s56s64r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
    objc_retain(*(void *const *)(src + 0x38));
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
}
void blkh_copy_32s40s48s56s64r72r80r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
    objc_retain(*(void *const *)(src + 0x38));
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
}
void blkh_copy_32s40s48s56s64s(char *dst, const char *src) {
    (void)dst;
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
    objc_retain(*(void *const *)(src + 0x38));
    objc_retain(*(void *const *)(src + 0x40));
}
void blkh_copy_32s40s48s56s64s72b(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
    objc_retain(*(void *const *)(src + 0x38));
    objc_retain(*(void *const *)(src + 0x40));
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 7U);
}
void blkh_copy_32s40s48s56s64s72s(char *dst, const char *src) {
    (void)dst;
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
    objc_retain(*(void *const *)(src + 0x38));
    objc_retain(*(void *const *)(src + 0x40));
    objc_retain(*(void *const *)(src + 0x48));
}
void blkh_copy_32s40s48s56s64s72s80b88r(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
    objc_retain(*(void *const *)(src + 0x38));
    objc_retain(*(void *const *)(src + 0x40));
    objc_retain(*(void *const *)(src + 0x48));
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 7U);
    _Block_object_assign(dst + 0x58, *(void *const *)(src + 0x58), 8U);
}
void blkh_copy_32s40s48s56s64s72s80s88s(char *dst, const char *src) {
    (void)dst;
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
    objc_retain(*(void *const *)(src + 0x38));
    objc_retain(*(void *const *)(src + 0x40));
    objc_retain(*(void *const *)(src + 0x48));
    objc_retain(*(void *const *)(src + 0x50));
    objc_retain(*(void *const *)(src + 0x58));
}
void blkh_copy_32s40s48s56w(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_retain(*(void *const *)(src + 0x30));
    objc_copyWeak(dst + 0x38, (char *)src + 0x38);
}
void blkh_copy_32s40s48w(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_retain(*(void *const *)(src + 0x28));
    objc_copyWeak(dst + 0x30, (char *)src + 0x30);
}
void blkh_copy_32s40w(char *dst, const char *src) {
    objc_retain(*(void *const *)(src + 0x20));
    objc_copyWeak(dst + 0x28, (char *)src + 0x28);
}
void blkh_copy_32w(char *dst, const char *src) {
    objc_copyWeak(dst + 0x20, (char *)src + 0x20);
}
void blkh_destroy_std_32b(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x20), 7U);
}
void blkh_destroy_std_32b40b(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x28), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 7U);
}
void blkh_destroy_std_32b40b48r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 7U);
}
void blkh_destroy_std_32b40r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 7U);
}
void blkh_destroy_std_32b40r48r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 7U);
}
void blkh_destroy_std_32b40r48r56r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 7U);
}
void blkh_destroy_std_32b40r48r56r64r72r80r88r96r104r112r120r128r136r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x88), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x80), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x78), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x70), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x68), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x60), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 7U);
}
void blkh_destroy_std_32o(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40b(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x28), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40b48b(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x30), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40b48r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48b(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x30), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48b56b(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48b56b64r72r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48b56r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48b56w(const char *src) {
    objc_destroyWeak((char *)src + 0x38);
    _Block_object_dispose(*(void *const *)(src + 0x30), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56b(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56b64r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56b64r72r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64b(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x40), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64b72b(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x48), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64b72b80b88b96b104r112r120r128r136r144r152r160r168r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0xa8), 8U);
    _Block_object_dispose(*(void *const *)(src + 0xa0), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x98), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x90), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x88), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x80), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x78), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x70), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x68), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x60), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64b72b80b88b96r104r112r120r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x78), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x70), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x68), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x60), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64b72r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64b72r80r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72b(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x48), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72b80b88b96b104r112r120r128r136r144r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x90), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x88), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x80), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x78), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x70), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x68), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x60), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72b80r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72o(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x48), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72o80b(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x50), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72o80b88b96r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x60), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72o80b88r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72o80o(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x50), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72o80o88b(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x58), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72o80o88b96b104b112b120r128r136r144r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x90), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x88), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x80), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x78), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x70), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x68), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x60), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72o80o88b96r104r112r120r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x78), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x70), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x68), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x60), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72o80o88o96b104b112b120b128r136r144r152r160r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0xa0), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x98), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x90), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x88), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x80), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x78), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x70), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x68), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x60), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72o80o88o96o104b112b120b128b136b144r152r160r168r176r184r192r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0xc0), 8U);
    _Block_object_dispose(*(void *const *)(src + 0xb8), 8U);
    _Block_object_dispose(*(void *const *)(src + 0xb0), 8U);
    _Block_object_dispose(*(void *const *)(src + 0xa8), 8U);
    _Block_object_dispose(*(void *const *)(src + 0xa0), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x98), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x90), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x88), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x80), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x78), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x70), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x68), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x60), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72o80o88o96o104o112o120o128b136r144r152r160r168r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0xa8), 8U);
    _Block_object_dispose(*(void *const *)(src + 0xa0), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x98), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x90), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x88), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x80), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x78), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x70), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x68), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x60), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72o80r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72o80r88r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64o72r80r88r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64r72r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64r72r80r88r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56o64r72r80r88r96r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x60), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56r64r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56r64r72r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56r64r72r80r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56r64r72r80r88r96r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x60), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48r56r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48r56r64r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48r56r64r72r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48r56r64r72r80r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48r56r64r72r80r88r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40r48r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40r48r56r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40r48r56r64r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x20), 8U);
}
void blkh_destroy_std_32r40r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 8U);
}
void blkh_destroy_std_32r40r48r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 8U);
}
void blkh_destroy_std_32r40r48r56r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 8U);
}
void blkh_destroy_std_32r40r48r56r64r72r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 8U);
}
void blkh_destroy_std_32r40r48r56r64r72r80r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 8U);
}
void blkh_destroy_std_32r40r48r56r64r72r80r88r96r104r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x68), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x60), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 8U);
}
void blkh_destroy_std_32r40r48r56r64r72r80r88r96r104r112r120r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x78), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x70), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x68), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x60), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 8U);
}
void blkh_destroy_rel_32s(const char *src) {
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s(const char *src) {
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40r48r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40r48r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40r48r56r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40r48r56r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40r48r56r64r72r80r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40r48r56r64r72r80r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40r48r56r64r72r80r88r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40r48r56r64r72r80r88r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40r48r56r64r72r80r88r96r104r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x68), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x60), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40r48r56r64r72r80r88r96r104r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x68), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x60), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s(const char *src) {
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s(const char *src) {
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48r56r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48r56r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48r56r64r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48r56r64r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 8U);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48s(const char *src) {
    objc_release(*(void *const *)(src + 0x30));
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48s(const char *src) {
    objc_storeStrong((char *)src + 0x30, nullptr);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48s56r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    objc_release(*(void *const *)(src + 0x30));
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48s56r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    objc_storeStrong((char *)src + 0x30, nullptr);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48s56r64r72r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    objc_release(*(void *const *)(src + 0x30));
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48s56r64r72r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    objc_storeStrong((char *)src + 0x30, nullptr);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48s56r64r72r80r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    objc_release(*(void *const *)(src + 0x30));
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48s56r64r72r80r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    objc_storeStrong((char *)src + 0x30, nullptr);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48s56r64r72r80r88r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    objc_release(*(void *const *)(src + 0x30));
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48s56r64r72r80r88r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    objc_storeStrong((char *)src + 0x30, nullptr);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48s56s(const char *src) {
    objc_release(*(void *const *)(src + 0x38));
    objc_release(*(void *const *)(src + 0x30));
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48s56s(const char *src) {
    objc_storeStrong((char *)src + 0x38, nullptr);
    objc_storeStrong((char *)src + 0x30, nullptr);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48s56s64r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    objc_release(*(void *const *)(src + 0x38));
    objc_release(*(void *const *)(src + 0x30));
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48s56s64r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    objc_storeStrong((char *)src + 0x38, nullptr);
    objc_storeStrong((char *)src + 0x30, nullptr);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48s56s64r72r80r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    objc_release(*(void *const *)(src + 0x38));
    objc_release(*(void *const *)(src + 0x30));
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48s56s64r72r80r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    objc_storeStrong((char *)src + 0x38, nullptr);
    objc_storeStrong((char *)src + 0x30, nullptr);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48s56s64s(const char *src) {
    objc_release(*(void *const *)(src + 0x40));
    objc_release(*(void *const *)(src + 0x38));
    objc_release(*(void *const *)(src + 0x30));
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48s56s64s(const char *src) {
    objc_storeStrong((char *)src + 0x40, nullptr);
    objc_storeStrong((char *)src + 0x38, nullptr);
    objc_storeStrong((char *)src + 0x30, nullptr);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48s56s64s72s(const char *src) {
    objc_release(*(void *const *)(src + 0x48));
    objc_release(*(void *const *)(src + 0x40));
    objc_release(*(void *const *)(src + 0x38));
    objc_release(*(void *const *)(src + 0x30));
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48s56s64s72s(const char *src) {
    objc_storeStrong((char *)src + 0x48, nullptr);
    objc_storeStrong((char *)src + 0x40, nullptr);
    objc_storeStrong((char *)src + 0x38, nullptr);
    objc_storeStrong((char *)src + 0x30, nullptr);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48s56s64s72s80s88r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    objc_release(*(void *const *)(src + 0x50));
    objc_release(*(void *const *)(src + 0x48));
    objc_release(*(void *const *)(src + 0x40));
    objc_release(*(void *const *)(src + 0x38));
    objc_release(*(void *const *)(src + 0x30));
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48s56s64s72s80s88r(const char *src) {
    _Block_object_dispose(*(void *const *)(src + 0x58), 8U);
    objc_storeStrong((char *)src + 0x50, nullptr);
    objc_storeStrong((char *)src + 0x48, nullptr);
    objc_storeStrong((char *)src + 0x40, nullptr);
    objc_storeStrong((char *)src + 0x38, nullptr);
    objc_storeStrong((char *)src + 0x30, nullptr);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48s56s64s72s80s88s(const char *src) {
    objc_release(*(void *const *)(src + 0x58));
    objc_release(*(void *const *)(src + 0x50));
    objc_release(*(void *const *)(src + 0x48));
    objc_release(*(void *const *)(src + 0x40));
    objc_release(*(void *const *)(src + 0x38));
    objc_release(*(void *const *)(src + 0x30));
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48s56s64s72s80s88s(const char *src) {
    objc_storeStrong((char *)src + 0x58, nullptr);
    objc_storeStrong((char *)src + 0x50, nullptr);
    objc_storeStrong((char *)src + 0x48, nullptr);
    objc_storeStrong((char *)src + 0x40, nullptr);
    objc_storeStrong((char *)src + 0x38, nullptr);
    objc_storeStrong((char *)src + 0x30, nullptr);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48s56w(const char *src) {
    objc_destroyWeak((char *)src + 0x38);
    objc_release(*(void *const *)(src + 0x30));
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48s56w(const char *src) {
    objc_destroyWeak((char *)src + 0x38);
    objc_storeStrong((char *)src + 0x30, nullptr);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40s48w(const char *src) {
    objc_destroyWeak((char *)src + 0x30);
    objc_release(*(void *const *)(src + 0x28));
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40s48w(const char *src) {
    objc_destroyWeak((char *)src + 0x30);
    objc_storeStrong((char *)src + 0x28, nullptr);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_rel_32s40w(const char *src) {
    objc_destroyWeak((char *)src + 0x28);
    objc_release(*(void *const *)(src + 0x20));
}
void blkh_destroy_ss_32s40w(const char *src) {
    objc_destroyWeak((char *)src + 0x28);
    objc_storeStrong((char *)src + 0x20, nullptr);
}
void blkh_destroy_std_32b40r64w(const char *src) {
    objc_destroyWeak((char *)src + 0x40);
    _Block_object_dispose(*(void *const *)(src + 0x28), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 7U);
}
void blkh_destroy_std_32o40b56w(const char *src) {
    objc_destroyWeak((char *)src + 0x38);
    _Block_object_dispose(*(void *const *)(src + 0x28), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o48o56r80w(const char *src) {
    objc_destroyWeak((char *)src + 0x50);
    _Block_object_dispose(*(void *const *)(src + 0x38), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32o40o56w(const char *src) {
    objc_destroyWeak((char *)src + 0x38);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void blkh_destroy_std_32w(const char *src) {
    objc_destroyWeak((char *)src + 0x20);
}
}
