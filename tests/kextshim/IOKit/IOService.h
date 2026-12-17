//
//  IOService.h -- minimal stand-in for IOKit/IOService.h.
//
//  NOT APPLE'S HEADER. See IOTypes.h for the full caveat.
//
//  The five virtuals below (init/free/probe/start/stop) carry the exact
//  signatures a driver must override. Because APPLE_KEXT_OVERRIDE expands to
//  `override` in this shim, any drift in the driver's declarations -- a missing
//  const, SInt32* vs int*, bool vs IOReturn -- becomes a compile error rather
//  than a silently-never-called method at runtime. That is a real macOS bug
//  class this catches on Windows.
//

#ifndef NVSHIM_IOKIT_IOSERVICE_H
#define NVSHIM_IOKIT_IOSERVICE_H

#include <IOKit/IOTypes.h>
#include <IOKit/IOLib.h>
#include <IOKit/IOMemoryDescriptor.h>
#include <libkern/c++/OSObject.h>
#include <IOKit/IORegistryEntry.h>

//
// Added for t-b13634 (q-20a594). Transcribed from line 51 of
// step7-results/apple-headers/IOKit/IOService.h:
//
//     #include <IOKit/IOInterrupts.h>
//
// getInterruptType() below stores kIOInterruptTypeEdge or
// kIOInterruptTypeLevel through its out-parameter. Including the header here,
// as Apple's IOService.h does, gives drivers both names through IOService.h.
//
#include <IOKit/IOInterrupts.h>

//
// Added for t-5110bd (INTEL-PM). Transcribed from line 53 of
// step7-results/apple-headers/IOKit/IOService.h (outside every #if block):
//
//     #include <IOKit/pwr_mgt/IOPMpowerState.h>
//
// registerPowerDriver() below takes IOPMPowerState *. Taking the struct from
// the header Apple's IOService.h includes (which pulls in pwr_mgt/IOPM.h, as
// Apple's does) gives drivers the same transitive names through IOService.h
// -- IOPMPowerState, kIOPMPowerOn, kIOPMAckImplied -- that they get on macOS.
//
#include <IOKit/pwr_mgt/IOPMpowerState.h>

//
// class IORegistryEntry moved to IORegistryEntry.h for t-fccff1. Apple's
// IOService.h includes that header rather than declaring the class, and three
// phase0-kext sources include IORegistryEntry.h by name.
//

class IOUserClient;

//
// Added for t-fccff1. Transcribed from
// step7-results/apple-headers/IOKit/IOService.h:
//
//     extern const IORegistryPlane *  gIOServicePlane;
//
// IntelGtBringup, IntelGtSurfaceStageService and IntelSinkCandidateService
// pass it to IORegistryIterator::iterateOver().
//
extern const IORegistryPlane *gIOServicePlane;

class IOService : public IORegistryEntry {
public:
    // Apple's IOService really does hide OSObject::init(void) with the
    // dictionary form. Pull the base overload back in so -Woverloaded-virtual
    // stays quiet about the shim and only fires on the driver's own code.
    using OSObject::init;

    virtual bool       init(OSDictionary *dictionary = nullptr);
    virtual void       free(void);
    virtual IOService *probe(IOService *provider, SInt32 *score);
    virtual bool       start(IOService *provider);
    virtual void       stop(IOService *provider);

    virtual void       registerService(IOOptionBits options = 0);
    virtual bool       attach(IOService *provider);
    virtual void       detach(IOService *provider);

    //
    // Added for t-fccff1. Transcribed from
    // step7-results/apple-headers/IOKit/IOService.h:
    //
    //     virtual IOReturn newUserClient( task_t owningTask, void * securityID,
    //         UInt32 type, OSDictionary * properties,
    //         LIBKERN_RETURNS_RETAINED IOUserClient ** handler );
    //
    // IntelGtBringup overrides this form. LIBKERN_RETURNS_RETAINED is an
    // ownership annotation, not part of the signature, and is left out.
    // NARROWER: the 4-argument form and the two OSSharedPtr<IOUserClient>&
    // forms are not declared; phase0-kext overrides only this one.
    //
    virtual IOReturn   newUserClient(task_t owningTask, void *securityID,
                                     UInt32 type, OSDictionary *properties,
                                     IOUserClient **handler);

