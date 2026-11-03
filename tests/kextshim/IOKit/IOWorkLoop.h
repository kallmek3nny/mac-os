//
//  IOWorkLoop.h -- minimal stand-in for IOKit/IOWorkLoop.h.
//
//  NOT APPLE'S HEADER. See IOTypes.h for the full caveat.
//
//  Added for t-b13634 (GT-2). At iggt-bringup=5, IntelGtBringup.cpp creates a
//  work loop for its BCS0 interrupt source and adds the source to it.
//
//  Transcribed from xnu iokit/IOKit/IOWorkLoop.h (apple-oss-distributions,
//  main), fetched for t-b13634:
//
//      class IOWorkLoop : public OSObject
//      static OSPtr<IOWorkLoop> workLoop();
//      virtual IOReturn addEventSource(IOEventSource *newEvent);
//      virtual IOReturn removeEventSource(IOEventSource *toRemove);
//
//  The header's only XNU_KERNEL_PRIVATE block wraps lockTime(), so a kext
//  sees all three members.
//
//  Apple includes OSObject.h, IOReturn.h, IOLib.h, IOLocks.h, OSPtr.h and
//  system.h. The shim has no IOReturn.h, OSPtr.h or system.h, so IOReturn
//  comes from IOTypes.h, as it does for IOService.h. OSPtr<IOWorkLoop> is
//  spelled IOWorkLoop*, on the same unverified OSPtr.h assumption as
//  IOService.h's waitForMatchingService.
//
//  Ownership: workLoop() returns a new work loop that the caller owns and
//  must release.
//
//  NARROWER: the Action typedef, runAction(), inGate(), the __BLOCKS__-only
//  ActionBlock and runActionBlock(), the IOKITSTATS members, the
//  OSDeclareDefaultStructors line (the shim's IOService.h omits it too) and
//  the rest of the class are not declared. Stage 5 calls only the forms
//  below.
//

#ifndef NVSHIM_IOKIT_IOWORKLOOP_H
#define NVSHIM_IOKIT_IOWORKLOOP_H

#include <IOKit/IOTypes.h>
#include <IOKit/IOLib.h>
#include <IOKit/IOLocks.h>
#include <libkern/c++/OSObject.h>

class IOEventSource;

class IOWorkLoop : public OSObject {
public:
    static IOWorkLoop *workLoop(void);

    virtual IOReturn   addEventSource(IOEventSource *newEvent);
    virtual IOReturn   removeEventSource(IOEventSource *toRemove);
};

#endif // NVSHIM_IOKIT_IOWORKLOOP_H
