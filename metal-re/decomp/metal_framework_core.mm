/* Instruction-matching decompilation of 26B131-arm64e Metal.framework (Metal.macho)
 * (Apple's core Metal runtime: _MTLDevice::supportsFamily:, MTLIOAccelResource,
 * _MTLRasterizationRateMap::physicalSizeForLayer:, MTLCompilerTaskInternal::setStatus,
 * MultiLevel*Cache deleting destructors & initializers, MTLPipelineLibrarySerializer,
 * flatbuffers::DefaultAllocator, and core descriptor/device entrypoints).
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

struct MTLSize {
    size_t width;
    size_t height;
    size_t depth;
};

extern "C" {
void operator_delete_typed(void *p, uint64_t type_id);
void dispatch_once(dispatch_once_t *pred, const void *block);
BOOL objc_msgSend_supportsFamily_table(id self, void *u, uint64_t family, const void *beg, long count);
id objc_msgSend_initWithDevice_flags(id self, void *u, id dev, uint64_t flags, uint64_t opts, const void *args, uint32_t sz);
void objc_msgSend_setStatus(id task, void *u, uint64_t status);
MTLSize objc_msgSend_physicalSizeForLayer_impl(id self, void *u, size_t layer);
void objc_msgSend_updateArchiverId(id obj, void *u, uint64_t zero, id key, uint64_t a3);
void objc_msgSend_addElement(id obj, void *u, id val, id key);
id objc_alloc(Class cls);
void objc_msgSend_doesNotRecognizeSelector(id self, void *u, SEL s);

__attribute__((visibility("hidden"))) extern dispatch_once_t g_mlBinCacheOnce;
__attribute__((visibility("hidden"))) extern dispatch_once_t g_mlBinFSCacheOnce;
__attribute__((visibility("hidden"))) extern const char s_mlBinCacheBlock[];
__attribute__((visibility("hidden"))) extern const char s_mlBinFSCacheBlock[];
}

@interface _MTLDevice : NSObject {
    uint64_t _pad[0x280 / 8];
    const uint64_t *_familyBeg; /* +0x288 */
    const uint64_t *_familyEnd; /* +0x290 */
}
- (BOOL)supportsFamily:(uint64_t)family;
@end

@implementation _MTLDevice
- (BOOL)supportsFamily:(uint64_t)family {
    void *u;
    return objc_msgSend_supportsFamily_table(self, u, family, _familyBeg, _familyEnd - _familyBeg);
}
@end

@interface _MTLDeviceFeatureQueries : NSObject
- (void)validate;
@end
@implementation _MTLDeviceFeatureQueries
- (void)validate {}
@end

@interface MTLIOAccelResource : NSObject
- (instancetype)initWithDevice:(id)dev options:(uint64_t)opts args:(const void *)args argsSize:(uint32_t)sz;
@end

@implementation MTLIOAccelResource
- (instancetype)initWithDevice:(id)dev options:(uint64_t)opts args:(const void *)args argsSize:(uint32_t)sz {
    void *u;
    return objc_msgSend_initWithDevice_flags(self, u, dev, 0, opts, args, sz);
}
@end

@interface _MTLRasterizationRateMap : NSObject
- (MTLSize)physicalSizeForLayer:(size_t)layer;
@end

@implementation _MTLRasterizationRateMap
- (MTLSize)physicalSizeForLayer:(size_t)layer {
    if (self) {
        void *u;
        return objc_msgSend_physicalSizeForLayer_impl(self, u, layer);
    }
    return { 0, 0, 0 };
}
@end

extern "C" {
void mtl_compiler_task_set_status(const void *self, uint64_t status) {
    id task = *(id const *)((const char *)self + 0x10);
    if (task) {
        void *u;
        objc_msgSend_setStatus(task, u, status);
    }
}

void mtl_airnt_cache_update_archiver_id(const void *self, id key, uint64_t a3) {
    id obj = *(id const *)((const char *)self + 0x38);
    void *u;
    objc_msgSend_updateArchiverId(obj, u, 0, key, a3);
}

void mtl_legacy_cache_add_element(const void *self, id key, id val) {
    id obj = *(id const *)((const char *)self + 0x38);
    if (obj) {
        void *u;
        objc_msgSend_addElement(obj, u, val, key);
    }
}

void mtl_bin_cache_init(void) {
    dispatch_once(&g_mlBinCacheOnce, s_mlBinCacheBlock);
}

void mtl_bin_fs_cache_init(void) {
    dispatch_once(&g_mlBinFSCacheOnce, s_mlBinFSCacheBlock);
}

#define MTL_DEL_D0(name, tid) \
void name(void *p) { operator_delete_typed(p, (tid)); }

MTL_DEL_D0(mtl_d0_cache_base, 0x010a1c40a28ec2f6ULL)
MTL_DEL_D0(mtl_d0_bin_fs_cache, 0x010a1c404df9a4d8ULL)
MTL_DEL_D0(mtl_d0_airnt_cache, 0x010a1c40c67e82e1ULL)
MTL_DEL_D0(mtl_d0_air_cache, 0x010a1c404ff4bd8fULL)
MTL_DEL_D0(mtl_d0_func_cache, 0x010a1c4088ee2109ULL)
MTL_DEL_D0(mtl_d0_json_ser, 0x010a1c40568afb2fULL)
MTL_DEL_D0(mtl_d0_bin_ser, 0x010a1c409be6959dULL)
MTL_DEL_D0(mtl_d0_fb_alloc, 0x00021c40b8603338ULL)
MTL_DEL_D0(mtl_d0_regex_loop, 0x000a1c40bd48d6d6ULL)
MTL_DEL_D0(mtl_d0_bvh_func, 0x01081c40803f642bULL)

id mtl_desc_alloc(Class cls) { return objc_alloc(cls); }
void mtl_dnrs_void(id self, SEL _cmd) { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
}
