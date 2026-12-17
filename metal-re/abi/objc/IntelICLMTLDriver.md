# ObjC ABI: /System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/MacOS/AppleIntelICLGraphicsMTLDriver

- image base: 0x7ffb04497000
- rebase pointers: <sharedRegionStart base=0x7ff800000000>
- classes: 36 (undecodable class pointers: 0)
- methods: 2322 (undecodable entries: 0)
- protocols: 58 (undecodable: 0)
- ivars: 355 (undecodable: 0)
- properties: 1305
- categories: 0

## IGGPURawCounterSource : _GPURawCounterSource

- address: 0x7ffb43406850  ro: 0x7ffb40f7bdf0
- instance size: 152  ivar start: 40  flags: 0x204
  ivar _sourceGroupIGAccel : @"IGGPURawCounterSourceGroup" @ 40 (size 8)
  ivar _metricSetName : @"NSString" @ 48 (size 8)
  ivar _metricCount : I @ 56 (size 4)
  ivar _availableMetrics : @"NSArray" @ 64 (size 8)
  ivar pMTLIGInterfaceMDAPI : ^{IGMDAPIMetal=^^?I{MDAPIGfxCapsRec=IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII}^{IGTelemetryGPU}^{_WA_TABLE}^{MDAPIConfigRegs}^{MDAPIConfigRegs}^v[64*][64*]^{IGTelemetryMetal}} @ 72 (size 8)
  ivar _ioBufferSize : I @ 80 (size 4)
  ivar _pOABufferCpuAddress_source : * @ 88 (size 8)
  ivar _requestedCounters : {vector<_MetricInfo, std::allocator<_MetricInfo>>="__begin_"^{_MetricInfo}"__end_"^{_MetricInfo}"__end_cap_"{__compressed_pair<_MetricInfo *, std::allocator<_MetricInfo>>="__value_"^{_MetricInfo}}} @ 96 (size 24)
  ivar _pPollBuffer : ^Q @ 120 (size 8)
  ivar _pollBufferSize : I @ 128 (size 4)
  ivar _pollBufferWriteIndex : I @ 132 (size 4)
  ivar _availableTriggers : @"NSArray" @ 136 (size 8)
  ivar _requestedTriggers : @"NSMutableArray" @ 144 (size 8)
  instance methods (22):
    - dealloc  : v16@0:8  imp=0x7ffb0453d5d2
    - .cxx_destruct  : v16@0:8  imp=0x7ffb0453d655
    - setEnabled:  : c20@0:8c16  imp=0x7ffb0453c7e0
    - .cxx_construct  : @16@0:8  imp=0x7ffb0453d68d
    - isEnabled  : c16@0:8  imp=0x7ffb0453c2ef
    - availableCounters  : @16@0:8  imp=0x7ffb0453c6b6
    - availableTriggers  : @16@0:8  imp=0x7ffb0453c328
    - drainRingBufferAtIndex:dataSize:  : I24@0:8I16I20  imp=0x7ffb0453cffa
    - initWithSourceGroup:name:  : @32@0:8@16@24  imp=0x7ffb0453be32
    - pollCountersAtBufferIndex:withBlock:  : c28@0:8I16@?20  imp=0x7ffb0453d462
    - postProcessRawDataWithRingBufferSource:sourceSize:sourceRead:sourceWrite:output:outputSize:outputRead:outputWrite:isLast:  : c84@0:8*16Q24^Q32Q40*48Q56Q64^Q72c80  imp=0x7ffb0453d30b
    - postProcessRawDataWithSource:sourceSize:sourceRead:output:outputSize:outputWritten:isLast:  : c68@0:8*16Q24^Q32*40Q48^Q56c64  imp=0x7ffb0453d276
    - requestCounters:firstErrorIndex:  : c32@0:8@16^Q24  imp=0x7ffb0453c986
    - requestTriggers:firstErrorIndex:  : c32@0:8@16^Q24  imp=0x7ffb0453c372
    - resetRawDataPostProcessor  : v16@0:8  imp=0x7ffb0453d054
    - ringBufferInfoAtIndex:base:size:dataOffset:dataSize:  : c52@0:8I16^*20^I28^I36^I44  imp=0x7ffb0453cf4f
    - ringBufferNum  : I16@0:8  imp=0x7ffb0453cefb
    - selectedCounters  : @16@0:8  imp=0x7ffb0453c6db
    - selectedTriggers  : @16@0:8  imp=0x7ffb0453c34d
    - processRawData:output:count:  : v40@0:8*16*24Q32  imp=0x7ffb0453d05a
    - processRawVolatileData:output:count:  : v40@0:8*16*24Q32  imp=0x7ffb0453d168
    - setMetricsInfo:metricNames:mdapi:  : v40@0:8@16@24^{IGMDAPIMetal=^^?I{MDAPIGfxCapsRec=IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII}^{IGTelemetryGPU}^{_WA_TABLE}^{MDAPIConfigRegs}^{MDAPIConfigRegs}^v[64*][64*]^{IGTelemetryMetal}}32  imp=0x7ffb0453bfe2

## IGGPURawCounterSourceGroup : _GPURawCounterSourceGroup

- address: 0x7ffb434068a0  ro: 0x7ffb40f7c048
- instance size: 152  ivar start: 48  flags: 0x0
  ivar _sampleMarker : Q @ 48 (size 8)
  ivar pMTLAccelDevice : @"MTLIGAccelDevice" @ 56 (size 8)
  ivar pMTLIGInterfaceMDAPI : ^{IGMDAPIMetal=^^?I{MDAPIGfxCapsRec=IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII}^{IGTelemetryGPU}^{_WA_TABLE}^{MDAPIConfigRegs}^{MDAPIConfigRegs}^v[64*][64*]^{IGTelemetryMetal}} @ 64 (size 8)
  ivar pMTLDeviceName : * @ 72 (size 8)
  ivar pMTLCommandQueue : @"<MTLCommandQueue>" @ 80 (size 8)
  ivar _oaEnabled : c @ 88 (size 1)
  ivar _ringBufferCount : I @ 92 (size 4)
  ivar _pOABufferCpuAddress_sourceGroup : * @ 96 (size 8)
  ivar _ioBufferSize : I @ 104 (size 4)
  ivar enabledCounterSource : @"IGGPURawCounterSource" @ 112 (size 8)
  ivar _pPollBufferProcessedResults : ^Q @ 120 (size 8)
  ivar _pollBufferSize : I @ 128 (size 4)
  ivar _euCoreCount : Q @ 136 (size 8)
  ivar _samplingPeriodInMicroseconds : Q @ 144 (size 8)
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ffb0453f278
    - init  : @16@0:8  imp=0x7ffb0453f256
    - options  : @16@0:8  imp=0x7ffb0453d6af
    - initWithAcceleratorPort:  : @20@0:8I16  imp=0x7ffb0453daf1
    - sampleMarker  : Q16@0:8  imp=0x7ffb0453d6c3
    - startSampling  : c16@0:8  imp=0x7ffb0453da70
    - stopSampling  : c16@0:8  imp=0x7ffb0453daa1
    - getEnabledCounterSource  : @16@0:8  imp=0x7ffb0453dacf
    - getOaBufferCount  : I16@0:8  imp=0x7ffb0453da60
    - initOa:oaBufferAddress:  : c32@0:8^I16^*24  imp=0x7ffb0453d736
    - oaEnabled  : c16@0:8  imp=0x7ffb0453da4f
    - pollBuffer:  : ^Q24@0:8^I16  imp=0x7ffb0453d862
    - setEnabledCounterSource:  : v24@0:8@16  imp=0x7ffb0453dae0
    - setOaTimerState:  : i20@0:8c16  imp=0x7ffb0453d6d4

## MPSIGCNNConvolution : MPSExternalCNNUnary

- address: 0x7ffb434065d0  ro: 0x7ffb40f77df0
- instance size: 528  ivar start: 24  flags: 0x0
  ivar igDevice : @"<MTLDevice>" @ 24 (size 8)
  ivar kernelInfo : {convKernelInfo="reorderCmdQueue"@"<MTLCommandQueue>""reorderCmdBuf"@"<MTLCommandBuffer>""conv_naive"@"<MTLComputePipelineState>""conv_accumulator"@"<MTLComputePipelineState>""conv_fp16_opt"@"<MTLComputePipelineState>""conv_fp32_opt"@"<MTLComputePipelineState>""conv_fp32_b2_opt"@"<MTLComputePipelineState>""optimized"@"<MTLComputePipelineState>""fullyConnected"@"<MTLComputePipelineState>""optimizedReducedPrecision"@"<MTLComputePipelineState>""weights"@"<MTLBuffer>""weightsTex"@"<MTLTexture>""biases"@"<MTLBuffer>""A"@"<MTLBuffer>""optimizedParams"{optimizedConvKernelParams="outBlockWidth"I"outBlockHeight"I"prefetch"I"input_block_array_size"I"input_block_width"I"useOptimizedKernel"B"outBatchBlockWidth"I"outBatchBlockHeight"I"useAccBatchKernel"B}"fusedWinoParams"{fusedWinogradParams="IDEPTH"I"ODEPTH"I"OWIDTH"I"inputOffsetX"i"inputOffsetY"i"inputFeatureSliceOffset"I"outputOffsetX"i"outputOffsetY"i"outputFeatureSliceOffset"I"activationFunctionType"i"activationParameterA"f"activationParameterB"f}"sepWinoParams"{sepWinogradParams="M"I"K"I"N"I"IDEPTH"I"ODEPTH"I"TROWS"I"KROWSW"I"OCOLS"I"NR_TILES_X"I"inputOffsetX"I"inputOffsetY"I"inputFeatureSliceOffset"I"activationFunctionType"i"activationParameterA"f"activationParameterB"f"clipRectW"I"clipRectH"I"outputOffsetX"I"outputOffsetY"I"outputFeatureSliceOffset"I}"gemmInfo"^{cnnGEMMKernelInfo}"sepWinogradInfo"^{cnnSepWinogradKernelInfo}"fusedWinogradInfo"^{cnnFusedWinogradKernelInfo}"bfloatInfo"^{cnnBfloatKernelInfo}"MBR1x1Info"^{cnnMBR1x1KernelInfo}"gpuInitWeights"c"conv_grad_naive"@"<MTLComputePipelineState>""conv_grad_opt"@"<MTLComputePipelineState>""conv_grad_opt_spatial"@"<MTLComputePipelineState>""conv_grad_opt_spatial_clamp_to_zero"@"<MTLComputePipelineState>""conv_grad_weights_naive"@"<MTLComputePipelineState>""conv_grad_weights_opt"@"<MTLComputePipelineState>"} @ 32 (size 376)
  ivar winogradFuncType : i @ 408 (size 4)
  ivar cp : {ConvParams="kernelWidth"I"kernelHeight"I"inputFeatureChannels"I"outputFeatureChannels"I"groups"I"strideX"I"strideY"I"dilationRateX"I"dilationRateY"I"inputWeightsDataType"I"weightsQuantizationType"I"rangesForUInt8Kernel"^"lookupTableForUInt8Kernel"^f"batchNormalizationParameters"^{MPSCNNBatchNormParamsForInference}"depthwiseConvolution"B"isFullyConnected"B"convGradient"B"canUseOptimizedKernel"B"canUseOptimizedFCKernel"B"canUseAccBasedConvKernel"B"canUseMBR1x1ConvKernel"B"canUseGEMMBasedConvKernel"B"canUseFusedWinogradBasedConvKernel"B"canUseSepWinogradBasedConvKernel"B"useBias"B"useActivation"B"clampToZero"B"neuronType"i"activationParameterA"^f"activationParameterB"f} @ 416 (size 112)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (26):
    - dealloc  : v16@0:8  imp=0x7ffb044fc84d
    - maxBatchSize  : Q16@0:8  imp=0x7ffb044fe160
    - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:sourceTextures:sourceInfo:destinationTextures:destinationInfo:predicationBuffer:predicationOffset:  : Q96@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}72@80Q88  imp=0x7ffb044fe046
    - encodeToCommandBuffer:computeCommandEncoder:options:sourceTexture:sourceInfo:destinationTexture:destinationInfo:  : Q72@0:8@16@24Q32@40r^{?=QQ{?=qqq}{?=qqq}QQ}48@56r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}64  imp=0x7ffb044fdf70
    - exportWeightsAndBiasesWithCommandBuffer:encoder:weights:weightsDataType:biases:predicationBuffer:predicationOffset:  : v68@0:8@16@24@32I40@44@52Q60  imp=0x7ffb044fe384
    - reloadWeightsAndBiases:  : v24@0:8^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}16  imp=0x7ffb044fe16b
    - reloadWeightsAndBiasesWithCommandBuffer:encoder:weights:weightsDataType:biases:predicationBuffer:predicationOffset:  : v68@0:8@16@24@32I40@44@52Q60  imp=0x7ffb044fe29d
    - MPSIG_fallbackToDirectConv:activationParameterA:activationParameterB:prec:  : Q40@0:8i16^f20f28Q32  imp=0x7ffb044fc96e
    - getTensorShape:  : Q24@0:8@16  imp=0x7ffb044fb12e
    - MPSIG_recheckAndSetKernels:sourceTexture:sourceInfo:destinationTexture:destinationInfo:prec:batchSize:  : Q68@0:8Q16@24r^{?=QQ{?=qqq}{?=qqq}QQ}32@40r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}48Q56i64  imp=0x7ffb044fca5c
    - canSupport  : c16@0:8  imp=0x7ffb044fb114
    - getFusedWinogradBasedFuncType:dstTex:sourceInfo:destinationInfo:inFC:outFC:prec:  : i72@0:8@16@24r^{?=QQ{?=qqq}{?=qqq}QQ}32r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}40Q48Q56Q64  imp=0x7ffb044fc0da
    - getGEMMBasedFuncType:dstTex:inFC:outFC:prec:  : i56@0:8@16@24Q32Q40Q48  imp=0x7ffb044fbc96
    - getSepWinogradBasedFuncType:dstTex:destinationInfo:inFC:outFC:prec:  : i64@0:8@16@24r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}32Q40Q48Q56  imp=0x7ffb044fbe4e
    - initMPSPluginIntelCNNConvolution:  : c24@0:8r^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}16  imp=0x7ffb044fc480
    - initPluginWithDevice:Descriptor:dataSource:  : @40@0:8@16@24r^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}32  imp=0x7ffb044fd9b4
    - isSimpleActivation:  : c128@0:8{ConvParams=IIIIIIIIIII^^f^{MPSCNNBatchNormParamsForInference}BBBBBBBBBBBBBi^ff}16  imp=0x7ffb044fb11f
    - releaseFusedWinogradMem:  : v24@0:8^{cnnFusedWinogradKernelInfo=ii^{CHAL_DECODED_BINARY_INFO}{?=QQQ}{?=QQQ}@@@}16  imp=0x7ffb044fc456
    - releaseGEMMConvMem:  : v24@0:8^{cnnGEMMKernelInfo=@@@@i^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}{?=QQQ}{?=QQQ}{?=QQQ}{?=QQQ}{?=QQQ}{?=QQQ}Qiff}16  imp=0x7ffb044fc2f8
    - releaseMBR1x1KernelInfo  : v16@0:8  imp=0x7ffb044fc3c7
    - releaseMBR1x1Mem:  : v24@0:8^{cnnMBR1x1KernelInfo=^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}@IIIIIIIffI}16  imp=0x7ffb044fc421
    - releaseSepWinogradMem:  : v24@0:8^{cnnSepWinogradKernelInfo=iiii^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}{?=QQQ}{?=QQQ}{?=QQQ}{?=QQQ}{?=QQQ}{?=QQQ}@@@@@}16  imp=0x7ffb044fc361
    - setInitParams_MBR1x1  : c16@0:8  imp=0x7ffb044fbc0b
    - setInitParams_fusedwinograd:outFC:  : c32@0:8Q16Q24  imp=0x7ffb044fba41
    - setInitParams_gemm:inFC:outFC:  : c56@0:8{gemmConvTexInfo=QQQ}16Q40Q48  imp=0x7ffb044fb174
    - setInitParams_sepwinograd:outFC:  : c32@0:8Q16Q24  imp=0x7ffb044fb75f

## MPSIGCNNConvolutionGradient : MPSExternalCNNBinary

- address: 0x7ffb43406800  ro: 0x7ffb40f7bbb8
- instance size: 336  ivar start: 24  flags: 0x0
  ivar igDevice : @"<MTLDevice>" @ 24 (size 8)
  ivar kernelInfo : {convGradKernelInfo="conv_grad_naive"@"<MTLComputePipelineState>""conv_grad_opt"@"<MTLComputePipelineState>""conv_grad_opt_spatial"@"<MTLComputePipelineState>""conv_grad_opt_spatial_clamp_to_zero"@"<MTLComputePipelineState>""conv_grad_weights_naive"@"<MTLComputePipelineState>""conv_grad_weights_opt"@"<MTLComputePipelineState>""optimized"@"<MTLComputePipelineState>""conv_naive"@"<MTLComputePipelineState>""conv_accumulator"@"<MTLComputePipelineState>""conv_fp32_b2_opt"@"<MTLComputePipelineState>""conv_fp32_opt"@"<MTLComputePipelineState>""conv_fp16_opt"@"<MTLComputePipelineState>""weights"@"<MTLBuffer>""weightsTex"@"<MTLTexture>""bfloatInfo"^{cnnBfloatKernelInfo}"optimizedParams"{optimizedConvKernelParams="outBlockWidth"I"outBlockHeight"I"prefetch"I"input_block_array_size"I"input_block_width"I"useOptimizedKernel"B"outBatchBlockWidth"I"outBatchBlockHeight"I"useAccBatchKernel"B}"gemmInfo"^{cnnGEMMKernelInfo}"sepWinogradInfo"^{cnnSepWinogradKernelInfo}"fusedWinogradInfo"^{cnnFusedWinogradKernelInfo}"MBR1x1Info"^{cnnMBR1x1KernelInfo}} @ 32 (size 192)
  ivar cp : {ConvParams="kernelWidth"I"kernelHeight"I"inputFeatureChannels"I"outputFeatureChannels"I"groups"I"strideX"I"strideY"I"dilationRateX"I"dilationRateY"I"inputWeightsDataType"I"weightsQuantizationType"I"rangesForUInt8Kernel"^"lookupTableForUInt8Kernel"^f"batchNormalizationParameters"^{MPSCNNBatchNormParamsForInference}"depthwiseConvolution"B"isFullyConnected"B"convGradient"B"canUseOptimizedKernel"B"canUseOptimizedFCKernel"B"canUseAccBasedConvKernel"B"canUseMBR1x1ConvKernel"B"canUseGEMMBasedConvKernel"B"canUseFusedWinogradBasedConvKernel"B"canUseSepWinogradBasedConvKernel"B"useBias"B"useActivation"B"clampToZero"B"neuronType"i"activationParameterA"^f"activationParameterB"f} @ 224 (size 112)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ffb0453ba18
    - maxBatchSize  : Q16@0:8  imp=0x7ffb0453ba8b
    - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:primaryTextures:primaryInfo:secondaryTextures:secondaryInfo:destinationTextures:destinationInfo:predicationBuffer:predicationOffset:  : Q112@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQ{?=qqq}{?=qqq}QQ}72@80r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}88@96Q104  imp=0x7ffb0453b148
    - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:primaryTextures:primaryInfo:secondaryTextures:secondaryInfo:weightsGradient:biasesGradient:accumulate:predicationBuffer:predicationOffset:  : Q116@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQ{?=qqq}{?=qqq}QQ}72@80@88c96@100Q108  imp=0x7ffb0453b344
    - reloadWeights:  : v24@0:8^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}16  imp=0x7ffb045398d3
    - reloadWeightsWithCommandBuffer:encoder:weights:weightsDataType:predicationBuffer:predicationOffset:  : v60@0:8@16@24@32I40@44Q52  imp=0x7ffb0453ae6d
    - encodeToCommandBuffer:computeCommandEncoder:options:pluginOptions:primaryTexture:primaryInfo:secondaryTexture:secondaryInfo:destinationTexture:destinationInfo:  : Q96@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQ{?=qqq}{?=qqq}QQ}72@80r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}88  imp=0x7ffb0453b140
    - initMPSIntelCNNConvolutionGradient:  : c24@0:8r^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}16  imp=0x7ffb0453b4d1
    - initWithDevice:Descriptor:convolutionData:  : @40@0:8@16@24^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}32  imp=0x7ffb045396a5
    - releaseMBR1x1KernelInfo  : v16@0:8  imp=0x7ffb0453bb2c
    - releaseMBR1x1Mem:  : v24@0:8^{cnnMBR1x1KernelInfo=^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}@IIIIIIIffI}16  imp=0x7ffb0453bb86
    - setInitParams_MBR1x1  : c16@0:8  imp=0x7ffb0453ba96

## MPSIGCNNPoolingAverage : MPSExternalCNNPoolingAverage

- address: 0x7ffb43405ea0  ro: 0x7ffb40f6b380
- instance size: 208  ivar start: 24  flags: 0x0
  ivar igDevice : @"<MTLDevice>" @ 24 (size 8)
  ivar kernelInfo : {poolingKernelInfo="kernelType"i"kernelPipelineState"@"<MTLComputePipelineState>""kernelPipelineStateClampToEdge"@"<MTLComputePipelineState>""samplerClampToZero"@"<MTLSamplerState>""samplerClampToEdge"@"<MTLSamplerState>""kernelParams"{poolingParamsForKernels="output_x"Q"output_y"Q"strideX"Q"strideY"Q"kernelW"Q"kernelH"Q"srcTextureWidth"Q"srcTextureHeight"Q"type"i}"bfloatInfo"^{cnnBfloatKernelInfo}} @ 32 (size 120)
  ivar poolingParams : {intel_PoolingParams="kernelWidth"Q"kernelHeight"Q"strideX"Q"strideY"Q"srcTextureWidth"Q"srcTextureHeight"Q"type"i} @ 152 (size 56)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ffb0449cdce
    - initWithDevice:kernelWidth:kernelHeight:strideInPixelsX:strideInPixelsY:  : @56@0:8@16Q24Q32Q40Q48  imp=0x7ffb0449c8d6
    - maxBatchSize  : Q16@0:8  imp=0x7ffb0449cdc3
    - encodeBatchToCommandBuffer:computeCommandEncoder:options:sourceTextures:sourceInfo:destinationTextures:destinationInfo:zeroPadSizeX:zeroPadSizeY:predicationBuffer:predicationOffset:  : Q104@0:8@16@24Q32@40r^{?=QQ{?=qqq}{?=qqq}QQ}48@56r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}64Q72Q80@88Q96  imp=0x7ffb0449cbcd
    - encodeToCommandBuffer:computeCommandEncoder:options:sourceTexture:sourceInfo:destinationTexture:destinationInfo:zeroPadSizeX:zeroPadSizeY:  : Q88@0:8@16@24Q32@40r^{?=QQ{?=qqq}{?=qqq}QQ}48@56r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}64Q72Q80  imp=0x7ffb0449c9be

## MPSIGCNNPoolingMax : MPSExternalCNNUnary

- address: 0x7ffb43405e50  ro: 0x7ffb40f6b200
- instance size: 208  ivar start: 24  flags: 0x0
  ivar igDevice : @"<MTLDevice>" @ 24 (size 8)
  ivar kernelInfo : {poolingKernelInfo="kernelType"i"kernelPipelineState"@"<MTLComputePipelineState>""kernelPipelineStateClampToEdge"@"<MTLComputePipelineState>""samplerClampToZero"@"<MTLSamplerState>""samplerClampToEdge"@"<MTLSamplerState>""kernelParams"{poolingParamsForKernels="output_x"Q"output_y"Q"strideX"Q"strideY"Q"kernelW"Q"kernelH"Q"srcTextureWidth"Q"srcTextureHeight"Q"type"i}"bfloatInfo"^{cnnBfloatKernelInfo}} @ 32 (size 120)
  ivar poolingParams : {intel_PoolingParams="kernelWidth"Q"kernelHeight"Q"strideX"Q"strideY"Q"srcTextureWidth"Q"srcTextureHeight"Q"type"i} @ 152 (size 56)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ffb0449c458
    - initWithDevice:kernelWidth:kernelHeight:strideInPixelsX:strideInPixelsY:  : @56@0:8@16Q24Q32Q40Q48  imp=0x7ffb0449ba38
    - maxBatchSize  : Q16@0:8  imp=0x7ffb0449c8cb
    - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:sourceTextures:sourceInfo:destinationTextures:destinationInfo:predicationBuffer:predicationOffset:  : Q96@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}72@80Q88  imp=0x7ffb0449c54b
    - encodeToCommandBuffer:computeCommandEncoder:options:sourceTexture:sourceInfo:destinationTexture:destinationInfo:  : Q72@0:8@16@24Q32@40r^{?=QQ{?=qqq}{?=qqq}QQ}48@56r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}64  imp=0x7ffb0449c244

## MPSIGMatrixMultiplication : MPSExternalPluginBase

- address: 0x7ffb434061c0  ro: 0x7ffb40f6f778
- instance size: 233  ivar start: 24  flags: 0x0
  ivar igDevice : @"<MTLDevice>" @ 24 (size 8)
  ivar AInfo : {matrix_info="dataType"I"isTranspose"c} @ 32 (size 8)
  ivar BInfo : {matrix_info="dataType"I"isTranspose"c} @ 40 (size 8)
  ivar _transposeLeft : c @ 48 (size 1)
  ivar _transposeRight : c @ 49 (size 1)
  ivar _enableGEMMBlockIO : c @ 50 (size 1)
  ivar useComputeBlit : c @ 51 (size 1)
  ivar _enableGEMMVUseAccumF16 : c @ 52 (size 1)
  ivar BlockIO : i @ 56 (size 4)
  ivar _M : Q @ 64 (size 8)
  ivar _N : Q @ 72 (size 8)
  ivar _K : Q @ 80 (size 8)
  ivar _colsBNT : Q @ 88 (size 8)
  ivar _alpha : d @ 96 (size 8)
  ivar _beta : d @ 104 (size 8)
  ivar _coeff : {IGMPSGemmvKernelInfo="alpha"f"beta"f"M"I"K"I"N"I"lda"I} @ 112 (size 24)
  ivar ATImage : @"<MTLTexture>" @ 136 (size 8)
  ivar BTImage : @"<MTLTexture>" @ 144 (size 8)
  ivar ALImage : @"<MTLTexture>" @ 152 (size 8)
  ivar BLImage : @"<MTLTexture>" @ 160 (size 8)
  ivar GEMMkernelExecInfo : {kernelExecInfoStruct="funcType"I"pKernelInfo"^{CHAL_DECODED_BINARY_INFO}"threadsPerGroup"{?="width"Q"height"Q"depth"Q}"threadgroupsPerGrid"{?="width"Q"height"Q"depth"Q}} @ 168 (size 64)
  ivar flag_isRNN : B @ 232 (size 1)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (17):
    - dealloc  : v16@0:8  imp=0x7ffb044c26bb
    - initWithDevice:transposeLeft:transposeRight:resultRows:resultColumns:interiorColumns:alpha:beta:  : @72@0:8@16c24c28Q32Q40Q48d56d64  imp=0x7ffb044c24cb
    - encodeToCommandBuffer:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:predicationBuffer:predicationOffset:  : Q152@0:8@16@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128@136Q144  imp=0x7ffb044c2c4a
    - encodeToCommandBuffer:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:predicationBuffer:predicationOffset:transA:transB:  : Q160@0:8@16@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128@136Q144c152c156  imp=0x7ffb044c2cc4
    - BindResourcesBlockIO:C:cInfo:  : v40@0:8^@16@24r^{?=QQQI}32  imp=0x7ffb044c357e
    - BindResourcesWithCoeff:A:aInfo:B:bInfo:C:cInfo:  : v72@0:8^@16@24r^{?=QQQI}32@40r^{?=QQQI}48@56r^{?=QQQI}64  imp=0x7ffb044c2d30
    - canSupport  : c16@0:8  imp=0x7ffb044c1a6c
    - convertBufferTo2D:encoder:A:aInfo:B:bInfo:C:cInfo:  : c80@0:8@16^@24@32r^{?=QQQI}40@48r^{?=QQQI}56@64r^{?=QQQI}72  imp=0x7ffb044c305b
    - createBlockIOPrivateTexture:inputB:  : c24@0:8I16I20  imp=0x7ffb044c2de3
    - encodeToCommandBuffer:encoder:options:batchSize:A:aInfo:B:bInfo:C:cInfo:  : Q96@0:8@16@24Q32Q40@48r^{?=QQQI}56@64r^{?=QQQI}72@80r^{?=QQQI}88  imp=0x7ffb044c2ab2
    - encodeToCommandBuffer:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:  : Q136@0:8@16@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128  imp=0x7ffb044c2b85
    - encodeToCommandBuffer_Intel:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:predicationBuffer:predicationOffset:transA:transB:  : Q160@0:8@16^@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128@136Q144c152c156  imp=0x7ffb044c2784
    - getFuncType:inputB:output:allowReducedPrecision:matrixOffsetA:matrixOffsetB:bufferOffsetA:bufferOffsetB:  : i64@0:8I16I20I24c28Q32Q40Q48Q56  imp=0x7ffb044c1b24
    - getFuncTypeTranspose:inputB:output:allowReducedPrecision:matrixOffsetA:matrixOffsetB:bufferOffsetA:bufferOffsetB:  : i64@0:8I16I20I24c28Q32Q40Q48Q56  imp=0x7ffb044c2146
    - isResetLaunchParameters:dataTypeA:dataTypeB:dataTypeC:resultRows:resultColumns:interiorColumns:alpha:beta:allowReducedPrecision:matrixOffsetA:matrixOffsetB:bufferOffsetA:bufferOffsetB:transA:transB:  : c120@0:8^i16I24I28I32Q36Q44Q52d60d68c76Q80Q88Q96Q104c112c116  imp=0x7ffb044c3651
    - setGemmLaunchParameters:  : v20@0:8i16  imp=0x7ffb044c3747
    - setInitParams  : c16@0:8  imp=0x7ffb044c1a88

## MPSIGMatrixVectorMultiplication : MPSExternalPluginBase

- address: 0x7ffb43406210  ro: 0x7ffb40f6f9d0
- instance size: 160  ivar start: 24  flags: 0x0
  ivar igDevice : @"<MTLDevice>" @ 24 (size 8)
  ivar _transpose : c @ 32 (size 1)
  ivar _enableGEMMBlockIO : c @ 33 (size 1)
  ivar _enableGEMMVUseAccumF16 : c @ 34 (size 1)
  ivar _rows : Q @ 40 (size 8)
  ivar _columns : Q @ 48 (size 8)
  ivar _alpha : d @ 56 (size 8)
  ivar _beta : d @ 64 (size 8)
  ivar _coeff : {IGMPSGemmvKernelInfo="alpha"f"beta"f"M"I"K"I"N"I"lda"I} @ 72 (size 24)
  ivar GEMMkernelExecInfo : {kernelExecInfoStruct="funcType"I"pKernelInfo"^{CHAL_DECODED_BINARY_INFO}"threadsPerGroup"{?="width"Q"height"Q"depth"Q}"threadgroupsPerGrid"{?="width"Q"height"Q"depth"Q}} @ 96 (size 64)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ffb044c418b
    - encodeToCommandBuffer:encoder:options:batchSize:matrix:matrixStructure:vector:vectorStructure:result:resultStructure:predicationBuffer:predicationOffset:  : Q112@0:8@16@24Q32Q40@48r^{?=QQQI}56@64r^{?=QQI}72@80r^{?=QQI}88@96Q104  imp=0x7ffb044c4402
    - initWithDevice:transpose:rows:columns:alpha:beta:  : @60@0:8@16c24Q28Q36d44d52  imp=0x7ffb044c4007
    - BindResourcesWithCoeff:matrix:matrixStructure:vector:vectorStructure:result:resultStructure:  : v72@0:8@16@24r^{?=QQQI}32@40r^{?=QQI}48@56r^{?=QQI}64  imp=0x7ffb044c4414
    - getFuncType:vectorType:outVectorType:allowReducedPrecision:lda:  : i40@0:8I16I20I24c28Q32  imp=0x7ffb044c3e04
    - encodeToCommandBuffer:encoder:options:batchSize:matrix:matrixStructure:vector:vectorStructure:result:resultStructure:  : Q96@0:8@16@24Q32Q40@48r^{?=QQQI}56@64r^{?=QQI}72@80r^{?=QQI}88  imp=0x7ffb044c43c5
    - encodeToCommandBuffer_Intel:encoder:options:batchSize:matrix:matrixStructure:vector:vectorStructure:result:resultStructure:predicationBuffer:predicationOffset:  : Q112@0:8@16@24Q32Q40@48r^{?=QQQI}56@64r^{?=QQI}72@80r^{?=QQI}88@96Q104  imp=0x7ffb044c4218
    - setInitParams  : c16@0:8  imp=0x7ffb044c38a8

## MTLCounterSampleBufferImpl : NSObject

- address: 0x7ffb43406940  ro: 0x7ffb40f7cc20
- instance size: 40  ivar start: 8  flags: 0x0
  ivar _pCounterSampleBuffer : ^v @ 8 (size 8)
  ivar sampleCount : Q @ 16 (size 8)
  ivar label : @"NSString" @ 24 (size 8)
  ivar device : @"<MTLDevice>" @ 32 (size 8)
  property device : T@"<MTLDevice>",R,Vdevice
  property label : T@"NSString",R,Vlabel
  property sampleCount : TQ,R,VsampleCount
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (6):
    - device  : @16@0:8  imp=0x7ffb04553cb5
    - label  : @16@0:8  imp=0x7ffb04553cab
    - resolveCounterRange:  : @32@0:8{_NSRange=QQ}16  imp=0x7ffb04553c4c
    - sampleCount  : Q16@0:8  imp=0x7ffb04553ca1
    - getIGCounterSampleBuffer:  : v24@0:8^^{MTLIGCounterSampleBuffer}16  imp=0x7ffb04553c3f
    - initWithDescriptor:device:buffer:  : @40@0:8@16@24^v32  imp=0x7ffb04553bba

## MTLIGAccelBlitCommandEncoder : MTLIOAccelBlitCommandEncoder

- address: 0x7ffb434066c0  ro: 0x7ffb40f79118
- instance size: 128  ivar start: 120  flags: 0x0
  ivar _pIGBlitEncoder : ^v @ 120 (size 8)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (31):
    - dealloc  : v16@0:8  imp=0x7ffb04503d3c
    - updateTextureMappings:mode:regions:mipLevels:slices:numRegions:  : v64@0:8@16Q24r^{?={?=QQQ}{?=QQQ}}32r^Q40r^Q48Q56  imp=0x7ffb04504fcc
    - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb04503e12
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ffb0450423f
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ffb04504427
    - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ffb04504d25
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ffb04504610
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ffb045047f9
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ffb04503e66
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v144@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112Q136  imp=0x7ffb04504052
    - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb04504f0f
    - endEncoding  : v16@0:8  imp=0x7ffb04503bf3
    - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ffb04504b77
    - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ffb045049e3
    - getTextureAccessCounters:region:mipLevel:slice:resetCounters:countersBuffer:countersBufferOffset:  : v108@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80c88@92Q100  imp=0x7ffb04505164
    - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb04504f47
    - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb04504ee0
    - resetTextureAccessCounters:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ffb0450516a
    - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb04505040
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb04504fde
    - synchronizeResource:  : v24@0:8@16  imp=0x7ffb04503d9d
    - updateFence:  : v24@0:8@16  imp=0x7ffb04504f76
    - updateTextureMapping:mode:indirectBuffer:indirectBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ffb04504fd8
    - updateTextureMapping:mode:region:mipLevel:slice:  : v96@0:8@16Q24{?={?=QQQ}{?=QQQ}}32Q80Q88  imp=0x7ffb04504fd2
    - waitForFence:  : v24@0:8@16  imp=0x7ffb04504fa1
    - getUserRequestedSampleLocations  : Q16@0:8  imp=0x7ffb04505246
    - getEncoderType  : i16@0:8  imp=0x7ffb04505170
    - getSampleListHeadTail  : ^{TelemetryEncoderNode=^{TelemetryEncoderNode}II^{TelemetrySampleList}^{TelemetrySampleList}}16@0:8  imp=0x7ffb0450522e
    - getTelemetryPointer  : ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{CommandStreamPrimary}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8  imp=0x7ffb0450517b
    - initWithCommandBuffer:stateDescriptor:  : @32@0:8@16^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b1b1b1b1b3})}24  imp=0x7ffb045039c6
    - telemetrySample:syncBefore:sampleNow:  : v32@0:8^v16I24I28  imp=0x7ffb04505193

## MTLIGAccelBuffer : MTLIOAccelBuffer

- address: 0x7ffb434067b0  ro: 0x7ffb40f7b6b8
- instance size: 488  ivar start: 376  flags: 0x0
  ivar cacheId : Q @ 376 (size 8)
  ivar IGResourceId : Q @ 384 (size 8)
  ivar indirectionIndex : Q @ 392 (size 8)
  ivar topLevelResourceID : Q @ 400 (size 8)
  ivar hwSurfaceState : {SGfxRenderSurfaceState=""(?=""{?="Reserved532"b6"MediaBoundaryPixelMode"b2"RenderCacheReadWriteMode"b1"SamplerL2BypassModeDisable"b1"VerticalLineStrideOffset"b1"VerticalLineStride"b1"TileMode"b2"SurfaceHorizontalAlignment"b2"SurfaceVerticalAlignment"b2"SurfaceFormat"b9"Astc_Enable"b1"SurfaceArray"b1"SurfaceType"b3"SurfaceQpitch"b15"Reserved_47"b3"CornerTexelMode"b1"BaseMipLevel"b5"MemoryObjectControlState_Reserved_56"b1"MemoryObjectControlState_IndexToMocsTables"b6"EnableUnormPathInColorPipe"b1"Width"b14"Reserved_78"b2"Height"b14"Reserved_94"b2"SurfacePitch"b18"Reserved_114"b1"StandardTilingModeExtensions"b1"TileAddressMappingMode"b1"Depth"b11"Reserved561"I"MipCount"b4"SurfaceMinLod"b4"MipTailStartLod"b4"Reserved_172"b2"CoherencyType"b1"Reserved_175"b3"TiledResourceMode"b2"EwaDisableForCube"b1"YOffset"b3"Reserved_184"b1"XOffset"b7"Reserved573"b15"YuvInterpolationEnable"b1"Reserved575"b16"ResourceMinLod"b12"Reserved_236"b4"ShaderChannelSelectAlpha"b3"ShaderChannelSelectBlue"b3"ShaderChannelSelectGreen"b3"ShaderChannelSelectRed"b3"Reserved_252"b2"MemoryCompressionEnable"b1"MemoryCompressionMode"b1"SurfaceBaseAddress"Q"QuiltWidth"b5"QuiltHeight"b5"ClearValueAddressEnable"b1"Reserved_331"b53"Reserved590"I"Reserved591"I"Reserved592"I"Reserved593"I}""{?="CubeFaceEnablePositiveZ"b1"CubeFaceEnableNegativeZ"b1"CubeFaceEnablePositiveY"b1"CubeFaceEnableNegativeY"b1"CubeFaceEnablePositiveX"b1"CubeFaceEnableNegativeX"b1"Reserved602"b26"Reserved603"I"Reserved604"I"Reserved605"I"Reserved606"I"Reserved607"I"Reserved608"I"Reserved609"I"Reserved610"Q"Reserved611"Q"Reserved612"I"Reserved613"I"Reserved614"I"Reserved615"I}""{?="Reserved618"I"Reserved619"I"Reserved620"I"Reserved621"I"Reserved_128"I"Reserved623"I"Reserved624"I"Reserved625"I"Reserved626"Q"Reserved627"Q"Reserved628"I"Reserved629"I"Reserved630"I"Reserved631"I}""{?="Reserved634"I"Reserved635"I"Reserved636"I"Reserved637"I"MultisamplePositionPaletteIndex"b3"NumberOfMultisamples"b3"MultisampledSurfaceStorageFormat"b1"RenderTargetViewExtent"b11"MinimumArrayElement"b11"RenderTargetAndSampleUnormRotation"b2"Reserved_159"b1"Reserved645"I"Reserved646"I"Reserved647"I"Reserved648"Q"Reserved649"Q"Reserved650"I"Reserved651"I"Reserved652"I"Reserved653"I}""{?="Reserved656"I"Reserved657"I"Reserved658"I"Reserved659"I"Reserved660"I"Reserved661"I"AuxiliarySurfaceMode"b3"AuxiliarySurfacePitch"b9"Reserved_204"b4"AuxiliarySurfaceQpitch"b15"Reserved_223"b1"Reserved667"I"Reserved668"Q"Reserved669"Q"Reserved670"I"Reserved671"I"Reserved672"I"Reserved673"I}""{?="Reserved676"I"Reserved677"I"Reserved678"I"Reserved679"I"Reserved680"I"Reserved681"I"YOffsetForUOrUvPlane"b14"Reserved_206"b2"XOffsetForUOrUvPlane"b14"HalfPitchForChroma"b1"SeparateUvPlaneEnable"b1"Reserved687"I"Reserved688"Q"Reserved689"b32"YOffsetForVPlane"b14"Reserved_366"b2"XOffsetForVPlane"b14"Reserved_382"b2"Reserved694"I"Reserved695"I"Reserved696"I"Reserved697"I}""{?="Reserved700"I"Reserved701"I"Reserved702"I"Reserved703"I"Reserved704"I"Reserved705"I"Reserved706"I"Reserved707"I"Reserved708"Q"Reserved709"b12"AuxiliarySurfaceBaseAddress"b52"Reserved711"I"Reserved712"I"Reserved713"I"Reserved714"I}""{?="Reserved717"I"Reserved718"I"Reserved719"I"Reserved720"I"Reserved721"I"Reserved722"I"Reserved723"I"Reserved724"I"Reserved725"Q"Reserved726"b21"AuxiliaryTableIndexForMediaCompressedSurface"b11"Reserved728"b32"Reserved729"I"Reserved730"I"Reserved731"I"Reserved732"I}""{?="Reserved735"I"Reserved736"I"Reserved737"I"Reserved738"I"Reserved739"I"Reserved740"I"Reserved741"I"Reserved742"I"Reserved743"Q"Reserved744"Q"Reserved745"b5"ClearColorConversionEnable"b1"ClearColorAddress"b26"ClearColorAddressHigh"b16"Reserved749"b16"Reserved750"I"Reserved751"I}""{?="Reserved754"I"Reserved755"I"Reserved756"I"Reserved757"I"Reserved758"I"Reserved759"I"Reserved760"I"Reserved761"I"Reserved762"Q"Reserved763"Q"Reserved764"I"Reserved765"I"Reserved766"I"Reserved767"I}""{?="Reserved770"I"Reserved771"I"Reserved772"I"Reserved773"I"Reserved774"I"Reserved775"I"Reserved776"I"Reserved777"I"Reserved778"Q"Reserved779"Q"Reserved780"I"Reserved781"I"Reserved782"I"Reserved783"I}""{?="Reserved786"I"Reserved787"I"Reserved788"I"Reserved789"I"Reserved790"I"Reserved791"I"Reserved792"I"Reserved793"I"Reserved794"Q"Reserved795"Q"RedClearColor"I"Reserved797"I"Reserved798"I"Reserved799"I}""{?="Reserved802"I"Reserved803"I"Reserved804"I"Reserved805"I"Reserved806"I"Reserved807"I"Reserved808"I"Reserved809"I"Reserved810"Q"Reserved811"Q"Reserved812"b6"ClearDepthAddressLow"b26"ClearDepthAddressHigh"b16"Reserved815"b16"Reserved816"I"Reserved817"I}""{?="Reserved820"I"Reserved821"I"Reserved822"I"Reserved823"I"Reserved824"I"Reserved825"I"Reserved826"I"Reserved827"I"Reserved828"Q"Reserved829"Q"Reserved830"I"Reserved831"I"Reserved832"I"Reserved_480"I}""{?="Reserved836"I"Reserved837"I"Reserved838"I"Reserved839"I"Reserved840"I"Reserved841"I"Reserved842"I"Reserved843"I"Reserved844"Q"Reserved845"Q"Reserved846"I"GreenClearColor"I"BlueClearColor"I"AlphaClearColor"I}""{?="Reserved852"I"Reserved853"I"Reserved854"I"Reserved855"I"Reserved856"I"Reserved857"I"Reserved858"I"Reserved859"I"Reserved860"Q"Reserved861"Q"Reserved862"I"Reserved_416"I"Reserved864"I"Reserved865"I}""{?="Reserved868"I"Reserved869"I"Reserved870"I"Reserved871"I"Reserved872"I"Reserved873"I"Reserved874"I"Reserved875"I"Reserved876"Q"Reserved877"Q"Reserved878"I"Reserved879"I"Reserved880"I"Reserved881"I}""{?="Overridden884"[12I]"HierarchicalDepthClearValue"f"Reserved886"b32"Reserved887"b32"Reserved888"b32})} @ 416 (size 64)
  ivar _uniqueIdentifier : Q @ 480 (size 8)
  property uniqueIdentifier : TQ,V_uniqueIdentifier
  property iosurface : T^{__IOSurface=},R
  property resourceIndex : TQ,?,R,N
  property parentGPUAddress : TQ,?,N
  property parentGPUSize : TQ,?,N
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property cpuCacheMode : TQ,R
  property storageMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property heap : T@"<MTLHeap>",R
  property heapOffset : TQ,R
  property allocatedSize : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property length : TQ,R
  property remoteStorageBuffer : T@"<MTLBuffer>",R
  property gpuAddress : TQ,R
  instance methods (14):
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb045378e7
    - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb0453766f
    - addDebugMarker:range:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb04537749
    - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ffb0453769e
    - newTiledTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ffb0453771f
    - removeAllDebugMarkers  : v16@0:8  imp=0x7ffb0453774f
    - resourceIndex  : Q16@0:8  imp=0x7ffb045378d6
    - setUniqueIdentifier:  : v24@0:8Q16  imp=0x7ffb045378f8
    - initWithDevice:iosurface:args:argsSize:  : @44@0:8@16^{__IOSurface=}24^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40  imp=0x7ffb0453753d
    - initWithDevice:pointer:length:options:sysMemSize:vidMemSize:args:argsSize:deallocator:  : @84@0:8@16^v24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72@?76  imp=0x7ffb0453715c
    - initWithDevice:pointer:length:options:sysMemSize:vidMemSize:gpuAddress:args:argsSize:deallocator:  : @92@0:8@16^v24Q32Q40Q48Q56Q64^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}72I80@?84  imp=0x7ffb045372b6
    - initWithHeap:resource:offset:length:  : @48@0:8@16@24Q32Q40  imp=0x7ffb04537417
    - generateIndirectionIndex:resourceIndex:  : v32@0:8@16Q24  imp=0x7ffb04537755
    - subresourceID  : Q16@0:8  imp=0x7ffb04537132

## MTLIGAccelCommandBuffer : MTLIOAccelCommandBuffer

- address: 0x7ffb43406710  ro: 0x7ffb40f79cf8
- instance size: 864  ivar start: 736  flags: 0x0
  ivar _pIGCommandQueue : @"MTLIGAccelCommandQueue" @ 736 (size 8)
  ivar _pRenderContextState : ^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b1b1b1b1b3})} @ 744 (size 8)
  ivar _pBlitContextState : ^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b1b1b1b1b3})} @ 752 (size 8)
  ivar _pComputeContextState : ^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b1b1b1b1b3})} @ 760 (size 8)
  ivar _pStateHeaps : ^v @ 768 (size 8)
  ivar _encoderCount : I @ 776 (size 4)
  ivar m_CHAL : ^v @ 784 (size 8)
  ivar m_pCommitInterruptPatchLocation : ^B @ 792 (size 8)
  ivar m_pTelemetry : ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{CommandStreamPrimary}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v} @ 800 (size 8)
  ivar m_userRequestedSampleLocations : Q @ 808 (size 8)
  ivar m_onMetalCommandBuffer : Q @ 816 (size 8)
  ivar m_pEncoderListHeadTail : ^{TelemetryMtlCmdBufNode=I^{TelemetryEncoderNode}^{TelemetryEncoderNode}} @ 824 (size 8)
  ivar _pVST : ^{MTLVendorStatistics=^^?IIIIIIQQQQd^i^{MTLStatReturnGroupRec}I^{TelemetryStatsMem}{IGTimeConverter=qqqqd^{TelemetryStatsMem}}QQQQQQQQQI^{StatInfoRec}II{?=QQQQQQQQQQQ}{IntelReportPerfCount=IIII[36I][32C][8I][8I]}[5Q][608Q][613Q]^{_WA_TABLE}} @ 832 (size 8)
  ivar m_statLocations : Q @ 840 (size 8)
  ivar m_statOptions : Q @ 848 (size 8)
  ivar m_GPU_Ticks : Q @ 856 (size 8)
  property listIndex : TQ,?,R,N,GgetListIndex
  property profilingEnabled : Tc,GisProfilingEnabled
  property profilingResults : T@"NSDictionary",R
  property userDictionary : T@"NSMutableDictionary",R,N
  property kernelStartTime : Td,?,R
  property kernelEndTime : Td,?,R
  property GPUStartTime : Td,?,R
  property GPUEndTime : Td,?,R
  property globalTraceObjectID : TQ,?,R
  property privateData : T@"<MTLBuffer>",?
  property privateDataOffset : TQ,?
  property privateLoggingBuffer : T@"<MTLBuffer>",?
  property sharedIndirectionTable : Tc,N
  property deadlineProfile : T@"<MTLDeadlineProfile>",R,&
  property device : T@"<MTLDevice>",R
  property commandQueue : T@"<MTLCommandQueue>",R
  property retainedReferences : Tc,R
  property errorOptions : TQ,R
  property label : T@"NSString",C
  property logs : T@"<MTLLogContainer>",R
  property status : TQ,R
  property error : T@"NSError",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (22):
    - dealloc  : v16@0:8  imp=0x7ffb0452a997
    - blitCommandEncoder  : @16@0:8  imp=0x7ffb0452ae79
    - commit  : v16@0:8  imp=0x7ffb0452a229
    - computeCommandEncoder  : @16@0:8  imp=0x7ffb0452af62
    - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ffb0452afd7
    - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0452b056
    - presentDrawable:  : v24@0:8@16  imp=0x7ffb0452b1ea
    - presentDrawable:afterMinimumDuration:  : v32@0:8@16d24  imp=0x7ffb0452b1bb
    - presentDrawable:atTime:  : v32@0:8@16d24  imp=0x7ffb0452b259
    - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0452aeeb
    - resourceStateCommandEncoder  : @16@0:8  imp=0x7ffb0452b85d
    - setStatus:  : v24@0:8Q16  imp=0x7ffb0452b0b3
    - initWithQueue:retainedReferences:  : @28@0:8@16c24  imp=0x7ffb04529e2e
    - initWithQueue:retainedReferences:synchronousDebugMode:  : @32@0:8@16c24c28  imp=0x7ffb04529fe5
    - postProcessCommandbuffer  : v16@0:8  imp=0x7ffb0452b2c8
    - postProcessSamples:toUserDst:numSamples:  : v40@0:8^{MTLStatSampleRec=^vQ[0Q]}16^Q24Q32  imp=0x7ffb0452b30b
    - addEncoderNodeForTelemetry:  : ^{TelemetryEncoderNode=^{TelemetryEncoderNode}II^{TelemetrySampleList}^{TelemetrySampleList}}24@0:8^v16  imp=0x7ffb0452b163
    - deleteContextStateDescriptor:  : v24@0:8^^{IGContextStateDescriptor}16  imp=0x7ffb0452ae0b
    - getTelemetryPointer  : ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{CommandStreamPrimary}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8  imp=0x7ffb0452b891
    - initContextStateDescriptorForEngine:  : ^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b1b1b1b1b3})}20@0:8i16  imp=0x7ffb0452aabc
    - resizeHwResourcePool:size:  : v24@0:8I16I20  imp=0x7ffb0452b0c7
    - setSampleEncoderLoad:  : v20@0:8I16  imp=0x7ffb0452b865

## MTLIGAccelCommandQueue : MTLIOAccelCommandQueue

- address: 0x7ffb434063a0  ro: 0x7ffb40f75fa0
- instance size: 808  ivar start: 712  flags: 0x0
  ivar _RenderContextInit : c @ 712 (size 1)
  ivar _BlitContextInit : c @ 713 (size 1)
  ivar _telemetryDisable : I @ 716 (size 4)
  ivar connect : I @ 720 (size 4)
  ivar _pStatsMem : ^{TelemetryStatsMem=QIIQQ{?=QQQQQQQQQ}[4Q]II[16Q][16Q][5{GPUGlobalUsage=QQQQQQQQIIIQQIQ}]} @ 728 (size 8)
  ivar _nVendorStats : I @ 736 (size 4)
  ivar _pVendorStatInfo : ^{StatInfoRec=@@IIIII} @ 744 (size 8)
  ivar _requestedCounters : @"NSArray" @ 752 (size 8)
  ivar _pVST : ^{MTLVendorStatistics=^^?IIIIIIQQQQd^i^{MTLStatReturnGroupRec}I^{TelemetryStatsMem}{IGTimeConverter=qqqqd^{TelemetryStatsMem}}QQQQQQQQQI^{StatInfoRec}II{?=QQQQQQQQQQQ}{IntelReportPerfCount=IIII[36I][32C][8I][8I]}[5Q][608Q][613Q]^{_WA_TABLE}} @ 760 (size 8)
  ivar m_pMDAPI : ^{IGMDAPIMetal=^^?I{MDAPIGfxCapsRec=IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII}^{IGTelemetryGPU}^{_WA_TABLE}^{MDAPIConfigRegs}^{MDAPIConfigRegs}^v[64*][64*]^{IGTelemetryMetal}} @ 768 (size 8)
  ivar m_pTelemetry : ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{CommandStreamPrimary}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v} @ 776 (size 8)
  ivar m_userRequestedSampleLocations : Q @ 784 (size 8)
  ivar m_onMetalCommandBuffer : Q @ 792 (size 8)
  ivar m_onCommit : Q @ 800 (size 8)
  property RenderContextInit : Tc,N,V_RenderContextInit
  property BlitContextInit : Tc,N,V_BlitContextInit
  property backgroundTrackingPID : Ti
  property maxCommandBufferCount : TQ,R
  property qosLevel : TQ,R
  property commitQueue : T@"NSObject<OS_dispatch_queue>",R
  property commitSynchronously : Tc,R
  property completionQueue : T@"NSObject<OS_dispatch_queue>",R
  property disableCrossQueueHazardTracking : Tc,R
  property skipRender : Tc
  property executionEnabled : Tc
  property isOpenGLQueue : Tc,R
  property commitsWithQoS : Tc,R
  property profilingEnabled : Tc,GisProfilingEnabled
  property StatEnabled : Tc,?,N,GisStatEnabled
  property StatOptions : TQ,?,N,GgetStatOptions
  property StatLocations : TQ,?,N,GgetStatLocations
  property numRequestedCounters : TQ,?,N,GnumRequestedCounters
  property numInternalSampleCounters : TQ,?,N,GnumInternalSampleCounters
  property counterInfo : T@"NSMutableDictionary",?,&,GcounterInfo
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (20):
    - dealloc  : v16@0:8  imp=0x7ffb044e388b
    - availableCounters  : @16@0:8  imp=0x7ffb044e397e
    - availableCountersAndDict  : @16@0:8  imp=0x7ffb044e3990
    - commandBuffer  : @16@0:8  imp=0x7ffb044e4b7b
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ffb044e4bb6
    - getRequestedCounters  : @16@0:8  imp=0x7ffb044e4a56
    - requestCounters:  : i24@0:8@16  imp=0x7ffb044e46a0
    - subdivideCounterList:  : @24@0:8@16  imp=0x7ffb044e4333
    - initWithDevice:maxCommandBufferCount:  : @32@0:8@16Q24  imp=0x7ffb044e4a67
    - BlitContextInit  : c16@0:8  imp=0x7ffb044e4d0a
    - RenderContextInit  : c16@0:8  imp=0x7ffb044e4ce9
    - addMtlCmdBufNodeForTelemetry:  : ^{TelemetryMtlCmdBufNode=I^{TelemetryEncoderNode}^{TelemetryEncoderNode}}24@0:8^v16  imp=0x7ffb044e3691
    - createVST  : ^{MTLVendorStatistics=^^?IIIIIIQQQQd^i^{MTLStatReturnGroupRec}I^{TelemetryStatsMem}{IGTimeConverter=qqqqd^{TelemetryStatsMem}}QQQQQQQQQI^{StatInfoRec}II{?=QQQQQQQQQQQ}{IntelReportPerfCount=IIII[36I][32C][8I][8I]}[5Q][608Q][613Q]^{_WA_TABLE}}16@0:8  imp=0x7ffb044e4123
    - getOrCreateInterfaceMDAPI  : ^{IGMDAPIMetal=^^?I{MDAPIGfxCapsRec=IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII}^{IGTelemetryGPU}^{_WA_TABLE}^{MDAPIConfigRegs}^{MDAPIConfigRegs}^v[64*][64*]^{IGTelemetryMetal}}16@0:8  imp=0x7ffb044e4bee
    - mdlibFreeConfig:  : v24@0:8^{StatInfoRec=@@IIIII}16  imp=0x7ffb044e382f
    - mdlibInitConfig:pStatInfo:  : v28@0:8I16^{StatInfoRec=@@IIIII}20  imp=0x7ffb044e36c1
    - pTelemetry  : ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{CommandStreamPrimary}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8  imp=0x7ffb044e3680
    - pVST  : ^{MTLVendorStatistics=^^?IIIIIIQQQQd^i^{MTLStatReturnGroupRec}I^{TelemetryStatsMem}{IGTimeConverter=qqqqd^{TelemetryStatsMem}}QQQQQQQQQI^{StatInfoRec}II{?=QQQQQQQQQQQ}{IntelReportPerfCount=IIII[36I][32C][8I][8I]}[5Q][608Q][613Q]^{_WA_TABLE}}16@0:8  imp=0x7ffb044e4112
    - setBlitContextInit:  : v20@0:8c16  imp=0x7ffb044e4d1b
    - setRenderContextInit:  : v20@0:8c16  imp=0x7ffb044e4cfa

## MTLIGAccelComputeCommandEncoder : MTLIOAccelComputeCommandEncoder

- address: 0x7ffb43406670  ro: 0x7ffb40f78b00
- instance size: 136  ivar start: 120  flags: 0x0
  ivar _pIGComputeEncoder : ^v @ 120 (size 8)
  ivar _pMTLIGDevice : @"MTLIGAccelDevice" @ 128 (size 8)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property dispatchType : TQ,R
  instance methods (58):
    - dealloc  : v16@0:8  imp=0x7ffb04500fe2
    - encodeStartElse  : v16@0:8  imp=0x7ffb04501f40
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb04501b5d
    - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb04501741
    - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ffb045018ea
    - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb04501653
    - dispatchType  : Q16@0:8  imp=0x7ffb04501d2a
    - encodeEndDoWhile:offset:comparison:referenceValue:  : c44@0:8@16Q24Q32I40  imp=0x7ffb04501e85
    - encodeEndIf  : c16@0:8  imp=0x7ffb04501f55
    - encodeEndWhile  : c16@0:8  imp=0x7ffb04501ee8
    - encodeStartDoWhile  : v16@0:8  imp=0x7ffb04501e4d
    - encodeStartIf:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffb04501f20
    - encodeStartWhile:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffb04501ec8
    - endEncoding  : v16@0:8  imp=0x7ffb04500eb0
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb04501c69
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb04501bb8
    - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ffb04501d91
    - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ffb04501d42
    - newKernelDebugInfo  : @16@0:8  imp=0x7ffb04501aa9
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb04501deb
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb04501079
    - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb045011c7
    - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb04501148
    - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb045012bf
    - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb04501208
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb045010ba
    - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb04501186
    - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb045012fd
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb04501061
    - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb0450161e
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb045013bc
    - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0450143a
    - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb04501454
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb045013d6
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb04501624
    - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb04501639
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0450133e
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04501358
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb04501605
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb04501587
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb045015a1
    - updateFence:  : v24@0:8@16  imp=0x7ffb04501a79
    - useHeap:  : v24@0:8@16  imp=0x7ffb04501b45
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb04501ac9
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb04501ae4
    - waitForFence:  : v24@0:8@16  imp=0x7ffb04501a91
    - setFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ffb04501509
    - setFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04501523
    - getUserRequestedSampleLocations  : Q16@0:8  imp=0x7ffb0450202c
    - encodeEndDoWhile:offset:  : c32@0:8@16Q24  imp=0x7ffb04501e62
    - encodeStartIf:offset:  : v32@0:8@16Q24  imp=0x7ffb04501f01
    - encodeStartWhile:offset:  : v32@0:8@16Q24  imp=0x7ffb04501ea9
    - getCommandEncoder  : ^v16@0:8  imp=0x7ffb045018d9
    - getEncoderType  : i16@0:8  imp=0x7ffb04501f6e
    - getSampleListHeadTail  : ^{TelemetryEncoderNode=^{TelemetryEncoderNode}II^{TelemetrySampleList}^{TelemetrySampleList}}16@0:8  imp=0x7ffb04502017
    - getTelemetryPointer  : ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{CommandStreamPrimary}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8  imp=0x7ffb04501f79
    - initWithCommandBuffer:stateDescriptor:isConcurrentDispatch:  : @36@0:8@16^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b1b1b1b1b3})}24B32  imp=0x7ffb04500c51
    - telemetrySample:syncBefore:sampleNow:  : v32@0:8^v16I24I28  imp=0x7ffb04501f8d

## MTLIGAccelCounter : MTLCounterInternal

- address: 0x7ffb43406530  ro: 0x7ffb40f777f8
- instance size: 24  ivar start: 24  flags: 0x0
  instance methods (1):
    - initWith:description:  : @32@0:8@16@24  imp=0x7ffb044fa339

## MTLIGAccelCounterSet : MTLCounterSetInternal

- address: 0x7ffb43406580  ro: 0x7ffb40f778b0
- instance size: 40  ivar start: 32  flags: 0x0
  ivar _structType : @"NSString" @ 32 (size 8)
  instance methods (2):
    - getCounters  : @16@0:8  imp=0x7ffb044fa415
    - initWith:counters:structType:  : @40@0:8@16@24@32  imp=0x7ffb044fa390

## MTLIGAccelDevice : MTLIOAccelDevice

- address: 0x7ffb43406300  ro: 0x7ffb40f750e0
- instance size: 55968  ivar start: 54368  flags: 0x4
  ivar hwInfo : {IntelHwInfoRec="hwCapsInfo"{_IntelHwCapsInfo="fRevisionID"I"fRevisionID_PCH"I"fDeviceID"I"fDeviceID_PCH"I"fGpuSku"I"fExecutionUnitCount"I"fPixelShaderMinThreads"I"fPoshShaderMaxThreads"I"fVertexShaderMaxThreads"I"fHullShaderMaxThreads"I"fDomainShaderMaxThreads"I"fGeometryShaderMaxThreads"I"fPixelShaderMaxThreads"I"fPixelShaderMinThreadsReserved"I"fMaxPixelShaderDispatchers"I"fPixelShaderDispatchers"I"fMaxFrequencyInMhz"I"fMinFrequencyInMhz"I"fNumSubSlices"I"fSubSlicesDisabled"I"fNumSlices"I"fL3CacheSizeInKb"I"fL3BankCount"I"fMaxFillRate"I"fMaxEuPerSubSlice"I"fDisplayTileMode"I"fNumThreadsPerEU"I"fMinThreadsPerPSD"I"fMaxThreadsPerPSD"I"fMaxFillRatePerSlice"I""{?="fHasEDRAM"b1"fSliceShutdown"b1"fCanSampleHiZ"b1}"fTimestampFreq"I}"waTable"{_WA_TABLE="WaKeepAuxPGEnabledAfterHPD"b1"WaEnableTypeCAuxPGForLegacyHdmi"b1"WaIncreaseDefaultTLBEntries"b1"WaDisSvClkGating"b1"WaDisable_MASF_ClkGating"b1"WaDisable_ISC_ClkGating"b1"WaDisable_VFE_ClkGating"b1"WaDisable_Clipper_ClkGating"b1"WaDisable_VF_ClkGating"b1"WaDisable_GS_ClkGating"b1"WaTempDisableDOPClkGating"b1"WaDisable_RCPH_RCC_RCZ_ClkGating"b1"WaDisable_ECOSKPD_Chicken_Bits"b1""b0"Wa1280Cursor"b1"WaSyncFlush"b1"Wa1stBlt"b1"WaSetupBlt"b1"WaTextImmBlt"b1"WaFlipStatus"b1"WaIIRReadEnable"b1"WaIsrFlipStatusRevert"b1"WaUserToggleIir"b1"WaDisableAsynchMMIOFlip"b1"WaNonPipelinedStateCommandFlush"b1"WaIlkEnableBothDispAndSPR"b1"WaLoadHDCPKeys"b1"WaExtendedWaitForFlush"b1"WaBitBashingForILKHDCP"b1"WaBitBashingForILKEDID"b1"WaReadAksvFromDebugRegs"b1"WaDPHDMIBlankOutIssueOnSamePort"b1"WaPruneModeWithIncorrectHsyncOffset"b1"WaEnablePartialDPSFeatures"b1"WaEnableIPLLinkLaneReversal"b1"WaSDVORxTerminationWA"b1"WaStrapStateInvalidforeDPifDisabled"b1"WaIPLPLLandDPLLRecoveryWA"b1"WaDisablePF3BeforePipeDisable"b1"WaeDPPLL162MhzWA"b1"WaEnableVGAAccessThroughIOPort"b1"WaIlkFlipMMIO"b1"WaEnableDPIdlePatternforOnlyx4Lane"b1"WaDisableRgbToYuvCSCInCenteredMode"b1"WaYuvToRgbCSCConversionDisable"b1"WaEnableClockGatingForMiWaitForEvent"b1"WaEnableVDIPerformanceChickenBits"b1"WaSimDisableVblankInterrupt"b1"WaConvertAlphaToXORCursorForxvYCC"b1"WaGTContextSaveIssue"b1"WaForceVDD"b1"WaSNBA0VSwingPreEmphasisSelect"b1"WaSNBA0FDITxPLLOn"b1"WaSNBIPLLaneCountSwitch"b1"WaGTRbRvSyncIssue"b1"WaGTRbsyncReadIssue"b1"WaSaveLastRingObj"b1"WaUseStaticWMLatencyValues"b1"WaDisableeDPAfterEnableFDIPLL"b1"WaEnableNullVSDPkt"b1"WaSyncFlushVTDFix"b1"WaFDITrainLink"b1"WaFDIAutoLinkSetTimingOverrride"b1"DisableSpritePassThroughMode"b1"WaFP16GammaEnabling"b1"WADP0ClockGatingDisable"b1""b0"Wa2DNegativeStart"b1"WaNoAsyncFlip"b1"WaBatchBufferForWaitOnEvent"b1"WaOvlFastHDownScale"b1"WaOverlayPitch"b1"WaEnableVblank"b1"Wa2ndSpritePanning"b1"WaOvHunitCounter"b1"WaOvlPipeSwitching"b1"WaPackedtoPlanar"b1"WaDisableDdbmunitClkGating"b1"WaDisableSpriteClkGating"b1"WaSpriteAsOverlay"b1"WaNoAsyncFlip180degree"b1"WaToggleRenderClockThrottle"b1"WaDisableOverlayFlipsInAwayMode"b1"WaProgramDisplayPlaneWMforSprite"b1"WaHas2CSLStubDisplay"b1"WaDisableYTileForS3D"b1"WaSKLDPAfeOverride"b1"WaKBLDPAfeOverride"b1"WaHDMIVswingChickenBitOverride"b1""b0"WaOCLDisableMaxThreads"b1"WaOCLDisableBarriers"b1"WaOCLDisableImageWrites"b1"WaOCLDisableA64Messages"b1"WaOCLLimitCurbeSize"b1"WaOCLAddMSFlushForPreemption"b1"WaOCLEnableFMaxFMinPlusZero"b1"WaOCLUseLegacyTiming"b1"Wa_2006645518"b1"WaCohPWmergeDisable"b1"WaMaskUnmaskRegisterWriteForMBOinFlip"b1"WaEnsureLP7WMInPSR2"b1"WaDisableL3ErrorDetectionHangOnError"b1"WaOCLGAMRepeaterBug"b1"WaEnablePooledEuFor2x6"b1""b0"WaStallBeforePostSyncOpOnGPGPU"b1"WaForceCsStallOnTimestampQuery"b1"WaForceCsStallOnTimestampQueryOrDepthCount"b1"WaForceRCPFEHangWorkaround"b1"WaMSFWithNoWatermarkTSGHang"b1"WaAtomicFlushOnInterfaceDescriptor"b1"WaHwzFlushStrDword"b1"WaDisableSecondLevelVertexCache"b1"WaDisableHwbClockGating"b1"WaDisableDagRounding"b1"WaHwbRingSize"b1"WaBorderColorChromaKey"b1"WaMixedModeForceRead"b1"Wa4DTextureCoordinates"b1"WaMixedModeLinear"b1"WaZBiasUseVtxTransform"b1"WaAsyncMMIOBusyWait"b1"WaFlushGWB"b1"WaEndSceneNoPrimitives"b1"WaConfirmHWBOOM"b1"WaAsyncEndSceneBPLCorrupt"b1"WaFastClearContextSwitch"b1"WaHWBExpandOBR"b1"WaIndexVertexNOP"b1"WaIndirectVerticesPRB"b1"WaHWBStaleSlowState"b1"WaDisableA2R10G10B10Target"b1"WaDisbaleIndirectLoadWideMode"b1"WaZoneInitCorruption"b1"WaFlushGWBOnBPLReset"b1"WaOneOverW"b1"WaIdleRingForSyncFlush"b1"WaWIZSingleSubspanDispatch"b1"WaDisable_RenderCache_OperationalFlush"b1"WaEnable_BugFix_RCCAllocation"b1"WaDisable_Suppress_CacheableIndicator"b1"WaDisable_WIZUnit_ScratchSpace"b1"WaStateless_Accesses_Allowed"b1"WaMiSetContext_Hang"b1"Wa_StateBaseAddress_Hang"b1"WaDisable_TexturesOnlyForA0"b1"WaDisable_Trickle_Feed"b1"WaDisableHWBAutoReportHead"b1"WaRestoreInhibit"b1"WaEnableMTConstantReadFix"b1"Wa_MI_SET_CONTEXT_Hang"b1"WaDisableStencilBufferTestOnStencilBufferDisable"b1"WaDontTurnOffCRClkInCStates"b1"WaNoopHWContextLoadRegImm"b1"WaPPGTTSteeringRegisterPresent"b1"WaVSHWBug_Option1_DisableVertexCache"b1"Wa_CS_URB_STATE_Hang"b1"WaUseMediaEngineForPaging"b1"WaInitAuxBuffersToTiled"b1"WaDisableRenderCachePipelinedFlush"b1"WaTimedSingleVertexDispatch"b1"WaDisableFastClear"b1"WaDisableHiZ"b1"WaGTDisableHiZ"b1"WaDisableHiZMSAAPerPixelLineAAEnabled"b1"WaDisableFastClearYOffsetNonX4Aligned"b1"WaDepthStallAfterFastClear"b1"WaVertexShader96And128CacheEntries"b1"WaClampSamplerArrayIndex"b1"WaSampleSeparateStencil"b1"WaForce8PSThreads"b1"WaLimitWmMaxNumThreads"b1"WaDisablePerPixelMSAA"b1"WaDisableAlphaToCoverage1x"b1"WaDisableAlphaToCoverage4x"b1"WaLd2dmsSurfaceArrayOfSize1"b1"WaDisableAlphaToCoverageDither"b1"WaForcePushConstantEvenReadLength"b1"WaDisableSQRORDClockGating"b1"WaCorrectionForCosine0"b1"WaDisableHeaderBypassForPSDepthOutput"b1"WaForceHeaderForKillPixInstructions"b1"WaDecomposePowToLogMulExp"b1"WaCSStallOnAllPipeControls"b1"WaMultisampledArrays"b1"WaDisable128bppRTClears"b1"WaGsPsdHang"b1"WaForceThreadSwitchWhenUpdateMRFBeforeSend"b1"WaFlushAfterPerspectiveDivideStateChange"b1"WaDisableSampleFromStencil"b1"WaReadAfterWriteHazard"b1"WaDisableMadSrc0Replicate"b1"WaSamplerChannelDisables"b1"WaSFCorruption"b1"WaCsStallBeforeStateCacheInvalidate"b1"WaCsStallAtEveryFourthPipecontrol"b1"WaUAVTypedWriteOverlapping"b1"WaUAVTypedReadOverwritesAllDestChannels"b1"WaPSInvocation"b1"WaUseOnlySIMD8UntypedRead"b1"WaDisableMscWithGS"b1"WaSurface3DForceHorizontalAlignment4"b1"WaUVoffsetToZeroForLd2dms"b1"WaMsaaDisableMinArrayOffset"b1"WaEnableAllCubeFacesForNonCubeSurfaces"b1"WaFlushStateCacheOnDepthRangeChange"b1"WaPerThreadScratchSpaceInGPGPUIncrease"b1"WaUseFDP3InsteadOfFDP2"b1"WaApplyAbsToFrcInstruction"b1"WaForPlusInfRoundingModeFrcInstruction"b1"WaDsNeedMoreThan138UrbHandlesAllocated"b1"WaEmulateIBFEInstrucion"b1"WaCsStallBeforeWriteCacheFlush"b1"WaShaderCalculateResourceOffsets"b1"WaUseThreadPayloadCompression"b1"WaEnableTransformedVerticesHWClipping"b1"WaDisableHiZPlanesWhenMSAAEnabled"b1"WaUnlitCentroidInterpolation"b1"WaDisableMcsForSINTFormat"b1"WaAddCallToEOTEnabled"b1"WaAlignDrawScissorRectTo2x2MSAA"b1"WaTimestampMaskDefectiveBits"b1"WaDX9MSAARasterization"b1"WaZeroUnusedSampleDGradientsParameters"b1"WaAlphaToOneOGL"b1"WaDisableMsaaFastClear"b1"WaDisableMcsFastClear"b1"WaDummyRenderForAdderIssue"b1"WaROBUnitVertexCorruption"b1"WaOGLGSVertexReordering"b1"WaOGLGSVertexReorderingTriStripAdjOnly"b1"WaGsvEnableSWTurbo"b1"WaGsvDisableTurbo"b1"WaGatherEUTimestampDispersion"b1"WaXScaledFormatConversion"b1"WaCMPInstFlagDepClearedEarly"b1"WaForceUAVOnlyToFalse"b1"WaAlphaCompareAlwaysWhenAlphaTestDisabled"b1"WaScalarAtomic"b1"WaVSThreadDispatchOverride"b1"WaL3UseSamplerForLoadDualConstant"b1"WaL3UseSamplerForVectorLoadScatter"b1"Wa1DSurfaceSIMD4x2ArrayIndexInRAddress"b1"WaIndexBufferOffsetOverflow"b1"WaBreakSimd16TernaryInstructionsIntoSimd8"b1"WaGSPullModelForPatchlistInputTopology"b1"WaGSSingleDispatchModeForTriangleInput"b1"WaForceSIMD8ForBFIInstruction"b1"WaDisable4x2SubspanOptimization"b1"WaBreakSimd16InstWhenAccIsUsedIntoSimd8"b1"WaSendMiFlushAfterMediaStateFlush"b1"WaAvcCabacDistortionBasedMinQp"b1"WaEnableDummyMovInGpgpuContextSave"b1"WaClearNotificationRegInGpgpuContextSave"b1"WaGrfDepClearOnOutstandingSamplerInGpgpuContextSave"b1"WaStoreAcc2to9InAlign16InGpgpuContextSave"b1"WaGrfDependecyClearInGpgpuContextRestore"b1"WaRestoreFCandMSGRegistersFromUpperOword"b1"WaRestoreFC4RegisterDW0fromDW1"b1"WaRestoreFc0RegistersWithOffset"b1"WaGrfScoreboardClearInGpgpuContextSave"b1"WaClearFlowControlGpgpuContextSave"b1"WaClearCr0SpfInGpgpuContextRestore"b1"WaDisableDbg0Register"b1"WaDisableRSBeforeBTPoolDisable"b1"WaUseRSChickenFor3DMidBatchPreempt"b1"WaNotifRegSwapInGpGpuContextRestore"b1"WaStoreSlmOffsetInSRDuringGpGpuPreemption"b1"WaSampleGCToSampleLC"b1"WaResetMSAAStates"b1"WaCMPInstNullDstForcesThreadSwitch"b1"WaCMPInstNullDstBreaksR0Scoreboarding"b1"WaVSPreventFullTrackingFifo"b1"WaVFInvalidate"b1"WaForceHeaderForDualSourceBlendHi"b1"WaFixedFormatConversion"b1"WaForceHSPullModel"b1"WaPreventHSTessLevelsInterference"b1"WaAvoidDomainShaderCacheStall"b1"WaIndirectDispatchPredicate"b1"WaSetTriLinearFilterForLODPreclamp"b1"WaCSScratchSpaceSize"b1"WaCSNoWayToLimitScratchSpace"b1"WaInsertNopToHaltDestination"b1"WaForceL3Serialization"b1"WaHizAmbiguate8x4Aligned"b1"WaHizAmbiguateRequiredNonAlignedBeforeRender"b1"WaFlushWriteCachesOnMultisampleChange"b1"WaForceTypeConvertF32To16ToAlign1"b1"WaAdditionalMovWhenSrc1ModOnMulMach"b1"WaForceMulSrc1WordToAlign1"b1"WaDoNotPushConstantsForAllPulledGSTopologies"b1"WaCallForcesThreadSwitch"b1"WaThreadSwitchAfterCall"b1"WaDisableSIMD32PixelShaderDispatchFor2xMSAA"b1"WANOPBeetweenIndirectAdressingAndBranch"b1"WaDX9MSAAonDX10HW"b1"WaInvalidateAndHDCDeadlock"b1"WaL3WriteIncomplete"b1"WaMiUrbClearAfterMiSetContext"b1"WaForceNonZeroSBEOutputAttributeCount"b1"WaScoreboardStallBeforeStateCacheInvalidate"b1"WaDoNotUseMIReportPerfCount"b1"WaUseOaReportTriggersForQuery"b1"WaForceClearBindingTableEntries"b1"WaLimitMaxPSThreadsToPhysical"b1"WaLimitMaxHSUrbHandles"b1"WaA32StatelessMessagesRequireHeader"b1"WaNoA32ByteScatteredStatelessMessages"b1"WaNearestFilterLODClamp"b1"WaSingleSubspanDispatchOnAALinesAndPoints"b1"WaLSLMAddressDisable"b1"WaPipelineFlushCoherentLines"b1"WaDisableAuxCCSForMRTBlend"b1"WaUrbAtomics"b1"WaFlushOpOnCSStall"b1"WaPSRandomCSNotDone"b1"WaDCFlushOnL3CacheConfig"b1"WaLimitSLMSizeTo16KBOnA0"b1"WaLimitSLMSizeTo8KBOnB0"b1"WaBasicCompilationForDPInstructions"b1"WaHalfFloatSelNotAllowedWithSourceModifiers"b1"WaLowPrecWriteRTOnlyFloat"b1"WaBreakF32MixedModeIntoSimd8"b1"WaDisableDSDualPatchMode"b1"WaDispatchGRFHWIssueInGSAndHSUnit"b1"WaDisallow64BitImmMov"b1"WaDisallowDFImmMovWithSimd8"b1"WaDisableNoSrcDepSetBeforeEOTSend"b1"WaDstSubRegNumNotAllowedWithLowPrecPacked"b1"WaDisableSendsSrc0DstOverlap"b1"WaDisableSIMD16On3SrcInstr"b1"WaHeaderRequiredOnSimd16Sample16bit"b1"WaLodRequiredOnTypedMsaaUav"b1"AccWrEnNotAllowedToAcc1With16bit"b1"WaSendsSrc1Length0NotAllowed"b1"WaDisableEuBypassOnSimd16Float16"b1"WaDisableEuBypassOnSimd16Float32"b1"WaDisableThreadDispatchToEU0"b1"WaSrc1ImmHfNotAllowed"b1"WaReturnZeroforRTReadOutsidePrimitive"b1"WaCselUnsupported"b1"WaDisableDSCaching"b1"WaSubtract1FromMaxNoOfThreads"b1"WaSendColorCalcAndBlendStateTogether"b1"WaEmitVtxWhenOutVtxCntIsZero"b1"WaCsStallBeforeURBVS"b1"WaAlignIndexBuffer"b1"WaGuardbandSize"b1"WaRCCByteSharingDisableFor3DRT"b1"WaDisable4x2SubSpanOptimizationForDS"b1"WaFixCentroidInterpolationRTIR16X"b1"WaDisableIndirectDataForGPGPUWalker"b1"WaDisableIndirectDataAndFlushGPGPUWalker"b1"WaDisableIndirectDataForIndirectDispatch"b1"WaSendMediaStateFlushAfterGPGPUWalker"b1"WaDisableDeferredDeallocation"b1"WaDisablePushConstantHSGS"b1"WaEnableAllWriteChannelMask"b1"WaGather4WithGreenChannelSelectOnR32G32Float"b1"WaStateBindingTableOverfetch"b1"WaIncreaseL3CreditsForVLVB0"b1"WaUAVCoherency"b1"WAInsertNOPBetweenMathPOWDIVAnd2RegInstr"b1"WaCsStallBeforeEnabling3DstateHS"b1"WaCsStallBefore3DStateVS"b1"WaSendMiRsStoreDataImmBeforeRsSyncCommand"b1"WaB0ParityHangDisable"b1"WaDisableObjectLevelPreemptionDuringUAVDrawCall"b1"WaFlushBefore3DStateConstant"b1"WaSendExtraRSGatherConstantAndRSStoreImmCmds"b1"WaNoPreemptionWhenBarrierEnabled"b1"WaDisablePreemptionMMIOWhenBarrierEnabled"b1"WaAvoidRCZCounterRollover"b1"WaPreemptOnArbCheckOnly"b1"WaTSGStarvation"b1"WaInhibitPreemptionForOCLProfiling"b1"WaMediaStateFlushBeforePipeControl"b1"WaUAVDisableMinimumArrayElement"b1"WaDisableNonSlm"b1"Wa4x4STCOptimizationDisable"b1"WaEnableKernelDebugFeatureInHWUsingCsDebugMode1"b1"WaEnsureMemCoherencyBeforeLoadRegisterMem"b1"WaClearCCStatePriorPipelineSelect"b1"WaSendDummyVFEafterPipelineSelect"b1"WaSendMIFLUSHBeforeVFE"b1"WaDisableGunitClockGating"b1"WaSetMaskForGfxBusyness"b1"WaInvalidateROCacheOnCxtSwitch"b1"WaSetRbWaitForAsyncFlip"b1"WaDisableSDEUnitClockGating"b1"WaDisableMidBatchPreempt"b1"WaDisablePerCtxtPreemptionGranularityControl"b1"WaEnablePreemptionGranularityControlByUMD"b1"WaDisableSemaphoreAndSyncFlipWait"b1"WaClearSlmSpaceAtContextSwitch"b1"WaFlushCoherentL3CacheLinesAtContextSwitch"b1"WaPerCtxtBbInvalidateRoCaches"b1"WaSetPipeControlCSStallforGPGPUAndMediaWorkloads"b1"WaDisableFenceDestinationToSLM"b1"WaDisableLSQCROPERFforOCL"b1"WaForceMinMaxGSThreadCount"b1"WaAtomicsForceCoherency"b1"WaDisableLowPrecisionWriteRTRepData"b1"WAResetN0AfterRenderTargetRead"b1"WaDisablePreemptionOnSimd32"b1"WaSetDepthToArraySizeForUAV"b1"WaIndependentAlphaBlend"b1"WaSendPushConstantsFromBTP"b1"WaSendPushConstantsFromMMIO"b1"WaSendPipeControlWithProtectedMemoryDisable"b1"WaNullStateDepthBufferAsD16And2d"b1"WaAvoid16KWidthForTiledSurfaces"b1"WaDisableRsInPostRestoreWaBb"b1"WaInsertGSforConstInterpolatedTrailingVertex"b1"WaForceCB0ToBeZeroWhenSendingPC"b1"WaDefaultCrossAndSubSliceHashingForSimplePS"b1"WaPipeControlBeforeGpgpuImplicitFlushes"b1"WaEnableDSCacheWorkAround"b1"WaSampleOffsetIZ"b1"WaFlushHangWhenNonPipelineStateAndMarkerStalled"b1"WaDisablePreBlendColorClampForR11G11B10_FLOAT"b1"WaDrawTrivialRejectPreemptHang"b1""b0"WaPcSlpcUseBxtGucBinaryVer1219"b1"WaDisableGafsUnitClkGating"b1"WaToEnableHwFixForPushConstHWBug"b1"Wa_220856683"b1"WaBlcOutputHighInverterPWMFreq"b1"Wa32bppWmWithFbc"b1"WaFbcAsynchFlipDisableFbcQueue"b1"WaFbcDisabledForOverlaySprite"b1"WaFbcLimitedTo1MBStolenMemory"b1"WaFbcOnlyForNativeModeOnLFP"b1"WaFbcOnly1to1Ratio"b1"WaFbcDisableDpfdClockGating"b1"WaFbcDisable"b1"WaFbcDisableDpfcClockGating"b1"WaFbcFlickers"b1"WaDisableFbcOnFixedMuxless"b1"WaFbcWaitForVBlankBeforeEnable"b1"WaFbcNukeOn3DBlt"b1"WaFbcExceedCdClockThreshold"b1"WaFbcCdClkFreqTooLow"b1"WaFbcDisableRleCompressionForVTD"b1"WaIpsDisableOnCdClockThreshold"b1"WaFbcRequireStrideBeMultipleOfCompressionRatio"b1"WaFbcDisableOnCompressionRatio2Or4"b1"WaFbcDisableOnNonZeroPlanePosition"b1"WaFbcProgramYTileCbStrideRegister"b1"WaFbcProgramLinTileCbStrideRegister"b1"WaFbcInvalidateCompressedLines"b1"WaFbcTurnOffFbcWatermark"b1"WaFbcHighMemBwCorruptionAvoidance"b1"WaFbcWakeMemOn"b1"WaFbcSkipSegments"b1"Wa_1409120013"b1"WaFbcTurnOffFbcWhenHyperVisorIsUsed"b1"WaFbcNukeOnHostModify"b1"WaFbcPavpDisableDpfcClkGating"b1"WaFixR32G32FloatBorderTextureAddressingMode"b1"WaDisableIPS"b1"WaIpsWaitForPcodeOnDisable"b1"WaIpsDisableOnAsyncFlips"b1"WaPsrExitBlockedOnFbcNuke"b1"WaPsrDisableDpfcClkGating"b1"WaGsvGtFreq200MhzMultiple"b1"WaGsvBringDownFreqInRc6"b1"WaRSDisableOnA300Attack"b1"WaSkipDisplayPowerGating"b1"WaFbcEnableDuringAeroModeOnly"b1"WaFbcDontLimitCfbAllocationTo2K"b1"WaOvlSpriteCxSR"b1"WaDisableHpllOffDuringSr"b1"WaCxSRDisable"b1"WaCxSRUseFixedWmark"b1"WaCxSROnAndOffForVistaCursorSupport"b1"WaCxSRDisableDparbClockGating"b1"WaCxSRDisableHpllPowerDownForMedia"b1"WaCxSRDisableFBCWaterMark"b1"WaCxSRLimitFBCWaterMark"b1"waCxSRLimitFifo"b1"WaCxSRDisableDparbFix"b1"WaDelayFrameStart"b1"WaEmiBurstSizeMitigation"b1"WaCxSRDisableLp2Watermarks"b1"WaCxSRWmLatencyUnitIdentity"b1"WaSyncFlushWaitOnSyncFlushBit"b1"WaPsrUseSwCursor"b1"WaUseSwCursorInCommandMode"b1"WaPsrDisableFbcAndIps"b1"WaPsrForceUseLinkDisableMode"b1"WaRS2RenderRegReadHangBug"b1"WaRsForcewakeWaitTC0"b1"WaRsForcewakeDelayAckPoll"b1"WaRsForcewakeAddDelayForAck"b1"WaDisableMarkerFlow"b1"WaDisableMarkerFlow2"b1"WaRsConsecutiveOptimizedWrite"b1"WaRsUseTimeoutMode"b1"WaGsvAxSteppingRegisters"b1"WaGsvHighRingFreqScalingForUlt"b1"WaRsDontPollForAckOnClearingFWBits"b1"WaRC6PavpDisableDuringKeyExchange"b1"WaGsvLimitCpuTurboInRp0"b1"WaDPSTHistogramErrorTolerance"b1"WaRsDisplayPMReq"b1"WaRsPkgCStateDisplayPMReq"b1"WaRsRCSIdleBlockedInPSMI"b1"WaRsForceSingleThreadFW"b1"WaRsDisableDecoupledMMIO"b1"WaRsClearFWBitsAtFLR"b1"WaSyncSameMMIORegAccess"b1"WaRsDoubleRc6WrlWithCoarsePowerGating"b1"WaRsDisableCoarsePowerGating"b1"WaRsDisableRenderPowerGating"b1"WaFidMismatch"b1"WaDpstDisableDlcdGating"b1"WaIpsEnableOutsideOfVblankRegion"b1"WaIpsEnableOnMediaPlaybackOnly"b1"WaIpsDisableOnPaletteAccess"b1"WaUsePipeAFlipTimestamp"b1"WaTurboEnergyCounterMask"b1"WaRc6Ppgtt"b1"WaLaceIEModeLUT"b1"WaLaceRAMGatedClockForLPDSTAutoIndexing"b1"WaLaceIEWriteDuringPSR"b1"WaDisablePwrmtrEvent"b1"WaDisableDPSTWhenPipeBandCActive"b1"WaSkipWOPCMSetupPavp"b1"WaEnableTiledResourceTranslationTables"b1""b0"WaDisableCpClockGating"b1"WaDisableReorderBuffer"b1"WaDisableL2CacheClockGating"b1"WaLowPriorityGracePeriodDisable"b1"WaMiBatchBuffer"b1"WaBlueCorruption"b1"WaClockGatingDisable"b1"WaDisableNearestTexelRound"b1"WaFBCSetupUseRing"b1"WaFBCSetStopCompOnModify"b1"WaFBCDisablePerAlvRev"b1"WaFBCWaitForVblankOnPlaneState"b1"WaDisableFBCPlanePipeSizeMismatch"b1"WaFlushGWBBeforeReads"b1"WaDisableSnoopOnCacheWriteCyl"b1"WaDisable36BitPhysAddress"b1"WaUpdateOnCacheLineBoundary"b1"WaUpdateBCSOnCacheLineBoundary"b1"WaDisableCSUnitClockGating"b1"WaEnablePhysAddrForMiInstr"b1"Wa_Disable_C0_Fix_For_Req_Perf"b1"WaDisableCrClkThrottlingDuringC2"b1"WaClearRingBufHeadRegAtInit"b1"WaForcePhysAddrForMiStoreDword"b1"WaDisIndStatePointersForSubmit"b1"WaDpst4DIETMultiplicativeMode"b1"WaDisableMediaReset"b1"WaRenderResetOnly"b1"WaDmaBufferPadding"b1"WAGPUResetPCIRead"b1"WaInitStopRenderWatchdogCounter"b1"WaMediaResetMainRingCleanup"b1"WaVcpClkGateDisableForMediaReset"b1"WaDisableVfeClockGating"b1"WaDisableEmUnitClockGating"b1"WaDisableStcUnitClockGating"b1"WaDisableMtmUnitClockGating"b1"WaDisableHizUnitClockGating"b1"WaDisableSamplerL2L1BandwidthPerformance"b1"WaDisableTDSandwichDispatchMode"b1"WaDisableNonLRAReplacementPolicy"b1"WaDisableRCZMUnitClockGating"b1"WaDisableVS0MUnitClockGating"b1"WaDisableSFMUnitClockGating"b1"WaIlkMariUnitOverrun"b1"WaIlkFlushAfterMiSetContext"b1"WaDoNotInhibitDepthCacheFlush"b1"WaPipeControlISCFlushDisable"b1"WaDisableSVSMUnitClockGating"b1"WaDoNotUseSingleThreadGSMode"b1"WaFlushBeforeGSDisabled"b1"WaDisableHiZNonPromoted"b1"WaNoCubeCornerAddressMode"b1"WaIlkEnableDisableSuspendFlush"b1"WaRestrictURBWriteMsgLength"b1"WaDisableConstantCacheDualScattered"b1"WaDisableConstantCache"b1"WaNoPipelinedURBFenceChange"b1"WaDisableStcLraEviction"b1"WaSendPipelinedStateWithPsPushConstants"b1"WaDisableGsDwordScatteredWrites"b1"WaFlushStateCacheOnViewportScissorEnable"b1"WaSendAllDepthState"b1"WaCsStallPriorToDepthState"b1"WaDepthStallAfterAnyPSState"b1"WaSendPipeControlBeforePushConstantUpdate"b1"WaPixelShaderKillPixelHang"b1"WaDepthBiasCsStall"b1"WaValign2For96bppFormats"b1"WaValign2ForR8G8B8UINTFormat"b1"WaFlushBefore3DPrimIfTopologyFilterEnabled"b1"WaDummyRenderForAdderIssueXP"b1"WaB2BPipeControlFlush"b1"WaLimitGsUrbToTop256kb"b1"WaDisablePSDDualDispatchEnable"b1"WaSystemThreadCacheFlushEnabled"b1"WaVSRefCountFullforceMissDisable"b1"WaDSRefCountFullforceMissDisable"b1"WaSampleCChickenBitEnable"b1"WaAvoidPMAStall"b1"WaDisablePixelBackendOptimization"b1"WaSetCacheModeForVLV"b1"WaDisableGunitPFIClkGating"b1"WaGtWakeFifoManagement"b1"WaGsvRC0ResidencyMethod"b1"WaUseMediaScratchRegister"b1"WaPsdDispatchEnable"b1"WaEnableGunitDisplayInterruptMask"b1"WaDividePSInvocationCountBy4"b1"WaSbeConservativeCacheMode"b1"WaCPUPushConstants"b1"WaAvoidPMAStallA0Conditionals"b1"WaUseOnlySIMD8PixelShaderDispatchForMSAA"b1"WaSendLRITwice"b1"WaAvoidStcPMAStall"b1"WaAvoidStcPMAStallShaderFiltering"b1""b0"WaHDCL3Deadlock"b1"WaIommuPendingInvalidationHang"b1"WaIndexBufferBoundsCheck"b1"WaMediaResetBeforeFullReset"b1"WaDisableOverlayDSQualityFix"b1"WaDisableEUInstructionPrefetch"b1"WaSpriteRegisterUpdateViaMMIO"b1"WaAlignMIReportPerfCount"b1"WaDisableASModeReplayFifo"b1"WaEnablePAVPLiteByPAVPCOverwrite"b1"WaPAVPReadNonExistentDisplayRegister"b1"WaPAVPPreventUnsolicitedAttackDetection"b1"WaPavpClearAppIdRegisterDueToError"b1"WaEnableSpriteBUpdateForUnderflowFix"b1"WAWakeVCRDuringCSProtectionOnAndOffReq"b1"WADisplayTriggerAESKeyExpansion"b1"WaDisableSpriteDestColorKey"b1"WaDisableD3D9OverlayScaling"b1"WaAlignBltUpdateGttCmdHeader"b1"WaMediaResetSpecialSequence"b1"WaWakeUp3DForRs2"b1"WaDisplayFlipAWaitAFlipBWaitB"b1"WaInsertFlushBetween3DOverlappingBlts"b1"WaDisableRc6OnWaitForEvent"b1"WaEnableAllByteWritesForLRI"b1"WaAlwaysClearIndirectStatePointersDisable"b1"WaLoadDummyCB2"b1"WaEnableLRIPostedOverrideBit"b1"WaL3RowRedundancyUnavailable"b1"WaL3ErrorRegistersInHwContext"b1"WaAdditionalMiUserIntCmdNeeded"b1"WaPSMIHandlerSemaphore"b1"WaTerminatePAVPSessionsOnSoCS0ixEntry"b1"WaInjectFlushInB2BFastCopyBlts"b1"WaAllowAsyncMMIOFlips"b1"WaDisableCtxRestoreArbitration"b1"WaDisableWaBBUse"b1"WaDisableOcaLogging"b1"WaForceL3LlcCoherencyInDescriptor"b1"WaPipeControlUpperDwordCorruption"b1"WaUseGfxModeFor3DPreemptionGranularity"b1"WaUsePseudoL3AddressingScheme"b1"WaAllowUmdToEnableL3CycleThruZTLB"b1"WaAllowUmdToModifySamplerMode"b1"WaAllowUMDToModifyHDCChicken1"b1"WaAllowUMDToModifyHalfSliceChicken2"b1"WaAllowUMDToModifyHalfSliceChicken7"b1"WaEnableStateCacheRedirectToCS"b1"WaAllowUMDToModify3DPrimitiveExtParam"b1"WaBindlessSamplerStateBoundsCheckingDefeature"b1"WaDisableGatherAtSetShader"b1"WaDisableGatherAtSetShaderCommonSlice"b1"WaAvoidBackToBackIdAndCurbeCommandsViaPipeControl"b1"FtrEnableFastAnisoL1BankingFix"b1"WaDisableRc6Wabb"b1"WaDisableBlitterFbcTracking"b1"WaDisableI2mCycleOnWRPort"b1"WaThrottleEUPerfToAvoidTDBackPressure"b1"WaDisableEnhancedSBEVertexCaching"b1"WaToggleSubsliceEnableBitsToClearCam"b1"WaDisableReplayBufferBankArbitrationOptimization"b1"WaPerDmaStallRcsForPocsCompletion"b1"WaPerDmaStallPocsForRcsCompletion"b1"WaSarbUnitClockGatingDisable"b1"Wa_1604370585"b1"WaAllowUMDToControlCoherency"b1"WaWatchDogTimerEnabledByUMD"b1"Wa_1604366864"b1"Wa_1405779004"b1"Wa_220166154"b1"WaDisCtxReload"b1"WaProgramMgsrForL3BankSpecificMmioReads"b1"Wa_1406463099"b1"WaSkip16thBindingTableIndices"b1"WaForceRenderingEnabled"b1"WaEnableFFSyncWithOutAllocate"b1"WaDisableDiscardAdjacency"b1"WaDePipelineReadFlushes"b1"WaDisableBindingTableSamplerCountPrefetch"b1"WaIncorrectSampleInfoSampleCount"b1"WaIncorrectSampleInfoPaletteIndex"b1"WaCubesAreNot2DArray"b1"WaFlushOnMaxNumberClipperThreadsChange"b1"WaEnableForceWakeForRc6WaBb"b1"WaDuplicateMiDisplayFlip"b1"WaDisablePreservingDenormsInPixelBackend"b1"WaSampleLPerformance"b1"WaWGFVertexBufferMaxIndex"b1"WaNullVertexBufferWhenZeroSize"b1"WaFlushBetweenBindingTablePointers"b1"WaHizCorruptionRenderArbWriteMaskDisable"b1"WaDisableFastClearFor16bpp"b1"WaSetNoOverlapBltCaps"b1"WaDisable128bppCopyBlt"b1"WaForceWindowerMinThreadsTo6"b1"WaUsePostSyncOpWithROCacheFlushPipeControl"b1"WaDisableRHWOOptimization"b1"WaLimitMaxGSThreads"b1"WaToggleDepthStallOnDepthWrite"b1"WaDisableVertexShaderPushConstants"b1"WaDisablePixelShaderPushConstants"b1"WaDropZEvictions"b1"WaLimitEusTo5ThreadsWhenSystemThreadPresent"b1"WaDisableRCZWatermark"b1"WaDisableHizNoDepthTestWrite"b1"WaDisableVfFix"b1"WaTlbInvalidateStoreDataAfter"b1"WaTlbInvalidateStoreDataBefore"b1"WaDisableAsyncFlipPerfMode"b1"WaEnableUrbDataShuffleMode"b1"WaDisableBlbUnitClkGating"b1"WaLimitAllowedPsThreadDependencies"b1"WaSurfaceStateBaseDwordAlignment"b1"WaVcsBcsQwordWriteCacheLineAlignment"b1"WaPipeControlBeforeWmMaxThreadCountChange"b1"WaNopWithIdWriteAfterLastFlush"b1"WaDisableDisplayFetchStrideStretching"b1"WaDapOneStateCacheLookUp"b1"WaChickenReadModifyWrite"b1"WaExtendedStateSaveRestoreAlwaysEnable"b1"WaDisableVFUnitClockGating"b1"WaDisableSOUnitClockGating"b1"WaDisableSFUnitClockGating"b1"WaDisableRCCUnitClockGating"b1"WaDisableSCUnitClockGating"b1"WaDisableIZUnitClockGating"b1"WaDisableRCPBUnitClockGating"b1"WaUseBlitterForPresent"b1"WaMbcDriverBootEnable"b1"WaReEnableInterrupts"b1"WaOverlaySynchViaVblank"b1"WaSendPipeControlBeforeNonPipelinedState"b1"WaSetCsStallPipeControlBeforeNonPipelinedState"b1"WaGTEnableMIFlush"b1"WaIdleBcsBeforeUpdateTail"b1"WaClearRenderResponseMasks"b1"WaGTSyncRegister"b1"WaDummyPipelinedStateBeforeIspDisable"b1"WaDisableCacheabilityControl"b1"WaSlowFenceIdPropagation"b1"WaHardcodeMediaResetTimerClkFreq"b1"WaEnableContinueAfterPageFault"b1"WaTileWalkYIsInvalidWhenNotTiled"b1"WaSampleinfoForUnboundTextures"b1"WaMSAABandwidthOptimization"b1"WaDisableSampleLPerfFix"b1"WaDisableDopClockGating"b1"WaDisableRowChickenDopClockGating"b1"WaDisableFfDopClockGating"b1"WaDisableCSUnitLevelClockGating"b1"WaEnableFlushTlbInvalidationMode"b1"WaBCSVCSTlbInvalidationMode"b1"WaStripsFansDisableFastClipPerformanceFix"b1"WaDisableVcsIdleWhileWritingTp"b1"WaDisableEuUnitClockGatingForOA"b1"WaVerticalAlignment4Power2"b1"WaCSStallBefore3DStateGSEnableToggle"b1"WaDisableVDSUnitClockGating"b1"WaRevertDopClockGateFix2"b1"WaRevertAsynchFlushFix"b1"WaDisableTDLUnitClockGating"b1"WaFlushPipelineBeforeStreamOutState"b1"WaForceAllSOLDecls1Dword"b1"WaSendAllSOLDecls"b1"WaPostSyncOpBeforeVSState"b1"WaEnableEwaLodOnlyForAniso"b1"WaDisableEarlyCull"b1"WaFlushAfterCubeTexCordClamp"b1"WaRSPushConstantCoherencyBug"b1"WaRSStoreDataImmDeadlock"b1"WaDisablePerfMonGathering"b1"WaReportPerfCountUseGlobalContextID"b1"WaForcePcBbFullCfgRestore"b1"WaDisableNonPresentRenderTargetChannels"b1"WaFixRenderSyncFlush"b1"WaSetupGtModeTdRowDispatch"b1"WaPutSRMBetweenBackToBackLRIForDisplayReg"b1"WaGSNoDualModeWhenPrimId"b1"WaBarrierGrfReturnOffset"b1"WaPreservePayloadR0"b1"WaWaitForRingIdleIndicatorBeforeSyncFlush"b1"WaIgnoreRingIdleIndicator"b1"WaDisableVertexFifo"b1"WaSMLimitPresentDmaBufferSize"b1"WaForTogglingDopClkGatingBit"b1"WaSetIspCounterToNonZeroBeforeCsRingEnable"b1"WaDisableL3Bank2xClockGate"b1"WaInsertNoopAfterMiWaitForEvent"b1"WaDisableEUInstructionShootdown"b1"WaProgramMiArbOnOffAroundMiSetContext"b1"WaCatErrorRejectionIssue"b1"WaDisableBackToBackFlipFix"b1"WaDisplayPitchPowerOf2"b1"WaApplyL3ControlAndL3ChickenMode"b1"WaSendDummy3dPrimitveAfterSetContext"b1"WaDisableL3CacheAging"b1"WaDivideLLCHitsCounterBy16"b1"WaSaveVscRegisters"b1"WaDisableRCZUnitClockGating"b1"WaSerializeKmdDisplayAccess"b1"WaIssueContextSwitchBeforePreempt"b1"WaDisableVfePreemptionFix"b1"WaDisableRHWOOptimizationForRenderHang"b1"WaIVBInstrumentedVLV"b1"WaDisableDAPRHSClockGating"b1"WaDisableMidThreadPreempt"b1"WaDisableObjectLevelPreempt"b1"WaDisablePreemptionForVgt"b1"WaPostSyncOpBefore3DSTATEGS"b1"WaCSRUncachable"b1"WaFlushBefore3DSTATEGS"b1"WaSwitchSolVfFArbitrationPriority"b1"WaBBSNonPrivilegedBit"b1"WaAlternateSigKeys"b1"WaUseNoopClearBuffer"b1"WaDisableCCCheckIn2DPresentPath"b1"WaForceToNonPrivFifthRegisterNonFunctional"b1"WaDisableSamplerPowerBypassForSOPingPong"b1"WaLimitSizeOfSDEPolyFifo"b1"WaDisableSamplerPowerBypass"b1"WaDisableBcCentroidPerformanceOptimization"b1"WaInsertNOPViaChickenBit"b1"WaBlockMsgChannelDuringGfxReset"b1"WaForcePreemptWaitForIdleOnNonRcsEngines"b1"WaIncreaseTagClockTimer"b1"WaLRIToDEUnsupported"b1"WaDisableThreadStallDopClockGating"b1"WaDisableInstructionShootdown"b1"WaDisablePartialInstShootdown"b1"WaDisableGpGpuPreemptOnGt1"b1"WaControlPrimaryTLBUtilization"b1"WaDisableLiteRestore"b1"WaHdcDisableFetchWhenMasked"b1"WaSetVfGuardbandPreemptionVertexCount"b1"WaDisableTdsClockGating"b1"WaEnableVMEReferenceWindowCheck"b1"WaDisableContextRestoreSubsliceAck"b1"WaDisableCoherency"b1"WaEnableCoherencyHWFixes"b1"WaForceEnableNonCoherent"b1"WaForceSyncFlipWithVisibilityOff"b1"WaDisableGamClockGating"b1"WaDisDdbClkWhileProgVisibilityOn"b1""b0"DisableClockGatingForGucClocks"b1"WaProgramMgsrForCorrectSliceSpecificMmioReads"b1"WaEngineResetAfterMidThreadPreemption"b1"WaModifyVFEStateAfterGPGPUPreemption"b1"WaEnableuKernelHeaderValidFix"b1"WaEnableGoMsgToGAMDuringCPD"b1"WaEnableGoMsgAckDuringCPD"b1"WaGuCInitSramToZeroes"b1"WaEnableGuCBootHashCheckNotSet"b1"WaDisableGuCClockGating"b1"WaGuCForceFenceByTlbInvalidateReg"b1"WaGuCCopyHuCKernelHashToSramVar"b1"WaGuCDummyWriteBeforeFenceCycle"b1"WaGuCDisableSRAMRestoreDisable"b1""b0"WaCursor16K"b1"WaGWBFlushOnFenceChange"b1"WaGWBFlushOnGTTUpdateEvenViaGTTADDR"b1"Wa8kAlignforAsyncFlip"b1"Wa29BitDisplayAddrLimit"b1"WaForce1MBGTTSize"b1"WaIncreaseFixedSegSize"b1"WaVistaTempResourceWA"b1"WaAlignContextImage"b1"WaForceGlobalGTT"b1"WaReportPerfCountForceGlobalGTT"b1"WaOaAddressTranslation"b1"Wa2RowVerticalAlignment"b1"WaEnableRingHostMapping"b1"WaMfx2ndLevelBatchRingSizeAlign"b1"WaDisablePhysAddrBelow1MB"b1"WaMediaResetBeforePAVPCWrite"b1"WaPpgttAliasGlobalGttSpace"b1"WaClearFenceRegistersAtDriverInit"b1"WaPcmBase1MBGranularity"b1"WaRestrictPitch128KB"b1"WaAvoidLLC"b1"WaAvoidL3"b1"Wa16TileFencesOnly"b1"WaCacheHizBufferState"b1"WaL3ParitySupportDisable"b1"WaL3ParityInterruptUnmask"b1"WaEmulationSmartCacheFlush"b1"Wa32bitGeneralStateOffset"b1"Wa32bitInstructionBaseOffset"b1"WaLateL3ErrorInterrupts"b1"WaOAStatus2MemSelect"b1"Wa16MBOABufferAlignment"b1"WaL3ErrorHwHanging"b1"WaIommuUncoreUnavailable"b1"WaIommuCCInvalidationHang"b1"WaTranslationTableUnavailable"b1"WaExtIotlbInvHang"b1"WaL3IACoherencyRequiresIoMmu"b1"WaDisableIommuTEBit"b1"WaNoMinimizedTrivialSurfacePadding"b1"WaNoBufferSamplerPadding"b1"WaReusePteL3BitforSecurity"b1"WaDisableWTCaching"b1"WaSecureSegmentInPpgtt"b1"WaSetDVMSizeToStolenMemorySize"b1"WaAllPasidInvHang"b1"WaSurfaceStatePlanarYOffsetAlignBy2"b1"WaGttCachingOffByDefault"b1"WaEnableOnlyGpgpuCommandLevelPreemption"b1"WaCompressedResourceSamplerPbeMediaNewHashMode"b1"WaCompressedResourceDisplayNewHashMode"b1"WaCompressedResourceDisplayOldHashMode"b1"WaInPlaceDecompressionHang"b1"Wa_1207131307"b1"WaTouchAllSvmMemory"b1"WaIOBAddressMustBeValidInHwContext"b1"WaDisableKillLogic"b1"WaFlushTlbAfterCpuGgttWrites"b1"WaMsaa8xTileYDepthPitchAlignment"b1"WaDisableIommuAccessedDirtyBit"b1"WaDisableNullPageAsDummy"b1"Wa64kbMappingAt2mbGranularity"b1"WaUseVAlign16OnTileXYBpp816"b1"WaDisableRFOSelfSnoop"b1"WaDisableDynamicCreditSharing"b1"WaNoMocsEllcOnly"b1"WaGttPat0"b1"WaGttPat0WB"b1"WaGttPat0GttWbOverOsIommuEllcOnly"b1"WaAddDummyPageForDisplayPrefetch"b1"WaDisableSingletonEscape"b1""b0"WaRestore3DBufVarMpeg"b1"WaNo2ndLevelBatchBuffer"b1"WaForceAllocationToAperture"b1"WaDisableSuppressReconPicForNonRefPic"b1"WaAddMediaStateFlushCmd"b1"Wa8BitFrameIn10BitHevc"b1"WaVC1UnequalFieldHeights"b1"WaDisableLockForTranscodePerf"b1"WaInsertAVCFrameForFormatSwitchToJPEG"b1"WaDisableJPEGHSWNewFeatures"b1"WaJPEGHeightAlignYUV422H2YToNV12"b1"WaVC1DecodingMaxResolution"b1"WaParseVC1PicHeaderInSlice"b1"WaParseVC1FirstFieldPictureHeader"b1"WaParseVC1BPictureHeader"b1"WaAddVC1StuffingBytesForSPMP"b1"WaLinearMediaBlockAccess64BytePitchAlign"b1"WaLLCCachingUnsupported"b1"WaDisableMFXCryptoCopy"b1"WaDisableNonStallingScoreboard"b1"WaDisableNonStallingScoreboardBasedOnNumSlices"b1"WaResetVLineStrideInRenderCacheAfterMedia"b1"WaDisableMFX48bitAddressing"b1"WaUseVP8DecodePrivateInputBuffer"b1"WaDummyDMVBufferForMVCInterviewPred"b1"WaVeboxSliceEnable"b1"WaIs64BInstrEnabled"b1"WaIgnoreCSXRStateForWMProgramming"b1"WaDisableDSHEncryptionForWiDi"b1"WaSwWOPCMSetup"b1"WaProgramAppIDFor2VDBox"b1"WaAssumeSubblockPresent"b1"WaEnableDscale"b1"WaDisableGroupIDLoopSelect"b1"WaDisableHuCBasedDRM"b1"WaNeedHeightAlignmentForTiledYCaptureSurface"b1"WaLinearCaptureSurface"b1"WaSuperSliceHeaderPacking"b1""b0"WaProgramDpll"b1"WaADD2DetectBit"b1"WaTVDetect"b1"WaEnableSCWBPPeriodicFlush"b1"WaExtModeFSDOSBlankScreen"b1"WaTVEncoderDisable"b1"WaWaitForVBlankAfterTVDisableOREnable"b1"WaDisableCenteringDuringVGADisable"b1"WaDisableDynamicNormalWaterMark"b1"WaClosedCaptionHotplug"b1"WaSetCR17regAfterS3Resume"b1"WaDisableHPLLShutdown"b1"WaWaitForVSyncAfterPortEnable"b1"WaPF2ForDisplayPort"b1"WaDPHDMISupriousHpd"b1"WaEnablePFinMultiPlaneMode"b1"WaDPHDMIHpdEnable"b1"WaTVFullScreenHotUnplug"b1"WaRandomAnGeneration"b1"WaUse32BppForSRWM"b1"WaHDCPDoubleRead"b1"Wa9DotDisableinVGA"b1"WaHPDVrefValue"b1"WaDelayAfterSetDisplayStart"b1"WaEnablePF3ForInterlaced"b1"WaTurnDPOffAfterCPUPipe"b1"WaDisableESFVPwhenFBCisON"b1"WaClkGatingForEmbDPPortD"b1"WaUpdateFBCasPlaneStatusChanges"b1"WaWaitForVBBeforeEDPLLON"b1"WaEnablebyPassModePllForMIPI"b1"WaMipiDispShiftIssue"b1"WaMIPIDualLinkPixelOverlapCount"b1"WaEnableTxrequest_0"b1"WaMipiDPOUnitClkGateEnable"b1"WaAudioInactiveReset"b1"WaConvertorToPinMapping"b1"WaResetChickenBitForAutoLinkTrain"b1"WaPortWriteforAudioControllerinBIOS"b1"WaCheckforAudioPowerStateRegister"b1"WaCRCDisabledForMBO"b1"WaPsrSfuMaskSprite"b1"WaIsAudioControllerinLPSPWell"b1"WaForBlackFlashInMBOMode"b1"WaDisablePrimaryFlipsForMBO"b1"WaDisableLSPCONAuxTransactionInLSMode"b1"WaDoubleCursorLP3Latency"b1"WaEnableHDMI8bpcBefore12bpc"b1"WaFrameStartDelayWaForSDRRS"b1"WaHDCPDisable"b1"WaClearPSRReset"b1"WaS3DSoftwareMode"b1"WaDisableBwgTlbClockGating"b1"WaFdiRxMiscProgramming"b1"WaMPhyProgramming"b1"WaDisableVLVClockGating_VBIIssue"b1"WaOGLCubemapWrapModes"b1"WaHSWBorderColorCalculation"b1"WaIntegerTextureSamplingEmulation"b1"WaDisableTileWInRcc"b1"WaFastClearRegistersInPrivilegedList"b1"WaSpriteYUVOffset"b1"WaEnableVBlankForOnlyActivePipe"b1"WaEDPModeSetSequenceChange"b1"WaPartitionLevelClockGatingDisable"b1"WaVLVDPAudioEnable"b1"WaVLVPMCiCLK5WriteEnable"b1"WaClearArfDependenciesBeforeEot"b1"WaDisableMADMMacros"b1"WaPMICRegisterReadWrite"b1"WaDisable1DDepthStencil"b1"WaZeroOneClearValues"b1"WaZeroOneClearValuesAtSampler"b1"WaZeroOneClearValuesMSAA"b1"WaDisableCCSClearsIfRtCompressionEnabledInGT3"b1"WaDisableLosslessCompressionForSampleL"b1"WaHizAndClearedResourcesBoundToSamplerAtSameTime"b1"WaHizAndCompressedAtSamplerAtSameTime"b1"WaDisableSamplerL2BypassForTextureCompressedFormats"b1"WaSamplerTexCoordModeMirror"b1"WaDCFlushOnCacheInvalidate"b1"WaPCFlushBeforeRTCacheFlush"b1"WaResendURBWhenGSorHSGetsEnabled"b1"WaAuxRetryOnUnknownError"b1"WaAsyncFlipPow2Pitch"b1"WaDoubleFastClearWidthAlignment"b1"WaNoMMIOWhenPGOff"b1"WaRsNullConstantBuffer"b1"WaUseNonPrivRegisterForObjectLevelPreemption"b1"WaDisableObjectLevelPreemptionSequentialMode"b1"WaDisableObjectLevelPreemptionForInstancedDraw"b1"WaDisableObjectLevelPreemptionForDraw"b1"WaDisableObjectLevelPreemptionForGSLineStripAdj"b1"WaMaskRegWriteinPSR2AndPSR2Playback"b1"WaPsrDPRSUnmaskVBlankInSRD"b1"WaLimitSqIdiCounterToEleven"b1"WaC6DisallowByGfxPause"b1"WaDisableMinuteIaClockGating"b1"WaDisableRepcolMessages"b1"WaPsrDPAMaskVBlankInSRD"b1"WaSendsSrc1SizeLimitWhenEOT"b1"WaDisableMixedModeLog"b1"WaDisableMixedModePow"b1"WaDisableMixedModeFdiv"b1"WaResetN0BeforeGatewayMessage"b1"WaFloatMixedModeSelNotAllowedWithPackedDestination"b1"WaDisableDSPushConstantsInFusedDownModeWithOnlyTwoSubslices"b1"WaDisableVSPushConstantsInFusedDownModeWithOnlyTwoSubslices"b1"WaDisableDgMirrorFixInHalfSliceChicken5"b1"WaSetDisablePixMaskCammingAndRhwoInCommonSliceChicken"b1"WaSetMDRBunitClckGatingDisable"b1"WaSetGAPSunitClckGateDisable"b1"WaDisableAutostripInFFMode"b1"WaDisableNativeDWxDWMultiplication"b1"WADisableWriteCommitForPageFault"b1"WaDisableNullDepthBuffer"b1"WaSkipInvalidSubmitsFromOS"b1"WAGPGPUMidThreadPreemption"b1"WaEnableHGAsyncFlipLinearToTileConvert"b1"WaDisableGPGPUSlmPerfFix"b1"WaMIPICControlRegAndTERegRead"b1"WaMIPIDSIRegRead"b1"WaCompressedResourceRequiresConstVA21"b1"WaCsStallBeforeNonZeroInstanceCount"b1"WaRCFlushEvery16RTVOnBTPUpdate"b1"WaPipeControlBeforeVFCacheInvalidationEnable"b1"WaDisregardPlatformChecks"b1"WAMMCDUseSlice0Subslice0"b1"WAMMCDDisableStallBitInPipeControl"b1"WaWmMemoryReadLatency"b1"WaForceGrfInitializationAtBoot"b1"WaIntegerDivisionSourceModifierNotSupported"b1"WaMIPIPhaseDelay"b1"WaCSCDisable"b1"WaDisableObjectLevelPreemtionForVertexCount"b1"WaPlaneCxTilingFailure"b1"WaRealignCursorC"b1"WaSSCClockOverride"b1"WaCCKClkSkuIncorrect"b1"WaPixelRepeatModeFixForC0"b1"WaHPDPeriodIncorrect"b1"WaAllocateSLML3CacheCtrlOverride"b1"WaDisableObjectLevelPreemtionForInstanceId"b1"WaDisableObjectLevelPreemptionForLineLoop"b1"WaDisableObjectLevelPreemptionForTrifanOrPolygon"b1"WaForceDX10BorderColorSampleC"b1"WaForceDX10BorderColorFor64BPTTextures"b1""b0"WaHuCStreamOutOffsetIsStreamInOffsetForPAVP"b1"WaHucStreamoutEnable"b1"WaHucStreamoutOnlyDisable"b1"WaZeroHuCImemDmemAttributes"b1"WaDisableObjectLevelPreemptionForQuadStrip"b1"WaDisableObjectLevelPreemptionForLineStripAdjLineStripContPolygon"b1"WaDisable3DPreemptionDuringUAVDrawCall"b1"WaDisableRCWithAsyncFlip"b1"WaDisableHBR2"b1"WaEnableRCNV12"b1"WaEnableChickenDCPR"b1"WaEnableBandWidthLimitation"b1"WaKeepAllPGsActive"b1"WaKeepPG1ActiveDueToDMCIssue"b1"WaDisableRCWithS3D"b1"WaProgramL3SqcReg1Default"b1"WaSetHdcUnitClockGatingDisableInUcgctl6"b1"WaDisableFtrSubSliceIzHashing"b1"WaDisableDither"b1"WaSPTMmioAccessSbi"b1"WaSPTMmioReadFailure"b1"WaDisablePlaneGamma"b1"WaVfPostSyncWrite"b1"WaIdleLiteRestore"b1"WaEnableYV12BugFixInHalfSliceChicken7"b1"WaDisableSFCSrcCrop"b1"WaSFC270DegreeRotation"b1"WaDummyReference"b1"WaClearCcsVe"b1"WaVeboxInputHeight16Aligned"b1"WaDisablePowerCompilerClockGating"b1"WaPreventSoftResetHangUsingGamtArbReg"b1"WaDisableDC5DC6"b1"WaIgnoreDDIAStrap"b1"WaRsRestoreWithPerCtxtBb"b1"WaRSFlushRequiredBefore3DPrimitivePreemption"b1"WaDisableHuCAuthentication"b1"WaHuCNoStreamObject"b1"WaHucBitstreamSizeLimitationEnable"b1"WaModeSwitchDummyFrame"b1"WaAddDelayInVDEncDynamicSlice"b1"WaReadVDEncOverflowStatus"b1"WaSklLpt"b1"WaDisablePreemptionDuringPavp"b1"WaUnitLevelClockGatingDisableGMBUS_PCH"b1"WaUnitLevelClockGatingDisableGMBUS_SOC"b1"WaEnableChickenBits_Hypervisor"b1"WaS3DCurrentFieldLeft"b1"WaEnableForceRestoreInCtxtDescForVCS"b1"WaForceNullSurfaceTileY"b1"WaBindlessSurfaceStateModifyEnable"b1"WaPreventPavpHeavyModeContextCorruption"b1"WaDisablePreemptionForWatchdogTimer"b1"WaDisableEUChangeForSs0DisableDieRecovery"b1"WaDisableSlicePowerGating"b1"WaCur180BufAddressCalcForPipeA"b1"WaCHVBxMPOHWSupport"b1"WaCHVKxPlaneScalarSupport"b1"WaCHVMPO"b1"WaCHVDisableScalar"b1"WaDisableChickenBitTSGBarrierAckForFFSliceCS"b1"WaBindlessHeapTestSupport"b1"WaDisableCLVertexCache"b1"WaSendSEnableIndirectMsgDesc"b1"WaStructuredBufferAsRawBufferOverride"b1"WaConservativeRasterization"b1"WaMSFAfterWalkerWithoutSLMorBarriers"b1"WaDisableRendCompFeature"b1"WaDisableNonLinearGammaCheckWin7"b1"WaBarrierPerformanceFixDisable"b1"WaForceContextSaveRestoreNonCoherent"b1"WaEnableGapsTsvCreditFix"b1"WaDisableSkipCaching"b1"WaLosslessCompressionSurfaceStride"b1"WaFbcLinearSurfaceStride"b1"WaFbcPsrUpdateOnCpuHostModifyWrite"b1"WaDisableDPFCGatingForFrontBufModifySignal"b1"WaLimit64BppScenarios"b1"Wa4kAlignUVOffsetNV12LinearSurface"b1"WaDisableIPC"b1"WaEnableIPCMemoryConfigWA"b1"WaIncreaseLatencyIPCEnabled"b1"WaDisableTWM"b1"WaProgramHalfLineTimeForIPC"b1"WaWatermarkLinesBlocks"b1"WaSamplerResponseLengthMustBeGreaterThan1"b1"WaMixModeSelInstDstNotPacked"b1"WaDisablePooledEuLoadBalancingFix"b1"WaDisablePartialResolveInVc"b1"WaDisablePreemptionWithCoherency"b1"WaReadVcrDebugRegister"b1"WaDisableHDCInvalidation"b1"WaSplitPipeControlForTlbInvalidate"b1"WaDisableSbeCacheDispatchPortSharing"b1"WaWGBoxAndWDtranscoderEnable"b1"WaEnableLbsSlaRetryTimerDecrement"b1"WaCcsTlbPrefetchDisable"b1"WaDisableTrickleFeedForNV12"b1"WaEnableSoftwarePCDDelay"b1"WaDisablePWMClockGating"b1"WaSouthDisplayDisablePWMCGEGating"b1"WaNorthDisplayDisablePWMCGEGating"b1"WaDisableSTUnitPowerOptimization"b1"WaDisablePixelMaskBasedCammingInRcpbe"b1"WaMtpRenderPowerGatingBug"b1"WaDisablePUnitMailboxMMIODisable"b1"WaSetClckGatingDisableMedia"b1"WaSetSDEunitClckGatingDisable"b1"WaSetHDCunitClckGatingDisable"b1"WaStoreMultiplePTEenable"b1"WaEnableHostToGucInterrupt"b1"WaReInitRingContextLriPostedWrite"b1"WaEnableDefaultEUCount"b1"WaCheckEU10Disabled"b1"WaC0AstcCorruptionForOddCompressedBlockSizeX"b1"WaRCCByteSharingDisableForHSWGT3"b1"WaAstcCorruptionForOddCompressedBlockSizeX"b1"WaUseYCordforPSR2"b1"WaDisableDeepLoopsUnrolling"b1"WaEnableDMCForNV12MPO"b1"WaDups1GatingDisableClockGatingForMPO"b1"WaDisableScalarClockGating"b1"WaFirstSyncFlipAfterMPOExit"b1"WaDisableSendsPreemption"b1"WaEnableSamplerGPGPUPreemptionSupport"b1"WaEnableChromaTrellisQuantization"b1"WaMIPIChangesFromBStep"b1"WaDisableMipiDsrWithExtPhyON"b1"WaDisplayYtiling"b1"WaDDdiHPDSwapUntilBStep"b1"WaOCLEnableSLMSizeGWLWA1"b1"WaOCLEnableSLMSizeGWLWA2"b1"WaGlobalDepthConstantScaleUp"b1"WaSetDCFlushOnReadOnlyInvalidate"b1"WaDisableDC5InPavpActivePeriod"b1"WaRasterisationOfDegenerateTriangles"b1"WaAvoidURBAllocationSizeMultipleOf3"b1"WaMidBatchPreemption"b1"WaChickenBitsMidBatchPreemption"b1"WaForceWakeRenderDuringMmioTLBInvalidate"b1"WaAudioSetEPSS"b1"WaAllowUmdWriteTRTTRootTable"b1"WaDualMapUntil3DOnlyTRTT"b1"WaAuxTable16KGranular"b1"WaAuxTable64KGranular"b1"WaGucSizeUsedWhenValidatingHucCopy"b1"WaGucDisable2ElementSubmission"b1"WaDisable4KPushConstant"b1"WaClearTdlStateAckDirtyBits"b1"WaSendDummyGPGPUWalkerBeforeHSWithBarrier"b1"WaVFEStateAfterPipeControlwithMediaStateClear"b1"WaSendDummyConstantsForPS"b1"WaUseAuxSurfaceMode"b1"WaHwManagedClearConvertDepthFormat"b1"WaHwManagedClearResolveDepth"b1"WaDisableHSEightPatchIfInputControlGeq29"b1"WaRsGatherPoolEnable"b1"Wa_1207137018"b1"WaDisableSamplerRoundingDisableFix"b1"WaForGAMHang"b1"WaGAMWrrbClkGateDisable"b1"WaBlockBLTSubmissionFromUMD"b1"WaAspen7ResidualContextCleanup"b1"WaMediaPoolStateCmdInWABB"b1"WaPlanePosPlusWidthLessThanPipeHorSize"b1"WaPSR2MultipleRegionUpdateCorruption"b1"WaEnablePSRExitOn3DLutUpdate"b1"WaDisableCursorWith1LineInInterlacedMode"b1"WaEnableAccessToDisplayIO"b1"WaHDMIRestrict12BpcRgbYuv444Modes"b1"WaEnableBitBashingFor4BlockEDID"b1"WaVRRDisableBackToBackMasterFlipHWSupport"b1"WaVRRSynchronizeSlaveAndMasterFlips"b1"WaWaitOnLiveVRRStatusBeforeSendingMasterFlip"b1"WaGTCLockAcquisitionDelay"b1"WaHDCP2StatusUpdateToAudio"b1"WaCDClkPLLLockCorrection"b1"WaRCWaterMarkCalculation"b1"WaRecomputeMGPHYRCOMP"b1"WaPipeControlBefore3DStateSamplePattern"b1"WaForceShaderChannelSelects"b1"WaRCCCacheMissFix"b1"WaTlbAllocationForAvcVdenc"b1"WaConextSwitchWithConcurrentTLBInvalidate"b1"WaDisableDOPRenderClkGatingAroundSubmit"b1"WaProgramL3SqcReg1DefaultForPerf"b1"WaInsertDummyPushConstPs"b1"WaClearTDRRegBeforeEOTForNonPS"b1"WaReducedGMBusReadRetryCount"b1"WaEncryptedEdramOnlyPartials"b1"WaDisableEdramForDisplayRT"b1"WaLimit128BMediaCompr"b1"WaUntypedBufferCompression"b1"WaDisablePreemptForMediaWalkerWithGroups"b1"WaAllocateExtraVBPageForGpuMmuPageFaults"b1"WaSamplerCacheFlushBetweenRedescribedSurfaceReads"b1"WaRetrialOfKsvReadlistHDCPCompliance"b1"WaKBLVECSSemaphoreWaitPoll"b1"WaClearHIZ_WM_CHICKEN3"b1"WaNV12YfTileHWCursorUnderrun"b1"WaDDIIOTimeout"b1"WaDSIRcompFailure"b1"WaAlwaysEnableAlphaMode"b1"Wa_1405595945"b1"WaAddSourceAndDestinationPixelBypassForPlaneAlphaBlending"b1"WaEnableVoidExtentBlockPatchingforASTCLDRTextures"b1"WaDisableKmPresentForRtlSim"b1"WaRtlSimulation"b1"WaDisablePagingFill"b1"WaModifyGamTlbPartitioning"b1"Wa_1405543622"b1"Wa_1604223664"b1"Wa_1405733216"b1"Wa_2006611047"b1"Wa_1405766107"b1"WaForwardProgressSoftReset"b1"WaPAVPEncryptionOffAtContextRestore"b1"WaNoSimd16TernarySrc0Imm"b1"WaSSEUPowerGatingControlByUMD"b1"WaDPFRGatingDisableWhenScalarEnabled"b1"WaEnable32PlaneMode"b1"WaMaskGuCRMRForFlipDone"b1"WaArbitraryNumMbsInSlice"b1"WaInterlacedmodeReqPlaneHeightMinTwoScanlines"b1"WaPruneModesHavingHfrontPorchBetween122To130"b1"WaMPOReqMinPlaneLeftFourBelowHActive"b1"Wa_1406240351"b1"WaMpoNv12Rot270ReqPlaneHeightMultipleOf4"b1"WaOsEnableNv12ForOddWindowSizeMediaPlayBack"b1"WaOsDoNotReportYUVModeIfRGBModeIsSupported"b1"WaOsRecommendAllTargetModesAsMonitorModes"b1"WaOSReportVotEdpAsVotInternal"b1"WaPlaneSizeAlignmentForXPanningOr180Rotation"b1"WaSkipPortRegisterAccess"b1"WADisableGTPAndSetISPDisable"b1"Wa_220160979"b1"Wa_220160786"b1"WaSetPerfSuperQueueFullLimit"b1"Wa_1406306137"b1"Wa_1604420678"b1"WaDisableMultiChannelAudioForDP"b1"Wa_1406817180"b1"Wa_220579888"b1"Wa_1406252905"b1"Wa_2006665173"b1"WaDisableDcStatesWhenPSR_3DLUTEnabled"b1"WaHardHangonHotPlug"b1"WaForIcompVarations"b1"WaDisable10BpcHDMIForYUV420WithHBlankMod8Reminder2"b1"WaDisable10BpcHDMIFor4XPixelRepeatModes"b1"WaCheckCrossComponentPredictionEnabledFlag"b1"WaCSStallBefore3DSamplePattern"b1"WaInitCDClkNewSeq"b1"WaForcePLLDisableEnableForFreqChange"b1"WaIncreaseAuxChVswing"b1"WaDisableRenderComputeDataSharing"b1"WaDisableDARBFClkGating"b1"WaEnableFloatBlendOptimization"b1"WaTLBInvalidationOptimization"b1"Wa_1504612072"b1"Wa_1407520876"b1"WaRenderConstantStateOptimizationEnable"b1"WaRenderOtherStateOptimizationEnable"b1"WaReadHitWriteOnlyDisable"b1"WaDisableEarlyEOT"b1"WaDisableRc6ForPerfMeasurements"b1"WaVFUnitClockGatingDisable"b1"WaUseStallingScoreBoard"b1"WaL3LraGpgpuOverride"b1"Wa_1209644611"b1"Wa_1405638134"b1"Wa_1405916266"b1"Wa_1406185002"b1"Wa_220818474"b1"Wa_2201039848"b1"Wa_1406609255"b1"Wa_1406614636"b1"Wa_1406680159"b1"Wa_1604302699"b1"Wa_1604432879"b1"Wa_1604542237"b1"Wa_2201674230"b1"Wa_2201832410"b1"Wa_1604555607"b1"WaSetIndirectStateOverride"b1"WaDisableHizFor16xMSAA"b1"WaAlignYUVResourceToLCU"b1"WaDisableCursorClockGatingInHDRMode"b1"WaEnableHardwareBypassForPerPixelAlphaValues0AndFF"b1"WaSendLRMBeforeNotifyInterrupt"b1"WaPreSiDataFlushBeforeNotifyInterrupt"b1"Wa_1406600136"b1"Wa_1406606421"b1"Wa_1406631448"b1"Wa_1406758939"b1"Wa_1406798080"b1"Wa_1604608133"b1"Wa32bppTileY2DColorNoHAlign4"b1"Wa_1406689936"b1"Wa_1406838659"b1"WaDisableRepackCompression"b1"Wa_1406941453"b1"Wa_22060034"b1"Wa_1405510057"b1"Wa_1405529773"b1"Wa_1406796446"b1"Wa_1604578095"b1"Wa_1805811773"b1"Wa_2006604312"b1"Wa_2006613073"b1"Wa_2202389218"b1"Wa_1405764967"b1"Wa_1406950495"b1"Wa_1604643595"b1"WaPSThreadPanicDispatchDisable"b1"WaPruneModesHavingHBlank106"b1"WaHEVCVDEncY210LinearInputNotSupported"b1"WaVDEncStreamingBufferSupported"b1"Wa_1805992985"b1"WaSamplerSupportForHeaderlessMessage"b1"Wa_1305657336"b1"Wa_1207126087"b1"Wa_1405856998"b1"Wa_1406497326"b1"Wa_1406909873"b1"Wa_2202751293"b1"Wa_1806114211"b1"Wa_1407240128"b1"WaDisablePFinPFINT"b1"WaDummyFixWhenPFRecoveryInProgress"b1"Wa_22050150"b1"Wa_220137458"b1"WaDisablePixelRoundingInPipePassThroughMode"b1"Wa_220325445"b1"Wa_1406182298"b1"Wa_1406460724"b1"Wa_1604331009"b1"Wa_2204188704"b1"Wa_1604061319"b1"WaAllowUMDToDisableVFAutoStrip"b1"WaMapDummyPagesForWhitelistedApps"b1"WaCheckCryptoCopyRollover"b1"WaCheckTranscodeAppCharRegister"b1"WaReadCtrNounceRegister"b1"Wa_1605461763"b1"Wa_1408908853"b1"Wa_1605541469"b1"Wa_1406740894"b1"Wa_1806068545"b1"Wa_1305770284"b1"Wa_1605460711"b1"Wa_1406697149"b1"Wa_1407352427"b1"Wa_1806230709"b1"Wa_1407596294"b1"Wa_1408615072"b1"Wa_1806186540"b1"Wa_1407685933"b1"Wa_1606682166"b1"Wa_1407925466"b1"Wa_1605967699"b1"WaAddMissedHwWhitelistRegisters"b1"Wa_1506855762"b1"Wa_1408224581"b1"Wa_1604278689"b1"Wa_1306055483"b1"Wa16KInputHeightNV12Planar420"b1"WaIgnorePlaneSurfLiveAddressOnPlaneEnable"b1"Wa_2006625184"b1"Wa_1406872168"b1"Wa_1407528679"b1"Wa_1407917427"b1"Wa_1407928979"b1"Wa_1605787622"b1"Wa_2006704411"b1"WaAllowPMDepthAndInvocationCountAccessFromUMD"b1"Wa_2205427594"b1"Wa_1606376872"b1"Wa_1407901919"b1"Wa_1606679103"b1"WaBlacklistL3SQCREG4"b1"Wa_1606700617"b1"Wa_1408936778"b1"Wa_1407939571"b1"Wa_1606931601"b1"WaDisableMidObjectPreemptioninUMD"b1"WaAllowUMDAccesstoOARegisters"b1"Wa_1406952165"b1"Wa_1408136926"b1"Wa_1408264532"b1"Wa_1806565034"b1"Wa_1408556865"b1"Wa_1408981979"b1"Wa_1408908852"b1"Wa_1606857333"b1"Wa_1606928324"b1"Wa_1607087056"b1"Wa_1506917727"b1"Wa_1606955757"b1"Wa_1408767742"b1"Wa_1409178092"b1"Wa_1807004938"b1"Wa_1409085225"b1"Wa_1607076429"b1"Wa_1406756463"b1"Wa_1407859004"b1"Wa_1409273501"b1"Wa_1604402567"b1"Wa_1604727933"b1"Wa_1407723970"b1"Wa_1507169263"b1"Wa_1408979724"b1"Wa_1409178076"b1"Wa_1409207793"b1"Wa_1409217633"b1"Wa_1409226450"b1"Wa_1409252684"b1"Wa_2201730850"b1"Wa_1408413580"b1"Wa_1607156449"b1"Wa_1607030317"b1"Wa_1607102045"b1"Wa_1306463417"b1"Wa64bPitchFastCopyBlts"b1"WaSyncWmHzOp"b1"WaDisableDepthTestWhenEqual"b1"WaUse3dBlitForFBCMMIOProgramming"b1"WaFBCRecompressFlush"b1"WaStencilWithLargeViewport"b1}"skuFeatureTable"{_SKU_FEATURE_TABLE=""{?="FtrDesktop"b1"FtrMultiFunc"b1"FtrGttBar"b1"FtrGmadrBar"b1"FtrMmioBar"b1"FtrDioBar"b1"FtrPrimaryVga"b1"FtrBandwidthLimit"b1"FtrCoreClkLimit"b1"Ftr36BitPhysAddress"b1"FtrVTdEnabled"b1"FtrPgtblEnableSupported"b1"FtrVERing"b1"FtrBlitterRing"b1"FtrMFXRing"b1"FtrVcs2"b1"Ftr3dRing"b1"FtrPics"b1"FtrGtBigDie"b1"FtrGtMediumDie"b1"FtrGtSmallDie"b1"FtrGT1"b1"FtrNativeGT1"b1"FtrGT1_5"b1"FtrGT1_75"b1"FtrGT1_6"b1"FtrGT2"b1"FtrNativeGT2"b1"FtrGT2_5"b1"FtrGT3"b1"FtrNativeGT3"b1"FtrGT4"b1"FtrPureGT1"b1"FtrGTEuRowSelectLower"b1"FtrGTEuRowSelectUpper"b1"FtrGT4plus2"b1"FtrGT4plus1"b1"FtrGT2plus2"b1"FtrGT2plus1"b1"FtrEmbeddedPlatformEnabled"b1"FtrULT"b1"FtrIVBK0Platform"b1"FtrIVBM0M1Platform"b1"FtrIVBL0Platform"b1"FtrIVBL1Platform"b1"FtrIVBN0Platform"b1"FtrIVBE0E1Platform"b1"FtrIVBE2Platform"b1"FtrVXDEnabled"b1"FtrInternalSSC"b1"FtrUseMuxedSSCAsRef"b1"FtrChannelSwizzlingXOREnabled"b1"FtrULX"b1"FtrPipeCDisabled"b1"FtrPipeDDisabled"b1"FtrNumOfPipes"b3"FtrGTA"b1"FtrGTC"b1"FtrGTX"b1"Ftr5Slice"b1"FtrLLCMLCNotSupported"b1"FtrGfxClientSubmission"b1"FtrLCIA"b1"FtrPinning"b1"FtrHalo"b1"FtrDt"b1"FtrPosh"b1"FtrResourceStreamer"b1"FtrShaderDoubleSupportDisabled"b1"FtrHwSemaphore"b1"FtrCCSRing"b1"FtrCCSNode"b1"FtrCCSMultiInstance"b1"FtrSuperSku"b1"Ftr3rdLevelBB"b1"FtrRSDisabledHWBindingTableEnabled"b1"FtrAdvancedMMIOWhitelist"b1}""{?="FtrMultiPipe"b1"Ftr3Pipes"b1"FtrInternalLvds"b1"FtrCrtOnPipeB"b1"FtrSerialDvo"b1"FtrSDVOHDMI"b1"FtrDualView"b1"FtrHandleSplRotation"b1"FtrHWRotation"b1"FtrWirelessDisplayNndi"b1"FtreDPonPortD"b1"FtreDPonPortC"b1"FtreDPonPortB"b1"FtrWirelessDisplay_2_1"b1"FtrDisplayDisabled"b1"FtrSGTPVSKUStrapPresent"b1"FtrS0ixSKU"b1"FtrS0ixSRByGunit"b1"FtrGfxS0ixCapable"b1"FtrConnectedStandby"b1"FtrMPO180HWRotation"b1"FtrHwRotOffset"b1"FtrSKU4KDisplay"b1"FtrSupportModesGreaterThan3840Horizontal"b1"FtrCollageSupport"b1"FtrLPEAudio"b1"FtrHDMIPixelMax225Mhz"b1"FtrDPMaxRes25x16_60"b1"FtrCRTNotSupported"b1"FtrMipi"b1"FtrCommandModeMIPI"b1"FtrAllowDC9WithMIPIDSR"b1"FtrDualMipi"b1"FtrSF1_0"b1"FtrMPOSupport"b1"FtrDisableMPOMultiDisplayConfig"b1"FtrFractional48Hz"b1"FtrCHVBxSku"b1"FtrSplitScreenMPO"b1"FtrInvertRotation"b1"FtrPortraitLFP"b1"FtrGunitOffset"b1"FtrHWScalingNotSupported"b1"FtrDynamicCDClkOnlyForSDInternal"b1"FtrDDI4"b1"FtrEnablePipePanelFitterFlipPath"b1"FtrEnableUnderRun"b1"FtrEnable10bitRGBMPO"b1"FtrSAGVNotifyPCode"b1"FtrValidateDramBw"b1"FtrCoG"b1"FtreDPVDSC"b1"FtrPeriodicFrameNotification"b1"FtrEnableAssertOnOnUnderrun"b1"FtrDPVDSC"b1"FtrDPMSTVDSC"b1"FtrRestrictDPFecForX1"b1"FtrEnablePCUMessaging"b1"FtrDualLfpPortSync"b1"FtrMultiPipeScalingWithSeamExcess"b1"FtrWriteback"b1"FtrVDEncInterfaceImprovement"b1"FtrLttprNonTransparentMode"b1"FtrDualDisplayPkgCImprovement"b1"FtrSetSourceOUI"b1"FtrSupportYCbCrAndSaturationEnable"b1"FtrSupportReleaseofEmptyDongle"b1"FtreDPCoGonPipeB"b1}""{?="FtrClearVideoTechnology"b1"FtrPooledEuEnabled"b1}""{?="FtrTVWizardSupport"b1}""{?="FtrCapGttMapAddr"b1"FtrOverlay"b1"FtrOverlayMmioFlip"b1"FtrFullOverlayDownscale"b1"FtrFixedGfxMem64MbMax"b1"FtrTotalGfxMem256MbMax"b1"FtrAsyncMMIOFlipSupport"b1"FtrMediaReset"b1"FtrParallelEngine"b1"FtrEnableCloneOverlay"b1"FtrEnableCollageOverlay"b1"FtrEnableTDDebugControlRegKey"b1"FtrGpGpuMidBatchPreempt"b1"FtrGpGpuThreadGroupLevelPreempt"b1"FtrGpGpuMidThreadLevelPreempt"b1"Ftr3dMidBatchPreempt"b1"Ftr3dObjectLevelPreempt"b1"FtrMediaMidBatchPreempt"b1"FtrMediaThreadGroupLevelPreempt"b1"FtrMediaMidThreadLevelPreempt"b1"FtrPerCtxtPreemptionGranularityControl"b1"FtrDisableWDDMPreempt"b1"FtrBigPage"b1"FtrPPGTT"b1"FtrIA32eGfxPTEs"b1"FtrPml4Support"b1"FtrPml3OnHwPml4Support"b1"FtrSVM"b1"FtrTileMappedResource"b1"FtrTranslationTable"b1"FtrUserModeTranslationTable"b1"FtrNullPages"b1"FtrL3IACoherency"b1"FtrMIUpdateGTTCanUpdatePPGTT"b1"FtrReportCombinedDVMSSVM"b1"FtrRemoteFx"b1"FtrDriverManagedL3ParityErrors"b1"FtrL3HangOnParityError"b1"FtrEDram"b1"FtrLLCBypass"b1"FtrCrystalwell"b1"FtrCentralCachePolicy"b1"FtrIoMmu"b1"FtrDriverControlledIoMmu"b1"FtrIoMmuPageFaulting"b1"FtrDmaBufferMemSpaceSplitting"b1"FtrSecurePPGTTUpdate"b1"FtrPigms"b1"FtrWddm2GpuMmu"b1"FtrWddm2Svm"b1"FtrStandardMipTailFormat"b1"FtrDisplayColorEnhancement"b1"FtrWddm2_1_64kbPages"b1"FtrGttCacheInvalidation"b1"FtrDynamicDisplayAliasing"b1"FtrE2ECompression"b1"FtrLinearCCS"b1"FtrEnableLegacyBltMOCS"b1"FtrFP16SurfaceRenderDecompression"b1"FtrLocalMemory"b1"FtrPpgtt64KBWalkOptimization"b1"FtrDiscrete"b1"FtrTileY"b1"FtrFlatPhysCCS"b1"FtrControlSurfCmdAvailable"b1"Ftr2LmDism"b1"FtrMultiTileArch"b1"FtrLocalMemoryAllows4KB"b1"FtrDisplayXTiling"b1"FtrKMDTestSupportFromRegKey"b1"FtrKmdDaf"b1"FtrDisableOverlayRotation"b1"FtrUnmapPagingReservedGTTSeg"b1"FtrKmdNotifyUmd"b1"FtrDeferredWaitForEventOnAsyncFlip"b1"FtrPerfModeSdiWrite"b1"FtrUse3DEngineforLateralBlts"b1"FtrPreemptTestMode"b1"FtrGuCWriteCombineEnable"b1"FtrGuCInternalMsgChannelEnable"b1"FtrSubSliceIzHashing"b1"FtrFrameBufferLLC"b1"FtrGpuMmuPageFault"b1"FtrDriverFLR"b1"FtrOSManagedAllocations"b1"FtrCsResponseEventOptimization"b1"FtrRuntimeLogBuffer"b1"FtrWatchdogTimerEnabledByUMD"b1"FtrContextBasedScheduling"b1"FtrHwScheduling"b1"FtrSwAssistedOCA"b1}""{?="FtrImmText128"b1}""{?="FtrSecondSprite"b1"FtrOvl3LineBuffer"b1"FtrRGBOverlay"b1"FtrOneLineMode"b1"FtrAsyncFlipOnPlaneB"b1"FtrDiscardAlpha"b1"FtrOvlDownScale"b1"FtrPlanarToPacked"b1"FtrTwoSprites"b1"FtrSprites17Gamma"b1"FtrMELockableSprite"b1"FtrOverlaySynch"b1}""{?="FtrHwBin"b1"Ftr8BitPalette"b1"FtrPixelShader"b1"FtrPixelShader30"b1"FtrBWGConsumerTextures"b1"FtrMultiRenderTarget"b1"FtrHWTnL"b1"FtrOcclusionQuery"b1"FtrOcclusionQueryOGL"b1"FtrAutoGenMipMap"b1"FtrDX10Support"b1"FtrDX10_1Support"b1"FtrDX11_Xon10Support"b1"FtrDX11Support"b1"FtrDX11_1Support"b1"FtrWorkstation"b1"FtrEtcFormats"b1"FtrAstcLdr2D"b1"FtrAstcHdr2D"b1"FtrAstc3D"b1"FtrUmdThreadingShim"b1"FtrBoundingBoxOptOGL"b1"FtrResourceStreamerEnabled"b1"FtrHiZSamplerDisabled"b1"FtrDisableDX10IdleGpuFlushOnPresi"b1"FtrE2ECompressionOnGen11"b1"FtrEnableHardwareFilteringOfSemiPipelinedState"b1"FtrEfficientCombiningOfSubspans"b1"FtrIsCCSAllowedWithoutMSAAComp"b1}""{?="FtrPM"b1"FtrD1"b1}""{?="FtrPwrCons"b1"FtrPwrConsStaticOnly"b1"FtrCxSR"b1"FtrCxSRSpriteWatermarksSupported"b1"FtrCxSRLp3WatermarksSupported"b1"FtrCxSRWmLpMemoryLevelSupport"b1"FtrFbc"b1"FtrFbc2AddressTranslation"b1"FtrFbcBlitterTracking"b1"FtrFbcWatermarkSupport"b1"FtrFbcCpuTracking"b1"FtrFbcInMultiDisplay"b1"FtrDps"b1"FtrSupportCuiDrrsFeature"b1"FtrEnableDpsForMIPI"b1"FtrDpst"b1"FtrDpstEnginePerPipe"b1"FtrDpstHistogramBinClamping"b1"FtrDpstAfterPipeScaler"b1"FtrDisplayLace"b1"FtrLaceOnPipeB"b1"FtrDisplayLacePhaseIn"b1"FtrFlatModeSupported"b1"FtrFastLaceModeSupported"b1"FtrBlc"b1"FtrBlcDxgkDdi"b1"FtrDynamicPWMFreqMinBrightness"b1"FtrBlcPerPipe"b1"FtrBlcSmoothTransition"b1"FtrBlcFlexiblePWMGranularity"b1"FtrBlcAssertiveDisplay"b1"FtrBlcBIOSNotification"b1"FtrBlcPwmFreqCdClkDependent"b1"FtrLhdmDxvaNotifications"b1"FtrTrackDPC"b1"FtrMonitorPowerDown"b1"FtrAdaptiveVBIDynamicRRChange"b1"FtrMediaWorkloadDetection"b1"FtrDppe"b1"FtrFlrRecover"b1"FtrLPSP"b1"FtrVEBOX"b1"FtrSWCapULP"b1"FtrForceWake"b1"FtrForceWakeMMIOWrite"b1"FtrDecoupledMMIO"b1"FtrMediaTurboMode"b1"FtrGsvTurbo"b1"FtrGsvDynamicOverclocking"b1"FtrGsvRingFreqScaling"b1"FtrGsvConfigTdp"b1"FtrGsvCrl"b1"FtrGsvCrlRingControl"b1"FtrGsvIntelligentBiasControl"b1"FtrGsvScenarioBasedBiasControl"b1"FtrGsvEfficientMinFreq"b1"FtrWeightsProgrammedByDriver"b1"FtrGsvBurstWorkloadTurbo"b1"FtrGsvSliceUnsliceThrottle"b1"FtrGsvOclBoost"b1"FtrGsvMdfBoost"b1"FtrGsvDxComputeBoost"b1"FtrGsvAdaptiveTurbo"b1"FtrAsyncMMIOTurbo"b1"FtrCommandThrottlePolicy"b1"FtrDptfDg1"b1"FtrDptfProcMgmt"b1"FtrDptfProcCommunicationActive"b1"FtrDptfDisplayMgmt"b1"FtrDptfDisplayDriverCommActive"b1"FtrDptfEnhancedDisplayMgmt"b1"FtrDptfEnhancedDisplayDriverCommActive"b1"FtrXTU"b1"FtrXTUOverClocking"b1"FtrXTUFanControl"b1"FtrRS"b1"FtrRsLowerRc6PromotionTimeForMedia"b1"FtrRsCoarsePowerGating"b1"FtrRsMediaSubEngineForceWake"b1"FtrRsMediaSamplerPowerGating"b1"FtrRsMediaSubpipePowerGating"b1"FtrSliceShutdown"b1"FtrSSEUPowerGating"b1"FtrSSEUPowerGatingControlByUMD"b1"FtrPsr"b1"FtrPsrSfu"b1"FtrPsrSu"b1"FtrPsrPowerDownLcpll"b1"FtrPsrInMultiDisplay"b1"FtrPsr2DrrsCoexistence"b1"FtrVTotalBasedLrrSupport"b1"FtrPixelClkSupportOnVrrPanel"b1"FtrPsrSuSupportOnDualPipe"b1"FtrFpsTracking"b1"FtrDfps"b1"FtrPvqc"b1"FtrDcc"b1"FtrDct"b1"FtrGsvTurboVLV"b1"FtrIps"b1"FtrWriteMCHRegsViaPcu"b1"FtrSLPM"b1"FtrRealTimeWLBoost"b1"FtrSamplerDFR"b1"FtrGUCRC"b1"FtrEDRTurboMode"b1}""{?="FtrScalerForBothPipes"b1"FtrSDVOPowerDown"b1"FtrIntHDCPEnable"b1"FtrIntHDMIEnable"b1"FtrMultiHdcpCipher"b1"FtrMultiHdmiDIPEncoders"b1"FtrPF2Available"b1"FtrIntDPEnable"b1"FtrPNMEnabled"b1"FtrEmbeddedDPEnable"b1"FtrXVYCCSupported"b1"FtrGCPSupported"b1"FtrSendDPInfoEnable"b1"FtrEELDSupport"b1"FtrESFVP"b1"FtrSDVODVIEnable"b1"FtrEnumerateSingleHDMI"b1"Ftr12BPCSupport"b1"FtrHDMI10BPCSupport"b1"FtrEnableProjectorColorControl"b1"FtrEnableAudioContentProtection"b1"FtrDisableEdpHdcp"b1"FtrAltScrambler"b1"FtrEnablePlaneTrickleFeed"b1"FtrEnable5PlanesPerPipeICL"b1"FtrSDVOTV"b1"FtrClkBendingSupported"b1"FtrGamutExpansion"b1"FtrSupportsWiderDisplayPipeLine"b1"FtrNarrowGamut"b1"FtrDisableHigherPRModes"b1"FtrDisplayNV12"b1"FtrDisplayYUY2"b1"FtrDisplayYUY2Scaling"b1"FtrDisplayNV12Scaling"b1"FtrDisplayP0xx"b1"FtrFlipImmediateOnHSync"b1"FtrNativeTypeC"b1"Ftr2ConnectorFIA"b1"FtrAStepSupport"b1"FtrLinkTrainingBeforeGMCHSetTiming"b1"FtrTPS3Supported"b1"FtrHBR2Supported"b1"FtrEnableDPMST"b1"FtrReenableDpMstOnMasterDisable"b1"FtrDynamicTUComputation"b1"FtrSinglePFOnly"b1"FtrPPSAttachedtoPipe"b1"FtrLoadHDCPKeys"b1"FtrColorRangeClipByPort"b1"FtrDPInterlacedModeRemoval"b1"FtrTPS4Supported"b1"FtrHBR3Supported"b1"FtrDPYUV420PixelEncodingSupported"b1"FtrLowVswingSupport"b1"FtrCHVEnableScalerForExternalDisplay"b1"FtrEnableDC5DC6"b1"FtrEnableDC9"b1"FtrEnableDcCoStates"b1"FtrEnableDc3CoStates"b1"FtrEnableIOUngatedDMC"b1"FtrEnableDCStateinPSR"b1"FtrRendComp"b1"FtrClearColor"b1"FtrMediaComp"b1"FtrDisplayYTiling"b1"FtrAlwaysEnableAllDBUFSlices"b1"FtrEnableLsPcon"b1"FtrDDIeEnabled"b1"FtrNativeHDMI2_0Support"b1"FtrDdiAEnabledasVGA"b1"FtrDdiAEnabledasDP"b1"FtrNativeHDCP2_2Support"b1"FtrKmdHdcp2Protocol"b1"FtrEnableWGBoxWigig"b1"FtrWinDoD"b1"FtrEnableHDRSupport"b1"FtrEnableOSHDR"b1"FtrEnableEdpHDR"b1"FtrHdrFP16ScanoutSupport"b1"FtrHdrARGB10ScanoutSupport"b1"FtrColorTransform3x4Matrix"b1"FtrColorTransform3x4MatrixWideColor"b1"FtrColorTransform3x4MatrixHighColor"b1"FtrVRR"b1"FtrNoVrrDoubleBufferUpdate"b1"FtrPlaneCscSupport"b1"FtrGMBusSizeOverride"b1"FtrHDCP2_2_HDMI"b1"FtrHDCP2_2_DP"b1"FtrYCBCRSupported"b1"FtrPipeGanging"b1"FtrMSTStreamLock"b1"FtrDSBSupport"b1"FtrDpVscSdpChaining"b1"Ftr3DLUTSupportInPipeB"b1"FtrSharedGfxPowerComponent"b1"Ftr8kModeSupport"b1"FtrSFSUSupport"b1"FtrHWFlipQSupport"b1"FtrFlipQSupport"b1}""{?="Ftr3DIndirectLoad"b1"Ftr1080pPlusDecoding"b1"FtrNV12"b1"FtrAVCMCDecoding"b1"FtrAVCITDecoding"b1"FtrIntelAVCVLDDecoding"b1"FtrAVCFGTDecoding"b1"FtrStatusReporting"b1"FtrAVCVLDLongDecoding"b1"FtrAVCVLDShortDecoding"b1"FtrIntelMVCShortDecoding"b1"FtrMVCVLDDecoding"b1"FtrWMV9MCDecoding"b1"FtrWMV9ITDecoding"b1"FtrVC1MCDecoding"b1"FtrVC1ITDecoding"b1"FtrIntelVC1VLDAdvancedDecoding"b1"FtrIntelVC1VLDDecoding"b1"FtrVC1VLDDecoding"b1"FtrMPEG2MCDecoding"b1"FtrMPEG2IDCTDecoding"b1"FtrMPEG2VLDDecoding"b1"FtrVP8VLDDecoding"b1"FtrIntelVP8VLDDecoding"b1"FtrVp8OnVxdEnabled"b1"FtrIntelHEVCVLDMainDecoding"b1"FtrHEVCVLDMainShortDecoding"b1"FtrIntelHEVCVLDMain10Decoding"b1"FtrHEVCVLDMain10ShortDecoding"b1"FtrIntelHEVCVLD42210bitDecoding"b1"FtrIntelHEVCVLD4448bitDecoding"b1"FtrIntelHEVCVLD44410bitDecoding"b1"FtrIntelHEVCVLDMainIntraDecoding"b1"FtrIntelHEVCVLDMain10IntraDecoding"b1"FtrIntelHEVCVLDMain12bit420Decoding"b1"FtrIntelHEVCVLDMain12bit422Decoding"b1"FtrIntelHEVCVLDMain12bit444Decoding"b1"FtrIntelHEVCVLDMain8bit420SCC"b1"FtrIntelHEVCVLDMain10bit420SCC"b1"FtrIntelHEVCVLDMain8bit444SCC"b1"FtrIntelHEVCVLDMain10bit444SCC"b1"FtrIntelHEVCVLDDecodingSubsetBuffer"b1"FtrIntelHybridHEVCVLDMainDecoding"b1"FtrHybridHEVCVLDMainShortDecoding"b1"FtrIntelHybridHEVCVLDMain10Decoding"b1"FtrHybridHEVCVLDMain10ShortDecoding"b1"FtrHybridHEVCSliceShutdownEnable"b1"FtrIntelVP9VLDProfile0Decoding8bit420"b1"FtrVP9VLDDecoding"b1"FtrVP9VLD10bProfile2Decoding"b1"FtrHybridIntelVP9VLDDecoding"b1"FtrIntelVP9VLDProfile1Decoding8bit444"b1"FtrIntelVP9VLDProfile2Decoding10bit420"b1"FtrIntelVP9VLDProfile3Decoding10bit444"b1"FtrIntelVP9VLDProfile2Decoding12bit420"b1"FtrIntelVP9VLDProfile3Decoding12bit444"b1"FtrHybridVP9SliceShutdownEnable"b1"FtrIntelAV1VLDDecoding8bit420"b1"FtrIntelAV1VLDDecoding10bit420"b1"FtrMPEG2Deblocking"b1"FtrMPEG2ErrorConcealment"b1"FtrIntelJPEGDecoding"b1"FtrIntelMpeg4VLDDecoding"b1"FtrIntelAvsVLDDecoding"b1"FtrDecodeSync"b1"FtrProcAmpControl"b1"FtrFilmModeDetection"b1"Reserved0"b1"Reserved1"b1"FtrDetailFilter"b1"FtrHDDVDCompositing"b1"FtrNLAScaling"b1"FtrNoPerSurfaceTiling"b1"FtrPAVP"b1"FtrPAVPSerpent"b1"FtrPAVP2VDBox"b1"FtrPAVPWinWidevine"b1"FtrPAVPCBCSMode"b1"FtrTranscodeAvcInHeavyMode"b1"FtrTranscodeMpeg2InHeavyMode"b1"FtrPAVPAllowAllSessions"b1"FtrPAVPIsolatedDecode"b1"FtrHWCounterAutoIncrementSupport"b1"FtrPAVPStout"b1"FtrPAVPOneOrOne"b1"FtrHDProcAmp"b1"Ftr3DMediaDefeature"b1"FtrVC1NV12"b1"FtrMPEG2NV12"b1"FtrDynamicLinking"b1"FtrFFDNFilter"b1"FtrFFDIFilter"b1"FtrDNUVFilter"b1"FtrAVScaling"b1"FtrIEFilter"b1"FtrHDIEFilter"b1"FtrNestedBatchBuffer"b1"FtrHDEnhancedProcessing"b1"FtrEncodeAVC"b1"FtrEncodeAVCVdenc"b1"FtrEncode16xME"b1"FtrEncodeMPEG2"b1"FtrEncodeMPEG2Enc"b1"FtrEncodeVP8"b1"FtrEncodeVP9HybridPAK"b1"FtrEncodeJPEG"b1"FtrEncodeHEVC"b1"FtrEncodeHEVCVdencMain"b1"FtrEncodeHEVCVdencMain10"b1"FtrEncodeHEVC10bit"b1"FtrEncodeHEVC10bit422"b1"FtrEncodeHEVC12bit"b1"FtrEncodeHEVC12bit422"b1"FtrEncodeHEVC444"b1"FtrEncodeHEVC10bit444"b1"FtrEncodeHEVCVdencMain10bit422"b1"FtrEncodeHEVCVdencMain444"b1"FtrEncodeHEVCVdencMain10bit444"b1"FtrDecodeOutputSync"b1"FtrCPFilter"b1"FtrGamutExpansionMedia"b1"FtrGamutCompressionMedia"b1"FtrPreprocessing"b1"FtrFastCopyInterface"b1"FtrCompositingRate30fps"b1"FtrVFEWalker"b1"FtrConcurrentMultiSliceEncode"b1"FtrFrameRateConversion24p60p"b1"FtrFrameRateConversion30p60p"b1"FtrFrameRateConversionFullHD"b1"FtrIStabAffineFilter"b1"FtrIStabFilter"b1"FtrS3D"b1"FtrDisplayEngineS3d"b1"FtrCm"b1"Ftr3pPlugin"b1"FtrHalfSliceSelect"b1"FtrEncodeAVCMBBRC"b1"FtrCapturePipe"b1"FtrLensCorrectionFilter"b1"FtrHwSupportForFieldSeqS3D"b1"FtrSFCPipe"b1"FtrHCP2SFCPipe"b1"FtrSFCHistogramStreamOut"b1"FtrDisableVDBox2SFC"b1"FtrDisableVEBoxFeatures"b1"FtrLace"b1"FtrFDFB"b1"FtrRowstoreCachingEnabled"b1"FtrEnableMflDecoder"b1"FtrEnableHuC"b1"FtrHuCLoadingFromPPGTT"b1"FtrMemoryCompression"b1"FtrEnableMediaKernels"b1"FtrLegacyMediaKernelLoading"b1"FtrSliceShutdownOverride"b1"FtrEncodeFlatnessCheck"b1"FtrEncodeMAD"b1"FtrVpDisableFor4K"b1"FtrMediaPatchless"b1"Reserved2"b1"FtrForceSCISupport"b1"FtrSingleVeboxSlice"b1"FtrLaceDisableFor4K"b1"FtrHDR"b1"Ftr360Stitch"b1"FtrSuperResolution"b1"FtrCompsitionMemoryCompressedOut"b1"Ftr10bitDecMemoryCompression"b1"FtrHcpDecMemoryCompression"b1"FtrSimulationMode"b1"FtrMPOBehaviorHints"b1"FtrVpP010Output"b1"FtrVp10BitSupport"b1"FtrPaletteRemove"b1"FtrVp16BitSupport"b1"FtrVpAYUVSupport"b1"FtrDNDisableFor4K"b1"FtrDisableVeboxDIScalar"b1"FtrAOTDRCSupport"b1"FtrEncodeVP9"b1"FtrEncodeVP9Vdenc"b1"FtrEncodeVP98bit444"b1"FtrEncodeVP9Vdenc8bit444"b1"FtrEncodeVP910bit420"b1"FtrEncodeVP9Vdenc10bit420"b1"FtrEncodeVP910bit444"b1"FtrEncodeVP9Vdenc10bit444"b1"FtrFenceIDRing"b1"FtrEncodeHEVCVdencMainSCC"b1"FtrEncodeHEVCVdencMain10bitSCC"b1"FtrEncodeHEVCVdencMain444SCC"b1"FtrEncodeHEVCVdencMain10bit444SCC"b1"FtrEnableLogDumpToFile"b1"FtrEncodeMFE"b1"FtrDisableCPHS"b1"FtrDisableDrDb"b1"FtrDisableDIADI"b1"FtrEncodeAV1Vdenc8bit420"b1"FtrEncodeAV1Vdenc10bit420"b1}""{?="FtrQT_Performance"b1}""{?="FtrWin7"b1"FtrWin8"b1"FtrWddm1_3"b1"FtrWddm2_0"b1"FtrWddm2_1"b1"FtrWddm2_2"b1"FtrWddm2_3"b1"FtrWddm2_4"b1"FtrWddm2_5"b1"FtrWddm2_6"b1"FtrWddm2_7"b1}""{?="FtrIpuVersion_5_5"b1"FtrIpuVersion_6_0"b1}""{?="FtrEnableGuC"b1"FtrGucBasedPavp"b1"FtrDisableRxSessionAutoTearDown"b1"FtrGuCDistributedDoorbell"b1"FtrGucPcieDoorbell"b1"FtrGuCDDBGT2LimitedConfig"b1"Ftr11GuCOn9"b1"FtrGuCEngineClassScheduling"b1}""{?="FtrKmSecurityParser"b1}""{?="FtrOsManagedHwContext"b1"FtrIoMmuSecureModeSupported"b1}""{?="FtrEnableISPChild"b1}""{?="FtrVgt"b1"FtrIsVF"b1"FtrSriovEnable"b1"FtrGPUPartitionEnable"b1}""{?="FtrOGLTexelOffsetPrecisionFix"b1}""{?="FtrRGBColorSeparation"b1}""{?="FtrEnableMissingAlpaFormatFilter"b1"FtrEnablePlanarYUVFilteringFix"b1}""{?="FtrEnableSCDCInterrupt"b1"FtrWiGigEnableLivePCRReporting"b1}""{?="FtrGtPsmi"b1}""{?="FtrGSC"b1"FtrGscHeci2ChildDevice"b1"FtrGscSimPhase"b3"FtrGscSkipFwLoad"b1"FtrGscSkipBaseFwLoad"b1"FtrGscSkipPavpFwLoad"b1"FtrGscExternalTest"b1"FtrGscLoadTestFw"b1"FtrGscLogHeciBuffers"b1}""{?="FtrAssignedGpuTile"b3}}"skuFeatureTableEx"{IntelSkuFeatureTableExRec="_static"{IntelStaticSkuFeatureTableExRec=""(?=""{?="ExFtrForceDisableEDRAM"b1"ExFtrCacheDisplaySurfacesInEDRAM"b1"ExFtrReservedQword0"b62}"qword0"Q)"ExFtrReservedQword1"Q"ExFtrReservedQword2"Q"ExFtrReservedQword3"Q"ExFtrReservedQword4"Q"ExFtrReservedQword5"Q"ExFtrReservedQword6"Q"ExFtrReservedQword7"Q}"_global"{IntelGlobalSkuFeatureTableExRec=""(?=""{?="ExFtrPanicOnGPUHang"b1"ExFtrReservedQword0__63_01"b63}"qword0"Q)"ExFtrReservedQword1"Q"ExFtrReservedQword2"Q"ExFtrReservedQword3"Q"ExFtrReservedQword4"Q"ExFtrReservedQword5"Q"ExFtrReservedQword6"Q"ExFtrReservedQword7"Q}"_shared"{IntelSharedSkuFeatureTableExRec=""(?=""{?="ExFtrPoshEnable"b1"ExFtrPtbrEnable"b1"ExFtrReservedQword0__63_02"b62}"qword0"Q)"ExFtrReservedQword1"Q"ExFtrReservedQword2"Q"ExFtrReservedQword3"Q"ExFtrReservedQword4"Q"ExFtrReservedQword5"Q"ExFtrReservedQword6"Q"ExFtrReservedQword7"Q}}} @ 54368 (size 648)
  ivar deviceSettings : {IntelMtlDeviceSettingsRec=""(?=""{?="ExFtrMPSPluginEnable"b1"ExFtrFastFillBufferEnable"b1"ExFtrReservedQword0"b62}"qword0"Q)} @ 55016 (size 8)
  ivar hwCLCaps : {_IntelHwCLCapsInfo="fTotalThreadCount"I"fNumEusPerSubSlice"I"fThreadsPerSubSlice"I"fMaxWorkGroupSize"I} @ 55024 (size 16)
  ivar clHangOnL3ParityErr : B @ 55040 (size 1)
  ivar computeSSKernelDebugEnable : B @ 55041 (size 1)
  ivar bPoshDisable : B @ 55042 (size 1)
  ivar bPtbrDisable : B @ 55043 (size 1)
  ivar bRenderCmpDisable : B @ 55044 (size 1)
  ivar bHizDisable : B @ 55045 (size 1)
  ivar heuristicHiZDisable : B @ 55046 (size 1)
  ivar clampMaxWorkGroupSizeTo1024Disable : B @ 55047 (size 1)
  ivar enableComputeFixedComputeRecycle : B @ 55048 (size 1)
  ivar enableIcbPsoFixedComputeRecycle : B @ 55049 (size 1)
  ivar enableDynamicHeapGrow : B @ 55050 (size 1)
  ivar _fenceGroupPool : {FenceGroupPool="free_list_head"{FenceGroupList="slh_first"^{FenceGroup}}"allocation_block_list_head"{FenceGroupAllocationBlockList="slh_first"^{FenceGroupAllocationBlock}}"serial_queue"@"NSObject<OS_dispatch_queue>"} @ 55056 (size 24)
  ivar bindlessHeapAllocator : ^v @ 55080 (size 8)
  ivar samplerHeapAllocator : ^v @ 55088 (size 8)
  ivar kernelHeapAllocator : ^v @ 55096 (size 8)
  ivar icbPsoHeapAllocator : ^v @ 55104 (size 8)
  ivar computeKernelHeapAllocator : ^v @ 55112 (size 8)
  ivar commmandBufferLoopHeapAllocator : ^v @ 55120 (size 8)
  ivar functionTableIndirectionHeapAllocator : ^v @ 55128 (size 8)
  ivar icbIBHeapAllocator : ^v @ 55136 (size 8)
  ivar psoIBHeapAllocator : ^v @ 55144 (size 8)
  ivar indirectPatchEncoder : ^{IGIndirectRenderPatchEncoder=[7{sIGRenderPatchState={SGfx3dStatePs=b8b8b8b3b2b3b6b58b7b1b3b1b1b1b2b1b1b8b1b3b1b1b4b6b54b1b1b1b2b1b2b1b2b1b11b9b7b1b7b1b7b9b6b58b6b58}{SGfx3dStatePsExtra=b8b8b8b3b2b3b2b1b1b1b1b1b1b1b1b8b1b1b1b1b1b1b1b1b2b1b1b1b1}{SGfx3dStateSbe=b8b8b8b3b2b3b5b6b5b1b1b1b1b1b1b6b1b1b2IIb2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2}{SGfx3dStateSfBackEndSwizzle=b8b8b8b3b2b3[16{SGfx3DSFAttributeControl=b5b1b2b1b2b1b1b1b1b1}]b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4}{SGfx3dStateClip=b8b8b8b3b2b3b8b2b1b5b1b1b1b1b1b11b2b2b2b2b1b1b3b3b8b2b1b1b1b1b1b1b4b1b1b11b11b4}{SGfx3dStateVs=b8b8b8b3b2b3b6b58b7b1b4b1b1b2b1b1b8b1b3b1b1b4b6b54b4b6b1b6b3b5b7b1b1b1b6b1b1b11b10b8b8b5b6b5}{SGfx3dStateHs=b8b8b8b3b2b3b12b1b1b2b1b1b8b1b3b2b4b4b9b12b1b1b1b6b58b4b6b54b1b3b6b1b6b2b5b1b1b1b1b1b3I}{SGfx3dStateDs=b8b8b8b3b2b3b6b58b7b1b5b1b1b1b1b1b8b1b3b1b1b4b6b54b4b6b1b7b2b5b7b1b1b1b2b5b1b10b10b1b8b8b5b6b5b6b58}{SGfx3dStateTe=b8b8b8b3b2b3b1b2b1b2b2b2b2b2b18ff}{SGfx3dStateVfSgvs=b8b8b8b3b2b3b6b7b2b1b6b7b2b1}{SGfx3dStateVfSgvs2=b8b8b8b3b2b3b6b6b1b2b1b6b6b1b2b1b6b6b1b2b1b16}{SGfx3dStateVfComponentPacking=b8b8b8b3b2b3b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4}{SGfx3dStateWm=b8b8b8b3b2b3b2b1b1b1b1b2b2b1b6b2b2b2b3b1b1b1b1b1b1}{SGfx3dStateUrb=b8b8b8b3b2b3b16b9b7}{SGfx3dStateUrb=b8b8b8b3b2b3b16b9b7}{SGfx3dStateUrb=b8b8b8b3b2b3b16b9b7}{SGfx3dStateUrb=b8b8b8b3b2b3b16b9b7}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStateSf=b8b8b8b3b2b3b1b1b8b1b1b18b2b12b1b1b2b2b10b1b3b11b1b1b1b1b10b2b2b2b1}{SGfx3dStateRaster=b8b8b8b3b2b3b1b1b1b2b2b1b1b1b2b1b1b1b1b2b3b1b2b1b1b1b5fff}{SGfx3dStateVf=b8b1b1b1b1b4b8b3b2b3I}{SGfx3dStateVertexElements={SGfx3dStateVertexElementsHeader=b8b8b8b3b2b3}[34{SGfxVertexElementState=b12b3b1b9b1b6b16b3b1b3b1b3b1b3b1}]}{SGfx3dStateVfInstancings=[34{SGfx3dStateVfInstancing=b8b8b8b3b2b3b6b2b1b23I}]}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateBindingTablePointers=b8b8b8b3b2b3b5b11b16}{SGfx3dStateBindingTablePointers=b8b8b8b3b2b3b5b11b16}{SGfx3dStateBindingTablePointers=b8b8b8b3b2b3b5b11b16}{SGfx3dStateBindingTablePointers=b8b8b8b3b2b3b5b11b16}{SGfx3dStateVfTopology=b8b8b8b3b2b3b6b26}{SGfx3dPrimitive=b8b1b1b1b1b1b3b8b3b2b3b6b2b1b1b22IIIIIIII}}][7{sIGRenderPatchData=IIIIIIIIIIIIIIIII^vIQQIIIII^vBIIQIIIQIIIBBB}]^{_WA_TABLE}^{_IntelHwCapsInfo}@} @ 55152 (size 8)
  ivar m_IcbMaxPerThreadScratchSpaceInBytes : I @ 55160 (size 4)
  ivar m_IcbKernelsNeedSLM : I @ 55164 (size 4)
  ivar m_pIcbPatchKernelBinaryInfo : ^v @ 55168 (size 8)
  ivar pipelineMutex : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 55176 (size 64)
  ivar m_nestedStateMutex : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 55240 (size 64)
  ivar m_intelCompiler : @"MTLCompiler" @ 55304 (size 8)
  ivar m_uniqueID : [19{atomic<unsigned long long>="__a_"{__cxx_atomic_impl<unsigned long long, std::__cxx_atomic_base_impl<unsigned long long>>="__a_value"AQ}}] @ 55312 (size 152)
  ivar vendorName : @"NSString" @ 55464 (size 8)
  ivar familyName : @"NSString" @ 55472 (size 8)
  ivar productName : @"NSString" @ 55480 (size 8)
  ivar m_plibISAProfilerDynHandle : ^v @ 55488 (size 8)
  ivar m_pCompCountersFn : ^? @ 55496 (size 8)
  ivar m_scratchPageGPUAddress : Q @ 55504 (size 8)
  ivar m_copyKernels : {ChalKernels="m_NumOfKernels"I"m_pKernelInfo"^{CHAL_DECODED_BINARY_INFO}} @ 55512 (size 16)
  ivar m_msaaCopyKernels : {ChalKernels="m_NumOfKernels"I"m_pKernelInfo"^{CHAL_DECODED_BINARY_INFO}} @ 55528 (size 16)
  ivar m_SIPKernel : {ChalKernels="m_NumOfKernels"I"m_pKernelInfo"^{CHAL_DECODED_BINARY_INFO}} @ 55544 (size 16)
  ivar _featureProfile : Q @ 55560 (size 8)
  ivar _depth24Stencil8PixelFormatSupported : c @ 55568 (size 1)
  ivar _magicMipmapSupported : c @ 55569 (size 1)
  ivar _metalAssertionsEnabled : c @ 55570 (size 1)
  ivar _halfFPConfig : Q @ 55576 (size 8)
  ivar _singleFPConfig : Q @ 55584 (size 8)
  ivar _doubleFPConfig : Q @ 55592 (size 8)
  ivar _maxThreadsPerThreadgroup : {?="width"Q"height"Q"depth"Q} @ 55600 (size 24)
  ivar _rasterOrderGroupsSupported : c @ 55624 (size 1)
  ivar _readWriteTextureSupport : Q @ 55632 (size 8)
  ivar _argumentBuffersSupport : Q @ 55640 (size 8)
  ivar _targetDeviceInfo : {MTLTargetDeviceArch="deviceType"Q"driverVersion"I"extension"*} @ 55648 (size 24)
  ivar _targetDeviceExtension : * @ 55672 (size 8)
  ivar _targetDeviceArchitecture : @"MTLTargetDeviceArchitecture" @ 55680 (size 8)
  ivar _quadDataSharingSupported : c @ 55688 (size 1)
  ivar _maxThreadgroupMemoryLength : Q @ 55696 (size 8)
  ivar _pCommonCounterManager : ^{MTLIGCommonCounterManager=@I} @ 55704 (size 8)
  ivar _igCounterSets : @"NSArray" @ 55712 (size 8)
  ivar _globalMemoryBufferSize : I @ 55720 (size 4)
  ivar _globalMemoryBuffer : @"<MTLBuffer>" @ 55728 (size 8)
  ivar _globalMemoryBufferHeader : {?="totalAllocationSizeInBytes"I"objectGridDimensionsX"I"objectGridDimensionsY"I"objectGridDimensionsZ"I"scalingFactor"I"iterationIndex"I"meshVertexSize"I"meshMaxVertexCount"I"meshPrimitiveSize"I"meshMaxPrimitiveCount"I"pipelineOutputOffset"I"pipelineChildrenOffset"I"scanOutputOffset"I"meshGridDimensionsOffset"I"threadgroupOffsetsOffset"I"parentIndicesOffset"I"meshVerticesAndPrimitivesOffset"I"primitiveTopology"I"meshPrimitiveCountsOffset"I"meshPrimitivesCulledOffset"I"meshIndicesOffset"I"unused_1"I"meshPrefixSumOffset"I"outputIndicesOffset"I"drawIndirectArgumentsOffset"I"globalPrimitiveIDsOffset"I"vertexAmplificationCount"I"vertexAmplificationID"I"reservedForDriver"[4I]} @ 55736 (size 128)
  ivar m_AGPMInterface : ^{AGPMInterface=^^?} @ 55864 (size 8)
  ivar minimumState : I @ 55872 (size 4)
  ivar mediumState : I @ 55876 (size 4)
  ivar m_CurrentPerformanceState : q @ 55880 (size 8)
  ivar perfAssertionArray : @"NSMutableArray" @ 55888 (size 8)
  ivar powerStateMutex : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 55896 (size 64)
  ivar _architecture : @"MTLArchitecture" @ 55960 (size 8)
  property barycentricCoordsSupported : Tc,R,GareBarycentricCoordsSupported
  property counterSets : T@"NSArray",R
  property currentPerformanceState : Tq,R,N
  property supportsGlobalVariableBindingInDylibs : Tc,R
  property supportsBufferlessClientStorageTexture : Tc,R,N
  property supportsComputeMemoryBarrier : Tc,R,N
  property supportsRenderMemoryBarrier : Tc,R,N
  property supportsPartialRenderMemoryBarrier : Tc,R,N
  property supportsArgumentBuffersTier2 : Tc,R,N
  property supportsReadWriteTextureArgumentsTier2 : Tc,R,N
  property supportsStreamingCodecSignaling : Tc,R,N
  property supportsProgrammableSamplePositions : Tc,R,N
  property supportsLargeFramebufferConfigs : Tc,R,N
  property supportsCustomBorderColor : Tc,R,N
  property supportsSamplerAddressModeClampToHalfBorder : Tc,R,N
  property supportsBCTextureCompression : Tc,R,N
  property supports3DBCTextures : Tc,R,N
  property supportsRGBA10A2Gamma : Tc,R,N
  property supportsBGR10A2 : Tc,R,N
  property supportsPrimitiveRestartOverride : Tc,R,N
  property supportsGlobalVariableRelocation : Tc,R,N
  property supportsGlobalVariableRelocationRender : Tc,R,N
  property supportsGlobalVariableRelocationCompute : Tc,R,N
  property supportsTLS : Tc,R,N
  property supportsGlobalVariableBindings : Tc,R,N
  property supports32bpcMSAATextures : Tc,R,N
  property supports32BitMSAA : Tc,R,N
  property supports32BitFloatFiltering : Tc,R,N
  property supportsQueryTextureLOD : Tc,R,N
  property supportsVertexAmplification : Tc,R,N
  property supportsSamplerReductionMode : Tc,R,N
  property supportsPlacementHeaps : Tc,R,N
  property supportsOpenCLTextureWriteSwizzles : Tc,R,N
  property supportsPullModelInterpolation : Tc,R,N
  property supportsInt64 : Tc,R,N
  property supportsFixedLinePointFillDepthGradient : Tc,R,N
  property supportsLateEvalEvent : Tc,R,N
  property supportsNonZeroTextureWriteLOD : Tc,R,N
  property supportsSharedTextureHandles : Tc,R,N
  property supportsBufferPrefetchStatistics : Tc,R,N
  property supportsLimitedYUVFormats : Tc,R,N
  property supportsNonPrivateDepthStencilTextures : Tc,R,N
  property supportsNonPrivateMSAATextures : Tc,R,N
  property supportsSharedStorageHeapResources : Tc,R,N
  property supportsSharedStorageTextures : Tc,R,N
  property supportsLinearTextureFromSharedBuffer : Tc,R,N
  property supportsPipelineLibraries : Tc,R,N
  property supportsFragmentOnlyEncoders : Tc,R,N
  property supportsBufferWithIOSurface : Tc,R,N
  property supportsProgrammableBlending : Tc,R,N
  property supportsRenderToLinearTextures : Tc,R,N
  property supportsMemorylessRenderTargets : Tc,R,N
  property supportsFastMathInfNaNPropagation : Tc,R,N
  property supportsInvariantVertexPosition : Tc,R,N
  property supportsShaderLODAverage : Tc,R,N
  property supportsRelaxedTextureViewRequirements : Tc,R,N
  property supportsSeparateDepthStencil : Tc,R,N
  property supportsGPUStatistics : Tc,R,N
  property supportsCompressedTextureViewSPI : Tc,R,N
  property supportsRenderTargetTextureRotation : Tc,R,N
  property supportsDynamicControlPointCount : Tc,R,N
  property supportsIABHashForTools : Tc,R,N
  property supportsBinaryArchives : Tc,R,N
  property supportsBinaryLibraries : Tc,R,N
  property supportsDeadlineProfile : Tc,R,N
  property supportsFillTexture : Tc,R,N
  property supportsSetThreadgroupPackingDisabled : Tc,R,N
  property supportsASTCTextureCompression : Tc,R,N
  property supportsExtendedYUVFormats : Tc,R,N
  property supportsPublicXR10Formats : Tc,R,N
  property supportsSRGBwrites : Tc,R,N
  property supportsDepthClipMode : Tc,R,N
  property supportsResourceHeaps : Tc,R,N
  property supportsArgumentBuffers : Tc,R,N
  property supportsPacked32TextureBufferWrites : Tc,R,N
  property supports3DASTCTextures : Tc,R,N
  property supportsExtendedXR10Formats : Tc,R,N
  property supportsFragmentBufferWrites : Tc,R,N
  property supportsCountingOcclusionQuery : Tc,R,N
  property supportsBaseVertexInstanceDrawing : Tc,R,N
  property supportsIndirectDrawAndDispatch : Tc,R,N
  property supportsTessellation : Tc,R,N
  property supportsReadWriteBufferArguments : Tc,R,N
  property supportsArrayOfTextures : Tc,R,N
  property supportsArrayOfSamplers : Tc,R,N
  property supportsCombinedMSAAStoreAndResolveAction : Tc,R,N
  property supportsMutableTier1ArgumentBuffers : Tc,R,N
  property supportsSamplerCompareFunction : Tc,R,N
  property supportsMSAADepthResolve : Tc,R,N
  property supportsMSAAStencilResolve : Tc,R,N
  property supportsMSAADepthResolveFilter : Tc,R,N
  property supportsGFXIndirectCommandBuffers : Tc,R,N
  property supportsCMPIndirectCommandBuffers : Tc,R,N
  property supportsIndirectStageInRegion : Tc,R,N
  property supportsIndirectTextures : Tc,R,N
  property supportsNorm16BCubicFiltering : Tc,R,N
  property supportsTextureOutOfBoundsReads : Tc,R,N
  property supportsTextureSwizzle : Tc,R,N
  property supportsAlphaYUVFormats : Tc,R,N
  property supportsMemoryOrderAtomics : Tc,R,N
  property supportsQuadGroup : Tc,R,N
  property supportsRenderTextureWrites : Tc,R,N
  property supportsImageBlocks : Tc,R,N
  property supportsTileShaders : Tc,R,N
  property supportsImageBlockSampleCoverageControl : Tc,R,N
  property supportsNativeHardwareFP16 : Tc,R,N
  property supportsPostDepthCoverage : Tc,R,N
  property supportsMipLevelsSmallerThanBlockSize : Tc,R,N
  property supportsNonUniformThreadgroupSize : Tc,R,N
  property supportsReadWriteTextureArguments : Tc,R,N
  property supportsReadWriteTextureCubeArguments : Tc,R,N
  property supportsTextureCubeArray : Tc,R,N
  property supportsQuadShufflesAndBroadcast : Tc,R,N
  property supportsConcurrentComputeDispatch : Tc,R,N
  property supportsRenderPassWithoutRenderTarget : Tc,R,N
  property supportsRasterOrderGroups : Tc,R,N
  property supportsRasterOrderGroupsColorAttachment : Tc,R,N
  property supportsDynamicAttributeStride : Tc,R,N
  property supportsLinearTexture2DArray : Tc,R,N
  property supportsNonSquareTileShaders : Tc,R,N
  property supportsSeparateVisibilityAndShadingRate : Tc,R,N
  property supports2DLinearTexArraySPI : Tc,R,N
  property supportsLayeredRendering : Tc,R,N
  property supportsViewportAndScissorArray : Tc,R,N
  property supportsIndirectTessellation : Tc,R,N
  property supportsMSAAStencilResolveFilter : Tc,R,N
  property supportsStencilFeedback : Tc,R,N
  property supportsFP32TessFactors : Tc,R,N
  property supportsUnalignedVertexFetch : Tc,R,N
  property supportsExtendedVertexFormats : Tc,R,N
  property supportsResourceDetachBacking : Tc,R,N
  property supportsBufferWithAddressRanges : Tc,R,N
  property supportsHeapWithAddressRanges : Tc,R,N
  property supportsSIMDGroup : Tc,R,N
  property supportsShaderMinLODClamp : Tc,R,N
  property supportsSIMDShufflesAndBroadcast : Tc,R,N
  property supportsWritableArrayOfTextures : Tc,R,N
  property supportsVariableRateRasterization : Tc,R,N
  property supportsYCBCRFormats : Tc,R,N
  property supportsYCBCRFormatsPQ : Tc,R,N
  property supportsYCBCRFormats12 : Tc,R,N
  property supportsYCBCRFormatsXR : Tc,R,N
  property supportsASTCHDRTextureCompression : Tc,R,N
  property supportsSparseTextures : Tc,R,N
  property supportsSparseHeaps : Tc,R,N
  property supportsIndirectWritableTextures : Tc,R,N
  property supportsFunctionPointers : Tc,R,N
  property supportsDynamicLibraries : Tc,R,N
  property supportsStatefulDynamicLibraries : Tc,R,N
  property supportsRenderDynamicLibraries : Tc,R,N
  property supportsFunctionPointersFromRender : Tc,R,N
  property supportsSharedFunctionTables : Tc,R,N
  property supportsRaytracingFromRender : Tc,R,N
  property supportsPrimitiveMotionBlur : Tc,R,N
  property supportsRayTracingExtendedVertexFormats : Tc,R,N
  property supportsHeapAccelerationStructureAllocation : Tc,R,N
  property supportsRayTracingPerPrimitiveData : Tc,R,N
  property supportsRayTracingTraversalMetrics : Tc,R,N
  property supportsRayTracingBuffersFromTables : Tc,R,N
  property supportsRayTracingAccelerationStructureCPUDeserialization : Tc,R,N
  property supportsRayTracingMultiLevelInstancing : Tc,R,N
  property supportsRayTracingIndirectInstanceAccelerationStructureBuild : Tc,R,N
  property supportsRayTracingGPUTableUpdateBuffers : Tc,R,N
  property supportsRayTracingCurves : Tc,R,N
  property supportsShaderBarycentricCoordinates : Tc,R,N
  property supportsBlackOrWhiteSamplerBorderColors : Tc,R,N
  property supportsMirrorClampToEdgeSamplerMode : Tc,R,N
  property supportsSIMDReduction : Tc,R,N
  property supportsDepthClipModeClampExtended : Tc,R,N
  property supportsTexture2DMultisampleArray : Tc,R,N
  property supportsForceSeamsOnCubemaps : Tc,R,N
  property supportsFloat16BCubicFiltering : Tc,R,N
  property supportsFloat16InfNanFiltering : Tc,R,N
  property supportsRTZRounding : Tc,R,N
  property supportsAnisoSampleFix : Tc,R,N
  property supportsYCBCRPackedFormatsPQ : Tc,R,N
  property supportsYCBCRPackedFormats12 : Tc,R,N
  property supportsYCBCRPackedFormatsXR : Tc,R,N
  property supportsBufferBoundsChecking : Tc,R,N
  property supportsForkJoin : Tc,R,N
  property supportsDevicePartitioning : Tc,R,N
  property supportsComputeCompressedTextureWrite : Tc,R,N
  property supportsSIMDGroupMatrix : Tc,R,N
  property supportsInterchangeTiled : Tc,R,N
  property supportsQuadReduction : Tc,R,N
  property supportsVirtualSubstreams : Tc,R,N
  property supportsSIMDShuffleAndFill : Tc,R,N
  property supportsBfloat16Format : Tc,R,N
  property supportsSparseDepthAttachments : Tc,R,N
  property supportsAtomicUlongVoidMinMax : Tc,R,N
  property supportsLossyCompression : Tc,R,N
  property supportsAtomicFloat : Tc,R,N
  property supportsMeshShaders : Tc,R,N
  property supportsFunctionPointersFromMesh : Tc,R,N
  property supportsMeshShadersInICB : Tc,R,N
  property supportsMeshRenderDynamicLibraries : Tc,R,N
  property supportsBfloat16Buffers : Tc,R,N
  property supportsCommandBufferJump : Tc,R,N
  property supportsColorSpaceConversionMatrixSelection : Tc,R,N
  property supportsPerPlaneCompression : Tc,R,N
  property supportsConditionalLoadStore : Tc,R,N
  property supportsStackOverflowErrorCode : Tc,R,N
  property supportsRayTracingICBs : Tc,R,N
  property supportsPerformanceStateAssertion : Tc,R,N
  property supportsExplicitVisibilityGroups : Tc,R,N
  property supportsRayTracingMatrixLayout : Tc,R,N
  property supportsRayTracingDirectIntersectionResultAccess : Tc,R,N
  property supportsRayTracingPerComponentMotionInterpolation : Tc,R,N
  property supportsExtendedSamplerLODBiasRange : Tc,R,N
  property supportsDeviceCoherency : Tc,R,N
  property bufferRobustnessSupport : TQ,R
  property deviceCreationFlags : TQ,R
  property gpuAssertionsEnabled : Tc,GareGPUAssertionsEnabled,SsetGPUAssertionsEnabled:
  property writableHeapsEnabled : Tc,GareWritableHeapsEnabled,SsetWritableHeapsEnabled:
  property commandBufferErrorOptions : TQ,N
  property BCTextureCompressionSupported : Tc,R,GisBCTextureCompressionSupported
  property targetDeviceInfo : Tr^{MTLTargetDeviceArch=QI*},R
  property targetDeviceArchitecture : T@"MTLTargetDeviceArchitecture",R
  property shaderDebugInfoCaching : Tc,?
  property systemDefaultDevice : Tc,?,R,GisSystemDefaultDevice
  property ASTCPixelFormatsSupported : Tc,?,R,GisASTCPixelFormatsSupported
  property framebufferReadSupported : Tc,?,R,GisFramebufferReadSupported
  property magicMipmapSupported : Tc,R,GisMagicMipmapSupported,V_magicMipmapSupported
  property halfFPConfig : TQ,R,V_halfFPConfig
  property singleFPConfig : TQ,R,V_singleFPConfig
  property doubleFPConfig : TQ,R,V_doubleFPConfig
  property metalAssertionsEnabled : Tc,N,V_metalAssertionsEnabled
  property featureProfile : TQ,R,V_featureProfile
  property limits : Tr^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIffIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQ},R
  property maxFramebufferStorageBits : TQ,R
  property linearTextureArrayAlignmentBytes : TQ,R
  property linearTextureArrayAlignmentSlice : TQ,R
  property maxTileBuffers : TQ,R
  property maxTileTextures : TQ,R
  property maxTileSamplers : TQ,R
  property maxTileInlineDataSize : TQ,R
  property minTilePixels : TQ,R
  property maxColorAttachments : TQ,R
  property maxVertexAttributes : TQ,R
  property maxVertexBuffers : TQ,R
  property maxVertexTextures : TQ,R
  property maxVertexSamplers : TQ,R
  property maxVertexInlineDataSize : TQ,R
  property maxInterpolants : TQ,R
  property maxFragmentBuffers : TQ,R
  property maxFragmentTextures : TQ,R
  property maxFragmentSamplers : TQ,R
  property maxFragmentInlineDataSize : TQ,R
  property maxComputeBuffers : TQ,R
  property maxComputeTextures : TQ,R
  property maxComputeSamplers : TQ,R
  property maxComputeInlineDataSize : TQ,R
  property maxComputeLocalMemorySizes : TQ,R
  property maxTotalComputeThreadsPerThreadgroup : TQ,R
  property maxComputeThreadgroupMemory : TQ,R
  property maxLineWidth : Tf,R
  property maxPointSize : Tf,R
  property maxVisibilityQueryOffset : TQ,R
  property minConstantBufferAlignmentBytes : TQ,R
  property minBufferNoCopyAlignmentBytes : TQ,R
  property maxTextureWidth1D : TQ,R
  property maxTextureWidth2D : TQ,R
  property maxTextureHeight2D : TQ,R
  property maxTextureWidth3D : TQ,R
  property maxTextureHeight3D : TQ,R
  property maxTextureDepth3D : TQ,R
  property maxTextureDimensionCube : TQ,R
  property maxTextureLayers : TQ,R
  property linearTextureAlignmentBytes : TQ,R
  property iosurfaceTextureAlignmentBytes : TQ,R
  property iosurfaceReadOnlyTextureAlignmentBytes : TQ,R
  property deviceLinearTextureAlignmentBytes : TQ,R
  property deviceLinearReadOnlyTextureAlignmentBytes : TQ,R
  property maxFunctionConstantIndices : TQ,R
  property maxComputeThreadgroupMemoryAlignmentBytes : TQ,R
  property maxInterpolatedComponents : TQ,R
  property maxTessellationFactor : TQ,R
  property maxIndirectBuffers : TQ,R
  property maxIndirectTextures : TQ,R
  property maxIndirectSamplers : TQ,R
  property maxIndirectSamplersPerDevice : TQ,R
  property maxFenceInstances : TQ,R
  property maxViewportCount : TQ,R
  property maxCustomSamplePositions : TQ,R
  property maxVertexAmplificationFactor : TQ,R
  property maxVertexAmplificationCount : TQ,R
  property maxTextureBufferWidth : TQ,R
  property maxComputeAttributes : TQ,R
  property maxIOCommandsInFlight : TQ,R
  property maxPredicatedNestingDepth : TQ,R
  property maxAccelerationStructureLevels : TQ,R
  property maxConstantBufferArguments : TQ,R
  property acceleratorPort : TI,R
  property supportPriorityBand : Tc,R
  property sharedMemorySize : TQ,R
  property dedicatedMemorySize : TQ,R
  property currentCommandQueueCount : TQ,R
  property commandQueueLimit : TQ,R
  property indirectArgumentBufferCapabilities : T{IndirectArgumentBufferCapabilities=b1b1b1b29},R
  property quadDataSharingSupported : Tc,?,R,GisQuadDataSharingSupported,V_quadDataSharingSupported
  property sparseTexturesSupport : TQ,?,R
  property float32FilteringSupported : Tc,R,GisFloat32FilteringSupported
  property msaa32bSupported : Tc,R,GisMsaa32bSupported
  property RTZRoundingSupported : Tc,R,GisRTZRoundingSupported
  property defaultTextureWriteRoundingMode : Tq,R
  property AnisoSampleFixSupported : Tc,R,GisAnisoSampleFixSupported
  property FixedLinePointFillDepthGradientSupported : Tc,R,GisFixedLinePointFillDepthGradientSupported
  property samplerReductionModeSupport : TQ,R
  property largeMRTSupported : Tc,R,GisLargeMRTSupported
  property maxRasterizationRateLayerCount : TQ,R
  property RGB10A2GammaSupported : Tc,?,R,GisRGB10A2GammaSupported
  property CustomBorderColorSupported : Tc,?,R,GisCustomBorderColorSupported
  property ClampToHalfBorderSupported : Tc,?,R,GisClampToHalfBorderSupported
  property placementHeapSupported : Tc,R,GisPlacementHeapSupported
  property GPUBVHBuilder : T@"MTLGPUBVHBuilder",R
  property requiresRaytracingEmulation : Tc,R
  property latestSupportedGenericBVHVersion : TQ,R
  property pluginData : T@"NSDictionary",C,N
  property requiresMeshShaderEmulation : Tc,R
  property maxConcurrentExecutingCompilationTasks : TQ,R
  property maxAccelerationStructureTraversalDepth : TQ,R
  property requiresBFloat16Emulation : Tc,R
  property name : T@"NSString",R
  property registryID : TQ,R
  property architecture : T@"MTLArchitecture",R,V_architecture
  property maxThreadsPerThreadgroup : T{?=QQQ},R,V_maxThreadsPerThreadgroup
  property lowPower : Tc,R,GisLowPower
  property headless : Tc,R,GisHeadless
  property removable : Tc,R,GisRemovable
  property hasUnifiedMemory : Tc,R
  property recommendedMaxWorkingSetSize : TQ,R
  property location : TQ,R
  property locationNumber : TQ,R
  property maxTransferRate : TQ,R
  property depth24Stencil8PixelFormatSupported : Tc,R,GisDepth24Stencil8PixelFormatSupported,V_depth24Stencil8PixelFormatSupported
  property readWriteTextureSupport : TQ,R,V_readWriteTextureSupport
  property argumentBuffersSupport : TQ,R,V_argumentBuffersSupport
  property rasterOrderGroupsSupported : Tc,R,GareRasterOrderGroupsSupported,V_rasterOrderGroupsSupported
  property currentAllocatedSize : TQ,R
  property maxThreadgroupMemoryLength : TQ,R,V_maxThreadgroupMemoryLength
  property maxArgumentBufferSamplerCount : TQ,R
  property programmableSamplePositionsSupported : Tc,R,GareProgrammableSamplePositionsSupported
  property peerGroupID : TQ,R
  property peerIndex : TI,R
  property peerCount : TI,R
  property sparseTileSizeInBytes : TQ,R
  property maxBufferLength : TQ,R
  property supportsRaytracing : Tc,R
  property shouldMaximizeConcurrentCompilation : Tc
  property maximumConcurrentCompilationTaskCount : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (174):
    - dealloc  : v16@0:8  imp=0x7ffb044c6ceb
    - .cxx_destruct  : v16@0:8  imp=0x7ffb044cdfce
    - .cxx_construct  : @16@0:8  imp=0x7ffb044ce019
    - vendorName  : @16@0:8  imp=0x7ffb044c65f4
    - newCommandQueue  : @16@0:8  imp=0x7ffb044c6d29
    - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb044cc95c
    - tileSizeWithSparsePageSize:textureType:pixelFormat:sampleCount:  : {?=QQQ}48@0:8q16Q24Q32Q40  imp=0x7ffb044cccee
    - architecture  : @16@0:8  imp=0x7ffb044cdee8
    - areBarycentricCoordsSupported  : c16@0:8  imp=0x7ffb044c91ef
    - areProgrammableSamplePositionsSupported  : c16@0:8  imp=0x7ffb044cca41
    - areRasterOrderGroupsSupported  : c16@0:8  imp=0x7ffb044cca6d
    - argumentBuffersSupport  : Q16@0:8  imp=0x7ffb044cdfac
    - copyIOSurfaceSharedTextureProperties:  : @24@0:8@16  imp=0x7ffb044c8eac
    - counterSets  : @16@0:8  imp=0x7ffb044cd10a
    - currentPerformanceState  : q16@0:8  imp=0x7ffb044cdcca
    - doubleFPConfig  : Q16@0:8  imp=0x7ffb044cdf69
    - familyName  : @16@0:8  imp=0x7ffb044c6605
    - featureProfile  : Q16@0:8  imp=0x7ffb044cdec6
    - halfFPConfig  : Q16@0:8  imp=0x7ffb044cdf47
    - heapBufferSizeAndAlignWithLength:options:  : {?=QQ}32@0:8Q16Q24  imp=0x7ffb044cb21d
    - heapTextureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ffb044cb168
    - indirectArgumentBufferCapabilities  : {IndirectArgumentBufferCapabilities=b1b1b1b29}16@0:8  imp=0x7ffb044cb70c
    - indirectArgumentBufferDecodingData  : @16@0:8  imp=0x7ffb044cb445
    - isASTCPixelFormatsSupported  : c16@0:8  imp=0x7ffb044cb100
    - isDepth24Stencil8PixelFormatSupported  : c16@0:8  imp=0x7ffb044cded7
    - isFramebufferReadSupported  : c16@0:8  imp=0x7ffb044cb108
    - isMagicMipmapSupported  : c16@0:8  imp=0x7ffb044cdf36
    - isQuadDataSharingSupported  : c16@0:8  imp=0x7ffb044cdfbd
    - isVendorSliceCompatibleWithDeploymentTarget:platform:sdkVersion:compilerPluginVersion:  : c32@0:8I16I20I24I28  imp=0x7ffb044cde62
    - maxPredicatedNestingDepth  : Q16@0:8  imp=0x7ffb044cda2d
    - maxThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb044cdf25
    - maxThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ffb044cdef9
    - metalAssertionsEnabled  : c16@0:8  imp=0x7ffb044cdf7a
    - minLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb044c7270
    - minimumTextureBufferAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb044cca9b
    - motionEstimatorCapabilities  : @16@0:8  imp=0x7ffb044c6627
    - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ffb044cb412
    - newBinaryLibraryWithOptions:url:error:  : @40@0:8Q16@24^@32  imp=0x7ffb044ca0e0
    - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ffb044c6e70
    - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ffb044c6f89
    - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ffb044c70f2
    - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ffb044c706c
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb044c6d8b
    - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ffb044c6d57
    - newCounterSampleBufferWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb044cd536
    - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb044c723d
    - newFence  : @16@0:8  imp=0x7ffb044cca02
    - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ffb044cb22b
    - newIndirectArgumentBufferLayoutWithStructType:  : @24@0:8@16  imp=0x7ffb044cb3df
    - newIndirectCommandBufferWithDescriptor:maxCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb044cb717
    - newIndirectComputeCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb044cc9cf
    - newIndirectRenderCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb044cc929
    - newPerformanceStateAssertion:error:  : @32@0:8q16^@24  imp=0x7ffb044cda38
    - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ffb044cd7b6
    - newRenderPipelineStateWithTileDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb044c9e27
    - newRenderPipelineStateWithTileDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb044c9e17
    - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb044c9e2d
    - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb044c9e1f
    - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb044c9211
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb044c72af
    - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ffb044c8a28
    - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ffb044c8cb5
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb044ca22f
    - productName  : @16@0:8  imp=0x7ffb044c6616
    - readWriteTextureSupport  : Q16@0:8  imp=0x7ffb044cdf9b
    - reserveResourceIndicesForResourceType:indices:indexCount:  : v40@0:8Q16^Q24Q32  imp=0x7ffb044cb46f
    - resourcePatchingTypeForResourceType:  : Q24@0:8Q16  imp=0x7ffb044cb453
    - sampleTimestamps:gpuTimestamp:  : v32@0:8^Q16^Q24  imp=0x7ffb044cd758
    - samplerReductionModeSupport  : Q16@0:8  imp=0x7ffb044c72a4
    - setIndirectArgumentBufferDecodingData:  : v24@0:8@16  imp=0x7ffb044cb44d
    - setMetalAssertionsEnabled:  : v20@0:8c16  imp=0x7ffb044cdf8b
    - singleFPConfig  : Q16@0:8  imp=0x7ffb044cdf58
    - sparseTexturesSupport  : Q16@0:8  imp=0x7ffb044ccce6
    - sparseTileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ffb044ccd8e
    - supportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ffb044cc9c4
    - supportsCommandBufferJump  : c16@0:8  imp=0x7ffb044c91f7
    - supportsDynamicAttributeStride  : c16@0:8  imp=0x7ffb044cca62
    - supportsDynamicLibraries  : c16@0:8  imp=0x7ffb044cb11e
    - supportsFunctionPointers  : c16@0:8  imp=0x7ffb044cb152
    - supportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ffb044cde4c
    - supportsGlobalVariableRelocation  : c16@0:8  imp=0x7ffb044cb134
    - supportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ffb044cb129
    - supportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ffb044cb13f
    - supportsInt64  : c16@0:8  imp=0x7ffb044cca57
    - supportsMeshShaders  : c16@0:8  imp=0x7ffb044cb147
    - supportsPrimitiveType:  : c24@0:8Q16  imp=0x7ffb044c9202
    - supportsProgrammableBlending  : c16@0:8  imp=0x7ffb044cb113
    - supportsPullModelInterpolation  : c16@0:8  imp=0x7ffb044cca4c
    - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ffb044cd7ae
    - supportsRayTracingGPUTableUpdateBuffers  : c16@0:8  imp=0x7ffb044cde57
    - supportsSampleCount:  : c24@0:8Q16  imp=0x7ffb044cb0d5
    - supportsTLS  : c16@0:8  imp=0x7ffb044cd7be
    - targetDeviceArchitecture  : @16@0:8  imp=0x7ffb044ca213
    - targetDeviceInfo  : ^{MTLTargetDeviceArch=QI*}16@0:8  imp=0x7ffb044ca10f
    - freeVisibleFunctionKey:keySize:  : v32@0:8^v16Q24  imp=0x7ffb044ca1ff
    - freeComputeFunctionKey:keySize:  : v32@0:8^v16Q24  imp=0x7ffb044ca014
    - compiler  : @16@0:8  imp=0x7ffb044c6975
    - computeFunctionKeyWithComputePipelineDescriptor:options:keySize:  : ^v40@0:8@16Q24^Q32  imp=0x7ffb044c9e33
    - computeVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ffb044ca021
    - counters  : @16@0:8  imp=0x7ffb044ccdc7
    - fragmentFunctionKeyWithRenderPipelineDescriptor:options:previousStateVariant:fragmentKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb044c9ac7
    - fragmentVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ffb044c9b9d
    - freeComputeLibraryKey:libraryKeySize:  : v32@0:8^v16Q24  imp=0x7ffb044ca185
    - freeFragmentFunctionKey:fragmentKeySize:  : v32@0:8^v16Q24  imp=0x7ffb044c9b90
    - freeMeshFunctionKey:meshKeySize:  : v32@0:8^v16Q24  imp=0x7ffb044ca329
    - freeObjectFunctionKey:objectKeySize:  : v32@0:8^v16Q24  imp=0x7ffb044ca2bf
    - freeTranslatedDriverCompilerOptions:compilerOptionsSize:  : v32@0:8^*16Q24  imp=0x7ffb044c992f
    - freeVertexFunctionKey:vertexKeySize:  : v32@0:8^v16Q24  imp=0x7ffb044c9d69
    - getComputeFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb044c9972
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:forComputeVariant:  : v48@0:8^^Q16^^Q24^Q32@40  imp=0x7ffb044ca577
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:forVertexVariant:fragmentVariant:  : v56@0:8^^Q16^^Q24^Q32@40@48  imp=0x7ffb044ca336
    - getFragmentFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb044c9a04
    - getIntersectionFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb044c9ab5
    - getMeshFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb044c9a55
    - getObjectFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb044c9a4d
    - getVertexFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb044c99bb
    - getVisibleFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb044c9a5d
    - initWithAcceleratorPort:  : @20@0:8I16  imp=0x7ffb044c6afc
    - initialKernelCommandShmemSize  : I16@0:8  imp=0x7ffb044c695f
    - initialSegmentListShmemSize  : I16@0:8  imp=0x7ffb044c696a
    - libraryKeyWithComputePipelineDescriptor:options:keySize:  : ^v40@0:8@16Q24^Q32  imp=0x7ffb044ca11f
    - llvmVersion  : i16@0:8  imp=0x7ffb044cca7e
    - meshFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:meshKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb044ca2cc
    - newComputePipelineWithDescriptor:variant:  : @32@0:8@16@24  imp=0x7ffb044ca05c
    - newRenderPipelineWithDescriptor:vertexVariant:fragmentVariant:  : @40@0:8@16@24@32  imp=0x7ffb044c9db1
    - newTranslatedDriverCompilerOptions:compilerOptionsSize:  : ^*32@0:8@16^Q24  imp=0x7ffb044c9244
    - objectFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:objectKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb044ca262
    - pipelinePerformanceStatisticsWithComputeVariant:compileTimeOutput:  : @32@0:8@16@24  imp=0x7ffb044caf26
    - pipelinePerformanceStatisticsWithVertexVariant:fragmentVariant:vertexCompileTimeOutput:fragmentCompileTimeOutput:  : @48@0:8@16@24@32@40  imp=0x7ffb044ca753
    - vertexFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:vertexKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb044c9bd8
    - vertexVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ffb044c9d76
    - visibleFunctionKey:withFunctionDescriptor:keySize:  : ^v40@0:8@16@24^Q32  imp=0x7ffb044ca199
    - newCNNConvolutionGradientWithDescriptor:convolutionData:  : @32@0:8@16^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}24  imp=0x7ffb044ccca4
    - newCNNConvolutionWithDescriptor:convolutionData:  : @32@0:8@16^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}24  imp=0x7ffb044ccba2
    - newCNNDilatedPoolingMaxWithKernelWidth:kernelHeight:strideInPixelsX:strideInPixelsY:dilationRateX:dilationRateY:  : @64@0:8Q16Q24Q32Q40Q48Q56  imp=0x7ffb044ccc94
    - newCNNNeuronWithNeuronType:neuronParameterA:neuronParameterB:neuronParameterC:  : @32@0:8i16f20f24f28  imp=0x7ffb044ccc9c
    - newCNNPoolingAverageWithKernelWidth:kernelHeight:strideInPixelsX:strideInPixelsY:  : @48@0:8Q16Q24Q32Q40  imp=0x7ffb044ccc3c
    - newCNNPoolingMaxWithKernelWidth:kernelHeight:strideInPixelsX:strideInPixelsY:  : @48@0:8Q16Q24Q32Q40  imp=0x7ffb044ccbe4
    - newMatrixMultiplicationWithTransposeLeft:transposeRight:resultRows:resultColumns:interiorColumns:alpha:beta:  : @64@0:8c16c20Q24Q32Q40d48d56  imp=0x7ffb044ccacc
    - newMatrixVectorMultiplicationWithTranspose:rows:columns:alpha:beta:  : @52@0:8c16Q20Q28d36d44  imp=0x7ffb044ccb3b
    - currentPowerState  : I16@0:8  imp=0x7ffb044cdca8
    - InitializeHeapArgs:index:blockSize:  : v32@0:8^{VendorNewTextureDataStruc={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}{?=[6[15{?=IIIISSSSSSSS(?=^{?}Q)}]]}{IntelResourceInfo=IIISSIIIIIIIIIIIIIIICC(?={?=b1b1b1b1b1b1b1b1b1b1b1}S)}}16I24I28  imp=0x7ffb044cca89
    - terminateDevice  : v16@0:8  imp=0x7ffb044c662f
    - cleanupTextureInfo:  : v24@0:8^{VendorNewTextureDataStruc={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}{?=[6[15{?=IIIISSSSSSSS(?=^{?}Q)}]]}{IntelResourceInfo=IIISSIIIIIIIIIIIIIIICC(?={?=b1b1b1b1b1b1b1b1b1b1b1}S)}}16  imp=0x7ffb044cb3d2
    - closelibISAProfilerDynLibrary  : v16@0:8  imp=0x7ffb044ca71e
    - fenceGroupPool  : ^{FenceGroupPool={FenceGroupList=^{FenceGroup}}{FenceGroupAllocationBlockList=^{FenceGroupAllocationBlock}}@}16@0:8  imp=0x7ffb044cca31
    - fixedHeapAllocator:  : ^v20@0:8I16  imp=0x7ffb044c65b0
    - generateUUID256:archSubType:  : v28@0:8^{?=[32C]}16I24  imp=0x7ffb044c6a5c
    - getCopyKernels  : ^{ChalKernels=I^{CHAL_DECODED_BINARY_INFO}}16@0:8  imp=0x7ffb044c69e1
    - getGlobalMemoryBuffer  : @16@0:8  imp=0x7ffb044c693e
    - getGlobalMemoryBuffer:  : @24@0:8^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16  imp=0x7ffb044c689d
    - getGlobalMemoryBufferHeader  : ^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16@0:8  imp=0x7ffb044c694f
    - getMsaaCopyKernels  : ^{ChalKernels=I^{CHAL_DECODED_BINARY_INFO}}16@0:8  imp=0x7ffb044c6a08
    - getSIPKernel  : ^{ChalKernels=I^{CHAL_DECODED_BINARY_INFO}}16@0:8  imp=0x7ffb044c6a32
    - getScratchPageGPUAddress  : Q16@0:8  imp=0x7ffb044c6986
    - getUniqueID:  : Q20@0:8i16  imp=0x7ffb044c6997
    - getUniqueID:clampMax:  : Q28@0:8i16Q20  imp=0x7ffb044c69b4
    - initializeComputeIndirectCommandBuffers  : v16@0:8  imp=0x7ffb044c5cee
    - initializeDevice:sharedRef:  : B32@0:8^{__IOAccelDevice=}16^{__IOAccelShared=}24  imp=0x7ffb044c51c9
    - initializeFixedAllocators  : c16@0:8  imp=0x7ffb044c5dac
    - initializeIndirectCommandBuffers  : c16@0:8  imp=0x7ffb044c5d19
    - isBinaryFunctionPointersSupported  : c16@0:8  imp=0x7ffb044ca224
    - isValidPerfAssertionState:  : B20@0:8I16  imp=0x7ffb044cdc87
    - mutexLockForCmdBufJump  : v16@0:8  imp=0x7ffb044c65d2
    - mutexUnlockForCmdBufJump  : v16@0:8  imp=0x7ffb044c65e3
    - newTextureWithDescriptor:buffer:offset:bytesPerRow:  : @48@0:8@16@24Q32Q40  imp=0x7ffb044c8d4f
    - newTiledTextureWithDescriptor:buffer:offset:bytesPerRow:  : @48@0:8@16@24Q32Q40  imp=0x7ffb044c90a7
    - openlibISAProfilerDynLibrary  : B16@0:8  imp=0x7ffb044ca66d
    - removePerfAssertionObject:  : v24@0:8@16  imp=0x7ffb044cdd9f
    - setPState:  : B24@0:8q16  imp=0x7ffb044cdd58
    - supportsBinaryFunctionPointers  : c16@0:8  imp=0x7ffb044cb15d
    - tileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ffb044ccd07
    - parsePropertyListFile  : v16@0:8  imp=0x7ffb044cd7c9
    - textureInfoFromDescriptor:size:args:argsSize:  : v44@0:8@16^Q24^{VendorNewTextureDataStruc={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}{?=[6[15{?=IIIISSSSSSSS(?=^{?}Q)}]]}{IntelResourceInfo=IIISSIIIIIIIIIIIIIIICC(?={?=b1b1b1b1b1b1b1b1b1b1b1}S)}}32I40  imp=0x7ffb044cb379

## MTLIGAccelHeap : MTLIOAccelHeap

- address: 0x7ffb43406080  ro: 0x7ffb40f6d9b8
- instance size: 184  ivar start: 184  flags: 0x0
  property unfilteredResourceOptions : TQ,R
  property gpuAddress : TQ,?,R,N
  property protectionOptions : TQ,?,R,N
  property memoryPoolId : TQ,R,N
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property storageMode : TQ,R
  property cpuCacheMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property size : TQ,R
  property usedSize : TQ,R
  property currentAllocatedSize : TQ,R
  property type : Tq,R
  property allocatedSize : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (4):
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb044aaa88
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb044aaaf1
    - newBufferWithLength:options:atOffset:  : @40@0:8Q16Q24Q32  imp=0x7ffb044aac22
    - newTextureWithDescriptor:atOffset:  : @32@0:8@16Q24  imp=0x7ffb044aad2b

## MTLIGAccelIndirectArgumentEncoder : MTLIOAccelIndirectArgumentEncoder

- address: 0x7ffb43406440  ro: 0x7ffb40f769b0
- instance size: 64  ivar start: 40  flags: 0x0
  ivar _pIGIndirectArgumentEncoder : ^{IGAccelIndirectArgumentEncoder=@@IIII*I^{IntelStateHeapAllocator}^{IntelStateHeapAllocator}^{IntelStateHeapAllocator}} @ 40 (size 8)
  ivar _encodedLength : Q @ 48 (size 8)
  ivar _encodedAlignment : Q @ 56 (size 8)
  property layout : T@"_MTLIndirectArgumentBufferLayout",R,N
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property encodedLength : TQ,R
  property alignment : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (18):
    - dealloc  : v16@0:8  imp=0x7ffb044f0bc6
    - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f0e0c
    - alignment  : Q16@0:8  imp=0x7ffb044f0c38
    - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ffb044f0df5
    - encodedLength  : Q16@0:8  imp=0x7ffb044f0c27
    - setArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ffb044f0c49
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb044f0c63
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb044f0c80
    - setComputePipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f0e8a
    - setComputePipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f0ea4
    - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f0e26
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f0d77
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f0d91
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f0cf9
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f0d13
    - setVisibleFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f0f08
    - setVisibleFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f0f22
    - initWithLayout:device:  : @32@0:8@16@24  imp=0x7ffb044f0a87

## MTLIGAccelIndirectCommandBuffer : MTLIOAccelIndirectCommandBuffer

- address: 0x7ffb43405fe0  ro: 0x7ffb40f6d0c8
- instance size: 416  ivar start: 400  flags: 0x0
  ivar _resourceIndex : Q @ 400 (size 8)
  ivar _uniqueIdentifier : Q @ 408 (size 8)
  property uniqueIdentifier : TQ,R,V_uniqueIdentifier
  property storageMode : TQ,R
  property gpuAddress : TQ,?,R,N
  property resourceIndex : TQ,?,R,N,V_resourceIndex
  property gpuHandle : TQ,R
  property size : TQ,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property cpuCacheMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property heap : T@"<MTLHeap>",R
  property heapOffset : TQ,R
  property allocatedSize : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ffb044a7d77
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb044a7da6
    - resourceIndex  : Q16@0:8  imp=0x7ffb044a7db7
    - initWithBuffer:descriptor:maxCommandCount:  : @40@0:8@16@24Q32  imp=0x7ffb044a7d09

## MTLIGAccelIndirectComputeCommandEncoder : NSObject

- address: 0x7ffb434060d0  ro: 0x7ffb40f6de48
- instance size: 264  ivar start: 16  flags: 0x0
  ivar _header : {sIGICBComputeHeader="common"{sIndirectCommandBufferDebugHeader="headerSize"Q"commandTypes"I"inheritPipelineState"C"inheritBuffers"C"maxVertexBufferBindCount"C"maxFragmentBufferBindCount"C"maxKernelBufferBindCount"C"maxObjectBufferBindCount"C"maxMeshBufferBindCount"C"supportRayTracing"C"supportDynamicAttributeStride"C"maxKernelThreadgroupMemoryBindCount"C"maxObjectThreadgroupMemoryBindCount"C"maxCount"Q}"id"Q"headerSize"I"bufferSize"I"gpuAddress"Q"maxTotalThreadsPerThreadGroup"I""{?="type"b1"inheritPipelineState"b1"inheritArguments"b1"supportsNonUniformDispatch"b1"WaStallBeforePostSyncOpOnGPGPU"b1"telemetry"b1"gtpin"b1"hasDynamicStride"b1""b24}"maxCount"I"maxKernelBindingIndex"I"commandTypes"I"encodeStatus"I"optimizeStatus"I"executionOffset"I"commandHeaderOffset"I"commandHeaderStride"I"commandHeaderSize"I"preambleOffset"I"preambleSize"I"commandOffset"I"commandSize"I"commandStride"I"commandErrorOffset"I"sshBaseOffset"I"sshSize"I"sshBTECount"I"dsbCmdHeaderOffset"I"dshBaseOffset"I"dshSize"I"dshIABSamplerHeapBaseOffset"I"dshIABSamplerHeapSize"I"dshIDTablesBaseOffset"I"dshIDTablesTotalSize"I"dshIDTableCount"I"dshIDTableSize"I"dshIDTableEntrySize"I"dshDataBaseOffset"I"dshPerCommandDataSize"I"dshTotalDataSize"I"scratchPageAddress"Q"initMediaIDLoads"I"lastPatchedEndIndex"I"dshAllocatorID"Q} @ 16 (size 224)
  ivar _device : @"MTLIGAccelDevice" @ 240 (size 8)
  ivar _buffer : @"MTLIGAccelBuffer" @ 248 (size 8)
  ivar _commandList : ^@ @ 256 (size 8)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ffb044afda8
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ffb044afe5e
    - initWithBuffer:device:  : @32@0:8@16@24  imp=0x7ffb044afc9e
    - objectAtIndexSubscript:  : @24@0:8Q16  imp=0x7ffb044aff18

## MTLIGAccelIndirectRenderCommandEncoder : NSObject

- address: 0x7ffb43405ef0  ro: 0x7ffb40f6b810
- instance size: 328  ivar start: 16  flags: 0x0
  ivar _header : {sIGIndirectRenderCommandHeader="common"{sIndirectCommandBufferDebugHeader="headerSize"Q"commandTypes"I"inheritPipelineState"C"inheritBuffers"C"maxVertexBufferBindCount"C"maxFragmentBufferBindCount"C"maxKernelBufferBindCount"C"maxObjectBufferBindCount"C"maxMeshBufferBindCount"C"supportRayTracing"C"supportDynamicAttributeStride"C"maxKernelThreadgroupMemoryBindCount"C"maxObjectThreadgroupMemoryBindCount"C"maxCount"Q}"sentinelStart"I"headerSize"I"bufferSize"I"maxVertexBindCount"I"maxFragmentBindCount"I"executionOffset"I"id"Q"gpuAddress"Q"flags"{sICBHeaderFlags="type"b1"inheritArguments"b1"inheritPipeline"b1"telemetry"b1"gtpin"b1"hasEDRAM"b1"hasDynamicStride"b1""b25}"encodeStatus"I"patchStatus"I"optimizeStatus"I"pad1"I"waFlags"{sICBWorkaroundFlags="WaForceCB0ToBeZeroWhenSendingPC"b1"reserved2"b31}"patchOffset"I"patchPsoOffset"I"patchDrawOffset"I"patchDrawStride"I"patchPso"{?="stride"I"vsLength"I"vsOffset"I"hsLength"I"hsOffset"I"dsLength"I"dsOffset"I"psLength"I"psOffset"I}"preambleOffset"I"commandStride"I"commandOffset"I"commandErrorOffset"I"constantOffset"I"constantStride"I"constantVsLength"I"constantVsOffset"I"constantVsBufferOffset"I"constantHsLength"I"constantHsOffset"I"constantHsBufferOffset"I"constantDsLength"I"constantDsOffset"I"constantDsBufferOffset"I"constantPsLength"I"constantPsOffset"I"constantPsBufferOffset"I"constantPsGlobalLength"I"constantPsGlobalOffset"I"constantDsbLength"I"constantDsbOffset"I"pipeControlAddress"Q"sentinelEnd"I} @ 16 (size 288)
  ivar _device : @"MTLIGAccelDevice" @ 304 (size 8)
  ivar _buffer : @"MTLIGAccelBuffer" @ 312 (size 8)
  ivar _commandList : ^@ @ 320 (size 8)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ffb0449d3f8
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ffb0449d4be
    - initWithBuffer:device:  : @32@0:8@16@24  imp=0x7ffb0449d33c
    - objectAtIndexSubscript:  : @24@0:8Q16  imp=0x7ffb0449d578

## MTLIGAccelParallelRenderCommandEncoder : MTLIOAccelParallelRenderCommandEncoder

- address: 0x7ffb434068f0  ro: 0x7ffb40f7c730
- instance size: 507  ivar start: 232  flags: 0x4
  ivar intelCommandStream : {CommandStreamRender="m_streamID"i"m_helpers"{CommandStreamHelpers="m_IOAFResourceList"^{IOAccelResourceList}"m_MTLResourceList"@"MTLResourceList""m_MTLPrivateResourceList"@"MTLResourceList""m_MTLCommandBuffer"@"MTLIOAccelCommandBuffer""m_MTLCommandBufferStorage"^{MTLIOAccelCommandBufferStorage}"m_channel"(IntelSegmentResourceFlags=""{?="isWritten"b1"Channel"b3"isKMDOperation"b1"isInternal"b1}"value"S)"m_segmentSplitThreshold"Q}"m_dbCommand"{CommandStreamDataBuffer="pStartPtr"Q"pCurrentPtr"Q"pEndPtr"Q"GPUoffset"Q"gpuAddress"Q"guardSize"I"startOffset"I"command_id_min"I"command_id_max"I"m_DBClassIndex"i}"m_sideband"{CommandStreamSideband="pStartPtr"Q"pCurrentPtr"Q"pEndPtr"Q"GPUoffset"Q"gpuAddress"Q"guardSize"I"startOffset"I}"m_dbSample"{CommandStreamDataBufferSample="pStartPtr"Q"pCurrentPtr"Q"pEndPtr"Q"GPUoffset"Q"gpuAddress"Q"guardSize"I"startOffset"I"m_sampleBufferResourceListID"I}"resolveLayerCount"S"resolveActions"{sResolveActions=""(?="flags"S""{?="storeColorResolve"b8"storeDepthResolve"b2"storeStencilResolve"b1"storeColorStore"b1})"depthFilter"C"stencilFilter"C}"pResolveResourceDesc"^{sResolveResourceDesc}} @ 232 (size 248)
  ivar mainRenderPassDescriptor : @"MTLRenderPassDescriptor" @ 480 (size 8)
  ivar loadRenderPassDescriptor : @"MTLRenderPassDescriptor" @ 488 (size 8)
  ivar storeRenderPassDescriptor : @"MTLRenderPassDescriptor" @ 496 (size 8)
  ivar hasLoad : c @ 504 (size 1)
  ivar hasStore : c @ 505 (size 1)
  ivar _separateCommits : c @ 506 (size 1)
  property separateCommits : Tc,V_separateCommits
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ffb0454281b
    - .cxx_construct  : @16@0:8  imp=0x7ffb04542d77
    - separateCommits  : c16@0:8  imp=0x7ffb04542d56
    - endEncoding  : v16@0:8  imp=0x7ffb04542567
    - renderCommandEncoder  : @16@0:8  imp=0x7ffb045423a8
    - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb04542431
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb045428aa
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb04542902
    - setSeparateCommits:  : v20@0:8c16  imp=0x7ffb04542d67
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb0454293e
    - initWithCommandBuffer:descriptor:  : @32@0:8@16@24  imp=0x7ffb045424cd
    - generateRenderPassDescriptors:  : v24@0:8@16  imp=0x7ffb0454297a

## MTLIGAccelRenderCommandEncoder : MTLIOAccelRenderCommandEncoder

- address: 0x7ffb434064e0  ro: 0x7ffb40f77768
- instance size: 168  ivar start: 120  flags: 0x0
  ivar _pIGRenderEncoder : ^v @ 120 (size 8)
  ivar _pMTLIGDevice : @"MTLIGAccelDevice" @ 128 (size 8)
  ivar _viewportCount : C @ 136 (size 1)
  ivar _pIGSampleBuffer : ^v @ 144 (size 8)
  ivar tileWidth : Q @ 152 (size 8)
  ivar tileHeight : Q @ 160 (size 8)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property tileWidth : TQ,R,VtileWidth
  property tileHeight : TQ,R,VtileHeight
  instance methods (130):
    - dealloc  : v16@0:8  imp=0x7ffb044f37eb
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb044f8d5b
    - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ffb044f5160
    - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f8493
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb044f3a05
    - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ffb044f855a
    - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f91d8
    - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ffb044f6442
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb044f84ff
    - addSplitHandler:  : v24@0:8@?16  imp=0x7ffb044f7a15
    - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ffb044f84a5
    - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ffb044f8134
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ffb044f7ef3
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ffb044f6ee8
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ffb044f6cc9
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb044f7343
    - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ffb044f7785
    - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb044f993f
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffb044f9dd9
    - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb044f9b8c
    - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ffb044f7cce
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ffb044f7aad
    - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ffb044f7570
    - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ffb044f6aab
    - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ffb044f688b
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb044f711e
    - endEncoding  : v16@0:8  imp=0x7ffb044f3879
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb044f8a22
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb044f8773
    - isMemorylessRender  : c16@0:8  imp=0x7ffb044f8cc0
    - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ffb044f7a75
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb044f8cce
    - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ffb044f6195
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb044f649f
    - setCullMode:  : v24@0:8Q16  imp=0x7ffb044f4f6f
    - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ffb044f4fe0
    - setDepthClipMode:  : v24@0:8Q16  imp=0x7ffb044f507e
    - setDepthStencilState:  : v24@0:8@16  imp=0x7ffb044f6202
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb044f6564
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb044f5730
    - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb044f5998
    - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb044f5825
    - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb044f5a2c
    - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f5d55
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb044f6010
    - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb044f6087
    - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f5e80
    - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f5b83
    - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ffb044f8cc8
    - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f5c4e
    - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ffb044f4f02
    - setLineWidth:  : v20@0:8f16  imp=0x7ffb044f79b5
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb044f9057
    - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb044f907f
    - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb044f90a2
    - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb044f902f
    - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f91b5
    - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb044f9245
    - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb044f9268
    - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f9125
    - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f9148
    - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb044f8d80
    - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb044f8da0
    - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb044f8d36
    - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f8eaa
    - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb044f8f34
    - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb044f8f54
    - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f8eca
    - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f8e20
    - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f8e40
    - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb044f900f
    - setPrimitiveRestartEnabled:index:  : v28@0:8c16Q20  imp=0x7ffb044f686b
    - setProvokingVertexMode:  : v24@0:8Q16  imp=0x7ffb044f6662
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb044f39ed
    - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ffb044f52c7
    - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ffb044f63e9
    - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ffb044f6396
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb044f65e3
    - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ffb044f8355
    - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ffb044f8428
    - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb044f84ab
    - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb044f846f
    - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb044f8475
    - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb044f847b
    - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb044f8469
    - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f848d
    - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb044f8499
    - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb044f849f
    - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f8481
    - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f8487
    - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ffb044f5692
    - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ffb044f4f69
    - setVertexAmplificationMode:value:  : v32@0:8Q16Q24  imp=0x7ffb044f8d30
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb044f4560
    - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb044f3c8b
    - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb044f4804
    - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb044f4667
    - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb044f3b0e
    - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb044f3d25
    - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb044f489b
    - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f4054
    - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb044f4265
    - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb044f4381
    - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f411d
    - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044f3ecb
    - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044f3f72
    - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ffb044f4a3c
    - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ffb044f4e0c
    - textureBarrier  : v16@0:8  imp=0x7ffb044f7a1b
    - tileHeight  : Q16@0:8  imp=0x7ffb044fa027
    - tileWidth  : Q16@0:8  imp=0x7ffb044fa016
    - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ffb044f84b1
    - useHeap:  : v24@0:8@16  imp=0x7ffb044f84e7
    - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ffb044f86ee
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb044f8599
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffb044f8615
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb044f85b4
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb044f865a
    - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ffb044f84cc
    - getUserRequestedSampleLocations  : Q16@0:8  imp=0x7ffb044fa13e
    - drawMeshThreadgroups:  : v40@0:8{?=QQQ}16  imp=0x7ffb044f9326
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb044f9524
    - drawMeshThreads:  : v40@0:8{?=QQQ}16  imp=0x7ffb044f9741
    - getEncoderType  : i16@0:8  imp=0x7ffb044fa038
    - getSampleListHeadTail  : ^{TelemetryEncoderNode=^{TelemetryEncoderNode}II^{TelemetrySampleList}^{TelemetrySampleList}}16@0:8  imp=0x7ffb044fa129
    - getTelemetryPointer  : ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{CommandStreamPrimary}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8  imp=0x7ffb044fa043
    - initWithCommandBuffer:descriptor:stateDescriptor:  : @40@0:8@16@24^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b1b1b1b1b3})}32  imp=0x7ffb044f354a
    - memoryBarrierWithResources:count:afterStage:beforeStage:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb044f7a8f
    - setTriangleFillMode:backFill:  : v32@0:8Q16Q24  imp=0x7ffb044f55f5
    - telemetrySample:syncBefore:sampleNow:  : v32@0:8^v16I24I28  imp=0x7ffb044fa057

## MTLIGAccelTexture : MTLIOAccelTexture

- address: 0x7ffb43406170  ro: 0x7ffb40f6f040
- instance size: 4624  ivar start: 576  flags: 0x4
  ivar m_Info : {MTLIGAccelTextureInfo="clientSharedROPrivate"^{IOAccelClientSharedROPrivate}"hwSurfaceState"{SGfxRenderSurfaceState=""(?=""{?="Reserved532"b6"MediaBoundaryPixelMode"b2"RenderCacheReadWriteMode"b1"SamplerL2BypassModeDisable"b1"VerticalLineStrideOffset"b1"VerticalLineStride"b1"TileMode"b2"SurfaceHorizontalAlignment"b2"SurfaceVerticalAlignment"b2"SurfaceFormat"b9"Astc_Enable"b1"SurfaceArray"b1"SurfaceType"b3"SurfaceQpitch"b15"Reserved_47"b3"CornerTexelMode"b1"BaseMipLevel"b5"MemoryObjectControlState_Reserved_56"b1"MemoryObjectControlState_IndexToMocsTables"b6"EnableUnormPathInColorPipe"b1"Width"b14"Reserved_78"b2"Height"b14"Reserved_94"b2"SurfacePitch"b18"Reserved_114"b1"StandardTilingModeExtensions"b1"TileAddressMappingMode"b1"Depth"b11"Reserved561"I"MipCount"b4"SurfaceMinLod"b4"MipTailStartLod"b4"Reserved_172"b2"CoherencyType"b1"Reserved_175"b3"TiledResourceMode"b2"EwaDisableForCube"b1"YOffset"b3"Reserved_184"b1"XOffset"b7"Reserved573"b15"YuvInterpolationEnable"b1"Reserved575"b16"ResourceMinLod"b12"Reserved_236"b4"ShaderChannelSelectAlpha"b3"ShaderChannelSelectBlue"b3"ShaderChannelSelectGreen"b3"ShaderChannelSelectRed"b3"Reserved_252"b2"MemoryCompressionEnable"b1"MemoryCompressionMode"b1"SurfaceBaseAddress"Q"QuiltWidth"b5"QuiltHeight"b5"ClearValueAddressEnable"b1"Reserved_331"b53"Reserved590"I"Reserved591"I"Reserved592"I"Reserved593"I}""{?="CubeFaceEnablePositiveZ"b1"CubeFaceEnableNegativeZ"b1"CubeFaceEnablePositiveY"b1"CubeFaceEnableNegativeY"b1"CubeFaceEnablePositiveX"b1"CubeFaceEnableNegativeX"b1"Reserved602"b26"Reserved603"I"Reserved604"I"Reserved605"I"Reserved606"I"Reserved607"I"Reserved608"I"Reserved609"I"Reserved610"Q"Reserved611"Q"Reserved612"I"Reserved613"I"Reserved614"I"Reserved615"I}""{?="Reserved618"I"Reserved619"I"Reserved620"I"Reserved621"I"Reserved_128"I"Reserved623"I"Reserved624"I"Reserved625"I"Reserved626"Q"Reserved627"Q"Reserved628"I"Reserved629"I"Reserved630"I"Reserved631"I}""{?="Reserved634"I"Reserved635"I"Reserved636"I"Reserved637"I"MultisamplePositionPaletteIndex"b3"NumberOfMultisamples"b3"MultisampledSurfaceStorageFormat"b1"RenderTargetViewExtent"b11"MinimumArrayElement"b11"RenderTargetAndSampleUnormRotation"b2"Reserved_159"b1"Reserved645"I"Reserved646"I"Reserved647"I"Reserved648"Q"Reserved649"Q"Reserved650"I"Reserved651"I"Reserved652"I"Reserved653"I}""{?="Reserved656"I"Reserved657"I"Reserved658"I"Reserved659"I"Reserved660"I"Reserved661"I"AuxiliarySurfaceMode"b3"AuxiliarySurfacePitch"b9"Reserved_204"b4"AuxiliarySurfaceQpitch"b15"Reserved_223"b1"Reserved667"I"Reserved668"Q"Reserved669"Q"Reserved670"I"Reserved671"I"Reserved672"I"Reserved673"I}""{?="Reserved676"I"Reserved677"I"Reserved678"I"Reserved679"I"Reserved680"I"Reserved681"I"YOffsetForUOrUvPlane"b14"Reserved_206"b2"XOffsetForUOrUvPlane"b14"HalfPitchForChroma"b1"SeparateUvPlaneEnable"b1"Reserved687"I"Reserved688"Q"Reserved689"b32"YOffsetForVPlane"b14"Reserved_366"b2"XOffsetForVPlane"b14"Reserved_382"b2"Reserved694"I"Reserved695"I"Reserved696"I"Reserved697"I}""{?="Reserved700"I"Reserved701"I"Reserved702"I"Reserved703"I"Reserved704"I"Reserved705"I"Reserved706"I"Reserved707"I"Reserved708"Q"Reserved709"b12"AuxiliarySurfaceBaseAddress"b52"Reserved711"I"Reserved712"I"Reserved713"I"Reserved714"I}""{?="Reserved717"I"Reserved718"I"Reserved719"I"Reserved720"I"Reserved721"I"Reserved722"I"Reserved723"I"Reserved724"I"Reserved725"Q"Reserved726"b21"AuxiliaryTableIndexForMediaCompressedSurface"b11"Reserved728"b32"Reserved729"I"Reserved730"I"Reserved731"I"Reserved732"I}""{?="Reserved735"I"Reserved736"I"Reserved737"I"Reserved738"I"Reserved739"I"Reserved740"I"Reserved741"I"Reserved742"I"Reserved743"Q"Reserved744"Q"Reserved745"b5"ClearColorConversionEnable"b1"ClearColorAddress"b26"ClearColorAddressHigh"b16"Reserved749"b16"Reserved750"I"Reserved751"I}""{?="Reserved754"I"Reserved755"I"Reserved756"I"Reserved757"I"Reserved758"I"Reserved759"I"Reserved760"I"Reserved761"I"Reserved762"Q"Reserved763"Q"Reserved764"I"Reserved765"I"Reserved766"I"Reserved767"I}""{?="Reserved770"I"Reserved771"I"Reserved772"I"Reserved773"I"Reserved774"I"Reserved775"I"Reserved776"I"Reserved777"I"Reserved778"Q"Reserved779"Q"Reserved780"I"Reserved781"I"Reserved782"I"Reserved783"I}""{?="Reserved786"I"Reserved787"I"Reserved788"I"Reserved789"I"Reserved790"I"Reserved791"I"Reserved792"I"Reserved793"I"Reserved794"Q"Reserved795"Q"RedClearColor"I"Reserved797"I"Reserved798"I"Reserved799"I}""{?="Reserved802"I"Reserved803"I"Reserved804"I"Reserved805"I"Reserved806"I"Reserved807"I"Reserved808"I"Reserved809"I"Reserved810"Q"Reserved811"Q"Reserved812"b6"ClearDepthAddressLow"b26"ClearDepthAddressHigh"b16"Reserved815"b16"Reserved816"I"Reserved817"I}""{?="Reserved820"I"Reserved821"I"Reserved822"I"Reserved823"I"Reserved824"I"Reserved825"I"Reserved826"I"Reserved827"I"Reserved828"Q"Reserved829"Q"Reserved830"I"Reserved831"I"Reserved832"I"Reserved_480"I}""{?="Reserved836"I"Reserved837"I"Reserved838"I"Reserved839"I"Reserved840"I"Reserved841"I"Reserved842"I"Reserved843"I"Reserved844"Q"Reserved845"Q"Reserved846"I"GreenClearColor"I"BlueClearColor"I"AlphaClearColor"I}""{?="Reserved852"I"Reserved853"I"Reserved854"I"Reserved855"I"Reserved856"I"Reserved857"I"Reserved858"I"Reserved859"I"Reserved860"Q"Reserved861"Q"Reserved862"I"Reserved_416"I"Reserved864"I"Reserved865"I}""{?="Reserved868"I"Reserved869"I"Reserved870"I"Reserved871"I"Reserved872"I"Reserved873"I"Reserved874"I"Reserved875"I"Reserved876"Q"Reserved877"Q"Reserved878"I"Reserved879"I"Reserved880"I"Reserved881"I}""{?="Overridden884"[12I]"HierarchicalDepthClearValue"f"Reserved886"b32"Reserved887"b32"Reserved888"b32})}"hwSurfaceStateTarget"{SGfxRenderSurfaceState=""(?=""{?="Reserved532"b6"MediaBoundaryPixelMode"b2"RenderCacheReadWriteMode"b1"SamplerL2BypassModeDisable"b1"VerticalLineStrideOffset"b1"VerticalLineStride"b1"TileMode"b2"SurfaceHorizontalAlignment"b2"SurfaceVerticalAlignment"b2"SurfaceFormat"b9"Astc_Enable"b1"SurfaceArray"b1"SurfaceType"b3"SurfaceQpitch"b15"Reserved_47"b3"CornerTexelMode"b1"BaseMipLevel"b5"MemoryObjectControlState_Reserved_56"b1"MemoryObjectControlState_IndexToMocsTables"b6"EnableUnormPathInColorPipe"b1"Width"b14"Reserved_78"b2"Height"b14"Reserved_94"b2"SurfacePitch"b18"Reserved_114"b1"StandardTilingModeExtensions"b1"TileAddressMappingMode"b1"Depth"b11"Reserved561"I"MipCount"b4"SurfaceMinLod"b4"MipTailStartLod"b4"Reserved_172"b2"CoherencyType"b1"Reserved_175"b3"TiledResourceMode"b2"EwaDisableForCube"b1"YOffset"b3"Reserved_184"b1"XOffset"b7"Reserved573"b15"YuvInterpolationEnable"b1"Reserved575"b16"ResourceMinLod"b12"Reserved_236"b4"ShaderChannelSelectAlpha"b3"ShaderChannelSelectBlue"b3"ShaderChannelSelectGreen"b3"ShaderChannelSelectRed"b3"Reserved_252"b2"MemoryCompressionEnable"b1"MemoryCompressionMode"b1"SurfaceBaseAddress"Q"QuiltWidth"b5"QuiltHeight"b5"ClearValueAddressEnable"b1"Reserved_331"b53"Reserved590"I"Reserved591"I"Reserved592"I"Reserved593"I}""{?="CubeFaceEnablePositiveZ"b1"CubeFaceEnableNegativeZ"b1"CubeFaceEnablePositiveY"b1"CubeFaceEnableNegativeY"b1"CubeFaceEnablePositiveX"b1"CubeFaceEnableNegativeX"b1"Reserved602"b26"Reserved603"I"Reserved604"I"Reserved605"I"Reserved606"I"Reserved607"I"Reserved608"I"Reserved609"I"Reserved610"Q"Reserved611"Q"Reserved612"I"Reserved613"I"Reserved614"I"Reserved615"I}""{?="Reserved618"I"Reserved619"I"Reserved620"I"Reserved621"I"Reserved_128"I"Reserved623"I"Reserved624"I"Reserved625"I"Reserved626"Q"Reserved627"Q"Reserved628"I"Reserved629"I"Reserved630"I"Reserved631"I}""{?="Reserved634"I"Reserved635"I"Reserved636"I"Reserved637"I"MultisamplePositionPaletteIndex"b3"NumberOfMultisamples"b3"MultisampledSurfaceStorageFormat"b1"RenderTargetViewExtent"b11"MinimumArrayElement"b11"RenderTargetAndSampleUnormRotation"b2"Reserved_159"b1"Reserved645"I"Reserved646"I"Reserved647"I"Reserved648"Q"Reserved649"Q"Reserved650"I"Reserved651"I"Reserved652"I"Reserved653"I}""{?="Reserved656"I"Reserved657"I"Reserved658"I"Reserved659"I"Reserved660"I"Reserved661"I"AuxiliarySurfaceMode"b3"AuxiliarySurfacePitch"b9"Reserved_204"b4"AuxiliarySurfaceQpitch"b15"Reserved_223"b1"Reserved667"I"Reserved668"Q"Reserved669"Q"Reserved670"I"Reserved671"I"Reserved672"I"Reserved673"I}""{?="Reserved676"I"Reserved677"I"Reserved678"I"Reserved679"I"Reserved680"I"Reserved681"I"YOffsetForUOrUvPlane"b14"Reserved_206"b2"XOffsetForUOrUvPlane"b14"HalfPitchForChroma"b1"SeparateUvPlaneEnable"b1"Reserved687"I"Reserved688"Q"Reserved689"b32"YOffsetForVPlane"b14"Reserved_366"b2"XOffsetForVPlane"b14"Reserved_382"b2"Reserved694"I"Reserved695"I"Reserved696"I"Reserved697"I}""{?="Reserved700"I"Reserved701"I"Reserved702"I"Reserved703"I"Reserved704"I"Reserved705"I"Reserved706"I"Reserved707"I"Reserved708"Q"Reserved709"b12"AuxiliarySurfaceBaseAddress"b52"Reserved711"I"Reserved712"I"Reserved713"I"Reserved714"I}""{?="Reserved717"I"Reserved718"I"Reserved719"I"Reserved720"I"Reserved721"I"Reserved722"I"Reserved723"I"Reserved724"I"Reserved725"Q"Reserved726"b21"AuxiliaryTableIndexForMediaCompressedSurface"b11"Reserved728"b32"Reserved729"I"Reserved730"I"Reserved731"I"Reserved732"I}""{?="Reserved735"I"Reserved736"I"Reserved737"I"Reserved738"I"Reserved739"I"Reserved740"I"Reserved741"I"Reserved742"I"Reserved743"Q"Reserved744"Q"Reserved745"b5"ClearColorConversionEnable"b1"ClearColorAddress"b26"ClearColorAddressHigh"b16"Reserved749"b16"Reserved750"I"Reserved751"I}""{?="Reserved754"I"Reserved755"I"Reserved756"I"Reserved757"I"Reserved758"I"Reserved759"I"Reserved760"I"Reserved761"I"Reserved762"Q"Reserved763"Q"Reserved764"I"Reserved765"I"Reserved766"I"Reserved767"I}""{?="Reserved770"I"Reserved771"I"Reserved772"I"Reserved773"I"Reserved774"I"Reserved775"I"Reserved776"I"Reserved777"I"Reserved778"Q"Reserved779"Q"Reserved780"I"Reserved781"I"Reserved782"I"Reserved783"I}""{?="Reserved786"I"Reserved787"I"Reserved788"I"Reserved789"I"Reserved790"I"Reserved791"I"Reserved792"I"Reserved793"I"Reserved794"Q"Reserved795"Q"RedClearColor"I"Reserved797"I"Reserved798"I"Reserved799"I}""{?="Reserved802"I"Reserved803"I"Reserved804"I"Reserved805"I"Reserved806"I"Reserved807"I"Reserved808"I"Reserved809"I"Reserved810"Q"Reserved811"Q"Reserved812"b6"ClearDepthAddressLow"b26"ClearDepthAddressHigh"b16"Reserved815"b16"Reserved816"I"Reserved817"I}""{?="Reserved820"I"Reserved821"I"Reserved822"I"Reserved823"I"Reserved824"I"Reserved825"I"Reserved826"I"Reserved827"I"Reserved828"Q"Reserved829"Q"Reserved830"I"Reserved831"I"Reserved832"I"Reserved_480"I}""{?="Reserved836"I"Reserved837"I"Reserved838"I"Reserved839"I"Reserved840"I"Reserved841"I"Reserved842"I"Reserved843"I"Reserved844"Q"Reserved845"Q"Reserved846"I"GreenClearColor"I"BlueClearColor"I"AlphaClearColor"I}""{?="Reserved852"I"Reserved853"I"Reserved854"I"Reserved855"I"Reserved856"I"Reserved857"I"Reserved858"I"Reserved859"I"Reserved860"Q"Reserved861"Q"Reserved862"I"Reserved_416"I"Reserved864"I"Reserved865"I}""{?="Reserved868"I"Reserved869"I"Reserved870"I"Reserved871"I"Reserved872"I"Reserved873"I"Reserved874"I"Reserved875"I"Reserved876"Q"Reserved877"Q"Reserved878"I"Reserved879"I"Reserved880"I"Reserved881"I}""{?="Overridden884"[12I]"HierarchicalDepthClearValue"f"Reserved886"b32"Reserved887"b32"Reserved888"b32})}"hwDepthBufferState"{SGfx3dStateDepthBuffer="DWordLength"b8""b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubType"b2"CommandType"b3"SurfacePitch"b18"SurfaceFormat"b3""b1"HierarchicalDepthBufferEnable"b1""b4"StencilWriteEnable"b1"DepthWriteEnable"b1"SurfaceType"b3"SurfaceBaseAddress"b48""b16"Lod"b4"Width"b14"Height"b14""b1"DepthBufferObjectControlState_IndexToMocsTables"b6""b3"MinimumArrayElement"b11"Depth"b11""b26"MipTailStartLOD"b4"TiledResourceMode"b2"SurfaceQpitch"b15""b6"RenderTargetViewExtent"b11}"clearRequirements"[15{sClearRequirements=""(?=""{?="valid"b1"isTiled"b1"isMSAA"b1"isMCS"b1"isColorByteAlign8"b1"isColorByteAlign16"b1"isDepthAligned"b1"isSingleLayer"b1"isWideClearFormat"b1"isWideClearFormatSRGB"b1}"value"S)}]"HWPixelFormat"i"formatInfo"{MTLPixelFormatInfo="name"*"flags"I"castClass"Q"type"(?="normal"{MTLNormalPixelFormatInfo="pixelBytes"Q"componentCount"C"alignment"C"pixelBytesRender"Q"pixelBytesRenderMSAA"Q}"compressed"{MTLCompressedPixelFormatInfo="blockBytes"Q"blockWidth"Q"blockHeight"Q"blockDepth"Q})}"vramRowBytes"I"sysRowBytes"I"surfaceHeight"I"bytesPerTexel"I"blitWidth"I"blitHeight"I"resInfo"{IntelResourceInfo="pitch"I"qpitch"I"pixel_fmt"I"tileMode"S"samples"S"hiz_offset"I"hiz_pitch"I"hiz_qpitch"I"sd_offset"I"sd_pitch"I"ss_offset"I"ss_width"I"ss_height"I"ss_pitch"I"ss_qpitch"I"ccs_offset"I"ccs_pitch"I"ccs_qpitch"I"ccs_format"I"clear_color_offset"I"mapPadPageCount"C"deferFlipCount"C""(?=""{?="isArray"b1"is2d"b1"is3d"b1"isCubemap"b1"isDepthView"b1"isStencilView"b1"isGenMipMap"b1"isGenMipMapFallback"b1"fixedGPUAddress"b1"mapForKernelCPU"b1"isDisplayableIOSurface"b1}"flags"S)}"resourceOffset"Q"planeOffset"Q"pRootTexture"@"MTLIGAccelTexture""relativeLevel"S"relativeLevelRange"S"relativeSlice"S"relativeSliceRange"S"cacheId"Q"IGResourceId"Q"bindlessId"Q"bindlessOffset"I"hizBindCount"I""(?=""{?="canUseSWSwizzle"b1"canSampleHiZ"b1"forceDisableHiZ"b1"hasEDRAM"b1"isSubresource"b1"isTextureWriteable"b1"hasTexViewFmtMismatch"b1}"flags"I)"textureHeader"{?="maps"[6[15{?="gtt_offset"I"vram_offset"I"gtt_rowbytes"I"vram_rowbytes"I"w"S"h"S"w_uncompressed"S"h_uncompressed"S"depth"S"bpp"S"pixel_fmt"S"tile_mode"S""(?="offsetData"^{?}"offsetDataAddr"Q)}]]}} @ 576 (size 4040)
  ivar _uniqueIdentifier : Q @ 4616 (size 8)
  property uniqueIdentifier : TQ,R
  property iosurface : T^{__IOSurface=},R
  property iosurfacePlane : TQ,R
  property rotation : TQ,R
  property isCompressed : Tc,R
  property compressionFeedback : Tq,R
  property resourceIndex : TQ,?,R,N
  property gpuAddress : TQ,?,R,N
  property swizzleKey : TI,R
  property numFaces : TQ,R
  property isDrawable : Tc,R
  property sparseSurfaceDefaultValue : TQ,?,R
  property compressionFootprint : TQ,R,N
  property colorSpaceConversionMatrix : TQ,R,N
  property gpuHandle : TQ,R
  property rootResource : T@"<MTLResource>",R
  property parentTexture : T@"<MTLTexture>",R
  property parentRelativeLevel : TQ,R
  property parentRelativeSlice : TQ,R
  property buffer : T@"<MTLBuffer>",R
  property bufferOffset : TQ,R
  property bufferBytesPerRow : TQ,R
  property textureType : TQ,R
  property pixelFormat : TQ,R
  property width : TQ,R
  property height : TQ,R
  property depth : TQ,R
  property mipmapLevelCount : TQ,R
  property sampleCount : TQ,R
  property arrayLength : TQ,R
  property usage : TQ,R
  property shareable : Tc,R,GisShareable
  property framebufferOnly : Tc,R,GisFramebufferOnly
  property firstMipmapInTail : TQ,?,R
  property tailSizeInBytes : TQ,?,R
  property isSparse : Tc,?,R
  property allowGPUOptimizedContents : Tc,R
  property compressionType : Tq,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property remoteStorageTexture : T@"<MTLTexture>",R
  property swizzle : T{?=CCCC},R,N
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property cpuCacheMode : TQ,R
  property storageMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property heap : T@"<MTLHeap>",R
  property heapOffset : TQ,R
  property allocatedSize : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
  instance methods (38):
    - dealloc  : v16@0:8  imp=0x7ffb044b1c73
    - .cxx_construct  : @16@0:8  imp=0x7ffb044b6d76
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb044b1c34
    - getBytes:bytesPerRow:bytesPerImage:fromRegion:mipmapLevel:slice:  : v104@0:8^v16Q24Q32{?={?=QQQ}{?=QQQ}}40Q88Q96  imp=0x7ffb044b31d8
    - getBytes:bytesPerRow:fromRegion:mipmapLevel:  : v88@0:8^v16Q24{?={?=QQQ}{?=QQQ}}32Q80  imp=0x7ffb044b414d
    - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ffb044b41d3
    - newTextureViewWithPixelFormat:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb044b42ec
    - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ffb044b4206
    - newTextureViewWithPixelFormat:textureType:levels:slices:resourceIndex:  : @72@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48Q64  imp=0x7ffb044b432e
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ffb044b4277
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @76@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64Q68  imp=0x7ffb044b43a3
    - replaceRegion:mipmapLevel:slice:withBytes:bytesPerRow:bytesPerImage:  : v104@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72r^v80Q88Q96  imp=0x7ffb044b379a
    - replaceRegion:mipmapLevel:withBytes:bytesPerRow:  : v88@0:8{?={?=QQQ}{?=QQQ}}16Q64r^v72Q80  imp=0x7ffb044b418f
    - resourceIndex  : Q16@0:8  imp=0x7ffb044b6d65
    - initWithDevice:descriptor:iosurface:plane:field:args:argsSize:  : @60@0:8@16@24^{__IOSurface=}32I40I44^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}48I56  imp=0x7ffb044b2167
    - initWithDevice:descriptor:sysMemSize:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  : @76@0:8@16@24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72  imp=0x7ffb044b1d70
    - initWithDevice:surface:buffer:args:argsSize:returnData:returnDataSize:  : @56@0:8@16I24I28^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40^{IOAccelGetResourceInfoReturnData=ISSQQQCCCCCC[2C]I[0Q]}44I52  imp=0x7ffb044b2561
    - initWithTexture:pixelFormat:  : @32@0:8@16Q24  imp=0x7ffb044b2800
    - initWithTexture:pixelFormat:textureType:levels:slices:  : @72@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56  imp=0x7ffb044b287b
    - initWithTexture:pixelFormat:textureType:levels:slices:swizzle:  : @76@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56{?=CCCC}72  imp=0x7ffb044b28d2
    - fixedHeapOffset  : I16@0:8  imp=0x7ffb044b6a28
    - fixedHeapOffsetAtIndex:  : I24@0:8Q16  imp=0x7ffb044b6b56
    - generateClearRequirements  : v16@0:8  imp=0x7ffb044b59e1
    - generateDepthBufferState  : v16@0:8  imp=0x7ffb044b56fc
    - generateSurfaceStateTarget  : v16@0:8  imp=0x7ffb044b521a
    - hasFixedHeapOffset  : I16@0:8  imp=0x7ffb044b6b3c
    - initWithBuffer:descriptor:device:sysMemOffset:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:isStrideTexture:  : @88@0:8@16@24@32Q40Q48Q56Q64^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}72I80c84  imp=0x7ffb044b2d4f
    - initWithTexture:pixelFormat:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ffb044b2c0a
    - initWithTexture:pixelFormat:textureType:levels:slices:resourceIndex:  : @80@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56Q72  imp=0x7ffb044b2c88
    - initWithTexture:pixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @84@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56{?=CCCC}72Q76  imp=0x7ffb044b2cf8
    - resolveCCS:slice:waitForCompletion:  : c36@0:8Q16Q24c32  imp=0x7ffb044b64a8
    - subresourceID  : Q16@0:8  imp=0x7ffb044b6d42
    - unlockForCPUAccess:readOnly:  : c24@0:8I16c20  imp=0x7ffb044b3195
    - calculateBlitDimensions:  : v20@0:8I16  imp=0x7ffb044b5cf0
    - initWithHeap:resource:offset:length:device:descriptor:args:argsSize:  : @76@0:8@16@24Q32Q40@48@56^{VendorNewTextureDataStruc={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}{?=[6[15{?=IIIISSSSSSSS(?=^{?}Q)}]]}{IntelResourceInfo=IIISSIIIIIIIIIIIIIIICC(?={?=b1b1b1b1b1b1b1b1b1b1b1}S)}}64I72  imp=0x7ffb044b65cc
    - initializeHWSurfaceState:  : v24@0:8@16  imp=0x7ffb044b4421
    - isTextureWriteable  : B16@0:8  imp=0x7ffb044b1c5c
    - lockForCPUAccess:readOnly:level:slice:  : Q36@0:8^I16c24I28I32  imp=0x7ffb044b3141

## MTLIGAccelVisibleFunctionTable : MTLIOAccelVisibleFunctionTable

- address: 0x7ffb434062b0  ro: 0x7ffb40f70510
- instance size: 408  ivar start: 320  flags: 0x0
  ivar functionTableHeader : ^{Header=[31Q]II} @ 320 (size 8)
  ivar functionTableObject : @"MTLIGAccelBuffer" @ 328 (size 8)
  ivar functionTableMemory : ^Q @ 336 (size 8)
  ivar functionCount : I @ 344 (size 4)
  ivar _uniqueIdentifier : Q @ 352 (size 8)
  ivar _resourceIndex : Q @ 360 (size 8)
  ivar functionTableGlobalBuffer : @"MTLIGAccelBuffer" @ 368 (size 8)
  ivar functionTableGlobalBufferOffset : Q @ 376 (size 8)
  ivar _buffer : @"MTLIGAccelBuffer" @ 384 (size 8)
  ivar _bufferOffset : Q @ 392 (size 8)
  ivar _indirectionIndex : Q @ 400 (size 8)
  property buffer : T@"MTLIGAccelBuffer",R,V_buffer
  property bufferOffset : TQ,R,V_bufferOffset
  property indirectionIndex : TQ,R,V_indirectionIndex
  property resourceIndex : TQ,?,R,N,V_resourceIndex
  property uniqueIdentifier : TQ,?,R,V_uniqueIdentifier
  property globalBuffer : T@"<MTLBuffer>",?,&,N
  property globalBufferOffset : TQ,?,N
  property gpuHandle : TQ,R
  property gpuAddress : TQ,R,N
  property gpuResourceID : T{MTLResourceID=Q},R
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property cpuCacheMode : TQ,R
  property storageMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property heap : T@"<MTLHeap>",R
  property heapOffset : TQ,R
  property allocatedSize : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (21):
    - dealloc  : v16@0:8  imp=0x7ffb044c4c96
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb044c4fd7
    - buffer  : @16@0:8  imp=0x7ffb044c4fa4
    - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb044c4f7e
    - bufferOffset  : Q16@0:8  imp=0x7ffb044c4fb5
    - globalBuffer  : @16@0:8  imp=0x7ffb044c4ec1
    - globalBufferOffset  : Q16@0:8  imp=0x7ffb044c4ee3
    - gpuAddress  : Q16@0:8  imp=0x7ffb044c4f93
    - resourceIndex  : Q16@0:8  imp=0x7ffb044c4fe8
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb044c4d84
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb044c4db1
    - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ffb044c4ce9
    - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044c4d23
    - setGlobalBuffer:  : v24@0:8@16  imp=0x7ffb044c4ed2
    - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ffb044c4ef4
    - setValue:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb044c4f05
    - setValue:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ffb044c4f29
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb044c4e25
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb044c4e5f
    - indirectionIndex  : Q16@0:8  imp=0x7ffb044c4fc6
    - initWithDescriptor:device:  : @32@0:8@16@24  imp=0x7ffb044c4858

## MTLIGComputePipelineState : _MTLComputePipelineState

- address: 0x7ffb43406760  ro: 0x7ffb40f7aa90
- instance size: 552  ivar start: 64  flags: 0x4
  ivar chalDecodedKernelBinaries : [3^{CHAL_DECODED_BINARY_INFO}] @ 64 (size 24)
  ivar clampMaxWorkGroupSizeTo1024Disable : B @ 88 (size 1)
  ivar mRelocationMap : [3{list<sRelocationNode, std::allocator<sRelocationNode>>="__end_"{__list_node_base<sRelocationNode, void *>="__prev_"^v"__next_"^v}"__size_alloc_"{__compressed_pair<unsigned long, std::allocator<std::__list_node<sRelocationNode, void *>>>="__value_"Q}}] @ 96 (size 72)
  ivar mRelocationEnable : [3B] @ 168 (size 3)
  ivar mRelocationHasFixedHeapOffset : [3B] @ 171 (size 3)
  ivar mRelocationHasBarriers : [3B] @ 174 (size 3)
  ivar mSIMDSelect : i @ 180 (size 4)
  ivar mRelocationISH : * @ 184 (size 8)
  ivar mRelocationISHSize : I @ 192 (size 4)
  ivar mRelocationScratchSize : I @ 196 (size 4)
  ivar mRelocationPrivateMemorySize : I @ 200 (size 4)
  ivar mRelocationUsesFixedHeaps : B @ 204 (size 1)
  ivar mRelocationSupportsAddingBinaryFunctions : B @ 205 (size 1)
  ivar mRelocationMaxCallStackDepth : Q @ 208 (size 8)
  ivar mMainHasVisibleFunctions : B @ 216 (size 1)
  ivar mMainHasFunctionPtrCall : B @ 217 (size 1)
  ivar mMainHasFixedHeapOffset : [3B] @ 218 (size 3)
  ivar mMainFixedHeapOffset : [3I] @ 224 (size 12)
  ivar mMainFixedHeapSize : [3I] @ 236 (size 12)
  ivar mMainRelocationCount : I @ 248 (size 4)
  ivar mMainSymbolCount : I @ 252 (size 4)
  ivar mDynamicLibraries : @"NSArray" @ 256 (size 8)
  ivar mFunctionCount : I @ 264 (size 4)
  ivar mBinaryFunctionCount : I @ 268 (size 4)
  ivar mDynamicLibraryCount : I @ 272 (size 4)
  ivar chalDecodedDynamicFunctions : ^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}} @ 280 (size 8)
  ivar mFunctionLibraryCount : I @ 288 (size 4)
  ivar mFunctionLibraryDecodeIndex : I @ 292 (size 4)
  ivar mTopLevelLibraryList : [3{list<unsigned int, std::allocator<unsigned int>>="__end_"{__list_node_base<unsigned int, void *>="__prev_"^v"__next_"^v}"__size_alloc_"{__compressed_pair<unsigned long, std::allocator<std::__list_node<unsigned int, void *>>>="__value_"Q}}] @ 296 (size 72)
  ivar functionHandleSet : ^v @ 368 (size 8)
  ivar functionSymbols : [3^v] @ 376 (size 24)
  ivar mHashComputePipelineID : Q @ 400 (size 8)
  ivar mSupportIndirectCommandBuffers : B @ 408 (size 1)
  ivar mPsoAddress : * @ 416 (size 8)
  ivar mPsoGpuAddress : Q @ 424 (size 8)
  ivar mPsoSize : I @ 432 (size 4)
  ivar mPsoNeedSLM : I @ 436 (size 4)
  ivar mPsoBuffer : @"MTLIGAccelBuffer" @ 440 (size 8)
  ivar mPsoHeapOffset : I @ 448 (size 4)
  ivar mIndirectionIndex : Q @ 456 (size 8)
  ivar mDynamicStrideMask : I @ 464 (size 4)
  ivar mDevice : @"MTLIGAccelDevice" @ 472 (size 8)
  ivar mParentPipeline : @"MTLIGComputePipelineState" @ 480 (size 8)
  ivar _staticThreadgroupMemoryLength : Q @ 488 (size 8)
  ivar _maxTotalThreadsPerThreadgroup : Q @ 496 (size 8)
  ivar _threadExecutionWidth : Q @ 504 (size 8)
  ivar mDescriptor : @"MTLComputePipelineDescriptor" @ 512 (size 8)
  ivar mThreadsPerSubSlice : I @ 520 (size 4)
  ivar mMaxWorkGroupSize : I @ 524 (size 4)
  ivar mPipelineUniqueIdentifier : Q @ 528 (size 8)
  ivar mResourceIndex : Q @ 536 (size 8)
  ivar mPsoAllocatedSize : Q @ 544 (size 8)
  property descriptor : T@"MTLComputePipelineDescriptor",R,C,N,VmDescriptor
  property textureWriteRoundingMode : Tq,R
  property staticThreadgroupMemoryLength : TQ,R,V_staticThreadgroupMemoryLength
  property resourceIndex : TQ,?,R,N,VmResourceIndex
  property gpuAddress : TQ,?,R,N
  property allocatedSize : TQ,R,N
  property uniqueIdentifier : TQ,R,VmPipelineUniqueIdentifier
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property gpuHandle : TQ,R
  property shaderValidationState : Tq,R,N
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property maxTotalThreadsPerThreadgroup : TQ,R,V_maxTotalThreadsPerThreadgroup
  property threadExecutionWidth : TQ,R,V_threadExecutionWidth
  property supportIndirectCommandBuffers : Tc,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property shaderValidation : Tq,R,N
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (57):
    - dealloc  : v16@0:8  imp=0x7ffb0452d4e7
    - .cxx_destruct  : v16@0:8  imp=0x7ffb04533f71
    - .cxx_construct  : @16@0:8  imp=0x7ffb04533fcc
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb04533f4f
    - allocatedSize  : Q16@0:8  imp=0x7ffb0452e8bf
    - descriptor  : @16@0:8  imp=0x7ffb04533f0b
    - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb04533198
    - getComputeKernelTelemetryID  : I16@0:8  imp=0x7ffb0452e8d0
    - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb04533f2d
    - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb045333ab
    - resourceIndex  : Q16@0:8  imp=0x7ffb04533f60
    - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb04533f1c
    - threadExecutionWidth  : Q16@0:8  imp=0x7ffb04533f3e
    - initWithDevice:pipelineStateDescriptor:  : @32@0:8@16@24  imp=0x7ffb0452d2b0
    - allowFixedHeap:  : c24@0:8^v16  imp=0x7ffb0452ec39
    - storeCompilerOutput:descriptor:  : c32@0:8@16@24  imp=0x7ffb0452d9cb
    - processGlobalBindingsVariables:  : v24@0:8^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}16  imp=0x7ffb0453102f
    - addMainFunctionsToFixedHeap  : c16@0:8  imp=0x7ffb04532937
    - addToFixedHeap:fixedOffsets:fixedSizes:hasFixedOffset:hasVisibleFunctions:hasFunctionPtrCall:  : c64@0:8^^{CHAL_DECODED_BINARY_INFO}16^I24^I32^B40^B48^B56  imp=0x7ffb0453273b
    - allocateDecodedFunctionLibaryData:parentData:parentCount:  : ^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}32@0:8I16^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}20I28  imp=0x7ffb0452ea02
    - allocateSymbolMaps  : c16@0:8  imp=0x7ffb0452e8d8
    - buildLinkNodeResources  : c16@0:8  imp=0x7ffb0453114c
    - buildLinkNodesWithLibraries:nextOffset:  : c28@0:8I16^I20  imp=0x7ffb04530984
    - buildLinkNodesWithVariant:  : c24@0:8@16  imp=0x7ffb0453073c
    - calculateGlobalVarRelocationBufferSize:  : I24@0:8@16  imp=0x7ffb04531e52
    - calculateHeapSpace:scratchSize:privateSize:  : c40@0:8^I16^I24^I32  imp=0x7ffb04530d22
    - calculateMaxMemoryInBinary:kernPrivateSize:funcPrivateSize:  : v40@0:8^v16^I24^I32  imp=0x7ffb04530c3f
    - calculateMaxPrivateMemInLibraries:funcPrivateSize:  : v32@0:8^I16^I24  imp=0x7ffb04530b75
    - createFunctionHandle:kernelHeapOffset:  : c28@0:8@16I24  imp=0x7ffb045330b5
    - decodeDynamicLibraries:  : c24@0:8@16  imp=0x7ffb0452f2d8
    - decodeFunctions:isDynamic:  : c28@0:8@16c24  imp=0x7ffb04532b93
    - decodeMainFunctionSymbols  : c16@0:8  imp=0x7ffb045329b5
    - dumpNodesWithString:  : v24@0:8r*16  imp=0x7ffb04531e4c
    - findMainEntryPointWithVariant:  : ^^{CHAL_DECODED_BINARY_INFO}24@0:8@16  imp=0x7ffb04530725
    - findSymbolInFunctionLibraries:simdWidth:symbolEntry:libraryIndex:modulePtr:  : ^v52@0:8r*16I24^^{?}28^I36^v44  imp=0x7ffb0452fc09
    - functionAttributeDataWithName:binaryInfo:simdWidth:scratchSize:privateSize:hasBarrier:  : v60@0:8r*16^v24I32^I36^I44^B52  imp=0x7ffb0452ff6f
    - getCompilerOutput  : @16@0:8  imp=0x7ffb0452e7a6
    - initWithAdditionalFunctions:parentPipeline:error:  : @40@0:8@16@24^@32  imp=0x7ffb045333ed
    - loadInsertLibraries:  : I24@0:8@16  imp=0x7ffb0452ecbe
    - mainSymbolCount:  : I24@0:8^v16  imp=0x7ffb0452ec44
    - overrideDecodedKernelBinaries  : c16@0:8  imp=0x7ffb04532478
    - patchImmediateConstantFunctionPointers:decodedBinary:  : c32@0:8*16^v24  imp=0x7ffb0453329e
    - patchInstructionStateHeap  : c16@0:8  imp=0x7ffb04531ffe
    - processGlobalRelocationVariables:libraryIndex:globalVariableRelocations:modulePtr:  : c44@0:8^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}16I24@28^v36  imp=0x7ffb04530f2f
    - processMaxCallStackDepthNodeWithName:dstNode:simdWidth:  : c36@0:8r*16^{sRelocationDst=^{CHAL_DECODED_BINARY_INFO}{SRelocEntry=IIB[1024c]}I}24I32  imp=0x7ffb0452fe37
    - processPrivateMemoryNodeWithName:dstNode:simdWidth:  : c36@0:8r*16^{sRelocationDst=^{CHAL_DECODED_BINARY_INFO}{SRelocEntry=IIB[1024c]}I}24I32  imp=0x7ffb0452fcf8
    - processRelocationWithVariant:descriptor:  : c32@0:8@16@24  imp=0x7ffb0452f0b0
    - processSymbolEntryInFunctionLibraries:simdWidth:dstNode:offset:callStackDepth:currentLibraryIndex:  : c56@0:8r*16I24^{sRelocationDst=^{CHAL_DECODED_BINARY_INFO}{SRelocEntry=IIB[1024c]}I}28^I36Q44I52  imp=0x7ffb045300be
    - pruneCompilerOutput:  : v24@0:8Q16  imp=0x7ffb0452e7dc
    - releaseDecodedFunctionLibaryData:count:  : v28@0:8^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}16I24  imp=0x7ffb0452eb00
    - releaseSymbolMaps  : v16@0:8  imp=0x7ffb0452e929
    - requiresRelocation:desc:  : c32@0:8@16@24  imp=0x7ffb0452ee68
    - selectBestSIMD  : v16@0:8  imp=0x7ffb04530ec8
    - updatePSOAllocatedSize:  : v24@0:8Q16  imp=0x7ffb0452d9ba
    - updateSymbolMap:libraryIndex:  : c28@0:8^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}16I24  imp=0x7ffb0452f657
    - updateSymbolMapWithGlobalVariables:libraryIndex:globalVariableRelocations:  : c36@0:8^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}16I24@28  imp=0x7ffb0452f885
    - updateSymbolMapWithSymbolName:libraryIndex:symbolName:symbolEntryIndex:modulePtr:  : c48@0:8^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}16I24*28I36^v40  imp=0x7ffb0452f79b

## MTLIGDepthStencilState : _MTLDepthStencilState

- address: 0x7ffb434063f0  ro: 0x7ffb40f76420
- instance size: 48  ivar start: 24  flags: 0x0
  ivar depthStencilState : {SGfx3dStateWmDepthStencil="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"DepthBufferWriteEnable"b1"DepthTestEnable"b1"StencilBufferWriteEnable"b1"StencilTestEnable"b1"DoubleSidedStencilEnable"b1"DepthTestFunction"b3"StencilTestFunction"b3"BackFaceStencilPassDepthPassOp"b3"BackFaceStencilPassDepthFailOp"b3"BackFaceStencilFailOp"b3"BackFaceStencilTestFunction"b3"StencilPassDepthPassOp"b3"StencilPassDepthFailOp"b3"StencilFailOp"b3"BackFaceStencilWriteMask"b8"BackFaceStencilTestMask"b8"StencilWriteMask"b8"StencilTestMask"b8"BackFaceStencilReferenceValue"b8"StencilReferenceValue"b8"Reserved_112"b16} @ 24 (size 16)
  ivar hashDepthStencilID : Q @ 40 (size 8)
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (2):
    - initWithDevice:depthStencilDescriptor:  : @32@0:8@16@24  imp=0x7ffb044e55b3
    - initializeDepthStencilState:  : c24@0:8@16  imp=0x7ffb044e5113

## MTLIGFunctionHandle : _MTLFunctionHandle

- address: 0x7ffb43406260  ro: 0x7ffb40f6faa0
- instance size: 40  ivar start: 32  flags: 0x0
  ivar _heapOffset : Q @ 32 (size 8)
  property heapOffset : TQ,R,V_heapOffset
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ffb044c4818
    - heapOffset  : Q16@0:8  imp=0x7ffb044c4847
    - initWithFunction:kernelHeapOffset:  : @32@0:8@16Q24  imp=0x7ffb044c4782

## MTLIGFunctionVariant : MTLFunctionVariant

- address: 0x7ffb43406620  ro: 0x7ffb40f78308
- instance size: 1293  ivar start: 32  flags: 0x4
  ivar mCompilerOutputMap : @"NSObject<OS_dispatch_data>" @ 32 (size 8)
  ivar mCompilerOutputData : ^v @ 40 (size 8)
  ivar mCompilerOutputSize : Q @ 48 (size 8)
  ivar mVsCompilerSerialOut : {unique_ptr<AIR::SCompilerOutputVertexShader, AIR::Serialization::uniqueFree<AIR::SCompilerOutputVertexShader>>="__ptr_"{__compressed_pair<AIR::SCompilerOutputVertexShader *, AIR::Serialization::uniqueFree<AIR::SCompilerOutputVertexShader>>="__value_"^{SCompilerOutputVertexShader}}} @ 56 (size 8)
  ivar mPsCompilerSerialOut : {unique_ptr<AIR::SCompilerOutputPixelShader, AIR::Serialization::uniqueFree<AIR::SCompilerOutputPixelShader>>="__ptr_"{__compressed_pair<AIR::SCompilerOutputPixelShader *, AIR::Serialization::uniqueFree<AIR::SCompilerOutputPixelShader>>="__value_"^{SCompilerOutputPixelShader}}} @ 64 (size 8)
  ivar mHsCompilerSerialOut : {unique_ptr<AIR::SCompilerOutputHullShader, AIR::Serialization::uniqueFree<AIR::SCompilerOutputHullShader>>="__ptr_"{__compressed_pair<AIR::SCompilerOutputHullShader *, AIR::Serialization::uniqueFree<AIR::SCompilerOutputHullShader>>="__value_"^{SCompilerOutputHullShader}}} @ 72 (size 8)
  ivar mDsCompilerSerialOut : {unique_ptr<AIR::SCompilerOutputDomainShader, AIR::Serialization::uniqueFree<AIR::SCompilerOutputDomainShader>>="__ptr_"{__compressed_pair<AIR::SCompilerOutputDomainShader *, AIR::Serialization::uniqueFree<AIR::SCompilerOutputDomainShader>>="__value_"^{SCompilerOutputDomainShader}}} @ 80 (size 8)
  ivar stats : {MTLIGCompilerStatisticsRec="kernelBinary"^v"kernelBinarySize"I"compileTimeInMilliSeconds"I"SIMDSize"C"threadMem"I} @ 88 (size 24)
  ivar inlineSamplerBindfulOffset : I @ 112 (size 4)
  ivar inlineSamplerBindlessOffsets : [16I] @ 116 (size 64)
  ivar inlineSamplerBindlessMask : I @ 180 (size 4)
  ivar inlineSamplerLocationIndex : [16I] @ 184 (size 64)
  ivar inlineSamplerSzAllocated : Q @ 248 (size 8)
  ivar inlineConstantEnable : B @ 256 (size 1)
  ivar inlineConstantPushOffset : I @ 260 (size 4)
  ivar inlineConstantStatelessAddress : Q @ 264 (size 8)
  ivar inlineConstantSzAllocated : Q @ 272 (size 8)
  ivar vsInfo : {IGVertexShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]} @ 280 (size 200)
  ivar psInfo : {IGPixelShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]"m_pPsKernelProgramPtr"[3^v]"m_PsKernelProgramSize"[3I]"m_gtpinPixelShaderSimdInfo"[3{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}]} @ 480 (size 312)
  ivar hsInfo : {IGHullShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]} @ 792 (size 200)
  ivar dsInfo : {IGDomainShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]} @ 992 (size 200)
  ivar variantID : Q @ 1192 (size 8)
  ivar kernelPointer1 : Q @ 1200 (size 8)
  ivar kernelPointer2 : Q @ 1208 (size 8)
  ivar kernelPointer3 : Q @ 1216 (size 8)
  ivar kernelSizeAllocated : Q @ 1224 (size 8)
  ivar scratchPointer1 : Q @ 1232 (size 8)
  ivar scratchPointer2 : Q @ 1240 (size 8)
  ivar scratchSpaceAllocated : Q @ 1248 (size 8)
  ivar kernelCPUAddress1 : * @ 1256 (size 8)
  ivar kernelCPUAddress2 : * @ 1264 (size 8)
  ivar kernelCPUAddress3 : * @ 1272 (size 8)
  ivar kernelSpace1 : I @ 1280 (size 4)
  ivar kernelSpace2 : I @ 1284 (size 4)
  ivar kernelSpace3 : I @ 1288 (size 4)
  ivar requiresRelocation : B @ 1292 (size 1)
  instance methods (19):
    - dealloc  : v16@0:8  imp=0x7ffb044fe9d7
    - .cxx_destruct  : v16@0:8  imp=0x7ffb045004d2
    - .cxx_construct  : @16@0:8  imp=0x7ffb04500558
    - extractHSCompilerOutput:device:  : v32@0:8^{IGHullShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]}16@24  imp=0x7ffb044ff153
    - extractVSCompilerOutput:device:  : v32@0:8^{IGVertexShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]}16@24  imp=0x7ffb044fea4a
    - extractDSCompilerOutput:device:  : v32@0:8^{IGDomainShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]}16@24  imp=0x7ffb044ff3f5
    - extractPSCompilerOutput:device:  : v32@0:8^{IGPixelShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I][3^v][3I][3{gtpinShaderInformation_s=QI*}]}16@24  imp=0x7ffb044fed11
    - allocateIndirectWithDevice:kernelProgram1:kernelSize1:kernelProgram2:kernelSize2:kernelProgram3:kernelSize3:scratchSize1:scratchSize2:  : c68@0:8@16^v24I32^v36I44^v48I56I60I64  imp=0x7ffb044ff697
    - generateInlineConstantWithDevice:functionType:  : B28@0:8@16I24  imp=0x7ffb045003f3
    - generateInlineSamplerHash:samplerStates:  : I28@0:8I16^{IGAlignedSamplerTable={SGfxSamplerState=b1b13b3b3b2b5b2b1b1b1b1b3b1b2b1b12b12b1b1b1b1b2b18b8b3b3b3b1b1b2b1b1b1b1b1b1b3b2b8}[4I]}20  imp=0x7ffb044ffa96
    - getCompilerOutputData  : r^v16@0:8  imp=0x7ffb044fe9b5
    - getCompilerOutputMap  : @16@0:8  imp=0x7ffb044fe9a4
    - getCompilerOutputSize  : Q16@0:8  imp=0x7ffb044fe9c6
    - getFreeSamplerSlot:  : I20@0:8I16  imp=0x7ffb044ffa29
    - getInlineConstantData:constantSize:constantData:constantPushOffset:  : c44@0:8I16^I20^^v28^I36  imp=0x7ffb04500388
    - initWithCompilerOutput:device:  : @32@0:8@16@24  imp=0x7ffb044fe464
    - isPostTessellationVertexFunction  : B16@0:8  imp=0x7ffb044fea32
    - generateInlineSamplerWithDevice:samplerMask:samplerStates:functionType:isPosh:  : v48@0:8@16Q24r^Q32i40B44  imp=0x7ffb044ffbcf
    - getSamplerBindingIndex:isPosh:inputIndex:  : I28@0:8i16B20I24  imp=0x7ffb044ffa42

## MTLIGIndirectArgumentBufferLayout : _MTLIndirectArgumentBufferLayout

- address: 0x7ffb43406490  ro: 0x7ffb40f76b88
- instance size: 56  ivar start: 16  flags: 0x0
  ivar _pIGIndirectArgumentBufferLayout : ^{IGAccelIndirectArgumentBufferLayout=^Q^I^I^I^IQ^^{IGArgumentElement}} @ 16 (size 8)
  ivar argumentIndexCount : I @ 24 (size 4)
  ivar argumentEncodeCount : I @ 28 (size 4)
  ivar encodedLength : I @ 32 (size 4)
  ivar encodedAlignment : I @ 36 (size 4)
  ivar encoderLayoutId : Q @ 40 (size 8)
  ivar arguments : ^{IGArgumentElement=IIII{?=b2b1b1}} @ 48 (size 8)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (10):
    - dealloc  : v16@0:8  imp=0x7ffb044f10f2
    - uniqueIdentifierForComputePipelineAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb044f11f6
    - uniqueIdentifierForIndirectCommandBufferAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb044f1213
    - uniqueIdentifierForRenderPipelineAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb044f11d9
    - uniqueIdentifierForSamplerAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb044f11b9
    - uniqueIdentifierForTextureAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb044f1199
    - uniqueIdentifierForVisibleFunctionTableAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb044f1230
    - virtualAddressForBufferAtIndex:inIndirectArgumentBuffer:atOffset:  : ^v40@0:8Q16@24Q32  imp=0x7ffb044f117c
    - dumpLayoutData  : v16@0:8  imp=0x7ffb044f1167
    - initWithStructType:device:  : @32@0:8@16@24  imp=0x7ffb044f0f86

## MTLIGIndirectComputeCommand : NSObject

- address: 0x7ffb434060f8  ro: 0x7ffb40f6e048
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _pIndirectComputeEncoder : ^{IGAccelIndirectComputeCommandEncoder=*^{sIGICBComputeHeader}^{sIGICBComputeCommandHeader}Q} @ 8 (size 8)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (26):
    - dealloc  : v16@0:8  imp=0x7ffb044affbc
    - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb044b0014
    - clearBarrier  : v16@0:8  imp=0x7ffb044b008d
    - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb044b0063
    - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb044b0071
    - dispatchThreadgroupsArguments  : @16@0:8  imp=0x7ffb044b010e
    - dispatchThreadsArguments  : @16@0:8  imp=0x7ffb044b011c
    - getCommandType  : Q16@0:8  imp=0x7ffb044b00ed
    - getImageBlockSize  : @16@0:8  imp=0x7ffb044b0176
    - getKernelAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb044b0158
    - getKernelBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb044b0148
    - getKernelBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb044b0138
    - getOptimizedStatus  : Q16@0:8  imp=0x7ffb044b0168
    - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb044b012a
    - getStageInRegion  : {?={?=QQQ}{?=QQQ}}16@0:8  imp=0x7ffb044b00ae
    - getThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ffb044b009b
    - hasBarrier  : c16@0:8  imp=0x7ffb044b00cd
    - reset  : v16@0:8  imp=0x7ffb044b00df
    - setBarrier  : v16@0:8  imp=0x7ffb044b007f
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb044b0003
    - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb044b017e
    - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb044b002a
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb044b0055
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb044b0043
    - initWithIndex:buffer:header:device:  : @48@0:8Q16@24^{sIGICBComputeHeader={sIndirectCommandBufferDebugHeader=QICCCCCCCCCCCQ}QIIQI{?=b1b1b1b1b1b1b1b1b24}IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQIIQ}32@40  imp=0x7ffb044aff2a
    - threadgroupMemoryLengthArguments:  : Q24@0:8Q16  imp=0x7ffb044b00fb

## MTLIGIndirectRenderCommand : _MTLIndirectRenderCommand

- address: 0x7ffb43405f18  ro: 0x7ffb40f6baa0
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _pIndirectRenderEncoder : ^{IGAccelIndirectRenderCommandEncoder=@*^{sIGIndirectRenderCommandHeader}^{sIGIndirectRenderCommand}*^{sIGPatchDrawData}Q*****} @ 8 (size 8)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (26):
    - dealloc  : v16@0:8  imp=0x7ffb0449d636
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0449d6a0
    - drawArguments  : @16@0:8  imp=0x7ffb0449d9ed
    - drawIndexedArguments  : @16@0:8  imp=0x7ffb0449da02
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ffb0449d8e5
    - drawIndexedPatchesArguments  : @16@0:8  imp=0x7ffb0449da2c
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb0449d721
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v96@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88  imp=0x7ffb0449d7e5
    - drawPatchesArguments  : @16@0:8  imp=0x7ffb0449da17
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb0449d6fa
    - getCommandType  : Q16@0:8  imp=0x7ffb0449d9d8
    - getFragmentBufferAtIndex:  : Q24@0:8Q16  imp=0x7ffb0449d9ac
    - getOptimizedStatus  : Q16@0:8  imp=0x7ffb0449da58
    - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb0449da6d
    - getTessellationFactorArguments  : @16@0:8  imp=0x7ffb0449d9c3
    - getVertexAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb0449da41
    - getVertexBufferAtIndex:  : Q24@0:8Q16  imp=0x7ffb0449d995
    - reset  : v16@0:8  imp=0x7ffb0449d963
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0449d6dd
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb0449d688
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0449d6bd
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:tessellationFactorBufferScale:  : v116@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104f112  imp=0x7ffb0449d853
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:tessellationFactorBufferScale:  : v100@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88f96  imp=0x7ffb0449d764
    - getPipelineState  : @16@0:8  imp=0x7ffb0449d978
    - getTessFactorArguments  : @16@0:8  imp=0x7ffb0449d980
    - initWithIndex:buffer:header:device:  : @48@0:8Q16@24^{sIGIndirectRenderCommandHeader={sIndirectCommandBufferDebugHeader=QICCCCCCCCCCCQ}IIIIIIQQ{sICBHeaderFlags=b1b1b1b1b1b1b1b25}IIII{sICBWorkaroundFlags=b1b31}IIII{?=IIIIIIIII}IIIIIIIIIIIIIIIIIIIIIIQI}32@40  imp=0x7ffb0449d58a

## MTLIGPerformanceStateAssertion : NSObject

- address: 0x7ffb43406350  ro: 0x7ffb40f75560
- instance size: 24  ivar start: 8  flags: 0x0
  ivar requestedState : q @ 8 (size 8)
  ivar mtlDevice : @"MTLIGAccelDevice" @ 16 (size 8)
  property requestedPerformanceState : Tq,R
  property wasPerformanceStateAssertionMaintained : Tc,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ffb044d3b44
    - requestedPerformanceState  : q16@0:8  imp=0x7ffb044d3ae0
    - wasPerformanceStateAssertionMaintained  : c16@0:8  imp=0x7ffb044d3aea
    - initWithState:device:  : @32@0:8q16@24  imp=0x7ffb044d3a9d

## MTLIGRenderPipelineState : _MTLRenderPipelineState

- address: 0x7ffb43405f90  ro: 0x7ffb40f6c968
- instance size: 30512  ivar start: 160  flags: 0x4
  ivar mHWCommands : {IGRenderPipelineStateCommands="blendStatePointers"{SGfx3dStateBlendStatePointers="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"BlendStatePointerValid"b1"Reserved_33"b5"BlendStatePointer"b26}"vertexState"{sVertexPipelineState="vsState"{SGfx3dStateVs="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved_32"b6"KernelStartPointer"b58"Reserved_96"b7"SoftwareExceptionEnable"b1"Reserved_104"b4"AccessesUav"b1"IllegalOpcodeExceptionEnable"b1"Reserved_110"b2"FloatingPointMode"b1"ThreadDispatchPriority"b1"BindingTableEntryCount"b8"Reserved_122"b1"SamplerCount"b3"VectorMaskEnable"b1"SingleProgramFlow"b1"PerThreadScratchSpace"b4"Reserved_132"b6"ScratchSpaceBasePointer"b54"Reserved_192"b4"VertexUrbEntryReadOffset"b6"Reserved_202"b1"VertexUrbEntryReadLength"b6"Reserved_209"b3"DispatchGrfStartRegisterForUrbData"b5"Reserved_217"b7"FunctionEnable"b1"VertexCacheDisable"b1"Simd8DispatchEnable"b1"Reserved_227"b6"Simd8SingleInstanceDispatchEnable"b1"StatisticsEnable"b1"Reserved_235"b11"MaximumNumberOfThreads"b10"UserClipDistanceCullTestEnableBitmask"b8"UserClipDistanceClipTestEnableBitmask"b8"VertexUrbEntryOutputLength"b5"VertexUrbEntryOutputReadOffset"b6"Reserved_283"b5}"vsConstantState"{sConstantStatePackage="Constant"{SGfx3dStateConstant="DWordLength"b8"ConstantBufferObjectControlState_Reserved_8"b1"ConstantBufferObjectControlState_IndexToMocsTables"b6"Reserved_15"b1"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBody"{SGfx3dStateConstantBody="ConstantBuffer0ReadLength"b16"ConstantBuffer1ReadLength"b16"ConstantBuffer2ReadLength"b16"ConstantBuffer3ReadLength"b16"PointerToConstantBuffer0"Q"PointerToConstantBuffer1"Q"PointerToConstantBuffer2"Q"PointerToConstantBuffer3"Q}}"Gather"{SGfx3dStateGatherConstant="Header"{SGfx3dStateGatherConstantHeader="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Dx9On_DieRegisterReadEnable"b1"UpdateGatherTableOnly"b1"Reserved_34"b10"ConstantBufferBindingTableBlock"b4"ConstantBufferValid"b16"Reserved_64"b3"OnDieTable"b1"ConstantBufferDx9Enable"b1"ConstantBufferDx9GenerateStall"b1"GatherBufferOffset"b17"Reserved_87"b9}"Entry_0"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]"Entry_1"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]}"ConstantBuffer0Space"I"ConstantBuffer1Space"I"CommandBufferSpace"I"GlobalBindingSpace"I"gbIndex"I"bpIndex"I"fsIndex"I"isIndex"I"toIndex"I"pibIndex"I"dshHeapOffset"I""(?="flags"I""{?="hasGlobalBindingTable"b1"hasBasePatch"b1"hasTessFactorScale"b1"hasTessInstanceStride"b1"hasTessOffset"b1"hasPatchIndexBuffer"b1"hasBindlessFallback"b1"needsWaSendExtraRSGather"b1"valid"b1""b23})}"vsSamplerToTextureMap"[16{sSamplerToTextureMap="count"C"map"[128C]}]"vfSSGVSState"{SGfx3dStateVfSgvs="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"VertexIdElementOffset"b6"Reserved_38"b7"VertexIdComponentNumber"b2"VertexIdEnable"b1"InstanceIdElementOffset"b6"Reserved_54"b7"InstanceIdComponentNumber"b2"InstanceIdEnable"b1}"vfSSGVSState2"{SGfx3dStateVfSgvs2="DWordLength"b8"Reserved333"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"XP0ElementOffset"b6"Reserved339"b6"XP0SourceSelect"b1"XP0ComponentNumber"b2"XP0Enable"b1"XP1ElementOffset"b6"Reserved344"b6"XP1SourceSelect"b1"XP1ComponentNumber"b2"XP1Enable"b1"XP2ElementOffset"b6"Reserved349"b6"XP2SourceSelect"b1"XP2ComponentNumber"b2"XP2Enable"b1"Reserved353"b16}"vertexElements"{SGfx3dStateVertexElements="Header"{SGfx3dStateVertexElementsHeader="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3}"Element"[34{SGfxVertexElementState="SourceElementOffset"b12"Reserved_12"b3"EdgeFlagEnable"b1"SourceElementFormat"b9"Valid"b1"VertexBufferIndex"b6"Reserved_32"b16"Component3Control"b3"Reserved_51"b1"Component2Control"b3"Reserved_55"b1"Component1Control"b3"Reserved_59"b1"Component0Control"b3"Reserved_63"b1}]}"vfInstancings"{SGfx3dStateVfInstancings="VFInstancing"[34{SGfx3dStateVfInstancing="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"VertexElementIndex"b6"Reserved_38"b2"InstancingEnable"b1"Reserved_41"b23"InstanceDataStepRate"I}]}"vertexBuffers"{SGfx3dStateVertexBuffers="Header"{SGfx3dStateVertexBuffersHeader="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3}"VertexBufferState"[33{SGfxVertexBufferState="BufferPitch"b12"Reserved_12"b1"NullVertexBuffer"b1"AddressModifyEnable"b1"Reserved_15"b2"MemoryObjectControlState_IndexToMocsTables"b6"Reserved_23"b3"VertexBufferIndex"b6"BufferStartingAddress"Q"BufferSize"I}]}"vfComponentPacking"{SGfx3dStateVfComponentPacking="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"VertexElement00Enables"b4"VertexElement01Enables"b4"VertexElement02Enables"b4"VertexElement03Enables"b4"VertexElement04Enables"b4"VertexElement05Enables"b4"VertexElement06Enables"b4"VertexElement07Enables"b4"VertexElement08Enables"b4"VertexElement09Enables"b4"VertexElement10Enables"b4"VertexElement11Enables"b4"VertexElement12Enables"b4"VertexElement13Enables"b4"VertexElement14Enables"b4"VertexElement15Enables"b4"VertexElement16Enables"b4"VertexElement17Enables"b4"VertexElement18Enables"b4"VertexElement19Enables"b4"VertexElement20Enables"b4"VertexElement21Enables"b4"VertexElement22Enables"b4"VertexElement23Enables"b4"VertexElement24Enables"b4"VertexElement25Enables"b4"VertexElement26Enables"b4"VertexElement27Enables"b4"VertexElement28Enables"b4"VertexElement29Enables"b4"VertexElement30Enables"b4"VertexElement31Enables"b4}"componentPackingEnabled"B"vertexStepFunctionConstant"B"vfInstancingEnable"B"numVertexElements"I"numVertexBuffers"I"vertexBufferMask"I"vsSamplerDeclHash"I"vertexFetchCRC"I"dynamicStrideMask"I}"blendState"{SGfxBlendState="Header"{SGfxBlendStateHeader="Reserved_0"b19"YDitherOffset"b2"XDitherOffset"b2"ColorDitherEnable"b1"AlphaTestFunction"b3"AlphaTestEnable"b1"AlphaToCoverageDitherEnable"b1"AlphaToOneEnable"b1"IndependentAlphaBlendEnable"b1"AlphaToCoverageEnable"b1}"Entry"[8{SGfxBlendStateEntry="WriteDisableBlue"b1"WriteDisableGreen"b1"WriteDisableRed"b1"WriteDisableAlpha"b1"Reserved_4"b1"AlphaBlendFunction"b3"DestinationAlphaBlendFactor"b5"SourceAlphaBlendFactor"b5"ColorBlendFunction"b3"DestinationBlendFactor"b5"SourceBlendFactor"b5"ColorBufferBlendEnable"b1"PostBlendColorClampEnable"b1"PreBlendColorClampEnable"b1"ColorClampRange"b2"PreBlendSourceOnlyClampEnable"b1"Reserved_37"b22"LogicOpFunction"b4"LogicOpEnable"b1}]}"psBlendState"{SGfx3dStatePsBlend="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved_32"b7"IndependentAlphaBlendEnable"b1"AlphaTestEnable"b1"DestinationBlendFactor"b5"SourceBlendFactor"b5"DestinationAlphaBlendFactor"b5"SourceAlphaBlendFactor"b5"ColorBufferBlendEnable"b1"HasWriteableRt"b1"AlphaToCoverageEnable"b1}"sampleMaskState"{SGfx3dStateSampleMask="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"SampleMask"b16"Reserved_48"b16}"clipState"{SGfx3dStateClip="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"UserClipDistanceCullTestEnableBitmask"b8"Reserved_40"b2"ClipperStatisticsEnable"b1"Reserved_43"b5"ForceClipMode"b1"ForceUserClipDistanceClipTestEnableBitmask"b1"EarlyCullEnable"b1"VertexSubPixelPrecisionSelect"b1"ForceUserClipDistanceCullTestEnableBitmask"b1"Reserved_53"b11"TriangleFanProvokingVertexSelect"b2"LineStripListProvokingVertexSelect"b2"TriangleStripListProvokingVertexSelect"b2"Reserved_70"b2"NonPerspectiveBarycentricEnable"b1"PerspectiveDivideDisable"b1"Reserved_74"b3"ClipMode"b3"UserClipDistanceClipTestEnableBitmask"b8"Reserved_88"b2"GuardbandClipTestEnable"b1"Reserved_91"b1"ViewportXyClipTestEnable"b1"Reserved_93"b1"ApiMode"b1"ClipEnable"b1"MaximumVpIndex"b4"Reserved_100"b1"ForceZeroRtaIndexEnable"b1"MaximumPointWidth"b11"MinimumPointWidth"b11"Reserved_124"b4}"psState"{SGfx3dStatePs="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved_32"b6"KernelStartPointer0"b58"Reserved_96"b7"SoftwareExceptionEnable"b1"Reserved_104"b3"MaskStackExceptionEnable"b1"Reserved_108"b1"IllegalOpcodeExceptionEnable"b1"RoundingMode"b2"FloatingPointMode"b1"ThreadDispatchPriority"b1"BindingTableEntryCount"b8"SinglePrecisionDenormalMode"b1"SamplerCount"b3"VectorMaskEnable"b1"SingleProgramFlow"b1"PerThreadScratchSpace"b4"Reserved_132"b6"ScratchSpaceBasePointer"b54"Enable8PixelDispatch"b1"Enable16PixelDispatch"b1"Enable32PixelDispatch"b1"PositionXyOffsetSelect"b2"Reserved_197"b1"RenderTargetResolveType"b2"RenderTargetFastClearEnable"b1"Reserved_201"b2"PushConstantEnable"b1"Reserved_204"b11"MaximumNumberOfThreadsPerPsd"b9"DispatchGrfStartRegisterForConstantSetupData2"b7"Reserved_231"b1"DispatchGrfStartRegisterForConstantSetupData1"b7"Reserved_239"b1"DispatchGrfStartRegisterForConstantSetupData0"b7"Reserved_247"b9"Reserved_256"b6"KernelStartPointer1"b58"Reserved_320"b6"KernelStartPointer2"b58}"psExtraState"{SGfx3dStatePsExtra="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"InputCoverageMaskState"b2"PixelShaderHasUav"b1"PixelShaderPullsBary"b1"PixelShaderIsPerCoarsePixel"b1"PixelShaderComputesStencil"b1"IsPerSample"b1"PixelShaderDisablesAlphaToCoverage"b1"AttributeEnable"b1"SimplePixelShaderHint"b1"Reserved_41"b8"PixelShaderRequiresSubpixelSampleOffsets"b1"PixelShaderRequiresNonPerspectiveBaryPlaneCoefficients"b1"PixelShaderRequiresPerspectiveBaryPlaneCoefficients"b1"PixelShaderRequiresSourceDepthAndOrWPlaneCoefficients"b1"PixelShaderRequiresRequiredCoarsePixelShadingSize"b1"UsesSourceW"b1"UsesSourceDepth"b1"ForceComputedDepth"b1"ComputedDepthMode"b2"KillsPixel"b1"HasOMaskOutput"b1"PixelShaderDoesNotWriteToRt"b1"Valid"b1}"m3dMode"{SGfx3dState3dMode="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"CrossSliceHashingMode"b2"SubsliceHashingMode"b2"_3DScoreboardHashingMode"b1"SubsliceHashingTableEnable"b1"SliceHashingTableEnable"b1"Reserved_39"b9"MaskBits"b16}"sliceTableStatePointers"{SGfx3dStateSliceTableStatePointers="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"SliceHashStatePointerValid"b1"Reserved_33"b5"SliceHashTableStatePointer"b26}"sliceHashTable"{SGfxSliceHashTable="Entries"[32I]}"wmState"{SGfx3dStateWm="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ForceKillPixelEnable"b2"PointRasterizationRule"b1"LineStippleEnable"b1"PolygonStippleEnable"b1"Reserved_37"b1"LineAntialiasingRegionWidth"b2"LineEndCapAntialiasingRegionWidth"b2"Reserved_42"b1"BarycentricInterpolationMode"b6"PositionZwInterpolationMode"b2"ForceThreadDispatchEnableMode"b2"EarlyDepthStencilControl"b2"Reserved_55"b3"LegacyDiamondLineRasterization"b1"LegacyHierarchicalDepthBufferResolveEnable"b1"LegacyDepthBufferResolveEnable"b1"Reserved_61"b1"LegacyDepthBufferClearEnable"b1"StatisticsEnable"b1}"hsState"{SGfx3dStateHs="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved_32"b12"SoftwareExceptionEnable"b1"IllegalOpcodeExceptionEnable"b1"Reserved_46"b2"FloatingPointMode"b1"ThreadDispatchPriority"b1"BindingTableEntryCount"b8"Reserved_58"b1"SamplerCount"b3"Reserved_62"b2"InstanceCount"b4"Reserved_68"b4"MaximumNumberOfThreads"b9"Reserved_81"b12"StatisticsEnable"b1"Reserved_94"b1"Enable"b1"Reserved_96"b6"KernelStartPointer"b58"PerThreadScratchSpace"b4"Reserved_164"b6"ScratchSpaceBasePointer"b54"IncludePrimitiveId"b1"Reserved_225"b3"VertexUrbEntryReadOffset"b6"Reserved_234"b1"VertexUrbEntryReadLength"b6"DispatchMode"b2"DispatchGrfStartRegisterForUrbData"b5"IncludeVertexHandles"b1"AccessesUav"b1"VectorMaskEnable"b1"SingleProgramFlow"b1"DispatchGrfStartRegisterForUrbData5"b1"Reserved_253"b3"Reserved_256"I}"teState"{SGfx3dStateTe="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Enable"b1"TeMode"b2"Reserved_35"b1"TeDomain"b2"Reserved_38"b2"OutputTopology"b2"Reserved_42"b2"Partitioning"b2"Reserved_46"b18"MaximumTessellationFactorOdd"f"MaximumTessellationFactorNotOdd"f}"dsState"{SGfx3dStateDs="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved_32"b6"KernelStartPointer"b58"Reserved_96"b7"SoftwareExceptionEnable"b1"Reserved_104"b5"IllegalOpcodeExceptionEnable"b1"AccessesUav"b1"Reserved_111"b1"FloatingPointMode"b1"ThreadDispatchPriority"b1"BindingTableEntryCount"b8"Reserved_122"b1"SamplerCount"b3"VectorMaskEnable"b1"Reserved_127"b1"PerThreadScratchSpace"b4"Reserved_132"b6"ScratchSpaceBasePointer"b54"Reserved_192"b4"PatchUrbEntryReadOffset"b6"Reserved_202"b1"PatchUrbEntryReadLength"b7"Reserved_210"b2"DispatchGrfStartRegisterForUrbData"b5"Reserved_217"b7"FunctionEnable"b1"CacheDisable"b1"ComputeWCoordinateEnable"b1"DispatchMode"b2"Reserved_229"b5"StatisticsEnable"b1"Reserved_235"b10"MaximumNumberOfThreads"b10"Reserved_255"b1"UserClipDistanceCullTestEnableBitmask"b8"UserClipDistanceClipTestEnableBitmask"b8"VertexUrbEntryOutputLength"b5"VertexUrbEntryOutputReadOffset"b6"Reserved_283"b5"Reserved_288"b6"Dual_PatchKernelStartPointer"b58}"sbeState"{SGfx3dStateSbe="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"PrimitiveIdOverrideAttributeSelect"b5"VertexUrbEntryReadOffset"b6"VertexUrbEntryReadLength"b5"PrimitiveIdOverrideComponentX"b1"PrimitiveIdOverrideComponentY"b1"PrimitiveIdOverrideComponentZ"b1"PrimitiveIdOverrideComponentW"b1"PointSpriteTextureCoordinateOrigin"b1"AttributeSwizzleEnable"b1"NumberOfSfOutputAttributes"b6"ForceVertexUrbEntryReadOffset"b1"ForceVertexUrbEntryReadLength"b1"Reserved_62"b2"PointSpriteTextureCoordinateEnable"I"ConstantInterpolationEnable"I"Attribute0ActiveComponentFormat"b2"Attribute1ActiveComponentFormat"b2"Attribute2ActiveComponentFormat"b2"Attribute3ActiveComponentFormat"b2"Attribute4ActiveComponentFormat"b2"Attribute5ActiveComponentFormat"b2"Attribute6ActiveComponentFormat"b2"Attribute7ActiveComponentFormat"b2"Attribute8ActiveComponentFormat"b2"Attribute9ActiveComponentFormat"b2"Attribute10ActiveComponentFormat"b2"Attribute11ActiveComponentFormat"b2"Attribute12ActiveComponentFormat"b2"Attribute13ActiveComponentFormat"b2"Attribute14ActiveComponentFormat"b2"Attribute15ActiveComponentFormat"b2"Attribute16ActiveComponentFormat"b2"Attribute17ActiveComponentFormat"b2"Attribute18ActiveComponentFormat"b2"Attribute19ActiveComponentFormat"b2"Attribute20ActiveComponentFormat"b2"Attribute21ActiveComponentFormat"b2"Attribute22ActiveComponentFormat"b2"Attribute23ActiveComponentFormat"b2"Attribute24ActiveComponentFormat"b2"Attribute25ActiveComponentFormat"b2"Attribute26ActiveComponentFormat"b2"Attribute27ActiveComponentFormat"b2"Attribute28ActiveComponentFormat"b2"Attribute29ActiveComponentFormat"b2"Attribute30ActiveComponentFormat"b2"Attribute31ActiveComponentFormat"b2}"sbeSwizzleState"{SGfx3dStateSfBackEndSwizzle="Length"b8""b8"InstructionSubOpcode"b8"InstructionOpcode"b3"InstructionSubType"b2"InstructionType"b3"Attribute"[16{SGfx3DSFAttributeControl="AttributeSourceAttribute"b5""b1"AttributeSwizzleSelect"b2""b1"AttributeConstantSource"b2"AttributeSizzleControlMode"b1"AttributeComponentOverrideX"b1"AttributeComponentOverrideY"b1"AttributeComponentOverrideZ"b1"AttributeComponentOverrideW"b1}]"Attribute0WrapShortestEnableMask"b4"Attribute1WrapShortestEnableMask"b4"Attribute2WrapShortestEnableMask"b4"Attribute3WrapShortestEnableMask"b4"Attribute4WrapShortestEnableMask"b4"Attribute5WrapShortestEnableMask"b4"Attribute6WrapShortestEnableMask"b4"Attribute7WrapShortestEnableMask"b4"Attribute8WrapShortestEnableMask"b4"Attribute9WrapShortestEnableMask"b4"Attribute10WrapShortestEnableMask"b4"Attribute11WrapShortestEnableMask"b4"Attribute12WrapShortestEnableMask"b4"Attribute13WrapShortestEnableMask"b4"Attribute14WrapShortestEnableMask"b4"Attribute15WrapShortestEnableMask"b4}"urb"[2{sURBStatePackage=""(?=""{?="qword"[3Q]}""{?="dword"[6I]}""{?="byte"[24C]})"URBState"[6{SGfx3dStateUrb="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"NumberOfUrbEntries"b16"UrbEntryAllocationSize"b9"UrbStartingAddress"b7}]"PushConstantAllocState"[6{SGfx3dStatePushConstantAlloc="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBufferSize"b6"Reserved_38"b10"ConstantBufferOffset"b5"Reserved_53"b11}]}]"psConstantState"{sConstantStatePackage="Constant"{SGfx3dStateConstant="DWordLength"b8"ConstantBufferObjectControlState_Reserved_8"b1"ConstantBufferObjectControlState_IndexToMocsTables"b6"Reserved_15"b1"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBody"{SGfx3dStateConstantBody="ConstantBuffer0ReadLength"b16"ConstantBuffer1ReadLength"b16"ConstantBuffer2ReadLength"b16"ConstantBuffer3ReadLength"b16"PointerToConstantBuffer0"Q"PointerToConstantBuffer1"Q"PointerToConstantBuffer2"Q"PointerToConstantBuffer3"Q}}"Gather"{SGfx3dStateGatherConstant="Header"{SGfx3dStateGatherConstantHeader="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Dx9On_DieRegisterReadEnable"b1"UpdateGatherTableOnly"b1"Reserved_34"b10"ConstantBufferBindingTableBlock"b4"ConstantBufferValid"b16"Reserved_64"b3"OnDieTable"b1"ConstantBufferDx9Enable"b1"ConstantBufferDx9GenerateStall"b1"GatherBufferOffset"b17"Reserved_87"b9}"Entry_0"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]"Entry_1"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]}"ConstantBuffer0Space"I"ConstantBuffer1Space"I"CommandBufferSpace"I"GlobalBindingSpace"I"gbIndex"I"bpIndex"I"fsIndex"I"isIndex"I"toIndex"I"pibIndex"I"dshHeapOffset"I""(?="flags"I""{?="hasGlobalBindingTable"b1"hasBasePatch"b1"hasTessFactorScale"b1"hasTessInstanceStride"b1"hasTessOffset"b1"hasPatchIndexBuffer"b1"hasBindlessFallback"b1"needsWaSendExtraRSGather"b1"valid"b1""b23})}"hsConstantState"{sConstantStatePackage="Constant"{SGfx3dStateConstant="DWordLength"b8"ConstantBufferObjectControlState_Reserved_8"b1"ConstantBufferObjectControlState_IndexToMocsTables"b6"Reserved_15"b1"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBody"{SGfx3dStateConstantBody="ConstantBuffer0ReadLength"b16"ConstantBuffer1ReadLength"b16"ConstantBuffer2ReadLength"b16"ConstantBuffer3ReadLength"b16"PointerToConstantBuffer0"Q"PointerToConstantBuffer1"Q"PointerToConstantBuffer2"Q"PointerToConstantBuffer3"Q}}"Gather"{SGfx3dStateGatherConstant="Header"{SGfx3dStateGatherConstantHeader="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Dx9On_DieRegisterReadEnable"b1"UpdateGatherTableOnly"b1"Reserved_34"b10"ConstantBufferBindingTableBlock"b4"ConstantBufferValid"b16"Reserved_64"b3"OnDieTable"b1"ConstantBufferDx9Enable"b1"ConstantBufferDx9GenerateStall"b1"GatherBufferOffset"b17"Reserved_87"b9}"Entry_0"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]"Entry_1"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]}"ConstantBuffer0Space"I"ConstantBuffer1Space"I"CommandBufferSpace"I"GlobalBindingSpace"I"gbIndex"I"bpIndex"I"fsIndex"I"isIndex"I"toIndex"I"pibIndex"I"dshHeapOffset"I""(?="flags"I""{?="hasGlobalBindingTable"b1"hasBasePatch"b1"hasTessFactorScale"b1"hasTessInstanceStride"b1"hasTessOffset"b1"hasPatchIndexBuffer"b1"hasBindlessFallback"b1"needsWaSendExtraRSGather"b1"valid"b1""b23})}"dsConstantState"{sConstantStatePackage="Constant"{SGfx3dStateConstant="DWordLength"b8"ConstantBufferObjectControlState_Reserved_8"b1"ConstantBufferObjectControlState_IndexToMocsTables"b6"Reserved_15"b1"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBody"{SGfx3dStateConstantBody="ConstantBuffer0ReadLength"b16"ConstantBuffer1ReadLength"b16"ConstantBuffer2ReadLength"b16"ConstantBuffer3ReadLength"b16"PointerToConstantBuffer0"Q"PointerToConstantBuffer1"Q"PointerToConstantBuffer2"Q"PointerToConstantBuffer3"Q}}"Gather"{SGfx3dStateGatherConstant="Header"{SGfx3dStateGatherConstantHeader="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Dx9On_DieRegisterReadEnable"b1"UpdateGatherTableOnly"b1"Reserved_34"b10"ConstantBufferBindingTableBlock"b4"ConstantBufferValid"b16"Reserved_64"b3"OnDieTable"b1"ConstantBufferDx9Enable"b1"ConstantBufferDx9GenerateStall"b1"GatherBufferOffset"b17"Reserved_87"b9}"Entry_0"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]"Entry_1"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]}"ConstantBuffer0Space"I"ConstantBuffer1Space"I"CommandBufferSpace"I"GlobalBindingSpace"I"gbIndex"I"bpIndex"I"fsIndex"I"isIndex"I"toIndex"I"pibIndex"I"dshHeapOffset"I""(?="flags"I""{?="hasGlobalBindingTable"b1"hasBasePatch"b1"hasTessFactorScale"b1"hasTessInstanceStride"b1"hasTessOffset"b1"hasPatchIndexBuffer"b1"hasBindlessFallback"b1"needsWaSendExtraRSGather"b1"valid"b1""b23})}"psInfo"{IGPixelShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]"m_pPsKernelProgramPtr"[3^v]"m_PsKernelProgramSize"[3I]"m_gtpinPixelShaderSimdInfo"[3{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}]}"vsInfo"{IGVertexShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]}"hsInfo"{IGHullShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]}"dsInfo"{IGDomainShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]}"vsBindlessFallback"{IGBindlessFallback="hasInlineConstant"B"numTextures"I"numSamplers"I"numBuffers"I"textureMask"T"samplerMask"Q"bufferMask"Q"inlineSamplerMask"Q"numGlobalBuffers"I"numGlobalSamplers"I"numGlobalTextures"I"maxGlobalBufferIndex"I"maxGlobalSamplerIndex"I"maxGlobalTextureIndex"I"bindlessHeapSpace"I"commandBufferSpace"I"dynamicSamplerHeapSpace"I"dynamicConstantHeapSpace"I"textures"[128{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"samplers"[16{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"buffers"[35{IGStatelessFallbackElement="apiIndex"I"statelessAddress"Q"pushOffset"I"isGlobalBinding"B"type"i}]}"psBindlessFallback"{IGBindlessFallback="hasInlineConstant"B"numTextures"I"numSamplers"I"numBuffers"I"textureMask"T"samplerMask"Q"bufferMask"Q"inlineSamplerMask"Q"numGlobalBuffers"I"numGlobalSamplers"I"numGlobalTextures"I"maxGlobalBufferIndex"I"maxGlobalSamplerIndex"I"maxGlobalTextureIndex"I"bindlessHeapSpace"I"commandBufferSpace"I"dynamicSamplerHeapSpace"I"dynamicConstantHeapSpace"I"textures"[128{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"samplers"[16{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"buffers"[35{IGStatelessFallbackElement="apiIndex"I"statelessAddress"Q"pushOffset"I"isGlobalBinding"B"type"i}]}"hsBindlessFallback"{IGBindlessFallback="hasInlineConstant"B"numTextures"I"numSamplers"I"numBuffers"I"textureMask"T"samplerMask"Q"bufferMask"Q"inlineSamplerMask"Q"numGlobalBuffers"I"numGlobalSamplers"I"numGlobalTextures"I"maxGlobalBufferIndex"I"maxGlobalSamplerIndex"I"maxGlobalTextureIndex"I"bindlessHeapSpace"I"commandBufferSpace"I"dynamicSamplerHeapSpace"I"dynamicConstantHeapSpace"I"textures"[128{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"samplers"[16{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"buffers"[35{IGStatelessFallbackElement="apiIndex"I"statelessAddress"Q"pushOffset"I"isGlobalBinding"B"type"i}]}"dsBindlessFallback"{IGBindlessFallback="hasInlineConstant"B"numTextures"I"numSamplers"I"numBuffers"I"textureMask"T"samplerMask"Q"bufferMask"Q"inlineSamplerMask"Q"numGlobalBuffers"I"numGlobalSamplers"I"numGlobalTextures"I"maxGlobalBufferIndex"I"maxGlobalSamplerIndex"I"maxGlobalTextureIndex"I"bindlessHeapSpace"I"commandBufferSpace"I"dynamicSamplerHeapSpace"I"dynamicConstantHeapSpace"I"textures"[128{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"samplers"[16{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"buffers"[35{IGStatelessFallbackElement="apiIndex"I"statelessAddress"Q"pushOffset"I"isGlobalBinding"B"type"i}]}"psSamplerToTextureMap"[16{sSamplerToTextureMap="count"C"map"[128C]}]"hsSamplerToTextureMap"[16{sSamplerToTextureMap="count"C"map"[128C]}]"dsSamplerToTextureMap"[16{sSamplerToTextureMap="count"C"map"[128C]}]"dualSourceBlendEnabled"B"rasterizationEnabled"B"tessellationEnabled"B"compilerForceFormat"[6B]"simplePushEnabled"B"fallbackTextureEnabled"B"fallbackSamplerEnabled"B"fallbackBufferEnabled"B"supportIndirectCommandBuffers"B"supportsRelocation"B"fixedGSHEnable"B"meshEmulationEnabled"B"blendMaskHW"I"colorMask"I"sampleCount"I"sampleMask"I"needDCL3"I"hashPipelineID"Q"vertexVariantID"Q"domainVariantID"Q"fragmentVariantID"Q"hsSamplerDeclHash"I"dsSamplerDeclHash"I"psSamplerDeclHash"I"tessellationControlPointIndexType"i"indirectGpuAddress"Q"indirectCpuAddress"*"indirectCommandData"{IGIndirectCommandData="vsKernelPointer"Q"vsScratchPointer"Q"hsKernelPointer"Q"hsScratchPointer"Q"dsKernelPointer"Q"dsScratchPointer"Q"psKernelPointer0"Q"psKernelPointer1"Q"psKernelPointer2"Q"psScratchPointer"Q}"indirectionIndex"Q} @ 160 (size 30224)
  ivar mPS : ^{IGPixelShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I][3^v][3I][3{gtpinShaderInformation_s=QI*}]} @ 30384 (size 8)
  ivar mVS : ^{IGVertexShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]} @ 30392 (size 8)
  ivar mHS : ^{IGHullShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]} @ 30400 (size 8)
  ivar mDS : ^{IGDomainShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]} @ 30408 (size 8)
  ivar mPSCompilerOutput : @"NSObject<OS_dispatch_data>" @ 30416 (size 8)
  ivar mVSCompilerOutput : @"NSObject<OS_dispatch_data>" @ 30424 (size 8)
  ivar mWATable : ^{_WA_TABLE=b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1} @ 30432 (size 8)
  ivar mHWCaps : ^{_IntelHwCapsInfo=IIIIIIIIIIIIIIIIIIIIIIIIIIIIII{?=b1b1b1}I} @ 30440 (size 8)
  ivar mDefaultColorInterpolation : i @ 30448 (size 4)
  ivar mDefaultCoordInterpolation : i @ 30452 (size 4)
  ivar mPixelShaderScratchSpaceThreads : I @ 30456 (size 4)
  ivar mPixelShaderScratchSpaceThreadsReserved : I @ 30460 (size 4)
  ivar mVertexShaderScratchSpaceThreads : I @ 30464 (size 4)
  ivar mHullShaderScratchSpaceThreads : I @ 30468 (size 4)
  ivar mDomainShaderScratchSpaceThreads : I @ 30472 (size 4)
  ivar mPipelineUniqueIdentifier : Q @ 30480 (size 8)
  ivar mResourceIndex : Q @ 30488 (size 8)
  ivar mDescriptor : @"MTLRenderPipelineDescriptor" @ 30496 (size 8)
  ivar mPsoAllocatedSize : Q @ 30504 (size 8)
  property descriptor : T@"MTLRenderPipelineDescriptor",R,C,N,VmDescriptor
  property resourceIndex : TQ,?,R,N,VmResourceIndex
  property gpuAddress : TQ,?,R,N
  property textureWriteRoundingMode : Tq,R
  property allocatedSize : TQ,R,N
  property shaderValidationState : Tq,R,N
  property uniqueIdentifier : TQ,R,VmPipelineUniqueIdentifier
  property vertexDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property fragmentDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property tileDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property objectDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property meshDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property emulationObjectShaderPSO : T@"<MTLComputePipelineState>",&,N
  property emulationObjectPrefixSumPSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationNoObjectPrefixSumPSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshShaderPSO : T@"<MTLComputePipelineState>",&,N
  property emulationMeshPrefixSum1PSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshPrefixSum2PSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshPrefixSum3PSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshSize : TQ,N
  property emulationMeshMaxVertexCount : TQ,N
  property emulationMeshMaxPrimitiveCount : TQ,N
  property emulationObjectShaderIntermediateBufferSlot : TQ,N
  property emulationMeshShaderIntermediateBufferSlot : TQ,N
  property emulationVertexShaderIntermediateBufferSlot : TQ,N
  property emulationPrimitiveTopology : TQ,N
  property emulationPayloadMemoryLength : TQ,N
  property usesMeshShaderEmulation : Tc,N
  property maxTotalThreadsPerObjectThreadgroup : TQ,R
  property maxTotalThreadsPerMeshThreadgroup : TQ,R
  property objectThreadExecutionWidth : TQ,R
  property meshThreadExecutionWidth : TQ,R
  property explicitVisibilityGroupID : TI,?,R,N
  property gpuHandle : TQ,R
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property maxTotalThreadsPerThreadgroup : TQ,R
  property threadgroupSizeMatchesTileSize : Tc,R
  property imageblockSampleLength : TQ,R
  property supportIndirectCommandBuffers : Tc,R
  property maxTotalThreadgroupsPerMeshGrid : TQ,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property shaderValidation : Tq,R,N
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (50):
    - dealloc  : v16@0:8  imp=0x7ffb0449e1a3
    - .cxx_destruct  : v16@0:8  imp=0x7ffb044a5645
    - .cxx_construct  : @16@0:8  imp=0x7ffb044a564b
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb044a5623
    - allocatedSize  : Q16@0:8  imp=0x7ffb044a5601
    - descriptor  : @16@0:8  imp=0x7ffb044a5612
    - getFragmentShaderTelemetryID  : I16@0:8  imp=0x7ffb0449dfe4
    - getVertexShaderTelemetryID  : I16@0:8  imp=0x7ffb0449dfdc
    - newFragmentShaderDebugInfo  : @16@0:8  imp=0x7ffb0449e1fe
    - newVertexShaderDebugInfo  : @16@0:8  imp=0x7ffb0449e1f6
    - resourceIndex  : Q16@0:8  imp=0x7ffb044a5634
    - initWithDevice:pipelineStateDescriptor:  : @32@0:8@16@24  imp=0x7ffb0449dffd
    - allocPushConstantSpace  : v16@0:8  imp=0x7ffb044a3e66
    - allocatePerUnitThreadCount:  : c24@0:8@16  imp=0x7ffb044a453c
    - calculateNumURBEntries:stageIndex:countAvailable:  : v36@0:8^{sURBInfo=II}16I24^I28  imp=0x7ffb044a3f70
    - distributeRemainingURBAllocations:countAvailable:  : v28@0:8^{sURBInfo=II}16I24  imp=0x7ffb044a41b5
    - fallbackType:resIndex:stageIndex:  : i32@0:8r^{SCompilerOutputCommon=Q^vI^II^II^{SConstantGatherEntry}ISIQ[64c]QQQQQIIIIIIIIII[128{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32[128B]][159{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][64{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][3{SSimplePushInfo=iII}][32Q]IIII^vIiIIIBBQIBIIiI[159B]BBBBBIII[34I]I^v^vI[3^v][3I][3^{SRelocEntry}][3I]^{SFunctionAttributes}I{SCompileTimeStat=QQQQ}B{SShaderStageBTLayout=IIIIIIIIIIIIIIIIIIIIIIIIIIBI}[34{SRuntimeValueInfo=iS}]IIIIQBQIBBBB^{SRemapIABInfo}II}16I24I28  imp=0x7ffb044a3360
    - generate3DStateClip:  : c24@0:8@16  imp=0x7ffb044a2634
    - generate3DStateConstants:  : c24@0:8@16  imp=0x7ffb044a33ac
    - generate3DStateDS:  : c24@0:8@16  imp=0x7ffb0449febc
    - generate3DStateHS:  : c24@0:8@16  imp=0x7ffb0449fabc
    - generate3DStatePS:  : c24@0:8@16  imp=0x7ffb0449f0cc
    - generate3DStateSBE:  : c24@0:8@16  imp=0x7ffb044a0134
    - generate3DStateTE:  : c24@0:8@16  imp=0x7ffb0449fd0d
    - generate3DStateURB:  : c24@0:8@16  imp=0x7ffb044a27f6
    - generate3DStateWM:  : c24@0:8@16  imp=0x7ffb0449f6ba
    - generateBindingWorkarounds:  : v24@0:8@16  imp=0x7ffb044a0931
    - generateBindlessFallbackData  : c16@0:8  imp=0x7ffb044a2b61
    - generateBlendState:device:  : c32@0:8r^{MTLRenderPipelineDescriptorPrivate=@[8Q]QQQQcQQQQQcqqq(?=QQ)Q(?=If)QQ(?=[2I]{?=b1b1b1b2b1b1b1b1b1b1b1b1b1b1b8b3b1b4b1b1b1b1b1b1})IIQ@@@@@@{?=QQQ}{?=QQQ}{?=QQQ}Q@@QQ@@@@@^v^v@cI@Q@@@@@@@@QQccQQcc@IQ}16@24  imp=0x7ffb0449e70d
    - generateIndirectCommandsWithDevice:vertexVariant:fragmentVariant:resourceIndex:  : c48@0:8@16@24@32Q40  imp=0x7ffb044a4832
    - generateInlineConstantsWithDevice:vertexVariant:fragmentVariant:psoHeader:  : c48@0:8@16@24@32^{sIGPSOHeader=[64{sIGPSODelta=QQI}]QQ(sIGPSOFlags={?=b1b1b1b1b1b1b1b1b1b1b1b1b1b19}I){sIGPSOPatchCommands={sIG3dStateSamplerStatePointers={SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}}{sIG3dStateConstants={SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}}{SGfx3dStateVertexBuffers={SGfx3dStateVertexBuffersHeader=b8b8b8b3b2b3}[33{SGfxVertexBufferState=b12b1b1b1b2b6b3b6QI}]}}[3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}]{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineConstant=QII}{sIGPSOInlineConstant=QII}I}40  imp=0x7ffb044a4e8b
    - generateInlineSamplersWithDevice:vertexVariant:fragmentVariant:psoHeader:  : c48@0:8@16@24@32^{sIGPSOHeader=[64{sIGPSODelta=QQI}]QQ(sIGPSOFlags={?=b1b1b1b1b1b1b1b1b1b1b1b1b1b19}I){sIGPSOPatchCommands={sIG3dStateSamplerStatePointers={SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}}{sIG3dStateConstants={SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}}{SGfx3dStateVertexBuffers={SGfx3dStateVertexBuffersHeader=b8b8b8b3b2b3}[33{SGfxVertexBufferState=b12b1b1b1b2b6b3b6QI}]}}[3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}]{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineConstant=QII}{sIGPSOInlineConstant=QII}I}40  imp=0x7ffb044a4d7b
    - generatePsoConstantOffsets:  : v24@0:8^{sIGPSOHeader=[64{sIGPSODelta=QQI}]QQ(sIGPSOFlags={?=b1b1b1b1b1b1b1b1b1b1b1b1b1b19}I){sIGPSOPatchCommands={sIG3dStateSamplerStatePointers={SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}}{sIG3dStateConstants={SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}}{SGfx3dStateVertexBuffers={SGfx3dStateVertexBuffersHeader=b8b8b8b3b2b3}[33{SGfxVertexBufferState=b12b1b1b1b2b6b3b6QI}]}}[3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}]{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineConstant=QII}{sIGPSOInlineConstant=QII}I}16  imp=0x7ffb044a54eb
    - generateSamplerDeclHash:  : I24@0:8r^{SCompilerOutputCommon=Q^vI^II^II^{SConstantGatherEntry}ISIQ[64c]QQQQQIIIIIIIIII[128{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32[128B]][159{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][64{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][3{SSimplePushInfo=iII}][32Q]IIII^vIiIIIBBQIBIIiI[159B]BBBBBIII[34I]I^v^vI[3^v][3I][3^{SRelocEntry}][3I]^{SFunctionAttributes}I{SCompileTimeStat=QQQQ}B{SShaderStageBTLayout=IIIIIIIIIIIIIIIIIIIIIIIIIIBI}[34{SRuntimeValueInfo=iS}]IIIIQBQIBBBB^{SRemapIABInfo}II}16  imp=0x7ffb0449e206
    - generateSamplerToTextureMap:table:  : c32@0:8r^{SCompilerOutputCommon=Q^vI^II^II^{SConstantGatherEntry}ISIQ[64c]QQQQQIIIIIIIIII[128{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32[128B]][159{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][64{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][3{SSimplePushInfo=iII}][32Q]IIII^vIiIIIBBQIBIIiI[159B]BBBBBIII[34I]I^v^vI[3^v][3I][3^{SRelocEntry}][3I]^{SFunctionAttributes}I{SCompileTimeStat=QQQQ}B{SShaderStageBTLayout=IIIIIIIIIIIIIIIIIIIIIIIIIIBI}[34{SRuntimeValueInfo=iS}]IIIIQBQIBBBB^{SRemapIABInfo}II}16^{sSamplerToTextureMap=C[128C]}24  imp=0x7ffb0449e67a
    - generateShaderState:vertexVariant:fragmentVariant:device:  : c48@0:8@16@24@32@40  imp=0x7ffb0449e365
    - getUrbSizeInUrbAllocations  : I16@0:8  imp=0x7ffb044a3d2e
    - initWithDevice:pipelineStateDescriptor:vertexVariant:fragmentVariant:  : @48@0:8@16@24@32@40  imp=0x7ffb0449da84
    - populateURBState:stageIndex:startAddress:  : c36@0:8^{sURBInfo=II}16I24^I28  imp=0x7ffb044a43b1
    - setupBindlessFallbackData:fallbackData:stageIndex:  : v36@0:8r^{SCompilerOutputCommon=Q^vI^II^II^{SConstantGatherEntry}ISIQ[64c]QQQQQIIIIIIIIII[128{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32[128B]][159{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][64{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][3{SSimplePushInfo=iII}][32Q]IIII^vIiIIIBBQIBIIiI[159B]BBBBBIII[34I]I^v^vI[3^v][3I][3^{SRelocEntry}][3I]^{SFunctionAttributes}I{SCompileTimeStat=QQQQ}B{SShaderStageBTLayout=IIIIIIIIIIIIIIIIIIIIIIIIIIBI}[34{SRuntimeValueInfo=iS}]IIIIQBQIBBBB^{SRemapIABInfo}II}16^{IGBindlessFallback=BIIITQQQIIIIIIIIII[128{IGBindlessFallbackElement=IIIB}][16{IGBindlessFallbackElement=IIIB}][35{IGStatelessFallbackElement=IQIBi}]}24I32  imp=0x7ffb044a2ece
    - setupURBState:  : c20@0:8I16  imp=0x7ffb044a3d68
    - updatePSOAllocatedSize:  : v24@0:8Q16  imp=0x7ffb0449dfec
    - calculateIndirectCommandSize:  : I20@0:8c16  imp=0x7ffb044a4f92
    - generate3DStateConstantsVS:posh:  : c28@0:8@16B24  imp=0x7ffb044a289b
    - generate3DStateVF:posh:  : c28@0:8@16B24  imp=0x7ffb044a0a9d
    - generate3DStateVS:posh:  : c28@0:8@16B24  imp=0x7ffb0449f81c
    - generateIndirectCommandsWithBuffer:deltaFlags:posh:  : I36@0:8*16^{sIGPSODeltaFlags=CC(?={?=b1b1b1b1b1b1b2}C)}24c32  imp=0x7ffb044a4ff7
    - generatePatchCommandsWithBuffer:posh:  : v28@0:8^{sIGPSOHeader=[64{sIGPSODelta=QQI}]QQ(sIGPSOFlags={?=b1b1b1b1b1b1b1b1b1b1b1b1b1b19}I){sIGPSOPatchCommands={sIG3dStateSamplerStatePointers={SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}}{sIG3dStateConstants={SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}}{SGfx3dStateVertexBuffers={SGfx3dStateVertexBuffersHeader=b8b8b8b3b2b3}[33{SGfxVertexBufferState=b12b1b1b1b2b6b3b6QI}]}}[3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}]{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineConstant=QII}{sIGPSOInlineConstant=QII}I}16c24  imp=0x7ffb044a5374
    - generateSampleMask:  : c24@0:8r^{MTLRenderPipelineDescriptorPrivate=@[8Q]QQQQcQQQQQcqqq(?=QQ)Q(?=If)QQ(?=[2I]{?=b1b1b1b2b1b1b1b1b1b1b1b1b1b1b8b3b1b4b1b1b1b1b1b1})IIQ@@@@@@{?=QQQ}{?=QQQ}{?=QQQ}Q@@QQ@@@@@^v^v@cI@Q@@@@@@@@QQccQQcc@IQ}16  imp=0x7ffb0449ef78
    - isValidLpSku  : B16@0:8  imp=0x7ffb044a55db

## MTLIGSampler : _MTLSamplerState

- address: 0x7ffb43406030  ro: 0x7ffb40f6d298
- instance size: 112  ivar start: 48  flags: 0x0
  ivar samplerState : {SGfxSamplerState="AnisotropicAlgorithm"b1"TextureLodBias"b13"MinModeFilter"b3"MagModeFilter"b3"MipModeFilter"b2"CoarseLodQualityMode"b5"LodPreclampMode"b2"TextureBorderColorMode"b1"CpsLodCompensationEnable"b1"SamplerDisable"b1"CubeSurfaceControlMode"b1"ShadowFunction"b3"ChromaKeyMode"b1"ChromaKeyIndex"b2"ChromaKeyEnable"b1"MaxLod"b12"MinLod"b12"LodClampMagnificationMode"b1"SrgbDecode"b1"ReturnFilterWeightForNullTexels"b1"ReturnFilterWeightForBorderTexels"b1"Reserved_68"b2"IndirectStatePointer"b18"Reserved_88"b8"TczAddressControlMode"b3"TcyAddressControlMode"b3"TcxAddressControlMode"b3"ReductionTypeEnable"b1"NonNormalizedCoordinateEnable"b1"TrilinearFilterQuality"b2"RAddressMinFilterRoundingEnable"b1"RAddressMagFilterRoundingEnable"b1"VAddressMinFilterRoundingEnable"b1"VAddressMagFilterRoundingEnable"b1"UAddressMinFilterRoundingEnable"b1"UAddressMagFilterRoundingEnable"b1"MaximumAnisotropy"b3"ReductionType"b2"Reserved_120"b8} @ 48 (size 16)
  ivar borderColorState : {SGfxSamplerIndirectState=""(?="BorderColorRed"f"Red"f)""(?="BorderColorGreen"f"Green"f)""(?="BorderColorBlue"f"Blue"f)""(?="BorderColorAlpha"f"Alpha"f)} @ 64 (size 16)
  ivar hasBorderColor : B @ 80 (size 1)
  ivar borderColor : C @ 81 (size 1)
  ivar hasClampBorderAddressMode : B @ 82 (size 1)
  ivar hash : I @ 84 (size 4)
  ivar _uniqueIdentifier : Q @ 88 (size 8)
  ivar bindlessOffset : I @ 96 (size 4)
  ivar fixedAllocator : ^v @ 104 (size 8)
  property uniqueIdentifier : TQ,R
  instance methods (7):
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb044aa132
    - resourceIndex  : Q16@0:8  imp=0x7ffb044aaa77
    - initWithDevice:samplerDescriptor:  : @32@0:8@16@24  imp=0x7ffb044aa15a
    - fixedHeapOffset  : I16@0:8  imp=0x7ffb044aa7d3
    - fixedHeapOffsetAtIndex:  : I24@0:8Q16  imp=0x7ffb044aa8bc
    - hasFixedHeapOffset  : I16@0:8  imp=0x7ffb044aa8a6
    - initializeSamplerState:  : c24@0:8@16  imp=0x7ffb044aa225

# Protocols

## MPSExternalCNNBinary
  optional_instance (1):
      - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:primaryTextures:primaryInfo:secondaryTextures:secondaryInfo:destinationTextures:destinationInfo:predicationBuffer:predicationOffset:  : Q112@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQ{?=qqq}{?=qqq}QQ}72@80r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}88@96Q104  imp=0x7ffb04561318

## MPSExternalCNNConvolution
  optional_instance (3):
      - exportWeightsAndBiasesWithCommandBuffer:encoder:weights:weightsDataType:biases:predicationBuffer:predicationOffset:  : v68@0:8@16@24@32I40@44@52Q60  imp=0x7ffb04561330
      - reloadWeightsAndBiases:  : v24@0:8^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}16  imp=0x7ffb0456133c
      - reloadWeightsAndBiasesWithCommandBuffer:encoder:weights:weightsDataType:biases:predicationBuffer:predicationOffset:  : v68@0:8@16@24@32I40@44@52Q60  imp=0x7ffb04561348

## MPSExternalCNNConvolutionGradient
  optional_instance (3):
      - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:primaryTextures:primaryInfo:secondaryTextures:secondaryInfo:weightsGradient:biasesGradient:accumulate:predicationBuffer:predicationOffset:  : Q116@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQ{?=qqq}{?=qqq}QQ}72@80@88c96@100Q108  imp=0x7ffb04561360
      - reloadWeights:  : v24@0:8^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}16  imp=0x7ffb0456136c
      - reloadWeightsWithCommandBuffer:encoder:weights:weightsDataType:predicationBuffer:predicationOffset:  : v60@0:8@16@24@32I40@44Q52  imp=0x7ffb04561378

## MPSExternalCNNPoolingAverage
  optional_instance (2):
      - encodeBatchToCommandBuffer:computeCommandEncoder:options:sourceTextures:sourceInfo:destinationTextures:destinationInfo:zeroPadSizeX:zeroPadSizeY:predicationBuffer:predicationOffset:  : Q104@0:8@16@24Q32@40r^{?=QQ{?=qqq}{?=qqq}QQ}48@56r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}64Q72Q80@88Q96  imp=0x7ffb04561390
      - encodeToCommandBuffer:computeCommandEncoder:options:sourceTexture:sourceInfo:destinationTexture:destinationInfo:zeroPadSizeX:zeroPadSizeY:  : Q88@0:8@16@24Q32@40r^{?=QQ{?=qqq}{?=qqq}QQ}48@56r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}64Q72Q80  imp=0x7ffb0456139c

## MPSExternalCNNPoolingMax

## MPSExternalCNNUnary
  optional_instance (1):
      - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:sourceTextures:sourceInfo:destinationTextures:destinationInfo:predicationBuffer:predicationOffset:  : Q96@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}72@80Q88  imp=0x7ffb045613b0

## MPSExternalMatrixMultiplication
  optional_instance (2):
      - encodeToCommandBuffer:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:predicationBuffer:predicationOffset:  : Q152@0:8@16@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128@136Q144  imp=0x7ffb045613c8
      - encodeToCommandBuffer:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:predicationBuffer:predicationOffset:transA:transB:  : Q160@0:8@16@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128@136Q144c152c156  imp=0x7ffb045613d4

## MPSExternalMatrixVectorMultiplication
  optional_instance (1):
      - encodeToCommandBuffer:encoder:options:batchSize:matrix:matrixStructure:vector:vectorStructure:result:resultStructure:predicationBuffer:predicationOffset:  : Q112@0:8@16@24Q32Q40@48r^{?=QQQI}56@64r^{?=QQI}72@80r^{?=QQI}88@96Q104  imp=0x7ffb045613e8

## MPSExternalPluginBase
  required_instance (3):
      - initWithDevice:  : @24@0:8@16  imp=0x7ffb0455d8b0
      - device  : @16@0:8  imp=0x7ffb0455d8bc
      - maxBatchSize  : Q16@0:8  imp=0x7ffb0455d8c8

## MPSPlugin

## MTLAllocation
  required_instance (1):
      - allocatedSize  : Q16@0:8  imp=0x7ffb0455d8e0
  property allocatedSize : TQ,R

## MTLBlitCommandEncoder
  required_instance (23):
      - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb0455d8f8
      - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ffb0455d904
      - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ffb0455d910
      - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ffb0455d91c
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ffb0455d928
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ffb0455d934
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ffb0455d940
      - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ffb0455d94c
      - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ffb0455d958
      - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb0455d964
      - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ffb0455d970
      - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ffb0455d97c
      - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ffb0455d988
      - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb0455d994
      - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ffb0455d9a0
      - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb0455d9ac
      - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0455d9b8
      - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0455d9c4
      - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb0455d9d0
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb0455d9dc
      - synchronizeResource:  : v24@0:8@16  imp=0x7ffb0455d9e8
      - updateFence:  : v24@0:8@16  imp=0x7ffb0455d9f4
      - waitForFence:  : v24@0:8@16  imp=0x7ffb0455da00
  optional_instance (2):
      - getTextureAccessCounters:region:mipLevel:slice:resetCounters:countersBuffer:countersBufferOffset:  : v108@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80c88@92Q100  imp=0x7ffb04561400
      - resetTextureAccessCounters:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ffb0456140c

## MTLBuffer
  required_instance (9):
      - length  : Q16@0:8  imp=0x7ffb0455da18
      - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb0455da24
      - addDebugMarker:range:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0455da30
      - contents  : ^v16@0:8  imp=0x7ffb0455da3c
      - gpuAddress  : Q16@0:8  imp=0x7ffb0455da48
      - newRemoteBufferViewForDevice:  : @24@0:8@16  imp=0x7ffb0455da54
      - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ffb0455da60
      - remoteStorageBuffer  : @16@0:8  imp=0x7ffb0455da6c
      - removeAllDebugMarkers  : v16@0:8  imp=0x7ffb0455da78
  property length : TQ,R
  property remoteStorageBuffer : T@"<MTLBuffer>",R
  property gpuAddress : TQ,R

## MTLBufferSPI
  required_instance (5):
      - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb0455da90
      - _aneIOSurface  : ^{__IOSurface=}16@0:8  imp=0x7ffb0455da9c
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ffb0455daa8
      - newLinearTextureWithDescriptor:offset:bytesPerRow:bytesPerImage:  : @48@0:8@16Q24Q32Q40  imp=0x7ffb0455dab4
      - newTiledTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ffb0455dac0
  optional_instance (8):
      - detachBacking  : c16@0:8  imp=0x7ffb04561420
      - parentGPUAddress  : Q16@0:8  imp=0x7ffb0456142c
      - parentGPUSize  : Q16@0:8  imp=0x7ffb04561438
      - replaceBackingWithBytesNoCopy:length:deallocator:  : c40@0:8^v16Q24@?32  imp=0x7ffb04561444
      - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ffb04561450
      - resourceIndex  : Q16@0:8  imp=0x7ffb0456145c
      - setParentGPUAddress:  : v24@0:8Q16  imp=0x7ffb04561468
      - setParentGPUSize:  : v24@0:8Q16  imp=0x7ffb04561474
  property iosurface : T^{__IOSurface=},R
  property resourceIndex : TQ,?,R,N
  property parentGPUAddress : TQ,?,N
  property parentGPUSize : TQ,?,N

## MTLCommandBuffer
  required_instance (39):
      - error  : @16@0:8  imp=0x7ffb0455dad8
      - GPUStartTime  : d16@0:8  imp=0x7ffb0455dae4
      - enqueue  : v16@0:8  imp=0x7ffb0455daf0
      - kernelStartTime  : d16@0:8  imp=0x7ffb0455dafc
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb0455db08
      - GPUEndTime  : d16@0:8  imp=0x7ffb0455db14
      - accelerationStructureCommandEncoder  : @16@0:8  imp=0x7ffb0455db20
      - accelerationStructureCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455db2c
      - addCompletedHandler:  : v24@0:8@?16  imp=0x7ffb0455db38
      - addScheduledHandler:  : v24@0:8@?16  imp=0x7ffb0455db44
      - blitCommandEncoder  : @16@0:8  imp=0x7ffb0455db50
      - blitCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455db5c
      - commandQueue  : @16@0:8  imp=0x7ffb0455db68
      - commit  : v16@0:8  imp=0x7ffb0455db74
      - computeCommandEncoder  : @16@0:8  imp=0x7ffb0455db80
      - computeCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455db8c
      - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ffb0455db98
      - device  : @16@0:8  imp=0x7ffb0455dba4
      - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ffb0455dbb0
      - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ffb0455dbbc
      - errorOptions  : Q16@0:8  imp=0x7ffb0455dbc8
      - kernelEndTime  : d16@0:8  imp=0x7ffb0455dbd4
      - label  : @16@0:8  imp=0x7ffb0455dbe0
      - logs  : @16@0:8  imp=0x7ffb0455dbec
      - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455dbf8
      - popDebugGroup  : v16@0:8  imp=0x7ffb0455dc04
      - presentDrawable:  : v24@0:8@16  imp=0x7ffb0455dc10
      - presentDrawable:afterMinimumDuration:  : v32@0:8@16d24  imp=0x7ffb0455dc1c
      - presentDrawable:atTime:  : v32@0:8@16d24  imp=0x7ffb0455dc28
      - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455dc34
      - resourceStateCommandEncoder  : @16@0:8  imp=0x7ffb0455dc40
      - resourceStateCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455dc4c
      - retainedReferences  : c16@0:8  imp=0x7ffb0455dc58
      - setLabel:  : v24@0:8@16  imp=0x7ffb0455dc64
      - status  : Q16@0:8  imp=0x7ffb0455dc70
      - useResidencySet:  : v24@0:8@16  imp=0x7ffb0455dc7c
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb0455dc88
      - waitUntilCompleted  : v16@0:8  imp=0x7ffb0455dc94
      - waitUntilScheduled  : v16@0:8  imp=0x7ffb0455dca0
  property device : T@"<MTLDevice>",R
  property commandQueue : T@"<MTLCommandQueue>",R
  property retainedReferences : Tc,R
  property errorOptions : TQ,R
  property label : T@"NSString",C
  property kernelStartTime : Td,R
  property kernelEndTime : Td,R
  property logs : T@"<MTLLogContainer>",R
  property GPUStartTime : Td,R
  property GPUEndTime : Td,R
  property status : TQ,R
  property error : T@"NSError",R

## MTLCommandBufferSPI
  required_instance (19):
      - deadlineProfile  : @16@0:8  imp=0x7ffb0455dcb8
      - addPurgedHeap:  : v24@0:8@16  imp=0x7ffb0455dcc4
      - addPurgedResource:  : v24@0:8@16  imp=0x7ffb0455dcd0
      - commitAndWaitUntilSubmittedWithDeadline:  : c24@0:8Q16  imp=0x7ffb0455dcdc
      - commitWithDeadline:  : v24@0:8Q16  imp=0x7ffb0455dce8
      - encodeConditionalAbortEvent:  : v24@0:8@16  imp=0x7ffb0455dcf4
      - encodeDashboardFinalizeForResourceGroup:dashboard:value:forIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0455dd00
      - encodeDashboardFinalizeForResourceGroup:dashboard:values:indices:count:  : v56@0:8@16Q24r^Q32r^Q40Q48  imp=0x7ffb0455dd0c
      - encodeDashboardTagForResourceGroup:  : v24@0:8@16  imp=0x7ffb0455dd18
      - encodeSignalEvent:value:agentMask:  : v40@0:8@16Q24Q32  imp=0x7ffb0455dd24
      - isProfilingEnabled  : c16@0:8  imp=0x7ffb0455dd30
      - presentDrawable:options:  : v32@0:8@16@24  imp=0x7ffb0455dd3c
      - profilingResults  : @16@0:8  imp=0x7ffb0455dd48
      - setLogs:  : v24@0:8@16  imp=0x7ffb0455dd54
      - setProfilingEnabled:  : v20@0:8c16  imp=0x7ffb0455dd60
      - setResponsibleTaskIDs:count:  : v28@0:8r^I16I24  imp=0x7ffb0455dd6c
      - setSharedIndirectionTable:  : v20@0:8c16  imp=0x7ffb0455dd78
      - sharedIndirectionTable  : c16@0:8  imp=0x7ffb0455dd84
      - userDictionary  : @16@0:8  imp=0x7ffb0455dd90
  optional_instance (32):
      - GPUStartTime  : d16@0:8  imp=0x7ffb04561488
      - kernelStartTime  : d16@0:8  imp=0x7ffb04561494
      - setPrivateData:  : v24@0:8@16  imp=0x7ffb045614a0
      - GPUEndTime  : d16@0:8  imp=0x7ffb045614ac
      - doCorruptCBSPI:  : v20@0:8i16  imp=0x7ffb045614b8
      - commitAndHold  : v16@0:8  imp=0x7ffb045614c4
      - commitAndWaitUntilSubmitted  : c16@0:8  imp=0x7ffb045614d0
      - computeCommandEncoderWithDispatchType:substreamCount:  : @28@0:8Q16I24  imp=0x7ffb045614dc
      - configWithCommandBufferDescriptor:  : v24@0:8@16  imp=0x7ffb045614e8
      - debugBufferContentsWithLength:  : ^v24@0:8^Q16  imp=0x7ffb045614f4
      - debugCommandEncoder  : @16@0:8  imp=0x7ffb04561500
      - dropResourceGroups:count:  : v32@0:8r^@16Q24  imp=0x7ffb0456150c
      - encodeCacheHintFinalize:resourceGroups:count:  : v40@0:8Q16r^@24Q32  imp=0x7ffb04561518
      - encodeCacheHintTag:resourceGroups:count:  : v40@0:8Q16r^@24Q32  imp=0x7ffb04561524
      - encodeSignalEventScheduled:value:  : v32@0:8@16Q24  imp=0x7ffb04561530
      - encodeWaitForEvent:value:timeout:  : v36@0:8@16Q24I32  imp=0x7ffb0456153c
      - getListIndex  : Q16@0:8  imp=0x7ffb04561548
      - globalTraceObjectID  : Q16@0:8  imp=0x7ffb04561554
      - kernelEndTime  : d16@0:8  imp=0x7ffb04561560
      - privateData  : @16@0:8  imp=0x7ffb0456156c
      - privateDataOffset  : Q16@0:8  imp=0x7ffb04561578
      - privateLoggingBuffer  : @16@0:8  imp=0x7ffb04561584
      - protectionOptions  : Q16@0:8  imp=0x7ffb04561590
      - sampledComputeCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ffb0456159c
      - sampledComputeCommandEncoderWithDispatchType:programInfoBuffer:capacity:  : @40@0:8Q16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ffb045615a8
      - sampledComputeCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ffb045615b4
      - sampledRenderCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ffb045615c0
      - setPrivateDataOffset:  : v24@0:8Q16  imp=0x7ffb045615cc
      - setPrivateLoggingBuffer:  : v24@0:8@16  imp=0x7ffb045615d8
      - setProtectionOptions:  : v24@0:8Q16  imp=0x7ffb045615e4
      - setResourceGroups:count:  : v32@0:8r^@16Q24  imp=0x7ffb045615f0
      - videoCommandEncoder  : @16@0:8  imp=0x7ffb045615fc
  property listIndex : TQ,?,R,N,GgetListIndex
  property profilingEnabled : Tc,GisProfilingEnabled
  property profilingResults : T@"NSDictionary",R
  property userDictionary : T@"NSMutableDictionary",R,N
  property kernelStartTime : Td,?,R
  property kernelEndTime : Td,?,R
  property GPUStartTime : Td,?,R
  property GPUEndTime : Td,?,R
  property globalTraceObjectID : TQ,?,R
  property privateData : T@"<MTLBuffer>",?
  property privateDataOffset : TQ,?
  property privateLoggingBuffer : T@"<MTLBuffer>",?
  property sharedIndirectionTable : Tc,N
  property deadlineProfile : T@"<MTLDeadlineProfile>",R,&

## MTLCommandEncoder
  required_instance (7):
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb0455dda8
      - device  : @16@0:8  imp=0x7ffb0455ddb4
      - endEncoding  : v16@0:8  imp=0x7ffb0455ddc0
      - insertDebugSignpost:  : v24@0:8@16  imp=0x7ffb0455ddcc
      - label  : @16@0:8  imp=0x7ffb0455ddd8
      - popDebugGroup  : v16@0:8  imp=0x7ffb0455dde4
      - setLabel:  : v24@0:8@16  imp=0x7ffb0455ddf0
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C

## MTLCommandEncoderSPI
  required_instance (1):
      - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ffb0455de08

## MTLCommandQueue
  required_instance (11):
      - addResidencySet:  : v24@0:8@16  imp=0x7ffb0455de20
      - addResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb0455de2c
      - commandBuffer  : @16@0:8  imp=0x7ffb0455de38
      - commandBufferWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455de44
      - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ffb0455de50
      - device  : @16@0:8  imp=0x7ffb0455de5c
      - insertDebugCaptureBoundary  : v16@0:8  imp=0x7ffb0455de68
      - label  : @16@0:8  imp=0x7ffb0455de74
      - removeResidencySet:  : v24@0:8@16  imp=0x7ffb0455de80
      - removeResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb0455de8c
      - setLabel:  : v24@0:8@16  imp=0x7ffb0455de98
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R

## MTLCommandQueueSPI
  required_instance (25):
      - finish  : v16@0:8  imp=0x7ffb0455deb0
      - completionQueue  : @16@0:8  imp=0x7ffb0455debc
      - disableCrossQueueHazardTracking  : c16@0:8  imp=0x7ffb0455dec8
      - setGPUPriority:  : c24@0:8Q16  imp=0x7ffb0455ded4
      - backgroundTrackingPID  : i16@0:8  imp=0x7ffb0455dee0
      - commitQueue  : @16@0:8  imp=0x7ffb0455deec
      - commitSynchronously  : c16@0:8  imp=0x7ffb0455def8
      - commitsWithQoS  : c16@0:8  imp=0x7ffb0455df04
      - executionEnabled  : c16@0:8  imp=0x7ffb0455df10
      - getBackgroundGPUPriority  : Q16@0:8  imp=0x7ffb0455df1c
      - getGPUPriority  : Q16@0:8  imp=0x7ffb0455df28
      - isOpenGLQueue  : c16@0:8  imp=0x7ffb0455df34
      - isProfilingEnabled  : c16@0:8  imp=0x7ffb0455df40
      - maxCommandBufferCount  : Q16@0:8  imp=0x7ffb0455df4c
      - qosLevel  : Q16@0:8  imp=0x7ffb0455df58
      - setBackgroundGPUPriority:  : c24@0:8Q16  imp=0x7ffb0455df64
      - setBackgroundGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ffb0455df70
      - setBackgroundTrackingPID:  : v20@0:8i16  imp=0x7ffb0455df7c
      - setCompletionQueue:  : v24@0:8@16  imp=0x7ffb0455df88
      - setExecutionEnabled:  : v20@0:8c16  imp=0x7ffb0455df94
      - setGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ffb0455dfa0
      - setProfilingEnabled:  : v20@0:8c16  imp=0x7ffb0455dfac
      - setSkipRender:  : v20@0:8c16  imp=0x7ffb0455dfb8
      - setSubmissionQueue:  : v24@0:8@16  imp=0x7ffb0455dfc4
      - skipRender  : c16@0:8  imp=0x7ffb0455dfd0
  optional_instance (22):
      - StatOptions  : Q16@0:8  imp=0x7ffb04561610
      - setCounterInfo:  : v24@0:8@16  imp=0x7ffb0456161c
      - setStatOptions:  : v24@0:8Q16  imp=0x7ffb04561628
      - StatLocations  : Q16@0:8  imp=0x7ffb04561634
      - setStatEnabled:  : v20@0:8c16  imp=0x7ffb04561640
      - addPerfSampleHandler:  : v24@0:8@?16  imp=0x7ffb0456164c
      - availableCounters  : @16@0:8  imp=0x7ffb04561658
      - availableCountersAndDict  : @16@0:8  imp=0x7ffb04561664
      - counterInfo  : @16@0:8  imp=0x7ffb04561670
      - dispatchAvailableCompletionNotifications  : v16@0:8  imp=0x7ffb0456167c
      - getRequestedCounters  : @16@0:8  imp=0x7ffb04561688
      - getStatLocations  : Q16@0:8  imp=0x7ffb04561694
      - getStatOptions  : Q16@0:8  imp=0x7ffb045616a0
      - isStatEnabled  : c16@0:8  imp=0x7ffb045616ac
      - numInternalSampleCounters  : Q16@0:8  imp=0x7ffb045616b8
      - numRequestedCounters  : Q16@0:8  imp=0x7ffb045616c4
      - requestCounters:  : i24@0:8@16  imp=0x7ffb045616d0
      - requestCounters:withIndex:  : i32@0:8@16Q24  imp=0x7ffb045616dc
      - setNumInternalSampleCounters:  : v24@0:8Q16  imp=0x7ffb045616e8
      - setNumRequestedCounters:  : v24@0:8Q16  imp=0x7ffb045616f4
      - setStatLocations:  : v24@0:8Q16  imp=0x7ffb04561700
      - subdivideCounterList:  : @24@0:8@16  imp=0x7ffb0456170c
  property backgroundTrackingPID : Ti
  property maxCommandBufferCount : TQ,R
  property qosLevel : TQ,R
  property commitQueue : T@"NSObject<OS_dispatch_queue>",R
  property commitSynchronously : Tc,R
  property completionQueue : T@"NSObject<OS_dispatch_queue>",R
  property disableCrossQueueHazardTracking : Tc,R
  property skipRender : Tc
  property executionEnabled : Tc
  property isOpenGLQueue : Tc,R
  property commitsWithQoS : Tc,R
  property profilingEnabled : Tc,GisProfilingEnabled
  property StatEnabled : Tc,?,N,GisStatEnabled
  property StatOptions : TQ,?,N,GgetStatOptions
  property StatLocations : TQ,?,N,GgetStatLocations
  property numRequestedCounters : TQ,?,N,GnumRequestedCounters
  property numInternalSampleCounters : TQ,?,N,GnumInternalSampleCounters
  property counterInfo : T@"NSMutableDictionary",?,&,GcounterInfo

## MTLComputeCommandEncoder
  required_instance (39):
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb0455dfe8
      - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb0455dff4
      - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ffb0455e000
      - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb0455e00c
      - dispatchType  : Q16@0:8  imp=0x7ffb0455e018
      - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb0455e024
      - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0455e030
      - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ffb0455e03c
      - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ffb0455e048
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb0455e054
      - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0455e060
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0455e06c
      - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0455e078
      - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0455e084
      - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb0455e090
      - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb0455e09c
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0455e0a8
      - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb0455e0b4
      - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb0455e0c0
      - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb0455e0cc
      - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb0455e0d8
      - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0455e0e4
      - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0455e0f0
      - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0455e0fc
      - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0455e108
      - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb0455e114
      - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0455e120
      - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb0455e12c
      - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb0455e138
      - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0455e144
      - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0455e150
      - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0455e15c
      - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0455e168
      - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0455e174
      - updateFence:  : v24@0:8@16  imp=0x7ffb0455e180
      - useHeap:  : v24@0:8@16  imp=0x7ffb0455e18c
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb0455e198
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb0455e1a4
      - waitForFence:  : v24@0:8@16  imp=0x7ffb0455e1b0
  property dispatchType : TQ,R

## MTLComputeCommandEncoderSPI
  required_instance (6):
      - setThreadgroupDistributionMode:  : v24@0:8q16  imp=0x7ffb0455e1c8
      - newKernelDebugInfo  : @16@0:8  imp=0x7ffb0455e1d4
      - setThreadgroupDistributionModeWithClusterGroupIndex:  : v20@0:8I16  imp=0x7ffb0455e1e0
      - setThreadgroupPackingDisabled:  : v20@0:8c16  imp=0x7ffb0455e1ec
      - useResidencySet:  : v24@0:8@16  imp=0x7ffb0455e1f8
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb0455e204
  optional_instance (19):
      - encodeStartElse  : v16@0:8  imp=0x7ffb04561720
      - signalProgress:  : v20@0:8I16  imp=0x7ffb0456172c
      - beginVirtualSubstream  : v16@0:8  imp=0x7ffb04561738
      - dispatchThreadsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb04561744
      - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ffb04561750
      - encodeEndDoWhile:offset:comparison:referenceValue:  : c44@0:8@16Q24Q32I40  imp=0x7ffb0456175c
      - encodeEndIf  : c16@0:8  imp=0x7ffb04561768
      - encodeEndWhile  : c16@0:8  imp=0x7ffb04561774
      - encodeStartDoWhile  : v16@0:8  imp=0x7ffb04561780
      - encodeStartIf:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffb0456178c
      - encodeStartWhile:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffb04561798
      - endVirtualSubstream  : v16@0:8  imp=0x7ffb045617a4
      - insertCompressedTextureReinterpretationFlush  : v16@0:8  imp=0x7ffb045617b0
      - insertUncompressedToCompressedFlush  : v16@0:8  imp=0x7ffb045617bc
      - nextVirtualSubstream  : Q16@0:8  imp=0x7ffb045617c8
      - setSubstream:  : v20@0:8I16  imp=0x7ffb045617d4
      - useResourceGroup:usage:  : v32@0:8@16Q24  imp=0x7ffb045617e0
      - waitForProgress:  : v20@0:8I16  imp=0x7ffb045617ec
      - waitForVirtualSubstream:  : v24@0:8Q16  imp=0x7ffb045617f8

## MTLComputePipelineState
  required_instance (13):
      - device  : @16@0:8  imp=0x7ffb0455e218
      - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb0455e224
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb0455e230
      - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ffb0455e23c
      - label  : @16@0:8  imp=0x7ffb0455e248
      - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb0455e254
      - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb0455e260
      - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455e26c
      - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455e278
      - shaderValidation  : q16@0:8  imp=0x7ffb0455e284
      - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb0455e290
      - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ffb0455e29c
      - threadExecutionWidth  : Q16@0:8  imp=0x7ffb0455e2a8
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property maxTotalThreadsPerThreadgroup : TQ,R
  property threadExecutionWidth : TQ,R
  property staticThreadgroupMemoryLength : TQ,R
  property supportIndirectCommandBuffers : Tc,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property shaderValidation : Tq,R,N

## MTLComputePipelineStateSPI
  required_instance (8):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb0455e2c0
      - allocatedSize  : Q16@0:8  imp=0x7ffb0455e2cc
      - debugInstrumentationData  : @16@0:8  imp=0x7ffb0455e2d8
      - getComputeKernelTelemetryID  : I16@0:8  imp=0x7ffb0455e2e4
      - gpuHandle  : Q16@0:8  imp=0x7ffb0455e2f0
      - shaderValidationState  : q16@0:8  imp=0x7ffb0455e2fc
      - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb0455e308
      - textureWriteRoundingMode  : q16@0:8  imp=0x7ffb0455e314
  optional_instance (2):
      - gpuAddress  : Q16@0:8  imp=0x7ffb04561810
      - resourceIndex  : Q16@0:8  imp=0x7ffb0456181c
  property textureWriteRoundingMode : Tq,R
  property staticThreadgroupMemoryLength : TQ,R
  property resourceIndex : TQ,?,R,N
  property gpuAddress : TQ,?,R,N
  property allocatedSize : TQ,R,N
  property uniqueIdentifier : TQ,R
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property gpuHandle : TQ,R
  property shaderValidationState : Tq,R,N

## MTLCounterSampleBuffer
  required_instance (4):
      - device  : @16@0:8  imp=0x7ffb0455e328
      - label  : @16@0:8  imp=0x7ffb0455e334
      - resolveCounterRange:  : @32@0:8{_NSRange=QQ}16  imp=0x7ffb0455e340
      - sampleCount  : Q16@0:8  imp=0x7ffb0455e34c
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property sampleCount : TQ,R

## MTLDepthStencilState
  required_instance (2):
      - device  : @16@0:8  imp=0x7ffb0455e360
      - label  : @16@0:8  imp=0x7ffb0455e36c
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R

## MTLDevice
  required_instance (118):
      - name  : @16@0:8  imp=0x7ffb0455e380
      - maxBufferLength  : Q16@0:8  imp=0x7ffb0455e38c
      - newCommandQueue  : @16@0:8  imp=0x7ffb0455e398
      - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb0455e3a4
      - newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb0455e3b0
      - supportsFamily:  : c24@0:8q16  imp=0x7ffb0455e3bc
      - maxTransferRate  : Q16@0:8  imp=0x7ffb0455e3c8
      - newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb0455e3d4
      - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb0455e3e0
      - newSharedTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455e3ec
      - accelerationStructureSizesWithDescriptor:  : {?=QQQ}24@0:8@16  imp=0x7ffb0455e3f8
      - architecture  : @16@0:8  imp=0x7ffb0455e404
      - areBarycentricCoordsSupported  : c16@0:8  imp=0x7ffb0455e410
      - areProgrammableSamplePositionsSupported  : c16@0:8  imp=0x7ffb0455e41c
      - areRasterOrderGroupsSupported  : c16@0:8  imp=0x7ffb0455e428
      - argumentBuffersSupport  : Q16@0:8  imp=0x7ffb0455e434
      - counterSets  : @16@0:8  imp=0x7ffb0455e440
      - currentAllocatedSize  : Q16@0:8  imp=0x7ffb0455e44c
      - getDefaultSamplePositions:count:  : v32@0:8^{?=ff}16Q24  imp=0x7ffb0455e458
      - hasUnifiedMemory  : c16@0:8  imp=0x7ffb0455e464
      - heapAccelerationStructureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ffb0455e470
      - heapAccelerationStructureSizeAndAlignWithSize:  : {?=QQ}24@0:8Q16  imp=0x7ffb0455e47c
      - heapBufferSizeAndAlignWithLength:options:  : {?=QQ}32@0:8Q16Q24  imp=0x7ffb0455e488
      - heapTextureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ffb0455e494
      - isDepth24Stencil8PixelFormatSupported  : c16@0:8  imp=0x7ffb0455e4a0
      - isHeadless  : c16@0:8  imp=0x7ffb0455e4ac
      - isLowPower  : c16@0:8  imp=0x7ffb0455e4b8
      - isRemovable  : c16@0:8  imp=0x7ffb0455e4c4
      - location  : Q16@0:8  imp=0x7ffb0455e4d0
      - locationNumber  : Q16@0:8  imp=0x7ffb0455e4dc
      - maxArgumentBufferSamplerCount  : Q16@0:8  imp=0x7ffb0455e4e8
      - maxThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb0455e4f4
      - maxThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ffb0455e500
      - maximumConcurrentCompilationTaskCount  : Q16@0:8  imp=0x7ffb0455e50c
      - minimumLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb0455e518
      - minimumTextureBufferAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb0455e524
      - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455e530
      - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ffb0455e53c
      - newArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ffb0455e548
      - newArgumentEncoderWithBufferBinding:  : @24@0:8@16  imp=0x7ffb0455e554
      - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0455e560
      - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ffb0455e56c
      - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ffb0455e578
      - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb0455e584
      - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455e590
      - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ffb0455e59c
      - newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb0455e5a8
      - newComputePipelineStateWithFunction:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb0455e5b4
      - newComputePipelineStateWithFunction:error:  : @32@0:8@16^@24  imp=0x7ffb0455e5c0
      - newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb0455e5cc
      - newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb0455e5d8
      - newCounterSampleBufferWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0455e5e4
      - newDefaultLibrary  : @16@0:8  imp=0x7ffb0455e5f0
      - newDefaultLibraryWithBundle:error:  : @32@0:8@16^@24  imp=0x7ffb0455e5fc
      - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455e608
      - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ffb0455e614
      - newEvent  : @16@0:8  imp=0x7ffb0455e620
      - newFence  : @16@0:8  imp=0x7ffb0455e62c
      - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455e638
      - newIOCommandQueueWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0455e644
      - newIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ffb0455e650
      - newIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb0455e65c
      - newIOHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ffb0455e668
      - newIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb0455e674
      - newLibraryWithData:error:  : @32@0:8@16^@24  imp=0x7ffb0455e680
      - newLibraryWithFile:error:  : @32@0:8@16^@24  imp=0x7ffb0455e68c
      - newLibraryWithSource:options:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ffb0455e698
      - newLibraryWithSource:options:error:  : @40@0:8@16@24^@32  imp=0x7ffb0455e6a4
      - newLibraryWithStitchedDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb0455e6b0
      - newLibraryWithStitchedDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0455e6bc
      - newLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb0455e6c8
      - newLogStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0455e6d4
      - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455e6e0
      - newRenderPipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb0455e6ec
      - newRenderPipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0455e6f8
      - newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb0455e704
      - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb0455e710
      - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb0455e71c
      - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb0455e728
      - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb0455e734
      - newResidencySetWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0455e740
      - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455e74c
      - newSharedEvent  : @16@0:8  imp=0x7ffb0455e758
      - newSharedEventWithHandle:  : @24@0:8@16  imp=0x7ffb0455e764
      - newSharedTextureWithHandle:  : @24@0:8@16  imp=0x7ffb0455e770
      - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455e77c
      - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ffb0455e788
      - peerCount  : I16@0:8  imp=0x7ffb0455e794
      - peerGroupID  : Q16@0:8  imp=0x7ffb0455e7a0
      - peerIndex  : I16@0:8  imp=0x7ffb0455e7ac
      - readWriteTextureSupport  : Q16@0:8  imp=0x7ffb0455e7b8
      - recommendedMaxWorkingSetSize  : Q16@0:8  imp=0x7ffb0455e7c4
      - registryID  : Q16@0:8  imp=0x7ffb0455e7d0
      - sampleTimestamps:gpuTimestamp:  : v32@0:8^Q16^Q24  imp=0x7ffb0455e7dc
      - setShouldMaximizeConcurrentCompilation:  : v20@0:8c16  imp=0x7ffb0455e7e8
      - shouldMaximizeConcurrentCompilation  : c16@0:8  imp=0x7ffb0455e7f4
      - sparseTileSizeInBytes  : Q16@0:8  imp=0x7ffb0455e800
      - sparseTileSizeInBytesForSparsePageSize:  : Q24@0:8q16  imp=0x7ffb0455e80c
      - sparseTileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ffb0455e818
      - sparseTileSizeWithTextureType:pixelFormat:sampleCount:sparsePageSize:  : {?=QQQ}48@0:8Q16Q24Q32q40  imp=0x7ffb0455e824
      - supports32BitFloatFiltering  : c16@0:8  imp=0x7ffb0455e830
      - supports32BitMSAA  : c16@0:8  imp=0x7ffb0455e83c
      - supportsBCTextureCompression  : c16@0:8  imp=0x7ffb0455e848
      - supportsCounterSampling:  : c24@0:8Q16  imp=0x7ffb0455e854
      - supportsDynamicLibraries  : c16@0:8  imp=0x7ffb0455e860
      - supportsFeatureSet:  : c24@0:8Q16  imp=0x7ffb0455e86c
      - supportsFunctionPointers  : c16@0:8  imp=0x7ffb0455e878
      - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ffb0455e884
      - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ffb0455e890
      - supportsPullModelInterpolation  : c16@0:8  imp=0x7ffb0455e89c
      - supportsQueryTextureLOD  : c16@0:8  imp=0x7ffb0455e8a8
      - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ffb0455e8b4
      - supportsRaytracing  : c16@0:8  imp=0x7ffb0455e8c0
      - supportsRaytracingFromRender  : c16@0:8  imp=0x7ffb0455e8cc
      - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ffb0455e8d8
      - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ffb0455e8e4
      - supportsTextureSampleCount:  : c24@0:8Q16  imp=0x7ffb0455e8f0
      - supportsVertexAmplificationCount:  : c24@0:8Q16  imp=0x7ffb0455e8fc
  optional_instance (2):
      - convertSparsePixelRegions:toTileRegions:withTileSize:alignmentMode:numRegions:  : v72@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56Q64  imp=0x7ffb04561830
      - convertSparseTileRegions:toPixelRegions:withTileSize:numRegions:  : v64@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56  imp=0x7ffb0456183c
  property name : T@"NSString",R
  property registryID : TQ,R
  property architecture : T@"MTLArchitecture",R
  property maxThreadsPerThreadgroup : T{?=QQQ},R
  property lowPower : Tc,R,GisLowPower
  property headless : Tc,R,GisHeadless
  property removable : Tc,R,GisRemovable
  property hasUnifiedMemory : Tc,R
  property recommendedMaxWorkingSetSize : TQ,R
  property location : TQ,R
  property locationNumber : TQ,R
  property maxTransferRate : TQ,R
  property depth24Stencil8PixelFormatSupported : Tc,R,GisDepth24Stencil8PixelFormatSupported
  property readWriteTextureSupport : TQ,R
  property argumentBuffersSupport : TQ,R
  property rasterOrderGroupsSupported : Tc,R,GareRasterOrderGroupsSupported
  property supports32BitFloatFiltering : Tc,R
  property supports32BitMSAA : Tc,R
  property supportsQueryTextureLOD : Tc,R
  property supportsBCTextureCompression : Tc,R
  property supportsPullModelInterpolation : Tc,R
  property barycentricCoordsSupported : Tc,R,GareBarycentricCoordsSupported
  property supportsShaderBarycentricCoordinates : Tc,R
  property currentAllocatedSize : TQ,R
  property maxThreadgroupMemoryLength : TQ,R
  property maxArgumentBufferSamplerCount : TQ,R
  property programmableSamplePositionsSupported : Tc,R,GareProgrammableSamplePositionsSupported
  property peerGroupID : TQ,R
  property peerIndex : TI,R
  property peerCount : TI,R
  property sparseTileSizeInBytes : TQ,R
  property maxBufferLength : TQ,R
  property counterSets : T@"NSArray",R
  property supportsDynamicLibraries : Tc,R
  property supportsRenderDynamicLibraries : Tc,R
  property supportsRaytracing : Tc,R
  property supportsFunctionPointers : Tc,R
  property supportsFunctionPointersFromRender : Tc,R
  property supportsRaytracingFromRender : Tc,R
  property supportsPrimitiveMotionBlur : Tc,R
  property shouldMaximizeConcurrentCompilation : Tc
  property maximumConcurrentCompilationTaskCount : TQ,R

## MTLDeviceSPI
  required_instance (392):
      - vendorName  : @16@0:8  imp=0x7ffb0455e910
      - GPUBVHBuilder  : @16@0:8  imp=0x7ffb0455e91c
      - isBCTextureCompressionSupported  : c16@0:8  imp=0x7ffb0455e928
      - maxTileSamplers  : Q16@0:8  imp=0x7ffb0455e934
      - minConstantBufferAlignmentBytes  : Q16@0:8  imp=0x7ffb0455e940
      - newDynamicLibraryFromURL:error:  : @32@0:8@16^@24  imp=0x7ffb0455e94c
      - supportsBGR10A2  : c16@0:8  imp=0x7ffb0455e958
      - supportsInvariantVertexPosition  : c16@0:8  imp=0x7ffb0455e964
      - supportsMemorylessRenderTargets  : c16@0:8  imp=0x7ffb0455e970
      - supportsStreamingCodecSignaling  : c16@0:8  imp=0x7ffb0455e97c
      - supportsViewportAndScissorArray  : c16@0:8  imp=0x7ffb0455e988
      - acceleratorPort  : I16@0:8  imp=0x7ffb0455e994
      - defaultTextureWriteRoundingMode  : q16@0:8  imp=0x7ffb0455e9a0
      - maxInterpolants  : Q16@0:8  imp=0x7ffb0455e9ac
      - maxTileTextures  : Q16@0:8  imp=0x7ffb0455e9b8
      - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb0455e9c4
      - supportsBufferWithAddressRanges  : c16@0:8  imp=0x7ffb0455e9d0
      - supportsIndirectDrawAndDispatch  : c16@0:8  imp=0x7ffb0455e9dc
      - supportsLargeFramebufferConfigs  : c16@0:8  imp=0x7ffb0455e9e8
      - supportsTextureOutOfBoundsReads  : c16@0:8  imp=0x7ffb0455e9f4
      - supportsWritableArrayOfTextures  : c16@0:8  imp=0x7ffb0455ea00
      - _deviceWrapper  : @16@0:8  imp=0x7ffb0455ea0c
      - _registerInterestNotification  : c16@0:8  imp=0x7ffb0455ea18
      - _removeRequested  : v16@0:8  imp=0x7ffb0455ea24
      - _setDeviceWrapper:  : v24@0:8@16  imp=0x7ffb0455ea30
      - _wasRemoved  : v16@0:8  imp=0x7ffb0455ea3c
      - allowLibrariesFromOtherPlatforms  : v16@0:8  imp=0x7ffb0455ea48
      - areGPUAssertionsEnabled  : c16@0:8  imp=0x7ffb0455ea54
      - areWritableHeapsEnabled  : c16@0:8  imp=0x7ffb0455ea60
      - bufferRobustnessSupport  : Q16@0:8  imp=0x7ffb0455ea6c
      - commandBufferErrorOptions  : Q16@0:8  imp=0x7ffb0455ea78
      - commandQueueLimit  : Q16@0:8  imp=0x7ffb0455ea84
      - compilerPropagatesThreadPriority:  : v20@0:8B16  imp=0x7ffb0455ea90
      - currentCommandQueueCount  : Q16@0:8  imp=0x7ffb0455ea9c
      - currentPerformanceState  : q16@0:8  imp=0x7ffb0455eaa8
      - dedicatedMemorySize  : Q16@0:8  imp=0x7ffb0455eab4
      - deserializeInstanceAccelerationStructure:fromBytes:primitiveAccelerationStructures:withDescriptor:  : v48@0:8@16r^v24@32@40  imp=0x7ffb0455eac0
      - deserializeInstanceAccelerationStructureFromBytes:primitiveAccelerationStructures:withDescriptor:  : @40@0:8^v16@24@32  imp=0x7ffb0455eacc
      - deserializePrimitiveAccelerationStructure:fromBytes:withDescriptor:  : v40@0:8@16r^v24@32  imp=0x7ffb0455ead8
      - deserializePrimitiveAccelerationStructureFromBytes:withDescriptor:  : @32@0:8^v16@24  imp=0x7ffb0455eae4
      - deviceCreationFlags  : Q16@0:8  imp=0x7ffb0455eaf0
      - deviceLinearReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb0455eafc
      - deviceLinearTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb0455eb08
      - deviceOrFeatureProfileSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ffb0455eb14
      - deviceSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ffb0455eb20
      - doubleFPConfig  : Q16@0:8  imp=0x7ffb0455eb2c
      - familyName  : @16@0:8  imp=0x7ffb0455eb38
      - featureProfile  : Q16@0:8  imp=0x7ffb0455eb44
      - getCompilerConnectionManager:  : ^{MTLCompilerConnectionManager=}20@0:8i16  imp=0x7ffb0455eb50
      - getMostCompatibleArchitecture:  : @24@0:8@16  imp=0x7ffb0455eb5c
      - halfFPConfig  : Q16@0:8  imp=0x7ffb0455eb68
      - indirectArgumentBufferCapabilities  : {IndirectArgumentBufferCapabilities=b1b1b1b29}16@0:8  imp=0x7ffb0455eb74
      - iosurfaceReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb0455eb80
      - iosurfaceTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb0455eb8c
      - isAnisoSampleFixSupported  : c16@0:8  imp=0x7ffb0455eb98
      - isCompatibleWithAccelerationStructure:  : c24@0:8{?=II}16  imp=0x7ffb0455eba4
      - isFixedLinePointFillDepthGradientSupported  : c16@0:8  imp=0x7ffb0455ebb0
      - isFloat32FilteringSupported  : c16@0:8  imp=0x7ffb0455ebbc
      - isLargeMRTSupported  : c16@0:8  imp=0x7ffb0455ebc8
      - isMagicMipmapSupported  : c16@0:8  imp=0x7ffb0455ebd4
      - isMsaa32bSupported  : c16@0:8  imp=0x7ffb0455ebe0
      - isPlacementHeapSupported  : c16@0:8  imp=0x7ffb0455ebec
      - isRTZRoundingSupported  : c16@0:8  imp=0x7ffb0455ebf8
      - isVendorSliceCompatibleWithDeploymentTarget:platform:sdkVersion:compilerPluginVersion:  : c32@0:8I16I20I24I28  imp=0x7ffb0455ec04
      - latestSupportedGenericBVHVersion  : Q16@0:8  imp=0x7ffb0455ec10
      - libraryCacheStats  : {?=II}16@0:8  imp=0x7ffb0455ec1c
      - limits  : r^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIffIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQ}16@0:8  imp=0x7ffb0455ec28
      - linearTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb0455ec34
      - linearTextureArrayAlignmentBytes  : Q16@0:8  imp=0x7ffb0455ec40
      - linearTextureArrayAlignmentSlice  : Q16@0:8  imp=0x7ffb0455ec4c
      - loadDynamicLibrariesForComputeDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0455ec58
      - loadDynamicLibrariesForComputeDescriptor:options:error:  : @40@0:8@16Q24^@32  imp=0x7ffb0455ec64
      - loadDynamicLibrariesForFunction:insertLibraries:error:  : @40@0:8@16@24^@32  imp=0x7ffb0455ec70
      - loadDynamicLibrariesForFunction:insertLibraries:options:error:  : @48@0:8@16@24Q32^@40  imp=0x7ffb0455ec7c
      - maxAccelerationStructureLevels  : Q16@0:8  imp=0x7ffb0455ec88
      - maxAccelerationStructureTraversalDepth  : Q16@0:8  imp=0x7ffb0455ec94
      - maxColorAttachments  : Q16@0:8  imp=0x7ffb0455eca0
      - maxComputeAttributes  : Q16@0:8  imp=0x7ffb0455ecac
      - maxComputeBuffers  : Q16@0:8  imp=0x7ffb0455ecb8
      - maxComputeInlineDataSize  : Q16@0:8  imp=0x7ffb0455ecc4
      - maxComputeLocalMemorySizes  : Q16@0:8  imp=0x7ffb0455ecd0
      - maxComputeSamplers  : Q16@0:8  imp=0x7ffb0455ecdc
      - maxComputeTextures  : Q16@0:8  imp=0x7ffb0455ece8
      - maxComputeThreadgroupMemory  : Q16@0:8  imp=0x7ffb0455ecf4
      - maxComputeThreadgroupMemoryAlignmentBytes  : Q16@0:8  imp=0x7ffb0455ed00
      - maxConcurrentExecutingCompilationTasks  : Q16@0:8  imp=0x7ffb0455ed0c
      - maxConstantBufferArguments  : Q16@0:8  imp=0x7ffb0455ed18
      - maxCustomSamplePositions  : Q16@0:8  imp=0x7ffb0455ed24
      - maxFenceInstances  : Q16@0:8  imp=0x7ffb0455ed30
      - maxFragmentBuffers  : Q16@0:8  imp=0x7ffb0455ed3c
      - maxFragmentInlineDataSize  : Q16@0:8  imp=0x7ffb0455ed48
      - maxFragmentSamplers  : Q16@0:8  imp=0x7ffb0455ed54
      - maxFragmentTextures  : Q16@0:8  imp=0x7ffb0455ed60
      - maxFramebufferStorageBits  : Q16@0:8  imp=0x7ffb0455ed6c
      - maxFunctionConstantIndices  : Q16@0:8  imp=0x7ffb0455ed78
      - maxIOCommandsInFlight  : Q16@0:8  imp=0x7ffb0455ed84
      - maxIndirectBuffers  : Q16@0:8  imp=0x7ffb0455ed90
      - maxIndirectSamplers  : Q16@0:8  imp=0x7ffb0455ed9c
      - maxIndirectSamplersPerDevice  : Q16@0:8  imp=0x7ffb0455eda8
      - maxIndirectTextures  : Q16@0:8  imp=0x7ffb0455edb4
      - maxInterpolatedComponents  : Q16@0:8  imp=0x7ffb0455edc0
      - maxLineWidth  : f16@0:8  imp=0x7ffb0455edcc
      - maxPointSize  : f16@0:8  imp=0x7ffb0455edd8
      - maxPredicatedNestingDepth  : Q16@0:8  imp=0x7ffb0455ede4
      - maxRasterizationRateLayerCount  : Q16@0:8  imp=0x7ffb0455edf0
      - maxTessellationFactor  : Q16@0:8  imp=0x7ffb0455edfc
      - maxTextureBufferWidth  : Q16@0:8  imp=0x7ffb0455ee08
      - maxTextureDepth3D  : Q16@0:8  imp=0x7ffb0455ee14
      - maxTextureDimensionCube  : Q16@0:8  imp=0x7ffb0455ee20
      - maxTextureHeight2D  : Q16@0:8  imp=0x7ffb0455ee2c
      - maxTextureHeight3D  : Q16@0:8  imp=0x7ffb0455ee38
      - maxTextureLayers  : Q16@0:8  imp=0x7ffb0455ee44
      - maxTextureWidth1D  : Q16@0:8  imp=0x7ffb0455ee50
      - maxTextureWidth2D  : Q16@0:8  imp=0x7ffb0455ee5c
      - maxTextureWidth3D  : Q16@0:8  imp=0x7ffb0455ee68
      - maxTileBuffers  : Q16@0:8  imp=0x7ffb0455ee74
      - maxTileInlineDataSize  : Q16@0:8  imp=0x7ffb0455ee80
      - maxTotalComputeThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb0455ee8c
      - maxVertexAmplificationCount  : Q16@0:8  imp=0x7ffb0455ee98
      - maxVertexAmplificationFactor  : Q16@0:8  imp=0x7ffb0455eea4
      - maxVertexAttributes  : Q16@0:8  imp=0x7ffb0455eeb0
      - maxVertexBuffers  : Q16@0:8  imp=0x7ffb0455eebc
      - maxVertexInlineDataSize  : Q16@0:8  imp=0x7ffb0455eec8
      - maxVertexSamplers  : Q16@0:8  imp=0x7ffb0455eed4
      - maxVertexTextures  : Q16@0:8  imp=0x7ffb0455eee0
      - maxViewportCount  : Q16@0:8  imp=0x7ffb0455eeec
      - maxVisibilityQueryOffset  : Q16@0:8  imp=0x7ffb0455eef8
      - metalAssertionsEnabled  : c16@0:8  imp=0x7ffb0455ef04
      - minBufferNoCopyAlignmentBytes  : Q16@0:8  imp=0x7ffb0455ef10
      - minLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb0455ef1c
      - minLinearTextureBaseAddressAlignmentForDescriptor:  : Q24@0:8@16  imp=0x7ffb0455ef28
      - minLinearTexturePitchAlignmentForDescriptor:mustMatchExactly:  : Q32@0:8@16^Q24  imp=0x7ffb0455ef34
      - minTilePixels  : Q16@0:8  imp=0x7ffb0455ef40
      - motionEstimatorCapabilities  : @16@0:8  imp=0x7ffb0455ef4c
      - newAccelerationStructureWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ffb0455ef58
      - newAccelerationStructureWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ffb0455ef64
      - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb0455ef70
      - newAccelerationStructureWithSize:withDescriptor:  : @32@0:8Q16@24  imp=0x7ffb0455ef7c
      - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ffb0455ef88
      - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0455ef94
      - newBinaryLibraryWithOptions:url:error:  : @40@0:8Q16@24^@32  imp=0x7ffb0455efa0
      - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455efac
      - newDynamicLibrary:computeDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ffb0455efb8
      - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ffb0455efc4
      - newDynamicLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0455efd0
      - newDynamicLibraryWithURL:options:error:  : @40@0:8@16Q24^@32  imp=0x7ffb0455efdc
      - newEventWithOptions:  : @24@0:8q16  imp=0x7ffb0455efe8
      - newIndirectArgumentBufferLayoutWithStructType:  : @24@0:8@16  imp=0x7ffb0455eff4
      - newIndirectCommandBufferWithDescriptor:maxCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb0455f000
      - newIndirectComputeCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb0455f00c
      - newIndirectRenderCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb0455f018
      - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455f024
      - newPerformanceStateAssertion:error:  : @32@0:8q16^@24  imp=0x7ffb0455f030
      - newPrecompiledComputePipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ffb0455f03c
      - newPrecompiledRenderPipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ffb0455f048
      - newProfileWithExecutionSize:  : @24@0:8Q16  imp=0x7ffb0455f054
      - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455f060
      - newRenderPipelineStateWithMeshDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb0455f06c
      - newRenderPipelineStateWithMeshDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0455f078
      - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb0455f084
      - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb0455f090
      - newSharedEventWithMachPort:  : @20@0:8I16  imp=0x7ffb0455f09c
      - newSharedEventWithOptions:  : @24@0:8q16  imp=0x7ffb0455f0a8
      - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ffb0455f0b4
      - newTextureWithDescriptor:iosurface:plane:slice:  : @48@0:8@16^{__IOSurface=}24Q32Q40  imp=0x7ffb0455f0c0
      - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ffb0455f0cc
      - newTiledTextureWithBytesNoCopy:length:deallocator:descriptor:offset:bytesPerRow:  : @64@0:8^v16Q24@?32@40Q48Q56  imp=0x7ffb0455f0d8
      - newTiledTextureWithBytesNoCopy:length:descriptor:offset:bytesPerRow:  : @56@0:8^v16Q24@32Q40Q48  imp=0x7ffb0455f0e4
      - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455f0f0
      - pipelineCacheStats  : {?=II}16@0:8  imp=0x7ffb0455f0fc
      - pluginData  : @16@0:8  imp=0x7ffb0455f108
      - productName  : @16@0:8  imp=0x7ffb0455f114
      - requiredLinearTextureBytesPerRowForDescriptor:  : Q24@0:8@16  imp=0x7ffb0455f120
      - requiresBFloat16Emulation  : c16@0:8  imp=0x7ffb0455f12c
      - requiresMeshShaderEmulation  : c16@0:8  imp=0x7ffb0455f138
      - requiresRaytracingEmulation  : c16@0:8  imp=0x7ffb0455f144
      - samplerReductionModeSupport  : Q16@0:8  imp=0x7ffb0455f150
      - setCommandBufferErrorOptions:  : v24@0:8Q16  imp=0x7ffb0455f15c
      - setCompilerProcessesCount:  : c20@0:8i16  imp=0x7ffb0455f168
      - setGPUAssertionsEnabled:  : v20@0:8c16  imp=0x7ffb0455f174
      - setMetalAssertionsEnabled:  : v20@0:8c16  imp=0x7ffb0455f180
      - setPluginData:  : v24@0:8@16  imp=0x7ffb0455f18c
      - setWritableHeapsEnabled:  : v20@0:8c16  imp=0x7ffb0455f198
      - sharedMemorySize  : Q16@0:8  imp=0x7ffb0455f1a4
      - singleFPConfig  : Q16@0:8  imp=0x7ffb0455f1b0
      - supportPriorityBand  : c16@0:8  imp=0x7ffb0455f1bc
      - supports2DLinearTexArraySPI  : c16@0:8  imp=0x7ffb0455f1c8
      - supports32BitFloatFiltering  : c16@0:8  imp=0x7ffb0455f1d4
      - supports32BitMSAA  : c16@0:8  imp=0x7ffb0455f1e0
      - supports32bpcMSAATextures  : c16@0:8  imp=0x7ffb0455f1ec
      - supports3DASTCTextures  : c16@0:8  imp=0x7ffb0455f1f8
      - supports3DBCTextures  : c16@0:8  imp=0x7ffb0455f204
      - supportsASTCHDRTextureCompression  : c16@0:8  imp=0x7ffb0455f210
      - supportsASTCTextureCompression  : c16@0:8  imp=0x7ffb0455f21c
      - supportsAlphaYUVFormats  : c16@0:8  imp=0x7ffb0455f228
      - supportsAnisoSampleFix  : c16@0:8  imp=0x7ffb0455f234
      - supportsArgumentBuffers  : c16@0:8  imp=0x7ffb0455f240
      - supportsArgumentBuffersTier2  : c16@0:8  imp=0x7ffb0455f24c
      - supportsArrayOfSamplers  : c16@0:8  imp=0x7ffb0455f258
      - supportsArrayOfTextures  : c16@0:8  imp=0x7ffb0455f264
      - supportsAtomicFloat  : c16@0:8  imp=0x7ffb0455f270
      - supportsAtomicUlongVoidMinMax  : c16@0:8  imp=0x7ffb0455f27c
      - supportsBCTextureCompression  : c16@0:8  imp=0x7ffb0455f288
      - supportsBaseVertexInstanceDrawing  : c16@0:8  imp=0x7ffb0455f294
      - supportsBfloat16Buffers  : c16@0:8  imp=0x7ffb0455f2a0
      - supportsBfloat16Format  : c16@0:8  imp=0x7ffb0455f2ac
      - supportsBinaryArchives  : c16@0:8  imp=0x7ffb0455f2b8
      - supportsBinaryLibraries  : c16@0:8  imp=0x7ffb0455f2c4
      - supportsBlackOrWhiteSamplerBorderColors  : c16@0:8  imp=0x7ffb0455f2d0
      - supportsBufferBoundsChecking  : c16@0:8  imp=0x7ffb0455f2dc
      - supportsBufferPrefetchStatistics  : c16@0:8  imp=0x7ffb0455f2e8
      - supportsBufferWithIOSurface  : c16@0:8  imp=0x7ffb0455f2f4
      - supportsBufferlessClientStorageTexture  : c16@0:8  imp=0x7ffb0455f300
      - supportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ffb0455f30c
      - supportsColorSpaceConversionMatrixSelection  : c16@0:8  imp=0x7ffb0455f318
      - supportsCombinedMSAAStoreAndResolveAction  : c16@0:8  imp=0x7ffb0455f324
      - supportsCommandBufferJump  : c16@0:8  imp=0x7ffb0455f330
      - supportsCompressedTextureViewSPI  : c16@0:8  imp=0x7ffb0455f33c
      - supportsComputeCompressedTextureWrite  : c16@0:8  imp=0x7ffb0455f348
      - supportsComputeMemoryBarrier  : c16@0:8  imp=0x7ffb0455f354
      - supportsConcurrentComputeDispatch  : c16@0:8  imp=0x7ffb0455f360
      - supportsConditionalLoadStore  : c16@0:8  imp=0x7ffb0455f36c
      - supportsCountingOcclusionQuery  : c16@0:8  imp=0x7ffb0455f378
      - supportsCustomBorderColor  : c16@0:8  imp=0x7ffb0455f384
      - supportsDeadlineProfile  : c16@0:8  imp=0x7ffb0455f390
      - supportsDepthClipMode  : c16@0:8  imp=0x7ffb0455f39c
      - supportsDepthClipModeClampExtended  : c16@0:8  imp=0x7ffb0455f3a8
      - supportsDeviceCoherency  : c16@0:8  imp=0x7ffb0455f3b4
      - supportsDevicePartitioning  : c16@0:8  imp=0x7ffb0455f3c0
      - supportsDynamicAttributeStride  : c16@0:8  imp=0x7ffb0455f3cc
      - supportsDynamicControlPointCount  : c16@0:8  imp=0x7ffb0455f3d8
      - supportsDynamicLibraries  : c16@0:8  imp=0x7ffb0455f3e4
      - supportsExplicitVisibilityGroups  : c16@0:8  imp=0x7ffb0455f3f0
      - supportsExtendedSamplerLODBiasRange  : c16@0:8  imp=0x7ffb0455f3fc
      - supportsExtendedVertexFormats  : c16@0:8  imp=0x7ffb0455f408
      - supportsExtendedXR10Formats  : c16@0:8  imp=0x7ffb0455f414
      - supportsExtendedYUVFormats  : c16@0:8  imp=0x7ffb0455f420
      - supportsFP32TessFactors  : c16@0:8  imp=0x7ffb0455f42c
      - supportsFastMathInfNaNPropagation  : c16@0:8  imp=0x7ffb0455f438
      - supportsFillTexture  : c16@0:8  imp=0x7ffb0455f444
      - supportsFixedLinePointFillDepthGradient  : c16@0:8  imp=0x7ffb0455f450
      - supportsFloat16BCubicFiltering  : c16@0:8  imp=0x7ffb0455f45c
      - supportsFloat16InfNanFiltering  : c16@0:8  imp=0x7ffb0455f468
      - supportsForceSeamsOnCubemaps  : c16@0:8  imp=0x7ffb0455f474
      - supportsForkJoin  : c16@0:8  imp=0x7ffb0455f480
      - supportsFragmentBufferWrites  : c16@0:8  imp=0x7ffb0455f48c
      - supportsFragmentOnlyEncoders  : c16@0:8  imp=0x7ffb0455f498
      - supportsFunctionPointers  : c16@0:8  imp=0x7ffb0455f4a4
      - supportsFunctionPointersFromMesh  : c16@0:8  imp=0x7ffb0455f4b0
      - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ffb0455f4bc
      - supportsGFXIndirectCommandBuffers  : c16@0:8  imp=0x7ffb0455f4c8
      - supportsGPUStatistics  : c16@0:8  imp=0x7ffb0455f4d4
      - supportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ffb0455f4e0
      - supportsGlobalVariableBindings  : c16@0:8  imp=0x7ffb0455f4ec
      - supportsGlobalVariableRelocation  : c16@0:8  imp=0x7ffb0455f4f8
      - supportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ffb0455f504
      - supportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ffb0455f510
      - supportsHeapAccelerationStructureAllocation  : c16@0:8  imp=0x7ffb0455f51c
      - supportsHeapWithAddressRanges  : c16@0:8  imp=0x7ffb0455f528
      - supportsIABHashForTools  : c16@0:8  imp=0x7ffb0455f534
      - supportsImageBlockSampleCoverageControl  : c16@0:8  imp=0x7ffb0455f540
      - supportsImageBlocks  : c16@0:8  imp=0x7ffb0455f54c
      - supportsIndirectStageInRegion  : c16@0:8  imp=0x7ffb0455f558
      - supportsIndirectTessellation  : c16@0:8  imp=0x7ffb0455f564
      - supportsIndirectTextures  : c16@0:8  imp=0x7ffb0455f570
      - supportsIndirectWritableTextures  : c16@0:8  imp=0x7ffb0455f57c
      - supportsInt64  : c16@0:8  imp=0x7ffb0455f588
      - supportsInterchangeTiled  : c16@0:8  imp=0x7ffb0455f594
      - supportsLateEvalEvent  : c16@0:8  imp=0x7ffb0455f5a0
      - supportsLayeredRendering  : c16@0:8  imp=0x7ffb0455f5ac
      - supportsLimitedYUVFormats  : c16@0:8  imp=0x7ffb0455f5b8
      - supportsLinearTexture2DArray  : c16@0:8  imp=0x7ffb0455f5c4
      - supportsLinearTextureFromSharedBuffer  : c16@0:8  imp=0x7ffb0455f5d0
      - supportsLossyCompression  : c16@0:8  imp=0x7ffb0455f5dc
      - supportsMSAADepthResolve  : c16@0:8  imp=0x7ffb0455f5e8
      - supportsMSAADepthResolveFilter  : c16@0:8  imp=0x7ffb0455f5f4
      - supportsMSAAStencilResolve  : c16@0:8  imp=0x7ffb0455f600
      - supportsMSAAStencilResolveFilter  : c16@0:8  imp=0x7ffb0455f60c
      - supportsMemoryOrderAtomics  : c16@0:8  imp=0x7ffb0455f618
      - supportsMeshRenderDynamicLibraries  : c16@0:8  imp=0x7ffb0455f624
      - supportsMeshShaders  : c16@0:8  imp=0x7ffb0455f630
      - supportsMeshShadersInICB  : c16@0:8  imp=0x7ffb0455f63c
      - supportsMipLevelsSmallerThanBlockSize  : c16@0:8  imp=0x7ffb0455f648
      - supportsMirrorClampToEdgeSamplerMode  : c16@0:8  imp=0x7ffb0455f654
      - supportsMutableTier1ArgumentBuffers  : c16@0:8  imp=0x7ffb0455f660
      - supportsNativeHardwareFP16  : c16@0:8  imp=0x7ffb0455f66c
      - supportsNonPrivateDepthStencilTextures  : c16@0:8  imp=0x7ffb0455f678
      - supportsNonPrivateMSAATextures  : c16@0:8  imp=0x7ffb0455f684
      - supportsNonSquareTileShaders  : c16@0:8  imp=0x7ffb0455f690
      - supportsNonUniformThreadgroupSize  : c16@0:8  imp=0x7ffb0455f69c
      - supportsNonZeroTextureWriteLOD  : c16@0:8  imp=0x7ffb0455f6a8
      - supportsNorm16BCubicFiltering  : c16@0:8  imp=0x7ffb0455f6b4
      - supportsOpenCLTextureWriteSwizzles  : c16@0:8  imp=0x7ffb0455f6c0
      - supportsPacked32TextureBufferWrites  : c16@0:8  imp=0x7ffb0455f6cc
      - supportsPartialRenderMemoryBarrier  : c16@0:8  imp=0x7ffb0455f6d8
      - supportsPerPlaneCompression  : c16@0:8  imp=0x7ffb0455f6e4
      - supportsPerformanceStateAssertion  : c16@0:8  imp=0x7ffb0455f6f0
      - supportsPipelineLibraries  : c16@0:8  imp=0x7ffb0455f6fc
      - supportsPlacementHeaps  : c16@0:8  imp=0x7ffb0455f708
      - supportsPostDepthCoverage  : c16@0:8  imp=0x7ffb0455f714
      - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ffb0455f720
      - supportsPrimitiveRestartOverride  : c16@0:8  imp=0x7ffb0455f72c
      - supportsProgrammableBlending  : c16@0:8  imp=0x7ffb0455f738
      - supportsProgrammableSamplePositions  : c16@0:8  imp=0x7ffb0455f744
      - supportsPublicXR10Formats  : c16@0:8  imp=0x7ffb0455f750
      - supportsPullModelInterpolation  : c16@0:8  imp=0x7ffb0455f75c
      - supportsQuadGroup  : c16@0:8  imp=0x7ffb0455f768
      - supportsQuadReduction  : c16@0:8  imp=0x7ffb0455f774
      - supportsQuadShufflesAndBroadcast  : c16@0:8  imp=0x7ffb0455f780
      - supportsQueryTextureLOD  : c16@0:8  imp=0x7ffb0455f78c
      - supportsRGBA10A2Gamma  : c16@0:8  imp=0x7ffb0455f798
      - supportsRTZRounding  : c16@0:8  imp=0x7ffb0455f7a4
      - supportsRasterOrderGroups  : c16@0:8  imp=0x7ffb0455f7b0
      - supportsRasterOrderGroupsColorAttachment  : c16@0:8  imp=0x7ffb0455f7bc
      - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ffb0455f7c8
      - supportsRayTracingAccelerationStructureCPUDeserialization  : c16@0:8  imp=0x7ffb0455f7d4
      - supportsRayTracingBuffersFromTables  : c16@0:8  imp=0x7ffb0455f7e0
      - supportsRayTracingCurves  : c16@0:8  imp=0x7ffb0455f7ec
      - supportsRayTracingDirectIntersectionResultAccess  : c16@0:8  imp=0x7ffb0455f7f8
      - supportsRayTracingExtendedVertexFormats  : c16@0:8  imp=0x7ffb0455f804
      - supportsRayTracingGPUTableUpdateBuffers  : c16@0:8  imp=0x7ffb0455f810
      - supportsRayTracingICBs  : c16@0:8  imp=0x7ffb0455f81c
      - supportsRayTracingIndirectInstanceAccelerationStructureBuild  : c16@0:8  imp=0x7ffb0455f828
      - supportsRayTracingMatrixLayout  : c16@0:8  imp=0x7ffb0455f834
      - supportsRayTracingMultiLevelInstancing  : c16@0:8  imp=0x7ffb0455f840
      - supportsRayTracingPerComponentMotionInterpolation  : c16@0:8  imp=0x7ffb0455f84c
      - supportsRayTracingPerPrimitiveData  : c16@0:8  imp=0x7ffb0455f858
      - supportsRayTracingTraversalMetrics  : c16@0:8  imp=0x7ffb0455f864
      - supportsRaytracingFromRender  : c16@0:8  imp=0x7ffb0455f870
      - supportsReadWriteBufferArguments  : c16@0:8  imp=0x7ffb0455f87c
      - supportsReadWriteTextureArguments  : c16@0:8  imp=0x7ffb0455f888
      - supportsReadWriteTextureArgumentsTier2  : c16@0:8  imp=0x7ffb0455f894
      - supportsReadWriteTextureCubeArguments  : c16@0:8  imp=0x7ffb0455f8a0
      - supportsRelaxedTextureViewRequirements  : c16@0:8  imp=0x7ffb0455f8ac
      - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ffb0455f8b8
      - supportsRenderMemoryBarrier  : c16@0:8  imp=0x7ffb0455f8c4
      - supportsRenderPassWithoutRenderTarget  : c16@0:8  imp=0x7ffb0455f8d0
      - supportsRenderTargetTextureRotation  : c16@0:8  imp=0x7ffb0455f8dc
      - supportsRenderTextureWrites  : c16@0:8  imp=0x7ffb0455f8e8
      - supportsRenderToLinearTextures  : c16@0:8  imp=0x7ffb0455f8f4
      - supportsResourceDetachBacking  : c16@0:8  imp=0x7ffb0455f900
      - supportsResourceHeaps  : c16@0:8  imp=0x7ffb0455f90c
      - supportsSIMDGroup  : c16@0:8  imp=0x7ffb0455f918
      - supportsSIMDGroupMatrix  : c16@0:8  imp=0x7ffb0455f924
      - supportsSIMDReduction  : c16@0:8  imp=0x7ffb0455f930
      - supportsSIMDShuffleAndFill  : c16@0:8  imp=0x7ffb0455f93c
      - supportsSIMDShufflesAndBroadcast  : c16@0:8  imp=0x7ffb0455f948
      - supportsSRGBwrites  : c16@0:8  imp=0x7ffb0455f954
      - supportsSampleCount:  : c24@0:8Q16  imp=0x7ffb0455f960
      - supportsSamplerAddressModeClampToHalfBorder  : c16@0:8  imp=0x7ffb0455f96c
      - supportsSamplerCompareFunction  : c16@0:8  imp=0x7ffb0455f978
      - supportsSamplerReductionMode  : c16@0:8  imp=0x7ffb0455f984
      - supportsSeparateDepthStencil  : c16@0:8  imp=0x7ffb0455f990
      - supportsSeparateVisibilityAndShadingRate  : c16@0:8  imp=0x7ffb0455f99c
      - supportsSetThreadgroupPackingDisabled  : c16@0:8  imp=0x7ffb0455f9a8
      - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ffb0455f9b4
      - supportsShaderLODAverage  : c16@0:8  imp=0x7ffb0455f9c0
      - supportsShaderMinLODClamp  : c16@0:8  imp=0x7ffb0455f9cc
      - supportsSharedFunctionTables  : c16@0:8  imp=0x7ffb0455f9d8
      - supportsSharedStorageHeapResources  : c16@0:8  imp=0x7ffb0455f9e4
      - supportsSharedStorageTextures  : c16@0:8  imp=0x7ffb0455f9f0
      - supportsSharedTextureHandles  : c16@0:8  imp=0x7ffb0455f9fc
      - supportsSparseDepthAttachments  : c16@0:8  imp=0x7ffb0455fa08
      - supportsSparseHeaps  : c16@0:8  imp=0x7ffb0455fa14
      - supportsSparseTextures  : c16@0:8  imp=0x7ffb0455fa20
      - supportsStackOverflowErrorCode  : c16@0:8  imp=0x7ffb0455fa2c
      - supportsStatefulDynamicLibraries  : c16@0:8  imp=0x7ffb0455fa38
      - supportsStencilFeedback  : c16@0:8  imp=0x7ffb0455fa44
      - supportsTLS  : c16@0:8  imp=0x7ffb0455fa50
      - supportsTessellation  : c16@0:8  imp=0x7ffb0455fa5c
      - supportsTexture2DMultisampleArray  : c16@0:8  imp=0x7ffb0455fa68
      - supportsTextureCubeArray  : c16@0:8  imp=0x7ffb0455fa74
      - supportsTextureSwizzle  : c16@0:8  imp=0x7ffb0455fa80
      - supportsTextureWriteRoundingMode:  : c24@0:8q16  imp=0x7ffb0455fa8c
      - supportsTileShaders  : c16@0:8  imp=0x7ffb0455fa98
      - supportsUnalignedVertexFetch  : c16@0:8  imp=0x7ffb0455faa4
      - supportsVariableRateRasterization  : c16@0:8  imp=0x7ffb0455fab0
      - supportsVertexAmplification  : c16@0:8  imp=0x7ffb0455fabc
      - supportsVirtualSubstreams  : c16@0:8  imp=0x7ffb0455fac8
      - supportsYCBCRFormats  : c16@0:8  imp=0x7ffb0455fad4
      - supportsYCBCRFormats12  : c16@0:8  imp=0x7ffb0455fae0
      - supportsYCBCRFormatsPQ  : c16@0:8  imp=0x7ffb0455faec
      - supportsYCBCRFormatsXR  : c16@0:8  imp=0x7ffb0455faf8
      - supportsYCBCRPackedFormats12  : c16@0:8  imp=0x7ffb0455fb04
      - supportsYCBCRPackedFormatsPQ  : c16@0:8  imp=0x7ffb0455fb10
      - supportsYCBCRPackedFormatsXR  : c16@0:8  imp=0x7ffb0455fb1c
      - targetDeviceArchitecture  : @16@0:8  imp=0x7ffb0455fb28
      - targetDeviceInfo  : r^{MTLTargetDeviceArch=QI*}16@0:8  imp=0x7ffb0455fb34
      - unloadShaderCaches  : v16@0:8  imp=0x7ffb0455fb40
      - validateDynamicLibrary:state:error:  : c36@0:8@16c24^@28  imp=0x7ffb0455fb4c
      - validateDynamicLibraryDescriptor:error:  : c32@0:8@16^@24  imp=0x7ffb0455fb58
      - validateDynamicLibraryURL:error:  : c32@0:8@16^@24  imp=0x7ffb0455fb64
  optional_instance (80):
      - newBufferWithBytesNoCopy:length:options:gpuAddress:deallocator:  : @56@0:8^v16Q24Q32Q40@?48  imp=0x7ffb04561850
      - newLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0456185c
      - tileSizeWithSparsePageSize:textureType:pixelFormat:sampleCount:  : {?=QQQ}48@0:8q16Q24Q32Q40  imp=0x7ffb04561868
      - compileVisibleFunction:withDescriptor:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ffb04561874
      - compileVisibleFunction:withDescriptor:destinationBinaryArchive:error:  : v48@0:8@16@24@32^@40  imp=0x7ffb04561880
      - compileVisibleFunction:withDescriptor:error:  : v40@0:8@16@24^@32  imp=0x7ffb0456188c
      - copyIOSurfaceSharedTextureProperties:  : @24@0:8@16  imp=0x7ffb04561898
      - deserializeCompileTimeStats:addToDictionary:  : v32@0:8@16@24  imp=0x7ffb045618a4
      - endCollectingPipelineDescriptors  : @16@0:8  imp=0x7ffb045618b0
      - getBVHBuilderLock  : ^{os_unfair_lock_s=I}16@0:8  imp=0x7ffb045618bc
      - getRawBVHBuilderPtr  : @16@0:8  imp=0x7ffb045618c8
      - getShaderCacheKeys  : ^v16@0:8  imp=0x7ffb045618d4
      - getSurfaceMode:width:height:forId:  : i44@0:8^Q16^I24^I32I40  imp=0x7ffb045618e0
      - indirectArgumentBufferDecodingData  : @16@0:8  imp=0x7ffb045618ec
      - isASTCPixelFormatsSupported  : c16@0:8  imp=0x7ffb045618f8
      - isClampToHalfBorderSupported  : c16@0:8  imp=0x7ffb04561904
      - isCustomBorderColorSupported  : c16@0:8  imp=0x7ffb04561910
      - isFramebufferReadSupported  : c16@0:8  imp=0x7ffb0456191c
      - isQuadDataSharingSupported  : c16@0:8  imp=0x7ffb04561928
      - isRGB10A2GammaSupported  : c16@0:8  imp=0x7ffb04561934
      - isSystemDefaultDevice  : c16@0:8  imp=0x7ffb04561940
      - mapShaderSampleBufferWithBuffer:capacity:size:  : c40@0:8^{?=III}16Q24Q32  imp=0x7ffb0456194c
      - maximumComputeSubstreams  : I16@0:8  imp=0x7ffb04561958
      - newBufferWithBytes:length:options:gpuAddress:  : @48@0:8r^v16Q24Q32Q40  imp=0x7ffb04561964
      - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ffb04561970
      - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ffb0456197c
      - newBufferWithLength:options:gpuAddress:  : @40@0:8Q16Q24Q32  imp=0x7ffb04561988
      - newComputePipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ffb04561994
      - newComputePipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb045619a0
      - newComputePipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb045619ac
      - newComputePipelineStateWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb045619b8
      - newDagStringWithGraphs:  : @24@0:8@16  imp=0x7ffb045619c4
      - newFunctionWithGLCoreIR:functionType:  : @32@0:8^v16Q24  imp=0x7ffb045619d0
      - newFunctionWithGLCoreIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ffb045619dc
      - newFunctionWithGLESIR:functionType:  : @32@0:8^v16Q24  imp=0x7ffb045619e8
      - newFunctionWithGLESIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ffb045619f4
      - newFunctionWithGLIR:functionType:  : @32@0:8^v16Q24  imp=0x7ffb04561a00
      - newFunctionWithGLIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ffb04561a0c
      - newGLDrawable  : @16@0:8  imp=0x7ffb04561a18
      - newIndirectArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ffb04561a24
      - newIndirectArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ffb04561a30
      - newLateEvalEvent  : @16@0:8  imp=0x7ffb04561a3c
      - newLibraryWithCIFilters:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb04561a48
      - newLibraryWithCIFiltersForComputePipeline:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb04561a54
      - newLibraryWithDAG:functions:error:  : @40@0:8@16@24^@32  imp=0x7ffb04561a60
      - newLibraryWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb04561a6c
      - newLibraryWithDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ffb04561a78
      - newLibraryWithGraphs:functions:error:  : @40@0:8@16@24^@32  imp=0x7ffb04561a84
      - newLibraryWithGraphsSPI:functions:error:  : @40@0:8@16@24^@32  imp=0x7ffb04561a90
      - newLibraryWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb04561a9c
      - newLibraryWithStitchedDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ffb04561aa8
      - newMotionEstimationPipelineWithDescriptor:  : @24@0:8@16  imp=0x7ffb04561ab4
      - newPipelineLibraryWithFilePath:error:  : @32@0:8@16^@24  imp=0x7ffb04561ac0
      - newRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ffb04561acc
      - newRenderPipelineStateWithTileDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb04561ad8
      - newRenderPipelineStateWithTileDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb04561ae4
      - newResourceGroupFromResources:count:  : @32@0:8r^@16Q24  imp=0x7ffb04561af0
      - newStructTypeWithSerializedData:  : @24@0:8@16  imp=0x7ffb04561afc
      - newTextureLayoutWithDescriptor:isHeapOrBufferBacked:  : @28@0:8@16c24  imp=0x7ffb04561b08
      - newTextureWithBytesNoCopy:length:descriptor:deallocator:  : @48@0:8^v16Q24@32@?40  imp=0x7ffb04561b14
      - newTileRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ffb04561b20
      - reserveGPUAddressRange:  : c32@0:8{_NSRange=QQ}16  imp=0x7ffb04561b2c
      - reserveResourceIndicesForResourceType:indices:indexCount:  : v40@0:8Q16^Q24Q32  imp=0x7ffb04561b38
      - resourcePatchingTypeForResourceType:  : Q24@0:8Q16  imp=0x7ffb04561b44
      - serializeComputePipelineDescriptor:  : @24@0:8@16  imp=0x7ffb04561b50
      - serializeRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ffb04561b5c
      - serializeStructType:  : @24@0:8@16  imp=0x7ffb04561b68
      - serializeStructType:version:  : @28@0:8@16I24  imp=0x7ffb04561b74
      - serializeTileRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ffb04561b80
      - setIndirectArgumentBufferDecodingData:  : v24@0:8@16  imp=0x7ffb04561b8c
      - setRawBVHBuilderPtr:  : v24@0:8@16  imp=0x7ffb04561b98
      - setShaderDebugInfoCaching:  : v20@0:8c16  imp=0x7ffb04561ba4
      - setupMPSFunctionTable:  : v24@0:8^{MPSFunctionTable=}16  imp=0x7ffb04561bb0
      - shaderDebugInfoCaching  : c16@0:8  imp=0x7ffb04561bbc
      - sparseTexturesSupport  : Q16@0:8  imp=0x7ffb04561bc8
      - startCollectingPipelineDescriptors  : v16@0:8  imp=0x7ffb04561bd4
      - startCollectingPipelineDescriptorsUsingPrefixForNames:  : v24@0:8@16  imp=0x7ffb04561be0
      - supportsPrimitiveType:  : c24@0:8Q16  imp=0x7ffb04561bec
      - unmapShaderSampleBuffer  : v16@0:8  imp=0x7ffb04561bf8
      - writeMeshShaderEmulatorDataStructureHeader:meshShaderPSO:scalingFactor:  : v40@0:8^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16@24Q32  imp=0x7ffb04561c04
  property supportsBufferlessClientStorageTexture : Tc,R,N
  property supportsComputeMemoryBarrier : Tc,R,N
  property supportsRenderMemoryBarrier : Tc,R,N
  property supportsPartialRenderMemoryBarrier : Tc,R,N
  property supportsArgumentBuffersTier2 : Tc,R,N
  property supportsReadWriteTextureArgumentsTier2 : Tc,R,N
  property supportsStreamingCodecSignaling : Tc,R,N
  property supportsProgrammableSamplePositions : Tc,R,N
  property supportsLargeFramebufferConfigs : Tc,R,N
  property supportsCustomBorderColor : Tc,R,N
  property supportsSamplerAddressModeClampToHalfBorder : Tc,R,N
  property supportsBCTextureCompression : Tc,R,N
  property supports3DBCTextures : Tc,R,N
  property supportsRGBA10A2Gamma : Tc,R,N
  property supportsBGR10A2 : Tc,R,N
  property supportsPrimitiveRestartOverride : Tc,R,N
  property supportsGlobalVariableRelocation : Tc,R,N
  property supportsGlobalVariableRelocationRender : Tc,R,N
  property supportsGlobalVariableRelocationCompute : Tc,R,N
  property supportsTLS : Tc,R,N
  property supportsGlobalVariableBindings : Tc,R,N
  property supportsGlobalVariableBindingInDylibs : Tc,R,N
  property supports32bpcMSAATextures : Tc,R,N
  property supports32BitMSAA : Tc,R,N
  property supports32BitFloatFiltering : Tc,R,N
  property supportsQueryTextureLOD : Tc,R,N
  property supportsVertexAmplification : Tc,R,N
  property supportsSamplerReductionMode : Tc,R,N
  property supportsPlacementHeaps : Tc,R,N
  property supportsOpenCLTextureWriteSwizzles : Tc,R,N
  property supportsPullModelInterpolation : Tc,R,N
  property supportsInt64 : Tc,R,N
  property supportsFixedLinePointFillDepthGradient : Tc,R,N
  property supportsLateEvalEvent : Tc,R,N
  property supportsNonZeroTextureWriteLOD : Tc,R,N
  property supportsSharedTextureHandles : Tc,R,N
  property supportsBufferPrefetchStatistics : Tc,R,N
  property supportsLimitedYUVFormats : Tc,R,N
  property supportsNonPrivateDepthStencilTextures : Tc,R,N
  property supportsNonPrivateMSAATextures : Tc,R,N
  property supportsSharedStorageHeapResources : Tc,R,N
  property supportsSharedStorageTextures : Tc,R,N
  property supportsLinearTextureFromSharedBuffer : Tc,R,N
  property supportsPipelineLibraries : Tc,R,N
  property supportsFragmentOnlyEncoders : Tc,R,N
  property supportsBufferWithIOSurface : Tc,R,N
  property supportsProgrammableBlending : Tc,R,N
  property supportsRenderToLinearTextures : Tc,R,N
  property supportsMemorylessRenderTargets : Tc,R,N
  property supportsFastMathInfNaNPropagation : Tc,R,N
  property supportsInvariantVertexPosition : Tc,R,N
  property supportsShaderLODAverage : Tc,R,N
  property supportsRelaxedTextureViewRequirements : Tc,R,N
  property supportsSeparateDepthStencil : Tc,R,N
  property supportsGPUStatistics : Tc,R,N
  property supportsCompressedTextureViewSPI : Tc,R,N
  property supportsRenderTargetTextureRotation : Tc,R,N
  property supportsDynamicControlPointCount : Tc,R,N
  property supportsIABHashForTools : Tc,R,N
  property supportsBinaryArchives : Tc,R,N
  property supportsBinaryLibraries : Tc,R,N
  property supportsDeadlineProfile : Tc,R,N
  property supportsFillTexture : Tc,R,N
  property supportsSetThreadgroupPackingDisabled : Tc,R,N
  property supportsASTCTextureCompression : Tc,R,N
  property supportsExtendedYUVFormats : Tc,R,N
  property supportsPublicXR10Formats : Tc,R,N
  property supportsSRGBwrites : Tc,R,N
  property supportsDepthClipMode : Tc,R,N
  property supportsResourceHeaps : Tc,R,N
  property supportsArgumentBuffers : Tc,R,N
  property supportsPacked32TextureBufferWrites : Tc,R,N
  property supports3DASTCTextures : Tc,R,N
  property supportsExtendedXR10Formats : Tc,R,N
  property supportsFragmentBufferWrites : Tc,R,N
  property supportsCountingOcclusionQuery : Tc,R,N
  property supportsBaseVertexInstanceDrawing : Tc,R,N
  property supportsIndirectDrawAndDispatch : Tc,R,N
  property supportsTessellation : Tc,R,N
  property supportsReadWriteBufferArguments : Tc,R,N
  property supportsArrayOfTextures : Tc,R,N
  property supportsArrayOfSamplers : Tc,R,N
  property supportsCombinedMSAAStoreAndResolveAction : Tc,R,N
  property supportsMutableTier1ArgumentBuffers : Tc,R,N
  property supportsSamplerCompareFunction : Tc,R,N
  property supportsMSAADepthResolve : Tc,R,N
  property supportsMSAAStencilResolve : Tc,R,N
  property supportsMSAADepthResolveFilter : Tc,R,N
  property supportsGFXIndirectCommandBuffers : Tc,R,N
  property supportsCMPIndirectCommandBuffers : Tc,R,N
  property supportsIndirectStageInRegion : Tc,R,N
  property supportsIndirectTextures : Tc,R,N
  property supportsNorm16BCubicFiltering : Tc,R,N
  property supportsTextureOutOfBoundsReads : Tc,R,N
  property supportsTextureSwizzle : Tc,R,N
  property supportsAlphaYUVFormats : Tc,R,N
  property supportsMemoryOrderAtomics : Tc,R,N
  property supportsQuadGroup : Tc,R,N
  property supportsRenderTextureWrites : Tc,R,N
  property supportsImageBlocks : Tc,R,N
  property supportsTileShaders : Tc,R,N
  property supportsImageBlockSampleCoverageControl : Tc,R,N
  property supportsNativeHardwareFP16 : Tc,R,N
  property supportsPostDepthCoverage : Tc,R,N
  property supportsMipLevelsSmallerThanBlockSize : Tc,R,N
  property supportsNonUniformThreadgroupSize : Tc,R,N
  property supportsReadWriteTextureArguments : Tc,R,N
  property supportsReadWriteTextureCubeArguments : Tc,R,N
  property supportsTextureCubeArray : Tc,R,N
  property supportsQuadShufflesAndBroadcast : Tc,R,N
  property supportsConcurrentComputeDispatch : Tc,R,N
  property supportsRenderPassWithoutRenderTarget : Tc,R,N
  property supportsRasterOrderGroups : Tc,R,N
  property supportsRasterOrderGroupsColorAttachment : Tc,R,N
  property supportsDynamicAttributeStride : Tc,R,N
  property supportsLinearTexture2DArray : Tc,R,N
  property supportsNonSquareTileShaders : Tc,R,N
  property supportsSeparateVisibilityAndShadingRate : Tc,R,N
  property supports2DLinearTexArraySPI : Tc,R,N
  property supportsLayeredRendering : Tc,R,N
  property supportsViewportAndScissorArray : Tc,R,N
  property supportsIndirectTessellation : Tc,R,N
  property supportsMSAAStencilResolveFilter : Tc,R,N
  property supportsStencilFeedback : Tc,R,N
  property supportsFP32TessFactors : Tc,R,N
  property supportsUnalignedVertexFetch : Tc,R,N
  property supportsExtendedVertexFormats : Tc,R,N
  property supportsResourceDetachBacking : Tc,R,N
  property supportsBufferWithAddressRanges : Tc,R,N
  property supportsHeapWithAddressRanges : Tc,R,N
  property supportsSIMDGroup : Tc,R,N
  property supportsShaderMinLODClamp : Tc,R,N
  property supportsSIMDShufflesAndBroadcast : Tc,R,N
  property supportsWritableArrayOfTextures : Tc,R,N
  property supportsVariableRateRasterization : Tc,R,N
  property supportsYCBCRFormats : Tc,R,N
  property supportsYCBCRFormatsPQ : Tc,R,N
  property supportsYCBCRFormats12 : Tc,R,N
  property supportsYCBCRFormatsXR : Tc,R,N
  property supportsASTCHDRTextureCompression : Tc,R,N
  property supportsSparseTextures : Tc,R,N
  property supportsSparseHeaps : Tc,R,N
  property supportsIndirectWritableTextures : Tc,R,N
  property supportsFunctionPointers : Tc,R,N
  property supportsDynamicLibraries : Tc,R,N
  property supportsStatefulDynamicLibraries : Tc,R,N
  property supportsRenderDynamicLibraries : Tc,R,N
  property supportsFunctionPointersFromRender : Tc,R,N
  property supportsSharedFunctionTables : Tc,R,N
  property supportsRaytracingFromRender : Tc,R,N
  property supportsPrimitiveMotionBlur : Tc,R,N
  property supportsRayTracingExtendedVertexFormats : Tc,R,N
  property supportsHeapAccelerationStructureAllocation : Tc,R,N
  property supportsRayTracingPerPrimitiveData : Tc,R,N
  property supportsRayTracingTraversalMetrics : Tc,R,N
  property supportsRayTracingBuffersFromTables : Tc,R,N
  property supportsRayTracingAccelerationStructureCPUDeserialization : Tc,R,N
  property supportsRayTracingMultiLevelInstancing : Tc,R,N
  property supportsRayTracingIndirectInstanceAccelerationStructureBuild : Tc,R,N
  property supportsRayTracingGPUTableUpdateBuffers : Tc,R,N
  property supportsRayTracingCurves : Tc,R,N
  property supportsShaderBarycentricCoordinates : Tc,R,N
  property supportsBlackOrWhiteSamplerBorderColors : Tc,R,N
  property supportsMirrorClampToEdgeSamplerMode : Tc,R,N
  property supportsSIMDReduction : Tc,R,N
  property supportsDepthClipModeClampExtended : Tc,R,N
  property supportsTexture2DMultisampleArray : Tc,R,N
  property supportsForceSeamsOnCubemaps : Tc,R,N
  property supportsFloat16BCubicFiltering : Tc,R,N
  property supportsFloat16InfNanFiltering : Tc,R,N
  property supportsRTZRounding : Tc,R,N
  property supportsAnisoSampleFix : Tc,R,N
  property supportsYCBCRPackedFormatsPQ : Tc,R,N
  property supportsYCBCRPackedFormats12 : Tc,R,N
  property supportsYCBCRPackedFormatsXR : Tc,R,N
  property supportsBufferBoundsChecking : Tc,R,N
  property supportsForkJoin : Tc,R,N
  property supportsDevicePartitioning : Tc,R,N
  property supportsComputeCompressedTextureWrite : Tc,R,N
  property supportsSIMDGroupMatrix : Tc,R,N
  property supportsInterchangeTiled : Tc,R,N
  property supportsQuadReduction : Tc,R,N
  property supportsVirtualSubstreams : Tc,R,N
  property supportsSIMDShuffleAndFill : Tc,R,N
  property supportsBfloat16Format : Tc,R,N
  property supportsSparseDepthAttachments : Tc,R,N
  property supportsAtomicUlongVoidMinMax : Tc,R,N
  property supportsLossyCompression : Tc,R,N
  property supportsAtomicFloat : Tc,R,N
  property supportsMeshShaders : Tc,R,N
  property supportsFunctionPointersFromMesh : Tc,R,N
  property supportsMeshShadersInICB : Tc,R,N
  property supportsMeshRenderDynamicLibraries : Tc,R,N
  property supportsBfloat16Buffers : Tc,R,N
  property supportsCommandBufferJump : Tc,R,N
  property supportsColorSpaceConversionMatrixSelection : Tc,R,N
  property supportsPerPlaneCompression : Tc,R,N
  property supportsConditionalLoadStore : Tc,R,N
  property supportsStackOverflowErrorCode : Tc,R,N
  property supportsRayTracingICBs : Tc,R,N
  property supportsPerformanceStateAssertion : Tc,R,N
  property supportsExplicitVisibilityGroups : Tc,R,N
  property supportsRayTracingMatrixLayout : Tc,R,N
  property supportsRayTracingDirectIntersectionResultAccess : Tc,R,N
  property supportsRayTracingPerComponentMotionInterpolation : Tc,R,N
  property supportsExtendedSamplerLODBiasRange : Tc,R,N
  property supportsDeviceCoherency : Tc,R,N
  property bufferRobustnessSupport : TQ,R
  property deviceCreationFlags : TQ,R
  property gpuAssertionsEnabled : Tc,GareGPUAssertionsEnabled,SsetGPUAssertionsEnabled:
  property writableHeapsEnabled : Tc,GareWritableHeapsEnabled,SsetWritableHeapsEnabled:
  property commandBufferErrorOptions : TQ,N
  property BCTextureCompressionSupported : Tc,R,GisBCTextureCompressionSupported
  property targetDeviceInfo : Tr^{MTLTargetDeviceArch=QI*},R
  property targetDeviceArchitecture : T@"MTLTargetDeviceArchitecture",R
  property shaderDebugInfoCaching : Tc,?
  property systemDefaultDevice : Tc,?,R,GisSystemDefaultDevice
  property ASTCPixelFormatsSupported : Tc,?,R,GisASTCPixelFormatsSupported
  property framebufferReadSupported : Tc,?,R,GisFramebufferReadSupported
  property magicMipmapSupported : Tc,R,GisMagicMipmapSupported
  property halfFPConfig : TQ,R
  property singleFPConfig : TQ,R
  property doubleFPConfig : TQ,R
  property metalAssertionsEnabled : Tc,N
  property featureProfile : TQ,R
  property limits : Tr^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIffIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQ},R
  property maxFramebufferStorageBits : TQ,R
  property linearTextureArrayAlignmentBytes : TQ,R
  property linearTextureArrayAlignmentSlice : TQ,R
  property maxTileBuffers : TQ,R
  property maxTileTextures : TQ,R
  property maxTileSamplers : TQ,R
  property maxTileInlineDataSize : TQ,R
  property minTilePixels : TQ,R
  property maxColorAttachments : TQ,R
  property maxVertexAttributes : TQ,R
  property maxVertexBuffers : TQ,R
  property maxVertexTextures : TQ,R
  property maxVertexSamplers : TQ,R
  property maxVertexInlineDataSize : TQ,R
  property maxInterpolants : TQ,R
  property maxFragmentBuffers : TQ,R
  property maxFragmentTextures : TQ,R
  property maxFragmentSamplers : TQ,R
  property maxFragmentInlineDataSize : TQ,R
  property maxComputeBuffers : TQ,R
  property maxComputeTextures : TQ,R
  property maxComputeSamplers : TQ,R
  property maxComputeInlineDataSize : TQ,R
  property maxComputeLocalMemorySizes : TQ,R
  property maxTotalComputeThreadsPerThreadgroup : TQ,R
  property maxComputeThreadgroupMemory : TQ,R
  property maxLineWidth : Tf,R
  property maxPointSize : Tf,R
  property maxVisibilityQueryOffset : TQ,R
  property minConstantBufferAlignmentBytes : TQ,R
  property minBufferNoCopyAlignmentBytes : TQ,R
  property maxTextureWidth1D : TQ,R
  property maxTextureWidth2D : TQ,R
  property maxTextureHeight2D : TQ,R
  property maxTextureWidth3D : TQ,R
  property maxTextureHeight3D : TQ,R
  property maxTextureDepth3D : TQ,R
  property maxTextureDimensionCube : TQ,R
  property maxTextureLayers : TQ,R
  property linearTextureAlignmentBytes : TQ,R
  property iosurfaceTextureAlignmentBytes : TQ,R
  property iosurfaceReadOnlyTextureAlignmentBytes : TQ,R
  property deviceLinearTextureAlignmentBytes : TQ,R
  property deviceLinearReadOnlyTextureAlignmentBytes : TQ,R
  property maxFunctionConstantIndices : TQ,R
  property maxComputeThreadgroupMemoryAlignmentBytes : TQ,R
  property maxInterpolatedComponents : TQ,R
  property maxTessellationFactor : TQ,R
  property maxIndirectBuffers : TQ,R
  property maxIndirectTextures : TQ,R
  property maxIndirectSamplers : TQ,R
  property maxIndirectSamplersPerDevice : TQ,R
  property maxFenceInstances : TQ,R
  property maxViewportCount : TQ,R
  property maxCustomSamplePositions : TQ,R
  property maxVertexAmplificationFactor : TQ,R
  property maxVertexAmplificationCount : TQ,R
  property maxTextureBufferWidth : TQ,R
  property maxComputeAttributes : TQ,R
  property maxIOCommandsInFlight : TQ,R
  property maxPredicatedNestingDepth : TQ,R
  property maxAccelerationStructureLevels : TQ,R
  property maxConstantBufferArguments : TQ,R
  property acceleratorPort : TI,R
  property supportPriorityBand : Tc,R
  property sharedMemorySize : TQ,R
  property dedicatedMemorySize : TQ,R
  property currentCommandQueueCount : TQ,R
  property commandQueueLimit : TQ,R
  property indirectArgumentBufferCapabilities : T{IndirectArgumentBufferCapabilities=b1b1b1b29},R
  property quadDataSharingSupported : Tc,?,R,GisQuadDataSharingSupported
  property sparseTexturesSupport : TQ,?,R
  property float32FilteringSupported : Tc,R,GisFloat32FilteringSupported
  property msaa32bSupported : Tc,R,GisMsaa32bSupported
  property RTZRoundingSupported : Tc,R,GisRTZRoundingSupported
  property defaultTextureWriteRoundingMode : Tq,R
  property AnisoSampleFixSupported : Tc,R,GisAnisoSampleFixSupported
  property FixedLinePointFillDepthGradientSupported : Tc,R,GisFixedLinePointFillDepthGradientSupported
  property samplerReductionModeSupport : TQ,R
  property largeMRTSupported : Tc,R,GisLargeMRTSupported
  property maxRasterizationRateLayerCount : TQ,R
  property RGB10A2GammaSupported : Tc,?,R,GisRGB10A2GammaSupported
  property CustomBorderColorSupported : Tc,?,R,GisCustomBorderColorSupported
  property ClampToHalfBorderSupported : Tc,?,R,GisClampToHalfBorderSupported
  property placementHeapSupported : Tc,R,GisPlacementHeapSupported
  property GPUBVHBuilder : T@"MTLGPUBVHBuilder",R
  property requiresRaytracingEmulation : Tc,R
  property latestSupportedGenericBVHVersion : TQ,R
  property pluginData : T@"NSDictionary",C,N
  property requiresMeshShaderEmulation : Tc,R
  property currentPerformanceState : Tq,R,N
  property maxConcurrentExecutingCompilationTasks : TQ,R
  property maxAccelerationStructureTraversalDepth : TQ,R
  property requiresBFloat16Emulation : Tc,R

## MTLHeap
  required_instance (21):
      - type  : q16@0:8  imp=0x7ffb0455fb78
      - resourceOptions  : Q16@0:8  imp=0x7ffb0455fb84
      - cpuCacheMode  : Q16@0:8  imp=0x7ffb0455fb90
      - currentAllocatedSize  : Q16@0:8  imp=0x7ffb0455fb9c
      - device  : @16@0:8  imp=0x7ffb0455fba8
      - hazardTrackingMode  : Q16@0:8  imp=0x7ffb0455fbb4
      - label  : @16@0:8  imp=0x7ffb0455fbc0
      - maxAvailableSizeWithAlignment:  : Q24@0:8Q16  imp=0x7ffb0455fbcc
      - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455fbd8
      - newAccelerationStructureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ffb0455fbe4
      - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ffb0455fbf0
      - newAccelerationStructureWithSize:offset:  : @32@0:8Q16Q24  imp=0x7ffb0455fbfc
      - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb0455fc08
      - newBufferWithLength:options:offset:  : @40@0:8Q16Q24Q32  imp=0x7ffb0455fc14
      - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb0455fc20
      - newTextureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ffb0455fc2c
      - setLabel:  : v24@0:8@16  imp=0x7ffb0455fc38
      - setPurgeableState:  : Q24@0:8Q16  imp=0x7ffb0455fc44
      - size  : Q16@0:8  imp=0x7ffb0455fc50
      - storageMode  : Q16@0:8  imp=0x7ffb0455fc5c
      - usedSize  : Q16@0:8  imp=0x7ffb0455fc68
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property storageMode : TQ,R
  property cpuCacheMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property size : TQ,R
  property usedSize : TQ,R
  property currentAllocatedSize : TQ,R
  property type : Tq,R

## MTLHeapSPI
  required_instance (5):
      - formattedDescription:  : @24@0:8Q16  imp=0x7ffb0455fc80
      - memoryPoolId  : Q16@0:8  imp=0x7ffb0455fc8c
      - newAccelerationStructureWithSize:offset:resourceIndex:  : @40@0:8Q16Q24Q32  imp=0x7ffb0455fc98
      - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb0455fca4
      - unfilteredResourceOptions  : Q16@0:8  imp=0x7ffb0455fcb0
  optional_instance (4):
      - detachBacking  : c16@0:8  imp=0x7ffb04561c18
      - gpuAddress  : Q16@0:8  imp=0x7ffb04561c24
      - protectionOptions  : Q16@0:8  imp=0x7ffb04561c30
      - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ffb04561c3c
  property unfilteredResourceOptions : TQ,R
  property gpuAddress : TQ,?,R,N
  property protectionOptions : TQ,?,R,N
  property memoryPoolId : TQ,R,N

## MTLIndirectArgumentEncoder
  required_instance (15):
      - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0455fcc8
      - alignment  : Q16@0:8  imp=0x7ffb0455fcd4
      - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ffb0455fce0
      - device  : @16@0:8  imp=0x7ffb0455fcec
      - encodedLength  : Q16@0:8  imp=0x7ffb0455fcf8
      - label  : @16@0:8  imp=0x7ffb0455fd04
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0455fd10
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0455fd1c
      - setLabel:  : v24@0:8@16  imp=0x7ffb0455fd28
      - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0455fd34
      - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0455fd40
      - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0455fd4c
      - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0455fd58
      - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0455fd64
      - setIndirectArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ffb0455fd70
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property encodedLength : TQ,R
  property alignment : TQ,R

## MTLIndirectArgumentEncoderSPI
  required_instance (1):
      - layout  : @16@0:8  imp=0x7ffb0455fd88
  property layout : T@"_MTLIndirectArgumentBufferLayout",R,N

## MTLIndirectCommandBuffer
  required_instance (5):
      - resetWithRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb0455fda0
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb0455fdac
      - indirectComputeCommandAtIndex:  : @24@0:8Q16  imp=0x7ffb0455fdb8
      - indirectRenderCommandAtIndex:  : @24@0:8Q16  imp=0x7ffb0455fdc4
      - size  : Q16@0:8  imp=0x7ffb0455fdd0
  property size : TQ,R
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLIndirectCommandBufferSPI
  required_instance (4):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb0455fde8
      - getHeader:headerSize:  : v32@0:8^^v16^Q24  imp=0x7ffb0455fdf4
      - gpuHandle  : Q16@0:8  imp=0x7ffb0455fe00
      - storageMode  : Q16@0:8  imp=0x7ffb0455fe0c
  optional_instance (2):
      - gpuAddress  : Q16@0:8  imp=0x7ffb04561c50
      - resourceIndex  : Q16@0:8  imp=0x7ffb04561c5c
  property uniqueIdentifier : TQ,R
  property storageMode : TQ,R
  property gpuAddress : TQ,?,R,N
  property resourceIndex : TQ,?,R,N
  property gpuHandle : TQ,R

## MTLIndirectComputeCommand
  required_instance (11):
      - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0455fe20
      - clearBarrier  : v16@0:8  imp=0x7ffb0455fe2c
      - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb0455fe38
      - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb0455fe44
      - reset  : v16@0:8  imp=0x7ffb0455fe50
      - setBarrier  : v16@0:8  imp=0x7ffb0455fe5c
      - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb0455fe68
      - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb0455fe74
      - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0455fe80
      - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb0455fe8c
      - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0455fe98

## MTLIndirectComputeCommandEncoder
  required_instance (1):
      - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ffb0455feb0

## MTLIndirectComputeCommandEncoderSPI
  required_instance (1):
      - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ffb0455fec8

## MTLIndirectComputeCommandSPI
  required_instance (12):
      - dispatchThreadgroupsArguments  : @16@0:8  imp=0x7ffb0455fee0
      - dispatchThreadsArguments  : @16@0:8  imp=0x7ffb0455feec
      - getCommandType  : Q16@0:8  imp=0x7ffb0455fef8
      - getImageBlockSize  : @16@0:8  imp=0x7ffb0455ff04
      - getKernelAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb0455ff10
      - getKernelBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb0455ff1c
      - getKernelBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb0455ff28
      - getOptimizedStatus  : Q16@0:8  imp=0x7ffb0455ff34
      - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb0455ff40
      - getStageInRegion  : {?={?=QQQ}{?=QQQ}}16@0:8  imp=0x7ffb0455ff4c
      - getThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ffb0455ff58
      - hasBarrier  : c16@0:8  imp=0x7ffb0455ff64

## MTLIndirectRenderCommand
  required_instance (16):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0455ff78
      - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0455ff84
      - clearBarrier  : v16@0:8  imp=0x7ffb0455ff90
      - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ffb0455ff9c
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb0455ffa8
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb0455ffb4
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb0455ffc0
      - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v96@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88  imp=0x7ffb0455ffcc
      - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb0455ffd8
      - reset  : v16@0:8  imp=0x7ffb0455ffe4
      - setBarrier  : v16@0:8  imp=0x7ffb0455fff0
      - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0455fffc
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb04560008
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb04560014
      - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb04560020
      - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0456002c

## MTLIndirectRenderCommandEncoder
  required_instance (1):
      - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ffb04560040

## MTLIndirectRenderCommandEncoderSPI
  required_instance (1):
      - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ffb04560058

## MTLIndirectRenderCommandSPI
  required_instance (25):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb04560070
      - clearBarrier  : v16@0:8  imp=0x7ffb0456007c
      - drawArguments  : @16@0:8  imp=0x7ffb04560088
      - drawIndexedArguments  : @16@0:8  imp=0x7ffb04560094
      - drawIndexedPatchesArguments  : @16@0:8  imp=0x7ffb045600a0
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb045600ac
      - drawMeshThreadgroupsArguments  : @16@0:8  imp=0x7ffb045600b8
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb045600c4
      - drawMeshThreadsArguments  : @16@0:8  imp=0x7ffb045600d0
      - drawPatchesArguments  : @16@0:8  imp=0x7ffb045600dc
      - getCommandType  : Q16@0:8  imp=0x7ffb045600e8
      - getFragmentBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb045600f4
      - getFragmentBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb04560100
      - getMeshBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb0456010c
      - getObjectBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb04560118
      - getObjectThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ffb04560124
      - getOptimizedStatus  : Q16@0:8  imp=0x7ffb04560130
      - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb0456013c
      - getTessellationFactorArguments  : @16@0:8  imp=0x7ffb04560148
      - getVertexAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb04560154
      - getVertexBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb04560160
      - getVertexBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb0456016c
      - hasBarrier  : c16@0:8  imp=0x7ffb04560178
      - setBarrier  : v16@0:8  imp=0x7ffb04560184
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb04560190

## MTLParallelRenderCommandEncoder
  required_instance (7):
      - renderCommandEncoder  : @16@0:8  imp=0x7ffb045601a8
      - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb045601b4
      - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb045601c0
      - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb045601cc
      - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb045601d8
      - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb045601e4
      - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb045601f0

## MTLParallelRenderCommandEncoderSPI
  required_instance (2):
      - separateCommits  : c16@0:8  imp=0x7ffb04560208
      - setSeparateCommits:  : v20@0:8c16  imp=0x7ffb04560214
  optional_instance (1):
      - sampledRenderCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ffb04561c70
  property separateCommits : Tc

## MTLPerformanceStateAssertion
  required_instance (2):
      - requestedPerformanceState  : q16@0:8  imp=0x7ffb04560228
      - wasPerformanceStateAssertionMaintained  : c16@0:8  imp=0x7ffb04560234
  property requestedPerformanceState : Tq,R
  property wasPerformanceStateAssertionMaintained : Tc,R

## MTLPipelineStateWithProgramAddressTable
  required_instance (1):
      - pipelineBinaries  : @16@0:8  imp=0x7ffb04560248

## MTLRenderCommandEncoder
  required_instance (129):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb04560260
      - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ffb0456026c
      - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04560278
      - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb04560284
      - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ffb04560290
      - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0456029c
      - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ffb045602a8
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb045602b4
      - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ffb045602c0
      - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ffb045602cc
      - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ffb045602d8
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ffb045602e4
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ffb045602f0
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb045602fc
      - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ffb04560308
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb04560314
      - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffb04560320
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb0456032c
      - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ffb04560338
      - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ffb04560344
      - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ffb04560350
      - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ffb0456035c
      - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ffb04560368
      - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb04560374
      - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb04560380
      - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0456038c
      - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb04560398
      - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ffb045603a4
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb045603b0
      - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ffb045603bc
      - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb045603c8
      - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb045603d4
      - setCullMode:  : v24@0:8Q16  imp=0x7ffb045603e0
      - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ffb045603ec
      - setDepthClipMode:  : v24@0:8Q16  imp=0x7ffb045603f8
      - setDepthStencilState:  : v24@0:8@16  imp=0x7ffb04560404
      - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb04560410
      - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb0456041c
      - setFragmentAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb04560428
      - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb04560434
      - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb04560440
      - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0456044c
      - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb04560458
      - setFragmentIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb04560464
      - setFragmentIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04560470
      - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0456047c
      - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb04560488
      - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb04560494
      - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb045604a0
      - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb045604ac
      - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb045604b8
      - setFragmentVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb045604c4
      - setFragmentVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb045604d0
      - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ffb045604dc
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb045604e8
      - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb045604f4
      - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb04560500
      - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb0456050c
      - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb04560518
      - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb04560524
      - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb04560530
      - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0456053c
      - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04560548
      - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb04560554
      - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb04560560
      - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb0456056c
      - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb04560578
      - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb04560584
      - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb04560590
      - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0456059c
      - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb045605a8
      - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb045605b4
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb045605c0
      - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb045605cc
      - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ffb045605d8
      - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ffb045605e4
      - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ffb045605f0
      - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb045605fc
      - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb04560608
      - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ffb04560614
      - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ffb04560620
      - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb0456062c
      - setTileAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb04560638
      - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb04560644
      - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb04560650
      - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0456065c
      - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb04560668
      - setTileIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb04560674
      - setTileIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04560680
      - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0456068c
      - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb04560698
      - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb045606a4
      - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb045606b0
      - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb045606bc
      - setTileVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb045606c8
      - setTileVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb045606d4
      - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ffb045606e0
      - setVertexAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb045606ec
      - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ffb045606f8
      - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb04560704
      - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb04560710
      - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb0456071c
      - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb04560728
      - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb04560734
      - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb04560740
      - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb0456074c
      - setVertexIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb04560758
      - setVertexIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04560764
      - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb04560770
      - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0456077c
      - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb04560788
      - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04560794
      - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb045607a0
      - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb045607ac
      - setVertexVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb045607b8
      - setVertexVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb045607c4
      - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ffb045607d0
      - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ffb045607dc
      - textureBarrier  : v16@0:8  imp=0x7ffb045607e8
      - tileHeight  : Q16@0:8  imp=0x7ffb045607f4
      - tileWidth  : Q16@0:8  imp=0x7ffb04560800
      - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ffb0456080c
      - useHeap:  : v24@0:8@16  imp=0x7ffb04560818
      - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ffb04560824
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb04560830
      - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffb0456083c
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb04560848
      - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb04560854
      - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ffb04560860
  property tileWidth : TQ,R
  property tileHeight : TQ,R

## MTLRenderCommandEncoderSPI
  required_instance (36):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb04560878
      - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04560884
      - addSplitHandler:  : v24@0:8@?16  imp=0x7ffb04560890
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb0456089c
      - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffb045608a8
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb045608b4
      - isMemorylessRender  : c16@0:8  imp=0x7ffb045608c0
      - setDepthClipModeSPI:  : v24@0:8Q16  imp=0x7ffb045608cc
      - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ffb045608d8
      - setLineWidth:  : v20@0:8f16  imp=0x7ffb045608e4
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb045608f0
      - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb045608fc
      - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb04560908
      - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb04560914
      - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb04560920
      - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0456092c
      - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb04560938
      - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb04560944
      - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04560950
      - setMeshVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0456095c
      - setMeshVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04560968
      - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb04560974
      - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb04560980
      - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb0456098c
      - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb04560998
      - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb045609a4
      - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb045609b0
      - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb045609bc
      - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb045609c8
      - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb045609d4
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb045609e0
      - setObjectVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb045609ec
      - setObjectVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb045609f8
      - setVertexAmplificationMode:value:  : v32@0:8Q16Q24  imp=0x7ffb04560a04
      - useResidencySet:  : v24@0:8@16  imp=0x7ffb04560a10
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb04560a1c
  optional_instance (30):
      - setDepthCleared  : v16@0:8  imp=0x7ffb04561c88
      - dispatchThreadsPerTile:inRegion:  : v88@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40  imp=0x7ffb04561c94
      - dispatchThreadsPerTile:inRegion:withRenderTargetArrayIndex:  : v92@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40I88  imp=0x7ffb04561ca0
      - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ffb04561cac
      - setAlphaTestReferenceValue:  : v20@0:8f16  imp=0x7ffb04561cb8
      - setClipPlane:p2:p3:p4:atIndex:  : v40@0:8f16f20f24f28Q32  imp=0x7ffb04561cc4
      - setColorResolveTexture:slice:depthPlane:level:atIndex:  : v56@0:8@16Q24Q32Q40Q48  imp=0x7ffb04561cd0
      - setColorResolveTexture:slice:depthPlane:level:yInvert:atIndex:  : v60@0:8@16Q24Q32Q40c48Q52  imp=0x7ffb04561cdc
      - setCommandDataCorruptModeSPI:  : v24@0:8Q16  imp=0x7ffb04561ce8
      - setDepthResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb04561cf4
      - setDepthResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ffb04561d00
      - setFragmentSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ffb04561d0c
      - setMeshAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb04561d18
      - setMeshIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb04561d24
      - setMeshIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04561d30
      - setObjectAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb04561d3c
      - setObjectIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb04561d48
      - setObjectIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04561d54
      - setPointSize:  : v20@0:8f16  imp=0x7ffb04561d60
      - setPrimitiveRestartEnabled:  : v20@0:8c16  imp=0x7ffb04561d6c
      - setPrimitiveRestartEnabled:index:  : v28@0:8c16Q20  imp=0x7ffb04561d78
      - setProvokingVertexMode:  : v24@0:8Q16  imp=0x7ffb04561d84
      - setStencilCleared  : v16@0:8  imp=0x7ffb04561d90
      - setStencilResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb04561d9c
      - setStencilResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ffb04561da8
      - setTransformFeedbackState:  : v24@0:8Q16  imp=0x7ffb04561db4
      - setTriangleFrontFillMode:backFillMode:  : v32@0:8Q16Q24  imp=0x7ffb04561dc0
      - setVertexSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ffb04561dcc
      - setViewportTransformEnabled:  : v20@0:8c16  imp=0x7ffb04561dd8
      - useResourceGroup:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffb04561de4

## MTLRenderPipelineState
  required_instance (18):
      - maxTotalThreadgroupsPerMeshGrid  : Q16@0:8  imp=0x7ffb04560a30
      - device  : @16@0:8  imp=0x7ffb04560a3c
      - functionHandleWithFunction:stage:  : @32@0:8@16Q24  imp=0x7ffb04560a48
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb04560a54
      - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ffb04560a60
      - imageblockSampleLength  : Q16@0:8  imp=0x7ffb04560a6c
      - label  : @16@0:8  imp=0x7ffb04560a78
      - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ffb04560a84
      - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ffb04560a90
      - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb04560a9c
      - meshThreadExecutionWidth  : Q16@0:8  imp=0x7ffb04560aa8
      - newIntersectionFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ffb04560ab4
      - newRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb04560ac0
      - newVisibleFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ffb04560acc
      - objectThreadExecutionWidth  : Q16@0:8  imp=0x7ffb04560ad8
      - shaderValidation  : q16@0:8  imp=0x7ffb04560ae4
      - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ffb04560af0
      - threadgroupSizeMatchesTileSize  : c16@0:8  imp=0x7ffb04560afc
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property maxTotalThreadsPerThreadgroup : TQ,R
  property threadgroupSizeMatchesTileSize : Tc,R
  property imageblockSampleLength : TQ,R
  property supportIndirectCommandBuffers : Tc,R
  property maxTotalThreadsPerObjectThreadgroup : TQ,R
  property maxTotalThreadsPerMeshThreadgroup : TQ,R
  property objectThreadExecutionWidth : TQ,R
  property meshThreadExecutionWidth : TQ,R
  property maxTotalThreadgroupsPerMeshGrid : TQ,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property shaderValidation : Tq,R,N

## MTLRenderPipelineStateSPI
  required_instance (60):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb04560b10
      - setEmulationMeshMaxVertexCount:  : v24@0:8Q16  imp=0x7ffb04560b1c
      - tileFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb04560b28
      - meshFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb04560b34
      - allocatedSize  : Q16@0:8  imp=0x7ffb04560b40
      - emulationMeshMaxPrimitiveCount  : Q16@0:8  imp=0x7ffb04560b4c
      - emulationMeshMaxVertexCount  : Q16@0:8  imp=0x7ffb04560b58
      - emulationMeshPrefixSum1PSO  : @16@0:8  imp=0x7ffb04560b64
      - emulationMeshPrefixSum2PSO  : @16@0:8  imp=0x7ffb04560b70
      - emulationMeshPrefixSum3PSO  : @16@0:8  imp=0x7ffb04560b7c
      - emulationMeshShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ffb04560b88
      - emulationMeshShaderPSO  : @16@0:8  imp=0x7ffb04560b94
      - emulationMeshSize  : Q16@0:8  imp=0x7ffb04560ba0
      - emulationNoObjectPrefixSumPSO  : @16@0:8  imp=0x7ffb04560bac
      - emulationObjectPrefixSumPSO  : @16@0:8  imp=0x7ffb04560bb8
      - emulationObjectShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ffb04560bc4
      - emulationObjectShaderPSO  : @16@0:8  imp=0x7ffb04560bd0
      - emulationPayloadMemoryLength  : Q16@0:8  imp=0x7ffb04560bdc
      - emulationPrimitiveTopology  : Q16@0:8  imp=0x7ffb04560be8
      - emulationVertexShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ffb04560bf4
      - fragmentDebugInstrumentationData  : @16@0:8  imp=0x7ffb04560c00
      - fragmentFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb04560c0c
      - getFragmentShaderTelemetryID  : I16@0:8  imp=0x7ffb04560c18
      - getVertexShaderTelemetryID  : I16@0:8  imp=0x7ffb04560c24
      - gpuHandle  : Q16@0:8  imp=0x7ffb04560c30
      - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ffb04560c3c
      - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ffb04560c48
      - meshDebugInstrumentationData  : @16@0:8  imp=0x7ffb04560c54
      - meshThreadExecutionWidth  : Q16@0:8  imp=0x7ffb04560c60
      - newFragmentIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb04560c6c
      - newFragmentShaderDebugInfo  : @16@0:8  imp=0x7ffb04560c78
      - newRenderPipelineStateWithAdditionalBinaryFunctions:fragmentAdditionalBinaryFunctions:error:  : @40@0:8@16@24^@32  imp=0x7ffb04560c84
      - newTileIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb04560c90
      - newTileRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb04560c9c
      - newVertexIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb04560ca8
      - newVertexShaderDebugInfo  : @16@0:8  imp=0x7ffb04560cb4
      - newVisibleFunctionTableFromFragmentStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb04560cc0
      - newVisibleFunctionTableFromMeshStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb04560ccc
      - newVisibleFunctionTableFromObjectStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb04560cd8
      - newVisibleFunctionTableFromTileStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb04560ce4
      - newVisibleFunctionTableFromVertexStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb04560cf0
      - objectDebugInstrumentationData  : @16@0:8  imp=0x7ffb04560cfc
      - objectFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb04560d08
      - objectThreadExecutionWidth  : Q16@0:8  imp=0x7ffb04560d14
      - setEmulationMeshMaxPrimitiveCount:  : v24@0:8Q16  imp=0x7ffb04560d20
      - setEmulationMeshShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ffb04560d2c
      - setEmulationMeshShaderPSO:  : v24@0:8@16  imp=0x7ffb04560d38
      - setEmulationMeshSize:  : v24@0:8Q16  imp=0x7ffb04560d44
      - setEmulationObjectShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ffb04560d50
      - setEmulationObjectShaderPSO:  : v24@0:8@16  imp=0x7ffb04560d5c
      - setEmulationPayloadMemoryLength:  : v24@0:8Q16  imp=0x7ffb04560d68
      - setEmulationPrimitiveTopology:  : v24@0:8Q16  imp=0x7ffb04560d74
      - setEmulationVertexShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ffb04560d80
      - setUsesMeshShaderEmulation:  : v20@0:8c16  imp=0x7ffb04560d8c
      - shaderValidationState  : q16@0:8  imp=0x7ffb04560d98
      - textureWriteRoundingMode  : q16@0:8  imp=0x7ffb04560da4
      - tileDebugInstrumentationData  : @16@0:8  imp=0x7ffb04560db0
      - usesMeshShaderEmulation  : c16@0:8  imp=0x7ffb04560dbc
      - vertexDebugInstrumentationData  : @16@0:8  imp=0x7ffb04560dc8
      - vertexFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb04560dd4
  optional_instance (5):
      - explicitVisibilityGroupID  : I16@0:8  imp=0x7ffb04561df8
      - gpuAddress  : Q16@0:8  imp=0x7ffb04561e04
      - newMeshIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb04561e10
      - newObjectIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb04561e1c
      - resourceIndex  : Q16@0:8  imp=0x7ffb04561e28
  property resourceIndex : TQ,?,R,N
  property gpuAddress : TQ,?,R,N
  property textureWriteRoundingMode : Tq,R
  property allocatedSize : TQ,R,N
  property shaderValidationState : Tq,R,N
  property uniqueIdentifier : TQ,R
  property vertexDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property fragmentDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property tileDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property objectDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property meshDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property emulationObjectShaderPSO : T@"<MTLComputePipelineState>",&,N
  property emulationObjectPrefixSumPSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationNoObjectPrefixSumPSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshShaderPSO : T@"<MTLComputePipelineState>",&,N
  property emulationMeshPrefixSum1PSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshPrefixSum2PSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshPrefixSum3PSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshSize : TQ,N
  property emulationMeshMaxVertexCount : TQ,N
  property emulationMeshMaxPrimitiveCount : TQ,N
  property emulationObjectShaderIntermediateBufferSlot : TQ,N
  property emulationMeshShaderIntermediateBufferSlot : TQ,N
  property emulationVertexShaderIntermediateBufferSlot : TQ,N
  property emulationPrimitiveTopology : TQ,N
  property emulationPayloadMemoryLength : TQ,N
  property usesMeshShaderEmulation : Tc,N
  property maxTotalThreadsPerObjectThreadgroup : TQ,R
  property maxTotalThreadsPerMeshThreadgroup : TQ,R
  property objectThreadExecutionWidth : TQ,R
  property meshThreadExecutionWidth : TQ,R
  property explicitVisibilityGroupID : TI,?,R,N
  property gpuHandle : TQ,R

## MTLResource
  required_instance (14):
      - resourceOptions  : Q16@0:8  imp=0x7ffb04560de8
      - allocatedSize  : Q16@0:8  imp=0x7ffb04560df4
      - cpuCacheMode  : Q16@0:8  imp=0x7ffb04560e00
      - device  : @16@0:8  imp=0x7ffb04560e0c
      - hazardTrackingMode  : Q16@0:8  imp=0x7ffb04560e18
      - heap  : @16@0:8  imp=0x7ffb04560e24
      - heapOffset  : Q16@0:8  imp=0x7ffb04560e30
      - isAliasable  : c16@0:8  imp=0x7ffb04560e3c
      - label  : @16@0:8  imp=0x7ffb04560e48
      - makeAliasable  : v16@0:8  imp=0x7ffb04560e54
      - setLabel:  : v24@0:8@16  imp=0x7ffb04560e60
      - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ffb04560e6c
      - setPurgeableState:  : Q24@0:8Q16  imp=0x7ffb04560e78
      - storageMode  : Q16@0:8  imp=0x7ffb04560e84
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property cpuCacheMode : TQ,R
  property storageMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property heap : T@"<MTLHeap>",R
  property heapOffset : TQ,R
  property allocatedSize : TQ,R

## MTLResourceSPI
  required_instance (12):
      - isWriteComplete  : c16@0:8  imp=0x7ffb04560e98
      - allocationID  : Q16@0:8  imp=0x7ffb04560ea4
      - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ffb04560eb0
      - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ffb04560ebc
      - doesAliasResource:  : c24@0:8@16  imp=0x7ffb04560ec8
      - isComplete  : c16@0:8  imp=0x7ffb04560ed4
      - isPurgeable  : c16@0:8  imp=0x7ffb04560ee0
      - protectionOptions  : Q16@0:8  imp=0x7ffb04560eec
      - responsibleProcess  : i16@0:8  imp=0x7ffb04560ef8
      - setResponsibleProcess:  : v20@0:8i16  imp=0x7ffb04560f04
      - unfilteredResourceOptions  : Q16@0:8  imp=0x7ffb04560f10
      - waitUntilComplete  : v16@0:8  imp=0x7ffb04560f1c
  optional_instance (1):
      - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ffb04561e40
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R

## MTLTexture
  required_instance (34):
      - swizzle  : {?=CCCC}16@0:8  imp=0x7ffb04560f30
      - compressionType  : q16@0:8  imp=0x7ffb04560f3c
      - allowGPUOptimizedContents  : c16@0:8  imp=0x7ffb04560f48
      - arrayLength  : Q16@0:8  imp=0x7ffb04560f54
      - buffer  : @16@0:8  imp=0x7ffb04560f60
      - bufferBytesPerRow  : Q16@0:8  imp=0x7ffb04560f6c
      - bufferOffset  : Q16@0:8  imp=0x7ffb04560f78
      - depth  : Q16@0:8  imp=0x7ffb04560f84
      - getBytes:bytesPerRow:bytesPerImage:fromRegion:mipmapLevel:slice:  : v104@0:8^v16Q24Q32{?={?=QQQ}{?=QQQ}}40Q88Q96  imp=0x7ffb04560f90
      - getBytes:bytesPerRow:fromRegion:mipmapLevel:  : v88@0:8^v16Q24{?={?=QQQ}{?=QQQ}}32Q80  imp=0x7ffb04560f9c
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb04560fa8
      - height  : Q16@0:8  imp=0x7ffb04560fb4
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ffb04560fc0
      - iosurfacePlane  : Q16@0:8  imp=0x7ffb04560fcc
      - isFramebufferOnly  : c16@0:8  imp=0x7ffb04560fd8
      - isShareable  : c16@0:8  imp=0x7ffb04560fe4
      - mipmapLevelCount  : Q16@0:8  imp=0x7ffb04560ff0
      - newRemoteTextureViewForDevice:  : @24@0:8@16  imp=0x7ffb04560ffc
      - newSharedTextureHandle  : @16@0:8  imp=0x7ffb04561008
      - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ffb04561014
      - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ffb04561020
      - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ffb0456102c
      - parentRelativeLevel  : Q16@0:8  imp=0x7ffb04561038
      - parentRelativeSlice  : Q16@0:8  imp=0x7ffb04561044
      - parentTexture  : @16@0:8  imp=0x7ffb04561050
      - pixelFormat  : Q16@0:8  imp=0x7ffb0456105c
      - remoteStorageTexture  : @16@0:8  imp=0x7ffb04561068
      - replaceRegion:mipmapLevel:slice:withBytes:bytesPerRow:bytesPerImage:  : v104@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72r^v80Q88Q96  imp=0x7ffb04561074
      - replaceRegion:mipmapLevel:withBytes:bytesPerRow:  : v88@0:8{?={?=QQQ}{?=QQQ}}16Q64r^v72Q80  imp=0x7ffb04561080
      - rootResource  : @16@0:8  imp=0x7ffb0456108c
      - sampleCount  : Q16@0:8  imp=0x7ffb04561098
      - textureType  : Q16@0:8  imp=0x7ffb045610a4
      - usage  : Q16@0:8  imp=0x7ffb045610b0
      - width  : Q16@0:8  imp=0x7ffb045610bc
  optional_instance (3):
      - tailSizeInBytes  : Q16@0:8  imp=0x7ffb04561e58
      - firstMipmapInTail  : Q16@0:8  imp=0x7ffb04561e64
      - isSparse  : c16@0:8  imp=0x7ffb04561e70
  property rootResource : T@"<MTLResource>",R
  property parentTexture : T@"<MTLTexture>",R
  property parentRelativeLevel : TQ,R
  property parentRelativeSlice : TQ,R
  property buffer : T@"<MTLBuffer>",R
  property bufferOffset : TQ,R
  property bufferBytesPerRow : TQ,R
  property iosurface : T^{__IOSurface=},R
  property iosurfacePlane : TQ,R
  property textureType : TQ,R
  property pixelFormat : TQ,R
  property width : TQ,R
  property height : TQ,R
  property depth : TQ,R
  property mipmapLevelCount : TQ,R
  property sampleCount : TQ,R
  property arrayLength : TQ,R
  property usage : TQ,R
  property shareable : Tc,R,GisShareable
  property framebufferOnly : Tc,R,GisFramebufferOnly
  property firstMipmapInTail : TQ,?,R
  property tailSizeInBytes : TQ,?,R
  property isSparse : Tc,?,R
  property allowGPUOptimizedContents : Tc,R
  property compressionType : Tq,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property remoteStorageTexture : T@"<MTLTexture>",R
  property swizzle : T{?=CCCC},R,N

## MTLTextureImplementation
  required_instance (1):
      - formattedDescription:  : @24@0:8Q16  imp=0x7ffb045610d0

## MTLTextureSPI
  required_instance (12):
      - colorSpaceConversionMatrix  : Q16@0:8  imp=0x7ffb045610e8
      - compressionFeedback  : q16@0:8  imp=0x7ffb045610f4
      - compressionFootprint  : Q16@0:8  imp=0x7ffb04561100
      - didModifyData  : v16@0:8  imp=0x7ffb0456110c
      - gpuHandle  : Q16@0:8  imp=0x7ffb04561118
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ffb04561124
      - iosurfacePlane  : Q16@0:8  imp=0x7ffb04561130
      - isCompressed  : c16@0:8  imp=0x7ffb0456113c
      - isDrawable  : c16@0:8  imp=0x7ffb04561148
      - numFaces  : Q16@0:8  imp=0x7ffb04561154
      - rotation  : Q16@0:8  imp=0x7ffb04561160
      - swizzleKey  : I16@0:8  imp=0x7ffb0456116c
  optional_instance (10):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb04561e88
      - canGenerateMipmapLevels  : c16@0:8  imp=0x7ffb04561e94
      - generateMipmapLevel:slice:  : v32@0:8Q16Q24  imp=0x7ffb04561ea0
      - gpuAddress  : Q16@0:8  imp=0x7ffb04561eac
      - newCompressedTextureViewWithPixelFormat:textureType:level:slice:  : @48@0:8Q16Q24Q32Q40  imp=0x7ffb04561eb8
      - newTextureViewWithPixelFormat:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb04561ec4
      - newTextureViewWithPixelFormat:textureType:levels:slices:resourceIndex:  : @72@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48Q64  imp=0x7ffb04561ed0
      - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @76@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64Q68  imp=0x7ffb04561edc
      - resourceIndex  : Q16@0:8  imp=0x7ffb04561ee8
      - sparseSurfaceDefaultValue  : Q16@0:8  imp=0x7ffb04561ef4
  property iosurface : T^{__IOSurface=},R
  property iosurfacePlane : TQ,R
  property rotation : TQ,R
  property isCompressed : Tc,R
  property compressionFeedback : Tq,R
  property uniqueIdentifier : TQ,?,R
  property resourceIndex : TQ,?,R,N
  property gpuAddress : TQ,?,R,N
  property swizzleKey : TI,R
  property numFaces : TQ,R
  property isDrawable : Tc,R
  property sparseSurfaceDefaultValue : TQ,?,R
  property compressionFootprint : TQ,R,N
  property colorSpaceConversionMatrix : TQ,R,N
  property gpuHandle : TQ,R

## MTLVisibleFunctionTable
  required_instance (3):
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb04561180
      - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0456118c
      - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04561198
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLVisibleFunctionTableSPI
  required_instance (9):
      - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb045611b0
      - gpuAddress  : Q16@0:8  imp=0x7ffb045611bc
      - gpuHandle  : Q16@0:8  imp=0x7ffb045611c8
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb045611d4
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb045611e0
      - setValue:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb045611ec
      - setValue:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ffb045611f8
      - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb04561204
      - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb04561210
  optional_instance (6):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb04561f08
      - globalBuffer  : @16@0:8  imp=0x7ffb04561f14
      - globalBufferOffset  : Q16@0:8  imp=0x7ffb04561f20
      - resourceIndex  : Q16@0:8  imp=0x7ffb04561f2c
      - setGlobalBuffer:  : v24@0:8@16  imp=0x7ffb04561f38
      - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ffb04561f44
  property resourceIndex : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property globalBuffer : T@"<MTLBuffer>",?,&,N
  property globalBufferOffset : TQ,?,N
  property gpuHandle : TQ,R
  property gpuAddress : TQ,R,N

## NSObject
  required_instance (19):
      - release  : Vv16@0:8  imp=0x7ffb04561228
      - isProxy  : c16@0:8  imp=0x7ffb04561234
      - autorelease  : @16@0:8  imp=0x7ffb04561240
      - class  : #16@0:8  imp=0x7ffb0456124c
      - conformsToProtocol:  : c24@0:8@16  imp=0x7ffb04561258
      - description  : @16@0:8  imp=0x7ffb04561264
      - hash  : Q16@0:8  imp=0x7ffb04561270
      - isEqual:  : c24@0:8@16  imp=0x7ffb0456127c
      - isKindOfClass:  : c24@0:8#16  imp=0x7ffb04561288
      - isMemberOfClass:  : c24@0:8#16  imp=0x7ffb04561294
      - performSelector:  : @24@0:8:16  imp=0x7ffb045612a0
      - performSelector:withObject:  : @32@0:8:16@24  imp=0x7ffb045612ac
      - performSelector:withObject:withObject:  : @40@0:8:16@24@32  imp=0x7ffb045612b8
      - respondsToSelector:  : c24@0:8:16  imp=0x7ffb045612c4
      - retain  : @16@0:8  imp=0x7ffb045612d0
      - retainCount  : Q16@0:8  imp=0x7ffb045612dc
      - self  : @16@0:8  imp=0x7ffb045612e8
      - superclass  : #16@0:8  imp=0x7ffb045612f4
      - zone  : ^{_NSZone=}16@0:8  imp=0x7ffb04561300
  optional_instance (1):
      - debugDescription  : @16@0:8  imp=0x7ffb04561f58
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
