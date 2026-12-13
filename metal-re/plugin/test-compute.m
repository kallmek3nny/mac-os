#import <Foundation/Foundation.h>
#import "IntelGtMetalCompute.h"
#import "IntelGtMetalClear.h"
#import "IntelGtRenderBox.h"
#include <stdio.h>
#include <string.h>

static unsigned requests;
static uint32_t expectedSelector;
static BOOL truncateResponse;
static uint8_t *mockFullArena;

kern_return_t IGGTMockOpen(io_service_t service, task_port_t task, uint32_t type, io_connect_t *connection) {
    if (service!=1 || task!=mach_task_self() || type!=IGGT_CLIENT_TYPE_LEGACY)
        return kIOReturnBadArgument;
    *connection=2;
    return KERN_SUCCESS;
}

kern_return_t IGGTMockClose(io_connect_t connection) {
    return connection==2 ? KERN_SUCCESS : kIOReturnBadArgument;
}

kern_return_t IGGTMockMap(io_connect_t connection, uint32_t memoryType, task_port_t intoTask,
                          mach_vm_address_t *atAddress, mach_vm_size_t *ofSize, IOOptionBits options) {
    (void)options;
    if (connection!=2 || memoryType!=IGGT_FULL_ARENA_MEMORY_TYPE || intoTask!=mach_task_self() ||
        !atAddress || !ofSize)
        return kIOReturnBadArgument;
    if (!mockFullArena) mockFullArena=(uint8_t *)calloc(1,IGGT_FULL_ARENA_BYTES);
    if (!mockFullArena) return kIOReturnNoMemory;
    *atAddress=(mach_vm_address_t)(uintptr_t)mockFullArena;
    *ofSize=IGGT_FULL_ARENA_BYTES;
    return KERN_SUCCESS;
}

kern_return_t IGGTMockUnmap(io_connect_t connection, uint32_t memoryType, task_port_t fromTask,
                            mach_vm_address_t address) {
    (void)connection; (void)memoryType; (void)fromTask; (void)address;
    return KERN_SUCCESS;
}

