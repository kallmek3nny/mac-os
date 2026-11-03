//
//  RootDomain.h -- minimal stand-in for IOKit/pwr_mgt/RootDomain.h.
//
//  NOT APPLE'S HEADER. See IOTypes.h for the full caveat.
//
//  Added for t-5110bd (INTEL-PM). IntelGtBringup.cpp includes this header and
//  calls createPMAssertion() and releasePMAssertion() on the root domain that
//  IOService::getPMRootDomain() returns. Transcribed from
//  apple-oss-distributions/xnu (main), iokit/IOKit/pwr_mgt/RootDomain.h,
//  fetched 2026-11-03:
//
//      #include <IOKit/IOService.h>
//      #include <IOKit/pwr_mgt/IOPM.h>
//      typedef uint64_t IOPMDriverAssertionType;
//      typedef uint64_t IOPMDriverAssertionID;
//      typedef uint32_t IOPMDriverAssertionLevel;
//      #define kIOPMDriverAssertionLevelOff          0
//      #define kIOPMDriverAssertionLevelOn           255
//      IOPMDriverAssertionID createPMAssertion(
//          IOPMDriverAssertionType whichAssertionsBits,
//          IOPMDriverAssertionLevel assertionLevel,
//          IOService *ownerService,
//          const char *ownerDescription);
//      IOReturn releasePMAssertion(IOPMDriverAssertionID releaseAssertion);
//
//  Both members are public and non-virtual, outside every XNU_KERNEL_PRIVATE
//  and KERNEL_PRIVATE block.
//
//  uint64_t and uint32_t are spelled UInt64 and UInt32 (same widths) because
//  the shim has no <stdint.h>, as in IOService.h. IntelGtBringup.hpp stores
//  the assertion ID in a UInt64 for the same reason.
//
//  UNVERIFIED: the fetched quotes do not include the class head. The base
//  class is written IOService, which Apple's IOPMrootDomain derives from;
//  re-check it with the SIGNATURES.md recipe on a macOS host.
//
//  NARROWER: the OSPtr.h, IOBufferMemoryDescriptor.h and sys/vnode.h includes,
//  the private IOPMPrivate.h include, the sleep/wake interest functions and
//  the rest of the class are not declared. phase0-kext calls only the two
//  members below.
//

#ifndef NVSHIM_IOKIT_PWR_MGT_ROOTDOMAIN_H
#define NVSHIM_IOKIT_PWR_MGT_ROOTDOMAIN_H

#include <IOKit/IOService.h>
#include <IOKit/pwr_mgt/IOPM.h>

typedef UInt64 IOPMDriverAssertionType;
typedef UInt64 IOPMDriverAssertionID;
typedef UInt32 IOPMDriverAssertionLevel;

#define kIOPMDriverAssertionLevelOff 0
#define kIOPMDriverAssertionLevelOn  255

class IOPMrootDomain : public IOService {
public:
    IOPMDriverAssertionID createPMAssertion(IOPMDriverAssertionType whichAssertionsBits,
                                            IOPMDriverAssertionLevel assertionLevel,
                                            IOService *ownerService,
                                            const char *ownerDescription);
    IOReturn releasePMAssertion(IOPMDriverAssertionID releaseAssertion);
};

#endif // NVSHIM_IOKIT_PWR_MGT_ROOTDOMAIN_H
