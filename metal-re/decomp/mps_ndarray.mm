/* Instruction-matching pure-raw Objective-C++ decompilation of 26B131-arm64e
 * MPSNDArray.framework (Apple's Metal Performance Shaders NDArray & A19/M-series
 * quantization/sort/scan/conv runtime: MPSNDArrayAffineQuantizationDescriptor,
 * MPSNDArrayQuantizationDescriptor, MPSNDArrayMatMulDeviceBehavior,
 * MPSNDArraySortDeviceBehaviors/A19, MPSNDArrayScanDeviceBehaviors/A19,
 * MPSPluginNDArrayConvolutionDescriptor, and NDArray descriptor accessors).
 */

#define nil ((id)0)
using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int64_t = long long;
using size_t = unsigned long;
using BOOL = bool;

__attribute__((objc_root_class))
@interface NSObject {
    Class isa;
}
@end

struct MTLSize3 {
    size_t w, h, d;
};

extern "C" {
bool mpsnd_matmul_quant_vec_pref(const void *self, const uint64_t *data) {
    (void)self;
    if (data[2] < 5ULL)
        return true;
    return data[3] < 5ULL;
}

MTLSize3 mpsnd_get_threads_8(const void *self) {
    return *(const MTLSize3 *)((const char *)self + 8);
}

int64_t mpsnd_affine_get_zp_idx(const uint8_t *self) {
    if (!self) return -1;
    return self[0x18] ? 1 : -1;
}

int64_t mpsnd_affine_get_minval_idx(const uint8_t *self) {
    if (!self || self[0x19] != 1) return -1;
    return self[0x18] ? 2 : 1;
}

int64_t mpsnd_affine_get_dq_scale_idx(const uint8_t *self) {
    if (!self || self[0x1a] != 1) return -1;
    if (self[0x18] & 1)
        return (self[0x19] & 1) ? 3 : 2;
    return (self[0x19] & 1) ? 2 : 1;
}

int64_t mpsnd_affine_get_dq_minval_idx(const uint8_t *self) {
    if (!self || self[0x1b] != 1) return -1;
    if (self[0x18] & 1)
        return (self[0x19] & 1) ? 4 : 3;
    return (self[0x19] & 1) ? 3 : 2;
}
}

@interface MPSNDArrayASTCQuantizationDescriptor : NSObject
@end
@implementation MPSNDArrayASTCQuantizationDescriptor
- (uint32_t)getNDArrayCount { return (uint32_t)1; }
- (uint8_t)hasMinValue { return *(const uint8_t *)((const char *)self + 0x18); }
- (void)setHasMinValue:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x18)) = a0; }
@end

@interface MPSNDArrayAffineInt4Dequantize : NSObject
@end
@implementation MPSNDArrayAffineInt4Dequantize
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayAffineQuantizationDescriptor : NSObject
@end
@implementation MPSNDArrayAffineQuantizationDescriptor
- (uint8_t)hasZeroPoint { return *(const uint8_t *)((const char *)self + 0x18); }
- (void)setHasZeroPoint:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x18)) = a0; }
- (uint8_t)hasMinValue { return *(const uint8_t *)((const char *)self + 0x19); }
- (void)setHasMinValue:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x19)) = a0; }
- (uint8_t)hasDoubleQuantScale { return *(const uint8_t *)((const char *)self + 0x1a); }
- (void)setHasDoubleQuantScale:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x1a)) = a0; }
- (uint8_t)hasDoubleQuantMinVal { return *(const uint8_t *)((const char *)self + 0x1b); }
- (void)setHasDoubleQuantMinVal:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x1b)) = a0; }
- (uint8_t)implicitZeroPoint { return *(const uint8_t *)((const char *)self + 0x1c); }
@end

@interface MPSNDArrayBandPart : NSObject
@end
@implementation MPSNDArrayBandPart
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)2; }
@end

@interface MPSNDArrayBinaryKernel : NSObject
@end
@implementation MPSNDArrayBinaryKernel
+ (uint32_t)expectedVirtualSourceCount { return (uint32_t)2; }
@end

@interface MPSNDArrayBinaryPrimaryGradientKernel : NSObject
@end
@implementation MPSNDArrayBinaryPrimaryGradientKernel
+ (uint32_t)expectedVirtualSourceCount { return (uint32_t)3; }
@end

