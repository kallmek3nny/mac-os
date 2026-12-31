// SPDX-License-Identifier: MIT
// Build standalone: clang++ -fobjc-arc -std=c++17 verify-atlas.mm -framework Metal -framework Foundation -o verify-atlas
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <cstdio>
#include <cstring>
#include <vector>

static bool atlas(id<MTLCommandQueue> queue, id<MTLRenderPipelineState> pipeline,
                  unsigned width, unsigned height) {
    id<MTLDevice> dev=queue.device;
    MTLTextureDescriptor *d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR8Unorm
                                      width:width height:height mipmapped:NO];
    d.usage=MTLTextureUsageShaderRead;
    d.storageMode=MTLStorageModeShared;
    id<MTLTexture> glyphs=[dev newTextureWithDescriptor:d];
    if (!glyphs) return false;
    std::vector<uint8_t> image(width*height,0);
    // 32 different 1px-wide stems in the last 64x32 atlas cell.
    for (unsigned y=0;y<32;++y) for (unsigned x=0;x<64;x+=2)
        image[(height-32+y)*width+width-64+x]=255-x-y;
    [glyphs replaceRegion:MTLRegionMake2D(0,0,width,height) mipmapLevel:0 withBytes:image.data() bytesPerRow:width];
    MTLTextureDescriptor *rt=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                          width:64 height:32 mipmapped:NO];
    rt.storageMode=MTLStorageModeShared;
    rt.usage=MTLTextureUsageRenderTarget;
    id<MTLTexture> out=[dev newTextureWithDescriptor:rt];
    MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
    pass.colorAttachments[0].texture=out;
    pass.colorAttachments[0].loadAction=MTLLoadActionClear;
    pass.colorAttachments[0].storeAction=MTLStoreActionStore;
    id<MTLCommandBuffer> cb=[queue commandBuffer];
    id<MTLRenderCommandEncoder> enc=[cb renderCommandEncoderWithDescriptor:pass];
    [enc setRenderPipelineState:pipeline];
    [enc setFragmentTexture:glyphs atIndex:0];
    const unsigned origin[]={width-64,height-32};
    [enc setFragmentBytes:origin length:sizeof(origin) atIndex:0];
    [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
    [enc endEncoding];
    [cb commit]; [cb waitUntilCompleted];
    std::vector<uint32_t> px(64*32);
    [out getBytes:px.data() bytesPerRow:256 fromRegion:MTLRegionMake2D(0,0,64,32) mipmapLevel:0];
    unsigned correct=0;
    for (unsigned y=0;y<32;++y) for (unsigned x=0;x<64;++x) {
        const uint32_t a=image[(height-32+y)*width+width-64+x];
        if (px[y*64+x]==(0xff000000u | (a*0x10101u))) ++correct;
    }
    std::printf("R8 atlas %ux%u: %u/2048 exact (first=%#x, status=%lu)\n",width,height,correct,px[0],(unsigned long)cb.status);
    return cb.status==MTLCommandBufferStatusCompleted && correct==2048u;
}

