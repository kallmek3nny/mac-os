# ObjC ABI: /System/Library/Frameworks/MetalFX.framework/Versions/A/MetalFX

- image base: 0x7ffb0c197000
- rebase pointers: <sharedRegionStart base=0x7ff800000000>
- classes: 12 (undecodable class pointers: 0)
- methods: 424 (undecodable entries: 0)
- protocols: 6 (undecodable: 0)
- ivars: 209 (undecodable: 0)
- properties: 228
- categories: 1

## MFXSpatialScalingEffectDescriptor : MTLFXSpatialScalerDescriptor

- address: 0x7ffb437200e8  ro: 0x7ffb417173f0
- instance size: 72  ivar start: 72  flags: 0x80
  instance methods (2):
    - newScalingEffectWithDevice:  : @24@0:8@16  imp=0x7ffb0c1b59f0
    - newSpatialScalingEffectWithDevice:  : @24@0:8@16  imp=0x7ffb0c1b5a02

## MFXTemporalScalingEffectDescriptor : MTLFXTemporalScalerDescriptor

- address: 0x7ffb4371ff58  ro: 0x7ffb41715f90
- instance size: 104  ivar start: 104  flags: 0x80
  instance methods (1):
    - newTemporalScalingEffectWithDevice:  : @24@0:8@16  imp=0x7ffb0c1b0d77

## MTLFXSpatialScalerDescriptor : NSObject

- address: 0x7ffb43720020  ro: 0x7ffb417172d0
- instance size: 72  ivar start: 8  flags: 0x80
  ivar outputTextureFormat : Q @ 8 (size 8)
  ivar inputWidth : Q @ 16 (size 8)
  ivar inputHeight : Q @ 24 (size 8)
  ivar outputWidth : Q @ 32 (size 8)
  ivar outputHeight : Q @ 40 (size 8)
  ivar version : Q @ 48 (size 8)
  ivar colorProcessingMode : q @ 56 (size 8)
  ivar _colorTextureFormat : Q @ 64 (size 8)
  property version : TQ,Vversion
  property colorTextureFormat : TQ,N,V_colorTextureFormat
  property outputTextureFormat : TQ,N,VoutputTextureFormat
  property inputWidth : TQ,N,VinputWidth
  property inputHeight : TQ,N,VinputHeight
  property outputWidth : TQ,N,VoutputWidth
  property outputHeight : TQ,N,VoutputHeight
  property colorProcessingMode : Tq,N,VcolorProcessingMode
  instance methods (20):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ffb0c1b5006
    - version  : Q16@0:8  imp=0x7ffb0c1b5253
    - setVersion:  : v24@0:8Q16  imp=0x7ffb0c1b525d
    - setInputHeight:  : v24@0:8Q16  imp=0x7ffb0c1b5221
    - inputHeight  : Q16@0:8  imp=0x7ffb0c1b5217
    - inputWidth  : Q16@0:8  imp=0x7ffb0c1b5203
    - setInputWidth:  : v24@0:8Q16  imp=0x7ffb0c1b520d
    - setOutputWidth:  : v24@0:8Q16  imp=0x7ffb0c1b5235
    - outputHeight  : Q16@0:8  imp=0x7ffb0c1b523f
    - outputWidth  : Q16@0:8  imp=0x7ffb0c1b522b
    - setOutputHeight:  : v24@0:8Q16  imp=0x7ffb0c1b5249
    - colorProcessingMode  : q16@0:8  imp=0x7ffb0c1b5267
    - colorTextureFormat  : Q16@0:8  imp=0x7ffb0c1b527b
    - getInputTextureFormat  : Q16@0:8  imp=0x7ffb0c1b4fe2
    - newSpatialScalerWithDevice:  : @24@0:8@16  imp=0x7ffb0c1b5154
    - outputTextureFormat  : Q16@0:8  imp=0x7ffb0c1b51ef
    - setColorProcessingMode:  : v24@0:8q16  imp=0x7ffb0c1b5271
    - setColorTextureFormat:  : v24@0:8Q16  imp=0x7ffb0c1b5285
    - setInputTextureFormat:  : v24@0:8Q16  imp=0x7ffb0c1b4ff4
    - setOutputTextureFormat:  : v24@0:8Q16  imp=0x7ffb0c1b51f9
  class methods (4):
    - supportsDevice:  : c24@0:8@16  imp=0x7ffb0c1b51e4
    - colorTextureUsage  : Q16@0:8  imp=0x7ffb0c1b4fcc
    - inputTextureUsage  : Q16@0:8  imp=0x7ffb0c1b4fba
    - outputTextureUsage  : Q16@0:8  imp=0x7ffb0c1b4fd7

## MTLFXTemporalScalerDescriptor : NSObject

- address: 0x7ffb4371fe90  ro: 0x7ffb41715e70
- instance size: 104  ivar start: 8  flags: 0x80
  ivar inputContentPropertiesEnabled : c @ 8 (size 1)
  ivar reactiveMaskTextureEnabled : c @ 9 (size 1)
  ivar autoExposureEnabled : c @ 10 (size 1)
  ivar requiresSynchronousInitialization : c @ 11 (size 1)
  ivar inputContentMinScale : f @ 12 (size 4)
  ivar inputContentMaxScale : f @ 16 (size 4)
  ivar colorTextureFormat : Q @ 24 (size 8)
  ivar depthTextureFormat : Q @ 32 (size 8)
  ivar motionTextureFormat : Q @ 40 (size 8)
  ivar inputWidth : Q @ 48 (size 8)
  ivar inputHeight : Q @ 56 (size 8)
  ivar outputWidth : Q @ 64 (size 8)
  ivar outputHeight : Q @ 72 (size 8)
  ivar version : Q @ 80 (size 8)
  ivar reactiveMaskTextureFormat : Q @ 88 (size 8)
  ivar _outputTextureFormat : Q @ 96 (size 8)
  property version : TQ,Vversion
  property colorTextureFormat : TQ,N,VcolorTextureFormat
  property depthTextureFormat : TQ,N,VdepthTextureFormat
  property motionTextureFormat : TQ,N,VmotionTextureFormat
  property outputTextureFormat : TQ,N,V_outputTextureFormat
  property inputWidth : TQ,N,VinputWidth
  property inputHeight : TQ,N,VinputHeight
  property outputWidth : TQ,N,VoutputWidth
  property outputHeight : TQ,N,VoutputHeight
  property autoExposureEnabled : Tc,N,GisAutoExposureEnabled,VautoExposureEnabled
  property requiresSynchronousInitialization : Tc,N,VrequiresSynchronousInitialization
  property inputContentPropertiesEnabled : Tc,N,GisInputContentPropertiesEnabled,VinputContentPropertiesEnabled
  property inputContentMinScale : Tf,N,VinputContentMinScale
  property inputContentMaxScale : Tf,N,VinputContentMaxScale
  property reactiveMaskTextureEnabled : Tc,N,GisReactiveMaskTextureEnabled,VreactiveMaskTextureEnabled
  property reactiveMaskTextureFormat : TQ,N,VreactiveMaskTextureFormat
  instance methods (37):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ffb0c1afe46
    - version  : Q16@0:8  imp=0x7ffb0c1b0518
    - setVersion:  : v24@0:8Q16  imp=0x7ffb0c1b0522
    - setInputHeight:  : v24@0:8Q16  imp=0x7ffb0c1b04e6
    - inputHeight  : Q16@0:8  imp=0x7ffb0c1b04dc
    - inputWidth  : Q16@0:8  imp=0x7ffb0c1b04c8
    - setInputWidth:  : v24@0:8Q16  imp=0x7ffb0c1b04d2
    - setOutputWidth:  : v24@0:8Q16  imp=0x7ffb0c1b04fa
    - outputHeight  : Q16@0:8  imp=0x7ffb0c1b0504
    - outputWidth  : Q16@0:8  imp=0x7ffb0c1b04f0
    - setOutputHeight:  : v24@0:8Q16  imp=0x7ffb0c1b050e
    - isInputContentPropertiesEnabled  : c16@0:8  imp=0x7ffb0c1b052c
    - colorTextureFormat  : Q16@0:8  imp=0x7ffb0c1b048c
    - depthTextureFormat  : Q16@0:8  imp=0x7ffb0c1b04a0
    - enableInputContentProperties  : c16@0:8  imp=0x7ffb0c1b00af
    - inputContentMaxScale  : f16@0:8  imp=0x7ffb0c1b0555
    - inputContentMinScale  : f16@0:8  imp=0x7ffb0c1b053f
    - isAutoExposureEnabled  : c16@0:8  imp=0x7ffb0c1b0592
    - isReactiveMaskTextureEnabled  : c16@0:8  imp=0x7ffb0c1b056b
    - motionTextureFormat  : Q16@0:8  imp=0x7ffb0c1b04b4
    - newTemporalScalerWithDevice:  : @24@0:8@16  imp=0x7ffb0c1b01b3
    - newTemporalScalerWithHistoryTexture:  : @24@0:8@16  imp=0x7ffb0c1b00b9
    - outputTextureFormat  : Q16@0:8  imp=0x7ffb0c1b05b8
    - reactiveMaskTextureFormat  : Q16@0:8  imp=0x7ffb0c1b057e
    - requiresSynchronousInitialization  : c16@0:8  imp=0x7ffb0c1b05a5
    - setAutoExposureEnabled:  : v20@0:8c16  imp=0x7ffb0c1b059c
    - setColorTextureFormat:  : v24@0:8Q16  imp=0x7ffb0c1b0496
    - setDepthTextureFormat:  : v24@0:8Q16  imp=0x7ffb0c1b04aa
    - setEnableInputContentProperties:  : v20@0:8c16  imp=0x7ffb0c1b00a6
    - setInputContentMaxScale:  : v20@0:8f16  imp=0x7ffb0c1b0560
    - setInputContentMinScale:  : v20@0:8f16  imp=0x7ffb0c1b054a
    - setInputContentPropertiesEnabled:  : v20@0:8c16  imp=0x7ffb0c1b0536
    - setMotionTextureFormat:  : v24@0:8Q16  imp=0x7ffb0c1b04be
    - setOutputTextureFormat:  : v24@0:8Q16  imp=0x7ffb0c1b05c2
    - setReactiveMaskTextureEnabled:  : v20@0:8c16  imp=0x7ffb0c1b0575
    - setReactiveMaskTextureFormat:  : v24@0:8Q16  imp=0x7ffb0c1b0588
    - setRequiresSynchronousInitialization:  : v20@0:8c16  imp=0x7ffb0c1b05af
  class methods (3):
    - supportsDevice:  : c24@0:8@16  imp=0x7ffb0c1b040d
    - supportedInputContentMaxScaleForDevice:  : f24@0:8@16  imp=0x7ffb0c1b03df
    - supportedInputContentMinScaleForDevice:  : f24@0:8@16  imp=0x7ffb0c1b03d1

