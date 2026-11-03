//
//  kern_types.h -- minimal stand-in for kern/kern_types.h.
//
//  NOT APPLE'S HEADER. See IOKit/IOTypes.h for the full caveat.
//
//  Added for t-b13634 (GT-2). At iggt-bringup=5, IntelGtBringup.cpp sleeps
//  in IOLockSleepDeadline() until the BCS0 interrupt wakes it or the fallback
//  deadline passes. It needs an interType to pass in and the wait results to
//  tell those two cases apart.
//
//  Transcribed from xnu osfmk/kern/kern_types.h (apple-oss-distributions,
//  main), fetched for t-b13634. A kext that defines only KERNEL sees these:
//  they sit outside every KERNEL_PRIVATE and MACH_KERNEL_PRIVATE block, and
//  the file uses neither XNU_KERNEL_PRIVATE nor __BEGIN_DECLS. They are
//  typedefs and macros, so nothing here needs extern "C". The values and
//  their trailing comments are Apple's.
//
//  Return values: xnu iokit/Kernel/IOLocks.cpp returns (int) lck_mtx_sleep()
//  from IOLockSleep and (int) lck_mtx_sleep_deadline() from
//  IOLockSleepDeadline, both with LCK_SLEEP_PROMOTED_PRI, and IOLockWakeup
//  calls thread_wakeup_prim(event, oneThread, THREAD_AWAKENED). So a sleeper
//  woken by IOLockWakeup gets THREAD_AWAKENED. IOLocks.cpp does not show
//  what a sleeper gets when the deadline passes. THREAD_TIMED_OUT ("timeout
//  expired") is the matching value below, but that pairing is inferred, not
//  quoted. A caller should treat any result other than THREAD_AWAKENED as
//  not woken by the interrupt and recheck the hardware.
//
//  Apple's block comment above the wait_interrupt_t flags is not reproduced.
//  In short: THREAD_UNINT ends the wait only on an explicit wakeup or the
//  timeout; THREAD_INTERRUPTIBLE also ends it if the thread is being
//  terminated; THREAD_ABORTSAFE also ends it on a signal to the task or
//  thread_abort_safely(), and Apple requires it for any unbounded wait.
//  THREAD_WAIT_NOREPORT_* keep a wait from making the sched_call callback
//  create more threads.
//
//  NARROWER: Apple's #include lines (stdint.h, mach/mach_types.h,
//  mach/machine/vm_types.h), thread_continue_t, event_t, event64_t and
//  everything inside the KERNEL_PRIVATE and MACH_KERNEL_PRIVATE blocks are
//  not reproduced. GT-2 needs only wait_result_t and wait_interrupt_t.
//

#ifndef NVSHIM_KERN_KERN_TYPES_H
#define NVSHIM_KERN_KERN_TYPES_H

/*
 * Possible wait_result_t values.
 */
typedef int wait_result_t;
#define THREAD_WAITING          -1              /* thread is waiting */
#define THREAD_AWAKENED         0               /* normal wakeup */
#define THREAD_TIMED_OUT        1               /* timeout expired */
#define THREAD_INTERRUPTED      2               /* aborted/interrupted */
#define THREAD_RESTART          3               /* restart operation entirely */
#define THREAD_NOT_WAITING      10              /* thread didn't need to wait */

typedef int wait_interrupt_t;
#define THREAD_UNINT                    0x00000000  /* not interruptible      */
#define THREAD_INTERRUPTIBLE            0x00000001  /* may not be restartable */
#define THREAD_ABORTSAFE                0x00000002  /* abortable safely       */
#define THREAD_WAIT_NOREPORT_KERNEL     0x80000000
#define THREAD_WAIT_NOREPORT_USER       0x40000000
#define THREAD_WAIT_NOREPORT            (THREAD_WAIT_NOREPORT_KERNEL | THREAD_WAIT_NOREPORT_USER)

#endif // NVSHIM_KERN_KERN_TYPES_H
