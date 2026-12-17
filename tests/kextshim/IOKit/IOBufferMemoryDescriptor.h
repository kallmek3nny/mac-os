//
//  IOBufferMemoryDescriptor.h -- minimal stand-in.
//
//  NOT APPLE'S HEADER. See IOTypes.h for the full caveat.
//
//  Added for Phase 5: NV3050Probe::loadGspFirmware() allocates a physically
//  contiguous, 256-byte-aligned kernel buffer for the GSP bootloader blob and
//  hands its physical address to NVGspBoot.hpp. Only the four members that call
//  site actually uses are declared -- inTaskWithPhysicalMask(), getBytesNoCopy(),
//  getCapacity() and prepare()/complete() -- because a wider stub would let a
//  wrong argument list through the one gate that can see it.
//

#ifndef NVSHIM_IOKIT_IOBUFFERMEMORYDESCRIPTOR_H
#define NVSHIM_IOKIT_IOBUFFERMEMORYDESCRIPTOR_H

#include <IOKit/IOTypes.h>
#include <IOKit/IOMemoryDescriptor.h>

// Direction constants are supplied by the IOMemoryDescriptor base header.

#define kIOMemoryPhysicallyContiguous 0x00000010
// Added 2026-12-03 for IntelGtPresent.cpp, whose shadow back buffer is the one
// IOBufferMemoryDescriptor in this kext that is mapped into a user task.
// Apple (IOKit/IOBufferMemoryDescriptor.h, the unnamed option enum):
//     kIOMemoryKernelUserShared           = 0x00010000,
// "pass to request memory that will be mapped into both the kernel and client
// applications". Same value; a #define like its neighbour above.
#define kIOMemoryKernelUserShared     0x00010000

class IOBufferMemoryDescriptor : public IOMemoryDescriptor {
public:
    //
    //  Added for t-4bfda4. Eight phase0-kext sources allocate their backing
    //  with inTaskWithOptions(kernel_task, kIODirectionInOut[|...], capacity,
    //  alignment): IntelGtBringupSurface, IntelGtSurfaceStageService,
    //  NVGspBootArgsRehearsalService (twice), NVGspQueueBackingService,
    //  NVGspRmImageStageService, NVGspWprBootUcodeStageService,
    //  NVGspWprFactsObserver and NVGspWprMetaStageService.
    //
    //  Transcribed from step7-results/apple-headers/IOKit/
    //  IOBufferMemoryDescriptor.h:
    //
    //      static OSPtr<IOBufferMemoryDescriptor> inTaskWithOptions(
    //          task_t       inTask,
    //          IOOptionBits options,
    //          vm_size_t    capacity,
    //          vm_offset_t  alignment = 1);
    //
    //  OSPtr<IOBufferMemoryDescriptor> is spelled IOBufferMemoryDescriptor*
    //  on the same unverified OSPtr.h assumption as IORegistryEntry.h's
    //  iterateOver. alignment keeps Apple's default of 1 even though every
    //  call site passes it, because dropping the default would reject a call
    //  Apple accepts.
    //
    //  NARROWER: the six-argument overload that adds kernTag and userTag is
    //  not declared. phase0-kext never calls it.
    //
    static IOBufferMemoryDescriptor *inTaskWithOptions(
        task_t       inTask,
        IOOptionBits options,
        vm_size_t    capacity,
        vm_offset_t  alignment = 1);

    //
    //  capacity is mach_vm_size_t in Apple's header, not mach_vm_address_t, and
    //  getCapacity() returns vm_size_t rather than IOByteCount. Both alias to
    //  unsigned long long on LP64, so neither is a live defect -- they are
    //  corrected so the table in SIGNATURES.md can say MATCHES without an
    //  exception nobody would re-check. See SIGNATURES.md.
    //
    static IOBufferMemoryDescriptor *inTaskWithPhysicalMask(
        task_t inTask,
        IOOptionBits options,
        mach_vm_size_t capacity,
        mach_vm_address_t physicalMask);

    virtual void     *getBytesNoCopy(void);
    virtual vm_size_t getCapacity(void) const;

    virtual IOReturn prepare(IODirection forDirection = kIODirectionNone);
    virtual IOReturn complete(IODirection forDirection = kIODirectionNone);
};

#endif // NVSHIM_IOKIT_IOBUFFERMEMORYDESCRIPTOR_H
