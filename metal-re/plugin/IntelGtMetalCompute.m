#import "IntelGtMetalCompute.h"
#import "IntelGtMetalClear.h"
#import "IntelGtShaderCompiler.h"
#import "IntelGtAirCompiler.h"
#include <dispatch/dispatch.h>
#include <mach/mach.h>
#include <string.h>

static const NSUInteger laneCount=IGGT_COMPUTE_MAX_LANES;
static const NSUInteger bufferBytes=sizeof(struct IgGtComputeSquareRequest);

static NSError *iggtError(NSInteger code, NSString *description) {
    return [NSError errorWithDomain:@"local.nv3050.IntelGtMetal"
        code:code userInfo:@{NSLocalizedDescriptionKey: description}];
}

@interface IGGTBuffer : NSObject
@property (nonatomic, readonly) id<MTLDevice> device;
@property (atomic, copy) NSString *label;
@property (nonatomic, readonly) NSUInteger length;
@property (nonatomic, readonly) void *contents;
@property (nonatomic) MTLResourceOptions storedOptions;
- (instancetype)initWithDevice:(id<MTLDevice>)device length:(NSUInteger)length options:(MTLResourceOptions)options;
- (instancetype)initWithDevice:(id<MTLDevice>)device noCopyBytes:(void *)ptr length:(NSUInteger)length
                       options:(MTLResourceOptions)options deallocator:(void (^)(void *, NSUInteger))deallocBlock;
@end
@implementation IGGTBuffer {
    NSMutableData *_data;
    void *_externalPtr;
    NSUInteger _externalLen;
    void (^_deallocator)(void *, NSUInteger);
}
- (instancetype)initWithDevice:(id<MTLDevice>)device length:(NSUInteger)length {
    return [self initWithDevice:device length:length options:MTLResourceStorageModeShared];
}
- (instancetype)initWithDevice:(id<MTLDevice>)device length:(NSUInteger)length options:(MTLResourceOptions)options {
    if ((self=[super init])) {
        _device=device;
        _storedOptions=options;
        _data=[NSMutableData dataWithLength:length];
        if (!_data) return nil;
    }
    return self;
}
- (instancetype)initWithDevice:(id<MTLDevice>)device noCopyBytes:(void *)ptr length:(NSUInteger)length
                       options:(MTLResourceOptions)options deallocator:(void (^)(void *, NSUInteger))deallocBlock {
    if ((self=[super init])) {
        if (!ptr || !length) return nil;
        _device=device;
        _storedOptions=options;
        _externalPtr=ptr;
        _externalLen=length;
        _deallocator=[deallocBlock copy];
    }
    return self;
}
- (void)dealloc {
    if (_externalPtr && _deallocator) _deallocator(_externalPtr,_externalLen);
}
- (NSUInteger)length { return _externalPtr ? _externalLen : _data.length; }
- (void *)contents { return _externalPtr ? _externalPtr : _data.mutableBytes; }
- (MTLStorageMode)storageMode {
    const MTLResourceOptions sm=_storedOptions & MTLResourceStorageModeMask;
    if (sm==MTLResourceStorageModePrivate) return MTLStorageModePrivate;
    if (sm==MTLResourceStorageModeManaged) return MTLStorageModeManaged;
    return MTLStorageModeShared;
}
- (MTLCPUCacheMode)cpuCacheMode {
    return (_storedOptions & MTLResourceCPUCacheModeWriteCombined) ?
        MTLCPUCacheModeWriteCombined : MTLCPUCacheModeDefaultCache;
}
- (MTLHazardTrackingMode)hazardTrackingMode { return MTLHazardTrackingModeDefault; }
- (MTLResourceOptions)resourceOptions { return _storedOptions; }
- (NSUInteger)allocatedSize { return self.length; }
- (uint64_t)gpuAddress { return (uint64_t)(uintptr_t)self.contents; }
- (void)didModifyRange:(NSRange)range { (void)range; }
// MTLBufferSPI
- (IOSurfaceRef)_aneIOSurface { return NULL; }
- (IOSurfaceRef)iosurface { return NULL; }
- (id<MTLTexture>)newTextureWithDescriptor:(MTLTextureDescriptor *)descriptor offset:(NSUInteger)offset
                               bytesPerRow:(NSUInteger)bytesPerRow {
    id<MTLTexture> tex=IGGTNewClearTexture(self.device,descriptor);
    if (tex && self.contents && offset<self.length && bytesPerRow>0 &&
        descriptor.height>0 && bytesPerRow<=((self.length-offset)/descriptor.height)) {
        [tex replaceRegion:MTLRegionMake2D(0,0,descriptor.width,descriptor.height)
               mipmapLevel:0 withBytes:(const uint8_t *)self.contents+offset bytesPerRow:bytesPerRow];
    }
    return tex;
}
- (id<MTLTexture>)newLinearTextureWithDescriptor:(MTLTextureDescriptor *)descriptor offset:(NSUInteger)offset
                                     bytesPerRow:(NSUInteger)bytesPerRow bytesPerImage:(NSUInteger)bytesPerImage {
    (void)bytesPerImage;
    return [self newTextureWithDescriptor:descriptor offset:offset bytesPerRow:bytesPerRow];
}
- (id<MTLTexture>)newTiledTextureWithDescriptor:(MTLTextureDescriptor *)descriptor offset:(NSUInteger)offset
                                    bytesPerRow:(NSUInteger)bytesPerRow {
    return [self newTextureWithDescriptor:descriptor offset:offset bytesPerRow:bytesPerRow];
}
- (MTLPurgeableState)setPurgeableState:(MTLPurgeableState)state { (void)state; return MTLPurgeableStateNonVolatile; }
- (BOOL)isAliasable { return NO; }
- (void)makeAliasable {}
// MTLResource + MTLResourceSPI + MTLBuffer completeness
- (id<MTLHeap>)heap { return nil; }
- (NSUInteger)heapOffset { return 0; }
- (int)setOwnerWithIdentity:(uint32_t)identity { (void)identity; return 0; }
- (uint64_t)allocationID { return (uint64_t)(uintptr_t)self; }
- (NSUInteger)protectionOptions { return 0; }
- (BOOL)isComplete { return YES; }
- (BOOL)isWriteComplete { return YES; }
- (BOOL)isPurgeable { return NO; }
- (int)responsibleProcess { return 0; }
- (void)setResponsibleProcess:(int)pid { (void)pid; }
- (MTLResourceOptions)unfilteredResourceOptions { return _storedOptions; }
- (void)waitUntilComplete {}
- (BOOL)doesAliasResource:(id<MTLResource>)r { return r==(id<MTLResource>)self; }
- (BOOL)doesAliasAnyResources:(const id<MTLResource> [])r count:(NSUInteger)c { (void)r; (void)c; return NO; }
- (BOOL)doesAliasAllResources:(const id<MTLResource> [])r count:(NSUInteger)c { (void)r; (void)c; return NO; }
- (void)addDebugMarker:(NSString *)marker range:(NSRange)range { (void)marker; (void)range; }
- (void)removeAllDebugMarkers {}
- (id<MTLBuffer>)remoteStorageBuffer { return nil; }
- (id<MTLBuffer>)newRemoteBufferViewForDevice:(id<MTLDevice>)d { (void)d; return nil; }
- (NSInteger)sparseBufferTier { return 0; }
@end

@interface IGGTFence : NSObject
@property (nonatomic, strong) id<MTLDevice> device;
@property (atomic, copy) NSString *label;
@end
@implementation IGGTFence
@end

// A device-local event uses the same native timeline but cannot be exported.
@interface IGGTEvent : NSObject <MTLEvent>
@property (nonatomic, strong) id<MTLDevice> device;
@property (atomic, copy) NSString *label;
@property (nonatomic, strong) id<MTLSharedEvent> timeline;
@end
@implementation IGGTEvent
@end

@interface IGGTHeap : NSObject
@property (nonatomic, strong) id<MTLDevice> device;
@property (atomic, copy) NSString *label;
@property (nonatomic) NSUInteger size;
@property (nonatomic) MTLStorageMode storageMode;
@property (nonatomic) MTLCPUCacheMode cpuCacheMode;
@property (nonatomic) MTLHazardTrackingMode hazardTrackingMode;
@property (nonatomic) MTLHeapType type;
@end
@implementation IGGTHeap
- (NSUInteger)protectionOptions { return 0; }
- (NSUInteger)usedSize { return 0; }
- (NSUInteger)currentAllocatedSize { return self.size; }
- (NSUInteger)maxAvailableSizeWithAlignment:(NSUInteger)alignment { (void)alignment; return self.size; }
- (MTLResourceOptions)resourceOptions { return MTLResourceStorageModeShared; }
- (id<MTLBuffer>)newBufferWithLength:(NSUInteger)length options:(MTLResourceOptions)options {
    return IGGTNewBufferWithLimit(self.device,length,self.size ?: IGGT_FULL_DATA_BYTES,options);
}
- (id<MTLTexture>)newTextureWithDescriptor:(MTLTextureDescriptor *)descriptor {
    return IGGTNewClearTexture(self.device,descriptor);
}
- (MTLPurgeableState)setPurgeableState:(MTLPurgeableState)state { (void)state; return MTLPurgeableStateNonVolatile; }
@end

@interface IGGTFunction : NSObject <MTLFunction> {
    uint8_t _bitCodeHash[32];
}
@property (nonatomic, strong) id<MTLDevice> device;
@property (atomic, copy) NSString *label;
@property (nonatomic, strong) NSString *name;
@property (nonatomic) BOOL absolute;
@property (nonatomic) MTLFunctionType functionType;
@property (nonatomic, strong) NSData *gen12Binary;
@property (nonatomic, strong) NSData *airBitcode;
@property (nonatomic) IGGTShaderStage airStage;
@property (nonatomic) BOOL usesTexture;
@property (nonatomic) BOOL usesPushConstants;
@property (nonatomic) BOOL isQuartzCoreBuiltin;
@property (nonatomic) IGGTImageKernel imageKernel;
@property (nonatomic) unsigned int qcPsMode;
@property (nonatomic, copy) NSString *functionConstantsDesc;
@property (nonatomic, copy) NSArray *relocations;
- (BOOL)ensureCompiledWithError:(NSError **)error;
@end
@implementation IGGTFunction
// This compiler currently only supports direct resource bindings.
- (id<MTLArgumentEncoder>)newArgumentEncoderWithBufferIndex:(NSUInteger)index {
    (void)index;
    return nil;
}
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
- (id<MTLArgumentEncoder>)newArgumentEncoderWithBufferIndex:(NSUInteger)index reflection:(MTLAutoreleasedArgument *)reflection {
    if (reflection) *reflection=nil;
    return [self newArgumentEncoderWithBufferIndex:index];
}
#pragma clang diagnostic pop
- (NSArray *)vertexAttributes { return @[]; }
- (NSArray *)stageInputAttributes { return @[]; }
- (NSDictionary *)functionConstantsDictionary { return @{}; }
- (MTLFunctionOptions)options { return MTLFunctionOptionNone; }
- (MTLPatchType)patchType { return MTLPatchTypeNone; }
- (NSInteger)patchControlPointCount { return -1; }
// MTLFunctionSPI
- (NSArray *)arguments { return @[]; }
- (NSArray *)bindings { return @[]; }
- (NSArray *)importedSymbols { return @[]; }
- (NSArray *)importedLibraries { return @[]; }
- (const void *)bitCodeHash { return _bitCodeHash; }
- (NSData *)bitcodeData { return self.airBitcode; }
- (id)debugInstrumentationData { return nil; }
- (NSString *)filePath { return nil; }
- (NSString *)unpackedFilePath { return nil; }
- (NSInteger)lineNumber { return 0; }
- (id)functionHandle { return nil; }
- (NSUInteger)renderTargetArrayIndexType { return 0; }
- (id)returnType { return nil; }
- (id)newArgumentEncoderWithBufferIndex:(NSUInteger)idx pipelineLibrary:(id)lib { (void)idx; (void)lib; return nil; }
- (id)newArgumentEncoderWithBufferIndex:(NSUInteger)idx reflection:(id *)r binaryArchives:(NSArray *)a {
    (void)idx; if (r) *r=nil; (void)a; return nil;
}
- (id)newArgumentEncoderWithBufferIndex:(NSUInteger)idx reflection:(id *)r pipelineLibrary:(id)lib {
    (void)idx; if (r) *r=nil; (void)lib; return nil;
}
- (id)newFunctionWithPluginData:(NSData *)data bitcodeType:(uint8_t)bt { (void)data; (void)bt; return self; }
- (id)reflectionWithOptions:(NSUInteger)opt { (void)opt; return nil; }
- (id)reflectionWithOptions:(NSUInteger)opt binaryArchives:(NSArray *)a { (void)opt; (void)a; return nil; }
- (id)reflectionWithOptions:(NSUInteger)opt pipelineLibrary:(id)l { (void)opt; (void)l; return nil; }
- (void)reflectionWithOptions:(NSUInteger)opt completionHandler:(void (^)(id))h { (void)opt; if (h) h(nil); }
- (BOOL)ensureCompiledWithError:(NSError **)error {
    // A library can return the same lazily compiled function to multiple queues.
    @synchronized (self) { return [self compileIfNeeded:error]; }
}
- (BOOL)compileIfNeeded:(NSError **)error {
    if (self.gen12Binary || self.isQuartzCoreBuiltin || !self.airBitcode) return YES;
    // Specialize Apple QuartzCore CA::OGL::MetalContext compositor shaders using MTLFunctionConstantValues!
    if ([self.name hasPrefix:@"fixed_vert_"] || [self.name hasPrefix:@"downsample_blur_vert_"] ||
        [self.name hasPrefix:@"std_vert"]) {
        self.isQuartzCoreBuiltin=YES;
        return YES;
    }
    if ([self.name hasPrefix:@"fixed_frag_"]) {
        NSString *desc=self.functionConstantsDesc ?: @"";
        const BOOL hasImg0=([desc rangeOfString:@"fc_has_image_0A; type: MTLDataTypeBool; value: (1)"].location!=NSNotFound);
        const BOOL isRoundRectSdf=!hasImg0 &&
            ([desc rangeOfString:@"fc_image_function0; type: MTLDataTypeUChar; value: (10)"].location!=NSNotFound ||
             [desc rangeOfString:@"fc_image_function0; type: MTLDataTypeUChar; value: (11)"].location!=NSNotFound ||
             [desc rangeOfString:@"fc_image_function0; type: MTLDataTypeUChar; value: (12)"].location!=NSNotFound);
        if (isRoundRectSdf) {
            static const char *kRoundRectMsl =
                "#include <metal_stdlib>\nusing namespace metal;\n"
                "struct VOut { float4 position [[position]]; float4 uv; };\n"
                "fragment float4 iggt_qc_round_rect(VOut in [[stage_in]], constant float4 *u [[buffer(0)]]) {\n"
                "  float d = sqrt(in.uv.x * in.uv.x + in.uv.y * in.uv.y);\n"
                "  float cov = clamp((1.0 - d) * 24.0 + 0.5, 0.0, 1.0);\n"
                "  return u[0] * cov;\n"
                "}\n";
            IGGTCompiledFunction *funcs=NULL; uint32_t fcnt=0; char rerr[256]={};
            if (IGGTCompileMSLLibrary(kRoundRectMsl,&funcs,&fcnt,rerr,sizeof(rerr)) && fcnt>=1) {
                self.gen12Binary=[NSData dataWithBytes:funcs[0].binary length:funcs[0].binaryBytes];
                self.usesTexture=NO;
                self.usesPushConstants=YES;
                IGGTFreeCompiledFunctions(funcs,fcnt);
                return YES;
            }
        }
        self.isQuartzCoreBuiltin=YES;
        self.usesTexture=hasImg0;
        const BOOL isPlainRgbaTex=hasImg0 &&
            ([desc rangeOfString:@"fc_texture_function; type: MTLDataTypeUChar; value: (1)"].location!=NSNotFound ||
             [desc rangeOfString:@"fc_texture_function; type: MTLDataTypeUChar; value: (0)"].location!=NSNotFound);
        self.qcPsMode=isPlainRgbaTex ? IGGT_PS_MODE_TEXTURE_2D
                     : (hasImg0 ? IGGT_PS_MODE_LIT_TEXTURE_2D : IGGT_PS_MODE_VERTEX_COLOR);
        return YES;
    }
    if ([self.name hasPrefix:@"downsample_"] || [self.name hasPrefix:@"narrow_blur_"] ||
        [self.name hasPrefix:@"wide_blur_"]) {
        // Compile a real 5-tap separable Tiger Lake 12p1 Gaussian blur shader via our in-process MSL compiler!
        static const char *kBlurMsl =
            "#include <metal_stdlib>\nusing namespace metal;\n"
            "struct VOut { float4 position [[position]]; float4 uv; };\n"
            "fragment float4 iggt_qc_blur(VOut in [[stage_in]], texture2d<float> tex [[texture(0)]], sampler s [[sampler(0)]]) {\n"
            "  float2 p = in.uv.xy;\n"
            "  float d = 0.012;\n"
            "  float4 c0 = tex.sample(s, p) * 0.40;\n"
            "  float4 c1 = tex.sample(s, float2(p.x - d, p.y)) * 0.15;\n"
            "  float4 c2 = tex.sample(s, float2(p.x + d, p.y)) * 0.15;\n"
            "  float4 c3 = tex.sample(s, float2(p.x, p.y - d)) * 0.15;\n"
            "  float4 c4 = tex.sample(s, float2(p.x, p.y + d)) * 0.15;\n"
            "  return c0 + c1 + c2 + c3 + c4;\n"
            "}\n";
        IGGTCompiledFunction *funcs=NULL; uint32_t fcnt=0; char berr[256]={};
        if (IGGTCompileMSLLibrary(kBlurMsl,&funcs,&fcnt,berr,sizeof(berr)) && fcnt>=1) {
            self.gen12Binary=[NSData dataWithBytes:funcs[0].binary length:funcs[0].binaryBytes];
            self.usesTexture=YES;
            self.usesPushConstants=NO;
            IGGTFreeCompiledFunctions(funcs,fcnt);
            return YES;
        }
        self.isQuartzCoreBuiltin=YES;
        self.usesTexture=YES;
        self.qcPsMode=IGGT_PS_MODE_TEXTURE_2D;
        return YES;
    }
    IGGTCompiledFunction compiled={};
    char errBuf[512]={};
    if (!IGGTCompileAirBitcode((const uint8_t *)self.airBitcode.bytes,(uint32_t)self.airBitcode.length,
                               self.name.UTF8String,self.airStage,&compiled,errBuf,sizeof(errBuf))) {
        if (error) *error=iggtError(2,[NSString stringWithUTF8String:errBuf[0] ? errBuf : "AIR bitcode compile failed"]);
        return NO;
    }
    self.gen12Binary=[NSData dataWithBytes:compiled.binary length:compiled.binaryBytes];
    self.usesTexture=compiled.usesTexture!=0;
    self.usesPushConstants=compiled.usesPushConstants!=0;
    free(compiled.binary);
    free(compiled.asmText);
    return YES;
}
@end

