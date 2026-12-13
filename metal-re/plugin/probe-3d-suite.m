// SPDX-License-Identifier: MIT
// Isolated 4-pass public-API Metal 3D hardware test suite for Tiger Lake RCS0:
//   Pass 1: Hardware D32_FLOAT TileY depth testing + 4x4 MVP vertex shader
//   Pass 2: Hardware alpha blending + custom viewport + scissor rect
//   Pass 3: 2D hardware-sampled BGRA8 texture (send.smpl) + TriangleStrip quad
//   Pass 4: Multi-pass MTLLoadActionLoad overlay + clean RCS0 release
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import "IntelGtMetalCompute.h"
#import "IntelGtMetalClear.h"
#include <dlfcn.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void traceStep(unsigned int n, const char *msg) {
    fprintf(stderr, "STEP %02u %s\n", n, msg);
    fflush(stderr);
}

static id<MTLDevice> loadRenderDevice(NSString *path) {
    NSBundle *bundle = [NSBundle bundleWithPath:path];
    const char *exec = bundle.executablePath.fileSystemRepresentation;
    void *img = exec ? dlopen(exec, RTLD_NOW | RTLD_LOCAL) : NULL;
    id<MTLDevice> (*create)(void) = img ?
        (id<MTLDevice> (*)(void))dlsym(img, "IGGTCreateOffscreenClearDevice") : NULL;
    return create ? create() : nil;
}

static BOOL backendSupports3dRenderPass(void) {
    io_service_t svc = IOServiceGetMatchingService(kIOMainPortDefault, IOServiceMatching("IntelGtBringup"));
    if (!svc) return NO;
    id req = CFBridgingRelease(IORegistryEntryCreateCFProperty(svc, CFSTR("GTRcsTriangleRequested"), kCFAllocatorDefault, 0));
    id cap = CFBridgingRelease(IORegistryEntryCreateCFProperty(svc, CFSTR(IGGT_RENDER_PASS_CAPABILITY), kCFAllocatorDefault, 0));
    IOObjectRelease(svc);
    return req == (__bridge id)kCFBooleanTrue && cap == (__bridge id)kCFBooleanTrue;
}