@interface MPSNDArrayBinarySecondaryGradientKernel : NSObject
@end
@implementation MPSNDArrayBinarySecondaryGradientKernel
+ (uint32_t)expectedVirtualSourceCount { return (uint32_t)3; }
@end

@interface MPSNDArrayCol2imKernel : NSObject
@end
@implementation MPSNDArrayCol2imKernel
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayConvolution2D : NSObject
@end
@implementation MPSNDArrayConvolution2D
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayConvolution2DDescriptor : NSObject
@end
@implementation MPSNDArrayConvolution2DDescriptor
- (uint64_t)kernelWidth { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setKernelWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)kernelHeight { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setKernelHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)inputFeatureChannels { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setInputFeatureChannels:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)outputFeatureChannels { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setOutputFeatureChannels:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)strideInPixelsX { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setStrideInPixelsX:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)strideInPixelsY { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setStrideInPixelsY:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)groups { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setGroups:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint64_t)dilationRateInX { return *(const uint64_t *)((const char *)self + 0x40); }
- (void)setDilationRateInX:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x40)) = a0; }
- (uint64_t)dilationRateInY { return *(const uint64_t *)((const char *)self + 0x48); }
- (void)setDilationRateInY:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x48)) = a0; }
- (uint32_t)dataFormat { return *(const uint32_t *)((const char *)self + 0x58); }
- (void)setDataFormat:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x58)) = a0; }
- (uint32_t)weightsFormat { return *(const uint32_t *)((const char *)self + 0x5c); }
- (void)setWeightsFormat:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x5c)) = a0; }
@end

@interface MPSNDArrayConvolution2DGradientWithInput : NSObject
@end
@implementation MPSNDArrayConvolution2DGradientWithInput
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayConvolution2DGradientWithWeights : NSObject
@end
@implementation MPSNDArrayConvolution2DGradientWithWeights
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayConvolution3D : NSObject
@end
@implementation MPSNDArrayConvolution3D
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)5; }
@end

@interface MPSNDArrayConvolution3DGradientWithInput : NSObject
@end
@implementation MPSNDArrayConvolution3DGradientWithInput
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)5; }
@end

@interface MPSNDArrayConvolution3DGradientWithWeights : NSObject
@end
@implementation MPSNDArrayConvolution3DGradientWithWeights
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)5; }
@end

@interface MPSNDArrayCostVolume : NSObject
@end
@implementation MPSNDArrayCostVolume
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
- (uint32_t)supportsGradientForSourceIndex:(uint64_t)a0 { return (uint32_t)0; }
@end

@interface MPSNDArrayCostVolumeDescriptor : NSObject
@end
@implementation MPSNDArrayCostVolumeDescriptor
- (uint32_t)samplingMode { return *(const uint32_t *)((const char *)self + 0x8); }
- (void)setSamplingMode:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
- (uint32_t)nearestMode { return *(const uint32_t *)((const char *)self + 0xc); }
- (void)setNearestMode:(uint32_t)a0 { *((uint32_t *)((char *)self + 0xc)) = a0; }
- (uint32_t)dataFormat { return *(const uint32_t *)((const char *)self + 0x10); }
- (void)setDataFormat:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x10)) = a0; }
- (uint32_t)paddingMode { return *(const uint32_t *)((const char *)self + 0x14); }
- (void)setPaddingMode:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x14)) = a0; }
- (uint8_t)relativeCoordinates { return *(const uint8_t *)((const char *)self + 0x18); }
- (void)setRelativeCoordinates:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x18)) = a0; }
- (uint8_t)normalizeCoordinates { return *(const uint8_t *)((const char *)self + 0x19); }
- (void)setNormalizeCoordinates:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x19)) = a0; }
- (uint8_t)alignCorners { return *(const uint8_t *)((const char *)self + 0x1a); }
- (void)setAlignCorners:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x1a)) = a0; }
- (uint8_t)coordinate1DInWidth { return *(const uint8_t *)((const char *)self + 0x1b); }
- (void)setCoordinate1DInWidth:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x1b)) = a0; }
- (double)constantValue { return *(const double *)((const char *)self + 0x20); }
- (void)setConstantValue:(double)a0 { *((double *)((char *)self + 0x20)) = a0; }
@end

@interface MPSNDArrayCropResize : NSObject
@end
@implementation MPSNDArrayCropResize
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayDecompositionLU : NSObject
@end
@implementation MPSNDArrayDecompositionLU
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)2; }
@end

