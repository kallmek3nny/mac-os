/* Instruction-matching pure-raw Objective-C++ decompilation of 26B131-arm64e
 * GPUToolsReplay.framework (Apple's Metal GPU capture & shader profiler replay
 * engine: EncodeMorton2 Z-order bit interleave, apr_hash_next, agxps_aps_profile_data
 * kick/counter extractors, GTSMMTLRenderPipelineState/Tensor initializers,
 * and replay/profiler ObjC model accessors).
 */

#define nil ((id)0)
using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;
using BOOL = bool;

__attribute__((objc_root_class))
@interface NSObject {
    Class isa;
}
@end

extern "C" {
uint32_t EncodeMorton2(uint32_t x, uint32_t y) {
    x = (x | (x << 8)) & 0x00ff00ffU;
    x = (x | (x << 4)) & 0x0f0f0f0fU;
    x = (x | (x << 2)) & 0x33333333U;
    x = (x | (x << 1)) & 0x55555555U;
    y = (y | (y << 8)) & 0x00ff00ffU;
    y = (y | (y << 4)) & 0x0f0f0f0fU;
    y = (y | (y << 2)) & 0x33333333U;
    y = (y | (y << 1)) & 0x55555555U;
    return (x << 1) | y;
}

struct AprHashEntry {
    AprHashEntry *next;
};

struct AprHash {
    uint64_t pad00;
    AprHashEntry **array; /* +0x08 */
    uint8_t pad10[0x24];
    uint32_t max;         /* +0x34 */
};

struct AprHashIndex {
    AprHash *ht;          /* +0x00 */
    AprHashEntry *cur;    /* +0x08 */
    AprHashEntry *next;   /* +0x10 */
    uint32_t index;       /* +0x18 */
};

AprHashIndex *apr_hash_next(AprHashIndex *hi) {
    hi->cur = hi->next;
    while (!hi->cur) {
        if (hi->index > hi->ht->max)
            return nullptr;
        hi->cur = hi->ht->array[hi->index++];
    }
    hi->next = hi->cur->next;
    return hi;
}

struct ApsProfileData {
    uint64_t *header;    /* +0x00 */
    uint64_t *kickBeg;   /* +0x08 */
    uint64_t *kickEnd;   /* +0x10 */
    uint64_t pad18[4];
    uint64_t *swIdBeg;   /* +0x38 */
    uint64_t *swIdEnd;   /* +0x40 */
};

bool agxps_aps_profile_data_get_kick_start(const ApsProfileData *d, uint64_t *out, size_t off, size_t count) {
    if (!d || !out)
        return false;
    size_t end = count + off;
    if (end > (size_t)(d->kickEnd - d->kickBeg))
        return false;
    for (size_t i = off; i < end; ++i)
        *out++ = d->kickBeg[i];
    return true;
}

bool agxps_aps_profile_data_get_kick_software_id(const ApsProfileData *d, uint64_t *out, size_t off, size_t count) {
    if (!d || !out)
        return false;
    size_t end = count + off;
    if (end > (size_t)(d->swIdEnd - d->swIdBeg))
        return false;
    for (size_t i = off; i < end; ++i)
        *out++ = d->swIdBeg[i];
    return true;
}

void GTSMMTLRenderPipelineState_init(char *s) {
    __builtin_memset(s, 0, 0x1b8);
    *(uint32_t *)s = 0x47U;
    *(uint64_t *)(s + 0x18) = ~0ULL;
    *(uint64_t *)(s + 0x78) = ~0ULL;
}

void GTSMMTLTensor_init(char *s) {
    __builtin_memset(s, 0, 0x148);
    *(uint32_t *)s = 0x65U;
    *(uint64_t *)(s + 0x18) = ~0ULL;
    *(uint16_t *)(s + 0x6a) = 2U;
    *(uint64_t *)(s + 0x50) = ~0ULL;
}
}