@interface IGGTLibrary : NSObject
@property (nonatomic, strong) id<MTLDevice> device;
@property (atomic, copy) NSString *label;
@property (nonatomic, copy) NSString *overrideTriple;
@property (nonatomic) BOOL shaderValidationEnabled;
@property (nonatomic) BOOL absolute;
@property (nonatomic) BOOL triangle;
@property (nonatomic) BOOL render3D;
@property (nonatomic, strong) NSDictionary<NSString *, IGGTFunction *> *compiledFunctions;
- (id<MTLFunction>)newFunctionWithName:(NSString *)name;
@end
@implementation IGGTLibrary
- (MTLLibraryType)type { return MTLLibraryTypeExecutable; }
- (NSString *)installName { return nil; }
- (NSArray<NSString *> *)functionNames {
    if (self.compiledFunctions) return self.compiledFunctions.allKeys;
    if (self.render3D) {
        return @[@"iggt_render3d_vertex_main",
                 @"iggt_render3d_color_fragment_main",
                 @"iggt_render3d_texture_fragment_main",
                 @"iggt_render3d_lit_texture_fragment_main"];
    }
    if (self.triangle) return @[@"iggt_triangle_vertex_main", @"iggt_triangle_fragment_main"];
    return @[self.absolute ? @"iggt_abs" : @"iggt_square"];
}
// MTLLibrarySPI
- (NSArray<NSString *> *)externFunctionNames { return self.functionNames; }
- (NSData *)bitcodeData { return nil; }
- (NSUUID *)libraryIdentifier { return [NSUUID UUID]; }
- (id<MTLFunction>)newExternFunctionWithName:(NSString *)name { return [self newFunctionWithName:name]; }
- (BOOL)serializeToURL:(NSURL *)url error:(NSError **)error {
    (void)url; if (error) *error=iggtError(2,@"Library serialization unsupported"); return NO;
}
- (id<MTLFunction>)newFunctionWithName:(NSString *)name {
    if (self.compiledFunctions) return (id<MTLFunction>)self.compiledFunctions[name];
    if (![self.functionNames containsObject:name]) return nil;
    IGGTFunction *function=[IGGTFunction new];
    function.device=self.device;
    function.name=[name copy];
    function.absolute=self.absolute;
    if (self.render3D) {
        function.functionType=[name isEqualToString:@"iggt_render3d_vertex_main"] ?
            MTLFunctionTypeVertex : MTLFunctionTypeFragment;
    } else if (self.triangle) {
        function.functionType=[name hasPrefix:@"iggt_triangle_vertex"] ?
            MTLFunctionTypeVertex : MTLFunctionTypeFragment;
    } else {
        function.functionType=MTLFunctionTypeKernel;
    }
    return (id<MTLFunction>)function;
}
- (id<MTLFunction>)newFunctionWithName:(NSString *)name constantValues:(MTLFunctionConstantValues *)constantValues
                                 error:(NSError **)error {
    IGGTFunction *orig=(IGGTFunction *)[self newFunctionWithName:name];
    if (!orig) {
        if (error) *error=iggtError(2,@"Function not found in IntelGt library");
        return nil;
    }
    if (!constantValues) return (id<MTLFunction>)orig;
    // Clone so independent function-constant specializations do not overwrite each other.
    IGGTFunction *fn=[IGGTFunction new];
    fn.device=orig.device;
    fn.name=orig.name;
    fn.absolute=orig.absolute;
    fn.functionType=orig.functionType;
    fn.gen12Binary=orig.gen12Binary;
    fn.airBitcode=orig.airBitcode;
    fn.airStage=orig.airStage;
    fn.usesTexture=orig.usesTexture;
    fn.usesPushConstants=orig.usesPushConstants;
    fn.imageKernel=orig.imageKernel;
    fn.functionConstantsDesc=[constantValues description];
    return (id<MTLFunction>)fn;
}
- (void)newFunctionWithName:(NSString *)name constantValues:(MTLFunctionConstantValues *)constantValues
          completionHandler:(void (^)(id<MTLFunction>, NSError *))completionHandler {
    NSError *err=nil;
    id<MTLFunction> fn=[self newFunctionWithName:name constantValues:constantValues error:&err];
    if (completionHandler) completionHandler(fn,err);
}
- (id<MTLFunction>)newFunctionWithName:(NSString *)name constantValues:(MTLFunctionConstantValues *)cv
                       pipelineLibrary:(id)pl error:(NSError **)error {
    (void)pl; return [self newFunctionWithName:name constantValues:cv error:error];
}
- (void)newFunctionWithName:(NSString *)name constantValues:(MTLFunctionConstantValues *)cv
            pipelineLibrary:(id)pl completionHandler:(void (^)(id<MTLFunction>, NSError *))h {
    (void)pl; [self newFunctionWithName:name constantValues:cv completionHandler:h];
}
- (id<MTLFunction>)newFunctionWithName:(NSString *)name constantValues:(MTLFunctionConstantValues *)cv
                         functionCache:(id)fc error:(NSError **)error {
    (void)fc; return [self newFunctionWithName:name constantValues:cv error:error];
}
- (id<MTLFunction>)newFunctionWithDescriptor:(MTLFunctionDescriptor *)descriptor error:(NSError **)error {
    return [self newFunctionWithName:descriptor.name constantValues:descriptor.constantValues error:error];
}
- (id<MTLFunction>)newFunctionWithDescriptor:(MTLFunctionDescriptor *)descriptor
                          destinationArchive:(id)archive error:(NSError **)error {
    (void)archive; return [self newFunctionWithDescriptor:descriptor error:error];
}
- (void)newFunctionWithDescriptor:(MTLFunctionDescriptor *)descriptor
                completionHandler:(void (^)(id<MTLFunction>, NSError *))completionHandler {
    NSError *err=nil;
    id<MTLFunction> fn=[self newFunctionWithDescriptor:descriptor error:&err];
    if (completionHandler) completionHandler(fn,err);
}
@end

// Tahoe 25G342 uses these stitching inputs for CI's texture-to-texture graph.
// Read their binding metadata only after checking the concrete node type.
@protocol IGGTStitchBinding
- (NSUInteger)bindIndex;
- (NSUInteger)byteOffset;
- (BOOL)dereference;
@end

static BOOL stitchNode(id node, NSString *type) {
    return node && [NSStringFromClass([node class]) isEqualToString:type];
}

static BOOL stitchInput(id node, NSString *type, NSUInteger index) {
    return stitchNode(node,type) && [node respondsToSelector:@selector(bindIndex)] &&
           [(id<IGGTStitchBinding>)node bindIndex]==index;
}

static BOOL stitchUniform(id node, NSUInteger offset) {
    return stitchInput(node,@"MTLFunctionStitchingInputBufferAddress",0) &&
           [node respondsToSelector:@selector(byteOffset)] && [node respondsToSelector:@selector(dereference)] &&
           [(id<IGGTStitchBinding>)node byteOffset]==offset && [(id<IGGTStitchBinding>)node dereference];
}

static IGGTImageKernel affineGraph(id<MTLDevice> device, MTLStitchedLibraryDescriptor *desc) {
    if (desc.functionGraphs.count!=1 || desc.binaryArchives.count || desc.options) return IGGTImageNone;
    MTLFunctionStitchingGraph *graph=desc.functionGraphs.firstObject;
    NSArray<MTLFunctionStitchingFunctionNode *> *nodes=graph.nodes;
    const BOOL rect=[graph.functionName isEqualToString:@"ci_affine_clampRect"];
    const BOOL alpha=[graph.functionName isEqualToString:@"ci_affine_clamp_to_alpha"];
    if ((!rect && !alpha && ![graph.functionName isEqualToString:@"ci_affine"]) || graph.outputNode ||
        nodes.count!=(rect || alpha ? 6u : 5u) || desc.functions.count!=nodes.count-1) return IGGTImageNone;
    NSMutableArray *names=[@[@"_ci_early_out",@"",@"_ci_init_destcoord",@"_ci_read_pixel",@"_ci_write_pixel"] mutableCopy];
    if (rect) [names insertObject:@"_ci_clamp_rect" atIndex:3];
    if (alpha) [names insertObject:@"_ci_clamp_to_alpha" atIndex:4];
    const NSUInteger readIndex=rect ? 4 : 3;
    NSMutableSet *available=[NSMutableSet set];
    for (IGGTFunction *fn in desc.functions) {
        if (![fn isKindOfClass:IGGTFunction.class] || fn.device!=device ||
            !IGGTIsCoreImageFunction(fn.name,fn.airBitcode)) return IGGTImageNone;
        [available addObject:fn.name];
    }
    for (NSUInteger i=0;i<nodes.count;++i) {
        MTLFunctionStitchingFunctionNode *n=nodes[i];
        if (i==1) {
            if (!stitchNode(n,@"MTLFunctionStitchingEarlyReturnNode")) return IGGTImageNone;
        } else if (!stitchNode(n,@"MTLFunctionStitchingFunctionNode") ||
                   ![n.name isEqualToString:names[i]] || ![available containsObject:n.name]) return IGGTImageNone;
        NSUInteger arity=i==1 ? 1 : i==2 ? 3 : (i==readIndex || i==nodes.count-1) ? 4 : 2;
        if (n.arguments.count!=arity || n.controlDependencies.count!=(i>=2 ? 1u : 0u) ||
            (i>=2 && n.controlDependencies[0]!=nodes[0])) return IGGTImageNone;
    }
    NSArray *early=nodes[0].arguments, *coords=nodes[2].arguments;
    NSArray *read=nodes[readIndex].arguments, *write=nodes.lastObject.arguments;
    if (rect && (!stitchUniform(nodes[3].arguments[0],80) || nodes[3].arguments[1]!=nodes[2])) return IGGTImageNone;
    if (alpha && (nodes[4].arguments[0]!=nodes[3] || nodes[4].arguments[1]!=nodes[2])) return IGGTImageNone;
    NSString *grid=@"MTLFunctionStitchingBuiltinThreadPositionInGrid";
    const BOOL valid=stitchNode(early[0],grid) && stitchUniform(early[1],16) && nodes[1].arguments[0]==nodes[0] &&
           stitchNode(coords[0],grid) && stitchUniform(coords[1],0) && stitchUniform(coords[2],16) &&
           stitchInput(read[0],@"MTLFunctionStitchingInputTexture",1) &&
           stitchInput(read[1],@"MTLFunctionStitchingInputSampler",0) && read[2]==nodes[readIndex-1] &&
           stitchUniform(read[3],rect ? 96 : 80) && stitchInput(write[0],@"MTLFunctionStitchingInputTexture",0) &&
           write[1]==nodes[nodes.count-2] && stitchNode(write[2],grid) && stitchUniform(write[3],0);
    if (!valid) return IGGTImageNone;
    return rect ? IGGTImageClampRect : alpha ? IGGTImageClampAlpha : IGGTImageCopy;
}

