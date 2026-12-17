// SPDX-License-Identifier: MIT
// Experimental Tiger Lake BCS0 DMA/PPGTT/execlist backend.
// Register-state layout derives from the vendored Linux v6.12 intel_lrc.c
// gen12_xcs_offsets; descriptor fields from intel_lrc.h. No probe is modified.
#include "IntelGtBringup.hpp"
#include "IntelGtBlitter.hpp"
#include "IntelGtLrc.hpp"
#include "IntelGtWaBb.hpp"
#include "IntelGtRegSemantics.hpp"
#include "IntelGtDispatch.hpp"
#include "IntelGtCsb.hpp"
#include "IntelGtMcrObserve.hpp"
#include "IntelGtCopyPlan.hpp"
#include "IntelGtBlitABI.h"
#include "IntelGtBlitUserClient.hpp"
#include "IntelGtTeardown.hpp"
#include "IntelGtReset.hpp"
#include "IntelDisplay.hpp"
#include <pexpert/pexpert.h>
#include <mach/task.h>
#include <libkern/libkern.h>
#include <IOKit/IORegistryEntry.h>
#include <IOKit/pwr_mgt/RootDomain.h>
// GT-2 (t-b13634), iggt-bringup=5 only. IntelGtBringup.hpp forward-declares
// the event-source classes; kern/ gives IOLockSleepDeadline() its deadline
// and wait-result values.
#include <IOKit/IOWorkLoop.h>
#include <IOKit/IOTimerEventSource.h>
#include <IOKit/IOInterruptEventSource.h>
#include <IOKit/IOFilterInterruptEventSource.h>
#include <kern/clock.h>
#include <kern/kern_types.h>

#define GTLOG(fmt, ...) IOLog("IntelGtBringup: " fmt "\n", ##__VA_ARGS__)
OSDefineMetaClassAndStructors(IntelGtBringup, IOService);
namespace {
constexpr UInt32 BCS = 0x22000;
constexpr UInt32 GttTable = 0x800000;
// First sixteen pages are reserved for context, including its HWS page.
constexpr UInt32 Ring = 16 * 4096, Source = 17 * 4096, Dest = 18 * 4096;
constexpr UInt32 Fence = 19 * 4096, Pml4 = 20 * 4096;
constexpr UInt32 Pdp = 21 * 4096, Pd = 22 * 4096, Pt = 23 * 4096;
constexpr UInt32 Batch = 24 * 4096;
constexpr UInt32 Cookie = 0x47544350; // GTCP; CPU never stores this to Fence.
constexpr UInt32 RuntimeWindowMs = 120000u;
inline void barrier() { __asm__ volatile("mfence" ::: "memory"); }

// GT-2 (t-b13634), iggt-bringup=5 only. Each location below has its Stage 5
// row in IntelGtRegSemantics.hpp (t-4f24b2). Values are the vendored Linux
// v6.12 ones under reference/i915.
constexpr UInt32 RingImr = 0xA8;                  // intel_engine_regs.h:80, BCS0-relative
constexpr UInt32 GfxMstrIrq = 0x190010;           // i915_reg.h:2599 GEN11_GFX_MSTR_IRQ
constexpr UInt32 MasterIrq = 1u << 31;            // i915_reg.h:2600 GEN11_MASTER_IRQ
constexpr UInt32 GtDw0Irq = 1u << 0;              // i915_reg.h:2606 GEN11_GT_DW0_IRQ
constexpr UInt32 GtIntrDw0 = 0x190018;            // intel_gt_regs.h:1562 GEN11_GT_INTR_DW(0)
constexpr UInt32 RenderCopyIntrEnable = 0x190030; // intel_gt_regs.h:1588
constexpr UInt32 IntrIdentity0 = 0x190060;        // intel_gt_regs.h:1598 GEN11_INTR_IDENTITY_REG(0)
constexpr UInt32 IntrDataValid = 1u << 31;        // intel_gt_regs.h:1599 GEN11_INTR_DATA_VALID
constexpr UInt32 IirRegSelector0 = 0x190070;      // intel_gt_regs.h:1612 GEN11_IIR_REG_SELECTOR(0)
constexpr UInt32 BcsRsvdIntrMask = 0x1900A0;      // intel_gt_regs.h:1615 GEN11_BCS_RSVD_INTR_MASK
constexpr UInt32 BcsBank0Bit = 1u << 15;          // intel_gt_regs.h:1571 GEN11_BCS, bank 0
constexpr UInt32 IrqUser = 1u << 0;               // i915_reg.h:578 GT_RENDER_USER_INTERRUPT
constexpr UInt32 IrqContextSwitch = 1u << 8;      // i915_reg.h:572 GT_CONTEXT_SWITCH_INTERRUPT
constexpr UInt32 IrqBcs0 = IrqUser | IrqContextSwitch;
// Software-only latch kept in fIrqIir above the 16-bit engine field
// (GEN11_INTR_ENGINE_INTR, intel_gt_regs.h:1602), so it never aliases a
// hardware bit. The filter sets it when it leaves GT-2's master enable off.
constexpr UInt32 IrqLatchedOff = 1u << 31;
// intel_gt_irq.c:46-50 spins about 100 us for DATA_VALID. Primary interrupt
// context has no clock here, so the bound is a read count instead.
constexpr UInt32 IrqIdentityPolls = 256;
// GEN11_INTR_ENGINE_CLASS / _INSTANCE (intel_gt_regs.h:1600-1601) of BCS0:
// class 3 (Linux COPY_ENGINE_CLASS, not in the vendored subset), instance 0.
// A mismatch only drops the bit, and the wait degrades to the 1 ms poll.
constexpr UInt32 IrqCopyClass = 3, IrqCopyInstance = 0;
// One fallback step: 1 x 1,000,000 ns, the value of kMillisecondScale.
constexpr UInt32 IrqWaitStepNs = 1000u * 1000u;
}

bool IntelGtBringup::init(OSDictionary *dict) {
    if (!IOService::init(dict)) return false;
    fQueueLock=nullptr;
    fPCI=nullptr; fBarMap=nullptr; fPoolMap=nullptr; fPool=nullptr; fDMA=nullptr;
    fSurfaceRuntime=nullptr;
    fScanoutRuntime=nullptr;
    fPresentRuntime=nullptr;
    fMMIO=nullptr; fCPU=nullptr; fBarBytes=0; fBusAddress=0;
    bzero(fSavedPtes,sizeof(fSavedPtes));
    fGGTTBase=0; fGGTTEntries=0; fStage=0; fTrace=0; fPteCount=0;
    fOldRingMode=0; fOldMiMode=0; fOldHws=0; fPatIndex=0; fOldPCICommand=0;
    fMocs={};
    fExperimentalCacheMode=0;
    fScanoutPixelProof=false;
    fBootstrapTouched=0;
    fOpened=false;
    fWakeReleaseVerified=false;
    fPrepared=false;
    fDMABound=false;
    fPCIChanged=false;
    fRenderWake=false; fGTWake=false; fEngineChanged=false;
    fSubmissionPending=false; fCompleted=false; fQuarantined=false;
    fSubmitted=false; fSubmitRetained=false; fHangObserved=false;
    fRestoreUncertain=false; fPMJoined=false; fIdleSleepAssertion=0;
    fResetAttempted=false; fResetQuiesced=false;
    fOldCsbPointer=0; fCsbHead=IG_GTCSB_ENTRIES_I915_12-1u;
    fContextId=0; fSequence=Cookie; fRingTail=0;
    fRetired=true; fFaulted=false;
    // GT-2 (t-b13634): nothing is allocated or armed until stage 5 asks.
    fIrqLock=nullptr; fIrqLoop=nullptr; fIrqSource=nullptr;
    fIrqIir=0; fIrqObserved=0; fIrqCount=0; fOldRingImr=0;
    fIrqMasksSaved=false; fIrqMasterSet=false; fIrqArmed=false;
    fQueueLock=IOLockAlloc();
    return fQueueLock!=nullptr;
}

// ---- GT-2 (t-b13634), iggt-bringup=5 only ---------------------------------
// Raw accessors for the filter, which runs in primary interrupt context: no
// IOLog, no lock, no trace counter, no readback. The thread-context arm and
// restore paths also use irqWrite32() for the two WRITE_ONLY rows
// (GEN11_RENDER_COPY_INTR_ENABLE, GEN11_BCS_RSVD_INTR_MASK), which no
// vendored line reads back, and for the WRITE_1_TO_CLEAR master; they log
// each such store themselves.
UInt32 IntelGtBringup::irqRead32(UInt32 o) {
    if (!fMMIO || (o & 3) || (UInt64)o+4 > fBarBytes) return 0xffffffff;
    UInt32 v=*reinterpret_cast<volatile UInt32 *>(fMMIO+o);
    barrier();
    return v;
}
void IntelGtBringup::irqWrite32(UInt32 o, UInt32 v) {
    if (!fStage || !fOpened || !fMMIO || (o & 3) || (UInt64)o+4 > fBarBytes) return;
    *reinterpret_cast<volatile UInt32 *>(fMMIO+o)=v;
    barrier();
}

// gen11_irq_handler() (i915_irq.c:560-593), GT bank 0 and BCS0 only.
// GEN11_DISPLAY_IRQ and every other source are read and never acked.
bool IntelGtBringup::irqFilter(OSObject *owner, IOFilterInterruptEventSource *source) {
    (void)source;
    IntelGtBringup *me=OSDynamicCast(IntelGtBringup,owner);
    // Not armed, or latched off below: not ours, and the master is left
    // alone. A shared INTx line also lands here.
    if (!me || !me->fIrqArmed || (me->fIrqIir & IrqLatchedOff)) return false;
    // gen11_master_intr_disable(): store 0, then sample the level
    // indications (i915_irq.c:544, :552).
    me->irqWrite32(GfxMstrIrq,0);
    const UInt32 master=me->irqRead32(GfxMstrIrq);
    if (master==0xffffffff) return false; // device gone; nothing to ack
    if (!master) {                        // i915_irq.c:572-574
        me->irqWrite32(GfxMstrIrq,MasterIrq);
        return false;
    }
    UInt32 served=0, foreign=master & ~(GtDw0Irq|MasterIrq);
    if (master & GtDw0Irq) {
        // gen11_gt_bank_handler(), bank 0 (intel_gt_irq.c:149-166).
        const UInt32 dw=me->irqRead32(GtIntrDw0);
        if (dw==0xffffffff) return false;
        foreign|=dw & ~BcsBank0Bit;
        if (dw & BcsBank0Bit) {
            // gen11_gt_engine_identity(): select the source (intel_gt_irq.c:40),
            // wait for DATA_VALID (:46-50), then ack it (:58-59).
            me->irqWrite32(IirRegSelector0,BcsBank0Bit);
            UInt32 ident=0;
            for (UInt32 i=0; i<IrqIdentityPolls; ++i) {
                ident=me->irqRead32(IntrIdentity0);
                if (ident==0xffffffff || (ident & IntrDataValid)) break;
            }
            if (ident!=0xffffffff && (ident & IntrDataValid)) {
                me->irqWrite32(IntrIdentity0,IntrDataValid);
                // gen11_gt_identity_handler() (:120-124): class 18:16,
                // instance 25:20, engine bits 15:0.
                if (((ident>>16)&0x7u)==IrqCopyClass && ((ident>>20)&0x3fu)==IrqCopyInstance)
                    served=ident & IrqBcs0;
            }
            // Clear only the bit served, as gen11_gt_reset_one_iir() does
            // (:205). :166 writes back the whole sample because i915 has
            // served every bit in it; GT-2 has served only BCS0.
            me->irqWrite32(GtIntrDw0,BcsBank0Bit);
        }
    }
    if (served) {
        // Keep cumulative delivery evidence separate from the pending bits
        // consumed by sleepForInterrupt(). Publication stays out of the filter.
        __atomic_fetch_or(&me->fIrqObserved,served,__ATOMIC_SEQ_CST);
        __atomic_fetch_or(&me->fIrqIir,served,__ATOMIC_SEQ_CST);
        __atomic_fetch_add(&me->fIrqCount,1,__ATOMIC_SEQ_CST);
    }
    // gen11_master_intr_enable() (i915_irq.c:586). One exception: GT-2
    // serves no display or other GT source, so if GT-2 turned the master on
    // itself and a foreign indication is pending, re-enabling would raise it
    // again forever. GT-2 leaves its master off and latches instead; every
    // later wait degrades to the 1 ms poll. A master that was already on
    // before GT-2 is always given back.
    if (foreign && me->fIrqMasterSet) {
        __atomic_fetch_or(&me->fIrqIir,IrqLatchedOff,__ATOMIC_SEQ_CST);
    } else {
        me->irqWrite32(GfxMstrIrq,MasterIrq);
    }
    return served!=0;
}

