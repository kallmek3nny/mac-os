#import <Foundation/Foundation.h>
#import "IntelGtMetalCompute.h"
#import "probe-device.h"
#include <dlfcn.h>
#include <stdlib.h>
#include <string.h>

static id<MTLDevice> computeDevice(void) {
    const char *bundlePath=getenv("IGGT_DIRECT_BUNDLE");
    if (bundlePath) {
        NSBundle *bundle=[NSBundle bundleWithPath:[NSString stringWithUTF8String:bundlePath]];
        const char *executable=bundle.executablePath.fileSystemRepresentation;
        void *image=executable ? dlopen(executable,RTLD_NOW|RTLD_LOCAL) : NULL;
        id<MTLDevice> (*create)(void)=image ? (id<MTLDevice> (*)(void))dlsym(image,"IGGTCreateComputeDevice") : NULL;
        if (!create) {
            const char *error=dlerror();
            fprintf(stderr,"Could not load IntelGt direct compute device: %s\n",error ? error : "bundle unavailable");
        }
        return create ? create() : nil;
    }
    const uint64_t bridgeID=IGGTBridgeRegistryID();
    for (id<MTLDevice> candidate in MTLCopyAllDevices()) {
        if (bridgeID && candidate.registryID==bridgeID) return candidate;
    }
    return nil;
}

int main(int argc, char **argv) {
    if (argc>3 || (argc>=2 && (strlen(argv[1])!=1 || argv[1][0]<'1' || argv[1][0]>'3'))) return 64;
    if (argc==3 && strcmp(argv[2],"abs")!=0) return 64;
    const unsigned seed=argc>=2 ? (unsigned)(argv[1][0]-'1') : 0;
    const BOOL absolute=argc==3;
    @autoreleasepool {
        id<MTLDevice> device=computeDevice();
        if (!device) {
            fputs("IntelGt compute device unavailable\n",stderr);
            return 2;
        }
        id<MTLCommandQueue> queue=[device newCommandQueue];
        if (!queue) {
            fputs("IntelGt queue unavailable; run as administrator with the backend window open\n",stderr);
            return 3;
        }
        NSError *error=nil;
        if ([device newLibraryWithSource:@"unsupported source" options:nil error:&error] || !error) return 1;
        error=nil;
        NSString *source=absolute ? IGGT_METAL_ABS_SOURCE : IGGT_METAL_SQUARE_SOURCE;
        id<MTLLibrary> library=[device newLibraryWithSource:source options:nil error:&error];
        id<MTLFunction> function=[library newFunctionWithName:absolute ? @"iggt_abs" : @"iggt_square"];
        id<MTLComputePipelineState> pipeline=[device newComputePipelineStateWithFunction:function error:&error];
        if (!pipeline) {
            fprintf(stderr,"pipeline unavailable: %s\n",error.localizedDescription.UTF8String ?: "unknown");
            return 1;
        }
        const NSUInteger capacity=IGGT_COMPUTE_JOBS*IGGT_COMPUTE_LANES;
        const NSUInteger count=seed==2 ? 17 : capacity;
        const NSUInteger indexOffset=seed==2 ? 1 : 0;
        const NSUInteger inputCount=count+indexOffset;
        const NSUInteger outputCount=inputCount+indexOffset;
        int values[IGGT_COMPUTE_JOBS*IGGT_COMPUTE_LANES];
        for (NSUInteger index=0; index<inputCount; ++index)
            values[index]=(int)(((seed*capacity+index)*53+11)%4095)-2047;
        id<MTLBuffer> input=[device newBufferWithBytes:values length:inputCount*sizeof(int) options:MTLResourceStorageModeShared];
        id<MTLBuffer> output=[device newBufferWithLength:outputCount*sizeof(unsigned int) options:MTLResourceStorageModeShared];
        if (!input || !output) return 1;
        unsigned int *results=output.contents;
        for (NSUInteger index=0; index<outputCount; ++index)
            results[index]=0xffffffffu;
        id<MTLCommandBuffer> command=[queue commandBuffer];
        id<MTLComputeCommandEncoder> encoder=[command computeCommandEncoder];
        if (!encoder) return 1;
        [encoder setComputePipelineState:pipeline];
        [encoder setBuffer:input offset:indexOffset*sizeof(int) atIndex:0];
        [encoder setBuffer:output offset:indexOffset*sizeof(unsigned int) atIndex:1];
        const MTLSize group=MTLSizeMake(IGGT_METAL_THREADGROUP_WIDTH,1,1);
        if (seed==1)
            [encoder dispatchThreadgroups:MTLSizeMake(count/group.width,1,1) threadsPerThreadgroup:group];
        else
            [encoder dispatchThreads:MTLSizeMake(count,1,1) threadsPerThreadgroup:group];
        [encoder endEncoding];
        [command commit];
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusCompleted) {
            fprintf(stderr,"Metal command failed: %s\n",command.error.localizedDescription.UTF8String ?: "unknown");
            return 1;
        }
        for (NSUInteger index=0; index<outputCount; ++index) {
            unsigned int expected=0xffffffffu;
            if (index>=indexOffset && index<indexOffset+count) {
                const int value=values[index];
                expected=(unsigned int)(absolute ? (value<0 ? -value : value) : value*value);
            }
            if (results[index]!=expected) {
                fprintf(stderr,"GPU output mismatch at %lu\n",(unsigned long)index);
                return 1;
            }
        }
        printf("PASS: Metal command returned %lu correct GPU results\n",(unsigned long)count);
        return 0;
    }
}