id<MTLLibrary> IGGTNewStitchedLibrary(id<MTLDevice> device, MTLStitchedLibraryDescriptor *desc,
                                     NSError **error) {
    IGGTImageKernel kernel=affineGraph(device,desc);
    if (!kernel) {
        if (error) *error=iggtError(2,@"Unsupported Metal function stitching graph or bindings");
        return nil;
    }
    IGGTFunction *fn=[IGGTFunction new];
    fn.device=device;
    fn.name=[desc.functionGraphs.firstObject.functionName copy];
    fn.functionType=MTLFunctionTypeKernel;
    fn.imageKernel=kernel;
    IGGTLibrary *lib=[IGGTLibrary new];
    lib.device=device;
    lib.compiledFunctions=@{fn.name:fn};
    return (id<MTLLibrary>)lib;
}

@interface IGTTPipeline : NSObject
@property (nonatomic, strong) id<MTLDevice> device;
@property (atomic, copy) NSString *label;
@property (nonatomic) BOOL absolute;
@property (nonatomic, strong) NSData *gen12Binary;
@property (nonatomic) NSUInteger globalConstantsBase;
@property (nonatomic) NSUInteger globalConstantsSize;
@property (nonatomic) IGGTImageKernel imageKernel;
@end
@implementation IGTTPipeline
- (NSUInteger)threadExecutionWidth { return self.gen12Binary || self.imageKernel ? 8 : IGGT_METAL_THREADGROUP_WIDTH; }
- (NSUInteger)maxTotalThreadsPerThreadgroup { return self.gen12Binary || self.imageKernel ? 256 : IGGT_METAL_THREADGROUP_WIDTH; }
- (NSUInteger)staticThreadgroupMemoryLength { return 0; }
// MTLComputePipelineStateSPI
- (uint64_t)uniqueIdentifier { return (uint64_t)(uintptr_t)self; }
- (NSUInteger)allocatedSize { return self.gen12Binary.length; }
- (uint64_t)gpuHandle { return (uint64_t)(uintptr_t)self; }
- (uint64_t)gpuAddress { return (uint64_t)(uintptr_t)self; }
- (NSUInteger)resourceIndex { return 0; }
- (id)debugInstrumentationData { return nil; }
- (id)reflection { return nil; }
- (id)functionHandleWithName:(NSString *)n { (void)n; return nil; }
- (id)functionHandleWithBinaryFunction:(id)f { (void)f; return nil; }
- (id)functionReflectionWithFunctionDescriptor:(id)d { (void)d; return nil; }
- (uint32_t)getComputeKernelTelemetryID { return 0; }
- (id)newComputePipelineStateWithAdditionalBinaryFunctions:(NSArray *)f resourceIndices:(NSUInteger *)i error:(NSError **)e {
    (void)f; (void)i; (void)e; return self;
}
- (NSInteger)shaderValidationState { return 0; }
- (NSInteger)textureWriteRoundingMode { return 0; }
@end

@interface IGGTRenderPipeline : NSObject
@property (nonatomic, strong) id<MTLDevice> device;
@property (atomic, copy) NSString *label;
@property (nonatomic, strong) id<MTLFunction> vertexFunction;
@property (nonatomic, strong) id<MTLFunction> fragmentFunction;
@property (nonatomic) IGGTRenderPipelineConfig config;
@end
@implementation IGGTRenderPipeline
- (NSUInteger)maxTotalThreadsPerThreadgroup { return 1; }
- (uint64_t)uniqueIdentifier { return (uint64_t)(uintptr_t)self; }
- (NSUInteger)allocatedSize { return 0; }
- (uint64_t)gpuHandle { return (uint64_t)(uintptr_t)self; }
- (id)reflection { return nil; }
- (NSInteger)shaderValidationState { return 0; }
- (NSInteger)textureWriteRoundingMode { return 0; }
@end

@class IGGTCommand;
typedef void (^IGGTOperation)(IGGTCommand *command);
// A reservation can outlive the caller's reference to an uncommitted buffer.
// The queue only retains the command after commit, until it can be submitted.
@interface IGGTReservation : NSObject
@property (nonatomic, copy) dispatch_block_t work;
@end
@implementation IGGTReservation
@end

@interface IGGTQueue : NSObject {
@public
    IGGTFullArenaState _arenaState;
    mach_vm_address_t _mappedAddr;
}
@property (nonatomic, readonly) id<MTLDevice> device;
@property (atomic, copy) NSString *label;
@property (nonatomic, readonly) io_connect_t connection;
@property (nonatomic, readonly) unsigned capabilities;
@property (nonatomic, readonly) dispatch_queue_t submissionQueue;
@property (nonatomic, readonly) dispatch_semaphore_t availableBuffers;
@property (nonatomic, readonly) NSUInteger maxCommandBufferCount;
- (IGGTReservation *)reserve;
- (void)resolve:(IGGTReservation *)slot work:(dispatch_block_t)work;
- (IGGTFullArenaState *)arenaStatePtr;
@end

// Copy the bindings at encode time. Buffer contents are consumed in submission
// order, including writes from earlier blits and dispatches on the same queue.
typedef struct {
    IGGTBuffer *input, *output, *uniforms;
    NSUInteger inputOffset, outputOffset, uniformOffset;
    NSData *inlineParams, *binary;
    NSUInteger bytes, groupsX, groupsY;
    BOOL absolute;
} IGGTDispatch;

@interface IGGTCommand : NSObject <MTLCommandBuffer>
- (instancetype)initWithQueue:(IGGTQueue *)queue;
@property (nonatomic, strong) IGGTQueue *queue;
@property (atomic, copy) NSString *label;
@property (nonatomic, strong) NSMutableArray<IGGTOperation> *operations;
@property (nonatomic) NSUInteger lastGPU;
@property (nonatomic) BOOL hasRender;
@property (nonatomic) BOOL finalGPUIsRender;
@property (nonatomic, strong) id<MTLDrawable> pendingDrawable;
@property (atomic, strong) NSError *error;
@property (atomic) MTLCommandBufferStatus status;
@property (nonatomic) BOOL encoderCreated;
@property (nonatomic) BOOL encoderEnded;
- (void)recordRender:(id<MTLRenderCommandEncoder>)encoder;
- (void)recordCompute:(IGGTDispatch)work;
- (void)submitCompute:(const IGGTDispatch *)work last:(BOOL)last;
- (void)reject:(NSString *)reason;
@end

@interface IGGTEncoder : NSObject {
    IGGTDispatch _bindings;
    BOOL _ended;
}
@property (nonatomic, strong) IGGTCommand *command;
@property (nonatomic, strong) IGTTPipeline *pipeline;
@property (nonatomic, strong) id<MTLTexture> source;
@property (nonatomic, strong) id<MTLTexture> destination;
@property (nonatomic, strong) id<MTLSamplerState> sampler;
@property (nonatomic) IGGTImageKernel nextBlur;
@property (nonatomic, strong) id<MTLTexture> priorOutput;
@property (nonatomic, strong) id<MTLTexture> scratch;
@property (nonatomic) NSUInteger blurWidth, blurHeight;
@property (atomic, copy) NSString *label;
@end