## Nothing : NSObject

- address: 0x7ffb4371fd78  ro: 0x7ffb41714048
- instance size: 8  ivar start: 8  flags: 0x80

## _MFXSpatialScalingEffectEFFECT_NAME_V1 : _MTLFXSpatialScaler

- address: 0x7ffb4371ffd0  ro: 0x7ffb41717098
- instance size: 272  ivar start: 32  flags: 0x184
  ivar _device : @"<MTLDeviceSPI>" @ 32 (size 8)
  ivar _inputTexture : @"<MTLTexture>" @ 40 (size 8)
  ivar _outputTexture : @"<MTLTexture>" @ 48 (size 8)
  ivar _debugTexture : @"<MTLTexture>" @ 56 (size 8)
  ivar _inputOutputNormalized : c @ 64 (size 1)
  ivar _inputLinear : c @ 65 (size 1)
  ivar _mfxNormPerceptPSO : @"<MTLRenderPipelineState>" @ 72 (size 8)
  ivar _mfxUpscalePSO : @"<MTLRenderPipelineState>" @ 80 (size 8)
  ivar _mfxSharpenPSO : @"<MTLRenderPipelineState>" @ 88 (size 8)
  ivar _mfxUpscaleKernel : @"<MTLComputePipelineState>" @ 96 (size 8)
  ivar _mfxSharpenKernel : @"<MTLComputePipelineState>" @ 104 (size 8)
  ivar _mfxPassDescriptor : @"MTLRenderPassDescriptor" @ 112 (size 8)
  ivar _mfxNormPerceptTex : @"<MTLTexture>" @ 120 (size 8)
  ivar _mfxUpscaledTex : @"<MTLTexture>" @ 128 (size 8)
  ivar _texDesc : @"MTLTextureDescriptor" @ 136 (size 8)
  ivar _inputFormat : Q @ 144 (size 8)
  ivar _outputFormat : Q @ 152 (size 8)
  ivar _inputSRGB : B @ 160 (size 1)
  ivar _outputSRGB : B @ 161 (size 1)
  ivar _use3DPipeline : B @ 162 (size 1)
  ivar _intermediatePixelFormat : Q @ 168 (size 8)
  ivar _colorProcessingMode : q @ 176 (size 8)
  ivar _inputContentWidth : Q @ 184 (size 8)
  ivar _inputContentHeight : Q @ 192 (size 8)
  ivar _colorTextureUsage : Q @ 200 (size 8)
  ivar _outputTextureUsage : Q @ 208 (size 8)
  ivar _fence : @"<MTLFence>" @ 216 (size 8)
  ivar _colorTextureFormat : Q @ 224 (size 8)
  ivar _outputTextureFormat : Q @ 232 (size 8)
  ivar _inputWidth : Q @ 240 (size 8)
  ivar _inputHeight : Q @ 248 (size 8)
  ivar _outputWidth : Q @ 256 (size 8)
  ivar _outputHeight : Q @ 264 (size 8)
  property debugTexture : T@"<MTLTexture>",&,N,V_debugTexture
  property colorTextureUsage : TQ,R,N,V_colorTextureUsage
  property outputTextureUsage : TQ,R,N,V_outputTextureUsage
  property inputContentWidth : TQ,N,V_inputContentWidth
  property inputContentHeight : TQ,N,V_inputContentHeight
  property colorTexture : T@"<MTLTexture>",&,N,V_inputTexture
  property outputTexture : T@"<MTLTexture>",&,N,V_outputTexture
  property colorTextureFormat : TQ,R,N,V_colorTextureFormat
  property outputTextureFormat : TQ,R,N,V_outputTextureFormat
  property inputWidth : TQ,R,N,V_inputWidth
  property inputHeight : TQ,R,N,V_inputHeight
  property outputWidth : TQ,R,N,V_outputWidth
  property outputHeight : TQ,R,N,V_outputHeight
  property colorProcessingMode : Tq,R,N,V_colorProcessingMode
  property fence : T@"<MTLFence>",&,N,V_fence
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (27):
    - .cxx_destruct  : v16@0:8  imp=0x7ffb0c1b4ebd
    - fence  : @16@0:8  imp=0x7ffb0c1b4e98
    - setFence:  : v24@0:8@16  imp=0x7ffb0c1b4ea9
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ffb0c1b2b3c
    - inputHeight  : Q16@0:8  imp=0x7ffb0c1b4dee
    - inputTexture  : @16@0:8  imp=0x7ffb0c1b2b18
    - inputWidth  : Q16@0:8  imp=0x7ffb0c1b4ddd
    - outputTexture  : @16@0:8  imp=0x7ffb0c1b4d71
    - setInputTexture:  : v24@0:8@16  imp=0x7ffb0c1b2b2a
    - setOutputTexture:  : v24@0:8@16  imp=0x7ffb0c1b4d82
    - outputHeight  : Q16@0:8  imp=0x7ffb0c1b4e10
    - outputWidth  : Q16@0:8  imp=0x7ffb0c1b4dff
    - colorTexture  : @16@0:8  imp=0x7ffb0c1b4d4c
    - colorProcessingMode  : q16@0:8  imp=0x7ffb0c1b4e21
    - colorTextureFormat  : Q16@0:8  imp=0x7ffb0c1b4dbb
    - colorTextureUsage  : Q16@0:8  imp=0x7ffb0c1b4e76
    - debugTexture  : @16@0:8  imp=0x7ffb0c1b4d96
    - encodeToCommandBuffer:  : v24@0:8@16  imp=0x7ffb0c1b3ea7
    - encodeToCommandQueue:  : v24@0:8@16  imp=0x7ffb0c1b3e34
    - inputContentHeight  : Q16@0:8  imp=0x7ffb0c1b4e54
    - inputContentWidth  : Q16@0:8  imp=0x7ffb0c1b4e32
    - outputTextureFormat  : Q16@0:8  imp=0x7ffb0c1b4dcc
    - outputTextureUsage  : Q16@0:8  imp=0x7ffb0c1b4e87
    - setColorTexture:  : v24@0:8@16  imp=0x7ffb0c1b4d5d
    - setDebugTexture:  : v24@0:8@16  imp=0x7ffb0c1b4da7
    - setInputContentHeight:  : v24@0:8Q16  imp=0x7ffb0c1b4e65
    - setInputContentWidth:  : v24@0:8Q16  imp=0x7ffb0c1b4e43

## _MFXTemporalScalingEffectDebug : _MTLFXTemporalScaler