@interface MPSNDArrayDepthwiseConvolution2DDescriptor : NSObject
@end
@implementation MPSNDArrayDepthwiseConvolution2DDescriptor
- (uint64_t)channelMultiplier { return *(const uint64_t *)((const char *)self + 0x50); }
- (void)setChannelMultiplier:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x50)) = a0; }
@end

@interface MPSNDArrayDepthwiseConvolutionKernel : NSObject
@end
@implementation MPSNDArrayDepthwiseConvolutionKernel
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
- (uint32_t)usesVectorFunctionsOnOutput:(uint64_t)a0 { return (uint32_t)0; }
@end

@interface MPSNDArrayDequantize : NSObject
@end
@implementation MPSNDArrayDequantize
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayFourierTransform : NSObject
@end
@implementation MPSNDArrayFourierTransform
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
- (uint32_t)usesVectorFunctionsOnOutput:(uint64_t)a0 { return (uint32_t)0; }
@end

@interface MPSNDArrayFusedDepthwisePointwiseConvolution : NSObject
@end
@implementation MPSNDArrayFusedDepthwisePointwiseConvolution
+ (uint32_t)supportsPrefixForDevice:(uint64_t)a0 { return (uint32_t)0; }
+ (uint32_t)supportsPostfixForDevice:(uint64_t)a0 { return (uint32_t)1; }
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayFusedDepthwisePointwiseConvolutionDescriptor : NSObject
@end
@implementation MPSNDArrayFusedDepthwisePointwiseConvolutionDescriptor
- (uint64_t)kernelWidth { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setKernelWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)kernelHeight { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setKernelHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)inputFeatureChannels { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setInputFeatureChannels:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)outputFeatureChannels { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setOutputFeatureChannels:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)strideInPixelsX { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setStrideInPixelsX:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)strideInPixelsY { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setStrideInPixelsY:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)groups { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setGroups:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint64_t)dilationRateInX { return *(const uint64_t *)((const char *)self + 0x40); }
- (void)setDilationRateInX:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x40)) = a0; }
- (uint64_t)dilationRateInY { return *(const uint64_t *)((const char *)self + 0x48); }
- (void)setDilationRateInY:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x48)) = a0; }
- (uint32_t)inputDataFormat { return *(const uint32_t *)((const char *)self + 0x58); }
- (void)setInputDataFormat:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x58)) = a0; }
- (uint32_t)outputDataFormat { return *(const uint32_t *)((const char *)self + 0x5c); }
- (void)setOutputDataFormat:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x5c)) = a0; }
- (uint32_t)depthwiseWeightsFormat { return *(const uint32_t *)((const char *)self + 0x60); }
- (void)setDepthwiseWeightsFormat:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x60)) = a0; }
- (uint32_t)pointwiseWeightsFormat { return *(const uint32_t *)((const char *)self + 0x64); }
- (void)setPointwiseWeightsFormat:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x64)) = a0; }
@end

@interface MPSNDArrayGather : NSObject
@end
@implementation MPSNDArrayGather
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)1; }
@end

@interface MPSNDArrayGatherGradient : NSObject
@end
@implementation MPSNDArrayGatherGradient
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)1; }
@end

@interface MPSNDArrayGatherMatrixMultiplication : NSObject
@end
@implementation MPSNDArrayGatherMatrixMultiplication
+ (uint32_t)supportsPrefixForDevice:(uint64_t)a0 { return (uint32_t)0; }
+ (uint32_t)supportsPostfixForDevice:(uint64_t)a0 { return (uint32_t)1; }
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 destinationArrays:(uint64_t)a1 kernelDAGObject:(uint64_t)a2 { return (uint32_t)4; }
@end

@interface MPSNDArrayGatherND : NSObject
@end
@implementation MPSNDArrayGatherND
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)16; }
@end

@interface MPSNDArrayGatherNDGradient : NSObject
@end
@implementation MPSNDArrayGatherNDGradient
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)16; }
@end

@interface MPSNDArrayGridSample : NSObject
@end
@implementation MPSNDArrayGridSample
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayHammingDistanceKernel : NSObject
@end
@implementation MPSNDArrayHammingDistanceKernel
- (uint32_t)supportsGradientForSourceIndex:(uint64_t)a0 { return (uint32_t)0; }
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayIdentity : NSObject
@end
@implementation MPSNDArrayIdentity
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
- (uint32_t)usesVectorFunctionsOnOutput:(uint64_t)a0 { return (uint32_t)0; }
@end

