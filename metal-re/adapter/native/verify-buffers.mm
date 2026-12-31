// SPDX-License-Identifier: MIT
// Repeated ordinary Metal allocation, blit and retirement with short-lived
// command buffers. Retain a previous input across the next allocation pair.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

int main(int argc,char **argv) {
    @autoreleasepool {
        char *end=nullptr;
        const long rounds=argc==2 ? std::strtol(argv[1],&end,10) : 192;
        if (argc>2 || (end && *end) || rounds<1 || rounds>4096) return 1;
        id<MTLDevice> dev=MTLCreateSystemDefaultDevice();
        id<MTLCommandQueue> queue=[dev newCommandQueue];
        if (!dev || !queue) return 2;
        constexpr size_t sizes[]={4096,65536,131072,524288,1843200,262144};
        std::vector<unsigned char> reference(1843200);
        id<MTLBuffer> previous=nil;
        size_t priorBytes=0,total=0;
        const auto start=std::chrono::steady_clock::now();
        for (long i=0;i<rounds;++i) @autoreleasepool {
            const size_t bytes=sizes[i%(sizeof(sizes)/sizeof(sizes[0]))];
            id<MTLBuffer> source=[dev newBufferWithLength:bytes options:MTLResourceStorageModeShared];
            id<MTLBuffer> target=[dev newBufferWithLength:bytes options:MTLResourceStorageModeShared];
            if (!source || !target || !source.contents || !target.contents ||
                source.length<bytes || target.length<bytes || source.contents==target.contents) return 3;
            if (previous && std::memcmp(previous.contents,reference.data(),priorBytes)) return 4;
            for (size_t j=0;j<bytes;++j) reference[j]=static_cast<unsigned char>(i*17u+j*29u+j/4096u);
            std::memcpy(source.contents,reference.data(),bytes);
            std::memset(target.contents,0xa5,bytes);
            auto cb=[queue commandBuffer]; auto blit=[cb blitCommandEncoder];
            [blit copyFromBuffer:source sourceOffset:0 toBuffer:target destinationOffset:0 size:bytes];
            [blit endEncoding]; [cb commit]; [cb waitUntilCompleted];
            if (cb.status!=MTLCommandBufferStatusCompleted) {
                NSLog(@"Blit %ld (%zu bytes): %@",i,bytes,cb.error); return 5;
            }
            if (std::memcmp(target.contents,reference.data(),bytes) || std::memcmp(source.contents,reference.data(),bytes)) {
                std::fprintf(stderr,"Buffer comparison failed at round %ld (%zu bytes)\n",i,bytes); return 6;
            }
            previous=source; priorBytes=bytes; total+=bytes;
        }
        const double elapsed=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
        std::printf("%ld completed blits, %zu exact bytes, %ld new buffers, %.3f s\n",rounds,total,rounds*2,elapsed);
        return 0;
    }
}