kern_return_t IGGTMockSubmit(io_connect_t connection, uint32_t selector, const void *input,
                           size_t inputBytes, void *output, size_t *outputBytes) {
    struct IgGtComputeSquareResponse *response=output;
    if (connection==2 && selector==IGGT_FULL_RENDER_SELECTOR && selector==expectedSelector) {
        const struct IgGtFullRenderRequest *fr=input;
        struct IgGtFullRenderResponse *fOut=output;
        if (inputBytes!=sizeof(*fr) || *outputBytes!=sizeof(*fOut) || !mockFullArena ||
            fr->width!=1280u || fr->height!=720u || fr->drawCount!=1u ||
            (fr->draws[0].drawFlags&(IGGT_FULL_DRAW_CUSTOM_VS|IGGT_FULL_DRAW_CUSTOM_PS|IGGT_FULL_DRAW_PS_PUSH_CONSTANTS))!=
            (IGGT_FULL_DRAW_CUSTOM_VS|IGGT_FULL_DRAW_CUSTOM_PS|IGGT_FULL_DRAW_PS_PUSH_CONSTANTS) ||
            fr->draws[0].vsCodeOffset<IGGT_FULL_CUSTOM_CODE_MIN || fr->draws[0].psCodeOffset<IGGT_FULL_CUSTOM_CODE_MIN)
            return kIOReturnBadArgument;
        // Write sentinel pixel into mocked 16 MiB shared arena color buffer!
        uint32_t *colorRow=(uint32_t *)(mockFullArena+IGGT_FULL_COLOR_OFFSET);
        colorRow[0]=0xFF112233u;
        colorRow[719*(IGGT_FULL_PITCH_BYTES/4u)+1279]=0xFF445566u;
        memset(fOut,0,sizeof(*fOut));
        fOut->width=1280u; fOut->height=720u; fOut->pitchBytes=IGGT_FULL_PITCH_BYTES;
        fOut->presented=(fr->flags&IGGT_HIGHRES_FLAG_PRESENT_SCANOUT) ? 1u : 0u;
        fOut->passIndex=1u;
        ++requests;
        return KERN_SUCCESS;
    }
    if (connection==2 && selector==IGGT_FULL_COMPUTE_SELECTOR && selector==expectedSelector) {
        const struct IgGtFullComputeRequest *cr=input;
        struct IgGtFullComputeResponse *cOut=output;
        if (inputBytes!=sizeof(*cr) || *outputBytes!=sizeof(*cOut) || !mockFullArena ||
            cr->csCodeOffset<IGGT_FULL_CUSTOM_CODE_MIN || cr->csCodeBytes<16u ||
            cr->inBufBytes!=64u || cr->outBufBytes!=64u || cr->groupCountX!=2u)
            return kIOReturnBadArgument;
        const float *inF=(const float *)(mockFullArena+IGGT_FULL_DATA_OFFSET+cr->inBufOffset);
        float *outF=(float *)(mockFullArena+IGGT_FULL_DATA_OFFSET+cr->outBufOffset);
        for (int i=0; i<16; ++i) outF[i]=inF[i]*2.0f+1.0f;
        memset(cOut,0,sizeof(*cOut));
        cOut->groupsExecuted=cr->groupCountX; cOut->passIndex=2u;
        ++requests;
        return KERN_SUCCESS;
    }
    if (connection==2 && selector==IGGT_HIGHRES_RENDER_SELECTOR && selector==expectedSelector) {
        const struct IgGtHighResPassRequest *hr=input;
        struct IgGtHighResPassResponse *hrOut=output;
        if (inputBytes!=sizeof(*hr) || *outputBytes!=sizeof(*hrOut) ||
            hr->width!=256u || hr->height!=256u || hr->texWidth!=64u || hr->texHeight!=64u ||
            (hr->flags&(IGGT_RENDER_FLAG_DEPTH_ENABLE|IGGT_RENDER_FLAG_TEX_ENABLE))!=
            (IGGT_RENDER_FLAG_DEPTH_ENABLE|IGGT_RENDER_FLAG_TEX_ENABLE) ||
            (hr->flags&IGGT_HIGHRES_FLAG_KEEP_TEXTURE)!=0u ||
            hr->texturePixels[0]!=0xFFFFC828u)
            return kIOReturnBadArgument;
        memset(hrOut,0,sizeof(*hrOut));
        hrOut->width=256u; hrOut->height=256u; hrOut->pitchBytes=1024u; hrOut->bytes=256u*256u*4u;
        hrOut->pixels[0]=0xFFABCDEFu;
        hrOut->pixels[256u*256u-1u]=0xFF123456u;
        ++requests;
        return KERN_SUCCESS;
    }
    if (connection==2 && selector==IGGT_HIGHRES_PRESENT_SELECTOR && selector==expectedSelector) {
        const struct IgGtHighResPassRequest *hr=input;
        struct IgGtHighResPresentResponse *prOut=output;
        if (inputBytes!=sizeof(*hr) || *outputBytes!=sizeof(*prOut) ||
            hr->width!=256u || hr->height!=256u ||
            (hr->flags&IGGT_HIGHRES_FLAG_PRESENT_SCANOUT)==0u ||
            (hr->flags&IGGT_HIGHRES_FLAG_PRESENT_LINEAR)==0u ||
            (hr->flags&IGGT_HIGHRES_FLAG_KEEP_TEXTURE)==0u ||
            hr->presentX!=704u || hr->presentY!=284u ||
            hr->presentWidth!=512u || hr->presentHeight!=512u)
            return kIOReturnBadArgument;
        memset(prOut,0,sizeof(*prOut));
        prOut->width=256u; prOut->height=256u; prOut->presented=1u;
        prOut->presentX=704u; prOut->presentY=284u; prOut->presentWidth=512u; prOut->presentHeight=512u;
        ++requests;
        return KERN_SUCCESS;
    }
    if (connection==2 && selector==IGGT_RENDER_PASS_SELECTOR && selector==expectedSelector) {
        const struct IgGtRenderPassRequest *rp=input;
        struct IgGtRenderPassResponse *rpOut=output;
        if (inputBytes!=sizeof(*rp) || *outputBytes!=sizeof(*rpOut) ||
            rp->width!=16u || rp->height!=12u || rp->drawCount==0u || rp->drawCount>IGGT_RENDER_MAX_DRAWS ||
            rp->vertexCount<3u || rp->vertexCount>IGGT_RENDER_MAX_VERTICES)
            return kIOReturnBadArgument;
        if (requests==0u) {
            // Pass 1: 3 draws (depth color tri + blended scissored custom-vp tri + textured tristrip quad)
            if (rp->loadAction!=IGGT_LOAD_ACTION_CLEAR || rp->clearColor!=0xFF102030u ||
                rp->clearDepthBits!=0x3F800000u ||
                rp->flags!=(IGGT_RENDER_FLAG_DEPTH_ENABLE|IGGT_RENDER_FLAG_TEX_ENABLE) ||
                rp->texWidth!=2u || rp->texHeight!=2u ||
                rp->texturePixels[0]!=0xFFFF0000u || rp->texturePixels[3]!=0xFF00FF00u ||
                rp->drawCount!=3u || rp->vertexCount!=10u)
                return kIOReturnBadArgument;
            // Draw 0: depth test+write, LESS, TRILIST, vertex color, MVP[0]=0.5f
            if (rp->draws[0].topology!=IGGT_TOPO_TRILIST || rp->draws[0].vertexStart!=0u ||
                rp->draws[0].vertexCount!=3u || rp->draws[0].psMode!=IGGT_PS_MODE_VERTEX_COLOR ||
                rp->draws[0].depthTestEnable!=1u || rp->draws[0].depthWriteEnable!=1u ||
                rp->draws[0].depthCompareFunc!=IGGT_CMP_LESS || rp->draws[0].blendEnable!=0u ||
                rp->draws[0].mvpBits[0]!=0x3F000000u)
                return kIOReturnBadArgument;
            // Draw 1: alpha blend, scissor, custom viewport, BACK cull, CCW
            if (rp->draws[1].topology!=IGGT_TOPO_TRILIST || rp->draws[1].vertexStart!=3u ||
                rp->draws[1].vertexCount!=3u || rp->draws[1].blendEnable!=1u ||
                rp->draws[1].srcColorFactor!=IGGT_BLEND_SRC_ALPHA ||
                rp->draws[1].dstColorFactor!=IGGT_BLEND_INV_SRC_ALPHA ||
                rp->draws[1].colorBlendOp!=IGGT_BLEND_OP_ADD ||
                rp->draws[1].cullMode!=IGGT_CULL_BACK || rp->draws[1].frontCCW!=1u ||
                rp->draws[1].scissorEnable!=1u || rp->draws[1].scissorMinX!=2u ||
                rp->draws[1].scissorMaxX!=11u || rp->draws[1].scissorMinY!=1u ||
                rp->draws[1].scissorMaxY!=8u ||
                rp->draws[1].customViewport!=1u || rp->draws[1].vpOriginX!=2u ||
                rp->draws[1].vpOriginY!=1u || rp->draws[1].vpWidth!=10u ||
                rp->draws[1].vpHeight!=8u)
                return kIOReturnBadArgument;
            // Draw 2: textured TRISTRIP, linear clamp sampler
            if (rp->draws[2].topology!=IGGT_TOPO_TRISTRIP || rp->draws[2].vertexStart!=6u ||
                rp->draws[2].vertexCount!=4u || rp->draws[2].psMode!=IGGT_PS_MODE_TEXTURE_2D ||
                rp->draws[2].samplerFilter!=IGGT_FILTER_LINEAR ||
                rp->draws[2].samplerAddrMode!=IGGT_ADDR_CLAMP)
                return kIOReturnBadArgument;
        } else if (requests==1u) {
            // Pass 2: LoadActionLoad carrying Pass 1's output pixels + releaseAfter flag!
            if (rp->loadAction!=IGGT_LOAD_ACTION_LOAD ||
                (rp->flags&IGGT_RENDER_FLAG_RELEASE_AFTER)==0u ||
                rp->initialPixels[0]!=0xFF334400u || rp->initialPixels[191]!=(0xFF334400u|191u) ||
                rp->drawCount!=1u || rp->vertexCount!=3u)
                return kIOReturnBadArgument;
        } else if (requests==2u) {
            // Pass 3: Indexed UInt16 draw with reversed indices {2, 1, 0} + wireframe + depthClamp + depthBias + writeMask
            if (rp->loadAction!=IGGT_LOAD_ACTION_LOAD ||
                (rp->flags&IGGT_RENDER_FLAG_RELEASE_AFTER)==0u ||
                rp->initialPixels[0]!=0xFF556600u ||
                rp->drawCount!=1u || rp->vertexCount!=3u ||
                rp->vertices[0].xBits!=0u || rp->vertices[2].xBits!=0xBF4CCCCDu ||
                rp->draws[0].fillMode!=IGGT_FILL_WIREFRAME ||
                rp->draws[0].depthClipDisable!=1u ||
                rp->draws[0].depthBiasEnable!=1u ||
                rp->draws[0].depthBiasConstantBits!=0x40000000u ||
                rp->draws[0].colorWriteDisableMask!=(IGGT_WRITE_DISABLE_GREEN|IGGT_WRITE_DISABLE_BLUE))
                return kIOReturnBadArgument;
        } else {
            // Pass 4: Compact 20-byte MTLVertexDescriptor (Float3 pos + Float2 uv) auto-expanded to w=1, a2=0, a3=1
            if (rp->drawCount!=1u || rp->vertexCount!=3u ||
                rp->vertices[0].xBits!=0xBF800000u || rp->vertices[0].zBits!=0x3F000000u ||
                rp->vertices[0].wBits!=0x3F800000u || rp->vertices[0].a0Bits!=0x3E800000u ||
                rp->vertices[0].a1Bits!=0x3F400000u || rp->vertices[0].a2Bits!=0u ||
                rp->vertices[0].a3Bits!=0x3F800000u)
                return kIOReturnBadArgument;
        }
        memset(rpOut,0,sizeof(*rpOut));
        rpOut->width=rp->width;
        rpOut->height=rp->height;
        rpOut->pitchBytes=rp->width*4u;
        rpOut->bytes=rp->width*rp->height*4u;
        const unsigned int tag=(requests==0u) ? 0xFF334400u : 0xFF556600u;
        for (unsigned int i=0u; i<rp->width*rp->height; ++i) rpOut->pixels[i]=tag | (i&0xFFu);
        ++requests;
        if (truncateResponse) --*outputBytes;
        return KERN_SUCCESS;
    }
    if (connection==2 && selector==IGGT_TRIANGLE_DRAW_SELECTOR && selector==expectedSelector) {
        const struct IgGtTriangleDrawRequest *draw=input;
        struct IgGtTriangleDrawResponse *drawOut=output;
        if (inputBytes!=sizeof(*draw) || *outputBytes!=sizeof(*drawOut) ||
            draw->width!=5 || draw->height!=3 || draw->clearColor!=0xFF000000u || draw->reserved!=0u ||
            draw->vertices[0].xBits!=0xBF800000u || draw->vertices[0].yBits!=0xBF800000u ||
            draw->vertices[0].rBits!=0x3F800000u || draw->vertices[1].gBits!=0x3F800000u ||
            draw->vertices[2].bBits!=0x3F800000u)
            return kIOReturnBadArgument;
        memset(drawOut,0,sizeof(*drawOut));
        drawOut->width=draw->width;
        drawOut->height=draw->height;
        drawOut->pitchBytes=draw->width*4u;
        drawOut->bytes=draw->width*draw->height*4u;
        // Distinct GPU-supplied sentinel pixels prove zero CPU rasterization ran.
        for (unsigned int i=0; i<15u; ++i) drawOut->pixels[i]=0xFF112200u | i;
        ++requests;
        if (truncateResponse) --*outputBytes;
        return KERN_SUCCESS;
    }
    if (connection==2 && selector==IGGT_COPY32_SELECTOR && selector==expectedSelector) {
        const struct IgGtCopy32Request *copy=input;
        if (inputBytes!=sizeof(*copy) || *outputBytes!=sizeof(struct IgGtCopy32Response) ||
            copy->width!=5 || copy->height!=3 || copy->pitch!=20 || copy->bytes!=60) return kIOReturnBadArgument;
        memcpy(output,copy->pixels,copy->bytes);
        ++requests;
        return KERN_SUCCESS;
    }
    if (connection==2 && selector==IGGT_FILL32_SELECTOR && selector==expectedSelector) {
        const struct IgGtFill32Request *fill=input;
        if (inputBytes!=sizeof(*fill) || *outputBytes!=sizeof(struct IgGtFill32Response) ||
            fill->width!=5 || fill->height!=3 || fill->pitch!=20 || fill->bytes!=60 ||
            fill->color!=0x80ff4000u) return kIOReturnBadArgument;
        unsigned int *pixels=output;
        for (NSUInteger index=0; index<15; ++index) pixels[index]=truncateResponse ? 0 : fill->color;
        ++requests;
        if (truncateResponse) --*outputBytes;
        return KERN_SUCCESS;
    }
    if (connection!=2 || selector!=expectedSelector || *outputBytes!=sizeof(*response))
        return kIOReturnBadArgument;
    const struct IgGtComputeSquareRequest *request;
    const BOOL absolute=selector==IGGT_COMPUTE_ABS_LANES_SELECTOR;
    if (selector!=IGGT_COMPUTE_SQUARE_SELECTOR) {
        const struct IgGtComputeLanesRequest *bounded=input;
        if (inputBytes!=sizeof(*bounded) || bounded->laneCount!=17 || bounded->reserved)
            return kIOReturnBadArgument;
        request=&bounded->data;
    } else {
        if (inputBytes!=sizeof(*request)) return kIOReturnBadArgument;
        request=input;
    }
    for (NSUInteger lane=0; lane<IGGT_COMPUTE_LANES; ++lane) {
        if (request->inputs[0][lane]!=(lane<17 ? (int)lane-8 : 0)) return kIOReturnBadArgument;
        const int value=request->inputs[0][lane];
        response->outputs[0][lane]=(unsigned int)(absolute ? (value<0 ? -value : value) : value*value);
    }
    for (NSUInteger job=1; job<IGGT_COMPUTE_JOBS; ++job) {
        for (NSUInteger lane=0; lane<IGGT_COMPUTE_LANES; ++lane) {
            if (request->inputs[job][lane]!=0) return kIOReturnBadArgument;
            response->outputs[job][lane]=0;
        }
    }
    ++requests;
    if (truncateResponse) *outputBytes-=sizeof(unsigned int);
    return KERN_SUCCESS;
}