// A 2D view can have a nonzero base slice even though the shader uses
// texture2d, not texture2d_array. Read each layer independently of the
// renderer so writing and sampling the same wrong slice cannot cancel out.
static bool arrayViews(id<MTLCommandQueue> queue,unsigned width,unsigned height,bool transfers) {
    constexpr unsigned slices=3;
    const unsigned pitch=width*4u, bytes=pitch*height, pixels=width*height;
    const auto all=MTLRegionMake2D(0,0,width,height);
    auto *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                      width:width height:height mipmapped:NO];
    desc.storageMode=MTLStorageModeShared;
    desc.usage=MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget|MTLTextureUsagePixelFormatView;
    id<MTLTexture> flat=[queue.device newTextureWithDescriptor:desc];
    desc.textureType=MTLTextureType2DArray;
    desc.arrayLength=slices;
    id<MTLTexture> pages=[queue.device newTextureWithDescriptor:desc];
    if (!flat || !pages) return false;
    std::vector<uint32_t> reference(pixels*slices),actual(pixels),stamp(pixels);
    for (unsigned i=0;i<pixels;++i) stamp[i]=0xffea0000u|((i*37u)&0xffffu);
    for (unsigned s=0;s<slices;++s) {
        for (unsigned i=0;i<pixels;++i)
            reference[s*pixels+i]=0xff000000u|((s+1u)<<20)|((i*31u)&0xffffu);
        [pages replaceRegion:all mipmapLevel:0 slice:s withBytes:reference.data()+s*pixels
                 bytesPerRow:pitch bytesPerImage:bytes];
    }
    auto verify=[&](id<MTLTexture> t,unsigned s,const uint32_t *expected,const char *op) {
        std::memset(actual.data(),0xa5,bytes);
        [t getBytes:actual.data() bytesPerRow:pitch bytesPerImage:bytes fromRegion:all mipmapLevel:0 slice:s];
        for (unsigned i=0;i<pixels;++i) if (actual[i]!=expected[i]) {
            std::fprintf(stderr,"%s %ux%u layer %u pixel %u: got %#x expected %#x\n",
                         op,width,height,s,i,actual[i],expected[i]);
            return false;
        }
        return true;
    };
    for (unsigned s=0;s<slices;++s)
        if (!verify(pages,s,reference.data()+s*pixels,"source")) return false;
    if (transfers) {
        // Read through the parent after each operation. A copy using the
        // wrong layer at both ends can otherwise look like a correct copy.
        auto check=[&](const char *op) {
            bool ok=true;
            for (unsigned s=0;s<slices;++s)
                ok=verify(pages,s,reference.data()+s*pixels,op) && ok;
            return ok;
        };
        auto cb=[queue commandBuffer];
        auto *rp=[MTLRenderPassDescriptor renderPassDescriptor];
        rp.colorAttachments[0].texture=pages;
        rp.colorAttachments[0].slice=2;
        rp.colorAttachments[0].loadAction=MTLLoadActionClear;
        rp.colorAttachments[0].clearColor=MTLClearColorMake(1,0,1,1);
        rp.colorAttachments[0].storeAction=MTLStoreActionStore;
        auto enc=[cb renderCommandEncoderWithDescriptor:rp];
        [enc endEncoding]; [cb commit]; [cb waitUntilCompleted];
        if (cb.status!=MTLCommandBufferStatusCompleted) { NSLog(@"Array clear: %@",cb.error); return false; }
        for (unsigned i=0;i<pixels;++i) reference[2u*pixels+i]=0xffff00ffu;
        bool ok=check("clear");
        [flat replaceRegion:all mipmapLevel:0 withBytes:stamp.data() bytesPerRow:pitch];
        auto copy=[&](id<MTLTexture> src,unsigned from,id<MTLTexture> dst,unsigned to) {
            auto cmd=[queue commandBuffer]; auto blit=[cmd blitCommandEncoder];
            [blit copyFromTexture:src sourceSlice:from sourceLevel:0 sourceOrigin:all.origin sourceSize:all.size
                        toTexture:dst destinationSlice:to destinationLevel:0 destinationOrigin:all.origin];
            [blit endEncoding]; [cmd commit]; [cmd waitUntilCompleted];
            if (cmd.status!=MTLCommandBufferStatusCompleted) { NSLog(@"Array blit: %@",cmd.error); return false; }
            return true;
        };
        if (!copy(pages,1,flat,0)) return false;
        ok=verify(flat,0,reference.data()+pixels,"copy source") && ok;
        if (!copy(flat,0,pages,2)) return false;
        std::memcpy(reference.data()+2u*pixels,reference.data()+pixels,bytes);
        ok=check("copy destination") && ok;
        std::printf("Array transfers %ux%u: %s, 3 clear and 4 copy checks\n",width,height,ok ? "PASS" : "FAIL");
        return ok;
    }
    NSString *source=@"#include <metal_stdlib>\nusing namespace metal;\n"
        "vertex float4 vert(uint i [[vertex_id]]) {float2 p[3]={{-1,-1},{3,-1},{-1,3}};return float4(p[i],0,1);}\n"
        "fragment float4 frag(float4 p [[position]],texture2d<float, access::read> t [[texture(0)]]) {return t.read(uint2(p.xy));}";
    NSError *error=nil;
    auto lib=[queue.device newLibraryWithSource:source options:nil error:&error];
    if (!lib) { NSLog(@"Array shader: %@",error); return false; }
    auto *pd=[MTLRenderPipelineDescriptor new];
    pd.vertexFunction=[lib newFunctionWithName:@"vert"];
    pd.fragmentFunction=[lib newFunctionWithName:@"frag"];
    pd.colorAttachments[0].pixelFormat=flat.pixelFormat;
    auto pipe=[queue.device newRenderPipelineStateWithDescriptor:pd error:&error];
    if (!pipe) { NSLog(@"Array pipeline: %@",error); return false; }
    auto draw=[&](id<MTLTexture> src,id<MTLTexture> dst,unsigned layer) {
        auto cb=[queue commandBuffer];
        auto *rp=[MTLRenderPassDescriptor renderPassDescriptor];
        rp.colorAttachments[0].texture=dst;
        rp.colorAttachments[0].slice=layer;
        rp.colorAttachments[0].loadAction=MTLLoadActionLoad;
        rp.colorAttachments[0].storeAction=MTLStoreActionStore;
        auto enc=[cb renderCommandEncoderWithDescriptor:rp];
        [enc setRenderPipelineState:pipe]; [enc setFragmentTexture:src atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [enc endEncoding]; [cb commit]; [cb waitUntilCompleted];
        if (cb.status!=MTLCommandBufferStatusCompleted) { NSLog(@"Array draw: %@",cb.error); return false; }
        return true;
    };
    bool ok=true;
    for (unsigned s : {0u,2u,1u,0u}) {
        id<MTLTexture> view=[pages newTextureViewWithPixelFormat:pages.pixelFormat textureType:MTLTextureType2D
                                                          levels:NSMakeRange(0,1) slices:NSMakeRange(s,1)];
        if (!view || !draw(view,flat,0)) return false;
        ok=verify(flat,0,reference.data()+s*pixels,"sample") && ok;
    }
    [flat replaceRegion:all mipmapLevel:0 withBytes:stamp.data() bytesPerRow:pitch];
    if (!draw(flat,pages,2u)) return false;
    for (unsigned s=0;s<slices;++s)
        ok=verify(pages,s,s==2u ? stamp.data() : reference.data()+s*pixels,"render") && ok;
    std::printf("2D texture views %ux%u: %s, 4 samples and 3 attachment checks\n",width,height,ok ? "PASS" : "FAIL");
    return ok;
}

