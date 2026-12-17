# ObjC ABI: /System/Library/Frameworks/Metal.framework/Versions/A/Metal

- image base: 0x7ff80d343000
- rebase pointers: <sharedRegionStart base=0x7ff800000000>
- classes: 341 (undecodable class pointers: 0)
- methods: 7766 (undecodable entries: 0)
- protocols: 90 (undecodable: 0)
- ivars: 1760 (undecodable: 0)
- properties: 2834
- categories: 2

## MTLAccelerationStructureAllocationDescriptor : NSObject

- address: 0x7ff843e13a00  ro: 0x7ff8410eec40
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _forceResourceIndex : c @ 8 (size 1)
  ivar _storageMode : Q @ 16 (size 8)
  ivar _resourceIndex : Q @ 24 (size 8)
  property storageMode : TQ,N,V_storageMode
  property forceResourceIndex : Tc,N,V_forceResourceIndex
  property resourceIndex : TQ,N,V_resourceIndex
  instance methods (10):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3f8684
    - hash  : Q16@0:8  imp=0x7ff80d3f87a0
    - init  : @16@0:8  imp=0x7ff80d3f8648
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3f86e9
    - resourceIndex  : Q16@0:8  imp=0x7ff80d3f883f
    - setForceResourceIndex:  : v20@0:8c16  imp=0x7ff80d3f8836
    - setResourceIndex:  : v24@0:8Q16  imp=0x7ff80d3f8849
    - storageMode  : Q16@0:8  imp=0x7ff80d3f8818
    - setStorageMode:  : v24@0:8Q16  imp=0x7ff80d3f8822
    - forceResourceIndex  : c16@0:8  imp=0x7ff80d3f882c

## MTLAccelerationStructureBoundingBoxGeometryDescriptor : MTLAccelerationStructureGeometryDescriptor

- address: 0x7ff843e13be0  ro: 0x7ff8410ef7c8
- instance size: 96  ivar start: 64  flags: 0x0
  ivar _boundingBoxBuffer : @"<MTLBuffer>" @ 64 (size 8)
  ivar _boundingBoxBufferOffset : Q @ 72 (size 8)
  ivar _boundingBoxStride : Q @ 80 (size 8)
  ivar _boundingBoxCount : Q @ 88 (size 8)
  property boundingBoxBuffer : T@"<MTLBuffer>",&,N,V_boundingBoxBuffer
  property boundingBoxBufferOffset : TQ,N,V_boundingBoxBufferOffset
  property boundingBoxStride : TQ,N,V_boundingBoxStride
  property boundingBoxCount : TQ,N,V_boundingBoxCount
  instance methods (13):
    - dealloc  : v16@0:8  imp=0x7ff80d3fa32a
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3fa36c
    - hash  : Q16@0:8  imp=0x7ff80d3fa519
    - init  : @16@0:8  imp=0x7ff80d3fa2e7
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3fa412
    - boundingBoxBuffer  : @16@0:8  imp=0x7ff80d3fa5d0
    - boundingBoxBufferOffset  : Q16@0:8  imp=0x7ff80d3fa5f2
    - boundingBoxCount  : Q16@0:8  imp=0x7ff80d3fa636
    - boundingBoxStride  : Q16@0:8  imp=0x7ff80d3fa614
    - setBoundingBoxBuffer:  : v24@0:8@16  imp=0x7ff80d3fa5e1
    - setBoundingBoxBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3fa603
    - setBoundingBoxCount:  : v24@0:8Q16  imp=0x7ff80d3fa647
    - setBoundingBoxStride:  : v24@0:8Q16  imp=0x7ff80d3fa625
  class methods (1):
    - descriptor  : @16@0:8  imp=0x7ff80d3fa2ce

## MTLAccelerationStructureCurveGeometryDescriptor : MTLAccelerationStructureGeometryDescriptor

- address: 0x7ff843e13c30  ro: 0x7ff8410efba8
- instance size: 200  ivar start: 64  flags: 0x0
  ivar _controlPointBuffer : @"<MTLBuffer>" @ 64 (size 8)
  ivar _controlPointBufferOffset : Q @ 72 (size 8)
  ivar _controlPointCount : Q @ 80 (size 8)
  ivar _controlPointStride : Q @ 88 (size 8)
  ivar _controlPointFormat : Q @ 96 (size 8)
  ivar _radiusBuffer : @"<MTLBuffer>" @ 104 (size 8)
  ivar _radiusBufferOffset : Q @ 112 (size 8)
  ivar _radiusFormat : Q @ 120 (size 8)
  ivar _radiusStride : Q @ 128 (size 8)
  ivar _indexBuffer : @"<MTLBuffer>" @ 136 (size 8)
  ivar _indexBufferOffset : Q @ 144 (size 8)
  ivar _indexType : Q @ 152 (size 8)
  ivar _segmentCount : Q @ 160 (size 8)
  ivar _segmentControlPointCount : Q @ 168 (size 8)
  ivar _curveBasis : q @ 176 (size 8)
  ivar _curveType : q @ 184 (size 8)
  ivar _endCaps : q @ 192 (size 8)
  property endCaps : Tq,N
  property controlPointBuffer : T@"<MTLBuffer>",&,N,V_controlPointBuffer
  property controlPointBufferOffset : TQ,N,V_controlPointBufferOffset
  property controlPointCount : TQ,N,V_controlPointCount
  property controlPointStride : TQ,N,V_controlPointStride
  property controlPointFormat : TQ,N,V_controlPointFormat
  property radiusBuffer : T@"<MTLBuffer>",&,N,V_radiusBuffer
  property radiusBufferOffset : TQ,N,V_radiusBufferOffset
  property radiusFormat : TQ,N,V_radiusFormat
  property radiusStride : TQ,N,V_radiusStride
  property indexBuffer : T@"<MTLBuffer>",&,N,V_indexBuffer
  property indexBufferOffset : TQ,N,V_indexBufferOffset
  property indexType : TQ,N,V_indexType
  property segmentCount : TQ,N,V_segmentCount
  property segmentControlPointCount : TQ,N,V_segmentControlPointCount
  property curveType : Tq,N,V_curveType
  property curveBasis : Tq,N,V_curveBasis
  property curveEndCaps : Tq,N,V_endCaps
  instance methods (41):
    - dealloc  : v16@0:8  imp=0x7ff80d3fa717
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3fa77d
    - hash  : Q16@0:8  imp=0x7ff80d3fac43
    - init  : @16@0:8  imp=0x7ff80d3fa693
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3fa95b
    - setIndexBuffer:  : v24@0:8@16  imp=0x7ff80d3faf10
    - endCaps  : q16@0:8  imp=0x7ff80d3fa658
    - controlPointBuffer  : @16@0:8  imp=0x7ff80d3fadcd
    - controlPointBufferOffset  : Q16@0:8  imp=0x7ff80d3fadef
    - controlPointFormat  : Q16@0:8  imp=0x7ff80d3fae55
    - controlPointStride  : Q16@0:8  imp=0x7ff80d3fae33
    - curveBasis  : q16@0:8  imp=0x7ff80d3fafa9
    - curveType  : q16@0:8  imp=0x7ff80d3fafcb
    - indexBuffer  : @16@0:8  imp=0x7ff80d3faeff
    - indexBufferOffset  : Q16@0:8  imp=0x7ff80d3faf21
    - indexType  : Q16@0:8  imp=0x7ff80d3faf43
    - radiusBuffer  : @16@0:8  imp=0x7ff80d3fae77
    - radiusBufferOffset  : Q16@0:8  imp=0x7ff80d3fae99
    - radiusFormat  : Q16@0:8  imp=0x7ff80d3faebb
    - radiusStride  : Q16@0:8  imp=0x7ff80d3faedd
    - segmentControlPointCount  : Q16@0:8  imp=0x7ff80d3faf87
    - segmentCount  : Q16@0:8  imp=0x7ff80d3faf65
    - setControlPointBuffer:  : v24@0:8@16  imp=0x7ff80d3fadde
    - setControlPointBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3fae00
    - setRadiusBuffer:  : v24@0:8@16  imp=0x7ff80d3fae88
    - setSegmentCount:  : v24@0:8Q16  imp=0x7ff80d3faf76
    - setIndexType:  : v24@0:8Q16  imp=0x7ff80d3faf54
    - controlPointCount  : Q16@0:8  imp=0x7ff80d3fae11
    - curveEndCaps  : q16@0:8  imp=0x7ff80d3fafed
    - setControlPointCount:  : v24@0:8Q16  imp=0x7ff80d3fae22
    - setControlPointFormat:  : v24@0:8Q16  imp=0x7ff80d3fae66
    - setControlPointStride:  : v24@0:8Q16  imp=0x7ff80d3fae44
    - setCurveBasis:  : v24@0:8q16  imp=0x7ff80d3fafba
    - setCurveEndCaps:  : v24@0:8q16  imp=0x7ff80d3faffe
    - setCurveType:  : v24@0:8q16  imp=0x7ff80d3fafdc
    - setEndCaps:  : v24@0:8q16  imp=0x7ff80d3fa669
    - setIndexBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3faf32
    - setRadiusBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3faeaa
    - setRadiusFormat:  : v24@0:8Q16  imp=0x7ff80d3faecc
    - setRadiusStride:  : v24@0:8Q16  imp=0x7ff80d3faeee
    - setSegmentControlPointCount:  : v24@0:8Q16  imp=0x7ff80d3faf98
  class methods (1):
    - descriptor  : @16@0:8  imp=0x7ff80d3fa67a

## MTLAccelerationStructureDescriptor : NSObject

- address: 0x7ff843e139d8  ro: 0x7ff8410eeaf8
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _usage : Q @ 8 (size 8)
  property usage : TQ,N,V_usage
  instance methods (6):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3f8560
    - hash  : Q16@0:8  imp=0x7ff80d3f85fe
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3f8596
    - setUsage:  : v24@0:8Q16  imp=0x7ff80d3f863e
    - usage  : Q16@0:8  imp=0x7ff80d3f8634
    - isInstanceDescriptor  : c16@0:8  imp=0x7ff80d3f862c

## MTLAccelerationStructureGeometryDescriptor : NSObject

- address: 0x7ff843e13aa0  ro: 0x7ff8410ef038
- instance size: 64  ivar start: 8  flags: 0x0
  ivar _opaque : c @ 8 (size 1)
  ivar _allowDuplicateIntersectionFunctionInvocation : c @ 9 (size 1)
  ivar _intersectionFunctionTableOffset : Q @ 16 (size 8)
  ivar _label : @"NSString" @ 24 (size 8)
  ivar _primitiveDataBuffer : @"<MTLBuffer>" @ 32 (size 8)
  ivar _primitiveDataBufferOffset : Q @ 40 (size 8)
  ivar _primitiveDataStride : Q @ 48 (size 8)
  ivar _primitiveDataElementSize : Q @ 56 (size 8)
  property intersectionFunctionTableOffset : TQ,N,V_intersectionFunctionTableOffset
  property opaque : Tc,N,V_opaque
  property allowDuplicateIntersectionFunctionInvocation : Tc,N,V_allowDuplicateIntersectionFunctionInvocation
  property label : T@"NSString",C,N,V_label
  property primitiveDataBuffer : T@"<MTLBuffer>",&,N,V_primitiveDataBuffer
  property primitiveDataBufferOffset : TQ,N,V_primitiveDataBufferOffset
  property primitiveDataStride : TQ,N,V_primitiveDataStride
  property primitiveDataElementSize : TQ,N,V_primitiveDataElementSize
  instance methods (21):
    - dealloc  : v16@0:8  imp=0x7ff80d3f90b0
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3f8d79
    - hash  : Q16@0:8  imp=0x7ff80d3f8fcc
    - init  : @16@0:8  imp=0x7ff80d3f8d41
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3f8e33
    - intersectionFunctionTableOffset  : Q16@0:8  imp=0x7ff80d3f90fa
    - label  : @16@0:8  imp=0x7ff80d3f9134
    - primitiveDataBuffer  : @16@0:8  imp=0x7ff80d3f914d
    - primitiveDataBufferOffset  : Q16@0:8  imp=0x7ff80d3f9166
    - primitiveDataElementSize  : Q16@0:8  imp=0x7ff80d3f918e
    - primitiveDataStride  : Q16@0:8  imp=0x7ff80d3f917a
    - setLabel:  : v24@0:8@16  imp=0x7ff80d3f913e
    - setPrimitiveDataBuffer:  : v24@0:8@16  imp=0x7ff80d3f9157
    - setOpaque:  : v20@0:8c16  imp=0x7ff80d3f9118
    - opaque  : c16@0:8  imp=0x7ff80d3f910e
    - allowDuplicateIntersectionFunctionInvocation  : c16@0:8  imp=0x7ff80d3f9121
    - setAllowDuplicateIntersectionFunctionInvocation:  : v20@0:8c16  imp=0x7ff80d3f912b
    - setIntersectionFunctionTableOffset:  : v24@0:8Q16  imp=0x7ff80d3f9104
    - setPrimitiveDataBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3f9170
    - setPrimitiveDataElementSize:  : v24@0:8Q16  imp=0x7ff80d3f9198
    - setPrimitiveDataStride:  : v24@0:8Q16  imp=0x7ff80d3f9184

## MTLAccelerationStructureMotionBoundingBoxGeometryDescriptor : MTLAccelerationStructureGeometryDescriptor

- address: 0x7ff843e13cd0  ro: 0x7ff8410f0058
- instance size: 88  ivar start: 64  flags: 0x0
  ivar _boundingBoxBuffers : @"NSArray" @ 64 (size 8)
  ivar _boundingBoxCount : Q @ 72 (size 8)
  ivar _boundingBoxStride : Q @ 80 (size 8)
  property boundingBoxBuffers : T@"NSArray",C,N,V_boundingBoxBuffers
  property boundingBoxStride : TQ,N,V_boundingBoxStride
  property boundingBoxCount : TQ,N,V_boundingBoxCount
  instance methods (11):
    - dealloc  : v16@0:8  imp=0x7ff80d3fbc67
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3fbca9
    - hash  : Q16@0:8  imp=0x7ff80d3fbf80
    - init  : @16@0:8  imp=0x7ff80d3fbc05
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3fbd68
    - boundingBoxBuffers  : @16@0:8  imp=0x7ff80d3fc025
    - boundingBoxCount  : Q16@0:8  imp=0x7ff80d3fc047
    - boundingBoxStride  : Q16@0:8  imp=0x7ff80d3fc069
    - setBoundingBoxBuffers:  : v24@0:8@16  imp=0x7ff80d3fc036
    - setBoundingBoxCount:  : v24@0:8Q16  imp=0x7ff80d3fc058
    - setBoundingBoxStride:  : v24@0:8Q16  imp=0x7ff80d3fc07a
  class methods (1):
    - descriptor  : @16@0:8  imp=0x7ff80d3fbbec

## MTLAccelerationStructureMotionCurveGeometryDescriptor : MTLAccelerationStructureGeometryDescriptor

- address: 0x7ff843e13c80  ro: 0x7ff8410eff28
- instance size: 184  ivar start: 64  flags: 0x0
  ivar _controlPointBuffers : @"NSArray" @ 64 (size 8)
  ivar _controlPointCount : Q @ 72 (size 8)
  ivar _controlPointStride : Q @ 80 (size 8)
  ivar _controlPointFormat : Q @ 88 (size 8)
  ivar _radiusBuffers : @"NSArray" @ 96 (size 8)
  ivar _radiusFormat : Q @ 104 (size 8)
  ivar _radiusStride : Q @ 112 (size 8)
  ivar _indexBuffer : @"<MTLBuffer>" @ 120 (size 8)
  ivar _indexBufferOffset : Q @ 128 (size 8)
  ivar _indexType : Q @ 136 (size 8)
  ivar _segmentCount : Q @ 144 (size 8)
  ivar _segmentControlPointCount : Q @ 152 (size 8)
  ivar _curveBasis : q @ 160 (size 8)
  ivar _curveType : q @ 168 (size 8)
  ivar _endCaps : q @ 176 (size 8)
  property endCaps : Tq,N
  property controlPointBuffers : T@"NSArray",C,N,V_controlPointBuffers
  property controlPointCount : TQ,N,V_controlPointCount
  property controlPointStride : TQ,N,V_controlPointStride
  property controlPointFormat : TQ,N,V_controlPointFormat
  property radiusBuffers : T@"NSArray",C,N,V_radiusBuffers
  property radiusFormat : TQ,N,V_radiusFormat
  property radiusStride : TQ,N,V_radiusStride
  property indexBuffer : T@"<MTLBuffer>",&,N,V_indexBuffer
  property indexBufferOffset : TQ,N,V_indexBufferOffset
  property indexType : TQ,N,V_indexType
  property segmentCount : TQ,N,V_segmentCount
  property segmentControlPointCount : TQ,N,V_segmentControlPointCount
  property curveType : Tq,N,V_curveType
  property curveBasis : Tq,N,V_curveBasis
  property curveEndCaps : Tq,N,V_endCaps
  instance methods (37):
    - dealloc  : v16@0:8  imp=0x7ff80d3fb104
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3fb16a
    - hash  : Q16@0:8  imp=0x7ff80d3fb7f4
    - init  : @16@0:8  imp=0x7ff80d3fb04a
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3fb318
    - setIndexBuffer:  : v24@0:8@16  imp=0x7ff80d3fbaed
    - endCaps  : q16@0:8  imp=0x7ff80d3fb00f
    - controlPointBuffers  : @16@0:8  imp=0x7ff80d3fba10
    - controlPointFormat  : Q16@0:8  imp=0x7ff80d3fba65
    - controlPointStride  : Q16@0:8  imp=0x7ff80d3fba43
    - curveBasis  : q16@0:8  imp=0x7ff80d3fbb86
    - curveType  : q16@0:8  imp=0x7ff80d3fbba8
    - indexBuffer  : @16@0:8  imp=0x7ff80d3fbadc
    - indexBufferOffset  : Q16@0:8  imp=0x7ff80d3fbafe
    - indexType  : Q16@0:8  imp=0x7ff80d3fbb20
    - radiusBuffers  : @16@0:8  imp=0x7ff80d3fba87
    - radiusFormat  : Q16@0:8  imp=0x7ff80d3fba98
    - radiusStride  : Q16@0:8  imp=0x7ff80d3fbaba
    - segmentControlPointCount  : Q16@0:8  imp=0x7ff80d3fbb64
    - segmentCount  : Q16@0:8  imp=0x7ff80d3fbb42
    - setSegmentCount:  : v24@0:8Q16  imp=0x7ff80d3fbb53
    - setIndexType:  : v24@0:8Q16  imp=0x7ff80d3fbb31
    - controlPointCount  : Q16@0:8  imp=0x7ff80d3fba21
    - curveEndCaps  : q16@0:8  imp=0x7ff80d3fbbca
    - setControlPointBuffers:  : v24@0:8@16  imp=0x7ff80d3fb95e
    - setControlPointCount:  : v24@0:8Q16  imp=0x7ff80d3fba32
    - setControlPointFormat:  : v24@0:8Q16  imp=0x7ff80d3fba76
    - setControlPointStride:  : v24@0:8Q16  imp=0x7ff80d3fba54
    - setCurveBasis:  : v24@0:8q16  imp=0x7ff80d3fbb97
    - setCurveEndCaps:  : v24@0:8q16  imp=0x7ff80d3fbbdb
    - setCurveType:  : v24@0:8q16  imp=0x7ff80d3fbbb9
    - setEndCaps:  : v24@0:8q16  imp=0x7ff80d3fb020
    - setIndexBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3fbb0f
    - setRadiusBuffers:  : v24@0:8@16  imp=0x7ff80d3fb9b7
    - setRadiusFormat:  : v24@0:8Q16  imp=0x7ff80d3fbaa9
    - setRadiusStride:  : v24@0:8Q16  imp=0x7ff80d3fbacb
    - setSegmentControlPointCount:  : v24@0:8Q16  imp=0x7ff80d3fbb75
  class methods (1):
    - descriptor  : @16@0:8  imp=0x7ff80d3fb031

## MTLAccelerationStructureMotionTriangleGeometryDescriptor : MTLAccelerationStructureGeometryDescriptor

- address: 0x7ff843e13b90  ro: 0x7ff8410ef668
- instance size: 144  ivar start: 64  flags: 0x0
  ivar _vertexBuffers : @"NSArray" @ 64 (size 8)
  ivar _indexBuffer : @"<MTLBuffer>" @ 72 (size 8)
  ivar _indexBufferOffset : Q @ 80 (size 8)
  ivar _indexType : Q @ 88 (size 8)
  ivar _triangleCount : Q @ 96 (size 8)
  ivar _vertexStride : Q @ 104 (size 8)
  ivar _vertexFormat : Q @ 112 (size 8)
  ivar _transformationMatrixBuffer : @"<MTLBuffer>" @ 120 (size 8)
  ivar _transformationMatrixBufferOffset : Q @ 128 (size 8)
  ivar _transformationMatrixLayout : q @ 136 (size 8)
  property vertexBuffers : T@"NSArray",C,N,V_vertexBuffers
  property vertexFormat : TQ,N,V_vertexFormat
  property vertexStride : TQ,N,V_vertexStride
  property indexBuffer : T@"<MTLBuffer>",&,N,V_indexBuffer
  property indexBufferOffset : TQ,N,V_indexBufferOffset
  property indexType : TQ,N,V_indexType
  property triangleCount : TQ,N,V_triangleCount
  property transformationMatrixBuffer : T@"<MTLBuffer>",&,N,V_transformationMatrixBuffer
  property transformationMatrixBufferOffset : TQ,N,V_transformationMatrixBufferOffset
  property transformationMatrixLayout : Tq,N,V_transformationMatrixLayout
  instance methods (25):
    - dealloc  : v16@0:8  imp=0x7ff80d3f9b50
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3f9bb6
    - hash  : Q16@0:8  imp=0x7ff80d3f9ffa
    - init  : @16@0:8  imp=0x7ff80d3f9ac7
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3f9cec
    - setIndexBuffer:  : v24@0:8@16  imp=0x7ff80d3fa1ad
    - indexBuffer  : @16@0:8  imp=0x7ff80d3fa19c
    - indexBufferOffset  : Q16@0:8  imp=0x7ff80d3fa1be
    - indexType  : Q16@0:8  imp=0x7ff80d3fa1e0
    - setTransformationMatrixBuffer:  : v24@0:8@16  imp=0x7ff80d3fa279
    - transformationMatrixBuffer  : @16@0:8  imp=0x7ff80d3fa268
    - transformationMatrixBufferOffset  : Q16@0:8  imp=0x7ff80d3fa28a
    - transformationMatrixLayout  : q16@0:8  imp=0x7ff80d3fa2ac
    - triangleCount  : Q16@0:8  imp=0x7ff80d3fa202
    - vertexBuffers  : @16@0:8  imp=0x7ff80d3fa18b
    - vertexFormat  : Q16@0:8  imp=0x7ff80d3fa246
    - vertexStride  : Q16@0:8  imp=0x7ff80d3fa224
    - setIndexType:  : v24@0:8Q16  imp=0x7ff80d3fa1f1
    - setIndexBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3fa1cf
    - setTransformationMatrixBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3fa29b
    - setTransformationMatrixLayout:  : v24@0:8q16  imp=0x7ff80d3fa2bd
    - setTriangleCount:  : v24@0:8Q16  imp=0x7ff80d3fa213
    - setVertexBuffers:  : v24@0:8@16  imp=0x7ff80d3fa132
    - setVertexFormat:  : v24@0:8Q16  imp=0x7ff80d3fa257
    - setVertexStride:  : v24@0:8Q16  imp=0x7ff80d3fa235
  class methods (1):
    - descriptor  : @16@0:8  imp=0x7ff80d3f9aae

## MTLAccelerationStructurePassDescriptor : NSObject

- address: 0x7ff843e14c20  ro: 0x7ff8410fcdc8
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _sampleBufferAttachments : @"MTLAccelerationStructurePassSampleBufferAttachmentDescriptorArray" @ 8 (size 8)
  property sampleBufferAttachments : T@"MTLAccelerationStructurePassSampleBufferAttachmentDescriptorArray",R,V_sampleBufferAttachments
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff80d46e4fd
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d46e552
    - hash  : Q16@0:8  imp=0x7ff80d46e679
    - init  : @16@0:8  imp=0x7ff80d46e4b1
    - isEqual:  : c24@0:8@16  imp=0x7ff80d46e5c4
    - sampleBufferAttachments  : @16@0:8  imp=0x7ff80d46e845
    - convertToComputePassDescriptor  : @16@0:8  imp=0x7ff80d46e6dd
    - convertToComputePassDescriptorWithConcurrentDispatch:  : @20@0:8c16  imp=0x7ff80d46e6f1
  class methods (3):
    - alloc  : @16@0:8  imp=0x7ff80d46e43c
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d46e446
    - accelerationStructurePassDescriptor  : @16@0:8  imp=0x7ff80d46e538

## MTLAccelerationStructurePassDescriptorInternal : MTLAccelerationStructurePassDescriptor

- address: 0x7ff843e14c48  ro: 0x7ff8410fce98
- instance size: 17  ivar start: 16  flags: 0x10
  ivar _enableSubstreams : c @ 16 (size 1)
  property enableSubstreams : Tc,N,V_enableSubstreams
  instance methods (3):
    - init  : @16@0:8  imp=0x7ff80d46e84f
    - enableSubstreams  : c16@0:8  imp=0x7ff80d46e8a0
    - setEnableSubstreams:  : v20@0:8c16  imp=0x7ff80d46e8b1

## MTLAccelerationStructurePassSampleBufferAttachmentDescriptor : NSObject

- address: 0x7ff843e14b80  ro: 0x7ff8410fcc28
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _sampleBuffer : @"<MTLCounterSampleBuffer>" @ 8 (size 8)
  ivar _startOfEncoderSampleIndex : Q @ 16 (size 8)
  ivar _endOfEncoderSampleIndex : Q @ 24 (size 8)
  property sampleBuffer : T@"<MTLCounterSampleBuffer>",&,N,V_sampleBuffer
  property startOfEncoderSampleIndex : TQ,N,V_startOfEncoderSampleIndex
  property endOfEncoderSampleIndex : TQ,N,V_endOfEncoderSampleIndex
  instance methods (11):
    - dealloc  : v16@0:8  imp=0x7ff80d46deca
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d46df05
    - hash  : Q16@0:8  imp=0x7ff80d46e04d
    - init  : @16@0:8  imp=0x7ff80d46de8d
    - isEqual:  : c24@0:8@16  imp=0x7ff80d46df6a
    - endOfEncoderSampleIndex  : Q16@0:8  imp=0x7ff80d46e0fb
    - sampleBuffer  : @16@0:8  imp=0x7ff80d46e0ce
    - setSampleBuffer:  : v24@0:8@16  imp=0x7ff80d46e0d8
    - startOfEncoderSampleIndex  : Q16@0:8  imp=0x7ff80d46e0e7
    - setEndOfEncoderSampleIndex:  : v24@0:8Q16  imp=0x7ff80d46e105
    - setStartOfEncoderSampleIndex:  : v24@0:8Q16  imp=0x7ff80d46e0f1

## MTLAccelerationStructurePassSampleBufferAttachmentDescriptorArray : NSObject

- address: 0x7ff843e14bd0  ro: 0x7ff8410fcce0
- instance size: 40  ivar start: 8  flags: 0x0
  ivar _sampleDescriptors : [4@"MTLAccelerationStructurePassSampleBufferAttachmentDescriptor"] @ 8 (size 32)
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff80d46e10f
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d46e289
    - hash  : Q16@0:8  imp=0x7ff80d46e3e3
    - isEqual:  : c24@0:8@16  imp=0x7ff80d46e2cd
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d46e165
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d46e1c0
    - _descriptorAtIndex:  : @24@0:8Q16  imp=0x7ff80d46e21d
    - copyFrom:withZone:  : v32@0:8@16^{_NSZone=}24  imp=0x7ff80d46e228

## MTLAccelerationStructureTriangleGeometryDescriptor : MTLAccelerationStructureGeometryDescriptor

- address: 0x7ff843e13af0  ro: 0x7ff8410ef2e8
- instance size: 152  ivar start: 64  flags: 0x0
  ivar _vertexBuffer : @"<MTLBuffer>" @ 64 (size 8)
  ivar _vertexBufferOffset : Q @ 72 (size 8)
  ivar _vertexStride : Q @ 80 (size 8)
  ivar _indexBuffer : @"<MTLBuffer>" @ 88 (size 8)
  ivar _indexBufferOffset : Q @ 96 (size 8)
  ivar _indexType : Q @ 104 (size 8)
  ivar _triangleCount : Q @ 112 (size 8)
  ivar _vertexFormat : Q @ 120 (size 8)
  ivar _transformationMatrixBuffer : @"<MTLBuffer>" @ 128 (size 8)
  ivar _transformationMatrixBufferOffset : Q @ 136 (size 8)
  ivar _transformationMatrixLayout : q @ 144 (size 8)
  property vertexBuffer : T@"<MTLBuffer>",&,N,V_vertexBuffer
  property vertexBufferOffset : TQ,N,V_vertexBufferOffset
  property vertexFormat : TQ,N,V_vertexFormat
  property vertexStride : TQ,N,V_vertexStride
  property indexBuffer : T@"<MTLBuffer>",&,N,V_indexBuffer
  property indexBufferOffset : TQ,N,V_indexBufferOffset
  property indexType : TQ,N,V_indexType
  property triangleCount : TQ,N,V_triangleCount
  property transformationMatrixBuffer : T@"<MTLBuffer>",&,N,V_transformationMatrixBuffer
  property transformationMatrixBufferOffset : TQ,N,V_transformationMatrixBufferOffset
  property transformationMatrixLayout : Tq,N,V_transformationMatrixLayout
  instance methods (27):
    - dealloc  : v16@0:8  imp=0x7ff80d3f9225
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3f928b
    - hash  : Q16@0:8  imp=0x7ff80d3f95e3
    - init  : @16@0:8  imp=0x7ff80d3f91bb
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3f93d9
    - setIndexBuffer:  : v24@0:8@16  imp=0x7ff80d3f979d
    - indexBuffer  : @16@0:8  imp=0x7ff80d3f978c
    - indexBufferOffset  : Q16@0:8  imp=0x7ff80d3f97ae
    - indexType  : Q16@0:8  imp=0x7ff80d3f97d0
    - setTransformationMatrixBuffer:  : v24@0:8@16  imp=0x7ff80d3f9847
    - setVertexBuffer:  : v24@0:8@16  imp=0x7ff80d3f9737
    - transformationMatrixBuffer  : @16@0:8  imp=0x7ff80d3f9836
    - transformationMatrixBufferOffset  : Q16@0:8  imp=0x7ff80d3f9858
    - transformationMatrixLayout  : q16@0:8  imp=0x7ff80d3f987a
    - triangleCount  : Q16@0:8  imp=0x7ff80d3f97f2
    - vertexBuffer  : @16@0:8  imp=0x7ff80d3f9726
    - vertexBufferOffset  : Q16@0:8  imp=0x7ff80d3f9748
    - vertexFormat  : Q16@0:8  imp=0x7ff80d3f9814
    - vertexStride  : Q16@0:8  imp=0x7ff80d3f976a
    - setIndexType:  : v24@0:8Q16  imp=0x7ff80d3f97e1
    - setIndexBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3f97bf
    - setTransformationMatrixBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3f9869
    - setTransformationMatrixLayout:  : v24@0:8q16  imp=0x7ff80d3f988b
    - setTriangleCount:  : v24@0:8Q16  imp=0x7ff80d3f9803
    - setVertexBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3f9759
    - setVertexFormat:  : v24@0:8Q16  imp=0x7ff80d3f9825
    - setVertexStride:  : v24@0:8Q16  imp=0x7ff80d3f977b
  class methods (1):
    - descriptor  : @16@0:8  imp=0x7ff80d3f91a2

## MTLAirEntry : NSObject

- address: 0x7ff843e131e0  ro: 0x7ff8410eb6b0
- instance size: 40  ivar start: 8  flags: 0x10
  ivar _data : @"NSObject<OS_dispatch_data>" @ 8 (size 8)
  ivar _bitcode : @"NSObject<OS_dispatch_data>" @ 16 (size 8)
  ivar _airScript : @"NSObject<OS_dispatch_data>" @ 24 (size 8)
  ivar _linkedBitcodes : @"NSArray" @ 32 (size 8)
  property data : T@"NSObject<OS_dispatch_data>",R,V_data
  property airScript : T@"NSObject<OS_dispatch_data>",R,V_airScript
  property bitcode : T@"NSObject<OS_dispatch_data>",R,V_bitcode
  property linkedBitcodes : T@"NSArray",&,V_linkedBitcodes
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff80d3d4cee
    - data  : @16@0:8  imp=0x7ff80d3d4d99
    - initWithData:  : @24@0:8@16  imp=0x7ff80d3d4c8f
    - initWithData:bitcode:airScript:  : @40@0:8@16@24@32  imp=0x7ff80d3d4c09
    - bitcode  : @16@0:8  imp=0x7ff80d3d4d85
    - airScript  : @16@0:8  imp=0x7ff80d3d4d8f
    - linkedBitcodes  : @16@0:8  imp=0x7ff80d3d4d4e
    - setLinkedBitcodes:  : v24@0:8@16  imp=0x7ff80d3d4d58

## MTLArchitecture : NSObject

- address: 0x7ff843e143b0  ro: 0x7ff8410f3c18
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _name : @"NSString" @ 8 (size 8)
  ivar _revision : @"NSString" @ 16 (size 8)
  ivar _cpuType : i @ 24 (size 4)
  ivar _cpuSubtype : i @ 28 (size 4)
  property revision : T@"NSString",R,V_revision
  property cpuType : Ti,R,V_cpuType
  property cpuSubtype : Ti,R,V_cpuSubtype
  property name : T@"NSString",R,V_name
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff80d43cce1
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d43cca8
    - name  : @16@0:8  imp=0x7ff80d43cd2b
    - cpuType  : i16@0:8  imp=0x7ff80d43cd3f
    - cpuSubtype  : i16@0:8  imp=0x7ff80d43cd48
    - revision  : @16@0:8  imp=0x7ff80d43cd35
    - initWithCPUType:cpuSubtype:  : @24@0:8i16i20  imp=0x7ff80d43c470
    - initWithCPUType:cpuSubtype:revision:  : @32@0:8i16i20@24  imp=0x7ff80d43cc2c

## MTLArgument : NSObject

- address: 0x7ff843e10e40  ro: 0x7ff841109410
- instance size: 40  ivar start: 8  flags: 0x0
  ivar _bufferIndirectArgumentType : @"MTLArgument" @ 8 (size 8)
  ivar _indirectConstantAlignment : Q @ 16 (size 8)
  ivar _indirectConstantDataSize : Q @ 24 (size 8)
  ivar _indirectConstantDataType : Q @ 32 (size 8)
  property bufferIndirectArgumentType : T@"MTLArgument",R,V_bufferIndirectArgumentType
  property indirectConstantAlignment : TQ,R,V_indirectConstantAlignment
  property indirectConstantDataSize : TQ,R,V_indirectConstantDataSize
  property indirectConstantDataType : TQ,R,V_indirectConstantDataType
  property name : T@"NSString",R,D
  property type : TQ,R,D
  property access : TQ,R,D
  property index : TQ,R,D
  property active : Tc,R,D,GisActive
  property bufferAlignment : TQ,R,D
  property bufferDataSize : TQ,R,D
  property bufferDataType : TQ,R,D
  property bufferStructType : T@"MTLStructType",R,D
  property bufferPointerType : T@"MTLPointerType",R,D
  property threadgroupMemoryAlignment : TQ,R,D
  property threadgroupMemoryDataSize : TQ,R,D
  property textureType : TQ,R,D
  property textureDataType : TQ,R,D
  property isDepthTexture : Tc,R,D
  property arrayLength : TQ,R,D
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d36f2fd
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d36f307

## MTLArgumentDescriptor : NSObject

- address: 0x7ff843e10e68  ro: 0x7ff8410f3ed8
- instance size: 8  ivar start: 8  flags: 0x0
  property dataType : TQ,D,N
  property index : TQ,D,N
  property arrayLength : TQ,D,N
  property access : TQ,D,N
  property textureType : TQ,D,N
  property constantBlockAlignment : TQ,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d43d178
  class methods (3):
    - alloc  : @16@0:8  imp=0x7ff80d43d103
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d43d10d
    - argumentDescriptor  : @16@0:8  imp=0x7ff80d43d180

## MTLArgumentDescriptorInternal : MTLArgumentDescriptor

- address: 0x7ff843e10170  ro: 0x7ff8410f3dc8
- instance size: 56  ivar start: 8  flags: 0x10
  ivar _private : {MTLArgumentDescriptorPrivate="dataType"Q"index"Q"arrayLength"Q"access"Q"textureType"Q"constantBlockAlignment"Q} @ 8 (size 48)
  instance methods (18):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d43ce5a
    - description  : @16@0:8  imp=0x7ff80d43cff1
    - hash  : Q16@0:8  imp=0x7ff80d43cf26
    - init  : @16@0:8  imp=0x7ff80d43ce01
    - isEqual:  : c24@0:8@16  imp=0x7ff80d43cec4
    - setArrayLength:  : v24@0:8Q16  imp=0x7ff80d43d071
    - setTextureType:  : v24@0:8Q16  imp=0x7ff80d43d0cd
    - access  : Q16@0:8  imp=0x7ff80d43d083
    - arrayLength  : Q16@0:8  imp=0x7ff80d43d05f
    - constantBlockAlignment  : Q16@0:8  imp=0x7ff80d43d0df
    - dataType  : Q16@0:8  imp=0x7ff80d43d005
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d43cf76
    - index  : Q16@0:8  imp=0x7ff80d43d03b
    - setAccess:  : v24@0:8Q16  imp=0x7ff80d43d095
    - setConstantBlockAlignment:  : v24@0:8Q16  imp=0x7ff80d43d0f1
    - setDataType:  : v24@0:8Q16  imp=0x7ff80d43d016
    - setIndex:  : v24@0:8Q16  imp=0x7ff80d43d04d
    - textureType  : Q16@0:8  imp=0x7ff80d43d0bb
  class methods (1):
    - indirectArgumentDescriptor  : @16@0:8  imp=0x7ff80d43cde7

## MTLArgumentInternal : MTLArgument

- address: 0x7ff843e10990  ro: 0x7ff8411094c8
- instance size: 48  ivar start: 40  flags: 0x10
  ivar _binding : @"MTLBindingInternal" @ 40 (size 8)
  instance methods (2):
    - dealloc  : v16@0:8  imp=0x7ff80d4d1858
    - initWithBinding:  : @24@0:8@16  imp=0x7ff80d4d1806

## MTLArrayType : MTLType

- address: 0x7ff843e10e90  ro: 0x7ff841108f80
- instance size: 8  ivar start: 8  flags: 0x0
  property elementType : TQ,R,D
  property arrayLength : TQ,R,D
  property stride : TQ,R,D
  property argumentIndexStride : TQ,R,D
  instance methods (5):
    - elementArrayType  : @16@0:8  imp=0x7ff80d4d10f1
    - elementStructType  : @16@0:8  imp=0x7ff80d4d10e9
    - elementIndirectArgumentType  : @16@0:8  imp=0x7ff80d4d1109
    - elementPointerType  : @16@0:8  imp=0x7ff80d4d1101
    - elementTextureReferenceType  : @16@0:8  imp=0x7ff80d4d10f9
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4d1074
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4d107e

## MTLArrayTypeInternal : MTLArrayType

- address: 0x7ff843e108f0  ro: 0x7ff8411091b0
- instance size: 80  ivar start: 8  flags: 0x10
  ivar _dataType : Q @ 8 (size 8)
  ivar _arrayLength : b32 @ 16 (size 8)
  ivar _stride : b32 @ 20 (size 8)
  ivar _details : @ @ 24 (size 8)
  ivar _elementType : Q @ 32 (size 8)
  ivar _pixelFormat : Q @ 40 (size 8)
  ivar _aluType : Q @ 48 (size 8)
  ivar _elementTypeInfo : @"MTLType" @ 56 (size 8)
  ivar _isIndirectArgumentBuffer : c @ 64 (size 1)
  ivar _argumentIndexStride : Q @ 72 (size 8)
  property isIndirectArgumentBuffer : Tc,V_isIndirectArgumentBuffer
  property pixelFormat : TQ,R,V_pixelFormat
  property aluType : TQ,R,V_aluType
  property argumentIndexStride : TQ,N,V_argumentIndexStride
  property indirectArgumentIndexStride : TQ,N
  instance methods (24):
    - dealloc  : v16@0:8  imp=0x7ff80d4d1201
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4d162f
    - setIndirectArgumentIndexStride:  : v24@0:8Q16  imp=0x7ff80d4d13f5
    - arrayLength  : Q16@0:8  imp=0x7ff80d4d1259
    - dataType  : Q16@0:8  imp=0x7ff80d4d1756
    - elementArrayType  : @16@0:8  imp=0x7ff80d4d132a
    - elementStructType  : @16@0:8  imp=0x7ff80d4d134d
    - elementType  : Q16@0:8  imp=0x7ff80d4d1767
    - indirectArgumentIndexStride  : Q16@0:8  imp=0x7ff80d4d13e4
    - initWithArrayLength:elementType:stride:pixelFormat:aluType:details:  : @64@0:8Q16Q24Q32Q40Q48@56  imp=0x7ff80d4d1111
    - pixelFormat  : Q16@0:8  imp=0x7ff80d4d1778
    - stride  : Q16@0:8  imp=0x7ff80d4d1269
    - elementTypeDescription  : @16@0:8  imp=0x7ff80d4d1417
    - setStride:  : v24@0:8Q16  imp=0x7ff80d4d131a
    - aluType  : Q16@0:8  imp=0x7ff80d4d1789
    - argumentIndexStride  : Q16@0:8  imp=0x7ff80d4d179a
    - elementIndirectArgumentType  : @16@0:8  imp=0x7ff80d4d1406
    - elementPointerType  : @16@0:8  imp=0x7ff80d4d13aa
    - elementTextureReferenceType  : @16@0:8  imp=0x7ff80d4d1370
    - formattedDescription:withPrintedTypes:  : @32@0:8Q16@24  imp=0x7ff80d4d1428
    - isArrayLayoutThreadSafeWith:  : B24@0:8@16  imp=0x7ff80d4d1279
    - isIndirectArgumentBuffer  : c16@0:8  imp=0x7ff80d4d17bc
    - setArgumentIndexStride:  : v24@0:8Q16  imp=0x7ff80d4d17ab
    - setIsIndirectArgumentBuffer:  : v20@0:8c16  imp=0x7ff80d4d17cd

## MTLAttribute : NSObject

- address: 0x7ff843e10eb8  ro: 0x7ff8411023c0
- instance size: 8  ivar start: 8  flags: 0x0
  property name : T@"NSString",R,D
  property attributeIndex : TQ,R,D
  property attributeType : TQ,R,D
  property active : Tc,R,D,GisActive
  property patchData : Tc,R,D,GisPatchData
  property patchControlPointData : Tc,R,D,GisPatchControlPointData
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d48779d
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4877a7

## MTLAttributeDescriptor : NSObject

- address: 0x7ff843e10ee0  ro: 0x7ff8410e6778
- instance size: 8  ivar start: 8  flags: 0x0
  property format : TQ,D,N
  property offset : TQ,D,N
  property bufferIndex : TQ,D,N
  instance methods (3):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d383090
    - hash  : Q16@0:8  imp=0x7ff80d3831c4
    - isEqual:  : c24@0:8@16  imp=0x7ff80d38310d
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d383098
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3830a2

## MTLAttributeDescriptorArray : NSObject

- address: 0x7ff843e10f08  ro: 0x7ff8410e6900
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (2):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d3833a0
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d3833a8
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d38332b
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d383335

## MTLAttributeDescriptorArrayInternal : MTLAttributeDescriptorArray

- address: 0x7ff843e0fdb0  ro: 0x7ff8410e69b8
- instance size: 256  ivar start: 8  flags: 0x10
  ivar _descriptors : [31@"MTLAttributeDescriptorInternal"] @ 8 (size 248)
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ff80d3833ae
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d38340f
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d383451

## MTLAttributeDescriptorInternal : MTLAttributeDescriptor

- address: 0x7ff843e0fd60  ro: 0x7ff8410e6870
- instance size: 32  ivar start: 8  flags: 0x10
  ivar _vertexFormat : Q @ 8 (size 8)
  ivar _offset : Q @ 16 (size 8)
  ivar _bufferIndex : Q @ 24 (size 8)
  instance methods (7):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d383238
    - setBufferIndex:  : v24@0:8Q16  imp=0x7ff80d3832dc
    - bufferIndex  : Q16@0:8  imp=0x7ff80d3832cb
    - offset  : Q16@0:8  imp=0x7ff80d383309
    - setOffset:  : v24@0:8Q16  imp=0x7ff80d38331a
    - format  : Q16@0:8  imp=0x7ff80d3832a9
    - setFormat:  : v24@0:8Q16  imp=0x7ff80d3832ba

## MTLAttributeInternal : MTLAttribute

- address: 0x7ff843e103f0  ro: 0x7ff8411024d8
- instance size: 40  ivar start: 8  flags: 0x10
  ivar _flags : C @ 8 (size 1)
  ivar _name : @"NSString" @ 16 (size 8)
  ivar _attributeIndex : Q @ 24 (size 8)
  ivar _attributeType : Q @ 32 (size 8)
  instance methods (11):
    - dealloc  : v16@0:8  imp=0x7ff80d48789e
    - description  : @16@0:8  imp=0x7ff80d487b49
    - name  : @16@0:8  imp=0x7ff80d487b5d
    - isActive  : c16@0:8  imp=0x7ff80d4878e0
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d487932
    - attributeType  : Q16@0:8  imp=0x7ff80d487b7f
    - setAttributeType:  : v24@0:8Q16  imp=0x7ff80d4878f4
    - attributeIndex  : Q16@0:8  imp=0x7ff80d487b6e
    - initWithName:attributeIndex:attributeType:flags:  : @41@0:8@16Q24Q32{MTLAttributeFlags=(?={?=b1b1b1b5}C)}40  imp=0x7ff80d487812
    - isPatchControlPointData  : c16@0:8  imp=0x7ff80d48791b
    - isPatchData  : c16@0:8  imp=0x7ff80d487905

## MTLBVHBoundingBoxGeometryDescriptor : MTLBVHGeometryDescriptor

- address: 0x7ff843e13028  ro: 0x7ff8410e8d80
- instance size: 80  ivar start: 64  flags: 0x304
  ivar _boundingBoxBuffers : @"NSArray" @ 64 (size 8)
  ivar _boundingBoxStride : Q @ 72 (size 8)
  property boundingBoxBuffers : T@"NSArray",W,N,V_boundingBoxBuffers
  property boundingBoxStride : TQ,N,V_boundingBoxStride
  instance methods (6):
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d3b5107
    - boundingBoxBuffers  : @16@0:8  imp=0x7ff80d3b50c0
    - boundingBoxStride  : Q16@0:8  imp=0x7ff80d3b50e5
    - primitiveType  : Q16@0:8  imp=0x7ff80d3b50b5
    - setBoundingBoxBuffers:  : v24@0:8@16  imp=0x7ff80d3b50d1
    - setBoundingBoxStride:  : v24@0:8Q16  imp=0x7ff80d3b50f6

## MTLBVHBuilder : NSObject

- address: 0x7ff843e130a0  ro: 0x7ff8410e93e0
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (4):
    - init  : @16@0:8  imp=0x7ff80d3b5cd6
    - getCapacitiesForDescriptor:fragmentCapacity:fragmentIndexCapacity:innerNodeCapacity:leafNodeCapacity:primitiveDataCapacity:  : v64@0:8@16^Q24^Q32^Q40^Q48^Q56  imp=0x7ff80d3b5d67
    - getCapacitiesForDescriptor:fragmentCapacity:innerNodeCapacity:leafNodeCapacity:  : v48@0:8@16^Q24^Q32^Q40  imp=0x7ff80d3b5d05
    - getCapacitiesForDescriptor:fragmentCapacity:innerNodeCapacity:leafNodeCapacity:primitiveDataCapacity:  : v56@0:8@16^Q24^Q32^Q40^Q48  imp=0x7ff80d3b6006
  class methods (1):
    - useTemporalSplitsForDescriptor:  : B24@0:8@16  imp=0x7ff80d3b5d28

## MTLBVHCurveGeometryDescriptor : MTLBVHGeometryDescriptor

- address: 0x7ff843e12fd8  ro: 0x7ff8410e8c80
- instance size: 176  ivar start: 64  flags: 0x304
  ivar _controlPointBuffers : @"NSArray" @ 64 (size 8)
  ivar _controlPointStride : Q @ 72 (size 8)
  ivar _radiusBuffers : @"NSArray" @ 80 (size 8)
  ivar _radiusStride : Q @ 88 (size 8)
  ivar _indexBuffer : @"<MTLBuffer>" @ 96 (size 8)
  ivar _indexBufferOffset : Q @ 104 (size 8)
  ivar _indexType : Q @ 112 (size 8)
  ivar _controlPointFormat : Q @ 120 (size 8)
  ivar _radiusFormat : Q @ 128 (size 8)
  ivar _segmentControlPointCount : Q @ 136 (size 8)
  ivar _curveType : q @ 144 (size 8)
  ivar _curveBasis : q @ 152 (size 8)
  ivar _curveEndCaps : q @ 160 (size 8)
  ivar _controlPointCount : Q @ 168 (size 8)
  property controlPointBuffers : T@"NSArray",W,N,V_controlPointBuffers
  property controlPointStride : TQ,N,V_controlPointStride
  property controlPointCount : TQ,N,V_controlPointCount
  property radiusBuffers : T@"NSArray",W,N,V_radiusBuffers
  property radiusStride : TQ,N,V_radiusStride
  property indexBuffer : T@"<MTLBuffer>",W,N,V_indexBuffer
  property indexBufferOffset : TQ,N,V_indexBufferOffset
  property indexType : TQ,N,V_indexType
  property controlPointFormat : TQ,N,V_controlPointFormat
  property radiusFormat : TQ,N,V_radiusFormat
  property segmentControlPointCount : TQ,N,V_segmentControlPointCount
  property curveType : Tq,N,V_curveType
  property curveBasis : Tq,N,V_curveBasis
  property curveEndCaps : Tq,N,V_curveEndCaps
  instance methods (30):
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d3b5079
    - setIndexBuffer:  : v24@0:8@16  imp=0x7ff80d3b4f33
    - controlPointBuffers  : @16@0:8  imp=0x7ff80d3b4e94
    - controlPointFormat  : Q16@0:8  imp=0x7ff80d3b4f8b
    - controlPointStride  : Q16@0:8  imp=0x7ff80d3b4eb9
    - curveBasis  : q16@0:8  imp=0x7ff80d3b5013
    - curveType  : q16@0:8  imp=0x7ff80d3b4ff1
    - indexBuffer  : @16@0:8  imp=0x7ff80d3b4f22
    - indexBufferOffset  : Q16@0:8  imp=0x7ff80d3b4f47
    - indexType  : Q16@0:8  imp=0x7ff80d3b4f69
    - radiusBuffers  : @16@0:8  imp=0x7ff80d3b4edb
    - radiusFormat  : Q16@0:8  imp=0x7ff80d3b4fad
    - radiusStride  : Q16@0:8  imp=0x7ff80d3b4f00
    - segmentControlPointCount  : Q16@0:8  imp=0x7ff80d3b4fcf
    - primitiveType  : Q16@0:8  imp=0x7ff80d3b4e89
    - setIndexType:  : v24@0:8Q16  imp=0x7ff80d3b4f7a
    - controlPointCount  : Q16@0:8  imp=0x7ff80d3b5057
    - curveEndCaps  : q16@0:8  imp=0x7ff80d3b5035
    - setControlPointBuffers:  : v24@0:8@16  imp=0x7ff80d3b4ea5
    - setControlPointCount:  : v24@0:8Q16  imp=0x7ff80d3b5068
    - setControlPointFormat:  : v24@0:8Q16  imp=0x7ff80d3b4f9c
    - setControlPointStride:  : v24@0:8Q16  imp=0x7ff80d3b4eca
    - setCurveBasis:  : v24@0:8q16  imp=0x7ff80d3b5024
    - setCurveEndCaps:  : v24@0:8q16  imp=0x7ff80d3b5046
    - setCurveType:  : v24@0:8q16  imp=0x7ff80d3b5002
    - setIndexBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3b4f58
    - setRadiusBuffers:  : v24@0:8@16  imp=0x7ff80d3b4eec
    - setRadiusFormat:  : v24@0:8Q16  imp=0x7ff80d3b4fbe
    - setRadiusStride:  : v24@0:8Q16  imp=0x7ff80d3b4f11
    - setSegmentControlPointCount:  : v24@0:8Q16  imp=0x7ff80d3b4fe0

## MTLBVHDescriptor : NSObject

- address: 0x7ff843e13050  ro: 0x7ff8410e9350
- instance size: 200  ivar start: 8  flags: 0x304
  ivar _maxDepth : Q @ 8 (size 8)
  ivar _clampedMaxDepth : Q @ 16 (size 8)
  ivar _fragmentCount : Q @ 24 (size 8)
  ivar _primitiveDataSize : Q @ 32 (size 8)
  ivar _mtlDescriptor : @"MTLAccelerationStructureDescriptor" @ 40 (size 8)
  ivar _pipelineKey : {PipelineKey=""{?="pipelineIndex"b8"polygonType"b2"minFragmentsPerLeaf"b4"maxFragmentsPerLeaf"b8"indexStride"b4"spatialSplits"b1"useResourceBuffer"b1"primitiveMotion"b1"branchingFactor"b4"motion"b1"useBatching"b1"useChildIndices"b1"vertexFormat"b6"logThreadgroupSize"b4"maxFragmentsPerInnerNode"b8"createLeafNodes"b1"enforceMaxDepth"b1"useTemporalSplits"b1"disallowMixingTemporalSplitsAndLeafNodes"b1"useFastWideBuild"b1"deterministic"b1"fragmentPhase"b1"supportsSIMDReduction"b1"supportsSIMDShuffleAndFill"b1"useFastBestObjectSplit"b1"maxSubKeyframeTemporalSplits"b4"disallowTemporalSplits"b1"rowMajorInstanceMatrix"b1"refitUpdatesOpacityAndFunctionTableOffset"b1}"vertexStride"I"boundingBoxStride"I"minOverlap"f"traversalCost"f"fragmentCost"f"temporalSplitBias"f} @ 48 (size 40)
  ivar _pipelineKeyValid : B @ 88 (size 1)
  ivar _motion : B @ 89 (size 1)
  ivar _useTemporalSplits : B @ 90 (size 1)
  ivar _disallowMixingTemporalSplitsAndLeafNodes : B @ 91 (size 1)
  ivar _useFastBuild : B @ 92 (size 1)
  ivar _deterministic : B @ 93 (size 1)
  ivar _primitiveCost : f @ 96 (size 4)
  ivar _traversalCost : f @ 100 (size 4)
  ivar _motionTraversalCost : f @ 104 (size 4)
  ivar _primitiveMotionStartTime : f @ 108 (size 4)
  ivar _primitiveMotionEndTime : f @ 112 (size 4)
  ivar _temporalSplitBias : f @ 116 (size 4)
  ivar _splitCapacity : f @ 120 (size 4)
  ivar _minOverlap : f @ 124 (size 4)
  ivar _branchingFactor : Q @ 128 (size 8)
  ivar _minPrimitivesPerLeaf : Q @ 136 (size 8)
  ivar _maxPrimitivesPerLeaf : Q @ 144 (size 8)
  ivar _minPrimitivesPerInnerNode : Q @ 152 (size 8)
  ivar _maxPrimitivesPerInnerNode : Q @ 160 (size 8)
  ivar _geometryDescriptors : @"NSArray" @ 168 (size 8)
  ivar _primitiveKeyframeCount : Q @ 176 (size 8)
  ivar _maxSubKeyframeTemporalSplits : Q @ 184 (size 8)
  ivar _splitHeuristic : Q @ 192 (size 8)
  property maxDepth : TQ,N
  property branchingFactor : TQ,N,V_branchingFactor
  property minPrimitivesPerLeaf : TQ,N,V_minPrimitivesPerLeaf
  property maxPrimitivesPerLeaf : TQ,N,V_maxPrimitivesPerLeaf
  property minPrimitivesPerInnerNode : TQ,N,V_minPrimitivesPerInnerNode
  property maxPrimitivesPerInnerNode : TQ,N,V_maxPrimitivesPerInnerNode
  property traversalCost : Tf,N,V_traversalCost
  property primitiveCost : Tf,N,V_primitiveCost
  property splitHeuristic : TQ,N,V_splitHeuristic
  property splitCapacity : Tf,N,V_splitCapacity
  property minOverlap : Tf,N,V_minOverlap
  property motionTraversalCost : Tf,N,V_motionTraversalCost
  property motion : TB,N,V_motion
  property primitiveKeyframeCount : TQ,N,V_primitiveKeyframeCount
  property primitiveMotionStartTime : Tf,N,V_primitiveMotionStartTime
  property primitiveMotionEndTime : Tf,N,V_primitiveMotionEndTime
  property useTemporalSplits : TB,N,V_useTemporalSplits
  property temporalSplitBias : Tf,N,V_temporalSplitBias
  property disallowMixingTemporalSplitsAndLeafNodes : TB,N,V_disallowMixingTemporalSplitsAndLeafNodes
  property useFastBuild : TB,N,V_useFastBuild
  property deterministic : TB,N,V_deterministic
  property maxSubKeyframeTemporalSplits : TQ,N,V_maxSubKeyframeTemporalSplits
  property fragmentCount : TQ,N
  property primitiveDataSize : TQ,N
  property geometryDescriptors : T@"NSArray",W,N,V_geometryDescriptors
  instance methods (58):
    - init  : @16@0:8  imp=0x7ff80d3b51fb
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d3b5cc5
    - geometryDescriptors  : @16@0:8  imp=0x7ff80d3b5b8a
    - maxDepth  : Q16@0:8  imp=0x7ff80d3b5aa1
    - branchingFactor  : Q16@0:8  imp=0x7ff80d3b5ae9
    - primitiveMotion  : c16@0:8  imp=0x7ff80d3b5754
    - actualMaxDepth  : Q16@0:8  imp=0x7ff80d3b5aab
    - cachedPipelineKey  : {PipelineKey={?=b8b2b4b8b4b1b1b1b4b1b1b1b6b4b8b1b1b1b1b1b1b1b1b1b1b4b1b1b1}IIffff}16@0:8  imp=0x7ff80d3b52a4
    - deterministic  : B16@0:8  imp=0x7ff80d3b5c60
    - disallowMixingTemporalSplitsAndLeafNodes  : B16@0:8  imp=0x7ff80d3b5c3c
    - fragmentCount  : Q16@0:8  imp=0x7ff80d3b5acb
    - maxPrimitivesPerInnerNode  : Q16@0:8  imp=0x7ff80d3b5b44
    - maxPrimitivesPerLeaf  : Q16@0:8  imp=0x7ff80d3b5b10
    - maxSubKeyframeTemporalSplits  : Q16@0:8  imp=0x7ff80d3b5767
    - minOverlap  : f16@0:8  imp=0x7ff80d3b5caf
    - minPrimitivesPerInnerNode  : Q16@0:8  imp=0x7ff80d3b5b2a
    - minPrimitivesPerLeaf  : Q16@0:8  imp=0x7ff80d3b5af6
    - motion  : B16@0:8  imp=0x7ff80d3b5bdf
    - motionTraversalCost  : f16@0:8  imp=0x7ff80d3b5baf
    - primitiveCost  : f16@0:8  imp=0x7ff80d3b5b5e
    - primitiveDataSize  : Q16@0:8  imp=0x7ff80d3b5adf
    - primitiveKeyframeCount  : Q16@0:8  imp=0x7ff80d3b5bc5
    - primitiveMotionEndTime  : f16@0:8  imp=0x7ff80d3b5c07
    - primitiveMotionStartTime  : f16@0:8  imp=0x7ff80d3b5bf1
    - requiresResourceBuffer  : c16@0:8  imp=0x7ff80d3b5118
    - setBranchingFactor:  : v24@0:8Q16  imp=0x7ff80d3b5a43
    - setDeterministic:  : v20@0:8B16  imp=0x7ff80d3b5c69
    - setDisallowMixingTemporalSplitsAndLeafNodes:  : v20@0:8B16  imp=0x7ff80d3b5c45
    - setFragmentCount:  : v24@0:8Q16  imp=0x7ff80d3b5ab5
    - setGeometryDescriptors:  : v24@0:8@16  imp=0x7ff80d3b5b9b
    - setMaxDepth:  : v24@0:8Q16  imp=0x7ff80d3b5a83
    - setMaxPrimitivesPerInnerNode:  : v24@0:8Q16  imp=0x7ff80d3b5b51
    - setMaxPrimitivesPerLeaf:  : v24@0:8Q16  imp=0x7ff80d3b5b1d
    - setMaxSubKeyframeTemporalSplits:  : v24@0:8Q16  imp=0x7ff80d3b5c72
    - setMinOverlap:  : v20@0:8f16  imp=0x7ff80d3b5cba
    - setMinPrimitivesPerInnerNode:  : v24@0:8Q16  imp=0x7ff80d3b5b37
    - setMinPrimitivesPerLeaf:  : v24@0:8Q16  imp=0x7ff80d3b5b03
    - setMotion:  : v20@0:8B16  imp=0x7ff80d3b5be8
    - setMotionTraversalCost:  : v20@0:8f16  imp=0x7ff80d3b5bba
    - setPrimitiveCost:  : v20@0:8f16  imp=0x7ff80d3b5b69
    - setPrimitiveDataSize:  : v24@0:8Q16  imp=0x7ff80d3b5ad5
    - setPrimitiveKeyframeCount:  : v24@0:8Q16  imp=0x7ff80d3b5bd2
    - setPrimitiveMotionEndTime:  : v20@0:8f16  imp=0x7ff80d3b5c12
    - setPrimitiveMotionStartTime:  : v20@0:8f16  imp=0x7ff80d3b5bfc
    - setSplitCapacity:  : v20@0:8f16  imp=0x7ff80d3b5ca4
    - setSplitHeuristic:  : v24@0:8Q16  imp=0x7ff80d3b5c8c
    - setTemporalSplitBias:  : v20@0:8f16  imp=0x7ff80d3b5c31
    - setTraversalCost:  : v20@0:8f16  imp=0x7ff80d3b5b7f
    - setUseFastBuild:  : v20@0:8B16  imp=0x7ff80d3b5c57
    - setUseTemporalSplits:  : v20@0:8B16  imp=0x7ff80d3b5a67
    - splitCapacity  : f16@0:8  imp=0x7ff80d3b5c99
    - splitHeuristic  : Q16@0:8  imp=0x7ff80d3b5c7f
    - temporalSplitBias  : f16@0:8  imp=0x7ff80d3b5c26
    - traversalCost  : f16@0:8  imp=0x7ff80d3b5b74
    - updateMaxDepth  : v16@0:8  imp=0x7ff80d3b5788
    - updatePipelineKey  : v16@0:8  imp=0x7ff80d3b52c4
    - useFastBuild  : B16@0:8  imp=0x7ff80d3b5c4e
    - useTemporalSplits  : B16@0:8  imp=0x7ff80d3b5c1d

## MTLBVHGeometryDescriptor : NSObject

- address: 0x7ff843e12f38  ro: 0x7ff8410e86c0
- instance size: 64  ivar start: 8  flags: 0x304
  ivar _primitiveCount : Q @ 8 (size 8)
  ivar _maskBuffer : @"<MTLBuffer>" @ 16 (size 8)
  ivar _maskBufferOffset : Q @ 24 (size 8)
  ivar _primitiveDataBuffer : @"<MTLBuffer>" @ 32 (size 8)
  ivar _primitiveDataBufferOffset : Q @ 40 (size 8)
  ivar _primitiveDataStride : Q @ 48 (size 8)
  ivar _primitiveDataElementSize : Q @ 56 (size 8)
  property primitiveType : TQ,R,N
  property primitiveCount : TQ,N,V_primitiveCount
  property maskBuffer : T@"<MTLBuffer>",W,N,V_maskBuffer
  property maskBufferOffset : TQ,N,V_maskBufferOffset
  property primitiveDataBuffer : T@"<MTLBuffer>",W,N,V_primitiveDataBuffer
  property primitiveDataBufferOffset : TQ,N,V_primitiveDataBufferOffset
  property primitiveDataStride : TQ,N,V_primitiveDataStride
  property primitiveDataElementSize : TQ,N,V_primitiveDataElementSize
  instance methods (16):
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d3b4b8c
    - primitiveDataBuffer  : @16@0:8  imp=0x7ff80d3b4b31
    - primitiveDataBufferOffset  : Q16@0:8  imp=0x7ff80d3b4b50
    - primitiveDataElementSize  : Q16@0:8  imp=0x7ff80d3b4b78
    - primitiveDataStride  : Q16@0:8  imp=0x7ff80d3b4b64
    - setPrimitiveDataBuffer:  : v24@0:8@16  imp=0x7ff80d3b4b3f
    - primitiveType  : Q16@0:8  imp=0x7ff80d3b4ac6
    - maskBuffer  : @16@0:8  imp=0x7ff80d3b4afe
    - maskBufferOffset  : Q16@0:8  imp=0x7ff80d3b4b1d
    - primitiveCount  : Q16@0:8  imp=0x7ff80d3b4aea
    - setMaskBuffer:  : v24@0:8@16  imp=0x7ff80d3b4b0c
    - setMaskBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3b4b27
    - setPrimitiveCount:  : v24@0:8Q16  imp=0x7ff80d3b4af4
    - setPrimitiveDataBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3b4b5a
    - setPrimitiveDataElementSize:  : v24@0:8Q16  imp=0x7ff80d3b4b82
    - setPrimitiveDataStride:  : v24@0:8Q16  imp=0x7ff80d3b4b6e

## MTLBVHPolygonGeometryDescriptor : MTLBVHGeometryDescriptor

- address: 0x7ff843e12f88  ro: 0x7ff8410e8940
- instance size: 144  ivar start: 64  flags: 0x304
  ivar _polygonType : Q @ 64 (size 8)
  ivar _vertexBuffers : @"NSArray" @ 72 (size 8)
  ivar _vertexStride : Q @ 80 (size 8)
  ivar _indexBuffer : @"<MTLBuffer>" @ 88 (size 8)
  ivar _indexBufferOffset : Q @ 96 (size 8)
  ivar _indexType : Q @ 104 (size 8)
  ivar _vertexFormat : Q @ 112 (size 8)
  ivar _transformationMatrixBuffer : @"<MTLBuffer>" @ 120 (size 8)
  ivar _transformationMatrixOffsetBuffer : Q @ 128 (size 8)
  ivar _transformationMatrixLayout : q @ 136 (size 8)
  property polygonType : TQ,N,V_polygonType
  property vertexBuffers : T@"NSArray",W,N,V_vertexBuffers
  property vertexStride : TQ,N,V_vertexStride
  property indexBuffer : T@"<MTLBuffer>",W,N,V_indexBuffer
  property indexBufferOffset : TQ,N,V_indexBufferOffset
  property indexType : TQ,N,V_indexType
  property vertexFormat : TQ,N,V_vertexFormat
  property transformationMatrixBuffer : T@"<MTLBuffer>",W,N,V_transformationMatrixBuffer
  property transformationMatrixBufferOffset : TQ,N,V_transformationMatrixOffsetBuffer
  property transformationMatrixLayout : Tq,N,V_transformationMatrixLayout
  instance methods (22):
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d3b4d15
    - setIndexBuffer:  : v24@0:8@16  imp=0x7ff80d3b4c32
    - indexBuffer  : @16@0:8  imp=0x7ff80d3b4c21
    - indexBufferOffset  : Q16@0:8  imp=0x7ff80d3b4c46
    - indexType  : Q16@0:8  imp=0x7ff80d3b4c68
    - setTransformationMatrixBuffer:  : v24@0:8@16  imp=0x7ff80d3b4cbd
    - transformationMatrixBuffer  : @16@0:8  imp=0x7ff80d3b4cac
    - transformationMatrixBufferOffset  : Q16@0:8  imp=0x7ff80d3b4cd1
    - transformationMatrixLayout  : q16@0:8  imp=0x7ff80d3b4cf3
    - vertexBuffers  : @16@0:8  imp=0x7ff80d3b4bda
    - vertexFormat  : Q16@0:8  imp=0x7ff80d3b4c8a
    - vertexStride  : Q16@0:8  imp=0x7ff80d3b4bff
    - primitiveType  : Q16@0:8  imp=0x7ff80d3b4bb0
    - setIndexType:  : v24@0:8Q16  imp=0x7ff80d3b4c79
    - setPolygonType:  : v24@0:8Q16  imp=0x7ff80d3b4bc9
    - polygonType  : Q16@0:8  imp=0x7ff80d3b4bb8
    - setIndexBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3b4c57
    - setTransformationMatrixBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3b4ce2
    - setTransformationMatrixLayout:  : v24@0:8q16  imp=0x7ff80d3b4d04
    - setVertexBuffers:  : v24@0:8@16  imp=0x7ff80d3b4beb
    - setVertexFormat:  : v24@0:8Q16  imp=0x7ff80d3b4c9b
    - setVertexStride:  : v24@0:8Q16  imp=0x7ff80d3b4c10

## MTLBinaryArchiveDescriptor : NSObject

- address: 0x7ff843e13140  ro: 0x7ff8410eb468
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _url : @"NSURL" @ 8 (size 8)
  ivar _options : Q @ 16 (size 8)
  property options : TQ,N,V_options
  property writingOptions : TQ,N
  property url : T@"NSURL",C,N,V_url
  instance methods (11):
    - dealloc  : v16@0:8  imp=0x7ff80d3d48c4
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3d4981
    - hash  : Q16@0:8  imp=0x7ff80d3d48ff
    - init  : @16@0:8  imp=0x7ff80d3d4888
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3d4924
    - setUrl:  : v24@0:8@16  imp=0x7ff80d3d49dd
    - url  : @16@0:8  imp=0x7ff80d3d49d3
    - options  : Q16@0:8  imp=0x7ff80d3d49ec
    - setOptions:  : v24@0:8Q16  imp=0x7ff80d3d49f6
    - writingOptions  : Q16@0:8  imp=0x7ff80d3d4874
    - setWritingOptions:  : v24@0:8Q16  imp=0x7ff80d3d487e

## MTLBinaryEntry : NSObject

- address: 0x7ff843e13230  ro: 0x7ff8410eb930
- instance size: 88  ivar start: 8  flags: 0x10
  ivar _data : @"NSObject<OS_dispatch_data>" @ 8 (size 8)
  ivar _importedLibraries : @"NSArray" @ 16 (size 8)
  ivar _importedSymbols : @"NSArray" @ 24 (size 8)
  ivar _linkedBitcodes : @"NSArray" @ 32 (size 8)
  ivar _bitcode : @"NSObject<OS_dispatch_data>" @ 40 (size 8)
  ivar _airScript : @"NSObject<OS_dispatch_data>" @ 48 (size 8)
  ivar _reflectionBlock : @"NSObject<OS_dispatch_data>" @ 56 (size 8)
  ivar _reflectionFlags : i @ 64 (size 4)
  ivar _binaryPosition : Q @ 72 (size 8)
  ivar _index : Q @ 80 (size 8)
  property data : T@"NSObject<OS_dispatch_data>",R,V_data
  property importedSymbols : T@"NSArray",R,V_importedSymbols
  property importedLibraries : T@"NSArray",R,V_importedLibraries
  property reflectionFlags : Ti,R,V_reflectionFlags
  property binaryPosition : TQ,R,V_binaryPosition
  property index : TQ,V_index
  property bitcode : T@"NSObject<OS_dispatch_data>",&
  property airScript : T@"NSObject<OS_dispatch_data>",&
  property linkedBitcodes : T@"NSArray",&,V_linkedBitcodes
  property reflectionBlock : T@"NSObject<OS_dispatch_data>",R,V_reflectionBlock
  instance methods (23):
    - dealloc  : v16@0:8  imp=0x7ff80d3d505c
    - description  : @16@0:8  imp=0x7ff80d3d50e0
    - data  : @16@0:8  imp=0x7ff80d3d51de
    - initWithData:  : @24@0:8@16  imp=0x7ff80d3d5045
    - importedSymbols  : @16@0:8  imp=0x7ff80d3d5205
    - importedLibraries  : @16@0:8  imp=0x7ff80d3d520f
    - index  : Q16@0:8  imp=0x7ff80d3d5219
    - setIndex:  : v24@0:8Q16  imp=0x7ff80d3d5223
    - reflectionFlags  : i16@0:8  imp=0x7ff80d3d51fc
    - bitcode  : @16@0:8  imp=0x7ff80d3d513d
    - reflectionBlock  : @16@0:8  imp=0x7ff80d3d51e8
    - addReflectionWithData:flag:  : v28@0:8@16i24  imp=0x7ff80d3d5013
    - airScript  : @16@0:8  imp=0x7ff80d3d5172
    - binaryPosition  : Q16@0:8  imp=0x7ff80d3d51f2
    - initWithData:binaryPosition:  : @32@0:8@16Q24  imp=0x7ff80d3d4e4d
    - initWithData:importedSymbols:importedLibraries:  : @40@0:8@16@24@32  imp=0x7ff80d3d4da3
    - initWithData:reflectionBlock:  : @32@0:8@16@24  imp=0x7ff80d3d4fad
    - initWithData:reflectionBlock:binaryPosition:  : @40@0:8@16@24Q32  imp=0x7ff80d3d4f43
    - internalInitWithData:reflectionBlock:binaryPosition:  : v40@0:8@16@24Q32  imp=0x7ff80d3d4edd
    - linkedBitcodes  : @16@0:8  imp=0x7ff80d3d51a7
    - setAirScript:  : v24@0:8@16  imp=0x7ff80d3d517c
    - setBitcode:  : v24@0:8@16  imp=0x7ff80d3d5147
    - setLinkedBitcodes:  : v24@0:8@16  imp=0x7ff80d3d51b1

## MTLBinaryKey : NSObject

- address: 0x7ff843e13190  ro: 0x7ff8410eb550
- instance size: 16  ivar start: 8  flags: 0x10
  ivar _id : ^v @ 8 (size 8)
  property value : Tr^{?=[32C]},R
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff80d3d4b09
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3d4b6f
    - description  : @16@0:8  imp=0x7ff80d3d4bac
    - hash  : Q16@0:8  imp=0x7ff80d3d4b61
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3d4ab9
    - value  : r^{?=[32C]}16@0:8  imp=0x7ff80d3d4b9e
    - initWithHash:  : @24@0:8r^v16  imp=0x7ff80d3d4a00
    - getFunctionId  : r^v16@0:8  imp=0x7ff80d3d4aff
    - isEqualToKey:  : c24@0:8@16  imp=0x7ff80d3d4a8a

## MTLBindingInternal : MTLArgument

- address: 0x7ff843e15800  ro: 0x7ff84110a0a8
- instance size: 168  ivar start: 40  flags: 0x10
  ivar _name : @"NSString" @ 40 (size 8)
  ivar _type : q @ 48 (size 8)
  ivar _access : Q @ 56 (size 8)
  ivar _index : Q @ 64 (size 8)
  ivar _isUsed : c @ 72 (size 1)
  ivar _arrayLength : Q @ 80 (size 8)
  ivar _typeInfo : @"MTLType" @ 88 (size 8)
  ivar _argument : c @ 96 (size 1)
  ivar _aliasImplicitImageBlock : c @ 97 (size 1)
  ivar _vertexDescriptorBuffer : c @ 98 (size 1)
  ivar _builtInType : Q @ 104 (size 8)
  ivar _builtInDataType : Q @ 112 (size 8)
  ivar _imageBlockKind : Q @ 120 (size 8)
  ivar _imageBlockDataSize : Q @ 128 (size 8)
  ivar _imageBlockMasterStructMembers : @"MTLStructTypeInternal" @ 136 (size 8)
  ivar _aliasImplicitImageBlockRenderTarget : Q @ 144 (size 8)
  ivar _threadgroupMemoryDataType : Q @ 152 (size 8)
  ivar _threadgroupMemoryStructType : @"MTLStructType" @ 160 (size 8)
  property isUsed : Tc
  property argument : Tc,GisArgument,SsetIsArgument:,V_argument
  property bufferAlignment : TQ,R
  property bufferDataSize : TQ,R
  property bufferDataType : TQ,R
  property bufferStructType : T@"MTLStructType",R
  property bufferPointerType : T@"MTLPointerType",R
  property threadgroupMemoryAlignment : TQ,R
  property threadgroupMemoryDataSize : TQ,R
  property textureType : TQ,R
  property textureDataType : TQ,R
  property isDepthTexture : Tc,R
  property objectPayloadAlignment : TQ,R
  property objectPayloadDataSize : TQ,R
  property meshVertexCount : TQ,R
  property meshPrimitiveCount : TQ,R
  property meshTopologyType : TQ,R
  property meshVertexStruct : T@"MTLStructTypeInternal",R
  property meshPrimitiveStruct : T@"MTLStructTypeInternal",R
  property bufferIndirectArgumentType : T@"MTLArgument",R
  property indirectConstantAlignment : TQ,R
  property indirectConstantDataSize : TQ,R
  property indirectConstantDataType : TQ,R
  property bufferPixelFormat : TQ,R,D
  property bufferALUType : TQ,R,D
  property structType : T@"MTLStructType",R,D
  property builtInType : TQ,R,V_builtInType
  property builtInDataType : TQ,R,V_builtInDataType
  property imageBlockKind : TQ,R,V_imageBlockKind
  property imageBlockDataSize : TQ,R,V_imageBlockDataSize
  property imageBlockMasterStructMembers : T@"MTLStructTypeInternal",R,V_imageBlockMasterStructMembers
  property aliasImplicitImageBlock : Tc,R,V_aliasImplicitImageBlock
  property aliasImplicitImageBlockRenderTarget : TQ,R,V_aliasImplicitImageBlockRenderTarget
  property vertexDescriptorBuffer : Tc,R,GisVertexDescriptorBuffer,V_vertexDescriptorBuffer
  property threadgroupMemoryDataType : TQ,R,V_threadgroupMemoryDataType
  property threadgroupMemoryStructType : T@"MTLStructType",R,V_threadgroupMemoryStructType
  property name : T@"NSString",R,V_name
  property type : Tq,R,V_type
  property access : TQ,R,V_access
  property index : TQ,R,V_index
  property active : Tc,R,GisActive
  property arrayLength : TQ,R,V_arrayLength
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property used : Tc,R,GisUsed
  instance methods (50):
    - dealloc  : v16@0:8  imp=0x7ff80d4d1a1c
    - description  : @16@0:8  imp=0x7ff80d4d217b
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4d21ef
    - name  : @16@0:8  imp=0x7ff80d4d22db
    - type  : q16@0:8  imp=0x7ff80d4d22ec
    - isActive  : c16@0:8  imp=0x7ff80d4d21bd
    - bufferAlignment  : Q16@0:8  imp=0x7ff80d4d1a98
    - builtInDataType  : Q16@0:8  imp=0x7ff80d4d2362
    - textureDataType  : Q16@0:8  imp=0x7ff80d4d1c2f
    - access  : Q16@0:8  imp=0x7ff80d4d22fd
    - arrayLength  : Q16@0:8  imp=0x7ff80d4d231f
    - bufferDataSize  : Q16@0:8  imp=0x7ff80d4d1abc
    - bufferStructType  : @16@0:8  imp=0x7ff80d4d1b94
    - builtInType  : Q16@0:8  imp=0x7ff80d4d2351
    - dataTypeDescription  : @16@0:8  imp=0x7ff80d4d1d4f
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4d212c
    - imageBlockKind  : Q16@0:8  imp=0x7ff80d4d2373
    - imageBlockMasterStructMembers  : @16@0:8  imp=0x7ff80d4d2395
    - index  : Q16@0:8  imp=0x7ff80d4d230e
    - structType  : @16@0:8  imp=0x7ff80d4d1a14
    - textureType  : Q16@0:8  imp=0x7ff80d4d1c08
    - threadgroupMemoryDataSize  : Q16@0:8  imp=0x7ff80d4d1be4
    - meshVertexCount  : Q16@0:8  imp=0x7ff80d4d1c9b
    - aliasImplicitImageBlock  : c16@0:8  imp=0x7ff80d4d23ab
    - aliasImplicitImageBlockRenderTarget  : Q16@0:8  imp=0x7ff80d4d23bc
    - bufferDataType  : Q16@0:8  imp=0x7ff80d4d1ae0
    - bufferIndirectArgumentType  : @16@0:8  imp=0x7ff80d4d1b70
    - bufferPointerType  : @16@0:8  imp=0x7ff80d4d1bb8
    - formattedDescription:withPrintedTypes:  : @32@0:8Q16@24  imp=0x7ff80d4d1d60
    - imageBlockDataSize  : Q16@0:8  imp=0x7ff80d4d2384
    - indirectConstantAlignment  : Q16@0:8  imp=0x7ff80d4d1b04
    - indirectConstantDataSize  : Q16@0:8  imp=0x7ff80d4d1b28
    - indirectConstantDataType  : Q16@0:8  imp=0x7ff80d4d1b4c
    - initWithName:type:access:index:active:arrayLength:  : @60@0:8@16Q24Q32Q40c48Q52  imp=0x7ff80d4d189a
    - initWithName:type:access:index:active:arrayLength:typeDescription:  : @68@0:8@16Q24Q32Q40c48Q52@60  imp=0x7ff80d4d1955
    - isArgument  : c16@0:8  imp=0x7ff80d4d2330
    - isDepthTexture  : c16@0:8  imp=0x7ff80d4d1a74
    - isUsed  : c16@0:8  imp=0x7ff80d4d21ce
    - isVertexDescriptorBuffer  : c16@0:8  imp=0x7ff80d4d23cd
    - meshPrimitiveCount  : Q16@0:8  imp=0x7ff80d4d1cbf
    - meshPrimitiveStruct  : @16@0:8  imp=0x7ff80d4d1d2b
    - meshTopologyType  : Q16@0:8  imp=0x7ff80d4d1ce3
    - meshVertexStruct  : @16@0:8  imp=0x7ff80d4d1d07
    - objectPayloadAlignment  : Q16@0:8  imp=0x7ff80d4d1c53
    - objectPayloadDataSize  : Q16@0:8  imp=0x7ff80d4d1c77
    - setIsArgument:  : v20@0:8c16  imp=0x7ff80d4d2341
    - setIsUsed:  : v20@0:8c16  imp=0x7ff80d4d21df
    - threadgroupMemoryAlignment  : Q16@0:8  imp=0x7ff80d4d1bc0
    - threadgroupMemoryDataType  : Q16@0:8  imp=0x7ff80d4d23de
    - threadgroupMemoryStructType  : @16@0:8  imp=0x7ff80d4d23ef

## MTLBlitPassDescriptor : NSObject

- address: 0x7ff843e15d00  ro: 0x7ff84110e6e8
- instance size: 8  ivar start: 8  flags: 0x0
  property sampleBufferAttachments : T@"MTLBlitPassSampleBufferAttachmentDescriptorArray",R,D
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4eb6c2
  class methods (3):
    - alloc  : @16@0:8  imp=0x7ff80d4eb64d
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4eb657
    - blitPassDescriptor  : @16@0:8  imp=0x7ff80d4eb6ca

## MTLBlitPassDescriptorInternal : MTLBlitPassDescriptor

- address: 0x7ff843e15d28  ro: 0x7ff84110e7a0
- instance size: 16  ivar start: 8  flags: 0x10
  ivar _private : {MTLBlitPassDescriptorPrivate="sampleBufferAttachments"@"MTLBlitPassSampleBufferAttachmentDescriptorArrayInternal"} @ 8 (size 8)
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ff80d4eb750
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4eb92a
    - hash  : Q16@0:8  imp=0x7ff80d4eb792
    - init  : @16@0:8  imp=0x7ff80d4eb6fd
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4eb7fc
    - _descriptorPrivate  : r^{MTLBlitPassDescriptorPrivate=@}16@0:8  imp=0x7ff80d4eb9d3
    - sampleBufferAttachments  : @16@0:8  imp=0x7ff80d4eb9e3
  class methods (1):
    - blitPassDescriptor  : @16@0:8  imp=0x7ff80d4eb6e3

## MTLBlitPassSampleBufferAttachmentDescriptor : NSObject

- address: 0x7ff843e15bc0  ro: 0x7ff84110e428
- instance size: 8  ivar start: 8  flags: 0x0
  property sampleBuffer : T@"<MTLCounterSampleBuffer>",&,D,N
  property startOfEncoderSampleIndex : TQ,D,N
  property endOfEncoderSampleIndex : TQ,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4eb285
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4eb210
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4eb21a

## MTLBlitPassSampleBufferAttachmentDescriptorArray : NSObject

- address: 0x7ff843e15c60  ro: 0x7ff84110e570
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (2):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d4eb50d
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4eb515
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4eb498
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4eb4a2

## MTLBlitPassSampleBufferAttachmentDescriptorArrayInternal : MTLBlitPassSampleBufferAttachmentDescriptorArray

- address: 0x7ff843e15c88  ro: 0x7ff84110e628
- instance size: 40  ivar start: 8  flags: 0x10
  ivar _sampleDescriptors : [4@"MTLBlitPassSampleBufferAttachmentDescriptorInternal"] @ 8 (size 32)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff80d4eb51b
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d4eb57c
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4eb5da
    - _descriptorAtIndex:  : @24@0:8Q16  imp=0x7ff80d4eb63c

## MTLBlitPassSampleBufferAttachmentDescriptorInternal : MTLBlitPassSampleBufferAttachmentDescriptor

- address: 0x7ff843e15be8  ro: 0x7ff84110e4e0
- instance size: 32  ivar start: 8  flags: 0x10
  ivar _private : {MTLBlitPassSampleBufferAttachmentDescriptorPrivate="sampleBuffer"@"<MTLCounterSampleBuffer>""startOfEncoderSampleIndex"Q"endOfEncoderSampleIndex"Q} @ 8 (size 24)
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ff80d4eb2cd
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4eb3b6
    - hash  : Q16@0:8  imp=0x7ff80d4eb47f
    - init  : @16@0:8  imp=0x7ff80d4eb28d
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4eb401
    - _descriptorPrivate  : r^{MTLBlitPassSampleBufferAttachmentDescriptorPrivate=@QQ}16@0:8  imp=0x7ff80d4eb30f
    - endOfEncoderSampleIndex  : Q16@0:8  imp=0x7ff80d4eb3a4
    - sampleBuffer  : @16@0:8  imp=0x7ff80d4eb35d
    - setSampleBuffer:  : v24@0:8@16  imp=0x7ff80d4eb31f
    - startOfEncoderSampleIndex  : Q16@0:8  imp=0x7ff80d4eb380
    - setEndOfEncoderSampleIndex:  : v24@0:8Q16  imp=0x7ff80d4eb392
    - setStartOfEncoderSampleIndex:  : v24@0:8Q16  imp=0x7ff80d4eb36e

## MTLBufferBindingInternal : MTLBindingInternal

- address: 0x7ff843e13f00  ro: 0x7ff8410f1ff8
- instance size: 192  ivar start: 168  flags: 0x10
  ivar _dataType : b15 @ 168 (size 2)
  ivar _vertexDescriptorBuffer : b1 @ 169 (size 2)
  ivar _alignment : S @ 170 (size 2)
  ivar _dataSize : I @ 172 (size 4)
  ivar _pixelFormat : Q @ 176 (size 8)
  ivar _aluType : Q @ 184 (size 8)
  property bufferAlignment : TQ,R
  property bufferDataSize : TQ,R
  property bufferDataType : TQ,R
  property bufferStructType : T@"MTLStructType",R
  property bufferPointerType : T@"MTLPointerType",R
  property name : T@"NSString",R
  property type : Tq,R
  property access : TQ,R
  property index : TQ,R
  property used : Tc,R,GisUsed
  property argument : Tc,R,GisArgument
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (19):
    - dealloc  : v16@0:8  imp=0x7ff80d406227
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4065f3
    - setAlignment:  : v24@0:8Q16  imp=0x7ff80d406266
    - bufferAlignment  : Q16@0:8  imp=0x7ff80d406379
    - bufferDataSize  : Q16@0:8  imp=0x7ff80d4063c2
    - bufferStructType  : @16@0:8  imp=0x7ff80d4063e5
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d406478
    - structType  : @16@0:8  imp=0x7ff80d406405
    - setDataSize:  : v24@0:8Q16  imp=0x7ff80d406256
    - bufferALUType  : Q16@0:8  imp=0x7ff80d4063b1
    - bufferDataType  : Q16@0:8  imp=0x7ff80d40638a
    - bufferIndirectArgumentType  : @16@0:8  imp=0x7ff80d406454
    - bufferPixelFormat  : Q16@0:8  imp=0x7ff80d4063a0
    - bufferPointerType  : @16@0:8  imp=0x7ff80d406417
    - initWithName:type:access:isActive:locationIndex:arraySize:dataType:pixelFormat:aluType:isConstantBuffer:dataSize:alignment:  : @104@0:8@16Q24Q32c40Q44Q52Q60Q68Q76c84Q88Q96  imp=0x7ff80d406110
    - isVertexDescriptorBuffer  : c16@0:8  imp=0x7ff80d406292
    - setStructType:  : v24@0:8@16  imp=0x7ff80d406370
    - setStructType:doRetain:  : v28@0:8@16c24  imp=0x7ff80d4062a8
    - setVertexDescriptorBuffer:  : v20@0:8c16  imp=0x7ff80d406277

## MTLBufferDescriptor : NSObject

- address: 0x7ff843e15f80  ro: 0x7ff84110ff10
- instance size: 104  ivar start: 8  flags: 0x0
  ivar _noCopy : c @ 8 (size 1)
  ivar _length : Q @ 16 (size 8)
  ivar _contents : ^v @ 24 (size 8)
  ivar _deallocator : @? @ 32 (size 8)
  ivar _alignment : Q @ 40 (size 8)
  ivar _resourceOptions : Q @ 48 (size 8)
  ivar _pinnedGPUAddress : Q @ 56 (size 8)
  ivar _parentGPUAddress : Q @ 64 (size 8)
  ivar _parentGPUSize : Q @ 72 (size 8)
  ivar _pointerTag : Q @ 80 (size 8)
  ivar _addressRanges : @"MTLResourceAddressRangeArray" @ 88 (size 8)
  ivar _iosurface : ^{__IOSurface=} @ 96 (size 8)
  property pinnedGPUAddress : TQ,N,V_pinnedGPUAddress
  property parentGPUAddress : TQ,N,V_parentGPUAddress
  property parentGPUSize : TQ,N,V_parentGPUSize
  property pointerTag : TQ,N,V_pointerTag
  property addressRanges : T@"MTLResourceAddressRangeArray",&,N,V_addressRanges
  property length : TQ,N,V_length
  property resourceOptions : TQ,N,V_resourceOptions
  property cpuCacheMode : TQ,D,N
  property storageMode : TQ,D,N
  property hazardTrackingMode : TQ,D,N
  property contents : T^v,N,V_contents
  property noCopy : Tc,N,V_noCopy
  property deallocator : T@?,N,V_deallocator
  property alignment : TQ,N,V_alignment
  property iosurface : T^{__IOSurface=},N,V_iosurface
  instance methods (35):
    - dealloc  : v16@0:8  imp=0x7ff80d4eddaa
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ed9b2
    - hash  : Q16@0:8  imp=0x7ff80d4edc9c
    - init  : @16@0:8  imp=0x7ff80d4ed955
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4edaba
    - length  : Q16@0:8  imp=0x7ff80d4edea4
    - setLength:  : v24@0:8Q16  imp=0x7ff80d4edeae
    - setAlignment:  : v24@0:8Q16  imp=0x7ff80d4edef3
    - resourceOptions  : Q16@0:8  imp=0x7ff80d4edefd
    - addressRanges  : @16@0:8  imp=0x7ff80d4edf61
    - alignment  : Q16@0:8  imp=0x7ff80d4edee9
    - contents  : ^v16@0:8  imp=0x7ff80d4edeb8
    - cpuCacheMode  : Q16@0:8  imp=0x7ff80d4ede41
    - deallocator  : @?16@0:8  imp=0x7ff80d4ededf
    - hazardTrackingMode  : Q16@0:8  imp=0x7ff80d4ede6a
    - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ff80d4edf7a
    - noCopy  : c16@0:8  imp=0x7ff80d4edecc
    - parentGPUAddress  : Q16@0:8  imp=0x7ff80d4edf25
    - parentGPUSize  : Q16@0:8  imp=0x7ff80d4edf39
    - setParentGPUAddress:  : v24@0:8Q16  imp=0x7ff80d4edf2f
    - setParentGPUSize:  : v24@0:8Q16  imp=0x7ff80d4edf43
    - setResourceOptions:  : v24@0:8Q16  imp=0x7ff80d4edf07
    - storageMode  : Q16@0:8  imp=0x7ff80d4ede95
    - setContents:  : v24@0:8^v16  imp=0x7ff80d4edec2
    - setStorageMode:  : v24@0:8Q16  imp=0x7ff80d4ede79
    - setCpuCacheMode:  : v24@0:8Q16  imp=0x7ff80d4ede2c
    - setHazardTrackingMode:  : v24@0:8Q16  imp=0x7ff80d4ede4e
    - setDeallocator:  : v24@0:8@?16  imp=0x7ff80d4eddfb
    - pinnedGPUAddress  : Q16@0:8  imp=0x7ff80d4edf11
    - pointerTag  : Q16@0:8  imp=0x7ff80d4edf4d
    - setAddressRanges:  : v24@0:8@16  imp=0x7ff80d4edf6b
    - setIosurface:  : v24@0:8^{__IOSurface=}16  imp=0x7ff80d4edf84
    - setNoCopy:  : v20@0:8c16  imp=0x7ff80d4eded6
    - setPinnedGPUAddress:  : v24@0:8Q16  imp=0x7ff80d4edf1b
    - setPointerTag:  : v24@0:8Q16  imp=0x7ff80d4edf57

## MTLBufferLayoutDescriptor : NSObject

- address: 0x7ff843e10f30  ro: 0x7ff8410e6458
- instance size: 8  ivar start: 8  flags: 0x0
  property stride : TQ,D,N
  property stepFunction : TQ,D,N
  property stepRate : TQ,D,N
  instance methods (4):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d382c3d
    - hash  : Q16@0:8  imp=0x7ff80d382cfc
    - isEqual:  : c24@0:8@16  imp=0x7ff80d382c45
    - isStrideDynamic  : c16@0:8  imp=0x7ff80d382d70
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d382bc8
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d382bd2

## MTLBufferLayoutDescriptorArray : NSObject

- address: 0x7ff843e10f58  ro: 0x7ff8410e65e0
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (2):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d382f56
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d382f5e
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d382ee1
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d382eeb

## MTLBufferLayoutDescriptorArrayInternal : MTLBufferLayoutDescriptorArray

- address: 0x7ff843e0fd10  ro: 0x7ff8410e6698
- instance size: 256  ivar start: 8  flags: 0x10
  ivar _descriptors : [31@"MTLBufferLayoutDescriptorInternal"] @ 8 (size 248)
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ff80d382f64
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d382fc5
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d383007

## MTLBufferLayoutDescriptorInternal : MTLBufferLayoutDescriptor

- address: 0x7ff843e0fcc0  ro: 0x7ff8410e6550
- instance size: 32  ivar start: 8  flags: 0x10
  ivar _stride : Q @ 8 (size 8)
  ivar _stepFunction : Q @ 16 (size 8)
  ivar _instanceStepRate : Q @ 24 (size 8)
  instance methods (9):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d382dec
    - init  : @16@0:8  imp=0x7ff80d382d8e
    - stride  : Q16@0:8  imp=0x7ff80d382e5d
    - setStepFunction:  : v24@0:8Q16  imp=0x7ff80d382eae
    - setStride:  : v24@0:8Q16  imp=0x7ff80d382e6e
    - isStrideDynamic  : c16@0:8  imp=0x7ff80d382e7f
    - setStepRate:  : v24@0:8Q16  imp=0x7ff80d382ed0
    - stepFunction  : Q16@0:8  imp=0x7ff80d382e9d
    - stepRate  : Q16@0:8  imp=0x7ff80d382ebf

## MTLBufferRelocation : NSObject

- address: 0x7ff843e15300  ro: 0x7ff841102e60
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _symbolName : @"NSString" @ 8 (size 8)
  ivar _buffer : @"<MTLBuffer>" @ 16 (size 8)
  ivar _offset : Q @ 24 (size 8)
  property buffer : T@"<MTLBuffer>",R,N,V_buffer
  property offset : TQ,R,N,V_offset
  property symbolName : T@"NSString",R,N,V_symbolName
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ff80d4884f8
    - buffer  : @16@0:8  imp=0x7ff80d48854c
    - initWithSymbolName:buffer:offset:  : @40@0:8@16@24Q32  imp=0x7ff80d488484
    - offset  : Q16@0:8  imp=0x7ff80d488556
    - symbolName  : @16@0:8  imp=0x7ff80d488542

## MTLBuiltInArgument : MTLBindingInternal

- address: 0x7ff843e0ffe0  ro: 0x7ff8410f2570
- instance size: 172  ivar start: 168  flags: 0x10
  ivar _builtInType : S @ 168 (size 2)
  ivar _builtInDataType : S @ 170 (size 2)
  instance methods (5):
    - isEqual:  : c24@0:8@16  imp=0x7ff80d406f8d
    - builtInDataType  : Q16@0:8  imp=0x7ff80d406e59
    - builtInType  : Q16@0:8  imp=0x7ff80d406e6a
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d406e7b
    - initWithName:type:access:active:index:dataType:builtInType:  : @68@0:8@16Q24Q32c40Q44Q52Q60  imp=0x7ff80d406df6

## MTLBuiltInMeshArgument : MTLBindingInternal

- address: 0x7ff843e13ff0  ro: 0x7ff8410f26e8
- instance size: 200  ivar start: 168  flags: 0x10
  ivar _builtInType : S @ 168 (size 2)
  ivar _builtInDataType : S @ 170 (size 2)
  ivar _meshVertexCount : S @ 172 (size 2)
  ivar _meshPrimitiveCount : S @ 174 (size 2)
  ivar _meshTopologyType : S @ 176 (size 2)
  ivar _meshVertexStruct : @"MTLStructTypeInternal" @ 184 (size 8)
  ivar _meshPrimitiveStruct : @"MTLStructTypeInternal" @ 192 (size 8)
  instance methods (11):
    - dealloc  : v16@0:8  imp=0x7ff80d4074a3
    - isEqual:  : c24@0:8@16  imp=0x7ff80d407563
    - builtInDataType  : Q16@0:8  imp=0x7ff80d40710f
    - builtInType  : Q16@0:8  imp=0x7ff80d407120
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d407131
    - meshVertexCount  : Q16@0:8  imp=0x7ff80d40750e
    - initWithName:type:access:active:index:dataType:builtInType:meshVertexStructType:meshPrimitiveStructType:meshVertexCount:meshPrimitiveCount:meshTopologyType:  : @100@0:8@16Q24Q32c40Q44Q52Q60@68@76S84S88Q92  imp=0x7ff80d407037
    - meshPrimitiveCount  : Q16@0:8  imp=0x7ff80d40751f
    - meshPrimitiveStruct  : @16@0:8  imp=0x7ff80d407552
    - meshTopologyType  : Q16@0:8  imp=0x7ff80d407530
    - meshVertexStruct  : @16@0:8  imp=0x7ff80d407541

## MTLCaptureDescriptor : NSObject

- address: 0x7ff843e149f0  ro: 0x7ff8410fb698
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _captureObject : @ @ 8 (size 8)
  ivar _destination : q @ 16 (size 8)
  ivar _outputURL : @"NSURL" @ 24 (size 8)
  property captureObject : T@,&,N,V_captureObject
  property destination : Tq,N,V_destination
  property outputURL : T@"NSURL",C,N,V_outputURL
  instance methods (11):
    - dealloc  : v16@0:8  imp=0x7ff80d45c204
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d45c24e
    - hash  : Q16@0:8  imp=0x7ff80d45c338
    - init  : @16@0:8  imp=0x7ff80d45c1c8
    - isEqual:  : c24@0:8@16  imp=0x7ff80d45c2b2
    - setDestination:  : v24@0:8q16  imp=0x7ff80d45c39e
    - destination  : q16@0:8  imp=0x7ff80d45c394
    - setCaptureObject:  : v24@0:8@16  imp=0x7ff80d45c385
    - setOutputURL:  : v24@0:8@16  imp=0x7ff80d45c3b2
    - outputURL  : @16@0:8  imp=0x7ff80d45c3a8
    - captureObject  : @16@0:8  imp=0x7ff80d45c37b

## MTLCaptureManager : NSObject

- address: 0x7ff843e10f80  ro: 0x7ff8410fb7d8
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _isCapturing : c @ 8 (size 1)
  ivar _defaultCaptureScope : @"<MTLCaptureScope>" @ 16 (size 8)
  property defaultCaptureScope : T@"<MTLCaptureScope>",&,V_defaultCaptureScope
  property isCapturing : Tc,R,V_isCapturing
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ff80d45c4d6
    - isCapturing  : c16@0:8  imp=0x7ff80d45c715
    - newCaptureScopeWithCommandQueue:  : @24@0:8@16  imp=0x7ff80d45c541
    - startCaptureWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80d45c590
    - stopCapture  : v16@0:8  imp=0x7ff80d45c707
    - supportsDestination:  : c24@0:8q16  imp=0x7ff80d45c70d
    - defaultCaptureScope  : @16@0:8  imp=0x7ff80d45c71f
    - newCaptureScopeWithDevice:  : @24@0:8@16  imp=0x7ff80d45c511
    - notifyPostPresentHandoffSPI  : v16@0:8  imp=0x7ff80d45c748
    - notifySubmissionForEyeSPI:iosurface:bounds:submitFlags:  : v48@0:8Q16^{__IOSurface=}24r^{MTLVRTextureBounds=ffff}32Q40  imp=0x7ff80d45c742
    - setDefaultCaptureScope:  : v24@0:8@16  imp=0x7ff80d45c733
    - startCaptureWithCommandQueue:  : v24@0:8@16  imp=0x7ff80d45c62f
    - startCaptureWithDevice:  : v24@0:8@16  imp=0x7ff80d45c5c3
    - startCaptureWithScope:  : v24@0:8@16  imp=0x7ff80d45c69b
  class methods (1):
    - sharedCaptureManager  : @16@0:8  imp=0x7ff80d45c497

## MTLCaptureScope : _MTLObjectWithLabel

- address: 0x7ff843e10fa8  ro: 0x7ff8410e4298
- instance size: 40  ivar start: 24  flags: 0x0
  ivar _device : @"<MTLDevice>" @ 24 (size 8)
  ivar _commandQueue : @"<MTLCommandQueue>" @ 32 (size 8)
  property label : T@"NSString",C,D
  property device : T@"<MTLDevice>",R,N,V_device
  property commandQueue : T@"<MTLCommandQueue>",R,N,V_commandQueue
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (6):
    - dealloc  : v16@0:8  imp=0x7ff80d377a2f
    - commandQueue  : @16@0:8  imp=0x7ff80d377aa4
    - device  : @16@0:8  imp=0x7ff80d377a93
    - beginScope  : v16@0:8  imp=0x7ff80d377a87
    - endScope  : v16@0:8  imp=0x7ff80d377a8d
    - initWithDevice:commandQueue:  : @32@0:8@16@24  imp=0x7ff80d3779b8

## MTLCommandBufferDescriptor : NSObject

- address: 0x7ff843e165c0  ro: 0x7ff841111c98
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _logState : @"<MTLLogState>" @ 8 (size 8)
  property retainedReferences : Tc,D,N
  property errorOptions : TQ,D,N
  property logState : T@"<MTLLogState>",&,N,V_logState
  instance methods (3):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f1593
    - logState  : @16@0:8  imp=0x7ff80d4f159b
    - setLogState:  : v24@0:8@16  imp=0x7ff80d4f15a5
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4f151e
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f1528

## MTLCommandQueueDescriptor : NSObject

- address: 0x7ff843e10fd0  ro: 0x7ff8411151a0
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _maxCommandBufferCount : Q @ 8 (size 8)
  ivar _logState : @"<MTLLogState>" @ 16 (size 8)
  property maxCommandBufferCount : TQ,N,V_maxCommandBufferCount
  property logState : T@"<MTLLogState>",&,N,V_logState
  instance methods (6):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f5906
    - maxCommandBufferCount  : Q16@0:8  imp=0x7ff80d4f590e
    - reset  : v16@0:8  imp=0x7ff80d4f5900
    - setMaxCommandBufferCount:  : v24@0:8Q16  imp=0x7ff80d4f5918
    - logState  : @16@0:8  imp=0x7ff80d4f5922
    - setLogState:  : v24@0:8@16  imp=0x7ff80d4f592c
  class methods (3):
    - alloc  : @16@0:8  imp=0x7ff80d34e956
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d34e960
    - commandQueueDescriptor  : @16@0:8  imp=0x7ff80d4f58e7

## MTLCommandQueueDescriptorInternal : MTLCommandQueueDescriptor

- address: 0x7ff843e10df0  ro: 0x7ff8411154f0
- instance size: 97  ivar start: 24  flags: 0x0
  ivar _maxCommandBufferCount : Q @ 24 (size 8)
  ivar _qosLevel : Q @ 32 (size 8)
  ivar _commitQueue : @"NSObject<OS_dispatch_queue>" @ 40 (size 8)
  ivar _commitSynchronously : c @ 48 (size 1)
  ivar _completionQueue : @"NSObject<OS_dispatch_queue>" @ 56 (size 8)
  ivar _disableCrossQueueHazardTracking : c @ 64 (size 1)
  ivar _disableAsyncCompletionDispatch : c @ 65 (size 1)
  ivar _openGLQueue : c @ 66 (size 1)
  ivar _devicePartition : Q @ 72 (size 8)
  ivar _disableIOFencing : c @ 80 (size 1)
  ivar _enableLowLatencySignalSharedEvent : c @ 81 (size 1)
  ivar _enableLowLatencyWaitSharedEvent : c @ 82 (size 1)
  ivar _lockParameterBufferSizeToMax : c @ 83 (size 1)
  ivar _logState : @"<MTLLogState>" @ 88 (size 8)
  ivar _commitsWithQoS : c @ 96 (size 1)
  property qosLevel : TQ,N,V_qosLevel
  property commitQueue : T@"NSObject<OS_dispatch_queue>",N,V_commitQueue
  property commitSynchronously : Tc,N,V_commitSynchronously
  property completionQueue : T@"NSObject<OS_dispatch_queue>",N,V_completionQueue
  property disableCrossQueueHazardTracking : Tc,N,V_disableCrossQueueHazardTracking
  property disableAsyncCompletionDispatch : Tc,N,V_disableAsyncCompletionDispatch
  property devicePartition : TQ,N,V_devicePartition
  property isOpenGLQueue : Tc,V_openGLQueue
  property disableIOFencing : Tc,N,V_disableIOFencing
  property enableLowLatencySignalSharedEvent : Tc,N,V_enableLowLatencySignalSharedEvent
  property enableLowLatencyWaitSharedEvent : Tc,N,V_enableLowLatencyWaitSharedEvent
  property lockParameterBufferSizeToMax : Tc,N,V_lockParameterBufferSizeToMax
  property commitsWithQoS : Tc,N,V_commitsWithQoS
  instance methods (35):
    - dealloc  : v16@0:8  imp=0x7ff80d4f593b
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f59a7
    - description  : @16@0:8  imp=0x7ff80d4f5e82
    - init  : @16@0:8  imp=0x7ff80d34e9cb
    - completionQueue  : @16@0:8  imp=0x7ff80d34f294
    - disableCrossQueueHazardTracking  : c16@0:8  imp=0x7ff80d4f5eb7
    - commitQueue  : @16@0:8  imp=0x7ff80d34f272
    - commitSynchronously  : c16@0:8  imp=0x7ff80d34f283
    - commitsWithQoS  : c16@0:8  imp=0x7ff80d4f5fd1
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4f5bef
    - isOpenGLQueue  : c16@0:8  imp=0x7ff80d34f2a5
    - maxCommandBufferCount  : Q16@0:8  imp=0x7ff80d34f250
    - qosLevel  : Q16@0:8  imp=0x7ff80d34f261
    - setCompletionQueue:  : v24@0:8@16  imp=0x7ff80d4f5bad
    - setMaxCommandBufferCount:  : v24@0:8Q16  imp=0x7ff80d34ea7d
    - devicePartition  : Q16@0:8  imp=0x7ff80d4f5f09
    - setCommitQueue:  : v24@0:8@16  imp=0x7ff80d4f5b6b
    - enableLowLatencyWaitSharedEvent  : c16@0:8  imp=0x7ff80d4f5f6d
    - disableAsyncCompletionDispatch  : c16@0:8  imp=0x7ff80d4f5ed8
    - disableIOFencing  : c16@0:8  imp=0x7ff80d4f5f2b
    - enableLowLatencySignalSharedEvent  : c16@0:8  imp=0x7ff80d4f5f4c
    - lockParameterBufferSizeToMax  : c16@0:8  imp=0x7ff80d4f5f8e
    - logState  : @16@0:8  imp=0x7ff80d4f5faf
    - setCommitSynchronously:  : v20@0:8c16  imp=0x7ff80d4f5ea7
    - setCommitsWithQoS:  : v20@0:8c16  imp=0x7ff80d4f5fe2
    - setDevicePartition:  : v24@0:8Q16  imp=0x7ff80d4f5f1a
    - setDisableAsyncCompletionDispatch:  : v20@0:8c16  imp=0x7ff80d4f5ee9
    - setDisableCrossQueueHazardTracking:  : v20@0:8c16  imp=0x7ff80d4f5ec8
    - setDisableIOFencing:  : v20@0:8c16  imp=0x7ff80d4f5f3c
    - setEnableLowLatencySignalSharedEvent:  : v20@0:8c16  imp=0x7ff80d4f5f5d
    - setEnableLowLatencyWaitSharedEvent:  : v20@0:8c16  imp=0x7ff80d4f5f7e
    - setIsOpenGLQueue:  : v20@0:8c16  imp=0x7ff80d4f5ef9
    - setLockParameterBufferSizeToMax:  : v20@0:8c16  imp=0x7ff80d4f5f9f
    - setLogState:  : v24@0:8@16  imp=0x7ff80d4f5fc0
    - setQosLevel:  : v24@0:8Q16  imp=0x7ff80d4f5e96

## MTLCompileFunctionRequestData : NSObject

- address: 0x7ff843e15260  ro: 0x7ff8411020b8
- instance size: 216  ivar start: 8  flags: 0x0
  ivar _sync : c @ 8 (size 1)
  ivar _function : @"MTLFunction" @ 16 (size 8)
  ivar _functionOptions : Q @ 24 (size 8)
  ivar _pipelineOptions : Q @ 32 (size 8)
  ivar _frameworkData : @"NSObject<OS_dispatch_data>" @ 40 (size 8)
  ivar _driverKeyData : @"NSObject<OS_dispatch_data>" @ 48 (size 8)
  ivar _airScript : @"NSObject<OS_dispatch_data>" @ 56 (size 8)
  ivar _archiverId : @"NSObject<OS_dispatch_data>" @ 64 (size 8)
  ivar _pipelineCache : @"<MTLPipelineCache>" @ 72 (size 8)
  ivar _archiveHashKey : {?="key"[32C]} @ 80 (size 32)
  ivar _destinationBinaryArchive : @"<MTLBinaryArchive>" @ 112 (size 8)
  ivar _binaryArchives : @"NSArray" @ 120 (size 8)
  ivar _visibleFunctions : @"NSArray" @ 128 (size 8)
  ivar _privateVisibleFunctions : @"NSArray" @ 136 (size 8)
  ivar _visibleFunctionGroups : @"NSDictionary" @ 144 (size 8)
  ivar _meshShaderEmulatorEnabled : c @ 152 (size 1)
  ivar _emulatorGeneratesVertexShader : c @ 153 (size 1)
  ivar _emulatorLowersFragmentShader : c @ 154 (size 1)
  ivar _emulatorMaxVertexAmplificationCount : I @ 156 (size 4)
  ivar _maxAccelerationStructureTraversalDepth : I @ 160 (size 4)
  ivar _timeoutInSeconds : Q @ 168 (size 8)
  ivar _gpuCompilerSPIOptions : @"NSDictionary" @ 176 (size 8)
  ivar _vendorPluginFunctionId : {?="key"[32C]} @ 184 (size 32)
  property sync : Tc,N,V_sync
  property functionOptions : TQ,N,V_functionOptions
  property pipelineOptions : TQ,N,V_pipelineOptions
  property function : T@"MTLFunction",&,N,V_function
  property frameworkData : T@"NSObject<OS_dispatch_data>",N
  property driverKeyData : T@"NSObject<OS_dispatch_data>",N
  property pipelineCache : T@"<MTLPipelineCache>",&,N,V_pipelineCache
  property archiveHashKey : T{?=[32C]},N,V_archiveHashKey
  property destinationBinaryArchive : T@"<MTLBinaryArchive>",&,N,V_destinationBinaryArchive
  property binaryArchives : T@"NSArray",C,N,V_binaryArchives
  property visibleFunctions : T@"NSArray",C,N,V_visibleFunctions
  property privateVisibleFunctions : T@"NSArray",C,N,V_privateVisibleFunctions
  property visibleFunctionGroups : T@"NSDictionary",C,N,V_visibleFunctionGroups
  property timeoutInSeconds : TQ,N,V_timeoutInSeconds
  property meshShaderEmulatorEnabled : Tc,N,V_meshShaderEmulatorEnabled
  property emulatorGeneratesVertexShader : Tc,N,V_emulatorGeneratesVertexShader
  property emulatorLowersFragmentShader : Tc,N,V_emulatorLowersFragmentShader
  property emulatorMaxVertexAmplificationCount : TI,N,V_emulatorMaxVertexAmplificationCount
  property maxAccelerationStructureTraversalDepth : TI,N,V_maxAccelerationStructureTraversalDepth
  property airScript : T@"NSObject<OS_dispatch_data>",N
  property vendorPluginFunctionId : T{?=[32C]},N,V_vendorPluginFunctionId
  property archiverId : T@"NSObject<OS_dispatch_data>",N
  property gpuCompilerSPIOptions : T@"NSDictionary",C,N,V_gpuCompilerSPIOptions
  instance methods (47):
    - dealloc  : v16@0:8  imp=0x7ff80d487226
    - pipelineOptions  : Q16@0:8  imp=0x7ff80d48731e
    - binaryArchives  : @16@0:8  imp=0x7ff80d487392
    - function  : @16@0:8  imp=0x7ff80d4872f1
    - gpuCompilerSPIOptions  : @16@0:8  imp=0x7ff80d4874ce
    - maxAccelerationStructureTraversalDepth  : I16@0:8  imp=0x7ff80d48747c
    - pipelineCache  : @16@0:8  imp=0x7ff80d487332
    - setBinaryArchives:  : v24@0:8@16  imp=0x7ff80d48739c
    - setFunction:  : v24@0:8@16  imp=0x7ff80d4872fb
    - setGpuCompilerSPIOptions:  : v24@0:8@16  imp=0x7ff80d4874db
    - setPipelineOptions:  : v24@0:8Q16  imp=0x7ff80d487328
    - sync  : c16@0:8  imp=0x7ff80d4872de
    - setSync:  : v20@0:8c16  imp=0x7ff80d4872e8
    - functionOptions  : Q16@0:8  imp=0x7ff80d48730a
    - airScript  : @16@0:8  imp=0x7ff80d487169
    - archiveHashKey  : {?=[32C]}16@0:8  imp=0x7ff80d48734b
    - archiverId  : @16@0:8  imp=0x7ff80d4871e7
    - destinationBinaryArchive  : @16@0:8  imp=0x7ff80d487379
    - driverKeyData  : @16@0:8  imp=0x7ff80d4871a8
    - emulatorGeneratesVertexShader  : c16@0:8  imp=0x7ff80d487432
    - emulatorLowersFragmentShader  : c16@0:8  imp=0x7ff80d48744b
    - emulatorMaxVertexAmplificationCount  : I16@0:8  imp=0x7ff80d487464
    - frameworkData  : @16@0:8  imp=0x7ff80d48712a
    - meshShaderEmulatorEnabled  : c16@0:8  imp=0x7ff80d487419
    - privateVisibleFunctions  : @16@0:8  imp=0x7ff80d4873c7
    - setAirScript:  : v24@0:8@16  imp=0x7ff80d487173
    - setArchiveHashKey:  : v48@0:8{?=[32C]}16  imp=0x7ff80d487363
    - setArchiverId:  : v24@0:8@16  imp=0x7ff80d4871f1
    - setDestinationBinaryArchive:  : v24@0:8@16  imp=0x7ff80d487383
    - setDriverKeyData:  : v24@0:8@16  imp=0x7ff80d4871b2
    - setEmulatorGeneratesVertexShader:  : v20@0:8c16  imp=0x7ff80d48743f
    - setEmulatorLowersFragmentShader:  : v20@0:8c16  imp=0x7ff80d487458
    - setEmulatorMaxVertexAmplificationCount:  : v20@0:8I16  imp=0x7ff80d487470
    - setFrameworkData:  : v24@0:8@16  imp=0x7ff80d487134
    - setFunctionOptions:  : v24@0:8Q16  imp=0x7ff80d487314
    - setMaxAccelerationStructureTraversalDepth:  : v20@0:8I16  imp=0x7ff80d487488
    - setMeshShaderEmulatorEnabled:  : v20@0:8c16  imp=0x7ff80d487426
    - setPipelineCache:  : v24@0:8@16  imp=0x7ff80d48733c
    - setPrivateVisibleFunctions:  : v24@0:8@16  imp=0x7ff80d4873d4
    - setTimeoutInSeconds:  : v24@0:8Q16  imp=0x7ff80d48740c
    - setVendorPluginFunctionId:  : v48@0:8{?=[32C]}16  imp=0x7ff80d4874b2
    - setVisibleFunctionGroups:  : v24@0:8@16  imp=0x7ff80d4873f0
    - setVisibleFunctions:  : v24@0:8@16  imp=0x7ff80d4873b8
    - timeoutInSeconds  : Q16@0:8  imp=0x7ff80d4873ff
    - vendorPluginFunctionId  : {?=[32C]}16@0:8  imp=0x7ff80d487494
    - visibleFunctionGroups  : @16@0:8  imp=0x7ff80d4873e3
    - visibleFunctions  : @16@0:8  imp=0x7ff80d4873ab
  class methods (1):
    - newVisibleRequestWithFunction:descriptor:  : @32@0:8@16@24  imp=0x7ff80d486e28

## MTLCompileOptions : NSObject

- address: 0x7ff843e10ff8  ro: 0x7ff8411018b0
- instance size: 8  ivar start: 8  flags: 0x0
  property tracingEnabled : Tc,D,N
  property framebufferReadEnabled : Tc,D,N
  property debuggingEnabled : Tc,D,N
  property compileTimeStatisticsEnabled : Tc,D,N
  property additionalCompilerArguments : T@"NSString",C,D,N
  property sourceLanguage : TC,D,N
  property preprocessorMacros : T@"NSDictionary",C,D,N
  property fastMathEnabled : Tc,D,N
  property mathMode : Tq,D,N
  property mathFloatingPointFunctions : Tq,D,N
  property languageVersion : TQ,D,N
  property libraryType : Tq,D,N
  property installName : T@"NSString",C,D,N
  property libraries : T@"NSArray",C,D,N
  property preserveInvariance : Tc,D,N
  property optimizationLevel : Tq,D,N
  property compileSymbolVisibility : Tq,D,N
  property allowReferencingUndefinedSymbols : Tc,D,N
  property maxTotalThreadsPerThreadgroup : TQ,D,N
  property enableLogging : Tc,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4853e4
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d48536f
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d485379

## MTLCompileOptionsInternal : MTLCompileOptions

- address: 0x7ff843e10350  ro: 0x7ff841101bc8
- instance size: 145  ivar start: 8  flags: 0x10
  ivar _userSetLanguageVersion : c @ 8 (size 1)
  ivar _preprocessorMacros : @"NSDictionary" @ 16 (size 8)
  ivar _mathMode : q @ 24 (size 8)
  ivar _mathFloatingPointFunctions : q @ 32 (size 8)
  ivar _framebufferReadEnabled : c @ 40 (size 1)
  ivar _tracingEnabled : c @ 41 (size 1)
  ivar _debuggingEnabled : c @ 42 (size 1)
  ivar _languageVersion : Q @ 48 (size 8)
  ivar _compileTimeStatisticsEnabled : c @ 56 (size 1)
  ivar _additionalCompilerArguments : @"NSString" @ 64 (size 8)
  ivar _sourceLanguage : C @ 72 (size 1)
  ivar _libraryType : q @ 80 (size 8)
  ivar _libraries : @"NSArray" @ 88 (size 8)
  ivar _installName : @"NSString" @ 96 (size 8)
  ivar _preserveInvariance : c @ 104 (size 1)
  ivar _optimizationLevel : q @ 112 (size 8)
  ivar _compileSymbolVisibility : q @ 120 (size 8)
  ivar _allowReferencingUndefinedSymbols : c @ 128 (size 1)
  ivar _maxTotalThreadsPerThreadgroup : Q @ 136 (size 8)
  ivar _enableLogging : c @ 144 (size 1)
  instance methods (49):
    - dealloc  : v16@0:8  imp=0x7ff80d4855ed
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d485a12
    - description  : @16@0:8  imp=0x7ff80d486290
    - hash  : Q16@0:8  imp=0x7ff80d485879
    - init  : @16@0:8  imp=0x7ff80d4854d9
    - isEqual:  : c24@0:8@16  imp=0x7ff80d485661
    - setAdditionalCompilerArguments:  : v24@0:8@16  imp=0x7ff80d485c73
    - additionalCompilerArguments  : @16@0:8  imp=0x7ff80d485c62
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d485cd4
    - installName  : @16@0:8  imp=0x7ff80d486d3d
    - libraries  : @16@0:8  imp=0x7ff80d485bb6
    - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff80d486de5
    - setLibraries:  : v24@0:8@16  imp=0x7ff80d485bc7
    - setTracingEnabled:  : v20@0:8c16  imp=0x7ff80d486cc9
    - fastMathEnabled  : c16@0:8  imp=0x7ff80d486bcd
    - languageVersion  : Q16@0:8  imp=0x7ff80d486ca7
    - setLibraryType:  : v24@0:8q16  imp=0x7ff80d486d2c
    - setInstallName:  : v24@0:8@16  imp=0x7ff80d486d4e
    - allowReferencingUndefinedSymbols  : c16@0:8  imp=0x7ff80d486dc4
    - compileSymbolVisibility  : q16@0:8  imp=0x7ff80d486da2
    - compileTimeStatisticsEnabled  : c16@0:8  imp=0x7ff80d486cd9
    - debuggingEnabled  : c16@0:8  imp=0x7ff80d486c65
    - enableLogging  : c16@0:8  imp=0x7ff80d486e07
    - exportDictionary  : @16@0:8  imp=0x7ff80d4862a4
    - framebufferReadEnabled  : c16@0:8  imp=0x7ff80d486c86
    - importDictionary:  : v24@0:8@16  imp=0x7ff80d486736
    - libraryType  : q16@0:8  imp=0x7ff80d486d1b
    - mathFloatingPointFunctions  : q16@0:8  imp=0x7ff80d486c43
    - mathMode  : q16@0:8  imp=0x7ff80d486c21
    - optimizationLevel  : q16@0:8  imp=0x7ff80d486d80
    - preprocessorMacros  : @16@0:8  imp=0x7ff80d485c0c
    - preserveInvariance  : c16@0:8  imp=0x7ff80d486d5f
    - setAllowReferencingUndefinedSymbols:  : v20@0:8c16  imp=0x7ff80d486dd5
    - setCompileSymbolVisibility:  : v24@0:8q16  imp=0x7ff80d486db3
    - setCompileTimeStatisticsEnabled:  : v20@0:8c16  imp=0x7ff80d486cea
    - setDebuggingEnabled:  : v20@0:8c16  imp=0x7ff80d486c76
    - setEnableLogging:  : v20@0:8c16  imp=0x7ff80d486e18
    - setFastMathEnabled:  : v20@0:8c16  imp=0x7ff80d486bf7
    - setFramebufferReadEnabled:  : v20@0:8c16  imp=0x7ff80d486c97
    - setLanguageVersion:  : v24@0:8Q16  imp=0x7ff80d485cb8
    - setMathFloatingPointFunctions:  : v24@0:8q16  imp=0x7ff80d486c54
    - setMathMode:  : v24@0:8q16  imp=0x7ff80d486c32
    - setMaxTotalThreadsPerThreadgroup:  : v24@0:8Q16  imp=0x7ff80d486df6
    - setOptimizationLevel:  : v24@0:8q16  imp=0x7ff80d486d91
    - setPreprocessorMacros:  : v24@0:8@16  imp=0x7ff80d485c1d
    - setPreserveInvariance:  : v20@0:8c16  imp=0x7ff80d486d70
    - setSourceLanguage:  : v20@0:8C16  imp=0x7ff80d486d0b
    - sourceLanguage  : C16@0:8  imp=0x7ff80d486cfa
    - tracingEnabled  : c16@0:8  imp=0x7ff80d486cb8

## MTLCompiler : NSObject

- address: 0x7ff843e11020  ro: 0x7ff841104330
- instance size: 72  ivar start: 8  flags: 0x4
  ivar _device : @"_MTLDevice" @ 8 (size 8)
  ivar _pluginPath : @"NSString" @ 16 (size 8)
  ivar _compilerQueue : @"NSObject<OS_dispatch_queue>" @ 24 (size 8)
  ivar _compilerConnectionManager : ^{MTLCompilerConnectionManager=^^?iBi} @ 32 (size 8)
  ivar _compilerId : I @ 40 (size 4)
  ivar _compilerFlags : Q @ 48 (size 8)
  ivar _shaderCache : {shared_ptr<MTLCompilerCache>="__ptr_"^{MTLCompilerCache}"__cntrl_"^{__shared_weak_count}} @ 56 (size 16)
  property pluginPath : T@"NSString",R,C,V_pluginPath
  property compilerQueue : T@"NSObject<OS_dispatch_queue>",R,V_compilerQueue
  property compilerConnectionManager : T^{MTLCompilerConnectionManager=^^?iBi},R,V_compilerConnectionManager
  property compilerId : TI,R,V_compilerId
  property compilerFlags : TQ,R,V_compilerFlags
  instance methods (89):
    - dealloc  : v16@0:8  imp=0x7ff80d49b246
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d4b31d9
    - .cxx_construct  : @16@0:8  imp=0x7ff80d4b31e7
    - allowLibrariesFromOtherPlatforms  : v16@0:8  imp=0x7ff80d4b3194
    - getShaderCacheKeys  : ^v16@0:8  imp=0x7ff80d49b1ac
    - libraryCacheStats  : {?=II}16@0:8  imp=0x7ff80d49b210
    - newPrecompiledComputePipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ff80d4afb4b
    - newPrecompiledRenderPipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ff80d4afaaf
    - pipelineCacheStats  : {?=II}16@0:8  imp=0x7ff80d49b230
    - unloadShaderCaches  : v16@0:8  imp=0x7ff80d49b142
    - downgradeFunctionRequest:targetLLVMVersion:frameworkData:error:  : @44@0:8r^{MTLCompilerFunctionRequest=^^?i@QIIIII@@III@@Q@@@@iBIB*^v@Q@@}16I24^v28^@36  imp=0x7ff80d4a35f6
    - getFunctionId:airScript:vendorPluginFunctionId:bitcodeHashList:  : {MTLHashKey={MTLHashMask<4>=QQC}{?=[32C]}{vector<MTLUINT256_t, std::allocator<MTLUINT256_t>>=^{?}^{?}{__compressed_pair<MTLUINT256_t *, std::allocator<MTLUINT256_t>>=^{?}}}}48@0:8@16r^v24^{?=[32C]}32^v40  imp=0x7ff80d49d4bc
    - addComputePipelineStateWithDescriptor:destinationBinaryArchive:options:error:  : c48@0:8@16@24Q32^@40  imp=0x7ff80d4a4e43
    - addFunctionKeys:function:driverData:frameworkData:compilerOptions:  : v52@0:8^{RequiredFunctionKeys=[8@][8@]}16@24@32@40i48  imp=0x7ff80d4ad7f1
    - addLegacyCompiledOutput:cachedCompiledOutput:importedSymbols:importedLibraries:hashKey:type:functionCache:  : v76@0:8@16@24@32@40@48c56{shared_ptr<MultiLevelBinaryCache>=^{MultiLevelBinaryCache}^{__shared_weak_count}}60  imp=0x7ff80d49d095
    - addLegacyCompiledOutput:importedSymbols:importedLibraries:hashKey:type:functionCache:  : v68@0:8@16@24@32@40c48{shared_ptr<MultiLevelBinaryCache>=^{MultiLevelBinaryCache}^{__shared_weak_count}}52  imp=0x7ff80d49d125
    - addMeshRenderPipelineStateWithDescriptor:destinationBinaryArchive:options:error:  : c48@0:8@16@24Q32^@40  imp=0x7ff80d4a4f44
    - addRenderPipelineStateWithDescriptor:destinationBinaryArchive:options:error:  : c48@0:8@16@24Q32^@40  imp=0x7ff80d4a4e9c
    - addTileRenderPipelineStateWithDescriptor:destinationBinaryArchive:options:error:  : c48@0:8@16@24Q32^@40  imp=0x7ff80d4a4ef0
    - cacheLegacyCompilerData:cachedData:hashMap:libraryData:functionCache:  : v64@0:8^v16^v24^v32^v40{shared_ptr<MultiLevelBinaryCache>=^{MultiLevelBinaryCache}^{__shared_weak_count}}48  imp=0x7ff80d49d273
    - compileDynamicLibraryWithDescriptor:computePipelineDescriptor:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff80d4a49ad
    - compileDynamicLibraryWithDescriptor:computePipelineDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ff80d4a4cda
    - compileFunction:frameworkData:driverKeyData:options:pipelineCache:completionHandler:  : v64@0:8@16@24@32Q40@48@?56  imp=0x7ff80d4a4669
    - compileFunction:frameworkData:driverKeyData:options:pipelineCache:sync:completionHandler:  : v68@0:8@16@24@32Q40@48B56@?60  imp=0x7ff80d4a474a
    - compileFunction:serializedData:stateData:options:completionHandler:  : v56@0:8@16@24@32Q40@?48  imp=0x7ff80d4a4fbb
    - compileFunction:serializedPipelineData:stateData:linkDataSize:frameworkLinking:options:pipelineCache:sync:completionHandler:  : v76@0:8@16@24@32Q40c48I52@56B64@?68  imp=0x7ff80d365914
    - compileFunction:serializedPipelineData:stateData:linkDataSize:frameworkLinking:options:sync:completionHandler:  : v68@0:8@16@24@32Q40c48I52B56@?60  imp=0x7ff80d3658df
    - compileFunction:visibleFunctions:privateVisibleFunctions:visibleFunctionGroups:frameworkData:driverKeyData:options:pipelineCache:sync:completionHandler:  : v92@0:8@16@24@32@40@48@56Q64@72B80@?84  imp=0x7ff80d4a4831
    - compileFunction:visibleFunctions:visibleFunctionGroups:frameworkData:driverKeyData:options:pipelineCache:sync:completionHandler:  : v84@0:8@16@24@32@40@48Q56@64B72@?76  imp=0x7ff80d4a495d
    - compileFunctionRequest:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d4a1e46
    - compileFunctionRequestInternal:frameworkLinking:linkDataSize:reflectionOnly:completionHandler:  : v48@0:8@16c24Q28c36@?40  imp=0x7ff80d49e8e9
    - compileLibraryRequest:completionHandler:  : v64@0:8{MTLCompileLibraryRequestData=B@I@@}16@?56  imp=0x7ff80d4a331c
    - compileRequest:binaryArchives:failOnBinaryArchiveMiss:pipelineCache:sync:completionHandler:  : v56@0:8@16@24B32@36B44@?48  imp=0x7ff80d49baba
    - compileRequest:binaryArchives:sync:completionHandler:  : v44@0:8@16@24B32@?36  imp=0x7ff80d49ba94
    - compileRequest:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d49b9e8
    - compileRequest:pipelineCache:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff80d49ba54
    - compileRequest:pipelineCache:sync:completionHandler:  : v44@0:8@16@24B32@?36  imp=0x7ff80d49ba6c
    - compileRequestInternal:binaryArchives:failOnBinaryArchiveMiss:pipelineCache:sync:completionHandler:  : v56@0:8@16@24B32@36B44@?48  imp=0x7ff80d49b3bc
    - compileStatelessFunctionRequest:reflectionOnly:completionHandler:  : v36@0:8@16c24@?28  imp=0x7ff80d4a1ef9
    - compilerConnectionManager  : ^{MTLCompilerConnectionManager=^^?iBi}16@0:8  imp=0x7ff80d4b31bc
    - compilerFlags  : Q16@0:8  imp=0x7ff80d4b31cf
    - compilerId  : I16@0:8  imp=0x7ff80d4b31c6
    - compilerQueue  : @16@0:8  imp=0x7ff80d4b31b2
    - computeVariantEntryWithDescriptor:airDescriptor:options:serializedComputeDataDescriptor:asyncCompile:pipelineCache:destinationBinaryArchive:computeProgram:kernelDriverCompileTimeData:compileTimeStatistics:  : ^{VariantEntry=*QQQ{os_unfair_lock_s=I}@@Q@@}92@0:8@16@24Q32@40B48@52@60^^{MTLProgramObject}68^@76@84  imp=0x7ff80d4afbd7
    - copyShaderCacheToPath:  : c24@0:8@16  imp=0x7ff80d49b1bb
    - createBinaryArchiveAsRecompileTarget:completionHandler:  : v28@0:8c16@?20  imp=0x7ff80d49cab6
    - createBinaryArchiveWithCompletionHanlder:  : v24@0:8@?16  imp=0x7ff80d49ca9f
    - createErrorMessageWithRequest:key:cacheType:itemLookedFor:  : @48@0:8@16@24r*32r*40  imp=0x7ff80d49e70e
    - createMeshStageAndLinkPipelineWithFragment:fragmentVariant:objectFunction:serializedObjectDescriptor:meshFunction:serializedMeshDescriptor:descriptor:airDescriptor:destinationArchive:options:reflection:compileStatistics:fragmentCompileTimeData:pipelineArchiverId:error:completionHandler:  : @144@0:8^v16@24@32@40@48@56@64@72@80Q88^@96@104@112@120^@128@?136  imp=0x7ff80d4a65f5
    - createVertexStageAndLinkPipelineWithFragment:fragmentVariant:vertexFunction:serializedVertexDescriptor:descriptor:airDescriptor:destinationArchive:options:reflection:compileStatistics:fragmentCompileTimeData:pipelineArchiverId:error:completionHandler:  : @128@0:8^v16@24@32@40@48@56@64Q72^@80@88@96@104^@112@?120  imp=0x7ff80d4abf9f
    - downgradeRequest:frameworkData:error:  : B40@0:8^{MTLCompilerFunctionRequest=^^?i@QIIIII@@III@@Q@@@@iBIB*^v@Q@@}16^v24^@32  imp=0x7ff80d4a3c29
    - generateMachOWithID:binaryEntries:machOSpecializedData:machOType:Path:platform:bitcodeList:completionHandler:  : v92@0:8r*16{shared_ptr<std::vector<machOEntry>>=^v^{__shared_weak_count}}24r^v40i48@52Q60{shared_ptr<std::unordered_map<MTLUINT256_t, NSObject<OS_dispatch_data> *, UnorderedContainerHash, UnorderedContainerHash>>=^v^{__shared_weak_count}}68@?84  imp=0x7ff80d49bacc
    - getBuiltInFunctionId:  : {MTLHashKey={MTLHashMask<4>=QQC}{?=[32C]}{vector<MTLUINT256_t, std::allocator<MTLUINT256_t>>=^{?}^{?}{__compressed_pair<MTLUINT256_t *, std::allocator<MTLUINT256_t>>=^{?}}}}24@0:8^{?=[32C]}16  imp=0x7ff80d49b301
    - getDataForScript:device:function:functionType:compilerOptions:compilerOptionsSize:compiledNextStageVariant:dataSize:  : ^v80@0:8r^v16@24@32Q40^*48Q56@64^Q72  imp=0x7ff80d49e128
    - getFunctionId:  : {MTLHashKey={MTLHashMask<4>=QQC}{?=[32C]}{vector<MTLUINT256_t, std::allocator<MTLUINT256_t>>=^{?}^{?}{__compressed_pair<MTLUINT256_t *, std::allocator<MTLUINT256_t>>=^{?}}}}24@0:8@16  imp=0x7ff80d49d823
    - getFunctionId:airScript:vendorPluginFunctionId:  : {MTLHashKey={MTLHashMask<4>=QQC}{?=[32C]}{vector<MTLUINT256_t, std::allocator<MTLUINT256_t>>=^{?}^{?}{__compressed_pair<MTLUINT256_t *, std::allocator<MTLUINT256_t>>=^{?}}}}40@0:8@16r^v24^{?=[32C]}32  imp=0x7ff80d49d79e
    - getFunctionKeyWithRenderPipelineDescriptor:options:unfilteredOptions:airScript:function:functionType:compiledNextStageVariant:keySize:  : ^v80@0:8@16Q24Q32r^v40@48Q56@64^Q72  imp=0x7ff80d49e254
    - getFunctionKeyWithRenderPipelineDescriptor:options:unfilteredOptions:airScript:function:functionType:compiledNextStageVariant:keySize:functionDriverData:functionDriverSize:  : ^v96@0:8@16Q24Q32r^v40@48Q56@64^Q72^^v80^Q88  imp=0x7ff80d49e1d4
    - getGPUCompilerHashForScript:type:  : {?=[32C]}32@0:8r^v16Q24  imp=0x7ff80d49d407
    - getHashForScript:device:function:functionType:compilerOptions:compilerOptionsSize:compiledNextStageVariant:  : ^v72@0:8r^v16@24@32Q40^*48Q56@64  imp=0x7ff80d49dfcb
    - getProgramObject:destinationArchive:sourceBinaryArchives:variantKey:requiredKeys:failOnMiss:  : ^v60@0:8@16@24@32r^{VariantKey=^v^vQQ@^vQ}40r^{RequiredFunctionKeys=[8@][8@]}48c56  imp=0x7ff80d4a6551
    - getProgramObjectForFunction:variantKey:requiredKeys:sourceBinaryArchives:  : ^v48@0:8@16r^{VariantKey=^v^vQQ@^vQ}24r^{RequiredFunctionKeys=[8@][8@]}32@40  imp=0x7ff80d4a628f
    - hashKeyForLibraryRequest:  : {?=[32C]}24@0:8^{MTLCompileLibraryRequestData=B@I@@}16  imp=0x7ff80d49cec7
    - hashKeyForStatelessCompilationRequest:  : {?=[32C]}24@0:8@16  imp=0x7ff80d49cfaf
    - initWithTargetData:cacheUUID:pluginPath:device:compilerFlags:  : @56@0:8@16^{?=[32C]}24@32@40Q48  imp=0x7ff80d363056
    - initializeFunctionRequestScriptAndFunctionId:script:driverCompilerOptions:compiledNextStageVariant:  : v48@0:8@16r^v24@32@40  imp=0x7ff80d49df15
    - initializeVendorPluginFunctionId:airScript:driverCompilerOptions:compiledNextStageVariant:vendorPlugin:  : B56@0:8@16r^v24@32@40^{?=[32C]}48  imp=0x7ff80d49de3d
    - newComputePipelineStateWithDescriptor:options:reflection:error:completionHandler:  : @56@0:8@16Q24^@32^@40@?48  imp=0x7ff80d36c699
    - newComputePipelineStateWithDescriptorInternal:options:pipelineCache:destinationBinaryArchive:reflection:error:completionHandler:  : @72@0:8@16Q24@32@40^@48^@56@?64  imp=0x7ff80d4b13d7
    - newLinkedFunctionsBitcodeFromRequest:hashKey:  : @32@0:8@16^v24  imp=0x7ff80d49e288
    - newRenderPipelineStateWithDescriptor:options:reflection:error:completionHandler:  : @56@0:8@16Q24^@32^@40@?48  imp=0x7ff80d363590
    - newRenderPipelineStateWithDescriptorInternal:options:reflection:destinationBinaryArchive:error:completionHandler:  : @64@0:8@16Q24^@32@40^@48@?56  imp=0x7ff80d4ad952
    - newRenderPipelineStateWithTileDescriptor:options:reflection:error:completionHandler:  : @56@0:8@16Q24^@32^@40@?48  imp=0x7ff80d4b3173
    - newRenderPipelineStateWithTileDescriptorInternal:options:reflection:destinationBinaryArchive:error:completionHandler:  : @64@0:8@16Q24^@32@40^@48@?56  imp=0x7ff80d4b2db4
    - pipelineStateWithVariant:descriptor:options:computeProgram:kernelDriverCompileTimeData:serializedComputeDataDescriptor:compileTimeStatistics:reflection:error:completionHandler:  : @96@0:8^{VariantEntry=*QQQ{os_unfair_lock_s=I}@@Q@@}16@24Q32^v40@48@56@64^@72^@80@?88  imp=0x7ff80d4b0afd
    - pluginPath  : @16@0:8  imp=0x7ff80d4b319e
    - reflectionWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80d4a504c
    - reflectionWithFunction:options:sync:binaryArchives:completionHandler:  : v52@0:8@16Q24c32@36@?44  imp=0x7ff80d4a5086
    - reflectionWithFunction:options:sync:completionHandler:  : v44@0:8@16Q24c32@?36  imp=0x7ff80d4a5064
    - reflectionWithFunction:options:sync:pipelineLibrary:binaryArchives:completionHandler:  : v60@0:8@16Q24c32@36@44@?52  imp=0x7ff80d4a50c3
    - reflectionWithFunction:options:sync:pipelineLibrary:completionHandler:  : v52@0:8@16Q24c32@36@?44  imp=0x7ff80d4a50a7
    - releaseCompilerOutputBlocks:  : v24@0:8^v16  imp=0x7ff80d49d1be
    - releaseCompilerOutputBlocks:hashMap:  : v32@0:8^v16^v24  imp=0x7ff80d49d233
    - releaseHashMaps:  : v24@0:8^v16  imp=0x7ff80d49d1f0
    - renderPipelineStateWithTileVariant:descriptor:options:tileProgram:kernelDriverCompileTimeData:serializedTileDataDescriptor:compileTimeStatistics:reflection:error:completionHandler:  : @96@0:8^{VariantEntry=*QQQ{os_unfair_lock_s=I}@@Q@@}16@24Q32^v40@48@56@64^@72^@80@?88  imp=0x7ff80d4b26e1
    - requiredKeysForFunction:variantKey:frameworkData:compilerOptions:driverCompilerOptions:airScript:archives:compiledNextStageVariant:  : {RequiredFunctionKeys=[8@][8@]}76@0:8@16r^{VariantKey=^v^vQQ@^vQ}24@32i40@44r^v52@60@68  imp=0x7ff80d4a5f6e
    - statelessBackendCompileRequestInternal:sync:compilerHash:reflectionOnly:completionHandler:  : v48@0:8^{MTLCompilerFunctionRequest=^^?i@QIIIII@@III@@Q@@@@iBIB*^v@Q@@}16c24r^{?=[32C]}28c36@?40  imp=0x7ff80d4a3d64
    - tileVariantEntryWithDescriptor:airDescriptor:options:serializedTileDataDescriptor:asyncCompile:destinationBinaryArchive:tileProgram:kernelDriverCompileTimeData:compileTimeStatistics:  : ^{VariantEntry=*QQQ{os_unfair_lock_s=I}@@Q@@}84@0:8@16@24Q32@40B48@52^^{MTLProgramObject}60^@68@76  imp=0x7ff80d4b1783
    - validateLanguageAndAIRVersionForFunction:completionHandler:  : c32@0:8@16@?24  imp=0x7ff80d49cd30

## MTLComputePassDescriptor : NSObject

- address: 0x7ff843e145e0  ro: 0x7ff8410f5310
- instance size: 8  ivar start: 8  flags: 0x0
  property dispatchType : TQ,D,N
  property sampleBufferAttachments : T@"MTLComputePassSampleBufferAttachmentDescriptorArray",R,D
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d449b5f
  class methods (3):
    - alloc  : @16@0:8  imp=0x7ff80d449aea
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d449af4
    - computePassDescriptor  : @16@0:8  imp=0x7ff80d449b67

## MTLComputePassDescriptorInternal : MTLComputePassDescriptor

- address: 0x7ff843e14608  ro: 0x7ff8410f53f0
- instance size: 32  ivar start: 8  flags: 0x10
  ivar _private : {MTLComputePassDescriptorPrivate="dispatchType"Q"sampleBufferAttachments"@"MTLComputePassSampleBufferAttachmentDescriptorArrayInternal""substreamCount"I"allowCommandEncoderCoalescing"c} @ 8 (size 24)
  property substreamCount : TI,N
  property allowCommandEncoderCoalescing : Tc,N
  instance methods (13):
    - dealloc  : v16@0:8  imp=0x7ff80d449c03
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d449e5c
    - hash  : Q16@0:8  imp=0x7ff80d449c46
    - init  : @16@0:8  imp=0x7ff80d449b9a
    - isEqual:  : c24@0:8@16  imp=0x7ff80d449d01
    - _descriptorPrivate  : r^{MTLComputePassDescriptorPrivate=Q@Ic}16@0:8  imp=0x7ff80d449f24
    - dispatchType  : Q16@0:8  imp=0x7ff80d449f46
    - sampleBufferAttachments  : @16@0:8  imp=0x7ff80d449f34
    - substreamCount  : I16@0:8  imp=0x7ff80d449f68
    - allowCommandEncoderCoalescing  : c16@0:8  imp=0x7ff80d449f8a
    - setAllowCommandEncoderCoalescing:  : v20@0:8c16  imp=0x7ff80d449f9c
    - setDispatchType:  : v24@0:8Q16  imp=0x7ff80d449f57
    - setSubstreamCount:  : v20@0:8I16  imp=0x7ff80d449f79
  class methods (1):
    - computePassDescriptor  : @16@0:8  imp=0x7ff80d449b80

## MTLComputePassSampleBufferAttachmentDescriptor : NSObject

- address: 0x7ff843e144a0  ro: 0x7ff8410f5040
- instance size: 8  ivar start: 8  flags: 0x0
  property sampleBuffer : T@"<MTLCounterSampleBuffer>",&,D,N
  property startOfEncoderSampleIndex : TQ,D,N
  property endOfEncoderSampleIndex : TQ,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d449722
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4496ad
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4496b7

## MTLComputePassSampleBufferAttachmentDescriptorArray : NSObject

- address: 0x7ff843e14540  ro: 0x7ff8410f5188
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (2):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d4499aa
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4499b2
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d449935
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d44993f

## MTLComputePassSampleBufferAttachmentDescriptorArrayInternal : MTLComputePassSampleBufferAttachmentDescriptorArray

- address: 0x7ff843e14568  ro: 0x7ff8410f5240
- instance size: 40  ivar start: 8  flags: 0x10
  ivar _sampleDescriptors : [4@"MTLComputePassSampleBufferAttachmentDescriptorInternal"] @ 8 (size 32)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff80d4499b8
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d449a19
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d449a77
    - _descriptorAtIndex:  : @24@0:8Q16  imp=0x7ff80d449ad9

## MTLComputePassSampleBufferAttachmentDescriptorInternal : MTLComputePassSampleBufferAttachmentDescriptor

- address: 0x7ff843e144c8  ro: 0x7ff8410f50f8
- instance size: 32  ivar start: 8  flags: 0x10
  ivar _private : {MTLComputePassSampleBufferAttachmentDescriptorPrivate="sampleBuffer"@"<MTLCounterSampleBuffer>""startOfEncoderSampleIndex"Q"endOfEncoderSampleIndex"Q} @ 8 (size 24)
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ff80d44976a
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d449853
    - hash  : Q16@0:8  imp=0x7ff80d44991c
    - init  : @16@0:8  imp=0x7ff80d44972a
    - isEqual:  : c24@0:8@16  imp=0x7ff80d44989e
    - _descriptorPrivate  : r^{MTLComputePassSampleBufferAttachmentDescriptorPrivate=@QQ}16@0:8  imp=0x7ff80d4497ac
    - endOfEncoderSampleIndex  : Q16@0:8  imp=0x7ff80d449841
    - sampleBuffer  : @16@0:8  imp=0x7ff80d4497fa
    - setSampleBuffer:  : v24@0:8@16  imp=0x7ff80d4497bc
    - startOfEncoderSampleIndex  : Q16@0:8  imp=0x7ff80d44981d
    - setEndOfEncoderSampleIndex:  : v24@0:8Q16  imp=0x7ff80d44982f
    - setStartOfEncoderSampleIndex:  : v24@0:8Q16  imp=0x7ff80d44980b

## MTLComputePipelineDescriptor : NSObject

- address: 0x7ff843e11048  ro: 0x7ff841106aa0
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _insertLibraries : @"NSArray" @ 8 (size 8)
  property forceResourceIndex : Tc,D,N
  property resourceIndex : TQ,D,N
  property label : T@"NSString",C,D,N
  property computeFunction : T@"<MTLFunction>",&,D,N
  property threadGroupSizeIsMultipleOfThreadExecutionWidth : Tc,D,N
  property maxTotalThreadsPerThreadgroup : TQ,D,N
  property stageInputDescriptor : T@"MTLStageInputOutputDescriptor",C,D,N
  property buffers : T@"MTLPipelineBufferDescriptorArray",R,D
  property supportIndirectCommandBuffers : Tc,D,N
  property insertLibraries : T@"NSArray",C,N,V_insertLibraries
  property preloadedLibraries : T@"NSArray",C,D,N
  property binaryArchives : T@"NSArray",C,D,N
  property linkedFunctions : T@"MTLLinkedFunctions",C,D,N
  property supportAddingBinaryFunctions : Tc,D,N
  property maxCallStackDepth : TQ,D,N
  property shaderValidation : Tq,D,N
  instance methods (4):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4cb993
    - reset  : v16@0:8  imp=0x7ff80d4cb98d
    - insertLibraries  : @16@0:8  imp=0x7ff80d4cb99b
    - setInsertLibraries:  : v24@0:8@16  imp=0x7ff80d4cb9a5
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d36c514
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d36c51e

## MTLComputePipelineDescriptorInternal : MTLComputePipelineDescriptor

- address: 0x7ff843e10710  ro: 0x7ff841107098
- instance size: 216  ivar start: 16  flags: 0x10
  ivar _private : {MTLComputePipelineDescriptorPrivate="label"@"NSString""computeFunction"@"<MTLFunction>""threadGroupSizeIsMultipleOfThreadExecutionWidth"c"maxTotalThreadsPerThreadgroup"S"stageInputDescriptor"@"MTLStageInputOutputDescriptor""driverCompilerOptions"@"NSDictionary""gpuCompilerSPIOptions"@"NSDictionary""buffers"@"MTLPipelineBufferDescriptorArrayInternal""binaryArchives"@"NSArray"""(?="preloadedLibraries"@"NSArray""insertLibraries"@"NSArray")"pipelineLibrary"@"<MTLPipelineLibrary>""supportIndirectCommandBuffers"c"shaderValidation"q"shaderValidationState"q"textureWriteRoundingMode"q"forceResourceIndex"c"resourceIndex"Q"pluginData"@"NSDictionary""needsCustomBorderColorSamplers"c"openGLMode"b1"openCLMode"b1"internalPipeline"b1"reserved"b29"functionPointers"@"NSArray""linkedFunctions"@"MTLLinkedFunctions""maxStackCallDepth"Q"supportAddingBinaryFunctions"c"compilerTimeoutInSeconds"Q"profileControl"@"MTLProfileControl""maxAccelerationStructureTraversalDepth"Q} @ 16 (size 200)
  instance methods (80):
    - dealloc  : v16@0:8  imp=0x7ff80d36cd4e
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4cb9b4
    - description  : @16@0:8  imp=0x7ff80d4cc568
    - hash  : Q16@0:8  imp=0x7ff80d4cceef
    - init  : @16@0:8  imp=0x7ff80d36c58a
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4cd113
    - computeFunction  : @16@0:8  imp=0x7ff80d36c7c1
    - linkedFunctions  : @16@0:8  imp=0x7ff80d4cc922
    - pipelineLibrary  : @16@0:8  imp=0x7ff80d36c728
    - _descriptorPrivate  : r^{MTLComputePipelineDescriptorPrivate=@@cS@@@@@(?=@@)@cqqqcQ@cb1b1b1b29@@QcQ@Q}16@0:8  imp=0x7ff80d36cb54
    - binaryArchives  : @16@0:8  imp=0x7ff80d4cca4a
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4cbc40
    - functionPointers  : @16@0:8  imp=0x7ff80d4cc8c0
    - gpuCompilerSPIOptions  : @16@0:8  imp=0x7ff80d4cc8ae
    - label  : @16@0:8  imp=0x7ff80d36cd3d
    - maxAccelerationStructureTraversalDepth  : Q16@0:8  imp=0x7ff80d4cca20
    - maxCallStackDepth  : Q16@0:8  imp=0x7ff80d4cc9f6
    - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff80d4ccc06
    - newSerializedComputeDataWithFlags:options:  : @32@0:8Q16Q24  imp=0x7ff80d36c7d4
    - openGLModeEnabled  : c16@0:8  imp=0x7ff80d4ccd12
    - pluginData  : @16@0:8  imp=0x7ff80d4cce94
    - preloadedLibraries  : @16@0:8  imp=0x7ff80d4ccac7
    - reset  : v16@0:8  imp=0x7ff80d4cc57c
    - resourceIndex  : Q16@0:8  imp=0x7ff80d4cccee
    - setBinaryArchives:  : v24@0:8@16  imp=0x7ff80d4cca5c
    - setComputeFunction:  : v24@0:8@16  imp=0x7ff80d36c627
    - setForceResourceIndex:  : v20@0:8c16  imp=0x7ff80d4cccdd
    - setFunctionPointers:  : v24@0:8@16  imp=0x7ff80d4cc8d5
    - setGpuCompilerSPIOptions:  : v24@0:8@16  imp=0x7ff80d4cc867
    - setLabel:  : v24@0:8@16  imp=0x7ff80d4cc670
    - setLinkedFunctions:  : v24@0:8@16  imp=0x7ff80d4cc959
    - setPipelineLibrary:  : v24@0:8@16  imp=0x7ff80d4ccb74
    - setPluginData:  : v24@0:8@16  imp=0x7ff80d4ccea9
    - setPreloadedLibraries:  : v24@0:8@16  imp=0x7ff80d4ccad9
    - setResourceIndex:  : v24@0:8Q16  imp=0x7ff80d4ccd00
    - setSupportIndirectCommandBuffers:  : v20@0:8c16  imp=0x7ff80d4ccc18
    - shaderValidation  : q16@0:8  imp=0x7ff80d4ccc4d
    - shaderValidationState  : q16@0:8  imp=0x7ff80d4ccc71
    - stageInputDescriptor  : @16@0:8  imp=0x7ff80d4cc7dd
    - supportAddingBinaryFunctions  : c16@0:8  imp=0x7ff80d4cc9cd
    - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d4ccc29
    - textureWriteRoundingMode  : q16@0:8  imp=0x7ff80d4ccc95
    - threadGroupSizeIsMultipleOfThreadExecutionWidth  : c16@0:8  imp=0x7ff80d4ccbc5
    - buffers  : @16@0:8  imp=0x7ff80d4cce82
    - insertLibraries  : @16@0:8  imp=0x7ff80d4ccb20
    - binaryLibraries  : @16@0:8  imp=0x7ff80d4ccaa3
    - compilerTimeoutInSeconds  : Q16@0:8  imp=0x7ff80d4ccdf6
    - driverCompilerOptions  : @16@0:8  imp=0x7ff80d4cc855
    - dynamicLibraries  : @16@0:8  imp=0x7ff80d4ccb50
    - forceResourceIndex  : c16@0:8  imp=0x7ff80d4ccccb
    - internalPipeline  : c16@0:8  imp=0x7ff80d4ccd8c
    - needsCustomBorderColorSamplers  : c16@0:8  imp=0x7ff80d4ccdcd
    - newPipelineScript  : @16@0:8  imp=0x7ff80d4cd687
    - newSerializedComputeData  : @16@0:8  imp=0x7ff80d372ade
    - openCLModeEnabled  : c16@0:8  imp=0x7ff80d4ccd4d
    - profileControl  : @16@0:8  imp=0x7ff80d4cce20
    - setBinaryLibraries:  : v24@0:8@16  imp=0x7ff80d4ccab5
    - setCompilerTimeoutInSeconds:  : v24@0:8Q16  imp=0x7ff80d4cce0b
    - setComputeFunction:withType:  : v32@0:8@16Q24  imp=0x7ff80d4cc6e4
    - setDriverCompilerOptions:  : v24@0:8@16  imp=0x7ff80d4cc80e
    - setDynamicLibraries:  : v24@0:8@16  imp=0x7ff80d4ccb62
    - setInsertLibraries:  : v24@0:8@16  imp=0x7ff80d4ccb32
    - setInternalPipeline:  : v20@0:8c16  imp=0x7ff80d4ccda7
    - setMaxAccelerationStructureTraversalDepth:  : v24@0:8Q16  imp=0x7ff80d4cca35
    - setMaxCallStackDepth:  : v24@0:8Q16  imp=0x7ff80d4cca0b
    - setMaxTotalThreadsPerThreadgroup:  : v24@0:8Q16  imp=0x7ff80d4ccbd7
    - setNeedsCustomBorderColorSamplers:  : v20@0:8c16  imp=0x7ff80d4ccde2
    - setOpenCLModeEnabled:  : v20@0:8c16  imp=0x7ff80d4ccd67
    - setOpenGLModeEnabled:  : v20@0:8c16  imp=0x7ff80d4ccd2a
    - setProfileControl:  : v24@0:8@16  imp=0x7ff80d4cce35
    - setShaderValidation:  : v24@0:8q16  imp=0x7ff80d4ccc3b
    - setShaderValidationState:  : v24@0:8q16  imp=0x7ff80d4ccc5f
    - setStageInputDescriptor:  : v24@0:8@16  imp=0x7ff80d4cc76f
    - setSupportAddingBinaryFunctions:  : v20@0:8c16  imp=0x7ff80d4cc9e2
    - setTextureWriteFPRoundingMode:  : v24@0:8q16  imp=0x7ff80d4ccca7
    - setTextureWriteRoundingMode:  : v24@0:8q16  imp=0x7ff80d4ccc83
    - setThreadGroupSizeIsMultipleOfThreadExecutionWidth:  : v20@0:8c16  imp=0x7ff80d4ccbb4
    - textureWriteFPRoundingMode  : q16@0:8  imp=0x7ff80d4cccb9
    - validateWithDevice:  : v24@0:8@16  imp=0x7ff80d36c73a
    - validateWithDevice:error:  : c32@0:8@16^@24  imp=0x7ff80d4cd42c

## MTLComputePipelineReflection : NSObject

- address: 0x7ff843e11070  ro: 0x7ff8411066c8
- instance size: 8  ivar start: 8  flags: 0x0
  property bindings : T@"NSArray",R,D
  property arguments : T@"NSArray",R,D
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4cac78
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4cac82

## MTLComputePipelineReflectionInternal : MTLComputePipelineReflection

- address: 0x7ff843e106c0  ro: 0x7ff8411068a0
- instance size: 88  ivar start: 8  flags: 0x10
  ivar _arguments : @"NSArray" @ 8 (size 8)
  ivar _builtInArguments : @"NSArray" @ 16 (size 8)
  ivar _performanceStatistics : @"NSDictionary" @ 24 (size 8)
  ivar _flags : {?="kernelRegisterSpill"b1"threadgroupBarrier"b1"deviceMemoryAtomics"b1"threadgroupMemoryAtomics"b1"kernelThreadInvariantRegisterSpill"b1"reserved"b59} @ 32 (size 8)
  ivar _traceBufferIndex : I @ 40 (size 4)
  ivar _pluginReturnData : @"NSData" @ 48 (size 8)
  ivar _constantSamplerUniqueIdentifiers : @"NSArray" @ 56 (size 8)
  ivar _constantSamplerDescriptors : @"NSArray" @ 64 (size 8)
  ivar _computeResourceBindingIndexRemappingTable : @"NSDictionary" @ 72 (size 8)
  ivar _bindings : @"NSArray" @ 80 (size 8)
  instance methods (21):
    - dealloc  : v16@0:8  imp=0x7ff80d4cb35f
    - description  : @16@0:8  imp=0x7ff80d4cb978
    - arguments  : @16@0:8  imp=0x7ff80d4cb5bf
    - bindings  : @16@0:8  imp=0x7ff80d4cb5d0
    - builtInArguments  : @16@0:8  imp=0x7ff80d4cb5ed
    - constantSamplerDescriptors  : @16@0:8  imp=0x7ff80d4cb498
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4cb5fe
    - initWithSerializedData:dynamicLibraries:serializedStageInputDescriptor:device:options:flags:  : @64@0:8@16@24@32@40Q48{?=b1b1b1b1b1b59}56  imp=0x7ff80d4caced
    - initWithSerializedData:serializedStageInputDescriptor:device:options:flags:  : @56@0:8@16@24@32Q40{?=b1b1b1b1b1b59}48  imp=0x7ff80d4cb311
    - performanceStatistics  : @16@0:8  imp=0x7ff80d4cb40b
    - setPerformanceStatistics:  : v24@0:8@16  imp=0x7ff80d4cb41c
    - usageFlags  : {?=b1b1b1b1b1b59}16@0:8  imp=0x7ff80d4cb455
    - computeResourceBindingIndexRemappingTable  : @16@0:8  imp=0x7ff80d4cb570
    - constantSamplerUniqueIdentifiers  : @16@0:8  imp=0x7ff80d4cb487
    - initWithSerializedData:device:options:flags:  : @48@0:8@16@24Q32{?=b1b1b1b1b1b59}40  imp=0x7ff80d4cb337
    - pluginReturnData  : @16@0:8  imp=0x7ff80d4cb476
    - setComputeResourceBindingIndexRemappingTable:  : v24@0:8@16  imp=0x7ff80d4cb581
    - setConstantSamplerDescriptorsFromBitmasks:count:  : v32@0:8^Q16Q24  imp=0x7ff80d4cb4e7
    - setConstantSamplerDescriptorsFromBitmasks:stride:count:  : v36@0:8^Q16I24Q28  imp=0x7ff80d4cb524
    - setConstantSamplerUniqueIdentifiers:  : v24@0:8@16  imp=0x7ff80d4cb4a9
    - traceBufferIndex  : I16@0:8  imp=0x7ff80d4cb466

## MTLConstantRelocation : NSObject

- address: 0x7ff843e15350  ro: 0x7ff841102fb8
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _symbolName : @"NSString" @ 8 (size 8)
  ivar _data : @"NSObject<OS_dispatch_data>" @ 16 (size 8)
  property data : T@"NSObject<OS_dispatch_data>",R,N,V_data
  property symbolName : T@"NSString",R,N,V_symbolName
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ff80d48863a
    - data  : @16@0:8  imp=0x7ff80d48868e
    - initWithSymbolName:bytes:length:  : @40@0:8@16^v24Q32  imp=0x7ff80d4885c9
    - symbolName  : @16@0:8  imp=0x7ff80d488684
    - initWithSymbolName:data:  : @32@0:8@16@24  imp=0x7ff80d488560

## MTLCounterInternal : NSObject

- address: 0x7ff843e14680  ro: 0x7ff8410f5ce8
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _name : @"NSString" @ 8 (size 8)
  ivar _description : @"NSString" @ 16 (size 8)
  property name : T@"NSString",R,C,V_name
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (6):
    - dealloc  : v16@0:8  imp=0x7ff80d44dd2a
    - description  : @16@0:8  imp=0x7ff80d44dd74
    - hash  : Q16@0:8  imp=0x7ff80d44dd92
    - isEqual:  : c24@0:8@16  imp=0x7ff80d44de10
    - name  : @16@0:8  imp=0x7ff80d44dee8
    - initWithName:description:  : @32@0:8@16@24  imp=0x7ff80d44dcc6

## MTLCounterSampleBufferDescriptor : NSObject

- address: 0x7ff843e14720  ro: 0x7ff8410f5fc8
- instance size: 8  ivar start: 8  flags: 0x0
  property counterSet : T@"<MTLCounterSet>",&,D
  property label : T@"NSString",C,D
  property storageMode : TQ,D
  property sampleCount : TQ,D
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d44e514
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d44e49f
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d44e4a9

## MTLCounterSampleBufferDescriptorInternal : MTLCounterSampleBufferDescriptor

- address: 0x7ff843e14748  ro: 0x7ff8410f60f8
- instance size: 40  ivar start: 8  flags: 0x0
  ivar _counterSet : @"<MTLCounterSet>" @ 8 (size 8)
  ivar _storageMode : Q @ 16 (size 8)
  ivar _label : @"NSString" @ 24 (size 8)
  ivar _sampleCount : Q @ 32 (size 8)
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ff80d44e52c
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d44e584
    - hash  : Q16@0:8  imp=0x7ff80d44e75b
    - isEqual:  : c24@0:8@16  imp=0x7ff80d44e627
    - setSampleCount:  : v24@0:8Q16  imp=0x7ff80d44e886
    - label  : @16@0:8  imp=0x7ff80d44e84e
    - sampleCount  : Q16@0:8  imp=0x7ff80d44e875
    - setLabel:  : v24@0:8@16  imp=0x7ff80d44e864
    - storageMode  : Q16@0:8  imp=0x7ff80d44e82c
    - setStorageMode:  : v24@0:8Q16  imp=0x7ff80d44e83d
    - counterSet  : @16@0:8  imp=0x7ff80d44e805
    - setCounterSet:  : v24@0:8@16  imp=0x7ff80d44e81b

## MTLCounterSetInternal : NSObject

- address: 0x7ff843e146d0  ro: 0x7ff8410f5eb0
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _name : @"NSString" @ 8 (size 8)
  ivar _description : @"NSString" @ 16 (size 8)
  ivar _counters : @"NSArray" @ 24 (size 8)
  property name : T@"NSString",R,C,V_name
  property counters : T@"NSArray",R,C,V_counters
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ff80d44df7e
    - description  : @16@0:8  imp=0x7ff80d44dfcf
    - hash  : Q16@0:8  imp=0x7ff80d44dfed
    - isEqual:  : c24@0:8@16  imp=0x7ff80d44e30d
    - name  : @16@0:8  imp=0x7ff80d44e477
    - counters  : @16@0:8  imp=0x7ff80d44e48b
    - initWithName:description:counters:  : @40@0:8@16@24@32  imp=0x7ff80d44defc

## MTLDebugInstrumentationData : NSObject

- address: 0x7ff843e14220  ro: 0x7ff8410f3368
- instance size: 120  ivar start: 8  flags: 0x4
  ivar _dataMap : @"NSObject<OS_dispatch_data>" @ 8 (size 8)
  ivar _data : r^v @ 16 (size 8)
  ivar _strings : {vector<const __CFString *, std::allocator<const __CFString *>>="__begin_"^^{__CFString}"__end_"^^{__CFString}"__end_cap_"{__compressed_pair<const __CFString **, std::allocator<const __CFString *>>="__value_"^^{__CFString}}} @ 24 (size 24)
  ivar _debugLocations : {vector<MTLDebugLocation *, std::allocator<MTLDebugLocation *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<MTLDebugLocation **, std::allocator<MTLDebugLocation *>>="__value_"^@}} @ 48 (size 24)
  ivar _debugSubPrograms : {vector<MTLDebugSubProgram *, std::allocator<MTLDebugSubProgram *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<MTLDebugSubProgram **, std::allocator<MTLDebugSubProgram *>>="__value_"^@}} @ 72 (size 24)
  ivar _globalConstantsData : @"NSData" @ 96 (size 8)
  ivar _userReflectionData : @"NSObject<OS_dispatch_data>" @ 104 (size 8)
  ivar _linkedDynamicLibraries : @"NSArray" @ 112 (size 8)
  property hasGlobalConstantsInstrumentationFailures : Tc,R,N
  property hasArgumentBufferInstrumentationFailures : Tc,R,N
  property hasArgumentLimitsInstrumentationFailures : Tc,R,N
  property threadgroupArgumentOffset : TI,R,N
  property activeThreadgroupMask : TI,R,N
  property bufferAccessMask : TQ,R,N
  instance methods (18):
    - dealloc  : v16@0:8  imp=0x7ff80d43b26c
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d43b352
    - initWithData:  : @24@0:8@16  imp=0x7ff80d43aea0
    - .cxx_construct  : @16@0:8  imp=0x7ff80d43b39e
    - activeThreadgroupMask  : I16@0:8  imp=0x7ff80d43b251
    - bufferAccessMask  : Q16@0:8  imp=0x7ff80d43b25e
    - debugLocationForID:  : @20@0:8I16  imp=0x7ff80d43b186
    - globalConstantsData  : @16@0:8  imp=0x7ff80d43b1cc
    - hasArgumentBufferInstrumentationFailures  : c16@0:8  imp=0x7ff80d43b21f
    - hasArgumentLimitsInstrumentationFailures  : c16@0:8  imp=0x7ff80d43b233
    - hasGlobalConstantsInstrumentationFailures  : c16@0:8  imp=0x7ff80d43b20c
    - linkedDynamicLibraries  : @16@0:8  imp=0x7ff80d43b1e0
    - releaseLinkedDynamicLibraries  : v16@0:8  imp=0x7ff80d43b1ea
    - stringForID:  : @20@0:8I16  imp=0x7ff80d43b163
    - threadgroupArgumentOffset  : I16@0:8  imp=0x7ff80d43b244
    - userReflectionData  : @16@0:8  imp=0x7ff80d43b1d6
    - debugSubProgramForID:  : @20@0:8I16  imp=0x7ff80d43b1a9
    - initWithData:linkedDynamicLibraries:  : @32@0:8@16@24  imp=0x7ff80d43aeb4

## MTLDebugLocation : NSObject

- address: 0x7ff843e14180  ro: 0x7ff8410f3058
- instance size: 24  ivar start: 8  flags: 0x10
  ivar _data : @"MTLDebugInstrumentationData" @ 8 (size 8)
  ivar _debugLoc : ^{DebugLocation=IIII} @ 16 (size 8)
  property scope : T@"MTLDebugSubProgram",R,N
  property line : TI,R,N
  property column : TI,R,N
  property inlinedAt : T@"MTLDebugLocation",R,N
  instance methods (10):
    - release  : Vv16@0:8  imp=0x7ff80d43adb2
    - dealloc  : v16@0:8  imp=0x7ff80d43ade7
    - description  : @16@0:8  imp=0x7ff80d43ad95
    - retain  : @16@0:8  imp=0x7ff80d43ada9
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d43ab46
    - inlinedAt  : @16@0:8  imp=0x7ff80d43ab20
    - scope  : @16@0:8  imp=0x7ff80d43aae7
    - column  : I16@0:8  imp=0x7ff80d43ab13
    - line  : I16@0:8  imp=0x7ff80d43ab06
    - releaseInternal  : Vv16@0:8  imp=0x7ff80d43adb8

## MTLDebugSubProgram : NSObject

- address: 0x7ff843e141d0  ro: 0x7ff8410f3168
- instance size: 24  ivar start: 8  flags: 0x10
  ivar _data : @"MTLDebugInstrumentationData" @ 8 (size 8)
  ivar _debugSubProgram : ^{DebugSubProgram=III} @ 16 (size 8)
  property filename : T@"NSString",R,N
  property name : T@"NSString",R,N
  property line : TI,R,N
  instance methods (6):
    - release  : Vv16@0:8  imp=0x7ff80d43ae6b
    - name  : @16@0:8  imp=0x7ff80d43ae35
    - retain  : @16@0:8  imp=0x7ff80d43ae62
    - filename  : @16@0:8  imp=0x7ff80d43ae16
    - line  : I16@0:8  imp=0x7ff80d43ae55
    - releaseInternal  : Vv16@0:8  imp=0x7ff80d43ae71

## MTLDepthStencilDescriptor : NSObject

- address: 0x7ff843e11098  ro: 0x7ff84110f5b0
- instance size: 8  ivar start: 8  flags: 0x0
  property depthStencilPrivate : Tr^{MTLDepthStencilDescriptorPrivate=@@Qc@},R,D
  property depthCompareFunction : TQ,D,N
  property depthWriteEnabled : Tc,D,N,GisDepthWriteEnabled
  property frontFaceStencil : T@"MTLStencilDescriptor",C,D,N
  property backFaceStencil : T@"MTLStencilDescriptor",C,D,N
  property label : T@"NSString",C,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ed17f
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d3669a6
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3669b0

## MTLDepthStencilDescriptorInternal : MTLDepthStencilDescriptor

- address: 0x7ff843e10bc0  ro: 0x7ff84110f680
- instance size: 48  ivar start: 8  flags: 0x10
  ivar _private : {MTLDepthStencilDescriptorPrivate="frontFaceStencil"@"MTLStencilDescriptorInternal""backFaceStencil"@"MTLStencilDescriptorInternal""depthCompareFunction"Q"depthWriteEnabled"c"label"@"NSString"} @ 8 (size 40)
  property depthStencilPrivate : Tr^{MTLDepthStencilDescriptorPrivate=@@Qc@},R
  instance methods (18):
    - dealloc  : v16@0:8  imp=0x7ff80d36718e
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ed348
    - description  : @16@0:8  imp=0x7ff80d4ed6e7
    - hash  : Q16@0:8  imp=0x7ff80d4ed187
    - init  : @16@0:8  imp=0x7ff80d366a1b
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4ed212
    - backFaceStencil  : @16@0:8  imp=0x7ff80d36715d
    - depthCompareFunction  : Q16@0:8  imp=0x7ff80d3670b3
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4ed41b
    - frontFaceStencil  : @16@0:8  imp=0x7ff80d3670c5
    - isDepthWriteEnabled  : c16@0:8  imp=0x7ff80d3670a1
    - label  : @16@0:8  imp=0x7ff80d36708f
    - setDepthCompareFunction:  : v24@0:8Q16  imp=0x7ff80d366a6d
    - setDepthWriteEnabled:  : v20@0:8c16  imp=0x7ff80d366aa5
    - setLabel:  : v24@0:8@16  imp=0x7ff80d4ed6fb
    - depthStencilPrivate  : r^{MTLDepthStencilDescriptorPrivate=@@Qc@}16@0:8  imp=0x7ff80d4ed40b
    - setBackFaceStencil:  : v24@0:8@16  imp=0x7ff80d366ccd
    - setFrontFaceStencil:  : v24@0:8@16  imp=0x7ff80d366bf1

## MTLDeviceFeatureQueries : NSObject

- address: 0x7ff843e16728  ro: 0x7ff841118650
- instance size: 215  ivar start: 8  flags: 0x10
  ivar _familySupportsBufferlessClientStorageTexture : c @ 8 (size 1)
  ivar _familySupportsComputeMemoryBarrier : c @ 9 (size 1)
  ivar _familySupportsRenderMemoryBarrier : c @ 10 (size 1)
  ivar _familySupportsPartialRenderMemoryBarrier : c @ 11 (size 1)
  ivar _familySupportsArgumentBuffersTier2 : c @ 12 (size 1)
  ivar _familySupportsReadWriteTextureArgumentsTier2 : c @ 13 (size 1)
  ivar _familySupportsStreamingCodecSignaling : c @ 14 (size 1)
  ivar _familySupportsProgrammableSamplePositions : c @ 15 (size 1)
  ivar _familySupportsLargeFramebufferConfigs : c @ 16 (size 1)
  ivar _familySupportsCustomBorderColor : c @ 17 (size 1)
  ivar _familySupportsSamplerAddressModeClampToHalfBorder : c @ 18 (size 1)
  ivar _familySupportsBCTextureCompression : c @ 19 (size 1)
  ivar _familySupports3DBCTextures : c @ 20 (size 1)
  ivar _familySupportsRGBA10A2Gamma : c @ 21 (size 1)
  ivar _familySupportsBGR10A2 : c @ 22 (size 1)
  ivar _familySupportsPrimitiveRestartOverride : c @ 23 (size 1)
  ivar _familySupportsGlobalVariableRelocation : c @ 24 (size 1)
  ivar _familySupportsGlobalVariableRelocationRender : c @ 25 (size 1)
  ivar _familySupportsGlobalVariableRelocationCompute : c @ 26 (size 1)
  ivar _familySupportsTLS : c @ 27 (size 1)
  ivar _familySupportsGlobalVariableBindings : c @ 28 (size 1)
  ivar _familySupportsGlobalVariableBindingInDylibs : c @ 29 (size 1)
  ivar _familySupports32bpcMSAATextures : c @ 30 (size 1)
  ivar _familySupports32BitMSAA : c @ 31 (size 1)
  ivar _familySupports32BitFloatFiltering : c @ 32 (size 1)
  ivar _familySupportsQueryTextureLOD : c @ 33 (size 1)
  ivar _familySupportsVertexAmplification : c @ 34 (size 1)
  ivar _familySupportsSamplerReductionMode : c @ 35 (size 1)
  ivar _familySupportsPlacementHeaps : c @ 36 (size 1)
  ivar _familySupportsOpenCLTextureWriteSwizzles : c @ 37 (size 1)
  ivar _familySupportsPullModelInterpolation : c @ 38 (size 1)
  ivar _familySupportsInt64 : c @ 39 (size 1)
  ivar _familySupportsFixedLinePointFillDepthGradient : c @ 40 (size 1)
  ivar _familySupportsLateEvalEvent : c @ 41 (size 1)
  ivar _familySupportsNonZeroTextureWriteLOD : c @ 42 (size 1)
  ivar _familySupportsSharedTextureHandles : c @ 43 (size 1)
  ivar _familySupportsBufferPrefetchStatistics : c @ 44 (size 1)
  ivar _familySupportsLimitedYUVFormats : c @ 45 (size 1)
  ivar _familySupportsNonPrivateDepthStencilTextures : c @ 46 (size 1)
  ivar _familySupportsNonPrivateMSAATextures : c @ 47 (size 1)
  ivar _familySupportsSharedStorageHeapResources : c @ 48 (size 1)
  ivar _familySupportsSharedStorageTextures : c @ 49 (size 1)
  ivar _familySupportsLinearTextureFromSharedBuffer : c @ 50 (size 1)
  ivar _familySupportsPipelineLibraries : c @ 51 (size 1)
  ivar _familySupportsFragmentOnlyEncoders : c @ 52 (size 1)
  ivar _familySupportsBufferWithIOSurface : c @ 53 (size 1)
  ivar _familySupportsProgrammableBlending : c @ 54 (size 1)
  ivar _familySupportsRenderToLinearTextures : c @ 55 (size 1)
  ivar _familySupportsMemorylessRenderTargets : c @ 56 (size 1)
  ivar _familySupportsFastMathInfNaNPropagation : c @ 57 (size 1)
  ivar _familySupportsInvariantVertexPosition : c @ 58 (size 1)
  ivar _familySupportsShaderLODAverage : c @ 59 (size 1)
  ivar _familySupportsRelaxedTextureViewRequirements : c @ 60 (size 1)
  ivar _familySupportsSeparateDepthStencil : c @ 61 (size 1)
  ivar _familySupportsGPUStatistics : c @ 62 (size 1)
  ivar _familySupportsCompressedTextureViewSPI : c @ 63 (size 1)
  ivar _familySupportsRenderTargetTextureRotation : c @ 64 (size 1)
  ivar _familySupportsDynamicControlPointCount : c @ 65 (size 1)
  ivar _familySupportsIABHashForTools : c @ 66 (size 1)
  ivar _familySupportsBinaryArchives : c @ 67 (size 1)
  ivar _familySupportsBinaryLibraries : c @ 68 (size 1)
  ivar _familySupportsDeadlineProfile : c @ 69 (size 1)
  ivar _familySupportsFillTexture : c @ 70 (size 1)
  ivar _familySupportsSetThreadgroupPackingDisabled : c @ 71 (size 1)
  ivar _familySupportsASTCTextureCompression : c @ 72 (size 1)
  ivar _familySupportsExtendedYUVFormats : c @ 73 (size 1)
  ivar _familySupportsPublicXR10Formats : c @ 74 (size 1)
  ivar _familySupportsSRGBwrites : c @ 75 (size 1)
  ivar _familySupportsDepthClipMode : c @ 76 (size 1)
  ivar _familySupportsResourceHeaps : c @ 77 (size 1)
  ivar _familySupportsArgumentBuffers : c @ 78 (size 1)
  ivar _familySupportsPacked32TextureBufferWrites : c @ 79 (size 1)
  ivar _familySupports3DASTCTextures : c @ 80 (size 1)
  ivar _familySupportsExtendedXR10Formats : c @ 81 (size 1)
  ivar _familySupportsFragmentBufferWrites : c @ 82 (size 1)
  ivar _familySupportsCountingOcclusionQuery : c @ 83 (size 1)
  ivar _familySupportsBaseVertexInstanceDrawing : c @ 84 (size 1)
  ivar _familySupportsIndirectDrawAndDispatch : c @ 85 (size 1)
  ivar _familySupportsTessellation : c @ 86 (size 1)
  ivar _familySupportsReadWriteBufferArguments : c @ 87 (size 1)
  ivar _familySupportsArrayOfTextures : c @ 88 (size 1)
  ivar _familySupportsArrayOfSamplers : c @ 89 (size 1)
  ivar _familySupportsCombinedMSAAStoreAndResolveAction : c @ 90 (size 1)
  ivar _familySupportsMutableTier1ArgumentBuffers : c @ 91 (size 1)
  ivar _familySupportsSamplerCompareFunction : c @ 92 (size 1)
  ivar _familySupportsMSAADepthResolve : c @ 93 (size 1)
  ivar _familySupportsMSAAStencilResolve : c @ 94 (size 1)
  ivar _familySupportsMSAADepthResolveFilter : c @ 95 (size 1)
  ivar _familySupportsGFXIndirectCommandBuffers : c @ 96 (size 1)
  ivar _familySupportsCMPIndirectCommandBuffers : c @ 97 (size 1)
  ivar _familySupportsIndirectStageInRegion : c @ 98 (size 1)
  ivar _familySupportsIndirectTextures : c @ 99 (size 1)
  ivar _familySupportsNorm16BCubicFiltering : c @ 100 (size 1)
  ivar _familySupportsTextureOutOfBoundsReads : c @ 101 (size 1)
  ivar _familySupportsTextureSwizzle : c @ 102 (size 1)
  ivar _familySupportsAlphaYUVFormats : c @ 103 (size 1)
  ivar _familySupportsMemoryOrderAtomics : c @ 104 (size 1)
  ivar _familySupportsQuadGroup : c @ 105 (size 1)
  ivar _familySupportsRenderTextureWrites : c @ 106 (size 1)
  ivar _familySupportsImageBlocks : c @ 107 (size 1)
  ivar _familySupportsTileShaders : c @ 108 (size 1)
  ivar _familySupportsImageBlockSampleCoverageControl : c @ 109 (size 1)
  ivar _familySupportsNativeHardwareFP16 : c @ 110 (size 1)
  ivar _familySupportsPostDepthCoverage : c @ 111 (size 1)
  ivar _familySupportsMipLevelsSmallerThanBlockSize : c @ 112 (size 1)
  ivar _familySupportsNonUniformThreadgroupSize : c @ 113 (size 1)
  ivar _familySupportsReadWriteTextureArguments : c @ 114 (size 1)
  ivar _familySupportsReadWriteTextureCubeArguments : c @ 115 (size 1)
  ivar _familySupportsTextureCubeArray : c @ 116 (size 1)
  ivar _familySupportsQuadShufflesAndBroadcast : c @ 117 (size 1)
  ivar _familySupportsConcurrentComputeDispatch : c @ 118 (size 1)
  ivar _familySupportsRenderPassWithoutRenderTarget : c @ 119 (size 1)
  ivar _familySupportsRasterOrderGroups : c @ 120 (size 1)
  ivar _familySupportsRasterOrderGroupsColorAttachment : c @ 121 (size 1)
  ivar _familySupportsDynamicAttributeStride : c @ 122 (size 1)
  ivar _familySupportsLinearTexture2DArray : c @ 123 (size 1)
  ivar _familySupportsNonSquareTileShaders : c @ 124 (size 1)
  ivar _familySupportsSeparateVisibilityAndShadingRate : c @ 125 (size 1)
  ivar _familySupports2DLinearTexArraySPI : c @ 126 (size 1)
  ivar _familySupportsLayeredRendering : c @ 127 (size 1)
  ivar _familySupportsViewportAndScissorArray : c @ 128 (size 1)
  ivar _familySupportsIndirectTessellation : c @ 129 (size 1)
  ivar _familySupportsMSAAStencilResolveFilter : c @ 130 (size 1)
  ivar _familySupportsStencilFeedback : c @ 131 (size 1)
  ivar _familySupportsFP32TessFactors : c @ 132 (size 1)
  ivar _familySupportsUnalignedVertexFetch : c @ 133 (size 1)
  ivar _familySupportsExtendedVertexFormats : c @ 134 (size 1)
  ivar _familySupportsResourceDetachBacking : c @ 135 (size 1)
  ivar _familySupportsBufferWithAddressRanges : c @ 136 (size 1)
  ivar _familySupportsHeapWithAddressRanges : c @ 137 (size 1)
  ivar _familySupportsSIMDGroup : c @ 138 (size 1)
  ivar _familySupportsShaderMinLODClamp : c @ 139 (size 1)
  ivar _familySupportsSIMDShufflesAndBroadcast : c @ 140 (size 1)
  ivar _familySupportsWritableArrayOfTextures : c @ 141 (size 1)
  ivar _familySupportsVariableRateRasterization : c @ 142 (size 1)
  ivar _familySupportsYCBCRFormats : c @ 143 (size 1)
  ivar _familySupportsYCBCRFormatsPQ : c @ 144 (size 1)
  ivar _familySupportsYCBCRFormats12 : c @ 145 (size 1)
  ivar _familySupportsYCBCRFormatsXR : c @ 146 (size 1)
  ivar _familySupportsASTCHDRTextureCompression : c @ 147 (size 1)
  ivar _familySupportsSparseTextures : c @ 148 (size 1)
  ivar _familySupportsSparseHeaps : c @ 149 (size 1)
  ivar _familySupportsIndirectWritableTextures : c @ 150 (size 1)
  ivar _familySupportsFunctionPointers : c @ 151 (size 1)
  ivar _familySupportsDynamicLibraries : c @ 152 (size 1)
  ivar _familySupportsStatefulDynamicLibraries : c @ 153 (size 1)
  ivar _familySupportsRenderDynamicLibraries : c @ 154 (size 1)
  ivar _familySupportsFunctionPointersFromRender : c @ 155 (size 1)
  ivar _familySupportsSharedFunctionTables : c @ 156 (size 1)
  ivar _familySupportsRaytracingFromRender : c @ 157 (size 1)
  ivar _familySupportsPrimitiveMotionBlur : c @ 158 (size 1)
  ivar _familySupportsRayTracingExtendedVertexFormats : c @ 159 (size 1)
  ivar _familySupportsHeapAccelerationStructureAllocation : c @ 160 (size 1)
  ivar _familySupportsRayTracingPerPrimitiveData : c @ 161 (size 1)
  ivar _familySupportsRayTracingTraversalMetrics : c @ 162 (size 1)
  ivar _familySupportsRayTracingBuffersFromTables : c @ 163 (size 1)
  ivar _familySupportsRayTracingAccelerationStructureCPUDeserialization : c @ 164 (size 1)
  ivar _familySupportsRayTracingMultiLevelInstancing : c @ 165 (size 1)
  ivar _familySupportsRayTracingIndirectInstanceAccelerationStructureBuild : c @ 166 (size 1)
  ivar _familySupportsRayTracingGPUTableUpdateBuffers : c @ 167 (size 1)
  ivar _familySupportsRayTracingCurves : c @ 168 (size 1)
  ivar _familySupportsShaderBarycentricCoordinates : c @ 169 (size 1)
  ivar _familySupportsBlackOrWhiteSamplerBorderColors : c @ 170 (size 1)
  ivar _familySupportsMirrorClampToEdgeSamplerMode : c @ 171 (size 1)
  ivar _familySupportsSIMDReduction : c @ 172 (size 1)
  ivar _familySupportsDepthClipModeClampExtended : c @ 173 (size 1)
  ivar _familySupportsTexture2DMultisampleArray : c @ 174 (size 1)
  ivar _familySupportsForceSeamsOnCubemaps : c @ 175 (size 1)
  ivar _familySupportsFloat16BCubicFiltering : c @ 176 (size 1)
  ivar _familySupportsFloat16InfNanFiltering : c @ 177 (size 1)
  ivar _familySupportsRTZRounding : c @ 178 (size 1)
  ivar _familySupportsAnisoSampleFix : c @ 179 (size 1)
  ivar _familySupportsYCBCRPackedFormatsPQ : c @ 180 (size 1)
  ivar _familySupportsYCBCRPackedFormats12 : c @ 181 (size 1)
  ivar _familySupportsYCBCRPackedFormatsXR : c @ 182 (size 1)
  ivar _familySupportsBufferBoundsChecking : c @ 183 (size 1)
  ivar _familySupportsForkJoin : c @ 184 (size 1)
  ivar _familySupportsDevicePartitioning : c @ 185 (size 1)
  ivar _familySupportsComputeCompressedTextureWrite : c @ 186 (size 1)
  ivar _familySupportsSIMDGroupMatrix : c @ 187 (size 1)
  ivar _familySupportsInterchangeTiled : c @ 188 (size 1)
  ivar _familySupportsQuadReduction : c @ 189 (size 1)
  ivar _familySupportsVirtualSubstreams : c @ 190 (size 1)
  ivar _familySupportsSIMDShuffleAndFill : c @ 191 (size 1)
  ivar _familySupportsBfloat16Format : c @ 192 (size 1)
  ivar _familySupportsSparseDepthAttachments : c @ 193 (size 1)
  ivar _familySupportsAtomicUlongVoidMinMax : c @ 194 (size 1)
  ivar _familySupportsLossyCompression : c @ 195 (size 1)
  ivar _familySupportsAtomicFloat : c @ 196 (size 1)
  ivar _familySupportsMeshShaders : c @ 197 (size 1)
  ivar _familySupportsFunctionPointersFromMesh : c @ 198 (size 1)
  ivar _familySupportsMeshShadersInICB : c @ 199 (size 1)
  ivar _familySupportsMeshRenderDynamicLibraries : c @ 200 (size 1)
  ivar _familySupportsBfloat16Buffers : c @ 201 (size 1)
  ivar _familySupportsCommandBufferJump : c @ 202 (size 1)
  ivar _familySupportsColorSpaceConversionMatrixSelection : c @ 203 (size 1)
  ivar _familySupportsPerPlaneCompression : c @ 204 (size 1)
  ivar _familySupportsConditionalLoadStore : c @ 205 (size 1)
  ivar _familySupportsStackOverflowErrorCode : c @ 206 (size 1)
  ivar _familySupportsRayTracingICBs : c @ 207 (size 1)
  ivar _familySupportsPerformanceStateAssertion : c @ 208 (size 1)
  ivar _familySupportsExplicitVisibilityGroups : c @ 209 (size 1)
  ivar _familySupportsRayTracingMatrixLayout : c @ 210 (size 1)
  ivar _familySupportsRayTracingDirectIntersectionResultAccess : c @ 211 (size 1)
  ivar _familySupportsRayTracingPerComponentMotionInterpolation : c @ 212 (size 1)
  ivar _familySupportsExtendedSamplerLODBiasRange : c @ 213 (size 1)
  ivar _familySupportsDeviceCoherency : c @ 214 (size 1)
  property familySupportsBufferlessClientStorageTexture : Tc,R,N,V_familySupportsBufferlessClientStorageTexture
  property familySupportsComputeMemoryBarrier : Tc,R,N,V_familySupportsComputeMemoryBarrier
  property familySupportsRenderMemoryBarrier : Tc,R,N,V_familySupportsRenderMemoryBarrier
  property familySupportsPartialRenderMemoryBarrier : Tc,R,N,V_familySupportsPartialRenderMemoryBarrier
  property familySupportsArgumentBuffersTier2 : Tc,R,N,V_familySupportsArgumentBuffersTier2
  property familySupportsReadWriteTextureArgumentsTier2 : Tc,R,N,V_familySupportsReadWriteTextureArgumentsTier2
  property familySupportsStreamingCodecSignaling : Tc,R,N,V_familySupportsStreamingCodecSignaling
  property familySupportsProgrammableSamplePositions : Tc,R,N,V_familySupportsProgrammableSamplePositions
  property familySupportsLargeFramebufferConfigs : Tc,R,N,V_familySupportsLargeFramebufferConfigs
  property familySupportsCustomBorderColor : Tc,R,N,V_familySupportsCustomBorderColor
  property familySupportsSamplerAddressModeClampToHalfBorder : Tc,R,N,V_familySupportsSamplerAddressModeClampToHalfBorder
  property familySupportsBCTextureCompression : Tc,R,N,V_familySupportsBCTextureCompression
  property familySupports3DBCTextures : Tc,R,N,V_familySupports3DBCTextures
  property familySupportsRGBA10A2Gamma : Tc,R,N,V_familySupportsRGBA10A2Gamma
  property familySupportsBGR10A2 : Tc,R,N,V_familySupportsBGR10A2
  property familySupportsPrimitiveRestartOverride : Tc,R,N,V_familySupportsPrimitiveRestartOverride
  property familySupportsGlobalVariableRelocation : Tc,R,N,V_familySupportsGlobalVariableRelocation
  property familySupportsGlobalVariableRelocationRender : Tc,R,N,V_familySupportsGlobalVariableRelocationRender
  property familySupportsGlobalVariableRelocationCompute : Tc,R,N,V_familySupportsGlobalVariableRelocationCompute
  property familySupportsTLS : Tc,R,N,V_familySupportsTLS
  property familySupportsGlobalVariableBindings : Tc,R,N,V_familySupportsGlobalVariableBindings
  property familySupportsGlobalVariableBindingInDylibs : Tc,R,N,V_familySupportsGlobalVariableBindingInDylibs
  property familySupports32bpcMSAATextures : Tc,R,N,V_familySupports32bpcMSAATextures
  property familySupports32BitMSAA : Tc,R,N,V_familySupports32BitMSAA
  property familySupports32BitFloatFiltering : Tc,R,N,V_familySupports32BitFloatFiltering
  property familySupportsQueryTextureLOD : Tc,R,N,V_familySupportsQueryTextureLOD
  property familySupportsVertexAmplification : Tc,R,N,V_familySupportsVertexAmplification
  property familySupportsSamplerReductionMode : Tc,R,N,V_familySupportsSamplerReductionMode
  property familySupportsPlacementHeaps : Tc,R,N,V_familySupportsPlacementHeaps
  property familySupportsOpenCLTextureWriteSwizzles : Tc,R,N,V_familySupportsOpenCLTextureWriteSwizzles
  property familySupportsPullModelInterpolation : Tc,R,N,V_familySupportsPullModelInterpolation
  property familySupportsInt64 : Tc,R,N,V_familySupportsInt64
  property familySupportsFixedLinePointFillDepthGradient : Tc,R,N,V_familySupportsFixedLinePointFillDepthGradient
  property familySupportsLateEvalEvent : Tc,R,N,V_familySupportsLateEvalEvent
  property familySupportsNonZeroTextureWriteLOD : Tc,R,N,V_familySupportsNonZeroTextureWriteLOD
  property familySupportsSharedTextureHandles : Tc,R,N,V_familySupportsSharedTextureHandles
  property familySupportsBufferPrefetchStatistics : Tc,R,N,V_familySupportsBufferPrefetchStatistics
  property familySupportsLimitedYUVFormats : Tc,R,N,V_familySupportsLimitedYUVFormats
  property familySupportsNonPrivateDepthStencilTextures : Tc,R,N,V_familySupportsNonPrivateDepthStencilTextures
  property familySupportsNonPrivateMSAATextures : Tc,R,N,V_familySupportsNonPrivateMSAATextures
  property familySupportsSharedStorageHeapResources : Tc,R,N,V_familySupportsSharedStorageHeapResources
  property familySupportsSharedStorageTextures : Tc,R,N,V_familySupportsSharedStorageTextures
  property familySupportsLinearTextureFromSharedBuffer : Tc,R,N,V_familySupportsLinearTextureFromSharedBuffer
  property familySupportsPipelineLibraries : Tc,R,N,V_familySupportsPipelineLibraries
  property familySupportsFragmentOnlyEncoders : Tc,R,N,V_familySupportsFragmentOnlyEncoders
  property familySupportsBufferWithIOSurface : Tc,R,N,V_familySupportsBufferWithIOSurface
  property familySupportsProgrammableBlending : Tc,R,N,V_familySupportsProgrammableBlending
  property familySupportsRenderToLinearTextures : Tc,R,N,V_familySupportsRenderToLinearTextures
  property familySupportsMemorylessRenderTargets : Tc,R,N,V_familySupportsMemorylessRenderTargets
  property familySupportsFastMathInfNaNPropagation : Tc,R,N,V_familySupportsFastMathInfNaNPropagation
  property familySupportsInvariantVertexPosition : Tc,R,N,V_familySupportsInvariantVertexPosition
  property familySupportsShaderLODAverage : Tc,R,N,V_familySupportsShaderLODAverage
  property familySupportsRelaxedTextureViewRequirements : Tc,R,N,V_familySupportsRelaxedTextureViewRequirements
  property familySupportsSeparateDepthStencil : Tc,R,N,V_familySupportsSeparateDepthStencil
  property familySupportsGPUStatistics : Tc,R,N,V_familySupportsGPUStatistics
  property familySupportsCompressedTextureViewSPI : Tc,R,N,V_familySupportsCompressedTextureViewSPI
  property familySupportsRenderTargetTextureRotation : Tc,R,N,V_familySupportsRenderTargetTextureRotation
  property familySupportsDynamicControlPointCount : Tc,R,N,V_familySupportsDynamicControlPointCount
  property familySupportsIABHashForTools : Tc,R,N,V_familySupportsIABHashForTools
  property familySupportsBinaryArchives : Tc,R,N,V_familySupportsBinaryArchives
  property familySupportsBinaryLibraries : Tc,R,N,V_familySupportsBinaryLibraries
  property familySupportsDeadlineProfile : Tc,R,N,V_familySupportsDeadlineProfile
  property familySupportsFillTexture : Tc,R,N,V_familySupportsFillTexture
  property familySupportsSetThreadgroupPackingDisabled : Tc,R,N,V_familySupportsSetThreadgroupPackingDisabled
  property familySupportsASTCTextureCompression : Tc,R,N,V_familySupportsASTCTextureCompression
  property familySupportsExtendedYUVFormats : Tc,R,N,V_familySupportsExtendedYUVFormats
  property familySupportsPublicXR10Formats : Tc,R,N,V_familySupportsPublicXR10Formats
  property familySupportsSRGBwrites : Tc,R,N,V_familySupportsSRGBwrites
  property familySupportsDepthClipMode : Tc,R,N,V_familySupportsDepthClipMode
  property familySupportsResourceHeaps : Tc,R,N,V_familySupportsResourceHeaps
  property familySupportsArgumentBuffers : Tc,R,N,V_familySupportsArgumentBuffers
  property familySupportsPacked32TextureBufferWrites : Tc,R,N,V_familySupportsPacked32TextureBufferWrites
  property familySupports3DASTCTextures : Tc,R,N,V_familySupports3DASTCTextures
  property familySupportsExtendedXR10Formats : Tc,R,N,V_familySupportsExtendedXR10Formats
  property familySupportsFragmentBufferWrites : Tc,R,N,V_familySupportsFragmentBufferWrites
  property familySupportsCountingOcclusionQuery : Tc,R,N,V_familySupportsCountingOcclusionQuery
  property familySupportsBaseVertexInstanceDrawing : Tc,R,N,V_familySupportsBaseVertexInstanceDrawing
  property familySupportsIndirectDrawAndDispatch : Tc,R,N,V_familySupportsIndirectDrawAndDispatch
  property familySupportsTessellation : Tc,R,N,V_familySupportsTessellation
  property familySupportsReadWriteBufferArguments : Tc,R,N,V_familySupportsReadWriteBufferArguments
  property familySupportsArrayOfTextures : Tc,R,N,V_familySupportsArrayOfTextures
  property familySupportsArrayOfSamplers : Tc,R,N,V_familySupportsArrayOfSamplers
  property familySupportsCombinedMSAAStoreAndResolveAction : Tc,R,N,V_familySupportsCombinedMSAAStoreAndResolveAction
  property familySupportsMutableTier1ArgumentBuffers : Tc,R,N,V_familySupportsMutableTier1ArgumentBuffers
  property familySupportsSamplerCompareFunction : Tc,R,N,V_familySupportsSamplerCompareFunction
  property familySupportsMSAADepthResolve : Tc,R,N,V_familySupportsMSAADepthResolve
  property familySupportsMSAAStencilResolve : Tc,R,N,V_familySupportsMSAAStencilResolve
  property familySupportsMSAADepthResolveFilter : Tc,R,N,V_familySupportsMSAADepthResolveFilter
  property familySupportsGFXIndirectCommandBuffers : Tc,R,N,V_familySupportsGFXIndirectCommandBuffers
  property familySupportsCMPIndirectCommandBuffers : Tc,R,N,V_familySupportsCMPIndirectCommandBuffers
  property familySupportsIndirectStageInRegion : Tc,R,N,V_familySupportsIndirectStageInRegion
  property familySupportsIndirectTextures : Tc,R,N,V_familySupportsIndirectTextures
  property familySupportsNorm16BCubicFiltering : Tc,R,N,V_familySupportsNorm16BCubicFiltering
  property familySupportsTextureOutOfBoundsReads : Tc,R,N,V_familySupportsTextureOutOfBoundsReads
  property familySupportsTextureSwizzle : Tc,R,N,V_familySupportsTextureSwizzle
  property familySupportsAlphaYUVFormats : Tc,R,N,V_familySupportsAlphaYUVFormats
  property familySupportsMemoryOrderAtomics : Tc,R,N,V_familySupportsMemoryOrderAtomics
  property familySupportsQuadGroup : Tc,R,N,V_familySupportsQuadGroup
  property familySupportsRenderTextureWrites : Tc,R,N,V_familySupportsRenderTextureWrites
  property familySupportsImageBlocks : Tc,R,N,V_familySupportsImageBlocks
  property familySupportsTileShaders : Tc,R,N,V_familySupportsTileShaders
  property familySupportsImageBlockSampleCoverageControl : Tc,R,N,V_familySupportsImageBlockSampleCoverageControl
  property familySupportsNativeHardwareFP16 : Tc,R,N,V_familySupportsNativeHardwareFP16
  property familySupportsPostDepthCoverage : Tc,R,N,V_familySupportsPostDepthCoverage
  property familySupportsMipLevelsSmallerThanBlockSize : Tc,R,N,V_familySupportsMipLevelsSmallerThanBlockSize
  property familySupportsNonUniformThreadgroupSize : Tc,R,N,V_familySupportsNonUniformThreadgroupSize
  property familySupportsReadWriteTextureArguments : Tc,R,N,V_familySupportsReadWriteTextureArguments
  property familySupportsReadWriteTextureCubeArguments : Tc,R,N,V_familySupportsReadWriteTextureCubeArguments
  property familySupportsTextureCubeArray : Tc,R,N,V_familySupportsTextureCubeArray
  property familySupportsQuadShufflesAndBroadcast : Tc,R,N,V_familySupportsQuadShufflesAndBroadcast
  property familySupportsConcurrentComputeDispatch : Tc,R,N,V_familySupportsConcurrentComputeDispatch
  property familySupportsRenderPassWithoutRenderTarget : Tc,R,N,V_familySupportsRenderPassWithoutRenderTarget
  property familySupportsRasterOrderGroups : Tc,R,N,V_familySupportsRasterOrderGroups
  property familySupportsRasterOrderGroupsColorAttachment : Tc,R,N,V_familySupportsRasterOrderGroupsColorAttachment
  property familySupportsDynamicAttributeStride : Tc,R,N,V_familySupportsDynamicAttributeStride
  property familySupportsLinearTexture2DArray : Tc,R,N,V_familySupportsLinearTexture2DArray
  property familySupportsNonSquareTileShaders : Tc,R,N,V_familySupportsNonSquareTileShaders
  property familySupportsSeparateVisibilityAndShadingRate : Tc,R,N,V_familySupportsSeparateVisibilityAndShadingRate
  property familySupports2DLinearTexArraySPI : Tc,R,N,V_familySupports2DLinearTexArraySPI
  property familySupportsLayeredRendering : Tc,R,N,V_familySupportsLayeredRendering
  property familySupportsViewportAndScissorArray : Tc,R,N,V_familySupportsViewportAndScissorArray
  property familySupportsIndirectTessellation : Tc,R,N,V_familySupportsIndirectTessellation
  property familySupportsMSAAStencilResolveFilter : Tc,R,N,V_familySupportsMSAAStencilResolveFilter
  property familySupportsStencilFeedback : Tc,R,N,V_familySupportsStencilFeedback
  property familySupportsFP32TessFactors : Tc,R,N,V_familySupportsFP32TessFactors
  property familySupportsUnalignedVertexFetch : Tc,R,N,V_familySupportsUnalignedVertexFetch
  property familySupportsExtendedVertexFormats : Tc,R,N,V_familySupportsExtendedVertexFormats
  property familySupportsResourceDetachBacking : Tc,R,N,V_familySupportsResourceDetachBacking
  property familySupportsBufferWithAddressRanges : Tc,R,N,V_familySupportsBufferWithAddressRanges
  property familySupportsHeapWithAddressRanges : Tc,R,N,V_familySupportsHeapWithAddressRanges
  property familySupportsSIMDGroup : Tc,R,N,V_familySupportsSIMDGroup
  property familySupportsShaderMinLODClamp : Tc,R,N,V_familySupportsShaderMinLODClamp
  property familySupportsSIMDShufflesAndBroadcast : Tc,R,N,V_familySupportsSIMDShufflesAndBroadcast
  property familySupportsWritableArrayOfTextures : Tc,R,N,V_familySupportsWritableArrayOfTextures
  property familySupportsVariableRateRasterization : Tc,R,N,V_familySupportsVariableRateRasterization
  property familySupportsYCBCRFormats : Tc,R,N,V_familySupportsYCBCRFormats
  property familySupportsYCBCRFormatsPQ : Tc,R,N,V_familySupportsYCBCRFormatsPQ
  property familySupportsYCBCRFormats12 : Tc,R,N,V_familySupportsYCBCRFormats12
  property familySupportsYCBCRFormatsXR : Tc,R,N,V_familySupportsYCBCRFormatsXR
  property familySupportsASTCHDRTextureCompression : Tc,R,N,V_familySupportsASTCHDRTextureCompression
  property familySupportsSparseTextures : Tc,R,N,V_familySupportsSparseTextures
  property familySupportsSparseHeaps : Tc,R,N,V_familySupportsSparseHeaps
  property familySupportsIndirectWritableTextures : Tc,R,N,V_familySupportsIndirectWritableTextures
  property familySupportsFunctionPointers : Tc,R,N,V_familySupportsFunctionPointers
  property familySupportsDynamicLibraries : Tc,R,N,V_familySupportsDynamicLibraries
  property familySupportsStatefulDynamicLibraries : Tc,R,N,V_familySupportsStatefulDynamicLibraries
  property familySupportsRenderDynamicLibraries : Tc,R,N,V_familySupportsRenderDynamicLibraries
  property familySupportsFunctionPointersFromRender : Tc,R,N,V_familySupportsFunctionPointersFromRender
  property familySupportsSharedFunctionTables : Tc,R,N,V_familySupportsSharedFunctionTables
  property familySupportsRaytracingFromRender : Tc,R,N,V_familySupportsRaytracingFromRender
  property familySupportsPrimitiveMotionBlur : Tc,R,N,V_familySupportsPrimitiveMotionBlur
  property familySupportsRayTracingExtendedVertexFormats : Tc,R,N,V_familySupportsRayTracingExtendedVertexFormats
  property familySupportsHeapAccelerationStructureAllocation : Tc,R,N,V_familySupportsHeapAccelerationStructureAllocation
  property familySupportsRayTracingPerPrimitiveData : Tc,R,N,V_familySupportsRayTracingPerPrimitiveData
  property familySupportsRayTracingTraversalMetrics : Tc,R,N,V_familySupportsRayTracingTraversalMetrics
  property familySupportsRayTracingBuffersFromTables : Tc,R,N,V_familySupportsRayTracingBuffersFromTables
  property familySupportsRayTracingAccelerationStructureCPUDeserialization : Tc,R,N,V_familySupportsRayTracingAccelerationStructureCPUDeserialization
  property familySupportsRayTracingMultiLevelInstancing : Tc,R,N,V_familySupportsRayTracingMultiLevelInstancing
  property familySupportsRayTracingIndirectInstanceAccelerationStructureBuild : Tc,R,N,V_familySupportsRayTracingIndirectInstanceAccelerationStructureBuild
  property familySupportsRayTracingGPUTableUpdateBuffers : Tc,R,N,V_familySupportsRayTracingGPUTableUpdateBuffers
  property familySupportsRayTracingCurves : Tc,R,N,V_familySupportsRayTracingCurves
  property familySupportsShaderBarycentricCoordinates : Tc,R,N,V_familySupportsShaderBarycentricCoordinates
  property familySupportsBlackOrWhiteSamplerBorderColors : Tc,R,N,V_familySupportsBlackOrWhiteSamplerBorderColors
  property familySupportsMirrorClampToEdgeSamplerMode : Tc,R,N,V_familySupportsMirrorClampToEdgeSamplerMode
  property familySupportsSIMDReduction : Tc,R,N,V_familySupportsSIMDReduction
  property familySupportsDepthClipModeClampExtended : Tc,R,N,V_familySupportsDepthClipModeClampExtended
  property familySupportsTexture2DMultisampleArray : Tc,R,N,V_familySupportsTexture2DMultisampleArray
  property familySupportsForceSeamsOnCubemaps : Tc,R,N,V_familySupportsForceSeamsOnCubemaps
  property familySupportsFloat16BCubicFiltering : Tc,R,N,V_familySupportsFloat16BCubicFiltering
  property familySupportsFloat16InfNanFiltering : Tc,R,N,V_familySupportsFloat16InfNanFiltering
  property familySupportsRTZRounding : Tc,R,N,V_familySupportsRTZRounding
  property familySupportsAnisoSampleFix : Tc,R,N,V_familySupportsAnisoSampleFix
  property familySupportsYCBCRPackedFormatsPQ : Tc,R,N,V_familySupportsYCBCRPackedFormatsPQ
  property familySupportsYCBCRPackedFormats12 : Tc,R,N,V_familySupportsYCBCRPackedFormats12
  property familySupportsYCBCRPackedFormatsXR : Tc,R,N,V_familySupportsYCBCRPackedFormatsXR
  property familySupportsBufferBoundsChecking : Tc,R,N,V_familySupportsBufferBoundsChecking
  property familySupportsForkJoin : Tc,R,N,V_familySupportsForkJoin
  property familySupportsDevicePartitioning : Tc,R,N,V_familySupportsDevicePartitioning
  property familySupportsComputeCompressedTextureWrite : Tc,R,N,V_familySupportsComputeCompressedTextureWrite
  property familySupportsSIMDGroupMatrix : Tc,R,N,V_familySupportsSIMDGroupMatrix
  property familySupportsInterchangeTiled : Tc,R,N,V_familySupportsInterchangeTiled
  property familySupportsQuadReduction : Tc,R,N,V_familySupportsQuadReduction
  property familySupportsVirtualSubstreams : Tc,R,N,V_familySupportsVirtualSubstreams
  property familySupportsSIMDShuffleAndFill : Tc,R,N,V_familySupportsSIMDShuffleAndFill
  property familySupportsBfloat16Format : Tc,R,N,V_familySupportsBfloat16Format
  property familySupportsSparseDepthAttachments : Tc,R,N,V_familySupportsSparseDepthAttachments
  property familySupportsAtomicUlongVoidMinMax : Tc,R,N,V_familySupportsAtomicUlongVoidMinMax
  property familySupportsLossyCompression : Tc,R,N,V_familySupportsLossyCompression
  property familySupportsAtomicFloat : Tc,R,N,V_familySupportsAtomicFloat
  property familySupportsMeshShaders : Tc,R,N,V_familySupportsMeshShaders
  property familySupportsFunctionPointersFromMesh : Tc,R,N,V_familySupportsFunctionPointersFromMesh
  property familySupportsMeshShadersInICB : Tc,R,N,V_familySupportsMeshShadersInICB
  property familySupportsMeshRenderDynamicLibraries : Tc,R,N,V_familySupportsMeshRenderDynamicLibraries
  property familySupportsBfloat16Buffers : Tc,R,N,V_familySupportsBfloat16Buffers
  property familySupportsCommandBufferJump : Tc,R,N,V_familySupportsCommandBufferJump
  property familySupportsColorSpaceConversionMatrixSelection : Tc,R,N,V_familySupportsColorSpaceConversionMatrixSelection
  property familySupportsPerPlaneCompression : Tc,R,N,V_familySupportsPerPlaneCompression
  property familySupportsConditionalLoadStore : Tc,R,N,V_familySupportsConditionalLoadStore
  property familySupportsStackOverflowErrorCode : Tc,R,N,V_familySupportsStackOverflowErrorCode
  property familySupportsRayTracingICBs : Tc,R,N,V_familySupportsRayTracingICBs
  property familySupportsPerformanceStateAssertion : Tc,R,N,V_familySupportsPerformanceStateAssertion
  property familySupportsExplicitVisibilityGroups : Tc,R,N,V_familySupportsExplicitVisibilityGroups
  property familySupportsRayTracingMatrixLayout : Tc,R,N,V_familySupportsRayTracingMatrixLayout
  property familySupportsRayTracingDirectIntersectionResultAccess : Tc,R,N,V_familySupportsRayTracingDirectIntersectionResultAccess
  property familySupportsRayTracingPerComponentMotionInterpolation : Tc,R,N,V_familySupportsRayTracingPerComponentMotionInterpolation
  property familySupportsExtendedSamplerLODBiasRange : Tc,R,N,V_familySupportsExtendedSamplerLODBiasRange
  property familySupportsDeviceCoherency : Tc,R,N,V_familySupportsDeviceCoherency
  instance methods (415):
    - initWithDevice:  : @24@0:8@16  imp=0x7ff80d4f8db3
    - supportsBGR10A2  : c16@0:8  imp=0x7ff80d4f8e2b
    - supportsInvariantVertexPosition  : c16@0:8  imp=0x7ff80d4f8f4b
    - supportsMemorylessRenderTargets  : c16@0:8  imp=0x7ff80d4f8f3b
    - supportsStreamingCodecSignaling  : c16@0:8  imp=0x7ff80d4f8deb
    - supportsViewportAndScissorArray  : c16@0:8  imp=0x7ff80d4f917b
    - supportsBufferWithAddressRanges  : c16@0:8  imp=0x7ff80d4f91bb
    - supportsIndirectDrawAndDispatch  : c16@0:8  imp=0x7ff80d4f9023
    - supportsLargeFramebufferConfigs  : c16@0:8  imp=0x7ff80d4f8dfb
    - supportsTextureOutOfBoundsReads  : c16@0:8  imp=0x7ff80d4f90a3
    - supportsWritableArrayOfTextures  : c16@0:8  imp=0x7ff80d4f91e3
    - supports2DLinearTexArraySPI  : c16@0:8  imp=0x7ff80d4f916b
    - supports32BitFloatFiltering  : c16@0:8  imp=0x7ff80d4f8e7b
    - supports32BitMSAA  : c16@0:8  imp=0x7ff80d4f8e73
    - supports32bpcMSAATextures  : c16@0:8  imp=0x7ff80d4f8e6b
    - supports3DASTCTextures  : c16@0:8  imp=0x7ff80d4f8ffb
    - supports3DBCTextures  : c16@0:8  imp=0x7ff80d4f8e1b
    - supportsASTCHDRTextureCompression  : c16@0:8  imp=0x7ff80d4f9213
    - supportsASTCTextureCompression  : c16@0:8  imp=0x7ff80d4f8fbb
    - supportsAlphaYUVFormats  : c16@0:8  imp=0x7ff80d4f90b3
    - supportsAnisoSampleFix  : c16@0:8  imp=0x7ff80d4f9313
    - supportsArgumentBuffers  : c16@0:8  imp=0x7ff80d4f8feb
    - supportsArgumentBuffersTier2  : c16@0:8  imp=0x7ff80d4f8ddb
    - supportsArrayOfSamplers  : c16@0:8  imp=0x7ff80d4f9043
    - supportsArrayOfTextures  : c16@0:8  imp=0x7ff80d4f903b
    - supportsAtomicFloat  : c16@0:8  imp=0x7ff80d4f939b
    - supportsAtomicUlongVoidMinMax  : c16@0:8  imp=0x7ff80d4f938b
    - supportsBCTextureCompression  : c16@0:8  imp=0x7ff80d4f8e13
    - supportsBaseVertexInstanceDrawing  : c16@0:8  imp=0x7ff80d4f901b
    - supportsBfloat16Buffers  : c16@0:8  imp=0x7ff80d4f93c3
    - supportsBfloat16Format  : c16@0:8  imp=0x7ff80d4f937b
    - supportsBinaryArchives  : c16@0:8  imp=0x7ff80d4f8f93
    - supportsBinaryLibraries  : c16@0:8  imp=0x7ff80d4f8f9b
    - supportsBlackOrWhiteSamplerBorderColors  : c16@0:8  imp=0x7ff80d4f92cb
    - supportsBufferBoundsChecking  : c16@0:8  imp=0x7ff80d4f9333
    - supportsBufferPrefetchStatistics  : c16@0:8  imp=0x7ff80d4f8edb
    - supportsBufferWithIOSurface  : c16@0:8  imp=0x7ff80d4f8f23
    - supportsBufferlessClientStorageTexture  : c16@0:8  imp=0x7ff80d4f8dbb
    - supportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d4f9083
    - supportsColorSpaceConversionMatrixSelection  : c16@0:8  imp=0x7ff80d4f93d3
    - supportsCombinedMSAAStoreAndResolveAction  : c16@0:8  imp=0x7ff80d4f904b
    - supportsCommandBufferJump  : c16@0:8  imp=0x7ff80d4f93cb
    - supportsCompressedTextureViewSPI  : c16@0:8  imp=0x7ff80d4f8f73
    - supportsComputeCompressedTextureWrite  : c16@0:8  imp=0x7ff80d4f934b
    - supportsComputeMemoryBarrier  : c16@0:8  imp=0x7ff80d4f8dc3
    - supportsConcurrentComputeDispatch  : c16@0:8  imp=0x7ff80d4f912b
    - supportsConditionalLoadStore  : c16@0:8  imp=0x7ff80d4f93e3
    - supportsCountingOcclusionQuery  : c16@0:8  imp=0x7ff80d4f9013
    - supportsCustomBorderColor  : c16@0:8  imp=0x7ff80d4f8e03
    - supportsDeadlineProfile  : c16@0:8  imp=0x7ff80d4f8fa3
    - supportsDepthClipMode  : c16@0:8  imp=0x7ff80d4f8fdb
    - supportsDepthClipModeClampExtended  : c16@0:8  imp=0x7ff80d4f92e3
    - supportsDeviceCoherency  : c16@0:8  imp=0x7ff80d4f942b
    - supportsDevicePartitioning  : c16@0:8  imp=0x7ff80d4f9343
    - supportsDynamicAttributeStride  : c16@0:8  imp=0x7ff80d4f914b
    - supportsDynamicControlPointCount  : c16@0:8  imp=0x7ff80d4f8f83
    - supportsDynamicLibraries  : c16@0:8  imp=0x7ff80d4f923b
    - supportsExplicitVisibilityGroups  : c16@0:8  imp=0x7ff80d4f9403
    - supportsExtendedSamplerLODBiasRange  : c16@0:8  imp=0x7ff80d4f9423
    - supportsExtendedVertexFormats  : c16@0:8  imp=0x7ff80d4f91ab
    - supportsExtendedXR10Formats  : c16@0:8  imp=0x7ff80d4f9003
    - supportsExtendedYUVFormats  : c16@0:8  imp=0x7ff80d4f8fc3
    - supportsFP32TessFactors  : c16@0:8  imp=0x7ff80d4f919b
    - supportsFastMathInfNaNPropagation  : c16@0:8  imp=0x7ff80d4f8f43
    - supportsFillTexture  : c16@0:8  imp=0x7ff80d4f8fab
    - supportsFixedLinePointFillDepthGradient  : c16@0:8  imp=0x7ff80d4f8ebb
    - supportsFloat16BCubicFiltering  : c16@0:8  imp=0x7ff80d4f92fb
    - supportsFloat16InfNanFiltering  : c16@0:8  imp=0x7ff80d4f9303
    - supportsForceSeamsOnCubemaps  : c16@0:8  imp=0x7ff80d4f92f3
    - supportsForkJoin  : c16@0:8  imp=0x7ff80d4f933b
    - supportsFragmentBufferWrites  : c16@0:8  imp=0x7ff80d4f900b
    - supportsFragmentOnlyEncoders  : c16@0:8  imp=0x7ff80d4f8f1b
    - supportsFunctionPointers  : c16@0:8  imp=0x7ff80d4f9233
    - supportsFunctionPointersFromMesh  : c16@0:8  imp=0x7ff80d4f93ab
    - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ff80d4f9253
    - supportsGFXIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d4f907b
    - supportsGPUStatistics  : c16@0:8  imp=0x7ff80d4f8f6b
    - supportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ff80d4f8e63
    - supportsGlobalVariableBindings  : c16@0:8  imp=0x7ff80d4f8e5b
    - supportsGlobalVariableRelocation  : c16@0:8  imp=0x7ff80d4f8e3b
    - supportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ff80d4f8e4b
    - supportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ff80d4f8e43
    - supportsHeapAccelerationStructureAllocation  : c16@0:8  imp=0x7ff80d4f927b
    - supportsHeapWithAddressRanges  : c16@0:8  imp=0x7ff80d4f91c3
    - supportsIABHashForTools  : c16@0:8  imp=0x7ff80d4f8f8b
    - supportsImageBlockSampleCoverageControl  : c16@0:8  imp=0x7ff80d4f90e3
    - supportsImageBlocks  : c16@0:8  imp=0x7ff80d4f90d3
    - supportsIndirectStageInRegion  : c16@0:8  imp=0x7ff80d4f908b
    - supportsIndirectTessellation  : c16@0:8  imp=0x7ff80d4f9183
    - supportsIndirectTextures  : c16@0:8  imp=0x7ff80d4f9093
    - supportsIndirectWritableTextures  : c16@0:8  imp=0x7ff80d4f922b
    - supportsInt64  : c16@0:8  imp=0x7ff80d4f8eb3
    - supportsInterchangeTiled  : c16@0:8  imp=0x7ff80d4f935b
    - supportsLateEvalEvent  : c16@0:8  imp=0x7ff80d4f8ec3
    - supportsLayeredRendering  : c16@0:8  imp=0x7ff80d4f9173
    - supportsLimitedYUVFormats  : c16@0:8  imp=0x7ff80d4f8ee3
    - supportsLinearTexture2DArray  : c16@0:8  imp=0x7ff80d4f9153
    - supportsLinearTextureFromSharedBuffer  : c16@0:8  imp=0x7ff80d4f8f0b
    - supportsLossyCompression  : c16@0:8  imp=0x7ff80d4f9393
    - supportsMSAADepthResolve  : c16@0:8  imp=0x7ff80d4f9063
    - supportsMSAADepthResolveFilter  : c16@0:8  imp=0x7ff80d4f9073
    - supportsMSAAStencilResolve  : c16@0:8  imp=0x7ff80d4f906b
    - supportsMSAAStencilResolveFilter  : c16@0:8  imp=0x7ff80d4f918b
    - supportsMemoryOrderAtomics  : c16@0:8  imp=0x7ff80d4f90bb
    - supportsMeshRenderDynamicLibraries  : c16@0:8  imp=0x7ff80d4f93bb
    - supportsMeshShaders  : c16@0:8  imp=0x7ff80d4f93a3
    - supportsMeshShadersInICB  : c16@0:8  imp=0x7ff80d4f93b3
    - supportsMipLevelsSmallerThanBlockSize  : c16@0:8  imp=0x7ff80d4f90fb
    - supportsMirrorClampToEdgeSamplerMode  : c16@0:8  imp=0x7ff80d4f92d3
    - supportsMutableTier1ArgumentBuffers  : c16@0:8  imp=0x7ff80d4f9053
    - supportsNativeHardwareFP16  : c16@0:8  imp=0x7ff80d4f90eb
    - supportsNonPrivateDepthStencilTextures  : c16@0:8  imp=0x7ff80d4f8eeb
    - supportsNonPrivateMSAATextures  : c16@0:8  imp=0x7ff80d4f8ef3
    - supportsNonSquareTileShaders  : c16@0:8  imp=0x7ff80d4f915b
    - supportsNonUniformThreadgroupSize  : c16@0:8  imp=0x7ff80d4f9103
    - supportsNonZeroTextureWriteLOD  : c16@0:8  imp=0x7ff80d4f8ecb
    - supportsNorm16BCubicFiltering  : c16@0:8  imp=0x7ff80d4f909b
    - supportsOpenCLTextureWriteSwizzles  : c16@0:8  imp=0x7ff80d4f8ea3
    - supportsPacked32TextureBufferWrites  : c16@0:8  imp=0x7ff80d4f8ff3
    - supportsPartialRenderMemoryBarrier  : c16@0:8  imp=0x7ff80d4f8dd3
    - supportsPerPlaneCompression  : c16@0:8  imp=0x7ff80d4f93db
    - supportsPerformanceStateAssertion  : c16@0:8  imp=0x7ff80d4f93fb
    - supportsPipelineLibraries  : c16@0:8  imp=0x7ff80d4f8f13
    - supportsPlacementHeaps  : c16@0:8  imp=0x7ff80d4f8e9b
    - supportsPostDepthCoverage  : c16@0:8  imp=0x7ff80d4f90f3
    - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ff80d4f926b
    - supportsPrimitiveRestartOverride  : c16@0:8  imp=0x7ff80d4f8e33
    - supportsProgrammableBlending  : c16@0:8  imp=0x7ff80d4f8f2b
    - supportsProgrammableSamplePositions  : c16@0:8  imp=0x7ff80d4f8df3
    - supportsPublicXR10Formats  : c16@0:8  imp=0x7ff80d4f8fcb
    - supportsPullModelInterpolation  : c16@0:8  imp=0x7ff80d4f8eab
    - supportsQuadGroup  : c16@0:8  imp=0x7ff80d4f90c3
    - supportsQuadReduction  : c16@0:8  imp=0x7ff80d4f9363
    - supportsQuadShufflesAndBroadcast  : c16@0:8  imp=0x7ff80d4f9123
    - supportsQueryTextureLOD  : c16@0:8  imp=0x7ff80d4f8e83
    - supportsRGBA10A2Gamma  : c16@0:8  imp=0x7ff80d4f8e23
    - supportsRTZRounding  : c16@0:8  imp=0x7ff80d4f930b
    - supportsRasterOrderGroups  : c16@0:8  imp=0x7ff80d4f913b
    - supportsRasterOrderGroupsColorAttachment  : c16@0:8  imp=0x7ff80d4f9143
    - supportsRayTracingAccelerationStructureCPUDeserialization  : c16@0:8  imp=0x7ff80d4f929b
    - supportsRayTracingBuffersFromTables  : c16@0:8  imp=0x7ff80d4f9293
    - supportsRayTracingCurves  : c16@0:8  imp=0x7ff80d4f92bb
    - supportsRayTracingDirectIntersectionResultAccess  : c16@0:8  imp=0x7ff80d4f9413
    - supportsRayTracingExtendedVertexFormats  : c16@0:8  imp=0x7ff80d4f9273
    - supportsRayTracingGPUTableUpdateBuffers  : c16@0:8  imp=0x7ff80d4f92b3
    - supportsRayTracingICBs  : c16@0:8  imp=0x7ff80d4f93f3
    - supportsRayTracingIndirectInstanceAccelerationStructureBuild  : c16@0:8  imp=0x7ff80d4f92ab
    - supportsRayTracingMatrixLayout  : c16@0:8  imp=0x7ff80d4f940b
    - supportsRayTracingMultiLevelInstancing  : c16@0:8  imp=0x7ff80d4f92a3
    - supportsRayTracingPerComponentMotionInterpolation  : c16@0:8  imp=0x7ff80d4f941b
    - supportsRayTracingPerPrimitiveData  : c16@0:8  imp=0x7ff80d4f9283
    - supportsRayTracingTraversalMetrics  : c16@0:8  imp=0x7ff80d4f928b
    - supportsRaytracingFromRender  : c16@0:8  imp=0x7ff80d4f9263
    - supportsReadWriteBufferArguments  : c16@0:8  imp=0x7ff80d4f9033
    - supportsReadWriteTextureArguments  : c16@0:8  imp=0x7ff80d4f910b
    - supportsReadWriteTextureArgumentsTier2  : c16@0:8  imp=0x7ff80d4f8de3
    - supportsReadWriteTextureCubeArguments  : c16@0:8  imp=0x7ff80d4f9113
    - supportsRelaxedTextureViewRequirements  : c16@0:8  imp=0x7ff80d4f8f5b
    - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ff80d4f924b
    - supportsRenderMemoryBarrier  : c16@0:8  imp=0x7ff80d4f8dcb
    - supportsRenderPassWithoutRenderTarget  : c16@0:8  imp=0x7ff80d4f9133
    - supportsRenderTargetTextureRotation  : c16@0:8  imp=0x7ff80d4f8f7b
    - supportsRenderTextureWrites  : c16@0:8  imp=0x7ff80d4f90cb
    - supportsRenderToLinearTextures  : c16@0:8  imp=0x7ff80d4f8f33
    - supportsResourceDetachBacking  : c16@0:8  imp=0x7ff80d4f91b3
    - supportsResourceHeaps  : c16@0:8  imp=0x7ff80d4f8fe3
    - supportsSIMDGroup  : c16@0:8  imp=0x7ff80d4f91cb
    - supportsSIMDGroupMatrix  : c16@0:8  imp=0x7ff80d4f9353
    - supportsSIMDReduction  : c16@0:8  imp=0x7ff80d4f92db
    - supportsSIMDShuffleAndFill  : c16@0:8  imp=0x7ff80d4f9373
    - supportsSIMDShufflesAndBroadcast  : c16@0:8  imp=0x7ff80d4f91db
    - supportsSRGBwrites  : c16@0:8  imp=0x7ff80d4f8fd3
    - supportsSamplerAddressModeClampToHalfBorder  : c16@0:8  imp=0x7ff80d4f8e0b
    - supportsSamplerCompareFunction  : c16@0:8  imp=0x7ff80d4f905b
    - supportsSamplerReductionMode  : c16@0:8  imp=0x7ff80d4f8e93
    - supportsSeparateDepthStencil  : c16@0:8  imp=0x7ff80d4f8f63
    - supportsSeparateVisibilityAndShadingRate  : c16@0:8  imp=0x7ff80d4f9163
    - supportsSetThreadgroupPackingDisabled  : c16@0:8  imp=0x7ff80d4f8fb3
    - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ff80d4f92c3
    - supportsShaderLODAverage  : c16@0:8  imp=0x7ff80d4f8f53
    - supportsShaderMinLODClamp  : c16@0:8  imp=0x7ff80d4f91d3
    - supportsSharedFunctionTables  : c16@0:8  imp=0x7ff80d4f925b
    - supportsSharedStorageHeapResources  : c16@0:8  imp=0x7ff80d4f8efb
    - supportsSharedStorageTextures  : c16@0:8  imp=0x7ff80d4f8f03
    - supportsSharedTextureHandles  : c16@0:8  imp=0x7ff80d4f8ed3
    - supportsSparseDepthAttachments  : c16@0:8  imp=0x7ff80d4f9383
    - supportsSparseHeaps  : c16@0:8  imp=0x7ff80d4f9223
    - supportsSparseTextures  : c16@0:8  imp=0x7ff80d4f921b
    - supportsStackOverflowErrorCode  : c16@0:8  imp=0x7ff80d4f93eb
    - supportsStatefulDynamicLibraries  : c16@0:8  imp=0x7ff80d4f9243
    - supportsStencilFeedback  : c16@0:8  imp=0x7ff80d4f9193
    - supportsTLS  : c16@0:8  imp=0x7ff80d4f8e53
    - supportsTessellation  : c16@0:8  imp=0x7ff80d4f902b
    - supportsTexture2DMultisampleArray  : c16@0:8  imp=0x7ff80d4f92eb
    - supportsTextureCubeArray  : c16@0:8  imp=0x7ff80d4f911b
    - supportsTextureSwizzle  : c16@0:8  imp=0x7ff80d4f90ab
    - supportsTileShaders  : c16@0:8  imp=0x7ff80d4f90db
    - supportsUnalignedVertexFetch  : c16@0:8  imp=0x7ff80d4f91a3
    - supportsVariableRateRasterization  : c16@0:8  imp=0x7ff80d4f91eb
    - supportsVertexAmplification  : c16@0:8  imp=0x7ff80d4f8e8b
    - supportsVirtualSubstreams  : c16@0:8  imp=0x7ff80d4f936b
    - supportsYCBCRFormats  : c16@0:8  imp=0x7ff80d4f91f3
    - supportsYCBCRFormats12  : c16@0:8  imp=0x7ff80d4f9203
    - supportsYCBCRFormatsPQ  : c16@0:8  imp=0x7ff80d4f91fb
    - supportsYCBCRFormatsXR  : c16@0:8  imp=0x7ff80d4f920b
    - supportsYCBCRPackedFormats12  : c16@0:8  imp=0x7ff80d4f9323
    - supportsYCBCRPackedFormatsPQ  : c16@0:8  imp=0x7ff80d4f931b
    - supportsYCBCRPackedFormatsXR  : c16@0:8  imp=0x7ff80d4f932b
    - familySupportsCommandBufferJump  : c16@0:8  imp=0x7ff80d4f9ca5
    - familySupportsLimitedYUVFormats  : c16@0:8  imp=0x7ff80d4f95a5
    - familySupportsPostDepthCoverage  : c16@0:8  imp=0x7ff80d4f9839
    - familySupportsRasterOrderGroups  : c16@0:8  imp=0x7ff80d4f9893
    - familySupportsShaderMinLODClamp  : c16@0:8  imp=0x7ff80d4f9972
    - familySupports32bpcMSAATextures  : c16@0:8  imp=0x7ff80d4f950f
    - familySupportsCustomBorderColor  : c16@0:8  imp=0x7ff80d4f948d
    - familySupportsPipelineLibraries  : c16@0:8  imp=0x7ff80d4f95e1
    - familySupportsPublicXR10Formats  : c16@0:8  imp=0x7ff80d4f96c7
    - familySupportsRayTracingAccelerationStructureCPUDeserialization  : c16@0:8  imp=0x7ff80d4f9ab7
    - familySupportsVirtualSubstreams  : c16@0:8  imp=0x7ff80d4f9c09
    - familySupports2DLinearTexArraySPI  : c16@0:8  imp=0x7ff80d4f98cf
    - familySupports32BitFloatFiltering  : c16@0:8  imp=0x7ff80d4f9523
    - familySupports32BitMSAA  : c16@0:8  imp=0x7ff80d4f9519
    - familySupports3DASTCTextures  : c16@0:8  imp=0x7ff80d4f9703
    - familySupports3DBCTextures  : c16@0:8  imp=0x7ff80d4f94ab
    - familySupportsASTCHDRTextureCompression  : c16@0:8  imp=0x7ff80d4f99da
    - familySupportsASTCTextureCompression  : c16@0:8  imp=0x7ff80d4f96b3
    - familySupportsAlphaYUVFormats  : c16@0:8  imp=0x7ff80d4f97e9
    - familySupportsAnisoSampleFix  : c16@0:8  imp=0x7ff80d4f9b7a
    - familySupportsArgumentBuffers  : c16@0:8  imp=0x7ff80d4f96ef
    - familySupportsArgumentBuffersTier2  : c16@0:8  imp=0x7ff80d4f945b
    - familySupportsArrayOfSamplers  : c16@0:8  imp=0x7ff80d4f975d
    - familySupportsArrayOfTextures  : c16@0:8  imp=0x7ff80d4f9753
    - familySupportsAtomicFloat  : c16@0:8  imp=0x7ff80d4f9c57
    - familySupportsAtomicUlongVoidMinMax  : c16@0:8  imp=0x7ff80d4f9c3d
    - familySupportsBCTextureCompression  : c16@0:8  imp=0x7ff80d4f94a1
    - familySupportsBGR10A2  : c16@0:8  imp=0x7ff80d4f94bf
    - familySupportsBaseVertexInstanceDrawing  : c16@0:8  imp=0x7ff80d4f972b
    - familySupportsBfloat16Buffers  : c16@0:8  imp=0x7ff80d4f9c98
    - familySupportsBfloat16Format  : c16@0:8  imp=0x7ff80d4f9c23
    - familySupportsBinaryArchives  : c16@0:8  imp=0x7ff80d4f9681
    - familySupportsBinaryLibraries  : c16@0:8  imp=0x7ff80d4f968b
    - familySupportsBlackOrWhiteSamplerBorderColors  : c16@0:8  imp=0x7ff80d4f9b05
    - familySupportsBufferBoundsChecking  : c16@0:8  imp=0x7ff80d4f9bae
    - familySupportsBufferPrefetchStatistics  : c16@0:8  imp=0x7ff80d4f959b
    - familySupportsBufferWithAddressRanges  : c16@0:8  imp=0x7ff80d4f994b
    - familySupportsBufferWithIOSurface  : c16@0:8  imp=0x7ff80d4f95f5
    - familySupportsBufferlessClientStorageTexture  : c16@0:8  imp=0x7ff80d4f9433
    - familySupportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d4f97ad
    - familySupportsColorSpaceConversionMatrixSelection  : c16@0:8  imp=0x7ff80d4f9cb2
    - familySupportsCombinedMSAAStoreAndResolveAction  : c16@0:8  imp=0x7ff80d4f9767
    - familySupportsCompressedTextureViewSPI  : c16@0:8  imp=0x7ff80d4f9659
    - familySupportsComputeCompressedTextureWrite  : c16@0:8  imp=0x7ff80d4f9bd5
    - familySupportsComputeMemoryBarrier  : c16@0:8  imp=0x7ff80d4f943d
    - familySupportsConcurrentComputeDispatch  : c16@0:8  imp=0x7ff80d4f987f
    - familySupportsConditionalLoadStore  : c16@0:8  imp=0x7ff80d4f9ccc
    - familySupportsCountingOcclusionQuery  : c16@0:8  imp=0x7ff80d4f9721
    - familySupportsDeadlineProfile  : c16@0:8  imp=0x7ff80d4f9695
    - familySupportsDepthClipMode  : c16@0:8  imp=0x7ff80d4f96db
    - familySupportsDepthClipModeClampExtended  : c16@0:8  imp=0x7ff80d4f9b2c
    - familySupportsDeviceCoherency  : c16@0:8  imp=0x7ff80d4f9d41
    - familySupportsDevicePartitioning  : c16@0:8  imp=0x7ff80d4f9bc8
    - familySupportsDynamicAttributeStride  : c16@0:8  imp=0x7ff80d4f98a7
    - familySupportsDynamicControlPointCount  : c16@0:8  imp=0x7ff80d4f966d
    - familySupportsDynamicLibraries  : c16@0:8  imp=0x7ff80d4f9a1b
    - familySupportsExplicitVisibilityGroups  : c16@0:8  imp=0x7ff80d4f9d00
    - familySupportsExtendedSamplerLODBiasRange  : c16@0:8  imp=0x7ff80d4f9d34
    - familySupportsExtendedVertexFormats  : c16@0:8  imp=0x7ff80d4f9931
    - familySupportsExtendedXR10Formats  : c16@0:8  imp=0x7ff80d4f970d
    - familySupportsExtendedYUVFormats  : c16@0:8  imp=0x7ff80d4f96bd
    - familySupportsFP32TessFactors  : c16@0:8  imp=0x7ff80d4f9917
    - familySupportsFastMathInfNaNPropagation  : c16@0:8  imp=0x7ff80d4f961d
    - familySupportsFillTexture  : c16@0:8  imp=0x7ff80d4f969f
    - familySupportsFixedLinePointFillDepthGradient  : c16@0:8  imp=0x7ff80d4f9573
    - familySupportsFloat16BCubicFiltering  : c16@0:8  imp=0x7ff80d4f9b53
    - familySupportsFloat16InfNanFiltering  : c16@0:8  imp=0x7ff80d4f9b60
    - familySupportsForceSeamsOnCubemaps  : c16@0:8  imp=0x7ff80d4f9b46
    - familySupportsForkJoin  : c16@0:8  imp=0x7ff80d4f9bbb
    - familySupportsFragmentBufferWrites  : c16@0:8  imp=0x7ff80d4f9717
    - familySupportsFragmentOnlyEncoders  : c16@0:8  imp=0x7ff80d4f95eb
    - familySupportsFunctionPointers  : c16@0:8  imp=0x7ff80d4f9a0e
    - familySupportsFunctionPointersFromMesh  : c16@0:8  imp=0x7ff80d4f9c71
    - familySupportsFunctionPointersFromRender  : c16@0:8  imp=0x7ff80d4f9a42
    - familySupportsGFXIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d4f97a3
    - familySupportsGPUStatistics  : c16@0:8  imp=0x7ff80d4f964f
    - familySupportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ff80d4f9505
    - familySupportsGlobalVariableBindings  : c16@0:8  imp=0x7ff80d4f94fb
    - familySupportsGlobalVariableRelocation  : c16@0:8  imp=0x7ff80d4f94d3
    - familySupportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ff80d4f94e7
    - familySupportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ff80d4f94dd
    - familySupportsHeapAccelerationStructureAllocation  : c16@0:8  imp=0x7ff80d4f9a83
    - familySupportsHeapWithAddressRanges  : c16@0:8  imp=0x7ff80d4f9958
    - familySupportsIABHashForTools  : c16@0:8  imp=0x7ff80d4f9677
    - familySupportsImageBlockSampleCoverageControl  : c16@0:8  imp=0x7ff80d4f9825
    - familySupportsImageBlocks  : c16@0:8  imp=0x7ff80d4f9811
    - familySupportsIndirectDrawAndDispatch  : c16@0:8  imp=0x7ff80d4f9735
    - familySupportsIndirectStageInRegion  : c16@0:8  imp=0x7ff80d4f97b7
    - familySupportsIndirectTessellation  : c16@0:8  imp=0x7ff80d4f98f0
    - familySupportsIndirectTextures  : c16@0:8  imp=0x7ff80d4f97c1
    - familySupportsIndirectWritableTextures  : c16@0:8  imp=0x7ff80d4f9a01
    - familySupportsInt64  : c16@0:8  imp=0x7ff80d4f9569
    - familySupportsInterchangeTiled  : c16@0:8  imp=0x7ff80d4f9bef
    - familySupportsInvariantVertexPosition  : c16@0:8  imp=0x7ff80d4f9627
    - familySupportsLargeFramebufferConfigs  : c16@0:8  imp=0x7ff80d4f9483
    - familySupportsLateEvalEvent  : c16@0:8  imp=0x7ff80d4f957d
    - familySupportsLayeredRendering  : c16@0:8  imp=0x7ff80d4f98d9
    - familySupportsLinearTexture2DArray  : c16@0:8  imp=0x7ff80d4f98b1
    - familySupportsLinearTextureFromSharedBuffer  : c16@0:8  imp=0x7ff80d4f95d7
    - familySupportsLossyCompression  : c16@0:8  imp=0x7ff80d4f9c4a
    - familySupportsMSAADepthResolve  : c16@0:8  imp=0x7ff80d4f9785
    - familySupportsMSAADepthResolveFilter  : c16@0:8  imp=0x7ff80d4f9799
    - familySupportsMSAAStencilResolve  : c16@0:8  imp=0x7ff80d4f978f
    - familySupportsMSAAStencilResolveFilter  : c16@0:8  imp=0x7ff80d4f98fd
    - familySupportsMemoryOrderAtomics  : c16@0:8  imp=0x7ff80d4f97f3
    - familySupportsMemorylessRenderTargets  : c16@0:8  imp=0x7ff80d4f9613
    - familySupportsMeshRenderDynamicLibraries  : c16@0:8  imp=0x7ff80d4f9c8b
    - familySupportsMeshShaders  : c16@0:8  imp=0x7ff80d4f9c64
    - familySupportsMeshShadersInICB  : c16@0:8  imp=0x7ff80d4f9c7e
    - familySupportsMipLevelsSmallerThanBlockSize  : c16@0:8  imp=0x7ff80d4f9843
    - familySupportsMirrorClampToEdgeSamplerMode  : c16@0:8  imp=0x7ff80d4f9b12
    - familySupportsMutableTier1ArgumentBuffers  : c16@0:8  imp=0x7ff80d4f9771
    - familySupportsNativeHardwareFP16  : c16@0:8  imp=0x7ff80d4f982f
    - familySupportsNonPrivateDepthStencilTextures  : c16@0:8  imp=0x7ff80d4f95af
    - familySupportsNonPrivateMSAATextures  : c16@0:8  imp=0x7ff80d4f95b9
    - familySupportsNonSquareTileShaders  : c16@0:8  imp=0x7ff80d4f98bb
    - familySupportsNonUniformThreadgroupSize  : c16@0:8  imp=0x7ff80d4f984d
    - familySupportsNonZeroTextureWriteLOD  : c16@0:8  imp=0x7ff80d4f9587
    - familySupportsNorm16BCubicFiltering  : c16@0:8  imp=0x7ff80d4f97cb
    - familySupportsOpenCLTextureWriteSwizzles  : c16@0:8  imp=0x7ff80d4f9555
    - familySupportsPacked32TextureBufferWrites  : c16@0:8  imp=0x7ff80d4f96f9
    - familySupportsPartialRenderMemoryBarrier  : c16@0:8  imp=0x7ff80d4f9451
    - familySupportsPerPlaneCompression  : c16@0:8  imp=0x7ff80d4f9cbf
    - familySupportsPerformanceStateAssertion  : c16@0:8  imp=0x7ff80d4f9cf3
    - familySupportsPlacementHeaps  : c16@0:8  imp=0x7ff80d4f954b
    - familySupportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ff80d4f9a69
    - familySupportsPrimitiveRestartOverride  : c16@0:8  imp=0x7ff80d4f94c9
    - familySupportsProgrammableBlending  : c16@0:8  imp=0x7ff80d4f95ff
    - familySupportsProgrammableSamplePositions  : c16@0:8  imp=0x7ff80d4f9479
    - familySupportsPullModelInterpolation  : c16@0:8  imp=0x7ff80d4f955f
    - familySupportsQuadGroup  : c16@0:8  imp=0x7ff80d4f97fd
    - familySupportsQuadReduction  : c16@0:8  imp=0x7ff80d4f9bfc
    - familySupportsQuadShufflesAndBroadcast  : c16@0:8  imp=0x7ff80d4f9875
    - familySupportsQueryTextureLOD  : c16@0:8  imp=0x7ff80d4f952d
    - familySupportsRGBA10A2Gamma  : c16@0:8  imp=0x7ff80d4f94b5
    - familySupportsRTZRounding  : c16@0:8  imp=0x7ff80d4f9b6d
    - familySupportsRasterOrderGroupsColorAttachment  : c16@0:8  imp=0x7ff80d4f989d
    - familySupportsRayTracingBuffersFromTables  : c16@0:8  imp=0x7ff80d4f9aaa
    - familySupportsRayTracingCurves  : c16@0:8  imp=0x7ff80d4f9aeb
    - familySupportsRayTracingDirectIntersectionResultAccess  : c16@0:8  imp=0x7ff80d4f9d1a
    - familySupportsRayTracingExtendedVertexFormats  : c16@0:8  imp=0x7ff80d4f9a76
    - familySupportsRayTracingGPUTableUpdateBuffers  : c16@0:8  imp=0x7ff80d4f9ade
    - familySupportsRayTracingICBs  : c16@0:8  imp=0x7ff80d4f9ce6
    - familySupportsRayTracingIndirectInstanceAccelerationStructureBuild  : c16@0:8  imp=0x7ff80d4f9ad1
    - familySupportsRayTracingMatrixLayout  : c16@0:8  imp=0x7ff80d4f9d0d
    - familySupportsRayTracingMultiLevelInstancing  : c16@0:8  imp=0x7ff80d4f9ac4
    - familySupportsRayTracingPerComponentMotionInterpolation  : c16@0:8  imp=0x7ff80d4f9d27
    - familySupportsRayTracingPerPrimitiveData  : c16@0:8  imp=0x7ff80d4f9a90
    - familySupportsRayTracingTraversalMetrics  : c16@0:8  imp=0x7ff80d4f9a9d
    - familySupportsRaytracingFromRender  : c16@0:8  imp=0x7ff80d4f9a5c
    - familySupportsReadWriteBufferArguments  : c16@0:8  imp=0x7ff80d4f9749
    - familySupportsReadWriteTextureArguments  : c16@0:8  imp=0x7ff80d4f9857
    - familySupportsReadWriteTextureArgumentsTier2  : c16@0:8  imp=0x7ff80d4f9465
    - familySupportsReadWriteTextureCubeArguments  : c16@0:8  imp=0x7ff80d4f9861
    - familySupportsRelaxedTextureViewRequirements  : c16@0:8  imp=0x7ff80d4f963b
    - familySupportsRenderDynamicLibraries  : c16@0:8  imp=0x7ff80d4f9a35
    - familySupportsRenderMemoryBarrier  : c16@0:8  imp=0x7ff80d4f9447
    - familySupportsRenderPassWithoutRenderTarget  : c16@0:8  imp=0x7ff80d4f9889
    - familySupportsRenderTargetTextureRotation  : c16@0:8  imp=0x7ff80d4f9663
    - familySupportsRenderTextureWrites  : c16@0:8  imp=0x7ff80d4f9807
    - familySupportsRenderToLinearTextures  : c16@0:8  imp=0x7ff80d4f9609
    - familySupportsResourceDetachBacking  : c16@0:8  imp=0x7ff80d4f993e
    - familySupportsResourceHeaps  : c16@0:8  imp=0x7ff80d4f96e5
    - familySupportsSIMDGroup  : c16@0:8  imp=0x7ff80d4f9965
    - familySupportsSIMDGroupMatrix  : c16@0:8  imp=0x7ff80d4f9be2
    - familySupportsSIMDReduction  : c16@0:8  imp=0x7ff80d4f9b1f
    - familySupportsSIMDShuffleAndFill  : c16@0:8  imp=0x7ff80d4f9c16
    - familySupportsSIMDShufflesAndBroadcast  : c16@0:8  imp=0x7ff80d4f997f
    - familySupportsSRGBwrites  : c16@0:8  imp=0x7ff80d4f96d1
    - familySupportsSamplerAddressModeClampToHalfBorder  : c16@0:8  imp=0x7ff80d4f9497
    - familySupportsSamplerCompareFunction  : c16@0:8  imp=0x7ff80d4f977b
    - familySupportsSamplerReductionMode  : c16@0:8  imp=0x7ff80d4f9541
    - familySupportsSeparateDepthStencil  : c16@0:8  imp=0x7ff80d4f9645
    - familySupportsSeparateVisibilityAndShadingRate  : c16@0:8  imp=0x7ff80d4f98c5
    - familySupportsSetThreadgroupPackingDisabled  : c16@0:8  imp=0x7ff80d4f96a9
    - familySupportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ff80d4f9af8
    - familySupportsShaderLODAverage  : c16@0:8  imp=0x7ff80d4f9631
    - familySupportsSharedFunctionTables  : c16@0:8  imp=0x7ff80d4f9a4f
    - familySupportsSharedStorageHeapResources  : c16@0:8  imp=0x7ff80d4f95c3
    - familySupportsSharedStorageTextures  : c16@0:8  imp=0x7ff80d4f95cd
    - familySupportsSharedTextureHandles  : c16@0:8  imp=0x7ff80d4f9591
    - familySupportsSparseDepthAttachments  : c16@0:8  imp=0x7ff80d4f9c30
    - familySupportsSparseHeaps  : c16@0:8  imp=0x7ff80d4f99f4
    - familySupportsSparseTextures  : c16@0:8  imp=0x7ff80d4f99e7
    - familySupportsStackOverflowErrorCode  : c16@0:8  imp=0x7ff80d4f9cd9
    - familySupportsStatefulDynamicLibraries  : c16@0:8  imp=0x7ff80d4f9a28
    - familySupportsStencilFeedback  : c16@0:8  imp=0x7ff80d4f990a
    - familySupportsStreamingCodecSignaling  : c16@0:8  imp=0x7ff80d4f946f
    - familySupportsTLS  : c16@0:8  imp=0x7ff80d4f94f1
    - familySupportsTessellation  : c16@0:8  imp=0x7ff80d4f973f
    - familySupportsTexture2DMultisampleArray  : c16@0:8  imp=0x7ff80d4f9b39
    - familySupportsTextureCubeArray  : c16@0:8  imp=0x7ff80d4f986b
    - familySupportsTextureOutOfBoundsReads  : c16@0:8  imp=0x7ff80d4f97d5
    - familySupportsTextureSwizzle  : c16@0:8  imp=0x7ff80d4f97df
    - familySupportsTileShaders  : c16@0:8  imp=0x7ff80d4f981b
    - familySupportsUnalignedVertexFetch  : c16@0:8  imp=0x7ff80d4f9924
    - familySupportsVariableRateRasterization  : c16@0:8  imp=0x7ff80d4f9999
    - familySupportsVertexAmplification  : c16@0:8  imp=0x7ff80d4f9537
    - familySupportsViewportAndScissorArray  : c16@0:8  imp=0x7ff80d4f98e3
    - familySupportsWritableArrayOfTextures  : c16@0:8  imp=0x7ff80d4f998c
    - familySupportsYCBCRFormats  : c16@0:8  imp=0x7ff80d4f99a6
    - familySupportsYCBCRFormats12  : c16@0:8  imp=0x7ff80d4f99c0
    - familySupportsYCBCRFormatsPQ  : c16@0:8  imp=0x7ff80d4f99b3
    - familySupportsYCBCRFormatsXR  : c16@0:8  imp=0x7ff80d4f99cd
    - familySupportsYCBCRPackedFormats12  : c16@0:8  imp=0x7ff80d4f9b94
    - familySupportsYCBCRPackedFormatsPQ  : c16@0:8  imp=0x7ff80d4f9b87
    - familySupportsYCBCRPackedFormatsXR  : c16@0:8  imp=0x7ff80d4f9ba1
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d348624
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d34862e

## MTLDynamicLibraryContainer : NSObject

- address: 0x7ff843e13dc0  ro: 0x7ff8410f0e10
- instance size: 188  ivar start: 8  flags: 0x10
  ivar _fileMapping : @"MTLLoadedFile" @ 8 (size 8)
  ivar _device : @"<MTLDevice>" @ 16 (size 8)
  ivar _vendorData : @"NSObject<OS_dispatch_data>" @ 24 (size 8)
  ivar _reflectionData : @"NSObject<OS_dispatch_data>" @ 32 (size 8)
  ivar _exportedFunctions : @"NSArray" @ 40 (size 8)
  ivar _exportedVariables : @"NSArray" @ 48 (size 8)
  ivar _importedSymbols : @"NSArray" @ 56 (size 8)
  ivar _importedLibraries : @"NSArray" @ 64 (size 8)
  ivar _installName : @"NSString" @ 72 (size 8)
  ivar _airData : @"NSData" @ 80 (size 8)
  ivar _bitcodeOffset : Q @ 88 (size 8)
  ivar _bitcodeSize : Q @ 96 (size 8)
  ivar _airOffset : Q @ 104 (size 8)
  ivar _airSize : Q @ 112 (size 8)
  ivar _reflectionOffset : Q @ 120 (size 8)
  ivar _reflectionSize : Q @ 128 (size 8)
  ivar _airVersion : i @ 136 (size 4)
  ivar _libraryUUID : {?="key"[32C]} @ 140 (size 32)
  ivar _debugInstrumentationData : @"MTLDebugInstrumentationData" @ 176 (size 8)
  ivar _reflectionDataLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 184 (size 4)
  instance methods (8):
    - release  : Vv16@0:8  imp=0x7ff80d403b28
    - dealloc  : v16@0:8  imp=0x7ff80d403a6f
    - reflectionData  : @16@0:8  imp=0x7ff80d4042bd
    - serializeToURL:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d403c07
    - airData  : @16@0:8  imp=0x7ff80d403bda
    - initReflectionData  : v16@0:8  imp=0x7ff80d40425c
    - initWithLibrary:binaryData:device:error:  : @48@0:8^v16@24@32^@40  imp=0x7ff80d402360
    - initWithURL:device:options:error:  : @48@0:8@16@24Q32^@40  imp=0x7ff80d4025c1

## MTLDynamicLibraryDescriptorSPI : NSObject

- address: 0x7ff843e13e10  ro: 0x7ff8410f0f80
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _url : @"NSURL" @ 8 (size 8)
  ivar _library : @"<MTLLibrary>" @ 16 (size 8)
  ivar _options : Q @ 24 (size 8)
  property library : T@"<MTLLibrary>",&,N,V_library
  property url : T@"NSURL",C,N,V_url
  property options : TQ,N,V_options
  instance methods (10):
    - dealloc  : v16@0:8  imp=0x7ff80d4043f4
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4044cf
    - hash  : Q16@0:8  imp=0x7ff80d40443e
    - isEqual:  : c24@0:8@16  imp=0x7ff80d404300
    - setUrl:  : v24@0:8@16  imp=0x7ff80d40453f
    - url  : @16@0:8  imp=0x7ff80d404535
    - library  : @16@0:8  imp=0x7ff80d40454e
    - options  : Q16@0:8  imp=0x7ff80d404567
    - setLibrary:  : v24@0:8@16  imp=0x7ff80d404558
    - setOptions:  : v24@0:8Q16  imp=0x7ff80d404571

## MTLEmulationIndirectArgumentBufferLayout : _MTLIndirectArgumentBufferLayout

- address: 0x7ff843e0fe50  ro: 0x7ff8410eb318
- instance size: 160  ivar start: 16  flags: 0x0
  ivar _stride : Q @ 16 (size 8)
  ivar _alignment : Q @ 24 (size 8)
  ivar _bufferIndices : ^v @ 32 (size 8)
  ivar _textureIndices : ^v @ 40 (size 8)
  ivar _samplerIndices : ^v @ 48 (size 8)
  ivar _constantIndices : ^v @ 56 (size 8)
  ivar _constantOffsets : ^v @ 64 (size 8)
  ivar _visibleFunctionTableIndices : ^v @ 72 (size 8)
  ivar _intersectionFunctionTableIndices : ^v @ 80 (size 8)
  ivar _primitiveAccelerationStructureIndices : ^v @ 88 (size 8)
  ivar _instanceAccelerationStructureIndices : ^v @ 96 (size 8)
  ivar _bufferOffset : Q @ 104 (size 8)
  ivar _textureOffset : Q @ 112 (size 8)
  ivar _samplerOffset : Q @ 120 (size 8)
  ivar _visibleFunctionTableOffset : Q @ 128 (size 8)
  ivar _intersectionFunctionTableOffset : Q @ 136 (size 8)
  ivar _primitiveAccelerationStructureOffset : Q @ 144 (size 8)
  ivar _instanceAccelerationStructureOffset : Q @ 152 (size 8)
  property stride : TQ,R,N,V_stride
  instance methods (24):
    - dealloc  : v16@0:8  imp=0x7ff80d3d35f1
    - alignment  : Q16@0:8  imp=0x7ff80d3d3b84
    - encodedLength  : Q16@0:8  imp=0x7ff80d3d3b72
    - stride  : Q16@0:8  imp=0x7ff80d3d3bd3
    - bufferLayoutMatchesFrontEndLayout  : c16@0:8  imp=0x7ff80d3d3b6a
    - constantOffsetAtIndex:  : Q24@0:8Q16  imp=0x7ff80d3d3bc1
    - hashMask  : I16@0:8  imp=0x7ff80d3d3bab
    - hashOffset  : I16@0:8  imp=0x7ff80d3d3ba0
    - hashSignature  : I16@0:8  imp=0x7ff80d3d3bb6
    - hashValue  : I16@0:8  imp=0x7ff80d3d3b95
    - initWithStructType:  : @24@0:8@16  imp=0x7ff80d3d3293
    - offsetForBuffer:  : Q24@0:8Q16  imp=0x7ff80d3d38c3
    - offsetForConstant:  : Q24@0:8Q16  imp=0x7ff80d3d39c3
    - offsetForInstanceAccelerationStructure:  : Q24@0:8Q16  imp=0x7ff80d3d3b16
    - offsetForIntersectionFunctionTable:  : Q24@0:8Q16  imp=0x7ff80d3d3a6e
    - offsetForPrimitiveAccelerationStructure:  : Q24@0:8Q16  imp=0x7ff80d3d3ac2
    - offsetForSampler:  : Q24@0:8Q16  imp=0x7ff80d3d396f
    - offsetForTexture:  : Q24@0:8Q16  imp=0x7ff80d3d391b
    - offsetForVisibleFunctionTable:  : Q24@0:8Q16  imp=0x7ff80d3d3a1a
    - uniqueIdentifierForComputePipelineAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ff80d3d389f
    - uniqueIdentifierForRenderPipelineAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ff80d3d387b
    - uniqueIdentifierForSamplerAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ff80d3d3836
    - uniqueIdentifierForTextureAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ff80d3d37f1
    - virtualAddressForBufferAtIndex:inIndirectArgumentBuffer:atOffset:  : ^v40@0:8Q16@24Q32  imp=0x7ff80d3d37ab

## MTLFunctionConstant : NSObject

- address: 0x7ff843e110c0  ro: 0x7ff841102680
- instance size: 8  ivar start: 8  flags: 0x0
  property name : T@"NSString",R,D
  property type : TQ,R,D
  property index : TQ,R,D
  property required : Tc,R,D
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d36e57c
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d36e586

## MTLFunctionConstantInternal : MTLFunctionConstant

- address: 0x7ff843e10440  ro: 0x7ff841102798
- instance size: 33  ivar start: 8  flags: 0x10
  ivar _name : @"NSString" @ 8 (size 8)
  ivar _type : Q @ 16 (size 8)
  ivar _index : Q @ 24 (size 8)
  ivar _required : c @ 32 (size 1)
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff80d372d44
    - description  : @16@0:8  imp=0x7ff80d487e5f
    - name  : @16@0:8  imp=0x7ff80d3702e3
    - type  : Q16@0:8  imp=0x7ff80d36eb84
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d487cb6
    - index  : Q16@0:8  imp=0x7ff80d36eb65
    - initWithName:type:index:required:  : @44@0:8@16Q24Q32c40  imp=0x7ff80d36e5f1
    - required  : c16@0:8  imp=0x7ff80d3702f6

## MTLFunctionConstantValues : NSObject

- address: 0x7ff843e110e8  ro: 0x7ff8410f0a18
- instance size: 8  ivar start: 8  flags: 0x0
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d36a486
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d36a490

## MTLFunctionConstantValuesInternal : MTLFunctionConstantValues

- address: 0x7ff843e0ff40  ro: 0x7ff8410f0af8
- instance size: 16  ivar start: 8  flags: 0x10
  ivar _constantStorage : ^v @ 8 (size 8)
  instance methods (15):
    - dealloc  : v16@0:8  imp=0x7ff80d36deb4
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3ffa38
    - description  : @16@0:8  imp=0x7ff80d3ffe1b
    - hash  : Q16@0:8  imp=0x7ff80d3ffb06
    - init  : @16@0:8  imp=0x7ff80d36a4fb
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3ffb1e
    - reset  : v16@0:8  imp=0x7ff80d3ffb74
    - setConstantValue:type:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff80d36f4ca
    - setConstantValue:type:withName:  : v40@0:8r^v16Q24@32  imp=0x7ff80d3701a4
    - newConstantScriptForFunction:name:specializedName:errorMessage:  : @48@0:8@16@24@32^@40  imp=0x7ff80d3fff5a
    - constantValueWithFunctionConstant:  : r^v24@0:8@16  imp=0x7ff80d3fff42
    - newIndexedConstantArray  : @16@0:8  imp=0x7ff80d3ffc09
    - newNamedConstantArray  : @16@0:8  imp=0x7ff80d3ffbf4
    - serializedConstantDataForFunction:dataSize:errorMessage:  : ^v40@0:8@16^Q24^@32  imp=0x7ff80d36e6c4
    - setConstantValues:type:withRange:  : v48@0:8r^v16Q24{_NSRange=QQ}32  imp=0x7ff80d36dfe0

## MTLFunctionDescriptor : NSObject

- address: 0x7ff843e15f08  ro: 0x7ff84110f2c0
- instance size: 80  ivar start: 8  flags: 0x0
  ivar _private : {MTLFunctionDescriptorPrivate="name"@"NSString""specializedName"@"NSString""options"Q"constantValues"@"MTLFunctionConstantValues""binaryArchives"@"NSArray""applyFunctionConstants"c"privateFunctions"@"NSArray"} @ 8 (size 56)
  ivar _pipelineOptions : Q @ 64 (size 8)
  ivar _pluginData : @"NSDictionary" @ 72 (size 8)
  property name : T@"NSString",C,D,N
  property specializedName : T@"NSString",C,D,N
  property constantValues : T@"MTLFunctionConstantValues",C,D,N
  property options : TQ,D,N
  property binaryArchives : T@"NSArray",C,N
  instance methods (26):
    - dealloc  : v16@0:8  imp=0x7ff80d4ec4e9
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ec54f
    - description  : @16@0:8  imp=0x7ff80d4ecdbd
    - hash  : Q16@0:8  imp=0x7ff80d4ec803
    - init  : @16@0:8  imp=0x7ff80d4ec499
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4ecac8
    - name  : @16@0:8  imp=0x7ff80d4ec638
    - setName:  : v24@0:8@16  imp=0x7ff80d4ec642
    - options  : Q16@0:8  imp=0x7ff80d4ec7b0
    - pipelineOptions  : Q16@0:8  imp=0x7ff80d4ecddb
    - binaryArchives  : @16@0:8  imp=0x7ff80d4ec7c4
    - constantValues  : @16@0:8  imp=0x7ff80d4ec70b
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4ecbbb
    - pluginData  : @16@0:8  imp=0x7ff80d4ece1a
    - privateFunctions  : @16@0:8  imp=0x7ff80d4ec771
    - setApplyFunctionConstants:  : v20@0:8c16  imp=0x7ff80d4ece24
    - setBinaryArchives:  : v24@0:8@16  imp=0x7ff80d4ec7ce
    - setConstantValues:  : v24@0:8@16  imp=0x7ff80d4ec715
    - setPipelineOptions:  : v24@0:8Q16  imp=0x7ff80d4ecdd1
    - setPluginData:  : v24@0:8@16  imp=0x7ff80d4ecde5
    - setPrivateFunctions:  : v24@0:8@16  imp=0x7ff80d4ec77b
    - setOptions:  : v24@0:8Q16  imp=0x7ff80d4ec7ba
    - setSpecializedName:  : v24@0:8@16  imp=0x7ff80d4ec6af
    - specializedName  : @16@0:8  imp=0x7ff80d4ec6a5
    - applyFunctionConstants  : c16@0:8  imp=0x7ff80d4ece2d
    - hashStableWithFunction:  : {?=[32C]}24@0:8@16  imp=0x7ff80d4ec8b3
  class methods (3):
    - alloc  : @16@0:8  imp=0x7ff80d4ec447
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ec451
    - functionDescriptor  : @16@0:8  imp=0x7ff80d4ec480

## MTLFunctionReflection : NSObject

- address: 0x7ff843e10490  ro: 0x7ff841102870
- instance size: 8  ivar start: 8  flags: 0x10
  property arguments : T@"NSArray",R,D
  property bindings : T@"NSArray",R,D
  property primitiveKind : TQ,R,D
  property tags : T@"NSArray",R,D
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d487e77
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d487e81

## MTLFunctionReflectionInternal : MTLFunctionReflection

- address: 0x7ff843e11110  ro: 0x7ff8411029c8
- instance size: 56  ivar start: 8  flags: 0x0
  ivar _builtInArguments : @"NSArray" @ 8 (size 8)
  ivar _arguments : @"NSArray" @ 16 (size 8)
  ivar _bindings : @"NSArray" @ 24 (size 8)
  ivar _pluginReturnData : @"NSData" @ 32 (size 8)
  ivar _primitiveKind : Q @ 40 (size 8)
  ivar _tags : @"NSArray" @ 48 (size 8)
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff80d48839c
    - arguments  : @16@0:8  imp=0x7ff80d48842f
    - bindings  : @16@0:8  imp=0x7ff80d488440
    - builtInArguments  : @16@0:8  imp=0x7ff80d48841e
    - tags  : @16@0:8  imp=0x7ff80d488473
    - initWithArguments:argumentCount:builtInArgumentCount:globalBindings:globalBindingCount:pluginReturnData:primitiveKind:tags:tagCount:  : @72@0:8^@16I24I28^@32I40@44Q52^@60I68  imp=0x7ff80d487eec
    - initWithDevice:reflectionData:functionType:options:  : @48@0:8@16@24Q32Q40  imp=0x7ff80d4880e6
    - pluginReturnData  : @16@0:8  imp=0x7ff80d488451
    - primitiveKind  : Q16@0:8  imp=0x7ff80d488462

## MTLFunctionStitchingAttributeAlwaysInline : NSObject

- address: 0x7ff843e15fd0  ro: 0x7ff8411102f0
- instance size: 8  ivar start: 8  flags: 0x0
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (2):
    - description  : @16@0:8  imp=0x7ff80d4ee07c
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4edf8e

## MTLFunctionStitchingAttributeKernel : NSObject

- address: 0x7ff843e16020  ro: 0x7ff8411103e0
- instance size: 8  ivar start: 8  flags: 0x0
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (2):
    - description  : @16@0:8  imp=0x7ff80d4ee17e
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4ee090

## MTLFunctionStitchingBuiltinThreadPositionInGrid : NSObject

- address: 0x7ff843e16390  ro: 0x7ff8411112b8
- instance size: 8  ivar start: 8  flags: 0x0
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (5):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f05e6
    - description  : @16@0:8  imp=0x7ff80d4f0722
    - hash  : Q16@0:8  imp=0x7ff80d4f0629
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4f05f8
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4f0634

## MTLFunctionStitchingBuiltinThreadPositionInThreadgroup : NSObject

- address: 0x7ff843e163e0  ro: 0x7ff8411113a8
- instance size: 8  ivar start: 8  flags: 0x0
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (5):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f0736
    - description  : @16@0:8  imp=0x7ff80d4f0872
    - hash  : Q16@0:8  imp=0x7ff80d4f0779
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4f0748
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4f0784

## MTLFunctionStitchingEarlyReturnNode : MTLFunctionStitchingFunctionNode

- address: 0x7ff843e16480  ro: 0x7ff841111520
- instance size: 32  ivar start: 32  flags: 0x0
  property condition : T@"<MTLFunctionStitchingNode>",&,N
  instance methods (5):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f0ac3
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4f0c0b
    - condition  : @16@0:8  imp=0x7ff80d4f0b6d
    - initWithCondition:controlDependencies:  : @32@0:8@16@24  imp=0x7ff80d4f0a38
    - setCondition:  : v24@0:8@16  imp=0x7ff80d4f0b9a

## MTLFunctionStitchingFunctionNode : NSObject

- address: 0x7ff843e160c0  ro: 0x7ff8411106d8
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _name : @"NSString" @ 8 (size 8)
  ivar _arguments : @"NSArray" @ 16 (size 8)
  ivar _controlDependencies : @"NSArray" @ 24 (size 8)
  property name : T@"NSString",C,N,V_name
  property arguments : T@"NSArray",C,N,V_arguments
  property controlDependencies : T@"NSArray",C,N,V_controlDependencies
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ff80d4ee6b2
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ee4bd
    - description  : @16@0:8  imp=0x7ff80d4eeb21
    - hash  : Q16@0:8  imp=0x7ff80d4ee610
    - init  : @16@0:8  imp=0x7ff80d4ee3e8
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4ee522
    - name  : @16@0:8  imp=0x7ff80d4eeb35
    - arguments  : @16@0:8  imp=0x7ff80d4eeb4e
    - setName:  : v24@0:8@16  imp=0x7ff80d4eeb3f
    - setArguments:  : v24@0:8@16  imp=0x7ff80d4eeb58
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4ee703
    - controlDependencies  : @16@0:8  imp=0x7ff80d4eeb67
    - initWithName:arguments:controlDependencies:  : @40@0:8@16@24@32  imp=0x7ff80d4ee436
    - setControlDependencies:  : v24@0:8@16  imp=0x7ff80d4eeb71

## MTLFunctionStitchingFunctionNodeSPI : MTLFunctionStitchingFunctionNode

- address: 0x7ff843e16430  ro: 0x7ff841111478
- instance size: 33  ivar start: 32  flags: 0x0
  ivar _isEarlyReturn : c @ 32 (size 1)
  property isEarlyReturn : Tc,N,V_isEarlyReturn
  instance methods (6):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f08c4
    - hash  : Q16@0:8  imp=0x7ff80d4f09af
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4f091a
    - initWithName:arguments:controlDependencies:isEarlyReturn:  : @44@0:8@16@24@32c40  imp=0x7ff80d4f0886
    - isEarlyReturn  : c16@0:8  imp=0x7ff80d4f0a17
    - setIsEarlyReturn:  : v20@0:8c16  imp=0x7ff80d4f0a28

## MTLFunctionStitchingGraph : NSObject

- address: 0x7ff843e16110  ro: 0x7ff841110850
- instance size: 40  ivar start: 8  flags: 0x0
  ivar _functionName : @"NSString" @ 8 (size 8)
  ivar _nodes : @"NSArray" @ 16 (size 8)
  ivar _outputNode : @"MTLFunctionStitchingFunctionNode" @ 24 (size 8)
  ivar _attributes : @"NSArray" @ 32 (size 8)
  property functionName : T@"NSString",C,N,V_functionName
  property nodes : T@"NSArray",C,N,V_nodes
  property outputNode : T@"MTLFunctionStitchingFunctionNode",&,N,V_outputNode
  property attributes : T@"NSArray",C,N,V_attributes
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ff80d4eed88
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4eed12
    - description  : @16@0:8  imp=0x7ff80d4ef267
    - init  : @16@0:8  imp=0x7ff80d4eebe0
    - setAttributes:  : v24@0:8@16  imp=0x7ff80d4ef2c1
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4eede0
    - functionName  : @16@0:8  imp=0x7ff80d4ef27b
    - setFunctionName:  : v24@0:8@16  imp=0x7ff80d4ef285
    - attributes  : @16@0:8  imp=0x7ff80d4ef2b7
    - nodes  : @16@0:8  imp=0x7ff80d4ef294
    - setNodes:  : v24@0:8@16  imp=0x7ff80d4ef29e
    - initWithFunctionName:nodes:outputNode:attributes:  : @48@0:8@16@24@32@40  imp=0x7ff80d4eec4d
    - outputNode  : @16@0:8  imp=0x7ff80d4ef2ad
    - setOutputNode:  : v24@0:8@16  imp=0x7ff80d4eeb80

## MTLFunctionStitchingGraphSPI : MTLFunctionStitchingGraph

- address: 0x7ff843e164d0  ro: 0x7ff8411115b0
- instance size: 40  ivar start: 40  flags: 0x0
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f0ed1

## MTLFunctionStitchingInputBuffer : NSObject

- address: 0x7ff843e161b0  ro: 0x7ff841110b88
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _bindIndex : Q @ 8 (size 8)
  property bindIndex : TQ,N,V_bindIndex
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ef742
    - description  : @16@0:8  imp=0x7ff80d4ef91f
    - hash  : Q16@0:8  imp=0x7ff80d4ef7e0
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4ef778
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4ef80e
    - bindIndex  : Q16@0:8  imp=0x7ff80d4ef933
    - initWithBindIndex:  : @24@0:8Q16  imp=0x7ff80d4ef70a
    - setBindIndex:  : v24@0:8Q16  imp=0x7ff80d4ef93d

## MTLFunctionStitchingInputBufferAddress : NSObject

- address: 0x7ff843e16200  ro: 0x7ff841110d10
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _dereference : c @ 8 (size 1)
  ivar _bindIndex : Q @ 16 (size 8)
  ivar _byteOffset : Q @ 24 (size 8)
  property byteOffset : TQ,N,V_byteOffset
  property dereference : Tc,N,V_dereference
  property bindIndex : TQ,N,V_bindIndex
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (13):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ef9a0
    - description  : @16@0:8  imp=0x7ff80d4efca3
    - hash  : Q16@0:8  imp=0x7ff80d4efabc
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4efa05
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4efb34
    - setDereference:  : v20@0:8c16  imp=0x7ff80d4efce9
    - bindIndex  : Q16@0:8  imp=0x7ff80d4efcb7
    - byteOffset  : Q16@0:8  imp=0x7ff80d4efccb
    - dereference  : c16@0:8  imp=0x7ff80d4efcdf
    - initWithBindIndex:  : @24@0:8Q16  imp=0x7ff80d4ef947
    - initWithBindIndex:byteOffset:dereference:  : @36@0:8Q16Q24c32  imp=0x7ff80d4ef98b
    - setBindIndex:  : v24@0:8Q16  imp=0x7ff80d4efcc1
    - setByteOffset:  : v24@0:8Q16  imp=0x7ff80d4efcd5

## MTLFunctionStitchingInputImageblock : NSObject

- address: 0x7ff843e16340  ro: 0x7ff8411111b0
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _bindIndex : Q @ 8 (size 8)
  property bindIndex : TQ,N,V_bindIndex
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f03e1
    - description  : @16@0:8  imp=0x7ff80d4f05be
    - hash  : Q16@0:8  imp=0x7ff80d4f047f
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4f0417
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4f04ad
    - bindIndex  : Q16@0:8  imp=0x7ff80d4f05d2
    - initWithBindIndex:  : @24@0:8Q16  imp=0x7ff80d4f03a9
    - setBindIndex:  : v24@0:8Q16  imp=0x7ff80d4f05dc

## MTLFunctionStitchingInputNode : NSObject

- address: 0x7ff843e16070  ro: 0x7ff841110550
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _argumentIndex : Q @ 8 (size 8)
  property argumentIndex : TQ,N,V_argumentIndex
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ee1ca
    - description  : @16@0:8  imp=0x7ff80d4ee3c0
    - hash  : Q16@0:8  imp=0x7ff80d4ee281
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4ee219
    - argumentIndex  : Q16@0:8  imp=0x7ff80d4ee3d4
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4ee2af
    - initWithArgumentIndex:  : @24@0:8Q16  imp=0x7ff80d4ee192
    - setArgumentIndex:  : v24@0:8Q16  imp=0x7ff80d4ee3de

## MTLFunctionStitchingInputSampler : NSObject

- address: 0x7ff843e162a0  ro: 0x7ff841110f60
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _bindIndex : Q @ 8 (size 8)
  property bindIndex : TQ,N,V_bindIndex
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4eff67
    - description  : @16@0:8  imp=0x7ff80d4f0144
    - hash  : Q16@0:8  imp=0x7ff80d4f0005
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4eff9d
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4f0033
    - bindIndex  : Q16@0:8  imp=0x7ff80d4f0158
    - initWithBindIndex:  : @24@0:8Q16  imp=0x7ff80d4eff2f
    - setBindIndex:  : v24@0:8Q16  imp=0x7ff80d4f0162

## MTLFunctionStitchingInputTexture : NSObject

- address: 0x7ff843e16250  ro: 0x7ff841110e38
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _bindIndex : Q @ 8 (size 8)
  property bindIndex : TQ,N,V_bindIndex
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4efd2a
    - description  : @16@0:8  imp=0x7ff80d4eff07
    - hash  : Q16@0:8  imp=0x7ff80d4efdc8
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4efd60
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4efdf6
    - bindIndex  : Q16@0:8  imp=0x7ff80d4eff1b
    - initWithBindIndex:  : @24@0:8Q16  imp=0x7ff80d4efcf2
    - setBindIndex:  : v24@0:8Q16  imp=0x7ff80d4eff25

## MTLFunctionStitchingInputThreadgroup : NSObject

- address: 0x7ff843e162f0  ro: 0x7ff841111088
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _bindIndex : Q @ 8 (size 8)
  property bindIndex : TQ,N,V_bindIndex
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f01a4
    - description  : @16@0:8  imp=0x7ff80d4f0381
    - hash  : Q16@0:8  imp=0x7ff80d4f0242
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4f01da
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4f0270
    - bindIndex  : Q16@0:8  imp=0x7ff80d4f0395
    - initWithBindIndex:  : @24@0:8Q16  imp=0x7ff80d4f016c
    - setBindIndex:  : v24@0:8Q16  imp=0x7ff80d4f039f

## MTLFunctionVariant : NSObject

- address: 0x7ff843e11138  ro: 0x7ff841104160
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _inputInfo : ^v @ 8 (size 8)
  ivar _inputInfoSize : Q @ 16 (size 8)
  ivar _debugInstrumentationData : @"NSObject<OS_dispatch_data>" @ 24 (size 8)
  property debugInstrumentationData : T@"NSObject<OS_dispatch_data>",N,V_debugInstrumentationData
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff80d36eb9a
    - debugInstrumentationData  : @16@0:8  imp=0x7ff80d49adff
    - setDebugInstrumentationData:  : v24@0:8@16  imp=0x7ff80d49adb7
    - initWithCompilerOutput:  : @24@0:8@16  imp=0x7ff80d3660db
    - inputInfoAndSize:  : r^v24@0:8^Q16  imp=0x7ff80d3661b8
    - outputInfoAndSize:  : r^v24@0:8^Q16  imp=0x7ff80d49adea
    - setInputInfo:size:  : v32@0:8r^v16Q24  imp=0x7ff80d366119
    - setOutputInfo:size:  : v32@0:8r^v16Q24  imp=0x7ff80d49adf9

## MTLGPUBVHBuilder : MTLBVHBuilder

- address: 0x7ff843e130f0  ro: 0x7ff8410ea738
- instance size: 752  ivar start: 8  flags: 0x4
  ivar _device : @"<MTLDevice>" @ 8 (size 8)
  ivar _threadgroupSize : I @ 16 (size 4)
  ivar _batchSize : I @ 20 (size 4)
  ivar _batchThreshold : I @ 24 (size 4)
  ivar _binningTGSize : I @ 28 (size 4)
  ivar _spatialBinningTGSize : I @ 32 (size 4)
  ivar _splitTGSize : I @ 36 (size 4)
  ivar _dispatchBinsTGSize : I @ 40 (size 4)
  ivar _dispatchBinsSmallTGSize : I @ 44 (size 4)
  ivar _supportsDispatchThreadsWithIndirectBuffer : c @ 48 (size 1)
  ivar _library : @"<MTLLibrary>" @ 56 (size 8)
  ivar _pipelineCache : {PipelineCache<PipelineKey>="map"{unordered_map<PipelineCache<PipelineKey>::HashKey, PipelineValue, PipelineCache<PipelineKey>::Hasher, std::equal_to<PipelineCache<PipelineKey>::HashKey>, std::allocator<std::pair<const PipelineCache<PipelineKey>::HashKey, PipelineValue>>>="__table_"{__hash_table<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, std::__unordered_map_hasher<PipelineCache<PipelineKey>::HashKey, std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, PipelineCache<PipelineKey>::Hasher, std::equal_to<PipelineCache<PipelineKey>::HashKey>>, std::__unordered_map_equal<PipelineCache<PipelineKey>::HashKey, std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, std::equal_to<PipelineCache<PipelineKey>::HashKey>, PipelineCache<PipelineKey>::Hasher>, std::allocator<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<PipelineCache<PipelineKey>::HashKey, std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, PipelineCache<PipelineKey>::Hasher, std::equal_to<PipelineCache<PipelineKey>::HashKey>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<PipelineCache<PipelineKey>::HashKey, std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, std::equal_to<PipelineCache<PipelineKey>::HashKey>, PipelineCache<PipelineKey>::Hasher>>="__value_"f}}}"baseThreadgroupSize"Q"createPipeline"{function<id<MTLComputePipelineState> (const PipelineKey &)>="__f_"{__value_func<id<MTLComputePipelineState> (const PipelineKey &)>="__buf_"{type="__lx"[32C]}"__f_"^v}}"_supportsSIMDReduction"B"_supportsSIMDShuffleAndFill"B"_useFastBestObjectSplit"B"_pipelineCacheLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}} @ 64 (size 112)
  ivar _maxThreadsPerThreadgroup : {?="width"Q"height"Q"depth"Q} @ 176 (size 24)
  ivar _pipelineInfos : ^{MTLGPUBVHBuilderPipelineInfo=*cc} @ 200 (size 8)
  ivar KERNEL_INDEX_DISPATCH_BINS : I @ 208 (size 4)
  ivar KERNEL_INDEX_BIN_FRAGMENTS : I @ 212 (size 4)
  ivar KERNEL_INDEX_CLEAR_BATCHES : I @ 216 (size 4)
  ivar KERNEL_INDEX_CREATE_BVH_NODES : I @ 220 (size 4)
  ivar KERNEL_INDEX_FIND_BEST_SPLIT : I @ 224 (size 4)
  ivar KERNEL_INDEX_SPLIT_FRAGMENTS : I @ 228 (size 4)
  ivar KERNEL_INDEX_BIN_FRAGMENTS_SPATIAL : I @ 232 (size 4)
  ivar KERNEL_INDEX_FIND_BEST_SPATIAL_SPLIT : I @ 236 (size 4)
  ivar KERNEL_INDEX_INITIALIZE_QUEUE : I @ 240 (size 4)
  ivar KERNEL_INDEX_INITIALIZE_DEBUG_FRAGMENT_INDICES : I @ 244 (size 4)
  ivar KERNEL_INDEX_INITIALIZE_FRAGMENT_INDICES : I @ 248 (size 4)
  ivar KERNEL_INDEX_INITIALIZE_FRAGMENTS : I @ 252 (size 4)
  ivar KERNEL_INDEX_INITIALIZE_COUNTERS : I @ 256 (size 4)
  ivar KERNEL_INDEX_INITIALIZE_BINNING_COUNTERS : I @ 260 (size 4)
  ivar KERNEL_INDEX_ENQUEUE_LEAF_NODE_SPLITS : I @ 264 (size 4)
  ivar KERNEL_INDEX_GET_POLYGON_FRAGMENTS : I @ 268 (size 4)
  ivar KERNEL_INDEX_GET_BOUNDING_BOX_FRAGMENTS : I @ 272 (size 4)
  ivar KERNEL_INDEX_GET_CURVE_FRAGMENTS : I @ 276 (size 4)
  ivar KERNEL_INDEX_WRITE_BVH_METADATA : I @ 280 (size 4)
  ivar KERNEL_INDEX_SET_COUNTERS : I @ 284 (size 4)
  ivar KERNEL_INDEX_COPY_COUNTERS : I @ 288 (size 4)
  ivar KERNEL_INDEX_DISPATCH_INDIRECT : I @ 292 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_BVH_NODE0 : I @ 296 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_PRIMITIVE_BVH : I @ 300 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH : I @ 304 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_PRIMITIVE_BVH_INNER_NODE : I @ 308 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH_INNER_NODE : I @ 312 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_TRIANGLE_BVH_LEAF_NODE : I @ 316 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_BBOX_BVH_LEAF_NODE : I @ 320 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_CURVE_BVH_LEAF_NODE : I @ 324 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_CURVE_BVH_CONTROL_POINTS : I @ 328 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH_LEAF_NODE_DEFAULT : I @ 332 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH_LEAF_NODE_USER_ID : I @ 336 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH_LEAF_NODE_INDIRECT : I @ 340 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH_RESOURCE_IDS_DEFAULT : I @ 344 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH_RESOURCE_IDS_USER_ID : I @ 348 (size 4)
  ivar KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH_RESOURCE_IDS_INDIRECT : I @ 352 (size 4)
  ivar KERNEL_INDEX_GET_COMPACTED_MTL_BVH_SIZE_32 : I @ 356 (size 4)
  ivar KERNEL_INDEX_GET_COMPACTED_MTL_BVH_SIZE_64 : I @ 360 (size 4)
  ivar KERNEL_INDEX_GET_MTL_BVH_SIZE : I @ 364 (size 4)
  ivar KERNEL_INDEX_GET_MTL_BVH_DEPTH : I @ 368 (size 4)
  ivar KERNEL_INDEX_COPY_AND_COMPACT_MTL_BVH_HEADER : I @ 372 (size 4)
  ivar KERNEL_INDEX_COPY_MTL_BVH_HEADER : I @ 376 (size 4)
  ivar KERNEL_INDEX_COPY_MTL_BVH_INNER_NODES : I @ 380 (size 4)
  ivar KERNEL_INDEX_COPY_MTL_BVH_LEAF_NODES : I @ 384 (size 4)
  ivar KERNEL_INDEX_COPY_MTL_BVH_PRIMITIVES : I @ 388 (size 4)
  ivar KERNEL_INDEX_COPY_MTL_BVH_GEOMETRIES : I @ 392 (size 4)
  ivar KERNEL_INDEX_COPY_MTL_BVH_TRANSFORMS : I @ 396 (size 4)
  ivar KERNEL_INDEX_COPY_MTL_PRIMITIVE_BVHS : I @ 400 (size 4)
  ivar KERNEL_INDEX_COPY_MTL_BVH_CONTROL_POINTS : I @ 404 (size 4)
  ivar KERNEL_INDEX_COPY_MTL_BVH_RESOURCE_IDS : I @ 408 (size 4)
  ivar KERNEL_INDEX_GET_MTL_INSTANCE_BOUNDING_BOXES_DEFAULT : I @ 412 (size 4)
  ivar KERNEL_INDEX_GET_MTL_INSTANCE_BOUNDING_BOXES_USER_ID : I @ 416 (size 4)
  ivar KERNEL_INDEX_GET_MTL_INSTANCE_BOUNDING_BOXES_INDIRECT : I @ 420 (size 4)
  ivar KERNEL_INDEX_COPY : I @ 424 (size 4)
  ivar KERNEL_INDEX_REFIT_TRIANGLE_LEAF_NODE : I @ 428 (size 4)
  ivar KERNEL_INDEX_REFIT_TRIANGLE_LEAF_NODE_IN_PLACE : I @ 432 (size 4)
  ivar KERNEL_INDEX_REFIT_BBOX_LEAF_NODE : I @ 436 (size 4)
  ivar KERNEL_INDEX_REFIT_BBOX_LEAF_NODE_IN_PLACE : I @ 440 (size 4)
  ivar KERNEL_INDEX_REFIT_CURVE_LEAF_NODE : I @ 444 (size 4)
  ivar KERNEL_INDEX_REFIT_CURVE_LEAF_NODE_IN_PLACE : I @ 448 (size 4)
  ivar KERNEL_INDEX_REFIT_CURVE_CONTROL_POINTS : I @ 452 (size 4)
  ivar KERNEL_INDEX_REFIT_CURVE_CONTROL_POINTS_IN_PLACE : I @ 456 (size 4)
  ivar KERNEL_INDEX_REFIT_INSTANCE_LEAF_NODE_DEFAULT : I @ 460 (size 4)
  ivar KERNEL_INDEX_REFIT_INSTANCE_LEAF_NODE_USER_ID : I @ 464 (size 4)
  ivar KERNEL_INDEX_REFIT_INSTANCE_LEAF_NODE_INDIRECT : I @ 468 (size 4)
  ivar KERNEL_INDEX_REFIT_INSTANCE_LEAF_NODE_DEFAULT_IN_PLACE : I @ 472 (size 4)
  ivar KERNEL_INDEX_REFIT_INSTANCE_LEAF_NODE_USER_ID_IN_PLACE : I @ 476 (size 4)
  ivar KERNEL_INDEX_REFIT_INSTANCE_LEAF_NODE_INDIRECT_IN_PLACE : I @ 480 (size 4)
  ivar KERNEL_INDEX_REFIT_INSTANCE_RESOURCE_IDS_DEFAULT : I @ 484 (size 4)
  ivar KERNEL_INDEX_REFIT_INSTANCE_RESOURCE_IDS_USER_ID : I @ 488 (size 4)
  ivar KERNEL_INDEX_REFIT_INSTANCE_RESOURCE_IDS_INDIRECT : I @ 492 (size 4)
  ivar KERNEL_INDEX_REFIT_INSTANCE_RESOURCE_IDS_DEFAULT_IN_PLACE : I @ 496 (size 4)
  ivar KERNEL_INDEX_REFIT_INSTANCE_RESOURCE_IDS_USER_ID_IN_PLACE : I @ 500 (size 4)
  ivar KERNEL_INDEX_REFIT_INSTANCE_RESOURCE_IDS_INDIRECT_IN_PLACE : I @ 504 (size 4)
  ivar KERNEL_INDEX_REFIT_INNER_NODE : I @ 508 (size 4)
  ivar KERNEL_INDEX_REFIT_INNER_NODE_IN_PLACE : I @ 512 (size 4)
  ivar KERNEL_INDEX_REFIT_GEOMETRIES : I @ 516 (size 4)
  ivar KERNEL_INDEX_REFIT_GEOMETRIES_IN_PLACE : I @ 520 (size 4)
  ivar KERNEL_INDEX_GET_SERIALIZED_MTL_BVH_SIZE : I @ 524 (size 4)
  ivar KERNEL_INDEX_GET_SERIALIZED_MTL_BVH_RAW_SIZE : I @ 528 (size 4)
  ivar KERNEL_INDEX_GET_DESERIALIZED_MTL_BVH_SIZE : I @ 532 (size 4)
  ivar KERNEL_INDEX_GET_DESERIALIZED_MTL_PRIMITIVE_BVH_SIZES : I @ 536 (size 4)
  ivar KERNEL_INDEX_WRITE_MTL_BVH_SERIALIZATION_DATA : I @ 540 (size 4)
  ivar KERNEL_INDEX_WRITE_SERIALIZED_MTL_BVH : I @ 544 (size 4)
  ivar KERNEL_INDEX_WRITE_DESERIALIZED_MTL_BVH : I @ 548 (size 4)
  ivar KERNEL_INDEX_GET_GEOMETRY_SIZE : I @ 552 (size 4)
  ivar KERNEL_INDEX_GET_GEOMETRY_PRIMITIVE_COUNT : I @ 556 (size 4)
  ivar KERNEL_INDEX_EXTRACT_MTL_BVH_PRIMITIVES : I @ 560 (size 4)
  ivar KERNEL_INDEX_WRITE_MTL_BVH_SIZES_1_1 : I @ 564 (size 4)
  ivar KERNEL_INDEX_EXTRACT_MTL_BVH_HEADER_1_1 : I @ 568 (size 4)
  ivar KERNEL_INDEX_EXTRACT_MTL_BVH_INNER_NODES : I @ 572 (size 4)
  ivar KERNEL_INDEX_EXTRACT_MTL_BVH_LEAF_NODES_1_1 : I @ 576 (size 4)
  ivar KERNEL_INDEX_EXTRACT_MTL_BVH_PRIMITIVE_NODES : I @ 580 (size 4)
  ivar KERNEL_INDEX_PATCH_SERIALIZED_MTL_BVH : I @ 584 (size 4)
  ivar KERNEL_INDEX_PATCH_DESERIALIZED_MTL_BVH : I @ 588 (size 4)
  ivar KERNEL_INDEX_EXTRACT_MTL_BVH_GEOMETRY : I @ 592 (size 4)
  ivar KERNEL_INDEX_EXTRACT_MTL_BVH_TRANSFORMS : I @ 596 (size 4)
  ivar KERNEL_INDEX_DISPATCH_INDIRECT_64 : I @ 600 (size 4)
  ivar KERNEL_INDEX_DISPATCH_BINS_WIDE : I @ 604 (size 4)
  ivar KERNEL_INDEX_MEMCPY_INDIRECT_64 : I @ 608 (size 4)
  ivar KERNEL_INDEX_BREADTH_FIRST_LAYOUT_INIT : I @ 612 (size 4)
  ivar KERNEL_INDEX_BREADTH_FIRST_LAYOUT_FINISH_ITERATION : I @ 616 (size 4)
  ivar KERNEL_INDEX_BREADTH_FIRST_LAYOUT_CLASSIFY : I @ 620 (size 4)
  ivar KERNEL_INDEX_BREADTH_FIRST_LAYOUT : I @ 624 (size 4)
  ivar KERNEL_INDEX_PREFIX_SUM : I @ 628 (size 4)
  ivar KERNEL_INDEX_PREFIX_SUM_REDUCE : I @ 632 (size 4)
  ivar KERNEL_INDEX_PREFIX_SUM_ADD : I @ 636 (size 4)
  ivar KERNEL_INDEX_COPY_FRAGMENT_INDICES : I @ 640 (size 4)
  ivar KERNEL_INDEX_WRITE_MTL_BVH_SIZES_1_0 : I @ 644 (size 4)
  ivar KERNEL_INDEX_EXTRACT_MTL_BVH_HEADER_1_0 : I @ 648 (size 4)
  ivar KERNEL_INDEX_EXTRACT_MTL_BVH_LEAF_NODES_1_0 : I @ 652 (size 4)
  ivar KERNEL_INDEX_WRITE_SERIALIZATION_DATA : I @ 656 (size 4)
  ivar KERNEL_INDEX_ENCODE_PRIMITIVE_DATA : I @ 660 (size 4)
  ivar KERNEL_INDEX_REFIT_PRIMITIVE_DATA : I @ 664 (size 4)
  ivar KERNEL_INDEX_REFIT_PRIMITIVE_DATA_IN_PLACE : I @ 668 (size 4)
  ivar KERNEL_INDEX_COPY_PRIMITIVE_DATA : I @ 672 (size 4)
  ivar KERNEL_INDEX_EXTRACT_PRIMITIVE_DATA : I @ 676 (size 4)
  ivar KERNEL_INDEX_WRITE_MTL_BVH_SIZES_1_2 : I @ 680 (size 4)
  ivar KERNEL_INDEX_EXTRACT_MTL_BVH_GEOMETRY_1_2 : I @ 684 (size 4)
  ivar KERNEL_INDEX_REFIT_HEADER : I @ 688 (size 4)
  ivar KERNEL_INDEX_REFIT_HEADER_IN_PLACE : I @ 692 (size 4)
  ivar KERNEL_INDEX_FINISH_BUILD_ITERATION : I @ 696 (size 4)
  ivar KERNEL_INDEX_THREADGROUP_BREADTH_FIRST_LAYOUT : I @ 700 (size 4)
  ivar KERNEL_INDEX_BIN_FRAGMENTS_TEMPORAL : I @ 704 (size 4)
  ivar KERNEL_INDEX_FIND_BEST_TEMPORAL_SPLIT : I @ 708 (size 4)
  ivar KERNEL_INDEX_EXTRACT_MTL_BVH_LEAF_NODES_1_3 : I @ 712 (size 4)
  ivar KERNEL_INDEX_WRITE_MTL_BVH_SIZES_1_3 : I @ 716 (size 4)
  ivar KERNEL_INDEX_SPLIT_FRAGMENTS_PREFIX_SUM : I @ 720 (size 4)
  ivar KERNEL_INDEX_ZERO_BUFFER : I @ 724 (size 4)
  ivar KERNEL_INDEX_WRITE_MTL_BVH_SIZES_1_4 : I @ 728 (size 4)
  ivar KERNEL_INDEX_WRITE_MTL_BVH_SIZES_1_5 : I @ 732 (size 4)
  ivar KERNEL_INDEX_EXTRACT_MTL_BVH_HEADER_1_4 : I @ 736 (size 4)
  ivar KERNEL_INDEX_EXTRACT_MTL_BVH_HEADER_1_5 : I @ 740 (size 4)
  ivar KERNEL_INDEX_EXTRACT_CONTROL_POINT_DATA : I @ 744 (size 4)
  ivar KERNEL_INDEX_EXTRACT_MTL_BVH_GEOMETRY_1_5 : I @ 748 (size 4)
  instance methods (86):
    - dealloc  : v16@0:8  imp=0x7ff80d3b7a05
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d3cae94
    - .cxx_construct  : @16@0:8  imp=0x7ff80d3caea5
    - initWithDevice:  : @24@0:8@16  imp=0x7ff80d3b621a
    - isCompatibleWithAccelerationStructure:  : c24@0:8{?=II}16  imp=0x7ff80d3b7ab0
    - dispatchIndirect:indirectBuffer:indirectBufferOffset:counterBuffer:counterBufferOffset:counterIndex:threadgroupDivisor:encoder:  : v80@0:8@16@24Q32@40Q48Q56Q64@72  imp=0x7ff80d3ba638
    - useResourceBufferForDescriptor:  : B24@0:8@16  imp=0x7ff80d3b7b56
    - getGenericBVHSizeForDescriptor:  : Q24@0:8@16  imp=0x7ff80d3b9bdb
    - addPrefixSumsWithEncoder:inputBuffer:inputBufferOffset:reducedBuffer:reducedBufferOffset:countBuffer:countBufferOffset:capacity:  : v80@0:8@16@24Q32@40Q48@56Q64Q72  imp=0x7ff80d3c17e4
    - buildGenericBVHWithEncoder:descriptor:outputBuffer:outputBufferOffset:scratchBuffer:scratchBufferOffset:  : v64@0:8@16@24@32Q40@48Q56  imp=0x7ff80d3c15df
    - buildGenericBVHWithEncoder:descriptor:outputBuffer:outputBufferOffset:scratchBuffer:scratchBufferOffset:primitiveCountBuffer:primitiveCountBufferOffset:  : v80@0:8@16@24@32Q40@48Q56@64Q72  imp=0x7ff80d3c0ff8
    - buildWithEncoder:descriptor:scratchBuffer:scratchBufferOffset:fragmentBuffer:fragmentBufferOffset:fragmentIndexBuffer0:fragmentIndexBuffer0Offset:nodeBuffer:nodeBufferOffset:childIndexBuffer:childIndexBufferOffset:counterBuffer:counterBufferOffset:fragmentCountBuffer:fragmentCountBufferOffset:boundsMinBuffer:boundsMinBufferOffset:boundsMaxBuffer:boundsMaxBufferOffset:boundsEndMinBuffer:boundsEndMinBufferOffset:boundsEndMaxBuffer:boundsEndMaxBufferOffset:boundsEndTimeBuffer:boundsEndTimeBufferOffset:boundsStartTimeBuffer:boundsStartTimeBufferOffset:scratchBufferOffsets:  : v248@0:8@16@24@32Q40@48Q56@64Q72@80Q88@96Q104@112Q120@128Q136@144Q152@160Q168@176Q184@192Q200@208Q216@224Q232^{ScratchBufferOffset=@QQ}240  imp=0x7ff80d3bd17f
    - copyAndCompactMTLSWBVHWithEncoder:sourceBuffer:sourceBufferOffset:toBuffer:destinationBufferOffset:destinationMTLResourceID:destinationAccelerationStructureUniqueIdentifier:  : v72@0:8@16@24Q32@40Q48{MTLResourceID=Q}56Q64  imp=0x7ff80d3c5dd1
    - copyAndCompactMTLSWBVHWithEncoder:sourceBuffer:sourceBufferOffset:toBuffer:destinationBufferOffset:destinationMTLResourceID:destinationUniqueIdentifier:  : v72@0:8@16@24Q32@40Q48{MTLResourceID=Q}56Q64  imp=0x7ff80d3c5e12
    - copyFromBuffer:sourceBufferOffset:toBuffer:destinationBufferOffset:length:encoder:  : v64@0:8@16Q24@32Q40Q48@56  imp=0x7ff80d3b9d55
    - copyMTLSWBVHWithEncoder:sourceBuffer:sourceBufferOffset:toBuffer:destinationBufferOffset:destinationMTLResourceID:destinationAccelerationStructureUniqueIdentifier:  : v72@0:8@16@24Q32@40Q48{MTLResourceID=Q}56Q64  imp=0x7ff80d3c5d7b
    - copyMTLSWBVHWithEncoder:sourceBuffer:sourceBufferOffset:toBuffer:destinationBufferOffset:destinationMTLResourceID:destinationAccelerationStructureUniqueIdentifier:compact:copyVertexData:copyPerPrimitiveData:  : v84@0:8@16@24Q32@40Q48{MTLResourceID=Q}56Q64c72c76c80  imp=0x7ff80d3c5487
    - copyMTLSWBVHWithEncoder:sourceBuffer:sourceBufferOffset:toBuffer:destinationBufferOffset:destinationMTLResourceID:destinationUniqueIdentifier:  : v72@0:8@16@24Q32@40Q48{MTLResourceID=Q}56Q64  imp=0x7ff80d3c5dbf
    - copyMTLSWBVHWithEncoder:sourceBuffer:sourceBufferOffset:toBuffer:destinationBufferOffset:destinationMTLResourceID:destinationUniqueIdentifier:compact:copyVertexData:copyPerPrimitiveData:  : v84@0:8@16@24Q32@40Q48{MTLResourceID=Q}56Q64c72c76c80  imp=0x7ff80d3c5d69
    - dispatchIndirect64:indirectBuffer:indirectBufferOffset:threadCountBuffer:threadCountBufferOffset:threadCountIndex:threadgroupDivisor:encoder:  : v80@0:8@16@24Q32@40Q48Q56Q64@72  imp=0x7ff80d3ba3b0
    - dispatchIndirect:counterBuffer:counterBufferOffset:counterIndex:threadgroupSize:encoder:  : v64@0:8@16@24Q32Q40Q48@56  imp=0x7ff80d3ba675
    - dispatchIndirect:counterBuffer:counterBufferOffset:threadgroupSize:encoder:  : v56@0:8@16@24Q32Q40@48  imp=0x7ff80d3ba733
    - dispatchIndirect:indirectBuffer:indirectBufferOffset:counterBuffer:counterBufferOffset:counterIndex:threadgroupDivisor:threadgroupSize:encoder:  : v88@0:8@16@24Q32@40Q48Q56Q64Q72@80  imp=0x7ff80d3ba5c0
    - dispatchIndirect:indirectBuffer:indirectBufferOffset:threadCountBuffer:threadCountBufferOffset:threadCountIndex:threadgroupDivisor:encoder:  : v80@0:8@16@24Q32@40Q48Q56Q64@72  imp=0x7ff80d3ba148
    - dispatchIndirect:indirectBuffer:indirectBufferOffset:threadCountBuffer:threadCountBufferOffset:threadCountIndex:threadgroupDivisor:threadgroupSize:encoder:  : v88@0:8@16@24Q32@40Q48Q56Q64Q72@80  imp=0x7ff80d3b9f26
    - encodeMTLSWBVHWithEncoder:descriptor:bvhDescriptor:outputBuffer:outputBufferOffset:genericBVHBuffer:genericBVHBufferOffset:scratchBuffer:scratchBufferOffset:accelerationStructureUniqueIdentifier:  : v96@0:8@16@24@32@40Q48@56Q64@72Q80Q88  imp=0x7ff80d3c5124
    - encodeMTLSWBVHWithEncoder:descriptor:bvhDescriptor:outputBuffer:outputBufferOffset:genericBVHBuffer:genericBVHBufferOffset:scratchBuffer:scratchBufferOffset:gpuResourceID:accelerationStructureUniqueIdentifier:  : v104@0:8@16@24@32@40Q48@56Q64@72Q80{MTLResourceID=Q}88Q96  imp=0x7ff80d3c3105
    - encodeMTLSWBVHWithEncoder:descriptor:bvhDescriptor:outputBuffer:outputBufferOffset:genericBVHBuffer:genericBVHBufferOffset:scratchBuffer:scratchBufferOffset:uniqueIdentifier:  : v96@0:8@16@24@32@40Q48@56Q64@72Q80Q88  imp=0x7ff80d3c516b
    - fastIndirectGPUMemcpyWithEncoder:indirectBuffer:indirectBufferOffset:srcBuffer:srcBufferOffset:dstBuffer:dstBufferOffset:lengthBuffer:lengthOffset:retainedResources:  : v96@0:8@16@24Q32@40Q48@56Q64@72Q80@88  imp=0x7ff80d3ba186
    - fragmentScratchSizeForDescriptor:  : Q24@0:8@16  imp=0x7ff80d3b83e3
    - fragmentTotalThreadgroupCountForDescriptor:  : Q24@0:8@16  imp=0x7ff80d3b87a0
    - getBoundingBoxFragmentsWithEncoder:descriptor:outputBuffer:outputBufferOffset:primitiveCountBuffer:primitiveCountBufferOffset:fragmentBuffer:fragmentBufferOffset:fragmentCountBuffer:fragmentCountBufferOffset:boundsMinBuffer:boundsMinBufferOffset:boundsMaxBuffer:boundsMaxBufferOffset:boundsEndMinBuffer:boundsEndMinBufferOffset:boundsEndMaxBuffer:boundsEndMaxBufferOffset:boundsEndTimeBuffer:boundsEndTimeBufferOffset:boundsStartTimeBuffer:boundsStartTimeBufferOffset:fragmentScratchBuffer:fragmentScratchBufferOffset:  : v208@0:8@16@24@32Q40@48Q56@64Q72@80Q88@96Q104@112Q120@128Q136@144Q152@160Q168@176Q184@192Q200  imp=0x7ff80d3bb622
    - getBuildScratchBufferSizeForDescriptor:  : Q24@0:8@16  imp=0x7ff80d3b8448
    - getCurveFragmentsWithEncoder:descriptor:outputBuffer:outputBufferOffset:primitiveCountBuffer:primitiveCountBufferOffset:fragmentBuffer:fragmentBufferOffset:fragmentCountBuffer:fragmentCountBufferOffset:boundsMinBuffer:boundsMinBufferOffset:boundsMaxBuffer:boundsMaxBufferOffset:boundsEndMinBuffer:boundsEndMinBufferOffset:boundsEndMaxBuffer:boundsEndMaxBufferOffset:boundsEndTimeBuffer:boundsEndTimeBufferOffset:boundsStartTimeBuffer:boundsStartTimeBufferOffset:  : v192@0:8@16@24@32Q40@48Q56@64Q72@80Q88@96Q104@112Q120@128Q136@144Q152@160Q168@176Q184  imp=0x7ff80d3bc7db
    - getEncodeMTLSWBVHScratchBufferSizeForDescriptor:bvhDescriptor:  : Q32@0:8@16@24  imp=0x7ff80d3c23c2
    - getGenericBVHSizeForDescriptor:nodeOffset:fragmentOffset:fragmentIndexOffset:childIndexOffset:  : Q56@0:8@16^Q24^Q32^Q40^Q48  imp=0x7ff80d3b9a99
    - getMTLInstanceBoundingBoxesWithEncoder:descriptor:boundingBoxBuffer:boundingBoxBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80d3c60b2
    - getMTLSWBVHSizeAndOffsetsForDescriptor:bvhDescriptor:  : {?=QQQQQQQQQQQQ}32@0:8@16@24  imp=0x7ff80d3c279a
    - getMTLSWBVHSizeForDescriptor:bvhDescriptor:  : Q32@0:8@16@24  imp=0x7ff80d3c2e28
    - getMTLSWBVHSizeForDescriptor:bvhDescriptor:refitDataOffset:innerNodeOffset:leafNodeOffset:primitiveOffset:controlPointOffset:primitiveRefitDataOffset:geometryOffset:primitiveBVHOffset:transformOffset:instancedResourceIDsOffset:  : Q112@0:8@16@24^Q32^Q40^Q48^Q56^Q64^Q72^Q80^Q88^Q96^Q104  imp=0x7ff80d3c2d53
    - getPolygonFragmentsWithEncoder:descriptor:outputBuffer:outputBufferOffset:primitiveCountBuffer:primitiveCountBufferOffset:fragmentBuffer:fragmentBufferOffset:fragmentCountBuffer:fragmentCountBufferOffset:boundsMinBuffer:boundsMinBufferOffset:boundsMaxBuffer:boundsMaxBufferOffset:boundsEndMinBuffer:boundsEndMinBufferOffset:boundsEndMaxBuffer:boundsEndMaxBufferOffset:boundsEndTimeBuffer:boundsEndTimeBufferOffset:boundsStartTimeBuffer:boundsStartTimeBufferOffset:  : v192@0:8@16@24@32Q40@48Q56@64Q72@80Q88@96Q104@112Q120@128Q136@144Q152@160Q168@176Q184  imp=0x7ff80d3ba833
    - getRefitScratchBufferSizeForDescriptor:bvhDescriptor:  : Q32@0:8@16@24  imp=0x7ff80d3c6920
    - initPipelinesWithDevice:  : v24@0:8@16  imp=0x7ff80d3b6582
    - initializeCounterBuffer:counterBuffer:counterBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d3c0e67
    - layoutNodesBreadthFirstWithEncoder:descriptor:BVHBuffer:BVHBufferOffset:counterBuffer:counterBufferOffset:nodeMappingBuffer:nodeMappingBufferOffset:levelOffsetsBuffer:levelOffsetsBufferOffset:levelCountsBuffer:levelCountsBufferOffset:scratchBuffer:scratchBufferOffset:  : v128@0:8@16@24@32Q40@48Q56@64Q72@80Q88@96Q104@112Q120  imp=0x7ff80d3c1ae5
    - maxDepthForDescriptor:  : Q24@0:8@16  imp=0x7ff80d3b7aa3
    - newGeometryBufferWithGeometryDescriptors:retainedResources:  : @32@0:8@16@24  imp=0x7ff80d3c2e5f
    - newIndirectBufferWithCapacity:withRetainedResources:indirectBufferStride:  : @40@0:8Q16@24^Q32  imp=0x7ff80d3b98e9
    - newInstanceBufferWithBVHs:retainedResources:encoder:  : @40@0:8@16@24@32  imp=0x7ff80d3c609d
    - newInstanceBufferWithBVHs:retainedResources:encoder:encodedStride:  : @48@0:8@16@24@32^Q40  imp=0x7ff80d3c5e24
    - newPrimitiveCountBufferWithEncoder:descriptor:retainedResources:  : @40@0:8@16@24@32  imp=0x7ff80d3b995c
    - newResourceBufferWithDescriptor:retainedResources:  : @32@0:8@16@24  imp=0x7ff80d3b9606
    - newResourceIDsBufferWithBVHs:retainedResources:encoder:  : @40@0:8@16@24@32  imp=0x7ff80d3c5f94
    - prefixSumWithEncoder:inputBuffer:inputBufferOffset:reducedBuffer:reducedBufferOffset:scratchBuffer:scratchBufferOffset:countBuffer:countBufferOffset:capacity:  : v96@0:8@16@24Q32@40Q48@56Q64@72Q80Q88  imp=0x7ff80d3c196a
    - refitMTLSWBVHWithEncoder:descriptor:bvhDescriptor:sourceBuffer:sourceBufferOffset:destinationBuffer:destinationBufferOffset:destinationMTLResourceID:destinationAccelerationStructureUniqueIdentifier:scratchBuffer:scratchBufferOffset:  : v104@0:8@16@24@32@40Q48@56Q64{MTLResourceID=Q}72Q80@88Q96  imp=0x7ff80d3c6978
    - refitMTLSWBVHWithEncoder:descriptor:bvhDescriptor:sourceBuffer:sourceBufferOffset:destinationBuffer:destinationBufferOffset:destinationMTLResourceID:destinationAccelerationStructureUniqueIdentifier:scratchBuffer:scratchBufferOffset:options:  : v112@0:8@16@24@32@40Q48@56Q64{MTLResourceID=Q}72Q80@88Q96Q104  imp=0x7ff80d3c81ef
    - refitMTLSWBVHWithEncoder:descriptor:bvhDescriptor:sourceBuffer:sourceBufferOffset:destinationBuffer:destinationBufferOffset:destinationMTLResourceID:destinationUniqueIdentifier:scratchBuffer:scratchBufferOffset:  : v104@0:8@16@24@32@40Q48@56Q64{MTLResourceID=Q}72Q80@88Q96  imp=0x7ff80d3c69bf
    - refitMTLSWBVHWithEncoder:descriptor:bvhDescriptor:sourceBuffer:sourceBufferOffset:destinationBuffer:destinationBufferOffset:destinationMTLResourceID:destinationUniqueIdentifier:scratchBuffer:scratchBufferOffset:options:  : v112@0:8@16@24@32@40Q48@56Q64{MTLResourceID=Q}72Q80@88Q96Q104  imp=0x7ff80d3c8ba5
    - refitPrimitiveData:inPlace:bvhDescriptor:  : v36@0:8@16B24@28  imp=0x7ff80d3c810a
    - refitVertexDataWithEncoder:descriptor:bvhDescriptor:inPlace:sourceBuffer:sourceBufferOffset:scratchBuffer:scratchBufferOffset:retainedResources:innerNodeCapacity:leafNodeCapacity:  : v100@0:8@16@24@32c40@44Q52@60Q68@76Q84Q92  imp=0x7ff80d3c69d1
    - retainedResourcesArrayWithEncoder:  : @24@0:8@16  imp=0x7ff80d3b8851
    - setCounters:numCounters:encoder:  : v40@0:8r^{CounterValue=QII}16Q24@32  imp=0x7ff80d3b9c0a
    - setGeometryBufferWithGeometryDescriptors:retainedResources:onEncoder:atIndex:  : v48@0:8@16@24@32Q40  imp=0x7ff80d3c2f60
    - setResourceBufferWithDescriptor:retainedResources:onEncoder:atIndex:  : v48@0:8@16@24@32Q40  imp=0x7ff80d3b9719
    - threadgroupPrefixSumWithEncoder:inputBuffer:inputBufferOffset:reducedBuffer:reducedBufferOffset:countBuffer:countBufferOffset:capacity:  : v80@0:8@16@24Q32@40Q48@56Q64Q72  imp=0x7ff80d3c163c
    - useSpatialSplitsForDescriptor:  : B24@0:8@16  imp=0x7ff80d3b7ac8
    - writeAccelerationStructureSerializationDataWithEncoder:BVHBuffer:BVHBufferOffset:toBuffer:offset:  : v56@0:8@16@24Q32@40Q48  imp=0x7ff80d3cac5f
    - writeBVHHeaderWithEncoder:descriptor:tmpCounterBuffer:tmpCounterBufferOffset:nodeBuffer:nodeBufferOffset:headerBuffer:headerBufferOffset:nodeOffset:fragmentOffset:fragmentIndexOffset:childIndexOffset:size:  : v120@0:8@16@24@32Q40@48Q56@64Q72Q80Q88Q96Q104Q112  imp=0x7ff80d3c0c74
    - writeCompactedMTLSWBVHSizeWithEncoder:BVHBuffer:BVHBufferOffset:toBuffer:sizeBufferOffset:sizeDataType:  : v64@0:8@16@24Q32@40Q48Q56  imp=0x7ff80d3c5315
    - writeDeserializedMTLSWBVHSizeWithEncoder:serializedBuffer:serializedBufferOffset:toBuffer:sizeBufferOffset:  : v56@0:8@16@24Q32@40Q48  imp=0x7ff80d3c8de1
    - writeDeserializedMTLSWBVHWithEncoder:BVHBuffer:BVHBufferOffset:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:accelerationStructureMTLResourceID:accelerationStructureUniqueIdentifier:  : v80@0:8@16@24Q32@40@48Q56{MTLResourceID=Q}64Q72  imp=0x7ff80d3c969c
    - writeDeserializedMTLSWBVHWithEncoder:BVHBuffer:BVHBufferOffset:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:accelerationStructureMTLResourceID:uniqueIdentifier:  : v80@0:8@16@24Q32@40@48Q56{MTLResourceID=Q}64Q72  imp=0x7ff80d3c9a33
    - writeDeserializedMTLSWPrimitiveBVHSizesWithEncoder:serializedBuffer:serializedBufferOffset:toBuffer:sizesBufferOffset:  : v56@0:8@16@24Q32@40Q48  imp=0x7ff80d3c8f44
    - writeGenericBVHStructureSizesWithEncoder:BVHBuffer:BVHBufferOffset:toBuffer:sizesBufferOffset:  : v56@0:8@16@24Q32@40Q48  imp=0x7ff80d3c9eb4
    - writeGenericBVHStructureSizesWithEncoder:version:BVHBuffer:BVHBufferOffset:toBuffer:sizesBufferOffset:  : c64@0:8@16Q24@32Q40@48Q56  imp=0x7ff80d3c9edd
    - writeGenericBVHStructureWithEncoder:BVHBuffer:BVHBufferOffset:header:headerBufferOffset:innerNodes:innerNodeBufferOffset:leafNodes:leafNodeBufferOffset:primitives:primitiveBufferOffset:geometry:geometryOffset:instanceTransform:instanceTransformOffset:controlPoints:controlPointBufferOffset:  : v152@0:8@16@24Q32@40Q48@56Q64@72Q80@88Q96@104Q112@120Q128@136Q144  imp=0x7ff80d3ca013
    - writeGenericBVHStructureWithEncoder:BVHBuffer:BVHBufferOffset:into:  : c48@0:8@16@24Q32@40  imp=0x7ff80d3ca1f6
    - writeMTLSWBVHAccelerationStructureDepthWithEncoder:BVHBuffer:BVHBufferOffset:toBuffer:sizeBufferOffset:  : v56@0:8@16@24Q32@40Q48  imp=0x7ff80d3cad81
    - writeMTLSWBVHSizeWithEncoder:BVHBuffer:BVHBufferOffset:toBuffer:sizeBufferOffset:  : v56@0:8@16@24Q32@40Q48  imp=0x7ff80d3c51b2
    - writeSerializationDataWithEncoder:BVHBuffer:BVHBufferOffset:toBuffer:destinationBufferOffset:  : v56@0:8@16@24Q32@40Q48  imp=0x7ff80d3c90e1
    - writeSerializedGeometryPrimitiveCountWithEncoder:BVHBuffer:BVHBufferOffset:toBuffer:countBufferOffset:  : v56@0:8@16@24Q32@40Q48  imp=0x7ff80d3c9ba8
    - writeSerializedGeometrySizeWithEncoder:BVHBuffer:BVHBufferOffset:toBuffer:sizeBufferOffset:  : v56@0:8@16@24Q32@40Q48  imp=0x7ff80d3c9a45
    - writeSerializedGeometryWithEncoder:BVHBuffer:BVHBufferOffset:toBuffer:geometryBufferOffset:  : v56@0:8@16@24Q32@40Q48  imp=0x7ff80d3c9d0b
    - writeSerializedMTLSWBVHRawSizeWithEncoder:BVHBuffer:BVHBufferOffset:toBuffer:sizeBufferOffset:  : v56@0:8@16@24Q32@40Q48  imp=0x7ff80d3c8ccc
    - writeSerializedMTLSWBVHSizeWithEncoder:BVHBuffer:BVHBufferOffset:toBuffer:sizeBufferOffset:  : v56@0:8@16@24Q32@40Q48  imp=0x7ff80d3c8bb7
    - writeSerializedMTLSWBVHWithEncoder:BVHBuffer:BVHBufferOffset:primitiveAccelerationStructures:toBuffer:serializedBufferOffset:  : v64@0:8@16@24Q32@40@48Q56  imp=0x7ff80d3c9287
  class methods (4):
    - supportsDevice:  : c24@0:8@16  imp=0x7ff80d3b7a84
    - breadthFirstLayoutScratchBufferSizeWithLeafNodeCapacity:  : Q24@0:8Q16  imp=0x7ff80d3c1aba
    - getMaxAccelerationStructureTraversalDepth:  : Q24@0:8Q16  imp=0x7ff80d3cad74
    - prefixSumScratchBufferSizeWithCapacity:  : Q24@0:8Q16  imp=0x7ff80d3c160a

## MTLGenericBVHBufferSizesSPI : NSObject

- address: 0x7ff843e14cc0  ro: 0x7ff8410fd0e8
- instance size: 80  ivar start: 8  flags: 0x0
  ivar _version : Q @ 8 (size 8)
  ivar _headerBufferSize : Q @ 16 (size 8)
  ivar _innerNodeBufferSize : Q @ 24 (size 8)
  ivar _leafNodeBufferSize : Q @ 32 (size 8)
  ivar _primitiveBufferSize : Q @ 40 (size 8)
  ivar _geometryBufferSize : Q @ 48 (size 8)
  ivar _instanceTransformBufferSize : Q @ 56 (size 8)
  ivar _perPrimitiveDataBufferSize : Q @ 64 (size 8)
  ivar _controlPointBufferSize : Q @ 72 (size 8)
  property version : TQ,R,N,V_version
  property headerBufferSize : TQ,N,V_headerBufferSize
  property innerNodeBufferSize : TQ,N,V_innerNodeBufferSize
  property leafNodeBufferSize : TQ,N,V_leafNodeBufferSize
  property primitiveBufferSize : TQ,N,V_primitiveBufferSize
  property geometryBufferSize : TQ,N,V_geometryBufferSize
  property instanceTransformBufferSize : TQ,N,V_instanceTransformBufferSize
  property perPrimitiveDataBufferSize : TQ,N,V_perPrimitiveDataBufferSize
  property controlPointBufferSize : TQ,N,V_controlPointBufferSize
  instance methods (18):
    - version  : Q16@0:8  imp=0x7ff80d46e911
    - initWithVersion:  : @24@0:8Q16  imp=0x7ff80d46e8c1
    - setInstanceTransformBufferSize:  : v24@0:8Q16  imp=0x7ff80d46e989
    - controlPointBufferSize  : Q16@0:8  imp=0x7ff80d46e9a7
    - geometryBufferSize  : Q16@0:8  imp=0x7ff80d46e96b
    - headerBufferSize  : Q16@0:8  imp=0x7ff80d46e91b
    - innerNodeBufferSize  : Q16@0:8  imp=0x7ff80d46e92f
    - instanceTransformBufferSize  : Q16@0:8  imp=0x7ff80d46e97f
    - leafNodeBufferSize  : Q16@0:8  imp=0x7ff80d46e943
    - perPrimitiveDataBufferSize  : Q16@0:8  imp=0x7ff80d46e993
    - primitiveBufferSize  : Q16@0:8  imp=0x7ff80d46e957
    - setControlPointBufferSize:  : v24@0:8Q16  imp=0x7ff80d46e9b1
    - setGeometryBufferSize:  : v24@0:8Q16  imp=0x7ff80d46e975
    - setHeaderBufferSize:  : v24@0:8Q16  imp=0x7ff80d46e925
    - setInnerNodeBufferSize:  : v24@0:8Q16  imp=0x7ff80d46e939
    - setLeafNodeBufferSize:  : v24@0:8Q16  imp=0x7ff80d46e94d
    - setPerPrimitiveDataBufferSize:  : v24@0:8Q16  imp=0x7ff80d46e99d
    - setPrimitiveBufferSize:  : v24@0:8Q16  imp=0x7ff80d46e961

## MTLGenericBVHBuffersSPI : NSObject

- address: 0x7ff843e14d10  ro: 0x7ff8410fd4b8
- instance size: 144  ivar start: 8  flags: 0x0
  ivar _version : Q @ 8 (size 8)
  ivar _headerBuffer : @"<MTLBuffer>" @ 16 (size 8)
  ivar _headerBufferOffset : Q @ 24 (size 8)
  ivar _innerNodeBuffer : @"<MTLBuffer>" @ 32 (size 8)
  ivar _innerNodeBufferOffset : Q @ 40 (size 8)
  ivar _leafNodeBuffer : @"<MTLBuffer>" @ 48 (size 8)
  ivar _leafNodeBufferOffset : Q @ 56 (size 8)
  ivar _primitiveBuffer : @"<MTLBuffer>" @ 64 (size 8)
  ivar _primitiveBufferOffset : Q @ 72 (size 8)
  ivar _geometryBuffer : @"<MTLBuffer>" @ 80 (size 8)
  ivar _geometryBufferOffset : Q @ 88 (size 8)
  ivar _instanceTransformBuffer : @"<MTLBuffer>" @ 96 (size 8)
  ivar _instanceTransformBufferOffset : Q @ 104 (size 8)
  ivar _perPrimitiveDataBuffer : @"<MTLBuffer>" @ 112 (size 8)
  ivar _perPrimitiveDataBufferOffset : Q @ 120 (size 8)
  ivar _controlPointBuffer : @"<MTLBuffer>" @ 128 (size 8)
  ivar _controlPointBufferOffset : Q @ 136 (size 8)
  property version : TQ,R,N,V_version
  property headerBuffer : T@"<MTLBuffer>",&,N,V_headerBuffer
  property headerBufferOffset : TQ,N,V_headerBufferOffset
  property innerNodeBuffer : T@"<MTLBuffer>",&,N,V_innerNodeBuffer
  property innerNodeBufferOffset : TQ,N,V_innerNodeBufferOffset
  property leafNodeBuffer : T@"<MTLBuffer>",&,N,V_leafNodeBuffer
  property leafNodeBufferOffset : TQ,N,V_leafNodeBufferOffset
  property primitiveBuffer : T@"<MTLBuffer>",&,N,V_primitiveBuffer
  property primitiveBufferOffset : TQ,N,V_primitiveBufferOffset
  property geometryBuffer : T@"<MTLBuffer>",&,N,V_geometryBuffer
  property geometryBufferOffset : TQ,N,V_geometryBufferOffset
  property instanceTransformBuffer : T@"<MTLBuffer>",&,N,V_instanceTransformBuffer
  property instanceTransformBufferOffset : TQ,N,V_instanceTransformBufferOffset
  property perPrimitiveDataBuffer : T@"<MTLBuffer>",&,N,V_perPrimitiveDataBuffer
  property perPrimitiveDataBufferOffset : TQ,N,V_perPrimitiveDataBufferOffset
  property controlPointBuffer : T@"<MTLBuffer>",&,N,V_controlPointBuffer
  property controlPointBufferOffset : TQ,N,V_controlPointBufferOffset
  instance methods (35):
    - init  : @16@0:8  imp=0x7ff80d46e9bb
    - version  : Q16@0:8  imp=0x7ff80d46ea35
    - primitiveBuffer  : @16@0:8  imp=0x7ff80d46eac6
    - innerNodeBuffer  : @16@0:8  imp=0x7ff80d46ea6c
    - controlPointBuffer  : @16@0:8  imp=0x7ff80d46eb7a
    - controlPointBufferOffset  : Q16@0:8  imp=0x7ff80d46eb96
    - geometryBuffer  : @16@0:8  imp=0x7ff80d46eaf3
    - geometryBufferOffset  : Q16@0:8  imp=0x7ff80d46eb0c
    - headerBuffer  : @16@0:8  imp=0x7ff80d46ea3f
    - headerBufferOffset  : Q16@0:8  imp=0x7ff80d46ea58
    - initWithVersion:  : @24@0:8Q16  imp=0x7ff80d46e9d2
    - innerNodeBufferOffset  : Q16@0:8  imp=0x7ff80d46ea85
    - instanceTransformBuffer  : @16@0:8  imp=0x7ff80d46eb20
    - instanceTransformBufferOffset  : Q16@0:8  imp=0x7ff80d46eb39
    - leafNodeBuffer  : @16@0:8  imp=0x7ff80d46ea99
    - leafNodeBufferOffset  : Q16@0:8  imp=0x7ff80d46eab2
    - perPrimitiveDataBuffer  : @16@0:8  imp=0x7ff80d46eb4d
    - perPrimitiveDataBufferOffset  : Q16@0:8  imp=0x7ff80d46eb66
    - primitiveBufferOffset  : Q16@0:8  imp=0x7ff80d46eadf
    - setControlPointBuffer:  : v24@0:8@16  imp=0x7ff80d46eb87
    - setControlPointBufferOffset:  : v24@0:8Q16  imp=0x7ff80d46eba3
    - setGeometryBuffer:  : v24@0:8@16  imp=0x7ff80d46eafd
    - setGeometryBufferOffset:  : v24@0:8Q16  imp=0x7ff80d46eb16
    - setHeaderBuffer:  : v24@0:8@16  imp=0x7ff80d46ea49
    - setHeaderBufferOffset:  : v24@0:8Q16  imp=0x7ff80d46ea62
    - setInnerNodeBuffer:  : v24@0:8@16  imp=0x7ff80d46ea76
    - setInnerNodeBufferOffset:  : v24@0:8Q16  imp=0x7ff80d46ea8f
    - setInstanceTransformBuffer:  : v24@0:8@16  imp=0x7ff80d46eb2a
    - setInstanceTransformBufferOffset:  : v24@0:8Q16  imp=0x7ff80d46eb43
    - setLeafNodeBuffer:  : v24@0:8@16  imp=0x7ff80d46eaa3
    - setLeafNodeBufferOffset:  : v24@0:8Q16  imp=0x7ff80d46eabc
    - setPerPrimitiveDataBuffer:  : v24@0:8@16  imp=0x7ff80d46eb57
    - setPerPrimitiveDataBufferOffset:  : v24@0:8Q16  imp=0x7ff80d46eb70
    - setPrimitiveBuffer:  : v24@0:8@16  imp=0x7ff80d46ead0
    - setPrimitiveBufferOffset:  : v24@0:8Q16  imp=0x7ff80d46eae9

## MTLHeapDescriptor : NSObject

- address: 0x7ff843e11160  ro: 0x7ff8410fef40
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _sparsePageSize : q @ 8 (size 8)
  property size : TQ,D,N
  property storageMode : TQ,D,N
  property cpuCacheMode : TQ,D,N
  property sparsePageSize : Tq,N,V_sparsePageSize
  property hazardTrackingMode : TQ,D,N
  property resourceOptions : TQ,D,N
  property type : Tq,D,N
  instance methods (3):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d480532
    - setSparsePageSize:  : v24@0:8q16  imp=0x7ff80d480544
    - sparsePageSize  : q16@0:8  imp=0x7ff80d48053a
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4804bd
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4804c7

## MTLHeapDescriptorInternal : MTLHeapDescriptor

- address: 0x7ff843e10300  ro: 0x7ff8410ff040
- instance size: 32  ivar start: 16  flags: 0x10
  ivar _private : ^{MTLHeapDescriptorPrivate=QQQqcqQQQQ} @ 16 (size 8)
  ivar _addressRanges : @"MTLResourceAddressRangeArray" @ 24 (size 8)
  property sparsePageSize : Tq,N
  property sparsePageAccessCountersEnabled : Tc,N
  instance methods (33):
    - dealloc  : v16@0:8  imp=0x7ff80d4805f4
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d480764
    - description  : @16@0:8  imp=0x7ff80d480922
    - hash  : Q16@0:8  imp=0x7ff80d480722
    - init  : @16@0:8  imp=0x7ff80d48054e
    - isEqual:  : c24@0:8@16  imp=0x7ff80d480652
    - setType:  : v24@0:8q16  imp=0x7ff80d48090d
    - type  : q16@0:8  imp=0x7ff80d4808f8
    - setSize:  : v24@0:8Q16  imp=0x7ff80d480818
    - resourceOptions  : Q16@0:8  imp=0x7ff80d480c22
    - addressRanges  : @16@0:8  imp=0x7ff80d480ecc
    - cpuCacheMode  : Q16@0:8  imp=0x7ff80d48082c
    - descriptorPrivate  : r^{MTLHeapDescriptorPrivate=QQQqcqQQQQ}16@0:8  imp=0x7ff80d480bd0
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d480936
    - hazardTrackingMode  : Q16@0:8  imp=0x7ff80d480be1
    - memoryPoolId  : Q16@0:8  imp=0x7ff80d480cc8
    - protectionOptions  : Q16@0:8  imp=0x7ff80d480c9e
    - setProtectionOptions:  : v24@0:8Q16  imp=0x7ff80d480c89
    - setResourceOptions:  : v24@0:8Q16  imp=0x7ff80d480c37
    - size  : Q16@0:8  imp=0x7ff80d480804
    - storageMode  : Q16@0:8  imp=0x7ff80d480865
    - setStorageMode:  : v24@0:8Q16  imp=0x7ff80d48087a
    - setCpuCacheMode:  : v24@0:8Q16  imp=0x7ff80d480841
    - setHazardTrackingMode:  : v24@0:8Q16  imp=0x7ff80d480bfb
    - sparsePageAccessCountersEnabled  : c16@0:8  imp=0x7ff80d4808cf
    - pinnedGPUAddress  : Q16@0:8  imp=0x7ff80d480c74
    - setAddressRanges:  : v24@0:8@16  imp=0x7ff80d480e8e
    - setMemoryPoolId:  : v24@0:8Q16  imp=0x7ff80d480cb3
    - setPinnedGPUAddress:  : v24@0:8Q16  imp=0x7ff80d480c5f
    - setSparsePageAccessCountersEnabled:  : v20@0:8c16  imp=0x7ff80d4808e4
    - setSparsePageSize:  : v24@0:8q16  imp=0x7ff80d4808ba
    - sparsePageSize  : q16@0:8  imp=0x7ff80d4808a5
    - validateWithDevice:  : c24@0:8@16  imp=0x7ff80d480cdd

## MTLIOAccelAccelerationStructure : MTLIOAccelResource

- address: 0x7ff843e12ec0  ro: 0x7ff8410e84c0
- instance size: 352  ivar start: 320  flags: 0x0
  ivar _buffer : @"MTLIOAccelBuffer<MTLBuffer>" @ 320 (size 8)
  ivar _bufferOffset : Q @ 328 (size 8)
  ivar _resourceIndex : Q @ 336 (size 8)
  ivar _descriptor : @"MTLAccelerationStructureDescriptor" @ 344 (size 8)
  property uniqueIdentifier : TQ,R,N
  property buffer : T@"MTLIOAccelBuffer<MTLBuffer>",R,N
  property bufferOffset : TQ,R,N
  property descriptor : T@"MTLAccelerationStructureDescriptor",&,N,V_descriptor
  property resourceIndex : TQ,R,N,V_resourceIndex
  property gpuResourceID : T{MTLResourceID=Q},R
  property accelerationStructureUniqueIdentifier : TQ,R,N
  property gpuHandle : TQ,R
  property size : TQ,R,N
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
  instance methods (13):
    - dealloc  : v16@0:8  imp=0x7ff80d3b4798
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff80d3b45bf
    - buffer  : @16@0:8  imp=0x7ff80d3b45c8
    - bufferOffset  : Q16@0:8  imp=0x7ff80d3b45d9
    - descriptor  : @16@0:8  imp=0x7ff80d3b4886
    - gpuHandle  : Q16@0:8  imp=0x7ff80d3b4815
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d3b4874
    - resourceIndex  : Q16@0:8  imp=0x7ff80d3b48a8
    - setDescriptor:  : v24@0:8@16  imp=0x7ff80d3b4897
    - size  : Q16@0:8  imp=0x7ff80d3b45ea
    - copyPropertiesFromBuffer:  : v24@0:8@16  imp=0x7ff80d3b4607
    - initWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ff80d3b468e
    - initWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ff80d3b470a

## MTLIOAccelBlitCommandEncoder : MTLIOAccelCommandEncoder

- address: 0x7ff843e11188  ro: 0x7ff8410e5df0
- instance size: 120  ivar start: 120  flags: 0x0
  instance methods (20):
    - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff80d37fe0b
    - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ff80d37ffa9
    - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ff80d380200
    - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ff80d37fe7f
    - fillBuffer:range:pattern4:  : v44@0:8@16{_NSRange=QQ}24I40  imp=0x7ff80d37fe8b
    - fillTexture:level:slice:region:bytes:length:  : v104@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40r^v88Q96  imp=0x7ff80d37fea0
    - fillTexture:level:slice:region:color:  : v120@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88  imp=0x7ff80d37feb5
    - fillTexture:level:slice:region:color:pixelFormat:  : v128@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88Q120  imp=0x7ff80d37ff0c
    - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ff80d37fe6d
    - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff80d37fe73
    - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ff80d37fe61
    - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff80d37fe67
    - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff80d37fe85
    - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff80d37fe79
    - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ff80d380481
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff80d38046c
    - synchronizeResource:  : v24@0:8@16  imp=0x7ff80d37fdea
    - updateFence:  : v24@0:8@16  imp=0x7ff80d37fe2c
    - waitForFence:  : v24@0:8@16  imp=0x7ff80d37fe41
    - getType  : Q16@0:8  imp=0x7ff80d37fe56

## MTLIOAccelBuffer : MTLIOAccelResource

- address: 0x7ff843e111b0  ro: 0x7ff8410f72c0
- instance size: 376  ivar start: 320  flags: 0x0
  ivar _pointer : ^v @ 320 (size 8)
  ivar _deallocator : @? @ 328 (size 8)
  ivar _masterBuffer : @"MTLIOAccelBuffer" @ 336 (size 8)
  ivar _masterHeapIndex : s @ 344 (size 2)
  ivar _masterBufferIndex : s @ 346 (size 2)
  ivar _masterBufferOffset : Q @ 352 (size 8)
  ivar _length : Q @ 360 (size 8)
  ivar _iosurface : ^{__IOSurface=} @ 368 (size 8)
  property length : TQ,R
  property contents : T^v,R,N
  property iosurface : T^{__IOSurface=},R,V_iosurface
  property allocatedSize : TQ,R
  property remoteStorageBuffer : T@"<MTLBuffer>",R
  instance methods (23):
    - dealloc  : v16@0:8  imp=0x7ff80d36d448
    - description  : @16@0:8  imp=0x7ff80d454787
    - length  : Q16@0:8  imp=0x7ff80d3671ec
    - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ff80d45512a
    - _aneIOSurface  : ^{__IOSurface=}16@0:8  imp=0x7ff80d4553f3
    - addDebugMarker:range:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff80d45511e
    - allocatedSize  : Q16@0:8  imp=0x7ff80d45479b
    - contents  : ^v16@0:8  imp=0x7ff80d36091c
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d454542
    - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ff80d45544b
    - newLinearTextureWithDescriptor:offset:bytesPerRow:bytesPerImage:  : @48@0:8@16Q24Q32Q40  imp=0x7ff80d4547e4
    - newRemoteBufferViewForDevice:  : @24@0:8@16  imp=0x7ff80d4553eb
    - remoteStorageBuffer  : @16@0:8  imp=0x7ff80d4553d3
    - removeAllDebugMarkers  : v16@0:8  imp=0x7ff80d455124
    - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ff80d4553fb
    - copyAnnotations  : ^{__CFArray=}16@0:8  imp=0x7ff80d455183
    - initStandinWithDevice:bytesNoCopy:length:deallocator:  : @48@0:8@16^v24Q32@?40  imp=0x7ff80d455323
    - initWithDevice:iosurface:args:argsSize:  : @44@0:8@16^{__IOSurface=}24^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40  imp=0x7ff80d454e43
    - initWithDevice:pointer:length:options:sysMemSize:vidMemSize:args:argsSize:deallocator:  : @84@0:8@16^v24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72@?76  imp=0x7ff80d34e04c
    - initWithDevice:pointer:length:options:sysMemSize:vidMemSize:gpuAddress:args:argsSize:deallocator:  : @92@0:8@16^v24Q32Q40Q48Q56Q64^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}72I80@?84  imp=0x7ff80d454811
    - initWithDevice:remoteStorageBuffer:args:argsSize:  : @44@0:8@16@24^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40  imp=0x7ff80d454f91
    - initWithHeap:resource:offset:length:  : @48@0:8@16@24Q32Q40  imp=0x7ff80d454ad9
    - initWithMasterBuffer:heapIndex:bufferIndex:bufferOffset:length:args:argsSize:  : @60@0:8@16s24s28Q32Q40^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}48I56  imp=0x7ff80d454c43

## MTLIOAccelCommandBuffer : _MTLCommandBuffer

- address: 0x7ff843e111d8  ro: 0x7ff8410ea958
- instance size: 736  ivar start: 672  flags: 0x0
  ivar _device : @"MTLIOAccelDevice<MTLDevice>" @ 672 (size 8)
  ivar _storage : ^{MTLIOAccelCommandBufferStorage=@^{MTLIOAccelCommandBufferStoragePool}{?=^{MTLIOAccelCommandBufferStorage}^^{MTLIOAccelCommandBufferStorage}}@***@**^{IOAccelSegmentListHeader}^{IOAccelSegmentResourceListHeader}^{IOAccelSegmentResourceDescriptorGroup}{IOAccelResourceList=[256S]^{IOAccelSegmentResourceDescriptorGroup}QQIIIIIII^?^v}@@QQ^@^{MTLIOAccelCommandBufferResourceInfo}@^@IQ^{IOAccelSegmentListShmemHeader}^{IOAccelSegmentKernelCommmandListHeader}IIiiI^{IOAccelSegmentResourceListHeader}^{IOAccelSegmentResourceDescriptorGroup}I} @ 680 (size 8)
  ivar _submitToHardwareTimeStampPointer : ^Q @ 688 (size 8)
  ivar _protectionOptions : Q @ 696 (size 8)
  ivar _scheduledCallbackBlockPtr : ^v @ 704 (size 8)
  ivar _completedCallbackBlockPtr : ^v @ 712 (size 8)
  ivar _commitAndResetSem : @"NSObject<OS_dispatch_semaphore>" @ 720 (size 8)
  ivar _purgedResources : @"NSMutableSet" @ 728 (size 8)
  property commandBufferResourceInfo : T^{MTLIOAccelCommandBufferResourceInfo=Q^I^I^I@{IOAccelResourceInfo=^{__IOSurface}b56b7b1I}},R
  property ioAccelResourceList : T^{IOAccelResourceList=[256S]^{IOAccelSegmentResourceDescriptorGroup}QQIIIIIII^?^v},R
  property device : T@"<MTLDevice>",R,V_device
  property commandBufferStorage : T^{MTLIOAccelCommandBufferStorage=@^{MTLIOAccelCommandBufferStoragePool}{?=^{MTLIOAccelCommandBufferStorage}^^{MTLIOAccelCommandBufferStorage}}@***@**^{IOAccelSegmentListHeader}^{IOAccelSegmentResourceListHeader}^{IOAccelSegmentResourceDescriptorGroup}{IOAccelResourceList=[256S]^{IOAccelSegmentResourceDescriptorGroup}QQIIIIIII^?^v}@@QQ^@^{MTLIOAccelCommandBufferResourceInfo}@^@IQ^{IOAccelSegmentListShmemHeader}^{IOAccelSegmentKernelCommmandListHeader}IIiiI^{IOAccelSegmentResourceListHeader}^{IOAccelSegmentResourceDescriptorGroup}I},R,V_storage
  instance methods (47):
    - dealloc  : v16@0:8  imp=0x7ff80d369413
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff80d3ceb8c
    - doCorruptCBSPI:  : v20@0:8i16  imp=0x7ff80d3cf4e4
    - addPurgedHeap:  : v24@0:8@16  imp=0x7ff80d3cf2a4
    - addPurgedResource:  : v24@0:8@16  imp=0x7ff80d3cf257
    - commit  : v16@0:8  imp=0x7ff80d367b76
    - device  : @16@0:8  imp=0x7ff80d35e89a
    - encodeConditionalAbortEvent:  : v24@0:8@16  imp=0x7ff80d3cf0e3
    - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ff80d3cee1d
    - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff80d3cef08
    - encodeWaitForEvent:value:timeout:  : v36@0:8@16Q24I32  imp=0x7ff80d3ceff3
    - popDebugGroup  : v16@0:8  imp=0x7ff80d3cec3e
    - protectionOptions  : Q16@0:8  imp=0x7ff80d3cf246
    - setLabel:  : v24@0:8@16  imp=0x7ff80d36a3c4
    - setProtectionOptions:  : v24@0:8Q16  imp=0x7ff80d36fe87
    - setResponsibleTaskIDs:count:  : v28@0:8r^I16I24  imp=0x7ff80d3cf5df
    - validate  : v16@0:8  imp=0x7ff80d367c47
    - _debugBytes:length:output_type:  : v36@0:8r*16Q24I32  imp=0x7ff80d3cecd5
    - growSegmentList  : v16@0:8  imp=0x7ff80d3ce9d7
    - _encodePurgedResources  : v16@0:8  imp=0x7ff80d3cf322
    - _reserveKernelCommandBufferSpace:  : ^v24@0:8Q16  imp=0x7ff80d36ff27
    - akPrivateResourceList  : @16@0:8  imp=0x7ff80d35e882
    - akResourceList  : @16@0:8  imp=0x7ff80d36ebf7
    - allocCommandBufferResourceAtIndex:  : v20@0:8I16  imp=0x7ff80d3ce943
    - beginSegment:  : v24@0:8^v16  imp=0x7ff80d3ce9ec
    - commandBufferResourceInfo  : ^{MTLIOAccelCommandBufferResourceInfo=Q^I^I^I@{IOAccelResourceInfo=^{__IOSurface}b56b7b1I}}16@0:8  imp=0x7ff80d3ce9a2
    - commandBufferStorage  : ^{MTLIOAccelCommandBufferStorage=@^{MTLIOAccelCommandBufferStoragePool}{?=^{MTLIOAccelCommandBufferStorage}^^{MTLIOAccelCommandBufferStorage}}@***@**^{IOAccelSegmentListHeader}^{IOAccelSegmentResourceListHeader}^{IOAccelSegmentResourceDescriptorGroup}{IOAccelResourceList=[256S]^{IOAccelSegmentResourceDescriptorGroup}QQIIIIIII^?^v}@@QQ^@^{MTLIOAccelCommandBufferResourceInfo}@^@IQ^{IOAccelSegmentListShmemHeader}^{IOAccelSegmentKernelCommmandListHeader}IIiiI^{IOAccelSegmentResourceListHeader}^{IOAccelSegmentResourceDescriptorGroup}I}16@0:8  imp=0x7ff80d35e871
    - commitAndReset  : v16@0:8  imp=0x7ff80d3cea19
    - commitEncoder  : v16@0:8  imp=0x7ff80d36ff21
    - didCompleteWithStartTime:endTime:error:  : v40@0:8Q16Q24@32  imp=0x7ff80d368ca4
    - encodeSubmitSleepMS:  : v20@0:8I16  imp=0x7ff80d3ceda1
    - endCurrentSegment  : v16@0:8  imp=0x7ff80d3cea04
    - getCurrentKernelCommandBufferPointer:end:  : v32@0:8^^v16^^v24  imp=0x7ff80d3ce8ed
    - getCurrentKernelCommandBufferStart:current:end:  : v40@0:8^^v16^^v24^^v32  imp=0x7ff80d3ce8b8
    - getSegmentListHeader  : ^{IOAccelSegmentListHeader=QII[0{IOAccelSegmentResourceListHeader=QIIII[0{IOAccelSegmentResourceDescriptorGroup=[6I][6Q][6S]SS}]}]}16@0:8  imp=0x7ff80d3ce96f
    - getSegmentListLockedPeerIndex:  : c24@0:8^I16  imp=0x7ff80d3cf1b7
    - getSegmentListPointerStart:current:end:  : v40@0:8^^v16^^v24^^v32  imp=0x7ff80d3ce984
    - growKernelCommandBuffer:  : v24@0:8Q16  imp=0x7ff80d3ce92b
    - initWithQueue:retainedReferences:  : @28@0:8@16c24  imp=0x7ff80d35dd51
    - initWithQueue:retainedReferences:synchronousDebugMode:  : @32@0:8@16c24c28  imp=0x7ff80d35dd66
    - ioAccelResourceList  : ^{IOAccelResourceList=[256S]^{IOAccelSegmentResourceDescriptorGroup}QQIIIIIII^?^v}16@0:8  imp=0x7ff80d3ce95a
    - kernelCommandCollectTimeStamp  : v16@0:8  imp=0x7ff80d3ceb0e
    - kprintfBytes:length:  : v32@0:8r*16Q24  imp=0x7ff80d3ced5c
    - setCurrentCommandEncoder:  : v24@0:8@16  imp=0x7ff80d35f824
    - setCurrentKernelCommandBufferPointer:  : v24@0:8^v16  imp=0x7ff80d3ce916
    - setCurrentSegmentListPointer:  : v24@0:8^v16  imp=0x7ff80d3ce9ba
    - setSegmentListLockedPeerIndex:  : v20@0:8I16  imp=0x7ff80d3cf1cf

## MTLIOAccelCommandEncoder : _MTLCommandEncoder

- address: 0x7ff843e11200  ro: 0x7ff84110f130
- instance size: 120  ivar start: 120  flags: 0x0
  instance methods (6):
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff80d36ec0f
    - endEncoding  : v16@0:8  imp=0x7ff80d367255
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d36057d
    - popDebugGroup  : v16@0:8  imp=0x7ff80d36ed02
    - setLabel:  : v24@0:8@16  imp=0x7ff80d36d36e
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ff80d35f311

## MTLIOAccelCommandQueue : _MTLCommandQueue

- address: 0x7ff843e11228  ro: 0x7ff8410fdf58
- instance size: 712  ivar start: 680  flags: 0x0
  ivar _commandQueue : ^{__IOAccelCommandQueue=} @ 680 (size 8)
  ivar _device : @"MTLIOAccelDevice<MTLDevice>" @ 688 (size 8)
  ivar _priority : Q @ 696 (size 8)
  ivar _backgroundPriority : Q @ 704 (size 8)
  property device : T@"<MTLDevice>",R,V_device
  instance methods (13):
    - dealloc  : v16@0:8  imp=0x7ff80d372b1b
    - setGPUPriority:  : c24@0:8Q16  imp=0x7ff80d36fde5
    - device  : @16@0:8  imp=0x7ff80d369bc2
    - getBackgroundGPUPriority  : Q16@0:8  imp=0x7ff80d473cb3
    - getGPUPriority  : Q16@0:8  imp=0x7ff80d473c64
    - setBackgroundGPUPriority:  : c24@0:8Q16  imp=0x7ff80d369ab4
    - setBackgroundGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ff80d473cc8
    - setCompletionQueue:  : v24@0:8@16  imp=0x7ff80d36fccd
    - setGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ff80d473c7a
    - setLabel:  : v24@0:8@16  imp=0x7ff80d34f38b
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ff80d34ea90
    - _setGPUPriority:backgroundPriority:  : c32@0:8Q16Q24  imp=0x7ff80d369b4f
    - submitCommandBuffers:count:  : v32@0:8r^@16Q24  imp=0x7ff80d36844c

## MTLIOAccelComputeCommandEncoder : MTLIOAccelCommandEncoder

- address: 0x7ff843e11250  ro: 0x7ff8410e5e80
- instance size: 120  ivar start: 120  flags: 0x0
  instance methods (22):
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff80d3825f7
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d382721
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff80d38271b
    - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ff80d3826a1
    - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ff80d38264b
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff80d382727
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d382766
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d3827fa
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d38273c
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d382751
    - updateFence:  : v24@0:8@16  imp=0x7ff80d382576
    - useHeap:  : v24@0:8@16  imp=0x7ff80d3825e2
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff80d3825d6
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff80d3825dc
    - waitForFence:  : v24@0:8@16  imp=0x7ff80d38258b
    - getType  : Q16@0:8  imp=0x7ff80d38256b
    - setEmulationTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d382621
    - bindEmulationArguments  : v16@0:8  imp=0x7ff80d3825d0
    - getBufferContentsAtIndex:  : ^v24@0:8Q16  imp=0x7ff80d3825b8
    - getComputePipelineState  : @16@0:8  imp=0x7ff80d3825a0
    - setEmulationBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80d38260c
    - setEmulationSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d382636

## MTLIOAccelDebugCommandEncoder : _MTLDebugCommandEncoder

- address: 0x7ff843e11278  ro: 0x7ff84110d5c8
- instance size: 152  ivar start: 120  flags: 0x0
  ivar _kernelCommandBufferCurrent : ^v @ 120 (size 8)
  ivar _kernelCommandBufferEnd : ^v @ 128 (size 8)
  ivar _resourceList : ^{IOAccelResourceList=[256S]^{IOAccelSegmentResourceDescriptorGroup}QQIIIIIII^?^v} @ 136 (size 8)
  ivar _api_resourceList : @"MTLResourceList" @ 144 (size 8)
  instance methods (13):
    - dealloc  : v16@0:8  imp=0x7ff80d4e0078
    - endEncoding  : v16@0:8  imp=0x7ff80d4e01c1
    - IOLogBytes:length:  : v32@0:8r*16Q24  imp=0x7ff80d4e03ef
    - IOLogResource:length:  : v24@0:8I16I20  imp=0x7ff80d4e041e
    - addAPIResource:  : v24@0:8@16  imp=0x7ff80d4e03bb
    - addDebugResourceListInfo:flag:  : I28@0:8^{IOAccelResourceInfo=^{__IOSurface}b56b7b1I}16I24  imp=0x7ff80d4e025f
    - debugBytes:length:output_type:  : v36@0:8r*16Q24I32  imp=0x7ff80d4e02c4
    - debugResourceBytes:length:output_type:  : v32@0:8I16Q20I28  imp=0x7ff80d4e0318
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ff80d4dffc3
    - kprintfBytes:length:  : v32@0:8r*16Q24  imp=0x7ff80d4e03da
    - kprintfResource:length:  : v24@0:8I16I20  imp=0x7ff80d4e0407
    - reserveKernelCommandBufferSpace:  : ^v24@0:8Q16  imp=0x7ff80d4e00d5
    - restartDebugPass  : v16@0:8  imp=0x7ff80d4e015e

## MTLIOAccelDevice : _MTLDevice

- address: 0x7ff843e112a0  ro: 0x7ff8410f80d0
- instance size: 54368  ivar start: 656  flags: 0x304
  ivar _deviceRef : ^{__IOAccelDevice=} @ 656 (size 8)
  ivar _sharedRef : ^{__IOAccelShared=} @ 664 (size 8)
  ivar _acceleratorPort : I @ 672 (size 4)
  ivar _acceleratorService : @"MTLIOAccelService" @ 680 (size 8)
  ivar _storageCreateParams : {?="segmentListShmemPool"@"MTLIOAccelDeviceShmemPool""kernelCommandShmemPool"@"MTLIOAccelDeviceShmemPool""hwResourcePools"^@"hwResourcePoolCount"I"akResourceListPool"@"MTLResourceListPool""akPrivateResourceListPool"@"MTLResourceListPool"} @ 688 (size 48)
  ivar _commandBufferStoragePool : ^{MTLIOAccelCommandBufferStoragePool={storageQueue=^{MTLIOAccelCommandBufferStorage}^^{MTLIOAccelCommandBufferStorage}}{os_unfair_lock_s=I}iAi@} @ 736 (size 8)
  ivar _configBits : I @ 744 (size 4)
  ivar _deviceBits : I @ 748 (size 4)
  ivar _textureRam : Q @ 752 (size 8)
  ivar _videoRam : Q @ 760 (size 8)
  ivar _sharedMemorySize : Q @ 768 (size 8)
  ivar _accelID : I @ 776 (size 4)
  ivar _numCommandBuffers : Ai @ 780 (size 4)
  ivar _segmentByteThreshold : Q @ 784 (size 8)
  ivar _peerGroupID : Q @ 792 (size 8)
  ivar _peerIndex : I @ 800 (size 4)
  ivar _peerCount : I @ 804 (size 4)
  ivar _peerMask : I @ 808 (size 4)
  ivar _peerConnectionsLock : @"NSLock" @ 816 (size 8)
  ivar _peerConnections : [4{?="device"@"MTLIOAccelDevice""refCount"i}] @ 824 (size 64)
  ivar _bufferHeaps : [16{MTLIOAccelBufferHeap="buffers"[64@"MTLIOAccelBuffer"]"allocators"[64{MTLRangeAllocator="elements"^{MTLRangeAllocatorElement}"numElements"I"capacity"Q"capacityIncrement"Q"defaultAlignmentMask"Q}]"allocations"[64I]"count"I}] @ 888 (size 53376)
  ivar _device_dispatch_queue : @"NSObject<OS_dispatch_queue>" @ 54264 (size 8)
  ivar _device_pool_cleanup_queue : @"NSObject<OS_dispatch_queue>" @ 54272 (size 8)
  ivar _device_pool_cleanup_source : @"NSObject<OS_dispatch_source>" @ 54280 (size 8)
  ivar _device_pool_cleanup_scheduled : B @ 54288 (size 1)
  ivar _fenceAllocatedCount : I @ 54292 (size 4)
  ivar _fenceMaximumCount : I @ 54296 (size 4)
  ivar _fenceBitmapSearchStart : I @ 54300 (size 4)
  ivar _fenceBitmapCount : I @ 54304 (size 4)
  ivar _fenceAllocationBitmap : ^Q @ 54312 (size 8)
  ivar _bufferClass : # @ 54320 (size 8)
  ivar _registryID : Q @ 54328 (size 8)
  ivar _location : Q @ 54336 (size 8)
  ivar _locationNumber : Q @ 54344 (size 8)
  ivar _maxTransferRate : Q @ 54352 (size 8)
  ivar _deviceWrapper : @"<MTLDeviceSPI>" @ 54360 (size 8)
  property hwResourcePools : T^@,R
  property hwResourcePoolCount : TI,R
  property numCommandBuffers : Ti,R,D
  property acceleratorPort : TI,R,V_acceleratorPort
  property sharedMemorySize : TQ,R
  property dedicatedMemorySize : TQ,R
  property recommendedMaxWorkingSetSize : TQ,R
  property registryID : TQ,R
  property peerGroupID : TQ,R,V_peerGroupID
  property peerIndex : TI,R,V_peerIndex
  property peerCount : TI,R,V_peerCount
  property lowPower : Tc,R,GisLowPower
  property headless : Tc,R,GisHeadless
  property removable : Tc,R,GisRemovable
  property hasUnifiedMemory : Tc,R
  property location : TQ,R,V_location
  property locationNumber : TQ,R,V_locationNumber
  property maxTransferRate : TQ,R,V_maxTransferRate
  property supportsVertexAmplification : Tc,R
  property supportPriorityBand : Tc,R
  property currentAllocatedSize : TQ,R
  property memoryInfo : T@"MTLIOMemoryInfo",R,D
  property supportLazyInitialization : Tc,R,D
  property bufferClass : T#,R
  instance methods (89):
    - dealloc  : v16@0:8  imp=0x7ff80d4582f0
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d45a443
    - maxBufferLength  : Q16@0:8  imp=0x7ff80d372a29
    - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ff80d4596e8
    - acceleratorPort  : I16@0:8  imp=0x7ff80d34df3f
    - maxTransferRate  : Q16@0:8  imp=0x7ff80d45a432
    - _deviceWrapper  : @16@0:8  imp=0x7ff80d459ae6
    - _setDeviceWrapper:  : v24@0:8@16  imp=0x7ff80d459ad2
    - currentAllocatedSize  : Q16@0:8  imp=0x7ff80d459878
    - dedicatedMemorySize  : Q16@0:8  imp=0x7ff80d36a22c
    - getSurfaceMode:width:height:forId:  : i44@0:8^Q16^I24^I32I40  imp=0x7ff80d458a0e
    - hasUnifiedMemory  : c16@0:8  imp=0x7ff80d458a5d
    - indirectArgumentBufferDecodingData  : @16@0:8  imp=0x7ff80d459750
    - isHeadless  : c16@0:8  imp=0x7ff80d369934
    - isLowPower  : c16@0:8  imp=0x7ff80d35cc9e
    - isRemovable  : c16@0:8  imp=0x7ff80d344d1a
    - location  : Q16@0:8  imp=0x7ff80d36fb40
    - locationNumber  : Q16@0:8  imp=0x7ff80d45a421
    - newAccelerationStructureWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ff80d459d5e
    - newAccelerationStructureWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ff80d459dd3
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff80d459b3b
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff80d459cc3
    - newAccelerationStructureWithSize:withDescriptor:  : @32@0:8Q16@24  imp=0x7ff80d459bd1
    - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff80d4596cd
    - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff80d459572
    - newEvent  : @16@0:8  imp=0x7ff80d4598b2
    - newEventWithOptions:  : @24@0:8q16  imp=0x7ff80d459916
    - newFence  : @16@0:8  imp=0x7ff80d34e576
    - newGLDrawable  : @16@0:8  imp=0x7ff80d4589e0
    - newIOCommandQueueWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d459f5b
    - newIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff80d45a3b9
    - newIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d45a3a7
    - newIOHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff80d459fa0
    - newIOHandleWithURL:compressionType:error:  : @40@0:8@16q24^@32  imp=0x7ff80d459f8e
    - newIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d45a0a0
    - newIndirectArgumentBufferLayoutWithStructType:  : @24@0:8@16  imp=0x7ff80d4596c5
    - newIndirectArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff80d4596df
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80d459e5d
    - newTiledTextureWithBytesNoCopy:length:deallocator:descriptor:offset:bytesPerRow:  : @64@0:8^v16Q24@?32@40Q48Q56  imp=0x7ff80d4597f1
    - newTiledTextureWithBytesNoCopy:length:descriptor:offset:bytesPerRow:  : @56@0:8^v16Q24@32Q40Q48  imp=0x7ff80d4597cd
    - newUncachedIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff80d45a3dd
    - newUncachedIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d45a3cb
    - newUncachedIOHandleWithURL:compressionType:error:  : @40@0:8@16q24^@32  imp=0x7ff80d45a1a2
    - newUncachedIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d45a2a2
    - peerCount  : I16@0:8  imp=0x7ff80d45a410
    - peerGroupID  : Q16@0:8  imp=0x7ff80d45a3ef
    - peerIndex  : I16@0:8  imp=0x7ff80d45a400
    - recommendedMaxWorkingSetSize  : Q16@0:8  imp=0x7ff80d4589bd
    - registryID  : Q16@0:8  imp=0x7ff80d34de37
    - setIndirectArgumentBufferDecodingData:  : v24@0:8@16  imp=0x7ff80d459758
    - sharedMemorySize  : Q16@0:8  imp=0x7ff80d36a21b
    - supportPriorityBand  : c16@0:8  imp=0x7ff80d45975e
    - supportsVertexAmplification  : c16@0:8  imp=0x7ff80d458dd6
    - supportsVertexAmplificationCount:  : c24@0:8Q16  imp=0x7ff80d458dde
    - memoryInfo  : @16@0:8  imp=0x7ff80d459b2b
    - hwResourcePools  : ^@16@0:8  imp=0x7ff80d458998
    - deallocBufferSubData:heapIndex:bufferIndex:bufferOffset:length:  : v48@0:8@16s24s28Q32Q40  imp=0x7ff80d459448
    - _addResource:  : v24@0:8@16  imp=0x7ff80d34e546
    - _purgeDevice  : v16@0:8  imp=0x7ff80d4588b9
    - _removeResource:  : v24@0:8@16  imp=0x7ff80d36d7ec
    - _setAcceleratorService:  : v24@0:8@16  imp=0x7ff80d3450eb
    - akPrivateResourceListPool  : @16@0:8  imp=0x7ff80d458983
    - akResourceListPool  : @16@0:8  imp=0x7ff80d458971
    - allocBufferSubDataWithLength:options:alignment:heapIndex:bufferIndex:bufferOffset:  : @64@0:8Q16Q24Q32^s40^s48^Q56  imp=0x7ff80d458e31
    - bufferClass  : #16@0:8  imp=0x7ff80d459775
    - deviceRef  : ^{__IOAccelDevice=}16@0:8  imp=0x7ff80d344f95
    - getBuiltInGPUProperties:transferRate:  : v32@0:8^Q16^Q24  imp=0x7ff80d458daa
    - getExternalGPUProperties:transferRate:  : v32@0:8^Q16^Q24  imp=0x7ff80d458b49
    - getSlottedGPUProperties:transferRate:  : v32@0:8^Q16^Q24  imp=0x7ff80d344d86
    - heapIndexWithOptions:  : s24@0:8Q16  imp=0x7ff80d458e14
    - hwResourcePoolCount  : I16@0:8  imp=0x7ff80d4589aa
    - initWithAcceleratorPort:  : @20@0:8I16  imp=0x7ff80d34456f
    - initialKernelCommandShmemSize  : I16@0:8  imp=0x7ff80d344b6e
    - initialSegmentListShmemSize  : I16@0:8  imp=0x7ff80d344be9
    - isBuiltIn  : c16@0:8  imp=0x7ff80d458a73
    - isSlotted  : c16@0:8  imp=0x7ff80d344d3d
    - kickCleanupQueue  : v16@0:8  imp=0x7ff80d369317
    - lazyInitialize  : c16@0:8  imp=0x7ff80d4585fa
    - numCommandBuffers  : i16@0:8  imp=0x7ff80d4582e0
    - releaseFenceIndex:  : v20@0:8I16  imp=0x7ff80d45960f
    - releasePeerConnection:  : v24@0:8@16  imp=0x7ff80d459a3b
    - retainPeerConnection:  : c24@0:8@16  imp=0x7ff80d459950
    - setComputePipelineStateCommandShmemSize:  : v20@0:8I16  imp=0x7ff80d45856b
    - setHwResourcePool:count:  : v28@0:8^@16i24  imp=0x7ff80d345084
    - setSegmentListShmemSize:  : v20@0:8I16  imp=0x7ff80d4584ee
    - sharedRef  : ^{__IOAccelShared=}16@0:8  imp=0x7ff80d34e4c6
    - supportLazyInitialization  : c16@0:8  imp=0x7ff80d4588a6
    - updateGPUSelectionProperties  : v16@0:8  imp=0x7ff80d344c41
    - updateResourcePoolPurgeability  : v16@0:8  imp=0x7ff80d369763

## MTLIOAccelDeviceShmem : NSObject

- address: 0x7ff843e112c8  ro: 0x7ff8410e74b0
- instance size: 65  ivar start: 8  flags: 0x0
  ivar _priv : {_MTLIOAccelDeviceShmemPrivate="pool"@"MTLIOAccelDeviceShmemPool""entry"{?="tqe_next"@"MTLIOAccelDeviceShmem""tqe_prev"^@}"time_added"Q} @ 8 (size 32)
  ivar _device : @"MTLIOAccelDevice" @ 40 (size 8)
  ivar _shmemID : I @ 48 (size 4)
  ivar _shmemSize : I @ 52 (size 4)
  ivar _virtualAddress : ^v @ 56 (size 8)
  ivar purgeable : B @ 64 (size 1)
  property virtualAddress : T^v,R,V_virtualAddress
  property shmemID : TI,R,V_shmemID
  property shmemSize : TI,R,V_shmemSize
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ff80d36de50
    - virtualAddress  : ^v16@0:8  imp=0x7ff80d3a3ddc
    - shmemID  : I16@0:8  imp=0x7ff80d3a3de6
    - initWithDevice:shmemSize:  : @28@0:8@16I24  imp=0x7ff80d35e672
    - shmemSize  : I16@0:8  imp=0x7ff80d3a3def

## MTLIOAccelDeviceShmemPool : NSObject

- address: 0x7ff843e112f0  ro: 0x7ff84110da78
- instance size: 56  ivar start: 8  flags: 0x0
  ivar _priv : {_MTLIOAccelDeviceShmemPoolPrivate="queue"{shmemPoolQueue="tqh_first"@"MTLIOAccelDeviceShmem""tqh_last"^@}"lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"count"i"shmemClass"#"device"@"MTLIOAccelDevice""shmemSize"I} @ 8 (size 48)
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ff80d4e179e
    - purge  : v16@0:8  imp=0x7ff80d4e1840
    - availableCount  : i16@0:8  imp=0x7ff80d4e1837
    - initWithDevice:resourceClass:shmemSize:options:  : @44@0:8@16#24I32@36  imp=0x7ff80d344b79
    - prune  : v16@0:8  imp=0x7ff80d4e18d1
    - setShmemSize:  : v20@0:8I16  imp=0x7ff80d36dcf0
    - shmemSize  : I16@0:8  imp=0x7ff80d4e18c8

## MTLIOAccelFence : _MTLFence

- address: 0x7ff843e11318  ro: 0x7ff8410f5890
- instance size: 36  ivar start: 24  flags: 0x0
  ivar _device : @"MTLIOAccelDevice<MTLDevice>" @ 24 (size 8)
  ivar _fenceIndex : I @ 32 (size 4)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C,D
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ff80d449fbe
    - device  : @16@0:8  imp=0x7ff80d449fad
    - initWithDevice:fenceIndex:  : @28@0:8@16I24  imp=0x7ff80d34e82c

## MTLIOAccelGLDrawable : NSObject

- address: 0x7ff843e138c0  ro: 0x7ff8410ee438
- instance size: 56  ivar start: 8  flags: 0x0
  ivar _drawableRef : ^{__IOAccelGLDrawable=} @ 8 (size 8)
  ivar _surfaceConfig : {IOAccelDrawableSurfaceConfig="window_mode"Q"width"i"height"i"sfc_width"i"sfc_height"i"config_bits"I"status_bits"I"texture_ram"Q} @ 16 (size 40)
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ff80d3f82e3
    - initWithDevice:  : @24@0:8@16  imp=0x7ff80d3f8274
    - clearDrawable  : i16@0:8  imp=0x7ff80d3f8358
    - height  : I16@0:8  imp=0x7ff80d3f833d
    - lookupIOSurfaceAtIndex:  : @24@0:8Q16  imp=0x7ff80d3f8418
    - setDrawableSurface:mode:colorDepthMode:face:level:volatile:fixedSource:scaleOptions:scaledWidth:scaledHeight:  : i60@0:8I16Q20I28I32I36I40I44I48I52I56  imp=0x7ff80d3f8366
    - setSwapInterval:limit:  : i24@0:8i16i20  imp=0x7ff80d3f8406
    - setSwapRectX:y:w:h:  : i32@0:8I16I20I24I28  imp=0x7ff80d3f83ee
    - surfaceHeight  : I16@0:8  imp=0x7ff80d3f834f
    - surfaceWidth  : I16@0:8  imp=0x7ff80d3f8346
    - width  : I16@0:8  imp=0x7ff80d3f8334
    - windowMode  : Q16@0:8  imp=0x7ff80d3f832a

## MTLIOAccelHeap : _MTLHeap

- address: 0x7ff843e11340  ro: 0x7ff84110d9c0
- instance size: 184  ivar start: 56  flags: 0x0
  ivar _resource : @"MTLIOAccelResource" @ 56 (size 8)
  ivar _device : @"MTLIOAccelDevice<MTLDevice>" @ 64 (size 8)
  ivar _allocator : {MTLRangeAllocator="elements"^{MTLRangeAllocatorElement}"numElements"I"capacity"Q"capacityIncrement"Q"defaultAlignmentMask"Q} @ 72 (size 40)
  ivar _mutex : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 112 (size 64)
  ivar _size : Q @ 176 (size 8)
  property label : T@"NSString",C,D
  property device : T@"<MTLDevice>",R
  property size : TQ,R
  property usedSize : TQ,R
  property storageMode : TQ,R,D
  property cpuCacheMode : TQ,R,D
  property currentAllocatedSize : TQ,R
  property hazardTrackingMode : TQ,R,D
  property resourceOptions : TQ,R,D
  property unfilteredResourceOptions : TQ,R,D
  property protectionOptions : TQ,R,N
  property type : Tq,R,D
  instance methods (21):
    - dealloc  : v16@0:8  imp=0x7ff80d4e0f84
    - currentAllocatedSize  : Q16@0:8  imp=0x7ff80d4e1212
    - device  : @16@0:8  imp=0x7ff80d4e0ccf
    - gpuAddress  : Q16@0:8  imp=0x7ff80d4e134f
    - maxAvailableSizeWithAlignment:  : Q24@0:8Q16  imp=0x7ff80d4e0d5a
    - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4e144a
    - newAccelerationStructureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff80d4e1582
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff80d4e1389
    - newAccelerationStructureWithSize:offset:  : @32@0:8Q16Q24  imp=0x7ff80d4e14af
    - newAccelerationStructureWithSize:offset:resourceIndex:  : @40@0:8Q16Q24Q32  imp=0x7ff80d4e16bf
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff80d4e15ec
    - protectionOptions  : Q16@0:8  imp=0x7ff80d4e136c
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff80d4e11bc
    - size  : Q16@0:8  imp=0x7ff80d4e0ce0
    - usedSize  : Q16@0:8  imp=0x7ff80d4e0cf1
    - unpinMemoryAtOffset:withLength:  : v32@0:8Q16Q24  imp=0x7ff80d4e1138
    - deallocHeapSubResource  : v16@0:8  imp=0x7ff80d4e1183
    - initWithDevice:size:options:args:argsSize:  : @52@0:8@16Q24Q32^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}40I48  imp=0x7ff80d4e0dbd
    - initWithDevice:size:options:args:argsSize:desc:  : @60@0:8@16Q24Q32^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}40I48@52  imp=0x7ff80d4e0dda
    - newSubResourceAtOffset:withLength:alignment:options:  : @48@0:8Q16Q24Q32Q40  imp=0x7ff80d4e122f
    - newSubResourceWithLength:alignment:options:offset:  : @48@0:8Q16Q24Q32^Q40  imp=0x7ff80d4e0ff6

## MTLIOAccelIOCommandBuffer : _MTLIOCommandBuffer

- address: 0x7ff843e12830  ro: 0x7ff8410e36b0
- instance size: 296  ivar start: 296  flags: 0x0
  instance methods (3):
    - setLabel:  : v24@0:8@16  imp=0x7ff80d373200
    - initWithQueue:  : @24@0:8@16  imp=0x7ff80d3731a2
    - initWithQueue:resourceList:retained:  : @36@0:8@16@24c32  imp=0x7ff80d3731d1

## MTLIOAccelIOCommandQueue : _MTLIOCommandQueue

- address: 0x7ff843e12920  ro: 0x7ff8410e3860
- instance size: 392  ivar start: 392  flags: 0x0
  instance methods (4):
    - commandBuffer  : @16@0:8  imp=0x7ff80d37348b
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ff80d3734d5
    - setLabel:  : v24@0:8@16  imp=0x7ff80d37351c
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ff80d37345c

## MTLIOAccelIOHandleCompressed : _MTLIOHandleCompressed

- address: 0x7ff843e128d0  ro: 0x7ff8410e37d0
- instance size: 56  ivar start: 56  flags: 0x0
  instance methods (2):
    - setLabel:  : v24@0:8@16  imp=0x7ff80d3733b5
    - initWithDevice:path:compressionType:error:uncached:  : @52@0:8@16r*24q32^@40c48  imp=0x7ff80d37337d

## MTLIOAccelIOHandleRaw : _MTLIOHandleRaw

- address: 0x7ff843e12880  ro: 0x7ff8410e3740
- instance size: 48  ivar start: 48  flags: 0x0
  instance methods (2):
    - setLabel:  : v24@0:8@16  imp=0x7ff80d3732d6
    - initWithDevice:path:error:uncached:  : @44@0:8@16r*24^@32c40  imp=0x7ff80d3732a7

## MTLIOAccelIndirectArgumentEncoder : _MTLIndirectArgumentEncoder

- address: 0x7ff843e11368  ro: 0x7ff8410f6950
- instance size: 40  ivar start: 40  flags: 0x0
  property encodedLength : TQ,R
  instance methods (19):
    - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ff80d4519a7
    - encodedLength  : Q16@0:8  imp=0x7ff80d4518fc
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d451929
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80d45193e
    - setIndirectCommandBuffer:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d4519bf
    - setIndirectCommandBuffers:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d451a04
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d451a9f
    - setIntersectionFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d451c6c
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d451b33
    - setIntersectionFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d451c7e
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d45197d
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d451992
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d451953
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d451968
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d451a75
    - setVisibleFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d451c48
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d451a8a
    - setVisibleFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d451c5a
    - setIndirectArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff80d451914

## MTLIOAccelIndirectCommandBuffer : MTLIOAccelResource

- address: 0x7ff843e12ce0  ro: 0x7ff8410e5cd0
- instance size: 400  ivar start: 320  flags: 0x0
  ivar _privateICBuffer : @"MTLIOAccelBuffer" @ 320 (size 8)
  ivar _maxCommandCount : Q @ 328 (size 8)
  ivar _commandBufferType : Q @ 336 (size 8)
  ivar _privateIndirectComputeEncoder : @"<MTLIndirectComputeCommandEncoder>" @ 344 (size 8)
  ivar _privateIndirectRenderEncoder : @"<MTLIndirectRenderCommandEncoder>" @ 352 (size 8)
  ivar _descriptor : @"MTLIndirectCommandBufferDescriptor" @ 360 (size 8)
  ivar _internalHeader : {MTLIndirectCommandBufferHeader="headerSize"Q"commandTypes"I"inheritPipelineState"c"inheritBuffers"c"maxVertexBufferBindCount"C"maxFragmentBufferBindCount"C"maxKernelBufferBindCount"C"maxObjectBufferBindCount"C"maxMeshBufferBindCount"C"supportRayTracing"c"supportDynamicAttributeStride"c"maxKernelThreadgroupMemoryBindCount"C"maxObjectThreadgroupMemoryBindCount"C"size"Q} @ 368 (size 32)
  property privateICBuffer : T@"MTLIOAccelBuffer",R
  property commandBufferType : TQ,R
  property descriptor : T@"MTLIndirectCommandBufferDescriptor",R
  property storageMode : TQ,R
  property size : TQ,R
  property gpuResourceID : T{MTLResourceID=Q},R
  instance methods (23):
    - dealloc  : v16@0:8  imp=0x7ff80d37fb43
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff80d37fbc7
    - isWriteComplete  : c16@0:8  imp=0x7ff80d37fccc
    - resetWithRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ff80d37fa98
    - descriptor  : @16@0:8  imp=0x7ff80d37fa0f
    - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ff80d37fc3b
    - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ff80d37fc58
    - doesAliasResource:  : c24@0:8@16  imp=0x7ff80d37fc75
    - getHeader:headerSize:  : v32@0:8^^v16^Q24  imp=0x7ff80d37fa20
    - gpuHandle  : Q16@0:8  imp=0x7ff80d37fce9
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d37fcfb
    - indirectComputeCommandAtIndex:  : @24@0:8Q16  imp=0x7ff80d37fa7b
    - indirectRenderCommandAtIndex:  : @24@0:8Q16  imp=0x7ff80d37fa5e
    - isAliasable  : c16@0:8  imp=0x7ff80d37fbf5
    - isComplete  : c16@0:8  imp=0x7ff80d37fc92
    - makeAliasable  : v16@0:8  imp=0x7ff80d37fbfd
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff80d37fc1e
    - size  : Q16@0:8  imp=0x7ff80d37fb21
    - storageMode  : Q16@0:8  imp=0x7ff80d37fa41
    - waitUntilComplete  : v16@0:8  imp=0x7ff80d37fcaf
    - privateICBuffer  : @16@0:8  imp=0x7ff80d37fbe4
    - commandBufferType  : Q16@0:8  imp=0x7ff80d37fb32
    - initWithBuffer:descriptor:maxCommandCount:  : @40@0:8@16@24Q32  imp=0x7ff80d37f7be

## MTLIOAccelIndirectComputeCommand : _MTLIndirectComputeCommand

- address: 0x7ff843e12a88  ro: 0x7ff8410e4888
- instance size: 8  ivar start: 8  flags: 0x0

## MTLIOAccelIndirectRenderCommand : _MTLIndirectRenderCommand

- address: 0x7ff843e148d8  ro: 0x7ff8410f67f0
- instance size: 8  ivar start: 8  flags: 0x0

## MTLIOAccelIntersectionFunctionTable : MTLIOAccelResource

- address: 0x7ff843e16660  ro: 0x7ff841115de8
- instance size: 328  ivar start: 320  flags: 0x0
  ivar _visibleFunctionTable : @"MTLIOAccelVisibleFunctionTable<MTLVisibleFunctionTableSPI>" @ 320 (size 8)
  property globalBuffer : T@"<MTLBuffer>",&,N
  property globalBufferOffset : TQ,N
  property visibleFunctionTable : T@"MTLIOAccelVisibleFunctionTable<MTLVisibleFunctionTableSPI>",R,N
  property gpuResourceID : T{MTLResourceID=Q},R
  property resourceIndex : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property gpuHandle : TQ,R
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
  instance methods (22):
    - dealloc  : v16@0:8  imp=0x7ff80d4f619f
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff80d4f6077
    - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80d4f62dd
    - globalBuffer  : @16@0:8  imp=0x7ff80d4f6003
    - globalBufferOffset  : Q16@0:8  imp=0x7ff80d4f603d
    - gpuHandle  : Q16@0:8  imp=0x7ff80d4f60b1
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d4f60fc
    - resourceIndex  : Q16@0:8  imp=0x7ff80d4f6094
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d4f610e
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80d4f612b
    - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d4f61e1
    - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d4f61fe
    - setGlobalBuffer:  : v24@0:8@16  imp=0x7ff80d4f6020
    - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ff80d4f605a
    - setOpaqueCurveIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d4f625f
    - setOpaqueCurveIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff80d4f6281
    - setOpaqueTriangleIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d4f621b
    - setOpaqueTriangleIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff80d4f623d
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d4f62a3
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d4f62c0
    - initWithVisibleFunctionTable:  : @24@0:8@16  imp=0x7ff80d4f6148
    - visibleFunctionTable  : @16@0:8  imp=0x7ff80d4f5ff2

## MTLIOAccelParallelRenderCommandEncoder : _MTLParallelRenderCommandEncoder

- address: 0x7ff843e11390  ro: 0x7ff8410fdd98
- instance size: 232  ivar start: 232  flags: 0x0
  instance methods (9):
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff80d4734d9
    - separateCommits  : c16@0:8  imp=0x7ff80d473628
    - endEncoding  : v16@0:8  imp=0x7ff80d47340e
    - isMemorylessRender  : c16@0:8  imp=0x7ff80d473620
    - popDebugGroup  : v16@0:8  imp=0x7ff80d47358c
    - setLabel:  : v24@0:8@16  imp=0x7ff80d47334b
    - setSeparateCommits:  : v20@0:8c16  imp=0x7ff80d473630
    - getType  : Q16@0:8  imp=0x7ff80d473615
    - initWithCommandBuffer:renderPassDescriptor:  : @32@0:8@16@24  imp=0x7ff80d473258

## MTLIOAccelPooledResource : MTLIOAccelResource

- address: 0x7ff843e113b8  ro: 0x7ff8410ec488
- instance size: 360  ivar start: 320  flags: 0x0
  ivar _priv : {_MTLIOAccelResourcePrivate="pool"@"MTLIOAccelResourcePool""entry"{?="tqe_next"@"MTLIOAccelPooledResource""tqe_prev"^@}"time_added"Q"pool_generation"I} @ 320 (size 40)

## MTLIOAccelRenderCommandEncoder : MTLIOAccelCommandEncoder

- address: 0x7ff843e113e0  ro: 0x7ff8410fcab8
- instance size: 120  ivar start: 120  flags: 0x0
  instance methods (58):
    - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ff80d46cc41
    - setDepthCleared  : v16@0:8  imp=0x7ff80d46cba3
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff80d46cc17
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d46cda3
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff80d46cd8e
    - isMemorylessRender  : c16@0:8  imp=0x7ff80d46cbaf
    - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff80d46ccf8
    - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ff80d46cce3
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff80d46cdb8
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d46caf4
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d46cb33
    - setDepthClipModeSPI:  : v24@0:8Q16  imp=0x7ff80d46cb67
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ff80d46cb09
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ff80d46cb39
    - setFragmentIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d46d02d
    - setFragmentIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d46d0c1
    - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ff80d46cde2
    - setFragmentVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d46ce30
    - setFragmentVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d46ce45
    - setMeshAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d46d6e6
    - setMeshIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d46d53d
    - setMeshIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d46d5d1
    - setObjectAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d46d528
    - setObjectIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d46d37f
    - setObjectIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d46d413
    - setStencilCleared  : v16@0:8  imp=0x7ff80d46cba9
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ff80d46cb1e
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ff80d46cb3f
    - setTileIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d46d1d6
    - setTileIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d46d26a
    - setTileVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d46ce5a
    - setTileVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d46ce6f
    - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ff80d46cdcd
    - setVertexIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d46ce84
    - setVertexIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d46cf18
    - setVertexVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d46ce06
    - setVertexVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d46ce1b
    - textureBarrier  : v16@0:8  imp=0x7ff80d46cb45
    - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ff80d46cb79
    - useHeap:  : v24@0:8@16  imp=0x7ff80d46cc11
    - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ff80d46cc53
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff80d46cc05
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff80d46cc1d
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff80d46cc0b
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff80d46cc2f
    - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ff80d46cb8e
    - getType  : Q16@0:8  imp=0x7ff80d46caec
    - getVertexBufferContentsAtIndex:  : ^v24@0:8Q16  imp=0x7ff80d46cbb7
    - bindEmulationArguments  : v16@0:8  imp=0x7ff80d46cbff
    - getFragmentBufferContentsAtIndex:  : ^v24@0:8Q16  imp=0x7ff80d46cbcf
    - getRenderPipelineState  : @16@0:8  imp=0x7ff80d46cbe7
    - initWithCommandBuffer:descriptor:  : @32@0:8@16@24  imp=0x7ff80d35f2e2
    - setEmulationFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80d46cc7a
    - setEmulationFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d46ccce
    - setEmulationFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d46cca4
    - setEmulationVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80d46cc65
    - setEmulationVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d46ccb9
    - setEmulationVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d46cc8f

## MTLIOAccelResource : _MTLResource

- address: 0x7ff843e11408  ro: 0x7ff8410fc120
- instance size: 320  ivar start: 32  flags: 0x304
  ivar _res : {_MTLIOAccelResource="vendor"(?="reserved"[4Q])"info"{IOAccelResourceInfo="iosurface"^{__IOSurface}"resourceSize"b56"iosurfaceField"b7"isRemote"b1"resourceID"I}"sharedAllocationUniqueId"Q"cachedAllocationUniqueId"Q"gpuAddress"Q"device"@"MTLIOAccelDevice<MTLDevice>""label"@"NSString""globalTraceObjectID"Q"labelTraceID"Q"resourceRef"^{__IOAccelResource}"clientSharedRO"^{IOAccelClientSharedRO}"clientSharedRW"^{IOAccelClientSharedRW}"virtualAddress"^v"options"Q"storageMode"Q"cpuCacheMode"Q"responsibleProcess"i"purgeableState"Q"purgeableAllowed"c"sharedAllocationInfo"@"MTLResourceAllocationInfo""cachedAllocationInfo"@"MTLResourceAllocationInfo""heap"@"MTLIOAccelHeap""resource"@"MTLIOAccelResource""offset"Q"length"Q"pinned"c"labelLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"remoteStorageResource"@"MTLIOAccelResource"} @ 32 (size 256)
  ivar next : @"MTLIOAccelResource" @ 288 (size 8)
  ivar prev : @"MTLIOAccelResource" @ 296 (size 8)
  ivar uniqueId : Q @ 304 (size 8)
  ivar weakDevice : @"MTLIOAccelDevice<MTLDevice>" @ 312 (size 8)
  property resourceRef : T^{__IOAccelResource=},R
  property virtualAddress : T^v,R,N
  property gpuAddress : TQ,R,N
  property resourceID : TI,R,N
  property resourceSize : TQ,R,N
  property cpuCacheMode : TQ,R
  property storageMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
  property allocatedSize : TQ,R
  property protectionOptions : TQ,R
  property heapOffset : TQ,R
  property allocationID : TQ,R
  property weakDevice : T@"MTLIOAccelDevice<MTLDevice>",R,W,VweakDevice
  property gpuHandle : TQ,R
  property responsibleProcess : Ti
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property heap : T@"<MTLHeap>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (45):
    - dealloc  : v16@0:8  imp=0x7ff80d36d5a4
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d36d7f2
    - resourceOptions  : Q16@0:8  imp=0x7ff80d45c7be
    - isWriteComplete  : c16@0:8  imp=0x7ff80d45c8d7
    - allocatedSize  : Q16@0:8  imp=0x7ff80d45d310
    - allocationID  : Q16@0:8  imp=0x7ff80d45d362
    - cpuCacheMode  : Q16@0:8  imp=0x7ff80d45c7a9
    - device  : @16@0:8  imp=0x7ff80d36dfae
    - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ff80d45d1e3
    - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ff80d45d26a
    - doesAliasResource:  : c24@0:8@16  imp=0x7ff80d45d15b
    - gpuAddress  : Q16@0:8  imp=0x7ff80d45cca5
    - gpuHandle  : Q16@0:8  imp=0x7ff80d45d374
    - hazardTrackingMode  : Q16@0:8  imp=0x7ff80d45c818
    - heap  : @16@0:8  imp=0x7ff80d45d096
    - heapOffset  : Q16@0:8  imp=0x7ff80d45d0ab
    - isAliasable  : c16@0:8  imp=0x7ff80d45d0ed
    - isComplete  : c16@0:8  imp=0x7ff80d45c8bb
    - isPurgeable  : c16@0:8  imp=0x7ff80d45c898
    - label  : @16@0:8  imp=0x7ff80d45c78f
    - makeAliasable  : v16@0:8  imp=0x7ff80d45d107
    - protectionOptions  : Q16@0:8  imp=0x7ff80d36fe44
    - responsibleProcess  : i16@0:8  imp=0x7ff80d45c872
    - setLabel:  : v24@0:8@16  imp=0x7ff80d35dc40
    - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ff80d45d33e
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff80d36f89d
    - setResponsibleProcess:  : v20@0:8i16  imp=0x7ff80d45c85e
    - storageMode  : Q16@0:8  imp=0x7ff80d36d433
    - unfilteredResourceOptions  : Q16@0:8  imp=0x7ff80d45c803
    - waitUntilComplete  : v16@0:8  imp=0x7ff80d45c8f6
    - initWithResource:  : @24@0:8@16  imp=0x7ff80d45cb26
    - virtualAddress  : ^v16@0:8  imp=0x7ff80d36092e
    - copyAnnotations  : ^{__CFArray=}16@0:8  imp=0x7ff80d45cf31
    - annotateResource:  : v24@0:8^{__CFDictionary=}16  imp=0x7ff80d45ce88
    - copyAnnotationDictionary:obj_key_name:obj_dict:  : ^{__CFDictionary=}40@0:8Q16^{__CFString=}24^{__CFDictionary=}32  imp=0x7ff80d45cd16
    - initMemoryless:descriptor:  : @32@0:8@16@24  imp=0x7ff80d45ca00
    - initStandinWithDevice:  : @24@0:8@16  imp=0x7ff80d45c90e
    - initWithDevice:options:args:argsSize:  : @44@0:8@16Q24^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40  imp=0x7ff80d34e0ea
    - initWithDevice:remoteStorageResource:options:args:argsSize:  : @52@0:8@16@24Q32^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}40I48  imp=0x7ff80d34e114
    - releaseStrongDevice  : v16@0:8  imp=0x7ff80d34e54c
    - resourceID  : I16@0:8  imp=0x7ff80d45ccb7
    - resourceRef  : ^{__IOAccelResource=}16@0:8  imp=0x7ff80d45c886
    - resourceSize  : Q16@0:8  imp=0x7ff80d45ccc8
    - retainedLabel  : @16@0:8  imp=0x7ff80d45c74e
    - weakDevice  : @16@0:8  imp=0x7ff80d45d38c

## MTLIOAccelResourcePool : NSObject

- address: 0x7ff843e11430  ro: 0x7ff8410f1810
- instance size: 92  ivar start: 8  flags: 0x0
  ivar _priv : {_MTLIOAccelResourcePoolPrivate="volatileQueue"{_MTLIOAccelResourceQueue="tqh_first"@"MTLIOAccelPooledResource""tqh_last"^@}"nonvolatileQueue"{_MTLIOAccelResourceQueue="tqh_first"@"MTLIOAccelPooledResource""tqh_last"^@}"lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"count"i} @ 8 (size 40)
  ivar _resourceClass : # @ 48 (size 8)
  ivar _device : @"MTLIOAccelDevice<MTLDevice>" @ 56 (size 8)
  ivar _resourceArgs : ^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}} @ 64 (size 8)
  ivar _resourceArgsSize : I @ 72 (size 4)
  ivar age_to_purge : Q @ 80 (size 8)
  ivar generation : I @ 88 (size 4)
  property resourceArgs : T^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}},R,V_resourceArgs
  property resourceArgsSize : TI,R,V_resourceArgsSize
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff80d405d9a
    - purge  : v16@0:8  imp=0x7ff80d405eb1
    - availableCount  : i16@0:8  imp=0x7ff80d405de9
    - initWithDevice:resourceClass:resourceArgs:resourceArgsSize:options:  : @52@0:8@16#24r^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40@44  imp=0x7ff80d344fa6
    - purgeWithLock  : v16@0:8  imp=0x7ff80d405df2
    - resourceArgs  : ^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}16@0:8  imp=0x7ff80d405ee3
    - resourceArgsSize  : I16@0:8  imp=0x7ff80d405eed
    - setResourceArgs:resourceArgsSize:  : v28@0:8r^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}16I24  imp=0x7ff80d405d26
    - updateResourcePurgeability  : B16@0:8  imp=0x7ff80d3697f2

## MTLIOAccelResourceStateCommandEncoder : MTLIOAccelCommandEncoder

- address: 0x7ff843e155a8  ro: 0x7ff841106360
- instance size: 120  ivar start: 120  flags: 0x0
  instance methods (5):
    - updateTextureMappings:mode:regions:mipLevels:slices:numRegions:  : v64@0:8@16Q24r^{?={?=QQQ}{?=QQQ}}32r^Q40r^Q48Q56  imp=0x7ff80d4c97bf
    - moveTextureMappingsFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ff80d4c97d1
    - updateTextureMapping:mode:indirectBuffer:indirectBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff80d4c97cb
    - updateTextureMapping:mode:region:mipLevel:slice:  : v96@0:8@16Q24{?={?=QQQ}{?=QQQ}}32Q80Q88  imp=0x7ff80d4c97c5
    - getType  : Q16@0:8  imp=0x7ff80d4c97d7

## MTLIOAccelService : NSObject

- address: 0x7ff843e15aa8  ro: 0x7ff84110de88
- instance size: 56  ivar start: 8  flags: 0x314
  ivar _acceleratorPort : I @ 8 (size 4)
  ivar _notifyPort : ^{IONotificationPort=} @ 16 (size 8)
  ivar _notifyObject : I @ 24 (size 4)
  ivar _weakDevice : @"MTLIOAccelDevice<MTLDeviceSPI>" @ 32 (size 8)
  ivar _deviceClass : # @ 40 (size 8)
  ivar _registryID : Q @ 48 (size 8)
  property acceleratorPort : TI,R,V_acceleratorPort
  property registryID : TQ,R,V_registryID
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff80d4e2737
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d4e2791
    - acceleratorPort  : I16@0:8  imp=0x7ff80d344558
    - registryID  : Q16@0:8  imp=0x7ff80d4e2787
    - _safeEjectCancelled  : v16@0:8  imp=0x7ff80d4e25ce
    - _safeEjectRequested  : v16@0:8  imp=0x7ff80d4e258f
    - _wasTerminated  : v16@0:8  imp=0x7ff80d4e2663
    - initWithAcceleratorPort:deviceClass:  : @28@0:8I16#20  imp=0x7ff80d4e2327
    - weakDevice  : @16@0:8  imp=0x7ff80d4e2581

## MTLIOAccelServiceDescriptor : NSObject

- address: 0x7ff843e15a30  ro: 0x7ff84110db78
- instance size: 24  ivar start: 8  flags: 0x10
  ivar _acceleratorPort : I @ 8 (size 4)
  ivar _deviceClass : # @ 16 (size 8)
  property acceleratorPort : TI,R
  property deviceClass : T#,R
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff80d4e1bf3
    - acceleratorPort  : I16@0:8  imp=0x7ff80d4e1be0
    - deviceClass  : #16@0:8  imp=0x7ff80d4e1be9
    - initWithAcceleratorPort:deviceClass:  : @28@0:8I16#20  imp=0x7ff80d4e1b88

## MTLIOAccelServiceGlobalContext : NSObject

- address: 0x7ff843e15a80  ro: 0x7ff84110dd08
- instance size: 56  ivar start: 8  flags: 0x10
  ivar _pendingCreateAccelServiceRequests : @"NSMutableArray" @ 8 (size 8)
  ivar _deviceNotifyQueue : @"NSObject<OS_dispatch_queue>" @ 16 (size 8)
  ivar _deviceNotifyPort : ^{IONotificationPort=} @ 24 (size 8)
  ivar _deviceNotifyIter : I @ 32 (size 4)
  ivar _acceleratorServiceArray : @"NSMutableArray" @ 40 (size 8)
  ivar _acceleratorServicesByRegistryID : @"NSMutableDictionary" @ 48 (size 8)
  property deviceNotifyQueue : T@"NSObject<OS_dispatch_queue>",R
  property acceleratorServiceArray : T@"NSMutableArray",R
  property acceleratorServicesByRegistryID : T@"NSMutableDictionary",R
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff80d4e1dd7
    - init  : @16@0:8  imp=0x7ff80d4e1c2c
    - acceleratorServicesByRegistryID  : @16@0:8  imp=0x7ff80d4e1e64
    - acceleratorServiceArray  : @16@0:8  imp=0x7ff80d4e1e5a
    - deviceNotifyQueue  : @16@0:8  imp=0x7ff80d4e1e50
    - invalidateNotificationPort  : v16@0:8  imp=0x7ff80d4e1e6e
    - processPendingCreateIOAccelServiceRequests  : v16@0:8  imp=0x7ff80d4e1f9f
    - registerService:deviceClass:  : v28@0:8I16#20  imp=0x7ff80d4e1ed8

## MTLIOAccelTexture : MTLIOAccelResource

- address: 0x7ff843e11458  ro: 0x7ff8410f7040
- instance size: 529  ivar start: 320  flags: 0x0
  ivar _parentTexture : @"MTLIOAccelTexture" @ 320 (size 8)
  ivar _parentRelativeLevel : Q @ 328 (size 8)
  ivar _parentRelativeSlice : Q @ 336 (size 8)
  ivar _buffer : @"MTLIOAccelBuffer" @ 344 (size 8)
  ivar _swizzle : I @ 352 (size 4)
  ivar _writeSwizzleEnabled : c @ 356 (size 1)
  ivar _isCompressed : c @ 357 (size 1)
  ivar _masterBuffer : @"MTLIOAccelBuffer" @ 360 (size 8)
  ivar _iosurface : ^{__IOSurface=} @ 368 (size 8)
  ivar _iosurfacePlane : Q @ 376 (size 8)
  ivar _textureType : Q @ 384 (size 8)
  ivar _pixelFormat : Q @ 392 (size 8)
  ivar _usage : Q @ 400 (size 8)
  ivar _rotation : Q @ 408 (size 8)
  ivar _width : Q @ 416 (size 8)
  ivar _height : Q @ 424 (size 8)
  ivar _depth : Q @ 432 (size 8)
  ivar _mipmapLevelCount : Q @ 440 (size 8)
  ivar _sampleCount : Q @ 448 (size 8)
  ivar _arrayLength : Q @ 456 (size 8)
  ivar _numFaces : Q @ 464 (size 8)
  ivar _shareable : c @ 472 (size 1)
  ivar _framebufferOnly : c @ 473 (size 1)
  ivar _isDrawable : c @ 474 (size 1)
  ivar _rootResourceIsSuballocatedBuffer : c @ 475 (size 1)
  ivar _masterHeapIndex : s @ 476 (size 2)
  ivar _masterBufferIndex : s @ 478 (size 2)
  ivar _masterBufferOffset : Q @ 480 (size 8)
  ivar _length : Q @ 488 (size 8)
  ivar _bufferOffset : Q @ 496 (size 8)
  ivar _bufferBytesPerRow : Q @ 504 (size 8)
  ivar _pointer : ^v @ 512 (size 8)
  ivar _deallocator : @? @ 520 (size 8)
  ivar _allowGPUOptimizedContents : c @ 528 (size 1)
  property uniqueIdentifier : TQ,R
  property rootResource : T@"<MTLResource>",R
  property parentTexture : T@"<MTLTexture>",R
  property parentRelativeLevel : TQ,R,V_parentRelativeLevel
  property parentRelativeSlice : TQ,R,V_parentRelativeSlice
  property buffer : T@"<MTLBuffer>",R
  property bufferOffset : TQ,R
  property bufferBytesPerRow : TQ,R
  property iosurface : T^{__IOSurface=},R,V_iosurface
  property iosurfacePlane : TQ,R,V_iosurfacePlane
  property allocatedSize : TQ,R
  property rotation : TQ,R,V_rotation
  property swizzle : T{?=CCCC},R
  property swizzleKey : TI,R
  property isCompressed : Tc,R,V_isCompressed
  property compressionFeedback : Tq,R,D
  property textureType : TQ,R,V_textureType
  property pixelFormat : TQ,R,V_pixelFormat
  property usage : TQ,R,V_usage
  property width : TQ,R,V_width
  property height : TQ,R,V_height
  property depth : TQ,R,V_depth
  property mipmapLevelCount : TQ,R,V_mipmapLevelCount
  property sampleCount : TQ,R,V_sampleCount
  property arrayLength : TQ,R,V_arrayLength
  property numFaces : TQ,R,V_numFaces
  property shareable : Tc,R,GisShareable,V_shareable
  property framebufferOnly : Tc,R,GisFramebufferOnly,V_framebufferOnly
  property isDrawable : Tc,R,V_isDrawable
  property rootResourceIsSuballocatedBuffer : Tc,R,V_rootResourceIsSuballocatedBuffer
  property allowGPUOptimizedContents : Tc,R,V_allowGPUOptimizedContents
  property gpuResourceID : T{MTLResourceID=Q},R
  property remoteStorageTexture : T@"<MTLTexture>",R
  instance methods (65):
    - dealloc  : v16@0:8  imp=0x7ff80d36d87b
    - description  : @16@0:8  imp=0x7ff80d4523bd
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff80d453d21
    - swizzle  : {?=CCCC}16@0:8  imp=0x7ff80d453d2a
    - allocatedSize  : Q16@0:8  imp=0x7ff80d452403
    - allowGPUOptimizedContents  : c16@0:8  imp=0x7ff80d454502
    - arrayLength  : Q16@0:8  imp=0x7ff80d4544ad
    - buffer  : @16@0:8  imp=0x7ff80d4523d1
    - bufferBytesPerRow  : Q16@0:8  imp=0x7ff80d45430b
    - bufferOffset  : Q16@0:8  imp=0x7ff80d4542e8
    - compressionFeedback  : q16@0:8  imp=0x7ff80d4543cd
    - copyFromPixels:rowBytes:imageBytes:toSlice:mipmapLevel:origin:size:  : v104@0:8r^v16Q24Q32Q40Q48{?=QQQ}56{?=QQQ}80  imp=0x7ff80d453dab
    - copyFromSlice:mipmapLevel:origin:size:toPixels:rowBytes:imageBytes:  : v104@0:8Q16Q24{?=QQQ}32{?=QQQ}56^v80Q88Q96  imp=0x7ff80d453d3e
    - depth  : Q16@0:8  imp=0x7ff80d35ee81
    - didModifyData  : v16@0:8  imp=0x7ff80d4542c4
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d451c90
    - getBytes:bytesPerRow:fromRegion:mipmapLevel:  : v88@0:8^v16Q24{?={?=QQQ}{?=QQQ}}32Q80  imp=0x7ff80d453e18
    - gpuHandle  : Q16@0:8  imp=0x7ff80d452560
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d452572
    - hazardTrackingMode  : Q16@0:8  imp=0x7ff80d45432e
    - height  : Q16@0:8  imp=0x7ff80d35ee70
    - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ff80d35cc6a
    - iosurfacePlane  : Q16@0:8  imp=0x7ff80d454447
    - isAliasable  : c16@0:8  imp=0x7ff80d45244c
    - isCompressed  : c16@0:8  imp=0x7ff80d454469
    - isDrawable  : c16@0:8  imp=0x7ff80d4544e0
    - isFramebufferOnly  : c16@0:8  imp=0x7ff80d4544cf
    - isShareable  : c16@0:8  imp=0x7ff80d45254f
    - isSparse  : c16@0:8  imp=0x7ff80d454397
    - makeAliasable  : v16@0:8  imp=0x7ff80d45249a
    - mipmapLevelCount  : Q16@0:8  imp=0x7ff80d45448b
    - newRemoteTextureViewForDevice:  : @24@0:8@16  imp=0x7ff80d45280a
    - newSharedTextureHandle  : @16@0:8  imp=0x7ff80d4524e6
    - numFaces  : Q16@0:8  imp=0x7ff80d4544be
    - parentRelativeLevel  : Q16@0:8  imp=0x7ff80d454425
    - parentRelativeSlice  : Q16@0:8  imp=0x7ff80d454436
    - parentTexture  : @16@0:8  imp=0x7ff80d35cc49
    - pixelFormat  : Q16@0:8  imp=0x7ff80d36fe33
    - remoteStorageTexture  : @16@0:8  imp=0x7ff80d4527f2
    - replaceRegion:mipmapLevel:withBytes:bytesPerRow:  : v88@0:8{?={?=QQQ}{?=QQQ}}16Q64r^v72Q80  imp=0x7ff80d453e61
    - rootResource  : @16@0:8  imp=0x7ff80d4523e2
    - rotation  : Q16@0:8  imp=0x7ff80d454458
    - sampleCount  : Q16@0:8  imp=0x7ff80d45449c
    - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ff80d4543d5
    - swizzleKey  : I16@0:8  imp=0x7ff80d35cc5a
    - textureType  : Q16@0:8  imp=0x7ff80d35cc38
    - usage  : Q16@0:8  imp=0x7ff80d45447a
    - width  : Q16@0:8  imp=0x7ff80d35ee5f
    - copyAnnotations  : ^{__CFArray=}16@0:8  imp=0x7ff80d453ea7
    - initWithBuffer:descriptor:offset:bytesPerRow:  : @48@0:8@16@24Q32Q40  imp=0x7ff80d4537d0
    - initWithBuffer:descriptor:sysMemOffset:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  : @76@0:8@16@24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72  imp=0x7ff80d453793
    - initWithBuffer:descriptor:sysMemOffset:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:isStrideTexture:  : @80@0:8@16@24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72c76  imp=0x7ff80d453311
    - initWithCompressedTexture:pixelFormat:textureType:level:slice:  : @56@0:8@16Q24Q32Q40Q48  imp=0x7ff80d452e35
    - initWithDevice:descriptor:iosurface:plane:field:args:argsSize:  : @60@0:8@16@24^{__IOSurface=}32I40I44^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}48I56  imp=0x7ff80d35d03d
    - initWithDevice:descriptor:sysMemPointer:sysMemSize:sysMemLength:sysMemRowBytes:args:argsSize:deallocator:  : @84@0:8@16@24^v32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72@?76  imp=0x7ff80d452812
    - initWithDevice:descriptor:sysMemSize:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  : @76@0:8@16@24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72  imp=0x7ff80d35c854
    - initWithDevice:remoteStorageTexture:args:argsSize:  : @44@0:8@16@24^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40  imp=0x7ff80d452584
    - initWithDevice:surface:buffer:args:argsSize:returnData:returnDataSize:  : @56@0:8@16I24I28^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40^{IOAccelGetResourceInfoReturnData=ISSQQQCCCCCC[2C]I[0Q]}44I52  imp=0x7ff80d452ada
    - initWithHeap:resource:offset:length:device:descriptor:  : @64@0:8@16@24Q32Q40@48@56  imp=0x7ff80d453a44
    - initWithMasterBuffer:heapIndex:bufferIndex:bufferOffset:length:descriptor:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  : @92@0:8@16s24s28Q32Q40@48Q56Q64Q72^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}80I88  imp=0x7ff80d453c71
    - initWithTexture:pixelFormat:  : @32@0:8@16Q24  imp=0x7ff80d452d15
    - initWithTexture:pixelFormat:textureType:levels:slices:  : @72@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56  imp=0x7ff80d452dc3
    - initWithTexture:pixelFormat:textureType:levels:slices:swizzle:  : @76@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56{?=CCCC}72  imp=0x7ff80d452ec0
    - initWithTextureInternal:pixelFormat:textureType:levels:slices:swizzle:compressedView:  : @80@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56{?=CCCC}72c76  imp=0x7ff80d452ef4
    - rootResourceIsSuballocatedBuffer  : c16@0:8  imp=0x7ff80d4544f1
  class methods (1):
    - initNewTextureDataWithDevice:descriptor:sysMemSize:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:  : v72@0:8@16@24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64  imp=0x7ff80d35cabb

## MTLIOAccelTextureLayout : NSObject

- address: 0x7ff843e14950  ro: 0x7ff8410f70d0
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (1):
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ff80d454513

## MTLIOAccelVisibleFunctionTable : MTLIOAccelResource

- address: 0x7ff843e12df8  ro: 0x7ff8410e7320
- instance size: 320  ivar start: 320  flags: 0x0
  property globalBuffer : T@"<MTLBuffer>",&,N
  property globalBufferOffset : TQ,N
  property gpuResourceID : T{MTLResourceID=Q},R
  property gpuAddress : TQ,R,N
  property resourceIndex : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property gpuHandle : TQ,R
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
  instance methods (16):
    - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80d384fc4
    - globalBuffer  : @16@0:8  imp=0x7ff80d384e86
    - globalBufferOffset  : Q16@0:8  imp=0x7ff80d384eb3
    - gpuAddress  : Q16@0:8  imp=0x7ff80d384eef
    - gpuHandle  : Q16@0:8  imp=0x7ff80d384ecb
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d384edd
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d384f1c
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80d384f31
    - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d384f46
    - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d384f5b
    - setGlobalBuffer:  : v24@0:8@16  imp=0x7ff80d384e9e
    - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ff80d384f07
    - setValue:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d384f70
    - setValue:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff80d384f85
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d384f9a
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d384faf

## MTLIOCommandQueueDescriptor : NSObject

- address: 0x7ff843e14fe0  ro: 0x7ff8410ff368
- instance size: 56  ivar start: 8  flags: 0x0
  ivar _maxCommandBufferCount : Q @ 8 (size 8)
  ivar _priority : q @ 16 (size 8)
  ivar _scratchBufferAllocator : @"<MTLIOScratchBufferAllocator>" @ 24 (size 8)
  ivar _type : q @ 32 (size 8)
  ivar _maxWorkerThreads : Q @ 40 (size 8)
  ivar _maxCommandsInFlight : Q @ 48 (size 8)
  property maxWorkerThreads : TQ
  property maxCommandBufferCount : TQ,N,V_maxCommandBufferCount
  property priority : Tq,N,V_priority
  property type : Tq,N,V_type
  property maxCommandsInFlight : TQ,N,V_maxCommandsInFlight
  property scratchBufferAllocator : T@"<MTLIOScratchBufferAllocator>",&,V_scratchBufferAllocator
  instance methods (19):
    - dealloc  : v16@0:8  imp=0x7ff80d4823e1
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d481fad
    - description  : @16@0:8  imp=0x7ff80d4823cd
    - hash  : Q16@0:8  imp=0x7ff80d482152
    - init  : @16@0:8  imp=0x7ff80d4821e5
    - isEqual:  : c24@0:8@16  imp=0x7ff80d48206b
    - setType:  : v24@0:8q16  imp=0x7ff80d482471
    - type  : q16@0:8  imp=0x7ff80d482467
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d482238
    - maxCommandBufferCount  : Q16@0:8  imp=0x7ff80d48241c
    - priority  : q16@0:8  imp=0x7ff80d482430
    - scratchBufferAllocator  : @16@0:8  imp=0x7ff80d482444
    - setMaxCommandBufferCount:  : v24@0:8Q16  imp=0x7ff80d482426
    - setScratchBufferAllocator:  : v24@0:8@16  imp=0x7ff80d482458
    - setPriority:  : v24@0:8q16  imp=0x7ff80d48243a
    - maxCommandsInFlight  : Q16@0:8  imp=0x7ff80d48247b
    - maxWorkerThreads  : Q16@0:8  imp=0x7ff80d48248f
    - setMaxCommandsInFlight:  : v24@0:8Q16  imp=0x7ff80d482485
    - setMaxWorkerThreads:  : v24@0:8Q16  imp=0x7ff80d482499

## MTLIOCompressor : NSObject

- address: 0x7ff843e14900  ro: 0x7ff8410f68a8
- instance size: 16  ivar start: 8  flags: 0x0
  ivar context : ^v @ 8 (size 8)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff80d45112c
    - close  : q16@0:8  imp=0x7ff80d4509b5
    - appendData:  : v24@0:8@16  imp=0x7ff80d450869
    - initWithType:dst:chunkSize:  : @40@0:8q16@24Q32  imp=0x7ff80d450715

## MTLIOMemoryInfo : NSObject

- address: 0x7ff843e10260  ro: 0x7ff8410fc598
- instance size: 28  ivar start: 8  flags: 0x10
  ivar memlist_key : ^v @ 8 (size 8)
  ivar fResourceListHead : @"MTLIOAccelResource" @ 16 (size 8)
  ivar _memoryInfoLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 24 (size 4)
  instance methods (10):
    - dealloc  : v16@0:8  imp=0x7ff80d46c0dd
    - init  : @16@0:8  imp=0x7ff80d3444cc
    - lock  : v16@0:8  imp=0x7ff80d46c125
    - unlock  : v16@0:8  imp=0x7ff80d46c133
    - shutdown  : v16@0:8  imp=0x7ff80d46c0ab
    - addDataSource:  : ^v24@0:8@?16  imp=0x7ff80d34453f
    - addResourceToList:  : v24@0:8@16  imp=0x7ff80d34e4d7
    - annotationList  : ^{__CFArray=}16@0:8  imp=0x7ff80d46bff7
    - removeDataSource:  : v24@0:8^v16  imp=0x7ff80d46c118
    - removeResourceFromList:  : v24@0:8@16  imp=0x7ff80d36d725
  class methods (1):
    - initialize  : @16@0:8  imp=0x7ff80d344473

## MTLImageBlockArgument : MTLBindingInternal

- address: 0x7ff843e14090  ro: 0x7ff8410f2938
- instance size: 200  ivar start: 168  flags: 0x10
  ivar _kind : Q @ 168 (size 8)
  ivar _dataSize : I @ 176 (size 4)
  ivar _masterStructMembers : @"MTLStructTypeInternal" @ 184 (size 8)
  ivar _aliasImplicitImageBlock : B @ 192 (size 1)
  ivar _aliasImplicitImageBlockRenderTarget : I @ 196 (size 4)
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff80d407934
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4079fc
    - imageBlockKind  : Q16@0:8  imp=0x7ff80d407982
    - imageBlockMasterStructMembers  : @16@0:8  imp=0x7ff80d4079a3
    - aliasImplicitImageBlock  : c16@0:8  imp=0x7ff80d4079b4
    - aliasImplicitImageBlockRenderTarget  : Q16@0:8  imp=0x7ff80d4079c5
    - imageBlockDataSize  : Q16@0:8  imp=0x7ff80d407993
    - initWithName:type:access:isActive:index:kind:dataSize:masterStructMembers:aliasImplicitImageBlock:aliasImplicitImageBlockRenderTarget:  : @80@0:8@16Q24Q32c40Q44Q52I60@64B72I76  imp=0x7ff80d40788c
    - setStructType:  : v24@0:8@16  imp=0x7ff80d4079d5

## MTLImageBlockDataArgument : MTLBindingInternal

- address: 0x7ff843e14040  ro: 0x7ff8410f2800
- instance size: 192  ivar start: 168  flags: 0x10
  ivar _dataSize : I @ 168 (size 4)
  ivar _masterStructMembers : @"MTLStructTypeInternal" @ 176 (size 8)
  ivar _aliasImplicitImageBlock : B @ 184 (size 1)
  ivar _aliasImplicitImageBlockRenderTarget : I @ 188 (size 4)
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff80d407710
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4077c7
    - imageBlockMasterStructMembers  : @16@0:8  imp=0x7ff80d40776e
    - aliasImplicitImageBlock  : c16@0:8  imp=0x7ff80d40777f
    - aliasImplicitImageBlockRenderTarget  : Q16@0:8  imp=0x7ff80d407790
    - imageBlockDataSize  : Q16@0:8  imp=0x7ff80d40775e
    - initWithName:type:access:isActive:index:dataSize:masterStructMembers:aliasImplicitImageBlock:aliasImplicitImageBlockRenderTarget:  : @72@0:8@16Q24Q32c40Q44I52@56B64I68  imp=0x7ff80d407676
    - setStructType:  : v24@0:8@16  imp=0x7ff80d4077a0

## MTLIndexedConstantValue : NSObject

- address: 0x7ff843e0fef0  ro: 0x7ff8410f0948
- instance size: 32  ivar start: 8  flags: 0x10
  ivar _index : Q @ 8 (size 8)
  ivar _dataType : Q @ 16 (size 8)
  ivar _data : * @ 24 (size 8)
  property index : TQ,R,V_index
  property dataType : TQ,R,V_dataType
  property data : T^v,R,V_data
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff80d3fd7c1
    - description  : @16@0:8  imp=0x7ff80d3fda0c
    - data  : ^v16@0:8  imp=0x7ff80d3fda34
    - dataType  : Q16@0:8  imp=0x7ff80d3fda2a
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d3fd89f
    - index  : Q16@0:8  imp=0x7ff80d3fda20
    - describe  : @16@0:8  imp=0x7ff80d3fd812
    - initWithValue:type:index:  : @40@0:8r^v16Q24Q32  imp=0x7ff80d3fd739

## MTLIndirectArgumentDescriptor : MTLArgumentDescriptor

- address: 0x7ff843e10148  ro: 0x7ff8410f3d10
- instance size: 8  ivar start: 8  flags: 0x10
  property dataType : TQ,D,N
  property index : TQ,D,N
  property arrayLength : TQ,D,N
  property access : TQ,D,N
  property textureType : TQ,D,N
  property constantBlockAlignment : TQ,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d43cdc6
  class methods (3):
    - alloc  : @16@0:8  imp=0x7ff80d43cd51
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d43cd5b
    - indirectArgumentDescriptor  : @16@0:8  imp=0x7ff80d43cdce

## MTLIndirectArgumentDescriptorInternal : MTLIndirectArgumentDescriptor

- address: 0x7ff843e100d0  ro: 0x7ff8410f3a78
- instance size: 56  ivar start: 8  flags: 0x10
  ivar _private : {MTLArgumentDescriptorPrivate="dataType"Q"index"Q"arrayLength"Q"access"Q"textureType"Q"constantBlockAlignment"Q} @ 8 (size 48)
  instance methods (18):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d43bfe1
    - description  : @16@0:8  imp=0x7ff80d43c35e
    - hash  : Q16@0:8  imp=0x7ff80d43c0ad
    - init  : @16@0:8  imp=0x7ff80d43bf88
    - isEqual:  : c24@0:8@16  imp=0x7ff80d43c04b
    - setArrayLength:  : v24@0:8Q16  imp=0x7ff80d43c3de
    - setTextureType:  : v24@0:8Q16  imp=0x7ff80d43c43a
    - access  : Q16@0:8  imp=0x7ff80d43c3f0
    - arrayLength  : Q16@0:8  imp=0x7ff80d43c3cc
    - constantBlockAlignment  : Q16@0:8  imp=0x7ff80d43c44c
    - dataType  : Q16@0:8  imp=0x7ff80d43c372
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d43c14d
    - index  : Q16@0:8  imp=0x7ff80d43c3a8
    - setAccess:  : v24@0:8Q16  imp=0x7ff80d43c402
    - setConstantBlockAlignment:  : v24@0:8Q16  imp=0x7ff80d43c45e
    - setDataType:  : v24@0:8Q16  imp=0x7ff80d43c383
    - setIndex:  : v24@0:8Q16  imp=0x7ff80d43c3ba
    - textureType  : Q16@0:8  imp=0x7ff80d43c428
  class methods (1):
    - indirectArgumentDescriptor  : @16@0:8  imp=0x7ff80d43bf6e

## MTLIndirectCommandBufferDescriptor : NSObject

- address: 0x7ff843e14810  ro: 0x7ff8410f66d0
- instance size: 96  ivar start: 8  flags: 0x0
  ivar _state : {MTLIndirectCommandBufferDescriptorState="commandTypes"Q"inheritPipelineState"c"inheritBuffers"c"maxVertexBufferBindCount"Q"maxFragmentBufferBindCount"Q"maxKernelBufferBindCount"Q"maxKernelThreadgroupMemoryBindCount"Q"maxObjectBufferBindCount"Q"maxMeshBufferBindCount"Q"maxObjectThreadgroupMemoryBindCount"Q"supportRayTracing"c"supportDynamicAttributeStride"c"resourceIndex"Q} @ 8 (size 88)
  property resourceIndex : TQ,N
  property commandTypes : TQ,N
  property inheritPipelineState : Tc,N
  property inheritBuffers : Tc,N
  property maxVertexBufferBindCount : TQ,N
  property maxFragmentBufferBindCount : TQ,N
  property maxKernelBufferBindCount : TQ,N
  property maxKernelThreadgroupMemoryBindCount : TQ,N
  property maxObjectBufferBindCount : TQ,N
  property maxMeshBufferBindCount : TQ,N
  property maxObjectThreadgroupMemoryBindCount : TQ,N
  property supportRayTracing : Tc,N
  property supportDynamicAttributeStride : Tc,N
  instance methods (30):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d45062e
    - hash  : Q16@0:8  imp=0x7ff80d450697
    - init  : @16@0:8  imp=0x7ff80d4505eb
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4506ad
    - commandTypes  : Q16@0:8  imp=0x7ff80d4504eb
    - inheritBuffers  : c16@0:8  imp=0x7ff80d450512
    - inheritPipelineState  : c16@0:8  imp=0x7ff80d4504ff
    - maxFragmentBufferBindCount  : Q16@0:8  imp=0x7ff80d450539
    - maxKernelBufferBindCount  : Q16@0:8  imp=0x7ff80d45054d
    - maxKernelThreadgroupMemoryBindCount  : Q16@0:8  imp=0x7ff80d450561
    - maxMeshBufferBindCount  : Q16@0:8  imp=0x7ff80d450589
    - maxObjectBufferBindCount  : Q16@0:8  imp=0x7ff80d450575
    - maxObjectThreadgroupMemoryBindCount  : Q16@0:8  imp=0x7ff80d45059d
    - maxVertexBufferBindCount  : Q16@0:8  imp=0x7ff80d450525
    - resourceIndex  : Q16@0:8  imp=0x7ff80d4505d7
    - setInheritBuffers:  : v20@0:8c16  imp=0x7ff80d45051c
    - setMaxFragmentBufferBindCount:  : v24@0:8Q16  imp=0x7ff80d450543
    - setMaxKernelBufferBindCount:  : v24@0:8Q16  imp=0x7ff80d450557
    - setMaxVertexBufferBindCount:  : v24@0:8Q16  imp=0x7ff80d45052f
    - setResourceIndex:  : v24@0:8Q16  imp=0x7ff80d4505e1
    - supportDynamicAttributeStride  : c16@0:8  imp=0x7ff80d4505c4
    - supportRayTracing  : c16@0:8  imp=0x7ff80d4505b1
    - setCommandTypes:  : v24@0:8Q16  imp=0x7ff80d4504f5
    - setInheritPipelineState:  : v20@0:8c16  imp=0x7ff80d450509
    - setMaxKernelThreadgroupMemoryBindCount:  : v24@0:8Q16  imp=0x7ff80d45056b
    - setMaxMeshBufferBindCount:  : v24@0:8Q16  imp=0x7ff80d450593
    - setMaxObjectBufferBindCount:  : v24@0:8Q16  imp=0x7ff80d45057f
    - setMaxObjectThreadgroupMemoryBindCount:  : v24@0:8Q16  imp=0x7ff80d4505a7
    - setSupportDynamicAttributeStride:  : v20@0:8c16  imp=0x7ff80d4505ce
    - setSupportRayTracing:  : v20@0:8c16  imp=0x7ff80d4505bb

## MTLIndirectCommandBufferDescriptorInternal : MTLIndirectCommandBufferDescriptor

- address: 0x7ff843e14888  ro: 0x7ff8410f6760
- instance size: 96  ivar start: 96  flags: 0x0

## MTLIndirectConstantArgument : MTLBindingInternal

- address: 0x7ff843e0ff90  ro: 0x7ff84110a3a0
- instance size: 192  ivar start: 168  flags: 0x0
  ivar _dataType : S @ 168 (size 2)
  ivar _alignment : S @ 170 (size 2)
  ivar _dataSize : S @ 172 (size 2)
  ivar _pixelFormat : Q @ 176 (size 8)
  ivar _aluType : Q @ 184 (size 8)
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff80d4d28b0
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4d2ab1
    - initWithName:type:access:isActive:locationIndex:dataType:pixelFormat:aluType:dataSize:alignment:  : @92@0:8@16Q24Q32c40Q44Q52Q60Q68Q76Q84  imp=0x7ff80d4d2810
    - bufferALUType  : Q16@0:8  imp=0x7ff80d4d2923
    - bufferPixelFormat  : Q16@0:8  imp=0x7ff80d4d2912
    - formattedDescription:withPrintedTypes:  : @32@0:8Q16@24  imp=0x7ff80d4d2934
    - indirectConstantAlignment  : Q16@0:8  imp=0x7ff80d4d28df
    - indirectConstantDataSize  : Q16@0:8  imp=0x7ff80d4d2901
    - indirectConstantDataType  : Q16@0:8  imp=0x7ff80d4d28f0

## MTLIndirectInstanceAccelerationStructureDescriptor : MTLAccelerationStructureDescriptor

- address: 0x7ff843e13d70  ro: 0x7ff8410f06e8
- instance size: 144  ivar start: 16  flags: 0x0
  ivar _overriddenInstanceDescriptorStride : c @ 16 (size 1)
  ivar _instanceDescriptorStride : Q @ 24 (size 8)
  ivar _instanceDescriptorBuffer : @"<MTLBuffer>" @ 32 (size 8)
  ivar _instanceDescriptorBufferOffset : Q @ 40 (size 8)
  ivar _maxInstanceCount : Q @ 48 (size 8)
  ivar _instanceCountBuffer : @"<MTLBuffer>" @ 56 (size 8)
  ivar _instanceCountBufferOffset : Q @ 64 (size 8)
  ivar _instanceDescriptorType : Q @ 72 (size 8)
  ivar _motionTransformBuffer : @"<MTLBuffer>" @ 80 (size 8)
  ivar _motionTransformBufferOffset : Q @ 88 (size 8)
  ivar _maxMotionTransformCount : Q @ 96 (size 8)
  ivar _motionTransformType : q @ 104 (size 8)
  ivar _motionTransformStride : Q @ 112 (size 8)
  ivar _motionTransformCountBuffer : @"<MTLBuffer>" @ 120 (size 8)
  ivar _motionTransformCountBufferOffset : Q @ 128 (size 8)
  ivar _instanceTransformationMatrixLayout : q @ 136 (size 8)
  property instanceDescriptorBuffer : T@"<MTLBuffer>",&,N,V_instanceDescriptorBuffer
  property instanceDescriptorBufferOffset : TQ,N,V_instanceDescriptorBufferOffset
  property instanceDescriptorStride : TQ,N
  property maxInstanceCount : TQ,N,V_maxInstanceCount
  property instanceCountBuffer : T@"<MTLBuffer>",&,N,V_instanceCountBuffer
  property instanceCountBufferOffset : TQ,N,V_instanceCountBufferOffset
  property instanceDescriptorType : TQ,N,V_instanceDescriptorType
  property motionTransformBuffer : T@"<MTLBuffer>",&,N,V_motionTransformBuffer
  property motionTransformBufferOffset : TQ,N,V_motionTransformBufferOffset
  property maxMotionTransformCount : TQ,N,V_maxMotionTransformCount
  property motionTransformCountBuffer : T@"<MTLBuffer>",&,N,V_motionTransformCountBuffer
  property motionTransformCountBufferOffset : TQ,N,V_motionTransformCountBufferOffset
  property instanceTransformationMatrixLayout : Tq,N,V_instanceTransformationMatrixLayout
  property motionTransformType : Tq,N,V_motionTransformType
  property motionTransformStride : TQ,N,V_motionTransformStride
  instance methods (36):
    - dealloc  : v16@0:8  imp=0x7ff80d3fc906
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3fc97a
    - hash  : Q16@0:8  imp=0x7ff80d3fcdcb
    - init  : @16@0:8  imp=0x7ff80d3fc8b4
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3fcb2d
    - instanceCountBuffer  : @16@0:8  imp=0x7ff80d3fd05b
    - instanceCountBufferOffset  : Q16@0:8  imp=0x7ff80d3fd07d
    - instanceDescriptorBuffer  : @16@0:8  imp=0x7ff80d3fcff5
    - instanceDescriptorBufferOffset  : Q16@0:8  imp=0x7ff80d3fd017
    - instanceDescriptorStride  : Q16@0:8  imp=0x7ff80d3fcf61
    - instanceDescriptorType  : Q16@0:8  imp=0x7ff80d3fd09f
    - instanceTransformationMatrixLayout  : q16@0:8  imp=0x7ff80d3fd1af
    - maxInstanceCount  : Q16@0:8  imp=0x7ff80d3fd039
    - maxMotionTransformCount  : Q16@0:8  imp=0x7ff80d3fd105
    - motionTransformBuffer  : @16@0:8  imp=0x7ff80d3fd0c1
    - motionTransformBufferOffset  : Q16@0:8  imp=0x7ff80d3fd0e3
    - motionTransformCountBuffer  : @16@0:8  imp=0x7ff80d3fd16b
    - motionTransformCountBufferOffset  : Q16@0:8  imp=0x7ff80d3fd18d
    - motionTransformStride  : Q16@0:8  imp=0x7ff80d3fd149
    - motionTransformType  : q16@0:8  imp=0x7ff80d3fd127
    - setInstanceCountBuffer:  : v24@0:8@16  imp=0x7ff80d3fd06c
    - setInstanceDescriptorBuffer:  : v24@0:8@16  imp=0x7ff80d3fd006
    - setMotionTransformBuffer:  : v24@0:8@16  imp=0x7ff80d3fd0d2
    - setMotionTransformCountBuffer:  : v24@0:8@16  imp=0x7ff80d3fd17c
    - setMotionTransformBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3fd0f4
    - isInstanceDescriptor  : c16@0:8  imp=0x7ff80d3fcfea
    - setInstanceCountBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3fd08e
    - setInstanceDescriptorBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3fd028
    - setInstanceDescriptorStride:  : v24@0:8Q16  imp=0x7ff80d3fcfce
    - setInstanceDescriptorType:  : v24@0:8Q16  imp=0x7ff80d3fd0b0
    - setInstanceTransformationMatrixLayout:  : v24@0:8q16  imp=0x7ff80d3fd1c0
    - setMaxInstanceCount:  : v24@0:8Q16  imp=0x7ff80d3fd04a
    - setMaxMotionTransformCount:  : v24@0:8Q16  imp=0x7ff80d3fd116
    - setMotionTransformCountBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3fd19e
    - setMotionTransformStride:  : v24@0:8Q16  imp=0x7ff80d3fd15a
    - setMotionTransformType:  : v24@0:8q16  imp=0x7ff80d3fd138
  class methods (1):
    - descriptor  : @16@0:8  imp=0x7ff80d3fc89b

## MTLInstanceAccelerationStructureDescriptor : MTLAccelerationStructureDescriptor

- address: 0x7ff843e13d20  ro: 0x7ff8410f0358
- instance size: 120  ivar start: 16  flags: 0x0
  ivar _overriddenInstanceDescriptorStride : c @ 16 (size 1)
  ivar _instanceDescriptorStride : Q @ 24 (size 8)
  ivar _instanceDescriptorBuffer : @"<MTLBuffer>" @ 32 (size 8)
  ivar _instanceDescriptorBufferOffset : Q @ 40 (size 8)
  ivar _instanceCount : Q @ 48 (size 8)
  ivar _instancedAccelerationStructures : @"NSArray" @ 56 (size 8)
  ivar _motionTransformBuffer : @"<MTLBuffer>" @ 64 (size 8)
  ivar _motionTransformBufferOffset : Q @ 72 (size 8)
  ivar _motionTransformCount : Q @ 80 (size 8)
  ivar _instanceTransformationMatrixLayout : q @ 88 (size 8)
  ivar _motionTransformType : q @ 96 (size 8)
  ivar _motionTransformStride : Q @ 104 (size 8)
  ivar _instanceDescriptorType : Q @ 112 (size 8)
  property instanceDescriptorBuffer : T@"<MTLBuffer>",&,N,V_instanceDescriptorBuffer
  property instanceDescriptorBufferOffset : TQ,N,V_instanceDescriptorBufferOffset
  property instanceDescriptorStride : TQ,N
  property instanceCount : TQ,N,V_instanceCount
  property instancedAccelerationStructures : T@"NSArray",&,N,V_instancedAccelerationStructures
  property instanceDescriptorType : TQ,N,V_instanceDescriptorType
  property motionTransformBuffer : T@"<MTLBuffer>",&,N,V_motionTransformBuffer
  property motionTransformBufferOffset : TQ,N,V_motionTransformBufferOffset
  property motionTransformCount : TQ,N,V_motionTransformCount
  property instanceTransformationMatrixLayout : Tq,N,V_instanceTransformationMatrixLayout
  property motionTransformType : Tq,N,V_motionTransformType
  property motionTransformStride : TQ,N,V_motionTransformStride
  instance methods (30):
    - dealloc  : v16@0:8  imp=0x7ff80d3fc182
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3fc1e8
    - hash  : Q16@0:8  imp=0x7ff80d3fc5ba
    - init  : @16@0:8  imp=0x7ff80d3fc13f
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3fc373
    - instancedAccelerationStructures  : @16@0:8  imp=0x7ff80d3fc78b
    - instanceCount  : Q16@0:8  imp=0x7ff80d3fc769
    - instanceDescriptorBuffer  : @16@0:8  imp=0x7ff80d3fc725
    - instanceDescriptorBufferOffset  : Q16@0:8  imp=0x7ff80d3fc747
    - instanceDescriptorStride  : Q16@0:8  imp=0x7ff80d3fc0db
    - instanceDescriptorType  : Q16@0:8  imp=0x7ff80d3fc879
    - instanceTransformationMatrixLayout  : q16@0:8  imp=0x7ff80d3fc813
    - motionTransformBuffer  : @16@0:8  imp=0x7ff80d3fc7ad
    - motionTransformBufferOffset  : Q16@0:8  imp=0x7ff80d3fc7cf
    - motionTransformCount  : Q16@0:8  imp=0x7ff80d3fc7f1
    - motionTransformStride  : Q16@0:8  imp=0x7ff80d3fc857
    - motionTransformType  : q16@0:8  imp=0x7ff80d3fc835
    - setInstanceDescriptorBuffer:  : v24@0:8@16  imp=0x7ff80d3fc736
    - setMotionTransformBuffer:  : v24@0:8@16  imp=0x7ff80d3fc7be
    - setInstanceCount:  : v24@0:8Q16  imp=0x7ff80d3fc77a
    - setMotionTransformBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3fc7e0
    - isInstanceDescriptor  : c16@0:8  imp=0x7ff80d3fc71a
    - setInstanceDescriptorBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3fc758
    - setInstanceDescriptorStride:  : v24@0:8Q16  imp=0x7ff80d3fc10a
    - setInstanceDescriptorType:  : v24@0:8Q16  imp=0x7ff80d3fc88a
    - setInstanceTransformationMatrixLayout:  : v24@0:8q16  imp=0x7ff80d3fc824
    - setInstancedAccelerationStructures:  : v24@0:8@16  imp=0x7ff80d3fc79c
    - setMotionTransformCount:  : v24@0:8Q16  imp=0x7ff80d3fc802
    - setMotionTransformStride:  : v24@0:8Q16  imp=0x7ff80d3fc868
    - setMotionTransformType:  : v24@0:8q16  imp=0x7ff80d3fc846
  class methods (1):
    - descriptor  : @16@0:8  imp=0x7ff80d3fc126

## MTLIntersectionFunctionDescriptor : MTLFunctionDescriptor

- address: 0x7ff843e15f58  ro: 0x7ff84110f368
- instance size: 80  ivar start: 80  flags: 0x0

## MTLIntersectionFunctionTableDescriptor : NSObject

- address: 0x7ff843e14400  ro: 0x7ff8410f4e80
- instance size: 8  ivar start: 8  flags: 0x0
  property forceResourceIndex : Tc,D,N
  property resourceIndex : TQ,D,N
  property functionCount : TQ,D,N
  instance methods (2):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d44930b
    - reset  : v16@0:8  imp=0x7ff80d449305
  class methods (3):
    - alloc  : @16@0:8  imp=0x7ff80d449290
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d44929a
    - intersectionFunctionTableDescriptor  : @16@0:8  imp=0x7ff80d449313

## MTLIntersectionFunctionTableDescriptorInternal : MTLIntersectionFunctionTableDescriptor

- address: 0x7ff843e14428  ro: 0x7ff8410f4f38
- instance size: 32  ivar start: 8  flags: 0x10
  ivar _private : {MTLIntersectionFunctionTableDescriptorPrivate="functionCount"Q"forceResourceIndex"c"resourceIndex"Q} @ 8 (size 24)
  instance methods (11):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4493a1
    - description  : @16@0:8  imp=0x7ff80d449699
    - hash  : Q16@0:8  imp=0x7ff80d449474
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4494b9
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d449522
    - functionCount  : Q16@0:8  imp=0x7ff80d44940b
    - resourceIndex  : Q16@0:8  imp=0x7ff80d449450
    - setForceResourceIndex:  : v20@0:8c16  imp=0x7ff80d44943f
    - setResourceIndex:  : v24@0:8Q16  imp=0x7ff80d449462
    - forceResourceIndex  : c16@0:8  imp=0x7ff80d44942d
    - setFunctionCount:  : v24@0:8Q16  imp=0x7ff80d44941c
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d44932c
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d449336

## MTLLinkedFunctions : NSObject

- address: 0x7ff843e15990  ro: 0x7ff84110d708
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _privateFunctions : @"NSArray" @ 8 (size 8)
  property functions : T@"NSArray",C,D,N
  property binaryFunctions : T@"NSArray",C,D,N
  property groups : T@"NSDictionary",C,D,N
  property privateFunctions : T@"NSArray",C,N,V_privateFunctions
  instance methods (4):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4e04b3
    - privateFunctions  : @16@0:8  imp=0x7ff80d4e04d4
    - reset  : v16@0:8  imp=0x7ff80d4e04ad
    - setPrivateFunctions:  : v24@0:8@16  imp=0x7ff80d4e04de
  class methods (3):
    - alloc  : @16@0:8  imp=0x7ff80d4e0438
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4e0442
    - linkedFunctions  : @16@0:8  imp=0x7ff80d4e04bb

## MTLLinkedFunctionsInternal : MTLLinkedFunctions

- address: 0x7ff843e159b8  ro: 0x7ff84110d7c0
- instance size: 48  ivar start: 16  flags: 0x10
  ivar _private : {MTLLinkedFunctionsPrivate="functions"@"NSArray""privateFunctions"@"NSArray""binaryFunctions"@"NSArray""groups"@"NSDictionary"} @ 16 (size 32)
  instance methods (15):
    - dealloc  : v16@0:8  imp=0x7ff80d4e0605
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4e0562
    - description  : @16@0:8  imp=0x7ff80d4e0cbb
    - hash  : Q16@0:8  imp=0x7ff80d4e07fd
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4e0a31
    - isEmpty  : B16@0:8  imp=0x7ff80d4e07cc
    - binaryFunctions  : @16@0:8  imp=0x7ff80d4e071a
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4e0b01
    - functions  : @16@0:8  imp=0x7ff80d4e066b
    - groups  : @16@0:8  imp=0x7ff80d4e0773
    - privateFunctions  : @16@0:8  imp=0x7ff80d4e06c1
    - setBinaryFunctions:  : v24@0:8@16  imp=0x7ff80d4e072c
    - setFunctions:  : v24@0:8@16  imp=0x7ff80d4e067c
    - setGroups:  : v24@0:8@16  imp=0x7ff80d4e0785
    - setPrivateFunctions:  : v24@0:8@16  imp=0x7ff80d4e06d3
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4e04ed
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4e04f7

## MTLLoadedFile : NSObject

- address: 0x7ff843e14e50  ro: 0x7ff8410fea48
- instance size: 49  ivar start: 8  flags: 0x14
  ivar _fileData : @"NSData" @ 8 (size 8)
  ivar _parent : ^v @ 16 (size 8)
  ivar _modifiedTimeWhenCached : q @ 24 (size 8)
  ivar _identity : {FileIdentifier="dev"i"ino"Q} @ 32 (size 16)
  ivar _isCached : B @ 48 (size 1)
  property contents : T@"NSData",R,V_fileData
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff80d476911
    - .cxx_construct  : @16@0:8  imp=0x7ff80d4769a8
    - contents  : @16@0:8  imp=0x7ff80d47699e
    - initWithData:parent:  : @32@0:8@16^v24  imp=0x7ff80d4768b4

## MTLLoadedFileContentsWrapper : NSObject

- address: 0x7ff843e14ea0  ro: 0x7ff8410feb68
- instance size: 24  ivar start: 8  flags: 0x10
  ivar _sourceContents : @"NSData" @ 8 (size 8)
  ivar _dispatchData : @"NSObject<OS_dispatch_data>" @ 16 (size 8)
  property sourceContents : T@"NSData",R,N,V_sourceContents
  property dispatchData : T@"NSObject<OS_dispatch_data>",R,N,V_dispatchData
  property bytes : Tr^v,R,N
  property length : TQ,R,N
  instance methods (6):
    - dealloc  : v16@0:8  imp=0x7ff80d476a0f
    - length  : Q16@0:8  imp=0x7ff80d476a69
    - bytes  : r^v16@0:8  imp=0x7ff80d476a53
    - initWithData:  : @24@0:8@16  imp=0x7ff80d4769b1
    - dispatchData  : @16@0:8  imp=0x7ff80d476a89
    - sourceContents  : @16@0:8  imp=0x7ff80d476a7f

## MTLLoader : NSObject

- address: 0x7ff843e14ef0  ro: 0x7ff8410fec60
- instance size: 64  ivar start: 8  flags: 0x14
  ivar _global : ^v @ 8 (size 8)
  ivar _claimQueue : @"NSObject<OS_dispatch_queue>" @ 16 (size 8)
  ivar _claims : {unordered_map<MTLLoadedFile *, id, std::hash<MTLLoadedFile *>, std::equal_to<MTLLoadedFile *>, std::allocator<std::pair<MTLLoadedFile *const, id>>>="__table_"{__hash_table<std::__hash_value_type<MTLLoadedFile *, id>, std::__unordered_map_hasher<MTLLoadedFile *, std::__hash_value_type<MTLLoadedFile *, id>, std::hash<MTLLoadedFile *>, std::equal_to<MTLLoadedFile *>>, std::__unordered_map_equal<MTLLoadedFile *, std::__hash_value_type<MTLLoadedFile *, id>, std::equal_to<MTLLoadedFile *>, std::hash<MTLLoadedFile *>>, std::allocator<std::__hash_value_type<MTLLoadedFile *, id>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLLoadedFile *, std::__hash_value_type<MTLLoadedFile *, id>, std::hash<MTLLoadedFile *>, std::equal_to<MTLLoadedFile *>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLLoadedFile *, std::__hash_value_type<MTLLoadedFile *, id>, std::equal_to<MTLLoadedFile *>, std::hash<MTLLoadedFile *>>>="__value_"f}}} @ 24 (size 40)
  instance methods (4):
    - dealloc  : Vv16@0:8  imp=0x7ff80d476b0f
    - init  : @16@0:8  imp=0x7ff80d476a93
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d47c58f
    - .cxx_construct  : @16@0:8  imp=0x7ff80d47c59d
  class methods (5):
    - ReadHashTable:begin:end:hashList:reader:errorHandler:handler:  : c64@0:8Q16I24I28^v32@?40@?48@?56  imp=0x7ff80d4723cb
    - deserializeHashesFromAIRNTHeaderAtOffset:headerSize:singleHeaderExpected:reader:errorHandler:handler:  : c60@0:8Q16Q24B32@?36@?44@?52  imp=0x7ff80d4727ff
    - deserializeObjectFromAIRNTHeaderAtSection:reader:errorHandler:handler:  : c48@0:8^{?=QQI}16@?24@?32@?40  imp=0x7ff80d472920
    - deserializePipelinesFromAIRNTHeaderAtOffset:headerSize:singleHeaderExpected:reader:errorHandler:handler:  : c60@0:8Q16Q24B32@?36@?44@?52  imp=0x7ff80d47307f
    - isAIRHeaderExtLoadCommand:headerOffset:headerSize:headerSection:  : c48@0:8r^v16^Q24^Q32^I40  imp=0x7ff80d4727e5

## MTLLogStateDescriptor : NSObject

- address: 0x7ff843e12e70  ro: 0x7ff8410e7b60
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _level : q @ 8 (size 8)
  ivar _bufferSize : q @ 16 (size 8)
  property level : Tq,V_level
  property bufferSize : Tq,V_bufferSize
  instance methods (8):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3a622b
    - hash  : Q16@0:8  imp=0x7ff80d3a6309
    - init  : @16@0:8  imp=0x7ff80d3a61e7
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3a629c
    - level  : q16@0:8  imp=0x7ff80d3a6348
    - setLevel:  : v24@0:8q16  imp=0x7ff80d3a6352
    - bufferSize  : q16@0:8  imp=0x7ff80d3a635c
    - setBufferSize:  : v24@0:8q16  imp=0x7ff80d3a6366

## MTLMeshRenderPipelineDescriptor : NSObject

- address: 0x7ff843e129c0  ro: 0x7ff8410e3dd8
- instance size: 336  ivar start: 8  flags: 0x0
  ivar _private : {MTLMeshRenderPipelineDescriptorPrivate="attachments"@"MTLRenderPipelineColorAttachmentDescriptorArrayInternal""depthAttachmentPixelFormat"Q"stencilAttachmentPixelFormat"Q"textureWriteRoundingMode"q"rasterSampleCount"Q"colorSampleCount"Q"sampleMask"Q""(?="sampleCoverageHash"I"sampleCoverage"f)""(?="miscHash"[2I]""{?="alphaToCoverageEnabled"b1"alphaToOneEnabled"b1"rasterizationEnabled"b1"depthStencilWriteDisabled"b1"openGLMode"b1"sampleCoverageInvert"b1"conservativeRasterizationEnabled"b1"vertexAmplificationMode"b1"twoSideEnabled"b1"pointSizeOutputVS"b1"pointCoordLowerLeft"b1"pointSmoothEnabled"b1"clipDistanceEnableMask"b8"alphaTestFunc"b3"alphaTestEnabled"b1"logicOp"b4"logicOpEnabled"b1"forceResourceIndex"b1"needsCustomBorderColorSamplers"b1"supportIndirectCommandBuffers"b1"supportAddingObjectBinaryFunctions"b1"supportAddingMeshBinaryFunctions"b1"supportAddingFragmentBinaryFunctions"b1"maxVertexAmplificationCount"b4"objectThreadgroupSizeIsMultipleOfThreadExecutionWidth"b1"meshThreadgroupSizeIsMultipleOfThreadExecutionWidth"b1})"fragmentDepthCompareClampMask"I"resourceIndex"Q"label"@"NSString""objectFunction"@"<MTLFunction>""meshFunction"@"<MTLFunction>""fragmentFunction"@"<MTLFunction>""maxTotalThreadsPerObjectThreadgroup"Q"maxTotalThreadsPerMeshThreadgroup"Q"maxTotalThreadgroupsPerMeshGrid"Q"pipelineMemoryLength"Q"objectBuffers"@"MTLPipelineBufferDescriptorArrayInternal""meshBuffers"@"MTLPipelineBufferDescriptorArrayInternal""fragmentBuffers"@"MTLPipelineBufferDescriptorArrayInternal""driverCompilerOptions"@"NSDictionary""gpuCompilerSPIOptions"@"NSDictionary""pluginData"@"NSDictionary""binaryArchives"@"NSArray""pipelineLibrary"@"<MTLPipelineLibrary>""compilerTimeoutInSeconds"Q"objectLinkedFunctions"@"MTLLinkedFunctions""meshLinkedFunctions"@"MTLLinkedFunctions""fragmentLinkedFunctions"@"MTLLinkedFunctions""objectPreloadedLibraries"@"NSArray""meshPreloadedLibraries"@"NSArray""fragmentPreloadedLibraries"@"NSArray""maxObjectStackCallDepth"Q"maxMeshStackCallDepth"Q"maxFragmentStackCallDepth"Q"profileControl"@"MTLProfileControl""explicitVisibilityGroupID"I"maxAccelerationStructureTraversalDepth"Q"shaderValidation"q"shaderValidationState"q} @ 8 (size 328)
  property label : T@"NSString",C,N
  property objectFunction : T@"<MTLFunction>",&,N
  property meshFunction : T@"<MTLFunction>",&,N
  property fragmentFunction : T@"<MTLFunction>",&,N
  property maxTotalThreadsPerObjectThreadgroup : TQ,N
  property maxTotalThreadsPerMeshThreadgroup : TQ,N
  property objectThreadgroupSizeIsMultipleOfThreadExecutionWidth : Tc,N
  property meshThreadgroupSizeIsMultipleOfThreadExecutionWidth : Tc,N
  property payloadMemoryLength : TQ,N
  property maxTotalThreadgroupsPerMeshGrid : TQ,N
  property objectBuffers : T@"MTLPipelineBufferDescriptorArray",R
  property meshBuffers : T@"MTLPipelineBufferDescriptorArray",R
  property fragmentBuffers : T@"MTLPipelineBufferDescriptorArray",R
  property rasterSampleCount : TQ,N
  property alphaToCoverageEnabled : Tc,N,GisAlphaToCoverageEnabled
  property alphaToOneEnabled : Tc,N,GisAlphaToOneEnabled
  property rasterizationEnabled : Tc,N,GisRasterizationEnabled
  property maxVertexAmplificationCount : TQ,N
  property colorAttachments : T@"MTLRenderPipelineColorAttachmentDescriptorArray",R
  property depthAttachmentPixelFormat : TQ,N
  property stencilAttachmentPixelFormat : TQ,N
  property supportIndirectCommandBuffers : Tc,N
  property binaryArchives : T@"NSArray",C,N
  property objectLinkedFunctions : T@"MTLLinkedFunctions",C,N
  property meshLinkedFunctions : T@"MTLLinkedFunctions",C,N
  property fragmentLinkedFunctions : T@"MTLLinkedFunctions",C,N
  property shaderValidation : Tq,N
  instance methods (154):
    - dealloc  : v16@0:8  imp=0x7ff80d373cf2
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d373d30
    - description  : @16@0:8  imp=0x7ff80d3753c8
    - hash  : Q16@0:8  imp=0x7ff80d37408f
    - init  : @16@0:8  imp=0x7ff80d373ca6
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3743cb
    - maxTotalThreadgroupsPerMeshGrid  : Q16@0:8  imp=0x7ff80d376058
    - pipelineLibrary  : @16@0:8  imp=0x7ff80d3760a6
    - _descriptorPrivate  : r^{MTLMeshRenderPipelineDescriptorPrivate=@QQqQQQ(?=If)(?=[2I]{?=b1b1b1b1b1b1b1b1b1b1b1b1b8b3b1b4b1b1b1b1b1b1b1b4b1b1})IQ@@@@QQQQ@@@@@@@@Q@@@@@@QQQ@IQqq}16@0:8  imp=0x7ff80d376177
    - binaryArchives  : @16@0:8  imp=0x7ff80d3758c9
    - colorAttachments  : @16@0:8  imp=0x7ff80d376181
    - colorSampleCount  : Q16@0:8  imp=0x7ff80d3755c3
    - explicitVisibilityGroupID  : I16@0:8  imp=0x7ff80d375d78
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d3748f0
    - fragmentFunction  : @16@0:8  imp=0x7ff80d375f5a
    - fragmentLinkedFunctions  : @16@0:8  imp=0x7ff80d375a68
    - fragmentPreloadedLibraries  : @16@0:8  imp=0x7ff80d375bc1
    - gpuCompilerSPIOptions  : @16@0:8  imp=0x7ff80d376136
    - isAlphaTestEnabled  : c16@0:8  imp=0x7ff80d375633
    - isAlphaToCoverageEnabled  : c16@0:8  imp=0x7ff80d3754be
    - isAlphaToOneEnabled  : c16@0:8  imp=0x7ff80d3754e6
    - isRasterizationEnabled  : c16@0:8  imp=0x7ff80d375512
    - label  : @16@0:8  imp=0x7ff80d375db7
    - maxAccelerationStructureTraversalDepth  : Q16@0:8  imp=0x7ff80d376f12
    - maxFragmentCallStackDepth  : Q16@0:8  imp=0x7ff80d375d5e
    - maxMeshCallStackDepth  : Q16@0:8  imp=0x7ff80d375d44
    - maxObjectCallStackDepth  : Q16@0:8  imp=0x7ff80d375d2a
    - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ff80d375f78
    - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ff80d375f64
    - maxVertexAmplificationCount  : Q16@0:8  imp=0x7ff80d375590
    - meshFunction  : @16@0:8  imp=0x7ff80d375eed
    - meshLinkedFunctions  : @16@0:8  imp=0x7ff80d37599f
    - meshPreloadedLibraries  : @16@0:8  imp=0x7ff80d375b79
    - meshThreadgroupSizeIsMultipleOfThreadExecutionWidth  : c16@0:8  imp=0x7ff80d375fc9
    - objectFunction  : @16@0:8  imp=0x7ff80d375e80
    - objectLinkedFunctions  : @16@0:8  imp=0x7ff80d3758d6
    - objectPreloadedLibraries  : @16@0:8  imp=0x7ff80d375b31
    - objectThreadgroupSizeIsMultipleOfThreadExecutionWidth  : c16@0:8  imp=0x7ff80d375f92
    - openGLModeEnabled  : c16@0:8  imp=0x7ff80d3757d2
    - pluginData  : @16@0:8  imp=0x7ff80d375791
    - rasterSampleCount  : Q16@0:8  imp=0x7ff80d375480
    - reset  : v16@0:8  imp=0x7ff80d373c6a
    - resourceIndex  : Q16@0:8  imp=0x7ff80d37546c
    - setBinaryArchives:  : v24@0:8@16  imp=0x7ff80d37588e
    - setDepthAttachmentPixelFormat:  : v24@0:8Q16  imp=0x7ff80d376195
    - setForceResourceIndex:  : v20@0:8c16  imp=0x7ff80d375430
    - setFragmentFunction:  : v24@0:8@16  imp=0x7ff80d375ef7
    - setFragmentLinkedFunctions:  : v24@0:8@16  imp=0x7ff80d375ab9
    - setFragmentPreloadedLibraries:  : v24@0:8@16  imp=0x7ff80d375bce
    - setGpuCompilerSPIOptions:  : v24@0:8@16  imp=0x7ff80d3760fb
    - setLabel:  : v24@0:8@16  imp=0x7ff80d375dc1
    - setMeshFunction:  : v24@0:8@16  imp=0x7ff80d375e8a
    - setMeshLinkedFunctions:  : v24@0:8@16  imp=0x7ff80d3759f0
    - setMeshPreloadedLibraries:  : v24@0:8@16  imp=0x7ff80d375b86
    - setObjectFunction:  : v24@0:8@16  imp=0x7ff80d375e1d
    - setObjectLinkedFunctions:  : v24@0:8@16  imp=0x7ff80d375927
    - setObjectPreloadedLibraries:  : v24@0:8@16  imp=0x7ff80d375b3e
    - setPipelineLibrary:  : v24@0:8@16  imp=0x7ff80d376072
    - setPluginData:  : v24@0:8@16  imp=0x7ff80d37579e
    - setRasterizationEnabled:  : v20@0:8c16  imp=0x7ff80d375522
    - setResourceIndex:  : v24@0:8Q16  imp=0x7ff80d375476
    - setSupportIndirectCommandBuffers:  : v20@0:8c16  imp=0x7ff80d3753e8
    - shaderValidation  : q16@0:8  imp=0x7ff80d376150
    - shaderValidationState  : q16@0:8  imp=0x7ff80d37616a
    - supportAddingFragmentBinaryFunctions  : c16@0:8  imp=0x7ff80d375cf3
    - supportAddingMeshBinaryFunctions  : c16@0:8  imp=0x7ff80d375cbc
    - supportAddingObjectBinaryFunctions  : c16@0:8  imp=0x7ff80d375c8a
    - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d3753dc
    - textureWriteRoundingMode  : q16@0:8  imp=0x7ff80d375417
    - _releaseMembers  : v16@0:8  imp=0x7ff80d373b9a
    - fragmentBuffers  : @16@0:8  imp=0x7ff80d375daa
    - setMaxVertexAmplificationCount:  : v24@0:8Q16  imp=0x7ff80d3755a1
    - _initMembers  : v16@0:8  imp=0x7ff80d373a99
    - alphaTestFunction  : Q16@0:8  imp=0x7ff80d375664
    - clipDistanceEnableMask  : C16@0:8  imp=0x7ff80d3756ac
    - compilerTimeoutInSeconds  : Q16@0:8  imp=0x7ff80d375452
    - depthAttachmentPixelFormat  : Q16@0:8  imp=0x7ff80d37618b
    - driverCompilerOptions  : @16@0:8  imp=0x7ff80d3760ee
    - forceResourceIndex  : c16@0:8  imp=0x7ff80d375421
    - fragmentDepthCompareClampMask  : I16@0:8  imp=0x7ff80d37577f
    - insertFragmentLibraries  : @16@0:8  imp=0x7ff80d375c5f
    - insertMeshLibraries  : @16@0:8  imp=0x7ff80d375c34
    - insertObjectLibraries  : @16@0:8  imp=0x7ff80d375c09
    - isDepthStencilWriteDisabled  : c16@0:8  imp=0x7ff80d375861
    - isLogicOperationEnabled  : c16@0:8  imp=0x7ff80d3755d7
    - isPointCoordLowerLeft  : c16@0:8  imp=0x7ff80d3756ec
    - isPointSizeOutputVS  : c16@0:8  imp=0x7ff80d37571d
    - isPointSmoothEnabled  : c16@0:8  imp=0x7ff80d3756bb
    - isTwoSideEnabled  : c16@0:8  imp=0x7ff80d37574e
    - logicOperation  : Q16@0:8  imp=0x7ff80d375608
    - maxThreadgroupsPerMeshGrid  : {?=QQQ}16@0:8  imp=0x7ff80d37601a
    - meshBuffers  : @16@0:8  imp=0x7ff80d375d9d
    - needsCustomBorderColorSamplers  : c16@0:8  imp=0x7ff80d375801
    - newPipelineScript  : @16@0:8  imp=0x7ff80d376f08
    - newRenderPipelineDescriptor  : @16@0:8  imp=0x7ff80d376845
    - newRenderPipelineDescriptorWithDevice:error:  : @32@0:8@16^@24  imp=0x7ff80d37685b
    - newSerializedFragmentDataWithFlags:options:error:  : @40@0:8Q16Q24^@32  imp=0x7ff80d376485
    - newSerializedMeshDataWithFlags:options:error:  : @40@0:8Q16Q24^@32  imp=0x7ff80d376812
    - newSerializedObjectDataWithFlags:options:error:  : @40@0:8Q16Q24^@32  imp=0x7ff80d3764b3
    - objectBuffers  : @16@0:8  imp=0x7ff80d375d90
    - payloadMemoryLength  : Q16@0:8  imp=0x7ff80d376000
    - profileControl  : @16@0:8  imp=0x7ff80d376ec0
    - sampleCoverage  : f16@0:8  imp=0x7ff80d3754a8
    - sampleCoverageInvert  : c16@0:8  imp=0x7ff80d375832
    - sampleMask  : Q16@0:8  imp=0x7ff80d375494
    - setAlphaTestEnabled:  : v20@0:8c16  imp=0x7ff80d375642
    - setAlphaTestFunction:  : v24@0:8Q16  imp=0x7ff80d375673
    - setAlphaToCoverageEnabled:  : v20@0:8c16  imp=0x7ff80d3754ca
    - setAlphaToOneEnabled:  : v20@0:8c16  imp=0x7ff80d3754f5
    - setClipDistanceEnableMask:  : v20@0:8C16  imp=0x7ff80d375691
    - setColorSampleCount:  : v24@0:8Q16  imp=0x7ff80d3755cd
    - setCompilerTimeoutInSeconds:  : v24@0:8Q16  imp=0x7ff80d37545f
    - setDepthStencilWriteDisabled:  : v20@0:8c16  imp=0x7ff80d375871
    - setDriverCompilerOptions:  : v24@0:8@16  imp=0x7ff80d3760b3
    - setExplicitVisibilityGroupID:  : v20@0:8I16  imp=0x7ff80d375d84
    - setFragmentDepthCompareClampMask:  : v20@0:8I16  imp=0x7ff80d375788
    - setInsertFragmentLibraries:  : v24@0:8@16  imp=0x7ff80d375c6c
    - setInsertMeshLibraries:  : v24@0:8@16  imp=0x7ff80d375c41
    - setInsertObjectLibraries:  : v24@0:8@16  imp=0x7ff80d375c16
    - setLogicOperation:  : v24@0:8Q16  imp=0x7ff80d375615
    - setLogicOperationEnabled:  : v20@0:8c16  imp=0x7ff80d3755e6
    - setMaxAccelerationStructureTraversalDepth:  : v24@0:8Q16  imp=0x7ff80d376f1f
    - setMaxFragmentCallStackDepth:  : v24@0:8Q16  imp=0x7ff80d375d6b
    - setMaxMeshCallStackDepth:  : v24@0:8Q16  imp=0x7ff80d375d51
    - setMaxObjectCallStackDepth:  : v24@0:8Q16  imp=0x7ff80d375d37
    - setMaxThreadgroupsPerMeshGrid:  : v40@0:8{?=QQQ}16  imp=0x7ff80d37603d
    - setMaxTotalThreadgroupsPerMeshGrid:  : v24@0:8Q16  imp=0x7ff80d376065
    - setMaxTotalThreadsPerMeshThreadgroup:  : v24@0:8Q16  imp=0x7ff80d375f85
    - setMaxTotalThreadsPerObjectThreadgroup:  : v24@0:8Q16  imp=0x7ff80d375f6e
    - setMeshThreadgroupSizeIsMultipleOfThreadExecutionWidth:  : v20@0:8c16  imp=0x7ff80d375fda
    - setNeedsCustomBorderColorSamplers:  : v20@0:8c16  imp=0x7ff80d375810
    - setObjectThreadgroupSizeIsMultipleOfThreadExecutionWidth:  : v20@0:8c16  imp=0x7ff80d375fa3
    - setOpenGLModeEnabled:  : v20@0:8c16  imp=0x7ff80d3757e2
    - setPayloadMemoryLength:  : v24@0:8Q16  imp=0x7ff80d37600d
    - setPointCoordLowerLeft:  : v20@0:8c16  imp=0x7ff80d3756fb
    - setPointSizeOutputVS:  : v20@0:8c16  imp=0x7ff80d37572c
    - setPointSmoothEnabled:  : v20@0:8c16  imp=0x7ff80d3756ca
    - setProfileControl:  : v24@0:8@16  imp=0x7ff80d376ecd
    - setRasterSampleCount:  : v24@0:8Q16  imp=0x7ff80d37548a
    - setSampleCoverage:  : v20@0:8f16  imp=0x7ff80d3754b3
    - setSampleCoverageInvert:  : v20@0:8c16  imp=0x7ff80d375842
    - setSampleMask:  : v24@0:8Q16  imp=0x7ff80d37549e
    - setShaderValidation:  : v24@0:8q16  imp=0x7ff80d376143
    - setShaderValidationState:  : v24@0:8q16  imp=0x7ff80d37615d
    - setStencilAttachmentPixelFormat:  : v24@0:8Q16  imp=0x7ff80d3761a9
    - setSupportAddingFragmentBinaryFunctions:  : v20@0:8c16  imp=0x7ff80d375d04
    - setSupportAddingMeshBinaryFunctions:  : v20@0:8c16  imp=0x7ff80d375ccd
    - setSupportAddingObjectBinaryFunctions:  : v20@0:8c16  imp=0x7ff80d375c96
    - setTextureWriteRoundingMode:  : v24@0:8q16  imp=0x7ff80d37540d
    - setTwoSideEnabled:  : v20@0:8c16  imp=0x7ff80d37575d
    - setVertexAmplificationMode:  : v24@0:8Q16  imp=0x7ff80d37554e
    - stencilAttachmentPixelFormat  : Q16@0:8  imp=0x7ff80d37619f
    - validateWithDevice:error:  : c32@0:8@16^@24  imp=0x7ff80d3761b3
    - vertexAmplificationMode  : Q16@0:8  imp=0x7ff80d37553f

## MTLMessage : NSObject

- address: 0x7ff843e158a0  ro: 0x7ff84110a5a0
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _type : Q @ 8 (size 8)
  ivar _string : @"NSString" @ 16 (size 8)
  property type : TQ,R,V_type
  property string : T@"NSString",R,&,V_string
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff80d4d2fca
    - string  : @16@0:8  imp=0x7ff80d4d300f
    - type  : Q16@0:8  imp=0x7ff80d4d3005
    - init:message:  : @32@0:8Q16@24  imp=0x7ff80d4d2f74

## MTLMessageFilter : NSObject

- address: 0x7ff843e15850  ro: 0x7ff84110a4a0
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _device : @"<MTLDevice>" @ 8 (size 8)
  ivar _messageType : Q @ 16 (size 8)
  property device : T@"<MTLDevice>",R,&,V_device
  property messageType : TQ,R,V_messageType
  instance methods (4):
    - device  : @16@0:8  imp=0x7ff80d4d2f56
    - setDevice:  : v24@0:8@16  imp=0x7ff80d4d2f4c
    - init:device:  : @32@0:8Q16@24  imp=0x7ff80d4d2ec9
    - messageType  : Q16@0:8  imp=0x7ff80d4d2f6a
  class methods (1):
    - filter:device:  : @32@0:8Q16@24  imp=0x7ff80d4d2f11

## MTLMotionEstimationPipelineDescriptor : NSObject

- address: 0x7ff843e14ae0  ro: 0x7ff8410fc970
- instance size: 8  ivar start: 8  flags: 0x0
  property textureWidth : TQ,D,N
  property textureHeight : TQ,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d46c868
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d46c7f3
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d46c7fd

## MTLMotionEstimationPipelineDescriptorInternal : MTLMotionEstimationPipelineDescriptor

- address: 0x7ff843e14b08  ro: 0x7ff8410fca28
- instance size: 24  ivar start: 8  flags: 0x10
  ivar _private : {MTLMotionEstimationPipelineDescriptorPrivate="textureWidth"Q"textureHeight"Q} @ 8 (size 16)
  instance methods (10):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d46c93d
    - description  : @16@0:8  imp=0x7ff80d46cad8
    - hash  : Q16@0:8  imp=0x7ff80d46c924
    - isEqual:  : c24@0:8@16  imp=0x7ff80d46c8c6
    - descriptorPrivate  : ^{MTLMotionEstimationPipelineDescriptorPrivate=QQ}16@0:8  imp=0x7ff80d46c8b6
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d46c995
    - textureHeight  : Q16@0:8  imp=0x7ff80d46c892
    - textureWidth  : Q16@0:8  imp=0x7ff80d46c870
    - setTextureHeight:  : v24@0:8Q16  imp=0x7ff80d46c8a4
    - setTextureWidth:  : v24@0:8Q16  imp=0x7ff80d46c881

## MTLMotionEstimatorCapabilities : NSObject

- address: 0x7ff843e14a40  ro: 0x7ff8410fc7e8
- instance size: 8  ivar start: 8  flags: 0x0
  property minTextureWidth : TQ,R,D,N
  property maxTextureWidth : TQ,R,D,N
  property minTextureHeight : TQ,R,D,N
  property maxTextureHeight : TQ,R,D,N
  property macroBlockWidth : TQ,R,D,N
  property macroBlockHeight : TQ,R,D,N
  property regionWidth : TQ,R,D,N
  property regionHeight : TQ,R,D,N
  property precisionNumerator : TQ,R,D,N
  property precisionDenominator : TQ,R,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d46c2d8
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d46c263
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d46c26d

## MTLMotionEstimatorCapabilitiesInternal : MTLMotionEstimatorCapabilities

- address: 0x7ff843e14a68  ro: 0x7ff8410fc8a0
- instance size: 88  ivar start: 8  flags: 0x10
  ivar _private : {MTLMotionEstimatorCapabilitiesPrivate="maxTextureWidth"Q"maxTextureHeight"Q"macroBlockWidth"Q"macroBlockHeight"Q"regionWidth"Q"regionHeight"Q"precisionNumerator"Q"precisionDenominator"Q"minTextureWidth"Q"minTextureHeight"Q} @ 8 (size 80)
  instance methods (17):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d46c474
    - description  : @16@0:8  imp=0x7ff80d46c7df
    - hash  : Q16@0:8  imp=0x7ff80d46c45b
    - init  : @16@0:8  imp=0x7ff80d46c2e0
    - isEqual:  : c24@0:8@16  imp=0x7ff80d46c3f9
    - macroBlockWidth  : Q16@0:8  imp=0x7ff80d46c37d
    - maxTextureWidth  : Q16@0:8  imp=0x7ff80d46c348
    - minTextureWidth  : Q16@0:8  imp=0x7ff80d46c336
    - descriptorPrivate  : ^{MTLMotionEstimatorCapabilitiesPrivate=QQQQQQQQQQ}16@0:8  imp=0x7ff80d46c3e9
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d46c4f4
    - macroBlockHeight  : Q16@0:8  imp=0x7ff80d46c38f
    - maxTextureHeight  : Q16@0:8  imp=0x7ff80d46c36b
    - minTextureHeight  : Q16@0:8  imp=0x7ff80d46c359
    - regionHeight  : Q16@0:8  imp=0x7ff80d46c3b3
    - regionWidth  : Q16@0:8  imp=0x7ff80d46c3a1
    - precisionDenominator  : Q16@0:8  imp=0x7ff80d46c3d7
    - precisionNumerator  : Q16@0:8  imp=0x7ff80d46c3c5

## MTLMotionKeyframeData : NSObject

- address: 0x7ff843e13b40  ro: 0x7ff8410ef3e8
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _buffer : @"<MTLBuffer>" @ 8 (size 8)
  ivar _offset : Q @ 16 (size 8)
  property buffer : T@"<MTLBuffer>",&,N,V_buffer
  property offset : TQ,N,V_offset
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff80d3f98f0
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3f992b
    - hash  : Q16@0:8  imp=0x7ff80d3f9a11
    - init  : @16@0:8  imp=0x7ff80d3f98b5
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3f997f
    - buffer  : @16@0:8  imp=0x7ff80d3f9a81
    - offset  : Q16@0:8  imp=0x7ff80d3f9a9a
    - setBuffer:  : v24@0:8@16  imp=0x7ff80d3f9a8b
    - setOffset:  : v24@0:8Q16  imp=0x7ff80d3f9aa4
  class methods (1):
    - data  : @16@0:8  imp=0x7ff80d3f989c

## MTLNamedConstantValue : NSObject

- address: 0x7ff843e0fea0  ro: 0x7ff8410f0818
- instance size: 32  ivar start: 8  flags: 0x10
  ivar _name : @"NSString" @ 8 (size 8)
  ivar _dataType : Q @ 16 (size 8)
  ivar _data : * @ 24 (size 8)
  property name : T@"NSString",R,V_name
  property dataType : TQ,R,V_dataType
  property data : T^v,R,V_data
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff80d3fd4d7
    - description  : @16@0:8  imp=0x7ff80d3fd707
    - name  : @16@0:8  imp=0x7ff80d3fd71b
    - data  : ^v16@0:8  imp=0x7ff80d3fd72f
    - dataType  : Q16@0:8  imp=0x7ff80d3fd725
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d3fd5a5
    - describe  : @16@0:8  imp=0x7ff80d3fd539
    - initWithValue:type:name:  : @40@0:8r^v16Q24@32  imp=0x7ff80d3fd446

## MTLObjectPayloadBindingInternal : MTLBindingInternal

- address: 0x7ff843e140e0  ro: 0x7ff8410f2b60
- instance size: 184  ivar start: 168  flags: 0x10
  ivar _alignment : S @ 168 (size 2)
  ivar _dataSize : I @ 172 (size 4)
  ivar _dataType : Q @ 176 (size 8)
  property objectPayloadAlignment : TQ,R
  property objectPayloadDataSize : TQ,R
  property name : T@"NSString",R
  property type : Tq,R
  property access : TQ,R
  property index : TQ,R
  property used : Tc,R,GisUsed
  property argument : Tc,R,GisArgument
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (11):
    - isEqual:  : c24@0:8@16  imp=0x7ff80d407e42
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d407cf4
    - structType  : @16@0:8  imp=0x7ff80d407c3f
    - initWithName:type:access:isActive:arraySize:dataType:dataSize:alignment:  : @76@0:8@16Q24Q32c40Q44Q52Q60Q68  imp=0x7ff80d407ad6
    - initWithName:type:access:isActive:locationIndex:arraySize:dataType:dataSize:alignment:  : @84@0:8@16Q24Q32c40Q44Q52Q60Q68Q76  imp=0x7ff80d407b0c
    - objectPayloadAlignment  : Q16@0:8  imp=0x7ff80d407bdb
    - objectPayloadDataSize  : Q16@0:8  imp=0x7ff80d407bec
    - objectPayloadDataType  : Q16@0:8  imp=0x7ff80d407bfc
    - objectPayloadStructType  : @16@0:8  imp=0x7ff80d407c0d
    - setStructType:  : v24@0:8@16  imp=0x7ff80d407ceb
    - setStructType:doRetain:  : v28@0:8@16c24  imp=0x7ff80d407c51

## MTLPipelineBufferDescriptor : NSObject

- address: 0x7ff843e11480  ro: 0x7ff8410f2d38
- instance size: 8  ivar start: 8  flags: 0x0
  property mutability : TQ,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d43a455
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d43a3e0
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d43a3ea

## MTLPipelineBufferDescriptorArray : NSObject

- address: 0x7ff843e114a8  ro: 0x7ff8410f2e80
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (2):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d43a8fd
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d43a905
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d360c54
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d360c5e

## MTLPipelineBufferDescriptorArrayInternal : MTLPipelineBufferDescriptorArray

- address: 0x7ff843e10080  ro: 0x7ff8410f2f38
- instance size: 256  ivar start: 8  flags: 0x10
  ivar _descriptors : [31@"MTLPipelineBufferDescriptorInternal"] @ 8 (size 248)
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ff80d366945
    - isEqual:  : c24@0:8@16  imp=0x7ff80d43a90c
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d43a9ef
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d43aa4d
    - _descriptorAtIndex:  : @24@0:8Q16  imp=0x7ff80d43aad6

## MTLPipelineBufferDescriptorInternal : MTLPipelineBufferDescriptor

- address: 0x7ff843e10030  ro: 0x7ff8410f2df0
- instance size: 16  ivar start: 8  flags: 0x10
  ivar _private : {MTLPipelineBufferDescriptorPrivate=""(?=""{?="mutability"b2}""{?="bits"Q})} @ 8 (size 8)
  instance methods (11):
    - dealloc  : v16@0:8  imp=0x7ff80d43a6f8
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d43a7a9
    - description  : @16@0:8  imp=0x7ff80d43a876
    - hash  : Q16@0:8  imp=0x7ff80d43a790
    - init  : @16@0:8  imp=0x7ff80d43a6b5
    - isEqual:  : c24@0:8@16  imp=0x7ff80d43a727
    - _descriptorPrivate  : r^{MTLPipelineBufferDescriptorPrivate=(?={?=b2}{?=Q})}16@0:8  imp=0x7ff80d43a8ec
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d43a801
    - mutability  : Q16@0:8  imp=0x7ff80d43a88a
    - isDefault  : c16@0:8  imp=0x7ff80d43a779
    - setMutability:  : v24@0:8Q16  imp=0x7ff80d43a89e

## MTLPointerType : MTLType

- address: 0x7ff843e114d0  ro: 0x7ff8411087e8
- instance size: 8  ivar start: 8  flags: 0x0
  property elementType : TQ,R,D
  property access : TQ,R,D
  property alignment : TQ,R,D
  property dataSize : TQ,R,D
  property elementIsArgumentBuffer : Tc,R,D
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4cf95a
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4cf964

## MTLPointerTypeInternal : MTLPointerType

- address: 0x7ff843e10850  ro: 0x7ff8411089a0
- instance size: 59  ivar start: 8  flags: 0x10
  ivar _dataType : Q @ 8 (size 8)
  ivar _elementType : Q @ 16 (size 8)
  ivar _elementTypeInfo : @"MTLType" @ 24 (size 8)
  ivar _access : Q @ 32 (size 8)
  ivar _alignment : Q @ 40 (size 8)
  ivar _dataSize : Q @ 48 (size 8)
  ivar _elementIsArgumentBuffer : c @ 56 (size 1)
  ivar _isConstantBuffer : c @ 57 (size 1)
  ivar _doRetain : c @ 58 (size 1)
  instance methods (18):
    - dealloc  : v16@0:8  imp=0x7ff80d4cfae3
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4cfe79
    - elementIsIndirectArgumentBuffer  : c16@0:8  imp=0x7ff80d4cfb81
    - access  : Q16@0:8  imp=0x7ff80d4cff82
    - alignment  : Q16@0:8  imp=0x7ff80d4cff93
    - dataType  : Q16@0:8  imp=0x7ff80d4cff60
    - elementArrayType  : @16@0:8  imp=0x7ff80d4cfbde
    - elementIsArgumentBuffer  : c16@0:8  imp=0x7ff80d4cfb70
    - elementStructType  : @16@0:8  imp=0x7ff80d4cfb92
    - elementType  : Q16@0:8  imp=0x7ff80d4cff71
    - structType  : @16@0:8  imp=0x7ff80d4cfbcc
    - elementTypeDescription  : @16@0:8  imp=0x7ff80d4cfb32
    - dataSize  : Q16@0:8  imp=0x7ff80d4cffa4
    - initWithElementType:elementTypeDescription:access:alignment:dataSize:elementIsIndirectArgumentBuffer:isConstantBuffer:doRetain:  : @68@0:8Q16@24Q32Q40Q48c56c60c64  imp=0x7ff80d4cf9df
    - formattedDescription:withPrintedTypes:  : @32@0:8Q16@24  imp=0x7ff80d4cfc18
    - initWithElementType:elementTypeDescription:access:alignment:dataSize:elementIsIndirectArgumentBuffer:isConstantBuffer:  : @64@0:8Q16@24Q32Q40Q48c56c60  imp=0x7ff80d4cfabb
    - isConstantBuffer  : c16@0:8  imp=0x7ff80d4cfb5f
    - setAlignment:dataSize:  : v32@0:8Q16Q24  imp=0x7ff80d4cfb43

## MTLPostVertexDumpOutput : NSObject

- address: 0x7ff843e109e0  ro: 0x7ff84110a268
- instance size: 56  ivar start: 8  flags: 0x10
  ivar _airMDType : @"NSString" @ 8 (size 8)
  ivar _dataType : Q @ 16 (size 8)
  ivar _pixelFormat : Q @ 24 (size 8)
  ivar _aluType : Q @ 32 (size 8)
  ivar _name : @"NSString" @ 40 (size 8)
  ivar _offset : Q @ 48 (size 8)
  property airMDType : T@"NSString",R,V_airMDType
  property dataType : TQ,R,V_dataType
  property pixelFormat : TQ,R,V_pixelFormat
  property aluType : TQ,R,V_aluType
  property name : T@"NSString",R,V_name
  property offset : TQ,R,V_offset
  instance methods (11):
    - dealloc  : v16@0:8  imp=0x7ff80d4d248b
    - description  : @16@0:8  imp=0x7ff80d4d26c1
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4d2703
    - name  : @16@0:8  imp=0x7ff80d4d27fc
    - dataType  : Q16@0:8  imp=0x7ff80d4d27de
    - offset  : Q16@0:8  imp=0x7ff80d4d2806
    - pixelFormat  : Q16@0:8  imp=0x7ff80d4d27e8
    - aluType  : Q16@0:8  imp=0x7ff80d4d27f2
    - airMDType  : @16@0:8  imp=0x7ff80d4d27d4
    - formattedDescription:withPrintedTypes:  : @32@0:8Q16@24  imp=0x7ff80d4d24d5
    - initWithAirMDType:dataType:pixelFormat:aluType:name:offset:  : @64@0:8@16Q24Q32Q40@48Q56  imp=0x7ff80d4d2405

## MTLPrecompiledData : NSObject

- address: 0x7ff843e153c8  ro: 0x7ff841103088
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _type : Q @ 8 (size 8)
  property type : TQ,V_type
  instance methods (2):
    - setType:  : v24@0:8Q16  imp=0x7ff80d4886a2
    - type  : Q16@0:8  imp=0x7ff80d488698

## MTLPrimitiveAccelerationStructureDescriptor : MTLAccelerationStructureDescriptor

- address: 0x7ff843e13a50  ro: 0x7ff8410eee00
- instance size: 48  ivar start: 16  flags: 0x0
  ivar _motionStartBorderMode : I @ 16 (size 4)
  ivar _motionEndBorderMode : I @ 20 (size 4)
  ivar _motionStartTime : f @ 24 (size 4)
  ivar _motionEndTime : f @ 28 (size 4)
  ivar _geometryDescriptors : @"NSArray" @ 32 (size 8)
  ivar _motionKeyframeCount : Q @ 40 (size 8)
  property geometryDescriptors : T@"NSArray",&,N,V_geometryDescriptors
  property motionStartBorderMode : TI,N,V_motionStartBorderMode
  property motionEndBorderMode : TI,N,V_motionEndBorderMode
  property motionStartTime : Tf,N,V_motionStartTime
  property motionEndTime : Tf,N,V_motionEndTime
  property motionKeyframeCount : TQ,N,V_motionKeyframeCount
  instance methods (17):
    - dealloc  : v16@0:8  imp=0x7ff80d3f88dd
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3f891f
    - hash  : Q16@0:8  imp=0x7ff80d3f8ba9
    - init  : @16@0:8  imp=0x7ff80d3f886c
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3f8a26
    - motionStartTime  : f16@0:8  imp=0x7ff80d3f8cd7
    - geometryDescriptors  : @16@0:8  imp=0x7ff80d3f8c75
    - motionEndTime  : f16@0:8  imp=0x7ff80d3f8cfb
    - motionKeyframeCount  : Q16@0:8  imp=0x7ff80d3f8d1f
    - motionEndBorderMode  : I16@0:8  imp=0x7ff80d3f8cb7
    - motionStartBorderMode  : I16@0:8  imp=0x7ff80d3f8c97
    - setGeometryDescriptors:  : v24@0:8@16  imp=0x7ff80d3f8c86
    - setMotionEndBorderMode:  : v20@0:8I16  imp=0x7ff80d3f8cc7
    - setMotionEndTime:  : v20@0:8f16  imp=0x7ff80d3f8d0d
    - setMotionKeyframeCount:  : v24@0:8Q16  imp=0x7ff80d3f8d30
    - setMotionStartBorderMode:  : v20@0:8I16  imp=0x7ff80d3f8ca7
    - setMotionStartTime:  : v20@0:8f16  imp=0x7ff80d3f8ce9
  class methods (1):
    - descriptor  : @16@0:8  imp=0x7ff80d3f8853

## MTLPrivateDataTable : NSObject

- address: 0x7ff843e12d30  ro: 0x7ff8410e5d60
- instance size: 8  ivar start: 8  flags: 0x10
  instance methods (4):
    - init  : @16@0:8  imp=0x7ff80d37fd0d
    - getPrivateDataAndOffset:privateData:privateDataOffset:  : c40@0:8@16^@24^Q32  imp=0x7ff80d37fd3c
    - releasePrivateData:privateDataOffset:  : v32@0:8^@16Q24  imp=0x7ff80d37fd78
    - setPrivateData:privateDataOffset:logState:  : v40@0:8@16Q24@32  imp=0x7ff80d37fd98

## MTLProfileControl : NSObject

- address: 0x7ff843e14360  ro: 0x7ff8410f39c0
- instance size: 11  ivar start: 8  flags: 0x0
  ivar _uscCliqueTraceLevel : C @ 8 (size 1)
  ivar _uscEmitPosition : c @ 9 (size 1)
  ivar _uscEmitThreadControlFlow : c @ 10 (size 1)
  property uscCliqueTraceLevel : TC,N,V_uscCliqueTraceLevel
  property uscEmitPosition : Tc,N,V_uscEmitPosition
  property uscEmitThreadControlFlow : Tc,N,V_uscEmitThreadControlFlow
  instance methods (11):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d43b65e
    - description  : @16@0:8  imp=0x7ff80d43b7a0
    - hash  : Q16@0:8  imp=0x7ff80d43b715
    - isEqual:  : c24@0:8@16  imp=0x7ff80d43b6b9
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d43b771
    - uscEmitPosition  : c16@0:8  imp=0x7ff80d43b7c7
    - setUscCliqueTraceLevel:  : v20@0:8C16  imp=0x7ff80d43b7be
    - setUscEmitPosition:  : v20@0:8c16  imp=0x7ff80d43b7d1
    - setUscEmitThreadControlFlow:  : v20@0:8c16  imp=0x7ff80d43b7e4
    - uscCliqueTraceLevel  : C16@0:8  imp=0x7ff80d43b7b4
    - uscEmitThreadControlFlow  : c16@0:8  imp=0x7ff80d43b7da

## MTLRasterizationRateLayerArray : NSObject

- address: 0x7ff843e13410  ro: 0x7ff8410ec8f0
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (3):
    - init  : @16@0:8  imp=0x7ff80d3f48d7
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d3f4906
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d3f490e

## MTLRasterizationRateLayerArrayInternal : MTLRasterizationRateLayerArray

- address: 0x7ff843e13460  ro: 0x7ff8410ec9a8
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _parent : @"MTLRasterizationRateMapDescriptor" @ 8 (size 8)
  instance methods (3):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d3f4958
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d3f4975
    - initWithParent:  : @24@0:8@16  imp=0x7ff80d3f4914

## MTLRasterizationRateLayerDescriptor : NSObject

- address: 0x7ff843e13370  ro: 0x7ff8410ec728
- instance size: 8  ivar start: 8  flags: 0x0
  property sampleCount : T{?=QQQ},D,N
  property maxSampleCount : T{?=QQQ},R,D,N
  property horizontalSampleStorage : T^f,R,D,N
  property verticalSampleStorage : T^f,R,D,N
  property horizontal : T@"MTLRasterizationRateSampleArray",R,D,N
  property vertical : T@"MTLRasterizationRateSampleArray",R,D,N
  instance methods (4):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3f400e
    - init  : @16@0:8  imp=0x7ff80d3f4016
    - initWithSampleCount:  : @40@0:8{?=QQQ}16  imp=0x7ff80d3f4051
    - initWithSampleCount:horizontal:vertical:  : @56@0:8{?=QQQ}16r^f40r^f48  imp=0x7ff80d3f4080
  class methods (1):
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3f3fa3

## MTLRasterizationRateLayerDescriptorInternal : MTLRasterizationRateLayerDescriptor

- address: 0x7ff843e13398  ro: 0x7ff8410ec860
- instance size: 80  ivar start: 8  flags: 0x0
  ivar _data : ^f @ 8 (size 8)
  ivar _size : {?="width"Q"height"Q"depth"Q} @ 16 (size 24)
  ivar _currentSampleCount : {?="width"Q"height"Q"depth"Q} @ 40 (size 24)
  ivar _horizontal : @"MTLRasterizationRateSampleArrayInternal" @ 64 (size 8)
  ivar _vertical : @"MTLRasterizationRateSampleArrayInternal" @ 72 (size 8)
  instance methods (16):
    - dealloc  : v16@0:8  imp=0x7ff80d3f42d9
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3f4341
    - description  : @16@0:8  imp=0x7ff80d3f44d5
    - hash  : Q16@0:8  imp=0x7ff80d3f448c
    - init  : @16@0:8  imp=0x7ff80d3f4092
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3f43f1
    - setSampleCount:  : v40@0:8{?=QQQ}16  imp=0x7ff80d3f48b9
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d3f44e9
    - sampleCount  : {?=QQQ}16@0:8  imp=0x7ff80d3f4899
    - horizontal  : @16@0:8  imp=0x7ff80d3f4877
    - horizontalSampleStorage  : ^f16@0:8  imp=0x7ff80d3f4846
    - initWithSampleCount:  : @40@0:8{?=QQQ}16  imp=0x7ff80d3f40cc
    - verticalSampleStorage  : ^f16@0:8  imp=0x7ff80d3f4857
    - initWithSampleCount:horizontal:vertical:  : @56@0:8{?=QQQ}16r^f40r^f48  imp=0x7ff80d3f423b
    - maxSampleCount  : {?=QQQ}16@0:8  imp=0x7ff80d3f4826
    - vertical  : @16@0:8  imp=0x7ff80d3f4888

## MTLRasterizationRateMapDescriptor : NSObject

- address: 0x7ff843e13528  ro: 0x7ff8410ecd30
- instance size: 8  ivar start: 8  flags: 0x0
  property layers : T@"MTLRasterizationRateLayerArray",R,D,N
  property screenSize : T{?=QQQ},D,N
  property label : T@"NSString",C,D,N
  property layerCount : TQ,R,D,N
  instance methods (3):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3f5450
    - layerAtIndex:  : @24@0:8Q16  imp=0x7ff80d3f553d
    - setLayer:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d3f5545
  class methods (4):
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3f53e5
    - rasterizationRateMapDescriptorWithScreenSize:layer:  : @48@0:8{?=QQQ}16@40  imp=0x7ff80d3f5475
    - rasterizationRateMapDescriptorWithScreenSize:layerCount:layers:  : @56@0:8{?=QQQ}16Q40r^@48  imp=0x7ff80d3f54b4
    - rasterizationRateMapDescriptorWithScreenSize:  : @40@0:8{?=QQQ}16  imp=0x7ff80d3f5458

## MTLRasterizationRateMapDescriptorInternal : MTLRasterizationRateMapDescriptor

- address: 0x7ff843e134b0  ro: 0x7ff8410ecc40
- instance size: 88  ivar start: 8  flags: 0x14
  ivar _screenSize : {?="width"Q"height"Q"depth"Q} @ 8 (size 24)
  ivar _label : @"NSString" @ 32 (size 8)
  ivar _layers : {vector<MTLRasterizationRateLayerDescriptor *, std::allocator<MTLRasterizationRateLayerDescriptor *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<MTLRasterizationRateLayerDescriptor **, std::allocator<MTLRasterizationRateLayerDescriptor *>>="__value_"^@}} @ 40 (size 24)
  ivar _layerAccessor : @"MTLRasterizationRateLayerArrayInternal" @ 64 (size 8)
  ivar _skipSampleValidationAndInterpolation : c @ 72 (size 1)
  ivar _skipSampleValidationAndApplySampleAtTileGranularity : c @ 73 (size 1)
  ivar _minFactor : f @ 76 (size 4)
  ivar _mutability : Q @ 80 (size 8)
  property skipSampleValidationAndInterpolation : Tc,N,V_skipSampleValidationAndInterpolation
  property skipSampleValidationAndApplySampleAtTileGranularity : Tc,N,V_skipSampleValidationAndApplySampleAtTileGranularity
  property mutability : TQ,N,V_mutability
  property minFactor : Tf,N,V_minFactor
  instance methods (27):
    - dealloc  : Vv16@0:8  imp=0x7ff80d3f4b6b
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3f4a48
    - description  : @16@0:8  imp=0x7ff80d3f4fc1
    - hash  : Q16@0:8  imp=0x7ff80d3f4eed
    - init  : @16@0:8  imp=0x7ff80d3f4992
    - isEqual:  : c24@0:8@16  imp=0x7ff80d3f4d47
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d3f53a1
    - .cxx_construct  : @16@0:8  imp=0x7ff80d3f53c5
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d3f4fd5
    - label  : @16@0:8  imp=0x7ff80d3f537f
    - layerCount  : Q16@0:8  imp=0x7ff80d3f4cb8
    - layerPointer:  : r^@24@0:8^Q16  imp=0x7ff80d3f4cf6
    - minFactor  : f16@0:8  imp=0x7ff80d3f535b
    - mutability  : Q16@0:8  imp=0x7ff80d3f5339
    - screenSize  : {?=QQQ}16@0:8  imp=0x7ff80d3f52b9
    - setLabel:  : v24@0:8@16  imp=0x7ff80d3f5390
    - layers  : @16@0:8  imp=0x7ff80d3f4ca7
    - initWithScreenSize:  : @40@0:8{?=QQQ}16  imp=0x7ff80d3f4a15
    - layerAtIndex:  : @24@0:8Q16  imp=0x7ff80d3f4c0b
    - setLayer:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d3f4c34
    - setMinFactor:  : v20@0:8f16  imp=0x7ff80d3f536d
    - setMutability:  : v24@0:8Q16  imp=0x7ff80d3f534a
    - setScreenSize:  : v40@0:8{?=QQQ}16  imp=0x7ff80d3f52d9
    - setSkipSampleValidationAndApplySampleAtTileGranularity:  : v20@0:8c16  imp=0x7ff80d3f5329
    - setSkipSampleValidationAndInterpolation:  : v20@0:8c16  imp=0x7ff80d3f5308
    - skipSampleValidationAndApplySampleAtTileGranularity  : c16@0:8  imp=0x7ff80d3f5318
    - skipSampleValidationAndInterpolation  : c16@0:8  imp=0x7ff80d3f52f7

## MTLRasterizationRateSampleArray : NSObject

- address: 0x7ff843e132f8  ro: 0x7ff8410ec518
- instance size: 8  ivar start: 8  flags: 0x0

## MTLRasterizationRateSampleArrayInternal : MTLRasterizationRateSampleArray

- address: 0x7ff843e13320  ro: 0x7ff8410ec5f0
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _data : ^f @ 8 (size 8)
  ivar _count : Q @ 16 (size 8)
  instance methods (4):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d3f3f0c
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d3f3f45
    - __getRawArray:  : ^f24@0:8^Q16  imp=0x7ff80d3f3f84
    - initWithData:numElements:  : @32@0:8^f16Q24  imp=0x7ff80d3f3eb6

## MTLRenderPassAttachmentDescriptor : NSObject

- address: 0x7ff843e114f8  ro: 0x7ff8411049f8
- instance size: 8  ivar start: 8  flags: 0x0
  property texture : T@"<MTLTexture>",&,D,N
  property level : TQ,D,N
  property slice : TQ,D,N
  property depthPlane : TQ,D,N
  property resolveTexture : T@"<MTLTexture>",&,D,N
  property resolveLevel : TQ,D,N
  property resolveSlice : TQ,D,N
  property resolveDepthPlane : TQ,D,N
  property loadAction : TQ,D,N
  property storeAction : TQ,D,N
  property storeActionOptions : TQ,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4c6896

## MTLRenderPassColorAttachmentDescriptor : MTLRenderPassAttachmentDescriptor

- address: 0x7ff843e11520  ro: 0x7ff841104aa0
- instance size: 8  ivar start: 8  flags: 0x0
  property clearColor : T{?=dddd},D,N
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d35ebe5
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d35ebef

## MTLRenderPassColorAttachmentDescriptorArray : NSObject

- address: 0x7ff843e11548  ro: 0x7ff841105b70
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (3):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d4c7bb1
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4c7bb9
    - _descriptorAtIndex:  : @24@0:8Q16  imp=0x7ff80d4c7bbf
  class methods (1):
    - alloc  : @16@0:8  imp=0x7ff80d35eb22

## MTLRenderPassColorAttachmentDescriptorArrayInternal : MTLRenderPassColorAttachmentDescriptorArray

- address: 0x7ff843e10620  ro: 0x7ff841105c68
- instance size: 88  ivar start: 8  flags: 0x10
  ivar _color_descriptors : [8@"MTLRenderPassColorAttachmentDescriptorInternal"] @ 8 (size 64)
  ivar _depth_descriptor : @"MTLRenderPassDepthAttachmentDescriptorInternal" @ 72 (size 8)
  ivar _stencil_descriptor : @"MTLRenderPassStencilAttachmentDescriptorInternal" @ 80 (size 8)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff80d367911
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d35eb87
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4c7bc7
    - _descriptorAtIndex:  : @24@0:8Q16  imp=0x7ff80d4c7c50

## MTLRenderPassColorAttachmentDescriptorInternal : MTLRenderPassColorAttachmentDescriptor

- address: 0x7ff843e10530  ro: 0x7ff841105970
- instance size: 184  ivar start: 8  flags: 0x10
  ivar _private : {MTLRenderPassAttachmentDescriptorPrivate="texture"@"<MTLTextureImplementation>""level"Q"slice"Q"depthPlane"Q"loadAction"Q"storeAction"Q"storeActionOptions"Q"clearColor"{?="red"d"green"d"blue"d"alpha"d}"clearDepth"d"clearStencil"I"stencilResolveFilter"Q"resolveTexture"@"<MTLTextureImplementation>""resolveLevel"Q"resolveSlice"Q"resolveDepthPlane"Q"resolveFilter"Q"width"Q"height"Q"yInvert"c} @ 8 (size 176)
  instance methods (34):
    - dealloc  : v16@0:8  imp=0x7ff80d36798e
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4c68b0
    - description  : @16@0:8  imp=0x7ff80d4c6e48
    - hash  : Q16@0:8  imp=0x7ff80d4c6a3a
    - init  : @16@0:8  imp=0x7ff80d35ec5a
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4c69d8
    - texture  : @16@0:8  imp=0x7ff80d3605c6
    - setStoreAction:  : v24@0:8Q16  imp=0x7ff80d35ed4e
    - _descriptorPrivate  : r^{MTLRenderPassAttachmentDescriptorPrivate=@QQQQQQ{?=dddd}dIQ@QQQQQQc}16@0:8  imp=0x7ff80d4c6f61
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4c6a53
    - level  : Q16@0:8  imp=0x7ff80d3605f8
    - loadAction  : Q16@0:8  imp=0x7ff80d36062e
    - resolveTexture  : @16@0:8  imp=0x7ff80d360652
    - setClearColor:  : v48@0:8{?=dddd}16  imp=0x7ff80d35ed72
    - setLoadAction:  : v24@0:8Q16  imp=0x7ff80d35ed3c
    - setResolveTexture:  : v24@0:8@16  imp=0x7ff80d4c6e5c
    - setStoreActionOptions:  : v24@0:8Q16  imp=0x7ff80d4c6f4f
    - setTexture:  : v24@0:8@16  imp=0x7ff80d35ece6
    - slice  : Q16@0:8  imp=0x7ff80d36060a
    - storeAction  : Q16@0:8  imp=0x7ff80d35ed60
    - clearColor  : {?=dddd}16@0:8  imp=0x7ff80d3605d7
    - setLevel:  : v24@0:8Q16  imp=0x7ff80d4c6eb4
    - yInvert  : c16@0:8  imp=0x7ff80d4c6f3a
    - depthPlane  : Q16@0:8  imp=0x7ff80d36061c
    - resolveDepthPlane  : Q16@0:8  imp=0x7ff80d36068b
    - resolveLevel  : Q16@0:8  imp=0x7ff80d360664
    - resolveSlice  : Q16@0:8  imp=0x7ff80d360676
    - setDepthPlane:  : v24@0:8Q16  imp=0x7ff80d4c6ed8
    - setResolveDepthPlane:  : v24@0:8Q16  imp=0x7ff80d4c6f11
    - setResolveLevel:  : v24@0:8Q16  imp=0x7ff80d4c6eea
    - setResolveSlice:  : v24@0:8Q16  imp=0x7ff80d4c6efc
    - setSlice:  : v24@0:8Q16  imp=0x7ff80d4c6ec6
    - setYInvert:  : v20@0:8c16  imp=0x7ff80d4c6f26
    - storeActionOptions  : Q16@0:8  imp=0x7ff80d360640
  class methods (1):
    - attachmentDescriptor  : @16@0:8  imp=0x7ff80d4c689e

## MTLRenderPassDepthAttachmentDescriptor : MTLRenderPassAttachmentDescriptor

- address: 0x7ff843e11570  ro: 0x7ff841104b58
- instance size: 8  ivar start: 8  flags: 0x0
  property clearDepth : Td,D,N
  property depthResolveFilter : TQ,D,N
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d35ef04
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d35ef0e

## MTLRenderPassDepthAttachmentDescriptorInternal : MTLRenderPassDepthAttachmentDescriptor

- address: 0x7ff843e10558  ro: 0x7ff841105a28
- instance size: 184  ivar start: 8  flags: 0x10
  ivar _private : {MTLRenderPassAttachmentDescriptorPrivate="texture"@"<MTLTextureImplementation>""level"Q"slice"Q"depthPlane"Q"loadAction"Q"storeAction"Q"storeActionOptions"Q"clearColor"{?="red"d"green"d"blue"d"alpha"d}"clearDepth"d"clearStencil"I"stencilResolveFilter"Q"resolveTexture"@"<MTLTextureImplementation>""resolveLevel"Q"resolveSlice"Q"resolveDepthPlane"Q"resolveFilter"Q"width"Q"height"Q"yInvert"c} @ 8 (size 176)
  instance methods (36):
    - dealloc  : v16@0:8  imp=0x7ff80d3679e4
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4c6f83
    - description  : @16@0:8  imp=0x7ff80d4c7451
    - hash  : Q16@0:8  imp=0x7ff80d4c7044
    - init  : @16@0:8  imp=0x7ff80d35ef79
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4c6fe2
    - texture  : @16@0:8  imp=0x7ff80d3606a0
    - setStoreAction:  : v24@0:8Q16  imp=0x7ff80d35f065
    - _descriptorPrivate  : r^{MTLRenderPassAttachmentDescriptorPrivate=@QQQQQQ{?=dddd}dIQ@QQQQQQc}16@0:8  imp=0x7ff80d4c757f
    - clearDepth  : d16@0:8  imp=0x7ff80d3606b1
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4c705d
    - level  : Q16@0:8  imp=0x7ff80d3606d9
    - loadAction  : Q16@0:8  imp=0x7ff80d36070f
    - resolveTexture  : @16@0:8  imp=0x7ff80d360745
    - setClearDepth:  : v24@0:8d16  imp=0x7ff80d35f077
    - setLoadAction:  : v24@0:8Q16  imp=0x7ff80d35f053
    - setResolveTexture:  : v24@0:8@16  imp=0x7ff80d4c7465
    - setStoreActionOptions:  : v24@0:8Q16  imp=0x7ff80d4c7558
    - setTexture:  : v24@0:8@16  imp=0x7ff80d35effd
    - slice  : Q16@0:8  imp=0x7ff80d3606eb
    - storeAction  : Q16@0:8  imp=0x7ff80d360721
    - setLevel:  : v24@0:8Q16  imp=0x7ff80d4c74bd
    - yInvert  : c16@0:8  imp=0x7ff80d4c7543
    - depthPlane  : Q16@0:8  imp=0x7ff80d3606fd
    - depthResolveFilter  : Q16@0:8  imp=0x7ff80d3606c4
    - resolveDepthPlane  : Q16@0:8  imp=0x7ff80d36077e
    - resolveLevel  : Q16@0:8  imp=0x7ff80d360757
    - resolveSlice  : Q16@0:8  imp=0x7ff80d360769
    - setDepthPlane:  : v24@0:8Q16  imp=0x7ff80d4c74e1
    - setDepthResolveFilter:  : v24@0:8Q16  imp=0x7ff80d4c756a
    - setResolveDepthPlane:  : v24@0:8Q16  imp=0x7ff80d4c751a
    - setResolveLevel:  : v24@0:8Q16  imp=0x7ff80d4c74f3
    - setResolveSlice:  : v24@0:8Q16  imp=0x7ff80d4c7505
    - setSlice:  : v24@0:8Q16  imp=0x7ff80d4c74cf
    - setYInvert:  : v20@0:8c16  imp=0x7ff80d4c752f
    - storeActionOptions  : Q16@0:8  imp=0x7ff80d360733
  class methods (1):
    - attachmentDescriptor  : @16@0:8  imp=0x7ff80d4c6f71

## MTLRenderPassDescriptor : NSObject

- address: 0x7ff843e11598  ro: 0x7ff841106180
- instance size: 40  ivar start: 8  flags: 0x0
  ivar _imageblockSampleLength : Q @ 8 (size 8)
  ivar _threadgroupMemoryLength : Q @ 16 (size 8)
  ivar _tileWidth : Q @ 24 (size 8)
  ivar _tileHeight : Q @ 32 (size 8)
  property colorAttachments : T@"MTLRenderPassColorAttachmentDescriptorArray",R,D
  property depthAttachment : T@"MTLRenderPassDepthAttachmentDescriptor",C,D,N
  property stencilAttachment : T@"MTLRenderPassStencilAttachmentDescriptor",C,D,N
  property visibilityResultBuffer : T@"<MTLBuffer>",&,D,N
  property renderTargetArrayLength : TQ,D,N
  property imageblockSampleLength : TQ,N,V_imageblockSampleLength
  property threadgroupMemoryLength : TQ,N,V_threadgroupMemoryLength
  property tileWidth : TQ,N,V_tileWidth
  property tileHeight : TQ,N,V_tileHeight
  property defaultRasterSampleCount : TQ,D,N
  property renderTargetWidth : TQ,D,N
  property renderTargetHeight : TQ,D,N
  property rasterizationRateMap : T@"<MTLRasterizationRateMap>",&,D,N
  property sampleBufferAttachments : T@"MTLRenderPassSampleBufferAttachmentDescriptorArray",R,D
  instance methods (11):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4c813a
    - imageblockSampleLength  : Q16@0:8  imp=0x7ff80d4c8150
    - threadgroupMemoryLength  : Q16@0:8  imp=0x7ff80d4c8164
    - tileHeight  : Q16@0:8  imp=0x7ff80d4c818c
    - tileWidth  : Q16@0:8  imp=0x7ff80d4c8178
    - getSamplePositions:count:  : Q32@0:8^{?=ff}16Q24  imp=0x7ff80d4c8148
    - setImageblockSampleLength:  : v24@0:8Q16  imp=0x7ff80d4c815a
    - setSamplePositions:count:  : v32@0:8r^{?=ff}16Q24  imp=0x7ff80d4c8142
    - setThreadgroupMemoryLength:  : v24@0:8Q16  imp=0x7ff80d4c816e
    - setTileHeight:  : v24@0:8Q16  imp=0x7ff80d4c8196
    - setTileWidth:  : v24@0:8Q16  imp=0x7ff80d4c8182
  class methods (3):
    - alloc  : @16@0:8  imp=0x7ff80d35e9ed
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d35e9f7
    - renderPassDescriptor  : @16@0:8  imp=0x7ff80d35e9d4

## MTLRenderPassDescriptorInternal : MTLRenderPassDescriptor

- address: 0x7ff843e10670  ro: 0x7ff8411062d0
- instance size: 240  ivar start: 40  flags: 0x10
  ivar _private : {MTLRenderPassDescriptorPrivate="attachments"@"MTLRenderPassColorAttachmentDescriptorArrayInternal""visibilityResultBuffer"@"<MTLBuffer>""renderTargetWidth"Q"renderTargetHeight"Q"defaultColorSampleCount"Q"fineGrainedBackgroundVisibilityEnabled"c"skipEmptyTilesOnClearEnabled"c"ditherEnabled"c"openGLModeEnabled"c"renderTargetArrayLength"Q"tileWidth"Q"tileHeight"Q""(?="defaultSampleCount"Q"defaultRasterSampleCount"Q)"imageBlockSampleLength"Q"threadgroupMemoryLength"Q"customSamplePositions"[8{?="x"f"y"f}]"numCustomSamplePositions"Q"rasterizationRateMap"@"<MTLRasterizationRateMap>""sampleBufferAttachments"@"MTLRenderPassSampleBufferAttachmentDescriptorArrayInternal""pointCoordYFlipEnabled"c"binaryArchives"@"NSArray"} @ 40 (size 200)
  instance methods (51):
    - dealloc  : v16@0:8  imp=0x7ff80d36789a
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4c90c2
    - description  : @16@0:8  imp=0x7ff80d4c90ae
    - hash  : Q16@0:8  imp=0x7ff80d4c82d2
    - init  : @16@0:8  imp=0x7ff80d35ea62
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4c84a4
    - depthAttachment  : @16@0:8  imp=0x7ff80d35ee92
    - _descriptorPrivate  : r^{MTLRenderPassDescriptorPrivate=@@QQQccccQQQ(?=QQ)QQ[8{?=ff}]Q@@c@}16@0:8  imp=0x7ff80d4c979a
    - binaryArchives  : @16@0:8  imp=0x7ff80d4c9427
    - colorAttachments  : @16@0:8  imp=0x7ff80d35eb76
    - defaultColorSampleCount  : Q16@0:8  imp=0x7ff80d4c9313
    - defaultRasterSampleCount  : Q16@0:8  imp=0x7ff80d4c94de
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4c8a74
    - imageblockSampleLength  : Q16@0:8  imp=0x7ff80d4c944e
    - openGLModeEnabled  : c16@0:8  imp=0x7ff80d4c939f
    - rasterizationRateMap  : @16@0:8  imp=0x7ff80d4c94f0
    - renderTargetArrayLength  : Q16@0:8  imp=0x7ff80d360143
    - renderTargetHeight  : Q16@0:8  imp=0x7ff80d4c92ef
    - renderTargetWidth  : Q16@0:8  imp=0x7ff80d4c92dd
    - sampleBufferAttachments  : @16@0:8  imp=0x7ff80d4c97aa
    - setBinaryArchives:  : v24@0:8@16  imp=0x7ff80d4c93da
    - setRasterizationRateMap:  : v24@0:8@16  imp=0x7ff80d4c9505
    - setVisibilityResultBuffer:  : v24@0:8@16  imp=0x7ff80d35f280
    - stencilAttachment  : @16@0:8  imp=0x7ff80d35f08a
    - threadgroupMemoryLength  : Q16@0:8  imp=0x7ff80d4c9472
    - tileHeight  : Q16@0:8  imp=0x7ff80d4c94ba
    - tileWidth  : Q16@0:8  imp=0x7ff80d4c9496
    - validate:width:height:  : c40@0:8@16^Q24^Q32  imp=0x7ff80d35f8f4
    - visibilityResultBuffer  : @16@0:8  imp=0x7ff80d36090a
    - setFineGrainedBackgroundVisibilityEnabled:  : v20@0:8c16  imp=0x7ff80d4c9325
    - setRenderTargetHeight:  : v24@0:8Q16  imp=0x7ff80d36fe75
    - setRenderTargetWidth:  : v24@0:8Q16  imp=0x7ff80d36fe63
    - ditherEnabled  : c16@0:8  imp=0x7ff80d4c937c
    - fineGrainedBackgroundVisibilityEnabled  : c16@0:8  imp=0x7ff80d4c9336
    - getSamplePositions:count:  : Q32@0:8^{?=ff}16Q24  imp=0x7ff80d4c96e3
    - pointCoordYFlipEnabled  : c16@0:8  imp=0x7ff80d4c93c5
    - setDefaultColorSampleCount:  : v24@0:8Q16  imp=0x7ff80d4c9301
    - setDefaultRasterSampleCount:  : v24@0:8Q16  imp=0x7ff80d4c94cc
    - setDepthAttachment:  : v24@0:8@16  imp=0x7ff80d4c81ba
    - setDitherEnabled:  : v20@0:8c16  imp=0x7ff80d4c936b
    - setImageblockSampleLength:  : v24@0:8Q16  imp=0x7ff80d4c943c
    - setOpenGLModeEnabled:  : v20@0:8c16  imp=0x7ff80d4c938e
    - setPointCoordYFlipEnabled:  : v20@0:8c16  imp=0x7ff80d4c93b1
    - setRenderTargetArrayLength:  : v24@0:8Q16  imp=0x7ff80d4c92cb
    - setSamplePositions:count:  : v32@0:8r^{?=ff}16Q24  imp=0x7ff80d4c9555
    - setSkipEmptyTilesOnClearEnabled:  : v20@0:8c16  imp=0x7ff80d4c9348
    - setStencilAttachment:  : v24@0:8@16  imp=0x7ff80d4c8246
    - setThreadgroupMemoryLength:  : v24@0:8Q16  imp=0x7ff80d4c9460
    - setTileHeight:  : v24@0:8Q16  imp=0x7ff80d4c94a8
    - setTileWidth:  : v24@0:8Q16  imp=0x7ff80d4c9484
    - skipEmptyTilesOnClearEnabled  : c16@0:8  imp=0x7ff80d4c9359
  class methods (1):
    - renderPassDescriptor  : @16@0:8  imp=0x7ff80d4c81a0

## MTLRenderPassSampleBufferAttachmentDescriptor : NSObject

- address: 0x7ff843e15440  ro: 0x7ff841105d68
- instance size: 8  ivar start: 8  flags: 0x0
  property sampleBuffer : T@"<MTLCounterSampleBuffer>",&,D,N
  property startOfVertexSampleIndex : TQ,D,N
  property endOfVertexSampleIndex : TQ,D,N
  property startOfFragmentSampleIndex : TQ,D,N
  property endOfFragmentSampleIndex : TQ,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4c7d00
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4c7c8b
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4c7c95

## MTLRenderPassSampleBufferAttachmentDescriptorArray : NSObject

- address: 0x7ff843e154e0  ro: 0x7ff841105eb0
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (2):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d4c7ffa
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4c8002
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4c7f85
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4c7f8f

## MTLRenderPassSampleBufferAttachmentDescriptorArrayInternal : MTLRenderPassSampleBufferAttachmentDescriptorArray

- address: 0x7ff843e15508  ro: 0x7ff841105f68
- instance size: 40  ivar start: 8  flags: 0x10
  ivar _sampleDescriptors : [4@"MTLRenderPassSampleBufferAttachmentDescriptorInternal"] @ 8 (size 32)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff80d4c8008
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d4c8069
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4c80c7
    - _descriptorAtIndex:  : @24@0:8Q16  imp=0x7ff80d4c8129

## MTLRenderPassSampleBufferAttachmentDescriptorInternal : MTLRenderPassSampleBufferAttachmentDescriptor

- address: 0x7ff843e15468  ro: 0x7ff841105e20
- instance size: 48  ivar start: 8  flags: 0x10
  ivar _private : {MTLRenderPassSampleBufferAttachmentDescriptorPrivate="sampleBuffer"@"<MTLCounterSampleBuffer>""startOfVertexSampleIndex"Q"endOfVertexSampleIndex"Q"startOfFragmentSampleIndex"Q"endOfFragmentSampleIndex"Q} @ 8 (size 40)
  instance methods (16):
    - dealloc  : v16@0:8  imp=0x7ff80d4c7d4e
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4c7e7f
    - hash  : Q16@0:8  imp=0x7ff80d4c7f6c
    - init  : @16@0:8  imp=0x7ff80d4c7d08
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4c7ed6
    - _descriptorPrivate  : r^{MTLRenderPassSampleBufferAttachmentDescriptorPrivate=@QQQQ}16@0:8  imp=0x7ff80d4c7d90
    - endOfFragmentSampleIndex  : Q16@0:8  imp=0x7ff80d4c7e6d
    - endOfVertexSampleIndex  : Q16@0:8  imp=0x7ff80d4c7e25
    - sampleBuffer  : @16@0:8  imp=0x7ff80d4c7dde
    - setSampleBuffer:  : v24@0:8@16  imp=0x7ff80d4c7da0
    - startOfFragmentSampleIndex  : Q16@0:8  imp=0x7ff80d4c7e49
    - startOfVertexSampleIndex  : Q16@0:8  imp=0x7ff80d4c7e01
    - setEndOfFragmentSampleIndex:  : v24@0:8Q16  imp=0x7ff80d4c7e5b
    - setEndOfVertexSampleIndex:  : v24@0:8Q16  imp=0x7ff80d4c7e13
    - setStartOfFragmentSampleIndex:  : v24@0:8Q16  imp=0x7ff80d4c7e37
    - setStartOfVertexSampleIndex:  : v24@0:8Q16  imp=0x7ff80d4c7def

## MTLRenderPassStencilAttachmentDescriptor : MTLRenderPassAttachmentDescriptor

- address: 0x7ff843e115c0  ro: 0x7ff841104c10
- instance size: 8  ivar start: 8  flags: 0x0
  property clearStencil : TI,D,N
  property stencilResolveFilter : TQ,D,N
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d35f0fc
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d35f106

## MTLRenderPassStencilAttachmentDescriptorInternal : MTLRenderPassStencilAttachmentDescriptor

- address: 0x7ff843e10580  ro: 0x7ff841105ae0
- instance size: 184  ivar start: 8  flags: 0x10
  ivar _private : {MTLRenderPassAttachmentDescriptorPrivate="texture"@"<MTLTextureImplementation>""level"Q"slice"Q"depthPlane"Q"loadAction"Q"storeAction"Q"storeActionOptions"Q"clearColor"{?="red"d"green"d"blue"d"alpha"d}"clearDepth"d"clearStencil"I"stencilResolveFilter"Q"resolveTexture"@"<MTLTextureImplementation>""resolveLevel"Q"resolveSlice"Q"resolveDepthPlane"Q"resolveFilter"Q"width"Q"height"Q"yInvert"c} @ 8 (size 176)
  instance methods (36):
    - dealloc  : v16@0:8  imp=0x7ff80d367a3a
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4c75a1
    - description  : @16@0:8  imp=0x7ff80d4c7a76
    - hash  : Q16@0:8  imp=0x7ff80d4c7662
    - init  : @16@0:8  imp=0x7ff80d35f171
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4c7600
    - texture  : @16@0:8  imp=0x7ff80d360793
    - setStoreAction:  : v24@0:8Q16  imp=0x7ff80d35f25d
    - _descriptorPrivate  : r^{MTLRenderPassAttachmentDescriptorPrivate=@QQQQQQ{?=dddd}dIQ@QQQQQQc}16@0:8  imp=0x7ff80d4c7ba1
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4c767b
    - level  : Q16@0:8  imp=0x7ff80d3607c7
    - loadAction  : Q16@0:8  imp=0x7ff80d3607fd
    - resolveTexture  : @16@0:8  imp=0x7ff80d360833
    - setClearStencil:  : v20@0:8I16  imp=0x7ff80d35f26f
    - setLoadAction:  : v24@0:8Q16  imp=0x7ff80d35f24b
    - setResolveTexture:  : v24@0:8@16  imp=0x7ff80d4c7a8a
    - setStoreActionOptions:  : v24@0:8Q16  imp=0x7ff80d4c7b8f
    - setTexture:  : v24@0:8@16  imp=0x7ff80d35f1f5
    - slice  : Q16@0:8  imp=0x7ff80d3607d9
    - stencilResolveFilter  : Q16@0:8  imp=0x7ff80d3607b5
    - storeAction  : Q16@0:8  imp=0x7ff80d36080f
    - setLevel:  : v24@0:8Q16  imp=0x7ff80d4c7ae2
    - yInvert  : c16@0:8  imp=0x7ff80d4c7b7a
    - clearStencil  : I16@0:8  imp=0x7ff80d3607a4
    - depthPlane  : Q16@0:8  imp=0x7ff80d3607eb
    - resolveDepthPlane  : Q16@0:8  imp=0x7ff80d36086c
    - resolveLevel  : Q16@0:8  imp=0x7ff80d360845
    - resolveSlice  : Q16@0:8  imp=0x7ff80d360857
    - setDepthPlane:  : v24@0:8Q16  imp=0x7ff80d4c7b06
    - setResolveDepthPlane:  : v24@0:8Q16  imp=0x7ff80d4c7b51
    - setResolveLevel:  : v24@0:8Q16  imp=0x7ff80d4c7b2a
    - setResolveSlice:  : v24@0:8Q16  imp=0x7ff80d4c7b3c
    - setSlice:  : v24@0:8Q16  imp=0x7ff80d4c7af4
    - setStencilResolveFilter:  : v24@0:8Q16  imp=0x7ff80d4c7b18
    - setYInvert:  : v20@0:8c16  imp=0x7ff80d4c7b66
    - storeActionOptions  : Q16@0:8  imp=0x7ff80d360821
  class methods (1):
    - attachmentDescriptor  : @16@0:8  imp=0x7ff80d4c758f

## MTLRenderPipelineColorAttachmentDescriptor : NSObject

- address: 0x7ff843e115e8  ro: 0x7ff84110a808
- instance size: 8  ivar start: 8  flags: 0x0
  property pixelFormat : TQ,D,N
  property blendingEnabled : Tc,D,N,GisBlendingEnabled
  property sourceRGBBlendFactor : TQ,D,N
  property destinationRGBBlendFactor : TQ,D,N
  property rgbBlendOperation : TQ,D,N
  property sourceAlphaBlendFactor : TQ,D,N
  property destinationAlphaBlendFactor : TQ,D,N
  property alphaBlendOperation : TQ,D,N
  property writeMask : TQ,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4d3d11
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d362d78
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d362d82

## MTLRenderPipelineColorAttachmentDescriptorArray : NSObject

- address: 0x7ff843e11610  ro: 0x7ff84110af00
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (2):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d4d79cb
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4d79d3
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d360bde
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d360be8

## MTLRenderPipelineColorAttachmentDescriptorArrayInternal : MTLRenderPipelineColorAttachmentDescriptorArray

- address: 0x7ff843e10ad0  ro: 0x7ff84110afb8
- instance size: 72  ivar start: 8  flags: 0x10
  ivar _descriptors : [8@"MTLRenderPipelineColorAttachmentDescriptorInternal"] @ 8 (size 64)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff80d3668b5
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d362d1a
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4d79dc
    - _descriptorAtIndex:  : @24@0:8Q16  imp=0x7ff80d365551

## MTLRenderPipelineColorAttachmentDescriptorInternal : MTLRenderPipelineColorAttachmentDescriptor

- address: 0x7ff843e10a30  ro: 0x7ff84110a8c0
- instance size: 16  ivar start: 8  flags: 0x10
  ivar _private : {MTLRenderPipelineAttachmentDescriptorPrivate=""(?=""{?="blendingEnabled"b1"rgbBlendOperation"b3"alphaBlendOperation"b3"sourceRGBBlendFactor"b5"sourceAlphaBlendFactor"b5"destinationRGBBlendFactor"b5"destinationAlphaBlendFactor"b5"writeMask"b4"logicOpEnabled"b1"logicOp"b4"pixelFormat"b28}""{?="bits"Q})} @ 8 (size 8)
  instance methods (26):
    - dealloc  : v16@0:8  imp=0x7ff80d366916
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4d45a4
    - description  : @16@0:8  imp=0x7ff80d4d4671
    - hash  : Q16@0:8  imp=0x7ff80d4d458b
    - init  : @16@0:8  imp=0x7ff80d362def
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4d4539
    - setPixelFormat:  : v24@0:8Q16  imp=0x7ff80d362e34
    - _descriptorPrivate  : r^{MTLRenderPipelineAttachmentDescriptorPrivate=(?={?=b1b3b3b5b5b5b5b4b1b4b28}{?=Q})}16@0:8  imp=0x7ff80d36662e
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4d45fc
    - isBlendingEnabled  : c16@0:8  imp=0x7ff80d365579
    - pixelFormat  : Q16@0:8  imp=0x7ff80d365563
    - setWriteMask:  : v24@0:8Q16  imp=0x7ff80d362e5a
    - writeMask  : Q16@0:8  imp=0x7ff80d36558c
    - setDestinationAlphaBlendFactor:  : v24@0:8Q16  imp=0x7ff80d362eeb
    - setBlendingEnabled:  : v20@0:8c16  imp=0x7ff80d362e80
    - setDestinationRGBBlendFactor:  : v24@0:8Q16  imp=0x7ff80d362f10
    - alphaBlendOperation  : Q16@0:8  imp=0x7ff80d4d46c8
    - destinationAlphaBlendFactor  : Q16@0:8  imp=0x7ff80d4d46b1
    - destinationRGBBlendFactor  : Q16@0:8  imp=0x7ff80d3655ba
    - rgbBlendOperation  : Q16@0:8  imp=0x7ff80d4d4685
    - setAlphaBlendOperation:  : v24@0:8Q16  imp=0x7ff80d362ea6
    - setRgbBlendOperation:  : v24@0:8Q16  imp=0x7ff80d362eca
    - setSourceAlphaBlendFactor:  : v24@0:8Q16  imp=0x7ff80d362f38
    - setSourceRGBBlendFactor:  : v24@0:8Q16  imp=0x7ff80d362f5d
    - sourceAlphaBlendFactor  : Q16@0:8  imp=0x7ff80d4d469a
    - sourceRGBBlendFactor  : Q16@0:8  imp=0x7ff80d3655a3

## MTLRenderPipelineDescriptor : NSObject

- address: 0x7ff843e11638  ro: 0x7ff84110b350
- instance size: 48  ivar start: 8  flags: 0x0
  ivar _supportAddingVertexBinaryFunctions : c @ 8 (size 1)
  ivar _supportAddingFragmentBinaryFunctions : c @ 9 (size 1)
  ivar _vertexPreloadedLibraries : @"NSArray" @ 16 (size 8)
  ivar _fragmentPreloadedLibraries : @"NSArray" @ 24 (size 8)
  ivar _maxVertexCallStackDepth : Q @ 32 (size 8)
  ivar _maxFragmentCallStackDepth : Q @ 40 (size 8)
  property label : T@"NSString",C,D,N
  property vertexFunction : T@"<MTLFunction>",&,D,N
  property fragmentFunction : T@"<MTLFunction>",&,D,N
  property vertexDescriptor : T@"MTLVertexDescriptor",C,D,N
  property sampleCount : TQ,D,N
  property rasterSampleCount : TQ,D,N
  property alphaToCoverageEnabled : Tc,D,N,GisAlphaToCoverageEnabled
  property alphaToOneEnabled : Tc,D,N,GisAlphaToOneEnabled
  property rasterizationEnabled : Tc,D,N,GisRasterizationEnabled
  property maxVertexAmplificationCount : TQ,D,N
  property colorAttachments : T@"MTLRenderPipelineColorAttachmentDescriptorArray",R,D
  property depthAttachmentPixelFormat : TQ,D,N
  property stencilAttachmentPixelFormat : TQ,D,N
  property inputPrimitiveTopology : TQ,D,N
  property tessellationPartitionMode : TQ,D,N
  property maxTessellationFactor : TQ,D,N
  property tessellationFactorScaleEnabled : Tc,D,N,GisTessellationFactorScaleEnabled
  property tessellationFactorFormat : TQ,D,N
  property tessellationControlPointIndexType : TQ,D,N
  property tessellationFactorStepFunction : TQ,D,N
  property tessellationOutputWindingOrder : TQ,D,N
  property vertexBuffers : T@"MTLPipelineBufferDescriptorArray",R,D
  property fragmentBuffers : T@"MTLPipelineBufferDescriptorArray",R,D
  property supportIndirectCommandBuffers : Tc,D,N
  property binaryArchives : T@"NSArray",C,D,N
  property vertexPreloadedLibraries : T@"NSArray",C,N,V_vertexPreloadedLibraries
  property fragmentPreloadedLibraries : T@"NSArray",C,N,V_fragmentPreloadedLibraries
  property vertexLinkedFunctions : T@"MTLLinkedFunctions",C,D,N
  property fragmentLinkedFunctions : T@"MTLLinkedFunctions",C,D,N
  property supportAddingVertexBinaryFunctions : Tc,N,V_supportAddingVertexBinaryFunctions
  property supportAddingFragmentBinaryFunctions : Tc,N,V_supportAddingFragmentBinaryFunctions
  property maxVertexCallStackDepth : TQ,N,V_maxVertexCallStackDepth
  property maxFragmentCallStackDepth : TQ,N,V_maxFragmentCallStackDepth
  property shaderValidation : Tq,D,N
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d360946
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d360950

## MTLRenderPipelineDescriptorInternal : MTLRenderPipelineDescriptor

- address: 0x7ff843e10b20  ro: 0x7ff84110b970
- instance size: 680  ivar start: 48  flags: 0x10
  ivar _private : {MTLRenderPipelineDescriptorPrivate="attachments"@"MTLRenderPipelineColorAttachmentDescriptorArrayInternal""rtBlendDescHash"[8Q]"depthAttachmentPixelFormat"Q"stencilAttachmentPixelFormat"Q"tessellationPartitionMode"Q"maxTessellationFactor"Q"tessellationFactorScaleEnabled"c"tessellationFactorFormat"Q"tessellationControlPointIndexType"Q"tessellationFactorStepFunction"Q"tessellationOutputWindingOrder"Q"postVertexDumpBufferIndex"Q"supportIndirectCommandBuffers"c"shaderValidation"q"shaderValidationState"q"textureWriteRoundingMode"q""(?="sampleCount"Q"rasterSampleCount"Q)"sampleMask"Q""(?="sampleCoverageHash"I"sampleCoverage"f)"paddingToRemove"Q"colorSampleCount"Q""(?="miscHash"[2I]""{?="alphaToCoverageEnabled"b1"alphaToOneEnabled"b1"rasterizationEnabled"b1"inputPrimitiveTopology"b2"private0"b1"depthStencilWriteDisabled"b1"openGLMode"b1"sampleCoverageInvert"b1"private4"b1"vertexAmplificationMode"b1"twoSideEnabled"b1"pointSizeOutputVS"b1"pointCoordLowerLeft"b1"pointSmoothEnabled"b1"clipDistanceEnableMask"b8"alphaTestFunc"b3"alphaTestEnabled"b1"logicOp"b4"logicOpEnabled"b1"forceResourceIndex"b1"forceSoftwareVertexFetch"b1"objectThreadgroupSizeIsMultipleOfThreadExecutionWidth"b1"meshThreadgroupSizeIsMultipleOfThreadExecutionWidth"b1"internalPipeline"b1})"vertexDepthCompareClampMask"I"fragmentDepthCompareClampMask"I"resourceIndex"Q"label"@"NSString""vertexFunction"@"<MTLFunction>""fragmentFunction"@"<MTLFunction>""vertexDescriptor"@"MTLVertexDescriptorInternal""objectFunction"@"<MTLFunction>""meshFunction"@"<MTLFunction>""objectThreadsPerThreadgroup_DO_NOT_USE_WILL_BE_REMOVED"{?="width"Q"height"Q"depth"Q}"meshThreadsPerThreadgroup_DO_NOT_USE_WILL_BE_REMOVED"{?="width"Q"height"Q"depth"Q}"maxPipelineChildren"{?="width"Q"height"Q"depth"Q}"pipelineMemoryLength"Q"objectBuffers"@"MTLPipelineBufferDescriptorArrayInternal""meshBuffers"@"MTLPipelineBufferDescriptorArrayInternal""maxTotalThreadsPerObjectThreadgroup"Q"maxTotalThreadsPerMeshThreadgroup"Q"vertexBuffers"@"MTLPipelineBufferDescriptorArrayInternal""fragmentBuffers"@"MTLPipelineBufferDescriptorArrayInternal""driverCompilerOptions"@"NSDictionary""gpuCompilerSPIOptions"@"NSDictionary""pipelineLibrary"@"<MTLPipelineLibrary>""pad0"^v"pad1"^v"pluginData"@"NSDictionary""needsCustomBorderColorSamplers"c"maxVertexAmplificationCount"I"binaryArchives"@"NSArray""compilerTimeoutInSeconds"Q"vertexLinkedFunctions"@"MTLLinkedFunctions""fragmentLinkedFunctions"@"MTLLinkedFunctions""objectLinkedFunctions"@"MTLLinkedFunctions""meshLinkedFunctions"@"MTLLinkedFunctions""vertexPreloadedLibraries"@"NSArray""fragmentPreloadedLibraries"@"NSArray""objectPreloadedLibraries"@"NSArray""meshPreloadedLibraries"@"NSArray""maxVertexStackCallDepth"Q"maxFragmentStackCallDepth"Q"supportAddingVertexBinaryFunctions"c"supportAddingFragmentBinaryFunctions"c"maxMeshStackCallDepth"Q"maxObjectStackCallDepth"Q"supportAddingMeshBinaryFunctions"c"supportAddingObjectBinaryFunctions"c"profileControl"@"MTLProfileControl""explicitVisibilityGroupID"I"maxAccelerationStructureTraversalDepth"Q} @ 48 (size 632)
  property postVertexDumpBufferIndex : TQ,N
  property forceSoftwareVertexFetch : TB,N
  instance methods (196):
    - dealloc  : v16@0:8  imp=0x7ff80d366640
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4d7af6
    - description  : @16@0:8  imp=0x7ff80d4d906e
    - hash  : Q16@0:8  imp=0x7ff80d4dab40
    - init  : @16@0:8  imp=0x7ff80d3609bd
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4db0f2
    - pipelineLibrary  : @16@0:8  imp=0x7ff80d4da9c3
    - setSampleCount:  : v24@0:8Q16  imp=0x7ff80d362fad
    - _descriptorPrivate  : r^{MTLRenderPipelineDescriptorPrivate=@[8Q]QQQQcQQQQQcqqq(?=QQ)Q(?=If)QQ(?=[2I]{?=b1b1b1b2b1b1b1b1b1b1b1b1b1b1b8b3b1b4b1b1b1b1b1b1})IIQ@@@@@@{?=QQQ}{?=QQQ}{?=QQQ}Q@@QQ@@@@@^v^v@cI@Q@@@@@@@@QQccQQcc@IQ}16@0:8  imp=0x7ff80d365540
    - binaryArchives  : @16@0:8  imp=0x7ff80d4d9acb
    - colorAttachments  : @16@0:8  imp=0x7ff80d362d09
    - colorSampleCount  : Q16@0:8  imp=0x7ff80d4d95cd
    - explicitVisibilityGroupID  : I16@0:8  imp=0x7ff80d4da20e
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4d8138
    - fragmentFunction  : @16@0:8  imp=0x7ff80d3649d6
    - fragmentLinkedFunctions  : @16@0:8  imp=0x7ff80d4d9bb9
    - fragmentPreloadedLibraries  : @16@0:8  imp=0x7ff80d4d9ea6
    - gpuCompilerSPIOptions  : @16@0:8  imp=0x7ff80d4dab2b
    - inputPrimitiveTopology  : Q16@0:8  imp=0x7ff80d4d9a1f
    - isAlphaTestEnabled  : c16@0:8  imp=0x7ff80d4d9682
    - isAlphaToCoverageEnabled  : c16@0:8  imp=0x7ff80d4d949b
    - isAlphaToOneEnabled  : c16@0:8  imp=0x7ff80d4d94b5
    - isRasterizationEnabled  : c16@0:8  imp=0x7ff80d4d94fa
    - label  : @16@0:8  imp=0x7ff80d3665ff
    - maxAccelerationStructureTraversalDepth  : Q16@0:8  imp=0x7ff80d4da298
    - maxFragmentCallStackDepth  : Q16@0:8  imp=0x7ff80d4da114
    - maxMeshCallStackDepth  : Q16@0:8  imp=0x7ff80d4da190
    - maxObjectCallStackDepth  : Q16@0:8  imp=0x7ff80d4da1ba
    - maxTessellationFactor  : Q16@0:8  imp=0x7ff80d4d911a
    - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ff80d4da83b
    - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ff80d4da811
    - maxVertexAmplificationCount  : Q16@0:8  imp=0x7ff80d4d95a5
    - maxVertexCallStackDepth  : Q16@0:8  imp=0x7ff80d4da0ea
    - meshFunction  : @16@0:8  imp=0x7ff80d4da73a
    - meshLinkedFunctions  : @16@0:8  imp=0x7ff80d4d9d6b
    - meshPreloadedLibraries  : @16@0:8  imp=0x7ff80d4d9f6a
    - meshThreadgroupSizeIsMultipleOfThreadExecutionWidth  : c16@0:8  imp=0x7ff80d4da8b6
    - meshThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ff80d4da7c5
    - newSerializedVertexDataWithFlags:options:error:  : @40@0:8Q16Q24^@32  imp=0x7ff80d364a06
    - objectFunction  : @16@0:8  imp=0x7ff80d4da6aa
    - objectLinkedFunctions  : @16@0:8  imp=0x7ff80d4d9c92
    - objectPreloadedLibraries  : @16@0:8  imp=0x7ff80d4d9f08
    - objectThreadgroupSizeIsMultipleOfThreadExecutionWidth  : c16@0:8  imp=0x7ff80d4da865
    - objectThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ff80d4da779
    - openGLModeEnabled  : c16@0:8  imp=0x7ff80d4d991e
    - pluginData  : @16@0:8  imp=0x7ff80d4d98c3
    - rasterSampleCount  : Q16@0:8  imp=0x7ff80d4d942f
    - reset  : v16@0:8  imp=0x7ff80d4da2c2
    - resourceIndex  : Q16@0:8  imp=0x7ff80d4d93c7
    - sampleCount  : Q16@0:8  imp=0x7ff80d4d941b
    - setBinaryArchives:  : v24@0:8@16  imp=0x7ff80d4d9a7e
    - setDepthAttachmentPixelFormat:  : v24@0:8Q16  imp=0x7ff80d362f84
    - setForceResourceIndex:  : v20@0:8c16  imp=0x7ff80d4d936c
    - setForceSoftwareVertexFetch:  : v20@0:8B16  imp=0x7ff80d4d909a
    - setFragmentFunction:  : v24@0:8@16  imp=0x7ff80d362c8b
    - setFragmentLinkedFunctions:  : v24@0:8@16  imp=0x7ff80d4d9c14
    - setFragmentPreloadedLibraries:  : v24@0:8@16  imp=0x7ff80d4d9ebb
    - setGpuCompilerSPIOptions:  : v24@0:8@16  imp=0x7ff80d4daade
    - setLabel:  : v24@0:8@16  imp=0x7ff80d370128
    - setMeshFunction:  : v24@0:8@16  imp=0x7ff80d4da6bf
    - setMeshLinkedFunctions:  : v24@0:8@16  imp=0x7ff80d4d9dc6
    - setMeshPreloadedLibraries:  : v24@0:8@16  imp=0x7ff80d4d9f7f
    - setObjectFunction:  : v24@0:8@16  imp=0x7ff80d4da62f
    - setObjectLinkedFunctions:  : v24@0:8@16  imp=0x7ff80d4d9ced
    - setObjectPreloadedLibraries:  : v24@0:8@16  imp=0x7ff80d4d9f1d
    - setPipelineLibrary:  : v24@0:8@16  imp=0x7ff80d4da97d
    - setPluginData:  : v24@0:8@16  imp=0x7ff80d4d98d8
    - setRasterizationEnabled:  : v20@0:8c16  imp=0x7ff80d4d9515
    - setResourceIndex:  : v24@0:8Q16  imp=0x7ff80d4d93dc
    - setSupportIndirectCommandBuffers:  : v20@0:8c16  imp=0x7ff80d4d92c3
    - setVertexFunction:  : v24@0:8@16  imp=0x7ff80d362c0f
    - setVertexLinkedFunctions:  : v24@0:8@16  imp=0x7ff80d4d9b3b
    - setVertexPreloadedLibraries:  : v24@0:8@16  imp=0x7ff80d4d9e59
    - shaderValidation  : q16@0:8  imp=0x7ff80d4d92ec
    - shaderValidationState  : q16@0:8  imp=0x7ff80d4d9316
    - supportAddingFragmentBinaryFunctions  : c16@0:8  imp=0x7ff80d4da0c1
    - supportAddingMeshBinaryFunctions  : c16@0:8  imp=0x7ff80d4da13e
    - supportAddingObjectBinaryFunctions  : c16@0:8  imp=0x7ff80d4da167
    - supportAddingVertexBinaryFunctions  : c16@0:8  imp=0x7ff80d4da098
    - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d366616
    - tessellationControlPointIndexType  : Q16@0:8  imp=0x7ff80d4d91c0
    - tessellationFactorFormat  : Q16@0:8  imp=0x7ff80d4d916e
    - tessellationFactorStepFunction  : Q16@0:8  imp=0x7ff80d4d9212
    - textureWriteRoundingMode  : q16@0:8  imp=0x7ff80d4d9340
    - vertexBuffers  : @16@0:8  imp=0x7ff80d4da1e4
    - vertexFunction  : @16@0:8  imp=0x7ff80d3649ee
    - vertexLinkedFunctions  : @16@0:8  imp=0x7ff80d4d9ae0
    - vertexPreloadedLibraries  : @16@0:8  imp=0x7ff80d4d9e44
    - setVertexDescriptor:  : v24@0:8@16  imp=0x7ff80d361175
    - vertexDescriptor  : @16@0:8  imp=0x7ff80d4daa45
    - setObjectThreadsPerThreadgroup:  : v40@0:8{?=QQQ}16  imp=0x7ff80d4da7a0
    - fragmentBuffers  : @16@0:8  imp=0x7ff80d4da1f9
    - setMaxVertexAmplificationCount:  : v24@0:8Q16  imp=0x7ff80d4d95b9
    - setVertexDepthCompareClampMask:  : v20@0:8I16  imp=0x7ff80d4d9887
    - alphaTestFunction  : Q16@0:8  imp=0x7ff80d4d96cc
    - attachVertexDescriptor:  : v24@0:8@16  imp=0x7ff80d4da9d8
    - clipDistanceEnableMask  : C16@0:8  imp=0x7ff80d4d973d
    - compilerTimeoutInSeconds  : Q16@0:8  imp=0x7ff80d4d939d
    - depthAttachmentPixelFormat  : Q16@0:8  imp=0x7ff80d4db916
    - driverCompilerOptions  : @16@0:8  imp=0x7ff80d4daac9
    - forceResourceIndex  : c16@0:8  imp=0x7ff80d4d9355
    - forceSoftwareVertexFetch  : B16@0:8  imp=0x7ff80d4d9082
    - fragmentDepthCompareClampMask  : I16@0:8  imp=0x7ff80d4d989b
    - insertFragmentLibraries  : @16@0:8  imp=0x7ff80d4d9fff
    - insertMeshLibraries  : @16@0:8  imp=0x7ff80d4da065
    - insertObjectLibraries  : @16@0:8  imp=0x7ff80d4da032
    - insertVertexLibraries  : @16@0:8  imp=0x7ff80d4d9fcc
    - isDepthStencilWriteDisabled  : c16@0:8  imp=0x7ff80d4d99d7
    - isLogicOperationEnabled  : c16@0:8  imp=0x7ff80d4d95f7
    - isPointCoordLowerLeft  : c16@0:8  imp=0x7ff80d4d979e
    - isPointSizeOutputVS  : c16@0:8  imp=0x7ff80d4d97e5
    - isPointSmoothEnabled  : c16@0:8  imp=0x7ff80d4d9757
    - isTessellationFactorScaleEnabled  : c16@0:8  imp=0x7ff80d3665eb
    - isTwoSideEnabled  : c16@0:8  imp=0x7ff80d4d982c
    - logicOperation  : Q16@0:8  imp=0x7ff80d4d963b
    - maxPipelineChildren  : {?=QQQ}16@0:8  imp=0x7ff80d4da931
    - meshBuffers  : @16@0:8  imp=0x7ff80d4da764
    - needsCustomBorderColorSamplers  : c16@0:8  imp=0x7ff80d4d9967
    - newPipelineScript  : @16@0:8  imp=0x7ff80d4dd34f
    - newSerializedFragmentDataWithFlags:options:  : @32@0:8Q16Q24  imp=0x7ff80d365505
    - newSerializedMeshDataWithFlags:options:error:  : @40@0:8Q16Q24^@32  imp=0x7ff80d4dd319
    - newSerializedObjectDataWithFlags:options:error:  : @40@0:8Q16Q24^@32  imp=0x7ff80d4dd2e3
    - newSerializedVertexDataWithFlags:error:  : @32@0:8Q16^@24  imp=0x7ff80d4dd1c7
    - objectBuffers  : @16@0:8  imp=0x7ff80d4da74f
    - pipelineMemoryLength  : Q16@0:8  imp=0x7ff80d4da907
    - postVertexDumpBufferIndex  : Q16@0:8  imp=0x7ff80d4d93f1
    - profileControl  : @16@0:8  imp=0x7ff80d4da236
    - sampleCoverage  : f16@0:8  imp=0x7ff80d4d946f
    - sampleCoverageInvert  : c16@0:8  imp=0x7ff80d4d9990
    - sampleMask  : Q16@0:8  imp=0x7ff80d4d9445
    - serializeFragmentData  : @16@0:8  imp=0x7ff80d372af7
    - setAlphaTestEnabled:  : v20@0:8c16  imp=0x7ff80d4d969c
    - setAlphaTestFunction:  : v24@0:8Q16  imp=0x7ff80d4d96e6
    - setAlphaToCoverageEnabled:  : v20@0:8c16  imp=0x7ff80d362fd6
    - setAlphaToOneEnabled:  : v20@0:8c16  imp=0x7ff80d4d94cf
    - setClipDistanceEnableMask:  : v20@0:8C16  imp=0x7ff80d4d9713
    - setColorSampleCount:  : v24@0:8Q16  imp=0x7ff80d4d95e2
    - setCompilerTimeoutInSeconds:  : v24@0:8Q16  imp=0x7ff80d4d93b2
    - setDepthStencilWriteDisabled:  : v20@0:8c16  imp=0x7ff80d4d99f2
    - setDriverCompilerOptions:  : v24@0:8@16  imp=0x7ff80d4daa7c
    - setExplicitVisibilityGroupID:  : v20@0:8I16  imp=0x7ff80d4da222
    - setFragmentDepthCompareClampMask:  : v20@0:8I16  imp=0x7ff80d4d98af
    - setInputPrimitiveTopology:  : v24@0:8Q16  imp=0x7ff80d4d9a39
    - setInsertFragmentLibraries:  : v24@0:8@16  imp=0x7ff80d4da014
    - setInsertMeshLibraries:  : v24@0:8@16  imp=0x7ff80d4da07a
    - setInsertObjectLibraries:  : v24@0:8@16  imp=0x7ff80d4da047
    - setInsertVertexLibraries:  : v24@0:8@16  imp=0x7ff80d4d9fe1
    - setLogicOperation:  : v24@0:8Q16  imp=0x7ff80d4d9655
    - setLogicOperationEnabled:  : v20@0:8c16  imp=0x7ff80d4d960e
    - setMaxAccelerationStructureTraversalDepth:  : v24@0:8Q16  imp=0x7ff80d4da2ad
    - setMaxFragmentCallStackDepth:  : v24@0:8Q16  imp=0x7ff80d4da129
    - setMaxMeshCallStackDepth:  : v24@0:8Q16  imp=0x7ff80d4da1a5
    - setMaxObjectCallStackDepth:  : v24@0:8Q16  imp=0x7ff80d4da1cf
    - setMaxPipelineChildren:  : v40@0:8{?=QQQ}16  imp=0x7ff80d4da958
    - setMaxTessellationFactor:  : v24@0:8Q16  imp=0x7ff80d4d912c
    - setMaxTotalThreadsPerMeshThreadgroup:  : v24@0:8Q16  imp=0x7ff80d4da850
    - setMaxTotalThreadsPerObjectThreadgroup:  : v24@0:8Q16  imp=0x7ff80d4da826
    - setMaxVertexCallStackDepth:  : v24@0:8Q16  imp=0x7ff80d4da0ff
    - setMeshThreadgroupSizeIsMultipleOfThreadExecutionWidth:  : v20@0:8c16  imp=0x7ff80d4da8d2
    - setMeshThreadsPerThreadgroup:  : v40@0:8{?=QQQ}16  imp=0x7ff80d4da7ec
    - setNeedsCustomBorderColorSamplers:  : v20@0:8c16  imp=0x7ff80d4d997c
    - setObjectThreadgroupSizeIsMultipleOfThreadExecutionWidth:  : v20@0:8c16  imp=0x7ff80d4da881
    - setOpenGLModeEnabled:  : v20@0:8c16  imp=0x7ff80d4d9938
    - setPipelineMemoryLength:  : v24@0:8Q16  imp=0x7ff80d4da91c
    - setPointCoordLowerLeft:  : v20@0:8c16  imp=0x7ff80d4d97b8
    - setPointSizeOutputVS:  : v20@0:8c16  imp=0x7ff80d4d97ff
    - setPointSmoothEnabled:  : v20@0:8c16  imp=0x7ff80d4d9771
    - setPostVertexDumpBufferIndex:  : v24@0:8Q16  imp=0x7ff80d4d9406
    - setProfileControl:  : v24@0:8@16  imp=0x7ff80d4da24b
    - setRasterSampleCount:  : v24@0:8Q16  imp=0x7ff80d362fc0
    - setSampleCoverage:  : v20@0:8f16  imp=0x7ff80d4d9485
    - setSampleCoverageInvert:  : v20@0:8c16  imp=0x7ff80d4d99aa
    - setSampleMask:  : v24@0:8Q16  imp=0x7ff80d4d945a
    - setShaderValidation:  : v24@0:8q16  imp=0x7ff80d4d92d7
    - setShaderValidationState:  : v24@0:8q16  imp=0x7ff80d4d9301
    - setStencilAttachmentPixelFormat:  : v24@0:8Q16  imp=0x7ff80d362f98
    - setSupportAddingFragmentBinaryFunctions:  : v20@0:8c16  imp=0x7ff80d4da0d6
    - setSupportAddingMeshBinaryFunctions:  : v20@0:8c16  imp=0x7ff80d4da153
    - setSupportAddingObjectBinaryFunctions:  : v20@0:8c16  imp=0x7ff80d4da17c
    - setSupportAddingVertexBinaryFunctions:  : v20@0:8c16  imp=0x7ff80d4da0ad
    - setTessellationControlPointIndexType:  : v24@0:8Q16  imp=0x7ff80d4d91d2
    - setTessellationFactorFormat:  : v24@0:8Q16  imp=0x7ff80d4d9180
    - setTessellationFactorScaleEnabled:  : v20@0:8c16  imp=0x7ff80d4d915d
    - setTessellationFactorStepFunction:  : v24@0:8Q16  imp=0x7ff80d4d9227
    - setTessellationOutputWindingOrder:  : v24@0:8Q16  imp=0x7ff80d4d927f
    - setTessellationPartitionMode:  : v24@0:8Q16  imp=0x7ff80d4d90da
    - setTextureWriteRoundingMode:  : v24@0:8q16  imp=0x7ff80d4d932b
    - setTwoSideEnabled:  : v20@0:8c16  imp=0x7ff80d4d9846
    - setVertexAmplificationMode:  : v24@0:8Q16  imp=0x7ff80d4d955a
    - stencilAttachmentPixelFormat  : Q16@0:8  imp=0x7ff80d4db92a
    - tessellationOutputWindingOrder  : Q16@0:8  imp=0x7ff80d4d926a
    - tessellationPartitionMode  : Q16@0:8  imp=0x7ff80d4d90c8
    - validateWithDevice:  : v24@0:8@16  imp=0x7ff80d36361c
    - validateWithDevice:error:  : c32@0:8@16^@24  imp=0x7ff80d4dc47b
    - vertexAmplificationMode  : Q16@0:8  imp=0x7ff80d4d9540
    - vertexDepthCompareClampMask  : I16@0:8  imp=0x7ff80d4d9873

## MTLRenderPipelineFunctionsDescriptor : NSObject

- address: 0x7ff843e15940  ro: 0x7ff84110d4b0
- instance size: 48  ivar start: 8  flags: 0x0
  ivar _vertexAdditionalBinaryFunctions : @"NSArray" @ 8 (size 8)
  ivar _fragmentAdditionalBinaryFunctions : @"NSArray" @ 16 (size 8)
  ivar _tileAdditionalBinaryFunctions : @"NSArray" @ 24 (size 8)
  ivar _objectAdditionalBinaryFunctions : @"NSArray" @ 32 (size 8)
  ivar _meshAdditionalBinaryFunctions : @"NSArray" @ 40 (size 8)
  property objectAdditionalBinaryFunctions : T@"NSArray",C,N,V_objectAdditionalBinaryFunctions
  property meshAdditionalBinaryFunctions : T@"NSArray",C,N,V_meshAdditionalBinaryFunctions
  property vertexAdditionalBinaryFunctions : T@"NSArray",C,N,V_vertexAdditionalBinaryFunctions
  property fragmentAdditionalBinaryFunctions : T@"NSArray",C,N,V_fragmentAdditionalBinaryFunctions
  property tileAdditionalBinaryFunctions : T@"NSArray",C,N,V_tileAdditionalBinaryFunctions
  instance methods (15):
    - dealloc  : v16@0:8  imp=0x7ff80d4de7c4
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4de9a2
    - hash  : Q16@0:8  imp=0x7ff80d4de823
    - init  : @16@0:8  imp=0x7ff80d4de738
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4de8d6
    - objectAdditionalBinaryFunctions  : @16@0:8  imp=0x7ff80d4dea8a
    - vertexAdditionalBinaryFunctions  : @16@0:8  imp=0x7ff80d4dea3f
    - fragmentAdditionalBinaryFunctions  : @16@0:8  imp=0x7ff80d4dea58
    - meshAdditionalBinaryFunctions  : @16@0:8  imp=0x7ff80d4deaa3
    - setFragmentAdditionalBinaryFunctions:  : v24@0:8@16  imp=0x7ff80d4dea62
    - setMeshAdditionalBinaryFunctions:  : v24@0:8@16  imp=0x7ff80d4deaad
    - setObjectAdditionalBinaryFunctions:  : v24@0:8@16  imp=0x7ff80d4dea94
    - setTileAdditionalBinaryFunctions:  : v24@0:8@16  imp=0x7ff80d4dea7b
    - setVertexAdditionalBinaryFunctions:  : v24@0:8@16  imp=0x7ff80d4dea49
    - tileAdditionalBinaryFunctions  : @16@0:8  imp=0x7ff80d4dea71

## MTLRenderPipelineReflection : NSObject

- address: 0x7ff843e11660  ro: 0x7ff84110a9d8
- instance size: 8  ivar start: 8  flags: 0x0
  property vertexBindings : T@"NSArray",R,D
  property fragmentBindings : T@"NSArray",R,D
  property tileBindings : T@"NSArray",R,D
  property objectBindings : T@"NSArray",R,D
  property meshBindings : T@"NSArray",R,D
  property vertexArguments : T@"NSArray",R,D
  property fragmentArguments : T@"NSArray",R,D
  property tileArguments : T@"NSArray",R,D
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4d46de
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4d46e8

## MTLRenderPipelineReflectionInternal : MTLRenderPipelineReflection

- address: 0x7ff843e10a80  ro: 0x7ff84110ae70
- instance size: 264  ivar start: 8  flags: 0x10
  ivar _flags : {?="fragmentUsesDiscard"b1"fragmentWritesSampleMask"b1"fragmentWritesDepth"b1"vertexRegisterSpill"b1"fragmentRegisterSpill"b1"fragmentReadsFramebufferValues"b1"fragmentPunchThrough"b1"vertexWritesPointSize"b1"private2"b1"vertexThreadInvariantRegisterSpill"b1"fragmentThreadInvariantRegisterSpill"b1"reserved"b53} @ 8 (size 8)
  ivar _vertexBuiltInArguments : @"NSArray" @ 16 (size 8)
  ivar _postVertexDumpStride : Q @ 24 (size 8)
  ivar _postVertexDumpOutputs : @"NSArray" @ 32 (size 8)
  ivar _vertexArguments : @"NSArray" @ 40 (size 8)
  ivar _fragmentArguments : @"NSArray" @ 48 (size 8)
  ivar _tileArguments : @"NSArray" @ 56 (size 8)
  ivar _tileBuiltInArguments : @"NSArray" @ 64 (size 8)
  ivar _imageBlockDataReturn : @"<MTLBinding>" @ 72 (size 8)
  ivar _performanceStatistics : @"NSDictionary" @ 80 (size 8)
  ivar _traceBufferIndex : I @ 88 (size 4)
  ivar _vertexPluginReturnData : @"NSData" @ 96 (size 8)
  ivar _fragmentPluginReturnData : @"NSData" @ 104 (size 8)
  ivar _constantSamplerUniqueIdentifiers : @"NSArray" @ 112 (size 8)
  ivar _constantSamplerDescriptors : @"NSArray" @ 120 (size 8)
  ivar _vertexResourceBindingIndexRemappingTable : @"NSDictionary" @ 128 (size 8)
  ivar _fragmentResourceBindingIndexRemappingTable : @"NSDictionary" @ 136 (size 8)
  ivar _objectResourceBindingIndexRemappingTable : @"NSDictionary" @ 144 (size 8)
  ivar _meshResourceBindingIndexRemappingTable : @"NSDictionary" @ 152 (size 8)
  ivar _objectArguments : @"NSArray" @ 160 (size 8)
  ivar _meshArguments : @"NSArray" @ 168 (size 8)
  ivar _objectBuiltInArguments : @"NSArray" @ 176 (size 8)
  ivar _meshBuiltInArguments : @"NSArray" @ 184 (size 8)
  ivar _objectPluginReturnData : @"NSData" @ 192 (size 8)
  ivar _meshPluginReturnData : @"NSData" @ 200 (size 8)
  ivar _vertexBindings : @"NSArray" @ 208 (size 8)
  ivar _fragmentBindings : @"NSArray" @ 216 (size 8)
  ivar _tileBindings : @"NSArray" @ 224 (size 8)
  ivar _objectBindings : @"NSArray" @ 232 (size 8)
  ivar _meshBindings : @"NSArray" @ 240 (size 8)
  ivar _tileResourceBindingIndexRemappingTable : @"NSDictionary" @ 248 (size 8)
  ivar _printStyle : Q @ 256 (size 8)
  instance methods (48):
    - dealloc  : v16@0:8  imp=0x7ff80d4d6588
    - description  : @16@0:8  imp=0x7ff80d4d79b6
    - vertexArguments  : @16@0:8  imp=0x7ff80d4d6a64
    - objectArguments  : @16@0:8  imp=0x7ff80d4d6aa8
    - constantSamplerDescriptors  : @16@0:8  imp=0x7ff80d4d67bd
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4d6b9f
    - fragmentArguments  : @16@0:8  imp=0x7ff80d4d6a75
    - imageBlockDataReturn  : @16@0:8  imp=0x7ff80d4d6a97
    - initWithObjectData:meshData:fragmentData:device:options:flags:  : @64@0:8@16@24@32@40Q48{?=b1b1b1b1b1b1b1b1b1b1b1b53}56  imp=0x7ff80d4d5606
    - initWithObjectData:objectDynamicLibraries:meshData:meshDynamicLibraries:fragmentData:fragmentDynamicLibraries:device:options:flags:  : @88@0:8@16@24@32@40@48@56@64Q72{?=b1b1b1b1b1b1b1b1b1b1b1b53}80  imp=0x7ff80d4d5647
    - initWithTileData:functionType:device:options:flags:  : @56@0:8@16Q24@32Q40{?=b1b1b1b1b1b1b1b1b1b1b1b53}48  imp=0x7ff80d4d5399
    - initWithTileData:tileDynamicLibraries:functionType:device:options:flags:  : @64@0:8@16@24Q32@40Q48{?=b1b1b1b1b1b1b1b1b1b1b1b53}56  imp=0x7ff80d4d53bf
    - initWithVertexData:fragmentData:serializedVertexDescriptor:device:options:flags:  : @64@0:8@16@24@32@40Q48{?=b1b1b1b1b1b1b1b1b1b1b1b53}56  imp=0x7ff80d4d4753
    - initWithVertexData:vertexDynamicLibraries:fragmentData:fragmentDynamicLibraries:serializedVertexDescriptor:device:options:flags:  : @80@0:8@16@24@32@40@48@56Q64{?=b1b1b1b1b1b1b1b1b1b1b1b53}72  imp=0x7ff80d4d478b
    - meshArguments  : @16@0:8  imp=0x7ff80d4d6ab9
    - performanceStatistics  : @16@0:8  imp=0x7ff80d4d6769
    - setPerformanceStatistics:  : v24@0:8@16  imp=0x7ff80d4d6730
    - tileArguments  : @16@0:8  imp=0x7ff80d4d6a86
    - tileBindings  : @16@0:8  imp=0x7ff80d4d6b48
    - usageFlags  : {?=b1b1b1b1b1b1b1b1b1b1b1b53}16@0:8  imp=0x7ff80d4d6a20
    - vertexBuiltInArguments  : @16@0:8  imp=0x7ff80d4d6a31
    - constantSamplerUniqueIdentifiers  : @16@0:8  imp=0x7ff80d4d67ac
    - fragmentBindings  : @16@0:8  imp=0x7ff80d4d6b2b
    - fragmentPluginReturnData  : @16@0:8  imp=0x7ff80d4d679b
    - fragmentResourceBindingIndexRemappingTable  : @16@0:8  imp=0x7ff80d4d68e4
    - meshBindings  : @16@0:8  imp=0x7ff80d4d6b82
    - meshBuiltInArguments  : @16@0:8  imp=0x7ff80d4d6adb
    - meshPluginReturnData  : @16@0:8  imp=0x7ff80d4d6afd
    - meshResourceBindingIndexRemappingTable  : @16@0:8  imp=0x7ff80d4d69d1
    - objectBindings  : @16@0:8  imp=0x7ff80d4d6b65
    - objectBuiltInArguments  : @16@0:8  imp=0x7ff80d4d6aca
    - objectPluginReturnData  : @16@0:8  imp=0x7ff80d4d6aec
    - objectResourceBindingIndexRemappingTable  : @16@0:8  imp=0x7ff80d4d6982
    - postVertexDumpOutputs  : @16@0:8  imp=0x7ff80d4d6a53
    - postVertexDumpStride  : Q16@0:8  imp=0x7ff80d4d6a42
    - setConstantSamplerDescriptorsFromBitmasks:count:  : v32@0:8^Q16Q24  imp=0x7ff80d4d680c
    - setConstantSamplerDescriptorsFromBitmasks:stride:count:  : v36@0:8^Q16I24Q28  imp=0x7ff80d4d6849
    - setConstantSamplerUniqueIdentifiers:  : v24@0:8@16  imp=0x7ff80d4d67ce
    - setFragmentResourceBindingIndexRemappingTable:  : v24@0:8@16  imp=0x7ff80d4d68f5
    - setMeshResourceBindingIndexRemappingTable:  : v24@0:8@16  imp=0x7ff80d4d69e2
    - setObjectResourceBindingIndexRemappingTable:  : v24@0:8@16  imp=0x7ff80d4d6993
    - setTileResourceBindingIndexRemappingTable:  : v24@0:8@16  imp=0x7ff80d4d6944
    - setVertexResourceBindingIndexRemappingTable:  : v24@0:8@16  imp=0x7ff80d4d68a6
    - tileResourceBindingIndexRemappingTable  : @16@0:8  imp=0x7ff80d4d6933
    - traceBufferIndex  : I16@0:8  imp=0x7ff80d4d677a
    - vertexBindings  : @16@0:8  imp=0x7ff80d4d6b0e
    - vertexPluginReturnData  : @16@0:8  imp=0x7ff80d4d678a
    - vertexResourceBindingIndexRemappingTable  : @16@0:8  imp=0x7ff80d4d6895

## MTLResidencySetDescriptor : NSObject

- address: 0x7ff843e13eb0  ro: 0x7ff8410f1970
- instance size: 25  ivar start: 8  flags: 0x0
  ivar _label : @"NSString" @ 8 (size 8)
  ivar _initialCapacity : Q @ 16 (size 8)
  ivar _evictsImmediately : c @ 24 (size 1)
  property label : T@"NSString",C,N,V_label
  property initialCapacity : TQ,N,V_initialCapacity
  instance methods (13):
    - dealloc  : v16@0:8  imp=0x7ff80d405f4b
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d405f86
    - hash  : Q16@0:8  imp=0x7ff80d406080
    - init  : @16@0:8  imp=0x7ff80d405ef6
    - isEqual:  : c24@0:8@16  imp=0x7ff80d40600e
    - label  : @16@0:8  imp=0x7ff80d4060db
    - setLabel:  : v24@0:8@16  imp=0x7ff80d4060e5
    - initialCapacity  : Q16@0:8  imp=0x7ff80d4060f4
    - commitsImmediately  : c16@0:8  imp=0x7ff80d405f43
    - evictsImmediately  : c16@0:8  imp=0x7ff80d405f33
    - setCommitsImmediately:  : v20@0:8c16  imp=0x7ff80d405f3d
    - setEvictsImmediately:  : v20@0:8c16  imp=0x7ff80d405f2a
    - setInitialCapacity:  : v24@0:8Q16  imp=0x7ff80d4060fe

## MTLResourceAddressRangeArray : NSObject

- address: 0x7ff843e15b70  ro: 0x7ff84110e320
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _count : Q @ 8 (size 8)
  ivar _ranges : ^{MTLAddressRange=QQ} @ 16 (size 8)
  property ranges : T^{MTLAddressRange=QQ},R,N,V_ranges
  property count : TQ,R,N,V_count
  instance methods (10):
    - dealloc  : v16@0:8  imp=0x7ff80d4e31b1
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4e3296
    - description  : @16@0:8  imp=0x7ff80d4e32d3
    - hash  : Q16@0:8  imp=0x7ff80d4e327d
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4e31f3
    - count  : Q16@0:8  imp=0x7ff80d4e3512
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4e32e7
    - ranges  : ^{MTLAddressRange=QQ}16@0:8  imp=0x7ff80d4e3508
    - initWithCount:  : @24@0:8Q16  imp=0x7ff80d4e30fb
    - initWithRanges:count:  : @32@0:8^{MTLAddressRange=QQ}16Q24  imp=0x7ff80d4e3168

## MTLResourceAllocationInfo : NSObject

- address: 0x7ff843e11688  ro: 0x7ff84110e138
- instance size: 8  ivar start: 8  flags: 0x0
  property memoryPool : T@"NSString",R,D
  property virtualSize : TQ,R,D
  property residentSize : TQ,R,D
  property dirtySize : TQ,R,D
  property pageoffRequired : Tc,R,D
  property purgeable : Tc,R,D
  property uniqueIdentifier : TQ,R,D
  instance methods (3):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4e3072
    - encodeWithCoder:  : v24@0:8@16  imp=0x7ff80d4e3082
    - initWithCoder:  : @24@0:8@16  imp=0x7ff80d4e307a

## MTLResourceList : NSObject

- address: 0x7ff843e116b0  ro: 0x7ff84110dfa0
- instance size: 41064  ivar start: 8  flags: 0x0
  ivar _listPriv : {?="hashSize"I"hashShift"I"usedInfo"^Q"hopInfo"^I"hashTable"^Q"currentChunk"{MTLResourceListChunk="currentEntry"I"entries"^Q"nextChunk"^{MTLResourceListChunk}}"chunkEntryCapacity"I"pool"@"MTLResourceListPool""entry"{?="tqe_next"@"MTLResourceList""tqe_prev"^@}"time_added"Q} @ 8 (size 96)
  ivar _defaultHashTable : [2048Q] @ 104 (size 16384)
  ivar _defaultHopInfo : [2048I] @ 16488 (size 8192)
  ivar _defaultUsedInfo : [2048Q] @ 24680 (size 16384)
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ff80d4e2bbe
    - initWithCapacity:  : @20@0:8i16  imp=0x7ff80d35e7c8
    - releaseAllObjectsAndReset  : v16@0:8  imp=0x7ff80d3691fe

## MTLResourceListPool : NSObject

- address: 0x7ff843e116d8  ro: 0x7ff8410fc670
- instance size: 36  ivar start: 8  flags: 0x0
  ivar _priv : {_MTLResourceListPoolPrivate="queue"{resourceListQueue="tqh_first"@"MTLResourceList""tqh_last"^@}"lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"count"i} @ 8 (size 24)
  ivar _resourceListCapacity : i @ 32 (size 4)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff80d46c141
    - purge  : v16@0:8  imp=0x7ff80d46c1db
    - availableCount  : i16@0:8  imp=0x7ff80d46c1d2
    - initWithResourceListCapacity:  : @20@0:8i16  imp=0x7ff80d344b13

## MTLResourceStatePassDescriptor : NSObject

- address: 0x7ff843e15760  ro: 0x7ff8411082e0
- instance size: 8  ivar start: 8  flags: 0x0
  property sampleBufferAttachments : T@"MTLResourceStatePassSampleBufferAttachmentDescriptorArray",R,D
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ce617
  class methods (3):
    - alloc  : @16@0:8  imp=0x7ff80d4ce5a2
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ce5ac
    - resourceStatePassDescriptor  : @16@0:8  imp=0x7ff80d4ce61f

## MTLResourceStatePassDescriptorInternal : MTLResourceStatePassDescriptor

- address: 0x7ff843e15788  ro: 0x7ff841108398
- instance size: 16  ivar start: 8  flags: 0x10
  ivar _private : {MTLResourceStatePassDescriptorPrivate="sampleBufferAttachments"@"MTLResourceStatePassSampleBufferAttachmentDescriptorArrayInternal"} @ 8 (size 8)
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ff80d4ce6a5
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ce87f
    - hash  : Q16@0:8  imp=0x7ff80d4ce6e7
    - init  : @16@0:8  imp=0x7ff80d4ce652
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4ce751
    - _descriptorPrivate  : r^{MTLResourceStatePassDescriptorPrivate=@}16@0:8  imp=0x7ff80d4ce928
    - sampleBufferAttachments  : @16@0:8  imp=0x7ff80d4ce938
  class methods (1):
    - resourceStatePassDescriptor  : @16@0:8  imp=0x7ff80d4ce638

## MTLResourceStatePassSampleBufferAttachmentDescriptor : NSObject

- address: 0x7ff843e15620  ro: 0x7ff841108020
- instance size: 8  ivar start: 8  flags: 0x0
  property sampleBuffer : T@"<MTLCounterSampleBuffer>",&,D,N
  property startOfEncoderSampleIndex : TQ,D,N
  property endOfEncoderSampleIndex : TQ,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ce1da
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4ce165
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ce16f

## MTLResourceStatePassSampleBufferAttachmentDescriptorArray : NSObject

- address: 0x7ff843e156c0  ro: 0x7ff841108168
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (2):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d4ce462
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4ce46a
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4ce3ed
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ce3f7

## MTLResourceStatePassSampleBufferAttachmentDescriptorArrayInternal : MTLResourceStatePassSampleBufferAttachmentDescriptorArray

- address: 0x7ff843e156e8  ro: 0x7ff841108220
- instance size: 40  ivar start: 8  flags: 0x10
  ivar _sampleDescriptors : [4@"MTLResourceStatePassSampleBufferAttachmentDescriptorInternal"] @ 8 (size 32)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff80d4ce470
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d4ce4d1
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4ce52f
    - _descriptorAtIndex:  : @24@0:8Q16  imp=0x7ff80d4ce591

## MTLResourceStatePassSampleBufferAttachmentDescriptorInternal : MTLResourceStatePassSampleBufferAttachmentDescriptor

- address: 0x7ff843e15648  ro: 0x7ff8411080d8
- instance size: 32  ivar start: 8  flags: 0x10
  ivar _private : {MTLResourceStatePassSampleBufferAttachmentDescriptorPrivate="sampleBuffer"@"<MTLCounterSampleBuffer>""startOfEncoderSampleIndex"Q"endOfEncoderSampleIndex"Q} @ 8 (size 24)
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ff80d4ce222
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ce30b
    - hash  : Q16@0:8  imp=0x7ff80d4ce3d4
    - init  : @16@0:8  imp=0x7ff80d4ce1e2
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4ce356
    - _descriptorPrivate  : r^{MTLResourceStatePassSampleBufferAttachmentDescriptorPrivate=@QQ}16@0:8  imp=0x7ff80d4ce264
    - endOfEncoderSampleIndex  : Q16@0:8  imp=0x7ff80d4ce2f9
    - sampleBuffer  : @16@0:8  imp=0x7ff80d4ce2b2
    - setSampleBuffer:  : v24@0:8@16  imp=0x7ff80d4ce274
    - startOfEncoderSampleIndex  : Q16@0:8  imp=0x7ff80d4ce2d5
    - setEndOfEncoderSampleIndex:  : v24@0:8Q16  imp=0x7ff80d4ce2e7
    - setStartOfEncoderSampleIndex:  : v24@0:8Q16  imp=0x7ff80d4ce2c3

## MTLSamplerDescriptor : NSObject

- address: 0x7ff843e11700  ro: 0x7ff8410fe1d8
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _lodAverage : c @ 8 (size 1)
  ivar _lodBias : f @ 12 (size 4)
  ivar _reductionMode : Q @ 16 (size 8)
  property forceResourceIndex : Tc,D,N
  property resourceIndex : TQ,D,N
  property lodBias : Tf,N,V_lodBias
  property pixelFormat : TQ,D,N
  property reductionMode : TQ,N,V_reductionMode
  property minFilter : TQ,D,N
  property magFilter : TQ,D,N
  property mipFilter : TQ,D,N
  property maxAnisotropy : TQ,D,N
  property sAddressMode : TQ,D,N
  property tAddressMode : TQ,D,N
  property rAddressMode : TQ,D,N
  property borderColor : TQ,D,N
  property normalizedCoordinates : Tc,D,N
  property lodMinClamp : Tf,D,N
  property lodMaxClamp : Tf,D,N
  property lodAverage : Tc,N,V_lodAverage
  property compareFunction : TQ,D,N
  property supportArgumentBuffers : Tc,D,N
  property label : T@"NSString",C,D,N
  instance methods (7):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d47551e
    - lodAverage  : c16@0:8  imp=0x7ff80d475526
    - reductionMode  : Q16@0:8  imp=0x7ff80d47554f
    - lodBias  : f16@0:8  imp=0x7ff80d475539
    - setLodAverage:  : v20@0:8c16  imp=0x7ff80d475530
    - setLodBias:  : v20@0:8f16  imp=0x7ff80d475544
    - setReductionMode:  : v24@0:8Q16  imp=0x7ff80d475559
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d369bd3
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d369bdd

## MTLSamplerDescriptorInternal : MTLSamplerDescriptor

- address: 0x7ff843e102b0  ro: 0x7ff8410fe308
- instance size: 88  ivar start: 24  flags: 0x10
  ivar _private : {MTLSamplerDescriptorPrivate=""(?=""{?="minFilter"b2"magFilter"b2"mipFilter"b2"sAddressMode"b3"tAddressMode"b3"rAddressMode"b3"normalizedCoords"b1"borderColor"b2"lodAverage"b1"compareFunction"b3"supportArgumentBuffers"b1"reductionMode"b2"forceResourceIndex"b1"forceSeamsOnCubemapFiltering"b1}"miscHash"I)""(?="lodMinClampHash"I"lodMinClamp"f)""(?="lodMaxClampHash"I"lodMaxClamp"f)""(?="lodBiasHash"I"lodBias"f)"maxAnisotropy"Q"label"@"NSString""resourceIndex"Q"customBorderColorValue"[4I]"pixelFormat"Q} @ 24 (size 64)
  property borderColorSPI : TQ,N
  property customBorderColorValue_0 : TI,N
  property customBorderColorValue_1 : TI,N
  property customBorderColorValue_2 : TI,N
  property customBorderColorValue_3 : TI,N
  property reductionMode : TQ,N
  property forceSeamsOnCubemapFiltering : Tc,N
  instance methods (60):
    - dealloc  : v16@0:8  imp=0x7ff80d36a0d0
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d475563
    - description  : @16@0:8  imp=0x7ff80d475ce0
    - hash  : Q16@0:8  imp=0x7ff80d4760eb
    - init  : @16@0:8  imp=0x7ff80d369c48
    - isEqual:  : c24@0:8@16  imp=0x7ff80d476163
    - compareFunction  : Q16@0:8  imp=0x7ff80d47600c
    - setPixelFormat:  : v24@0:8Q16  imp=0x7ff80d475fe6
    - borderColor  : Q16@0:8  imp=0x7ff80d475dfc
    - borderColorSPI  : Q16@0:8  imp=0x7ff80d475e31
    - descriptorPrivate  : r^{MTLSamplerDescriptorPrivate=(?={?=b2b2b2b3b3b3b1b2b1b3b1b2b1b1}I)(?=If)(?=If)(?=If)Q@Q[4I]Q}16@0:8  imp=0x7ff80d36a0c0
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d475756
    - label  : @16@0:8  imp=0x7ff80d36a09c
    - lodAverage  : c16@0:8  imp=0x7ff80d475fb0
    - lodMaxClamp  : f16@0:8  imp=0x7ff80d475f64
    - lodMinClamp  : f16@0:8  imp=0x7ff80d475f3e
    - magFilter  : Q16@0:8  imp=0x7ff80d475d25
    - maxAnisotropy  : Q16@0:8  imp=0x7ff80d475d8d
    - minFilter  : Q16@0:8  imp=0x7ff80d475cf4
    - mipFilter  : Q16@0:8  imp=0x7ff80d475d59
    - normalizedCoordinates  : c16@0:8  imp=0x7ff80d475f28
    - pixelFormat  : Q16@0:8  imp=0x7ff80d36a0ae
    - rAddressMode  : Q16@0:8  imp=0x7ff80d475de6
    - reductionMode  : Q16@0:8  imp=0x7ff80d476058
    - resourceIndex  : Q16@0:8  imp=0x7ff80d4760c7
    - sAddressMode  : Q16@0:8  imp=0x7ff80d475dba
    - setForceResourceIndex:  : v20@0:8c16  imp=0x7ff80d4760a4
    - setLabel:  : v24@0:8@16  imp=0x7ff80d369d29
    - setResourceIndex:  : v24@0:8Q16  imp=0x7ff80d4760d9
    - supportArgumentBuffers  : c16@0:8  imp=0x7ff80d476022
    - tAddressMode  : Q16@0:8  imp=0x7ff80d475dd0
    - setMagFilter:  : v24@0:8Q16  imp=0x7ff80d36a172
    - setMinFilter:  : v24@0:8Q16  imp=0x7ff80d36a113
    - setNormalizedCoordinates:  : v20@0:8c16  imp=0x7ff80d369d09
    - setSAddressMode:  : v24@0:8Q16  imp=0x7ff80d369cc9
    - setTAddressMode:  : v24@0:8Q16  imp=0x7ff80d369ce9
    - setBorderColor:  : v24@0:8Q16  imp=0x7ff80d475e11
    - setMaxAnisotropy:  : v24@0:8Q16  imp=0x7ff80d36da9f
    - setMipFilter:  : v24@0:8Q16  imp=0x7ff80d36da42
    - lodBias  : f16@0:8  imp=0x7ff80d475f8a
    - setLodMinClamp:  : v20@0:8f16  imp=0x7ff80d475f51
    - setLodMaxClamp:  : v20@0:8f16  imp=0x7ff80d475f77
    - customBorderColorValue_0  : I16@0:8  imp=0x7ff80d475e66
    - customBorderColorValue_1  : I16@0:8  imp=0x7ff80d475e77
    - customBorderColorValue_2  : I16@0:8  imp=0x7ff80d475e88
    - customBorderColorValue_3  : I16@0:8  imp=0x7ff80d475e99
    - forceResourceIndex  : c16@0:8  imp=0x7ff80d47608e
    - forceSeamsOnCubemapFiltering  : c16@0:8  imp=0x7ff80d475eee
    - setBorderColorSPI:  : v24@0:8Q16  imp=0x7ff80d475e46
    - setCompareFunction:  : v24@0:8Q16  imp=0x7ff80d36daea
    - setCustomBorderColorValue_0:  : v20@0:8I16  imp=0x7ff80d475eaa
    - setCustomBorderColorValue_1:  : v20@0:8I16  imp=0x7ff80d475ebb
    - setCustomBorderColorValue_2:  : v20@0:8I16  imp=0x7ff80d475ecc
    - setCustomBorderColorValue_3:  : v20@0:8I16  imp=0x7ff80d475edd
    - setForceSeamsOnCubemapFiltering:  : v20@0:8c16  imp=0x7ff80d475f04
    - setLodAverage:  : v20@0:8c16  imp=0x7ff80d475fc6
    - setLodBias:  : v20@0:8f16  imp=0x7ff80d475f9d
    - setRAddressMode:  : v24@0:8Q16  imp=0x7ff80d36dfc0
    - setReductionMode:  : v24@0:8Q16  imp=0x7ff80d47606e
    - setSupportArgumentBuffers:  : v20@0:8c16  imp=0x7ff80d476038

## MTLSharedEventHandle : NSObject

- address: 0x7ff843e15dc8  ro: 0x7ff84110ef20
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _priv : ^{MTLSharedEventHandlePrivate=I@Q} @ 8 (size 8)
  property label : T@"NSString",R
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ff80d4ebe31
    - encodeWithCoder:  : v24@0:8@16  imp=0x7ff80d4ebe9d
    - initWithCoder:  : @24@0:8@16  imp=0x7ff80d4ebf4a
    - label  : @16@0:8  imp=0x7ff80d4ebd30
    - eventPort  : I16@0:8  imp=0x7ff80d4ebd24
    - initWithSharedEvent:  : @24@0:8@16  imp=0x7ff80d4ebd4c
    - labelTraceID  : Q16@0:8  imp=0x7ff80d4ebd3e
  class methods (1):
    - supportsSecureCoding  : c16@0:8  imp=0x7ff80d4ebd19

## MTLSharedEventListener : NSObject

- address: 0x7ff843e15e40  ro: 0x7ff84110efc8
- instance size: 8  ivar start: 8  flags: 0x0
  property dispatchQueue : T@"NSObject<OS_dispatch_queue>",R,D
  instance methods (2):
    - init  : @16@0:8  imp=0x7ff80d4ec032
    - initWithDispatchQueue:  : @24@0:8@16  imp=0x7ff80d4ec061
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4ec06f
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ec079

## MTLSharedEventListenerInternal : MTLSharedEventListener

- address: 0x7ff843e15e68  ro: 0x7ff84110f0a0
- instance size: 24  ivar start: 8  flags: 0x10
  ivar _notificationPort : ^{IONotificationPort=} @ 8 (size 8)
  ivar _dispatchQueue : @"NSObject<OS_dispatch_queue>" @ 16 (size 8)
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ff80d4ec236
    - init  : @16@0:8  imp=0x7ff80d4ec0e4
    - dispatchQueue  : @16@0:8  imp=0x7ff80d4ec2ae
    - initWithDispatchQueue:  : @24@0:8@16  imp=0x7ff80d4ec187
    - _notifyEventPort:event:atValue:block:  : v44@0:8I16@20Q28@?36  imp=0x7ff80d4ec2bf

## MTLSharedTextureHandle : NSObject

- address: 0x7ff843e147c0  ro: 0x7ff8410f6250
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _priv : ^{MTLSharedTextureHandlePrivate=^{__IOSurface}@@} @ 8 (size 8)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff80d44f16b
    - encodeWithCoder:  : v24@0:8@16  imp=0x7ff80d44f062
    - initWithCoder:  : @24@0:8@16  imp=0x7ff80d44ef65
    - device  : @16@0:8  imp=0x7ff80d44f1ed
    - ioSurface  : ^{__IOSurface=}16@0:8  imp=0x7ff80d44f14d
    - label  : @16@0:8  imp=0x7ff80d44f1df
    - initWithMachPort:  : @20@0:8I16  imp=0x7ff80d44f0ba
    - createMachPort  : I16@0:8  imp=0x7ff80d44f15a
    - initWithIOSurface:label:  : @32@0:8^{__IOSurface=}16@24  imp=0x7ff80d44ed8a
  class methods (1):
    - supportsSecureCoding  : c16@0:8  imp=0x7ff80d44ed7f

## MTLStageInputOutputDescriptor : NSObject

- address: 0x7ff843e11728  ro: 0x7ff8410e6aa8
- instance size: 8  ivar start: 8  flags: 0x0
  property layouts : T@"MTLBufferLayoutDescriptorArray",R,D
  property attributes : T@"MTLAttributeDescriptorArray",R,D
  property indexType : TQ,D,N
  property indexBufferIndex : TQ,D,N
  instance methods (3):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d383568
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d383576
    - reset  : v16@0:8  imp=0x7ff80d383570
  class methods (3):
    - alloc  : @16@0:8  imp=0x7ff80d3834f3
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3834fd
    - stageInputOutputDescriptor  : @16@0:8  imp=0x7ff80d3834da

## MTLStageInputOutputDescriptorInternal : MTLStageInputOutputDescriptor

- address: 0x7ff843e0fe00  ro: 0x7ff8410e6bc0
- instance size: 40  ivar start: 8  flags: 0x10
  ivar _vertexBufferArray : @"MTLBufferLayoutDescriptorArrayInternal" @ 8 (size 8)
  ivar _attributeArray : @"MTLAttributeDescriptorArrayInternal" @ 16 (size 8)
  ivar _indexBufferIndex : Q @ 24 (size 8)
  ivar _indexType : Q @ 32 (size 8)
  instance methods (16):
    - dealloc  : v16@0:8  imp=0x7ff80d38364e
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d383ea9
    - description  : @16@0:8  imp=0x7ff80d383dc9
    - hash  : Q16@0:8  imp=0x7ff80d383fd5
    - init  : @16@0:8  imp=0x7ff80d38357e
    - isEqual:  : c24@0:8@16  imp=0x7ff80d384129
    - layouts  : @16@0:8  imp=0x7ff80d3835e8
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d3836a6
    - indexType  : Q16@0:8  imp=0x7ff80d38360a
    - reset  : v16@0:8  imp=0x7ff80d383ddd
    - attributes  : @16@0:8  imp=0x7ff80d3835f9
    - setIndexType:  : v24@0:8Q16  imp=0x7ff80d38361b
    - indexBufferIndex  : Q16@0:8  imp=0x7ff80d38362c
    - newSerializedDescriptor  : @16@0:8  imp=0x7ff80d384324
    - setIndexBufferIndex:  : v24@0:8Q16  imp=0x7ff80d38363d
    - validateWithVertexFunction:error:renderPipelineDescriptor:  : c40@0:8@16^@24@32  imp=0x7ff80d3847fc
  class methods (1):
    - vertexDescriptor  : @16@0:8  imp=0x7ff80d383e90

## MTLStencilDescriptor : NSObject

- address: 0x7ff843e11750  ro: 0x7ff84110f438
- instance size: 8  ivar start: 8  flags: 0x0
  property stencilPrivate : Tr^{MTLStencilDescriptorPrivate=QQQQII},R,D
  property stencilCompareFunction : TQ,D,N
  property stencilFailureOperation : TQ,D,N
  property depthFailureOperation : TQ,D,N
  property depthStencilPassOperation : TQ,D,N
  property readMask : TI,D,N
  property writeMask : TI,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ece57
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d366ab6
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d366ac0

## MTLStencilDescriptorInternal : MTLStencilDescriptor

- address: 0x7ff843e10b70  ro: 0x7ff84110f508
- instance size: 48  ivar start: 8  flags: 0x10
  ivar _private : {MTLStencilDescriptorPrivate="stencilCompareFunction"Q"stencilFailureOperation"Q"depthFailureOperation"Q"depthStencilPassOperation"Q"readMask"I"writeMask"I} @ 8 (size 40)
  property stencilPrivate : Tr^{MTLStencilDescriptorPrivate=QQQQII},R
  instance methods (19):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d366c61
    - description  : @16@0:8  imp=0x7ff80d4ed16b
    - hash  : Q16@0:8  imp=0x7ff80d4ece5f
    - init  : @16@0:8  imp=0x7ff80d366b2b
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4ece9c
    - depthFailureOperation  : Q16@0:8  imp=0x7ff80d367129
    - depthStencilPassOperation  : Q16@0:8  imp=0x7ff80d367117
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4ecf35
    - readMask  : I16@0:8  imp=0x7ff80d36713b
    - setReadMask:  : v20@0:8I16  imp=0x7ff80d366bcf
    - setWriteMask:  : v20@0:8I16  imp=0x7ff80d366be0
    - stencilCompareFunction  : Q16@0:8  imp=0x7ff80d3670f4
    - stencilFailureOperation  : Q16@0:8  imp=0x7ff80d367105
    - writeMask  : I16@0:8  imp=0x7ff80d36714c
    - setDepthFailureOperation:  : v24@0:8Q16  imp=0x7ff80d366b9a
    - setDepthStencilPassOperation:  : v24@0:8Q16  imp=0x7ff80d366bac
    - setStencilCompareFunction:  : v24@0:8Q16  imp=0x7ff80d366bbe
    - setStencilFailureOperation:  : v24@0:8Q16  imp=0x7ff80d366b88
    - stencilPrivate  : r^{MTLStencilDescriptorPrivate=QQQQII}16@0:8  imp=0x7ff80d4ecf25

## MTLStitchedLibraryDescriptor : NSObject

- address: 0x7ff843e16160  ro: 0x7ff8411109c8
- instance size: 40  ivar start: 8  flags: 0x0
  ivar _functionGraphs : @"NSArray" @ 8 (size 8)
  ivar _functions : @"NSArray" @ 16 (size 8)
  ivar _binaryArchives : @"NSArray" @ 24 (size 8)
  ivar _options : Q @ 32 (size 8)
  property functionGraphs : T@"NSArray",C,N,V_functionGraphs
  property functions : T@"NSArray",C,N,V_functions
  property binaryArchives : T@"NSArray",C,N,V_binaryArchives
  property options : TQ,N,V_options
  instance methods (13):
    - dealloc  : v16@0:8  imp=0x7ff80d4ef394
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4ef31e
    - description  : @16@0:8  imp=0x7ff80d4ef697
    - init  : @16@0:8  imp=0x7ff80d4ef2d0
    - options  : Q16@0:8  imp=0x7ff80d4ef6f6
    - binaryArchives  : @16@0:8  imp=0x7ff80d4ef6dd
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4ef3e5
    - functions  : @16@0:8  imp=0x7ff80d4ef6c4
    - setBinaryArchives:  : v24@0:8@16  imp=0x7ff80d4ef6e7
    - setFunctions:  : v24@0:8@16  imp=0x7ff80d4ef6ce
    - setOptions:  : v24@0:8Q16  imp=0x7ff80d4ef700
    - functionGraphs  : @16@0:8  imp=0x7ff80d4ef6ab
    - setFunctionGraphs:  : v24@0:8@16  imp=0x7ff80d4ef6b5

## MTLStitchedLibraryDescriptorSPI : MTLStitchedLibraryDescriptor

- address: 0x7ff843e16520  ro: 0x7ff841111640
- instance size: 40  ivar start: 40  flags: 0x0
  instance methods (2):
    - description  : @16@0:8  imp=0x7ff80d4f1384
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4f0f00

## MTLStructMember : NSObject

- address: 0x7ff843e11778  ro: 0x7ff841108c88
- instance size: 8  ivar start: 8  flags: 0x0
  property name : T@"NSString",R,D
  property offset : TQ,R,D
  property dataType : TQ,R,D
  property argumentIndex : TQ,R,D
  instance methods (6):
    - arrayType  : @16@0:8  imp=0x7ff80d4d0879
    - pointerType  : @16@0:8  imp=0x7ff80d4d0889
    - renderTargetIndex  : Q16@0:8  imp=0x7ff80d4d0899
    - structType  : @16@0:8  imp=0x7ff80d4d0871
    - indirectArgumentType  : @16@0:8  imp=0x7ff80d4d0891
    - textureReferenceType  : @16@0:8  imp=0x7ff80d4d0881
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4d07fc
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4d0806

## MTLStructMemberInternal : MTLStructMember

- address: 0x7ff843e10918  ro: 0x7ff841108ea8
- instance size: 88  ivar start: 8  flags: 0x10
  ivar _name : @"NSString" @ 8 (size 8)
  ivar _offset : Q @ 16 (size 8)
  ivar _dataType : b16 @ 24 (size 8)
  ivar _details : @ @ 32 (size 8)
  ivar _pixelFormat : Q @ 40 (size 8)
  ivar _aluType : Q @ 48 (size 8)
  ivar _argumentIndex : Q @ 56 (size 8)
  ivar _render_target : Q @ 64 (size 8)
  ivar _raster_order_group : Q @ 72 (size 8)
  ivar _typeInfo : @"MTLType" @ 80 (size 8)
  property pixelFormat : TQ,R,V_pixelFormat
  property aluType : TQ,R,V_aluType
  property render_target : TQ,R,V_render_target
  property raster_order_group : TQ,R,V_raster_order_group
  instance methods (21):
    - dealloc  : v16@0:8  imp=0x7ff80d4d09cb
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4d0ea5
    - name  : @16@0:8  imp=0x7ff80d4d0fec
    - argumentIndex  : Q16@0:8  imp=0x7ff80d4d1041
    - arrayType  : @16@0:8  imp=0x7ff80d4d0a42
    - dataType  : Q16@0:8  imp=0x7ff80d4d100e
    - dataTypeDescription  : @16@0:8  imp=0x7ff80d4d0c91
    - indirectArgumentIndex  : Q16@0:8  imp=0x7ff80d4d0a31
    - initWithName:offset:dataType:pixelFormat:aluType:indirectArgumentIndex:render_target:raster_order_group:details:  : @88@0:8@16Q24Q32Q40Q48Q56Q64Q72@80  imp=0x7ff80d4d08ab
    - offset  : Q16@0:8  imp=0x7ff80d4d0ffd
    - pixelFormat  : Q16@0:8  imp=0x7ff80d4d101f
    - pointerType  : @16@0:8  imp=0x7ff80d4d0ac2
    - setOffset:  : v24@0:8Q16  imp=0x7ff80d4d0afc
    - structType  : @16@0:8  imp=0x7ff80d4d0a65
    - aluType  : Q16@0:8  imp=0x7ff80d4d1030
    - formattedDescription:withPrintedTypes:  : @32@0:8Q16@24  imp=0x7ff80d4d0ca2
    - indirectArgumentType  : @16@0:8  imp=0x7ff80d4d0b0d
    - isMemberLayoutThreadSafeWith:  : B24@0:8@16  imp=0x7ff80d4d0b1e
    - raster_order_group  : Q16@0:8  imp=0x7ff80d4d1063
    - render_target  : Q16@0:8  imp=0x7ff80d4d1052
    - textureReferenceType  : @16@0:8  imp=0x7ff80d4d0a88

## MTLStructType : MTLType

- address: 0x7ff843e117a0  ro: 0x7ff841108440
- instance size: 8  ivar start: 8  flags: 0x0
  property members : T@"NSArray",R,D
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4cea36
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4cea40

## MTLStructTypeInternal : MTLStructType

- address: 0x7ff843e107b0  ro: 0x7ff8411085a0
- instance size: 48  ivar start: 8  flags: 0x10
  ivar _dataType : Q @ 8 (size 8)
  ivar _dictionary : @"NSDictionary" @ 16 (size 8)
  ivar _members : @"NSArray" @ 24 (size 8)
  ivar _isIndirectArgumentBuffer : c @ 32 (size 1)
  ivar _typeName : @"NSString" @ 40 (size 8)
  property isIndirectArgumentBuffer : Tc,V_isIndirectArgumentBuffer
  property typeName : T@"NSString",R,V_typeName
  instance methods (15):
    - dealloc  : v16@0:8  imp=0x7ff80d4cef0c
    - description  : @16@0:8  imp=0x7ff80d4cf317
    - init  : @16@0:8  imp=0x7ff80d4cece5
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4cf67a
    - members  : @16@0:8  imp=0x7ff80d4cf359
    - dataType  : Q16@0:8  imp=0x7ff80d4cf7b2
    - isStructLayoutThreadSafeWith:  : B24@0:8@16  imp=0x7ff80d4cf36a
    - setMembers:count:  : v32@0:8^@16Q24  imp=0x7ff80d4ced23
    - initWithMembers:count:typeName:  : @40@0:8^@16Q24@32  imp=0x7ff80d4cec9e
    - formattedDescription:withPrintedTypes:  : @32@0:8Q16@24  imp=0x7ff80d4cef72
    - initWithMembers:count:  : @32@0:8^@16Q24  imp=0x7ff80d4ceab3
    - isIndirectArgumentBuffer  : c16@0:8  imp=0x7ff80d4cf7c3
    - memberByName:  : @24@0:8@16  imp=0x7ff80d4ceeef
    - setIsIndirectArgumentBuffer:  : v20@0:8c16  imp=0x7ff80d4cf7d4
    - typeName  : @16@0:8  imp=0x7ff80d4cf7e4

## MTLTag : NSObject

- address: 0x7ff843e152b0  ro: 0x7ff8411025a8
- instance size: 16  ivar start: 8  flags: 0x10
  ivar _tagType : Q @ 8 (size 8)
  property tagType : TQ,R,V_tagType
  instance methods (3):
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d487b9d
    - tagType  : Q16@0:8  imp=0x7ff80d487ca2
    - initWithTagType:  : @24@0:8Q16  imp=0x7ff80d487b90

## MTLTargetDeviceArchitecture : NSObject

- address: 0x7ff843e14f40  ro: 0x7ff8410fedd0
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _cpuType : I @ 8 (size 4)
  ivar _subType : I @ 12 (size 4)
  ivar _version : {MTLTargetDeviceArchVersion="major"S"minor"C"update"C} @ 16 (size 4)
  ivar _driverVersion : Q @ 24 (size 8)
  property cpuType : TI,N,V_cpuType
  property subType : TI,N,V_subType
  property version : T{MTLTargetDeviceArchVersion=SCC},N,V_version
  property versionCombined : TI,R
  property driverVersion : TQ,N,V_driverVersion
  instance methods (10):
    - init  : @16@0:8  imp=0x7ff80d47c6cf
    - version  : {MTLTargetDeviceArchVersion=SCC}16@0:8  imp=0x7ff80d47c75e
    - setVersion:  : v20@0:8{MTLTargetDeviceArchVersion=SCC}16  imp=0x7ff80d47c767
    - cpuType  : I16@0:8  imp=0x7ff80d47c726
    - setCpuType:  : v20@0:8I16  imp=0x7ff80d47c72f
    - subType  : I16@0:8  imp=0x7ff80d47c738
    - versionCombined  : I16@0:8  imp=0x7ff80d47c70a
    - driverVersion  : Q16@0:8  imp=0x7ff80d47c74a
    - setDriverVersion:  : v24@0:8Q16  imp=0x7ff80d47c754
    - setSubType:  : v20@0:8I16  imp=0x7ff80d47c741

## MTLTextureBindingInternal : MTLBindingInternal

- address: 0x7ff843e13fa0  ro: 0x7ff8410f2498
- instance size: 172  ivar start: 168  flags: 0x10
  ivar _textureType : b15 @ 168 (size 2)
  ivar _isDepthTexture : b1 @ 169 (size 2)
  ivar _textureDataType : S @ 170 (size 2)
  property textureType : TQ,R
  property textureDataType : TQ,R
  property depthTexture : Tc,R,GisDepthTexture
  property arrayLength : TQ,R
  property name : T@"NSString",R
  property type : Tq,R
  property access : TQ,R
  property index : TQ,R
  property used : Tc,R,GisUsed
  property argument : Tc,R,GisArgument
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (6):
    - isEqual:  : c24@0:8@16  imp=0x7ff80d406d36
    - textureDataType  : Q16@0:8  imp=0x7ff80d406bb2
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d406bc3
    - textureType  : Q16@0:8  imp=0x7ff80d406b86
    - initWithName:access:isActive:locationIndex:arraySize:dataType:textureType:isDepthTexture:  : @72@0:8@16Q24c32Q36Q44Q52Q60B68  imp=0x7ff80d406a9b
    - isDepthTexture  : c16@0:8  imp=0x7ff80d406b9c

## MTLTextureDescriptor : NSObject

- address: 0x7ff843e117c8  ro: 0x7ff8410f6448
- instance size: 8  ivar start: 8  flags: 0x0
  property forceResourceIndex : Tc,D,N
  property resourceIndex : TQ,D,N
  property textureType : TQ,D,N
  property pixelFormat : TQ,D,N
  property width : TQ,D,N
  property height : TQ,D,N
  property depth : TQ,D,N
  property mipmapLevelCount : TQ,D,N
  property sampleCount : TQ,D,N
  property arrayLength : TQ,D,N
  property resourceOptions : TQ,D,N
  property cpuCacheMode : TQ,D,N
  property storageMode : TQ,D,N
  property hazardTrackingMode : TQ,D,N
  property usage : TQ,D,N
  property allowGPUOptimizedContents : Tc,D,N
  property compressionType : Tq,D,N
  property swizzle : T{?=CCCC},D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d44f1fc
  class methods (5):
    - alloc  : @16@0:8  imp=0x7ff80d34fbbb
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d34fbc5
    - texture2DDescriptorWithPixelFormat:width:height:mipmapped:  : @44@0:8Q16Q24Q32c40  imp=0x7ff80d35cf52
    - textureBufferDescriptorWithPixelFormat:width:resourceOptions:usage:  : @48@0:8Q16Q24Q32Q40  imp=0x7ff80d44f2c9
    - textureCubeDescriptorWithPixelFormat:size:mipmapped:  : @36@0:8Q16Q24c32  imp=0x7ff80d44f217

## MTLTextureDescriptorInternal : MTLTextureDescriptor

- address: 0x7ff843e101c0  ro: 0x7ff8410f6500
- instance size: 208  ivar start: 8  flags: 0x10
  ivar _private : {MTLTextureDescriptorPrivate="textureType"Q"pixelFormat"Q"width"Q"height"Q"depth"Q"mipmapLevelCount"Q"sampleCount"Q"arrayLength"Q"zeroFill"c"rotation"Q"framebufferOnly"c"isDrawable"c"swizzle"I"writeSwizzleEnabled"c"compressionMode"Q""(?="textureUsage"Q"usage"Q)"resourceOptions"Q"sparseSurfaceDefaultValue"Q"allowGPUOptimizedContents"c"forceResourceIndex"c"resourceIndex"Q"protectionOptions"Q"compressionFootprint"Q"compressionType"q"colorSpaceConversionMatrix"Q"resolvedUsage"Q"cpuCacheMode"Q"storageMode"Q} @ 8 (size 200)
  instance methods (68):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d44f3e6
    - description  : @16@0:8  imp=0x7ff80d44f990
    - hash  : Q16@0:8  imp=0x7ff80d44f3cd
    - init  : @16@0:8  imp=0x7ff80d34fc32
    - isEqual:  : c24@0:8@16  imp=0x7ff80d44f36b
    - resourceOptions  : Q16@0:8  imp=0x7ff80d44fb02
    - setArrayLength:  : v24@0:8Q16  imp=0x7ff80d35b58c
    - setTextureType:  : v24@0:8Q16  imp=0x7ff80d34fd81
    - swizzle  : {?=CCCC}16@0:8  imp=0x7ff80d44fbac
    - compressionType  : q16@0:8  imp=0x7ff80d44fc50
    - setPixelFormat:  : v24@0:8Q16  imp=0x7ff80d34fdc0
    - setSampleCount:  : v24@0:8Q16  imp=0x7ff80d35b578
    - allowGPUOptimizedContents  : c16@0:8  imp=0x7ff80d44fa42
    - arrayLength  : Q16@0:8  imp=0x7ff80d44fa0a
    - colorSpaceConversionMatrix  : Q16@0:8  imp=0x7ff80d44fcbc
    - compressionFootprint  : Q16@0:8  imp=0x7ff80d44fc26
    - cpuCacheMode  : Q16@0:8  imp=0x7ff80d44fabe
    - depth  : Q16@0:8  imp=0x7ff80d44f9ce
    - descriptorPrivate  : r^{MTLTextureDescriptorPrivate=QQQQQQQQcQccIcQ(?=QQ)QQccQQQqQQQQ}16@0:8  imp=0x7ff80d35c844
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d44f452
    - hazardTrackingMode  : Q16@0:8  imp=0x7ff80d44fb17
    - height  : Q16@0:8  imp=0x7ff80d44f9ba
    - isDrawable  : c16@0:8  imp=0x7ff80d44fcfa
    - mipmapLevelCount  : Q16@0:8  imp=0x7ff80d44f9e2
    - pixelFormat  : Q16@0:8  imp=0x7ff80d35da3e
    - protectionOptions  : Q16@0:8  imp=0x7ff80d44fad5
    - resourceIndex  : Q16@0:8  imp=0x7ff80d44fa94
    - rotation  : Q16@0:8  imp=0x7ff80d44fb77
    - sampleCount  : Q16@0:8  imp=0x7ff80d44f9f6
    - setAllowGPUOptimizedContents:  : v20@0:8c16  imp=0x7ff80d44fa57
    - setDepth:  : v24@0:8Q16  imp=0x7ff80d35b550
    - setForceResourceIndex:  : v20@0:8c16  imp=0x7ff80d44fa80
    - setHeight:  : v24@0:8Q16  imp=0x7ff80d35b53c
    - setMipmapLevelCount:  : v24@0:8Q16  imp=0x7ff80d35b564
    - setProtectionOptions:  : v24@0:8Q16  imp=0x7ff80d36fe1e
    - setResourceIndex:  : v24@0:8Q16  imp=0x7ff80d44faa9
    - setResourceOptions:  : v24@0:8Q16  imp=0x7ff80d35ed94
    - setSparseSurfaceDefaultValue:  : v24@0:8Q16  imp=0x7ff80d44fa30
    - setSwizzle:  : v20@0:8{?=CCCC}16  imp=0x7ff80d44fb9b
    - setUsage:  : v24@0:8Q16  imp=0x7ff80d35b625
    - setWidth:  : v24@0:8Q16  imp=0x7ff80d35b528
    - sparseSurfaceDefaultValue  : Q16@0:8  imp=0x7ff80d44fa1e
    - storageMode  : Q16@0:8  imp=0x7ff80d44faeb
    - swizzleKey  : I16@0:8  imp=0x7ff80d44fbce
    - textureType  : Q16@0:8  imp=0x7ff80d35da50
    - usage  : Q16@0:8  imp=0x7ff80d35da63
    - width  : Q16@0:8  imp=0x7ff80d44f9a6
    - setRotation:  : v24@0:8Q16  imp=0x7ff80d44fb89
    - setStorageMode:  : v24@0:8Q16  imp=0x7ff80d35b5c6
    - framebufferOnly  : c16@0:8  imp=0x7ff80d44fce6
    - setCpuCacheMode:  : v24@0:8Q16  imp=0x7ff80d35b59f
    - setFramebufferOnly:  : v20@0:8c16  imp=0x7ff80d35d02c
    - setHazardTrackingMode:  : v24@0:8Q16  imp=0x7ff80d44fb2e
    - setIsDrawable:  : v20@0:8c16  imp=0x7ff80d35d019
    - setTextureUsage:  : v24@0:8Q16  imp=0x7ff80d44fb65
    - textureUsage  : Q16@0:8  imp=0x7ff80d44fb53
    - setCompressionType:  : v24@0:8q16  imp=0x7ff80d44fc65
    - compressionMode  : Q16@0:8  imp=0x7ff80d44fc02
    - forceResourceIndex  : c16@0:8  imp=0x7ff80d44fa6b
    - lossyCompressionMode  : q16@0:8  imp=0x7ff80d44fc98
    - setColorSpaceConversionMatrix:  : v24@0:8Q16  imp=0x7ff80d44fcd1
    - setCompressionFootprint:  : v24@0:8Q16  imp=0x7ff80d44fc3b
    - setCompressionMode:  : v24@0:8Q16  imp=0x7ff80d44fc14
    - setLossyCompressionMode:  : v24@0:8q16  imp=0x7ff80d44fcaa
    - setSwizzleKey:  : v20@0:8I16  imp=0x7ff80d44fbbd
    - setWriteSwizzleEnabled:  : v20@0:8c16  imp=0x7ff80d44fbdf
    - validateWithDevice:  : c24@0:8@16  imp=0x7ff80d35b638
    - writeSwizzleEnabled  : c16@0:8  imp=0x7ff80d44fbf0

## MTLTextureReferenceType : MTLType

- address: 0x7ff843e117f0  ro: 0x7ff841108a78
- instance size: 8  ivar start: 8  flags: 0x0
  property textureDataType : TQ,R,D
  property textureType : TQ,R,D
  property access : TQ,R,D
  property isDepthTexture : Tc,R,D
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d4cffb5
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4cffbf

## MTLTextureReferenceTypeInternal : MTLTextureReferenceType

- address: 0x7ff843e108a0  ro: 0x7ff841108bb0
- instance size: 41  ivar start: 8  flags: 0x10
  ivar _dataType : Q @ 8 (size 8)
  ivar _textureDataType : Q @ 16 (size 8)
  ivar _textureType : Q @ 24 (size 8)
  ivar _access : Q @ 32 (size 8)
  ivar _isDepthTexture : c @ 40 (size 1)
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff80d4d00ad
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4d0285
    - textureDataType  : Q16@0:8  imp=0x7ff80d4d032c
    - access  : Q16@0:8  imp=0x7ff80d4d034e
    - dataType  : Q16@0:8  imp=0x7ff80d4d031b
    - textureType  : Q16@0:8  imp=0x7ff80d4d033d
    - formattedDescription:withPrintedTypes:  : @32@0:8Q16@24  imp=0x7ff80d4d00dc
    - initWithDataType:textureType:access:isDepthTexture:  : @44@0:8Q16Q24Q32c40  imp=0x7ff80d4d002a
    - isDepthTexture  : c16@0:8  imp=0x7ff80d4d035f

## MTLThreadgroupMemoryBindingInternal : MTLBindingInternal

- address: 0x7ff843e13f50  ro: 0x7ff8410f2220
- instance size: 184  ivar start: 168  flags: 0x10
  ivar _alignment : S @ 168 (size 2)
  ivar _dataSize : I @ 172 (size 4)
  ivar _dataType : Q @ 176 (size 8)
  property threadgroupMemoryAlignment : TQ,R
  property threadgroupMemoryDataSize : TQ,R
  property name : T@"NSString",R
  property type : Tq,R
  property access : TQ,R
  property index : TQ,R
  property used : Tc,R,GisUsed
  property argument : Tc,R,GisArgument
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (10):
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4069fe
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4068b0
    - structType  : @16@0:8  imp=0x7ff80d4067fb
    - threadgroupMemoryDataSize  : Q16@0:8  imp=0x7ff80d4067a8
    - initWithName:type:access:isActive:locationIndex:arraySize:dataType:dataSize:alignment:  : @84@0:8@16Q24Q32c40Q44Q52Q60Q68Q76  imp=0x7ff80d4066c8
    - setStructType:  : v24@0:8@16  imp=0x7ff80d4068a7
    - setStructType:doRetain:  : v28@0:8@16c24  imp=0x7ff80d40680d
    - threadgroupMemoryAlignment  : Q16@0:8  imp=0x7ff80d406797
    - threadgroupMemoryDataType  : Q16@0:8  imp=0x7ff80d4067b8
    - threadgroupMemoryStructType  : @16@0:8  imp=0x7ff80d4067c9

## MTLTileRenderPipelineColorAttachmentDescriptor : NSObject

- address: 0x7ff843e12b00  ro: 0x7ff8410e5110
- instance size: 8  ivar start: 8  flags: 0x0
  property pixelFormat : TQ,D,N
  instance methods (1):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d37cfc4
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d37cf4f
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d37cf59

## MTLTileRenderPipelineColorAttachmentDescriptorArray : NSObject

- address: 0x7ff843e12ba0  ro: 0x7ff8410e5258
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (2):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d37d33c
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d37d344
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d37d2c7
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d37d2d1

## MTLTileRenderPipelineColorAttachmentDescriptorArrayInternal : MTLTileRenderPipelineColorAttachmentDescriptorArray

- address: 0x7ff843e12bc8  ro: 0x7ff8410e5310
- instance size: 72  ivar start: 8  flags: 0x10
  ivar _descriptors : [8@"MTLTileRenderPipelineColorAttachmentDescriptorInternal"] @ 8 (size 64)
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ff80d37d34a
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d37d3ab
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d37d3ed

## MTLTileRenderPipelineColorAttachmentDescriptorInternal : MTLTileRenderPipelineColorAttachmentDescriptor

- address: 0x7ff843e12b28  ro: 0x7ff8410e51c8
- instance size: 12  ivar start: 8  flags: 0x10
  ivar _private : {MTLTileRenderPipelineAttachmentDescriptorPrivate=""(?=""{?="pixelFormat"I}""{?="bits"I})} @ 8 (size 4)
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff80d37d00e
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d37d0a7
    - description  : @16@0:8  imp=0x7ff80d37d248
    - hash  : Q16@0:8  imp=0x7ff80d37d08e
    - init  : @16@0:8  imp=0x7ff80d37cfcc
    - isEqual:  : c24@0:8@16  imp=0x7ff80d37d03d
    - setPixelFormat:  : v24@0:8Q16  imp=0x7ff80d37d26c
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d37d0fd
    - pixelFormat  : Q16@0:8  imp=0x7ff80d37d25c

## MTLTileRenderPipelineDescriptor : NSObject

- address: 0x7ff843e12c40  ro: 0x7ff8410e54f8
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _supportAddingBinaryFunctions : c @ 8 (size 1)
  ivar _preloadedLibraries : @"NSArray" @ 16 (size 8)
  ivar _maxCallStackDepth : Q @ 24 (size 8)
  property label : T@"NSString",C,D,N
  property tileFunction : T@"<MTLFunction>",&,D,N
  property rasterSampleCount : TQ,D,N
  property colorAttachments : T@"MTLTileRenderPipelineColorAttachmentDescriptorArray",R,D
  property threadgroupSizeMatchesTileSize : Tc,D,N
  property tileBuffers : T@"MTLPipelineBufferDescriptorArray",R,D
  property maxTotalThreadsPerThreadgroup : TQ,D,N
  property binaryArchives : T@"NSArray",C,D,N
  property preloadedLibraries : T@"NSArray",C,N,V_preloadedLibraries
  property linkedFunctions : T@"MTLLinkedFunctions",C,D,N
  property supportAddingBinaryFunctions : Tc,N,V_supportAddingBinaryFunctions
  property maxCallStackDepth : TQ,N,V_maxCallStackDepth
  property shaderValidation : Tq,D,N
  instance methods (8):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d37d4f1
    - maxCallStackDepth  : Q16@0:8  imp=0x7ff80d37d525
    - preloadedLibraries  : @16@0:8  imp=0x7ff80d37d4f9
    - reset  : v16@0:8  imp=0x7ff80d37d4eb
    - setPreloadedLibraries:  : v24@0:8@16  imp=0x7ff80d37d503
    - supportAddingBinaryFunctions  : c16@0:8  imp=0x7ff80d37d512
    - setMaxCallStackDepth:  : v24@0:8Q16  imp=0x7ff80d37d52f
    - setSupportAddingBinaryFunctions:  : v20@0:8c16  imp=0x7ff80d37d51c
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d37d476
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d37d480

## MTLTileRenderPipelineDescriptorInternal : MTLTileRenderPipelineDescriptor

- address: 0x7ff843e12c68  ro: 0x7ff8410e5af0
- instance size: 200  ivar start: 32  flags: 0x10
  ivar _private : {MTLTileRenderPipelineDescriptorPrivate="attachments"@"MTLTileRenderPipelineColorAttachmentDescriptorArrayInternal"""(?="sampleCount"Q"rasterSampleCount"Q)"label"@"NSString""tileFunction"@"<MTLFunction>""threadgroupSizeMatchesTileSize"B"paddingToRemove"Q"colorSampleCount"Q"tileBuffers"@"MTLPipelineBufferDescriptorArrayInternal""maxTotalThreadsPerThreadgroup"S"textureWriteRoundingMode"q"pluginData"@"NSDictionary""binaryArchives"@"NSArray""linkedFunctions"@"MTLLinkedFunctions""preloadedLibraries"@"NSArray""maxStackCallDepth"Q"supportAddingBinaryFunctions"c"profileControl"@"MTLProfileControl""maxAccelerationStructureTraversalDepth"Q"gpuCompilerSPIOptions"@"NSDictionary""shaderValidation"q"shaderValidationState"q} @ 32 (size 168)
  instance methods (55):
    - dealloc  : v16@0:8  imp=0x7ff80d37d60e
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d37d6aa
    - description  : @16@0:8  imp=0x7ff80d37e055
    - hash  : Q16@0:8  imp=0x7ff80d37e691
    - init  : @16@0:8  imp=0x7ff80d37d539
    - isEqual:  : c24@0:8@16  imp=0x7ff80d37e8a0
    - linkedFunctions  : @16@0:8  imp=0x7ff80d37e4fa
    - setSampleCount:  : v24@0:8Q16  imp=0x7ff80d37e07b
    - _descriptorPrivate  : r^{MTLTileRenderPipelineDescriptorPrivate=@(?=QQ)@@BQQ@Sq@@@@Qc@Q@qq}16@0:8  imp=0x7ff80d37e42c
    - binaryArchives  : @16@0:8  imp=0x7ff80d37e4e8
    - colorAttachments  : @16@0:8  imp=0x7ff80d37eb52
    - colorSampleCount  : Q16@0:8  imp=0x7ff80d37e103
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d37d8a9
    - gpuCompilerSPIOptions  : @16@0:8  imp=0x7ff80d37f7a9
    - label  : @16@0:8  imp=0x7ff80d37e315
    - maxAccelerationStructureTraversalDepth  : Q16@0:8  imp=0x7ff80d37e19b
    - maxCallStackDepth  : Q16@0:8  imp=0x7ff80d37e66d
    - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff80d37e46b
    - pluginData  : @16@0:8  imp=0x7ff80d37e0b1
    - preloadedLibraries  : @16@0:8  imp=0x7ff80d37e5c1
    - rasterSampleCount  : Q16@0:8  imp=0x7ff80d37e08d
    - reset  : v16@0:8  imp=0x7ff80d37e219
    - sampleCount  : Q16@0:8  imp=0x7ff80d37e069
    - setBinaryArchives:  : v24@0:8@16  imp=0x7ff80d37e4a1
    - setGpuCompilerSPIOptions:  : v24@0:8@16  imp=0x7ff80d37f75c
    - setLabel:  : v24@0:8@16  imp=0x7ff80d37e327
    - setLinkedFunctions:  : v24@0:8@16  imp=0x7ff80d37e549
    - setPluginData:  : v24@0:8@16  imp=0x7ff80d37e0c3
    - setPreloadedLibraries:  : v24@0:8@16  imp=0x7ff80d37e5d3
    - setTileFunction:  : v24@0:8@16  imp=0x7ff80d37e39c
    - shaderValidation  : q16@0:8  imp=0x7ff80d37e1da
    - shaderValidationState  : q16@0:8  imp=0x7ff80d37e204
    - supportAddingBinaryFunctions  : c16@0:8  imp=0x7ff80d37e64a
    - textureWriteRoundingMode  : q16@0:8  imp=0x7ff80d37e48f
    - threadgroupSizeMatchesTileSize  : c16@0:8  imp=0x7ff80d37e41a
    - tileFunction  : @16@0:8  imp=0x7ff80d37e3f4
    - setThreadgroupSizeMatchesTileSize:  : v20@0:8c16  imp=0x7ff80d37e406
    - insertLibraries  : @16@0:8  imp=0x7ff80d37e61a
    - newPipelineScript  : @16@0:8  imp=0x7ff80d37f752
    - newSerializedTileDataWithFlags:options:error:  : @40@0:8Q16Q24^@32  imp=0x7ff80d37f197
    - profileControl  : @16@0:8  imp=0x7ff80d37e139
    - setColorSampleCount:  : v24@0:8Q16  imp=0x7ff80d37e115
    - setInsertLibraries:  : v24@0:8@16  imp=0x7ff80d37e62c
    - setMaxAccelerationStructureTraversalDepth:  : v24@0:8Q16  imp=0x7ff80d37e1b0
    - setMaxCallStackDepth:  : v24@0:8Q16  imp=0x7ff80d37e67f
    - setMaxTotalThreadsPerThreadgroup:  : v24@0:8Q16  imp=0x7ff80d37e43c
    - setProfileControl:  : v24@0:8@16  imp=0x7ff80d37e14e
    - setRasterSampleCount:  : v24@0:8Q16  imp=0x7ff80d37e09f
    - setShaderValidation:  : v24@0:8q16  imp=0x7ff80d37e1c5
    - setShaderValidationState:  : v24@0:8q16  imp=0x7ff80d37e1ef
    - setSupportAddingBinaryFunctions:  : v20@0:8c16  imp=0x7ff80d37e65c
    - setTextureWriteRoundingMode:  : v24@0:8q16  imp=0x7ff80d37e47d
    - tileBuffers  : @16@0:8  imp=0x7ff80d37e127
    - validateWithDevice:  : v24@0:8@16  imp=0x7ff80d37f161
    - validateWithDevice:error:  : c32@0:8@16^@24  imp=0x7ff80d37eb63

## MTLType : NSObject

- address: 0x7ff843e11818  ro: 0x7ff841108648
- instance size: 8  ivar start: 8  flags: 0x0
  property dataType : TQ,R,D
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d36f205
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d36f20f

## MTLTypeInternal : MTLType

- address: 0x7ff843e10800  ro: 0x7ff841108700
- instance size: 16  ivar start: 8  flags: 0x10
  ivar _dataType : Q @ 8 (size 8)
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ff80d4cf835
    - description  : @16@0:8  imp=0x7ff80d4cf8c9
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4cf90b
    - dataType  : Q16@0:8  imp=0x7ff80d36f3c0
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4cf87a
    - formattedDescription:withPrintedTypes:  : @32@0:8Q16@24  imp=0x7ff80d4cf865
    - initWithDataType:  : @24@0:8Q16  imp=0x7ff80d36f27a

## MTLVertexAttribute : NSObject

- address: 0x7ff843e11840  ro: 0x7ff8411021b0
- instance size: 8  ivar start: 8  flags: 0x0
  property name : T@"NSString",R,D
  property attributeIndex : TQ,R,D
  property attributeType : TQ,R,D
  property active : Tc,R,D,GisActive
  property patchData : Tc,R,D,GisPatchData
  property patchControlPointData : Tc,R,D,GisPatchControlPointData
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d3646fa
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d364704

## MTLVertexAttributeDescriptor : NSObject

- address: 0x7ff843e11868  ro: 0x7ff841112ed8
- instance size: 8  ivar start: 8  flags: 0x0
  property format : TQ,D,N
  property offset : TQ,D,N
  property bufferIndex : TQ,D,N
  instance methods (3):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f3a7c
    - hash  : Q16@0:8  imp=0x7ff80d4f3b3c
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4f3a85
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d361068
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d361072

## MTLVertexAttributeDescriptorArray : NSObject

- address: 0x7ff843e11890  ro: 0x7ff841113060
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (2):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d4f3be8
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4f3bf0
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d360e3b
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d360e45

## MTLVertexAttributeDescriptorArrayInternal : MTLVertexAttributeDescriptorArray

- address: 0x7ff843e10d00  ro: 0x7ff841113118
- instance size: 256  ivar start: 8  flags: 0x10
  ivar _descriptors : [31@"MTLVertexAttributeDescriptorInternal"] @ 8 (size 248)
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ff80d366852
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d361023
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4f3bf9

## MTLVertexAttributeDescriptorInternal : MTLVertexAttributeDescriptor

- address: 0x7ff843e10cb0  ro: 0x7ff841112fd0
- instance size: 32  ivar start: 8  flags: 0x10
  ivar _vertexFormat : Q @ 8 (size 8)
  ivar _offset : Q @ 16 (size 8)
  ivar _bufferIndex : Q @ 24 (size 8)
  instance methods (7):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d36136c
    - setBufferIndex:  : v24@0:8Q16  imp=0x7ff80d361148
    - bufferIndex  : Q16@0:8  imp=0x7ff80d4f3bc3
    - offset  : Q16@0:8  imp=0x7ff80d4f3bd5
    - setOffset:  : v24@0:8Q16  imp=0x7ff80d3610f2
    - format  : Q16@0:8  imp=0x7ff80d4f3bb1
    - setFormat:  : v24@0:8Q16  imp=0x7ff80d3610de

## MTLVertexAttributeInternal : MTLVertexAttribute

- address: 0x7ff843e103a0  ro: 0x7ff8411022c8
- instance size: 40  ivar start: 8  flags: 0x10
  ivar _flags : C @ 8 (size 1)
  ivar _name : @"NSString" @ 16 (size 8)
  ivar _attributeIndex : Q @ 24 (size 8)
  ivar _attributeType : Q @ 32 (size 8)
  instance methods (11):
    - dealloc  : v16@0:8  imp=0x7ff80d4874eb
    - description  : @16@0:8  imp=0x7ff80d487776
    - name  : @16@0:8  imp=0x7ff80d48778a
    - isActive  : c16@0:8  imp=0x7ff80d364fbd
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d48755f
    - attributeType  : Q16@0:8  imp=0x7ff80d36501c
    - setAttributeType:  : v24@0:8Q16  imp=0x7ff80d3647fe
    - attributeIndex  : Q16@0:8  imp=0x7ff80d364fab
    - initWithName:attributeIndex:attributeType:flags:  : @41@0:8@16Q24Q32{MTLAttributeFlags=(?={?=b1b1b1b5}C)}40  imp=0x7ff80d36476f
    - isPatchControlPointData  : c16@0:8  imp=0x7ff80d487547
    - isPatchData  : c16@0:8  imp=0x7ff80d487531

## MTLVertexBufferLayoutDescriptor : NSObject

- address: 0x7ff843e118b8  ro: 0x7ff841112bb8
- instance size: 8  ivar start: 8  flags: 0x0
  property stride : TQ,D,N
  property stepFunction : TQ,D,N
  property stepRate : TQ,D,N
  instance methods (4):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f3839
    - hash  : Q16@0:8  imp=0x7ff80d4f38f8
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4f3841
    - isStrideDynamic  : c16@0:8  imp=0x7ff80d4f396c
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d360f04
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d360f0e

## MTLVertexBufferLayoutDescriptorArray : NSObject

- address: 0x7ff843e118e0  ro: 0x7ff841112d40
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (2):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d4f39e2
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4f39ea
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d360dc5
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d360dcf

## MTLVertexBufferLayoutDescriptorArrayInternal : MTLVertexBufferLayoutDescriptorArray

- address: 0x7ff843e10c60  ro: 0x7ff841112df8
- instance size: 256  ivar start: 8  flags: 0x10
  ivar _descriptors : [31@"MTLVertexBufferLayoutDescriptorInternal"] @ 8 (size 248)
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ff80d3667f0
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ff80d360ec1
    - setObject:atIndexedSubscript:  : v32@0:8@16Q24  imp=0x7ff80d4f39f3

## MTLVertexBufferLayoutDescriptorInternal : MTLVertexBufferLayoutDescriptor

- address: 0x7ff843e10c10  ro: 0x7ff841112cb0
- instance size: 32  ivar start: 8  flags: 0x10
  ivar _stride : Q @ 8 (size 8)
  ivar _stepFunction : Q @ 16 (size 8)
  ivar _instanceStepRate : Q @ 24 (size 8)
  instance methods (9):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3612f8
    - init  : @16@0:8  imp=0x7ff80d360f7a
    - stride  : Q16@0:8  imp=0x7ff80d4f398d
    - setStepFunction:  : v24@0:8Q16  imp=0x7ff80d360fee
    - setStride:  : v24@0:8Q16  imp=0x7ff80d360fda
    - isStrideDynamic  : c16@0:8  imp=0x7ff80d4f399f
    - setStepRate:  : v24@0:8Q16  imp=0x7ff80d361000
    - stepFunction  : Q16@0:8  imp=0x7ff80d4f39bd
    - stepRate  : Q16@0:8  imp=0x7ff80d4f39cf

## MTLVertexDescriptor : NSObject

- address: 0x7ff843e11908  ro: 0x7ff8411131e8
- instance size: 8  ivar start: 8  flags: 0x0
  property layouts : T@"MTLVertexBufferLayoutDescriptorArray",R,D
  property attributes : T@"MTLVertexAttributeDescriptorArray",R,D
  instance methods (3):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f3c84
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4f3c92
    - reset  : v16@0:8  imp=0x7ff80d4f3c8c
  class methods (3):
    - alloc  : @16@0:8  imp=0x7ff80d360ce3
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d360ced
    - vertexDescriptor  : @16@0:8  imp=0x7ff80d360cca

## MTLVertexDescriptorInternal : MTLVertexDescriptor

- address: 0x7ff843e10d50  ro: 0x7ff8411132c0
- instance size: 24  ivar start: 8  flags: 0x10
  ivar _vertexBufferArray : @"MTLVertexBufferLayoutDescriptorArrayInternal" @ 8 (size 8)
  ivar _attributeArray : @"MTLVertexAttributeDescriptorArrayInternal" @ 16 (size 8)
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ff80d366796
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d3611ec
    - description  : @16@0:8  imp=0x7ff80d4f432c
    - hash  : Q16@0:8  imp=0x7ff80d4f440c
    - init  : @16@0:8  imp=0x7ff80d360d5a
    - isEqual:  : c24@0:8@16  imp=0x7ff80d4f4539
    - layouts  : @16@0:8  imp=0x7ff80d360eb0
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4f3c9a
    - reset  : v16@0:8  imp=0x7ff80d4f4340
    - attributes  : @16@0:8  imp=0x7ff80d361011
    - newSerializedDescriptor  : @16@0:8  imp=0x7ff80d365075
    - validateWithVertexFunction:error:renderPipelineDescriptor:  : c40@0:8@16^@24@32  imp=0x7ff80d4f48bc
  class methods (1):
    - vertexDescriptor  : @16@0:8  imp=0x7ff80d4f43f3

## MTLVisibleFunctionTableDescriptor : NSObject

- address: 0x7ff843e151c0  ro: 0x7ff8411015e0
- instance size: 8  ivar start: 8  flags: 0x0
  property forceResourceIndex : Tc,D,N
  property resourceIndex : TQ,D,N
  property functionCount : TQ,D,N
  instance methods (2):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d484e69
    - reset  : v16@0:8  imp=0x7ff80d484e63
  class methods (3):
    - alloc  : @16@0:8  imp=0x7ff80d484dee
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d484df8
    - visibleFunctionTableDescriptor  : @16@0:8  imp=0x7ff80d484e71

## MTLVisibleFunctionTableDescriptorInternal : MTLVisibleFunctionTableDescriptor

- address: 0x7ff843e151e8  ro: 0x7ff841101698
- instance size: 32  ivar start: 8  flags: 0x10
  ivar _private : {MTLVisibleFunctionTableDescriptorPrivate="functionCount"Q"forceResourceIndex"c"resourceIndex"Q} @ 8 (size 24)
  instance methods (11):
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d484eff
    - description  : @16@0:8  imp=0x7ff80d4851f7
    - hash  : Q16@0:8  imp=0x7ff80d484fd2
    - isEqual:  : c24@0:8@16  imp=0x7ff80d485017
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d485080
    - functionCount  : Q16@0:8  imp=0x7ff80d484f69
    - resourceIndex  : Q16@0:8  imp=0x7ff80d484fae
    - setForceResourceIndex:  : v20@0:8c16  imp=0x7ff80d484f9d
    - setResourceIndex:  : v24@0:8Q16  imp=0x7ff80d484fc0
    - forceResourceIndex  : c16@0:8  imp=0x7ff80d484f8b
    - setFunctionCount:  : v24@0:8Q16  imp=0x7ff80d484f7a
  class methods (2):
    - alloc  : @16@0:8  imp=0x7ff80d484e8a
    - allocWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d484e94

## _MTLAccelerationStructureCommandEncoder : _MTLCommandEncoder

- address: 0x7ff843e14d88  ro: 0x7ff8410fdb30
- instance size: 120  ivar start: 120  flags: 0x0
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (34):
    - serializeAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d46ed00
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff80d46ee17
    - buildAccelerationStructure:descriptor:scratchBuffer:scratchBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80d46ebb0
    - copyAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff80d46ebef
    - copyAndCompactAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff80d46ec04
    - deserializeAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d46ed15
    - deserializeAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80d46ed2a
    - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80d46ecc1
    - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:withDescriptor:  : v56@0:8@16@24@32Q40@48  imp=0x7ff80d46eceb
    - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d46ecac
    - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:withDescriptor:  : v48@0:8@16@24Q32@40  imp=0x7ff80d46ecd6
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:  : v56@0:8@16@24@32@40Q48  imp=0x7ff80d46ec19
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:options:  : v64@0:8@16@24@32@40Q48Q56  imp=0x7ff80d46ec2e
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff80d46edd8
    - serializeInstanceAccelerationStructure:primitiveAccelerationStructures:toBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80d46ec97
    - serializePrimitiveAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d46ec82
    - updateFence:  : v24@0:8@16  imp=0x7ff80d46eded
    - useHeap:  : v24@0:8@16  imp=0x7ff80d46ee02
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff80d46ee2c
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff80d46ee41
    - waitForFence:  : v24@0:8@16  imp=0x7ff80d46ee56
    - writeAccelerationStructureSerializationData:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff80d46ed69
    - writeAccelerationStructureTraversalDepth:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff80d46ee6b
    - writeCompactedAccelerationStructureSize:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff80d46ebc5
    - writeCompactedAccelerationStructureSize:toBuffer:offset:sizeDataType:  : v48@0:8@16@24Q32Q40  imp=0x7ff80d46ebda
    - writeDeserializedAccelerationStructureSize:serializedOffset:toBuffer:sizeBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff80d46ec58
    - writeDeserializedPrimitiveAccelerationStructureSizes:serializedOffset:toBuffer:sizesBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff80d46ec6d
    - writeGenericBVHStructureOfAccelerationStructure:headerBuffer:headerBufferOffset:innerNodeBuffer:innerNodeBufferOffset:leafNodeBuffer:leafNodeBufferOffset:primitiveBuffer:primitiveBufferOffset:geometryBuffer:geometryOffset:instanceTransformBuffer:instanceTransformOffset:controlPointBuffer:controlPointBufferOffset:  : v136@0:8@16@24Q32@40Q48@56Q64@72Q80@88Q96@104Q112@120Q128  imp=0x7ff80d46edc3
    - writeGenericBVHStructureOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff80d46ed96
    - writeGenericBVHStructureSizesOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff80d46ed7e
    - writeGenericBVHStructureSizesOfAccelerationStructure:toBuffer:sizesBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d46edae
    - writeGeometryOfAccelerationStructure:toBuffer:geometryBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d46ed54
    - writeGeometrySizeOfAccelerationStructure:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d46ed3f
    - writeSerializedAccelerationStructureSize:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d46ec43

## _MTLAllocation : _MTLObjectWithLabel

- address: 0x7ff843e13960  ro: 0x7ff8410ee9e8
- instance size: 32  ivar start: 24  flags: 0x0
  ivar _allocationType : Q @ 24 (size 8)
  property allocatedSize : TQ,R,D
  instance methods (1):
    - initWithAllocationType:  : @24@0:8Q16  imp=0x7ff80d3f851c

## _MTLBinaryArchive : _MTLObjectWithLabel

- address: 0x7ff843e13280  ro: 0x7ff8410ec3d0
- instance size: 896  ivar start: 24  flags: 0x4
  ivar _device : @"<MTLDevice>" @ 24 (size 8)
  ivar _options : Q @ 32 (size 8)
  ivar _fileMapping : @"MTLLoadedFile" @ 40 (size 8)
  ivar _fileData : @"MTLLoadedFileContentsWrapper" @ 48 (size 8)
  ivar _internalArchiverId : I @ 56 (size 4)
  ivar _isLegacy : B @ 60 (size 1)
  ivar _alwaysReturnDriverReflection : B @ 61 (size 1)
  ivar _archiveIDInt : * @ 64 (size 8)
  ivar _reloadingAfterSerialization : B @ 72 (size 1)
  ivar _hasBuiltins : B @ 73 (size 1)
  ivar _queue : @"NSObject<OS_dispatch_queue>" @ 80 (size 8)
  ivar _serializeQueue : @"NSObject<OS_dispatch_queue>" @ 88 (size 8)
  ivar _executableFileIndex : {unordered_map<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>, CompareFunctionIdHash, CompareFunctionIdHash, std::allocator<std::pair<const MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>>>="__table_"{__hash_table<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, std::__unordered_map_hasher<MTLHashKey, std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, CompareFunctionIdHash, CompareFunctionIdHash>, std::__unordered_map_equal<MTLHashKey, std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, CompareFunctionIdHash, CompareFunctionIdHash>, std::allocator<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLHashKey, std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, CompareFunctionIdHash, CompareFunctionIdHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLHashKey, std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, CompareFunctionIdHash, CompareFunctionIdHash>>="__value_"f}}} @ 96 (size 40)
  ivar _reflectionsIndex : {unordered_map<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>, UnorderedContainerHash, UnorderedContainerHash, std::allocator<std::pair<const MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>>>="__table_"{__hash_table<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, UnorderedContainerHash, UnorderedContainerHash>, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, UnorderedContainerHash, UnorderedContainerHash>, std::allocator<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"f}}} @ 136 (size 40)
  ivar _airntBinaryList : {unordered_map<unsigned long long, std::vector<MTLHashKey>, std::hash<unsigned long long>, std::equal_to<unsigned long long>, std::allocator<std::pair<const unsigned long long, std::vector<MTLHashKey>>>>="__table_"{__hash_table<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, std::__unordered_map_hasher<unsigned long long, std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, std::hash<unsigned long long>, std::equal_to<unsigned long long>>, std::__unordered_map_equal<unsigned long long, std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, std::equal_to<unsigned long long>, std::hash<unsigned long long>>, std::allocator<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned long long, std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, std::hash<unsigned long long>, std::equal_to<unsigned long long>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned long long, std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, std::equal_to<unsigned long long>, std::hash<unsigned long long>>>="__value_"f}}} @ 176 (size 40)
  ivar _airntObjectList : {vector<MTLAirNTObject *, std::allocator<MTLAirNTObject *>>="__begin_"^^{MTLAirNTObject}"__end_"^^{MTLAirNTObject}"__end_cap_"{__compressed_pair<MTLAirNTObject **, std::allocator<MTLAirNTObject *>>="__value_"^^{MTLAirNTObject}}} @ 216 (size 24)
  ivar _airntFromDescriptorFunctionList : {vector<MTLAirNTObject *, std::allocator<MTLAirNTObject *>>="__begin_"^^{MTLAirNTObject}"__end_"^^{MTLAirNTObject}"__end_cap_"{__compressed_pair<MTLAirNTObject **, std::allocator<MTLAirNTObject *>>="__value_"^^{MTLAirNTObject}}} @ 240 (size 24)
  ivar _airntPipelineList : {vector<MTLPipelineNTObject *, std::allocator<MTLPipelineNTObject *>>="__begin_"^^{MTLPipelineNTObject}"__end_"^^{MTLPipelineNTObject}"__end_cap_"{__compressed_pair<MTLPipelineNTObject **, std::allocator<MTLPipelineNTObject *>>="__value_"^^{MTLPipelineNTObject}}} @ 264 (size 24)
  ivar _legacyPipelineFileIndex : {map<MTLUINT256_t, std::pair<unsigned int, unsigned long long>, CompareHash, std::allocator<std::pair<const MTLUINT256_t, std::pair<unsigned int, unsigned long long>>>>="__tree_"{__tree<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, std::__map_value_compare<MTLUINT256_t, std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, CompareHash>, std::allocator<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>>>="__begin_node_"^v"__pair1_"{__compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, void *>>>="__value_"{__tree_end_node<std::__tree_node_base<void *> *>="__left_"^v}}"__pair3_"{__compressed_pair<unsigned long, std::__map_value_compare<MTLUINT256_t, std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, CompareHash>>="__value_"Q}}} @ 288 (size 24)
  ivar _airntExtraBinaryEntries : {vector<functionIdExtended, std::allocator<functionIdExtended>>="__begin_"^{functionIdExtended}"__end_"^{functionIdExtended}"__end_cap_"{__compressed_pair<functionIdExtended *, std::allocator<functionIdExtended>>="__value_"^{functionIdExtended}}} @ 312 (size 24)
  ivar _airntOffsetToIndexMap : {unordered_map<unsigned long long, unsigned long long, std::hash<unsigned long long>, std::equal_to<unsigned long long>, std::allocator<std::pair<const unsigned long long, unsigned long long>>>="__table_"{__hash_table<std::__hash_value_type<unsigned long long, unsigned long long>, std::__unordered_map_hasher<unsigned long long, std::__hash_value_type<unsigned long long, unsigned long long>, std::hash<unsigned long long>, std::equal_to<unsigned long long>>, std::__unordered_map_equal<unsigned long long, std::__hash_value_type<unsigned long long, unsigned long long>, std::equal_to<unsigned long long>, std::hash<unsigned long long>>, std::allocator<std::__hash_value_type<unsigned long long, unsigned long long>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned long long, std::__hash_value_type<unsigned long long, unsigned long long>, std::hash<unsigned long long>, std::equal_to<unsigned long long>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned long long, std::__hash_value_type<unsigned long long, unsigned long long>, std::equal_to<unsigned long long>, std::hash<unsigned long long>>>="__value_"f}}} @ 336 (size 40)
  ivar _entries : @"NSMutableDictionary" @ 376 (size 8)
  ivar _asynEntries : @"NSMutableDictionary" @ 384 (size 8)
  ivar _absoluteOpenPath : @"NSString" @ 392 (size 8)
  ivar _libCache : {unordered_map<unsigned long long, id<MTLLibrarySPI>, std::hash<unsigned long long>, std::equal_to<unsigned long long>, std::allocator<std::pair<const unsigned long long, id<MTLLibrarySPI>>>>="__table_"{__hash_table<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, std::__unordered_map_hasher<unsigned long long, std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, std::hash<unsigned long long>, std::equal_to<unsigned long long>>, std::__unordered_map_equal<unsigned long long, std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, std::equal_to<unsigned long long>, std::hash<unsigned long long>>, std::allocator<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned long long, std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, std::hash<unsigned long long>, std::equal_to<unsigned long long>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned long long, std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, std::equal_to<unsigned long long>, std::hash<unsigned long long>>>="__value_"f}}} @ 400 (size 40)
  ivar _specializedLibraryCache : {unordered_map<MTLUINT256_t, id<MTLLibrarySPI>, UnorderedContainerHash, UnorderedContainerHash, std::allocator<std::pair<const MTLUINT256_t, id<MTLLibrarySPI>>>>="__table_"{__hash_table<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>, std::allocator<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"f}}} @ 440 (size 40)
  ivar _stitchedLibraryCache : {unordered_map<MTLUINT256_t, id<MTLLibrarySPI>, UnorderedContainerHash, UnorderedContainerHash, std::allocator<std::pair<const MTLUINT256_t, id<MTLLibrarySPI>>>>="__table_"{__hash_table<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>, std::allocator<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"f}}} @ 480 (size 40)
  ivar _extLibCache : {unordered_map<std::string, id<MTLLibrarySPI>, std::hash<std::string>, std::equal_to<std::string>, std::allocator<std::pair<const std::string, id<MTLLibrarySPI>>>>="__table_"{__hash_table<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, std::__unordered_map_hasher<std::string, std::__hash_value_type<std::string, id<MTLLibrarySPI>>, std::hash<std::string>, std::equal_to<std::string>>, std::__unordered_map_equal<std::string, std::__hash_value_type<std::string, id<MTLLibrarySPI>>, std::equal_to<std::string>, std::hash<std::string>>, std::allocator<std::__hash_value_type<std::string, id<MTLLibrarySPI>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<std::string, std::__hash_value_type<std::string, id<MTLLibrarySPI>>, std::hash<std::string>, std::equal_to<std::string>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<std::string, std::__hash_value_type<std::string, id<MTLLibrarySPI>>, std::equal_to<std::string>, std::hash<std::string>>>="__value_"f}}} @ 520 (size 40)
  ivar _specializedFunctionByHash : {unordered_map<MTLUINT256_t, MTLAirEntry *, UnorderedContainerHash, UnorderedContainerHash, std::allocator<std::pair<const MTLUINT256_t, MTLAirEntry *>>>="__table_"{__hash_table<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>, std::allocator<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"f}}} @ 560 (size 40)
  ivar _stitchedFunctionByHash : {unordered_map<MTLUINT256_t, MTLAirEntry *, UnorderedContainerHash, UnorderedContainerHash, std::allocator<std::pair<const MTLUINT256_t, MTLAirEntry *>>>="__table_"{__hash_table<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>, std::allocator<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"f}}} @ 600 (size 40)
  ivar _metalScript : @"NSObject<OS_dispatch_data>" @ 640 (size 8)
  ivar _gpuArchiverIDMap : {unordered_map<MTLHashKey, MTLOpaqueGPUArchiverUnitId *, CompareFunctionIdHash, CompareFunctionIdHash, std::allocator<std::pair<const MTLHashKey, MTLOpaqueGPUArchiverUnitId *>>>="__table_"{__hash_table<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, std::__unordered_map_hasher<MTLHashKey, std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, CompareFunctionIdHash, CompareFunctionIdHash>, std::__unordered_map_equal<MTLHashKey, std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, CompareFunctionIdHash, CompareFunctionIdHash>, std::allocator<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLHashKey, std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, CompareFunctionIdHash, CompareFunctionIdHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLHashKey, std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, CompareFunctionIdHash, CompareFunctionIdHash>>="__value_"f}}} @ 648 (size 40)
  ivar _pipelineCollection : {unique_ptr<MTLPipelineCollection, std::default_delete<MTLPipelineCollection>>="__ptr_"{__compressed_pair<MTLPipelineCollection *, std::default_delete<MTLPipelineCollection>>="__value_"^{MTLPipelineCollection}}} @ 688 (size 8)
  ivar _mtlScriptBuilder : {unique_ptr<MTLMetalScriptBuilder, std::default_delete<MTLMetalScriptBuilder>>="__ptr_"{__compressed_pair<MTLMetalScriptBuilder *, std::default_delete<MTLMetalScriptBuilder>>="__value_"^{MTLMetalScriptBuilder}}} @ 696 (size 8)
  ivar _uniqueBitcodeList : {shared_ptr<std::unordered_map<MTLUINT256_t, NSObject<OS_dispatch_data> *, UnorderedContainerHash, UnorderedContainerHash>>="__ptr_"^v"__cntrl_"^{__shared_weak_count}} @ 704 (size 16)
  ivar _collectArchives : B @ 720 (size 1)
  ivar _serializing : {atomic<bool>="__a_"{__cxx_atomic_impl<bool, std::__cxx_atomic_base_impl<bool>>="__a_value"AB}} @ 721 (size 1)
  ivar _legacySpecializedFunctions : {unordered_map<MTLUINT256_t, NSObject<OS_dispatch_data> *, UnorderedContainerHash, UnorderedContainerHash, std::allocator<std::pair<const MTLUINT256_t, NSObject<OS_dispatch_data> *>>>="__table_"{__hash_table<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, UnorderedContainerHash, UnorderedContainerHash>, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, UnorderedContainerHash, UnorderedContainerHash>, std::allocator<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"f}}} @ 728 (size 40)
  ivar _legacySpecializedFunctionArchiveFileIndex : {map<MTLUINT256_t, std::pair<unsigned int, unsigned long long>, CompareHash, std::allocator<std::pair<const MTLUINT256_t, std::pair<unsigned int, unsigned long long>>>>="__tree_"{__tree<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, std::__map_value_compare<MTLUINT256_t, std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, CompareHash>, std::allocator<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>>>="__begin_node_"^v"__pair1_"{__compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, void *>>>="__value_"{__tree_end_node<std::__tree_node_base<void *> *>="__left_"^v}}"__pair3_"{__compressed_pair<unsigned long, std::__map_value_compare<MTLUINT256_t, std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, CompareHash>>="__value_"Q}}} @ 768 (size 24)
  ivar _specializedFunctionArchiveOffset : Q @ 792 (size 8)
  ivar _specializedFunctionArchiveBytes : Q @ 800 (size 8)
  ivar _recompilationArchiveFileIndex : {map<MTLUINT256_t, std::pair<unsigned int, unsigned long long>, CompareHash, std::allocator<std::pair<const MTLUINT256_t, std::pair<unsigned int, unsigned long long>>>>="__tree_"{__tree<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, std::__map_value_compare<MTLUINT256_t, std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, CompareHash>, std::allocator<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>>>="__begin_node_"^v"__pair1_"{__compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, void *>>>="__value_"{__tree_end_node<std::__tree_node_base<void *> *>="__left_"^v}}"__pair3_"{__compressed_pair<unsigned long, std::__map_value_compare<MTLUINT256_t, std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, CompareHash>>="__value_"Q}}} @ 808 (size 24)
  ivar _recompilationArchiveOffset : Q @ 832 (size 8)
  ivar _recompilationArchiveBytes : Q @ 840 (size 8)
  ivar _variantMap : {unordered_map<MTLUINT256_t, MTLProgramObject *, UnorderedContainerHash, UnorderedContainerHash, std::allocator<std::pair<const MTLUINT256_t, MTLProgramObject *>>>="__table_"{__hash_table<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, UnorderedContainerHash, UnorderedContainerHash>, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, UnorderedContainerHash, UnorderedContainerHash>, std::allocator<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"f}}} @ 848 (size 40)
  ivar _newBinary : Q @ 888 (size 8)
  property recompilationTarget : Tc
  property options : TQ,R,V_options
  property keys : T@"NSArray",R
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R,V_device
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (104):
    - dealloc  : v16@0:8  imp=0x7ff80d3d891b
    - description  : @16@0:8  imp=0x7ff80d3d93ed
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d3e9d6b
    - keys  : @16@0:8  imp=0x7ff80d3e9a14
    - .cxx_construct  : @16@0:8  imp=0x7ff80d3e9f15
    - options  : Q16@0:8  imp=0x7ff80d3e9d5a
    - storeComputePipelineDescriptor:  : c24@0:8@16  imp=0x7ff80d3d9401
    - addLibraryWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80d3da94b
    - addComputePipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80d3da41f
    - addComputePipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d3da467
    - addFunctionWithDescriptor:library:error:  : c40@0:8@16@24^@32  imp=0x7ff80d3da73f
    - addMeshRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80d3da677
    - addMeshRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d3da6bf
    - addRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80d3da4e7
    - addRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d3da52f
    - addTileRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80d3da5af
    - addTileRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d3da5f7
    - archiveFunctionIds  : @16@0:8  imp=0x7ff80d3e332d
    - device  : @16@0:8  imp=0x7ff80d3e9d49
    - enumerateArchivesFromBackingFile:  : c24@0:8@?16  imp=0x7ff80d3e948d
    - enumerateArchivesFromPipelineCollection:  : c24@0:8@?16  imp=0x7ff80d3e94f4
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d3d918d
    - pipelineCollection  : ^v16@0:8  imp=0x7ff80d3e84a3
    - recompileToArchiveWithURL:error:  : c32@0:8@16^@24  imp=0x7ff80d3e680c
    - serializeToURL:error:  : c32@0:8@16^@24  imp=0x7ff80d3da9f6
    - serializeToURL:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d3df6f2
    - storeMeshRenderPipelineDescriptor:  : c24@0:8@16  imp=0x7ff80d3d9f0f
    - storeRenderPipelineDescriptor:  : c24@0:8@16  imp=0x7ff80d3d9648
    - storeTileRenderPipelineDescriptor:  : c24@0:8@16  imp=0x7ff80d3d9cc8
    - addArchiveEntryInternal:forKey:  : v32@0:8@16r^{?=[32C]}24  imp=0x7ff80d3ea186
    - materializeFromFileOffset:hash:  : @32@0:8Q16^{?=[32C]}24  imp=0x7ff80d3d8a22
    - addBinaryEntryImpl:forKey:  : v32@0:8@16@24  imp=0x7ff80d3ea0c6
    - addBinaryEntryInternal:forKey:  : v32@0:8@16@24  imp=0x7ff80d3ea5a1
    - addStitchedLibraryWithKey:descriptors:inputFunctions:library:  : v48@0:8r^{?=[32C]}16r^v24@32@40  imp=0x7ff80d3ebc6b
    - addStitchingInputsFunction:toEntry:  : v32@0:8@16@24  imp=0x7ff80d3eb3d6
    - airntSerializeToURL:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d3dd4d9
    - archiveSkipsAIRValidation  : B16@0:8  imp=0x7ff80d3d7187
    - clearLibCache  : v16@0:8  imp=0x7ff80d3d8574
    - deallocContainers  : v16@0:8  imp=0x7ff80d3d8655
    - enumerateArchivesFromBackingFileFromSlice:version:verifyKey:offset:bytes:enumerator:  : c64@0:8r^{MTLLoaderSliceIdentifier=ii}16Q24r^{?=[32C]}32Q40Q48@?56  imp=0x7ff80d3e90cd
    - enumerateSpecializedFunctionArchivesFromBackingFile:  : c24@0:8@?16  imp=0x7ff80d3e9404
    - findProgramObjectForFunction:  : ^v24@0:8r^{?=[32C]}16  imp=0x7ff80d3eaf75
    - flatBufferFromJSON:schema:schemaSize:  : @40@0:8@16r*24Q32  imp=0x7ff80d3dacd6
    - getArchiveIDWithError:  : @24@0:8^@16  imp=0x7ff80d3e9d37
    - getArchiveIDWithErrorInternal:  : @24@0:8^@16  imp=0x7ff80d3ea664
    - getBinaryDataForKey:reflectionType:  : @28@0:8@16c24  imp=0x7ff80d3eab97
    - getFunctionNameFromAirDescriptor:  : @24@0:8r^{stitchedAirDescriptor=@{?=[32C]}}16  imp=0x7ff80d3eb217
    - getLibraryDescriptorWithAirScrpt:  : @24@0:8r^{StitchingScript=[1C]}16  imp=0x7ff80d3e3c38
    - getLibraryInArchiveAtPos:atIndex:error:  : @36@0:8^v16I24^@28  imp=0x7ff80d3db033
    - getMetalScript  : @16@0:8  imp=0x7ff80d3e3be9
    - getScriptsWithAIRNTObject:  : c24@0:8^v16  imp=0x7ff80d3e84b4
    - getSpecializedFunctionArchivesToSerialize:  : c24@0:8^v16  imp=0x7ff80d3daa10
    - initMetalScriptWithArchive:  : v24@0:8@16  imp=0x7ff80d3e3bfa
    - initWithDevice:descriptor:error:  : @40@0:8@16@24^@32  imp=0x7ff80d3d522d
    - initWithOptions:device:url:error:  : @48@0:8Q16@24@32^@40  imp=0x7ff80d3d533c
    - legacySerializeToURL:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d3e6a3e
    - loadAirSliceAtOffset:sliceLength:  : B32@0:8Q16Q24  imp=0x7ff80d3d6e09
    - loadAirntBlocksForSlice:sliceOffset:skipAIRValidation:  : c36@0:8r^{MTLLoaderSliceIdentifier=ii}16Q24c32  imp=0x7ff80d3e8566
    - loadFileIndex:expectedSliceId:expectedVersion:sliceOffset:  : c48@0:8^v16r^{MTLLoaderSliceIdentifier=ii}24Q32Q40  imp=0x7ff80d3e8f34
    - loadFromURL:error:  : B32@0:8@16^@24  imp=0x7ff80d3d71cb
    - localStitchedFunctionLookupWithDescriptor:  : @24@0:8r^{stitchedAirDescriptor=@{?=[32C]}}16  imp=0x7ff80d3eb313
    - mapFileToMemoryWithPath:  : @24@0:8r*16  imp=0x7ff80d3dac84
    - mapFileToMemoryWithPath:fileSize:  : r*32@0:8r*16^Q24  imp=0x7ff80d3dab99
    - materializeAIRNTBlockForKey:reflectionType:  : @28@0:8@16c24  imp=0x7ff80d3e96f1
    - materializeAirNTAllForSlice:entryList:  : v40@0:8r^{MTLLoaderSliceIdentifier=ii}16{shared_ptr<std::vector<machOEntry>>=^v^{__shared_weak_count}}24  imp=0x7ff80d3dcc9b
    - materializeAirNTFromOnlineForSlice:entryList:  : v40@0:8r^{MTLLoaderSliceIdentifier=ii}16{shared_ptr<std::vector<machOEntry>>=^v^{__shared_weak_count}}24  imp=0x7ff80d3db75f
    - materializeAirNTSpecializedFunctions:  : v32@0:8{shared_ptr<std::vector<machOEntry>>=^v^{__shared_weak_count}}16  imp=0x7ff80d3dc8ce
    - materializeAirNTStitchedFunctions:  : v32@0:8{shared_ptr<std::vector<machOEntry>>=^v^{__shared_weak_count}}16  imp=0x7ff80d3dc5bb
    - materializeAirScript:  : @24@0:8^v16  imp=0x7ff80d3daed6
    - materializeAll  : v16@0:8  imp=0x7ff80d3d8f45
    - materializeAllAIRNTLegacy  : v16@0:8  imp=0x7ff80d3d8df6
    - materializeBitCode:atIndex:  : @28@0:8^v16I24  imp=0x7ff80d3db5e7
    - materializeEntryForKey:fileIndex:containsEntry:addEntry:  : @48@0:8r^{?=[32C]}16^v24@?32@?40  imp=0x7ff80d3e9571
    - materializeFromHash:fileIndex:  : @32@0:8^{?=[32C]}16^v24  imp=0x7ff80d3d910e
    - materializeLinkedBitcodes:hashList:  : v32@0:8^v16^v24  imp=0x7ff80d3dca97
    - materializeReflectionBlock:  : @24@0:8^v16  imp=0x7ff80d3db66e
    - newArchiveDataForKeyInternal:  : @24@0:8r^{?=[32C]}16  imp=0x7ff80d3ea2f8
    - newArchiverIdWithBinaryKey:entry:srcArchiverId:functionType:  : @48@0:8@16@24@32Q40  imp=0x7ff80d3ec0e3
    - newComputePipelineDescriptorWithScript:obj:destinationArchive:error:  : @48@0:8r^{PipelineScript=[1C]}16^v24@32^@40  imp=0x7ff80d3e0032
    - newFunctionDescriptorWithAirScript:  : @24@0:8r^{ConstantsSpecializationScript=[1C]}16  imp=0x7ff80d3e3466
    - newMeshRenderPipelineDescriptorWithScript:obj:destinationArchive:error:  : @48@0:8r^{PipelineScript=[1C]}16^v24@32^@40  imp=0x7ff80d3e1fd5
    - newRecompiledFunctionWithAIRNTObject:destinationArchive:error:  : @40@0:8^v16@24^@32  imp=0x7ff80d3e3bcf
    - newRecompiledFunctionWithAIRNTObject:index:destinationArchive:error:  : @48@0:8^v16Q24@32^@40  imp=0x7ff80d3e3988
    - newRenderPipelineDescriptorWithScript:obj:destinationArchive:error:  : @48@0:8r^{PipelineScript=[1C]}16^v24@32^@40  imp=0x7ff80d3e0775
    - newSpecializedFunctionWithHash:libraryPath:  : @32@0:8^{?=[32C]}16@24  imp=0x7ff80d3ebf2e
    - newStitchedLibraryWithKey:descriptors:  : @32@0:8r^{?=[32C]}16r^v24  imp=0x7ff80d3eb898
    - newTileRenderPipelineDescriptorWithScript:obj:destinationArchive:error:  : @48@0:8r^{PipelineScript=[1C]}16^v24@32^@40  imp=0x7ff80d3e1baf
    - preloadLibrariesInAirntObject:error:  : v32@0:8^v16^@24  imp=0x7ff80d3db57a
    - programObjectForFunction:  : ^v24@0:8r^{?=[32C]}16  imp=0x7ff80d3eb080
    - recompilationTarget  : c16@0:8  imp=0x7ff80d3eaf38
    - recompileFunction:inLibrary:toArchive:toBinary:error:  : @52@0:8@16@24@32c40^@44  imp=0x7ff80d3e560b
    - recompilePipelinesToArchive:error:  : c32@0:8@16^@24  imp=0x7ff80d3e6197
    - recompileStatelessToArchive:error:  : c32@0:8@16^@24  imp=0x7ff80d3e5e1a
    - recompileToArchive:error:  : c32@0:8@16^@24  imp=0x7ff80d3e68cc
    - reflectionHashWithFunctionId:binaryPos:  : {?=[32C]}32@0:8r^v16Q24  imp=0x7ff80d3e9673
    - remoteInsertionBegin  : c16@0:8  imp=0x7ff80d3ece14
    - remoteInsertionEnd  : v16@0:8  imp=0x7ff80d3ece45
    - removeComputePipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80d3da9ee
    - requiresLegacyReflection  : c16@0:8  imp=0x7ff80d3ece03
    - setMTLLinkedFunctions:LFS:obj:destinationArchive:error:  : v56@0:8@16r^{LinkedFunctions=[1C]}24^v32@40^@48  imp=0x7ff80d3df71d
    - setRecompilationTarget:  : v20@0:8c16  imp=0x7ff80d3eaf4f
    - supportsAIRNT  : c16@0:8  imp=0x7ff80d3ecdef
    - updatePipelineWithPipelineArchiverId:key:functionType:  : v40@0:8@16@24Q32  imp=0x7ff80d3ec9f8
    - updateReflectionForEntry:binaryKey:requiredReflection:  : B36@0:8@16@24c32  imp=0x7ff80d3ea95c
  class methods (6):
    - archiveTypeAtURL:device:error:  : I40@0:8@16@24^@32  imp=0x7ff80d3d6aee
    - archiveVersionCompatible:isMatchingSlice:device:  : I48@0:8{MachOToolsVersion=IIIII}16c36@40  imp=0x7ff80d3d695b
    - descriptorDataForArchive:  : @24@0:8@16  imp=0x7ff80d3e9b5f
    - deserializeBinaryArchiveDescriptorMachO:fileData:  : B32@0:8^{DeserializedBinaryArchiveLayout=ccQQcQQQQcQQc{MTLLoaderSliceIdentifier=ii}@}16@24  imp=0x7ff80d3d668b
    - deserializeBinaryArchiveHeader:fileData:device:  : B40@0:8^{DeserializedBinaryArchiveLayout=ccQQcQQQQcQQc{MTLLoaderSliceIdentifier=ii}@}16@24@32  imp=0x7ff80d3d5889
    - sliceIDForSpecializedFunctionsForLLVMVersion:  : {MTLLoaderSliceIdentifier=ii}20@0:8i16  imp=0x7ff80d3ecdbc

## _MTLCommandBuffer : _MTLObjectWithLabel

- address: 0x7ff843e11930  ro: 0x7ff841112ad0
- instance size: 672  ivar start: 24  flags: 0x0
  ivar _currentCommandEncoder : @"<MTLCommandEncoder>" @ 24 (size 8)
  ivar _queue : @"_MTLCommandQueue<MTLCommandQueue>" @ 32 (size 8)
  ivar _scheduledDispatchList : ^{MTLDispatch=^{MTLDispatch}@?} @ 40 (size 8)
  ivar _scheduledDispatchListTail : ^{MTLDispatch=^{MTLDispatch}@?} @ 48 (size 8)
  ivar _completedDispatchList : ^{MTLDispatch=^{MTLDispatch}@?} @ 56 (size 8)
  ivar _completedDispatchListTail : ^{MTLDispatch=^{MTLDispatch}@?} @ 64 (size 8)
  ivar _syncDispatchList : ^{MTLSyncDispatch=^{MTLSyncDispatch}@?} @ 72 (size 8)
  ivar _syncDispatchListTail : ^{MTLSyncDispatch=^{MTLSyncDispatch}@?} @ 80 (size 8)
  ivar _mutex : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 88 (size 64)
  ivar _completedCond : {_opaque_pthread_cond_t="__sig"q"__opaque"[40c]} @ 152 (size 48)
  ivar _scheduledCond : {_opaque_pthread_cond_t="__sig"q"__opaque"[40c]} @ 200 (size 48)
  ivar _creationTime : Q @ 248 (size 8)
  ivar _enqueueTime : Q @ 256 (size 8)
  ivar _commitTime : Q @ 264 (size 8)
  ivar _submitToKernelTime : Q @ 272 (size 8)
  ivar _submitToHardwareTime : Q @ 280 (size 8)
  ivar _completionInterruptTime : Q @ 288 (size 8)
  ivar _completionHandlerEnqueueTime : Q @ 296 (size 8)
  ivar _completionHandlerExecutionTime : Q @ 304 (size 8)
  ivar _status : Q @ 312 (size 8)
  ivar _error : @"NSError" @ 320 (size 8)
  ivar _skipRender : B @ 328 (size 1)
  ivar _profilingEnabled : B @ 329 (size 1)
  ivar _scheduledCallbacksDone : B @ 330 (size 1)
  ivar _completedCallbacksDone : B @ 331 (size 1)
  ivar _strongObjectReferences : c @ 332 (size 1)
  ivar _profilingResults : @"NSDictionary" @ 336 (size 8)
  ivar _retainedReferences : c @ 344 (size 1)
  ivar _synchronousDebugMode : c @ 345 (size 1)
  ivar _userDictionary : @"NSMutableDictionary" @ 352 (size 8)
  ivar _kernelStartTime : Q @ 360 (size 8)
  ivar _kernelEndTime : Q @ 368 (size 8)
  ivar _gpuStartTime : Q @ 376 (size 8)
  ivar _gpuEndTime : Q @ 384 (size 8)
  ivar _numEncoders : Q @ 392 (size 8)
  ivar _numThisCommandBuffer : Q @ 400 (size 8)
  ivar _listIndex : Q @ 408 (size 8)
  ivar _numRequestedCounters : Q @ 416 (size 8)
  ivar _numInternalSampleCounters : Q @ 424 (size 8)
  ivar _statCommandBuffer : @"_MTLCommandBuffer<MTLCommandBuffer>" @ 432 (size 8)
  ivar _sampleLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 440 (size 4)
  ivar _ownedByParallelEncoder : c @ 444 (size 1)
  ivar _wakeOnCommit : c @ 445 (size 1)
  ivar _retainedObjects : @"NSMutableArray" @ 448 (size 8)
  ivar _needsCommandBufferSemaphoreSignal : c @ 456 (size 1)
  ivar _globalTraceObjectID : Q @ 464 (size 8)
  ivar _privateData : @"<MTLBuffer>" @ 472 (size 8)
  ivar _privateDataOffset : Q @ 480 (size 8)
  ivar _privateLoggingBuffer : @"<MTLBuffer>" @ 488 (size 8)
  ivar _logState : @"<MTLLogState>" @ 496 (size 8)
  ivar _labelTraceID : Q @ 504 (size 8)
  ivar _StatEnabled : c @ 512 (size 1)
  ivar _perfSampleHandlerBlock : @? @ 520 (size 8)
  ivar _StatOptions : Q @ 528 (size 8)
  ivar _StatLocations : Q @ 536 (size 8)
  ivar _samplesPerStorageBlock : Q @ 544 (size 8)
  ivar _totalNumStatSamples : Q @ 552 (size 8)
  ivar _sampleStorage : @"NSMutableArray" @ 560 (size 8)
  ivar _samples : ^{MTLStatSampleRec=^vQ[0Q]} @ 568 (size 8)
  ivar _currentSample : ^{MTLStatSampleRec=^vQ[0Q]} @ 576 (size 8)
  ivar _internalCounterSampleSize : Q @ 584 (size 8)
  ivar _hasPresent : B @ 592 (size 1)
  ivar _progressBuffer : @"<MTLBuffer>" @ 600 (size 8)
  ivar _progressOffset : I @ 608 (size 4)
  ivar _creatingProgressEncoder : B @ 612 (size 1)
  ivar _needsFrameworkAssistedErrorTracking : B @ 613 (size 1)
  ivar _encoderInfos : @"NSMutableArray" @ 616 (size 8)
  ivar _sharedIndirectionTable : c @ 624 (size 1)
  ivar _deadlineProfile : @"<MTLDeadlineProfile>" @ 632 (size 8)
  ivar _logs : @"NSArray" @ 640 (size 8)
  ivar _numPresentWaits : Q @ 648 (size 8)
  ivar _requiresBindingLogState : B @ 656 (size 1)
  ivar _didComplete : c @ 657 (size 1)
  ivar _errorOptions : Q @ 664 (size 8)
  property retainedReferences : Tc,R,V_retainedReferences
  property synchronousDebugMode : Tc,R,V_synchronousDebugMode
  property commandQueue : T@"<MTLCommandQueue>",R,V_queue
  property status : TQ,R,V_status
  property label : T@"NSString",C,D
  property error : T@"NSError",R
  property profilingEnabled : Tc,GisProfilingEnabled
  property profilingResults : T@"NSDictionary",R
  property globalTraceObjectID : TQ,R,V_globalTraceObjectID
  property privateData : T@"<MTLBuffer>",N,V_privateData
  property privateDataOffset : TQ,N,V_privateDataOffset
  property privateLoggingBuffer : T@"<MTLBuffer>",N,V_privateLoggingBuffer
  property logs : T@"NSArray",&,N
  property kernelStartTime : Td,R,N
  property kernelEndTime : Td,R,N
  property GPUStartTime : Td,R,N
  property GPUEndTime : Td,R,N
  property userDictionary : T@"NSMutableDictionary",R,N
  property StatEnabled : Tc,N,GisStatEnabled,V_StatEnabled
  property numThisCommandBuffer : TQ,N,V_numThisCommandBuffer
  property numEncoders : TQ,N,V_numEncoders
  property listIndex : TQ,R,N,GgetListIndex,V_listIndex
  property StatOptions : TQ,N,GgetStatOptions,V_StatOptions
  property StatLocations : TQ,N,GgetStatLocations,V_StatLocations
  property statCommandBuffer : T@"_MTLCommandBuffer<MTLCommandBuffer>",N,V_statCommandBuffer
  property internalCounterSampleSize : TQ,N,V_internalCounterSampleSize
  property ownedByParallelEncoder : Tc,N,V_ownedByParallelEncoder
  property sharedIndirectionTable : Tc,N,V_sharedIndirectionTable
  property deadlineProfile : T@"<MTLDeadlineProfile>",R,&,V_deadlineProfile
  property errorOptions : TQ,N,V_errorOptions
  instance methods (109):
    - dealloc  : v16@0:8  imp=0x7ff80d3694bb
    - description  : @16@0:8  imp=0x7ff80d4f1e34
    - error  : @16@0:8  imp=0x7ff80d36d803
    - GPUStartTime  : d16@0:8  imp=0x7ff80d36d84e
    - addSynchronizationNotification:  : v24@0:8@?16  imp=0x7ff80d4f3070
    - enqueue  : v16@0:8  imp=0x7ff80d35e8ab
    - kernelStartTime  : d16@0:8  imp=0x7ff80d4f2fd2
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff80d4f302c
    - setPrivateData:  : v24@0:8@16  imp=0x7ff80d4f35c4
    - setStatOptions:  : v24@0:8Q16  imp=0x7ff80d4f366d
    - useInternalResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80d4f3493
    - GPUEndTime  : d16@0:8  imp=0x7ff80d36d821
    - deadlineProfile  : @16@0:8  imp=0x7ff80d4f3748
    - setStatEnabled:  : v20@0:8c16  imp=0x7ff80d4f3619
    - accelerationStructureCommandEncoder  : @16@0:8  imp=0x7ff80d4f322d
    - accelerationStructureCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4f32b0
    - addCompletedHandler:  : v24@0:8@?16  imp=0x7ff80d367b34
    - addScheduledHandler:  : v24@0:8@?16  imp=0x7ff80d367a90
    - blitCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4f31f5
    - commandQueue  : @16@0:8  imp=0x7ff80d4f3591
    - commit  : v16@0:8  imp=0x7ff80d367d4c
    - commitAndHold  : v16@0:8  imp=0x7ff80d4f1e48
    - commitAndWaitUntilSubmitted  : c16@0:8  imp=0x7ff80d36f5bc
    - commitAndWaitUntilSubmittedWithDeadline:  : c24@0:8Q16  imp=0x7ff80d4f3381
    - commitWithDeadline:  : v24@0:8Q16  imp=0x7ff80d4f336c
    - computeCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4f31c1
    - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ff80d4f31af
    - configWithCommandBufferDescriptor:  : v24@0:8@16  imp=0x7ff80d4f34a5
    - debugBufferContentsWithLength:  : ^v24@0:8^Q16  imp=0x7ff80d4f3219
    - encodeConditionalAbortEvent:  : v24@0:8@16  imp=0x7ff80d4f342d
    - encodeDashboardFinalizeForResourceGroup:dashboard:value:forIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff80d4f1bf7
    - encodeDashboardFinalizeForResourceGroup:dashboard:values:indices:count:  : v56@0:8@16Q24r^Q32r^Q40Q48  imp=0x7ff80d4f1c1b
    - encodeDashboardTagForResourceGroup:  : v24@0:8@16  imp=0x7ff80d4f1bd3
    - encodeSignalEvent:value:agentMask:  : v40@0:8@16Q24Q32  imp=0x7ff80d4f341b
    - errorOptions  : Q16@0:8  imp=0x7ff80d4f375e
    - executeSynchronizationNotifications:  : v20@0:8i16  imp=0x7ff80d367770
    - executeSynchronizationNotifications:scope:resources:count:  : v44@0:8i16Q20r^@28Q36  imp=0x7ff80d4f316e
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4f1c3f
    - getListIndex  : Q16@0:8  imp=0x7ff80d4f3629
    - getStatLocations  : Q16@0:8  imp=0x7ff80d4f367e
    - getStatOptions  : Q16@0:8  imp=0x7ff80d4f365c
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d4f35a2
    - isCommitted  : c16@0:8  imp=0x7ff80d368432
    - isProfilingEnabled  : c16@0:8  imp=0x7ff80d367c87
    - isStatEnabled  : c16@0:8  imp=0x7ff80d35f8e3
    - kernelEndTime  : d16@0:8  imp=0x7ff80d4f2fff
    - logs  : @16@0:8  imp=0x7ff80d4f33c5
    - popDebugGroup  : v16@0:8  imp=0x7ff80d4f306a
    - presentDrawable:  : v24@0:8@16  imp=0x7ff80d4f21ff
    - presentDrawable:afterMinimumDuration:  : v32@0:8@16d24  imp=0x7ff80d4f26f1
    - presentDrawable:atTime:  : v32@0:8@16d24  imp=0x7ff80d4f2482
    - presentDrawable:options:  : v32@0:8@16@24  imp=0x7ff80d4f1fcb
    - privateData  : @16@0:8  imp=0x7ff80d4f35b3
    - privateDataOffset  : Q16@0:8  imp=0x7ff80d4f35d5
    - privateLoggingBuffer  : @16@0:8  imp=0x7ff80d4f35f7
    - profilingResults  : @16@0:8  imp=0x7ff80d4f2c27
    - resourceStateCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4f3207
    - retainedReferences  : c16@0:8  imp=0x7ff80d4f356f
    - setLogs:  : v24@0:8@16  imp=0x7ff80d4f33e2
    - setPrivateDataOffset:  : v24@0:8Q16  imp=0x7ff80d4f35e6
    - setPrivateLoggingBuffer:  : v24@0:8@16  imp=0x7ff80d4f3608
    - setProfilingEnabled:  : v20@0:8c16  imp=0x7ff80d4f2c14
    - setResponsibleTaskIDs:count:  : v28@0:8r^I16I24  imp=0x7ff80d4f3442
    - setSharedIndirectionTable:  : v20@0:8c16  imp=0x7ff80d4f3738
    - setStatLocations:  : v24@0:8Q16  imp=0x7ff80d4f368f
    - sharedIndirectionTable  : c16@0:8  imp=0x7ff80d4f3727
    - skipRender  : c16@0:8  imp=0x7ff80d4f2c03
    - status  : Q16@0:8  imp=0x7ff80d36d714
    - useInternalResidencySet:  : v24@0:8@16  imp=0x7ff80d4f3481
    - useResidencySet:  : v24@0:8@16  imp=0x7ff80d4f3457
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80d4f346c
    - userDictionary  : @16@0:8  imp=0x7ff80d4f2960
    - waitUntilCompleted  : v16@0:8  imp=0x7ff80d36d78c
    - waitUntilScheduled  : v16@0:8  imp=0x7ff80d367fd7
    - setNumEncoders:  : v24@0:8Q16  imp=0x7ff80d4f36f5
    - _addRetainedObject:  : v24@0:8@16  imp=0x7ff80d4f2b96
    - bindLogState  : v16@0:8  imp=0x7ff80d4f3544
    - commitAndReset  : v16@0:8  imp=0x7ff80d4f1e65
    - didCompleteWithStartTime:endTime:error:  : v40@0:8Q16Q24@32  imp=0x7ff80d368d1d
    - didSchedule:error:  : v32@0:8Q16@24  imp=0x7ff80d368a60
    - didScheduleWithStartTime:endTime:error:  : v40@0:8Q16Q24@32  imp=0x7ff80d3688be
    - getAndIncrementNumEncoders  : Q16@0:8  imp=0x7ff80d4f2fb9
    - getDriverEncoderInfoData:  : v24@0:8@16  imp=0x7ff80d4f1bb8
    - initProgressTracking  : v16@0:8  imp=0x7ff80d4f185b
    - initWithQueue:retainedReferences:  : @28@0:8@16c24  imp=0x7ff80d4f1bbe
    - initWithQueue:retainedReferences:synchronousDebugMode:  : @32@0:8@16c24c28  imp=0x7ff80d35dea9
    - internalCounterSampleSize  : Q16@0:8  imp=0x7ff80d4f36a0
    - kernelSubmitTime  : v16@0:8  imp=0x7ff80d4f2be3
    - newSample  : ^{MTLStatSampleRec=^vQ[0Q]}16@0:8  imp=0x7ff80d4f2e5e
    - numEncoders  : Q16@0:8  imp=0x7ff80d4f36e4
    - numThisCommandBuffer  : Q16@0:8  imp=0x7ff80d4f36c2
    - ownedByParallelEncoder  : c16@0:8  imp=0x7ff80d4f3706
    - postProcessCommandbuffer  : v16@0:8  imp=0x7ff80d4f2f8e
    - postProcessSamples:toUserDst:numSamples:  : v40@0:8^{MTLStatSampleRec=^vQ[0Q]}16^Q24Q32  imp=0x7ff80d4f2f94
    - processEncoderInfos  : v16@0:8  imp=0x7ff80d4f1a73
    - progressTrackingBlitCommandEncoder  : @16@0:8  imp=0x7ff80d4f19c0
    - progressTrackingComputeCommandEncoder  : @16@0:8  imp=0x7ff80d4f1a46
    - progressTrackingRenderCommandEncoder  : @16@0:8  imp=0x7ff80d4f19ed
    - runPerfCounterCallbackWithBlock:  : v24@0:8@?16  imp=0x7ff80d4f298f
    - setCommitted:  : v20@0:8c16  imp=0x7ff80d367fa4
    - setCurrentCommandEncoder:  : v24@0:8@16  imp=0x7ff80d35f8d2
    - setErrorOptions:  : v24@0:8Q16  imp=0x7ff80d4f376f
    - setInternalCounterSampleSize:  : v24@0:8Q16  imp=0x7ff80d4f36b1
    - setNumThisCommandBuffer:  : v24@0:8Q16  imp=0x7ff80d4f36d3
    - setOwnedByParallelEncoder:  : v20@0:8c16  imp=0x7ff80d4f3717
    - setStatCommandBuffer:  : v24@0:8@16  imp=0x7ff80d4f364b
    - signalCommandBufferAvailable  : v16@0:8  imp=0x7ff80d4f3336
    - statCommandBuffer  : @16@0:8  imp=0x7ff80d4f363a
    - synchronousDebugMode  : c16@0:8  imp=0x7ff80d4f3580
  class methods (1):
    - initialize  : v16@0:8  imp=0x7ff80d35dd12

## _MTLCommandBufferDescriptor : MTLCommandBufferDescriptor

- address: 0x7ff843e165e8  ro: 0x7ff841111e58
- instance size: 48  ivar start: 16  flags: 0x0
  ivar _retainedReferences : c @ 16 (size 1)
  ivar _captureProgramAddressTable : c @ 17 (size 1)
  ivar _cloneIntersectionFunctionTablesPerDispatch : c @ 18 (size 1)
  ivar _disableFineGrainedComputePreemption : c @ 19 (size 1)
  ivar _errorOptions : Q @ 24 (size 8)
  ivar _logState : @"<MTLLogState>" @ 32 (size 8)
  ivar _deadlineProfile : @"<MTLDeadlineProfile>" @ 40 (size 8)
  property captureProgramAddressTable : Tc,N,V_captureProgramAddressTable
  property cloneIntersectionFunctionTablesPerDispatch : Tc,N,V_cloneIntersectionFunctionTablesPerDispatch
  property deadlineProfile : T@"<MTLDeadlineProfile>",N,V_deadlineProfile
  property disableFineGrainedComputePreemption : Tc,N,V_disableFineGrainedComputePreemption
  instance methods (17):
    - dealloc  : v16@0:8  imp=0x7ff80d4f172f
    - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d4f1634
    - init  : @16@0:8  imp=0x7ff80d4f15b4
    - deadlineProfile  : @16@0:8  imp=0x7ff80d4f17f6
    - errorOptions  : Q16@0:8  imp=0x7ff80d4f17d4
    - retainedReferences  : c16@0:8  imp=0x7ff80d4f17b3
    - setDeadlineProfile:  : v24@0:8@16  imp=0x7ff80d4f1807
    - setRetainedReferences:  : v20@0:8c16  imp=0x7ff80d4f17c4
    - captureProgramAddressTable  : c16@0:8  imp=0x7ff80d4f1771
    - cloneIntersectionFunctionTablesPerDispatch  : c16@0:8  imp=0x7ff80d4f1792
    - disableFineGrainedComputePreemption  : c16@0:8  imp=0x7ff80d4f1818
    - logState  : @16@0:8  imp=0x7ff80d4f1839
    - setCaptureProgramAddressTable:  : v20@0:8c16  imp=0x7ff80d4f1782
    - setCloneIntersectionFunctionTablesPerDispatch:  : v20@0:8c16  imp=0x7ff80d4f17a3
    - setDisableFineGrainedComputePreemption:  : v20@0:8c16  imp=0x7ff80d4f1829
    - setErrorOptions:  : v24@0:8Q16  imp=0x7ff80d4f17e5
    - setLogState:  : v24@0:8@16  imp=0x7ff80d4f184a

## _MTLCommandBufferEncoderInfo : NSObject

- address: 0x7ff843e16570  ro: 0x7ff841111b68
- instance size: 48  ivar start: 8  flags: 0x0
  ivar _uniqueID : Q @ 8 (size 8)
  ivar _globalTraceObjectID : Q @ 16 (size 8)
  ivar _label : @"NSString" @ 24 (size 8)
  ivar _debugSignposts : @"NSArray" @ 32 (size 8)
  ivar _errorState : q @ 40 (size 8)
  property uniqueID : TQ,N,V_uniqueID
  property globalTraceObjectID : TQ,N,V_globalTraceObjectID
  property label : T@"NSString",&,N,V_label
  property debugSignposts : T@"NSArray",&,N,V_debugSignposts
  property errorState : Tq,N,V_errorState
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ff80d4f1466
    - description  : @16@0:8  imp=0x7ff80d4f13d3
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d4f14c4
    - label  : @16@0:8  imp=0x7ff80d4f14d8
    - setLabel:  : v24@0:8@16  imp=0x7ff80d4f14e2
    - setUniqueID:  : v24@0:8Q16  imp=0x7ff80d4f14ba
    - uniqueID  : Q16@0:8  imp=0x7ff80d4f14b0
    - debugSignposts  : @16@0:8  imp=0x7ff80d4f14f1
    - errorState  : q16@0:8  imp=0x7ff80d4f150a
    - setDebugSignposts:  : v24@0:8@16  imp=0x7ff80d4f14fb
    - setErrorState:  : v24@0:8q16  imp=0x7ff80d4f1514
    - setGlobalTraceObjectID:  : v24@0:8Q16  imp=0x7ff80d4f14ce

## _MTLCommandEncoder : _MTLObjectWithLabel

- address: 0x7ff843e11958  ro: 0x7ff841106610
- instance size: 120  ivar start: 24  flags: 0x0
  ivar _device : @"<MTLDevice>" @ 24 (size 8)
  ivar _commandBuffer : @"_MTLCommandBuffer<MTLCommandBuffer>" @ 32 (size 8)
  ivar _numThisEncoder : Q @ 40 (size 8)
  ivar _StatEnabled : c @ 48 (size 1)
  ivar _numCommands : Q @ 56 (size 8)
  ivar _StatOptions : Q @ 64 (size 8)
  ivar _StatLocations : Q @ 72 (size 8)
  ivar _globalTraceObjectID : Q @ 80 (size 8)
  ivar _labelTraceID : Q @ 88 (size 8)
  ivar _progressFence : @"<MTLFence>" @ 96 (size 8)
  ivar _needsFrameworkAssistedErrorTracking : B @ 104 (size 1)
  ivar _isProgressTrackingEncoder : B @ 105 (size 1)
  ivar _debugSignposts : @"NSMutableArray" @ 112 (size 8)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C,D
  property globalTraceObjectID : TQ,R,N,V_globalTraceObjectID
  property numThisCommand : TQ,R,N,V_numCommands
  property type : TQ,R,N,GgetType
  property numThisEncoder : TQ,N,V_numThisEncoder
  property dispatchType : TQ,R,D
  instance methods (76):
    - dealloc  : v16@0:8  imp=0x7ff80d3677b0
    - description  : @16@0:8  imp=0x7ff80d4ca28c
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff80d36ecc4
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d4ca86b
    - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d4ca9d0
    - setThreadgroupDistributionMode:  : v24@0:8q16  imp=0x7ff80d4cab56
    - commandBuffer  : @16@0:8  imp=0x7ff80d4ca2b1
    - device  : @16@0:8  imp=0x7ff80d4ca2a0
    - dispatchType  : Q16@0:8  imp=0x7ff80d4ca55d
    - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff80d4caa0f
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ff80d4caa33
    - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff80d4caa21
    - endEncoding  : v16@0:8  imp=0x7ff80d367321
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff80d4ca3ae
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4ca121
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d4cac34
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ff80d4ca3d2
    - invalidateCompressedTexture:  : v24@0:8@16  imp=0x7ff80d4cab17
    - invalidateCompressedTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff80d4cab2c
    - numThisCommand  : Q16@0:8  imp=0x7ff80d4cac67
    - popDebugGroup  : v16@0:8  imp=0x7ff80d36ed9c
    - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d4ca565
    - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff80d4cab62
    - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff80d4cab8c
    - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ff80d4cab77
    - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ff80d4caba1
    - setFragmentAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d4ca6de
    - setMeshAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d4cab02
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d4ca952
    - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d4ca967
    - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80d4ca97c
    - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff80d4ca93d
    - setMeshIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d4caad8
    - setMeshIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d4caaed
    - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d4ca9bb
    - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff80d4ca9e5
    - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff80d4ca9fa
    - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d4ca991
    - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d4ca9a6
    - setMeshVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d4caa6f
    - setMeshVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d4caa84
    - setObjectAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d4caac3
    - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d4ca880
    - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80d4ca895
    - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff80d4ca856
    - setObjectIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d4caa99
    - setObjectIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d4caaae
    - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d4ca8d4
    - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff80d4ca8fe
    - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff80d4ca913
    - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d4ca8e9
    - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d4ca8aa
    - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d4ca8bf
    - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d4ca928
    - setObjectVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d4caa45
    - setObjectVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d4caa5a
    - setThreadgroupDistributionModeWithClusterGroupIndex:  : v20@0:8I16  imp=0x7ff80d4cab5c
    - setThreadgroupPackingDisabled:  : v20@0:8c16  imp=0x7ff80d4cab41
    - setTileAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d4ca79a
    - setVertexAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d4ca622
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff80d4cabb6
    - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff80d4cabe0
    - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ff80d4cabcb
    - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ff80d4cabf5
    - useResidencySet:  : v24@0:8@16  imp=0x7ff80d4cac0a
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80d4cac1f
    - getType  : Q16@0:8  imp=0x7ff80d4ca506
    - getDriverUniqueID  : Q16@0:8  imp=0x7ff80d4ca2c2
    - incNumCommands  : v16@0:8  imp=0x7ff80d4ca4f5
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ff80d35f3db
    - memoryBarrierNotificationWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ff80d4ca536
    - memoryBarrierNotificationWithScope:  : v24@0:8Q16  imp=0x7ff80d4ca50e
    - newSample  : ^{MTLStatSampleRec=^vQ[0Q]}16@0:8  imp=0x7ff80d4ca474
    - numThisEncoder  : Q16@0:8  imp=0x7ff80d4cac45
    - preEndEncoding  : v16@0:8  imp=0x7ff80d4ca2d4
    - setNumThisEncoder:  : v24@0:8Q16  imp=0x7ff80d4cac56

## _MTLCommandQueue : _MTLObjectWithLabel

- address: 0x7ff843e10da0  ro: 0x7ff841115060
- instance size: 673  ivar start: 24  flags: 0x0
  ivar _dev : @"_MTLDevice" @ 24 (size 8)
  ivar _pendingQueue : @"NSMutableArray" @ 32 (size 8)
  ivar _submittedQueue : @"NSMutableArray" @ 40 (size 8)
  ivar _pendingQueueLock : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 48 (size 64)
  ivar _submittedQueueLock : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 112 (size 64)
  ivar _submittedGroup : @"NSObject<OS_dispatch_group>" @ 176 (size 8)
  ivar _commandQueueDispatch : @"NSObject<OS_dispatch_queue>" @ 184 (size 8)
  ivar _completionQueueDispatch : @"NSObject<OS_dispatch_queue>" @ 192 (size 8)
  ivar _commandQueueEventSource : @"NSObject<OS_dispatch_source>" @ 200 (size 8)
  ivar _commandBufferSemaphore : @"NSObject<OS_dispatch_semaphore>" @ 208 (size 8)
  ivar _backgroundTrackingPID : i @ 216 (size 4)
  ivar _globalTraceObjectID : Q @ 224 (size 8)
  ivar _labelTraceID : Q @ 232 (size 8)
  ivar _profilingEnabled : c @ 240 (size 1)
  ivar _logState : @"<MTLLogState>" @ 248 (size 8)
  ivar _StatEnabled : c @ 256 (size 1)
  ivar _StatOptions : Q @ 264 (size 8)
  ivar _StatLocations : Q @ 272 (size 8)
  ivar _numCommandBuffers : Ai @ 280 (size 4)
  ivar _perfSampleHandlerBlock : @? @ 288 (size 8)
  ivar _listIndex : Q @ 296 (size 8)
  ivar _numRequestedCounters : Q @ 304 (size 8)
  ivar _numInternalSampleCounters : Q @ 312 (size 8)
  ivar _counterInfo : @"NSMutableDictionary" @ 320 (size 8)
  ivar _maxCommandBufferCount : Q @ 328 (size 8)
  ivar _qosLevel : Q @ 336 (size 8)
  ivar _commitQueue : @"NSObject<OS_dispatch_queue>" @ 344 (size 8)
  ivar _commitSynchronously : c @ 352 (size 1)
  ivar _completionQueue : @"NSObject<OS_dispatch_queue>" @ 360 (size 8)
  ivar _disableCrossQueueHazardTracking : c @ 368 (size 1)
  ivar _executionEnabled : c @ 369 (size 1)
  ivar _skipRender : c @ 370 (size 1)
  ivar _openGLQueue : c @ 371 (size 1)
  ivar _commandQueueBacktraceInfo : {CoreAnalyticsBacktraceInfo="nFrames"i"callstack"[32^v]} @ 376 (size 264)
  ivar _hasLoggedTelemetry : c @ 640 (size 1)
  ivar _presentScheduledSemaphore : @"NSObject<OS_dispatch_semaphore>" @ 648 (size 8)
  ivar _forceImmediateSubmissionOnCommitThread : c @ 656 (size 1)
  ivar _privateDataTable : @"MTLPrivateDataTable" @ 664 (size 8)
  ivar _commitsWithQoS : c @ 672 (size 1)
  property maxCommandBufferCount : TQ,R,V_maxCommandBufferCount
  property qosLevel : TQ,R,V_qosLevel
  property commitQueue : T@"NSObject<OS_dispatch_queue>",R,V_commitQueue
  property commitSynchronously : Tc,R,V_commitSynchronously
  property completionQueue : T@"NSObject<OS_dispatch_queue>",R,V_completionQueue
  property disableCrossQueueHazardTracking : Tc,R,V_disableCrossQueueHazardTracking
  property isOpenGLQueue : Tc,R,V_openGLQueue
  property commitsWithQoS : Tc,R,V_commitsWithQoS
  property backgroundTrackingPID : Ti,V_backgroundTrackingPID
  property globalTraceObjectID : TQ,R,V_globalTraceObjectID
  property skipRender : Tc,V_skipRender
  property executionEnabled : Tc,V_executionEnabled
  property label : T@"NSString",C,D
  property profilingEnabled : Tc,GisProfilingEnabled,V_profilingEnabled
  property StatEnabled : Tc,N,GisStatEnabled,V_StatEnabled
  property StatOptions : TQ,N,GgetStatOptions,V_StatOptions
  property StatLocations : TQ,N,GgetStatLocations,V_StatLocations
  property numCommandBuffers : TQ,D,N
  property listIndex : TQ,N,GgetListIndex,V_listIndex
  property numRequestedCounters : TQ,N,GnumRequestedCounters,V_numRequestedCounters
  property numInternalSampleCounters : TQ,N,GnumInternalSampleCounters,V_numInternalSampleCounters
  property counterInfo : T@"NSMutableDictionary",&,GcounterInfo,V_counterInfo
  instance methods (72):
    - dealloc  : v16@0:8  imp=0x7ff80d372b6d
    - description  : @16@0:8  imp=0x7ff80d4f51f2
    - finish  : v16@0:8  imp=0x7ff80d4f5504
    - StatOptions  : Q16@0:8  imp=0x7ff80d4f55a7
    - addInternalResidencySets:count:  : v32@0:8^@16Q24  imp=0x7ff80d4f56a3
    - completionQueue  : @16@0:8  imp=0x7ff80d4f5851
    - disableCrossQueueHazardTracking  : c16@0:8  imp=0x7ff80d4f5862
    - initWithDevice:  : @24@0:8@16  imp=0x7ff80d34e8d7
    - setCounterInfo:  : v24@0:8@16  imp=0x7ff80d4f57fc
    - setStatOptions:  : v24@0:8Q16  imp=0x7ff80d4f574d
    - StatLocations  : Q16@0:8  imp=0x7ff80d4f55b8
    - setStatEnabled:  : v20@0:8c16  imp=0x7ff80d4f572c
    - addInternalResidencySet:  : v24@0:8@16  imp=0x7ff80d4f5691
    - addPerfSampleHandler:  : v24@0:8@?16  imp=0x7ff80d4f5570
    - addResidencySet:  : v24@0:8@16  imp=0x7ff80d4f563d
    - addResidencySets:count:  : v32@0:8^@16Q24  imp=0x7ff80d4f5652
    - availableCounters  : @16@0:8  imp=0x7ff80d4f5526
    - backgroundTrackingPID  : i16@0:8  imp=0x7ff80d4f5894
    - commandBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4f5206
    - commitQueue  : @16@0:8  imp=0x7ff80d4f582f
    - commitSynchronously  : c16@0:8  imp=0x7ff80d4f5840
    - commitsWithQoS  : c16@0:8  imp=0x7ff80d4f58d6
    - counterInfo  : @16@0:8  imp=0x7ff80d4f57e6
    - dispatchAvailableCompletionNotifications  : v16@0:8  imp=0x7ff80d4f5637
    - executionEnabled  : c16@0:8  imp=0x7ff80d4f5873
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4f5082
    - getListIndex  : Q16@0:8  imp=0x7ff80d4f5780
    - getStatLocations  : Q16@0:8  imp=0x7ff80d4f575e
    - getStatOptions  : Q16@0:8  imp=0x7ff80d4f573c
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d4f58b4
    - insertDebugCaptureBoundary  : v16@0:8  imp=0x7ff80d4f5520
    - isOpenGLQueue  : c16@0:8  imp=0x7ff80d4f58c5
    - isProfilingEnabled  : c16@0:8  imp=0x7ff80d4f56fa
    - isStatEnabled  : c16@0:8  imp=0x7ff80d4f571b
    - maxCommandBufferCount  : Q16@0:8  imp=0x7ff80d4f580d
    - numInternalSampleCounters  : Q16@0:8  imp=0x7ff80d4f57c4
    - numRequestedCounters  : Q16@0:8  imp=0x7ff80d4f57a2
    - qosLevel  : Q16@0:8  imp=0x7ff80d4f581e
    - removeInternalResidencySet:  : v24@0:8@16  imp=0x7ff80d4f56b5
    - removeInternalResidencySets:count:  : v32@0:8^@16Q24  imp=0x7ff80d4f56c7
    - removeResidencySet:  : v24@0:8@16  imp=0x7ff80d4f5667
    - removeResidencySets:count:  : v32@0:8^@16Q24  imp=0x7ff80d4f567c
    - requestCounters:  : i24@0:8@16  imp=0x7ff80d4f554b
    - requestCounters:withIndex:  : i32@0:8@16Q24  imp=0x7ff80d4f55c9
    - setBackgroundTrackingPID:  : v20@0:8i16  imp=0x7ff80d4f58a4
    - setExecutionEnabled:  : v20@0:8c16  imp=0x7ff80d4f5884
    - setLabel:  : v24@0:8@16  imp=0x7ff80d34f44b
    - setNumInternalSampleCounters:  : v24@0:8Q16  imp=0x7ff80d4f57d5
    - setNumRequestedCounters:  : v24@0:8Q16  imp=0x7ff80d4f57b3
    - setProfilingEnabled:  : v20@0:8c16  imp=0x7ff80d4f570b
    - setSkipRender:  : v20@0:8c16  imp=0x7ff80d4f56ea
    - setStatLocations:  : v24@0:8Q16  imp=0x7ff80d4f576f
    - setSubmissionQueue:  : v24@0:8@16  imp=0x7ff80d36fbc0
    - skipRender  : c16@0:8  imp=0x7ff80d4f56d9
    - subdivideCounterList:  : @24@0:8@16  imp=0x7ff80d4f55e6
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ff80d34eb7b
    - setListIndex:  : v24@0:8Q16  imp=0x7ff80d4f5791
    - _submitAvailableCommandBuffers  : c16@0:8  imp=0x7ff80d368031
    - commandBufferDidComplete:startTime:completionTime:error:  : v48@0:8@16Q24Q32@40  imp=0x7ff80d368ba0
    - commitCommandBuffer:wake:  : v28@0:8@16c24  imp=0x7ff80d367e5a
    - completeCommandBuffers:count:  : v32@0:8^@16Q24  imp=0x7ff80d4f52fc
    - createTelemetryWithLabel:  : v24@0:8@16  imp=0x7ff80d34f524
    - enqueueCommandBuffer:  : v24@0:8@16  imp=0x7ff80d35e91a
    - getAndIncrementNumCommandBuffers  : Q16@0:8  imp=0x7ff80d35e301
    - getPrivateDataAndOffset:privateDataOffset:  : c32@0:8^@16^Q24  imp=0x7ff80d4f5275
    - initWithDevice:maxCommandBufferCount:  : @32@0:8@16Q24  imp=0x7ff80d34e8ee
    - internalCounterSampleSize  : Q16@0:8  imp=0x7ff80d4f561e
    - numCommandBuffers  : Q16@0:8  imp=0x7ff80d4f5026
    - releasePrivateData:privateDataOffset:  : v32@0:8^@16Q24  imp=0x7ff80d4f52c2
    - setPrivateData:privateDataOffset:logState:  : v40@0:8@16Q24@32  imp=0x7ff80d4f52df
    - submitCommandBuffer:  : c24@0:8@16  imp=0x7ff80d36f600
    - submitCommandBuffers:count:  : v32@0:8r^@16Q24  imp=0x7ff80d4f54d9

## _MTLComputePipelineState : NSObject

- address: 0x7ff843e11980  ro: 0x7ff841107478
- instance size: 64  ivar start: 8  flags: 0x0
  ivar _label : @"NSString" @ 8 (size 8)
  ivar _device : @"<MTLDevice>" @ 16 (size 8)
  ivar _debugInstrumentationData : @"MTLDebugInstrumentationData" @ 24 (size 8)
  ivar _supportIndirectCommandBuffers : c @ 32 (size 1)
  ivar _textureWriteRoundingMode : q @ 40 (size 8)
  ivar _resourceIndex : Q @ 48 (size 8)
  ivar _gpuAddress : Q @ 56 (size 8)
  property label : T@"NSString",R,V_label
  property device : T@"<MTLDevice>",R,V_device
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",&,N,V_debugInstrumentationData
  property uniqueIdentifier : TQ,R
  property textureWriteRoundingMode : Tq,R
  property resourceIndex : TQ,R,N,V_resourceIndex
  property gpuAddress : TQ,R,N,V_gpuAddress
  property allocatedSize : TQ,R,N
  property gpuHandle : TQ,R
  property shaderValidation : Tq,R,N
  property shaderValidationState : Tq,R,N
  property maxTotalThreadsPerThreadgroup : TQ,R,D
  property threadExecutionWidth : TQ,R,D
  property staticThreadgroupMemoryLength : TQ,R,D
  property supportIndirectCommandBuffers : Tc,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (27):
    - dealloc  : v16@0:8  imp=0x7ff80d36f95a
    - description  : @16@0:8  imp=0x7ff80d4cd8cf
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff80d4cd8e3
    - allocatedSize  : Q16@0:8  imp=0x7ff80d4cd9db
    - debugInstrumentationData  : @16@0:8  imp=0x7ff80d4cda31
    - device  : @16@0:8  imp=0x7ff80d4cda27
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4cd789
    - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ff80d4cd931
    - getComputeKernelTelemetryID  : I16@0:8  imp=0x7ff80d4cd912
    - gpuAddress  : Q16@0:8  imp=0x7ff80d4cda54
    - gpuHandle  : Q16@0:8  imp=0x7ff80d4cd9e3
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d4cd9f5
    - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ff80d4cd90a
    - label  : @16@0:8  imp=0x7ff80d4cda1d
    - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff80d4cd986
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4cd9aa
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4cd955
    - pipelineBinaries  : @16@0:8  imp=0x7ff80d4cd924
    - resourceIndex  : Q16@0:8  imp=0x7ff80d4cda4a
    - setDebugInstrumentationData:  : v24@0:8@16  imp=0x7ff80d4cda3b
    - shaderValidation  : q16@0:8  imp=0x7ff80d4cda07
    - shaderValidationState  : q16@0:8  imp=0x7ff80d4cda12
    - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d4cd8ec
    - textureWriteRoundingMode  : q16@0:8  imp=0x7ff80d4cd8f6
    - initWithParent:  : @24@0:8@16  imp=0x7ff80d4cd691
    - initWithDevice:pipelineStateDescriptor:  : @32@0:8@16@24  imp=0x7ff80d36cc23
    - textureWriteFPRoundingMode  : q16@0:8  imp=0x7ff80d4cd900

## _MTLDebugCommandEncoder : _MTLCommandEncoder

- address: 0x7ff843e10788  ro: 0x7ff841107f18
- instance size: 120  ivar start: 120  flags: 0x0
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (4):
    - IOLogBytes:length:  : v32@0:8r*16Q24  imp=0x7ff80d4ce15f
    - IOLog:  : v24@0:8@16  imp=0x7ff80d4ce02b
    - kprintf:  : v24@0:8@16  imp=0x7ff80d4cdefd
    - kprintfBytes:length:  : v32@0:8r*16Q24  imp=0x7ff80d4ce159

## _MTLDepthStencilState : NSObject

- address: 0x7ff843e119a8  ro: 0x7ff84110fbc0
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _device : @"<MTLDevice>" @ 8 (size 8)
  ivar _label : @"NSString" @ 16 (size 8)
  property device : T@"<MTLDevice>",R,V_device
  property label : T@"NSString",R,V_label
  property readsDepth : Tc,R
  property writesDepth : Tc,R
  property readsStencil : Tc,R
  property writesStencil : Tc,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (10):
    - dealloc  : v16@0:8  imp=0x7ff80d4ed770
    - description  : @16@0:8  imp=0x7ff80d4ed901
    - device  : @16@0:8  imp=0x7ff80d4ed941
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4ed7ba
    - label  : @16@0:8  imp=0x7ff80d4ed94b
    - readsDepth  : c16@0:8  imp=0x7ff80d4ed915
    - readsStencil  : c16@0:8  imp=0x7ff80d4ed92b
    - writesDepth  : c16@0:8  imp=0x7ff80d4ed920
    - writesStencil  : c16@0:8  imp=0x7ff80d4ed936
    - initWithDevice:depthStencilDescriptor:  : @32@0:8@16@24  imp=0x7ff80d366d40

## _MTLDevice : NSObject

- address: 0x7ff843e119d0  ro: 0x7ff8410f4690
- instance size: 656  ivar start: 8  flags: 0x4
  ivar _limits : {?="maxFramebufferStorageBits"I"linearTextureArrayAlignmentBytes"I"linearTextureArrayAlignmentSlice"I"maxTileBuffers"I"maxTileTextures"I"maxTileSamplers"I"maxTileInlineDataSize"I"minTilePixels"I"maxColorAttachments"I"maxVertexAttributes"I"maxVertexBuffers"I"maxVertexTextures"I"maxVertexSamplers"I"maxVertexInlineDataSize"I"maxInterpolants"I"maxFragmentBuffers"I"maxFragmentTextures"I"maxFragmentSamplers"I"maxFragmentInlineDataSize"I"maxComputeBuffers"I"maxComputeTextures"I"maxComputeSamplers"I"maxComputeInlineDataSize"I"maxComputeLocalMemorySizes"I"maxTotalComputeThreadsPerThreadgroup"I"maxComputeThreadgroupMemory"I"maxLineWidth"f"maxPointSize"f"maxVisibilityQueryOffset"I"padmaxBufferLength"I"minConstantBufferAlignmentBytes"I"minBufferNoCopyAlignmentBytes"I"maxTextureWidth1D"I"maxTextureWidth2D"I"maxTextureHeight2D"I"maxTextureWidth3D"I"maxTextureHeight3D"I"maxTextureDepth3D"I"maxTextureDimensionCube"I"maxTextureLayers"I"linearTextureAlignmentBytes"I"iosurfaceTextureAlignmentBytes"I"iosurfaceReadOnlyTextureAlignmentBytes"I"deviceLinearTextureAlignmentBytes"I"deviceLinearReadOnlyTextureAlignmentBytes"I"maxFunctionConstantIndices"I"maxComputeThreadgroupMemoryAlignmentBytes"I"maxInterpolatedComponents"I"maxTessellationFactor"I"maxIndirectBuffers"I"maxIndirectTextures"I"maxIndirectSamplers"I"maxIndirectSamplersPerDevice"I"maxFenceInstances"I"maxViewportCount"I"maxCustomSamplePositions"I"maxVertexAmplificationFactor"I"maxVertexAmplificationCount"I"maxTextureBufferWidth"I"maxComputeAttributes"I"maxIOCommandsInFlight"I"maxPredicatedNestingDepth"I"maxAccelerationStructureLevels"I"maxConstantBufferArguments"I"maxBufferLength"Q} @ 8 (size 264)
  ivar _supportedGPUFamilies : ^v @ 272 (size 8)
  ivar _serialQueue : @"NSObject<OS_dispatch_queue>" @ 280 (size 8)
  ivar _pipelineSerializationQueue : @"NSObject<OS_dispatch_queue>" @ 288 (size 8)
  ivar _concurrentQueue : @"NSObject<OS_dispatch_queue>" @ 296 (size 8)
  ivar _hasInitSerializationPaths : c @ 304 (size 1)
  ivar _shaderDebugInfoCaching : c @ 305 (size 1)
  ivar _compilerConnectionManager : ^{MTLCompilerConnectionManager=^^?iBi} @ 312 (size 8)
  ivar _progressTrackBufferStack : @"NSMutableArray" @ 320 (size 8)
  ivar _needsEncoderTypeMatchingProgressBlits : B @ 328 (size 1)
  ivar _progressTrackRenderPipeline : @"<MTLRenderPipelineState>" @ 336 (size 8)
  ivar _progressTrackComputePipeline : @"<MTLComputePipelineState>" @ 344 (size 8)
  ivar _emulationObjectPrefixSumPSO : @"<MTLComputePipelineState>" @ 352 (size 8)
  ivar _emulationNoObjectPrefixSumPSO : @"<MTLComputePipelineState>" @ 360 (size 8)
  ivar _emulationMeshPrefixSum1PSO : @"<MTLComputePipelineState>" @ 368 (size 8)
  ivar _emulationMeshPrefixSum2PSO : @"<MTLComputePipelineState>" @ 376 (size 8)
  ivar _emulationMeshPrefixSum3PSO : @"<MTLComputePipelineState>" @ 384 (size 8)
  ivar _featureQueries : @"MTLDeviceFeatureQueries" @ 392 (size 8)
  ivar _logStateDescriptor : @"MTLLogStateDescriptor" @ 400 (size 8)
  ivar _globalTraceObjectID : Q @ 408 (size 8)
  ivar _commandQueueCount : Ai @ 416 (size 4)
  ivar _commandQueueID : AI @ 420 (size 4)
  ivar _commandQueueWaitLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 424 (size 4)
  ivar _nextCommandQueueAllowedDateBuffer : @"NSMutableArray" @ 432 (size 8)
  ivar _kRateLimitCriticalCommandQueues : I @ 440 (size 4)
  ivar _kRateLimitTimePenalty : d @ 448 (size 8)
  ivar _kRateLimitEnabled : B @ 456 (size 1)
  ivar _kRateLimitShouldOnlyLogOnce : B @ 457 (size 1)
  ivar _libraryBuilder : ^v @ 464 (size 8)
  ivar _pipelineLibraryBuilder : ^{MTLPipelineLibraryBuilder=@@} @ 472 (size 8)
  ivar _pipelineCollection : ^v @ 480 (size 8)
  ivar _pipelineDescriptorsOutputFile : @"NSString" @ 488 (size 8)
  ivar _librariesOutputDirectory : @"NSString" @ 496 (size 8)
  ivar _collectAllLibraries : c @ 504 (size 1)
  ivar _gpuAssertionsEnabled : c @ 505 (size 1)
  ivar _writableHeapsEnabled : c @ 506 (size 1)
  ivar _dynamicLoader : @"MTLLoader" @ 512 (size 8)
  ivar _GPUBVHBuilderLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 520 (size 4)
  ivar _GPUBVHBuilder : @"MTLGPUBVHBuilder" @ 528 (size 8)
  ivar _akIOResourceListPool : @"MTLResourceListPool" @ 536 (size 8)
  ivar _initProgressTrackingOnceToken : {once_flag="__state_"Q} @ 544 (size 8)
  ivar _initMeshShaderEmulatorPrefixSumKernelsOnceToken : {once_flag="__state_"Q} @ 552 (size 8)
  ivar _pluginData : @"NSDictionary" @ 560 (size 8)
  ivar _serializedPluginData : @"NSObject<OS_dispatch_data>" @ 568 (size 8)
  ivar _recompiledBinaryArchiveMap : ^{MTLArchiveMapDB=^{MDB_env}IBB} @ 576 (size 8)
  ivar _binaryArchiveUsage : ^{MTLArchiveUsageDB=^{MDB_env}IBB} @ 584 (size 8)
  ivar _isFirstParty : B @ 592 (size 1)
  ivar _isPlugin : B @ 593 (size 1)
  ivar _enableAssetUpgraderDaemon : B @ 594 (size 1)
  ivar _architecture : @"MTLArchitecture" @ 600 (size 8)
  ivar _initConnectionOnceToken : {once_flag="__state_"Q} @ 608 (size 8)
  ivar _workaroundNewLibraryWithSourceImplicitInvariantPosition : B @ 616 (size 1)
  ivar _workaroundNewLibraryWithSourceReplaceFastMathWithRelaxedMath : B @ 617 (size 1)
  ivar _initDefaultLogState : {once_flag="__state_"Q} @ 624 (size 8)
  ivar _shouldMaximizeConcurrentCompilation : c @ 632 (size 1)
  ivar _defaultLogState : @"<MTLLogState>" @ 640 (size 8)
  ivar _commandBufferErrorOptions : Q @ 648 (size 8)
  property workaroundNewLibraryWithSourceImplicitInvariantPosition : Tc,R
  property workaroundNewLibraryWithSourceReplaceFastMathWithRelaxedMath : Tc,R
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
  property name : T@"NSString",R
  property shaderDebugInfoCaching : Tc,V_shaderDebugInfoCaching
  property bufferRobustnessSupport : TQ,R
  property deviceCreationFlags : TQ,R
  property limits : Tr^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIffIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQ},R
  property globalTraceObjectID : TQ,R,V_globalTraceObjectID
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
  property maxBufferLength : TQ,R,D
  property serialQueue : T@"NSObject<OS_dispatch_queue>",R,V_serialQueue
  property concurrentQueue : T@"NSObject<OS_dispatch_queue>",R,V_concurrentQueue
  property acceleratorPort : TI,R
  property llvmVersion : Ti,R
  property compiler : T@"MTLCompiler",R
  property indirectArgumentBufferCapabilities : T{IndirectArgumentBufferCapabilities=b1b1b1b29},R,D
  property readWriteTextureSupport : TQ,R
  property argumentBuffersSupport : TQ,R
  property rasterOrderGroupsSupported : Tc,R,GareRasterOrderGroupsSupported
  property float32FilteringSupported : Tc,R,GisFloat32FilteringSupported
  property BCTextureCompressionSupported : Tc,R,GisBCTextureCompressionSupported
  property msaa32bSupported : Tc,R,GisMsaa32bSupported
  property RGB10A2GammaSupported : Tc,R,GisRGB10A2GammaSupported
  property barycentricCoordsSupported : Tc,R,GareBarycentricCoordsSupported
  property RTZRoundingSupported : Tc,R,GisRTZRoundingSupported
  property defaultTextureWriteRoundingMode : Tq,R
  property AnisoSampleFixSupported : Tc,R,GisAnisoSampleFixSupported
  property FixedLinePointFillDepthGradientSupported : Tc,R,GisFixedLinePointFillDepthGradientSupported
  property sparseTexturesSupport : TQ,R
  property sparseTileSizeInBytes : TQ,R,D
  property maxArgumentBufferSamplerCount : TQ,R
  property samplerReductionModeSupport : TQ,R,D
  property gpuAssertionsEnabled : Tc,GareGPUAssertionsEnabled,SsetGPUAssertionsEnabled:
  property writableHeapsEnabled : Tc,GareWritableHeapsEnabled,SsetWritableHeapsEnabled:,V_writableHeapsEnabled
  property largeMRTSupported : Tc,R,GisLargeMRTSupported
  property maxRasterizationRateLayerCount : TQ,R,D
  property counterSets : T@"NSArray",R,D
  property placementHeapSupported : Tc,R,D,GisPlacementHeapSupported
  property commandBufferErrorOptions : TQ,N,V_commandBufferErrorOptions
  property supportsRaytracing : Tc,R
  property GPUBVHBuilder : T@"MTLGPUBVHBuilder",R
  property requiresRaytracingEmulation : Tc,R
  property latestSupportedGenericBVHVersion : TQ,R
  property targetDeviceInfo : Tr^{MTLTargetDeviceArch=QI*},R
  property targetDeviceArchitecture : T@"MTLTargetDeviceArchitecture",R
  property requiresMeshShaderEmulation : Tc,R
  property pluginData : T@"NSDictionary",C,N
  property currentPerformanceState : Tq,R,N
  property maxConcurrentExecutingCompilationTasks : TQ,R
  property shouldMaximizeConcurrentCompilation : Tc,V_shouldMaximizeConcurrentCompilation
  property maximumConcurrentCompilationTaskCount : TQ,R
  property maxAccelerationStructureTraversalDepth : TQ,R
  property requiresBFloat16Emulation : Tc,R
  property defaultLogState : T@"<MTLLogState>",R,N,V_defaultLogState
  instance methods (627):
    - dealloc  : v16@0:8  imp=0x7ff80d43e6e3
    - description  : @16@0:8  imp=0x7ff80d43eb3c
    - init  : @16@0:8  imp=0x7ff80d34478a
    - name  : @16@0:8  imp=0x7ff80d363357
    - .cxx_construct  : @16@0:8  imp=0x7ff80d4474c3
    - serialQueue  : @16@0:8  imp=0x7ff80d366371
    - vendorName  : @16@0:8  imp=0x7ff80d440126
    - GPUBVHBuilder  : @16@0:8  imp=0x7ff80d445bff
    - isBCTextureCompressionSupported  : c16@0:8  imp=0x7ff80d44102d
    - maxTileSamplers  : Q16@0:8  imp=0x7ff80d44396b
    - minConstantBufferAlignmentBytes  : Q16@0:8  imp=0x7ff80d36fd33
    - newCommandQueue  : @16@0:8  imp=0x7ff80d444f8c
    - newDynamicLibraryFromURL:error:  : @32@0:8@16^@24  imp=0x7ff80d4404b4
    - newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80d443f84
    - supportsBGR10A2  : c16@0:8  imp=0x7ff80d43d331
    - supportsFamily:  : c24@0:8q16  imp=0x7ff80d34dbc8
    - supportsInvariantVertexPosition  : c16@0:8  imp=0x7ff80d43d6b5
    - supportsMemorylessRenderTargets  : c16@0:8  imp=0x7ff80d43d683
    - supportsStreamingCodecSignaling  : c16@0:8  imp=0x7ff80d43d269
    - supportsViewportAndScissorArray  : c16@0:8  imp=0x7ff80d43dd5b
    - acceleratorPort  : I16@0:8  imp=0x7ff80d443deb
    - defaultTextureWriteRoundingMode  : q16@0:8  imp=0x7ff80d441083
    - maxInterpolants  : Q16@0:8  imp=0x7ff80d443a1d
    - maxTileTextures  : Q16@0:8  imp=0x7ff80d443955
    - newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d443fd7
    - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d440fa5
    - newLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d44374b
    - newSharedTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff80d43edf0
    - supportsBufferWithAddressRanges  : c16@0:8  imp=0x7ff80d43de23
    - supportsIndirectDrawAndDispatch  : c16@0:8  imp=0x7ff80d43d940
    - supportsLargeFramebufferConfigs  : c16@0:8  imp=0x7ff80d43d29b
    - supportsTextureOutOfBoundsReads  : c16@0:8  imp=0x7ff80d43dad0
    - supportsWritableArrayOfTextures  : c16@0:8  imp=0x7ff80d43dea0
    - _deviceWrapper  : @16@0:8  imp=0x7ff80d43fa2a
    - _registerInterestNotification  : c16@0:8  imp=0x7ff80d34de48
    - _removeRequested  : v16@0:8  imp=0x7ff80d43fa32
    - _setDeviceWrapper:  : v24@0:8@16  imp=0x7ff80d43fa24
    - _wasRemoved  : v16@0:8  imp=0x7ff80d43fa71
    - accelerationStructureSizesWithDescriptor:  : {?=QQQ}24@0:8@16  imp=0x7ff80d445c69
    - allowLibrariesFromOtherPlatforms  : v16@0:8  imp=0x7ff80d43edb7
    - architecture  : @16@0:8  imp=0x7ff80d446fed
    - areBarycentricCoordsSupported  : c16@0:8  imp=0x7ff80d44105b
    - areGPUAssertionsEnabled  : c16@0:8  imp=0x7ff80d445831
    - areProgrammableSamplePositionsSupported  : c16@0:8  imp=0x7ff80d43ea16
    - areRasterOrderGroupsSupported  : c16@0:8  imp=0x7ff80d43f9ca
    - areWritableHeapsEnabled  : c16@0:8  imp=0x7ff80d447490
    - argumentBuffersSupport  : Q16@0:8  imp=0x7ff80d345fcb
    - bufferRobustnessSupport  : Q16@0:8  imp=0x7ff80d43e905
    - commandBufferErrorOptions  : Q16@0:8  imp=0x7ff80d4474a9
    - commandQueueLimit  : Q16@0:8  imp=0x7ff80d444cee
    - compileVisibleFunction:withDescriptor:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff80d4415a6
    - compileVisibleFunction:withDescriptor:destinationBinaryArchive:error:  : v48@0:8@16@24@32^@40  imp=0x7ff80d44120d
    - compileVisibleFunction:withDescriptor:error:  : v40@0:8@16@24^@32  imp=0x7ff80d4413e5
    - compilerPropagatesThreadPriority:  : v20@0:8B16  imp=0x7ff80d440120
    - convertSparsePixelRegions:toTileRegions:withTileSize:alignmentMode:numRegions:  : v72@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56Q64  imp=0x7ff80d445965
    - convertSparseTileRegions:toPixelRegions:withTileSize:numRegions:  : v64@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56  imp=0x7ff80d445afe
    - counterSets  : @16@0:8  imp=0x7ff80d445916
    - currentCommandQueueCount  : Q16@0:8  imp=0x7ff80d444ce0
    - currentPerformanceState  : q16@0:8  imp=0x7ff80d446863
    - deserializeCompileTimeStats:addToDictionary:  : v32@0:8@16@24  imp=0x7ff80d446504
    - deserializeInstanceAccelerationStructure:fromBytes:primitiveAccelerationStructures:withDescriptor:  : v48@0:8@16r^v24@32@40  imp=0x7ff80d446478
    - deserializeInstanceAccelerationStructureFromBytes:primitiveAccelerationStructures:withDescriptor:  : @40@0:8^v16@24@32  imp=0x7ff80d446336
    - deserializePrimitiveAccelerationStructure:fromBytes:withDescriptor:  : v40@0:8@16r^v24@32  imp=0x7ff80d446401
    - deserializePrimitiveAccelerationStructureFromBytes:withDescriptor:  : @32@0:8^v16@24  imp=0x7ff80d446288
    - deviceCreationFlags  : Q16@0:8  imp=0x7ff80d4449ea
    - deviceLinearReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ff80d443bf7
    - deviceLinearTextureAlignmentBytes  : Q16@0:8  imp=0x7ff80d443bde
    - deviceOrFeatureProfileSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ff80d36995e
    - deviceSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ff80d4438f4
    - endCollectingPipelineDescriptors  : @16@0:8  imp=0x7ff80d440731
    - familyName  : @16@0:8  imp=0x7ff80d440133
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d43ea26
    - getBVHBuilderLock  : ^{os_unfair_lock_s=I}16@0:8  imp=0x7ff80d43ec40
    - getCompilerConnectionManager:  : ^{MTLCompilerConnectionManager=^^?iBi}20@0:8i16  imp=0x7ff80d44711f
    - getDefaultSamplePositions:count:  : v32@0:8^{?=ff}16Q24  imp=0x7ff80d44503c
    - getMostCompatibleArchitecture:  : @24@0:8@16  imp=0x7ff80d4470f2
    - getRawBVHBuilderPtr  : @16@0:8  imp=0x7ff80d43ec4d
    - getShaderCacheKeys  : ^v16@0:8  imp=0x7ff80d43ec15
    - getSupportedCommandBufferErrorOptions  : Q16@0:8  imp=0x7ff80d43ea1e
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d447468
    - heapAccelerationStructureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ff80d44676c
    - heapAccelerationStructureSizeAndAlignWithSize:  : {?=QQ}24@0:8Q16  imp=0x7ff80d44670c
    - indirectArgumentBufferCapabilities  : {IndirectArgumentBufferCapabilities=b1b1b1b29}16@0:8  imp=0x7ff80d4450f8
    - iosurfaceReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ff80d36a201
    - iosurfaceTextureAlignmentBytes  : Q16@0:8  imp=0x7ff80d35da78
    - isASTCPixelFormatsSupported  : c16@0:8  imp=0x7ff80d34dc40
    - isAnisoSampleFixSupported  : c16@0:8  imp=0x7ff80d44109d
    - isClampToHalfBorderSupported  : c16@0:8  imp=0x7ff80d441053
    - isCompatibleWithAccelerationStructure:  : c24@0:8{?=II}16  imp=0x7ff80d445f4b
    - isCustomBorderColorSupported  : c16@0:8  imp=0x7ff80d44104b
    - isFixedLinePointFillDepthGradientSupported  : c16@0:8  imp=0x7ff80d4410a5
    - isFloat32FilteringSupported  : c16@0:8  imp=0x7ff80d441022
    - isFramebufferReadSupported  : c16@0:8  imp=0x7ff80d36fdd0
    - isLargeMRTSupported  : c16@0:8  imp=0x7ff80d4417ea
    - isMagicMipmapSupported  : c16@0:8  imp=0x7ff80d44380d
    - isMsaa32bSupported  : c16@0:8  imp=0x7ff80d441038
    - isPlacementHeapSupported  : c16@0:8  imp=0x7ff80d34dbfa
    - isQuadDataSharingSupported  : c16@0:8  imp=0x7ff80d43f9e1
    - isRGB10A2GammaSupported  : c16@0:8  imp=0x7ff80d441043
    - isRTZRoundingSupported  : c16@0:8  imp=0x7ff80d44106d
    - isVendorSliceCompatibleWithDeploymentTarget:platform:sdkVersion:compilerPluginVersion:  : c32@0:8I16I20I24I28  imp=0x7ff80d43e936
    - latestSupportedGenericBVHVersion  : Q16@0:8  imp=0x7ff80d445be1
    - libraryCacheStats  : {?=II}16@0:8  imp=0x7ff80d440185
    - limits  : r^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIffIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQ}16@0:8  imp=0x7ff80d35c764
    - linearTextureAlignmentBytes  : Q16@0:8  imp=0x7ff80d443bc3
    - linearTextureArrayAlignmentBytes  : Q16@0:8  imp=0x7ff80d443913
    - linearTextureArrayAlignmentSlice  : Q16@0:8  imp=0x7ff80d443929
    - loadDynamicLibrariesForComputeDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d43e96c
    - loadDynamicLibrariesForComputeDescriptor:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff80d43e983
    - loadDynamicLibrariesForFunction:insertLibraries:error:  : @40@0:8@16@24^@32  imp=0x7ff80d43e9ea
    - loadDynamicLibrariesForFunction:insertLibraries:options:error:  : @48@0:8@16@24Q32^@40  imp=0x7ff80d43ea02
    - lookupRecompiledBinaryArchive:  : @24@0:8@16  imp=0x7ff80d44686b
    - maxAccelerationStructureLevels  : Q16@0:8  imp=0x7ff80d443db9
    - maxAccelerationStructureTraversalDepth  : Q16@0:8  imp=0x7ff80d447380
    - maxArgumentBufferSamplerCount  : Q16@0:8  imp=0x7ff80d444cd1
    - maxColorAttachments  : Q16@0:8  imp=0x7ff80d36484d
    - maxComputeAttributes  : Q16@0:8  imp=0x7ff80d443d6e
    - maxComputeBuffers  : Q16@0:8  imp=0x7ff80d443a5f
    - maxComputeInlineDataSize  : Q16@0:8  imp=0x7ff80d443a75
    - maxComputeLocalMemorySizes  : Q16@0:8  imp=0x7ff80d443a8b
    - maxComputeSamplers  : Q16@0:8  imp=0x7ff80d36a1eb
    - maxComputeTextures  : Q16@0:8  imp=0x7ff80d36a1d5
    - maxComputeThreadgroupMemory  : Q16@0:8  imp=0x7ff80d443ab7
    - maxComputeThreadgroupMemoryAlignmentBytes  : Q16@0:8  imp=0x7ff80d443c29
    - maxConcurrentExecutingCompilationTasks  : Q16@0:8  imp=0x7ff80d4472e3
    - maxConstantBufferArguments  : Q16@0:8  imp=0x7ff80d443dd2
    - maxCustomSamplePositions  : Q16@0:8  imp=0x7ff80d443d0a
    - maxFenceInstances  : Q16@0:8  imp=0x7ff80d443cd8
    - maxFragmentBuffers  : Q16@0:8  imp=0x7ff80d443a33
    - maxFragmentInlineDataSize  : Q16@0:8  imp=0x7ff80d443a49
    - maxFragmentSamplers  : Q16@0:8  imp=0x7ff80d36fdb7
    - maxFragmentTextures  : Q16@0:8  imp=0x7ff80d36fda1
    - maxFramebufferStorageBits  : Q16@0:8  imp=0x7ff80d4438fe
    - maxFunctionConstantIndices  : Q16@0:8  imp=0x7ff80d443c10
    - maxIOCommandsInFlight  : Q16@0:8  imp=0x7ff80d443d87
    - maxIndirectBuffers  : Q16@0:8  imp=0x7ff80d443c74
    - maxIndirectSamplers  : Q16@0:8  imp=0x7ff80d443ca6
    - maxIndirectSamplersPerDevice  : Q16@0:8  imp=0x7ff80d443cbf
    - maxIndirectTextures  : Q16@0:8  imp=0x7ff80d443c8d
    - maxInterpolatedComponents  : Q16@0:8  imp=0x7ff80d443c42
    - maxLineWidth  : f16@0:8  imp=0x7ff80d443acd
    - maxPointSize  : f16@0:8  imp=0x7ff80d443ae5
    - maxPredicatedNestingDepth  : Q16@0:8  imp=0x7ff80d443da0
    - maxRasterizationRateLayerCount  : Q16@0:8  imp=0x7ff80d44584a
    - maxTessellationFactor  : Q16@0:8  imp=0x7ff80d443c5b
    - maxTextureBufferWidth  : Q16@0:8  imp=0x7ff80d443d55
    - maxTextureDepth3D  : Q16@0:8  imp=0x7ff80d443b78
    - maxTextureDimensionCube  : Q16@0:8  imp=0x7ff80d443b91
    - maxTextureHeight2D  : Q16@0:8  imp=0x7ff80d35c771
    - maxTextureHeight3D  : Q16@0:8  imp=0x7ff80d443b5f
    - maxTextureLayers  : Q16@0:8  imp=0x7ff80d443baa
    - maxTextureWidth1D  : Q16@0:8  imp=0x7ff80d443b2b
    - maxTextureWidth2D  : Q16@0:8  imp=0x7ff80d35c748
    - maxTextureWidth3D  : Q16@0:8  imp=0x7ff80d443b46
    - maxTileBuffers  : Q16@0:8  imp=0x7ff80d44393f
    - maxTileInlineDataSize  : Q16@0:8  imp=0x7ff80d443981
    - maxTotalComputeThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff80d443aa1
    - maxVertexAmplificationCount  : Q16@0:8  imp=0x7ff80d443d3c
    - maxVertexAmplificationFactor  : Q16@0:8  imp=0x7ff80d443d23
    - maxVertexAttributes  : Q16@0:8  imp=0x7ff80d4439af
    - maxVertexBuffers  : Q16@0:8  imp=0x7ff80d4439c5
    - maxVertexInlineDataSize  : Q16@0:8  imp=0x7ff80d443a07
    - maxVertexSamplers  : Q16@0:8  imp=0x7ff80d4439f1
    - maxVertexTextures  : Q16@0:8  imp=0x7ff80d4439db
    - maxViewportCount  : Q16@0:8  imp=0x7ff80d443cf1
    - maxVisibilityQueryOffset  : Q16@0:8  imp=0x7ff80d443afd
    - maximumComputeSubstreams  : I16@0:8  imp=0x7ff80d43fa1b
    - maximumConcurrentCompilationTaskCount  : Q16@0:8  imp=0x7ff80d4472f5
    - minBufferNoCopyAlignmentBytes  : Q16@0:8  imp=0x7ff80d443b15
    - minLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff80d444aaa
    - minLinearTextureBaseAddressAlignmentForDescriptor:  : Q24@0:8@16  imp=0x7ff80d444b2a
    - minLinearTexturePitchAlignmentForDescriptor:mustMatchExactly:  : Q32@0:8@16^Q24  imp=0x7ff80d444b5e
    - minTilePixels  : Q16@0:8  imp=0x7ff80d443997
    - minimumLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff80d4449f2
    - motionEstimatorCapabilities  : @16@0:8  imp=0x7ff80d445286
    - newAccelerationStructureWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ff80d445fbf
    - newAccelerationStructureWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ff80d445fd7
    - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff80d445ed8
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff80d445ec0
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff80d445f33
    - newAccelerationStructureWithSize:withDescriptor:  : @32@0:8Q16@24  imp=0x7ff80d4463e9
    - newArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ff80d4451d8
    - newArgumentEncoderWithArguments:structType:  : @32@0:8@16^@24  imp=0x7ff80d445100
    - newArgumentEncoderWithBufferBinding:  : @24@0:8@16  imp=0x7ff80d4451fe
    - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff80d4451ec
    - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d44088c
    - newBinaryLibraryWithOptions:url:error:  : @40@0:8Q16@24^@32  imp=0x7ff80d44080c
    - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff80d44501b
    - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ff80d444fc2
    - newComputePipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff80d43fce8
    - newComputePipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d444032
    - newComputePipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d36c63f
    - newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80d4440c0
    - newComputePipelineStateWithFunction:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d4417f7
    - newComputePipelineStateWithFunction:error:  : @32@0:8@16^@24  imp=0x7ff80d36c4a5
    - newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80d4419b5
    - newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d441934
    - newComputePipelineStateWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff80d372a50
    - newCounterSampleBufferWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d44591e
    - newDagStringWithGraphs:  : @24@0:8@16  imp=0x7ff80d443793
    - newDefaultLibrary  : @16@0:8  imp=0x7ff80d4401db
    - newDefaultLibraryWithBundle:error:  : @32@0:8@16^@24  imp=0x7ff80d3613dd
    - newDynamicLibrary:computeDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ff80d440f18
    - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ff80d440e8e
    - newDynamicLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d440c00
    - newDynamicLibraryWithURL:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff80d440fbc
    - newEvent  : @16@0:8  imp=0x7ff80d44528e
    - newEventWithOptions:  : @24@0:8q16  imp=0x7ff80d44529f
    - newFunctionWithGLCoreIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff80d43eb50
    - newFunctionWithGLCoreIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff80d43eb62
    - newFunctionWithGLESIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff80d43eb72
    - newFunctionWithGLESIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff80d43eb87
    - newFunctionWithGLIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff80d43eb9a
    - newFunctionWithGLIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff80d43ebd6
    - newIOCommandQueueWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d445365
    - newIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff80d4454f4
    - newIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d4453f2
    - newIOHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff80d4453aa
    - newIOHandleWithURL:compressionType:error:  : @40@0:8@16q24^@32  imp=0x7ff80d445398
    - newIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d4453bc
    - newLateEvalEvent  : @16@0:8  imp=0x7ff80d44531e
    - newLibraryWithCIFilters:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff80d36a5e2
    - newLibraryWithDAG:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff80d441aba
    - newLibraryWithData:error:  : @32@0:8@16^@24  imp=0x7ff80d36eda3
    - newLibraryWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d44375d
    - newLibraryWithDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff80d443781
    - newLibraryWithFile:error:  : @32@0:8@16^@24  imp=0x7ff80d36fd49
    - newLibraryWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff80d36a5cf
    - newLibraryWithSource:options:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff80d440413
    - newLibraryWithSource:options:error:  : @40@0:8@16@24^@32  imp=0x7ff80d44026a
    - newLibraryWithStitchedDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d4430c3
    - newLibraryWithStitchedDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d441cb1
    - newLibraryWithStitchedDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff80d443734
    - newLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d36a23e
    - newLogStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d444cf9
    - newPerformanceStateAssertion:error:  : @32@0:8q16^@24  imp=0x7ff80d4467c7
    - newPipelineLibraryWithFilePath:error:  : @32@0:8@16^@24  imp=0x7ff80d4404c6
    - newPrecompiledComputePipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ff80d443e47
    - newPrecompiledRenderPipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ff80d443df3
    - newProfileWithExecutionSize:  : @24@0:8Q16  imp=0x7ff80d446704
    - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ff80d44585a
    - newRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff80d43fbba
    - newRenderPipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d443ef6
    - newRenderPipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d362fff
    - newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d443e9b
    - newRenderPipelineStateWithMeshDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d4442f4
    - newRenderPipelineStateWithMeshDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d44421f
    - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80d444362
    - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d44427e
    - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80d444196
    - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d444113
    - newResidencySetWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d4473fc
    - newSharedEvent  : @16@0:8  imp=0x7ff80d445326
    - newSharedEventWithHandle:  : @24@0:8@16  imp=0x7ff80d445337
    - newSharedEventWithMachPort:  : @20@0:8I16  imp=0x7ff80d4452f2
    - newSharedEventWithOptions:  : @24@0:8q16  imp=0x7ff80d4452c4
    - newSharedTextureWithHandle:  : @24@0:8@16  imp=0x7ff80d43f832
    - newSharedTextureWithHandle:withResourceIndex:  : @32@0:8@16Q24  imp=0x7ff80d43f8c1
    - newStructTypeWithSerializedData:  : @24@0:8@16  imp=0x7ff80d440079
    - newTextureWithDescriptor:iosurface:plane:slice:  : @48@0:8@16^{__IOSurface=}24Q32Q40  imp=0x7ff80d4473e4
    - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ff80d443805
    - newTileRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff80d43fe16
    - newUncachedIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff80d4456f9
    - newUncachedIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d4455f4
    - newUncachedIOHandleWithURL:compressionType:error:  : @40@0:8@16q24^@32  imp=0x7ff80d4453ce
    - newUncachedIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d4453e0
    - pipelineCacheStats  : {?=II}16@0:8  imp=0x7ff80d4401b0
    - pluginData  : @16@0:8  imp=0x7ff80d446545
    - productName  : @16@0:8  imp=0x7ff80d440140
    - readWriteTextureSupport  : Q16@0:8  imp=0x7ff80d43f95f
    - requiredLinearTextureBytesPerRowForDescriptor:  : Q24@0:8@16  imp=0x7ff80d444b92
    - requiresBFloat16Emulation  : c16@0:8  imp=0x7ff80d4473c3
    - requiresMeshShaderEmulation  : c16@0:8  imp=0x7ff80d446552
    - requiresRaytracingEmulation  : c16@0:8  imp=0x7ff80d445b84
    - sampleTimestamps:gpuTimestamp:  : v32@0:8^Q16^Q24  imp=0x7ff80d44592e
    - samplerReductionModeSupport  : Q16@0:8  imp=0x7ff80d445806
    - serializeComputePipelineDescriptor:  : @24@0:8@16  imp=0x7ff80d43fc0e
    - serializeRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ff80d43fab3
    - serializeStructType:  : @24@0:8@16  imp=0x7ff80d440062
    - serializeStructType:version:  : @28@0:8@16I24  imp=0x7ff80d43ff98
    - serializeTileRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ff80d43fd3c
    - setCommandBufferErrorOptions:  : v24@0:8Q16  imp=0x7ff80d4474b6
    - setCompilerProcessesCount:  : c20@0:8i16  imp=0x7ff80d447327
    - setGPUAssertionsEnabled:  : v20@0:8c16  imp=0x7ff80d44583e
    - setPluginData:  : v24@0:8@16  imp=0x7ff80d44650a
    - setRawBVHBuilderPtr:  : v24@0:8@16  imp=0x7ff80d43ec5a
    - setShaderDebugInfoCaching:  : v20@0:8c16  imp=0x7ff80d447484
    - setShouldMaximizeConcurrentCompilation:  : v20@0:8c16  imp=0x7ff80d447286
    - setWritableHeapsEnabled:  : v20@0:8c16  imp=0x7ff80d44749d
    - shaderDebugInfoCaching  : c16@0:8  imp=0x7ff80d447477
    - shouldMaximizeConcurrentCompilation  : c16@0:8  imp=0x7ff80d4472d6
    - sparseTexturesSupport  : Q16@0:8  imp=0x7ff80d43f9f8
    - sparseTileSizeInBytes  : Q16@0:8  imp=0x7ff80d445b79
    - sparseTileSizeInBytesForSparsePageSize:  : Q24@0:8q16  imp=0x7ff80d44580e
    - startCollectingPipelineDescriptors  : v16@0:8  imp=0x7ff80d4405d0
    - startCollectingPipelineDescriptorsUsingPrefixForNames:  : v24@0:8@16  imp=0x7ff80d44064b
    - supports2DLinearTexArraySPI  : c16@0:8  imp=0x7ff80d43dd29
    - supports32BitFloatFiltering  : c16@0:8  imp=0x7ff80d43d42b
    - supports32BitMSAA  : c16@0:8  imp=0x7ff80d43d412
    - supports32bpcMSAATextures  : c16@0:8  imp=0x7ff80d43d3f9
    - supports3DASTCTextures  : c16@0:8  imp=0x7ff80d43d8c3
    - supports3DBCTextures  : c16@0:8  imp=0x7ff80d43d2ff
    - supportsASTCHDRTextureCompression  : c16@0:8  imp=0x7ff80d43df36
    - supportsASTCTextureCompression  : c16@0:8  imp=0x7ff80d43d7fb
    - supportsAlphaYUVFormats  : c16@0:8  imp=0x7ff80d43db02
    - supportsAnisoSampleFix  : c16@0:8  imp=0x7ff80d43e256
    - supportsArgumentBuffers  : c16@0:8  imp=0x7ff80d43d891
    - supportsArgumentBuffersTier2  : c16@0:8  imp=0x7ff80d43d237
    - supportsArrayOfSamplers  : c16@0:8  imp=0x7ff80d43d9a4
    - supportsArrayOfTextures  : c16@0:8  imp=0x7ff80d43d98b
    - supportsAtomicFloat  : c16@0:8  imp=0x7ff80d43e3ff
    - supportsAtomicUlongVoidMinMax  : c16@0:8  imp=0x7ff80d43e3cd
    - supportsBCTextureCompression  : c16@0:8  imp=0x7ff80d43d2e6
    - supportsBaseVertexInstanceDrawing  : c16@0:8  imp=0x7ff80d43d927
    - supportsBfloat16Buffers  : c16@0:8  imp=0x7ff80d43e47c
    - supportsBfloat16Format  : c16@0:8  imp=0x7ff80d43e39b
    - supportsBinaryArchives  : c16@0:8  imp=0x7ff80d43d77e
    - supportsBinaryLibraries  : c16@0:8  imp=0x7ff80d43d797
    - supportsBlackOrWhiteSamplerBorderColors  : c16@0:8  imp=0x7ff80d43e175
    - supportsBufferBoundsChecking  : c16@0:8  imp=0x7ff80d43e2ba
    - supportsBufferPrefetchStatistics  : c16@0:8  imp=0x7ff80d43d557
    - supportsBufferWithIOSurface  : c16@0:8  imp=0x7ff80d43d638
    - supportsBufferlessClientStorageTexture  : c16@0:8  imp=0x7ff80d43d1d3
    - supportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d43da6c
    - supportsColorSpaceConversionMatrixSelection  : c16@0:8  imp=0x7ff80d43e4ae
    - supportsCombinedMSAAStoreAndResolveAction  : c16@0:8  imp=0x7ff80d43d9bd
    - supportsCommandBufferJump  : c16@0:8  imp=0x7ff80d43e495
    - supportsCompressedTextureViewSPI  : c16@0:8  imp=0x7ff80d43d71a
    - supportsComputeCompressedTextureWrite  : c16@0:8  imp=0x7ff80d43e305
    - supportsComputeMemoryBarrier  : c16@0:8  imp=0x7ff80d43d1ec
    - supportsConcurrentComputeDispatch  : c16@0:8  imp=0x7ff80d43dc79
    - supportsConditionalLoadStore  : c16@0:8  imp=0x7ff80d43e4e0
    - supportsCounterSampling:  : c24@0:8Q16  imp=0x7ff80d44593c
    - supportsCountingOcclusionQuery  : c16@0:8  imp=0x7ff80d43d90e
    - supportsCustomBorderColor  : c16@0:8  imp=0x7ff80d43d2b4
    - supportsDeadlineProfile  : c16@0:8  imp=0x7ff80d43d7b0
    - supportsDepthClipMode  : c16@0:8  imp=0x7ff80d43d85f
    - supportsDepthClipModeClampExtended  : c16@0:8  imp=0x7ff80d43e1c0
    - supportsDeviceCoherency  : c16@0:8  imp=0x7ff80d43e5c1
    - supportsDevicePartitioning  : c16@0:8  imp=0x7ff80d43e2ec
    - supportsDynamicAttributeStride  : c16@0:8  imp=0x7ff80d43dcc5
    - supportsDynamicControlPointCount  : c16@0:8  imp=0x7ff80d43d74c
    - supportsDynamicLibraries  : c16@0:8  imp=0x7ff80d43dfb3
    - supportsExplicitVisibilityGroups  : c16@0:8  imp=0x7ff80d43e544
    - supportsExtendedSamplerLODBiasRange  : c16@0:8  imp=0x7ff80d43e5a8
    - supportsExtendedVertexFormats  : c16@0:8  imp=0x7ff80d43ddf1
    - supportsExtendedXR10Formats  : c16@0:8  imp=0x7ff80d43d8dc
    - supportsExtendedYUVFormats  : c16@0:8  imp=0x7ff80d43d814
    - supportsFP32TessFactors  : c16@0:8  imp=0x7ff80d43ddbf
    - supportsFastMathInfNaNPropagation  : c16@0:8  imp=0x7ff80d43d69c
    - supportsFeatureSet:  : c24@0:8Q16  imp=0x7ff80d36994c
    - supportsFillTexture  : c16@0:8  imp=0x7ff80d43d7c9
    - supportsFixedLinePointFillDepthGradient  : c16@0:8  imp=0x7ff80d43d4f3
    - supportsFloat16BCubicFiltering  : c16@0:8  imp=0x7ff80d43e20b
    - supportsFloat16InfNanFiltering  : c16@0:8  imp=0x7ff80d43e224
    - supportsForceSeamsOnCubemaps  : c16@0:8  imp=0x7ff80d43e1f2
    - supportsForkJoin  : c16@0:8  imp=0x7ff80d43e2d3
    - supportsFragmentBufferWrites  : c16@0:8  imp=0x7ff80d43d8f5
    - supportsFragmentOnlyEncoders  : c16@0:8  imp=0x7ff80d43d61f
    - supportsFunctionPointers  : c16@0:8  imp=0x7ff80d43df9a
    - supportsFunctionPointersFromMesh  : c16@0:8  imp=0x7ff80d43e431
    - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ff80d43dffe
    - supportsGFXIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d43da53
    - supportsGPUStatistics  : c16@0:8  imp=0x7ff80d43d701
    - supportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ff80d43d3e0
    - supportsGlobalVariableBindings  : c16@0:8  imp=0x7ff80d43d3c7
    - supportsGlobalVariableRelocation  : c16@0:8  imp=0x7ff80d43d363
    - supportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ff80d43d395
    - supportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ff80d43d37c
    - supportsHeapAccelerationStructureAllocation  : c16@0:8  imp=0x7ff80d43e07b
    - supportsHeapWithAddressRanges  : c16@0:8  imp=0x7ff80d43de3c
    - supportsIABHashForTools  : c16@0:8  imp=0x7ff80d43d765
    - supportsImageBlockSampleCoverageControl  : c16@0:8  imp=0x7ff80d43db98
    - supportsImageBlocks  : c16@0:8  imp=0x7ff80d43db66
    - supportsIndirectStageInRegion  : c16@0:8  imp=0x7ff80d43da85
    - supportsIndirectTessellation  : c16@0:8  imp=0x7ff80d43dd74
    - supportsIndirectTextures  : c16@0:8  imp=0x7ff80d43da9e
    - supportsIndirectWritableTextures  : c16@0:8  imp=0x7ff80d43df81
    - supportsInt64  : c16@0:8  imp=0x7ff80d43d4da
    - supportsInterchangeTiled  : c16@0:8  imp=0x7ff80d43e337
    - supportsLateEvalEvent  : c16@0:8  imp=0x7ff80d43d50c
    - supportsLayeredRendering  : c16@0:8  imp=0x7ff80d43dd42
    - supportsLimitedYUVFormats  : c16@0:8  imp=0x7ff80d43d570
    - supportsLinearTexture2DArray  : c16@0:8  imp=0x7ff80d43dcde
    - supportsLinearTextureFromSharedBuffer  : c16@0:8  imp=0x7ff80d43d5ed
    - supportsLossyCompression  : c16@0:8  imp=0x7ff80d43e3e6
    - supportsMSAADepthResolve  : c16@0:8  imp=0x7ff80d43da08
    - supportsMSAADepthResolveFilter  : c16@0:8  imp=0x7ff80d43da3a
    - supportsMSAAStencilResolve  : c16@0:8  imp=0x7ff80d43da21
    - supportsMSAAStencilResolveFilter  : c16@0:8  imp=0x7ff80d43dd8d
    - supportsMemoryOrderAtomics  : c16@0:8  imp=0x7ff80d43db1b
    - supportsMeshRenderDynamicLibraries  : c16@0:8  imp=0x7ff80d43e463
    - supportsMeshShaders  : c16@0:8  imp=0x7ff80d43e418
    - supportsMeshShadersInICB  : c16@0:8  imp=0x7ff80d43e44a
    - supportsMipLevelsSmallerThanBlockSize  : c16@0:8  imp=0x7ff80d43dbe3
    - supportsMirrorClampToEdgeSamplerMode  : c16@0:8  imp=0x7ff80d43e18e
    - supportsMutableTier1ArgumentBuffers  : c16@0:8  imp=0x7ff80d43d9d6
    - supportsNativeHardwareFP16  : c16@0:8  imp=0x7ff80d43dbb1
    - supportsNonPrivateDepthStencilTextures  : c16@0:8  imp=0x7ff80d43d589
    - supportsNonPrivateMSAATextures  : c16@0:8  imp=0x7ff80d43d5a2
    - supportsNonSquareTileShaders  : c16@0:8  imp=0x7ff80d43dcf7
    - supportsNonUniformThreadgroupSize  : c16@0:8  imp=0x7ff80d43dbfc
    - supportsNonZeroTextureWriteLOD  : c16@0:8  imp=0x7ff80d43d525
    - supportsNorm16BCubicFiltering  : c16@0:8  imp=0x7ff80d43dab7
    - supportsOpenCLTextureWriteSwizzles  : c16@0:8  imp=0x7ff80d43d4a8
    - supportsPacked32TextureBufferWrites  : c16@0:8  imp=0x7ff80d43d8aa
    - supportsPartialRenderMemoryBarrier  : c16@0:8  imp=0x7ff80d43d21e
    - supportsPerPlaneCompression  : c16@0:8  imp=0x7ff80d43e4c7
    - supportsPerformanceStateAssertion  : c16@0:8  imp=0x7ff80d43e52b
    - supportsPipelineLibraries  : c16@0:8  imp=0x7ff80d43d606
    - supportsPlacementHeaps  : c16@0:8  imp=0x7ff80d43d48f
    - supportsPostDepthCoverage  : c16@0:8  imp=0x7ff80d43dbca
    - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ff80d43e049
    - supportsPrimitiveRestartOverride  : c16@0:8  imp=0x7ff80d43d34a
    - supportsPrimitiveType:  : c24@0:8Q16  imp=0x7ff80d4449db
    - supportsProgrammableBlending  : c16@0:8  imp=0x7ff80d43d651
    - supportsProgrammableSamplePositions  : c16@0:8  imp=0x7ff80d43d282
    - supportsPublicXR10Formats  : c16@0:8  imp=0x7ff80d43d82d
    - supportsPullModelInterpolation  : c16@0:8  imp=0x7ff80d43d4c1
    - supportsQuadGroup  : c16@0:8  imp=0x7ff80d43db34
    - supportsQuadReduction  : c16@0:8  imp=0x7ff80d43e350
    - supportsQuadShufflesAndBroadcast  : c16@0:8  imp=0x7ff80d43dc60
    - supportsQueryTextureLOD  : c16@0:8  imp=0x7ff80d43d444
    - supportsRGBA10A2Gamma  : c16@0:8  imp=0x7ff80d43d318
    - supportsRTZRounding  : c16@0:8  imp=0x7ff80d43e23d
    - supportsRasterOrderGroups  : c16@0:8  imp=0x7ff80d43dc93
    - supportsRasterOrderGroupsColorAttachment  : c16@0:8  imp=0x7ff80d43dcac
    - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ff80d4458e7
    - supportsRayTracingAccelerationStructureCPUDeserialization  : c16@0:8  imp=0x7ff80d43e0df
    - supportsRayTracingBuffersFromTables  : c16@0:8  imp=0x7ff80d43e0c6
    - supportsRayTracingCurves  : c16@0:8  imp=0x7ff80d43e143
    - supportsRayTracingDirectIntersectionResultAccess  : c16@0:8  imp=0x7ff80d43e576
    - supportsRayTracingExtendedVertexFormats  : c16@0:8  imp=0x7ff80d43e062
    - supportsRayTracingGPUTableUpdateBuffers  : c16@0:8  imp=0x7ff80d43e12a
    - supportsRayTracingICBs  : c16@0:8  imp=0x7ff80d43e512
    - supportsRayTracingIndirectInstanceAccelerationStructureBuild  : c16@0:8  imp=0x7ff80d43e111
    - supportsRayTracingMatrixLayout  : c16@0:8  imp=0x7ff80d43e55d
    - supportsRayTracingMultiLevelInstancing  : c16@0:8  imp=0x7ff80d43e0f8
    - supportsRayTracingPerComponentMotionInterpolation  : c16@0:8  imp=0x7ff80d43e58f
    - supportsRayTracingPerPrimitiveData  : c16@0:8  imp=0x7ff80d43e094
    - supportsRayTracingTraversalMetrics  : c16@0:8  imp=0x7ff80d43e0ad
    - supportsRaytracing  : c16@0:8  imp=0x7ff80d445b8f
    - supportsRaytracingFromRender  : c16@0:8  imp=0x7ff80d43e030
    - supportsReadWriteBufferArguments  : c16@0:8  imp=0x7ff80d43d972
    - supportsReadWriteTextureArguments  : c16@0:8  imp=0x7ff80d43dc15
    - supportsReadWriteTextureArgumentsTier2  : c16@0:8  imp=0x7ff80d43d250
    - supportsReadWriteTextureCubeArguments  : c16@0:8  imp=0x7ff80d43dc2e
    - supportsRelaxedTextureViewRequirements  : c16@0:8  imp=0x7ff80d43d6e7
    - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ff80d43dfe5
    - supportsRenderMemoryBarrier  : c16@0:8  imp=0x7ff80d43d205
    - supportsRenderPassWithoutRenderTarget  : c16@0:8  imp=0x7ff80d364962
    - supportsRenderTargetTextureRotation  : c16@0:8  imp=0x7ff80d43d733
    - supportsRenderTextureWrites  : c16@0:8  imp=0x7ff80d43db4d
    - supportsRenderToLinearTextures  : c16@0:8  imp=0x7ff80d43d66a
    - supportsResourceDetachBacking  : c16@0:8  imp=0x7ff80d43de0a
    - supportsResourceHeaps  : c16@0:8  imp=0x7ff80d43d878
    - supportsSIMDGroup  : c16@0:8  imp=0x7ff80d43de55
    - supportsSIMDGroupMatrix  : c16@0:8  imp=0x7ff80d43e31e
    - supportsSIMDReduction  : c16@0:8  imp=0x7ff80d43e1a7
    - supportsSIMDShuffleAndFill  : c16@0:8  imp=0x7ff80d43e382
    - supportsSIMDShufflesAndBroadcast  : c16@0:8  imp=0x7ff80d43de87
    - supportsSRGBwrites  : c16@0:8  imp=0x7ff80d43d846
    - supportsSamplerAddressModeClampToHalfBorder  : c16@0:8  imp=0x7ff80d43d2cd
    - supportsSamplerCompareFunction  : c16@0:8  imp=0x7ff80d43d9ef
    - supportsSamplerReductionMode  : c16@0:8  imp=0x7ff80d43d476
    - supportsSeparateDepthStencil  : c16@0:8  imp=0x7ff80d3649a0
    - supportsSeparateVisibilityAndShadingRate  : c16@0:8  imp=0x7ff80d43dd10
    - supportsSetThreadgroupPackingDisabled  : c16@0:8  imp=0x7ff80d43d7e2
    - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ff80d43e15c
    - supportsShaderLODAverage  : c16@0:8  imp=0x7ff80d43d6ce
    - supportsShaderMinLODClamp  : c16@0:8  imp=0x7ff80d43de6e
    - supportsSharedFunctionTables  : c16@0:8  imp=0x7ff80d43e017
    - supportsSharedStorageHeapResources  : c16@0:8  imp=0x7ff80d43d5bb
    - supportsSharedStorageTextures  : c16@0:8  imp=0x7ff80d43d5d4
    - supportsSharedTextureHandles  : c16@0:8  imp=0x7ff80d43d53e
    - supportsSparseDepthAttachments  : c16@0:8  imp=0x7ff80d43e3b4
    - supportsSparseHeaps  : c16@0:8  imp=0x7ff80d43df68
    - supportsSparseTextures  : c16@0:8  imp=0x7ff80d43df4f
    - supportsStackOverflowErrorCode  : c16@0:8  imp=0x7ff80d43e4f9
    - supportsStatefulDynamicLibraries  : c16@0:8  imp=0x7ff80d43dfcc
    - supportsStencilFeedback  : c16@0:8  imp=0x7ff80d43dda6
    - supportsTLS  : c16@0:8  imp=0x7ff80d43d3ae
    - supportsTessellation  : c16@0:8  imp=0x7ff80d43d959
    - supportsTexture2DMultisampleArray  : c16@0:8  imp=0x7ff80d43e1d9
    - supportsTextureCubeArray  : c16@0:8  imp=0x7ff80d43dc47
    - supportsTextureSampleCount:  : c24@0:8Q16  imp=0x7ff80d364865
    - supportsTextureSwizzle  : c16@0:8  imp=0x7ff80d43dae9
    - supportsTextureWriteFPRoundingMode:  : c24@0:8q16  imp=0x7ff80d44108b
    - supportsTextureWriteRoundingMode:  : c24@0:8q16  imp=0x7ff80d441075
    - supportsTileShaders  : c16@0:8  imp=0x7ff80d43db7f
    - supportsUnalignedVertexFetch  : c16@0:8  imp=0x7ff80d43ddd8
    - supportsVariableRateRasterization  : c16@0:8  imp=0x7ff80d43deb9
    - supportsVertexAmplification  : c16@0:8  imp=0x7ff80d43d45d
    - supportsVirtualSubstreams  : c16@0:8  imp=0x7ff80d43e369
    - supportsYCBCRFormats  : c16@0:8  imp=0x7ff80d43ded2
    - supportsYCBCRFormats12  : c16@0:8  imp=0x7ff80d43df04
    - supportsYCBCRFormatsPQ  : c16@0:8  imp=0x7ff80d43deeb
    - supportsYCBCRFormatsXR  : c16@0:8  imp=0x7ff80d43df1d
    - supportsYCBCRPackedFormats12  : c16@0:8  imp=0x7ff80d43e288
    - supportsYCBCRPackedFormatsPQ  : c16@0:8  imp=0x7ff80d43e26f
    - supportsYCBCRPackedFormatsXR  : c16@0:8  imp=0x7ff80d43e2a1
    - targetDeviceArchitecture  : @16@0:8  imp=0x7ff80d43e92e
    - targetDeviceInfo  : r^{MTLTargetDeviceArch=QI*}16@0:8  imp=0x7ff80d43e926
    - unloadShaderCaches  : v16@0:8  imp=0x7ff80d44014d
    - validateDynamicLibrary:state:error:  : c36@0:8@16c24^@28  imp=0x7ff80d4409d0
    - validateDynamicLibraryDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80d440aeb
    - validateDynamicLibraryURL:error:  : c32@0:8@16^@24  imp=0x7ff80d44093b
    - writeMeshShaderEmulatorDataStructureHeader:meshShaderPSO:scalingFactor:  : v40@0:8^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16@24Q32  imp=0x7ff80d44655d
    - _newDescriptorForSharedTexture:  : @24@0:8^{__IOSurface=}16  imp=0x7ff80d43f30b
    - freeVisibleFunctionKey:keySize:  : v32@0:8^v16Q24  imp=0x7ff80d4447c2
    - pipelinePerformanceStatisticsWithTileVariant:compileTimeOutput:  : @32@0:8@16@24  imp=0x7ff80d44485f
    - concurrentQueue  : @16@0:8  imp=0x7ff80d36615a
    - defaultLogState  : @16@0:8  imp=0x7ff80d44745b
    - freeComputeFunctionKey:keySize:  : v32@0:8^v16Q24  imp=0x7ff80d4447ad
    - initWorkarounds  : v16@0:8  imp=0x7ff80d4474e6
    - newDynamicLibraryError:message:  : @32@0:8Q16@24  imp=0x7ff80d4408ce
    - pipelinePerformanceStatisticsWithVertexVariant:fragmentVariant:  : @32@0:8@16@24  imp=0x7ff80d44483f
    - _decrementCommandQueueCount  : v16@0:8  imp=0x7ff80d372d0e
    - _incrementCommandQueueCount  : v16@0:8  imp=0x7ff80d34f2b9
    - _newDynamicLibraryWithDescriptor:computeDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ff80d440c53
    - _purgeDevice  : v16@0:8  imp=0x7ff80d445023
    - _rateLimitQueueCreation  : B16@0:8  imp=0x7ff80d444d3b
    - addCompileTimeStatisticsForBinaryFunction:  : v24@0:8r^{MTLBinaryRequestReply=Q@^{?}@^{?}@^{?}@^{?}@@@^{?}@@}16  imp=0x7ff80d44117c
    - akIOResourceListPool  : @16@0:8  imp=0x7ff80d4457f9
    - allocResidencySet  : @16@0:8  imp=0x7ff80d447453
    - compiler  : @16@0:8  imp=0x7ff80d4443ea
    - computeFunctionKeyWithComputePipelineDescriptor:options:keySize:  : ^v40@0:8@16Q24^Q32  imp=0x7ff80d444782
    - computeResourceBindingIndexRemappingTableWithVariant:  : @24@0:8@16  imp=0x7ff80d44494c
    - computeVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ff80d4447f2
    - deserializeInstanceAccelerationStructureFromBytes:toBuffer:primitiveAccelerationStructures:forAccelerationStructure:  : v48@0:8r^v16@24@32@40  imp=0x7ff80d446074
    - deserializePrimitiveAccelerationStructureFromBytes:toBuffer:forAccelerationStructure:  : v40@0:8r^v16@24@32  imp=0x7ff80d445fef
    - dumpPipelineDescriptorsIfRequested  : v16@0:8  imp=0x7ff80d4407c1
    - fragmentFunctionKeyWithRenderPipelineDescriptor:options:previousStateVariant:fragmentKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ff80d444735
    - fragmentResourceBindingIndexRemappingTableWithVariant:  : @24@0:8@16  imp=0x7ff80d444944
    - fragmentVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ff80d4447fa
    - freeComputeLibraryKey:libraryKeySize:  : v32@0:8^v16Q24  imp=0x7ff80d4447a0
    - freeFragmentFunctionKey:fragmentKeySize:  : v32@0:8^v16Q24  imp=0x7ff80d444753
    - freeMeshFunctionDriverData:meshFunctionDriverDataSize:  : v32@0:8^v16Q24  imp=0x7ff80d444721
    - freeMeshFunctionKey:meshKeySize:  : v32@0:8^v16Q24  imp=0x7ff80d4447e5
    - freeObjectFunctionDriverData:objectFunctionDriverDataSize:  : v32@0:8^v16Q24  imp=0x7ff80d44470d
    - freeObjectFunctionKey:objectKeySize:  : v32@0:8^v16Q24  imp=0x7ff80d4447d8
    - freeTileFunctionKey:keySize:  : v32@0:8^v16Q24  imp=0x7ff80d44477c
    - freeTranslatedDriverCompilerOptions:compilerOptionsSize:  : v32@0:8^*16Q24  imp=0x7ff80d444401
    - freeVertexFunctionDriverData:vertexFunctionDriverDataSize:  : v32@0:8^v16Q24  imp=0x7ff80d4446f9
    - freeVertexFunctionKey:vertexKeySize:  : v32@0:8^v16Q24  imp=0x7ff80d444760
    - getComputeFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ff80d444407
    - getComputeFunctionId:function:compilerOptions:compilerOptionsSize:  : *48@0:8r^v16@24^*32Q40  imp=0x7ff80d44443f
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:forComputeVariant:  : v48@0:8^^Q16^^Q24^Q32@40  imp=0x7ff80d444900
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:forObjectVariant:meshVariant:fragmentVariant:  : v64@0:8^^Q16^^Q24^Q32@40@48@56  imp=0x7ff80d44497c
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:forTileVariant:  : v48@0:8^^Q16^^Q24^Q32@40  imp=0x7ff80d444867
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:forVertexVariant:fragmentVariant:  : v56@0:8^^Q16^^Q24^Q32@40@48  imp=0x7ff80d4448b3
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:stride:forComputeVariant:  : v56@0:8^^Q16^^Q24^Q32^I40@48  imp=0x7ff80d444911
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:stride:forObjectVariant:meshVariant:fragmentVariant:  : v72@0:8^^Q16^^Q24^Q32^I40@48@56@64  imp=0x7ff80d44498d
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:stride:forTileVariant:  : v56@0:8^^Q16^^Q24^Q32^I40@48  imp=0x7ff80d444878
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:stride:forVertexVariant:fragmentVariant:  : v64@0:8^^Q16^^Q24^Q32^I40@48@56  imp=0x7ff80d4448c4
    - getFragmentFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ff80d444417
    - getIntersectionFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ff80d444437
    - getMeshFunctionDriverData:function:compilerOptions:nextStageVariant:driverDataSize:  : ^v56@0:8r^v16@24^*32@40^Q48  imp=0x7ff80d4446e1
    - getMeshFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ff80d444427
    - getObjectFunctionDriverData:function:compilerOptions:nextStageVariant:driverDataSize:  : ^v56@0:8r^v16@24^*32@40^Q48  imp=0x7ff80d4446c9
    - getObjectFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ff80d44441f
    - getVertexFunctionDriverData:function:compilerOptions:nextStageVariant:driverDataSize:  : ^v56@0:8r^v16@24^*32@40^Q48  imp=0x7ff80d4446b1
    - getVertexFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ff80d44440f
    - getVertexFunctionId:compilerOptions:compilerOptionsSize:compiledFragmentVariant:  : *48@0:8r^v16^*24Q32@40  imp=0x7ff80d44469f
    - getVertexFunctionId:function:compilerOptions:compilerOptionsSize:compiledFragmentVariant:  : *56@0:8r^v16@24^*32Q40@48  imp=0x7ff80d44452d
    - getVisibleFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ff80d44442f
    - initDefaultLogState  : v16@0:8  imp=0x7ff80d43e5f3
    - initFeatureQueries  : v16@0:8  imp=0x7ff80d345feb
    - initGPUFamilySupport  : v16@0:8  imp=0x7ff80d34603c
    - initLimits  : v16@0:8  imp=0x7ff80d3452dc
    - initMeshShaderEmulatorPrefixSumKernels  : v16@0:8  imp=0x7ff80d43e698
    - initProgressTracking  : v16@0:8  imp=0x7ff80d43e64d
    - initSerializationPaths  : v16@0:8  imp=0x7ff80d36236e
    - initWithAcceleratorPort:  : @20@0:8I16  imp=0x7ff80d43e5da
    - isCollectingLibraries  : c16@0:8  imp=0x7ff80d362335
    - isCollectingPipelines  : c16@0:8  imp=0x7ff80d3636b9
    - libraryKeyWithComputePipelineDescriptor:options:keySize:  : ^v40@0:8@16Q24^Q32  imp=0x7ff80d444791
    - llvmVersion  : i16@0:8  imp=0x7ff80d4443df
    - meshFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:meshKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ff80d4447d0
    - meshResourceBindingIndexRemappingTableWithVariant:  : @24@0:8@16  imp=0x7ff80d4449d1
    - newComputePipelineWithDescriptor:variant:  : @32@0:8@16@24  imp=0x7ff80d444826
    - newComputePipelineWithDescriptor:variant:errorMessage:  : @40@0:8@16@24^@32  imp=0x7ff80d36cbba
    - newComputeVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ff80d36cb66
    - newFragmentVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ff80d366088
    - newLibraryWithDescriptor:destinationBinaryArchive:error:  : @40@0:8@16@24^@32  imp=0x7ff80d44376f
    - newLibraryWithFunctionArray:error:  : @32@0:8@16^@24  imp=0x7ff80d4475c6
    - newLibraryWithStitchedDescriptor:destinationBinaryArchive:error:  : @40@0:8@16@24^@32  imp=0x7ff80d443483
    - newMeshRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff80d43ff44
    - newMeshVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ff80d44495c
    - newObjectVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ff80d444954
    - newRasterizationRateMapWithScreenSize:layerCount:layers:  : @56@0:8{?=QQQ}16Q40r^@48  imp=0x7ff80d445852
    - newRenderPipelineWithDescriptor:objectVariant:meshVariant:fragmentVariant:errorMessage:  : @56@0:8@16@24@32@40^@48  imp=0x7ff80d444964
    - newRenderPipelineWithDescriptor:vertexVariant:fragmentVariant:  : @40@0:8@16@24@32  imp=0x7ff80d444814
    - newRenderPipelineWithDescriptor:vertexVariant:fragmentVariant:errorMessage:  : @48@0:8@16@24@32^@40  imp=0x7ff80d366380
    - newRenderPipelineWithTileDescriptor:tileVariant:errorMessage:  : @40@0:8@16@24^@32  imp=0x7ff80d44481e
    - newTileVariantWithCompilerOutput:pipelineStatisticsOutput:functionType:  : @40@0:8@16@24Q32  imp=0x7ff80d44480c
    - newTranslatedDriverCompilerOptions:compilerOptionsSize:  : ^*32@0:8@16^Q24  imp=0x7ff80d4443f2
    - newVertexVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ff80d36631e
    - objectFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:objectKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ff80d4447c8
    - objectResourceBindingIndexRemappingTableWithVariant:  : @24@0:8@16  imp=0x7ff80d4449c9
    - optionsForPipelineLibrarySerialization  : Q16@0:8  imp=0x7ff80d44057a
    - pipelineFlagsWithComputeVariant:  : {?=b1b1b1b1b1b59}24@0:8@16  imp=0x7ff80d444837
    - pipelineFlagsWithObjectVariant:meshVariant:fragmentVariant:  : {?=b1b1b1b1b1b1b1b1b1b1b1b53}40@0:8@16@24@32  imp=0x7ff80d44496c
    - pipelineFlagsWithTileVariant:  : {?=b1b1b1b1b1b1b1b1b1b1b1b53}24@0:8@16  imp=0x7ff80d444857
    - pipelineFlagsWithVertexVariant:fragmentVariant:  : {?=b1b1b1b1b1b1b1b1b1b1b1b53}32@0:8@16@24  imp=0x7ff80d44482f
    - pipelinePerformanceStatisticsWithComputeVariant:  : @24@0:8@16  imp=0x7ff80d444847
    - pipelinePerformanceStatisticsWithComputeVariant:compileTimeOutput:  : @32@0:8@16@24  imp=0x7ff80d4448ab
    - pipelinePerformanceStatisticsWithObjectVariant:meshVariant:fragmentVariant:objectCompileTimeOutput:meshCompileTimeOutput:fragmentCompileTimeOutput:  : @64@0:8@16@24@32@40@48@56  imp=0x7ff80d444974
    - pipelinePerformanceStatisticsWithVertexVariant:fragmentVariant:vertexCompileTimeOutput:fragmentCompileTimeOutput:  : @48@0:8@16@24@32@40  imp=0x7ff80d44484f
    - prepareVisibleFunctionRequest:withDescriptor:sync:  : @36@0:8@16@24B32  imp=0x7ff80d4410bc
    - recordBinaryArchiveUsage:  : v24@0:8@16  imp=0x7ff80d446d24
    - registerComputePipelineDescriptor:  : v24@0:8@16  imp=0x7ff80d36c771
    - registerMeshRenderPipelineDescriptor:  : v24@0:8@16  imp=0x7ff80d44052b
    - registerRenderPipelineDescriptor:  : v24@0:8@16  imp=0x7ff80d363652
    - registerTileRenderPipelineDescriptor:  : v24@0:8@16  imp=0x7ff80d4404dc
    - releaseCacheEntry:  : v24@0:8^{MTLLibraryContainer=^{MTLPipelineCollection}Ai{?=[32C]}^{MTLLibraryData}@@@@@}16  imp=0x7ff80d36c33a
    - resolveCounters:withRange:  : @40@0:8@16{_NSRange=QQ}24  imp=0x7ff80d445926
    - serializeMeshRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ff80d43fe6a
    - startCollectingPipelineDescriptorsFromLibrary:filePath:  : v32@0:8@16@24  imp=0x7ff80d4406af
    - tileFunctionKeyWithTilePipelineDescriptor:options:keySize:  : ^v40@0:8@16Q24^Q32  imp=0x7ff80d44476d
    - tileResourceBindingIndexRemappingTableWithVariant:  : @24@0:8@16  imp=0x7ff80d4448a3
    - vertexFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:vertexKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ff80d444744
    - vertexResourceBindingIndexRemappingTableWithVariant:  : @24@0:8@16  imp=0x7ff80d44493c
    - vertexVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ff80d444802
    - visibleFunctionKey:withFunctionDescriptor:keySize:  : ^v40@0:8@16@24^Q32  imp=0x7ff80d4447b3
    - workaroundNewLibraryWithSourceImplicitInvariantPosition  : c16@0:8  imp=0x7ff80d4475ac
    - workaroundNewLibraryWithSourceReplaceFastMathWithRelaxedMath  : c16@0:8  imp=0x7ff80d4475b9
  class methods (4):
    - featureProfile:supportsFeatureSet:  : c32@0:8Q16Q24  imp=0x7ff80d3699a5
    - useNewMaxThreadsPerThreadgroupBehavior  : c16@0:8  imp=0x7ff80d443815
    - useNewPreciseFunctionBehavior  : c16@0:8  imp=0x7ff80d365525
    - useNewPrimitiveRestartBehavior  : c16@0:8  imp=0x7ff80d360155

## _MTLDeviceFeatureQueries : MTLDeviceFeatureQueries

- address: 0x7ff843e166b0  ro: 0x7ff841115ee0
- instance size: 5200  ivar start: 216  flags: 0x10
  ivar _featureInfo : [207{?="name"@"NSString""requirement"q"supported"c}] @ 216 (size 4968)
  ivar isAGX : c @ 5184 (size 1)
  ivar _device : @"<MTLDeviceSPI>" @ 5192 (size 8)
  instance methods (212):
    - initWithDevice:  : @24@0:8@16  imp=0x7ff80d348699
    - validate  : v16@0:8  imp=0x7ff80d34dc48
    - familySupportsCommandBufferJump  : c16@0:8  imp=0x7ff80d4f8b0d
    - familySupportsLimitedYUVFormats  : c16@0:8  imp=0x7ff80d4f6a0f
    - familySupportsPostDepthCoverage  : c16@0:8  imp=0x7ff80d4f77e6
    - familySupportsRasterOrderGroups  : c16@0:8  imp=0x7ff80d4f79e1
    - familySupportsShaderMinLODClamp  : c16@0:8  imp=0x7ff80d4f7dd3
    - nameForFeature:  : @24@0:8q16  imp=0x7ff80d4f8d91
    - familySupports32bpcMSAATextures  : c16@0:8  imp=0x7ff80d4f674e
    - familySupportsCustomBorderColor  : c16@0:8  imp=0x7ff80d4f649a
    - familySupportsPipelineLibraries  : c16@0:8  imp=0x7ff80d4f6b47
    - familySupportsPublicXR10Formats  : c16@0:8  imp=0x7ff80d4f6fff
    - familySupportsRayTracingAccelerationStructureCPUDeserialization  : c16@0:8  imp=0x7ff80d4f8339
    - familySupportsVirtualSubstreams  : c16@0:8  imp=0x7ff80d4f88c0
    - familySupports2DLinearTexArraySPI  : c16@0:8  imp=0x7ff80d4f7b26
    - familySupports32BitFloatFiltering  : c16@0:8  imp=0x7ff80d4f6788
    - familySupports32BitMSAA  : c16@0:8  imp=0x7ff80d4f676b
    - familySupports3DASTCTextures  : c16@0:8  imp=0x7ff80d4f7149
    - familySupports3DBCTextures  : c16@0:8  imp=0x7ff80d4f6554
    - familySupportsASTCHDRTextureCompression  : c16@0:8  imp=0x7ff80d4f7f91
    - familySupportsASTCTextureCompression  : c16@0:8  imp=0x7ff80d4f6f8c
    - familySupportsAlphaYUVFormats  : c16@0:8  imp=0x7ff80d4f7656
    - familySupportsAnisoSampleFix  : c16@0:8  imp=0x7ff80d4f8682
    - familySupportsArgumentBuffers  : c16@0:8  imp=0x7ff80d4f70d7
    - familySupportsArgumentBuffersTier2  : c16@0:8  imp=0x7ff80d4f63cc
    - familySupportsArrayOfSamplers  : c16@0:8  imp=0x7ff80d4f733e
    - familySupportsArrayOfTextures  : c16@0:8  imp=0x7ff80d4f7305
    - familySupportsAtomicFloat  : c16@0:8  imp=0x7ff80d4f89de
    - familySupportsAtomicUlongVoidMinMax  : c16@0:8  imp=0x7ff80d4f8978
    - familySupportsBCTextureCompression  : c16@0:8  imp=0x7ff80d4f6514
    - familySupportsBGR10A2  : c16@0:8  imp=0x7ff80d4f65d1
    - familySupportsBaseVertexInstanceDrawing  : c16@0:8  imp=0x7ff80d4f7221
    - familySupportsBfloat16Buffers  : c16@0:8  imp=0x7ff80d4f8ad4
    - familySupportsBfloat16Format  : c16@0:8  imp=0x7ff80d4f8912
    - familySupportsBinaryArchives  : c16@0:8  imp=0x7ff80d4f6e95
    - familySupportsBinaryLibraries  : c16@0:8  imp=0x7ff80d4f6ece
    - familySupportsBlackOrWhiteSamplerBorderColors  : c16@0:8  imp=0x7ff80d4f8483
    - familySupportsBufferBoundsChecking  : c16@0:8  imp=0x7ff80d4f8758
    - familySupportsBufferPrefetchStatistics  : c16@0:8  imp=0x7ff80d4f69dc
    - familySupportsBufferWithAddressRanges  : c16@0:8  imp=0x7ff80d4f7d34
    - familySupportsBufferWithIOSurface  : c16@0:8  imp=0x7ff80d4f6bb3
    - familySupportsBufferlessClientStorageTexture  : c16@0:8  imp=0x7ff80d4f62fa
    - familySupportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d4f7506
    - familySupportsColorSpaceConversionMatrixSelection  : c16@0:8  imp=0x7ff80d4f8b40
    - familySupportsCombinedMSAAStoreAndResolveAction  : c16@0:8  imp=0x7ff80d4f7377
    - familySupportsCompressedTextureViewSPI  : c16@0:8  imp=0x7ff80d4f6dc9
    - familySupportsComputeCompressedTextureWrite  : c16@0:8  imp=0x7ff80d4f87ee
    - familySupportsComputeMemoryBarrier  : c16@0:8  imp=0x7ff80d4f632d
    - familySupportsConcurrentComputeDispatch  : c16@0:8  imp=0x7ff80d4f796f
    - familySupportsConditionalLoadStore  : c16@0:8  imp=0x7ff80d4f8ba6
    - familySupportsCountingOcclusionQuery  : c16@0:8  imp=0x7ff80d4f71e8
    - familySupportsDeadlineProfile  : c16@0:8  imp=0x7ff80d4f6f07
    - familySupportsDepthClipMode  : c16@0:8  imp=0x7ff80d4f7065
    - familySupportsDepthClipModeClampExtended  : c16@0:8  imp=0x7ff80d4f852e
    - familySupportsDeviceCoherency  : c16@0:8  imp=0x7ff80d4f8d3b
    - familySupportsDevicePartitioning  : c16@0:8  imp=0x7ff80d4f87bb
    - familySupportsDynamicAttributeStride  : c16@0:8  imp=0x7ff80d4f7a54
    - familySupportsDynamicControlPointCount  : c16@0:8  imp=0x7ff80d4f6e2f
    - familySupportsDynamicLibraries  : c16@0:8  imp=0x7ff80d4f8096
    - familySupportsExplicitVisibilityGroups  : c16@0:8  imp=0x7ff80d4f8c64
    - familySupportsExtendedSamplerLODBiasRange  : c16@0:8  imp=0x7ff80d4f8d1c
    - familySupportsExtendedVertexFormats  : c16@0:8  imp=0x7ff80d4f7cdc
    - familySupportsExtendedXR10Formats  : c16@0:8  imp=0x7ff80d4f717c
    - familySupportsExtendedYUVFormats  : c16@0:8  imp=0x7ff80d4f6fcc
    - familySupportsFP32TessFactors  : c16@0:8  imp=0x7ff80d4f7c76
    - familySupportsFastMathInfNaNPropagation  : c16@0:8  imp=0x7ff80d4f6c7f
    - familySupportsFillTexture  : c16@0:8  imp=0x7ff80d4f6f3a
    - familySupportsFixedLinePointFillDepthGradient  : c16@0:8  imp=0x7ff80d4f68fd
    - familySupportsFloat16BCubicFiltering  : c16@0:8  imp=0x7ff80d4f85d9
    - familySupportsFloat16InfNanFiltering  : c16@0:8  imp=0x7ff80d4f860c
    - familySupportsForceSeamsOnCubemaps  : c16@0:8  imp=0x7ff80d4f85a0
    - familySupportsForkJoin  : c16@0:8  imp=0x7ff80d4f8788
    - familySupportsFragmentBufferWrites  : c16@0:8  imp=0x7ff80d4f71af
    - familySupportsFragmentOnlyEncoders  : c16@0:8  imp=0x7ff80d4f6b80
    - familySupportsFunctionPointers  : c16@0:8  imp=0x7ff80d4f8063
    - familySupportsFunctionPointersFromMesh  : c16@0:8  imp=0x7ff80d4f8a3e
    - familySupportsFunctionPointersFromRender  : c16@0:8  imp=0x7ff80d4f813b
    - familySupportsGFXIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d4f74cd
    - familySupportsGPUStatistics  : c16@0:8  imp=0x7ff80d4f6d90
    - familySupportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ff80d4f671b
    - familySupportsGlobalVariableBindings  : c16@0:8  imp=0x7ff80d4f66e8
    - familySupportsGlobalVariableRelocation  : c16@0:8  imp=0x7ff80d4f6637
    - familySupportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ff80d4f6689
    - familySupportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ff80d4f6656
    - familySupportsHeapAccelerationStructureAllocation  : c16@0:8  imp=0x7ff80d4f8246
    - familySupportsHeapWithAddressRanges  : c16@0:8  imp=0x7ff80d4f7d67
    - familySupportsIABHashForTools  : c16@0:8  imp=0x7ff80d4f6e62
    - familySupportsImageBlockSampleCoverageControl  : c16@0:8  imp=0x7ff80d4f7780
    - familySupportsImageBlocks  : c16@0:8  imp=0x7ff80d4f771a
    - familySupportsIndirectDrawAndDispatch  : c16@0:8  imp=0x7ff80d4f725a
    - familySupportsIndirectStageInRegion  : c16@0:8  imp=0x7ff80d4f753f
    - familySupportsIndirectTessellation  : c16@0:8  imp=0x7ff80d4f7bcb
    - familySupportsIndirectTextures  : c16@0:8  imp=0x7ff80d4f7578
    - familySupportsIndirectWritableTextures  : c16@0:8  imp=0x7ff80d4f802a
    - familySupportsInt64  : c16@0:8  imp=0x7ff80d4f68ca
    - familySupportsInterchangeTiled  : c16@0:8  imp=0x7ff80d4f8854
    - familySupportsInvariantVertexPosition  : c16@0:8  imp=0x7ff80d4f6cb8
    - familySupportsLargeFramebufferConfigs  : c16@0:8  imp=0x7ff80d4f645a
    - familySupportsLateEvalEvent  : c16@0:8  imp=0x7ff80d4f693d
    - familySupportsLayeredRendering  : c16@0:8  imp=0x7ff80d4f7b59
    - familySupportsLinearTexture2DArray  : c16@0:8  imp=0x7ff80d4f7a8d
    - familySupportsLinearTextureFromSharedBuffer  : c16@0:8  imp=0x7ff80d4f6b0e
    - familySupportsLossyCompression  : c16@0:8  imp=0x7ff80d4f89ab
    - familySupportsMSAADepthResolve  : c16@0:8  imp=0x7ff80d4f7422
    - familySupportsMSAADepthResolveFilter  : c16@0:8  imp=0x7ff80d4f7494
    - familySupportsMSAAStencilResolve  : c16@0:8  imp=0x7ff80d4f745b
    - familySupportsMSAAStencilResolveFilter  : c16@0:8  imp=0x7ff80d4f7c04
    - familySupportsMemoryOrderAtomics  : c16@0:8  imp=0x7ff80d4f7689
    - familySupportsMemorylessRenderTargets  : c16@0:8  imp=0x7ff80d4f6c4c
    - familySupportsMeshRenderDynamicLibraries  : c16@0:8  imp=0x7ff80d4f8aa4
    - familySupportsMeshShaders  : c16@0:8  imp=0x7ff80d4f8a0e
    - familySupportsMeshShadersInICB  : c16@0:8  imp=0x7ff80d4f8a71
    - familySupportsMipLevelsSmallerThanBlockSize  : c16@0:8  imp=0x7ff80d4f7819
    - familySupportsMirrorClampToEdgeSamplerMode  : c16@0:8  imp=0x7ff80d4f84bc
    - familySupportsMutableTier1ArgumentBuffers  : c16@0:8  imp=0x7ff80d4f73b0
    - familySupportsNativeHardwareFP16  : c16@0:8  imp=0x7ff80d4f77b3
    - familySupportsNonPrivateDepthStencilTextures  : c16@0:8  imp=0x7ff80d4f6a42
    - familySupportsNonPrivateMSAATextures  : c16@0:8  imp=0x7ff80d4f6a75
    - familySupportsNonSquareTileShaders  : c16@0:8  imp=0x7ff80d4f7ac0
    - familySupportsNonUniformThreadgroupSize  : c16@0:8  imp=0x7ff80d4f7852
    - familySupportsNonZeroTextureWriteLOD  : c16@0:8  imp=0x7ff80d4f6970
    - familySupportsNorm16BCubicFiltering  : c16@0:8  imp=0x7ff80d4f75b1
    - familySupportsOpenCLTextureWriteSwizzles  : c16@0:8  imp=0x7ff80d4f685e
    - familySupportsPacked32TextureBufferWrites  : c16@0:8  imp=0x7ff80d4f7110
    - familySupportsPartialRenderMemoryBarrier  : c16@0:8  imp=0x7ff80d4f6399
    - familySupportsPerPlaneCompression  : c16@0:8  imp=0x7ff80d4f8b73
    - familySupportsPerformanceStateAssertion  : c16@0:8  imp=0x7ff80d4f8c31
    - familySupportsPlacementHeaps  : c16@0:8  imp=0x7ff80d4f6841
    - familySupportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ff80d4f81d4
    - familySupportsPrimitiveRestartOverride  : c16@0:8  imp=0x7ff80d4f6604
    - familySupportsProgrammableBlending  : c16@0:8  imp=0x7ff80d4f6be6
    - familySupportsProgrammableSamplePositions  : c16@0:8  imp=0x7ff80d4f643d
    - familySupportsPullModelInterpolation  : c16@0:8  imp=0x7ff80d4f6897
    - familySupportsQuadGroup  : c16@0:8  imp=0x7ff80d4f76a8
    - familySupportsQuadReduction  : c16@0:8  imp=0x7ff80d4f8887
    - familySupportsQuadShufflesAndBroadcast  : c16@0:8  imp=0x7ff80d4f7936
    - familySupportsQueryTextureLOD  : c16@0:8  imp=0x7ff80d4f67a5
    - familySupportsRGBA10A2Gamma  : c16@0:8  imp=0x7ff80d4f6594
    - familySupportsRTZRounding  : c16@0:8  imp=0x7ff80d4f8645
    - familySupportsRasterOrderGroupsColorAttachment  : c16@0:8  imp=0x7ff80d4f7a21
    - familySupportsRayTracingBuffersFromTables  : c16@0:8  imp=0x7ff80d4f8300
    - familySupportsRayTracingCurves  : c16@0:8  imp=0x7ff80d4f8417
    - familySupportsRayTracingDirectIntersectionResultAccess  : c16@0:8  imp=0x7ff80d4f8cb6
    - familySupportsRayTracingExtendedVertexFormats  : c16@0:8  imp=0x7ff80d4f820d
    - familySupportsRayTracingGPUTableUpdateBuffers  : c16@0:8  imp=0x7ff80d4f83de
    - familySupportsRayTracingICBs  : c16@0:8  imp=0x7ff80d4f8bf8
    - familySupportsRayTracingIndirectInstanceAccelerationStructureBuild  : c16@0:8  imp=0x7ff80d4f83a5
    - familySupportsRayTracingMatrixLayout  : c16@0:8  imp=0x7ff80d4f8c83
    - familySupportsRayTracingMultiLevelInstancing  : c16@0:8  imp=0x7ff80d4f836c
    - familySupportsRayTracingPerComponentMotionInterpolation  : c16@0:8  imp=0x7ff80d4f8ce9
    - familySupportsRayTracingPerPrimitiveData  : c16@0:8  imp=0x7ff80d4f827f
    - familySupportsRayTracingTraversalMetrics  : c16@0:8  imp=0x7ff80d4f82b8
    - familySupportsRaytracingFromRender  : c16@0:8  imp=0x7ff80d4f81a1
    - familySupportsReadWriteBufferArguments  : c16@0:8  imp=0x7ff80d4f72cc
    - familySupportsReadWriteTextureArguments  : c16@0:8  imp=0x7ff80d4f788b
    - familySupportsReadWriteTextureArgumentsTier2  : c16@0:8  imp=0x7ff80d4f63f5
    - familySupportsReadWriteTextureCubeArguments  : c16@0:8  imp=0x7ff80d4f78c4
    - familySupportsRelaxedTextureViewRequirements  : c16@0:8  imp=0x7ff80d4f6d24
    - familySupportsRenderDynamicLibraries  : c16@0:8  imp=0x7ff80d4f8108
    - familySupportsRenderMemoryBarrier  : c16@0:8  imp=0x7ff80d4f6366
    - familySupportsRenderPassWithoutRenderTarget  : c16@0:8  imp=0x7ff80d4f79a8
    - familySupportsRenderTargetTextureRotation  : c16@0:8  imp=0x7ff80d4f6dfc
    - familySupportsRenderTextureWrites  : c16@0:8  imp=0x7ff80d4f76e1
    - familySupportsRenderToLinearTextures  : c16@0:8  imp=0x7ff80d4f6c19
    - familySupportsResourceDetachBacking  : c16@0:8  imp=0x7ff80d4f7d15
    - familySupportsResourceHeaps  : c16@0:8  imp=0x7ff80d4f709e
    - familySupportsSIMDGroup  : c16@0:8  imp=0x7ff80d4f7d9a
    - familySupportsSIMDGroupMatrix  : c16@0:8  imp=0x7ff80d4f8821
    - familySupportsSIMDReduction  : c16@0:8  imp=0x7ff80d4f84f5
    - familySupportsSIMDShuffleAndFill  : c16@0:8  imp=0x7ff80d4f88df
    - familySupportsSIMDShufflesAndBroadcast  : c16@0:8  imp=0x7ff80d4f7e0c
    - familySupportsSRGBwrites  : c16@0:8  imp=0x7ff80d4f7032
    - familySupportsSamplerAddressModeClampToHalfBorder  : c16@0:8  imp=0x7ff80d4f64d7
    - familySupportsSamplerCompareFunction  : c16@0:8  imp=0x7ff80d4f73e9
    - familySupportsSamplerReductionMode  : c16@0:8  imp=0x7ff80d4f67fa
    - familySupportsSeparateDepthStencil  : c16@0:8  imp=0x7ff80d4f6d5d
    - familySupportsSeparateVisibilityAndShadingRate  : c16@0:8  imp=0x7ff80d4f7af3
    - familySupportsSetThreadgroupPackingDisabled  : c16@0:8  imp=0x7ff80d4f6f6d
    - familySupportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ff80d4f8450
    - familySupportsShaderLODAverage  : c16@0:8  imp=0x7ff80d4f6cf1
    - familySupportsSharedFunctionTables  : c16@0:8  imp=0x7ff80d4f816e
    - familySupportsSharedStorageHeapResources  : c16@0:8  imp=0x7ff80d4f6aa8
    - familySupportsSharedStorageTextures  : c16@0:8  imp=0x7ff80d4f6adb
    - familySupportsSharedTextureHandles  : c16@0:8  imp=0x7ff80d4f69a3
    - familySupportsSparseDepthAttachments  : c16@0:8  imp=0x7ff80d4f8945
    - familySupportsSparseHeaps  : c16@0:8  imp=0x7ff80d4f7ff7
    - familySupportsSparseTextures  : c16@0:8  imp=0x7ff80d4f7fc4
    - familySupportsStackOverflowErrorCode  : c16@0:8  imp=0x7ff80d4f8bd9
    - familySupportsStatefulDynamicLibraries  : c16@0:8  imp=0x7ff80d4f80cf
    - familySupportsStencilFeedback  : c16@0:8  imp=0x7ff80d4f7c3d
    - familySupportsStreamingCodecSignaling  : c16@0:8  imp=0x7ff80d4f641e
    - familySupportsTLS  : c16@0:8  imp=0x7ff80d4f66c9
    - familySupportsTessellation  : c16@0:8  imp=0x7ff80d4f7293
    - familySupportsTexture2DMultisampleArray  : c16@0:8  imp=0x7ff80d4f8567
    - familySupportsTextureCubeArray  : c16@0:8  imp=0x7ff80d4f78fd
    - familySupportsTextureOutOfBoundsReads  : c16@0:8  imp=0x7ff80d4f75e4
    - familySupportsTextureSwizzle  : c16@0:8  imp=0x7ff80d4f761d
    - familySupportsTileShaders  : c16@0:8  imp=0x7ff80d4f774d
    - familySupportsUnalignedVertexFetch  : c16@0:8  imp=0x7ff80d4f7ca9
    - familySupportsVariableRateRasterization  : c16@0:8  imp=0x7ff80d4f7e7e
    - familySupportsVertexAmplification  : c16@0:8  imp=0x7ff80d4f67d8
    - familySupportsViewportAndScissorArray  : c16@0:8  imp=0x7ff80d4f7b92
    - familySupportsWritableArrayOfTextures  : c16@0:8  imp=0x7ff80d4f7e45
    - familySupportsYCBCRFormats  : c16@0:8  imp=0x7ff80d4f7ec5
    - familySupportsYCBCRFormats12  : c16@0:8  imp=0x7ff80d4f7f2b
    - familySupportsYCBCRFormatsPQ  : c16@0:8  imp=0x7ff80d4f7ef8
    - familySupportsYCBCRFormatsXR  : c16@0:8  imp=0x7ff80d4f7f5e
    - familySupportsYCBCRPackedFormats12  : c16@0:8  imp=0x7ff80d4f86f2
    - familySupportsYCBCRPackedFormatsPQ  : c16@0:8  imp=0x7ff80d4f86bf
    - familySupportsYCBCRPackedFormatsXR  : c16@0:8  imp=0x7ff80d4f8725
    - requirementForFeature:  : q24@0:8q16  imp=0x7ff80d4f8d6e
    - supportForFeature:  : c24@0:8q16  imp=0x7ff80d36497b

## _MTLDeviceNotifier : NSObject

- address: 0x7ff843e10210  ro: 0x7ff8410fadc0
- instance size: 16  ivar start: 8  flags: 0x10
  ivar _handler : @? @ 8 (size 8)
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ff80d45afe3
    - initWithHandler:  : @24@0:8@?16  imp=0x7ff80d36fa99
    - deviceWasAdded:  : v24@0:8@16  imp=0x7ff80d45af8f
    - deviceRemovalRequested:  : v24@0:8@16  imp=0x7ff80d45afab
    - deviceWasRemoved:  : v24@0:8@16  imp=0x7ff80d45afc7

## _MTLDynamicLibrary : _MTLObjectWithLabel

- address: 0x7ff843e13e60  ro: 0x7ff8410f1670
- instance size: 49  ivar start: 24  flags: 0x0
  ivar _libraryPath : @"NSString" @ 24 (size 8)
  ivar _container : @"MTLDynamicLibraryContainer" @ 32 (size 8)
  ivar _relocations : @"NSArray" @ 40 (size 8)
  ivar _shaderValidationEnabled : c @ 48 (size 1)
  property relocations : T@"NSArray",C,N,V_relocations
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",&,N
  property shaderValidationEnabled : Tc,R,N,V_shaderValidationEnabled
  property binaryData : T@"NSObject<OS_dispatch_data>",R
  property reflectionData : T@"NSObject<OS_dispatch_data>",R
  property exportedFunctions : T@"NSArray",R
  property exportedVariables : T@"NSArray",R
  property importedSymbols : T@"NSArray",R
  property importedLibraries : T@"NSArray",R
  property libraryPath : T@"NSString",R,V_libraryPath
  property libraryUUID : Tr^{?=[32C]},R
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property installName : T@"NSString",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (25):
    - dealloc  : v16@0:8  imp=0x7ff80d4057e3
    - description  : @16@0:8  imp=0x7ff80d4059b8
    - container  : @16@0:8  imp=0x7ff80d4059ff
    - libraryPath  : @16@0:8  imp=0x7ff80d405a52
    - importedSymbols  : @16@0:8  imp=0x7ff80d4045ec
    - setRelocations:  : v24@0:8@16  imp=0x7ff80d405a74
    - binaryData  : @16@0:8  imp=0x7ff80d404590
    - debugInstrumentationData  : @16@0:8  imp=0x7ff80d40462b
    - device  : @16@0:8  imp=0x7ff80d40457b
    - exportedFunctions  : @16@0:8  imp=0x7ff80d4045c2
    - exportedVariables  : @16@0:8  imp=0x7ff80d4045d7
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d405849
    - importedLibraries  : @16@0:8  imp=0x7ff80d404601
    - installName  : @16@0:8  imp=0x7ff80d404616
    - libraryUUID  : r^{?=[32C]}16@0:8  imp=0x7ff80d4059cc
    - reflectionData  : @16@0:8  imp=0x7ff80d4045a5
    - relocations  : @16@0:8  imp=0x7ff80d405a63
    - serializeToURL:error:  : c32@0:8@16^@24  imp=0x7ff80d405a10
    - serializeToURL:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d405a35
    - setDebugInstrumentationData:  : v24@0:8@16  imp=0x7ff80d404643
    - shaderValidationEnabled  : c16@0:8  imp=0x7ff80d405a85
    - airData  : @16@0:8  imp=0x7ff80d4059e2
    - initWithLibrary:binaryData:device:error:  : @48@0:8@16@24@32^@40  imp=0x7ff80d40467d
    - initWithURL:device:error:  : @40@0:8@16@24^@32  imp=0x7ff80d40476e
    - initWithURL:device:options:error:  : @48@0:8@16@24Q32^@40  imp=0x7ff80d404786
  class methods (1):
    - dynamicLibraryTypeAtURL:device:error:  : I40@0:8@16@24^@32  imp=0x7ff80d404889

## _MTLFence : _MTLObjectWithLabel

- address: 0x7ff843e14e28  ro: 0x7ff8410fde28
- instance size: 20  ivar start: 20  flags: 0x0

## _MTLFunction : _MTLObjectWithLabel

- address: 0x7ff843e119f8  ro: 0x7ff841103e58
- instance size: 208  ivar start: 24  flags: 0x0
  ivar _device : @"<MTLDevice>" @ 24 (size 8)
  ivar _functionType : Q @ 32 (size 8)
  ivar _name : @"NSString" @ 40 (size 8)
  ivar _libraryData : ^v @ 48 (size 8)
  ivar _vendorPrivate : @ @ 56 (size 8)
  ivar _vertexAttributes : @"NSArray" @ 64 (size 8)
  ivar _functionConstants : @"NSArray" @ 72 (size 8)
  ivar _functionConstantDictionary : @"NSDictionary" @ 80 (size 8)
  ivar _options : Q @ 88 (size 8)
  ivar _precompiledOutput : @"NSObject<OS_dispatch_data>" @ 96 (size 8)
  ivar _debugInstrumentationData : @"MTLDebugInstrumentationData" @ 104 (size 8)
  ivar _returnType : @"MTLType" @ 112 (size 8)
  ivar _arguments : @"NSArray" @ 120 (size 8)
  ivar _bindings : @"NSArray" @ 128 (size 8)
  ivar _unpackedFilePath : @"NSString" @ 136 (size 8)
  ivar _functionConstantSpecializationHash : {?="key"[32C]} @ 144 (size 32)
  ivar _relocations : @"NSArray" @ 176 (size 8)
  ivar _reflectionData : @"NSObject<OS_dispatch_data>" @ 184 (size 8)
  ivar _importedSymbols : @"NSArray" @ 192 (size 8)
  ivar _importedLibraries : @"NSArray" @ 200 (size 8)
  property device : T@"<MTLDevice>",R,V_device
  property functionType : TQ,R,V_functionType
  property name : T@"NSString",R,V_name
  property libraryData : T^v,R,V_libraryData
  property importedSymbols : T@"NSArray",R,V_importedSymbols
  property importedLibraries : T@"NSArray",R,V_importedLibraries
  property filePath : T@"NSString",C,D
  property lineNumber : Tq,D
  property unpackedFilePath : T@"NSString",C,V_unpackedFilePath
  property bitcodeType : TC,D,N
  property pluginData : T@"NSData",D
  property vendorPrivate : T@,R,V_vendorPrivate
  property bitCodeOffset : TQ,R,D
  property renderTargetArrayIndexType : TQ,R,D
  property vertexAttributes : T@"NSArray",D
  property returnType : T@"MTLType",D
  property arguments : T@"NSArray",D
  property functionConstants : T@"NSArray",D
  property functionInputs : T@"NSObject<OS_dispatch_data>",R,D
  property needsFunctionConstantValues : Tc,R,D
  property label : T@"NSString",C,D
  property options : TQ,R,V_options
  property precompiledOutput : T@"NSObject<OS_dispatch_data>",D
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",&,N,V_debugInstrumentationData
  property bindings : T@"NSArray",R,D
  property functionHandle : T@"<MTLFunctionHandle>",R,N
  property relocations : T@"NSArray",C,D,N
  property patchType : TQ,R,D
  property patchControlPointCount : Tq,R,D
  property stageInputAttributes : T@"NSArray",R,D
  property functionConstantsDictionary : T@"NSDictionary",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (36):
    - dealloc  : v16@0:8  imp=0x7ff80d36d084
    - description  : @16@0:8  imp=0x7ff80d498063
    - name  : @16@0:8  imp=0x7ff80d365a4f
    - importedSymbols  : @16@0:8  imp=0x7ff80d49873c
    - options  : Q16@0:8  imp=0x7ff80d498709
    - bitCodeHash  : r^{?=[32C]}16@0:8  imp=0x7ff80d497d44
    - bitcodeData  : @16@0:8  imp=0x7ff80d49867f
    - debugInstrumentationData  : @16@0:8  imp=0x7ff80d49871a
    - device  : @16@0:8  imp=0x7ff80d36fb5d
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d497df8
    - functionConstantsDictionary  : @16@0:8  imp=0x7ff80d497dd4
    - functionHandle  : @16@0:8  imp=0x7ff80d4986a9
    - functionType  : Q16@0:8  imp=0x7ff80d3646de
    - importedLibraries  : @16@0:8  imp=0x7ff80d49874d
    - newArgumentEncoderWithBufferIndex:  : @24@0:8Q16  imp=0x7ff80d4983fa
    - newArgumentEncoderWithBufferIndex:pipelineLibrary:  : @32@0:8Q16@24  imp=0x7ff80d498426
    - newArgumentEncoderWithBufferIndex:reflection:  : @32@0:8Q16^@24  imp=0x7ff80d498411
    - newArgumentEncoderWithBufferIndex:reflection:binaryArchives:  : @40@0:8Q16^@24@32  imp=0x7ff80d49848a
    - newArgumentEncoderWithBufferIndex:reflection:pipelineLibrary:  : @40@0:8Q16^@24@32  imp=0x7ff80d49843d
    - newFunctionWithPluginData:bitcodeType:  : @28@0:8@16C24  imp=0x7ff80d497db0
    - reflectionWithOptions:  : @24@0:8Q16  imp=0x7ff80d498077
    - reflectionWithOptions:binaryArchives:  : @32@0:8Q16@24  imp=0x7ff80d49808b
    - reflectionWithOptions:completionHandler:  : v32@0:8Q16@?24  imp=0x7ff80d498366
    - reflectionWithOptions:pipelineLibrary:  : @32@0:8Q16@24  imp=0x7ff80d4981fa
    - setDebugInstrumentationData:  : v24@0:8@16  imp=0x7ff80d49872b
    - unpackedFilePath  : @16@0:8  imp=0x7ff80d4986e2
    - bitCodeFileSize  : Q16@0:8  imp=0x7ff80d497d68
    - functionConstantSpecializationHash  : r^{?=[32C]}16@0:8  imp=0x7ff80d498699
    - functionRef  : I16@0:8  imp=0x7ff80d497d03
    - initWithName:type:libraryData:device:  : @48@0:8@16Q24^v32@40  imp=0x7ff80d362a6c
    - libraryData  : ^v16@0:8  imp=0x7ff80d36b6b0
    - newArgumentEncoderWithBufferIndex:reflection:functionReflection:  : @40@0:8Q16^@24@32  imp=0x7ff80d4984d7
    - requiredLLVMVersion  : I16@0:8  imp=0x7ff80d497d8c
    - setUnpackedFilePath:  : v24@0:8@16  imp=0x7ff80d4986f8
    - setVendorPrivate:  : v24@0:8@16  imp=0x7ff80d497d0b
    - vendorPrivate  : @16@0:8  imp=0x7ff80d4986d1

## _MTLFunctionHandle : NSObject

- address: 0x7ff843e13910  ro: 0x7ff8410ee918
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _functionType : Q @ 8 (size 8)
  ivar _name : @"NSString" @ 16 (size 8)
  ivar _device : @"<MTLDevice>" @ 24 (size 8)
  property functionType : TQ,R
  property name : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ff80d3f84d2
    - name  : @16@0:8  imp=0x7ff80d3f844e
    - device  : @16@0:8  imp=0x7ff80d3f8458
    - functionType  : Q16@0:8  imp=0x7ff80d3f8444
    - initWithFunctionType:name:device:  : @40@0:8Q16@24@32  imp=0x7ff80d3f8462

## _MTLFunctionInternal : _MTLFunction

- address: 0x7ff843e104e0  ro: 0x7ff841104050
- instance size: 432  ivar start: 208  flags: 0x14
  ivar _functionData : {MTLFunctionData="bitCodeOffset"Q"bitCodeFileSize"Q"publicArgumentsOffset"Q"privateArgumentsOffset"Q"sourceArchiveOffset"Q"reflectionDataOffset"Q"airMajorVersion"S"airMinorVersion"S"languageMajorVersion"S"languageMinorVersion"S"bitcodeHash"{?="key"[32C]}"bitcodeType"C"pluginData"@"NSData""renderTargetArrayIndexType"C"patchType"b2"controlPointCount"b6"functionInputs"@"NSObject<OS_dispatch_data>""baseFunctionHash"{?="key"[32C]}"airScript"@"NSObject<OS_dispatch_data>"} @ 208 (size 160)
  ivar _publicMetadataInitialized : C @ 368 (size 1)
  ivar _privateMetadataInitialized : C @ 369 (size 1)
  ivar _sourceArchiveMetadataInitialized : C @ 370 (size 1)
  ivar _stitchableFunctionMetadataInitialized : C @ 371 (size 1)
  ivar _programObject : ^v @ 376 (size 8)
  ivar _filePath : @"NSString" @ 384 (size 8)
  ivar _lineNumber : q @ 392 (size 8)
  ivar _inheritedLibraryPath : @"NSString" @ 400 (size 8)
  ivar _functionQueue : @"NSObject<OS_dispatch_queue>" @ 408 (size 8)
  ivar _trackingData : {shared_ptr<TrackingData>="__ptr_"^{TrackingData}"__cntrl_"^{__shared_weak_count}} @ 416 (size 16)
  instance methods (67):
    - dealloc  : v16@0:8  imp=0x7ff80d36ce17
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d49ad9d
    - arguments  : @16@0:8  imp=0x7ff80d36f3dd
    - .cxx_construct  : @16@0:8  imp=0x7ff80d362a1e
    - setArguments:  : v24@0:8@16  imp=0x7ff80d36f37f
    - importedSymbols  : @16@0:8  imp=0x7ff80d498b62
    - setRelocations:  : v24@0:8@16  imp=0x7ff80d49ad47
    - bindings  : @16@0:8  imp=0x7ff80d498db1
    - bitCodeHash  : r^{?=[32C]}16@0:8  imp=0x7ff80d498eb3
    - bitcodeType  : C16@0:8  imp=0x7ff80d372821
    - filePath  : @16@0:8  imp=0x7ff80d49ab6a
    - functionConstantsDictionary  : @16@0:8  imp=0x7ff80d498ef0
    - functionInputs  : @16@0:8  imp=0x7ff80d365485
    - importedLibraries  : @16@0:8  imp=0x7ff80d498b81
    - lineNumber  : q16@0:8  imp=0x7ff80d49acfd
    - newFunctionWithPluginData:bitcodeType:  : @28@0:8@16C24  imp=0x7ff80d49a968
    - patchControlPointCount  : q16@0:8  imp=0x7ff80d498bbc
    - patchType  : Q16@0:8  imp=0x7ff80d3636e7
    - pluginData  : @16@0:8  imp=0x7ff80d37283c
    - precompiledOutput  : @16@0:8  imp=0x7ff80d498e0e
    - reflectionData  : @16@0:8  imp=0x7ff80d498a23
    - relocations  : @16@0:8  imp=0x7ff80d49ad8c
    - renderTargetArrayIndexType  : Q16@0:8  imp=0x7ff80d3649c3
    - returnType  : @16@0:8  imp=0x7ff80d36eebb
    - setFilePath:  : v24@0:8@16  imp=0x7ff80d49ab25
    - setPluginData:  : v24@0:8@16  imp=0x7ff80d498bae
    - stageInputAttributes  : @16@0:8  imp=0x7ff80d498e1f
    - unpackedFilePath  : @16@0:8  imp=0x7ff80d49acb6
    - vertexAttributes  : @16@0:8  imp=0x7ff80d364f56
    - setOptions:  : v24@0:8Q16  imp=0x7ff80d4990ce
    - setReturnType:  : v24@0:8@16  imp=0x7ff80d36f2bd
    - bitCodeFileSize  : Q16@0:8  imp=0x7ff80d372859
    - setBitcodeType:  : v20@0:8C16  imp=0x7ff80d498ba3
    - specializedFunctionTrackingData  : ^{SpecializedFunctionTrackingData=^^?@@}16@0:8  imp=0x7ff80d498ae4
    - airScript  : @16@0:8  imp=0x7ff80d498a0e
    - baseFunctionHash  : {?=[32C]}16@0:8  imp=0x7ff80d498aaa
    - bitCodeOffset  : Q16@0:8  imp=0x7ff80d36b6d0
    - bitcodeDataInternal  : @16@0:8  imp=0x7ff80d49883b
    - functionConstants  : @16@0:8  imp=0x7ff80d36373d
    - functionData  : r^{MTLFunctionData=QQQQQQSSSS{?=[32C]}C@Cb2b6@{?=[32C]}@}16@0:8  imp=0x7ff80d365a32
    - inheritedLibraryPath  : @16@0:8  imp=0x7ff80d498b46
    - initWithName:type:libraryData:functionData:device:  : @56@0:8@16Q24^v32^{MTLFunctionData=QQQQQQSSSS{?=[32C]}C@Cb2b6@{?=[32C]}@}40@48  imp=0x7ff80d362a4e
    - initWithName:type:libraryData:functionData:inheritedLibraryPath:device:  : @64@0:8@16Q24^v32^{MTLFunctionData=QQQQQQSSSS{?=[32C]}C@Cb2b6@{?=[32C]}@}40@48@56  imp=0x7ff80d49876a
    - initializePrivateMetadata  : v16@0:8  imp=0x7ff80d49aaac
    - initializePublicMetadata  : v16@0:8  imp=0x7ff80d363783
    - initializeSourceArchive  : v16@0:8  imp=0x7ff80d49abb0
    - initializeStitchableFunctionMetadata  : v16@0:8  imp=0x7ff80d498bef
    - needsFunctionConstantValues  : c16@0:8  imp=0x7ff80d36370a
    - newSpecializedFunctionWithDescriptor:destinationArchive:functionCache:error:  : @48@0:8@16@24@32^@40  imp=0x7ff80d49a783
    - newSpecializedFunctionWithDescriptor:destinationArchive:functionCache:sync:completionHandler:  : v52@0:8@16@24@32B40@?44  imp=0x7ff80d49946c
    - programObject  : ^v16@0:8  imp=0x7ff80d36549c
    - requiredLLVMVersion  : I16@0:8  imp=0x7ff80d3728ab
    - setFunctionConstantSpecializationHash:  : v24@0:8r^{?=[32C]}16  imp=0x7ff80d498ec7
    - setFunctionConstants:  : v24@0:8@16  imp=0x7ff80d36e685
    - setLineNumber:  : v24@0:8q16  imp=0x7ff80d36be2c
    - setPrecompiledOutput:  : v24@0:8@16  imp=0x7ff80d498dc3
    - setSourceArchiveOffset:  : v24@0:8Q16  imp=0x7ff80d362bfc
    - setStageInputAttributes:  : v24@0:8@16  imp=0x7ff80d498e6c
    - setTrackingData:  : v32@0:8{shared_ptr<TrackingData>=^{TrackingData}^{__shared_weak_count}}16  imp=0x7ff80d498ace
    - setUnpackedFilePath:  : v24@0:8@16  imp=0x7ff80d49ac71
    - setVertexAttributes:  : v24@0:8@16  imp=0x7ff80d36480f
    - sourceArchiveOffset  : Q16@0:8  imp=0x7ff80d362bea
    - specializationAirScript  : @16@0:8  imp=0x7ff80d4988f8
    - specializedFunctionHash:requestData:airScript:constants:specializedName:privateFunctions:completionHandler:  : B72@0:8^{?=[32C]}16^@24^@32@40@48@56@?64  imp=0x7ff80d4990df
    - stitchedLibraryTrackingData  : ^v16@0:8  imp=0x7ff80d498b15
    - stitchingAirScript  : @16@0:8  imp=0x7ff80d498983
    - storeTrackingDataWithDescriptor:function:variantHash:  : v40@0:8@16@24r^{?=[32C]}32  imp=0x7ff80d499296

## _MTLFunctionLogDebugLocation : NSObject

- address: 0x7ff843e12d80  ro: 0x7ff8410e6350
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _debugLocation : @"MTLDebugLocation" @ 8 (size 8)
  ivar _URL : @"NSURL" @ 16 (size 8)
  property functionName : T@"NSString",R
  property URL : T@"NSURL",R,V_URL
  property line : TQ,R
  property column : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ff80d382a73
    - description  : @16@0:8  imp=0x7ff80d382b1e
    - URL  : @16@0:8  imp=0x7ff80d382bbe
    - functionName  : @16@0:8  imp=0x7ff80d382abd
    - initWithDebugLocation:  : @24@0:8@16  imp=0x7ff80d3829dc
    - column  : Q16@0:8  imp=0x7ff80d382b05
    - line  : Q16@0:8  imp=0x7ff80d382aec

## _MTLHeap : _MTLAllocation

- address: 0x7ff843e14f90  ro: 0x7ff8410ff1d0
- instance size: 56  ivar start: 32  flags: 0x0
  ivar _heapResourceOptions : Q @ 32 (size 8)
  ivar _heapType : q @ 40 (size 8)
  ivar _gpuAddress : Q @ 48 (size 8)
  property type : Tq,R
  property cpuCacheMode : TQ,R
  property storageMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
  property memoryPoolId : TQ,R
  property allocatedSize : TQ,R
  property gpuAddress : TQ,R,N,V_gpuAddress
  instance methods (25):
    - description  : @16@0:8  imp=0x7ff80d481354
    - init  : @16@0:8  imp=0x7ff80d480edd
    - type  : q16@0:8  imp=0x7ff80d480f96
    - resourceOptions  : Q16@0:8  imp=0x7ff80d481001
    - allocatedSize  : Q16@0:8  imp=0x7ff80d480fd1
    - cpuCacheMode  : Q16@0:8  imp=0x7ff80d480fa7
    - detachBacking  : c16@0:8  imp=0x7ff80d4813f8
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d48107a
    - gpuAddress  : Q16@0:8  imp=0x7ff80d481425
    - hazardTrackingMode  : Q16@0:8  imp=0x7ff80d480fe3
    - memoryPoolId  : Q16@0:8  imp=0x7ff80d481072
    - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff80d481380
    - newAccelerationStructureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff80d4813b0
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff80d481368
    - newAccelerationStructureWithSize:offset:  : @32@0:8Q16Q24  imp=0x7ff80d481398
    - newAccelerationStructureWithSize:offset:resourceIndex:  : @40@0:8Q16Q24Q32  imp=0x7ff80d4813e0
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff80d4813c8
    - newBufferWithLength:options:offset:  : @40@0:8Q16Q24Q32  imp=0x7ff80d480f72
    - newTextureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff80d480f84
    - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ff80d48140d
    - storageMode  : Q16@0:8  imp=0x7ff80d480fbb
    - unfilteredResourceOptions  : Q16@0:8  imp=0x7ff80d481061
    - initWithType:options:  : @32@0:8q16Q24  imp=0x7ff80d480ef3
    - newBufferWithLength:options:atOffset:  : @40@0:8Q16Q24Q32  imp=0x7ff80d480f4e
    - newTextureWithDescriptor:atOffset:  : @32@0:8@16Q24  imp=0x7ff80d480f60

## _MTLIOAccelMTLEvent : IOAccelMTLEvent

- address: 0x7ff843e12a10  ro: 0x7ff8410e47f8
- instance size: 69  ivar start: 40  flags: 0x10
  ivar _device : @"MTLIOAccelDevice<MTLDevice>" @ 40 (size 8)
  ivar _labelTraceID : Q @ 48 (size 8)
  ivar _label : @"NSString" @ 56 (size 8)
  ivar _labelLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 64 (size 4)
  ivar _enableBarrier : c @ 68 (size 1)
  property device : T@"<MTLDevice>",R,V_device
  property label : T@"NSString",C,D
  property enableBarrier : Tc,N,V_enableBarrier
  property supportsRollback : Tc,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff80d37a912
    - initWithDevice:  : @24@0:8@16  imp=0x7ff80d37a86f
    - device  : @16@0:8  imp=0x7ff80d37aa83
    - enableBarrier  : c16@0:8  imp=0x7ff80d37aa94
    - label  : @16@0:8  imp=0x7ff80d37a9aa
    - setEnableBarrier:  : v20@0:8c16  imp=0x7ff80d37aaa5
    - setLabel:  : v24@0:8@16  imp=0x7ff80d37a9c4
    - initWithDevice:options:  : @32@0:8@16q24  imp=0x7ff80d37a883
    - retainedLabel  : @16@0:8  imp=0x7ff80d37a96a

## _MTLIOCommandBuffer : _MTLObjectWithLabel

- address: 0x7ff843e12ab0  ro: 0x7ff8410e5028
- instance size: 296  ivar start: 24  flags: 0x4
  ivar _currentStagingBuffer : @"<MTLIOScratchBuffer>" @ 24 (size 8)
  ivar _currentStagingBufferRemainingBytes : Q @ 32 (size 8)
  ivar _currentStagingBufferOffset : Q @ 40 (size 8)
  ivar _resourceList : @"MTLResourceList" @ 48 (size 8)
  ivar _retained : c @ 56 (size 1)
  ivar _enqueued : c @ 57 (size 1)
  ivar _labelTraceID : Q @ 64 (size 8)
  ivar _status : q @ 72 (size 8)
  ivar _queue : @"_MTLIOCommandQueue" @ 80 (size 8)
  ivar commandList : ^{MTLIOCommandList=^{MTLIOCommand}QQQI{os_unfair_lock_s=I}BBB@@@@} @ 88 (size 8)
  ivar _completedDispatchList : ^{MTLIODispatch=^{MTLIODispatch}@?} @ 96 (size 8)
  ivar _completedDispatchListTail : ^{MTLIODispatch=^{MTLIODispatch}@?} @ 104 (size 8)
  ivar _completedCallbacksDone : B @ 112 (size 1)
  ivar _mutex : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 120 (size 64)
  ivar _cond : {_opaque_pthread_cond_t="__sig"q"__opaque"[40c]} @ 184 (size 48)
  ivar _pendingCommands : I @ 232 (size 4)
  ivar _activeScratchBuffers : {vector<id<MTLIOScratchBuffer>, std::allocator<id<MTLIOScratchBuffer>>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<id<MTLIOScratchBuffer> *, std::allocator<id<MTLIOScratchBuffer>>>="__value_"^@}} @ 240 (size 24)
  ivar _poolScratchBuffers : {vector<id<MTLIOScratchBuffer>, std::allocator<id<MTLIOScratchBuffer>>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<id<MTLIOScratchBuffer> *, std::allocator<id<MTLIOScratchBuffer>>>="__value_"^@}} @ 264 (size 24)
  ivar error : @"NSError" @ 288 (size 8)
  property globalTraceObjectID : TQ,R,N
  property label : T@"NSString",C
  property status : Tq,R,V_status
  property error : T@"NSError",R,Verror
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (34):
    - dealloc  : v16@0:8  imp=0x7ff80d37c8db
    - .cxx_destruct  : v16@0:8  imp=0x7ff80d37cc78
    - error  : @16@0:8  imp=0x7ff80d37cc67
    - .cxx_construct  : @16@0:8  imp=0x7ff80d37ccc2
    - enqueue  : v16@0:8  imp=0x7ff80d37c5bd
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff80d37c897
    - barrier  : v16@0:8  imp=0x7ff80d37c806
    - addBarrier  : v16@0:8  imp=0x7ff80d37c818
    - addCompletedHandler:  : v24@0:8@?16  imp=0x7ff80d37b549
    - commit  : v16@0:8  imp=0x7ff80d37c517
    - copyStatusToBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff80d37c40c
    - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ff80d37b7fc
    - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff80d37b73f
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d37c9a7
    - isCommitted  : B16@0:8  imp=0x7ff80d37b52d
    - loadBuffer:offset:size:handle:handleOffset:  : v56@0:8@16Q24Q32@40Q48  imp=0x7ff80d37bb2a
    - loadBuffer:offset:size:sourceHandle:sourceHandleOffset:  : v56@0:8@16Q24Q32@40Q48  imp=0x7ff80d37bb3c
    - loadBytes:size:sourceHandle:sourceHandleOffset:  : v48@0:8^v16Q24@32Q40  imp=0x7ff80d37b80e
    - loadTexture:slice:level:size:bytesPerRow:bytesPerImage:dstOrigin:handle:handleOffset:  : v120@0:8@16Q24Q32{?=QQQ}40Q64Q72{?=QQQ}80@104Q112  imp=0x7ff80d37bf03
    - loadTexture:slice:level:size:sourceBytesPerRow:sourceBytesPerImage:destinationOrigin:sourceHandle:sourceHandleOffset:  : v120@0:8@16Q24Q32{?=QQQ}40Q64Q72{?=QQQ}80@104Q112  imp=0x7ff80d37bf15
    - popDebugGroup  : v16@0:8  imp=0x7ff80d37c8d5
    - signalEvent:value:  : v32@0:8@16Q24  imp=0x7ff80d37b751
    - status  : q16@0:8  imp=0x7ff80d37cc56
    - tryCancel  : v16@0:8  imp=0x7ff80d37c7d7
    - waitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff80d37b5cb
    - waitUntilCompleted  : v16@0:8  imp=0x7ff80d37c5f0
    - initWithQueue:  : @24@0:8@16  imp=0x7ff80d37b223
    - clearScratchBufferLists  : v16@0:8  imp=0x7ff80d37cc30
    - createCommandListWithResourcePool:  : v24@0:8@16  imp=0x7ff80d37b49b
    - didCompleteWithStatus:  : v24@0:8q16  imp=0x7ff80d37c65b
    - getCommandList  : ^{MTLIOCommandList=^{MTLIOCommand}QQQI{os_unfair_lock_s=I}BBB@@@@}16@0:8  imp=0x7ff80d37c64a
    - getReusableScratchBuffer:  : @24@0:8Q16  imp=0x7ff80d37c9b0
    - initWithQueue:resourceList:retained:  : @36@0:8@16@24c32  imp=0x7ff80d37b2cd
    - reuseActiveScratchBuffers  : v16@0:8  imp=0x7ff80d37cba6

## _MTLIOCommandQueue : _MTLObjectWithLabel

- address: 0x7ff843e15170  ro: 0x7ff8411014d8
- instance size: 392  ivar start: 24  flags: 0x0
  ivar _type : q @ 24 (size 8)
  ivar _priority : q @ 32 (size 8)
  ivar _commitQueue : @"NSObject<OS_dispatch_queue>" @ 40 (size 8)
  ivar _maxWorkerThreads : Q @ 48 (size 8)
  ivar _resourceListPool : @"MTLResourceListPool" @ 56 (size 8)
  ivar _commandBufferSemaphore : @"NSObject<OS_dispatch_semaphore>" @ 64 (size 8)
  ivar cmdCvar : {_opaque_pthread_cond_t="__sig"q"__opaque"[40c]} @ 72 (size 48)
  ivar cmdMutex : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 120 (size 64)
  ivar _followonQueue : @"NSObject<OS_dispatch_queue>" @ 184 (size 8)
  ivar _labelTraceID : Q @ 192 (size 8)
  ivar _device : @"<MTLDevice>" @ 200 (size 8)
  ivar _gpuQueue : @"<MTLCommandQueue>" @ 208 (size 8)
  ivar _gpuEvent : @"<MTLSharedEvent>" @ 216 (size 8)
  ivar _eventSignalListener : @"MTLSharedEventListener" @ 224 (size 8)
  ivar _commandList : {MTLIOCommandQueueCommandList="activeq"{?="tqh_first"^{MTLIOCommandQueueCommand}"tqh_last"^^{MTLIOCommandQueueCommand}}"lock"^{_opaque_pthread_mutex_t}"cond"^{_opaque_pthread_cond_t}"queue"@"_MTLIOCommandQueue""exit"B} @ 232 (size 48)
  ivar _completeQueueMutex : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 280 (size 64)
  ivar _completeQueue : @"NSMutableArray" @ 344 (size 8)
  ivar _scratchBufferAllocator : @"<MTLIOScratchBufferAllocator>" @ 352 (size 8)
  ivar _usesPooledScratchBufferAllocator : c @ 360 (size 1)
  ivar description : @"NSString" @ 368 (size 8)
  ivar superclass : # @ 376 (size 8)
  ivar hash : Q @ 384 (size 8)
  property device : T@"<MTLDevice>",R,V_device
  property gpuQueue : T@"<MTLCommandQueue>",R,V_gpuQueue
  property gpuEvent : T@"<MTLSharedEvent>",R,V_gpuEvent
  property eventSignalListener : T@"MTLSharedEventListener",R,V_eventSignalListener
  property scratchBufferAllocator : T@"<MTLIOScratchBufferAllocator>",R,V_scratchBufferAllocator
  property globalTraceObjectID : TQ,R,N
  property label : T@"NSString",C
  property hash : TQ,R,Vhash
  property superclass : T#,R,Vsuperclass
  property description : T@"NSString",R,C,Vdescription
  property debugDescription : T@"NSString",?,R,C
  instance methods (20):
    - dealloc  : v16@0:8  imp=0x7ff80d484bf3
    - description  : @16@0:8  imp=0x7ff80d484d61
    - hash  : Q16@0:8  imp=0x7ff80d484d88
    - superclass  : #16@0:8  imp=0x7ff80d484d77
    - barrier  : v16@0:8  imp=0x7ff80d484b89
    - commandBuffer  : @16@0:8  imp=0x7ff80d484a03
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ff80d484a4a
    - device  : @16@0:8  imp=0x7ff80d484d99
    - enqueueBarrier  : v16@0:8  imp=0x7ff80d484b36
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d484d58
    - scratchBufferAllocator  : @16@0:8  imp=0x7ff80d484ddd
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ff80d484499
    - commit:  : v24@0:8@16  imp=0x7ff80d484a8e
    - didComplete:withStatus:  : v32@0:8@16q24  imp=0x7ff80d4849a1
    - eventSignalListener  : @16@0:8  imp=0x7ff80d484dcc
    - gpuEvent  : @16@0:8  imp=0x7ff80d484dbb
    - gpuQueue  : @16@0:8  imp=0x7ff80d484daa
    - kickAllocatorCleanupQueue  : v16@0:8  imp=0x7ff80d484bc7
    - launchIOWorkerThreads  : v16@0:8  imp=0x7ff80d4848fa
    - returnActiveScratchBuffersToPool  : v16@0:8  imp=0x7ff80d484b9b

## _MTLIOHandleCompressed : _MTLObjectWithLabel

- address: 0x7ff843e15120  ro: 0x7ff8410ffe30
- instance size: 56  ivar start: 24  flags: 0x0
  ivar _device : @"<MTLDevice>" @ 24 (size 8)
  ivar _fd : i @ 32 (size 4)
  ivar _labelTraceID : Q @ 40 (size 8)
  ivar _handle : ^v @ 48 (size 8)
  property globalTraceObjectID : TQ,R,N
  property vnioID : TI,?,R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (11):
    - dealloc  : v16@0:8  imp=0x7ff80d483680
    - length  : Q16@0:8  imp=0x7ff80d483948
    - decompress:size:offset:stagingBuffer:stagingBufferSize:  : q56@0:8^v16Q24Q32^v40Q48  imp=0x7ff80d483907
    - getHandleOffset:offset:  : Q32@0:8Q16Q24  imp=0x7ff80d4838ec
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d48393f
    - read:size:offset:stagingBuffer:stagingBufferSize:  : q56@0:8^v16Q24Q32^v40Q48  imp=0x7ff80d4836ea
    - read:size:offset:stagingBuffer:stagingBufferSize:needsDecompress:  : q64@0:8^v16Q24Q32^v40Q48*56  imp=0x7ff80d4837ce
    - readIntoStagingBuffer:offset:stagingBuffer:stagingBufferSize:  : ^v48@0:8Q16Q24^v32Q40  imp=0x7ff80d483753
    - readIntoStagingBuffer:offset:stagingBuffer:stagingBufferSize:needsDecompress:  : ^v56@0:8Q16Q24^v32Q40*48  imp=0x7ff80d483840
    - stagingBufferSize:offset:  : Q32@0:8Q16Q24  imp=0x7ff80d4838d1
    - initWithDevice:path:compressionType:error:uncached:  : @52@0:8@16r*24q32^@40c48  imp=0x7ff80d483303

## _MTLIOHandleRaw : _MTLObjectWithLabel

- address: 0x7ff843e150d0  ro: 0x7ff8410ffc88
- instance size: 48  ivar start: 24  flags: 0x0
  ivar _device : @"<MTLDevice>" @ 24 (size 8)
  ivar _fd : i @ 32 (size 4)
  ivar _labelTraceID : Q @ 40 (size 8)
  property globalTraceObjectID : TQ,R,N
  property vnioID : TI,?,R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (11):
    - dealloc  : v16@0:8  imp=0x7ff80d4831b7
    - length  : Q16@0:8  imp=0x7ff80d4832d7
    - decompress:size:offset:stagingBuffer:stagingBufferSize:  : q56@0:8^v16Q24Q32^v40Q48  imp=0x7ff80d4832c5
    - getHandleOffset:offset:  : Q32@0:8Q16Q24  imp=0x7ff80d4832bc
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d4832ce
    - read:size:offset:stagingBuffer:stagingBufferSize:  : q56@0:8^v16Q24Q32^v40Q48  imp=0x7ff80d48320c
    - read:size:offset:stagingBuffer:stagingBufferSize:needsDecompress:  : q64@0:8^v16Q24Q32^v40Q48*56  imp=0x7ff80d483259
    - readIntoStagingBuffer:offset:stagingBuffer:stagingBufferSize:  : ^v48@0:8Q16Q24^v32Q40  imp=0x7ff80d483229
    - readIntoStagingBuffer:offset:stagingBuffer:stagingBufferSize:needsDecompress:  : ^v56@0:8Q16Q24^v32Q40*48  imp=0x7ff80d48327d
    - stagingBufferSize:offset:  : Q32@0:8Q16Q24  imp=0x7ff80d4832b4
    - initWithDevice:path:error:uncached:  : @44@0:8@16r*24^@32c40  imp=0x7ff80d482ecb

## _MTLIOScratchBuffer : NSObject

- address: 0x7ff843e15030  ro: 0x7ff8410ff7a0
- instance size: 16  ivar start: 8  flags: 0x10
  ivar _priv : ^{MTLIOScratchBufferPrivate={?=^{MTLIOScratchBufferPrivate}^^{MTLIOScratchBufferPrivate}}@@QQB} @ 8 (size 8)
  property buffer : T@"<MTLBuffer>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ff80d482511
    - buffer  : @16@0:8  imp=0x7ff80d4824a3
    - init:  : @24@0:8^{MTLIOScratchBufferPrivate={?=^{MTLIOScratchBufferPrivate}^^{MTLIOScratchBufferPrivate}}@@QQB}16  imp=0x7ff80d4824b1

## _MTLIOScratchBufferAllocator : NSObject

- address: 0x7ff843e15080  ro: 0x7ff8410ffa38
- instance size: 166  ivar start: 8  flags: 0x10
  ivar _currentSize : Q @ 8 (size 8)
  ivar _pool_lock : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 16 (size 64)
  ivar _device : @"<MTLDevice>" @ 80 (size 8)
  ivar _activeq : {MTLIOScratchBufferPrivateQueue="tqh_first"^{MTLIOScratchBufferPrivate}"tqh_last"^^{MTLIOScratchBufferPrivate}} @ 88 (size 16)
  ivar _poolq : {MTLIOScratchBufferPrivateQueue="tqh_first"^{MTLIOScratchBufferPrivate}"tqh_last"^^{MTLIOScratchBufferPrivate}} @ 104 (size 16)
  ivar _volatileq : {MTLIOScratchBufferPrivateQueue="tqh_first"^{MTLIOScratchBufferPrivate}"tqh_last"^^{MTLIOScratchBufferPrivate}} @ 120 (size 16)
  ivar _age_to_purge : Q @ 136 (size 8)
  ivar _pool_cleanup_queue : @"NSObject<OS_dispatch_queue>" @ 144 (size 8)
  ivar _pool_cleanup_source : @"NSObject<OS_dispatch_source>" @ 152 (size 8)
  ivar _pool_cleanup_lock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 160 (size 4)
  ivar _pool_cleanup_scheduled : B @ 164 (size 1)
  ivar _pool_cleanup_requested : B @ 165 (size 1)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff80d482d03
    - initWithDevice:  : @24@0:8@16  imp=0x7ff80d482b2f
    - newScratchBufferWithMinimumSize:  : @24@0:8Q16  imp=0x7ff80d482636
    - kickCleanupQueue  : v16@0:8  imp=0x7ff80d48292f
    - returnActiveScratchBuffersToPool  : v16@0:8  imp=0x7ff80d4828b9
    - returnPriv:  : v24@0:8^{MTLIOScratchBufferPrivate={?=^{MTLIOScratchBufferPrivate}^^{MTLIOScratchBufferPrivate}}@@QQB}16  imp=0x7ff80d48257d
    - updateScratchBuffersPurgeability  : c16@0:8  imp=0x7ff80d482a27
    - updateScratchBuffersPurgeabilityHandler  : v16@0:8  imp=0x7ff80d4829ab

## _MTLImageBlockArguments : NSObject

- address: 0x7ff843e13848  ro: 0x7ff8410ee260
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _width : Q @ 8 (size 8)
  ivar _height : Q @ 16 (size 8)
  property width : TQ,N,V_width
  property height : TQ,N,V_height
  instance methods (4):
    - height  : Q16@0:8  imp=0x7ff80d3f6162
    - setHeight:  : v24@0:8Q16  imp=0x7ff80d3f616c
    - setWidth:  : v24@0:8Q16  imp=0x7ff80d3f6158
    - width  : Q16@0:8  imp=0x7ff80d3f614e

## _MTLIndirectArgumentBufferLayout : NSObject

- address: 0x7ff843e11a20  ro: 0x7ff8410eaa98
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _private : ^v @ 8 (size 8)
  property bufferLayoutMatchesFrontEndLayout : Tc,R,D
  property encodedLength : TQ,R,D
  property alignment : TQ,R,D
  property hashValue : TI,R
  property hashOffset : TI,R
  property hashMask : TI,R
  property hashSignature : TI,R
  property device : T@"<MTLDeviceSPI>",R,N
  instance methods (23):
    - dealloc  : v16@0:8  imp=0x7ff80d3d09af
    - init  : @16@0:8  imp=0x7ff80d3d0980
    - alignment  : Q16@0:8  imp=0x7ff80d3d0cc5
    - device  : @16@0:8  imp=0x7ff80d3d0da2
    - encodedLength  : Q16@0:8  imp=0x7ff80d3d0cb8
    - setStructType:withDevice:  : v32@0:8@16@24  imp=0x7ff80d3d0d3a
    - bufferLayoutForResourceAtIndex:  : @24@0:8Q16  imp=0x7ff80d3d0d0b
    - bufferLayoutMatchesFrontEndLayout  : c16@0:8  imp=0x7ff80d3d0cad
    - constantOffsetAtIndex:  : Q24@0:8Q16  imp=0x7ff80d3d0cfe
    - hashMask  : I16@0:8  imp=0x7ff80d3d0ce8
    - hashOffset  : I16@0:8  imp=0x7ff80d3d0cdd
    - hashSignature  : I16@0:8  imp=0x7ff80d3d0cf3
    - hashValue  : I16@0:8  imp=0x7ff80d3d0cd2
    - uniqueIdentifierForComputePipelineAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ff80d3d0a67
    - uniqueIdentifierForIndirectCommandBufferAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ff80d3d0c9b
    - uniqueIdentifierForInstanceAccelerationStructureAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ff80d3d0b8d
    - uniqueIdentifierForIntersectionFunctionTableAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ff80d3d0b06
    - uniqueIdentifierForPrimitiveAccelerationStructureAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ff80d3d0c14
    - uniqueIdentifierForRenderPipelineAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ff80d3d0a4f
    - uniqueIdentifierForSamplerAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ff80d3d0a37
    - uniqueIdentifierForTextureAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ff80d3d0a1f
    - uniqueIdentifierForVisibleFunctionTableAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ff80d3d0a7f
    - virtualAddressForBufferAtIndex:inIndirectArgumentBuffer:atOffset:  : ^v40@0:8Q16@24Q32  imp=0x7ff80d3d0a07

## _MTLIndirectArgumentEncoder : _MTLObjectWithLabel

- address: 0x7ff843e11a48  ro: 0x7ff8410eb028
- instance size: 40  ivar start: 24  flags: 0x0
  ivar _device : @"<MTLDevice>" @ 24 (size 8)
  ivar _layout : @"_MTLIndirectArgumentBufferLayout" @ 32 (size 8)
  property encodedLength : TQ,R,D
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C,D
  property layout : T@"_MTLIndirectArgumentBufferLayout",R,N,V_layout
  property alignment : TQ,R,D
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (30):
    - dealloc  : v16@0:8  imp=0x7ff80d3d0e37
    - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d3d0f68
    - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ff80d3d102e
    - device  : @16@0:8  imp=0x7ff80d3d0daf
    - layout  : @16@0:8  imp=0x7ff80d3d1261
    - newArgumentEncoderForBufferAtIndex:  : @24@0:8Q16  imp=0x7ff80d3d10c2
    - setAccelerationStructure:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d3d1112
    - setArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff80d3d10b0
    - setArgumentBuffer:startOffset:arrayElement:  : v40@0:8@16Q24Q32  imp=0x7ff80d3d105b
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d3d0ea2
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80d3d0ec3
    - setComputePipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d3d0faa
    - setComputePipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d3d0fcb
    - setIndirectCommandBuffer:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d3d0fec
    - setIndirectCommandBuffers:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d3d100d
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d3d11e3
    - setIntersectionFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d3d1237
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d3d11f8
    - setIntersectionFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d3d124c
    - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d3d0f89
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d3d0f26
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d3d0f47
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d3d0ee4
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d3d0f05
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d3d11b9
    - setVisibleFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d3d120d
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d3d11ce
    - setVisibleFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d3d1222
    - initWithLayout:device:  : @32@0:8@16@24  imp=0x7ff80d3d0dc0
    - setIndirectArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff80d3d1052

## _MTLIndirectComputeCommand : NSObject

- address: 0x7ff843e155f8  ro: 0x7ff841107928
- instance size: 8  ivar start: 8  flags: 0x0
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (24):
    - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d4cde31
    - clearBarrier  : v16@0:8  imp=0x7ff80d4cdd2e
    - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff80d4cdcda
    - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff80d4cdcef
    - dispatchThreadgroupsArguments  : @16@0:8  imp=0x7ff80d4cde73
    - dispatchThreadsArguments  : @16@0:8  imp=0x7ff80d4cde8b
    - getCommandType  : Q16@0:8  imp=0x7ff80d4cdea3
    - getImageBlockSize  : @16@0:8  imp=0x7ff80d4cddb0
    - getKernelAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ff80d4cded3
    - getKernelBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80d4cdeeb
    - getKernelBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ff80d4cdebb
    - getOptimizedStatus  : Q16@0:8  imp=0x7ff80d4cde5b
    - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ff80d4cdcc2
    - getStageInRegion  : {?={?=QQQ}{?=QQQ}}16@0:8  imp=0x7ff80d4cdd5b
    - getThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ff80d4cdd43
    - hasBarrier  : c16@0:8  imp=0x7ff80d4cdd98
    - reset  : v16@0:8  imp=0x7ff80d4cddf2
    - setBarrier  : v16@0:8  imp=0x7ff80d4cdd19
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ff80d4cde07
    - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ff80d4cdd04
    - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff80d4cde46
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ff80d4cdddd
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d4cddc8
    - setKernelArgument:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d4cde1c

## _MTLIndirectDispatchThreadgroupsArguments : NSObject

- address: 0x7ff843e137f8  ro: 0x7ff8410ee160
- instance size: 56  ivar start: 8  flags: 0x0
  ivar _threadgroupsPerGrid : {?="width"Q"height"Q"depth"Q} @ 8 (size 24)
  ivar _threadsPerThreadgroup : {?="width"Q"height"Q"depth"Q} @ 32 (size 24)
  property threadgroupsPerGrid : T{?=QQQ},N,V_threadgroupsPerGrid
  property threadsPerThreadgroup : T{?=QQQ},N,V_threadsPerThreadgroup
  instance methods (4):
    - setThreadgroupsPerGrid:  : v40@0:8{?=QQQ}16  imp=0x7ff80d3f610a
    - setThreadsPerThreadgroup:  : v40@0:8{?=QQQ}16  imp=0x7ff80d3f6138
    - threadgroupsPerGrid  : {?=QQQ}16@0:8  imp=0x7ff80d3f60f2
    - threadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ff80d3f6120

## _MTLIndirectDispatchThreadsArguments : NSObject

- address: 0x7ff843e13898  ro: 0x7ff8410ee360
- instance size: 56  ivar start: 8  flags: 0x0
  ivar _threadsPerGrid : {?="width"Q"height"Q"depth"Q} @ 8 (size 24)
  ivar _threadsPerThreadgroup : {?="width"Q"height"Q"depth"Q} @ 32 (size 24)
  property threadsPerGrid : T{?=QQQ},N,V_threadsPerGrid
  property threadsPerThreadgroup : T{?=QQQ},N,V_threadsPerThreadgroup
  instance methods (4):
    - setThreadsPerGrid:  : v40@0:8{?=QQQ}16  imp=0x7ff80d3f618e
    - setThreadsPerThreadgroup:  : v40@0:8{?=QQQ}16  imp=0x7ff80d3f61bc
    - threadsPerGrid  : {?=QQQ}16@0:8  imp=0x7ff80d3f6176
    - threadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ff80d3f61a4

## _MTLIndirectDrawArguments : NSObject

- address: 0x7ff843e135c8  ro: 0x7ff8410ed4e0
- instance size: 48  ivar start: 8  flags: 0x0
  ivar _primitiveType : Q @ 8 (size 8)
  ivar _vertexStart : Q @ 16 (size 8)
  ivar _vertexCount : Q @ 24 (size 8)
  ivar _instanceCount : Q @ 32 (size 8)
  ivar _baseInstance : Q @ 40 (size 8)
  property primitiveType : TQ,N,V_primitiveType
  property vertexStart : TQ,N,V_vertexStart
  property vertexCount : TQ,N,V_vertexCount
  property instanceCount : TQ,N,V_instanceCount
  property baseInstance : TQ,N,V_baseInstance
  instance methods (10):
    - instanceCount  : Q16@0:8  imp=0x7ff80d3f5d1c
    - vertexCount  : Q16@0:8  imp=0x7ff80d3f5d08
    - primitiveType  : Q16@0:8  imp=0x7ff80d3f5ce0
    - setInstanceCount:  : v24@0:8Q16  imp=0x7ff80d3f5d26
    - setVertexCount:  : v24@0:8Q16  imp=0x7ff80d3f5d12
    - setVertexStart:  : v24@0:8Q16  imp=0x7ff80d3f5cfe
    - baseInstance  : Q16@0:8  imp=0x7ff80d3f5d30
    - setBaseInstance:  : v24@0:8Q16  imp=0x7ff80d3f5d3a
    - setPrimitiveType:  : v24@0:8Q16  imp=0x7ff80d3f5cea
    - vertexStart  : Q16@0:8  imp=0x7ff80d3f5cf4

## _MTLIndirectDrawIndexedArguments : NSObject

- address: 0x7ff843e13618  ro: 0x7ff8410ed730
- instance size: 80  ivar start: 8  flags: 0x0
  ivar _primitiveType : Q @ 8 (size 8)
  ivar _indexCount : Q @ 16 (size 8)
  ivar _indexType : Q @ 24 (size 8)
  ivar _indexBufferVirtualAddress : ^v @ 32 (size 8)
  ivar _indexBufferGPUVirtualAddress : Q @ 40 (size 8)
  ivar _indexBufferOffset : Q @ 48 (size 8)
  ivar _instanceCount : Q @ 56 (size 8)
  ivar _baseVertex : Q @ 64 (size 8)
  ivar _baseInstance : Q @ 72 (size 8)
  property primitiveType : TQ,N,V_primitiveType
  property indexCount : TQ,N,V_indexCount
  property indexType : TQ,N,V_indexType
  property indexBufferVirtualAddress : T^v,N
  property indexBufferGPUVirtualAddress : TQ,N,V_indexBufferGPUVirtualAddress
  property indexBufferOffset : TQ,N,V_indexBufferOffset
  property instanceCount : TQ,N,V_instanceCount
  property baseVertex : TQ,N,V_baseVertex
  property baseInstance : TQ,N,V_baseInstance
  instance methods (18):
    - indexBufferOffset  : Q16@0:8  imp=0x7ff80d3f5db0
    - indexType  : Q16@0:8  imp=0x7ff80d3f5d88
    - instanceCount  : Q16@0:8  imp=0x7ff80d3f5dc4
    - primitiveType  : Q16@0:8  imp=0x7ff80d3f5d60
    - setInstanceCount:  : v24@0:8Q16  imp=0x7ff80d3f5dce
    - indexCount  : Q16@0:8  imp=0x7ff80d3f5d74
    - setIndexType:  : v24@0:8Q16  imp=0x7ff80d3f5d92
    - baseInstance  : Q16@0:8  imp=0x7ff80d3f5dec
    - baseVertex  : Q16@0:8  imp=0x7ff80d3f5dd8
    - indexBufferGPUVirtualAddress  : Q16@0:8  imp=0x7ff80d3f5d9c
    - indexBufferVirtualAddress  : ^v16@0:8  imp=0x7ff80d3f5d44
    - setBaseInstance:  : v24@0:8Q16  imp=0x7ff80d3f5df6
    - setBaseVertex:  : v24@0:8Q16  imp=0x7ff80d3f5de2
    - setIndexBufferGPUVirtualAddress:  : v24@0:8Q16  imp=0x7ff80d3f5da6
    - setIndexBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3f5dba
    - setIndexBufferVirtualAddress:  : v24@0:8^v16  imp=0x7ff80d3f5d4e
    - setIndexCount:  : v24@0:8Q16  imp=0x7ff80d3f5d7e
    - setPrimitiveType:  : v24@0:8Q16  imp=0x7ff80d3f5d6a

## _MTLIndirectDrawIndexedPatchesArguments : NSObject

- address: 0x7ff843e136b8  ro: 0x7ff8410edbe0
- instance size: 96  ivar start: 8  flags: 0x0
  ivar _numberOfPatchControlPoints : Q @ 8 (size 8)
  ivar _patchStart : Q @ 16 (size 8)
  ivar _patchCount : Q @ 24 (size 8)
  ivar _patchIndexBufferVirtualAddress : ^v @ 32 (size 8)
  ivar _patchIndexBufferOffset : Q @ 40 (size 8)
  ivar _controlPointIndexBufferVirtualAddress : ^v @ 48 (size 8)
  ivar _controlPointIndexBufferOffset : Q @ 56 (size 8)
  ivar _instanceCount : Q @ 64 (size 8)
  ivar _baseInstance : Q @ 72 (size 8)
  ivar _patchIndexBufferGPUVirtualAddress : Q @ 80 (size 8)
  ivar _controlPointIndexBufferGPUVirtualAddress : Q @ 88 (size 8)
  property numberOfPatchControlPoints : TQ,N,V_numberOfPatchControlPoints
  property patchStart : TQ,N,V_patchStart
  property patchCount : TQ,N,V_patchCount
  property patchIndexBufferVirtualAddress : T^v,N
  property controlPointIndexBufferVirtualAddress : T^v,N
  property patchIndexBufferGPUVirtualAddress : TQ,N,V_patchIndexBufferGPUVirtualAddress
  property controlPointIndexBufferGPUVirtualAddress : TQ,N,V_controlPointIndexBufferGPUVirtualAddress
  property instanceCount : TQ,N,V_instanceCount
  property baseInstance : TQ,N,V_baseInstance
  instance methods (18):
    - instanceCount  : Q16@0:8  imp=0x7ff80d3f5f44
    - setInstanceCount:  : v24@0:8Q16  imp=0x7ff80d3f5f4e
    - baseInstance  : Q16@0:8  imp=0x7ff80d3f5f58
    - controlPointIndexBufferGPUVirtualAddress  : Q16@0:8  imp=0x7ff80d3f5f30
    - controlPointIndexBufferVirtualAddress  : ^v16@0:8  imp=0x7ff80d3f5ec4
    - numberOfPatchControlPoints  : Q16@0:8  imp=0x7ff80d3f5ee0
    - patchCount  : Q16@0:8  imp=0x7ff80d3f5f08
    - patchIndexBufferGPUVirtualAddress  : Q16@0:8  imp=0x7ff80d3f5f1c
    - patchIndexBufferVirtualAddress  : ^v16@0:8  imp=0x7ff80d3f5ea8
    - patchStart  : Q16@0:8  imp=0x7ff80d3f5ef4
    - setBaseInstance:  : v24@0:8Q16  imp=0x7ff80d3f5f62
    - setControlPointIndexBufferGPUVirtualAddress:  : v24@0:8Q16  imp=0x7ff80d3f5f3a
    - setControlPointIndexBufferVirtualAddress:  : v24@0:8^v16  imp=0x7ff80d3f5ece
    - setNumberOfPatchControlPoints:  : v24@0:8Q16  imp=0x7ff80d3f5eea
    - setPatchCount:  : v24@0:8Q16  imp=0x7ff80d3f5f12
    - setPatchIndexBufferGPUVirtualAddress:  : v24@0:8Q16  imp=0x7ff80d3f5f26
    - setPatchIndexBufferVirtualAddress:  : v24@0:8^v16  imp=0x7ff80d3f5eb2
    - setPatchStart:  : v24@0:8Q16  imp=0x7ff80d3f5efe

## _MTLIndirectDrawMeshThreadgroupsArguments : NSObject

- address: 0x7ff843e13708  ro: 0x7ff8410edd70
- instance size: 152  ivar start: 8  flags: 0x0
  ivar threadgroupsPerGrid : {?="width"Q"height"Q"depth"Q} @ 8 (size 24)
  ivar threadsPerObjectThreadgroup : {?="width"Q"height"Q"depth"Q} @ 32 (size 24)
  ivar threadsPerMeshThreadgroup : {?="width"Q"height"Q"depth"Q} @ 56 (size 24)
  ivar _threadgroupsPerGrid : {?="width"Q"height"Q"depth"Q} @ 80 (size 24)
  ivar _threadsPerObjectThreadgroup : {?="width"Q"height"Q"depth"Q} @ 104 (size 24)
  ivar _threadsPerMeshThreadgroup : {?="width"Q"height"Q"depth"Q} @ 128 (size 24)
  property threadgroupsPerGrid : T{?=QQQ},N,V_threadgroupsPerGrid
  property threadsPerObjectThreadgroup : T{?=QQQ},N,V_threadsPerObjectThreadgroup
  property threadsPerMeshThreadgroup : T{?=QQQ},N,V_threadsPerMeshThreadgroup
  instance methods (6):
    - setThreadsPerObjectThreadgroup:  : v40@0:8{?=QQQ}16  imp=0x7ff80d3f5fb2
    - setThreadgroupsPerGrid:  : v40@0:8{?=QQQ}16  imp=0x7ff80d3f5f84
    - setThreadsPerMeshThreadgroup:  : v40@0:8{?=QQQ}16  imp=0x7ff80d3f5fe6
    - threadgroupsPerGrid  : {?=QQQ}16@0:8  imp=0x7ff80d3f5f6c
    - threadsPerMeshThreadgroup  : {?=QQQ}16@0:8  imp=0x7ff80d3f5fc8
    - threadsPerObjectThreadgroup  : {?=QQQ}16@0:8  imp=0x7ff80d3f5f9a

## _MTLIndirectDrawMeshThreadsArguments : NSObject

- address: 0x7ff843e13758  ro: 0x7ff8410edf00
- instance size: 152  ivar start: 8  flags: 0x0
  ivar threadsPerGrid : {?="width"Q"height"Q"depth"Q} @ 8 (size 24)
  ivar threadsPerObjectThreadgroup : {?="width"Q"height"Q"depth"Q} @ 32 (size 24)
  ivar threadsPerMeshThreadgroup : {?="width"Q"height"Q"depth"Q} @ 56 (size 24)
  ivar _threadsPerGrid : {?="width"Q"height"Q"depth"Q} @ 80 (size 24)
  ivar _threadsPerObjectThreadgroup : {?="width"Q"height"Q"depth"Q} @ 104 (size 24)
  ivar _threadsPerMeshThreadgroup : {?="width"Q"height"Q"depth"Q} @ 128 (size 24)
  property threadsPerGrid : T{?=QQQ},N,V_threadsPerGrid
  property threadsPerObjectThreadgroup : T{?=QQQ},N,V_threadsPerObjectThreadgroup
  property threadsPerMeshThreadgroup : T{?=QQQ},N,V_threadsPerMeshThreadgroup
  instance methods (6):
    - setThreadsPerObjectThreadgroup:  : v40@0:8{?=QQQ}16  imp=0x7ff80d3f6048
    - setThreadsPerGrid:  : v40@0:8{?=QQQ}16  imp=0x7ff80d3f601a
    - setThreadsPerMeshThreadgroup:  : v40@0:8{?=QQQ}16  imp=0x7ff80d3f607c
    - threadsPerGrid  : {?=QQQ}16@0:8  imp=0x7ff80d3f6002
    - threadsPerMeshThreadgroup  : {?=QQQ}16@0:8  imp=0x7ff80d3f605e
    - threadsPerObjectThreadgroup  : {?=QQQ}16@0:8  imp=0x7ff80d3f6030

## _MTLIndirectDrawPatchesArguments : NSObject

- address: 0x7ff843e13668  ro: 0x7ff8410ed950
- instance size: 72  ivar start: 8  flags: 0x0
  ivar _numberOfPatchControlPoints : Q @ 8 (size 8)
  ivar _patchStart : Q @ 16 (size 8)
  ivar _patchCount : Q @ 24 (size 8)
  ivar _patchIndexBufferVirtualAddress : ^v @ 32 (size 8)
  ivar _patchIndexBufferGPUVirtualAddress : Q @ 40 (size 8)
  ivar _patchIndexBufferOffset : Q @ 48 (size 8)
  ivar _instanceCount : Q @ 56 (size 8)
  ivar _baseInstance : Q @ 64 (size 8)
  property numberOfPatchControlPoints : TQ,N,V_numberOfPatchControlPoints
  property patchStart : TQ,N,V_patchStart
  property patchCount : TQ,N,V_patchCount
  property patchIndexBufferVirtualAddress : T^v,N
  property patchIndexBufferGPUVirtualAddress : TQ,N,V_patchIndexBufferGPUVirtualAddress
  property patchIndexBufferOffset : TQ,N,V_patchIndexBufferOffset
  property instanceCount : TQ,N,V_instanceCount
  property baseInstance : TQ,N,V_baseInstance
  instance methods (16):
    - instanceCount  : Q16@0:8  imp=0x7ff80d3f5e80
    - setInstanceCount:  : v24@0:8Q16  imp=0x7ff80d3f5e8a
    - baseInstance  : Q16@0:8  imp=0x7ff80d3f5e94
    - numberOfPatchControlPoints  : Q16@0:8  imp=0x7ff80d3f5e1c
    - patchCount  : Q16@0:8  imp=0x7ff80d3f5e44
    - patchIndexBufferGPUVirtualAddress  : Q16@0:8  imp=0x7ff80d3f5e58
    - patchIndexBufferOffset  : Q16@0:8  imp=0x7ff80d3f5e6c
    - patchIndexBufferVirtualAddress  : ^v16@0:8  imp=0x7ff80d3f5e00
    - patchStart  : Q16@0:8  imp=0x7ff80d3f5e30
    - setBaseInstance:  : v24@0:8Q16  imp=0x7ff80d3f5e9e
    - setNumberOfPatchControlPoints:  : v24@0:8Q16  imp=0x7ff80d3f5e26
    - setPatchCount:  : v24@0:8Q16  imp=0x7ff80d3f5e4e
    - setPatchIndexBufferGPUVirtualAddress:  : v24@0:8Q16  imp=0x7ff80d3f5e62
    - setPatchIndexBufferOffset:  : v24@0:8Q16  imp=0x7ff80d3f5e76
    - setPatchIndexBufferVirtualAddress:  : v24@0:8^v16  imp=0x7ff80d3f5e0a
    - setPatchStart:  : v24@0:8Q16  imp=0x7ff80d3f5e3a

## _MTLIndirectRenderCommand : NSObject

- address: 0x7ff843e15418  ro: 0x7ff841104870
- instance size: 8  ivar start: 8  flags: 0x0
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (37):
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d4c5f1c
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d4c5ef2
    - clearBarrier  : v16@0:8  imp=0x7ff80d4c5f5b
    - drawArguments  : @16@0:8  imp=0x7ff80d4c5d5d
    - drawIndexedArguments  : @16@0:8  imp=0x7ff80d4c5d75
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ff80d4c5e35
    - drawIndexedPatchesArguments  : @16@0:8  imp=0x7ff80d4c5da5
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ff80d4c5e5f
    - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff80d4c5f88
    - drawMeshThreadgroupsArguments  : @16@0:8  imp=0x7ff80d4c5dbd
    - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff80d4c5f9d
    - drawMeshThreadsArguments  : @16@0:8  imp=0x7ff80d4c5dd5
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v96@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88  imp=0x7ff80d4c5e74
    - drawPatchesArguments  : @16@0:8  imp=0x7ff80d4c5d8d
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ff80d4c5e9e
    - getCommandType  : Q16@0:8  imp=0x7ff80d4c5d45
    - getFragmentBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80d4c5d03
    - getFragmentBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ff80d4c5cc1
    - getMeshBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80d4c5d2d
    - getObjectBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80d4c5d15
    - getObjectThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ff80d4c5fc7
    - getOptimizedStatus  : Q16@0:8  imp=0x7ff80d4c5e1d
    - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ff80d4c5ded
    - getTessellationFactorArguments  : @16@0:8  imp=0x7ff80d4c5e05
    - getVertexAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ff80d4c5cd9
    - getVertexBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80d4c5cf1
    - getVertexBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ff80d4c5ca9
    - hasBarrier  : c16@0:8  imp=0x7ff80d4c5f70
    - reset  : v16@0:8  imp=0x7ff80d4c5eb3
    - setBarrier  : v16@0:8  imp=0x7ff80d4c5f46
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d4c5ec8
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d4c5f31
    - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d4c5fb2
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff80d4c5edd
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff80d4c5f07
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:tessellationFactorBufferScale:  : v116@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104f112  imp=0x7ff80d4c5e4a
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:tessellationFactorBufferScale:  : v100@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88f96  imp=0x7ff80d4c5e89

## _MTLIndirectTessellationFactorArguments : NSObject

- address: 0x7ff843e137a8  ro: 0x7ff8410ee060
- instance size: 36  ivar start: 8  flags: 0x0
  ivar _virtualAddress : ^v @ 8 (size 8)
  ivar _GPUVirtualAddress : Q @ 16 (size 8)
  ivar _instanceStride : Q @ 24 (size 8)
  ivar _scale : f @ 32 (size 4)
  property virtualAddress : T^v,N
  property GPUVirtualAddress : TQ,N,V_GPUVirtualAddress
  property instanceStride : TQ,N,V_instanceStride
  property scale : Tf,N,V_scale
  instance methods (8):
    - scale  : f16@0:8  imp=0x7ff80d3f60dc
    - setScale:  : v20@0:8f16  imp=0x7ff80d3f60e7
    - virtualAddress  : ^v16@0:8  imp=0x7ff80d3f6098
    - GPUVirtualAddress  : Q16@0:8  imp=0x7ff80d3f60b4
    - instanceStride  : Q16@0:8  imp=0x7ff80d3f60c8
    - setGPUVirtualAddress:  : v24@0:8Q16  imp=0x7ff80d3f60be
    - setInstanceStride:  : v24@0:8Q16  imp=0x7ff80d3f60d2
    - setVirtualAddress:  : v24@0:8^v16  imp=0x7ff80d3f60a2

## _MTLLibrary : _MTLObjectWithLabel

- address: 0x7ff843e11a70  ro: 0x7ff8411034f0
- instance size: 57  ivar start: 24  flags: 0x0
  ivar _device : @"<MTLDevice>" @ 24 (size 8)
  ivar _libraryData : ^v @ 32 (size 8)
  ivar _functionDictionary : @"NSMutableDictionary" @ 40 (size 8)
  ivar _cacheEntry : ^{MTLLibraryContainer=^{MTLPipelineCollection}Ai{?=[32C]}^{MTLLibraryData}@@@@@} @ 48 (size 8)
  ivar _shaderValidationEnabled : c @ 56 (size 1)
  property functionDictionary : T@"NSMutableDictionary",R,&,N,V_functionDictionary
  property label : T@"NSString",C,D
  property device : T@"<MTLDevice>",R,V_device
  property functionNames : T@"NSArray",R,&,D
  property externFunctionNames : T@"NSArray",R,&,D
  property libraryData : T^v,R,V_libraryData
  property cacheEntry : T^{MTLLibraryContainer=^{MTLPipelineCollection}Ai{?=[32C]}^{MTLLibraryData}@@@@@},R,V_cacheEntry
  property overrideTriple : T@"NSString",C,D
  property shaderValidationEnabled : Tc,N,V_shaderValidationEnabled
  property libraryIdentifier : T@"NSUUID",R,C,D
  property variableList : T@"NSArray",R
  property isStub : Tc,R
  property specializedFunctionHashes : T@"NSArray",R,&,D
  property stitchingFunctionHashes : T@"NSArray",R,&,D
  property functionHashes : T@"NSArray",R,&
  property bitcodeData : T@"NSData",R,D
  property type : Tq,R,D
  property installName : T@"NSString",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (49):
    - dealloc  : v16@0:8  imp=0x7ff80d36c294
    - description  : @16@0:8  imp=0x7ff80d497c93
    - type  : q16@0:8  imp=0x7ff80d4920b0
    - bitcodeData  : @16@0:8  imp=0x7ff80d4910b8
    - device  : @16@0:8  imp=0x7ff80d36f4b7
    - externFunctionNames  : @16@0:8  imp=0x7ff80d36a376
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d497ada
    - functionNames  : @16@0:8  imp=0x7ff80d491016
    - installName  : @16@0:8  imp=0x7ff80d4920c9
    - libraryIdentifier  : @16@0:8  imp=0x7ff80d491000
    - newExternFunctionWithName:  : @24@0:8@16  imp=0x7ff80d36a575
    - newFunctionWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d491856
    - newFunctionWithDescriptor:destinationArchive:error:  : @40@0:8@16@24^@32  imp=0x7ff80d491a5a
    - newFunctionWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d491a43
    - newFunctionWithName:  : @24@0:8@16  imp=0x7ff80d362503
    - newFunctionWithName:constantValues:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff80d49147a
    - newFunctionWithName:constantValues:error:  : @40@0:8@16@24^@32  imp=0x7ff80d36bebf
    - newFunctionWithName:constantValues:functionCache:error:  : @48@0:8@16@24@32^@40  imp=0x7ff80d36beef
    - newFunctionWithName:constantValues:pipelineLibrary:completionHandler:  : v48@0:8@16@24@32@?40  imp=0x7ff80d4914a1
    - newFunctionWithName:constantValues:pipelineLibrary:error:  : @48@0:8@16@24@32^@40  imp=0x7ff80d491374
    - newIntersectionFunctionWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d491c41
    - newIntersectionFunctionWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d491c53
    - overrideTriple  : @16@0:8  imp=0x7ff80d490faa
    - serializeToURL:error:  : c32@0:8@16^@24  imp=0x7ff80d491c65
    - setOverrideTriple:  : v24@0:8@16  imp=0x7ff80d490fbf
    - setShaderValidationEnabled:  : v20@0:8c16  imp=0x7ff80d497cec
    - shaderValidationEnabled  : c16@0:8  imp=0x7ff80d497cdb
    - newSpecializedFunctionWithHash:  : @24@0:8r^{?=[32C]}16  imp=0x7ff80d490e77
    - bitCodeWithHash:  : @24@0:8r^{?=[32C]}16  imp=0x7ff80d490d56
    - cacheEntry  : ^{MTLLibraryContainer=^{MTLPipelineCollection}Ai{?=[32C]}^{MTLLibraryData}@@@@@}16@0:8  imp=0x7ff80d497cca
    - functionDictionary  : @16@0:8  imp=0x7ff80d497cb9
    - functionHashes  : @16@0:8  imp=0x7ff80d4910a2
    - getFunctionAliasAndNameForHash:functionName:alias:  : B40@0:8r^{?=[32C]}16^@24^@32  imp=0x7ff80d490ef8
    - initWithLibraryContainer:device:  : @32@0:8^{MTLLibraryContainer=^{MTLPipelineCollection}Ai{?=[32C]}^{MTLLibraryData}@@@@@}16@24  imp=0x7ff80d36227c
    - isStub  : c16@0:8  imp=0x7ff80d490f77
    - libraryData  : ^v16@0:8  imp=0x7ff80d497ca8
    - libraryDataContents  : @16@0:8  imp=0x7ff80d490f94
    - newFunctionWithDescriptor:destinationArchive:functionCache:completionHandler:  : v48@0:8@16@24@32@?40  imp=0x7ff80d4914fb
    - newFunctionWithHash:  : @24@0:8r^{?=[32C]}16  imp=0x7ff80d490d8e
    - newFunctionWithName:constantValues:functionCache:specializedName:completionHandler:  : v56@0:8@16@24@32@40@?48  imp=0x7ff80d4913cb
    - newFunctionWithName:constantValues:functionCache:specializedName:error:  : @56@0:8@16@24@32@40^@48  imp=0x7ff80d49118a
    - newFunctionWithNameInternal:  : @24@0:8@16  imp=0x7ff80d36254a
    - newMetalScript  : @16@0:8  imp=0x7ff80d490d75
    - newSpecializedFunctionWithDescriptorInternal:destinationArchive:functionCache:error:  : @48@0:8@16@24@32^@40  imp=0x7ff80d491870
    - newSpecializedFunctionWithHash:libraryPath:  : @32@0:8r^{?=[32C]}16@24  imp=0x7ff80d490dfb
    - newStitchedFunctionWithHash:  : @24@0:8r^{?=[32C]}16  imp=0x7ff80d490e8b
    - specializedFunctionHashes  : @16@0:8  imp=0x7ff80d491076
    - stitchingFunctionHashes  : @16@0:8  imp=0x7ff80d49108c
    - variableList  : @16@0:8  imp=0x7ff80d490d40

## _MTLLogState : NSObject

- address: 0x7ff843e12e20  ro: 0x7ff8410e7a20
- instance size: 92  ivar start: 8  flags: 0x0
  ivar _logLevel : q @ 8 (size 8)
  ivar _logBufferSize : q @ 16 (size 8)
  ivar _logBuffer : @"<MTLBuffer>" @ 24 (size 8)
  ivar _logBufferResidencySet : @"<MTLResidencySet>" @ 32 (size 8)
  ivar _logHandlerLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 40 (size 4)
  ivar _logBufferLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 44 (size 4)
  ivar _handlers : @"NSMutableArray" @ 48 (size 8)
  ivar defaultLoggerCache : @"NSMutableDictionary" @ 56 (size 8)
  ivar metalSubsystem : @"NSString" @ 64 (size 8)
  ivar shaderLoggingCategory : @"NSString" @ 72 (size 8)
  ivar metalLoggingKey : @"NSString" @ 80 (size 8)
  ivar droppedMessages : I @ 88 (size 4)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff80d3a6078
    - addLogHandler:  : v24@0:8@?16  imp=0x7ff80d3a42c8
    - checkAndGetMessage:logBuffer:message:  : c40@0:8^{MessageHeader=IIIBB}16^{LogBuffer=^{LogBufferHeader}*}24^v32  imp=0x7ff80d3a4422
    - decodeLog  : v16@0:8  imp=0x7ff80d3a47f5
    - defaultLogHandler:category:level:message:  : v48@0:8@16@24q32@40  imp=0x7ff80d3a4670
    - initWithDevice:descriptor:error:  : @40@0:8@16@24^@32  imp=0x7ff80d3a3df8
    - invokeLogHandlers:category:level:message:  : v48@0:8@16@24q32@40  imp=0x7ff80d3a4332
    - populateDefaultLoggerCache:subsystem:category:  : v40@0:8@16@24@32  imp=0x7ff80d3a45b9
  class methods (1):
    - convertToLogLevel:  : q24@0:8r*16  imp=0x7ff80d3a612e

## _MTLMessageNotifier : NSObject

- address: 0x7ff843e158f0  ro: 0x7ff84110a6a0
- instance size: 24  ivar start: 8  flags: 0x10
  ivar _filter : @"MTLMessageFilter" @ 8 (size 8)
  ivar _handler : @? @ 16 (size 8)
  property filter : T@"MTLMessageFilter",R,&,V_filter
  property handler : T@?,R,V_handler
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff80d4d308d
    - handler  : @?16@0:8  imp=0x7ff80d4d30db
    - filter  : @16@0:8  imp=0x7ff80d4d30c7
    - init:filter:  : @32@0:8@?16@24  imp=0x7ff80d4d3023

## _MTLObjectWithLabel : NSObject

- address: 0x7ff843e14130  ro: 0x7ff8410f2c50
- instance size: 20  ivar start: 8  flags: 0x0
  ivar _label : @"NSString" @ 8 (size 8)
  ivar _labelLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 16 (size 4)
  property label : T@"NSString",C,D
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ff80d367857
    - init  : @16@0:8  imp=0x7ff80d34e894
    - label  : @16@0:8  imp=0x7ff80d439441
    - setLabel:  : v24@0:8@16  imp=0x7ff80d34f4c7
    - retainedLabel  : @16@0:8  imp=0x7ff80d43940e

## _MTLParallelRenderCommandEncoder : _MTLObjectWithLabel

- address: 0x7ff843e11a98  ro: 0x7ff8410fb528
- instance size: 232  ivar start: 24  flags: 0x0
  ivar _device : @"<MTLDevice>" @ 24 (size 8)
  ivar _queue : @"<MTLCommandQueue>" @ 32 (size 8)
  ivar _globalTraceObjectID : Q @ 40 (size 8)
  ivar _labelTraceID : Q @ 48 (size 8)
  ivar _commandBuffer : @"_MTLCommandBuffer<MTLCommandBuffer>" @ 56 (size 8)
  ivar _renderPassDescriptor : @"MTLRenderPassDescriptor" @ 64 (size 8)
  ivar _lock : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 72 (size 64)
  ivar _commandBuffersSize : Q @ 136 (size 8)
  ivar _commandBuffersCount : Q @ 144 (size 8)
  ivar _commandBuffers : ^@ @ 152 (size 8)
  ivar _retainedReferences : c @ 160 (size 1)
  ivar _StatEnabled : c @ 161 (size 1)
  ivar _numThisEncoder : Q @ 168 (size 8)
  ivar _StatOptions : Q @ 176 (size 8)
  ivar _StatLocations : Q @ 184 (size 8)
  ivar _numRequestedCounters : Q @ 192 (size 8)
  ivar _numCommands : Q @ 200 (size 8)
  ivar _progressFence : @"<MTLFence>" @ 208 (size 8)
  ivar _needsFrameworkAssistedErrorTracking : B @ 216 (size 1)
  ivar _debugSignposts : @"NSMutableArray" @ 224 (size 8)
  property globalTraceObjectID : TQ,R,V_globalTraceObjectID
  property numThisCommand : TQ,V_numCommands
  property type : TQ,R,D,N,GgetType
  property device : T@"<MTLDevice>",R,V_device
  property label : T@"NSString",C,D
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (27):
    - dealloc  : v16@0:8  imp=0x7ff80d45b7a1
    - description  : @16@0:8  imp=0x7ff80d45b9c1
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff80d45c11f
    - commandBuffer  : @16@0:8  imp=0x7ff80d45b9d5
    - device  : @16@0:8  imp=0x7ff80d45c184
    - endEncoding  : v16@0:8  imp=0x7ff80d45bdc1
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff80d45bdac
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d45b856
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d45c195
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ff80d45c0a3
    - isMemorylessRender  : c16@0:8  imp=0x7ff80d45c17c
    - numThisCommand  : Q16@0:8  imp=0x7ff80d45c1a6
    - popDebugGroup  : v16@0:8  imp=0x7ff80d45c125
    - renderCommandEncoder  : @16@0:8  imp=0x7ff80d45bb8b
    - sampledRenderCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ff80d45bc3c
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d45c12b
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d45c16a
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ff80d45c140
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ff80d45c170
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ff80d45c155
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ff80d45c176
    - _renderCommandEncoderCommon  : @16@0:8  imp=0x7ff80d45b9e6
    - getDriverUniqueID  : Q16@0:8  imp=0x7ff80d45bcf9
    - initWithCommandBuffer:renderPassDescriptor:  : @32@0:8@16@24  imp=0x7ff80d45b371
    - initializeEnhancedCommandBufferErrors  : v16@0:8  imp=0x7ff80d45b5c7
    - preEndEncoding  : v16@0:8  imp=0x7ff80d45bd0b
    - setNumThisCommand:  : v24@0:8Q16  imp=0x7ff80d45c1b7

## _MTLPipelineCache : NSObject

- address: 0x7ff843e11ac0  ro: 0x7ff8410f7738
- instance size: 25  ivar start: 8  flags: 0x0
  ivar _writable : c @ 8 (size 1)
  ivar _compilerCache : ^{MTLCompilerCache=^^?{os_unfair_lock_s=I}ii} @ 16 (size 8)
  ivar _disableRunTimeCompilation : c @ 24 (size 1)
  property writable : Tc,R,V_writable
  property cache : T^{MTLCompilerCache=^^?{os_unfair_lock_s=I}ii},R,V_compilerCache
  property disableRunTimeCompilation : Tc,V_disableRunTimeCompilation
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ff80d45555b
    - disableRunTimeCompilation  : c16@0:8  imp=0x7ff80d4555c6
    - setDisableRunTimeCompilation:  : v20@0:8c16  imp=0x7ff80d4555d0
    - cache  : ^{MTLCompilerCache=^^?{os_unfair_lock_s=I}ii}16@0:8  imp=0x7ff80d4555a3
    - write  : v16@0:8  imp=0x7ff80d4555ad
    - writable  : c16@0:8  imp=0x7ff80d4555bc
    - initWithFilePath:readOnly:deviceInfo:  : @36@0:8@16c24r^{MTLTargetDeviceArch=QI*}28  imp=0x7ff80d45549a

## _MTLPipelineLibrary : _MTLObjectWithLabel

- address: 0x7ff843e149a0  ro: 0x7ff8410f7a30
- instance size: 49  ivar start: 24  flags: 0x10
  ivar _pipelineLibraryData : ^v @ 24 (size 8)
  ivar _device : @"<MTLDevice>" @ 32 (size 8)
  ivar _pipelineNames : @"NSArray" @ 40 (size 8)
  ivar _disableRunTimeCompilation : c @ 48 (size 1)
  property label : T@"NSString",C,D
  property device : T@"<MTLDevice>",R,V_device
  property pipelineNames : T@"NSArray",R,V_pipelineNames
  property disableRunTimeCompilation : Tc,V_disableRunTimeCompilation
  property pipelineCache : T@"<MTLPipelineCache>",R,D,N
  property functionCache : T@"<MTLPipelineCache>",R,D,N
  property metallibPaths : T@"NSArray",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (13):
    - dealloc  : v16@0:8  imp=0x7ff80d456b4c
    - device  : @16@0:8  imp=0x7ff80d456f25
    - disableRunTimeCompilation  : c16@0:8  imp=0x7ff80d456f47
    - functionCache  : @16@0:8  imp=0x7ff80d456c31
    - metallibPaths  : @16@0:8  imp=0x7ff80d456e14
    - newComputePipelineDescriptorWithName:error:  : @32@0:8@16^@24  imp=0x7ff80d456d9e
    - newComputePipelineStateWithName:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d456c46
    - newRenderPipelineDescriptorWithName:error:  : @32@0:8@16^@24  imp=0x7ff80d456dd9
    - newRenderPipelineStateWithName:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d456cf2
    - pipelineCache  : @16@0:8  imp=0x7ff80d456c1c
    - pipelineNames  : @16@0:8  imp=0x7ff80d456f36
    - setDisableRunTimeCompilation:  : v20@0:8c16  imp=0x7ff80d456bbc
    - initWithDevice:pipelineLibraryData:  : @32@0:8@16^v24  imp=0x7ff80d456ad7

## _MTLPipelineStateBinary : NSObject

- address: 0x7ff843e14270  ro: 0x7ff8410f3500
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _binary : @"NSData" @ 8 (size 8)
  ivar _uniqueIdentifier : Q @ 16 (size 8)
  ivar _debugIdentifier : Q @ 24 (size 8)
  property binary : T@"NSData",R,&,V_binary
  property uniqueIdentifier : TQ,R,V_uniqueIdentifier
  property debugIdentifier : TQ,R,V_debugIdentifier
  instance methods (6):
    - dealloc  : v16@0:8  imp=0x7ff80d43b41e
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff80d43b46d
    - debugIdentifier  : Q16@0:8  imp=0x7ff80d43b477
    - binary  : @16@0:8  imp=0x7ff80d43b459
    - initWithBinary:uniqueIdentifier:  : @32@0:8@16Q24  imp=0x7ff80d43b3c2
    - initWithBinary:uniqueIdentifier:debugIdentifier:  : @40@0:8@16Q24Q32  imp=0x7ff80d43b3e8

## _MTLProgramAddressTable : NSObject

- address: 0x7ff843e14310  ro: 0x7ff8410f3878
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _binaryMappingsEncoderInternal : @"NSArray" @ 8 (size 8)
  ivar _binaryMappingsPerInvocation : @"NSArray" @ 16 (size 8)
  ivar _encoderInternalBinaries : @"NSDictionary" @ 24 (size 8)
  property binaryMappingsEncoderInternal : T@"NSArray",R,V_binaryMappingsEncoderInternal
  property binaryMappingsPerInvocation : T@"NSArray",R,V_binaryMappingsPerInvocation
  property encoderInternalBinaries : T@"NSDictionary",R,V_encoderInternalBinaries
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ff80d43b5ef
    - initWithEncoderMappings:perInvocationMappings:internalMappings:  : @40@0:8@16@24@32  imp=0x7ff80d43b565
    - binaryMappingsEncoderInternal  : @16@0:8  imp=0x7ff80d43b640
    - binaryMappingsPerInvocation  : @16@0:8  imp=0x7ff80d43b64a
    - encoderInternalBinaries  : @16@0:8  imp=0x7ff80d43b654

## _MTLProgramAddressTableMappedBinary : NSObject

- address: 0x7ff843e142c0  ro: 0x7ff8410f36e0
- instance size: 40  ivar start: 8  flags: 0x0
  ivar _mappedAddress : Q @ 8 (size 8)
  ivar _mappedSize : Q @ 16 (size 8)
  ivar _binaryUniqueId : Q @ 24 (size 8)
  ivar _type : @"NSString" @ 32 (size 8)
  property mappedAddress : TQ,R,V_mappedAddress
  property mappedSize : TQ,R,V_mappedSize
  property binaryUniqueId : TQ,R,V_binaryUniqueId
  property type : T@"NSString",R,V_type
  instance methods (6):
    - type  : @16@0:8  imp=0x7ff80d43b55b
    - binaryUniqueId  : Q16@0:8  imp=0x7ff80d43b551
    - initWithMappedAddress:mappedSize:binaryUniqueId:  : @40@0:8Q16Q24Q32  imp=0x7ff80d43b481
    - initWithMappedAddress:mappedSize:binaryUniqueId:type:  : @48@0:8Q16Q24Q32@40  imp=0x7ff80d43b4df
    - mappedAddress  : Q16@0:8  imp=0x7ff80d43b53d
    - mappedSize  : Q16@0:8  imp=0x7ff80d43b547

## _MTLRasterizationRateMap : NSObject

- address: 0x7ff843e13550  ro: 0x7ff8410ed350
- instance size: 60  ivar start: 8  flags: 0x0
  ivar _device : @"<MTLDevice>" @ 8 (size 8)
  ivar _label : @"NSString" @ 16 (size 8)
  ivar _dim : {?="width"Q"height"Q"depth"Q} @ 24 (size 24)
  ivar _mutability : Q @ 48 (size 8)
  ivar _minFactor : f @ 56 (size 4)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property screenSize : T{?=QQQ},R
  property layerCount : TQ,R
  property physicalGranularity : T{?=QQQ},R
  property mutability : TQ,R,N
  property minFactor : Tf,R,N
  property parameterBufferSizeAndAlign : T{?=QQ},R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (21):
    - dealloc  : v16@0:8  imp=0x7ff80d3f5654
    - description  : @16@0:8  imp=0x7ff80d3f57ab
    - init  : @16@0:8  imp=0x7ff80d3f554b
    - copyParameterDataToBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff80d3f5720
    - device  : @16@0:8  imp=0x7ff80d3f569e
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d3f57bf
    - label  : @16@0:8  imp=0x7ff80d3f56b5
    - layerCount  : Q16@0:8  imp=0x7ff80d3f5709
    - mapPhysicalToScreenCoordinates:forLayer:  : {?=ff}32@0:8{?=ff}16Q24  imp=0x7ff80d3f5799
    - mapScreenToPhysicalCoordinates:forLayer:  : {?=ff}32@0:8{?=ff}16Q24  imp=0x7ff80d3f5787
    - minFactor  : f16@0:8  imp=0x7ff80d3f56e1
    - mutability  : Q16@0:8  imp=0x7ff80d3f56d7
    - parameterBufferSizeAndAlign  : {?=QQ}16@0:8  imp=0x7ff80d3f5713
    - physicalGranularity  : {?=QQQ}16@0:8  imp=0x7ff80d3f56ec
    - physicalSizeForLayer:  : {?=QQQ}24@0:8Q16  imp=0x7ff80d3f5744
    - resetUsingDescriptor:  : v24@0:8@16  imp=0x7ff80d3f5a75
    - screenSize  : {?=QQQ}16@0:8  imp=0x7ff80d3f56bf
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ff80d3f5561
    - copyParameterDataToBuffer:atOffset:  : v32@0:8@16Q24  imp=0x7ff80d3f5732
    - physicalCoordinate:forLayer:  : {?=ff}32@0:8{?=ff}16Q24  imp=0x7ff80d3f577b
    - screenCoordinate:forLayer:  : {?=ff}32@0:8{?=ff}16Q24  imp=0x7ff80d3f5781

## _MTLRenderPipelineState : NSObject

- address: 0x7ff843e11ae8  ro: 0x7ff84110d308
- instance size: 152  ivar start: 8  flags: 0x0
  ivar _label : @"NSString" @ 8 (size 8)
  ivar _device : @"<MTLDevice>" @ 16 (size 8)
  ivar _vertexDebugInstrumentationData : @"MTLDebugInstrumentationData" @ 24 (size 8)
  ivar _fragmentDebugInstrumentationData : @"MTLDebugInstrumentationData" @ 32 (size 8)
  ivar _tileDebugInstrumentationData : @"MTLDebugInstrumentationData" @ 40 (size 8)
  ivar _objectDebugInstrumentationData : @"MTLDebugInstrumentationData" @ 48 (size 8)
  ivar _meshDebugInstrumentationData : @"MTLDebugInstrumentationData" @ 56 (size 8)
  ivar _meshShaderEmulatorProperties : ^{?=@@QQQQQQQQ} @ 64 (size 8)
  ivar _resourceIndex : Q @ 72 (size 8)
  ivar _gpuAddress : Q @ 80 (size 8)
  ivar _textureWriteRoundingMode : q @ 88 (size 8)
  ivar _explicitVisibilityGroupID : I @ 96 (size 4)
  ivar _threadgroupSizeMatchesTileSize : c @ 100 (size 1)
  ivar _supportIndirectCommandBuffers : c @ 101 (size 1)
  ivar _usesMeshShaderEmulation : c @ 102 (size 1)
  ivar _objectThreadExecutionWidth : Q @ 104 (size 8)
  ivar _meshThreadExecutionWidth : Q @ 112 (size 8)
  ivar _maxTotalThreadsPerObjectThreadgroup : Q @ 120 (size 8)
  ivar _maxTotalThreadsPerMeshThreadgroup : Q @ 128 (size 8)
  ivar _maxTotalThreadgroupsPerMeshGrid : Q @ 136 (size 8)
  ivar _imageBlockSampleLength : Q @ 144 (size 8)
  property label : T@"NSString",R,V_label
  property device : T@"<MTLDevice>",R,V_device
  property vertexDebugInstrumentationData : T@"MTLDebugInstrumentationData",&,N,V_vertexDebugInstrumentationData
  property fragmentDebugInstrumentationData : T@"MTLDebugInstrumentationData",&,N,V_fragmentDebugInstrumentationData
  property tileDebugInstrumentationData : T@"MTLDebugInstrumentationData",&,N,V_tileDebugInstrumentationData
  property objectDebugInstrumentationData : T@"MTLDebugInstrumentationData",&,N,V_objectDebugInstrumentationData
  property meshDebugInstrumentationData : T@"MTLDebugInstrumentationData",&,N,V_meshDebugInstrumentationData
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
  property maxTotalThreadsPerObjectThreadgroup : TQ,R,V_maxTotalThreadsPerObjectThreadgroup
  property maxTotalThreadsPerMeshThreadgroup : TQ,R,V_maxTotalThreadsPerMeshThreadgroup
  property objectThreadExecutionWidth : TQ,R,V_objectThreadExecutionWidth
  property meshThreadExecutionWidth : TQ,R,V_meshThreadExecutionWidth
  property maxTotalThreadgroupsPerMeshGrid : TQ,R,V_maxTotalThreadgroupsPerMeshGrid
  property textureWriteRoundingMode : Tq,R
  property uniqueIdentifier : TQ,R
  property resourceIndex : TQ,R,N,V_resourceIndex
  property gpuAddress : TQ,R,N,V_gpuAddress
  property allocatedSize : TQ,R,N
  property imageBlockSampleLength : TQ,R,V_imageBlockSampleLength
  property maxTotalThreadsPerThreadgroup : TQ,R
  property threadgroupSizeMatchesTileSize : Tc,R,V_threadgroupSizeMatchesTileSize
  property explicitVisibilityGroupID : TI,R,V_explicitVisibilityGroupID
  property gpuHandle : TQ,R
  property shaderValidation : Tq,R,N
  property shaderValidationState : Tq,R,N
  property imageblockSampleLength : TQ,R
  property supportIndirectCommandBuffers : Tc,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (94):
    - dealloc  : v16@0:8  imp=0x7ff80d4ddebb
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff80d4ddfd7
    - maxTotalThreadgroupsPerMeshGrid  : Q16@0:8  imp=0x7ff80d4de5fb
    - setEmulationMeshMaxVertexCount:  : v24@0:8Q16  imp=0x7ff80d4dd572
    - tileFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff80d4de05a
    - meshFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff80d4de0a2
    - allocatedSize  : Q16@0:8  imp=0x7ff80d4de00a
    - device  : @16@0:8  imp=0x7ff80d4de55e
    - emulationMeshMaxPrimitiveCount  : Q16@0:8  imp=0x7ff80d4dd652
    - emulationMeshMaxVertexCount  : Q16@0:8  imp=0x7ff80d4dd63c
    - emulationMeshPrefixSum1PSO  : @16@0:8  imp=0x7ff80d4dd4d0
    - emulationMeshPrefixSum2PSO  : @16@0:8  imp=0x7ff80d4dd4f2
    - emulationMeshPrefixSum3PSO  : @16@0:8  imp=0x7ff80d4dd514
    - emulationMeshShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ff80d4dd732
    - emulationMeshShaderPSO  : @16@0:8  imp=0x7ff80d4dd4ba
    - emulationMeshSize  : Q16@0:8  imp=0x7ff80d4dd626
    - emulationNoObjectPrefixSumPSO  : @16@0:8  imp=0x7ff80d4dd498
    - emulationObjectPrefixSumPSO  : @16@0:8  imp=0x7ff80d4dd476
    - emulationObjectShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ff80d4dd71c
    - emulationObjectShaderPSO  : @16@0:8  imp=0x7ff80d4dd461
    - emulationPayloadMemoryLength  : Q16@0:8  imp=0x7ff80d4dd7b0
    - emulationPrimitiveTopology  : Q16@0:8  imp=0x7ff80d4dd75e
    - emulationVertexShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ff80d4dd748
    - explicitVisibilityGroupID  : I16@0:8  imp=0x7ff80d4de5bd
    - fragmentDebugInstrumentationData  : @16@0:8  imp=0x7ff80d4de581
    - fragmentFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff80d4de036
    - functionHandleWithFunction:stage:  : @32@0:8@16Q24  imp=0x7ff80d4de0c6
    - getFragmentShaderTelemetryID  : I16@0:8  imp=0x7ff80d4ddf7f
    - getVertexShaderTelemetryID  : I16@0:8  imp=0x7ff80d4ddf6d
    - gpuAddress  : Q16@0:8  imp=0x7ff80d4de5c6
    - gpuHandle  : Q16@0:8  imp=0x7ff80d4de530
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d4de542
    - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ff80d4ddfb5
    - imageblockSampleLength  : Q16@0:8  imp=0x7ff80d4ddfbd
    - label  : @16@0:8  imp=0x7ff80d4de554
    - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ff80d4de5ee
    - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ff80d4de5e4
    - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff80d4ddfc5
    - meshDebugInstrumentationData  : @16@0:8  imp=0x7ff80d4de621
    - meshThreadExecutionWidth  : Q16@0:8  imp=0x7ff80d4de5da
    - newFragmentIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4de3ee
    - newIntersectionFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ff80d4de4b2
    - newMeshIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4de481
    - newObjectIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4de450
    - newRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff80d4de300
    - newRenderPipelineStateWithAdditionalBinaryFunctions:fragmentAdditionalBinaryFunctions:error:  : @40@0:8@16@24^@32  imp=0x7ff80d4de2b8
    - newTileIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4de41f
    - newTileRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff80d4de2dc
    - newVertexIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4de3bd
    - newVisibleFunctionTableFromFragmentStageWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4de175
    - newVisibleFunctionTableFromMeshStageWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4de208
    - newVisibleFunctionTableFromObjectStageWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4de1d7
    - newVisibleFunctionTableFromTileStageWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4de1a6
    - newVisibleFunctionTableFromVertexStageWithDescriptor:  : @24@0:8@16  imp=0x7ff80d4de144
    - newVisibleFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ff80d4de239
    - objectDebugInstrumentationData  : @16@0:8  imp=0x7ff80d4de608
    - objectFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff80d4de07e
    - objectThreadExecutionWidth  : Q16@0:8  imp=0x7ff80d4de5d0
    - pipelineBinaries  : @16@0:8  imp=0x7ff80d4dd7e3
    - resourceIndex  : Q16@0:8  imp=0x7ff80d4de5b3
    - setEmulationMeshMaxPrimitiveCount:  : v24@0:8Q16  imp=0x7ff80d4dd5ae
    - setEmulationMeshShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ff80d4dd6a4
    - setEmulationMeshShaderPSO:  : v24@0:8@16  imp=0x7ff80d4dd3db
    - setEmulationMeshSize:  : v24@0:8Q16  imp=0x7ff80d4dd536
    - setEmulationObjectShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ff80d4dd668
    - setEmulationObjectShaderPSO:  : v24@0:8@16  imp=0x7ff80d4dd359
    - setEmulationPayloadMemoryLength:  : v24@0:8Q16  imp=0x7ff80d4dd774
    - setEmulationPrimitiveTopology:  : v24@0:8Q16  imp=0x7ff80d4dd5ea
    - setEmulationVertexShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ff80d4dd6e0
    - setFragmentDebugInstrumentationData:  : v24@0:8@16  imp=0x7ff80d4de58b
    - setMeshDebugInstrumentationData:  : v24@0:8@16  imp=0x7ff80d4de62b
    - setObjectDebugInstrumentationData:  : v24@0:8@16  imp=0x7ff80d4de612
    - setTileDebugInstrumentationData:  : v24@0:8@16  imp=0x7ff80d4de5a4
    - setUsesMeshShaderEmulation:  : v20@0:8c16  imp=0x7ff80d4dd7da
    - setVertexDebugInstrumentationData:  : v24@0:8@16  imp=0x7ff80d4de572
    - shaderValidation  : q16@0:8  imp=0x7ff80d4ddfe0
    - shaderValidationState  : q16@0:8  imp=0x7ff80d4ddfeb
    - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d4ddfcd
    - textureWriteRoundingMode  : q16@0:8  imp=0x7ff80d4ddff6
    - threadgroupSizeMatchesTileSize  : c16@0:8  imp=0x7ff80d4de63a
    - tileDebugInstrumentationData  : @16@0:8  imp=0x7ff80d4de59a
    - usesMeshShaderEmulation  : c16@0:8  imp=0x7ff80d4dd7c6
    - vertexDebugInstrumentationData  : @16@0:8  imp=0x7ff80d4de568
    - vertexFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff80d4de012
    - initWithParent:  : @24@0:8@16  imp=0x7ff80d4ddbdd
    - getMeshShaderTelemetryID  : I16@0:8  imp=0x7ff80d4ddfa3
    - getObjectShaderTelemetryID  : I16@0:8  imp=0x7ff80d4ddf91
    - imageBlockSampleLength  : Q16@0:8  imp=0x7ff80d4de644
    - initWithDevice:meshRenderPipelineStateDescriptor:objectThreadExecutionWidth:meshThreadExecutionWidth:  : @48@0:8@16@24Q32Q40  imp=0x7ff80d4dd7f1
    - initWithDevice:meshRenderPipelineStateDescriptor:objectThreadExecutionWidth:meshThreadExecutionWidth:maxTotalThreadgroupsPerMeshGrid:  : @56@0:8@16@24Q32Q40Q48  imp=0x7ff80d4dd85d
    - initWithDevice:pipelineStateDescriptor:  : @32@0:8@16@24  imp=0x7ff80d366394
    - initWithDeviceAndTileDesc:tilePipelineStateDescriptor:  : @32@0:8@16@24  imp=0x7ff80d4dda5c
    - initWithTileParent:  : @24@0:8@16  imp=0x7ff80d4ddd69
    - textureWriteFPRoundingMode  : q16@0:8  imp=0x7ff80d4de000

## _MTLResource : _MTLAllocation

- address: 0x7ff843e15b20  ro: 0x7ff84110e220
- instance size: 32  ivar start: 32  flags: 0x0
  property allocationID : TQ,R
  property compressionType : Tq,R
  property compressionFootprint : TQ,R,N
  property colorSpaceConversionMatrix : TQ,R,N
  property accelerationStructureUniqueIdentifier : TQ,R,N
  instance methods (6):
    - init  : @16@0:8  imp=0x7ff80d4e3088
    - compressionType  : q16@0:8  imp=0x7ff80d4e30c4
    - accelerationStructureUniqueIdentifier  : Q16@0:8  imp=0x7ff80d4e30f2
    - allocationID  : Q16@0:8  imp=0x7ff80d4e30bc
    - colorSpaceConversionMatrix  : Q16@0:8  imp=0x7ff80d4e30ea
    - compressionFootprint  : Q16@0:8  imp=0x7ff80d4e30e2

## _MTLSWRaytracingAccelerationStructureCommandEncoder : _MTLObjectWithLabel

- address: 0x7ff843e14db0  ro: 0x7ff8410fdd08
- instance size: 58  ivar start: 24  flags: 0x0
  ivar _device : @"<MTLDevice>" @ 24 (size 8)
  ivar _commandBuffer : @"_MTLCommandBuffer<MTLCommandBuffer>" @ 32 (size 8)
  ivar _computeEncoder : @"<MTLComputeCommandEncoderSPI>" @ 40 (size 8)
  ivar _progressBins : ^{?=} @ 48 (size 8)
  ivar _virtualSubstreamsEnabled : c @ 56 (size 1)
  ivar _virtualSubstreamOpen : c @ 57 (size 1)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (51):
    - dealloc  : v16@0:8  imp=0x7ff80d46f720
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff80d4714dd
    - serializeAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d4707ee
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff80d471551
    - buildAccelerationStructure:descriptor:scratchBuffer:scratchBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80d507ee5
    - commandBuffer  : @16@0:8  imp=0x7ff80d46f70f
    - copyAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff80d508930
    - copyAndCompactAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff80d508bb3
    - deserializeAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d470803
    - deserializeAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80d470818
    - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80d50a02b
    - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:withDescriptor:  : v56@0:8@16@24@32Q40@48  imp=0x7ff80d50a405
    - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d509e89
    - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:withDescriptor:  : v48@0:8@16@24Q32@40  imp=0x7ff80d50a1ee
    - device  : @16@0:8  imp=0x7ff80d46f6fe
    - endEncoding  : v16@0:8  imp=0x7ff80d46f790
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff80d46f7fb
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d46f6e1
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ff80d4714a3
    - popDebugGroup  : v16@0:8  imp=0x7ff80d4714c0
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:  : v56@0:8@16@24@32@40Q48  imp=0x7ff80d508e36
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:options:  : v64@0:8@16@24@32@40Q48Q56  imp=0x7ff80d509179
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff80d4714fa
    - serializeInstanceAccelerationStructure:primitiveAccelerationStructures:toBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80d509c7c
    - serializePrimitiveAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d509a8d
    - setLabel:  : v24@0:8@16  imp=0x7ff80d46f867
    - updateFence:  : v24@0:8@16  imp=0x7ff80d471517
    - useHeap:  : v24@0:8@16  imp=0x7ff80d471534
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff80d47156e
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff80d47158b
    - waitForFence:  : v24@0:8@16  imp=0x7ff80d4715a8
    - writeAccelerationStructureSerializationData:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff80d50b81d
    - writeAccelerationStructureTraversalDepth:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff80d50ba0f
    - writeCompactedAccelerationStructureSize:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff80d5084e5
    - writeCompactedAccelerationStructureSize:toBuffer:offset:sizeDataType:  : v48@0:8@16@24Q32Q40  imp=0x7ff80d508708
    - writeDeserializedAccelerationStructureSize:serializedOffset:toBuffer:sizeBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff80d5096e3
    - writeDeserializedPrimitiveAccelerationStructureSizes:serializedOffset:toBuffer:sizesBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff80d5098b8
    - writeGenericBVHStructureOfAccelerationStructure:headerBuffer:headerBufferOffset:innerNodeBuffer:innerNodeBufferOffset:leafNodeBuffer:leafNodeBufferOffset:primitiveBuffer:primitiveBufferOffset:geometryBuffer:geometryOffset:instanceTransformBuffer:instanceTransformOffset:controlPointBuffer:controlPointBufferOffset:  : v136@0:8@16@24Q32@40Q48@56Q64@72Q80@88Q96@104Q112@120Q128  imp=0x7ff80d50b484
    - writeGenericBVHStructureOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff80d50ac8b
    - writeGenericBVHStructureSizesOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff80d50aa1b
    - writeGenericBVHStructureSizesOfAccelerationStructure:toBuffer:sizesBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d50b25f
    - writeGeometryOfAccelerationStructure:toBuffer:geometryBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d50a829
    - writeGeometrySizeOfAccelerationStructure:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d50a637
    - writeSerializedAccelerationStructureSize:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d5094be
    - endBVHSubstream  : v16@0:8  imp=0x7ff80d507e7f
    - beginBVHSubstream  : v16@0:8  imp=0x7ff80d46f183
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ff80d46f1db
    - initWithCommandBuffer:descriptor:  : @32@0:8@16@24  imp=0x7ff80d46f441
    - isSupportedVersion:  : c24@0:8Q16  imp=0x7ff80d470b31
    - substreamSynchronizeAccelerationStructures:access:  : v32@0:8@16Q24  imp=0x7ff80d46ef66
    - substreamSynchronizeDescriptor:access:  : v32@0:8@16Q24  imp=0x7ff80d46ee80

## _MTLSamplerState : NSObject

- address: 0x7ff843e11b10  ro: 0x7ff8410fe8f8
- instance size: 48  ivar start: 8  flags: 0x0
  ivar _device : @"<MTLDevice>" @ 8 (size 8)
  ivar _label : @"NSString" @ 16 (size 8)
  ivar _pixelFormat : Q @ 24 (size 8)
  ivar _resourceIndex : Q @ 32 (size 8)
  ivar _gpuAddress : Q @ 40 (size 8)
  property device : T@"<MTLDevice>",R,V_device
  property uniqueIdentifier : TQ,R
  property pixelFormat : TQ,R,N,V_pixelFormat
  property resourceIndex : TQ,?,R,N,V_resourceIndex
  property gpuAddress : TQ,?,R,N,V_gpuAddress
  property gpuHandle : TQ,?,R
  property label : T@"NSString",R,V_label
  property gpuResourceID : T{MTLResourceID=Q},R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ff80d36fb6e
    - description  : @16@0:8  imp=0x7ff80d4763e8
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff80d476275
    - device  : @16@0:8  imp=0x7ff80d4763fc
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d4762a2
    - gpuAddress  : Q16@0:8  imp=0x7ff80d476424
    - gpuHandle  : Q16@0:8  imp=0x7ff80d47627e
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d476290
    - label  : @16@0:8  imp=0x7ff80d476406
    - pixelFormat  : Q16@0:8  imp=0x7ff80d476410
    - resourceIndex  : Q16@0:8  imp=0x7ff80d47641a
    - initWithDevice:samplerDescriptor:  : @32@0:8@16@24  imp=0x7ff80d369d9e

## _MTLSharedEvent : IOSurfaceSharedEvent

- address: 0x7ff843e15da0  ro: 0x7ff84110ed80
- instance size: 60  ivar start: 40  flags: 0x0
  ivar _labelTraceID : Q @ 40 (size 8)
  ivar _label : @"NSString" @ 48 (size 8)
  ivar _labelLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 56 (size 4)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C,D
  property labelTraceID : TQ,R,V_labelTraceID
  property IOSurfaceSharedEvent : T@"IOSurfaceSharedEvent",R,N
  property supportsRollback : Tc,R
  property signaledValue : TQ
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  class methods (1):
    - supportsSecureCoding  : c16@0:8  imp=0x7ff80d4eb9f4

## _PipelineLibrarySerializer : NSObject

- address: 0x7ff843e12970  ro: 0x7ff8410e3918
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _binarySerializer : ^v @ 8 (size 8)
  instance methods (10):
    - dealloc  : v16@0:8  imp=0x7ff80d373643
    - init  : @16@0:8  imp=0x7ff80d3735c3
    - totalSize  : Q16@0:8  imp=0x7ff80d373737
    - addComputePipelineDescriptor:  : @24@0:8r^v16  imp=0x7ff80d3736d7
    - addLibrary:  : Q24@0:8^v16  imp=0x7ff80d373683
    - addMeshRenderPipelineDescriptor:  : @24@0:8r^v16  imp=0x7ff80d373717
    - addRenderPipelineDescriptor:  : @24@0:8r^v16  imp=0x7ff80d3736b7
    - addSpecializedFunction:descriptor:  : @32@0:8@16r^v24  imp=0x7ff80d373697
    - addTileRenderPipelineDescriptor:  : @24@0:8r^v16  imp=0x7ff80d3736f7
    - writeToMemory:size:  : Q32@0:8*16Q24  imp=0x7ff80d373745

# Protocols

## MTLAccelerationStructure
  required_instance (2):
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d5240f8
      - size  : Q16@0:8  imp=0x7ff80d524104
  property size : TQ,R,N
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLAccelerationStructureCommandEncoder
  required_instance (14):
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff80d524118
      - buildAccelerationStructure:descriptor:scratchBuffer:scratchBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80d524124
      - copyAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff80d524130
      - copyAndCompactAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff80d52413c
      - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:  : v56@0:8@16@24@32@40Q48  imp=0x7ff80d524148
      - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:options:  : v64@0:8@16@24@32@40Q48Q56  imp=0x7ff80d524154
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff80d524160
      - updateFence:  : v24@0:8@16  imp=0x7ff80d52416c
      - useHeap:  : v24@0:8@16  imp=0x7ff80d524178
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff80d524184
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff80d524190
      - waitForFence:  : v24@0:8@16  imp=0x7ff80d52419c
      - writeCompactedAccelerationStructureSize:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff80d5241a8
      - writeCompactedAccelerationStructureSize:toBuffer:offset:sizeDataType:  : v48@0:8@16@24Q32Q40  imp=0x7ff80d5241b4

## MTLAccelerationStructureCommandEncoderSPI
  required_instance (12):
      - serializeAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d5241c8
      - deserializeAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d5241d4
      - deserializeAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80d5241e0
      - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80d5241ec
      - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d5241f8
      - serializeInstanceAccelerationStructure:primitiveAccelerationStructures:toBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80d524204
      - serializePrimitiveAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d524210
      - writeDeserializedAccelerationStructureSize:serializedOffset:toBuffer:sizeBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff80d52421c
      - writeDeserializedPrimitiveAccelerationStructureSizes:serializedOffset:toBuffer:sizesBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff80d524228
      - writeGeometryOfAccelerationStructure:toBuffer:geometryBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d524234
      - writeGeometrySizeOfAccelerationStructure:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d524240
      - writeSerializedAccelerationStructureSize:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d52424c
  optional_instance (8):
      - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:withDescriptor:  : v56@0:8@16@24@32Q40@48  imp=0x7ff80d527a00
      - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:withDescriptor:  : v48@0:8@16@24Q32@40  imp=0x7ff80d527a0c
      - writeAccelerationStructureSerializationData:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff80d527a18
      - writeAccelerationStructureTraversalDepth:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff80d527a24
      - writeGenericBVHStructureOfAccelerationStructure:headerBuffer:headerBufferOffset:innerNodeBuffer:innerNodeBufferOffset:leafNodeBuffer:leafNodeBufferOffset:primitiveBuffer:primitiveBufferOffset:geometryBuffer:geometryOffset:instanceTransformBuffer:instanceTransformOffset:  : v120@0:8@16@24Q32@40Q48@56Q64@72Q80@88Q96@104Q112  imp=0x7ff80d527a30
      - writeGenericBVHStructureOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff80d527a3c
      - writeGenericBVHStructureSizesOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff80d527a48
      - writeGenericBVHStructureSizesOfAccelerationStructure:toBuffer:sizesBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80d527a54

## MTLAccelerationStructureSPI
  required_instance (6):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff80d524260
      - accelerationStructureUniqueIdentifier  : Q16@0:8  imp=0x7ff80d52426c
      - buffer  : @16@0:8  imp=0x7ff80d524278
      - bufferOffset  : Q16@0:8  imp=0x7ff80d524284
      - gpuHandle  : Q16@0:8  imp=0x7ff80d524290
      - resourceIndex  : Q16@0:8  imp=0x7ff80d52429c
  optional_instance (2):
      - descriptor  : @16@0:8  imp=0x7ff80d527a68
      - setDescriptor:  : v24@0:8@16  imp=0x7ff80d527a74
  property uniqueIdentifier : TQ,R,N
  property accelerationStructureUniqueIdentifier : TQ,R,N
  property buffer : T@"<MTLBuffer>",R,N
  property bufferOffset : TQ,R,N
  property descriptor : T@"MTLAccelerationStructureDescriptor",?,&,N
  property resourceIndex : TQ,R,N
  property gpuHandle : TQ,R

## MTLAllocation
  required_instance (1):
      - allocatedSize  : Q16@0:8  imp=0x7ff80d5242b0
  property allocatedSize : TQ,R

## MTLArgumentCompat
  required_instance (18):
      - name  : @16@0:8  imp=0x7ff80d5242c8
      - type  : q16@0:8  imp=0x7ff80d5242d4
      - isActive  : c16@0:8  imp=0x7ff80d5242e0
      - bufferAlignment  : Q16@0:8  imp=0x7ff80d5242ec
      - textureDataType  : Q16@0:8  imp=0x7ff80d5242f8
      - access  : Q16@0:8  imp=0x7ff80d524304
      - arrayLength  : Q16@0:8  imp=0x7ff80d524310
      - bufferDataSize  : Q16@0:8  imp=0x7ff80d52431c
      - bufferStructType  : @16@0:8  imp=0x7ff80d524328
      - index  : Q16@0:8  imp=0x7ff80d524334
      - textureType  : Q16@0:8  imp=0x7ff80d524340
      - threadgroupMemoryDataSize  : Q16@0:8  imp=0x7ff80d52434c
      - bufferDataType  : Q16@0:8  imp=0x7ff80d524358
      - bufferPointerType  : @16@0:8  imp=0x7ff80d524364
      - isDepthTexture  : c16@0:8  imp=0x7ff80d524370
      - objectPayloadAlignment  : Q16@0:8  imp=0x7ff80d52437c
      - objectPayloadDataSize  : Q16@0:8  imp=0x7ff80d524388
      - threadgroupMemoryAlignment  : Q16@0:8  imp=0x7ff80d524394
  property name : T@"NSString",R
  property type : Tq,R
  property access : TQ,R
  property index : TQ,R
  property active : Tc,R,GisActive
  property bufferAlignment : TQ,R
  property bufferDataSize : TQ,R
  property bufferDataType : TQ,R
  property bufferStructType : T@"MTLStructType",R
  property bufferPointerType : T@"MTLPointerType",R
  property threadgroupMemoryAlignment : TQ,R
  property threadgroupMemoryDataSize : TQ,R
  property textureType : TQ,R
  property textureDataType : TQ,R
  property isDepthTexture : Tc,R
  property objectPayloadAlignment : TQ,R
  property objectPayloadDataSize : TQ,R
  property arrayLength : TQ,R

## MTLArgumentEncoder
  required_instance (26):
      - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d5243a8
      - alignment  : Q16@0:8  imp=0x7ff80d5243b4
      - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ff80d5243c0
      - device  : @16@0:8  imp=0x7ff80d5243cc
      - encodedLength  : Q16@0:8  imp=0x7ff80d5243d8
      - label  : @16@0:8  imp=0x7ff80d5243e4
      - newArgumentEncoderForBufferAtIndex:  : @24@0:8Q16  imp=0x7ff80d5243f0
      - setAccelerationStructure:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d5243fc
      - setArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff80d524408
      - setArgumentBuffer:startOffset:arrayElement:  : v40@0:8@16Q24Q32  imp=0x7ff80d524414
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d524420
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80d52442c
      - setComputePipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d524438
      - setComputePipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d524444
      - setIndirectCommandBuffer:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d524450
      - setIndirectCommandBuffers:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d52445c
      - setIntersectionFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d524468
      - setIntersectionFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d524474
      - setLabel:  : v24@0:8@16  imp=0x7ff80d524480
      - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d52448c
      - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d524498
      - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d5244a4
      - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d5244b0
      - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d5244bc
      - setVisibleFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d5244c8
      - setVisibleFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d5244d4
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property encodedLength : TQ,R
  property alignment : TQ,R

## MTLBinaryArchive
  required_instance (10):
      - addLibraryWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80d5244e8
      - addComputePipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80d5244f4
      - addFunctionWithDescriptor:library:error:  : c40@0:8@16@24^@32  imp=0x7ff80d524500
      - addMeshRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80d52450c
      - addRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80d524518
      - addTileRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80d524524
      - device  : @16@0:8  imp=0x7ff80d524530
      - label  : @16@0:8  imp=0x7ff80d52453c
      - serializeToURL:error:  : c32@0:8@16^@24  imp=0x7ff80d524548
      - setLabel:  : v24@0:8@16  imp=0x7ff80d524554
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R

## MTLBinaryArchiveSPI
  required_instance (17):
      - keys  : @16@0:8  imp=0x7ff80d524568
      - options  : Q16@0:8  imp=0x7ff80d524574
      - storeComputePipelineDescriptor:  : c24@0:8@16  imp=0x7ff80d524580
      - addComputePipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d52458c
      - addMeshRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d524598
      - addRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d5245a4
      - addTileRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d5245b0
      - archiveFunctionIds  : @16@0:8  imp=0x7ff80d5245bc
      - enumerateArchivesFromBackingFile:  : c24@0:8@?16  imp=0x7ff80d5245c8
      - enumerateArchivesFromPipelineCollection:  : c24@0:8@?16  imp=0x7ff80d5245d4
      - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d5245e0
      - pipelineCollection  : ^v16@0:8  imp=0x7ff80d5245ec
      - recompileToArchiveWithURL:error:  : c32@0:8@16^@24  imp=0x7ff80d5245f8
      - serializeToURL:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d524604
      - storeMeshRenderPipelineDescriptor:  : c24@0:8@16  imp=0x7ff80d524610
      - storeRenderPipelineDescriptor:  : c24@0:8@16  imp=0x7ff80d52461c
      - storeTileRenderPipelineDescriptor:  : c24@0:8@16  imp=0x7ff80d524628
  property options : TQ,R
  property keys : T@"NSArray",R

## MTLBinding
  required_instance (6):
      - name  : @16@0:8  imp=0x7ff80d524640
      - type  : q16@0:8  imp=0x7ff80d52464c
      - access  : Q16@0:8  imp=0x7ff80d524658
      - index  : Q16@0:8  imp=0x7ff80d524664
      - isArgument  : c16@0:8  imp=0x7ff80d524670
      - isUsed  : c16@0:8  imp=0x7ff80d52467c
  property name : T@"NSString",R
  property type : Tq,R
  property access : TQ,R
  property index : TQ,R
  property used : Tc,R,GisUsed
  property argument : Tc,R,GisArgument

## MTLBuffer
  required_instance (9):
      - length  : Q16@0:8  imp=0x7ff80d524690
      - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ff80d52469c
      - addDebugMarker:range:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff80d5246a8
      - contents  : ^v16@0:8  imp=0x7ff80d5246b4
      - gpuAddress  : Q16@0:8  imp=0x7ff80d5246c0
      - newRemoteBufferViewForDevice:  : @24@0:8@16  imp=0x7ff80d5246cc
      - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ff80d5246d8
      - remoteStorageBuffer  : @16@0:8  imp=0x7ff80d5246e4
      - removeAllDebugMarkers  : v16@0:8  imp=0x7ff80d5246f0
  property length : TQ,R
  property remoteStorageBuffer : T@"<MTLBuffer>",R
  property gpuAddress : TQ,R

## MTLBufferBinding
  required_instance (5):
      - bufferAlignment  : Q16@0:8  imp=0x7ff80d524708
      - bufferDataSize  : Q16@0:8  imp=0x7ff80d524714
      - bufferStructType  : @16@0:8  imp=0x7ff80d524720
      - bufferDataType  : Q16@0:8  imp=0x7ff80d52472c
      - bufferPointerType  : @16@0:8  imp=0x7ff80d524738
  property bufferAlignment : TQ,R
  property bufferDataSize : TQ,R
  property bufferDataType : TQ,R
  property bufferStructType : T@"MTLStructType",R
  property bufferPointerType : T@"MTLPointerType",R

## MTLCaptureScope
  required_instance (6):
      - commandQueue  : @16@0:8  imp=0x7ff80d524750
      - device  : @16@0:8  imp=0x7ff80d52475c
      - label  : @16@0:8  imp=0x7ff80d524768
      - setLabel:  : v24@0:8@16  imp=0x7ff80d524774
      - beginScope  : v16@0:8  imp=0x7ff80d524780
      - endScope  : v16@0:8  imp=0x7ff80d52478c
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R,N
  property commandQueue : T@"<MTLCommandQueue>",R,N

## MTLCommandBuffer
  required_instance (39):
      - error  : @16@0:8  imp=0x7ff80d5247a0
      - GPUStartTime  : d16@0:8  imp=0x7ff80d5247ac
      - enqueue  : v16@0:8  imp=0x7ff80d5247b8
      - kernelStartTime  : d16@0:8  imp=0x7ff80d5247c4
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ff80d5247d0
      - GPUEndTime  : d16@0:8  imp=0x7ff80d5247dc
      - accelerationStructureCommandEncoder  : @16@0:8  imp=0x7ff80d5247e8
      - accelerationStructureCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80d5247f4
      - addCompletedHandler:  : v24@0:8@?16  imp=0x7ff80d524800
      - addScheduledHandler:  : v24@0:8@?16  imp=0x7ff80d52480c
      - blitCommandEncoder  : @16@0:8  imp=0x7ff80d524818
      - blitCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80d524824
      - commandQueue  : @16@0:8  imp=0x7ff80d524830
      - commit  : v16@0:8  imp=0x7ff80d52483c
      - computeCommandEncoder  : @16@0:8  imp=0x7ff80d524848
      - computeCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80d524854
      - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ff80d524860
      - device  : @16@0:8  imp=0x7ff80d52486c
      - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ff80d524878
      - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff80d524884
      - errorOptions  : Q16@0:8  imp=0x7ff80d524890
      - kernelEndTime  : d16@0:8  imp=0x7ff80d52489c
      - label  : @16@0:8  imp=0x7ff80d5248a8
      - logs  : @16@0:8  imp=0x7ff80d5248b4
      - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80d5248c0
      - popDebugGroup  : v16@0:8  imp=0x7ff80d5248cc
      - presentDrawable:  : v24@0:8@16  imp=0x7ff80d5248d8
      - presentDrawable:afterMinimumDuration:  : v32@0:8@16d24  imp=0x7ff80d5248e4
      - presentDrawable:atTime:  : v32@0:8@16d24  imp=0x7ff80d5248f0
      - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80d5248fc
      - resourceStateCommandEncoder  : @16@0:8  imp=0x7ff80d524908
      - resourceStateCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80d524914
      - retainedReferences  : c16@0:8  imp=0x7ff80d524920
      - setLabel:  : v24@0:8@16  imp=0x7ff80d52492c
      - status  : Q16@0:8  imp=0x7ff80d524938
      - useResidencySet:  : v24@0:8@16  imp=0x7ff80d524944
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80d524950
      - waitUntilCompleted  : v16@0:8  imp=0x7ff80d52495c
      - waitUntilScheduled  : v16@0:8  imp=0x7ff80d524968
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

## MTLCommandBufferEncoderInfo
  required_instance (3):
      - label  : @16@0:8  imp=0x7ff80d524980
      - debugSignposts  : @16@0:8  imp=0x7ff80d52498c
      - errorState  : q16@0:8  imp=0x7ff80d524998
  property label : T@"NSString",R,N
  property debugSignposts : T@"NSArray",R,N
  property errorState : Tq,R,N

## MTLCommandEncoder
  required_instance (7):
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ff80d5249b0
      - device  : @16@0:8  imp=0x7ff80d5249bc
      - endEncoding  : v16@0:8  imp=0x7ff80d5249c8
      - insertDebugSignpost:  : v24@0:8@16  imp=0x7ff80d5249d4
      - label  : @16@0:8  imp=0x7ff80d5249e0
      - popDebugGroup  : v16@0:8  imp=0x7ff80d5249ec
      - setLabel:  : v24@0:8@16  imp=0x7ff80d5249f8
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C

## MTLCommandEncoderSPI
  required_instance (1):
      - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff80d524a10

## MTLComputePipelineState
  required_instance (13):
      - device  : @16@0:8  imp=0x7ff80d524a28
      - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ff80d524a34
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d524a40
      - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ff80d524a4c
      - label  : @16@0:8  imp=0x7ff80d524a58
      - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff80d524a64
      - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff80d524a70
      - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80d524a7c
      - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80d524a88
      - shaderValidation  : q16@0:8  imp=0x7ff80d524a94
      - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ff80d524aa0
      - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d524aac
      - threadExecutionWidth  : Q16@0:8  imp=0x7ff80d524ab8
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property maxTotalThreadsPerThreadgroup : TQ,R
  property threadExecutionWidth : TQ,R
  property staticThreadgroupMemoryLength : TQ,R
  property supportIndirectCommandBuffers : Tc,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property shaderValidation : Tq,R,N

## MTLCounter
  required_instance (1):
      - name  : @16@0:8  imp=0x7ff80d524ad0
  property name : T@"NSString",R,C

## MTLCounterSet
  required_instance (2):
      - name  : @16@0:8  imp=0x7ff80d524ae8
      - counters  : @16@0:8  imp=0x7ff80d524af4
  property name : T@"NSString",R,C
  property counters : T@"NSArray",R,C

## MTLDebugCommandEncoder
  required_instance (4):
      - IOLogBytes:length:  : v32@0:8r*16Q24  imp=0x7ff80d524b08
      - IOLog:  : v24@0:8@16  imp=0x7ff80d524b14
      - kprintf:  : v24@0:8@16  imp=0x7ff80d524b20
      - kprintfBytes:length:  : v32@0:8r*16Q24  imp=0x7ff80d524b2c
  optional_instance (13):
      - stopCapture  : v16@0:8  imp=0x7ff80d527a88
      - postFinishEvent  : v16@0:8  imp=0x7ff80d527a94
      - dumpBuffer:  : v24@0:8@16  imp=0x7ff80d527aa0
      - dumpBuffer:name:  : v32@0:8@16r*24  imp=0x7ff80d527aac
      - dumpTexture:  : v24@0:8@16  imp=0x7ff80d527ab8
      - dumpTexture:name:  : v32@0:8@16r*24  imp=0x7ff80d527ac4
      - dumpTexture:name:glMode:  : v36@0:8@16r*24c32  imp=0x7ff80d527ad0
      - getLastStartStopCaptureResult  : I16@0:8  imp=0x7ff80d527adc
      - postFinishEvent:  : v24@0:8r*16  imp=0x7ff80d527ae8
      - startCapture  : v16@0:8  imp=0x7ff80d527af4
      - startCaptureWithSettings:  : v24@0:8r*16  imp=0x7ff80d527b00
      - startCaptureWithSettings:from:  : v32@0:8r*16r*24  imp=0x7ff80d527b0c
      - stopCapture:  : v24@0:8r*16  imp=0x7ff80d527b18

## MTLDepthStencilState
  required_instance (2):
      - device  : @16@0:8  imp=0x7ff80d524b40
      - label  : @16@0:8  imp=0x7ff80d524b4c
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R

## MTLDepthStencilStateSPI
  required_instance (4):
      - readsDepth  : c16@0:8  imp=0x7ff80d524b60
      - readsStencil  : c16@0:8  imp=0x7ff80d524b6c
      - writesDepth  : c16@0:8  imp=0x7ff80d524b78
      - writesStencil  : c16@0:8  imp=0x7ff80d524b84
  property readsDepth : Tc,R
  property writesDepth : Tc,R
  property readsStencil : Tc,R
  property writesStencil : Tc,R

## MTLDevice
  required_instance (118):
      - name  : @16@0:8  imp=0x7ff80d524b98
      - maxBufferLength  : Q16@0:8  imp=0x7ff80d524ba4
      - newCommandQueue  : @16@0:8  imp=0x7ff80d524bb0
      - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ff80d524bbc
      - newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80d524bc8
      - supportsFamily:  : c24@0:8q16  imp=0x7ff80d524bd4
      - maxTransferRate  : Q16@0:8  imp=0x7ff80d524be0
      - newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d524bec
      - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d524bf8
      - newSharedTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff80d524c04
      - accelerationStructureSizesWithDescriptor:  : {?=QQQ}24@0:8@16  imp=0x7ff80d524c10
      - architecture  : @16@0:8  imp=0x7ff80d524c1c
      - areBarycentricCoordsSupported  : c16@0:8  imp=0x7ff80d524c28
      - areProgrammableSamplePositionsSupported  : c16@0:8  imp=0x7ff80d524c34
      - areRasterOrderGroupsSupported  : c16@0:8  imp=0x7ff80d524c40
      - argumentBuffersSupport  : Q16@0:8  imp=0x7ff80d524c4c
      - counterSets  : @16@0:8  imp=0x7ff80d524c58
      - currentAllocatedSize  : Q16@0:8  imp=0x7ff80d524c64
      - getDefaultSamplePositions:count:  : v32@0:8^{?=ff}16Q24  imp=0x7ff80d524c70
      - hasUnifiedMemory  : c16@0:8  imp=0x7ff80d524c7c
      - heapAccelerationStructureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ff80d524c88
      - heapAccelerationStructureSizeAndAlignWithSize:  : {?=QQ}24@0:8Q16  imp=0x7ff80d524c94
      - heapBufferSizeAndAlignWithLength:options:  : {?=QQ}32@0:8Q16Q24  imp=0x7ff80d524ca0
      - heapTextureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ff80d524cac
      - isDepth24Stencil8PixelFormatSupported  : c16@0:8  imp=0x7ff80d524cb8
      - isHeadless  : c16@0:8  imp=0x7ff80d524cc4
      - isLowPower  : c16@0:8  imp=0x7ff80d524cd0
      - isRemovable  : c16@0:8  imp=0x7ff80d524cdc
      - location  : Q16@0:8  imp=0x7ff80d524ce8
      - locationNumber  : Q16@0:8  imp=0x7ff80d524cf4
      - maxArgumentBufferSamplerCount  : Q16@0:8  imp=0x7ff80d524d00
      - maxThreadgroupMemoryLength  : Q16@0:8  imp=0x7ff80d524d0c
      - maxThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ff80d524d18
      - maximumConcurrentCompilationTaskCount  : Q16@0:8  imp=0x7ff80d524d24
      - minimumLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff80d524d30
      - minimumTextureBufferAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff80d524d3c
      - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff80d524d48
      - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff80d524d54
      - newArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ff80d524d60
      - newArgumentEncoderWithBufferBinding:  : @24@0:8@16  imp=0x7ff80d524d6c
      - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d524d78
      - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ff80d524d84
      - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ff80d524d90
      - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff80d524d9c
      - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff80d524da8
      - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ff80d524db4
      - newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80d524dc0
      - newComputePipelineStateWithFunction:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d524dcc
      - newComputePipelineStateWithFunction:error:  : @32@0:8@16^@24  imp=0x7ff80d524dd8
      - newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80d524de4
      - newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d524df0
      - newCounterSampleBufferWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d524dfc
      - newDefaultLibrary  : @16@0:8  imp=0x7ff80d524e08
      - newDefaultLibraryWithBundle:error:  : @32@0:8@16^@24  imp=0x7ff80d524e14
      - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ff80d524e20
      - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ff80d524e2c
      - newEvent  : @16@0:8  imp=0x7ff80d524e38
      - newFence  : @16@0:8  imp=0x7ff80d524e44
      - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ff80d524e50
      - newIOCommandQueueWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d524e5c
      - newIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff80d524e68
      - newIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d524e74
      - newIOHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff80d524e80
      - newIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d524e8c
      - newLibraryWithData:error:  : @32@0:8@16^@24  imp=0x7ff80d524e98
      - newLibraryWithFile:error:  : @32@0:8@16^@24  imp=0x7ff80d524ea4
      - newLibraryWithSource:options:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff80d524eb0
      - newLibraryWithSource:options:error:  : @40@0:8@16@24^@32  imp=0x7ff80d524ebc
      - newLibraryWithStitchedDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d524ec8
      - newLibraryWithStitchedDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d524ed4
      - newLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d524ee0
      - newLogStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d524eec
      - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ff80d524ef8
      - newRenderPipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d524f04
      - newRenderPipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d524f10
      - newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d524f1c
      - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80d524f28
      - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d524f34
      - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80d524f40
      - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d524f4c
      - newResidencySetWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d524f58
      - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ff80d524f64
      - newSharedEvent  : @16@0:8  imp=0x7ff80d524f70
      - newSharedEventWithHandle:  : @24@0:8@16  imp=0x7ff80d524f7c
      - newSharedTextureWithHandle:  : @24@0:8@16  imp=0x7ff80d524f88
      - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff80d524f94
      - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ff80d524fa0
      - peerCount  : I16@0:8  imp=0x7ff80d524fac
      - peerGroupID  : Q16@0:8  imp=0x7ff80d524fb8
      - peerIndex  : I16@0:8  imp=0x7ff80d524fc4
      - readWriteTextureSupport  : Q16@0:8  imp=0x7ff80d524fd0
      - recommendedMaxWorkingSetSize  : Q16@0:8  imp=0x7ff80d524fdc
      - registryID  : Q16@0:8  imp=0x7ff80d524fe8
      - sampleTimestamps:gpuTimestamp:  : v32@0:8^Q16^Q24  imp=0x7ff80d524ff4
      - setShouldMaximizeConcurrentCompilation:  : v20@0:8c16  imp=0x7ff80d525000
      - shouldMaximizeConcurrentCompilation  : c16@0:8  imp=0x7ff80d52500c
      - sparseTileSizeInBytes  : Q16@0:8  imp=0x7ff80d525018
      - sparseTileSizeInBytesForSparsePageSize:  : Q24@0:8q16  imp=0x7ff80d525024
      - sparseTileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ff80d525030
      - sparseTileSizeWithTextureType:pixelFormat:sampleCount:sparsePageSize:  : {?=QQQ}48@0:8Q16Q24Q32q40  imp=0x7ff80d52503c
      - supports32BitFloatFiltering  : c16@0:8  imp=0x7ff80d525048
      - supports32BitMSAA  : c16@0:8  imp=0x7ff80d525054
      - supportsBCTextureCompression  : c16@0:8  imp=0x7ff80d525060
      - supportsCounterSampling:  : c24@0:8Q16  imp=0x7ff80d52506c
      - supportsDynamicLibraries  : c16@0:8  imp=0x7ff80d525078
      - supportsFeatureSet:  : c24@0:8Q16  imp=0x7ff80d525084
      - supportsFunctionPointers  : c16@0:8  imp=0x7ff80d525090
      - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ff80d52509c
      - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ff80d5250a8
      - supportsPullModelInterpolation  : c16@0:8  imp=0x7ff80d5250b4
      - supportsQueryTextureLOD  : c16@0:8  imp=0x7ff80d5250c0
      - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ff80d5250cc
      - supportsRaytracing  : c16@0:8  imp=0x7ff80d5250d8
      - supportsRaytracingFromRender  : c16@0:8  imp=0x7ff80d5250e4
      - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ff80d5250f0
      - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ff80d5250fc
      - supportsTextureSampleCount:  : c24@0:8Q16  imp=0x7ff80d525108
      - supportsVertexAmplificationCount:  : c24@0:8Q16  imp=0x7ff80d525114
  optional_instance (2):
      - convertSparsePixelRegions:toTileRegions:withTileSize:alignmentMode:numRegions:  : v72@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56Q64  imp=0x7ff80d527b30
      - convertSparseTileRegions:toPixelRegions:withTileSize:numRegions:  : v64@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56  imp=0x7ff80d527b3c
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
      - vendorName  : @16@0:8  imp=0x7ff80d525128
      - GPUBVHBuilder  : @16@0:8  imp=0x7ff80d525134
      - isBCTextureCompressionSupported  : c16@0:8  imp=0x7ff80d525140
      - maxTileSamplers  : Q16@0:8  imp=0x7ff80d52514c
      - minConstantBufferAlignmentBytes  : Q16@0:8  imp=0x7ff80d525158
      - newDynamicLibraryFromURL:error:  : @32@0:8@16^@24  imp=0x7ff80d525164
      - supportsBGR10A2  : c16@0:8  imp=0x7ff80d525170
      - supportsInvariantVertexPosition  : c16@0:8  imp=0x7ff80d52517c
      - supportsMemorylessRenderTargets  : c16@0:8  imp=0x7ff80d525188
      - supportsStreamingCodecSignaling  : c16@0:8  imp=0x7ff80d525194
      - supportsViewportAndScissorArray  : c16@0:8  imp=0x7ff80d5251a0
      - acceleratorPort  : I16@0:8  imp=0x7ff80d5251ac
      - defaultTextureWriteRoundingMode  : q16@0:8  imp=0x7ff80d5251b8
      - maxInterpolants  : Q16@0:8  imp=0x7ff80d5251c4
      - maxTileTextures  : Q16@0:8  imp=0x7ff80d5251d0
      - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80d5251dc
      - supportsBufferWithAddressRanges  : c16@0:8  imp=0x7ff80d5251e8
      - supportsIndirectDrawAndDispatch  : c16@0:8  imp=0x7ff80d5251f4
      - supportsLargeFramebufferConfigs  : c16@0:8  imp=0x7ff80d525200
      - supportsTextureOutOfBoundsReads  : c16@0:8  imp=0x7ff80d52520c
      - supportsWritableArrayOfTextures  : c16@0:8  imp=0x7ff80d525218
      - _deviceWrapper  : @16@0:8  imp=0x7ff80d525224
      - _registerInterestNotification  : c16@0:8  imp=0x7ff80d525230
      - _removeRequested  : v16@0:8  imp=0x7ff80d52523c
      - _setDeviceWrapper:  : v24@0:8@16  imp=0x7ff80d525248
      - _wasRemoved  : v16@0:8  imp=0x7ff80d525254
      - allowLibrariesFromOtherPlatforms  : v16@0:8  imp=0x7ff80d525260
      - areGPUAssertionsEnabled  : c16@0:8  imp=0x7ff80d52526c
      - areWritableHeapsEnabled  : c16@0:8  imp=0x7ff80d525278
      - bufferRobustnessSupport  : Q16@0:8  imp=0x7ff80d525284
      - commandBufferErrorOptions  : Q16@0:8  imp=0x7ff80d525290
      - commandQueueLimit  : Q16@0:8  imp=0x7ff80d52529c
      - compilerPropagatesThreadPriority:  : v20@0:8B16  imp=0x7ff80d5252a8
      - currentCommandQueueCount  : Q16@0:8  imp=0x7ff80d5252b4
      - currentPerformanceState  : q16@0:8  imp=0x7ff80d5252c0
      - dedicatedMemorySize  : Q16@0:8  imp=0x7ff80d5252cc
      - deserializeInstanceAccelerationStructure:fromBytes:primitiveAccelerationStructures:withDescriptor:  : v48@0:8@16r^v24@32@40  imp=0x7ff80d5252d8
      - deserializeInstanceAccelerationStructureFromBytes:primitiveAccelerationStructures:withDescriptor:  : @40@0:8^v16@24@32  imp=0x7ff80d5252e4
      - deserializePrimitiveAccelerationStructure:fromBytes:withDescriptor:  : v40@0:8@16r^v24@32  imp=0x7ff80d5252f0
      - deserializePrimitiveAccelerationStructureFromBytes:withDescriptor:  : @32@0:8^v16@24  imp=0x7ff80d5252fc
      - deviceCreationFlags  : Q16@0:8  imp=0x7ff80d525308
      - deviceLinearReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ff80d525314
      - deviceLinearTextureAlignmentBytes  : Q16@0:8  imp=0x7ff80d525320
      - deviceOrFeatureProfileSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ff80d52532c
      - deviceSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ff80d525338
      - doubleFPConfig  : Q16@0:8  imp=0x7ff80d525344
      - familyName  : @16@0:8  imp=0x7ff80d525350
      - featureProfile  : Q16@0:8  imp=0x7ff80d52535c
      - getCompilerConnectionManager:  : ^{MTLCompilerConnectionManager=^^?iBi}20@0:8i16  imp=0x7ff80d525368
      - getMostCompatibleArchitecture:  : @24@0:8@16  imp=0x7ff80d525374
      - halfFPConfig  : Q16@0:8  imp=0x7ff80d525380
      - indirectArgumentBufferCapabilities  : {IndirectArgumentBufferCapabilities=b1b1b1b29}16@0:8  imp=0x7ff80d52538c
      - iosurfaceReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ff80d525398
      - iosurfaceTextureAlignmentBytes  : Q16@0:8  imp=0x7ff80d5253a4
      - isAnisoSampleFixSupported  : c16@0:8  imp=0x7ff80d5253b0
      - isCompatibleWithAccelerationStructure:  : c24@0:8{?=II}16  imp=0x7ff80d5253bc
      - isFixedLinePointFillDepthGradientSupported  : c16@0:8  imp=0x7ff80d5253c8
      - isFloat32FilteringSupported  : c16@0:8  imp=0x7ff80d5253d4
      - isLargeMRTSupported  : c16@0:8  imp=0x7ff80d5253e0
      - isMagicMipmapSupported  : c16@0:8  imp=0x7ff80d5253ec
      - isMsaa32bSupported  : c16@0:8  imp=0x7ff80d5253f8
      - isPlacementHeapSupported  : c16@0:8  imp=0x7ff80d525404
      - isRTZRoundingSupported  : c16@0:8  imp=0x7ff80d525410
      - isVendorSliceCompatibleWithDeploymentTarget:platform:sdkVersion:compilerPluginVersion:  : c32@0:8I16I20I24I28  imp=0x7ff80d52541c
      - latestSupportedGenericBVHVersion  : Q16@0:8  imp=0x7ff80d525428
      - libraryCacheStats  : {?=II}16@0:8  imp=0x7ff80d525434
      - limits  : r^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIffIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQ}16@0:8  imp=0x7ff80d525440
      - linearTextureAlignmentBytes  : Q16@0:8  imp=0x7ff80d52544c
      - linearTextureArrayAlignmentBytes  : Q16@0:8  imp=0x7ff80d525458
      - linearTextureArrayAlignmentSlice  : Q16@0:8  imp=0x7ff80d525464
      - loadDynamicLibrariesForComputeDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d525470
      - loadDynamicLibrariesForComputeDescriptor:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff80d52547c
      - loadDynamicLibrariesForFunction:insertLibraries:error:  : @40@0:8@16@24^@32  imp=0x7ff80d525488
      - loadDynamicLibrariesForFunction:insertLibraries:options:error:  : @48@0:8@16@24Q32^@40  imp=0x7ff80d525494
      - maxAccelerationStructureLevels  : Q16@0:8  imp=0x7ff80d5254a0
      - maxAccelerationStructureTraversalDepth  : Q16@0:8  imp=0x7ff80d5254ac
      - maxColorAttachments  : Q16@0:8  imp=0x7ff80d5254b8
      - maxComputeAttributes  : Q16@0:8  imp=0x7ff80d5254c4
      - maxComputeBuffers  : Q16@0:8  imp=0x7ff80d5254d0
      - maxComputeInlineDataSize  : Q16@0:8  imp=0x7ff80d5254dc
      - maxComputeLocalMemorySizes  : Q16@0:8  imp=0x7ff80d5254e8
      - maxComputeSamplers  : Q16@0:8  imp=0x7ff80d5254f4
      - maxComputeTextures  : Q16@0:8  imp=0x7ff80d525500
      - maxComputeThreadgroupMemory  : Q16@0:8  imp=0x7ff80d52550c
      - maxComputeThreadgroupMemoryAlignmentBytes  : Q16@0:8  imp=0x7ff80d525518
      - maxConcurrentExecutingCompilationTasks  : Q16@0:8  imp=0x7ff80d525524
      - maxConstantBufferArguments  : Q16@0:8  imp=0x7ff80d525530
      - maxCustomSamplePositions  : Q16@0:8  imp=0x7ff80d52553c
      - maxFenceInstances  : Q16@0:8  imp=0x7ff80d525548
      - maxFragmentBuffers  : Q16@0:8  imp=0x7ff80d525554
      - maxFragmentInlineDataSize  : Q16@0:8  imp=0x7ff80d525560
      - maxFragmentSamplers  : Q16@0:8  imp=0x7ff80d52556c
      - maxFragmentTextures  : Q16@0:8  imp=0x7ff80d525578
      - maxFramebufferStorageBits  : Q16@0:8  imp=0x7ff80d525584
      - maxFunctionConstantIndices  : Q16@0:8  imp=0x7ff80d525590
      - maxIOCommandsInFlight  : Q16@0:8  imp=0x7ff80d52559c
      - maxIndirectBuffers  : Q16@0:8  imp=0x7ff80d5255a8
      - maxIndirectSamplers  : Q16@0:8  imp=0x7ff80d5255b4
      - maxIndirectSamplersPerDevice  : Q16@0:8  imp=0x7ff80d5255c0
      - maxIndirectTextures  : Q16@0:8  imp=0x7ff80d5255cc
      - maxInterpolatedComponents  : Q16@0:8  imp=0x7ff80d5255d8
      - maxLineWidth  : f16@0:8  imp=0x7ff80d5255e4
      - maxPointSize  : f16@0:8  imp=0x7ff80d5255f0
      - maxPredicatedNestingDepth  : Q16@0:8  imp=0x7ff80d5255fc
      - maxRasterizationRateLayerCount  : Q16@0:8  imp=0x7ff80d525608
      - maxTessellationFactor  : Q16@0:8  imp=0x7ff80d525614
      - maxTextureBufferWidth  : Q16@0:8  imp=0x7ff80d525620
      - maxTextureDepth3D  : Q16@0:8  imp=0x7ff80d52562c
      - maxTextureDimensionCube  : Q16@0:8  imp=0x7ff80d525638
      - maxTextureHeight2D  : Q16@0:8  imp=0x7ff80d525644
      - maxTextureHeight3D  : Q16@0:8  imp=0x7ff80d525650
      - maxTextureLayers  : Q16@0:8  imp=0x7ff80d52565c
      - maxTextureWidth1D  : Q16@0:8  imp=0x7ff80d525668
      - maxTextureWidth2D  : Q16@0:8  imp=0x7ff80d525674
      - maxTextureWidth3D  : Q16@0:8  imp=0x7ff80d525680
      - maxTileBuffers  : Q16@0:8  imp=0x7ff80d52568c
      - maxTileInlineDataSize  : Q16@0:8  imp=0x7ff80d525698
      - maxTotalComputeThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff80d5256a4
      - maxVertexAmplificationCount  : Q16@0:8  imp=0x7ff80d5256b0
      - maxVertexAmplificationFactor  : Q16@0:8  imp=0x7ff80d5256bc
      - maxVertexAttributes  : Q16@0:8  imp=0x7ff80d5256c8
      - maxVertexBuffers  : Q16@0:8  imp=0x7ff80d5256d4
      - maxVertexInlineDataSize  : Q16@0:8  imp=0x7ff80d5256e0
      - maxVertexSamplers  : Q16@0:8  imp=0x7ff80d5256ec
      - maxVertexTextures  : Q16@0:8  imp=0x7ff80d5256f8
      - maxViewportCount  : Q16@0:8  imp=0x7ff80d525704
      - maxVisibilityQueryOffset  : Q16@0:8  imp=0x7ff80d525710
      - metalAssertionsEnabled  : c16@0:8  imp=0x7ff80d52571c
      - minBufferNoCopyAlignmentBytes  : Q16@0:8  imp=0x7ff80d525728
      - minLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff80d525734
      - minLinearTextureBaseAddressAlignmentForDescriptor:  : Q24@0:8@16  imp=0x7ff80d525740
      - minLinearTexturePitchAlignmentForDescriptor:mustMatchExactly:  : Q32@0:8@16^Q24  imp=0x7ff80d52574c
      - minTilePixels  : Q16@0:8  imp=0x7ff80d525758
      - motionEstimatorCapabilities  : @16@0:8  imp=0x7ff80d525764
      - newAccelerationStructureWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ff80d525770
      - newAccelerationStructureWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ff80d52577c
      - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff80d525788
      - newAccelerationStructureWithSize:withDescriptor:  : @32@0:8Q16@24  imp=0x7ff80d525794
      - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff80d5257a0
      - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d5257ac
      - newBinaryLibraryWithOptions:url:error:  : @40@0:8Q16@24^@32  imp=0x7ff80d5257b8
      - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff80d5257c4
      - newDynamicLibrary:computeDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ff80d5257d0
      - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ff80d5257dc
      - newDynamicLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d5257e8
      - newDynamicLibraryWithURL:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff80d5257f4
      - newEventWithOptions:  : @24@0:8q16  imp=0x7ff80d525800
      - newIndirectArgumentBufferLayoutWithStructType:  : @24@0:8@16  imp=0x7ff80d52580c
      - newIndirectCommandBufferWithDescriptor:maxCount:options:  : @40@0:8@16Q24Q32  imp=0x7ff80d525818
      - newIndirectComputeCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ff80d525824
      - newIndirectRenderCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ff80d525830
      - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80d52583c
      - newPerformanceStateAssertion:error:  : @32@0:8q16^@24  imp=0x7ff80d525848
      - newPrecompiledComputePipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ff80d525854
      - newPrecompiledRenderPipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ff80d525860
      - newProfileWithExecutionSize:  : @24@0:8Q16  imp=0x7ff80d52586c
      - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ff80d525878
      - newRenderPipelineStateWithMeshDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d525884
      - newRenderPipelineStateWithMeshDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d525890
      - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80d52589c
      - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d5258a8
      - newSharedEventWithMachPort:  : @20@0:8I16  imp=0x7ff80d5258b4
      - newSharedEventWithOptions:  : @24@0:8q16  imp=0x7ff80d5258c0
      - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ff80d5258cc
      - newTextureWithDescriptor:iosurface:plane:slice:  : @48@0:8@16^{__IOSurface=}24Q32Q40  imp=0x7ff80d5258d8
      - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ff80d5258e4
      - newTiledTextureWithBytesNoCopy:length:deallocator:descriptor:offset:bytesPerRow:  : @64@0:8^v16Q24@?32@40Q48Q56  imp=0x7ff80d5258f0
      - newTiledTextureWithBytesNoCopy:length:descriptor:offset:bytesPerRow:  : @56@0:8^v16Q24@32Q40Q48  imp=0x7ff80d5258fc
      - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80d525908
      - pipelineCacheStats  : {?=II}16@0:8  imp=0x7ff80d525914
      - pluginData  : @16@0:8  imp=0x7ff80d525920
      - productName  : @16@0:8  imp=0x7ff80d52592c
      - requiredLinearTextureBytesPerRowForDescriptor:  : Q24@0:8@16  imp=0x7ff80d525938
      - requiresBFloat16Emulation  : c16@0:8  imp=0x7ff80d525944
      - requiresMeshShaderEmulation  : c16@0:8  imp=0x7ff80d525950
      - requiresRaytracingEmulation  : c16@0:8  imp=0x7ff80d52595c
      - samplerReductionModeSupport  : Q16@0:8  imp=0x7ff80d525968
      - setCommandBufferErrorOptions:  : v24@0:8Q16  imp=0x7ff80d525974
      - setCompilerProcessesCount:  : c20@0:8i16  imp=0x7ff80d525980
      - setGPUAssertionsEnabled:  : v20@0:8c16  imp=0x7ff80d52598c
      - setMetalAssertionsEnabled:  : v20@0:8c16  imp=0x7ff80d525998
      - setPluginData:  : v24@0:8@16  imp=0x7ff80d5259a4
      - setWritableHeapsEnabled:  : v20@0:8c16  imp=0x7ff80d5259b0
      - sharedMemorySize  : Q16@0:8  imp=0x7ff80d5259bc
      - singleFPConfig  : Q16@0:8  imp=0x7ff80d5259c8
      - supportPriorityBand  : c16@0:8  imp=0x7ff80d5259d4
      - supports2DLinearTexArraySPI  : c16@0:8  imp=0x7ff80d5259e0
      - supports32BitFloatFiltering  : c16@0:8  imp=0x7ff80d5259ec
      - supports32BitMSAA  : c16@0:8  imp=0x7ff80d5259f8
      - supports32bpcMSAATextures  : c16@0:8  imp=0x7ff80d525a04
      - supports3DASTCTextures  : c16@0:8  imp=0x7ff80d525a10
      - supports3DBCTextures  : c16@0:8  imp=0x7ff80d525a1c
      - supportsASTCHDRTextureCompression  : c16@0:8  imp=0x7ff80d525a28
      - supportsASTCTextureCompression  : c16@0:8  imp=0x7ff80d525a34
      - supportsAlphaYUVFormats  : c16@0:8  imp=0x7ff80d525a40
      - supportsAnisoSampleFix  : c16@0:8  imp=0x7ff80d525a4c
      - supportsArgumentBuffers  : c16@0:8  imp=0x7ff80d525a58
      - supportsArgumentBuffersTier2  : c16@0:8  imp=0x7ff80d525a64
      - supportsArrayOfSamplers  : c16@0:8  imp=0x7ff80d525a70
      - supportsArrayOfTextures  : c16@0:8  imp=0x7ff80d525a7c
      - supportsAtomicFloat  : c16@0:8  imp=0x7ff80d525a88
      - supportsAtomicUlongVoidMinMax  : c16@0:8  imp=0x7ff80d525a94
      - supportsBCTextureCompression  : c16@0:8  imp=0x7ff80d525aa0
      - supportsBaseVertexInstanceDrawing  : c16@0:8  imp=0x7ff80d525aac
      - supportsBfloat16Buffers  : c16@0:8  imp=0x7ff80d525ab8
      - supportsBfloat16Format  : c16@0:8  imp=0x7ff80d525ac4
      - supportsBinaryArchives  : c16@0:8  imp=0x7ff80d525ad0
      - supportsBinaryLibraries  : c16@0:8  imp=0x7ff80d525adc
      - supportsBlackOrWhiteSamplerBorderColors  : c16@0:8  imp=0x7ff80d525ae8
      - supportsBufferBoundsChecking  : c16@0:8  imp=0x7ff80d525af4
      - supportsBufferPrefetchStatistics  : c16@0:8  imp=0x7ff80d525b00
      - supportsBufferWithIOSurface  : c16@0:8  imp=0x7ff80d525b0c
      - supportsBufferlessClientStorageTexture  : c16@0:8  imp=0x7ff80d525b18
      - supportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d525b24
      - supportsColorSpaceConversionMatrixSelection  : c16@0:8  imp=0x7ff80d525b30
      - supportsCombinedMSAAStoreAndResolveAction  : c16@0:8  imp=0x7ff80d525b3c
      - supportsCommandBufferJump  : c16@0:8  imp=0x7ff80d525b48
      - supportsCompressedTextureViewSPI  : c16@0:8  imp=0x7ff80d525b54
      - supportsComputeCompressedTextureWrite  : c16@0:8  imp=0x7ff80d525b60
      - supportsComputeMemoryBarrier  : c16@0:8  imp=0x7ff80d525b6c
      - supportsConcurrentComputeDispatch  : c16@0:8  imp=0x7ff80d525b78
      - supportsConditionalLoadStore  : c16@0:8  imp=0x7ff80d525b84
      - supportsCountingOcclusionQuery  : c16@0:8  imp=0x7ff80d525b90
      - supportsCustomBorderColor  : c16@0:8  imp=0x7ff80d525b9c
      - supportsDeadlineProfile  : c16@0:8  imp=0x7ff80d525ba8
      - supportsDepthClipMode  : c16@0:8  imp=0x7ff80d525bb4
      - supportsDepthClipModeClampExtended  : c16@0:8  imp=0x7ff80d525bc0
      - supportsDeviceCoherency  : c16@0:8  imp=0x7ff80d525bcc
      - supportsDevicePartitioning  : c16@0:8  imp=0x7ff80d525bd8
      - supportsDynamicAttributeStride  : c16@0:8  imp=0x7ff80d525be4
      - supportsDynamicControlPointCount  : c16@0:8  imp=0x7ff80d525bf0
      - supportsDynamicLibraries  : c16@0:8  imp=0x7ff80d525bfc
      - supportsExplicitVisibilityGroups  : c16@0:8  imp=0x7ff80d525c08
      - supportsExtendedSamplerLODBiasRange  : c16@0:8  imp=0x7ff80d525c14
      - supportsExtendedVertexFormats  : c16@0:8  imp=0x7ff80d525c20
      - supportsExtendedXR10Formats  : c16@0:8  imp=0x7ff80d525c2c
      - supportsExtendedYUVFormats  : c16@0:8  imp=0x7ff80d525c38
      - supportsFP32TessFactors  : c16@0:8  imp=0x7ff80d525c44
      - supportsFastMathInfNaNPropagation  : c16@0:8  imp=0x7ff80d525c50
      - supportsFillTexture  : c16@0:8  imp=0x7ff80d525c5c
      - supportsFixedLinePointFillDepthGradient  : c16@0:8  imp=0x7ff80d525c68
      - supportsFloat16BCubicFiltering  : c16@0:8  imp=0x7ff80d525c74
      - supportsFloat16InfNanFiltering  : c16@0:8  imp=0x7ff80d525c80
      - supportsForceSeamsOnCubemaps  : c16@0:8  imp=0x7ff80d525c8c
      - supportsForkJoin  : c16@0:8  imp=0x7ff80d525c98
      - supportsFragmentBufferWrites  : c16@0:8  imp=0x7ff80d525ca4
      - supportsFragmentOnlyEncoders  : c16@0:8  imp=0x7ff80d525cb0
      - supportsFunctionPointers  : c16@0:8  imp=0x7ff80d525cbc
      - supportsFunctionPointersFromMesh  : c16@0:8  imp=0x7ff80d525cc8
      - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ff80d525cd4
      - supportsGFXIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d525ce0
      - supportsGPUStatistics  : c16@0:8  imp=0x7ff80d525cec
      - supportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ff80d525cf8
      - supportsGlobalVariableBindings  : c16@0:8  imp=0x7ff80d525d04
      - supportsGlobalVariableRelocation  : c16@0:8  imp=0x7ff80d525d10
      - supportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ff80d525d1c
      - supportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ff80d525d28
      - supportsHeapAccelerationStructureAllocation  : c16@0:8  imp=0x7ff80d525d34
      - supportsHeapWithAddressRanges  : c16@0:8  imp=0x7ff80d525d40
      - supportsIABHashForTools  : c16@0:8  imp=0x7ff80d525d4c
      - supportsImageBlockSampleCoverageControl  : c16@0:8  imp=0x7ff80d525d58
      - supportsImageBlocks  : c16@0:8  imp=0x7ff80d525d64
      - supportsIndirectStageInRegion  : c16@0:8  imp=0x7ff80d525d70
      - supportsIndirectTessellation  : c16@0:8  imp=0x7ff80d525d7c
      - supportsIndirectTextures  : c16@0:8  imp=0x7ff80d525d88
      - supportsIndirectWritableTextures  : c16@0:8  imp=0x7ff80d525d94
      - supportsInt64  : c16@0:8  imp=0x7ff80d525da0
      - supportsInterchangeTiled  : c16@0:8  imp=0x7ff80d525dac
      - supportsLateEvalEvent  : c16@0:8  imp=0x7ff80d525db8
      - supportsLayeredRendering  : c16@0:8  imp=0x7ff80d525dc4
      - supportsLimitedYUVFormats  : c16@0:8  imp=0x7ff80d525dd0
      - supportsLinearTexture2DArray  : c16@0:8  imp=0x7ff80d525ddc
      - supportsLinearTextureFromSharedBuffer  : c16@0:8  imp=0x7ff80d525de8
      - supportsLossyCompression  : c16@0:8  imp=0x7ff80d525df4
      - supportsMSAADepthResolve  : c16@0:8  imp=0x7ff80d525e00
      - supportsMSAADepthResolveFilter  : c16@0:8  imp=0x7ff80d525e0c
      - supportsMSAAStencilResolve  : c16@0:8  imp=0x7ff80d525e18
      - supportsMSAAStencilResolveFilter  : c16@0:8  imp=0x7ff80d525e24
      - supportsMemoryOrderAtomics  : c16@0:8  imp=0x7ff80d525e30
      - supportsMeshRenderDynamicLibraries  : c16@0:8  imp=0x7ff80d525e3c
      - supportsMeshShaders  : c16@0:8  imp=0x7ff80d525e48
      - supportsMeshShadersInICB  : c16@0:8  imp=0x7ff80d525e54
      - supportsMipLevelsSmallerThanBlockSize  : c16@0:8  imp=0x7ff80d525e60
      - supportsMirrorClampToEdgeSamplerMode  : c16@0:8  imp=0x7ff80d525e6c
      - supportsMutableTier1ArgumentBuffers  : c16@0:8  imp=0x7ff80d525e78
      - supportsNativeHardwareFP16  : c16@0:8  imp=0x7ff80d525e84
      - supportsNonPrivateDepthStencilTextures  : c16@0:8  imp=0x7ff80d525e90
      - supportsNonPrivateMSAATextures  : c16@0:8  imp=0x7ff80d525e9c
      - supportsNonSquareTileShaders  : c16@0:8  imp=0x7ff80d525ea8
      - supportsNonUniformThreadgroupSize  : c16@0:8  imp=0x7ff80d525eb4
      - supportsNonZeroTextureWriteLOD  : c16@0:8  imp=0x7ff80d525ec0
      - supportsNorm16BCubicFiltering  : c16@0:8  imp=0x7ff80d525ecc
      - supportsOpenCLTextureWriteSwizzles  : c16@0:8  imp=0x7ff80d525ed8
      - supportsPacked32TextureBufferWrites  : c16@0:8  imp=0x7ff80d525ee4
      - supportsPartialRenderMemoryBarrier  : c16@0:8  imp=0x7ff80d525ef0
      - supportsPerPlaneCompression  : c16@0:8  imp=0x7ff80d525efc
      - supportsPerformanceStateAssertion  : c16@0:8  imp=0x7ff80d525f08
      - supportsPipelineLibraries  : c16@0:8  imp=0x7ff80d525f14
      - supportsPlacementHeaps  : c16@0:8  imp=0x7ff80d525f20
      - supportsPostDepthCoverage  : c16@0:8  imp=0x7ff80d525f2c
      - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ff80d525f38
      - supportsPrimitiveRestartOverride  : c16@0:8  imp=0x7ff80d525f44
      - supportsProgrammableBlending  : c16@0:8  imp=0x7ff80d525f50
      - supportsProgrammableSamplePositions  : c16@0:8  imp=0x7ff80d525f5c
      - supportsPublicXR10Formats  : c16@0:8  imp=0x7ff80d525f68
      - supportsPullModelInterpolation  : c16@0:8  imp=0x7ff80d525f74
      - supportsQuadGroup  : c16@0:8  imp=0x7ff80d525f80
      - supportsQuadReduction  : c16@0:8  imp=0x7ff80d525f8c
      - supportsQuadShufflesAndBroadcast  : c16@0:8  imp=0x7ff80d525f98
      - supportsQueryTextureLOD  : c16@0:8  imp=0x7ff80d525fa4
      - supportsRGBA10A2Gamma  : c16@0:8  imp=0x7ff80d525fb0
      - supportsRTZRounding  : c16@0:8  imp=0x7ff80d525fbc
      - supportsRasterOrderGroups  : c16@0:8  imp=0x7ff80d525fc8
      - supportsRasterOrderGroupsColorAttachment  : c16@0:8  imp=0x7ff80d525fd4
      - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ff80d525fe0
      - supportsRayTracingAccelerationStructureCPUDeserialization  : c16@0:8  imp=0x7ff80d525fec
      - supportsRayTracingBuffersFromTables  : c16@0:8  imp=0x7ff80d525ff8
      - supportsRayTracingCurves  : c16@0:8  imp=0x7ff80d526004
      - supportsRayTracingDirectIntersectionResultAccess  : c16@0:8  imp=0x7ff80d526010
      - supportsRayTracingExtendedVertexFormats  : c16@0:8  imp=0x7ff80d52601c
      - supportsRayTracingGPUTableUpdateBuffers  : c16@0:8  imp=0x7ff80d526028
      - supportsRayTracingICBs  : c16@0:8  imp=0x7ff80d526034
      - supportsRayTracingIndirectInstanceAccelerationStructureBuild  : c16@0:8  imp=0x7ff80d526040
      - supportsRayTracingMatrixLayout  : c16@0:8  imp=0x7ff80d52604c
      - supportsRayTracingMultiLevelInstancing  : c16@0:8  imp=0x7ff80d526058
      - supportsRayTracingPerComponentMotionInterpolation  : c16@0:8  imp=0x7ff80d526064
      - supportsRayTracingPerPrimitiveData  : c16@0:8  imp=0x7ff80d526070
      - supportsRayTracingTraversalMetrics  : c16@0:8  imp=0x7ff80d52607c
      - supportsRaytracingFromRender  : c16@0:8  imp=0x7ff80d526088
      - supportsReadWriteBufferArguments  : c16@0:8  imp=0x7ff80d526094
      - supportsReadWriteTextureArguments  : c16@0:8  imp=0x7ff80d5260a0
      - supportsReadWriteTextureArgumentsTier2  : c16@0:8  imp=0x7ff80d5260ac
      - supportsReadWriteTextureCubeArguments  : c16@0:8  imp=0x7ff80d5260b8
      - supportsRelaxedTextureViewRequirements  : c16@0:8  imp=0x7ff80d5260c4
      - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ff80d5260d0
      - supportsRenderMemoryBarrier  : c16@0:8  imp=0x7ff80d5260dc
      - supportsRenderPassWithoutRenderTarget  : c16@0:8  imp=0x7ff80d5260e8
      - supportsRenderTargetTextureRotation  : c16@0:8  imp=0x7ff80d5260f4
      - supportsRenderTextureWrites  : c16@0:8  imp=0x7ff80d526100
      - supportsRenderToLinearTextures  : c16@0:8  imp=0x7ff80d52610c
      - supportsResourceDetachBacking  : c16@0:8  imp=0x7ff80d526118
      - supportsResourceHeaps  : c16@0:8  imp=0x7ff80d526124
      - supportsSIMDGroup  : c16@0:8  imp=0x7ff80d526130
      - supportsSIMDGroupMatrix  : c16@0:8  imp=0x7ff80d52613c
      - supportsSIMDReduction  : c16@0:8  imp=0x7ff80d526148
      - supportsSIMDShuffleAndFill  : c16@0:8  imp=0x7ff80d526154
      - supportsSIMDShufflesAndBroadcast  : c16@0:8  imp=0x7ff80d526160
      - supportsSRGBwrites  : c16@0:8  imp=0x7ff80d52616c
      - supportsSampleCount:  : c24@0:8Q16  imp=0x7ff80d526178
      - supportsSamplerAddressModeClampToHalfBorder  : c16@0:8  imp=0x7ff80d526184
      - supportsSamplerCompareFunction  : c16@0:8  imp=0x7ff80d526190
      - supportsSamplerReductionMode  : c16@0:8  imp=0x7ff80d52619c
      - supportsSeparateDepthStencil  : c16@0:8  imp=0x7ff80d5261a8
      - supportsSeparateVisibilityAndShadingRate  : c16@0:8  imp=0x7ff80d5261b4
      - supportsSetThreadgroupPackingDisabled  : c16@0:8  imp=0x7ff80d5261c0
      - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ff80d5261cc
      - supportsShaderLODAverage  : c16@0:8  imp=0x7ff80d5261d8
      - supportsShaderMinLODClamp  : c16@0:8  imp=0x7ff80d5261e4
      - supportsSharedFunctionTables  : c16@0:8  imp=0x7ff80d5261f0
      - supportsSharedStorageHeapResources  : c16@0:8  imp=0x7ff80d5261fc
      - supportsSharedStorageTextures  : c16@0:8  imp=0x7ff80d526208
      - supportsSharedTextureHandles  : c16@0:8  imp=0x7ff80d526214
      - supportsSparseDepthAttachments  : c16@0:8  imp=0x7ff80d526220
      - supportsSparseHeaps  : c16@0:8  imp=0x7ff80d52622c
      - supportsSparseTextures  : c16@0:8  imp=0x7ff80d526238
      - supportsStackOverflowErrorCode  : c16@0:8  imp=0x7ff80d526244
      - supportsStatefulDynamicLibraries  : c16@0:8  imp=0x7ff80d526250
      - supportsStencilFeedback  : c16@0:8  imp=0x7ff80d52625c
      - supportsTLS  : c16@0:8  imp=0x7ff80d526268
      - supportsTessellation  : c16@0:8  imp=0x7ff80d526274
      - supportsTexture2DMultisampleArray  : c16@0:8  imp=0x7ff80d526280
      - supportsTextureCubeArray  : c16@0:8  imp=0x7ff80d52628c
      - supportsTextureSwizzle  : c16@0:8  imp=0x7ff80d526298
      - supportsTextureWriteRoundingMode:  : c24@0:8q16  imp=0x7ff80d5262a4
      - supportsTileShaders  : c16@0:8  imp=0x7ff80d5262b0
      - supportsUnalignedVertexFetch  : c16@0:8  imp=0x7ff80d5262bc
      - supportsVariableRateRasterization  : c16@0:8  imp=0x7ff80d5262c8
      - supportsVertexAmplification  : c16@0:8  imp=0x7ff80d5262d4
      - supportsVirtualSubstreams  : c16@0:8  imp=0x7ff80d5262e0
      - supportsYCBCRFormats  : c16@0:8  imp=0x7ff80d5262ec
      - supportsYCBCRFormats12  : c16@0:8  imp=0x7ff80d5262f8
      - supportsYCBCRFormatsPQ  : c16@0:8  imp=0x7ff80d526304
      - supportsYCBCRFormatsXR  : c16@0:8  imp=0x7ff80d526310
      - supportsYCBCRPackedFormats12  : c16@0:8  imp=0x7ff80d52631c
      - supportsYCBCRPackedFormatsPQ  : c16@0:8  imp=0x7ff80d526328
      - supportsYCBCRPackedFormatsXR  : c16@0:8  imp=0x7ff80d526334
      - targetDeviceArchitecture  : @16@0:8  imp=0x7ff80d526340
      - targetDeviceInfo  : r^{MTLTargetDeviceArch=QI*}16@0:8  imp=0x7ff80d52634c
      - unloadShaderCaches  : v16@0:8  imp=0x7ff80d526358
      - validateDynamicLibrary:state:error:  : c36@0:8@16c24^@28  imp=0x7ff80d526364
      - validateDynamicLibraryDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80d526370
      - validateDynamicLibraryURL:error:  : c32@0:8@16^@24  imp=0x7ff80d52637c
  optional_instance (80):
      - newBufferWithBytesNoCopy:length:options:gpuAddress:deallocator:  : @56@0:8^v16Q24Q32Q40@?48  imp=0x7ff80d527b50
      - newLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d527b5c
      - tileSizeWithSparsePageSize:textureType:pixelFormat:sampleCount:  : {?=QQQ}48@0:8q16Q24Q32Q40  imp=0x7ff80d527b68
      - compileVisibleFunction:withDescriptor:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff80d527b74
      - compileVisibleFunction:withDescriptor:destinationBinaryArchive:error:  : v48@0:8@16@24@32^@40  imp=0x7ff80d527b80
      - compileVisibleFunction:withDescriptor:error:  : v40@0:8@16@24^@32  imp=0x7ff80d527b8c
      - copyIOSurfaceSharedTextureProperties:  : @24@0:8@16  imp=0x7ff80d527b98
      - deserializeCompileTimeStats:addToDictionary:  : v32@0:8@16@24  imp=0x7ff80d527ba4
      - endCollectingPipelineDescriptors  : @16@0:8  imp=0x7ff80d527bb0
      - getBVHBuilderLock  : ^{os_unfair_lock_s=I}16@0:8  imp=0x7ff80d527bbc
      - getRawBVHBuilderPtr  : @16@0:8  imp=0x7ff80d527bc8
      - getShaderCacheKeys  : ^v16@0:8  imp=0x7ff80d527bd4
      - getSurfaceMode:width:height:forId:  : i44@0:8^Q16^I24^I32I40  imp=0x7ff80d527be0
      - indirectArgumentBufferDecodingData  : @16@0:8  imp=0x7ff80d527bec
      - isASTCPixelFormatsSupported  : c16@0:8  imp=0x7ff80d527bf8
      - isClampToHalfBorderSupported  : c16@0:8  imp=0x7ff80d527c04
      - isCustomBorderColorSupported  : c16@0:8  imp=0x7ff80d527c10
      - isFramebufferReadSupported  : c16@0:8  imp=0x7ff80d527c1c
      - isQuadDataSharingSupported  : c16@0:8  imp=0x7ff80d527c28
      - isRGB10A2GammaSupported  : c16@0:8  imp=0x7ff80d527c34
      - isSystemDefaultDevice  : c16@0:8  imp=0x7ff80d527c40
      - mapShaderSampleBufferWithBuffer:capacity:size:  : c40@0:8^{?=III}16Q24Q32  imp=0x7ff80d527c4c
      - maximumComputeSubstreams  : I16@0:8  imp=0x7ff80d527c58
      - newBufferWithBytes:length:options:gpuAddress:  : @48@0:8r^v16Q24Q32Q40  imp=0x7ff80d527c64
      - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff80d527c70
      - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ff80d527c7c
      - newBufferWithLength:options:gpuAddress:  : @40@0:8Q16Q24Q32  imp=0x7ff80d527c88
      - newComputePipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff80d527c94
      - newComputePipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d527ca0
      - newComputePipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d527cac
      - newComputePipelineStateWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff80d527cb8
      - newDagStringWithGraphs:  : @24@0:8@16  imp=0x7ff80d527cc4
      - newFunctionWithGLCoreIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff80d527cd0
      - newFunctionWithGLCoreIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff80d527cdc
      - newFunctionWithGLESIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff80d527ce8
      - newFunctionWithGLESIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff80d527cf4
      - newFunctionWithGLIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff80d527d00
      - newFunctionWithGLIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff80d527d0c
      - newGLDrawable  : @16@0:8  imp=0x7ff80d527d18
      - newIndirectArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ff80d527d24
      - newIndirectArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff80d527d30
      - newLateEvalEvent  : @16@0:8  imp=0x7ff80d527d3c
      - newLibraryWithCIFilters:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff80d527d48
      - newLibraryWithCIFiltersForComputePipeline:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff80d527d54
      - newLibraryWithDAG:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff80d527d60
      - newLibraryWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d527d6c
      - newLibraryWithDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff80d527d78
      - newLibraryWithGraphs:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff80d527d84
      - newLibraryWithGraphsSPI:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff80d527d90
      - newLibraryWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff80d527d9c
      - newLibraryWithStitchedDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff80d527da8
      - newMotionEstimationPipelineWithDescriptor:  : @24@0:8@16  imp=0x7ff80d527db4
      - newPipelineLibraryWithFilePath:error:  : @32@0:8@16^@24  imp=0x7ff80d527dc0
      - newRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff80d527dcc
      - newRenderPipelineStateWithTileDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d527dd8
      - newRenderPipelineStateWithTileDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d527de4
      - newResourceGroupFromResources:count:  : @32@0:8r^@16Q24  imp=0x7ff80d527df0
      - newStructTypeWithSerializedData:  : @24@0:8@16  imp=0x7ff80d527dfc
      - newTextureLayoutWithDescriptor:isHeapOrBufferBacked:  : @28@0:8@16c24  imp=0x7ff80d527e08
      - newTextureWithBytesNoCopy:length:descriptor:deallocator:  : @48@0:8^v16Q24@32@?40  imp=0x7ff80d527e14
      - newTileRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff80d527e20
      - reserveGPUAddressRange:  : c32@0:8{_NSRange=QQ}16  imp=0x7ff80d527e2c
      - reserveResourceIndicesForResourceType:indices:indexCount:  : v40@0:8Q16^Q24Q32  imp=0x7ff80d527e38
      - resourcePatchingTypeForResourceType:  : Q24@0:8Q16  imp=0x7ff80d527e44
      - serializeComputePipelineDescriptor:  : @24@0:8@16  imp=0x7ff80d527e50
      - serializeRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ff80d527e5c
      - serializeStructType:  : @24@0:8@16  imp=0x7ff80d527e68
      - serializeStructType:version:  : @28@0:8@16I24  imp=0x7ff80d527e74
      - serializeTileRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ff80d527e80
      - setIndirectArgumentBufferDecodingData:  : v24@0:8@16  imp=0x7ff80d527e8c
      - setRawBVHBuilderPtr:  : v24@0:8@16  imp=0x7ff80d527e98
      - setShaderDebugInfoCaching:  : v20@0:8c16  imp=0x7ff80d527ea4
      - setupMPSFunctionTable:  : v24@0:8^{MPSFunctionTable=}16  imp=0x7ff80d527eb0
      - shaderDebugInfoCaching  : c16@0:8  imp=0x7ff80d527ebc
      - sparseTexturesSupport  : Q16@0:8  imp=0x7ff80d527ec8
      - startCollectingPipelineDescriptors  : v16@0:8  imp=0x7ff80d527ed4
      - startCollectingPipelineDescriptorsUsingPrefixForNames:  : v24@0:8@16  imp=0x7ff80d527ee0
      - supportsPrimitiveType:  : c24@0:8Q16  imp=0x7ff80d527eec
      - unmapShaderSampleBuffer  : v16@0:8  imp=0x7ff80d527ef8
      - writeMeshShaderEmulatorDataStructureHeader:meshShaderPSO:scalingFactor:  : v40@0:8^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16@24Q32  imp=0x7ff80d527f04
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

## MTLDrawable
  required_instance (6):
      - present  : v16@0:8  imp=0x7ff80d526390
      - addPresentedHandler:  : v24@0:8@?16  imp=0x7ff80d52639c
      - drawableID  : Q16@0:8  imp=0x7ff80d5263a8
      - presentAfterMinimumDuration:  : v24@0:8d16  imp=0x7ff80d5263b4
      - presentAtTime:  : v24@0:8d16  imp=0x7ff80d5263c0
      - presentedTime  : d16@0:8  imp=0x7ff80d5263cc
  property presentedTime : Td,R,N
  property drawableID : TQ,R,N

## MTLDrawableSPI
  required_instance (2):
      - status  : Q16@0:8  imp=0x7ff80d5263e0
      - addPresentScheduledHandler:  : v24@0:8@?16  imp=0x7ff80d5263ec
  optional_instance (1):
      - presentWithOptions:  : v24@0:8@16  imp=0x7ff80d527f18
  property status : TQ,R,N

## MTLDynamicLibrary
  required_instance (5):
      - device  : @16@0:8  imp=0x7ff80d526400
      - installName  : @16@0:8  imp=0x7ff80d52640c
      - label  : @16@0:8  imp=0x7ff80d526418
      - serializeToURL:error:  : c32@0:8@16^@24  imp=0x7ff80d526424
      - setLabel:  : v24@0:8@16  imp=0x7ff80d526430
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property installName : T@"NSString",R

## MTLDynamicLibrarySPI
  required_instance (15):
      - libraryPath  : @16@0:8  imp=0x7ff80d526448
      - importedSymbols  : @16@0:8  imp=0x7ff80d526454
      - setRelocations:  : v24@0:8@16  imp=0x7ff80d526460
      - binaryData  : @16@0:8  imp=0x7ff80d52646c
      - debugInstrumentationData  : @16@0:8  imp=0x7ff80d526478
      - exportedFunctions  : @16@0:8  imp=0x7ff80d526484
      - exportedVariables  : @16@0:8  imp=0x7ff80d526490
      - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d52649c
      - importedLibraries  : @16@0:8  imp=0x7ff80d5264a8
      - libraryUUID  : r^{?=[32C]}16@0:8  imp=0x7ff80d5264b4
      - reflectionData  : @16@0:8  imp=0x7ff80d5264c0
      - relocations  : @16@0:8  imp=0x7ff80d5264cc
      - serializeToURL:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80d5264d8
      - setDebugInstrumentationData:  : v24@0:8@16  imp=0x7ff80d5264e4
      - shaderValidationEnabled  : c16@0:8  imp=0x7ff80d5264f0
  property binaryData : T@"NSObject<OS_dispatch_data>",R
  property reflectionData : T@"NSObject<OS_dispatch_data>",R
  property exportedFunctions : T@"NSArray",R
  property exportedVariables : T@"NSArray",R
  property importedSymbols : T@"NSArray",R
  property importedLibraries : T@"NSArray",R
  property libraryPath : T@"NSString",R
  property libraryUUID : Tr^{?=[32C]},R
  property relocations : T@"NSArray",C,N
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",&,N
  property shaderValidationEnabled : Tc,R,N

## MTLEvent
  required_instance (3):
      - device  : @16@0:8  imp=0x7ff80d526508
      - label  : @16@0:8  imp=0x7ff80d526514
      - setLabel:  : v24@0:8@16  imp=0x7ff80d526520
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C

## MTLEventSPI
  required_instance (3):
      - enableBarrier  : c16@0:8  imp=0x7ff80d526538
      - setEnableBarrier:  : v20@0:8c16  imp=0x7ff80d526544
      - supportsRollback  : c16@0:8  imp=0x7ff80d526550
  property enableBarrier : Tc,N
  property supportsRollback : Tc,R

## MTLFence
  required_instance (3):
      - device  : @16@0:8  imp=0x7ff80d526568
      - label  : @16@0:8  imp=0x7ff80d526574
      - setLabel:  : v24@0:8@16  imp=0x7ff80d526580
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C

## MTLFenceSPI

## MTLFunction
  required_instance (13):
      - name  : @16@0:8  imp=0x7ff80d526598
      - options  : Q16@0:8  imp=0x7ff80d5265a4
      - device  : @16@0:8  imp=0x7ff80d5265b0
      - functionConstantsDictionary  : @16@0:8  imp=0x7ff80d5265bc
      - functionType  : Q16@0:8  imp=0x7ff80d5265c8
      - label  : @16@0:8  imp=0x7ff80d5265d4
      - newArgumentEncoderWithBufferIndex:  : @24@0:8Q16  imp=0x7ff80d5265e0
      - newArgumentEncoderWithBufferIndex:reflection:  : @32@0:8Q16^@24  imp=0x7ff80d5265ec
      - patchControlPointCount  : q16@0:8  imp=0x7ff80d5265f8
      - patchType  : Q16@0:8  imp=0x7ff80d526604
      - setLabel:  : v24@0:8@16  imp=0x7ff80d526610
      - stageInputAttributes  : @16@0:8  imp=0x7ff80d52661c
      - vertexAttributes  : @16@0:8  imp=0x7ff80d526628
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property functionType : TQ,R
  property patchType : TQ,R
  property patchControlPointCount : Tq,R
  property vertexAttributes : T@"NSArray",R
  property stageInputAttributes : T@"NSArray",R
  property name : T@"NSString",R
  property functionConstantsDictionary : T@"NSDictionary",R
  property options : TQ,R

## MTLFunctionConstantSPI
  required_instance (2):
      - newIndexedConstantArray  : @16@0:8  imp=0x7ff80d526640
      - newNamedConstantArray  : @16@0:8  imp=0x7ff80d52664c

## MTLFunctionHandle
  required_instance (3):
      - name  : @16@0:8  imp=0x7ff80d526660
      - device  : @16@0:8  imp=0x7ff80d52666c
      - functionType  : Q16@0:8  imp=0x7ff80d526678
  property functionType : TQ,R
  property name : T@"NSString",R
  property device : T@"<MTLDevice>",R

## MTLFunctionHandleSPI

## MTLFunctionLogDebugLocation
  required_instance (4):
      - URL  : @16@0:8  imp=0x7ff80d526690
      - functionName  : @16@0:8  imp=0x7ff80d52669c
      - column  : Q16@0:8  imp=0x7ff80d5266a8
      - line  : Q16@0:8  imp=0x7ff80d5266b4
  property functionName : T@"NSString",R,N
  property URL : T@"NSURL",R,N
  property line : TQ,R,N
  property column : TQ,R,N

## MTLFunctionSPI
  required_instance (23):
      - arguments  : @16@0:8  imp=0x7ff80d5266c8
      - importedSymbols  : @16@0:8  imp=0x7ff80d5266d4
      - setRelocations:  : v24@0:8@16  imp=0x7ff80d5266e0
      - bindings  : @16@0:8  imp=0x7ff80d5266ec
      - bitCodeHash  : r^{?=[32C]}16@0:8  imp=0x7ff80d5266f8
      - bitcodeData  : @16@0:8  imp=0x7ff80d526704
      - debugInstrumentationData  : @16@0:8  imp=0x7ff80d526710
      - filePath  : @16@0:8  imp=0x7ff80d52671c
      - functionHandle  : @16@0:8  imp=0x7ff80d526728
      - importedLibraries  : @16@0:8  imp=0x7ff80d526734
      - lineNumber  : q16@0:8  imp=0x7ff80d526740
      - newArgumentEncoderWithBufferIndex:pipelineLibrary:  : @32@0:8Q16@24  imp=0x7ff80d52674c
      - newArgumentEncoderWithBufferIndex:reflection:binaryArchives:  : @40@0:8Q16^@24@32  imp=0x7ff80d526758
      - newArgumentEncoderWithBufferIndex:reflection:pipelineLibrary:  : @40@0:8Q16^@24@32  imp=0x7ff80d526764
      - newFunctionWithPluginData:bitcodeType:  : @28@0:8@16C24  imp=0x7ff80d526770
      - reflectionWithOptions:  : @24@0:8Q16  imp=0x7ff80d52677c
      - reflectionWithOptions:binaryArchives:  : @32@0:8Q16@24  imp=0x7ff80d526788
      - reflectionWithOptions:completionHandler:  : v32@0:8Q16@?24  imp=0x7ff80d526794
      - reflectionWithOptions:pipelineLibrary:  : @32@0:8Q16@24  imp=0x7ff80d5267a0
      - relocations  : @16@0:8  imp=0x7ff80d5267ac
      - renderTargetArrayIndexType  : Q16@0:8  imp=0x7ff80d5267b8
      - returnType  : @16@0:8  imp=0x7ff80d5267c4
      - unpackedFilePath  : @16@0:8  imp=0x7ff80d5267d0
  property filePath : T@"NSString",R,C
  property lineNumber : Tq,R
  property unpackedFilePath : T@"NSString",R,C
  property renderTargetArrayIndexType : TQ,R
  property returnType : T@"MTLType",R
  property arguments : T@"NSArray",R
  property bindings : T@"NSArray",R
  property importedSymbols : T@"NSArray",R
  property importedLibraries : T@"NSArray",R
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",R,N
  property functionHandle : T@"<MTLFunctionHandle>",R,N
  property relocations : T@"NSArray",C,N

## MTLFunctionStitchingAttribute

## MTLFunctionStitchingInputBuiltin

## MTLFunctionStitchingInputNodeSPI
  required_instance (3):
      - bindIndex  : Q16@0:8  imp=0x7ff80d5267e8
      - initWithBindIndex:  : @24@0:8Q16  imp=0x7ff80d5267f4
      - setBindIndex:  : v24@0:8Q16  imp=0x7ff80d526800
  property bindIndex : TQ,N

## MTLFunctionStitchingNode

## MTLIOCommandBuffer
  required_instance (18):
      - error  : @16@0:8  imp=0x7ff80d526818
      - enqueue  : v16@0:8  imp=0x7ff80d526824
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ff80d526830
      - addBarrier  : v16@0:8  imp=0x7ff80d52683c
      - addCompletedHandler:  : v24@0:8@?16  imp=0x7ff80d526848
      - commit  : v16@0:8  imp=0x7ff80d526854
      - copyStatusToBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff80d526860
      - label  : @16@0:8  imp=0x7ff80d52686c
      - loadBuffer:offset:size:sourceHandle:sourceHandleOffset:  : v56@0:8@16Q24Q32@40Q48  imp=0x7ff80d526878
      - loadBytes:size:sourceHandle:sourceHandleOffset:  : v48@0:8^v16Q24@32Q40  imp=0x7ff80d526884
      - loadTexture:slice:level:size:sourceBytesPerRow:sourceBytesPerImage:destinationOrigin:sourceHandle:sourceHandleOffset:  : v120@0:8@16Q24Q32{?=QQQ}40Q64Q72{?=QQQ}80@104Q112  imp=0x7ff80d526890
      - popDebugGroup  : v16@0:8  imp=0x7ff80d52689c
      - setLabel:  : v24@0:8@16  imp=0x7ff80d5268a8
      - signalEvent:value:  : v32@0:8@16Q24  imp=0x7ff80d5268b4
      - status  : q16@0:8  imp=0x7ff80d5268c0
      - tryCancel  : v16@0:8  imp=0x7ff80d5268cc
      - waitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff80d5268d8
      - waitUntilCompleted  : v16@0:8  imp=0x7ff80d5268e4
  property label : T@"NSString",C
  property status : Tq,R
  property error : T@"NSError",R

## MTLIOCommandBufferSPI
  required_instance (4):
      - barrier  : v16@0:8  imp=0x7ff80d5268f8
      - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ff80d526904
      - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff80d526910
      - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d52691c
  property globalTraceObjectID : TQ,R,N

## MTLIOCommandQueue
  required_instance (5):
      - commandBuffer  : @16@0:8  imp=0x7ff80d526930
      - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ff80d52693c
      - enqueueBarrier  : v16@0:8  imp=0x7ff80d526948
      - label  : @16@0:8  imp=0x7ff80d526954
      - setLabel:  : v24@0:8@16  imp=0x7ff80d526960
  property label : T@"NSString",C

## MTLIOCommandQueueSPI
  required_instance (3):
      - barrier  : v16@0:8  imp=0x7ff80d526978
      - device  : @16@0:8  imp=0x7ff80d526984
      - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d526990
  property globalTraceObjectID : TQ,R,N
  property device : T@"<MTLDevice>",R

## MTLIOFileHandle
  required_instance (2):
      - label  : @16@0:8  imp=0x7ff80d5269a8
      - setLabel:  : v24@0:8@16  imp=0x7ff80d5269b4
  property label : T@"NSString",C

## MTLIOHandleSPI
  required_instance (8):
      - decompress:size:offset:stagingBuffer:stagingBufferSize:  : q56@0:8^v16Q24Q32^v40Q48  imp=0x7ff80d5269c8
      - getHandleOffset:offset:  : Q32@0:8Q16Q24  imp=0x7ff80d5269d4
      - globalTraceObjectID  : Q16@0:8  imp=0x7ff80d5269e0
      - read:size:offset:stagingBuffer:stagingBufferSize:  : q56@0:8^v16Q24Q32^v40Q48  imp=0x7ff80d5269ec
      - read:size:offset:stagingBuffer:stagingBufferSize:needsDecompress:  : q64@0:8^v16Q24Q32^v40Q48*56  imp=0x7ff80d5269f8
      - readIntoStagingBuffer:offset:stagingBuffer:stagingBufferSize:  : ^v48@0:8Q16Q24^v32Q40  imp=0x7ff80d526a04
      - readIntoStagingBuffer:offset:stagingBuffer:stagingBufferSize:needsDecompress:  : ^v56@0:8Q16Q24^v32Q40*48  imp=0x7ff80d526a10
      - stagingBufferSize:offset:  : Q32@0:8Q16Q24  imp=0x7ff80d526a1c
  optional_instance (1):
      - vnioID  : I16@0:8  imp=0x7ff80d527f30
  property globalTraceObjectID : TQ,R,N
  property vnioID : TI,?,R

## MTLIOScratchBuffer
  required_instance (1):
      - buffer  : @16@0:8  imp=0x7ff80d526a30
  property buffer : T@"<MTLBuffer>",R

## MTLIOScratchBufferAllocator
  required_instance (1):
      - newScratchBufferWithMinimumSize:  : @24@0:8Q16  imp=0x7ff80d526a48

## MTLIndirectComputeCommand
  required_instance (11):
      - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d526a60
      - clearBarrier  : v16@0:8  imp=0x7ff80d526a6c
      - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff80d526a78
      - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff80d526a84
      - reset  : v16@0:8  imp=0x7ff80d526a90
      - setBarrier  : v16@0:8  imp=0x7ff80d526a9c
      - setComputePipelineState:  : v24@0:8@16  imp=0x7ff80d526aa8
      - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ff80d526ab4
      - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff80d526ac0
      - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ff80d526acc
      - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d526ad8

## MTLIndirectComputeCommandSPI
  required_instance (12):
      - dispatchThreadgroupsArguments  : @16@0:8  imp=0x7ff80d526af0
      - dispatchThreadsArguments  : @16@0:8  imp=0x7ff80d526afc
      - getCommandType  : Q16@0:8  imp=0x7ff80d526b08
      - getImageBlockSize  : @16@0:8  imp=0x7ff80d526b14
      - getKernelAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ff80d526b20
      - getKernelBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80d526b2c
      - getKernelBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ff80d526b38
      - getOptimizedStatus  : Q16@0:8  imp=0x7ff80d526b44
      - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ff80d526b50
      - getStageInRegion  : {?={?=QQQ}{?=QQQ}}16@0:8  imp=0x7ff80d526b5c
      - getThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ff80d526b68
      - hasBarrier  : c16@0:8  imp=0x7ff80d526b74

## MTLIndirectRenderCommand
  required_instance (16):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d526b88
      - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d526b94
      - clearBarrier  : v16@0:8  imp=0x7ff80d526ba0
      - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ff80d526bac
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ff80d526bb8
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff80d526bc4
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff80d526bd0
      - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v96@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88  imp=0x7ff80d526bdc
      - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ff80d526be8
      - reset  : v16@0:8  imp=0x7ff80d526bf4
      - setBarrier  : v16@0:8  imp=0x7ff80d526c00
      - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d526c0c
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d526c18
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d526c24
      - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff80d526c30
      - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff80d526c3c

## MTLIndirectRenderCommandSPI
  required_instance (25):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d526c50
      - clearBarrier  : v16@0:8  imp=0x7ff80d526c5c
      - drawArguments  : @16@0:8  imp=0x7ff80d526c68
      - drawIndexedArguments  : @16@0:8  imp=0x7ff80d526c74
      - drawIndexedPatchesArguments  : @16@0:8  imp=0x7ff80d526c80
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff80d526c8c
      - drawMeshThreadgroupsArguments  : @16@0:8  imp=0x7ff80d526c98
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff80d526ca4
      - drawMeshThreadsArguments  : @16@0:8  imp=0x7ff80d526cb0
      - drawPatchesArguments  : @16@0:8  imp=0x7ff80d526cbc
      - getCommandType  : Q16@0:8  imp=0x7ff80d526cc8
      - getFragmentBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80d526cd4
      - getFragmentBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ff80d526ce0
      - getMeshBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80d526cec
      - getObjectBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80d526cf8
      - getObjectThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ff80d526d04
      - getOptimizedStatus  : Q16@0:8  imp=0x7ff80d526d10
      - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ff80d526d1c
      - getTessellationFactorArguments  : @16@0:8  imp=0x7ff80d526d28
      - getVertexAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ff80d526d34
      - getVertexBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80d526d40
      - getVertexBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ff80d526d4c
      - hasBarrier  : c16@0:8  imp=0x7ff80d526d58
      - setBarrier  : v16@0:8  imp=0x7ff80d526d64
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d526d70

## MTLIntersectionFunctionTable
  required_instance (11):
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d526d88
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d526d94
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80d526da0
      - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d526dac
      - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d526db8
      - setOpaqueCurveIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d526dc4
      - setOpaqueCurveIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff80d526dd0
      - setOpaqueTriangleIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d526ddc
      - setOpaqueTriangleIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff80d526de8
      - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d526df4
      - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d526e00
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLIntersectionFunctionTableSPI
  required_instance (2):
      - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80d526e18
      - gpuHandle  : Q16@0:8  imp=0x7ff80d526e24
  optional_instance (6):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff80d527f48
      - globalBuffer  : @16@0:8  imp=0x7ff80d527f54
      - globalBufferOffset  : Q16@0:8  imp=0x7ff80d527f60
      - resourceIndex  : Q16@0:8  imp=0x7ff80d527f6c
      - setGlobalBuffer:  : v24@0:8@16  imp=0x7ff80d527f78
      - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ff80d527f84
  property resourceIndex : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property globalBuffer : T@"<MTLBuffer>",?,&,N
  property globalBufferOffset : TQ,?,N
  property gpuHandle : TQ,R

## MTLLibrary
  required_instance (13):
      - type  : q16@0:8  imp=0x7ff80d526e38
      - device  : @16@0:8  imp=0x7ff80d526e44
      - functionNames  : @16@0:8  imp=0x7ff80d526e50
      - installName  : @16@0:8  imp=0x7ff80d526e5c
      - label  : @16@0:8  imp=0x7ff80d526e68
      - newFunctionWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d526e74
      - newFunctionWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d526e80
      - newFunctionWithName:  : @24@0:8@16  imp=0x7ff80d526e8c
      - newFunctionWithName:constantValues:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff80d526e98
      - newFunctionWithName:constantValues:error:  : @40@0:8@16@24^@32  imp=0x7ff80d526ea4
      - newIntersectionFunctionWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80d526eb0
      - newIntersectionFunctionWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80d526ebc
      - setLabel:  : v24@0:8@16  imp=0x7ff80d526ec8
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property functionNames : T@"NSArray",R
  property type : Tq,R
  property installName : T@"NSString",R

## MTLLibrarySPI
  required_instance (13):
      - bitcodeData  : @16@0:8  imp=0x7ff80d526ee0
      - externFunctionNames  : @16@0:8  imp=0x7ff80d526eec
      - libraryIdentifier  : @16@0:8  imp=0x7ff80d526ef8
      - newExternFunctionWithName:  : @24@0:8@16  imp=0x7ff80d526f04
      - newFunctionWithDescriptor:destinationArchive:error:  : @40@0:8@16@24^@32  imp=0x7ff80d526f10
      - newFunctionWithName:constantValues:functionCache:error:  : @48@0:8@16@24@32^@40  imp=0x7ff80d526f1c
      - newFunctionWithName:constantValues:pipelineLibrary:completionHandler:  : v48@0:8@16@24@32@?40  imp=0x7ff80d526f28
      - newFunctionWithName:constantValues:pipelineLibrary:error:  : @48@0:8@16@24@32^@40  imp=0x7ff80d526f34
      - overrideTriple  : @16@0:8  imp=0x7ff80d526f40
      - serializeToURL:error:  : c32@0:8@16^@24  imp=0x7ff80d526f4c
      - setOverrideTriple:  : v24@0:8@16  imp=0x7ff80d526f58
      - setShaderValidationEnabled:  : v20@0:8c16  imp=0x7ff80d526f64
      - shaderValidationEnabled  : c16@0:8  imp=0x7ff80d526f70
  property overrideTriple : T@"NSString",C
  property shaderValidationEnabled : Tc,N
  property externFunctionNames : T@"NSArray",R
  property bitcodeData : T@"NSData",R
  property libraryIdentifier : T@"NSUUID",R,C

## MTLLogState
  required_instance (1):
      - addLogHandler:  : v24@0:8@?16  imp=0x7ff80d526f88

## MTLObjectPayloadBinding
  required_instance (2):
      - objectPayloadAlignment  : Q16@0:8  imp=0x7ff80d526fa0
      - objectPayloadDataSize  : Q16@0:8  imp=0x7ff80d526fac
  property objectPayloadAlignment : TQ,R
  property objectPayloadDataSize : TQ,R

## MTLParallelRenderCommandEncoder
  required_instance (7):
      - renderCommandEncoder  : @16@0:8  imp=0x7ff80d526fc0
      - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d526fcc
      - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d526fd8
      - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ff80d526fe4
      - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ff80d526ff0
      - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ff80d526ffc
      - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ff80d527008

## MTLPipelineCache

## MTLPipelineLibrary

## MTLPipelineLibrarySPI
  required_instance (13):
      - device  : @16@0:8  imp=0x7ff80d527020
      - disableRunTimeCompilation  : c16@0:8  imp=0x7ff80d52702c
      - functionCache  : @16@0:8  imp=0x7ff80d527038
      - label  : @16@0:8  imp=0x7ff80d527044
      - metallibPaths  : @16@0:8  imp=0x7ff80d527050
      - newComputePipelineDescriptorWithName:error:  : @32@0:8@16^@24  imp=0x7ff80d52705c
      - newComputePipelineStateWithName:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d527068
      - newRenderPipelineDescriptorWithName:error:  : @32@0:8@16^@24  imp=0x7ff80d527074
      - newRenderPipelineStateWithName:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80d527080
      - pipelineCache  : @16@0:8  imp=0x7ff80d52708c
      - pipelineNames  : @16@0:8  imp=0x7ff80d527098
      - setDisableRunTimeCompilation:  : v20@0:8c16  imp=0x7ff80d5270a4
      - setLabel:  : v24@0:8@16  imp=0x7ff80d5270b0
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property pipelineNames : T@"NSArray",R
  property disableRunTimeCompilation : Tc
  property pipelineCache : T@"<MTLPipelineCache>",R,N
  property functionCache : T@"<MTLPipelineCache>",R,N
  property metallibPaths : T@"NSArray",R

## MTLPipelineStateBinary
  required_instance (2):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff80d5270c8
      - binary  : @16@0:8  imp=0x7ff80d5270d4
  optional_instance (1):
      - debugIdentifier  : Q16@0:8  imp=0x7ff80d527f98
  property binary : T@"NSData",R
  property uniqueIdentifier : TQ,R
  property debugIdentifier : TQ,?,R

## MTLProgramAddressTable
  required_instance (3):
      - binaryMappingsEncoderInternal  : @16@0:8  imp=0x7ff80d5270e8
      - binaryMappingsPerInvocation  : @16@0:8  imp=0x7ff80d5270f4
      - encoderInternalBinaries  : @16@0:8  imp=0x7ff80d527100
  property binaryMappingsEncoderInternal : T@"NSArray",R
  property binaryMappingsPerInvocation : T@"NSArray",R
  property encoderInternalBinaries : T@"NSDictionary",R

## MTLProgramAddressTableMappedBinary
  required_instance (4):
      - type  : @16@0:8  imp=0x7ff80d527118
      - binaryUniqueId  : Q16@0:8  imp=0x7ff80d527124
      - mappedAddress  : Q16@0:8  imp=0x7ff80d527130
      - mappedSize  : Q16@0:8  imp=0x7ff80d52713c
  property mappedAddress : TQ,R
  property mappedSize : TQ,R
  property binaryUniqueId : TQ,R
  property type : T@"NSString",R

## MTLRasterizationRateMap
  required_instance (10):
      - copyParameterDataToBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff80d527150
      - device  : @16@0:8  imp=0x7ff80d52715c
      - label  : @16@0:8  imp=0x7ff80d527168
      - layerCount  : Q16@0:8  imp=0x7ff80d527174
      - mapPhysicalToScreenCoordinates:forLayer:  : {?=ff}32@0:8{?=ff}16Q24  imp=0x7ff80d527180
      - mapScreenToPhysicalCoordinates:forLayer:  : {?=ff}32@0:8{?=ff}16Q24  imp=0x7ff80d52718c
      - parameterBufferSizeAndAlign  : {?=QQ}16@0:8  imp=0x7ff80d527198
      - physicalGranularity  : {?=QQQ}16@0:8  imp=0x7ff80d5271a4
      - physicalSizeForLayer:  : {?=QQQ}24@0:8Q16  imp=0x7ff80d5271b0
      - screenSize  : {?=QQQ}16@0:8  imp=0x7ff80d5271bc
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property screenSize : T{?=QQQ},R
  property physicalGranularity : T{?=QQQ},R
  property layerCount : TQ,R
  property parameterBufferSizeAndAlign : T{?=QQ},R

## MTLRasterizationRateMapDescriptorSPI
  required_instance (11):
      - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d5271d0
      - layerPointer:  : r^@24@0:8^Q16  imp=0x7ff80d5271dc
      - minFactor  : f16@0:8  imp=0x7ff80d5271e8
      - mutability  : Q16@0:8  imp=0x7ff80d5271f4
      - initWithScreenSize:  : @40@0:8{?=QQQ}16  imp=0x7ff80d527200
      - setMinFactor:  : v20@0:8f16  imp=0x7ff80d52720c
      - setMutability:  : v24@0:8Q16  imp=0x7ff80d527218
      - setSkipSampleValidationAndApplySampleAtTileGranularity:  : v20@0:8c16  imp=0x7ff80d527224
      - setSkipSampleValidationAndInterpolation:  : v20@0:8c16  imp=0x7ff80d527230
      - skipSampleValidationAndApplySampleAtTileGranularity  : c16@0:8  imp=0x7ff80d52723c
      - skipSampleValidationAndInterpolation  : c16@0:8  imp=0x7ff80d527248
  property skipSampleValidationAndInterpolation : Tc,N
  property skipSampleValidationAndApplySampleAtTileGranularity : Tc,N
  property mutability : TQ,N
  property minFactor : Tf,N

## MTLRasterizationRateMapSPI
  required_instance (4):
      - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d527260
      - minFactor  : f16@0:8  imp=0x7ff80d52726c
      - mutability  : Q16@0:8  imp=0x7ff80d527278
      - resetUsingDescriptor:  : v24@0:8@16  imp=0x7ff80d527284
  property mutability : TQ,R,N
  property minFactor : Tf,R,N

## MTLRelocation
  required_instance (1):
      - symbolName  : @16@0:8  imp=0x7ff80d527298
  property symbolName : T@"NSString",R,N

## MTLRenderPipelineState
  required_instance (18):
      - maxTotalThreadgroupsPerMeshGrid  : Q16@0:8  imp=0x7ff80d5272b0
      - device  : @16@0:8  imp=0x7ff80d5272bc
      - functionHandleWithFunction:stage:  : @32@0:8@16Q24  imp=0x7ff80d5272c8
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d5272d4
      - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ff80d5272e0
      - imageblockSampleLength  : Q16@0:8  imp=0x7ff80d5272ec
      - label  : @16@0:8  imp=0x7ff80d5272f8
      - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ff80d527304
      - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ff80d527310
      - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff80d52731c
      - meshThreadExecutionWidth  : Q16@0:8  imp=0x7ff80d527328
      - newIntersectionFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ff80d527334
      - newRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff80d527340
      - newVisibleFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ff80d52734c
      - objectThreadExecutionWidth  : Q16@0:8  imp=0x7ff80d527358
      - shaderValidation  : q16@0:8  imp=0x7ff80d527364
      - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ff80d527370
      - threadgroupSizeMatchesTileSize  : c16@0:8  imp=0x7ff80d52737c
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

## MTLResource
  required_instance (14):
      - resourceOptions  : Q16@0:8  imp=0x7ff80d527390
      - allocatedSize  : Q16@0:8  imp=0x7ff80d52739c
      - cpuCacheMode  : Q16@0:8  imp=0x7ff80d5273a8
      - device  : @16@0:8  imp=0x7ff80d5273b4
      - hazardTrackingMode  : Q16@0:8  imp=0x7ff80d5273c0
      - heap  : @16@0:8  imp=0x7ff80d5273cc
      - heapOffset  : Q16@0:8  imp=0x7ff80d5273d8
      - isAliasable  : c16@0:8  imp=0x7ff80d5273e4
      - label  : @16@0:8  imp=0x7ff80d5273f0
      - makeAliasable  : v16@0:8  imp=0x7ff80d5273fc
      - setLabel:  : v24@0:8@16  imp=0x7ff80d527408
      - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ff80d527414
      - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff80d527420
      - storageMode  : Q16@0:8  imp=0x7ff80d52742c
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
      - isWriteComplete  : c16@0:8  imp=0x7ff80d527440
      - allocationID  : Q16@0:8  imp=0x7ff80d52744c
      - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ff80d527458
      - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ff80d527464
      - doesAliasResource:  : c24@0:8@16  imp=0x7ff80d527470
      - isComplete  : c16@0:8  imp=0x7ff80d52747c
      - isPurgeable  : c16@0:8  imp=0x7ff80d527488
      - protectionOptions  : Q16@0:8  imp=0x7ff80d527494
      - responsibleProcess  : i16@0:8  imp=0x7ff80d5274a0
      - setResponsibleProcess:  : v20@0:8i16  imp=0x7ff80d5274ac
      - unfilteredResourceOptions  : Q16@0:8  imp=0x7ff80d5274b8
      - waitUntilComplete  : v16@0:8  imp=0x7ff80d5274c4
  optional_instance (1):
      - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ff80d527fb0
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R

## MTLSamplerState
  required_instance (3):
      - device  : @16@0:8  imp=0x7ff80d5274d8
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d5274e4
      - label  : @16@0:8  imp=0x7ff80d5274f0
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLSamplerStateSPI
  required_instance (1):
      - pixelFormat  : Q16@0:8  imp=0x7ff80d527508
  optional_instance (4):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff80d527fc8
      - gpuAddress  : Q16@0:8  imp=0x7ff80d527fd4
      - gpuHandle  : Q16@0:8  imp=0x7ff80d527fe0
      - resourceIndex  : Q16@0:8  imp=0x7ff80d527fec
  property pixelFormat : TQ,R,N
  property resourceIndex : TQ,?,R,N
  property gpuAddress : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property gpuHandle : TQ,?,R

## MTLSharedEvent
  required_instance (5):
      - newSharedEventHandle  : @16@0:8  imp=0x7ff80d527520
      - notifyListener:atValue:block:  : v40@0:8@16Q24@?32  imp=0x7ff80d52752c
      - setSignaledValue:  : v24@0:8Q16  imp=0x7ff80d527538
      - signaledValue  : Q16@0:8  imp=0x7ff80d527544
      - waitUntilSignaledValue:timeoutMS:  : c32@0:8Q16Q24  imp=0x7ff80d527550
  property signaledValue : TQ

## MTLSharedEventSPI
  required_instance (2):
      - IOSurfaceSharedEvent  : @16@0:8  imp=0x7ff80d527568
      - supportsRollback  : c16@0:8  imp=0x7ff80d527574
  property IOSurfaceSharedEvent : T@"IOSurfaceSharedEvent",R,N
  property supportsRollback : Tc,R

## MTLTexture
  required_instance (34):
      - swizzle  : {?=CCCC}16@0:8  imp=0x7ff80d527588
      - compressionType  : q16@0:8  imp=0x7ff80d527594
      - allowGPUOptimizedContents  : c16@0:8  imp=0x7ff80d5275a0
      - arrayLength  : Q16@0:8  imp=0x7ff80d5275ac
      - buffer  : @16@0:8  imp=0x7ff80d5275b8
      - bufferBytesPerRow  : Q16@0:8  imp=0x7ff80d5275c4
      - bufferOffset  : Q16@0:8  imp=0x7ff80d5275d0
      - depth  : Q16@0:8  imp=0x7ff80d5275dc
      - getBytes:bytesPerRow:bytesPerImage:fromRegion:mipmapLevel:slice:  : v104@0:8^v16Q24Q32{?={?=QQQ}{?=QQQ}}40Q88Q96  imp=0x7ff80d5275e8
      - getBytes:bytesPerRow:fromRegion:mipmapLevel:  : v88@0:8^v16Q24{?={?=QQQ}{?=QQQ}}32Q80  imp=0x7ff80d5275f4
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d527600
      - height  : Q16@0:8  imp=0x7ff80d52760c
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ff80d527618
      - iosurfacePlane  : Q16@0:8  imp=0x7ff80d527624
      - isFramebufferOnly  : c16@0:8  imp=0x7ff80d527630
      - isShareable  : c16@0:8  imp=0x7ff80d52763c
      - mipmapLevelCount  : Q16@0:8  imp=0x7ff80d527648
      - newRemoteTextureViewForDevice:  : @24@0:8@16  imp=0x7ff80d527654
      - newSharedTextureHandle  : @16@0:8  imp=0x7ff80d527660
      - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ff80d52766c
      - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ff80d527678
      - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ff80d527684
      - parentRelativeLevel  : Q16@0:8  imp=0x7ff80d527690
      - parentRelativeSlice  : Q16@0:8  imp=0x7ff80d52769c
      - parentTexture  : @16@0:8  imp=0x7ff80d5276a8
      - pixelFormat  : Q16@0:8  imp=0x7ff80d5276b4
      - remoteStorageTexture  : @16@0:8  imp=0x7ff80d5276c0
      - replaceRegion:mipmapLevel:slice:withBytes:bytesPerRow:bytesPerImage:  : v104@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72r^v80Q88Q96  imp=0x7ff80d5276cc
      - replaceRegion:mipmapLevel:withBytes:bytesPerRow:  : v88@0:8{?={?=QQQ}{?=QQQ}}16Q64r^v72Q80  imp=0x7ff80d5276d8
      - rootResource  : @16@0:8  imp=0x7ff80d5276e4
      - sampleCount  : Q16@0:8  imp=0x7ff80d5276f0
      - textureType  : Q16@0:8  imp=0x7ff80d5276fc
      - usage  : Q16@0:8  imp=0x7ff80d527708
      - width  : Q16@0:8  imp=0x7ff80d527714
  optional_instance (3):
      - tailSizeInBytes  : Q16@0:8  imp=0x7ff80d528000
      - firstMipmapInTail  : Q16@0:8  imp=0x7ff80d52800c
      - isSparse  : c16@0:8  imp=0x7ff80d528018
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

## MTLTextureBinding
  required_instance (4):
      - textureDataType  : Q16@0:8  imp=0x7ff80d527728
      - arrayLength  : Q16@0:8  imp=0x7ff80d527734
      - textureType  : Q16@0:8  imp=0x7ff80d527740
      - isDepthTexture  : c16@0:8  imp=0x7ff80d52774c
  property textureType : TQ,R
  property textureDataType : TQ,R
  property depthTexture : Tc,R,GisDepthTexture
  property arrayLength : TQ,R

## MTLTextureImplementation
  required_instance (1):
      - formattedDescription:  : @24@0:8Q16  imp=0x7ff80d527760

## MTLTextureSPI
  required_instance (12):
      - colorSpaceConversionMatrix  : Q16@0:8  imp=0x7ff80d527778
      - compressionFeedback  : q16@0:8  imp=0x7ff80d527784
      - compressionFootprint  : Q16@0:8  imp=0x7ff80d527790
      - didModifyData  : v16@0:8  imp=0x7ff80d52779c
      - gpuHandle  : Q16@0:8  imp=0x7ff80d5277a8
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ff80d5277b4
      - iosurfacePlane  : Q16@0:8  imp=0x7ff80d5277c0
      - isCompressed  : c16@0:8  imp=0x7ff80d5277cc
      - isDrawable  : c16@0:8  imp=0x7ff80d5277d8
      - numFaces  : Q16@0:8  imp=0x7ff80d5277e4
      - rotation  : Q16@0:8  imp=0x7ff80d5277f0
      - swizzleKey  : I16@0:8  imp=0x7ff80d5277fc
  optional_instance (10):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff80d528030
      - canGenerateMipmapLevels  : c16@0:8  imp=0x7ff80d52803c
      - generateMipmapLevel:slice:  : v32@0:8Q16Q24  imp=0x7ff80d528048
      - gpuAddress  : Q16@0:8  imp=0x7ff80d528054
      - newCompressedTextureViewWithPixelFormat:textureType:level:slice:  : @48@0:8Q16Q24Q32Q40  imp=0x7ff80d528060
      - newTextureViewWithPixelFormat:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff80d52806c
      - newTextureViewWithPixelFormat:textureType:levels:slices:resourceIndex:  : @72@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48Q64  imp=0x7ff80d528078
      - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @76@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64Q68  imp=0x7ff80d528084
      - resourceIndex  : Q16@0:8  imp=0x7ff80d528090
      - sparseSurfaceDefaultValue  : Q16@0:8  imp=0x7ff80d52809c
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

## MTLThreadgroupBinding
  required_instance (2):
      - threadgroupMemoryDataSize  : Q16@0:8  imp=0x7ff80d527810
      - threadgroupMemoryAlignment  : Q16@0:8  imp=0x7ff80d52781c
  property threadgroupMemoryAlignment : TQ,R
  property threadgroupMemoryDataSize : TQ,R

## MTLVisibleFunctionTable
  required_instance (3):
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80d527830
      - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff80d52783c
      - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d527848
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLVisibleFunctionTableSPI
  required_instance (9):
      - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80d527860
      - gpuAddress  : Q16@0:8  imp=0x7ff80d52786c
      - gpuHandle  : Q16@0:8  imp=0x7ff80d527878
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80d527884
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80d527890
      - setValue:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80d52789c
      - setValue:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff80d5278a8
      - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80d5278b4
      - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80d5278c0
  optional_instance (6):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff80d5280b0
      - globalBuffer  : @16@0:8  imp=0x7ff80d5280bc
      - globalBufferOffset  : Q16@0:8  imp=0x7ff80d5280c8
      - resourceIndex  : Q16@0:8  imp=0x7ff80d5280d4
      - setGlobalBuffer:  : v24@0:8@16  imp=0x7ff80d5280e0
      - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ff80d5280ec
  property resourceIndex : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property globalBuffer : T@"<MTLBuffer>",?,&,N
  property globalBufferOffset : TQ,?,N
  property gpuHandle : TQ,R
  property gpuAddress : TQ,R,N

## NSCoding
  required_instance (2):
      - encodeWithCoder:  : v24@0:8@16  imp=0x7ff80d5278d8
      - initWithCoder:  : @24@0:8@16  imp=0x7ff80d5278e4

## NSCopying
  required_instance (1):
      - copyWithZone:  : @24@0:8^{_NSZone=}16  imp=0x7ff80d5278f8

## NSObject
  required_instance (19):
      - release  : Vv16@0:8  imp=0x7ff80d527910
      - isProxy  : c16@0:8  imp=0x7ff80d52791c
      - autorelease  : @16@0:8  imp=0x7ff80d527928
      - class  : #16@0:8  imp=0x7ff80d527934
      - conformsToProtocol:  : c24@0:8@16  imp=0x7ff80d527940
      - description  : @16@0:8  imp=0x7ff80d52794c
      - hash  : Q16@0:8  imp=0x7ff80d527958
      - isEqual:  : c24@0:8@16  imp=0x7ff80d527964
      - isKindOfClass:  : c24@0:8#16  imp=0x7ff80d527970
      - isMemberOfClass:  : c24@0:8#16  imp=0x7ff80d52797c
      - performSelector:  : @24@0:8:16  imp=0x7ff80d527988
      - performSelector:withObject:  : @32@0:8:16@24  imp=0x7ff80d527994
      - performSelector:withObject:withObject:  : @40@0:8:16@24@32  imp=0x7ff80d5279a0
      - respondsToSelector:  : c24@0:8:16  imp=0x7ff80d5279ac
      - retain  : @16@0:8  imp=0x7ff80d5279b8
      - retainCount  : Q16@0:8  imp=0x7ff80d5279c4
      - self  : @16@0:8  imp=0x7ff80d5279d0
      - superclass  : #16@0:8  imp=0x7ff80d5279dc
      - zone  : ^{_NSZone=}16@0:8  imp=0x7ff80d5279e8
  optional_instance (1):
      - debugDescription  : @16@0:8  imp=0x7ff80d528100
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C

## NSSecureCoding
  required_class (1):
      - supportsSecureCoding  : c16@0:8  imp=0x7ff80d5240e0

# Categories

## NSProcessInfo (MTLDeviceCertification)
    - hasPerformanceProfile:  : c24@0:8q16  imp=0x7ff80d3ce7be
    - isDeviceCertifiedFor:  : c24@0:8q16  imp=0x7ff80d3ce79f

## NSError (MTLCaptureError)
    - initWithIOAccelError:  : @24@0:8q16  imp=0x7ff80d4c97e2
    + - errorWithMTLCaptureErrorCode:  : @24@0:8q16  imp=0x7ff80d45c3c1
