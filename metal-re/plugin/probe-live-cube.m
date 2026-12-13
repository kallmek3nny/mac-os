// SPDX-License-Identifier: MIT
// Live On-Screen Hardware-Accelerated Tiger Lake Metal 3D Spinning Cube Demo!
// Step 1: 256x256 offscreen Metal 3D verification pass (Selector 18) with full
//         65,536-pixel BGRA8 readback check.
// Step 2: 180-frame (~3s @ 60 FPS) live rotating, perspective-projected,
//         indexed, backface-culled, Z-buffered, directional-lit, hardware-
//         textured 3D cube presented directly onto the laptop's 1920x1080 eDP
//         display at 512x512 via Metal [commandBuffer presentDrawable:]
//         (Selector 19 -> RCS0 dual-subpass direct-to-scanout!).
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import "IntelGtMetalCompute.h"
#import "IntelGtMetalClear.h"
#include <dlfcn.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

static void traceStep(unsigned int n, const char *msg) {
    fprintf(stderr, "STEP %02u %s\n", n, msg);
    fflush(stderr);
}

static double nowSec(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (double)tv.tv_sec + (double)tv.tv_usec * 1e-6;
}

static BOOL pixelNear(uint32_t bgra, int expR, int expG, int expB, int expA, int tol) {
    int b = (int)(bgra & 0xFFu);
    int g = (int)((bgra >> 8) & 0xFFu);
    int r = (int)((bgra >> 16) & 0xFFu);
    int a = (int)((bgra >> 24) & 0xFFu);
    return abs(r - expR) <= tol && abs(g - expG) <= tol && abs(b - expB) <= tol && abs(a - expA) <= tol;
}

static void buildCubeMvp(float ax, float ay, float aspect, IGGTRenderUniforms3D *outMvp, float outRot[9]) {
    const float cx = cosf(ax), sx = sinf(ax), cy = cosf(ay), sy = sinf(ay);
    // Column-major M = T(0,0,-2.35) * Rx(ax) * Ry(ay)
    const float m[16] = {
        cy, sx * sy, -cx * sy, 0.0f,
        0.0f, cx, sx, 0.0f,
        sy, -sx * cy, cx * cy, 0.0f,
        0.0f, 0.0f, -2.35f, 1.0f,
    };
    if (outRot) {
        outRot[0] = m[0]; outRot[1] = m[1]; outRot[2] = m[2];
        outRot[3] = m[4]; outRot[4] = m[5]; outRot[5] = m[6];
        outRot[6] = m[8]; outRot[7] = m[9]; outRot[8] = m[10];
    }
    const float fov = 50.0f * (float)M_PI / 180.0f;
    const float f = 1.0f / tanf(fov * 0.5f);
    const float zn = 0.5f, zf = 10.0f;
    const float p[16] = {
        f / aspect, 0, 0, 0,
        0, f, 0, 0,
        0, 0, -zf / (zf - zn), -1.0f,
        0, 0, -(zf * zn) / (zf - zn), 0,
    };
    memset(outMvp, 0, sizeof(*outMvp));
    for (int col = 0; col < 4; ++col)
        for (int row = 0; row < 4; ++row)
            for (int k = 0; k < 4; ++k)
                outMvp->mvp[col * 4 + row] += p[k * 4 + row] * m[col * 4 + k];
}