// Work-loop context, after a filter that returned true. Taking fIrqLock
// first closes the window between the waiter's bit test and its sleep.
void IntelGtBringup::irqAction(OSObject *owner, IOInterruptEventSource *source, int count) {
    (void)source; (void)count;
    IntelGtBringup *me=OSDynamicCast(IntelGtBringup,owner);
    if (!me || !me->fIrqLock) return;
    IOLockLock(me->fIrqLock);
    IOLockWakeup(me->fIrqLock,const_cast<UInt32 *>(&me->fIrqIir),false);
    IOLockUnlock(me->fIrqLock);
    me->publishIrqEvidence();
}

// Thread/work-loop context only. Arming does not establish interrupt delivery.
void IntelGtBringup::publishIrqEvidence() {
    if (fStage!=5) return;
    setProperty("GTIrqArmed",fIrqArmed);
    setProperty("GTIrqCount",(UInt32)__atomic_load_n(&fIrqCount,__ATOMIC_SEQ_CST),32);
    setProperty("GTIrqObservedBits",__atomic_load_n(&fIrqObserved,__ATOMIC_SEQ_CST),32);
    setProperty("GTIrqLatchedOff",
                (__atomic_load_n(&fIrqIir,__ATOMIC_SEQ_CST)&IrqLatchedOff)!=0);
}

// start() calls this at stage 5 only, after buildContext() and before the
// first submit, with forcewake held. false means "poll as stage 3 does";
// whatever was acquired has already been given back.
bool IntelGtBringup::armInterrupt() {
    if (fStage!=5 || !fPCI || !fMMIO || fIrqSource) return false;
    if (!fIrqLock) fIrqLock=IOLockAlloc();
    if (!fIrqLock) return false;
    fIrqLoop=IOWorkLoop::workLoop();
    if (!fIrqLoop) return false;
    // Interrupt index 0 of the IOPCIDevice provider. The tests/kextshim
    // IOService has no getInterruptType() yet (asked in q-20a594), so the MSI
    // index is not looked up. The filter is safe on a shared line: it claims
    // only a BCS0 identity it has acked.
    fIrqSource=IOFilterInterruptEventSource::filterInterruptEventSource(this,
        &IntelGtBringup::irqAction,&IntelGtBringup::irqFilter,fPCI,0);
    if (!fIrqSource) { restoreInterruptMasks(); return false; }
    if (fIrqLoop->addEventSource(fIrqSource)!=kIOReturnSuccess) {
        OSSafeReleaseNULL(fIrqSource);
        restoreInterruptMasks();
        return false;
    }
    // RING_IMR is a READBACK_EQUAL row: save it before any mask store so the
    // release step can put back exactly what was there.
    const UInt32 imr=read32(BCS+RingImr);
    if (imr==0xffffffff) { restoreInterruptMasks(); return false; }
    fOldRingImr=imr; fIrqMasksSaved=true;
    // gen8_logical_ring_enable_irq() (intel_execlists_submission.c:3261-3263)
    // with irq_enable_mask | irq_keep_mask (:3512-3513); the shift is 0 from
    // Gen11 on.
    const UInt32 imrArmed=~IrqBcs0;
    if (!write32(BCS+RingImr,imrArmed) || read32(BCS+RingImr)!=imrArmed) {
        // Nothing else has been stored yet: put RING_IMR back on its own, so
        // the release step does not store the two write-only rows either.
        fIrqMasksSaved=false;
        write32(BCS+RingImr,fOldRingImr);
        restoreInterruptMasks();
        return false;
    }
    // gen11_gt_irq_postinstall() (intel_gt_irq.c:276-277, :293, :302) with
    // irqs limited to the two BCS0 bits. dmask repeats irqs in both halves;
    // GT-2 stores only the low (copy) half, so the render half stays at the
    // 0 that gen11_gt_irq_reset() leaves (:218). If the halves were the
    // other way round, no BCS bit would reach GEN11_GT_INTR_DW and every
    // wait would fall back to the 1 ms poll.
    GTLOG("%u W32 %08x <- %08x (write-only)",++fTrace,RenderCopyIntrEnable,IrqBcs0);
    irqWrite32(RenderCopyIntrEnable,IrqBcs0);
    GTLOG("%u W32 %08x <- %08x (write-only)",++fTrace,BcsRsvdIntrMask,~(IrqBcs0<<16));
    irqWrite32(BcsRsvdIntrMask,~(IrqBcs0<<16));
    fIrqIir=0; fIrqObserved=0; fIrqCount=0;
    // Armed before enable(), so the first filter call already sees it.
    fIrqArmed=true;
    fIrqSource->enable();
    // Master last. Sample bit 31 and set it only if it is off; the release
    // step then undoes only GT-2's own store.
    const UInt32 master=irqRead32(GfxMstrIrq);
    if (master==0xffffffff) { restoreInterruptMasks(); return false; }
    if (!(master & MasterIrq)) {
        GTLOG("%u W32 %08x <- %08x (master)",++fTrace,GfxMstrIrq,MasterIrq);
        fIrqMasterSet=true;
        irqWrite32(GfxMstrIrq,MasterIrq);
    }
    setProperty("GTIrqArmed",true);
    setProperty("GTIrqMasterSetByGt2",fIrqMasterSet);
    GTLOG("BCS0 interrupt armed: RING_IMR %08x -> %08x, master sample %08x",
          fOldRingImr,imrArmed,master);
    return true;
}

// Release index 0, IG_GTTD_STEP_RESTORE_IRQ_MASKS (IntelGtTeardown.hpp). It
// runs first in cleanup(), while forcewake and the BAR are still held, and
// does nothing unless armInterrupt() got that far. Each store is guarded by
// the flag that recorded it, and the flag is cleared first, so it is
// idempotent.
void IntelGtBringup::restoreInterruptMasks() {
    fIrqArmed=false; // waits are IOSleep(1) from here on
    // disable() first: IOInterruptController::disableInterrupt() spins until
    // a handler already running on another CPU has returned, so no filter
    // store can land after the restores below. An interrupt raised in
    // between is dropped, which is harmless.
    if (fIrqSource) fIrqSource->disable();
    if (fIrqMasterSet) {
        fIrqMasterSet=false;
        GTLOG("%u W32 %08x <- %08x (master)",++fTrace,GfxMstrIrq,0u);
        irqWrite32(GfxMstrIrq,0); // the i915_irq.c:544 value
    }
    if (fIrqMasksSaved) {
        fIrqMasksSaved=false;
        // gen11_gt_irq_reset() values (intel_gt_irq.c:227, :218). Both rows
        // are WRITE_ONLY, so there was no earlier value to save.
        GTLOG("%u W32 %08x <- %08x (write-only)",++fTrace,BcsRsvdIntrMask,~0u);
        irqWrite32(BcsRsvdIntrMask,~0u);
        GTLOG("%u W32 %08x <- %08x (write-only)",++fTrace,RenderCopyIntrEnable,0u);
        irqWrite32(RenderCopyIntrEnable,0);
        // RING_IMR back to the value read before the first mask store.
        if (!write32(BCS+RingImr,fOldRingImr) || read32(BCS+RingImr)!=fOldRingImr)
            setProperty("GTIrqRestoreMismatch",true);
    }
    if (fIrqSource) {
        if (fIrqLoop) fIrqLoop->removeEventSource(fIrqSource);
        OSSafeReleaseNULL(fIrqSource);
    }
    OSSafeReleaseNULL(fIrqLoop);
    publishIrqEvidence();
    fIrqIir=0;
}

// One fallback step of the stage 3 poll loops. Stages 1-4 never arm, so they
// keep exactly IOSleep(1). Armed, it sleeps on fIrqLock until one of bits
// arrives or the same 1 ms passes, then consumes those bits. The callers
// keep their 1000-step bounds and re-check fence/CSB memory every step, so a
// lost or latched-off interrupt costs only the old poll timing.
void IntelGtBringup::sleepForInterrupt(UInt32 bits) {
    if (!fIrqArmed || !fIrqLock || (fIrqIir & IrqLatchedOff)) { IOSleep(1); return; }
    UInt64 deadline=0;
    clock_interval_to_deadline(1,IrqWaitStepNs,&deadline);
    IOLockLock(fIrqLock);
    while (fIrqArmed && !(fIrqIir & bits)) {
        if (IOLockSleepDeadline(fIrqLock,const_cast<UInt32 *>(&fIrqIir),
                                deadline,THREAD_UNINT)==THREAD_TIMED_OUT) break;
    }
    __atomic_fetch_and(&fIrqIir,~bits,__ATOMIC_SEQ_CST);
    IOLockUnlock(fIrqLock);
}

UInt32 IntelGtBringup::read32(UInt32 o) {
    if (!fMMIO || (o & 3) || (UInt64)o+4 > fBarBytes) return 0xffffffff;
    UInt32 v = *reinterpret_cast<volatile UInt32 *>(fMMIO+o);
    barrier();
    GTLOG("%u R32 %08x = %08x", ++fTrace, o, v);
    return v;
}
bool IntelGtBringup::write32(UInt32 o, UInt32 v) {
    if (!fStage || !fOpened || !fMMIO || (o & 3) || (UInt64)o+4 > fBarBytes) return false;
    const IGGtRegWriteIo io={this,
        [](void *context,IGU32 offset,IGU32 value)->bool {
            IntelGtBringup *me=static_cast<IntelGtBringup *>(context);
            GTLOG("%u W32 %08x <- %08x",++me->fTrace,offset,value);
            *reinterpret_cast<volatile UInt32 *>(me->fMMIO+offset)=value;
            barrier();
            return true;
        },
        [](void *context,IGU32 offset)->IGU32 {
            return static_cast<IntelGtBringup *>(context)->read32(offset);
        }};
    IGGtRegWriteResult result={};
    const UInt32 verdict=igGtRegWrite32(&io,fBarBytes,o,v,&result);
    setProperty("GTBringupWriteOffset",o,32);
    setProperty("GTBringupWriteVerdict",verdict,32);
    setProperty("GTBringupWriteVerdictName",igGtRegWriteVerdictName(verdict));
    setProperty("GTBringupWriteAttempted",result.storeAttempted);
    setProperty("GTBringupWriteIssued",result.issued);
    setProperty("GTBringupWriteReadAttempted",result.readAttempted);
    setProperty("GTBringupWriteCompareMask",result.compareMask,32);
    setProperty("GTBringupWriteReadback",result.readback,32);
    // Forcewake ACK, reset READY/GDRST and CSB waits remain with their owners.
    return igGtRegWriteAccepted(verdict);
}
bool IntelGtBringup::wait32(UInt32 o, UInt32 mask, UInt32 wanted, UInt32 polls) {
    for (UInt32 i=0; i<polls; ++i) {
        UInt32 v=read32(o);
        if (v==0xffffffff) return false;
        if ((v & mask)==wanted) return true;
        IOSleep(1);
    }
    return false;
}
IGGtMocsIo IntelGtBringup::mocsIo() {
    return {this,
        [](void *context,IGU32 offset)->IGU32 {
            return static_cast<IntelGtBringup *>(context)->read32(offset);
        },
        [](void *context,IGU32 offset,IGU32 value)->bool {
            IntelGtBringup *me=static_cast<IntelGtBringup *>(context);
            // The helper records its restore obligation before this callback.
            // Keep that obligation alive even if the first store/readback fails.
            if (!me->fSubmitRetained) { me->fSubmitRetained=true; me->retain(); }
            return me->write32(offset,value);
        }};
}

bool IntelGtBringup::acquireWake(UInt32 req, UInt32 ack, bool &held) {
    // Never reset somebody else's forcewake references.
    if (!wait32(ack,1,0,50)) return false;
    held=true; // also release our request if acknowledgement times out
    return write32(req,0x00010001) && wait32(ack,1,1,50);
}
void IntelGtBringup::releaseWake() {
    if (!fRenderWake && !fGTWake) return;
    const auto releaseDomain=[this](UInt32 req,UInt32 ack,bool &held) {
        if (!held) return true;
        const bool issued=write32(req,0x00010000);
        const bool cleared=wait32(ack,1,0,50);
        held=false;
        return issued && cleared;
    };
    const bool renderReleased=releaseDomain(0xa278,0xd84,fRenderWake);
    const bool gtReleased=releaseDomain(0xa188,0x130044,fGTWake);
    fWakeReleaseVerified=renderReleased && gtReleased;
    setProperty("GTBringupForcewakeReleaseVerified",fWakeReleaseVerified);
    if (!fWakeReleaseVerified && !getProperty("GTBringupError"))
        fail("forcewake release was not verified");
}
void IntelGtBringup::fail(const char *why) {
    GTLOG("STOP: %s",why);
    setProperty("GTBringupError",why);
}

