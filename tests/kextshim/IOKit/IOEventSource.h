//
//  IOEventSource.h -- minimal stand-in for IOKit/IOEventSource.h.
//
//  NOT APPLE'S HEADER. See IOTypes.h for the full caveat.
//
//  Added for t-b13634 (GT-2). It is the base class of IOInterruptEventSource
//  and IOFilterInterruptEventSource, which IntelGtBringup.cpp uses for its
//  BCS0 interrupt at iggt-bringup=5.
//
//  Transcribed from xnu iokit/IOKit/IOEventSource.h (apple-oss-distributions,
//  main), fetched for t-b13634:
//
//      class IOEventSource : public OSObject
//      typedef void (*Action)(OSObject *owner, ...);
//      virtual void enable();
//      virtual void disable();
//      virtual bool isEnabled() const;
//      virtual IOWorkLoop *getWorkLoop() const;
//      virtual bool onThread() const;
//    protected:
//      virtual void setWorkLoop(IOWorkLoop *workLoop);
//
//  None of these is inside XNU_KERNEL_PRIVATE, so a kext sees them all.
//
//  Apple includes sys/cdefs.h, OSObject.h, IOLib.h, system.h and
//  IOWorkLoop.h, plus mach/clock_types.h and kern/clock.h inside
//  __BEGIN_DECLS. The shim has no sys/cdefs.h, system.h or
//  mach/clock_types.h, so IOTypes.h stands in for system.h's types, as in
//  IOWorkLoop.h. kern/clock.h is the shim's own, which gives drivers the
//  clock functions through this header, as on macOS.
//
//  NARROWER: the protected data members (the kext branch's Action action;
//  among them), the __BLOCKS__-only ActionBlock, setActionBlock() and
//  getActionBlock(), the IOKITSTATS members, the metaclass declaration and
//  the rest of the class are not declared. GT-2 needs only the members
//  below.
//

#ifndef NVSHIM_IOKIT_IOEVENTSOURCE_H
#define NVSHIM_IOKIT_IOEVENTSOURCE_H

#include <IOKit/IOTypes.h>
#include <IOKit/IOLib.h>
#include <IOKit/IOWorkLoop.h>
#include <libkern/c++/OSObject.h>
#include <kern/clock.h>

class IOEventSource : public OSObject {
public:
    typedef void (*Action)(OSObject *owner, ...);

    virtual void        enable(void);
    virtual void        disable(void);
    virtual bool        isEnabled(void) const;
    virtual IOWorkLoop *getWorkLoop(void) const;
    virtual bool        onThread(void) const;

protected:
    virtual void        setWorkLoop(IOWorkLoop *workLoop);
};

#endif // NVSHIM_IOKIT_IOEVENTSOURCE_H