static bool blit(id<MTLCommandQueue> q) {
    MTLTextureDescriptor *d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                           width:128 height:64 mipmapped:YES];
    d.mipmapLevelCount=2;
    d.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
    d.storageMode=MTLStorageModeShared;
    id<MTLTexture> tex=[q.device newTextureWithDescriptor:d];
    id<MTLBuffer> dst=[q.device newBufferWithLength:8192 options:MTLResourceStorageModeShared];
    std::vector<uint32_t> reference(2048);
    for (unsigned i=0;i<2048;++i) reference[i]=0xff470000u+i;
    [tex replaceRegion:MTLRegionMake2D(0,0,64,32) mipmapLevel:1 withBytes:reference.data() bytesPerRow:256];
    id<MTLCommandBuffer> cb=[q commandBuffer];
    id<MTLBlitCommandEncoder> enc=[cb blitCommandEncoder];
    [enc copyFromTexture:tex sourceSlice:0 sourceLevel:1 sourceOrigin:MTLOriginMake(0,0,0)
              sourceSize:MTLSizeMake(64,32,1) toBuffer:dst destinationOffset:0 destinationBytesPerRow:256 destinationBytesPerImage:8192];
    [enc endEncoding]; [cb commit]; [cb waitUntilCompleted];
    const bool ok=cb.status==MTLCommandBufferStatusCompleted && !memcmp(reference.data(),dst.contents,8192);
    std::printf("Mip 1 blit: %s status=%lu\n",ok ? "PASS" : "FAIL",(unsigned long)cb.status);
    return ok;
}

