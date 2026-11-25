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
        {0,65552,65536},{1,20,65536},{2,16,8},{3,8,8},{4,16,8},{5,16,8},{6,24,8},{7,65564,8}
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
    checkTransportRefusal("unknown selector rejected",8,b);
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
