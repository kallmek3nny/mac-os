/* Instruction-matching decompilation of 26B131-arm64e MTL3On4.framework
 * (Apple's macOS 27 Metal 3 on Metal 4 compatibility layer: MTL3On4ResourceHazardMap,
 * MTL3On4ResourceFencePool, MTL3On4Context, MTL3On4GlobalCommandBufferManager,
 * MTL3On4CommandQueue, MTL3On4CommandBuffer, MTL3On4CommandEncoder,
 * MTL3On4BlitCommandEncoder, MTL3On4ComputeCommandEncoder, and runtime helpers).
 */

#define nil ((id)0)
using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using uintptr_t = unsigned long;
using size_t = unsigned long;
using dispatch_once_t = long long;
using BOOL = bool;

__attribute__((objc_root_class))
@interface NSObject {
    Class isa;
}
@end

@interface _MTLCommandQueue : NSObject
@end

@interface _MTLCommandBuffer : NSObject
@end

@interface _MTLCommandEncoder : NSObject
@end

@protocol MTLAllocation
@end

struct FencePair {
    id first;
    id second;
};

struct HazardShard {
    uint8_t bytes[144];
};

class MTL3On4ResourceHazardMap {
public:
    HazardShard shards[16];

    MTL3On4ResourceHazardMap();
    HazardShard *shardForAllocation(id<MTLAllocation> alloc);
    uint32_t shardIndexForAllocation(id<MTLAllocation> alloc) const;
    void fencesForAllocation(id<MTLAllocation> alloc, bool incRef);
    void notifyAllocationComplete(id<MTLAllocation> alloc);
};

__attribute__((noinline)) MTL3On4ResourceHazardMap::MTL3On4ResourceHazardMap() {
    extern void hazard_map_ctor_body(void *);
    hazard_map_ctor_body(this);
}

HazardShard *MTL3On4ResourceHazardMap::shardForAllocation(id<MTLAllocation> alloc) {
    return &shards[((uintptr_t)alloc >> 4) & 0xfu];
}

uint32_t MTL3On4ResourceHazardMap::shardIndexForAllocation(id<MTLAllocation> alloc) const {
    return (uint32_t)(((uintptr_t)alloc >> 4) & 0xfu);
}

class MTL3On4ResourceFencePool {
public:
    void *pad0;
    FencePair *slots;
    uint8_t rest[92 - 16];

    MTL3On4ResourceFencePool();
    ~MTL3On4ResourceFencePool();
    FencePair fencesAtSlot(uint32_t slot) const;
};

MTL3On4ResourceFencePool::MTL3On4ResourceFencePool() {
    __builtin_memset((void *)this, 0, 0x5c);
}

__attribute__((noinline)) MTL3On4ResourceFencePool::~MTL3On4ResourceFencePool() {
    extern void fence_pool_dtor_body(void *);
    fence_pool_dtor_body(this);
}

FencePair MTL3On4ResourceFencePool::fencesAtSlot(uint32_t slot) const {
    return slots[slot];
}

extern "C" {
void objc_msgSend_doesNotRecognizeSelector(id obj, void *sel_unused, SEL s);
void objc_setProperty_nonatomic_copy(id self, SEL _cmd, id val, long offset);
id objc_opt_new(Class cls);
void _Block_object_assign(void *dst, const void *src, int flags);
void _Block_object_dispose(const void *obj, int flags);
void dispatch_once(dispatch_once_t *pred, const void *block);
void *__cxa_begin_catch(void *ex);
[[noreturn]] void _ZSt9terminatev(void);
[[noreturn]] void _ZNSt3__120__throw_length_errorB9nqe220106EPKc(const char *msg);
void hashtable_dtor(void *ht);
id objc_msgSend_initWithQueue_retain(id self, void *sel_unused, id queue, BOOL retain);
void objc_msgSend_encodeSignalEvent(id self, void *sel_unused, id ev, uint64_t val);
void *objc_msgSend_allocateTransient_align(id self, void *sel_unused, size_t len, uint32_t align);
id objc_msgSend_initCompute_extra(id self, void *sel_unused, id cb, id enc, id argTab, id resSet, id extra);
__attribute__((cold)) void sharedInstance_cold_init(void);

__attribute__((visibility("hidden"))) extern dispatch_once_t g_sharedMgrOnce;
__attribute__((visibility("hidden"))) extern id g_sharedMgr;
__attribute__((visibility("hidden"))) extern Class s_clsGlobalMgr;
}

