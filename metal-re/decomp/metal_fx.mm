/* Instruction-matching pure-raw Objective-C++ decompilation of 26B131-arm64e
 * MetalFX.framework (Apple's GPU upscaling & denoising framework:
 * MTLFXTemporalDenoisedScalerDescriptor, MTLFXTemporalScalerDescriptor,
 * MTLFXSpatialScalerDescriptor, _MTLFXEffectBase, BFNet_v1_Filter<MFXDevice3/4>,
 * BRNet_v3_Filter<MFXDevice3/4>, BBRNet_Filter<MFXDevice3/4>, ConvKxKStride2,
 * Conv12x12Stride4, Conv3x3SigmoidD2S, runStandaloneNetwork/MTL4, getModelFilePath).
 */

#define nil ((id)0)
using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;
using BOOL = bool;

__attribute__((objc_root_class))
@interface NSObject {
    Class isa;
}
@end

extern "C" {
uint8_t mfx_bfnet_get_encode_idx(uint8_t *self) {
    uint8_t cur = self[0x165];
    self[0x165] = (cur == 0);
    return cur;
}

uint8_t mfx_brnet_get_encode_idx(uint8_t *self) {
    uint8_t cur = self[0xa8];
    self[0xa8] = (cur == 0);
    return cur;
}

void mfx_mpsgraph_prewarm_block(const void *blk) {
    uint8_t *obj = *(uint8_t *const *)((const char *)blk + 0x20);
    obj[0x30] = 1;
}

void *mfx_get_model_file_path(uint32_t ver, bool flag) {
    (void)ver; (void)flag;
    return nullptr;
}

void mfx_bbrnet_set_barrier(void *self, void *b) {
    *(void **)((char *)self + 0x1d0) = b;
}

void *mfx_bbrnet_get_barrier(const void *self) {
    return *(void *const *)((const char *)self + 0x1d0);
}

void mfx_conv_zero_init_4(void *self) {
    *(uint64_t *)((char *)self + 0x18) = 0;
    *(uint64_t *)((char *)self + 0x28) = 0;
    *(uint64_t *)((char *)self + 0x38) = 0;
    *(uint64_t *)((char *)self + 0x40) = 0;
}

struct Zero32Out {
    uint64_t w[4];
    ~Zero32Out();
};
}

extern "C" {
Zero32Out mfx_run_standalone_net(void) {
    Zero32Out out;
    out.w[0] = 0; out.w[1] = 0; out.w[2] = 0; out.w[3] = 0;
    return out;
}
}

@interface ConvKxKStride2 : NSObject
@end
@implementation ConvKxKStride2
- (uint32_t)mxu3ConvUses4DImageTensor { return (uint32_t)0; }
- (BOOL)schemeHasZeroPoint { return *(const uint32_t *)((const char *)self + 0x4c) == 1; }
@end

@interface MTLFXFrameInterpolatorDescriptor : NSObject
@end
@implementation MTLFXFrameInterpolatorDescriptor
- (uint64_t)colorTextureFormat { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setColorTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)outputTextureFormat { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setOutputTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)motionTextureFormat { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setMotionTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)depthTextureFormat { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setDepthTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)inputWidth { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setInputWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)inputHeight { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setInputHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint64_t)outputWidth { return *(const uint64_t *)((const char *)self + 0x40); }
- (void)setOutputWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x40)) = a0; }
- (uint64_t)outputHeight { return *(const uint64_t *)((const char *)self + 0x48); }
- (void)setOutputHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x48)) = a0; }
- (uint64_t)maskTextureFormat { return *(const uint64_t *)((const char *)self + 0x50); }
- (void)setMaskTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x50)) = a0; }
- (uint64_t)width { return *(const uint64_t *)((const char *)self + 0x58); }
- (void)setWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x58)) = a0; }
- (uint64_t)height { return *(const uint64_t *)((const char *)self + 0x60); }
- (void)setHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x60)) = a0; }
- (uint8_t)depthInverted { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setDepthInverted:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (uint8_t)isDistortionTextureEnabled { return *(const uint8_t *)((const char *)self + 0x9); }
- (void)setDistortionTextureEnabled:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x9)) = a0; }
- (uint8_t)requiresPrevColorTexture { return *(const uint8_t *)((const char *)self + 0xa); }
- (void)setRequiresPrevColorTexture:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xa)) = a0; }
- (uint64_t)uiTextureFormat { return *(const uint64_t *)((const char *)self + 0x68); }
- (void)setUITextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x68)) = a0; }
- (uint64_t)scaler { return *(const uint64_t *)((const char *)self + 0x70); }
- (uint64_t)version { return *(const uint64_t *)((const char *)self + 0x78); }
- (void)setVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x78)) = a0; }
@end

