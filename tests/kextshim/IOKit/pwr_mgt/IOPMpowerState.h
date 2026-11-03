//
//  IOPMpowerState.h -- minimal stand-in for IOKit/pwr_mgt/IOPMpowerState.h.
//
//  NOT APPLE'S HEADER. See IOTypes.h for the full caveat.
//
//  Added for t-5110bd (INTEL-PM). IntelGtBringup::armSleepGuard() passes a
//  two-entry IOPMPowerState table to registerPowerDriver() (IOService.h).
//  Transcribed from apple-oss-distributions/xnu (main),
//  iokit/IOKit/pwr_mgt/IOPMpowerState.h, fetched 2026-11-03. That file's only
//  include is <IOKit/pwr_mgt/IOPM.h>, for IOPMPowerFlags.
//
//  MATCHES, not NARROWER: the struct carries all 12 fields in Apple's order
//  and with Apple's types (9 unsigned long, 3 IOPMPowerFlags). The driver
//  initialises each entry positionally, so a missing or reordered field here
//  would let a wrong table parse or reject a right one. The version enum is
//  complete as well.
//

#ifndef NVSHIM_IOKIT_PWR_MGT_IOPMPOWERSTATE_H
#define NVSHIM_IOKIT_PWR_MGT_IOPMPOWERSTATE_H

#include <IOKit/pwr_mgt/IOPM.h>

struct IOPMPowerState {
    unsigned long  version;
    IOPMPowerFlags capabilityFlags;
    IOPMPowerFlags outputPowerCharacter;
    IOPMPowerFlags inputPowerRequirement;
    unsigned long  staticPower;
    unsigned long  stateOrder;
    unsigned long  powerToAttain;
    unsigned long  timeToAttain;
    unsigned long  settleUpTime;
    unsigned long  timeToLower;
    unsigned long  settleDownTime;
    unsigned long  powerDomainBudget;
};

typedef struct IOPMPowerState IOPMPowerState;

enum {
    kIOPMPowerStateVersion1 = 1,
    kIOPMPowerStateVersion2 = 2
};

#endif // NVSHIM_IOKIT_PWR_MGT_IOPMPOWERSTATE_H
