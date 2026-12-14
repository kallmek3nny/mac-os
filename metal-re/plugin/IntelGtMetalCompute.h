#import <Metal/Metal.h>
#import "IntelGtImageKernels.h"
#include <IOKit/IOKitLib.h>
#include <IOSurface/IOSurface.h>
#include "IntelGtBlitABI.h"
#include "IntelGtRcsTriangleABI.h"
#include "IntelGtRcs3dRenderABI.h"
#include "IntelGtRcs3dHighResABI.h"
#include "IntelGtRcsFullMetalABI.h"

enum { IGGT_METAL_THREADGROUP_WIDTH = 16 };
enum {
    IGGT_METAL_COUNTED_SQUARE = 1u,
    IGGT_METAL_ABSOLUTE = 2u,
    IGGT_METAL_OFFSCREEN_CLEAR = 4u,
    IGGT_METAL_OFFSCREEN_TRIANGLE = 8u,
    IGGT_METAL_RCS_TRIANGLE = 16u,
    IGGT_METAL_RCS_RENDER_PASS = 32u,
    IGGT_METAL_RCS_HIGHRES = 64u,
    IGGT_METAL_RCS_LIVE_PRESENT = 128u,
    IGGT_METAL_RCS_FULL_METAL = 256u,
    IGGT_METAL_RCS_FULL_COMPUTE = 512u,
    IGGT_METAL_RCS_MULTI_CLIENT = 1024u
};

// Exact source for the precompiled kernels. Other shaders are unsupported.
#define IGGT_METAL_SQUARE_SOURCE @\
    "#include <metal_stdlib>\n" \
    "using namespace metal;\n" \
    "kernel void iggt_square(device const int *input [[buffer(0)]], " \
    "device uint *output [[buffer(1)]], uint index [[thread_position_in_grid]]) {\n" \
    "    int x = input[index]; output[index] = uint(x * x);\n" \
    "}\n"

#define IGGT_METAL_ABS_SOURCE @\
    "#include <metal_stdlib>\n" \
    "using namespace metal;\n" \
    "kernel void iggt_abs(device const int *input [[buffer(0)]], " \
    "device uint *output [[buffer(1)]], uint index [[thread_position_in_grid]]) {\n" \
    "    int x = input[index]; output[index] = uint(abs(x));\n" \
    "}\n"

#define IGGT_METAL_TRIANGLE_SOURCE @\
    "#include <metal_stdlib>\n" \
    "using namespace metal;\n" \
    "struct iggt_triangle_vertex { float2 position; float4 color; };\n" \
    "struct iggt_triangle_output { float4 position [[position]]; float4 color; };\n" \
    "vertex iggt_triangle_output iggt_triangle_vertex_main(const device iggt_triangle_vertex *vertices [[buffer(0)]], uint index [[vertex_id]]) {\n" \
    "    iggt_triangle_output output; output.position=float4(vertices[index].position,0,1); output.color=vertices[index].color; return output;\n" \
    "}\n" \
    "fragment float4 iggt_triangle_fragment_main(iggt_triangle_output input [[stage_in]]) { return input.color; }\n"

#define IGGT_METAL_RENDER_3D_SOURCE @\
    "#include <metal_stdlib>\n" \
    "using namespace metal;\n" \
    "struct iggt_render3d_vertex { float4 position; float4 attr0; };\n" \
    "struct iggt_render3d_uniforms { float4x4 mvp; };\n" \
    "struct iggt_render3d_output { float4 position [[position]]; float4 attr0; };\n" \
    "vertex iggt_render3d_output iggt_render3d_vertex_main(const device iggt_render3d_vertex *vertices [[buffer(0)]], " \
    "constant iggt_render3d_uniforms &uniforms [[buffer(1)]], uint index [[vertex_id]]) {\n" \
    "    iggt_render3d_output out; out.position = uniforms.mvp * vertices[index].position; out.attr0 = vertices[index].attr0; return out;\n" \
    "}\n" \
    "fragment float4 iggt_render3d_color_fragment_main(iggt_render3d_output in [[stage_in]]) { return in.attr0; }\n" \
    "fragment float4 iggt_render3d_texture_fragment_main(iggt_render3d_output in [[stage_in]], " \
    "texture2d<float> tex [[texture(0)]], sampler s [[sampler(0)]]) { return tex.sample(s, in.attr0.xy); }\n" \
    "fragment float4 iggt_render3d_lit_texture_fragment_main(iggt_render3d_output in [[stage_in]], " \
    "texture2d<float> tex [[texture(0)]], sampler s [[sampler(0)]]) { float4 t = tex.sample(s, in.attr0.xy); return float4(t.rgb * in.attr0.z, t.a * in.attr0.w); }\n"

