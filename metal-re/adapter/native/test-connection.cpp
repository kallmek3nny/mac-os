// SPDX-License-Identifier: MIT
#include "IntelGtBlitPlan.hpp"
#include "IntelGtGen11Translate.hpp"
#include "bridge/IntelGtAGDCProtocol.hpp"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace IntelGtConnection;

static void writeReqWord(unsigned char *raw, U32 off, U32 val) {
    std::memcpy(raw+off,&val,sizeof(val));
}

static void testPackedLayer() {
    // Physical 25G342 131x71 BGRA8 array: three layers, 72 rows apart.
    constexpr U32 pitch=640u, stride=72u, rows=71u, len=224u*pitch, bytes=96u*pitch;
    ResourceMeta meta={len,131u,rows,pitch,4u,GenFmtBGRA8Unorm,true,false,true,1u,3u};
    U32 state[16]={0x33017000u,0x8a000012u,0x460082u,0x40027fu,0x80100u};
    U32 off=0;
    auto decode=[&](){return singleLayerOffset(reinterpret_cast<unsigned char *>(state),meta,off);};
    assert(decode() && off==2u*stride*pitch && tileLayerFits(meta,off));
    --meta.length; assert(!decode()); ++meta.length;
    state[4]^=0x100u; assert(!decode()); state[4]^=0x100u;
    state[1]=17; assert(!decode()); state[1]=0xc6000012u;
    state[3]=0x27fu; state[4]=0x80000u;
    assert(decode() && off==2u*stride*pitch);
    static unsigned char backing[len],arena[bytes];
    for (U32 layer : {0u,1u,2u}) {
        const U32 y0=layer*stride;
        state[4]=layer<<18;
        assert(decode() && off==y0*pitch);
        for (U32 y=0;y<224u;++y) for(U32 x=0;x<pitch;++x)
            backing[tileYOffset(x,y,pitch)]=static_cast<unsigned char>(y+17u*x);
        assert(!transferTileLayer(meta,off,backing,arena,bytes-1,false));
        assert(!transferTileLayer(meta,off+1u,backing,arena,bytes,true));
        assert(transferTileLayer(meta,off,backing,arena,bytes,false));
        for (U32 y=0;y<96u;++y) for(U32 x=0;x<pitch;++x)
            assert(arena[tileYOffset(x,y,pitch)]==(y<rows ? ((y+y0+17u*x)&255u) : 0u));
        std::memset(arena,0xa5,sizeof(arena));
        assert(transferTileLayer(meta,off,backing,arena,bytes,true));
        for (U32 y=0;y<224u;++y) for(U32 x=0;x<pitch;++x)
            assert(backing[tileYOffset(x,y,pitch)]==((y>=y0 && y<y0+rows) ? 0xa5u : ((y+17u*x)&255u)));
    }
}

static void testTransfers() {
    // The two synthetic handles deliberately differ from their list indices.
    U32 list[98]={2,0,1,0x80000188,3,0,0,228,4,4};
    list[10]=32;
    list[32]=31;
    list[54]=9;
    list[76]=8;
    list[60]=list[82]=65536;
    list[72]=list[94]=0x15;
    U32 commands[]={
        0x10000,28,0,0,0,0,0,
        0x30002,48,0,16,0x73737373,16384,192,4,0,0,512,1,
        0x30003,112,0,0,0,0,0,0,16,24,64,4096,2,4096,384,4096,2,4096,0x143,0x10000,
        0,0,0,0,0,0,4096,1,
        0x10001,40,0,56,1,0,0,0,0,0
    };
    static_assert(sizeof(commands)==228,"captured fill and copy");
    auto sizeOf=[](U32 id) { return (id==8 || id==9) ? 65536u : 0u; };
    BlitPlan plan={};
    auto decode=[&]() { return planBlits(list,sizeof(list),commands,sizeof(commands),sizeOf,plan); };
    assert(decode() && plan.count==2 && !plan.isNoOp);
    const auto &fill=plan.ops[0], &copy=plan.ops[1];
    assert(!fill.src.id && fill.dst.id==9 && fill.dst.offset==192 && fill.fill==0x73737373 && fill.length==2048);
    assert(copy.src.id==9 && copy.src.offset==64 && copy.dst.id==8 && copy.dst.offset==384 && copy.length==4096);
    // Multi-submit sequence numbers: 4/5, 6/7, 100/101 succeed; odd or mismatched rejected.
    for (U32 seq : {4u, 6u, 100u}) {
        list[0]=seq; list[4]=seq+1;
        assert(decode() && plan.count==2);
    }
    list[0]=3; list[4]=4; assert(!decode());
    list[0]=4; list[4]=6; assert(!decode());
    list[0]=2; list[4]=3;
    for (unsigned cut=0;cut<sizeof(commands);++cut)
        assert(!planBlits(list,sizeof(list),commands,cut,sizeOf,plan) && !plan.count);
    for (unsigned cut=0;cut<sizeof(list);++cut)
        assert(!planBlits(list,cut,commands,sizeof(commands),sizeOf,plan));
    auto refuse=[&](U32 &field, U32 bad) {
        const auto original=field;
        field=bad;
        assert(!decode() && !plan.count);
        field=original;
    };
    refuse(list[8],~0u);
    refuse(list[94],0x14);
    refuse(list[76],9);
    refuse(list[76],91);
    refuse(list[82],65535);
    refuse(commands[10],8);
    refuse(commands[19],0x40002);
    refuse(commands[20],~0u);
    refuse(commands[28],25);
    refuse(commands[33],65536-4096+4);
    refuse(commands[46],0xffffffff);
    refuse(commands[49],19); // extra vendor batch at end of an otherwise recognized list
    commands[33]=65536-4096;
    assert(decode());
    // Byte +79 in 0x30003 (+76 dword) carries uninitialized stack padding in 25G342;
    // bpp is byte +78 only. Verify 0x65016665 decodes while bpp=2 refuses.
    commands[38]=0x65016665u;
    assert(decode());
    commands[38]=0x65026665u;
    assert(!decode());
    commands[38]=0x00010000u;

    // Empty synchronizeResource: command buffer (2 entries, 0x10000 + 0x10001).
    U32 syncList[54]={8,0,1,0x800000d8,9,0,0,68,2,2};
    syncList[10]=11; syncList[32]=12;
    U32 syncCmd[]={0x10000,28,0,0,0,0,0, 0x10001,40,0,56,1,0,0,0,0,0};
    assert(planBlits(syncList,sizeof(syncList),syncCmd,sizeof(syncCmd),sizeOf,plan) && plan.isNoOp && !plan.count);
    syncCmd[9]=1; // non-zero batch length must refuse
    assert(!planBlits(syncList,sizeof(syncList),syncCmd,sizeof(syncCmd),sizeOf,plan));

    // Linear 2D texture/IOSurface blits (buf->surf, surf->surf, surf->buf) with subrects & strides.
    auto metaOf=[](U32 id)->ResourceMeta {
        if (id==10) return {16384,0,0,0,0,0,true,false,false};
        if (id==8 || id==9) return {8192,64,32,256,4,GenFmtBGRA8Unorm,true,true,false};
        return {};
    };
    auto noDriver=[](U32,U32 &len)->const unsigned char * { len=0; return nullptr; };
    U32 tlist[98]={4,0,1,0x80000188,5,0,0,180,4,4};
    tlist[10]=11; tlist[32]=12; tlist[54]=10; tlist[76]=8;
    tlist[60]=16384; tlist[82]=8192;
    tlist[72]=0x14; tlist[94]=0x15;
    U32 tcmd[]={
        0x10000,28,0,0,0,0,0,
        0x30003,112,0,0,0,0,0,0,
        16,24, 512,48,16,192, 0,64,32,256,
        GenFmtBGRA8Unorm,0x00040000,0x00010000,0, 0,0, 8,4, 32,16,
        0x10001,40,0,56,1,0,0,0,0,0
    };
    assert(planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaOf,noDriver,plan) && plan.count==1);
    assert(plan.ops[0].src.id==10 && plan.ops[0].src.offset==512 &&
           plan.ops[0].dst.id==8 && plan.ops[0].dst.offset==4*256+8*4 &&
           plan.ops[0].rowBytes==128 && plan.ops[0].rows==16 &&
           plan.ops[0].srcPitch==192 && plan.ops[0].dstPitch==256);
    // Out-of-bounds subrect & wrong IOSurface pitch & unsupported format must refuse.
    tcmd[33]=57; assert(!planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaOf,noDriver,plan));
    tcmd[33]=32; tcmd[24]=512; assert(!planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaOf,noDriver,plan));
    tcmd[24]=256; tcmd[25]=0x999; assert(!planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaOf,noDriver,plan));
    tcmd[25]=GenFmtBGRA8Unorm;
    // surf->surf (mode=0x30000) + Wave 121-123 word(12)=0x40 / 0x7fe4 / 0x10007 cache-flush bits!
    tlist[54]=8; tlist[60]=8192; tlist[76]=9; tlist[82]=8192;
    tcmd[10]=0x10007u;
    tcmd[17]=0; tcmd[18]=64; tcmd[19]=32; tcmd[20]=256;
    tcmd[27]=0x30000; tcmd[29]=8; tcmd[30]=4; tcmd[31]=16; tcmd[32]=8; tcmd[33]=32; tcmd[34]=16;
    assert(planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaOf,noDriver,plan) && plan.count==1);
    assert(plan.ops[0].src.offset==4*256+8*4 && plan.ops[0].dst.offset==8*256+16*4);
    tcmd[10]=0x3998014du; // Wave 131: 32-bit opaque sync/tag word at +12 (Maps) passes cleanly!
    assert(planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaOf,noDriver,plan) && plan.count==1);
    tcmd[11]=1u; // non-zero reserved word(16) must still reject at step 41!
    U32 bFailStep=0u;
    auto noVa=[](U32)->U64 { return 0ull; };
    assert(!planBlitsExVa(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaOf,noDriver,noVa,plan,&bFailStep) && bFailStep==41u);
    tcmd[11]=0u;
    tcmd[10]=0u;
    // Wave 16: small 16B buffer fill, 13B unaligned buffer copy, and odd-width 13x7 R8Unorm glyph atlas subrect blit!
    {
        U32 sFillCmd[]={
            0x10000,28,0,0,0,0,0,
            0x30002,48,0,16,0x12345678,16384,20,4,0,0,4,1, // 4 dwords = 16 bytes @ off=20!
            0x30003,112,0,0,0,0,0,0,16,24, 3,13,2,13, 5,13,2,13, GenFmtR8Uint,0x10000,
            0,0,0,0,0,0,13,1, // 13-byte unaligned buffer copy (off 3 -> off 5)!
            0x10001,40,0,56,1,0,0,0,0,0
        };
        assert(planBlits(list,sizeof(list),sFillCmd,sizeof(sFillCmd),sizeOf,plan) && plan.count==2);
        assert(plan.ops[0].length==16u && plan.ops[0].dst.offset==20u && plan.ops[0].fill==0x12345678u);
        assert(plan.ops[1].length==13u && plan.ops[1].src.offset==3u && plan.ops[1].dst.offset==5u);
        sFillCmd[13]=22; // unaligned 2-byte offset for 32-bit fill must still refuse!
        assert(!planBlits(list,sizeof(list),sFillCmd,sizeof(sFillCmd),sizeOf,plan));
        // Odd-width 13x7 R8Unorm glyph atlas subrect copy (rowBytes=13, bpp=1)
        auto metaR8=[](U32 id)->ResourceMeta {
            if (id==10) return {16384,0,0,0,0,0,true,false,false};
            if (id==8)  return {4096,64,64,64,1,GenFmtR8Unorm,true,false,false};
            return {};
        };
        U32 r8List[98]={4,0,1,0x80000188,5,0,0,180,4,4};
        r8List[10]=11; r8List[32]=12; r8List[54]=10; r8List[76]=8;
        r8List[60]=16384; r8List[82]=4096; r8List[72]=0x14; r8List[94]=0x15;
        U32 r8Cmd[]={
            0x10000,28,0,0,0,0,0,
            0x30003,112,0,0,0,0,0,0,
            16,24, 7,13,7,16, 0,64,64,64,
            GenFmtR8Unorm,0x00010000,0x00010000,0, 0,0, 5,3, 13,7,
            0x10001,40,0,56,1,0,0,0,0,0
        };
        assert(planBlitsEx(r8List,sizeof(r8List),r8Cmd,sizeof(r8Cmd),metaR8,noDriver,plan) && plan.count==1);
        assert(plan.ops[0].rowBytes==13u && plan.ops[0].rows==7u &&
               plan.ops[0].src.offset==7u && plan.ops[0].dst.offset==3u*64u+5u);
    }
    // Same-surface overlap refused!
    tlist[76]=8;
    assert(!planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaOf,noDriver,plan));

    // Wave 35: Empty 0-subsegment fence/event-only commit (WindowServer sync/event CB) — both bare and 0x40000001 prefix!
    {
        U32 emptyN0[4]={2,0,0,0x80000010u};
        U32 dummyCmd[4]={};
        assert(planBlitsEx(emptyN0,sizeof(emptyN0),dummyCmd,sizeof(dummyCmd),metaOf,noDriver,plan) &&
               plan.isNoOp && plan.count==0u);
        U32 prefOnly[16]={0,0,0,0x40000001u, 0,0, 0,0,0,0, 0,0,0,0, 0,0};
        assert(planBlitsEx(prefOnly,sizeof(prefOnly),dummyCmd,sizeof(dummyCmd),metaOf,noDriver,plan) &&
               plan.isNoOp && plan.count==0u);
        U32 badN0[4]={2,0,0,0x80000099u};
        assert(!planBlitsEx(badN0,sizeof(badN0),dummyCmd,sizeof(dummyCmd),metaOf,noDriver,plan));
    }

    // Verified MTLLoadActionClear render pass + negative controls!
    U32 batchBuf[256]={};
    batchBuf[10]=0x78080003u; // 3DSTATE_VERTEX_BUFFERS
    batchBuf[15]=0x784b0000u; // 3DSTATE_VF_TOPOLOGY
    batchBuf[16]=0x0000000fu; // RECTLIST
    batchBuf[40]=0x7b000008u; // 3DPRIMITIVE
    batchBuf[42]=3u;          // vertexCount = 3
    batchBuf[44]=1u;          // instanceCount = 1
    float clearVerts[24]={
        64.0f,32.0f,0.0f,1.0f, 0.25f,0.5f,0.75f,1.0f,
         0.0f,32.0f,0.0f,1.0f, 0.25f,0.5f,0.75f,1.0f,
         0.0f, 0.0f,0.0f,1.0f, 0.25f,0.5f,0.75f,1.0f,
    };
    auto driverOf=[&](U32 id, U32 &len)->const unsigned char * {
        if (id==11) { len=sizeof(batchBuf); return reinterpret_cast<const unsigned char *>(batchBuf); }
        if (id==14) { len=sizeof(clearVerts); return reinterpret_cast<const unsigned char *>(clearVerts); }
        len=0; return nullptr;
    };
    U32 clist[10+7*22]={2,0,1,0x80000000u|(40+7*88),3,0,0,176,7,7};
    clist[10+0*22]=11; clist[10+1*22]=12; clist[10+5*22]=14; clist[10+6*22]=8;
    clist[10+6*22+6]=8192; clist[10+6*22+18]=0x03;
    U32 ccmd[44]={
        0x10000,28,0,0,0,0,0,
        0x10005,28,10,1,40,0,96,
        0x10003,32,20,8,24,16,32,0,
        0x10004,48,30,16,1,0,0,0,48,0x00010040,0x00010000,0x02010000,
        0x10001,40,51,60,1,2,0x800,0,0,0x10000
    };
    assert(planBlitsEx(clist,sizeof(clist),ccmd,sizeof(ccmd),metaOf,driverOf,plan) && plan.count==1);
    assert(!plan.ops[0].src.id && plan.ops[0].dst.id==8 && plan.ops[0].fill==0xff4080bfu && plan.ops[0].length==8192);
    // Non-IOSurface linear MTLTexture (RGBA8sRGB) must also pass planRenderClear cleanly!
    auto metaLinSrgb=[&](U32 id)->ResourceMeta {
        if (id==8) return {8192,64,32,256,4,GenFmtRGBA8sRGB,true,false,false};
        return metaOf(id);
    };
    assert(planBlitsEx(clist,sizeof(clist),ccmd,sizeof(ccmd),metaLinSrgb,driverOf,plan) && plan.count==1);
    assert(plan.ops[0].dst.id==8 && (plan.ops[0].fill & 0xffu) > 0x70u); // sRGB R(0.25) ~ 0x89 > linear 0x40!
    // Wave 14d: TileY uniform clear + R8Unorm + RG8Unorm + R32Float + RGB10A2Unorm + zero RGBA16Float!
    auto metaTileYClear=[&](U32 id)->ResourceMeta {
        if (id==8) return {8192,64,32,256,4,GenFmtBGRA8Unorm,true,false,true};
        return metaOf(id);
    };
    assert(planBlitsEx(clist,sizeof(clist),ccmd,sizeof(ccmd),metaTileYClear,driverOf,plan) && plan.count==1);
    assert(plan.ops[0].rows==1u && plan.ops[0].length==8192u && plan.ops[0].fill==0xff4080bfu);
    auto metaR8Clear=[&](U32 id)->ResourceMeta {
        if (id==8) return {8192,64,32,256,1,GenFmtR8Unorm,true,false,false};
        return metaOf(id);
    };
    assert(planBlitsEx(clist,sizeof(clist),ccmd,sizeof(ccmd),metaR8Clear,driverOf,plan) && plan.count==1);
    assert(plan.ops[0].fill==0x40404040u && plan.ops[0].rowBytes==64u && plan.ops[0].rows==32u);
    auto metaRG8Clear=[&](U32 id)->ResourceMeta {
        if (id==8) return {8192,64,32,256,2,GenFmtRG8Unorm,true,false,false};
        return metaOf(id);
    };
    assert(planBlitsEx(clist,sizeof(clist),ccmd,sizeof(ccmd),metaRG8Clear,driverOf,plan) && plan.count==1);
    assert(plan.ops[0].fill==0x80408040u && plan.ops[0].rowBytes==128u);
    auto metaR32FClear=[&](U32 id)->ResourceMeta {
        if (id==8) return {8192,64,32,256,4,GenFmtR32Float,true,false,false};
        return metaOf(id);
    };
    assert(planBlitsEx(clist,sizeof(clist),ccmd,sizeof(ccmd),metaR32FClear,driverOf,plan) && plan.count==1);
    assert(plan.ops[0].fill==0x3e800000u); // exact binary32 0.25f!
    auto meta10A2Clear=[&](U32 id)->ResourceMeta {
        if (id==8) return {8192,64,32,256,4,GenFmtRGB10A2Unorm,true,false,false};
        return metaOf(id);
    };
    assert(planBlitsEx(clist,sizeof(clist),ccmd,sizeof(ccmd),meta10A2Clear,driverOf,plan) && plan.count==1);
    assert((plan.ops[0].fill>>30)==3u && (plan.ops[0].fill & 0x3ffu)==256u); // A=3, R=0.25*1023~256
    // RGBA16F non-zero clear refuses cleanly; exact zero RGBA16F clear passes!
    auto meta16FClear=[&](U32 id)->ResourceMeta {
        if (id==8) return {16384,64,32,512,8,GenFmtRGBA16Float,true,false,false};
        return metaOf(id);
    };
    clist[10+6*22+6]=16384;
    assert(!planBlitsEx(clist,sizeof(clist),ccmd,sizeof(ccmd),meta16FClear,driverOf,plan));
    float savedClear[12];
    for (int vi=0;vi<3;++vi) for (int c=0;c<4;++c) { savedClear[vi*4+c]=clearVerts[vi*8+4+c]; clearVerts[vi*8+4+c]=0.0f; }
    assert(planBlitsEx(clist,sizeof(clist),ccmd,sizeof(ccmd),meta16FClear,driverOf,plan) && plan.ops[0].fill==0u && plan.ops[0].length==16384u);
    for (int vi=0;vi<3;++vi) for (int c=0;c<4;++c) clearVerts[vi*8+4+c]=savedClear[vi*4+c];
    clist[10+6*22+6]=8192;
    // Negative controls: extra 3DPRIMITIVE, wrong topology, non-matching vertex color, wrong vertex position!
    batchBuf[52]=0x7b000008u;
    assert(!planBlitsEx(clist,sizeof(clist),ccmd,sizeof(ccmd),metaOf,driverOf,plan));
    batchBuf[52]=0;
    batchBuf[16]=0x00000004u; // TRILIST instead of RECTLIST
    assert(!planBlitsEx(clist,sizeof(clist),ccmd,sizeof(ccmd),metaOf,driverOf,plan));
    batchBuf[16]=0x0000000fu;
    clearVerts[12]=0.9f; // vertex 1 color differs
    assert(!planBlitsEx(clist,sizeof(clist),ccmd,sizeof(ccmd),metaOf,driverOf,plan));
    clearVerts[12]=0.25f;
    clearVerts[0]=63.0f; // not fullscreen
    assert(!planBlitsEx(clist,sizeof(clist),ccmd,sizeof(ccmd),metaOf,driverOf,plan));
    clearVerts[0]=64.0f;
    assert(planBlitsEx(clist,sizeof(clist),ccmd,sizeof(ccmd),metaOf,driverOf,plan));

    // Verified 0x30001 3D full-surface IOSurface->IOSurface copy (1920x1080 RGBA32 coalesced w=480).
    auto meta1080=[](U32 id)->ResourceMeta {
        if (id==8 || id==9) return {1920u*1080u*4u,1920,1080,7680,4,GenFmtBGRA8Unorm,true,true,false};
        return {};
    };
    float blitVerts[24]={
        480.0f,1080.0f,1.0f,1.0f, 0.0f,0.0f,480.0f,1080.0f,
          0.0f,1080.0f,0.0f,1.0f, 0.0f,0.0f,  0.0f,1080.0f,
          0.0f,   0.0f,0.0f,0.0f, 0.0f,0.0f,  0.0f,   0.0f,
    };
    auto driver1080=[&](U32 id, U32 &len)->const unsigned char * {
        if (id==11) { len=sizeof(batchBuf); return reinterpret_cast<const unsigned char *>(batchBuf); }
        if (id==12) { len=sizeof(blitVerts); return reinterpret_cast<const unsigned char *>(blitVerts); }
        len=0; return nullptr;
    };
    U32 blist[10+8*22]={2,0,1,0x80000000u|(40+8*88),3,0,0,184,8,8};
    blist[10+0*22]=11; blist[10+1*22]=12;
    blist[10+6*22]=8;  blist[10+6*22+6]=1920u*1080u*4u; blist[10+6*22+18]=0x04;
    blist[10+7*22]=9;  blist[10+7*22+6]=1920u*1080u*4u; blist[10+7*22+18]=0x05;
    U32 bcmd[46]={
        0x10000,28,0,0,0,0,0,
        0x10003,32,5,16,32,24,40,0,
        0x30001,56,8,24,0,0,0,0, 48,56,0x10000,0x10040,0,0x30000,
        0x10005,28,10,1,8,0,96,
        0x10001,40,51,60,1,0,0,0,0,0
    };
    assert(planBlitsEx(blist,sizeof(blist),bcmd,sizeof(bcmd),meta1080,driver1080,plan) &&
           plan.count==1 && plan.ops[0].src.id==8 && plan.ops[0].dst.id==9 &&
           plan.ops[0].length==1920u*1080u*4u);
    blitVerts[0]=479.0f; // partial/wrong width must refuse
    assert(!planBlitsEx(blist,sizeof(blist),bcmd,sizeof(bcmd),meta1080,driver1080,plan));
    blitVerts[0]=480.0f;
    bcmd[28]=0x10000; // non tex->tex mode must refuse
    assert(!planBlitsEx(blist,sizeof(blist),bcmd,sizeof(bcmd),meta1080,driver1080,plan));
    bcmd[28]=0x30000;
    assert(planBlitsEx(blist,sizeof(blist),bcmd,sizeof(bcmd),meta1080,driver1080,plan));
    {
        // A clear-only pass and a RECTLIST copy bypass the draw decoder.
        // Replay the same single-layer views through both transfer paths.
        U32 clears[10+7*22],clearCmd[44],copies[10+8*22],copyCmd[46],states[32]={};
        std::memcpy(clears,clist,sizeof(clears)); std::memcpy(clearCmd,ccmd,sizeof(clearCmd));
        std::memcpy(copies,blist,sizeof(copies)); std::memcpy(copyCmd,bcmd,sizeof(copyCmd));
        clears[10+2*22]=copies[10+3*22]=13u;
        clearCmd[31]=64u; copyCmd[25]=0u; copyCmd[26]=64u;
        float rect[24]={64,32,1,1,0,0,64,32, 0,32,0,1,0,0,0,32, 0,0,0,0,0,0,0,0};
        constexpr U32 pitch=256u, stride=64u*pitch;
        U32 size=2u*stride+32u*pitch;
        bool tiled=false;
        auto meta=[&](U32 id)->ResourceMeta {
            if (id==8u || id==9u) return {size,64u,32u,pitch,4u,GenFmtBGRA8Unorm,true,false,tiled,1u,3u};
            return {};
        };
        auto driver=[&](U32 id,U32 &len)->const unsigned char * {
            if (id==12u) { len=sizeof(rect); return reinterpret_cast<unsigned char *>(rect); }
            if (id==13u) { len=sizeof(states); return reinterpret_cast<unsigned char *>(states); }
            return driverOf(id,len);
        };
        auto clear=[&](){
            clears[10+6*22+6]=size;
            return planBlitsEx(clears,sizeof(clears),clearCmd,sizeof(clearCmd),meta,driver,plan);
        };
        auto copy=[&](){
            copies[10+6*22+6]=copies[10+7*22+6]=size;
            return planBlitsEx(copies,sizeof(copies),copyCmd,sizeof(copyCmd),meta,driver,plan);
        };
        for (bool tile : {false,true}) {
            tiled=tile;
            for (U32 k : {0u,16u}) {
                states[k]=(1u<<29)|(1u<<28)|(GenFmtBGRA8Unorm<<18)|(tile ? 0x3000u : 0u);
                states[k+1u]=16u; states[k+2u]=63u|(31u<<16); states[k+3u]=pitch-1u;
                states[k+4u]=(k ? 2u : 1u)<<18;
            }
            assert(clear() && plan.count==1u && plan.ops[0].dst.offset==2u*stride && plan.ops[0].length==8192u);
            assert(copy() && plan.count==1u && plan.ops[0].src.offset==stride && plan.ops[0].dst.offset==2u*stride);
            copies[10+7*22]=8u; // Same texture, two disjoint layers.
            assert(copy()); states[20]=states[4]; assert(!copy()); states[20]=2u<<18;
            copies[10+7*22]=9u;
            --size; assert(!clear() && !copy()); ++size;
            states[17]=0; assert(!clear() && !copy()); states[17]=16u;
            states[24]=stride; assert(!clear() && !copy()); states[24]=0u;
            states[4]=3u<<18; assert(!copy() && clear());
            states[4]=states[20]=0u; states[8]=stride; states[24]=2u*stride;
            assert(copy() && plan.ops[0].src.offset==stride && plan.ops[0].dst.offset==2u*stride);
            states[8]=states[24]=0u;
        }
        // A real RECTLIST copy flattens the layers and selects the second
        // by Y rather than attaching a DW4 layer to either surface state.
        states[0]=(1u<<29)|(GenFmtBGRA8Unorm<<18)|0x17000u;
        states[1]=0xc6000000u; states[2]=63u|(95u<<16); states[3]=pitch-1u;
        rect[7]=rect[15]=64.0f; rect[23]=32.0f;
        assert(copy() && plan.ops[0].srcTileY==32u && plan.ops[0].dstTileY==0u);
        rect[7]=rect[15]=65.0f; rect[23]=33.0f; assert(!copy());
        rect[7]=rect[15]=64.0f; rect[23]=32.0f;
        states[2]=63u|(94u<<16); assert(!copy());
        states[2]=63u|(95u<<16); states[4]=1u<<18; assert(!copy());
    }
    {
        // Measured 25G342 buffer copies into Y and UV of one 4K x420
        // surface. Both references advertise 25925120 bytes, while neither
        // plane is allowed to write outside its own pitched storage.
        U32 groups[10+8*22],cmd[46],ss[32]={}; float v[24]={};
        std::memcpy(groups,blist,sizeof(groups)); std::memcpy(cmd,bcmd,sizeof(cmd));
        groups[10+3*22]=13u; cmd[25]=0; cmd[26]=64; cmd[28]=0x10000u;
        auto driver=[&](U32 id,U32 &len)->const unsigned char * {
            if (id==12u) {len=sizeof(v);return reinterpret_cast<unsigned char *>(v);}
            if (id==13u) {len=sizeof(ss);return reinterpret_cast<unsigned char *>(ss);}
            return driver1080(id,len);
        };
        for (bool uv : {false,true}) {
            const U32 h=uv ? 1080u : 2160u, w=uv ? 1920u : 3840u;
            ResourceMeta image={8000u*h,w,h,8000u,uv ? 4u : 2u,uv ? GenFmtRG16Unorm : GenFmtR16Unorm,
                                true,true,false,1u,1u,0u,25925120u};
            auto meta=[&](U32 id)->ResourceMeta {
                if (id==8u) return {7680u*h,0u,0u,0u,0u,0u,true,false,false};
                if (id==9u) return image;
                return {};
            };
            groups[10+6*22+6]=7680u*h; groups[10+7*22+6]=image.surfaceBytes;
            ss[0]=ss[16]=0x20094000u; ss[2]=ss[18]=((h-1u)<<16)|479u;
            ss[3]=7679u; ss[19]=7999u; v[0]=v[6]=480.0f;
            v[1]=v[7]=v[9]=v[15]=float(h);
            auto decode=[&](){return planBlitsEx(groups,sizeof(groups),cmd,sizeof(cmd),meta,driver,plan);};
            assert(decode() && plan.count==1 && plan.ops[0].rows==h && plan.ops[0].rowBytes==7680u &&
                   plan.ops[0].dstPitch==8000u && !plan.ops[0].dst.offset);
            --groups[10+7*22+6]; assert(!decode()); ++groups[10+7*22+6];
            ss[24]=320u; assert(decode()); ++ss[24]; assert(!decode()); ss[24]=0;
            image.surfaceBytes=0; assert(!decode());
        }
    }
    {
        // Synthetic replay of the 25G342 512 KiB copy, including the unused
        // extra row in both surface states. Views with offsets start inside
        // the backing but must still fit through the final copied byte.
        U32 groups[10+8*22], cmd[46],states[32]={};
        std::memcpy(groups,blist,sizeof(groups)); std::memcpy(cmd,bcmd,sizeof(cmd));
        groups[10+3*22]=13;
        cmd[25]=0u; cmd[26]=64u; cmd[28]=0u;
        float rect[24]={256,128,1,0.992248f,0,0,256,128, 0,128,0,0.992248f,0,0,0,128, 0,0,0,0,0,0,0,0};
        for (U32 k : {0u,16u}) {
            states[k]=0x20094000u; states[k+2]=0x8000ffu; states[k+3]=4095u;
        }
        U32 size=524288u;
        auto meta=[&](U32 id)->ResourceMeta {
            if (id==8u || id==9u) return {size,0,0,0,0,0,true,false,false};
            return {};
        };
        auto driver=[&](U32 id,U32 &len)->const unsigned char * {
            if (id==12u) { len=sizeof(rect);return reinterpret_cast<unsigned char *>(rect); }
            if (id==13u) { len=sizeof(states);return reinterpret_cast<unsigned char *>(states); }
            return driver1080(id,len);
        };
        auto decode=[&](){
            groups[10+6*22+6]=groups[10+7*22+6]=size;
            return planBlitsEx(groups,sizeof(groups),cmd,sizeof(cmd),meta,driver,plan);
        };
        assert(decode() && plan.count==1u && plan.ops[0].rows==1u && plan.ops[0].length==size);
        // The same 512 KiB copy failed on a later 25G342 boot. Replay the
        // observed final words and vary only the low half of the last one.
        cmd[27]=0xacccu;
        for (U32 low : {0u,0xc7a6u,0xffffu}) {
            cmd[28]=low;
            assert(decode() && plan.count==1u && !plan.isNoOp);
            const auto &op=plan.ops[0];
            assert(op.src.id==8u && op.dst.id==9u && !op.src.offset && !op.dst.offset &&
                   op.rows==1u && op.rowBytes==size && op.length==size);
        }
        cmd[28]=0x5c7a6u; assert(!decode()); cmd[28]=0xc7a6u;
        cmd[26]=0u; assert(!decode());     // overlapping surface states
        cmd[26]=63u; assert(!decode());    // misaligned destination
        cmd[26]=128u; assert(!decode());   // past the state buffer
        cmd[26]=64u;
        states[8]=128u; states[24]=256u; assert(!decode());
        size+=256u;
        assert(decode() && plan.ops[0].src.offset==128u && plan.ops[0].dst.offset==256u);
        --size; assert(!decode()); ++size;
        states[25]=1u; assert(!decode()); states[25]=0u;
        states[16]|=0x3000u; assert(!decode()); states[16]=states[0];
        states[19]=4094u; assert(!decode()); states[19]=4095u;
        states[18]=0x7f00ffu; assert(!decode()); states[18]=states[2];
        rect[0]=rect[6]=4294967296.0f; assert(!decode()); rect[0]=rect[6]=256.0f;
        cmd[24]=48u; groups[10+6*22+18]=5u; assert(!decode());
        cmd[24]=56u; cmd[39]=~0u; assert(!decode()); cmd[39]=60u;
        size=1843200u; states[8]=states[24]=0u;
        states[2]=states[18]=0x1c200ffu;
        rect[1]=rect[7]=rect[9]=rect[15]=450.0f;
        assert(decode() && plan.ops[0].length==size);
    }

    // Wave 36-38: 0x30001 3D copy with non-zero vbOff (vbOff=64, vbLen=160), non-zero batchBaseBytes
    // (0x10000 +16 = 64 bytes = 16 dwords, binary-verified post-compute batch slicing!), 2D sub-rect
    // tex->tex, AND opType=1 (copyBufferToTexture) & opType=2 (copyTextureToBuffer) via SSH DW3/DW8!
    {
        U32 shiftedBatch[16+(sizeof(batchBuf)/sizeof(U32))]={};
        std::memcpy(shiftedBatch+16,batchBuf,sizeof(batchBuf));
        float subVb[40]={};
        // v0=(dx1,dy1,..,sx1,sy1), v1=(dx0,dy1,..,sx0,sy1), v2=(dx0,dy0,..,sx0,sy0) starting at float[16] (byte offset 64)!
        subVb[16+0]=96.0f; subVb[16+1]=44.0f; subVb[16+6]=80.0f; subVb[16+7]=40.0f;
        subVb[16+8]=32.0f; subVb[16+9]=44.0f; subVb[16+14]=16.0f; subVb[16+15]=40.0f;
        subVb[16+16]=32.0f; subVb[16+17]=12.0f; subVb[16+22]=16.0f; subVb[16+23]=8.0f;
        auto drvSub=[&](U32 id, U32 &len)->const unsigned char * {
            if (id==11) { len=sizeof(shiftedBatch); return reinterpret_cast<const unsigned char *>(shiftedBatch); }
            if (id==12) { len=sizeof(subVb); return reinterpret_cast<const unsigned char *>(subVb); }
            len=0; return nullptr;
        };
        U32 subCmd[46]; std::memcpy(subCmd,bcmd,sizeof(bcmd));
        subCmd[34]=64u; subCmd[35]=160u; // vbOff=64, vbLen=160 (vbLen-vbOff == 96!)
        subCmd[4]=64u; subCmd[5]=0x00u;  // Wave 38: batchBaseBytes=64 (16 dwords into shared batch!)
        subCmd[28]=0x00030001u;          // Wave 38: opType=3 (tex->tex) with mipMask=1!
        assert(planBlitsEx(blist,sizeof(blist),subCmd,sizeof(subCmd),meta1080,drvSub,plan) &&
               plan.count==1u && plan.ops[0].rowBytes==64u*4u && plan.ops[0].rows==32u &&
               plan.ops[0].src.offset==8u*7680u+16u*4u && plan.ops[0].dst.offset==12u*7680u+32u*4u);

        // Wave 38: opType=1 (buf->TileY tex, sourceOffset=256, sourceBytesPerRow=576, dst=(16,8) sz=128x64)
        // and opType=2 (TileY tex->buf, destinationOffset=512, destinationBytesPerRow=640, src=(32,12) sz=128x64)!
        U32 sshBuf[64]={}; // srcSsh at 0x00 (0), dstSsh at 0x40 (16 dwords)
        sshBuf[3]=576u-1u; sshBuf[8]=256u;          // srcSsh: pitch=576, off=256
        sshBuf[16+3]=640u-1u; sshBuf[16+8]=512u;    // dstSsh: pitch=640, off=512
        float btVb[24]={
            144.0f,72.0f,0.9f,1.0f, 0.0f,0.0f,128.0f,64.0f,
             16.0f,72.0f,0.0f,1.0f, 0.0f,0.0f,  0.0f,64.0f,
             16.0f, 8.0f,0.0f,0.0f, 0.0f,0.0f,  0.0f, 0.0f,
        };
        float tbVb[24]={
            128.0f,64.0f,0.3f,0.3f, 0.0f,0.0f,160.0f,76.0f,
              0.0f,64.0f,0.1f,0.3f, 0.0f,0.0f, 32.0f,76.0f,
              0.0f, 0.0f,0.1f,0.0f, 0.0f,0.0f, 32.0f,12.0f,
        };
        auto metaBT=[](U32 id)->ResourceMeta {
            if (id==30) return {2u*1024u*1024u,0,0,0,0,0,true,false,false};                    // linear buffer
            if (id==31) return {512u*4u*256u,512,256,2048,4,GenFmtBGRA8Unorm,true,false,true}; // TileY texture
            return {};
        };
        U32 btList[10+8*22]={2,0,1,0x80000000u|(40+8*88),3,0,0,184,8,8};
        btList[10+0*22]=11; btList[10+1*22]=12; btList[10+3*22]=13; // g0=batch, g1=vb, g3=ssh!
        btList[10+6*22]=30; btList[10+6*22+6]=2u*1024u*1024u; btList[10+6*22+18]=0x04;
        btList[10+7*22]=31; btList[10+7*22+6]=512u*4u*256u;   btList[10+7*22+18]=0x05;
        auto drvBT=[&](U32 id, U32 &len)->const unsigned char * {
            if (id==11) { len=sizeof(shiftedBatch); return reinterpret_cast<const unsigned char *>(shiftedBatch); }
            if (id==12) { len=sizeof(btVb); return reinterpret_cast<const unsigned char *>(btVb); }
            if (id==13) { len=sizeof(sshBuf); return reinterpret_cast<const unsigned char *>(sshBuf); }
            len=0; return nullptr;
        };
        // Measured 25G342 three-level BGRA8 chain. LOD2 is at (64,64),
        // next to LOD1; the level mask is identical in the two commands.
        {
            U32 groups[10+8*22], cmd[46];
            std::memcpy(groups,btList,sizeof(groups)); std::memcpy(cmd,bcmd,sizeof(cmd));
            groups[10+6*22]=31u; groups[10+6*22+6]=57344u; groups[10+6*22+18]=5u;
            cmd[4]=64u; cmd[24]=48u; cmd[25]=0; cmd[26]=64u; cmd[28]=0x40006u;
            U32 states[32]={0x3301b000u,0xc6000000u,0x003f007fu,511u};
            states[16]=0x33017000u; states[18]=0x006f007fu; states[19]=511u;
            float verts[24]={64,96,1,1,0,0,128,64, 0,96,0,1,0,0,0,64, 0,64,0,0,0,0,0,0};
            auto metaMip=[](U32)->ResourceMeta {return {57344,128,64,512,4,GenFmtBGRA8Unorm,true,false,true,3u,1u};};
            auto driver=[&](U32 id,U32 &len)->const unsigned char * {
                if (id==12u) {len=sizeof(verts); return reinterpret_cast<unsigned char *>(verts);}
                if (id==13u) {len=sizeof(states); return reinterpret_cast<unsigned char *>(states);}
                return drvBT(id,len);
            };
            auto decodeMip=[&]() {return planBlitsEx(groups,sizeof(groups),cmd,sizeof(cmd),metaMip,driver,plan);};
            assert(decodeMip() && plan.count==1u && plan.ops[0].mipWidth==128u && plan.ops[0].rows==32u &&
                   plan.ops[0].dstTileY==64u && plan.ops[0].dstTileX==0u);
            verts[0]=96; verts[1]=verts[9]=80; verts[8]=verts[16]=64;
            verts[4]=verts[12]=verts[20]=1;
            assert(decodeMip() && plan.ops[0].mipWidth==64u && plan.ops[0].mipHeight==32u &&
                   plan.ops[0].srcTileY==64u && plan.ops[0].dstTileX==256u && plan.ops[0].dstTileY==64u);
            verts[16]=0; assert(!decodeMip()); verts[16]=64;
            groups[10+6*22+18]=4u; assert(!decodeMip()); groups[10+6*22+18]=5u;
            cmd[24]=56; assert(!decodeMip()); cmd[24]=48;
            states[8]=states[24]=32768u; assert(!decodeMip());
        }
        U32 btCmd[46]; std::memcpy(btCmd,bcmd,sizeof(bcmd));
        btCmd[4]=64u; btCmd[25]=0x00u; btCmd[26]=0x40u; btCmd[28]=0xe2010000u; // opType=1 (buf->tex) with padding byte 0xe2!
        assert(planBlitsEx(btList,sizeof(btList),btCmd,sizeof(btCmd),metaBT,drvBT,plan) &&
               plan.count==1u && !plan.ops[0].srcIsTileY && plan.ops[0].dstIsTileY &&
               plan.ops[0].src.id==30 && plan.ops[0].src.offset==256u && plan.ops[0].srcPitch==576u &&
               plan.ops[0].dst.id==31 && plan.ops[0].dstTileX==16u*4u && plan.ops[0].dstTileY==8u &&
               plan.ops[0].rowBytes==128u*4u && plan.ops[0].rows==64u);

        // Now opType=2 (TileY tex->buf)!
        btList[10+6*22]=31; btList[10+6*22+6]=512u*4u*256u;   btList[10+6*22+18]=0x04;
        btList[10+7*22]=30; btList[10+7*22+6]=2u*1024u*1024u; btList[10+7*22+18]=0x05;
        auto drvTB=[&](U32 id, U32 &len)->const unsigned char * {
            if (id==11) { len=sizeof(shiftedBatch); return reinterpret_cast<const unsigned char *>(shiftedBatch); }
            if (id==12) { len=sizeof(tbVb); return reinterpret_cast<const unsigned char *>(tbVb); }
            if (id==13) { len=sizeof(sshBuf); return reinterpret_cast<const unsigned char *>(sshBuf); }
            len=0; return nullptr;
        };
        btCmd[28]=0xe2020000u; // opType=2 (tex->buf)!
        assert(planBlitsEx(btList,sizeof(btList),btCmd,sizeof(btCmd),metaBT,drvTB,plan) &&
               plan.count==1u && plan.ops[0].srcIsTileY && !plan.ops[0].dstIsTileY &&
               plan.ops[0].src.id==31 && plan.ops[0].srcTileX==32u*4u && plan.ops[0].srcTileY==12u &&
               plan.ops[0].dst.id==30 && plan.ops[0].dst.offset==512u && plan.ops[0].dstPitch==640u &&
               plan.ops[0].rowBytes==128u*4u && plan.ops[0].rows==64u);

        // Wave 120: 0x10001 sCommandBufferEnd with trailing 16-bit fence IDs (1 wait + 2 update => +8B tail)!
        U32 btCmdFence[48]={}; std::memcpy(btCmdFence,btCmd,sizeof(btCmd));
        btCmdFence[37]=48u; // 40 + 4 * ceil((1+2)/2)
        btCmdFence[44]=(2u<<16)|1u; // updateCount=2, waitCount=1
        btCmdFence[46]=(7u<<16)|3u; btCmdFence[47]=9u;
        btList[7]=sizeof(btCmdFence);
        assert(planBlitsEx(btList,sizeof(btList),btCmdFence,sizeof(btCmdFence),metaBT,drvTB,plan) &&
               plan.count==1u && plan.ops[0].dst.id==30);
        // Negative control: wrong fence count vs token size must reject!
        btCmdFence[44]=1u; // waitCount=1 -> expects 44B, not 48B
        assert(!planBlitsEx(btList,sizeof(btList),btCmdFence,sizeof(btCmdFence),metaBT,drvTB,plan));
        // Empty sync 0x10000 + 0x10001 with 1 update fence (72B total):
        U32 syncFenceList[10+2*22]={2,0,1,0x80000000u|(40+2*88),3,0,0,72,2,2};
        syncFenceList[10]=11; syncFenceList[10+22]=12;
        U32 syncFenceCmd[18]={0x10000u,28u,0,0,0,0,0, 0x10001u,44u,0,56u,1u,0,0,0, (1u<<16),0, 5u};
        assert(planBlitsEx(syncFenceList,sizeof(syncFenceList),syncFenceCmd,sizeof(syncFenceCmd),metaBT,drvTB,plan) &&
               plan.isNoOp && plan.count==0u);
        syncFenceCmd[15]=0u; // 0 fences with 44B token must reject!
        assert(!planBlitsEx(syncFenceList,sizeof(syncFenceList),syncFenceCmd,sizeof(syncFenceCmd),metaBT,drvTB,plan));

        // Wave 130+131: 0x30003 word(80) byte +83 padding (0x2e030303) and 32-bit word(12) tag (0x3998014d) pass cleanly!
        U32 btCmdPad[48]={}; std::memcpy(btCmdPad,btCmd,sizeof(btCmd));
        btCmdPad[10] = 0x3998014du; // 32-bit opaque sync/tag at +12 inside 0x30003 (offset +28 => dword 10)
        btCmdPad[27] |= 0x2e000000u; // non-zero garbage in top byte of mode word (+80 inside 0x30003 => dword 27)
        btList[7]=sizeof(btCmd);
        assert(planBlitsEx(btList,sizeof(btList),btCmdPad,sizeof(btCmd),metaBT,drvTB,plan) &&
               plan.count==1u && plan.ops[0].dst.id==30);
    }

    // Wave 21: TileY 2D blit copies (0x30001 TileY->Linear, 0x30003 Linear->TileY & TileY->TileY subrect,
    // disjoint same-buffer 1D copy, and A8Unorm/R16Float/RG16Float clear packing + odd-width R8 clear)!
    {
        auto metaTileY1080=[](U32 id)->ResourceMeta {
            if (id==8) return {7680u*1088u,1920,1080,7680,4,GenFmtBGRA8Unorm,true,false,true};
            if (id==9) return {7680u*1080u,1920,1080,7680,4,GenFmtBGRA8Unorm,true,true,false};
            return {};
        };
        blist[10+6*22+6]=7680u*1088u;
        assert(planBlitsEx(blist,sizeof(blist),bcmd,sizeof(bcmd),metaTileY1080,driver1080,plan) &&
               plan.count==1u && plan.ops[0].srcIsTileY && !plan.ops[0].dstIsTileY &&
               plan.ops[0].rows==1080u && plan.ops[0].rowBytes==7680u);
        blist[10+6*22+6]=7680u*1080u;

        // 0x30003 mode 0x10000 (Linear buffer -> TileY subrect) and mode 0x30000 (TileY -> same TileY disjoint vs overlapping)
        U32 tlist[10+4*22]={}, tcmd[45]={};
        tlist[0]=2; tlist[2]=1; tlist[3]=0x80000000u|sizeof(tlist); tlist[4]=3; tlist[7]=sizeof(tcmd); tlist[8]=tlist[9]=4;
        tlist[10+0*22]=1; tlist[10+1*22]=2;
        tlist[10+2*22]=3; tlist[10+2*22+6]=64u*256u; tlist[10+2*22+18]=0x14;
        tlist[10+3*22]=4; tlist[10+3*22+6]=64u*256u; tlist[10+3*22+18]=0x15;
        auto metaTy=[](U32 id)->ResourceMeta {
            if (id==3) return {64u*256u,0,0,0,0,0,true,false,false};
            if (id==4) return {64u*256u,64,64,256,4,GenFmtBGRA8Unorm,true,false,true};
            return {};
        };
        auto noDrv=[](U32,U32 &len)->const unsigned char * { len=0; return nullptr; };
        tcmd[0]=0x10000; tcmd[1]=28;
        tcmd[7]=0x30003; tcmd[8]=112;
        tcmd[15]=16; tcmd[16]=24; // src=slot2(id3), dst=slot3(id4)
        tcmd[17]=0; tcmd[18]=64; tcmd[19]=64; tcmd[20]=256; // src linear
        tcmd[21]=0; tcmd[22]=64; tcmd[23]=64; tcmd[24]=256; // dst TileY
        tcmd[25]=GenFmtBGRA8Unorm; tcmd[26]=(4u<<16); tcmd[27]=0x10000u;
        tcmd[29]=3; tcmd[30]=5; tcmd[31]=7; tcmd[32]=9; tcmd[33]=19; tcmd[34]=11; // copyW=19, copyH=11
        tcmd[35]=0x10001; tcmd[36]=40; tcmd[38]=56; tcmd[39]=1;
        assert(planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaTy,noDrv,plan) && plan.count==1u);
        assert(!plan.ops[0].srcIsTileY && plan.ops[0].dstIsTileY &&
               plan.ops[0].dstTileX==7u*4u && plan.ops[0].dstTileY==9u &&
               plan.ops[0].rowBytes==19u*4u && plan.ops[0].rows==11u);
        // The same allocation may be addressed through either side of a pitched mip blit.
        {
            auto mipMeta=[](U32 id)->ResourceMeta {
                if (id==3) return {64u*256u,0,0,0,0,0,true,false,false};
                return {96u*256u,64,64,256,4,GenFmtBGRA8Unorm,true,false,true,2u};
            };
            tlist[10+3*22+6]=96u*256u;
            tcmd[23]=96u; tcmd[32]=64u;
            assert(planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),mipMeta,noDrv,plan) &&
                   plan.ops[0].dstIsTileY && plan.ops[0].dstTileY==64u);
            tcmd[23]=97u;
            assert(!planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),mipMeta,noDrv,plan));
            tcmd[23]=96u;
            tlist[10+2*22+18]=0x15;
            std::swap(tcmd[15],tcmd[16]);
            for (unsigned i=17u;i<=20u;++i) std::swap(tcmd[i],tcmd[i+4u]);
            std::swap(tcmd[29],tcmd[31]); std::swap(tcmd[30],tcmd[32]);
            tcmd[27]=0x20003u;
            assert(planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),mipMeta,noDrv,plan) &&
                   plan.ops[0].srcIsTileY && plan.ops[0].srcTileY==64u);
            tcmd[18]=63u;
            assert(!planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),mipMeta,noDrv,plan));
            tcmd[18]=tcmd[19]=64u;
            tlist[10+2*22+18]=0x14;
            tlist[10+3*22+6]=64u*256u;
        }
        // Same-TileY disjoint rect succeeds, overlapping rect refuses!
        tcmd[15]=24; tcmd[16]=24; tcmd[27]=0x30000u;
        tcmd[29]=0; tcmd[30]=0; tcmd[31]=20; tcmd[32]=0; tcmd[33]=16; tcmd[34]=16;
        assert(planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaTy,noDrv,plan) &&
               plan.ops[0].srcIsTileY && plan.ops[0].dstIsTileY);
        // Wave 123: Exact identity self-copy (0,0 -> 0,0 on same TileY texture, Maps/VectorKit cache-sync blit) is a no-op!
        tcmd[29]=0; tcmd[30]=0; tcmd[31]=0; tcmd[32]=0; tcmd[33]=16; tcmd[34]=1;
        assert(planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaTy,noDrv,plan) && plan.count==0u && plan.isNoOp);
        // Wave 125: Small overlapping same-TileY copy (<= BlitPlan::MaxBytes, e.g. Maps 39x1 shift) succeeds atomically!
        tcmd[29]=0; tcmd[30]=0; tcmd[31]=10; tcmd[32]=0; tcmd[33]=16; tcmd[34]=16;
        assert(planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaTy,noDrv,plan) && plan.count==1u &&
               plan.ops[0].src.id==4u && plan.ops[0].dst.id==4u && plan.ops[0].dstTileX==10u*4u);
        // Large overlapping same-TileY copy (> BlitPlan::MaxBytes = 512 KiB) still refuses!
        {
            auto metaBigTy=[](U32 id) -> ResourceMeta {
                if (id==4) return {2u*1024u*1024u,512,512,2048,4,GenFmtBGRA8Unorm,true,false,true};
                return {};
            };
            tlist[10+3*22+6]=2u*1024u*1024u;
            tcmd[18]=512; tcmd[19]=512; tcmd[20]=2048; tcmd[22]=512; tcmd[23]=512; tcmd[24]=2048;
            tcmd[29]=0; tcmd[30]=0; tcmd[31]=16; tcmd[32]=0; tcmd[33]=400; tcmd[34]=400; // 640 KiB > 512 KiB!
            assert(!planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaBigTy,noDrv,plan));
            tlist[10+3*22+6]=64u*256u;
            tcmd[18]=64; tcmd[19]=64; tcmd[20]=256; tcmd[22]=64; tcmd[23]=64; tcmd[24]=256;
        }
        // Wave 123: Same-TileY disjoint slice offsets (srcOff=0 vs dstOff=16384) succeed even with identical (x,y)=(0,0)!
        {
            auto metaTyArr=[](U32 id) -> ResourceMeta {
                if (id==4) return {32768,64,64,256,4,GenFmtBGRA8Unorm,true,false,true}; // 2 slices of 64x64 TileY (16384B each)
                return {};
            };
            tlist[10+3*22+6]=32768;
            tcmd[17]=0; tcmd[21]=16384; // srcOff=0, dstOff=16384 (slice 0 -> slice 1)
            tcmd[29]=0; tcmd[30]=0; tcmd[31]=0; tcmd[32]=0; tcmd[33]=16; tcmd[34]=16;
            assert(planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaTyArr,noDrv,plan) &&
                   plan.ops[0].src.id==4u && plan.ops[0].dst.id==4u &&
                   plan.ops[0].src.offset==0u && plan.ops[0].dst.offset==16384u);
            // Overlapping slice byte range (dstOff=8192 inside [0..16384)) still refuses!
            tcmd[21]=8192;
            assert(!planBlitsEx(tlist,sizeof(tlist),tcmd,sizeof(tcmd),metaTyArr,noDrv,plan));
            tlist[10+3*22+6]=64u*256u;
            tcmd[21]=0;
        }

        // Disjoint same-buffer 1D copy succeeds, overlapping same-buffer 1D copy refuses!
        U32 s1Cmd[45]={};
        s1Cmd[0]=0x10000; s1Cmd[1]=28;
        s1Cmd[7]=0x30003; s1Cmd[8]=112;
        s1Cmd[15]=16; s1Cmd[16]=16; // src=dst=slot2(id3)
        tlist[10+2*22+18]=0x15;
        s1Cmd[17]=0; s1Cmd[18]=64; s1Cmd[19]=2; s1Cmd[20]=64;
        s1Cmd[21]=64; s1Cmd[22]=64; s1Cmd[23]=2; s1Cmd[24]=64;
        s1Cmd[25]=GenFmtR8Uint; s1Cmd[26]=(1u<<16); s1Cmd[27]=0u;
        s1Cmd[33]=64; s1Cmd[34]=1;
        s1Cmd[35]=0x10001; s1Cmd[36]=40; s1Cmd[38]=56; s1Cmd[39]=1;
        assert(planBlitsEx(tlist,sizeof(tlist),s1Cmd,sizeof(s1Cmd),metaTy,noDrv,plan) &&
               plan.ops[0].src.id==3u && plan.ops[0].dst.id==3u && plan.ops[0].dst.offset==64u);
        s1Cmd[21]=32; // overlaps [0..64)
        assert(!planBlitsEx(tlist,sizeof(tlist),s1Cmd,sizeof(s1Cmd),metaTy,noDrv,plan));

        // packUniformClearDword: A8Unorm, R16Unorm, RG16Unorm, R16Float, RG16Float
        U32 fDw=0u;
        assert(packUniformClearDword(0.0f,0.0f,0.0f,0.5f,0,0,0,0x3F000000u,GenFmtA8Unorm,fDw) && fDw==0x80808080u);
        assert(packUniformClearDword(1.0f,0.0f,0.0f,1.0f,0x3F800000u,0,0,0x3F800000u,GenFmtR16Unorm,fDw) && fDw==0xFFFFFFFFu);
        assert(packUniformClearDword(1.0f,0.0f,0.0f,1.0f,0x3F800000u,0,0,0x3F800000u,GenFmtRG16Unorm,fDw) && fDw==0x0000FFFFu);
        assert(packUniformClearDword(1.0f,0.0f,0.0f,1.0f,0x3F800000u,0,0,0x3F800000u,GenFmtR16Float,fDw) && fDw==0x3C003C00u);
        assert(packUniformClearDword(1.0f,-0.5f,0.0f,1.0f,0x3F800000u,0xBF000000u,0,0x3F800000u,GenFmtRG16Float,fDw) && fDw==0xB8003C00u);

        // Wave 64: MTLHeap-backed blits (0x30001 same-heap disjoint TileY->TileY + opType=1 heap buf->heap tex,
        // 0x30002 fill + 0x30003 copy on MTLHeap DriverStorage buffers, and planRenderClear on MTLHeap RT with rtAcc=0x23)!
        {
            U32 hSsh[64]={};
            // SSH@0x00: 32x32 BGRA8 TileY pitch=128 off=0x0000 (4096 bytes)
            hSsh[0]=(1u<<29)|(GenFmtBGRA8Unorm<<18)|(3u<<12);
            hSsh[2]=(31u<<16)|31u; hSsh[3]=127u; hSsh[8]=0x0000u;
            // SSH@0x40: 32x32 BGRA8 TileY pitch=128 off=0x4000 (4096 bytes)
            hSsh[16+0]=(1u<<29)|(GenFmtBGRA8Unorm<<18)|(3u<<12);
            hSsh[16+2]=(31u<<16)|31u; hSsh[16+3]=127u; hSsh[16+8]=0x4000u;
            // SSH@0x80: linear buffer pitch=128 off=0x8000 (for opType=1 buf->tex)
            hSsh[32+3]=127u; hSsh[32+8]=0x8000u;
            float hVb[24]={
                32.0f,32.0f,1.0f,1.0f, 0.0f,0.0f,32.0f,32.0f,
                 0.0f,32.0f,0.0f,1.0f, 0.0f,0.0f, 0.0f,32.0f,
                 0.0f, 0.0f,0.0f,0.0f, 0.0f,0.0f, 0.0f, 0.0f,
            };
            unsigned char heapBacking[65536]={};
            auto metaNone=[](U32)->ResourceMeta { return {}; };
            auto drvHeap=[&](U32 id, U32 &len)->const unsigned char * {
                if (id==11) { len=sizeof(batchBuf); return reinterpret_cast<const unsigned char *>(batchBuf); }
                if (id==12) { len=sizeof(hVb); return reinterpret_cast<const unsigned char *>(hVb); }
                if (id==13) { len=sizeof(hSsh); return reinterpret_cast<const unsigned char *>(hSsh); }
                if (id==40) { len=sizeof(heapBacking); return heapBacking; }
                len=0; return nullptr;
            };
            U32 hList[10+8*22]={2,0,1,0x80000000u|(40+8*88),3,0,0,184,8,8};
            hList[10+0*22]=11; hList[10+1*22]=12;
            hList[10+2*22]=14; hList[10+3*22]=13; hList[10+4*22]=15; // inst=14, ssh=13, dyn=15
            hList[10+6*22]=40; hList[10+6*22+6]=65536u; hList[10+6*22+18]=0x05; // same MTLHeap id=40!
            U32 hCmd[46]={
                0x10000,28,0,0,0,0,0,
                0x10003,32,5,16,32,24,40,0, // instRef=16(id14), dynRef=32(id15), sshRef=24(id13)
                0x30001,56,8,24,0,0,0,0, 48,48,0x00,0x40,0,0x30000,
                0x10005,28,10,1,8,0,96,
                0x10001,40,51,60,1,0,0,0,0,0
            };
            // Same-heap disjoint TileY->TileY copy (0x0000 -> 0x4000) succeeds!
            assert(planBlitsEx(hList,sizeof(hList),hCmd,sizeof(hCmd),metaNone,drvHeap,plan) &&
                   plan.count==1u && plan.ops[0].src.id==40u && plan.ops[0].dst.id==40u &&
                   plan.ops[0].src.offset==0x0000u && plan.ops[0].dst.offset==0x4000u &&
                   plan.ops[0].srcIsTileY && plan.ops[0].dstIsTileY &&
                   plan.ops[0].srcIsHeapBacking && plan.ops[0].dstIsHeapBacking);
            // Negative control: overlapping offsets on same MTLHeap (0x0000 vs 0x0000) MUST refuse!
            hSsh[16+8]=0x0000u;
            assert(!planBlitsEx(hList,sizeof(hList),hCmd,sizeof(hCmd),metaNone,drvHeap,plan));
            hSsh[16+8]=0x4000u;
            // Negative control: binding state heap (ssh=13, slot 3) as src MUST refuse!
            hCmd[23]=24u;
            assert(!planBlitsEx(hList,sizeof(hList),hCmd,sizeof(hCmd),metaNone,drvHeap,plan));
            hCmd[23]=48u;
            // opType=1: MTLHeap linear buffer (@0x8000) -> MTLHeap TileY tex (@0x4000) on same heap!
            hCmd[25]=0x80u; hCmd[26]=0x40u; hCmd[28]=0x10000u;
            assert(planBlitsEx(hList,sizeof(hList),hCmd,sizeof(hCmd),metaNone,drvHeap,plan) &&
                   plan.count==1u && !plan.ops[0].srcIsTileY && plan.ops[0].dstIsTileY &&
                   plan.ops[0].src.offset==0x8000u && plan.ops[0].dst.offset==0x4000u &&
                   plan.ops[0].srcIsHeapBacking && plan.ops[0].dstIsHeapBacking);
            // Wave 123: Mixed 0x30003 + 0x10003 + (0x30001 + 0x10005) in one sub-segment (Maps R#6..R#15)!
            {
                U32 mCmd[7+28+8+14+7+10]={};
                U32 p=0;
                mCmd[p++]=0x10000; mCmd[p++]=28; mCmd[p++]=0; mCmd[p++]=0; mCmd[p++]=0; mCmd[p++]=0; mCmd[p++]=0;
                // 0x30003: linear heap buf @0x8000 -> @0xA000 (64x1 = 64B)
                mCmd[p++]=0x30003; mCmd[p++]=112; mCmd[p++]=0; mCmd[p++]=0x10007u; mCmd[p++]=0; mCmd[p++]=0; mCmd[p++]=0; mCmd[p++]=0;
                mCmd[p++]=48; mCmd[p++]=48;
                mCmd[p++]=0x8000u; mCmd[p++]=64; mCmd[p++]=2; mCmd[p++]=64;
                mCmd[p++]=0xA000u; mCmd[p++]=64; mCmd[p++]=2; mCmd[p++]=64;
                mCmd[p++]=GenFmtR8Uint; mCmd[p++]=(1u<<16); mCmd[p++]=0; mCmd[p++]=0;
                mCmd[p++]=0; mCmd[p++]=0; mCmd[p++]=0; mCmd[p++]=0; mCmd[p++]=64; mCmd[p++]=1;
                // 0x10003 + 0x30001 + 0x10005 (opType=1 heap buf @0x8000 -> TileY @0x4000)
                mCmd[p++]=0x10003; mCmd[p++]=32; mCmd[p++]=5; mCmd[p++]=16; mCmd[p++]=32; mCmd[p++]=24; mCmd[p++]=40; mCmd[p++]=0;
                mCmd[p++]=0x30001; mCmd[p++]=56; mCmd[p++]=8; mCmd[p++]=24; mCmd[p++]=0; mCmd[p++]=0; mCmd[p++]=0; mCmd[p++]=0;
                mCmd[p++]=48; mCmd[p++]=48; mCmd[p++]=0x80u; mCmd[p++]=0x40u; mCmd[p++]=0; mCmd[p++]=0x10000u;
                mCmd[p++]=0x10005; mCmd[p++]=28; mCmd[p++]=10; mCmd[p++]=1; mCmd[p++]=8; mCmd[p++]=0; mCmd[p++]=96;
                mCmd[p++]=0x10001; mCmd[p++]=40; mCmd[p++]=51; mCmd[p++]=60; mCmd[p++]=1;
                hList[7]=sizeof(mCmd);
                assert(planBlitsEx(hList,sizeof(hList),mCmd,sizeof(mCmd),metaNone,drvHeap,plan) &&
                       plan.count==2u && plan.ops[0].dst.offset==0xA000u &&
                       !plan.ops[1].srcIsTileY && plan.ops[1].dstIsTileY && plan.ops[1].dst.offset==0x4000u);
                hList[7]=sizeof(hCmd);
            }
            // 0x30002 fill + 0x30003 linear copy on MTLHeap DriverStorage buffer (id=40)!
            U32 hbList[10+4*22]={2,0,1,0x80000000u|(40+4*88),3,0,0,228,4,4};
            hbList[10+0*22]=11; hbList[10+1*22]=12;
            hbList[10+2*22]=40; hbList[10+2*22+6]=65536u; hbList[10+2*22+18]=0x15;
            U32 hbCmd[]={
                0x10000,28,0,0,0,0,0,
                0x30002,48,0,16,0xAA55CC33u,16384,0,4,0,0,64,1,
                0x30003,112,0,0,0,0,0,0,16,16,0,256,2,256,1024,256,2,256,GenFmtR8Uint,0x10000,
                0,0,0,0,0,0,256,1,
                0x10001,40,0,56,1,0,0,0,0,0
            };
            assert(planBlitsEx(hbList,sizeof(hbList),hbCmd,sizeof(hbCmd),metaNone,drvHeap,plan) &&
                   plan.count==2u && plan.ops[0].dstIsHeapBacking &&
                   plan.ops[1].srcIsHeapBacking && plan.ops[1].dstIsHeapBacking &&
                   plan.ops[1].dst.offset==1024u);
            // planRenderClear (176B) targeting MTLHeap TileY RT @0x4000 with rtAcc=0x23!
            float clrVb[24]={
                32.0f,32.0f,0.0f,1.0f, 1.0f,0.0f,0.0f,1.0f,
                 0.0f,32.0f,0.0f,1.0f, 1.0f,0.0f,0.0f,1.0f,
                 0.0f, 0.0f,0.0f,1.0f, 1.0f,0.0f,0.0f,1.0f,
            };
            auto drvClr=[&](U32 id, U32 &len)->const unsigned char * {
                if (id==11) { len=sizeof(batchBuf); return reinterpret_cast<const unsigned char *>(batchBuf); }
                if (id==12) { len=sizeof(clrVb); return reinterpret_cast<const unsigned char *>(clrVb); }
                if (id==13) { len=sizeof(hSsh); return reinterpret_cast<const unsigned char *>(hSsh); }
                if (id==40) { len=sizeof(heapBacking); return heapBacking; }
                len=0; return nullptr;
            };
            U32 hcList[10+8*22]={2,0,1,0x80000000u|(40+8*88),3,0,0,176,8,8};
            hcList[10+0*22]=11; hcList[10+1*22]=12;
            hcList[10+2*22]=14; hcList[10+3*22]=13; hcList[10+4*22]=15;
            hcList[10+6*22]=40; hcList[10+6*22+6]=65536u; hcList[10+6*22+18]=0x23u;
            U32 hcCmd[44]={
                0x10000,28,0,0,0,0,0,
                0x10005,28,10,1,8,0,96,
                0x10003,32,5,16,32,24,40,0,
                0x10004,48,0,0,1,0,0,0, 48,0x40,0,0,
                0x10001,40,51,60,1,0,0,0,0,0
            };
            assert(planBlitsEx(hcList,sizeof(hcList),hcCmd,sizeof(hcCmd),metaNone,drvClr,plan) &&
                   plan.count==1u && plan.ops[0].dst.id==40u && plan.ops[0].dst.offset==0x4000u &&
                   plan.ops[0].dstIsHeapBacking && plan.ops[0].fill==0xFFFF0000u);
        }
    }

    // ResourceRequest + IOSurfaceResource parsing tests.
    unsigned char raw[IntelRequestBytes]={};
    ResourceRequest r{};
    r.shape=0x01000101; r.options=0x470; r.length=PoolBytes;
    auto parse=[&]() {
        std::memcpy(raw,&r,sizeof(r));
        ResourceRequest out={};
        return parseResource(raw,sizeof(raw),out);
    };
    assert(parse());
    r.length++;
    assert(!parse());
    r.length=Page; r.external=1;
    assert(!parse());
    r.external=0; r.kind=0x82;
    assert(!parse());
    r.kind=0; r.shape=0x04000101; r.options=0x430;
    assert(parse() && !parseResource(raw,sizeof(raw)-1,r));

    // IOSurface kind=0x82 request parsing positive + negative controls.
    std::memset(raw,0,sizeof(raw));
    writeReqWord(raw,0x000,IOSurfaceKind);
    writeReqWord(raw,0x008,(100u<<16)|200u);
    writeReqWord(raw,0x00c,1u);
    writeReqWord(raw,0x020,ColorShape);
    writeReqWord(raw,0x024,DriverStorage);
    writeReqWord(raw,0x040,47u);
    writeReqWord(raw,0x070,1024u);
    writeReqWord(raw,0x080,(4u<<16)|1u);
    writeReqWord(raw,0x084,0x000300c0u);
    writeReqWord(raw,0xe78,1024u);
    writeReqWord(raw,0xe80,GenFmtBGRA8Unorm);
    SurfaceRequest sr={};
    assert(parseIOSurfaceResource(raw,sizeof(raw),sr) && sr.surfaceID==47 && sr.width==200 &&
           sr.height==100 && sr.pitch==1024 && sr.bpp==4 && sr.genFormat==GenFmtBGRA8Unorm && sr.allocBytes==102400);
    writeReqWord(raw,0x070,512u); // pitch < width*bpp
    assert(!parseIOSurfaceResource(raw,sizeof(raw),sr));
    writeReqWord(raw,0x070,1024u);
    writeReqWord(raw,0xe80,GenFmtRGBA8Unorm); // tail format mismatch
    assert(!parseIOSurfaceResource(raw,sizeof(raw),sr));

    std::puts("PASS blit ranges, 2D textures, IOSurface, render clear, sync, multi-submit and bounds");
}

static void testGen11Translate() {
    const std::string sample=
        "L0:\n"
        "(W) mov (8|M0) r2.0<1>:ud r0.0<1;1,0>:ud\n"
        "(W) or (1|M0) cr0.0<1>:ud cr0.0<0;1,0>:ud 0x4C0:uw {Switch}\n"
        "(W) mul (1|M0) r3.0<1>:d r6.0<0;1,0>:d r2.1<0;1,0>:d {Compacted}\n"
        "(W) mov (1|M0) r8.0<1>:uq r4.3<0;1,0>:uq\n"
        "(W) mov (1|M0) dbg0.0<1>:ud 0:w {Switch}\n"
        "    add (8|M0) r9.0<1>:q r4.0<0;1,0>:q r5.0<8;8,1>:d\n"
        "    send (8|M0) r11:d r9:f 0xC 0x041401FF // read\n"
        "    sends (8|M0) null:ud r7 r11 0x4C 0x040681FF // write\n"
        "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
    const U32 curbe[24]={0x03400000u,0u,0x03401000u,0u,0u,0u,0u,0u, 0,0,0,0,0,0,0,0, 16u,1u,1u,0,0,0,0,0};
    std::string out;
    assert(translateGen11ToGen12Asm(sample,curbe,24,2,1,out));
    assert(out.find("cr0.0")==std::string::npos && out.find("dbg0.0")==std::string::npos);
    assert(out.find("{Switch}")==std::string::npos && out.find("{Compacted}")==std::string::npos);
    assert(out.find("mul (1|M0) r122.0<1>:ud r6.0<0;1,0>:uw r2.3<0;1,0>:uw")!=std::string::npos);
    assert(out.find("shl (1|M0) r122.0<1>:ud r122.0<0;1,0>:ud 16:uw")!=std::string::npos);
    assert(out.find("mul (1|M0) r122.1<1>:ud r6.0<0;1,0>:ud r2.2<0;1,0>:uw")!=std::string::npos);
    assert(out.find("add (1|M0) r3.0<1>:ud r122.1<0;1,0>:ud r122.0<0;1,0>:ud")!=std::string::npos);
    assert(out.find("mov (1|M0) r8.0<1>:ud r4.6<0;1,0>:ud")!=std::string::npos);
    assert(out.find("mov (1|M0) r8.1<1>:ud r4.7<0;1,0>:ud")!=std::string::npos);
    assert(out.find("add (4|M0) r9.0<2>:ud r4.0<0;1,0>:ud r5.0<4;4,1>:ud")!=std::string::npos);
    assert(out.find("mov (4|M0) r9.1<2>:ud r4.1<0;1,0>:ud")!=std::string::npos);
    assert(out.find("add (4|M4) r10.0<2>:ud r4.0<0;1,0>:ud r5.4<4;4,1>:ud")!=std::string::npos);
    assert(out.find("mov (4|M4) r10.1<2>:ud r4.1<0;1,0>:ud")!=std::string::npos);
    assert(out.find("send.dc1 (8|M0) r11 r9 null 0x0 0x041401FF")!=std::string::npos);
    assert(out.find("send.dc1 (8|M0) null r7 r11 0x40 0x040681FF")!=std::string::npos);
    assert(out.find("send.ts (8|M0) null r127 null 0x0 0x02000010 {EOT}")!=std::string::npos);
    // Verify Gen11 (mul acc0, mach) 32x32->32 idiom lowers with zero mach instructions!
    const std::string mulMach=
        "(W) mul (8|M0) acc0.0<1>:d r12.0<0;1,0>:d r7.0<2;1,0>:uw\n"
        "mach (8|M0) r13.0<1>:d r12.0<0;1,0>:d r7.0<8;8,1>:d\n"
        "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
    assert(translateGen11ToGen12Asm(mulMach,curbe,24,1,32,out));
    assert(out.find("mach")==std::string::npos);
    assert(out.find("mul (8|M0) acc0.0<1>:ud r12.0<0;1,0>:ud r7.0<16;8,2>:uw")!=std::string::npos);
    assert(out.find("mul (8|M0) r122.0<1>:ud r12.0<0;1,0>:uw r7.1<16;8,2>:uw")!=std::string::npos);
    assert(out.find("shl (8|M0) r122.0<1>:ud r122.0<8;8,1>:ud 16:uw")!=std::string::npos);
    assert(out.find("add (8|M0) r13.0<1>:ud acc0.0<8;8,1>:ud r122.0<8;8,1>:ud")!=std::string::npos);
    // Negative controls: missing EOT, unknown SFID, standalone mach, flagged 32x32 mul, out-of-SIMD width must refuse.
    assert(!translateGen11ToGen12Asm("(W) mov (8|M0) r2.0<1>:ud r0.0<1;1,0>:ud\n",curbe,24,1,1,out));
    assert(!translateGen11ToGen12Asm("(W) send (8|M0) null r127:f 0x2F 0x02000010 {EOT}\n",curbe,24,1,1,out));
    assert(!translateGen11ToGen12Asm("mach (8|M0) r13.0<1>:d r12.0<0;1,0>:d r7.0<8;8,1>:d\n(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n",curbe,24,1,1,out));
    assert(!translateGen11ToGen12Asm("mul (8|M0) (lt)f0.0 r13.0<1>:d r12.0<8;8,1>:d r7.0<8;8,1>:d\n(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n",curbe,24,1,1,out));
    assert(!translateGen11ToGen12Asm("mul (8|M0) (lt)f0.0 r13.0<1>:ud r12.0<8;8,1>:ud 0x00030005:ud\n(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n",curbe,24,1,1,out));
    assert(!translateGen11ToGen12Asm("add (16|M0) r10.0<1>:d r6.0<0;1,0>:d r1.0<16;16,1>:uw\n(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n",curbe,24,1,1,out));
    assert(!translateGen11ToGen12Asm("add (8|M16) r37.0<1>:d r37.0<8;8,1>:d r12.0<8;8,1>:d\n(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n",curbe,24,1,1,out));
    // SIMD16 control-flow translation (jmpi/break/while + M8 mach lowering) succeeds when simd16=true.
    const std::string simd16Sample=
        "L0:\n"
        "(W&~f0.1) jmpi L40\n"
        "L40:\n"
        "(W) mul (8|M8) acc0.0<1>:d r14.0<0;1,0>:d r10.0<2;1,0>:uw\n"
        "mach (8|M8) r45.0<1>:d r14.0<0;1,0>:d r10.0<8;8,1>:d\n"
        "sends (16|M0) null:w r46 r34 0x8C 0x080691FF\n"
        "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
    assert(!translateGen11ToGen12Asm(simd16Sample,curbe,24,1,64,out,false));
    assert(translateGen11ToGen12Asm(simd16Sample,curbe,24,1,64,out,true));
    assert(out.find("mach")==std::string::npos && out.find("jmpi L40")!=std::string::npos &&
           out.find("send.dc1 (16|M0) null r46 r34 0x80 0x080691FF")!=std::string::npos);
    // 3D Gen11 VS + PS translation rules (URB write, VS A64 buffer read, PS sampler BTI remap, GRF prologues).
    const std::string vsSample=
        "L0:\n"
        "(W) mov (1|M0) dbg0.0<1>:ud 0:w {Switch}\n"
        "send (8|M0) r114:f r0:f 0xC 0x02406001\n"
        "sends (8|M0) null:ud r1 r6 0x206 0x02080007\n"
        "sends (8|M0) null:ud r127 r119 0x226 0x02080027 {EOT}\n";
    RenderTranslateOptions vsOpts={1u,1u,0x03500000u,1u,0u};
    assert(translateGen11RenderShaderAsm(vsSample,true,vsOpts,out));
    assert(out.find("L_IGGT_VS_PROLOGUE:")==std::string::npos); // Stage 4 delivers exact vsConstGrfs=1 -> r3 directly!
    assert(out.find("0x03500000:ud")!=std::string::npos);
    assert(out.find("send.dc1 (8|M0) r114 r100 null 0x0 0x044460ff")!=std::string::npos);
    assert(out.find("send.urb (8|M0) null r127 r119 0x200 0x02080027 {EOT}")!=std::string::npos);
    RenderTranslateOptions vsZeroC={0u,1u,0x03500000u,1u,0u};
    assert(translateGen11RenderShaderAsm(vsSample,true,vsZeroC,out));
    assert(out.find("mov (8|M0) r2.0<1>:ud r4.0<8;8,1>:ud")!=std::string::npos);
    assert(out.find("mov (8|M0) r5.0<1>:ud r7.0<8;8,1>:ud")!=std::string::npos);
    RenderTranslateOptions vsNoBuf={1u,1u,0u,0u,0u};
    assert(!translateGen11RenderShaderAsm(vsSample,true,vsNoBuf,out));
    const std::string psSample=
        "L0:\n"
        "(W) mad (8|M0) acc0.0<1>:nf r5.3<0;0>:f r2.0<8;1>:f r5.0<0>:f\n"
        "sends (8|M0) r6:f r0 r123 0x42 0x02420011\n"
        "sendsc (8|M0) null:ud r124 null 0x25 0x08031400 {EOT}\n";
    RenderTranslateOptions psOpts={1u,1u,0u,0u,0x11u};
    assert(translateGen11RenderShaderAsm(psSample,false,psOpts,out));
    assert(out.find("L_IGGT_PS_PROLOGUE:")==std::string::npos);
    assert(out.find("send.smpl (8|M0) r6 r0 r123 0x40 0x02420001")!=std::string::npos);
    assert(out.find("sendc.rc (8|M0) null r124 null 0x0 0x08031400 {EOT}")!=std::string::npos);
    RenderTranslateOptions psShifted={1u,1u,0u,0u,0x11u,false,0u,6u};
    assert(translateGen11RenderShaderAsm(psSample,false,psShifted,out));
    assert(out.find("mov (8|M0) r8.0<1>:ud r6.0<8;8,1>:ud")!=std::string::npos);
    assert(out.find("mov (8|M0) r7.0<1>:ud r5.0<8;8,1>:ud")!=std::string::npos);
    assert(out.find("mov (8|M0) r6.0<1>:ud r4.0<8;8,1>:ud")!=std::string::npos);
    // QuartzCore 3-element HW vertex fetch (pos+uv+col) & 2-attribute PS prologue (r8..r11 <- r4..r7) + TileY math!
    RenderTranslateOptions qcVs3={3u,2u,0x03500000u,0u,0u,true,3u,0u};
    const std::string qcVsSample="L0:\nsends (8|M0) null:ud r127 r119 0x226 0x02080007 {EOT}\n";
    assert(translateGen11RenderShaderAsm(qcVsSample,true,qcVs3,out));
    assert(out.find("shl (8|M0) r102.0<1>:ud r5.0<8;8,1>:ud 6:ud")!=std::string::npos);
    assert(out.find("send.dc1 (8|M0) r5 r100 null 0x0 0x044460FF")!=std::string::npos);
    assert(out.find("send.dc1 (8|M0) r9 r100 null 0x0 0x04246CFF")!=std::string::npos);
    assert(out.find("send.dc1 (8|M0) r11 r100 null 0x0 0x044460FF")!=std::string::npos);
    RenderTranslateOptions qcPs2={0u,2u,0u,0u,0u,false,0u,8u};
    const std::string qcPsSample="L0:\nsendsc (8|M0) null:ud r124 null 0x25 0x48031400 {EOT}\n";
    assert(translateGen11RenderShaderAsm(qcPsSample,false,qcPs2,out));
    assert(out.find("mov (8|M0) r11.0<1>:ud r7.0<8;8,1>:ud")!=std::string::npos);
    assert(out.find("mov (8|M0) r8.0<1>:ud r4.0<8;8,1>:ud")!=std::string::npos);
    assert(tileYOffset(0,0,1024)==0 && tileYOffset(0,1,1024)==16 && tileYOffset(16,0,1024)==512 && tileYOffset(128,0,1024)==4096);
    // Liquid Glass 4-element HW VS + Gaussian blur scalar dc0 -> dc1 A64 read + BTI 0x12 remap!
    RenderTranslateOptions lgVs4={3u,3u,0x03500000u,0u,0u,true,4u,0u,0u,0u};
    assert(translateGen11RenderShaderAsm(qcVsSample,true,lgVs4,out));
    assert(out.find("send.dc1 (8|M0) r13 r100 null 0x0 0x044460FF")!=std::string::npos);
    const std::string blurPsSample=
        "L0:\n"
        "(W) send (1|M0) r77 r76:f 0xA 0x02110410\n"
        "sends (8|M0) r31:w r9 r10 0x42 0x42420012\n"
        "math.fdiv (8|M0) r81.0<1>:hf r81.0<8;8,1>:hf r86.0<8;8,1>:hf\n"
        "(W) send (1|M0) r88 r87:f 0xA 0x02110411\n"
        "sendsc (8|M0) null:ud r124 null 0x25 0x48031400 {EOT}\n";
    RenderTranslateOptions blurOpts={3u,1u,0u,0u,0x12u,false,0u,4u,0x03580000u,0x03581000u};
    assert(translateGen11RenderShaderAsm(blurPsSample,false,blurOpts,out));
    assert(out.find("L_IGGT_PS_PROLOGUE:")==std::string::npos);
    assert(out.find("math.inv (8|M0) r98.0<1>:hf r98.0<8;8,1>:hf")!=std::string::npos);
    assert(out.find("mul (8|M0) r81.0<1>:hf r81.0<8;8,1>:hf r98.0<8;8,1>:hf")!=std::string::npos);
    assert(out.find("send.dc1 (1|M0) r77 r100 null 0x0 0x041404ff")!=std::string::npos);
    assert(out.find("send.dc1 (1|M0) r88 r100 null 0x0 0x041404ff")!=std::string::npos);
    assert(out.find("send.smpl (8|M0) r31 r9 r10 0x40 0x42420001")!=std::string::npos);
    // Verify (2|M0) dc0 read + dc0 read targeting r100 automatically selects a collision-free GRF pair (r122..r123):
    const std::string blurPsR100=
        "L0:\n"
        "(W) send (2|M0) r101 r104:f 0xA 0x02110410\n"
        "(W) send (1|M0) r100 r97:f 0xA 0x02110411\n"
        "sendsc (8|M0) null:ud r124 null 0x25 0x48031400 {EOT}\n";
    assert(translateGen11RenderShaderAsm(blurPsR100,false,blurOpts,out));
    assert(out.find("send.dc1 (2|M0) r101 r122 null 0x0 0x041404ff")!=std::string::npos);
    assert(out.find("send.dc1 (1|M0) r100 r122 null 0x0 0x041404ff")!=std::string::npos);
    // SceneKit Lambert VE(2) {3,3} -> 0x043468FF xyz fetches into r6..r8 and r9..r11, plus 2-GRF normal move + grf=2 const move:
    RenderTranslateOptions scnVs={4u,1u,0x03500000u,0u,0u,true,2u,0u,0u,0u,0x33u};
    assert(translateGen11RenderShaderAsm(qcVsSample,true,scnVs,out));
    assert(out.find("send.dc1 (8|M0) r6 r100 null 0x0 0x043468FF")!=std::string::npos);
    assert(out.find("send.dc1 (8|M0) r9 r100 null 0x0 0x043468FF")!=std::string::npos);
    RenderTranslateOptions scnPs={1u,0u,0u,0u,0u,false,0u,2u,0u,0u,0u};
    const std::string scnConstPs="L0:\nmov (8|M0) r124.0<1>:f r2.0<0;1,0>:f\nsendsc (8|M0) null:ud r124 null 0x25 0x08031400 {EOT}\n";
    assert(translateGen11RenderShaderAsm(scnConstPs,false,scnPs,out));
    assert(out.find("mov (8|M0) r2.0<1>:ud r4.0<8;8,1>:ud")!=std::string::npos);

    // Wave 13/14: RenderBox/WindowServer 2344B VS (:q/:uq -> (4|M0)/(4|M4) preserving predicates + allowA64 gate),
    // single-RT PS bound at BTI 1 (456B/904B -> BTI 0), branched dual-RT PS (RT0 + RT1 -> BTI 2 SURFTYPE_NULL),
    // and RT read (msgType 0x0D) rejection!
    {
        const std::string vsA64Sample=
            "L0:\n"
            "(W) add (1|M0) r2.2<1>:q r2.1<0;1,0>:q 32:w\n"
            "mov (8|M0) r55.0<1>:uq r2.2<0;1,0>:uq\n"
            "add (8|M0) r9.0<1>:q r55.0<4;4,1>:q r8.0<8;8,1>:d\n"
            "send (8|M0) r11:d r9:f 0xC 0x041401FF\n"
            "(~f0.0) mov (8|M0) r55.0<1>:uq r9.0<4;4,1>:uq\n"
            "sends (8|M0) null:ud r127 r119 0x226 0x02080027 {EOT}\n";
        RenderTranslateOptions vsA64Off={3u,6u,0x03400000u,1u,0u,false,0u,0u,0u,0u,0u,false};
        assert(!translateGen11RenderShaderAsm(vsA64Sample,true,vsA64Off,out)); // allowA64=false must reject!
        RenderTranslateOptions vsA64On={3u,6u,0x03400000u,1u,0u,false,0u,0u,0u,0u,0u,true};
        assert(translateGen11RenderShaderAsm(vsA64Sample,true,vsA64On,out));
        assert(out.find("L_IGGT_VS_PROLOGUE:")==std::string::npos); // exact vsConstGrfs=3 delivers r5..r8 directly!
        assert(out.find("(~f0.0) mov (4|M0) r55.0<2>:ud r9.0<8;4,2>:ud")!=std::string::npos);
        assert(out.find("(~f0.0) mov (4|M4) r56.0<2>:ud r10.0<8;4,2>:ud")!=std::string::npos);
        assert(out.find("send.dc1 (8|M0) r11 r9 null 0x0 0x041401ff")!=std::string::npos);

        // 32x32 integer multiply lowering in Render shaders ((1|M0) + (8|M0) exact A*B_lo + ((A_lo*B_hi)<<16))
        // plus 6-GRF VS push constants (vsConstGrfs=6 -> vidReg=r8)!
        const std::string vsMul32=
            "L0:\n"
            "(W) mul (1|M0) r3.0<1>:ud r2.0<0;1,0>:ud r2.1<0;1,0>:ud\n"
            "mul (8|M0) r10.0<1>:d r11.0<8;8,1>:d r12.0<8;8,1>:d\n"
            "sends (8|M0) null:ud r127 r119 0x226 0x02080027 {EOT}\n";
        RenderTranslateOptions vs6Opts={6u,1u,0x03500000u,0u,0u,true,2u,0u};
        assert(translateGen11RenderShaderAsm(vsMul32,true,vs6Opts,out));
        assert(out.find("shl (8|M0) r102.0<1>:ud r8.0<8;8,1>:ud 6:ud")!=std::string::npos); // vidReg = 2 + 6 = r8!
        assert(out.find("shl (1|M0) r98.0<1>:ud r98.0<0;1,0>:ud 16:uw")!=std::string::npos);
        assert(out.find("mul (8|M0) r100.0<1>:ud r11.0<16;8,2>:uw r12.1<16;8,2>:uw")!=std::string::npos);
        assert(out.find("add (8|M0) r10.0<1>:ud r101.0<8;8,1>:ud r100.0<8;8,1>:ud")!=std::string::npos);
        // Negative control: 32x32 mul with flagMod must still be rejected cleanly
        const std::string vsBadMul="L0:\nmul (8|M0) (lt)f0.0 r10.0<1>:d r11.0<8;8,1>:d r12.0<8;8,1>:d\nsends (8|M0) null:ud r127 r119 0x226 0x02080027 {EOT}\n";
        assert(!translateGen11RenderShaderAsm(vsBadMul,true,vs6Opts,out));
        // Wave 123: 17-GRF / 32-GRF VS push constants (Maps VectorKit) deliver vidReg=r19/r34; 33 GRFs rejects!
        RenderTranslateOptions vs17Opts={17u,1u,0x03500000u,0u,0u,true,2u,0u};
        assert(translateGen11RenderShaderAsm(vsMul32,true,vs17Opts,out));
        assert(out.find("shl (8|M0) r102.0<1>:ud r19.0<8;8,1>:ud 6:ud")!=std::string::npos);
        RenderTranslateOptions vs33Opts={33u,1u,0x03500000u,0u,0u,true,2u,0u};
        assert(!translateGen11RenderShaderAsm(vsMul32,true,vs33Opts,out));
        // Wave 123: Gen11 -> Gen12p1 PS [[front_facing]] (r0.0<0;1,0>:w -> r1.2<0;1,0>:w before r0 clobber,
        // preserved after r0 clobber, and never touched in VS!)
        {
            const std::string psFf=
                "L0:\n"
                "(W) mov (1|M0) r2.0<1>:f r0.0<0;1,0>:w\n"
                "(W) cmp (8|M0) (ge)f0.0 null<1>:f r2.0<0;1,0>:f 0.0:f\n"
                "(W) add (8|M0) r0.0<1>:w r1.4<2;4,0>:uw 0x10101010:v\n"
                "(W) mov (1|M0) r3.0<1>:f r0.0<0;1,0>:w\n"
                "sendc (8|M0) null:ud r124 0x5 0x08031400 {EOT}\n";
            RenderTranslateOptions psOpts={};
            assert(translateGen11RenderShaderAsm(psFf,false,psOpts,out));
            assert(out.find("mov (1|M0) r2.0<1>:f r1.2<0;1,0>:w")!=std::string::npos);
            assert(out.find("mov (1|M0) r3.0<1>:f r0.0<0;1,0>:w")!=std::string::npos);
        }

        // Single-RT PS writing ONLY BTI 1 (456B/904B shape) -> remapped to RT0 (BTI 0)
        const std::string psOnlyRt1=
            "L0:\n"
            "sendsc (8|M0) null:ud r122 r124 0x125 0x440B1401 {EOT}\n";
        RenderTranslateOptions psDef={};
        assert(translateGen11RenderShaderAsm(psOnlyRt1,false,psDef,out));
        assert(out.find("sendc.rc (8|M0) null r122 r124 0x100 0x440b1400 {EOT}")!=std::string::npos);

        // Branched/predicated dual-RT PS (RT0 + RT1 EOT) -> RT0 stays BTI 0, RT1 remaps to BTI 2 (SURFTYPE_NULL)!
        const std::string psDualRt=
            "L0:\n"
            "(f0.0) sendc (8|M0) null r114:f 0x5 0x48030200\n"
            "sendsc (8|M0) null:ud r122 r124 0x125 0x440B1401 {EOT}\n";
        assert(translateGen11RenderShaderAsm(psDualRt,false,psDef,out));
        assert(out.find("(f0.0) sendc.rc (8|M0) null r114 null 0x0 0x48030200\n")!=std::string::npos);
        assert(out.find("sendc.rc (8|M0) null r122 r124 0x100 0x440b1402 {EOT}")!=std::string::npos);

        // 1936B PS programmable blend: RT0+RT1 reads + dc0 BTI 0x10 + :q/:uq A64 dc1 + sampler BTI 0x12 + predicated RT0 + RT1 EOT!
        const std::string psProgBlend=
            "L0:\n"
            "sendc (8|M0) r11 r5:f 0x5 0x044B4101\n"
            "(W) send (1|M0) r7 r4:f 0xA 0x02110410\n"
            "sendc (8|M0) r17 r21:f 0x5 0x044B4100\n"
            "(W) mov (1|M0) r4.1<1>:uq r8.1<0;1,0>:uq\n"
            "(W) add (1|M0) r4.1<1>:q r4.1<0;1,0>:q 16:w\n"
            "(W) send (1|M0) r34 r32:f 0xC 0x041408FF\n"
            "sends (8|M0) r50:w r48 r49 0x42 0x42320012\n"
            "(f0.0) sendc (8|M0) null r80:f 0x5 0x48030200\n"
            "sendsc (8|M0) null:ud r121 r123 0x165 0x440B1401 {EOT}\n";
        RenderTranslateOptions psPbOpts={4u,1u,0u,0u,0x12u,false,0u,0u,0x03500000u,0u,0u,true};
        bool hasRtRead=false;
        assert(translateGen11RenderShaderAsm(psProgBlend,false,psPbOpts,out,&hasRtRead) && hasRtRead);
        assert(out.find("sendc.rc (8|M0) r11 r5 null 0x0 0x044b4102")!=std::string::npos); // RT1 read -> SURFTYPE_NULL(BTI 2)
        assert(out.find("sendc.rc (8|M0) r17 r21 null 0x0 0x044b4100")!=std::string::npos); // RT0 read -> RT0(BTI 0)
        assert(out.find("send.smpl (8|M0) r50 r48 r49 0x40 0x42320001")!=std::string::npos); // BTI 0x12 -> TEX0(BTI 1)
        assert(out.find("sendc.rc (8|M0) null r121 r123 0x140 0x440b1402 {EOT}")!=std::string::npos); // RT1 write -> BTI 2

        // Wave 100: MRT1 RT1-only PS (RenderBox clip mask writing ONLY BTI 1!) must stay at BTI 2 when hasRt1=true
        // so it NEVER overwrites RT0 (BTI 0), AND split-send (16|M0) hdc.dc0 byte gathering read with non-adjacent src1!
        const std::string psRt1MaskOnly =
            "L0:\n"
            "(W&f0.1) sends (16|M0) r56:ud r37 r69 0x4A 0x02210511\n"
            "sendsc (8|M0) null:ud r122 r124 0x125 0x440B1401 {EOT}\n";
        RenderTranslateOptions rt1MaskOpts = {};
        rt1MaskOpts.psBuf1Va = 0x03510000u; rt1MaskOpts.psBuf1Bti = 0x11u;
        rt1MaskOpts.hasRt1 = true;
        assert(translateGen11RenderShaderAsm(psRt1MaskOnly, false, rt1MaskOpts, out));
        assert(out.find("add (8|M0) r125.0<2>:ud r125.0<16;8,2>:ud r37.0<8;8,1>:ud") != std::string::npos ||
               out.find("r37.0<8;8,1>:ud") != std::string::npos);
        assert(out.find("r69.0<8;8,1>:ud") != std::string::npos);
        assert(out.find("sendc.rc (8|M0) null r122 r124 0x100 0x440b1402 {EOT}") != std::string::npos); // BTI 1 -> RT1 (BTI 2)!
        assert(out.find("0x440b1400") == std::string::npos); // NEVER clobbers RT0!

        // Multi-texture PS (up to 4 packed Apple BTIs -> Stage 4 BTIs 1, 3, 4, 5 + samplers 0..3)!
        const std::string psMultiTex=
            "L0:\n"
            "sends (8|M0) r10:w r4 r5 0x42 0x42420011\n"
            "sends (8|M0) r14:w r4 r5 0x42 0x42420112\n"
            "sends (8|M0) r18:w r4 r5 0x42 0x42420202\n"
            "sends (8|M0) r22:w r4 r5 0x42 0x42420319\n"
            "sendsc (8|M0) null:ud r124 null 0x25 0x48031400 {EOT}\n";
        RenderTranslateOptions psMtOpts={};
        psMtOpts.psTexBti = 0x11u | (0x12u << 8) | (0x02u << 16) | (0x19u << 24);
        bool mtRtRead=true;
        assert(translateGen11RenderShaderAsm(psMultiTex,false,psMtOpts,out,&mtRtRead) && !mtRtRead);
        assert(out.find("send.smpl (8|M0) r10 r4 r5 0x40 0x42420001")!=std::string::npos);
        assert(out.find("send.smpl (8|M0) r14 r4 r5 0x40 0x42420103")!=std::string::npos);
        assert(out.find("send.smpl (8|M0) r18 r4 r5 0x40 0x42420204")!=std::string::npos);
        assert(out.find("send.smpl (8|M0) r22 r4 r5 0x40 0x42420305")!=std::string::npos);
        // Negative controls: unmapped BTI or samplerIdx >= 4 must be rejected!
        psMtOpts.psTexBti = 0x11u | (0x12u << 8) | (0x02u << 16); // missing 0x19
        assert(!translateGen11RenderShaderAsm(psMultiTex,false,psMtOpts,out));
        const std::string psBadSamp="L0:\nsends (8|M0) r10:w r4 r5 0x42 0x42420411\nsendsc (8|M0) null:ud r124 null 0x25 0x48031400 {EOT}\n";
        assert(!translateGen11RenderShaderAsm(psBadSamp,false,psMtOpts,out));
    }

    // CoreImage CISepiaTone SIMD32 compute shader: 64-bit imm add (:q + 64:w), M16/M24 lanes,
    // math.pow -> math.log + mul + math.exp, and typed surface write BTI 4!
    const std::string ciCsSample=
        "L0:\n"
        "(W) add (1|M0) r8.0<1>:q r7.0<0;1,0>:q 64:w\n"
        "(W) send (4|M0) r9 r8:f 0xC 0x021D08FF\n"
        "add (16|M16) r98.0<1>:d r5.0<0;1,0>:d r2.0<16;16,1>:uw\n"
        "(W) mad (2|M0) r47.0<1>:f r2.0<2;1>:f r38.0<2;1>:f r104.0<2;1>:f\n"
        "(~f1.0) if (32|M0) L2728 L2728\n"
        "(W) math.pow (4|M0) r17.0<1>:f (abs)r3.0<4;4,1>:f 4.166667e-01:f\n"
        "sends (8|M0) null:ud r50 r78 0x14C 0x02035004\n"
        "sends (8|M24) null:ud r53 r93 0x14C 0x02035004\n"
        "L2728:\n"
        "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
    // Must be REJECTED under SIMD8 and SIMD16, ACCEPTED under SIMD32!
    assert(!translateGen11ToGen12Asm(ciCsSample,curbe,4,1,1,out,false));
    assert(!translateGen11ToGen12Asm(ciCsSample,curbe,4,1,1,out,true));
    assert(translateGen11ToGen12Asm(ciCsSample,curbe,4,32,1,out,false,nullptr,nullptr,32u,true));
    assert(out.find("L_IGGT_PROLOGUE:")==std::string::npos);
    assert(out.find("mad (2|M0) r47.0<1>:f r2.0<1;1>:f r38.0<1;1>:f r104.0<1>:f")!=std::string::npos);
    assert(out.find("add (1|M0) r8.0<1>:ud r7.0<0;1,0>:ud 64:ud")!=std::string::npos);
    assert(out.find("mov (1|M0) r8.1<1>:ud r7.1<0;1,0>:ud")!=std::string::npos);
    assert(out.find("addc") == std::string::npos);
    assert(out.find("math.log (4|M0) r122.0<1>:f (abs)r3.0<4;4,1>:f")!=std::string::npos);
    assert(out.find("mul (4|M0) r122.0<1>:f r122.0<4;4,1>:f 4.166667e-01:f")!=std::string::npos);
    assert(out.find("math.exp (4|M0) r17.0<1>:f r122.0<4;4,1>:f")!=std::string::npos);
    assert(out.find("send.dc1 (8|M24) null r53 r93 0x140 0x02035004")!=std::string::npos);

    // 3D shader math.pow + (mul acc0, mach) lowering!
    const std::string ps3dMathSample=
        "L0:\n"
        "(W) mul (8|M0) acc0.0<1>:d r20.0<8;8,1>:d r21.0<2;1,0>:uw\n"
        "(W) mach (8|M0) r22.0<1>:d r20.0<8;8,1>:d r21.0<8;8,1>:d\n"
        "math.pow.sat (8|M0) r124.0<1>:f r20.0<8;8,1>:f 2.2:f\n"
        "sendsc (8|M0) null:ud r124 null 0x25 0x08031400 {EOT}\n";
    RenderTranslateOptions opt3dMath={0u,1u,0u,0u,0u,false,0u,4u,0u,0u,0u};
    assert(translateGen11RenderShaderAsm(ps3dMathSample,false,opt3dMath,out));
    assert(out.find("shl (8|M0) r98.0<1>:ud r98.0<8;8,1>:ud 16:uw")!=std::string::npos);
    assert(out.find("math.exp.sat (8|M0) r124.0<1>:f r98.0<8;8,1>:f")!=std::string::npos);
    // Verify RenderBox Gen11 math.invm + madm IEEE-754 float division macro lowers cleanly to Gen12p1!
    const std::string invmSample=
        "L0:\n"
        "math.invm (8|M0) (eo)f0.0 r12.mme0:f r11.nomme:f r14.nomme:f\n"
        "(~f0.0) if (8|M0) L560 L576\n"
        "madm (8|M0) r13.mme1:f r16.nomme:f r11.nomme:f r12.mme0:f\n"
        "L560:\nL576:\nendif (8|M0) L592\nL592:\n"
        "sendc (8|M0) null:ud r124 0x25 0x08031000 {EOT}\n";
    RenderTranslateOptions rbOpts{};
    std::string rbOut;
    assert(translateGen11RenderShaderAsm(invmSample,false,rbOpts,rbOut));
    assert(rbOut.find("math.invm")==std::string::npos && rbOut.find("madm")==std::string::npos);
    assert(rbOut.find("math.inv (8|M0)")!=std::string::npos && rbOut.find("f0.0<1>:uw 0xFFFF:uw")!=std::string::npos);
    // Negative control: bare madm without math.invm must be rejected!
    const std::string bareMadm=
        "L0:\n"
        "madm (8|M0) r13.mme1:f r16.nomme:f r11.nomme:f r12.mme0:f\n"
        "sendc (8|M0) null:ud r124 0x25 0x08031000 {EOT}\n";
    assert(!translateGen11RenderShaderAsm(bareMadm,false,rbOpts,rbOut));

    // Verify VS dc0 byte-gathering read (WindowServer 2344B VS) lowers cleanly to Tiger Lake dc1 A64!
    const std::string vsDc0Sample=
        "L0:\n"
        "(W) mov (2|M0) r9.0<1>:ud 0x400:uv\n"
        "(W) send (2|M0) r2 r9:f 0xA 0x02110801\n"
        "(W) send (8|M0) null r127 0x26 0x04030000 {EOT}\n";
    RenderTranslateOptions vsDc0Opts{};
    vsDc0Opts.vsBufBaseVa=0x03500000u; vsDc0Opts.vsBufBti=1u;
    std::string vsDc0Out;
    assert(translateGen11RenderShaderAsm(vsDc0Sample,true,vsDc0Opts,vsDc0Out));
    assert(vsDc0Out.find("send.dc1 (2|M0) r2 r")!=std::string::npos &&
           vsDc0Out.find("0x041408ff")!=std::string::npos);

    // Wave 14d: Gen11 lrp / lrp.sat, math.rsqrtm, SIMD16/32 math.invm scratch safety (<r124),
    // broadcast :q add in 3D Render, negative imm :q add in Compute, and VS HW A64 prologue r100/r102 dodge!
    {
        const std::string lrpRsqrtPs=
            "L0:\n"
            "lrp (8|M0) (sat)r10.0<1>:f r2.3<0;0>:f r12.0<8;1>:f -r13.0<0>:f\n"
            "math.rsqrtm (8|M0) (eo)f0.1 r20.mme0:f r14.nomme:f\n"
            "(~f0.1) if (8|M0) L100 L110\n"
            "madm (8|M0) r21.mme1:f r0.nomme:f r14.nomme:f r20.mme0:f\n"
            "L100:\nL110:\nendif (8|M0) L120\nL120:\n"
            "add (8|M0) r30.0<1>:q r4.1<0;1,0>:q r8.0<8;8,1>:d\n"
            "(W) add (1|M0) r32.0<1>:uq r4.2<0;1,0>:uq r5.3<0;1,0>:ud\n"
            "send (8|M0) r34:d r30:f 0xC 0x041401FF\n"
            "sendc (8|M0) null:ud r124 0x25 0x08031000 {EOT}\n";
        RenderTranslateOptions lrOpts={};
        lrOpts.allowA64=true;
        std::string lrOut;
        assert(translateGen11RenderShaderAsm(lrpRsqrtPs,false,lrOpts,lrOut));
        assert(lrOut.find("lrp")==std::string::npos && lrOut.find("rsqrtm")==std::string::npos && lrOut.find("madm")==std::string::npos);
        assert(lrOut.find("add (8|M0) r98.0<1>:f r12.0<8;8,1>:f r13.0<0;1,0>:f")!=std::string::npos); // --r13 folded!
        assert(lrOut.find("mad (8|M0) (sat)r10.0<1>:f -r13.0<0;0>:f r98.0<8;1>:f r2.3<0>:f")!=std::string::npos);
        assert(lrOut.find("math.rsqt (8|M0) r20.0<1>:f r14.0<8;8,1>:f")!=std::string::npos);
        assert(lrOut.find("f0.1<1>:uw 0xFFFF:uw")!=std::string::npos);
        assert(lrOut.find("add (4|M0) r30.0<2>:ud r4.2<0;1,0>:ud r8.0<4;4,1>:d")!=std::string::npos);
        assert(lrOut.find("add (4|M4) r31.0<2>:ud r4.2<0;1,0>:ud r8.4<4;4,1>:d")!=std::string::npos);
        assert(lrOut.find("add (1|M0) r32.0<1>:ud r4.4<0;1,0>:ud r5.3<0;1,0>:ud")!=std::string::npos);
        // Negative control: malformed lrp without regions must refuse cleanly (not pass raw lrp through!)
        assert(!translateGen11RenderShaderAsm("L0:\nlrp (8|M0) r10.0<1>:f 1.0:f r12.0<8;1>:f r13.0<1>:f\nsendc (8|M0) null:ud r124 0x25 0x08031000 {EOT}\n",false,lrOpts,lrOut));

        // Compute SIMD32 math.invm + lrp + negative immediate :q add (must allocate 4-GRF scratch < r124, NEVER clobber r126/r127!)
        const std::string compW14d=
            "L0:\n"
            "math.invm (32|M0) (eo)f0.0 r40.mme0:f r44.nomme:f r48.nomme:f\n"
            "madm (32|M0) r52.mme1:f r44.nomme:f r48.nomme:f r40.mme0:f\n"
            "lrp (16|M0) r20.0<1>:f r22.0<8;1>:f r24.0<8;1>:f r26.0<1>:f\n"
            "add (8|M0) r60.0<1>:q r4.0<0;1,0>:q -16:w\n"
            "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
        std::string cwOut;
        assert(translateGen11ToGen12Asm(compW14d,curbe,24,1,1,cwOut,false,nullptr,nullptr,32u,true));
        assert(cwOut.find("math.invm")==std::string::npos && cwOut.find("lrp")==std::string::npos);
        assert(cwOut.find("math.inv (32|M0) r120.0<1>:f")!=std::string::npos); // 4-GRF block r120..r123, never touches r126/r127!
        assert(cwOut.find("f0.0<1>:ud 0xFFFFFFFF:ud")!=std::string::npos);
        assert(cwOut.find("add (16|M0) r122.0<1>:f")!=std::string::npos); // 2-GRF even block r122..r123!
        assert(cwOut.find("add (4|M0) r60.0<2>:d r4.0<0;1,0>:d -16:d")!=std::string::npos);
        assert(cwOut.find("add (4|M4) r61.0<2>:d r4.0<0;1,0>:d -16:d")!=std::string::npos);

        // VS HW A64 prologue must dodge r100 and r102 when the shader body uses them!
        const std::string vsCollide=
            "L0:\n"
            "mov (8|M0) r100.0<1>:f r102.0<8;8,1>:f\n"
            "sends (8|M0) null:ud r127 r119 0x226 0x02080027 {EOT}\n";
        RenderTranslateOptions vsColOpts={4u,1u,0x03500000u,0u,0u,true,2u,0u};
        std::string vcOut;
        assert(translateGen11RenderShaderAsm(vsCollide,true,vsColOpts,vcOut));
        assert(vcOut.find("L_IGGT_VS_HW_A64_PROLOGUE:")!=std::string::npos);
        assert(vcOut.find("shl (8|M0) r102") == std::string::npos);
        assert(vcOut.find("mov (8|M0) r100.0<2>:ud") == std::string::npos);

        // Wave 131: VS HW A64 prologue (vsBufBaseVa + sentinel vsBufBti=0xFFFFFFFF) must keep
        // vertex fetch at vsBufBaseVa while routing BTI 1 storage reads to vsBuf1Va (Apple Maps VectorKit)!
        const std::string vsHwPlusBti=
            "L0:\n"
            "send (8|M0) r54:f r92:f 0xC 0x02406001\n"
            "sends (8|M0) null:ud r127 r119 0x226 0x02080027 {EOT}\n";
        RenderTranslateOptions hwBtiOpts={17u,4u,0x03500000u,0xFFFFFFFFu,0u,true,3u,0u};
        hwBtiOpts.vsBuf1Va = 0x03600000u;
        hwBtiOpts.vsBuf1Bti = 1u;
        std::string hwBtiOut;
        assert(translateGen11RenderShaderAsm(vsHwPlusBti,true,hwBtiOpts,hwBtiOut));
        assert(hwBtiOut.find("L_IGGT_VS_HW_A64_PROLOGUE:")!=std::string::npos);
        assert(hwBtiOut.find("0x03500000:ud")!=std::string::npos);
        assert(hwBtiOut.find("0x03600000:ud")!=std::string::npos);

        // Wave 132: (a) Compute 64-bit add :uq with non-zero aligned word subreg (WindowServer 1184B Liquid Glass compute);
        // (b) Predicated PS sendc.rc {EOT} split into predicated LastRT=0 write + unpredicated BTI 63 SURFTYPE_NULL {EOT}!
        const std::string wsGlassComp=
            "L0:\n"
            "(W) add (8|M0) r47.0<1>:uq r4.2<0;1,0>:uq r8.8<8;8,1>:w\n"
            "send (8|M0) null:ud r127:f 0x27 0x02000010 {EOT}\n";
        std::string wsGlassOut;
        assert(translateGen11ToGen12Asm(wsGlassComp,nullptr,0u,64u,1u,wsGlassOut,false,nullptr,nullptr,8u,true));
        assert(wsGlassOut.find("r8.8<4;4,1>:uw")!=std::string::npos &&
               wsGlassOut.find("r8.12<4;4,1>:uw")!=std::string::npos &&
               wsGlassOut.find(":uq")==std::string::npos);

        const std::string predEotPs=
            "L0:\n"
            "(W) mov (1|M0) f1.0<1>:uw 0x0:uw\n"
            "(f1.0) sendsc (8|M0) null:ud r124 null 0x25 0x48031400 {EOT}\n";
        std::string predEotOut;
        assert(translateGen11RenderShaderAsm(predEotPs,false,lrOpts,predEotOut));
        assert(predEotOut.find("(f1.0) sendc.rc (8|M0) null r124 null 0x0 0x48030400\n")!=std::string::npos);
        assert(predEotOut.find("(W) sendc.rc (8|M0) null r124 null 0x0 0x4803143f {EOT}\n")!=std::string::npos);
        assert(predEotOut.find("(f1.0) sendc.rc (8|M0) null r124 null 0x0 0x48031400 {EOT}")==std::string::npos);

        // Wave 133: VS hardware texture sampler (send.smpl) preserves BTI 1..62 + sampler 0..3 and sinks out-of-range BTI -> 63!
        const std::string vsSmplSrc=
            "L0:\n"
            "sends (8|M0) r24:f r23 r112 0x42 0x02438103\n"
            "sends (8|M0) r17:w r16 r115 0x42 0x42438540\n"
            "sends (8|M0) null:ud r127 r119 0x226 0x02080027 {EOT}\n";
        std::string vsSmplOut;
        RenderTranslateOptions vsSmplOpts={2u,1u,0u,0u,0u,false,0u,0u};
        assert(translateGen11RenderShaderAsm(vsSmplSrc,true,vsSmplOpts,vsSmplOut));
        assert(vsSmplOut.find("send.smpl (8|M0) r24 r23 r112 0x40 0x02438103")!=std::string::npos);
        assert(vsSmplOut.find("send.smpl (8|M0) r17 r16 r115 0x40 0x4243803f")!=std::string::npos);

        // Wave 14e: shared :q/:uq pointer ops (in-place sign-extend mov :q :d, zero-extend mov :uq :ud,
        // conditional sel :uq, small shl :uq, and 3D Render 64-bit add :q :q :q + negative control)!
        const std::string qOpsPs=
            "L0:\n"
            "mov (8|M0) r20.0<1>:q r20.0<8;8,1>:d\n"
            "(W) mov (1|M0) r22.0<1>:uq r7.2<0;1,0>:ud\n"
            "(f0.0) sel (8|M0) r24.0<1>:uq r20.0<4;4,1>:uq r4.1<0;1,0>:uq\n"
            "shl (8|M0) r26.0<1>:uq r24.0<4;4,1>:uq 4:uw\n"
            "add (8|M0) r28.0<1>:q r4.0<0;1,0>:q r26.0<4;4,1>:q\n"
            "(W) add (1|M0) r30.0<1>:q r4.0<0;1,0>:q r22.0<0;1,0>:uq\n"
            "send (8|M0) r34:d r28:f 0xC 0x041401FF\n"
            "sendc (8|M0) null:ud r124 0x25 0x08031000 {EOT}\n";
        std::string qoOut;
        assert(translateGen11RenderShaderAsm(qOpsPs,false,lrOpts,qoOut));
        assert(qoOut.find(":q")==std::string::npos && qoOut.find(":uq")==std::string::npos);
        assert(qoOut.find("mov (8|M0) r98.0<1>:d r20.0<8;8,1>:d")!=std::string::npos); // in-place aliasing copied to scratch!
        assert(qoOut.find("asr (4|M0) r20.1<2>:d r98.0<4;4,1>:d 31:d")!=std::string::npos);
        assert(qoOut.find("mov (1|M0) r22.0<1>:ud r7.2<0;1,0>:ud")!=std::string::npos);
        assert(qoOut.find("(f0.0) sel (4|M0) r24.0<2>:ud r20.0<8;4,2>:ud r4.2<0;1,0>:ud")!=std::string::npos);
        assert(qoOut.find("(f0.0) sel (4|M4) r25.1<2>:ud r21.1<8;4,2>:ud r4.3<0;1,0>:ud")!=std::string::npos);
        assert(qoOut.find("shl (4|M0) r26.0<2>:ud r24.0<8;4,2>:ud 4:uw")!=std::string::npos);
        assert(qoOut.find("add (4|M0) r28.0<2>:ud r4.0<0;1,0>:ud r26.0<8;4,2>:ud")!=std::string::npos);
        assert(qoOut.find("add (1|M0) r30.0<1>:ud r4.0<0;1,0>:ud r22.0<0;1,0>:ud")!=std::string::npos);
        // Negative control: out-of-range shl :uq by >=64 must refuse cleanly!
        assert(!translateGen11RenderShaderAsm("L0:\nshl (8|M0) r26.0<1>:uq r24.0<4;4,1>:uq 64:uw\nsendc (8|M0) null:ud r124 0x25 0x08031000 {EOT}\n",false,lrOpts,qoOut));

        // Wave 19: mad.sat/csel.sat Gen12 ternary normalization, SIMD16 Render math.fdiv/pow multi-GRF scratch
        // (never clobbering live r99!), Compute SIMD16 vector :uq mov/add (<8;4,2>:ud 4-lane chunks, zero <4;4,1>:ud!),
        // and Compute SIMD8/16 32x32 mul (reg + 32-bit imm)!
        const std::string w19Ps=
            "L0:\n"
            "mov (8|M0) r99.0<1>:f r10.0<8;8,1>:f\n"
            "math.fdiv (16|M0) r40.0<1>:f r42.0<8;8,1>:f r44.0<8;8,1>:f\n"
            "math.pow.sat (16|M0) r46.0<1>:f r40.0<8;8,1>:f 2.2:f\n"
            "mad.sat (8|M0) r50.0<1>:f r10.0<2;1>:f r11.0<2;1>:f r12.0<8;1>:f\n"
            "csel.sat (8|M0) r51.0<1>:f r10.0<2;1>:f r11.0<2;1>:f r12.0<8;1>:f\n"
            "sendc (8|M0) null:ud r124 0x25 0x08031000 {EOT}\n";
        std::string w19PsOut;
        assert(translateGen11RenderShaderAsm(w19Ps,false,lrOpts,w19PsOut));
        assert(w19PsOut.find("math.inv (16|M0) r98") == std::string::npos); // r99 is live -> MUST dodge r98..r99!
        assert(w19PsOut.find("math.inv (16|M0) r122.0<1>:f") != std::string::npos); // even-aligned free pair r122..r123!
        assert(w19PsOut.find("math.log (16|M0) r122.0<1>:f") != std::string::npos);
        assert(w19PsOut.find("mad.sat (8|M0) r50.0<1>:f r10.0<1;1>:f r11.0<1;1>:f r12.0<1>:f") != std::string::npos);
        assert(w19PsOut.find("csel.sat (8|M0) r51.0<1>:f r10.0<1;1>:f r11.0<1;1>:f r12.0<1>:f") != std::string::npos);

        const std::string w19Cs=
            "L0:\n"
            "mov (16|M0) r30.0<1>:uq r20.0<4;4,1>:uq\n"
            "add (16|M0) r34.0<1>:uq r30.0<4;4,1>:uq r16.0<8;8,1>:ud\n"
            "mul (16|M0) r50.0<1>:ud r52.0<8;8,1>:ud r54.0<8;8,1>:ud\n"
            "mul (8|M0) r56.0<1>:ud r52.0<8;8,1>:ud 0x00030005:ud\n"
            "mad.sat (16|M0) r60.0<1>:f r62.0<2;1>:f r64.0<2;1>:f r66.0<8;1>:f\n"
            "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
        std::string w19CsOut;
        assert(translateGen11ToGen12Asm(w19Cs,curbe,24,1,1,w19CsOut,true,nullptr,nullptr,16u,true));
        assert(w19CsOut.find(":q")==std::string::npos && w19CsOut.find(":uq")==std::string::npos);
        assert(w19CsOut.find("<4;4,1>:ud")==std::string::npos || w19CsOut.find("r20.0<4;4,1>:ud")==std::string::npos);
        assert(w19CsOut.find("mov (4|M0) r30.0<2>:ud r20.0<8;4,2>:ud")!=std::string::npos);
        assert(w19CsOut.find("mov (4|M12) r33.1<2>:ud r23.1<8;4,2>:ud")!=std::string::npos);
        assert(w19CsOut.find("add (4|M8) r36.0<2>:ud r32.0<8;4,2>:ud r17.0<4;4,1>:ud")!=std::string::npos);
        assert(w19CsOut.find("add (4|M12) r37.0<2>:ud r33.0<8;4,2>:ud r17.4<4;4,1>:ud")!=std::string::npos);
        assert(w19CsOut.find("mul (8|M0) r122.0<1>:ud r52.0<16;8,2>:uw r54.1<16;8,2>:uw")!=std::string::npos);
        assert(w19CsOut.find("mul (8|M8) r122.0<1>:ud r53.0<16;8,2>:uw r55.1<16;8,2>:uw")!=std::string::npos);
        assert(w19CsOut.find("mul (8|M0) r122.0<1>:ud r52.0<16;8,2>:uw 3:uw")!=std::string::npos);
        assert(w19CsOut.find("mul (8|M0) r123.0<1>:ud r52.0<8;8,1>:ud 5:uw")!=std::string::npos);
        assert(w19CsOut.find("mad.sat (16|M0) r60.0<1>:f r62.0<1;1>:f r64.0<1;1>:f r66.0<1>:f")!=std::string::npos);

        // Wave 22: SIMD16 PS prologue shifts push constants & SBE attrs from Stage 4 base GRF 7 -> targetConstGrf!
        RenderTranslateOptions ps16Opts={2u,1u,0u,0u,0u,false,0u,5u,0u,0u,0u,false,true};
        std::string ps16Out;
        const std::string ps16Body="L0:\nsendc (16|M0) null:ud r120 0x25 0x08031000 {EOT}\n";
        assert(translateGen11RenderShaderAsm(ps16Body,false,ps16Opts,ps16Out));
        assert(ps16Out.find("L_IGGT_PS_PROLOGUE:")!=std::string::npos);
        assert(ps16Out.find("mov (8|M0) r5.0<1>:ud r7.0<8;8,1>:ud")!=std::string::npos); // const GRF 0: r7 -> r5
        assert(ps16Out.find("mov (8|M0) r7.0<1>:ud r9.0<8;8,1>:ud")!=std::string::npos); // attr GRF 0: r9 -> r7

        // Wave 24: PS hdc.dc0 byte-gathering read at arbitrary BTI (576B BTI 2, 832B BTI 0x11) +
        // zero-scratch in-place dst reuse for math.pow / math.fdiv when all GRFs 20..123 are occupied!
        {
            RenderTranslateOptions rb576Opts={};
            rb576Opts.psBuf0Va=0x03510000u; rb576Opts.psBuf0Bti=2u;
            const std::string rb576="L0:\n"
                "send (8|M0) r7 r119:f 0xA 0x02110002\n"
                "sendsc (8|M0) null:ud r122 r124 0x125 0x440B1401 {EOT}\n";
            std::string rb576Out;
            assert(translateGen11RenderShaderAsm(rb576,false,rb576Opts,rb576Out));
            assert(rb576Out.find("0x03510000:ud")!=std::string::npos);
            assert(rb576Out.find("send.dc1 (8|M0) r7")!=std::string::npos);
            assert(rb576Out.find("0x041400ff")!=std::string::npos);
            // Wrong BTI must reject!
            RenderTranslateOptions rbBadBti=rb576Opts; rbBadBti.psBuf0Bti=0x10u;
            assert(!translateGen11RenderShaderAsm(rb576,false,rbBadBti,rb576Out));

            // Saturate every GRF r20..r123 so pickFreeGrfBlock returns 0; math.pow/fdiv must reuse dst in-place!
            std::ostringstream fullCs;
            fullCs << "L0:\n";
            for (U32 r=20u; r<124u; ++r) fullCs << "mov (1|M0) r" << r << ".0<1>:f 1.0:f\n";
            std::string srgbPow = fullCs.str() +
                "math.pow (16|M0) r21.0<1>:f r9.0<8;8,1>:f 2.4:f\n"
                "math.fdiv (16|M0) r24.0<1>:f r28.0<8;8,1>:f r24.0<8;8,1>:f\n"
                "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
            std::string srgbOut;
            assert(translateGen11ToGen12Asm(srgbPow,curbe,4,32,1,srgbOut,false,nullptr,nullptr,32u,true));
            assert(srgbOut.find("math.log (16|M0) r21.0<1>:f r9.0<8;8,1>:f")!=std::string::npos);
            assert(srgbOut.find("mul (16|M0) r21.0<1>:f r21.0<8;8,1>:f 2.4:f")!=std::string::npos);
            assert(srgbOut.find("math.exp (16|M0) r21.0<1>:f r21.0<8;8,1>:f")!=std::string::npos);
            assert(srgbOut.find("math.inv (16|M0) r24.0<1>:f r24.0<8;8,1>:f")!=std::string::npos);
            // Negative control: dst overlaps src1 (pow exponent) / src0 (fdiv numerator) with 0 free GRFs -> reject!
            std::string badPow = fullCs.str() +
                "math.pow (16|M0) r22.0<1>:f r9.0<8;8,1>:f r23.0<8;8,1>:f\n"
                "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
            assert(!translateGen11ToGen12Asm(badPow,curbe,4,32,1,srgbOut,false,nullptr,nullptr,32u,true));
            std::string badFdiv = fullCs.str() +
                "math.fdiv (16|M0) r24.0<1>:f r25.0<8;8,1>:f r9.0<8;8,1>:f\n"
                "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
            assert(!translateGen11ToGen12Asm(badFdiv,curbe,4,32,1,srgbOut,false,nullptr,nullptr,32u,true));

            // Wave 44-45: WindowServer 2496B compute idioms:
            //   1) scalar 32x32->16 mul (mul (1|M0) r2.0<2>:w r6.0<0;1,0>:d r73.1<0;1,0>:d) -> 16x16 mul on low words
            //   2) 2-wide 64-bit add (add (2|M0) r8.0<1>:uq r4.0<0;1,0>:uq r2.0<2;2,1>:w) -> 2 clean scalar add+mov lanes (no addc/acc0)!
            const char *ws2496Snip =
                "L0:\n"
                "(W) mul (1|M0) r2.0<2>:w r6.0<0;1,0>:d r73.1<0;1,0>:d\n"
                "(W) add (2|M0) r8.0<1>:uq r4.0<0;1,0>:uq r2.0<2;2,1>:w\n"
                "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
            std::string wsOut;
            assert(translateGen11ToGen12Asm(ws2496Snip,curbe,16,1,1,wsOut,false,nullptr,nullptr,8u,true));
            assert(wsOut.find("mul (1|M0) r2.0<2>:w r6.0<0;1,0>:w r73.2<0;1,0>:w")!=std::string::npos);
            assert(wsOut.find("add (1|M0) r8.0<1>:d r4.0<0;1,0>:d r2.0<0;1,0>:w")!=std::string::npos);
            assert(wsOut.find("add (1|M0) r8.2<1>:d r4.0<0;1,0>:d r2.1<0;1,0>:w")!=std::string::npos);
            assert(wsOut.find("addc")==std::string::npos);
            assert(wsOut.find(":uq")==std::string::npos);

            // Wave 51:
            //   1) Zero-scratch lrp & math.invm destination reuse (when all GRFs 16..123 are live) + overlap negative control
            //   2) (2|M0) mov :q/:uq widen & copy (including in-place aliasing)
            //   3) Vector (8|M0)/(16|M0) low-16-bit mul :w/:uw :d/:ud :d/:ud (zero scratch)
            //   4) SIMD16 (16|M0) & SIMD4 (4|M0) PS dc0 -> dc1 A64 byte-gathering reads + fail-closed dc0 gate!
            std::string fullLrp = fullCs.str() +
                "lrp (16|M0) r30.0<1>:f r20.0<8;1>:f r22.0<8;1>:f r24.0<8;1>:f\n"
                "math.invm (16|M0) (eo)f0.0 r34.mme0:f r20.nomme:f r22.nomme:f\n"
                "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
            std::string lrpOut;
            assert(translateGen11ToGen12Asm(fullLrp,curbe,4,32,1,lrpOut,false,nullptr,nullptr,32u,true));
            assert(lrpOut.find("add (16|M0) r30.0<1>:f r22.0<8;8,1>:f -r24.0<8;8,1>:f")!=std::string::npos);
            assert(lrpOut.find("math.inv (16|M0) r34.0<1>:f r22.0<8;8,1>:f")!=std::string::npos);
            // Negative control: lrp dst overlaps src2 (r24) with 0 free GRFs -> must reject!
            std::string badLrp = fullCs.str() +
                "lrp (16|M0) r24.0<1>:f r20.0<8;1>:f r22.0<8;1>:f r24.0<8;1>:f\n"
                "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
            assert(!translateGen11ToGen12Asm(badLrp,curbe,4,32,1,lrpOut,false,nullptr,nullptr,32u,true));

            const char *w51VecSnip =
                "L0:\n"
                "(W) mov (2|M0) r10.0<1>:uq r6.0<2;2,1>:ud\n"
                "(W) mov (2|M0) r12.0<1>:uq r10.0<2;2,1>:uq\n"
                "(W) mul (16|M0) r14.0<1>:uw r20.0<8;8,1>:ud r22.0<8;8,1>:ud\n"
                "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
            std::string w51Out;
            assert(translateGen11ToGen12Asm(w51VecSnip,curbe,16,1,1,w51Out,false,nullptr,nullptr,16u,true));
            assert(w51Out.find(":uq")==std::string::npos);
            assert(w51Out.find("mul (8|M0) r14.0<1>:uw r20.0<16;8,2>:uw r22.0<16;8,2>:uw")!=std::string::npos);
            assert(w51Out.find("mul (8|M8) r14.8<1>:uw r21.0<16;8,2>:uw r23.0<16;8,2>:uw")!=std::string::npos);

            RenderTranslateOptions dc16Opts={};
            dc16Opts.constGrfs=2u; dc16Opts.sbeAttrs=1u; dc16Opts.psSimd16=true;
            dc16Opts.psBuf0Va=0x03500000u; dc16Opts.psBuf0Bti=0x10u;
            const char *psDc16 =
                "L0:\n"
                "send (16|M0) r40:f r30:ud 0x0a 0x02200810\n"
                "send (4|M0) r44:f r32:ud 0x0a 0x02100810\n"
                "sendc (16|M0) null r40:f 0x25 0x08031000 {EOT}\n";
            std::string psDc16Out;
            assert(translateGen11RenderShaderAsm(psDc16,false,dc16Opts,psDc16Out));
            assert(psDc16Out.find("send.dc1 (8|M0) r40")!=std::string::npos);
            assert(psDc16Out.find("send.dc1 (8|M8) r41")!=std::string::npos);
            assert(psDc16Out.find("send.dc1 (4|M0) r44")!=std::string::npos);
            assert(psDc16Out.find("send.dc0")==std::string::npos);
            // Negative control: unmapped dc0 BTI (0x19) must fail closed (never leak send.dc0)!
            const char *psBadDc0 =
                "L0:\n"
                "send (16|M0) r40:f r30:ud 0x0a 0x02200819\n"
                "sendc (16|M0) null r40:f 0x25 0x08031000 {EOT}\n";
            assert(!translateGen11RenderShaderAsm(psBadDc0,false,dc16Opts,psDc16Out));

            // Wave 107: PS dc1 untyped surface read (RenderBox ps1560 BTI 0x11: split SIMD16 R + SIMD8 RG)
            // lowers to Tiger Lake A64 untyped surface read (0x04146eff / 0x04246cff), and unmapped dc1 BTI fails closed!
            RenderTranslateOptions dc1Opts={};
            dc1Opts.constGrfs=1u; dc1Opts.sbeAttrs=1u;
            dc1Opts.psBuf0Va=0x03500000u; dc1Opts.psBuf0Bti=0x10u;
            dc1Opts.psBuf1Va=0x03501000u; dc1Opts.psBuf1Bti=0x11u;
            const char *psDc1 =
                "L0:\n"
                "(W&f0.0) sends (16|M0) r72:d r36 r37 0x4C 0x02205E11\n"
                "send (8|M0) r43:d r35:f 0xC 0x02206C11\n"
                "sendc (8|M0) null r43:f 0x25 0x08031400 {EOT}\n";
            std::string psDc1Out;
            assert(translateGen11RenderShaderAsm(psDc1,false,dc1Opts,psDc1Out));
            assert(psDc1Out.find("(W&f0.0) send.dc1 (8|M0) r72")!=std::string::npos);
            assert(psDc1Out.find("(W&f0.0) send.dc1 (8|M8) r73")!=std::string::npos);
            assert(psDc1Out.find("0x04146eff")!=std::string::npos);
            assert(psDc1Out.find("send.dc1 (8|M0) r43")!=std::string::npos);
            assert(psDc1Out.find("0x04246cff")!=std::string::npos);
            assert(psDc1Out.find("0x02205E11")==std::string::npos && psDc1Out.find("0x02206C11")==std::string::npos);
            const char *psBadDc1 =
                "L0:\n"
                "send (8|M0) r43:d r35:f 0xC 0x02206C19\n"
                "sendc (8|M0) null r43:f 0x25 0x08031400 {EOT}\n";
            assert(!translateGen11RenderShaderAsm(psBadDc1,false,dc1Opts,psDc1Out));

            // Wave 108: True PS SIMD width detected from hdc.rc EOT write overrides stale 3DSTATE_PS DW6 psSimd16!
            // (Prevents iconservicesagent 80B SIMD8 shader with DW6 bit 1 from dispatching as 16-pixel and hanging EU01!)
            RenderTranslateOptions s8FixOpts={};
            s8FixOpts.constGrfs=0u; s8FixOpts.sbeAttrs=1u; s8FixOpts.psAttrStartGrf=2u; s8FixOpts.psSimd16=true;
            const char *ps80bSimd8 =
                "L0:\n"
                "mov (8|M0) r124.0<1>:f r2.3<0;1,0>:f\n"
                "sendsc (8|M0) null:ud r124 null 0x25 0x08031400 {EOT}\n";
            std::string ps80bOut;
            U32 ps80bSimd=0u;
            assert(translateGen11RenderShaderAsm(ps80bSimd8,false,s8FixOpts,ps80bOut,nullptr,&ps80bSimd));
            assert(ps80bSimd==8u);
            assert(ps80bOut.find("mov (8|M0) r2.0<1>:ud r4.0<8;8,1>:ud")!=std::string::npos);
            assert(ps80bOut.find("r7.0<8;8,1>:ud")==std::string::npos);
            U32 ps16Simd=0u;
            assert(translateGen11RenderShaderAsm(psDc16,false,dc16Opts,psDc16Out,nullptr,&ps16Simd));
            assert(ps16Simd==16u);

            // Wave 110: Gen11 sr0.2 (Dispatch Mask, reserved/0 on Tiger Lake 12p1!) lowers to active pixel mask!
            const char *psSr02 =
                "L0:\n"
                "(W) mov (1|M0) f1.0<2>:uw sr0.2<0;1,0>:ud\n"
                "(W) mov (1|M0) r8.0<1>:ud sr0.2<0;1,0>:ud\n"
                "sendsc (8|M0) null:ud r124 null 0x25 0x08031400 {EOT}\n";
            std::string psSr02Out;
            assert(translateGen11RenderShaderAsm(psSr02,false,s8FixOpts,psSr02Out));
            assert(psSr02Out.find("sr0.2")==std::string::npos);
            assert(psSr02Out.find("(W) mov (1|M0) f1.0<1>:uw 0:uw")!=std::string::npos);
            assert(psSr02Out.find("cmp (8|M0) (eq)f1.0 null<1>:uw r0.0<0;1,0>:uw r0.0<0;1,0>:uw")!=std::string::npos);
            assert(psSr02Out.find("ce0.0<0;1,0>:ud")!=std::string::npos);

            // Wave 113: Zero-scratch scalar 32x32->32 mul (1|M0) when all 128 GRFs are live (iconservicesagent 5872B!)
            {
                std::string fullCs = "L0:\n";
                for (int r = 2; r < 128; ++r)
                    fullCs += "mov (1|M0) r" + std::to_string(r) + ".0<1>:ud 0:ud\n";
                fullCs += "(W) mul (1|M0) r4.2<1>:d r6.1<0;1,0>:d r120.6<0;1,0>:d\n"
                          "send (8|M0) null r127 0x27 0x02000010 {EOT}\n";
                std::string fullCsOut;
                U32 zCurbe[8] = {};
                assert(translateGen11ToGen12Asm(fullCs, zCurbe, 8u, 1u, 1u, fullCsOut, true, nullptr, nullptr, 16u, true));
                assert(fullCsOut.find("mul (1|M0) r4.2<1>:ud r6.2<0;1,0>:uw r120.13<0;1,0>:uw") != std::string::npos);
                assert(fullCsOut.find("mad (1|M0) r4.2<1>:ud r4.2<0;0>:ud r6.3<0;0>:uw r120.12<0>:uw") != std::string::npos);
                assert(fullCsOut.find("shl (1|M0) r4.2<1>:ud r4.2<0;1,0>:ud 16:uw") != std::string::npos);
                assert(fullCsOut.find("mad (1|M0) r4.2<1>:ud r4.2<0;0>:ud r6.2<0;0>:uw r120.12<0>:uw") != std::string::npos);
                assert(fullCsOut.find("acc0") == std::string::npos);
            }

            // Waves 117-118: Native BTI PS buffers (BTI 8..15 + identity bti40 1..38 + BTI 39 SURFTYPE_NULL),
            // 16 PS samplers (samp 12), PS BTI 0xFF A32 scratch detection, zero-free-GRF mach/fdiv/pow (incl. (sat) & r0),
            // and (16|M16) unary math.* split to (8|M16)+(8|M24)!
            {
                std::string fullPs = "L0:\n";
                for (int r = 16; r < 124; ++r)
                    fullPs += "mov (8|M0) r" + std::to_string(r) + ".0<1>:f 0.0:f\n";
                fullPs +=
                    "(W) send (1|M0) r4 r8:f 0xA 0x02110414\n"            // dc0 BTI 20
                    "send (8|M0) r20:f r4:f 0xC 0x02306818\n"             // dc1 BTI 24
                    "sends (8|M0) null:ud r44 r15 0x4C 0x02026EFF\n"      // dc1 BTI 0xFF A32 scratch write
                    "sends (8|M0) r6:w r115 r4 0x82 0x421A0C19\n"         // smpl BTI 25, samp 12
                    "sends (8|M0) r10:w r4 r5 0x42 0x42420024\n"          // smpl BTI 36 (dead branch)
                    "(W) mul (8|M0) acc0.0<1>:d r4.0<8;8,1>:d r0.8<0;1,0>:uw\n"
                    "mach (8|M0) r5.0<1>:d r4.0<8;8,1>:d r0.4<0;1,0>:d\n"
                    "math.fdiv (8|M0) (sat)r1.0<1>:hf r12.0<8;8,1>:hf r2.8<0;1,0>:hf\n"
                    "math.fdiv (8|M0) r8.0<1>:hf r8.0<8;8,1>:hf r6.0<8;8,1>:hf\n"
                    "(f1.1) math.pow (8|M0) r0.0<1>:f r0.0<8;8,1>:f 6.277385e+00:f\n"
                    "sendsc (8|M0) null:ud r124 null 0x25 0x48031400 {EOT}\n";
                RenderTranslateOptions idOpts = {};
                idOpts.psUseNativeBtiBufs = true;
                idOpts.psAllow16Samplers  = true;
                idOpts.psIdentityBti      = true;
                std::string idOut;
                bool idRtR = false, idScratch = false;
                U32 idSimd = 0u;
                assert(translateGen11RenderShaderAsm(fullPs, false, idOpts, idOut, &idRtR, &idSimd, &idScratch));
                assert(idScratch);
                assert(idOut.find("send.dc0 (1|M0) r4 r8 null 0x0 0x02110414") != std::string::npos);
                assert(idOut.find("send.dc1 (8|M0) r20 r4 null 0x0 0x02306818") != std::string::npos);
                assert(idOut.find("send.smpl (8|M0) r6 r115 r4 0x80 0x421a0c19") != std::string::npos);
                assert(idOut.find("send.smpl (8|M0) r10 r4 r5 0x40 0x42420024") != std::string::npos);
                assert(idOut.find("mul (8|M0) r5.0<1>:ud r4.0<16;8,2>:uw r0.9<0;1,0>:uw") != std::string::npos);
                assert(idOut.find("mov (8|M0) acc0.0<1>:hf r8.0<8;8,1>:hf") != std::string::npos);
                assert(idOut.find("(f1.1) math.log (8|M0) r0.0<1>:f r0.0<8;8,1>:f") != std::string::npos);

                // Wave 118b: (16|M16) unary math.inv / math.pow split -> (8|M16) + (8|M24)
                const char *m16Cs =
                    "L0:\n"
                    "math.inv (16|M16) r40.0<1>:f r40.0<8;8,1>:f\n"
                    "math.pow (16|M16) r72.0<1>:f (abs)r54.0<8;8,1>:f 4.166667e-01:f\n"
                    "send (8|M0) null r127 0x27 0x02000010 {EOT}\n";
                std::string m16Out;
                U32 zc[8] = {};
                assert(translateGen11ToGen12Asm(m16Cs, zc, 8u, 32u, 2u, m16Out, false, nullptr, nullptr, 32u, true));
                assert(m16Out.find("math.inv (8|M16) r40.0<1>:f r40.0<8;8,1>:f") != std::string::npos);
                assert(m16Out.find("math.inv (8|M24) r41.0<1>:f r41.0<8;8,1>:f") != std::string::npos);
                assert(m16Out.find("math.log (8|M16)") != std::string::npos &&
                       m16Out.find("math.log (8|M24)") != std::string::npos &&
                       m16Out.find("math.exp (8|M16) r72.0<1>:f") != std::string::npos &&
                       m16Out.find("math.exp (8|M24) r73.0<1>:f") != std::string::npos);
            }

            // Wave 52: Exact compute shader texture BTI mask extraction from IGA_GEN11 disasm
            // (smpl BTI 1 + dc1 typed-read BTI 2 -> rMask=0x06; dc1 typed-write BTI 3 -> wMask=0x08;
            //  A64 dc1 BTI 0xFF ignored!).
            const char *w52CompSnip =
                "L0:\n"
                "sends (8|M0) r10:f r4 r5 0x42 0x02420001\n"
                "send (8|M0) r14:f r6:ud 0x0C 0x02214002\n"
                "sends (8|M0) null:ud r8 r10 0x14C 0x02035003\n"
                "sends (8|M0) null:ud r7 r11 0x4C 0x040681FF\n"
                "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
            std::string w52Out;
            U32 w52WMask=0u, w52RMask=0u;
            assert(translateGen11ToGen12Asm(w52CompSnip,curbe,16,1,1,w52Out,false,nullptr,nullptr,8u,true,
                                            &w52WMask,&w52RMask));
            assert(w52WMask==(1u<<3) && w52RMask==((1u<<1)|(1u<<2)));

            // Wave 57: 64-bit :q/:uq cmp (eq/ne null-ptr & reg-reg), bitwise and/or/xor, shr, (4|M0) 32x32 mul,
            // and Gen12p1 legality gate rejecting removed dp4/dp3/dp2/dph/line/pln & unhandled :uq cmp (lt)!
            const char *w57Snip =
                "L0:\n"
                "(W) cmp (1|M0) (eq)f0.0 null:uq r4.0<0;1,0>:uq 0:uq\n"
                "(W) cmp (8|M0) (ne)f0.1 null:uq r20.0<4;4,1>:uq r24.0<4;4,1>:uq\n"
                "(W) and (8|M0) r28.0<1>:uq r20.0<4;4,1>:uq 0xFF:ud\n"
                "(W) or (1|M0) r30.0<1>:uq r4.0<0;1,0>:uq r6.0<0;1,0>:uq\n"
                "(W) xor (8|M0) r32.0<1>:uq r20.0<4;4,1>:uq r24.0<4;4,1>:uq\n"
                "(W) shr (8|M0) r36.0<1>:uq r20.0<4;4,1>:uq 3:uw\n"
                "(W) mul (4|M0) r40.0<1>:ud r42.0<4;4,1>:ud r44.0<4;4,1>:ud\n"
                "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
            std::string w57Out;
            assert(translateGen11ToGen12Asm(w57Snip,curbe,16,1,1,w57Out,false,nullptr,nullptr,8u,true));
            assert(w57Out.find(":uq")==std::string::npos && w57Out.find(":q")==std::string::npos);
            assert(w57Out.find("cmp (1|M0) (eq)f0.0 null:ud")!=std::string::npos);
            assert(w57Out.find("cmp (4|M4) (ne)f0.1 null:ud")!=std::string::npos);
            assert(w57Out.find("shl (4|M0) r122.0<1>:ud r20.1<8;4,2>:ud 29:uw")!=std::string::npos);
            assert(w57Out.find("mul (4|M0) r122.0<1>:ud r42.0<8;4,2>:uw r44.1<8;4,2>:uw")!=std::string::npos);
            // Negative controls: unsupported dp4 (1|M0), misaligned pln (src0.sub=1), & predicated 64-bit ordered cmp must fail closed!
            assert(!translateGen11ToGen12Asm("L0:\ndp4 (1|M0) r20.0<1>:f r22.0<0;1,0>:f r24.0<0;1,0>:f\n(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n",curbe,16,1,1,w57Out,false,nullptr,nullptr,8u,true));
            assert(!translateGen11ToGen12Asm("L0:\npln (8|M0) r20.0<1>:f r22.1<0;1,0>:f r24.0<8;8,1>:f\n(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n",curbe,16,1,1,w57Out,false,nullptr,nullptr,8u,true));
            assert(!translateGen11ToGen12Asm("L0:\n(f0.1) cmp (1|M0) (lt)f0.0 null:uq r4.0<0;1,0>:uq 0:uq\n(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n",curbe,16,1,1,w57Out,false,nullptr,nullptr,8u,true));

            // Wave 60: 64-bit immediate mov, 64-bit subtraction (add rD:uq rA:uq -rB:uq via subb {AccWrEn}),
            // and full dp2/dp3/dp4/dph (.sat) lowering in both Compute & 3D Render!
            const char *w60Snip =
                "L0:\n"
                "(W) mov (1|M0) r10.0<1>:uq 0x123456789ABCDEF0:uq\n"
                "(W) mov (8|M0) r12.0<1>:q -1:q\n"
                "(W) add (1|M0) r16.0<1>:uq r10.0<0;1,0>:uq -r4.0<0;1,0>:uq\n"
                "(W) add (8|M0) r18.0<1>:uq r12.0<4;4,1>:uq -r20.0<4;4,1>:uq\n"
                "dp2 (8|M0) r24.0<1>:f r26.0<8;8,1>:f r28.0<0;4,1>:f\n"
                "dp3.sat (8|M0) r30.0<1>:f r26.0<8;8,1>:f -r28.0<8;8,1>:f\n"
                "dp4 (8|M0) r32.0<1>:f r26.0<8;8,1>:f r28.0<8;8,1>:f\n"
                "dph (4|M0) r34.0<1>:f r26.0<4;4,1>:f r28.0<4;4,1>:f\n"
                "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
            std::string w60Out;
            assert(translateGen11ToGen12Asm(w60Snip,curbe,16,1,1,w60Out,false,nullptr,nullptr,8u,true));
            assert(w60Out.find(":uq")==std::string::npos && w60Out.find(":q")==std::string::npos);
            assert(w60Out.find("dp2")==std::string::npos && w60Out.find("dp3")==std::string::npos &&
                   w60Out.find("dp4")==std::string::npos && w60Out.find("dph")==std::string::npos);
            assert(w60Out.find("mov (1|M0) r10.0<1>:ud 0x9abcdef0:ud")!=std::string::npos &&
                   w60Out.find("mov (1|M0) r10.1<1>:ud 0x12345678:ud")!=std::string::npos);
            // Wave 60+75b: 64-bit immediate mov + pure-ALU 64-bit subtraction (zero addc/subb/acc0),
            assert(w60Out.find("addc")==std::string::npos && w60Out.find("subb")==std::string::npos);
            assert(w60Out.find("shr (1|M0) r122.2<1>:ud r122.2<0;1,0>:ud 31:uw")!=std::string::npos);
            assert(w60Out.find("mov (4|M4) r19.0<2>:ud r122.0<4;4,1>:ud")!=std::string::npos);
            assert(w60Out.find("add.sat (4|M4) r30.4<1>:f")!=std::string::npos);
            assert(w60Out.find("mov (1|M0) r122.3<1>:f r28.3<0;1,0>:f")!=std::string::npos);

            // Wave 67: Gen11 line / line.sat, pln / pln.sat (SIMD8 & SIMD16), and 64-bit predicated sel (:uq)!
            const char *w67Snip =
                "L0:\n"
                "line (8|M0) r20.0<1>:f r22.0<0;4,1>:f r24.0<8;8,1>:f\n"
                "line.sat (4|M0) r21.0<1>:f r22.4<4;4,1>:f -r24.0<4;4,1>:f\n"
                "pln (8|M0) r30.0<1>:f r22.0<0;1,0>:f r2.0<8;8,1>:f\n"
                "pln.sat (16|M0) r32.0<1>:f r22.4<0;1,0>:f r2.0<8;8,1>:f\n"
                "(f0.0) sel (1|M0) r40.0<1>:uq r42.0<0;1,0>:uq 0x0000000100000002:uq\n"
                "(f0.1) sel (8|M0) r44.0<1>:uq r46.0<4;4,1>:uq r48.0<4;4,1>:uq\n"
                "(W) send (16|M0) null r127:f 0x27 0x02000010 {EOT}\n";
            std::string w67Out;
            assert(translateGen11ToGen12Asm(w67Snip,curbe,16,1,1,w67Out,true,nullptr,nullptr,16u,true));
            assert(w67Out.find("line")==std::string::npos && w67Out.find("pln")==std::string::npos &&
                   w67Out.find(":uq")==std::string::npos);
            assert(w67Out.find("mad (8|M0) r20.0<1>:f r22.3<0;0>:f r24.0<8;1>:f r22.0<0>:f")!=std::string::npos);
            assert(w67Out.find("mad.sat (4|M0) r21.0<1>:f r22.7<0;0>:f -r24.0<4;1>:f r22.4<0>:f")!=std::string::npos);
            assert(w67Out.find("mad (8|M0) r122.0<1>:f r22.3<0;0>:f r2.0<8;1>:f r22.0<0>:f")!=std::string::npos);
            assert(w67Out.find("mad.sat (8|M8) r33.0<1>:f r122.0<8;1>:f r5.0<8;1>:f r22.5<0>:f")!=std::string::npos);
            assert(w67Out.find("(f0.0) sel (1|M0) r40.0<1>:ud r42.0<0;1,0>:ud 2:ud")!=std::string::npos &&
                   w67Out.find("(f0.0) sel (1|M0) r40.1<1>:ud r42.1<0;1,0>:ud 1:ud")!=std::string::npos);
            assert(w67Out.find("(f0.1) sel (4|M4) r45.1<2>:ud r47.1<8;4,2>:ud r49.1<8;4,2>:ud")!=std::string::npos);
            // Negative control: unpredicated sel (lt) on :uq must still fail closed!
            assert(!translateGen11ToGen12Asm("L0:\nsel (8|M0) (lt)f0.0 r44.0<1>:uq r46.0<4;4,1>:uq r48.0<4;4,1>:uq\n(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n",curbe,16,1,1,w67Out,false,nullptr,nullptr,8u,true));

            // Wave 77: WindowServer SkyLight 3-BTI VS (BTI 0 pos + BTI 1 uv + BTI 2 dc0 oword block read x4)
            // + CoherentBit (0x800) zero-copy k=0xc0 texture option!
            {
                const char *wsVs336 =
                    "L0:\n"
                    "shl (8|M0) r0.0<1>:d r2.0<8;8,1>:d 3:w\n"
                    "(W) mov (1|M0) r3.2<1>:f 0.0:f\n"
                    "send (8|M0) r6:f r0:f 0xC 0x02206C00\n"
                    "(W) send (16|M0) r4:w r3:f 0xA 0x02284302\n"
                    "send (8|M0) r24:f r0:f 0xC 0x02206C01\n"
                    "sends (8|M0) null:ud r127 r119 0x226 0x02080027 {EOT}\n";
                RenderTranslateOptions vopt = {};
                vopt.vsBufBaseVa = 0x03500000u; vopt.vsBufBti = 1u;
                vopt.vsBuf1Va    = 0x03501000u; vopt.vsBuf1Bti = 0u;
                vopt.vsBuf2Va    = 0x03502000u; vopt.vsBuf2Bti = 2u;
                std::string wsVsOut;
                assert(translateGen11RenderShaderAsm(wsVs336, true, vopt, wsVsOut));
                assert(wsVsOut.find("0x03501000:ud")!=std::string::npos &&
                       wsVsOut.find("0x03500000:ud")!=std::string::npos &&
                       wsVsOut.find("0x03502000:ud")!=std::string::npos &&
                       wsVsOut.find("send.dc1 (16|M0) r4 r100 null 0x0 0x022d0bff")!=std::string::npos);
                // Negative control: unmapped BTI 2 must fail closed!
                vopt.vsBuf2Va = 0u;
                assert(!translateGen11RenderShaderAsm(wsVs336, true, vopt, wsVsOut));
                // k=0xc0 with CoherentBit (0xc30 = 0x430 | 0x800) must parse cleanly!
                unsigned char ureq[IntelRequestBytes]={};
                writeReqWord(ureq,0x000,UserPtrKind); writeReqWord(ureq,0x008,(1024u<<16)|1024u);
                writeReqWord(ureq,0x00c,1u); writeReqWord(ureq,0x020,ColorShape);
                writeReqWord(ureq,0x024,DriverStorage|CoherentBit);
                U64 ulen=1024u*4096u, uaddr=0x7f0000000ULL;
                std::memcpy(ureq+0x40,&uaddr,8); std::memcpy(ureq+0x58,&ulen,8);
                writeReqWord(ureq,0x070,4096u); writeReqWord(ureq,0x080,(4u<<16)|1u);
                writeReqWord(ureq,0x084,0x000300c0u); writeReqWord(ureq,0xe78,4096u);
                writeReqWord(ureq,0xe80,GenFmtBGRA8Unorm);
                UserPtrRequest up={};
                assert(parseUserPtrResource(ureq,sizeof(ureq),up) && up.width==1024u && up.height==1024u);
                // Wave 78+79: sub-tiled CGImage (896x1024 right-edge tile of 1920-wide bitmap:
                // pitch=7680 > tailPitch=3584, padded args.length > exact neededBytes so wiring strictly
                // neededBytes = (1024-1)*7680 + 896*4 avoids trailing VM_PROT_NONE guard page!)
                writeReqWord(ureq,0x008,(1024u<<16)|896u);
                writeReqWord(ureq,0x070,7680u); writeReqWord(ureq,0xe78,3584u);
                U64 subLen=1023ULL*7680u+3584u;
                U64 paddedLen=1024ULL*7680u;
                std::memcpy(ureq+0x58,&paddedLen,8);
                assert(parseUserPtrResource(ureq,sizeof(ureq),up) && up.pitch==7680u &&
                       up.width==896u && up.allocBytes==U32(subLen) && up.gpuBytes==U32(paddedLen));
                // Negative control: 1 byte shorter than (height-1)*pitch + width*bpp must fail closed!
                U64 shortLen=subLen-1u;
                std::memcpy(ureq+0x58,&shortLen,8);
                assert(!parseUserPtrResource(ureq,sizeof(ureq),up));
            }

            // Wave 68: 64-bit ordered compare (lt/le/gt/ge on :q signed & :uq unsigned, scalar + vector, reg + 64-bit imm)
            // + non-zero 64-bit immediate eq/ne compare!
            const char *w68Snip =
                "L0:\n"
                "(W) cmp (1|M0) (lt)f0.0 null:uq r4.0<0;1,0>:uq 0x0000000200000010:uq\n"
                "cmp (8|M0) (ge)f0.1 null:q r20.0<4;4,1>:q r24.0<4;4,1>:q\n"
                "(W) cmp (1|M0) (eq)f0.0 null:uq r4.0<0;1,0>:uq 0x0000000100000002:uq\n"
                "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
            std::string w68Out;
            assert(translateGen11ToGen12Asm(w68Snip,curbe,16,1,1,w68Out,false,nullptr,nullptr,8u,true));
            assert(w68Out.find(":uq")==std::string::npos && w68Out.find(":q")==std::string::npos);
            assert(w68Out.find("(W) cmp (1|M0) (lt)f0.0 null:ud r4.0<0;1,0>:ud 0x10:ud")!=std::string::npos &&
                   w68Out.find("(W&f0.0) mov (1|M0) r122.0<1>:ud 1:ud")!=std::string::npos &&
                   w68Out.find("(W) cmp (1|M0) (gt)f0.0 null:ud r4.1<0;1,0>:ud 0x2:ud")!=std::string::npos);
            assert(w68Out.find("cmp (4|M4) (lt)f0.1 null:d r21.1<8;4,2>:d r25.1<8;4,2>:d")!=std::string::npos &&
                   w68Out.find("(f0.1) mov (4|M4) r122.0<1>:ud 0:ud")!=std::string::npos &&
                   w68Out.find("cmp (4|M4) (gt)f0.1 null:d r21.1<8;4,2>:d r25.1<8;4,2>:d")!=std::string::npos);
            assert(w68Out.find("(W) xor (1|M0) r122.0<1>:ud r4.0<0;1,0>:ud 0x2:ud")!=std::string::npos &&
                   w68Out.find("(W) xor (1|M0) r122.1<1>:ud r4.1<0;1,0>:ud 0x1:ud")!=std::string::npos);

            // Wave 71: Full 64-bit shl/shr/asr (0..63 with preserveHi carry + >=32 cross-word shifts)
            // + (2|M0) 32x32 integer mul lowering!
            const char *w71Snip =
                "L0:\n"
                "(W) shl (1|M0) r10.0<1>:uq r10.0<0;1,0>:uq 5:uw\n"
                "(W) shl (8|M0) r12.0<1>:uq r12.0<4;4,1>:uq 36:uw\n"
                "(W) shr (8|M0) r16.0<1>:uq r16.0<4;4,1>:uq 40:uw\n"
                "(W) asr (1|M0) r18.0<1>:q r18.0<0;1,0>:q 3:uw\n"
                "(W) asr (8|M0) r20.0<1>:q r20.0<4;4,1>:q 35:uw\n"
                "(W) mul (2|M0) r26.0<1>:ud r28.0<2;2,1>:ud r30.0<2;2,1>:ud\n"
                "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
            std::string w71Out;
            assert(translateGen11ToGen12Asm(w71Snip,curbe,16,1,1,w71Out,false,nullptr,nullptr,8u,true));
            assert(w71Out.find(":uq")==std::string::npos && w71Out.find(":q")==std::string::npos);
            // shl 5 on r10 carries lo>>27 into hi BEFORE shifting lo!
            assert(w71Out.find("shr (1|M0) r122.0<1>:ud r10.0<0;1,0>:ud 27:uw")!=std::string::npos &&
                   w71Out.find("shl (1|M0) r10.1<1>:ud r10.1<0;1,0>:ud 5:uw")!=std::string::npos &&
                   w71Out.find("or (1|M0) r10.1<1>:ud r10.1<0;1,0>:ud r122.0<0;1,0>:ud")!=std::string::npos);
            // shl 36 shifts lo into hi<<4 and zeroes lo; shr 40 shifts hi>>8 into lo and zeroes hi!
            assert(w71Out.find("shl (4|M4) r13.1<2>:ud r13.0<8;4,2>:ud 4:uw")!=std::string::npos &&
                   w71Out.find("shr (4|M4) r17.0<2>:ud r17.1<8;4,2>:ud 8:uw")!=std::string::npos);
            // asr 3 and asr 35 use signed :d shift + sign-extension (asr 31:uw)!
            assert(w71Out.find("asr (1|M0) r18.1<1>:d r18.1<0;1,0>:d 3:uw")!=std::string::npos &&
                   w71Out.find("asr (4|M4) r21.0<2>:d r21.1<8;4,2>:d 3:uw")!=std::string::npos &&
                   w71Out.find("asr (4|M4) r21.1<2>:d r21.1<8;4,2>:d 31:uw")!=std::string::npos);
            // (2|M0) 32x32 mul lowers to (2|M0) 16-bit partial products!
            assert(w71Out.find("mul (2|M0) r122.0<1>:ud r28.0<4;2,2>:uw r30.1<4;2,2>:uw")!=std::string::npos &&
                   w71Out.find("add (2|M0) r26.0<1>:ud r123.0<2;2,1>:ud r122.0<2;2,1>:ud")!=std::string::npos);

            // Wave 72: 64-bit bitwise and/or/xor full 64-bit immediate hiImm fix, 64-bit not, (4|M0) low-16 mul,
            // and RG11B10Float HW vertex unpacking!
            const char *w72Snip =
                "L0:\n"
                "(W) and (1|M0) r10.0<1>:uq r10.0<0;1,0>:uq 0x0000FFFF12345678:uq\n"
                "(W) not (8|M0) r12.0<1>:uq r14.0<4;4,1>:uq\n"
                "(W) mul (4|M0) r20.0<1>:uw r22.0<4;4,1>:ud r24.0<4;4,1>:ud\n"
                "(W) send (8|M0) null r127:f 0x27 0x02000010 {EOT}\n";
            std::string w72Out;
            assert(translateGen11ToGen12Asm(w72Snip,curbe,16,1,1,w72Out,false,nullptr,nullptr,8u,true));
            assert(w72Out.find(":uq")==std::string::npos);
            assert(w72Out.find("and (1|M0) r10.0<1>:ud r10.0<0;1,0>:ud 0x12345678:ud")!=std::string::npos &&
                   w72Out.find("and (1|M0) r10.1<1>:ud r10.1<0;1,0>:ud 0xffff:ud")!=std::string::npos);
            assert(w72Out.find("not (4|M4) r13.1<2>:ud r15.1<8;4,2>:ud")!=std::string::npos);
            assert(w72Out.find("mul (4|M0) r20.0<1>:uw r22.0<8;4,2>:uw r24.0<8;4,2>:uw")!=std::string::npos);
            // RG11B10Float HW vertex unpack: R=1.0 (exp=15,m=0 -> 0x3C0), G=2.0 (exp=16,m=0 -> 0x400), B=0.5 (exp=14,m=0 -> 0x1C0)!
            U32 rg11b10Word = (0x3C0u) | (0x400u << 11) | (0x1C0u << 22);
            unsigned char rg11Vtx[4]={}; std::memcpy(rg11Vtx,&rg11b10Word,4u);
            U32 rg11Out[4]={};
            HwVertexElem rg11El={GenFmtRG11B10Float,0u,0u,false,0u,false,0u,0u};
            assert(unpackHwElement(rg11Vtx,4u,rg11El,rg11Out) &&
                   rg11Out[0]==0x3F800000u && rg11Out[1]==0x40000000u &&
                   rg11Out[2]==0x3F000000u && rg11Out[3]==0x3F800000u);

            // Wave 74: 6-element PBR/skinned VS HW A64 prologue emits 128B stride (shl 7:ud) and 6 dc1 reads!
            RenderTranslateOptions vs6Opts = {};
            vs6Opts.constGrfs = 2u; vs6Opts.sbeAttrs = 4u;
            vs6Opts.vsBufBaseVa = 0x03500000u;
            vs6Opts.isHwVertexFetch = true;
            vs6Opts.hwElemCount = 6u;
            vs6Opts.hwElemMask = 0x442433u; // e0=3, e1=3, e2=4, e3=2, e4=4, e5=4 GRFs -> dstRegs r4,r7,r10,r14,r16,r20!
            std::string vs6Out;
            assert(translateGen11RenderShaderAsm("L0:\nsend (8|M0) null:ud r124 0x26 0x02000010 {EOT}\n", true, vs6Opts, vs6Out));
            assert(vs6Out.find("shl (8|M0) r102.0<1>:ud r4.0<8;8,1>:ud 7:ud")!=std::string::npos &&
                   vs6Out.find("send.dc1 (8|M0) r4 r100 null 0x0 0x043468FF")!=std::string::npos &&
                   vs6Out.find("send.dc1 (8|M0) r16 r100 null 0x0 0x044460FF")!=std::string::npos &&
                   vs6Out.find("send.dc1 (8|M0) r20 r100 null 0x0 0x044460FF")!=std::string::npos);

            // Wave 135: 3DSTATE_VF_COMPONENT_PACKING skipping 0-packed elements (nibble 5u) & shrinking Float3 -> xy (2 GRFs)!
            RenderTranslateOptions vsPackOpts = {};
            vsPackOpts.constGrfs = 0u; vsPackOpts.sbeAttrs = 2u;
            vsPackOpts.vsBufBaseVa = 0x03500000u;
            vsPackOpts.isHwVertexFetch = true;
            vsPackOpts.hwElemCount = 5u;
            vsPackOpts.hwElemMask = 0x44552u; // e0=2 (xy), e1=skip(5), e2=skip(5), e3=4 (c0), e4=4 (c1) -> r2..r3, r4..r7, r8..r11!
            std::string vsPackOut;
            assert(translateGen11RenderShaderAsm("L0:\nsend (8|M0) null:ud r124 0x26 0x02000010 {EOT}\n", true, vsPackOpts, vsPackOut));
            assert(vsPackOut.find("send.dc1 (8|M0) r2 r100 null 0x0 0x04246CFF")!=std::string::npos &&
                   vsPackOut.find("add (8|M0) r100.0<2>:ud r100.0<16;8,2>:ud 48:ud")!=std::string::npos &&
                   vsPackOut.find("send.dc1 (8|M0) r4 r100 null 0x0 0x044460FF")!=std::string::npos &&
                   vsPackOut.find("send.dc1 (8|M0) r8 r100 null 0x0 0x044460FF")!=std::string::npos);
        }
    }

    std::puts("PASS Gen11->Gen12p1 EU ISA translation rules, 3D VS/PS/VB/Tex/QuartzCore/Blur/LiquidGlass/SceneKit/CoreImage-SIMD32/TileY, mach/pow/q lowering and legality negative controls");
}

int main() {
    testPackedLayer();
    testTransfers();
    testGen11Translate();
    alignas(Page) SharedPages pages;
    alignas(Page) U32 stamps[Page/sizeof(U32)];
    std::memset(&pages,0x77,sizeof(pages));
    assert(!initialize(Shared,&pages,sizeof(pages)-1) && pages.records[0]==0x77);
    assert(!initialize(Queue,&pages,sizeof(pages)));
    assert(!initialize(Device,nullptr,Page));
    assert(initialize(Device,stamps,sizeof(stamps)) && !stamps[0]);
    assert(initialize(Shared,&pages,sizeof(pages)));
    assert(pages.capacity==1024 && pages.consumed==1 && pages.produced==1);
    assert(!pages.records[RingBytes-1] && !pages.state[0]);
    const Client device{Device,101,reinterpret_cast<U64>(stamps),sizeof(stamps),0,false};
    const Client shared{Shared,102,reinterpret_cast<U64>(&pages),sizeof(pages),0,false};
    Client queue{Queue,103,0,0,0,false};
    Events events{};
    assert(call(device,2,nullptr,0,&events,sizeof(events))==Result::Success);
    assert(events.count==1 && events.stamps==device.userBase && events.offsets[0]==0);
    for (Client bad : {device,shared}) {
        const Client original=bad;
        bad.userBase=~U64(Page-1);
        assert(!ready(bad));
        bad.userBase=original.userBase+4;
        assert(!ready(bad));
        bad=original;
        --bad.bytes;
        assert(!ready(bad));
        bad=original;
        bad.id=0;
        assert(!ready(bad));
    }
    SharedInfo info{};
    assert(call(shared,9,nullptr,0,&info,sizeof(info))==Result::Success);
    assert(info.state==reinterpret_cast<U64>(pages.state));
    assert(call(device,9,nullptr,0,&info,sizeof(info))==Result::Invalid);
    assert(call(shared,9,&info,sizeof(info),nullptr,0)==Result::Invalid);
    Ring ring{};
    assert(call(shared,10,nullptr,0,&ring,sizeof(ring))==Result::Success);
    assert(ring.consumer==shared.userBase && ring.producer==reinterpret_cast<U64>(&pages.produced) &&
           ring.records==reinterpret_cast<U64>(pages.records));
    assert(call(shared,11,nullptr,0,nullptr,0)==Result::Unsupported);
    {
        // Metal's first -newFence asks for 256 and aborts unless exactly 256 comes back.
        U64 want=256, got=0;
        assert(call(shared,12,&want,sizeof(want),&got,sizeof(got))==Result::Success && got==256u);
        want=0;
        assert(call(shared,12,&want,sizeof(want),&got,sizeof(got))==Result::Invalid);
        want=1ULL<<32;
        assert(call(shared,12,&want,sizeof(want),&got,sizeof(got))==Result::Invalid);
        want=256;
        assert(call(shared,12,&want,4,&got,sizeof(got))==Result::Invalid);
        assert(call(shared,12,&want,sizeof(want),&got,4)==Result::Invalid);
        assert(call(device,12,&want,sizeof(want),&got,sizeof(got))!=Result::Success);
    }
    assert(call(device,10,nullptr,0,&ring,sizeof(ring))==Result::Unsupported);
    U32 hw[162]={};
    assert(call(device,0x18,nullptr,0,hw,sizeof(hw))==Result::Success);
    assert(hw[0]==1 && hw[2]==0x9a688086u && hw[5]==16 && hw[15]==1 && hw[18]==1 && hw[20]==1);
    assert(call(shared,0x18,nullptr,0,hw,sizeof(hw))==Result::Unsupported);
    assert(call(device,0x101,nullptr,0,hw,16)==Result::Unsupported);
    assert(call(shared,0x101,nullptr,0,hw,16)==Result::Success && !hw[0] && !hw[2]);
    QueueInfo request{};
    U64 result=0xcccccccc;
    assert(!registerCompletion(queue,0,3) && !connect(queue,device) && !connect(queue,queue));
    assert(connect(queue,shared) && !connect(queue,shared));
    assert(call(queue,5,&request,sizeof(request),&result,sizeof(result))==Result::Unavailable);
    assert(!registerCompletion(queue,1,3) && !registerCompletion(queue,0,2));
    assert(registerCompletion(queue,0,3) && !registerCompletion(queue,0,3));
    assert(call(queue,5,&request,sizeof(request)-1,&result,8)==Result::Invalid);
    assert(call(queue,5,&request,sizeof(request),&result,7)==Result::Invalid);
    assert(call(queue,1,&request,sizeof(request),&result,8)==Result::Unsupported);
    assert(result==0xcccccccc);
    assert(call(queue,5,&request,sizeof(request),&result,8)==Result::Success && result==queue.id);
    // Queue selector 2: IOAccelCommandQueueSetPriorityAndBackground (12B in, 0 out).
    U32 prio[3]={0,0,0};
    assert(call(queue,2,prio,sizeof(prio),nullptr,0)==Result::Success);
    assert(call(queue,2,prio,sizeof(prio)-4,nullptr,0)==Result::Invalid);
    // Device selector 8 remains unsupported so MTLIGAccelCommandQueue uses its default even seq counter.
    GidGroup gids={};
    assert(call(device,8,nullptr,0,&gids,sizeof(gids))==Result::Unsupported);
    // Refusals leave the entire output unchanged, including the partially valid prefix.
    unsigned char output[608];
    for (unsigned i=0;i<=sizeof(output);++i) {
        if (i==sizeof(Events)) continue;
        std::memset(output,0x89,sizeof(output));
        assert(call(device,2,nullptr,0,output,i)==Result::Invalid);
        for (auto b : output) assert(b==0x89);
    }
    std::puts("PASS connection layouts, stamp/ring ownership, queue order, unsupported work and reply lengths");

    // End-to-end host tests for FP16/vertex unpacking, multi-bpp TileY round-trip,
    // CoreImage SIMD32 + 0x40004 + nSub=2 compute planning, and SceneKit/Viewport/Scissor/
    // Sampler/BlendOp/Multi-format (RGBA16F RT + R8 Tex + D32F Reverse-Z) render planning!
    {
        // 1) Pure-integer fp16ToF32Bits & unpackHwElement (half4, rg8, r8)
        auto f32b=[](float v) { U32 u=0; std::memcpy(&u,&v,4); return u; };
        assert(fp16ToF32Bits(0x0000)==0x00000000u); // +0.0
        assert(fp16ToF32Bits(0x8000)==0x80000000u); // -0.0
        assert(fp16ToF32Bits(0x3C00)==f32b(1.0f));
        assert(fp16ToF32Bits(0xBC00)==f32b(-1.0f));
        assert(fp16ToF32Bits(0x3800)==f32b(0.5f));
        assert(fp16ToF32Bits(0x7BFF)==f32b(65504.0f));
        assert(fp16ToF32Bits(0x0001)==0x33800000u); // subnormal 2^-24
        unsigned char hvtx[16]={};
        const unsigned short h4[4]={0x3C00,0x3800,0xBC00,0x4000}; // 1.0, 0.5, -1.0, 2.0
        std::memcpy(hvtx,h4,8);
        hvtx[8]=255; hvtx[9]=0; hvtx[10]=128;
        U32 ub[4]={};
        assert(unpackHwElement(hvtx,16,{0x084u,0u},ub) &&
               ub[0]==f32b(1.0f) && ub[1]==f32b(0.5f) && ub[2]==f32b(-1.0f) && ub[3]==f32b(2.0f));
        assert(unpackHwElement(hvtx,16,{0x087u,0u},ub) &&
               ub[0]==(0x3C00u | (0x3800u << 16)) && ub[1]==(0xBC00u | (0x4000u << 16)) && ub[3]==1u);
        assert(unpackHwElement(hvtx,16,{0x106u,8u},ub) && ub[0]==f32b(1.0f) && ub[1]==f32b(0.0f));
        assert(unpackHwElement(hvtx,16,{0x140u,10u},ub) && ub[0]==f32b(128.0f/255.0f));
        assert(hwElemGrfCount(0x040u)==3u && hwElemGrfCount(0x084u)==4u && hwElemGrfCount(0x087u)==2u &&
               hwElemGrfCount(0x106u)==2u && hwElemGrfCount(0x140u)==1u);

        // 2) Multi-bpp TileY round-trip (odd widths for bpp=1, 2, 4, 8!)
        for (U32 bpp : {1u, 2u, 4u, 8u}) {
            const U32 w=17u, h=35u;
            const U32 linPitch=w*bpp;
            const U32 tyPitch=((w*bpp+127u)&~127u);
            const U32 tyRows=((h+31u)&~31u);
            std::vector<unsigned char> src(linPitch*h), ty(tyPitch*tyRows,0xAA), dst(linPitch*h,0x55);
            for (size_t i=0;i<src.size();++i) src[i]=static_cast<unsigned char>((i*37u+bpp*13u)&0xFFu);
            copyLinearToTileY(src.data(),linPitch,ty.data(),tyPitch,w,h,bpp);
            copyTileYToLinear(ty.data(),tyPitch,dst.data(),linPitch,w,h,bpp);
            assert(src==dst);
        }

        // Helper Storage<HostMapping> for full planCompute & planRender testing
        struct HostMap {
            mutable std::vector<unsigned char> buf;
            Region region{};
            void close() { buf.clear(); region={}; }
            void alloc(U32 bytes) {
                buf.assign(bytes,0);
                region={buf.data(),U64(0x1000000ULL),bytes};
            }
            bool readExternalRows(U64 off, U32 srcPitch, unsigned char *dst, U32 dstPitch, U32 rowBytes, U32 rows) const {
                if (!rows || !rowBytes) return true;
                if (off>buf.size() || U64(rows-1u)*srcPitch+rowBytes>buf.size()-off) return false;
                for (U32 y=0;y<rows;++y) std::memcpy(dst+U64(y)*dstPitch,buf.data()+off+U64(y)*srcPitch,rowBytes);
                return true;
            }
            bool writeExternalRows(U64 off, U32 dstPitch, const unsigned char *src, U32 srcPitch, U32 rowBytes, U32 rows) const {
                if (!rows || !rowBytes) return true;
                if (off>buf.size() || U64(rows-1u)*dstPitch+rowBytes>buf.size()-off) return false;
                for (U32 y=0;y<rows;++y) std::memcpy(buf.data()+off+U64(y)*dstPitch,src+U64(y)*srcPitch,rowBytes);
                return true;
            }
            bool readExternalDownsampled(U64, U32, U32, U32, U32, U32, unsigned char *, U32, U32, U32, unsigned char *) const { return false; }
        };
        auto *pool=new Storage<HostMap>();
        pool->reset();
        auto addBuf=[&](U32 len, bool drv, bool xfer, bool tileY, U32 w, U32 h, U32 pitch, U32 bpp, U32 fmt) -> U32 {
            const U32 idx=pool->bufferCount++;
            auto &b=pool->buffers[idx];
            b.map.alloc(Page+len);
            b.gpuVA=ScratchVA+Page+U64(idx)*0x100000ULL;
            b.length=len; b.width=w; b.height=h; b.pitch=pitch; b.bpp=bpp; b.genFormat=fmt;
            b.isDriverBuffer=drv; b.transferable=xfer; b.isIOSurface=false; b.isTileY=tileY;
            return idx+1u;
        };
        auto addList=[&](U32 bytes) -> U32 {
            const U32 idx=pool->listCount++;
            pool->lists[idx].alloc(bytes);
            return idx+1u;
        };
        auto writeU32=[](unsigned char *p, U32 off, U32 v) { std::memcpy(p+off,&v,4); };
        auto writeF32=[](unsigned char *p, U32 off, float v) { std::memcpy(p+off,&v,4); };

        // 3) CoreImage SIMD32 + 0x40004 (BTI 4 TileY texture) + nSub=2 (empty trailing render) planCompute test!
        const U32 ciBatchID=addBuf(4096,true,false,false,0,0,0,0,0);
        const U32 ciUniID  =addBuf(4096,true,false,false,0,0,0,0,0);
        const U32 ciDynID  =addBuf(16384,true,false,false,0,0,0,0,0);
        const U32 ciInstID =addBuf(16384,true,false,false,0,0,0,0,0);
        const U32 ciSurfID =addBuf(4096,true,false,false,0,0,0,0,0);
        const U32 ciAuxID  =addBuf(4096,true,false,false,0,0,0,0,0);
        const U32 ciTexID  =addBuf(512*128,false,true,true,128,128,512,4,GenFmtBGRA8Unorm);
        // Populate Gen11 EOT compute kernel at inst+0x2000 (32 bytes = 2 uncompacted instructions, 2nd has EOT bit 127)
        auto *ciInst=pool->buffers[ciInstID-1].map.buf.data()+Page;
        writeU32(ciInst,0x2000,0x00000001u); // nop/mov
        writeU32(ciInst,0x2010,0x00000031u); // uncompacted send (op=0x31)
        writeU32(ciInst,0x201c,0x80000000u); // EOT bit 127
        // Populate IDD at dyn+0x20c0 and CURBE at dyn+0x2100 pointing to ciUniID
        auto *ciDyn=pool->buffers[ciDynID-1].map.buf.data()+Page;
        writeU32(ciDyn,0x20c0+0,0x2000u);      // ksp
        writeU32(ciDyn,0x20c0+16,0x100u);      // btOff = 0x100
        writeU32(ciDyn,0x20c0+20,2u<<16);      // curbeReadRegs=2
        writeU32(ciDyn,0x20c0+28,2u);          // crossThreadRegs=2
        const U64 uniVa=pool->vaOf(ciUniID);
        writeU32(ciDyn,0x2100+0,U32(uniVa));
        writeU32(ciDyn,0x2100+4,U32(uniVa>>32));
        // Binding table at surf+0x100: BTI 4 -> 0xC0 (exact Apple CoreImage surface state offset)
        auto *ciSurf=pool->buffers[ciSurfID-1].map.buf.data()+Page;
        writeU32(ciSurf,0x100+4*4,0x00C0u);
        // Compute batch: MEDIA_INTERFACE_DESCRIPTOR_LOAD (0x70020004) + GPGPU_WALKER SIMD32 (0x7105000d)
        auto *ciBatch=pool->buffers[ciBatchID-1].map.buf.data()+Page;
        writeU32(ciBatch,0,0x70020004u); writeU32(ciBatch,12,0x20c0u);
        writeU32(ciBatch,24,0x7105000du);
        writeU32(ciBatch,24+8,64u); writeU32(ciBatch,24+12,0x2100u);
        writeU32(ciBatch,24+16,(2u<<30)|31u); // SIMD32, tpg=32
        writeU32(ciBatch,24+28,4u); writeU32(ciBatch,24+40,16u); writeU32(ciBatch,24+48,1u);
        // Build nSub=2 segment list + command buffer (sub[0]=compute with 0x40004, sub[1]=empty render)
        const U32 ciSegID=addList(4096), ciCmdID=addList(4096);
        auto *cs=pool->lists[ciSegID-1].region.cpu;
        auto *cc=pool->lists[ciCmdID-1].region.cpu;
        const U32 rc0=8u, rc1=2u;
        const U32 sub0Sz=24u+rc0*88u, sub1Sz=24u+rc1*88u, totSeg=16u+sub0Sz+sub1Sz;
        writeU32(cs,0,2u); writeU32(cs,8,2u); writeU32(cs,12,0x80000000u|totSeg);
        // sub[0] header @16: cmd=[0..148)
        writeU32(cs,16,3u); writeU32(cs,24,0u); writeU32(cs,28,148u); writeU32(cs,32,rc0); writeU32(cs,36,rc0);
        const U32 s0Ids[8]={ciBatchID,ciUniID,ciDynID,ciSurfID,ciInstID,ciAuxID,ciAuxID,ciTexID};
        for (U32 k=0;k<rc0;++k) {
            writeU32(cs,40+k*88,s0Ids[k]);
            writeU32(cs,40+k*88+24,pool->buffers[s0Ids[k]-1].length);
            writeU32(cs,40+k*88+72,(k==7) ? 0x03u : 0x01u); // texOut writable!
        }
        // sub[1] header @16+sub0Sz: empty render cmd=[148..216)
        writeU32(cs,16+sub0Sz,4u); writeU32(cs,16+sub0Sz+8,148u); writeU32(cs,16+sub0Sz+12,216u);
        writeU32(cs,16+sub0Sz+16,rc1); writeU32(cs,16+sub0Sz+20,rc1);
        writeU32(cs,16+sub0Sz+24,ciBatchID); writeU32(cs,16+sub0Sz+24+88,ciUniID);
        // sub[0] commands: 0x40000(28) + 0x40002(36) + 0x40004(56) + 0x40001(28) = 148B
        writeU32(cc,0,0x40000u); writeU32(cc,4,28u);
        writeU32(cc,28,0x40002u); writeU32(cc,32,36u);
        writeU32(cc,28+12,2*8); writeU32(cc,28+16,3*8); writeU32(cc,28+20,4*8);
        writeU32(cc,64,0x40004u); writeU32(cc,68,56u); writeU32(cc,64+16,1u);
        writeU32(cc,64+32,7*8); writeU32(cc,64+40,0x10000u); writeU32(cc,64+44,(4u<<16)|6u);
        writeU32(cc,120,0x40001u); writeU32(cc,124,28u); writeU32(cc,120+12,40u);
        // sub[1] empty render commands: 0x10000(28) + 0x10001(40) = 68B
        writeU32(cc,148,0x10000u); writeU32(cc,152,28u);
        writeU32(cc,176,0x10001u); writeU32(cc,180,40u);
        Submission ciSub={0,1,ciCmdID,ciSegID,11,22};
        auto *cplan=new ComputePlan();
        assert(planCompute(ciSub,*pool,*cplan) && cplan->valid);
        assert(cplan->simd32 && cplan->simdWidth==32u && cplan->threadsPerGroup==32u);
        assert(cplan->useRawIndirect && cplan->indirectBytes==64u &&
               cplan->iddCurbeReadRegs==2u && cplan->iddCrossThreadRegs==2u);
        assert(readWord(cplan->indirectData)==ComputePlan::ArenaDataVA &&
               readWord(cplan->indirectData+4)==0u);
        assert(cplan->groupCountX==4u && cplan->groupCountY==16u);
        assert(cplan->texOut.resID==ciTexID && cplan->texOut.bti==4u && cplan->texOut.isTileY && cplan->texOut.writable);
        {
            using R=ComputeDispatchReject;
            auto rejectField=[&](U32 off,U32 value,R::Check check) {
                auto *field=ciBatch+24u+off;
                const U32 saved=readWord(field);
                writeU32(field,0,value);
                assert(!planCompute(ciSub,*pool,*cplan) && !cplan->valid && cplan->rejectReason==4u);
                const auto &d=cplan->dispatchReject;
                assert(d.check==check && d.walker==0u && d.header==0x7105000du && d.span==16384u);
                assert(d.gx==readWord(ciBatch+52) && d.gy==readWord(ciBatch+64) && d.gz==readWord(ciBatch+72));
                assert(d.length==readWord(ciBatch+32) && d.offset==readWord(ciBatch+36));
                writeU32(field,0,saved);
            };
            rejectField(16,3u<<30,R::Simd);
            writeU32(ciDyn,0x20c0+24,8u<<16);
            rejectField(28,0u,R::Slm);
            writeU32(ciDyn,0x20c0+24,0u);
            rejectField(28,0u,R::GridX); rejectField(28,4097u,R::GridX);
            rejectField(40,0u,R::GridY); rejectField(40,2049u,R::GridY);
            rejectField(48,0u,R::GridZ); rejectField(48,4097u,R::GridZ);
            for (U32 depth : {256u,257u,288u,312u,320u,4096u}) {
                writeU32(ciBatch,24+48,depth);
                assert(planCompute(ciSub,*pool,*cplan) && cplan->valid && cplan->groupCountZ==depth);
            }
            rejectField(28,65u,R::GridVolume); // 65 x 16 x 4096
            assert(!planCompute(ciSub,*pool,*cplan,0u,0u,1u) && cplan->dispatchReject.check==R::ChainedDepth);
            writeU32(ciBatch,24+48,1u);
            writeU32(ciBatch,24+28,4096u);
            rejectField(40,1025u,R::GridVolume);
            writeU32(ciBatch,24+28,4u);
            rejectField(16,(2u<<30)|(2u<<8)|63u,R::Threads);
            rejectField(12,~0u,R::IndirectOffset);
            rejectField(12,16384u-63u,R::IndirectExtent);
            rejectField(8,31u,R::IndirectMinimum);
            assert(planCompute(ciSub,*pool,*cplan) && cplan->dispatchReject.check==R::None);
        }
        // Recheck the heap and token ranges on the indexed path. The producer
        // can update its mapped command buffer after the outer scan.
        writeU32(cc,68u,0u);
        assert(!selectComputeWalker(ciSub,*pool,*cplan,0u) && !cplan->valid);
        writeU32(cc,68u,56u);
        writeU32(ciBatch,12u,0xfffffff0u);
        assert(!planCompute(ciSub,*pool,*cplan));
        writeU32(ciBatch,12u,0x20c0u);
        {
            const U32 limit=ComputePlan::MaxKernelBytes;
            const U32 large=addBuf(limit+Page,true,false,false,0,0,0,0,0);
            auto *kernel=pool->buffers[large-1u].map.buf.data()+Page;
            writeU32(cs,40u+4u*88u,large); writeU32(ciDyn,0x20c0u,0u);
            for (U32 len : {16384u+8u,limit,limit+8u}) {
                std::memset(kernel,0,limit+Page);
                if (len&8u) writeU32(kernel,0u,1u<<29);
                writeU32(kernel,len-16u,0x31u); writeU32(kernel,len-4u,0x80000000u);
                if (len<=limit) {
                    assert(planCompute(ciSub,*pool,*cplan) && cplan->kernelBytes==len);
                    assert(std::memcmp(cplan->kernel,kernel,len)==0);
                } else assert(!planCompute(ciSub,*pool,*cplan) && cplan->rejectReason==5u);
            }
            writeU32(cs,40u+4u*88u,ciInstID); writeU32(ciDyn,0x20c0u,0x2000u);
        }
        {
            const U32 ring=addBuf(65536u,true,false,false,0,0,0,0,0);
            const U64 base=pool->vaOf(ring);
            writeU32(cs,40u+88u,ring);
            writeU32(cs,40u+88u+24u,65536u);
            for (U32 k=0;k<3u;++k) {
                const U64 ptr=base+(k<2u ? 0x8040u+k*64u : 0xe010u);
                writeU32(ciDyn,0x2100u+k*8u,U32(ptr));
                writeU32(ciDyn,0x2104u+k*8u,U32(ptr>>32));
            }
            assert(planCompute(ciSub,*pool,*cplan) && cplan->bindingCount==2u);
            assert(cplan->bindings[0].isDriverUniform && !cplan->bindings[0].writable &&
                   cplan->bindings[0].baseOffset==0x8000u && cplan->bindings[0].copyBytes==0x4000u &&
                   cplan->bindings[1].baseOffset==0xe000u && cplan->bindings[1].copyBytes==0x2000u);
            assert(cplan->curbe[0]==ComputePlan::ArenaDataVA+0x40u && cplan->curbe[2]==ComputePlan::ArenaDataVA+0x80u &&
                   cplan->curbe[4]==ComputePlan::ArenaDataVA+0x4010u);
            writeU32(ciDyn,0x2100u,U32(base+65536u));
            assert(!planCompute(ciSub,*pool,*cplan) && cplan->rejectReason==6u);
            writeU32(cs,40u+88u,ciUniID); writeU32(cs,40u+88u+24u,4096u);
            writeU32(ciDyn,0x2100u,U32(uniVa)); writeU32(ciDyn,0x2104u,U32(uniVa>>32));
            std::memset(ciDyn+0x2108u,0,16u);
        }
        {
            unsigned char samplers[32]={};
            writeU32(samplers,0u,0x08100000u);
            RenderDrawPlan draw={}; draw.psTexID=ciTexID;
            populatePsSamplersHelper(draw,samplers,sizeof(samplers),0xffffffe0u,4u);
            assert(draw.psSamplerRawCount==0u && !draw.psExtraTex[0].samplerFlags);
            populatePsSamplersHelper(draw,samplers,15u,0u,4u);
            assert(draw.psSamplerRawCount==0u);
            populatePsSamplersHelper(draw,samplers,16u,0u,4u);
            assert(draw.psSamplerRawCount==1u && draw.psSamplerRaw[0][0]==0x08100000u);
        }
        // Zero surface-state offset (BTI 4 -> surf+0x00, e.g. single-texture MSL compute) must also bind cleanly!
        writeU32(ciSurf,0x100+4*4,0x0000u);
        assert(planCompute(ciSub,*pool,*cplan) && cplan->texOut.resID==ciTexID && cplan->texOut.bti==4u);
        writeU32(ciSurf,0x100+4*4,0x00C0u);
        // Dirty upper 16 bits in 0x40004 count word (observed 0x4c000001 on 25G342) must still parse cleanly!
        writeU32(cc,64+16,0x4c000001u);
        assert(planCompute(ciSub,*pool,*cplan) && cplan->texOut.resID==ciTexID && cplan->texOut.bti==4u);
        writeU32(cc,64+16,1u);
        // Negative control: corrupt sub[1] token -> must refuse!
        writeU32(cc,148,0x10099u);
        assert(!planCompute(ciSub,*pool,*cplan));
        writeU32(cc,148,0x10000u);

        // Wave 35: nSub=2 Compute (sub[0]) + 180B 0x30003 buffer-copy postBlit (sub[1])!
        {
            const U32 pbSrcID=addBuf(4096,false,true,false,0,0,0,0,0);
            const U32 pbDstID=addBuf(4096,false,true,false,0,0,0,0,0);
            const U32 pbSegID=addList(4096), pbCmdID=addList(4096);
            auto *pbs=pool->lists[pbSegID-1].region.cpu, *pbc=pool->lists[pbCmdID-1].region.cpu;
            std::memcpy(pbc,cc,148u);
            U32 p1=148u;
            auto putW=[&](U32 v) { writeU32(pbc,p1,v); p1+=4; };
            putW(0x10000u); putW(28u); for (int k=0;k<5;++k) putW(0u);
            const U32 cOff=p1;
            for (int k=0;k<28;++k) putW(0u);
            writeU32(pbc,cOff+0,0x30003u); writeU32(pbc,cOff+4,112u); writeU32(pbc,cOff+12,0x10u);
            writeU32(pbc,cOff+32,2u*8u); writeU32(pbc,cOff+36,3u*8u);
            writeU32(pbc,cOff+44,256u); writeU32(pbc,cOff+48,2u); writeU32(pbc,cOff+52,256u);
            writeU32(pbc,cOff+60,256u); writeU32(pbc,cOff+64,2u); writeU32(pbc,cOff+68,256u);
            writeU32(pbc,cOff+72,GenFmtR8Uint); writeU32(pbc,cOff+76,1u<<16);
            writeU32(pbc,cOff+104,256u); writeU32(pbc,cOff+108,1u);
            putW(0x10001u); putW(40u); putW(0u); putW(56u); putW(1u); for (int k=0;k<5;++k) putW(0u);
            const U32 sub1PbSz=24u+4u*88u;
            std::memcpy(pbs,cs,16u+sub0Sz);
            writeU32(pbs,12,0x80000000u|(16u+sub0Sz+sub1PbSz));
            const U32 o1=16u+sub0Sz;
            writeU32(pbs,o1+0,4u); writeU32(pbs,o1+8,148u); writeU32(pbs,o1+12,p1);
            writeU32(pbs,o1+16,4u); writeU32(pbs,o1+20,4u);
            const U32 pbIds[4]={ciBatchID,ciUniID,pbSrcID,pbDstID};
            const U32 pbAcc[4]={0x01u,0x01u,0x14u,0x15u};
            for (U32 k=0;k<4u;++k) {
                writeU32(pbs,o1+24+k*88,pbIds[k]);
                writeU32(pbs,o1+24+k*88+24,pool->buffers[pbIds[k]-1].length);
                writeU32(pbs,o1+24+k*88+72,pbAcc[k]);
            }
            Submission pbSub={0,1,pbCmdID,pbSegID,71,72};
            assert(planCompute(pbSub,*pool,*cplan) && cplan->valid &&
                   cplan->totalWalkers==1u &&
                   cplan->hasPostBlit && cplan->postBlit.count==1u &&
                   cplan->postBlit.ops[0].src.id==pbSrcID && cplan->postBlit.ops[0].dst.id==pbDstID &&
                   cplan->postBlit.ops[0].length==256u);

            // Wave 39: Multi-walker compute (2 GPGPU_WALKERs in one sub[0] + tpg=64 on walker 1) + postBlit in sub[1]!
            const U32 origEndDw=readWord(pbc+120+12);
            // Append a second MEDIA_INTERFACE_DESCRIPTOR_LOAD (0x70020002 -> iddOff=0x2100) + GPGPU_WALKER (tpg=64, gx=8, gy=2)
            // at byte offset 100 in ciBatch (dw 25..44) and update batchEndDw in 0x40001!
            std::memcpy(ciDyn+0x2100,ciDyn+0x20c0,32u);
            writeU32(ciBatch,100+0,0x70020002u); writeU32(ciBatch,100+12,0x2100u);
            std::memcpy(ciBatch+116,ciBatch+24,60u);
            writeU32(ciBatch,116+16,(1u<<30)|63u); // SIMD16, tpg=64!
            writeU32(ciBatch,116+28,8u);           // gx=8
            writeU32(ciBatch,116+40,2u);           // gy=2
            writeU32(pbc,120+12,48u);              // batchEndDw=48 (192B > 176B)
            assert(planCompute(pbSub,*pool,*cplan,0u) && cplan->valid &&
                   cplan->totalWalkers==2u && cplan->threadsPerGroup==32u && cplan->hasPostBlit);
            assert(planCompute(pbSub,*pool,*cplan,1u) && cplan->valid &&
                   cplan->totalWalkers==2u && cplan->threadsPerGroup==64u &&
                   cplan->groupCountX==8u && cplan->groupCountY==2u && cplan->simd16 && cplan->hasPostBlit);
            writeU32(ciBatch,116+48,0u);
            assert(!selectComputeWalker(pbSub,*pool,*cplan,1u) && cplan->dispatchReject.walker==1u &&
                   cplan->dispatchReject.check==ComputeDispatchReject::GridZ && cplan->dispatchReject.threads==64u);
            writeU32(ciBatch,116+48,288u);
            assert(planCompute(pbSub,*pool,*cplan,0u) && !cplan->standalone && cplan->totalWalkers==2u);
            assert(!selectComputeWalker(pbSub,*pool,*cplan,1u) && !cplan->valid &&
                   cplan->dispatchReject.check==ComputeDispatchReject::ChainedDepth && cplan->dispatchReject.walker==1u);
            writeU32(ciBatch,116+48,256u);
            assert(selectComputeWalker(pbSub,*pool,*cplan,1u) && cplan->groupCountZ==256u);
            writeU32(ciBatch,116+48,1u);
            assert(!planCompute(pbSub,*pool,*cplan,2u)); // out-of-range walkerIndex must refuse
            assert(cplan->dispatchReject.check==ComputeDispatchReject::None);
            // Wave 121: WindowServer 2-walker compute where Walker 1 is a pure A64/SLM reduction
            // whose BTI[0..2] all point back to btOff (0x80) and carries no 0x40004 of its own.
            {
                writeU32(ciDyn,0x2100+16,0x80u|3u); // btOff=0x80, btCount=3
                writeU32(ciSurf,0x80u+0u,0x80u); writeU32(ciSurf,0x80u+4u,0x80u); writeU32(ciSurf,0x80u+8u,0x80u);
                writeU32(ciDyn,0x2200+0,U32(uniVa)); writeU32(ciDyn,0x2200+4,U32(uniVa>>32));
                writeU32(ciBatch,116+12,0x2200u); // Walker 1 CURBE -> ciUniID
                assert(planCompute(pbSub,*pool,*cplan,1u) && cplan->valid &&
                       cplan->bindingCount==1u && !cplan->texOut.resID && !cplan->texIn.resID);
                // The first dispatch has an empty binding table and only a
                // uniform. The texture token belongs to the second dispatch.
                writeU32(ciBatch,24+12,0x2200u);
                writeU32(ciDyn,0x20c0+16,0x80u|3u);
                writeU32(ciDyn,0x2100+16,0x100u);
                writeU32(pbc,64u+8u,28u);
                assert(planCompute(pbSub,*pool,*cplan) && cplan->bindingCount==1u && !cplan->texOut.resID);
                assert(selectComputeWalker(pbSub,*pool,*cplan,1u) && cplan->texOut.resID==ciTexID);
                writeU32(ciSurf,0x88u,0xc0u);
                assert(!planCompute(pbSub,*pool,*cplan) && cplan->rejectReason==7u);
                writeU32(pbc,64u+8u,0u);
                writeU32(ciDyn,0x20c0+16,0x100u);
                writeU32(ciBatch,24+12,0x2100u);
                writeU32(ciSurf,0x80u+0u,0u); writeU32(ciSurf,0x80u+4u,0u); writeU32(ciSurf,0x80u+8u,0u);
                std::memset(ciDyn+0x2200,0,64u);
            }
            // Restore ciBatch & pbc
            std::memset(ciBatch+100,0,80u);
            writeU32(pbc,120+12,origEndDw);
        }

        // Wave 20: SIMD8 2D multi-tpg (tpg=4, gy=16) + wide CURBE (crossThreadRegs=10) + BTI 0 texture + SAMPLER_STATE@dyn+0 WRAP!
        {
            writeU32(ciDyn,0x00u+0u,0u);              // Mag=NEAREST at dyn+0
            writeU32(ciDyn,0x00u+12u,(0u<<6)|(1u<<10)); // TCX=WRAP(0), NON_NORM=1 at dyn+0!
            writeU32(ciDyn,0x20c0+12u,(1u<<2));       // sampOff=0, sampCnt=1!
            writeU32(ciDyn,0x20c0+20u,(10u<<16));     // curbeReadRegs=10
            writeU32(ciDyn,0x20c0+28u,10u);           // crossThreadRegs=10 (>8!)
            writeU32(ciBatch,24+8,320u);              // ilen=10 GRFs
            writeU32(ciBatch,24+16,(0u<<30)|3u);      // SIMD8 (0), tpg=4, gy=16!
            writeU32(ciSurf,0x100+0*4,0x00C0u);       // BTI 0 -> SURFTYPE_2D @0xC0
            writeU32(ciSurf,0x00C0u+0u,(1u<<29)|(GenFmtBGRA8Unorm<<18)|(1u<<16)|(1u<<14)|(3u<<12));
            writeU32(ciSurf,0x00C0u+8u,(127u<<16)|127u);
            writeU32(cc,64+44,(0u<<16)|6u);           // hint BTI 0!
            assert(planCompute(ciSub,*pool,*cplan) && cplan->valid);
            assert(cplan->simdWidth==8u && cplan->threadsPerGroup==4u && cplan->groupCountY==16u);
            assert(cplan->useRawIndirect && cplan->texOut.bti==0u);
            assert(cplan->samplerNearest && cplan->samplerUnorm && cplan->samplerAddrMode==0u && !cplan->samplerBorder);

            // Wave 40: 3-texture 0x40004 (surfOff=0,4,8 -> ssOff=0x00,0x40,0x80 with btCount=3) +
            // BGRA8Unorm shader view over BGRA8sRGB texture + auto useRawIndir for SIMD8 BTI 0/1/2!
            {
                const U32 tSegID=addList(4096), tCmdID=addList(4096);
                auto *ts=pool->lists[tSegID-1].region.cpu;
                auto *tc=pool->lists[tCmdID-1].region.cpu;
                const U32 tOutID=addBuf(64*256,false,true,false,64,64,256,4,GenFmtBGRA8sRGB);
                const U32 tIn1ID=addBuf(64*256,false,true,false,64,64,256,4,GenFmtBGRA8Unorm);
                const U32 tIn2ID=addBuf(64*256,false,true,false,64,64,256,4,GenFmtBGRA8Unorm);
                const U32 tSurfID=addBuf(4096,true,false,false,0,0,0,0,0);
                auto *tSurf=pool->buffers[tSurfID-1].map.buf.data()+Page;
                // btOff=0x100, btCount=3: BTI[0]->0x00, BTI[1]->0x40, BTI[2]->0x80 (all BGRA8Unorm views!)
                writeU32(tSurf,0x100+0*4,0x00u); writeU32(tSurf,0x100+1*4,0x40u); writeU32(tSurf,0x100+2*4,0x80u);
                for (U32 k=0;k<3u;++k) {
                    writeU32(tSurf,k*0x40u+0u,(1u<<29)|(GenFmtBGRA8Unorm<<18)|(1u<<16)|(1u<<14));
                    writeU32(tSurf,k*0x40u+8u,(63u<<16)|63u);
                }
                const U32 origBt=readWord(ciDyn+0x20c0+16u);
                const U32 origW4=readWord(ciBatch+24+16u);
                const U32 origGy=readWord(ciBatch+24+40u);
                const U32 origIL=readWord(ciBatch+24+8u);
                writeU32(ciDyn,0x20c0+16u,0x100u|3u);       // btOff=0x100, btCount=3!
                writeU32(ciDyn,0x20c0+20u,(2u<<16));
                writeU32(ciDyn,0x20c0+28u,2u);
                writeU32(ciBatch,24+8u,64u);
                writeU32(ciBatch,24+16u,(0u<<30)|0u);       // SIMD8, tpg=1, gy=1 (initially !useRawIndir!)
                writeU32(ciBatch,24+40u,1u);
                const U32 rcT=10u, s0T=24u+rcT*88u;
                writeU32(ts,0,2u); writeU32(ts,8,1u); writeU32(ts,12,0x80000000u|(16u+s0T));
                writeU32(ts,16,3u); writeU32(ts,24,0u); writeU32(ts,28,28u+36u+120u+28u);
                writeU32(ts,32,rcT); writeU32(ts,36,rcT);
                const U32 idsT[10]={ciBatchID,ciUniID,ciDynID,tSurfID,ciInstID,ciAuxID,ciAuxID,tIn1ID,tIn2ID,tOutID};
                const U32 accT[10]={0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x25,0x25,0x07};
                for (U32 k=0;k<rcT;++k) {
                    writeU32(ts,40+k*88,idsT[k]);
                    writeU32(ts,40+k*88+24,pool->buffers[idsT[k]-1].length);
                    writeU32(ts,40+k*88+72,accT[k]);
                }
                writeU32(tc,0,0x40000u); writeU32(tc,4,28u);
                writeU32(tc,28,0x40002u); writeU32(tc,32,36u);
                writeU32(tc,28+12,2*8); writeU32(tc,28+16,3*8); writeU32(tc,28+20,4*8);
                // 0x40004 with 3 entries (24+3*32 = 120B): surfOff=0 (0x00), 4 (0x40), 8 (0x80)!
                writeU32(tc,64,0x40004u); writeU32(tc,68,120u); writeU32(tc,64+8,6u); writeU32(tc,64+16,3u);
                writeU32(tc,64+32+0*32,7*8); writeU32(tc,64+32+0*32+12,(0u<<16)|0u);
                writeU32(tc,64+32+1*32,8*8); writeU32(tc,64+32+1*32+12,(4u<<16)|2u);
                writeU32(tc,64+32+2*32,9*8); writeU32(tc,64+32+2*32+12,(8u<<16)|4u);
                writeU32(tc,184,0x40001u); writeU32(tc,188,28u); writeU32(tc,184+12,40u);
                Submission tSub={0,1,tCmdID,tSegID,81,82};
                assert(planCompute(tSub,*pool,*cplan) && cplan->valid && cplan->useRawIndirect &&
                       cplan->texOut.resID==tOutID && cplan->texOut.bti==2u && cplan->texOut.genFormat==GenFmtBGRA8Unorm &&
                       cplan->texIn.resID==tIn1ID  && cplan->texIn.bti==0u &&
                       cplan->texIn2.resID==tIn2ID && cplan->texIn2.bti==1u);

                // Wave 41-42: Buffer-backed 2D texture in 0x40004 (MTLBuffer with width=height=bpp=genFormat=0,
                // geometry decoded from SSH DW0/DW2/DW3 + baseOffset from 0x40004 eOff+4=256 with SSH DW8=0)!
                const U32 tBufTexID=addBuf(65536,false,true,false,0,0,0,0,0);
                writeU32(tSurf,0x00u+12u,320u-1u); // DW3 pitch=320
                writeU32(tSurf,0x00u+32u,0u);      // DW8=0 (matching real 25G342!)
                writeU32(tc,64+32+0*32+4,256u);    // 0x40004 eOff+4=256!
                writeU32(ts,40+7*88,tBufTexID);
                writeU32(ts,40+7*88+24,65536u);
                assert(planCompute(tSub,*pool,*cplan) && cplan->valid && cplan->useRawIndirect &&
                       cplan->texIn.resID==tBufTexID && cplan->texIn.bti==0u &&
                       cplan->texIn.width==64u && cplan->texIn.height==64u &&
                       cplan->texIn.pitch==320u && cplan->texIn.bpp==4u &&
                       cplan->texIn.baseOffset==256u && !cplan->texIn.isTileY && !cplan->texIn.isHeapBacking);

                // Wave 43: MTLHeap-backed TileY RGBA32Float (0x000, 16 bpp) texture at eOff+4=0x4000 inside a
                // DriverStorage buffer (!transferable, isDriverBuffer=true, matching binary-verified MTLHeap)!
                const U32 tHeapID=addBuf(1024*1024,true,false,false,0,0,0,0,0);
                writeU32(tSurf,0x40u+0u,(1u<<29)|(GenFmtRGBA32Float<<18)|(1u<<16)|(1u<<14)|(3u<<12)); // 2D TileY RGBA32F!
                writeU32(tSurf,0x40u+8u,(31u<<16)|31u); // 32x32
                writeU32(tSurf,0x40u+12u,512u-1u);      // pitch=512 (32*16, 128B aligned!)
                writeU32(tSurf,0x40u+32u,0u);
                writeU32(tc,64+32+1*32+4,0x4000u);      // sub-allocation offset 0x4000 inside MTLHeap!
                writeU32(ts,40+8*88,tHeapID);
                writeU32(ts,40+8*88+24,1024u*1024u);
                assert(planCompute(tSub,*pool,*cplan) && cplan->valid && cplan->useRawIndirect &&
                       cplan->texIn2.resID==tHeapID && cplan->texIn2.bti==1u &&
                       cplan->texIn2.width==32u && cplan->texIn2.height==32u &&
                       cplan->texIn2.pitch==512u && cplan->texIn2.bpp==16u &&
                       cplan->texIn2.genFormat==GenFmtRGBA32Float && cplan->texIn2.isTileY &&
                       cplan->texIn2.baseOffset==0x4000u && cplan->texIn2.isHeapBacking);

                // Wave 45: Buffer-slot BTI[0]=0 + texture(0) at BTI[1]=0 + texture(1) at BTI[2]=0x40 (btCount=3)!
                // targetSsOff==0 must resolve to BTI[1] (NOT unused buffer slot BTI[0])!
                writeU32(tSurf,0x100+0*4,0x00u); writeU32(tSurf,0x100+1*4,0x00u); writeU32(tSurf,0x100+2*4,0x40u);
                writeU32(tc,68,88u); writeU32(tc,64+16,2u); // 2 textures: surfOff=0 (0x00) and surfOff=4 (0x40)
                writeU32(tc,64+32+0*32,7*8); writeU32(tc,64+32+0*32+4,0u); writeU32(tc,64+32+0*32+12,(0u<<16)|0u);
                writeU32(tc,64+32+1*32,9*8); writeU32(tc,64+32+1*32+4,0u); writeU32(tc,64+32+1*32+12,(4u<<16)|2u);
                writeU32(tc,152,0x40001u); writeU32(tc,156,28u); writeU32(tc,152+12,40u);
                writeU32(ts,28,28u+36u+88u+28u);
                writeU32(ts,40+7*88,tIn1ID); writeU32(ts,40+7*88+24,64u*256u);
                writeU32(tSurf,0x40u+0u,(1u<<29)|(GenFmtBGRA8Unorm<<18)|(1u<<16)|(1u<<14));
                writeU32(tSurf,0x40u+8u,(63u<<16)|63u);
                assert(planCompute(tSub,*pool,*cplan) && cplan->valid && cplan->useRawIndirect &&
                       cplan->texIn.resID==tIn1ID && cplan->texIn.bti==1u &&
                       cplan->texOut.resID==tOutID && cplan->texOut.bti==2u);

                // Wave 46: Reused-queue non-zero chunk base ssOff=0x800 (BTI=[0x800, 0x800, 0x840], btCount=3)
                // and single-texture ssOff=0x40 (BTI=[0x40, 0x40], btCount=2) resolve to BTI[1] (NOT BTI[0])!
                writeU32(tSurf,0x800u+0u,(1u<<29)|(GenFmtBGRA8Unorm<<18)|(1u<<16)|(1u<<14));
                writeU32(tSurf,0x800u+8u,(63u<<16)|63u);
                writeU32(tSurf,0x840u+0u,(1u<<29)|(GenFmtBGRA8Unorm<<18)|(1u<<16)|(1u<<14));
                writeU32(tSurf,0x840u+8u,(63u<<16)|63u);
                writeU32(tSurf,0x100+0*4,0x800u); writeU32(tSurf,0x100+1*4,0x800u); writeU32(tSurf,0x100+2*4,0x840u);
                writeU32(tc,64+32+0*32+12,(0x80u<<16)|0u);
                writeU32(tc,64+32+1*32+12,(0x84u<<16)|2u);
                assert(planCompute(tSub,*pool,*cplan) && cplan->valid && cplan->useRawIndirect &&
                       cplan->texIn.resID==tIn1ID && cplan->texIn.bti==1u &&
                       cplan->texOut.resID==tOutID && cplan->texOut.bti==2u);

                // Single-texture write-only kernel with buffer(0) at BTI[0]=0x40 + texture(0) at BTI[1]=0x40 (btCount=2)
                writeU32(ciDyn,0x20c0+16u,0x100u|2u);
                writeU32(tSurf,0x100+0*4,0x40u); writeU32(tSurf,0x100+1*4,0x40u);
                writeU32(tc,68,56u); writeU32(tc,64+16,1u);
                writeU32(tc,64+32+0*32,9*8); writeU32(tc,64+32+0*32+4,0u); writeU32(tc,64+32+0*32+12,(4u<<16)|2u);
                writeU32(tc,120,0x40001u); writeU32(tc,124,28u); writeU32(tc,120+12,40u);
                writeU32(ts,28,28u+36u+56u+28u);
                assert(planCompute(tSub,*pool,*cplan) && cplan->valid && cplan->useRawIndirect &&
                       cplan->texOut.resID==tOutID && cplan->texOut.bti==1u && cplan->texIn.resID==0u);

                // Wave 65: MTLHeap DriverStorage buffer bound via CURBE VA (writable + non-zero offset)!
                const U32 cHeapBufID=addBuf(65536u,true,false,false,0,0,0,0,0);
                writeU32(ts,40+8*88,cHeapBufID); writeU32(ts,40+8*88+24,65536u); writeU32(ts,40+8*88+72,0x05u);
                const U64 heapVa=pool->vaOf(cHeapBufID)+4096u;
                const U32 savedCurbe0=readWord(ciDyn+0x2100u), savedCurbe1=readWord(ciDyn+0x2104u);
                writeU32(ciDyn,0x2100u,U32(heapVa & 0xFFFFFFFFu));
                writeU32(ciDyn,0x2104u,U32(heapVa >> 32));
                assert(planCompute(tSub,*pool,*cplan) && cplan->valid && cplan->bindingCount>=1u);
                bool foundHeapBind=false;
                for (U32 bi=0u;bi<cplan->bindingCount;++bi) {
                    if (cplan->bindings[bi].resID==cHeapBufID && cplan->bindings[bi].isHeapBacking &&
                        cplan->bindings[bi].writable && !cplan->bindings[bi].isDriverUniform)
                        foundHeapBind=true;
                }
                assert(foundHeapBind);
                // Negative control: CURBE VA pointing into state heap (ciInstID) MUST refuse (rejectReason==6)!
                const U64 badInstVa=pool->vaOf(ciInstID)+64u;
                writeU32(ciDyn,0x2100u,U32(badInstVa & 0xFFFFFFFFu));
                writeU32(ciDyn,0x2104u,U32(badInstVa >> 32));
                assert(!planCompute(tSub,*pool,*cplan) && cplan->rejectReason==6u);
                writeU32(ciDyn,0x2100u,savedCurbe0);
                writeU32(ciDyn,0x2104u,savedCurbe1);

                // Wave 69: 3D compute dispatch (gz=4), IDD DW6 SLM (16KB=5) + BarrierEnable (bit 21),
                // and GPGPU_WALKER RightExecutionMask / BottomExecutionMask + negative control (slmSizeEnc=8)!
                const U32 origDw6=readWord(ciDyn+0x20c0u+24u);
                const U32 origGz=readWord(ciBatch+24u+48u);
                const U32 origRM=readWord(ciBatch+24u+52u), origBM=readWord(ciBatch+24u+56u);
                writeU32(ciDyn,0x20c0u+24u,(1u<<21)|(5u<<16)|4u);
                writeU32(ciBatch,24u+48u,4u);
                writeU32(ciBatch,24u+52u,0x0000003Fu); // partial SIMD8/16 right mask
                writeU32(ciBatch,24u+56u,0x0000FFFFu);
                assert(planCompute(tSub,*pool,*cplan) && cplan->valid && cplan->useRawIndirect &&
                       cplan->groupCountZ==4u && cplan->slmSizeEnc==5u && cplan->barrierEnable &&
                       cplan->rightExecMask==0x3Fu && cplan->bottomExecMask==0xFFFFu);
                writeU32(ciDyn,0x20c0u+24u,(8u<<16)|4u); // invalid slmSizeEnc=8 must fail closed!
                assert(!planCompute(tSub,*pool,*cplan) && cplan->rejectReason==4u);
                writeU32(ciDyn,0x20c0u+24u,origDw6);
                writeU32(ciBatch,24u+48u,origGz);
                writeU32(ciBatch,24u+52u,origRM);
                writeU32(ciBatch,24u+56u,origBM);

                writeU32(ciDyn,0x20c0+16u,origBt);
                writeU32(ciBatch,24+16u,origW4);
                writeU32(ciBatch,24+40u,origGy);
                writeU32(ciBatch,24+8u,origIL);
            }
            // Restore original ciSub state
            writeU32(ciDyn,0x20c0+12u,0u);
            writeU32(ciDyn,0x20c0+20u,(2u<<16));
            writeU32(ciDyn,0x20c0+28u,2u);
            writeU32(ciBatch,24+8,64u);
            writeU32(ciBatch,24+16,(2u<<30)|31u);
            writeU32(cc,64+44,(4u<<16)|6u);
        }

        // 3b) 2-texture CoreImage 0x40004(88) (32-byte entry stride: BTI 4 BGRA8 out + BTI 5 RGBA8 sampled CGImage in)!
        const U32 ciInTexID=addBuf(512*128,false,true,true,128,128,512,4,GenFmtRGBA8Unorm);
        writeU32(ciSurf,0x100+5*4,0x0100u);
        writeU32(ciSurf,0x0100u+0u,(1u<<29)|(GenFmtRGBA8Unorm<<18)|(1u<<16)|(1u<<14)|(3u<<12));
        writeU32(ciSurf,0x0100u+8u,(127u<<16)|127u);
        const U32 ci2SegID=addList(4096), ci2CmdID=addList(4096);
        auto *cs2=pool->lists[ci2SegID-1].buf.data(), *cc2=pool->lists[ci2CmdID-1].buf.data();
        const U32 sub0Sz2=24+9*88;
        writeU32(cs2,0,2u); writeU32(cs2,8,1u); writeU32(cs2,12,0x80000000u|(16u+sub0Sz2));
        writeU32(cs2,16,3u); writeU32(cs2,24,0u); writeU32(cs2,28,180u); writeU32(cs2,32,9u); writeU32(cs2,36,9u);
        const U32 ci2Slots[9]={ciBatchID,ciUniID,ciDynID,ciSurfID,ciInstID,ciBatchID,ciUniID,ciTexID,ciInTexID};
        const U32 ci2Acc[9]  ={0x26,0x6,0x6,0x6,0x6,0x6,0x6,0x7,0x27};
        for (U32 i=0;i<9;++i) { writeU32(cs2,40+i*88,ci2Slots[i]); writeU32(cs2,40+i*88+72,ci2Acc[i]); }
        writeU32(cc2,0,0x40000u); writeU32(cc2,4,28u);
        writeU32(cc2,28,0x40002u); writeU32(cc2,32,36u);
        writeU32(cc2,28+12,2*8); writeU32(cc2,28+16,3*8); writeU32(cc2,28+20,4*8);
        writeU32(cc2,64,0x40004u); writeU32(cc2,68,88u); writeU32(cc2,64+16,2u);
        writeU32(cc2,64+32,7*8); writeU32(cc2,64+44,(4u<<16)|6u);
        writeU32(cc2,64+64,8*8); writeU32(cc2,64+76,8u); // btiHint=0 -> resolved via surf BTI[5] SURFTYPE_2D match!
        writeU32(cc2,152,0x40001u); writeU32(cc2,156,28u); writeU32(cc2,152+12,40u);
        Submission ci2Sub={0,1,ci2CmdID,ci2SegID,13,24};
        assert(planCompute(ci2Sub,*pool,*cplan) && cplan->valid);
        assert(cplan->texOut.resID==ciTexID && cplan->texOut.bti==4u && cplan->texOut.writable);
        assert(cplan->texIn.resID==ciInTexID && cplan->texIn.bti==5u && !cplan->texIn.writable &&
               cplan->texIn.genFormat==GenFmtRGBA8Unorm);

        // 3c) BISECT 3 k_tex layout: btCount=2 (BTI 0 = SURFTYPE_BUFFER, BTI 1 = SURFTYPE_2D TileY BGRA8)!
        const U32 b3DynID=addBuf(16384,true,false,false,0,0,0,0,0);
        const U32 b3SurfID=addBuf(4096,true,false,false,0,0,0,0,0);
        auto *b3Dyn=pool->buffers[b3DynID-1].map.buf.data()+Page;
        auto *b3Surf=pool->buffers[b3SurfID-1].map.buf.data()+Page;
        writeU32(b3Dyn,0x20c0+0,0x2000u);
        writeU32(b3Dyn,0x20c0+16,0x100u|2u); // btOff=0x100, btCount=2
        writeU32(b3Dyn,0x20c0+20,2u<<16);
        writeU32(b3Dyn,0x20c0+28,2u);
        const U64 b3UniVa=pool->vaOf(ciUniID);
        writeU32(b3Dyn,0x2100+0,U32(b3UniVa)); writeU32(b3Dyn,0x2100+4,U32(b3UniVa>>32));
        writeU32(b3Surf,0x100+0*4,0x0040u); // BTI 0 = SURFTYPE_BUFFER
        writeU32(b3Surf,0x0040u+0u,0x87FD4000u);
        {
            unsigned char table[8192]={};
            writeU32(table,4u,64u); writeU32(table,4u*14u,4096u); writeU32(table,4u*62u,64u);
            RenderBindingIndex index;
            index.build(table,sizeof(table),0u,1u);
            assert(index.first(64u)==1u && index.next(64u,1u)==62u && index.next(64u,62u)>=63u);
            assert(index.first(4096u)==14u && index.first(0u)>=63u);
            index.build(table,sizeof(table),~0u,1u);
            assert(index.first(64u)>=63u);
            writeU32(table,64u,0x87fd4000u);
            writeU32(table,72u,(31u<<16)|127u);
            assert(renderRawRange(table,sizeof(table),64u,262144u)==4096u);
            assert(renderRawRange(table,sizeof(table),64u,256u)==256u);
            writeU32(table,76u,1u<<21);
            assert(renderRawRange(table,sizeof(table),64u,262144u)==262144u);
            writeU32(table,64u,0x20000000u); writeU32(table,76u,0u);
            assert(renderRawRange(table,sizeof(table),64u,262144u)==262144u);
        }
        writeU32(b3Surf,0x100+1*4,0x0080u); // BTI 1 = SURFTYPE_2D BGRA8 128x128 TileY
        writeU32(b3Surf,0x0080u+0u,(1u<<29)|(GenFmtBGRA8Unorm<<18)|(1u<<16)|(1u<<14)|(3u<<12));
        writeU32(b3Surf,0x0080u+8u,(127u<<16)|127u);
        const U32 b3SegID=addList(4096), b3CmdID=addList(4096);
        auto *b3s=pool->lists[b3SegID-1].buf.data(), *b3c=pool->lists[b3CmdID-1].buf.data();
        const U32 b3SubSz=24+8*88;
        writeU32(b3s,0,2u); writeU32(b3s,8,1u); writeU32(b3s,12,0x80000000u|(16u+b3SubSz));
        writeU32(b3s,16,3u); writeU32(b3s,24,0u); writeU32(b3s,28,148u); writeU32(b3s,32,8u); writeU32(b3s,36,8u);
        const U32 b3Slots[8]={ciBatchID,ciUniID,b3DynID,b3SurfID,ciInstID,ciBatchID,ciUniID,ciTexID};
        const U32 b3Acc[8]  ={0x26,0x6,0x6,0x6,0x6,0x6,0x6,0x7};
        for (U32 i=0;i<8;++i) { writeU32(b3s,40+i*88,b3Slots[i]); writeU32(b3s,40+i*88+72,b3Acc[i]); }
        writeU32(b3c,0,0x40000u); writeU32(b3c,4,28u);
        writeU32(b3c,28,0x40002u); writeU32(b3c,32,36u);
        writeU32(b3c,28+12,2*8); writeU32(b3c,28+16,3*8); writeU32(b3c,28+20,4*8);
        writeU32(b3c,64,0x40004u); writeU32(b3c,68,56u); writeU32(b3c,64+16,1u);
        writeU32(b3c,64+32,7*8); writeU32(b3c,64+44,0u); // btiHint=0 -> must resolve BTI 1 SURFTYPE_2D!
        writeU32(b3c,120,0x40001u); writeU32(b3c,124,28u); writeU32(b3c,120+12,40u);
        Submission b3Sub={0,1,b3CmdID,b3SegID,15,26};
        assert(planCompute(b3Sub,*pool,*cplan) && cplan->valid);
        assert(cplan->texOut.resID==ciTexID && cplan->texOut.bti==1u && cplan->texOut.writable);
        // Negative control: if BTI 1 is SURFTYPE_BUFFER instead of SURFTYPE_2D, refuse instead of silently dropping tex!
        writeU32(b3Surf,0x0080u+0u,0x87FD4000u);
        assert(!planCompute(b3Sub,*pool,*cplan));
        // 3d) Wave 14c: linear non-IOSurface read-only texture (BISECT 3 k_tex: acc=0x14 -> texIn only, texOut==0!)
        writeU32(b3Surf,0x0080u+0u,(1u<<29)|(GenFmtBGRA8Unorm<<18)|(1u<<16)|(1u<<14));
        const U32 linTexID=addBuf(512*128,false,true,false,128,128,512,4,GenFmtBGRA8Unorm);
        writeU32(b3s,40+7*88,linTexID); writeU32(b3s,40+7*88+72,0x14u); // read-only linear non-IOSurface texture!
        writeU32(b3Dyn,0x20c0+12,0x2200u); // SAMPLER_STATE @0x2200: NEAREST + UNORM + CLAMP_BORDER(4)
        writeU32(b3Dyn,0x2200+0,0u);
        writeU32(b3Dyn,0x2200+12,(1u<<10)|(4u<<6)|(4u<<3)|4u);
        assert(planCompute(b3Sub,*pool,*cplan) && cplan->valid);
        assert(cplan->texOut.resID==0u && cplan->texIn.resID==linTexID &&
               cplan->texIn.bti==1u && !cplan->texIn.isTileY && !cplan->texIn.writable);
        assert(cplan->samplerUnorm && cplan->samplerNearest && cplan->samplerBorder);
        // 3e) Wave 14e: wide cross-thread CURBE (>8 GRFs, crossThreadRegs=10) rebases GRF 9 buffer VA in indirectData!
        writeU32(b3Dyn,0x20c0+20,10u<<16);
        writeU32(b3Dyn,0x20c0+28,10u);
        writeU32(b3Dyn,0x2100+0,0u); writeU32(b3Dyn,0x2100+4,0u); // clear GRF 0 VA
        writeU32(b3Dyn,0x2100+288,U32(b3UniVa)); writeU32(b3Dyn,0x2100+292,U32(b3UniVa>>32)); // GRF 9 VA!
        writeU32(ciBatch,24+8,384u); // ilen = 384B (12 GRFs)
        assert(planCompute(b3Sub,*pool,*cplan) && cplan->valid && cplan->useRawIndirect);
        assert(readWord(cplan->indirectData+288u)==ComputePlan::ArenaDataVA &&
               readWord(cplan->indirectData+292u)==0u);
        // 3f) Wave 15: 1920x1080 1080p compute texture + groupCountY=1080 passes planCompute!
        const U32 hdTexID=addBuf(1920u*1080u*4u,false,true,false,1920,1080,7680,4,GenFmtBGRA8Unorm);
        writeU32(b3Surf,0x0080u+8u,(1079u<<16)|1919u);
        writeU32(b3s,40+7*88,hdTexID);
        writeU32(ciBatch,24+40,1080u); // gy = 1080 (> old 256 limit!)
        assert(planCompute(b3Sub,*pool,*cplan) && cplan->valid &&
               cplan->groupCountY==1080u && cplan->texIn.width==1920u && cplan->texIn.height==1080u);
        writeU32(ciBatch,24+40,16u);
        writeU32(ciBatch,24+8,64u);
        delete cplan;

        // 4) End-to-end planRender: RGBA16F TileY RT + R8 TileY Tex + Reverse-Z D32F + Custom Viewport +
        //    Scissor + Sampler NEAREST/CLAMP + BlendOp + ColorWriteMask + even vbIdx=18 VE(2) {vec3, half4}!
        const U32 rBatchID=addBuf(4096,true,false,false,0,0,0,0,0);
        const U32 rClrVbID=addBuf(4096,true,false,false,0,0,0,0,0);
        const U32 rInstID =addBuf(4096,true,false,false,0,0,0,0,0);
        const U32 rDynID  =addBuf(4096,true,false,false,0,0,0,0,0);
        const U32 rSurfID =addBuf(4096,true,false,false,0,0,0,0,0);
        const U32 rRtID   =addBuf(1024*128,false,true,true,128,128,1024,8,GenFmtRGBA16Float);
        const U32 rTexID  =addBuf(128*64,false,true,true,64,64,128,1,GenFmtR8Unorm);
        const U32 rDepthID=addBuf(512*128,false,false,true,128,128,512,4,0xd8u);
        const U32 rVbID   =addBuf(4096,false,true,false,0,0,0,0,0);
        const U32 rIbID   =addBuf(4096,false,true,false,0,0,0,0,0);
        // Populate VS @0x00 and PS @0x40 (each 16B uncompacted EOT send)
        auto *rInst=pool->buffers[rInstID-1].map.buf.data()+Page;
        writeU32(rInst,0x00,0x00000033u); writeU32(rInst,0x0c,0x80000000u);
        writeU32(rInst,0x40,0x00000034u); writeU32(rInst,0x4c,0x80000000u);
        // Populate dynamic state: SF_CLIP_VIEWPORT @0x40 (16,8,96x64, m22=-0.8f, m32=0.9f), CC_VIEWPORT @0x80 (0.1..0.9),
        // SCISSOR @0xA0 (20,12..100,68), BLEND @0xC0 (writeDisable=8, colOp=1, alpOp=2), SAMPLER @0x100 (NEAREST+CLAMP),
        // COLOR_CALC_STATE @0x140 (blendConst={0.25,0.5,0.75,0.8})!
        auto *rDyn=pool->buffers[rDynID-1].map.buf.data()+Page;
        writeF32(rDyn,0x40+0,48.0f);  writeF32(rDyn,0x40+4,-32.0f); writeF32(rDyn,0x40+8,-0.8f);
        writeF32(rDyn,0x40+12,64.0f); writeF32(rDyn,0x40+16,40.0f); writeF32(rDyn,0x40+20,0.9f);
        writeF32(rDyn,0x80+0,0.1f);   writeF32(rDyn,0x80+4,0.9f);
        writeU32(rDyn,0xA0+0,(12u<<16)|20u); writeU32(rDyn,0xA0+4,(68u<<16)|100u);
        writeU32(rDyn,0xC0+4,0x8u | (1u<<18) | (2u<<5));
        writeU32(rDyn,0x100+0,(1u<<14)); writeU32(rDyn,0x100+12,(1u<<10)|(2u<<6)|(4u<<3)); // Mag=NEAREST(0), Min=LINEAR(1), NON_NORM=1, TCX=CLAMP(2), TCY=CLAMP_BORDER(4)
        writeF32(rDyn,0x140+8,0.25f); writeF32(rDyn,0x140+12,0.5f);
        writeF32(rDyn,0x140+16,0.75f); writeF32(rDyn,0x140+20,0.8f);
        // Binding table at surf+0x100: BTI 0x11 -> 0x10040
        auto *rSurf=pool->buffers[rSurfID-1].map.buf.data()+Page;
        writeU32(rSurf,0x100+0x11*4,0x10040u);
        // Clear VB (192B, Reverse-Z cz=0.0f)
        auto *rClr=pool->buffers[rClrVbID-1].map.buf.data()+Page;
        const float clrVerts[3][8]={{2.0f,4.0f,0.0f,1.0f,0.1f,0.2f,0.3f,1.0f},
                                    {0.0f,4.0f,0.0f,1.0f,0.1f,0.2f,0.3f,1.0f},
                                    {0.0f,0.0f,0.0f,1.0f,0.1f,0.2f,0.3f,1.0f}};
        std::memcpy(rClr,clrVerts,sizeof(clrVerts));
        // Build 3D render batch
        auto *rb=pool->buffers[rBatchID-1].map.buf.data()+Page;
        U32 bo=0;
        auto emit=[&](std::initializer_list<U32> ws) { for (U32 v : ws) { writeU32(rb,bo,v); bo+=4; } };
        emit({0x78040001u, 0x00000000u, 0u}); // 3DSTATE_CLEAR_PARAMS z=0.0f
        emit({0x784b0000u, 0x0fu}); // RECTLIST clear
        emit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0u, 0u, 0u}); // clear draw
        emit({0x78210000u, 0x40u}); // SF_CLIP_VP
        emit({0x78230000u, 0x80u}); // CC_VP
        emit({0x780f0000u, 0xA0u}); // SCISSOR
        emit({0x780e0000u, 0x141u}); // CC_STATE_POINTERS (blend constant @0x140)
        emit({0x78240000u, 0xC1u}); // BLEND
        emit({0x782f0000u, 0x100u}); // SAMPLER_PS
        emit({0x782a0000u, 0x100u}); // BTI_PS
        emit({0x78500003u, (3u<<16)|(1u<<21)|(1u<<9)|(1u<<1), f32b(1.5f), f32b(2.0f), f32b(0.25f)}); // RASTER: CULL_BACK + depthClamp + depthBias + scissorEn=1
        emit({0x784e0002u, 0xF3u, 0u, 0u}); // WM_DS: Reverse-Z GEQUAL(7) + test + write
        emit({0x784d0000u, (1u<<29)|(3u<<14)|(19u<<9)|(1u<<24)|(19u<<19)}); // PS_BLEND
        emit({0x78080003u, (18u<<26)|20u, 0u, 0u, 4096u}); // VB idx=18 stride=20
        emit({0x78090003u, (18u<<26)|(1u<<25)|(0x040u<<16)|0u, 0x11130000u,
                           (18u<<26)|(1u<<25)|(0x084u<<16)|12u, 0x11110000u}); // VE(2): vec3 + half4
        emit({0x780a0003u, (1u<<8), 0u, 0u, 4096u}); // IB U16
        emit({0x781f0004u, (1u<<22), 0u, 0u, 0u, 0u}); // SBE attrs=1
        emit({0x78100007u, 0x00u, 0u, 0u, 0u, 0u, 0u, 1u, 0u}); // VS@0x00 en=1
        emit({0x7820000au, 0x40u, 0u, 0u, 0u, 0u, 1u, (4u<<16), 0u, 0u, 0u, 0u}); // PS@0x40 simd8=1 grf=4
        emit({0x784b0000u, 4u}); // TRILIST
        emit({0x7b000008u, 0x100u, 36u, 0u, 1u, 0u, 0u, 0u, 0u, 0u}); // indexed 36-vert draw
        emit({0x05000000u});
        // Build segment list & command buffer for planRender
        const U32 rSegID=addList(4096), rCmdID=addList(4096);
        auto *rs=pool->lists[rSegID-1].region.cpu;
        auto *rc=pool->lists[rCmdID-1].region.cpu;
        const U32 rRes[10]={rBatchID,rClrVbID,rInstID,rDynID,rSurfID,rRtID,rTexID,rDepthID,rVbID,rIbID};
        const U32 rSubSz=24u+10u*88u;
        writeU32(rs,0,2u); writeU32(rs,8,1u); writeU32(rs,12,0x80000000u|(16u+rSubSz));
        writeU32(rs,16,3u); writeU32(rs,24,0u);
        for (U32 k=0;k<10u;++k) {
            writeU32(rs,40+k*88,rRes[k]);
            writeU32(rs,40+k*88+24,pool->buffers[rRes[k]-1].length);
            writeU32(rs,40+k*88+72,(k==5) ? 0x03u : 0x01u);
        }
        U32 cp=0;
        auto tok=[&](std::initializer_list<U32> ws) { for (U32 v : ws) { writeU32(rc,cp,v); cp+=4; } };
        tok({0x10000u,28u, 0,0,0,0,0});
        tok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0}); // inst=2, dyn=3, surf=4
        tok({0x1000bu,24u, 0, 7*8, 0, 0});           // depth=7
        tok({0x10006u,40u, 0, 7*8, 0,0,0,0,0,0});
        tok({0x10018u,20u, 0, 7*8, 0});
        tok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0}); // RT=5
        tok({0x10005u,28u, 0, 1u, 1*8, 0u, 192u});        // clearVB=1 (192B)
        tok({0x10005u,28u, 4u, 1u, 8*8, 0u, 4096u});      // meshVB=8
        tok({0x10007u,24u, 4u, 9*8, 4096u, 0u});          // IB=9
        tok({0x10009u,48u, 4u, 0, 1u, 0,0,0, 6*8, 0x10040u, 0,0}); // psTex=6
        tok({0x10001u,40u, bo/4, bo/4, 1,0,0,0,0,0});
        writeU32(rs,28,cp); writeU32(rs,32,10u); writeU32(rs,36,10u);
        Submission rSub={0,1,rCmdID,rSegID,33,44};
        auto *rplan=new RenderPlan();
        assert(planRender(rSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
        const auto &dr=rplan->draws[0];
        assert(dr.targetID==rRtID && dr.targetGenFormat==GenFmtRGBA16Float && dr.targetBpp==8u);
        assert(dr.doClear && dr.hasClearRgba &&
               dr.clearRgbaBits[0]==f32b(0.1f) && dr.clearRgbaBits[1]==f32b(0.2f) &&
               dr.clearRgbaBits[2]==f32b(0.3f) && dr.clearRgbaBits[3]==f32b(1.0f));
        assert(dr.hasDepth && dr.depthTestEnable && dr.depthWriteEnable && dr.depthCompareOp==7u && dr.clearDepthBits==0u);
        assert(dr.customViewport && dr.vpOriginX==16u && dr.vpOriginY==8u && dr.vpWidth==96u && dr.vpHeight==64u);
        assert(dr.vpMinDepthBits==f32b(0.1f) && dr.vpMaxDepthBits==f32b(0.9f) &&
               dr.vpScaleZBits==f32b(-0.8f) && dr.vpTransZBits==f32b(0.9f));
        assert(dr.depthClamp && dr.depthBiasBits==f32b(1.5f) &&
               dr.depthSlopeBiasBits==f32b(2.0f) && dr.depthBiasClampBits==f32b(0.25f));
        assert(dr.blendConstRgbaBits[0]==f32b(0.25f) && dr.blendConstRgbaBits[3]==f32b(0.8f));
        assert(dr.scissorEnable && dr.scissorMinX==20u && dr.scissorMinY==12u && dr.scissorMaxX==100u && dr.scissorMaxY==68u);
        assert(dr.colorBlendOp==1u && dr.alphaBlendOp==2u && dr.colorWriteDisableMask==0x8u);
        assert(dr.psTexID==rTexID && dr.psTexGenFormat==GenFmtR8Unorm && dr.psTexBpp==1u);
        assert(dr.samplerFilter==0u && dr.samplerAddrMode==2u &&
               dr.samplerFlags==(0x01u | 0x02u | 0x04u | 0x08u | (4u << 4u)));
        assert(dr.isHwVertexFetch && dr.hwElemCount==2u && dr.hwElemMask==0x43u && dr.hwVbStride==20u && dr.isIndexed);
        {
            // A texture2d shader reading a single layer of an array still
            // sees a 2D view. The original allocation contains three slices.
            constexpr U32 rows=64u, pitch=512u, slice=rows*pitch;
            const U32 pages=addBuf(3u*slice,false,true,true,128u,rows,pitch,4u,GenFmtBGRA8Unorm);
            auto &image=pool->buffers[pages-1u];
            image.mips=1u; image.depth=3u;
            U32 group[44]={};
            group[0]=rBatchID; group[22]=pages; group[28]=image.length; group[40]=3u;
            const auto *entries=reinterpret_cast<const unsigned char *>(group);
            U32 heap[96]={};
            const auto *states=reinterpret_cast<const unsigned char *>(heap);
            heap[1]=256u;
            auto *ss=heap+64u;
            ss[0]=(1u<<29)|(1u<<28)|(GenFmtBGRA8Unorm<<18)|0x17000u;
            ss[1]=rows/4u; ss[2]=127u|((rows-1u)<<16); ss[3]=pitch-1u;
            ss[4]=2u<<18;
            auto &view=rplan->draws[1];
            auto sample=[&]() {
                zeroDrawPlanMeta(view);
                const RenderPlan::SurfBind ref={1u,8u,256u,0u};
                bindDrawPsTexHelper(*pool,entries,states,sizeof(heap),nullptr,0u,0u,~0u,~0u,~0u,1u,
                                    rBatchID,rInstID,rDynID,rSurfID,&ref,1u,nullptr,0u,nullptr,0u,view);
                return view.psTexID==pages;
            };
            U32 id=0,off=0,err=0;bool isHeap=false;ResourceMeta meta={};
            auto render=[&](){
                group[28]=image.length;
                return decodeRtEntryHelper(*pool,entries,0u,rBatchID,0u,8u,256u,0u,states,sizeof(heap),
                    rInstID,rDynID,rSurfID,true,false,id,meta,off,isHeap,&err);
            };
            assert(sample() && view.psTexOffset==2u*slice && view.psTexWidth==128u && view.psTexHeight==rows);
            assert(render() && off==2u*slice && id==pages && !isHeap);
            ss[4]=1u<<18;
            assert(sample() && view.psTexOffset==slice && render() && off==slice);
            ss[4]=0;
            assert(sample() && !view.psTexOffset && render() && !off);
            ss[4]=2u<<18;
            --image.length; assert(!sample() && !render()); ++image.length;
            ss[1]=0u; assert(!sample() && !render());
            ss[1]=8u; assert(!sample() && !render());
            ss[1]=rows/4u; ss[4]=3u<<18; assert(!sample() && !render());
            ss[4]=2u<<18; ss[3]=pitch-2u; assert(!sample() && !render());
            ss[3]=pitch-1u; ss[4]=1u<<18; ss[1]=24u;
            assert(sample() && view.psTexOffset==96u*pitch && render() && off==96u*pitch);
            ss[1]=0x7fffu; ss[4]=0x7ffu<<18; assert(!sample() && !render());
            image.isIOSurface=true; ss[1]=rows/4u; ss[4]=1u<<18;
            assert(!sample() && !render()); image.isIOSurface=false;
        }
        {
            // Move all three state heaps, leave stale valid entries at their
            // old offsets, then change only the surface base back to zero.
            U32 ids[3]={};
            const unsigned char *sources[]={rInst,rDyn,rSurf};
            const U32 dw[]={10u,6u,4u};
            constexpr U32 page=65536u, packet=88u;
            std::memmove(rb+packet,rb,bo);
            std::memset(rb,0,packet); writeU32(rb,0,0x61010014u);
            for (U32 i=0;i<3u;++i) {
                ids[i]=addBuf(page+4096u,true,false,false,0,0,0,0,0);
                auto *heap=pool->buffers[ids[i]-1].map.buf.data()+Page;
                std::memcpy(heap+page,sources[i],4096u);
                if (!i) std::memcpy(heap,sources[i],4096u);
                if (!i) writeU32(heap+page,4u,0x12345678u);
                if (i==2u) writeU32(heap,0x100u+2u*4u,0x10040u);
                const U64 va=pool->vaOf(ids[i])+page;
                writeU32(rb,dw[i]*4u,U32(va)|1u); writeU32(rb,dw[i]*4u+4u,U32(va>>32));
                writeU32(rs,40u+(i+2u)*88u,ids[i]);
            }
            writeU32(rc,cp-28u,(bo+packet)/4u);
            assert(planRender(rSub,*pool,*rplan) && rplan->drawCount==1u && rplan->rebasedDraws==1u);
            assert(dr.psTexID==rTexID && dr.psTexBti==17u && dr.scissorMinX==20u && dr.samplerAddrMode==2u);
            assert(readWord(dr.vs+4u)==0x12345678u);
            writeU32(rb,16u,1u); writeU32(rb,20u,0u);
            assert(planRender(rSub,*pool,*rplan) && dr.psTexBti==2u && dr.scissorMinX==20u);
            for (U32 i=2u;i<5u;++i) writeU32(rs,40u+i*88u,rRes[i]);
            std::memmove(rb,rb+packet,bo);
            writeU32(rc,cp-28u,bo/4u);
            assert(planRender(rSub,*pool,*rplan) && !rplan->rebasedDraws && dr.psTexBti==17u);
        }

        // 4b) Wave 13/14 planRender: wide sbeAttrs=6 + psConstGrfs=11 (CATextLayer), vsA64/psA64 client VA detection,
        //     and BTI priority (vsBufBti=1 preferred over 25; psTexBti=2 preferred over 25)!
        const U32 wConstID=addBuf(4096,true,false,false,0,0,0,0,0);
        const U32 wA64ID  =addBuf(4096,false,true,false,0,0,0,0,0);
        const U32 wTex25ID=addBuf(128*64,false,true,true,64,64,128,1,GenFmtR8Unorm);
        const U64 wConstVa=pool->vaOf(wConstID);
        const U64 wA64Va  =pool->vaOf(wA64ID)+64u;
        const U64 wDrvA64Va=wConstVa+512u; // driver staging buffer (slot[1] setFragmentBytes!) pointer!
        auto *wConst=pool->buffers[wConstID-1].map.buf.data()+Page;
        writeU32(wConst,8,U32(wA64Va)); writeU32(wConst,12,U32(wA64Va>>32));             // VS q=1 -> user buffer wA64Va
        writeU32(wConst,256+16,U32(wDrvA64Va)); writeU32(wConst,256+20,U32(wDrvA64Va>>32)); // PS q=2 -> driver buffer slot[1]!
        writeU32(wConst,256+320,0x3f800000u); // GRF 10 dword 0 (inside 11-GRF PS push constants!)
        // Binding tables: vsBt @0x200 (BTI 1=0x20040, BTI 25=0x20080), psBt @0x300 (BTI 2=0x30040, BTI 25=0x30080)
        writeU32(rSurf,0x200+1*4,0x20040u);
        writeU32(rSurf,0x200+25*4,0x20080u);
        writeU32(rSurf,0x300+2*4,0x30040u);
        writeU32(rSurf,0x300+25*4,0x30080u);
        const U32 wBatchID=addBuf(4096,true,false,false,0,0,0,0,0);
        auto *wb=pool->buffers[wBatchID-1].map.buf.data()+Page;
        U32 wbo=0;
        auto wemit=[&](std::initializer_list<U32> ws) { for (U32 v : ws) { writeU32(wb,wbo,v); wbo+=4; } };
        wemit({0x78260000u, 0x200u}); // BTI_VS
        wemit({0x782a0000u, 0x300u}); // BTI_PS
        wemit({0x78150009u, 6u, 0u, U32(wConstVa), U32(wConstVa>>32), 0,0,0,0,0,0}); // 6-GRF VS push constants!
        wemit({0x78170009u, 11u, 0u, U32(wConstVa+256u), U32((wConstVa+256u)>>32), 0,0,0,0,0,0}); // 11-GRF PS push constants
        wemit({0x781f0004u, (6u<<22), 0u, 0u, 0u, 0u}); // SBE attrs=6
        wemit({0x78100007u, 0x00u, 0u, 0u, 0u, 0u, 0u, 1u, 0u});
        wemit({0x7820000au, 0x40u, 0u, 0u, 0u, 0u, 1u, (4u<<16), 0u, 0u, 0u, 0u});
        wemit({0x784b0000u, 4u});
        wemit({0x7b000008u, 0u, 6u, 0u, 40u, 5u, 0u, 0u, 0u, 0u}); // instanced: 6 verts x 40 instances, startInstance=5!
        wemit({0x05000000u});
        const U32 wSegID=addList(4096), wCmdID=addList(4096);
        auto *ws=pool->lists[wSegID-1].region.cpu, *wc=pool->lists[wCmdID-1].region.cpu;
        const U32 wRes[10]={wBatchID,wConstID,rInstID,rDynID,rSurfID,rRtID,rTexID,wTex25ID,wA64ID,rVbID};
        const U32 wSubSz=24u+10u*88u;
        writeU32(ws,0,2u); writeU32(ws,8,1u); writeU32(ws,12,0x80000000u|(16u+wSubSz));
        writeU32(ws,16,3u); writeU32(ws,24,0u);
        for (U32 k=0;k<10u;++k) {
            writeU32(ws,40+k*88,wRes[k]);
            writeU32(ws,40+k*88+24,pool->buffers[wRes[k]-1].length);
            writeU32(ws,40+k*88+72,(k==5) ? 0x03u : 0x01u);
        }
        U32 wcp=0;
        auto wtok=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(wc,wcp,v); wcp+=4; } };
        wtok({0x10000u,28u, 0,0,0,0,0});
        wtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
        wtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
        // Bind BOTH BTI 1 (wA64ID) and BTI 25 (rVbID) on VS; BOTH BTI 2 (rTexID) and BTI 25 (wTex25ID) on PS;
        // plus a multi-VB 0x10005(40) token with vbCnt=2!
        wtok({0x10005u,40u, 0, 2u, 8*8, 0u, 4096u, 9*8, 0u, 4096u});
        wtok({0x1000du,44u, 0, 0, 2u, 8*8, 0x20040u, 0u, 9*8, 0x20080u, 0u});
        wtok({0x10009u,72u, 0, 0, 2u, 0,0,0, 6*8, 0x30040u, 0,0, 0,0, 7*8, 0x30080u, 0,0});
        wtok({0x10001u,40u, wbo/4, wbo/4, 1,0,0,0,0,0});
        writeU32(ws,28,wcp); writeU32(ws,32,10u); writeU32(ws,36,10u);
        Submission wSub={0,1,wCmdID,wSegID,55,66};
        assert(planRender(wSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
        const auto &wdr=rplan->draws[0];
        assert(wdr.sbeAttrs==6u && wdr.vsConstGrfs==6u && wdr.psConstGrfs==11u && wdr.psConstBits[80]==0x3f800000u);
        assert(wdr.vertexCount==6u && wdr.instanceCount==40u && wdr.startInstance==5u);
        assert(wdr.vsA64Count==1u && wdr.vsA64BufID[0]==wA64ID && wdr.vsA64ConstQ[0]==1u);
        assert(wdr.psA64Count==1u && wdr.psA64BufID[0]==wConstID && wdr.psA64ConstQ[0]==2u);
        assert(wdr.vsBufID==wA64ID && wdr.vsBufBti==1u);
        assert(wdr.psTexID==rTexID && wdr.psTexBti==2u);
        assert(wdr.psExtraTexCount==1u && wdr.psExtraTex[0].id==wTex25ID && wdr.psExtraTex[0].bti==25u);

        // 4c) Wave 14c: empty scissor skips draw (not rendered unclipped!), 4-pointer A64 + 5th overflow refusal,
        //     and extended unpackHwElement formats (R32F, RG16F, RG16Unorm, RG16Snorm, RGBA16Unorm, RGBA8Snorm, R16F, R8Snorm)!
        {
            unsigned char ev[32]={};
            const float f1=0.75f; std::memcpy(ev+0,&f1,4);
            const unsigned short h0=0x3800u, h1=0xBC00u; // 0.5f, -1.0f
            std::memcpy(ev+4,&h0,2); std::memcpy(ev+6,&h1,2);
            const unsigned short u0=65535u, u1=0u;
            std::memcpy(ev+8,&u0,2); std::memcpy(ev+10,&u1,2);
            const short s0=-32768, s1=32767;
            std::memcpy(ev+12,&s0,2); std::memcpy(ev+14,&s1,2);
            ev[16]=static_cast<unsigned char>(-128); ev[17]=127; ev[18]=0; ev[19]=64;
            U32 ub[4]={};
            assert(hwElemGrfCount(GenFmtR32Float)==1u && unpackHwElement(ev,32,{GenFmtR32Float,0u},ub) && ub[0]==f32b(0.75f));
            assert(hwElemGrfCount(GenFmtRG16Float)==2u && unpackHwElement(ev,32,{GenFmtRG16Float,4u},ub) &&
                   ub[0]==f32b(0.5f) && ub[1]==f32b(-1.0f));
            assert(hwElemGrfCount(GenFmtR16Float)==1u && unpackHwElement(ev,32,{GenFmtR16Float,4u},ub) && ub[0]==f32b(0.5f));
            assert(hwElemGrfCount(GenFmtRG16Unorm)==2u && unpackHwElement(ev,32,{GenFmtRG16Unorm,8u},ub) &&
                   ub[0]==f32b(1.0f) && ub[1]==f32b(0.0f));
            assert(hwElemGrfCount(GenFmtRG16Snorm)==2u && unpackHwElement(ev,32,{GenFmtRG16Snorm,12u},ub) &&
                   ub[0]==f32b(-1.0f) && ub[1]==f32b(1.0f));
            assert(hwElemGrfCount(GenFmtRGBA8Snorm)==4u && unpackHwElement(ev,32,{GenFmtRGBA8Snorm,16u},ub) &&
                   ub[0]==f32b(-1.0f) && ub[1]==f32b(1.0f));
            assert(hwElemGrfCount(GenFmtR8Snorm)==1u && unpackHwElement(ev,32,{GenFmtR8Snorm,16u},ub) && ub[0]==f32b(-1.0f));

            // Wave 59: Integer 8/16/32-bit, R16Unorm/Snorm, RG8Snorm & RGB10A2/BGR10A2 vertex formats!
            {
                unsigned char iv[32]={};
                const int i32s[4]={-7, 42, -99, 1000};
                std::memcpy(iv,i32s,16u);
                assert(hwElemGrfCount(GenFmtRGBA32Sint)==4u && unpackHwElement(iv,32,{GenFmtRGBA32Sint,0u},ub) &&
                       int(ub[0])==-7 && ub[1]==42u && int(ub[2])==-99 && ub[3]==1000u);
                assert(hwElemGrfCount(0x041u)==3u && unpackHwElement(iv,32,{0x041u,0u},ub) &&
                       int(ub[0])==-7 && ub[1]==42u && int(ub[2])==-99 && ub[3]==1u);
                assert(hwElemGrfCount(GenFmtRG32Sint)==2u && unpackHwElement(iv,32,{GenFmtRG32Sint,0u},ub) &&
                       int(ub[0])==-7 && ub[1]==42u && ub[3]==1u);
                assert(hwElemGrfCount(GenFmtR32Uint)==1u && unpackHwElement(iv,32,{GenFmtR32Uint,4u},ub) &&
                       ub[0]==42u && ub[3]==1u);
                const short s16s[4]={-300, 500, -1, 32767};
                std::memcpy(iv+16u,s16s,8u);
                assert(hwElemGrfCount(GenFmtRGBA16Sint)==4u && unpackHwElement(iv,32,{GenFmtRGBA16Sint,16u},ub) &&
                       int(ub[0])==-300 && ub[1]==500u && int(ub[2])==-1 && ub[3]==32767u);
                assert(hwElemGrfCount(GenFmtRGBA16Uint)==4u && unpackHwElement(iv,32,{GenFmtRGBA16Uint,16u},ub) &&
                       ub[0]==65236u && ub[1]==500u && ub[2]==65535u && ub[3]==32767u);
                assert(hwElemGrfCount(GenFmtRG16Sint)==2u && unpackHwElement(iv,32,{GenFmtRG16Sint,16u},ub) &&
                       int(ub[0])==-300 && ub[1]==500u && ub[3]==1u);
                assert(hwElemGrfCount(GenFmtR16Unorm)==1u && unpackHwElement(iv,32,{GenFmtR16Unorm,20u},ub) &&
                       ub[0]==f32b(1.0f));
                assert(hwElemGrfCount(GenFmtR16Snorm)==1u && unpackHwElement(iv,32,{GenFmtR16Snorm,22u},ub) &&
                       ub[0]==f32b(1.0f));
                iv[24]=static_cast<unsigned char>(-5); iv[25]=200u; iv[26]=0u; iv[27]=127u;
                assert(hwElemGrfCount(GenFmtRGBA8Sint)==4u && unpackHwElement(iv,32,{GenFmtRGBA8Sint,24u},ub) &&
                       int(ub[0])==-5 && int(ub[1])==-56 && ub[2]==0u && ub[3]==127u);
                assert(hwElemGrfCount(GenFmtRGBA8Uint)==4u && unpackHwElement(iv,32,{GenFmtRGBA8Uint,24u},ub) &&
                       ub[0]==251u && ub[1]==200u && ub[2]==0u && ub[3]==127u);
                assert(hwElemGrfCount(GenFmtRG8Uint)==2u && unpackHwElement(iv,32,{GenFmtRG8Uint,24u},ub) &&
                       ub[0]==251u && ub[1]==200u && ub[3]==1u);
                assert(hwElemGrfCount(GenFmtR8Sint)==1u && unpackHwElement(iv,32,{GenFmtR8Sint,24u},ub) &&
                       int(ub[0])==-5 && ub[3]==1u);
                const U32 pk10=(3u<<30)|(0u<<20)|(1023u<<10)|1023u; // R=1, G=1, B=0, A=1
                std::memcpy(iv+28u,&pk10,4u);
                assert(hwElemGrfCount(GenFmtRGB10A2Unorm)==4u && unpackHwElement(iv,32,{GenFmtRGB10A2Unorm,28u},ub) &&
                       ub[0]==f32b(1.0f) && ub[1]==f32b(1.0f) && ub[2]==f32b(0.0f) && ub[3]==f32b(1.0f));
                assert(hwElemGrfCount(GenFmtBGR10A2Unorm)==4u && unpackHwElement(iv,32,{GenFmtBGR10A2Unorm,28u},ub) &&
                       ub[0]==f32b(0.0f) && ub[1]==f32b(1.0f) && ub[2]==f32b(1.0f) && ub[3]==f32b(1.0f));
            }

            // 8 A64 pointers in VS push constants succeed; 9th matched pointer refuses cleanly with rejectReason=30!
            for (U32 q=0;q<8u;++q) { writeU32(wConst,q*8u,U32(wA64Va+q*16u)); writeU32(wConst,q*8u+4u,U32(wA64Va>>32)); }
            assert(planRender(wSub,*pool,*rplan) && rplan->draws[0].vsA64Count==8u);
            writeU32(wConst,8u*8u,U32(wA64Va+128u)); writeU32(wConst,8u*8u+4u,U32(wA64Va>>32));
            assert(!planRender(wSub,*pool,*rplan) && rplan->rejectReason==30u);
            for (U32 q=4u;q<9u;++q) { writeU32(wConst,q*8u,0u); writeU32(wConst,q*8u+4u,0u); }

            // Empty scissor rect on rSub (minX=20 > maxX=10) skips draw while preserving pending clear (clearOnly=true)!
            writeU32(rDyn,0xA0+4,(68u<<16)|10u);
            assert(planRender(rSub,*pool,*rplan) && rplan->valid && rplan->drawCount==0u &&
                   rplan->clearOnly && rplan->targetID==rRtID);
            writeU32(rDyn,0xA0+4,(68u<<16)|100u);
            // Sampler CLAMP_BORDER(4, clampToZero) & MIRROR(1) preserved verbatim by planRender!
            writeU32(rDyn,0x100+12,(4u<<6));
            assert(planRender(rSub,*pool,*rplan) && rplan->draws[0].samplerAddrMode==4u);
            writeU32(rDyn,0x100+12,(1u<<6));
            assert(planRender(rSub,*pool,*rplan) && rplan->draws[0].samplerAddrMode==1u);
            writeU32(rDyn,0x100+12,(2u<<6));
            assert(planRender(rSub,*pool,*rplan) && rplan->drawCount==1u);

            // External (bytesOf==nullptr) TileY round-trip (writeLinearToTileY -> readTileYToLinear & readTileYDownsampled)!
            const U32 tyW=72u, tyH=40u, tyPitch=384u, tyBpp=4u, tyAlloc=64u*tyPitch;
            const U32 extTyID=addBuf(tyAlloc,false,true,true,tyW,tyH,tyPitch,tyBpp,GenFmtBGRA8Unorm);
            auto &extSlot=pool->buffers[extTyID-1];
            extSlot.isExternal=true;
            extSlot.externalData=nullptr; // force streamed readData/writeData path!
            // Populate external backing buffer via HostMap's backing memory
            extSlot.map.buf.assign(tyAlloc,0u);
            extSlot.map.region={extSlot.map.buf.data(),0x500000u,tyAlloc};
            std::vector<unsigned char> linSrc(tyH*tyW*tyBpp), linOut(tyH*tyW*tyBpp,0), dsOut((tyH/2)*(tyW/2)*tyBpp,0);
            for (U32 y=0;y<tyH;++y)
                for (U32 x=0;x<tyW;++x) {
                    const U32 px=0xFF000000u | ((y*7u & 0xFFu)<<16) | ((x*3u & 0xFFu)<<8) | ((x^y)&0xFFu);
                    std::memcpy(linSrc.data()+(y*tyW+x)*4u,&px,4u);
                }
            std::vector<unsigned char> tileScratch(8192u); // tiny 2-tile scratch forces multi-chunk streaming!
            assert(pool->writeLinearToTileY(extTyID,0u,tyPitch,linSrc.data(),tyW*tyBpp,tyW,tyH,tyBpp,
                                            tileScratch.data(),U32(tileScratch.size())));
            // Verify raw backing bytes match exact hardware tileYOffset layout!
            U32 refPx=0, rawPx=0;
            std::memcpy(&refPx,linSrc.data()+(35u*tyW+67u)*4u,4u);
            std::memcpy(&rawPx,extSlot.map.buf.data()+tileYOffset(67u*4u,35u,tyPitch),4u);
            assert(rawPx==refPx);
            assert(pool->readTileYToLinear(extTyID,0u,tyPitch,linOut.data(),tyW*tyBpp,tyW,tyH,tyBpp,
                                           tileScratch.data(),U32(tileScratch.size())));
            assert(linOut==linSrc);
            assert(pool->readTileYDownsampled(extTyID,0u,tyPitch,tyW,tyH,2u,tyBpp,dsOut.data(),(tyW/2)*tyBpp,
                                              tyW/2,tyH/2,tileScratch.data(),U32(tileScratch.size())));
            for (U32 y=0;y<tyH/2;++y)
                for (U32 x=0;x<tyW/2;++x)
                    assert(!std::memcmp(dsOut.data()+(y*(tyW/2)+x)*4u,linSrc.data()+((y*2u)*tyW+(x*2u))*4u,4u));

            // Wave 21: External TileY partial-tile subrect writeTileYRect + readTileYRect (RMW preserves border pixels!)
            const U32 subX=13u*4u, subY=7u, subWBytes=29u*4u, subH=27u; // crosses both 128B X-tile and 32-row Y-band!
            std::vector<unsigned char> subIn(subH*subWBytes), subOut(subH*subWBytes,0);
            for (U32 i=0;i<subIn.size();++i) subIn[i]=static_cast<unsigned char>((i*37u+11u)&0xFFu);
            assert(pool->writeTileYRect(extTyID,0u,tyPitch,subX,subY,subIn.data(),subWBytes,subWBytes,subH,
                                        tileScratch.data(),U32(tileScratch.size())));
            assert(pool->readTileYRect(extTyID,0u,tyPitch,subX,subY,subOut.data(),subWBytes,subWBytes,subH,
                                       tileScratch.data(),U32(tileScratch.size())));
            assert(subOut==subIn);
            // Verify surrounding pixels outside subrect were preserved byte-for-byte by RMW!
            assert(pool->readTileYToLinear(extTyID,0u,tyPitch,linOut.data(),tyW*tyBpp,tyW,tyH,tyBpp,
                                           tileScratch.data(),U32(tileScratch.size())));
            for (U32 y=0;y<tyH;++y) {
                for (U32 x=0;x<tyW;++x) {
                    const bool inside=(x>=13u && x<13u+29u && y>=subY && y<subY+subH);
                    const unsigned char *got=linOut.data()+(y*tyW+x)*4u;
                    const unsigned char *exp=inside
                        ? (subIn.data()+((y-subY)*29u+(x-13u))*4u)
                        : (linSrc.data()+(y*tyW+x)*4u);
                    assert(!std::memcmp(got,exp,4u));
                }
            }

            // 4d) Wave 14e: Multi-VB hardware vertex fetch (vbi=0 stride=12 vec3 pos in rVbID, vbi=1 stride=8 vec2 UV in wA64ID)!
            const U32 mBatchID=addBuf(4096,true,false,false,0,0,0,0,0);
            auto *mb=pool->buffers[mBatchID-1].map.buf.data()+Page;
            U32 mbo=0;
            auto memit=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(mb,mbo,v); mbo+=4; } };
            const U32 vbPktDw=mbo/4u;
            // 3DSTATE_VERTEX_BUFFERS with 2 entries: vbi=0 stride=12, vbi=1 stride=8 (1 + 2*4 = 9 dwords -> hdr=0x78080007)
            memit({0x78080007u, (0u<<26)|12u, 0,0,4096u, (1u<<26)|8u, 0,0,4096u});
            memit({0x78090003u, (0u<<26)|(1u<<25)|(0x040u<<16)|0u, 0x11130000u,
                                (1u<<26)|(1u<<25)|(0x085u<<16)|0u, 0x11330000u});
            memit({0x781f0004u, (1u<<22), 0,0,0,0});
            memit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
            memit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
            memit({0x784b0000u, 4u});
            memit({0x7b000008u, 0u, 6u, 0u, 1u, 0u, 0u, 0,0,0});
            memit({0x05000000u});
            const U32 mSegID=addList(4096), mCmdID=addList(4096);
            auto *ms=pool->lists[mSegID-1].region.cpu, *mc=pool->lists[mCmdID-1].region.cpu;
            const U32 mRes[8]={mBatchID,wConstID,rInstID,rDynID,rSurfID,rRtID,rVbID,wA64ID};
            const U32 mSubSz=24u+8u*88u;
            writeU32(ms,0,2u); writeU32(ms,8,1u); writeU32(ms,12,0x80000000u|(16u+mSubSz));
            writeU32(ms,16,3u); writeU32(ms,24,0u);
            for (U32 k=0;k<8u;++k) {
                writeU32(ms,40+k*88,mRes[k]);
                writeU32(ms,40+k*88+24,pool->buffers[mRes[k]-1].length);
                writeU32(ms,40+k*88+72,(k==5) ? 0x03u : 0x01u);
            }
            U32 mcp=0;
            auto mtok=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(mc,mcp,v); mcp+=4; } };
            mtok({0x10000u,28u, 0,0,0,0,0});
            mtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
            mtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
            mtok({0x10005u,40u, vbPktDw, 2u, 6*8, 0u, 4096u, 7*8, 16u, 4096u}); // entry 0=rVbID@0, entry 1=wA64ID@16!
            mtok({0x10001u,40u, mbo/4, mbo/4, 1,0,0,0,0,0});
            writeU32(ms,28,mcp); writeU32(ms,32,8u); writeU32(ms,36,8u);
            Submission mSub={0,1,mCmdID,mSegID,77,88};
            assert(planRender(mSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
            const auto &mdr=rplan->draws[0];
            assert(mdr.isHwVertexFetch && mdr.hwVbCount==2u && mdr.hwElemCount==2u);
            assert(mdr.hwVbs[0].id==rVbID && mdr.hwVbs[0].stride==12u && mdr.hwVbs[0].offset==0u);
            assert(mdr.hwVbs[1].id==wA64ID && mdr.hwVbs[1].stride==8u && mdr.hwVbs[1].offset==16u);
            assert(mdr.hwElems[0].vbSlot==0u && mdr.hwElems[1].vbSlot==1u);

            // Wave 20: Instanced Multi-VB hardware vertex fetch (3DSTATE_VF_INSTANCING el 1 perInstance=1, stepRate=2)
            // + negative control when 3DSTATE_VF_SGVS enables InstanceIDEnable (bit 31)!
            mbo=0u;
            memit({0x78080007u, (0u<<26)|12u, 0,0,4096u, (1u<<26)|8u, 0,0,4096u});
            memit({0x78090003u, (0u<<26)|(1u<<25)|(0x040u<<16)|0u, 0x11130000u,
                                (1u<<26)|(1u<<25)|(0x085u<<16)|0u, 0x11330000u});
            memit({0x78490001u, (1u<<8)|1u, 2u}); // el 1 per-instance, stepRate=2!
            memit({0x784a0000u, 0u});             // SGVS InstanceIDEnable=0
            memit({0x781f0004u, (1u<<22), 0,0,0,0});
            memit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
            memit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
            memit({0x784b0000u, 4u});
            memit({0x7b000008u, 0u, 3u, 0u, 4u, 1u, 0u, 0,0,0}); // 3 verts x 4 instances, startInstance=1!
            memit({0x05000000u});
            writeU32(mc,mcp-40u+8u,mbo/4u); writeU32(mc,mcp-40u+12u,mbo/4u);
            assert(planRender(mSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
            assert(rplan->draws[0].isHwVertexFetch && rplan->draws[0].instanceCount==4u && rplan->draws[0].startInstance==1u);
            assert(!rplan->draws[0].hwElems[0].perInstance &&
                   rplan->draws[0].hwElems[1].perInstance && rplan->draws[0].hwElems[1].stepRate==2u);
            // Wave 50: SGVS InstanceIDEnable + VertexIDEnable + SGVS_2 BaseInstance auto-append synthetic elem 2!
            writeU32(mb,(9u+5u+3u+1u)*4u,(1u<<31)|(1u<<29)|(2u<<16)|(1u<<15)|(0u<<13)|2u); // elem 2: X=VID, Y=IID!
            assert(planRender(mSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u &&
                   rplan->draws[0].isHwVertexFetch && rplan->draws[0].hwElemCount==3u &&
                   rplan->draws[0].hwElems[2].isSynthetic && rplan->draws[0].hwElems[2].synthGrfs==2u &&
                   rplan->draws[0].hwElemMask==0x223u &&
                   rplan->draws[0].sgvsVertEn && rplan->draws[0].sgvsVertElem==2u && rplan->draws[0].sgvsVertComp==0u &&
                   rplan->draws[0].sgvsInstEn && rplan->draws[0].sgvsInstElem==2u && rplan->draws[0].sgvsInstComp==1u);
            // Negative control: SGVS element index >= MaxHwElems (8) must refuse with rejectReason=31!
            writeU32(mb,(9u+5u+3u+1u)*4u,(1u<<31)|(8u<<16));
            assert(!planRender(mSub,*pool,*rplan) && rplan->rejectReason==31u);
            // Also verify 3DSTATE_VF_SGVS_2 (BaseVertex + BaseInstance) + explicit synthetic VERTEX_ELEMENT!
            writeU32(mb,(9u+5u+3u+1u)*4u,0u); // reset SGVS before Wave 22 test
            // Wave 22: SIMD16-only 3DSTATE_PS (DW6=2, StartGRF0=7) + 3DSTATE_PS_EXTRA PixelShaderKillsPixel (bit 25)!
            mbo=0u;
            memit({0x78080007u, (0u<<26)|12u, 0,0,4096u, (1u<<26)|8u, 0,0,4096u});
            memit({0x78090003u, (0u<<26)|(1u<<25)|(0x040u<<16)|0u, 0x11130000u,
                                (1u<<26)|(1u<<25)|(0x085u<<16)|0u, 0x11330000u});
            memit({0x781f0004u, (1u<<22), 0,0,0,0});
            memit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
            memit({0x7820000au, 0x40u, 0,0,0,0, 2u,(7u<<16), 0,0,0,0}); // SIMD16-only (DW6=2), StartGRF0=7!
            memit({0x784f0000u, (1u<<31)|(1u<<28)|(1u<<8)});            // PS_EXTRA PixelShaderKillsPixel=1 (Gen11/12 DW1 bit 28)!
            memit({0x784b0000u, 4u});
            memit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
            memit({0x05000000u});
            writeU32(mc,mcp-40u+8u,mbo/4u); writeU32(mc,mcp-40u+12u,mbo/4u);
            assert(planRender(mSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
            assert(rplan->draws[0].psSimd16 && rplan->draws[0].psKillsPixel && rplan->draws[0].psAttrStartGrf==7u);
            assert(!rplan->draws[0].noPs && rplan->draws[0].psBytes!=0u);

            // No fragment function: 3DSTATE_WM words as emitted by Apple on 25G342 for a stencil-only
            // pipeline (0x80480184, ForceOff) and a normal one (0x80000284). 3DSTATE_PS stays stale.
            for (U32 wm : {0x80480184u, 0x80000284u}) {
                mbo=0u;
                memit({0x78080007u, (0u<<26)|12u, 0,0,4096u, (1u<<26)|8u, 0,0,4096u});
                memit({0x78090003u, (0u<<26)|(1u<<25)|(0x040u<<16)|0u, 0x11130000u,
                                    (1u<<26)|(1u<<25)|(0x085u<<16)|0u, 0x11330000u});
                memit({0x781f0004u, (1u<<22), 0,0,0,0});
                memit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
                memit({0x7820000au, 0x40u, 0,0,0,0, 2u,(7u<<16), 0,0,0,0});
                memit({0x784f0000u, (1u<<31)|(1u<<28)|(1u<<8)});
                memit({0x78140000u, wm});
                memit({0x784b0000u, 4u});
                memit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                memit({0x05000000u});
                writeU32(mc,mcp-40u+8u,mbo/4u); writeU32(mc,mcp-40u+12u,mbo/4u);
                assert(planRender(mSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
                const auto &nd=rplan->draws[0];
                const bool wantNoPs=(wm==0x80480184u);
                assert(nd.noPs==wantNoPs && (nd.psBytes==0u)==wantNoPs && nd.vsBytes!=0u);
                assert(nd.psSimd16==!wantNoPs && nd.psKillsPixel==!wantNoPs);
                if (wantNoPs) {
                    assert(!nd.psTexID && !nd.psConstGrfs && !nd.psA64Count && !nd.psExtraTexCount && !nd.psSamplerRawCount);
                    for (U32 k=0;k<RenderDrawPlan::MaxPsBufs;++k) assert(!nd.psBufID[k] && !nd.psBufBti[k]);
                }
            }

            // Wave 24: PS buffers resolved from BOTH 0x1000c (BTI 0x10) & 0x1000d (BTI 2 & BTI 0x11, >4096B)!
            {
                const U32 lutBufID=addBuf(16384,false,true,false,0,0,0,0,0);
                auto *rs=pool->buffers[rSurfID-1].map.buf.data()+Page;
                // Set up PS binding table at 0x200: BTI 2 -> 0x300 (SURFTYPE_BUFFER), BTI 0x10 -> 0x340, BTI 0x11 -> 0x380
                writeU32(rs,0x200+2u*4u,0x300u);
                writeU32(rs,0x200+0x10u*4u,0x340u);
                writeU32(rs,0x200+0x11u*4u,0x380u);
                writeU32(rs,0x300u,(4u<<29)); // SURFTYPE_BUFFER
                writeU32(rs,0x340u,(4u<<29));
                writeU32(rs,0x380u,(4u<<29));
                mbo=0u;
                memit({0x78080007u, (0u<<26)|12u, 0,0,4096u, (1u<<26)|8u, 0,0,4096u});
                memit({0x78090003u, (0u<<26)|(1u<<25)|(0x040u<<16)|0u, 0x11130000u,
                                    (1u<<26)|(1u<<25)|(0x085u<<16)|0u, 0x11330000u});
                memit({0x782a0000u, 0x200u}); // 3DSTATE_BINDING_TABLE_POINTERS_PS = 0x200
                memit({0x781f0004u, (1u<<22), 0,0,0,0});
                memit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
                memit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
                memit({0x784b0000u, 4u});
                memit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                memit({0x05000000u});
                const U32 pSegID=addList(4096), pCmdID=addList(4096);
                auto *ps2=pool->lists[pSegID-1].region.cpu, *pc2=pool->lists[pCmdID-1].region.cpu;
                const U32 pRes[9]={mBatchID,wConstID,rInstID,rDynID,rSurfID,rRtID,rVbID,wA64ID,lutBufID};
                const U32 pSubSz=24u+9u*88u;
                writeU32(ps2,0,2u); writeU32(ps2,8,1u); writeU32(ps2,12,0x80000000u|(16u+pSubSz));
                writeU32(ps2,16,3u); writeU32(ps2,24,0u);
                for (U32 k=0;k<9u;++k) {
                    writeU32(ps2,40+k*88,pRes[k]);
                    writeU32(ps2,40+k*88+24,pool->buffers[pRes[k]-1].length);
                    writeU32(ps2,40+k*88+72,(k==5) ? 0x03u : 0x01u);
                }
                // Case A (832B pattern): 0x1000c binds BTI 0x10 (wConstID) + 0x1000d binds BTI 0x11 (lutBufID, 16384B)
                U32 pcp=0;
                auto ptok=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(pc2,pcp,v); pcp+=4; } };
                ptok({0x10000u,28u, 0,0,0,0,0});
                ptok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                ptok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
                ptok({0x10005u,40u, 0u, 2u, 6*8, 0u, 4096u, 7*8, 0u, 4096u});
                ptok({0x1000cu,32u, 0u, 0u, 1u, 1*8, 0x340u, 0u}); // BTI 0x10
                ptok({0x1000du,32u, 0u, 0u, 1u, 8*8, 0x380u, 0u}); // BTI 0x11 via 0x1000d!
                ptok({0x10001u,40u, mbo/4, mbo/4, 1,0,0,0,0,0});
                writeU32(ps2,28,pcp); writeU32(ps2,32,9u); writeU32(ps2,36,9u);
                Submission pSub={0,1,pCmdID,pSegID,91,92};
                assert(planRender(pSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
                assert(rplan->draws[0].psBufID[0]==wConstID && rplan->draws[0].psBufBti[0]==0x10u);
                assert(rplan->draws[0].psBufID[1]==lutBufID && rplan->draws[0].psBufBti[1]==0x11u &&
                       rplan->draws[0].psBufBytes[1]==16384u);
                // Case B (576B pattern with 3 simultaneous PS buffers at BTIs 2, 8, 9!):
                // Even when BTIs 8 & 9 appear later in 0x1000d, BTI 2 MUST be captured in psBuf[0..3]!
                writeU32(rs,0x200+8u*4u,0x3c0u); writeU32(rs,0x3c0u,(4u<<29));
                writeU32(rs,0x200+9u*4u,0x400u); writeU32(rs,0x400u,(4u<<29));
                pcp=0;
                ptok({0x10000u,28u, 0,0,0,0,0});
                ptok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                ptok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
                ptok({0x10005u,40u, 0u, 2u, 6*8, 0u, 4096u, 7*8, 0u, 4096u});
                ptok({0x1000du,56u, 0u, 0u, 3u, 8*8, 0x300u, 0u, 1*8, 0x3c0u, 0u, 7*8, 0x400u, 0u}); // BTI 2, 8, 9!
                ptok({0x10001u,40u, mbo/4, mbo/4, 1,0,0,0,0,0});
                writeU32(ps2,28,pcp);
                assert(planRender(pSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
                assert(rplan->draws[0].psBufID[0]==lutBufID && rplan->draws[0].psBufBti[0]==2u &&
                       rplan->draws[0].psBufBytes[0]==16384u);
                assert(rplan->draws[0].psBufBti[1]==9u && rplan->draws[0].psBufBti[2]==8u);
                // Wave 26b: Aliased SURFACE_STATE in psBtOff (BOTH BTI 2 and BTI 0x11 pointing to 0x300,
                // exact RenderBox 832B pattern!) must bind BOTH BTI 2 and BTI 0x11!
                writeU32(rs,0x200+0x11u*4u,0x300u);
                assert(planRender(pSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
                bool sawBti2=false, sawBti17=false;
                for (U32 k=0;k<RenderDrawPlan::MaxPsBufs;++k) {
                    if (rplan->draws[0].psBufID[k]==lutBufID && rplan->draws[0].psBufBti[k]==2u) sawBti2=true;
                    if (rplan->draws[0].psBufID[k]==lutBufID && rplan->draws[0].psBufBti[k]==0x11u) sawBti17=true;
                }
                assert(sawBti2 && sawBti17);
                writeU32(rs,0x200+0x11u*4u,0x380u);
                // Wave 26+61: Upper-16-bit & read-reuse flags on RT slotAcc (0x00010003, 0x23, 0x13, 0x27)
                // validate as RT write ((acc & 0x03) == 0x03), while read-only (0x00010001, 0x14) still rejects!
                writeU32(ps2,40+5u*88+72,0x00010003u);
                assert(planRender(pSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
                writeU32(ps2,40+5u*88+72,0x00000023u); // RT write + sampled read reuse!
                assert(planRender(pSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
                writeU32(ps2,40+5u*88+72,0x00000027u); // RT write + compute read/write reuse!
                assert(planRender(pSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
                // Read-only RT slotAcc (0x00010001) must still reject with reason=10!
                writeU32(ps2,40+5u*88+72,0x00010001u);
                assert(!planRender(pSub,*pool,*rplan) && rplan->rejectReason==10u);
                writeU32(ps2,40+5u*88+72,0x03u);
                // Wave 27: Multi-subsegment render pass where sub[1] is 116B (0x10000+0x10004+0x10001,
                // inheriting 0x10003 inst/dyn/surf from sub[0]) + sub[2] is empty 68B tail (0x10000+0x10001)!
                {
                    const U32 b2ID=addBuf(4096,true,false,false,0,0,0,0,0);
                    auto *b2=pool->buffers[b2ID-1].map.buf.data()+Page;
                    // Copy identical valid draw batch into both sub[0] (offset 0) and sub[1] (offset mbo)
                    std::memcpy(b2,mb,mbo);
                    std::memcpy(b2+mbo,mb,mbo);
                    const U32 mpSegID=addList(4096), mpCmdID=addList(4096);
                    auto *mps=pool->lists[mpSegID-1].region.cpu, *mpc=pool->lists[mpCmdID-1].region.cpu;
                    U32 mpcp=0;
                    auto mptok=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(mpc,mpcp,v); mpcp+=4; } };
                    const U32 c0Start=mpcp;
                    mptok({0x10000u,28u, 0,0,0,0,0});
                    mptok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                    mptok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
                    mptok({0x10005u,40u, 0u, 2u, 6*8, 0u, 4096u, 7*8, 0u, 4096u});
                    mptok({0x10001u,40u, mbo/4, mbo/4, 1,0,0,0,0,0});
                    const U32 c0End=mpcp;
                    const U32 c1Start=mpcp; // 116B sub-segment (NO 0x10003!)
                    mptok({0x10000u,28u, 0,0,0,0,0});
                    mptok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
                    mptok({0x10001u,40u, mbo/4, mbo/4, 1,0,0,0,0,0});
                    const U32 c1End=mpcp;
                    assert(c1End-c1Start==116u);
                    const U32 c2Start=mpcp; // 68B empty tail sub-segment
                    mptok({0x10000u,28u, 0,0,0,0,0});
                    mptok({0x10001u,40u, 0, 0, 0,0,0,0,0,0});
                    const U32 c2End=mpcp;
                    assert(c2End-c2Start==68u);
                    const U32 mpRes[8]={b2ID,wConstID,rInstID,rDynID,rSurfID,rRtID,rVbID,wA64ID};
                    const U32 sub0Sz=24u+8u*88u, sub1Sz=24u+8u*88u, sub2Sz=24u+2u*88u;
                    const U32 totSz=16u+sub0Sz+sub1Sz+sub2Sz;
                    writeU32(mps,0,2u); writeU32(mps,8,3u); writeU32(mps,12,0x80000000u|totSz);
                    auto writeSub=[&](U32 off, U32 sseq, U32 cs, U32 ce, U32 nres) {
                        writeU32(mps,off+0,sseq); writeU32(mps,off+8,cs); writeU32(mps,off+12,ce);
                        writeU32(mps,off+16,nres); writeU32(mps,off+20,nres);
                        for (U32 k=0;k<nres;++k) {
                            writeU32(mps,off+24+k*88,mpRes[k]);
                            writeU32(mps,off+24+k*88+24,pool->buffers[mpRes[k]-1].length);
                            writeU32(mps,off+24+k*88+72,(k==5) ? 0x03u : 0x01u);
                        }
                    };
                    writeSub(16u,3u,c0Start,c0End,8u);
                    writeSub(16u+sub0Sz,4u,c1Start,c1End,8u);
                    writeSub(16u+sub0Sz+sub1Sz,5u,c2Start,c2End,2u);
                    Submission mpSub={0,1,mpCmdID,mpSegID,93,94};
                    assert(planRender(mpSub,*pool,*rplan) && rplan->valid && rplan->drawCount==2u);

                    // Wave 28: Packed 6-lane IOAccelSegmentResourceDescriptorGroup (totalRes=8, groupCount=6):
                    // Group 4 packs rSurfID (lane 0, ref=32) + rRtID (lane 1, ref=33, flags=0x03 at +74)!
                    // Group 5 packs rVbID   (lane 0, ref=40) + wA64ID (lane 1, ref=41)!
                    const U32 pkSegID=addList(4096), pkCmdID=addList(4096);
                    auto *pks=pool->lists[pkSegID-1].region.cpu, *pkc=pool->lists[pkCmdID-1].region.cpu;
                    U32 pkcp=0;
                    auto pktok=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(pkc,pkcp,v); pkcp+=4; } };
                    pktok({0x10000u,28u, 0,0,0,0,0});
                    pktok({0x10003u,32u, 0, 2*8, 3*8, (4u<<3)|0u, 0, 0});          // surf = group 4 lane 0
                    pktok({0x10004u,48u, 0, 0, 1u, 0,0,0, (4u<<3)|1u, 0,0,0});      // RT = group 4 lane 1 (ref=33!)
                    pktok({0x10005u,40u, 0u, 2u, (5u<<3)|0u, 0u, 4096u, (5u<<3)|1u, 16u, 4096u}); // VB0=40, VB1=41!
                    pktok({0x10001u,40u, mbo/4, mbo/4, 1,0,0,0,0,0});
                    const U32 pkSubSz=24u+6u*88u;
                    writeU32(pks,0,2u); writeU32(pks,8,1u); writeU32(pks,12,0x80000000u|(16u+pkSubSz));
                    writeU32(pks,16,3u); writeU32(pks,24,0u); writeU32(pks,28,pkcp);
                    writeU32(pks,32,8u); writeU32(pks,36,6u); // totalRes=8 != groupCount=6!
                    auto putLane=[&](U32 grp, U32 lane, U32 id, U32 sz, U32 flg, U32 laneCnt) {
                        const U32 base=40u+grp*88u;
                        writeU32(pks,base+lane*4u,id);
                        writeU32(pks,base+24u+lane*8u,sz);
                        pks[base+72u+lane*2u]=static_cast<unsigned char>(flg&0xFFu);
                        pks[base+72u+lane*2u+1u]=static_cast<unsigned char>((flg>>8)&0xFFu);
                        pks[base+84u]=0xFFu; pks[base+85u]=0xFFu;
                        pks[base+86u]=static_cast<unsigned char>(laneCnt&0xFFu);
                        pks[base+87u]=0u;
                    };
                    putLane(0,0,b2ID,    pool->buffers[b2ID-1].length,    0x01u,1);
                    putLane(1,0,wConstID,pool->buffers[wConstID-1].length,0x01u,1);
                    putLane(2,0,rInstID, pool->buffers[rInstID-1].length, 0x01u,1);
                    putLane(3,0,rDynID,  pool->buffers[rDynID-1].length,  0x01u,1);
                    putLane(4,0,rSurfID, pool->buffers[rSurfID-1].length, 0x01u,2);
                    putLane(4,1,rRtID,   pool->buffers[rRtID-1].length,   0x03u,2);
                    putLane(5,0,rVbID,   pool->buffers[rVbID-1].length,   0x01u,2);
                    putLane(5,1,wA64ID,  pool->buffers[wA64ID-1].length,  0x01u,2);
                    Submission pkSub={0,1,pkCmdID,pkSegID,95,96};
                    assert(planRender(pkSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
                    assert(rplan->targetID==rRtID &&
                           rplan->draws[0].hwVbs[0].id==rVbID &&
                           rplan->draws[0].hwVbs[1].id==wA64ID && rplan->draws[0].hwVbs[1].offset==16u);
                    // Negative control: out-of-range lane 2 when resource_id_count==2 must reject!
                    writeU32(pkc,28+32+32,(4u<<3)|2u);
                    assert(!planRender(pkSub,*pool,*rplan));

                    // Wave 29: Multi-subsegment inherited GPU pipeline state!
                    // sub[0] sets 3DSTATE_VS / 3DSTATE_PS / 3DSTATE_SBE + 0x10003/0x10004 and draws 3 verts;
                    // sub[1] is 68B (0x10000 + 0x10001 only!) and emits ONLY 3DSTATE_VF_TOPOLOGY(TRISTRIP) + 3DPRIMITIVE(4 verts)!
                    const U32 inhBatchID=addBuf(4096,true,false,false,0,0,0,0,0);
                    auto *ib2=pool->buffers[inhBatchID-1].map.buf.data()+Page;
                    std::memcpy(ib2,mb,mbo);
                    U32 ibo1=mbo;
                    auto ibemit=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(ib2,ibo1,v); ibo1+=4; } };
                    ibemit({0x784b0000u, 5u}); // TRISTRIP
                    ibemit({0x7b000008u, 0u, 4u, 0u, 1u, 0u, 0u, 0,0,0}); // 4 verts, NO 3DSTATE_VS/PS!
                    ibemit({0x05000000u});
                    const U32 sub1BatchDw=(ibo1-mbo)/4u;
                    const U32 inhSegID=addList(4096), inhCmdID=addList(4096);
                    auto *inhS=pool->lists[inhSegID-1].region.cpu, *inhC=pool->lists[inhCmdID-1].region.cpu;
                    U32 ihcp=0;
                    auto ihtok=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(inhC,ihcp,v); ihcp+=4; } };
                    const U32 ic0Start=ihcp;
                    ihtok({0x10000u,28u, 0,0,0,0,0});
                    ihtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                    ihtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
                    ihtok({0x10005u,40u, 0u, 2u, 6*8, 0u, 4096u, 7*8, 0u, 4096u});
                    ihtok({0x10001u,40u, mbo/4, mbo/4, 1,0,0,0,0,0});
                    const U32 ic0End=ihcp;
                    const U32 ic1Start=ihcp;
                    ihtok({0x10000u,28u, 0,0,0,0,0});
                    ihtok({0x10001u,40u, sub1BatchDw, sub1BatchDw, 1,0,0,0,0,0});
                    const U32 ic1End=ihcp;
                    const U32 inhRes[8]={inhBatchID,wConstID,rInstID,rDynID,rSurfID,rRtID,rVbID,wA64ID};
                    const U32 inhS0=24u+8u*88u, inhS1=24u+2u*88u;
                    writeU32(inhS,0,2u); writeU32(inhS,8,2u); writeU32(inhS,12,0x80000000u|(16u+inhS0+inhS1));
                    auto writeInhSub=[&](U32 off, U32 sseq, U32 cs, U32 ce, U32 nres) {
                        writeU32(inhS,off+0,sseq); writeU32(inhS,off+8,cs); writeU32(inhS,off+12,ce);
                        writeU32(inhS,off+16,nres); writeU32(inhS,off+20,nres);
                        for (U32 k=0;k<nres;++k) {
                            writeU32(inhS,off+24+k*88,inhRes[k]);
                            writeU32(inhS,off+24+k*88+24,pool->buffers[inhRes[k]-1].length);
                            writeU32(inhS,off+24+k*88+72,(k==5) ? 0x03u : 0x01u);
                        }
                    };
                    writeInhSub(16u,3u,ic0Start,ic0End,8u);
                    writeInhSub(16u+inhS0,4u,ic1Start,ic1End,2u);
                    Submission inhSub={0,1,inhCmdID,inhSegID,97,98};
                    assert(planRender(inhSub,*pool,*rplan) && rplan->valid && rplan->drawCount==2u);
                    assert(rplan->draws[1].topology==5u && rplan->draws[1].vertexCount==4u &&
                           rplan->draws[1].targetID==rRtID && rplan->draws[1].isHwVertexFetch);

                    // Wave 30: Pooled >192B clear VB resolved via 3DSTATE_VERTEX_BUFFERS VA + 16B-stride depth-only clear!
                    const U32 dClrVbID=addBuf(4096,true,false,false,0,0,0,0,0);
                    auto *dcv=pool->buffers[dClrVbID-1].map.buf.data()+Page;
                    const U64 dcvVa=pool->vaOf(dClrVbID);
                    // Put a 16B-stride depth-only clear RECTLIST (cz=0.5f) at offset 256 in dClrVbID (no 0x10005 needed!)
                    auto putF=[&](U32 off, float val) { U32 b=0; std::memcpy(&b,&val,4); writeU32(dcv,off,b); };
                    putF(256+0, 64.0f); putF(256+4, 32.0f); putF(256+8, 0.5f); putF(256+12, 1.0f);
                    putF(256+16, 0.0f); putF(256+20, 32.0f); putF(256+24, 0.5f); putF(256+28, 1.0f);
                    putF(256+32, 0.0f); putF(256+36,  0.0f); putF(256+40, 0.5f); putF(256+44, 1.0f);
                    U32 dcbo=0;
                    auto dcemit=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(ib2,dcbo,v); dcbo+=4; } };
                    const U64 clrVa=dcvVa+256u;
                    dcemit({0x78080003u, (0u<<26)|16u, U32(clrVa&0xffffffffu), U32(clrVa>>32), 48u});
                    dcemit({0x78100007u, 0u,0,0,0,0, 0,0u,0}); // vsEn=0
                    dcemit({0x784b0000u, 0x0fu});             // RECTLIST
                    dcemit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0}); // depth-only clear!
                    dcemit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0}); // vsEn=1
                    dcemit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
                    dcemit({0x784b0000u, 4u});
                    dcemit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                    dcemit({0x05000000u});
                    const U32 dcRes[8]={inhBatchID,dClrVbID,rInstID,rDynID,rSurfID,rRtID,rVbID,wA64ID};
                    const U32 dcSubSz=24u+8u*88u;
                    U32 dccp=0;
                    auto dctok=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(inhC,dccp,v); dccp+=4; } };
                    dctok({0x10000u,28u, 0,0,0,0,0});
                    dctok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                    dctok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
                    dctok({0x10001u,40u, dcbo/4, dcbo/4, 1,0,0,0,0,0});
                    writeU32(inhS,0,2u); writeU32(inhS,8,1u); writeU32(inhS,12,0x80000000u|(16u+dcSubSz));
                    writeU32(inhS,16,3u); writeU32(inhS,24,0u); writeU32(inhS,28,dccp);
                    writeU32(inhS,32,8u); writeU32(inhS,36,8u);
                    for (U32 k=0;k<8u;++k) {
                        writeU32(inhS,40+k*88,dcRes[k]);
                        writeU32(inhS,40+k*88+24,pool->buffers[dcRes[k]-1].length);
                        writeU32(inhS,40+k*88+72,(k==5) ? 0x03u : 0x01u);
                    }
                    assert(planRender(inhSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
                    assert(!rplan->draws[0].doClear && rplan->draws[0].clearDepthBits==0x3f000000u);

                    // Wave 31: 8B-stride Gen11 RECTLIST fast color clear (psFastClearEn=1, clear RGBA in RT SURFACE_STATE DW12..15)
                    // + 8B-stride CCS/HiZ resolve (psFastClearEn=0, no-op on linear Stage 4 RT)!
                    writeU32(rs,0x200u,0x440u); // psBtOff[0] -> RT SURFACE_STATE at 0x440
                    U32 f1=0x3f800000u, f0=0x00000000u, fHalf=0x3f000000u;
                    writeU32(rs,0x440u+48u,f1); writeU32(rs,0x440u+52u,fHalf); writeU32(rs,0x440u+56u,f0); writeU32(rs,0x440u+60u,f1);
                    dcbo=0;
                    dcemit({0x782a0000u, 0x200u});                                  // psBtOff=0x200
                    dcemit({0x78080003u, (0u<<26)|8u, 0u, 0u, 24u});                // 8B stride!
                    dcemit({0x78100007u, 0u,0,0,0,0, 0,0u,0});                      // vsEn=0
                    dcemit({0x7820000au, 0x40u, 0,0,0,0, (1u<<8), (4u<<16), 0,0,0,0}); // FastClearEnable=1!
                    dcemit({0x784b0000u, 0x0fu});
                    dcemit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});           // 8B fast clear!
                    dcemit({0x7820000au, 0x40u, 0,0,0,0, (1u<<6), (4u<<16), 0,0,0,0}); // CCS resolve (FastClearEnable=0)!
                    dcemit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});           // 8B resolve no-op!
                    dcemit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});                  // vsEn=1
                    dcemit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
                    dcemit({0x784b0000u, 4u});
                    dcemit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                    dcemit({0x05000000u});
                    writeU32(inhC,dccp-40u+8u,dcbo/4u); writeU32(inhC,dccp-40u+12u,dcbo/4u);
                    assert(planRender(inhSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
                    assert(rplan->draws[0].doClear && rplan->draws[0].clearBgra==0xffff8000u);

                    // Wave 32: 0-draw clear-only render pass (8B fast clear, zero draws -> clearOnly=true!)
                    // and 0-draw resolve-only render pass (CCS resolve only -> isNoOp=true!)
                    dcbo=0;
                    dcemit({0x782a0000u, 0x200u});
                    dcemit({0x78080003u, (0u<<26)|8u, 0u, 0u, 24u});
                    dcemit({0x78100007u, 0u,0,0,0,0, 0,0u,0});
                    dcemit({0x7820000au, 0x40u, 0,0,0,0, (1u<<8), (4u<<16), 0,0,0,0}); // FastClearEnable=1
                    dcemit({0x784b0000u, 0x0fu});
                    dcemit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                    dcemit({0x05000000u});
                    writeU32(inhC,dccp-40u+8u,dcbo/4u); writeU32(inhC,dccp-40u+12u,dcbo/4u);
                    assert(planRender(inhSub,*pool,*rplan) && rplan->valid && rplan->drawCount==0u &&
                           rplan->clearOnly && !rplan->isNoOp && rplan->targetID==rRtID &&
                           rplan->clearBgra==0xffff8000u);

                    dcbo=0;
                    dcemit({0x78080003u, (0u<<26)|8u, 0u, 0u, 24u});
                    dcemit({0x78100007u, 0u,0,0,0,0, 0,0u,0});
                    dcemit({0x7820000au, 0x40u, 0,0,0,0, (1u<<6), (4u<<16), 0,0,0,0}); // CCS resolve only!
                    dcemit({0x784b0000u, 0x0fu});
                    dcemit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                    dcemit({0x05000000u});
                    writeU32(inhC,dccp-40u+8u,dcbo/4u); writeU32(inhC,dccp-40u+12u,dcbo/4u);
                    assert(planRender(inhSub,*pool,*rplan) && rplan->valid && rplan->drawCount==0u &&
                           !rplan->clearOnly && rplan->isNoOp);

                    // Wave 37: Extended 88B (0x58) 0x10001 end-of-batch token (SecurityAgent/QuartzCore timestamp tail)!
                    U32 extEnd=dccp+48u;
                    writeU32(inhC,dccp-40u+4u,88u); // extend 0x10001 size 40 -> 88 bytes!
                    std::memset(inhC+dccp,0,48u);
                    writeU32(inhS,28,extEnd);
                    assert(planRender(inhSub,*pool,*rplan) && rplan->valid && rplan->isNoOp);
                    writeU32(inhC,dccp-40u+4u,40u);
                    writeU32(inhS,28,dccp);

                    // Wave 111: (1) 32B-stride stencil-only clear with BTI0=SURFTYPE_NULL (st=7) & PS_BLEND=0 must
                    // NOT clear color RT0; (2) mid-pass 8B-stride CCS resolve (psFastClearEn=0) AFTER an earlier 32B
                    // clear VB must NOT match the stale 32B clear VB and wipe RT0 before the 2nd draw!
                    writeU32(rs, 0x240u, 0x480u);      // psBtOff=0x240 -> SURFTYPE_NULL at 0x480
                    writeU32(rs, 0x480u, 7u << 29);    // SURFTYPE_NULL!
                    U32 vbOff32 = 0x300u;
                    const float c32[24] = {
                        64.f, 32.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f,
                        0.f,  32.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f,
                        0.f,  0.f,  0.f, 1.f, 0.f, 0.f, 0.f, 0.f,
                    };
                    std::memcpy(dcv + vbOff32, c32, sizeof(c32));
                    // Reuse inhC/inhS with a 0x10005 96B clearVb entry pointing at dcv+vbOff32!
                    U32 c111Off = 0u;
                    auto c111tok = [&](std::initializer_list<U32> ws) {
                        for (U32 w : ws) { writeU32(inhC, c111Off, w); c111Off += 4u; }
                    };
                    c111tok({0x10000u, 28u, 0u, 0u, 0u, 0u, 0u});
                    c111tok({0x10003u, 32u, 0u, 2*8u, 3*8u, 4*8u, 0u, 0u});
                    c111tok({0x10005u, 28u, 0u, 1u, 1*8u, vbOff32, vbOff32 + 96u});
                    c111tok({0x10004u, 48u, 0u, 0u, 1u, 0u,0u,0u, 5*8u, 0x440u, 0u, 0u});
                    U32 c111EndTok = c111Off;
                    c111tok({0x10001u, 40u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u});
                    writeU32(inhS, 28, c111Off);
                    dcbo = 0u;
                    // Stencil-only 32B clear (BTI0=SURFTYPE_NULL, PS_BLEND=0) -> must NOT clear RT0!
                    dcemit({0x782au << 16, 0x240u});
                    dcemit({0x784du << 16, 0u});
                    dcemit({0x784eu << 16 | 2u, 0x4900000cu, 0u, 0u});
                    dcemit({0x78080003u, (0u<<26)|32u, 0u, 0u, 96u});
                    dcemit({0x78100007u, 0u,0,0,0,0, 0,0u,0});
                    dcemit({0x784b0000u, 0x0fu});
                    dcemit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                    // Draw 0 on RT0 (BTI0=0x440) -> doClear MUST be false!
                    dcemit({0x782au << 16, 0x200u});
                    dcemit({0x784du << 16, 1u << 30});
                    dcemit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
                    dcemit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
                    dcemit({0x784b0000u, 4u});
                    dcemit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                    // Mid-pass 8B-stride CCS resolve (psFastClearEn=0) with earlier 32B clearVb in clearVbs!
                    dcemit({0x78080003u, (0u<<26)|8u, 0u, 0u, 24u});
                    dcemit({0x78100007u, 0u,0,0,0,0, 0,0u,0});
                    dcemit({0x7820000au, 0x40u, 0,0,0,0, (1u<<6),(4u<<16), 0,0,0,0});
                    dcemit({0x784b0000u, 0x0fu});
                    dcemit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                    // Draw 1 on RT0 -> doClear MUST STILL be false (NOT wiped by stale 32B clearVb)!
                    dcemit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
                    dcemit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
                    dcemit({0x784b0000u, 4u});
                    dcemit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                    dcemit({0x05000000u});
                    writeU32(inhC, c111EndTok + 8u, dcbo / 4u);
                    writeU32(inhC, c111EndTok + 12u, dcbo / 4u);
                    assert(planRender(inhSub, *pool, *rplan) && rplan->valid && rplan->drawCount == 2u);
                    assert(!rplan->draws[0].doClear && !rplan->draws[1].doClear);
                    assert(!rplan->draws[1].passStart);
                }
                // Reject reason telemetry check: unknown token sets rejectReason==3 and rejectDetail==(sz<<16)|tok!
                pcp=0;
                ptok({0x10000u,28u, 0,0,0,0,0});
                ptok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                ptok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
                ptok({0x10099u,16u, 0u, 0u});
                ptok({0x10001u,40u, mbo/4, mbo/4, 1,0,0,0,0,0});
                writeU32(ps2,28,pcp);
                assert(!planRender(pSub,*pool,*rplan) && rplan->rejectReason==3u &&
                       rplan->rejectDetail==((16u<<16)|0x0099u));

                // Wave 49: (a) Multi-subsegment planBlitsEx (nSub=3: fill + empty sync + linear copy),
                // (b) Empty 0-dispatch compute encoder (mediaanalysisd R#3, totalRes=2, 56B 0x40000+0x40001),
                // (c) Multi-subsegment compute (mediaanalysisd R#4, nSub=3: 2x 0x40000 with explicit batchBaseBytes
                //     + flag bit 0 + extended 44B 0x40001 + trailing 0x10000 empty sync & order-refusal negative control),
                // (d) Render 0x10000+16 batchBaseBytes skipping a dead gap + MI_SEMAPHORE_WAIT (0x1C w/ token bits) +
                //     MI_MATH (0x1A) + dirty high-16 count in 0x10009 + non-zero rejectReason (27/28/31)!
                {
                    // (a) Multi-subsegment Blit (nSub=3): sub[0]=0x30002 fill, sub[1]=68B sync, sub[2]=0x30003 copy
                    const U32 mbA=addBuf(4096,false,true,false,0,0,0,0,0);
                    const U32 mbB=addBuf(4096,false,true,false,0,0,0,0,0);
                    const U32 mbSegID=addList(4096), mbCmdID=addList(4096);
                    auto *mbs=pool->lists[mbSegID-1].buf.data(), *mbc=pool->lists[mbCmdID-1].buf.data();
                    U32 mbcp=0;
                    auto mbtok=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(mbc,mbcp,v); mbcp+=4; } };
                    const U32 c0S=mbcp;
                    mbtok({0x10000u,28u, 0,0,0,0,0});
                    mbtok({0x30002u,48u, 0, 2*8, 0x11223344u, 16384u, 0u, 4u, 0,0, 16u, 1u});
                    mbtok({0x10001u,40u, 0, 56u, 1u, 0,0,0,0,0});
                    const U32 c0E=mbcp, c1S=mbcp;
                    mbtok({0x10000u,28u, 0,0,0,0,0});
                    mbtok({0x10001u,40u, 0, 56u, 1u, 0,0,0,0,0});
                    const U32 c1E=mbcp, c2S=mbcp;
                    mbtok({0x10000u,28u, 0,0,0,0,0});
                    mbtok({0x30003u,112u, 0, 0,0,0,0,0, 2*8, 3*8, 0, 64, 2, 64, 0, 64, 2, 64,
                           GenFmtR8Uint, (1u<<16), 0, 0,0,0,0,0, 64, 1});
                    mbtok({0x10001u,40u, 0, 56u, 1u, 0,0,0,0,0});
                    const U32 c2E=mbcp;
                    const U32 s0B=24+3*88, s1B=24+2*88, s2B=24+4*88;
                    const U32 totB=16+s0B+s1B+s2B;
                    writeU32(mbs,0,2u); writeU32(mbs,8,3u); writeU32(mbs,12,0x80000000u|totB);
                    // sub[0]: batch, uni, mbA
                    writeU32(mbs,16,3u); writeU32(mbs,24,c0S); writeU32(mbs,28,c0E); writeU32(mbs,32,3u); writeU32(mbs,36,3u);
                    writeU32(mbs,40+0*88,ciBatchID); writeU32(mbs,40+1*88,ciUniID);
                    writeU32(mbs,40+2*88,mbA); writeU32(mbs,40+2*88+24,4096u); writeU32(mbs,40+2*88+72,0x15u);
                    // sub[1]: batch, uni (empty sync)
                    U32 o1=16+s0B;
                    writeU32(mbs,o1,4u); writeU32(mbs,o1+8,c1S); writeU32(mbs,o1+12,c1E); writeU32(mbs,o1+16,2u); writeU32(mbs,o1+20,2u);
                    writeU32(mbs,o1+24+0*88,ciBatchID); writeU32(mbs,o1+24+1*88,ciUniID);
                    // sub[2]: batch, uni, mbA, mbB
                    U32 o2=o1+s1B;
                    writeU32(mbs,o2,5u); writeU32(mbs,o2+8,c2S); writeU32(mbs,o2+12,c2E); writeU32(mbs,o2+16,4u); writeU32(mbs,o2+20,4u);
                    writeU32(mbs,o2+24+0*88,ciBatchID); writeU32(mbs,o2+24+1*88,ciUniID);
                    writeU32(mbs,o2+24+2*88,mbA); writeU32(mbs,o2+24+2*88+24,4096u); writeU32(mbs,o2+24+2*88+72,0x14u);
                    writeU32(mbs,o2+24+3*88,mbB); writeU32(mbs,o2+24+3*88+24,4096u); writeU32(mbs,o2+24+3*88+72,0x15u);
                    BlitPlan mbPlan={};
                    assert(planBlitsEx(mbs,totB,mbc,mbcp,
                                       [&](U32 id){ return pool->metaOf(id); },
                                       [&](U32 id, U32 &len){ return pool->driverBytesOf(id,len); },
                                       mbPlan));
                    assert(!mbPlan.isNoOp && mbPlan.count==2u &&
                           mbPlan.ops[0].dst.id==mbA && mbPlan.ops[0].fill==0x11223344u &&
                           mbPlan.ops[1].src.id==mbA && mbPlan.ops[1].dst.id==mbB && mbPlan.ops[1].length==64u);
                    // Negative control: corrupt sub[2] token -> planBlitsEx refuses & resets count to 0!
                    writeU32(mbc,c2S,0x99999u);
                    assert(!planBlitsEx(mbs,totB,mbc,mbcp,
                                        [&](U32 id){ return pool->metaOf(id); },
                                        [&](U32 id, U32 &len){ return pool->driverBytesOf(id,len); },
                                        mbPlan) && mbPlan.count==0u);

                    // (b) Empty 0-dispatch compute encoder (mediaanalysisd R#3: totalRes=2, groupCount=2, 56B)
                    auto *w49c=new ComputePlan();
                    const U32 ecSegID=addList(4096), ecCmdID=addList(4096);
                    auto *ecs=pool->lists[ecSegID-1].buf.data(), *ecc=pool->lists[ecCmdID-1].buf.data();
                    const U32 ecSubB=24+2*88;
                    writeU32(ecs,0,2u); writeU32(ecs,8,1u); writeU32(ecs,12,0x80000000u|(16u+ecSubB));
                    writeU32(ecs,16,3u); writeU32(ecs,24,0u); writeU32(ecs,28,56u); writeU32(ecs,32,2u); writeU32(ecs,36,2u);
                    writeU32(ecs,40+0*88,ciBatchID); writeU32(ecs,40+1*88,ciUniID);
                    writeU32(ecc,0,0x40000u); writeU32(ecc,4,28u); writeU32(ecc,24,1u); // flag bit 0 allowed
                    writeU32(ecc,28,0x40001u); writeU32(ecc,32,28u); writeU32(ecc,40,0u);
                    Submission ecSub={0,1,ecCmdID,ecSegID,81,82};
                    assert(planCompute(ecSub,*pool,*w49c,0u) && w49c->valid && w49c->isNoOp && w49c->totalWalkers==0u);
                    assert(!planCompute(ecSub,*pool,*w49c,1u)); // walkerIndex 1 out of range on empty compute
                    // Extended 44-byte 0x40001 end token also accepted cleanly!
                    writeU32(ecc,32,44u); writeU32(ecs,28,72u);
                    assert(planCompute(ecSub,*pool,*w49c,0u) && w49c->valid && w49c->isNoOp);

                    // (c) Multi-subsegment compute (mediaanalysisd R#4: nSub=3: 2x 0x40000 + trailing 0x10000 sync)
                    // sub[0] runs at batchBaseBytes=0 (gx=4, gy=16), sub[1] runs at explicit batchBaseBytes=256 (gx=12, gy=6)
                    // with extended 44B 0x40001 and flag bit 0!
                    const U32 mcBatchID=addBuf(4096,true,false,false,0,0,0,0,0);
                    auto *mcB=pool->buffers[mcBatchID-1].map.buf.data()+Page;
                    std::memcpy(mcB,ciBatch,160u); // sub[0] walker at offset 0
                    std::memcpy(mcB+256u,ciBatch,160u); // sub[1] walker at explicit batchBaseBytes=256!
                    writeU32(mcB,256u+24u+28u,12u); // sub[1] gx=12
                    writeU32(mcB,256u+24u+40u,6u);  // sub[1] gy=6
                    const U32 mcSegID=addList(4096), mcCmdID=addList(4096);
                    auto *mcs=pool->lists[mcSegID-1].buf.data(), *mcc=pool->lists[mcCmdID-1].buf.data();
                    U32 mccp=0;
                    auto mctok=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(mcc,mccp,v); mccp+=4; } };
                    const U32 mc0S=mccp;
                    mctok({0x40000u,28u, 0,0,0,0,0});
                    mctok({0x40002u,36u, 0, 2*8, 3*8, 4*8, 0,0,0});
                    mctok({0x40004u,56u, 0,0, 1u, 0,0,0, 7*8, 0,0, (4u<<16)|6u, 0,0});
                    mctok({0x40001u,28u, 0, 40u, 1u, 0,0});
                    const U32 mc0E=mccp, mc1S=mccp;
                    mctok({0x40000u,28u, 0, 0, 256u, 0, 1u}); // explicit batchBaseBytes=256 + flag bit 0!
                    mctok({0x40002u,36u, 0, 2*8, 3*8, 4*8, 0,0,0});
                    mctok({0x40004u,56u, 0,0, 1u, 0,0,0, 7*8, 0,0, (4u<<16)|6u, 0,0});
                    mctok({0x40001u,44u, 0, 40u, 1u, 0,0, 0,0,0,0}); // extended 44B 0x40001!
                    const U32 mc1E=mccp, mc2S=mccp;
                    mctok({0x10000u,28u, 0,0,0,0,0});
                    mctok({0x10001u,40u, 0, 56u, 1u, 0,0,0,0,0});
                    const U32 mc2E=mccp;
                    const U32 mcS0=24+8*88, mcS1=24+8*88, mcS2=24+2*88;
                    const U32 mcTot=16+mcS0+mcS1+mcS2;
                    writeU32(mcs,0,2u); writeU32(mcs,8,3u); writeU32(mcs,12,0x80000000u|mcTot);
                    const U32 mcSlots[8]={mcBatchID,ciUniID,ciDynID,ciSurfID,ciInstID,mcBatchID,ciUniID,ciTexID};
                    const U32 mcAcc[8]  ={0x26,0x6,0x6,0x6,0x6,0x6,0x6,0x7};
                    auto writeMcSub=[&](U32 off, U32 sseq, U32 cs, U32 ce) {
                        writeU32(mcs,off,sseq); writeU32(mcs,off+8,cs); writeU32(mcs,off+12,ce);
                        writeU32(mcs,off+16,8u); writeU32(mcs,off+20,8u);
                        for (U32 k=0;k<8u;++k) { writeU32(mcs,off+24+k*88,mcSlots[k]); writeU32(mcs,off+24+k*88+72,mcAcc[k]); }
                    };
                    writeMcSub(16u,3u,mc0S,mc0E);
                    writeMcSub(16u+mcS0,4u,mc1S,mc1E);
                    writeU32(mcs,16u+mcS0+mcS1,5u); writeU32(mcs,16u+mcS0+mcS1+8,mc2S); writeU32(mcs,16u+mcS0+mcS1+12,mc2E);
                    writeU32(mcs,16u+mcS0+mcS1+16,2u); writeU32(mcs,16u+mcS0+mcS1+20,2u);
                    writeU32(mcs,16u+mcS0+mcS1+24,mcBatchID); writeU32(mcs,16u+mcS0+mcS1+24+88,ciUniID);
                    Submission mcSub={0,1,mcCmdID,mcSegID,83,84};
                    assert(planCompute(mcSub,*pool,*w49c,0u) && w49c->valid && !w49c->isNoOp &&
                           w49c->totalWalkers==2u && w49c->groupCountX==4u && w49c->groupCountY==16u);
                    assert(planCompute(mcSub,*pool,*w49c,1u) && w49c->valid && !w49c->isNoOp &&
                           w49c->totalWalkers==2u && w49c->groupCountX==12u && w49c->groupCountY==6u);
                    assert(!planCompute(mcSub,*pool,*w49c,2u));
                    // Long queues: each sub references one of two independently
                    // addressed batches. Select out of order and check that no
                    // state from the previous selection survives.
                    {
                        constexpr U32 count=582u;
                        const U32 bytes=16u+count*mcS0;
                        const U32 id=addList(bytes);
                        auto *many=pool->lists[id-1u].region.cpu;
                        writeU32(many,0u,2u); writeU32(many,8u,count); writeU32(many,12u,0x80000000u|bytes);
                        for (U32 k=0;k<count;++k) {
                            auto *dst=many+16u+k*mcS0;
                            std::memcpy(dst,mcs+16u+mcS0,mcS0);
                            writeU32(dst,0u,k+3u);
                        }
                        std::memcpy(many+16u,mcs+16u,mcS0);
                        Submission longSub=mcSub; longSub.segments=id;
                        assert(planCompute(longSub,*pool,*w49c) && w49c->totalWalkers==count && w49c->groupCountX==4u);
                        for (U32 k=count-1u;k>0;--k)
                            assert(selectComputeWalker(longSub,*pool,*w49c,k) && w49c->groupCountX==12u && w49c->groupCountY==6u);
                        assert(selectComputeWalker(longSub,*pool,*w49c,0) && w49c->groupCountX==4u);
                        assert(!selectComputeWalker(longSub,*pool,*w49c,count));
                        writeU32(many,12u,0x80000000u|(bytes-4u));
                        assert(!planCompute(longSub,*pool,*w49c));
                        assert(!validSubsegmentCount(MaxSubsegments+1u,MaxCommandBytes));
                        assert(!validSubsegmentCount(count,16u+count*112u-1u));
                    }
                    // Negative control: non-empty 0x10000 blit BEFORE a 0x40000 compute sub-segment must refuse (no reordering)!
                    const U32 ordSegID=addList(4096), ordCmdID=addList(4096);
                    auto *os=pool->lists[ordSegID-1].buf.data(), *oc=pool->lists[ordCmdID-1].buf.data();
                    U32 ocp=0;
                    auto octok=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(oc,ocp,v); ocp+=4; } };
                    const U32 o0S=ocp;
                    octok({0x40000u,28u, 0,0,0,0,0}); octok({0x40001u,28u, 0,0,0,0,0});
                    const U32 o0E=ocp, o1S=ocp;
                    octok({0x10000u,28u, 0,0,0,0,0});
                    octok({0x30002u,48u, 0, 2*8, 0x55667788u, 16384u, 0u, 4u, 0,0, 16u, 1u});
                    octok({0x10001u,40u, 0, 56u, 1u, 0,0,0,0,0});
                    const U32 o1E=ocp, o2S=ocp;
                    octok({0x40000u,28u, 0,0,0,0,0}); octok({0x40001u,28u, 0,0,0,0,0});
                    const U32 o2E=ocp;
                    const U32 os0B=24+2*88, os1B=24+3*88, os2B=24+2*88;
                    writeU32(os,0,2u); writeU32(os,8,3u); writeU32(os,12,0x80000000u|(16u+os0B+os1B+os2B));
                    writeU32(os,16,3u); writeU32(os,24,o0S); writeU32(os,28,o0E); writeU32(os,32,2u); writeU32(os,36,2u);
                    writeU32(os,40,mcBatchID); writeU32(os,40+88,ciUniID);
                    U32 oo1=16+os0B;
                    writeU32(os,oo1,4u); writeU32(os,oo1+8,o1S); writeU32(os,oo1+12,o1E); writeU32(os,oo1+16,3u); writeU32(os,oo1+20,3u);
                    writeU32(os,oo1+24,mcBatchID); writeU32(os,oo1+24+88,ciUniID);
                    writeU32(os,oo1+24+176,mbA); writeU32(os,oo1+24+176+24,4096u); writeU32(os,oo1+24+176+72,0x15u);
                    U32 oo2=oo1+os1B;
                    writeU32(os,oo2,5u); writeU32(os,oo2+8,o2S); writeU32(os,oo2+12,o2E); writeU32(os,oo2+16,2u); writeU32(os,oo2+20,2u);
                    writeU32(os,oo2+24,mcBatchID); writeU32(os,oo2+24+88,ciUniID);
                    Submission ordSub={0,1,ordCmdID,ordSegID,85,86};
                    assert(!planCompute(ordSub,*pool,*w49c,0u) && w49c->rejectReason==1u && w49c->rejectDetail==0x31002u);
                    delete w49c;

                    // (d) Render: explicit 0x10000+16 batchBaseBytes skipping a dead gap + MI_SEMAPHORE_WAIT (0x1C w/ token bits) +
                    //     MI_MATH (0x1A) + dirty high-16 count in 0x10009 + non-zero rejectReason (27/28/31)!
                    const U32 gapBatchID=addBuf(4096,true,false,false,0,0,0,0,0);
                    auto *gb=pool->buffers[gapBatchID-1].map.buf.data()+Page;
                    // Fill dead gap [0..511] with 0xDEADBEEF so ignoring batchBaseBytes=512 would crash/fail!
                    for (U32 off=0;off<512u;off+=4u) writeU32(gb,off,0xDEADBEEFu);
                    U32 gbo=512u;
                    auto gemit=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(gb,gbo,v); gbo+=4; } };
                    // MI_SEMAPHORE_WAIT (miOp=0x1C, token=0x0A in bits 9:5 -> 0x140, len=2 -> 4 dwords total!)
                    gemit({(0x1Cu<<23)|(0x0Au<<5)|2u, 0xDEADBEEFu, 0x10000000u, 0u});
                    // MI_MATH (miOp=0x1A, len=1 -> 3 dwords total!)
                    gemit({(0x1Au<<23)|1u, 0xDEADBEEFu, 0xDEADBEEFu});
                    gemit({0x78260000u, 0x200u});
                    gemit({0x782a0000u, 0x300u});
                    gemit({0x781f0004u, (1u<<22), 0u, 0u, 0u, 0u});
                    gemit({0x78100007u, 0x00u, 0u, 0u, 0u, 0u, 0u, 1u, 0u});
                    gemit({0x7820000au, 0x40u, 0u, 0u, 0u, 0u, 1u, (4u<<16), 0u, 0u, 0u, 0u});
                    gemit({0x784b0000u, 4u});
                    gemit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0u, 0u, 0u});
                    gemit({0x05000000u});
                    const U32 gbLenDw=(gbo-512u)/4u;
                    const U32 gSegID=addList(4096), gCmdID=addList(4096);
                    auto *gs=pool->lists[gSegID-1].buf.data(), *gc=pool->lists[gCmdID-1].buf.data();
                    const U32 gRes[7]={gapBatchID,wConstID,rInstID,rDynID,rSurfID,rRtID,rTexID};
                    const U32 gSubB=24+7*88;
                    writeU32(gs,0,2u); writeU32(gs,8,1u); writeU32(gs,12,0x80000000u|(16u+gSubB));
                    writeU32(gs,16,3u); writeU32(gs,24,0u); writeU32(gs,32,7u); writeU32(gs,36,7u);
                    for (U32 k=0;k<7u;++k) {
                        writeU32(gs,40+k*88,gRes[k]);
                        writeU32(gs,40+k*88+24,pool->buffers[gRes[k]-1].length);
                        writeU32(gs,40+k*88+72,(k==5) ? 0x03u : 0x01u);
                    }
                    U32 gcp=0;
                    auto gtok=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(gc,gcp,v); gcp+=4; } };
                    gtok({0x10000u,28u, 0,0,512u,0,1u}); // explicit batchBaseBytes=512 + flag bit 0!
                    gtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                    gtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
                    // 0x10009 with dirty upper 16 bits in count (0x4c000001)
                    gtok({0x10009u,48u, 0, 0, 0x4c000001u, 0,0,0, 6*8, 0x30040u, 0,0});
                    gtok({0x10001u,40u, gbLenDw, gbLenDw, 1,0,0,0,0,0});
                    writeU32(gs,28,gcp);
                    Submission gSub={0,1,gCmdID,gSegID,87,88};
                    assert(planRender(gSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u &&
                           rplan->draws[0].psTexID==rTexID && rplan->draws[0].psTexBti==2u);
                    // Negative controls: rejectReason must be non-zero (never rr=0/0)!
                    writeU32(gc,16,4080u); // batchBaseBytes + batchLenDw*4 > 4096 -> rejectReason=27!
                    assert(!planRender(gSub,*pool,*rplan) && rplan->rejectReason==27u);
                    writeU32(gc,16,0u); // lands on 0xDEADBEEF (type=6) -> rejectReason=28!
                    assert(!planRender(gSub,*pool,*rplan) && rplan->rejectReason==28u);

                    // Wave 50: Explicit synthetic 3DSTATE_VERTEX_ELEMENTS (STORE_0/STORE_1_FP) + 3DSTATE_VF_SGVS +
                    // 3DSTATE_VF_SGVS_2 (BaseVertex + BaseInstance) on instanced HW vertex fetch!
                    U32 sgbo=512u;
                    auto sgemit=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(gb,sgbo,v); sgbo+=4; } };
                    sgemit({0x78080003u, (0u<<26)|12u, 0,0,4096u}); // VB0 stride=12 (at dw 0)
                    // Element 0 = VB0 float3 (STORE_SRC x3 + STORE_1_FP), Element 1 = synthetic (STORE_0, STORE_0, STORE_1_INT, NOSTORE)
                    sgemit({0x78090003u, (0u<<26)|(1u<<25)|(0x040u<<16)|0u, 0x11130000u,
                                         (0u<<26)|(1u<<25)|(0x000u<<16)|0u, 0x22400000u});
                    sgemit({0x784a0000u, (1u<<31)|(1u<<29)|(1u<<16)|(1u<<15)|(0u<<13)|1u}); // SGVS: elem 1 X=VID, Y=IID
                    sgemit({0x78560000u, (1u<<31)|(2u<<29)|(1u<<16)|(1u<<15)|(3u<<13)|1u}); // SGVS_2: elem 1 Z=BaseV, W=BaseInst
                    sgemit({0x781f0004u, (1u<<22), 0,0,0,0});
                    sgemit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
                    sgemit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
                    sgemit({0x784b0000u, 4u});
                    sgemit({0x7b000008u, 0u, 3u, 0u, 5u, 7u, 11u, 0,0,0}); // 3v x 5 inst, startInst=7, baseV=11
                    sgemit({0x05000000u});
                    const U32 sgbLen=(sgbo-512u)/4u;
                    gcp=0;
                    gtok({0x10000u,28u, 0,0,512u,0,0});
                    gtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                    gtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
                    gtok({0x10005u,28u, 0, 1u, 6*8, 0u, 4096u});
                    gtok({0x10001u,40u, sgbLen, sgbLen, 1,0,0,0,0,0});
                    writeU32(gs,28,gcp);
                    assert(planRender(gSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
                    const auto &sgdr=rplan->draws[0];
                    assert(sgdr.isHwVertexFetch && sgdr.hwVbCount==1u && sgdr.hwElemCount==2u &&
                           !sgdr.hwElems[0].isSynthetic && sgdr.hwElems[1].isSynthetic &&
                           sgdr.hwElems[1].synthGrfs==4u && sgdr.hwElemMask==0x43u &&
                           sgdr.sgvsVertEn && sgdr.sgvsInstEn && sgdr.sgvsBaseVertEn && sgdr.sgvsBaseInstEn &&
                           sgdr.sgvsBaseVertElem==1u && sgdr.sgvsBaseVertComp==2u &&
                           sgdr.sgvsBaseInstElem==1u && sgdr.sgvsBaseInstComp==3u &&
                           sgdr.startInstance==7u && sgdr.baseVertex==11);

                    // Wave 54: Binary-verified render hint tokens (0x10011, 0x10012, 0x10014, 0x10017, 0x1001f, 0x10020)
                    // + minimal 5-resource render pass + compute hint tokens (0x40003, 0x40008) & negative controls!
                    gcp=0;
                    gtok({0x10000u,28u, 0,0,512u,0,0});
                    gtok({0x10011u,20u, 0, 0, 0});
                    gtok({0x10012u,20u, 0, 0, 0});
                    gtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                    gtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
                    gtok({0x10014u,16u, 0, 5*8});
                    gtok({0x10017u,16u, 0, 0});
                    gtok({0x1001fu,24u, 0, 5*8, 0, 0});
                    // 0x10020 ConditionalResolveHiZMulti: count=2 -> 48 + 2*4 = 56 bytes!
                    gtok({0x10020u,56u, 2u, 0,0,0,0,0,0,0,0,0, 0x1111u, 0x2222u});
                    gtok({0x10005u,28u, 0, 1u, 6*8, 0u, 4096u});
                    gtok({0x10001u,40u, sgbLen, sgbLen, 1,0,0,0,0,0});
                    writeU32(gs,28,gcp);
                    assert(planRender(gSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u);
                    // Negative control: 0x10020 with mismatched count (3 != (56-48)/4) must refuse with 0x1020!
                    const U32 hizOff=28u+20u+20u+32u+48u+16u+16u+24u;
                    writeU32(gc,hizOff+8u,3u);
                    assert(!planRender(gSub,*pool,*rplan) && rplan->rejectReason==3u && rplan->rejectDetail==0x1020u);

                    // Compute 0x40003 + 0x40008 hint tokens (and negative control invalid ref in 0x40003)!
                    auto *w54c=new ComputePlan();
                    const U32 hSegID=addList(4096), hCmdID=addList(4096);
                    auto *hs=pool->lists[hSegID-1].buf.data(), *hc=pool->lists[hCmdID-1].buf.data();
                    U32 hcp=0;
                    auto htok=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(hc,hcp,v); hcp+=4; } };
                    htok({0x40000u,28u, 0,0,0,0,0});
                    htok({0x40003u,16u, 0, 1*8});
                    htok({0x40008u,16u, 0, 0});
                    htok({0x40001u,28u, 0,0,0,0,0});
                    const U32 hSubB=24+2*88;
                    writeU32(hs,0,2u); writeU32(hs,8,1u); writeU32(hs,12,0x80000000u|(16u+hSubB));
                    writeU32(hs,16,3u); writeU32(hs,24,0u); writeU32(hs,28,hcp); writeU32(hs,32,2u); writeU32(hs,36,2u);
                    writeU32(hs,40,ciBatchID); writeU32(hs,40+88,ciUniID);
                    Submission hSub={0,1,hCmdID,hSegID,91,92};
                    assert(planCompute(hSub,*pool,*w54c,0u) && w54c->valid && w54c->isNoOp);
                    writeU32(hc,28u+12u,99u*8u); // invalid resource ref in 0x40003 -> must refuse!
                    assert(!planCompute(hSub,*pool,*w54c,0u) && w54c->rejectReason==2u && w54c->rejectDetail==0x40003u);
                    delete w54c;

                    // Wave 58: (a) 3DSTATE_PS_BLEND with indepAlpha=0 & zero alpha factors inherits color factors
                    // (prevents invalid factor 0 rejection on Tiger Lake hardware), and
                    // (b) BLEND_STATE DW1 bit 31 fallback when 3DSTATE_PS_BLEND left blendEn=0!
                    U32 b58=512u;
                    auto b58emit=[&](std::initializer_list<U32> ws2) { for (U32 v : ws2) { writeU32(gb,b58,v); b58+=4; } };
                    // Case (a): PS_BLEND has blendEn=1, srcCol=2 (SRC_COLOR), dstCol=18 (INV_SRC_COLOR), indepAlpha=0, rawSrcAlp=0, rawDstAlp=0!
                    b58emit({0x784d0000u, (1u<<29)|(2u<<14)|(18u<<9)});
                    b58emit({0x781f0004u, (1u<<22), 0,0,0,0});
                    b58emit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
                    b58emit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
                    b58emit({0x784b0000u, 4u});
                    b58emit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                    b58emit({0x05000000u});
                    const U32 b58Len=(b58-512u)/4u;
                    gcp=0;
                    gtok({0x10000u,28u, 0,0,512u,0,0});
                    gtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                    gtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
                    gtok({0x10001u,40u, b58Len, b58Len, 1,0,0,0,0,0});
                    writeU32(gs,28,gcp);
                    assert(planRender(gSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u &&
                           rplan->draws[0].blendEnable &&
                           rplan->draws[0].srcColorFactor==2u && rplan->draws[0].dstColorFactor==18u &&
                           rplan->draws[0].srcAlphaFactor==2u && rplan->draws[0].dstAlphaFactor==18u);
                    // Case (b): PS_BLEND has blendEn=0, BLEND_STATE @rDyn+0x200 has DW1 bit 31=1 (src=3, dst=19, indepAlpha=0)
                    writeU32(rDyn,0x200u+0u,0u);
                    writeU32(rDyn,0x200u+4u,(1u<<31)|(3u<<26)|(19u<<21)|(1u<<18));
                    writeU32(rDyn,0x200u+8u,0u);
                    b58=512u;
                    b58emit({0x78240000u, 0x201u}); // BLEND_STATE_POINTERS -> 0x200
                    b58emit({0x784d0000u, 1u<<30}); // PS_BLEND blendEn=0
                    b58emit({0x781f0004u, (1u<<22), 0,0,0,0});
                    b58emit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
                    b58emit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
                    b58emit({0x784b0000u, 4u});
                    b58emit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                    b58emit({0x05000000u});
                    const U32 b58Len2=(b58-512u)/4u;
                    gcp=0;
                    gtok({0x10000u,28u, 0,0,512u,0,0});
                    gtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                    gtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
                    gtok({0x10001u,40u, b58Len2, b58Len2, 1,0,0,0,0,0});
                    writeU32(gs,28,gcp);
                    assert(planRender(gSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u &&
                           rplan->draws[0].blendEnable &&
                           rplan->draws[0].srcColorFactor==3u && rplan->draws[0].dstColorFactor==19u &&
                           rplan->draws[0].srcAlphaFactor==3u && rplan->draws[0].dstAlphaFactor==19u &&
                           rplan->draws[0].colorBlendOp==1u);

                    // Wave 62: (a) MTLHeap-backed TileY texture in 3D render (0x10009, DriverStorage !transferable,
                    // SSH DW8 offset + resOff), (b) state heap refusal negative control, and (c) MTLTextureView format override!
                    const U32 rHeapID=addBuf(65536,true,false,false,0,0,0,0,0); // DriverStorage MTLHeap!
                    // SSH @rSurf+0x500: SURFTYPE_2D | BGRA8sRGB | TileY | 32x32 | pitch=128 | DW8=0x1000
                    writeU32(rSurf,0x500u+0u,(1u<<29)|(GenFmtBGRA8sRGB<<18)|(1u<<16)|(1u<<14)|(3u<<12));
                    writeU32(rSurf,0x500u+8u,(31u<<16)|31u);
                    writeU32(rSurf,0x500u+12u,127u);
                    writeU32(rSurf,0x500u+32u,0x1000u);
                    writeU32(rSurf,0x300u+2u*4u,0x500u); // BTI 2 -> rSurf+0x500
                    // Put rHeapID into slot 6 of gs (replacing rTexID), bind via 0x10009 with resOff=0x2000 -> toff=0x3000!
                    writeU32(gs,40+6*88,rHeapID);
                    writeU32(gs,40+6*88+24,65536u);
                    b58=512u;
                    b58emit({0x782a0000u, 0x300u});
                    b58emit({0x781f0004u, (1u<<22), 0,0,0,0});
                    b58emit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
                    b58emit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
                    b58emit({0x784b0000u, 4u});
                    b58emit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                    b58emit({0x05000000u});
                    const U32 b62Len=(b58-512u)/4u;
                    gcp=0;
                    gtok({0x10000u,28u, 0,0,512u,0,0});
                    gtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                    gtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0,0,0});
                    gtok({0x10009u,48u, 0, 0, 1u, 0,0,0, 6*8, 0x500u, 0x1000u, 0});
                    gtok({0x10001u,40u, b62Len, b62Len, 1,0,0,0,0,0});
                    writeU32(gs,28,gcp);
                    assert(planRender(gSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u &&
                           rplan->draws[0].psTexID==rHeapID && rplan->draws[0].psTexIsHeapBacking &&
                           rplan->draws[0].psTexIsTileY && rplan->draws[0].psTexOffset==0x1000u &&
                           rplan->draws[0].psTexWidth==32u && rplan->draws[0].psTexHeight==32u &&
                           rplan->draws[0].psTexGenFormat==GenFmtBGRA8sRGB);
                    // Negative control: binding state heap (rInstID = slot 2) via 0x10009 must NOT treat it as MTLHeap!
                    writeU32(gc,28u+32u+48u+32u,2*8);
                    assert(planRender(gSub,*pool,*rplan) && rplan->draws[0].psTexID==0u);
                    // (c) Texture view format override: mismatched-bpp SSH (BGRA8sRGB on 1-bpp R8Unorm) stays R8Unorm,
                    // while same-bpp view (BGRA8sRGB on 4-bpp ciTexID BGRA8Unorm) overrides to GenFmtBGRA8sRGB!
                    writeU32(gs,40+6*88,rTexID);
                    writeU32(gs,40+6*88+24,pool->buffers[rTexID-1].length);
                    writeU32(gc,28u+32u+48u+32u,6*8);
                    writeU32(gc,28u+32u+48u+40u,0u);
                    assert(planRender(gSub,*pool,*rplan) && rplan->draws[0].psTexID==rTexID &&
                           !rplan->draws[0].psTexIsHeapBacking && rplan->draws[0].psTexGenFormat==GenFmtR8Unorm);
                    writeU32(gs,40+6*88,ciTexID);
                    writeU32(gs,40+6*88+24,pool->buffers[ciTexID-1].length);
                    assert(planRender(gSub,*pool,*rplan) && rplan->draws[0].psTexID==ciTexID &&
                           !rplan->draws[0].psTexIsHeapBacking && rplan->draws[0].psTexGenFormat==GenFmtBGRA8sRGB);

                    // Wave 63: (a) MTLHeap-backed TileY render target in 0x10004 (rtSurfOff=0x500, 0x10004+40=0x10000 SSH base, DW8=0x1000 -> offset 0x1000),
                    // (b) state heap refusal negative control on RT0, and (c) MTLTextureView RT format override!
                    writeU32(gs,40+5*88,rHeapID);
                    writeU32(gs,40+5*88+24,65536u);
                    writeU32(gs,40+5*88+72,0x03u);
                    gcp=0;
                    gtok({0x10000u,28u, 0,0,512u,0,0});
                    gtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                    gtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0x500u, 0x10000u, 0});
                    gtok({0x10001u,40u, b62Len, b62Len, 1,0,0,0,0,0});
                    writeU32(gs,28,gcp);
                    assert(planRender(gSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u &&
                           rplan->targetID==rHeapID && rplan->targetIsHeapBacking && rplan->targetIsTileY &&
                           rplan->targetOffset==0x1000u && rplan->width==32u && rplan->height==32u &&
                           rplan->genFormat==GenFmtBGRA8sRGB);
                    // Negative control: state heap (rInstID) as RT0 must refuse cleanly with rejectReason=10!
                    writeU32(gs,40+5*88,rInstID);
                    writeU32(gs,40+5*88+24,4096u);
                    assert(!planRender(gSub,*pool,*rplan) && rplan->rejectReason==10u);
                    // (c) MTLTextureView RT format override: ciTexID (BGRA8Unorm) rendered via SSH DW0=BGRA8sRGB!
                    writeU32(gs,40+5*88,ciTexID);
                    writeU32(gs,40+5*88+24,pool->buffers[ciTexID-1].length);
                    writeU32(gc,28u+32u+40u,0u); // rtResOff=0
                    assert(planRender(gSub,*pool,*rplan) && rplan->valid &&
                           rplan->targetID==ciTexID && !rplan->targetIsHeapBacking &&
                           rplan->genFormat==GenFmtBGRA8sRGB);

                    // Wave 65: MTLHeap DriverStorage vertex buffer (0x10005) + index buffer (0x10007) in 3D render!
                    writeU32(gs,40+6*88,rHeapID);
                    writeU32(gs,40+6*88+24,65536u);
                    b58=512u;
                    b58emit({0x782a0000u, 0x300u});
                    b58emit({0x781f0004u, (1u<<22), 0,0,0,0});
                    b58emit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
                    b58emit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
                    // 3DSTATE_VERTEX_BUFFERS (vbIdx=0, stride=16) + 3DSTATE_VERTEX_ELEMENTS (RGBA32Float @0) + 3DSTATE_INDEX_BUFFER (UINT16)
                    b58emit({0x78080003u, (0u<<26)|16u, 0, 0, 0});
                    b58emit({0x78090001u, (0u<<26)|(1u<<25)|(GenFmtRGBA32Float<<16)|0u, (1u<<28)|(1u<<24)|(1u<<20)|(1u<<16)});
                    b58emit({0x780a0003u, (1u<<8), 0, 0, 256u});
                    b58emit({0x784b0000u, 4u});
                    b58emit({0x7b000008u, 0x100u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                    b58emit({0x05000000u});
                    const U32 b65Len=(b58-512u)/4u;
                    gcp=0;
                    gtok({0x10000u,28u, 0,0,512u,0,0});
                    gtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                    gtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0x500u, 0u, 0});
                    gtok({0x10005u,28u, 29u, 1u, 6*8, 0x100u, 0x400u}); // MTLHeap VB @0x100!
                    gtok({0x10007u,24u, 37u, 6*8, 0x600u, 0x500u});     // MTLHeap IB @0x500!
                    gtok({0x10001u,40u, b65Len, b65Len, 1,0,0,0,0,0});
                    writeU32(gs,28,gcp);
                    assert(planRender(gSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u &&
                           rplan->draws[0].isHwVertexFetch && rplan->draws[0].hwVbID==rHeapID &&
                           rplan->draws[0].hwVbOffset==0x100u && rplan->draws[0].isIndexed &&
                           rplan->draws[0].ibID==rHeapID && rplan->draws[0].ibOffset==0x500u);

                    // Wave 66: Mixed Blit -> Render -> Blit (nSub=3) + Blit -> Compute -> Blit (nSub=3)
                    // + strict no-reordering negative control (Render -> Blit -> Render refuses with rejectReason==28)!
                    {
                        b58=512u;
                        b58emit({0x782a0000u, 0x300u});
                        b58emit({0x781f0004u, (1u<<22), 0,0,0,0});
                        b58emit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
                        b58emit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
                        b58emit({0x784b0000u, 4u});
                        b58emit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                        b58emit({0x05000000u});
                        const U32 b66Len=(b58-512u)/4u;
                        const U32 mSrcID=addBuf(4096u,false,true,false,0,0,0,0,0);
                        const U32 mDstID=addBuf(4096u,false,true,false,0,0,0,0,0);
                        const U32 mxSeg=addList(8192u), mxCmd=addList(8192u);
                        auto *ms=pool->lists[mxSeg-1].region.cpu;
                        auto *mc=pool->lists[mxCmd-1].region.cpu;
                        U32 mcp=0u;
                        auto mtok=[&](std::initializer_list<U32> ws) {
                            for (U32 w : ws) { writeU32(mc,mcp,w); mcp+=4u; }
                        };
                        // cmd[0]: sub0 preBlit (0x30002 fill mSrcID 64B with 0x11223344)
                        const U32 c0Start=mcp;
                        mtok({0x10000u,28u, 0,0,0,0,0});
                        mtok({0x30002u,48u, 0, 2*8, 0x11223344u, 16384u, 0u, 4u, 0,0, 16u, 1u});
                        mtok({0x10001u,40u, 0,56u,1u,0,0,0,0,0});
                        const U32 c0End=mcp;
                        // cmd[1]: sub1 render pass (b66Len batch @512 in rBatchID)
                        const U32 c1Start=mcp;
                        mtok({0x10000u,28u, 0,0,512u,0,0});
                        mtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                        mtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0x500u, 0u, 0});
                        mtok({0x10001u,40u, b66Len, b66Len, 1,0,0,0,0,0});
                        const U32 c1End=mcp;
                        // cmd[2]: sub2 postBlit (0x30003 copy 64B mSrcID -> mDstID)
                        const U32 c2Start=mcp;
                        mtok({0x10000u,28u, 0,0,0,0,0});
                        mtok({0x30003u,112u, 0, 0,0,0,0,0, 2*8, 3*8, 0,64,2,64, 0,64,2,64,
                              GenFmtR8Uint,0x10000u,0u,0, 0,0,0,0, 64,1});
                        mtok({0x10001u,40u, 0,56u,1u,0,0,0,0,0});
                        const U32 c2End=mcp;
                        // Build nSub=3 segment list: Blit(sub0, rc=3) -> Render(sub1, rc=6) -> Blit(sub2, rc=4)
                        const U32 s0Sz=24u+3u*88u, s1Sz=24u+6u*88u, s2Sz=24u+4u*88u;
                        const U32 totS=16u+s0Sz+s1Sz+s2Sz;
                        writeU32(ms,0,2u); writeU32(ms,8,3u); writeU32(ms,12,0x80000000u|totS);
                        auto putSub=[&](U32 off, U32 sSeq, U32 cs0, U32 ce0, std::initializer_list<U32> ids, std::initializer_list<U32> accs) {
                            const U32 n=U32(ids.size());
                            writeU32(ms,off+0,sSeq); writeU32(ms,off+8,cs0); writeU32(ms,off+12,ce0);
                            writeU32(ms,off+16,n); writeU32(ms,off+20,n);
                            U32 k=0u;
                            auto itA=accs.begin();
                            for (U32 id : ids) {
                                writeU32(ms,off+24+k*88,id);
                                writeU32(ms,off+24+k*88+24,pool->buffers[id-1].length);
                                writeU32(ms,off+24+k*88+72,*itA++);
                                ++k;
                            }
                        };
                        putSub(16u, 3u, c0Start, c0End, {gapBatchID,rClrVbID,mSrcID}, {1u,1u,0x15u});
                        putSub(16u+s0Sz, 4u, c1Start, c1End, {gapBatchID,rClrVbID,rInstID,rDynID,rSurfID,ciTexID}, {1u,1u,1u,1u,1u,0x03u});
                        putSub(16u+s0Sz+s1Sz, 5u, c2Start, c2End, {gapBatchID,rClrVbID,mSrcID,mDstID}, {1u,1u,0x14u,0x15u});
                        Submission mxSub={0,1,mxCmd,mxSeg,241,242};
                        assert(planRender(mxSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u &&
                               rplan->hasPreBlit && rplan->preBlit.count==1u && rplan->preBlit.ops[0].dst.id==mSrcID &&
                               rplan->hasPostBlit && rplan->postBlit.count==1u &&
                               rplan->postBlit.ops[0].src.id==mSrcID && rplan->postBlit.ops[0].dst.id==mDstID);

                        // Negative control: Render(sub0) -> non-empty Blit(sub1) -> Render(sub2) MUST refuse (rejectReason==28)!
                        const U32 badTot=16u+s1Sz+s0Sz+s1Sz;
                        writeU32(ms,12,0x80000000u|badTot);
                        putSub(16u, 3u, c1Start, c1End, {gapBatchID,rClrVbID,rInstID,rDynID,rSurfID,ciTexID}, {1u,1u,1u,1u,1u,0x03u});
                        putSub(16u+s1Sz, 4u, c0Start, c0End, {gapBatchID,rClrVbID,mSrcID}, {1u,1u,0x15u});
                        putSub(16u+s1Sz+s0Sz, 5u, c1Start, c1End, {gapBatchID,rClrVbID,rInstID,rDynID,rSurfID,ciTexID}, {1u,1u,1u,1u,1u,0x03u});
                        assert(!planRender(mxSub,*pool,*rplan) && rplan->rejectReason==28u && rplan->rejectDetail==0x31002u);

                        // Blit(sub0) -> Compute(sub1, empty 0x40000+0x40001) -> Blit(sub2) in planCompute!
                        const U32 ccStart=mcp;
                        mtok({0x40000u,28u, 0,0,0,0,0});
                        mtok({0x40001u,28u, 0,0,0,0,0});
                        const U32 ccEnd=mcp;
                        const U32 scSz=24u+2u*88u;
                        const U32 cTot=16u+s0Sz+scSz+s2Sz;
                        writeU32(ms,12,0x80000000u|cTot);
                        putSub(16u, 3u, c0Start, c0End, {gapBatchID,rClrVbID,mSrcID}, {1u,1u,0x15u});
                        putSub(16u+s0Sz, 4u, ccStart, ccEnd, {gapBatchID,rClrVbID}, {1u,1u});
                        putSub(16u+s0Sz+scSz, 5u, c2Start, c2End, {gapBatchID,rClrVbID,mSrcID,mDstID}, {1u,1u,0x14u,0x15u});
                        auto *w66c=new ComputePlan();
                        assert(planCompute(mxSub,*pool,*w66c,0u) && w66c->valid && w66c->isNoOp &&
                               w66c->hasPreBlit && w66c->preBlit.count==1u && w66c->preBlit.ops[0].dst.id==mSrcID &&
                               w66c->hasPostBlit && w66c->postBlit.count==1u && w66c->postBlit.ops[0].dst.id==mDstID);
                        delete w66c;

                        // Wave 67: Standalone SAMPLER_STATE[1] override (1 texture + 2 constexpr samplers)!
                        auto *rDynPtr=pool->buffers[rDynID-1].map.buf.data()+Page;
                        // SAMPLER_STATE[0] @rDyn+0x400: NEAREST + CLAMP(2), SAMPLER_STATE[1] @rDyn+0x410: LINEAR + WRAP(0) + NON_NORM
                        writeU32(rDynPtr,0x400u+0u,(2u<<27)|(0u<<17)|(0u<<14));
                        writeU32(rDynPtr,0x400u+12u,(2u<<6)|(2u<<3));
                        writeU32(rDynPtr,0x410u+0u,(2u<<27)|(1u<<17)|(1u<<14));
                        writeU32(rDynPtr,0x410u+12u,(1u<<10)|(0u<<6)|(0u<<3));
                        b58=512u;
                        b58emit({0x782a0000u, 0x300u});
                        b58emit({0x782f0000u, 0x400u}); // 3DSTATE_SAMPLER_STATE_POINTERS_PS -> 0x400
                        b58emit({0x781f0004u, (1u<<22), 0,0,0,0});
                        b58emit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
                        b58emit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
                        b58emit({0x784b0000u, 4u});
                        b58emit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                        b58emit({0x05000000u});
                        const U32 b67Len=(b58-512u)/4u;
                        writeU32(gs,40+5*88,ciTexID);
                        writeU32(gs,40+5*88+24,pool->buffers[ciTexID-1].length);
                        writeU32(gs,40+6*88,rTexID);
                        writeU32(gs,40+6*88+24,pool->buffers[rTexID-1].length);
                        gcp=0;
                        gtok({0x10000u,28u, 0,0,512u,0,0});
                        gtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                        gtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0x500u, 0u, 0});
                        gtok({0x10009u,48u, 0, 0, 1u, 0,0,0, 6*8, 0x500u, 0u, 0});
                        gtok({0x10001u,40u, b67Len, b67Len, 1,0,0,0,0,0});
                        writeU32(gs,28,gcp);
                        assert(planRender(gSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u &&
                               rplan->draws[0].psTexID==rTexID && rplan->draws[0].psExtraTexCount==0u &&
                               rplan->draws[0].samplerFilter==0u && rplan->draws[0].samplerAddrMode==2u &&
                               (rplan->draws[0].psExtraTex[0].samplerFlags & 0x101u)==0x101u &&
                               rplan->draws[0].psExtraTex[0].samplerFilter==1u &&
                               rplan->draws[0].psExtraTex[0].samplerAddrMode==0u);

                        // Wave 70: 3DSTATE_SBE flat (DW3) + pointSprite (DW2) + 3DSTATE_PS_EXTRA oDepth & HasUAV + instanced LINESTRIP(3)!
                        b58=512u;
                        b58emit({0x782a0000u, 0x300u});
                        b58emit({0x781f0004u, (2u<<22), 0x00000002u, 0x00000001u, 0, 0}); // DW2=pointSprite, DW3=flat!
                        b58emit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
                        b58emit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
                        b58emit({0x784f0000u, (1u<<31)|(1u<<28)|(3u<<26)|(1u<<8)|(1u<<2)}); // oDepth=ON_LE + Kills(28) + HasUAV(2)!
                        b58emit({0x784b0000u, 3u}); // LINESTRIP!
                        b58emit({0x7b000008u, 0u, 5u, 0u, 4u, 0u, 0u, 0,0,0}); // instanced LINESTRIP (iCount=4)!
                        b58emit({0x05000000u});
                        const U32 b70Len=(b58-512u)/4u;
                        gcp=0;
                        gtok({0x10000u,28u, 0,0,512u,0,0});
                        gtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                        gtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0x500u, 0u, 0});
                        gtok({0x10006u,40u, 0, 0, 0, 0, 0, 0, 0, 0}); // depth enabled so oDepth is preserved!
                        gtok({0x10001u,40u, b70Len, b70Len, 1,0,0,0,0,0});
                        writeU32(gs,28,gcp);
                        assert(planRender(gSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u &&
                               rplan->draws[0].topology==3u && rplan->draws[0].instanceCount==4u &&
                               rplan->draws[0].sbePointSpriteMask==2u && rplan->draws[0].sbeConstInterpMask==1u &&
                               rplan->draws[0].psKillsPixel && rplan->draws[0].psHasUav &&
                               rplan->draws[0].psComputedDepthMode==3u);

                        // Wave 73: Negative-origin & Y-flipped (m11 > 0) SF_CLIP_VIEWPORT preserved via vpRawMatrix!
                        auto writeF32=[&](unsigned char *buf, U32 off, float val) {
                            U32 b=0; std::memcpy(&b,&val,4); writeU32(buf,off,b);
                        };
                        writeF32(rDynPtr,0x480u+0u, 80.0f);  // m00 = +80 (w=160 > 128!)
                        writeF32(rDynPtr,0x480u+4u, 64.0f);  // m11 = +64 (positive = Y-flipped!)
                        writeF32(rDynPtr,0x480u+8u, -1.0f);  // m22 = -1.0 (Reverse-Z preserved too!)
                        writeF32(rDynPtr,0x480u+12u, 60.0f); // m30 = 60 -> originX = -20!
                        writeF32(rDynPtr,0x480u+16u, 54.0f); // m31 = 54 -> originY = -10!
                        writeF32(rDynPtr,0x480u+20u, 1.0f);  // m32 = +1.0
                        b58=512u;
                        b58emit({0x782a0000u, 0x300u});
                        b58emit({0x78210000u, 0x480u}); // 3DSTATE_VIEWPORT_STATE_POINTERS_SF_CLIP -> 0x480
                        b58emit({0x781f0004u, (1u<<22), 0, 0, 0, 0});
                        b58emit({0x78100007u, 0x00u, 0,0,0,0, 0,1u,0});
                        b58emit({0x7820000au, 0x40u, 0,0,0,0, 1u,(4u<<16), 0,0,0,0});
                        b58emit({0x784b0000u, 4u});
                        b58emit({0x7b000008u, 0u, 3u, 0u, 1u, 0u, 0u, 0,0,0});
                        b58emit({0x05000000u});
                        const U32 b73Len=(b58-512u)/4u;
                        gcp=0;
                        gtok({0x10000u,28u, 0,0,512u,0,0});
                        gtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                        gtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0x500u, 0u, 0});
                        gtok({0x10001u,40u, b73Len, b73Len, 1,0,0,0,0,0});
                        writeU32(gs,28,gcp);
                        assert(planRender(gSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u &&
                               rplan->draws[0].customViewport && rplan->draws[0].vpRawMatrix &&
                               rplan->draws[0].vpScaleXBits==readWord(rDynPtr+0x480u+0u) &&
                               rplan->draws[0].vpScaleYBits==readWord(rDynPtr+0x480u+4u) &&
                               rplan->draws[0].vpTransXBits==readWord(rDynPtr+0x480u+12u) &&
                               rplan->draws[0].vpTransYBits==readWord(rDynPtr+0x480u+16u) &&
                               rplan->draws[0].vpScaleZBits==0xBF800000u && rplan->draws[0].vpTransZBits==0x3F800000u);

                        // Wave 130: 0x10001 sCommandBufferEnd with Apple kernel MSAA color resolve pair (dw6=0x201, dw9=0x10003, 116B)!
                        const ResourceMeta cm130=pool->metaOf(ciTexID);
                        const U32 rResDstID=addBuf(cm130.length,false,true,cm130.isTileY,cm130.width,cm130.height,
                                                   cm130.pitch,cm130.bpp,cm130.genFormat);
                        writeU32(gs,40+6*88,rResDstID);
                        writeU32(gs,40+6*88+24,pool->buffers[rResDstID-1].length);
                        gcp=0;
                        gtok({0x10000u,28u, 0,0,512u,0,0});
                        gtok({0x10003u,32u, 0, 2*8, 3*8, 4*8, 0, 0});
                        gtok({0x10004u,48u, 0, 0, 1u, 0,0,0, 5*8, 0x500u, 0u, 0});
                        gtok({0x10001u,116u, b73Len, b73Len, 0u, 2u, 0x201u, 0u, 0x10000u, 0x10003u,
                              0u,0u, 5*8, 0u, cm130.genFormat, 0u,
                              0u,0u, 6*8, 0u, cm130.genFormat, 0u,
                              0u,0u, 5*8, 0u, 0xd8u, 0u,
                              1u});
                        writeU32(gs,28,gcp);
                        assert(planRender(gSub,*pool,*rplan) && rplan->valid && rplan->drawCount==1u &&
                               rplan->resolveCount==1u && rplan->resolves[0].afterDrawCount==1u &&
                               rplan->resolves[0].srcID==ciTexID && rplan->resolves[0].dstID==rResDstID &&
                               rplan->resolves[0].width==cm130.width && rplan->resolves[0].height==cm130.height &&
                               rplan->resolves[0].bpp==cm130.bpp);
                        // Negative control: mismatched format in 0x10001 resolve pair produces 0 resolves (safe no-op)!
                        writeU32(gc,gcp-4u-24u-8u,cm130.genFormat ^ 1u);
                        assert(planRender(gSub,*pool,*rplan) && rplan->valid && rplan->resolveCount==0u);
                        writeU32(gs,40+6*88,rTexID);
                        writeU32(gs,40+6*88+24,pool->buffers[rTexID-1].length);
                    }
                }
            }
        }
        delete rplan;
        pool->reset();
        // 5) Storage<HostMap> WindowServer-scale budget (>24 MiB), slot recycling & VA wraparound!
        {
            auto *wsPool=new Storage<HostMap>();
            wsPool->reset();
            unsigned char req[IntelRequestBytes]={};
            ResourceRequest rr={}; rr.shape=BufferShape; rr.options=DriverStorage; rr.length=Page;
            std::memcpy(req,&rr,sizeof(rr));
            ResourceReply rep={};
            auto fakeOpen=[](HostMap &m, U32 bytes)->bool { m.alloc(bytes); return true; };
            // Fill all MaxResources slots, free slot 7, verify next allocation recycles slot 7 cleanly!
            for (U32 i=0;i<MaxResources;++i)
                assert(wsPool->allocate(req,sizeof(req),&rep,sizeof(rep),i+1u,fakeOpen)==Result::Success);
            assert(wsPool->allocate(req,sizeof(req),&rep,sizeof(rep),9999u,fakeOpen)==Result::Unavailable);
            assert(wsPool->remove(false,7u)==Result::Success);
            assert(wsPool->allocate(req,sizeof(req),&rep,sizeof(rep),10000u,fakeOpen)==Result::Success);
            assert(wsPool->vaOf(7u)>=ScratchVA+Page);
            // Verify VA wraparound reuses freed VA space cleanly!
            wsPool->reset();
            wsPool->nextVA=ClientVaBytes-Page-Page; // only 1 page left before wrap
            assert(wsPool->allocate(req,sizeof(req),&rep,sizeof(rep),1u,fakeOpen)==Result::Success); // uses last page
            assert(wsPool->allocate(req,sizeof(req),&rep,sizeof(rep),2u,fakeOpen)==Result::Success); // wraps to ScratchVA+Page!
            assert(wsPool->vaOf(2u)==ScratchVA+Page);
            // After a wraparound, later allocations must also step over buffers that are still live.
            wsPool->reset();
            for (U32 i=0;i<3u;++i) // ids 1..3 at pages 0..2
                assert(wsPool->allocate(req,sizeof(req),&rep,sizeof(rep),i+1u,fakeOpen)==Result::Success);
            wsPool->nextVA=ClientVaBytes-Page-Page;
            assert(wsPool->allocate(req,sizeof(req),&rep,sizeof(rep),4u,fakeOpen)==Result::Success); // id 4: last page
            assert(wsPool->remove(false,1u)==Result::Success);
            assert(wsPool->allocate(req,sizeof(req),&rep,sizeof(rep),5u,fakeOpen)==Result::Success); // id 5: freed page 0
            assert(wsPool->allocate(req,sizeof(req),&rep,sizeof(rep),6u,fakeOpen)==Result::Success); // id 6: skips 2 and 3
            assert(wsPool->vaOf(5u)==ScratchVA+Page && wsPool->vaOf(6u)==ScratchVA+4u*Page);
            for (U32 i=2u;i<=6u;++i) for (U32 k=i+1u;k<=6u;++k) assert(wsPool->vaOf(i)!=wsPool->vaOf(k));
            // Full address space is refused, and one freed page is found again wherever it is.
            wsPool->reset();
            {
                ResourceRequest big=rr; big.length=128u*1024u*1024u;
                unsigned char breq[IntelRequestBytes]={}; std::memcpy(breq,&big,sizeof(big));
                auto tinyOpen=[](HostMap &m, U32 bytes)->bool { m.alloc(Page); m.region.bytes=bytes; return true; };
                for (U32 i=0;i<ClientVaBytes/big.length-1u;++i) {
                    wsPool->used=0u; // Only simulate occupied VAs, not GiBs of wired storage.
                    assert(wsPool->allocate(breq,sizeof(breq),&rep,sizeof(rep),i+1u,tinyOpen)==Result::Success);
                    assert(rep.gpu==ScratchVA+Page+U64(i)*big.length && rep.gpu>>32==1u);
                }
                wsPool->used=0u; // isolate the address limit from the byte budget
                assert(wsPool->allocate(breq,sizeof(breq),&rep,sizeof(rep),8u,tinyOpen)==Result::Unavailable);
                const U64 freed=wsPool->vaOf(4u);
                wsPool->used=PoolBytes/2u;
                assert(wsPool->remove(false,4u)==Result::Success);
                assert(wsPool->allocate(breq,sizeof(breq),&rep,sizeof(rep),9u,tinyOpen)==Result::Success);
                assert(rep.gpu==freed);
            }
            wsPool->reset();
            // Verify IOSurface with PrivateBit|UntrackedBit, RGBA16F (0x084) & R8 (tailPitch=128) parse cleanly!
            unsigned char sreq[IntelRequestBytes]={};
            writeReqWord(sreq,0x000,IOSurfaceKind); writeReqWord(sreq,0x008,(64u<<16)|64u);
            writeReqWord(sreq,0x00c,1u); writeReqWord(sreq,0x020,ColorShape);
            writeReqWord(sreq,0x024,DriverStorage|PrivateBit|UntrackedBit); writeReqWord(sreq,0x040,99u);
            writeReqWord(sreq,0x070,256u); writeReqWord(sreq,0x080,(4u<<16)|1u);
            writeReqWord(sreq,0x084,0x000300c0u); writeReqWord(sreq,0xe78,256u);
            writeReqWord(sreq,0xe80,GenFmtBGRA8Unorm);
            SurfaceRequest psr={};
            assert(parseIOSurfaceResource(sreq,sizeof(sreq),psr) && psr.surfaceID==99u);
            // RGBA16Float IOSurface (sh=0x08000101, fmt=0x084)
            writeReqWord(sreq,0x020,0x08000101u); writeReqWord(sreq,0x070,512u);
            writeReqWord(sreq,0x080,(8u<<16)|1u); writeReqWord(sreq,0x084,0x00030084u);
            writeReqWord(sreq,0xe78,512u); writeReqWord(sreq,0xe80,GenFmtRGBA16Float);
            assert(parseIOSurfaceResource(sreq,sizeof(sreq),psr) && psr.bpp==8u && psr.genFormat==GenFmtRGBA16Float);
            // R8Unorm 64x64 IOSurface (pitch=64, tailPitch=128)
            writeReqWord(sreq,0x020,0x01000101u); writeReqWord(sreq,0x070,64u);
            writeReqWord(sreq,0x080,(1u<<16)|1u); writeReqWord(sreq,0x084,0x00030140u);
            writeReqWord(sreq,0xe78,128u); writeReqWord(sreq,0xe80,GenFmtR8Unorm);
            assert(parseIOSurfaceResource(sreq,sizeof(sreq),psr) && psr.bpp==1u && psr.pitch==64u);
            // 2-bpp IOSurfaces (shape=0x02000101: B5G6R5, R16Uint, YCrCbNormal) + 4/8/16-bpp Gen formats
            writeReqWord(sreq,0x020,0x02000101u); writeReqWord(sreq,0x070,128u);
            writeReqWord(sreq,0x080,(2u<<16)|1u); writeReqWord(sreq,0x084,0x00030000u|GenFmtR16Uint);
            writeReqWord(sreq,0xe78,128u); writeReqWord(sreq,0xe80,GenFmtR16Uint);
            assert(parseIOSurfaceResource(sreq,sizeof(sreq),psr) && psr.bpp==2u && psr.genFormat==GenFmtR16Uint);
            writeReqWord(sreq,0x084,0x00030182u); writeReqWord(sreq,0xe80,GenFmtYCrCbNormal);
            assert(parseIOSurfaceResource(sreq,sizeof(sreq),psr) && psr.bpp==2u && psr.genFormat==GenFmtYCrCbNormal);
            // Wave 76c: Displayable linear CoreDisplay DisplaySurface IOSurface (1920x1080 BGRA8, tileMode=0 -> tailPitch=0)
            // parses cleanly, while tiled IOSurface (tileMode=3) with tailPitch=0 still refuses!
            writeReqWord(sreq,0x008,(1080u<<16)|1920u); writeReqWord(sreq,0x020,0x04000101u);
            writeReqWord(sreq,0x070,7680u); writeReqWord(sreq,0x080,(4u<<16)|1u);
            writeReqWord(sreq,0x084,GenFmtBGRA8Unorm); writeReqWord(sreq,0xe78,0u);
            writeReqWord(sreq,0xe80,GenFmtBGRA8Unorm);
            assert(parseIOSurfaceResource(sreq,sizeof(sreq),psr) && psr.width==1920u && psr.height==1080u &&
                   psr.pitch==7680u && psr.bpp==4u && psr.genFormat==GenFmtBGRA8Unorm);
            writeReqWord(sreq,0x084,0x00030000u|GenFmtBGRA8Unorm);
            assert(!parseIOSurfaceResource(sreq,sizeof(sreq),psr));
            // Wave 87: multi-plane 4K P010 IOSurface plane 1 (args.external = (plane<<32)|surfID, RG16Unorm 1920x1080)!
            writeReqWord(sreq,0x008,(1080u<<16)|1920u); writeReqWord(sreq,0x020,0x04000101u);
            writeReqWord(sreq,0x040,0x8u); writeReqWord(sreq,0x044,1u);
            writeReqWord(sreq,0x070,8000u); writeReqWord(sreq,0x080,(4u<<16)|1u);
            writeReqWord(sreq,0x084,(3u<<16)|GenFmtRG16Unorm);
            writeReqWord(sreq,0xe78,8064u); writeReqWord(sreq,0xe80,GenFmtRG16Unorm);
            assert(parseIOSurfaceResource(sreq,sizeof(sreq),psr) && psr.surfaceID==8u &&
                   psr.planeIndex==1u && psr.width==1920u && psr.height==1080u && psr.pitch==8000u);
            // Negative control: plane index >= 4 must fail closed!
            writeReqWord(sreq,0x044,4u);
            assert(!parseIOSurfaceResource(sreq,sizeof(sreq),psr));
            // Wave 72: Cube texture (faces=6) and Shared-mode 1-bpp linear R8 texture allocate as transferable!
            unsigned char cubeReq[IntelRequestBytes]={};
            ResourceRequest crr={}; crr.shape=0x04000106u; crr.options=DriverStorage; crr.length=6u*64u*256u;
            std::memcpy(cubeReq,&crr,sizeof(crr));
            writeReqWord(cubeReq,0x008,(64u<<16)|64u); writeReqWord(cubeReq,0x00c,1u);
            writeReqWord(cubeReq,0x070,256u); writeReqWord(cubeReq,0x080,(4u<<16)|1u);
            writeReqWord(cubeReq,0x084,(3u<<16)|GenFmtBGRA8Unorm);
            writeReqWord(cubeReq,0xe78,256u); writeReqWord(cubeReq,0xe80,GenFmtBGRA8Unorm);
            assert(wsPool->allocate(cubeReq,sizeof(cubeReq),&rep,sizeof(rep),101u,fakeOpen)==Result::Success);
            const ResourceMeta cm=wsPool->metaOf(wsPool->bufferCount);
            assert(cm.transferable && cm.isTileY && cm.width==64u && cm.height==64u && cm.genFormat==GenFmtBGRA8Unorm);
            unsigned char r8SharedReq[IntelRequestBytes]={};
            ResourceRequest rrr={}; rrr.shape=BufferShape; rrr.options=ApplicationBuffer; rrr.length=4096u;
            std::memcpy(r8SharedReq,&rrr,sizeof(rrr));
            writeReqWord(r8SharedReq,0x008,(64u<<16)|64u); writeReqWord(r8SharedReq,0x00c,1u);
            writeReqWord(r8SharedReq,0x070,64u); writeReqWord(r8SharedReq,0x080,(1u<<16)|1u);
            writeReqWord(r8SharedReq,0x084,GenFmtR8Unorm);
            writeReqWord(r8SharedReq,0xe78,64u); writeReqWord(r8SharedReq,0xe80,GenFmtR8Unorm);
            assert(wsPool->allocate(r8SharedReq,sizeof(r8SharedReq),&rep,sizeof(rep),102u,fakeOpen)==Result::Success);
            const ResourceMeta rm72=wsPool->metaOf(wsPool->bufferCount);
            assert(rm72.transferable && !rm72.isTileY && rm72.width==64u && rm72.height==64u && rm72.genFormat==GenFmtR8Unorm);
            assert(formatBpp(GenFmtB5G6R5Unorm)==2u && formatBpp(GenFmtR32Uint)==4u &&
                   formatBpp(GenFmtRG32Float)==8u && formatBpp(GenFmtRGBA32Float)==16u);
            // Untracked, Mipmap, Cube, RGBA16F, RG8, MTLHeap allocations all parse cleanly!
            unsigned char wreq[IntelRequestBytes]={};
            ResourceRequest wr={};
            wr.length=65536;
            wr.shape=0x08000101u; wr.options=DriverStorage|PrivateBit|UntrackedBit;
            std::memcpy(wreq,&wr,sizeof(wr));
            assert(parseResource(wreq,sizeof(wreq),wr));
            wr.shape=0x04000401u; wr.options=DriverStorage|PrivateBit; // 4 mip levels
            std::memcpy(wreq,&wr,sizeof(wr));
            assert(parseResource(wreq,sizeof(wreq),wr));
            wr.shape=0x04000106u; // cubemap (6 faces)
            std::memcpy(wreq,&wr,sizeof(wr));
            assert(parseResource(wreq,sizeof(wreq),wr));
            wr.shape=0x01000101u; wr.options=ApplicationBuffer|UntrackedBit; // Untracked MTLBuffer
            std::memcpy(wreq,&wr,sizeof(wr));
            assert(parseResource(wreq,sizeof(wreq),wr));
            // newBufferWithBytesNoCopy (kind=0x80) parses & allocates cleanly!
            unsigned char ureq[IntelRequestBytes]={};
            writeReqWord(ureq,0x000,UserPtrBufferKind);
            writeReqWord(ureq,0x020,BufferShape);
            writeReqWord(ureq,0x024,ApplicationBuffer|UntrackedBit);
            U64 fakeAddr=0x10c9f8000ULL, fakeLen=16384ULL;
            std::memcpy(ureq+0x40,&fakeAddr,8); std::memcpy(ureq+0x58,&fakeLen,8);
            UserPtrRequest upr={};
            assert(parseUserPtrResource(ureq,sizeof(ureq),upr) && upr.isBuffer &&
                   upr.userAddress==fakeAddr && upr.allocBytes==16384u);
            // setPurgeable state tracking
            U64 prevP=0;
            assert(wsPool->setPurgeable(2u,3u,prevP)==Result::Success && prevP==2u);
            assert(wsPool->setPurgeable(2u,2u,prevP)==Result::Success && prevP==3u);
            assert(wsPool->setPurgeable(2u,5u,prevP)==Result::Invalid);
            wsPool->reset();
            delete wsPool;
        }
        delete pool;

        // 6) Wave 55: Dependency-free AGDC attribute marshalling tests (0x1, 0x980, 0x925, 0x921, 0x711, 0x988 + negative controls)
        {
            using namespace IntelGtAGDC;
            std::vector<uint8_t> out(kDisplayPipeCapBytes, 0xCCu);
            std::vector<uint8_t> in(kDisplayPipeCapBytes, 0u);
            DispatchInfo di = {};
            // 0x1 VendorInfo
            size_t len = out.size();
            assert(handleAttribute(AttrVendorInfo, nullptr, 0, out.data(), &len, nullptr, &di) == Status::Success);
            assert(len == kVendorInfoBytes && di.seenBit == SeenVendorInfo);
            assert(readWord(out.data() + 0x00u) == 0x00010000u && readWord(out.data() + 0x24u) == 0x8086u &&
                   std::strcmp(reinterpret_cast<const char *>(out.data() + 0x04u), "AppleIntelFramebufferController") == 0);
            len = kVendorInfoBytes - 1u;
            assert(handleAttribute(AttrVendorInfo, nullptr, 0, out.data(), &len, nullptr, &di) == Status::BadArgument);
            // 0x980 GPUCapability (both null and non-null kernel fb pointer)
            int fakeFb = 0x1234;
            len = out.size();
            assert(handleAttribute(AttrGPUCapability, nullptr, 0, out.data(), &len, &fakeFb, &di) == Status::Success);
            assert(len == kGPUCapabilityBytes && di.seenBit == SeenGPUCapability && readWord(out.data() + 0x30u) == 1u);
            void *gotFb = nullptr;
            std::memcpy(&gotFb, out.data() + 0x3cu, sizeof(gotFb));
            assert(gotFb == &fakeFb);
            len = out.size();
            assert(handleAttribute(AttrGPUCapability, nullptr, 0, out.data(), &len, nullptr, &di) == Status::Success &&
                   readWord(out.data() + 0x30u) == 0u);
            // 0x925 PortStatus: port 1 online, port 2 offline
            uint32_t port = 1u;
            len = out.size();
            assert(handleAttribute(AttrGetPortStatus, &port, 4, out.data(), &len, nullptr, &di) == Status::Success &&
                   len == kPortStatusBytes && readWord(out.data() + 0x08u) == 1u);
            port = 2u; len = out.size();
            assert(handleAttribute(AttrGetPortStatus, &port, 4, out.data(), &len, nullptr, &di) == Status::Success &&
                   readWord(out.data() + 0x08u) == 0u);
            // 0x921 LinkConfig: 1920x1080 @ 353.8 MHz, flags=0x15, tailFlag=0x80000000
            port = 1u; len = out.size();
            assert(handleAttribute(AttrGetLinkConfig, &port, 4, out.data(), &len, nullptr, &di) == Status::Success &&
                   len == kLinkConfigBytes && di.seenBit == SeenLinkConfig);
            uint64_t pclk = 0;
            std::memcpy(&pclk, out.data() + 0x2cu, 8);
            assert(readWord(out.data() + 0x08u) == 0x15u && pclk == 353800000ull &&
                   readWord(out.data() + 0x44u) == 1920u && readWord(out.data() + 0x54u) == 1080u &&
                   readWord(out.data() + 0xa4u) == 1u && readWord(out.data() + 0xacu) == 0x80000000u);
            // 0x711 DisplayPipeCapExtended: capType=0x10 Plane (reqCount=8 -> 2 planes, dims 1x1..1920x1080, fmts=0x01030003)
            writeU32(in.data(), 0x00u, 1u);
            writeU32(in.data(), 0x04u, CapTypePlane);
            writeU32(in.data(), 0x08u, 8u);
            len = out.size();
            assert(handleAttribute(AttrDisplayPipeCapExtended, in.data(), in.size(), out.data(), &len, nullptr, &di) == Status::Success);
            assert(len == kDisplayPipeCapBytes && di.seenBit == SeenDisplayPipeCap && di.hasCapType711 &&
                   di.capType711 == CapTypePlane && !di.unsupported711Cap && readWord(out.data() + 0x08u) == 2u);
            for (U32 pi = 0u; pi < 2u; ++pi) {
                const uint8_t *e = out.data() + 0x0cu + pi * kPlaneEntryStride;
                assert(readWord(e + 0x00u) == kPlaneFlags &&
                       readWord(e + 0x24u) == 1u && readWord(e + 0x28u) == 1u &&
                       readWord(e + 0x2cu) == 1920u && readWord(e + 0x30u) == 1080u &&
                       readWord(e + 0x34u) == kPlanePixelFormats && readWord(e + 0x38u) == 2u &&
                       readWord(e + 0x1acu) == 1u && readWord(e + 0x1b0u) == 1u &&
                       readWord(e + 0x1b4u) == 1920u && readWord(e + 0x1b8u) == 1080u &&
                       readWord(e + 0x1bcu) == kPlanePixelFormats && readWord(e + 0x1c0u) == 2u);
            }
            // reqCount=1 -> returns 1 plane; reqCount=0 or 9 -> BadArgument; unknown capType=0x04 -> Unsupported + telemetry!
            writeU32(in.data(), 0x08u, 1u); len = out.size();
            assert(handleAttribute(AttrDisplayPipeCapExtended, in.data(), in.size(), out.data(), &len, nullptr, &di) == Status::Success &&
                   readWord(out.data() + 0x08u) == 1u);
            writeU32(in.data(), 0x08u, 0u); len = out.size();
            assert(handleAttribute(AttrDisplayPipeCapExtended, in.data(), in.size(), out.data(), &len, nullptr, &di) == Status::BadArgument);
            writeU32(in.data(), 0x08u, 9u); len = out.size();
            assert(handleAttribute(AttrDisplayPipeCapExtended, in.data(), in.size(), out.data(), &len, nullptr, &di) == Status::BadArgument);
            writeU32(in.data(), 0x04u, 0x04u); writeU32(in.data(), 0x08u, 2u); len = out.size();
            assert(handleAttribute(AttrDisplayPipeCapExtended, in.data(), in.size(), out.data(), &len, nullptr, &di) == Status::Unsupported &&
                   di.hasCapType711 && di.capType711 == 0x04u && di.unsupported711Cap);
            // 0x988 StreamConfig + unknown attribute 0x999
            port = 1u; len = out.size();
            assert(handleAttribute(AttrGetStreamConfig, &port, 4, out.data(), &len, nullptr, &di) == Status::Success &&
                   len == kStreamConfigBytes && di.seenBit == SeenStreamConfig);
            len = out.size();
            assert(handleAttribute(0x999u, nullptr, 0, out.data(), &len, nullptr, &di) == Status::Unsupported &&
                   di.seenBit == 0u && !di.hasCapType711);
        }
        std::puts("PASS end-to-end planCompute(CoreImage SIMD32+0x40004+nSub=2) & planRender(RGBA16F+R8+D32F+Viewport+Scissor+Sampler+BlendOp+Half4) & AGDC");
    }
}