// Exercise a video-sized, three-texture working set without a decoder or file.
// Binary values in each channel have exact half-precision representations.
static bool videoPlanes(id<MTLCommandQueue> q) {
    NSError *error=nil;
    NSString *src=@"#include <metal_stdlib>\nusing namespace metal;\n"
        "kernel void planes(texture2d<float,access::read> y [[texture(0)]],"
        "texture2d<float,access::read> uv [[texture(1)]],"
        "texture2d<float,access::write> dst [[texture(2)]], uint2 p [[thread_position_in_grid]])"
        "{ dst.write(float4(y.read(p).r,uv.read(p/2u).rg,1.0f),p); }";
    id<MTLLibrary> lib=[q.device newLibraryWithSource:src options:nil error:&error];
    if (!lib) { NSLog(@"Plane library: %@",error); return false; }
    auto pipe=[q.device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"planes"] error:&error];
    if (!pipe) { NSLog(@"Plane pipeline: %@",error); return false; }
    constexpr unsigned w=3840u,h=2160u;
    auto texture=[&](MTLPixelFormat format,unsigned width,unsigned height,MTLTextureUsage usage) {
        auto *d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:format width:width height:height mipmapped:NO];
        d.storageMode=MTLStorageModeShared; d.usage=usage;
        return [q.device newTextureWithDescriptor:d];
    };
    auto y=texture(MTLPixelFormatR16Unorm,w,h,MTLTextureUsageShaderRead);
    auto uv=texture(MTLPixelFormatRG16Unorm,w/2u,h/2u,MTLTextureUsageShaderRead);
    auto dst=texture(MTLPixelFormatRGBA16Float,w,h,MTLTextureUsageShaderWrite);
    if (!y || !uv || !dst) return false;
    std::vector<uint16_t> luma(w*h),chroma(w*h/2u),result(w*h*4u);
    for (unsigned i=0;i<w*h;++i) luma[i]=((i+i/w)&1u) ? 65535u : 0u;
    for (unsigned i=0;i<w*h/4u;++i) {
        chroma[2u*i]=(i&1u) ? 65535u : 0u;
        chroma[2u*i+1u]=((i/(w/2u))&1u) ? 65535u : 0u;
    }
    const auto region=MTLRegionMake2D(0,0,w,h);
    [y replaceRegion:region mipmapLevel:0 withBytes:luma.data() bytesPerRow:w*2u];
    [uv replaceRegion:MTLRegionMake2D(0,0,w/2u,h/2u) mipmapLevel:0 withBytes:chroma.data() bytesPerRow:w*2u];
    auto cb=[q commandBuffer]; auto enc=[cb computeCommandEncoder];
    [enc setComputePipelineState:pipe]; [enc setTexture:y atIndex:0];
    [enc setTexture:uv atIndex:1]; [enc setTexture:dst atIndex:2];
    [enc dispatchThreadgroups:MTLSizeMake(w/8,h/8,1) threadsPerThreadgroup:MTLSizeMake(8,8,1)];
    [enc endEncoding]; [cb commit]; [cb waitUntilCompleted];
    if (cb.status!=MTLCommandBufferStatusCompleted) { NSLog(@"Plane dispatch: %@",cb.error); return false; }
    [dst getBytes:result.data() bytesPerRow:w*8u fromRegion:region mipmapLevel:0];
    unsigned correct=0;
    for (unsigned i=0;i<w*h;++i) {
        const unsigned j=(i/w/2u)*w+((i%w)&~1u);
        correct+=result[4u*i]==(luma[i] ? 0x3c00u : 0u) && result[4u*i+1u]==(chroma[j] ? 0x3c00u : 0u) &&
                 result[4u*i+2u]==(chroma[j+1u] ? 0x3c00u : 0u) && result[4u*i+3u]==0x3c00u;
    }
    std::printf("4K R16 + RG16 to RGBA16F: %u/%u exact pixels\n",correct,w*h);
    return correct==w*h;
}

// Two 4K R16 surfaces together exceed the fixed compute pool. Distinct data
// across every row detects truncated work, binding swaps and stride errors.
static bool wideCompute(id<MTLCommandQueue> q) {
    NSError *error=nil;
    NSString *src=@"#include <metal_stdlib>\nusing namespace metal;\n"
        "kernel void copyPlane(texture2d<float,access::read> a [[texture(0)]],"
        "texture2d<float,access::write> b [[texture(1)]], uint2 p [[thread_position_in_grid]])"
        "{ b.write(a.read(p),p); }";
    id<MTLLibrary> library=[q.device newLibraryWithSource:src options:nil error:&error];
    if (!library) { NSLog(@"Compute library: %@",error); return false; }
    id<MTLComputePipelineState> state=[q.device newComputePipelineStateWithFunction:[library newFunctionWithName:@"copyPlane"] error:&error];
    if (!state) { NSLog(@"Compute pipeline: %@",error); return false; }
    const unsigned w=3840,h=2160;
    auto *d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR16Unorm width:w height:h mipmapped:NO];
    d.storageMode=MTLStorageModeShared;
    d.usage=MTLTextureUsageShaderRead;
    id<MTLTexture> a=[q.device newTextureWithDescriptor:d];
    d.usage=MTLTextureUsageShaderWrite;
    id<MTLTexture> b=[q.device newTextureWithDescriptor:d];
    if (!a || !b) return false;
    std::vector<uint16_t> input(w*h),result(w*h,0);
    for (unsigned i=0;i<w*h;++i) input[i]=uint16_t((31u*i+193u*(i/w)+1u)&0xffffu);
    [a replaceRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0 withBytes:input.data() bytesPerRow:w*2];
    id<MTLCommandBuffer> cb=[q commandBuffer];
    id<MTLComputeCommandEncoder> enc=[cb computeCommandEncoder];
    [enc setComputePipelineState:state]; [enc setTexture:a atIndex:0]; [enc setTexture:b atIndex:1];
    [enc dispatchThreadgroups:MTLSizeMake(w/8,h/8,1) threadsPerThreadgroup:MTLSizeMake(8,8,1)];
    [enc endEncoding]; [cb commit]; [cb waitUntilCompleted];
    [b getBytes:result.data() bytesPerRow:w*2 fromRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0];
    unsigned correct=0;
    for (unsigned i=0;i<w*h;++i) correct+=input[i]==result[i];
    std::printf("Dual 4K R16 compute: %u/%u exact, status=%lu\n",correct,w*h,(unsigned long)cb.status);
    return correct==w*h && cb.status==MTLCommandBufferStatusCompleted;
}

