// SPDX-License-Identifier: MIT
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

// CPU producer for shared two-plane video textures. The caller must finish
// prior GPU use before writing. No part of a second plane or row padding is
// scratch space. Validate the entire request before the first store.
namespace IntelGtPlaneUpload {
using std::size_t;
struct Plane { size_t offset,pitch,width,height,bpp; };
struct Rect { size_t x,y,width,height; };

inline bool fits(const Plane &p,size_t bytes) {
    if (!p.width || !p.height || !p.bpp || !p.pitch || p.width>p.pitch/p.bpp || p.offset>bytes) return false;
    const size_t row=p.width*p.bpp;
    return row<=bytes-p.offset && p.height-1u<=(bytes-p.offset-row)/p.pitch;
}

inline bool writePlane(unsigned char *base,size_t size,const Plane (&planes)[2],size_t index,
                       Rect rect,const void *data,size_t length,size_t stride) {
    if (!base || !data || index>1 || !stride || !rect.width || !rect.height ||
        !fits(planes[0],size) || !fits(planes[1],size)) return false;
    const auto &a=planes[0],&b=planes[1];
    if (a.offset+(a.height-1u)*a.pitch+a.width*a.bpp>b.offset) return false;
    const auto &p=planes[index];
    if (rect.x>=p.width || rect.width>p.width-rect.x || rect.y>=p.height || rect.height>p.height-rect.y) return false;
    const size_t row=rect.width*p.bpp;
    if (row>length || row>stride || rect.height-1u>(length-row)/stride) return false;
    const auto src=reinterpret_cast<std::uintptr_t>(data),dst=reinterpret_cast<std::uintptr_t>(base);
    // Require an independent producer buffer. Forward row copies cannot
    // preserve an overlapping source that aliases a later destination row.
    if (src>=dst ? src-dst<size : dst-src<length) return false;
    for (size_t i=0;i<rect.height;++i)
        std::memcpy(base+p.offset+(i+rect.y)*p.pitch+rect.x*p.bpp,
                    static_cast<const unsigned char *>(data)+i*stride,row);
    return true;
}
} // namespace IntelGtPlaneUpload

#ifdef __OBJC__
#import <Metal/Metal.h>
#import <IOSurface/IOSurface.h>

namespace IntelGtPlaneUpload {
// Tahoe's native Intel CPU upload can write the root address for the UV
// texture. Select the active addresses supplied by IOSurface for both planes.
inline bool upload(id<MTLTexture> texture,Rect rect,const void *data,size_t length,size_t stride) {
    if (!texture || texture.textureType!=MTLTextureType2D || texture.storageMode!=MTLStorageModeShared ||
        texture.mipmapLevelCount!=1 || texture.sampleCount!=1 || texture.arrayLength!=1 || texture.parentTexture) return false;
    IOSurfaceRef surface=texture.iosurface;
    const size_t plane=texture.iosurfacePlane;
    if (!surface || plane>1 || IOSurfaceGetPlaneCount(surface)!=2) return false;
    const bool sixteen=texture.pixelFormat==(plane ? MTLPixelFormatRG16Unorm : MTLPixelFormatR16Unorm);
    if (!sixteen && texture.pixelFormat!=(plane ? MTLPixelFormatRG8Unorm : MTLPixelFormatR8Unorm)) return false;
    if (IOSurfaceLock(surface,0,nullptr)!=kIOReturnSuccess) return false;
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
       writePlane(base,size,views,plane,rect,data,length,stride);
    return IOSurfaceUnlock(surface,0,nullptr)==kIOReturnSuccess && ok;
}
} // namespace IntelGtPlaneUpload
#endif