static const unsigned long s_shared_mgr_block[4] = {0};

extern "C" {
void __copy_helper_block_e8_32o(void *dst, const void *src) {
    _Block_object_assign((char *)dst + 0x20, *(void *const *)((const char *)src + 0x20), 3);
}

void __destroy_helper_block_e8_32o(const void *src) {
    _Block_object_dispose(*(void *const *)((const char *)src + 0x20), 3);
}

[[noreturn]] void __clang_call_terminate(void *ex) {
    __cxa_begin_catch(ex);
    _ZSt9terminatev();
}

void __51__MTL3On4GlobalCommandBufferManager_sharedInstance__block_invoke(void) {
    g_sharedMgr = objc_opt_new(s_clsGlobalMgr);
}

void sharedInstance_cold_1(void) {
    dispatch_once(&g_sharedMgrOnce, s_shared_mgr_block);
}
}

namespace std {
inline namespace __1 {
template <class T> struct allocator {};
template <class T, class A>
class vector {
public:
    [[noreturn]] void __throw_length_error() const __attribute__((abi_tag("nqe220106")));
};
template <>
[[noreturn]] void vector<uint32_t, allocator<uint32_t>>::__throw_length_error() const {
    _ZNSt3__120__throw_length_errorB9nqe220106EPKc("vector");
}
}
}

struct GlobalMgrHashTable {
    uint64_t w[4];
    float maxLoad;
    GlobalMgrHashTable() : w{0, 0, 0, 0}, maxLoad(1.0f) {}
    ~GlobalMgrHashTable() { hashtable_dtor(this); }
};

@interface MTL3On4GlobalCommandBufferManager : NSObject {
    GlobalMgrHashTable _map;
}
+ (instancetype)sharedInstance;
@end

@implementation MTL3On4GlobalCommandBufferManager
+ (instancetype)sharedInstance {
    if (__builtin_expect(g_sharedMgrOnce != -1, 0))
        sharedInstance_cold_init();
    return g_sharedMgr;
}
@end

struct ZeroVec24 {
    void *a;
    void *b;
    void *c;
    ZeroVec24() : a(nullptr), b(nullptr), c(nullptr) {}
};

@interface MTL3On4Context : NSObject {
    uint8_t pad0[0x10];
    ZeroVec24 _v1;
    uint8_t pad1[0x08];
    ZeroVec24 _v2;
    MTL3On4ResourceHazardMap _hazardMap;
}
- (void)fencesForAllocation:(id<MTLAllocation>)alloc incrementReferenceCount:(bool)inc;
- (void)notifyAllocationComplete:(id<MTLAllocation>)alloc;
@end

@implementation MTL3On4Context
- (void)fencesForAllocation:(id<MTLAllocation>)alloc incrementReferenceCount:(bool)inc {
    _hazardMap.fencesForAllocation(alloc, inc);
}
- (void)notifyAllocationComplete:(id<MTLAllocation>)alloc {
    _hazardMap.notifyAllocationComplete(alloc);
}
@end


@interface MTL3On4CommandQueue : _MTLCommandQueue
@end

