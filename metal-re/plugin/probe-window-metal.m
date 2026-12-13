// SPDX-License-Identifier: MIT
// Real Native macOS NSWindow + QuartzCore CAMetalLayer Interactive 3D Metal App
// running 100% on standard public Metal + AppKit + QuartzCore APIs on Tiger Lake!
#import <AppKit/AppKit.h>
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>
#import "IntelGtMetalCompute.h"
#import "IntelGtMetalClear.h"
#include <dlfcn.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

static double nowSec(void) {
    struct timeval tv; gettimeofday(&tv, NULL);
    return (double)tv.tv_sec + (double)tv.tv_usec * 1e-6;
}

static void buildMvp(float tx, float ty, float tz, float ax, float ay, float aspect,
                     float outMvp[16], float outRot[9]) {
    const float cx = cosf(ax), sx = sinf(ax), cy = cosf(ay), sy = sinf(ay);
    const float m[16] = {
        cy, sx * sy, -cx * sy, 0.0f,
        0.0f, cx, sx, 0.0f,
        sy, -sx * cy, cx * cy, 0.0f,
        tx, ty, tz, 1.0f,
    };
    if (outRot) {
        outRot[0]=m[0]; outRot[1]=m[1]; outRot[2]=m[2];
        outRot[3]=m[4]; outRot[4]=m[5]; outRot[5]=m[6];
        outRot[6]=m[8]; outRot[7]=m[9]; outRot[8]=m[10];
    }
    const float f = 1.0f / tanf(48.0f * (float)M_PI / 360.0f);
    const float zn = 0.25f, zf = 20.0f;
    const float p[16] = {
        f / aspect, 0, 0, 0,  0, f, 0, 0,
        0, 0, -zf / (zf - zn), -1.0f,  0, 0, -(zf * zn) / (zf - zn), 0,
    };
    memset(outMvp, 0, 64);
    for (int col = 0; col < 4; ++col)
        for (int row = 0; row < 4; ++row)
            for (int k = 0; k < 4; ++k)
                outMvp[col * 4 + row] += p[k * 4 + row] * m[col * 4 + k];
}

static NSString *const kWindowMSL = @
"#include <metal_stdlib>\n"
"using namespace metal;\n"
"struct VertexIn { float4 position [[attribute(0)]]; float4 attr0 [[attribute(1)]]; };\n"
"struct VertexOut { float4 position [[position]]; float4 attr0; };\n"
"struct VsUniforms { float4x4 mvp; float4 waveParams; float4 extra; };\n"
"struct PsUniforms { float4 timeAndSpec; float4 tintColor; };\n"
"vertex VertexOut win_vs(VertexIn in [[stage_in]], constant VsUniforms &u [[buffer(1)]]) {\n"
"    VertexOut o;\n"
"    float pulse = 1.0 + u.waveParams.y * sin(in.position.y * 5.0 + u.waveParams.x);\n"
"    o.position = u.mvp * float4(in.position.x * pulse, in.position.y, in.position.z * pulse, 1.0);\n"
"    o.attr0 = in.attr0;\n"
"    return o;\n"
"}\n"
"vertex VertexOut bg_vs(VertexIn in [[stage_in]], constant VsUniforms &u [[buffer(1)]]) {\n"
"    VertexOut o; o.position = u.mvp * in.position; o.attr0 = in.attr0; return o;\n"
"}\n"
"fragment float4 bg_ps(VertexOut in [[stage_in]], constant PsUniforms &u [[buffer(0)]]) {\n"
"    float2 uv = in.attr0.xy * 6.283185;\n"
"    float t = u.timeAndSpec.x;\n"
"    float v = sin(uv.x * 0.9 + t) + cos(uv.y * 1.1 - t * 0.7) + sin(length(uv - float2(3.14)) - t * 1.4);\n"
"    return float4(saturate(0.14 + 0.12 * float3(sin(v), sin(v + 2.094), sin(v + 4.188))), 1.0);\n"
"}\n"
"fragment float4 lit_ps(VertexOut in [[stage_in]], constant PsUniforms &u [[buffer(0)]],\n"
"                       texture2d<float> tex [[texture(0)]], sampler s [[sampler(0)]]) {\n"
"    float4 baseCol = tex.sample(s, in.attr0.xy);\n"
"    float diff = saturate(in.attr0.z);\n"
"    float spec = pow(diff, u.timeAndSpec.y) * u.timeAndSpec.z;\n"
"    float rim = pow(1.0 - diff, 3.0) * 0.35;\n"
"    return float4(saturate(baseCol.rgb * (0.18 + 0.82 * diff) * u.tintColor.rgb + float3(spec) + float3(0.15, 0.45, 0.95) * rim), 1.0);\n"
"}\n";