@interface DYGPUDerivedEncoderCounterInfo : NSObject
@end
@implementation DYGPUDerivedEncoderCounterInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)derivedCounterNames { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)derivedCounters { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)encoderInfos { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface DYGPUTimelineInfo : NSObject
@end
@implementation DYGPUTimelineInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint32_t)numPeriodicSamples { return *(const uint32_t *)((const char *)self + 0xc); }
- (void)setNumPeriodicSamples:(uint32_t)a0 { *((uint32_t *)((char *)self + 0xc)) = a0; }
- (uint64_t)timestamps { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)derivedCounters { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)derivedCounterNames { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)activeShadersPerPeriodicSample { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint64_t)activeCoreInfoMasksPerPeriodicSample { return *(const uint64_t *)((const char *)self + 0x30); }
- (uint64_t)numActiveShadersPerPeriodicSample { return *(const uint64_t *)((const char *)self + 0x38); }
- (uint64_t)encoderTimelineInfos { return *(const uint64_t *)((const char *)self + 0x40); }
- (uint64_t)metalFXTimelineInfo { return *(const uint64_t *)((const char *)self + 0x48); }
@end

@interface DYJSScriptingContext : NSObject
@end
@implementation DYJSScriptingContext
- (uint64_t)virtualMachine { return *(const uint64_t *)((const char *)self + 0x68); }
- (uint64_t)context { return *(const uint64_t *)((const char *)self + 0x70); }
- (uint64_t)exceptionHandler { return *(const uint64_t *)((const char *)self + 0x78); }
@end

@interface DYTimelineCounterGroup : NSObject
@end
@implementation DYTimelineCounterGroup
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)timestamps { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)counters { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)counterNames { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface DYWorkloadGPUTimelineInfo : NSObject
@end
@implementation DYWorkloadGPUTimelineInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint32_t)isMio { return (uint32_t)0; }
- (uint32_t)version { return *(const uint32_t *)((const char *)self + 0xc); }
- (void)setVersion:(uint32_t)a0 { *((uint32_t *)((char *)self + 0xc)) = a0; }
- (uint32_t)timeBaseNumerator { return *(const uint32_t *)((const char *)self + 0x10); }
- (void)setTimeBaseNumerator:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x10)) = a0; }
- (uint32_t)timeBaseDenominator { return *(const uint32_t *)((const char *)self + 0x14); }
- (void)setTimeBaseDenominator:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x14)) = a0; }
- (uint64_t)mGPUTimelineInfos { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)aggregatedGPUTimelineInfo { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint64_t)perRingSampledDerivedCounters { return *(const uint64_t *)((const char *)self + 0x30); }
- (uint64_t)coreCounts { return *(const uint64_t *)((const char *)self + 0x38); }
- (uint64_t)derivedEncoderCounterInfo { return *(const uint64_t *)((const char *)self + 0x40); }
- (uint32_t)profiledState { return *(const uint32_t *)((const char *)self + 0x18); }
- (void)setProfiledState:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x18)) = a0; }
- (uint8_t)consistentStateAchieved { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setConsistentStateAchieved:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)restoreTimestamps { return *(const uint64_t *)((const char *)self + 0x48); }
- (uint64_t)coalescedEncoderInfo { return *(const uint64_t *)((const char *)self + 0x50); }
- (uint64_t)counterGroups { return *(const uint64_t *)((const char *)self + 0x58); }
@end

@interface GTAccelerationStructureServerSession : NSObject
@end
@implementation GTAccelerationStructureServerSession
- (uint64_t)sessionID { return *(const uint64_t *)((const char *)self + 0x70); }
- (void)setSessionID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x70)) = a0; }
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x78); }
- (void)setRequestID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x78)) = a0; }
@end

@interface GTBaseSocketTransport : NSObject
@end
@implementation GTBaseSocketTransport
- (uint64_t)smTransport { return *(const uint64_t *)((const char *)self + 0xf8); }
@end