- address: 0x7ffb4371ff80  ro: 0x7ffb417168a8
- instance size: 608  ivar start: 32  flags: 0x184
  ivar _jitterOffset :  @ 32 (size 8)
  ivar _motionVectorScale :  @ 40 (size 8)
  ivar _dilatedFlow : @"<MTLTexture>" @ 48 (size 8)
  ivar _history : [2@"<MTLTexture>"] @ 56 (size 16)
  ivar _dilateFlowPSO : @"<MTLComputePipelineState>" @ 72 (size 8)
  ivar _blendUnjitterCurrAndPrev : @"<MTLComputePipelineState>" @ 80 (size 8)
  ivar _unjitterCurrent : @"<MTLComputePipelineState>" @ 88 (size 8)
  ivar _copyHistoryToCurrent : @"<MTLComputePipelineState>" @ 96 (size 8)
  ivar _jitterViz : @"<MTLComputePipelineState>" @ 104 (size 8)
  ivar _currHistoryIdx : C @ 112 (size 1)
  ivar _mode : Q @ 120 (size 8)
  ivar _jitterVizEnabled : c @ 128 (size 1)
  ivar _jitterVizOffset :  @ 132 (size 4)
  ivar _reset : c @ 136 (size 1)
  ivar _reversedDepth : c @ 137 (size 1)
  ivar _inputContentMinScale : f @ 140 (size 4)
  ivar _inputContentMaxScale : f @ 144 (size 4)
  ivar _preExposure : f @ 148 (size 4)
  ivar _colorTextureUsage : Q @ 152 (size 8)
  ivar _depthTextureUsage : Q @ 160 (size 8)
  ivar _motionTextureUsage : Q @ 168 (size 8)
  ivar _reactiveTextureUsage : Q @ 176 (size 8)
  ivar _outputTextureUsage : Q @ 184 (size 8)
  ivar _inputContentWidth : Q @ 192 (size 8)
  ivar _inputContentHeight : Q @ 200 (size 8)
  ivar _colorTexture : @"<MTLTexture>" @ 208 (size 8)
  ivar _depthTexture : @"<MTLTexture>" @ 216 (size 8)
  ivar _motionTexture : @"<MTLTexture>" @ 224 (size 8)
  ivar _outputTexture : @"<MTLTexture>" @ 232 (size 8)
  ivar _colorTextureFormat : Q @ 240 (size 8)
  ivar _depthTextureFormat : Q @ 248 (size 8)
  ivar _motionTextureFormat : Q @ 256 (size 8)
  ivar _outputTextureFormat : Q @ 264 (size 8)
  ivar _inputWidth : Q @ 272 (size 8)
  ivar _inputHeight : Q @ 280 (size 8)
  ivar _outputWidth : Q @ 288 (size 8)
  ivar _outputHeight : Q @ 296 (size 8)
  ivar _fence : @"<MTLFence>" @ 304 (size 8)
  ivar _exposureTexture : @"<MTLTexture>" @ 312 (size 8)
  ivar _debugTexture : @"<MTLTexture>" @ 320 (size 8)
  ivar _reactiveMaskTexture : @"<MTLTexture>" @ 328 (size 8)
  ivar _previousJitterOffset : {CGPoint="x"d"y"d} @ 336 (size 16)
  ivar _currentWorldToViewMatrix : {?="columns"[4]} @ 352 (size 64)
  ivar _currentViewToClipMatrix : {?="columns"[4]} @ 416 (size 64)
  ivar _previousWorldToViewMatrix : {?="columns"[4]} @ 480 (size 64)
  ivar _previousViewToClipMatrix : {?="columns"[4]} @ 544 (size 64)
  property previousJitterOffset : T{CGPoint=dd},N,V_previousJitterOffset
  property currentWorldToViewMatrix : T{?=[4]},N,V_currentWorldToViewMatrix
  property currentViewToClipMatrix : T{?=[4]},N,V_currentViewToClipMatrix
  property previousWorldToViewMatrix : T{?=[4]},N,V_previousWorldToViewMatrix
  property previousViewToClipMatrix : T{?=[4]},N,V_previousViewToClipMatrix
  property debugTexture : T@"<MTLTexture>",&,N,V_debugTexture
  property executionMode : TQ,R,N
  property colorTextureUsage : TQ,R,N,V_colorTextureUsage
  property depthTextureUsage : TQ,R,N,V_depthTextureUsage
  property motionTextureUsage : TQ,R,N,V_motionTextureUsage
  property reactiveTextureUsage : TQ,R,N,V_reactiveTextureUsage
  property outputTextureUsage : TQ,R,N,V_outputTextureUsage
  property inputContentWidth : TQ,N,V_inputContentWidth
  property inputContentHeight : TQ,N,V_inputContentHeight
  property colorTexture : T@"<MTLTexture>",&,N,V_colorTexture
  property depthTexture : T@"<MTLTexture>",&,N,V_depthTexture
  property motionTexture : T@"<MTLTexture>",&,N,V_motionTexture
  property outputTexture : T@"<MTLTexture>",&,N,V_outputTexture
  property exposureTexture : T@"<MTLTexture>",&,N,V_exposureTexture
  property reactiveMaskTexture : T@"<MTLTexture>",&,N,V_reactiveMaskTexture
  property preExposure : Tf,N,V_preExposure
  property jitterOffsetX : Tf,N
  property jitterOffsetY : Tf,N
  property motionVectorScaleX : Tf,N
  property motionVectorScaleY : Tf,N
  property reset : Tc,N,V_reset
  property depthReversed : Tc,N,GisDepthReversed,V_reversedDepth
  property colorTextureFormat : TQ,R,N,V_colorTextureFormat
  property depthTextureFormat : TQ,R,N,V_depthTextureFormat
  property motionTextureFormat : TQ,R,N,V_motionTextureFormat
  property outputTextureFormat : TQ,R,N,V_outputTextureFormat
  property inputWidth : TQ,R,N,V_inputWidth
  property inputHeight : TQ,R,N,V_inputHeight
  property outputWidth : TQ,R,N,V_outputWidth
  property outputHeight : TQ,R,N,V_outputHeight
  property inputContentMinScale : Tf,R,N,V_inputContentMinScale
  property inputContentMaxScale : Tf,R,N,V_inputContentMaxScale
  property fence : T@"<MTLFence>",&,N,V_fence
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (69):
    - .cxx_destruct  : v16@0:8  imp=0x7ffb0c1b29ee
    - reset  : c16@0:8  imp=0x7ffb0c1b2690
    - setReset:  : v20@0:8c16  imp=0x7ffb0c1b26a1
    - fence  : @16@0:8  imp=0x7ffb0c1b277e
    - setFence:  : v24@0:8@16  imp=0x7ffb0c1b278f
    - inputHeight  : Q16@0:8  imp=0x7ffb0c1b2727
    - inputWidth  : Q16@0:8  imp=0x7ffb0c1b2716
    - outputTexture  : @16@0:8  imp=0x7ffb0c1b266b
    - setOutputTexture:  : v24@0:8@16  imp=0x7ffb0c1b267c
    - outputHeight  : Q16@0:8  imp=0x7ffb0c1b2749
    - outputWidth  : Q16@0:8  imp=0x7ffb0c1b2738
    - colorTexture  : @16@0:8  imp=0x7ffb0c1b25fc
    - exposureTexture  : @16@0:8  imp=0x7ffb0c1b27d3
    - isDepthReversed  : c16@0:8  imp=0x7ffb0c1b26b1
    - setPreExposure:  : v20@0:8f16  imp=0x7ffb0c1b280a
    - colorTextureFormat  : Q16@0:8  imp=0x7ffb0c1b26d2
    - colorTextureUsage  : Q16@0:8  imp=0x7ffb0c1b2563
    - currentViewToClipMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c1b287e
    - currentWorldToViewMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c1b281c
    - debugTexture  : @16@0:8  imp=0x7ffb0c1b29a4
    - depthTexture  : @16@0:8  imp=0x7ffb0c1b2621
    - depthTextureFormat  : Q16@0:8  imp=0x7ffb0c1b26e3
    - depthTextureUsage  : Q16@0:8  imp=0x7ffb0c1b2574
    - encodeToCommandBuffer:  : v24@0:8@16  imp=0x7ffb0c1b1621
    - encodeToCommandQueue:  : v24@0:8@16  imp=0x7ffb0c1b24f0
    - initWithDevice:descriptor:mode:enableJitterViz:  : @44@0:8@16@24Q32c40  imp=0x7ffb0c1b0d8a
    - inputContentHeight  : Q16@0:8  imp=0x7ffb0c1b25da
    - inputContentMaxScale  : f16@0:8  imp=0x7ffb0c1b276c
    - inputContentMinScale  : f16@0:8  imp=0x7ffb0c1b275a
    - inputContentWidth  : Q16@0:8  imp=0x7ffb0c1b25b8
    - jitterOffset  : {CGPoint=dd}16@0:8  imp=0x7ffb0c1b15d7
    - jitterOffsetX  : f16@0:8  imp=0x7ffb0c1b151a
    - jitterOffsetY  : f16@0:8  imp=0x7ffb0c1b153f
    - motionTexture  : @16@0:8  imp=0x7ffb0c1b2646
    - motionTextureFormat  : Q16@0:8  imp=0x7ffb0c1b26f4
    - motionTextureUsage  : Q16@0:8  imp=0x7ffb0c1b2585
    - motionVectorScale  : {CGPoint=dd}16@0:8  imp=0x7ffb0c1b1609
    - motionVectorScaleX  : f16@0:8  imp=0x7ffb0c1b1564
    - motionVectorScaleY  : f16@0:8  imp=0x7ffb0c1b1589
    - outputTextureFormat  : Q16@0:8  imp=0x7ffb0c1b2705
    - outputTextureUsage  : Q16@0:8  imp=0x7ffb0c1b25a7
    - preExposure  : f16@0:8  imp=0x7ffb0c1b27f8
    - previousJitterOffset  : {CGPoint=dd}16@0:8  imp=0x7ffb0c1b27a3
    - previousViewToClipMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c1b2942
    - previousWorldToViewMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c1b28e0
    - reactiveMaskTexture  : @16@0:8  imp=0x7ffb0c1b29c9
    - reactiveTextureUsage  : Q16@0:8  imp=0x7ffb0c1b2596
    - reversedDepth  : c16@0:8  imp=0x7ffb0c1b15ac
    - setColorTexture:  : v24@0:8@16  imp=0x7ffb0c1b260d
    - setCurrentViewToClipMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c1b28b0
    - setCurrentWorldToViewMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c1b284e
    - setDebugTexture:  : v24@0:8@16  imp=0x7ffb0c1b29b5
    - setDepthReversed:  : v20@0:8c16  imp=0x7ffb0c1b26c2
    - setDepthTexture:  : v24@0:8@16  imp=0x7ffb0c1b2632
    - setExposureTexture:  : v24@0:8@16  imp=0x7ffb0c1b27e4
    - setInputContentHeight:  : v24@0:8Q16  imp=0x7ffb0c1b25eb
    - setInputContentWidth:  : v24@0:8Q16  imp=0x7ffb0c1b25c9
    - setJitterOffset:  : v32@0:8{CGPoint=dd}16  imp=0x7ffb0c1b15bd
    - setJitterOffsetX:  : v20@0:8f16  imp=0x7ffb0c1b1508
    - setJitterOffsetY:  : v20@0:8f16  imp=0x7ffb0c1b152c
    - setMotionTexture:  : v24@0:8@16  imp=0x7ffb0c1b2657
    - setMotionVectorScale:  : v32@0:8{CGPoint=dd}16  imp=0x7ffb0c1b15ef
    - setMotionVectorScaleX:  : v20@0:8f16  imp=0x7ffb0c1b1552
    - setMotionVectorScaleY:  : v20@0:8f16  imp=0x7ffb0c1b1576
    - setPreviousJitterOffset:  : v32@0:8{CGPoint=dd}16  imp=0x7ffb0c1b27bb
    - setPreviousViewToClipMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c1b2974
    - setPreviousWorldToViewMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c1b2912
    - setReactiveMaskTexture:  : v24@0:8@16  imp=0x7ffb0c1b29da
    - setReversedDepth:  : v20@0:8c16  imp=0x7ffb0c1b159c