// Validate both sides of the old 256-layer cutoff. One lane per group
// writes a coordinate-dependent word; verify the untouched tail as well.
static bool deepCompute(id<MTLCommandQueue> q) {
    NSError *err=nil;
    NSString *src=@"#include <metal_stdlib>\nusing namespace metal;\n"
        "kernel void grid(device uint *dst [[buffer(0)]], uint3 g [[threadgroup_position_in_grid]],"
        " uint lane [[thread_index_in_threadgroup]]) { if (!lane) {"
        " dst[4*g.z+2*g.y+g.x]=0xac000000u | (g.x<<20) | (g.y<<16) | g.z; }}";
    id<MTLLibrary> lib=[q.device newLibraryWithSource:src options:nil error:&err];
    if (!lib) { NSLog(@"Grid library: %@",err); return false; }
    auto pipe=[q.device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"grid"] error:&err];
    if (!pipe) { NSLog(@"Grid pipeline: %@",err); return false; }
    constexpr unsigned words=4u*4096u+64u;
    id<MTLBuffer> buf=[q.device newBufferWithLength:words*4u options:MTLResourceStorageModeShared];
    if (!buf || !buf.contents) return false;
    auto *result=static_cast<uint32_t *>(buf.contents);
    for (unsigned z : {256u,257u,288u,312u,320u,4096u}) @autoreleasepool {
        std::memset(result,0x5a,words*4u);
        auto cb=[q commandBuffer]; auto enc=[cb computeCommandEncoder];
        [enc setComputePipelineState:pipe]; [enc setBuffer:buf offset:0 atIndex:0];
        [enc dispatchThreadgroups:MTLSizeMake(2,2,z) threadsPerThreadgroup:MTLSizeMake(64,1,1)];
        [enc endEncoding]; [cb commit]; [cb waitUntilCompleted];
        if (cb.status!=MTLCommandBufferStatusCompleted) { NSLog(@"Grid depth %u: %@",z,cb.error); return false; }
        for (unsigned i=0;i<words;++i) {
            const uint32_t want=i<4u*z ? 0xac000000u|((i&1u)<<20)|((i&2u)<<15)|(i>>2) : 0x5a5a5a5au;
            if (result[i]!=want) {
                std::fprintf(stderr,"Depth %u word %u: got %#x expected %#x\n",z,i,result[i],want); return false;
            }
        }
        std::printf("Grid 2x2x%u: %u exact groups and %u untouched tail words\n",z,z*4u,words-z*4u);
    }
    return true;
}

