/* Instruction-matching decompilation of 26B131-arm64e MetalMetrics.framework
 * Objective-C ARC property accessors, .cxx_destruct methods, and all 24
 * MTLMetricsPerFrameMetrics_Impl metric getters (32 exact functions).
 */

#define nil ((id)0)
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef _Bool BOOL;

__attribute__((objc_root_class))
@interface NSObject {
    Class isa;
}
@end

struct MTLMetricsFrameData {
    double cpuDrawableOnScreen;              /* +0x00 (shared with cpuDrawableOnScreenDuration) */
    double cpuClientPresentationLateness;    /* +0x08 */
    double cpuOnGlassPresentationLateness;   /* +0x10 */
    double cpuPresentInterval;               /* +0x18 */
    double cpuDrawableAcquireToPresent;      /* +0x20 */
    double pad28[2];                         /* +0x28..+0x30 */
    double cpuFirstCommandBufferBegin;       /* +0x38 */
    double cpuLastCommandBufferEnd;          /* +0x40 */
    double cpuCommandBufferActive;           /* +0x48 */
    double gpuFirstCommandBufferBegin;       /* +0x50 */
    double gpuLastCommandBufferEnd;          /* +0x58 */
    double gpuCommandBufferActive;           /* +0x60 */
    double cpuNextDrawableRequestTime;       /* +0x68 */
    double cpuNextDrawableAcquiredTime;      /* +0x70 */
    double cpuDrawableOnScreenTime;          /* +0x78 */
    uint64_t pad80;                          /* +0x80 */
    uint64_t numberOfCommandBuffers;         /* +0x88 */
    uint64_t frameNumber;                    /* +0x90 */
    uint64_t pad98;                          /* +0x98 */
    uint32_t imageQueueId;                   /* +0xa0 */
    uint32_t surfaceID;                      /* +0xa4 */
    uint64_t drawableID;                     /* +0xa8 */
    double lastUpdateTime;                   /* +0xb0 */
    BOOL detached;                           /* +0xb8 */
    BOOL presented;                          /* +0xb9 */
    BOOL isMainLayer;                        /* +0xba */
};

/* Apple arm64e selector stub: bl _objc_msgSend$bytes */
extern const struct MTLMetricsFrameData *objc_msgSend_bytes(id bundle);

@interface MTLMetricsMetricListenerObject : NSObject
@property (weak) id listener;
@property (weak) id layer;
@end

@implementation MTLMetricsMetricListenerObject
@end

@interface MTLMetricsService_Impl : NSObject {
    id _listeners;
}
@property (weak) id targetLayer;
@end

@implementation MTLMetricsService_Impl
@end

@interface MTLMetricsPerFrameMetrics_Impl : NSObject {
    id _bundle;
}
- (double)cpuNextDrawableRequestTime;
- (double)cpuNextDrawableAcquiredTime;
- (double)cpuPresentInterval;
- (double)cpuClientPresentationLateness;
- (double)cpuOnGlassPresentationLateness;
- (double)cpuDrawableOnScreenTime;
- (double)cpuDrawableAcquireToPresent;
- (double)cpuDrawableOnScreen;
- (double)cpuDrawableOnScreenDuration;
- (double)cpuFirstCommandBufferBegin;
- (double)cpuLastCommandBufferEnd;
- (double)cpuCommandBufferActive;
- (double)gpuFirstCommandBufferBegin;
- (double)gpuLastCommandBufferEnd;
- (double)gpuCommandBufferActive;
- (uint64_t)numberOfCommandBuffers;
- (uint64_t)frameNumber;
- (uint32_t)imageQueueId;
- (uint32_t)surfaceID;
- (uint64_t)drawableID;
- (BOOL)detached;
- (BOOL)presented;
- (BOOL)isMainLayer;
- (double)lastUpdateTime;
@end

@implementation MTLMetricsPerFrameMetrics_Impl
- (double)cpuNextDrawableRequestTime { return objc_msgSend_bytes(_bundle)->cpuNextDrawableRequestTime; }
- (double)cpuNextDrawableAcquiredTime { return objc_msgSend_bytes(_bundle)->cpuNextDrawableAcquiredTime; }
- (double)cpuPresentInterval { return objc_msgSend_bytes(_bundle)->cpuPresentInterval; }
- (double)cpuClientPresentationLateness { return objc_msgSend_bytes(_bundle)->cpuClientPresentationLateness; }
- (double)cpuOnGlassPresentationLateness { return objc_msgSend_bytes(_bundle)->cpuOnGlassPresentationLateness; }
- (double)cpuDrawableOnScreenTime { return objc_msgSend_bytes(_bundle)->cpuDrawableOnScreenTime; }
- (double)cpuDrawableAcquireToPresent { return objc_msgSend_bytes(_bundle)->cpuDrawableAcquireToPresent; }
- (double)cpuDrawableOnScreen { return objc_msgSend_bytes(_bundle)->cpuDrawableOnScreen; }
- (double)cpuDrawableOnScreenDuration { return objc_msgSend_bytes(_bundle)->cpuDrawableOnScreen; }
- (double)cpuFirstCommandBufferBegin { return objc_msgSend_bytes(_bundle)->cpuFirstCommandBufferBegin; }
- (double)cpuLastCommandBufferEnd { return objc_msgSend_bytes(_bundle)->cpuLastCommandBufferEnd; }
- (double)cpuCommandBufferActive { return objc_msgSend_bytes(_bundle)->cpuCommandBufferActive; }
- (double)gpuFirstCommandBufferBegin { return objc_msgSend_bytes(_bundle)->gpuFirstCommandBufferBegin; }
- (double)gpuLastCommandBufferEnd { return objc_msgSend_bytes(_bundle)->gpuLastCommandBufferEnd; }
- (double)gpuCommandBufferActive { return objc_msgSend_bytes(_bundle)->gpuCommandBufferActive; }
- (uint64_t)numberOfCommandBuffers { return objc_msgSend_bytes(_bundle)->numberOfCommandBuffers; }
- (uint64_t)frameNumber { return objc_msgSend_bytes(_bundle)->frameNumber; }
- (uint32_t)imageQueueId { return objc_msgSend_bytes(_bundle)->imageQueueId; }
- (uint32_t)surfaceID { return objc_msgSend_bytes(_bundle)->surfaceID; }
- (uint64_t)drawableID { return objc_msgSend_bytes(_bundle)->drawableID; }
- (BOOL)detached { return objc_msgSend_bytes(_bundle)->detached; }
- (BOOL)presented { return objc_msgSend_bytes(_bundle)->presented; }
- (BOOL)isMainLayer { return objc_msgSend_bytes(_bundle)->isMainLayer; }
- (double)lastUpdateTime { return objc_msgSend_bytes(_bundle)->lastUpdateTime; }
@end
