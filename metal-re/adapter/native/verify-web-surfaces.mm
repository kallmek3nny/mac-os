// SPDX-License-Identifier: MIT
// clang++ -std=c++17 -fobjc-arc -O2 verify-web-surfaces.mm -framework Foundation -framework IOSurface -framework Metal -o verify-web-surfaces
// A scrolling texture with changing clipped regions and padded rows. Sample
// before a second partial update, then compare both versions after commit.
#import <Foundation/Foundation.h>
#import <IOSurface/IOSurface.h>
#import <Metal/Metal.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <algorithm>
#include <vector>
#include "IntelGtPlaneUpload.hpp"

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

// Run the same moving stripes over separate surfaces and over two planes
// of a single P010 surface. Keep a gap so the chroma offset is observable.
enum class Producer { Separate, Direct, Replace, PlaneRows, Blit };
enum class PlaneRead { None, Checked, System };
static bool paddedVideo(id<MTLCommandQueue> queue,Producer producer,PlaneRead read=PlaneRead::None) {
    const bool sharedPlanes=producer!=Producer::Separate;
    const bool upload=sharedPlanes && producer!=Producer::Direct;
    constexpr unsigned pitch=8000,w=1920,h=1080;
    IOSurfaceRef shared=nullptr;
    if (sharedPlanes) {
        constexpr unsigned firstSize=pitch*h*2u,secondSize=pitch*h;
        constexpr unsigned offset=((firstSize+4095u)&~4095u)+4096u;
        NSArray *layout=@[
            @{(id)kIOSurfacePlaneWidth:@(w*2u),(id)kIOSurfacePlaneHeight:@(h*2u),
              (id)kIOSurfacePlaneBytesPerRow:@(pitch),(id)kIOSurfacePlaneBytesPerElement:@2,
              (id)kIOSurfacePlaneOffset:@0,(id)kIOSurfacePlaneSize:@(firstSize)},
            @{(id)kIOSurfacePlaneWidth:@(w),(id)kIOSurfacePlaneHeight:@(h),
              (id)kIOSurfacePlaneBytesPerRow:@(pitch),(id)kIOSurfacePlaneBytesPerElement:@4,
              (id)kIOSurfacePlaneOffset:@(offset),(id)kIOSurfacePlaneSize:@(secondSize)}];
        NSDictionary *properties=@{(id)kIOSurfaceWidth:@(w*2u),(id)kIOSurfaceHeight:@(h*2u),
            (id)kIOSurfacePixelFormat:@(0x78343230u),(id)kIOSurfacePlaneInfo:layout,
            (id)kIOSurfaceAllocSize:@(offset+secondSize)};
        shared=IOSurfaceCreate((__bridge CFDictionaryRef)properties);
        if (!shared || IOSurfaceGetPlaneCount(shared)!=2u || IOSurfaceGetBytesPerRowOfPlane(shared,0)!=pitch ||
            IOSurfaceGetBytesPerRowOfPlane(shared,1)!=pitch) {
            if (shared) CFRelease(shared);
            std::fprintf(stderr,"P010 plane layout unavailable\n"); return false;
        }
    }
    auto plane=[&](unsigned width,unsigned height,unsigned bpp,MTLPixelFormat format,unsigned fourcc) {
        auto *d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:format width:width height:height mipmapped:NO];
        d.usage=MTLTextureUsageShaderRead; d.storageMode=MTLStorageModeShared;
        if (shared) return [queue.device newTextureWithDescriptor:d iosurface:shared plane:(bpp==2u ? 0u : 1u)];
        NSDictionary *props=@{(id)kIOSurfaceWidth:@(width),(id)kIOSurfaceHeight:@(height),
                              (id)kIOSurfaceBytesPerElement:@(bpp),(id)kIOSurfaceBytesPerRow:@(pitch),
                              (id)kIOSurfacePixelFormat:@(fourcc)};
        IOSurfaceRef surface=IOSurfaceCreate((__bridge CFDictionaryRef)props);
        id<MTLTexture> t=surface ? [queue.device newTextureWithDescriptor:d iosurface:surface plane:0] : nil;
        if (surface) CFRelease(surface);
        return t;
    };
    auto y=plane(w*2,h*2,2,MTLPixelFormatR16Unorm,0x4c303136u);
    auto uv=plane(w,h,4,MTLPixelFormatRG16Unorm,0x32433136u);
    if (shared) CFRelease(shared); // Metal textures retain their IOSurface.
    auto *d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:w height:h mipmapped:NO];
    d.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead; d.storageMode=MTLStorageModeShared;
    auto result=[queue.device newTextureWithDescriptor:d];
    if (!y || !uv || !result) { std::fprintf(stderr,"padded surface allocation failed\n"); return false; }
    NSString *src=@"#include <metal_stdlib>\nusing namespace metal;\n"
      "vertex float4 vert(uint i [[vertex_id]]){float2 p[3]={{-1,-1},{3,-1},{-1,3}};return float4(p[i],0,1);}\n"
      "fragment float4 frag(float4 p [[position]],texture2d<float> y [[texture(0)]],texture2d<float> uv [[texture(1)]]){"
      "uint2 i=uint2(p.xy); return float4(y.read(i*2u+1u).r,uv.read(i).rg,1.0f);}";
    NSError *error=nil;
    auto lib=[queue.device newLibraryWithSource:src options:nil error:&error];
    if (!lib) { NSLog(@"Padded video library: %@",error); return false; }
    auto *pd=[MTLRenderPipelineDescriptor new];
    pd.vertexFunction=[lib newFunctionWithName:@"vert"]; pd.fragmentFunction=[lib newFunctionWithName:@"frag"];
    pd.colorAttachments[0].pixelFormat=d.pixelFormat;
    auto pipe=[queue.device newRenderPipelineStateWithDescriptor:pd error:&error];
    if (!pipe) { NSLog(@"Padded video pipeline: %@",error); return false; }
    std::vector<uint16_t> luma(pitch*h,0x5555u),chroma(pitch*h/2u,0xaaaau);
    std::vector<uint32_t> expected(w*h),readback(w*h);
    std::vector<double> times;
    // Check the actual IOSurface after each upload, before any GPU
    // sampling. A read through the texture itself could repeat a bad offset.
    auto inspectPlanes=[&](unsigned frame,unsigned written) {
        IOSurfaceRef surface=y.iosurface;
        const uint32_t flags=written ? kIOSurfaceLockReadOnly : 0u;
        if (!surface || surface!=uv.iosurface || y.iosurfacePlane!=0 || uv.iosurfacePlane!=1 ||
            IOSurfaceLock(surface,flags,nullptr)!=kIOReturnSuccess) return false;
        auto *yp=static_cast<unsigned char *>(IOSurfaceGetBaseAddressOfPlane(surface,0));
        auto *cp=static_cast<unsigned char *>(IOSurfaceGetBaseAddressOfPlane(surface,1));
        const auto base=reinterpret_cast<uintptr_t>(IOSurfaceGetBaseAddress(surface));
        const auto yaddr=reinterpret_cast<uintptr_t>(yp),caddr=reinterpret_cast<uintptr_t>(cp);
        const auto size=IOSurfaceGetAllocSize(surface);
        bool ok=base && yp && cp && yaddr>=base && caddr>=yaddr && caddr-yaddr>=pitch*h*2u &&
                size>=pitch*h && caddr-base<=size-pitch*h;
        if (ok && !written) {
            if (!frame) std::printf("P010 plane spacing %zu bytes\n",size_t(caddr-yaddr));
            if (upload) {
                std::memset(yp,0x3c,pitch*h*2u);
                std::memset(cp,0x3c,pitch*h);
            } else {
                std::memcpy(yp,luma.data(),pitch*h*2u);
                std::memcpy(cp,chroma.data(),pitch*h);
            }
        } else if (ok) {
            for (unsigned p=0;p<2u;++p) {
                const auto *actual=p ? cp : yp;
                const auto *want=reinterpret_cast<const unsigned char *>(p ? chroma.data() : luma.data());
                const unsigned rows=p ? h : h*2u;
                // Compare active bytes only. Both formats have 7680 bytes per row.
                bool match=true;
                for (unsigned row=0;row<rows && match;++row) {
                    const unsigned off=row*pitch;
                    if (p<written && !std::memcmp(actual+off,want+off,w*4u)) continue;
                    for (unsigned j=0;j<w*4u;++j) {
                        const unsigned expectedByte=p<written ? want[off+j] : 0x3cu;
                        if (actual[off+j]==expectedByte) continue;
                        std::fprintf(stderr,"upload frame %u after %s: plane %u row %u byte %u got %#x expected %#x\n",
                            frame,written==1u ? "Y" : "UV",p,row,j,unsigned(actual[off+j]),expectedByte);
                        ok=match=false;
                        break;
                    }
                }
            }
        }
        return IOSurfaceUnlock(surface,flags,nullptr)==kIOReturnSuccess && ok;
    };
    auto transfer=[&](id<MTLTexture> t,const std::vector<uint16_t> &data) {
        const auto region=MTLRegionMake2D(0,0,t.width,t.height);
        if (producer==Producer::PlaneRows) {
            // Split in the middle of a row group and at an odd column. The
            // source and destination pitches exceed the active rectangle.
            const size_t midX=t.width/2u+1u,midY=t.height/2u+1u;
            const auto *src=reinterpret_cast<const unsigned char *>(data.data());
            for (size_t top : {size_t(0),midY}) for (size_t left : {size_t(0),midX}) {
                const size_t off=top*pitch+left*(t.iosurfacePlane ? 4u : 2u);
                if (!IntelGtPlaneUpload::upload(t,{left,top,left ? t.width-midX : midX,top ? t.height-midY : midY},
                                                src+off,data.size()*sizeof(uint16_t)-off,pitch)) return false;
            }
        } else if (producer==Producer::Blit) {
            constexpr unsigned row=w*4u;
            auto buffer=[queue.device newBufferWithLength:row*t.height options:MTLResourceStorageModeShared];
            if (!buffer || !buffer.contents) return false;
            for (size_t j=0;j<t.height;++j)
                std::memcpy(static_cast<unsigned char *>(buffer.contents)+row*j,data.data()+(pitch/2u)*j,row);
            auto cmd=[queue commandBuffer]; auto blit=[cmd blitCommandEncoder];
            [blit copyFromBuffer:buffer sourceOffset:0 sourceBytesPerRow:row sourceBytesPerImage:row*t.height
                      sourceSize:region.size toTexture:t destinationSlice:0 destinationLevel:0 destinationOrigin:region.origin];
            [blit endEncoding]; [cmd commit]; [cmd waitUntilCompleted];
            if (cmd.status!=MTLCommandBufferStatusCompleted) { NSLog(@"Plane blit: %@",cmd.error); return false; }
        } else {
            [t replaceRegion:region mipmapLevel:0 withBytes:data.data() bytesPerRow:pitch];
        }
        return true;
    };
    // Use the direct producer for both readers. Testing a read via a write
    // that made the same plane-selection mistake could conceal a bad offset.
    unsigned regions=0;
    auto checkRead=[&](id<MTLTexture> tex,const std::vector<uint16_t> &source,unsigned bpp,
                       IntelGtPlaneUpload::Rect rect) {
        constexpr size_t stride=7808u,guard=64u;
        const size_t active=rect.width*bpp,span=stride*rect.height;
        std::vector<unsigned char> bytes(span+2u*guard,0x9d);
        auto *out=bytes.data()+guard;
        if (read==PlaneRead::Checked) {
            if (!IntelGtPlaneUpload::download(tex,rect,out,span,stride)) return false;
        } else {
            [tex getBytes:out bytesPerRow:stride fromRegion:MTLRegionMake2D(rect.x,rect.y,rect.width,rect.height)
               mipmapLevel:0];
        }
        auto intact=[](const unsigned char *start,size_t n) {
            return std::all_of(start,start+n,[](unsigned char b){return b==0x9d;});
        };
        if (!intact(bytes.data(),guard) || !intact(out+span,guard)) return false;
        const auto *src=reinterpret_cast<const unsigned char *>(source.data());
        for (size_t row=0;row<rect.height;++row) {
            const auto *wanted=src+(rect.y+row)*pitch+rect.x*bpp;
            if (std::memcmp(out+row*stride,wanted,active) || !intact(out+row*stride+active,stride-active)) {
                std::fprintf(stderr,"Readback plane %zu failed at row %zu, origin %zu,%zu\n",
                             size_t(tex.iosurfacePlane),row,rect.x,rect.y);
                return false;
            }
        }
        ++regions;
        return true;
    };
    for (unsigned f=0;f<16u;++f) @autoreleasepool {
        for (unsigned j=0;j<h;++j) for (unsigned i=0;i<w;++i) {
            const unsigned a=((i+j+f)&1u),b=((i/7u+f)&1u),c=((j/3u+f)&1u);
            luma[(j*2u+1u)*(pitch/2)+i*2u+1u]=a*65535u;
            chroma[j*(pitch/2)+i*2u]=b*65535u; chroma[j*(pitch/2)+i*2u+1u]=c*65535u;
            expected[j*w+i]=0xff000000u|(a*0xff0000u)|(b*0xff00u)|(c*0xffu);
        }
        if (sharedPlanes && !inspectPlanes(f,0u)) return false;
        if (read!=PlaneRead::None) {
            if (producer!=Producer::Direct || !checkRead(y,luma,2,{1,3,129,61}) ||
                !checkRead(uv,chroma,4,{3,1,61,31}) || !checkRead(y,luma,2,{w*2u-1u,h*2u-1u,1,1}) ||
                !checkRead(uv,chroma,4,{w-1u,h-1u,1,1})) return false;
            if (!f && (!checkRead(y,luma,2,{0,0,w*2u,h*2u}) || !checkRead(uv,chroma,4,{0,0,w,h})))
                return false;
            if (!inspectPlanes(f,2u)) return false;
        }
        if (!sharedPlanes || upload) {
            if (!transfer(y,luma)) return false;
            if (upload && !inspectPlanes(f,1u)) return false;
            if (!transfer(uv,chroma)) return false;
            if (upload && !inspectPlanes(f,2u)) return false;
        }
        auto cb=[queue commandBuffer]; auto *pass=[MTLRenderPassDescriptor renderPassDescriptor];
        pass.colorAttachments[0].texture=result; pass.colorAttachments[0].loadAction=MTLLoadActionClear;
        pass.colorAttachments[0].storeAction=MTLStoreActionStore;
        auto enc=[cb renderCommandEncoderWithDescriptor:pass]; [enc setRenderPipelineState:pipe];
        [enc setFragmentTexture:y atIndex:0]; [enc setFragmentTexture:uv atIndex:1];
        [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3]; [enc endEncoding];
        const auto start=std::chrono::steady_clock::now();
        [cb commit]; [cb waitUntilCompleted];
        if (cb.status!=MTLCommandBufferStatusCompleted) { NSLog(@"Padded video: %@",cb.error); return false; }
        if (f) times.push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());
        [result getBytes:readback.data() bytesPerRow:w*4 fromRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0];
        if (expected!=readback) {
            unsigned rgb[3]={};
            for (unsigned i=0;i<w*h;++i) for (unsigned k=0;k<3;++k)
                rgb[k]+=((expected[i]^readback[i])&(0xff0000u>>(k*8u)))!=0;
            std::fprintf(stderr,"R/G/B mismatches: %u/%u/%u\n",rgb[0],rgb[1],rgb[2]);
            const auto n=std::mismatch(expected.begin(),expected.end(),readback.begin()).first-expected.begin();
            std::fprintf(stderr,"frame %u pixel %td: got %#x, expected %#x\n",f,n,readback[n],expected[n]); return false;
        }
    }
    std::sort(times.begin(),times.end());
    if (read!=PlaneRead::None) {
        if (regions!=66) return false;
        std::printf("%s plane readback: %u checked regions, source and row guards intact\n",
                    read==PlaneRead::Checked ? "Checked" : "System",regions);
    }
    const char *label=producer==Producer::PlaneRows ? "Plane rows" : producer==Producer::Blit ? "Plane blits" :
                      upload ? "Plane uploads" : sharedPlanes ? "Two-plane video" : "Padded video";
    std::printf("%s: %u exact pixels, median commit to completion %.3f ms\n",label,w*h*16u,times[times.size()/2]);
    return true;
}

