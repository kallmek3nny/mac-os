// SPDX-License-Identifier: MIT
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc!=2) {
        fputs("Usage: clear /absolute/path/to/IntelGtMetalDevice.bundle\n",stderr);
        return 64;
    }
    @autoreleasepool {
        NSBundle *bundle=[NSBundle bundleWithPath:[NSString stringWithUTF8String:argv[1]]];
        const char *executable=bundle.executablePath.fileSystemRepresentation;
        void *image=executable ? dlopen(executable,RTLD_NOW|RTLD_LOCAL) : NULL;
        id<MTLDevice> (*create)(void)=image ?
            (id<MTLDevice> (*)(void))dlsym(image,"IGGTCreateOffscreenClearDevice") : NULL;
        if (!create) {
            const char *error=dlerror();
            fprintf(stderr,"Could not load IntelGt clear device: %s\n",error ? error : "bundle unavailable");
            return 2;
        }
        id<MTLDevice> device=create();
        id<MTLCommandQueue> queue=[device newCommandQueue];
        if (!queue) {
            fputs("A Stage 3 BCS runtime window and administrator access are required\n",stderr);
            return 2;
        }
        enum { width=53, height=23, pitch=width*4+9 };
        MTLTextureDescriptor *textureDescriptor=[MTLTextureDescriptor
            texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:width height:height mipmapped:NO];
        textureDescriptor.storageMode=MTLStorageModeShared;
        textureDescriptor.usage=MTLTextureUsageRenderTarget;
        id<MTLTexture> texture=[device newTextureWithDescriptor:textureDescriptor];
        if (!texture) return 1;

        const MTLClearColor colors[]={MTLClearColorMake(1.0,0.25,0,1.0),MTLClearColorMake(0.5,1.0,0.25,0.5)};
        const unsigned char expected[][4]={{0,64,255,255},{64,255,128,128}};
        for (NSUInteger run=0; run<sizeof(colors)/sizeof(colors[0]); ++run) {
            MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
            pass.colorAttachments[0].texture=texture;
            pass.colorAttachments[0].loadAction=MTLLoadActionClear;
            pass.colorAttachments[0].storeAction=MTLStoreActionStore;
            pass.colorAttachments[0].clearColor=colors[run];
            id<MTLCommandBuffer> command=[queue commandBuffer];
            id<MTLRenderCommandEncoder> encoder=[command renderCommandEncoderWithDescriptor:pass];
            if (!encoder) return 1;
            [encoder endEncoding];
            [command commit];
            [command waitUntilCompleted];
            if (command.status!=MTLCommandBufferStatusCompleted) {
                fprintf(stderr,"Metal clear failed: %s\n",command.error.localizedDescription.UTF8String ?: "unknown error");
                return 1;
            }
            unsigned char pixels[height][pitch];
            memset(pixels,0xdd,sizeof(pixels));
            [texture getBytes:pixels bytesPerRow:pitch fromRegion:MTLRegionMake2D(0,0,width,height) mipmapLevel:0];
            for (NSUInteger row=0; row<height; ++row) {
                for (NSUInteger column=0; column<width; ++column) {
                    if (memcmp(pixels[row]+column*4,expected[run],4)!=0) {
                        fprintf(stderr,"BGRA mismatch at row %lu column %lu in pass %lu\n",
                                (unsigned long)row,(unsigned long)column,(unsigned long)(run+1));
                        return 1;
                    }
                }
                for (NSUInteger pad=width*4; pad<pitch; ++pad) if (pixels[row][pad]!=0xdd) return 1;
            }
        }
        printf("PASS: two offscreen Metal clears, %u exact BGRA8 pixels and intact row guards\n",2u*width*height);
    }
    return 0;
}