static bool generate(id<MTLCommandQueue> q) {
    MTLTextureDescriptor *d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                           width:128 height:64 mipmapped:YES];
    d.mipmapLevelCount=3;
    d.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
    d.storageMode=MTLStorageModeShared;
    id<MTLTexture> tex=[q.device newTextureWithDescriptor:d];
    if (!tex) return false;
    std::vector<uint32_t> base(8192), pixels(2048,0xff010101u);
    // Alternating samples and two ramps detect nearest-only filtering and either axis flipping.
    for (unsigned y=0;y<64;++y) for (unsigned x=0;x<128;++x)
        base[128*y+x]=0xff000000u | ((x*2)<<16) | ((y*4)<<8) | (((y^x)&1)*200u);
    [tex replaceRegion:MTLRegionMake2D(0,0,128,64) mipmapLevel:0 withBytes:base.data() bytesPerRow:512];
    for (unsigned l=1;l<=2;++l)
        [tex replaceRegion:MTLRegionMake2D(0,0,128>>l,64>>l) mipmapLevel:l withBytes:pixels.data() bytesPerRow:512>>l];
    id<MTLCommandBuffer> cb=[q commandBuffer];
    id<MTLBlitCommandEncoder> enc=[cb blitCommandEncoder];
    [enc generateMipmapsForTexture:tex];
    [enc endEncoding]; [cb commit]; [cb waitUntilCompleted];
    bool ok=cb.status==MTLCommandBufferStatusCompleted;
    for (unsigned l=1;l<=2;++l) {
        const unsigned n=8192u>>(2*l);
        std::memset(pixels.data(),0,n*4);
        [tex getBytes:pixels.data() bytesPerRow:512>>l fromRegion:MTLRegionMake2D(0,0,128>>l,64>>l) mipmapLevel:l];
        unsigned exact=0;
        for (unsigned i=0;i<n;++i) {
            const unsigned x=i%(128>>l), y=i/(128>>l), step=1u<<l;
            const unsigned expected=0xff000064u | ((x*step*2+step-1)<<16) | ((y*step*4+2*(step-1))<<8);
            exact+=pixels[i]==expected;
        }
        std::printf("Generated level %u: %u/%u exact, first=%#x status=%lu\n",l,exact,n,pixels[0],(unsigned long)cb.status);
        ok=ok && exact==n;
    }
    return ok;
}

int main(int argc, char **argv) {
    @autoreleasepool {
        id<MTLDevice> dev=MTLCreateSystemDefaultDevice();
        id<MTLCommandQueue> q=[dev newCommandQueue];
        if (argc==2 && (!std::strcmp(argv[1],"--array-views") || !std::strcmp(argv[1],"--array-transfers"))) {
            if (!q) return 2;
            const bool transfers=!std::strcmp(argv[1],"--array-transfers");
            const bool aligned=arrayViews(q,128,64,transfers);
            const bool padded=arrayViews(q,131,71,transfers);
            return aligned && padded ? 0 : 1;
        }
        if (argc==2 && !std::strcmp(argv[1],"--generate")) return generate(q) ? 0 : 1;
        if (argc==2 && !std::strcmp(argv[1],"--compute")) return wideCompute(q) ? 0 : 1;
        if (argc==2 && !std::strcmp(argv[1],"--deep-compute")) return deepCompute(q) ? 0 : 1;
        if (argc==2 && !std::strcmp(argv[1],"--planes")) return videoPlanes(q) ? 0 : 1;
        NSError *err=nil;
        NSString *src=@"#include <metal_stdlib>\nusing namespace metal;\n"
          "vertex float4 v(uint i [[vertex_id]]) {float2 p[3]={{-1,-1},{3,-1},{-1,3}};return float4(p[i],0,1);}\n"
          "fragment float4 f(float4 p [[position]],constant uint2& off [[buffer(0)]], texture2d<float> t [[texture(0)]]) {"
          "constexpr sampler s(coord::pixel,filter::nearest,address::clamp_to_zero);"
          "float a=t.sample(s,float2(off)+p.xy).r; return float4(a,a,a,1);}";
        id<MTLLibrary> lib=[dev newLibraryWithSource:src options:nil error:&err];
        if (!q || !lib) {NSLog(@"Metal library: %@",err); return 2;}
        MTLRenderPipelineDescriptor *pd=[MTLRenderPipelineDescriptor new];
        pd.vertexFunction=[lib newFunctionWithName:@"v"];
        pd.fragmentFunction=[lib newFunctionWithName:@"f"];
        pd.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        id<MTLRenderPipelineState> pipe=[dev newRenderPipelineStateWithDescriptor:pd error:&err];
        if (!pipe) {NSLog(@"Pipeline: %@",err); return 2;}
        bool ok=atlas(q,pipe,512,128);
        ok=atlas(q,pipe,4096,128) && ok;
        ok=atlas(q,pipe,4096,4096) && ok;
        ok=atlas(q,pipe,8192,4096) && ok;
        ok=blit(q) && ok;
        ok=generate(q) && ok;
        return ok ? 0 : 1;
    }
}