@interface MPSNDArrayIm2colDescriptor : NSObject
@end
@implementation MPSNDArrayIm2colDescriptor
- (uint64_t)kernelWidth { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setKernelWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)kernelHeight { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setKernelHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)strideInPixelsX { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setStrideInPixelsX:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)strideInPixelsY { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setStrideInPixelsY:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)dilationRateInX { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setDilationRateInX:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)dilationRateInY { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setDilationRateInY:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)paddingTop { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setPaddingTop:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint64_t)paddingBottom { return *(const uint64_t *)((const char *)self + 0x40); }
- (void)setPaddingBottom:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x40)) = a0; }
- (uint64_t)paddingLeft { return *(const uint64_t *)((const char *)self + 0x48); }
- (void)setPaddingLeft:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x48)) = a0; }
- (uint64_t)paddingRight { return *(const uint64_t *)((const char *)self + 0x50); }
- (void)setPaddingRight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x50)) = a0; }
- (uint32_t)dataLayout { return *(const uint32_t *)((const char *)self + 0x58); }
- (void)setDataLayout:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x58)) = a0; }
@end

@interface MPSNDArrayIm2colKernel : NSObject
@end
@implementation MPSNDArrayIm2colKernel
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayInitialization : NSObject
@end
@implementation MPSNDArrayInitialization
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)1; }
@end

@interface MPSNDArrayInitializationConstant : NSObject
@end
@implementation MPSNDArrayInitializationConstant
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)2; }
@end

@interface MPSNDArrayInitializationIdentity : NSObject
@end
@implementation MPSNDArrayInitializationIdentity
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)2; }
@end

@interface MPSNDArrayLUTDequantize : NSObject
@end
@implementation MPSNDArrayLUTDequantize
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayLUTGEMV : NSObject
@end
@implementation MPSNDArrayLUTGEMV
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayLUTQuantizationDescriptor : NSObject
@end
@implementation MPSNDArrayLUTQuantizationDescriptor
- (uint32_t)getNDArrayCount { return (uint32_t)1; }
- (uint64_t)vectorAxes { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface MPSNDArrayLinearAttention : NSObject
@end
@implementation MPSNDArrayLinearAttention
+ (uint32_t)supportsPrefixForDevice:(uint64_t)a0 { return (uint32_t)0; }
+ (uint32_t)supportsPostfixForDevice:(uint64_t)a0 { return (uint32_t)0; }
@end

@interface MPSNDArrayLocalConvolution : NSObject
@end
@implementation MPSNDArrayLocalConvolution
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
- (uint32_t)supportsGradientForSourceIndex:(uint64_t)a0 { return (uint32_t)1; }
@end

@interface MPSNDArrayLogSoftMax : NSObject
@end
@implementation MPSNDArrayLogSoftMax
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)3; }
@end

@interface MPSNDArrayLogSoftMaxGradient : NSObject
@end
@implementation MPSNDArrayLogSoftMaxGradient
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)3; }
@end

@interface MPSNDArrayMaterializeSparseTensor : NSObject
@end
@implementation MPSNDArrayMaterializeSparseTensor
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)3; }
+ (uint32_t)expectedVirtualSourceCount { return (uint32_t)2; }
@end

@interface MPSNDArrayMatrixMultiplication : NSObject
@end
@implementation MPSNDArrayMatrixMultiplication
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)3; }
+ (uint32_t)expectedVirtualSourceCount { return (uint32_t)2; }
@end

@interface MPSNDArrayMatrixMultiplicationGradient : NSObject
@end
@implementation MPSNDArrayMatrixMultiplicationGradient
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)3; }
- (uint32_t)maxSupportedDimensionsForSourceArrays:(uint64_t)a0 destinationArray:(uint64_t)a1 { return (uint32_t)4; }
+ (uint32_t)expectedVirtualSourceCount { return (uint32_t)3; }
@end

@interface MPSNDArrayMatrixMultiplicationSparse : NSObject
@end
@implementation MPSNDArrayMatrixMultiplicationSparse
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)3; }
+ (uint32_t)expectedVirtualSourceCount { return (uint32_t)2; }
@end