// A start() that refuses AFTER the provider was identified stays registered.
//
// Returning false makes IOKit detach and free this instance, and every
// setProperty() verdict published to explain the refusal goes with it: the
// operator is left with one IOLog line and needs a second boot to learn which
// step refused. It also leaves the match category empty, so a later matching
// pass over the same nub instantiates the class again and repeats the
// hardware sequence in the same boot. (Audit, 2026-12-03, before any hardware
// run.) So: report, give back everything through cleanup() -- which leaves
// nothing held unless it quarantined, the same state stage 2 ends in -- and
// stay attached as a registry record. tools/iggt-capture.py reads
// GTBringupError and never passes a stage that carries one.
//
// The two exits that still return false are the ones before any of this
// applies: no boot argument, and a provider that is not the supported device.
bool IntelGtBringup::refusedStart(const char *why) {
    if (why) fail(why);
    cleanup();
    setProperty("GTBringupStartRefused",true);
    registerService();
    return true;
}

// Diagnostic only. Called once after successful startup BAR/wake validation;
// the verdict is published, never used to authorize steering or other writes.
void IntelGtBringup::observeMcr(UInt32 vendorId, UInt32 deviceId) {
    const IGGtMcrObservePrerequisites prerequisites={vendorId,deviceId,
        fStage!=0,fOpened && fPCI,fMMIO && fBarMap,fBarBytes,fGTWake,fRenderWake};
    const IGGtMcrObserveIo io={this,
        [](void *context,IGU32 offset,IGU32 *value)->bool {
            *value=static_cast<IntelGtBringup *>(context)->read32(offset);
            return *value!=0xffffffffu;
        }};
    IGGtMcrObservation result={};
    const UInt32 verdict=igGtMcrObserveTgl(&io,&prerequisites,&result);
    setProperty("GTBringupMcrObserveVerdict",verdict,32);
    setProperty("GTBringupMcrObserveVerdictName",igGtMcrObserveVerdictName(verdict));
    setProperty("GTBringupMcrVendorId",result.vendorId,32);
    setProperty("GTBringupMcrDeviceId",result.deviceId,32);
    setProperty("GTBringupMcrReadCount",result.readCount,32);
    setProperty("GTBringupMcrReadableMask",result.readableMask,32);
    setProperty("GTBringupMcrRequiresGt",result.requiresGt);
    setProperty("GTBringupMcrRequiresRender",result.requiresRender);
    setProperty("GTBringupMcrGtHeldAtObservation",fGTWake);
    setProperty("GTBringupMcrRenderHeldAtObservation",fRenderWake);
    setProperty("GTBringupMcrSliceEnable0",result.reads[0][IG_GTMCO_SLICE].value,32);
    setProperty("GTBringupMcrDssEnable0",result.reads[0][IG_GTMCO_DSS].value,32);
    setProperty("GTBringupMcrL3Fuse0",result.reads[0][IG_GTMCO_L3].value,32);
    setProperty("GTBringupMcrSelector0",result.reads[0][IG_GTMCO_SELECTOR].value,32);
    setProperty("GTBringupMcrSliceEnable1",result.reads[1][IG_GTMCO_SLICE].value,32);
    setProperty("GTBringupMcrDssEnable1",result.reads[1][IG_GTMCO_DSS].value,32);
    setProperty("GTBringupMcrL3Fuse1",result.reads[1][IG_GTMCO_L3].value,32);
    setProperty("GTBringupMcrSelector1",result.reads[1][IG_GTMCO_SELECTOR].value,32);
    setProperty("GTBringupMcrSamplesStable",result.samplesStable);
    setProperty("GTBringupMcrDecodeVerdict",result.decodeVerdict,32);
    setProperty("GTBringupMcrDecodeVerdictName",igGtMcrVerdictName(result.decodeVerdict));
    setProperty("GTBringupMcrPlanVerdict",result.planVerdict,32);
    setProperty("GTBringupMcrPlanVerdictName",igGtMcrVerdictName(result.planVerdict));
    setProperty("GTBringupMcrDecodeValid",result.decodeValid);
    setProperty("GTBringupMcrPlanValid",result.planValid);
    setProperty("GTBringupMcrDssMask",result.decodeValid?result.topology.dssMask:0u,32);
    setProperty("GTBringupMcrL3BankMask",result.decodeValid?result.topology.l3BankMask:0u,32);
    setProperty("GTBringupMcrLowestDss",result.decodeValid?result.topology.defaultSubslice:IG_GT_BASE_INVALID,32);
    setProperty("GTBringupMcrLowestL3Bank",result.decodeValid?result.topology.lowestL3Bank:IG_GT_BASE_INVALID,32);
    setProperty("GTBringupMcrSeparateL3",result.decodeValid?(UInt32)result.topology.l3BankSteeringRequired:IG_GT_BASE_INVALID,32);
    setProperty("GTBringupMcrOldSelector",result.planValid?result.plan.expectedOldValue:IG_GT_BASE_INVALID,32);
    setProperty("GTBringupMcrPlannedSelector",result.planValid?result.plan.writeValue:IG_GT_BASE_INVALID,32);
    setProperty("GTBringupMcrSelectorMask",result.planValid?result.plan.clearMask:0u,32);
    setProperty("GTBringupMcrSteeringApplied",false);
}

bool IntelGtBringup::experimentalGtIdle() {
    constexpr UInt32 gucStatusReg=0xc000u; // intel_guc_reg.h
    const UInt32 guc=read32(gucStatusReg);
    setProperty("GTExperimentalCacheGuCStatus",guc,32);
    if (!igGtExperimentalGucInReset(guc)) {
        fail("experimental cache bootstrap: GuC reset state unproven");
        return false;
    }
    const auto coldRing=[this](UInt32 base)->bool {
        for (UInt32 sample=0; sample<2; ++sample) {
            const UInt32 ctl=read32(base+0x3c);
            const UInt32 mi=read32(base+0x9c);
            const UInt32 mode=read32(base+0x29c);
            const UInt32 head=read32(base+0x34);
            const UInt32 tail=read32(base+0x30);
            const UInt32 execlist=read32(base+0x234);
            if (!igGtExperimentalColdRing(ctl,mi,mode,head,tail,execlist)) {
                setProperty("GTExperimentalCacheBlockedRing",base,32);
                setProperty("GTExperimentalCacheRingCtl",ctl,32);
                setProperty("GTExperimentalCacheRingMiMode",mi,32);
                setProperty("GTExperimentalCacheRingMode",mode,32);
                setProperty("GTExperimentalCacheRingHead",head,32);
                setProperty("GTExperimentalCacheRingTail",tail,32);
                setProperty("GTExperimentalCacheRingExeclist",execlist,32);
                return false;
            }
        }
        return true;
    };
    if (!coldRing(0x2000u) || !coldRing(BCS)) {
        fail("experimental cache bootstrap: render or copy ring ownership unproven");
        return false;
    }
    // i915 tgl_info lists VCS0, VCS2 and VECS0. On TGL the fuse bits
    // indicate disabled engines. Only sample enabled media engines and only
    // while their own forcewake ACK is asserted.
    const UInt32 mediaDisable=read32(0x9140);
    setProperty("GTExperimentalCacheMediaDisable",mediaDisable,32);
    if (mediaDisable==~0u) {
        fail("experimental cache bootstrap: media fuse state unreadable");
        return false;
    }
    struct MediaEngine { UInt32 base, disabled, request, ack; };
    constexpr MediaEngine media[] = {
        {0x1c0000u, 1u<<0, 0xa540u, 0xd50u},
        {0x1d0000u, 1u<<2, 0xa548u, 0xd58u},
        {0x1c8000u, 1u<<16, 0xa560u, 0xd70u}
    };
    for (const auto &engine : media) {
        if (mediaDisable & engine.disabled) continue;
        const UInt32 ack=read32(engine.ack);
        if ((UInt64)engine.request+sizeof(UInt32)>fBarBytes ||
            ack==~0u || (ack & 1u)) {
            setProperty("GTExperimentalCacheBlockedRing",engine.base,32);
            fail("experimental cache bootstrap: media forcewake already owned or unreadable");
            return false;
        }
        volatile UInt32 *request=reinterpret_cast<volatile UInt32 *>(fMMIO+engine.request);
        *request=0x00010001u;
        barrier();
        const bool cold=wait32(engine.ack,1,1,50) && coldRing(engine.base);
        *request=0x00010000u;
        barrier();
        const bool released=wait32(engine.ack,1,0,50);
        if (!cold || !released) {
            setProperty("GTExperimentalCacheBlockedRing",engine.base,32);
            fail("experimental cache bootstrap: media ring or wake release unproven");
            return false;
        }
    }
    const bool idle=read32(gucStatusReg)==guc;
    setProperty("GTExperimentalCacheGtIdle",idle);
    if (!idle) fail("experimental cache bootstrap: GuC changed during the engine census");
    return idle;
}

bool IntelGtBringup::writeExperimentalCacheWord(UInt32 index, bool restore) {
    if (index>=IG_GTEX_CACHE_COUNT || !igGtExperimentalCacheAllowed(fStage,fExperimentalCacheMode) ||
        !fOpened || !fMMIO || !fGTWake || !fRenderWake ||
        !(fBootstrapTouched & (1u<<index))) return false;
    const UInt32 gtAck=read32(0x130044u), renderAck=read32(0xd84u);
    if (gtAck==~0u || renderAck==~0u || !(gtAck & 1u) || !(renderAck & 1u) ||
        !igGtExperimentalGucInReset(read32(0xc000u))) return false;
    const UInt32 offset=IG_GTEX_CACHE_REGS[index];
    if ((UInt64)offset+sizeof(UInt32)>fBarBytes) return false;
    const UInt32 value=restore ? IG_GTEX_FIRMWARE[index] : IG_GTEX_CACHE_TARGET[index];
    GTLOG("%u experimental cache W32 %08x <- %08x",++fTrace,offset,value);
    *reinterpret_cast<volatile UInt32 *>(fMMIO+offset)=value;
    barrier();
    return true; // The transaction performs the posting read and comparison.
}

IGGtExperimentalCacheIo IntelGtBringup::experimentalCacheIo() {
    return {this,
        [](void *context,IGU32 offset)->IGU32 {
            return static_cast<IntelGtBringup *>(context)->read32(offset);
        },
        [](void *context,IGU32 index,bool restore)->bool {
            return static_cast<IntelGtBringup *>(context)->writeExperimentalCacheWord(index,restore);
        }};
}

bool IntelGtBringup::bootstrapExperimentalCache() {
    if (!igGtExperimentalCacheAllowed(fStage,fExperimentalCacheMode) ||
        !fOpened || !fGTWake || !fRenderWake) {
        fail("experimental cache bootstrap: stage or ownership preconditions failed");
        return false;
    }
    if (!experimentalGtIdle()) return false;
    for (UInt32 i=0; i<IG_GTEX_CACHE_COUNT; ++i) {
        const UInt32 original=read32(IG_GTEX_CACHE_REGS[i]);
        const UInt32 confirm=read32(IG_GTEX_CACHE_REGS[i]);
        if (original!=IG_GTEX_FIRMWARE[i] || confirm!=original) {
            setProperty("GTExperimentalCacheRejectedOffset",IG_GTEX_CACHE_REGS[i],32);
            setProperty("GTExperimentalCacheRejectedSample",original,32);
            setProperty("GTExperimentalCacheRejectedConfirm",confirm,32);
            fail("experimental cache bootstrap: unsupported firmware cache snapshot");
            return false;
        }
    }
    for (UInt32 i=0; fExperimentalCacheMode==1 && i<IG_TRANSCODER_COUNT; ++i) {
        const UInt32 conf=read32(igTransConfReg(i));
        if (conf==0xffffffffu || (conf & (IG_TRANSCONF_ENABLE | IG_TRANSCONF_STATE_ENABLE))) {
            setProperty("GTExperimentalCacheBlockedTranscoder",i,32);
            setProperty("GTExperimentalCacheBlockedTranscoderConf",conf,32);
            fail("experimental cache bootstrap: transcoder active or unreadable");
            return false;
        }
    }
    const auto verdict=igGtExperimentalCacheApply(experimentalCacheIo(),fBootstrapTouched);
    if (verdict!=IGGtExperimentalCacheVerdict::applied) {
        fail(verdict==IGGtExperimentalCacheVerdict::snapshotChanged
             ? "experimental cache bootstrap: cache snapshot changed before write"
             : "experimental cache bootstrap: cache register write did not verify");
        return false;
    }
    setProperty("GTExperimentalCacheBootstrapped",true);
    return true;
}

