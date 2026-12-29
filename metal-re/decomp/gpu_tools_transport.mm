/* Instruction-matching pure-raw Objective-C++ decompilation of 26B131-arm64e
 * GPUToolsTransport.framework (Apple's Metal GPU capture/profiling XPC transport:
 * GTDeviceCapabilities_isAGX{,1,2,3}, GTMTLDescriptorAllocator_{size,rebase},
 * CompareUInt32, get64u, IsServicePort, GTMLReplayIntermediateCounter,
 * DYDeviceInfo, and all transport descriptor/request/response classes).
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

struct DYScreenDesc {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

extern "C" {
bool GTDeviceCapabilities_isAGX(const char *caps) {
    const char *base = caps + 0x208;
    const char *p = base + *(const uint64_t *)base;
    return *(const uint32_t *)(p + 0x28) == 0x01000013U;
}

bool GTDeviceCapabilities_isAGX1(const char *caps) {
    const char *base = caps + 0x208;
    const char *p = base + *(const uint64_t *)base;
    if (*(const uint32_t *)(p + 0x28) != 0x01000013U)
        return false;
    return (*(const uint32_t *)(p + 0x2c) & 0xfU) == 1U;
}

bool GTDeviceCapabilities_isAGX2(const char *caps) {
    const char *base = caps + 0x208;
    const char *p = base + *(const uint64_t *)base;
    if (*(const uint32_t *)(p + 0x28) != 0x01000013U)
        return false;
    return (*(const uint32_t *)(p + 0x2c) & 0xfU) == 2U;
}

bool GTDeviceCapabilities_isAGX3(const char *caps) {
    const char *base = caps + 0x208;
    const char *p = base + *(const uint64_t *)base;
    if (*(const uint32_t *)(p + 0x28) != 0x01000013U)
        return false;
    return (*(const uint32_t *)(p + 0x2c) & 0xfU) == 3U;
}

size_t GTMTLDescriptorAllocator_size(const size_t *sizes) {
    size_t total = 0;
    for (size_t i = 0; i < 0x4f; ++i)
        total += (sizes[i] + 7ULL) & ~7ULL;
    return total;
}

void GTMTLDescriptorAllocator_rebase(size_t *slots, size_t base) {
    for (size_t i = 0; i < 0x4f; ++i) {
        size_t sz = (slots[i] + 7ULL) & ~7ULL;
        slots[i] = sz ? base : 0;
        base += sz;
    }
}

int CompareUInt32(const uint32_t *a, const uint32_t *b) {
    uint32_t va = *a, vb = *b;
    if (va < vb) return -1;
    return va > vb;
}

uint64_t get64u(const uint64_t **p) {
    return *(*p)++;
}

bool IsServicePort(uint64_t port) {
    return (port >> 0x1e) == 0;
}

void gtt_byref_copy_28(void *dst, void *src) {
    *(uint64_t *)((char *)dst + 0x28) = *(const uint64_t *)((const char *)src + 0x28);
    *(uint64_t *)((char *)src + 0x28) = 0;
}
}

@interface DYCAMetalLayerInfo : NSObject
@end
@implementation DYCAMetalLayerInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)deviceAddress { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setDeviceAddress:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)deviceStreamRef { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setDeviceStreamRef:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)layerAddress { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setLayerAddress:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)layerStreamRef { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setLayerStreamRef:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)name { return *(const uint64_t *)((const char *)self + 0x28); }
@end

@interface DYDeviceInfo : NSObject
@end
@implementation DYDeviceInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint32_t)platform { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setPlatform:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)runtimeIdentifier { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setRuntimeIdentifier:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)permanentIdentifier { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)name { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)productType { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint64_t)version { return *(const uint64_t *)((const char *)self + 0x30); }
- (uint64_t)build { return *(const uint64_t *)((const char *)self + 0x38); }
- (uint64_t)metalVersion { return *(const uint64_t *)((const char *)self + 0x40); }
- (uint32_t)nativePointerSize { return *(const uint32_t *)((const char *)self + 0xc); }
- (void)setNativePointerSize:(uint32_t)a0 { *((uint32_t *)((char *)self + 0xc)) = a0; }
- (uint64_t)gputoolsVersionInfo { return *(const uint64_t *)((const char *)self + 0x48); }
- (uint64_t)profiles { return *(const uint64_t *)((const char *)self + 0x50); }
- (DYScreenDesc)mainScreenDescriptor { return *(const DYScreenDesc *)((const char *)self + 0x58); }
- (void)setMainScreenDescriptor:(DYScreenDesc)a0 { *(DYScreenDesc *)((char *)self + 0x58) = a0; }
@end

@interface DYGPUToolsVersionInfo : NSObject
@end
@implementation DYGPUToolsVersionInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)infoPlist { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)versionPlist { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint32_t)interposeVersionGL { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setInterposeVersionGL:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
- (uint32_t)interposeVersionMetal { return *(const uint32_t *)((const char *)self + 0xc); }
- (void)setInterposeVersionMetal:(uint32_t)a0 { *((uint32_t *)((char *)self + 0xc)) = a0; }
@end

@interface DYMTLCaptureScopeInfo : NSObject
@end
@implementation DYMTLCaptureScopeInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)deviceAddress { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setDeviceAddress:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)deviceStreamRef { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setDeviceStreamRef:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)commandQueueStreamRef { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setCommandQueueStreamRef:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)scopeAddress { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setScopeAddress:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)scopeStreamRef { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setScopeStreamRef:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)label { return *(const uint64_t *)((const char *)self + 0x38); }
- (uint8_t)isDefaultCapturable { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setIsDefaultCapturable:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
@end

@interface DYMTLCommandQueueInfo : NSObject
@end
@implementation DYMTLCommandQueueInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)deviceAddress { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setDeviceAddress:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)toolsDeviceAddress { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setToolsDeviceAddress:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)queueAddress { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setQueueAddress:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)toolsQueueAddress { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setToolsQueueAddress:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)label { return *(const uint64_t *)((const char *)self + 0x30); }
- (uint8_t)canBeCaptured { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setCanBeCaptured:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (uint8_t)isOpenGLQueue { return *(const uint8_t *)((const char *)self + 0x9); }
- (void)setIsOpenGLQueue:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x9)) = a0; }
- (uint8_t)isInternalQueue { return *(const uint8_t *)((const char *)self + 0xa); }
- (void)setIsInternalQueue:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xa)) = a0; }
- (uint64_t)streamRef { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setStreamRef:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint64_t)deviceStreamRef { return *(const uint64_t *)((const char *)self + 0x40); }
- (void)setDeviceStreamRef:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x40)) = a0; }
@end

@interface DYMTLDeviceProfile : NSObject
@end
@implementation DYMTLDeviceProfile
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)supportedFeatureSets { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)supportedGPUFamilies { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)defaultSamplePositions { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)name { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)device { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setDevice:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)streamRef { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setStreamRef:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)version { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
@end

@interface GTBulkDataReplyStream : NSObject
@end
@implementation GTBulkDataReplyStream
- (uint64_t)dispatcherId { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setDispatcherId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTBulkDataTransferOptions : NSObject
@end
@implementation GTBulkDataTransferOptions
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)chunkSize { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setChunkSize:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)compressionAlgorithm { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setCompressionAlgorithm:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTBulkDataUploadDescriptor : NSObject
@end
@implementation GTBulkDataUploadDescriptor
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)sizeHint { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setSizeHint:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)compressionAlgorithm { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setCompressionAlgorithm:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTCallstackFrame : NSObject
@end
@implementation GTCallstackFrame
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)file { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint32_t)line { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setLine:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
- (uint32_t)column { return *(const uint32_t *)((const char *)self + 0xc); }
- (void)setColumn:(uint32_t)a0 { *((uint32_t *)((char *)self + 0xc)) = a0; }
- (uint64_t)functionName { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTCaptureCompletionState : NSObject
@end
@implementation GTCaptureCompletionState
- (uint64_t)archiveURL { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)error { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface GTCaptureConfiguration : NSObject
@end
@implementation GTCaptureConfiguration
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint8_t)enablePresentDownload { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setEnablePresentDownload:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (uint8_t)enableLogErrors { return *(const uint8_t *)((const char *)self + 0x9); }
- (void)setEnableLogErrors:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x9)) = a0; }
- (uint8_t)disableHashResources { return *(const uint8_t *)((const char *)self + 0xa); }
- (void)setDisableHashResources:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xa)) = a0; }
- (uint32_t)waitEventTimeout { return *(const uint32_t *)((const char *)self + 0xc); }
- (void)setWaitEventTimeout:(uint32_t)a0 { *((uint32_t *)((char *)self + 0xc)) = a0; }
- (uint32_t)maxDownloadCommandBuffers { return *(const uint32_t *)((const char *)self + 0x10); }
- (void)setMaxDownloadCommandBuffers:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x10)) = a0; }
- (uint32_t)memWatchMode { return *(const uint32_t *)((const char *)self + 0x14); }
- (void)setMemWatchMode:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x14)) = a0; }
- (uint32_t)presentDownloadSize { return *(const uint32_t *)((const char *)self + 0x18); }
- (void)setPresentDownloadSize:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x18)) = a0; }
@end

@interface GTCaptureDescriptor : NSObject
@end
@implementation GTCaptureDescriptor
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)sessionID { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setSessionID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)triggerHitsToStart { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setTriggerHitsToStart:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)triggerHitsToEnd { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setTriggerHitsToEnd:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)countMetalFXHistory { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setCountMetalFXHistory:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint8_t)suspendAfterCapture { return *(const uint8_t *)((const char *)self + 0x10); }
- (void)setSuspendAfterCapture:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x10)) = a0; }
- (uint8_t)ignoreUnusedResources { return *(const uint8_t *)((const char *)self + 0x11); }
- (void)setIgnoreUnusedResources:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x11)) = a0; }
- (uint64_t)streamRef { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setStreamRef:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint8_t)includeBacktrace { return *(const uint8_t *)((const char *)self + 0x12); }
- (void)setIncludeBacktrace:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x12)) = a0; }
- (uint64_t)outputURL { return *(const uint64_t *)((const char *)self + 0x40); }
- (uint8_t)isToolsCapture { return *(const uint8_t *)((const char *)self + 0x13); }
- (void)setIsToolsCapture:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x13)) = a0; }
@end

@interface GTCaptureObjects : NSObject
@end
@implementation GTCaptureObjects
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)devices { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)commandQueues { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)captureScopes { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)metalLayers { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTCaptureProgress : NSObject
@end
@implementation GTCaptureProgress
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)captureState { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setCaptureState:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)descriptor { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)completionState { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)capturedCommandsBuffers { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setCapturedCommandsBuffers:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)stats { return *(const uint64_t *)((const char *)self + 0x28); }
@end

@interface GTCaptureProgressStatistics : NSObject
@end
@implementation GTCaptureProgressStatistics
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)frameCount { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setFrameCount:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)frameOther { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setFrameOther:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)commitCount { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setCommitCount:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)commitOther { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setCommitOther:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)resourceCount { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setResourceCount:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)resourceDownloaded { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setResourceDownloaded:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)GPUDataSize { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setGPUDataSize:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint64_t)GPUDataDownloaded { return *(const uint64_t *)((const char *)self + 0x40); }
- (void)setGPUDataDownloaded:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x40)) = a0; }
@end

@interface GTCaptureQueryCapturables : NSObject
@end
@implementation GTCaptureQueryCapturables
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTCaptureQueryConfiguration : NSObject
@end
@implementation GTCaptureQueryConfiguration
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTCaptureRequest : NSObject
@end
@implementation GTCaptureRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x8); }
@end

@interface GTCaptureRequestBatch : NSObject
@end
@implementation GTCaptureRequestBatch
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setRequestID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)requests { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)completionHandler { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTCaptureRequestToken : NSObject
@end
@implementation GTCaptureRequestToken
- (uint64_t)tokenId { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTCaptureResponse : NSObject
@end
@implementation GTCaptureResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)version { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setRequestID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)data { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)error { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTCaptureUpdateConfiguration : NSObject
@end
@implementation GTCaptureUpdateConfiguration
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTCaptureUpdateHighlight : NSObject
@end
@implementation GTCaptureUpdateHighlight
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTCommandBufferIssue : NSObject
@end
@implementation GTCommandBufferIssue
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)metalLogMessage { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)commandBufferCommitCallstackData { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint32_t)commandBufferCommitCallstackFramesNum { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setCommandBufferCommitCallstackFramesNum:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)faultingEncoders { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTCoreAICaptureDescriptor : NSObject
@end
@implementation GTCoreAICaptureDescriptor
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)inferenceWindowSize { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setInferenceWindowSize:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTCoreAICaptureInference : NSObject
@end
@implementation GTCoreAICaptureInference
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)sessionId { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setSessionId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)inferenceId { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setInferenceId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTCoreAICaptureInferenceEvent : NSObject
@end
@implementation GTCoreAICaptureInferenceEvent
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)eventType { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setEventType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)timestamp { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setTimestamp:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)mlAssetLabel { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTDebugColumn : NSObject
@end
@implementation GTDebugColumn
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)name { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint32_t)maxWidth { return *(const uint32_t *)((const char *)self + 0xc); }
- (void)setMaxWidth:(uint32_t)a0 { *((uint32_t *)((char *)self + 0xc)) = a0; }
- (uint8_t)searchable { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setSearchable:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTDebugFetchBufferRequest : NSObject
@end
@implementation GTDebugFetchBufferRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTDebugFetchBufferResponse : NSObject
@end
@implementation GTDebugFetchBufferResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTDebugFetchRequest : NSObject
@end
@implementation GTDebugFetchRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)target { return *(const uint64_t *)((const char *)self + 0x8); }
@end

@interface GTDebugFetchResponse : NSObject
@end
@implementation GTDebugFetchResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)entries { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTDebugFetchResponseEntry : NSObject
@end
@implementation GTDebugFetchResponseEntry
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)suggestedFilename { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)data { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface GTDebugFetchSourceResponse : NSObject
@end
@implementation GTDebugFetchSourceResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)functionName { return *(const uint64_t *)((const char *)self + 0x28); }
@end

@interface GTDebugFetchTextureRequest : NSObject
@end
@implementation GTDebugFetchTextureRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)textureFormat { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint32_t)slice { return *(const uint32_t *)((const char *)self + 0x10); }
- (void)setSlice:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x10)) = a0; }
- (uint32_t)level { return *(const uint32_t *)((const char *)self + 0x14); }
- (void)setLevel:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x14)) = a0; }
@end

@interface GTDebugFetchTextureResponse : NSObject
@end
@implementation GTDebugFetchTextureResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)pixelFormat { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setPixelFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)width { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)height { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint64_t)bytesPerRow { return *(const uint64_t *)((const char *)self + 0x40); }
- (void)setBytesPerRow:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x40)) = a0; }
@end

@interface GTDebugFindRequest : NSObject
@end
@implementation GTDebugFindRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)query { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)limit { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setLimit:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTDebugFindResponse : NSObject
@end
@implementation GTDebugFindResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)matches { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)totalMatches { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setTotalMatches:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
@end

@interface GTDebugGoRequest : NSObject
@end
@implementation GTDebugGoRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)kind { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setKind:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)url { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint32_t)linkType { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setLinkType:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTDebugInfoBlock : NSObject
@end
@implementation GTDebugInfoBlock
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)label { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)text { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface GTDebugInfoEntry : NSObject
@end
@implementation GTDebugInfoEntry
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)hash { return (uint64_t)0; }
@end

@interface GTDebugInfoRequest : NSObject
@end
@implementation GTDebugInfoRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)target { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint8_t)showAll { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setShowAll:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTDebugInfoResponse : NSObject
@end
@implementation GTDebugInfoResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)entries { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint8_t)hasMore { return *(const uint8_t *)((const char *)self + 0x20); }
- (void)setHasMore:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x20)) = a0; }
@end

@interface GTDebugInfoSection : NSObject
@end
@implementation GTDebugInfoSection
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)title { return *(const uint64_t *)((const char *)self + 0x8); }
@end

@interface GTDebugInfoSource : NSObject
@end
@implementation GTDebugInfoSource
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)filename { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)source { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface GTDebugInfoTable : NSObject
@end
@implementation GTDebugInfoTable
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)headers { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)rows { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface GTDebugInfoText : NSObject
@end
@implementation GTDebugInfoText
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)text { return *(const uint64_t *)((const char *)self + 0x8); }
@end

@interface GTDebugListRequest : NSObject
@end
@implementation GTDebugListRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)offset { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setOffset:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)limit { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setLimit:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTDebugListResponse : NSObject
@end
@implementation GTDebugListResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)columns { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint64_t)children { return *(const uint64_t *)((const char *)self + 0x30); }
- (uint64_t)totalCount { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setTotalCount:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint32_t)parentActions { return *(const uint32_t *)((const char *)self + 0x20); }
- (void)setParentActions:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)links { return *(const uint64_t *)((const char *)self + 0x40); }
@end

@interface GTDebugNavigationResponse : NSObject
@end
@implementation GTDebugNavigationResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)current { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTDebugNode : NSObject
@end
@implementation GTDebugNode
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)name { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)values { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)url { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)childCount { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setChildCount:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint32_t)actions { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setActions:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTDebugProfileRunRequest : NSObject
@end
@implementation GTDebugProfileRunRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)gpuState { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setGpuState:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)execMode { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setExecMode:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint8_t)embed { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setEmbed:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTDebugProfilingSessionInfo : NSObject
@end
@implementation GTDebugProfilingSessionInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)gpuState { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setGpuState:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)execMode { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setExecMode:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (double)timestamp { return *(const double *)((const char *)self + 0x18); }
- (void)setTimestamp:(double)a0 { *((double *)((char *)self + 0x18)) = a0; }
- (uint64_t)sessionDescription { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTDebugReplayerStatus : NSObject
@end
@implementation GTDebugReplayerStatus
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)state { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setState:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)message { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)deviceName { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)deviceModel { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTDebugResponse : NSObject
@end
@implementation GTDebugResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)error { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint32_t)blockedBy { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setBlockedBy:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)blockedReason { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTDebugSessionConfig : NSObject
@end
@implementation GTDebugSessionConfig
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)traceURL { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)deviceUDID { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)deviceName { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)deviceModel { return *(const uint64_t *)((const char *)self + 0x20); }
- (double)idleTimeout { return *(const double *)((const char *)self + 0x28); }
- (void)setIdleTimeout:(double)a0 { *((double *)((char *)self + 0x28)) = a0; }
@end

@interface GTDebugSessionStatus : NSObject
@end
@implementation GTDebugSessionStatus
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)sessionID { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)traceURL { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)deviceName { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)traceSummary { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint64_t)replayerStatus { return *(const uint64_t *)((const char *)self + 0x30); }
- (uint64_t)currentURL { return *(const uint64_t *)((const char *)self + 0x38); }
- (double)idleTimeRemaining { return *(const double *)((const char *)self + 0x40); }
- (void)setIdleTimeRemaining:(double)a0 { *((double *)((char *)self + 0x40)) = a0; }
- (uint32_t)anchorPID { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setAnchorPID:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)anchorName { return *(const uint64_t *)((const char *)self + 0x48); }
- (uint64_t)profileState { return *(const uint64_t *)((const char *)self + 0x50); }
- (void)setProfileState:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x50)) = a0; }
- (uint64_t)loadedProfileSessionIndex { return *(const uint64_t *)((const char *)self + 0x58); }
- (void)setLoadedProfileSessionIndex:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x58)) = a0; }
@end

@interface GTDebugValue : NSObject
@end
@implementation GTDebugValue
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint32_t)type { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setType:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)value { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface GTDeviceProperties : NSObject
@end
@implementation GTDeviceProperties
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)locationID { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setLocationID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)buildVersion { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)hardwareModel { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)osVersion { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint64_t)productType { return *(const uint64_t *)((const char *)self + 0x30); }
- (uint64_t)uniqueDeviceID { return *(const uint64_t *)((const char *)self + 0x38); }
- (uint64_t)reality { return *(const uint64_t *)((const char *)self + 0x40); }
- (uint64_t)remoteXPCVersionFlags { return *(const uint64_t *)((const char *)self + 0x48); }
- (void)setRemoteXPCVersionFlags:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x48)) = a0; }
- (uint64_t)cpuArchitecture { return *(const uint64_t *)((const char *)self + 0x50); }
- (uint64_t)deviceClass { return *(const uint64_t *)((const char *)self + 0x58); }
- (uint64_t)mobileDeviceMinimumVersion { return *(const uint64_t *)((const char *)self + 0x60); }
- (uint64_t)productName { return *(const uint64_t *)((const char *)self + 0x68); }
- (uint64_t)marketingName { return *(const uint64_t *)((const char *)self + 0x70); }
- (uint64_t)releaseType { return *(const uint64_t *)((const char *)self + 0x78); }
- (uint8_t)appleInternal { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setAppleInternal:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (uint8_t)deviceSupportsLockdown { return *(const uint8_t *)((const char *)self + 0x9); }
- (void)setDeviceSupportsLockdown:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x9)) = a0; }
- (uint8_t)effectiveProductionStatusAp { return *(const uint8_t *)((const char *)self + 0xa); }
- (void)setEffectiveProductionStatusAp:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xa)) = a0; }
- (uint8_t)isUIBuild { return *(const uint8_t *)((const char *)self + 0xb); }
- (void)setIsUIBuild:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xb)) = a0; }
- (uint8_t)osInstallEnvironment { return *(const uint8_t *)((const char *)self + 0xc); }
- (void)setOsInstallEnvironment:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xc)) = a0; }
- (uint8_t)storeDemoMode { return *(const uint8_t *)((const char *)self + 0xd); }
- (void)setStoreDemoMode:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xd)) = a0; }
@end

@interface GTDiagnosticsIssue : NSObject
@end
@implementation GTDiagnosticsIssue
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)callstack { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)cpuCallstackData { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint32_t)cpuCallstackFramesNum { return *(const uint32_t *)((const char *)self + 0xc); }
- (void)setCpuCallstackFramesNum:(uint32_t)a0 { *((uint32_t *)((char *)self + 0xc)) = a0; }
- (uint64_t)resourceAllocationCallstackData { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint32_t)resourceAllocationCallstackFramesNum { return *(const uint32_t *)((const char *)self + 0x10); }
- (void)setResourceAllocationCallstackFramesNum:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)libraryOnlineSource { return *(const uint64_t *)((const char *)self + 0x30); }
- (uint64_t)libraryOfflineSource { return *(const uint64_t *)((const char *)self + 0x38); }
- (uint64_t)libraryHash { return *(const uint64_t *)((const char *)self + 0x40); }
- (uint8_t)isDefaultLibrary { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setIsDefaultLibrary:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)metalFunctionName { return *(const uint64_t *)((const char *)self + 0x48); }
- (uint64_t)metalFunctionFile { return *(const uint64_t *)((const char *)self + 0x50); }
- (uint64_t)metalLogMessage { return *(const uint64_t *)((const char *)self + 0x58); }
@end

@interface GTDisplayRequest : NSObject
@end
@implementation GTDisplayRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setRequestID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTDisplayRequestToken : NSObject
@end
@implementation GTDisplayRequestToken
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface GTDisplayResponse : NSObject
@end
@implementation GTDisplayResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setRequestID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)error { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface GTDisplayShowTextureRequest : NSObject
@end
@implementation GTDisplayShowTextureRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)replayServicePort { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setReplayServicePort:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)dispatchUID { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setDispatchUID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)streamRef { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setStreamRef:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint32_t)slice { return *(const uint32_t *)((const char *)self + 0x10); }
- (void)setSlice:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x10)) = a0; }
- (uint32_t)level { return *(const uint32_t *)((const char *)self + 0x14); }
- (void)setLevel:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x14)) = a0; }
- (uint32_t)depth { return *(const uint32_t *)((const char *)self + 0x18); }
- (void)setDepth:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x18)) = a0; }
- (uint32_t)plane { return *(const uint32_t *)((const char *)self + 0x1c); }
- (void)setPlane:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x1c)) = a0; }
- (uint64_t)pixelFormat { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setPixelFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint64_t)width { return *(const uint64_t *)((const char *)self + 0x40); }
- (void)setWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x40)) = a0; }
- (uint64_t)height { return *(const uint64_t *)((const char *)self + 0x48); }
- (void)setHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x48)) = a0; }
@end

@interface GTDisplayUpdateOverlaysRequest : NSObject
@end
@implementation GTDisplayUpdateOverlaysRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)overlays { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setOverlays:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTDisplayUpdateTerminationRequest : NSObject
@end
@implementation GTDisplayUpdateTerminationRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)path { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)connection { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTDisplayUpdateWindowConfigurationRequest : NSObject
@end
@implementation GTDisplayUpdateWindowConfigurationRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)orientation { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setOrientation:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)windowTitle { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint8_t)visible { return *(const uint8_t *)((const char *)self + 0x10); }
- (void)setVisible:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTFaultingEncoder : NSObject
@end
@implementation GTFaultingEncoder
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)cpuCallstackData { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint32_t)cpuCallstackFramesNum { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setCpuCallstackFramesNum:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)metalLogMessage { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTFileEntry : NSObject
@end
@implementation GTFileEntry
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)path { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)destination { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)fileSize { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTFileTransferOptions : NSObject
@end
@implementation GTFileTransferOptions
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)chunkSize { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setChunkSize:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)compressionAlgorithm { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setCompressionAlgorithm:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTLaunchRequest : NSObject
@end
@implementation GTLaunchRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)environment { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)arguments { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)deviceUDID { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)sessionUUID { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint8_t)preferXPCService { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setPreferXPCService:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (uint8_t)disableDisplay { return *(const uint8_t *)((const char *)self + 0x9); }
- (void)setDisableDisplay:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x9)) = a0; }
@end

@interface GTLocalXPCConnection : NSObject
@end
@implementation GTLocalXPCConnection
- (uint32_t)isTrusted { return (uint32_t)1; }
@end

@interface GTLoopbackReplyStream : NSObject
@end
@implementation GTLoopbackReplyStream
- (uint64_t)dispatcherId { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setDispatcherId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTMLFunctionDescriptor : NSObject
@end
@implementation GTMLFunctionDescriptor
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)name { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)input { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)output { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)state { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTMLReplayCompileIdentifiers : NSObject
@end
@implementation GTMLReplayCompileIdentifiers
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)odixId { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setOdixId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)delegateId { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setDelegateId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTMLReplayFetchDeviceCapabilities : NSObject
@end
@implementation GTMLReplayFetchDeviceCapabilities
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTMLReplayFetchDeviceCapabilitiesResponse : NSObject
@end
@implementation GTMLReplayFetchDeviceCapabilitiesResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)socName { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTMLReplayFetchInputs : NSObject
@end
@implementation GTMLReplayFetchInputs
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (void)setFetchInputContents:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)entryPoint { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTMLReplayFetchInputsResponse : NSObject
@end
@implementation GTMLReplayFetchInputsResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)inputs { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTMLReplayFetchIntermediates : NSObject
@end
@implementation GTMLReplayFetchIntermediates
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)entryPoint { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTMLReplayFetchModelInfo : NSObject
@end
@implementation GTMLReplayFetchModelInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTMLReplayFetchModelInfoResponse : NSObject
@end
@implementation GTMLReplayFetchModelInfoResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)modelInfo { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTMLReplayFetchViewerGraph : NSObject
@end
@implementation GTMLReplayFetchViewerGraph
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)entryPoint { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTMLReplayFetchViewerGraphResponse : NSObject
@end
@implementation GTMLReplayFetchViewerGraphResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)graphData { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTMLReplayInput : NSObject
@end
@implementation GTMLReplayInput
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTMLReplayIntermediate : NSObject
@end
@implementation GTMLReplayIntermediate
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)intermediateType { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setIntermediateType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)index { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setIndex:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
@end

@interface GTMLReplayIntermediateCounter : NSObject
@end
@implementation GTMLReplayIntermediateCounter
- (void)increment { __atomic_fetch_add((uint64_t *)((char *)self + 8), 1ULL, __ATOMIC_ACQ_REL); }
@end

@interface GTMLReplayIntermediateStreamDispatcher : NSObject
@end
@implementation GTMLReplayIntermediateStreamDispatcher
- (uint64_t)dispatcherId { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setDispatcherId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
@end

@interface GTMLReplayLoadCapture : NSObject
@end
@implementation GTMLReplayLoadCapture
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)completionHandler { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTMLReplayLoadInference : NSObject
@end
@implementation GTMLReplayLoadInference
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)sessionID { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setSessionID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)inferenceID { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setInferenceID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)sessionId { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setSessionId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)inferenceId { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setInferenceId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)completionHandler { return *(const uint64_t *)((const char *)self + 0x28); }
@end

@interface GTMLReplayLoadInputs : NSObject
@end
@implementation GTMLReplayLoadInputs
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)entryPoint { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTMLReplayLoadModel : NSObject
@end
@implementation GTMLReplayLoadModel
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)delegateType { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setDelegateType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)preferredUnitKind { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setPreferredUnitKind:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)allowedUnitKinds { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setAllowedUnitKinds:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)completionHandler { return *(const uint64_t *)((const char *)self + 0x38); }
@end

@interface GTMLReplayModelInfo : NSObject
@end
@implementation GTMLReplayModelInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)entryPoint { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)functions { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface GTMLReplayRequest : NSObject
@end
@implementation GTMLReplayRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setRequestID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)requestId { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setRequestId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)version { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTMLReplayResponse : NSObject
@end
@implementation GTMLReplayResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setRequestID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)requestId { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setRequestId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)version { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)error { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTMLReplayServiceXPCProxy : NSObject
@end
@implementation GTMLReplayServiceXPCProxy
- (uint64_t)processInfo { return *(const uint64_t *)((const char *)self + 0x38); }
- (uint64_t)serviceProperties { return *(const uint64_t *)((const char *)self + 0x40); }
- (uint64_t)deviceUDID { return *(const uint64_t *)((const char *)self + 0x48); }
- (uint64_t)servicePort { return *(const uint64_t *)((const char *)self + 0x50); }
@end

@interface GTMLReplayToken : NSObject
@end
@implementation GTMLReplayToken
- (uint32_t)cancel { return (uint32_t)0; }
- (uint64_t)requestId { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTMLTensor : NSObject
@end
@implementation GTMLTensor
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)format { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTMLValueDescriptor : NSObject
@end
@implementation GTMLValueDescriptor
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)name { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)valueType { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setValueType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)dataType { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setDataType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)dimensions { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)pixelFormatType { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setPixelFormatType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
@end

@interface GTMTLCaptureServiceXPCProxy : NSObject
@end
@implementation GTMTLCaptureServiceXPCProxy
- (uint64_t)serviceProperties { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTMTLReplayServiceXPCProxy : NSObject
@end
@implementation GTMTLReplayServiceXPCProxy
- (uint64_t)processInfo { return *(const uint64_t *)((const char *)self + 0x58); }
- (uint64_t)serviceProperties { return *(const uint64_t *)((const char *)self + 0x60); }
- (uint64_t)deviceUDID { return *(const uint64_t *)((const char *)self + 0x68); }
- (uint64_t)servicePort { return *(const uint64_t *)((const char *)self + 0x70); }
@end

@interface GTODIECaptureDescriptor : NSObject
@end
@implementation GTODIECaptureDescriptor
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)inferenceWindowSize { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setInferenceWindowSize:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTODIECaptureInference : NSObject
@end
@implementation GTODIECaptureInference
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)sessionId { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setSessionId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)inferenceId { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setInferenceId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTODIECaptureInferenceEvent : NSObject
@end
@implementation GTODIECaptureInferenceEvent
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)eventType { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setEventType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)timestamp { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setTimestamp:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
@end

@interface GTProcessInfo : NSObject
@end
@implementation GTProcessInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)processName { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)arguments { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)environment { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)bundleIdentifier { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint32_t)processIdentifier { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setProcessIdentifier:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
- (uint32_t)ppid { return *(const uint32_t *)((const char *)self + 0xc); }
- (void)setPpid:(uint32_t)a0 { *((uint32_t *)((char *)self + 0xc)) = a0; }
@end

@interface GTProcessService : NSObject
@end
@implementation GTProcessService
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)serviceProperties { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)processInfo { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface GTProcessState : NSObject
@end
@implementation GTProcessState
- (void)setIsSuspended:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTRejectedConnectionReport : NSObject
@end
@implementation GTRejectedConnectionReport
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)pid { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setPid:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTReplayADSReplyStream : NSObject
@end
@implementation GTReplayADSReplyStream
- (uint64_t)dispatcherId { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setDispatcherId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
@end

@interface GTReplayConfiguration : NSObject
@end
@implementation GTReplayConfiguration
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint8_t)forceLoadActionClear { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setForceLoadActionClear:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (uint8_t)forceLoadUnusedResources { return *(const uint8_t *)((const char *)self + 0x9); }
- (void)setForceLoadUnusedResources:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x9)) = a0; }
- (uint8_t)forceResourcesResident { return *(const uint8_t *)((const char *)self + 0xa); }
- (void)setForceResourcesResident:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xa)) = a0; }
- (uint8_t)forceWaitUntilCompleted { return *(const uint8_t *)((const char *)self + 0xb); }
- (void)setForceWaitUntilCompleted:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xb)) = a0; }
- (uint8_t)disableOptimizeRestores { return *(const uint8_t *)((const char *)self + 0xc); }
- (void)setDisableOptimizeRestores:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xc)) = a0; }
- (uint8_t)disableHeapTextureCompression { return *(const uint8_t *)((const char *)self + 0xd); }
- (void)setDisableHeapTextureCompression:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xd)) = a0; }
- (uint8_t)enableStopOnError { return *(const uint8_t *)((const char *)self + 0xe); }
- (void)setEnableStopOnError:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xe)) = a0; }
- (uint8_t)enableDisplayOnDevice { return *(const uint8_t *)((const char *)self + 0xf); }
- (void)setEnableDisplayOnDevice:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xf)) = a0; }
- (uint8_t)enableReplayFromOtherPlatforms { return *(const uint8_t *)((const char *)self + 0x10); }
- (void)setEnableReplayFromOtherPlatforms:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x10)) = a0; }
- (uint8_t)enableValidation { return *(const uint8_t *)((const char *)self + 0x11); }
- (void)setEnableValidation:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x11)) = a0; }
- (uint8_t)enableCapture { return *(const uint8_t *)((const char *)self + 0x12); }
- (void)setEnableCapture:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x12)) = a0; }
- (uint8_t)enableHUD { return *(const uint8_t *)((const char *)self + 0x13); }
- (void)setEnableHUD:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x13)) = a0; }
- (uint8_t)enableLiveICBs { return *(const uint8_t *)((const char *)self + 0x14); }
- (void)setEnableLiveICBs:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x14)) = a0; }
@end

@interface GTReplayDecodeAB : NSObject
@end
@implementation GTReplayDecodeAB
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayDecodeGenericAccelerationStructure : NSObject
@end
@implementation GTReplayDecodeGenericAccelerationStructure
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayDecodeICB : NSObject
@end
@implementation GTReplayDecodeICB
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchAccelerationStructure : NSObject
@end
@implementation GTReplayFetchAccelerationStructure
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchBuffer : NSObject
@end
@implementation GTReplayFetchBuffer
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchHeap : NSObject
@end
@implementation GTReplayFetchHeap
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchImageBlock : NSObject
@end
@implementation GTReplayFetchImageBlock
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchInto : NSObject
@end
@implementation GTReplayFetchInto
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchIntoTexture : NSObject
@end
@implementation GTReplayFetchIntoTexture
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchMLGraph : NSObject
@end
@implementation GTReplayFetchMLGraph
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchMLGraphData : NSObject
@end
@implementation GTReplayFetchMLGraphData
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchMLIntermediateData : NSObject
@end
@implementation GTReplayFetchMLIntermediateData
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchPipelineBinaries : NSObject
@end
@implementation GTReplayFetchPipelineBinaries
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchPostVertex : NSObject
@end
@implementation GTReplayFetchPostVertex
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchTensor : NSObject
@end
@implementation GTReplayFetchTensor
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchTexture : NSObject
@end
@implementation GTReplayFetchTexture
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchThreadgroup : NSObject
@end
@implementation GTReplayFetchThreadgroup
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayFetchWireframe : NSObject
@end
@implementation GTReplayFetchWireframe
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayLoadRequest : NSObject
@end
@implementation GTReplayLoadRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayProfileBatchFilteredCounters : NSObject
@end
@implementation GTReplayProfileBatchFilteredCounters
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayProfileDerivedCounters : NSObject
@end
@implementation GTReplayProfileDerivedCounters
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayProfileReplyStream : NSObject
@end
@implementation GTReplayProfileReplyStream
- (uint64_t)dispatcherId { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setDispatcherId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
@end

@interface GTReplayProfileRequest : NSObject
@end
@implementation GTReplayProfileRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayProfileTimeline : NSObject
@end
@implementation GTReplayProfileTimeline
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayQueryConfiguration : NSObject
@end
@implementation GTReplayQueryConfiguration
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayQueryDerivedCounters : NSObject
@end
@implementation GTReplayQueryDerivedCounters
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayQueryDeviceCapabilities : NSObject
@end
@implementation GTReplayQueryDeviceCapabilities
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayQueryICBTranslation : NSObject
@end
@implementation GTReplayQueryICBTranslation
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayQueryPerformanceState : NSObject
@end
@implementation GTReplayQueryPerformanceState
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayQueryRasterMap : NSObject
@end
@implementation GTReplayQueryRasterMap
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayQueryResourceUsage : NSObject
@end
@implementation GTReplayQueryResourceUsage
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayQuerySessionInfo : NSObject
@end
@implementation GTReplayQuerySessionInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayRaytraceRequest : NSObject
@end
@implementation GTReplayRaytraceRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayRequest : NSObject
@end
@implementation GTReplayRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setRequestID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTReplayRequestBatch : NSObject
@end
@implementation GTReplayRequestBatch
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setRequestID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint32_t)priority { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setPriority:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)requests { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)completionHandler { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTReplayRequestToken : NSObject
@end
@implementation GTReplayRequestToken
- (uint64_t)tokenId { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTReplayResponse : NSObject
@end
@implementation GTReplayResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)version { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setRequestID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)data { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)error { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTReplayResponseStream : NSObject
@end
@implementation GTReplayResponseStream
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint32_t)state { return *(const uint32_t *)((const char *)self + 0x28); }
- (void)setState:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x28)) = a0; }
@end

@interface GTReplaySessionInfo : NSObject
@end
@implementation GTReplaySessionInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)gputraceURL { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)shaderDebuggerVersion { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setShaderDebuggerVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint8_t)supportsMTL4ShaderDebugger { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setSupportsMTL4ShaderDebugger:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (uint8_t)supportsMTL4ShaderReload { return *(const uint8_t *)((const char *)self + 0x9); }
- (void)setSupportsMTL4ShaderReload:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x9)) = a0; }
- (uint64_t)shaderProfilerVersion { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setShaderProfilerVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)accelerationViewerVersion { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setAccelerationViewerVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
@end

@interface GTReplayShaderDebugFragment : NSObject
@end
@implementation GTReplayShaderDebugFragment
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayShaderDebugKernel : NSObject
@end
@implementation GTReplayShaderDebugKernel
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayShaderDebugMesh : NSObject
@end
@implementation GTReplayShaderDebugMesh
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayShaderDebugObject : NSObject
@end
@implementation GTReplayShaderDebugObject
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayShaderDebugPostTessellationVertex : NSObject
@end
@implementation GTReplayShaderDebugPostTessellationVertex
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayShaderDebugRequest : NSObject
@end
@implementation GTReplayShaderDebugRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayShaderDebugVertex : NSObject
@end
@implementation GTReplayShaderDebugVertex
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayUpdateAccelerationStructureSession : NSObject
@end
@implementation GTReplayUpdateAccelerationStructureSession
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayUpdateConfiguration : NSObject
@end
@implementation GTReplayUpdateConfiguration
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayUpdateLibrary : NSObject
@end
@implementation GTReplayUpdateLibrary
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayUpdateLibraryCache : NSObject
@end
@implementation GTReplayUpdateLibraryCache
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayUpdateResult : NSObject
@end
@implementation GTReplayUpdateResult
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayUpdateTermination : NSObject
@end
@implementation GTReplayUpdateTermination
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTReplayerDisplayRequest : NSObject
@end
@implementation GTReplayerDisplayRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTServiceObserver : NSObject
@end
@implementation GTServiceObserver
- (uint64_t)replyStream { return *(const uint64_t *)((const char *)self + 0x8); }
@end

@interface GTServiceProperties : NSObject
@end
@implementation GTServiceProperties
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)protocolName { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)protocolMethods { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)deviceUDID { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)servicePort { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setServicePort:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint32_t)platform { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setPlatform:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)version { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)accessLevel { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setAccessLevel:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
@end

@interface GTStashEvent : NSObject
@end
@implementation GTStashEvent
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)eventType { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setEventType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTStashItem : NSObject
@end
@implementation GTStashItem
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)sessionId { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setSessionId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)itemId { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setItemId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
@end

@interface GTStashSession : NSObject
@end
@implementation GTStashSession
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)sessionId { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setSessionId:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTStashSessionDescriptor : NSObject
@end
@implementation GTStashSessionDescriptor
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)windowSize { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setWindowSize:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTTelemetryConfiguration : NSObject
@end
@implementation GTTelemetryConfiguration
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (float)reportFrequencyInSeconds { return *(const float *)((const char *)self + 0x8); }
- (void)setReportFrequencyInSeconds:(float)a0 { *((float *)((char *)self + 0x8)) = a0; }
@end

@interface GTTelemetryDeviceObject : NSObject
@end
@implementation GTTelemetryDeviceObject
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)streamRef { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setStreamRef:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)gpuTime { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)commits { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setCommits:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
@end

@interface GTTelemetryLayerObject : NSObject
@end
@implementation GTTelemetryLayerObject
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)streamRef { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setStreamRef:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)frames { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setFrames:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)fps { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTTelemetryQueryConfiguration : NSObject
@end
@implementation GTTelemetryQueryConfiguration
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTTelemetryQueryStatistics : NSObject
@end
@implementation GTTelemetryQueryStatistics
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTTelemetryQueueObject : NSObject
@end
@implementation GTTelemetryQueueObject
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)streamRef { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setStreamRef:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)gpuTime { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)commits { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setCommits:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
@end

@interface GTTelemetryRecordObject : NSObject
@end
@implementation GTTelemetryRecordObject
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (float)min { return *(const float *)((const char *)self + 0x8); }
- (void)setMin:(float)a0 { *((float *)((char *)self + 0x8)) = a0; }
- (float)max { return *(const float *)((const char *)self + 0xc); }
- (void)setMax:(float)a0 { *((float *)((char *)self + 0xc)) = a0; }
- (float)average { return *(const float *)((const char *)self + 0x10); }
- (void)setAverage:(float)a0 { *((float *)((char *)self + 0x10)) = a0; }
@end

@interface GTTelemetryRequest : NSObject
@end
@implementation GTTelemetryRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setRequestID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
@end

@interface GTTelemetryRequestBatch : NSObject
@end
@implementation GTTelemetryRequestBatch
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setRequestID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)requests { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)completionHandler { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface GTTelemetryRequestToken : NSObject
@end
@implementation GTTelemetryRequestToken
- (uint64_t)tokenId { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTTelemetryResponse : NSObject
@end
@implementation GTTelemetryResponse
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)version { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setRequestID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)data { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)error { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTTelemetryStatistics : NSObject
@end
@implementation GTTelemetryStatistics
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)devices { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)queues { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)layers { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)temporalScalers { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setTemporalScalers:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
@end

@interface GTTelemetryUpdateConfiguration : NSObject
@end
@implementation GTTelemetryUpdateConfiguration
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface GTTpacketRequest : NSObject
@end
@implementation GTTpacketRequest
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)selector { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)requests { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)requestID { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setRequestID:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)label { return *(const uint64_t *)((const char *)self + 0x20); }
@end

@interface GTUnsupportedFenumInfo : NSObject
@end
@implementation GTUnsupportedFenumInfo
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint64_t)fenum { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)category { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)customMessage { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)customRecoverySuggestion { return *(const uint64_t *)((const char *)self + 0x20); }
@end