@interface GTBufferedSendOperation : NSObject
@end
@implementation GTBufferedSendOperation
- (uint64_t)message { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)replyTo { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)queue { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)timeout { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setTimeout:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)replyBlock { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setReplyBlock:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
@end

@interface GTCaptureArchiveFilenameOverride : NSObject
@end
@implementation GTCaptureArchiveFilenameOverride
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)exportToolVersion { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setExportToolVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
@end

@interface GTCaptureArchiveHeapRestoreTextureSliceOverride : NSObject
@end
@implementation GTCaptureArchiveHeapRestoreTextureSliceOverride
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)fileSize { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setFileSize:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)bytesPerRow { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setBytesPerRow:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)bytesPerImage { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setBytesPerImage:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)width { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)height { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
@end

@interface GTCaptureArchiveHeapRestoreTextureSliceOverrideKey : NSObject
@end
@implementation GTCaptureArchiveHeapRestoreTextureSliceOverrideKey
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)slice { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setSlice:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)mipLevel { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setMipLevel:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)depthPlane { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setDepthPlane:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
@end

@interface GTCaptureArchiveOverrideKey : NSObject
@end
@implementation GTCaptureArchiveOverrideKey
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTCaptureArchiveOverrides : NSObject
@end
@implementation GTCaptureArchiveOverrides
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTFuture : NSObject
@end
@implementation GTFuture
- (uint32_t)isAsynchronous { return (uint32_t)1; }
@end

@interface GTGPUAPSConfig : NSObject
@end
@implementation GTGPUAPSConfig
- (uint64_t)syncDrainMode { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setSyncDrainMode:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)duration { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setDuration:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)pulsePeriod { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setPulsePeriod:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)countPeriod { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setCountPeriod:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)tileTracing { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setTileTracing:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)eslInstTracing { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setEslInstTracing:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint64_t)bufferSizeInKb { return *(const uint64_t *)((const char *)self + 0x40); }
- (void)setBufferSizeInKb:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x40)) = a0; }
- (uint64_t)systemTimePeriod { return *(const uint64_t *)((const char *)self + 0x48); }
- (void)setSystemTimePeriod:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x48)) = a0; }
- (uint64_t)cliqueTraceLevel { return *(const uint64_t *)((const char *)self + 0x50); }
- (void)setCliqueTraceLevel:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x50)) = a0; }
- (uint64_t)emitPos { return *(const uint64_t *)((const char *)self + 0x58); }
- (void)setEmitPos:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x58)) = a0; }
- (uint64_t)emitThreadControlFlow { return *(const uint64_t *)((const char *)self + 0x60); }
- (void)setEmitThreadControlFlow:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x60)) = a0; }
- (uint64_t)subSamplingMinTraced { return *(const uint64_t *)((const char *)self + 0x68); }
- (void)setSubSamplingMinTraced:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x68)) = a0; }
- (uint64_t)subSamplingTargetThreshold { return *(const uint64_t *)((const char *)self + 0x70); }
- (void)setSubSamplingTargetThreshold:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x70)) = a0; }
- (uint8_t)cliqueAdvanceReason { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setCliqueAdvanceReason:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)overridePulsePeriod { return *(const uint64_t *)((const char *)self + 0x78); }
- (void)setOverridePulsePeriod:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x78)) = a0; }
- (uint64_t)overrideCountPeriod { return *(const uint64_t *)((const char *)self + 0x80); }
- (void)setOverrideCountPeriod:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x80)) = a0; }
- (uint64_t)overrideTileTracing { return *(const uint64_t *)((const char *)self + 0x88); }
- (void)setOverrideTileTracing:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x88)) = a0; }
- (uint64_t)overrideEslInstTracing { return *(const uint64_t *)((const char *)self + 0x90); }
- (void)setOverrideEslInstTracing:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x90)) = a0; }
- (uint64_t)overrideCliqueTraceLevel { return *(const uint64_t *)((const char *)self + 0x98); }
- (void)setOverrideCliqueTraceLevel:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x98)) = a0; }
- (uint64_t)overrideEmitPos { return *(const uint64_t *)((const char *)self + 0xa0); }
- (void)setOverrideEmitPos:(uint64_t)a0 { *((uint64_t *)((char *)self + 0xa0)) = a0; }
- (uint64_t)overrideEmitThreadControlFlow { return *(const uint64_t *)((const char *)self + 0xa8); }
- (void)setOverrideEmitThreadControlFlow:(uint64_t)a0 { *((uint64_t *)((char *)self + 0xa8)) = a0; }
- (uint8_t)overrideCliqueAdvanceReason { return *(const uint8_t *)((const char *)self + 0x9); }
- (void)setOverrideCliqueAdvanceReason:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x9)) = a0; }
- (uint64_t)mGPUMask { return *(const uint64_t *)((const char *)self + 0xb0); }
- (void)setMGPUMask:(uint64_t)a0 { *((uint64_t *)((char *)self + 0xb0)) = a0; }
- (uint64_t)uscMaskPerMGPU { return *(const uint64_t *)((const char *)self + 0xb8); }
- (uint64_t)uscNumPerMGPU { return *(const uint64_t *)((const char *)self + 0xc0); }
- (void)setUscNumPerMGPU:(uint64_t)a0 { *((uint64_t *)((char *)self + 0xc0)) = a0; }
@end