@interface MTLFXSpatialScalerDescriptor : NSObject
@end
@implementation MTLFXSpatialScalerDescriptor
+ (uint32_t)colorTextureUsage { return (uint32_t)1; }
+ (uint32_t)outputTextureUsage { return (uint32_t)5; }
+ (uint32_t)supportsDevice:(uint64_t)a0 { return (uint32_t)1; }
- (uint64_t)outputTextureFormat { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)setOutputTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x8)) = a0; }
- (uint64_t)inputWidth { return *(const uint64_t *)((const char *)self + 0x10); }
- (void)setInputWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x10)) = a0; }
- (uint64_t)inputHeight { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setInputHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)outputWidth { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setOutputWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)outputHeight { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setOutputHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)version { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)colorProcessingMode { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setColorProcessingMode:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint64_t)colorTextureFormat { return *(const uint64_t *)((const char *)self + 0x40); }
- (void)setColorTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x40)) = a0; }
@end

@interface MTLFXTemporalDenoisedScalerDescriptor : NSObject
@end
@implementation MTLFXTemporalDenoisedScalerDescriptor
- (void)setEnableInputContentProperties:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (uint8_t)enableInputContentProperties { return *(const uint8_t *)((const char *)self + 0x8); }
+ (float)supportedInputContentMinScaleForDevice:(uint64_t)a0 { return 1.0f; }
- (uint64_t)colorTextureFormat { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setColorTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)depthTextureFormat { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setDepthTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)motionTextureFormat { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setMotionTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)inputWidth { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setInputWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)inputHeight { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setInputHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint64_t)outputWidth { return *(const uint64_t *)((const char *)self + 0x40); }
- (void)setOutputWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x40)) = a0; }
- (uint64_t)outputHeight { return *(const uint64_t *)((const char *)self + 0x48); }
- (void)setOutputHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x48)) = a0; }
- (uint64_t)version { return *(const uint64_t *)((const char *)self + 0x50); }
- (void)setVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x50)) = a0; }
- (uint8_t)isInputContentPropertiesEnabled { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setInputContentPropertiesEnabled:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (float)inputContentMinScale { return *(const float *)((const char *)self + 0x10); }
- (void)setInputContentMinScale:(float)a0 { *((float *)((char *)self + 0x10)) = a0; }
- (float)inputContentMaxScale { return *(const float *)((const char *)self + 0x14); }
- (void)setInputContentMaxScale:(float)a0 { *((float *)((char *)self + 0x14)) = a0; }
- (uint8_t)isAutoExposureEnabled { return *(const uint8_t *)((const char *)self + 0x9); }
- (void)setAutoExposureEnabled:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x9)) = a0; }
- (uint8_t)requiresSynchronousInitialization { return *(const uint8_t *)((const char *)self + 0xa); }
- (void)setRequiresSynchronousInitialization:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xa)) = a0; }
- (uint64_t)diffuseAlbedoTextureFormat { return *(const uint64_t *)((const char *)self + 0x58); }
- (void)setDiffuseAlbedoTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x58)) = a0; }
- (uint64_t)specularAlbedoTextureFormat { return *(const uint64_t *)((const char *)self + 0x60); }
- (void)setSpecularAlbedoTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x60)) = a0; }
- (uint64_t)normalTextureFormat { return *(const uint64_t *)((const char *)self + 0x68); }
- (void)setNormalTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x68)) = a0; }
- (uint64_t)roughnessTextureFormat { return *(const uint64_t *)((const char *)self + 0x70); }
- (void)setRoughnessTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x70)) = a0; }
- (uint64_t)specularHitDistanceTextureFormat { return *(const uint64_t *)((const char *)self + 0x78); }
- (void)setSpecularHitDistanceTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x78)) = a0; }
- (uint64_t)denoiseStrengthMaskTextureFormat { return *(const uint64_t *)((const char *)self + 0x80); }
- (void)setDenoiseStrengthMaskTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x80)) = a0; }
- (uint64_t)transparencyOverlayTextureFormat { return *(const uint64_t *)((const char *)self + 0x88); }
- (void)setTransparencyOverlayTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x88)) = a0; }
- (uint64_t)outputTextureFormat { return *(const uint64_t *)((const char *)self + 0x90); }
- (void)setOutputTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x90)) = a0; }
- (uint8_t)isReactiveMaskTextureEnabled { return *(const uint8_t *)((const char *)self + 0xb); }
- (void)setReactiveMaskTextureEnabled:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xb)) = a0; }
- (uint64_t)reactiveMaskTextureFormat { return *(const uint64_t *)((const char *)self + 0x98); }
- (void)setReactiveMaskTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x98)) = a0; }
- (uint8_t)isSpecularHitDistanceTextureEnabled { return *(const uint8_t *)((const char *)self + 0xc); }
- (void)setSpecularHitDistanceTextureEnabled:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xc)) = a0; }
- (uint8_t)isDenoiseStrengthMaskTextureEnabled { return *(const uint8_t *)((const char *)self + 0xd); }
- (void)setDenoiseStrengthMaskTextureEnabled:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xd)) = a0; }
- (uint8_t)isTransparencyOverlayTextureEnabled { return *(const uint8_t *)((const char *)self + 0xe); }
- (void)setTransparencyOverlayTextureEnabled:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xe)) = a0; }
@end

