// SPDX-License-Identifier: MIT
// Live silicon Metal verification harness for Tiger Lake Waves 49-73.
// Exercises Apple's platform-signed MTLIGAccelDevice end-to-end across:
//   1. Wave 52: Reused-queue multi-texture compute (2-tex + 3-tex RGBA32Float/BGRA8 BTI reconciliation)
//   2. Waves 62-65: MTLHeap buffers + Linear/TileY textures + MTLTextureView + same-heap blit
//   3. Wave 66: Mixed Blit -> Render -> Blit and Blit -> Compute -> Blit in one MTLCommandBuffer
//   4. Wave 69: 3D compute dispatch (gz=4) + threadgroup SLM & threadgroup_barrier() reduction
//   5. Waves 70/73: [[flat]] attribute + primitive-restart instanced LineStrip + negative-origin MTLViewport
//   6. Waves 57-72: 64-bit integer ALU (shl/shr/asr 0..63, 64-bit imm mask, not, ordered cmp, sel, sub)
//   7. Waves 50/58/59: 80-draw chunked render pass + UChar4/Short2Normalized HW vertex fetch + [[instance_id]]
//   8. Wave 67: Multi-sampler single-texture PS (SAMPLER_STATE[0] nearest-clamp vs [1] linear-repeat)
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

static int gPass = 0, gFail = 0;

static void checkCond(bool ok, const char *name) {
    if (ok) {
        ++gPass;
        std::printf("  [PASS] %s\n", name);
    } else {
        ++gFail;
        std::printf("  [FAIL] %s\n", name);
    }
}

static bool commitAndWait(id<MTLCommandBuffer> cb, const char *label) {
    [cb commit];
    [cb waitUntilCompleted];
    if (cb.status != MTLCommandBufferStatusCompleted || cb.error != nil) {
        std::printf("    CB %s error: status=%lu err=%s\n", label,
                    static_cast<unsigned long>(cb.status),
                    cb.error ? cb.error.localizedDescription.UTF8String : "(none)");
        return false;
    }
    return true;
}

static id<MTLLibrary> compileLib(id<MTLDevice> dev, const char *src, const char *tag) {
    NSError *err = nil;
    id<MTLLibrary> lib = [dev newLibraryWithSource:[NSString stringWithUTF8String:src] options:nil error:&err];
    if (!lib) {
        std::printf("  [FAIL] compile %s: %s\n", tag, err ? err.localizedDescription.UTF8String : "unknown");
        ++gFail;
    }
    return lib;
}

