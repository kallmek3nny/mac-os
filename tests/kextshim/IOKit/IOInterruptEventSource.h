//
//  IOInterruptEventSource.h -- minimal stand-in for
//  IOKit/IOInterruptEventSource.h.
//
//  NOT APPLE'S HEADER. See IOTypes.h for the full caveat.
//
//  Added for t-b13634 (GT-2). It is the base class of
//  IOFilterInterruptEventSource, and its Action typedef is the type of the
//  work-loop handler IntelGtBringup.cpp passes at iggt-bringup=5.
//
//  Transcribed from xnu iokit/IOKit/IOInterruptEventSource.h
//  (apple-oss-distributions, main), fetched for t-b13634:
//
//      class IOInterruptEventSource : public IOEventSource
//      typedef void (*Action)(OSObject *owner,
//          IOInterruptEventSource *sender, int count);
//      static OSPtr<IOInterruptEventSource>
//      interruptEventSource(OSObject *owner,
//          Action action,
//          IOService *provider = NULL,
//          int intIndex = 0);
//      virtual void enable() APPLE_KEXT_OVERRIDE;
//      virtual void disable() APPLE_KEXT_OVERRIDE;
//      virtual const IOService *getProvider() const;
//      virtual int getIntIndex() const;
//
//  The header's only XNU_KERNEL_PRIVATE block wraps actionToBlock(), so a
//  kext sees all of the above.
//
//  Apple includes OSPtr.h and IOEventSource.h. The shim has no OSPtr.h, so
//  OSPtr<IOInterruptEventSource> is spelled IOInterruptEventSource*, on the
//  same unverified OSPtr.h assumption as IOWorkLoop.h's workLoop(). The shim
//  has no #define NULL, so the NULL default is written nullptr, as
//  IOService.h writes init()'s default. The fetch did not report a forward
//  declaration of IOService; the shim declares one so this header stands
//  alone without IOService.h.
//
//  Ownership: interruptEventSource() returns a new source that the caller
//  owns and must release.
//
//  NARROWER: the __BLOCKS__-only ActionBlock typedef and its factory
//  overload, the protected members and the rest of the class are not
//  declared. GT-2 needs only the members below.
//

#ifndef NVSHIM_IOKIT_IOINTERRUPTEVENTSOURCE_H
#define NVSHIM_IOKIT_IOINTERRUPTEVENTSOURCE_H

#include <IOKit/IOTypes.h>
#include <IOKit/IOEventSource.h>

class IOService;

class IOInterruptEventSource : public IOEventSource {
public:
    typedef void (*Action)(OSObject *owner, IOInterruptEventSource *sender,
                           int count);

    static IOInterruptEventSource *interruptEventSource(
        OSObject *owner, Action action, IOService *provider = nullptr,
        int intIndex = 0);

    virtual void             enable(void) APPLE_KEXT_OVERRIDE;
    virtual void             disable(void) APPLE_KEXT_OVERRIDE;

    virtual const IOService *getProvider(void) const;
    virtual int              getIntIndex(void) const;
};

#endif // NVSHIM_IOKIT_IOINTERRUPTEVENTSOURCE_H