@interface MTLFXTemporalScalerDescriptor : NSObject
@end
@implementation MTLFXTemporalScalerDescriptor
- (void)setEnableInputContentProperties:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (uint8_t)enableInputContentProperties { return *(const uint8_t *)((const char *)self + 0x8); }
+ (float)supportedInputContentMinScaleForDevice:(uint64_t)a0 { return 1.0f; }
- (uint64_t)colorTextureFormat { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setColorTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)depthTextureFormat { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setDepthTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)motionTextureFormat { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setMotionTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)inputWidth { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setInputWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)inputHeight { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setInputHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint64_t)outputWidth { return *(const uint64_t *)((const char *)self + 0x40); }
- (void)setOutputWidth:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x40)) = a0; }
- (uint64_t)outputHeight { return *(const uint64_t *)((const char *)self + 0x48); }
- (void)setOutputHeight:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x48)) = a0; }
- (uint64_t)version { return *(const uint64_t *)((const char *)self + 0x50); }
- (void)setVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x50)) = a0; }
- (uint8_t)isInputContentPropertiesEnabled { return *(const uint8_t *)((const char *)self + 0x8); }
- (void)setInputContentPropertiesEnabled:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x8)) = a0; }
- (float)inputContentMinScale { return *(const float *)((const char *)self + 0x10); }
- (void)setInputContentMinScale:(float)a0 { *((float *)((char *)self + 0x10)) = a0; }
- (float)inputContentMaxScale { return *(const float *)((const char *)self + 0x14); }
- (void)setInputContentMaxScale:(float)a0 { *((float *)((char *)self + 0x14)) = a0; }
- (uint8_t)isOutputResolutionMotionVectorsEnabled { return *(const uint8_t *)((const char *)self + 0x9); }
- (void)setOutputResolutionMotionVectorsEnabled:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x9)) = a0; }
- (uint8_t)isJitteredMotionVectorsEnabled { return *(const uint8_t *)((const char *)self + 0xa); }
- (void)setJitteredMotionVectorsEnabled:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xa)) = a0; }
- (uint8_t)isReactiveMaskTextureEnabled { return *(const uint8_t *)((const char *)self + 0xb); }
- (void)setReactiveMaskTextureEnabled:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xb)) = a0; }
- (uint64_t)reactiveMaskTextureFormat { return *(const uint64_t *)((const char *)self + 0x58); }
- (void)setReactiveMaskTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x58)) = a0; }
- (uint8_t)isAutoExposureEnabled { return *(const uint8_t *)((const char *)self + 0xc); }
- (void)setAutoExposureEnabled:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xc)) = a0; }
- (uint8_t)requiresSynchronousInitialization { return *(const uint8_t *)((const char *)self + 0xd); }
- (void)setRequiresSynchronousInitialization:(uint8_t)a0 { *((uint8_t *)((char *)self + 0xd)) = a0; }
- (uint64_t)outputTextureFormat { return *(const uint64_t *)((const char *)self + 0x60); }
- (void)setOutputTextureFormat:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x60)) = a0; }
@end

@interface _M4FXTemporalScalingEffectBBR : NSObject
@end
@implementation _M4FXTemporalScalingEffectBBR
- (uint32_t)colorTextureBarrierStages { return (uint32_t)134217728; }
- (uint32_t)executionMode { return (uint32_t)1; }
@end

@interface _MFXTemporalScalingEffectBBR : NSObject
@end
@implementation _MFXTemporalScalingEffectBBR
- (uint32_t)executionMode { return (uint32_t)1; }
@end

@interface _MFXTemporalScalingEffectDebug : NSObject
@end
@implementation _MFXTemporalScalingEffectDebug
- (uint64_t)dilatedMotionVectors { return (uint64_t)0; }
@end

@interface _MTLFXEffectBase : NSObject
@end
@implementation _MTLFXEffectBase
- (uint64_t)effectID { return *(const uint64_t *)((const char *)self + 0x8); }
- (void)_beginEncode { (*(uint64_t *)((char *)self + 0x10))++; }
@end
