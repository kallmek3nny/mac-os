// SPDX-License-Identifier: MIT
// Host-only layout test for the pointer-free persistent-surface ABI.
#include <cstddef>
#include <cstdio>
#include "IntelGtBlitABI.h"
#include "IntelGtBlitTransport.hpp"

static int checks=0;
static int failures=0;
static void checkTrue(bool ok,const char *what)
{
    ++checks;
    if (!ok) { std::printf("FAIL: %s\n",what); ++failures; }
}

static IGGtBlitTransportBuffers copyTransport()
{
    // XNU may provide zero-length in-band placeholders alongside descriptors.
    return {true,true,true,true,0,0,65552,65536,65536};
}

static void checkTransportRefusal(const char *why,unsigned int selector,
                                 const IGGtBlitTransportBuffers &buffers)
{
    IGGtBlitMethodShape shape={0x12345678u,0x87654321u};
    checkTrue(!igGtBlitTransportPlan(selector,&buffers,&shape),why);
    checkTrue(shape.inputBytes==0x12345678u && shape.outputBytes==0x87654321u,
              "refused transport leaves shape untouched");
}

static void testTransport()
{
    const struct { unsigned int selector,input,output; } methods[]={
        {0,65552,65536},{1,20,65536},{2,16,8},{3,8,8},{4,16,8},{5,16,8},{6,24,8},{7,65564,8},
        // GPU present path (IntelGtPresent.cpp): scroll, back-buffer open/flush/close.
        {8,32,8},{9,8,16},{10,24,8},{11,8,8}
    };
    for (const auto &method:methods) {
        const bool inDescriptor=method.input>4096;
        const bool outDescriptor=method.output>4096;
        IGGtBlitTransportBuffers b={true,true,inDescriptor,outDescriptor,
            inDescriptor ? 0u : method.input,outDescriptor ? 0u : method.output,
            inDescriptor ? method.input : 0u,outDescriptor ? method.output : 0u,
            outDescriptor ? method.output : 0u};
        IGGtBlitMethodShape shape={};
        checkTrue(igGtBlitMethodShape(method.selector,&shape),"selector has a fixed shape");
        checkTrue(shape.inputBytes==method.input,"request size matches wire ABI");
        checkTrue(shape.outputBytes==method.output,"response size matches wire ABI");
        checkTrue(igGtBlitTransportPlan(method.selector,&b,&shape),"Apple-selected transport accepted");
        checkTrue(shape.inputBytes==method.input && shape.outputBytes==method.output,
                  "accepted transport preserves exact lengths");
        if (inDescriptor) --b.inputDescriptorBytes; else --b.inputInlineBytes;
        checkTransportRefusal("one-byte short request rejected",method.selector,b);
    }
    IGGtBlitMethodShape shape={};
    auto b=copyTransport();
    b.inputInlinePresent=false; b.outputInlinePresent=false;
    checkTrue(igGtBlitTransportPlan(0,&b,&shape),"large COPY needs no inline pointer");
    b=copyTransport(); b.inputInlineBytes=1;
    checkTransportRefusal("mixed nonempty input transports rejected",0,b);
    b=copyTransport(); b.outputInlineBytes=1;
    checkTransportRefusal("mixed nonempty output transports rejected",0,b);
    b=copyTransport(); b.inputDescriptorBytes+=0x100000000ull;
    checkTransportRefusal("64-bit input length cannot truncate into valid ABI",0,b);
    b=copyTransport(); b.outputDescriptorBytes+=0x100000000ull;
    checkTransportRefusal("64-bit output length cannot truncate into valid ABI",0,b);
    b=copyTransport(); --b.outputDescriptorCapacity;
    checkTransportRefusal("advertised output capacity short by one rejected",0,b);
    b=copyTransport(); ++b.outputDescriptorCapacity;
    checkTransportRefusal("fixed ABI rejects oversized advertised capacity",0,b);
    b=copyTransport(); --b.outputDescriptorBytes;
    checkTransportRefusal("descriptor extent short by one rejected",0,b);
    b=copyTransport(); ++b.inputDescriptorBytes;
    checkTransportRefusal("fixed ABI rejects oversized request",0,b);
    b=copyTransport(); b.inputDescriptorPresent=false;
    b.inputDescriptorBytes=0; b.inputInlineBytes=65552;
    checkTransportRefusal("large COPY cannot pretend to be in-band",0,b);
    b=copyTransport(); b.outputDescriptorPresent=false;
    b.outputDescriptorBytes=0; b.outputDescriptorCapacity=0; b.outputInlineBytes=65536;
    checkTransportRefusal("large response cannot pretend to be in-band",0,b);
    b=copyTransport();
    // The first selector past the table. This read 8 until selectors 8-11
    // existed; a literal would then have been refused for its SIZE, not for
    // being unknown, and the check would have kept passing while testing
    // nothing. IGGT_SELECTOR_COUNT moves with the table.
    checkTransportRefusal("unknown selector rejected",IGGT_SELECTOR_COUNT,b);
    for (unsigned int selector=0; selector<IGGT_SELECTOR_COUNT; ++selector) {
        IGGtBlitMethodShape known={};
        checkTrue(igGtBlitMethodShape(selector,&known),"every selector below the count has a shape");
    }
    IGGtBlitMethodShape untouched={0x1111u,0x2222u};
    checkTrue(!igGtBlitMethodShape(IGGT_SELECTOR_COUNT,&untouched),"the count itself has no shape");
    checkTrue(untouched.inputBytes==0x1111u && untouched.outputBytes==0x2222u,
              "an unknown selector leaves the shape untouched");
    checkTransportRefusal("maximal selector rejected",0xffffffffu,b);
    checkTrue(!igGtBlitTransportPlan(0,nullptr,&shape),"null transport description rejected");
    checkTrue(!igGtBlitTransportPlan(0,&b,nullptr),"null shape output rejected");

    b={true,true,false,false,16,8,0,0,0};
    b.inputInlinePresent=false;
    checkTransportRefusal("missing small inline input rejected",2,b);
    b.inputInlinePresent=true; b.outputInlinePresent=false;
    checkTransportRefusal("missing small inline output rejected",2,b);
    b.outputInlinePresent=true; b.outputDescriptorCapacity=8;
    checkTransportRefusal("stale descriptor capacity without descriptor rejected",2,b);
}