bool IntelGtBringup::restoreExperimentalCache() {
    const bool restored=igGtExperimentalCacheRestore(experimentalCacheIo(),fBootstrapTouched);
    setProperty("GTExperimentalCachePendingRestoreMask",fBootstrapTouched,32);
    setProperty("GTExperimentalCacheRestored",restored);
    return restored;
}

bool IntelGtBringup::claimEngine() {
    // Only a cold, unconfigured copy engine is eligible. Idle alone is NOT
    // ownership: a driver can have queued work while the engine is idle.
    UInt32 ctl=read32(BCS+0x3c), mi=read32(BCS+0x9c), mode=read32(BCS+0x29c);
    if (ctl==0xffffffff || mi==0xffffffff || mode==0xffffffff) return false;
    if ((ctl & 1) || !(mi & (1u<<9)) || (mode & ((1u<<3)|(1u<<15)))) {
        fail("BCS0 already configured/busy; no takeover or reset attempted");
        return false;
    }
    fOldCsbPointer=read32(BCS+IG_GTCSB_CONTEXT_STATUS_PTR_I915_0x3A0);
    if (fOldCsbPointer==0xffffffff) return false;
    fOldRingMode=mode; fOldMiMode=mi; fOldHws=read32(BCS+0x80);
    if (fOldHws==0xffffffff) return false;
    if (fExperimentalCacheMode && !bootstrapExperimentalCache()) return false;
    // The platform's defined PAT indices are 0–3 (Tiger Lake PRM vol. 6);
    // experimental mode provisioned index 3 and must use that exact slot.
    for (UInt32 i=fExperimentalCacheMode ? 3u : 0u; i<4; ++i) {
        UInt32 pat=read32(0x4800+4*i);
        if (pat!=0xffffffff && (pat & 3)==0) {
            fPatIndex=i;
            const IGGtMocsIo io=mocsIo();
            const UInt32 verdict=igGtMocsPrepare(&io,fOpened && fGTWake && fRenderWake,&fMocs);
            setProperty("GTBringupMocsCaptureVerdict",verdict,32);
            setProperty("GTBringupMocsCaptureVerdictName",igGtMocsVerdictName(verdict));
            setProperty("GTBringupMocsSnapshotValid",fMocs.valid);
            if (igGtMocsSucceeded(verdict)) {
                setProperty("GTBringupMocsOldCmdCctl",fMocs.saved.command,32);
                setProperty("GTBringupMocsOldBlitCctl",fMocs.saved.blit,32);
            }
            return igGtMocsSucceeded(verdict);
        }
    }
    fail("no existing uncached PAT entry");
    return false;
}

// Refuse every stage that programs a DMA address while Apple's VT-d mapper is
// active. UNVERIFIED AUDIT FINDING, 2026-12-03, taken in its safe direction.
//
// allocateMemory(), the scanout tables and the back buffer take their device
// addresses from IODMACommand with kMapped and the default mapper, which is
// IOMapper::gSystem. With no system mapper (OpenCore's DisableIoMapper quirk,
// the usual configuration) those are host-physical addresses and are what the
// iGPU needs. With AppleVTD active they are IOVAs in AppleVTD's space, and
// the reviewer's reading of IOPCIFamily is that macOS leaves the integrated
// GPU's DMAR unit UNTRANSLATED by default -- in which case the engine would
// treat an IOVA as a physical address: its context save, HWSP writes and
// fence store would land in unrelated RAM. That reading was not confirmed by
// a second reviewer before the session ended, and nothing here can measure it.
//
// The two possible mistakes are not symmetric. Refusing wrongly costs one
// boot and a config change. Proceeding wrongly corrupts kernel memory. So the
// presence of an AppleVTD service refuses, and says what to change. The
// durable fix -- explicit host-physical addressing (kIOMemoryMapperNone,
// IODMACommand::kUnmapped), which is right in both configurations -- is left
// as the first open item in intel-handoff67.md because it touches every
// allocation and could not be reviewed in the time left.
//
// serviceMatching()/getMatchingServices() are used rather than
// IOMapper::gSystem so that this adds no symbol the earlier native builds did
// not already import.
bool IntelGtBringup::dmaAddressSpaceProven() {
    bool vtd=false;
    OSDictionary *match=IOService::serviceMatching("AppleVTD");
    if (!match) {
        fail("iGPU DMA mapper detection could not allocate a service match");
        return false;
    }
    if (OSIterator *found=IOService::getMatchingServices(match)) {
        vtd=found->getNextObject()!=nullptr;
        found->release();
    }
    match->release();
    setProperty("GTBringupSystemMapperPresent",vtd);
    if (vtd) {
        fail("AppleVTD is active: iGPU DMA address space unproven; "
             "set OpenCore Kernel/Quirks/DisableIoMapper=true (see intel-handoff67.md)");
        return false;
    }
    return true;
}

bool IntelGtBringup::allocateMemory() {
    fPool=IOBufferMemoryDescriptor::inTaskWithPhysicalMask(kernel_task,
        kIODirectionInOut|kIOMemoryPhysicallyContiguous,PoolBytes,IGGtTigerLakeClientPageMask);
    if (!fPool || fPool->prepare(kIODirectionInOut)!=kIOReturnSuccess) {
        return false;
    }
    fPrepared=true;
    // CPU completion reads must not see a stale cache line. Never use the
    // descriptor's default cached pointer while this uncached map is alive.
    fPoolMap=fPool->map(kIOMapAnywhere|kIOMapInhibitCache);
    if (!fPoolMap || fPoolMap->getLength()<PoolBytes) return false;
    fCPU=reinterpret_cast<UInt8 *>(fPoolMap->getVirtualAddress());
    if (!fCPU) return false;
    bzero(fCPU,PoolBytes);
    fDMA=IODMACommand::withSpecification(&IODMACommand::OutputHost64,IGGtTigerLakeClientAddressBits,
        PoolBytes,IODMACommand::kMapped,PoolBytes,4096);
    if (!fDMA || fDMA->setMemoryDescriptor(fPool,true)!=kIOReturnSuccess) {
        return false;
    }
    fDMABound=true;
    UInt64 offset=0; UInt32 count=1; IODMACommand::Segment64 seg={};
    if (fDMA->gen64IOVMSegments(&offset,&seg,&count)!=kIOReturnSuccess ||
        count!=1 || seg.fLength<PoolBytes || offset<PoolBytes ||
        !igGtTigerLakeClientDmaRangeOk(seg.fIOVMAddr,PoolBytes)) return false;
    IOByteCount physicalBytes=0;
    const UInt64 physical=fPool->getPhysicalSegment(0,&physicalBytes,kIOMemoryMapperNone);
    const bool identity=physical!=0 && physicalBytes>=PoolBytes && physical==seg.fIOVMAddr;
    setProperty("GTBringupDmaIdentityVerified",identity);
    if (!identity) {
        fail("iGPU DMA pool did not resolve to the same host-physical range");
        return false;
    }
    fBusAddress=seg.fIOVMAddr;
    GTLOG("owned DMA %llu bytes, bus=%llx",(unsigned long long)PoolBytes,(unsigned long long)fBusAddress);

    // Four-level private address space. The entry encoding is shared with the
    // dependency-free host-tested layer instead of being respelled here in the
    // macOS-only shell. No user-supplied GPU address exists.
    UInt64 *pml4=reinterpret_cast<UInt64 *>(fCPU+Pml4);
    UInt64 *pdp=reinterpret_cast<UInt64 *>(fCPU+Pdp);
    UInt64 *pd=reinterpret_cast<UInt64 *>(fCPU+Pd);
    UInt64 *pt=reinterpret_cast<UInt64 *>(fCPU+Pt);
    pml4[0]=igGtPpgttTableEntry(fBusAddress+Pdp);
    pdp[0]=igGtPpgttTableEntry(fBusAddress+Pd);
    pd[0]=igGtPpgttTableEntry(fBusAddress+Pt);
    if (!pml4[0] || !pdp[0] || !pd[0]) return false;
    for (UInt32 i=0; i<PoolPages; ++i) {
        pt[i]=igGtPpgttLeafEntry(fBusAddress+4096*i,fPatIndex);
        if (!pt[i]) return false;
    }
    barrier();
    return true;
}

bool IntelGtBringup::installGGTT() {
    // Gen8+ GGTT PTE window is BAR0 + 8 MiB. GGC[7:6] encodes 2/4/8 MiB.
    UInt16 ggc=fPCI->configRead16(0x50);
    UInt32 ggms=(ggc>>6)&3;
    if (ggc==0xffff || !ggms) return false;
    UInt32 bytes=(1u<<ggms)<<20;
    if ((UInt64)GttTable+bytes>fBarBytes) return false;
    fGGTTEntries=bytes/8;
    // No overwriting present/scratch mappings: reserve ONLY a wholly absent
    // range while holding the PCI provider exclusively and with no accelerator.
    UInt32 run=0, first=0;
    volatile UInt64 *pt=reinterpret_cast<volatile UInt64 *>(fMMIO+GttTable);
    for (UInt32 i=fGGTTEntries-1; i>0; --i) {
        UInt64 pte=pt[i];
        if (!(pte & 1)) ++run; else run=0;
        if (run==PoolPages) { first=i; break; }
    }
    if (!first) { fail("no unoccupied GGTT range; existing mappings preserved"); return false; }
    fGGTTBase=first*4096;
    for (UInt32 i=0; i<PoolPages; ++i) {
        UInt32 idx=first+i;
        fSavedPtes[i]=pt[idx];
        if (fSavedPtes[i] & 1) return false;
        UInt64 pte=(fBusAddress+4096*i)|1;
        GTLOG("%u GGTT[%u] <- %llx",++fTrace,idx,(unsigned long long)pte);
        pt[idx]=pte; barrier(); fPteCount=i+1;
        UInt64 back=pt[idx];
        GTLOG("%u GGTT[%u] = %llx",++fTrace,idx,(unsigned long long)back);
        if (back!=pte) return false;
    }
    // Fresh addresses on a cold engine. TGL's gen12 GGTT invalidation is
    // a no-op (intel_ggtt.c); do not emit the older GFX_FLSH_CNTL write.
    setProperty("GTBringupGGTT",fGGTTBase,32);
    return true;
}

bool IntelGtBringup::buildContext() {
    UInt32 *r=reinterpret_cast<UInt32 *>(fCPU+4096);

    // The first Gen12 XCS register-state block carries context control and ring
    // geometry. Compose it through the same dependency-free code executed by
    // the Linux/macOS host tests instead of respelling slots and masked bits in
    // this macOS-only shell.
    UInt32 firstWords=0;
    UInt32 firstVerdict=igGtLrcWriteFirstBlock(
        r,4096/sizeof(UInt32),IG_GT_ENGINE_BLT,4096u,
        (UInt64)fGGTTBase+(UInt64)Ring,0u,0u,true,&firstWords);
    setProperty("GTBringupLrcFirstVerdict",firstVerdict,32);
    setProperty("GTBringupLrcFirstWords",firstWords,32);
    if (!igGtLrcWriteSucceeded(firstVerdict)) return false;

    // The second Gen12 logical-context block contains the PPGTT root slots.
    // Compose it through the same source-backed helper exercised on Linux and
    // macOS host compilers, then publish the verdict for a hardware trace.
    const UInt64 pml4Root=fBusAddress+Pml4;
    UInt32 rootWords=0;
    UInt32 rootVerdict=igGtPpgttWriteLrcRootBlock(
        r,4096/sizeof(UInt32),IG_GT_ENGINE_BLT,
        IG_GTX_CTXDESC_LEGACY64_I915_3,&pml4Root,1u,&rootWords);
    setProperty("GTBringupPpgttContextVerdict",rootVerdict,32);
    setProperty("GTBringupPpgttContextWords",rootWords,32);
    if (!igGtPpgttRootSucceeded(rootVerdict)) return false;

    r[IG_GTPG_LRC_REQUIRED_DWORDS_I915_0x34]=igGtLrcCloseWord();

    // Linux's COPY context is two pages INCLUDING HWSP, then two WA pages
    // (intel_engine_cs.c:50,269-271,335-339; intel_lrc.c:1076-1084).
    // The CPU bound stops at Ring, the first non-context pool region;
    // installGGTT() has already mapped the contiguous prefix fPteCount names.
    static_assert((IG_GTWA_BCS0_CONTEXT_PAGES_I915_2+IG_GTWA_PAGE_COUNT_I915_2)*
                  IG_GTWA_PAGE_BYTES_I915_0x1000<=Ring,"BCS0 WA pages overlap ring");
    IGGtWaBbSlots waSlots={};
    UInt32 waWords=0;
    const UInt32 waVerdict=igGtWaBbWriteBcs0Context(
        reinterpret_cast<UInt32 *>(fCPU),Ring/sizeof(UInt32),fGGTTBase,
        fPteCount,&waSlots,&waWords);
    setProperty("GTBringupWaBbVerdict",waVerdict,32);
    setProperty("GTBringupWaBbVerdictName",igGtWaBbVerdictName(waVerdict));
    setProperty("GTBringupWaBbPage",IG_GTWA_BCS0_CONTEXT_PAGES_I915_2,32);
    setProperty("GTBringupWaBbMappedPages",fPteCount,32);
    setProperty("GTBringupWaBbIndirectWords",waWords,32);
    setProperty("GTBringupWaBbPerCtx",waSlots.perCtxValue,32);
    setProperty("GTBringupWaBbIndirectCtx",waSlots.indirectCtxValue,32);
    setProperty("GTBringupWaBbOffset",waSlots.indirectCtxOffsetValue,32);
    if (!igGtWaBbSucceeded(waVerdict)) return false;

    // The copy surface is 32 x 32 x 4 bytes, linear, entirely in owned pages.
    UInt32 *src=reinterpret_cast<UInt32 *>(fCPU+Source);
    for (UInt32 i=0; i<1024; ++i) src[i]=0xff000000u|((i*0x10203u)&0xffffffu);
    UInt32 *b=reinterpret_cast<UInt32 *>(fCPU+Batch);
    const GTBlitSurface32 source={Source,4096,128}, dest={Dest,4096,128};
    // GT-2 (t-b13634), iggt-bringup=5 only: the IRQ variant adds
    // MI_USER_INTERRUPT after the fence store. Stages 1-4 keep the
    // byte-identical fast-copy batch every earlier build composed. The boot
    // self-test is the ONE fast copy this driver issues: 32x32, pitch 128,
    // page-aligned source and destination, inside that command's documented
    // envelope, and the copy Linux itself uses on Gen12. Every runtime copy
    // goes through gtEncodeCopy32() (XY_SRC_COPY_BLT); see IntelGtBlitter.hpp.
    const bool encoded=(fStage==5)
        ? gtEncodeFastCopy32Irq(b,16,source,dest,32,32,Fence,fSequence)
        : gtEncodeFastCopy32(b,16,source,dest,32,32,Fence,fSequence);
    if (!encoded) return false;
    barrier();
    return true;
}

