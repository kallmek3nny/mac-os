#import <Metal/Metal.h>
#include <IOKit/IOKitLib.h>
#include <IOSurface/IOSurface.h>
#import "IntelGtMetalCompute.h"
#import "IntelGtImageKernels.h"

typedef struct {
    float position[2];
    float color[4];
} IGGTTriangleVertex;

typedef struct {
    float position[4];
    float attr0[4]; // RGBA color or (u, v, 0, 1)
} IGGTRenderVertex3D;

typedef struct {
    float mvp[16]; // Column-major 4x4 matrix
} IGGTRenderUniforms3D;

id<MTLTexture> IGGTNewClearTexture(id<MTLDevice> device, MTLTextureDescriptor *descriptor);
id<MTLTexture> IGGTNewLinearTexture(id<MTLBuffer> buffer, MTLTextureDescriptor *descriptor,
                                    NSUInteger offset, NSUInteger bytesPerRow);
BOOL IGGTSharedTextureLayout(MTLTextureDescriptor *descriptor);
BOOL IGGTValidTextureTransfer(id<MTLTexture> texture, MTLOrigin origin, MTLSize size,
                              NSUInteger stride, NSUInteger offset, NSUInteger length);
id<MTLTexture> IGGTNewClearTextureWithIOSurface(id<MTLDevice> device, MTLTextureDescriptor *descriptor,
    IOSurfaceRef iosurface, NSUInteger plane);
id<MTLDrawable> IGGTNewLiveDrawable(id<MTLTexture> texture, NSUInteger screenX, NSUInteger screenY,
    NSUInteger screenWidth, NSUInteger screenHeight, BOOL linearFilter);
id<MTLDepthStencilState> IGGTNewDepthStencilState(id<MTLDevice> device,
    MTLDepthStencilDescriptor *descriptor);
id<MTLSamplerState> IGGTNewSamplerState(id<MTLDevice> device,
    MTLSamplerDescriptor *descriptor);
BOOL IGGTPlanAffine(IGGTImageKernel kernel, const void *bytes, NSUInteger length,
    id<MTLTexture> input, id<MTLTexture> output, IGGTImagePass *pass);
id<MTLRenderCommandEncoder> IGGTEncodeImagePass(id<MTLDevice> device, id<MTLTexture> input,
    id<MTLTexture> output, id<MTLSamplerState> sampler, id<MTLRenderPipelineState> pipeline,
    IGGTImageKernel kernel, IGGTImagePass pass);
id<MTLRenderCommandEncoder> IGGTNewClearEncoder(id<MTLDevice> device, MTLRenderPassDescriptor *descriptor,
    void (^end)(void), void (^reject)(NSString *));
BOOL IGGTIsTrianglePipeline(id pipeline, id<MTLDevice> device);
kern_return_t IGGTSubmitTriangle(id<MTLRenderCommandEncoder> encoder, io_connect_t connection);
kern_return_t IGGTSubmitTriangleRcs(id<MTLRenderCommandEncoder> encoder, io_connect_t connection);
kern_return_t IGGTSubmitRenderPassRcs(id<MTLRenderCommandEncoder> encoder, io_connect_t connection,
    BOOL releaseAfter);
kern_return_t IGGTSubmitHighResRenderRcs(id<MTLRenderCommandEncoder> encoder, io_connect_t connection,
    id<MTLDrawable> drawable, BOOL releaseAfter);
kern_return_t IGGTSubmitFullRenderRcs(id<MTLRenderCommandEncoder> encoder, io_connect_t connection,
    IGGTFullArenaState *arenaState, id<MTLDrawable> drawable, BOOL releaseAfter);
kern_return_t IGGTSubmitRender(id<MTLRenderCommandEncoder> encoder, io_connect_t connection);
kern_return_t IGGTSubmitRenderWithCapabilities(id<MTLRenderCommandEncoder> encoder,
    io_connect_t connection, unsigned capabilities);
kern_return_t IGGTSubmitRenderWithOptions(id<MTLRenderCommandEncoder> encoder,
    io_connect_t connection, unsigned capabilities, BOOL releaseAfter);
kern_return_t IGGTSubmitRenderWithDrawable(id<MTLRenderCommandEncoder> encoder,
    io_connect_t connection, unsigned capabilities, id<MTLDrawable> drawable, BOOL releaseAfter);
kern_return_t IGGTSubmitRenderWithArena(id<MTLRenderCommandEncoder> encoder,
    io_connect_t connection, unsigned capabilities, IGGTFullArenaState *arenaState,
    id<MTLDrawable> drawable, BOOL releaseAfter);
