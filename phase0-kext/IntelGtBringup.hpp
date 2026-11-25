// Opt-in Tiger Lake BCS0 execution. Not a Metal/IOAccelerator implementation.
#ifndef IntelGtBringup_hpp
#define IntelGtBringup_hpp
#include <IOKit/IOService.h>
#include <IOKit/pci/IOPCIDevice.h>
#include <IOKit/IOBufferMemoryDescriptor.h>
#include <IOKit/IODMACommand.h>
#include <IOKit/IOMemoryDescriptor.h>
#include <IOKit/IOLib.h>
#include <IOKit/IOLocks.h>
#include <IOKit/IOUserClient.h>
#include "IntelGtSurfaceHandles.hpp"
#include "IntelGtMocs.hpp"

struct IntelGtSurfaceRuntimeState;
struct IntelGtScanoutRuntimeState;
struct IGGtScanoutPlaneSample;
struct IGGtTeardownState; // IntelGtTeardown.hpp
// GT-2 (t-b13634), iggt-bringup=5 only. Forward declarations keep this header
// free of the event-source headers; IntelGtBringup.cpp includes them.
class IOWorkLoop;
class IOInterruptEventSource;
class IOFilterInterruptEventSource;

class IntelGtBringup : public IOService {
    OSDeclareDefaultStructors(IntelGtBringup)
public:
    bool init(OSDictionary *dict = nullptr) override;
    bool start(IOService *provider) override;
    void stop(IOService *provider) override;
    void free(void) override;
    // t-5110bd (INTEL-PM). Registered once cache programming or submission
    // retains BCS0 hardware state. Power-down attempts the proven-idle release of
    // IntelGtTeardown.hpp; otherwise the queue stays quarantined and latched off.
    IOReturn setPowerState(unsigned long powerStateOrdinal, IOService *whatDevice) override;
    IOReturn newUserClient(task_t task, void *securityID, UInt32 type,
                          OSDictionary *properties, IOUserClient **handler) override;
    // Kernel-client entry points; staged CPU buffers, synchronous GPU work.
    // They deliberately expose no arbitrary commands, MMIO or GPU addresses.
    IOReturn copySurface32(const void *source, void *destination,
                          UInt32 width, UInt32 height, UInt32 pitch,
                          UInt32 sourceBytes, UInt32 destinationBytes);
    IOReturn fillSurface32(void *destination,
                          UInt32 width, UInt32 height, UInt32 pitch,
                          UInt32 destinationBytes, UInt32 color);

    // Persistent arena entry points. Userspace supplies/receives opaque handles
    // only; resolution to a private-PPGTT address happens under fQueueLock.
    IOReturn allocatePersistentSurface32(UInt32 width, UInt32 height, UInt32 pitch,
                                         UInt64 *outHandle);
    IOReturn freePersistentSurface(UInt64 handle);
    IOReturn fillPersistentSurface32(UInt64 handle, UInt32 color);
    IOReturn copyPersistentSurface32(UInt64 sourceHandle, UInt64 destinationHandle);