int main(int argc, char **argv) {
    if (argc < 2 || argc > 3) {
        fputs("Usage: live-cube /absolute/path/to/IntelGtMetalDevice.bundle [frames]\n", stderr);
        return 64;
    }
    int totalFrames = (argc == 3) ? atoi(argv[2]) : 180;
    if (totalFrames < 1) totalFrames = 1;
    if (totalFrames > (int)IGGT_HIGHRES_PASS_LIMIT - 1) totalFrames = (int)IGGT_HIGHRES_PASS_LIMIT - 1;

    @autoreleasepool {
        io_service_t svc = IOServiceGetMatchingService(kIOMainPortDefault, IOServiceMatching("IntelGtBringup"));
        if (!svc) { fputs("IntelGtBringup service not found\n", stderr); return 2; }
        id hiCap = CFBridgingRelease(IORegistryEntryCreateCFProperty(svc, CFSTR(IGGT_HIGHRES_RENDER_CAPABILITY), kCFAllocatorDefault, 0));
        id liveCap = CFBridgingRelease(IORegistryEntryCreateCFProperty(svc, CFSTR(IGGT_LIVE_PRESENT_CAPABILITY), kCFAllocatorDefault, 0));
        NSNumber *swNum = CFBridgingRelease(IORegistryEntryCreateCFProperty(svc, CFSTR("GTRcsLivePresentWidth"), kCFAllocatorDefault, 0));
        NSNumber *shNum = CFBridgingRelease(IORegistryEntryCreateCFProperty(svc, CFSTR("GTRcsLivePresentHeight"), kCFAllocatorDefault, 0));
        IOObjectRelease(svc);
        if (hiCap != (__bridge id)kCFBooleanTrue || liveCap != (__bridge id)kCFBooleanTrue) {
            fputs("Requires Stage 4 RCS 3D kext with GTRcsHighResRenderSupported and GTRcsLivePresentSupported\n", stderr);
            return 2;
        }
        const NSUInteger screenW = swNum.unsignedIntegerValue ?: 1920u;
        const NSUInteger screenH = shNum.unsignedIntegerValue ?: 1080u;

        traceStep(1, "load IntelGtMetalDevice bundle");
        NSBundle *bundle = [NSBundle bundleWithPath:[NSString stringWithUTF8String:argv[1]]];
        const char *exec = bundle.executablePath.fileSystemRepresentation;
        void *img = exec ? dlopen(exec, RTLD_NOW | RTLD_LOCAL) : NULL;
        id<MTLDevice> (*createDev)(void) = img ? (id<MTLDevice> (*)(void))dlsym(img, "IGGTCreateOffscreenClearDevice") : NULL;
        id<MTLDrawable> (*createDrawable)(id<MTLTexture>, NSUInteger, NSUInteger, NSUInteger, NSUInteger, BOOL) =
            img ? (id<MTLDrawable> (*)(id<MTLTexture>, NSUInteger, NSUInteger, NSUInteger, NSUInteger, BOOL))dlsym(img, "IGGTNewLiveDrawable") : NULL;
        if (!createDev || !createDrawable) {
            fputs("Could not resolve bundle factory or IGGTNewLiveDrawable\n", stderr);
            return 2;
        }
        id<MTLDevice> device = createDev();
        id<MTLCommandQueue> queue = [device newCommandQueue];
        if (!device || !queue) {
            fputs("Requires active Stage 4 RCS 3D runtime window and root privileges\n", stderr);
            return 2;
        }

        enum { W = 256, H = 256, TEX = 64 };
        MTLTextureDescriptor *cDesc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:W height:H mipmapped:NO];
        cDesc.storageMode = MTLStorageModeShared; cDesc.usage = MTLTextureUsageRenderTarget;
        id<MTLTexture> colorTex = [device newTextureWithDescriptor:cDesc];

        MTLTextureDescriptor *dDesc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float width:W height:H mipmapped:NO];
        dDesc.storageMode = MTLStorageModeShared; dDesc.usage = MTLTextureUsageRenderTarget;
        id<MTLTexture> depthTex = [device newTextureWithDescriptor:dDesc];

        // 64x64 procedural tile texture: bright cyan/white checkerboard with gold frame border!
        MTLTextureDescriptor *tDesc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:TEX height:TEX mipmapped:NO];
        tDesc.storageMode = MTLStorageModeShared; tDesc.usage = MTLTextureUsageShaderRead;
        id<MTLTexture> tileTex = [device newTextureWithDescriptor:tDesc];
        uint32_t texPx[TEX * TEX];
        for (int y = 0; y < TEX; ++y) {
            for (int x = 0; x < TEX; ++x) {
                const BOOL border = (x < 4 || x >= TEX - 4 || y < 4 || y >= TEX - 4);
                const BOOL chk = (((x / 8) + (y / 8)) & 1) != 0;
                if (border) texPx[y * TEX + x] = 0xFFFFC828u;       // Gold frame (BGRA: R=255, G=200, B=40)
                else if (chk) texPx[y * TEX + x] = 0xFFF2F6FFu;     // Crisp white
                else texPx[y * TEX + x] = 0xFF30A8FFu;              // Bright sky cyan-blue (R=48, G=168, B=255)
            }
        }
        [tileTex replaceRegion:MTLRegionMake2D(0, 0, TEX, TEX) mipmapLevel:0 withBytes:texPx bytesPerRow:TEX * 4];

        MTLSamplerDescriptor *sDesc = [MTLSamplerDescriptor new];
        sDesc.minFilter = MTLSamplerMinMagFilterLinear;
        sDesc.magFilter = MTLSamplerMinMagFilterLinear;
        sDesc.sAddressMode = MTLSamplerAddressModeClampToEdge;
        sDesc.tAddressMode = MTLSamplerAddressModeClampToEdge;
        id<MTLSamplerState> sampler = [device newSamplerStateWithDescriptor:sDesc];

        NSError *err = nil;
        id<MTLLibrary> lib = [device newLibraryWithSource:IGGT_METAL_RENDER_3D_SOURCE options:nil error:&err];
        MTLRenderPipelineDescriptor *pDesc = [MTLRenderPipelineDescriptor new];
        pDesc.vertexFunction = [lib newFunctionWithName:@"iggt_render3d_vertex_main"];
        pDesc.fragmentFunction = [lib newFunctionWithName:@"iggt_render3d_lit_texture_fragment_main"];
        pDesc.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
        pDesc.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
        id<MTLRenderPipelineState> pipe = [device newRenderPipelineStateWithDescriptor:pDesc error:&err];

        MTLDepthStencilDescriptor *dsDesc = [MTLDepthStencilDescriptor new];
        dsDesc.depthCompareFunction = MTLCompareFunctionLess;
        dsDesc.depthWriteEnabled = YES;
        id<MTLDepthStencilState> dsLess = [device newDepthStencilStateWithDescriptor:dsDesc];
        if (!colorTex || !depthTex || !tileTex || !sampler || !pipe || !dsLess) {
            fprintf(stderr, "Setup failed: %s\n", err.localizedDescription.UTF8String ?: "unknown");
            return 1;
        }

        // Unit cube geometry (24 verts, 36 uint16 indices, CCW outward faces)
        static const float h = 0.55f;
        static const float facePos[6][4][3] = {
            {{-h,-h,+h},{+h,-h,+h},{+h,+h,+h},{-h,+h,+h}}, // +Z
            {{+h,-h,-h},{-h,-h,-h},{-h,+h,-h},{+h,+h,-h}}, // -Z
            {{+h,-h,+h},{+h,-h,-h},{+h,+h,-h},{+h,+h,+h}}, // +X
            {{-h,-h,-h},{-h,-h,+h},{-h,+h,+h},{-h,+h,-h}}, // -X
            {{-h,+h,+h},{+h,+h,+h},{+h,+h,-h},{-h,+h,-h}}, // +Y
            {{-h,-h,-h},{+h,-h,-h},{+h,-h,+h},{-h,-h,+h}}, // -Y
        };
        static const float faceNorm[6][3] = {
            {0,0,1}, {0,0,-1}, {1,0,0}, {-1,0,0}, {0,1,0}, {0,-1,0}
        };
        static const float faceUv[4][2] = {{0,1},{1,1},{1,0},{0,0}};
        uint16_t cubeIdx[36];
        for (uint16_t f = 0; f < 6; ++f) {
            cubeIdx[f*6+0] = f*4+0; cubeIdx[f*6+1] = f*4+1; cubeIdx[f*6+2] = f*4+2;
            cubeIdx[f*6+3] = f*4+0; cubeIdx[f*6+4] = f*4+2; cubeIdx[f*6+5] = f*4+3;
        }
        id<MTLBuffer> ib = [device newBufferWithBytes:cubeIdx length:sizeof(cubeIdx) options:MTLResourceStorageModeShared];
        id<MTLBuffer> vb = [device newBufferWithLength:24 * sizeof(IGGTRenderVertex3D) options:MTLResourceStorageModeShared];

        // Light direction (normalized upper-right-front)
        const float lx = 0.45f, ly = 0.60f, lz = 0.66f;
        void (^fillCubeVerts)(const float *) = ^(const float *rotMat) {
            IGGTRenderVertex3D *v = (IGGTRenderVertex3D *)vb.contents;
            for (int f = 0; f < 6; ++f) {
                const float nx = rotMat[0]*faceNorm[f][0] + rotMat[3]*faceNorm[f][1] + rotMat[6]*faceNorm[f][2];
                const float ny = rotMat[1]*faceNorm[f][0] + rotMat[4]*faceNorm[f][1] + rotMat[7]*faceNorm[f][2];
                const float nz = rotMat[2]*faceNorm[f][0] + rotMat[5]*faceNorm[f][1] + rotMat[8]*faceNorm[f][2];
                float ndl = nx*lx + ny*ly + nz*lz;
                if (ndl < 0.0f) ndl = 0.0f;
                const float intensity = 0.25f + 0.75f * ndl;
                for (int k = 0; k < 4; ++k) {
                    v[f*4+k].position[0] = facePos[f][k][0];
                    v[f*4+k].position[1] = facePos[f][k][1];
                    v[f*4+k].position[2] = facePos[f][k][2];
                    v[f*4+k].position[3] = 1.0f;
                    v[f*4+k].attr0[0] = faceUv[k][0];
                    v[f*4+k].attr0[1] = faceUv[k][1];
                    v[f*4+k].attr0[2] = intensity;
                    v[f*4+k].attr0[3] = 1.0f;
                }
            }
        };

        MTLRenderPassDescriptor *rp = [MTLRenderPassDescriptor renderPassDescriptor];
        rp.colorAttachments[0].texture = colorTex;
        rp.colorAttachments[0].loadAction = MTLLoadActionClear;
        rp.colorAttachments[0].storeAction = MTLStoreActionStore;
        rp.colorAttachments[0].clearColor = MTLClearColorMake(14.0/255.0, 22.0/255.0, 36.0/255.0, 1.0);
        rp.depthAttachment.texture = depthTex;
        rp.depthAttachment.loadAction = MTLLoadActionClear;
        rp.depthAttachment.storeAction = MTLStoreActionDontCare;
        rp.depthAttachment.clearDepth = 1.0;

        // === STEP 1: Offscreen 256x256 Verification Pass (Selector 18) ===
        traceStep(2, "Pass 0: 256x256 offscreen Metal 3D cube readback verification");
        IGGTRenderUniforms3D mvp = {};
        float rot[9] = {};
        buildCubeMvp(0.48f, -0.56f, 1.0f, &mvp, rot);
        fillCubeVerts(rot);
        id<MTLCommandBuffer> cmd = [queue commandBuffer];
        id<MTLRenderCommandEncoder> enc = [cmd renderCommandEncoderWithDescriptor:rp];
        [enc setRenderPipelineState:pipe];
        [enc setDepthStencilState:dsLess];
        [enc setFrontFacingWinding:MTLWindingCounterClockwise];
        [enc setCullMode:MTLCullModeBack];
        [enc setFragmentTexture:tileTex atIndex:0];
        [enc setFragmentSamplerState:sampler atIndex:0];
        [enc setVertexBuffer:vb offset:0 atIndex:0];
        [enc setVertexBytes:&mvp length:sizeof(mvp) atIndex:1];
        [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:36 indexType:MTLIndexTypeUInt16
                       indexBuffer:ib indexBufferOffset:0 instanceCount:1];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted) {
            fprintf(stderr, "256x256 offscreen pass failed: %s\n", cmd.error.localizedDescription.UTF8String ?: "err");
            return 1;
        }
        uint32_t *fb = (uint32_t *)malloc(W * H * 4);
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        NSUInteger nonBg = 0;
        for (NSUInteger i = 0; i < W * H; ++i)
            if (!pixelNear(fb[i], 14, 22, 36, 255, 2)) ++nonBg;
        const BOOL cornerOk = pixelNear(fb[0], 14, 22, 36, 255, 2) && pixelNear(fb[W * H - 1], 14, 22, 36, 255, 2);
        free(fb);
        if (!cornerOk || nonBg < 12000 || nonBg > 45000) {
            fprintf(stderr, "256x256 cube coverage mismatch: cornerOk=%d nonBg=%lu\n", cornerOk, (unsigned long)nonBg);
            return 1;
        }
        printf("PASS OFFSCREEN 256x256: 65,536 GPU pixels verified (%lu cube pixels, crisp corners)\n", (unsigned long)nonBg);

        // === STEP 2: Live On-Screen 512x512 Spinning 3D Cube via presentDrawable: (Selector 19) ===
        const NSUInteger presW = (screenW >= 512 && screenH >= 512) ? 512u : 256u;
        const NSUInteger presH = presW;
        const NSUInteger presX = (((screenW - presW) / 2u) & ~15u); // 64-byte aligned!
        const NSUInteger presY = (screenH - presH) / 2u;
        id<MTLDrawable> drawable = createDrawable(colorTex, presX, presY, presW, presH, YES);
        if (!drawable) { fputs("Failed to create live scanout drawable\n", stderr); return 1; }

        traceStep(3, "Animating live 512x512 spinning 3D Metal cube on Tiger Lake eDP display");
        const double t0 = nowSec();
        double gpuTimeSum = 0.0;
        for (int frame = 0; frame < totalFrames; ++frame) {
            const float angleY = (float)frame * 0.055f;
            const float angleX = 0.42f + 0.28f * sinf((float)frame * 0.035f);
            buildCubeMvp(angleX, angleY, 1.0f, &mvp, rot);
            fillCubeVerts(rot);

            const double f0 = nowSec();
            cmd = [queue commandBuffer];
            if (frame == totalFrames - 1) cmd.label = @"iggt-release";
            enc = [cmd renderCommandEncoderWithDescriptor:rp];
            [enc setRenderPipelineState:pipe];
            [enc setDepthStencilState:dsLess];
            [enc setFrontFacingWinding:MTLWindingCounterClockwise];
            [enc setCullMode:MTLCullModeBack];
            [enc setFragmentTexture:tileTex atIndex:0];
            [enc setFragmentSamplerState:sampler atIndex:0];
            [enc setVertexBuffer:vb offset:0 atIndex:0];
            [enc setVertexBytes:&mvp length:sizeof(mvp) atIndex:1];
            [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:36 indexType:MTLIndexTypeUInt16
                           indexBuffer:ib indexBufferOffset:0 instanceCount:1];
            [enc endEncoding];
            [cmd presentDrawable:drawable];
            [cmd commit];
            [cmd waitUntilCompleted];
            gpuTimeSum += (nowSec() - f0);
            if (cmd.status != MTLCommandBufferStatusCompleted) {
                fprintf(stderr, "Live frame %d failed: %s\n", frame, cmd.error.localizedDescription.UTF8String ?: "err");
                return 1;
            }
            // Pace smoothly at ~60 FPS so the spinning cube is clearly visible on screen!
            usleep(14000);
        }
        const double elapsed = nowSec() - t0;
        const double avgGpuMs = (gpuTimeSum / (double)totalFrames) * 1000.0;
        const double maxGpuFps = (avgGpuMs > 0.0) ? (1000.0 / avgGpuMs) : 0.0;
        printf("PASS LIVE ON-SCREEN 3D METAL CUBE: %d frames rendered at 256x256 -> presented live at %lux%lu@(%lu,%lu) on %lux%lu eDP in %.2fs (avg GPU submit+present=%.2f ms, unpaced peak=%.0f FPS)\n",
               totalFrames, (unsigned long)presW, (unsigned long)presH, (unsigned long)presX, (unsigned long)presY,
               (unsigned long)screenW, (unsigned long)screenH, elapsed, avgGpuMs, maxGpuFps);
    }
    return 0;
}