@implementation MTL3On4CommandQueue
- (BOOL)isOpenGLQueue { return 0; }
- (uint64_t)StatOptions { return 0; }
- (uint64_t)StatLocations { return 0; }
- (void)insertDebugCaptureBoundary { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setSubmissionQueue:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (uint64_t)completionQueue { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (void)setCompletionQueue:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (uint64_t)qosLevel { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)commitQueue { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (BOOL)commitSynchronously { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (BOOL)disableCrossQueueHazardTracking { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (void)finish { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (BOOL)skipRender { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (void)setSkipRender:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (BOOL)executionEnabled { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (void)setExecutionEnabled:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (BOOL)commitsWithQoS { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)availableCounters { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)availableCountersAndDict { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (BOOL)requestCounters:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (BOOL)requestCounters:(uint64_t)a0 withIndex:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)getRequestedCounters { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)numRequestedCounters { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (void)setNumRequestedCounters:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (uint64_t)numInternalSampleCounters { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (void)setNumInternalSampleCounters:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (uint64_t)counterInfo { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (void)setCounterInfo:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)dispatchAvailableCompletionNotifications { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
@end


@interface MTL3On4CommandBuffer : _MTLCommandBuffer
@property (nonatomic, copy) id logs;
@end

@implementation MTL3On4CommandBuffer
- (instancetype)initWithMTL3On4CommandQueue:(id)q { void *u; return objc_msgSend_initWithQueue_retain(self, u, q, 1); }
- (void)waitUntilScheduled {}
- (void)encodeSignalEventScheduled:(id)ev value:(uint64_t)val { void *u; objc_msgSend_encodeSignalEvent(self, u, ev, val); }
- (void *)allocateTransientBytes:(size_t)len { void *u; return objc_msgSend_allocateTransient_align(self, u, len, 0x100); }
- (uint64_t)deadlineProfile { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (void)enqueue { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)commitWithDeadline:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (BOOL)commitAndWaitUntilSubmittedWithDeadline:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (void)presentDrawable:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)presentDrawable:(uint64_t)a0 atTime:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)presentDrawable:(uint64_t)a0 afterMinimumDuration:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (uint64_t)blitCommandEncoderWithDescriptor:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)renderCommandEncoderWithDescriptor:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)parallelRenderCommandEncoderWithDescriptor:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)resourceStateCommandEncoder { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)resourceStateCommandEncoderWithDescriptor:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)accelerationStructureCommandEncoder { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)accelerationStructureCommandEncoderWithDescriptor:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (void)pushDebugGroup:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)popDebugGroup { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (uint64_t)computeCommandEncoderWithDispatchType:(uint64_t)a0 substreamCount:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)videoCommandEncoder { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)sampledRenderCommandEncoderWithDescriptor:(uint64_t)a0 programInfoBuffer:(uint64_t)a1 capacity:(uint64_t)a2 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)sampledComputeCommandEncoderWithProgramInfoBuffer:(uint64_t)a0 capacity:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)sampledComputeCommandEncoderWithDispatchType:(uint64_t)a0 programInfoBuffer:(uint64_t)a1 capacity:(uint64_t)a2 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)sampledComputeCommandEncoderWithDescriptor:(uint64_t)a0 programInfoBuffer:(uint64_t)a1 capacity:(uint64_t)a2 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (void)encodeSignalEvent:(uint64_t)a0 value:(uint64_t)a1 agentMask:(uint64_t)a2 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)encodeConditionalAbortEvent:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (uint64_t)debugBufferContentsWithLength:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)getListIndex { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (uint64_t)privateLoggingBuffer { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (void)setPrivateLoggingBuffer:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)doCorruptCBSPI:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setResourceGroups:(uint64_t)a0 count:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)dropResourceGroups:(uint64_t)a0 count:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)encodeCacheHintTag:(uint64_t)a0 resourceGroups:(uint64_t)a1 count:(uint64_t)a2 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)encodeCacheHintFinalize:(uint64_t)a0 resourceGroups:(uint64_t)a1 count:(uint64_t)a2 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)encodeDashboardTagForResourceGroup:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)encodeDashboardFinalizeForResourceGroup:(uint64_t)a0 dashboard:(uint64_t)a1 value:(uint64_t)a2 forIndex:(uint64_t)a3 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)encodeDashboardFinalizeForResourceGroup:(uint64_t)a0 dashboard:(uint64_t)a1 values:(uint64_t)a2 indices:(uint64_t)a3 count:(uint64_t)a4 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)addPurgedResource:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)addPurgedHeap:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (BOOL)sharedIndirectionTable { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (void)setSharedIndirectionTable:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)presentDrawable:(uint64_t)a0 options:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setResponsibleTaskIDs:(uint64_t)a0 count:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)configWithCommandBufferDescriptor:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)__waitUntilScheduledAsync:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)__waitUntilCompletedAsync:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
@end


@interface MTL3On4CommandEncoder : _MTLCommandEncoder
@end