static int testClear(void) {
    @autoreleasepool {
        requests=0;
        expectedSelector=IGGT_FILL32_SELECTOR;
        truncateResponse=NO;
        id<MTLDevice> device=(id<MTLDevice>)[NSObject new];
        id<MTLCommandQueue> queue=IGGTNewQueue(device,1,IGGT_METAL_OFFSCREEN_CLEAR);
        MTLTextureDescriptor *descriptor=[MTLTextureDescriptor
            texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:5 height:3 mipmapped:NO];
        descriptor.storageMode=MTLStorageModeShared;
        descriptor.usage=MTLTextureUsageRenderTarget;
        id<MTLTexture> texture=IGGTNewClearTexture(device,descriptor);
        if (!queue || !texture || texture.width!=5 || texture.height!=3 || texture.device!=device) return 1;
        descriptor.width=IGGT_FULL_MAX_WIDTH+1;
        if (IGGTNewClearTexture(device,descriptor)) return 2;

        MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
        pass.colorAttachments[0].texture=texture;
        pass.colorAttachments[0].loadAction=MTLLoadActionClear;
        pass.colorAttachments[0].storeAction=MTLStoreActionStore;
        pass.colorAttachments[0].clearColor=MTLClearColorMake(1.0,0.25,0.0,0.5);

        id<MTLCommandBuffer> command=[queue commandBuffer];
        id<MTLRenderCommandEncoder> encoder=[command renderCommandEncoderWithDescriptor:pass];
        if (!encoder || encoder.device!=device) return 3;
        [encoder endEncoding];
        pass.colorAttachments[0].clearColor=MTLClearColorMake(0,0,0,0);
        [command commit];
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusCompleted || requests!=1) return 4;

        unsigned char readback[2][13];
        const unsigned char expected[]={0,64,255,128};
        memset(readback,0x5a,sizeof(readback));
        [texture getBytes:readback bytesPerRow:13 fromRegion:MTLRegionMake2D(1,1,2,2) mipmapLevel:0];
        for (NSUInteger row=0; row<2; ++row) {
            if (memcmp(readback[row],expected,4) || memcmp(readback[row]+4,expected,4)) return 5;
            for (NSUInteger byte=8; byte<13; ++byte) if (readback[row][byte]!=0x5a) return 6;
        }

        command=[queue commandBuffer];
        pass.colorAttachments[1].texture=texture;
        if ([command renderCommandEncoderWithDescriptor:pass]) return 7;
        [command commit];
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusError || requests!=1) return 8;

        command=[queue commandBuffer];
        pass.colorAttachments[1].texture=nil;
        encoder=[command renderCommandEncoderWithDescriptor:pass];
        [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [encoder endEncoding];
        [command commit];
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusError || requests!=1) return 9;

        command=[queue commandBuffer];
        truncateResponse=YES;
        pass.colorAttachments[0].clearColor=MTLClearColorMake(1.0,0.25,0.0,0.5);
        encoder=[command renderCommandEncoderWithDescriptor:pass];
        [encoder endEncoding];
        [command commit];
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusError || command.error.code!=kIOReturnUnderrun || requests!=2) return 10;
        unsigned char pixel[4]={};
        [texture getBytes:pixel bytesPerRow:4 fromRegion:MTLRegionMake2D(0,0,1,1) mipmapLevel:0];
        if (memcmp(pixel,expected,4)) return 11;
    }
    return 0;
}

static int testTriangle(void) {
    @autoreleasepool {
        requests=0;
        expectedSelector=IGGT_COPY32_SELECTOR;
        truncateResponse=NO;
        id<MTLDevice> device=(id<MTLDevice>)[NSObject new];
        id<MTLCommandQueue> queue=IGGTNewQueue(device,1,IGGT_METAL_OFFSCREEN_CLEAR);
        MTLTextureDescriptor *textureDescriptor=[MTLTextureDescriptor
            texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:5 height:3 mipmapped:NO];
        textureDescriptor.storageMode=MTLStorageModeShared;
        textureDescriptor.usage=MTLTextureUsageRenderTarget;
        id<MTLTexture> texture=IGGTNewClearTexture(device,textureDescriptor);
        IGGTTriangleVertex vertices[3]={
            {{-1.0f,-1.0f},{1.0f,0.0f,0.0f,1.0f}},
            {{ 1.0f,-1.0f},{0.0f,1.0f,0.0f,1.0f}},
            {{-1.0f, 1.0f},{0.0f,0.0f,1.0f,1.0f}}};
        id<MTLBuffer> vertexBuffer=IGGTNewBuffer(device,sizeof(vertices),MTLResourceStorageModeShared);
        memcpy(vertexBuffer.contents,vertices,sizeof(vertices));
        id<MTLLibrary> library=IGGTNewLibrary(device,IGGT_METAL_TRIANGLE_SOURCE,nil,
                                                IGGT_METAL_OFFSCREEN_TRIANGLE,NULL);
        MTLRenderPipelineDescriptor *pipelineDescriptor=[MTLRenderPipelineDescriptor new];
        pipelineDescriptor.vertexFunction=[library newFunctionWithName:@"iggt_triangle_vertex_main"];
        pipelineDescriptor.fragmentFunction=[library newFunctionWithName:@"iggt_triangle_fragment_main"];
        pipelineDescriptor.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        NSError *triangleError=nil;
        id<MTLRenderPipelineState> pipeline=IGGTNewTrianglePipeline(device,pipelineDescriptor,&triangleError);
        if (!queue || !texture || !vertexBuffer || !library || !pipeline) return 1;

        MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
        pass.colorAttachments[0].texture=texture;
        pass.colorAttachments[0].loadAction=MTLLoadActionClear;
        pass.colorAttachments[0].storeAction=MTLStoreActionStore;
        pass.colorAttachments[0].clearColor=MTLClearColorMake(0.0,0.0,0.0,1.0);
        id<MTLCommandBuffer> command=[queue commandBuffer];
        id<MTLRenderCommandEncoder> encoder=[command renderCommandEncoderWithDescriptor:pass];
        [encoder setRenderPipelineState:pipeline];
        [encoder setVertexBuffer:vertexBuffer offset:0 atIndex:0];
        [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [encoder endEncoding];
        [command commit];
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusCompleted || requests!=1) return 2;

        unsigned char pixels[3][24];
        memset(pixels,0x5a,sizeof(pixels));
        [texture getBytes:pixels bytesPerRow:24 fromRegion:MTLRegionMake2D(0,0,5,3) mipmapLevel:0];
        NSUInteger colored=0;
        for (NSUInteger row=0; row<3; ++row) {
            for (NSUInteger column=0; column<5; ++column) {
                const unsigned char *pixel=pixels[row]+column*4;
                if (pixel[3]!=255) return 3;
                if (pixel[0]!=0 || pixel[1]!=0 || pixel[2]!=0) ++colored;
            }
            for (NSUInteger byte=20; byte<24; ++byte) if (pixels[row][byte]!=0x5a) return 4;
        }
        if (colored<3 || colored>10) return 5;

        command=[queue commandBuffer];
        encoder=[command renderCommandEncoderWithDescriptor:pass];
        [encoder endEncoding];
        [encoder setRenderPipelineState:pipeline];
        [command commit];
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusError || requests!=1) return 6;
    }
    return 0;
}

