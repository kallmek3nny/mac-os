// SPDX-License-Identifier: MIT
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

// CPU transfers for shared two-plane video textures. The caller must finish
// prior GPU use first. No part of a second plane or row padding is scratch
// space. Validate the entire request before copying in either direction.
namespace IntelGtPlaneUpload {
using std::size_t;
struct Plane { size_t offset,pitch,width,height,bpp; };
struct Rect { size_t x,y,width,height; };

inline bool fits(const Plane &p,size_t bytes) {
    if (!p.width || !p.height || !p.bpp || !p.pitch || p.width>p.pitch/p.bpp || p.offset>bytes) return false;
    const size_t row=p.width*p.bpp;
    return row<=bytes-p.offset && p.height-1u<=(bytes-p.offset-row)/p.pitch;
}

namespace detail {
struct Span { size_t start,rowBytes; };

inline bool prepare(const void *base,size_t size,const Plane (&planes)[2],size_t index,
                    Rect rect,const void *data,size_t length,size_t stride,Span &span) {
    if (!base || !data || index>1 || !stride || !rect.width || !rect.height ||
        !fits(planes[0],size) || !fits(planes[1],size)) return false;
    const auto &a=planes[0],&b=planes[1];
    if (a.offset+(a.height-1u)*a.pitch+a.width*a.bpp>b.offset) return false;
    const auto &p=planes[index];
    if (rect.x>=p.width || rect.width>p.width-rect.x || rect.y>=p.height || rect.height>p.height-rect.y) return false;
    const size_t row=rect.width*p.bpp;
    if (row>length || row>stride || rect.height-1u>(length-row)/stride) return false;
    const auto buffer=reinterpret_cast<std::uintptr_t>(data),surface=reinterpret_cast<std::uintptr_t>(base);
    // A row transfer can otherwise overwrite a source in a later row.
    if (length>UINTPTR_MAX-buffer || size>UINTPTR_MAX-surface ||
        (buffer>=surface ? buffer-surface<size : surface-buffer<length)) return false;
    span={p.offset+rect.y*p.pitch+rect.x*p.bpp,row};
    return true;
}
} // namespace detail

inline bool writePlane(unsigned char *base,size_t size,const Plane (&planes)[2],size_t index,
                       Rect rect,const void *data,size_t length,size_t stride) {
    detail::Span span{};
    if (!detail::prepare(base,size,planes,index,rect,data,length,stride,span)) return false;
    for (size_t i=0;i<rect.height;++i)
        std::memcpy(base+span.start+i*planes[index].pitch,
                    static_cast<const unsigned char *>(data)+i*stride,span.rowBytes);
    return true;
}

inline bool readPlane(const unsigned char *base,size_t size,const Plane (&planes)[2],size_t index,
                      Rect rect,void *data,size_t length,size_t stride) {
    detail::Span span{};
    if (!detail::prepare(base,size,planes,index,rect,data,length,stride,span)) return false;
    for (size_t i=0;i<rect.height;++i)
        std::memcpy(static_cast<unsigned char *>(data)+i*stride,
                    base+span.start+i*planes[index].pitch,span.rowBytes);
    return true;
}
} // namespace IntelGtPlaneUpload

#ifdef __OBJC__
#import <Metal/Metal.h>
#import <IOSurface/IOSurface.h>

namespace IntelGtPlaneUpload {
// Tahoe's native Intel CPU upload can write the root address for the UV
// texture. Select the active addresses supplied by IOSurface for both planes.
namespace detail {
template<class Copy>
inline bool withPlanes(id<MTLTexture> texture,uint32_t flags,Copy copy) {
    if (!texture || texture.textureType!=MTLTextureType2D || texture.storageMode!=MTLStorageModeShared ||
        texture.mipmapLevelCount!=1 || texture.sampleCount!=1 || texture.arrayLength!=1 || texture.parentTexture) return false;
    IOSurfaceRef surface=texture.iosurface;
    const size_t plane=texture.iosurfacePlane;
    if (!surface || plane>1 || IOSurfaceGetPlaneCount(surface)!=2) return false;
    const bool sixteen=texture.pixelFormat==(plane ? MTLPixelFormatRG16Unorm : MTLPixelFormatR16Unorm);
    if (!sixteen && texture.pixelFormat!=(plane ? MTLPixelFormatRG8Unorm : MTLPixelFormatR8Unorm)) return false;
    if (IOSurfaceLock(surface,flags,nullptr)!=kIOReturnSuccess) return false;
    auto *base=static_cast<unsigned char *>(IOSurfaceGetBaseAddress(surface));
    const auto start=reinterpret_cast<std::uintptr_t>(base);
    const auto size=IOSurfaceGetAllocSize(surface);
    Plane views[2]={};
    bool ok=base!=nullptr;
    for (size_t p=0;p<2 && ok;++p) {
        const auto here=reinterpret_cast<std::uintptr_t>(IOSurfaceGetBaseAddressOfPlane(surface,p));
        if (here<start || here-start>=size) { ok=false; break; }
        views[p]={here-start,IOSurfaceGetBytesPerRowOfPlane(surface,p),IOSurfaceGetWidthOfPlane(surface,p),
                  IOSurfaceGetHeightOfPlane(surface,p),IOSurfaceGetBytesPerElementOfPlane(surface,p)};
        ok=views[p].bpp==((sixteen ? 2u : 1u)<<p);
    }
    ok=ok && views[plane].width==texture.width && views[plane].height==texture.height &&
       copy(base,size,views,plane);
    return IOSurfaceUnlock(surface,flags,nullptr)==kIOReturnSuccess && ok;
}
} // namespace detail

inline bool upload(id<MTLTexture> texture,Rect rect,const void *data,size_t length,size_t stride) {
    return detail::withPlanes(texture,0,[&](auto *base,size_t size,const Plane (&views)[2],size_t plane) {
        return writePlane(base,size,views,plane,rect,data,length,stride);
    });
}

inline bool download(id<MTLTexture> texture,Rect rect,void *data,size_t length,size_t stride) {
    return detail::withPlanes(texture,kIOSurfaceLockReadOnly,
                              [&](const auto *base,size_t size,const Plane (&views)[2],size_t plane) {
        return readPlane(base,size,views,plane,rect,data,length,stride);
    });
}
} // namespace IntelGtPlaneUpload
#endif
