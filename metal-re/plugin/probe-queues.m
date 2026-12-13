// SPDX-License-Identifier: MIT
// Each scissored draw samples a different solid texture. Check every stripe
// after the whole pass completes, including draws before the old cache limit.
#import <Foundation/Foundation.h>
#import "IntelGtMetalClear.h"
#include <dlfcn.h>

enum { Stripes=12, StripeWidth=8, W=Stripes*StripeWidth, H=32, Frames=8 };

static id<MTLDevice> openDevice(const char *image) {
    if (!image) return MTLCreateSystemDefaultDevice();
    void *handle=dlopen(image,RTLD_NOW|RTLD_LOCAL);
    if (!handle) { fprintf(stderr,"%s\n",dlerror()); return nil; }
    id<MTLDevice> (*make)(void)=dlsym(handle,"IGGTCreateOffscreenClearDevice");
    return make ? make() : nil;
}

static id<MTLTexture> texture(id<MTLDevice> device, NSUInteger w, NSUInteger h, MTLTextureUsage usage) {
    MTLTextureDescriptor *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
        width:w height:h mipmapped:NO];
    desc.storageMode=MTLStorageModeShared;
    desc.usage=usage;
    return [device newTextureWithDescriptor:desc];
}

static uint32_t color(unsigned worker, unsigned i, unsigned frame) {
    return 0xff000000u | ((worker+1u)<<20) | ((i+1u)<<8) | (frame+1u);
}

static void fill(id<MTLTexture> t, uint32_t pixel) {
    uint32_t values[4]={pixel,pixel,pixel,pixel};
    [t replaceRegion:MTLRegionMake2D(0,0,2,2) mipmapLevel:0 withBytes:values bytesPerRow:8];
}