static int testRcsTriangle(void) {
    @autoreleasepool {
        requests=0;
        expectedSelector=IGGT_TRIANGLE_DRAW_SELECTOR;
        truncateResponse=NO;
        id<MTLDevice> device=(id<MTLDevice>)[NSObject new];
        id<MTLCommandQueue> queue=IGGTNewQueue(device,1,IGGT_METAL_OFFSCREEN_CLEAR|IGGT_METAL_RCS_TRIANGLE);
        MTLTextureDescriptor *textureDescriptor=[MTLTextureDescriptor
            texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:5 height:3 mipmapped:NO];
        textureDescriptor.storageMode=MTLStorageModeShared;
        textureDescriptor.usage=MTLTextureUsageRenderTarget;
        id<MTLTexture> texture=IGGTNewClearTexture(device,textureDescriptor);
        IGGTTriangleVertex vertices[3]={
            {{-1.0f,-1.0f},{1.0f,0.0f,0.0f,1.0f}},
            {{ 1.0f,-1.0f},{0.0f,1.0f,0.0f,1.0f}},
            {{-1.0f, 0.5f},{0.0f,0.0f,1.0f,1.0f}}};
        id<MTLBuffer> vertexBuffer=IGGTNewBuffer(device,sizeof(vertices),MTLResourceStorageModeShared);
        memcpy(vertexBuffer.contents,vertices,sizeof(vertices));
        id<MTLLibrary> library=IGGTNewLibrary(device,IGGT_METAL_TRIANGLE_SOURCE,nil,
                                                IGGT_METAL_OFFSCREEN_TRIANGLE,NULL);
        MTLRenderPipelineDescriptor *pipelineDescriptor=[MTLRenderPipelineDescriptor new];
        pipelineDescriptor.vertexFunction=[library newFunctionWithName:@"iggt_triangle_vertex_main"];
        pipelineDescriptor.fragmentFunction=[library newFunctionWithName:@"iggt_triangle_fragment_main"];
        pipelineDescriptor.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        NSError *triangleError=nil;
        id<MTLRenderPipelineState> pipeline=IGGTNewTrianglePipeline(device,pipelineDescriptor,&triangleError);
        if (!queue || !texture || !vertexBuffer || !library || !pipeline) return 1;

        MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
        pass.colorAttachments[0].texture=texture;
        pass.colorAttachments[0].loadAction=MTLLoadActionClear;
        pass.colorAttachments[0].storeAction=MTLStoreActionStore;
        pass.colorAttachments[0].clearColor=MTLClearColorMake(0.0,0.0,0.0,1.0);
        id<MTLCommandBuffer> command=[queue commandBuffer];
        id<MTLRenderCommandEncoder> encoder=[command renderCommandEncoderWithDescriptor:pass];
        [encoder setRenderPipelineState:pipeline];
        [encoder setVertexBuffer:vertexBuffer offset:0 atIndex:0];
        [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [encoder endEncoding];
        [command commit];
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusCompleted || requests!=1) return 2;

        unsigned char pixels[3][24];
        memset(pixels,0x5a,sizeof(pixels));
        [texture getBytes:pixels bytesPerRow:24 fromRegion:MTLRegionMake2D(0,0,5,3) mipmapLevel:0];
        for (NSUInteger row=0; row<3; ++row) {
            for (NSUInteger col=0; col<5; ++col) {
                uint32_t actual=0;
                memcpy(&actual,pixels[row]+col*4,4);
                const uint32_t expected=0xFF112200u | (uint32_t)(row*5+col);
                if (actual!=expected) return 3;
            }
            for (NSUInteger byte=20; byte<24; ++byte) if (pixels[row][byte]!=0x5a) return 4;
        }

        // Truncated response must fail cleanly without overwriting texture.
        truncateResponse=YES;
        command=[queue commandBuffer];
        encoder=[command renderCommandEncoderWithDescriptor:pass];
        [encoder setRenderPipelineState:pipeline];
        [encoder setVertexBuffer:vertexBuffer offset:0 atIndex:0];
        [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [encoder endEncoding];
        [command commit];
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusError || command.error.code!=kIOReturnUnderrun || requests!=2)
            return 5;

        // Oversized texture (> 32 wide) must be refused before invoking selector.
        truncateResponse=NO;
        MTLTextureDescriptor *bigDesc=[MTLTextureDescriptor
            texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:33 height:3 mipmapped:NO];
        bigDesc.storageMode=MTLStorageModeShared;
        bigDesc.usage=MTLTextureUsageRenderTarget;
        id<MTLTexture> bigTex=IGGTNewClearTexture(device,bigDesc);
        pass.colorAttachments[0].texture=bigTex;
        command=[queue commandBuffer];
        encoder=[command renderCommandEncoderWithDescriptor:pass];
        [encoder setRenderPipelineState:pipeline];
        [encoder setVertexBuffer:vertexBuffer offset:0 atIndex:0];
        [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [encoder endEncoding];
        [command commit];
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusError || requests!=2) return 6;
    }
    return 0;
}

static int testDispatch(uint32_t selector, unsigned capabilities) {
    @autoreleasepool {
        id<MTLDevice> device=(id<MTLDevice>)[NSObject new];
        expectedSelector=selector;
        const BOOL absolute=selector==IGGT_COMPUTE_ABS_LANES_SELECTOR;
        requests=0;
        truncateResponse=NO;
        id<MTLCommandQueue> queue=IGGTNewQueue(device,1,capabilities);
        NSError *error=nil;
        if (!(capabilities&IGGT_METAL_ABSOLUTE) &&
            (IGGTNewLibrary(device,IGGT_METAL_ABS_SOURCE,nil,capabilities,&error) || !error)) return 6;
        id<MTLLibrary> library=IGGTNewLibrary(device,absolute ? IGGT_METAL_ABS_SOURCE : IGGT_METAL_SQUARE_SOURCE,
                                            nil,capabilities,NULL);
        id<MTLComputePipelineState> pipeline=IGGTNewPipeline(device,
            [library newFunctionWithName:absolute ? @"iggt_abs" : @"iggt_square"],NULL);
        id<MTLBuffer> input=IGGTNewBuffer(device,18*sizeof(int),MTLResourceStorageModeShared);
        id<MTLBuffer> output=IGGTNewBuffer(device,20*sizeof(unsigned int),MTLResourceStorageModeShared);
        if (!queue || !pipeline || !input || !output) return 1;
        int *inputs=input.contents;
        unsigned int *outputs=output.contents;
        for (int i=0; i<17; ++i) inputs[i+1]=i-8;
        for (int i=0; i<20; ++i) outputs[i]=0xffffffffu;

        id<MTLCommandBuffer> command=[queue commandBuffer];
        if (command.device!=device || command.commandQueue!=queue || !command.retainedReferences) return 7;
        __block unsigned callbacks=0;
        [command addScheduledHandler:^(id<MTLCommandBuffer> buffer) {
            if (buffer==command && buffer.status==MTLCommandBufferStatusScheduled) callbacks=1;
        }];
        [command addCompletedHandler:^(id<MTLCommandBuffer> buffer) {
            if (buffer==command && buffer.status==MTLCommandBufferStatusCompleted && callbacks==1)
                callbacks=2;
        }];
        id<MTLComputeCommandEncoder> encoder=[command computeCommandEncoder];
        if (encoder.device!=device) return 8;
        [encoder setComputePipelineState:pipeline];
        const id<MTLBuffer> buffers[]={input,output};
        const NSUInteger offsets[]={sizeof(int),2*sizeof(unsigned int)};
        [encoder setBuffers:buffers offsets:offsets withRange:NSMakeRange(0,2)];
        [encoder dispatchThreads:MTLSizeMake(17,1,1) threadsPerThreadgroup:MTLSizeMake(IGGT_METAL_THREADGROUP_WIDTH,1,1)];
        [encoder endEncoding];
        [command commit];
        [command commit];
        [command waitUntilScheduled];
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusCompleted || requests!=1 || callbacks!=2) return 2;
        for (int i=0; i<17; ++i) {
            const int value=i-8;
            if (outputs[i+2]!=(unsigned int)(absolute ? (value<0 ? -value : value) : value*value)) return 3;
        }
        if (outputs[0]!=0xffffffffu || outputs[1]!=0xffffffffu || outputs[19]!=0xffffffffu) return 4;

        command=[queue commandBuffer];
        encoder=[command computeCommandEncoder];
        [encoder setComputePipelineState:pipeline];
        [encoder setBuffer:input offset:sizeof(int) atIndex:0];
        [encoder setBuffer:output offset:2*sizeof(unsigned int) atIndex:1];
        [encoder dispatchThreadgroups:MTLSizeMake(2,1,1) threadsPerThreadgroup:MTLSizeMake(IGGT_METAL_THREADGROUP_WIDTH,1,1)];
        [encoder endEncoding];
        __block BOOL receivedError=NO;
        [command addCompletedHandler:^(id<MTLCommandBuffer> buffer) {
            receivedError=buffer.status==MTLCommandBufferStatusError && buffer.error!=nil;
        }];
        [command commit];
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusError || !receivedError || requests!=1) return 5;
        command=[queue commandBuffer];
        if ([command renderCommandEncoderWithDescriptor:[MTLRenderPassDescriptor new]]) return 9;
        [command commit];
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusError || !command.error || requests!=1) return 10;

        truncateResponse=YES;
        for (int i=0; i<20; ++i) outputs[i]=0xffffffffu;
        command=[queue commandBuffer];
        encoder=[command computeCommandEncoder];
        [encoder setComputePipelineState:pipeline];
        [encoder setBuffers:buffers offsets:offsets withRange:NSMakeRange(0,2)];
        [encoder dispatchThreads:MTLSizeMake(17,1,1) threadsPerThreadgroup:MTLSizeMake(IGGT_METAL_THREADGROUP_WIDTH,1,1)];
        [encoder endEncoding];
        [command commit];
        [command waitUntilCompleted];
        if (command.status!=MTLCommandBufferStatusError || command.error.code!=kIOReturnUnderrun || requests!=2)
            return 11;
        for (int i=0; i<20; ++i) if (outputs[i]!=0xffffffffu) return 12;

        // Inline compute setBytes:length:atIndex:0 + didModifyRange: test.
        if (selector==IGGT_COMPUTE_ABS_LANES_SELECTOR) {
            truncateResponse=NO;
            int inlineIn[17];
            for (int i=0; i<17; ++i) inlineIn[i]=i-8;
            memset(outputs,0xff,20*sizeof(unsigned int));
            [output didModifyRange:NSMakeRange(0,20*sizeof(unsigned int))];
            command=[queue commandBuffer];
            encoder=[command computeCommandEncoder];
            [encoder setComputePipelineState:pipeline];
            [encoder setBytes:inlineIn length:sizeof(inlineIn) atIndex:0];
            [encoder setBuffer:output offset:0 atIndex:1];
            [encoder dispatchThreads:MTLSizeMake(17,1,1) threadsPerThreadgroup:MTLSizeMake(IGGT_METAL_THREADGROUP_WIDTH,1,1)];
            [encoder endEncoding];
            [command commit];
            [command waitUntilCompleted];
            if (command.status!=MTLCommandBufferStatusCompleted || requests!=3) return 13;
            for (int i=0; i<17; ++i) {
                const int v=i-8;
                if (outputs[i]!=(unsigned int)(v<0 ? -v : v)) return 14;
            }
        }
    }
    return 0;
}