@implementation IGGTEncoder
- (id<MTLDevice>)device { return self.command.queue.device; }
- (uint64_t)globalTraceObjectID { return (uint64_t)(uintptr_t)self; }
- (MTLDispatchType)dispatchType { return MTLDispatchTypeSerial; }
- (void)setComputePipelineState:(id<MTLComputePipelineState>)pipeline {
    IGTTPipeline *known=(IGTTPipeline *)pipeline;
    if (_ended ||
        ![known isKindOfClass:[IGTTPipeline class]] || known.device!=self.command.queue.device ||
        (known.absolute && !(self.command.queue.capabilities&IGGT_METAL_ABSOLUTE))) {
        [self.command reject:@"Unsupported or foreign compute pipeline"];
        return;
    }
    self.pipeline=known;
}
- (void)setTexture:(id<MTLTexture>)texture atIndex:(NSUInteger)index {
    if (_ended || index>1 ||
        (texture && texture.device!=self.device)) {
        [self.command reject:@"Invalid compute texture binding"];
        return;
    }
    if (index==0) self.destination=texture;
    else self.source=texture;
}
- (void)setTextures:(const id<MTLTexture> [])textures withRange:(NSRange)range {
    if (range.location>2 || range.length>2-range.location || (range.length && !textures)) {
        [self.command reject:@"Invalid compute texture range"];
        return;
    }
    for (NSUInteger i=0;i<range.length;++i) [self setTexture:textures[i] atIndex:range.location+i];
}
- (void)setSamplerState:(id<MTLSamplerState>)sampler atIndex:(NSUInteger)index {
    if (_ended || index ||
        (sampler && sampler.device!=self.device)) {
        [self.command reject:@"Invalid compute sampler binding"];
        return;
    }
    self.sampler=sampler;
}
- (void)setSamplerStates:(const id<MTLSamplerState> [])samplers withRange:(NSRange)range {
    if (range.location>1 || range.length>1-range.location || (range.length && !samplers)) {
        [self.command reject:@"Invalid compute sampler range"];
        return;
    }
    if (range.length) [self setSamplerState:samplers[0] atIndex:0];
}
- (void)setBuffers:(const id<MTLBuffer> [])buffers offsets:(const NSUInteger [])offsets withRange:(NSRange)range {
    const NSUInteger maxIdx=(self.command.queue.capabilities&IGGT_METAL_RCS_FULL_COMPUTE) ? 3u : 2u;
    if (range.location>maxIdx || range.length>maxIdx-range.location || (range.length && (!buffers || !offsets))) {
        [self.command reject:@"Unsupported buffer binding range"];
        return;
    }
    for (NSUInteger index=0; index<range.length; ++index)
        [self setBuffer:buffers[index] offset:offsets[index] atIndex:range.location+index];
}
- (void)setBuffer:(id<MTLBuffer>)buffer offset:(NSUInteger)offset atIndex:(NSUInteger)index {
    IGGTBuffer *known=(IGGTBuffer *)buffer;
    const BOOL allowUniform=(index==2 && (self.command.queue.capabilities&IGGT_METAL_RCS_FULL_COMPUTE));
    if (_ended || (index>1 && !allowUniform) || offset%sizeof(int) ||
        (known ? (![known isKindOfClass:[IGGTBuffer class]] || known.device!=self.device ||
                  offset>=known.length) : offset!=0)) {
        [self.command reject:@"Unsupported buffer binding"];
        return;
    }
    if (index==2) {
        _bindings.uniforms=known;
        _bindings.uniformOffset=offset;
        _bindings.inlineParams=nil;
        return;
    }
    if (index==0) {
        _bindings.input=known;
        _bindings.inputOffset=offset;
    } else {
        _bindings.output=known;
        _bindings.outputOffset=offset;
    }
}
- (void)setBufferOffset:(NSUInteger)offset atIndex:(NSUInteger)index {
    IGGTBuffer *bound=index==0 ? _bindings.input : index==1 ? _bindings.output :
                      index==2 ? _bindings.uniforms : nil;
    if (!bound) { [self.command reject:@"Missing compute buffer for offset change"]; return; }
    [self setBuffer:(id<MTLBuffer>)bound offset:offset atIndex:index];
}
- (void)setBytes:(const void *)bytes length:(NSUInteger)length atIndex:(NSUInteger)index {
    if (_ended || !bytes || !length) {
        [self.command reject:@"Unsupported inline compute bytes binding"];
        return;
    }
    if (index==2 && (self.command.queue.capabilities&IGGT_METAL_RCS_FULL_COMPUTE)) {
        if (length>64u) { [self.command reject:@"Compute uniform params exceed 64 bytes"]; return; }
        _bindings.uniforms=nil;
        _bindings.uniformOffset=0;
        _bindings.inlineParams=[NSData dataWithBytes:bytes length:length];
        return;
    }
    if (index!=0 || length>bufferBytes || (length%sizeof(int))!=0) {
        [self.command reject:@"Unsupported inline compute bytes binding"];
        return;
    }
    IGGTBuffer *inlineBuf=[[IGGTBuffer alloc] initWithDevice:self.command.queue.device length:length];
    if (!inlineBuf) { [self.command reject:@"Out of memory staging compute bytes"]; return; }
    memcpy(inlineBuf.contents,bytes,length);
    _bindings.input=inlineBuf;
    _bindings.inputOffset=0;
}
// The MPS temporaries are transient RGBA16Float textures. Use separate RGBA8
// render targets for this bounded UNorm graph. Never change the layout of a
// half-float texture or expose the intermediate values to a different kernel.
- (id<MTLTexture>)blurTarget:(IGGTImageKernel)kernel {
    if (kernel==IGGTImageDownY) {
        if (self.nextBlur || self.command.hasRender || self.source.width<=24 || self.source.height<=24 ||
            self.source.width>IGGT_FULL_MAX_TEX_DIM || self.source.height>IGGT_FULL_MAX_TEX_DIM) return nil;
        self.blurWidth=self.source.width-24;
        self.blurHeight=self.source.height-24;
    } else if (self.nextBlur!=kernel || self.source!=self.priorOutput) return nil;
    const NSUInteger w=self.blurWidth,h=self.blurHeight,x=(w+1)/2,y=(h+1)/2;
    const NSUInteger widths[]={w+24,x+16,x+14,x+2,w,w};
    const NSUInteger heights[]={y+18,y+16,y+4,y+2,y+2,h};
    const unsigned stage=kernel-IGGTImageDownY;
    id<MTLTexture> out=self.destination;
    if (out==self.source || out.width!=widths[stage] || out.height!=heights[stage] ||
        out.textureType!=MTLTextureType2D || !(out.usage&MTLTextureUsageShaderWrite)) return nil;
    if (kernel==IGGTImageUpY) return out.pixelFormat==MTLPixelFormatRGBA8Unorm ? out : nil;
    if (out.pixelFormat!=MTLPixelFormatRGBA16Float || out.iosurface || !(out.usage&MTLTextureUsageShaderRead)) return nil;
    MTLTextureDescriptor *d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
        width:out.width height:out.height mipmapped:NO];
    d.usage=MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite;
    return IGGTNewClearTexture(self.device,d);
}
- (void)encodeImageGrid:(MTLSize)grid group:(MTLSize)group grouped:(BOOL)grouped {
    IGGTCommand *command=self.command;
    IGGTBuffer *uniforms=_bindings.input;
    const IGGTImageKernel kernel=self.pipeline.imageKernel;
    const BOOL blur=kernel>=IGGTImageDownY;
    if (_ended || command.error ||
        !(command.queue.capabilities&IGGT_METAL_RCS_FULL_METAL) || !uniforms ||
        !self.source || !self.destination || !self.sampler || _bindings.output || _bindings.inlineParams ||
        _bindings.uniforms || (self.nextBlur && self.nextBlur!=kernel) || _bindings.inputOffset>=uniforms.length ||
        !group.width || !group.height || group.depth!=1 || group.width>256/group.height ||
        !grid.width || !grid.height || grid.depth!=1 || grid.width>IGGT_FULL_MAX_WIDTH ||
        grid.height>IGGT_FULL_MAX_HEIGHT) {
        [command reject:@"Invalid image dispatch or parameter buffer"];
        return;
    }
    if (grouped) {
        grid.width*=group.width;
        grid.height*=group.height;
    }
    if (grid.width<self.destination.width || grid.height<self.destination.height ||
        grid.width-self.destination.width>=(grouped ? group.width : 1) ||
        grid.height-self.destination.height>=(grouped ? group.height : 1)) {
        [command reject:@"Image dispatch does not cover the destination"];
        return;
    }
    const void *bytes=(const uint8_t *)uniforms.contents+_bindings.inputOffset;
    const NSUInteger length=uniforms.length-_bindings.inputOffset;
    IGGTImagePass pass={};
    id<MTLTexture> input=self.scratch ?: self.source;
    id<MTLTexture> output=blur ? [self blurTarget:kernel] : self.destination;
    if (!output || !(blur ? IGGTPlanBlur(kernel,bytes,length,output.width,output.height,&pass) :
                            IGGTPlanAffine(kernel,bytes,length,input,output,&pass))) {
        [command reject:@"Unsupported image geometry, transform or coefficients"];
        return;
    }
    IGGTRenderPipeline *pipeline=[IGGTRenderPipeline new];
    pipeline.device=self.device;
    IGGTRenderPipelineConfig cfg={.is3D=YES,.psMode=IGGT_PS_MODE_TEXTURE_2D};
    if (blur || kernel==IGGTImageClampAlpha) {
        NSData *shader=IGGTImageFragment(kernel);
        if (!shader.length) { [command reject:@"Image fragment compilation failed"]; return; }
        cfg.hasCustomPs=cfg.psUsesTexture=YES;
        cfg.psUsesPushConstants=blur;
        cfg.psBinaryBytes=shader.bytes;
        cfg.psBinaryLength=(unsigned)shader.length;
    }
    pipeline.config=cfg;
    id<MTLRenderCommandEncoder> render=IGGTEncodeImagePass(self.device,input,output,self.sampler,
        (id<MTLRenderPipelineState>)pipeline,kernel,pass);
    if (!render) { [command reject:@"Unsupported image texture layout or sampler"]; return; }
    [command recordRender:render];
    if (blur && kernel!=IGGTImageUpY) {
        self.nextBlur=kernel+1;
        self.priorOutput=self.destination;
        self.scratch=output;
    } else {
        self.nextBlur=IGGTImageNone;
        self.priorOutput=nil;
        self.scratch=nil;
    }
}
- (void)dispatchThreads:(MTLSize)grid threadsPerThreadgroup:(MTLSize)group {
    if (self.pipeline.imageKernel) { [self encodeImageGrid:grid group:group grouped:NO]; return; }
    if (self.nextBlur || self.source || self.destination || self.sampler) {
        [self.command reject:@"Texture dispatch requires a supported image pipeline"];
        return;
    }
    IGGTDispatch work=_bindings;
    if (_ended || !self.pipeline || !work.input || !work.output || work.input==work.output) {
        [self.command reject:@"Expected a dispatch with valid pipeline and two distinct buffers"];
        return;
    }
    if (self.pipeline.gen12Binary && (self.command.queue.capabilities&IGGT_METAL_RCS_FULL_COMPUTE)) {
        if (!grid.width || grid.width>32768u || !grid.height || grid.height>256u || grid.depth!=1 ||
            !group.width || !group.height || group.width>256u/group.height || group.depth!=1) {
            [self.command reject:@"Custom compute grid out of bounds"];
            return;
        }
        const NSUInteger bytes=grid.width*grid.height*sizeof(float);
        if (bytes>work.input.length-work.inputOffset ||
            bytes>work.output.length-work.outputOffset ||
            bytes>IGGT_FULL_DATA_BYTES/2u) {
            [self.command reject:@"Custom compute dispatch exceeds bound buffer"];
            return;
        }
        work.bytes=bytes;
        work.groupsX=(grid.width+7u)/8u;
        work.groupsY=grid.height;
        work.binary=self.pipeline.gen12Binary;
        [self.command recordCompute:work];
        return;
    }
    if (!grid.width || grid.width>laneCount || grid.height!=1 || grid.depth!=1 ||
        group.width!=IGGT_METAL_THREADGROUP_WIDTH || group.height!=1 || group.depth!=1) {
        [self.command reject:@"Expected a one-dimensional dispatch with two distinct buffers"];
        return;
    }
    const NSUInteger bytes=grid.width*sizeof(int);
    if (bytes>work.input.length-work.inputOffset || bytes>work.output.length-work.outputOffset) {
        [self.command reject:@"The dispatch exceeds a bound buffer"];
        return;
    }
    work.bytes=bytes;
    work.absolute=self.pipeline.absolute;
    [self.command recordCompute:work];
}
- (void)dispatchThreadgroups:(MTLSize)grid threadsPerThreadgroup:(MTLSize)group {
    if (self.pipeline.imageKernel) { [self encodeImageGrid:grid group:group grouped:YES]; return; }
    if (self.pipeline && self.pipeline.gen12Binary &&
        (self.command.queue.capabilities&IGGT_METAL_RCS_FULL_COMPUTE)) {
        if (!grid.width || grid.width>4096u || grid.height!=1 || grid.depth!=1 ||
            !group.width || group.width>256u || group.height!=1 || group.depth!=1) {
            [self.command reject:@"Custom compute threadgroup grid out of bounds"];
            return;
        }
        [self dispatchThreads:MTLSizeMake(grid.width*group.width,1,1) threadsPerThreadgroup:group];
        return;
    }
    // Check before multiplication so an oversized grid cannot wrap into range.
    if (!grid.width || grid.width>laneCount/IGGT_METAL_THREADGROUP_WIDTH ||
        grid.height!=1 || grid.depth!=1) {
        [self.command reject:@"Expected up to 12 one-dimensional threadgroups"];
        return;
    }
    [self dispatchThreads:MTLSizeMake(grid.width*IGGT_METAL_THREADGROUP_WIDTH,1,1)
     threadsPerThreadgroup:group];
}
- (void)endEncoding {
    if (_ended) { [self.command reject:@"Encoder already ended"]; return; }
    _ended=YES;
    if (self.nextBlur) [self.command reject:@"Incomplete MPS image filter sequence"];
    self.command.encoderEnded=YES;
}
@end

@interface IGGTBlitEncoder : NSObject
@property (nonatomic, strong) IGGTCommand *command;
@property (atomic, copy) NSString *label;
@property (nonatomic) BOOL ended;
@end

@implementation IGGTBlitEncoder
- (id<MTLDevice>)device { return self.command.queue.device; }
- (void)copyFromBuffer:(id<MTLBuffer>)sourceBuffer sourceOffset:(NSUInteger)sourceOffset
              toBuffer:(id<MTLBuffer>)destinationBuffer destinationOffset:(NSUInteger)destinationOffset
                  size:(NSUInteger)size {
    IGGTBuffer *src=(IGGTBuffer *)sourceBuffer;
    IGGTBuffer *dst=(IGGTBuffer *)destinationBuffer;
    if (self.ended || ![src isKindOfClass:[IGGTBuffer class]] || ![dst isKindOfClass:[IGGTBuffer class]] ||
        src.device!=self.command.queue.device || dst.device!=self.command.queue.device ||
        !size || sourceOffset>src.length || size>src.length-sourceOffset ||
        destinationOffset>dst.length || size>dst.length-destinationOffset) {
        [self.command reject:@"Invalid blit buffer copy parameters"];
        return;
    }
    [self.command.operations addObject:^(IGGTCommand *command) {
        (void)command;
        memmove((uint8_t *)dst.contents+destinationOffset,(const uint8_t *)src.contents+sourceOffset,size);
    }];
}
- (void)fillBuffer:(id<MTLBuffer>)buffer range:(NSRange)range value:(uint8_t)value {
    IGGTBuffer *dst=(IGGTBuffer *)buffer;
    if (self.ended || ![dst isKindOfClass:[IGGTBuffer class]] || dst.device!=self.command.queue.device ||
        !range.length || range.location>dst.length || range.length>dst.length-range.location) {
        [self.command reject:@"Invalid blit fillBuffer range"];
        return;
    }
    [self.command.operations addObject:^(IGGTCommand *command) {
        (void)command;
        memset((uint8_t *)dst.contents+range.location,value,range.length);
    }];
}
- (void)copyFromTexture:(id<MTLTexture>)sourceTexture
            sourceSlice:(NSUInteger)sourceSlice sourceLevel:(NSUInteger)sourceLevel
           sourceOrigin:(MTLOrigin)sourceOrigin sourceSize:(MTLSize)sourceSize
              toTexture:(id<MTLTexture>)destinationTexture
       destinationSlice:(NSUInteger)destinationSlice destinationLevel:(NSUInteger)destinationLevel
      destinationOrigin:(MTLOrigin)destinationOrigin {
    if (self.ended || !sourceTexture || !destinationTexture ||
        sourceTexture.device!=self.command.queue.device || destinationTexture.device!=self.command.queue.device ||
        sourceSlice || sourceLevel || destinationSlice || destinationLevel ||
        sourceOrigin.z || destinationOrigin.z || sourceSize.depth!=1 ||
        !sourceSize.width || !sourceSize.height ||
        (sourceTexture.pixelFormat!=MTLPixelFormatBGRA8Unorm && sourceTexture.pixelFormat!=MTLPixelFormatRGBA8Unorm) ||
        sourceTexture.pixelFormat!=destinationTexture.pixelFormat ||
        sourceOrigin.x>sourceTexture.width || sourceSize.width>sourceTexture.width-sourceOrigin.x ||
        sourceOrigin.y>sourceTexture.height || sourceSize.height>sourceTexture.height-sourceOrigin.y ||
        destinationOrigin.x>destinationTexture.width || sourceSize.width>destinationTexture.width-destinationOrigin.x ||
        destinationOrigin.y>destinationTexture.height || sourceSize.height>destinationTexture.height-destinationOrigin.y) {
        [self.command reject:@"Invalid blit texture copy parameters"];
        return;
    }
    [self.command.operations addObject:^(IGGTCommand *command) {
        const NSUInteger rowBytes=sourceSize.width*4u;
        NSMutableData *tmp=[NSMutableData dataWithLength:rowBytes*sourceSize.height];
        if (!tmp) { command.error=iggtError(kIOReturnNoMemory,@"Texture copy allocation failed"); return; }
        [sourceTexture getBytes:tmp.mutableBytes bytesPerRow:rowBytes
                     fromRegion:MTLRegionMake2D(sourceOrigin.x,sourceOrigin.y,sourceSize.width,sourceSize.height)
                    mipmapLevel:0];
        [destinationTexture replaceRegion:MTLRegionMake2D(destinationOrigin.x,destinationOrigin.y,sourceSize.width,sourceSize.height)
                              mipmapLevel:0 withBytes:tmp.bytes bytesPerRow:rowBytes];
    }];
}
- (void)copyFromBuffer:(id<MTLBuffer>)sourceBuffer sourceOffset:(NSUInteger)sourceOffset
     sourceBytesPerRow:(NSUInteger)sourceBytesPerRow sourceBytesPerImage:(NSUInteger)sourceBytesPerImage
            sourceSize:(MTLSize)sourceSize toTexture:(id<MTLTexture>)destinationTexture
      destinationSlice:(NSUInteger)destinationSlice destinationLevel:(NSUInteger)destinationLevel
     destinationOrigin:(MTLOrigin)destinationOrigin {
    (void)sourceBytesPerImage;
    IGGTBuffer *src=(IGGTBuffer *)sourceBuffer;
    if (self.ended || ![src isKindOfClass:[IGGTBuffer class]] || !destinationTexture ||
        src.device!=self.command.queue.device || destinationTexture.device!=self.command.queue.device ||
        destinationSlice || destinationLevel || !IGGTValidTextureTransfer(destinationTexture,
            destinationOrigin,sourceSize,sourceBytesPerRow,sourceOffset,src.length)) {
        [self.command reject:@"Invalid blit buffer-to-texture copy"];
        return;
    }
    [self.command.operations addObject:^(IGGTCommand *command) {
        (void)command;
        [destinationTexture replaceRegion:MTLRegionMake2D(destinationOrigin.x,destinationOrigin.y,sourceSize.width,sourceSize.height)
                              mipmapLevel:0 withBytes:(const uint8_t *)src.contents+sourceOffset bytesPerRow:sourceBytesPerRow];
    }];
}
- (void)copyFromBuffer:(id<MTLBuffer>)sourceBuffer sourceOffset:(NSUInteger)sourceOffset
     sourceBytesPerRow:(NSUInteger)sourceBytesPerRow sourceBytesPerImage:(NSUInteger)sourceBytesPerImage
            sourceSize:(MTLSize)sourceSize toTexture:(id<MTLTexture>)destinationTexture
      destinationSlice:(NSUInteger)destinationSlice destinationLevel:(NSUInteger)destinationLevel
     destinationOrigin:(MTLOrigin)destinationOrigin options:(MTLBlitOption)options {
    (void)options;
    [self copyFromBuffer:sourceBuffer sourceOffset:sourceOffset sourceBytesPerRow:sourceBytesPerRow
     sourceBytesPerImage:sourceBytesPerImage sourceSize:sourceSize toTexture:destinationTexture
        destinationSlice:destinationSlice destinationLevel:destinationLevel destinationOrigin:destinationOrigin];
}
- (void)copyFromTexture:(id<MTLTexture>)sourceTexture sourceSlice:(NSUInteger)sourceSlice
            sourceLevel:(NSUInteger)sourceLevel sourceOrigin:(MTLOrigin)sourceOrigin
             sourceSize:(MTLSize)sourceSize toBuffer:(id<MTLBuffer>)destinationBuffer
      destinationOffset:(NSUInteger)destinationOffset destinationBytesPerRow:(NSUInteger)destinationBytesPerRow
 destinationBytesPerImage:(NSUInteger)destinationBytesPerImage {
    (void)destinationBytesPerImage;
    IGGTBuffer *dst=(IGGTBuffer *)destinationBuffer;
    if (self.ended || !sourceTexture || ![dst isKindOfClass:[IGGTBuffer class]] ||
        sourceTexture.device!=self.command.queue.device || dst.device!=self.command.queue.device ||
        sourceSlice || sourceLevel || !IGGTValidTextureTransfer(sourceTexture,sourceOrigin,
            sourceSize,destinationBytesPerRow,destinationOffset,dst.length)) {
        [self.command reject:@"Invalid blit texture-to-buffer copy"];
        return;
    }
    [self.command.operations addObject:^(IGGTCommand *command) {
        (void)command;
        [sourceTexture getBytes:(uint8_t *)dst.contents+destinationOffset bytesPerRow:destinationBytesPerRow
                     fromRegion:MTLRegionMake2D(sourceOrigin.x,sourceOrigin.y,sourceSize.width,sourceSize.height)
                    mipmapLevel:0];
    }];
}
- (void)generateMipmapsForTexture:(id<MTLTexture>)texture { (void)texture; }
- (void)synchronizeResource:(id<MTLResource>)resource {
    if (self.ended || !resource || resource.device!=self.command.queue.device) {
        [self.command reject:@"Invalid blit synchronizeResource target"];
        return;
    }
    // Earlier requests have retired synchronously when this operation runs.
    [self.command.operations addObject:^(IGGTCommand *command) { (void)command; }];
}
- (void)endEncoding {
    if (self.ended) [self.command reject:@"Blit encoder already ended"];
    else {
        self.ended=YES;
        self.command.encoderEnded=YES;
    }
}
@end

