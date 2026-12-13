// SPDX-License-Identifier: MIT
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import "IntelGtMetalCompute.h"
#import "IntelGtMetalClear.h"
#include <dlfcn.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static void traceStep(unsigned int number, const char *action) {
    fprintf(stderr,"STEP %02u %s\n",number,action);
    fflush(stderr);
}

static id<MTLDevice> triangleDevice(NSString *path) {
    traceStep(1,"create NSBundle from plugin path");
    NSBundle *bundle=[NSBundle bundleWithPath:path];
    traceStep(2,"read plugin executable path");
    const char *executable=bundle.executablePath.fileSystemRepresentation;
    traceStep(3,"dlopen plugin executable");
    void *image=executable ? dlopen(executable,RTLD_NOW|RTLD_LOCAL) : NULL;
    traceStep(4,"resolve offscreen device factory");
    id<MTLDevice> (*create)(void)=image ?
        (id<MTLDevice> (*)(void))dlsym(image,"IGGTCreateOffscreenClearDevice") : NULL;
    if (!create) {
        const char *error=dlerror();
        fprintf(stderr,"Could not load IntelGt triangle device: %s\n",error ? error : "bundle unavailable");
        return nil;
    }
    traceStep(5,"invoke offscreen device factory");
    return create();
}

static float edge(float ax,float ay,float bx,float by,float px,float py) {
    return (px-ax)*(by-ay)-(py-ay)*(bx-ax);
}

static unsigned char channel(float value) {
    if (value<=0.0f) return 0;
    if (value>=1.0f) return 255;
    return (unsigned char)(value*255.0f+0.5f);
}

int main(int argc,char **argv) {
    if (argc!=2) {
        fputs("Usage: triangle /absolute/path/to/IntelGtMetalDevice.bundle\n",stderr);
        return 64;
    }
    @autoreleasepool {
        id<MTLDevice> device=triangleDevice([NSString stringWithUTF8String:argv[1]]);
        traceStep(6,"create Metal command queue");
        id<MTLCommandQueue> queue=[device newCommandQueue];
        if (!device || !queue) {
            fputs("A Stage 3 BCS runtime window and administrator access are required\n",stderr);
            return 2;
        }
        enum { width=21, height=17 };
        traceStep(7,"create BGRA8 render-target descriptor");
        MTLTextureDescriptor *textureDescriptor=[MTLTextureDescriptor
            texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:width height:height mipmapped:NO];
        textureDescriptor.storageMode=MTLStorageModeShared;
        textureDescriptor.usage=MTLTextureUsageRenderTarget;
        traceStep(8,"allocate render-target texture");
        id<MTLTexture> texture=[device newTextureWithDescriptor:textureDescriptor];
        IGGTTriangleVertex vertices[3]={
            {{-1.0f,-1.0f},{1.0f,0.0f,0.0f,1.0f}},
            {{ 1.0f,-1.0f},{0.0f,1.0f,0.0f,1.0f}},
            {{-1.0f, 1.0f},{0.0f,0.0f,1.0f,1.0f}}};
        traceStep(9,"allocate triangle vertex buffer");
        id<MTLBuffer> vertexBuffer=[device newBufferWithBytes:vertices length:sizeof(vertices)
            options:MTLResourceStorageModeShared];
        traceStep(10,"compile inline Metal triangle shader");
        id<MTLLibrary> library=[device newLibraryWithSource:IGGT_METAL_TRIANGLE_SOURCE options:nil error:nil];
        traceStep(11,"create render-pipeline descriptor");
        MTLRenderPipelineDescriptor *pipelineDescriptor=[MTLRenderPipelineDescriptor new];
        pipelineDescriptor.vertexFunction=[library newFunctionWithName:@"iggt_triangle_vertex_main"];
        pipelineDescriptor.fragmentFunction=[library newFunctionWithName:@"iggt_triangle_fragment_main"];
        pipelineDescriptor.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        NSError *error=nil;
        traceStep(12,"compile Metal render pipeline");
        id<MTLRenderPipelineState> pipeline=[device
            newRenderPipelineStateWithDescriptor:pipelineDescriptor error:&error];
        if (!texture || !vertexBuffer || !library || !pipeline) {
            fprintf(stderr,"Triangle setup failed: %s\n",error.localizedDescription.UTF8String ?: "unknown error");
            return 1;
        }
        traceStep(13,"create render-pass descriptor");
        MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
        pass.colorAttachments[0].texture=texture;
        pass.colorAttachments[0].loadAction=MTLLoadActionClear;
        pass.colorAttachments[0].storeAction=MTLStoreActionStore;
        pass.colorAttachments[0].clearColor=MTLClearColorMake(0,0,0,1);
        traceStep(14,"create Metal command buffer");
        id<MTLCommandBuffer> command=[queue commandBuffer];
        traceStep(15,"create render command encoder");
        id<MTLRenderCommandEncoder> encoder=[command renderCommandEncoderWithDescriptor:pass];
        traceStep(16,"bind render pipeline");
        [encoder setRenderPipelineState:pipeline];
        traceStep(17,"bind vertex buffer");
        [encoder setVertexBuffer:vertexBuffer offset:0 atIndex:0];
        traceStep(18,"encode triangle primitive");
        [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        traceStep(19,"end render encoding");
        [encoder endEncoding];
        traceStep(20,"commit Metal command buffer");
        [command commit];
        traceStep(21,"wait for Metal command completion");
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusCompleted) {
            fprintf(stderr,"Triangle command failed: %s\n",command.error.localizedDescription.UTF8String ?: "unknown error");
            return 1;
        }

        unsigned char pixels[height][width*4];
        memset(pixels,0xdd,sizeof(pixels));
        traceStep(22,"read BGRA8 render-target texture");
        [texture getBytes:pixels bytesPerRow:width*4
            fromRegion:MTLRegionMake2D(0,0,width,height) mipmapLevel:0];
        const float x[3]={0.0f,(float)width,0.0f};
        const float y[3]={(float)height,(float)height,0.0f};
        const float area=edge(x[0],y[0],x[1],y[1],x[2],y[2]);
        NSUInteger covered=0;
        for (NSUInteger row=0;row<height;++row) {
            for (NSUInteger column=0;column<width;++column) {
                const float px=(float)column+0.5f,py=(float)row+0.5f;
                const float w0=edge(x[1],y[1],x[2],y[2],px,py)/area;
                const float w1=edge(x[2],y[2],x[0],y[0],px,py)/area;
                const float w2=edge(x[0],y[0],x[1],y[1],px,py)/area;
                const unsigned char *pixel=pixels[row]+column*4;
                unsigned char expected[4]={0,0,0,255};
                if (w0>=0 && w1>=0 && w2>=0) {
                    ++covered;
                    expected[0]=channel(w0*0+w1*0+w2*1);
                    expected[1]=channel(w0*0+w1*1+w2*0);
                    expected[2]=channel(w0*1+w1*0+w2*0);
                }
                if (memcmp(pixel,expected,sizeof(expected))!=0) {
                    fprintf(stderr,"Triangle BGRA mismatch at row %lu column %lu\n",
                            (unsigned long)row,(unsigned long)column);
                    return 1;
                }
            }
        }
        traceStep(23,"finish exact BGRA8 pixel verification");
        printf("PASS: Metal triangle API path, %lu exact BGRA8 pixels, %lu covered, BCS copy readback\n",
               (unsigned long)(width*height),(unsigned long)covered);
    }
    return 0;
}