static int testRcs3dRenderPass(void) {
    @autoreleasepool {
        requests=0;
        expectedSelector=IGGT_RENDER_PASS_SELECTOR;
        truncateResponse=NO;
        id<MTLDevice> device=(id<MTLDevice>)[NSObject new];
        const unsigned caps=IGGT_METAL_OFFSCREEN_CLEAR|IGGT_METAL_OFFSCREEN_TRIANGLE|
                            IGGT_METAL_RCS_TRIANGLE|IGGT_METAL_RCS_RENDER_PASS;
        id<MTLCommandQueue> queue=IGGTNewQueue(device,1,caps);

        // Color target (16x12), Depth32Float target (16x12), and 2x2 sampled texture.
        MTLTextureDescriptor *colorDesc=[MTLTextureDescriptor
            texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:16 height:12 mipmapped:NO];
        colorDesc.storageMode=MTLStorageModeShared;
        colorDesc.usage=MTLTextureUsageRenderTarget;
        id<MTLTexture> colorTex=IGGTNewClearTexture(device,colorDesc);

        MTLTextureDescriptor *depthDesc=[MTLTextureDescriptor
            texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float width:16 height:12 mipmapped:NO];
        depthDesc.storageMode=MTLStorageModeShared;
        depthDesc.usage=MTLTextureUsageRenderTarget;
        id<MTLTexture> depthTex=IGGTNewClearTexture(device,depthDesc);

        MTLTextureDescriptor *srcTexDesc=[MTLTextureDescriptor
            texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:2 height:2 mipmapped:NO];
        srcTexDesc.storageMode=MTLStorageModeShared;
        srcTexDesc.usage=MTLTextureUsageShaderRead;
        id<MTLTexture> srcTex=IGGTNewClearTexture(device,srcTexDesc);
        const uint32_t texPixels[4]={0xFFFF0000u, 0xFF0000FFu, 0xFFFFFFFFu, 0xFF00FF00u};
        [srcTex replaceRegion:MTLRegionMake2D(0,0,2,2) mipmapLevel:0 withBytes:texPixels bytesPerRow:8];

        MTLDepthStencilDescriptor *dsDesc=[MTLDepthStencilDescriptor new];
        dsDesc.depthCompareFunction=MTLCompareFunctionLess;
        dsDesc.depthWriteEnabled=YES;
        id<MTLDepthStencilState> dsState=IGGTNewDepthStencilState(device,dsDesc);

        MTLSamplerDescriptor *sampDesc=[MTLSamplerDescriptor new];
        sampDesc.minFilter=MTLSamplerMinMagFilterLinear;
        sampDesc.magFilter=MTLSamplerMinMagFilterLinear;
        sampDesc.sAddressMode=MTLSamplerAddressModeClampToEdge;
        sampDesc.tAddressMode=MTLSamplerAddressModeClampToEdge;
        id<MTLSamplerState> sampler=IGGTNewSamplerState(device,sampDesc);

        NSError *err=nil;
        id<MTLLibrary> lib=IGGTNewLibrary(device,IGGT_METAL_RENDER_3D_SOURCE,nil,caps,&err);
        if (!queue || !colorTex || !depthTex || !srcTex || !dsState || !sampler || !lib) return 1;

        id<MTLFunction> vs=[lib newFunctionWithName:@"iggt_render3d_vertex_main"];
        id<MTLFunction> fsColor=[lib newFunctionWithName:@"iggt_render3d_color_fragment_main"];
        id<MTLFunction> fsTex=[lib newFunctionWithName:@"iggt_render3d_texture_fragment_main"];

        // Pipeline 0: opaque 3D color + depth
        MTLRenderPipelineDescriptor *p0Desc=[MTLRenderPipelineDescriptor new];
        p0Desc.vertexFunction=vs;
        p0Desc.fragmentFunction=fsColor;
        p0Desc.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        p0Desc.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
        id<MTLRenderPipelineState> pColor=IGGTNewTrianglePipeline(device,p0Desc,&err);

        // Pipeline 1: alpha-blended 3D color + depth
        p0Desc.colorAttachments[0].blendingEnabled=YES;
        p0Desc.colorAttachments[0].sourceRGBBlendFactor=MTLBlendFactorSourceAlpha;
        p0Desc.colorAttachments[0].destinationRGBBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
        p0Desc.colorAttachments[0].rgbBlendOperation=MTLBlendOperationAdd;
        p0Desc.colorAttachments[0].sourceAlphaBlendFactor=MTLBlendFactorOne;
        p0Desc.colorAttachments[0].destinationAlphaBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
        p0Desc.colorAttachments[0].alphaBlendOperation=MTLBlendOperationAdd;
        id<MTLRenderPipelineState> pBlend=IGGTNewTrianglePipeline(device,p0Desc,&err);

        // Pipeline 2: 2D textured + depth
        MTLRenderPipelineDescriptor *p2Desc=[MTLRenderPipelineDescriptor new];
        p2Desc.vertexFunction=vs;
        p2Desc.fragmentFunction=fsTex;
        p2Desc.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        p2Desc.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
        id<MTLRenderPipelineState> pTex=IGGTNewTrianglePipeline(device,p2Desc,&err);
        if (!pColor || !pBlend || !pTex) return 2;

        // 10 vertices total (3 + 3 + 4 strip)
        IGGTRenderVertex3D verts[10]={
            {{-0.8f,-0.8f,0.5f,1.0f},{1,0,0,1}}, {{0.8f,-0.8f,0.5f,1.0f},{0,1,0,1}}, {{0,0.8f,0.5f,1.0f},{0,0,1,1}},
            {{-0.5f,-0.5f,0.2f,1.0f},{1,1,0,0.5f}}, {{0.5f,-0.5f,0.2f,1.0f},{1,1,0,0.5f}}, {{0,0.5f,0.2f,1.0f},{1,1,0,0.5f}},
            {{-1,-1,0.8f,1},{0,1,0,1}}, {{1,-1,0.8f,1},{1,1,0,1}}, {{-1,1,0.8f,1},{0,0,0,1}}, {{1,1,0.8f,1},{1,0,0,1}},
        };
        id<MTLBuffer> vbuf=IGGTNewBufferWithLimit(device,sizeof(verts),4096,MTLResourceStorageModeShared);
        memcpy(vbuf.contents,verts,sizeof(verts));
        IGGTRenderUniforms3D mvp={{0.5f,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}};

        // Pass 1: 3 draws (Clear + Depth + MVP + Blend + Scissor + CustomVP + Textured TriStrip)
        MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
        pass.colorAttachments[0].texture=colorTex;
        pass.colorAttachments[0].loadAction=MTLLoadActionClear;
        pass.colorAttachments[0].storeAction=MTLStoreActionStore;
        pass.colorAttachments[0].clearColor=MTLClearColorMake(0x10/255.0,0x20/255.0,0x30/255.0,1.0);
        pass.depthAttachment.texture=depthTex;
        pass.depthAttachment.loadAction=MTLLoadActionClear;
        pass.depthAttachment.storeAction=MTLStoreActionDontCare;
        pass.depthAttachment.clearDepth=1.0;

        id<MTLCommandBuffer> cmd=[queue commandBuffer];
        id<MTLRenderCommandEncoder> enc=[cmd renderCommandEncoderWithDescriptor:pass];
        [enc setRenderPipelineState:pColor];
        [enc setDepthStencilState:dsState];
        [enc setVertexBuffer:vbuf offset:0 atIndex:0];
        [enc setVertexBytes:&mvp length:sizeof(mvp) atIndex:1];
        [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];

        [enc setRenderPipelineState:pBlend];
        [enc setCullMode:MTLCullModeBack];
        [enc setFrontFacingWinding:MTLWindingCounterClockwise];
        MTLViewport vp={2.0, 1.0, 10.0, 8.0, 0.0, 1.0};
        [enc setViewport:vp];
        MTLScissorRect sc={2, 1, 10, 8};
        [enc setScissorRect:sc];
        [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:3 vertexCount:3];

        [enc setRenderPipelineState:pTex];
        [enc setFragmentTexture:srcTex atIndex:0];
        [enc setFragmentSamplerState:sampler atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:6 vertexCount:4];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusCompleted || requests!=1) return 3;

        uint32_t readback[16*12]={};
        [colorTex getBytes:readback bytesPerRow:16*4 fromRegion:MTLRegionMake2D(0,0,16,12) mipmapLevel:0];
        if (readback[0]!=0xFF334400u || readback[191]!=(0xFF334400u|191u)) return 4;

        // Pass 2: LoadActionLoad + inline setVertexBytes + iggt-release label
        MTLRenderPassDescriptor *pass2=[MTLRenderPassDescriptor renderPassDescriptor];
        pass2.colorAttachments[0].texture=colorTex;
        pass2.colorAttachments[0].loadAction=MTLLoadActionLoad;
        pass2.colorAttachments[0].storeAction=MTLStoreActionStore;
        MTLRenderPipelineDescriptor *pNoDepth=[MTLRenderPipelineDescriptor new];
        pNoDepth.vertexFunction=vs;
        pNoDepth.fragmentFunction=fsColor;
        pNoDepth.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        id<MTLRenderPipelineState> pOverlay=IGGTNewTrianglePipeline(device,pNoDepth,&err);
        if (!pOverlay) return 5;

        cmd=[queue commandBuffer];
        cmd.label=@"iggt-release";
        enc=[cmd renderCommandEncoderWithDescriptor:pass2];
        [enc setRenderPipelineState:pOverlay];
        [enc setVertexBytes:verts length:3*sizeof(IGGTRenderVertex3D) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusCompleted || requests!=2) return 6;
        [colorTex getBytes:readback bytesPerRow:16*4 fromRegion:MTLRegionMake2D(0,0,16,12) mipmapLevel:0];
        if (readback[0]!=0xFF556600u) return 7;

        // Negative control: scissor exceeding target must fail without calling selector.
        cmd=[queue commandBuffer];
        enc=[cmd renderCommandEncoderWithDescriptor:pass2];
        [enc setRenderPipelineState:pOverlay];
        [enc setVertexBytes:verts length:3*sizeof(IGGTRenderVertex3D) atIndex:0];
        MTLScissorRect badSc={10, 0, 8, 4};
        [enc setScissorRect:badSc];
        [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusError || requests!=2) return 8;

        // Indexed UInt16 draw + wireframe + depthClamp + depthBias + colorWriteMask + OOB index & instanceCount controls.
        const uint16_t goodIdx[3]={2, 1, 0};
        const uint16_t badIdx[3]={0, 1, 9};
        id<MTLBuffer> ibGood=IGGTNewBufferWithLimit(device,sizeof(goodIdx),4096,MTLResourceStorageModeShared);
        id<MTLBuffer> ibBad=IGGTNewBufferWithLimit(device,sizeof(badIdx),4096,MTLResourceStorageModeShared);
        memcpy(ibGood.contents,goodIdx,sizeof(goodIdx));
        memcpy(ibBad.contents,badIdx,sizeof(badIdx));
        pNoDepth.colorAttachments[0].writeMask=MTLColorWriteMaskRed|MTLColorWriteMaskAlpha;
        id<MTLRenderPipelineState> pMasked=IGGTNewTrianglePipeline(device,pNoDepth,&err);
        if (!pMasked) return 9;
        cmd=[queue commandBuffer];
        cmd.label=@"iggt-release";
        enc=[cmd renderCommandEncoderWithDescriptor:pass2];
        [enc setRenderPipelineState:pMasked];
        [enc setTriangleFillMode:MTLTriangleFillModeLines];
        [enc setDepthClipMode:MTLDepthClipModeClamp];
        [enc setDepthBias:2.0f slopeScale:1.0f clamp:0.5f];
        [enc setVertexBytes:verts length:3*sizeof(IGGTRenderVertex3D) atIndex:0];
        [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:3 indexType:MTLIndexTypeUInt16
                       indexBuffer:ibGood indexBufferOffset:0 instanceCount:1];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusCompleted || requests!=3) return 10;

        cmd=[queue commandBuffer];
        enc=[cmd renderCommandEncoderWithDescriptor:pass2];
        [enc setRenderPipelineState:pOverlay];
        [enc setVertexBytes:verts length:3*sizeof(IGGTRenderVertex3D) atIndex:0];
        [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:3 indexType:MTLIndexTypeUInt16
                       indexBuffer:ibBad indexBufferOffset:0];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusError || requests!=3) return 11;

        cmd=[queue commandBuffer];
        enc=[cmd renderCommandEncoderWithDescriptor:pass2];
        [enc setRenderPipelineState:pOverlay];
        [enc setVertexBytes:verts length:3*sizeof(IGGTRenderVertex3D) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3 instanceCount:2];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusError || requests!=3) return 12;

        // MTLVertexDescriptor compact 20-byte Float3+Float2 interleaved vertex test + invalid format rejection.
        MTLVertexDescriptor *vd=[MTLVertexDescriptor vertexDescriptor];
        vd.attributes[0].format=MTLVertexFormatFloat3;
        vd.attributes[0].offset=0;
        vd.attributes[0].bufferIndex=0;
        vd.attributes[1].format=MTLVertexFormatFloat2;
        vd.attributes[1].offset=12;
        vd.attributes[1].bufferIndex=0;
        vd.layouts[0].stride=20;
        vd.layouts[0].stepFunction=MTLVertexStepFunctionPerVertex;
        vd.layouts[0].stepRate=1;
        MTLRenderPipelineDescriptor *pVdDesc=[MTLRenderPipelineDescriptor new];
        pVdDesc.vertexFunction=vs;
        pVdDesc.fragmentFunction=fsColor;
        pVdDesc.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        pVdDesc.vertexDescriptor=vd;
        id<MTLRenderPipelineState> pVd=IGGTNewTrianglePipeline(device,pVdDesc,&err);
        if (!pVd) return 13;

        // Unsupported UChar4 attribute format must be rejected cleanly with NSError.
        vd.attributes[1].format=MTLVertexFormatUChar4;
        pVdDesc.vertexDescriptor=vd;
        err=nil;
        if (IGGTNewTrianglePipeline(device,pVdDesc,&err) || !err) return 14;

        const float compactVerts[3][5]={
            {-1.0f, -1.0f, 0.5f, 0.25f, 0.75f},
            { 1.0f, -1.0f, 0.5f, 1.00f, 0.75f},
            { 0.0f,  1.0f, 0.5f, 0.50f, 0.00f},
        };
        cmd=[queue commandBuffer];
        enc=[cmd renderCommandEncoderWithDescriptor:pass2];
        [enc setRenderPipelineState:pVd];
        [enc setVertexBytes:compactVerts length:sizeof(compactVerts) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusCompleted || requests!=4) return 15;
    }
    return 0;
}