    //
    // Added for t-54e66a. Transcribed from
    // step7-results/apple-headers/IOKit/IOService.h:
    //
    //     virtual bool terminate( IOOptionBits options = 0 );
    //     static OSPtr<IOService>  waitForMatchingService( OSDictionary * matching,
    //         uint64_t timeout = UINT64_MAX);
    //     static OSPtr<OSDictionary>  serviceMatching( const char * className,
    //         OSDictionary * table = NULL );
    //     virtual IOService * getProvider( void ) const;
    //
    // IntelGtBlitUserClient::clientClose() calls terminate() with no options.
    // NVGspBootArgsRehearsalService and NVGspWprMetaStageService call
    // serviceMatching() with a const char * and waitForMatchingService() with a
    // UInt64 timeout. NVGspWprMetaStageService compares getProvider() against
    // its IOPCIDevice.
    //
    // OSPtr<IOService> and OSPtr<OSDictionary> are spelled IOService* and
    // OSDictionary*, for the same reason and on the same unverified OSPtr.h
    // assumption as IORegistryEntry.h's iterateOver and IOMapper.h's
    // copyMapperForDevice. Apple's uint64_t is written UInt64 (same width)
    // because the shim has no <stdint.h>. For the same reason, UINT64_MAX is
    // written ~(UInt64)0, which is the same value. Both call sites pass an
    // explicit timeout.
    //
    // Ownership, per Apple's header comments: waitForMatchingService() returns
    // a RETAINED reference that the caller must release (unlike the deprecated
    // waitForService()). serviceMatching() returns a new dictionary that the
    // caller owns, which both call sites release with OSSafeReleaseNULL.
    // getProvider() returns a BORROWED reference that the caller must not
    // release.
    //
    // NARROWER: the OSString * serviceMatching overloads, the two
    // OSSharedPtr<OSDictionary> serviceMatching overloads (C++17 only),
    // waitForService(), the kIOService* option enum and the rest of the class
    // are not declared. phase0-kext calls only the forms below.
    //
    virtual bool       terminate(IOOptionBits options = 0);

    static IOService    *waitForMatchingService(OSDictionary *matching,
                                                UInt64 timeout = ~(UInt64)0);
    static OSDictionary *serviceMatching(const char *className,
                                         OSDictionary *table = nullptr);

    // Added 2026-12-03 for IntelGtBringup::dmaAddressSpaceProven(), which asks
    // whether an AppleVTD service exists before programming any DMA address.
    // Apple, public and static in class IOService:
    //     static OSIterator * getMatchingServices( OSDictionary * matching );
    // "An instance of an iterator over a set of IOService objects. To be
    // released by the caller." (OSPtr<OSIterator> in newer SDKs; a raw pointer
    // here, the same narrowing serviceMatching() above takes.) OSIterator is
    // the shim's own class from IOKit/IORegistryEntry.h.
    static OSIterator *getMatchingServices(OSDictionary *matching);

    virtual IOService *getProvider(void) const;

    //
    // Added for t-b13634 (q-20a594). Transcribed from line 1345 of
    // step7-results/apple-headers/IOKit/IOService.h:
    //
    //     virtual IOReturn getInterruptType(int source, int *interruptType);
    //
    // GT-2 stage 5 calls it on the IOPCIDevice provider to pick the MSI
    // interrupt index. Per Apple's doc comment, it stores kIOInterruptTypeEdge
    // or kIOInterruptTypeLevel (IOInterrupts.h) and returns
    // kIOReturnNoInterrupt if source is not valid.
    // NARROWER: registerInterrupt, unregisterInterrupt, enableInterrupt,
    // disableInterrupt and causeInterrupt are not declared.
    //
    virtual IOReturn   getInterruptType(int source, int *interruptType);