@interface GTIntKeyedDictionary : NSObject
@end
@implementation GTIntKeyedDictionary
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTMTLFXTracingDelegate : NSObject
@end
@implementation GTMTLFXTracingDelegate
- (uint64_t)functionIndex { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setFunctionIndex:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTMTLReplayActivity : NSObject
@end
@implementation GTMTLReplayActivity
- (uint64_t)endTime { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setEndTime:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)previousActivity { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTMTLReplayActivityCollectCounters : NSObject
@end
@implementation GTMTLReplayActivityCollectCounters
- (uint32_t)messageSerial { return *(const uint32_t *)((const char *)self + 0x38); }
@end

@interface GTMTLReplayActivityPerformFrameTiming : NSObject
@end
@implementation GTMTLReplayActivityPerformFrameTiming
- (uint32_t)messageSerial { return *(const uint32_t *)((const char *)self + 0x28); }
@end

@interface GTMTLReplayObjectMap : NSObject
@end
@implementation GTMTLReplayObjectMap
- (uint64_t)interfaceOrientation { return *(const uint64_t *)((const char *)self + 0x268); }
- (void)setInterfaceOrientation:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x268)) = a0; }
- (uint64_t)binaryArchiveForKey:(uint64_t)a0 { return (uint64_t)0; }
- (uint64_t)defaultDevice { return *(const uint64_t *)((const char *)self + 0x270); }
- (uint64_t)defaultCommandQueue { return *(const uint64_t *)((const char *)self + 0x278); }
- (uint64_t)defaultCompiler { return *(const uint64_t *)((const char *)self + 0x280); }
- (uint64_t)defaultCommandQueue4 { return *(const uint64_t *)((const char *)self + 0x288); }
- (uint64_t)globalResourceResidencySet { return *(const uint64_t *)((const char *)self + 0x290); }
- (uint64_t)encodedCommandBuffers { return *(const uint64_t *)((const char *)self + 0x210); }
@end

@interface GTMTLReplayService : NSObject
@end
@implementation GTMTLReplayService
- (uint64_t)servicePort { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setServicePort:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
@end

@interface GTMTLReplaySharedBufferRange : NSObject
@end
@implementation GTMTLReplaySharedBufferRange
- (uint64_t)heapLocation { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)length { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTMTLReplaySharedResourcePool : NSObject
@end
@implementation GTMTLReplaySharedResourcePool
- (uint64_t)device { return *(const uint64_t *)((const char *)self + 0x98); }
- (uint64_t)defaultBufferCapacity { return *(const uint64_t *)((const char *)self + 0xa0); }
@end

@interface GTMTLResourceUsageItem : NSObject
@end
@implementation GTMTLResourceUsageItem
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)kind { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setKind:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint8_t)usage { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setUsage:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (uint8_t)stage { return *(const uint8_t *)((const char *)self + 0x9); }
- (void)setStage:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x9)) = a0; }
- (uint64_t)resourceID { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setResourceID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
@end

@interface GTMTLTextureRenderEncoderCommand : NSObject
@end
@implementation GTMTLTextureRenderEncoderCommand
- (uint64_t)waitEventValue { return *(const uint64_t *)((const char *)self + 0xc8); }
- (void)setWaitEventValue:(uint64_t)a0 { *((uint64_t *)((char *)self + 0xc8)) = a0; }
- (double)contentsScale { return *(const double *)((const char *)self + 0xd0); }
- (void)setContentsScale:(double)a0 { *((double *)((char *)self + 0xd0)) = a0; }
- (uint32_t)rgb { return *(const uint32_t *)((const char *)self + 0xd8); }
- (void)setRgb:(uint32_t)a0 { *((uint32_t *)((char *)self + 0xd8)) = a0; }
- (void)setDepthStencil:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xdc)) = a0; }
- (void)setOverlay:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xdd)) = a0; }
- (void)setShrinkToFit:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xde)) = a0; }
@end

@interface GTMetalLayerReplay : NSObject
@end
@implementation GTMetalLayerReplay
- (uint64_t)device { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)pixelFormat { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setPixelFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint8_t)framebufferOnly { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setFramebufferOnly:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (double)contentsScale { return *(const double *)((const char *)self + 0x20); }
- (void)setContentsScale:(double)a0 { *((double *)((char *)self + 0x20)) = a0; }
- (uint64_t)colorspace { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setColorspace:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint8_t)wantsExtendedDynamicRangeContent { return *(const uint8_t *)((const char *)self + 0x9); }
- (void)setWantsExtendedDynamicRangeContent:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x9)) = a0; }
@end