## _MFXTemporalScalingEffectNRS : _MTLFXTemporalScaler

- address: 0x7ffb4371fda0  ro: 0x7ffb41714e58
- instance size: 720  ivar start: 32  flags: 0x84
  ivar _jitterOffset :  @ 32 (size 8)
  ivar _motionVectorScale :  @ 40 (size 8)
  ivar _internal_is_history_invalid : @"<MTLBuffer>" @ 48 (size 8)
  ivar _internalExposure : {?="emaFactor"f"prevExposure"@"<MTLBuffer>""currExposure"@"<MTLBuffer>""lumaLogSums"@"<MTLBuffer>""lumaLogSumKernel"@"<MTLComputePipelineState>""lumaLogSumToExposureKernel"@"<MTLComputePipelineState>""exposureToBufferKernel"@"<MTLComputePipelineState>"} @ 56 (size 56)
  ivar _internalRenderResolution : {?="colorRangeReduced"@"<MTLTexture>""dilatedFlow"@"<MTLTexture>""pixelData"@"<MTLTexture>""variance0"@"<MTLTexture>""variance1"@"<MTLTexture>""variance2"@"<MTLTexture>""kernel"@"<MTLComputePipelineState>""tileKernel"@"<MTLRenderPipelineState>""kernelUsesImageblock"B} @ 112 (size 72)
  ivar _internalOutputResolution : {?="prevHistory0"@"<MTLTexture>""prevHistory1"@"<MTLTexture>""currHistory0"@"<MTLTexture>""currHistory1"@"<MTLTexture>""kernel"@"<MTLComputePipelineState>""tileKernel"@"<MTLRenderPipelineState>""kernelUsesImageblock"B"emulateSRGB"B} @ 184 (size 56)
  ivar _reset : c @ 240 (size 1)
  ivar _reversedDepth : c @ 241 (size 1)
  ivar _inputContentMinScale : f @ 244 (size 4)
  ivar _inputContentMaxScale : f @ 248 (size 4)
  ivar _preExposure : f @ 252 (size 4)
  ivar _colorTextureUsage : Q @ 256 (size 8)
  ivar _depthTextureUsage : Q @ 264 (size 8)
  ivar _motionTextureUsage : Q @ 272 (size 8)
  ivar _reactiveTextureUsage : Q @ 280 (size 8)
  ivar _outputTextureUsage : Q @ 288 (size 8)
  ivar _inputContentWidth : Q @ 296 (size 8)
  ivar _inputContentHeight : Q @ 304 (size 8)
  ivar _colorTexture : @"<MTLTexture>" @ 312 (size 8)
  ivar _depthTexture : @"<MTLTexture>" @ 320 (size 8)
  ivar _motionTexture : @"<MTLTexture>" @ 328 (size 8)
  ivar _outputTexture : @"<MTLTexture>" @ 336 (size 8)
  ivar _colorTextureFormat : Q @ 344 (size 8)
  ivar _depthTextureFormat : Q @ 352 (size 8)
  ivar _motionTextureFormat : Q @ 360 (size 8)
  ivar _outputTextureFormat : Q @ 368 (size 8)
  ivar _inputWidth : Q @ 376 (size 8)
  ivar _inputHeight : Q @ 384 (size 8)
  ivar _outputWidth : Q @ 392 (size 8)
  ivar _outputHeight : Q @ 400 (size 8)
  ivar _fence : @"<MTLFence>" @ 408 (size 8)
  ivar _exposureTexture : @"<MTLTexture>" @ 416 (size 8)
  ivar _debugTexture : @"<MTLTexture>" @ 424 (size 8)
  ivar _reactiveMaskTexture : @"<MTLTexture>" @ 432 (size 8)
  ivar _executionMode : Q @ 440 (size 8)
  ivar _previousJitterOffset : {CGPoint="x"d"y"d} @ 448 (size 16)
  ivar _currentWorldToViewMatrix : {?="columns"[4]} @ 464 (size 64)
  ivar _currentViewToClipMatrix : {?="columns"[4]} @ 528 (size 64)
  ivar _previousWorldToViewMatrix : {?="columns"[4]} @ 592 (size 64)
  ivar _previousViewToClipMatrix : {?="columns"[4]} @ 656 (size 64)
  property previousJitterOffset : T{CGPoint=dd},N,V_previousJitterOffset
  property currentWorldToViewMatrix : T{?=[4]},N,V_currentWorldToViewMatrix
  property currentViewToClipMatrix : T{?=[4]},N,V_currentViewToClipMatrix
  property previousWorldToViewMatrix : T{?=[4]},N,V_previousWorldToViewMatrix
  property previousViewToClipMatrix : T{?=[4]},N,V_previousViewToClipMatrix
  property debugTexture : T@"<MTLTexture>",&,N,V_debugTexture
  property executionMode : TQ,R,N,V_executionMode
  property colorTextureUsage : TQ,R,N,V_colorTextureUsage
  property depthTextureUsage : TQ,R,N,V_depthTextureUsage
  property motionTextureUsage : TQ,R,N,V_motionTextureUsage
  property reactiveTextureUsage : TQ,R,N,V_reactiveTextureUsage
  property outputTextureUsage : TQ,R,N,V_outputTextureUsage
  property inputContentWidth : TQ,N,V_inputContentWidth
  property inputContentHeight : TQ,N,V_inputContentHeight
  property colorTexture : T@"<MTLTexture>",&,N,V_colorTexture
  property depthTexture : T@"<MTLTexture>",&,N,V_depthTexture
  property motionTexture : T@"<MTLTexture>",&,N,V_motionTexture
  property outputTexture : T@"<MTLTexture>",&,N,V_outputTexture
  property exposureTexture : T@"<MTLTexture>",&,N,V_exposureTexture
  property reactiveMaskTexture : T@"<MTLTexture>",&,N,V_reactiveMaskTexture
  property preExposure : Tf,N,V_preExposure
  property jitterOffsetX : Tf,N
  property jitterOffsetY : Tf,N
  property motionVectorScaleX : Tf,N
  property motionVectorScaleY : Tf,N
  property reset : Tc,N,V_reset
  property depthReversed : Tc,N,GisDepthReversed,V_reversedDepth
  property colorTextureFormat : TQ,R,N,V_colorTextureFormat
  property depthTextureFormat : TQ,R,N,V_depthTextureFormat
  property motionTextureFormat : TQ,R,N,V_motionTextureFormat
  property outputTextureFormat : TQ,R,N,V_outputTextureFormat
  property inputWidth : TQ,R,N,V_inputWidth
  property inputHeight : TQ,R,N,V_inputHeight
  property outputWidth : TQ,R,N,V_outputWidth
  property outputHeight : TQ,R,N,V_outputHeight
  property inputContentMinScale : Tf,R,N,V_inputContentMinScale
  property inputContentMaxScale : Tf,R,N,V_inputContentMaxScale
  property fence : T@"<MTLFence>",&,N,V_fence
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (71):
    - .cxx_destruct  : v16@0:8  imp=0x7ffb0c19dd7f
    - .cxx_construct  : @16@0:8  imp=0x7ffb0c19dee9
    - reset  : c16@0:8  imp=0x7ffb0c19da10
    - setReset:  : v20@0:8c16  imp=0x7ffb0c19da21
    - fence  : @16@0:8  imp=0x7ffb0c19dafe
    - setFence:  : v24@0:8@16  imp=0x7ffb0c19db0f
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ffb0c199c16
    - inputHeight  : Q16@0:8  imp=0x7ffb0c19daa7
    - inputWidth  : Q16@0:8  imp=0x7ffb0c19da96
    - outputTexture  : @16@0:8  imp=0x7ffb0c19d9eb
    - setOutputTexture:  : v24@0:8@16  imp=0x7ffb0c19d9fc
    - outputHeight  : Q16@0:8  imp=0x7ffb0c19dac9
    - outputWidth  : Q16@0:8  imp=0x7ffb0c19dab8
    - colorTexture  : @16@0:8  imp=0x7ffb0c19d97c
    - executionMode  : Q16@0:8  imp=0x7ffb0c19dd6e
    - exposureTexture  : @16@0:8  imp=0x7ffb0c19db53
    - isDepthReversed  : c16@0:8  imp=0x7ffb0c19da31
    - setPreExposure:  : v20@0:8f16  imp=0x7ffb0c19db8a
    - colorTextureFormat  : Q16@0:8  imp=0x7ffb0c19da52
    - colorTextureUsage  : Q16@0:8  imp=0x7ffb0c19d8e3
    - currentViewToClipMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c19dbfe
    - currentWorldToViewMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c19db9c
    - debugTexture  : @16@0:8  imp=0x7ffb0c19dd24
    - depthTexture  : @16@0:8  imp=0x7ffb0c19d9a1
    - depthTextureFormat  : Q16@0:8  imp=0x7ffb0c19da63
    - depthTextureUsage  : Q16@0:8  imp=0x7ffb0c19d8f4
    - encodeToCommandBuffer:  : v24@0:8@16  imp=0x7ffb0c19b214
    - encodeToCommandQueue:  : v24@0:8@16  imp=0x7ffb0c19d870
    - inputContentHeight  : Q16@0:8  imp=0x7ffb0c19d95a
    - inputContentMaxScale  : f16@0:8  imp=0x7ffb0c19daec
    - inputContentMinScale  : f16@0:8  imp=0x7ffb0c19dada
    - inputContentWidth  : Q16@0:8  imp=0x7ffb0c19d938
    - jitterOffset  : {CGPoint=dd}16@0:8  imp=0x7ffb0c19b1ca
    - jitterOffsetX  : f16@0:8  imp=0x7ffb0c19b10d
    - jitterOffsetY  : f16@0:8  imp=0x7ffb0c19b132
    - motionTexture  : @16@0:8  imp=0x7ffb0c19d9c6
    - motionTextureFormat  : Q16@0:8  imp=0x7ffb0c19da74
    - motionTextureUsage  : Q16@0:8  imp=0x7ffb0c19d905
    - motionVectorScale  : {CGPoint=dd}16@0:8  imp=0x7ffb0c19b1fc
    - motionVectorScaleX  : f16@0:8  imp=0x7ffb0c19b157
    - motionVectorScaleY  : f16@0:8  imp=0x7ffb0c19b17c
    - outputTextureFormat  : Q16@0:8  imp=0x7ffb0c19da85
    - outputTextureUsage  : Q16@0:8  imp=0x7ffb0c19d927
    - preExposure  : f16@0:8  imp=0x7ffb0c19db78
    - previousJitterOffset  : {CGPoint=dd}16@0:8  imp=0x7ffb0c19db23
    - previousViewToClipMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c19dcc2
    - previousWorldToViewMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c19dc60
    - reactiveMaskTexture  : @16@0:8  imp=0x7ffb0c19dd49
    - reactiveTextureUsage  : Q16@0:8  imp=0x7ffb0c19d916
    - reversedDepth  : c16@0:8  imp=0x7ffb0c19b19f
    - setColorTexture:  : v24@0:8@16  imp=0x7ffb0c19d98d
    - setCurrentViewToClipMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c19dc30
    - setCurrentWorldToViewMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c19dbce
    - setDebugTexture:  : v24@0:8@16  imp=0x7ffb0c19dd35
    - setDepthReversed:  : v20@0:8c16  imp=0x7ffb0c19da42
    - setDepthTexture:  : v24@0:8@16  imp=0x7ffb0c19d9b2
    - setExposureTexture:  : v24@0:8@16  imp=0x7ffb0c19db64
    - setInputContentHeight:  : v24@0:8Q16  imp=0x7ffb0c19d96b
    - setInputContentWidth:  : v24@0:8Q16  imp=0x7ffb0c19d949
    - setJitterOffset:  : v32@0:8{CGPoint=dd}16  imp=0x7ffb0c19b1b0
    - setJitterOffsetX:  : v20@0:8f16  imp=0x7ffb0c19b0fb
    - setJitterOffsetY:  : v20@0:8f16  imp=0x7ffb0c19b11f
    - setMotionTexture:  : v24@0:8@16  imp=0x7ffb0c19d9d7
    - setMotionVectorScale:  : v32@0:8{CGPoint=dd}16  imp=0x7ffb0c19b1e2
    - setMotionVectorScaleX:  : v20@0:8f16  imp=0x7ffb0c19b145
    - setMotionVectorScaleY:  : v20@0:8f16  imp=0x7ffb0c19b169
    - setPreviousJitterOffset:  : v32@0:8{CGPoint=dd}16  imp=0x7ffb0c19db3b
    - setPreviousViewToClipMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c19dcf4
    - setPreviousWorldToViewMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c19dc92
    - setReactiveMaskTexture:  : v24@0:8@16  imp=0x7ffb0c19dd5a
    - setReversedDepth:  : v20@0:8c16  imp=0x7ffb0c19b18f