static int testBlitEncoder(void) {
    @autoreleasepool {
        id<MTLDevice> device=(id<MTLDevice>)[NSObject new];
        id<MTLCommandQueue> queue=IGGTNewQueue(device,1,IGGT_METAL_OFFSCREEN_CLEAR|IGGT_METAL_RCS_RENDER_PASS);
        id<MTLBuffer> src=IGGTNewBuffer(device,64,MTLResourceStorageModeShared);
        id<MTLBuffer> dst=IGGTNewBuffer(device,64,MTLResourceStorageModeShared);
        if (!queue || !src || !dst) return 1;
        memset(src.contents,0xA5,64);
        memset(dst.contents,0x00,64);

        id<MTLCommandBuffer> cmd=[queue commandBuffer];
        id<MTLBlitCommandEncoder> blit=[cmd blitCommandEncoder];
        [blit fillBuffer:src range:NSMakeRange(16,16) value:0x3C];
        [blit copyFromBuffer:src sourceOffset:8 toBuffer:dst destinationOffset:4 size:24];
        [blit synchronizeResource:dst];
        [blit endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusCompleted) return 2;
        const uint8_t *out=dst.contents;
        for (int i=0; i<4; ++i) if (out[i]!=0x00) return 3;
        for (int i=4; i<12; ++i) if (out[i]!=0xA5) return 4;
        for (int i=12; i<28; ++i) if (out[i]!=0x3C) return 5;
        for (int i=28; i<64; ++i) if (out[i]!=0x00) return 6;

        // Texture-to-texture blit copy + OOB negative control.
        MTLTextureDescriptor *td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                                                                    width:2 height:2 mipmapped:NO];
        td.storageMode=MTLStorageModeShared;
        td.usage=MTLTextureUsageShaderRead;
        id<MTLTexture> t0=IGGTNewClearTexture(device,td);
        id<MTLTexture> t1=IGGTNewClearTexture(device,td);
        const uint32_t px[4]={0xFF112233u, 0xFF445566u, 0xFF778899u, 0xFFAABBCCu};
        [t0 replaceRegion:MTLRegionMake2D(0,0,2,2) mipmapLevel:0 withBytes:px bytesPerRow:8];
        cmd=[queue commandBuffer];
        blit=[cmd blitCommandEncoder];
        [blit copyFromTexture:t0 sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
                   sourceSize:MTLSizeMake(2,2,1) toTexture:t1 destinationSlice:0 destinationLevel:0
            destinationOrigin:MTLOriginMake(0,0,0)];
        [blit endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusCompleted) return 7;
        uint32_t got[4]={};
        [t1 getBytes:got bytesPerRow:8 fromRegion:MTLRegionMake2D(0,0,2,2) mipmapLevel:0];
        if (memcmp(got,px,sizeof(px))!=0) return 8;

        // Negative control: OOB buffer copy must reject command buffer.
        cmd=[queue commandBuffer];
        blit=[cmd blitCommandEncoder];
        [blit copyFromBuffer:src sourceOffset:60 toBuffer:dst destinationOffset:0 size:8];
        [blit endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusError) return 9;

        // MTLPixelFormatRGBA8Unorm swizzle verification (replaceRegion RGBA8 -> internal BGRA8 -> getBytes RGBA8).
        MTLTextureDescriptor *rgbaDesc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                                          width:2 height:2 mipmapped:NO];
        rgbaDesc.storageMode=MTLStorageModeShared;
        rgbaDesc.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
        id<MTLTexture> rgbaTex=IGGTNewClearTexture(device,rgbaDesc);
        if (!rgbaTex || rgbaTex.pixelFormat!=MTLPixelFormatRGBA8Unorm) return 10;
        const uint8_t rgbaIn[16]={255,0,0,255, 0,255,0,255, 0,0,255,255, 16,32,48,128};
        [rgbaTex replaceRegion:MTLRegionMake2D(0,0,2,2) mipmapLevel:0 withBytes:rgbaIn bytesPerRow:8];
        uint8_t rgbaOut[16]={};
        [rgbaTex getBytes:rgbaOut bytesPerRow:8 fromRegion:MTLRegionMake2D(0,0,2,2) mipmapLevel:0];
        if (memcmp(rgbaIn,rgbaOut,16)!=0) return 11;
    }
    return 0;
}