bool IntelGtBringup::submitCopy() {
    fOldPCICommand=fPCI->configRead16(0x04);
    if (fOldPCICommand==0xffff) return false;
    fPCIChanged=true;
    fPCI->configWrite16(0x04,fOldPCICommand|0x0006);
    UInt16 command=fPCI->configRead16(0x04);
    GTLOG("PCI COMMAND %04x -> %04x",fOldPCICommand,command);
    if ((command & 6)!=6) return false;
    fEngineChanged=true;
    const IGGtMocsIo cacheIo=mocsIo();
    const UInt32 cacheVerdict=igGtMocsApplyCommand(&cacheIo,
        fOpened && fGTWake && fRenderWake,&fMocs);
    setProperty("GTBringupMocsApplyVerdict",cacheVerdict,32);
    setProperty("GTBringupMocsApplyVerdictName",igGtMocsVerdictName(cacheVerdict));
    setProperty("GTBringupMocsCommandAttempted",fMocs.commandAttempted);
    if (!igGtMocsSucceeded(cacheVerdict)) return false;
    // Cold BCS0 only: initialise CSB pointers exactly as Linux
    // reset_csb_pointers() does for the 12-entry Gen11+ buffer.
    if (!write32(BCS+0x80,fGGTTBase) || read32(BCS+0x80)!=fGGTTBase ||
        !write32(BCS+IG_GTCSB_CONTEXT_STATUS_PTR_I915_0x3A0,igGtCsbResetPointerWord()) ||
        !write32(BCS+0x29c,0x00080008) || !wait32(BCS+0x29c,8,8,50) ||
        !write32(BCS+0x9c,0x01000000) || !wait32(BCS+0x9c,0x100,0,50)) return false;
    if (!submitBatch(fSequence)) return false;
    volatile UInt32 *src=reinterpret_cast<volatile UInt32 *>(fCPU+Source);
    volatile UInt32 *dst=reinterpret_cast<volatile UInt32 *>(fCPU+Dest);
    for (UInt32 n=0; n<1024; ++n) {
        if (src[n]!=dst[n]) { fFaulted=true; fail("GPU copy destination differs"); return false; }
    }
    fCompleted=true;
    setProperty("GTBlitterCopyCompleted",true);
    setProperty("GTBlitterCopyBytes",4096,32);
    GTLOG("GPU COPIED 4096 bytes; fence and context retirement received");
    return true;
}

bool IntelGtBringup::waitForRetirement() {
    const IGGtCsbWaitIo io={this,
        [](void *context,IGU32 offset)->IGU32 {
            return static_cast<IntelGtBringup *>(context)->read32(offset);
        },
        [](void *context,IGU32 offset,IGU32 value)->bool {
            return static_cast<IntelGtBringup *>(context)->write32(offset,value);
        },
        [](void *context) {
            static_cast<IntelGtBringup *>(context)->sleepForInterrupt(IrqContextSwitch);
        }};
    IGGtCsbWaitResult result={};
    const UInt32 verdict=igGtCsbWaitBcs0(&io,fContextId,fCsbHead,&result);
    // Includes partial progress on failure, but never the failed ACK's slot.
    fCsbHead=result.head;
    setProperty("GTBringupCsbWaitVerdict",verdict,32);
    setProperty("GTBringupCsbWaitVerdictName",igGtCsbWaitVerdictName(verdict));
    setProperty("GTBringupCsbHead",result.head,32);
    setProperty("GTBringupCsbPolls",result.polls,32);
    setProperty("GTBringupCsbConsumed",result.consumed,32);
    setProperty("GTBringupCsbPointer",result.pointerWord,32);
    setProperty("GTBringupCsbReadAction",result.readAction,32);
    setProperty("GTBringupCsbStaleRetries",result.staleRetries,32);
    setProperty("GTBringupCsbParseVerdict",result.parseVerdict,32);
    setProperty("GTBringupCsbSlot",result.slot,32);
    setProperty("GTBringupCsbLower",result.lower,32);
    setProperty("GTBringupCsbUpper",result.upper,32);
    setProperty("GTBringupCsbAckWord",result.ackWord,32);
    setProperty("GTBringupCsbAckAttempted",result.ackAttempted);
    setProperty("GTBringupCsbAckAccepted",result.ackAccepted);
    if (!igGtCsbWaitSucceeded(verdict)) return false;
    fRetired=true; fSubmissionPending=false;
    setProperty("GTBringupCsbRetired",true);
    return true;
}

bool IntelGtBringup::submitBatch(UInt32 sequence) {
    if (!fRetired || fFaulted || !fCPU || !sequence) return false;
    if (fRuntimeWindowOpen) {
        UInt64 now=0;
        clock_get_uptime(&now);
        if (now>=fRuntimeDeadline) return false;
    }
    if (fExperimentalCacheMode &&
        (read32(IG_GTEX_CACHE_REGS[0])!=IG_GTEX_CACHE_TARGET[0] ||
         !igGtExperimentalGucInReset(read32(0xc000u)))) {
        fail("experimental cache bootstrap: PAT or GuC changed before dispatch");
        return false;
    }
    const IGGtMocsIo cacheIo=mocsIo();
    const UInt32 inherited=igGtMocsValidateDispatch(&cacheIo,
        fOpened && fEngineChanged && fGTWake && fRenderWake,&fMocs);
    setProperty("GTBringupMocsDispatchVerdict",inherited,32);
    if (!igGtMocsSucceeded(inherited)) return false;
    UInt32 *r=reinterpret_cast<UInt32 *>(fCPU+4096);
    UInt32 *ring=reinterpret_cast<UInt32 *>(fCPU+Ring);

    // Context retirement above is the ownership boundary for this synchronous
    // queue: when a new request reaches here the previous batch is consumed, so
    // the logical ring is empty at the current tail. The dependency-free writer
    // preserves the live path's PPGTT selector (bit 8), prepends the BCS0 cache
    // context setup, and delegates capacity, wrap and alignment to the ring owner.
    UInt32 prefixVerdict=IG_GTM_NOT_ATTEMPTED;
    UInt32 batchVerdict=IG_GTQ_BATCH_NOT_ATTEMPTED;
    //
    // 2026-12-03: composed at ring offset 0 on EVERY submission, never at the
    // carried tail. Carrying it split the 29th packet across the ring end
    // (IntelGtDispatch.hpp, IG_GTD_SUBMIT_RING_START_POLICY_0). The ring is
    // empty here by the retirement contract above, so head and tail both
    // restart; the saved context image is told so below.
    UInt32 nextTail=IG_GTD_SUBMIT_RING_START_POLICY_0;
    UInt32 ringVerdict=igGtdWriteBcs0MocsBatchStartToRing(
        ring,4096/sizeof(UInt32),IG_GTD_SUBMIT_RING_START_POLICY_0,
        IG_GTD_SUBMIT_RING_START_POLICY_0,(UInt64)Batch,&fMocs,
        &prefixVerdict,&batchVerdict,&nextTail);
    setProperty("GTBringupMocsPrefixVerdict",prefixVerdict,32);
    setProperty("GTBringupBatchVerdict",batchVerdict,32);
    setProperty("GTBringupRingVerdict",ringVerdict,32);
    setProperty("GTBringupRingTailNext",nextTail,32);
    if (!igGtMocsSucceeded(prefixVerdict) || !igGtqBatchSucceeded(batchVerdict) ||
        !igGtrRingSucceeded(ringVerdict) ||
        !igGtdPacketContiguous(4096u,IG_GTD_SUBMIT_RING_START_POLICY_0,nextTail)) {
        fail("BCS0 private-PPGTT ring dispatch composition refused");
        return false;
    }

    if (fContextId) {
        r[IG_GTLRC_CONTEXT_CONTROL_VALUE_SLOT_I915_0x03]=igGtLrcContextControl(false);
    }
    // The context was switched out with RING_HEAD saved at the previous tail.
    // Rewind BOTH pointers in the saved image; FORCE_RESTORE in the descriptor
    // below makes the engine load them (intel_lrc.c:1544-1545, :1569).
    r[IG_GTLRC_RING_HEAD_VALUE_SLOT_I915_0x05]=IG_GTD_SUBMIT_RING_START_POLICY_0;
    r[IG_GTLRC_RING_TAIL_VALUE_SLOT_I915_0x07]=nextTail;
    fContextId=(fContextId%2046)+1;
    UInt64 desc=igGtLrcBcs0Descriptor(fGGTTBase,fContextId,
                                      IG_GTX_CTXDESC_LEGACY64_I915_3,true);
    if (!igGtxContextDescriptorValid(desc)) {
        fail("BCS0 context descriptor composition refused");
        return false;
    }
    setProperty("GTBringupContextDescriptor",desc,64);
    *reinterpret_cast<volatile UInt32 *>(fCPU+Fence)=0; // NOT the sequence
    barrier();
    if (!write32(BCS+0x518,0) || !write32(BCS+0x51c,0) ||
        !write32(BCS+0x510,igGtxDescriptorLow(desc)) ||
        !write32(BCS+0x514,igGtxDescriptorHigh(desc))) return false;
    // t-5110bd: from the EL_CTRL load on the engine may walk the pool. Stay
    // quarantined until releaseOwnedEngine() proves it idle, and keep the
    // service alive meanwhile.
    if (!igGtMocsNoteDispatch(&fMocs)) return false;
    fQuarantined=true; fSubmitted=true;
    if (!fSubmitRetained) { fSubmitRetained=true; retain(); }
    fRetired=false; fSubmissionPending=true; fRingTail=nextTail;
    setProperty("GTBringupCsbRetired",false);
    GTLOG("BCS0 submit id=%u tail=%u sequence=%08x",fContextId,fRingTail,sequence);
    if (!write32(BCS+0x550,1)) {
        fFaulted=true; fHangObserved=true;
        recoverOwnedEngine();
        fail("BCS0 doorbell failed; queue disabled; see GTResetVerdictName");
        return false;
    }
    volatile UInt32 *fence=reinterpret_cast<volatile UInt32 *>(fCPU+Fence);
    bool completed=false;
    for (UInt32 poll=0; poll<1000; ++poll) {
        barrier();
        if (*fence==sequence) { completed=true; break; }
        // GT-2 (t-b13634): armed (iggt-bringup=5 only), this sleeps until the
        // BCS0 MI_USER_INTERRUPT or 1 ms; unarmed it is exactly IOSleep(1).
        // The 1000-step bound and the per-step fence re-check are unchanged.
        sleepForInterrupt(IrqUser);
    }
    if (!completed || !waitForRetirement()) {
        fFaulted=true; fHangObserved=true;
        read32(BCS+0x64); read32(BCS+0x68); read32(BCS+0xb0);
        recoverOwnedEngine();
        fail("GPU fence/retirement failed; queue disabled; see GTResetVerdictName");
        return false;
    }
    if (fRuntimeWindowOpen) setProperty("GTExperimentalRuntimeSubmissions",++fRuntimeSubmissions,32);
    return true;
}