## _MFXTemporalScalingEffectV3 : _MTLFXTemporalScaler

- address: 0x7ffb4371fdf0  ro: 0x7ffb41715990
- instance size: 840  ivar start: 32  flags: 0x84
  ivar _device : @"<MTLDevice>" @ 32 (size 8)
  ivar _inputWidth : Q @ 40 (size 8)
  ivar _inputHeight : Q @ 48 (size 8)
  ivar _outputWidth : Q @ 56 (size 8)
  ivar _outputHeight : Q @ 64 (size 8)
  ivar _colorTextureFormat : Q @ 72 (size 8)
  ivar _depthTextureFormat : Q @ 80 (size 8)
  ivar _motionTextureFormat : Q @ 88 (size 8)
  ivar _reactiveMaskTextureFormat : Q @ 96 (size 8)
  ivar _preExposure : f @ 104 (size 4)
  ivar _jitterOffset :  @ 112 (size 8)
  ivar _motionVectorScale :  @ 120 (size 8)
  ivar _previousJitterOffset : {CGPoint="x"d"y"d} @ 128 (size 16)
  ivar _reset : c @ 144 (size 1)
  ivar _reversedDepth : c @ 145 (size 1)
  ivar _autoExposureEnabled : c @ 146 (size 1)
  ivar _useANE : c @ 147 (size 1)
  ivar _midBicubicWarp : c @ 148 (size 1)
  ivar _reactiveMaskEnabled : c @ 149 (size 1)
  ivar _enableLateLatch : c @ 150 (size 1)
  ivar _prewarmComplete : c @ 151 (size 1)
  ivar _colorTexture : @"<MTLTexture>" @ 152 (size 8)
  ivar _depthTexture : @"<MTLTexture>" @ 160 (size 8)
  ivar _motionTexture : @"<MTLTexture>" @ 168 (size 8)
  ivar _reactiveTexture : @"<MTLTexture>" @ 176 (size 8)
  ivar _outputTexture : @"<MTLTexture>" @ 184 (size 8)
  ivar _exposureTexture : @"<MTLTexture>" @ 192 (size 8)
  ivar _history : @"<MTLTexture>" @ 200 (size 8)
  ivar _prevReactiveTexture : @"<MTLTexture>" @ 208 (size 8)
  ivar _net_wrapper : {MPSGraphMPSGraphExecutableWrapper="_graph"@"MPSGraph""_graphExecutableANE"@"MPSGraphExecutable""_graphExecutableGPU"@"MPSGraphExecutable""_input_Tensor"@"MPSGraphTensor""_output_Tensor"@"MPSGraphTensor""desc"{BRNetDescriptor="version"i"image_width"I"image_height"I"input_width"I"input_height"I"input_channels"I"input_unshuffle_ratio"I"unshuffle_width"I"unshuffle_height"I"unshuffle_channels"I"output_shuffle_ratio"I"output_width"I"output_height"I"output_channels"I"up_channels"I"layers_channels"[4I]}"_prewarm_group"@"NSObject<OS_dispatch_group>""_prewarmComplete"B} @ 216 (size 136)
  ivar _filter : ^{BRNet_v3_Filter=iiiiiiiiiiiiiSSBBBBBBi@@@[2@][2@]C@@@@@@[2@][2@][2@]@@[2@][2@]@@@@@@@@@@@@@@@@@@@@@@@} @ 352 (size 8)
  ivar _input_TensorData : @"MPSGraphTensorData" @ 360 (size 8)
  ivar _output_TensorData : @"MPSGraphTensorData" @ 368 (size 8)
  ivar _commandQueue : @"<MTLCommandQueue>" @ 376 (size 8)
  ivar _inputEvent : @"<MTLEvent>" @ 384 (size 8)
  ivar _outputEvent : @"<MTLEvent>" @ 392 (size 8)
  ivar _midProcessingStartEvent : @"<MTLEvent>" @ 400 (size 8)
  ivar _midProcessingDoneEvent : @"<MTLEvent>" @ 408 (size 8)
  ivar _framePowerOnSharedEvent : @"<MTLSharedEvent>" @ 416 (size 8)
  ivar _frameSharedEvent : @"<MTLSharedEvent>" @ 424 (size 8)
  ivar _inputEventValue : Q @ 432 (size 8)
  ivar _outputEventValue : Q @ 440 (size 8)
  ivar _asyncQueue : @"NSObject<OS_dispatch_queue>" @ 448 (size 8)
  ivar _currentWorldToViewMatrix : {?="columns"[4]} @ 464 (size 64)
  ivar _currentViewToClipMatrix : {?="columns"[4]} @ 528 (size 64)
  ivar _previousWorldToViewMatrix : {?="columns"[4]} @ 592 (size 64)
  ivar _previousViewToClipMatrix : {?="columns"[4]} @ 656 (size 64)
  ivar _inputContentWidth : Q @ 720 (size 8)
  ivar _inputContentHeight : Q @ 728 (size 8)
  ivar _inputContentMinScale : f @ 736 (size 4)
  ivar _inputContentMaxScale : f @ 740 (size 4)
  ivar _colorTextureUsage : Q @ 744 (size 8)
  ivar _depthTextureUsage : Q @ 752 (size 8)
  ivar _motionTextureUsage : Q @ 760 (size 8)
  ivar _reactiveTextureUsage : Q @ 768 (size 8)
  ivar _outputTextureUsage : Q @ 776 (size 8)
  ivar _fence : @"<MTLFence>" @ 784 (size 8)
  ivar _hudProperties : @"_CADeveloperHUDProperties" @ 792 (size 8)
  ivar _timingRecord : ^{CHistoryRecord=fIIff[120f]ff} @ 800 (size 8)
  ivar frameIndex : I @ 808 (size 4)
  ivar _outputTextureFormat : Q @ 816 (size 8)
  ivar _debugTexture : @"<MTLTexture>" @ 824 (size 8)
  ivar _reactiveMaskTexture : @"<MTLTexture>" @ 832 (size 8)
  property previousJitterOffset : T{CGPoint=dd},N,V_previousJitterOffset
  property currentWorldToViewMatrix : T{?=[4]},N,V_currentWorldToViewMatrix
  property currentViewToClipMatrix : T{?=[4]},N,V_currentViewToClipMatrix
  property previousWorldToViewMatrix : T{?=[4]},N,V_previousWorldToViewMatrix
  property previousViewToClipMatrix : T{?=[4]},N,V_previousViewToClipMatrix
  property debugTexture : T@"<MTLTexture>",&,N,V_debugTexture
  property executionMode : TQ,R,N
  property colorTextureUsage : TQ,R,N,V_colorTextureUsage
  property depthTextureUsage : TQ,R,N,V_depthTextureUsage
  property motionTextureUsage : TQ,R,N,V_motionTextureUsage
  property reactiveTextureUsage : TQ,R,N,V_reactiveTextureUsage
  property outputTextureUsage : TQ,R,N,V_outputTextureUsage
  property inputContentWidth : TQ,N,V_inputContentWidth
  property inputContentHeight : TQ,N,V_inputContentHeight
  property colorTexture : T@"<MTLTexture>",&,N,V_colorTexture
  property depthTexture : T@"<MTLTexture>",&,N,V_depthTexture
  property motionTexture : T@"<MTLTexture>",&,N,V_motionTexture
  property outputTexture : T@"<MTLTexture>",&,N,V_outputTexture
  property exposureTexture : T@"<MTLTexture>",&,N,V_exposureTexture
  property reactiveMaskTexture : T@"<MTLTexture>",&,N,V_reactiveMaskTexture
  property preExposure : Tf,N,V_preExposure
  property jitterOffsetX : Tf,N
  property jitterOffsetY : Tf,N
  property motionVectorScaleX : Tf,N
  property motionVectorScaleY : Tf,N
  property reset : Tc,N,V_reset
  property depthReversed : Tc,N,GisDepthReversed,V_reversedDepth
  property colorTextureFormat : TQ,R,N,V_colorTextureFormat
  property depthTextureFormat : TQ,R,N,V_depthTextureFormat
  property motionTextureFormat : TQ,R,N,V_motionTextureFormat
  property outputTextureFormat : TQ,R,N,V_outputTextureFormat
  property inputWidth : TQ,R,N,V_inputWidth
  property inputHeight : TQ,R,N,V_inputHeight
  property outputWidth : TQ,R,N,V_outputWidth
  property outputHeight : TQ,R,N,V_outputHeight
  property inputContentMinScale : Tf,R,N,V_inputContentMinScale
  property inputContentMaxScale : Tf,R,N,V_inputContentMaxScale
  property fence : T@"<MTLFence>",&,N,V_fence
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (72):
    - dealloc  : v16@0:8  imp=0x7ffb0c1ad725
    - .cxx_destruct  : v16@0:8  imp=0x7ffb0c1af573
    - .cxx_construct  : @16@0:8  imp=0x7ffb0c1af718
    - reset  : c16@0:8  imp=0x7ffb0c1af1e8
    - setReset:  : v20@0:8c16  imp=0x7ffb0c1af1f9
    - fence  : @16@0:8  imp=0x7ffb0c1af54e
    - setFence:  : v24@0:8@16  imp=0x7ffb0c1af55f
    - inputHeight  : Q16@0:8  imp=0x7ffb0c1af0f9
    - inputWidth  : Q16@0:8  imp=0x7ffb0c1af0e8
    - outputTexture  : @16@0:8  imp=0x7ffb0c1af299
    - setOutputTexture:  : v24@0:8@16  imp=0x7ffb0c1af2aa
    - outputHeight  : Q16@0:8  imp=0x7ffb0c1af11b
    - outputWidth  : Q16@0:8  imp=0x7ffb0c1af10a
    - colorTexture  : @16@0:8  imp=0x7ffb0c1af22a
    - executionMode  : Q16@0:8  imp=0x7ffb0c1abaae
    - exposureTexture  : @16@0:8  imp=0x7ffb0c1af2e3
    - isDepthReversed  : c16@0:8  imp=0x7ffb0c1af209
    - setPreExposure:  : v20@0:8f16  imp=0x7ffb0c1af1a6
    - colorTextureFormat  : Q16@0:8  imp=0x7ffb0c1af12c
    - colorTextureUsage  : Q16@0:8  imp=0x7ffb0c1af4f9
    - currentViewToClipMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c1af38f
    - currentWorldToViewMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c1af32d
    - debugTexture  : @16@0:8  imp=0x7ffb0c1af2be
    - depthTexture  : @16@0:8  imp=0x7ffb0c1af24f
    - depthTextureFormat  : Q16@0:8  imp=0x7ffb0c1af13d
    - depthTextureUsage  : Q16@0:8  imp=0x7ffb0c1af50a
    - encodeToCommandBuffer:  : v24@0:8@16  imp=0x7ffb0c1ad803
    - encodeToCommandQueue:  : v24@0:8@16  imp=0x7ffb0c1ad790
    - initWithDevice:descriptor:history:  : @40@0:8@16@24@32  imp=0x7ffb0c1abc17
    - inputContentHeight  : Q16@0:8  imp=0x7ffb0c1af4d7
    - inputContentMaxScale  : f16@0:8  imp=0x7ffb0c1af182
    - inputContentMinScale  : f16@0:8  imp=0x7ffb0c1af170
    - inputContentWidth  : Q16@0:8  imp=0x7ffb0c1af4b5
    - jitterOffset  : {CGPoint=dd}16@0:8  imp=0x7ffb0c1abbaa
    - jitterOffsetX  : f16@0:8  imp=0x7ffb0c1abaed
    - jitterOffsetY  : f16@0:8  imp=0x7ffb0c1abb12
    - motionTexture  : @16@0:8  imp=0x7ffb0c1af274
    - motionTextureFormat  : Q16@0:8  imp=0x7ffb0c1af14e
    - motionTextureUsage  : Q16@0:8  imp=0x7ffb0c1af51b
    - motionVectorScale  : {CGPoint=dd}16@0:8  imp=0x7ffb0c1abbdc
    - motionVectorScaleX  : f16@0:8  imp=0x7ffb0c1abb37
    - motionVectorScaleY  : f16@0:8  imp=0x7ffb0c1abb5c
    - outputTextureFormat  : Q16@0:8  imp=0x7ffb0c1af15f
    - outputTextureUsage  : Q16@0:8  imp=0x7ffb0c1af53d
    - preExposure  : f16@0:8  imp=0x7ffb0c1af194
    - previousJitterOffset  : {CGPoint=dd}16@0:8  imp=0x7ffb0c1af1b8
    - previousViewToClipMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c1af453
    - previousWorldToViewMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c1af3f1
    - reactiveMaskTexture  : @16@0:8  imp=0x7ffb0c1af308
    - reactiveTextureUsage  : Q16@0:8  imp=0x7ffb0c1af52c
    - reversedDepth  : c16@0:8  imp=0x7ffb0c1abb7f
    - setColorTexture:  : v24@0:8@16  imp=0x7ffb0c1af23b
    - setCurrentViewToClipMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c1af3c1
    - setCurrentWorldToViewMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c1af35f
    - setDebugTexture:  : v24@0:8@16  imp=0x7ffb0c1af2cf
    - setDepthReversed:  : v20@0:8c16  imp=0x7ffb0c1af21a
    - setDepthTexture:  : v24@0:8@16  imp=0x7ffb0c1af260
    - setExposureTexture:  : v24@0:8@16  imp=0x7ffb0c1af2f4
    - setInputContentHeight:  : v24@0:8Q16  imp=0x7ffb0c1af4e8
    - setInputContentWidth:  : v24@0:8Q16  imp=0x7ffb0c1af4c6
    - setJitterOffset:  : v32@0:8{CGPoint=dd}16  imp=0x7ffb0c1abb90
    - setJitterOffsetX:  : v20@0:8f16  imp=0x7ffb0c1abadb
    - setJitterOffsetY:  : v20@0:8f16  imp=0x7ffb0c1abaff
    - setMotionTexture:  : v24@0:8@16  imp=0x7ffb0c1af285
    - setMotionVectorScale:  : v32@0:8{CGPoint=dd}16  imp=0x7ffb0c1abbc2
    - setMotionVectorScaleX:  : v20@0:8f16  imp=0x7ffb0c1abb25
    - setMotionVectorScaleY:  : v20@0:8f16  imp=0x7ffb0c1abb49
    - setPreviousJitterOffset:  : v32@0:8{CGPoint=dd}16  imp=0x7ffb0c1af1d0
    - setPreviousViewToClipMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c1af485
    - setPreviousWorldToViewMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c1af423
    - setReactiveMaskTexture:  : v24@0:8@16  imp=0x7ffb0c1af319
    - setReversedDepth:  : v20@0:8c16  imp=0x7ffb0c1abb6f

