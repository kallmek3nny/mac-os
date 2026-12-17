# ObjC ABI: /System/Library/PrivateFrameworks/MTLSimImplementation.framework/Versions/A/MTLSimImplementation

- image base: 0x7ffc0e465000
- rebase pointers: <sharedRegionStart base=0x7ff800000000>
- classes: 2 (undecodable class pointers: 0)
- methods: 28 (undecodable entries: 0)
- protocols: 3 (undecodable: 0)
- ivars: 2 (undecodable: 0)
- properties: 9
- categories: 0

## DeserializationContext : NSObject

- address: 0x7ffc42a2a030  ro: 0x7ffc40b2a310
- instance size: 16  ivar start: 8  flags: 0x10
  ivar _deserializer : @"<MTLDeserializer>" @ 8 (size 8)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ffc0e4672bd
    - functionWithFunctionRef:  : @24@0:8Q16  imp=0x7ffc0e467300
    - initWithDeserializer:  : @24@0:8@16  imp=0x7ffc0e467272

## MTLSimReplyAllocator : NSObject

- address: 0x7ffc42a29fe0  ro: 0x7ffc40b2a0f0
- instance size: 16  ivar start: 8  flags: 0x10
  ivar _data : @"NSObject<OS_dispatch_data>" @ 8 (size 8)
  property data : T@"NSObject<OS_dispatch_data>",R,V_data
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ffc0e465f00
    - data  : @16@0:8  imp=0x7ffc0e465f96
    - allocateOperationBytes:  : *24@0:8Q16  imp=0x7ffc0e465f3f

# Protocols

## MTLDeserializationContext
  required_instance (1):
      - functionWithFunctionRef:  : @24@0:8Q16  imp=0x7ffc0e46a790

## MTLDeserializerAllocator
  required_instance (1):
      - allocateOperationBytes:  : *24@0:8Q16  imp=0x7ffc0e46a7a8

## NSObject
  required_instance (19):
      - release  : Vv16@0:8  imp=0x7ffc0e46a7c0
      - isProxy  : c16@0:8  imp=0x7ffc0e46a7cc
      - autorelease  : @16@0:8  imp=0x7ffc0e46a7d8
      - class  : #16@0:8  imp=0x7ffc0e46a7e4
      - conformsToProtocol:  : c24@0:8@16  imp=0x7ffc0e46a7f0
      - description  : @16@0:8  imp=0x7ffc0e46a7fc
      - hash  : Q16@0:8  imp=0x7ffc0e46a808
      - isEqual:  : c24@0:8@16  imp=0x7ffc0e46a814
      - isKindOfClass:  : c24@0:8#16  imp=0x7ffc0e46a820
      - isMemberOfClass:  : c24@0:8#16  imp=0x7ffc0e46a82c
      - performSelector:  : @24@0:8:16  imp=0x7ffc0e46a838
      - performSelector:withObject:  : @32@0:8:16@24  imp=0x7ffc0e46a844
      - performSelector:withObject:withObject:  : @40@0:8:16@24@32  imp=0x7ffc0e46a850
      - respondsToSelector:  : c24@0:8:16  imp=0x7ffc0e46a85c
      - retain  : @16@0:8  imp=0x7ffc0e46a868
      - retainCount  : Q16@0:8  imp=0x7ffc0e46a874
      - self  : @16@0:8  imp=0x7ffc0e46a880
      - superclass  : #16@0:8  imp=0x7ffc0e46a88c
      - zone  : ^{_NSZone=}16@0:8  imp=0x7ffc0e46a898
  optional_instance (1):
      - debugDescription  : @16@0:8  imp=0x7ffc0e46a8b0
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
