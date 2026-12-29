/* Instruction-matching decompilation of 26B131-arm64e IOGPU.framework (IOGPU.macho)
 * (Apple's user-space IOGPU Metal runtime: IOGPUMetalDevice, IOGPUMetalResource,
 * IOGPUMetalBlitCommandEncoder, IOGPUMetalIndirectCommandBuffer,
 * IOGPUMetalCommandBuffer / IOGPUMetalHeap failure reporters, dispatch_once
 * type-ID cold initializers, and IOGPUMetal* entrypoints).
 */

#define nil ((id)0)
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;
using dispatch_once_t = long long;
using BOOL = bool;

__attribute__((objc_root_class))
@interface NSObject {
    Class isa;
}
@end

extern "C" {
void dispatch_once(dispatch_once_t *pred, const void *block);
void MTLReportFailure(uint64_t kind, const char *func, uint32_t line, id msg);
id objc_msgSend_newTiledTexture_flags(id self, void *u, const void *bytes, size_t len, uint64_t flags, id dealloc, id desc, size_t off, size_t bpr);
id objc_msgSend_initResource_flags(id self, void *u, id dev, uint64_t flags, uint64_t opts, const void *args, uint32_t sz);
void objc_msgSend_doesNotRecognizeSelector(id self, void *u, SEL s);
uint64_t objc_msgSend_tail_1(id self);

__attribute__((visibility("hidden"))) extern dispatch_once_t g_iogpuOnce;
__attribute__((visibility("hidden"))) extern const char s_iogpuOnceBlock[];
__attribute__((visibility("hidden"))) extern const char s_iogpuFailMsg[];
}

@interface IOGPUMetalDevice : NSObject
- (id)newTiledTextureWithBytesNoCopy:(const void *)bytes length:(size_t)len deallocator:(id)dealloc descriptor:(id)desc offset:(size_t)off bytesPerRow:(size_t)bpr;
@end

@implementation IOGPUMetalDevice
- (id)newTiledTextureWithBytesNoCopy:(const void *)bytes length:(size_t)len deallocator:(id)dealloc descriptor:(id)desc offset:(size_t)off bytesPerRow:(size_t)bpr {
    void *u;
    return objc_msgSend_newTiledTexture_flags(self, u, bytes, len, 0, dealloc, desc, off, bpr);
}
@end

@interface IOGPUMetalResource : NSObject
- (instancetype)initWithDevice:(id)dev options:(uint64_t)opts args:(const void *)args argsSize:(uint32_t)sz;
@end

@implementation IOGPUMetalResource
- (instancetype)initWithDevice:(id)dev options:(uint64_t)opts args:(const void *)args argsSize:(uint32_t)sz {
    void *u;
    return objc_msgSend_initResource_flags(self, u, dev, 0, opts, args, sz);
}
@end

extern "C" {
void iogpu_dispatch_once_cold(void) {
    dispatch_once(&g_iogpuOnce, s_iogpuOnceBlock);
}

void iogpu_dnrs_void(id self, SEL _cmd) {
    void *u;
    objc_msgSend_doesNotRecognizeSelector(self, u, _cmd);
}

uint64_t iogpu_tail_fwd(id self) {
    return objc_msgSend_tail_1(self);
}

#define IOGPU_REPORT_FAIL(name, line) \
void name(void) { MTLReportFailure(0, #name, (line), (id)s_iogpuFailMsg); }

IOGPU_REPORT_FAIL(iogpu_fail_0x16, 0x16)
IOGPU_REPORT_FAIL(iogpu_fail_0x22, 0x22)
IOGPU_REPORT_FAIL(iogpu_fail_0x55, 0x55)
IOGPU_REPORT_FAIL(iogpu_fail_0xd6, 0xd6)
IOGPU_REPORT_FAIL(iogpu_fail_0xd8, 0xd8)
IOGPU_REPORT_FAIL(iogpu_fail_0x393, 0x393)
IOGPU_REPORT_FAIL(iogpu_fail_0x39b, 0x39b)
IOGPU_REPORT_FAIL(iogpu_fail_0x3a6, 0x3a6)
IOGPU_REPORT_FAIL(iogpu_fail_0x3b1, 0x3b1)
IOGPU_REPORT_FAIL(iogpu_fail_0x3bc, 0x3bc)
IOGPU_REPORT_FAIL(iogpu_fail_0x3c7, 0x3c7)
IOGPU_REPORT_FAIL(iogpu_fail_0x475, 0x475)
IOGPU_REPORT_FAIL(iogpu_fail_0x48b, 0x48b)
IOGPU_REPORT_FAIL(iogpu_fail_0x4aa, 0x4aa)
IOGPU_REPORT_FAIL(iogpu_fail_0x4b5, 0x4b5)
IOGPU_REPORT_FAIL(iogpu_fail_0x4c1, 0x4c1)
IOGPU_REPORT_FAIL(iogpu_fail_0x4cc, 0x4cc)
IOGPU_REPORT_FAIL(iogpu_fail_0x4d7, 0x4d7)
IOGPU_REPORT_FAIL(iogpu_fail_0x4e2, 0x4e2)
IOGPU_REPORT_FAIL(iogpu_fail_0x4ed, 0x4ed)
}