@interface MPSNDArrayMultiaryBase : NSObject
@end
@implementation MPSNDArrayMultiaryBase
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)2; }
- (uint32_t)usesVectorFunctionsOnOutput:(uint64_t)a0 { return (uint32_t)1; }
- (uint32_t)maxSupportedDimensionsForSourceArrays:(uint64_t)a0 destinationArray:(uint64_t)a1 { return (uint32_t)16; }
+ (uint32_t)expectedVirtualSourceCount { return (uint32_t)1; }
@end

@interface MPSNDArrayMultiaryKernel : NSObject
@end
@implementation MPSNDArrayMultiaryKernel
- (uint32_t)supportsGradientForSourceIndex:(uint64_t)a0 { return (uint32_t)0; }
+ (uint32_t)supportsSourceQuantizationWithDescriptor:(uint64_t)a0 atIndex:(uint64_t)a1 device:(uint64_t)a2 { return (uint32_t)1; }
+ (uint32_t)supportsDestinationQuantizationWithDescriptor:(uint64_t)a0 device:(uint64_t)a1 { return (uint32_t)1; }
@end

@interface MPSNDArrayMultiaryMultiDestinationBase : NSObject
@end
@implementation MPSNDArrayMultiaryMultiDestinationBase
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)2; }
@end

@interface MPSNDArrayNMS : NSObject
@end
@implementation MPSNDArrayNMS
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)3; }
@end

@interface MPSNDArrayNormFusionDescriptor : NSObject
@end
@implementation MPSNDArrayNormFusionDescriptor
- (uint32_t)normFusionType { return *(const uint32_t *)((const char *)self + 0xc); }
- (void)setNormFusionType:(uint32_t)a0 { *((uint32_t *)((char *)self + 0xc)) = a0; }
- (uint8_t)isLeftFused { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setIsLeftFused:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (uint8_t)hasScale { return *(const uint8_t *)((const char *)self + 0x9); }
- (void)setHasScale:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x9)) = a0; }
- (float)epsilon { return *(const float *)((const char *)self + 0x10); }
- (void)setEpsilon:(float)a0 { *((float *)((char *)self + 0x10)) = a0; }
@end

@interface MPSNDArrayOffsetIdentity : NSObject
@end
@implementation MPSNDArrayOffsetIdentity
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)8; }
@end

@interface MPSNDArrayPoolingKernel : NSObject
@end
@implementation MPSNDArrayPoolingKernel
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayPoolingMultiDestinationKernel : NSObject
@end
@implementation MPSNDArrayPoolingMultiDestinationKernel
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayQuantizationDescriptor : NSObject
@end
@implementation MPSNDArrayQuantizationDescriptor
- (void)setQuantizationDataType:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)getNDArrayCount { return (uint64_t)0; }
- (uint32_t)quantizationDataType { return *(const uint32_t *)((const char *)self + 0x8); }
- (uint64_t)quantizationScheme { return *(const uint64_t *)((const char *)self + 0x10); }
- (id)init { *(uint32_t *)((char *)self + 8) = 0x20000008U; *(uint64_t *)((char *)self + 0x10) = 1ULL; return self; }
@end

@interface MPSNDArrayQuantize : NSObject
@end
@implementation MPSNDArrayQuantize
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayQuantizedGatherMatrixMultiplication : NSObject
@end
@implementation MPSNDArrayQuantizedGatherMatrixMultiplication
+ (uint32_t)supportsPrefixForDevice:(uint64_t)a0 { return (uint32_t)0; }
+ (uint32_t)supportsPostfixForDevice:(uint64_t)a0 { return (uint32_t)1; }
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 destinationArrays:(uint64_t)a1 kernelDAGObject:(uint64_t)a2 { return (uint32_t)4; }
@end

@interface MPSNDArrayQuantizedScaledDotProductAttention : NSObject
@end
@implementation MPSNDArrayQuantizedScaledDotProductAttention
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayRandom : NSObject
@end
@implementation MPSNDArrayRandom
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayRandomState : NSObject
@end
@implementation MPSNDArrayRandomState
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)1; }
@end

