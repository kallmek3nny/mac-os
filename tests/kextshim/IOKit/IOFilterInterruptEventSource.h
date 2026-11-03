//
//  IOFilterInterruptEventSource.h -- minimal stand-in for
//  IOKit/IOFilterInterruptEventSource.h.
//
//  NOT APPLE'S HEADER. See IOTypes.h for the full caveat.
//
//  Added for t-b13634 (GT-2). At iggt-bringup=5, IntelGtBringup.cpp uses
//  one to take the device interrupt on the IntelGtBringup provider. The
//  Filter runs at primary interrupt time, and the
//  IOInterruptEventSource::Action runs on the work loop.
//
//  Transcribed from xnu iokit/IOKit/IOFilterInterruptEventSource.h
//  (apple-oss-distributions, main), fetched for t-b13634:
//
//      class IOFilterInterruptEventSource : public IOInterruptEventSource
//      typedef bool (*Filter)(OSObject *owner,
//          IOFilterInterruptEventSource *sender);
//      #define IOFilterInterruptAction IOFilterInterruptEventSource::Filter
//      static OSPtr<IOFilterInterruptEventSource>
//      filterInterruptEventSource(OSObject *owner,
//          IOInterruptEventSource::Action action,
//          Filter filter,
//          IOService *provider,
//          int intIndex = 0);
//      virtual void signalInterrupt();
//      virtual Filter getFilterAction() const;
//
//  The typedef and #define are in the header's first public: section and
//  the three members are in its second. All of them are outside the
//  __BLOCKS__ and XNU_KERNEL_PRIVATE blocks, so a kext sees them. The
//  header has no KERNEL_PRIVATE blocks. Unlike
//  IOInterruptEventSource::interruptEventSource(), this factory gives
//  provider no default.
//
//  Apple includes OSPtr.h and IOInterruptEventSource.h. As in
//  IOInterruptEventSource.h, OSPtr<IOFilterInterruptEventSource> is
//  spelled IOFilterInterruptEventSource*, on the same unverified OSPtr.h
//  assumption as IOWorkLoop.h's workLoop().
//
//  Ownership: the doc comment says only "@result a new event source if
//  succesful, 0 otherwise." and does not say who releases the result.
//  The shim ASSUMES the same rule as interruptEventSource(): the caller
//  owns the returned source and must release it. Nothing here transcribes
//  that rule.
//
//  NARROWER: the following are not declared:
//    - the __BLOCKS__-only FilterBlock typedef, block factory overload and
//      getFilterActionBlock();
//    - the public 5-argument init() and free();
//    - normalInterruptOccurred() and disableInterruptOccurred(). Apple
//      marks these APPLE_KEXT_OVERRIDE, and the shim's
//      IOInterruptEventSource does not declare the base virtuals;
//    - the private init()/interruptEventSource() hiders;
//    - the protected data and the reserved slots.
//  GT-2 needs only the members below.
//

#ifndef NVSHIM_IOKIT_IOFILTERINTERRUPTEVENTSOURCE_H
#define NVSHIM_IOKIT_IOFILTERINTERRUPTEVENTSOURCE_H

#include <IOKit/IOTypes.h>
#include <IOKit/IOInterruptEventSource.h>

class IOService;

class IOFilterInterruptEventSource : public IOInterruptEventSource {
public:
    typedef bool (*Filter)(OSObject *owner,
                           IOFilterInterruptEventSource *sender);
#define IOFilterInterruptAction IOFilterInterruptEventSource::Filter

    static IOFilterInterruptEventSource *filterInterruptEventSource(
        OSObject *owner, IOInterruptEventSource::Action action,
        Filter filter, IOService *provider, int intIndex = 0);

    virtual void   signalInterrupt(void);
    virtual Filter getFilterAction(void) const;
};

#endif // NVSHIM_IOKIT_IOFILTERINTERRUPTEVENTSOURCE_H