@implementation IGGTCommand {
    NSLock *_commitLock;
    IGGTReservation *_slot;
    BOOL _ownsCapacity;
    NSMutableDictionary *_userDictionary;
    dispatch_group_t _scheduled;
    dispatch_group_t _completed;
    NSMutableArray<MTLCommandBufferHandler> *_scheduledHandlers;
    NSMutableArray<MTLCommandBufferHandler> *_completedHandlers;
}
- (instancetype)initWithQueue:(IGGTQueue *)queue {
    if ((self=[super init])) {
        _queue=queue;
        dispatch_semaphore_wait(queue.availableBuffers,DISPATCH_TIME_FOREVER);
        _ownsCapacity=YES;
        _commitLock=[NSLock new];
        _userDictionary=[NSMutableDictionary new];
        _scheduled=dispatch_group_create();
        _completed=dispatch_group_create();
        _scheduledHandlers=[NSMutableArray new];
        _completedHandlers=[NSMutableArray new];
        _operations=[NSMutableArray new];
    }
    return self;
}
- (void)dealloc {
    if (_slot) [_queue resolve:_slot work:nil];
    if (_ownsCapacity) dispatch_semaphore_signal(_queue.availableBuffers);
}
- (id<MTLDevice>)device { return self.queue.device; }
- (id<MTLCommandQueue>)commandQueue { return (id<MTLCommandQueue>)self.queue; }
- (BOOL)retainedReferences { return YES; }
- (void)addScheduledHandler:(MTLCommandBufferHandler)handler {
    [_commitLock lock];
    if (self.status<MTLCommandBufferStatusCommitted && handler)
        [_scheduledHandlers addObject:[handler copy]];
    [_commitLock unlock];
}
- (void)addCompletedHandler:(MTLCommandBufferHandler)handler {
    [_commitLock lock];
    if (self.status<MTLCommandBufferStatusCommitted && handler)
        [_completedHandlers addObject:[handler copy]];
    [_commitLock unlock];
}
- (void)reject:(NSString *)reason {
    if (self.status<MTLCommandBufferStatusCommitted && !self.error)
        self.error=iggtError(1,reason);
}
- (id<MTLSharedEvent>)timelineForEvent:(id<MTLEvent>)event {
    if (self.status<MTLCommandBufferStatusCommitted && !(self.encoderCreated && !self.encoderEnded)) {
        if ([(id)event isKindOfClass:IGGTEvent.class] && event.device==self.device)
            return ((IGGTEvent *)event).timeline;
        if ([event conformsToProtocol:@protocol(MTLSharedEvent)] && (!event.device || event.device==self.device))
            return (id<MTLSharedEvent>)event;
    }
    [self reject:@"Event must be shared or device-local and requires no active encoder"];
    return nil;
}
- (void)encodeSignalEvent:(id<MTLEvent>)event value:(uint64_t)value {
    id<MTLSharedEvent> timeline=[self timelineForEvent:event];
    if (!timeline) return;
    [self.operations addObject:^(IGGTCommand *command) {
        (void)command;
        timeline.signaledValue=value;
    }];
}
- (void)encodeWaitForEvent:(id<MTLEvent>)event value:(uint64_t)value {
    id<MTLSharedEvent> timeline=[self timelineForEvent:event];
    if (!timeline) return;
    [self.operations addObject:^(IGGTCommand *command) {
        // Bound a dead producer's impact to this queue. Never execute a
        // dependent operation or signal its completion after a timeout.
        if (![timeline waitUntilSignaledValue:value timeoutMS:10000])
            command.error=iggtError(kIOReturnTimeout,@"Metal event wait timed out");
    }];
}
- (id<MTLComputeCommandEncoder>)computeCommandEncoder {
    const BOOL canCompute=!(self.queue.capabilities&IGGT_METAL_OFFSCREEN_CLEAR) ||
                          ((self.queue.capabilities&IGGT_METAL_RCS_FULL_COMPUTE)!=0u);
    const BOOL activeEnc=self.encoderCreated && !self.encoderEnded;
    if (!canCompute || activeEnc || self.status>=MTLCommandBufferStatusCommitted) {
        [self reject:@"Only one active compute encoder is supported"];
        return nil;
    }
    self.encoderCreated=YES;
    self.encoderEnded=NO;
    IGGTEncoder *encoder=[IGGTEncoder new];
    encoder.command=self;
    return (id<MTLComputeCommandEncoder>)encoder;
}
- (id<MTLComputeCommandEncoder>)computeCommandEncoderWithDispatchType:(MTLDispatchType)type {
    // Concurrent requests also run in order on the serial submission queue.
    if (type!=MTLDispatchTypeSerial && type!=MTLDispatchTypeConcurrent) {
        [self reject:@"Unknown compute dispatch type"];
        return nil;
    }
    return [self computeCommandEncoder];
}
- (id<MTLComputeCommandEncoder>)computeCommandEncoderWithDescriptor:(MTLComputePassDescriptor *)descriptor {
    if (!descriptor) { [self reject:@"Missing compute pass descriptor"]; return nil; }
    for (NSUInteger i=0; i<4; ++i) {
        if (descriptor.sampleBufferAttachments[i].sampleBuffer) {
            [self reject:@"Compute counter sampling is unavailable"];
            return nil;
        }
    }
    return [self computeCommandEncoderWithDispatchType:descriptor.dispatchType];
}
- (id<MTLRenderCommandEncoder>)renderCommandEncoderWithDescriptor:(MTLRenderPassDescriptor *)descriptor {
    const BOOL activeEnc=self.encoderCreated && !self.encoderEnded;
    const BOOL allowMultiPass=(self.queue.capabilities&IGGT_METAL_RCS_FULL_METAL)!=0u;
    if (!(self.queue.capabilities&IGGT_METAL_OFFSCREEN_CLEAR) || activeEnc ||
        (!allowMultiPass && descriptor.stencilAttachment.texture) ||
        (!allowMultiPass && self.hasRender) ||
        self.status>=MTLCommandBufferStatusCommitted) {
        [self reject:@"Render pass unavailable for this command buffer"];
        return nil;
    }
    __weak IGGTCommand *command=self;
    id<MTLRenderCommandEncoder> encoder=IGGTNewClearEncoder(self.device,descriptor,^{
        IGGTCommand *buffer=command;
        if (buffer.encoderEnded) [buffer reject:@"Encoder already ended"];
        buffer.encoderEnded=YES;
    },^(NSString *reason){ [command reject:reason]; });
    if (!encoder) [self reject:@"Unsupported offscreen color clear descriptor"];
    else {
        self.encoderCreated=YES;
        self.encoderEnded=NO;
        [self recordRender:encoder];
    }
    return encoder;
}
- (void)presentDrawable:(id<MTLDrawable>)drawable {
    if (self.status>=MTLCommandBufferStatusCommitted || !drawable || self.pendingDrawable) {
        [self reject:@"Invalid or duplicate presentDrawable:"];
        return;
    }
    self.pendingDrawable=drawable;
}
- (id<MTLBlitCommandEncoder>)blitCommandEncoder {
    const BOOL activeEnc=self.encoderCreated && !self.encoderEnded;
    if (activeEnc || self.status>=MTLCommandBufferStatusCommitted) {
        [self reject:@"An encoder is already active on this command buffer"];
        return nil;
    }
    self.encoderCreated=YES;
    self.encoderEnded=NO;
    IGGTBlitEncoder *encoder=[IGGTBlitEncoder new];
    encoder.command=self;
    return (id<MTLBlitCommandEncoder>)encoder;
}
- (id<MTLBlitCommandEncoder>)blitCommandEncoderWithDescriptor:(MTLBlitPassDescriptor *)descriptor {
    if (!descriptor) { [self reject:@"Missing blit pass descriptor"]; return nil; }
    for (NSUInteger i=0;i<4;++i) {
        if (descriptor.sampleBufferAttachments[i].sampleBuffer) {
            [self reject:@"Blit counter sampling is unavailable"];
            return nil;
        }
    }
    return [self blitCommandEncoder];
}
- (id<MTLParallelRenderCommandEncoder>)parallelRenderCommandEncoderWithDescriptor:(MTLRenderPassDescriptor *)desc {
    (void)desc;
    [self reject:@"Parallel render encoding is unavailable"];
    return nil;
}
- (id<MTLResourceStateCommandEncoder>)resourceStateCommandEncoder {
    [self reject:@"Sparse resource state encoding is unavailable"];
    return nil;
}
- (id<MTLResourceStateCommandEncoder>)resourceStateCommandEncoderWithDescriptor:(MTLResourceStatePassDescriptor *)desc {
    (void)desc;
    return [self resourceStateCommandEncoder];
}
- (id<MTLAccelerationStructureCommandEncoder>)accelerationStructureCommandEncoder {
    [self reject:@"Ray tracing acceleration structures are unavailable"];
    return nil;
}
- (id<MTLAccelerationStructureCommandEncoder>)accelerationStructureCommandEncoderWithDescriptor:(MTLAccelerationStructurePassDescriptor *)desc {
    (void)desc;
    return [self accelerationStructureCommandEncoder];
}
- (void)useResidencySet:(id<MTLResidencySet>)set {
    (void)set;
    [self reject:@"Residency sets are unavailable"];
}
- (void)useResidencySets:(const id<MTLResidencySet> [])sets count:(NSUInteger)count {
    (void)sets;
    if (count) [self reject:@"Residency sets are unavailable"];
}
- (void)enqueue {
    [_commitLock lock];
    if (self.status==MTLCommandBufferStatusNotEnqueued) {
        _slot=[self.queue reserve];
        self.status=MTLCommandBufferStatusEnqueued;
    }
    [_commitLock unlock];
}
- (void)commit {
    [_commitLock lock];
    if (self.status<MTLCommandBufferStatusCommitted) {
        if (self.encoderCreated && !self.encoderEnded)
            [self reject:@"Command buffer has an active encoder"];
        if ([self nativePresent] && (!self.finalGPUIsRender || self.lastGPU+1!=self.operations.count))
            [self reject:@"Direct scanout requires a final render pass"];
        dispatch_group_enter(_scheduled);
        dispatch_group_enter(_completed);
        self.status=MTLCommandBufferStatusCommitted;
        [self.queue resolve:_slot work:^{ [self run]; }];
        _slot=nil;
    }
    [_commitLock unlock];
}
- (void)run {
    id<MTLCommandBuffer> command=(id<MTLCommandBuffer>)self;
    if (self.error) self.status=MTLCommandBufferStatusError;
    else self.status=MTLCommandBufferStatusScheduled;
    dispatch_group_leave(_scheduled);
    // A rejected buffer still reached the head of this serial queue. Core
    // Image waits for its scheduled handler even after an encoding error.
    for (MTLCommandBufferHandler handler in _scheduledHandlers) handler(command);
    if (!self.error) [self submit];
    [_operations removeAllObjects];
    [_scheduledHandlers removeAllObjects];
    // A completion handler can request the next buffer even on a depth-1 queue.
    _ownsCapacity=NO;
    dispatch_semaphore_signal(self.queue.availableBuffers);
    for (MTLCommandBufferHandler handler in _completedHandlers) handler(command);
    [_completedHandlers removeAllObjects];
    dispatch_group_leave(_completed);
}
- (BOOL)nativePresent {
    return self.pendingDrawable && [NSStringFromClass([self.pendingDrawable class]) isEqualToString:@"IGGTLiveDrawable"];
}
// The command owns the operations. Pass it in at execution time to avoid a
// retain cycle. Image dispatches append rendered passes to this same stream.
- (void)recordRender:(id<MTLRenderCommandEncoder>)encoder {
    self.hasRender=YES;
    self.finalGPUIsRender=YES;
    const NSUInteger index=self.operations.count;
    self.lastGPU=index;
    [self.operations addObject:^(IGGTCommand *command) {
        const BOOL last=command.lastGPU==index;
        const BOOL release=last && ([command.label containsString:@"iggt-release"] ||
                                    [encoder.label containsString:@"iggt-release"]);
        const kern_return_t result=IGGTSubmitRenderWithArena(encoder,command.queue.connection,
            command.queue.capabilities,[command.queue arenaStatePtr],
            (last && [command nativePresent]) ? command.pendingDrawable : nil,release);
        if (result!=KERN_SUCCESS)
            command.error=iggtError(result,[NSString stringWithFormat:@"IntelGt offscreen render failed (0x%x)",result]);
    }];
}
- (void)recordCompute:(IGGTDispatch)work {
    self.finalGPUIsRender=NO;
    const NSUInteger index=self.operations.count;
    self.lastGPU=index;
    [self.operations addObject:^(IGGTCommand *command) {
        [command submitCompute:&work last:command.lastGPU==index];
    }];
}
- (void)submit {
    for (IGGTOperation operation in self.operations) {
        operation(self);
        if (self.error) break;
    }
    if (!self.error && self.pendingDrawable && ![self nativePresent]) [self.pendingDrawable present];
    self.status=self.error ? MTLCommandBufferStatusError : MTLCommandBufferStatusCompleted;
}
- (void)submitCompute:(const IGGTDispatch *)work last:(BOOL)last {
    if (work->binary) {
        IGGTFullArenaState *arena=[self.queue arenaStatePtr];
        if (!arena || !arena->arena || arena->arenaBytes<IGGT_FULL_ARENA_BYTES) {
            self.error=iggtError(kIOReturnNotReady,@"Full Metal shared arena is not mapped");
            self.status=MTLCommandBufferStatusError;
            return;
        }
        BOOL uploaded=NO;
        const uint32_t csOff=IGGTFullArenaUploadShader(arena,work->binary.bytes,
                                                       (uint32_t)work->binary.length,&uploaded);
        if (!csOff) {
            self.error=iggtError(kIOReturnNoSpace,@"Shader code heap full");
            self.status=MTLCommandBufferStatusError;
            return;
        }
        const uint32_t inBytes=(uint32_t)work->bytes;
        const uint32_t outOff=((inBytes+63u)&~63u);
        if (outOff+inBytes>IGGT_FULL_DATA_BYTES) {
            self.error=iggtError(kIOReturnBadArgument,@"Compute buffers exceed 2 MiB DATA arena");
            self.status=MTLCommandBufferStatusError;
            return;
        }
        memcpy(arena->arena+IGGT_FULL_DATA_OFFSET,
               (const uint8_t *)work->input.contents+work->inputOffset,inBytes);
        memset(arena->arena+IGGT_FULL_DATA_OFFSET+outOff,0,inBytes);

        struct IgGtFullComputeRequest creq={};
        creq.csCodeOffset=csOff;
        creq.csCodeBytes=(uint32_t)work->binary.length;
        creq.inBufOffset=0u;
        creq.inBufBytes=inBytes;
        creq.outBufOffset=outOff;
        creq.outBufBytes=inBytes;
        creq.groupCountX=(uint32_t)work->groupsX;
        creq.groupCountY=(uint32_t)work->groupsY;
        creq.threadsPerGroup=1u;
        const BOOL releaseAfter=last && [self.label containsString:@"iggt-release"];
        creq.flags=(releaseAfter ? IGGT_RENDER_FLAG_RELEASE_AFTER : 0u) |
                   (uploaded ? IGGT_FULL_FLAG_FLUSH_CODE : 0u);
        if (work->uniforms) {
            const NSUInteger available=work->uniforms.length-work->uniformOffset;
            memcpy(creq.paramsBits,(const uint8_t *)work->uniforms.contents+work->uniformOffset,
                   MIN(available,sizeof(creq.paramsBits)));
        } else if (work->inlineParams) {
            memcpy(creq.paramsBits,work->inlineParams.bytes,work->inlineParams.length);
        }

        struct IgGtFullComputeResponse cresp={};
        size_t outSize=sizeof(cresp);
        const kern_return_t res=IOConnectCallStructMethod(self.queue.connection,
            IGGT_FULL_COMPUTE_SELECTOR,&creq,sizeof(creq),&cresp,&outSize);
        if (res!=KERN_SUCCESS || outSize!=sizeof(cresp)) {
            self.error=iggtError(res!=KERN_SUCCESS ? res : kIOReturnUnderrun,
                                 [NSString stringWithFormat:@"IntelGt Full Compute failed (0x%x)",res]);
            self.status=MTLCommandBufferStatusError;
            return;
        }
        memcpy((uint8_t *)work->output.contents+work->outputOffset,
               arena->arena+IGGT_FULL_DATA_OFFSET+outOff,inBytes);
        return;
    }
    struct IgGtComputeLanesRequest request={};
    struct IgGtComputeSquareResponse response={};
    // Both ABI versions receive a zero-padded payload. Older drivers execute
    // three jobs, while newer ones only schedule the jobs covering this range.
    request.laneCount=(unsigned int)(work->bytes/sizeof(int));
    const uint8_t *input=(const uint8_t *)work->input.contents+work->inputOffset;
    memcpy(&request.data,input,work->bytes);
    size_t outputBytes=sizeof(response);
    const BOOL hasCount=work->absolute || (self.queue.capabilities&IGGT_METAL_COUNTED_SQUARE);
    const uint32_t selector=work->absolute ? IGGT_COMPUTE_ABS_LANES_SELECTOR :
        (hasCount ? IGGT_COMPUTE_SQUARE_LANES_SELECTOR : IGGT_COMPUTE_SQUARE_SELECTOR);
    const kern_return_t result=IOConnectCallStructMethod(self.queue.connection,
        selector,
        hasCount ? (const void *)&request : (const void *)&request.data,
        hasCount ? sizeof(request) : sizeof(request.data),&response,&outputBytes);
    if (result!=KERN_SUCCESS) {
        self.error=iggtError(result,[NSString stringWithFormat:@"IntelGt compute request failed (0x%x)",result]);
        self.status=MTLCommandBufferStatusError;
        return;
    }
    if (outputBytes!=sizeof(response)) {
        self.error=iggtError(kIOReturnUnderrun,@"Unexpected IntelGt compute response size");
        self.status=MTLCommandBufferStatusError;
        return;
    }
    uint8_t *output=(uint8_t *)work->output.contents+work->outputOffset;
    memcpy(output,&response,work->bytes);
}
- (void)waitUntilScheduled { dispatch_group_wait(_scheduled,DISPATCH_TIME_FOREVER); }
- (void)waitUntilCompleted { dispatch_group_wait(_completed,DISPATCH_TIME_FOREVER); }
// MTLCommandBufferSPI
- (void)pushDebugGroup:(NSString *)string { (void)string; }
- (void)popDebugGroup {}
- (void)presentDrawable:(id<MTLDrawable>)drawable options:(NSDictionary *)options {
    (void)options; [self presentDrawable:drawable];
}
- (void)presentDrawable:(id<MTLDrawable>)drawable atTime:(CFTimeInterval)presentationTime {
    (void)presentationTime; [self presentDrawable:drawable];
}
- (void)presentDrawable:(id<MTLDrawable>)drawable afterMinimumDuration:(CFTimeInterval)duration {
    (void)duration; [self presentDrawable:drawable];
}
- (BOOL)isProfilingEnabled { return NO; }
- (void)setProfilingEnabled:(BOOL)enabled { (void)enabled; }
- (NSDictionary *)profilingResults { return @{}; }
// MPS installs its image cache here and looks it up again during initialization.
- (NSMutableDictionary *)userDictionary { return _userDictionary; }
- (id)deadlineProfile { return nil; }
- (void)__waitUntilCompletedAsync:(void (^)(id<MTLCommandBuffer>))block {
    [self waitUntilCompleted]; if (block) block((id<MTLCommandBuffer>)self);
}
- (void)__waitUntilScheduledAsync:(void (^)(id<MTLCommandBuffer>))block {
    [self waitUntilScheduled]; if (block) block((id<MTLCommandBuffer>)self);
}
- (void)addPurgedHeap:(id<MTLHeap>)heap { (void)heap; }
- (void)addPurgedResource:(id<MTLResource>)resource { (void)resource; }
- (BOOL)commitAndWaitUntilSubmitted { [self commit]; [self waitUntilScheduled]; return YES; }
- (BOOL)commitAndHold { [self commit]; return YES; }
- (BOOL)commitAndWaitUntilSubmittedWithDeadline:(uint64_t)deadline { (void)deadline; [self commit]; return YES; }
- (void)commitWithDeadline:(uint64_t)deadline { (void)deadline; [self commit]; }
- (void)encodeConditionalAbortEvent:(id<MTLEvent>)event { (void)event; }
- (void)encodeDashboardFinalizeForResourceGroup:(id)g dashboard:(NSUInteger)d value:(uint64_t)v forIndex:(NSUInteger)i {
    (void)g;(void)d;(void)v;(void)i;
}
- (void)encodeDashboardFinalizeForResourceGroup:(id)g dashboard:(NSUInteger)d values:(const uint64_t *)v
                                        indices:(const NSUInteger *)idx count:(NSUInteger)c {
    (void)g;(void)d;(void)v;(void)idx;(void)c;
}
- (void)encodeDashboardTagForResourceGroup:(id)g { (void)g; }
- (void)encodeSignalEvent:(id<MTLEvent>)event value:(uint64_t)value agentMask:(uint64_t)mask {
    (void)mask; [self encodeSignalEvent:event value:value];
}
- (void)setLogs:(id)logs { (void)logs; }
- (id)logs { return nil; }
- (void)setResponsibleTaskIDs:(const uint32_t *)ids count:(unsigned int)count { (void)ids; (void)count; }
- (void)setSharedIndirectionTable:(id)t { (void)t; }
- (id)sharedIndirectionTable { return nil; }
- (void)setProtectionOptions:(NSUInteger)options { (void)options; }
- (NSUInteger)protectionOptions { return 0; }
- (MTLCommandBufferErrorOption)errorOptions { return MTLCommandBufferErrorOptionNone; }
- (CFTimeInterval)kernelStartTime { return 0.0; }
- (CFTimeInterval)kernelEndTime { return 0.0; }
- (CFTimeInterval)GPUStartTime { return 0.0; }
- (CFTimeInterval)GPUEndTime { return 0.0; }
- (void)encodeWaitForEvent:(id<MTLEvent>)event value:(uint64_t)value timeout:(unsigned int)timeout {
    (void)timeout;
    [self encodeWaitForEvent:event value:value];
}
- (void)encodeDashboardTagForResourceGroup:(id)g dashboard:(NSUInteger)d { (void)g; (void)d; }
@end

