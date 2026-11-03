//
//  IOPM.h -- minimal stand-in for IOKit/pwr_mgt/IOPM.h.
//
//  NOT APPLE'S HEADER. See IOTypes.h for the full caveat.
//
//  Added for t-5110bd (INTEL-PM). IntelGtBringup.cpp's sleep guard and
//  setPowerState() use the names below. step7-results/apple-headers has no
//  pwr_mgt/ directory, so these are transcribed from Apple's published
//  source, apple-oss-distributions/xnu (main), iokit/IOKit/pwr_mgt/IOPM.h,
//  fetched 2026-11-03:
//
//      #include <IOKit/IOTypes.h>
//      #include <IOKit/IOMessage.h>
//      #include <IOKit/IOReturn.h>
//      typedef unsigned long IOPMPowerFlags;
//      kIOPMPowerOn                    = 0x00000002,
//      kIOPMDeviceUsable               = 0x00008000,
//      kIOPMAckImplied             = 0,
//      kIOPMDriverAssertionPreventSystemIdleSleepBit   = 0x02,
//
//  Apple's comment on the last one: When set, the system should not idle
//  sleep. This does not prevent demand sleep. IntelGtBringup.cpp relies on
//  that sentence: demand sleep, restart and shutdown still reach
//  setPowerState(0).
//
//  Each constant sits in an UNNAMED enum in Apple's header (the IOPMPowerFlags
//  bits, the Power Management Return Codes, and the Driver Assertion
//  bitfield), so each is an enumerator of an unnamed enum here too, never a
//  #define or a typed constant that would convert differently at a call site.
//  kIOPMPowerOn and kIOPMDeviceUsable share one enum, as in Apple's header, so
//  the driver's kIOPMPowerOn|kIOPMDeviceUsable is not a mixed-enum operation.
//
//  The shim has no IOMessage.h or IOReturn.h. IOReturn comes from IOTypes.h,
//  as it does for every other shim header.
//
//  NARROWER: only the enumerators phase0-kext uses are declared. The rest of
//  each enum (kIOPMNoErr, kIOPMDriverAssertionCPUBit, the legacy IOPM*
//  aliases, the other IOPMPowerFlags bits) and the rest of the file are not.
//

#ifndef NVSHIM_IOKIT_PWR_MGT_IOPM_H
#define NVSHIM_IOKIT_PWR_MGT_IOPM_H

#include <IOKit/IOTypes.h>

typedef unsigned long IOPMPowerFlags;

// IOPMPowerFlags bits.
enum {
    kIOPMPowerOn      = 0x00000002,
    kIOPMDeviceUsable = 0x00008000
};

// Power Management Return Codes. A driver's setPowerState() returns this to
// acknowledge the power change on return.
enum {
    kIOPMAckImplied = 0
};

// Driver Assertion bitfield, for IOPMrootDomain::createPMAssertion()
// (RootDomain.h).
enum {
    kIOPMDriverAssertionPreventSystemIdleSleepBit = 0x02
};

#endif // NVSHIM_IOKIT_PWR_MGT_IOPM_H