@implementation MTL3On4CommandEncoder
- (void)insertSplit { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
@end


@interface MTL3On4BlitCommandEncoder : _MTLCommandEncoder
@end

@implementation MTL3On4BlitCommandEncoder
- (void)synchronizeResource:(id)r {}
- (void)synchronizeTexture:(id)t slice:(uint64_t)s level:(uint64_t)l {}
- (void)getTextureAccessCounters:(uint64_t)a0 region:(uint64_t)a1 mipLevel:(uint64_t)a2 slice:(uint64_t)a3 resetCounters:(uint64_t)a4 countersBuffer:(uint64_t)a5 countersBufferOffset:(uint64_t)a6 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)resetTextureAccessCounters:(uint64_t)a0 region:(uint64_t)a1 mipLevel:(uint64_t)a2 slice:(uint64_t)a3 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)sampleCountersInBuffer:(uint64_t)a0 atSampleIndex:(uint64_t)a1 withBarrier:(uint64_t)a2 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)resolveCounters:(uint64_t)a0 inRange:(uint64_t)a1 destinationBuffer:(uint64_t)a2 destinationOffset:(uint64_t)a3 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)optimizeContentsForTexture:(uint64_t)a0 readAccessPattern:(uint64_t)a1 readAccessor:(uint64_t)a2 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)optimizeContentsForTexture:(uint64_t)a0 readAccessPattern:(uint64_t)a1 readAccessor:(uint64_t)a2 slice:(uint64_t)a3 level:(uint64_t)a4 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
@end


@interface MTL3On4ComputeCommandEncoder : _MTLCommandEncoder
@end

@implementation MTL3On4ComputeCommandEncoder
- (instancetype)initWithMTL3On4CommandBuffer:(id)cb commandEncoder:(id)enc argumentTable:(id)at residencySet:(id)rs { void *u; return objc_msgSend_initCompute_extra(self, u, cb, enc, at, rs, nil); }
- (void)setBuffer:(uint64_t)a0 offset:(uint64_t)a1 attributeStride:(uint64_t)a2 atIndex:(uint64_t)a3 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setBuffers:(uint64_t)a0 offsets:(uint64_t)a1 attributeStrides:(uint64_t)a2 withRange:(uint64_t)a3 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setBufferOffset:(uint64_t)a0 attributeStride:(uint64_t)a1 atIndex:(uint64_t)a2 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setBytes:(uint64_t)a0 length:(uint64_t)a1 attributeStride:(uint64_t)a2 atIndex:(uint64_t)a3 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setVisibleFunctionTable:(uint64_t)a0 atBufferIndex:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setVisibleFunctionTables:(uint64_t)a0 withBufferRange:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setIntersectionFunctionTable:(uint64_t)a0 atBufferIndex:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setIntersectionFunctionTables:(uint64_t)a0 withBufferRange:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setAccelerationStructure:(uint64_t)a0 atBufferIndex:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setSamplerState:(uint64_t)a0 atIndex:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setSamplerStates:(uint64_t)a0 withRange:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setSamplerState:(uint64_t)a0 lodMinClamp:(uint64_t)a1 lodMaxClamp:(uint64_t)a2 atIndex:(uint64_t)a3 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setSamplerStates:(uint64_t)a0 lodMinClamps:(uint64_t)a1 lodMaxClamps:(uint64_t)a2 withRange:(uint64_t)a3 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setImageblockWidth:(uint64_t)a0 height:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setStageInRegion:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setStageInRegionWithIndirectBuffer:(uint64_t)a0 indirectBufferOffset:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)sampleCountersInBuffer:(uint64_t)a0 atSampleIndex:(uint64_t)a1 withBarrier:(uint64_t)a2 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)sampleCountersInBuffer:(uint64_t)a0 atIndex:(uint64_t)a1 allowOverlap:(uint64_t)a2 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (uint64_t)newKernelDebugInfo { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); return 0; }
- (void)setThreadgroupDistributionMode:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setThreadgroupDistributionModeWithClusterGroupIndex:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setThreadgroupPackingDisabled:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)setToolsDispatchBufferSPI:(uint64_t)a0 atIndex:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)useResidencySet:(uint64_t)a0 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
- (void)useResidencySets:(uint64_t)a0 count:(uint64_t)a1 { void *u; objc_msgSend_doesNotRecognizeSelector(self, u, _cmd); }
@end