static int render(id<MTLCommandQueue> queue, id<MTLRenderPipelineState> pipeline, id<MTLSamplerState> sampler,
                  unsigned worker, unsigned frames) {
    id<MTLTexture> output=texture(queue.device,W,H,MTLTextureUsageRenderTarget);
    id<MTLTexture> inputs[Stripes];
    uint32_t expected[Stripes];
    if (!output) return 3;
    for (unsigned i=0;i<Stripes;++i) {
        inputs[i]=texture(queue.device,2,2,MTLTextureUsageShaderRead);
        if (!inputs[i]) return 3;
        expected[i]=color(worker,i,0);
        fill(inputs[i],expected[i]);
    }
    const IGGTRenderVertex3D vertices[]={
        {{-1,-1,0,1},{0,1,0,1}}, {{1,-1,0,1},{1,1,0,1}},
        {{-1, 1,0,1},{0,0,0,1}}, {{1, 1,0,1},{1,0,0,1}}
    };
    const IGGTRenderUniforms3D mvp={{1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}};
    for (unsigned frame=0;frame<frames;++frame) @autoreleasepool {
        // Alternate identical passes and in-place texture updates. Reorder the
        // draws so offsets cannot be cached by draw index alone.
        if (frame && !(frame&1)) {
            unsigned k=(frame+worker)%Stripes;
            expected[k]=color(worker,k,frame);
            fill(inputs[k],expected[k]);
        }
        MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
        pass.colorAttachments[0].texture=output;
        pass.colorAttachments[0].loadAction=MTLLoadActionClear;
        pass.colorAttachments[0].storeAction=MTLStoreActionStore;
        id<MTLCommandBuffer> cmd=[queue commandBuffer];
        id<MTLRenderCommandEncoder> enc=[cmd renderCommandEncoderWithDescriptor:pass];
        if (!enc) return 4;
        [enc setRenderPipelineState:pipeline];
        [enc setVertexBytes:vertices length:sizeof(vertices) atIndex:0];
        [enc setVertexBytes:&mvp length:sizeof(mvp) atIndex:1];
        [enc setFragmentSamplerState:sampler atIndex:0];
        for (unsigned j=0;j<Stripes;++j) {
            unsigned i=(j+frame/2)%Stripes;
            [enc setFragmentTexture:inputs[i] atIndex:0];
            [enc setScissorRect:(MTLScissorRect){i*StripeWidth,0,StripeWidth,H}];
            [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        }
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusCompleted) {
            fprintf(stderr,"queue %u frame %u failed %s\n",worker,frame,cmd.error.localizedDescription.UTF8String ?: "unknown");
            return 5;
        }
        uint32_t pixels[H][W]={};
        [output getBytes:pixels bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
        unsigned bad=0;
        for (unsigned y=0;y<H;++y) for (unsigned x=0;x<W;++x) {
            if (pixels[y][x]!=expected[x/StripeWidth]) {
                if (!bad) fprintf(stderr,"queue %u frame %u (%u,%u) got %#x expected %#x\n",
                                  worker,frame,x,y,pixels[y][x],expected[x/StripeWidth]);
                ++bad;
            }
        }
        if (bad) { fprintf(stderr,"%u of %u pixels wrong\n",bad,W*H); return 6; }
    }
    printf("queue %u %u frames %u stripes %u exact pixels\n",worker,frames,Stripes,frames*W*H);
    return 0;
}

// The second draw reuses the first allocation. The third fills the arena
// exactly. One additional 1x1 input costs a full 64-byte row.
static int textureBudget(id<MTLCommandQueue> queue, id<MTLRenderPipelineState> pipeline,
                         id<MTLSamplerState> sampler) {
    enum { Side=1024, Rows=IGGT_FULL_TEX_BYTES/(Side*4), FirstRows=512 };
    _Static_assert(Rows*Side*4==IGGT_FULL_TEX_BYTES && Rows>FirstRows && Rows-FirstRows<=Side,
                   "Update exact-fit texture dimensions for the arena");
    id<MTLTexture> output=texture(queue.device,W,H,MTLTextureUsageRenderTarget);
    id<MTLTexture> first=texture(queue.device,Side,FirstRows,MTLTextureUsageShaderRead);
    id<MTLTexture> last=texture(queue.device,Side,Rows-FirstRows,MTLTextureUsageShaderRead);
    id<MTLTexture> extra=texture(queue.device,1,1,MTLTextureUsageShaderRead);
    if (!output || !first || !last || !extra) return 7;
    const IGGTRenderVertex3D quad[]={
        {{-1,-1,0,1},{0.5f,0.5f,0,1}}, {{1,-1,0,1},{0.5f,0.5f,0,1}},
        {{-1, 1,0,1},{0.5f,0.5f,0,1}}, {{1, 1,0,1},{0.5f,0.5f,0,1}}
    };
    const IGGTRenderUniforms3D mvp={{1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}};
    const uint32_t left=0xffde3521, right=0xff1087ab, changed=0xfface183;
    for (unsigned step=0;step<3;++step) @autoreleasepool {
        // Cover both central texels regardless of nearest-sample tie breaking.
        if (!step || step==2) {
            uint32_t block[4]={};
            for (id<MTLTexture> input in @[first,last]) {
                if (step && input==first) continue;
                for (int k=0;k<4;++k) block[k]=input==first ? left : (step ? changed : right);
                [input replaceRegion:MTLRegionMake2D(input.width/2-1,input.height/2-1,2,2)
                         mipmapLevel:0 withBytes:block bytesPerRow:8];
            }
        }
        MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
        pass.colorAttachments[0].texture=output;
        pass.colorAttachments[0].loadAction=MTLLoadActionClear;
        pass.colorAttachments[0].storeAction=MTLStoreActionStore;
        id<MTLCommandBuffer> cmd=[queue commandBuffer];
        id<MTLRenderCommandEncoder> enc=[cmd renderCommandEncoderWithDescriptor:pass];
        if (!enc) return 8;
        [enc setRenderPipelineState:pipeline];
        [enc setVertexBytes:quad length:sizeof(quad) atIndex:0];
        [enc setVertexBytes:&mvp length:sizeof(mvp) atIndex:1];
        [enc setFragmentSamplerState:sampler atIndex:0];
        id<MTLTexture> inputs[]={first,first,last,extra};
        for (unsigned i=0;i<(step==1 ? 4u : 3u);++i) {
            [enc setFragmentTexture:inputs[i] atIndex:0];
            [enc setScissorRect:(MTLScissorRect){(i%3)*(W/3),0,W/3,H}];
            [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        }
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        const BOOL refused=cmd.status==MTLCommandBufferStatusError &&
            [cmd.error.domain isEqualToString:@"local.nv3050.IntelGtMetal"] &&
            (kern_return_t)cmd.error.code==kIOReturnNoSpace;
        if (step==1 ? !refused : (cmd.status!=MTLCommandBufferStatusCompleted || cmd.error)) {
            fprintf(stderr,"Texture budget step %u status %lu error %s\n",step,(unsigned long)cmd.status,
                    cmd.error.localizedDescription.UTF8String ?: "none");
            return 9;
        }
        uint32_t pixels[H][W]={};
        [output getBytes:pixels bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
        for (unsigned y=0;y<H;++y) for (unsigned x=0;x<W;++x) {
            uint32_t want=x<2*W/3 ? left : (step==2 ? changed : right);
            if (pixels[y][x]!=want) {
                fprintf(stderr,"Texture budget step %u (%u,%u) got %#x expected %#x\n",step,x,y,pixels[y][x],want);
                return 10;
            }
        }
        printf("%s %u exact pixels\n",step==0 ? "exact fit" : step==1 ? "overflow rejected, preserved" : "recovery",W*H);
    }
    return 0;
}

int main(int argc, const char **argv) {
    @autoreleasepool {
        if (argc>2) return 64;
        id<MTLDevice> device=openDevice(argc==2 ? argv[1] : NULL);
        if (!device) return 1;
        NSError *error=nil;
        id<MTLLibrary> lib=[device newLibraryWithSource:IGGT_METAL_RENDER_3D_SOURCE options:nil error:&error];
        MTLRenderPipelineDescriptor *pd=[MTLRenderPipelineDescriptor new];
        pd.vertexFunction=[lib newFunctionWithName:@"iggt_render3d_vertex_main"];
        pd.fragmentFunction=[lib newFunctionWithName:@"iggt_render3d_texture_fragment_main"];
        pd.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        id<MTLRenderPipelineState> pipeline=[device newRenderPipelineStateWithDescriptor:pd error:&error];
        id<MTLSamplerState> sampler=[device newSamplerStateWithDescriptor:[MTLSamplerDescriptor new]];
        id<MTLCommandQueue> a=[device newCommandQueue], b=[device newCommandQueue];
        if (!pipeline || !sampler || !a || !b || a==b) {
            fprintf(stderr,"Setup failed %s\n",error.localizedDescription.UTF8String ?: "queue or sampler");
            return 2;
        }
        int result=render(a,pipeline,sampler,0,1);
        if (result) return result;
        __block int left=0, right=0;
        dispatch_apply(2,dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0),^(size_t i){
            @autoreleasepool {
                if (i) right=render(b,pipeline,sampler,2,Frames);
                else left=render(a,pipeline,sampler,1,Frames);
            }
        });
        if (left || right) return left ?: right;
        return textureBudget(a,pipeline,sampler);
    }
}