@interface MPSNDArrayRandomStateDescriptor : NSObject
@end
@implementation MPSNDArrayRandomStateDescriptor
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
- (uint32_t)algorithm { return *(const uint32_t *)((const char *)self + 0x8); }
- (uint64_t)state { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface MPSNDArrayReductionGradient : NSObject
@end
@implementation MPSNDArrayReductionGradient
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayResample : NSObject
@end
@implementation MPSNDArrayResample
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayResampleGradient : NSObject
@end
@implementation MPSNDArrayResampleGradient
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayScaledDotProductAttention : NSObject
@end
@implementation MPSNDArrayScaledDotProductAttention
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayScan : NSObject
@end
@implementation MPSNDArrayScan
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayScanGradient : NSObject
@end
@implementation MPSNDArrayScanGradient
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayScatter : NSObject
@end
@implementation MPSNDArrayScatter
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)16; }
@end

@interface MPSNDArrayScatterGradient : NSObject
@end
@implementation MPSNDArrayScatterGradient
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)16; }
@end

@interface MPSNDArraySoftMax : NSObject
@end
@implementation MPSNDArraySoftMax
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)3; }
@end

@interface MPSNDArraySoftMaxGradient : NSObject
@end
@implementation MPSNDArraySoftMaxGradient
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)3; }
@end

@interface MPSNDArraySolverLU : NSObject
@end
@implementation MPSNDArraySolverLU
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)2; }
@end

@interface MPSNDArraySort : NSObject
@end
@implementation MPSNDArraySort
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayStencilKernel : NSObject
@end
@implementation MPSNDArrayStencilKernel
- (uint32_t)supportsGradientForSourceIndex:(uint64_t)a0 { return (uint32_t)0; }
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayStitchedReduction : NSObject
@end
@implementation MPSNDArrayStitchedReduction
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSNDArrayStitchedReductionDescriptor : NSObject
@end
@implementation MPSNDArrayStitchedReductionDescriptor
- (uint64_t)stateSize { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setStateSize:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)invariantValueFn { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setInvariantValueFn:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)mapFn { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setMapFn:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)reduceFn { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setReduceFn:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)writeFn { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setWriteFn:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint8_t)reductionIsFloatSum { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setReductionIsFloatSum:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
@end

@interface MPSNDArrayStridedSlice : NSObject
@end
@implementation MPSNDArrayStridedSlice
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)1; }
@end

@interface MPSNDArrayStridedSliceGradient : NSObject
@end
@implementation MPSNDArrayStridedSliceGradient
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)1; }
@end

@interface MPSNDArrayTileGradientKernel : NSObject
@end
@implementation MPSNDArrayTileGradientKernel
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)3; }
@end

@interface MPSNDArrayTileKernel : NSObject
@end
@implementation MPSNDArrayTileKernel
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)3; }
@end

@interface MPSNDArrayTopK : NSObject
@end
@implementation MPSNDArrayTopK
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)2; }
@end

@interface MPSNDArrayTopKGradient : NSObject
@end
@implementation MPSNDArrayTopKGradient
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)2; }
@end

@interface MPSNDArrayTopKMultiDestination : NSObject
@end
@implementation MPSNDArrayTopKMultiDestination
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)2; }
@end

@interface MPSNDArrayUnaryGradientKernel : NSObject
@end
@implementation MPSNDArrayUnaryGradientKernel
+ (uint32_t)expectedVirtualSourceCount { return (uint32_t)2; }
@end

@interface MPSNDArrayUnaryKernel : NSObject
@end
@implementation MPSNDArrayUnaryKernel
+ (uint32_t)expectedVirtualSourceCount { return (uint32_t)1; }
@end

@interface MPSNDArrayVectorLUTDequantize : NSObject
@end
@implementation MPSNDArrayVectorLUTDequantize
- (uint32_t)kernelDimensionalityForSourceArrays:(uint64_t)a0 { return (uint32_t)4; }
@end

@interface MPSPluginNDArrayConvolutionDescriptor : NSObject
@end
@implementation MPSPluginNDArrayConvolutionDescriptor
- (uint64_t)inputFeatureChannels { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)outputFeatureChannels { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)groups { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)channelMultiplier { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint64_t)subPixelScaleFactor { return *(const uint64_t *)((const char *)self + 0x30); }
- (uint32_t)dataFormat { return *(const uint32_t *)((const char *)self + 0x8); }
- (uint32_t)weightsFormat { return *(const uint32_t *)((const char *)self + 0xc); }
- (MTLSize3)kernelSizes { return *(const MTLSize3 *)((const char *)self + 0x38); }
- (MTLSize3)strides { return *(const MTLSize3 *)((const char *)self + 0x50); }
- (MTLSize3)dilationRates { return *(const MTLSize3 *)((const char *)self + 0x68); }
@end