// Called by the host-tested reset executor only after both reset acks, the
// settling delay, and a fresh STOP_RING/prefetch-disable handshake. No old batch
// is replayed and no surface or DMA allocation is freed from this callback.
bool IntelGtBringup::reinitializeAfterReset() {
    if (!fResetAttempted || !fFaulted || !fCPU || !fPrepared || !fDMABound) return false;
    if (!igGtrResetBcsQueueImage(reinterpret_cast<UInt32 *>(fCPU+4096),1024,
                                reinterpret_cast<UInt32 *>(fCPU+Ring),1024)) return false;
    bzero(fCPU,4096); // private HWS; never the borrowed display surface
    *reinterpret_cast<volatile UInt32 *>(fCPU+Fence)=0;
    fRingTail=0; fContextId=0; fCsbHead=IG_GTCSB_ENTRIES_I915_12-1u;
    barrier();
    return true;
}

// Runtime callers hold fQueueLock; start() has not published the service yet.
// fFaulted disables every submission entry point for the rest of this service's
// lifetime. A second failure cannot repeatedly reset the hardware.
bool IntelGtBringup::recoverOwnedEngine() {
    if (fResetAttempted) return fResetQuiesced;
    fResetAttempted=true;
    const bool owned=fOpened && fEngineChanged && fPrepared && fDMABound &&
        fMMIO && fCPU && fPteCount==PoolPages && fGTWake && fRenderWake && fSubmitted;
    const bool restoreIrq=owned && fFaulted && fIrqMasksSaved;
    if (owned && fFaulted) restoreInterruptMasks();

    const IGGtBcsResetIo io={
        this,
        [](void *p,IGU32 reg)->IGU32 { return static_cast<IntelGtBringup *>(p)->read32(reg); },
        [](void *p,IGU32 reg,IGU32 value)->bool {
            return static_cast<IntelGtBringup *>(p)->write32(reg,value);
        },
        [](void *,IGU32 us) { if (us>=1000u) IOSleep(us/1000u); else IODelay(us); },
        [](void *p)->bool { return static_cast<IntelGtBringup *>(p)->reinitializeAfterReset(); },
    };
    IGGtBcsResetResult result={};
    const IGU32 verdict=igGtrRecoverBcs0(&io,owned,fFaulted,fGGTTBase,&result);
    // The reset can clear RING_IMR after restoreInterruptMasks() wrote it.
    // Keep that restore obligation for cleanup(), with the event source gone.
    if (restoreIrq) fIrqMasksSaved=true;
    fResetQuiesced=verdict==IG_GTR_RECOVERY_OK;
    if (fResetQuiesced) {
        fSubmissionPending=false;
        fRetired=false; // aborted by reset, not retired through the CSB
        fCompleted=false;
    }
    setProperty("GTResetVerdict",verdict,32);
    setProperty("GTResetVerdictName",igGtrRecoveryVerdictName(verdict));
    setProperty("GTResetPhase",result.phase,32);
    setProperty("GTResetRegister",result.offset,32);
    setProperty("GTResetRegisterValue",result.value,32);
    setProperty("GTResetDomainPasses",result.domainPasses,32);
    setProperty("GTResetPendingFwMask",result.pendingFwMask,32);
    setProperty("GTResetRequestCancelled",result.requestCancelled);
    setProperty("GTResetQueueReinitialized",result.queueReinitialized);
    setProperty("GTResetQuiesced",fResetQuiesced);
    setProperty("GTQueueFaulted",fFaulted);
    GTLOG("BCS0 recovery: %s, phase=%u, passes=%u; failed job remains failed",
          igGtrRecoveryVerdictName(verdict),result.phase,result.domainPasses);
    return fResetQuiesced;
}

IOReturn IntelGtBringup::newUserClient(task_t task, void *securityID, UInt32 type,
                                     OSDictionary *properties, IOUserClient **handler) {
    if (!handler) return kIOReturnBadArgument;
    *handler=nullptr;
    // Stage 4 exposes the inherited-scanout selector. Its backend still checks
    // the mapped plane and rectangle; stage 5 is the interrupt-only experiment.
    if (!igGtClientSurfacesTypeSupported(type) || (fStage!=3 && fStage!=4))
        return kIOReturnNotReady;
    IOLockLock(fQueueLock);
    UInt64 now=0;
    if (fRuntimeRequested) clock_get_uptime(&now);
    const bool ready=fCompleted && !fFaulted &&
        (!fRuntimeRequested || (fRuntimeWindowOpen && now<fRuntimeDeadline));
    IOLockUnlock(fQueueLock);
    if (!ready) return kIOReturnNotReady;
    IntelGtBlitUserClient *client=new IntelGtBlitUserClient;
    if (!client) return kIOReturnNoMemory;
    if (!client->initWithTask(task,securityID,type,properties)) {
        client->release(); return kIOReturnNotPermitted;
    }
    if (!client->attach(this)) { client->release(); return kIOReturnError; }
    if (!client->start(this)) { client->detach(this); client->release(); return kIOReturnError; }
    *handler=client;
    return kIOReturnSuccess;
}

IOReturn IntelGtBringup::copySurface32(const void *source, void *destination,
                                     UInt32 width, UInt32 height, UInt32 pitch,
                                     UInt32 sourceBytes, UInt32 destinationBytes) {
    // Fixed, privileged staging path only; still no raw GPU addresses or batch
    // input. Larger requests are split into row bands that each fit the same
    // two 4 KiB GPU scratch pages and are reused only after CSB retirement.
    if (!source || !destination || !width || !height || width>1024 || height>1024 ||
        !pitch || pitch>4096 || (pitch & 3)) return kIOReturnBadArgument;
    UInt64 needed=0;
    if (!igGtCopy32SurfaceBytes(width,height,pitch,&needed) ||
        needed>IGGT_COPY32_MAX_BYTES || sourceBytes<needed || destinationBytes<needed) {
        return kIOReturnBadArgument;
    }

    IOLockLock(fQueueLock);
    IOReturn result=kIOReturnNotReady;
    if (fStage==3 && fCompleted && fRetired && !fFaulted && fCPU) {
        UInt8 *staged=reinterpret_cast<UInt8 *>(IOMalloc((vm_size_t)needed));
        if (!staged) {
            result=kIOReturnNoMemory;
        } else {
            bzero(staged,(size_t)needed);
            const UInt8 *input=reinterpret_cast<const UInt8 *>(source);
            UInt32 row=0, chunks=0;
            result=kIOReturnSuccess;
            const GTBlitSurface32 src={Source,IG_GTCP_SCRATCH_BYTES_POLICY_4096,pitch};
            const GTBlitSurface32 dst={Dest,IG_GTCP_SCRATCH_BYTES_POLICY_4096,pitch};

            while (row<height) {
                IGGtCopy32Chunk chunk={};
                UInt32 planVerdict=igGtCopy32PlanChunk(
                    width,height,pitch,row,IG_GTCP_SCRATCH_BYTES_POLICY_4096,&chunk);
                setProperty("GTBringupCopyPlanVerdict",planVerdict,32);
                setProperty("GTBringupCopyChunkIndex",chunks,32);
                setProperty("GTBringupCopyChunkRows",chunk.rows,32);
                setProperty("GTBringupCopyChunkOffset",chunk.byteOffset,64);
                if (!igGtCopy32PlanSucceeded(planVerdict)) {
                    result=kIOReturnBadArgument;
                    break;
                }

                bzero(fCPU+Source,IG_GTCP_SCRATCH_BYTES_POLICY_4096);
                bzero(fCPU+Dest,IG_GTCP_SCRATCH_BYTES_POLICY_4096);
                memcpy(fCPU+Source,input+(size_t)chunk.byteOffset,(size_t)chunk.usedBytes);
                if (++fSequence==0) ++fSequence;
                if (!gtEncodeCopy32(reinterpret_cast<UInt32 *>(fCPU+Batch),16,
                                    src,dst,width,chunk.rows,Fence,fSequence)) {
                    result=kIOReturnBadArgument;
                    break;
                }
                if (!submitBatch(fSequence)) {
                    fFaulted=true;
                    result=kIOReturnIOError;
                    break;
                }

                // Each submit has fenced and retired before scratch reuse. Copy
                // into a CPU staging result first so a later failed band never
                // exposes a partially updated caller destination.
                memcpy(staged+(size_t)chunk.byteOffset,fCPU+Dest,(size_t)chunk.usedBytes);
                row+=chunk.rows;
                ++chunks;
            }

            if (result==kIOReturnSuccess && row==height) {
                memcpy(destination,staged,(size_t)needed);
                setProperty("GTBlitterCopyBytes",(UInt32)needed,32);
                setProperty("GTBlitterCopyChunks",chunks,32);
                GTLOG("GPU COPIED %u bytes in %u retired band(s)",(UInt32)needed,chunks);
            } else if (result==kIOReturnSuccess) {
                result=kIOReturnIOError;
            }
            IOFree(staged,(vm_size_t)needed);
        }
    }
    IOLockUnlock(fQueueLock);
    return result;
}

bool IntelGtBringup::restoreGGTT() {
    if (!fMMIO) return fPteCount==0;
    volatile UInt64 *pt=reinterpret_cast<volatile UInt64 *>(fMMIO+GttTable);
    while (fPteCount) {
        const UInt32 i=fPteCount-1;
        pt[fGGTTBase/4096+i]=fSavedPtes[i]; barrier();
        const UInt64 back=pt[fGGTTBase/4096+i];
        GTLOG("GGTT restore[%u]=%llx",fGGTTBase/4096+i,
              (unsigned long long)back);
        if (back!=fSavedPtes[i]) return false;
        --fPteCount;
    }
    return true;
}
void IntelGtBringup::cleanup() {
    if (igGtMocsNeedsRestore(&fMocs)) {
        fQuarantined=true; fRestoreUncertain=true;
        fail("cache defaults still owned; stopped-engine release required");
        return;
    }
    // Once a copy engine has been programmed, only the stopped/empty release
    // path can authorize restoring the global cache table and backing pages.
    // A pre-submit refusal never reaches that path with an active engine.
    if (fBootstrapTouched && (!fQuarantined || (!fEngineChanged && !fSubmitted)) &&
        !restoreExperimentalCache()) {
        if (!fSubmitRetained) { fSubmitRetained=true; retain(); }
        fQuarantined=true; fRestoreUncertain=true;
        fail("experimental cache bootstrap: restoration unconfirmed");
        return;
    }
    if (fQuarantined) return; // Never free/unmap memory hardware may reference.
    // Release index 0 (IG_GTTD_STEP_RESTORE_IRQ_MASKS): the interrupt masks
    // and event source go first, while forcewake and the BAR are still held
    // and before HWS and the CSB pointer stop naming the pool. A no-op unless
    // stage 5 armed.
    restoreInterruptMasks();
    if (fEngineChanged) {
        // Restore the mode and hardware pointers while STOP_RING is still
        // asserted. A lost restore must not be followed by freeing its backing.
        const UInt32 modeMask=8u | (fResetAttempted ? IG_GTR_PREFETCH_DISABLE_I915_BIT10 : 0u);
        const UInt32 csb=BCS+IG_GTCSB_CONTEXT_STATUS_PTR_I915_0x3A0;
        const UInt32 ptrMask=IG_GTCSB_PTR_MASK_I915_0xF |
            (IG_GTCSB_PTR_MASK_I915_0xF << IG_GTCSB_READ_PTR_SHIFT_I915_8);
        const auto restoreMasked=[this](UInt32 reg,UInt32 mask,UInt32 value,UInt32 verifyMask)->bool {
            if (!write32(reg,(mask<<16)|(value&mask))) return false;
            const UInt32 back=read32(reg);
            return back!=0xffffffffu && (back&verifyMask)==(value&verifyMask);
        };
        if (!restoreMasked(BCS+0x29c,modeMask,fOldRingMode,modeMask) ||
            !write32(BCS+0x80,fOldHws) || read32(BCS+0x80)!=fOldHws ||
            !restoreMasked(csb,0xffffu,fOldCsbPointer,ptrMask) ||
            !restoreMasked(BCS+0x9c,0x100u,fOldMiMode,0x100u)) {
            fQuarantined=true; fRestoreUncertain=true;
            fail("BCS0 register restoration unconfirmed; DMA retained");
            return;
        }
        fEngineChanged=false;
    }
    // The shadow back buffer's leaf tables hang from the same private PD
    // (pd[33..]). Drop them before anything else that needs fCPU: its pages
    // are ours, and they are freed only after the PD no longer names them.
    if (!releaseBackbuffer()) {
        fQuarantined=true;
        setProperty("GTPresentQuarantined",true);
        fail("present back buffer PD restore uncertain; DMA retained");
        return;
    }
    // The borrowed scanout leaf tables hang from the same private PD, so drop
    // them first, while fCPU still maps it. Their pages belong to the display
    // engine and are never freed here, only the driver-owned tables.
    if (!releaseScanout()) {
        fQuarantined=true;
        setProperty("GTBringupScanoutQuarantined",true);
        fail("inherited scanout PD restore uncertain; DMA retained");
        return;
    }
    // The private PPGTT root must remain CPU-visible until every persistent
    // arena leaf has either restored its exact snapshot or been quarantined.
    if (!releasePersistentSurface()) {
        fQuarantined=true;
        setProperty("GTBringupSurfaceQuarantined",true);
        fail("persistent surface PPGTT restore uncertain; DMA retained");
        return;
    }
    if (!restoreGGTT()) {
        fQuarantined=true; fRestoreUncertain=true;
        fail("GGTT restoration unconfirmed; DMA retained");
        return;
    }
    // Clear each flag BEFORE its release so a re-entrant teardown is a no-op.
    // fDMABound implies fDMA and fPrepared implies fPool: each is set only
    // after its acquire succeeds in allocateMemory() and cleared here before
    // the object is dropped.
    if (fDMABound) {
        fDMABound=false;
        fDMA->clearMemoryDescriptor();
    }
    OSSafeReleaseNULL(fDMA);
    if (fPoolMap) { fPoolMap->release(); fPoolMap=nullptr; }
    if (fPrepared) {
        fPrepared=false;
        fPool->complete(kIODirectionInOut);
    }
    OSSafeReleaseNULL(fPool);
    fCPU=nullptr;
    if (fPCIChanged) { fPCI->configWrite16(4,fOldPCICommand); fPCIChanged=false; }
    releaseWake();
    if (fBarMap) { fBarMap->release(); fBarMap=nullptr; }
    fMMIO=nullptr;
    if (fOpened) {
        fOpened=false;
        fPCI->close(this);
    }
    OSSafeReleaseNULL(fPCI);
}