int main(int argc,char **argv) {
    @autoreleasepool {
        id<MTLDevice> device=MTLCreateSystemDefaultDevice();
        id<MTLCommandQueue> q=[device newCommandQueue];
        if (argc==2 && !std::strcmp(argv[1],"--padded-video")) return q && paddedVideo(q,Producer::Separate) ? 0 : 1;
        if (argc==2 && !std::strcmp(argv[1],"--two-plane-video")) return q && paddedVideo(q,Producer::Direct) ? 0 : 1;
        if (argc==2 && !std::strcmp(argv[1],"--plane-uploads")) return q && paddedVideo(q,Producer::Replace) ? 0 : 1;
        if (argc==2 && !std::strcmp(argv[1],"--plane-rows")) return q && paddedVideo(q,Producer::PlaneRows) ? 0 : 1;
        if (argc==2 && !std::strcmp(argv[1],"--plane-blits")) return q && paddedVideo(q,Producer::Blit) ? 0 : 1;
        if (argc==2 && !std::strcmp(argv[1],"--plane-readback")) return q && paddedVideo(q,Producer::Direct,PlaneRead::Checked) ? 0 : 1;
        if (argc==2 && !std::strcmp(argv[1],"--plane-system-readback")) return q && paddedVideo(q,Producer::Direct,PlaneRead::System) ? 0 : 1;
        unsigned frames=argc==2 ? unsigned(std::strtoul(argv[1],nullptr,10)) : 128u;
        if (!frames || frames>50000u) return 2;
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
