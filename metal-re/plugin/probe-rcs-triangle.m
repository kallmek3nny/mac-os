// SPDX-License-Identifier: MIT
// Isolated public-API Metal probe exercising real Tiger Lake RCS 3D GPU
// rasterization and smooth hardware barycentric RGB interpolation.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import "IntelGtMetalCompute.h"
#import "IntelGtMetalClear.h"
#include <dlfcn.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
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
    traceStep(4,"resolve offscreen render device factory");
    id<MTLDevice> (*create)(void)=image ?
        (id<MTLDevice> (*)(void))dlsym(image,"IGGTCreateOffscreenClearDevice") : NULL;
    if (!create) {
        const char *error=dlerror();
        fprintf(stderr,"Could not load IntelGt render device: %s\n",error ? error : "bundle unavailable");
        return nil;
    }
    traceStep(5,"invoke offscreen render device factory");
    return create();
}

static BOOL backendSupportsRcsTriangleDraw(void) {
    io_service_t service=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching("IntelGtBringup"));
    if (!service) return NO;
    id req=CFBridgingRelease(IORegistryEntryCreateCFProperty(
        service,CFSTR("GTRcsTriangleRequested"),kCFAllocatorDefault,0));
    id cap=CFBridgingRelease(IORegistryEntryCreateCFProperty(
        service,CFSTR(IGGT_TRIANGLE_DRAW_CAPABILITY),kCFAllocatorDefault,0));
    IOObjectRelease(service);
    return req==(__bridge id)kCFBooleanTrue && cap==(__bridge id)kCFBooleanTrue;
}

static double edge(double ax,double ay,double bx,double by,double px,double py) {
    return (px-ax)*(by-ay)-(py-ay)*(bx-ax);
}

static int channel(double value) {
    if (value<=0.0) return 0;
    if (value>=1.0) return 255;
    return (int)(value*255.0+0.5);
}

int main(int argc,char **argv) {
    if (argc!=2) {
        fputs("Usage: rcs-triangle /absolute/path/to/IntelGtMetalDevice.bundle\n",stderr);
        return 64;
    }
    @autoreleasepool {
        if (!backendSupportsRcsTriangleDraw()) {
            fputs("An isolated Stage 3 RCS triangle backend with GTRcsTriangleDrawSupported is required\n",stderr);
            return 2;
        }
        id<MTLDevice> device=triangleDevice([NSString stringWithUTF8String:argv[1]]);
        traceStep(6,"create Metal command queue");
        id<MTLCommandQueue> queue=[device newCommandQueue];
        if (!device || !queue) {
            fputs("A Stage 3 RCS triangle runtime window and administrator access are required\n",stderr);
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
        // Same non-edge-hitting geometry proven on silicon, with smooth RGB vertex colors:
        // (-1,-1)=Red, (1,-1)=Green, (-1,0.5)=Blue -> pixel space (0,17), (21,17), (0,4.25).
        IGGTTriangleVertex vertices[3]={
            {{-1.0f,-1.0f},{1.0f,0.0f,0.0f,1.0f}},
            {{ 1.0f,-1.0f},{0.0f,1.0f,0.0f,1.0f}},
            {{-1.0f, 0.5f},{0.0f,0.0f,1.0f,1.0f}}};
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
            fprintf(stderr,"RCS Metal triangle setup failed: %s\n",error.localizedDescription.UTF8String ?: "unknown error");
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
        traceStep(20,"commit Metal command buffer to RCS 3D GPU");
        [command commit];
        traceStep(21,"wait for GPU command completion");
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusCompleted) {
            fprintf(stderr,"RCS Metal triangle command failed: %s\n",command.error.localizedDescription.UTF8String ?: "unknown error");
            return 1;
        }

        unsigned char pixels[height][width*4];
        memset(pixels,0xdd,sizeof(pixels));
        traceStep(22,"read GPU-rendered BGRA8 render-target texture");
        [texture getBytes:pixels bytesPerRow:width*4
            fromRegion:MTLRegionMake2D(0,0,width,height) mipmapLevel:0];

        const double x[3]={0.0,(double)width,0.0};
        const double y[3]={(double)height,(double)height,4.25};
        const double area=edge(x[0],y[0],x[1],y[1],x[2],y[2]);
        NSUInteger covered=0, clearCount=0;
        int maxDelta=0;
        for (NSUInteger row=0;row<height;++row) {
            for (NSUInteger column=0;column<width;++column) {
                const double px=(double)column+0.5, py=(double)row+0.5;
                const double w0=edge(x[1],y[1],x[2],y[2],px,py)/area;
                const double w1=edge(x[2],y[2],x[0],y[0],px,py)/area;
                const double w2=edge(x[0],y[0],x[1],y[1],px,py)/area;
                const unsigned char *pixel=pixels[row]+column*4;
                if (w0>=0.0 && w1>=0.0 && w2>=0.0) {
                    ++covered;
                    const int expB=channel(w2), expG=channel(w1), expR=channel(w0), expA=255;
                    const int dB=abs((int)pixel[0]-expB);
                    const int dG=abs((int)pixel[1]-expG);
                    const int dR=abs((int)pixel[2]-expR);
                    const int dA=abs((int)pixel[3]-expA);
                    if (dB>maxDelta) maxDelta=dB;
                    if (dG>maxDelta) maxDelta=dG;
                    if (dR>maxDelta) maxDelta=dR;
                    if (dA>maxDelta) maxDelta=dA;
                    if (dB>1 || dG>1 || dR>1 || dA>0) {
                        fprintf(stderr,"RCS GPU RGB mismatch at row %lu col %lu: actual BGRA=(%u,%u,%u,%u) expected=(%d,%d,%d,%d)\n",
                                (unsigned long)row,(unsigned long)column,
                                pixel[0],pixel[1],pixel[2],pixel[3],expB,expG,expR,expA);
                        return 1;
                    }
                } else {
                    ++clearCount;
                    const unsigned char clearExpected[4]={0,0,0,255};
                    if (memcmp(pixel,clearExpected,4)!=0) {
                        fprintf(stderr,"RCS GPU clear mismatch at row %lu col %lu: actual BGRA=(%u,%u,%u,%u)\n",
                                (unsigned long)row,(unsigned long)column,
                                pixel[0],pixel[1],pixel[2],pixel[3]);
                        return 1;
                    }
                }
            }
        }
        if (covered!=134 || clearCount!=223) {
            fprintf(stderr,"Unexpected coverage: covered=%lu clear=%lu\n",(unsigned long)covered,(unsigned long)clearCount);
            return 1;
        }
        const unsigned char *v0px=pixels[16]+0*4; // near (-1,-1) = Red
        const unsigned char *v1px=pixels[16]+19*4; // near (1,-1) = Green
        const unsigned char *v2px=pixels[5]+0*4;  // near (-1,0.5) = Blue
        traceStep(23,"finish GPU-rasterized BGRA8 RGB verification");
        printf("PASS: Metal RCS 3D GPU triangle, %lu pixels (%lu covered, %lu clear), max channel delta=%d LSB, corners R=(%u,%u,%u) G=(%u,%u,%u) B=(%u,%u,%u)\n",
               (unsigned long)(width*height),(unsigned long)covered,(unsigned long)clearCount,maxDelta,
               v0px[2],v0px[1],v0px[0], v1px[2],v1px[1],v1px[0], v2px[2],v2px[1],v2px[0]);
    }
    return 0;
}