static int testHighResAndLivePresent(void) {
    @autoreleasepool {
        requests=0;
        truncateResponse=NO;
        id<MTLDevice> device=(id<MTLDevice>)[NSObject new];
        const unsigned caps=IGGT_METAL_OFFSCREEN_CLEAR|IGGT_METAL_OFFSCREEN_TRIANGLE|
                            IGGT_METAL_RCS_TRIANGLE|IGGT_METAL_RCS_RENDER_PASS|
                            IGGT_METAL_RCS_HIGHRES|IGGT_METAL_RCS_LIVE_PRESENT;
        id<MTLCommandQueue> queue=IGGTNewQueue(device,1,caps);
        MTLTextureDescriptor *cDesc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:256 height:256 mipmapped:NO];
        cDesc.storageMode=MTLStorageModeShared; cDesc.usage=MTLTextureUsageRenderTarget;
        id<MTLTexture> colorTex=IGGTNewClearTexture(device,cDesc);
        MTLTextureDescriptor *dDesc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float width:256 height:256 mipmapped:NO];
        dDesc.storageMode=MTLStorageModeShared; dDesc.usage=MTLTextureUsageRenderTarget;
        id<MTLTexture> depthTex=IGGTNewClearTexture(device,dDesc);
        MTLTextureDescriptor *tDesc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:64 height:64 mipmapped:NO];
        tDesc.storageMode=MTLStorageModeShared; tDesc.usage=MTLTextureUsageShaderRead;
        id<MTLTexture> tex64=IGGTNewClearTexture(device,tDesc);
        uint32_t px64[64*64];
        for (int i=0; i<64*64; ++i) px64[i]=0xFFFFC828u;
        [tex64 replaceRegion:MTLRegionMake2D(0,0,64,64) mipmapLevel:0 withBytes:px64 bytesPerRow:64*4];

        id<MTLLibrary> lib=IGGTNewLibrary(device,IGGT_METAL_RENDER_3D_SOURCE,nil,caps,NULL);
        MTLRenderPipelineDescriptor *pd=[MTLRenderPipelineDescriptor new];
        pd.vertexFunction=[lib newFunctionWithName:@"iggt_render3d_vertex_main"];
        pd.fragmentFunction=[lib newFunctionWithName:@"iggt_render3d_lit_texture_fragment_main"];
        pd.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        pd.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
        id<MTLRenderPipelineState> pipe=IGGTNewTrianglePipeline(device,pd,NULL);
        if (!queue || !colorTex || !depthTex || !tex64 || !pipe) return 1;

        IGGTRenderVertex3D tri[3]={{{-1,-1,0.5f,1},{0,1,1,1}},{{1,-1,0.5f,1},{1,1,1,1}},{{0,1,0.5f,1},{0.5f,0,1,1}}};
        MTLRenderPassDescriptor *rp=[MTLRenderPassDescriptor renderPassDescriptor];
        rp.colorAttachments[0].texture=colorTex;
        rp.colorAttachments[0].loadAction=MTLLoadActionClear;
        rp.colorAttachments[0].storeAction=MTLStoreActionStore;
        rp.depthAttachment.texture=depthTex;
        rp.depthAttachment.loadAction=MTLLoadActionClear;
        rp.depthAttachment.storeAction=MTLStoreActionDontCare;

        // Pass 1: 256x256 offscreen -> Selector 18 (uploads 64x64 texture)
        expectedSelector=IGGT_HIGHRES_RENDER_SELECTOR;
        id<MTLCommandBuffer> cmd=[queue commandBuffer];
        id<MTLRenderCommandEncoder> enc=[cmd renderCommandEncoderWithDescriptor:rp];
        [enc setRenderPipelineState:pipe];
        [enc setFragmentTexture:tex64 atIndex:0];
        [enc setVertexBytes:tri length:sizeof(tri) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusCompleted || requests!=1) return 2;
        uint32_t corner=0;
        [colorTex getBytes:&corner bytesPerRow:4 fromRegion:MTLRegionMake2D(0,0,1,1) mipmapLevel:0];
        if (corner!=0xFFABCDEFu) return 3;

        // Pass 2: presentDrawable: -> Selector 19 (512x512@(704,284), KEEP_TEXTURE auto-set, iggt-release!)
        expectedSelector=IGGT_HIGHRES_PRESENT_SELECTOR;
        id<MTLDrawable> drawable=IGGTNewLiveDrawable(colorTex,704,284,512,512,YES);
        if (!drawable || IGGTNewLiveDrawable(colorTex,706,284,512,512,YES)!=nil) return 4;
        cmd=[queue commandBuffer];
        cmd.label=@"iggt-release";
        enc=[cmd renderCommandEncoderWithDescriptor:rp];
        [enc setRenderPipelineState:pipe];
        [enc setFragmentTexture:tex64 atIndex:0];
        [enc setVertexBytes:tri length:sizeof(tri) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [enc endEncoding];
        [cmd presentDrawable:drawable];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusCompleted || requests!=2) return 5;
    }
    return 0;
}

static int testFullMetalAndCustomShaders(void) {
    @autoreleasepool {
        requests=0;
        truncateResponse=NO;
        id<MTLDevice> device=(id<MTLDevice>)[NSObject new];
        const unsigned caps=IGGT_METAL_OFFSCREEN_CLEAR|IGGT_METAL_OFFSCREEN_TRIANGLE|
                            IGGT_METAL_RCS_TRIANGLE|IGGT_METAL_RCS_RENDER_PASS|
                            IGGT_METAL_RCS_HIGHRES|IGGT_METAL_RCS_LIVE_PRESENT|
                            IGGT_METAL_RCS_FULL_METAL|IGGT_METAL_RCS_FULL_COMPUTE;
        id<MTLCommandQueue> queue=IGGTNewQueue(device,1,caps);
        if (!queue) return 1;

        NSString *msl=@
            "struct VIn { float4 position; float4 attr0; };\n"
            "struct VOut { float4 position [[position]]; float4 attr0; };\n"
            "struct VU { float4x4 mvp; float4 p0; };\n"
            "struct PU { float4 p0; };\n"
            "vertex VOut custom_vs(VIn in [[stage_in]], constant VU &u [[buffer(1)]]) {\n"
            "    VOut o; o.position = u.mvp * in.position; o.attr0 = in.attr0; return o;\n"
            "}\n"
            "fragment float4 custom_ps(VOut in [[stage_in]], constant PU &u [[buffer(0)]]) {\n"
            "    return float4(in.attr0.rgb * u.p0.x, 1.0);\n"
            "}\n"
            "kernel void custom_cs(device float *a [[buffer(0)]], device float *b [[buffer(1)]],\n"
            "                      constant PU &p [[buffer(2)]], uint gid [[thread_position_in_grid]]) {\n"
            "    b[gid] = a[gid] * p.p0.x + p.p0.y;\n"
            "}\n";
        NSError *err=nil;
        id<MTLLibrary> lib=IGGTNewLibrary(device,msl,nil,caps,&err);
        if (!lib) return 2;

        // 1. Custom 1280x720 HD render with custom compiled VS+PS + IOSurface sync (Selector 20)
        NSDictionary *sp=@{(id)kIOSurfaceWidth:@1280, (id)kIOSurfaceHeight:@720,
                           (id)kIOSurfaceBytesPerElement:@4, (id)kIOSurfaceBytesPerRow:@(1280*4),
                           (id)kIOSurfacePixelFormat:@((uint32_t)'BGRA')};
        IOSurfaceRef surf=IOSurfaceCreate((__bridge CFDictionaryRef)sp);
        MTLTextureDescriptor *hdDesc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:1280 height:720 mipmapped:NO];
        hdDesc.storageMode=MTLStorageModeShared; hdDesc.usage=MTLTextureUsageRenderTarget;
        id<MTLTexture> hdTex=IGGTNewClearTextureWithIOSurface(device,hdDesc,surf,0);
        CFRelease(surf);

        MTLRenderPipelineDescriptor *pd=[MTLRenderPipelineDescriptor new];
        pd.vertexFunction=[lib newFunctionWithName:@"custom_vs"];
        pd.fragmentFunction=[lib newFunctionWithName:@"custom_ps"];
        pd.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        id<MTLRenderPipelineState> rPso=IGGTNewTrianglePipeline(device,pd,&err);
        if (!hdTex || !rPso) return 3;

        IGGTRenderVertex3D tri[3]={{{-1,-1,0,1},{1,0,0,1}},{{1,-1,0,1},{0,1,0,1}},{{0,1,0,1},{0,0,1,1}}};
        float psP[4]={0.5f,0,0,0};
        MTLRenderPassDescriptor *rp=[MTLRenderPassDescriptor renderPassDescriptor];
        rp.colorAttachments[0].texture=hdTex;
        rp.colorAttachments[0].loadAction=MTLLoadActionClear;
        rp.colorAttachments[0].storeAction=MTLStoreActionStore;

        expectedSelector=IGGT_FULL_RENDER_SELECTOR;
        id<MTLCommandBuffer> cmd=[queue commandBuffer];
        id<MTLRenderCommandEncoder> enc=[cmd renderCommandEncoderWithDescriptor:rp];
        [enc setRenderPipelineState:rPso];
        [enc setVertexBytes:tri length:sizeof(tri) atIndex:0];
        [enc setFragmentBytes:psP length:sizeof(psP) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusCompleted || requests!=1) return 4;
        uint32_t px0=0, pxLast=0;
        [hdTex getBytes:&px0 bytesPerRow:4 fromRegion:MTLRegionMake2D(0,0,1,1) mipmapLevel:0];
        [hdTex getBytes:&pxLast bytesPerRow:4 fromRegion:MTLRegionMake2D(1279,719,1,1) mipmapLevel:0];
        if (px0!=0xFF112233u || pxLast!=0xFF445566u) return 5;

        // 2. Unified Custom Compiled Compute Kernel on the SAME queue (Selector 21)!
        id<MTLComputePipelineState> cPso=IGGTNewPipeline(device,[lib newFunctionWithName:@"custom_cs"],&err);
        id<MTLBuffer> inB=IGGTNewBufferWithLimit(device,64,IGGT_FULL_DATA_BYTES,MTLResourceStorageModeShared);
        id<MTLBuffer> outB=IGGTNewBufferWithLimit(device,64,IGGT_FULL_DATA_BYTES,MTLResourceStorageModeShared);
        if (!cPso || !inB || !outB) return 6;
        float *inF=(float *)inB.contents;
        for (int i=0; i<16; ++i) inF[i]=(float)i;
        float cp[4]={2.0f,1.0f,0,0};

        expectedSelector=IGGT_FULL_COMPUTE_SELECTOR;
        cmd=[queue commandBuffer];
        id<MTLComputeCommandEncoder> ce=[cmd computeCommandEncoder];
        [ce setComputePipelineState:cPso];
        [ce setBuffer:inB offset:0 atIndex:0];
        [ce setBuffer:outB offset:0 atIndex:1];
        [ce setBytes:cp length:sizeof(cp) atIndex:2];
        [ce dispatchThreads:MTLSizeMake(16,1,1) threadsPerThreadgroup:MTLSizeMake(8,1,1)];
        [ce endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusCompleted || requests!=2) return 7;
        const float *outF=(const float *)outB.contents;
        for (int i=0; i<16; ++i) if (outF[i]!=(float)i*2.0f+1.0f) return 8;
    }
    return 0;
}

