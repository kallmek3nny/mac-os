// SPDX-License-Identifier: MIT
// clang++ -std=c++17 -fobjc-arc -O2 verify-web-surfaces.mm -framework Foundation -framework IOSurface -framework Metal -o verify-web-surfaces
// A scrolling texture with changing clipped regions and padded rows. Sample
// before a second partial update, then compare both versions after commit.
#import <Foundation/Foundation.h>
#import <IOSurface/IOSurface.h>
#import <Metal/Metal.h>
#include <cstdio>
#include <cstdlib>
#include <vector>

static bool exercise(id<MTLCommandQueue> q,id<MTLRenderPipelineState> pipe,bool external,unsigned frames) {
    constexpr unsigned w=515,h=263,pitch=2304;
    MTLTextureDescriptor *d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                        width:w height:h mipmapped:NO];
    d.storageMode=MTLStorageModeShared;
    d.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
    id<MTLTexture> source=[q.device newTextureWithDescriptor:d];
    id<MTLTexture> output=[q.device newTextureWithDescriptor:d];
    id<MTLTexture> page=nil;
    if (external) {
        NSDictionary *props=@{(id)kIOSurfaceWidth:@(w),(id)kIOSurfaceHeight:@(h),
                              (id)kIOSurfaceBytesPerElement:@4,(id)kIOSurfaceBytesPerRow:@(pitch),
                              (id)kIOSurfacePixelFormat:@(0x42475241u)};
        IOSurfaceRef surface=IOSurfaceCreate((__bridge CFDictionaryRef)props);
        if (!surface) return false;
        page=[q.device newTextureWithDescriptor:d iosurface:surface plane:0];
        CFRelease(surface);
    } else page=[q.device newTextureWithDescriptor:d];
    if (!source || !output || !page) return false;
    const MTLRegion whole=MTLRegionMake2D(0,0,w,h);
    std::vector<uint32_t> src(w*h),expected(w*h,0xff663311u),actual(w*h);
    for (unsigned y=0;y<h;++y) for (unsigned x=0;x<w;++x)
        src[y*w+x]=0xff000000u|((x&255u)<<16)|((y&255u)<<8)|((x%11u<2u && y%19u<14u) ? 255u : 0u);
    [source replaceRegion:whole mipmapLevel:0 withBytes:src.data() bytesPerRow:w*4];
    [page replaceRegion:whole mipmapLevel:0 withBytes:expected.data() bytesPerRow:w*4];
    const char *name=external ? "IOSurface" : "shared";
    for (unsigned f=0;f<frames;++f) @autoreleasepool {
        const bool full=(f%3u)==0u;
        const unsigned top=full ? 0u : (f*13u)%h, left=full ? 0u : (f*29u)%w;
        const unsigned right=!full && left+167u<w ? left+167u : w, bottom=!full && top+97u<h ? top+97u : h;
        const unsigned shift=(f*7u+19u)%h;
        for (unsigned y=top;y<bottom;++y) for (unsigned x=left;x<right;++x)
            expected[y*w+x]=src[((y+shift)%h)*w+x];
        const auto intermediate=expected;
        const unsigned stampX=(f*11u)%(w-63u),stampY=(f*3u)%(h-47u);
        const unsigned stampShift=(shift+79u)%h;
        for (unsigned y=stampY;y<stampY+47;++y) for (unsigned x=stampX;x<stampX+63;++x)
            expected[y*w+x]=src[((y+stampShift)%h)*w+x];
        id<MTLCommandBuffer> cb=[q commandBuffer];
        for (unsigned pass=0;pass<3;++pass) {
            MTLRenderPassDescriptor *rp=[MTLRenderPassDescriptor renderPassDescriptor];
            rp.colorAttachments[0].texture=pass==1 ? output : page;
            rp.colorAttachments[0].loadAction=(pass==1 || (!pass && full && f%2u)) ? MTLLoadActionClear : MTLLoadActionLoad;
            rp.colorAttachments[0].storeAction=MTLStoreActionStore;
            id<MTLRenderCommandEncoder> enc=[cb renderCommandEncoderWithDescriptor:rp];
            [enc setRenderPipelineState:pipe];
            [enc setFragmentTexture:pass==1 ? page : source atIndex:0];
            const unsigned off=pass==1 ? 0u : (pass==2 ? stampShift : shift);
            [enc setFragmentBytes:&off length:sizeof(off) atIndex:0];
            if (!pass) [enc setScissorRect:MTLScissorRect{left,top,right-left,bottom-top}];
            if (pass==2) [enc setScissorRect:MTLScissorRect{stampX,stampY,63,47}];
            [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
            [enc endEncoding];
        }
        [cb commit]; [cb waitUntilCompleted];
        if (cb.status!=MTLCommandBufferStatusCompleted) {
            NSLog(@"%s frame %u: %@",name,f,cb.error); return false;
        }
        for (id<MTLTexture> t in @[page,output]) {
            [t getBytes:actual.data() bytesPerRow:w*4 fromRegion:whole mipmapLevel:0];
            unsigned wrong=0,first=w*h;
            const auto &reference=t==page ? expected : intermediate;
            for (unsigned i=0;i<w*h;++i) if (actual[i]!=reference[i]) { if (!wrong) first=i; ++wrong; }
            if (wrong) {
                std::fprintf(stderr,"%s frame %u %s: %u wrong; first at (%u,%u) got %#x expected %#x\n",
                    name,f,t==page?"LOAD":"sample",wrong,first%w,first/w,actual[first],reference[first]);
                return false;
            }
        }
    }
    std::printf("%s: %u frames, %llu exact pixel checks\n",name,frames,2ull*w*h*frames);
    return true;
}

int main(int argc,char **argv) {
    @autoreleasepool {
        unsigned frames=argc==2 ? unsigned(std::strtoul(argv[1],nullptr,10)) : 128u;
        if (!frames || frames>50000u) return 2;
        id<MTLDevice> device=MTLCreateSystemDefaultDevice();
        id<MTLCommandQueue> q=[device newCommandQueue];
        NSError *err=nil;
        NSString *src=@"#include <metal_stdlib>\nusing namespace metal;\n"
          "vertex float4 v(uint i [[vertex_id]]){float2 p[3]={{-1,-1},{3,-1},{-1,3}};return float4(p[i],0,1);}\n"
          "fragment float4 f(float4 p [[position]],constant uint& dy [[buffer(0)]], texture2d<float> image [[texture(0)]]){"
          "constexpr sampler s(coord::pixel,filter::nearest,address::clamp_to_zero);"
          "float y=p.y+float(dy); if(y>=263.0f)y-=263.0f;return image.sample(s,float2(p.x,y));}";
        id<MTLLibrary> lib=[device newLibraryWithSource:src options:nil error:&err];
        if (!lib || !q) {NSLog(@"Library: %@",err);return 2;}
        MTLRenderPipelineDescriptor *pd=[MTLRenderPipelineDescriptor new];
        pd.vertexFunction=[lib newFunctionWithName:@"v"]; pd.fragmentFunction=[lib newFunctionWithName:@"f"];
        pd.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        id<MTLRenderPipelineState> pipeline=[device newRenderPipelineStateWithDescriptor:pd error:&err];
        if (!pipeline) {NSLog(@"Pipeline: %@",err);return 2;}
        const bool local=exercise(q,pipeline,false,frames);
        const bool surface=exercise(q,pipeline,true,frames);
        return local && surface ? 0 : 1;
    }
}