uint32_t IGGTFullArenaUploadShader(IGGTFullArenaState *state, const void *bytes,
                                   uint32_t length, BOOL *outUploaded) {
    if (outUploaded) *outUploaded=NO;
    if (!state || !state->arena || state->arenaBytes<IGGT_FULL_ARENA_BYTES ||
        !bytes || length<16u || length>IGGT_FULL_MAX_SHADER_BYTES || (length&15u)!=0u)
        return 0u;
    // Deduplicate identical already-uploaded binaries inside the 1 MiB code heap.
    uint32_t scan=IGGT_FULL_CUSTOM_CODE_MIN;
    while (scan+length<=state->nextCodeOffset) {
        if (memcmp(state->arena+IGGT_FULL_CODE_OFFSET+scan,bytes,length)==0)
            return scan;
        scan+=64u;
    }
    const uint32_t alignedLen=(length+63u)&~63u;
    if (state->nextCodeOffset<IGGT_FULL_CUSTOM_CODE_MIN)
        state->nextCodeOffset=IGGT_FULL_CUSTOM_CODE_MIN;
    if (state->nextCodeOffset>IGGT_FULL_CODE_BYTES || alignedLen>IGGT_FULL_CODE_BYTES-state->nextCodeOffset)
        return 0u;
    const uint32_t off=state->nextCodeOffset;
    memcpy(state->arena+IGGT_FULL_CODE_OFFSET+off,bytes,length);
    if (alignedLen>length)
        memset(state->arena+IGGT_FULL_CODE_OFFSET+off+length,0,alignedLen-length);
    state->nextCodeOffset=off+alignedLen;
    if (outUploaded) *outUploaded=YES;
    return off;
}

@implementation IGGTQueue {
    NSMutableArray<IGGTReservation *> *_reservations;
}
- (instancetype)initWithDevice:(id<MTLDevice>)device service:(io_service_t)service
                  capabilities:(unsigned)capabilities limit:(NSUInteger)limit {
    if ((self=[super init])) {
        if (!limit || limit>LONG_MAX) return nil;
        _maxCommandBufferCount=limit;
        _availableBuffers=dispatch_semaphore_create((long)limit);
        _reservations=[NSMutableArray new];
        const kern_return_t status=IOServiceOpen(service,mach_task_self(),IGGT_CLIENT_TYPE_LEGACY,&_connection);
        if (status!=KERN_SUCCESS) {
            if (!(capabilities&IGGT_METAL_RCS_MULTI_CLIENT)) return nil;
            _connection=IO_OBJECT_NULL;
        }
        _device=device;
        _capabilities=capabilities;
        _submissionQueue=dispatch_queue_create("local.nv3050.IntelGtMetal.compute",DISPATCH_QUEUE_SERIAL);
        _arenaState.nextCodeOffset=IGGT_FULL_CUSTOM_CODE_MIN;
        // In multi-client desktop mode, map the 24 MiB PPGTT arena LAZILY on first
        // actual GPU submission so idle system daemons consume zero arena slots!
        if (_connection && (capabilities&IGGT_METAL_RCS_FULL_METAL) && !(capabilities&IGGT_METAL_RCS_MULTI_CLIENT)) {
            [self mapFullArenaIfNeeded];
        }
    }
    return self;
}
- (IGGTReservation *)reserve {
    IGGTReservation *slot=[IGGTReservation new];
    @synchronized (_reservations) { [_reservations addObject:slot]; }
    return slot;
}
- (void)resolve:(IGGTReservation *)slot work:(dispatch_block_t)work {
    // Enqueue establishes order even when a later command commits first.
    // Never block a submission thread waiting for the earlier commit.
    @synchronized (_reservations) {
        if (!slot && !_reservations.count) { dispatch_async(_submissionQueue,work); return; }
        if (!slot) {
            slot=[IGGTReservation new];
            [_reservations addObject:slot];
        }
        if (work) slot.work=work;
        else [_reservations removeObjectIdenticalTo:slot];
        NSUInteger ready=0;
        for (IGGTReservation *head in _reservations) {
            if (!head.work) break;
            dispatch_async(_submissionQueue,head.work);
            ++ready;
        }
        if (ready) [_reservations removeObjectsInRange:NSMakeRange(0,ready)];
    }
}
- (void)mapFullArenaIfNeeded {
    if (_arenaState.arena || !_connection || !(_capabilities&IGGT_METAL_RCS_FULL_METAL)) return;
    mach_vm_address_t addr=0;
    mach_vm_size_t bytes=0;
    if (IOConnectMapMemory64(_connection,IGGT_FULL_ARENA_MEMORY_TYPE,
                             mach_task_self(),&addr,&bytes,kIOMapAnywhere)==KERN_SUCCESS &&
        addr && bytes>=IGGT_FULL_ARENA_BYTES) {
        _mappedAddr=addr;
        _arenaState.arena=(uint8_t *)(uintptr_t)addr;
        _arenaState.arenaBytes=(size_t)bytes;
    }
}
- (IGGTFullArenaState *)arenaStatePtr {
    [self mapFullArenaIfNeeded];
    return _arenaState.arena ? &_arenaState : NULL;
}
- (void)dealloc {
    if (_connection && _mappedAddr) {
        IOConnectUnmapMemory64(_connection,IGGT_FULL_ARENA_MEMORY_TYPE,mach_task_self(),_mappedAddr);
        _mappedAddr=0;
    }
    if (_connection) IOServiceClose(_connection);
}
- (id<MTLCommandBuffer>)commandBuffer {
    return (id<MTLCommandBuffer>)[[IGGTCommand alloc] initWithQueue:self];
}
- (id<MTLCommandBuffer>)commandBufferWithUnretainedReferences { return [self commandBuffer]; }
- (id<MTLCommandBuffer>)commandBufferWithDescriptor:(MTLCommandBufferDescriptor *)descriptor {
    (void)descriptor; return [self commandBuffer];
}
- (void)insertDebugCaptureBoundary {}
// MTLCommandQueueSPI
- (void)finish { dispatch_sync(_submissionQueue,^{}); }
- (dispatch_queue_t)completionQueue { return _submissionQueue; }
- (dispatch_queue_t)commitQueue { return _submissionQueue; }
- (BOOL)commitSynchronously { return NO; }
- (BOOL)commitsWithQoS { return NO; }
- (BOOL)disableCrossQueueHazardTracking { return NO; }
- (BOOL)executionEnabled { return YES; }
- (void)setExecutionEnabled:(BOOL)enabled { (void)enabled; }
- (BOOL)skipRender { return NO; }
- (void)setSkipRender:(BOOL)skip { (void)skip; }
- (BOOL)isOpenGLQueue { return NO; }
- (BOOL)isProfilingEnabled { return NO; }
- (void)setProfilingEnabled:(BOOL)enabled { (void)enabled; }
- (NSUInteger)qosLevel { return 2; }
- (int)backgroundTrackingPID { return 0; }
- (void)setBackgroundTrackingPID:(int)pid { (void)pid; }
- (NSUInteger)getGPUPriority { return 2; }
- (NSUInteger)getBackgroundGPUPriority { return 2; }
- (BOOL)setGPUPriority:(NSUInteger)priority { (void)priority; return YES; }
- (BOOL)setGPUPriority:(NSUInteger)priority offset:(uint16_t)offset { (void)priority; (void)offset; return YES; }
- (BOOL)setBackgroundGPUPriority:(NSUInteger)priority { (void)priority; return YES; }
- (BOOL)setBackgroundGPUPriority:(NSUInteger)priority offset:(uint16_t)offset { (void)priority; (void)offset; return YES; }
- (void)setCompletionQueue:(dispatch_queue_t)queue { (void)queue; }
- (void)setSubmissionQueue:(dispatch_queue_t)queue { (void)queue; }
@end

