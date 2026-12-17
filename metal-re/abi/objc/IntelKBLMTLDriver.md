# ObjC ABI: /System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/MacOS/AppleIntelKBLGraphicsMTLDriver

- image base: 0x7ffb00078000
- rebase pointers: <sharedRegionStart base=0x7ff800000000>
- classes: 36 (undecodable class pointers: 0)
- methods: 2319 (undecodable entries: 0)
- protocols: 58 (undecodable: 0)
- ivars: 351 (undecodable: 0)
- properties: 1305
- categories: 0

## IGGPURawCounterSource : _GPURawCounterSource

- address: 0x7ffb431a2b10  ro: 0x7ffb40091570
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
    - dealloc  : v16@0:8  imp=0x7ffb0011efbe
    - .cxx_destruct  : v16@0:8  imp=0x7ffb0011f041
    - setEnabled:  : c20@0:8c16  imp=0x7ffb0011e1cc
    - .cxx_construct  : @16@0:8  imp=0x7ffb0011f079
    - isEnabled  : c16@0:8  imp=0x7ffb0011dcdb
    - availableCounters  : @16@0:8  imp=0x7ffb0011e0a2
    - availableTriggers  : @16@0:8  imp=0x7ffb0011dd14
    - drainRingBufferAtIndex:dataSize:  : I24@0:8I16I20  imp=0x7ffb0011e9e6
    - initWithSourceGroup:name:  : @32@0:8@16@24  imp=0x7ffb0011d81e
    - pollCountersAtBufferIndex:withBlock:  : c28@0:8I16@?20  imp=0x7ffb0011ee4e
    - postProcessRawDataWithRingBufferSource:sourceSize:sourceRead:sourceWrite:output:outputSize:outputRead:outputWrite:isLast:  : c84@0:8*16Q24^Q32Q40*48Q56Q64^Q72c80  imp=0x7ffb0011ecf7
    - postProcessRawDataWithSource:sourceSize:sourceRead:output:outputSize:outputWritten:isLast:  : c68@0:8*16Q24^Q32*40Q48^Q56c64  imp=0x7ffb0011ec62
    - requestCounters:firstErrorIndex:  : c32@0:8@16^Q24  imp=0x7ffb0011e372
    - requestTriggers:firstErrorIndex:  : c32@0:8@16^Q24  imp=0x7ffb0011dd5e
    - resetRawDataPostProcessor  : v16@0:8  imp=0x7ffb0011ea40
    - ringBufferInfoAtIndex:base:size:dataOffset:dataSize:  : c52@0:8I16^*20^I28^I36^I44  imp=0x7ffb0011e93b
    - ringBufferNum  : I16@0:8  imp=0x7ffb0011e8e7
    - selectedCounters  : @16@0:8  imp=0x7ffb0011e0c7
    - selectedTriggers  : @16@0:8  imp=0x7ffb0011dd39
    - processRawData:output:count:  : v40@0:8*16*24Q32  imp=0x7ffb0011ea46
    - processRawVolatileData:output:count:  : v40@0:8*16^Q24Q32  imp=0x7ffb0011eb54
    - setMetricsInfo:metricNames:mdapi:  : v40@0:8@16@24^{IGMDAPIMetal=^^?I{MDAPIGfxCapsRec=IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII}^{IGTelemetryGPU}^{_WA_TABLE}^{MDAPIConfigRegs}^{MDAPIConfigRegs}^v[64*][64*]^{IGTelemetryMetal}}32  imp=0x7ffb0011d9ce

## IGGPURawCounterSourceGroup : _GPURawCounterSourceGroup

- address: 0x7ffb431a2b60  ro: 0x7ffb400917c8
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
    - dealloc  : v16@0:8  imp=0x7ffb00120644
    - init  : @16@0:8  imp=0x7ffb00120622
    - options  : @16@0:8  imp=0x7ffb0011f09b
    - initWithAcceleratorPort:  : @20@0:8I16  imp=0x7ffb0011f4dd
    - sampleMarker  : Q16@0:8  imp=0x7ffb0011f0af
    - startSampling  : c16@0:8  imp=0x7ffb0011f45c
    - stopSampling  : c16@0:8  imp=0x7ffb0011f48d
    - getEnabledCounterSource  : @16@0:8  imp=0x7ffb0011f4bb
    - getOaBufferCount  : I16@0:8  imp=0x7ffb0011f44c
    - initOa:oaBufferAddress:  : c32@0:8^I16^*24  imp=0x7ffb0011f122
    - oaEnabled  : c16@0:8  imp=0x7ffb0011f43b
    - pollBuffer:  : ^Q24@0:8^I16  imp=0x7ffb0011f24e
    - setEnabledCounterSource:  : v24@0:8@16  imp=0x7ffb0011f4cc
    - setOaTimerState:  : i20@0:8c16  imp=0x7ffb0011f0c0

## MPSIGCNNConvolution : MPSExternalCNNUnary

- address: 0x7ffb431a2890  ro: 0x7ffb4008d570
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
    - dealloc  : v16@0:8  imp=0x7ffb000dfb29
    - maxBatchSize  : Q16@0:8  imp=0x7ffb000e144a
    - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:sourceTextures:sourceInfo:destinationTextures:destinationInfo:predicationBuffer:predicationOffset:  : Q96@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}72@80Q88  imp=0x7ffb000e1330
    - encodeToCommandBuffer:computeCommandEncoder:options:sourceTexture:sourceInfo:destinationTexture:destinationInfo:  : Q72@0:8@16@24Q32@40r^{?=QQ{?=qqq}{?=qqq}QQ}48@56r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}64  imp=0x7ffb000e125a
    - exportWeightsAndBiasesWithCommandBuffer:encoder:weights:weightsDataType:biases:predicationBuffer:predicationOffset:  : v68@0:8@16@24@32I40@44@52Q60  imp=0x7ffb000e166e
    - reloadWeightsAndBiases:  : v24@0:8^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}16  imp=0x7ffb000e1455
    - reloadWeightsAndBiasesWithCommandBuffer:encoder:weights:weightsDataType:biases:predicationBuffer:predicationOffset:  : v68@0:8@16@24@32I40@44@52Q60  imp=0x7ffb000e1587
    - MPSIG_fallbackToDirectConv:activationParameterA:activationParameterB:prec:  : Q40@0:8i16^f20f28Q32  imp=0x7ffb000dfc4a
    - getTensorShape:  : Q24@0:8@16  imp=0x7ffb000de40a
    - MPSIG_recheckAndSetKernels:sourceTexture:sourceInfo:destinationTexture:destinationInfo:prec:batchSize:  : Q68@0:8Q16@24r^{?=QQ{?=qqq}{?=qqq}QQ}32@40r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}48Q56i64  imp=0x7ffb000dfd38
    - canSupport  : c16@0:8  imp=0x7ffb000de3f0
    - getFusedWinogradBasedFuncType:dstTex:sourceInfo:destinationInfo:inFC:outFC:prec:  : i72@0:8@16@24r^{?=QQ{?=qqq}{?=qqq}QQ}32r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}40Q48Q56Q64  imp=0x7ffb000df3b6
    - getGEMMBasedFuncType:dstTex:inFC:outFC:prec:  : i56@0:8@16@24Q32Q40Q48  imp=0x7ffb000def72
    - getSepWinogradBasedFuncType:dstTex:destinationInfo:inFC:outFC:prec:  : i64@0:8@16@24r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}32Q40Q48Q56  imp=0x7ffb000df12a
    - initMPSPluginIntelCNNConvolution:  : c24@0:8r^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}16  imp=0x7ffb000df75c
    - initPluginWithDevice:Descriptor:dataSource:  : @40@0:8@16@24r^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}32  imp=0x7ffb000e0c90
    - isSimpleActivation:  : c128@0:8{ConvParams=IIIIIIIIIII^^f^{MPSCNNBatchNormParamsForInference}BBBBBBBBBBBBBi^ff}16  imp=0x7ffb000de3fb
    - releaseFusedWinogradMem:  : v24@0:8^{cnnFusedWinogradKernelInfo=ii^{CHAL_DECODED_BINARY_INFO}{?=QQQ}{?=QQQ}@@@}16  imp=0x7ffb000df732
    - releaseGEMMConvMem:  : v24@0:8^{cnnGEMMKernelInfo=@@@@i^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}{?=QQQ}{?=QQQ}{?=QQQ}{?=QQQ}{?=QQQ}{?=QQQ}Qiff}16  imp=0x7ffb000df5d4
    - releaseMBR1x1KernelInfo  : v16@0:8  imp=0x7ffb000df6a3
    - releaseMBR1x1Mem:  : v24@0:8^{cnnMBR1x1KernelInfo=^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}@IIIIIIIffI}16  imp=0x7ffb000df6fd
    - releaseSepWinogradMem:  : v24@0:8^{cnnSepWinogradKernelInfo=iiii^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}{?=QQQ}{?=QQQ}{?=QQQ}{?=QQQ}{?=QQQ}{?=QQQ}@@@@@}16  imp=0x7ffb000df63d
    - setInitParams_MBR1x1  : c16@0:8  imp=0x7ffb000deee7
    - setInitParams_fusedwinograd:outFC:  : c32@0:8Q16Q24  imp=0x7ffb000ded1d
    - setInitParams_gemm:inFC:outFC:  : c56@0:8{gemmConvTexInfo=QQQ}16Q40Q48  imp=0x7ffb000de450
    - setInitParams_sepwinograd:outFC:  : c32@0:8Q16Q24  imp=0x7ffb000dea3b

## MPSIGCNNConvolutionGradient : MPSExternalCNNBinary

- address: 0x7ffb431a2ac0  ro: 0x7ffb40091338
- instance size: 336  ivar start: 24  flags: 0x0
  ivar igDevice : @"<MTLDevice>" @ 24 (size 8)
  ivar kernelInfo : {convGradKernelInfo="conv_grad_naive"@"<MTLComputePipelineState>""conv_grad_opt"@"<MTLComputePipelineState>""conv_grad_opt_spatial"@"<MTLComputePipelineState>""conv_grad_opt_spatial_clamp_to_zero"@"<MTLComputePipelineState>""conv_grad_weights_naive"@"<MTLComputePipelineState>""conv_grad_weights_opt"@"<MTLComputePipelineState>""optimized"@"<MTLComputePipelineState>""conv_naive"@"<MTLComputePipelineState>""conv_accumulator"@"<MTLComputePipelineState>""conv_fp32_b2_opt"@"<MTLComputePipelineState>""conv_fp32_opt"@"<MTLComputePipelineState>""conv_fp16_opt"@"<MTLComputePipelineState>""weights"@"<MTLBuffer>""weightsTex"@"<MTLTexture>""bfloatInfo"^{cnnBfloatKernelInfo}"optimizedParams"{optimizedConvKernelParams="outBlockWidth"I"outBlockHeight"I"prefetch"I"input_block_array_size"I"input_block_width"I"useOptimizedKernel"B"outBatchBlockWidth"I"outBatchBlockHeight"I"useAccBatchKernel"B}"gemmInfo"^{cnnGEMMKernelInfo}"sepWinogradInfo"^{cnnSepWinogradKernelInfo}"fusedWinogradInfo"^{cnnFusedWinogradKernelInfo}"MBR1x1Info"^{cnnMBR1x1KernelInfo}} @ 32 (size 192)
  ivar cp : {ConvParams="kernelWidth"I"kernelHeight"I"inputFeatureChannels"I"outputFeatureChannels"I"groups"I"strideX"I"strideY"I"dilationRateX"I"dilationRateY"I"inputWeightsDataType"I"weightsQuantizationType"I"rangesForUInt8Kernel"^"lookupTableForUInt8Kernel"^f"batchNormalizationParameters"^{MPSCNNBatchNormParamsForInference}"depthwiseConvolution"B"isFullyConnected"B"convGradient"B"canUseOptimizedKernel"B"canUseOptimizedFCKernel"B"canUseAccBasedConvKernel"B"canUseMBR1x1ConvKernel"B"canUseGEMMBasedConvKernel"B"canUseFusedWinogradBasedConvKernel"B"canUseSepWinogradBasedConvKernel"B"useBias"B"useActivation"B"clampToZero"B"neuronType"i"activationParameterA"^f"activationParameterB"f} @ 224 (size 112)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ffb0011d404
    - maxBatchSize  : Q16@0:8  imp=0x7ffb0011d477
    - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:primaryTextures:primaryInfo:secondaryTextures:secondaryInfo:destinationTextures:destinationInfo:predicationBuffer:predicationOffset:  : Q112@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQ{?=qqq}{?=qqq}QQ}72@80r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}88@96Q104  imp=0x7ffb0011cb34
    - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:primaryTextures:primaryInfo:secondaryTextures:secondaryInfo:weightsGradient:biasesGradient:accumulate:predicationBuffer:predicationOffset:  : Q116@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQ{?=qqq}{?=qqq}QQ}72@80@88c96@100Q108  imp=0x7ffb0011cd30
    - reloadWeights:  : v24@0:8^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}16  imp=0x7ffb0011b2bf
    - reloadWeightsWithCommandBuffer:encoder:weights:weightsDataType:predicationBuffer:predicationOffset:  : v60@0:8@16@24@32I40@44Q52  imp=0x7ffb0011c859
    - encodeToCommandBuffer:computeCommandEncoder:options:pluginOptions:primaryTexture:primaryInfo:secondaryTexture:secondaryInfo:destinationTexture:destinationInfo:  : Q96@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQ{?=qqq}{?=qqq}QQ}72@80r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}88  imp=0x7ffb0011cb2c
    - initMPSIntelCNNConvolutionGradient:  : c24@0:8r^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}16  imp=0x7ffb0011cebd
    - initWithDevice:Descriptor:convolutionData:  : @40@0:8@16@24^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}32  imp=0x7ffb0011b091
    - releaseMBR1x1KernelInfo  : v16@0:8  imp=0x7ffb0011d518
    - releaseMBR1x1Mem:  : v24@0:8^{cnnMBR1x1KernelInfo=^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}^{CHAL_DECODED_BINARY_INFO}@IIIIIIIffI}16  imp=0x7ffb0011d572
    - setInitParams_MBR1x1  : c16@0:8  imp=0x7ffb0011d482

## MPSIGCNNPoolingAverage : MPSExternalCNNPoolingAverage

- address: 0x7ffb431a2160  ro: 0x7ffb40080b80
- instance size: 208  ivar start: 24  flags: 0x0
  ivar igDevice : @"<MTLDevice>" @ 24 (size 8)
  ivar kernelInfo : {poolingKernelInfo="kernelType"i"kernelPipelineState"@"<MTLComputePipelineState>""kernelPipelineStateClampToEdge"@"<MTLComputePipelineState>""samplerClampToZero"@"<MTLSamplerState>""samplerClampToEdge"@"<MTLSamplerState>""kernelParams"{poolingParamsForKernels="output_x"Q"output_y"Q"strideX"Q"strideY"Q"kernelW"Q"kernelH"Q"srcTextureWidth"Q"srcTextureHeight"Q"type"i}"bfloatInfo"^{cnnBfloatKernelInfo}} @ 32 (size 120)
  ivar poolingParams : {intel_PoolingParams="kernelWidth"Q"kernelHeight"Q"strideX"Q"strideY"Q"srcTextureWidth"Q"srcTextureHeight"Q"type"i} @ 152 (size 56)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ffb0007dd98
    - initWithDevice:kernelWidth:kernelHeight:strideInPixelsX:strideInPixelsY:  : @56@0:8@16Q24Q32Q40Q48  imp=0x7ffb0007d8a0
    - maxBatchSize  : Q16@0:8  imp=0x7ffb0007dd8d
    - encodeBatchToCommandBuffer:computeCommandEncoder:options:sourceTextures:sourceInfo:destinationTextures:destinationInfo:zeroPadSizeX:zeroPadSizeY:predicationBuffer:predicationOffset:  : Q104@0:8@16@24Q32@40r^{?=QQ{?=qqq}{?=qqq}QQ}48@56r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}64Q72Q80@88Q96  imp=0x7ffb0007db97
    - encodeToCommandBuffer:computeCommandEncoder:options:sourceTexture:sourceInfo:destinationTexture:destinationInfo:zeroPadSizeX:zeroPadSizeY:  : Q88@0:8@16@24Q32@40r^{?=QQ{?=qqq}{?=qqq}QQ}48@56r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}64Q72Q80  imp=0x7ffb0007d988

## MPSIGCNNPoolingMax : MPSExternalCNNUnary

- address: 0x7ffb431a2110  ro: 0x7ffb40080a00
- instance size: 208  ivar start: 24  flags: 0x0
  ivar igDevice : @"<MTLDevice>" @ 24 (size 8)
  ivar kernelInfo : {poolingKernelInfo="kernelType"i"kernelPipelineState"@"<MTLComputePipelineState>""kernelPipelineStateClampToEdge"@"<MTLComputePipelineState>""samplerClampToZero"@"<MTLSamplerState>""samplerClampToEdge"@"<MTLSamplerState>""kernelParams"{poolingParamsForKernels="output_x"Q"output_y"Q"strideX"Q"strideY"Q"kernelW"Q"kernelH"Q"srcTextureWidth"Q"srcTextureHeight"Q"type"i}"bfloatInfo"^{cnnBfloatKernelInfo}} @ 32 (size 120)
  ivar poolingParams : {intel_PoolingParams="kernelWidth"Q"kernelHeight"Q"strideX"Q"strideY"Q"srcTextureWidth"Q"srcTextureHeight"Q"type"i} @ 152 (size 56)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ffb0007d422
    - initWithDevice:kernelWidth:kernelHeight:strideInPixelsX:strideInPixelsY:  : @56@0:8@16Q24Q32Q40Q48  imp=0x7ffb0007ca02
    - maxBatchSize  : Q16@0:8  imp=0x7ffb0007d895
    - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:sourceTextures:sourceInfo:destinationTextures:destinationInfo:predicationBuffer:predicationOffset:  : Q96@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}72@80Q88  imp=0x7ffb0007d515
    - encodeToCommandBuffer:computeCommandEncoder:options:sourceTexture:sourceInfo:destinationTexture:destinationInfo:  : Q72@0:8@16@24Q32@40r^{?=QQ{?=qqq}{?=qqq}QQ}48@56r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}64  imp=0x7ffb0007d20e

## MPSIGMatrixMultiplication : MPSExternalPluginBase

- address: 0x7ffb431a2480  ro: 0x7ffb40084f58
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
    - dealloc  : v16@0:8  imp=0x7ffb000a3adb
    - initWithDevice:transposeLeft:transposeRight:resultRows:resultColumns:interiorColumns:alpha:beta:  : @72@0:8@16c24c28Q32Q40Q48d56d64  imp=0x7ffb000a38eb
    - encodeToCommandBuffer:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:predicationBuffer:predicationOffset:  : Q152@0:8@16@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128@136Q144  imp=0x7ffb000a406a
    - encodeToCommandBuffer:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:predicationBuffer:predicationOffset:transA:transB:  : Q160@0:8@16@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128@136Q144c152c156  imp=0x7ffb000a40e4
    - BindResourcesBlockIO:C:cInfo:  : v40@0:8^@16@24r^{?=QQQI}32  imp=0x7ffb000a499e
    - BindResourcesWithCoeff:A:aInfo:B:bInfo:C:cInfo:  : v72@0:8^@16@24r^{?=QQQI}32@40r^{?=QQQI}48@56r^{?=QQQI}64  imp=0x7ffb000a4150
    - canSupport  : c16@0:8  imp=0x7ffb000a2e8c
    - convertBufferTo2D:encoder:A:aInfo:B:bInfo:C:cInfo:  : c80@0:8@16^@24@32r^{?=QQQI}40@48r^{?=QQQI}56@64r^{?=QQQI}72  imp=0x7ffb000a447b
    - createBlockIOPrivateTexture:inputB:  : c24@0:8I16I20  imp=0x7ffb000a4203
    - encodeToCommandBuffer:encoder:options:batchSize:A:aInfo:B:bInfo:C:cInfo:  : Q96@0:8@16@24Q32Q40@48r^{?=QQQI}56@64r^{?=QQQI}72@80r^{?=QQQI}88  imp=0x7ffb000a3ed2
    - encodeToCommandBuffer:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:  : Q136@0:8@16@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128  imp=0x7ffb000a3fa5
    - encodeToCommandBuffer_Intel:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:predicationBuffer:predicationOffset:transA:transB:  : Q160@0:8@16^@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128@136Q144c152c156  imp=0x7ffb000a3ba4
    - getFuncType:inputB:output:allowReducedPrecision:matrixOffsetA:matrixOffsetB:bufferOffsetA:bufferOffsetB:  : i64@0:8I16I20I24c28Q32Q40Q48Q56  imp=0x7ffb000a2f44
    - getFuncTypeTranspose:inputB:output:allowReducedPrecision:matrixOffsetA:matrixOffsetB:bufferOffsetA:bufferOffsetB:  : i64@0:8I16I20I24c28Q32Q40Q48Q56  imp=0x7ffb000a3566
    - isResetLaunchParameters:dataTypeA:dataTypeB:dataTypeC:resultRows:resultColumns:interiorColumns:alpha:beta:allowReducedPrecision:matrixOffsetA:matrixOffsetB:bufferOffsetA:bufferOffsetB:transA:transB:  : c120@0:8^i16I24I28I32Q36Q44Q52d60d68c76Q80Q88Q96Q104c112c116  imp=0x7ffb000a4a71
    - setGemmLaunchParameters:  : v20@0:8i16  imp=0x7ffb000a4b67
    - setInitParams  : c16@0:8  imp=0x7ffb000a2ea8

## MPSIGMatrixVectorMultiplication : MPSExternalPluginBase

- address: 0x7ffb431a24d0  ro: 0x7ffb400851b0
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
    - dealloc  : v16@0:8  imp=0x7ffb000a55ab
    - encodeToCommandBuffer:encoder:options:batchSize:matrix:matrixStructure:vector:vectorStructure:result:resultStructure:predicationBuffer:predicationOffset:  : Q112@0:8@16@24Q32Q40@48r^{?=QQQI}56@64r^{?=QQI}72@80r^{?=QQI}88@96Q104  imp=0x7ffb000a5822
    - initWithDevice:transpose:rows:columns:alpha:beta:  : @60@0:8@16c24Q28Q36d44d52  imp=0x7ffb000a5427
    - BindResourcesWithCoeff:matrix:matrixStructure:vector:vectorStructure:result:resultStructure:  : v72@0:8@16@24r^{?=QQQI}32@40r^{?=QQI}48@56r^{?=QQI}64  imp=0x7ffb000a5834
    - getFuncType:vectorType:outVectorType:allowReducedPrecision:lda:  : i40@0:8I16I20I24c28Q32  imp=0x7ffb000a5224
    - encodeToCommandBuffer:encoder:options:batchSize:matrix:matrixStructure:vector:vectorStructure:result:resultStructure:  : Q96@0:8@16@24Q32Q40@48r^{?=QQQI}56@64r^{?=QQI}72@80r^{?=QQI}88  imp=0x7ffb000a57e5
    - encodeToCommandBuffer_Intel:encoder:options:batchSize:matrix:matrixStructure:vector:vectorStructure:result:resultStructure:predicationBuffer:predicationOffset:  : Q112@0:8@16@24Q32Q40@48r^{?=QQQI}56@64r^{?=QQI}72@80r^{?=QQI}88@96Q104  imp=0x7ffb000a5638
    - setInitParams  : c16@0:8  imp=0x7ffb000a4cc8

## MTLCounterSampleBufferImpl : NSObject

- address: 0x7ffb431a2c00  ro: 0x7ffb400923a0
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
    - device  : @16@0:8  imp=0x7ffb00134526
    - label  : @16@0:8  imp=0x7ffb0013451c
    - resolveCounterRange:  : @32@0:8{_NSRange=QQ}16  imp=0x7ffb001344bd
    - sampleCount  : Q16@0:8  imp=0x7ffb00134512
    - getIGCounterSampleBuffer:  : v24@0:8^^{MTLIGCounterSampleBuffer}16  imp=0x7ffb001344b0
    - initWithDescriptor:device:buffer:  : @40@0:8@16@24^v32  imp=0x7ffb0013442b

## MTLIGAccelBlitCommandEncoder : MTLIOAccelBlitCommandEncoder

- address: 0x7ffb431a2980  ro: 0x7ffb4008e898
- instance size: 128  ivar start: 120  flags: 0x0
  ivar _pIGBlitEncoder : ^v @ 120 (size 8)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (31):
    - dealloc  : v16@0:8  imp=0x7ffb000e74b2
    - updateTextureMappings:mode:regions:mipLevels:slices:numRegions:  : v64@0:8@16Q24r^{?={?=QQQ}{?=QQQ}}32r^Q40r^Q48Q56  imp=0x7ffb000e8719
    - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb000e7567
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ffb000e798c
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ffb000e7b74
    - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ffb000e8472
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ffb000e7d5d
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ffb000e7f46
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ffb000e75b3
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v144@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112Q136  imp=0x7ffb000e779f
    - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb000e865c
    - endEncoding  : v16@0:8  imp=0x7ffb000e7369
    - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ffb000e82c4
    - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ffb000e8130
    - getTextureAccessCounters:region:mipLevel:slice:resetCounters:countersBuffer:countersBufferOffset:  : v108@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80c88@92Q100  imp=0x7ffb000e88c6
    - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb000e8694
    - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb000e862d
    - resetTextureAccessCounters:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ffb000e88cc
    - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb000e878d
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb000e872b
    - synchronizeResource:  : v24@0:8@16  imp=0x7ffb000e7513
    - updateFence:  : v24@0:8@16  imp=0x7ffb000e86c3
    - updateTextureMapping:mode:indirectBuffer:indirectBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ffb000e8725
    - updateTextureMapping:mode:region:mipLevel:slice:  : v96@0:8@16Q24{?={?=QQQ}{?=QQQ}}32Q80Q88  imp=0x7ffb000e871f
    - waitForFence:  : v24@0:8@16  imp=0x7ffb000e86ee
    - getUserRequestedSampleLocations  : Q16@0:8  imp=0x7ffb000e89a8
    - getEncoderType  : i16@0:8  imp=0x7ffb000e88d2
    - getSampleListHeadTail  : ^{TelemetryEncoderNode=^{TelemetryEncoderNode}II^{TelemetrySampleList}^{TelemetrySampleList}}16@0:8  imp=0x7ffb000e8990
    - getTelemetryPointer  : ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{IntelCommandBuffer}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8  imp=0x7ffb000e88dd
    - initWithCommandBuffer:stateDescriptor:  : @32@0:8@16^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b3})}24  imp=0x7ffb000e713c
    - telemetrySample:syncBefore:sampleNow:  : v32@0:8^v16I24I28  imp=0x7ffb000e88f5

## MTLIGAccelBuffer : MTLIOAccelBuffer

- address: 0x7ffb431a2a70  ro: 0x7ffb40090e38
- instance size: 480  ivar start: 376  flags: 0x0
  ivar cacheId : Q @ 376 (size 8)
  ivar IGResourceId : Q @ 384 (size 8)
  ivar topLevelResourceID : Q @ 392 (size 8)
  ivar hwSurfaceState : {SGfxRenderSurfaceState=""(?=""{?="Overridden381"b6"MediaBoundaryPixelMode"b2"RenderCacheReadWriteMode"b1"SamplerL2BypassModeDisable"b1"VerticalLineStrideOffset"b1"VerticalLineStride"b1"TileMode"b2"SurfaceHorizontalAlignment"b2"SurfaceVerticalAlignment"b2"SurfaceFormat"b9"Astc_Enable"b1"SurfaceArray"b1"SurfaceType"b3"SurfaceQpitch"b15"Reserved395"b4"BaseMipLevel"b5"Reserved397"b1"MemoryObjectControlState_IndexToMocsTables"b6"Reserved399"b1"Width"b14"Reserved401"b2"Height"b14"Reserved403"b2"SurfacePitch"b18"Reserved405"b3"Depth"b11"Overridden407"[1I]"MipCount"b4"SurfaceMinLod"b4"MipTailStartLod"b4"Reserved411"b2"CoherencyType"b1"Reserved413"b3"TiledResourceMode"b2"EwaDisableForCube"b1"YOffset"b3"Reserved417"b1"XOffset"b7"Overridden419"b15"Reserved420"b1"Overridden421"b16"ResourceMinLod"b12"Reserved423"b4"ShaderChannelSelectAlpha"b3"ShaderChannelSelectBlue"b3"ShaderChannelSelectGreen"b3"ShaderChannelSelectRed"b3"Reserved428"b2"MemoryCompressionEnable"b1"MemoryCompressionMode"b1"SurfaceBaseAddress"b64"QuiltWidth"b5"QuiltHeight"b5"Reserved434"b2"Overridden435"b52"Overridden436"[4I]}""{?="CubeFaceEnablePositiveZ"b1"CubeFaceEnableNegativeZ"b1"CubeFaceEnablePositiveY"b1"CubeFaceEnableNegativeY"b1"CubeFaceEnablePositiveX"b1"CubeFaceEnableNegativeX"b1"Overridden445"b26"Overridden446"[15I]}""{?="Reserved449"b6"Overridden450"b26"Overridden451"[15I]}""{?="Overridden454"[4I]"MultisamplePositionPaletteIndex"b3"NumberOfMultisamples"b3"MultisampledSurfaceStorageFormat"b1"RenderTargetViewExtent"b11"MinimumArrayElement"b11"RenderTargetAndSampleUnormRotation"b2"Reserved461"b1"Overridden462"[11I]}""{?="Overridden465"[4I]"Reserved466"b32"Overridden467"[11I]}""{?="Overridden470"[6I]"AuxiliarySurfaceMode"b3"AuxiliarySurfacePitch"b9"Reserved473"b3"Overridden474"b1"AuxiliarySurfaceQpitch"b15"Reserved476"b1"Overridden477"[9I]}""{?="Overridden480"[6I]"YOffsetForUOrUvPlane"b14"Reserved482"b1"Overridden483"b1"XOffsetForUOrUvPlane"b14"Reserved485"b1"SeparateUvPlaneEnable"b1"Overridden487"[3I]"Overridden488"b32"YOffsetForVPlane"b14"Reserved490"b2"XOffsetForVPlane"b14"Reserved492"b2"Overridden493"[4I]}""{?="Overridden496"[10I]"Overridden497"b12"AuxiliarySurfaceBaseAddress"b52"Overridden499"[4I]}""{?="Overridden502"[10I]"Overridden503"b21"AuxiliaryTableIndexForMediaCompressedSurface"b11"Overridden505"b32"Overridden506"[4I]}""{?="Overridden509"[12I]"RedClearColor"b32"GreenClearColor"b32"BlueClearColor"b32"AlphaClearColor"b32}""{?="Overridden516"[12I]"Reserved517"b32"Overridden518"[3I]}""{?="Overridden521"[12I]"HierarchicalDepthClearValue"f"Reserved523"b32"Reserved524"b32"Reserved525"b32})} @ 400 (size 64)
  ivar indirectionIndex : Q @ 464 (size 8)
  ivar _uniqueIdentifier : Q @ 472 (size 8)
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
  instance methods (13):
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb001192d3
    - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb0011905c
    - addDebugMarker:range:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb00119136
    - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ffb0011908b
    - newTiledTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ffb0011910c
    - removeAllDebugMarkers  : v16@0:8  imp=0x7ffb0011913c
    - resourceIndex  : Q16@0:8  imp=0x7ffb001192c2
    - setUniqueIdentifier:  : v24@0:8Q16  imp=0x7ffb001192e4
    - initWithDevice:iosurface:args:argsSize:  : @44@0:8@16^{__IOSurface=}24^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40  imp=0x7ffb00118f01
    - initWithDevice:pointer:length:options:sysMemSize:vidMemSize:args:argsSize:deallocator:  : @84@0:8@16^v24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72@?76  imp=0x7ffb00118aa4
    - initWithDevice:pointer:length:options:sysMemSize:vidMemSize:gpuAddress:args:argsSize:deallocator:  : @92@0:8@16^v24Q32Q40Q48Q56Q64^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}72I80@?84  imp=0x7ffb00118c29
    - initWithHeap:resource:offset:length:  : @48@0:8@16@24Q32Q40  imp=0x7ffb00118db4
    - generateIndirectionIndex:resourceIndex:  : v32@0:8@16Q24  imp=0x7ffb00119142

## MTLIGAccelCommandBuffer : MTLIOAccelCommandBuffer

- address: 0x7ffb431a29d0  ro: 0x7ffb4008f478
- instance size: 864  ivar start: 736  flags: 0x0
  ivar _pIGCommandQueue : @"MTLIGAccelCommandQueue" @ 736 (size 8)
  ivar _pRenderContextState : ^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b3})} @ 744 (size 8)
  ivar _pBlitContextState : ^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b3})} @ 752 (size 8)
  ivar _pComputeContextState : ^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b3})} @ 760 (size 8)
  ivar _pStateHeaps : ^v @ 768 (size 8)
  ivar _encoderCount : I @ 776 (size 4)
  ivar m_pCommitInterruptPatchLocation : ^B @ 784 (size 8)
  ivar m_pTelemetry : ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{IntelCommandBuffer}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v} @ 792 (size 8)
  ivar m_userRequestedSampleLocations : Q @ 800 (size 8)
  ivar m_onMetalCommandBuffer : Q @ 808 (size 8)
  ivar m_pEncoderListHeadTail : ^{TelemetryMtlCmdBufNode=I^{TelemetryEncoderNode}^{TelemetryEncoderNode}} @ 816 (size 8)
  ivar _deviceHeapIndex : i @ 824 (size 4)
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
  instance methods (21):
    - dealloc  : v16@0:8  imp=0x7ffb0010c499
    - blitCommandEncoder  : @16@0:8  imp=0x7ffb0010c977
    - commit  : v16@0:8  imp=0x7ffb0010bd3e
    - computeCommandEncoder  : @16@0:8  imp=0x7ffb0010ca60
    - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ffb0010cad5
    - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0010cb54
    - presentDrawable:  : v24@0:8@16  imp=0x7ffb0010cce8
    - presentDrawable:afterMinimumDuration:  : v32@0:8@16d24  imp=0x7ffb0010ccb9
    - presentDrawable:atTime:  : v32@0:8@16d24  imp=0x7ffb0010cd57
    - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0010c9e9
    - resourceStateCommandEncoder  : @16@0:8  imp=0x7ffb0010d361
    - setStatus:  : v24@0:8Q16  imp=0x7ffb0010cbb1
    - initWithQueue:retainedReferences:synchronousDebugMode:  : @32@0:8@16c24c28  imp=0x7ffb0010baf2
    - postProcessCommandbuffer  : v16@0:8  imp=0x7ffb0010cdc6
    - postProcessSamples:toUserDst:numSamples:  : v40@0:8^{MTLStatSampleRec=^vQ[0Q]}16^Q24Q32  imp=0x7ffb0010ce09
    - addEncoderNodeForTelemetry:  : ^{TelemetryEncoderNode=^{TelemetryEncoderNode}II^{TelemetrySampleList}^{TelemetrySampleList}}24@0:8^v16  imp=0x7ffb0010cc61
    - deleteContextStateDescriptor:  : v24@0:8^^{IGContextStateDescriptor}16  imp=0x7ffb0010c909
    - getTelemetryPointer  : ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{IntelCommandBuffer}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8  imp=0x7ffb0010d395
    - initContextStateDescriptorForEngine:  : ^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b3})}20@0:8i16  imp=0x7ffb0010c5be
    - resizeHwResourcePool:size:  : v24@0:8I16I20  imp=0x7ffb0010cbc5
    - setSampleEncoderLoad:  : v20@0:8I16  imp=0x7ffb0010d369

## MTLIGAccelCommandQueue : MTLIOAccelCommandQueue

- address: 0x7ffb431a2660  ro: 0x7ffb4008b720
- instance size: 808  ivar start: 712  flags: 0x0
  ivar _RenderContextInit : c @ 712 (size 1)
  ivar _BlitContextInit : c @ 713 (size 1)
  ivar _telemetryDisable : I @ 716 (size 4)
  ivar connect : I @ 720 (size 4)
  ivar _pStatsMem : ^{TelemetryStatsMem=QIIQQ{?=QQQQQQQQQ}[4Q]II[16Q][16Q][4{GPUGlobalUsage=QQQQQQQQIIIQQIQ}]} @ 728 (size 8)
  ivar _nVendorStats : I @ 736 (size 4)
  ivar _pVendorStatInfo : ^{StatInfoRec=@@IIIII} @ 744 (size 8)
  ivar _requestedCounters : @"NSArray" @ 752 (size 8)
  ivar _pVST : ^{MTLVendorStatistics=^^?IIIIIIQQQQd^i^{MTLStatReturnGroupRec}I^{TelemetryStatsMem}{IGTimeConverter=qqqqd^{TelemetryStatsMem}}QQQQQQQQQI^{StatInfoRec}II{?=QQQQQQQQQQQ}{IntelReportPerfCount=IIII[36I][32C][8I][8I]}[5Q][608Q][613Q]^{_WA_TABLE}} @ 760 (size 8)
  ivar m_pMDAPI : ^{IGMDAPIMetal=^^?I{MDAPIGfxCapsRec=IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII}^{IGTelemetryGPU}^{_WA_TABLE}^{MDAPIConfigRegs}^{MDAPIConfigRegs}^v[64*][64*]^{IGTelemetryMetal}} @ 768 (size 8)
  ivar m_pTelemetry : ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{IntelCommandBuffer}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v} @ 776 (size 8)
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
    - dealloc  : v16@0:8  imp=0x7ffb000c61bb
    - availableCounters  : @16@0:8  imp=0x7ffb000c62ae
    - availableCountersAndDict  : @16@0:8  imp=0x7ffb000c62c0
    - commandBuffer  : @16@0:8  imp=0x7ffb000c74a3
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ffb000c74de
    - getRequestedCounters  : @16@0:8  imp=0x7ffb000c737e
    - requestCounters:  : i24@0:8@16  imp=0x7ffb000c6fc8
    - subdivideCounterList:  : @24@0:8@16  imp=0x7ffb000c6c5b
    - initWithDevice:maxCommandBufferCount:  : @32@0:8@16Q24  imp=0x7ffb000c738f
    - BlitContextInit  : c16@0:8  imp=0x7ffb000c7632
    - RenderContextInit  : c16@0:8  imp=0x7ffb000c7611
    - addMtlCmdBufNodeForTelemetry:  : ^{TelemetryMtlCmdBufNode=I^{TelemetryEncoderNode}^{TelemetryEncoderNode}}24@0:8^v16  imp=0x7ffb000c5fc1
    - createVST  : ^{MTLVendorStatistics=^^?IIIIIIQQQQd^i^{MTLStatReturnGroupRec}I^{TelemetryStatsMem}{IGTimeConverter=qqqqd^{TelemetryStatsMem}}QQQQQQQQQI^{StatInfoRec}II{?=QQQQQQQQQQQ}{IntelReportPerfCount=IIII[36I][32C][8I][8I]}[5Q][608Q][613Q]^{_WA_TABLE}}16@0:8  imp=0x7ffb000c6a53
    - getOrCreateInterfaceMDAPI  : ^{IGMDAPIMetal=^^?I{MDAPIGfxCapsRec=IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII}^{IGTelemetryGPU}^{_WA_TABLE}^{MDAPIConfigRegs}^{MDAPIConfigRegs}^v[64*][64*]^{IGTelemetryMetal}}16@0:8  imp=0x7ffb000c7516
    - mdlibFreeConfig:  : v24@0:8^{StatInfoRec=@@IIIII}16  imp=0x7ffb000c615f
    - mdlibInitConfig:pStatInfo:  : v28@0:8I16^{StatInfoRec=@@IIIII}20  imp=0x7ffb000c5ff1
    - pTelemetry  : ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{IntelCommandBuffer}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8  imp=0x7ffb000c5fb0
    - pVST  : ^{MTLVendorStatistics=^^?IIIIIIQQQQd^i^{MTLStatReturnGroupRec}I^{TelemetryStatsMem}{IGTimeConverter=qqqqd^{TelemetryStatsMem}}QQQQQQQQQI^{StatInfoRec}II{?=QQQQQQQQQQQ}{IntelReportPerfCount=IIII[36I][32C][8I][8I]}[5Q][608Q][613Q]^{_WA_TABLE}}16@0:8  imp=0x7ffb000c6a42
    - setBlitContextInit:  : v20@0:8c16  imp=0x7ffb000c7643
    - setRenderContextInit:  : v20@0:8c16  imp=0x7ffb000c7622

## MTLIGAccelComputeCommandEncoder : MTLIOAccelComputeCommandEncoder

- address: 0x7ffb431a2930  ro: 0x7ffb4008e280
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
    - dealloc  : v16@0:8  imp=0x7ffb000e476c
    - encodeStartElse  : v16@0:8  imp=0x7ffb000e56ca
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb000e52e7
    - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb000e4ecb
    - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ffb000e5074
    - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb000e4ddd
    - dispatchType  : Q16@0:8  imp=0x7ffb000e54b4
    - encodeEndDoWhile:offset:comparison:referenceValue:  : c44@0:8@16Q24Q32I40  imp=0x7ffb000e560f
    - encodeEndIf  : c16@0:8  imp=0x7ffb000e56df
    - encodeEndWhile  : c16@0:8  imp=0x7ffb000e5672
    - encodeStartDoWhile  : v16@0:8  imp=0x7ffb000e55d7
    - encodeStartIf:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffb000e56aa
    - encodeStartWhile:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffb000e5652
    - endEncoding  : v16@0:8  imp=0x7ffb000e463a
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb000e53f3
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb000e5342
    - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ffb000e551b
    - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ffb000e54cc
    - newKernelDebugInfo  : @16@0:8  imp=0x7ffb000e5233
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb000e5575
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb000e4803
    - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb000e4951
    - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb000e48d2
    - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb000e4a49
    - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb000e4992
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb000e4844
    - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb000e4910
    - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb000e4a87
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb000e47eb
    - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb000e4da8
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000e4b46
    - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb000e4bc4
    - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb000e4bde
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000e4b60
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb000e4dae
    - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb000e4dc3
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000e4ac8
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000e4ae2
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb000e4d8f
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb000e4d11
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000e4d2b
    - updateFence:  : v24@0:8@16  imp=0x7ffb000e5203
    - useHeap:  : v24@0:8@16  imp=0x7ffb000e52cf
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb000e5253
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb000e526e
    - waitForFence:  : v24@0:8@16  imp=0x7ffb000e521b
    - setFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000e4c93
    - setFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000e4cad
    - getUserRequestedSampleLocations  : Q16@0:8  imp=0x7ffb000e57b6
    - encodeEndDoWhile:offset:  : c32@0:8@16Q24  imp=0x7ffb000e55ec
    - encodeStartIf:offset:  : v32@0:8@16Q24  imp=0x7ffb000e568b
    - encodeStartWhile:offset:  : v32@0:8@16Q24  imp=0x7ffb000e5633
    - getCommandEncoder  : ^v16@0:8  imp=0x7ffb000e5063
    - getEncoderType  : i16@0:8  imp=0x7ffb000e56f8
    - getSampleListHeadTail  : ^{TelemetryEncoderNode=^{TelemetryEncoderNode}II^{TelemetrySampleList}^{TelemetrySampleList}}16@0:8  imp=0x7ffb000e57a1
    - getTelemetryPointer  : ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{IntelCommandBuffer}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8  imp=0x7ffb000e5703
    - initWithCommandBuffer:stateDescriptor:isConcurrentDispatch:  : @36@0:8@16^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b3})}24B32  imp=0x7ffb000e43db
    - telemetrySample:syncBefore:sampleNow:  : v32@0:8^v16I24I28  imp=0x7ffb000e5717

## MTLIGAccelCounter : MTLCounterInternal

- address: 0x7ffb431a27f0  ro: 0x7ffb4008cf78
- instance size: 24  ivar start: 24  flags: 0x0
  instance methods (1):
    - initWith:description:  : @32@0:8@16@24  imp=0x7ffb000dd5cb

## MTLIGAccelCounterSet : MTLCounterSetInternal

- address: 0x7ffb431a2840  ro: 0x7ffb4008d030
- instance size: 40  ivar start: 32  flags: 0x0
  ivar _structType : @"NSString" @ 32 (size 8)
  instance methods (2):
    - getCounters  : @16@0:8  imp=0x7ffb000dd6a7
    - initWith:counters:structType:  : @40@0:8@16@24@32  imp=0x7ffb000dd622

## MTLIGAccelDevice : MTLIOAccelDevice

- address: 0x7ffb431a25c0  ro: 0x7ffb4008a860
- instance size: 55584  ivar start: 54368  flags: 0x4
  ivar hwCaps : {_IntelHwCapsInfo="fRevisionID"I"fRevisionID_PCH"I"fDeviceID"I"fDeviceID_PCH"I"fGpuSku"I"fExecutionUnitCount"I"fPixelShaderMinThreads"I"fVertexShaderMaxThreads"I"fHullShaderMaxThreads"I"fDomainShaderMaxThreads"I"fGeometryShaderMaxThreads"I"fPixelShaderMaxThreads"I"fMaxFrequencyInMhz"I"fMinFrequencyInMhz"I"fNumSubSlices"I"fNumSlices"I"fL3CacheSizeInKb"I"fL3BankCount"I"fMaxFillRate"I"fMaxEuPerSubSlice"I"fDisplayTileMode"I"fLLCSizeInBytes"I""{?="fHasEDRAM"b1"fSliceShutdown"b1"fBlitLibEnable"b1"fSurfaceSizeBasedBlitDestinationBypassLLC"b1"fSurfaceSizeBasedColorBufferLLCBypass"b1}} @ 54368 (size 92)
  ivar hwCLCaps : {_IntelHwCLCapsInfo="fTotalThreadCount"I"fNumEusPerSubSlice"I"fThreadsPerSubSlice"I"fMaxWorkGroupSize"I} @ 54460 (size 16)
  ivar waTable : {_WA_TABLE="WaIncreaseDefaultTLBEntries"b1"WaDisSvClkGating"b1"WaDisable_MASF_ClkGating"b1"WaDisable_ISC_ClkGating"b1"WaDisable_VFE_ClkGating"b1"WaDisable_Clipper_ClkGating"b1"WaDisable_VF_ClkGating"b1"WaDisable_GS_ClkGating"b1"WaTempDisableDOPClkGating"b1"WaDisable_RCPH_RCC_RCZ_ClkGating"b1"WaDisable_ECOSKPD_Chicken_Bits"b1""b0"Wa1280Cursor"b1"WaSyncFlush"b1"Wa1stBlt"b1"WaSetupBlt"b1"WaTextImmBlt"b1"WaFlipStatus"b1"WaIIRReadEnable"b1"WaIsrFlipStatusRevert"b1"WaUserToggleIir"b1"WaDisableAsynchMMIOFlip"b1"WaNonPipelinedStateCommandFlush"b1"WaIlkEnableBothDispAndSPR"b1"WaLoadHDCPKeys"b1"WaExtendedWaitForFlush"b1"WaKVMNotificationOnConfigChange"b1"WaBitBashingForILKHDCP"b1"WaBitBashingForILKEDID"b1"WaReadAksvFromDebugRegs"b1"WaDPHDMIBlankOutIssueOnSamePort"b1"WaPruneModeWithIncorrectHsyncOffset"b1"WaEnablePartialDPSFeatures"b1"WaEnableIPLLinkLaneReversal"b1"WaSDVORxTerminationWA"b1"WaStrapStateInvalidforeDPifDisabled"b1"WaIPLPLLandDPLLRecoveryWA"b1"WaDisablePF3BeforePipeDisable"b1"WaeDPPLL162MhzWA"b1"WaEnableVGAAccessThroughIOPort"b1"WaIlkFlipMMIO"b1"WaEnableDPIdlePatternforOnlyx4Lane"b1"WaDisableRgbToYuvCSCInCenteredMode"b1"WaYuvToRgbCSCConversionDisable"b1"WaEnableClockGatingForMiWaitForEvent"b1"WaEnableVDIPerformanceChickenBits"b1"WaSimDisableVblankInterrupt"b1"WaConvertAlphaToXORCursorForxvYCC"b1"WaGTContextSaveIssue"b1"WaForceVDD"b1"WaSNBA0VSwingPreEmphasisSelect"b1"WaSNBA0FDITxPLLOn"b1"WaSNBIPLLaneCountSwitch"b1"WaGTRbRvSyncIssue"b1"WaGTRbsyncReadIssue"b1"WaSaveLastRingObj"b1"WaUseStaticWMLatencyValues"b1"WaDisableeDPAfterEnableFDIPLL"b1"WaEnableNullVSDPkt"b1"WaSyncFlushVTDFix"b1"WaFDITrainLink"b1"WaFDIAutoLinkSetTimingOverrride"b1"DisableSpritePassThroughMode"b1"WaFP16GammaEnabling"b1"WADP0ClockGatingDisable"b1""b0"Wa2DNegativeStart"b1"WaNoAsyncFlip"b1"WaBatchBufferForWaitOnEvent"b1"WaOvlFastHDownScale"b1"WaOverlayPitch"b1"WaEnableVblank"b1"Wa2ndSpritePanning"b1"WaOvHunitCounter"b1"WaOvlPipeSwitching"b1"WaPackedtoPlanar"b1"WaDisableDdbmunitClkGating"b1"WaDisableSpriteClkGating"b1"WaSpriteAsOverlay"b1"WaNoAsyncFlip180degree"b1"WaToggleRenderClockThrottle"b1"WaDisableOverlayFlipsInAwayMode"b1"WaProgramDisplayPlaneWMforSprite"b1"WaHas2CSLStubDisplay"b1"WaDisableYTileForS3D"b1"WaDPAfeOverride"b1""b0"WaOCLDisableMaxThreads"b1"WaOCLDisableBarriers"b1"WaOCLDisableImageWrites"b1"WaOCLDisableA64Messages"b1"WaOCLLimitCurbeSize"b1"WaOCLAddMSFlushForPreemption"b1"WaOCLEnableFMaxFMinPlusZero"b1"WaOCLUseLegacyTiming"b1"WaMaskUnmaskRegisterWriteForMBOinFlip"b1"WaEnsureLP7WMInPSR2"b1"WaDisableL3ErrorDetectionHangOnError"b1"WaOCLGAMRepeaterBug"b1"WaEnablePooledEuFor2x6"b1""b0"WaStallBeforePostSyncOpOnGPGPU"b1"WaForceCsStallOnTimestampQuery"b1"WaForceCsStallOnTimestampQueryOrDepthCount"b1"WaMSFWithNoWatermarkTSGHang"b1"WaAtomicFlushOnInterfaceDescriptor"b1"WaHwzFlushStrDword"b1"WaDisableSecondLevelVertexCache"b1"WaDisableHwbClockGating"b1"WaDisableDagRounding"b1"WaHwbRingSize"b1"WaBorderColorChromaKey"b1"WaMixedModeForceRead"b1"Wa4DTextureCoordinates"b1"WaMixedModeLinear"b1"WaZBiasUseVtxTransform"b1"WaFlushGWB"b1"WaEndSceneNoPrimitives"b1"WaConfirmHWBOOM"b1"WaAsyncEndSceneBPLCorrupt"b1"WaFastClearContextSwitch"b1"WaHWBExpandOBR"b1"WaIndexVertexNOP"b1"WaIndirectVerticesPRB"b1"WaHWBStaleSlowState"b1"WaDisableA2R10G10B10Target"b1"WaDisbaleIndirectLoadWideMode"b1"WaZoneInitCorruption"b1"WaFlushGWBOnBPLReset"b1"WaOneOverW"b1"WaIdleRingForSyncFlush"b1"WaWIZSingleSubspanDispatch"b1"WaDisable_RenderCache_OperationalFlush"b1"WaEnable_BugFix_RCCAllocation"b1"WaDisable_Suppress_CacheableIndicator"b1"WaDisable_WIZUnit_ScratchSpace"b1"WaStateless_Accesses_Allowed"b1"WaMiSetContext_Hang"b1"Wa_StateBaseAddress_Hang"b1"WaDisable_TexturesOnlyForA0"b1"WaDisable_Trickle_Feed"b1"WaDisableHWBAutoReportHead"b1"WaRestoreInhibit"b1"WaEnableMTConstantReadFix"b1"Wa_MI_SET_CONTEXT_Hang"b1"WaDisableStencilBufferTestOnStencilBufferDisable"b1"WaDontTurnOffCRClkInCStates"b1"WaNoopHWContextLoadRegImm"b1"WaPPGTTSteeringRegisterPresent"b1"WaVSHWBug_Option1_DisableVertexCache"b1"Wa_CS_URB_STATE_Hang"b1"WaUseMediaEngineForPaging"b1"WaInitAuxBuffersToTiled"b1"WaDisableRenderCachePipelinedFlush"b1"WaTimedSingleVertexDispatch"b1"WaDisableFastClear"b1"WaDisableHiZ"b1"WaGTDisableHiZ"b1"WaDisableHiZMSAAPerPixelLineAAEnabled"b1"WaDisableFastClearYOffsetNonX4Aligned"b1"WaDepthStallAfterFastClear"b1"WaVertexShader96And128CacheEntries"b1"WaClampSamplerArrayIndex"b1"WaSampleSeparateStencil"b1"WaForce8PSThreads"b1"WaLimitWmMaxNumThreads"b1"WaDisablePerPixelMSAA"b1"WaDisableAlphaToCoverage1x"b1"WaDisableAlphaToCoverage4x"b1"WaLd2dmsSurfaceArrayOfSize1"b1"WaDisableAlphaToCoverageDither"b1"WaForcePushConstantEvenReadLength"b1"WaDisableSQRORDClockGating"b1"WaCorrectionForCosine0"b1"WaDisableHeaderBypassForPSDepthOutput"b1"WaForceHeaderForKillPixInstructions"b1"WaDecomposePowToLogMulExp"b1"WaCSStallOnAllPipeControls"b1"WaMultisampledArrays"b1"WaDisable128bppRTClears"b1"WaGsPsdHang"b1"WaForceThreadSwitchWhenUpdateMRFBeforeSend"b1"WaFlushAfterPerspectiveDivideStateChange"b1"WaDisableSampleFromStencil"b1"WaReadAfterWriteHazard"b1"WaDisableMadSrc0Replicate"b1"WaSamplerChannelDisables"b1"WaSFCorruption"b1"WaCsStallBeforeStateCacheInvalidate"b1"WaCsStallAtEveryFourthPipecontrol"b1"WaUAVTypedWriteOverlapping"b1"WaUAVTypedReadOverwritesAllDestChannels"b1"WaPSInvocation"b1"WaUseOnlySIMD8UntypedRead"b1"WaDisableMscWithGS"b1"WaSurface3DForceHorizontalAlignment4"b1"WaUVoffsetToZeroForLd2dms"b1"WaMsaaDisableMinArrayOffset"b1"WaEnableAllCubeFacesForNonCubeSurfaces"b1"WaFlushStateCacheOnDepthRangeChange"b1"WaPerThreadScratchSpaceInGPGPUIncrease"b1"WaUseFDP3InsteadOfFDP2"b1"WaApplyAbsToFrcInstruction"b1"WaForPlusInfRoundingModeFrcInstruction"b1"WaDsNeedMoreThan138UrbHandlesAllocated"b1"WaEmulateIBFEInstrucion"b1"WaCsStallBeforeWriteCacheFlush"b1"WaShaderCalculateResourceOffsets"b1"WaUseThreadPayloadCompression"b1"WaEnableTransformedVerticesHWClipping"b1"WaDisableHiZPlanesWhenMSAAEnabled"b1"WaUnlitCentroidInterpolation"b1"WaDisableMcsForSINTFormat"b1"WaAddCallToEOTEnabled"b1"WaAlignDrawScissorRectTo2x2MSAA"b1"WaTimestampMaskDefectiveBits"b1"WaDX9MSAARasterization"b1"WaZeroUnusedSampleDGradientsParameters"b1"WaAlphaToOneOGL"b1"WaDisableMsaaFastClear"b1"WaDisableMcsFastClear"b1"WaDummyRenderForAdderIssue"b1"WaROBUnitVertexCorruption"b1"WaOGLGSVertexReordering"b1"WaOGLGSVertexReorderingTriStripAdjOnly"b1"WaGsvEnableSWTurbo"b1"WaGsvDisableTurbo"b1"WaGatherEUTimestampDispersion"b1"WaXScaledFormatConversion"b1"WaCMPInstFlagDepClearedEarly"b1"WaForceUAVOnlyToFalse"b1"WaAlphaCompareAlwaysWhenAlphaTestDisabled"b1"WaScalarAtomic"b1"WaVSThreadDispatchOverride"b1"WaL3UseSamplerForLoadDualConstant"b1"WaL3UseSamplerForVectorLoadScatter"b1"Wa1DSurfaceSIMD4x2ArrayIndexInRAddress"b1"WaIndexBufferOffsetOverflow"b1"WaBreakSimd16TernaryInstructionsIntoSimd8"b1"WaGSPullModelForPatchlistInputTopology"b1"WaGSSingleDispatchModeForTriangleInput"b1"WaForceSIMD8ForBFIInstruction"b1"WaDisable4x2SubspanOptimization"b1"WaBreakSimd16InstWhenAccIsUsedIntoSimd8"b1"WaSendMiFlushAfterMediaStateFlush"b1"WaAvcCabacDistortionBasedMinQp"b1"WaEnableDummyMovInGpgpuContextSave"b1"WaClearNotificationRegInGpgpuContextSave"b1"WaGrfDepClearOnOutstandingSamplerInGpgpuContextSave"b1"WaStoreAcc2to9InAlign16InGpgpuContextSave"b1"WaGrfDependecyClearInGpgpuContextRestore"b1"WaRestoreFCandMSGRegistersFromUpperOword"b1"WaRestoreFC4RegisterDW0fromDW1"b1"WaRestoreFc0RegistersWithOffset"b1"WaGrfScoreboardClearInGpgpuContextSave"b1"WaClearFlowControlGpgpuContextSave"b1"WaClearCr0SpfInGpgpuContextRestore"b1"WaDisableDbg0Register"b1"WaDisableRSBeforeBTPoolDisable"b1"WaUseRSChickenFor3DMidBatchPreempt"b1"WaNotifRegSwapInGpGpuContextRestore"b1"WaStoreSlmOffsetInSRDuringGpGpuPreemption"b1"WaDisableUnsafeArithmeticOperationRefactoring"b1"WaSampleGCToSampleLC"b1"WaResetMSAAStates"b1"WaCMPInstNullDstForcesThreadSwitch"b1"WaCMPInstNullDstBreaksR0Scoreboarding"b1"WaVSPreventFullTrackingFifo"b1"WaVFInvalidate"b1"WaForceHeaderForDualSourceBlendHi"b1"WaFixedFormatConversion"b1"WaForceHSPullModel"b1"WaPreventHSTessLevelsInterference"b1"WaAvoidDomainShaderCacheStall"b1"WaIndirectDispatchPredicate"b1"WaSetTriLinearFilterForLODPreclamp"b1"WaCSScratchSpaceSize"b1"WaCSNoWayToLimitScratchSpace"b1"WaInsertNopToHaltDestination"b1"WaForceL3Serialization"b1"WaHizAmbiguate8x4Aligned"b1"WaHizAmbiguateRequiredNonAlignedBeforeRender"b1"WaFlushWriteCachesOnMultisampleChange"b1"WaForceTypeConvertF32To16ToAlign1"b1"WaAdditionalMovWhenSrc1ModOnMulMach"b1"WaForceMulSrc1WordToAlign1"b1"WaDoNotPushConstantsForAllPulledGSTopologies"b1"WaCallForcesThreadSwitch"b1"WaThreadSwitchAfterCall"b1"WaDisableSIMD32PixelShaderDispatchFor2xMSAA"b1"WANOPBeetweenIndirectAdressingAndBranch"b1"WaDX9MSAAonDX10HW"b1"WaInvalidateAndHDCDeadlock"b1"WaL3WriteIncomplete"b1"WaMiUrbClearAfterMiSetContext"b1"WaForceNonZeroSBEOutputAttributeCount"b1"WaScoreboardStallBeforeStateCacheInvalidate"b1"WaDoNotUseMIReportPerfCount"b1"WaForceClearBindingTableEntries"b1"WaLimitMaxPSThreadsToPhysical"b1"WaLimitMaxHSUrbHandles"b1"WaA32StatelessMessagesRequireHeader"b1"WaNoA32ByteScatteredStatelessMessages"b1"WaNearestFilterLODClamp"b1"WaSingleSubspanDispatchOnAALinesAndPoints"b1"WaLSLMAddressDisable"b1"WaPipelineFlushCoherentLines"b1"WaDisableAuxCCSForMRTBlend"b1"WaUrbAtomics"b1"WaFlushOpOnCSStall"b1"WaPSRandomCSNotDone"b1"WaDCFlushOnL3CacheConfig"b1"WaLimitSLMSizeTo16KBOnA0"b1"WaLimitSLMSizeTo8KBOnB0"b1"WaBasicCompilationForDPInstructions"b1"WaHalfFloatSelNotAllowedWithSourceModifiers"b1"WaLowPrecWriteRTOnlyFloat"b1"WaBreakF32MixedModeIntoSimd8"b1"WaDisableDSDualPatchMode"b1"WaDispatchGRFHWIssueInGSAndHSUnit"b1"WaDisallow64BitImmMov"b1"WaDisallowDFImmMovWithSimd8"b1"WaDisableNoSrcDepSetBeforeEOTSend"b1"WaDstSubRegNumNotAllowedWithLowPrecPacked"b1"WaDisableSendsSrc0DstOverlap"b1"WaDisableSIMD16On3SrcInstr"b1"WaHeaderRequiredOnSimd16Sample16bit"b1"WaLodRequiredOnTypedMsaaUav"b1"AccWrEnNotAllowedToAcc1With16bit"b1"WaSendsSrc1Length0NotAllowed"b1"WaDisableEuBypassOnSimd16Float16"b1"WaDisableEuBypassOnSimd16Float32"b1"WaDisableThreadDispatchToEU0"b1"WaSrc1ImmHfNotAllowed"b1"WaReturnZeroforRTReadOutsidePrimitive"b1"WaCselUnsupported"b1"WaDisableDSCaching"b1"WaSubtract1FromMaxNoOfThreads"b1"WaSendColorCalcAndBlendStateTogether"b1"WaEmitVtxWhenOutVtxCntIsZero"b1"WaCsStallBeforeURBVS"b1"WaAlignIndexBuffer"b1"WaGuardbandSize"b1"WaRCCByteSharingDisableFor3DRT"b1"WaDisable4x2SubSpanOptimizationForDS"b1"WaFixCentroidInterpolationRTIR16X"b1"WaDisableIndirectDataForGPGPUWalker"b1"WaDisableIndirectDataAndFlushGPGPUWalker"b1"WaDisableIndirectDataForIndirectDispatch"b1"WaSendMediaStateFlushAfterGPGPUWalker"b1"WaDisableDeferredDeallocation"b1"WaDisablePushConstantHSGS"b1"WaEnableAllWriteChannelMask"b1"WaGather4WithGreenChannelSelectOnR32G32Float"b1"WaStateBindingTableOverfetch"b1"WaIncreaseL3CreditsForVLVB0"b1"WaUAVCoherency"b1"WAInsertNOPBetweenMathPOWDIVAnd2RegInstr"b1"WaCsStallBeforeEnabling3DstateHS"b1"WaCsStallBefore3DStateVS"b1"WaSendMiRsStoreDataImmBeforeRsSyncCommand"b1"WaB0ParityHangDisable"b1"WaDisableObjectLevelPreemptionDuringUAVDrawCall"b1"WaFlushBefore3DStateConstant"b1"WaSendExtraRSGatherConstantAndRSStoreImmCmds"b1"WaNoPreemptionWhenBarrierEnabled"b1"WaDisablePreemptionMMIOWhenBarrierEnabled"b1"WaAvoidRCZCounterRollover"b1"WaPreemptOnArbCheckOnly"b1"WaTSGStarvation"b1"WaInhibitPreemptionForOCLProfiling"b1"WaMediaStateFlushBeforePipeControl"b1"WaUAVDisableMinimumArrayElement"b1"WaDisableNonSlm"b1"Wa4x4STCOptimizationDisable"b1"WaEnsureMemCoherencyBeforeLoadRegisterMem"b1"WaClearCCStatePriorPipelineSelect"b1"WaSendDummyVFEafterPipelineSelect"b1"WaSendMIFLUSHBeforeVFE"b1"WaDisableGunitClockGating"b1"WaSetMaskForGfxBusyness"b1"WaInvalidateROCacheOnCxtSwitch"b1"WaSetRbWaitForAsyncFlip"b1"WaDisableSDEUnitClockGating"b1"WaDisableMidBatchPreempt"b1"WaDisablePerCtxtPreemptionGranularityControl"b1"WaEnablePreemptionGranularityControlByUMD"b1"WaDisableSemaphoreAndSyncFlipWait"b1"WaClearSlmSpaceAtContextSwitch"b1"WaFlushCoherentL3CacheLinesAtContextSwitch"b1"WaPerCtxtBbInvalidateRoCaches"b1"WaSetPipeControlCSStallforGPGPUAndMediaWorkloads"b1"WaDisableFenceDestinationToSLM"b1"WaDisableLSQCROPERFforOCL"b1"WaForceMinMaxGSThreadCount"b1"WaAtomicsForceCoherency"b1"WaDisableLowPrecisionWriteRTRepData"b1"WAResetN0AfterRenderTargetRead"b1"WaDisablePreemptionOnSimd32"b1"WaSetDepthToArraySizeForUAV"b1"WaIndependentAlphaBlend"b1"WaSendPushConstantsFromBTP"b1"WaSendPushConstantsFromMMIO"b1"WaSendPipeControlWithProtectedMemoryDisable"b1"WaCheckResourceFormatForNFSRivals"b1"WaDisableThreadPoolForFallout4"b1"WaNullStateDepthBufferAsD16And2d"b1"WaAvoid16KWidthForTiledSurfaces"b1"WaDisableRsInPostRestoreWaBb"b1"WaInsertGSforConstInterpolatedTrailingVertex"b1"WaForceCB0ToBeZeroWhenSendingPC"b1"WaDefaultCrossAndSubSliceHashingForSimplePS"b1"WaResetPSDoesNotWriteToRT"b1"WaPipeControlBeforeGpgpuImplicitFlushes"b1"WaEnableDSCacheWorkAround"b1"WaSampleOffsetIZ"b1"WaFlushHangWhenNonPipelineStateAndMarkerStalled"b1"WaEnableVoidExtentBlockPatchingforASTCLDRTextures"b1""b0"WaPcSlpcUseBxtGucBinaryVer1219"b1"WaRccHangDisableMCSUnrefined"b1"WaDisableGafsUnitClkGating"b1"WaToEnableHwFixForPushConstHWBug"b1"WaBlcOutputHighInverterPWMFreq"b1"Wa32bppWmWithFbc"b1"WaFbcAsynchFlipDisableFbcQueue"b1"WaFbcDisabledForOverlaySprite"b1"WaFbcLimitedTo1MBStolenMemory"b1"WaFbcOnlyForNativeModeOnLFP"b1"WaFbcOnly1to1Ratio"b1"WaFbcDisableDpfdClockGating"b1"WaFbcDisable"b1"WaFbcDisableDpfcClockGating"b1"WaFbcFlickers"b1"WaDisableFbcOnFixedMuxless"b1"WaFbcWaitForVBlankBeforeEnable"b1"WaFbcNukeOn3DBlt"b1"WaFbcExceedCdClockThreshold"b1"WaFbcCdClkFreqTooLow"b1"WaFbcDisableRleCompressionForVTD"b1"WaIpsDisableOnCdClockThreshold"b1"WaFbcRequireStrideBeMultipleOfCompressionRatio"b1"WaFbcDisableOnCompressionRatio2Or4"b1"WaFbcDisableOnNonZeroPlanePosition"b1"WaFbcProgramYTileCbStrideRegister"b1"WaFbcProgramLinTileCbStrideRegister"b1"WaFbcInvalidateCompressedLines"b1"WaFbcTurnOffFbcWatermark"b1"WaFbcHighMemBwCorruptionAvoidance"b1"WaFbcWakeMemOn"b1"WaFbcTurnOffFbcWhenHyperVisorIsUsed"b1"WaFbcNukeOnHostModify"b1"WaDisableIPS"b1"WaIpsWaitForPcodeOnDisable"b1"WaIpsDisableOnAsyncFlips"b1"WaPsrExitBlockedOnFbcNuke"b1"WaGsvGtFreq200MhzMultiple"b1"WaGsvBringDownFreqInRc6"b1"WaSkipDisplayPowerGating"b1"WaFbcEnableDuringAeroModeOnly"b1"WaFbcDontLimitCfbAllocationTo2K"b1"WaOvlSpriteCxSR"b1"WaDisableHpllOffDuringSr"b1"WaCxSRDisable"b1"WaCxSRUseFixedWmark"b1"WaCxSROnAndOffForVistaCursorSupport"b1"WaCxSRDisableDparbClockGating"b1"WaCxSRDisableHpllPowerDownForMedia"b1"WaCxSRDisableFBCWaterMark"b1"WaCxSRLimitFBCWaterMark"b1"waCxSRLimitFifo"b1"WaCxSRDisableDparbFix"b1"WaDelayFrameStart"b1"WaEmiBurstSizeMitigation"b1"WaCxSRDisableLp2Watermarks"b1"WaCxSRWmLatencyUnitIdentity"b1"WaSyncFlushWaitOnSyncFlushBit"b1"WaPsrUseSwCursor"b1"WaUseSwCursorInCommandMode"b1"WaPsrDisableFbcAndIps"b1"WaPsrForceUseLinkDisableMode"b1"WaRS2RenderRegReadHangBug"b1"WaRsForcewakeWaitTC0"b1"WaRsForcewakeDelayAckPoll"b1"WaDisableMarkerFlow"b1"WaDisableMarkerFlow2"b1"WaRsConsecutiveOptimizedWrite"b1"WaRsUseTimeoutMode"b1"WaGsvAxSteppingRegisters"b1"WaGsvHighRingFreqScalingForUlt"b1"WaRsDontPollForAckOnClearingFWBits"b1"WaRC6PavpDisableDuringKeyExchange"b1"WaGsvLimitCpuTurboInRp0"b1"WaDPSTHistogramErrorTolerance"b1"WaRsDisplayPMReq"b1"WaRsPkgCStateDisplayPMReq"b1"WaRsRCSIdleBlockedInPSMI"b1"WaRsForceSingleThreadFW"b1"WaRsDisableDecoupledMMIO"b1"WaRsClearFWBitsAtFLR"b1"WaSyncSameMMIORegAccess"b1"WaRsDoubleRc6WrlWithCoarsePowerGating"b1"WaRsDisableCoarsePowerGating"b1"WaDpstDisableDlcdGating"b1"WaIpsEnableOutsideOfVblankRegion"b1"WaIpsEnableOnMediaPlaybackOnly"b1"WaIpsDisableOnPaletteAccess"b1"WaUsePipeAFlipTimestamp"b1"WaTurboEnergyCounterMask"b1"WaRc6Ppgtt"b1"WaLaceIEModeLUT"b1"WaLaceRAMGatedClockForLPDSTAutoIndexing"b1"WaLaceIEWriteDuringPSR"b1"WaDisablePwrmtrEvent"b1"WaDisableDPSTWhenPipeBandCActive"b1"WaSkipWOPCMSetupPavp"b1"WaEnableTiledResourceTranslationTables"b1""b0"WaDisableCpClockGating"b1"WaDisableReorderBuffer"b1"WaDisableL2CacheClockGating"b1"WaLowPriorityGracePeriodDisable"b1"WaMiBatchBuffer"b1"WaBlueCorruption"b1"WaClockGatingDisable"b1"WaDisableNearestTexelRound"b1"WaFBCSetupUseRing"b1"WaFBCSetStopCompOnModify"b1"WaFBCDisablePerAlvRev"b1"WaFlushGWBBeforeReads"b1"WaDisableSnoopOnCacheWriteCyl"b1"WaDisable36BitPhysAddress"b1"WaUpdateOnCacheLineBoundary"b1"WaUpdateBCSOnCacheLineBoundary"b1"WaDisableCSUnitClockGating"b1"WaEnablePhysAddrForMiInstr"b1"Wa_Disable_C0_Fix_For_Req_Perf"b1"WaDisableCrClkThrottlingDuringC2"b1"WaClearRingBufHeadRegAtInit"b1"WaForcePhysAddrForMiStoreDword"b1"WaDisIndStatePointersForSubmit"b1"WaDpst4DIETMultiplicativeMode"b1"WaDisableMediaReset"b1"WaRenderResetOnly"b1"WaDmaBufferPadding"b1"WAGPUResetPCIRead"b1"WaInitStopRenderWatchdogCounter"b1"WaMediaResetMainRingCleanup"b1"WaVcpClkGateDisableForMediaReset"b1"WaDisableVfeClockGating"b1"WaDisableEmUnitClockGating"b1"WaDisableStcUnitClockGating"b1"WaDisableMtmUnitClockGating"b1"WaDisableHizUnitClockGating"b1"WaDisableSamplerL2L1BandwidthPerformance"b1"WaDisableTDSandwichDispatchMode"b1"WaDisableNonLRAReplacementPolicy"b1"WaDisableRCZMUnitClockGating"b1"WaDisableVS0MUnitClockGating"b1"WaDisableSFMUnitClockGating"b1"WaIlkMariUnitOverrun"b1"WaIlkFlushAfterMiSetContext"b1"WaDoNotInhibitDepthCacheFlush"b1"WaPipeControlISCFlushDisable"b1"WaDisableSVSMUnitClockGating"b1"WaDoNotUseSingleThreadGSMode"b1"WaFlushBeforeGSDisabled"b1"WaDisableHiZNonPromoted"b1"WaNoCubeCornerAddressMode"b1"WaIlkEnableDisableSuspendFlush"b1"WaRestrictURBWriteMsgLength"b1"WaDisableConstantCacheDualScattered"b1"WaDisableConstantCache"b1"WaNoPipelinedURBFenceChange"b1"WaDisableStcLraEviction"b1"WaSendPipelinedStateWithPsPushConstants"b1"WaDisableGsDwordScatteredWrites"b1"WaFlushStateCacheOnViewportScissorEnable"b1"WaSendAllDepthState"b1"WaCsStallPriorToDepthState"b1"WaDepthStallAfterAnyPSState"b1"WaSendPipeControlBeforePushConstantUpdate"b1"WaPixelShaderKillPixelHang"b1"WaDepthBiasCsStall"b1"WaValign2For96bppFormats"b1"WaValign2ForR8G8B8UINTFormat"b1"WaFlushBefore3DPrimIfTopologyFilterEnabled"b1"WaDummyRenderForAdderIssueXP"b1"WaB2BPipeControlFlush"b1"WaLimitGsUrbToTop256kb"b1"WaDisablePSDDualDispatchEnable"b1"WaSystemThreadCacheFlushEnabled"b1"WaVSRefCountFullforceMissDisable"b1"WaDSRefCountFullforceMissDisable"b1"WaPwrSrcChangeInS4"b1"WaSampleCChickenBitEnable"b1"WaAvoidPMAStall"b1"WaDisablePixelBackendOptimization"b1"WaSetCacheModeForVLV"b1"WaDisableGunitPFIClkGating"b1"WaGtWakeFifoManagement"b1"WaGsvRC0ResidencyMethod"b1"WaUseMediaScratchRegister"b1"WaPsdDispatchEnable"b1"WaEnableGunitDisplayInterruptMask"b1"WaDividePSInvocationCountBy4"b1"WaSbeConservativeCacheMode"b1"WaCPUPushConstants"b1"WaAvoidPMAStallA0Conditionals"b1"WaUseOnlySIMD8PixelShaderDispatchForMSAA"b1"WaSendLRITwice"b1"WaAvoidStcPMAStall"b1""b0"WaHDCL3Deadlock"b1"WaIommuPendingInvalidationHang"b1"WaIndexBufferBoundsCheck"b1"WaMediaResetBeforeFullReset"b1"WaDisableOverlayDSQualityFix"b1"WaDisableEUInstructionPrefetch"b1"WaSpriteRegisterUpdateViaMMIO"b1"WaAlignMIReportPerfCount"b1"WaDisableASModeReplayFifo"b1"WaEnablePAVPLiteByPAVPCOverwrite"b1"WaPAVPReadNonExistentDisplayRegister"b1"WaPAVPPreventUnsolicitedAttackDetection"b1"WaPavpClearAppIdRegisterDueToError"b1"WaEnableSpriteBUpdateForUnderflowFix"b1"WAWakeVCRDuringCSProtectionOnAndOffReq"b1"WADisplayTriggerAESKeyExpansion"b1"WaDisableSpriteDestColorKey"b1"WaInsertNoopAfterBatchEndCommand"b1"WaDisableD3D9OverlayScaling"b1"WaAlignBltUpdateGttCmdHeader"b1"WaMediaResetSpecialSequence"b1"WaWakeUp3DForRs2"b1"WaDisplayFlipAWaitAFlipBWaitB"b1"WaInsertFlushBetween3DOverlappingBlts"b1"WaDisableRc6OnWaitForEvent"b1"WaEnableAllByteWritesForLRI"b1"WaAlwaysClearIndirectStatePointersDisable"b1"WaLoadDummyCB2"b1"WaEnableLRIPostedOverrideBit"b1"WaL3RowRedundancyUnavailable"b1"WaL3ErrorRegistersInHwContext"b1"WaAdditionalMiUserIntCmdNeeded"b1"WaPSMIHandlerSemaphore"b1"WaTerminatePAVPSessionsOnSoCS0ixEntry"b1"WaInjectFlushInB2BFastCopyBlts"b1"WaAllowAsyncMMIOFlips"b1"WaDisableCtxRestoreArbitration"b1"WaDisableWaBBUse"b1"WaDisableOcaLogging"b1"WaForceL3LlcCoherencyInDescriptor"b1"WaPipeControlUpperDwordCorruption"b1"WaUseGfxModeFor3DPreemptionGranularity"b1"WaUsePseudoL3AddressingScheme"b1"WaAllowUmdToSetThreadArbitrationMode"b1"WaAllowUmdToEnableL3CycleThruZTLB"b1"WaAllowUmdToModifySamplerMode"b1"WaAllowUMDToModifyHDCChicken1"b1"WaAllowUMDToModify3DPrimitiveExtParam"b1"WaBindlessSamplerStateBoundsCheckingDefeature"b1"WaDisableGatherAtSetShader"b1"WaDisableGatherAtSetShaderCommonSlice"b1"WaAvoidBackToBackIdAndCurbeCommandsViaPipeControl"b1"FtrEnableFastAnisoL1BankingFix"b1"WaDisableRc6Wabb"b1"WaDisableBlitterFbcTracking"b1"WaDisableI2mCycleOnWRPort"b1"WaThrottleEUPerfToAvoidTDBackPressure"b1"WaDisableEnhancedSBEVertexCaching"b1"WaToggleSubsliceEnableBitsToClearCam"b1"WaDisableReplayBufferBankArbitrationOptimization"b1"WaSkip16thBindingTableIndices"b1"WaForceRenderingEnabled"b1"WaEnableFFSyncWithOutAllocate"b1"WaDisableDiscardAdjacency"b1"WaDePipelineReadFlushes"b1"WaDisableBindingTableSamplerCountPrefetch"b1"WaIncorrectSampleInfoSampleCount"b1"WaIncorrectSampleInfoPaletteIndex"b1"WaCubesAreNot2DArray"b1"WaFlushOnMaxNumberClipperThreadsChange"b1"WaEnableForceWakeForRc6WaBb"b1"WaDuplicateMiDisplayFlip"b1"WaDisablePreservingDenormsInPixelBackend"b1"WaSampleLPerformance"b1"WaWGFVertexBufferMaxIndex"b1"WaNullVertexBufferWhenZeroSize"b1"WaFlushBetweenBindingTablePointers"b1"WaHizCorruptionRenderArbWriteMaskDisable"b1"WaDisableFastClearFor16bpp"b1"WaSetNoOverlapBltCaps"b1"WaDisable128bppCopyBlt"b1"WaForceWindowerMinThreadsTo6"b1"WaUsePostSyncOpWithROCacheFlushPipeControl"b1"WaDisableRHWOOptimization"b1"WaLimitMaxGSThreads"b1"WaToggleDepthStallOnDepthWrite"b1"WaDisableVertexShaderPushConstants"b1"WaDisablePixelShaderPushConstants"b1"WaDropZEvictions"b1"WaLimitEusTo5ThreadsWhenSystemThreadPresent"b1"WaDisableRCZWatermark"b1"WaDisableHizNoDepthTestWrite"b1"WaDisableVfFix"b1"WaTlbInvalidateStoreDataAfter"b1"WaTlbInvalidateStoreDataBefore"b1"WaDisableAsyncFlipPerfMode"b1"WaEnableUrbDataShuffleMode"b1"WaDisableBlbUnitClkGating"b1"WaLimitAllowedPsThreadDependencies"b1"WaSurfaceStateBaseDwordAlignment"b1"WaVcsBcsQwordWriteCacheLineAlignment"b1"WaPipeControlBeforeWmMaxThreadCountChange"b1"WaNopWithIdWriteAfterLastFlush"b1"WaDisableDisplayFetchStrideStretching"b1"WaDapOneStateCacheLookUp"b1"WaChickenReadModifyWrite"b1"WaExtendedStateSaveRestoreAlwaysEnable"b1"WaDisableVFUnitClockGating"b1"WaDisableSOUnitClockGating"b1"WaDisableSFUnitClockGating"b1"WaDisableRCCUnitClockGating"b1"WaDisableSCUnitClockGating"b1"WaDisableIZUnitClockGating"b1"WaDisableRCPBUnitClockGating"b1"WaUseBlitterForPresent"b1"WaMbcDriverBootEnable"b1"WaReEnableInterrupts"b1"WaOverlaySynchViaVblank"b1"WaSendPipeControlBeforeNonPipelinedState"b1"WaSetCsStallPipeControlBeforeNonPipelinedState"b1"WaGTEnableMIFlush"b1"WaIdleBcsBeforeUpdateTail"b1"WaGTSyncRegister"b1"WaDummyPipelinedStateBeforeIspDisable"b1"WaDisableCacheabilityControl"b1"WaSlowFenceIdPropagation"b1"WaHardcodeMediaResetTimerClkFreq"b1"WaEnableContinueAfterPageFault"b1"WaTileWalkYIsInvalidWhenNotTiled"b1"WaSampleinfoForUnboundTextures"b1"WaMSAABandwidthOptimization"b1"WaDisableSampleLPerfFix"b1"WaDisableDopClockGating"b1"WaDisableRowChickenDopClockGating"b1"WaDisableFfDopClockGating"b1"WaDisableCSUnitLevelClockGating"b1"WaEnableFlushTlbInvalidationMode"b1"WaBCSVCSTlbInvalidationMode"b1"WaStripsFansDisableFastClipPerformanceFix"b1"WaDisableVcsIdleWhileWritingTp"b1"WaDisableEuUnitClockGatingForOA"b1"WaVerticalAlignment4Power2"b1"WaCSStallBefore3DStateGSEnableToggle"b1"WaDisableVDSUnitClockGating"b1"WaRevertDopClockGateFix2"b1"WaRevertAsynchFlushFix"b1"WaDisableTDLUnitClockGating"b1"WaFlushPipelineBeforeStreamOutState"b1"WaForceAllSOLDecls1Dword"b1"WaSendAllSOLDecls"b1"WaPostSyncOpBeforeVSState"b1"WaEnableEwaLodOnlyForAniso"b1"WaDisableEarlyCull"b1"WaFlushAfterCubeTexCordClamp"b1"WaRSPushConstantCoherencyBug"b1"WaRSStoreDataImmDeadlock"b1"WaDisablePerfMonGathering"b1"WaLoopUntilAsyncFlipLiveAddrUpdate"b1"WaReportPerfCountUseGlobalContextID"b1"WaForcePcBbFullCfgRestore"b1"WaDisableNonPresentRenderTargetChannels"b1"WaFixRenderSyncFlush"b1"WaSetupGtModeTdRowDispatch"b1"WaNoBackToBackLriInSCD"b1"WaPutSRMBetweenBackToBackLRIForDisplayReg"b1"WaGSNoDualModeWhenPrimId"b1"WaBarrierGrfReturnOffset"b1"WaPreservePayloadR0"b1"WaWaitForRingIdleIndicatorBeforeSyncFlush"b1"WaIgnoreRingIdleIndicator"b1"WaDisableVertexFifo"b1"WaSMLimitPresentDmaBufferSize"b1"WaForTogglingDopClkGatingBit"b1"WaSetIspCounterToNonZeroBeforeCsRingEnable"b1"WaDisableL3Bank2xClockGate"b1"WaInsertNoopAfterMiWaitForEvent"b1"WaDisableEUInstructionShootdown"b1"WaProgramMiArbOnOffAroundMiSetContext"b1"WaCatErrorRejectionIssue"b1"WaDisableBackToBackFlipFix"b1"WaDisplayPitchPowerOf2"b1"WaApplyL3ControlAndL3ChickenMode"b1"WaSendDummy3dPrimitveAfterSetContext"b1"WaDisableL3CacheAging"b1"WaDivideLLCHitsCounterBy16"b1"WaSaveVscRegisters"b1"WaDisableRCZUnitClockGating"b1"WaSerializeKmdDisplayAccess"b1"WaIssueContextSwitchBeforePreempt"b1"WaDisableVfePreemptionFix"b1"WaDisableRHWOOptimizationForRenderHang"b1"WaIVBInstrumentedVLV"b1"WaDisableDAPRHSClockGating"b1"WaDisableMidThreadPreempt"b1"WaDisableObjectLevelPreempt"b1"WaDisablePreemptionForVgt"b1"WaPostSyncOpBefore3DSTATEGS"b1"WaCSRUncachable"b1"WaFlushBefore3DSTATEGS"b1"WaSwitchSolVfFArbitrationPriority"b1"WaBBSNonPrivilegedBit"b1"WaAlternateSigKeys"b1"WaDisableEarlyEOT"b1"WaUseNoopClearBuffer"b1"WaDisableCCCheckIn2DPresentPath"b1"WaForceToNonPrivFifthRegisterNonFunctional"b1"WaDisableSamplerPowerBypassForSOPingPong"b1"WaLimitSizeOfSDEPolyFifo"b1"WaDisableSamplerPowerBypass"b1"WaDisableBcCentroidPerformanceOptimization"b1"WaInsertNOPViaChickenBit"b1"WaBlockMsgChannelDuringGfxReset"b1"WaForcePreemptWaitForIdleOnNonRcsEngines"b1"WaIncreaseTagClockTimer"b1"WaLRIToDEUnsupported"b1"WaDisableThreadStallDopClockGating"b1"WaDisableInstructionShootdown"b1"WaDisablePartialInstShootdown"b1"WaDisableGpGpuPreemptOnGt1"b1"WaControlPrimaryTLBUtilization"b1"WaDisableLiteRestore"b1"WaHdcDisableFetchWhenMasked"b1"WaSetVfGuardbandPreemptionVertexCount"b1"WaDisableTdsClockGating"b1"WaEnableVMEReferenceWindowCheck"b1"WaDisableContextRestoreSubsliceAck"b1"WaDisableCoherency"b1"WaEnableCoherencyHWFixes"b1"WaForceEnableNonCoherent"b1"WaForceSyncFlipWithVisibilityOff"b1"WaDisableGamClockGating"b1"WaDisDdbClkWhileProgVisibilityOn"b1""b0"DisableClockGatingForGucClocks"b1"WaProgramMgsrForCorrectSliceSpecificMmioReads"b1"WaEngineResetAfterMidThreadPreemption"b1"WaModifyVFEStateAfterGPGPUPreemption"b1"WaEnableuKernelHeaderValidFix"b1"WaEnableGoMsgToGAMDuringCPD"b1"WaGuCInitSramToZeroes"b1"WaEnableGuCBootHashCheckNotSet"b1"WaDisableGuCClockGating"b1"WaGuCForceFenceByTlbInvalidateReg"b1"WaGuCCopyHuCKernelHashToSramVar"b1"WaGuCDummyWriteBeforeFenceCycle"b1"WaGuCDisableSRAMRestoreDisable"b1""b0"WaCursor16K"b1"WaGWBFlushOnFenceChange"b1"WaGWBFlushOnGTTUpdateEvenViaGTTADDR"b1"Wa8kAlignforAsyncFlip"b1"Wa29BitDisplayAddrLimit"b1"WaForce1MBGTTSize"b1"WaIncreaseFixedSegSize"b1"WaVistaTempResourceWA"b1"WaAlignContextImage"b1"WaForceGlobalGTT"b1"WaReportPerfCountForceGlobalGTT"b1"WaOaAddressTranslation"b1"Wa2RowVerticalAlignment"b1"WaEnableRingHostMapping"b1"WaMfx2ndLevelBatchRingSizeAlign"b1"WaDisablePhysAddrBelow1MB"b1"WaMediaResetBeforePAVPCWrite"b1"WaPpgttAliasGlobalGttSpace"b1"WaClearFenceRegistersAtDriverInit"b1"WaPcmBase1MBGranularity"b1"WaRestrictPitch128KB"b1"WaAvoidLLC"b1"WaAvoidL3"b1"Wa16TileFencesOnly"b1"WaCacheHizBufferState"b1"WaL3ParitySupportDisable"b1"WaL3ParityInterruptUnmask"b1"WaEmulationSmartCacheFlush"b1"Wa32bitGeneralStateOffset"b1"Wa32bitInstructionBaseOffset"b1"WaLateL3ErrorInterrupts"b1"WaOAStatus2MemSelect"b1"Wa16MBOABufferAlignment"b1"WaL3ErrorHwHanging"b1"WaIommuUncoreUnavailable"b1"WaIommuCCInvalidationHang"b1"WaTranslationTableUnavailable"b1"WaExtIotlbInvHang"b1"WaL3IACoherencyRequiresIoMmu"b1"WaDisableIommuTEBit"b1"WaNoMinimizedTrivialSurfacePadding"b1"WaNoBufferSamplerPadding"b1"WaReusePteL3BitforSecurity"b1"WaDisableWTCaching"b1"WaSecureSegmentInPpgtt"b1"WaSetDVMSizeToStolenMemorySize"b1"WaAllPasidInvHang"b1"WaSurfaceStatePlanarYOffsetAlignBy2"b1"WaGttCachingOffByDefault"b1"WaEnableOnlyGpgpuCommandLevelPreemption"b1"WaCompressedResourceSamplerPbeMediaNewHashMode"b1"WaCompressedResourceDisplayNewHashMode"b1"WaCompressedResourceDisplayOldHashMode"b1"WaInPlaceDecompressionHang"b1"WaTouchAllSvmMemory"b1"WaIOBAddressMustBeValidInHwContext"b1"WaDisableKillLogic"b1"WaFlushTlbAfterCpuGgttWrites"b1"WaMsaa8xTileYDepthPitchAlignment"b1"WaDisableIommuAccessedDirtyBit"b1"WaDisableNullPageAsDummy"b1"WaUseVAlign16OnTileXYBpp816"b1"WaDisableRFOSelfSnoop"b1"WaDisableDynamicCreditSharing"b1"WaNoMocsEllcOnly"b1"WaGttPat0"b1"WaGttPat0WB"b1"WaGttPat0GttWbOverOsIommuEllcOnly"b1""b0"WaRestore3DBufVarMpeg"b1"WaNo2ndLevelBatchBuffer"b1"WaForceAllocationToAperture"b1"WaDisableSuppressReconPicForNonRefPic"b1"WaAddMediaStateFlushCmd"b1"WaVC1UnequalFieldHeights"b1"WaDisableLockForTranscodePerf"b1"WaInsertAVCFrameForFormatSwitchToJPEG"b1"WaDisableJPEGHSWNewFeatures"b1"WaJPEGHeightAlignYUV422H2YToNV12"b1"WaVC1DecodingMaxResolution"b1"WaParseVC1PicHeaderInSlice"b1"WaParseVC1FirstFieldPictureHeader"b1"WaParseVC1BPictureHeader"b1"WaAddVC1StuffingBytesForSPMP"b1"WaLinearMediaBlockAccess64BytePitchAlign"b1"WaLLCCachingUnsupported"b1"WaDisableMFXCryptoCopy"b1"WaDisableNonStallingScoreboard"b1"WaDisableNonStallingScoreboardBasedOnNumSlices"b1"WaResetVLineStrideInRenderCacheAfterMedia"b1"WaDisableMFX48bitAddressing"b1"WaUseVP8DecodePrivateInputBuffer"b1"WaDummyDMVBufferForMVCInterviewPred"b1"WaVeboxSliceEnable"b1"WaIs64BInstrEnabled"b1"WaDisableDSHEncryptionForWiDi"b1"WaSwWOPCMSetup"b1"WaProgramAppIDFor2VDBox"b1"WaAssumeSubblockPresent"b1"WaEnableDscale"b1"WaDisableGroupIDLoopSelect"b1"WaDisableHuCBasedDRM"b1"WaNeedHeightAlignmentForTiledYCaptureSurface"b1"WaLinearCaptureSurface"b1"WaSuperSliceHeaderPacking"b1""b0"WaProgramDpll"b1"WaADD2DetectBit"b1"WaTVDetect"b1"WaEnableSCWBPPeriodicFlush"b1"WaExtModeFSDOSBlankScreen"b1"WaTVEncoderDisable"b1"WaWaitForVBlankAfterTVDisableOREnable"b1"WaDisableCenteringDuringVGADisable"b1"WaDisableDynamicNormalWaterMark"b1"WaClosedCaptionHotplug"b1"WaSetCR17regAfterS3Resume"b1"WaDisableHPLLShutdown"b1"WaWaitForVSyncAfterPortEnable"b1"WaPF2ForDisplayPort"b1"WaDPHDMISupriousHpd"b1"WaEnablePFinMultiPlaneMode"b1"WaDPHDMIHpdEnable"b1"WaTVFullScreenHotUnplug"b1"WaRandomAnGeneration"b1"WaUse32BppForSRWM"b1"WaHDCPDoubleRead"b1"Wa9DotDisableinVGA"b1"WaHPDVrefValue"b1"WaDelayAfterSetDisplayStart"b1"WaEnablePF3ForInterlaced"b1"WaTurnDPOffAfterCPUPipe"b1"WaDisableESFVPwhenFBCisON"b1"WaClkGatingForEmbDPPortD"b1"WaUpdateFBCasPlaneStatusChanges"b1"WaWaitForVBBeforeEDPLLON"b1"WaEnablebyPassModePllForMIPI"b1"WaMipiDispShiftIssue"b1"WaMIPIDualLinkPixelOverlapCount"b1"WaEnableTxrequest_0"b1"WaMipiDPOUnitClkGateEnable"b1"WaAudioInactiveReset"b1"WaConvertorToPinMapping"b1"WaResetChickenBitForAutoLinkTrain"b1"WaPortWriteforAudioControllerinBIOS"b1"WaCheckforAudioPowerStateRegister"b1"WaCRCDisabledForMBO"b1"WaPsrSfuMaskSprite"b1"WaIsAudioControllerinLPSPWell"b1"WaForBlackFlashInMBOMode"b1"WaDisablePrimaryFlipsForMBO"b1"WaDisableLSPCONAuxTransactionInLSMode"b1"WaDoubleCursorLP3Latency"b1"WaEnableHDMI8bpcBefore12bpc"b1"WaFrameStartDelayWaForSDRRS"b1"WaHDCPDisable"b1"WaPlaneNotification"b1"WaClearPSRReset"b1"WaS3DSoftwareMode"b1"WaDisableBwgTlbClockGating"b1"WaFdiRxMiscProgramming"b1"WaMPhyProgramming"b1"WaDisableVLVClockGating_VBIIssue"b1"WaOGLCubemapWrapModes"b1"WaHSWBorderColorCalculation"b1"WaIntegerTextureSamplingEmulation"b1"WaDisableTileWInRcc"b1"WaFastClearRegistersInPrivilegedList"b1"WaSpriteYUVOffset"b1"WaEnableVBlankForOnlyActivePipe"b1"WaEDPModeSetSequenceChange"b1"WaPartitionLevelClockGatingDisable"b1"WaVLVDPAudioEnable"b1"WaVLVPMCiCLK5WriteEnable"b1"WaClearArfDependenciesBeforeEot"b1"WaDisableMADMMacros"b1"WaPMICRegisterReadWrite"b1"WaDisable1DDepthStencil"b1"WaZeroOneClearValues"b1"WaZeroOneClearValuesAtSampler"b1"WaZeroOneClearValuesMSAA"b1"WaDisableCCSClearsIfRtCompressionEnabledInGT3"b1"WaDisableLosslessCompressionForSampleL"b1"WaHizAndClearedResourcesBoundToSamplerAtSameTime"b1"WaHizAndCompressedAtSamplerAtSameTime"b1"WaDisableSamplerL2BypassForTextureCompressedFormats"b1"WaSamplerTexCoordModeMirror"b1"WaDCFlushOnCacheInvalidate"b1"WaPCFlushBeforeRTCacheFlush"b1"WaResendURBWhenGSorHSGetsEnabled"b1"WaVFComponentPackingRequiresEnabledComponent"b1"WaAuxRetryOnUnknownError"b1"WaAsyncFlipPow2Pitch"b1"WaDoubleFastClearWidthAlignment"b1"WaNoMMIOWhenPGOff"b1"WaRsNullConstantBuffer"b1"WaUseNonPrivRegisterForObjectLevelPreemption"b1"WaDisableObjectLevelPreemptionSequentialMode"b1"WaDisableObjectLevelPreemptionForInstancedDraw"b1"WaDisableObjectLevelPreemptionForDraw"b1"WaDisableObjectLevelPreemptionForGSLineStripAdj"b1"WaDisableMidObjectPreemptionForGSLineStripAdj"b1"WaDisableMidObjectPreemptionForTrifanOrPolygon"b1"WaDisableMidObjectPreemptionForLineLoop"b1"WaPsrMaskMMIOWrite"b1"WaPsrDPRSUnmaskVBlankInSRD"b1"WaPsrSfuMaskVBI"b1"WaLimitSqIdiCounterToEleven"b1"WaC6DisallowByGfxPause"b1"WaDisableMinuteIaClockGating"b1"WaDisableRepcolMessages"b1"WaPsrDPAMaskVBlankInSRD"b1"WaSendsSrc1SizeLimitWhenEOT"b1"WaDisableMixedModeLog"b1"WaDisableMixedModePow"b1"WaDisableMixedModeFdiv"b1"WaFloatMixedModeSelNotAllowedWithPackedDestination"b1"WaDisableDSPushConstantsInFusedDownModeWithOnlyTwoSubslices"b1"WaDisableVSPushConstantsInFusedDownModeWithOnlyTwoSubslices"b1"WaDisableDgMirrorFixInHalfSliceChicken5"b1"WaSetDisablePixMaskCammingAndRhwoInCommonSliceChicken"b1"WaSetMDRBunitClckGatingDisable"b1"WaSetGAPSunitClckGateDisable"b1"WaDisableAutostripInFFMode"b1"WaDisableNativeDWxDWMultiplication"b1"WADisableWriteCommitForPageFault"b1"WaDisableNullDepthBuffer"b1"WaSkipInvalidSubmitsFromOS"b1"WAGPGPUMidThreadPreemption"b1"WaEnableHGAsyncFlipLinearToTileConvert"b1"WaDisableGPGPUSlmPerfFix"b1"WaMIPICControlRegAndTERegRead"b1"WaMIPIDSIRegRead"b1"WaCompressedResourceRequiresConstVA21"b1"WaCsStallBeforeNonZeroInstanceCount"b1"WaRCFlushEvery16RTVOnBTPUpdate"b1"WaPipeControlBeforeVFCacheInvalidationEnable"b1"WaDisregardPlatformChecks"b1"WAMMCDUseSlice0Subslice0"b1"WAMMCDDisableStallBitInPipeControl"b1"WaWmMemoryReadLatency"b1"WaForceGrfInitializationAtBoot"b1"WaIntegerDivisionSourceModifierNotSupported"b1"WaMIPIPhaseDelay"b1"WaCSCDisable"b1"WaDisableObjectLevelPreemtionForVertexCount"b1"WaPlaneCxTilingFailure"b1"WaRealignCursorC"b1"WaSSCClockOverride"b1"WaCCKClkSkuIncorrect"b1"WaPixelRepeatModeFixForC0"b1"WaHPDPeriodIncorrect"b1"WaAllocateSLML3CacheCtrlOverride"b1"WaDisableObjectLevelPreemtionForInstanceId"b1"WaDisableObjectLevelPreemptionForLineLoop"b1"WaDisableObjectLevelPreemptionForTrifanOrPolygon"b1"WaForceDX10BorderColorSampleC"b1"WaForceDX10BorderColorFor64BPTTextures"b1""b0"WaHuCStreamOutOffsetIsStreamInOffsetForPAVP"b1"WaHucStreamoutEnable"b1"WaZeroHuCImemDmemAttributes"b1"WaDisableObjectLevelPreemptionForQuadStrip"b1"WaDisableObjectLevelPreemptionForLineStripAdjLineStripContPolygon"b1"WaDisable3DPreemptionDuringUAVDrawCall"b1"WaDisableRCWithAsyncFlip"b1"WaDisableHBR2"b1"WaEnableRCNV12"b1"WaEnableChickenDCPR"b1"WaEnableBandWidthLimitation"b1"WaDisableRCWithS3D"b1"WaProgramL3SqcReg1Default"b1"WaSetHdcUnitClockGatingDisableInUcgctl6"b1"WaDisableFtrSubSliceIzHashing"b1"WaDisableDither"b1"WaSPTMmioAccessSbi"b1"WaSPTMmioReadFailure"b1"WaDisablePlaneGamma"b1"WaVfPostSyncWrite"b1"WaIdleLiteRestore"b1"WaEnableYV12BugFixInHalfSliceChicken7"b1"WaDisableSFCSrcCrop"b1"WaSFC270DegreeRotation"b1"WaDisablePowerCompilerClockGating"b1"WaPreventSoftResetHangUsingGamtArbReg"b1"WaDisableDC5DC6"b1"WaIgnoreDDIAStrap"b1"WaRsRestoreWithPerCtxtBb"b1"WaRSFlushRequiredBefore3DPrimitivePreemption"b1"WaDisableHuCAuthentication"b1"WaHuCNoStreamObject"b1"WaHucBitstreamSizeLimitationEnable"b1"WaModeSwitchDummyFrame"b1"WaAddDelayInVDEncDynamicSlice"b1"WaReadVDEncOverflowStatus"b1"WaSklLpt"b1"WaDisablePreemptionDuringPavp"b1"WaUnitLevelClockGatingDisableGMBUS_PCH"b1"WaUnitLevelClockGatingDisableGMBUS_SOC"b1"WaS3DCurrentFieldLeft"b1"WaEnableForceRestoreInCtxtDescForVCS"b1"WaForceNullSurfaceTileY"b1"WaBindlessSurfaceStateModifyEnable"b1"WaPreventPavpHeavyModeContextCorruption"b1"WaDisablePreemptionForWatchdogTimer"b1"WaDisableEUChangeForSs0DisableDieRecovery"b1"WaDisableSlicePowerGating"b1"WaCur180BufAddressCalcForPipeA"b1"WaCHVBxMPOHWSupport"b1"WaCHVKxPlaneScalarSupport"b1"WaCHVMPO"b1"WaCHVDisableScalar"b1"WaDisableChickenBitTSGBarrierAckForFFSliceCS"b1"WaBindlessHeapTestSupport"b1"WaDisableCLVertexCache"b1"WaSendSEnableIndirectMsgDesc"b1"WaStructuredBufferAsRawBufferOverride"b1"WaConservativeRasterization"b1"WaMSFAfterWalkerWithoutSLMorBarriers"b1"WaDisableRendCompFeature"b1"WaDisableNonLinearGammaCheckWin7"b1"WaBarrierPerformanceFixDisable"b1"WaForceContextSaveRestoreNonCoherent"b1"WaEnableGapsTsvCreditFix"b1"WaDisableSkipCaching"b1"WaLosslessCompressionSurfaceStride"b1"WaFbcLinearSurfaceStride"b1"WaFbcPsrUpdateOnCpuHostModifyWrite"b1"Wa4kAlignUVOffsetNV12LinearSurface"b1"WaDisableIPC"b1"WaWatermarkLinesBlocks"b1"WaSamplerResponseLengthMustBeGreaterThan1"b1"WaMixModeSelInstDstNotPacked"b1"WaDisablePooledEuLoadBalancingFix"b1"WaDisablePartialResolveInVc"b1"WaDisablePreemptionWithCoherency"b1"WaReadVcrDebugRegister"b1"WaDisableHDCInvalidation"b1"WaSplitPipeControlForTlbInvalidate"b1"WaDisableSbeCacheDispatchPortSharing"b1"WaWGBoxAndWDtranscoderEnable"b1"WaEnableLbsSlaRetryTimerDecrement"b1"WaCcsTlbPrefetchDisable"b1"WaDisableTrickleFeedForNV12"b1"WaEnableSoftwarePCDDelay"b1"WaDisablePWMClockGating"b1"WaDisableSTUnitPowerOptimization"b1"WaDisablePixelMaskBasedCammingInRcpbe"b1"WaMtpRenderPowerGatingBug"b1"WaDisablePUnitMailboxMMIODisable"b1"WaSetClckGatingDisableMedia"b1"WaSetSDEunitClckGatingDisable"b1"WaSetHDCunitClckGatingDisable"b1"WaStoreMultiplePTEenable"b1"WaEnableHostToGucInterrupt"b1"WaReInitRingContextLriPostedWrite"b1"WaEnableDefaultEUCount"b1"WaCheckEU10Disabled"b1"WaC0AstcCorruptionForOddCompressedBlockSizeX"b1"WaRCCByteSharingDisableForHSWGT3"b1"WaAstcCorruptionForOddCompressedBlockSizeX"b1"WaUseYCordforPSR2"b1"WaDisableDeepLoopsUnrolling"b1"WaEnableDMCForNV12MPO"b1"WaDups1GatingDisableClockGatingForMPO"b1"WaFirstSyncFlipAfterMPOExit"b1"WaDisableSendsPreemption"b1"WaEnableSamplerGPGPUPreemptionSupport"b1"WaEnableChromaTrellisQuantization"b1"WaMIPIChangesFromBStep"b1"WaDisableMipiDsrWithExtPhyON"b1"WaDisplayYtiling"b1"WaDDdiHPDSwapUntilBStep"b1"WaOCLEnableSLMSizeGWLWA1"b1"WaOCLEnableSLMSizeGWLWA2"b1"WaGlobalDepthConstantScaleUp"b1"WaSetDCFlushOnReadOnlyInvalidate"b1"WaDisableDC5InPavpActivePeriod"b1"WaRasterisationOfDegenerateTriangles"b1"WaAvoidURBAllocationSizeMultipleOf3"b1"WaChickenBitsMidBatchPreemption"b1"WaForceWakeRenderDuringMmioTLBInvalidate"b1"WaAudioSetEPSS"b1"WaAllowUmdWriteTRTTRootTable"b1"WaDualMapUntil3DOnlyTRTT"b1"WaGucSizeUsedWhenValidatingHucCopy"b1"WaGucDisable2ElementSubmission"b1"WaDisable4KPushConstant"b1"WaClearTdlStateAckDirtyBits"b1"WaSendDummyGPGPUWalkerBeforeHSWithBarrier"b1"WaVFEStateAfterPipeControlwithMediaStateClear"b1"WaSendDummyConstantsForPS"b1"WaUseAuxSurfaceMode"b1"WaHwManagedClearConvertDepthFormat"b1"WaHwManagedClearResolveDepth"b1"WaDisableHSEightPatchIfInputControlGeq29"b1"WaRsGatherPoolEnable"b1"WaSetMipTailStartLODLargertoSurfaceLOD"b1"WaForGAMHang"b1"WaGAMWrrbClkGateDisable"b1"WaMediaPoolStateCmdInWABB"b1"WaPlanePosPlusWidthLessThanPipeHorSize"b1"WaPSR2MultipleRegionUpdateCorruption"b1"WaEnablePSRExitOn3DLutUpdate"b1"WaDisableCursorWith1LineInInterlacedMode"b1"WaEnableAccessToDisplayIO"b1"WaEnableBitBashingFor4BlockEDID"b1"WaVRRDisableBackToBackMasterFlipHWSupport"b1"WaGTCLockAcquisitionDelay"b1"WaHDCP2StatusUpdateToAudio"b1"WaCDClkPLLLockCorrection"b1"WaRCWaterMarkCalculation"b1"WaPipeControlBefore3DStateSamplePattern"b1"WaForceShaderChannelSelects"b1"WaRCCCacheMissFix"b1"WaTlbAllocationForAvcVdenc"b1"WaConextSwitchWithConcurrentTLBInvalidate"b1"WaDisableDOPRenderClkGatingAroundSubmit"b1"WaProgramL3SqcReg1DefaultForPerf"b1"WaInsertDummyPushConstPs"b1"WaClearTDRRegBeforeEOTForNonPS"b1"WaEncryptedEdramOnlyPartials"b1"WaDisableEdramForDisplayRT"b1"WaGen11SamplerDFRDefaultValue"b1"WaDisablePreemptForMediaWalkerWithGroups"b1"WaAllocateExtraVBPageForGpuMmuPageFaults"b1"WaUse3dBlitForAll"b1"WaSemaphoreWaitLiteRestore"b1"WaUse3dBlitForFBCMMIOProgramming"b1"WaHardwareTimestamps"b1"WaEnable_Vertex_Shader_Timer"b1"WaDisableScanLineInclExcl"b1"WaUse3dBlitForTiledYSrcDst"b1"Wa64bPitchFastCopyBlts"b1"WaSyncWmHzOp"b1"WaDisableDepthTestWhenEqual"b1"WaFBCRecompressFlush"b1"WaStencilWithLargeViewport"b1"WaGuCMsgChHang"b1} @ 54476 (size 187)
  ivar clHangOnL3ParityErr : B @ 54663 (size 1)
  ivar computeSSKernelDebugEnable : B @ 54664 (size 1)
  ivar pipeSelectAfterMediaClear : B @ 54665 (size 1)
  ivar clampMaxWorkGroupSizeTo1024Disable : B @ 54666 (size 1)
  ivar bHizDisable : B @ 54667 (size 1)
  ivar enableComputeFixedComputeRecycle : B @ 54668 (size 1)
  ivar enableIcbPsoFixedComputeRecycle : B @ 54669 (size 1)
  ivar enableDynamicHeapGrow : B @ 54670 (size 1)
  ivar _fenceGroupPool : {FenceGroupPool="free_list_head"{FenceGroupList="slh_first"^{FenceGroup}}"allocation_block_list_head"{FenceGroupAllocationBlockList="slh_first"^{FenceGroupAllocationBlock}}"serial_queue"@"NSObject<OS_dispatch_queue>"} @ 54672 (size 24)
  ivar bindlessHeapAllocator : ^v @ 54696 (size 8)
  ivar samplerHeapAllocator : ^v @ 54704 (size 8)
  ivar kernelHeapAllocator : ^v @ 54712 (size 8)
  ivar icbPsoHeapAllocator : ^v @ 54720 (size 8)
  ivar computeKernelHeapAllocator : ^v @ 54728 (size 8)
  ivar commmandBufferLoopHeapAllocator : ^v @ 54736 (size 8)
  ivar functionTableIndirectionHeapAllocator : ^v @ 54744 (size 8)
  ivar icbIBHeapAllocator : ^v @ 54752 (size 8)
  ivar psoIBHeapAllocator : ^v @ 54760 (size 8)
  ivar indirectPatchEncoder : ^{IGIndirectRenderPatchEncoder=[7{sIGRenderPatchState={SGfx3dStatePs=b8b8b8b3b2b3b6b58b7b1b3b1b1b1b2b1b1b8b1b3b1b1b4b6b54b1b1b1b2b1b2b1b2b1b11b9b7b1b7b1b7b9b6b58b6b58}{SGfx3dStatePsExtra=b8b8b8b3b2b3b2b1b1b1b1b1b1b1b14b1b1b1b2b1b1b1b1}{SGfx3dStateSbe=b8b8b8b3b2b3b5b6b5b1b1b1b1b1b1b6b1b1b2b32b32b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2}{SGfx3dStateSfBackEndSwizzle=b8b8b8b3b2b3[16{SGfx3DSFAttributeControl=b5b1b2b1b2b1b1b1b1b1}]b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4}{SGfx3dStateClip=b8b8b8b3b2b3b8b2b1b5b1b1b1b1b1b11b2b2b2b2b1b1b3b3b8b2b1b1b1b1b1b1b4b1b1b11b11b4}{SGfx3dStateVs=b8b8b8b3b2b3b6b58b7b1b4b1b1b2b1b1b8b1b3b1b1b4b6b54b4b6b1b6b3b5b7b1b1b1b7b1b12b9b8b8b5b6b5}{SGfx3dStateHs=b8b8b8b3b2b3b12b1b1b2b1b1b8b1b3b2b4b4b9b12b1b1b1b6b58b4b6b54b1b3b6b1b6b2b5b1b1b1b1b1b3b32}{SGfx3dStateDs=b8b8b8b3b2b3b6b58b7b1b5b1b1b1b1b1b8b1b3b1b1b4b6b54b4b6b1b7b2b5b7b1b1b1b2b5b1b10b9b2b8b8b5b6b5b6b58}{SGfx3dStateTe=b8b8b8b3b2b3b1b2b1b2b2b2b2b2b18ff}{SGfx3dStateVfSgvs=b8b8b8b3b2b3b6b7b2b1b6b7b2b1}{SGfx3dStateVfComponentPacking=b8b8b8b3b2b3b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4}{SGfx3dStateWm=b8b8b8b3b2b3b2b1b1b1b1b2b2b1b6b2b2b2b3b1b1b1b1b1b1}{SGfx3dStateUrb=b8b8b8b3b2b3b16b9b7}{SGfx3dStateUrb=b8b8b8b3b2b3b16b9b7}{SGfx3dStateUrb=b8b8b8b3b2b3b16b9b7}{SGfx3dStateUrb=b8b8b8b3b2b3b16b9b7}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStateSf=b8b8b8b3b2b3b1b1b8b1b1b18b2b12b1b1b2b2b10b1b3b11b1b1b1b1b10b2b2b2b1}{SGfx3dStateRaster=b8b8b8b3b2b3b1b1b1b2b2b1b1b1b2b1b1b1b1b2b3b1b2b1b1b1b5fff}{SGfx3dStateVf=b8b1b1b1b5b8b3b2b3b32}{SGfx3dStateVertexElements={SGfx3dStateVertexElementsHeader=b8b8b8b3b2b3}[34{SGfxVertexElementState=b12b3b1b9b1b6b16b3b1b3b1b3b1b3b1}]}{SGfx3dStateVfInstancings=[34{SGfx3dStateVfInstancing=b8b8b8b3b2b3b6b2b1b23b32}]}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateBindingTablePointers=b8b8b8b3b2b3b5b11b16}{SGfx3dStateBindingTablePointers=b8b8b8b3b2b3b5b11b16}{SGfx3dStateBindingTablePointers=b8b8b8b3b2b3b5b11b16}{SGfx3dStateBindingTablePointers=b8b8b8b3b2b3b5b11b16}{SGfx3dStateVfTopology=b8b8b8b3b2b3b6b26}{SGfx3dPrimitive=b8b1b1b1b5b8b3b2b3b6b2b1b1b22b32b32b32b32b32}}][7{sIGRenderPatchData=IIIIIIIIIIIIIIIII^vIQQIIIII^vBIIQIIIQIIIBBB}]^{_WA_TABLE}^{_IntelHwCapsInfo}@} @ 54768 (size 8)
  ivar m_IcbMaxPerThreadScratchSpaceInBytes : I @ 54776 (size 4)
  ivar m_IcbKernelsNeedSLM : I @ 54780 (size 4)
  ivar m_pIcbPatchKernelBinaryInfo : ^v @ 54784 (size 8)
  ivar pipelineMutex : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 54792 (size 64)
  ivar m_nestedStateMutex : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 54856 (size 64)
  ivar m_intelCompiler : @"MTLCompiler" @ 54920 (size 8)
  ivar m_uniqueID : [19{atomic<unsigned long long>="__a_"{__cxx_atomic_impl<unsigned long long, std::__cxx_atomic_base_impl<unsigned long long>>="__a_value"AQ}}] @ 54928 (size 152)
  ivar vendorName : @"NSString" @ 55080 (size 8)
  ivar familyName : @"NSString" @ 55088 (size 8)
  ivar productName : @"NSString" @ 55096 (size 8)
  ivar m_plibISAProfilerDynHandle : ^v @ 55104 (size 8)
  ivar m_pCompCountersFn : ^? @ 55112 (size 8)
  ivar m_scratchPageGPUAddress : Q @ 55120 (size 8)
  ivar m_copyKernels : {ChalKernels="m_NumOfKernels"I"m_pKernelInfo"^{CHAL_DECODED_BINARY_INFO}} @ 55128 (size 16)
  ivar m_msaaCopyKernels : {ChalKernels="m_NumOfKernels"I"m_pKernelInfo"^{CHAL_DECODED_BINARY_INFO}} @ 55144 (size 16)
  ivar m_SIPKernel : {ChalKernels="m_NumOfKernels"I"m_pKernelInfo"^{CHAL_DECODED_BINARY_INFO}} @ 55160 (size 16)
  ivar _featureProfile : Q @ 55176 (size 8)
  ivar _depth24Stencil8PixelFormatSupported : c @ 55184 (size 1)
  ivar _magicMipmapSupported : c @ 55185 (size 1)
  ivar _metalAssertionsEnabled : c @ 55186 (size 1)
  ivar _halfFPConfig : Q @ 55192 (size 8)
  ivar _singleFPConfig : Q @ 55200 (size 8)
  ivar _doubleFPConfig : Q @ 55208 (size 8)
  ivar _maxThreadsPerThreadgroup : {?="width"Q"height"Q"depth"Q} @ 55216 (size 24)
  ivar _maxThreadgroupMemoryLength : Q @ 55240 (size 8)
  ivar _rasterOrderGroupsSupported : c @ 55248 (size 1)
  ivar _readWriteTextureSupport : Q @ 55256 (size 8)
  ivar _argumentBuffersSupport : Q @ 55264 (size 8)
  ivar _targetDeviceInfo : {MTLTargetDeviceArch="deviceType"Q"driverVersion"I"extension"*} @ 55272 (size 24)
  ivar _targetDeviceExtension : * @ 55296 (size 8)
  ivar _targetDeviceArchitecture : @"MTLTargetDeviceArchitecture" @ 55304 (size 8)
  ivar _quadDataSharingSupported : c @ 55312 (size 1)
  ivar _pCommonCounterManager : ^{MTLIGCommonCounterManager=@I} @ 55320 (size 8)
  ivar _igCounterSets : @"NSArray" @ 55328 (size 8)
  ivar _globalMemoryBufferSize : I @ 55336 (size 4)
  ivar _globalMemoryBuffer : @"<MTLBuffer>" @ 55344 (size 8)
  ivar _globalMemoryBufferHeader : {?="totalAllocationSizeInBytes"I"objectGridDimensionsX"I"objectGridDimensionsY"I"objectGridDimensionsZ"I"scalingFactor"I"iterationIndex"I"meshVertexSize"I"meshMaxVertexCount"I"meshPrimitiveSize"I"meshMaxPrimitiveCount"I"pipelineOutputOffset"I"pipelineChildrenOffset"I"scanOutputOffset"I"meshGridDimensionsOffset"I"threadgroupOffsetsOffset"I"parentIndicesOffset"I"meshVerticesAndPrimitivesOffset"I"primitiveTopology"I"meshPrimitiveCountsOffset"I"meshPrimitivesCulledOffset"I"meshIndicesOffset"I"unused_1"I"meshPrefixSumOffset"I"outputIndicesOffset"I"drawIndirectArgumentsOffset"I"globalPrimitiveIDsOffset"I"vertexAmplificationCount"I"vertexAmplificationID"I"reservedForDriver"[4I]} @ 55352 (size 128)
  ivar m_AGPMInterface : ^{AGPMInterface=^^?} @ 55480 (size 8)
  ivar minimumState : I @ 55488 (size 4)
  ivar mediumState : I @ 55492 (size 4)
  ivar m_CurrentPerformanceState : q @ 55496 (size 8)
  ivar perfAssertionArray : @"NSMutableArray" @ 55504 (size 8)
  ivar powerStateMutex : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 55512 (size 64)
  ivar _architecture : @"MTLArchitecture" @ 55576 (size 8)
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
  instance methods (173):
    - dealloc  : v16@0:8  imp=0x7ffb000a8861
    - .cxx_destruct  : v16@0:8  imp=0x7ffb000afbee
    - .cxx_construct  : @16@0:8  imp=0x7ffb000afc39
    - vendorName  : @16@0:8  imp=0x7ffb000a816a
    - newCommandQueue  : @16@0:8  imp=0x7ffb000a889f
    - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb000ae79d
    - tileSizeWithSparsePageSize:textureType:pixelFormat:sampleCount:  : {?=QQQ}48@0:8q16Q24Q32Q40  imp=0x7ffb000aeb97
    - architecture  : @16@0:8  imp=0x7ffb000afb08
    - areBarycentricCoordsSupported  : c16@0:8  imp=0x7ffb000aafb5
    - areProgrammableSamplePositionsSupported  : c16@0:8  imp=0x7ffb000ae882
    - areRasterOrderGroupsSupported  : c16@0:8  imp=0x7ffb000ae8ae
    - argumentBuffersSupport  : Q16@0:8  imp=0x7ffb000afbcc
    - copyIOSurfaceSharedTextureProperties:  : @24@0:8@16  imp=0x7ffb000aac0f
    - counterSets  : @16@0:8  imp=0x7ffb000aefb3
    - currentPerformanceState  : q16@0:8  imp=0x7ffb000af8ea
    - doubleFPConfig  : Q16@0:8  imp=0x7ffb000afb89
    - familyName  : @16@0:8  imp=0x7ffb000a817b
    - featureProfile  : Q16@0:8  imp=0x7ffb000afae6
    - halfFPConfig  : Q16@0:8  imp=0x7ffb000afb67
    - heapBufferSizeAndAlignWithLength:options:  : {?=QQ}32@0:8Q16Q24  imp=0x7ffb000acfbf
    - heapTextureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ffb000aceff
    - indirectArgumentBufferCapabilities  : {IndirectArgumentBufferCapabilities=b1b1b1b29}16@0:8  imp=0x7ffb000ad4b0
    - indirectArgumentBufferDecodingData  : @16@0:8  imp=0x7ffb000ad1ea
    - isASTCPixelFormatsSupported  : c16@0:8  imp=0x7ffb000ace97
    - isDepth24Stencil8PixelFormatSupported  : c16@0:8  imp=0x7ffb000afaf7
    - isFramebufferReadSupported  : c16@0:8  imp=0x7ffb000ace9f
    - isMagicMipmapSupported  : c16@0:8  imp=0x7ffb000afb56
    - isQuadDataSharingSupported  : c16@0:8  imp=0x7ffb000afbdd
    - isVendorSliceCompatibleWithDeploymentTarget:platform:sdkVersion:compilerPluginVersion:  : c32@0:8I16I20I24I28  imp=0x7ffb000afa82
    - maxPredicatedNestingDepth  : Q16@0:8  imp=0x7ffb000af64d
    - maxThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb000afb45
    - maxThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ffb000afb19
    - metalAssertionsEnabled  : c16@0:8  imp=0x7ffb000afb9a
    - minLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb000a8de4
    - minimumTextureBufferAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb000ae944
    - motionEstimatorCapabilities  : @16@0:8  imp=0x7ffb000a819d
    - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ffb000ad1b7
    - newBinaryLibraryWithOptions:url:error:  : @40@0:8Q16@24^@32  imp=0x7ffb000abe6a
    - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ffb000a89e6
    - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ffb000a8aff
    - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ffb000a8c68
    - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ffb000a8be2
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb000a8901
    - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ffb000a88cd
    - newCounterSampleBufferWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb000af3bc
    - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb000a8db1
    - newFence  : @16@0:8  imp=0x7ffb000ae843
    - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ffb000acfcd
    - newIndirectArgumentBufferLayoutWithStructType:  : @24@0:8@16  imp=0x7ffb000ad184
    - newIndirectCommandBufferWithDescriptor:maxCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb000ad4bb
    - newIndirectComputeCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb000ae810
    - newIndirectRenderCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb000ae76a
    - newPerformanceStateAssertion:error:  : @32@0:8q16^@24  imp=0x7ffb000af658
    - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ffb000af63a
    - newRenderPipelineStateWithTileDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb000abbed
    - newRenderPipelineStateWithTileDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb000abbdd
    - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb000abbf3
    - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb000abbe5
    - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb000aafd7
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb000a8e23
    - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ffb000aa764
    - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ffb000aaa1a
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb000abfb9
    - productName  : @16@0:8  imp=0x7ffb000a818c
    - readWriteTextureSupport  : Q16@0:8  imp=0x7ffb000afbbb
    - reserveResourceIndicesForResourceType:indices:indexCount:  : v40@0:8Q16^Q24Q32  imp=0x7ffb000ad214
    - resourcePatchingTypeForResourceType:  : Q24@0:8Q16  imp=0x7ffb000ad1f8
    - sampleTimestamps:gpuTimestamp:  : v32@0:8^Q16^Q24  imp=0x7ffb000af5dc
    - samplerReductionModeSupport  : Q16@0:8  imp=0x7ffb000a8e18
    - setIndirectArgumentBufferDecodingData:  : v24@0:8@16  imp=0x7ffb000ad1f2
    - setMetalAssertionsEnabled:  : v20@0:8c16  imp=0x7ffb000afbab
    - singleFPConfig  : Q16@0:8  imp=0x7ffb000afb78
    - sparseTexturesSupport  : Q16@0:8  imp=0x7ffb000aeb8f
    - sparseTileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ffb000aec37
    - supportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ffb000ae805
    - supportsCommandBufferJump  : c16@0:8  imp=0x7ffb000aafbd
    - supportsDynamicAttributeStride  : c16@0:8  imp=0x7ffb000ae8a3
    - supportsDynamicLibraries  : c16@0:8  imp=0x7ffb000aceb5
    - supportsFunctionPointers  : c16@0:8  imp=0x7ffb000acee9
    - supportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ffb000afa6c
    - supportsGlobalVariableRelocation  : c16@0:8  imp=0x7ffb000acecb
    - supportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ffb000acec0
    - supportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ffb000aced6
    - supportsInt64  : c16@0:8  imp=0x7ffb000ae898
    - supportsMeshShaders  : c16@0:8  imp=0x7ffb000acede
    - supportsPrimitiveType:  : c24@0:8Q16  imp=0x7ffb000aafc8
    - supportsProgrammableBlending  : c16@0:8  imp=0x7ffb000aceaa
    - supportsPullModelInterpolation  : c16@0:8  imp=0x7ffb000ae88d
    - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ffb000af632
    - supportsRayTracingGPUTableUpdateBuffers  : c16@0:8  imp=0x7ffb000afa77
    - supportsSampleCount:  : c24@0:8Q16  imp=0x7ffb000ace6c
    - supportsTLS  : c16@0:8  imp=0x7ffb000af642
    - targetDeviceArchitecture  : @16@0:8  imp=0x7ffb000abf9d
    - targetDeviceInfo  : ^{MTLTargetDeviceArch=QI*}16@0:8  imp=0x7ffb000abe99
    - freeVisibleFunctionKey:keySize:  : v32@0:8^v16Q24  imp=0x7ffb000abf89
    - freeComputeFunctionKey:keySize:  : v32@0:8^v16Q24  imp=0x7ffb000abd9e
    - compiler  : @16@0:8  imp=0x7ffb000a84eb
    - computeFunctionKeyWithComputePipelineDescriptor:options:keySize:  : ^v40@0:8@16Q24^Q32  imp=0x7ffb000abbf9
    - computeVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ffb000abdab
    - counters  : @16@0:8  imp=0x7ffb000aec70
    - fragmentFunctionKeyWithRenderPipelineDescriptor:options:previousStateVariant:fragmentKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb000ab88d
    - fragmentVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ffb000ab963
    - freeComputeLibraryKey:libraryKeySize:  : v32@0:8^v16Q24  imp=0x7ffb000abf0f
    - freeFragmentFunctionKey:fragmentKeySize:  : v32@0:8^v16Q24  imp=0x7ffb000ab956
    - freeMeshFunctionKey:meshKeySize:  : v32@0:8^v16Q24  imp=0x7ffb000ac0b7
    - freeObjectFunctionKey:objectKeySize:  : v32@0:8^v16Q24  imp=0x7ffb000ac04b
    - freeTranslatedDriverCompilerOptions:compilerOptionsSize:  : v32@0:8^*16Q24  imp=0x7ffb000ab6f5
    - freeVertexFunctionKey:vertexKeySize:  : v32@0:8^v16Q24  imp=0x7ffb000abb2f
    - getComputeFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb000ab738
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:forComputeVariant:  : v48@0:8^^Q16^^Q24^Q32@40  imp=0x7ffb000ac305
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:forVertexVariant:fragmentVariant:  : v56@0:8^^Q16^^Q24^Q32@40@48  imp=0x7ffb000ac0c4
    - getFragmentFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb000ab7ca
    - getIntersectionFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb000ab87b
    - getMeshFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb000ab81b
    - getObjectFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb000ab813
    - getVertexFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb000ab781
    - getVisibleFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb000ab823
    - initWithAcceleratorPort:  : @20@0:8I16  imp=0x7ffb000a8672
    - initialKernelCommandShmemSize  : I16@0:8  imp=0x7ffb000a84d5
    - initialSegmentListShmemSize  : I16@0:8  imp=0x7ffb000a84e0
    - libraryKeyWithComputePipelineDescriptor:options:keySize:  : ^v40@0:8@16Q24^Q32  imp=0x7ffb000abea9
    - llvmVersion  : i16@0:8  imp=0x7ffb000ae8bf
    - meshFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:meshKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb000ac058
    - newComputePipelineWithDescriptor:variant:  : @32@0:8@16@24  imp=0x7ffb000abde6
    - newRenderPipelineWithDescriptor:vertexVariant:fragmentVariant:  : @40@0:8@16@24@32  imp=0x7ffb000abb77
    - newTranslatedDriverCompilerOptions:compilerOptionsSize:  : ^*32@0:8@16^Q24  imp=0x7ffb000ab00a
    - objectFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:objectKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb000abfec
    - pipelinePerformanceStatisticsWithComputeVariant:compileTimeOutput:  : @32@0:8@16@24  imp=0x7ffb000accba
    - pipelinePerformanceStatisticsWithVertexVariant:fragmentVariant:vertexCompileTimeOutput:fragmentCompileTimeOutput:  : @48@0:8@16@24@32@40  imp=0x7ffb000ac4e1
    - vertexFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:vertexKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb000ab99e
    - vertexVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ffb000abb3c
    - visibleFunctionKey:withFunctionDescriptor:keySize:  : ^v40@0:8@16@24^Q32  imp=0x7ffb000abf23
    - newCNNConvolutionGradientWithDescriptor:convolutionData:  : @32@0:8@16^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}24  imp=0x7ffb000aeb4d
    - newCNNConvolutionWithDescriptor:convolutionData:  : @32@0:8@16^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}24  imp=0x7ffb000aea4b
    - newCNNDilatedPoolingMaxWithKernelWidth:kernelHeight:strideInPixelsX:strideInPixelsY:dilationRateX:dilationRateY:  : @64@0:8Q16Q24Q32Q40Q48Q56  imp=0x7ffb000aeb3d
    - newCNNNeuronWithNeuronType:neuronParameterA:neuronParameterB:neuronParameterC:  : @32@0:8i16f20f24f28  imp=0x7ffb000aeb45
    - newCNNPoolingAverageWithKernelWidth:kernelHeight:strideInPixelsX:strideInPixelsY:  : @48@0:8Q16Q24Q32Q40  imp=0x7ffb000aeae5
    - newCNNPoolingMaxWithKernelWidth:kernelHeight:strideInPixelsX:strideInPixelsY:  : @48@0:8Q16Q24Q32Q40  imp=0x7ffb000aea8d
    - newMatrixMultiplicationWithTransposeLeft:transposeRight:resultRows:resultColumns:interiorColumns:alpha:beta:  : @64@0:8c16c20Q24Q32Q40d48d56  imp=0x7ffb000ae975
    - newMatrixVectorMultiplicationWithTranspose:rows:columns:alpha:beta:  : @52@0:8c16Q20Q28d36d44  imp=0x7ffb000ae9e4
    - currentPowerState  : I16@0:8  imp=0x7ffb000af8c8
    - InitializeHeapArgs:index:blockSize:  : v32@0:8^{VendorNewTextureDataStruc={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}{?=[6[15{?=IIIISSSSSSSS(?=^{?}Q)}]]}{IntelResourceInfo=IIIIIIIIIIIIIIIIICC[1C]{?=b1b1b1b1b1b1b1b1}(?={?=b1b1b1b1b1b1b1b1b1b1}S)SI}}16I24I28  imp=0x7ffb000ae8ca
    - terminateDevice  : v16@0:8  imp=0x7ffb000a81a5
    - cleanupTextureInfo:  : v24@0:8^{VendorNewTextureDataStruc={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}{?=[6[15{?=IIIISSSSSSSS(?=^{?}Q)}]]}{IntelResourceInfo=IIIIIIIIIIIIIIIIICC[1C]{?=b1b1b1b1b1b1b1b1}(?={?=b1b1b1b1b1b1b1b1b1b1}S)SI}}16  imp=0x7ffb000ad177
    - closelibISAProfilerDynLibrary  : v16@0:8  imp=0x7ffb000ac4ac
    - fenceGroupPool  : ^{FenceGroupPool={FenceGroupList=^{FenceGroup}}{FenceGroupAllocationBlockList=^{FenceGroupAllocationBlock}}@}16@0:8  imp=0x7ffb000ae872
    - fixedHeapAllocator:  : ^v20@0:8I16  imp=0x7ffb000a8126
    - generateUUID256:archSubType:  : v28@0:8^{?=[32C]}16I24  imp=0x7ffb000a85d2
    - getCopyKernels  : ^{ChalKernels=I^{CHAL_DECODED_BINARY_INFO}}16@0:8  imp=0x7ffb000a8557
    - getGlobalMemoryBuffer  : @16@0:8  imp=0x7ffb000a84b4
    - getGlobalMemoryBuffer:  : @24@0:8^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16  imp=0x7ffb000a8413
    - getGlobalMemoryBufferHeader  : ^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16@0:8  imp=0x7ffb000a84c5
    - getMsaaCopyKernels  : ^{ChalKernels=I^{CHAL_DECODED_BINARY_INFO}}16@0:8  imp=0x7ffb000a857e
    - getSIPKernel  : ^{ChalKernels=I^{CHAL_DECODED_BINARY_INFO}}16@0:8  imp=0x7ffb000a85a8
    - getScratchPageGPUAddress  : Q16@0:8  imp=0x7ffb000a84fc
    - getUniqueID:  : Q20@0:8i16  imp=0x7ffb000a850d
    - getUniqueID:clampMax:  : Q28@0:8i16Q20  imp=0x7ffb000a852a
    - initializeComputeIndirectCommandBuffers  : v16@0:8  imp=0x7ffb000a7863
    - initializeDevice:sharedRef:  : B32@0:8^{__IOAccelDevice=}16^{__IOAccelShared=}24  imp=0x7ffb000a65e2
    - initializeFixedAllocators  : c16@0:8  imp=0x7ffb000a7921
    - initializeIndirectCommandBuffers  : c16@0:8  imp=0x7ffb000a788e
    - isBinaryFunctionPointersSupported  : c16@0:8  imp=0x7ffb000abfae
    - isValidPerfAssertionState:  : B20@0:8I16  imp=0x7ffb000af8a7
    - mutexLockForCmdBufJump  : v16@0:8  imp=0x7ffb000a8148
    - mutexUnlockForCmdBufJump  : v16@0:8  imp=0x7ffb000a8159
    - newTextureWithDescriptor:buffer:offset:bytesPerRow:  : @48@0:8@16@24Q32Q40  imp=0x7ffb000aaab2
    - newTiledTextureWithDescriptor:buffer:offset:bytesPerRow:  : @48@0:8@16@24Q32Q40  imp=0x7ffb000aae6b
    - openlibISAProfilerDynLibrary  : B16@0:8  imp=0x7ffb000ac3fb
    - removePerfAssertionObject:  : v24@0:8@16  imp=0x7ffb000af9bf
    - setPState:  : B24@0:8q16  imp=0x7ffb000af978
    - supportsBinaryFunctionPointers  : c16@0:8  imp=0x7ffb000acef4
    - textureInfoFromDescriptor:size:args:argsSize:hizQPitch:ssQPitch:  : v60@0:8@16^Q24^{VendorNewTextureDataStruc={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}{?=[6[15{?=IIIISSSSSSSS(?=^{?}Q)}]]}{IntelResourceInfo=IIIIIIIIIIIIIIIIICC[1C]{?=b1b1b1b1b1b1b1b1}(?={?=b1b1b1b1b1b1b1b1b1b1}S)SI}}32I40^I44^I52  imp=0x7ffb000ad118
    - tileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ffb000aebb0

## MTLIGAccelHeap : MTLIOAccelHeap

- address: 0x7ffb431a2340  ro: 0x7ffb40083198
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
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb0008b51e
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb0008b587
    - newBufferWithLength:options:atOffset:  : @40@0:8Q16Q24Q32  imp=0x7ffb0008b6d3
    - newTextureWithDescriptor:atOffset:  : @32@0:8@16Q24  imp=0x7ffb0008b7dc

## MTLIGAccelIndirectArgumentEncoder : MTLIOAccelIndirectArgumentEncoder

- address: 0x7ffb431a2700  ro: 0x7ffb4008c130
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
    - dealloc  : v16@0:8  imp=0x7ffb000d355e
    - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000d37a4
    - alignment  : Q16@0:8  imp=0x7ffb000d35d0
    - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ffb000d378d
    - encodedLength  : Q16@0:8  imp=0x7ffb000d35bf
    - setArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ffb000d35e1
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb000d35fb
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb000d3618
    - setComputePipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000d3822
    - setComputePipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000d383c
    - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000d37be
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000d370f
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000d3729
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000d3691
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000d36ab
    - setVisibleFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000d38a0
    - setVisibleFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000d38ba
    - initWithLayout:device:  : @32@0:8@16@24  imp=0x7ffb000d341f

## MTLIGAccelIndirectCommandBuffer : MTLIOAccelIndirectCommandBuffer

- address: 0x7ffb431a22a0  ro: 0x7ffb400828c8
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
    - dealloc  : v16@0:8  imp=0x7ffb00088857
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb00088886
    - resourceIndex  : Q16@0:8  imp=0x7ffb00088897
    - initWithBuffer:descriptor:maxCommandCount:  : @40@0:8@16@24Q32  imp=0x7ffb000887e9

## MTLIGAccelIndirectComputeCommandEncoder : NSObject

- address: 0x7ffb431a2390  ro: 0x7ffb40083628
- instance size: 264  ivar start: 16  flags: 0x0
  ivar _header : {sIGICBComputeHeader="common"{sIndirectCommandBufferDebugHeader="headerSize"Q"commandTypes"I"inheritPipelineState"C"inheritBuffers"C"maxVertexBufferBindCount"C"maxFragmentBufferBindCount"C"maxKernelBufferBindCount"C"maxObjectBufferBindCount"C"maxMeshBufferBindCount"C"supportRayTracing"C"supportDynamicAttributeStride"C"maxKernelThreadgroupMemoryBindCount"C"maxObjectThreadgroupMemoryBindCount"C"maxCount"Q}"id"Q"headerSize"I"bufferSize"I"gpuAddress"Q"maxTotalThreadsPerThreadGroup"I""{?="type"b1"inheritPipelineState"b1"inheritArguments"b1"supportsNonUniformDispatch"b1"WaStallBeforePostSyncOpOnGPGPU"b1"WaAtomicFlushOnInterfaceDescriptor"b1"WaVFEStateAfterPipeControlwithMediaStateClear"b1"telemetry"b1"gtpin"b1"hasDynamicStride"b1""b22}"maxCount"I"maxKernelBindingIndex"I"commandTypes"I"encodeStatus"I"optimizeStatus"I"executionOffset"I"commandHeaderOffset"I"commandHeaderStride"I"commandHeaderSize"I"preambleOffset"I"preambleSize"I"commandOffset"I"commandSize"I"commandStride"I"commandErrorOffset"I"sshBaseOffset"I"sshSize"I"sshBTECount"I"dsbCmdHeaderOffset"I"dshBaseOffset"I"dshSize"I"dshIABSamplerHeapBaseOffset"I"dshIABSamplerHeapSize"I"dshIDTablesBaseOffset"I"dshIDTablesTotalSize"I"dshIDTableCount"I"dshIDTableSize"I"dshIDTableEntrySize"I"dshDataBaseOffset"I"dshPerCommandDataSize"I"dshTotalDataSize"I"scratchPageAddress"Q"initMediaIDLoads"I"lastPatchedEndIndex"I"dshAllocatorID"Q} @ 16 (size 224)
  ivar _device : @"MTLIGAccelDevice" @ 240 (size 8)
  ivar _buffer : @"MTLIGAccelBuffer" @ 248 (size 8)
  ivar _commandList : ^@ @ 256 (size 8)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ffb000909b6
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ffb00090a6c
    - initWithBuffer:device:  : @32@0:8@16@24  imp=0x7ffb000908ac
    - objectAtIndexSubscript:  : @24@0:8Q16  imp=0x7ffb00090b26

## MTLIGAccelIndirectRenderCommandEncoder : NSObject

- address: 0x7ffb431a21b0  ro: 0x7ffb40081010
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
    - dealloc  : v16@0:8  imp=0x7ffb0007e3c2
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ffb0007e488
    - initWithBuffer:device:  : @32@0:8@16@24  imp=0x7ffb0007e306
    - objectAtIndexSubscript:  : @24@0:8Q16  imp=0x7ffb0007e542

## MTLIGAccelParallelRenderCommandEncoder : MTLIOAccelParallelRenderCommandEncoder

- address: 0x7ffb431a2bb0  ro: 0x7ffb40091eb0
- instance size: 483  ivar start: 232  flags: 0x4
  ivar intelCommandbuffer : {IntelCommandBuffer="m_dataBuffer"{Buffer="pStartPtr"Q"pCurrentPtr"Q"pEndPtr"Q"GPUoffset"Q"gpuAddress"Q"guardSize"I"startOffset"I}"m_sidebandBuffer"{Buffer="pStartPtr"Q"pCurrentPtr"Q"pEndPtr"Q"GPUoffset"Q"gpuAddress"Q"guardSize"I"startOffset"I}"m_sampleBuffer"{Buffer="pStartPtr"Q"pCurrentPtr"Q"pEndPtr"Q"GPUoffset"Q"gpuAddress"Q"guardSize"I"startOffset"I}"m_IOAFResourceList"^{IOAccelResourceList}"m_MTLResourceList"@"MTLResourceList""m_MTLPrivateResourceList"@"MTLResourceList""m_MTLCommandBuffer"@"MTLIOAccelCommandBuffer""m_MTLCommandBufferStorage"^{MTLIOAccelCommandBufferStorage}"m_engineID"i"m_segmentSplitThreshold"Q"m_channel"(IntelSegmentResourceFlags=""{?="isWritten"b1"isSimultaneousReadWrite"b1"Channel"b2"isKMDOperation"b1"isInternal"b1}"value"S)"m_sampleBufferResourceListID"I"m_pResolveOptions"^{sResolveOptions}"m_pResolveResources"^{sResolveResources}} @ 232 (size 224)
  ivar mainRenderPassDescriptor : @"MTLRenderPassDescriptor" @ 456 (size 8)
  ivar loadRenderPassDescriptor : @"MTLRenderPassDescriptor" @ 464 (size 8)
  ivar storeRenderPassDescriptor : @"MTLRenderPassDescriptor" @ 472 (size 8)
  ivar hasLoad : c @ 480 (size 1)
  ivar hasStore : c @ 481 (size 1)
  ivar _separateCommits : c @ 482 (size 1)
  property separateCommits : Tc,V_separateCommits
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (13):
    - dealloc  : v16@0:8  imp=0x7ffb00123ba9
    - .cxx_destruct  : v16@0:8  imp=0x7ffb00124105
    - .cxx_construct  : @16@0:8  imp=0x7ffb00124116
    - separateCommits  : c16@0:8  imp=0x7ffb001240e4
    - endEncoding  : v16@0:8  imp=0x7ffb0012398b
    - renderCommandEncoder  : @16@0:8  imp=0x7ffb001237cc
    - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb00123855
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb00123c38
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb00123c90
    - setSeparateCommits:  : v20@0:8c16  imp=0x7ffb001240f5
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb00123ccc
    - initWithCommandBuffer:descriptor:  : @32@0:8@16@24  imp=0x7ffb001238f1
    - generateRenderPassDescriptors:  : v24@0:8@16  imp=0x7ffb00123d08

## MTLIGAccelRenderCommandEncoder : MTLIOAccelRenderCommandEncoder

- address: 0x7ffb431a27a0  ro: 0x7ffb4008cee8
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
    - dealloc  : v16@0:8  imp=0x7ffb000d68d1
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb000dc02d
    - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ffb000d8244
    - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000db759
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb000d6aee
    - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ffb000db975
    - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000dc4aa
    - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ffb000d9633
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb000db841
    - addSplitHandler:  : v24@0:8@?16  imp=0x7ffb000dac57
    - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ffb000db76b
    - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ffb000db3d0
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ffb000db174
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ffb000da0db
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ffb000d9e93
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb000da546
    - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ffb000da9bf
    - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb000dcc35
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffb000dd0e1
    - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb000dce8b
    - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ffb000daf47
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ffb000dacfd
    - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ffb000da7a2
    - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ffb000d9c6d
    - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ffb000d9a45
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb000da319
    - endEncoding  : v16@0:8  imp=0x7ffb000d695f
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb000dbcee
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb000dba39
    - isMemorylessRender  : c16@0:8  imp=0x7ffb000dbf92
    - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ffb000daccb
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb000dbfa0
    - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ffb000d9378
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb000d9690
    - setCullMode:  : v24@0:8Q16  imp=0x7ffb000d809c
    - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ffb000d8109
    - setDepthClipMode:  : v24@0:8Q16  imp=0x7ffb000d8172
    - setDepthStencilState:  : v24@0:8@16  imp=0x7ffb000d93e5
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb000d9714
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb000d8814
    - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb000d8a7c
    - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb000d8909
    - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb000d8b10
    - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000d8f38
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb000d91f3
    - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb000d926a
    - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000d9063
    - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000d8c67
    - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ffb000dbf9a
    - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000d8da3
    - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ffb000d8048
    - setLineWidth:  : v20@0:8f16  imp=0x7ffb000dabf7
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb000dc329
    - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb000dc351
    - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb000dc374
    - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb000dc301
    - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000dc487
    - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb000dc517
    - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb000dc53a
    - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000dc3f7
    - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000dc41a
    - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb000dc052
    - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb000dc072
    - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb000dc008
    - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000dc17c
    - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb000dc206
    - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb000dc226
    - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000dc19c
    - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000dc0f2
    - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000dc112
    - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb000dc2e1
    - setPrimitiveRestartEnabled:index:  : v28@0:8c16Q20  imp=0x7ffb000d9a25
    - setProvokingVertexMode:  : v24@0:8Q16  imp=0x7ffb000d981c
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb000d6ad6
    - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ffb000d83ab
    - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ffb000d95f0
    - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ffb000d95b3
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb000d9798
    - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ffb000db61b
    - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ffb000db6ee
    - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb000db771
    - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb000db735
    - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb000db73b
    - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb000db741
    - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb000db72f
    - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000db753
    - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb000db75f
    - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb000db765
    - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000db747
    - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000db74d
    - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ffb000d8776
    - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ffb000d8096
    - setVertexAmplificationMode:value:  : v32@0:8Q16Q24  imp=0x7ffb000dc002
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb000d7650
    - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb000d6d74
    - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb000d78f4
    - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb000d7757
    - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb000d6bf7
    - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb000d6e0e
    - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb000d798b
    - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000d7144
    - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb000d7355
    - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb000d7471
    - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000d720d
    - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000d6fb4
    - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000d7048
    - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ffb000d7b2c
    - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ffb000d7f52
    - textureBarrier  : v16@0:8  imp=0x7ffb000dac5d
    - tileHeight  : Q16@0:8  imp=0x7ffb000dd333
    - tileWidth  : Q16@0:8  imp=0x7ffb000dd322
    - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ffb000db777
    - useHeap:  : v24@0:8@16  imp=0x7ffb000db829
    - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ffb000db9b4
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb000db7ad
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffb000db89c
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb000db7c8
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb000db8e1
    - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ffb000db792
    - getUserRequestedSampleLocations  : Q16@0:8  imp=0x7ffb000dd44a
    - drawMeshThreadgroups:  : v40@0:8{?=QQQ}16  imp=0x7ffb000dc5f8
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb000dc801
    - drawMeshThreads:  : v40@0:8{?=QQQ}16  imp=0x7ffb000dca2c
    - getEncoderType  : i16@0:8  imp=0x7ffb000dd344
    - getSampleListHeadTail  : ^{TelemetryEncoderNode=^{TelemetryEncoderNode}II^{TelemetrySampleList}^{TelemetrySampleList}}16@0:8  imp=0x7ffb000dd435
    - getTelemetryPointer  : ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{IntelCommandBuffer}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8  imp=0x7ffb000dd34f
    - initWithCommandBuffer:descriptor:stateDescriptor:  : @40@0:8@16@24^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b3})}32  imp=0x7ffb000d6622
    - memoryBarrierWithResources:count:afterStage:beforeStage:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb000dace2
    - setTriangleFillMode:backFill:  : v32@0:8Q16Q24  imp=0x7ffb000d86d9
    - telemetrySample:syncBefore:sampleNow:  : v32@0:8^v16I24I28  imp=0x7ffb000dd363

## MTLIGAccelTexture : MTLIOAccelTexture

- address: 0x7ffb431a2430  ro: 0x7ffb40084820
- instance size: 4624  ivar start: 576  flags: 0x4
  ivar m_Info : {MTLIGAccelTextureInfo="hwSurfaceState"{SGfxRenderSurfaceState=""(?=""{?="Overridden381"b6"MediaBoundaryPixelMode"b2"RenderCacheReadWriteMode"b1"SamplerL2BypassModeDisable"b1"VerticalLineStrideOffset"b1"VerticalLineStride"b1"TileMode"b2"SurfaceHorizontalAlignment"b2"SurfaceVerticalAlignment"b2"SurfaceFormat"b9"Astc_Enable"b1"SurfaceArray"b1"SurfaceType"b3"SurfaceQpitch"b15"Reserved395"b4"BaseMipLevel"b5"Reserved397"b1"MemoryObjectControlState_IndexToMocsTables"b6"Reserved399"b1"Width"b14"Reserved401"b2"Height"b14"Reserved403"b2"SurfacePitch"b18"Reserved405"b3"Depth"b11"Overridden407"[1I]"MipCount"b4"SurfaceMinLod"b4"MipTailStartLod"b4"Reserved411"b2"CoherencyType"b1"Reserved413"b3"TiledResourceMode"b2"EwaDisableForCube"b1"YOffset"b3"Reserved417"b1"XOffset"b7"Overridden419"b15"Reserved420"b1"Overridden421"b16"ResourceMinLod"b12"Reserved423"b4"ShaderChannelSelectAlpha"b3"ShaderChannelSelectBlue"b3"ShaderChannelSelectGreen"b3"ShaderChannelSelectRed"b3"Reserved428"b2"MemoryCompressionEnable"b1"MemoryCompressionMode"b1"SurfaceBaseAddress"b64"QuiltWidth"b5"QuiltHeight"b5"Reserved434"b2"Overridden435"b52"Overridden436"[4I]}""{?="CubeFaceEnablePositiveZ"b1"CubeFaceEnableNegativeZ"b1"CubeFaceEnablePositiveY"b1"CubeFaceEnableNegativeY"b1"CubeFaceEnablePositiveX"b1"CubeFaceEnableNegativeX"b1"Overridden445"b26"Overridden446"[15I]}""{?="Reserved449"b6"Overridden450"b26"Overridden451"[15I]}""{?="Overridden454"[4I]"MultisamplePositionPaletteIndex"b3"NumberOfMultisamples"b3"MultisampledSurfaceStorageFormat"b1"RenderTargetViewExtent"b11"MinimumArrayElement"b11"RenderTargetAndSampleUnormRotation"b2"Reserved461"b1"Overridden462"[11I]}""{?="Overridden465"[4I]"Reserved466"b32"Overridden467"[11I]}""{?="Overridden470"[6I]"AuxiliarySurfaceMode"b3"AuxiliarySurfacePitch"b9"Reserved473"b3"Overridden474"b1"AuxiliarySurfaceQpitch"b15"Reserved476"b1"Overridden477"[9I]}""{?="Overridden480"[6I]"YOffsetForUOrUvPlane"b14"Reserved482"b1"Overridden483"b1"XOffsetForUOrUvPlane"b14"Reserved485"b1"SeparateUvPlaneEnable"b1"Overridden487"[3I]"Overridden488"b32"YOffsetForVPlane"b14"Reserved490"b2"XOffsetForVPlane"b14"Reserved492"b2"Overridden493"[4I]}""{?="Overridden496"[10I]"Overridden497"b12"AuxiliarySurfaceBaseAddress"b52"Overridden499"[4I]}""{?="Overridden502"[10I]"Overridden503"b21"AuxiliaryTableIndexForMediaCompressedSurface"b11"Overridden505"b32"Overridden506"[4I]}""{?="Overridden509"[12I]"RedClearColor"b32"GreenClearColor"b32"BlueClearColor"b32"AlphaClearColor"b32}""{?="Overridden516"[12I]"Reserved517"b32"Overridden518"[3I]}""{?="Overridden521"[12I]"HierarchicalDepthClearValue"f"Reserved523"b32"Reserved524"b32"Reserved525"b32})}"hwSurfaceStateTarget"{SGfxRenderSurfaceState=""(?=""{?="Overridden381"b6"MediaBoundaryPixelMode"b2"RenderCacheReadWriteMode"b1"SamplerL2BypassModeDisable"b1"VerticalLineStrideOffset"b1"VerticalLineStride"b1"TileMode"b2"SurfaceHorizontalAlignment"b2"SurfaceVerticalAlignment"b2"SurfaceFormat"b9"Astc_Enable"b1"SurfaceArray"b1"SurfaceType"b3"SurfaceQpitch"b15"Reserved395"b4"BaseMipLevel"b5"Reserved397"b1"MemoryObjectControlState_IndexToMocsTables"b6"Reserved399"b1"Width"b14"Reserved401"b2"Height"b14"Reserved403"b2"SurfacePitch"b18"Reserved405"b3"Depth"b11"Overridden407"[1I]"MipCount"b4"SurfaceMinLod"b4"MipTailStartLod"b4"Reserved411"b2"CoherencyType"b1"Reserved413"b3"TiledResourceMode"b2"EwaDisableForCube"b1"YOffset"b3"Reserved417"b1"XOffset"b7"Overridden419"b15"Reserved420"b1"Overridden421"b16"ResourceMinLod"b12"Reserved423"b4"ShaderChannelSelectAlpha"b3"ShaderChannelSelectBlue"b3"ShaderChannelSelectGreen"b3"ShaderChannelSelectRed"b3"Reserved428"b2"MemoryCompressionEnable"b1"MemoryCompressionMode"b1"SurfaceBaseAddress"b64"QuiltWidth"b5"QuiltHeight"b5"Reserved434"b2"Overridden435"b52"Overridden436"[4I]}""{?="CubeFaceEnablePositiveZ"b1"CubeFaceEnableNegativeZ"b1"CubeFaceEnablePositiveY"b1"CubeFaceEnableNegativeY"b1"CubeFaceEnablePositiveX"b1"CubeFaceEnableNegativeX"b1"Overridden445"b26"Overridden446"[15I]}""{?="Reserved449"b6"Overridden450"b26"Overridden451"[15I]}""{?="Overridden454"[4I]"MultisamplePositionPaletteIndex"b3"NumberOfMultisamples"b3"MultisampledSurfaceStorageFormat"b1"RenderTargetViewExtent"b11"MinimumArrayElement"b11"RenderTargetAndSampleUnormRotation"b2"Reserved461"b1"Overridden462"[11I]}""{?="Overridden465"[4I]"Reserved466"b32"Overridden467"[11I]}""{?="Overridden470"[6I]"AuxiliarySurfaceMode"b3"AuxiliarySurfacePitch"b9"Reserved473"b3"Overridden474"b1"AuxiliarySurfaceQpitch"b15"Reserved476"b1"Overridden477"[9I]}""{?="Overridden480"[6I]"YOffsetForUOrUvPlane"b14"Reserved482"b1"Overridden483"b1"XOffsetForUOrUvPlane"b14"Reserved485"b1"SeparateUvPlaneEnable"b1"Overridden487"[3I]"Overridden488"b32"YOffsetForVPlane"b14"Reserved490"b2"XOffsetForVPlane"b14"Reserved492"b2"Overridden493"[4I]}""{?="Overridden496"[10I]"Overridden497"b12"AuxiliarySurfaceBaseAddress"b52"Overridden499"[4I]}""{?="Overridden502"[10I]"Overridden503"b21"AuxiliaryTableIndexForMediaCompressedSurface"b11"Overridden505"b32"Overridden506"[4I]}""{?="Overridden509"[12I]"RedClearColor"b32"GreenClearColor"b32"BlueClearColor"b32"AlphaClearColor"b32}""{?="Overridden516"[12I]"Reserved517"b32"Overridden518"[3I]}""{?="Overridden521"[12I]"HierarchicalDepthClearValue"f"Reserved523"b32"Reserved524"b32"Reserved525"b32})}"hwDepthBufferState"{SGfx3dStateDepthBuffer="DWordLength"b8""b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubType"b2"CommandType"b3"SurfacePitch"b18"SurfaceFormat"b3""b1"HierarchicalDepthBufferEnable"b1""b4"StencilWriteEnable"b1"DepthWriteEnable"b1"SurfaceType"b3"SurfaceBaseAddress"b48""b16"Lod"b4"Width"b14"Height"b14""b1"DepthBufferObjectControlState_IndexToMocsTables"b6""b3"MinimumArrayElement"b11"Depth"b11""b26"MipTailStartLOD"b4"TiledResourceMode"b2"SurfaceQpitch"b15""b6"RenderTargetViewExtent"b11}"clearRequirements"[15{sClearRequirements=""(?=""{?=""b3"isTiled"b1"isMSAA"b1"isMCS"b1"isHiZ"b1"isLODAndSlice0"b1"isColorByteAlign8"b1"isColorByteAlign16"b1"isDepthAligned"b1"isSingleLayer"b1"isFastClearFormat"b1"isFastClearFormatSRGB"b1"isFastDepthClearFormat"b1"canSampleCCS"b1}"value"S)}]"HWPixelFormat"i"vramRowBytes"I"sysRowBytes"I"surfaceHeight"I"tileMode"I"bytesPerTexel"I"hizQPitch"I"hiz_offset"I"hiz_pitch"I"ss_offset"I"ss_width"I"ss_height"I"ss_pitch"I"ssQPitch"I"sd_offset"I"sd_pitch"I"ccs_offset"I"ccs_pitch"I"ccs_qpitch"I"combinedSurfaceHeight"I"blitWidth"I"blitHeight"I"formatInfo"{MTLPixelFormatInfo="name"*"flags"I"castClass"Q"type"(?="normal"{MTLNormalPixelFormatInfo="pixelBytes"Q"componentCount"C"alignment"C"pixelBytesRender"Q"pixelBytesRenderMSAA"Q}"compressed"{MTLCompressedPixelFormatInfo="blockBytes"Q"blockWidth"Q"blockHeight"Q"blockDepth"Q})}"clientSharedROPrivate"^{IOAccelClientSharedROPrivate}"pRootTexture"@"MTLIGAccelTexture""topLevelResourceID"Q"relativeLevel"S"relativeLevelRange"S"relativeSlice"S"relativeSliceRange"S"cacheId"Q"IGResourceId"Q"bindlessId"Q"resourceOffset"Q"planeOffset"Q"bindlessOffset"I""{?="hasCCS"b1"isCubemap"b1"canCacheOffsets"b1"canUseSWSwizzle"b1"validTarget"b1"validClearReq"b1"isTexView"b1"iosurfaceDisplayable"b1"isDisplayRC"b1"isMagicMipMap"b1"canSampleHiZ"b1"allowRenderCompression"b1"hasEDRAM"b1"needsHiZInit"b1"rccHangDisableMCSTexture"b1"isSubresource"b1"needKMDTracking"b1"isStrideTexture"b1"isTextureWriteable"b1}""(?=""{?="isCompressed"b1"isASTC"b1"isArray"b1"is2D"b1"is3D"b1"hasDepth"b1"hasHiZ"b1"hasStencil"b1"isDepthView"b1"isStencilView"b1}"resourceProps"S)"pad"S"fastClearMCS"{?="clearRectWidth"I"clearRectHeight"I"qpitch"I"pitch"I"offset"I}"textureHeader"{?="maps"[6[15{?="gtt_offset"I"vram_offset"I"gtt_rowbytes"I"vram_rowbytes"I"w"S"h"S"w_uncompressed"S"h_uncompressed"S"depth"S"bpp"S"pixel_fmt"S"tile_mode"S""(?="offsetData"^{?}"offsetDataAddr"Q)}]]}} @ 576 (size 4040)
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
  instance methods (39):
    - dealloc  : v16@0:8  imp=0x7ffb00092958
    - .cxx_construct  : @16@0:8  imp=0x7ffb0009873c
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb00092930
    - getBytes:bytesPerRow:bytesPerImage:fromRegion:mipmapLevel:slice:  : v104@0:8^v16Q24Q32{?={?=QQQ}{?=QQQ}}40Q88Q96  imp=0x7ffb00094668
    - getBytes:bytesPerRow:fromRegion:mipmapLevel:  : v88@0:8^v16Q24{?={?=QQQ}{?=QQQ}}32Q80  imp=0x7ffb00095621
    - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ffb000956a7
    - newTextureViewWithPixelFormat:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb000957c0
    - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ffb000956da
    - newTextureViewWithPixelFormat:textureType:levels:slices:resourceIndex:  : @72@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48Q64  imp=0x7ffb00095802
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ffb0009574b
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @76@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64Q68  imp=0x7ffb00095877
    - replaceRegion:mipmapLevel:slice:withBytes:bytesPerRow:bytesPerImage:  : v104@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72r^v80Q88Q96  imp=0x7ffb00094c5f
    - replaceRegion:mipmapLevel:withBytes:bytesPerRow:  : v88@0:8{?={?=QQQ}{?=QQQ}}16Q64r^v72Q80  imp=0x7ffb00095663
    - resourceIndex  : Q16@0:8  imp=0x7ffb0009872b
    - initWithDevice:descriptor:iosurface:plane:field:args:argsSize:  : @60@0:8@16@24^{__IOSurface=}32I40I44^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}48I56  imp=0x7ffb0009304d
    - initWithDevice:descriptor:sysMemSize:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  : @76@0:8@16@24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72  imp=0x7ffb00092a55
    - initWithDevice:surface:buffer:args:argsSize:returnData:returnDataSize:  : @56@0:8@16I24I28^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40^{IOAccelGetResourceInfoReturnData=ISSQQQCCCCCC[2C]I[0Q]}44I52  imp=0x7ffb00093657
    - initWithTexture:pixelFormat:  : @32@0:8@16Q24  imp=0x7ffb000939b3
    - initWithTexture:pixelFormat:textureType:levels:slices:  : @72@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56  imp=0x7ffb00093a2e
    - initWithTexture:pixelFormat:textureType:levels:slices:swizzle:  : @76@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56{?=CCCC}72  imp=0x7ffb00093a85
    - fixedHeapOffset  : I16@0:8  imp=0x7ffb00098444
    - fixedHeapOffsetAtIndex:  : I24@0:8Q16  imp=0x7ffb00098548
    - generateClearRequirements  : v16@0:8  imp=0x7ffb00097577
    - generateDepthBufferState  : v16@0:8  imp=0x7ffb000972aa
    - generateSurfaceStateTarget  : v16@0:8  imp=0x7ffb00096da6
    - hasFixedHeapOffset  : I16@0:8  imp=0x7ffb0009852e
    - initWithBuffer:descriptor:device:sysMemOffset:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:isStrideTexture:  : @88@0:8@16@24@32Q40Q48Q56Q64^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}72I80c84  imp=0x7ffb0009401f
    - initWithDevice:descriptor:iosurface:plane:field:hizQPitch:ssQPitch:args:argsSize:  : @68@0:8@16@24^{__IOSurface=}32I40I44I48I52^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}56I64  imp=0x7ffb000935e1
    - initWithDevice:descriptor:sysMemSize:sysMemRowBytes:vidMemSize:vidMemRowBytes:hizQPitch:ssQPitch:args:argsSize:  : @84@0:8@16@24Q32Q40Q48Q56I64I68^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}72I80  imp=0x7ffb00092fc8
    - initWithHeap:resource:offset:length:device:descriptor:args:argsSize:hizQPitch:ssQPitch:  : @84@0:8@16@24Q32Q40@48@56^{VendorNewTextureDataStruc={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}{?=[6[15{?=IIIISSSSSSSS(?=^{?}Q)}]]}{IntelResourceInfo=IIIIIIIIIIIIIIIIICC[1C]{?=b1b1b1b1b1b1b1b1}(?={?=b1b1b1b1b1b1b1b1b1b1}S)SI}}64I72I76I80  imp=0x7ffb00097e64
    - initWithTexture:pixelFormat:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ffb00093eda
    - initWithTexture:pixelFormat:textureType:levels:slices:resourceIndex:  : @80@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56Q72  imp=0x7ffb00093f58
    - initWithTexture:pixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @84@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56{?=CCCC}72Q76  imp=0x7ffb00093fc8
    - initializeCCSState:descPriv:texData:  : v40@0:8@16r^{MTLTextureDescriptorPrivate=QQQQQQQQcQccIcQ(?=QQ)QQccQQQqQQQQ}24r^v32  imp=0x7ffb00097a20
    - initializeHWSurfaceState  : v16@0:8  imp=0x7ffb000958f5
    - lockForCPUAccess:readOnly:  : Q28@0:8^I16c24  imp=0x7ffb000945d1
    - resolveCCS:slice:waitForCompletion:  : c36@0:8Q16Q24c32  imp=0x7ffb00097baa
    - subresourceID  : Q16@0:8  imp=0x7ffb00098708
    - unlockForCPUAccess:readOnly:  : c24@0:8I16c20  imp=0x7ffb00094625

## MTLIGAccelVisibleFunctionTable : MTLIOAccelVisibleFunctionTable

- address: 0x7ffb431a2570  ro: 0x7ffb40085cf0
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
    - dealloc  : v16@0:8  imp=0x7ffb000a60b6
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb000a63f7
    - buffer  : @16@0:8  imp=0x7ffb000a63c4
    - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb000a639e
    - bufferOffset  : Q16@0:8  imp=0x7ffb000a63d5
    - globalBuffer  : @16@0:8  imp=0x7ffb000a62e1
    - globalBufferOffset  : Q16@0:8  imp=0x7ffb000a6303
    - gpuAddress  : Q16@0:8  imp=0x7ffb000a63b3
    - resourceIndex  : Q16@0:8  imp=0x7ffb000a6408
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb000a61a4
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb000a61d1
    - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ffb000a6109
    - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000a6143
    - setGlobalBuffer:  : v24@0:8@16  imp=0x7ffb000a62f2
    - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ffb000a6314
    - setValue:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb000a6325
    - setValue:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ffb000a6349
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb000a6245
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb000a627f
    - indirectionIndex  : Q16@0:8  imp=0x7ffb000a63e6
    - initWithDescriptor:device:  : @32@0:8@16@24  imp=0x7ffb000a5c78

## MTLIGComputePipelineState : _MTLComputePipelineState

- address: 0x7ffb431a2a20  ro: 0x7ffb40090210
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
    - dealloc  : v16@0:8  imp=0x7ffb0010ef97
    - .cxx_destruct  : v16@0:8  imp=0x7ffb00115a51
    - .cxx_construct  : @16@0:8  imp=0x7ffb00115aac
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb00115a2f
    - allocatedSize  : Q16@0:8  imp=0x7ffb0011036f
    - descriptor  : @16@0:8  imp=0x7ffb001159eb
    - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb00114c78
    - getComputeKernelTelemetryID  : I16@0:8  imp=0x7ffb00110380
    - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb00115a0d
    - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb00114e8b
    - resourceIndex  : Q16@0:8  imp=0x7ffb00115a40
    - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb001159fc
    - threadExecutionWidth  : Q16@0:8  imp=0x7ffb00115a1e
    - initWithDevice:pipelineStateDescriptor:  : @32@0:8@16@24  imp=0x7ffb0010ed60
    - allowFixedHeap:  : c24@0:8^v16  imp=0x7ffb001106e9
    - storeCompilerOutput:descriptor:  : c32@0:8@16@24  imp=0x7ffb0010f47b
    - processGlobalBindingsVariables:  : v24@0:8^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}16  imp=0x7ffb00112adf
    - addMainFunctionsToFixedHeap  : c16@0:8  imp=0x7ffb00114417
    - addToFixedHeap:fixedOffsets:fixedSizes:hasFixedOffset:hasVisibleFunctions:hasFunctionPtrCall:  : c64@0:8^^{CHAL_DECODED_BINARY_INFO}16^I24^I32^B40^B48^B56  imp=0x7ffb0011421b
    - allocateDecodedFunctionLibaryData:parentData:parentCount:  : ^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}32@0:8I16^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}20I28  imp=0x7ffb001104b2
    - allocateSymbolMaps  : c16@0:8  imp=0x7ffb00110388
    - buildLinkNodeResources  : c16@0:8  imp=0x7ffb00112bf8
    - buildLinkNodesWithLibraries:nextOffset:  : c28@0:8I16^I20  imp=0x7ffb00112434
    - buildLinkNodesWithVariant:  : c24@0:8@16  imp=0x7ffb001121ec
    - calculateGlobalVarRelocationBufferSize:  : I24@0:8@16  imp=0x7ffb001138fe
    - calculateHeapSpace:scratchSize:privateSize:  : c40@0:8^I16^I24^I32  imp=0x7ffb001127d2
    - calculateMaxMemoryInBinary:kernPrivateSize:funcPrivateSize:  : v40@0:8^v16^I24^I32  imp=0x7ffb001126ef
    - calculateMaxPrivateMemInLibraries:funcPrivateSize:  : v32@0:8^I16^I24  imp=0x7ffb00112625
    - createFunctionHandle:kernelHeapOffset:  : c28@0:8@16I24  imp=0x7ffb00114b95
    - decodeDynamicLibraries:  : c24@0:8@16  imp=0x7ffb00110d88
    - decodeFunctions:isDynamic:  : c28@0:8@16c24  imp=0x7ffb00114673
    - decodeMainFunctionSymbols  : c16@0:8  imp=0x7ffb00114495
    - dumpNodesWithString:  : v24@0:8r*16  imp=0x7ffb001138f8
    - findMainEntryPointWithVariant:  : ^^{CHAL_DECODED_BINARY_INFO}24@0:8@16  imp=0x7ffb001121d5
    - findSymbolInFunctionLibraries:simdWidth:symbolEntry:libraryIndex:modulePtr:  : ^v52@0:8r*16I24^^{?}28^I36^v44  imp=0x7ffb001116b9
    - functionAttributeDataWithName:binaryInfo:simdWidth:scratchSize:privateSize:hasBarrier:  : v60@0:8r*16^v24I32^I36^I44^B52  imp=0x7ffb00111a1f
    - getCompilerOutput  : @16@0:8  imp=0x7ffb00110256
    - initWithAdditionalFunctions:parentPipeline:error:  : @40@0:8@16@24^@32  imp=0x7ffb00114ecd
    - loadInsertLibraries:  : I24@0:8@16  imp=0x7ffb0011076e
    - mainSymbolCount:  : I24@0:8^v16  imp=0x7ffb001106f4
    - overrideDecodedKernelBinaries  : c16@0:8  imp=0x7ffb00113f58
    - patchImmediateConstantFunctionPointers:decodedBinary:  : c32@0:8*16^v24  imp=0x7ffb00114d7e
    - patchInstructionStateHeap  : c16@0:8  imp=0x7ffb00113aaa
    - processGlobalRelocationVariables:libraryIndex:globalVariableRelocations:modulePtr:  : c44@0:8^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}16I24@28^v36  imp=0x7ffb001129df
    - processMaxCallStackDepthNodeWithName:dstNode:simdWidth:  : c36@0:8r*16^{sRelocationDst=^{CHAL_DECODED_BINARY_INFO}{SRelocEntry=IIB[1024c]}I}24I32  imp=0x7ffb001118e7
    - processPrivateMemoryNodeWithName:dstNode:simdWidth:  : c36@0:8r*16^{sRelocationDst=^{CHAL_DECODED_BINARY_INFO}{SRelocEntry=IIB[1024c]}I}24I32  imp=0x7ffb001117a8
    - processRelocationWithVariant:descriptor:  : c32@0:8@16@24  imp=0x7ffb00110b60
    - processSymbolEntryInFunctionLibraries:simdWidth:dstNode:offset:callStackDepth:currentLibraryIndex:  : c56@0:8r*16I24^{sRelocationDst=^{CHAL_DECODED_BINARY_INFO}{SRelocEntry=IIB[1024c]}I}28^I36Q44I52  imp=0x7ffb00111b6e
    - pruneCompilerOutput:  : v24@0:8Q16  imp=0x7ffb0011028c
    - releaseDecodedFunctionLibaryData:count:  : v28@0:8^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}16I24  imp=0x7ffb001105b0
    - releaseSymbolMaps  : v16@0:8  imp=0x7ffb001103d9
    - requiresRelocation:desc:  : c32@0:8@16@24  imp=0x7ffb00110918
    - selectBestSIMD  : v16@0:8  imp=0x7ffb00112978
    - updatePSOAllocatedSize:  : v24@0:8Q16  imp=0x7ffb0010f46a
    - updateSymbolMap:libraryIndex:  : c28@0:8^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}16I24  imp=0x7ffb00111107
    - updateSymbolMapWithGlobalVariables:libraryIndex:globalVariableRelocations:  : c36@0:8^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}16I24@28  imp=0x7ffb00111335
    - updateSymbolMapWithSymbolName:libraryIndex:symbolName:symbolEntryIndex:modulePtr:  : c48@0:8^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}}16I24*28I36^v40  imp=0x7ffb0011124b

## MTLIGDepthStencilState : _MTLDepthStencilState

- address: 0x7ffb431a26b0  ro: 0x7ffb4008bba0
- instance size: 48  ivar start: 24  flags: 0x0
  ivar depthStencilState : {SGfx3dStateWmDepthStencil="DWordLength"b8"Reserved2371"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"DepthBufferWriteEnable"b1"DepthTestEnable"b1"StencilBufferWriteEnable"b1"StencilTestEnable"b1"DoubleSidedStencilEnable"b1"DepthTestFunction"b3"StencilTestFunction"b3"BackFaceStencilPassDepthPassOp"b3"BackFaceStencilPassDepthFailOp"b3"BackFaceStencilFailOp"b3"BackFaceStencilTestFunction"b3"StencilPassDepthPassOp"b3"StencilPassDepthFailOp"b3"StencilFailOp"b3"BackFaceStencilWriteMask"b8"BackFaceStencilTestMask"b8"StencilWriteMask"b8"StencilTestMask"b8"BackFaceStencilReferenceValue"b8"StencilReferenceValue"b8"Reserved2396"b16} @ 24 (size 16)
  ivar hashDepthStencilID : Q @ 40 (size 8)
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (2):
    - initWithDevice:depthStencilDescriptor:  : @32@0:8@16@24  imp=0x7ffb000c7edb
    - initializeDepthStencilState:  : c24@0:8@16  imp=0x7ffb000c7a3b

## MTLIGFunctionHandle : _MTLFunctionHandle

- address: 0x7ffb431a2520  ro: 0x7ffb40085280
- instance size: 40  ivar start: 32  flags: 0x0
  ivar _heapOffset : Q @ 32 (size 8)
  property heapOffset : TQ,R,V_heapOffset
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ffb000a5c38
    - heapOffset  : Q16@0:8  imp=0x7ffb000a5c67
    - initWithFunction:kernelHeapOffset:  : @32@0:8@16Q24  imp=0x7ffb000a5ba2

## MTLIGFunctionVariant : MTLFunctionVariant

- address: 0x7ffb431a28e0  ro: 0x7ffb4008da88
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
    - dealloc  : v16@0:8  imp=0x7ffb000e1ca3
    - .cxx_destruct  : v16@0:8  imp=0x7ffb000e36e6
    - .cxx_construct  : @16@0:8  imp=0x7ffb000e376c
    - extractHSCompilerOutput:device:  : v32@0:8^{IGHullShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]}16@24  imp=0x7ffb000e2413
    - extractVSCompilerOutput:device:  : v32@0:8^{IGVertexShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]}16@24  imp=0x7ffb000e1d16
    - extractDSCompilerOutput:device:  : v32@0:8^{IGDomainShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]}16@24  imp=0x7ffb000e26b3
    - extractPSCompilerOutput:device:  : v32@0:8^{IGPixelShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I][3^v][3I][3{gtpinShaderInformation_s=QI*}]}16@24  imp=0x7ffb000e1fd9
    - allocateIndirectWithDevice:kernelProgram1:kernelSize1:kernelProgram2:kernelSize2:kernelProgram3:kernelSize3:scratchSize1:scratchSize2:  : c68@0:8@16^v24I32^v36I44^v48I56I60I64  imp=0x7ffb000e2953
    - generateInlineConstantWithDevice:functionType:  : B28@0:8@16I24  imp=0x7ffb000e3607
    - generateInlineSamplerHash:samplerStates:  : I28@0:8I16^{IGAlignedSamplerTable={SGfxSamplerState=(?={?=b1b13b3b3b2b5b2b1b1b1b1b3b1b2b1b12b12b1b5b18b8b3b3b3b1b1b2b1b1b1b1b1b1b3b2b8})}[4I]}20  imp=0x7ffb000e2d38
    - generateInlineSamplerWithDevice:samplerMask:samplerStates:functionType:  : v44@0:8@16Q24r^Q32i40  imp=0x7ffb000e2de9
    - getCompilerOutputData  : r^v16@0:8  imp=0x7ffb000e1c81
    - getCompilerOutputMap  : @16@0:8  imp=0x7ffb000e1c70
    - getCompilerOutputSize  : Q16@0:8  imp=0x7ffb000e1c92
    - getFreeSamplerSlot:  : I20@0:8I16  imp=0x7ffb000e2ce5
    - getInlineConstantData:constantSize:constantData:constantPushOffset:  : c44@0:8I16^I20^^v28^I36  imp=0x7ffb000e359c
    - getSamplerBindingIndex:inputIndex:  : I24@0:8i16I20  imp=0x7ffb000e2cfe
    - initWithCompilerOutput:device:  : @32@0:8@16@24  imp=0x7ffb000e174c
    - isPostTessellationVertexFunction  : B16@0:8  imp=0x7ffb000e1cfe

## MTLIGIndirectArgumentBufferLayout : _MTLIndirectArgumentBufferLayout

- address: 0x7ffb431a2750  ro: 0x7ffb4008c308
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
    - dealloc  : v16@0:8  imp=0x7ffb000d3a8a
    - uniqueIdentifierForComputePipelineAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb000d3b8e
    - uniqueIdentifierForIndirectCommandBufferAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb000d3bab
    - uniqueIdentifierForRenderPipelineAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb000d3b71
    - uniqueIdentifierForSamplerAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb000d3b51
    - uniqueIdentifierForTextureAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb000d3b31
    - uniqueIdentifierForVisibleFunctionTableAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb000d3bc8
    - virtualAddressForBufferAtIndex:inIndirectArgumentBuffer:atOffset:  : ^v40@0:8Q16@24Q32  imp=0x7ffb000d3b14
    - dumpLayoutData  : v16@0:8  imp=0x7ffb000d3aff
    - initWithStructType:device:  : @32@0:8@16@24  imp=0x7ffb000d391e

## MTLIGIndirectComputeCommand : NSObject

- address: 0x7ffb431a23b8  ro: 0x7ffb40083828
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _pIndirectComputeEncoder : ^{IGAccelIndirectComputeCommandEncoder=*^{sIGICBComputeHeader}^{sIGICBComputeCommandHeader}Q} @ 8 (size 8)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (26):
    - dealloc  : v16@0:8  imp=0x7ffb00090bca
    - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb00090c22
    - clearBarrier  : v16@0:8  imp=0x7ffb00090c9b
    - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb00090c71
    - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb00090c7f
    - dispatchThreadgroupsArguments  : @16@0:8  imp=0x7ffb00090d1c
    - dispatchThreadsArguments  : @16@0:8  imp=0x7ffb00090d2a
    - getCommandType  : Q16@0:8  imp=0x7ffb00090cfb
    - getImageBlockSize  : @16@0:8  imp=0x7ffb00090d84
    - getKernelAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb00090d66
    - getKernelBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb00090d56
    - getKernelBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb00090d46
    - getOptimizedStatus  : Q16@0:8  imp=0x7ffb00090d76
    - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb00090d38
    - getStageInRegion  : {?={?=QQQ}{?=QQQ}}16@0:8  imp=0x7ffb00090cbc
    - getThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ffb00090ca9
    - hasBarrier  : c16@0:8  imp=0x7ffb00090cdb
    - reset  : v16@0:8  imp=0x7ffb00090ced
    - setBarrier  : v16@0:8  imp=0x7ffb00090c8d
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb00090c11
    - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb00090d8c
    - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb00090c38
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb00090c63
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb00090c51
    - initWithIndex:buffer:header:device:  : @48@0:8Q16@24^{sIGICBComputeHeader={sIndirectCommandBufferDebugHeader=QICCCCCCCCCCCQ}QIIQI{?=b1b1b1b1b1b1b1b1b1b1b22}IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQIIQ}32@40  imp=0x7ffb00090b38
    - threadgroupMemoryLengthArguments:  : Q24@0:8Q16  imp=0x7ffb00090d09

## MTLIGIndirectRenderCommand : _MTLIndirectRenderCommand

- address: 0x7ffb431a21d8  ro: 0x7ffb400812a0
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _pIndirectRenderEncoder : ^{IGAccelIndirectRenderCommandEncoder=@*^{sIGIndirectRenderCommandHeader}^{sIGIndirectRenderCommand}*^{sIGPatchDrawData}Q*****} @ 8 (size 8)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (26):
    - dealloc  : v16@0:8  imp=0x7ffb0007e600
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0007e66a
    - drawArguments  : @16@0:8  imp=0x7ffb0007e9b7
    - drawIndexedArguments  : @16@0:8  imp=0x7ffb0007e9cc
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ffb0007e8af
    - drawIndexedPatchesArguments  : @16@0:8  imp=0x7ffb0007e9f6
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb0007e6eb
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v96@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88  imp=0x7ffb0007e7af
    - drawPatchesArguments  : @16@0:8  imp=0x7ffb0007e9e1
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb0007e6c4
    - getCommandType  : Q16@0:8  imp=0x7ffb0007e9a2
    - getFragmentBufferAtIndex:  : Q24@0:8Q16  imp=0x7ffb0007e976
    - getOptimizedStatus  : Q16@0:8  imp=0x7ffb0007ea22
    - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb0007ea37
    - getTessellationFactorArguments  : @16@0:8  imp=0x7ffb0007e98d
    - getVertexAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb0007ea0b
    - getVertexBufferAtIndex:  : Q24@0:8Q16  imp=0x7ffb0007e95f
    - reset  : v16@0:8  imp=0x7ffb0007e92d
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0007e6a7
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb0007e652
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0007e687
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:tessellationFactorBufferScale:  : v116@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104f112  imp=0x7ffb0007e81d
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:tessellationFactorBufferScale:  : v100@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88f96  imp=0x7ffb0007e72e
    - getPipelineState  : @16@0:8  imp=0x7ffb0007e942
    - getTessFactorArguments  : @16@0:8  imp=0x7ffb0007e94a
    - initWithIndex:buffer:header:device:  : @48@0:8Q16@24^{sIGIndirectRenderCommandHeader={sIndirectCommandBufferDebugHeader=QICCCCCCCCCCCQ}IIIIIIQQ{sICBHeaderFlags=b1b1b1b1b1b1b1b25}IIII{sICBWorkaroundFlags=b1b31}IIII{?=IIIIIIIII}IIIIIIIIIIIIIIIIIIIIIIQI}32@40  imp=0x7ffb0007e554

## MTLIGPerformanceStateAssertion : NSObject

- address: 0x7ffb431a2610  ro: 0x7ffb4008ace0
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
    - dealloc  : v16@0:8  imp=0x7ffb000b5974
    - requestedPerformanceState  : q16@0:8  imp=0x7ffb000b5910
    - wasPerformanceStateAssertionMaintained  : c16@0:8  imp=0x7ffb000b591a
    - initWithState:device:  : @32@0:8q16@24  imp=0x7ffb000b58cd

## MTLIGRenderPipelineState : _MTLRenderPipelineState

- address: 0x7ffb431a2250  ro: 0x7ffb40082168
- instance size: 28624  ivar start: 160  flags: 0x4
  ivar mHWCommands : {IGRenderPipelineStateCommands="blendStatePointers"{SGfx3dStateBlendStatePointers="DWordLength"b8"Reserved1158"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"BlendStatePointerValid"b1"Reserved1164"b5"BlendStatePointer"b26}"blendState"{SGfxBlendState="Header"{SGfxBlendStateHeader="Reserved3021"b19"YDitherOffset"b2"XDitherOffset"b2"ColorDitherEnable"b1"AlphaTestFunction"b3"AlphaTestEnable"b1"AlphaToCoverageDitherEnable"b1"AlphaToOneEnable"b1"IndependentAlphaBlendEnable"b1"AlphaToCoverageEnable"b1}"Entry"[8{SGfxBlendStateEntry="WriteDisableBlue"b1"WriteDisableGreen"b1"WriteDisableRed"b1"WriteDisableAlpha"b1"Reserved3000"b1"AlphaBlendFunction"b3"DestinationAlphaBlendFactor"b5"SourceAlphaBlendFactor"b5"ColorBlendFunction"b3"DestinationBlendFactor"b5"SourceBlendFactor"b5"ColorBufferBlendEnable"b1"PostBlendColorClampEnable"b1"PreBlendColorClampEnable"b1"ColorClampRange"b2"PreBlendSourceOnlyClampEnable"b1"Reserved3012"b22"LogicOpFunction"b4"LogicOpEnable"b1}]}"psBlendState"{SGfx3dStatePsBlend="DWordLength"b8"Reserved2645"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved2650"b7"IndependentAlphaBlendEnable"b1"AlphaTestEnable"b1"DestinationBlendFactor"b5"SourceBlendFactor"b5"DestinationAlphaBlendFactor"b5"SourceAlphaBlendFactor"b5"ColorBufferBlendEnable"b1"HasWriteableRt"b1"AlphaToCoverageEnable"b1}"multisampleState"{SGfx3dStateMultisample="DWordLength"b8"Reserved2764"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved2769"b1"NumberOfMultisamples"b3"PixelLocation"b1"PixelPositionOffsetEnable"b1"Reserved2773"b26}"sampleMaskState"{SGfx3dStateSampleMask="DWordLength"b8"Reserved2781"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"SampleMask"b16"Reserved2787"b16}"samplePatternState"{SGfx3dStateSamplePattern="DWordLength"b8"Reserved2816"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Sample0YOffset16x"b4"Sample0XOffset16x"b4"Sample1YOffset16x"b4"Sample1XOffset16x"b4"Sample2YOffset16x"b4"Sample2XOffset16x"b4"Sample3YOffset16x"b4"Sample3XOffset16x"b4"Sample4YOffset16x"b4"Sample4XOffset16x"b4"Sample5YOffset16x"b4"Sample5XOffset16x"b4"Sample6YOffset16x"b4"Sample6XOffset16x"b4"Sample7YOffset16x"b4"Sample7XOffset16x"b4"Sample8YOffset16x"b4"Sample8XOffset16x"b4"Sample9YOffset16x"b4"Sample9XOffset16x"b4"Sample10YOffset16x"b4"Sample10XOffset16x"b4"Sample11YOffset16x"b4"Sample11XOffset16x"b4"Sample12YOffset16x"b4"Sample12XOffset16x"b4"Sample13YOffset16x"b4"Sample13XOffset16x"b4"Sample14YOffset16x"b4"Sample14XOffset16x"b4"Sample15YOffset16x"b4"Sample15XOffset16x"b4"Sample4YOffset8x"b4"Sample4XOffset8x"b4"Sample5YOffset8x"b4"Sample5XOffset8x"b4"Sample6YOffset8x"b4"Sample6XOffset8x"b4"Sample7YOffset8x"b4"Sample7XOffset8x"b4"Sample0YOffset8x"b4"Sample0XOffset8x"b4"Sample1YOffset8x"b4"Sample1XOffset8x"b4"Sample2YOffset8x"b4"Sample2XOffset8x"b4"Sample3YOffset8x"b4"Sample3XOffset8x"b4"Sample0YOffset4x"b4"Sample0XOffset4x"b4"Sample1YOffset4x"b4"Sample1XOffset4x"b4"Sample2YOffset4x"b4"Sample2XOffset4x"b4"Sample3YOffset4x"b4"Sample3XOffset4x"b4"Sample0YOffset2x"b4"Sample0XOffset2x"b4"Sample1YOffset2x"b4"Sample1XOffset2x"b4"Sample0YOffset1x"b4"Sample0XOffset1x"b4"Reserved2883"b8}"clipState"{SGfx3dStateClip="DWordLength"b8"Reserved2052"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"UserClipDistanceCullTestEnableBitmask"b8"Reserved2058"b2"ClipperStatisticsEnable"b1"Reserved2060"b5"ForceClipMode"b1"ForceUserClipDistanceClipTestEnableBitmask"b1"EarlyCullEnable"b1"VertexSubPixelPrecisionSelect"b1"ForceUserClipDistanceCullTestEnableBitmask"b1"Reserved2066"b11"TriangleFanProvokingVertexSelect"b2"LineStripListProvokingVertexSelect"b2"TriangleStripListProvokingVertexSelect"b2"Reserved2070"b2"NonPerspectiveBarycentricEnable"b1"PerspectiveDivideDisable"b1"Reserved2073"b3"ClipMode"b3"UserClipDistanceClipTestEnableBitmask"b8"Reserved2076"b2"GuardbandClipTestEnable"b1"Reserved2078"b1"ViewportXyClipTestEnable"b1"Reserved2080"b1"ApiMode"b1"ClipEnable"b1"MaximumVpIndex"b4"Reserved2084"b1"ForceZeroRtaIndexEnable"b1"MaximumPointWidth"b11"MinimumPointWidth"b11"Reserved2088"b4}"psState"{SGfx3dStatePs="DWordLength"b8"Reserved2432"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved2437"b6"KernelStartPointer0"b58"Reserved2439"b7"SoftwareExceptionEnable"b1"Reserved2441"b3"MaskStackExceptionEnable"b1"Reserved2443"b1"IllegalOpcodeExceptionEnable"b1"RoundingMode"b2"FloatingPointMode"b1"ThreadDispatchPriority"b1"BindingTableEntryCount"b8"SinglePrecisionDenormalMode"b1"SamplerCount"b3"VectorMaskEnable"b1"SingleProgramFlow"b1"PerThreadScratchSpace"b4"Reserved2454"b6"ScratchSpaceBasePointer"b54"Enable8PixelDispatch"b1"Enable16PixelDispatch"b1"Enable32PixelDispatch"b1"PositionXyOffsetSelect"b2"Reserved2460"b1"RenderTargetResolveType"b2"RenderTargetFastClearEnable"b1"Reserved2463"b2"PushConstantEnable"b1"Reserved2465"b11"MaximumNumberOfThreadsPerPsd"b9"DispatchGrfStartRegisterForConstantSetupData2"b7"Reserved2468"b1"DispatchGrfStartRegisterForConstantSetupData1"b7"Reserved2470"b1"DispatchGrfStartRegisterForConstantSetupData0"b7"Reserved2472"b9"Reserved2473"b6"KernelStartPointer1"b58"Reserved2475"b6"KernelStartPointer2"b58}"psExtraState"{SGfx3dStatePsExtra="DWordLength"b8"Reserved2500"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"InputCoverageMaskState"b2"PixelShaderHasUav"b1"PixelShaderPullsBary"b1"Reserved2508"b1"PixelShaderComputesStencil"b1"IsPerSample"b1"PixelShaderDisablesAlphaToCoverage"b1"AttributeEnable"b1"Reserved2513"b14"UsesSourceW"b1"UsesSourceDepth"b1"ForceComputedDepth"b1"ComputedDepthMode"b2"KillsPixel"b1"HasOMaskOutput"b1"PixelShaderDoesNotWriteToRt"b1"Valid"b1}"wmState"{SGfx3dStateWm="DWordLength"b8"Reserved2571"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ForceKillPixelEnable"b2"PointRasterizationRule"b1"LineStippleEnable"b1"PolygonStippleEnable"b1"Reserved2580"b1"LineAntialiasingRegionWidth"b2"LineEndCapAntialiasingRegionWidth"b2"Reserved2583"b1"BarycentricInterpolationMode"b6"PositionZwInterpolationMode"b2"ForceThreadDispatchEnableMode"b2"EarlyDepthStencilControl"b2"Reserved2588"b3"LegacyDiamondLineRasterization"b1"LegacyHierarchicalDepthBufferResolveEnable"b1"LegacyDepthBufferResolveEnable"b1"Reserved2592"b1"LegacyDepthBufferClearEnable"b1"StatisticsEnable"b1}"vsState"{SGfx3dStateVs="DWordLength"b8"Reserved1626"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved1631"b6"KernelStartPointer"b58"Reserved1633"b7"SoftwareExceptionEnable"b1"Reserved1635"b4"AccessesUav"b1"IllegalOpcodeExceptionEnable"b1"Reserved1638"b2"FloatingPointMode"b1"ThreadDispatchPriority"b1"BindingTableEntryCount"b8"Reserved1642"b1"SamplerCount"b3"VectorMaskEnable"b1"SingleProgramFlow"b1"PerThreadScratchSpace"b4"Reserved1647"b6"ScratchSpaceBasePointer"b54"Reserved1649"b4"VertexUrbEntryReadOffset"b6"Reserved1651"b1"VertexUrbEntryReadLength"b6"Reserved1653"b3"DispatchGrfStartRegisterForUrbData"b5"Reserved1655"b7"FunctionEnable"b1"VertexCacheDisable"b1"Simd8DispatchEnable"b1"Reserved1659"b7"StatisticsEnable"b1"Reserved1661"b12"MaximumNumberOfThreads"b9"UserClipDistanceCullTestEnableBitmask"b8"UserClipDistanceClipTestEnableBitmask"b8"VertexUrbEntryOutputLength"b5"VertexUrbEntryOutputReadOffset"b6"Reserved1667"b5}"vfSSGVSState"{SGfx3dStateVfSgvs="DWordLength"b8"Reserved1533"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"VertexIdElementOffset"b6"Reserved1539"b7"VertexIdComponentNumber"b2"VertexIdEnable"b1"InstanceIdElementOffset"b6"Reserved1543"b7"InstanceIdComponentNumber"b2"InstanceIdEnable"b1}"vfComponentPacking"{SGfx3dStateVfComponentPacking="DWordLength"b8"Reserved1553"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"VertexElement00Enables"b4"VertexElement01Enables"b4"VertexElement02Enables"b4"VertexElement03Enables"b4"VertexElement04Enables"b4"VertexElement05Enables"b4"VertexElement06Enables"b4"VertexElement07Enables"b4"VertexElement08Enables"b4"VertexElement09Enables"b4"VertexElement10Enables"b4"VertexElement11Enables"b4"VertexElement12Enables"b4"VertexElement13Enables"b4"VertexElement14Enables"b4"VertexElement15Enables"b4"VertexElement16Enables"b4"VertexElement17Enables"b4"VertexElement18Enables"b4"VertexElement19Enables"b4"VertexElement20Enables"b4"VertexElement21Enables"b4"VertexElement22Enables"b4"VertexElement23Enables"b4"VertexElement24Enables"b4"VertexElement25Enables"b4"VertexElement26Enables"b4"VertexElement27Enables"b4"VertexElement28Enables"b4"VertexElement29Enables"b4"VertexElement30Enables"b4"VertexElement31Enables"b4}"hsState"{SGfx3dStateHs="DWordLength"b8"Reserved1695"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved1700"b12"SoftwareExceptionEnable"b1"IllegalOpcodeExceptionEnable"b1"Reserved1703"b2"FloatingPointMode"b1"ThreadDispatchPriority"b1"BindingTableEntryCount"b8"Reserved1707"b1"SamplerCount"b3"Reserved1709"b2"InstanceCount"b4"Reserved1711"b4"MaximumNumberOfThreads"b9"Reserved1713"b12"StatisticsEnable"b1"Reserved1715"b1"Enable"b1"Reserved1717"b6"KernelStartPointer"b58"PerThreadScratchSpace"b4"Reserved1720"b6"ScratchSpaceBasePointer"b54"IncludePrimitiveId"b1"Reserved1723"b3"VertexUrbEntryReadOffset"b6"Reserved1725"b1"VertexUrbEntryReadLength"b6"DispatchMode"b2"DispatchGrfStartRegisterForUrbData"b5"IncludeVertexHandles"b1"AccessesUav"b1"VectorMaskEnable"b1"SingleProgramFlow"b1"DispatchGrfStartRegisterForUrbData5"b1"Reserved1734"b3"Reserved1735"b32}"teState"{SGfx3dStateTe="DWordLength"b8"Reserved1772"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Enable"b1"TeMode"b2"Reserved1779"b1"TeDomain"b2"Reserved1781"b2"OutputTopology"b2"Reserved1783"b2"Partitioning"b2"Reserved1785"b18"MaximumTessellationFactorOdd"f"MaximumTessellationFactorNotOdd"f}"dsState"{SGfx3dStateDs="DWordLength"b8"Reserved1795"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved1800"b6"KernelStartPointer"b58"Reserved1802"b7"SoftwareExceptionEnable"b1"Reserved1804"b5"IllegalOpcodeExceptionEnable"b1"AccessesUav"b1"Reserved1807"b1"FloatingPointMode"b1"ThreadDispatchPriority"b1"BindingTableEntryCount"b8"Reserved1811"b1"SamplerCount"b3"VectorMaskEnable"b1"Reserved1814"b1"PerThreadScratchSpace"b4"Reserved1816"b6"ScratchSpaceBasePointer"b54"Reserved1818"b4"PatchUrbEntryReadOffset"b6"Reserved1820"b1"PatchUrbEntryReadLength"b7"Reserved1822"b2"DispatchGrfStartRegisterForUrbData"b5"Reserved1824"b7"FunctionEnable"b1"CacheDisable"b1"ComputeWCoordinateEnable"b1"DispatchMode"b2"Reserved1829"b5"StatisticsEnable"b1"Reserved1831"b10"MaximumNumberOfThreads"b9"Reserved1833"b2"UserClipDistanceCullTestEnableBitmask"b8"UserClipDistanceClipTestEnableBitmask"b8"VertexUrbEntryOutputLength"b5"VertexUrbEntryOutputReadOffset"b6"Reserved1838"b5"Reserved1839"b6"Dual_PatchKernelStartPointer"b58}"sbeState"{SGfx3dStateSbe="DWordLength"b8"Reserved2247"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"PrimitiveIdOverrideAttributeSelect"b5"VertexUrbEntryReadOffset"b6"VertexUrbEntryReadLength"b5"PrimitiveIdOverrideComponentX"b1"PrimitiveIdOverrideComponentY"b1"PrimitiveIdOverrideComponentZ"b1"PrimitiveIdOverrideComponentW"b1"PointSpriteTextureCoordinateOrigin"b1"AttributeSwizzleEnable"b1"NumberOfSfOutputAttributes"b6"ForceVertexUrbEntryReadOffset"b1"ForceVertexUrbEntryReadLength"b1"Reserved2264"b2"PointSpriteTextureCoordinateEnable"b32"ConstantInterpolationEnable"b32"Attribute0ActiveComponentFormat"b2"Attribute1ActiveComponentFormat"b2"Attribute2ActiveComponentFormat"b2"Attribute3ActiveComponentFormat"b2"Attribute4ActiveComponentFormat"b2"Attribute5ActiveComponentFormat"b2"Attribute6ActiveComponentFormat"b2"Attribute7ActiveComponentFormat"b2"Attribute8ActiveComponentFormat"b2"Attribute9ActiveComponentFormat"b2"Attribute10ActiveComponentFormat"b2"Attribute11ActiveComponentFormat"b2"Attribute12ActiveComponentFormat"b2"Attribute13ActiveComponentFormat"b2"Attribute14ActiveComponentFormat"b2"Attribute15ActiveComponentFormat"b2"Attribute16ActiveComponentFormat"b2"Attribute17ActiveComponentFormat"b2"Attribute18ActiveComponentFormat"b2"Attribute19ActiveComponentFormat"b2"Attribute20ActiveComponentFormat"b2"Attribute21ActiveComponentFormat"b2"Attribute22ActiveComponentFormat"b2"Attribute23ActiveComponentFormat"b2"Attribute24ActiveComponentFormat"b2"Attribute25ActiveComponentFormat"b2"Attribute26ActiveComponentFormat"b2"Attribute27ActiveComponentFormat"b2"Attribute28ActiveComponentFormat"b2"Attribute29ActiveComponentFormat"b2"Attribute30ActiveComponentFormat"b2"Attribute31ActiveComponentFormat"b2}"sbeSwizzleState"{SGfx3dStateSfBackEndSwizzle="Length"b8""b8"InstructionSubOpcode"b8"InstructionOpcode"b3"InstructionSubType"b2"InstructionType"b3"Attribute"[16{SGfx3DSFAttributeControl="AttributeSourceAttribute"b5""b1"AttributeSwizzleSelect"b2""b1"AttributeConstantSource"b2"AttributeSizzleControlMode"b1"AttributeComponentOverrideX"b1"AttributeComponentOverrideY"b1"AttributeComponentOverrideZ"b1"AttributeComponentOverrideW"b1}]"Attribute0WrapShortestEnableMask"b4"Attribute1WrapShortestEnableMask"b4"Attribute2WrapShortestEnableMask"b4"Attribute3WrapShortestEnableMask"b4"Attribute4WrapShortestEnableMask"b4"Attribute5WrapShortestEnableMask"b4"Attribute6WrapShortestEnableMask"b4"Attribute7WrapShortestEnableMask"b4"Attribute8WrapShortestEnableMask"b4"Attribute9WrapShortestEnableMask"b4"Attribute10WrapShortestEnableMask"b4"Attribute11WrapShortestEnableMask"b4"Attribute12WrapShortestEnableMask"b4"Attribute13WrapShortestEnableMask"b4"Attribute14WrapShortestEnableMask"b4"Attribute15WrapShortestEnableMask"b4}"vertexElements"{SGfx3dStateVertexElements="Header"{SGfx3dStateVertexElementsHeader="DWordLength"b8"Reserved1405"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3}"Element"[34{SGfxVertexElementState="SourceElementOffset"b12"Reserved1384"b3"EdgeFlagEnable"b1"SourceElementFormat"b9"Valid"b1"VertexBufferIndex"b6"Reserved1389"b16"Component3Control"b3"Reserved1391"b1"Component2Control"b3"Reserved1393"b1"Component1Control"b3"Reserved1395"b1"Component0Control"b3"Reserved1397"b1}]}"vfInstancings"{SGfx3dStateVfInstancings="VFInstancing"[34{SGfx3dStateVfInstancing="DWordLength"b8"Reserved1470"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"VertexElementIndex"b6"Reserved1476"b2"InstancingEnable"b1"Reserved1478"b23"InstanceDataStepRate"b32}]}"vertexBuffers"{SGfx3dStateVertexBuffers="Header"{SGfx3dStateVertexBuffersHeader="DWordLength"b8"Reserved1440"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3}"VertexBufferState"[33{SGfxVertexBufferState="BufferPitch"b12"Reserved1423"b1"NullVertexBuffer"b1"AddressModifyEnable"b1"Reserved1426"b1"Reserved1427"b1"MemoryObjectControlState_IndexToMocsTables"b6"Reserved1429"b3"VertexBufferIndex"b6"BufferStartingAddress"b64"BufferSize"b32}]}"urb"[4{sURBStatePackage=""(?=""{?="qword"[2Q]}""{?="dword"[4I]}""{?="byte"[16C]})"URBState"[5{SGfx3dStateUrb="DWordLength"b8"Reserved892"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"NumberOfUrbEntries"b16"UrbEntryAllocationSize"b9"UrbStartingAddress"b7}]"PushConstantAllocState"[5{SGfx3dStatePushConstantAlloc="DWordLength"b8"Reserved965"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBufferSize"b6"Reserved971"b10"ConstantBufferOffset"b5"Reserved973"b11}]}]"vsConstantState"{sConstantStatePackage="Constant"{SGfx3dStateConstant="DWordLength"b8"Reserved950"b1"ConstantBufferObjectControlState_IndexToMocsTables"b6"Reserved952"b1"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBody"{SGfx3dStateConstantBody="ConstantBuffer0ReadLength"b16"ConstantBuffer1ReadLength"b16"ConstantBuffer2ReadLength"b16"ConstantBuffer3ReadLength"b16"PointerToConstantBuffer0"Q"PointerToConstantBuffer1"Q"PointerToConstantBuffer2"Q"PointerToConstantBuffer3"Q}}"Gather"{SGfx3dStateGatherConstant="Header"{SGfx3dStateGatherConstantHeader="DWordLength"b8"Reserved1068"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved1073"b1"UpdateGatherTableOnly"b1"Reserved1075"b10"ConstantBufferBindingTableBlock"b4"ConstantBufferValid"b16"Reserved1078"b3"OnDieTable"b1"Reserved1080"b1"ConstantBufferDx9GenerateStall"b1"GatherBufferOffset"b17"Reserved1083"b9}"Entry"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]}"ConstantBuffer0Space"I"ConstantBuffer1Space"I"CommandBufferSpace"I"GlobalBindingSpace"I"vsIndex"I"bvIndex"I"biIndex"I"gbIndex"I"bpIndex"I"fsIndex"I"isIndex"I"toIndex"I"pibIndex"I"dshHeapOffset"I""(?="flags"I""{?="hasVertexStart"b1"hasBaseVertex"b1"hasBaseInstance"b1"hasGlobalBindingTable"b1"hasBasePatch"b1"hasTessFactorScale"b1"hasTessInstanceStride"b1"hasTessOffset"b1"hasPatchIndexBuffer"b1"hasBindlessFallback"b1"needsWaSendExtraRSGather"b1"valid"b1""b20})}"psConstantState"{sConstantStatePackage="Constant"{SGfx3dStateConstant="DWordLength"b8"Reserved950"b1"ConstantBufferObjectControlState_IndexToMocsTables"b6"Reserved952"b1"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBody"{SGfx3dStateConstantBody="ConstantBuffer0ReadLength"b16"ConstantBuffer1ReadLength"b16"ConstantBuffer2ReadLength"b16"ConstantBuffer3ReadLength"b16"PointerToConstantBuffer0"Q"PointerToConstantBuffer1"Q"PointerToConstantBuffer2"Q"PointerToConstantBuffer3"Q}}"Gather"{SGfx3dStateGatherConstant="Header"{SGfx3dStateGatherConstantHeader="DWordLength"b8"Reserved1068"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved1073"b1"UpdateGatherTableOnly"b1"Reserved1075"b10"ConstantBufferBindingTableBlock"b4"ConstantBufferValid"b16"Reserved1078"b3"OnDieTable"b1"Reserved1080"b1"ConstantBufferDx9GenerateStall"b1"GatherBufferOffset"b17"Reserved1083"b9}"Entry"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]}"ConstantBuffer0Space"I"ConstantBuffer1Space"I"CommandBufferSpace"I"GlobalBindingSpace"I"vsIndex"I"bvIndex"I"biIndex"I"gbIndex"I"bpIndex"I"fsIndex"I"isIndex"I"toIndex"I"pibIndex"I"dshHeapOffset"I""(?="flags"I""{?="hasVertexStart"b1"hasBaseVertex"b1"hasBaseInstance"b1"hasGlobalBindingTable"b1"hasBasePatch"b1"hasTessFactorScale"b1"hasTessInstanceStride"b1"hasTessOffset"b1"hasPatchIndexBuffer"b1"hasBindlessFallback"b1"needsWaSendExtraRSGather"b1"valid"b1""b20})}"hsConstantState"{sConstantStatePackage="Constant"{SGfx3dStateConstant="DWordLength"b8"Reserved950"b1"ConstantBufferObjectControlState_IndexToMocsTables"b6"Reserved952"b1"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBody"{SGfx3dStateConstantBody="ConstantBuffer0ReadLength"b16"ConstantBuffer1ReadLength"b16"ConstantBuffer2ReadLength"b16"ConstantBuffer3ReadLength"b16"PointerToConstantBuffer0"Q"PointerToConstantBuffer1"Q"PointerToConstantBuffer2"Q"PointerToConstantBuffer3"Q}}"Gather"{SGfx3dStateGatherConstant="Header"{SGfx3dStateGatherConstantHeader="DWordLength"b8"Reserved1068"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved1073"b1"UpdateGatherTableOnly"b1"Reserved1075"b10"ConstantBufferBindingTableBlock"b4"ConstantBufferValid"b16"Reserved1078"b3"OnDieTable"b1"Reserved1080"b1"ConstantBufferDx9GenerateStall"b1"GatherBufferOffset"b17"Reserved1083"b9}"Entry"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]}"ConstantBuffer0Space"I"ConstantBuffer1Space"I"CommandBufferSpace"I"GlobalBindingSpace"I"vsIndex"I"bvIndex"I"biIndex"I"gbIndex"I"bpIndex"I"fsIndex"I"isIndex"I"toIndex"I"pibIndex"I"dshHeapOffset"I""(?="flags"I""{?="hasVertexStart"b1"hasBaseVertex"b1"hasBaseInstance"b1"hasGlobalBindingTable"b1"hasBasePatch"b1"hasTessFactorScale"b1"hasTessInstanceStride"b1"hasTessOffset"b1"hasPatchIndexBuffer"b1"hasBindlessFallback"b1"needsWaSendExtraRSGather"b1"valid"b1""b20})}"dsConstantState"{sConstantStatePackage="Constant"{SGfx3dStateConstant="DWordLength"b8"Reserved950"b1"ConstantBufferObjectControlState_IndexToMocsTables"b6"Reserved952"b1"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBody"{SGfx3dStateConstantBody="ConstantBuffer0ReadLength"b16"ConstantBuffer1ReadLength"b16"ConstantBuffer2ReadLength"b16"ConstantBuffer3ReadLength"b16"PointerToConstantBuffer0"Q"PointerToConstantBuffer1"Q"PointerToConstantBuffer2"Q"PointerToConstantBuffer3"Q}}"Gather"{SGfx3dStateGatherConstant="Header"{SGfx3dStateGatherConstantHeader="DWordLength"b8"Reserved1068"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved1073"b1"UpdateGatherTableOnly"b1"Reserved1075"b10"ConstantBufferBindingTableBlock"b4"ConstantBufferValid"b16"Reserved1078"b3"OnDieTable"b1"Reserved1080"b1"ConstantBufferDx9GenerateStall"b1"GatherBufferOffset"b17"Reserved1083"b9}"Entry"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]}"ConstantBuffer0Space"I"ConstantBuffer1Space"I"CommandBufferSpace"I"GlobalBindingSpace"I"vsIndex"I"bvIndex"I"biIndex"I"gbIndex"I"bpIndex"I"fsIndex"I"isIndex"I"toIndex"I"pibIndex"I"dshHeapOffset"I""(?="flags"I""{?="hasVertexStart"b1"hasBaseVertex"b1"hasBaseInstance"b1"hasGlobalBindingTable"b1"hasBasePatch"b1"hasTessFactorScale"b1"hasTessInstanceStride"b1"hasTessOffset"b1"hasPatchIndexBuffer"b1"hasBindlessFallback"b1"needsWaSendExtraRSGather"b1"valid"b1""b20})}"psInfo"{IGPixelShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]"m_pPsKernelProgramPtr"[3^v]"m_PsKernelProgramSize"[3I]"m_gtpinPixelShaderSimdInfo"[3{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}]}"vsInfo"{IGVertexShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]}"hsInfo"{IGHullShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]}"dsInfo"{IGDomainShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]}"vsBindlessFallback"{IGBindlessFallback="hasInlineConstant"B"numTextures"I"numSamplers"I"numBuffers"I"textureMask"T"samplerMask"Q"bufferMask"Q"inlineSamplerMask"Q"numGlobalBuffers"I"numGlobalSamplers"I"numGlobalTextures"I"maxGlobalBufferIndex"I"maxGlobalSamplerIndex"I"maxGlobalTextureIndex"I"bindlessHeapSpace"I"commandBufferSpace"I"dynamicSamplerHeapSpace"I"dynamicConstantHeapSpace"I"textures"[128{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"samplers"[16{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"buffers"[35{IGStatelessFallbackElement="apiIndex"I"statelessAddress"Q"pushOffset"I"isGlobalBinding"B"type"i}]}"psBindlessFallback"{IGBindlessFallback="hasInlineConstant"B"numTextures"I"numSamplers"I"numBuffers"I"textureMask"T"samplerMask"Q"bufferMask"Q"inlineSamplerMask"Q"numGlobalBuffers"I"numGlobalSamplers"I"numGlobalTextures"I"maxGlobalBufferIndex"I"maxGlobalSamplerIndex"I"maxGlobalTextureIndex"I"bindlessHeapSpace"I"commandBufferSpace"I"dynamicSamplerHeapSpace"I"dynamicConstantHeapSpace"I"textures"[128{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"samplers"[16{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"buffers"[35{IGStatelessFallbackElement="apiIndex"I"statelessAddress"Q"pushOffset"I"isGlobalBinding"B"type"i}]}"hsBindlessFallback"{IGBindlessFallback="hasInlineConstant"B"numTextures"I"numSamplers"I"numBuffers"I"textureMask"T"samplerMask"Q"bufferMask"Q"inlineSamplerMask"Q"numGlobalBuffers"I"numGlobalSamplers"I"numGlobalTextures"I"maxGlobalBufferIndex"I"maxGlobalSamplerIndex"I"maxGlobalTextureIndex"I"bindlessHeapSpace"I"commandBufferSpace"I"dynamicSamplerHeapSpace"I"dynamicConstantHeapSpace"I"textures"[128{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"samplers"[16{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"buffers"[35{IGStatelessFallbackElement="apiIndex"I"statelessAddress"Q"pushOffset"I"isGlobalBinding"B"type"i}]}"dsBindlessFallback"{IGBindlessFallback="hasInlineConstant"B"numTextures"I"numSamplers"I"numBuffers"I"textureMask"T"samplerMask"Q"bufferMask"Q"inlineSamplerMask"Q"numGlobalBuffers"I"numGlobalSamplers"I"numGlobalTextures"I"maxGlobalBufferIndex"I"maxGlobalSamplerIndex"I"maxGlobalTextureIndex"I"bindlessHeapSpace"I"commandBufferSpace"I"dynamicSamplerHeapSpace"I"dynamicConstantHeapSpace"I"textures"[128{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"samplers"[16{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"buffers"[35{IGStatelessFallbackElement="apiIndex"I"statelessAddress"Q"pushOffset"I"isGlobalBinding"B"type"i}]}"psSamplerToTextureMap"[16{sSamplerToTextureMap="count"C"map"[128C]}]"vsSamplerToTextureMap"[16{sSamplerToTextureMap="count"C"map"[128C]}]"hsSamplerToTextureMap"[16{sSamplerToTextureMap="count"C"map"[128C]}]"dsSamplerToTextureMap"[16{sSamplerToTextureMap="count"C"map"[128C]}]"dualSourceBlendEnabled"B"rasterizationEnabled"B"tessellationEnabled"B"compilerForceFormat"[5B]"componentPackingEnabled"B"simplePushEnabled"B"fallbackTextureEnabled"B"fallbackSamplerEnabled"B"fallbackBufferEnabled"B"vertexStepFunctionConstant"B"supportIndirectCommandBuffers"B"supportsRelocation"B"fixedGSHEnable"B"meshEmulationEnabled"B"stencilPMAWAEnabled"B"blendMaskHW"I"colorMask"I"sampleCount"I"sampleMask"I"numVertexElements"I"numVertexBuffers"I"vertexBufferMask"I"dynamicStrideMask"I"needDCL3"I"hashPipelineID"Q"vertexVariantID"Q"domainVariantID"Q"fragmentVariantID"Q"vsSamplerDeclHash"I"hsSamplerDeclHash"I"dsSamplerDeclHash"I"psSamplerDeclHash"I"vertexFetchCRC"I"tessellationControlPointIndexType"i"indirectGpuAddress"Q"indirectCpuAddress"*"indirectCommandData"{IGIndirectCommandData="vsKernelPointer"Q"vsScratchPointer"Q"hsKernelPointer"Q"hsScratchPointer"Q"dsKernelPointer"Q"dsScratchPointer"Q"psKernelPointer0"Q"psKernelPointer1"Q"psKernelPointer2"Q"psScratchPointer"Q}"indirectionIndex"Q} @ 160 (size 28336)
  ivar mPS : ^{IGPixelShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I][3^v][3I][3{gtpinShaderInformation_s=QI*}]} @ 28496 (size 8)
  ivar mVS : ^{IGVertexShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]} @ 28504 (size 8)
  ivar mHS : ^{IGHullShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]} @ 28512 (size 8)
  ivar mDS : ^{IGDomainShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]} @ 28520 (size 8)
  ivar mPSCompilerOutput : @"NSObject<OS_dispatch_data>" @ 28528 (size 8)
  ivar mVSCompilerOutput : @"NSObject<OS_dispatch_data>" @ 28536 (size 8)
  ivar mWATable : ^{_WA_TABLE=b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1} @ 28544 (size 8)
  ivar mHWCaps : ^{_IntelHwCapsInfo=IIIIIIIIIIIIIIIIIIIIII{?=b1b1b1b1b1}} @ 28552 (size 8)
  ivar mDefaultColorInterpolation : i @ 28560 (size 4)
  ivar mDefaultCoordInterpolation : i @ 28564 (size 4)
  ivar mPixelShaderScratchSpaceThreads : I @ 28568 (size 4)
  ivar mPixelShaderScratchSpaceThreadsReserved : I @ 28572 (size 4)
  ivar mVertexShaderScratchSpaceThreads : I @ 28576 (size 4)
  ivar mHullShaderScratchSpaceThreads : I @ 28580 (size 4)
  ivar mDomainShaderScratchSpaceThreads : I @ 28584 (size 4)
  ivar mPipelineUniqueIdentifier : Q @ 28592 (size 8)
  ivar mResourceIndex : Q @ 28600 (size 8)
  ivar mDescriptor : @"MTLRenderPipelineDescriptor" @ 28608 (size 8)
  ivar mPsoAllocatedSize : Q @ 28616 (size 8)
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
  instance methods (48):
    - dealloc  : v16@0:8  imp=0x7ffb0007f1c3
    - .cxx_destruct  : v16@0:8  imp=0x7ffb000863da
    - .cxx_construct  : @16@0:8  imp=0x7ffb000863e0
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb000863b8
    - allocatedSize  : Q16@0:8  imp=0x7ffb00086396
    - descriptor  : @16@0:8  imp=0x7ffb000863a7
    - getFragmentShaderTelemetryID  : I16@0:8  imp=0x7ffb0007efac
    - getVertexShaderTelemetryID  : I16@0:8  imp=0x7ffb0007efa4
    - newFragmentShaderDebugInfo  : @16@0:8  imp=0x7ffb0007f21e
    - newVertexShaderDebugInfo  : @16@0:8  imp=0x7ffb0007f216
    - resourceIndex  : Q16@0:8  imp=0x7ffb000863c9
    - initWithDevice:pipelineStateDescriptor:  : @32@0:8@16@24  imp=0x7ffb0007efc5
    - allocPushConstantSpace  : v16@0:8  imp=0x7ffb00084df2
    - allocatePerUnitThreadCount:  : c24@0:8@16  imp=0x7ffb00085319
    - calculateIndirectCommandSize  : I16@0:8  imp=0x7ffb00085d0e
    - calculateNumURBEntries:stageIndex:countAvailable:  : v36@0:8^{sURBInfo=II}16I24^I28  imp=0x7ffb00084ef8
    - distributeRemainingURBAllocations:countAvailable:  : v28@0:8^{sURBInfo=II}16I24  imp=0x7ffb00085031
    - fallbackType:resIndex:stageIndex:  : i32@0:8r^{SCompilerOutputCommon=Q^vI^II^II^{SConstantGatherEntry}ISIQ[64c]QQQQQIIIIIIIIII[128{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32[128B]][159{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][64{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][3{SSimplePushInfo=iII}][32Q]IIII^vIiIIIBBQIBIIiI[159B]BBBBBIII[34I]I^v^vI[3^v][3I][3^{SRelocEntry}][3I]^{SFunctionAttributes}I{SCompileTimeStat=QQQQ}B{SShaderStageBTLayout=IIIIIIIIIIIIIIIIIIIIIIIIIIBI}[34{SRuntimeValueInfo=iS}]IIIIQBQIBBBB^{SRemapIABInfo}II}16I24I28  imp=0x7ffb00083ee4
    - generate3DStateClip:  : c24@0:8@16  imp=0x7ffb00083470
    - generate3DStateConstants:  : c24@0:8@16  imp=0x7ffb00083f2e
    - generate3DStateDS:  : c24@0:8@16  imp=0x7ffb00080ea7
    - generate3DStateHS:  : c24@0:8@16  imp=0x7ffb00080a84
    - generate3DStatePS:  : c24@0:8@16  imp=0x7ffb00080044
    - generate3DStateSBE:  : c24@0:8@16  imp=0x7ffb0008111f
    - generate3DStateTE:  : c24@0:8@16  imp=0x7ffb00080cf8
    - generate3DStateURB:  : c24@0:8@16  imp=0x7ffb00083632
    - generate3DStateVF:  : c24@0:8@16  imp=0x7ffb00081ac3
    - generate3DStateVS:  : c24@0:8@16  imp=0x7ffb000807a4
    - generate3DStateWM:  : c24@0:8@16  imp=0x7ffb00080642
    - generateBindingWorkarounds:  : v24@0:8@16  imp=0x7ffb0008195d
    - generateBindlessFallbackData  : c16@0:8  imp=0x7ffb000836eb
    - generateBlendState:device:  : c32@0:8r^{MTLRenderPipelineDescriptorPrivate=@[8Q]QQQQcQQQQQcqqq(?=QQ)Q(?=If)QQ(?=[2I]{?=b1b1b1b2b1b1b1b1b1b1b1b1b1b1b8b3b1b4b1b1b1b1b1b1})IIQ@@@@@@{?=QQQ}{?=QQQ}{?=QQQ}Q@@QQ@@@@@^v^v@cI@Q@@@@@@@@QQccQQcc@IQ}16@24  imp=0x7ffb0007f7e3
    - generateIndirectCommandsWithBuffer:deltaFlags:  : I32@0:8*16^{sIGPSODeltaFlags=CC(?={?=b1b1b1b1b1b1b2}C)}24  imp=0x7ffb00085d6f
    - generateIndirectCommandsWithDevice:vertexVariant:fragmentVariant:resourceIndex:  : c48@0:8@16@24@32Q40  imp=0x7ffb000855f6
    - generateInlineConstantsWithDevice:vertexVariant:fragmentVariant:psoHeader:  : c48@0:8@16@24@32^{sIGPSOHeader=[64{sIGPSODelta=QQI}]QQ(sIGPSOFlags={?=b1b1b1b1b1b1b1b1b1b1b1b1b20}I){sIGPSOPatchCommands={sIG3dStateSamplerStatePointers={SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}}{sIG3dStateConstants={SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}}{SGfx3dStateVertexBuffers={SGfx3dStateVertexBuffersHeader=b8b8b8b3b2b3}[33{SGfxVertexBufferState=b12b1b1b1b1b1b6b3b6b64b32}]}}[3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}]{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineConstant=QII}{sIGPSOInlineConstant=QII}I}40  imp=0x7ffb00085c07
    - generateInlineSamplersWithDevice:vertexVariant:fragmentVariant:psoHeader:  : c48@0:8@16@24@32^{sIGPSOHeader=[64{sIGPSODelta=QQI}]QQ(sIGPSOFlags={?=b1b1b1b1b1b1b1b1b1b1b1b1b20}I){sIGPSOPatchCommands={sIG3dStateSamplerStatePointers={SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}}{sIG3dStateConstants={SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}}{SGfx3dStateVertexBuffers={SGfx3dStateVertexBuffersHeader=b8b8b8b3b2b3}[33{SGfxVertexBufferState=b12b1b1b1b1b1b6b3b6b64b32}]}}[3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}]{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineConstant=QII}{sIGPSOInlineConstant=QII}I}40  imp=0x7ffb00085af7
    - generateMultisampleState:  : c24@0:8r^{MTLRenderPipelineDescriptorPrivate=@[8Q]QQQQcQQQQQcqqq(?=QQ)Q(?=If)QQ(?=[2I]{?=b1b1b1b2b1b1b1b1b1b1b1b1b1b1b8b3b1b4b1b1b1b1b1b1})IIQ@@@@@@{?=QQQ}{?=QQQ}{?=QQQ}Q@@QQ@@@@@^v^v@cI@Q@@@@@@@@QQccQQcc@IQ}16  imp=0x7ffb0007fdf6
    - generatePatchCommandsWithBuffer:  : v24@0:8^{sIGPSOHeader=[64{sIGPSODelta=QQI}]QQ(sIGPSOFlags={?=b1b1b1b1b1b1b1b1b1b1b1b1b20}I){sIGPSOPatchCommands={sIG3dStateSamplerStatePointers={SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}}{sIG3dStateConstants={SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}}{SGfx3dStateVertexBuffers={SGfx3dStateVertexBuffersHeader=b8b8b8b3b2b3}[33{SGfxVertexBufferState=b12b1b1b1b1b1b6b3b6b64b32}]}}[3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}]{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineConstant=QII}{sIGPSOInlineConstant=QII}I}16  imp=0x7ffb0008612b
    - generatePsoConstantOffsets:  : v24@0:8^{sIGPSOHeader=[64{sIGPSODelta=QQI}]QQ(sIGPSOFlags={?=b1b1b1b1b1b1b1b1b1b1b1b1b20}I){sIGPSOPatchCommands={sIG3dStateSamplerStatePointers={SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}}{sIG3dStateConstants={SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}}{SGfx3dStateVertexBuffers={SGfx3dStateVertexBuffersHeader=b8b8b8b3b2b3}[33{SGfxVertexBufferState=b12b1b1b1b1b1b6b3b6b64b32}]}}[3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}]{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineConstant=QII}{sIGPSOInlineConstant=QII}I}16  imp=0x7ffb000862a6
    - generateSamplerDeclHash:  : I24@0:8r^{SCompilerOutputCommon=Q^vI^II^II^{SConstantGatherEntry}ISIQ[64c]QQQQQIIIIIIIIII[128{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32[128B]][159{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][64{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][3{SSimplePushInfo=iII}][32Q]IIII^vIiIIIBBQIBIIiI[159B]BBBBBIII[34I]I^v^vI[3^v][3I][3^{SRelocEntry}][3I]^{SFunctionAttributes}I{SCompileTimeStat=QQQQ}B{SShaderStageBTLayout=IIIIIIIIIIIIIIIIIIIIIIIIIIBI}[34{SRuntimeValueInfo=iS}]IIIIQBQIBBBB^{SRemapIABInfo}II}16  imp=0x7ffb0007f226
    - generateSamplerToTextureMap:table:  : c32@0:8r^{SCompilerOutputCommon=Q^vI^II^II^{SConstantGatherEntry}ISIQ[64c]QQQQQIIIIIIIIII[128{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32[128B]][159{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][64{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][3{SSimplePushInfo=iII}][32Q]IIII^vIiIIIBBQIBIIiI[159B]BBBBBIII[34I]I^v^vI[3^v][3I][3^{SRelocEntry}][3I]^{SFunctionAttributes}I{SCompileTimeStat=QQQQ}B{SShaderStageBTLayout=IIIIIIIIIIIIIIIIIIIIIIIIIIBI}[34{SRuntimeValueInfo=iS}]IIIIQBQIBBBB^{SRemapIABInfo}II}16^{sSamplerToTextureMap=C[128C]}24  imp=0x7ffb0007f750
    - generateShaderState:vertexVariant:fragmentVariant:device:  : c48@0:8@16@24@32@40  imp=0x7ffb0007f409
    - getUrbSizeInUrbAllocations  : I16@0:8  imp=0x7ffb00084cd1
    - initWithDevice:pipelineStateDescriptor:vertexVariant:fragmentVariant:  : @48@0:8@16@24@32@40  imp=0x7ffb0007ea4c
    - populateURBState:stageIndex:startAddress:  : c36@0:8^{sURBInfo=II}16I24^I28  imp=0x7ffb000851a0
    - setupBindlessFallbackData:fallbackData:stageIndex:  : v36@0:8r^{SCompilerOutputCommon=Q^vI^II^II^{SConstantGatherEntry}ISIQ[64c]QQQQQIIIIIIIIII[128{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32[128B]][159{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][64{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][3{SSimplePushInfo=iII}][32Q]IIII^vIiIIIBBQIBIIiI[159B]BBBBBIII[34I]I^v^vI[3^v][3I][3^{SRelocEntry}][3I]^{SFunctionAttributes}I{SCompileTimeStat=QQQQ}B{SShaderStageBTLayout=IIIIIIIIIIIIIIIIIIIIIIIIIIBI}[34{SRuntimeValueInfo=iS}]IIIIQBQIBBBB^{SRemapIABInfo}II}16^{IGBindlessFallback=BIIITQQQIIIIIIIIII[128{IGBindlessFallbackElement=IIIB}][16{IGBindlessFallbackElement=IIIB}][35{IGStatelessFallbackElement=IQIBi}]}24I32  imp=0x7ffb00083a55
    - setupURBState:  : c20@0:8I16  imp=0x7ffb00084cf1
    - updatePSOAllocatedSize:  : v24@0:8Q16  imp=0x7ffb0007efb4

## MTLIGSampler : _MTLSamplerState

- address: 0x7ffb431a22f0  ro: 0x7ffb40082a78
- instance size: 112  ivar start: 48  flags: 0x0
  ivar samplerState : {SGfxSamplerState=""(?=""{?="AnisotropicAlgorithm"b1"TextureLodBias"b13"MinModeFilter"b3"MagModeFilter"b3"MipModeFilter"b2"CoarseLodQualityMode"b5"LodPreclampMode"b2"TextureBorderColorMode"b1"Reserved659"b1"SamplerDisable"b1"CubeSurfaceControlMode"b1"ShadowFunction"b3"ChromaKeyMode"b1"ChromaKeyIndex"b2"ChromaKeyEnable"b1"MaxLod"b12"MinLod"b12"LodClampMagnificationMode"b1"Reserved669"b5"IndirectStatePointer"b18"Reserved671"b8"TczAddressControlMode"b3"TcyAddressControlMode"b3"TcxAddressControlMode"b3"ReductionTypeEnable"b1"NonNormalizedCoordinateEnable"b1"TrilinearFilterQuality"b2"RAddressMinFilterRoundingEnable"b1"RAddressMagFilterRoundingEnable"b1"VAddressMinFilterRoundingEnable"b1"VAddressMagFilterRoundingEnable"b1"UAddressMinFilterRoundingEnable"b1"UAddressMagFilterRoundingEnable"b1"MaximumAnisotropy"b3"ReductionType"b2"Reserved686"b8})} @ 48 (size 16)
  ivar borderColorState : {SGfxSamplerIndirectState=""(?="BorderColorRed"f"Red"f)""(?="BorderColorGreen"f"Green"f)""(?="BorderColorBlue"f"Blue"f)""(?="BorderColorAlpha"f"Alpha"f)} @ 64 (size 16)
  ivar hasBorderColor : B @ 80 (size 1)
  ivar borderColor : C @ 81 (size 1)
  ivar hash : I @ 84 (size 4)
  ivar _uniqueIdentifier : Q @ 88 (size 8)
  ivar bindlessOffset : I @ 96 (size 4)
  ivar fixedAllocator : ^v @ 104 (size 8)
  property uniqueIdentifier : TQ,R
  instance methods (7):
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb0008ac2e
    - resourceIndex  : Q16@0:8  imp=0x7ffb0008b50d
    - initWithDevice:samplerDescriptor:  : @32@0:8@16@24  imp=0x7ffb0008ac56
    - fixedHeapOffset  : I16@0:8  imp=0x7ffb0008b269
    - fixedHeapOffsetAtIndex:  : I24@0:8Q16  imp=0x7ffb0008b352
    - hasFixedHeapOffset  : I16@0:8  imp=0x7ffb0008b33c
    - initializeSamplerState:  : c24@0:8@16  imp=0x7ffb0008ad21

# Protocols

## MPSExternalCNNBinary
  optional_instance (1):
      - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:primaryTextures:primaryInfo:secondaryTextures:secondaryInfo:destinationTextures:destinationInfo:predicationBuffer:predicationOffset:  : Q112@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQ{?=qqq}{?=qqq}QQ}72@80r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}88@96Q104  imp=0x7ffb0013d9a0

## MPSExternalCNNConvolution
  optional_instance (3):
      - exportWeightsAndBiasesWithCommandBuffer:encoder:weights:weightsDataType:biases:predicationBuffer:predicationOffset:  : v68@0:8@16@24@32I40@44@52Q60  imp=0x7ffb0013d9b8
      - reloadWeightsAndBiases:  : v24@0:8^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}16  imp=0x7ffb0013d9c4
      - reloadWeightsAndBiasesWithCommandBuffer:encoder:weights:weightsDataType:biases:predicationBuffer:predicationOffset:  : v68@0:8@16@24@32I40@44@52Q60  imp=0x7ffb0013d9d0

## MPSExternalCNNConvolutionGradient
  optional_instance (3):
      - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:primaryTextures:primaryInfo:secondaryTextures:secondaryInfo:weightsGradient:biasesGradient:accumulate:predicationBuffer:predicationOffset:  : Q116@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQ{?=qqq}{?=qqq}QQ}72@80@88c96@100Q108  imp=0x7ffb0013d9e8
      - reloadWeights:  : v24@0:8^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}16  imp=0x7ffb0013d9f4
      - reloadWeightsWithCommandBuffer:encoder:weights:weightsDataType:predicationBuffer:predicationOffset:  : v60@0:8@16@24@32I40@44Q52  imp=0x7ffb0013da00

## MPSExternalCNNPoolingAverage
  optional_instance (2):
      - encodeBatchToCommandBuffer:computeCommandEncoder:options:sourceTextures:sourceInfo:destinationTextures:destinationInfo:zeroPadSizeX:zeroPadSizeY:predicationBuffer:predicationOffset:  : Q104@0:8@16@24Q32@40r^{?=QQ{?=qqq}{?=qqq}QQ}48@56r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}64Q72Q80@88Q96  imp=0x7ffb0013da18
      - encodeToCommandBuffer:computeCommandEncoder:options:sourceTexture:sourceInfo:destinationTexture:destinationInfo:zeroPadSizeX:zeroPadSizeY:  : Q88@0:8@16@24Q32@40r^{?=QQ{?=qqq}{?=qqq}QQ}48@56r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}64Q72Q80  imp=0x7ffb0013da24

## MPSExternalCNNPoolingMax

## MPSExternalCNNUnary
  optional_instance (1):
      - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:sourceTextures:sourceInfo:destinationTextures:destinationInfo:predicationBuffer:predicationOffset:  : Q96@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}72@80Q88  imp=0x7ffb0013da38

## MPSExternalMatrixMultiplication
  optional_instance (2):
      - encodeToCommandBuffer:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:predicationBuffer:predicationOffset:  : Q152@0:8@16@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128@136Q144  imp=0x7ffb0013da50
      - encodeToCommandBuffer:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:predicationBuffer:predicationOffset:transA:transB:  : Q160@0:8@16@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128@136Q144c152c156  imp=0x7ffb0013da5c

## MPSExternalMatrixVectorMultiplication
  optional_instance (1):
      - encodeToCommandBuffer:encoder:options:batchSize:matrix:matrixStructure:vector:vectorStructure:result:resultStructure:predicationBuffer:predicationOffset:  : Q112@0:8@16@24Q32Q40@48r^{?=QQQI}56@64r^{?=QQI}72@80r^{?=QQI}88@96Q104  imp=0x7ffb0013da70

## MPSExternalPluginBase
  required_instance (3):
      - initWithDevice:  : @24@0:8@16  imp=0x7ffb00139f38
      - device  : @16@0:8  imp=0x7ffb00139f44
      - maxBatchSize  : Q16@0:8  imp=0x7ffb00139f50

## MPSPlugin

## MTLAllocation
  required_instance (1):
      - allocatedSize  : Q16@0:8  imp=0x7ffb00139f68
  property allocatedSize : TQ,R

## MTLBlitCommandEncoder
  required_instance (23):
      - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb00139f80
      - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ffb00139f8c
      - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ffb00139f98
      - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ffb00139fa4
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ffb00139fb0
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ffb00139fbc
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ffb00139fc8
      - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ffb00139fd4
      - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ffb00139fe0
      - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb00139fec
      - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ffb00139ff8
      - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ffb0013a004
      - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ffb0013a010
      - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb0013a01c
      - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ffb0013a028
      - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb0013a034
      - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0013a040
      - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0013a04c
      - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb0013a058
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb0013a064
      - synchronizeResource:  : v24@0:8@16  imp=0x7ffb0013a070
      - updateFence:  : v24@0:8@16  imp=0x7ffb0013a07c
      - waitForFence:  : v24@0:8@16  imp=0x7ffb0013a088
  optional_instance (2):
      - getTextureAccessCounters:region:mipLevel:slice:resetCounters:countersBuffer:countersBufferOffset:  : v108@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80c88@92Q100  imp=0x7ffb0013da88
      - resetTextureAccessCounters:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ffb0013da94

## MTLBuffer
  required_instance (9):
      - length  : Q16@0:8  imp=0x7ffb0013a0a0
      - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb0013a0ac
      - addDebugMarker:range:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0013a0b8
      - contents  : ^v16@0:8  imp=0x7ffb0013a0c4
      - gpuAddress  : Q16@0:8  imp=0x7ffb0013a0d0
      - newRemoteBufferViewForDevice:  : @24@0:8@16  imp=0x7ffb0013a0dc
      - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ffb0013a0e8
      - remoteStorageBuffer  : @16@0:8  imp=0x7ffb0013a0f4
      - removeAllDebugMarkers  : v16@0:8  imp=0x7ffb0013a100
  property length : TQ,R
  property remoteStorageBuffer : T@"<MTLBuffer>",R
  property gpuAddress : TQ,R

## MTLBufferSPI
  required_instance (5):
      - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb0013a118
      - _aneIOSurface  : ^{__IOSurface=}16@0:8  imp=0x7ffb0013a124
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ffb0013a130
      - newLinearTextureWithDescriptor:offset:bytesPerRow:bytesPerImage:  : @48@0:8@16Q24Q32Q40  imp=0x7ffb0013a13c
      - newTiledTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ffb0013a148
  optional_instance (8):
      - detachBacking  : c16@0:8  imp=0x7ffb0013daa8
      - parentGPUAddress  : Q16@0:8  imp=0x7ffb0013dab4
      - parentGPUSize  : Q16@0:8  imp=0x7ffb0013dac0
      - replaceBackingWithBytesNoCopy:length:deallocator:  : c40@0:8^v16Q24@?32  imp=0x7ffb0013dacc
      - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ffb0013dad8
      - resourceIndex  : Q16@0:8  imp=0x7ffb0013dae4
      - setParentGPUAddress:  : v24@0:8Q16  imp=0x7ffb0013daf0
      - setParentGPUSize:  : v24@0:8Q16  imp=0x7ffb0013dafc
  property iosurface : T^{__IOSurface=},R
  property resourceIndex : TQ,?,R,N
  property parentGPUAddress : TQ,?,N
  property parentGPUSize : TQ,?,N

## MTLCommandBuffer
  required_instance (39):
      - error  : @16@0:8  imp=0x7ffb0013a160
      - GPUStartTime  : d16@0:8  imp=0x7ffb0013a16c
      - enqueue  : v16@0:8  imp=0x7ffb0013a178
      - kernelStartTime  : d16@0:8  imp=0x7ffb0013a184
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb0013a190
      - GPUEndTime  : d16@0:8  imp=0x7ffb0013a19c
      - accelerationStructureCommandEncoder  : @16@0:8  imp=0x7ffb0013a1a8
      - accelerationStructureCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013a1b4
      - addCompletedHandler:  : v24@0:8@?16  imp=0x7ffb0013a1c0
      - addScheduledHandler:  : v24@0:8@?16  imp=0x7ffb0013a1cc
      - blitCommandEncoder  : @16@0:8  imp=0x7ffb0013a1d8
      - blitCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013a1e4
      - commandQueue  : @16@0:8  imp=0x7ffb0013a1f0
      - commit  : v16@0:8  imp=0x7ffb0013a1fc
      - computeCommandEncoder  : @16@0:8  imp=0x7ffb0013a208
      - computeCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013a214
      - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ffb0013a220
      - device  : @16@0:8  imp=0x7ffb0013a22c
      - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ffb0013a238
      - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ffb0013a244
      - errorOptions  : Q16@0:8  imp=0x7ffb0013a250
      - kernelEndTime  : d16@0:8  imp=0x7ffb0013a25c
      - label  : @16@0:8  imp=0x7ffb0013a268
      - logs  : @16@0:8  imp=0x7ffb0013a274
      - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013a280
      - popDebugGroup  : v16@0:8  imp=0x7ffb0013a28c
      - presentDrawable:  : v24@0:8@16  imp=0x7ffb0013a298
      - presentDrawable:afterMinimumDuration:  : v32@0:8@16d24  imp=0x7ffb0013a2a4
      - presentDrawable:atTime:  : v32@0:8@16d24  imp=0x7ffb0013a2b0
      - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013a2bc
      - resourceStateCommandEncoder  : @16@0:8  imp=0x7ffb0013a2c8
      - resourceStateCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013a2d4
      - retainedReferences  : c16@0:8  imp=0x7ffb0013a2e0
      - setLabel:  : v24@0:8@16  imp=0x7ffb0013a2ec
      - status  : Q16@0:8  imp=0x7ffb0013a2f8
      - useResidencySet:  : v24@0:8@16  imp=0x7ffb0013a304
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb0013a310
      - waitUntilCompleted  : v16@0:8  imp=0x7ffb0013a31c
      - waitUntilScheduled  : v16@0:8  imp=0x7ffb0013a328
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
      - deadlineProfile  : @16@0:8  imp=0x7ffb0013a340
      - addPurgedHeap:  : v24@0:8@16  imp=0x7ffb0013a34c
      - addPurgedResource:  : v24@0:8@16  imp=0x7ffb0013a358
      - commitAndWaitUntilSubmittedWithDeadline:  : c24@0:8Q16  imp=0x7ffb0013a364
      - commitWithDeadline:  : v24@0:8Q16  imp=0x7ffb0013a370
      - encodeConditionalAbortEvent:  : v24@0:8@16  imp=0x7ffb0013a37c
      - encodeDashboardFinalizeForResourceGroup:dashboard:value:forIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0013a388
      - encodeDashboardFinalizeForResourceGroup:dashboard:values:indices:count:  : v56@0:8@16Q24r^Q32r^Q40Q48  imp=0x7ffb0013a394
      - encodeDashboardTagForResourceGroup:  : v24@0:8@16  imp=0x7ffb0013a3a0
      - encodeSignalEvent:value:agentMask:  : v40@0:8@16Q24Q32  imp=0x7ffb0013a3ac
      - isProfilingEnabled  : c16@0:8  imp=0x7ffb0013a3b8
      - presentDrawable:options:  : v32@0:8@16@24  imp=0x7ffb0013a3c4
      - profilingResults  : @16@0:8  imp=0x7ffb0013a3d0
      - setLogs:  : v24@0:8@16  imp=0x7ffb0013a3dc
      - setProfilingEnabled:  : v20@0:8c16  imp=0x7ffb0013a3e8
      - setResponsibleTaskIDs:count:  : v28@0:8r^I16I24  imp=0x7ffb0013a3f4
      - setSharedIndirectionTable:  : v20@0:8c16  imp=0x7ffb0013a400
      - sharedIndirectionTable  : c16@0:8  imp=0x7ffb0013a40c
      - userDictionary  : @16@0:8  imp=0x7ffb0013a418
  optional_instance (32):
      - GPUStartTime  : d16@0:8  imp=0x7ffb0013db10
      - kernelStartTime  : d16@0:8  imp=0x7ffb0013db1c
      - setPrivateData:  : v24@0:8@16  imp=0x7ffb0013db28
      - GPUEndTime  : d16@0:8  imp=0x7ffb0013db34
      - doCorruptCBSPI:  : v20@0:8i16  imp=0x7ffb0013db40
      - commitAndHold  : v16@0:8  imp=0x7ffb0013db4c
      - commitAndWaitUntilSubmitted  : c16@0:8  imp=0x7ffb0013db58
      - computeCommandEncoderWithDispatchType:substreamCount:  : @28@0:8Q16I24  imp=0x7ffb0013db64
      - configWithCommandBufferDescriptor:  : v24@0:8@16  imp=0x7ffb0013db70
      - debugBufferContentsWithLength:  : ^v24@0:8^Q16  imp=0x7ffb0013db7c
      - debugCommandEncoder  : @16@0:8  imp=0x7ffb0013db88
      - dropResourceGroups:count:  : v32@0:8r^@16Q24  imp=0x7ffb0013db94
      - encodeCacheHintFinalize:resourceGroups:count:  : v40@0:8Q16r^@24Q32  imp=0x7ffb0013dba0
      - encodeCacheHintTag:resourceGroups:count:  : v40@0:8Q16r^@24Q32  imp=0x7ffb0013dbac
      - encodeSignalEventScheduled:value:  : v32@0:8@16Q24  imp=0x7ffb0013dbb8
      - encodeWaitForEvent:value:timeout:  : v36@0:8@16Q24I32  imp=0x7ffb0013dbc4
      - getListIndex  : Q16@0:8  imp=0x7ffb0013dbd0
      - globalTraceObjectID  : Q16@0:8  imp=0x7ffb0013dbdc
      - kernelEndTime  : d16@0:8  imp=0x7ffb0013dbe8
      - privateData  : @16@0:8  imp=0x7ffb0013dbf4
      - privateDataOffset  : Q16@0:8  imp=0x7ffb0013dc00
      - privateLoggingBuffer  : @16@0:8  imp=0x7ffb0013dc0c
      - protectionOptions  : Q16@0:8  imp=0x7ffb0013dc18
      - sampledComputeCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ffb0013dc24
      - sampledComputeCommandEncoderWithDispatchType:programInfoBuffer:capacity:  : @40@0:8Q16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ffb0013dc30
      - sampledComputeCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ffb0013dc3c
      - sampledRenderCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ffb0013dc48
      - setPrivateDataOffset:  : v24@0:8Q16  imp=0x7ffb0013dc54
      - setPrivateLoggingBuffer:  : v24@0:8@16  imp=0x7ffb0013dc60
      - setProtectionOptions:  : v24@0:8Q16  imp=0x7ffb0013dc6c
      - setResourceGroups:count:  : v32@0:8r^@16Q24  imp=0x7ffb0013dc78
      - videoCommandEncoder  : @16@0:8  imp=0x7ffb0013dc84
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
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb0013a430
      - device  : @16@0:8  imp=0x7ffb0013a43c
      - endEncoding  : v16@0:8  imp=0x7ffb0013a448
      - insertDebugSignpost:  : v24@0:8@16  imp=0x7ffb0013a454
      - label  : @16@0:8  imp=0x7ffb0013a460
      - popDebugGroup  : v16@0:8  imp=0x7ffb0013a46c
      - setLabel:  : v24@0:8@16  imp=0x7ffb0013a478
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C

## MTLCommandEncoderSPI
  required_instance (1):
      - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ffb0013a490

## MTLCommandQueue
  required_instance (11):
      - addResidencySet:  : v24@0:8@16  imp=0x7ffb0013a4a8
      - addResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb0013a4b4
      - commandBuffer  : @16@0:8  imp=0x7ffb0013a4c0
      - commandBufferWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013a4cc
      - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ffb0013a4d8
      - device  : @16@0:8  imp=0x7ffb0013a4e4
      - insertDebugCaptureBoundary  : v16@0:8  imp=0x7ffb0013a4f0
      - label  : @16@0:8  imp=0x7ffb0013a4fc
      - removeResidencySet:  : v24@0:8@16  imp=0x7ffb0013a508
      - removeResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb0013a514
      - setLabel:  : v24@0:8@16  imp=0x7ffb0013a520
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R

## MTLCommandQueueSPI
  required_instance (25):
      - finish  : v16@0:8  imp=0x7ffb0013a538
      - completionQueue  : @16@0:8  imp=0x7ffb0013a544
      - disableCrossQueueHazardTracking  : c16@0:8  imp=0x7ffb0013a550
      - setGPUPriority:  : c24@0:8Q16  imp=0x7ffb0013a55c
      - backgroundTrackingPID  : i16@0:8  imp=0x7ffb0013a568
      - commitQueue  : @16@0:8  imp=0x7ffb0013a574
      - commitSynchronously  : c16@0:8  imp=0x7ffb0013a580
      - commitsWithQoS  : c16@0:8  imp=0x7ffb0013a58c
      - executionEnabled  : c16@0:8  imp=0x7ffb0013a598
      - getBackgroundGPUPriority  : Q16@0:8  imp=0x7ffb0013a5a4
      - getGPUPriority  : Q16@0:8  imp=0x7ffb0013a5b0
      - isOpenGLQueue  : c16@0:8  imp=0x7ffb0013a5bc
      - isProfilingEnabled  : c16@0:8  imp=0x7ffb0013a5c8
      - maxCommandBufferCount  : Q16@0:8  imp=0x7ffb0013a5d4
      - qosLevel  : Q16@0:8  imp=0x7ffb0013a5e0
      - setBackgroundGPUPriority:  : c24@0:8Q16  imp=0x7ffb0013a5ec
      - setBackgroundGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ffb0013a5f8
      - setBackgroundTrackingPID:  : v20@0:8i16  imp=0x7ffb0013a604
      - setCompletionQueue:  : v24@0:8@16  imp=0x7ffb0013a610
      - setExecutionEnabled:  : v20@0:8c16  imp=0x7ffb0013a61c
      - setGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ffb0013a628
      - setProfilingEnabled:  : v20@0:8c16  imp=0x7ffb0013a634
      - setSkipRender:  : v20@0:8c16  imp=0x7ffb0013a640
      - setSubmissionQueue:  : v24@0:8@16  imp=0x7ffb0013a64c
      - skipRender  : c16@0:8  imp=0x7ffb0013a658
  optional_instance (22):
      - StatOptions  : Q16@0:8  imp=0x7ffb0013dc98
      - setCounterInfo:  : v24@0:8@16  imp=0x7ffb0013dca4
      - setStatOptions:  : v24@0:8Q16  imp=0x7ffb0013dcb0
      - StatLocations  : Q16@0:8  imp=0x7ffb0013dcbc
      - setStatEnabled:  : v20@0:8c16  imp=0x7ffb0013dcc8
      - addPerfSampleHandler:  : v24@0:8@?16  imp=0x7ffb0013dcd4
      - availableCounters  : @16@0:8  imp=0x7ffb0013dce0
      - availableCountersAndDict  : @16@0:8  imp=0x7ffb0013dcec
      - counterInfo  : @16@0:8  imp=0x7ffb0013dcf8
      - dispatchAvailableCompletionNotifications  : v16@0:8  imp=0x7ffb0013dd04
      - getRequestedCounters  : @16@0:8  imp=0x7ffb0013dd10
      - getStatLocations  : Q16@0:8  imp=0x7ffb0013dd1c
      - getStatOptions  : Q16@0:8  imp=0x7ffb0013dd28
      - isStatEnabled  : c16@0:8  imp=0x7ffb0013dd34
      - numInternalSampleCounters  : Q16@0:8  imp=0x7ffb0013dd40
      - numRequestedCounters  : Q16@0:8  imp=0x7ffb0013dd4c
      - requestCounters:  : i24@0:8@16  imp=0x7ffb0013dd58
      - requestCounters:withIndex:  : i32@0:8@16Q24  imp=0x7ffb0013dd64
      - setNumInternalSampleCounters:  : v24@0:8Q16  imp=0x7ffb0013dd70
      - setNumRequestedCounters:  : v24@0:8Q16  imp=0x7ffb0013dd7c
      - setStatLocations:  : v24@0:8Q16  imp=0x7ffb0013dd88
      - subdivideCounterList:  : @24@0:8@16  imp=0x7ffb0013dd94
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
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb0013a670
      - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb0013a67c
      - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ffb0013a688
      - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb0013a694
      - dispatchType  : Q16@0:8  imp=0x7ffb0013a6a0
      - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb0013a6ac
      - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0013a6b8
      - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ffb0013a6c4
      - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ffb0013a6d0
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb0013a6dc
      - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013a6e8
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013a6f4
      - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0013a700
      - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013a70c
      - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb0013a718
      - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb0013a724
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0013a730
      - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb0013a73c
      - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb0013a748
      - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb0013a754
      - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb0013a760
      - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013a76c
      - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013a778
      - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013a784
      - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0013a790
      - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb0013a79c
      - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013a7a8
      - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb0013a7b4
      - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb0013a7c0
      - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013a7cc
      - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013a7d8
      - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013a7e4
      - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013a7f0
      - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013a7fc
      - updateFence:  : v24@0:8@16  imp=0x7ffb0013a808
      - useHeap:  : v24@0:8@16  imp=0x7ffb0013a814
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb0013a820
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb0013a82c
      - waitForFence:  : v24@0:8@16  imp=0x7ffb0013a838
  property dispatchType : TQ,R

## MTLComputeCommandEncoderSPI
  required_instance (6):
      - setThreadgroupDistributionMode:  : v24@0:8q16  imp=0x7ffb0013a850
      - newKernelDebugInfo  : @16@0:8  imp=0x7ffb0013a85c
      - setThreadgroupDistributionModeWithClusterGroupIndex:  : v20@0:8I16  imp=0x7ffb0013a868
      - setThreadgroupPackingDisabled:  : v20@0:8c16  imp=0x7ffb0013a874
      - useResidencySet:  : v24@0:8@16  imp=0x7ffb0013a880
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb0013a88c
  optional_instance (19):
      - encodeStartElse  : v16@0:8  imp=0x7ffb0013dda8
      - signalProgress:  : v20@0:8I16  imp=0x7ffb0013ddb4
      - beginVirtualSubstream  : v16@0:8  imp=0x7ffb0013ddc0
      - dispatchThreadsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb0013ddcc
      - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ffb0013ddd8
      - encodeEndDoWhile:offset:comparison:referenceValue:  : c44@0:8@16Q24Q32I40  imp=0x7ffb0013dde4
      - encodeEndIf  : c16@0:8  imp=0x7ffb0013ddf0
      - encodeEndWhile  : c16@0:8  imp=0x7ffb0013ddfc
      - encodeStartDoWhile  : v16@0:8  imp=0x7ffb0013de08
      - encodeStartIf:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffb0013de14
      - encodeStartWhile:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffb0013de20
      - endVirtualSubstream  : v16@0:8  imp=0x7ffb0013de2c
      - insertCompressedTextureReinterpretationFlush  : v16@0:8  imp=0x7ffb0013de38
      - insertUncompressedToCompressedFlush  : v16@0:8  imp=0x7ffb0013de44
      - nextVirtualSubstream  : Q16@0:8  imp=0x7ffb0013de50
      - setSubstream:  : v20@0:8I16  imp=0x7ffb0013de5c
      - useResourceGroup:usage:  : v32@0:8@16Q24  imp=0x7ffb0013de68
      - waitForProgress:  : v20@0:8I16  imp=0x7ffb0013de74
      - waitForVirtualSubstream:  : v24@0:8Q16  imp=0x7ffb0013de80

## MTLComputePipelineState
  required_instance (13):
      - device  : @16@0:8  imp=0x7ffb0013a8a0
      - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb0013a8ac
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb0013a8b8
      - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ffb0013a8c4
      - label  : @16@0:8  imp=0x7ffb0013a8d0
      - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb0013a8dc
      - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb0013a8e8
      - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013a8f4
      - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013a900
      - shaderValidation  : q16@0:8  imp=0x7ffb0013a90c
      - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb0013a918
      - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ffb0013a924
      - threadExecutionWidth  : Q16@0:8  imp=0x7ffb0013a930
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
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb0013a948
      - allocatedSize  : Q16@0:8  imp=0x7ffb0013a954
      - debugInstrumentationData  : @16@0:8  imp=0x7ffb0013a960
      - getComputeKernelTelemetryID  : I16@0:8  imp=0x7ffb0013a96c
      - gpuHandle  : Q16@0:8  imp=0x7ffb0013a978
      - shaderValidationState  : q16@0:8  imp=0x7ffb0013a984
      - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb0013a990
      - textureWriteRoundingMode  : q16@0:8  imp=0x7ffb0013a99c
  optional_instance (2):
      - gpuAddress  : Q16@0:8  imp=0x7ffb0013de98
      - resourceIndex  : Q16@0:8  imp=0x7ffb0013dea4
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
      - device  : @16@0:8  imp=0x7ffb0013a9b0
      - label  : @16@0:8  imp=0x7ffb0013a9bc
      - resolveCounterRange:  : @32@0:8{_NSRange=QQ}16  imp=0x7ffb0013a9c8
      - sampleCount  : Q16@0:8  imp=0x7ffb0013a9d4
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property sampleCount : TQ,R

## MTLDepthStencilState
  required_instance (2):
      - device  : @16@0:8  imp=0x7ffb0013a9e8
      - label  : @16@0:8  imp=0x7ffb0013a9f4
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R

## MTLDevice
  required_instance (118):
      - name  : @16@0:8  imp=0x7ffb0013aa08
      - maxBufferLength  : Q16@0:8  imp=0x7ffb0013aa14
      - newCommandQueue  : @16@0:8  imp=0x7ffb0013aa20
      - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb0013aa2c
      - newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb0013aa38
      - supportsFamily:  : c24@0:8q16  imp=0x7ffb0013aa44
      - maxTransferRate  : Q16@0:8  imp=0x7ffb0013aa50
      - newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb0013aa5c
      - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb0013aa68
      - newSharedTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013aa74
      - accelerationStructureSizesWithDescriptor:  : {?=QQQ}24@0:8@16  imp=0x7ffb0013aa80
      - architecture  : @16@0:8  imp=0x7ffb0013aa8c
      - areBarycentricCoordsSupported  : c16@0:8  imp=0x7ffb0013aa98
      - areProgrammableSamplePositionsSupported  : c16@0:8  imp=0x7ffb0013aaa4
      - areRasterOrderGroupsSupported  : c16@0:8  imp=0x7ffb0013aab0
      - argumentBuffersSupport  : Q16@0:8  imp=0x7ffb0013aabc
      - counterSets  : @16@0:8  imp=0x7ffb0013aac8
      - currentAllocatedSize  : Q16@0:8  imp=0x7ffb0013aad4
      - getDefaultSamplePositions:count:  : v32@0:8^{?=ff}16Q24  imp=0x7ffb0013aae0
      - hasUnifiedMemory  : c16@0:8  imp=0x7ffb0013aaec
      - heapAccelerationStructureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ffb0013aaf8
      - heapAccelerationStructureSizeAndAlignWithSize:  : {?=QQ}24@0:8Q16  imp=0x7ffb0013ab04
      - heapBufferSizeAndAlignWithLength:options:  : {?=QQ}32@0:8Q16Q24  imp=0x7ffb0013ab10
      - heapTextureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ffb0013ab1c
      - isDepth24Stencil8PixelFormatSupported  : c16@0:8  imp=0x7ffb0013ab28
      - isHeadless  : c16@0:8  imp=0x7ffb0013ab34
      - isLowPower  : c16@0:8  imp=0x7ffb0013ab40
      - isRemovable  : c16@0:8  imp=0x7ffb0013ab4c
      - location  : Q16@0:8  imp=0x7ffb0013ab58
      - locationNumber  : Q16@0:8  imp=0x7ffb0013ab64
      - maxArgumentBufferSamplerCount  : Q16@0:8  imp=0x7ffb0013ab70
      - maxThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb0013ab7c
      - maxThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ffb0013ab88
      - maximumConcurrentCompilationTaskCount  : Q16@0:8  imp=0x7ffb0013ab94
      - minimumLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb0013aba0
      - minimumTextureBufferAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb0013abac
      - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013abb8
      - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ffb0013abc4
      - newArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ffb0013abd0
      - newArgumentEncoderWithBufferBinding:  : @24@0:8@16  imp=0x7ffb0013abdc
      - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0013abe8
      - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ffb0013abf4
      - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ffb0013ac00
      - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb0013ac0c
      - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013ac18
      - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ffb0013ac24
      - newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb0013ac30
      - newComputePipelineStateWithFunction:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb0013ac3c
      - newComputePipelineStateWithFunction:error:  : @32@0:8@16^@24  imp=0x7ffb0013ac48
      - newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb0013ac54
      - newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb0013ac60
      - newCounterSampleBufferWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0013ac6c
      - newDefaultLibrary  : @16@0:8  imp=0x7ffb0013ac78
      - newDefaultLibraryWithBundle:error:  : @32@0:8@16^@24  imp=0x7ffb0013ac84
      - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013ac90
      - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ffb0013ac9c
      - newEvent  : @16@0:8  imp=0x7ffb0013aca8
      - newFence  : @16@0:8  imp=0x7ffb0013acb4
      - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013acc0
      - newIOCommandQueueWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0013accc
      - newIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ffb0013acd8
      - newIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb0013ace4
      - newIOHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ffb0013acf0
      - newIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb0013acfc
      - newLibraryWithData:error:  : @32@0:8@16^@24  imp=0x7ffb0013ad08
      - newLibraryWithFile:error:  : @32@0:8@16^@24  imp=0x7ffb0013ad14
      - newLibraryWithSource:options:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ffb0013ad20
      - newLibraryWithSource:options:error:  : @40@0:8@16@24^@32  imp=0x7ffb0013ad2c
      - newLibraryWithStitchedDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb0013ad38
      - newLibraryWithStitchedDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0013ad44
      - newLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb0013ad50
      - newLogStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0013ad5c
      - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013ad68
      - newRenderPipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb0013ad74
      - newRenderPipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0013ad80
      - newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb0013ad8c
      - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb0013ad98
      - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb0013ada4
      - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb0013adb0
      - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb0013adbc
      - newResidencySetWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0013adc8
      - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013add4
      - newSharedEvent  : @16@0:8  imp=0x7ffb0013ade0
      - newSharedEventWithHandle:  : @24@0:8@16  imp=0x7ffb0013adec
      - newSharedTextureWithHandle:  : @24@0:8@16  imp=0x7ffb0013adf8
      - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013ae04
      - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ffb0013ae10
      - peerCount  : I16@0:8  imp=0x7ffb0013ae1c
      - peerGroupID  : Q16@0:8  imp=0x7ffb0013ae28
      - peerIndex  : I16@0:8  imp=0x7ffb0013ae34
      - readWriteTextureSupport  : Q16@0:8  imp=0x7ffb0013ae40
      - recommendedMaxWorkingSetSize  : Q16@0:8  imp=0x7ffb0013ae4c
      - registryID  : Q16@0:8  imp=0x7ffb0013ae58
      - sampleTimestamps:gpuTimestamp:  : v32@0:8^Q16^Q24  imp=0x7ffb0013ae64
      - setShouldMaximizeConcurrentCompilation:  : v20@0:8c16  imp=0x7ffb0013ae70
      - shouldMaximizeConcurrentCompilation  : c16@0:8  imp=0x7ffb0013ae7c
      - sparseTileSizeInBytes  : Q16@0:8  imp=0x7ffb0013ae88
      - sparseTileSizeInBytesForSparsePageSize:  : Q24@0:8q16  imp=0x7ffb0013ae94
      - sparseTileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ffb0013aea0
      - sparseTileSizeWithTextureType:pixelFormat:sampleCount:sparsePageSize:  : {?=QQQ}48@0:8Q16Q24Q32q40  imp=0x7ffb0013aeac
      - supports32BitFloatFiltering  : c16@0:8  imp=0x7ffb0013aeb8
      - supports32BitMSAA  : c16@0:8  imp=0x7ffb0013aec4
      - supportsBCTextureCompression  : c16@0:8  imp=0x7ffb0013aed0
      - supportsCounterSampling:  : c24@0:8Q16  imp=0x7ffb0013aedc
      - supportsDynamicLibraries  : c16@0:8  imp=0x7ffb0013aee8
      - supportsFeatureSet:  : c24@0:8Q16  imp=0x7ffb0013aef4
      - supportsFunctionPointers  : c16@0:8  imp=0x7ffb0013af00
      - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ffb0013af0c
      - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ffb0013af18
      - supportsPullModelInterpolation  : c16@0:8  imp=0x7ffb0013af24
      - supportsQueryTextureLOD  : c16@0:8  imp=0x7ffb0013af30
      - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ffb0013af3c
      - supportsRaytracing  : c16@0:8  imp=0x7ffb0013af48
      - supportsRaytracingFromRender  : c16@0:8  imp=0x7ffb0013af54
      - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ffb0013af60
      - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ffb0013af6c
      - supportsTextureSampleCount:  : c24@0:8Q16  imp=0x7ffb0013af78
      - supportsVertexAmplificationCount:  : c24@0:8Q16  imp=0x7ffb0013af84
  optional_instance (2):
      - convertSparsePixelRegions:toTileRegions:withTileSize:alignmentMode:numRegions:  : v72@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56Q64  imp=0x7ffb0013deb8
      - convertSparseTileRegions:toPixelRegions:withTileSize:numRegions:  : v64@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56  imp=0x7ffb0013dec4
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
      - vendorName  : @16@0:8  imp=0x7ffb0013af98
      - GPUBVHBuilder  : @16@0:8  imp=0x7ffb0013afa4
      - isBCTextureCompressionSupported  : c16@0:8  imp=0x7ffb0013afb0
      - maxTileSamplers  : Q16@0:8  imp=0x7ffb0013afbc
      - minConstantBufferAlignmentBytes  : Q16@0:8  imp=0x7ffb0013afc8
      - newDynamicLibraryFromURL:error:  : @32@0:8@16^@24  imp=0x7ffb0013afd4
      - supportsBGR10A2  : c16@0:8  imp=0x7ffb0013afe0
      - supportsInvariantVertexPosition  : c16@0:8  imp=0x7ffb0013afec
      - supportsMemorylessRenderTargets  : c16@0:8  imp=0x7ffb0013aff8
      - supportsStreamingCodecSignaling  : c16@0:8  imp=0x7ffb0013b004
      - supportsViewportAndScissorArray  : c16@0:8  imp=0x7ffb0013b010
      - acceleratorPort  : I16@0:8  imp=0x7ffb0013b01c
      - defaultTextureWriteRoundingMode  : q16@0:8  imp=0x7ffb0013b028
      - maxInterpolants  : Q16@0:8  imp=0x7ffb0013b034
      - maxTileTextures  : Q16@0:8  imp=0x7ffb0013b040
      - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb0013b04c
      - supportsBufferWithAddressRanges  : c16@0:8  imp=0x7ffb0013b058
      - supportsIndirectDrawAndDispatch  : c16@0:8  imp=0x7ffb0013b064
      - supportsLargeFramebufferConfigs  : c16@0:8  imp=0x7ffb0013b070
      - supportsTextureOutOfBoundsReads  : c16@0:8  imp=0x7ffb0013b07c
      - supportsWritableArrayOfTextures  : c16@0:8  imp=0x7ffb0013b088
      - _deviceWrapper  : @16@0:8  imp=0x7ffb0013b094
      - _registerInterestNotification  : c16@0:8  imp=0x7ffb0013b0a0
      - _removeRequested  : v16@0:8  imp=0x7ffb0013b0ac
      - _setDeviceWrapper:  : v24@0:8@16  imp=0x7ffb0013b0b8
      - _wasRemoved  : v16@0:8  imp=0x7ffb0013b0c4
      - allowLibrariesFromOtherPlatforms  : v16@0:8  imp=0x7ffb0013b0d0
      - areGPUAssertionsEnabled  : c16@0:8  imp=0x7ffb0013b0dc
      - areWritableHeapsEnabled  : c16@0:8  imp=0x7ffb0013b0e8
      - bufferRobustnessSupport  : Q16@0:8  imp=0x7ffb0013b0f4
      - commandBufferErrorOptions  : Q16@0:8  imp=0x7ffb0013b100
      - commandQueueLimit  : Q16@0:8  imp=0x7ffb0013b10c
      - compilerPropagatesThreadPriority:  : v20@0:8B16  imp=0x7ffb0013b118
      - currentCommandQueueCount  : Q16@0:8  imp=0x7ffb0013b124
      - currentPerformanceState  : q16@0:8  imp=0x7ffb0013b130
      - dedicatedMemorySize  : Q16@0:8  imp=0x7ffb0013b13c
      - deserializeInstanceAccelerationStructure:fromBytes:primitiveAccelerationStructures:withDescriptor:  : v48@0:8@16r^v24@32@40  imp=0x7ffb0013b148
      - deserializeInstanceAccelerationStructureFromBytes:primitiveAccelerationStructures:withDescriptor:  : @40@0:8^v16@24@32  imp=0x7ffb0013b154
      - deserializePrimitiveAccelerationStructure:fromBytes:withDescriptor:  : v40@0:8@16r^v24@32  imp=0x7ffb0013b160
      - deserializePrimitiveAccelerationStructureFromBytes:withDescriptor:  : @32@0:8^v16@24  imp=0x7ffb0013b16c
      - deviceCreationFlags  : Q16@0:8  imp=0x7ffb0013b178
      - deviceLinearReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb0013b184
      - deviceLinearTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb0013b190
      - deviceOrFeatureProfileSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ffb0013b19c
      - deviceSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ffb0013b1a8
      - doubleFPConfig  : Q16@0:8  imp=0x7ffb0013b1b4
      - familyName  : @16@0:8  imp=0x7ffb0013b1c0
      - featureProfile  : Q16@0:8  imp=0x7ffb0013b1cc
      - getCompilerConnectionManager:  : ^{MTLCompilerConnectionManager=}20@0:8i16  imp=0x7ffb0013b1d8
      - getMostCompatibleArchitecture:  : @24@0:8@16  imp=0x7ffb0013b1e4
      - halfFPConfig  : Q16@0:8  imp=0x7ffb0013b1f0
      - indirectArgumentBufferCapabilities  : {IndirectArgumentBufferCapabilities=b1b1b1b29}16@0:8  imp=0x7ffb0013b1fc
      - iosurfaceReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb0013b208
      - iosurfaceTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb0013b214
      - isAnisoSampleFixSupported  : c16@0:8  imp=0x7ffb0013b220
      - isCompatibleWithAccelerationStructure:  : c24@0:8{?=II}16  imp=0x7ffb0013b22c
      - isFixedLinePointFillDepthGradientSupported  : c16@0:8  imp=0x7ffb0013b238
      - isFloat32FilteringSupported  : c16@0:8  imp=0x7ffb0013b244
      - isLargeMRTSupported  : c16@0:8  imp=0x7ffb0013b250
      - isMagicMipmapSupported  : c16@0:8  imp=0x7ffb0013b25c
      - isMsaa32bSupported  : c16@0:8  imp=0x7ffb0013b268
      - isPlacementHeapSupported  : c16@0:8  imp=0x7ffb0013b274
      - isRTZRoundingSupported  : c16@0:8  imp=0x7ffb0013b280
      - isVendorSliceCompatibleWithDeploymentTarget:platform:sdkVersion:compilerPluginVersion:  : c32@0:8I16I20I24I28  imp=0x7ffb0013b28c
      - latestSupportedGenericBVHVersion  : Q16@0:8  imp=0x7ffb0013b298
      - libraryCacheStats  : {?=II}16@0:8  imp=0x7ffb0013b2a4
      - limits  : r^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIffIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQ}16@0:8  imp=0x7ffb0013b2b0
      - linearTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb0013b2bc
      - linearTextureArrayAlignmentBytes  : Q16@0:8  imp=0x7ffb0013b2c8
      - linearTextureArrayAlignmentSlice  : Q16@0:8  imp=0x7ffb0013b2d4
      - loadDynamicLibrariesForComputeDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0013b2e0
      - loadDynamicLibrariesForComputeDescriptor:options:error:  : @40@0:8@16Q24^@32  imp=0x7ffb0013b2ec
      - loadDynamicLibrariesForFunction:insertLibraries:error:  : @40@0:8@16@24^@32  imp=0x7ffb0013b2f8
      - loadDynamicLibrariesForFunction:insertLibraries:options:error:  : @48@0:8@16@24Q32^@40  imp=0x7ffb0013b304
      - maxAccelerationStructureLevels  : Q16@0:8  imp=0x7ffb0013b310
      - maxAccelerationStructureTraversalDepth  : Q16@0:8  imp=0x7ffb0013b31c
      - maxColorAttachments  : Q16@0:8  imp=0x7ffb0013b328
      - maxComputeAttributes  : Q16@0:8  imp=0x7ffb0013b334
      - maxComputeBuffers  : Q16@0:8  imp=0x7ffb0013b340
      - maxComputeInlineDataSize  : Q16@0:8  imp=0x7ffb0013b34c
      - maxComputeLocalMemorySizes  : Q16@0:8  imp=0x7ffb0013b358
      - maxComputeSamplers  : Q16@0:8  imp=0x7ffb0013b364
      - maxComputeTextures  : Q16@0:8  imp=0x7ffb0013b370
      - maxComputeThreadgroupMemory  : Q16@0:8  imp=0x7ffb0013b37c
      - maxComputeThreadgroupMemoryAlignmentBytes  : Q16@0:8  imp=0x7ffb0013b388
      - maxConcurrentExecutingCompilationTasks  : Q16@0:8  imp=0x7ffb0013b394
      - maxConstantBufferArguments  : Q16@0:8  imp=0x7ffb0013b3a0
      - maxCustomSamplePositions  : Q16@0:8  imp=0x7ffb0013b3ac
      - maxFenceInstances  : Q16@0:8  imp=0x7ffb0013b3b8
      - maxFragmentBuffers  : Q16@0:8  imp=0x7ffb0013b3c4
      - maxFragmentInlineDataSize  : Q16@0:8  imp=0x7ffb0013b3d0
      - maxFragmentSamplers  : Q16@0:8  imp=0x7ffb0013b3dc
      - maxFragmentTextures  : Q16@0:8  imp=0x7ffb0013b3e8
      - maxFramebufferStorageBits  : Q16@0:8  imp=0x7ffb0013b3f4
      - maxFunctionConstantIndices  : Q16@0:8  imp=0x7ffb0013b400
      - maxIOCommandsInFlight  : Q16@0:8  imp=0x7ffb0013b40c
      - maxIndirectBuffers  : Q16@0:8  imp=0x7ffb0013b418
      - maxIndirectSamplers  : Q16@0:8  imp=0x7ffb0013b424
      - maxIndirectSamplersPerDevice  : Q16@0:8  imp=0x7ffb0013b430
      - maxIndirectTextures  : Q16@0:8  imp=0x7ffb0013b43c
      - maxInterpolatedComponents  : Q16@0:8  imp=0x7ffb0013b448
      - maxLineWidth  : f16@0:8  imp=0x7ffb0013b454
      - maxPointSize  : f16@0:8  imp=0x7ffb0013b460
      - maxPredicatedNestingDepth  : Q16@0:8  imp=0x7ffb0013b46c
      - maxRasterizationRateLayerCount  : Q16@0:8  imp=0x7ffb0013b478
      - maxTessellationFactor  : Q16@0:8  imp=0x7ffb0013b484
      - maxTextureBufferWidth  : Q16@0:8  imp=0x7ffb0013b490
      - maxTextureDepth3D  : Q16@0:8  imp=0x7ffb0013b49c
      - maxTextureDimensionCube  : Q16@0:8  imp=0x7ffb0013b4a8
      - maxTextureHeight2D  : Q16@0:8  imp=0x7ffb0013b4b4
      - maxTextureHeight3D  : Q16@0:8  imp=0x7ffb0013b4c0
      - maxTextureLayers  : Q16@0:8  imp=0x7ffb0013b4cc
      - maxTextureWidth1D  : Q16@0:8  imp=0x7ffb0013b4d8
      - maxTextureWidth2D  : Q16@0:8  imp=0x7ffb0013b4e4
      - maxTextureWidth3D  : Q16@0:8  imp=0x7ffb0013b4f0
      - maxTileBuffers  : Q16@0:8  imp=0x7ffb0013b4fc
      - maxTileInlineDataSize  : Q16@0:8  imp=0x7ffb0013b508
      - maxTotalComputeThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb0013b514
      - maxVertexAmplificationCount  : Q16@0:8  imp=0x7ffb0013b520
      - maxVertexAmplificationFactor  : Q16@0:8  imp=0x7ffb0013b52c
      - maxVertexAttributes  : Q16@0:8  imp=0x7ffb0013b538
      - maxVertexBuffers  : Q16@0:8  imp=0x7ffb0013b544
      - maxVertexInlineDataSize  : Q16@0:8  imp=0x7ffb0013b550
      - maxVertexSamplers  : Q16@0:8  imp=0x7ffb0013b55c
      - maxVertexTextures  : Q16@0:8  imp=0x7ffb0013b568
      - maxViewportCount  : Q16@0:8  imp=0x7ffb0013b574
      - maxVisibilityQueryOffset  : Q16@0:8  imp=0x7ffb0013b580
      - metalAssertionsEnabled  : c16@0:8  imp=0x7ffb0013b58c
      - minBufferNoCopyAlignmentBytes  : Q16@0:8  imp=0x7ffb0013b598
      - minLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb0013b5a4
      - minLinearTextureBaseAddressAlignmentForDescriptor:  : Q24@0:8@16  imp=0x7ffb0013b5b0
      - minLinearTexturePitchAlignmentForDescriptor:mustMatchExactly:  : Q32@0:8@16^Q24  imp=0x7ffb0013b5bc
      - minTilePixels  : Q16@0:8  imp=0x7ffb0013b5c8
      - motionEstimatorCapabilities  : @16@0:8  imp=0x7ffb0013b5d4
      - newAccelerationStructureWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ffb0013b5e0
      - newAccelerationStructureWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ffb0013b5ec
      - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb0013b5f8
      - newAccelerationStructureWithSize:withDescriptor:  : @32@0:8Q16@24  imp=0x7ffb0013b604
      - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ffb0013b610
      - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0013b61c
      - newBinaryLibraryWithOptions:url:error:  : @40@0:8Q16@24^@32  imp=0x7ffb0013b628
      - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013b634
      - newDynamicLibrary:computeDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ffb0013b640
      - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ffb0013b64c
      - newDynamicLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0013b658
      - newDynamicLibraryWithURL:options:error:  : @40@0:8@16Q24^@32  imp=0x7ffb0013b664
      - newEventWithOptions:  : @24@0:8q16  imp=0x7ffb0013b670
      - newIndirectArgumentBufferLayoutWithStructType:  : @24@0:8@16  imp=0x7ffb0013b67c
      - newIndirectCommandBufferWithDescriptor:maxCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb0013b688
      - newIndirectComputeCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb0013b694
      - newIndirectRenderCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb0013b6a0
      - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013b6ac
      - newPerformanceStateAssertion:error:  : @32@0:8q16^@24  imp=0x7ffb0013b6b8
      - newPrecompiledComputePipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ffb0013b6c4
      - newPrecompiledRenderPipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ffb0013b6d0
      - newProfileWithExecutionSize:  : @24@0:8Q16  imp=0x7ffb0013b6dc
      - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013b6e8
      - newRenderPipelineStateWithMeshDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb0013b6f4
      - newRenderPipelineStateWithMeshDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0013b700
      - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb0013b70c
      - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb0013b718
      - newSharedEventWithMachPort:  : @20@0:8I16  imp=0x7ffb0013b724
      - newSharedEventWithOptions:  : @24@0:8q16  imp=0x7ffb0013b730
      - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ffb0013b73c
      - newTextureWithDescriptor:iosurface:plane:slice:  : @48@0:8@16^{__IOSurface=}24Q32Q40  imp=0x7ffb0013b748
      - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ffb0013b754
      - newTiledTextureWithBytesNoCopy:length:deallocator:descriptor:offset:bytesPerRow:  : @64@0:8^v16Q24@?32@40Q48Q56  imp=0x7ffb0013b760
      - newTiledTextureWithBytesNoCopy:length:descriptor:offset:bytesPerRow:  : @56@0:8^v16Q24@32Q40Q48  imp=0x7ffb0013b76c
      - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013b778
      - pipelineCacheStats  : {?=II}16@0:8  imp=0x7ffb0013b784
      - pluginData  : @16@0:8  imp=0x7ffb0013b790
      - productName  : @16@0:8  imp=0x7ffb0013b79c
      - requiredLinearTextureBytesPerRowForDescriptor:  : Q24@0:8@16  imp=0x7ffb0013b7a8
      - requiresBFloat16Emulation  : c16@0:8  imp=0x7ffb0013b7b4
      - requiresMeshShaderEmulation  : c16@0:8  imp=0x7ffb0013b7c0
      - requiresRaytracingEmulation  : c16@0:8  imp=0x7ffb0013b7cc
      - samplerReductionModeSupport  : Q16@0:8  imp=0x7ffb0013b7d8
      - setCommandBufferErrorOptions:  : v24@0:8Q16  imp=0x7ffb0013b7e4
      - setCompilerProcessesCount:  : c20@0:8i16  imp=0x7ffb0013b7f0
      - setGPUAssertionsEnabled:  : v20@0:8c16  imp=0x7ffb0013b7fc
      - setMetalAssertionsEnabled:  : v20@0:8c16  imp=0x7ffb0013b808
      - setPluginData:  : v24@0:8@16  imp=0x7ffb0013b814
      - setWritableHeapsEnabled:  : v20@0:8c16  imp=0x7ffb0013b820
      - sharedMemorySize  : Q16@0:8  imp=0x7ffb0013b82c
      - singleFPConfig  : Q16@0:8  imp=0x7ffb0013b838
      - supportPriorityBand  : c16@0:8  imp=0x7ffb0013b844
      - supports2DLinearTexArraySPI  : c16@0:8  imp=0x7ffb0013b850
      - supports32BitFloatFiltering  : c16@0:8  imp=0x7ffb0013b85c
      - supports32BitMSAA  : c16@0:8  imp=0x7ffb0013b868
      - supports32bpcMSAATextures  : c16@0:8  imp=0x7ffb0013b874
      - supports3DASTCTextures  : c16@0:8  imp=0x7ffb0013b880
      - supports3DBCTextures  : c16@0:8  imp=0x7ffb0013b88c
      - supportsASTCHDRTextureCompression  : c16@0:8  imp=0x7ffb0013b898
      - supportsASTCTextureCompression  : c16@0:8  imp=0x7ffb0013b8a4
      - supportsAlphaYUVFormats  : c16@0:8  imp=0x7ffb0013b8b0
      - supportsAnisoSampleFix  : c16@0:8  imp=0x7ffb0013b8bc
      - supportsArgumentBuffers  : c16@0:8  imp=0x7ffb0013b8c8
      - supportsArgumentBuffersTier2  : c16@0:8  imp=0x7ffb0013b8d4
      - supportsArrayOfSamplers  : c16@0:8  imp=0x7ffb0013b8e0
      - supportsArrayOfTextures  : c16@0:8  imp=0x7ffb0013b8ec
      - supportsAtomicFloat  : c16@0:8  imp=0x7ffb0013b8f8
      - supportsAtomicUlongVoidMinMax  : c16@0:8  imp=0x7ffb0013b904
      - supportsBCTextureCompression  : c16@0:8  imp=0x7ffb0013b910
      - supportsBaseVertexInstanceDrawing  : c16@0:8  imp=0x7ffb0013b91c
      - supportsBfloat16Buffers  : c16@0:8  imp=0x7ffb0013b928
      - supportsBfloat16Format  : c16@0:8  imp=0x7ffb0013b934
      - supportsBinaryArchives  : c16@0:8  imp=0x7ffb0013b940
      - supportsBinaryLibraries  : c16@0:8  imp=0x7ffb0013b94c
      - supportsBlackOrWhiteSamplerBorderColors  : c16@0:8  imp=0x7ffb0013b958
      - supportsBufferBoundsChecking  : c16@0:8  imp=0x7ffb0013b964
      - supportsBufferPrefetchStatistics  : c16@0:8  imp=0x7ffb0013b970
      - supportsBufferWithIOSurface  : c16@0:8  imp=0x7ffb0013b97c
      - supportsBufferlessClientStorageTexture  : c16@0:8  imp=0x7ffb0013b988
      - supportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ffb0013b994
      - supportsColorSpaceConversionMatrixSelection  : c16@0:8  imp=0x7ffb0013b9a0
      - supportsCombinedMSAAStoreAndResolveAction  : c16@0:8  imp=0x7ffb0013b9ac
      - supportsCommandBufferJump  : c16@0:8  imp=0x7ffb0013b9b8
      - supportsCompressedTextureViewSPI  : c16@0:8  imp=0x7ffb0013b9c4
      - supportsComputeCompressedTextureWrite  : c16@0:8  imp=0x7ffb0013b9d0
      - supportsComputeMemoryBarrier  : c16@0:8  imp=0x7ffb0013b9dc
      - supportsConcurrentComputeDispatch  : c16@0:8  imp=0x7ffb0013b9e8
      - supportsConditionalLoadStore  : c16@0:8  imp=0x7ffb0013b9f4
      - supportsCountingOcclusionQuery  : c16@0:8  imp=0x7ffb0013ba00
      - supportsCustomBorderColor  : c16@0:8  imp=0x7ffb0013ba0c
      - supportsDeadlineProfile  : c16@0:8  imp=0x7ffb0013ba18
      - supportsDepthClipMode  : c16@0:8  imp=0x7ffb0013ba24
      - supportsDepthClipModeClampExtended  : c16@0:8  imp=0x7ffb0013ba30
      - supportsDeviceCoherency  : c16@0:8  imp=0x7ffb0013ba3c
      - supportsDevicePartitioning  : c16@0:8  imp=0x7ffb0013ba48
      - supportsDynamicAttributeStride  : c16@0:8  imp=0x7ffb0013ba54
      - supportsDynamicControlPointCount  : c16@0:8  imp=0x7ffb0013ba60
      - supportsDynamicLibraries  : c16@0:8  imp=0x7ffb0013ba6c
      - supportsExplicitVisibilityGroups  : c16@0:8  imp=0x7ffb0013ba78
      - supportsExtendedSamplerLODBiasRange  : c16@0:8  imp=0x7ffb0013ba84
      - supportsExtendedVertexFormats  : c16@0:8  imp=0x7ffb0013ba90
      - supportsExtendedXR10Formats  : c16@0:8  imp=0x7ffb0013ba9c
      - supportsExtendedYUVFormats  : c16@0:8  imp=0x7ffb0013baa8
      - supportsFP32TessFactors  : c16@0:8  imp=0x7ffb0013bab4
      - supportsFastMathInfNaNPropagation  : c16@0:8  imp=0x7ffb0013bac0
      - supportsFillTexture  : c16@0:8  imp=0x7ffb0013bacc
      - supportsFixedLinePointFillDepthGradient  : c16@0:8  imp=0x7ffb0013bad8
      - supportsFloat16BCubicFiltering  : c16@0:8  imp=0x7ffb0013bae4
      - supportsFloat16InfNanFiltering  : c16@0:8  imp=0x7ffb0013baf0
      - supportsForceSeamsOnCubemaps  : c16@0:8  imp=0x7ffb0013bafc
      - supportsForkJoin  : c16@0:8  imp=0x7ffb0013bb08
      - supportsFragmentBufferWrites  : c16@0:8  imp=0x7ffb0013bb14
      - supportsFragmentOnlyEncoders  : c16@0:8  imp=0x7ffb0013bb20
      - supportsFunctionPointers  : c16@0:8  imp=0x7ffb0013bb2c
      - supportsFunctionPointersFromMesh  : c16@0:8  imp=0x7ffb0013bb38
      - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ffb0013bb44
      - supportsGFXIndirectCommandBuffers  : c16@0:8  imp=0x7ffb0013bb50
      - supportsGPUStatistics  : c16@0:8  imp=0x7ffb0013bb5c
      - supportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ffb0013bb68
      - supportsGlobalVariableBindings  : c16@0:8  imp=0x7ffb0013bb74
      - supportsGlobalVariableRelocation  : c16@0:8  imp=0x7ffb0013bb80
      - supportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ffb0013bb8c
      - supportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ffb0013bb98
      - supportsHeapAccelerationStructureAllocation  : c16@0:8  imp=0x7ffb0013bba4
      - supportsHeapWithAddressRanges  : c16@0:8  imp=0x7ffb0013bbb0
      - supportsIABHashForTools  : c16@0:8  imp=0x7ffb0013bbbc
      - supportsImageBlockSampleCoverageControl  : c16@0:8  imp=0x7ffb0013bbc8
      - supportsImageBlocks  : c16@0:8  imp=0x7ffb0013bbd4
      - supportsIndirectStageInRegion  : c16@0:8  imp=0x7ffb0013bbe0
      - supportsIndirectTessellation  : c16@0:8  imp=0x7ffb0013bbec
      - supportsIndirectTextures  : c16@0:8  imp=0x7ffb0013bbf8
      - supportsIndirectWritableTextures  : c16@0:8  imp=0x7ffb0013bc04
      - supportsInt64  : c16@0:8  imp=0x7ffb0013bc10
      - supportsInterchangeTiled  : c16@0:8  imp=0x7ffb0013bc1c
      - supportsLateEvalEvent  : c16@0:8  imp=0x7ffb0013bc28
      - supportsLayeredRendering  : c16@0:8  imp=0x7ffb0013bc34
      - supportsLimitedYUVFormats  : c16@0:8  imp=0x7ffb0013bc40
      - supportsLinearTexture2DArray  : c16@0:8  imp=0x7ffb0013bc4c
      - supportsLinearTextureFromSharedBuffer  : c16@0:8  imp=0x7ffb0013bc58
      - supportsLossyCompression  : c16@0:8  imp=0x7ffb0013bc64
      - supportsMSAADepthResolve  : c16@0:8  imp=0x7ffb0013bc70
      - supportsMSAADepthResolveFilter  : c16@0:8  imp=0x7ffb0013bc7c
      - supportsMSAAStencilResolve  : c16@0:8  imp=0x7ffb0013bc88
      - supportsMSAAStencilResolveFilter  : c16@0:8  imp=0x7ffb0013bc94
      - supportsMemoryOrderAtomics  : c16@0:8  imp=0x7ffb0013bca0
      - supportsMeshRenderDynamicLibraries  : c16@0:8  imp=0x7ffb0013bcac
      - supportsMeshShaders  : c16@0:8  imp=0x7ffb0013bcb8
      - supportsMeshShadersInICB  : c16@0:8  imp=0x7ffb0013bcc4
      - supportsMipLevelsSmallerThanBlockSize  : c16@0:8  imp=0x7ffb0013bcd0
      - supportsMirrorClampToEdgeSamplerMode  : c16@0:8  imp=0x7ffb0013bcdc
      - supportsMutableTier1ArgumentBuffers  : c16@0:8  imp=0x7ffb0013bce8
      - supportsNativeHardwareFP16  : c16@0:8  imp=0x7ffb0013bcf4
      - supportsNonPrivateDepthStencilTextures  : c16@0:8  imp=0x7ffb0013bd00
      - supportsNonPrivateMSAATextures  : c16@0:8  imp=0x7ffb0013bd0c
      - supportsNonSquareTileShaders  : c16@0:8  imp=0x7ffb0013bd18
      - supportsNonUniformThreadgroupSize  : c16@0:8  imp=0x7ffb0013bd24
      - supportsNonZeroTextureWriteLOD  : c16@0:8  imp=0x7ffb0013bd30
      - supportsNorm16BCubicFiltering  : c16@0:8  imp=0x7ffb0013bd3c
      - supportsOpenCLTextureWriteSwizzles  : c16@0:8  imp=0x7ffb0013bd48
      - supportsPacked32TextureBufferWrites  : c16@0:8  imp=0x7ffb0013bd54
      - supportsPartialRenderMemoryBarrier  : c16@0:8  imp=0x7ffb0013bd60
      - supportsPerPlaneCompression  : c16@0:8  imp=0x7ffb0013bd6c
      - supportsPerformanceStateAssertion  : c16@0:8  imp=0x7ffb0013bd78
      - supportsPipelineLibraries  : c16@0:8  imp=0x7ffb0013bd84
      - supportsPlacementHeaps  : c16@0:8  imp=0x7ffb0013bd90
      - supportsPostDepthCoverage  : c16@0:8  imp=0x7ffb0013bd9c
      - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ffb0013bda8
      - supportsPrimitiveRestartOverride  : c16@0:8  imp=0x7ffb0013bdb4
      - supportsProgrammableBlending  : c16@0:8  imp=0x7ffb0013bdc0
      - supportsProgrammableSamplePositions  : c16@0:8  imp=0x7ffb0013bdcc
      - supportsPublicXR10Formats  : c16@0:8  imp=0x7ffb0013bdd8
      - supportsPullModelInterpolation  : c16@0:8  imp=0x7ffb0013bde4
      - supportsQuadGroup  : c16@0:8  imp=0x7ffb0013bdf0
      - supportsQuadReduction  : c16@0:8  imp=0x7ffb0013bdfc
      - supportsQuadShufflesAndBroadcast  : c16@0:8  imp=0x7ffb0013be08
      - supportsQueryTextureLOD  : c16@0:8  imp=0x7ffb0013be14
      - supportsRGBA10A2Gamma  : c16@0:8  imp=0x7ffb0013be20
      - supportsRTZRounding  : c16@0:8  imp=0x7ffb0013be2c
      - supportsRasterOrderGroups  : c16@0:8  imp=0x7ffb0013be38
      - supportsRasterOrderGroupsColorAttachment  : c16@0:8  imp=0x7ffb0013be44
      - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ffb0013be50
      - supportsRayTracingAccelerationStructureCPUDeserialization  : c16@0:8  imp=0x7ffb0013be5c
      - supportsRayTracingBuffersFromTables  : c16@0:8  imp=0x7ffb0013be68
      - supportsRayTracingCurves  : c16@0:8  imp=0x7ffb0013be74
      - supportsRayTracingDirectIntersectionResultAccess  : c16@0:8  imp=0x7ffb0013be80
      - supportsRayTracingExtendedVertexFormats  : c16@0:8  imp=0x7ffb0013be8c
      - supportsRayTracingGPUTableUpdateBuffers  : c16@0:8  imp=0x7ffb0013be98
      - supportsRayTracingICBs  : c16@0:8  imp=0x7ffb0013bea4
      - supportsRayTracingIndirectInstanceAccelerationStructureBuild  : c16@0:8  imp=0x7ffb0013beb0
      - supportsRayTracingMatrixLayout  : c16@0:8  imp=0x7ffb0013bebc
      - supportsRayTracingMultiLevelInstancing  : c16@0:8  imp=0x7ffb0013bec8
      - supportsRayTracingPerComponentMotionInterpolation  : c16@0:8  imp=0x7ffb0013bed4
      - supportsRayTracingPerPrimitiveData  : c16@0:8  imp=0x7ffb0013bee0
      - supportsRayTracingTraversalMetrics  : c16@0:8  imp=0x7ffb0013beec
      - supportsRaytracingFromRender  : c16@0:8  imp=0x7ffb0013bef8
      - supportsReadWriteBufferArguments  : c16@0:8  imp=0x7ffb0013bf04
      - supportsReadWriteTextureArguments  : c16@0:8  imp=0x7ffb0013bf10
      - supportsReadWriteTextureArgumentsTier2  : c16@0:8  imp=0x7ffb0013bf1c
      - supportsReadWriteTextureCubeArguments  : c16@0:8  imp=0x7ffb0013bf28
      - supportsRelaxedTextureViewRequirements  : c16@0:8  imp=0x7ffb0013bf34
      - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ffb0013bf40
      - supportsRenderMemoryBarrier  : c16@0:8  imp=0x7ffb0013bf4c
      - supportsRenderPassWithoutRenderTarget  : c16@0:8  imp=0x7ffb0013bf58
      - supportsRenderTargetTextureRotation  : c16@0:8  imp=0x7ffb0013bf64
      - supportsRenderTextureWrites  : c16@0:8  imp=0x7ffb0013bf70
      - supportsRenderToLinearTextures  : c16@0:8  imp=0x7ffb0013bf7c
      - supportsResourceDetachBacking  : c16@0:8  imp=0x7ffb0013bf88
      - supportsResourceHeaps  : c16@0:8  imp=0x7ffb0013bf94
      - supportsSIMDGroup  : c16@0:8  imp=0x7ffb0013bfa0
      - supportsSIMDGroupMatrix  : c16@0:8  imp=0x7ffb0013bfac
      - supportsSIMDReduction  : c16@0:8  imp=0x7ffb0013bfb8
      - supportsSIMDShuffleAndFill  : c16@0:8  imp=0x7ffb0013bfc4
      - supportsSIMDShufflesAndBroadcast  : c16@0:8  imp=0x7ffb0013bfd0
      - supportsSRGBwrites  : c16@0:8  imp=0x7ffb0013bfdc
      - supportsSampleCount:  : c24@0:8Q16  imp=0x7ffb0013bfe8
      - supportsSamplerAddressModeClampToHalfBorder  : c16@0:8  imp=0x7ffb0013bff4
      - supportsSamplerCompareFunction  : c16@0:8  imp=0x7ffb0013c000
      - supportsSamplerReductionMode  : c16@0:8  imp=0x7ffb0013c00c
      - supportsSeparateDepthStencil  : c16@0:8  imp=0x7ffb0013c018
      - supportsSeparateVisibilityAndShadingRate  : c16@0:8  imp=0x7ffb0013c024
      - supportsSetThreadgroupPackingDisabled  : c16@0:8  imp=0x7ffb0013c030
      - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ffb0013c03c
      - supportsShaderLODAverage  : c16@0:8  imp=0x7ffb0013c048
      - supportsShaderMinLODClamp  : c16@0:8  imp=0x7ffb0013c054
      - supportsSharedFunctionTables  : c16@0:8  imp=0x7ffb0013c060
      - supportsSharedStorageHeapResources  : c16@0:8  imp=0x7ffb0013c06c
      - supportsSharedStorageTextures  : c16@0:8  imp=0x7ffb0013c078
      - supportsSharedTextureHandles  : c16@0:8  imp=0x7ffb0013c084
      - supportsSparseDepthAttachments  : c16@0:8  imp=0x7ffb0013c090
      - supportsSparseHeaps  : c16@0:8  imp=0x7ffb0013c09c
      - supportsSparseTextures  : c16@0:8  imp=0x7ffb0013c0a8
      - supportsStackOverflowErrorCode  : c16@0:8  imp=0x7ffb0013c0b4
      - supportsStatefulDynamicLibraries  : c16@0:8  imp=0x7ffb0013c0c0
      - supportsStencilFeedback  : c16@0:8  imp=0x7ffb0013c0cc
      - supportsTLS  : c16@0:8  imp=0x7ffb0013c0d8
      - supportsTessellation  : c16@0:8  imp=0x7ffb0013c0e4
      - supportsTexture2DMultisampleArray  : c16@0:8  imp=0x7ffb0013c0f0
      - supportsTextureCubeArray  : c16@0:8  imp=0x7ffb0013c0fc
      - supportsTextureSwizzle  : c16@0:8  imp=0x7ffb0013c108
      - supportsTextureWriteRoundingMode:  : c24@0:8q16  imp=0x7ffb0013c114
      - supportsTileShaders  : c16@0:8  imp=0x7ffb0013c120
      - supportsUnalignedVertexFetch  : c16@0:8  imp=0x7ffb0013c12c
      - supportsVariableRateRasterization  : c16@0:8  imp=0x7ffb0013c138
      - supportsVertexAmplification  : c16@0:8  imp=0x7ffb0013c144
      - supportsVirtualSubstreams  : c16@0:8  imp=0x7ffb0013c150
      - supportsYCBCRFormats  : c16@0:8  imp=0x7ffb0013c15c
      - supportsYCBCRFormats12  : c16@0:8  imp=0x7ffb0013c168
      - supportsYCBCRFormatsPQ  : c16@0:8  imp=0x7ffb0013c174
      - supportsYCBCRFormatsXR  : c16@0:8  imp=0x7ffb0013c180
      - supportsYCBCRPackedFormats12  : c16@0:8  imp=0x7ffb0013c18c
      - supportsYCBCRPackedFormatsPQ  : c16@0:8  imp=0x7ffb0013c198
      - supportsYCBCRPackedFormatsXR  : c16@0:8  imp=0x7ffb0013c1a4
      - targetDeviceArchitecture  : @16@0:8  imp=0x7ffb0013c1b0
      - targetDeviceInfo  : r^{MTLTargetDeviceArch=QI*}16@0:8  imp=0x7ffb0013c1bc
      - unloadShaderCaches  : v16@0:8  imp=0x7ffb0013c1c8
      - validateDynamicLibrary:state:error:  : c36@0:8@16c24^@28  imp=0x7ffb0013c1d4
      - validateDynamicLibraryDescriptor:error:  : c32@0:8@16^@24  imp=0x7ffb0013c1e0
      - validateDynamicLibraryURL:error:  : c32@0:8@16^@24  imp=0x7ffb0013c1ec
  optional_instance (80):
      - newBufferWithBytesNoCopy:length:options:gpuAddress:deallocator:  : @56@0:8^v16Q24Q32Q40@?48  imp=0x7ffb0013ded8
      - newLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0013dee4
      - tileSizeWithSparsePageSize:textureType:pixelFormat:sampleCount:  : {?=QQQ}48@0:8q16Q24Q32Q40  imp=0x7ffb0013def0
      - compileVisibleFunction:withDescriptor:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ffb0013defc
      - compileVisibleFunction:withDescriptor:destinationBinaryArchive:error:  : v48@0:8@16@24@32^@40  imp=0x7ffb0013df08
      - compileVisibleFunction:withDescriptor:error:  : v40@0:8@16@24^@32  imp=0x7ffb0013df14
      - copyIOSurfaceSharedTextureProperties:  : @24@0:8@16  imp=0x7ffb0013df20
      - deserializeCompileTimeStats:addToDictionary:  : v32@0:8@16@24  imp=0x7ffb0013df2c
      - endCollectingPipelineDescriptors  : @16@0:8  imp=0x7ffb0013df38
      - getBVHBuilderLock  : ^{os_unfair_lock_s=I}16@0:8  imp=0x7ffb0013df44
      - getRawBVHBuilderPtr  : @16@0:8  imp=0x7ffb0013df50
      - getShaderCacheKeys  : ^v16@0:8  imp=0x7ffb0013df5c
      - getSurfaceMode:width:height:forId:  : i44@0:8^Q16^I24^I32I40  imp=0x7ffb0013df68
      - indirectArgumentBufferDecodingData  : @16@0:8  imp=0x7ffb0013df74
      - isASTCPixelFormatsSupported  : c16@0:8  imp=0x7ffb0013df80
      - isClampToHalfBorderSupported  : c16@0:8  imp=0x7ffb0013df8c
      - isCustomBorderColorSupported  : c16@0:8  imp=0x7ffb0013df98
      - isFramebufferReadSupported  : c16@0:8  imp=0x7ffb0013dfa4
      - isQuadDataSharingSupported  : c16@0:8  imp=0x7ffb0013dfb0
      - isRGB10A2GammaSupported  : c16@0:8  imp=0x7ffb0013dfbc
      - isSystemDefaultDevice  : c16@0:8  imp=0x7ffb0013dfc8
      - mapShaderSampleBufferWithBuffer:capacity:size:  : c40@0:8^{?=III}16Q24Q32  imp=0x7ffb0013dfd4
      - maximumComputeSubstreams  : I16@0:8  imp=0x7ffb0013dfe0
      - newBufferWithBytes:length:options:gpuAddress:  : @48@0:8r^v16Q24Q32Q40  imp=0x7ffb0013dfec
      - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013dff8
      - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ffb0013e004
      - newBufferWithLength:options:gpuAddress:  : @40@0:8Q16Q24Q32  imp=0x7ffb0013e010
      - newComputePipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ffb0013e01c
      - newComputePipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb0013e028
      - newComputePipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0013e034
      - newComputePipelineStateWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb0013e040
      - newDagStringWithGraphs:  : @24@0:8@16  imp=0x7ffb0013e04c
      - newFunctionWithGLCoreIR:functionType:  : @32@0:8^v16Q24  imp=0x7ffb0013e058
      - newFunctionWithGLCoreIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ffb0013e064
      - newFunctionWithGLESIR:functionType:  : @32@0:8^v16Q24  imp=0x7ffb0013e070
      - newFunctionWithGLESIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ffb0013e07c
      - newFunctionWithGLIR:functionType:  : @32@0:8^v16Q24  imp=0x7ffb0013e088
      - newFunctionWithGLIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ffb0013e094
      - newGLDrawable  : @16@0:8  imp=0x7ffb0013e0a0
      - newIndirectArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ffb0013e0ac
      - newIndirectArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ffb0013e0b8
      - newLateEvalEvent  : @16@0:8  imp=0x7ffb0013e0c4
      - newLibraryWithCIFilters:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb0013e0d0
      - newLibraryWithCIFiltersForComputePipeline:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb0013e0dc
      - newLibraryWithDAG:functions:error:  : @40@0:8@16@24^@32  imp=0x7ffb0013e0e8
      - newLibraryWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb0013e0f4
      - newLibraryWithDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ffb0013e100
      - newLibraryWithGraphs:functions:error:  : @40@0:8@16@24^@32  imp=0x7ffb0013e10c
      - newLibraryWithGraphsSPI:functions:error:  : @40@0:8@16@24^@32  imp=0x7ffb0013e118
      - newLibraryWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb0013e124
      - newLibraryWithStitchedDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ffb0013e130
      - newMotionEstimationPipelineWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013e13c
      - newPipelineLibraryWithFilePath:error:  : @32@0:8@16^@24  imp=0x7ffb0013e148
      - newRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ffb0013e154
      - newRenderPipelineStateWithTileDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb0013e160
      - newRenderPipelineStateWithTileDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0013e16c
      - newResourceGroupFromResources:count:  : @32@0:8r^@16Q24  imp=0x7ffb0013e178
      - newStructTypeWithSerializedData:  : @24@0:8@16  imp=0x7ffb0013e184
      - newTextureLayoutWithDescriptor:isHeapOrBufferBacked:  : @28@0:8@16c24  imp=0x7ffb0013e190
      - newTextureWithBytesNoCopy:length:descriptor:deallocator:  : @48@0:8^v16Q24@32@?40  imp=0x7ffb0013e19c
      - newTileRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ffb0013e1a8
      - reserveGPUAddressRange:  : c32@0:8{_NSRange=QQ}16  imp=0x7ffb0013e1b4
      - reserveResourceIndicesForResourceType:indices:indexCount:  : v40@0:8Q16^Q24Q32  imp=0x7ffb0013e1c0
      - resourcePatchingTypeForResourceType:  : Q24@0:8Q16  imp=0x7ffb0013e1cc
      - serializeComputePipelineDescriptor:  : @24@0:8@16  imp=0x7ffb0013e1d8
      - serializeRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ffb0013e1e4
      - serializeStructType:  : @24@0:8@16  imp=0x7ffb0013e1f0
      - serializeStructType:version:  : @28@0:8@16I24  imp=0x7ffb0013e1fc
      - serializeTileRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ffb0013e208
      - setIndirectArgumentBufferDecodingData:  : v24@0:8@16  imp=0x7ffb0013e214
      - setRawBVHBuilderPtr:  : v24@0:8@16  imp=0x7ffb0013e220
      - setShaderDebugInfoCaching:  : v20@0:8c16  imp=0x7ffb0013e22c
      - setupMPSFunctionTable:  : v24@0:8^{MPSFunctionTable=}16  imp=0x7ffb0013e238
      - shaderDebugInfoCaching  : c16@0:8  imp=0x7ffb0013e244
      - sparseTexturesSupport  : Q16@0:8  imp=0x7ffb0013e250
      - startCollectingPipelineDescriptors  : v16@0:8  imp=0x7ffb0013e25c
      - startCollectingPipelineDescriptorsUsingPrefixForNames:  : v24@0:8@16  imp=0x7ffb0013e268
      - supportsPrimitiveType:  : c24@0:8Q16  imp=0x7ffb0013e274
      - unmapShaderSampleBuffer  : v16@0:8  imp=0x7ffb0013e280
      - writeMeshShaderEmulatorDataStructureHeader:meshShaderPSO:scalingFactor:  : v40@0:8^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16@24Q32  imp=0x7ffb0013e28c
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
      - type  : q16@0:8  imp=0x7ffb0013c200
      - resourceOptions  : Q16@0:8  imp=0x7ffb0013c20c
      - cpuCacheMode  : Q16@0:8  imp=0x7ffb0013c218
      - currentAllocatedSize  : Q16@0:8  imp=0x7ffb0013c224
      - device  : @16@0:8  imp=0x7ffb0013c230
      - hazardTrackingMode  : Q16@0:8  imp=0x7ffb0013c23c
      - label  : @16@0:8  imp=0x7ffb0013c248
      - maxAvailableSizeWithAlignment:  : Q24@0:8Q16  imp=0x7ffb0013c254
      - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013c260
      - newAccelerationStructureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ffb0013c26c
      - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ffb0013c278
      - newAccelerationStructureWithSize:offset:  : @32@0:8Q16Q24  imp=0x7ffb0013c284
      - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb0013c290
      - newBufferWithLength:options:offset:  : @40@0:8Q16Q24Q32  imp=0x7ffb0013c29c
      - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013c2a8
      - newTextureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ffb0013c2b4
      - setLabel:  : v24@0:8@16  imp=0x7ffb0013c2c0
      - setPurgeableState:  : Q24@0:8Q16  imp=0x7ffb0013c2cc
      - size  : Q16@0:8  imp=0x7ffb0013c2d8
      - storageMode  : Q16@0:8  imp=0x7ffb0013c2e4
      - usedSize  : Q16@0:8  imp=0x7ffb0013c2f0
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
      - formattedDescription:  : @24@0:8Q16  imp=0x7ffb0013c308
      - memoryPoolId  : Q16@0:8  imp=0x7ffb0013c314
      - newAccelerationStructureWithSize:offset:resourceIndex:  : @40@0:8Q16Q24Q32  imp=0x7ffb0013c320
      - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb0013c32c
      - unfilteredResourceOptions  : Q16@0:8  imp=0x7ffb0013c338
  optional_instance (4):
      - detachBacking  : c16@0:8  imp=0x7ffb0013e2a0
      - gpuAddress  : Q16@0:8  imp=0x7ffb0013e2ac
      - protectionOptions  : Q16@0:8  imp=0x7ffb0013e2b8
      - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ffb0013e2c4
  property unfilteredResourceOptions : TQ,R
  property gpuAddress : TQ,?,R,N
  property protectionOptions : TQ,?,R,N
  property memoryPoolId : TQ,R,N

## MTLIndirectArgumentEncoder
  required_instance (15):
      - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013c350
      - alignment  : Q16@0:8  imp=0x7ffb0013c35c
      - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ffb0013c368
      - device  : @16@0:8  imp=0x7ffb0013c374
      - encodedLength  : Q16@0:8  imp=0x7ffb0013c380
      - label  : @16@0:8  imp=0x7ffb0013c38c
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013c398
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0013c3a4
      - setLabel:  : v24@0:8@16  imp=0x7ffb0013c3b0
      - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013c3bc
      - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013c3c8
      - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013c3d4
      - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013c3e0
      - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013c3ec
      - setIndirectArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ffb0013c3f8
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property encodedLength : TQ,R
  property alignment : TQ,R

## MTLIndirectArgumentEncoderSPI
  required_instance (1):
      - layout  : @16@0:8  imp=0x7ffb0013c410
  property layout : T@"_MTLIndirectArgumentBufferLayout",R,N

## MTLIndirectCommandBuffer
  required_instance (5):
      - resetWithRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb0013c428
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb0013c434
      - indirectComputeCommandAtIndex:  : @24@0:8Q16  imp=0x7ffb0013c440
      - indirectRenderCommandAtIndex:  : @24@0:8Q16  imp=0x7ffb0013c44c
      - size  : Q16@0:8  imp=0x7ffb0013c458
  property size : TQ,R
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLIndirectCommandBufferSPI
  required_instance (4):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb0013c470
      - getHeader:headerSize:  : v32@0:8^^v16^Q24  imp=0x7ffb0013c47c
      - gpuHandle  : Q16@0:8  imp=0x7ffb0013c488
      - storageMode  : Q16@0:8  imp=0x7ffb0013c494
  optional_instance (2):
      - gpuAddress  : Q16@0:8  imp=0x7ffb0013e2d8
      - resourceIndex  : Q16@0:8  imp=0x7ffb0013e2e4
  property uniqueIdentifier : TQ,R
  property storageMode : TQ,R
  property gpuAddress : TQ,?,R,N
  property resourceIndex : TQ,?,R,N
  property gpuHandle : TQ,R

## MTLIndirectComputeCommand
  required_instance (11):
      - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013c4a8
      - clearBarrier  : v16@0:8  imp=0x7ffb0013c4b4
      - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb0013c4c0
      - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb0013c4cc
      - reset  : v16@0:8  imp=0x7ffb0013c4d8
      - setBarrier  : v16@0:8  imp=0x7ffb0013c4e4
      - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb0013c4f0
      - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb0013c4fc
      - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0013c508
      - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb0013c514
      - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013c520

## MTLIndirectComputeCommandEncoder
  required_instance (1):
      - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ffb0013c538

## MTLIndirectComputeCommandEncoderSPI
  required_instance (1):
      - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ffb0013c550

## MTLIndirectComputeCommandSPI
  required_instance (12):
      - dispatchThreadgroupsArguments  : @16@0:8  imp=0x7ffb0013c568
      - dispatchThreadsArguments  : @16@0:8  imp=0x7ffb0013c574
      - getCommandType  : Q16@0:8  imp=0x7ffb0013c580
      - getImageBlockSize  : @16@0:8  imp=0x7ffb0013c58c
      - getKernelAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb0013c598
      - getKernelBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb0013c5a4
      - getKernelBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb0013c5b0
      - getOptimizedStatus  : Q16@0:8  imp=0x7ffb0013c5bc
      - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb0013c5c8
      - getStageInRegion  : {?={?=QQQ}{?=QQQ}}16@0:8  imp=0x7ffb0013c5d4
      - getThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ffb0013c5e0
      - hasBarrier  : c16@0:8  imp=0x7ffb0013c5ec

## MTLIndirectRenderCommand
  required_instance (16):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013c600
      - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013c60c
      - clearBarrier  : v16@0:8  imp=0x7ffb0013c618
      - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ffb0013c624
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb0013c630
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb0013c63c
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb0013c648
      - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v96@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88  imp=0x7ffb0013c654
      - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb0013c660
      - reset  : v16@0:8  imp=0x7ffb0013c66c
      - setBarrier  : v16@0:8  imp=0x7ffb0013c678
      - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013c684
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013c690
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013c69c
      - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb0013c6a8
      - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0013c6b4

## MTLIndirectRenderCommandEncoder
  required_instance (1):
      - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ffb0013c6c8

## MTLIndirectRenderCommandEncoderSPI
  required_instance (1):
      - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ffb0013c6e0

## MTLIndirectRenderCommandSPI
  required_instance (25):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013c6f8
      - clearBarrier  : v16@0:8  imp=0x7ffb0013c704
      - drawArguments  : @16@0:8  imp=0x7ffb0013c710
      - drawIndexedArguments  : @16@0:8  imp=0x7ffb0013c71c
      - drawIndexedPatchesArguments  : @16@0:8  imp=0x7ffb0013c728
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb0013c734
      - drawMeshThreadgroupsArguments  : @16@0:8  imp=0x7ffb0013c740
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb0013c74c
      - drawMeshThreadsArguments  : @16@0:8  imp=0x7ffb0013c758
      - drawPatchesArguments  : @16@0:8  imp=0x7ffb0013c764
      - getCommandType  : Q16@0:8  imp=0x7ffb0013c770
      - getFragmentBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb0013c77c
      - getFragmentBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb0013c788
      - getMeshBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb0013c794
      - getObjectBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb0013c7a0
      - getObjectThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ffb0013c7ac
      - getOptimizedStatus  : Q16@0:8  imp=0x7ffb0013c7b8
      - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb0013c7c4
      - getTessellationFactorArguments  : @16@0:8  imp=0x7ffb0013c7d0
      - getVertexAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb0013c7dc
      - getVertexBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb0013c7e8
      - getVertexBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb0013c7f4
      - hasBarrier  : c16@0:8  imp=0x7ffb0013c800
      - setBarrier  : v16@0:8  imp=0x7ffb0013c80c
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013c818

## MTLParallelRenderCommandEncoder
  required_instance (7):
      - renderCommandEncoder  : @16@0:8  imp=0x7ffb0013c830
      - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013c83c
      - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013c848
      - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb0013c854
      - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb0013c860
      - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb0013c86c
      - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb0013c878

## MTLParallelRenderCommandEncoderSPI
  required_instance (2):
      - separateCommits  : c16@0:8  imp=0x7ffb0013c890
      - setSeparateCommits:  : v20@0:8c16  imp=0x7ffb0013c89c
  optional_instance (1):
      - sampledRenderCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ffb0013e2f8
  property separateCommits : Tc

## MTLPerformanceStateAssertion
  required_instance (2):
      - requestedPerformanceState  : q16@0:8  imp=0x7ffb0013c8b0
      - wasPerformanceStateAssertionMaintained  : c16@0:8  imp=0x7ffb0013c8bc
  property requestedPerformanceState : Tq,R
  property wasPerformanceStateAssertionMaintained : Tc,R

## MTLPipelineStateWithProgramAddressTable
  required_instance (1):
      - pipelineBinaries  : @16@0:8  imp=0x7ffb0013c8d0

## MTLRenderCommandEncoder
  required_instance (129):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013c8e8
      - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ffb0013c8f4
      - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013c900
      - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013c90c
      - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ffb0013c918
      - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013c924
      - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ffb0013c930
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb0013c93c
      - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ffb0013c948
      - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ffb0013c954
      - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ffb0013c960
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ffb0013c96c
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ffb0013c978
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb0013c984
      - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ffb0013c990
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb0013c99c
      - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffb0013c9a8
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb0013c9b4
      - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ffb0013c9c0
      - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ffb0013c9cc
      - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ffb0013c9d8
      - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ffb0013c9e4
      - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ffb0013c9f0
      - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb0013c9fc
      - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb0013ca08
      - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0013ca14
      - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb0013ca20
      - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ffb0013ca2c
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb0013ca38
      - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ffb0013ca44
      - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013ca50
      - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013ca5c
      - setCullMode:  : v24@0:8Q16  imp=0x7ffb0013ca68
      - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ffb0013ca74
      - setDepthClipMode:  : v24@0:8Q16  imp=0x7ffb0013ca80
      - setDepthStencilState:  : v24@0:8@16  imp=0x7ffb0013ca8c
      - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb0013ca98
      - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb0013caa4
      - setFragmentAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cab0
      - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013cabc
      - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013cac8
      - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0013cad4
      - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb0013cae0
      - setFragmentIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013caec
      - setFragmentIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013caf8
      - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cb04
      - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0013cb10
      - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb0013cb1c
      - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013cb28
      - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cb34
      - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013cb40
      - setFragmentVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cb4c
      - setFragmentVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013cb58
      - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ffb0013cb64
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013cb70
      - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013cb7c
      - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0013cb88
      - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb0013cb94
      - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cba0
      - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0013cbac
      - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb0013cbb8
      - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cbc4
      - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013cbd0
      - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013cbdc
      - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0013cbe8
      - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb0013cbf4
      - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cc00
      - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0013cc0c
      - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb0013cc18
      - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013cc24
      - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cc30
      - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013cc3c
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013cc48
      - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb0013cc54
      - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ffb0013cc60
      - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ffb0013cc6c
      - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ffb0013cc78
      - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb0013cc84
      - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb0013cc90
      - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ffb0013cc9c
      - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ffb0013cca8
      - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb0013ccb4
      - setTileAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013ccc0
      - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013cccc
      - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013ccd8
      - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0013cce4
      - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb0013ccf0
      - setTileIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013ccfc
      - setTileIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013cd08
      - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cd14
      - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0013cd20
      - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb0013cd2c
      - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cd38
      - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013cd44
      - setTileVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cd50
      - setTileVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013cd5c
      - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ffb0013cd68
      - setVertexAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cd74
      - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ffb0013cd80
      - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0013cd8c
      - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013cd98
      - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb0013cda4
      - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb0013cdb0
      - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0013cdbc
      - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb0013cdc8
      - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb0013cdd4
      - setVertexIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cde0
      - setVertexIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013cdec
      - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cdf8
      - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0013ce04
      - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb0013ce10
      - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013ce1c
      - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013ce28
      - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013ce34
      - setVertexVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013ce40
      - setVertexVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013ce4c
      - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ffb0013ce58
      - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ffb0013ce64
      - textureBarrier  : v16@0:8  imp=0x7ffb0013ce70
      - tileHeight  : Q16@0:8  imp=0x7ffb0013ce7c
      - tileWidth  : Q16@0:8  imp=0x7ffb0013ce88
      - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ffb0013ce94
      - useHeap:  : v24@0:8@16  imp=0x7ffb0013cea0
      - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ffb0013ceac
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb0013ceb8
      - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffb0013cec4
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb0013ced0
      - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb0013cedc
      - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ffb0013cee8
  property tileWidth : TQ,R
  property tileHeight : TQ,R

## MTLRenderCommandEncoderSPI
  required_instance (36):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013cf00
      - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013cf0c
      - addSplitHandler:  : v24@0:8@?16  imp=0x7ffb0013cf18
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb0013cf24
      - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffb0013cf30
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb0013cf3c
      - isMemorylessRender  : c16@0:8  imp=0x7ffb0013cf48
      - setDepthClipModeSPI:  : v24@0:8Q16  imp=0x7ffb0013cf54
      - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ffb0013cf60
      - setLineWidth:  : v20@0:8f16  imp=0x7ffb0013cf6c
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013cf78
      - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013cf84
      - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0013cf90
      - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb0013cf9c
      - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cfa8
      - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0013cfb4
      - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb0013cfc0
      - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cfcc
      - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013cfd8
      - setMeshVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013cfe4
      - setMeshVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013cff0
      - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013cffc
      - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0013d008
      - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb0013d014
      - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013d020
      - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0013d02c
      - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb0013d038
      - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013d044
      - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013d050
      - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013d05c
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013d068
      - setObjectVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013d074
      - setObjectVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013d080
      - setVertexAmplificationMode:value:  : v32@0:8Q16Q24  imp=0x7ffb0013d08c
      - useResidencySet:  : v24@0:8@16  imp=0x7ffb0013d098
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb0013d0a4
  optional_instance (30):
      - setDepthCleared  : v16@0:8  imp=0x7ffb0013e310
      - dispatchThreadsPerTile:inRegion:  : v88@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40  imp=0x7ffb0013e31c
      - dispatchThreadsPerTile:inRegion:withRenderTargetArrayIndex:  : v92@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40I88  imp=0x7ffb0013e328
      - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ffb0013e334
      - setAlphaTestReferenceValue:  : v20@0:8f16  imp=0x7ffb0013e340
      - setClipPlane:p2:p3:p4:atIndex:  : v40@0:8f16f20f24f28Q32  imp=0x7ffb0013e34c
      - setColorResolveTexture:slice:depthPlane:level:atIndex:  : v56@0:8@16Q24Q32Q40Q48  imp=0x7ffb0013e358
      - setColorResolveTexture:slice:depthPlane:level:yInvert:atIndex:  : v60@0:8@16Q24Q32Q40c48Q52  imp=0x7ffb0013e364
      - setCommandDataCorruptModeSPI:  : v24@0:8Q16  imp=0x7ffb0013e370
      - setDepthResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0013e37c
      - setDepthResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ffb0013e388
      - setFragmentSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ffb0013e394
      - setMeshAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013e3a0
      - setMeshIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013e3ac
      - setMeshIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013e3b8
      - setObjectAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013e3c4
      - setObjectIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013e3d0
      - setObjectIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013e3dc
      - setPointSize:  : v20@0:8f16  imp=0x7ffb0013e3e8
      - setPrimitiveRestartEnabled:  : v20@0:8c16  imp=0x7ffb0013e3f4
      - setPrimitiveRestartEnabled:index:  : v28@0:8c16Q20  imp=0x7ffb0013e400
      - setProvokingVertexMode:  : v24@0:8Q16  imp=0x7ffb0013e40c
      - setStencilCleared  : v16@0:8  imp=0x7ffb0013e418
      - setStencilResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0013e424
      - setStencilResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ffb0013e430
      - setTransformFeedbackState:  : v24@0:8Q16  imp=0x7ffb0013e43c
      - setTriangleFrontFillMode:backFillMode:  : v32@0:8Q16Q24  imp=0x7ffb0013e448
      - setVertexSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ffb0013e454
      - setViewportTransformEnabled:  : v20@0:8c16  imp=0x7ffb0013e460
      - useResourceGroup:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffb0013e46c

## MTLRenderPipelineState
  required_instance (18):
      - maxTotalThreadgroupsPerMeshGrid  : Q16@0:8  imp=0x7ffb0013d0b8
      - device  : @16@0:8  imp=0x7ffb0013d0c4
      - functionHandleWithFunction:stage:  : @32@0:8@16Q24  imp=0x7ffb0013d0d0
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb0013d0dc
      - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ffb0013d0e8
      - imageblockSampleLength  : Q16@0:8  imp=0x7ffb0013d0f4
      - label  : @16@0:8  imp=0x7ffb0013d100
      - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ffb0013d10c
      - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ffb0013d118
      - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb0013d124
      - meshThreadExecutionWidth  : Q16@0:8  imp=0x7ffb0013d130
      - newIntersectionFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ffb0013d13c
      - newRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb0013d148
      - newVisibleFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ffb0013d154
      - objectThreadExecutionWidth  : Q16@0:8  imp=0x7ffb0013d160
      - shaderValidation  : q16@0:8  imp=0x7ffb0013d16c
      - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ffb0013d178
      - threadgroupSizeMatchesTileSize  : c16@0:8  imp=0x7ffb0013d184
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
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb0013d198
      - setEmulationMeshMaxVertexCount:  : v24@0:8Q16  imp=0x7ffb0013d1a4
      - tileFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb0013d1b0
      - meshFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb0013d1bc
      - allocatedSize  : Q16@0:8  imp=0x7ffb0013d1c8
      - emulationMeshMaxPrimitiveCount  : Q16@0:8  imp=0x7ffb0013d1d4
      - emulationMeshMaxVertexCount  : Q16@0:8  imp=0x7ffb0013d1e0
      - emulationMeshPrefixSum1PSO  : @16@0:8  imp=0x7ffb0013d1ec
      - emulationMeshPrefixSum2PSO  : @16@0:8  imp=0x7ffb0013d1f8
      - emulationMeshPrefixSum3PSO  : @16@0:8  imp=0x7ffb0013d204
      - emulationMeshShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ffb0013d210
      - emulationMeshShaderPSO  : @16@0:8  imp=0x7ffb0013d21c
      - emulationMeshSize  : Q16@0:8  imp=0x7ffb0013d228
      - emulationNoObjectPrefixSumPSO  : @16@0:8  imp=0x7ffb0013d234
      - emulationObjectPrefixSumPSO  : @16@0:8  imp=0x7ffb0013d240
      - emulationObjectShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ffb0013d24c
      - emulationObjectShaderPSO  : @16@0:8  imp=0x7ffb0013d258
      - emulationPayloadMemoryLength  : Q16@0:8  imp=0x7ffb0013d264
      - emulationPrimitiveTopology  : Q16@0:8  imp=0x7ffb0013d270
      - emulationVertexShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ffb0013d27c
      - fragmentDebugInstrumentationData  : @16@0:8  imp=0x7ffb0013d288
      - fragmentFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb0013d294
      - getFragmentShaderTelemetryID  : I16@0:8  imp=0x7ffb0013d2a0
      - getVertexShaderTelemetryID  : I16@0:8  imp=0x7ffb0013d2ac
      - gpuHandle  : Q16@0:8  imp=0x7ffb0013d2b8
      - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ffb0013d2c4
      - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ffb0013d2d0
      - meshDebugInstrumentationData  : @16@0:8  imp=0x7ffb0013d2dc
      - meshThreadExecutionWidth  : Q16@0:8  imp=0x7ffb0013d2e8
      - newFragmentIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013d2f4
      - newFragmentShaderDebugInfo  : @16@0:8  imp=0x7ffb0013d300
      - newRenderPipelineStateWithAdditionalBinaryFunctions:fragmentAdditionalBinaryFunctions:error:  : @40@0:8@16@24^@32  imp=0x7ffb0013d30c
      - newTileIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013d318
      - newTileRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb0013d324
      - newVertexIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013d330
      - newVertexShaderDebugInfo  : @16@0:8  imp=0x7ffb0013d33c
      - newVisibleFunctionTableFromFragmentStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013d348
      - newVisibleFunctionTableFromMeshStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013d354
      - newVisibleFunctionTableFromObjectStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013d360
      - newVisibleFunctionTableFromTileStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013d36c
      - newVisibleFunctionTableFromVertexStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013d378
      - objectDebugInstrumentationData  : @16@0:8  imp=0x7ffb0013d384
      - objectFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb0013d390
      - objectThreadExecutionWidth  : Q16@0:8  imp=0x7ffb0013d39c
      - setEmulationMeshMaxPrimitiveCount:  : v24@0:8Q16  imp=0x7ffb0013d3a8
      - setEmulationMeshShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ffb0013d3b4
      - setEmulationMeshShaderPSO:  : v24@0:8@16  imp=0x7ffb0013d3c0
      - setEmulationMeshSize:  : v24@0:8Q16  imp=0x7ffb0013d3cc
      - setEmulationObjectShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ffb0013d3d8
      - setEmulationObjectShaderPSO:  : v24@0:8@16  imp=0x7ffb0013d3e4
      - setEmulationPayloadMemoryLength:  : v24@0:8Q16  imp=0x7ffb0013d3f0
      - setEmulationPrimitiveTopology:  : v24@0:8Q16  imp=0x7ffb0013d3fc
      - setEmulationVertexShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ffb0013d408
      - setUsesMeshShaderEmulation:  : v20@0:8c16  imp=0x7ffb0013d414
      - shaderValidationState  : q16@0:8  imp=0x7ffb0013d420
      - textureWriteRoundingMode  : q16@0:8  imp=0x7ffb0013d42c
      - tileDebugInstrumentationData  : @16@0:8  imp=0x7ffb0013d438
      - usesMeshShaderEmulation  : c16@0:8  imp=0x7ffb0013d444
      - vertexDebugInstrumentationData  : @16@0:8  imp=0x7ffb0013d450
      - vertexFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb0013d45c
  optional_instance (5):
      - explicitVisibilityGroupID  : I16@0:8  imp=0x7ffb0013e480
      - gpuAddress  : Q16@0:8  imp=0x7ffb0013e48c
      - newMeshIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013e498
      - newObjectIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb0013e4a4
      - resourceIndex  : Q16@0:8  imp=0x7ffb0013e4b0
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
      - resourceOptions  : Q16@0:8  imp=0x7ffb0013d470
      - allocatedSize  : Q16@0:8  imp=0x7ffb0013d47c
      - cpuCacheMode  : Q16@0:8  imp=0x7ffb0013d488
      - device  : @16@0:8  imp=0x7ffb0013d494
      - hazardTrackingMode  : Q16@0:8  imp=0x7ffb0013d4a0
      - heap  : @16@0:8  imp=0x7ffb0013d4ac
      - heapOffset  : Q16@0:8  imp=0x7ffb0013d4b8
      - isAliasable  : c16@0:8  imp=0x7ffb0013d4c4
      - label  : @16@0:8  imp=0x7ffb0013d4d0
      - makeAliasable  : v16@0:8  imp=0x7ffb0013d4dc
      - setLabel:  : v24@0:8@16  imp=0x7ffb0013d4e8
      - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ffb0013d4f4
      - setPurgeableState:  : Q24@0:8Q16  imp=0x7ffb0013d500
      - storageMode  : Q16@0:8  imp=0x7ffb0013d50c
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
      - isWriteComplete  : c16@0:8  imp=0x7ffb0013d520
      - allocationID  : Q16@0:8  imp=0x7ffb0013d52c
      - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ffb0013d538
      - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ffb0013d544
      - doesAliasResource:  : c24@0:8@16  imp=0x7ffb0013d550
      - isComplete  : c16@0:8  imp=0x7ffb0013d55c
      - isPurgeable  : c16@0:8  imp=0x7ffb0013d568
      - protectionOptions  : Q16@0:8  imp=0x7ffb0013d574
      - responsibleProcess  : i16@0:8  imp=0x7ffb0013d580
      - setResponsibleProcess:  : v20@0:8i16  imp=0x7ffb0013d58c
      - unfilteredResourceOptions  : Q16@0:8  imp=0x7ffb0013d598
      - waitUntilComplete  : v16@0:8  imp=0x7ffb0013d5a4
  optional_instance (1):
      - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ffb0013e4c8
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R

## MTLTexture
  required_instance (34):
      - swizzle  : {?=CCCC}16@0:8  imp=0x7ffb0013d5b8
      - compressionType  : q16@0:8  imp=0x7ffb0013d5c4
      - allowGPUOptimizedContents  : c16@0:8  imp=0x7ffb0013d5d0
      - arrayLength  : Q16@0:8  imp=0x7ffb0013d5dc
      - buffer  : @16@0:8  imp=0x7ffb0013d5e8
      - bufferBytesPerRow  : Q16@0:8  imp=0x7ffb0013d5f4
      - bufferOffset  : Q16@0:8  imp=0x7ffb0013d600
      - depth  : Q16@0:8  imp=0x7ffb0013d60c
      - getBytes:bytesPerRow:bytesPerImage:fromRegion:mipmapLevel:slice:  : v104@0:8^v16Q24Q32{?={?=QQQ}{?=QQQ}}40Q88Q96  imp=0x7ffb0013d618
      - getBytes:bytesPerRow:fromRegion:mipmapLevel:  : v88@0:8^v16Q24{?={?=QQQ}{?=QQQ}}32Q80  imp=0x7ffb0013d624
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb0013d630
      - height  : Q16@0:8  imp=0x7ffb0013d63c
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ffb0013d648
      - iosurfacePlane  : Q16@0:8  imp=0x7ffb0013d654
      - isFramebufferOnly  : c16@0:8  imp=0x7ffb0013d660
      - isShareable  : c16@0:8  imp=0x7ffb0013d66c
      - mipmapLevelCount  : Q16@0:8  imp=0x7ffb0013d678
      - newRemoteTextureViewForDevice:  : @24@0:8@16  imp=0x7ffb0013d684
      - newSharedTextureHandle  : @16@0:8  imp=0x7ffb0013d690
      - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ffb0013d69c
      - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ffb0013d6a8
      - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ffb0013d6b4
      - parentRelativeLevel  : Q16@0:8  imp=0x7ffb0013d6c0
      - parentRelativeSlice  : Q16@0:8  imp=0x7ffb0013d6cc
      - parentTexture  : @16@0:8  imp=0x7ffb0013d6d8
      - pixelFormat  : Q16@0:8  imp=0x7ffb0013d6e4
      - remoteStorageTexture  : @16@0:8  imp=0x7ffb0013d6f0
      - replaceRegion:mipmapLevel:slice:withBytes:bytesPerRow:bytesPerImage:  : v104@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72r^v80Q88Q96  imp=0x7ffb0013d6fc
      - replaceRegion:mipmapLevel:withBytes:bytesPerRow:  : v88@0:8{?={?=QQQ}{?=QQQ}}16Q64r^v72Q80  imp=0x7ffb0013d708
      - rootResource  : @16@0:8  imp=0x7ffb0013d714
      - sampleCount  : Q16@0:8  imp=0x7ffb0013d720
      - textureType  : Q16@0:8  imp=0x7ffb0013d72c
      - usage  : Q16@0:8  imp=0x7ffb0013d738
      - width  : Q16@0:8  imp=0x7ffb0013d744
  optional_instance (3):
      - tailSizeInBytes  : Q16@0:8  imp=0x7ffb0013e4e0
      - firstMipmapInTail  : Q16@0:8  imp=0x7ffb0013e4ec
      - isSparse  : c16@0:8  imp=0x7ffb0013e4f8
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
      - formattedDescription:  : @24@0:8Q16  imp=0x7ffb0013d758

## MTLTextureSPI
  required_instance (12):
      - colorSpaceConversionMatrix  : Q16@0:8  imp=0x7ffb0013d770
      - compressionFeedback  : q16@0:8  imp=0x7ffb0013d77c
      - compressionFootprint  : Q16@0:8  imp=0x7ffb0013d788
      - didModifyData  : v16@0:8  imp=0x7ffb0013d794
      - gpuHandle  : Q16@0:8  imp=0x7ffb0013d7a0
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ffb0013d7ac
      - iosurfacePlane  : Q16@0:8  imp=0x7ffb0013d7b8
      - isCompressed  : c16@0:8  imp=0x7ffb0013d7c4
      - isDrawable  : c16@0:8  imp=0x7ffb0013d7d0
      - numFaces  : Q16@0:8  imp=0x7ffb0013d7dc
      - rotation  : Q16@0:8  imp=0x7ffb0013d7e8
      - swizzleKey  : I16@0:8  imp=0x7ffb0013d7f4
  optional_instance (10):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb0013e510
      - canGenerateMipmapLevels  : c16@0:8  imp=0x7ffb0013e51c
      - generateMipmapLevel:slice:  : v32@0:8Q16Q24  imp=0x7ffb0013e528
      - gpuAddress  : Q16@0:8  imp=0x7ffb0013e534
      - newCompressedTextureViewWithPixelFormat:textureType:level:slice:  : @48@0:8Q16Q24Q32Q40  imp=0x7ffb0013e540
      - newTextureViewWithPixelFormat:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb0013e54c
      - newTextureViewWithPixelFormat:textureType:levels:slices:resourceIndex:  : @72@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48Q64  imp=0x7ffb0013e558
      - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @76@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64Q68  imp=0x7ffb0013e564
      - resourceIndex  : Q16@0:8  imp=0x7ffb0013e570
      - sparseSurfaceDefaultValue  : Q16@0:8  imp=0x7ffb0013e57c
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
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb0013d808
      - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0013d814
      - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013d820
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLVisibleFunctionTableSPI
  required_instance (9):
      - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb0013d838
      - gpuAddress  : Q16@0:8  imp=0x7ffb0013d844
      - gpuHandle  : Q16@0:8  imp=0x7ffb0013d850
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0013d85c
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0013d868
      - setValue:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0013d874
      - setValue:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ffb0013d880
      - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0013d88c
      - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0013d898
  optional_instance (6):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb0013e590
      - globalBuffer  : @16@0:8  imp=0x7ffb0013e59c
      - globalBufferOffset  : Q16@0:8  imp=0x7ffb0013e5a8
      - resourceIndex  : Q16@0:8  imp=0x7ffb0013e5b4
      - setGlobalBuffer:  : v24@0:8@16  imp=0x7ffb0013e5c0
      - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ffb0013e5cc
  property resourceIndex : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property globalBuffer : T@"<MTLBuffer>",?,&,N
  property globalBufferOffset : TQ,?,N
  property gpuHandle : TQ,R
  property gpuAddress : TQ,R,N

## NSObject
  required_instance (19):
      - release  : Vv16@0:8  imp=0x7ffb0013d8b0
      - isProxy  : c16@0:8  imp=0x7ffb0013d8bc
      - autorelease  : @16@0:8  imp=0x7ffb0013d8c8
      - class  : #16@0:8  imp=0x7ffb0013d8d4
      - conformsToProtocol:  : c24@0:8@16  imp=0x7ffb0013d8e0
      - description  : @16@0:8  imp=0x7ffb0013d8ec
      - hash  : Q16@0:8  imp=0x7ffb0013d8f8
      - isEqual:  : c24@0:8@16  imp=0x7ffb0013d904
      - isKindOfClass:  : c24@0:8#16  imp=0x7ffb0013d910
      - isMemberOfClass:  : c24@0:8#16  imp=0x7ffb0013d91c
      - performSelector:  : @24@0:8:16  imp=0x7ffb0013d928
      - performSelector:withObject:  : @32@0:8:16@24  imp=0x7ffb0013d934
      - performSelector:withObject:withObject:  : @40@0:8:16@24@32  imp=0x7ffb0013d940
      - respondsToSelector:  : c24@0:8:16  imp=0x7ffb0013d94c
      - retain  : @16@0:8  imp=0x7ffb0013d958
      - retainCount  : Q16@0:8  imp=0x7ffb0013d964
      - self  : @16@0:8  imp=0x7ffb0013d970
      - superclass  : #16@0:8  imp=0x7ffb0013d97c
      - zone  : ^{_NSZone=}16@0:8  imp=0x7ffb0013d988
  optional_instance (1):
      - debugDescription  : @16@0:8  imp=0x7ffb0013e5e0
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