## _MTLFXEffect : NSObject

- address: 0x7ffb4371fe40  ro: 0x7ffb41715ab0
- instance size: 32  ivar start: 8  flags: 0x184
  ivar _tracingDelegate : @"<MTLFXEffectTracingDelegate>" @ 8 (size 8)
  ivar _effectID : Q @ 16 (size 8)
  ivar _encodeID : Q @ 24 (size 8)
  property tracingDelegate : T@"<MTLFXEffectTracingDelegate>",W,V_tracingDelegate
  property effectID : TQ,R,V_effectID
  instance methods (9):
    - init  : @16@0:8  imp=0x7ffb0c1afc39
    - .cxx_destruct  : v16@0:8  imp=0x7ffb0c1afe38
    - effectID  : Q16@0:8  imp=0x7ffb0c1afe07
    - tracingDelegate  : @16@0:8  imp=0x7ffb0c1afe11
    - _beginEncode  : v16@0:8  imp=0x7ffb0c1afc7d
    - _didCreateBlitCommandEncoder:forEncode:  : v32@0:8@16Q24  imp=0x7ffb0c1afd07
    - _didCreateComputeCommandEncoder:forEncode:  : v32@0:8@16Q24  imp=0x7ffb0c1afd87
    - _didCreateRenderCommandEncoder:forEncode:  : v32@0:8@16Q24  imp=0x7ffb0c1afc87
    - setTracingDelegate:  : v24@0:8@16  imp=0x7ffb0c1afe27