@protocol IGGTCacheOwner
- (NSMutableDictionary *)userDictionary;
@end

static int testImageCommands(void) {
    @autoreleasepool {
        id<MTLDevice> device=(id<MTLDevice>)[NSObject new];
        id<MTLCommandQueue> q=IGGTNewQueue(device,1,IGGT_METAL_RCS_FULL_COMPUTE);
        id<MTLCommandBuffer> cmd=[q commandBuffer];
        if (![cmd conformsToProtocol:@protocol(MTLCommandBuffer)]) return 1;
        id<IGGTCacheOwner> cache=(id)cmd;
        cache.userDictionary[@"test"]=@42;
        if (![cache.userDictionary[@"test"] isEqual:@42] ||
            [(id<IGGTCacheOwner>)[q commandBuffer] userDictionary][@"test"]) return 2;
        const unsigned before=requests;
        __block unsigned callbacks=0;
        [cmd addScheduledHandler:^(id<MTLCommandBuffer> c) {
            if (c.error && !callbacks) callbacks=1;
        }];
        [cmd addCompletedHandler:^(id<MTLCommandBuffer> c) {
            if (c.status==MTLCommandBufferStatusError && callbacks==1) callbacks=2;
        }];
        id<MTLComputeCommandEncoder> enc=[cmd computeCommandEncoderWithDispatchType:MTLDispatchTypeConcurrent];
        if (!enc) return 3;
        [enc setTexture:nil atIndex:2];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (requests!=before || callbacks!=2 || !cmd.error) return 4;

        // The 25G342 D2F6V tile width and height are packed in the first word.
        float p[32]={[3]=-3,[4]=1,[9]=1,[12]=0.25f,[13]=0.1875f,[14]=0.0625f};
        const uint16_t size[]={120,50};
        memcpy(p,size,sizeof(size));
        IGGTImagePass pass;
        if (!IGGTPlanBlur(IGGTImageDownY,p,sizeof(p),120,50,&pass) ||
            IGGTPlanBlur(IGGTImageDownY,p,sizeof(p)-1,120,50,&pass) ||
            IGGTPlanBlur(IGGTImageDownX,p,sizeof(p),120,50,&pass) ||
            IGGTPlanBlur(IGGTImageDownY,p,sizeof(p),121,50,&pass)) return 5;
        p[12]=NAN;
        if (IGGTPlanBlur(IGGTImageDownY,p,sizeof(p),120,50,&pass)) return 6;
        p[12]=0.375f;
        if (IGGTPlanBlur(IGGTImageDownY,p,sizeof(p),120,50,&pass)) return 7;
        NSError *error=nil;
        if (IGGTNewStitchedLibrary(device,[MTLStitchedLibraryDescriptor new],&error) || !error) return 8;
        return 0;
    }
}

static int testGlyphMasks(void) {
    @autoreleasepool {
        id<MTLDevice> device=(id<MTLDevice>)[NSObject new];
        const uint32_t record[]={0x3f800000,0,0,0xbf800000,0,0,0,0x3c003c00,0x3c003c00};
        uint32_t glyphs[]={0,0x00020002,1,4, 0x00010002,0x00010001,5,1};
        const uint8_t bytes[]={99,10,20,30,40,50};
        IGGTRenderVertex3D v[12]={};
        float params[12]={};
        id<MTLTexture> atlas=IGGTPlanRenderBoxGlyphs(device,record,sizeof(record),glyphs,sizeof(glyphs),2,
                                                     bytes,sizeof(bytes),v,params);
        if (atlas.width!=3 || atlas.height!=2 || v[6].position[0]!=3 || v[6].position[1]!=-1) return 1;
        const uint8_t expected[]={10,20,50,30,40,0};
        uint8_t pixels[6]={};
        [atlas getBytes:pixels bytesPerRow:3 fromRegion:MTLRegionMake2D(0,0,3,2) mipmapLevel:0];
        if (memcmp(expected,pixels,sizeof(expected))) return 2;
        if (IGGTPlanRenderBoxGlyphs(device,record,sizeof(record),glyphs,sizeof(glyphs)-1,2,
                                    bytes,sizeof(bytes),v,params)) return 3;
        if (IGGTPlanRenderBoxGlyphs(device,record,sizeof(record),glyphs,sizeof(glyphs),2,
                                    bytes,sizeof(bytes)-1,v,params)) return 4;
        glyphs[6]=UINT32_MAX;
        if (IGGTPlanRenderBoxGlyphs(device,record,sizeof(record),glyphs,sizeof(glyphs),2,
                                    bytes,sizeof(bytes),v,params)) return 5;
        glyphs[6]=0;
        glyphs[7]=2;
        if (IGGTPlanRenderBoxGlyphs(device,record,sizeof(record),glyphs,sizeof(glyphs),2,
                                    bytes,sizeof(bytes),v,params)) return 6;
        return 0;
    }
}

int main(void) {
    int result=testDispatch(IGGT_COMPUTE_SQUARE_SELECTOR,0);
    if (result) return result;
    result=testDispatch(IGGT_COMPUTE_SQUARE_LANES_SELECTOR,IGGT_METAL_COUNTED_SQUARE);
    if (result) return result+10;
    result=testDispatch(IGGT_COMPUTE_ABS_LANES_SELECTOR,IGGT_METAL_COUNTED_SQUARE|IGGT_METAL_ABSOLUTE);
    if (result) return result+20;
    puts("PASS: all compute selectors, asynchronous callbacks, partial dispatch and output guards");
    result=testClear();
    if (result) return result+40;
    puts("PASS: offscreen clear transport, exact BGRA readback, and invalid pass rejection");
    result=testTriangle();
    if (result) return result+50;
    puts("PASS: bounded offscreen triangle pipeline, interpolated BGRA readback, and copy transport");
    result=testRcsTriangle();
    if (result) return result+60;
    puts("PASS: RCS 3D triangle Metal selector transport, zero-CPU-rasterization readback, and bounds guards");
    result=testRcs3dRenderPass();
    if (result) return result+70;
    puts("PASS: RCS 3D full render-pass transport (MVP, depth, blend, viewport, scissor, 2D texture, strip, LoadActionLoad)");
    result=testBlitEncoder();
    if (result) return result+90;
    puts("PASS: MTLBlitCommandEncoder buffer fill/copy, texture-to-texture copy, synchronizeResource, and OOB guards");
    result=testHighResAndLivePresent();
    if (result) return result+110;
    puts("PASS: 256x256 high-res render (Selector 18) and live presentDrawable: + KEEP_TEXTURE (Selector 19)");
    result=testFullMetalAndCustomShaders();
    if (result) return result+130;
    puts("PASS: Full Metal 1280x720 custom MSL render + IOSurface (Selector 20) and unified custom MSL compute (Selector 21)");
    result=testImageCommands();
    if (result) return result+150;
    puts("PASS: per-command MPS cache, rejected dispatch callbacks and image parameter checks");
    result=testGlyphMasks();
    if (result) return result+160;
    puts("PASS: RenderBox glyph atlas, offset, size and instance bounds");
    if (mockFullArena) { free(mockFullArena); mockFullArena=NULL; }
    return 0;
}
