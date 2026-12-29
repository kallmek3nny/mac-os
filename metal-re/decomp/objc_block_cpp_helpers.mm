/* Instruction-matching Objective-C++ decompilation of C++-capture
 * RetainedObjCPointer<T> Block copy & destroy helpers across all 8 26B131-arm64e
 * Apple Silicon AGX GPU drivers (M1-M6 & A19/A20 Pro) and Metal frameworks.
 */

using uint32_t = unsigned int;

extern "C" {
void _Block_object_assign(void *dst, const void *src, uint32_t flags);
void _Block_object_dispose(const void *src, uint32_t flags);
void *objc_retain(void *obj);
void objc_release(void *obj);

void rblk_c_a20_3_a28_3_a30_3_a38_3_a40_7_a48_8_a50_8_r60_0(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 3U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 7U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    _Block_object_assign(dst + 0x50, *(void *const *)(src + 0x50), 8U);
    *(void **)(dst + 0x60) = objc_retain(*(void *const *)(src + 0x60));
}
void rblk_c_a20_3_a28_3_a30_3_a38_7_a40_8_a48_8_r58_0(char *dst, const char *src) {
    _Block_object_assign(dst + 0x20, *(void *const *)(src + 0x20), 3U);
    _Block_object_assign(dst + 0x28, *(void *const *)(src + 0x28), 3U);
    _Block_object_assign(dst + 0x30, *(void *const *)(src + 0x30), 3U);
    _Block_object_assign(dst + 0x38, *(void *const *)(src + 0x38), 7U);
    _Block_object_assign(dst + 0x40, *(void *const *)(src + 0x40), 8U);
    _Block_object_assign(dst + 0x48, *(void *const *)(src + 0x48), 8U);
    *(void **)(dst + 0x58) = objc_retain(*(void *const *)(src + 0x58));
}
void rblk_d_r58_0_d48_8_d40_8_d38_7_d30_3_d28_3_d20_3(const char *src) {
    objc_release(*(void *const *)(src + 0x58));
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
void rblk_d_r60_0_d50_8_d48_8_d40_7_d38_3_d30_3_d28_3_d20_3(const char *src) {
    objc_release(*(void *const *)(src + 0x60));
    _Block_object_dispose(*(void *const *)(src + 0x50), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x48), 8U);
    _Block_object_dispose(*(void *const *)(src + 0x40), 7U);
    _Block_object_dispose(*(void *const *)(src + 0x38), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x30), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x28), 3U);
    _Block_object_dispose(*(void *const *)(src + 0x20), 3U);
}
}