bool IntelGtBringup::start(IOService *provider) {
    int stage=0;
    // No boot argument = no PCI open, no MMIO map and no hardware write.
    // Stage 5 is GT-2 (t-b13634): stage 3 plus the BCS0 interrupt.
    if (!PE_parse_boot_argn("iggt-bringup",&stage,sizeof(stage)) || stage<1 || stage>5) return false;
    if (!IOService::start(provider)) return false;
    fStage=(UInt32)stage;
    int experimentalCache=0;
    const bool experimentalRequested=PE_parse_boot_argn(
        "iggt-experimental-cache",&experimentalCache,sizeof(experimentalCache)) && experimentalCache!=0;
    if (experimentalRequested) {
        fExperimentalCacheMode=(UInt32)experimentalCache;
        setProperty("GTExperimentalCacheRequested",true);
        setProperty("GTExperimentalCacheMode",fExperimentalCacheMode,32);
    }
    // Published before anything can refuse, so a start that stays registered
    // only to report a refusal (refusedStart() below) still says which stage
    // was asked for.
    setProperty("GTBringupStage",fStage,32);
    setProperty("GTBringupStartRefused",false);
    fPCI=OSDynamicCast(IOPCIDevice,provider);
    if (!fPCI) return false;
    fPCI->retain();
    const UInt32 vendorId=fPCI->configRead16(0), deviceId=fPCI->configRead16(2);
    if (vendorId!=0x8086 || deviceId!=0x9a68) {
        fail("not the supported 8086:9a68 Tiger Lake device"); cleanup(); return false;
    }
    if (experimentalRequested && !igGtExperimentalCacheAllowed(fStage,fExperimentalCacheMode))
        return refusedStart("experimental cache bootstrap: unsupported stage or mode");
    int pixelProof=0;
    if (PE_parse_boot_argn("iggt-scanout-verify",&pixelProof,sizeof(pixelProof)) && pixelProof!=0) {
        if (pixelProof!=1 || fStage!=4 || fExperimentalCacheMode!=2)
            return refusedStart("scanout pixel proof requires experimental cache mode 2 and stage 4");
        fScanoutPixelProof=true;
        setProperty("GTScanoutPixelProofRequested",true);
    }
    int runtime=0;
    if (PE_parse_boot_argn("iggt-experimental-runtime",&runtime,sizeof(runtime)) && runtime!=0) {
        if (runtime!=1 || fStage!=3 || fExperimentalCacheMode!=2)
            return refusedStart("runtime window requires experimental cache mode 2 and stage 3");
        fRuntimeRequested=true;
        setProperty("GTExperimentalRuntimeRequested",true);
    }
    if (experimentalRequested) {
        int persistent=0;
        if (PE_parse_boot_argn("iggt-surface-install",&persistent,sizeof(persistent)) && persistent==1)
            return refusedStart("experimental cache bootstrap: persistent surfaces are outside the boot test");
    }
    IORegistryIterator *it=IORegistryIterator::iterateOver(fPCI,gIOServicePlane,kIORegistryIterateRecursively);
    if (!it) return refusedStart("provider registry iteration unavailable");
    bool accelerator=false;
    while (OSObject *entry=it->getNextObject()) {
        if (entry->metaCast("IOAccelerator") || entry->metaCast("IOGraphicsAccelerator") ||
            entry->metaCast("IOGraphicsAccelerator2")) accelerator=true;
    }
    it->release();
    if (accelerator || !fPCI->open(this)) {
        return refusedStart("accelerator/provider already owned; no hardware writes");
    }
    fOpened=true;
    IOMemoryDescriptor *bar=fPCI->getDeviceMemoryWithIndex(0);
    if (bar) fBarMap=bar->map(kIOMapAnywhere|kIOMapInhibitCache);
    if (!fBarMap) return refusedStart("BAR0 mapping failed");
    fMMIO=reinterpret_cast<volatile UInt8 *>(fBarMap->getVirtualAddress());
    fBarBytes=fBarMap->getLength();
    if (!fMMIO || fBarBytes<0x1000000 ||
        !acquireWake(0xa188,0x130044,fGTWake) || !acquireWake(0xa278,0xd84,fRenderWake)) {
        return refusedStart("BAR/forcewake acquisition failed");
    }
    setProperty("GTBringupStage",fStage,32);
    setProperty("GTBlitterCopyCompleted",false);
    setProperty("MetalSupported",false);
    observeMcr(vendorId,deviceId);
    if (fStage==1) { releaseWake(); registerService(); return true; }
    // Same five steps in the same short-circuit order as before; the first
    // one to refuse is NAMED. allocateMemory() and installGGTT() have refusals
    // that publish nothing of their own, and without this the only record of
    // a failed stage 2-5 boot was one generic line.
    const char *refusedStep=nullptr;
    if (!dmaAddressSpaceProven()) refusedStep="dmaAddressSpace";
    else if (!claimEngine()) refusedStep="claimEngine";
    else if (!allocateMemory()) refusedStep="allocateMemory";
    else if (!stagePersistentSurface()) refusedStep="stagePersistentSurface";
    else if (!installGGTT()) refusedStep="installGGTT";
    else if (!buildContext()) refusedStep="buildContext";
    if (refusedStep) {
        setProperty("GTBringupRefusedStep",refusedStep);
        GTLOG("STOP: %s refused",refusedStep);
        return refusedStart(getProperty("GTBringupError") ? nullptr : "memory/context preparation failed");
    }
    if (fStage==2) {
        cleanup();
        setProperty("GTMemorySetupCompleted",!fQuarantined && fWakeReleaseVerified);
        registerService();
        return true;
    }
    // GT-2 (t-b13634), stage 5 only: arm the BCS0 interrupt after
    // buildContext() and before the first submit, with forcewake still held.
    // A refusal has already given back whatever it acquired, and stage 5
    // then waits with the stage 3 IOSleep(1) polls.
    if (fStage==5 && !armInterrupt()) setProperty("GTIrqArmed",false);
    // Stage 4 (IntelGtScanout.cpp): borrow the inherited pipe A plane 1 scanout
    // BEFORE the first submit, so no context has walked pd[1..] yet. A refusal
    // submits nothing: tear down like stage 2 but stay registered so
    // GTScanoutState and its verdicts remain readable.
    if (fStage==4 && !mapScanout()) {
        fail("stage 4 inherited scanout refused before any submit; see GTScanoutState");
        cleanup(); registerService(); return true;
    }
    bool copied=submitCopy();
    if (!copied && !fQuarantined) {
        fFaulted=true;
        // Even a failed pre-submit cache store needs the stopped-engine proof.
        if (releaseOwnedEngine("initial copy setup")) {
            if (fExperimentalCacheMode) {
                setProperty("GTExperimentalCacheOneShotReleased",fWakeReleaseVerified);
                if (!getProperty("GTBringupError")) fail("experimental cache self-test copy failed");
            }
            if (fSubmitRetained) { fSubmitRetained=false; release(); }
            // Everything was proven idle and released. Stay registered so the
            // verdicts that explain the refusal remain readable.
            return refusedStart(nullptr);
        }
    }
    // Stage 4: one small rectangle, only after the self-test copy has fenced
    // and its CSB retirement was observed. Stages 1-3 never reach this.
    if (copied && fStage==4) {
        const bool filled=drawScanoutProbe();
        if (fExperimentalCacheMode) setProperty("GTExperimentalCacheScanoutVerifiedAtFill",filled);
        if (!filled) fail("stage 4 scanout fill refused or faulted; see GTScanoutFillVerdict");
    }
    const bool runtimeOpen=copied && fRuntimeRequested && armRuntimeWindow();
    if (copied && fRuntimeRequested && !runtimeOpen)
        fail("experimental runtime window could not be armed");
    if (fExperimentalCacheMode && !runtimeOpen) {
        // The service is not published yet. Block future user-client work
        // and use the existing stop/empty/restore walk before exporting the
        // boot milestone. Historical scanout evidence is stored separately.
        IOLockLock(fQueueLock);
        fFaulted=true;
        const bool released=releaseOwnedEngine("experimental cache self-test");
        setProperty("GTExperimentalCacheOneShotReleased",released && fWakeReleaseVerified);
        if (!released && !getProperty("GTBringupError"))
            fail("experimental cache bootstrap: one-shot release unconfirmed");
        if (!copied && !getProperty("GTBringupError")) fail("experimental cache self-test copy failed");
        if (released && fIdleSleepAssertion) {
            dropIdleSleepAssertion();
            setProperty("GTTeardownIdleSleepAssertion",false);
        }
        const bool dropRetain=released && fSubmitRetained;
        if (dropRetain) fSubmitRetained=false;
        IOLockUnlock(fQueueLock);
        if (dropRetain) release();
    }
    // Hardware-state ownership starts at cache programming or submission.
    // Hold the idle-sleep assertion and join PM so a power-down reaches the
    // same stopped-engine release boundary, including early cache failures.
    if (!runtimeOpen) armSleepGuard();
    publishIrqEvidence();
    // Keep the diagnostic service registered even after submission failure.
    // Its retained DMA cannot safely be torn down without engine retirement.
    registerService();
    return true;
}

// t-5110bd (INTEL-PM). Software facts for IntelGtTeardown.hpp. A field that
// cannot be stated truthfully takes the value that refuses.
void IntelGtBringup::teardownState(IGGtTeardownState *out) {
    if (!out) return;
    out->engineClaimed=fEngineChanged;
    out->submitted=fSubmitted;
    out->submissionPending=fSubmissionPending;
    out->retired=fRetired;
    out->hangObserved=fHangObserved;
    // A quarantine no submission explains came from a PPGTT restore that could
    // not be proven: cleanup()'s scanout/surface release, or the
    // IntelGtBringupSurface.cpp install rollback.
    out->restoreUncertain=fRestoreUncertain || (fQuarantined && !fSubmitted);
    out->forcewakeHeld=fRenderWake || fGTWake;
    out->dmaHeld=fPool!=nullptr || fDMA!=nullptr;
    out->resetQuiesced=fResetQuiesced;
}