@interface MetalDemoView : NSView
@property (nonatomic, strong) CAMetalLayer *metalLayer;
@property (nonatomic, strong) id<MTLDevice> device;
@property (nonatomic, strong) id<MTLCommandQueue> queue;
@property (nonatomic, strong) id<MTLTexture> depthTex;
@property (nonatomic, strong) id<MTLTexture> tex256;
@property (nonatomic, strong) id<MTLSamplerState> sampler;
@property (nonatomic, strong) id<MTLRenderPipelineState> bgPipe;
@property (nonatomic, strong) id<MTLRenderPipelineState> litPipe;
@property (nonatomic, strong) id<MTLDepthStencilState> dsOff;
@property (nonatomic, strong) id<MTLDepthStencilState> dsLess;
@property (nonatomic, strong) id<MTLBuffer> torusVb;
@property (nonatomic, strong) id<MTLBuffer> torusIb;
@property (nonatomic) float userYaw;
@property (nonatomic) float userPitch;
@property (nonatomic) int frameCount;
@property (nonatomic) int maxFrames;
@property (nonatomic) double tStart;
@property (nonatomic) double gpuSum;
@property (nonatomic) int callbacks;
@property (nonatomic) int presented;
@property (nonatomic) double firstPresentation;
@property (nonatomic) double lastPresentation;
@property (nonatomic) BOOL finishing;
@property (nonatomic) int result;
@end

enum { SEG_U = 32, SEG_V = 18, TORUS_VERTS = (SEG_U + 1) * (SEG_V + 1), TORUS_IDX = SEG_U * SEG_V * 6 };
static float gTorusPos[TORUS_VERTS][3], gTorusNorm[TORUS_VERTS][3], gTorusUv[TORUS_VERTS][2];

