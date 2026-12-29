/* Instruction-matching pure-raw Objective-C++ decompilation of 26B131-arm64e
 * MetalSerializer.framework (Apple's Metal command stream serializer:
 * updateStoreActions, MTLSerializerIndexGenerator, BufferRegionIterator,
 * MTLByteIterator, _MTLDeserializer, and serializer accessors).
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

struct BufferRegion {
    uint8_t pad[0xd8];
    size_t size;
};

class BufferRegionIterator {
public:
    const BufferRegion *region;
    void *src;
    uint64_t f10, f18, f20;
    void *dst;
    uint64_t f30, f38, f40;
    int64_t remaining;

    BufferRegionIterator(const BufferRegion &r);
    bool valid() const;
    size_t getSize() const;
    void *getSrc() const;
    void *getDst() const;
};

BufferRegionIterator::BufferRegionIterator(const BufferRegion &r) {
    region = &r; f10 = 0; f30 = 0; remaining = 0;
}
bool BufferRegionIterator::valid() const { return remaining > 0; }
size_t BufferRegionIterator::getSize() const { return region->size; }
void *BufferRegionIterator::getSrc() const { return src; }
void *BufferRegionIterator::getDst() const { return dst; }

extern "C" {
void updateStoreActions(char *desc, uint64_t action) {
    if (!*(uint32_t *)desc)
        return;
    *(uint32_t *)(desc + 0x16) = 1;
    if (action == 2)
        return;
    *(uint32_t *)(desc + 0x04) = 0;
    *(uint32_t *)(desc + 0x0e) = 0;
}

void ms_index_gen_ctor(char *self, id queue) {
    *(uint32_t *)self = 1;
    __builtin_memset(self + 8, 0, 0x30);
    *(id *)(self + 0x38) = queue;
}
}

@interface MTLByteIterator : NSObject
@end
@implementation MTLByteIterator
- (size_t)bytesLeft { return *(const size_t *)((const char *)self + 0x18) - *(const size_t *)((const char *)self + 0x10); }
@end

@interface MTLDeserializerBlitDecoder : NSObject
@end
@implementation MTLDeserializerBlitDecoder
- (uint32_t)type { return (uint32_t)2; }
@end

@interface MTLDeserializerComputeDecoder : NSObject
@end
@implementation MTLDeserializerComputeDecoder
- (uint32_t)type { return (uint32_t)1; }
@end

@interface MTLDeserializerEventDecoder : NSObject
@end
@implementation MTLDeserializerEventDecoder
- (uint32_t)type { return (uint32_t)3; }
@end

@interface MTLDeserializerRenderDecoder : NSObject
@end
@implementation MTLDeserializerRenderDecoder
- (uint32_t)type { return (uint32_t)0; }
@end

@interface MTLSerializer : NSObject
@end
@implementation MTLSerializer
- (uint8_t)supportsOpenGL { return *(const uint8_t *)((const char *)self + 0x44); }
- (uint8_t)supportsCorrectBaseVertex { return *(const uint8_t *)((const char *)self + 0x46); }
- (uint8_t)supportsAsyncWithReply { return *(const uint8_t *)((const char *)self + 0x48); }
- (uint8_t)deserializerGeneratesResourceRefs { return *(const uint8_t *)((const char *)self + 0x30); }
- (uint64_t)reflectionSerializationVersion { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setReflectionSerializationVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
@end

@interface MTLSerializerBlitCommandEncoder : NSObject
@end
@implementation MTLSerializerBlitCommandEncoder
- (uint32_t)getType { return (uint32_t)2; }
@end

@interface MTLSerializerComputeCommandEncoder : NSObject
@end
@implementation MTLSerializerComputeCommandEncoder
- (uint64_t)newKernelDebugInfo { return (uint64_t)0; }
- (uint32_t)getType { return (uint32_t)1; }
@end

@interface MTLSerializerRenderCommandEncoder : NSObject
@end
@implementation MTLSerializerRenderCommandEncoder
- (uint32_t)isMemorylessRender { return (uint32_t)0; }
- (uint64_t)getType { return (uint64_t)0; }
@end

@interface _MTLDeserializer : NSObject
@end
@implementation _MTLDeserializer
- (uint64_t)device { return *(const uint64_t *)((const char *)self + 0x20); }
- (BOOL)generateResourceRefs { return (*(const uint8_t *)((const char *)self + 0x38)) & 1U; }
@end