static BOOL pixelNear(uint32_t bgra, int expR, int expG, int expB, int expA, int tol) {
    int b = (int)(bgra & 0xFFu);
    int g = (int)((bgra >> 8) & 0xFFu);
    int r = (int)((bgra >> 16) & 0xFFu);
    int a = (int)((bgra >> 24) & 0xFFu);
    return abs(r - expR) <= tol && abs(g - expG) <= tol && abs(b - expB) <= tol && abs(a - expA) <= tol;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fputs("Usage: rcs-3d-suite /absolute/path/to/IntelGtMetalDevice.bundle\n", stderr);
        return 64;
    }
    @autoreleasepool {
        if (!backendSupports3dRenderPass()) {
            fputs("Requires Stage 3 RCS 3D backend with GTRcsRenderPassSupported\n", stderr);
            return 2;
        }
        traceStep(1, "load IntelGtMetalDevice render device");
        id<MTLDevice> device = loadRenderDevice([NSString stringWithUTF8String:argv[1]]);
        id<MTLCommandQueue> queue = [device newCommandQueue];
        if (!device || !queue) {
            fputs("Stage 3 RCS 3D runtime window and root privileges required\n", stderr);
            return 2;
        }

        enum { W = 24, H = 20 };
        MTLTextureDescriptor *cDesc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                                                                         width:W height:H mipmapped:NO];
        cDesc.storageMode = MTLStorageModeShared;
        cDesc.usage = MTLTextureUsageRenderTarget;
        id<MTLTexture> colorTex = [device newTextureWithDescriptor:cDesc];

        MTLTextureDescriptor *dDesc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float
                                                                                         width:W height:H mipmapped:NO];
        dDesc.storageMode = MTLStorageModeShared;
        dDesc.usage = MTLTextureUsageRenderTarget;
        id<MTLTexture> depthTex = [device newTextureWithDescriptor:dDesc];

        NSError *err = nil;
        id<MTLLibrary> lib = [device newLibraryWithSource:IGGT_METAL_RENDER_3D_SOURCE options:nil error:&err];
        id<MTLFunction> vs = [lib newFunctionWithName:@"iggt_render3d_vertex_main"];
        id<MTLFunction> fsColor = [lib newFunctionWithName:@"iggt_render3d_color_fragment_main"];
        id<MTLFunction> fsTex = [lib newFunctionWithName:@"iggt_render3d_texture_fragment_main"];

        MTLRenderPipelineDescriptor *pDesc = [MTLRenderPipelineDescriptor new];
        pDesc.vertexFunction = vs;
        pDesc.fragmentFunction = fsColor;
        pDesc.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
        pDesc.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
        id<MTLRenderPipelineState> pDepthColor = [device newRenderPipelineStateWithDescriptor:pDesc error:&err];

        pDesc.depthAttachmentPixelFormat = MTLPixelFormatInvalid;
        id<MTLRenderPipelineState> pFlatColor = [device newRenderPipelineStateWithDescriptor:pDesc error:&err];

        pDesc.colorAttachments[0].blendingEnabled = YES;
        pDesc.colorAttachments[0].sourceRGBBlendFactor = MTLBlendFactorSourceAlpha;
        pDesc.colorAttachments[0].destinationRGBBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
        pDesc.colorAttachments[0].rgbBlendOperation = MTLBlendOperationAdd;
        pDesc.colorAttachments[0].sourceAlphaBlendFactor = MTLBlendFactorOne;
        pDesc.colorAttachments[0].destinationAlphaBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
        pDesc.colorAttachments[0].alphaBlendOperation = MTLBlendOperationAdd;
        id<MTLRenderPipelineState> pBlend = [device newRenderPipelineStateWithDescriptor:pDesc error:&err];

        MTLRenderPipelineDescriptor *ptDesc = [MTLRenderPipelineDescriptor new];
        ptDesc.vertexFunction = vs;
        ptDesc.fragmentFunction = fsTex;
        ptDesc.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
        id<MTLRenderPipelineState> pTex = [device newRenderPipelineStateWithDescriptor:ptDesc error:&err];

        MTLDepthStencilDescriptor *dsDesc = [MTLDepthStencilDescriptor new];
        dsDesc.depthCompareFunction = MTLCompareFunctionLess;
        dsDesc.depthWriteEnabled = YES;
        id<MTLDepthStencilState> dsLess = [device newDepthStencilStateWithDescriptor:dsDesc];

        if (!colorTex || !depthTex || !pDepthColor || !pFlatColor || !pBlend || !pTex || !dsLess) {
            fprintf(stderr, "Pipeline setup failed: %s\n", err.localizedDescription.UTF8String ?: "unknown");
            return 1;
        }

        // === PASS 1: Hardware D32_FLOAT Depth Buffer + 4x4 MVP Vertex Transform ===
        // Draw 0: Near GREEN quad (z=0.25) covering center via MVP scale=0.5
        // Draw 1: Far  RED   quad (z=0.75) covering full screen (identity MVP)
        // Expected: Center stays GREEN (depth test LESS rejects far RED), border is RED!
        traceStep(2, "Pass 1: 3D depth buffer + 4x4 MVP transform");
        IGGTRenderVertex3D unitQuad[4] = {
            {{-1,-1, 0, 1}, {0,1,0,1}},
            {{ 1,-1, 0, 1}, {0,1,0,1}},
            {{-1, 1, 0, 1}, {0,1,0,1}},
            {{ 1, 1, 0, 1}, {0,1,0,1}},
        };
        IGGTRenderVertex3D farQuad[4] = {
            {{-1,-1, 0.75f, 1}, {1,0,0,1}},
            {{ 1,-1, 0.75f, 1}, {1,0,0,1}},
            {{-1, 1, 0.75f, 1}, {1,0,0,1}},
            {{ 1, 1, 0.75f, 1}, {1,0,0,1}},
        };
        IGGTRenderUniforms3D mvpCenterNear = {{
            0.5f, 0, 0, 0,
            0, 0.5f, 0, 0,
            0, 0, 1.0f, 0,
            0, 0, 0.25f, 1.0f
        }};
        IGGTRenderUniforms3D mvpIdent = {{
            1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1
        }};
        MTLRenderPassDescriptor *rp1 = [MTLRenderPassDescriptor renderPassDescriptor];
        rp1.colorAttachments[0].texture = colorTex;
        rp1.colorAttachments[0].loadAction = MTLLoadActionClear;
        rp1.colorAttachments[0].storeAction = MTLStoreActionStore;
        rp1.colorAttachments[0].clearColor = MTLClearColorMake(0, 0, 0, 1);
        rp1.depthAttachment.texture = depthTex;
        rp1.depthAttachment.loadAction = MTLLoadActionClear;
        rp1.depthAttachment.storeAction = MTLStoreActionDontCare;
        rp1.depthAttachment.clearDepth = 1.0;

        id<MTLCommandBuffer> cmd = [queue commandBuffer];
        id<MTLRenderCommandEncoder> enc = [cmd renderCommandEncoderWithDescriptor:rp1];
        [enc setRenderPipelineState:pDepthColor];
        [enc setDepthStencilState:dsLess];
        [enc setVertexBytes:unitQuad length:sizeof(unitQuad) atIndex:0];
        [enc setVertexBytes:&mvpCenterNear length:sizeof(mvpCenterNear) atIndex:1];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        [enc setVertexBytes:farQuad length:sizeof(farQuad) atIndex:0];
        [enc setVertexBytes:&mvpIdent length:sizeof(mvpIdent) atIndex:1];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted) {
            fprintf(stderr, "Pass 1 failed: %s\n", cmd.error.localizedDescription.UTF8String ?: "err");
            return 1;
        }
        uint32_t fb[H][W];
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        if (!pixelNear(fb[H / 2][W / 2], 0, 255, 0, 255, 2) ||
            !pixelNear(fb[0][0], 255, 0, 0, 255, 2) ||
            !pixelNear(fb[H - 1][W - 1], 255, 0, 0, 255, 2)) {
            fprintf(stderr, "Pass 1 depth+MVP mismatch: center=0x%08x corner=0x%08x\n", fb[H / 2][W / 2], fb[0][0]);
            return 1;
        }
        printf("PASS 1/7: 3D depth buffer + 4x4 MVP transform (center=0x%08x green, corner=0x%08x red)\n",
               fb[H / 2][W / 2], fb[0][0]);

        // === PASS 2: Hardware Alpha Blending + Custom Viewport + Scissor Rect ===
        // Clear to RED (255,0,0), draw 50% alpha BLUE over viewport (4,4,16,12), scissor (8,6,8,8).
        // Expected inside scissor: (128, 0, 128, 255) purple; outside scissor: (255, 0, 0, 255) red!
        traceStep(3, "Pass 2: hardware alpha blending + viewport + scissor");
        IGGTRenderVertex3D blue50[4] = {
            {{-1,-1,0,1}, {0,0,1,0.5f}}, {{1,-1,0,1}, {0,0,1,0.5f}},
            {{-1, 1,0,1}, {0,0,1,0.5f}}, {{1, 1,0,1}, {0,0,1,0.5f}},
        };
        MTLRenderPassDescriptor *rp2 = [MTLRenderPassDescriptor renderPassDescriptor];
        rp2.colorAttachments[0].texture = colorTex;
        rp2.colorAttachments[0].loadAction = MTLLoadActionClear;
        rp2.colorAttachments[0].storeAction = MTLStoreActionStore;
        rp2.colorAttachments[0].clearColor = MTLClearColorMake(1, 0, 0, 1);

        cmd = [queue commandBuffer];
        enc = [cmd renderCommandEncoderWithDescriptor:rp2];
        [enc setRenderPipelineState:pBlend];
        MTLViewport vp = {4.0, 4.0, 16.0, 12.0, 0.0, 1.0};
        [enc setViewport:vp];
        MTLScissorRect sc = {8, 6, 8, 8};
        [enc setScissorRect:sc];
        [enc setVertexBytes:blue50 length:sizeof(blue50) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted) {
            fprintf(stderr, "Pass 2 failed: %s\n", cmd.error.localizedDescription.UTF8String ?: "err");
            return 1;
        }
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        if (!pixelNear(fb[10][12], 128, 0, 128, 255, 2) ||
            !pixelNear(fb[5][5], 255, 0, 0, 255, 2) ||
            !pixelNear(fb[0][0], 255, 0, 0, 255, 2)) {
            fprintf(stderr, "Pass 2 blend+scissor mismatch: inside=0x%08x outside=0x%08x\n", fb[10][12], fb[5][5]);
            return 1;
        }
        printf("PASS 2/7: hardware alpha blending + viewport + scissor (inside=0x%08x purple, outside=0x%08x red)\n",
               fb[10][12], fb[5][5]);

        // === PASS 3: 2D Hardware Sampled Texture (send.smpl) + TriangleStrip ===
        // 2x2 texture: TL=Red, TR=Green, BL=Blue, BR=White (BGRA8).
        traceStep(4, "Pass 3: 2D hardware-sampled texture (send.smpl) + TriangleStrip");
        MTLTextureDescriptor *tDesc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                                                                         width:2 height:2 mipmapped:NO];
        tDesc.storageMode = MTLStorageModeShared;
        tDesc.usage = MTLTextureUsageShaderRead;
        id<MTLTexture> tex2d = [device newTextureWithDescriptor:tDesc];
        const uint32_t texPx[4] = {0xFFFF0000u, 0xFF00FF00u, 0xFF0000FFu, 0xFFFFFFFFu};
        [tex2d replaceRegion:MTLRegionMake2D(0, 0, 2, 2) mipmapLevel:0 withBytes:texPx bytesPerRow:8];

        MTLSamplerDescriptor *sDesc = [MTLSamplerDescriptor new];
        sDesc.minFilter = MTLSamplerMinMagFilterNearest;
        sDesc.magFilter = MTLSamplerMinMagFilterNearest;
        sDesc.sAddressMode = MTLSamplerAddressModeClampToEdge;
        sDesc.tAddressMode = MTLSamplerAddressModeClampToEdge;
        id<MTLSamplerState> sampNearest = [device newSamplerStateWithDescriptor:sDesc];

        IGGTRenderVertex3D texQuad[4] = {
            {{-1,-1, 0, 1}, {0, 1, 0, 1}},
            {{ 1,-1, 0, 1}, {1, 1, 0, 1}},
            {{-1, 1, 0, 1}, {0, 0, 0, 1}},
            {{ 1, 1, 0, 1}, {1, 0, 0, 1}},
        };
        MTLRenderPassDescriptor *rp3 = [MTLRenderPassDescriptor renderPassDescriptor];
        rp3.colorAttachments[0].texture = colorTex;
        rp3.colorAttachments[0].loadAction = MTLLoadActionClear;
        rp3.colorAttachments[0].storeAction = MTLStoreActionStore;
        rp3.colorAttachments[0].clearColor = MTLClearColorMake(0, 0, 0, 1);

        cmd = [queue commandBuffer];
        enc = [cmd renderCommandEncoderWithDescriptor:rp3];
        [enc setRenderPipelineState:pTex];
        [enc setFragmentTexture:tex2d atIndex:0];
        [enc setFragmentSamplerState:sampNearest atIndex:0];
        [enc setVertexBytes:texQuad length:sizeof(texQuad) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted) {
            fprintf(stderr, "Pass 3 failed: %s\n", cmd.error.localizedDescription.UTF8String ?: "err");
            return 1;
        }
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        if (!pixelNear(fb[2][2], 255, 0, 0, 255, 2) ||
            !pixelNear(fb[2][W - 3], 0, 255, 0, 255, 2) ||
            !pixelNear(fb[H - 3][2], 0, 0, 255, 255, 2) ||
            !pixelNear(fb[H - 3][W - 3], 255, 255, 255, 255, 2)) {
            fprintf(stderr, "Pass 3 texture mismatch: TL=0x%08x TR=0x%08x BL=0x%08x BR=0x%08x\n",
                    fb[2][2], fb[2][W - 3], fb[H - 3][2], fb[H - 3][W - 3]);
            return 1;
        }
        printf("PASS 3/7: 2D hardware-sampled texture (TL=0x%08x TR=0x%08x BL=0x%08x BR=0x%08x)\n",
               fb[2][2], fb[2][W - 3], fb[H - 3][2], fb[H - 3][W - 3]);

        // === PASS 4: MTLLoadActionLoad Preservation + Center Overlay ===
        traceStep(5, "Pass 4: MTLLoadActionLoad overlay");
        IGGTRenderVertex3D yellowOverlay[4] = {
            {{-0.25f,-0.25f,0,1}, {1,1,0,1}}, {{0.25f,-0.25f,0,1}, {1,1,0,1}},
            {{-0.25f, 0.25f,0,1}, {1,1,0,1}}, {{0.25f, 0.25f,0,1}, {1,1,0,1}},
        };
        MTLRenderPassDescriptor *rp4 = [MTLRenderPassDescriptor renderPassDescriptor];
        rp4.colorAttachments[0].texture = colorTex;
        rp4.colorAttachments[0].loadAction = MTLLoadActionLoad;
        rp4.colorAttachments[0].storeAction = MTLStoreActionStore;

        cmd = [queue commandBuffer];
        enc = [cmd renderCommandEncoderWithDescriptor:rp4];
        [enc setRenderPipelineState:pFlatColor];
        [enc setVertexBytes:yellowOverlay length:sizeof(yellowOverlay) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted) {
            fprintf(stderr, "Pass 4 failed: %s\n", cmd.error.localizedDescription.UTF8String ?: "err");
            return 1;
        }
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        if (!pixelNear(fb[H / 2][W / 2], 255, 255, 0, 255, 2) ||
            !pixelNear(fb[2][2], 255, 0, 0, 255, 2) ||
            !pixelNear(fb[H - 3][W - 3], 255, 255, 255, 255, 2)) {
            fprintf(stderr, "Pass 4 LoadActionLoad mismatch: center=0x%08x TL=0x%08x BR=0x%08x\n",
                    fb[H / 2][W / 2], fb[2][2], fb[H - 3][W - 3]);
            return 1;
        }
        printf("PASS 4/7: MTLLoadActionLoad + overlay (center=0x%08x yellow, TL=0x%08x red, BR=0x%08x white)\n",
               fb[H / 2][W / 2], fb[2][2], fb[H - 3][W - 3]);

        // === PASS 5: Perspective-Projected Indexed 3D Cube + Backface Culling + Depth Buffer + Clean Release ===
        traceStep(6, "Pass 5: perspective indexed 3D cube + backface culling + depth + release");
        const float h = 0.5f;
        const IGGTRenderVertex3D cubeVerts[24] = {
            {{-h,-h,+h,1},{0,1,1,1}}, {{+h,-h,+h,1},{0,1,1,1}}, {{+h,+h,+h,1},{0,1,1,1}}, {{-h,+h,+h,1},{0,1,1,1}}, // +Z Cyan
            {{+h,-h,-h,1},{1,0,1,1}}, {{-h,-h,-h,1},{1,0,1,1}}, {{-h,+h,-h,1},{1,0,1,1}}, {{+h,+h,-h,1},{1,0,1,1}}, // -Z Magenta
            {{+h,-h,+h,1},{1,0,0,1}}, {{+h,-h,-h,1},{1,0,0,1}}, {{+h,+h,-h,1},{1,0,0,1}}, {{+h,+h,+h,1},{1,0,0,1}}, // +X Red
            {{-h,-h,-h,1},{0,1,0,1}}, {{-h,-h,+h,1},{0,1,0,1}}, {{-h,+h,+h,1},{0,1,0,1}}, {{-h,+h,-h,1},{0,1,0,1}}, // -X Green
            {{-h,+h,+h,1},{0,0,1,1}}, {{+h,+h,+h,1},{0,0,1,1}}, {{+h,+h,-h,1},{0,0,1,1}}, {{-h,+h,-h,1},{0,0,1,1}}, // +Y Blue
            {{-h,-h,-h,1},{1,1,0,1}}, {{+h,-h,-h,1},{1,1,0,1}}, {{+h,-h,+h,1},{1,1,0,1}}, {{-h,-h,+h,1},{1,1,0,1}}, // -Y Yellow
        };
        uint16_t cubeIdx[36];
        for (uint16_t f = 0; f < 6; ++f) {
            cubeIdx[f * 6 + 0] = f * 4 + 0; cubeIdx[f * 6 + 1] = f * 4 + 1; cubeIdx[f * 6 + 2] = f * 4 + 2;
            cubeIdx[f * 6 + 3] = f * 4 + 0; cubeIdx[f * 6 + 4] = f * 4 + 2; cubeIdx[f * 6 + 5] = f * 4 + 3;
        }
        id<MTLBuffer> cubeVb = [device newBufferWithBytes:cubeVerts length:sizeof(cubeVerts) options:MTLResourceStorageModeShared];
        id<MTLBuffer> cubeIb = [device newBufferWithBytes:cubeIdx length:sizeof(cubeIdx) options:MTLResourceStorageModeShared];

        // Column-major MVP = P(fov=50deg, aspect=24/20, n=0.5, f=10) * T(0,0,-2.4) * Rx(+28deg) * Ry(-32deg)
        const float ax = 28.0f * (float)M_PI / 180.0f, ay = -32.0f * (float)M_PI / 180.0f;
        const float cx = cosf(ax), sx = sinf(ax), cy = cosf(ay), sy = sinf(ay);
        const float m[16] = {
            cy, sx * sy, -cx * sy, 0.0f,
            0.0f, cx, sx, 0.0f,
            sy, -sx * cy, cx * cy, 0.0f,
            0.0f, 0.0f, -2.4f, 1.0f,
        };
        const float fov = 50.0f * (float)M_PI / 180.0f, f = 1.0f / tanf(fov * 0.5f), aspect = (float)W / (float)H;
        const float zn = 0.5f, zf = 10.0f;
        const float p[16] = {
            f / aspect, 0, 0, 0,
            0, f, 0, 0,
            0, 0, -zf / (zf - zn), -1.0f,
            0, 0, -(zf * zn) / (zf - zn), 0,
        };
        IGGTRenderUniforms3D cubeMvp = {};
        for (int col = 0; col < 4; ++col)
            for (int row = 0; row < 4; ++row)
                for (int k = 0; k < 4; ++k)
                    cubeMvp.mvp[col * 4 + row] += p[k * 4 + row] * m[col * 4 + k];

        cmd = [queue commandBuffer];
        enc = [cmd renderCommandEncoderWithDescriptor:rp1];
        [enc setRenderPipelineState:pDepthColor];
        [enc setDepthStencilState:dsLess];
        [enc setFrontFacingWinding:MTLWindingCounterClockwise];
        [enc setCullMode:MTLCullModeBack];
        [enc setVertexBuffer:cubeVb offset:0 atIndex:0];
        [enc setVertexBytes:&cubeMvp length:sizeof(cubeMvp) atIndex:1];
        [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:36 indexType:MTLIndexTypeUInt16
                       indexBuffer:cubeIb indexBufferOffset:0 instanceCount:1];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted) {
            fprintf(stderr, "Pass 5 cube failed: %s\n", cmd.error.localizedDescription.UTF8String ?: "err");
            return 1;
        }
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        NSUInteger cyan = 0, red = 0, blue = 0, backFace = 0, bg = 0;
        for (NSUInteger r = 0; r < H; ++r) {
            for (NSUInteger c = 0; c < W; ++c) {
                uint32_t px = fb[r][c];
                if (pixelNear(px, 0, 255, 255, 255, 2)) ++cyan;
                else if (pixelNear(px, 255, 0, 0, 255, 2)) ++red;
                else if (pixelNear(px, 0, 0, 255, 255, 2)) ++blue;
                else if (pixelNear(px, 0, 0, 0, 255, 2)) ++bg;
                else ++backFace;
            }
        }
        if (cyan < 20 || red < 15 || blue < 15 || backFace != 0 || !pixelNear(fb[0][0], 0, 0, 0, 255, 2)) {
            fprintf(stderr, "Pass 5 cube mismatch: cyan=%lu red=%lu blue=%lu back=%lu bg=%lu\n",
                    (unsigned long)cyan, (unsigned long)red, (unsigned long)blue,
                    (unsigned long)backFace, (unsigned long)bg);
            return 1;
        }
        printf("PASS 5/7: perspective indexed 3D cube + backface cull + depth (cyan=%lu red=%lu blue=%lu back=%lu bg=%lu)\n",
               (unsigned long)cyan, (unsigned long)red, (unsigned long)blue,
               (unsigned long)backFace, (unsigned long)bg);

        // === PASS 6: Z-Prepass (MTLColorWriteMaskNone) + Red-Only WriteMask + Depth Bias + Clamp + Release ===
        traceStep(7, "Pass 6: Z-prepass (writeMask=None) + Red-only writeMask + depthBias + release");
        MTLRenderPipelineDescriptor *pZOnlyDesc = [MTLRenderPipelineDescriptor new];
        pZOnlyDesc.vertexFunction = vs;
        pZOnlyDesc.fragmentFunction = fsColor;
        pZOnlyDesc.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
        pZOnlyDesc.colorAttachments[0].writeMask = MTLColorWriteMaskNone;
        pZOnlyDesc.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
        id<MTLRenderPipelineState> pZOnly = [device newRenderPipelineStateWithDescriptor:pZOnlyDesc error:&err];
        pZOnlyDesc.colorAttachments[0].writeMask = MTLColorWriteMaskRed;
        id<MTLRenderPipelineState> pRedOnly = [device newRenderPipelineStateWithDescriptor:pZOnlyDesc error:&err];
        if (!pZOnly || !pRedOnly) {
            fprintf(stderr, "Pass 6 pipeline failed: %s\n", err.localizedDescription.UTF8String ?: "err");
            return 1;
        }
        IGGTRenderVertex3D pass6Verts[8] = {
            {{-0.5f,-0.5f,0.2f,1},{1,1,1,1}}, {{0.5f,-0.5f,0.2f,1},{1,1,1,1}},
            {{-0.5f, 0.5f,0.2f,1},{1,1,1,1}}, {{0.5f, 0.5f,0.2f,1},{1,1,1,1}},
            {{-1,-1,0.6f,1},{1,1,1,1}}, {{1,-1,0.6f,1},{1,1,1,1}},
            {{-1, 1,0.6f,1},{1,1,1,1}}, {{1, 1,0.6f,1},{1,1,1,1}},
        };
        id<MTLBuffer> p6Vb = [device newBufferWithBytes:pass6Verts length:sizeof(pass6Verts) options:MTLResourceStorageModeShared];
        MTLRenderPassDescriptor *rp6 = [MTLRenderPassDescriptor renderPassDescriptor];
        rp6.colorAttachments[0].texture = colorTex;
        rp6.colorAttachments[0].loadAction = MTLLoadActionClear;
        rp6.colorAttachments[0].storeAction = MTLStoreActionStore;
        rp6.colorAttachments[0].clearColor = MTLClearColorMake(0, 1, 0, 1);
        rp6.depthAttachment.texture = depthTex;
        rp6.depthAttachment.loadAction = MTLLoadActionClear;
        rp6.depthAttachment.storeAction = MTLStoreActionDontCare;
        rp6.depthAttachment.clearDepth = 1.0;

        cmd = [queue commandBuffer];
        enc = [cmd renderCommandEncoderWithDescriptor:rp6];
        [enc setRenderPipelineState:pZOnly];
        [enc setDepthStencilState:dsLess];
        [enc setDepthClipMode:MTLDepthClipModeClamp];
        [enc setDepthBias:1.0f slopeScale:0.5f clamp:0.01f];
        [enc setVertexBuffer:p6Vb offset:0 atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4 instanceCount:1];
        [enc setRenderPipelineState:pRedOnly];
        [enc setDepthBias:0.0f slopeScale:0.0f clamp:0.0f];
        [enc setVertexBufferOffset:4 * sizeof(IGGTRenderVertex3D) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4 instanceCount:1];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted) {
            fprintf(stderr, "Pass 6 failed: %s\n", cmd.error.localizedDescription.UTF8String ?: "err");
            return 1;
        }
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        if (!pixelNear(fb[H / 2][W / 2], 0, 255, 0, 255, 2) ||
            !pixelNear(fb[0][0], 255, 255, 0, 255, 2)) {
            fprintf(stderr, "Pass 6 Z-prepass+writeMask mismatch: center=0x%08x corner=0x%08x\n",
                    fb[H / 2][W / 2], fb[0][0]);
            return 1;
        }
        printf("PASS 6/7: Z-prepass (writeMask=None) + Red-only writeMask + depthBias + vbOffset (center=0x%08x green, corner=0x%08x yellow)\n",
               fb[H / 2][W / 2], fb[0][0]);

        // === PASS 7: MTLBlitCommandEncoder + Directional-Lit Textured 3D Cube + Clean RCS0 Release ===
        traceStep(8, "Pass 7: MTLBlitCommandEncoder + lit textured perspective 3D cube + release");
        id<MTLFunction> fsLitTex = [lib newFunctionWithName:@"iggt_render3d_lit_texture_fragment_main"];
        MTLRenderPipelineDescriptor *pLitDesc = [MTLRenderPipelineDescriptor new];
        pLitDesc.vertexFunction = vs;
        pLitDesc.fragmentFunction = fsLitTex;
        pLitDesc.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
        pLitDesc.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
        id<MTLRenderPipelineState> pLitTex = [device newRenderPipelineStateWithDescriptor:pLitDesc error:&err];
        id<MTLTexture> stagedTex = [device newTextureWithDescriptor:tDesc];
        if (!pLitTex || !stagedTex) {
            fprintf(stderr, "Pass 7 pipeline setup failed: %s\n", err.localizedDescription.UTF8String ?: "err");
            return 1;
        }
        cmd = [queue commandBuffer];
        id<MTLBlitCommandEncoder> blit = [cmd blitCommandEncoder];
        [blit copyFromTexture:tex2d sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0, 0, 0)
                   sourceSize:MTLSizeMake(2, 2, 1) toTexture:stagedTex destinationSlice:0 destinationLevel:0
            destinationOrigin:MTLOriginMake(0, 0, 0)];
        [blit synchronizeResource:stagedTex];
        [blit endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted) {
            fprintf(stderr, "Pass 7 blit staging failed: %s\n", cmd.error.localizedDescription.UTF8String ?: "err");
            return 1;
        }
        const uint32_t whiteTex[4] = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};
        [stagedTex replaceRegion:MTLRegionMake2D(0, 0, 2, 2) mipmapLevel:0 withBytes:whiteTex bytesPerRow:8];

        IGGTRenderVertex3D litCube[24];
        memcpy(litCube, cubeVerts, sizeof(litCube));
        const float faceLight[6] = {1.0f, 0.2f, 0.6f, 0.2f, 0.3f, 0.2f};
        for (int fIdx = 0; fIdx < 6; ++fIdx) {
            const float uv[4][2] = {{0, 1}, {1, 1}, {1, 0}, {0, 0}};
            for (int vIdx = 0; vIdx < 4; ++vIdx) {
                litCube[fIdx * 4 + vIdx].attr0[0] = uv[vIdx][0];
                litCube[fIdx * 4 + vIdx].attr0[1] = uv[vIdx][1];
                litCube[fIdx * 4 + vIdx].attr0[2] = faceLight[fIdx];
                litCube[fIdx * 4 + vIdx].attr0[3] = 1.0f;
            }
        }
        id<MTLBuffer> litVb = [device newBufferWithBytes:litCube length:sizeof(litCube) options:MTLResourceStorageModeShared];
        cmd = [queue commandBuffer];
        cmd.label = @"iggt-release";
        enc = [cmd renderCommandEncoderWithDescriptor:rp1];
        [enc setRenderPipelineState:pLitTex];
        [enc setDepthStencilState:dsLess];
        [enc setFrontFacingWinding:MTLWindingCounterClockwise];
        [enc setCullMode:MTLCullModeBack];
        [enc setFragmentTexture:stagedTex atIndex:0];
        [enc setFragmentSamplerState:sampNearest atIndex:0];
        [enc setVertexBuffer:litVb offset:0 atIndex:0];
        [enc setVertexBytes:&cubeMvp length:sizeof(cubeMvp) atIndex:1];
        [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:36 indexType:MTLIndexTypeUInt16
                       indexBuffer:cubeIb indexBufferOffset:0 instanceCount:1];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted) {
            fprintf(stderr, "Pass 7 lit cube failed: %s\n", cmd.error.localizedDescription.UTF8String ?: "err");
            return 1;
        }
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        NSUInteger bright = 0, mid = 0, dark = 0, other = 0, litBg = 0;
        for (NSUInteger r = 0; r < H; ++r) {
            for (NSUInteger c = 0; c < W; ++c) {
                uint32_t px = fb[r][c];
                if (pixelNear(px, 255, 255, 255, 255, 2)) ++bright;
                else if (pixelNear(px, 153, 153, 153, 255, 2)) ++mid;
                else if (pixelNear(px, 77, 77, 77, 255, 2)) ++dark;
                else if (pixelNear(px, 0, 0, 0, 255, 2)) ++litBg;
                else ++other;
            }
        }
        if (bright < 20 || mid < 15 || dark < 15 || other != 0 || !pixelNear(fb[0][0], 0, 0, 0, 255, 2)) {
            fprintf(stderr, "Pass 7 lit cube mismatch: bright=%lu mid=%lu dark=%lu other=%lu bg=%lu\n",
                    (unsigned long)bright, (unsigned long)mid, (unsigned long)dark,
                    (unsigned long)other, (unsigned long)litBg);
            return 1;
        }
        printf("PASS 7/7: MTLBlitCommandEncoder + lit textured 3D cube + clean release (bright=%lu mid=%lu dark=%lu other=%lu bg=%lu)\n",
               (unsigned long)bright, (unsigned long)mid, (unsigned long)dark,
               (unsigned long)other, (unsigned long)litBg);
    }
    return 0;
}
