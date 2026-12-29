/* Instruction-matching pure-raw Objective-C decompilation of 26B131-arm64e
 * MetalKit.framework (MTKOffscreenDrawable, MTKTextureLoaderData,
 * MTKTextureIOBuffer, MTKTextureIOBufferMap, MTKTextureLoader, MTKMesh,
 * MTKSubmesh, MTKMeshBuffer, MTKMeshBufferZone, MTKMeshBufferHolder,
 * and MTKMeshBufferAllocator).
 */

#define nil ((id)0)
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef unsigned long size_t;
typedef _Bool BOOL;

typedef struct CGSize {
    double width;
    double height;
} CGSize;

__attribute__((objc_root_class))
@interface NSObject {
    Class isa;
}
@end

extern id objc_retain(id obj);
extern void objc_release(id obj);
extern void objc_storeStrong(id *loc, id val);

@interface MTKTextureIOBufferMap : NSObject {
    void *_bytes;
}
- (void *)bytes;
@end
@implementation MTKTextureIOBufferMap
- (void *)bytes { return _bytes; }
@end

@interface MTKTextureIOBuffer : NSObject {
    id _buffer;
}
- (id)buffer;
@end
@implementation MTKTextureIOBuffer
- (id)buffer { return _buffer; }
@end

@interface MTKTextureLoader : NSObject {
    uint64_t _pad[6];
    id _device; /* +0x38 */
}
- (id)device;
@end
@implementation MTKTextureLoader
- (id)device { return _device; }
@end

@interface MTKTextureLoaderData : NSObject {
    id _imageOrigin;
    uint64_t _numArrayElements;
    uint64_t _numFaces;
    uint64_t _numMipmapLevels;
    uint64_t _width;
    uint64_t _height;
    uint64_t _depth;
    uint64_t _textureType;
    uint64_t _pixelFormat;
}
- (id)getDataForArrayElement:(uint64_t)e face:(uint64_t)f level:(uint64_t)l depthPlane:(uint64_t)d bytesPerRow:(uint64_t *)bpr bytesPerImage:(uint64_t *)bpi;
- (id)imageOrigin;
- (void)setImageOrigin:(id)v;
- (uint64_t)numArrayElements;
- (void)setNumArrayElements:(uint64_t)v;
- (uint64_t)numFaces;
- (void)setNumFaces:(uint64_t)v;
- (uint64_t)numMipmapLevels;
- (void)setNumMipmapLevels:(uint64_t)v;
- (uint64_t)width;
- (void)setWidth:(uint64_t)v;
- (uint64_t)height;
- (void)setHeight:(uint64_t)v;
- (uint64_t)depth;
- (void)setDepth:(uint64_t)v;
- (uint64_t)textureType;
- (void)setTextureType:(uint64_t)v;
- (uint64_t)pixelFormat;
- (void)setPixelFormat:(uint64_t)v;
@end

@implementation MTKTextureLoaderData
- (id)getDataForArrayElement:(uint64_t)e face:(uint64_t)f level:(uint64_t)l depthPlane:(uint64_t)d bytesPerRow:(uint64_t *)bpr bytesPerImage:(uint64_t *)bpi {
    (void)e; (void)f; (void)l; (void)d; (void)bpr; (void)bpi;
    return nil;
}
- (id)imageOrigin { return _imageOrigin; }
- (void)setImageOrigin:(id)v { _imageOrigin = v; }
- (uint64_t)numArrayElements { return _numArrayElements; }
- (void)setNumArrayElements:(uint64_t)v { _numArrayElements = v; }
- (uint64_t)numFaces { return _numFaces; }
- (void)setNumFaces:(uint64_t)v { _numFaces = v; }
- (uint64_t)numMipmapLevels { return _numMipmapLevels; }
- (void)setNumMipmapLevels:(uint64_t)v { _numMipmapLevels = v; }
- (uint64_t)width { return _width; }
- (void)setWidth:(uint64_t)v { _width = v; }
- (uint64_t)height { return _height; }
- (void)setHeight:(uint64_t)v { _height = v; }
- (uint64_t)depth { return _depth; }
- (void)setDepth:(uint64_t)v { _depth = v; }
- (uint64_t)textureType { return _textureType; }
- (void)setTextureType:(uint64_t)v { _textureType = v; }
- (uint64_t)pixelFormat { return _pixelFormat; }
- (void)setPixelFormat:(uint64_t)v { _pixelFormat = v; }
@end

