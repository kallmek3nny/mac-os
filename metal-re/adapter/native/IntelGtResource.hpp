// SPDX-License-Identifier: MIT
#pragma once
#include "IntelGtConnection.hpp"

namespace IntelGtConnection {
// IOAccelerator 73DFBA90 IOAccelResourceCreate and ioAccelResourceFinalize.
// Only self-contained driver allocations and verified linear IOSurface-backed
// textures from the 25G342 Intel plug-in.
struct ResourceRequest {
    U32 kind;
    U32 reserved[7];
    U32 shape, options;
    U64 other[3];
    U64 external;
    U64 other2[2];
    U64 length;
    U64 parent;
};
struct ResourceReply {
    U64 gpu, data, shared, writable;
    U64 flags, resident, trace, allocation[2], reserved, gpuBytes;
};
struct ShmemReply { U64 address; U32 bytes, id; };
static_assert(sizeof(ShmemReply)==16, "command storage reply");
struct ResourceState {
    U64 events[32];
    U32 id, kind;
    U64 intelPrivate[IntelPrivateBytes/sizeof(U64)];
};
static_assert(sizeof(ResourceRequest)==104 && __builtin_offsetof(ResourceRequest,length)==0x58,
              "IOAccelNewResourceArgs prefix");
static_assert(sizeof(ResourceReply)==88 && __builtin_offsetof(ResourceReply,trace)==0x30,
              "IOAccelNewResourceReturnData");
static_assert(sizeof(ResourceState)==0x130 && __builtin_offsetof(ResourceState,id)==0x100 &&
              __builtin_offsetof(ResourceState,intelPrivate)==0x108,
              "resource identity");

enum : U32 { IntelRequestBytes=3784, MaxResources=4096, PoolBytes=1024u*1024u*1024u };
constexpr U32 BufferShape=0x01000101, ColorShape=0x04000101;
constexpr U32 ApplicationBuffer=0x470, DriverStorage=0x430, CoherentBit=0x0800, UntrackedBit=0x1000, PrivateBit=0x2000;
constexpr U32 OptionMask=PrivateBit|UntrackedBit|CoherentBit;
constexpr U32 UserPtrBufferKind=0x80, IOSurfaceKind=0x82, UserPtrKind=0xc0;
constexpr U32 MaxTextureDim=16384, MaxTexturePitch=65536;

// Measured 25G342 Intel GEN surface formats emitted in 0x30003 and IOAccelNewResourceArgs.
constexpr U32 GenFmtRGBA32Float=0x000;
constexpr U32 GenFmtRGBA32Sint=0x001;
constexpr U32 GenFmtRGBA32Uint=0x002;
constexpr U32 GenFmtRGBA16Unorm=0x080;
constexpr U32 GenFmtRGBA16Snorm=0x081;
constexpr U32 GenFmtRGBA16Sint=0x082;
constexpr U32 GenFmtRGBA16Uint=0x083;
constexpr U32 GenFmtRGBA16Float=0x084;
constexpr U32 GenFmtRG32Float=0x085;
constexpr U32 GenFmtRG32Sint=0x086;
constexpr U32 GenFmtRG32Uint=0x087;
constexpr U32 GenFmtBGRA8Unorm=0x0c0;
constexpr U32 GenFmtBGRA8sRGB=0x0c1;
constexpr U32 GenFmtRGB10A2Unorm=0x0c2;
constexpr U32 GenFmtRGBA8Unorm=0x0c7;
constexpr U32 GenFmtRGBA8sRGB=0x0c8;
constexpr U32 GenFmtRGBA8Snorm=0x0c9;
constexpr U32 GenFmtRGBA8Sint=0x0ca;
constexpr U32 GenFmtRGBA8Uint=0x0cb;
constexpr U32 GenFmtRG16Unorm=0x0cc;
constexpr U32 GenFmtRG16Snorm=0x0cd;
constexpr U32 GenFmtRG16Sint=0x0ce;
constexpr U32 GenFmtRG16Uint=0x0cf;
constexpr U32 GenFmtRG16Float=0x0d0;
constexpr U32 GenFmtBGR10A2Unorm=0x0d1;
constexpr U32 GenFmtRG11B10Float=0x0d3;
constexpr U32 GenFmtR32Sint=0x0d6;
constexpr U32 GenFmtR32Uint=0x0d7;
constexpr U32 GenFmtR32Float=0x0d8;
constexpr U32 GenFmtRGB9E5SharedExp=0x0d9;
constexpr U32 GenFmtB5G6R5Unorm=0x100;
constexpr U32 GenFmtB5G5R5A1Unorm=0x102;
constexpr U32 GenFmtB4G4R4A4Unorm=0x104;
constexpr U32 GenFmtRG8Unorm=0x106;
constexpr U32 GenFmtRG8Snorm=0x107;
constexpr U32 GenFmtRG8Sint=0x108;
constexpr U32 GenFmtRG8Uint=0x109;
constexpr U32 GenFmtR16Unorm=0x10a;
constexpr U32 GenFmtR16Snorm=0x10b;
constexpr U32 GenFmtR16Sint=0x10c;
constexpr U32 GenFmtR16Uint=0x10d;
constexpr U32 GenFmtR16Float=0x10e;
constexpr U32 GenFmtB5G5R5X1Unorm=0x10f;
constexpr U32 GenFmtR8Unorm=0x140;
constexpr U32 GenFmtR8Snorm=0x141;
constexpr U32 GenFmtR8Sint=0x142;
constexpr U32 GenFmtR8Uint=0x143;
constexpr U32 GenFmtA8Unorm=0x144;
constexpr U32 GenFmtYCrCbNormal=0x182;
constexpr U32 GenFmtYCrCbSwapUVY=0x183;
constexpr U32 GenFmtYCrCbSwapUV=0x186;
constexpr U32 GenFmtYCrCbSwapY=0x187;
constexpr U32 GenFmtR10G10B10A2Snorm=0x1b3;

inline U32 formatBpp(U32 genFormat) {
    switch (genFormat) {
        case GenFmtR8Unorm: case GenFmtR8Snorm: case GenFmtR8Sint: case GenFmtR8Uint: case GenFmtA8Unorm:
            return 1u;
        case GenFmtB5G6R5Unorm: case GenFmtB5G5R5A1Unorm: case GenFmtB4G4R4A4Unorm:
        case GenFmtRG8Unorm: case GenFmtRG8Sint: case GenFmtRG8Uint: case GenFmtRG8Snorm:
        case GenFmtR16Unorm: case GenFmtR16Snorm: case GenFmtR16Uint: case GenFmtR16Sint:
        case GenFmtR16Float: case GenFmtB5G5R5X1Unorm:
        case GenFmtYCrCbNormal: case GenFmtYCrCbSwapUVY: case GenFmtYCrCbSwapUV: case GenFmtYCrCbSwapY:
            return 2u;
        case GenFmtBGRA8Unorm: case GenFmtBGRA8sRGB: case GenFmtRGB10A2Unorm:
        case GenFmtRGBA8Unorm: case GenFmtRGBA8sRGB: case GenFmtRGBA8Sint:
        case GenFmtRGBA8Uint: case GenFmtRGBA8Snorm: case GenFmtRG16Unorm:
        case GenFmtRG16Sint: case GenFmtRG16Uint: case GenFmtRG16Snorm:
        case GenFmtRG16Float: case GenFmtBGR10A2Unorm: case GenFmtRG11B10Float:
        case GenFmtR32Sint: case GenFmtR32Uint: case GenFmtR32Float: case GenFmtRGB9E5SharedExp:
            return 4u;
        case GenFmtRGBA16Unorm: case GenFmtRGBA16Snorm: case GenFmtRGBA16Sint:
        case GenFmtRGBA16Uint: case GenFmtRGBA16Float: case GenFmtRG32Float:
        case GenFmtRG32Sint: case GenFmtRG32Uint:
            return 8u;
        case GenFmtRGBA32Float: case GenFmtRGBA32Sint: case GenFmtRGBA32Uint:
            return 16u;
        default:
            return 0u;
    }
}

inline bool supportedLinearFormat(U32 genFormat, U32 bpp) {
    return bpp && formatBpp(genFormat)==bpp;
}

// Formats accepted by Stage 4 IntelGtRcsFullMetal (excludes packed YCrCb video formats;
// GenFmtRGBA32Float=0x000 maps to IGGT_SURF_FMT_RGBA32_FLOAT=0x200u when calling Stage 4).
inline bool stage4SurfaceFormatSupported(U32 genFormat, U32 bpp) {
    if (!supportedLinearFormat(genFormat, bpp)) return false;
    switch (genFormat) {
        case GenFmtRGBA32Float: case GenFmtRGBA32Sint:  case GenFmtRGBA32Uint:
        case GenFmtRGBA16Unorm: case GenFmtRGBA16Snorm: case GenFmtRGBA16Sint:  case GenFmtRGBA16Uint:
        case GenFmtRGBA16Float: case GenFmtRG32Float:   case GenFmtRG32Sint:    case GenFmtRG32Uint:
        case GenFmtBGRA8Unorm:  case GenFmtBGRA8sRGB:   case GenFmtRGB10A2Unorm:
        case GenFmtRGBA8Unorm:  case GenFmtRGBA8sRGB:   case GenFmtRGBA8Sint:
        case GenFmtRGBA8Uint:   case GenFmtRGBA8Snorm:  case GenFmtRG16Unorm:
        case GenFmtRG16Sint:    case GenFmtRG16Uint:    case GenFmtRG16Snorm:
        case GenFmtRG16Float:   case GenFmtBGR10A2Unorm:case GenFmtRG11B10Float:
        case GenFmtR32Sint:     case GenFmtR32Uint:     case GenFmtR32Float:
        case GenFmtRGB9E5SharedExp:
        case GenFmtB5G6R5Unorm: case GenFmtB5G5R5A1Unorm: case GenFmtB4G4R4A4Unorm:
        case GenFmtRG8Unorm:    case GenFmtRG8Sint:     case GenFmtRG8Uint:     case GenFmtRG8Snorm:
        case GenFmtR16Unorm:    case GenFmtR16Snorm:    case GenFmtR16Uint:     case GenFmtR16Sint:
        case GenFmtR16Float:    case GenFmtR8Unorm:     case GenFmtR8Snorm:     case GenFmtR8Sint:
        case GenFmtR8Uint:      case GenFmtA8Unorm:
            return true;
        default:
            return false;
    }
}

inline bool validResourceShape(U32 shape) {
    const U32 faces=shape&0xffu;
    const U32 mips=(shape>>8)&0xffu;
    const U32 pad=(shape>>16)&0xffu;
    const U32 bpp=(shape>>24)&0xffu;
    return (faces==1u || faces==6u) && (mips>=1u && mips<=16u) && pad==0u &&
           (bpp==1u || bpp==2u || bpp==4u || bpp==8u || bpp==16u);
}

inline U32 readReqWord(const void *in, U32 offset) {
    U32 word;
    __builtin_memcpy(&word,static_cast<const unsigned char *>(in)+offset,sizeof(word));
    return word;
}

struct SurfaceRequest {
    U32 surfaceID;
    U32 width, height, pitch, bpp, genFormat;
    U32 allocBytes;
    U32 planeIndex;
    U32 surfaceBytes=0; // Filled only by the live IOSurface lookup.
};

struct UserPtrRequest {
    U64 userAddress;
    U32 width, height, pitch, bpp, genFormat;
    U32 allocBytes;
    bool isBuffer;
    U32 gpuBytes;
};

inline bool parseResource(const void *in, U64 bytes, ResourceRequest &args) {
    if (!in || bytes!=IntelRequestBytes) return false;
    __builtin_memcpy(&args,in,sizeof(args));
    const U32 baseOpt=args.options&~OptionMask;
    const bool validOpt=(baseOpt==DriverStorage) || (args.shape==BufferShape && baseOpt==ApplicationBuffer);
    return !args.kind && validResourceShape(args.shape) && validOpt &&
           !args.external && args.length && args.length<=PoolBytes;
}

// Parse a 25G342 IOSurface-backed 2D texture request (kind=0x82, external=IOSurfaceID).
// The caller's openSurface callback must cross-check width, height, pitch and bpp
// against the live IOSurface before exposing its base address.
inline bool parseIOSurfaceResource(const void *in, U64 bytes, SurfaceRequest &surface) {
    surface={};
    if (!in || bytes!=IntelRequestBytes) return false;
    ResourceRequest args={};
    __builtin_memcpy(&args,in,sizeof(args));
    const U32 baseOpt=args.options&~OptionMask;
    const U32 surfID=U32(args.external & 0xffffffffULL);
    const U32 planeIdx=U32(args.external >> 32);
    if (args.kind!=IOSurfaceKind || !validResourceShape(args.shape) ||
        (args.shape&0xffffu)!=0x0101u || baseOpt!=DriverStorage ||
        !surfID || planeIdx>=4u || args.length) return false;
    const U32 dims=readReqWord(in,0x008);
    const U32 depth=readReqWord(in,0x00c);
    const U32 pitch=readReqWord(in,0x070);
    const U32 fmtMip=readReqWord(in,0x080);
    const U32 fmtTile=readReqWord(in,0x084);
    const U32 tailPitch=readReqWord(in,0xe78);
    const U32 tailFmt=readReqWord(in,0xe80);
    const U32 width=dims&0xffffu, height=dims>>16;
    const U32 mips=fmtMip&0xffffu, bpp=fmtMip>>16;
    const U32 genFormat=fmtTile&0xffffu;
    const U32 tileMode=fmtTile>>16;
    // Displayable linear IOSurfaces (e.g. CoreDisplay::DisplaySurfacePool, tileMode==0) leave
    // vidMemRowBytes (tailPitch @0xe78) == 0 because Apple's MTLIGAccelDevice only aligns
    // vidMemRowBytes for TileX (2) / TileY (3). Accept tailPitch==0 for linear IOSurfaces.
    const bool tailPitchOk=(tileMode==0u && tailPitch==0u) ||
                           (tailPitch>=pitch && tailPitch<=MaxTexturePitch);
    if (!width || width>MaxTextureDim || !height || height>MaxTextureDim || depth!=1 || mips!=1 ||
        ((args.shape>>24)&0xffu)!=bpp || !supportedLinearFormat(genFormat,bpp) || tailFmt!=genFormat ||
        pitch<width*bpp || pitch>MaxTexturePitch || !tailPitchOk) return false;
    const U64 total=U64(pitch)*height;
    if (!total || total>PoolBytes) return false;
    surface={surfID,width,height,pitch,bpp,genFormat,U32(total),planeIdx};
    return true;
}

// Parse a 25G342 user-memory-backed resource:
//  - kind=0x80 (newBufferWithBytesNoCopy:, e.g. QuartzCore/WindowServer client storage buffers)
//  - kind=0xc0 (zero-copy linear 2D texture, e.g. QuartzCore CGImage).
inline bool parseUserPtrResource(const void *in, U64 bytes, UserPtrRequest &req) {
    req={};
    if (!in || bytes!=IntelRequestBytes) return false;
    ResourceRequest args={};
    __builtin_memcpy(&args,in,sizeof(args));
    const U32 baseOpt=args.options&~OptionMask;
    if (!args.external || !args.length || args.length>PoolBytes) return false;
    if (args.kind==UserPtrBufferKind) {
        if ((args.shape!=BufferShape && args.shape!=0x00000101u) ||
            (baseOpt!=ApplicationBuffer && baseOpt!=DriverStorage)) return false;
        req={args.external,0,0,0,0,0,U32(args.length),true,U32(args.length)};
        return true;
    }
    if (args.kind!=UserPtrKind || !validResourceShape(args.shape) ||
        (args.shape&0xffu)!=0x01u || baseOpt!=DriverStorage) return false;
    const U32 dims=readReqWord(in,0x008);
    const U32 depth=readReqWord(in,0x00c);
    const U32 pitch=readReqWord(in,0x070);
    const U32 fmtMip=readReqWord(in,0x080);
    const U32 fmtTile=readReqWord(in,0x084);
    const U32 tailPitch=readReqWord(in,0xe78);
    const U32 tailFmt=readReqWord(in,0xe80);
    const U32 genFmt=tailFmt ? tailFmt : (fmtTile & 0xFFFFu);
    const U32 width=dims&0xffffu, height=dims>>16;
    const U32 mips=fmtMip&0xffffu, bpp=fmtMip>>16;
    // QuartzCore/WindowServer sub-tiled CGImage zero-copy textures (k=0xc0, e.g. 896x1024 right-edge
    // tile of a 1920-wide bitmap) carry parent sysMemRowBytes in pitch (@0x70, e.g. 7680), tile stride
    // in tailPitch (@0xe78, e.g. 3584 < pitch), and a padded args.length that can reach into a trailing
    // VM_PROT_NONE guard page! Wire strictly neededBytes = (height-1)*pitch + width*bpp (exact end of tile)
    // while keeping args.length as gpuBytes for the GPU VA span.
    const bool tailPitchOk=(tailPitch==0u) || (tailPitch>=width*bpp && tailPitch<=MaxTexturePitch);
    const U64 neededBytes=U64(height ? (height-1u) : 0u)*pitch + U64(width)*bpp;
    if (!width || width>MaxTextureDim || !height || height>MaxTextureDim || depth!=1 ||
        mips<1u || mips>16u ||
        ((args.shape>>24)&0xffu)!=bpp || !supportedLinearFormat(genFmt,bpp) ||
        pitch<width*bpp || pitch>MaxTexturePitch || !tailPitchOk ||
        !neededBytes || neededBytes>args.length) return false;
    req={args.external,width,height,pitch,bpp,genFmt,U32(neededBytes),false,U32(args.length)};
    return true;
}

// One page of metadata followed by an independently owned data range.
// Event arrays contain eight entries each. An unused event has index -1.
inline void initResource(void *storage, U32 id) {
    auto *state=static_cast<ResourceState *>(storage);
    __builtin_memset(storage,0,Page);
    for (auto &event : state->events) event=0xffffffffu;
    state->id=id;
}

inline ResourceReply describeResource(U64 base, U64 gpu, U64 length, U64 trace) {
    ResourceReply result={};
    result.gpu=gpu;
    result.data=base+Page;
    result.shared=base;
    result.writable=base+Page/2;
    result.resident=result.gpuBytes=length;
    result.trace=result.allocation[0]=trace;
    return result;
}

// The caller owns each mapping until delete or close. IDs are never recycled
// within a connection. The VA namespace is only used by the 25G342 encoder.
// Scratch has a reserved page and all decoded work resolves by local handle.
constexpr U64 ScratchVA=0x100000000ULL;
// Virtual handles include IOSurfaces and application-owned storage. Neither consumes
// its payload size in the wired allocation budget. Keep the high dword == 1.
constexpr U64 ClientVaBytes=0x100000000ULL;
constexpr U32 MaxCommandPages=1024; // Two per open command buffer
constexpr U32 CommandBytes=128*1024, MaxCommandBytes=16*1024*1024;
constexpr U32 TestBudget=PoolBytes; // Per connection
constexpr U64 AllPoolsBudget=4ULL*1024*1024*1024; // Wired memory across every connection
struct Region {
    unsigned char *cpu;
    U64 user,bytes;
};

struct ResourceMeta {
    U32 length;
    U32 width, height, pitch, bpp, genFormat;
    bool transferable;
    bool isIOSurface;
    bool isTileY;
    U32 mips = 0u;
    U32 depth = 0u;
    U32 surfMeta = 0u;
    U32 surfaceBytes = 0u;
};

// A multi-plane 25G342 resource descriptor can identify the complete
// IOSurface allocation. This is an identity check only: all transfer bounds
// continue to use length, the mapped span of one plane.
inline bool matchesResourceBytes(const ResourceMeta &m,U32 reported) {
    return reported && m.length && (reported==m.length ||
        (m.isIOSurface && !m.isTileY && m.surfaceBytes>=m.length &&
         m.surfaceBytes<=PoolBytes && reported==m.surfaceBytes));
}

// Standard Intel Gen11/Gen12 legacy TileY (128B x 32 rows = 4 KiB per tile, 8 x 16B oword columns).
inline U64 tileYOffset(U32 byteX, U32 y, U32 pitch) {
    const U32 tilesPerRow = pitch >> 7;
    const U32 tileIdx     = (y >> 5) * tilesPerRow + (byteX >> 7);
    const U32 inTileCol   = (byteX >> 4) & 7u;
    const U32 inTileRow   = y & 31u;
    return (U64(tileIdx) << 12) + (U64(inTileCol) << 9) + (U64(inTileRow) << 4) + (byteX & 15u);
}

// The 25G342 131x71 three-layer texture uses 72 rows per layer, with
// only the complete allocation rounded to a multiple of 32 rows. A byte
// offset here describes a logical row, not a contiguous physical subimage.
inline bool packedTileLayer(const ResourceMeta &m,U32 offset) {
    return m.isTileY && m.depth>1u && m.mips==1u && m.pitch &&
           ((m.height&31u) || offset%(U64(m.pitch)*32u));
}

inline bool tileLayerFits(const ResourceMeta &m,U32 offset) {
    if (!m.pitch || (m.pitch&127u) || m.pitch>MaxTexturePitch || !m.height ||
        m.height>MaxTextureDim || offset%m.pitch) return false;
    return ((U64(offset/m.pitch)+m.height+31u)&~31ull)*m.pitch<=m.length;
}

// Rebase a packed 2D layer into the tile-aligned GPU arena. Each oword
// column contains 32 consecutive 16-byte rows. Split at BOTH tile edges,
// and never write the arena's final padding rows back to another layer.
inline bool transferTileLayer(const ResourceMeta &m,U32 offset,unsigned char *backing,
                              unsigned char *arena,U32 capacity,bool store) {
    if (!backing || !arena || !packedTileLayer(m,offset) || !tileLayerFits(m,offset) ||
        m.isIOSurface || U64((m.height+31u)&~31u)*m.pitch>capacity) return false;
    const U32 start=offset/m.pitch;
    if (!store) __builtin_memset(arena,0,((m.height+31u)&~31u)*m.pitch);
    for (U32 y=0u;y<m.height;) {
        U32 n=32u-(y&31u);
        const U32 other=32u-((start+y)&31u);
        if (n>other) n=other;
        if (n>m.height-y) n=m.height-y;
        for (U32 x=0u;x<m.pitch;x+=16u) {
            auto *layer=backing+tileYOffset(x,start+y,m.pitch);
            auto *tile=arena+tileYOffset(x,y,m.pitch);
            if (store) __builtin_memcpy(layer,tile,n*16u);
            else __builtin_memcpy(tile,layer,n*16u);
        }
        y+=n;
    }
    return true;
}

// Kernel-safe (-mkernel / -fno-builtin / -mno-sse) unaligned word-copy primitives.
inline void tileYCopy16(unsigned char * __restrict__ dst, const unsigned char * __restrict__ src) {
    U64 lo, hi;
    __builtin_memcpy(&lo, src, 8u);
    __builtin_memcpy(&hi, src + 8u, 8u);
    __builtin_memcpy(dst, &lo, 8u);
    __builtin_memcpy(dst + 8u, &hi, 8u);
}

inline void tileYCopySmall(unsigned char * __restrict__ dst, const unsigned char * __restrict__ src, U32 n) {
    if (n >= 8u) {
        U64 v; __builtin_memcpy(&v, src, 8u); __builtin_memcpy(dst, &v, 8u);
        src += 8u; dst += 8u; n -= 8u;
    }
    if (n >= 4u) {
        U32 v; __builtin_memcpy(&v, src, 4u); __builtin_memcpy(dst, &v, 4u);
        src += 4u; dst += 4u; n -= 4u;
    }
    if (n >= 2u) {
        unsigned short v; __builtin_memcpy(&v, src, 2u); __builtin_memcpy(dst, &v, 2u);
        src += 2u; dst += 2u; n -= 2u;
    }
    if (n) *dst = *src;
}

template<U32 Bpp>
inline void tileYCopyPixel(unsigned char * __restrict__ dst, const unsigned char * __restrict__ src) {
    if constexpr (Bpp == 1u) {
        *dst = *src;
    } else if constexpr (Bpp == 2u) {
        unsigned short v; __builtin_memcpy(&v, src, 2u); __builtin_memcpy(dst, &v, 2u);
    } else if constexpr (Bpp == 4u) {
        U32 v; __builtin_memcpy(&v, src, 4u); __builtin_memcpy(dst, &v, 4u);
    } else if constexpr (Bpp == 8u) {
        U64 v; __builtin_memcpy(&v, src, 8u); __builtin_memcpy(dst, &v, 8u);
    } else if constexpr (Bpp == 16u) {
        tileYCopy16(dst, src);
    }
}

// Full 128B x 32-row tile: Linear -> TileY.
// Column-outer (0..7), row-inner (0..31): writes 8 sequential 512B bursts (4096B contiguous) to TileY.
inline void swizzleLinearToTileYFullTile(const unsigned char * __restrict__ linTile, U64 linPitch,
                                         unsigned char * __restrict__ tyTile) {
    for (U32 col = 0; col < 8u; ++col) {
        unsigned char * __restrict__ dst = tyTile + (U64(col) << 9);
        const unsigned char * __restrict__ src = linTile + (U64(col) << 4);
        for (U32 ly = 0; ly < 32u; ++ly) {
            tileYCopy16(dst, src);
            dst += 16u;
            src += linPitch;
        }
    }
}

// Full 128B x 32-row tile: TileY -> Linear.
// Processes one 4 KiB TileY page in two 64B halves (4 sequential TileY column streams ->
// full contiguous 64B cache-line stores to Linear, eliminating 4K-alias RFO conflict misses on
// power-of-2 pitches and maximizing WC/LFB write bursts into the GPU arena).
inline void swizzleTileYToLinearFullTile(const unsigned char * __restrict__ tyTile,
                                         unsigned char * __restrict__ linTile, U64 linPitch) {
    for (U32 half = 0; half < 2u; ++half) {
        const unsigned char * __restrict__ src = tyTile + (U64(half) << 11);
        unsigned char * __restrict__ dst = linTile + (U64(half) << 6);
        for (U32 ly = 0; ly < 32u; ++ly) {
            tileYCopy16(dst + 0u,  src + 0u);
            tileYCopy16(dst + 16u, src + 512u);
            tileYCopy16(dst + 32u, src + 1024u);
            tileYCopy16(dst + 48u, src + 1536u);
            src += 16u;
            dst += linPitch;
        }
    }
}

// Partial tile (x0=0, y0=0, tileBytes in 1..128, rowCount in 1..32): Linear -> TileY.
inline void swizzleLinearToTileYPartialTile(const unsigned char * __restrict__ linTile, U64 linPitch,
                                            unsigned char * __restrict__ tyTile,
                                            U32 tileBytes, U32 rowCount) {
    if (tileBytes == 128u && rowCount == 32u) {
        swizzleLinearToTileYFullTile(linTile, linPitch, tyTile);
        return;
    }
    const U32 fullCols = tileBytes >> 4;
    const U32 tailBytes = tileBytes & 15u;
    for (U32 col = 0; col < fullCols; ++col) {
        unsigned char * __restrict__ dst = tyTile + (U64(col) << 9);
        const unsigned char * __restrict__ src = linTile + (U64(col) << 4);
        for (U32 ly = 0; ly < rowCount; ++ly) {
            tileYCopy16(dst, src);
            dst += 16u;
            src += linPitch;
        }
    }
    if (tailBytes) {
        unsigned char * __restrict__ dst = tyTile + (U64(fullCols) << 9);
        const unsigned char * __restrict__ src = linTile + (U64(fullCols) << 4);
        for (U32 ly = 0; ly < rowCount; ++ly) {
            tileYCopySmall(dst, src, tailBytes);
            dst += 16u;
            src += linPitch;
        }
    }
}

// Partial tile (x0=0, y0=0, tileBytes in 1..128, rowCount in 1..32): TileY -> Linear.
inline void swizzleTileYToLinearPartialTile(const unsigned char * __restrict__ tyTile,
                                            unsigned char * __restrict__ linTile, U64 linPitch,
                                            U32 tileBytes, U32 rowCount) {
    if (tileBytes == 128u) {
        if (rowCount == 32u) {
            swizzleTileYToLinearFullTile(tyTile, linTile, linPitch);
            return;
        }
        for (U32 half = 0; half < 2u; ++half) {
            const unsigned char * __restrict__ src = tyTile + (U64(half) << 11);
            unsigned char * __restrict__ dst = linTile + (U64(half) << 6);
            for (U32 ly = 0; ly < rowCount; ++ly) {
                tileYCopy16(dst + 0u,  src + 0u);
                tileYCopy16(dst + 16u, src + 512u);
                tileYCopy16(dst + 32u, src + 1024u);
                tileYCopy16(dst + 48u, src + 1536u);
                src += 16u;
                dst += linPitch;
            }
        }
        return;
    }
    const U32 fullCols = tileBytes >> 4;
    const U32 tailBytes = tileBytes & 15u;
    for (U32 col = 0; col < fullCols; ++col) {
        const unsigned char * __restrict__ src = tyTile + (U64(col) << 9);
        unsigned char * __restrict__ dst = linTile + (U64(col) << 4);
        for (U32 ly = 0; ly < rowCount; ++ly) {
            tileYCopy16(dst, src);
            src += 16u;
            dst += linPitch;
        }
    }
    if (tailBytes) {
        const unsigned char * __restrict__ src = tyTile + (U64(fullCols) << 9);
        unsigned char * __restrict__ dst = linTile + (U64(fullCols) << 4);
        for (U32 ly = 0; ly < rowCount; ++ly) {
            tileYCopySmall(dst, src, tailBytes);
            src += 16u;
            dst += linPitch;
        }
    }
}

// Arbitrary sub-tile [x0, x1) x [y0, y0 + rowCount) within one 4 KiB TileY tile.
inline void swizzleLinearToTileYSubTile(const unsigned char * __restrict__ linTile, U64 linPitch,
                                        unsigned char * __restrict__ tyTile,
                                        U32 x0, U32 x1, U32 y0, U32 rowCount) {
    if (x0 == 0u && x1 == 128u && y0 == 0u && rowCount == 32u) {
        swizzleLinearToTileYFullTile(linTile, linPitch, tyTile);
        return;
    }
    U32 bx = x0;
    while (bx < x1) {
        const U32 col = bx >> 4;
        const U32 inOw = bx & 15u;
        const U32 remOw = 16u - inOw;
        const U32 rem = x1 - bx;
        const U32 chunk = (remOw < rem) ? remOw : rem;
        unsigned char * __restrict__ dst = tyTile + (U64(col) << 9) + (U64(y0) << 4) + inOw;
        const unsigned char * __restrict__ src = linTile + (bx - x0);
        if (chunk == 16u) {
            for (U32 ly = 0; ly < rowCount; ++ly) {
                tileYCopy16(dst, src);
                dst += 16u;
                src += linPitch;
            }
        } else {
            for (U32 ly = 0; ly < rowCount; ++ly) {
                tileYCopySmall(dst, src, chunk);
                dst += 16u;
                src += linPitch;
            }
        }
        bx += chunk;
    }
}

inline void swizzleTileYToLinearSubTile(const unsigned char * __restrict__ tyTile,
                                        unsigned char * __restrict__ linTile, U64 linPitch,
                                        U32 x0, U32 x1, U32 y0, U32 rowCount) {
    if (x0 == 0u && x1 == 128u && y0 == 0u && rowCount == 32u) {
        swizzleTileYToLinearFullTile(tyTile, linTile, linPitch);
        return;
    }
    if (x0 == 0u && x1 == 128u) {
        for (U32 half = 0; half < 2u; ++half) {
            const unsigned char * __restrict__ src = tyTile + (U64(half) << 11) + (U64(y0) << 4);
            unsigned char * __restrict__ dst = linTile + (U64(half) << 6);
            for (U32 ly = 0; ly < rowCount; ++ly) {
                tileYCopy16(dst + 0u,  src + 0u);
                tileYCopy16(dst + 16u, src + 512u);
                tileYCopy16(dst + 32u, src + 1024u);
                tileYCopy16(dst + 48u, src + 1536u);
                src += 16u;
                dst += linPitch;
            }
        }
        return;
    }
    U32 bx = x0;
    while (bx < x1) {
        const U32 col = bx >> 4;
        const U32 inOw = bx & 15u;
        const U32 remOw = 16u - inOw;
        const U32 rem = x1 - bx;
        const U32 chunk = (remOw < rem) ? remOw : rem;
        const unsigned char * __restrict__ src = tyTile + (U64(col) << 9) + (U64(y0) << 4) + inOw;
        unsigned char * __restrict__ dst = linTile + (bx - x0);
        if (chunk == 16u) {
            for (U32 ly = 0; ly < rowCount; ++ly) {
                tileYCopy16(dst, src);
                src += 16u;
                dst += linPitch;
            }
        } else {
            for (U32 ly = 0; ly < rowCount; ++ly) {
                tileYCopySmall(dst, src, chunk);
                src += 16u;
                dst += linPitch;
            }
        }
        bx += chunk;
    }
}

inline void downsampleLinearRow(const unsigned char * __restrict__ srcRow, U32 srcW, U32 ds, U32 tbpp,
                                unsigned char * __restrict__ dstRow, U32 dstW) {
    const U32 maxIn = (srcW - 1u) / ds + 1u;
    const U32 fastW = (maxIn < dstW) ? maxIn : dstW;
    const U64 step = U64(ds) * tbpp;
    const unsigned char * __restrict__ s = srcRow;
    unsigned char * __restrict__ d = dstRow;
    switch (tbpp) {
        case 1u:
            for (U32 x = 0; x < fastW; ++x) { *d++ = *s; s += step; }
            if (fastW < dstW) {
                const unsigned char last = srcRow[srcW - 1u];
                for (U32 x = fastW; x < dstW; ++x) *d++ = last;
            }
            return;
        case 2u:
            for (U32 x = 0; x < fastW; ++x) {
                unsigned short v; __builtin_memcpy(&v, s, 2u); __builtin_memcpy(d, &v, 2u);
                s += step; d += 2u;
            }
            if (fastW < dstW) {
                unsigned short last; __builtin_memcpy(&last, srcRow + U64(srcW - 1u) * 2u, 2u);
                for (U32 x = fastW; x < dstW; ++x) { __builtin_memcpy(d, &last, 2u); d += 2u; }
            }
            return;
        case 4u: {
            U32 x = 0;
            for (; x + 1u < fastW; x += 2u) {
                U32 p[2];
                __builtin_memcpy(&p[0], s, 4u);
                __builtin_memcpy(&p[1], s + step, 4u);
                __builtin_memcpy(d, p, 8u);
                s += step * 2u;
                d += 8u;
            }
            if (x < fastW) {
                U32 p0; __builtin_memcpy(&p0, s, 4u); __builtin_memcpy(d, &p0, 4u);
                d += 4u;
            }
            if (fastW < dstW) {
                U32 last; __builtin_memcpy(&last, srcRow + U64(srcW - 1u) * 4u, 4u);
                for (U32 cx = fastW; cx < dstW; ++cx) { __builtin_memcpy(d, &last, 4u); d += 4u; }
            }
            return;
        }
        case 8u:
            for (U32 x = 0; x < fastW; ++x) {
                U64 v; __builtin_memcpy(&v, s, 8u); __builtin_memcpy(d, &v, 8u);
                s += step; d += 8u;
            }
            if (fastW < dstW) {
                U64 last; __builtin_memcpy(&last, srcRow + U64(srcW - 1u) * 8u, 8u);
                for (U32 cx = fastW; cx < dstW; ++cx) { __builtin_memcpy(d, &last, 8u); d += 8u; }
            }
            return;
        case 16u:
            for (U32 x = 0; x < fastW; ++x) {
                tileYCopy16(d, s);
                s += step; d += 16u;
            }
            if (fastW < dstW) {
                const unsigned char *last = srcRow + U64(srcW - 1u) * 16u;
                for (U32 cx = fastW; cx < dstW; ++cx) { tileYCopy16(d, last); d += 16u; }
            }
            return;
        default:
            for (U32 x = 0; x < fastW; ++x) {
                __builtin_memcpy(d, s, tbpp);
                s += step; d += tbpp;
            }
            if (fastW < dstW) {
                const unsigned char *last = srcRow + U64(srcW - 1u) * tbpp;
                for (U32 cx = fastW; cx < dstW; ++cx) { __builtin_memcpy(d, last, tbpp); d += tbpp; }
            }
            return;
    }
}

template<U32 Bpp>
inline void downsampleTileYChunkBpp(const unsigned char * __restrict__ chunkBase,
                                    U32 txStart, U32 cnt,
                                    U32 srcW, U32 srcH, U32 ds,
                                    unsigned char * __restrict__ out, U32 dstPitch,
                                    U32 dstW, U32 ty, U32 tyEnd) {
    const U32 minBx = txStart << 7;
    const U32 maxBx = (txStart + cnt) << 7;
    const U64 stepBytes = U64(ds) * Bpp;
    const U32 maxInW = (srcW - 1u) / ds + 1u;
    const U32 fastW = (maxInW < dstW) ? maxInW : dstW;
    const U32 maxInH = (srcH - 1u) / ds + 1u;
    const U32 fastEnd = (tyEnd < maxInH) ? tyEnd : ((ty < maxInH) ? maxInH : ty);
    const U32 fastRows = (fastEnd > ty) ? (fastEnd - ty) : 0u;
    const U32 clampRows = tyEnd - ((fastEnd > ty) ? fastEnd : ty);
    const U32 startInTileRow = fastRows ? (U32(U64(ty) * ds) & 31u) : 0u;
    const U64 srcRowStep = U64(ds) << 4;
    const U64 dstRowStep = dstPitch;
    const U64 clampInTileRowOff = U64((srcH - 1u) & 31u) << 4;

    const U64 rawBegin = minBx ? ((U64(minBx) + stepBytes - 1u) / stepBytes) : 0ULL;
    const U64 rawLimit = (U64(maxBx) + stepBytes - 1u) / stepBytes;
    const U32 txpBegin = (rawBegin < fastW) ? U32(rawBegin) : fastW;
    const U32 txpLimit = (rawLimit < fastW) ? U32(rawLimit) : fastW;

    unsigned char * __restrict__ outBand = out + U64(ty) * dstRowStep;
    U32 txpLoopBegin = txpBegin;
    if constexpr (Bpp == 4u) {
        if (ds == 2u && txpLimit > txpBegin) {
            const U32 fullTileCnt = (txpLimit - txpBegin) >> 4;
            for (U32 t = 0; t < fullTileCnt; ++t) {
                const unsigned char * __restrict__ tilePtr = chunkBase + (U64(t) << 12);
                U64 dstOff = U64(txStart + t) << 6;
                if (fastRows) {
                    U64 srcOff = U64(startInTileRow) << 4;
                    for (U32 r = 0; r < fastRows; ++r) {
                        const unsigned char * __restrict__ s = tilePtr + srcOff;
                        unsigned char * __restrict__ d = outBand + dstOff;
                        U32 p[2];
                        __builtin_memcpy(&p[0], s + 0u,    4u); __builtin_memcpy(&p[1], s + 8u,    4u); __builtin_memcpy(d + 0u,  p, 8u);
                        __builtin_memcpy(&p[0], s + 512u,  4u); __builtin_memcpy(&p[1], s + 520u,  4u); __builtin_memcpy(d + 8u,  p, 8u);
                        __builtin_memcpy(&p[0], s + 1024u, 4u); __builtin_memcpy(&p[1], s + 1032u, 4u); __builtin_memcpy(d + 16u, p, 8u);
                        __builtin_memcpy(&p[0], s + 1536u, 4u); __builtin_memcpy(&p[1], s + 1544u, 4u); __builtin_memcpy(d + 24u, p, 8u);
                        __builtin_memcpy(&p[0], s + 2048u, 4u); __builtin_memcpy(&p[1], s + 2056u, 4u); __builtin_memcpy(d + 32u, p, 8u);
                        __builtin_memcpy(&p[0], s + 2560u, 4u); __builtin_memcpy(&p[1], s + 2568u, 4u); __builtin_memcpy(d + 40u, p, 8u);
                        __builtin_memcpy(&p[0], s + 3072u, 4u); __builtin_memcpy(&p[1], s + 3080u, 4u); __builtin_memcpy(d + 48u, p, 8u);
                        __builtin_memcpy(&p[0], s + 3584u, 4u); __builtin_memcpy(&p[1], s + 3592u, 4u); __builtin_memcpy(d + 56u, p, 8u);
                        srcOff += 32u;
                        dstOff += dstRowStep;
                    }
                }
                if (clampRows) {
                    const unsigned char * __restrict__ s = tilePtr + clampInTileRowOff;
                    unsigned char rowBuf[64];
                    for (U32 col = 0; col < 8u; ++col) {
                        const unsigned char * __restrict__ cs = s + (U64(col) << 9);
                        U32 p[2];
                        __builtin_memcpy(&p[0], cs, 4u);
                        __builtin_memcpy(&p[1], cs + 8u, 4u);
                        __builtin_memcpy(rowBuf + (U64(col) << 3), p, 8u);
                    }
                    for (U32 r = 0; r < clampRows; ++r) {
                        unsigned char * __restrict__ d = outBand + dstOff;
                        tileYCopy16(d + 0u,  rowBuf + 0u);
                        tileYCopy16(d + 16u, rowBuf + 16u);
                        tileYCopy16(d + 32u, rowBuf + 32u);
                        tileYCopy16(d + 48u, rowBuf + 48u);
                        dstOff += dstRowStep;
                    }
                }
            }
            txpLoopBegin += fullTileCnt << 4;
        }
    }
    for (U32 txp = txpLoopBegin; txp < txpLimit; ++txp) {
        const U32 bx = U32(U64(txp) * stepBytes);
        const U32 localTile = (bx - minBx) >> 7;
        const U32 inTileCol = (bx >> 4) & 7u;
        const unsigned char * __restrict__ colBase =
            chunkBase + (U64(localTile) << 12) + (U64(inTileCol) << 9) + (bx & 15u);
        U64 dstOff = U64(txp) * Bpp;
        if (fastRows) {
            U64 srcOff = U64(startInTileRow) << 4;
            for (U32 r = 0; r < fastRows; ++r) {
                tileYCopyPixel<Bpp>(outBand + dstOff, colBase + srcOff);
                srcOff += srcRowStep;
                dstOff += dstRowStep;
            }
        }
        if (clampRows) {
            const unsigned char * __restrict__ sClamp = colBase + clampInTileRowOff;
            for (U32 r = 0; r < clampRows; ++r) {
                tileYCopyPixel<Bpp>(outBand + dstOff, sClamp);
                dstOff += dstRowStep;
            }
        }
    }
    if (fastW < dstW) {
        const U32 bxLast = (srcW - 1u) * Bpp;
        if (bxLast >= minBx && bxLast < maxBx) {
            const U32 localTile = (bxLast - minBx) >> 7;
            const U32 inTileCol = (bxLast >> 4) & 7u;
            const unsigned char * __restrict__ colBase =
                chunkBase + (U64(localTile) << 12) + (U64(inTileCol) << 9) + (bxLast & 15u);
            for (U32 oy = ty; oy < tyEnd; ++oy) {
                const U32 sy = (U64(oy) * ds < srcH) ? U32(U64(oy) * ds) : (srcH - 1u);
                const unsigned char * __restrict__ s = colBase + (U64(sy & 31u) << 4);
                unsigned char * __restrict__ d = out + U64(oy) * dstRowStep + U64(fastW) * Bpp;
                for (U32 txp = fastW; txp < dstW; ++txp) {
                    tileYCopyPixel<Bpp>(d, s);
                    d += Bpp;
                }
            }
        }
    }
}

inline void copyLinearToTileY(const unsigned char *lin, U32 linPitch,
                              unsigned char *ty, U32 tyPitch, U32 width, U32 height, U32 bpp) {
    const U32 rowBytes = width * bpp;
    if (!rowBytes || !height) return;
    const U32 fullTiles = rowBytes >> 7;
    const U32 remX = rowBytes & 127u;
    const U32 fullBands = height >> 5;
    const U32 remH = height & 31u;
    const U64 bandStride = U64(tyPitch >> 7) << 12;
    const U64 lp = linPitch;
    for (U32 tyBand = 0; tyBand < fullBands; ++tyBand) {
        const unsigned char *linBand = lin + (U64(tyBand) << 5) * lp;
        unsigned char *tyBandPtr = ty + U64(tyBand) * bandStride;
        for (U32 tx = 0; tx < fullTiles; ++tx) {
            swizzleLinearToTileYFullTile(linBand + (U64(tx) << 7), lp, tyBandPtr + (U64(tx) << 12));
        }
        if (remX) {
            swizzleLinearToTileYPartialTile(linBand + (U64(fullTiles) << 7), lp,
                                            tyBandPtr + (U64(fullTiles) << 12), remX, 32u);
        }
    }
    if (remH) {
        const unsigned char *linBand = lin + (U64(fullBands) << 5) * lp;
        unsigned char *tyBandPtr = ty + U64(fullBands) * bandStride;
        for (U32 tx = 0; tx < fullTiles; ++tx) {
            swizzleLinearToTileYPartialTile(linBand + (U64(tx) << 7), lp,
                                            tyBandPtr + (U64(tx) << 12), 128u, remH);
        }
        if (remX) {
            swizzleLinearToTileYPartialTile(linBand + (U64(fullTiles) << 7), lp,
                                            tyBandPtr + (U64(fullTiles) << 12), remX, remH);
        }
    }
}

inline void copyTileYToLinear(const unsigned char *ty, U32 tyPitch,
                              unsigned char *lin, U32 linPitch, U32 width, U32 height, U32 bpp) {
    const U32 rowBytes = width * bpp;
    if (!rowBytes || !height) return;
    const U32 fullTiles = rowBytes >> 7;
    const U32 remX = rowBytes & 127u;
    const U32 fullBands = height >> 5;
    const U32 remH = height & 31u;
    const U64 bandStride = U64(tyPitch >> 7) << 12;
    const U64 lp = linPitch;
    for (U32 tyBand = 0; tyBand < fullBands; ++tyBand) {
        const unsigned char *tyBandPtr = ty + U64(tyBand) * bandStride;
        unsigned char *linBand = lin + (U64(tyBand) << 5) * lp;
        for (U32 tx = 0; tx < fullTiles; ++tx) {
            swizzleTileYToLinearFullTile(tyBandPtr + (U64(tx) << 12), linBand + (U64(tx) << 7), lp);
        }
        if (remX) {
            swizzleTileYToLinearPartialTile(tyBandPtr + (U64(fullTiles) << 12),
                                            linBand + (U64(fullTiles) << 7), lp, remX, 32u);
        }
    }
    if (remH) {
        const unsigned char *tyBandPtr = ty + U64(fullBands) * bandStride;
        unsigned char *linBand = lin + (U64(fullBands) << 5) * lp;
        for (U32 tx = 0; tx < fullTiles; ++tx) {
            swizzleTileYToLinearPartialTile(tyBandPtr + (U64(tx) << 12),
                                            linBand + (U64(tx) << 7), lp, 128u, remH);
        }
        if (remX) {
            swizzleTileYToLinearPartialTile(tyBandPtr + (U64(fullTiles) << 12),
                                            linBand + (U64(fullTiles) << 7), lp, remX, remH);
        }
    }
}

template<class Mapping> struct Storage {
    struct Buffer {
        Mapping map;
        unsigned char *externalData;
        U64 gpuVA;
        U32 gpuSpan;
        U32 length;
        U32 surfaceBytes;
        U32 width, height, pitch, bpp, genFormat;
        U32 mips, depth;
        U32 purgeable;
        bool transferable;
        bool isDriverBuffer;
        bool isIOSurface;
        bool isTileY;
        bool isExternal;
    };
    Buffer buffers[MaxResources];
    Mapping lists[MaxCommandPages];
    U32 bufferCount, listCount, used;
    U64 nextVA;
    bool vaWrapped;

    U32 findBufferSlot() const {
        if (bufferCount<MaxResources) return bufferCount;
        for (U32 i=0;i<MaxResources;++i)
            if (!buffers[i].map.region.cpu) return i;
        return MaxResources;
    }
    U32 findListSlot() const {
        if (listCount<MaxCommandPages) return listCount;
        for (U32 i=0;i<MaxCommandPages;++i)
            if (!lists[i].region.cpu) return i;
        return MaxCommandPages;
    }
    bool allocVA(U32 span, U64 &outVa) {
        if (!span || span>PoolBytes) return false;
        const U64 first=ScratchVA+Page, endLimit=ScratchVA+ClientVaBytes;
        if (!vaWrapped) {
            if (nextVA<=ClientVaBytes-Page && span<=ClientVaBytes-Page-nextVA) {
                outVa=first+nextVA;
                nextVA+=span;
                return true;
            }
            vaWrapped=true;
            nextVA=0;
        }
        // After the first wraparound every address may belong to a live buffer, so each candidate is
        // checked: from the last allocation to the end, then once more from the start.
        U64 cand=first+nextVA;
        for (U32 pass=0;pass<2u;) {
            bool clash=false;
            for (U32 i=0;i<bufferCount && cand<=endLimit && span<=endLimit-cand;++i) {
                const auto &b=buffers[i];
                if (!b.map.region.cpu || !b.gpuVA || !b.gpuSpan) continue;
                if (cand<b.gpuVA+b.gpuSpan && b.gpuVA<cand+span) {
                    cand=(b.gpuVA+b.gpuSpan+Page-1)&~U64(Page-1);
                    clash=true;
                }
            }
            if (cand>endLimit || span>endLimit-cand) { cand=first; ++pass; continue; }
            if (!clash) {
                outVa=cand;
                nextVA=(cand-first)+span;
                return true;
            }
        }
        return false;
    }

    void reset() {
        for (U32 i=0;i<bufferCount;++i) {
            buffers[i].map.close();
            buffers[i].externalData=nullptr;
            buffers[i].gpuVA=0;
            buffers[i].gpuSpan=0;
            buffers[i].length=0;
            buffers[i].purgeable=0;
            buffers[i].transferable=false;
            buffers[i].isDriverBuffer=false;
            buffers[i].isIOSurface=false;
            buffers[i].isTileY=false;
            buffers[i].isExternal=false;
        }
        for (U32 i=0;i<listCount;++i) lists[i].close();
        bufferCount=listCount=used=0;
        nextVA=0;
        vaWrapped=false;
    }
    U64 vaOf(U32 id) const {
        if (!id || id>bufferCount || !buffers[id-1].map.region.cpu) return 0;
        return buffers[id-1].gpuVA;
    }
    U32 sizeOf(U32 id) const {
        if (!id || id>bufferCount) return 0;
        const auto &b=buffers[id-1];
        return b.transferable && b.map.region.cpu ? b.length : 0;
    }
    ResourceMeta metaOf(U32 id) const {
        if (!id || id>bufferCount) return {};
        const auto &b=buffers[id-1];
        if (!b.transferable || !b.map.region.cpu) return {};
        return {b.length,b.width,b.height,b.pitch,b.bpp,b.genFormat,true,b.isIOSurface,b.isTileY,b.mips,b.depth,0u,b.surfaceBytes};
    }
    bool isExternal(U32 id) const {
        if (!id || id>bufferCount) return false;
        const auto &b=buffers[id-1];
        return b.transferable && b.map.region.cpu && b.isExternal;
    }
    bool transferLayer(U32 id,U32 offset,unsigned char *arena,U32 capacity,bool store) const {
        return !isExternal(id) && transferTileLayer(metaOf(id),offset,bytesOf(id),arena,capacity,store);
    }
    unsigned char *bytesOf(U32 id) const {
        if (!sizeOf(id)) return nullptr;
        const auto &b=buffers[id-1];
        if (b.isExternal) return b.externalData;
        return b.map.region.cpu+Page;
    }
    bool readRows(U32 id, U64 baseOff, U32 srcPitch, void *dst, U32 dstPitch, U32 rowBytes, U32 rows,
                  bool allowRaw=false) const {
        if (!rows || !rowBytes) return true;
        if (!id || id>bufferCount || !dst || dstPitch<rowBytes || srcPitch<rowBytes) return false;
        const auto &b=buffers[id-1];
        if ((!b.transferable && !(allowRaw && b.isDriverBuffer)) || !b.map.region.cpu) return false;
        const U64 needed=U64(rows-1u)*srcPitch+rowBytes;
        if (baseOff>b.length || needed>b.length-baseOff) return false;
        auto *out=static_cast<unsigned char *>(dst);
        if (b.isExternal && !b.externalData)
            return b.map.readExternalRows(baseOff,srcPitch,out,dstPitch,rowBytes,rows);
        const auto *base=b.isExternal ? b.externalData : (b.map.region.cpu+Page);
        if (!base) return false;
        if (rows==1u || (srcPitch==rowBytes && dstPitch==rowBytes)) {
            __builtin_memcpy(out,base+baseOff,U64(rowBytes)*rows);
            return true;
        }
        for (U32 y=0;y<rows;++y)
            __builtin_memcpy(out+U64(y)*dstPitch,base+baseOff+U64(y)*srcPitch,rowBytes);
        return true;
    }
    bool writeRows(U32 id, U64 baseOff, U32 dstPitch, const void *src, U32 srcPitch, U32 rowBytes, U32 rows,
                   bool allowRaw=false) const {
        if (!rows || !rowBytes) return true;
        if (!id || id>bufferCount || !src || srcPitch<rowBytes || dstPitch<rowBytes) return false;
        const auto &b=buffers[id-1];
        if ((!b.transferable && !(allowRaw && b.isDriverBuffer)) || !b.map.region.cpu) return false;
        const U64 needed=U64(rows-1u)*dstPitch+rowBytes;
        if (baseOff>b.length || needed>b.length-baseOff) return false;
        const auto *in=static_cast<const unsigned char *>(src);
        if (b.isExternal && !b.externalData)
            return b.map.writeExternalRows(baseOff,dstPitch,in,srcPitch,rowBytes,rows);
        auto *base=b.isExternal ? b.externalData : (b.map.region.cpu+Page);
        if (!base) return false;
        if (rows==1u || (srcPitch==rowBytes && dstPitch==rowBytes)) {
            __builtin_memcpy(base+baseOff,in,U64(rowBytes)*rows);
            return true;
        }
        for (U32 y=0;y<rows;++y)
            __builtin_memcpy(base+baseOff+U64(y)*dstPitch,in+U64(y)*srcPitch,rowBytes);
        return true;
    }
    bool readData(U32 id, U64 offset, void *dst, U32 len, bool allowRaw=false) const {
        return readRows(id,offset,len,dst,len,len,1u,allowRaw);
    }
    bool writeData(U32 id, U64 offset, const void *src, U32 len, bool allowRaw=false) const {
        return writeRows(id,offset,len,src,len,len,1u,allowRaw);
    }
    bool readDownsampledRows(U32 id, U64 baseOff, U32 srcPitch, U32 srcW, U32 srcH, U32 ds, U32 tbpp,
                             void *dst, U32 dstPitch, U32 dstW, U32 dstH,
                             unsigned char *rowScratch, U32 scratchCap, bool allowRaw=false) const {
        if (!id || id>bufferCount || !dst || !ds || !tbpp || !srcW || !srcH || !dstW || !dstH) return false;
        const auto &b=buffers[id-1];
        if ((!b.transferable && !(allowRaw && b.isDriverBuffer)) || !b.map.region.cpu || b.isTileY) return false;
        const U32 srcRowBytes=srcW*tbpp;
        const U64 needed=U64(srcH-1u)*srcPitch+srcRowBytes;
        if (baseOff>b.length || needed>b.length-baseOff) return false;
        auto *out=static_cast<unsigned char *>(dst);
        if (b.isExternal && !b.externalData) {
            if (!rowScratch || srcRowBytes>scratchCap) return false;
            return b.map.readExternalDownsampled(baseOff,srcPitch,srcW,srcH,ds,tbpp,
                                                 out,dstPitch,dstW,dstH,rowScratch);
        }
        const auto *tx=b.isExternal ? b.externalData : (b.map.region.cpu+Page);
        if (!tx) return false;
        tx+=baseOff;
        for (U32 ty=0;ty<dstH;++ty) {
            const U32 sy=(U64(ty)*ds<srcH) ? U32(U64(ty)*ds) : (srcH-1u);
            downsampleLinearRow(tx+U64(sy)*srcPitch,srcW,ds,tbpp,out+U64(ty)*dstPitch,dstW);
        }
        return true;
    }
    // Zero-surfaceKernelMap TileY <-> Linear helpers (fast pointer path for IOBufferMemoryDescriptor,
    // multi-band batched 4 KiB-tile streamed readData/writeData path for external IOSurface/UserPtr descriptors).
    bool readTileYToLinear(U32 id, U64 baseOff, U32 tyPitch, void *dst, U32 dstPitch,
                           U32 width, U32 height, U32 bpp,
                           unsigned char *scratch, U32 scratchCap, bool allowRaw=false) const {
        if (!width || !height || !bpp) return true;
        if (!id || id>bufferCount || !dst || !tyPitch || (tyPitch & 127u) ||
            U64(width)*bpp>tyPitch || U64(width)*bpp>dstPitch) return false;
        const auto &b=buffers[id-1];
        if ((!b.transferable && !(allowRaw && b.isDriverBuffer)) || !b.map.region.cpu) return false;
        const U32 tilesPerRow=tyPitch>>7;
        const U32 usedTiles=U32((U64(width)*bpp+127u)>>7);
        const U32 bands=1u+((height-1u)>>5);
        const U64 bandStride=U64(tilesPerRow)<<12;
        const U64 needed=(bands ? U64(bands-1u)*bandStride : 0u)+U64(usedTiles)*4096u;
        if (baseOff>b.length || needed>b.length-baseOff) return false;
        auto *out=static_cast<unsigned char *>(dst);
        if (!b.isExternal || b.externalData) {
            const auto *tx=(b.isExternal ? b.externalData : (b.map.region.cpu+Page))+baseOff;
            copyTileYToLinear(tx,tyPitch,out,dstPitch,width,height,bpp);
            return true;
        }
        if (!scratch || scratchCap<4096u) return false;
        const U32 rowBytes=width*bpp;
        const U32 maxTiles=scratchCap>>12;
        const U32 totalBands=bands;
        const U64 dp=dstPitch;
        if (tilesPerRow<=maxTiles) {
            const U32 maxBands=maxTiles/tilesPerRow;
            for (U32 tyBand=0;tyBand<totalBands;tyBand+=maxBands) {
                const U32 nb=(totalBands-tyBand<maxBands) ? (totalBands-tyBand) : maxBands;
                const U32 readTiles=(nb-1u)*tilesPerRow+usedTiles;
                if (!readData(id,baseOff+U64(tyBand)*bandStride,scratch,readTiles*4096u,allowRaw))
                    return false;
                for (U32 bIdx=0;bIdx<nb;++bIdx) {
                    const U32 yStart=(tyBand+bIdx)<<5;
                    const U32 rows=(height-yStart<32u) ? (height-yStart) : 32u;
                    const unsigned char *bandScratch=scratch+U64(bIdx)*bandStride;
                    unsigned char *linBand=out+U64(yStart)*dp;
                    for (U32 t=0;t<usedTiles;++t) {
                        const U32 tileX=t<<7;
                        const U32 tileBytes=(rowBytes-tileX<128u) ? (rowBytes-tileX) : 128u;
                        if (rows==32u && tileBytes==128u)
                            swizzleTileYToLinearFullTile(bandScratch+(U64(t)<<12),linBand+tileX,dp);
                        else
                            swizzleTileYToLinearPartialTile(bandScratch+(U64(t)<<12),linBand+tileX,dp,tileBytes,rows);
                    }
                }
            }
            return true;
        }
        for (U32 tyBand=0;tyBand<totalBands;++tyBand) {
            const U32 yStart=tyBand<<5;
            const U32 rows=(height-yStart<32u) ? (height-yStart) : 32u;
            const U64 bandBase=baseOff+U64(tyBand)*bandStride;
            unsigned char *linBand=out+U64(yStart)*dp;
            for (U32 txStart=0;txStart<usedTiles;txStart+=maxTiles) {
                const U32 cnt=(usedTiles-txStart<maxTiles) ? (usedTiles-txStart) : maxTiles;
                if (!readData(id,bandBase+(U64(txStart)<<12),scratch,cnt*4096u,allowRaw)) return false;
                for (U32 t=0;t<cnt;++t) {
                    const U32 tileX=(txStart+t)<<7;
                    const U32 tileBytes=(rowBytes-tileX<128u) ? (rowBytes-tileX) : 128u;
                    if (rows==32u && tileBytes==128u)
                        swizzleTileYToLinearFullTile(scratch+(U64(t)<<12),linBand+tileX,dp);
                    else
                        swizzleTileYToLinearPartialTile(scratch+(U64(t)<<12),linBand+tileX,dp,tileBytes,rows);
                }
            }
        }
        return true;
    }
    bool readTileYDownsampled(U32 id, U64 baseOff, U32 tyPitch, U32 srcW, U32 srcH, U32 ds, U32 tbpp,
                              void *dst, U32 dstPitch, U32 dstW, U32 dstH,
                              unsigned char *scratch, U32 scratchCap, bool allowRaw=false) const {
        if (!id || id>bufferCount || !dst || !ds || !tbpp || tbpp>16u || (16u%tbpp)!=0u ||
            !srcW || !srcH || !dstW || !dstH || !tyPitch || (tyPitch & 127u) ||
            U64(srcW)*tbpp>tyPitch || U64(dstW)*tbpp>dstPitch) return false;
        const auto &b=buffers[id-1];
        if ((!b.transferable && !(allowRaw && b.isDriverBuffer)) || !b.map.region.cpu) return false;
        const U32 tilesPerRow=tyPitch>>7;
        const U32 usedTiles=U32((U64(srcW)*tbpp+127u)>>7);
        const U32 bands=1u+((srcH-1u)>>5);
        const U64 bandStride=U64(tilesPerRow)<<12;
        const U64 needed=(bands ? U64(bands-1u)*bandStride : 0u)+U64(usedTiles)*4096u;
        if (baseOff>b.length || needed>b.length-baseOff) return false;
        auto *out=static_cast<unsigned char *>(dst);
        auto dispatchChunk=[&](const unsigned char *chunkBase, U32 txStart, U32 cnt, U32 rTy, U32 rTyEnd) {
            switch (tbpp) {
                case 1u:  downsampleTileYChunkBpp<1u>(chunkBase,txStart,cnt,srcW,srcH,ds,out,dstPitch,dstW,rTy,rTyEnd); break;
                case 2u:  downsampleTileYChunkBpp<2u>(chunkBase,txStart,cnt,srcW,srcH,ds,out,dstPitch,dstW,rTy,rTyEnd); break;
                case 4u:  downsampleTileYChunkBpp<4u>(chunkBase,txStart,cnt,srcW,srcH,ds,out,dstPitch,dstW,rTy,rTyEnd); break;
                case 8u:  downsampleTileYChunkBpp<8u>(chunkBase,txStart,cnt,srcW,srcH,ds,out,dstPitch,dstW,rTy,rTyEnd); break;
                case 16u: downsampleTileYChunkBpp<16u>(chunkBase,txStart,cnt,srcW,srcH,ds,out,dstPitch,dstW,rTy,rTyEnd); break;
                default:  break;
            }
        };
        if (!b.isExternal || b.externalData) {
            const auto *tx=(b.isExternal ? b.externalData : (b.map.region.cpu+Page))+baseOff;
            for (U32 ty=0;ty<dstH; ) {
                const U32 sy0=(U64(ty)*ds<srcH) ? U32(U64(ty)*ds) : (srcH-1u);
                const U32 band=sy0>>5;
                U32 tyEnd=ty+1u;
                while (tyEnd<dstH) {
                    const U32 syn=(U64(tyEnd)*ds<srcH) ? U32(U64(tyEnd)*ds) : (srcH-1u);
                    if ((syn>>5)!=band) break;
                    ++tyEnd;
                }
                dispatchChunk(tx+U64(band)*bandStride,0u,usedTiles,ty,tyEnd);
                ty=tyEnd;
            }
            return true;
        }
        if (!scratch || scratchCap<4096u) return false;
        const U32 maxTiles=scratchCap>>12;
        const U32 maxBands=(tilesPerRow<=maxTiles) ? (maxTiles/tilesPerRow) : 0u;
        for (U32 ty=0;ty<dstH; ) {
            const U32 sy0=(U64(ty)*ds<srcH) ? U32(U64(ty)*ds) : (srcH-1u);
            const U32 band0=sy0>>5;
            if (maxBands>=2u && ds<=32u) {
                U32 tyBatchEnd=ty+1u;
                U32 lastBand=band0;
                while (tyBatchEnd<dstH) {
                    const U32 syn=(U64(tyBatchEnd)*ds<srcH) ? U32(U64(tyBatchEnd)*ds) : (srcH-1u);
                    const U32 bn=syn>>5;
                    if (bn-band0>=maxBands) break;
                    lastBand=bn;
                    ++tyBatchEnd;
                }
                const U32 spanBands=lastBand-band0+1u;
                const U32 readTiles=(spanBands-1u)*tilesPerRow+usedTiles;
                if (!readData(id,baseOff+U64(band0)*bandStride,scratch,readTiles*4096u,allowRaw))
                    return false;
                for (U32 curTy=ty;curTy<tyBatchEnd; ) {
                    const U32 csy=(U64(curTy)*ds<srcH) ? U32(U64(curTy)*ds) : (srcH-1u);
                    const U32 curBand=csy>>5;
                    U32 curTyEnd=curTy+1u;
                    while (curTyEnd<tyBatchEnd) {
                        const U32 nsy=(U64(curTyEnd)*ds<srcH) ? U32(U64(curTyEnd)*ds) : (srcH-1u);
                        if ((nsy>>5)!=curBand) break;
                        ++curTyEnd;
                    }
                    dispatchChunk(scratch+U64(curBand-band0)*bandStride,0u,usedTiles,curTy,curTyEnd);
                    curTy=curTyEnd;
                }
                ty=tyBatchEnd;
                continue;
            }
            U32 tyEnd=ty+1u;
            while (tyEnd<dstH) {
                const U32 syn=(U64(tyEnd)*ds<srcH) ? U32(U64(tyEnd)*ds) : (srcH-1u);
                if ((syn>>5)!=band0) break;
                ++tyEnd;
            }
            const U64 bandBase=baseOff+U64(band0)*bandStride;
            for (U32 txStart=0;txStart<usedTiles;txStart+=maxTiles) {
                const U32 cnt=(usedTiles-txStart<maxTiles) ? (usedTiles-txStart) : maxTiles;
                if (!readData(id,bandBase+(U64(txStart)<<12),scratch,cnt*4096u,allowRaw)) return false;
                dispatchChunk(scratch,txStart,cnt,ty,tyEnd);
            }
            ty=tyEnd;
        }
        return true;
    }
    bool writeLinearToTileY(U32 id, U64 baseOff, U32 tyPitch, const void *src, U32 srcPitch,
                            U32 width, U32 height, U32 bpp,
                            unsigned char *scratch, U32 scratchCap, bool allowRaw=false) const {
        if (!width || !height || !bpp) return true;
        if (!id || id>bufferCount || !src || !tyPitch || (tyPitch & 127u) ||
            U64(width)*bpp>tyPitch || U64(width)*bpp>srcPitch) return false;
        const auto &b=buffers[id-1];
        if ((!b.transferable && !(allowRaw && b.isDriverBuffer)) || !b.map.region.cpu) return false;
        const U32 alignedH=(height+31u)&~31u;
        const U64 needed=U64(alignedH)*tyPitch;
        if (baseOff>b.length || needed>b.length-baseOff) return false;
        const auto *in=static_cast<const unsigned char *>(src);
        if (!b.isExternal || b.externalData) {
            auto *ty=(b.isExternal ? b.externalData : (b.map.region.cpu+Page))+baseOff;
            copyLinearToTileY(in,srcPitch,ty,tyPitch,width,height,bpp);
            return true;
        }
        if (!scratch || scratchCap<4096u) return false;
        const U32 rowBytes=width*bpp;
        const U32 tilesPerRow=tyPitch>>7;
        const U32 usedTiles=(rowBytes+127u)>>7;
        const U32 maxTiles=scratchCap>>12;
        const U32 totalBands=alignedH>>5;
        const U64 bandStride=U64(tilesPerRow)<<12;
        const U64 sp=srcPitch;
        if (usedTiles==tilesPerRow && tilesPerRow<=maxTiles) {
            const U32 maxBands=maxTiles/tilesPerRow;
            for (U32 tyBand=0;tyBand<totalBands;tyBand+=maxBands) {
                const U32 nb=(totalBands-tyBand<maxBands) ? (totalBands-tyBand) : maxBands;
                for (U32 bIdx=0;bIdx<nb;++bIdx) {
                    const U32 yStart=(tyBand+bIdx)<<5;
                    const U32 rows=(height-yStart<32u) ? (height-yStart) : 32u;
                    const bool partialY=(rows<32u);
                    unsigned char *bandScratch=scratch+U64(bIdx)*bandStride;
                    const unsigned char *linBand=in+U64(yStart)*sp;
                    for (U32 t=0;t<usedTiles;++t) {
                        const U32 tileX=t<<7;
                        const U32 tileBytes=(rowBytes-tileX<128u) ? (rowBytes-tileX) : 128u;
                        unsigned char *tilePtr=bandScratch+(U64(t)<<12);
                        if (!partialY && tileBytes==128u) {
                            swizzleLinearToTileYFullTile(linBand+tileX,sp,tilePtr);
                        } else {
                            __builtin_memset(tilePtr,0,4096u);
                            swizzleLinearToTileYPartialTile(linBand+tileX,sp,tilePtr,tileBytes,rows);
                        }
                    }
                }
                if (!writeData(id,baseOff+U64(tyBand)*bandStride,scratch,nb*tilesPerRow*4096u,allowRaw))
                    return false;
            }
            return true;
        }
        for (U32 tyBand=0;tyBand<totalBands;++tyBand) {
            const U32 yStart=tyBand<<5;
            const U32 rows=(height-yStart<32u) ? (height-yStart) : 32u;
            const bool partialY=(rows<32u);
            const U64 bandBase=baseOff+U64(tyBand)*bandStride;
            const unsigned char *linBand=in+U64(yStart)*sp;
            for (U32 txStart=0;txStart<usedTiles;txStart+=maxTiles) {
                const U32 cnt=(usedTiles-txStart<maxTiles) ? (usedTiles-txStart) : maxTiles;
                for (U32 t=0;t<cnt;++t) {
                    const U32 tileX=(txStart+t)<<7;
                    const U32 tileBytes=(rowBytes-tileX<128u) ? (rowBytes-tileX) : 128u;
                    unsigned char *tilePtr=scratch+(U64(t)<<12);
                    if (!partialY && tileBytes==128u) {
                        swizzleLinearToTileYFullTile(linBand+tileX,sp,tilePtr);
                    } else {
                        __builtin_memset(tilePtr,0,4096u);
                        swizzleLinearToTileYPartialTile(linBand+tileX,sp,tilePtr,tileBytes,rows);
                    }
                }
                if (!writeData(id,bandBase+(U64(txStart)<<12),scratch,cnt*4096u,allowRaw)) return false;
            }
        }
        return true;
    }
    bool readTileYRect(U32 id, U64 baseOff, U32 tyPitch, U32 srcByteX, U32 srcY,
                       void *dst, U32 dstPitch, U32 rowBytes, U32 rows,
                       unsigned char *scratch, U32 scratchCap, bool allowRaw=false) const {
        if (!rowBytes || !rows) return true;
        if (!id || id>bufferCount || !dst || !tyPitch || (tyPitch & 127u) || (baseOff & 4095u) ||
            dstPitch<rowBytes || srcByteX>tyPitch || rowBytes>tyPitch-srcByteX) return false;
        const auto &b=buffers[id-1];
        if ((!b.transferable && !(allowRaw && b.isDriverBuffer)) || !b.map.region.cpu) return false;
        const U32 endY=srcY+rows;
        if (endY<srcY) return false;
        const U64 needed=U64((endY-1u)>>5)*(U64(tyPitch)<<5)+U64(((srcByteX+rowBytes-1u)>>7)+1u)*4096u;
        if (baseOff>b.length || needed>b.length-baseOff) return false;
        auto *out=static_cast<unsigned char *>(dst);
        const U32 endByteX=srcByteX+rowBytes;
        const U32 tilesPerRow=tyPitch>>7;
        const U64 bandStride=U64(tilesPerRow)<<12;
        const U32 txFirst=srcByteX>>7;
        const U32 txLast=(endByteX-1u)>>7;
        const U32 bandFirst=srcY>>5;
        const U32 bandLast=(endY-1u)>>5;
        const U64 dp=dstPitch;
        if (!b.isExternal || b.externalData) {
            const auto *tx=(b.isExternal ? b.externalData : (b.map.region.cpu+Page))+baseOff;
            for (U32 tyBand=bandFirst;tyBand<=bandLast;++tyBand) {
                const U32 bandY0=tyBand<<5, bandY1=bandY0+32u;
                const U32 yStart=(srcY>bandY0) ? srcY : bandY0;
                const U32 yEnd=(endY<bandY1) ? endY : bandY1;
                const U32 rowCount=yEnd-yStart;
                const U32 y0InTile=yStart-bandY0;
                const unsigned char *bandPtr=tx+U64(tyBand)*bandStride;
                unsigned char *dstBand=out+U64(yStart-srcY)*dp;
                for (U32 tileIdx=txFirst;tileIdx<=txLast;++tileIdx) {
                    const U32 tileX=tileIdx<<7;
                    const U32 x0=(srcByteX>tileX) ? srcByteX : tileX;
                    const U32 x1=(endByteX<tileX+128u) ? endByteX : (tileX+128u);
                    swizzleTileYToLinearSubTile(bandPtr+(U64(tileIdx)<<12),dstBand+(x0-srcByteX),dp,
                                                x0-tileX,x1-tileX,y0InTile,rowCount);
                }
            }
            return true;
        }
        if (!scratch || scratchCap<4096u) return false;
        const U32 usedTiles=txLast-txFirst+1u;
        const U32 maxTiles=scratchCap>>12;
        const U32 maxBands=(tilesPerRow<=maxTiles) ? (maxTiles/tilesPerRow) : 0u;
        if (maxBands>=2u && bandLast>bandFirst && tilesPerRow<=usedTiles*2u) {
            for (U32 tyBand=bandFirst;tyBand<=bandLast;tyBand+=maxBands) {
                const U32 remBands=bandLast-tyBand+1u;
                const U32 nb=(remBands<maxBands) ? remBands : maxBands;
                const U32 readTiles=(nb-1u)*tilesPerRow+usedTiles;
                const U64 readBase=baseOff+U64(tyBand)*bandStride+(U64(txFirst)<<12);
                if (!readData(id,readBase,scratch,readTiles*4096u,allowRaw)) return false;
                for (U32 bIdx=0;bIdx<nb;++bIdx) {
                    const U32 curBand=tyBand+bIdx;
                    const U32 bandY0=curBand<<5, bandY1=bandY0+32u;
                    const U32 yStart=(srcY>bandY0) ? srcY : bandY0;
                    const U32 yEnd=(endY<bandY1) ? endY : bandY1;
                    const U32 rowCount=yEnd-yStart;
                    const U32 y0InTile=yStart-bandY0;
                    const unsigned char *bandScratch=scratch+U64(bIdx)*bandStride;
                    unsigned char *dstBand=out+U64(yStart-srcY)*dp;
                    for (U32 t=0;t<usedTiles;++t) {
                        const U32 tileX=(txFirst+t)<<7;
                        const U32 x0=(srcByteX>tileX) ? srcByteX : tileX;
                        const U32 x1=(endByteX<tileX+128u) ? endByteX : (tileX+128u);
                        swizzleTileYToLinearSubTile(bandScratch+(U64(t)<<12),dstBand+(x0-srcByteX),dp,
                                                    x0-tileX,x1-tileX,y0InTile,rowCount);
                    }
                }
            }
            return true;
        }
        for (U32 tyBand=bandFirst;tyBand<=bandLast;++tyBand) {
            const U32 bandY0=tyBand<<5, bandY1=bandY0+32u;
            const U32 yStart=(srcY>bandY0) ? srcY : bandY0;
            const U32 yEnd=(endY<bandY1) ? endY : bandY1;
            const U32 rowCount=yEnd-yStart;
            const U32 y0InTile=yStart-bandY0;
            const U64 bandBase=baseOff+U64(tyBand)*bandStride;
            unsigned char *dstBand=out+U64(yStart-srcY)*dp;
            for (U32 tOff=0;tOff<usedTiles;tOff+=maxTiles) {
                const U32 cnt=(usedTiles-tOff<maxTiles) ? (usedTiles-tOff) : maxTiles;
                const U32 txBase=txFirst+tOff;
                if (!readData(id,bandBase+(U64(txBase)<<12),scratch,cnt*4096u,allowRaw)) return false;
                for (U32 t=0;t<cnt;++t) {
                    const U32 tileX=(txBase+t)<<7;
                    const U32 x0=(srcByteX>tileX) ? srcByteX : tileX;
                    const U32 x1=(endByteX<tileX+128u) ? endByteX : (tileX+128u);
                    swizzleTileYToLinearSubTile(scratch+(U64(t)<<12),dstBand+(x0-srcByteX),dp,
                                                x0-tileX,x1-tileX,y0InTile,rowCount);
                }
            }
        }
        return true;
    }
    bool writeTileYRect(U32 id, U64 baseOff, U32 tyPitch, U32 dstByteX, U32 dstY,
                        const void *src, U32 srcPitch, U32 rowBytes, U32 rows,
                        unsigned char *scratch, U32 scratchCap, bool allowRaw=false) const {
        if (!rowBytes || !rows) return true;
        if (!id || id>bufferCount || !src || !tyPitch || (tyPitch & 127u) || (baseOff & 4095u) ||
            srcPitch<rowBytes || dstByteX>tyPitch || rowBytes>tyPitch-dstByteX) return false;
        const auto &b=buffers[id-1];
        if ((!b.transferable && !(allowRaw && b.isDriverBuffer)) || !b.map.region.cpu) return false;
        const U32 endY=dstY+rows;
        if (endY<dstY) return false;
        const U32 endByteX=dstByteX+rowBytes;
        if (endByteX<dstByteX) return false;
        const U32 tilesPerRow=tyPitch>>7;
        const U32 txLast=(endByteX-1u)>>7;
        const U32 bandLast=(endY-1u)>>5;
        const U64 bandStride=U64(tilesPerRow)<<12;
        const U64 needed=U64(bandLast)*bandStride+U64(txLast+1u)*4096u;
        if (baseOff>b.length || needed>b.length-baseOff) return false;
        const auto *in=static_cast<const unsigned char *>(src);
        const U32 txFirst=dstByteX>>7;
        const U32 bandFirst=dstY>>5;
        const U64 sp=srcPitch;
        if (!b.isExternal || b.externalData) {
            auto *ty=(b.isExternal ? b.externalData : (b.map.region.cpu+Page))+baseOff;
            for (U32 tyBand=bandFirst;tyBand<=bandLast;++tyBand) {
                const U32 bandY0=tyBand<<5, bandY1=bandY0+32u;
                const U32 yStart=(dstY>bandY0) ? dstY : bandY0;
                const U32 yEnd=(endY<bandY1) ? endY : bandY1;
                const U32 rowCount=yEnd-yStart;
                const U32 y0InTile=yStart-bandY0;
                unsigned char *bandPtr=ty+U64(tyBand)*bandStride;
                const unsigned char *srcBand=in+U64(yStart-dstY)*sp;
                for (U32 tileIdx=txFirst;tileIdx<=txLast;++tileIdx) {
                    const U32 tileX=tileIdx<<7;
                    const U32 x0=(dstByteX>tileX) ? dstByteX : tileX;
                    const U32 x1=(endByteX<tileX+128u) ? endByteX : (tileX+128u);
                    swizzleLinearToTileYSubTile(srcBand+(x0-dstByteX),sp,bandPtr+(U64(tileIdx)<<12),
                                                x0-tileX,x1-tileX,y0InTile,rowCount);
                }
            }
            return true;
        }
        if (!scratch || scratchCap<4096u) return false;
        const U32 usedTiles=txLast-txFirst+1u;
        const U32 maxTiles=scratchCap>>12;
        const bool fullWidth=(dstByteX==0u && endByteX==tyPitch);
        const U32 maxBands=(fullWidth && tilesPerRow<=maxTiles) ? (maxTiles/tilesPerRow) : 0u;
        for (U32 tyBand=bandFirst;tyBand<=bandLast; ) {
            const U32 bandY0=tyBand<<5, bandY1=bandY0+32u;
            const U32 yStart=(dstY>bandY0) ? dstY : bandY0;
            const U32 yEnd=(endY<bandY1) ? endY : bandY1;
            const bool partialY=(yStart>bandY0 || yEnd<bandY1);
            if (maxBands>=2u && !partialY) {
                U32 nb=1u;
                while (nb<maxBands && tyBand+nb<=bandLast) {
                    const U32 nBandY1=((tyBand+nb)<<5)+32u;
                    if (endY<nBandY1) break;
                    ++nb;
                }
                for (U32 bIdx=0;bIdx<nb;++bIdx) {
                    const U32 curY0=(tyBand+bIdx)<<5;
                    const unsigned char *srcBand=in+U64(curY0-dstY)*sp;
                    unsigned char *bandScratch=scratch+U64(bIdx)*bandStride;
                    for (U32 t=0;t<tilesPerRow;++t) {
                        swizzleLinearToTileYFullTile(srcBand+(U64(t)<<7),sp,bandScratch+(U64(t)<<12));
                    }
                }
                if (!writeData(id,baseOff+U64(tyBand)*bandStride,scratch,nb*tilesPerRow*4096u,allowRaw))
                    return false;
                tyBand+=nb;
                continue;
            }
            const U32 rowCount=yEnd-yStart;
            const U32 y0InTile=yStart-bandY0;
            const U64 bandBase=baseOff+U64(tyBand)*bandStride;
            const unsigned char *srcBand=in+U64(yStart-dstY)*sp;
            for (U32 tOff=0;tOff<usedTiles;tOff+=maxTiles) {
                const U32 cnt=(usedTiles-tOff<maxTiles) ? (usedTiles-tOff) : maxTiles;
                const U32 txBase=txFirst+tOff;
                const bool partialX=((txBase<<7)<dstByteX || ((txBase+cnt)<<7)>endByteX);
                const U64 chunkOff=bandBase+(U64(txBase)<<12);
                if ((partialY || partialX) && !readData(id,chunkOff,scratch,cnt*4096u,allowRaw)) return false;
                for (U32 t=0;t<cnt;++t) {
                    const U32 tileX=(txBase+t)<<7;
                    const U32 x0=(dstByteX>tileX) ? dstByteX : tileX;
                    const U32 x1=(endByteX<tileX+128u) ? endByteX : (tileX+128u);
                    swizzleLinearToTileYSubTile(srcBand+(x0-dstByteX),sp,scratch+(U64(t)<<12),
                                                x0-tileX,x1-tileX,y0InTile,rowCount);
                }
                if (!writeData(id,chunkOff,scratch,cnt*4096u,allowRaw)) return false;
            }
            ++tyBand;
        }
        return true;
    }
    Result setPurgeable(U64 id, U64 newState, U64 &prevState) {
        if (!id || id>bufferCount || !buffers[id-1].map.region.cpu || newState<1u || newState>4u)
            return Result::Invalid;
        auto &b=buffers[id-1];
        prevState=b.purgeable ? b.purgeable : 2u;
        if (newState>=2u && newState<=4u) b.purgeable=U32(newState);
        return Result::Success;
    }
    // Read-only view of driver-internal linear buffers (batch & clear VB) for
    // strict render-pass clear inspection. Never usable as a write destination.
    const unsigned char *driverBytesOf(U32 id, U32 &outLength) const {
        outLength=0;
        if (!id || id>bufferCount) return nullptr;
        const auto &b=buffers[id-1];
        if (!b.isDriverBuffer || !b.map.region.cpu) return nullptr;
        outLength=b.length;
        return b.map.region.cpu+Page;
    }
    const Region *list(U32 id) const {
        if (!id || id>listCount || !lists[id-1].region.cpu) return nullptr;
        return &lists[id-1].region;
    }
    template<class Open>
    Result allocate(const void *in, U64 bytes, void *out, U64 outBytes, U64 trace, Open open) {
        ResourceRequest args={};
        if (!trace || !parseResource(in,bytes,args) || !out || outBytes!=sizeof(ResourceReply)) return Result::Invalid;
        const U32 length=(U32(args.length)+Page-1)&~U32(Page-1);
        const U32 total=length+Page;
        const U32 slot=findBufferSlot();
        if (slot>=MaxResources || total>TestBudget-used) return Result::Unavailable;
        U64 va=0;
        const U64 savedNext=nextVA;
        const bool savedWrap=vaWrapped;
        if (!allocVA(length,va)) return Result::Unavailable;
        auto &b=buffers[slot];
        if (!open(b.map,total)) { nextVA=savedNext; vaWrapped=savedWrap; return Result::Unavailable; }
        const auto &r=b.map.region;
        if (!r.cpu || !r.user || r.bytes!=total || r.user>~0ULL-total || (r.user&(Page-1))) {
            b.map.close();
            nextVA=savedNext;
            vaWrapped=savedWrap;
            return Result::Unavailable;
        }
        if (slot==bufferCount) ++bufferCount;
        initResource(r.cpu,slot+1u);
        b.externalData=nullptr;
        b.gpuVA=va;
        b.gpuSpan=length;
        b.length=U32(args.length);
        b.surfaceBytes=0;
        b.purgeable=2u;
        const U32 baseOpt=args.options&~OptionMask;
        const U32 fmtMip=readReqWord(in,0x80);
        // On Tahoe the low word at 0x80 stays 1 even for a multi-level
        // texture. The texture shape carries the level count in bits 15:8.
        const U32 texMips=(args.shape>>8)&0xffu, bpp=fmtMip>>16;
        const bool isBuf=(args.shape==BufferShape && bpp==0u);
        b.width=b.height=b.pitch=b.bpp=b.genFormat=0;
        b.mips=0; b.depth=0;
        b.transferable=isBuf && baseOpt==ApplicationBuffer;
        b.isDriverBuffer=isBuf && baseOpt==DriverStorage;
        b.isIOSurface=false;
        b.isTileY=false;
        b.isExternal=false;
        const U32 texDepth=readReqWord(in,0x0c);
        const U32 texFaces=args.shape&0xffu;
        if (!isBuf && (baseOpt==DriverStorage || (baseOpt==ApplicationBuffer && bpp==1u)) &&
            (texFaces==1u || texFaces==6u) && texDepth<=2048u && texMips>=1u) {
            const U32 w=readReqWord(in,8)&0xffffu, h=readReqWord(in,8)>>16;
            const U32 pitch=readReqWord(in,0x70);
            const U32 tileMode=readReqWord(in,0x84)>>16;
            const U32 tailPitch=readReqWord(in,0xe78);
            const U32 genFmt=readReqWord(in,0xe80);
            if (w && h && w<=MaxTextureDim && h<=MaxTextureDim && supportedLinearFormat(genFmt,bpp)) {
                if (tileMode==3u && texDepth>=1u) {
                    const U32 usePitch=(tailPitch>=w*bpp && !(tailPitch&127u)) ? tailPitch : pitch;
                    if (usePitch>=w*bpp && !(usePitch&127u) && U64((h+31u)&~31u)*usePitch<=args.length) {
                        b.width=w; b.height=h; b.pitch=usePitch; b.bpp=bpp; b.genFormat=genFmt;
                        b.mips=texMips; b.depth=texDepth;
                        b.transferable=true;
                        b.isTileY=true;
                    }
                } else if (tileMode==0u) {
                    // Measured 25G342 MTLTextureType1DArray (e.g. SkyLight/CoreDisplay 257x3 / 1025x3 R16Unorm
                    // or 256x6 R16Float ColorSync gamma LUT): texDepth==0, dims=(arrayLength<<16)|width,
                    // pitch==arrayLength*alignedSliceBytes (128B aligned per slice; divide evenly by arrayLength!).
                    const bool is1dArr=(texDepth==0u);
                    const U32 slicePitch=(is1dArr && h>1u && (pitch % h)==0u && (pitch / h)>=w*bpp) ? (pitch / h) : pitch;
                    if (slicePitch>=w*bpp && U64(h)*slicePitch<=args.length) {
                        b.width=w; b.height=h; b.pitch=slicePitch; b.bpp=bpp; b.genFormat=genFmt;
                        b.mips=texMips; b.depth=texDepth ? texDepth : 1u;
                        b.transferable=true;
                        b.isTileY=false;
                    }
                }
            }
        }
        if (!b.transferable && baseOpt==DriverStorage) b.isDriverBuffer=true;
        used+=total;
        const auto response=describeResource(r.user,b.gpuVA,length,trace);
        return reply(response,out,outBytes);
    }
    template<class OpenSurface>
    Result allocateSurface(const void *in, U64 bytes, void *out, U64 outBytes, U64 trace, OpenSurface openSurface) {
        SurfaceRequest surf={};
        if (!trace || !parseIOSurfaceResource(in,bytes,surf) || !out || outBytes!=sizeof(ResourceReply))
            return Result::Invalid;
        const U32 slot=findBufferSlot();
        if (slot>=MaxResources || Page>TestBudget-used) return Result::Unavailable;
        auto &b=buffers[slot];
        unsigned char *dataPtr=nullptr;
        U64 dataUser=0;
        U32 actualBytes=0;
        if (!openSurface(b.map,surf,dataPtr,dataUser,actualBytes)) return Result::Unavailable;
        const auto &r=b.map.region;
        if (!r.cpu || !r.user || r.bytes!=Page || (r.user&(Page-1)) || !dataUser ||
            actualBytes<surf.allocBytes || actualBytes>PoolBytes ||
            (surf.surfaceBytes && (actualBytes>surf.surfaceBytes || surf.surfaceBytes>PoolBytes))) {
            b.map.close();
            return Result::Unavailable;
        }
        const U32 alignedSpan=(actualBytes+Page-1)&~U32(Page-1);
        U64 va=0;
        if (!allocVA(alignedSpan,va)) {
            b.map.close();
            return Result::Unavailable;
        }
        if (slot==bufferCount) ++bufferCount;
        initResource(r.cpu,slot+1u);
        b.externalData=dataPtr;
        b.gpuVA=va;
        b.gpuSpan=alignedSpan;
        b.length=actualBytes;
        b.surfaceBytes=surf.surfaceBytes;
        b.purgeable=2u;
        b.width=surf.width;
        b.height=surf.height;
        b.pitch=surf.pitch;
        b.bpp=surf.bpp;
        b.genFormat=surf.genFormat;
        b.mips=1u; b.depth=1u;
        b.transferable=true;
        b.isDriverBuffer=false;
        b.isIOSurface=true;
        b.isTileY=false;
        b.isExternal=true;
        used+=Page;
        auto response=describeResource(r.user,b.gpuVA,alignedSpan,trace);
        response.data=dataUser;
        return reply(response,out,outBytes);
    }
    template<class OpenUserPtr>
    Result allocateUserPtr(const void *in, U64 bytes, void *out, U64 outBytes, U64 trace, OpenUserPtr openUserPtr) {
        UserPtrRequest req={};
        if (!trace || !parseUserPtrResource(in,bytes,req) || !out || outBytes!=sizeof(ResourceReply))
            return Result::Invalid;
        const U32 rawGpuBytes=req.gpuBytes ? req.gpuBytes : req.allocBytes;
        const U32 gpuSpan=(rawGpuBytes+Page-1)&~U32(Page-1);
        const U32 slot=findBufferSlot();
        if (slot>=MaxResources || Page>TestBudget-used) return Result::Unavailable;
        U64 va=0;
        const U64 savedNext=nextVA;
        const bool savedWrap=vaWrapped;
        if (!allocVA(gpuSpan,va)) return Result::Unavailable;
        auto &b=buffers[slot];
        unsigned char *dataPtr=nullptr;
        if (!openUserPtr(b.map,req,dataPtr)) { nextVA=savedNext; vaWrapped=savedWrap; return Result::Unavailable; }
        const auto &r=b.map.region;
        if (!r.cpu || !r.user || r.bytes!=Page || (r.user&(Page-1))) {
            b.map.close();
            nextVA=savedNext;
            vaWrapped=savedWrap;
            return Result::Unavailable;
        }
        if (slot==bufferCount) ++bufferCount;
        initResource(r.cpu,slot+1u);
        b.externalData=dataPtr;
        b.gpuVA=va;
        b.gpuSpan=gpuSpan;
        b.length=req.allocBytes;
        b.surfaceBytes=0;
        b.purgeable=2u;
        b.width=req.width;
        b.height=req.height;
        b.pitch=req.pitch;
        b.bpp=req.bpp;
        b.genFormat=req.genFormat;
        b.mips=1u; b.depth=1u;
        b.transferable=true;
        b.isDriverBuffer=false;
        b.isIOSurface=!req.isBuffer;
        b.isTileY=false;
        b.isExternal=true;
        used+=Page;
        auto response=describeResource(r.user,b.gpuVA,gpuSpan,trace);
        response.data=req.userAddress;
        return reply(response,out,outBytes);
    }
    template<class Open>
    Result createList(U64 bytes, void *out, U64 outBytes, Open open) {
        // MTLIOAccelCommandBufferStorageGrowSegmentList doubles the size up to 2 MiB, then adds 1 MiB,
        // and aborts the process when the larger list is refused.
        if (bytes<CommandBytes || bytes>MaxCommandBytes || (bytes&(Page-1)) ||
            !out || outBytes!=sizeof(ShmemReply)) return Result::Invalid;
        const U32 slot=findListSlot();
        if (slot>=MaxCommandPages || bytes>TestBudget-used) return Result::Unavailable;
        auto &m=lists[slot];
        if (!open(m,U32(bytes))) return Result::Unavailable;
        if (!m.region.cpu || !m.region.user || m.region.bytes!=bytes || (m.region.user&(Page-1)) ||
            m.region.user>~0ULL-bytes) {
            m.close();
            return Result::Unavailable;
        }
        if (slot==listCount) ++listCount;
        used+=U32(bytes);
        return reply(ShmemReply{m.region.user,U32(bytes),slot+1u},out,outBytes);
    }
    Result remove(bool command, U64 id) {
        if (!id || id>(command ? listCount : bufferCount)) return Result::Invalid;
        Mapping &map=command ? lists[id-1] : buffers[id-1].map;
        if (!map.region.cpu) return Result::Invalid;
        used-=U32(map.region.bytes);
        map.close();
        if (!command) {
            auto &b=buffers[id-1];
            b.externalData=nullptr;
            b.gpuVA=0;
            b.gpuSpan=0;
            b.length=0;
            b.purgeable=0;
            b.width=b.height=b.pitch=b.bpp=b.genFormat=0;
            b.mips=0; b.depth=0;
            b.transferable=false;
            b.isDriverBuffer=false;
            b.isIOSurface=false;
            b.isTileY=false;
            b.isExternal=false;
        }
        return Result::Success;
    }
};
} // namespace IntelGtConnection