// Caller holds fQueueLock and has latched fFaulted, so no submission starts.
// Returns true only when everything was released.
bool IntelGtBringup::releaseOwnedEngine(const char *why) {
    IGGtTeardownState state={};
    teardownState(&state);
    const IGU32 pre=igGtMocsReleasePrecheck(&fMocs,igGtTeardownPrecheck(&state));
    IGU32 idle=IG_GTTD_IDLE_NOT_ATTEMPTED;
    if (pre==IG_GTTD_PRE_STOP_AND_SAMPLE) {
        // __intel_engine_stop_cs() (intel_engine_cs.c:1626-1653), stricter as
        // IntelGtTeardown.hpp states. The one store is the RING_MI_MODE row of
        // IntelGtRegSemantics.hpp; RING_HEAD and RING_TAIL are only read.
        IGGtTeardownIdleSample sample={};
        bool stopRequested=false;
        for (IGU32 i=0; i<IG_GTTD_STOP_STEP_COUNT; ++i) {
            switch (igGtTeardownStopStep(i)) {
            case IG_GTTD_STEP_REQUEST_STOP_RING:
                stopRequested=write32(BCS+IG_GTTD_RING_MI_MODE_OFFSET_I915_0x9C,
                                      igGtTeardownStopRingWord());
                break;
            case IG_GTTD_STEP_WAIT_MODE_IDLE:
                sample.idleWaitOk=stopRequested &&
                    wait32(BCS+IG_GTTD_RING_MI_MODE_OFFSET_I915_0x9C,
                           IG_GTTD_MODE_IDLE_BIT_I915_0x200,IG_GTTD_MODE_IDLE_BIT_I915_0x200,
                           IG_GTTD_IDLE_POLLS_POLICY_100);
                break;
            case IG_GTTD_STEP_POSTING_READ_MI_MODE:
                sample.miMode=read32(BCS+IG_GTTD_RING_MI_MODE_OFFSET_I915_0x9C);
                break;
            case IG_GTTD_STEP_SAMPLE_HEAD_TAIL:
                sample.ringHead=read32(BCS+IG_GTTD_RING_HEAD_OFFSET_I915_0x34);
                sample.ringTail=read32(BCS+IG_GTTD_RING_TAIL_OFFSET_I915_0x30);
                break;
            default:
                sample.idleWaitOk=false; // an unknown step proves nothing
                break;
            }
        }
        idle=igGtTeardownIdleVerdict(&sample);
        setProperty("GTTeardownMiMode",sample.miMode,32);
        setProperty("GTTeardownRingHead",sample.ringHead,32);
        setProperty("GTTeardownRingTail",sample.ringTail,32);
    }
    setProperty("GTTeardownPreVerdict",pre,32);
    setProperty("GTTeardownPreVerdictName",igGtTeardownPreVerdictName(pre));
    setProperty("GTTeardownIdleVerdict",idle,32);
    setProperty("GTTeardownIdleVerdictName",igGtTeardownIdleVerdictName(idle));
    if (!igGtTeardownMayRelease(pre,idle)) {
        // A refused idle verdict leaves STOP_RING requested: it halts the CS
        // (intel_engine_cs.c:1636-1638); clearing it could restart the engine.
        fQuarantined=true;
        setProperty("GTTeardownState","quarantined");
        GTLOG("%s: %s, %s; BCS0, DMA and forcewake retained until reboot",
              why,igGtTeardownPreVerdictName(pre),igGtTeardownIdleVerdictName(idle));
        return false;
    }
    // Restore cache defaults while the existing stopped/empty proof, forcewake
    // and BAR are held. IRQ restore remains first in the release order.
    restoreInterruptMasks();
    const IGGtMocsIo cacheIo=mocsIo();
    const UInt32 cacheRestore=igGtMocsRestore(&cacheIo,
        fOpened && fEngineChanged && fGTWake && fRenderWake,
        idle==IG_GTTD_IDLE_PROVEN,fFaulted,&fMocs);
    setProperty("GTBringupMocsRestoreVerdict",cacheRestore,32);
    setProperty("GTBringupMocsRestoreVerdictName",igGtMocsVerdictName(cacheRestore));
    if (!igGtMocsSucceeded(cacheRestore)) {
        fQuarantined=true; fRestoreUncertain=true;
        fail("BCS0 cache restoration unconfirmed; hardware state retained");
        return false;
    }
    // cleanup() walks the igGtTeardownReleaseStep() order and re-quarantines
    // at a PPGTT restore it cannot prove.
    fQuarantined=false;
    cleanup();
    if (fQuarantined) {
        fRestoreUncertain=true;
        setProperty("GTTeardownState","release-walk-requarantined");
        GTLOG("%s: release walk re-quarantined; remaining DMA retained",why);
        return false;
    }
    fSubmitted=false; fCompleted=false; fSubmissionPending=false;
    fRetired=true; fHangObserved=false; fResetQuiesced=false;
    setProperty("GTTeardownState","released");
    GTLOG("%s: %s; BCS0 and DMA released",why,igGtTeardownPreVerdictName(pre));
    return true;
}

// Idle sleep is refused with a root-domain assertion. IOPM.h says the bit
// "does not prevent demand sleep", so demand sleep, restart and shutdown are
// met in setPowerState(0). Nothing re-acquires state after wake.
void IntelGtBringup::armSleepGuard() {
    if (!fSubmitted && !fSubmitRetained) return;
    if (!fIdleSleepAssertion) {
        IOPMrootDomain *root=getPMRootDomain();
        if (root) fIdleSleepAssertion=root->createPMAssertion(
            kIOPMDriverAssertionPreventSystemIdleSleepBit,kIOPMDriverAssertionLevelOn,
            this,"IntelGtBringup: BCS0 register or DMA state retained");
    }
    setProperty("GTTeardownIdleSleepAssertion",fIdleSleepAssertion!=0);
    IOService *provider=getProvider();
    if (fPMJoined || !provider) return;
    static IOPMPowerState states[2]={
        {kIOPMPowerStateVersion1,0,0,0,0,0,0,0,0,0,0,0},
        {kIOPMPowerStateVersion1,kIOPMPowerOn|kIOPMDeviceUsable,kIOPMPowerOn,kIOPMPowerOn,
         0,0,0,0,0,0,0,0},
    };
    PMinit();
    fPMJoined=true; // stop() owes PMstop() from here on
    provider->joinPMtree(this);
    const IOReturn registered=registerPowerDriver(this,states,2);
    fPowerRegistered=registered==kIOReturnSuccess;
    setProperty("GTTeardownPowerDriver",(UInt32)registered,32);
    // Desire the on state, so only a domain power-down (sleep, restart,
    // shutdown) calls setPowerState(0).
    if (registered==kIOReturnSuccess) changePowerStateTo(1);
}

bool IntelGtBringup::armRuntimeWindow() {
    armSleepGuard();
    if (!fPowerRegistered || !fIdleSleepAssertion) return false;
    fRuntimeLoop=IOWorkLoop::workLoop();
    fRuntimeTimer=IOTimerEventSource::timerEventSource(this,&IntelGtBringup::expireRuntimeWindow);
    if (!fRuntimeLoop || !fRuntimeTimer ||
        fRuntimeLoop->addEventSource(fRuntimeTimer)!=kIOReturnSuccess) {
        OSSafeReleaseNULL(fRuntimeTimer);
        OSSafeReleaseNULL(fRuntimeLoop);
        return false;
    }
    IOLockLock(fQueueLock);
    // A demand-sleep callback can have run since joining the power tree.
    bool armed=false;
    if (fCompleted && !fFaulted) {
        clock_interval_to_deadline(RuntimeWindowMs,1000000u,&fRuntimeDeadline);
        armed=fRuntimeTimer->wakeAtTime(fRuntimeDeadline)==kIOReturnSuccess;
        if (armed) {
            fRuntimeWindowOpen=true;
            setProperty("GTExperimentalRuntimeState","open");
            setProperty("GTExperimentalRuntimeWindowMs",RuntimeWindowMs,32);
            setProperty("GTExperimentalRuntimeSubmissions",fRuntimeSubmissions,32);
        }
    }
    IOLockUnlock(fQueueLock);
    if (!armed) removeRuntimeTimer();
    return armed;
}

void IntelGtBringup::removeRuntimeTimer() {
    // Called outside the queue lock and never by the expiry callback.
    if (fRuntimeTimer) {
        fRuntimeTimer->disable();
        fRuntimeTimer->cancelTimeout();
        fRuntimeLoop->removeEventSource(fRuntimeTimer);
        OSSafeReleaseNULL(fRuntimeTimer);
    }
    OSSafeReleaseNULL(fRuntimeLoop);
}

void IntelGtBringup::expireRuntimeWindow(OSObject *owner, IOTimerEventSource *) {
    auto *self=static_cast<IntelGtBringup *>(owner);
    IOLockLock(self->fQueueLock);
    if (self->fRuntimeWindowOpen) {
        self->fRuntimeWindowOpen=false;
        self->fFaulted=true;
        const bool released=self->releaseOwnedEngine("experimental runtime window expired") &&
            self->fWakeReleaseVerified;
        self->setProperty("GTExperimentalRuntimeReleased",released);
        self->setProperty("GTExperimentalRuntimeState",released ? "expired-released" : "expired-release-unverified");
        if (released) {
            self->dropIdleSleepAssertion();
            self->setProperty("GTTeardownIdleSleepAssertion",false);
        } else if (!self->getProperty("GTBringupError")) {
            self->fail("experimental runtime window expired without verified release");
        }
    }
    IOLockUnlock(self->fQueueLock);
}

void IntelGtBringup::dropIdleSleepAssertion() {
    if (!fIdleSleepAssertion) return;
    IOPMrootDomain *root=getPMRootDomain();
    if (root) root->releasePMAssertion(fIdleSleepAssertion);
    fIdleSleepAssertion=0;
}

IOReturn IntelGtBringup::setPowerState(unsigned long powerStateOrdinal, IOService *whatDevice) {
    (void)whatDevice;
    setProperty("GTTeardownPowerState",(UInt64)powerStateOrdinal,32);
    // On (initial or wake): nothing is re-acquired. A power-down below latches
    // the queue off for the life of the service.
    if (powerStateOrdinal) return kIOPMAckImplied;
    IOLockLock(fQueueLock);
    fFaulted=true; // refuse new work; a hang is fHangObserved, never this
    const bool runtimeWasOpen=fRuntimeWindowOpen;
    fRuntimeWindowOpen=false;
    const bool released=releaseOwnedEngine("power-down");
    if (runtimeWasOpen) {
        const bool verified=released && fWakeReleaseVerified;
        setProperty("GTExperimentalRuntimeReleased",verified);
        setProperty("GTExperimentalRuntimeState",verified ? "power-down-released" : "power-down-release-unverified");
    }
    IGGtTeardownState state={};
    teardownState(&state);
    const IGU32 sleepVerdict=igGtTeardownSleepVerdict(&state);
    IOLockUnlock(fQueueLock);
    setProperty("GTTeardownSleepVerdict",sleepVerdict,32);
    setProperty("GTTeardownSleepVerdictName",igGtTeardownSleepVerdictName(sleepVerdict));
    if (sleepVerdict==IG_GTTD_SLEEP_ALLOW) {
        dropIdleSleepAssertion();
        setProperty("GTTeardownIdleSleepAssertion",false);
    } else {
        GTLOG("power-down: %s; queue latched off, BCS0 and DMA stay quarantined",
              igGtTeardownSleepVerdictName(sleepVerdict));
    }
    return kIOPMAckImplied;
}

void IntelGtBringup::stop(IOService *provider) {
    // No power callback may run during or after the release below.
    removeRuntimeTimer();
    if (fPMJoined) { fPMJoined=false; PMstop(); }
    IOLockLock(fQueueLock);
    fFaulted=true; // refuse new work; a hang is fHangObserved, never this
    fRuntimeWindowOpen=false;
    releaseOwnedEngine("stop");
    IGGtTeardownState state={};
    teardownState(&state);
    const IGU32 sleepVerdict=igGtTeardownSleepVerdict(&state);
    // The hardware-state self-retain is dropped only once nothing is held.
    const bool dropRetain=sleepVerdict==IG_GTTD_SLEEP_ALLOW && fSubmitRetained;
    if (dropRetain) fSubmitRetained=false;
    IOLockUnlock(fQueueLock);
    setProperty("GTTeardownSleepVerdict",sleepVerdict,32);
    setProperty("GTTeardownSleepVerdictName",igGtTeardownSleepVerdictName(sleepVerdict));
    if (sleepVerdict==IG_GTTD_SLEEP_ALLOW) {
        dropIdleSleepAssertion();
        setProperty("GTTeardownIdleSleepAssertion",false);
    }
    IOService::stop(provider);
    if (dropRetain) release();
}
void IntelGtBringup::free() {
    dropIdleSleepAssertion();
    cleanup();
    // armInterrupt() keeps fIrqLock across re-arms, so it is freed here and
    // not in restoreInterruptMasks(). cleanup() has already run that step, so
    // the event source is gone and no wait can still be sleeping on the lock.
    if (fIrqLock) { IOLockFree(fIrqLock); fIrqLock=nullptr; }
    if (fQueueLock) { IOLockFree(fQueueLock); fQueueLock=nullptr; }
    IOService::free();
}