static BOOL translateBlendFactor(MTLBlendFactor factor, unsigned int *outFactor) {
    switch (factor) {
        case MTLBlendFactorZero: *outFactor=IGGT_BLEND_ZERO; return YES;
        case MTLBlendFactorOne: *outFactor=IGGT_BLEND_ONE; return YES;
        case MTLBlendFactorSourceColor: *outFactor=IGGT_BLEND_SRC_COLOR; return YES;
        case MTLBlendFactorOneMinusSourceColor: *outFactor=IGGT_BLEND_INV_SRC_COLOR; return YES;
        case MTLBlendFactorSourceAlpha: *outFactor=IGGT_BLEND_SRC_ALPHA; return YES;
        case MTLBlendFactorOneMinusSourceAlpha: *outFactor=IGGT_BLEND_INV_SRC_ALPHA; return YES;
        case MTLBlendFactorDestinationColor: *outFactor=IGGT_BLEND_DST_COLOR; return YES;
        case MTLBlendFactorOneMinusDestinationColor: *outFactor=IGGT_BLEND_INV_DST_COLOR; return YES;
        case MTLBlendFactorDestinationAlpha: *outFactor=IGGT_BLEND_DST_ALPHA; return YES;
        case MTLBlendFactorOneMinusDestinationAlpha: *outFactor=IGGT_BLEND_INV_DST_ALPHA; return YES;
        default: return NO;
    }
}

static BOOL translateBlendOp(MTLBlendOperation op, unsigned int *outOp) {
    switch (op) {
        case MTLBlendOperationAdd: *outOp=IGGT_BLEND_OP_ADD; return YES;
        case MTLBlendOperationSubtract: *outOp=IGGT_BLEND_OP_SUBTRACT; return YES;
        case MTLBlendOperationReverseSubtract: *outOp=IGGT_BLEND_OP_REVERSE_SUBTRACT; return YES;
        case MTLBlendOperationMin: *outOp=IGGT_BLEND_OP_MIN; return YES;
        case MTLBlendOperationMax: *outOp=IGGT_BLEND_OP_MAX; return YES;
        default: return NO;
    }
}

id<MTLBuffer> IGGTNewBufferWithLimit(id<MTLDevice> device, NSUInteger length,
                                     NSUInteger maxBytes, MTLResourceOptions options) {
    const MTLResourceOptions sm=options & MTLResourceStorageModeMask;
    if (!length || length>maxBytes ||
        (sm!=MTLResourceStorageModeShared && sm!=MTLResourceStorageModeManaged && sm!=MTLResourceStorageModePrivate))
        return nil;
    return (id<MTLBuffer>)[[IGGTBuffer alloc] initWithDevice:device length:length options:options];
}

id<MTLBuffer> IGGTNewBufferWithBytesNoCopy(id<MTLDevice> device, void *pointer, NSUInteger length,
                                           NSUInteger maxBytes, MTLResourceOptions options,
                                           void (^deallocator)(void *, NSUInteger)) {
    if (!pointer || !length || length>maxBytes) return nil;
    return (id<MTLBuffer>)[[IGGTBuffer alloc] initWithDevice:device noCopyBytes:pointer length:length
                                                     options:options deallocator:deallocator];
}

id<MTLFence> IGGTNewFence(id<MTLDevice> device) {
    IGGTFence *f=[IGGTFence new]; f.device=device; return (id<MTLFence>)f;
}
id<MTLEvent> IGGTNewEvent(id<MTLDevice> device) {
    IGGTEvent *e=[IGGTEvent new];
    e.device=device;
    e.timeline=[device newSharedEvent];
    return e.timeline ? e : nil;
}
id<MTLHeap> IGGTNewHeap(id<MTLDevice> device, MTLHeapDescriptor *descriptor) {
    if (!descriptor || !descriptor.size) return nil;
    IGGTHeap *h=[IGGTHeap new];
    h.device=device; h.size=descriptor.size; h.storageMode=descriptor.storageMode;
    h.cpuCacheMode=descriptor.cpuCacheMode; h.hazardTrackingMode=descriptor.hazardTrackingMode;
    h.type=descriptor.type;
    return (id<MTLHeap>)h;
}

id<MTLLibrary> IGGTNewLibraryWithData(id<MTLDevice> device, dispatch_data_t data, NSError **error) {
    if (!data) {
        if (error) *error=iggtError(2,@"MTLLibrary data is required");
        return nil;
    }
    const void *buf=NULL; size_t len=0;
    dispatch_data_t contig=dispatch_data_create_map(data,&buf,&len);
    (void)contig;
    IGGTMetallibArchive arch={};
    char errBuf[512]={};
    if (!IGGTParseMetallib(buf,len,&arch,errBuf,sizeof(errBuf))) {
        if (error) *error=iggtError(2,[NSString stringWithUTF8String:errBuf[0] ? errBuf : "Invalid metallib archive"]);
        return nil;
    }
    NSMutableDictionary<NSString *, IGGTFunction *> *dict=[NSMutableDictionary dictionaryWithCapacity:arch.functionCount];
    // Cache NSData slices by (bitcodeOffset, bitcodeBytes) so 612-function libraries sharing 1 AIR blob share 1 NSData!
    NSMutableDictionary<NSNumber *, NSData *> *bcCache=[NSMutableDictionary new];
    for (uint32_t i=0; i<arch.functionCount; ++i) {
        const IGGTMetallibFunctionDesc *fd=&arch.functions[i];
        NSNumber *key=@(((uint64_t)fd->bitcodeOffset<<32)|fd->bitcodeBytes);
        NSData *bc=bcCache[key];
        if (!bc) {
            bc=[NSData dataWithBytes:arch.mtlbCopy+fd->bitcodeOffset length:fd->bitcodeBytes];
            bcCache[key]=bc;
        }
        IGGTFunction *fn=[IGGTFunction new];
        fn.device=device;
        fn.name=[NSString stringWithUTF8String:fd->name];
        fn.airBitcode=bc;
        fn.airStage=fd->stage;
        fn.functionType=(fd->stage==IGGT_SHADER_STAGE_VERTEX) ? MTLFunctionTypeVertex
            : ((fd->stage==IGGT_SHADER_STAGE_COMPUTE) ? MTLFunctionTypeKernel : MTLFunctionTypeFragment);
        dict[fn.name]=fn;
    }
    IGGTFreeMetallib(&arch);
    IGGTLibrary *library=[IGGTLibrary new];
    library.device=device;
    library.compiledFunctions=dict;
    return (id<MTLLibrary>)library;
}

id<MTLBuffer> IGGTNewBuffer(id<MTLDevice> device, NSUInteger length, MTLResourceOptions options) {
    return IGGTNewBufferWithLimit(device,length,bufferBytes,options);
}

id<MTLLibrary> IGGTNewLibrary(id<MTLDevice> device, NSString *source, MTLCompileOptions *options,
                              unsigned capabilities, NSError **error) {
    if (!source) {
        if (error) *error=iggtError(2,@"Shader source is required");
        return nil;
    }
    const BOOL absolute=[source isEqualToString:IGGT_METAL_ABS_SOURCE];
    const BOOL triangle=[source isEqualToString:IGGT_METAL_TRIANGLE_SOURCE];
    const BOOL render3D=[source isEqualToString:IGGT_METAL_RENDER_3D_SOURCE];
    const BOOL square=[source isEqualToString:IGGT_METAL_SQUARE_SOURCE];
    if (absolute || triangle || render3D || square) {
        if (options ||
            (absolute && !(capabilities&IGGT_METAL_ABSOLUTE)) ||
            (triangle && !(capabilities&IGGT_METAL_OFFSCREEN_TRIANGLE)) ||
            (render3D && !(capabilities&IGGT_METAL_RCS_RENDER_PASS))) {
            if (error) *error=iggtError(2,@"Shader source or compile options are unsupported by this IntelGt backend");
            return nil;
        }
        IGGTLibrary *library=[IGGTLibrary new];
        library.device=device;
        library.absolute=absolute;
        library.triangle=triangle;
        library.render3D=render3D;
        return (id<MTLLibrary>)library;
    }

    // Real in-process MSL -> Tiger Lake 12p1 GEN12 compilation!
    if (!(capabilities&(IGGT_METAL_RCS_FULL_METAL|IGGT_METAL_RCS_FULL_COMPUTE))) {
        if (error) *error=iggtError(2,@"Custom MSL compilation requires Full Metal capability");
        return nil;
    }
    IGGTCompiledFunction *compiled=NULL;
    uint32_t count=0;
    char errBuf[512]={};
    if (!IGGTCompileMSLLibrary(source.UTF8String,&compiled,&count,errBuf,sizeof(errBuf))) {
        if (error) *error=iggtError(2,[NSString stringWithUTF8String:errBuf[0] ? errBuf : "MSL compile failed"]);
        return nil;
    }
    NSMutableDictionary<NSString *, IGGTFunction *> *dict=[NSMutableDictionary dictionaryWithCapacity:count];
    for (uint32_t i=0; i<count; ++i) {
        IGGTFunction *fn=[IGGTFunction new];
        fn.device=device;
        fn.name=[NSString stringWithUTF8String:compiled[i].name];
        fn.functionType=(compiled[i].stage==IGGT_SHADER_STAGE_VERTEX) ? MTLFunctionTypeVertex
            : ((compiled[i].stage==IGGT_SHADER_STAGE_FRAGMENT) ? MTLFunctionTypeFragment : MTLFunctionTypeKernel);
        fn.gen12Binary=[NSData dataWithBytes:compiled[i].binary length:compiled[i].binaryBytes];
        fn.usesTexture=compiled[i].usesTexture!=0;
        fn.usesPushConstants=compiled[i].usesPushConstants!=0;
        dict[fn.name]=fn;
    }
    IGGTFreeCompiledFunctions(compiled,count);
    IGGTLibrary *library=[IGGTLibrary new];
    library.device=device;
    library.compiledFunctions=dict;
    return (id<MTLLibrary>)library;
}

id<MTLComputePipelineState> IGGTNewPipeline(id<MTLDevice> device, id<MTLFunction> function, NSError **error) {
    IGGTFunction *fn=(IGGTFunction *)function;
    if (![(id)function isKindOfClass:[IGGTFunction class]] || fn.device!=device ||
        fn.functionType!=MTLFunctionTypeKernel) {
        if (error) *error=iggtError(3,@"Function does not belong to this IntelGt device");
        return nil;
    }
    IGGTImageKernel kernel=fn.imageKernel ?: IGGTBlurKernel(fn.name,fn.airBitcode,fn.functionConstantsDesc);
    if (!kernel && ![fn ensureCompiledWithError:error]) return nil;
    IGTTPipeline *pipeline=[IGTTPipeline new];
    pipeline.device=device;
    pipeline.absolute=fn.absolute;
    pipeline.imageKernel=kernel;
    pipeline.gen12Binary=fn.gen12Binary;
    return (id<MTLComputePipelineState>)pipeline;
}

static BOOL translateFloatVertexFormat(MTLVertexFormat fmt, unsigned int *outCount) {
    if (fmt==MTLVertexFormatFloat2) { *outCount=2u; return YES; }
    if (fmt==MTLVertexFormatFloat3) { *outCount=3u; return YES; }
    if (fmt==MTLVertexFormatFloat4) { *outCount=4u; return YES; }
    return NO;
}