    // Inherited-scanout entry point, iggt-bringup=4 only (IntelGtScanout.cpp).
    // Fills one rectangle of the pipe A plane 1 surface the firmware already
    // presents. The caller names pixels, never a GPU address. Synchronous:
    // returns after fence completion and CSB retirement, like the fills above.
    IOReturn fillScanoutRect32(UInt32 x, UInt32 y, UInt32 w, UInt32 h, UInt32 color);
    IOReturn copyScanoutRect32(const void *pixels, UInt32 sourceBytes,
                              UInt32 x, UInt32 y, UInt32 w, UInt32 h, UInt32 pitch);
    // Width and height of that sampled plane, for the user client's rectangle
    // check (IntelGtScanoutRect.hpp). kIOReturnNotReady unless iggt-bringup>=4
    // mapped a sample whose igPresentVerdict() was IG_PRESENT_OK (t-619d61).
    IOReturn scanoutPlaneSize32(UInt32 *outWidth, UInt32 *outHeight);
private:
    enum { PoolBytes = 128 * 1024, PoolPages = PoolBytes / 4096 };
    IOLock *fQueueLock;
    IOPCIDevice *fPCI;
    IOMemoryMap *fBarMap, *fPoolMap;
    IOBufferMemoryDescriptor *fPool;
    IODMACommand *fDMA;
    IntelGtSurfaceRuntimeState *fSurfaceRuntime;
    IntelGtScanoutRuntimeState *fScanoutRuntime;
    IGGtSurfaceHandleArena fSurfaceHandles = {};
    IGGtMocsState fMocs = {};
    IGGtMocsIo mocsIo(void);
    volatile UInt8 *fMMIO;
    UInt8 *fCPU;
    UInt64 fBarBytes, fBusAddress, fSavedPtes[PoolPages];
    UInt32 fGGTTBase, fGGTTEntries, fStage, fTrace, fPteCount;
    UInt32 fOldRingMode, fOldMiMode, fOldHws, fPatIndex;
    UInt32 fOldCsbPointer, fCsbHead, fContextId, fSequence, fRingTail;
    bool fRetired, fFaulted;
    UInt16 fOldPCICommand;
    bool fOpened, fPrepared, fDMABound, fPCIChanged;
    bool fRenderWake, fGTWake, fEngineChanged;
    bool fSubmissionPending, fCompleted, fQuarantined;
    // t-5110bd (INTEL-PM) teardown facts, read into IGGtTeardownState:
    //  fSubmitted        an EL_CTRL load was attempted; cleared only after the
    //                    release list has ended
    //  fSubmitRetained   cache-register programming or submitBatch() took the
    //                   hardware-state self-retain
    //  fHangObserved     fence/CSB timeout or failed doorbell store; never the
    //                    stop() refuse-new-work latch
    //  fRestoreUncertain a release walk re-quarantined part-way
    //  fPMJoined         PMinit() ran, so stop() owes PMstop()
    bool fSubmitted, fSubmitRetained, fHangObserved, fRestoreUncertain, fPMJoined;
    // A reset aborts the job. This proof permits a later idle-checked teardown,
    // never a successful completion report or automatic replay of that job.
    bool fResetAttempted, fResetQuiesced;
    UInt64 fIdleSleepAssertion; // IOPMDriverAssertionID (RootDomain.h); 0 = none
    void teardownState(IGGtTeardownState *out);
    bool releaseOwnedEngine(const char *why);
    void armSleepGuard(void);
    void dropIdleSleepAssertion(void);
    // t-b13634 (GT-2), iggt-bringup=5 only; stages 1-4 never touch these.
    // BCS0 completion sleeps on an interrupt, and the stage 3 poll loops stay
    // as the bounded fallback: a lost interrupt costs the old 1 ms poll step.
    // The filter runs in primary interrupt context, so it uses raw MMIO only,
    // with no IOLog and no lock. It follows gen11_irq_handler()
    // (i915_irq.c:560-593) for GT bank 0 and ORs the BCS0
    // GEN11_INTR_ENGINE_INTR bits (intel_gt_irq.c:124) into fIrqIir. The
    // work-loop action then wakes the waiter on fIrqLock.
    //  fIrqMasksSaved  RING_IMR was read into fOldRingImr before any mask
    //                  store; the release step (IG_GTTD_STEP_RESTORE_IRQ_MASKS,
    //                  release index 0) restores the masks only when it is set
    //  fIrqMasterSet   GT-2 set GEN11_MASTER_IRQ, so the release step clears it
    //  fIrqArmed       the source is on fIrqLoop and enabled; waits may sleep
    IOLock *fIrqLock;
    IOWorkLoop *fIrqLoop;
    IOFilterInterruptEventSource *fIrqSource;
    volatile UInt32 fIrqIir;
    volatile UInt32 fIrqObserved;
    volatile SInt32 fIrqCount;
    UInt32 fOldRingImr;
    bool fIrqMasksSaved, fIrqMasterSet, fIrqArmed;
    static bool irqFilter(OSObject *owner, IOFilterInterruptEventSource *source);
    static void irqAction(OSObject *owner, IOInterruptEventSource *source, int count);
    UInt32 irqRead32(UInt32 offset);
    void irqWrite32(UInt32 offset, UInt32 value);
    bool armInterrupt(void);
    void restoreInterruptMasks(void);
    void sleepForInterrupt(UInt32 bits);
    void publishIrqEvidence(void);
    UInt32 read32(UInt32 offset);
    bool write32(UInt32 offset, UInt32 value);
    bool wait32(UInt32 offset, UInt32 mask, UInt32 wanted, UInt32 polls);
    bool acquireWake(UInt32 request, UInt32 ack, bool &held);
    void observeMcr(UInt32 vendorId, UInt32 deviceId);
    void releaseWake(void);
    bool claimEngine(void);
    bool allocateMemory(void);
    bool stagePersistentSurface(void);
    bool releasePersistentSurface(void);
    // Borrowed inherited scanout: private leaf tables hung from pd[1..].
    bool mapScanout(void);
    void sampleScanout(IGGtScanoutPlaneSample *sample);
    bool validateScanoutMapping(void);
    bool drawScanoutProbe(void);
    bool releaseScanout(void);
    bool installGGTT(void);
    bool buildContext(void);
    bool submitCopy(void);
    bool submitBatch(UInt32 sequence);
    bool waitForRetirement(void);
    bool recoverOwnedEngine(void);
    bool reinitializeAfterReset(void);
    bool restoreGGTT(void);
    void cleanup(void);
    void fail(const char *reason);
};
#endif