int main()
{
    checkTrue(IGGT_SURFACE_ALLOC32_SELECTOR==2,"alloc selector stays fixed");
    checkTrue(IGGT_SURFACE_FREE_SELECTOR==3,"free selector stays fixed");
    checkTrue(IGGT_SURFACE_FILL32_SELECTOR==4,"fill selector stays fixed");
    checkTrue(IGGT_SURFACE_COPY32_SELECTOR==5,"copy selector stays fixed");
    checkTrue(IGGT_SURFACE32_ABI_VERSION==1,"persistent surface ABI version stays fixed");
    checkTrue(IGGT_SCANOUT_COPY32_SELECTOR==7,"scanout upload selector is fixed");
    checkTrue(offsetof(IgGtScanoutCopy32Request,pixels)==28,"upload pixels follow seven fixed dwords");
    checkTrue(sizeof(IgGtScanoutCopy32Response)==8,"upload response has no address or pixel buffer");

    // GPU present path: selectors, sizes and every field offset.
    checkTrue(IGGT_SCANOUT_SCROLL32_SELECTOR==8,"scroll selector is fixed");
    checkTrue(IGGT_BACKBUFFER_OPEN_SELECTOR==9,"back-buffer open selector is fixed");
    checkTrue(IGGT_BACKBUFFER_FLUSH32_SELECTOR==10,"back-buffer flush selector is fixed");
    checkTrue(IGGT_BACKBUFFER_CLOSE_SELECTOR==11,"back-buffer close selector is fixed");
    checkTrue(IGGT_SELECTOR_COUNT==12,"selector count follows the last selector");
    checkTrue(IGGT_PRESENT32_ABI_VERSION==1,"present ABI version is fixed");
    checkTrue(IGGT_BACKBUFFER_MEMORY_TYPE==1u,"back-buffer memory type is fixed");
    checkTrue(sizeof(IgGtScanoutScroll32Request)==32,"scroll request is eight dwords");
    checkTrue(sizeof(IgGtScanoutScroll32Response)==8,"scroll response is two dwords");
    checkTrue(offsetof(IgGtScanoutScroll32Request,srcX)==0,"scroll srcX at offset 0");
    checkTrue(offsetof(IgGtScanoutScroll32Request,srcY)==4,"scroll srcY at offset 4");
    checkTrue(offsetof(IgGtScanoutScroll32Request,dstX)==8,"scroll dstX at offset 8");
    checkTrue(offsetof(IgGtScanoutScroll32Request,dstY)==12,"scroll dstY at offset 12");
    checkTrue(offsetof(IgGtScanoutScroll32Request,width)==16,"scroll width at offset 16");
    checkTrue(offsetof(IgGtScanoutScroll32Request,height)==20,"scroll height at offset 20");
    checkTrue(offsetof(IgGtScanoutScroll32Request,reserved0)==24,"scroll reserved0 at offset 24");
    checkTrue(offsetof(IgGtScanoutScroll32Request,reserved1)==28,"scroll reserved1 at offset 28");
    checkTrue(offsetof(IgGtScanoutScroll32Response,completed)==0,"scroll completed at offset 0");
    checkTrue(offsetof(IgGtScanoutScroll32Response,overlapped)==4,"scroll overlapped at offset 4");
    checkTrue(sizeof(IgGtBackbufferOpenRequest)==8,"open request is two reserved dwords");
    checkTrue(sizeof(IgGtBackbufferOpenResponse)==16,"open response is geometry only: no address");
    checkTrue(offsetof(IgGtBackbufferOpenResponse,width)==0,"open width at offset 0");
    checkTrue(offsetof(IgGtBackbufferOpenResponse,height)==4,"open height at offset 4");
    checkTrue(offsetof(IgGtBackbufferOpenResponse,pitch)==8,"open pitch at offset 8");
    checkTrue(offsetof(IgGtBackbufferOpenResponse,bytes)==12,"open bytes at offset 12");
    checkTrue(sizeof(IgGtBackbufferFlush32Request)==24,"flush request is six dwords");
    checkTrue(sizeof(IgGtBackbufferFlush32Response)==8,"flush response is two dwords");
    checkTrue(offsetof(IgGtBackbufferFlush32Request,x)==0,"flush x at offset 0");
    checkTrue(offsetof(IgGtBackbufferFlush32Request,y)==4,"flush y at offset 4");
    checkTrue(offsetof(IgGtBackbufferFlush32Request,width)==8,"flush width at offset 8");
    checkTrue(offsetof(IgGtBackbufferFlush32Request,height)==12,"flush height at offset 12");
    checkTrue(offsetof(IgGtBackbufferFlush32Request,reserved0)==16,"flush reserved0 at offset 16");
    checkTrue(offsetof(IgGtBackbufferFlush32Request,reserved1)==20,"flush reserved1 at offset 20");
    checkTrue(offsetof(IgGtBackbufferFlush32Response,completed)==0,"flush completed at offset 0");
    checkTrue(offsetof(IgGtBackbufferFlush32Response,reserved)==4,"flush reserved at offset 4");
    checkTrue(sizeof(IgGtBackbufferCloseRequest)==8,"close request is two reserved dwords");
    checkTrue(sizeof(IgGtBackbufferCloseResponse)==8,"close response is two dwords");
    checkTrue(offsetof(IgGtBackbufferCloseResponse,released)==0,"close released at offset 0");
    checkTrue(offsetof(IgGtBackbufferCloseResponse,reserved)==4,"close reserved at offset 4");

    checkTrue(sizeof(IgGtSurfaceAlloc32Request)==16,"alloc request is 16 bytes");
    checkTrue(sizeof(IgGtSurfaceAlloc32Response)==8,"alloc response is one opaque u64");
    checkTrue(sizeof(IgGtSurfaceFreeRequest)==8,"free request is one opaque u64");
    checkTrue(sizeof(IgGtSurfaceFreeResponse)==8,"free response is fixed 8 bytes");
    checkTrue(sizeof(IgGtSurfaceFill32Request)==16,"fill request is fixed 16 bytes");
    checkTrue(sizeof(IgGtSurfaceFill32Response)==8,"fill response is fixed 8 bytes");
    checkTrue(sizeof(IgGtSurfaceCopy32Request)==16,"copy request is two opaque u64 handles");
    checkTrue(sizeof(IgGtSurfaceCopy32Response)==8,"copy response is fixed 8 bytes");

    IgGtSurfaceAlloc32Response response={};
    response.handle=0x00123456789abc04ull;
    checkTrue(response.handle==0x00123456789abc04ull,"opaque handle preserves all 64 bits");

    // Sizes alone would miss a field reorder; both sides copy these structs
    // byte for byte, so every field offset is part of the ABI too.
    checkTrue(offsetof(IgGtSurfaceAlloc32Request,width)==0,"alloc width at offset 0");
    checkTrue(offsetof(IgGtSurfaceAlloc32Request,height)==4,"alloc height at offset 4");
    checkTrue(offsetof(IgGtSurfaceAlloc32Request,pitch)==8,"alloc pitch at offset 8");
    checkTrue(offsetof(IgGtSurfaceAlloc32Request,reserved)==12,"alloc reserved at offset 12");
    checkTrue(offsetof(IgGtSurfaceAlloc32Response,handle)==0,"alloc handle at offset 0");
    checkTrue(offsetof(IgGtSurfaceFreeRequest,handle)==0,"free handle at offset 0");
    checkTrue(offsetof(IgGtSurfaceFreeResponse,released)==0,"free released at offset 0");
    checkTrue(offsetof(IgGtSurfaceFreeResponse,reserved)==4,"free reserved at offset 4");
    checkTrue(offsetof(IgGtSurfaceFill32Request,handle)==0,"fill handle at offset 0");
    checkTrue(offsetof(IgGtSurfaceFill32Request,color)==8,"fill color at offset 8");
    checkTrue(offsetof(IgGtSurfaceFill32Request,reserved)==12,"fill reserved at offset 12");
    checkTrue(offsetof(IgGtSurfaceFill32Response,completed)==0,"fill completed at offset 0");
    checkTrue(offsetof(IgGtSurfaceFill32Response,reserved)==4,"fill reserved at offset 4");
    checkTrue(offsetof(IgGtSurfaceCopy32Request,sourceHandle)==0,"copy source handle at offset 0");
    checkTrue(offsetof(IgGtSurfaceCopy32Request,destinationHandle)==8,"copy destination handle at offset 8");
    checkTrue(offsetof(IgGtSurfaceCopy32Response,completed)==0,"copy completed at offset 0");
    checkTrue(offsetof(IgGtSurfaceCopy32Response,reserved)==4,"copy reserved at offset 4");

    testTransport();
    std::printf("\n%d checks, %d failures\n",checks,failures);
    return failures ? 1 : 0;
}