typedef struct {
    BOOL is3D;
    unsigned int psMode;
    BOOL expectsDepth;
    BOOL expectsStencil;
    BOOL discardRG16;
    IGGTRenderBoxKernel renderBox;
    BOOL continuousCorners;
    BOOL blendEnable;
    unsigned int colorWriteDisableMask;
    unsigned int srcColorFactor;
    unsigned int dstColorFactor;
    unsigned int colorBlendOp;
    unsigned int srcAlphaFactor;
    unsigned int dstAlphaFactor;
    unsigned int alphaBlendOp;
    BOOL hasVertexDesc;
    unsigned int vertexBufferIndex; // 0 (default) or 1 (QuartzCore CA::OGL::Vertex)
    unsigned int vertexStride;
    unsigned int posOffset;
    unsigned int posComponents;  // 2, 3, or 4 floats
    unsigned int attrOffset;
    unsigned int attrComponents; // 0, 2, 3, or 4
    BOOL attrIsUChar4Norm;
    BOOL hasUvAttr;
    unsigned int uvOffset;
    BOOL hasCustomVs;
    BOOL hasCustomPs;
    BOOL vsUsesPushConstants;
    BOOL psUsesPushConstants;
    BOOL psUsesTexture;
    const void *vsBinaryBytes;
    unsigned int vsBinaryLength;
    const void *psBinaryBytes;
    unsigned int psBinaryLength;
} IGGTRenderPipelineConfig;

// Each queue submits serially to its own mapping. A slot describes bytes
// from the last submitted pass. Weak keys avoid retaining client surfaces.
typedef struct {
    uint8_t *arena;
    size_t arenaBytes;
    uint32_t nextCodeOffset;
    uint32_t textureCount;
    __weak id textures[IGGT_FULL_MAX_DRAWS];
    __weak NSData *snapshots[IGGT_FULL_MAX_DRAWS];
    uint32_t textureOffsets[IGGT_FULL_MAX_DRAWS];
} IGGTFullArenaState;

uint32_t IGGTFullArenaUploadShader(IGGTFullArenaState *state, const void *bytes,
                                   uint32_t length, BOOL *outUploaded);

id<MTLBuffer> IGGTNewBuffer(id<MTLDevice> device, NSUInteger length, MTLResourceOptions options);
id<MTLBuffer> IGGTNewBufferWithLimit(id<MTLDevice> device, NSUInteger length,
                                     NSUInteger maxBytes, MTLResourceOptions options);
id<MTLBuffer> IGGTNewBufferWithBytesNoCopy(id<MTLDevice> device, void *pointer, NSUInteger length,
                                           NSUInteger maxBytes, MTLResourceOptions options,
                                           void (^deallocator)(void *, NSUInteger));
id<MTLFence> IGGTNewFence(id<MTLDevice> device);
id<MTLEvent> IGGTNewEvent(id<MTLDevice> device);
id<MTLHeap> IGGTNewHeap(id<MTLDevice> device, MTLHeapDescriptor *descriptor);
id<MTLLibrary> IGGTNewLibraryWithData(id<MTLDevice> device, dispatch_data_t data, NSError **error);
id<MTLLibrary> IGGTNewStitchedLibrary(id<MTLDevice> device, MTLStitchedLibraryDescriptor *descriptor,
                                     NSError **error);
id<MTLLibrary> IGGTNewLibrary(id<MTLDevice> device, NSString *source, MTLCompileOptions *options,
                             unsigned capabilities, NSError **error);
id<MTLComputePipelineState> IGGTNewPipeline(id<MTLDevice> device, id<MTLFunction> function, NSError **error);
id<MTLRenderPipelineState> IGGTNewTrianglePipeline(id<MTLDevice> device,
    MTLRenderPipelineDescriptor *descriptor, NSError **error);
BOOL IGGTIsTrianglePipeline(id pipeline, id<MTLDevice> device);
BOOL IGGTGetRenderPipelineConfig(id pipeline, id<MTLDevice> device, IGGTRenderPipelineConfig *outConfig);
id<MTLCommandQueue> IGGTNewQueue(id<MTLDevice> device, io_service_t service, unsigned capabilities);
id<MTLCommandQueue> IGGTNewLimitedQueue(id<MTLDevice> device, io_service_t service, unsigned capabilities,
                                         NSUInteger maxCommandBufferCount);