static BOOL parseVertexDescriptor(MTLVertexDescriptor *vd, IGGTRenderPipelineConfig *cfg) {
    if (!vd) return YES;
    BOOL anyAttr=NO, anyLayout=NO;
    NSUInteger activeBufIdx=NSNotFound;
    for (NSUInteger i=0; i<31; ++i) {
        if (vd.attributes[i].format!=MTLVertexFormatInvalid) anyAttr=YES;
        if (vd.layouts[i].stride!=0) {
            anyLayout=YES;
            if (activeBufIdx==NSNotFound) activeBufIdx=i;
            else return NO;
        }
    }
    if (!anyAttr && !anyLayout) return YES;
    if (activeBufIdx!=0 && activeBufIdx!=1) return NO;

    MTLVertexBufferLayoutDescriptor *lay=vd.layouts[activeBufIdx];
    if (!lay.stride || lay.stride>128 || (lay.stride%sizeof(float))!=0 ||
        lay.stepFunction!=MTLVertexStepFunctionPerVertex || lay.stepRate!=1)
        return NO;

    MTLVertexAttributeDescriptor *a0=vd.attributes[0];
    unsigned int posCount=0u;
    if (!translateFloatVertexFormat(a0.format,&posCount) || a0.bufferIndex!=activeBufIdx ||
        (a0.offset%sizeof(float))!=0 || a0.offset>lay.stride ||
        posCount*sizeof(float)>lay.stride-a0.offset)
        return NO;

    // Recognize QuartzCore CA::OGL::Vertex layout (bufIdx=1, stride=48, attr0=Float4 pos, attr1=Float2 uv0, attr3=UChar4Norm color)!
    MTLVertexAttributeDescriptor *a1=vd.attributes[1];
    MTLVertexAttributeDescriptor *a3=vd.attributes[3];
    if (activeBufIdx==1 && a3.format==MTLVertexFormatUChar4Normalized &&
        a3.bufferIndex==activeBufIdx && a3.offset+4u<=lay.stride) {
        cfg->hasVertexDesc=YES;
        cfg->vertexBufferIndex=1u;
        cfg->vertexStride=(unsigned int)lay.stride;
        cfg->posOffset=(unsigned int)a0.offset;
        cfg->posComponents=posCount;
        cfg->attrOffset=(unsigned int)a3.offset;
        cfg->attrComponents=4u;
        cfg->attrIsUChar4Norm=YES;
        if (a1.format==MTLVertexFormatFloat2 && a1.bufferIndex==activeBufIdx && a1.offset+8u<=lay.stride) {
            cfg->hasUvAttr=YES;
            cfg->uvOffset=(unsigned int)a1.offset;
        }
        return YES;
    }

    for (NSUInteger i=2; i<31; ++i)
        if (vd.attributes[i].format!=MTLVertexFormatInvalid) return NO;

    unsigned int attrCount=0u;
    unsigned int attrOff=0u;
    if (a1.format!=MTLVertexFormatInvalid) {
        if (!translateFloatVertexFormat(a1.format,&attrCount) || a1.bufferIndex!=activeBufIdx ||
            (a1.offset%sizeof(float))!=0 || a1.offset>lay.stride ||
            attrCount*sizeof(float)>lay.stride-a1.offset)
            return NO;
        attrOff=(unsigned int)a1.offset;
    }
    cfg->hasVertexDesc=YES;
    cfg->vertexBufferIndex=(unsigned int)activeBufIdx;
    cfg->vertexStride=(unsigned int)lay.stride;
    cfg->posOffset=(unsigned int)a0.offset;
    cfg->posComponents=posCount;
    cfg->attrOffset=attrOff;
    cfg->attrComponents=attrCount;
    return YES;
}

id<MTLRenderPipelineState> IGGTNewTrianglePipeline(id<MTLDevice> device,
    MTLRenderPipelineDescriptor *descriptor, NSError **error) {
    if (!descriptor) {
        if (error) *error=iggtError(5,@"A render pipeline descriptor is required");
        return nil;
    }
    IGGTFunction *vertex=(IGGTFunction *)descriptor.vertexFunction;
    IGGTFunction *fragment=(IGGTFunction *)descriptor.fragmentFunction;
    const MTLPixelFormat colorFmt=descriptor.colorAttachments[0].pixelFormat;
    const BOOL validColorFmt=(colorFmt==MTLPixelFormatBGRA8Unorm || colorFmt==MTLPixelFormatBGRA8Unorm_sRGB ||
                              colorFmt==MTLPixelFormatRGBA8Unorm || colorFmt==MTLPixelFormatRGBA8Unorm_sRGB);
    if (![vertex isKindOfClass:[IGGTFunction class]] || ![fragment isKindOfClass:[IGGTFunction class]] ||
        vertex.device!=device || fragment.device!=device ||
        vertex.functionType!=MTLFunctionTypeVertex || fragment.functionType!=MTLFunctionTypeFragment ||
        !validColorFmt ||
        (descriptor.stencilAttachmentPixelFormat!=MTLPixelFormatInvalid &&
         (descriptor.stencilAttachmentPixelFormat!=MTLPixelFormatStencil8 ||
          descriptor.depthAttachmentPixelFormat!=MTLPixelFormatInvalid || descriptor.rasterSampleCount!=1))) {
        if (error) *error=iggtError(5,@"Only bounded BGRA8/RGBA8 render pipelines are supported");
        return nil;
    }
    // RenderBox carries an RG16Float attachment even for pipelines that
    // disable all its writes. The encoder also checks both discard actions.
    MTLRenderPipelineColorAttachmentDescriptor *aux=descriptor.colorAttachments[1];
    const BOOL discardRG16=aux.pixelFormat==MTLPixelFormatRG16Float && aux.writeMask==MTLColorWriteMaskNone &&
        !aux.blendingEnabled && descriptor.stencilAttachmentPixelFormat==MTLPixelFormatStencil8;
    for (NSUInteger index=discardRG16 ? 2 : 1; index<8; ++index)
        if (descriptor.colorAttachments[index].pixelFormat!=MTLPixelFormatInvalid) {
            if (error) *error=iggtError(5,@"Only one color attachment is supported");
            return nil;
        }

    IGGTRenderPipelineConfig config={};
    config.discardRG16=discardRG16;
    if (discardRG16) {
        MTLRenderPipelineColorAttachmentDescriptor *color=descriptor.colorAttachments[0];
        config.renderBox=IGGTRenderBoxShader(vertex.name,vertex.airBitcode,fragment.name,fragment.airBitcode,
                                               fragment.functionConstantsDesc,color.blendingEnabled,&config.continuousCorners);
        if (!config.renderBox || (colorFmt!=MTLPixelFormatBGRA8Unorm && colorFmt!=MTLPixelFormatRGBA8Unorm) ||
            color.writeMask!=MTLColorWriteMaskAll ||
            (color.blendingEnabled && (color.sourceRGBBlendFactor!=MTLBlendFactorOne ||
             color.sourceAlphaBlendFactor!=MTLBlendFactorOne || color.destinationRGBBlendFactor!=MTLBlendFactorOneMinusSourceAlpha ||
             color.destinationAlphaBlendFactor!=MTLBlendFactorOneMinusSourceAlpha ||
             color.rgbBlendOperation!=MTLBlendOperationAdd || color.alphaBlendOperation!=MTLBlendOperationAdd))) {
            if (error) *error=iggtError(5,@"Unsupported RenderBox specialization or blend state");
            return nil;
        }
    }
    if (!config.renderBox && (![vertex ensureCompiledWithError:error] || ![fragment ensureCompiledWithError:error]))
        return nil;
    config.expectsStencil=descriptor.stencilAttachmentPixelFormat==MTLPixelFormatStencil8;
    const BOOL isLegacy2D=!vertex.gen12Binary && !fragment.gen12Binary &&
                          [vertex.name isEqualToString:@"iggt_triangle_vertex_main"] &&
                          [fragment.name isEqualToString:@"iggt_triangle_fragment_main"];
    const BOOL isBuiltinVs=(!vertex.gen12Binary && [vertex.name isEqualToString:@"iggt_render3d_vertex_main"]) ||
                           vertex.isQuartzCoreBuiltin;
    const BOOL is3DColor=(!fragment.gen12Binary && [fragment.name isEqualToString:@"iggt_render3d_color_fragment_main"]) ||
                         (fragment.isQuartzCoreBuiltin && fragment.qcPsMode==IGGT_PS_MODE_VERTEX_COLOR);
    const BOOL is3DTex=(!fragment.gen12Binary && [fragment.name isEqualToString:@"iggt_render3d_texture_fragment_main"]) ||
                       (fragment.isQuartzCoreBuiltin && fragment.qcPsMode==IGGT_PS_MODE_TEXTURE_2D);
    const BOOL is3DLitTex=(!fragment.gen12Binary && [fragment.name isEqualToString:@"iggt_render3d_lit_texture_fragment_main"]) ||
                          (fragment.isQuartzCoreBuiltin && fragment.qcPsMode==IGGT_PS_MODE_LIT_TEXTURE_2D);
    const BOOL validVs=config.renderBox || isBuiltinVs || (vertex.gen12Binary!=nil);
    const BOOL validPs=config.renderBox || is3DColor || is3DTex || is3DLitTex || (fragment.gen12Binary!=nil);
    if (!isLegacy2D && !(validVs && validPs)) {
        if (error) *error=iggtError(5,@"Unsupported vertex/fragment function pair");
        return nil;
    }
    if (isLegacy2D) {
        if (colorFmt!=MTLPixelFormatBGRA8Unorm ||
            config.expectsStencil ||
            descriptor.depthAttachmentPixelFormat!=MTLPixelFormatInvalid ||
            descriptor.colorAttachments[0].blendingEnabled) {
            if (error) *error=iggtError(5,@"Legacy 2D triangle pipeline only supports BGRA8 without depth or blending");
            return nil;
        }
        config.is3D=NO;
        config.psMode=IGGT_PS_MODE_VERTEX_COLOR;
    } else {
        if (descriptor.depthAttachmentPixelFormat!=MTLPixelFormatInvalid &&
            descriptor.depthAttachmentPixelFormat!=MTLPixelFormatDepth32Float) {
            if (error) *error=iggtError(5,@"Only Depth32Float depth attachments are supported");
            return nil;
        }
        config.is3D=YES;
        config.psMode=is3DLitTex ? IGGT_PS_MODE_LIT_TEXTURE_2D :
                      (is3DTex ? IGGT_PS_MODE_TEXTURE_2D : IGGT_PS_MODE_VERTEX_COLOR);
        if (vertex.gen12Binary && !config.renderBox) {
            config.hasCustomVs=YES;
            config.vsUsesPushConstants=vertex.usesPushConstants;
            config.vsBinaryBytes=vertex.gen12Binary.bytes;
            config.vsBinaryLength=(unsigned int)vertex.gen12Binary.length;
        }
        if (config.renderBox && config.renderBox!=IGGTRBPlane) {
            NSData *binary=IGGTRenderBoxFragment(config.renderBox);
            if (!binary.length || binary.length>IGGT_FULL_MAX_SHADER_BYTES) {
                if (error) *error=iggtError(5,@"RenderBox fragment compilation failed");
                return nil;
            }
            // The four shader variants are retained by the process-wide cache.
            config.hasCustomPs=YES;
            config.psUsesPushConstants=YES;
            config.psUsesTexture=config.renderBox==IGGTRBMask;
            config.psBinaryBytes=binary.bytes;
            config.psBinaryLength=(unsigned)binary.length;
        } else if (fragment.gen12Binary && !config.renderBox) {
            config.hasCustomPs=YES;
            config.psUsesPushConstants=fragment.usesPushConstants;
            config.psUsesTexture=fragment.usesTexture;
            config.psBinaryBytes=fragment.gen12Binary.bytes;
            config.psBinaryLength=(unsigned int)fragment.gen12Binary.length;
        }
        config.expectsDepth=descriptor.depthAttachmentPixelFormat==MTLPixelFormatDepth32Float;
        if (!parseVertexDescriptor(descriptor.vertexDescriptor,&config) || (config.renderBox && config.hasVertexDesc)) {
            if (error) *error=iggtError(5,@"Unsupported MTLVertexDescriptor layout or format");
            return nil;
        }
        if (vertex.isQuartzCoreBuiltin && !config.hasVertexDesc) {
            config.hasVertexDesc=YES;
            config.vertexBufferIndex=1u;
            config.vertexStride=48u;
            config.posOffset=0u;
            config.posComponents=4u;
            config.attrOffset=32u;
            config.attrComponents=4u;
            config.attrIsUChar4Norm=YES;
            config.hasUvAttr=YES;
            config.uvOffset=16u;
        }
        MTLRenderPipelineColorAttachmentDescriptor *att=descriptor.colorAttachments[0];
        const MTLColorWriteMask wm=att.writeMask;
        config.colorWriteDisableMask=
            ((wm&MTLColorWriteMaskBlue)  ? 0u : IGGT_WRITE_DISABLE_BLUE) |
            ((wm&MTLColorWriteMaskGreen) ? 0u : IGGT_WRITE_DISABLE_GREEN) |
            ((wm&MTLColorWriteMaskRed)   ? 0u : IGGT_WRITE_DISABLE_RED) |
            ((wm&MTLColorWriteMaskAlpha) ? 0u : IGGT_WRITE_DISABLE_ALPHA);
        if (att.blendingEnabled) {
            config.blendEnable=YES;
            if (!translateBlendFactor(att.sourceRGBBlendFactor,&config.srcColorFactor) ||
                !translateBlendFactor(att.destinationRGBBlendFactor,&config.dstColorFactor) ||
                !translateBlendOp(att.rgbBlendOperation,&config.colorBlendOp) ||
                !translateBlendFactor(att.sourceAlphaBlendFactor,&config.srcAlphaFactor) ||
                !translateBlendFactor(att.destinationAlphaBlendFactor,&config.dstAlphaFactor) ||
                !translateBlendOp(att.alphaBlendOperation,&config.alphaBlendOp)) {
                if (error) *error=iggtError(5,@"Unsupported blend factor or blend operation");
                return nil;
            }
        }
    }

    IGGTRenderPipeline *pipeline=[IGGTRenderPipeline new];
    pipeline.device=device;
    pipeline.vertexFunction=(id<MTLFunction>)vertex;
    pipeline.fragmentFunction=(id<MTLFunction>)fragment;
    pipeline.config=config;
    return (id<MTLRenderPipelineState>)pipeline;
}

BOOL IGGTIsTrianglePipeline(id pipeline, id<MTLDevice> device) {
    return [pipeline isKindOfClass:[IGGTRenderPipeline class]] &&
        ((IGGTRenderPipeline *)pipeline).device==device;
}

BOOL IGGTGetRenderPipelineConfig(id pipeline, id<MTLDevice> device, IGGTRenderPipelineConfig *outConfig) {
    if (!IGGTIsTrianglePipeline(pipeline,device)) return NO;
    if (outConfig) *outConfig=((IGGTRenderPipeline *)pipeline).config;
    return YES;
}

id<MTLCommandQueue> IGGTNewQueue(id<MTLDevice> device, io_service_t service, unsigned capabilities) {
    return IGGTNewLimitedQueue(device,service,capabilities,64);
}

id<MTLCommandQueue> IGGTNewLimitedQueue(id<MTLDevice> device, io_service_t service, unsigned capabilities,
                                         NSUInteger maxCommandBufferCount) {
    return (id<MTLCommandQueue>)[[IGGTQueue alloc] initWithDevice:device service:service
                                                   capabilities:capabilities limit:maxCommandBufferCount];
}