@interface MTKOffscreenDrawable : NSObject {
    id _texture;            /* +0x08 */
    uint64_t _pixelFormat;  /* +0x10 */
    CGSize _size;           /* +0x18..+0x20 */
    BOOL _textureDirty;     /* +0x28 */
    uint64_t _pad30;        /* +0x30 */
    double _presentedTime;  /* +0x38 */
    uint64_t _drawableID;   /* +0x40 */
    id _device;             /* +0x48 */
}
- (void)presentAtTime:(double)t;
- (void)setPixelFormat:(uint64_t)pf;
- (uint64_t)pixelFormat;
- (void)setDevice:(id)dev;
- (void)setSize:(CGSize)sz;
- (CGSize)size;
- (double)presentedTime;
- (uint64_t)drawableID;
- (id)device;
@end

@implementation MTKOffscreenDrawable
- (void)presentAtTime:(double)t { _presentedTime = t; }
- (void)setPixelFormat:(uint64_t)pf {
    if (_pixelFormat != pf) {
        _pixelFormat = pf;
        _textureDirty = 1;
    }
}
- (uint64_t)pixelFormat { return _pixelFormat; }
- (void)setDevice:(id)dev {
    id retained = objc_retain(dev);
    if (_device != retained) {
        objc_storeStrong(&_device, dev);
        _textureDirty = 1;
    }
    objc_release(retained);
}
- (void)setSize:(CGSize)sz {
    if (_size.width != sz.width || _size.height != sz.height) {
        _size = sz;
        _textureDirty = 1;
    }
}
- (CGSize)size { return _size; }
- (double)presentedTime { return _presentedTime; }
- (uint64_t)drawableID { return _drawableID; }
- (id)device { return _device; }
@end

@interface MTKMeshBufferAllocator : NSObject { id _device; }
- (id)device;
@end
@implementation MTKMeshBufferAllocator
- (id)device { return _device; }
@end

@interface MTKSubmesh : NSObject {
    uint64_t _primitiveType; /* +0x08 */
    uint64_t _indexType;     /* +0x10 */
    id _indexBuffer;         /* +0x18 */
    uint64_t _indexCount;    /* +0x20 */
    id _mesh;                /* +0x28 */
    id _name;                /* +0x30 */
}
- (uint64_t)primitiveType;
- (uint64_t)indexType;
- (id)indexBuffer;
- (uint64_t)indexCount;
- (id)name;
@end
@implementation MTKSubmesh
- (uint64_t)primitiveType { return _primitiveType; }
- (uint64_t)indexType { return _indexType; }
- (id)indexBuffer { return _indexBuffer; }
- (uint64_t)indexCount { return _indexCount; }
- (id)name { return _name; }
@end

@interface MTKMesh : NSObject {
    id _submeshes;        /* +0x08 */
    id _vertexBuffers;    /* +0x10 */
    id _vertexDescriptor; /* +0x18 */
    uint64_t _vertexCount;/* +0x20 */
    id _name;             /* +0x28 */
}
- (id)submeshes;
- (id)vertexBuffers;
- (id)vertexDescriptor;
- (uint64_t)vertexCount;
- (id)name;
@end
@implementation MTKMesh
- (id)submeshes { return _submeshes; }
- (id)vertexBuffers { return _vertexBuffers; }
- (id)vertexDescriptor { return _vertexDescriptor; }
- (uint64_t)vertexCount { return _vertexCount; }
- (id)name { return _name; }
@end

@interface MTKMeshBufferHolder : NSObject { id _buffer; }
- (id)buffer;
- (void)setBuffer:(id)b;
@end
@implementation MTKMeshBufferHolder
- (id)buffer { return _buffer; }
- (void)setBuffer:(id)b { _buffer = b; }
@end

@interface MTKMeshBufferZone : NSObject {
    uint64_t _pad[2];
    id _allocator;     /* +0x18 */
    uint64_t _capacity;/* +0x20 */
    id _buffer;        /* +0x28 */
}
- (id)allocator;
- (uint64_t)capacity;
- (id)buffer;
@end
@implementation MTKMeshBufferZone
- (id)allocator { return _allocator; }
- (uint64_t)capacity { return _capacity; }
- (id)buffer { return _buffer; }
@end

@interface MTKMeshBuffer : NSObject {
    id _zone;          /* +0x08 */
    uint64_t _length;  /* +0x10 */
    id _allocator;     /* +0x18 */
    id _buffer;        /* +0x20 */
    uint64_t _offset;  /* +0x28 */
    uint64_t _type;    /* +0x30 */
}
- (id)zone;
- (uint64_t)length;
- (id)allocator;
- (id)buffer;
- (uint64_t)offset;
- (uint64_t)type;
@end
@implementation MTKMeshBuffer
- (id)zone { return _zone; }
- (uint64_t)length { return _length; }
- (id)allocator { return _allocator; }
- (id)buffer { return _buffer; }
- (uint64_t)offset { return _offset; }
- (uint64_t)type { return _type; }
@end