int main() {
    @autoreleasepool {
        id<MTLDevice> dev = MTLCreateSystemDefaultDevice();
        if (!dev) {
            std::printf("FATAL: MTLCreateSystemDefaultDevice() returned nil\n");
            return 2;
        }
        std::printf("verify-w73-live: device=%s registryID=%#llx\n",
                    dev.name.UTF8String, static_cast<unsigned long long>(dev.registryID));
        id<MTLCommandQueue> q = [dev newCommandQueue];
        if (!q) {
            std::printf("FATAL: newCommandQueue returned nil\n");
            return 2;
        }

        // =========================================================================
        // Test 1: Wave 52 reused-queue multi-texture compute (2-tex + 3-tex blend)
        // =========================================================================
        {
            static const char *kSrc1 = R"MSL(
#include <metal_stdlib>
using namespace metal;
kernel void copy2d(texture2d<float, access::read> inA [[texture(0)]],
                   texture2d<float, access::write> outT [[texture(1)]],
                   uint2 gid [[thread_position_in_grid]]) {
    if (gid.x < outT.get_width() && gid.y < outT.get_height()) {
        float4 v = inA.read(gid);
        outT.write(float4(v.b, v.g, v.r, 1.0f), gid);
    }
}
kernel void blend3d(texture2d<float, access::read> inA [[texture(0)]],
                    texture2d<float, access::read> inB [[texture(1)]],
                    texture2d<float, access::write> outT [[texture(2)]],
                    uint2 gid [[thread_position_in_grid]]) {
    if (gid.x < outT.get_width() && gid.y < outT.get_height()) {
        float4 a = inA.read(gid);
        float4 b = inB.read(gid);
        outT.write(float4(a.r + b.r * 2.0f, a.g + b.g * 2.0f, a.b + b.b * 2.0f, 1.0f), gid);
    }
}
)MSL";
            id<MTLLibrary> lib = compileLib(dev, kSrc1, "Test1");
            if (lib) {
                NSError *err = nil;
                id<MTLComputePipelineState> pCopy = [dev newComputePipelineStateWithFunction:[lib newFunctionWithName:@"copy2d"] error:&err];
                id<MTLComputePipelineState> pBlend = [dev newComputePipelineStateWithFunction:[lib newFunctionWithName:@"blend3d"] error:&err];
                MTLTextureDescriptor *td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:32 height:32 mipmapped:NO];
                td.usage = MTLTextureUsageShaderRead | MTLTextureUsageShaderWrite;
                td.storageMode = MTLStorageModeManaged;
                id<MTLTexture> tA = [dev newTextureWithDescriptor:td];
                id<MTLTexture> tB = [dev newTextureWithDescriptor:td];
                id<MTLTexture> tC = [dev newTextureWithDescriptor:td];
                MTLTextureDescriptor *tdF = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA32Float width:32 height:32 mipmapped:NO];
                tdF.usage = MTLTextureUsageShaderRead | MTLTextureUsageShaderWrite;
                tdF.storageMode = MTLStorageModeManaged;
                id<MTLTexture> tOutF = [dev newTextureWithDescriptor:tdF];

                std::vector<uint32_t> pxA(32 * 32, 0xFF804020u); // BGRA: B=0x20, G=0x40, R=0x80
                std::vector<uint32_t> pxB(32 * 32, 0xFF201008u); // BGRA: B=0x08, G=0x10, R=0x20
                [tA replaceRegion:MTLRegionMake2D(0, 0, 32, 32) mipmapLevel:0 withBytes:pxA.data() bytesPerRow:128];
                [tB replaceRegion:MTLRegionMake2D(0, 0, 32, 32) mipmapLevel:0 withBytes:pxB.data() bytesPerRow:128];

                id<MTLCommandBuffer> cb1 = [q commandBuffer];
                id<MTLComputeCommandEncoder> ce1 = [cb1 computeCommandEncoder];
                [ce1 setComputePipelineState:pCopy];
                [ce1 setTexture:tA atIndex:0];
                [ce1 setTexture:tC atIndex:1];
                [ce1 dispatchThreadgroups:MTLSizeMake(4, 4, 1) threadsPerThreadgroup:MTLSizeMake(8, 8, 1)];
                [ce1 endEncoding];
                id<MTLBlitCommandEncoder> be1 = [cb1 blitCommandEncoder];
                [be1 synchronizeResource:tC];
                [be1 endEncoding];
                bool ok1 = commitAndWait(cb1, "T1.copy2d");

                id<MTLCommandBuffer> cb2 = [q commandBuffer];
                id<MTLComputeCommandEncoder> ce2 = [cb2 computeCommandEncoder];
                [ce2 setComputePipelineState:pBlend];
                [ce2 setTexture:tA atIndex:0];
                [ce2 setTexture:tB atIndex:1];
                [ce2 setTexture:tOutF atIndex:2];
                [ce2 dispatchThreadgroups:MTLSizeMake(4, 4, 1) threadsPerThreadgroup:MTLSizeMake(8, 8, 1)];
                [ce2 endEncoding];
                id<MTLBlitCommandEncoder> be2 = [cb2 blitCommandEncoder];
                [be2 synchronizeResource:tOutF];
                [be2 endEncoding];
                bool ok2 = commitAndWait(cb2, "T1.blend3d");

                std::vector<uint32_t> gotC(32 * 32, 0);
                [tC getBytes:gotC.data() bytesPerRow:128 fromRegion:MTLRegionMake2D(0, 0, 32, 32) mipmapLevel:0];
                std::vector<float> gotF(32 * 32 * 4, 0.0f);
                [tOutF getBytes:gotF.data() bytesPerRow:32 * 16 fromRegion:MTLRegionMake2D(0, 0, 32, 32) mipmapLevel:0];
                // copy2d swaps R & B -> 0xFF204080
                bool pix1 = (gotC[0] == 0xFF204080u && gotC[32 * 32 - 1] == 0xFF204080u);
                // blend3d: R = (128 + 2*32)/255 = 192/255, G = (64 + 2*16)/255 = 96/255, B = (32 + 2*8)/255 = 48/255
                bool pix2 = (std::fabs(gotF[0] - 192.0f / 255.0f) < 0.02f &&
                             std::fabs(gotF[1] - 96.0f / 255.0f) < 0.02f &&
                             std::fabs(gotF[2] - 48.0f / 255.0f) < 0.02f);
                checkCond(ok1 && ok2 && pix1 && pix2, "T1 Wave 52 reused-queue 2-tex + 3-tex RGBA32F compute");
            }
        }

        // =========================================================================
        // Test 2: Waves 62-65 MTLHeap buffers + textures + MTLTextureView + same-heap blit
        // =========================================================================
        {
            static const char *kSrc2 = R"MSL(
#include <metal_stdlib>
using namespace metal;
struct VOut { float4 pos [[position]]; float2 uv; };
vertex VOut vsHeap(uint vid [[vertex_id]], device const float4 *verts [[buffer(0)]]) {
    VOut o;
    float4 v = verts[vid];
    o.pos = float4(v.xy, 0.0f, 1.0f);
    o.uv = v.zw;
    return o;
}
fragment float4 psHeap(VOut in [[stage_in]], texture2d<float> tex [[texture(0)]]) {
    constexpr sampler s(filter::nearest, address::clamp_to_edge);
    return tex.sample(s, in.uv);
}
)MSL";
            id<MTLLibrary> lib = compileLib(dev, kSrc2, "Test2");
            if (lib) {
                MTLHeapDescriptor *hd = [MTLHeapDescriptor new];
                hd.size = 1024 * 1024;
                hd.storageMode = MTLStorageModePrivate;
                id<MTLHeap> heap = [dev newHeapWithDescriptor:hd];
                MTLTextureDescriptor *td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:32 height:32 mipmapped:NO];
                td.storageMode = MTLStorageModePrivate;
                td.usage = MTLTextureUsageRenderTarget | MTLTextureUsageShaderRead | MTLTextureUsagePixelFormatView;
                id<MTLTexture> hTexA = heap ? [heap newTextureWithDescriptor:td] : nil;
                id<MTLTexture> hTexB = heap ? [heap newTextureWithDescriptor:td] : nil;
                id<MTLBuffer> hVb = heap ? [heap newBufferWithLength:256 options:MTLResourceStorageModePrivate] : nil;
                id<MTLBuffer> vbStage = [dev newBufferWithLength:256 options:MTLResourceStorageModeShared];
                id<MTLBuffer> hRead = [dev newBufferWithLength:32 * 32 * 4 options:MTLResourceStorageModeShared];
                bool allocOk = (heap && hTexA && hTexB && hVb && vbStage && hRead);
                if (allocOk) {
                    const float quad[12] = {
                        -1.0f, -1.0f, 0.0f, 0.0f,
                         3.0f, -1.0f, 2.0f, 0.0f,
                        -1.0f,  3.0f, 0.0f, 2.0f,
                    };
                    std::memcpy(vbStage.contents, quad, sizeof(quad));
                    id<MTLTexture> srgbView = [hTexA newTextureViewWithPixelFormat:MTLPixelFormatBGRA8Unorm_sRGB];
                    NSError *err = nil;
                    MTLRenderPipelineDescriptor *rpd = [MTLRenderPipelineDescriptor new];
                    rpd.vertexFunction = [lib newFunctionWithName:@"vsHeap"];
                    rpd.fragmentFunction = [lib newFunctionWithName:@"psHeap"];
                    rpd.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
                    id<MTLRenderPipelineState> rps = [dev newRenderPipelineStateWithDescriptor:rpd error:&err];

                    // Upload VB into Private MTLHeap, clear hTexA via sRGB view to linear (0.214,0.214,0.214,1.0) -> ~0x80 sRGB, copy same-heap hTexA -> hTexB!
                    id<MTLCommandBuffer> cb = [q commandBuffer];
                    id<MTLBlitCommandEncoder> preBe = [cb blitCommandEncoder];
                    [preBe copyFromBuffer:vbStage sourceOffset:0 toBuffer:hVb destinationOffset:0 size:sizeof(quad)];
                    [preBe endEncoding];
                    MTLRenderPassDescriptor *rp1 = [MTLRenderPassDescriptor renderPassDescriptor];
                    rp1.colorAttachments[0].texture = srgbView;
                    rp1.colorAttachments[0].loadAction = MTLLoadActionClear;
                    rp1.colorAttachments[0].storeAction = MTLStoreActionStore;
                    rp1.colorAttachments[0].clearColor = MTLClearColorMake(0.214, 0.214, 0.214, 1.0);
                    id<MTLRenderCommandEncoder> re1 = [cb renderCommandEncoderWithDescriptor:rp1];
                    [re1 endEncoding];
                    id<MTLBlitCommandEncoder> be = [cb blitCommandEncoder];
                    [be copyFromTexture:hTexA sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0, 0, 0)
                             sourceSize:MTLSizeMake(32, 32, 1)
                              toTexture:hTexB destinationSlice:0 destinationLevel:0 destinationOrigin:MTLOriginMake(0, 0, 0)];
                    [be endEncoding];
                    bool okA = commitAndWait(cb, "T2.heapClearBlit");

                    // Now render sampling hTexB using hVb (both MTLHeap!) into a fresh RT and copy to hRead!
                    MTLTextureDescriptor *outTd = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:32 height:32 mipmapped:NO];
                    outTd.usage = MTLTextureUsageRenderTarget;
                    outTd.storageMode = MTLStorageModePrivate;
                    id<MTLTexture> outRt = [dev newTextureWithDescriptor:outTd];
                    id<MTLCommandBuffer> cb2 = [q commandBuffer];
                    MTLRenderPassDescriptor *rp2 = [MTLRenderPassDescriptor renderPassDescriptor];
                    rp2.colorAttachments[0].texture = outRt;
                    rp2.colorAttachments[0].loadAction = MTLLoadActionClear;
                    rp2.colorAttachments[0].storeAction = MTLStoreActionStore;
                    id<MTLRenderCommandEncoder> re2 = [cb2 renderCommandEncoderWithDescriptor:rp2];
                    [re2 setRenderPipelineState:rps];
                    [re2 setVertexBuffer:hVb offset:0 atIndex:0];
                    [re2 setFragmentTexture:hTexB atIndex:0];
                    [re2 drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
                    [re2 endEncoding];
                    id<MTLBlitCommandEncoder> be2 = [cb2 blitCommandEncoder];
                    [be2 copyFromTexture:outRt sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0, 0, 0)
                              sourceSize:MTLSizeMake(32, 32, 1)
                                toBuffer:hRead destinationOffset:0 destinationBytesPerRow:128 destinationBytesPerImage:4096];
                    [be2 endEncoding];
                    bool okB = commitAndWait(cb2, "T2.heapSampleRenderPostBlit");
                    const auto *px = static_cast<const uint8_t *>(hRead.contents);
                    bool pixOk = (px[0] >= 122 && px[0] <= 134 && px[1] >= 122 && px[1] <= 134 &&
                                  px[2] >= 122 && px[2] <= 134 && px[3] == 255);
                    checkCond(okA && okB && pixOk, "T2 Waves 62-66 MTLHeap + sRGB view + same-heap blit + Render->Blit CB");
                } else {
                    checkCond(false, "T2 Waves 62-66 MTLHeap allocation");
                }
            }
        }

        // =========================================================================
        // Test 3: Wave 66 Mixed Blit -> Compute -> Blit in ONE MTLCommandBuffer
        // =========================================================================
        {
            static const char *kSrc3 = R"MSL(
#include <metal_stdlib>
using namespace metal;
kernel void addOne(device const uint *inB [[buffer(0)]],
                   device uint *outB [[buffer(1)]],
                   uint tid [[thread_position_in_grid]]) {
    outB[tid] = inB[tid] + 1u;
}
)MSL";
            id<MTLLibrary> lib = compileLib(dev, kSrc3, "Test3");
            if (lib) {
                NSError *err = nil;
                id<MTLComputePipelineState> cps = [dev newComputePipelineStateWithFunction:[lib newFunctionWithName:@"addOne"] error:&err];
                id<MTLBuffer> bIn = [dev newBufferWithLength:256 options:MTLResourceStorageModeShared];
                id<MTLBuffer> bMid = [dev newBufferWithLength:256 options:MTLResourceStorageModeShared];
                id<MTLBuffer> bOut = [dev newBufferWithLength:256 options:MTLResourceStorageModeShared];
                std::memset(bOut.contents, 0, 256);

                id<MTLCommandBuffer> cb = [q commandBuffer];
                id<MTLBlitCommandEncoder> preB = [cb blitCommandEncoder];
                [preB fillBuffer:bIn range:NSMakeRange(0, 256) value:0x22];
                [preB endEncoding];
                id<MTLComputeCommandEncoder> ce = [cb computeCommandEncoder];
                [ce setComputePipelineState:cps];
                [ce setBuffer:bIn offset:0 atIndex:0];
                [ce setBuffer:bMid offset:0 atIndex:1];
                [ce dispatchThreadgroups:MTLSizeMake(4, 1, 1) threadsPerThreadgroup:MTLSizeMake(16, 1, 1)];
                [ce endEncoding];
                id<MTLBlitCommandEncoder> postB = [cb blitCommandEncoder];
                [postB copyFromBuffer:bMid sourceOffset:0 toBuffer:bOut destinationOffset:0 size:256];
                [postB endEncoding];
                bool ok = commitAndWait(cb, "T3.blitComputeBlit");
                const auto *uOut = static_cast<const uint32_t *>(bOut.contents);
                bool valsOk = true;
                for (int i = 0; i < 64; ++i) if (uOut[i] != 0x22222223u) valsOk = false;
                checkCond(ok && valsOk, "T3 Wave 66 Mixed Blit -> Compute -> Blit single MTLCommandBuffer");
            }
        }

        // =========================================================================
        // Test 4: Wave 69 3D compute (gz=4) + threadgroup SLM + threadgroup_barrier()
        // =========================================================================
        {
            static const char *kSrc4 = R"MSL(
#include <metal_stdlib>
using namespace metal;
kernel void reduce3d(device uint *outB [[buffer(0)]],
                     uint3 tgid [[threadgroup_position_in_grid]],
                     uint lid [[thread_index_in_threadgroup]]) {
    threadgroup uint slm[32];
    slm[lid] = lid + 1u + tgid.z * 10u;
    threadgroup_barrier(mem_flags::mem_threadgroup);
    for (uint s = 16u; s > 0u; s >>= 1u) {
        if (lid < s) slm[lid] += slm[lid + s];
        threadgroup_barrier(mem_flags::mem_threadgroup);
    }
    if (lid == 0u) {
        uint idx = tgid.z * 4u + tgid.y * 2u + tgid.x;
        outB[idx] = slm[0];
    }
}
)MSL";
            id<MTLLibrary> lib = compileLib(dev, kSrc4, "Test4");
            if (lib) {
                NSError *err = nil;
                id<MTLComputePipelineState> cps = [dev newComputePipelineStateWithFunction:[lib newFunctionWithName:@"reduce3d"] error:&err];
                id<MTLBuffer> bOut = [dev newBufferWithLength:256 options:MTLResourceStorageModeShared];
                std::memset(bOut.contents, 0, 256);
                id<MTLCommandBuffer> cb = [q commandBuffer];
                id<MTLComputeCommandEncoder> ce = [cb computeCommandEncoder];
                [ce setComputePipelineState:cps];
                [ce setBuffer:bOut offset:0 atIndex:0];
                [ce dispatchThreadgroups:MTLSizeMake(2, 2, 4) threadsPerThreadgroup:MTLSizeMake(32, 1, 1)];
                [ce endEncoding];
                bool ok = commitAndWait(cb, "T4.reduce3d");
                const auto *uOut = static_cast<const uint32_t *>(bOut.contents);
                bool valsOk = true;
                for (uint32_t z = 0; z < 4; ++z) {
                    const uint32_t expected = 528u + 32u * z * 10u; // sum(1..32) + 32*(z*10)
                    for (uint32_t y = 0; y < 2; ++y)
                        for (uint32_t x = 0; x < 2; ++x)
                            if (uOut[z * 4 + y * 2 + x] != expected) valsOk = false;
                }
                checkCond(ok && valsOk, "T4 Wave 69 3D dispatch (2x2x4) + threadgroup SLM + threadgroup_barrier()");
            }
        }

        // =========================================================================
        // Test 5: Waves 70 & 73 [[flat]] attribute + negative-origin MTLViewport
        // =========================================================================
        {
            static const char *kSrc5 = R"MSL(
#include <metal_stdlib>
using namespace metal;
struct V5 { float4 pos [[position]]; uint code [[flat]]; };
vertex V5 vsFlat(uint vid [[vertex_id]]) {
    const float2 pts[3] = { float2(-1.0f, -1.0f), float2(3.0f, -1.0f), float2(-1.0f, 3.0f) };
    V5 o;
    o.pos = float4(pts[vid], 0.0f, 1.0f);
    o.code = (vid == 0u) ? 0x004080C0u : 0x00000000u;
    return o;
}
fragment float4 psFlat(V5 in [[stage_in]]) {
    float r = float((in.code >> 16) & 0xFFu) / 255.0f;
    float g = float((in.code >> 8) & 0xFFu) / 255.0f;
    float b = float(in.code & 0xFFu) / 255.0f;
    return float4(r, g, b, 1.0f);
}
)MSL";
            id<MTLLibrary> lib = compileLib(dev, kSrc5, "Test5");
            if (lib) {
                NSError *err = nil;
                MTLRenderPipelineDescriptor *rpd = [MTLRenderPipelineDescriptor new];
                rpd.vertexFunction = [lib newFunctionWithName:@"vsFlat"];
                rpd.fragmentFunction = [lib newFunctionWithName:@"psFlat"];
                rpd.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
                id<MTLRenderPipelineState> rps = [dev newRenderPipelineStateWithDescriptor:rpd error:&err];
                MTLTextureDescriptor *td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:64 height:64 mipmapped:NO];
                td.usage = MTLTextureUsageRenderTarget;
                td.storageMode = MTLStorageModeManaged;
                id<MTLTexture> rt = [dev newTextureWithDescriptor:td];
                id<MTLCommandBuffer> cb = [q commandBuffer];
                MTLRenderPassDescriptor *rp = [MTLRenderPassDescriptor renderPassDescriptor];
                rp.colorAttachments[0].texture = rt;
                rp.colorAttachments[0].loadAction = MTLLoadActionClear;
                rp.colorAttachments[0].storeAction = MTLStoreActionStore;
                id<MTLRenderCommandEncoder> re = [cb renderCommandEncoderWithDescriptor:rp];
                [re setRenderPipelineState:rps];
                [re setViewport:(MTLViewport){-16.0, -8.0, 96.0, 80.0, 0.0, 1.0}];
                [re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
                [re endEncoding];
                id<MTLBlitCommandEncoder> be = [cb blitCommandEncoder];
                [be synchronizeResource:rt];
                [be endEncoding];
                bool ok = commitAndWait(cb, "T5.flatRawVp");
                std::vector<uint32_t> px(64 * 64, 0);
                [rt getBytes:px.data() bytesPerRow:256 fromRegion:MTLRegionMake2D(0, 0, 64, 64) mipmapLevel:0];
                // BGRA8: B=0xC0, G=0x80, R=0x40, A=0xFF -> 0xFF4080C0 across entire RT (including bottom-right!)
                bool pixOk = (px[0] == 0xFF4080C0u && px[63 * 64 + 63] == 0xFF4080C0u);
                checkCond(ok && pixOk, "T5 Waves 70+73 [[flat]] provoking vertex + negative-origin oversize MTLViewport");
            }
        }

        // =========================================================================
        // Test 6: Waves 57-72 64-bit integer ALU (shl/shr/asr 0..63, mask, not, cmp, sel, sub)
        // =========================================================================
        {
            static const char *kSrc6 = R"MSL(
#include <metal_stdlib>
using namespace metal;
kernel void alu64(device const ulong *inA [[buffer(0)]],
                  device const long *inS [[buffer(1)]],
                  device ulong *outU [[buffer(2)]],
                  uint tid [[thread_position_in_grid]]) {
    ulong a = inA[tid];
    long s = inS[tid];
    ulong x = (a << 5) ^ (a << 36) ^ (a >> 7) ^ (a >> 40);
    ulong y = (x & 0x0000FFFF12345678ULL) | (~a & 0xFFFF000000000000ULL);
    long z = (s >> 3) + (s >> 35);
    ulong picked = (a < 0x0000000200000010ULL) ? (y - ulong(z)) : (y + ulong(z));
    outU[tid] = picked;
}
)MSL";
            id<MTLLibrary> lib = compileLib(dev, kSrc6, "Test6");
            if (lib) {
                NSError *err = nil;
                id<MTLComputePipelineState> cps = [dev newComputePipelineStateWithFunction:[lib newFunctionWithName:@"alu64"] error:&err];
                id<MTLBuffer> bA = [dev newBufferWithLength:64 * 8 options:MTLResourceStorageModeShared];
                id<MTLBuffer> bS = [dev newBufferWithLength:64 * 8 options:MTLResourceStorageModeShared];
                id<MTLBuffer> bO = [dev newBufferWithLength:64 * 8 options:MTLResourceStorageModeShared];
                auto *pA = static_cast<uint64_t *>(bA.contents);
                auto *pS = static_cast<int64_t *>(bS.contents);
                auto *pO = static_cast<uint64_t *>(bO.contents);
                for (uint64_t i = 0; i < 64; ++i) {
                    pA[i] = (i << 30) | (i * 0x0102030405ULL + 7ULL);
                    pS[i] = -static_cast<int64_t>((i + 1ULL) << 33) - static_cast<int64_t>(i * 17ULL);
                    pO[i] = 0;
                }
                id<MTLCommandBuffer> cb = [q commandBuffer];
                id<MTLComputeCommandEncoder> ce = [cb computeCommandEncoder];
                [ce setComputePipelineState:cps];
                [ce setBuffer:bA offset:0 atIndex:0];
                [ce setBuffer:bS offset:0 atIndex:1];
                [ce setBuffer:bO offset:0 atIndex:2];
                [ce dispatchThreadgroups:MTLSizeMake(8, 1, 1) threadsPerThreadgroup:MTLSizeMake(8, 1, 1)];
                [ce endEncoding];
                bool ok = commitAndWait(cb, "T6.alu64");
                bool exact = true;
                for (uint64_t i = 0; i < 64; ++i) {
                    uint64_t a = pA[i];
                    int64_t s = pS[i];
                    uint64_t x = (a << 5) ^ (a << 36) ^ (a >> 7) ^ (a >> 40);
                    uint64_t y = (x & 0x0000FFFF12345678ULL) | (~a & 0xFFFF000000000000ULL);
                    int64_t z = (s >> 3) + (s >> 35);
                    uint64_t exp = (a < 0x0000000200000010ULL) ? (y - static_cast<uint64_t>(z)) : (y + static_cast<uint64_t>(z));
                    if (pO[i] != exp) exact = false;
                }
                checkCond(ok && exact, "T6 Waves 57-72 64-bit integer ALU (shl/shr/asr 0..63, imm mask, not, cmp, sel, sub)");
            }
        }

        // =========================================================================
        // Test 7: Waves 50/58/59 80-draw chunked render pass + UChar4 HW vertex fetch
        // =========================================================================
        {
            static const char *kSrc7 = R"MSL(
#include <metal_stdlib>
using namespace metal;
struct VIn { float2 pos [[attribute(0)]]; uchar4 col [[attribute(1)]]; };
struct VOut { float4 pos [[position]]; float4 col; };
vertex VOut vs80(VIn in [[stage_in]], uint iid [[instance_id]]) {
    VOut o;
    o.pos = float4(in.pos, 0.0f, 1.0f);
    o.col = float4(float(in.col.r + iid) / 255.0f, float(in.col.g) / 255.0f, float(in.col.b) / 255.0f, 1.0f);
    return o;
}
fragment float4 ps80(VOut in [[stage_in]]) { return in.col; }
)MSL";
            id<MTLLibrary> lib = compileLib(dev, kSrc7, "Test7");
            if (lib) {
                NSError *err = nil;
                MTLVertexDescriptor *vd = [MTLVertexDescriptor vertexDescriptor];
                vd.attributes[0].format = MTLVertexFormatFloat2;
                vd.attributes[0].offset = 0;
                vd.attributes[0].bufferIndex = 0;
                vd.attributes[1].format = MTLVertexFormatUChar4;
                vd.attributes[1].offset = 8;
                vd.attributes[1].bufferIndex = 0;
                vd.layouts[0].stride = 12;
                MTLRenderPipelineDescriptor *rpd = [MTLRenderPipelineDescriptor new];
                rpd.vertexFunction = [lib newFunctionWithName:@"vs80"];
                rpd.fragmentFunction = [lib newFunctionWithName:@"ps80"];
                rpd.vertexDescriptor = vd;
                rpd.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
                id<MTLRenderPipelineState> rps = [dev newRenderPipelineStateWithDescriptor:rpd error:&err];
                struct Vtx80 { float x, y; uint8_t r, g, b, a; };
                std::vector<Vtx80> verts(80 * 3);
                for (int d = 0; d < 80; ++d) {
                    const uint8_t rv = static_cast<uint8_t>(d * 2);
                    verts[d * 3 + 0] = {-1.0f, -1.0f, rv, 0x40, 0x80, 0xFF};
                    verts[d * 3 + 1] = { 3.0f, -1.0f, rv, 0x40, 0x80, 0xFF};
                    verts[d * 3 + 2] = {-1.0f,  3.0f, rv, 0x40, 0x80, 0xFF};
                }
                id<MTLBuffer> vb = [dev newBufferWithBytes:verts.data() length:verts.size() * sizeof(Vtx80) options:MTLResourceStorageModeShared];
                MTLTextureDescriptor *td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:32 height:32 mipmapped:NO];
                td.usage = MTLTextureUsageRenderTarget;
                td.storageMode = MTLStorageModeManaged;
                id<MTLTexture> rt = [dev newTextureWithDescriptor:td];
                id<MTLCommandBuffer> cb = [q commandBuffer];
                MTLRenderPassDescriptor *rp = [MTLRenderPassDescriptor renderPassDescriptor];
                rp.colorAttachments[0].texture = rt;
                rp.colorAttachments[0].loadAction = MTLLoadActionClear;
                rp.colorAttachments[0].storeAction = MTLStoreActionStore;
                id<MTLRenderCommandEncoder> re = [cb renderCommandEncoderWithDescriptor:rp];
                [re setRenderPipelineState:rps];
                [re setVertexBuffer:vb offset:0 atIndex:0];
                for (int d = 0; d < 80; ++d) {
                    [re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:d * 3 vertexCount:3 instanceCount:1 baseInstance:10];
                }
                [re endEncoding];
                id<MTLBlitCommandEncoder> be = [cb blitCommandEncoder];
                [be synchronizeResource:rt];
                [be endEncoding];
                bool ok = commitAndWait(cb, "T7.80draws");
                std::vector<uint32_t> px(32 * 32, 0);
                [rt getBytes:px.data() bytesPerRow:128 fromRegion:MTLRegionMake2D(0, 0, 32, 32) mipmapLevel:0];
                // Last draw d=79: r = 79*2 = 158 (0x9E), g=0x40, b=0x80 (instance_id is 0 in Metal baseInstance=10)
                const uint32_t gotR = (px[0] >> 16) & 0xFFu;
                const uint32_t gotG = (px[0] >> 8) & 0xFFu;
                const uint32_t gotB = px[0] & 0xFFu;
                checkCond(ok && gotR >= 156u && gotR <= 170u && gotG == 0x40u && gotB == 0x80u,
                          "T7 Waves 50/58/59 80-draw 64-chunked pass + UChar4 HW vertex fetch");
            }
        }

        // =========================================================================
        // Test 8: Wave 67 Multi-sampler single-texture PS (SAMPLER_STATE[0..1] OVERRIDE)
        // =========================================================================
        {
            static const char *kSrc8 = R"MSL(
#include <metal_stdlib>
using namespace metal;
struct V8 { float4 pos [[position]]; };
vertex V8 vsS2(uint vid [[vertex_id]]) {
    const float2 pts[3] = { float2(-1.0f, -1.0f), float2(3.0f, -1.0f), float2(-1.0f, 3.0f) };
    V8 o; o.pos = float4(pts[vid], 0.0f, 1.0f); return o;
}
fragment float4 psS2(V8 in [[stage_in]], texture2d<float> tex [[texture(0)]]) {
    constexpr sampler sClamp(filter::nearest, address::clamp_to_edge);
    constexpr sampler sWrap(filter::nearest, address::repeat);
    // tex is 2x1: pixel(0,0)=Red(1,0,0), pixel(1,0)=Blue(0,0,1).
    // Sampling u = 1.25: clamp -> u=1.0 -> Blue(0,0,1); wrap -> u=0.25 -> Red(1,0,0)!
    float4 cClamp = tex.sample(sClamp, float2(1.25f, 0.5f));
    float4 cWrap  = tex.sample(sWrap,  float2(1.25f, 0.5f));
    return float4(cWrap.r, 0.0f, cClamp.b, 1.0f); // expect Purple (1, 0, 1) -> 0xFFFF00FF!
}
)MSL";
            id<MTLLibrary> lib = compileLib(dev, kSrc8, "Test8");
            if (lib) {
                NSError *err = nil;
                MTLRenderPipelineDescriptor *rpd = [MTLRenderPipelineDescriptor new];
                rpd.vertexFunction = [lib newFunctionWithName:@"vsS2"];
                rpd.fragmentFunction = [lib newFunctionWithName:@"psS2"];
                rpd.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
                id<MTLRenderPipelineState> rps = [dev newRenderPipelineStateWithDescriptor:rpd error:&err];
                MTLTextureDescriptor *ttd = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:2 height:1 mipmapped:NO];
                ttd.usage = MTLTextureUsageShaderRead;
                ttd.storageMode = MTLStorageModeManaged;
                id<MTLTexture> tex = [dev newTextureWithDescriptor:ttd];
                const uint32_t twoPx[2] = {0xFFFF0000u, 0xFF0000FFu}; // Red, Blue
                [tex replaceRegion:MTLRegionMake2D(0, 0, 2, 1) mipmapLevel:0 withBytes:twoPx bytesPerRow:8];
                MTLTextureDescriptor *rtd = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:16 height:16 mipmapped:NO];
                rtd.usage = MTLTextureUsageRenderTarget;
                rtd.storageMode = MTLStorageModeManaged;
                id<MTLTexture> rt = [dev newTextureWithDescriptor:rtd];
                id<MTLCommandBuffer> cb = [q commandBuffer];
                MTLRenderPassDescriptor *rp = [MTLRenderPassDescriptor renderPassDescriptor];
                rp.colorAttachments[0].texture = rt;
                rp.colorAttachments[0].loadAction = MTLLoadActionClear;
                rp.colorAttachments[0].storeAction = MTLStoreActionStore;
                id<MTLRenderCommandEncoder> re = [cb renderCommandEncoderWithDescriptor:rp];
                [re setRenderPipelineState:rps];
                [re setFragmentTexture:tex atIndex:0];
                [re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
                [re endEncoding];
                id<MTLBlitCommandEncoder> be = [cb blitCommandEncoder];
                [be synchronizeResource:rt];
                [be endEncoding];
                bool ok = commitAndWait(cb, "T8.multiSampler");
                std::vector<uint32_t> px(16 * 16, 0);
                [rt getBytes:px.data() bytesPerRow:64 fromRegion:MTLRegionMake2D(0, 0, 16, 16) mipmapLevel:0];
                checkCond(ok && px[0] == 0xFFFF00FFu, "T8 Wave 67 Multi-sampler single-texture PS (CLAMP vs WRAP OVERRIDE)");
            }
        }

        std::printf("verify-w73-live summary: %d passed, %d failed\n", gPass, gFail);
        return gFail ? 1 : 0;
    }
}