## _MTLFXSpatialScaler : _MTLFXEffect

- address: 0x7ffb43720098  ro: 0x7ffb41717360
- instance size: 32  ivar start: 32  flags: 0x80
  instance methods (1):
    - _emitTelemetry:forDevice:  : v32@0:8@16@24  imp=0x7ffb0c1b528f

## _MTLFXTemporalScaler : _MTLFXEffect

- address: 0x7ffb4371ff08  ro: 0x7ffb41715f00
- instance size: 32  ivar start: 32  flags: 0x80
  instance methods (1):
    - _emitTelemetry:forDevice:  : v32@0:8@16@24  imp=0x7ffb0c1b05cc

# Protocols

## MTLFXSpatialScaler
  required_instance (20):
      - fence  : @16@0:8  imp=0x7ffb0c1b9670
      - setFence:  : v24@0:8@16  imp=0x7ffb0c1b967c
      - inputHeight  : Q16@0:8  imp=0x7ffb0c1b9688
      - inputWidth  : Q16@0:8  imp=0x7ffb0c1b9694
      - outputTexture  : @16@0:8  imp=0x7ffb0c1b96a0
      - setOutputTexture:  : v24@0:8@16  imp=0x7ffb0c1b96ac
      - outputHeight  : Q16@0:8  imp=0x7ffb0c1b96b8
      - outputWidth  : Q16@0:8  imp=0x7ffb0c1b96c4
      - colorTexture  : @16@0:8  imp=0x7ffb0c1b96d0
      - colorProcessingMode  : q16@0:8  imp=0x7ffb0c1b96dc
      - colorTextureFormat  : Q16@0:8  imp=0x7ffb0c1b96e8
      - colorTextureUsage  : Q16@0:8  imp=0x7ffb0c1b96f4
      - encodeToCommandBuffer:  : v24@0:8@16  imp=0x7ffb0c1b9700
      - inputContentHeight  : Q16@0:8  imp=0x7ffb0c1b970c
      - inputContentWidth  : Q16@0:8  imp=0x7ffb0c1b9718
      - outputTextureFormat  : Q16@0:8  imp=0x7ffb0c1b9724
      - outputTextureUsage  : Q16@0:8  imp=0x7ffb0c1b9730
      - setColorTexture:  : v24@0:8@16  imp=0x7ffb0c1b973c
      - setInputContentHeight:  : v24@0:8Q16  imp=0x7ffb0c1b9748
      - setInputContentWidth:  : v24@0:8Q16  imp=0x7ffb0c1b9754
  property colorTextureUsage : TQ,R,N
  property outputTextureUsage : TQ,R,N
  property inputContentWidth : TQ,N
  property inputContentHeight : TQ,N
  property colorTexture : T@"<MTLTexture>",&,N
  property outputTexture : T@"<MTLTexture>",&,N
  property colorTextureFormat : TQ,R,N
  property outputTextureFormat : TQ,R,N
  property inputWidth : TQ,R,N
  property inputHeight : TQ,R,N
  property outputWidth : TQ,R,N
  property outputHeight : TQ,R,N
  property colorProcessingMode : Tq,R,N
  property fence : T@"<MTLFence>",&,N

## MTLFXSpatialScalerSPI
  required_instance (3):
      - debugTexture  : @16@0:8  imp=0x7ffb0c1b9768
      - encodeToCommandQueue:  : v24@0:8@16  imp=0x7ffb0c1b9774
      - setDebugTexture:  : v24@0:8@16  imp=0x7ffb0c1b9780
  property debugTexture : T@"<MTLTexture>",&,N