    //
    // Added for t-5110bd (INTEL-PM). Transcribed from
    // step7-results/apple-headers/IOKit/IOService.h (line numbers there):
    //
    //     1223  static class IOPMrootDomain * getPMRootDomain( void );
    //     1635  virtual void PMinit( void );
    //     1642  virtual void PMstop( void );
    //     1650  virtual void joinPMtree( IOService * driver );
    //     1661  virtual IOReturn registerPowerDriver(
    //               IOService *      controllingDriver,
    //               IOPMPowerState * powerStates,
    //               unsigned long    numberOfStates );
    //     1743  IOReturn changePowerStateTo( unsigned long ordinal );
    //     1903  virtual IOReturn setPowerState(
    //               unsigned long powerStateOrdinal,
    //               IOService *   whatDevice );
    //
    // Access and conditionals match Apple's: getPMRootDomain falls under the
    // public: at line 902 and the other six under the public: at line 1628
    // (the next access label is the protected: at 1993), and none sits inside
    // an #if/#ifdef block. changePowerStateTo is non-virtual and
    // getPMRootDomain is static, exactly as in Apple's header. The elaborated
    // `class IOPMrootDomain *` return type is kept verbatim; it names the class
    // pwr_mgt/RootDomain.h defines, so this header does not include RootDomain.h
    // (RootDomain.h includes this one, as Apple's does).
    //
    // IntelGtBringup.hpp overrides setPowerState() with `override`, so a drift
    // in its declaration is a compile error here, as for the five driver
    // virtuals above. IntelGtBringup.cpp calls PMinit(), joinPMtree() on its
    // provider, registerPowerDriver() and changePowerStateTo(1) to join the
    // power plane, PMstop() from stop(), and getPMRootDomain() for the
    // idle-sleep assertion.
    //
    // NARROWER: acknowledgeSetPowerState, makeUsable, powerStateWillChangeTo,
    // powerStateDidChangeTo, the idle-timer and power-domain calls and the
    // rest of the power-management API are not declared. phase0-kext calls
    // only the forms below.
    //
    static class IOPMrootDomain *getPMRootDomain(void);

    virtual void       PMinit(void);
    virtual void       PMstop(void);
    virtual void       joinPMtree(IOService *driver);
    virtual IOReturn   registerPowerDriver(IOService *controllingDriver,
                                           IOPMPowerState *powerStates,
                                           unsigned long numberOfStates);
    IOReturn           changePowerStateTo(unsigned long ordinal);
    virtual IOReturn   setPowerState(unsigned long powerStateOrdinal,
                                     IOService *whatDevice);

    //
    // Added for the remaining syntax-gate errors. Transcribed from
    // step7-results/apple-headers/IOKit/IOService.h (lines 632, 642):
    //
    //     virtual bool open(   IOService *       forClient,
    //         IOOptionBits      options = 0,
    //         void *        arg = NULL );
    //     virtual void close(  IOService *       forClient,
    //         IOOptionBits      options = 0 );
    //
    // IntelGtBringup and IntelSinkCandidateService call open(this) and
    // close(this) on their IOPCIDevice provider, which inherits both from
    // IOService. setPowerState() is already declared above (t-5110bd), so it
    // is not repeated here.
    //
    // NARROWER: handleOpen(), handleClose(), isOpen() and the rest of the
    // open/close API are not declared. phase0-kext calls only the forms below.
    //
    virtual bool       open(IOService *forClient, IOOptionBits options = 0,
                            void *arg = nullptr);
    virtual void       close(IOService *forClient, IOOptionBits options = 0);
};

#endif // NVSHIM_IOKIT_IOSERVICE_H