@interface GTMutableShaderProfilerStreamData : NSObject
@end
@implementation GTMutableShaderProfilerStreamData
- (void)setNumBlitCalls:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTRasterMapLayer : NSObject
@end
@implementation GTRasterMapLayer
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)horizontalLogicalCoordinatesAtPhysicalTileBoundaries { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)verticalLogicalCoordinatesAtPhysicalTileBoundaries { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface GTReplayQueryRasterMapReply : NSObject
@end
@implementation GTReplayQueryRasterMapReply
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)layers { return *(const uint64_t *)((const char *)self + 0x8); }
@end

@interface GTReplayWrapperBase : NSObject
@end
@implementation GTReplayWrapperBase
- (uint8_t)executionMode { return *(const uint8_t *)((const char *)self + 0x18); }
- (void)setExecutionMode:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)effectID { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTReplayerOperationBatch : NSObject
@end
@implementation GTReplayerOperationBatch
- (uint64_t)uuid { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface GTResourceBindingProvider : NSObject
@end
@implementation GTResourceBindingProvider
- (uint64_t)dataSource { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface GTShaderProfilerBinaryAnalysisResult : NSObject
@end
@implementation GTShaderProfilerBinaryAnalysisResult
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)binaryInfo { return *(const uint64_t *)((const char *)self + 0xe8); }
- (void)setVersion:(uint32_t)a0 { *((uint32_t *)((char *)self + 0xf0)) = a0; }
- (uint32_t)version { return *(const uint32_t *)((const char *)self + 0xf0); }
- (uint64_t)instructionData { return *(const uint64_t *)((const char *)self + 0x118); }
- (uint64_t)clauseData { return *(const uint64_t *)((const char *)self + 0x120); }
- (uint64_t)branchTargetData { return *(const uint64_t *)((const char *)self + 0x128); }
- (uint64_t)binaryRangeData { return *(const uint64_t *)((const char *)self + 0x130); }
- (uint64_t)binaryLocationData { return *(const uint64_t *)((const char *)self + 0x138); }
- (uint64_t)registerInfoData { return *(const uint64_t *)((const char *)self + 0x140); }
@end

@interface GTShaderProfilerDeviceInfo : NSObject
@end
@implementation GTShaderProfilerDeviceInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)name { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)build { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)version { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)metalVersion { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint32_t)platform { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setPlatform:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTShaderProfilerSessionRequest : NSObject
@end
@implementation GTShaderProfilerSessionRequest
- (uint32_t)profilerMode { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setProfilerMode:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
- (uint32_t)performanceState { return *(const uint32_t *)((const char *)self + 0xc); }
- (void)setPerformanceState:(uint32_t)a0 { *((uint32_t *)((char *)self + 0xc)) = a0; }
- (uint32_t)executionMode { return *(const uint32_t *)((const char *)self + 0x10); }
- (void)setExecutionMode:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)streamDataToLoad { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTShaderProfilerStreamData : NSObject
@end
@implementation GTShaderProfilerStreamData
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)version { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)blitCallCount { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)gpuCommandInfoData { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)encoderInfoData { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)pipelineStateInfoData { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint64_t)commandBufferInfoData { return *(const uint64_t *)((const char *)self + 0x30); }
- (uint64_t)archivedGPUTimelineData { return *(const uint64_t *)((const char *)self + 0x48); }
- (uint64_t)archivedShaderProfilerData { return *(const uint64_t *)((const char *)self + 0x40); }
- (uint64_t)archivedAPSData { return *(const uint64_t *)((const char *)self + 0x58); }
- (uint64_t)archivedAPSTimelineData { return *(const uint64_t *)((const char *)self + 0x60); }
- (uint64_t)archivedAPSCounterData { return *(const uint64_t *)((const char *)self + 0x68); }
- (uint64_t)functionInfoData { return *(const uint64_t *)((const char *)self + 0x38); }
- (uint64_t)strings { return *(const uint64_t *)((const char *)self + 0xa0); }
- (uint8_t)dataSourceHasUnusedResources { return *(const uint8_t *)((const char *)self + 0xc0); }
- (uint64_t)archivedBatchIdFilteredCounterData { return *(const uint64_t *)((const char *)self + 0x50); }
- (uint64_t)batchIdFilterableCounters { return *(const uint64_t *)((const char *)self + 0xc8); }
- (uint64_t)archivedPerDrawRawCounterData { return *(const uint64_t *)((const char *)self + 0xd0); }
- (uint32_t)gpuGeneration { return *(const uint32_t *)((const char *)self + 0xd8); }
- (uint64_t)metalPluginName { return *(const uint64_t *)((const char *)self + 0xe0); }
- (uint64_t)pipelinePerformanceStatistics { return *(const uint64_t *)((const char *)self + 0xf0); }
- (uint64_t)traceName { return *(const uint64_t *)((const char *)self + 0xe8); }
- (uint8_t)supportsFileFormatV2 { return *(const uint8_t *)((const char *)self + 0x129); }
- (void)setSupportsFileFormatV2:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x129)) = a0; }
- (uint64_t)unixTimestamp { return *(const uint64_t *)((const char *)self + 0x120); }
- (uint64_t)dataFileURL { return *(const uint64_t *)((const char *)self + 0x118); }
- (uint8_t)isPreSiData { return *(const uint8_t *)((const char *)self + 0x14c); }
- (uint64_t)preSiBundleURL { return *(const uint64_t *)((const char *)self + 0x150); }
- (uint64_t)metalDeviceName { return *(const uint64_t *)((const char *)self + 0x138); }
- (uint64_t)deviceInfo { return *(const uint64_t *)((const char *)self + 0x130); }
- (uint32_t)profiledPerformanceState { return *(const uint32_t *)((const char *)self + 0x140); }
- (void)setProfiledPerformanceState:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x140)) = a0; }
- (uint32_t)profiledProfilerMode { return *(const uint32_t *)((const char *)self + 0x144); }
- (void)setProfiledProfilerMode:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x144)) = a0; }
- (uint32_t)profiledExecutionMode { return *(const uint32_t *)((const char *)self + 0x148); }
- (void)setProfiledExecutionMode:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x148)) = a0; }
@end