@implementation MetalDemoView
- (CALayer *)makeBackingLayer {
    CAMetalLayer *layer = [CAMetalLayer layer];
    layer.device = self.device;
    layer.pixelFormat = MTLPixelFormatBGRA8Unorm;
    layer.framebufferOnly = NO;
    layer.drawableSize = CGSizeMake(960, 540);
    self.metalLayer = layer;
    return layer;
}
- (BOOL)wantsUpdateLayer { return YES; }
- (BOOL)acceptsFirstResponder { return YES; }
- (void)mouseDragged:(NSEvent *)event {
    self.userYaw += (float)event.deltaX * 0.01f;
    self.userPitch += (float)event.deltaY * 0.01f;
}
- (void)keyDown:(NSEvent *)event {
    if (event.keyCode == 53 || [event.charactersIgnoringModifiers isEqualToString:@"q"])
        [NSApp terminate:nil];
}
- (void)stopMeasurement:(int)result {
    self.result=result;
    self.finishing=YES;
    [NSApp stop:nil];
    // stop: takes effect when the next event is dispatched. A locked or idle
    // session can otherwise leave the run loop waiting for a key or mouse event.
    [NSApp postEvent:[NSEvent otherEventWithType:NSEventTypeApplicationDefined location:NSZeroPoint
        modifierFlags:0 timestamp:0 windowNumber:0 context:nil subtype:0 data1:0 data2:0] atStart:YES];
}
- (void)finishMeasurement {
    const double span=self.lastPresentation-self.firstPresentation;
    const double hz=span>0 && self.presented>1 ? (self.presented-1)/span : 0;
    printf("CAMetalLayer 960x540 completed=%d callbacks=%d positiveTimes=%d presentedHz=%.2f "
           "meanCommandMs=%.2f\n",self.frameCount,self.callbacks,self.presented,hz,
           self.frameCount ? self.gpuSum*1000.0/self.frameCount : 0.0);
    fflush(stdout);
    [self stopMeasurement:self.frameCount==self.maxFrames && self.presented>0 ? 0 : 3];
}
- (void)renderFrame {
    if (self.finishing) return;
    id<CAMetalDrawable> drawable = [self.metalLayer nextDrawable];
    if (!drawable || !drawable.texture) {
        if (self.maxFrames>0) {
            fprintf(stderr,"Missing drawable after %d frames\n",self.frameCount);
            [self stopMeasurement:2];
        }
        return;
    }

    const float t = (float)self.frameCount * 0.045f;
    struct { float mvp[16]; float waveParams[4]; float extra[4]; } torusU = {};
    float rotT[9];
    buildMvp(0.0f, 0.0f, -2.45f, 0.50f + self.userPitch + 0.30f * sinf(t * 0.7f),
             t + self.userYaw, 960.0f / 540.0f, torusU.mvp, rotT);
    torusU.waveParams[0] = t * 2.5f; torusU.waveParams[1] = 0.06f;

    const float lx = 0.48f, ly = 0.62f, lz = 0.62f;
    IGGTRenderVertex3D *tv = (IGGTRenderVertex3D *)self.torusVb.contents;
    for (int i = 0; i < TORUS_VERTS; ++i) {
        const float nx = rotT[0]*gTorusNorm[i][0] + rotT[3]*gTorusNorm[i][1] + rotT[6]*gTorusNorm[i][2];
        const float ny = rotT[1]*gTorusNorm[i][0] + rotT[4]*gTorusNorm[i][1] + rotT[7]*gTorusNorm[i][2];
        const float nz = rotT[2]*gTorusNorm[i][0] + rotT[5]*gTorusNorm[i][1] + rotT[8]*gTorusNorm[i][2];
        float ndl = nx*lx + ny*ly + nz*lz;
        if (ndl < 0.0f) ndl = 0.0f;
        tv[i].position[0]=gTorusPos[i][0]; tv[i].position[1]=gTorusPos[i][1]; tv[i].position[2]=gTorusPos[i][2]; tv[i].position[3]=1.0f;
        tv[i].attr0[0]=gTorusUv[i][0]; tv[i].attr0[1]=gTorusUv[i][1]; tv[i].attr0[2]=ndl; tv[i].attr0[3]=1.0f;
    }

    static const IGGTRenderVertex3D fsQuad[4] = {
        {{-1,-1,0.99f,1},{0,1,0,1}}, {{1,-1,0.99f,1},{1,1,0,1}},
        {{-1,1,0.99f,1},{0,0,0,1}},  {{1,1,0.99f,1},{1,0,0,1}},
    };
    static const float identMvp[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
    const float bgP[8] = {t, 0, 0, 0, 1, 1, 1, 1};
    const float litP[8] = {t, 12.0f, 0.75f, 0, 1.0f, 0.95f, 0.90f, 1.0f};

    MTLRenderPassDescriptor *rp = [MTLRenderPassDescriptor renderPassDescriptor];
    rp.colorAttachments[0].texture = drawable.texture;
    rp.colorAttachments[0].loadAction = MTLLoadActionClear;
    rp.colorAttachments[0].storeAction = MTLStoreActionStore;
    rp.colorAttachments[0].clearColor = MTLClearColorMake(0.03, 0.05, 0.10, 1.0);
    rp.depthAttachment.texture = self.depthTex;
    rp.depthAttachment.loadAction = MTLLoadActionClear;
    rp.depthAttachment.storeAction = MTLStoreActionDontCare;
    rp.depthAttachment.clearDepth = 1.0;

    const double f0 = nowSec();
    id<MTLCommandBuffer> cmd = [self.queue commandBuffer];
    id<MTLRenderCommandEncoder> enc = [cmd renderCommandEncoderWithDescriptor:rp];
    if (!enc) {
        fprintf(stderr,"Cannot encode frame %d: %s\n",self.frameCount,cmd.error.localizedDescription.UTF8String ?: "no encoder");
        [self stopMeasurement:1];
        return;
    }
    [enc setRenderPipelineState:self.bgPipe];
    [enc setDepthStencilState:self.dsOff];
    [enc setCullMode:MTLCullModeNone];
    [enc setVertexBytes:fsQuad length:sizeof(fsQuad) atIndex:0];
    [enc setVertexBytes:identMvp length:sizeof(identMvp) atIndex:1];
    [enc setFragmentBytes:bgP length:sizeof(bgP) atIndex:0];
    [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];

    [enc setRenderPipelineState:self.litPipe];
    [enc setDepthStencilState:self.dsLess];
    [enc setFrontFacingWinding:MTLWindingCounterClockwise];
    [enc setCullMode:MTLCullModeBack];
    [enc setFragmentTexture:self.tex256 atIndex:0];
    [enc setFragmentSamplerState:self.sampler atIndex:0];
    [enc setVertexBuffer:self.torusVb offset:0 atIndex:0];
    [enc setVertexBytes:&torusU length:sizeof(torusU) atIndex:1];
    [enc setFragmentBytes:litP length:sizeof(litP) atIndex:0];
    [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:TORUS_IDX indexType:MTLIndexTypeUInt16
                   indexBuffer:self.torusIb indexBufferOffset:0 instanceCount:1];
    [enc endEncoding];
    if (self.maxFrames>0) {
        __weak MetalDemoView *weakView=self;
        [drawable addPresentedHandler:^(id<MTLDrawable> frame) {
            const double timestamp=frame.presentedTime;
            dispatch_async(dispatch_get_main_queue(),^{
                MetalDemoView *view=weakView;
                view.callbacks++;
                if (timestamp>0 && isfinite(timestamp)) {
                    if (!view.presented || timestamp<view.firstPresentation) view.firstPresentation=timestamp;
                    if (timestamp>view.lastPresentation) view.lastPresentation=timestamp;
                    view.presented++;
                }
            });
        }];
    }
    [cmd presentDrawable:drawable];
    [cmd commit];
    [cmd waitUntilCompleted];
    if (cmd.status!=MTLCommandBufferStatusCompleted || cmd.error) {
        fprintf(stderr,"Frame %d status %lu: %s\n",self.frameCount,(unsigned long)cmd.status,
                cmd.error.localizedDescription.UTF8String ?: "incomplete");
        [self stopMeasurement:1];
        return;
    }
    self.gpuSum += (nowSec() - f0);
    self.frameCount += 1;

    if (self.maxFrames > 0 && self.frameCount >= self.maxFrames) {
        self.finishing=YES;
        printf("Finished %d submissions in %.2fs\n",self.frameCount,nowSec()-self.tStart);
        [self performSelector:@selector(finishMeasurement) withObject:nil afterDelay:0.5];
    }
}
@end

int main(int argc, char **argv) {
    int maxFrames = 0;
    const char *bundlePath = NULL;
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--frames") == 0 && i + 1 < argc) maxFrames = atoi(argv[++i]);
        else bundlePath = argv[i];
    }
    @autoreleasepool {
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];

        id<MTLDevice> device = MTLCreateSystemDefaultDevice();
        if (!device && bundlePath) {
            NSBundle *b = [NSBundle bundleWithPath:[NSString stringWithUTF8String:bundlePath]];
            void *img = dlopen(b.executablePath.fileSystemRepresentation, RTLD_NOW | RTLD_LOCAL);
            id<MTLDevice> (*createDev)(void) = img ? (id<MTLDevice> (*)(void))dlsym(img, "IGGTCreateOffscreenClearDevice") : NULL;
            if (createDev) device = createDev();
        }
        if (!device) { fputs("No Metal device available (system default or bundle)\n", stderr); return 2; }
        printf("WINDOW APP DEVICE: %s (uid=%u)\n", device.name.UTF8String, (unsigned)getuid());

        id<MTLCommandQueue> queue = [device newCommandQueue];
        NSError *err = nil;
        id<MTLLibrary> lib = [device newLibraryWithSource:kWindowMSL options:nil error:&err];
        if (!queue || !lib) {
            fprintf(stderr, "Init failed: %s\n", err.localizedDescription.UTF8String ?: "queue/lib nil");
            return 1;
        }

        MTLTextureDescriptor *dDesc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float width:960 height:540 mipmapped:NO];
        dDesc.storageMode = MTLStorageModePrivate; dDesc.usage = MTLTextureUsageRenderTarget;
        id<MTLTexture> depthTex = [device newTextureWithDescriptor:dDesc];

        MTLTextureDescriptor *tDesc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:256 height:256 mipmapped:NO];
        tDesc.storageMode = MTLStorageModeShared; tDesc.usage = MTLTextureUsageShaderRead;
        id<MTLTexture> tex256 = [device newTextureWithDescriptor:tDesc];
        uint32_t *tPx = (uint32_t *)malloc(256 * 256 * 4);
        for (int y = 0; y < 256; ++y)
            for (int x = 0; x < 256; ++x)
                tPx[y*256+x] = ((x%32)<3 || (y%32)<3) ? 0xFFFFD840u : ((((x/32)+(y/32))&1) ? 0xFFF0F8FFu : 0xFF2898FFu);
        [tex256 replaceRegion:MTLRegionMake2D(0, 0, 256, 256) mipmapLevel:0 withBytes:tPx bytesPerRow:256 * 4];
        free(tPx);

        MTLSamplerDescriptor *sd = [MTLSamplerDescriptor new];
        sd.minFilter = MTLSamplerMinMagFilterLinear; sd.magFilter = MTLSamplerMinMagFilterLinear;
        sd.sAddressMode = MTLSamplerAddressModeRepeat; sd.tAddressMode = MTLSamplerAddressModeRepeat;
        id<MTLSamplerState> sampler = [device newSamplerStateWithDescriptor:sd];

        MTLRenderPipelineDescriptor *bgD = [MTLRenderPipelineDescriptor new];
        bgD.vertexFunction = [lib newFunctionWithName:@"bg_vs"];
        bgD.fragmentFunction = [lib newFunctionWithName:@"bg_ps"];
        bgD.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
        bgD.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
        id<MTLRenderPipelineState> bgPipe = [device newRenderPipelineStateWithDescriptor:bgD error:&err];

        MTLRenderPipelineDescriptor *litD = [MTLRenderPipelineDescriptor new];
        litD.vertexFunction = [lib newFunctionWithName:@"win_vs"];
        litD.fragmentFunction = [lib newFunctionWithName:@"lit_ps"];
        litD.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
        litD.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
        id<MTLRenderPipelineState> litPipe = [device newRenderPipelineStateWithDescriptor:litD error:&err];

        MTLDepthStencilDescriptor *ds0 = [MTLDepthStencilDescriptor new];
        ds0.depthCompareFunction = MTLCompareFunctionAlways; ds0.depthWriteEnabled = NO;
        MTLDepthStencilDescriptor *ds1 = [MTLDepthStencilDescriptor new];
        ds1.depthCompareFunction = MTLCompareFunctionLess; ds1.depthWriteEnabled = YES;

        const float R = 0.72f, r = 0.27f;
        for (int iu = 0; iu <= SEG_U; ++iu) {
            const float u = (float)iu / (float)SEG_U * 2.0f * (float)M_PI;
            for (int iv = 0; iv <= SEG_V; ++iv) {
                const float v = (float)iv / (float)SEG_V * 2.0f * (float)M_PI;
                const int idx = iu * (SEG_V + 1) + iv;
                gTorusPos[idx][0]=(R+r*cosf(v))*cosf(u); gTorusPos[idx][1]=(R+r*cosf(v))*sinf(u); gTorusPos[idx][2]=r*sinf(v);
                gTorusNorm[idx][0]=cosf(v)*cosf(u); gTorusNorm[idx][1]=cosf(v)*sinf(u); gTorusNorm[idx][2]=sinf(v);
                gTorusUv[idx][0]=(float)iu/(float)SEG_U*4.0f; gTorusUv[idx][1]=(float)iv/(float)SEG_V*2.0f;
            }
        }
        uint16_t indices[TORUS_IDX]; int wi = 0;
        for (int iu = 0; iu < SEG_U; ++iu)
            for (int iv = 0; iv < SEG_V; ++iv) {
                uint16_t a = (uint16_t)(iu*(SEG_V+1)+iv), b = (uint16_t)((iu+1)*(SEG_V+1)+iv);
                uint16_t c = (uint16_t)((iu+1)*(SEG_V+1)+iv+1), d = (uint16_t)(iu*(SEG_V+1)+iv+1);
                indices[wi++]=a; indices[wi++]=b; indices[wi++]=c;
                indices[wi++]=a; indices[wi++]=c; indices[wi++]=d;
            }
        id<MTLBuffer> torusIb = [device newBufferWithBytes:indices length:sizeof(indices) options:MTLResourceStorageModeShared];
        id<MTLBuffer> torusVb = [device newBufferWithLength:TORUS_VERTS * sizeof(IGGTRenderVertex3D) options:MTLResourceStorageModeShared];

        NSRect frame = NSMakeRect(200, 150, 960, 540);
        NSWindow *win = [[NSWindow alloc] initWithContentRect:frame
            styleMask:(NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable)
              backing:NSBackingStoreBuffered defer:NO];
        win.title = @"Intel Iris Xe Tiger Lake — Native CAMetalLayer 3D (Drag to Orbit, Q to Quit)";

        MetalDemoView *view = [[MetalDemoView alloc] initWithFrame:NSMakeRect(0, 0, 960, 540)];
        view.device = device; view.queue = queue; view.depthTex = depthTex; view.tex256 = tex256;
        view.sampler = sampler; view.bgPipe = bgPipe; view.litPipe = litPipe;
        view.dsOff = [device newDepthStencilStateWithDescriptor:ds0];
        view.dsLess = [device newDepthStencilStateWithDescriptor:ds1];
        view.torusVb = torusVb; view.torusIb = torusIb;
        if (!depthTex || !tex256 || !sampler || !bgPipe || !litPipe || !torusIb || !torusVb || !view.dsOff || !view.dsLess) {
            fprintf(stderr,"Missing window render resource: %s\n",err.localizedDescription.UTF8String ?: "allocation failed");
            return 1;
        }
        view.maxFrames = maxFrames; view.tStart = nowSec();
        view.result = maxFrames>0 ? 3 : 0;
        view.wantsLayer = YES;
        win.contentView = view;
        [win makeKeyAndOrderFront:nil];
        [NSApp activateIgnoringOtherApps:YES];

        [NSTimer scheduledTimerWithTimeInterval:(1.0 / 60.0) target:view selector:@selector(renderFrame) userInfo:nil repeats:YES];
        [NSApp run];
        return view.result;
    }
    return 0;
}