## MTLFXTemporalScaler
  required_instance (48):
      - reset  : c16@0:8  imp=0x7ffb0c1b9798
      - setReset:  : v20@0:8c16  imp=0x7ffb0c1b97a4
      - fence  : @16@0:8  imp=0x7ffb0c1b97b0
      - setFence:  : v24@0:8@16  imp=0x7ffb0c1b97bc
      - inputHeight  : Q16@0:8  imp=0x7ffb0c1b97c8
      - inputWidth  : Q16@0:8  imp=0x7ffb0c1b97d4
      - outputTexture  : @16@0:8  imp=0x7ffb0c1b97e0
      - setOutputTexture:  : v24@0:8@16  imp=0x7ffb0c1b97ec
      - outputHeight  : Q16@0:8  imp=0x7ffb0c1b97f8
      - outputWidth  : Q16@0:8  imp=0x7ffb0c1b9804
      - colorTexture  : @16@0:8  imp=0x7ffb0c1b9810
      - exposureTexture  : @16@0:8  imp=0x7ffb0c1b981c
      - isDepthReversed  : c16@0:8  imp=0x7ffb0c1b9828
      - setPreExposure:  : v20@0:8f16  imp=0x7ffb0c1b9834
      - colorTextureFormat  : Q16@0:8  imp=0x7ffb0c1b9840
      - colorTextureUsage  : Q16@0:8  imp=0x7ffb0c1b984c
      - depthTexture  : @16@0:8  imp=0x7ffb0c1b9858
      - depthTextureFormat  : Q16@0:8  imp=0x7ffb0c1b9864
      - depthTextureUsage  : Q16@0:8  imp=0x7ffb0c1b9870
      - encodeToCommandBuffer:  : v24@0:8@16  imp=0x7ffb0c1b987c
      - inputContentHeight  : Q16@0:8  imp=0x7ffb0c1b9888
      - inputContentMaxScale  : f16@0:8  imp=0x7ffb0c1b9894
      - inputContentMinScale  : f16@0:8  imp=0x7ffb0c1b98a0
      - inputContentWidth  : Q16@0:8  imp=0x7ffb0c1b98ac
      - jitterOffsetX  : f16@0:8  imp=0x7ffb0c1b98b8
      - jitterOffsetY  : f16@0:8  imp=0x7ffb0c1b98c4
      - motionTexture  : @16@0:8  imp=0x7ffb0c1b98d0
      - motionTextureFormat  : Q16@0:8  imp=0x7ffb0c1b98dc
      - motionTextureUsage  : Q16@0:8  imp=0x7ffb0c1b98e8
      - motionVectorScaleX  : f16@0:8  imp=0x7ffb0c1b98f4
      - motionVectorScaleY  : f16@0:8  imp=0x7ffb0c1b9900
      - outputTextureFormat  : Q16@0:8  imp=0x7ffb0c1b990c
      - outputTextureUsage  : Q16@0:8  imp=0x7ffb0c1b9918
      - preExposure  : f16@0:8  imp=0x7ffb0c1b9924
      - reactiveMaskTexture  : @16@0:8  imp=0x7ffb0c1b9930
      - reactiveTextureUsage  : Q16@0:8  imp=0x7ffb0c1b993c
      - setColorTexture:  : v24@0:8@16  imp=0x7ffb0c1b9948
      - setDepthReversed:  : v20@0:8c16  imp=0x7ffb0c1b9954
      - setDepthTexture:  : v24@0:8@16  imp=0x7ffb0c1b9960
      - setExposureTexture:  : v24@0:8@16  imp=0x7ffb0c1b996c
      - setInputContentHeight:  : v24@0:8Q16  imp=0x7ffb0c1b9978
      - setInputContentWidth:  : v24@0:8Q16  imp=0x7ffb0c1b9984
      - setJitterOffsetX:  : v20@0:8f16  imp=0x7ffb0c1b9990
      - setJitterOffsetY:  : v20@0:8f16  imp=0x7ffb0c1b999c
      - setMotionTexture:  : v24@0:8@16  imp=0x7ffb0c1b99a8
      - setMotionVectorScaleX:  : v20@0:8f16  imp=0x7ffb0c1b99b4
      - setMotionVectorScaleY:  : v20@0:8f16  imp=0x7ffb0c1b99c0
      - setReactiveMaskTexture:  : v24@0:8@16  imp=0x7ffb0c1b99cc
  property colorTextureUsage : TQ,R,N
  property depthTextureUsage : TQ,R,N
  property motionTextureUsage : TQ,R,N
  property reactiveTextureUsage : TQ,R,N
  property outputTextureUsage : TQ,R,N
  property inputContentWidth : TQ,N
  property inputContentHeight : TQ,N
  property colorTexture : T@"<MTLTexture>",&,N
  property depthTexture : T@"<MTLTexture>",&,N
  property motionTexture : T@"<MTLTexture>",&,N
  property outputTexture : T@"<MTLTexture>",&,N
  property exposureTexture : T@"<MTLTexture>",&,N
  property reactiveMaskTexture : T@"<MTLTexture>",&,N
  property preExposure : Tf,N
  property jitterOffsetX : Tf,N
  property jitterOffsetY : Tf,N
  property motionVectorScaleX : Tf,N
  property motionVectorScaleY : Tf,N
  property reset : Tc,N
  property depthReversed : Tc,N,GisDepthReversed
  property colorTextureFormat : TQ,R,N
  property depthTextureFormat : TQ,R,N
  property motionTextureFormat : TQ,R,N
  property outputTextureFormat : TQ,R,N
  property inputWidth : TQ,R,N
  property inputHeight : TQ,R,N
  property outputWidth : TQ,R,N
  property outputHeight : TQ,R,N
  property inputContentMinScale : Tf,R,N
  property inputContentMaxScale : Tf,R,N
  property fence : T@"<MTLFence>",&,N

## MTLFXTemporalScalerSPI
  required_instance (14):
      - executionMode  : Q16@0:8  imp=0x7ffb0c1b99e0
      - currentViewToClipMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c1b99ec
      - currentWorldToViewMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c1b99f8
      - debugTexture  : @16@0:8  imp=0x7ffb0c1b9a04
      - encodeToCommandQueue:  : v24@0:8@16  imp=0x7ffb0c1b9a10
      - previousJitterOffset  : {CGPoint=dd}16@0:8  imp=0x7ffb0c1b9a1c
      - previousViewToClipMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c1b9a28
      - previousWorldToViewMatrix  : {?=[4]}16@0:8  imp=0x7ffb0c1b9a34
      - setCurrentViewToClipMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c1b9a40
      - setCurrentWorldToViewMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c1b9a4c
      - setDebugTexture:  : v24@0:8@16  imp=0x7ffb0c1b9a58
      - setPreviousJitterOffset:  : v32@0:8{CGPoint=dd}16  imp=0x7ffb0c1b9a64
      - setPreviousViewToClipMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c1b9a70
      - setPreviousWorldToViewMatrix:  : v80@0:8{?=[4]}16  imp=0x7ffb0c1b9a7c
  property previousJitterOffset : T{CGPoint=dd},N
  property currentWorldToViewMatrix : T{?=[4]},N
  property currentViewToClipMatrix : T{?=[4]},N
  property previousWorldToViewMatrix : T{?=[4]},N
  property previousViewToClipMatrix : T{?=[4]},N
  property debugTexture : T@"<MTLTexture>",&,N
  property executionMode : TQ,R,N

## NSCopying
  required_instance (1):
      - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ffb0c1b9a90

## NSObject
  required_instance (19):
      - release  : Vv16@0:8  imp=0x7ffb0c1b9aa8
      - isProxy  : c16@0:8  imp=0x7ffb0c1b9ab4
      - autorelease  : @16@0:8  imp=0x7ffb0c1b9ac0
      - class  : #16@0:8  imp=0x7ffb0c1b9acc
      - conformsToProtocol:  : c24@0:8@16  imp=0x7ffb0c1b9ad8
      - description  : @16@0:8  imp=0x7ffb0c1b9ae4
      - hash  : Q16@0:8  imp=0x7ffb0c1b9af0
      - isEqual:  : c24@0:8@16  imp=0x7ffb0c1b9afc
      - isKindOfClass:  : c24@0:8#16  imp=0x7ffb0c1b9b08
      - isMemberOfClass:  : c24@0:8#16  imp=0x7ffb0c1b9b14
      - performSelector:  : @24@0:8:16  imp=0x7ffb0c1b9b20
      - performSelector:withObject:  : @32@0:8:16@24  imp=0x7ffb0c1b9b2c
      - performSelector:withObject:withObject:  : @40@0:8:16@24@32  imp=0x7ffb0c1b9b38
      - respondsToSelector:  : c24@0:8:16  imp=0x7ffb0c1b9b44
      - retain  : @16@0:8  imp=0x7ffb0c1b9b50
      - retainCount  : Q16@0:8  imp=0x7ffb0c1b9b5c
      - self  : @16@0:8  imp=0x7ffb0c1b9b68
      - superclass  : #16@0:8  imp=0x7ffb0c1b9b74
      - zone  : ^{_NSZone=}16@0:8  imp=0x7ffb0c1b9b80
  optional_instance (1):
      - debugDescription  : @16@0:8  imp=0x7ffb0c1b9b98
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C

# Categories

## NSString (CKAdditions)
    - compareToVersion:  : q24@0:8@16  imp=0x7ffb0c198f5f