@interface GTShaderProfilerStreamDataForMetadata : NSObject
@end
@implementation GTShaderProfilerStreamDataForMetadata
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTShaderProfilerStringCache : NSObject
@end
@implementation GTShaderProfilerStringCache
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTShaderProfilerTimingInfo : NSObject
@end
@implementation GTShaderProfilerTimingInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)time { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)vertexTime { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)fragmentTime { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)computeTime { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTSharedMemoryTransport : NSObject
@end
@implementation GTSharedMemoryTransport
- (uint8_t)deferred { return *(const uint8_t *)((const char *)self + 0x130); }
@end

@interface GTTransport : NSObject
@end
@implementation GTTransport
- (uint64_t)description { return *(const uint64_t *)((const char *)self + 0x58); }
- (uint8_t)invalid { return *(const uint8_t *)((const char *)self + 0x34); }
- (uint64_t)error { return *(const uint64_t *)((const char *)self + 0x50); }
- (uint8_t)prioritizeOutgoingMessages { return *(const uint8_t *)((const char *)self + 0x35); }
- (void)setPrioritizeOutgoingMessages:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x35)) = a0; }
- (uint64_t)identifier { return *(const uint64_t *)((const char *)self + 0x58); }
- (uint32_t)interposerVersion { return *(const uint32_t *)((const char *)self + 0x38); }
- (void)setInterposerVersion:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x38)) = a0; }
@end

@interface GTTransportMessage : NSObject
@end
@implementation GTTransportMessage
- (void)_setTransportSize:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x40)) = a0; }
- (uint32_t)kind { return *(const uint32_t *)((const char *)self + 0x34); }
- (uint64_t)payload { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)attributes { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)encodedAttributes { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint32_t)serial { return *(const uint32_t *)((const char *)self + 0x38); }
- (uint32_t)replySerial { return *(const uint32_t *)((const char *)self + 0x3c); }
- (uint64_t)transport { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint32_t)transportSize { return *(const uint32_t *)((const char *)self + 0x40); }
@end

@interface GTTransportSource : NSObject
@end
@implementation GTTransportSource
- (uint64_t)messageHandler { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)cancellationHandler { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)registrationHandler { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTVMBuffer : NSObject
@end
@implementation GTVMBuffer
- (uint64_t)vmBuffer { return *(const uint64_t *)((const char *)self + 0x8); }
@end

@interface GTVMBufferSubRegion : NSObject
@end
@implementation GTVMBufferSubRegion
- (uint64_t)length { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface ResourceUsageLocation : NSObject
@end
@implementation ResourceUsageLocation
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)functionIndex { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setFunctionIndex:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)subCommandIndex { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setSubCommandIndex:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end
