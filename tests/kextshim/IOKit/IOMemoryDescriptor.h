//
//  IOMemoryDescriptor.h -- minimal stand-in.
//
//  NOT APPLE'S HEADER. See IOTypes.h for the full caveat.
//

#ifndef NVSHIM_IOKIT_IOMEMORYDESCRIPTOR_H
#define NVSHIM_IOKIT_IOMEMORYDESCRIPTOR_H

#include <IOKit/IOTypes.h>
#include <libkern/c++/OSObject.h>

class IOMemoryMap : public OSObject {
public:
    virtual IOVirtualAddress getVirtualAddress();
    virtual IOByteCount      getLength();
    virtual IOPhysicalAddress getPhysicalAddress();
};

// Added for t-0b7117. IntelSinkCandidateService.cpp:454 passes this as the
// options argument of getPhysicalSegment() below. Value quoted from
// step7-results/apple-headers/IOKit/IOMemoryDescriptor.h:104:
//     kIOMemoryMapperNone         = 0x00000800,// Shared with Buffer MD
// Apple lists it with the other kIOMemory* option bits (:105-106 carry
// kIOMemoryHostOnly and kIOMemoryPersistent); only this one is carried.
enum {
    kIOMemoryMapperNone = 0x00000800
};

class IOMemoryDescriptor : public OSObject {
public:
    virtual IOMemoryMap *map(IOOptionBits options = 0);
    virtual IOByteCount  getLength() const;

    // Added for t-0b7117. IntelSinkCandidateService.cpp:454 calls
    // getPhysicalSegment(0, &segmentBytes, kIOMemoryMapperNone). LP64
    // signature quoted from
    // step7-results/apple-headers/IOKit/IOMemoryDescriptor.h:330-332:
    //     virtual addr64_t getPhysicalSegment( IOByteCount   offset,
    //         IOByteCount * length,
    //         IOOptionBits  options = 0 ) = 0;
    // Apple declares it pure here and re-declares it lower in the hierarchy
    // (:1016). This shim derives IOBufferMemoryDescriptor and IODeviceMemory
    // directly from IOMemoryDescriptor and neither overrides it, so a pure
    // declaration would make both abstract in the shim. It is declared
    // non-pure instead: FLATTER. addr64_t comes from IOTypes.h.
    virtual addr64_t getPhysicalSegment(IOByteCount   offset,
                                        IOByteCount * length,
                                        IOOptionBits  options = 0);
};

//
// IODeviceMemory is NOT declared here. Apple ships it in its own
// IOKit/IODeviceMemory.h, and this shim used to collapse the two -- which made
// a by-name include of that header a fatal file-not-found, and would equally
// have accepted a .cpp that omitted an include Apple requires. See
// IODeviceMemory.h for the whole argument.
//

#endif // NVSHIM_IOKIT_IOMEMORYDESCRIPTOR_H
