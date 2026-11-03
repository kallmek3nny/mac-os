//
//  IOLocks.h -- minimal stand-in for IOKit/IOLocks.h.
//
//  NOT APPLE'S HEADER. See IOTypes.h for the full caveat.
//
//  Added for t-fccff1. IntelGtBringup.hpp includes this header by name, so
//  every source that reaches it (IntelGtBringup, IntelGtBringupSurface,
//  IntelGtFill and IntelGtPersistentSurfaces among them) stopped at a fatal
//  file-not-found before clang read any driver code.
//
//  Transcribed from xnu iokit/IOKit/IOLocks.h (apple-oss-distributions, main),
//  in the branch without XNU_KERNEL_PRIVATE, which is the one a kext compiles:
//
//      typedef struct _IOLock  IOLock;
//      IOLock * IOLockAlloc( void );
//      void    IOLockFree( IOLock * lock);
//      void    IOLockLock( IOLock * lock);
//      void    IOLockUnlock( IOLock * lock);
//
//  Apple wraps these in extern "C". Inside xnu, IOLockLock and IOLockUnlock
//  are macros over lck_mtx_lock and lck_mtx_unlock. A kext never sees that
//  branch, so the shim declares them as functions, the way a kext's compiler
//  sees them.
//
//  IOLock stays an incomplete struct. Code that dereferences it or takes
//  sizeof(IOLock) fails here, as it does under Apple clang.
//
//  NARROWER: IOLockTryLock, IORecursiveLock* and IOSimpleLock* are not
//  declared. phase0-kext uses only the four functions above, plus the three
//  sleep/wakeup calls below for stage 5.
//
//  Added for t-b13634 (GT-2). At iggt-bringup=5, IntelGtBringup.cpp sleeps
//  on an IOLock until the BCS0 interrupt wakes it, with a deadline as the
//  timeout fallback. Transcribed from the same xnu header. All three sit
//  after the IOLockUnlock block and before #ifdef XNU_KERNEL_PRIVATE, so a
//  kext sees them:
//
//      int     IOLockSleep( IOLock * lock, void *event, UInt32 interType)
//          __DARWIN14_ALIAS(IOLockSleep);
//      int     IOLockSleepDeadline( IOLock * lock, void *event,
//          AbsoluteTime deadline, UInt32 interType)
//          __DARWIN14_ALIAS(IOLockSleepDeadline);
//      void    IOLockWakeup(IOLock * lock, void *event, bool oneThread)
//          __DARWIN14_ALIAS(IOLockWakeup);
//
//  Only IOLockSleep has a doc block: "@param event The event to sleep on.
//  Must be non-NULL." and "@result The wait-result value indicating how
//  the thread was awakened." IOLockSleepDeadline and IOLockWakeup have
//  none, so nothing here says what IOLockSleepDeadline returns on timeout.
//
//  The shim drops __DARWIN14_ALIAS, which it does not define. The macro
//  only renames the linked symbol. AbsoluteTime and UInt32 come from
//  IOTypes.h, already included here. Apple's IOLocks.h does not say where
//  AbsoluteTime comes from, and it does not define the THREAD_* interType
//  values, so the shim does not declare them here either.
//

#ifndef NVSHIM_IOKIT_IOLOCKS_H
#define NVSHIM_IOKIT_IOLOCKS_H

#include <IOKit/IOTypes.h>

typedef struct _IOLock IOLock;

extern "C" IOLock *IOLockAlloc(void);
extern "C" void    IOLockFree(IOLock *lock);
extern "C" void    IOLockLock(IOLock *lock);
extern "C" void    IOLockUnlock(IOLock *lock);

extern "C" int     IOLockSleep(IOLock *lock, void *event, UInt32 interType);
extern "C" int     IOLockSleepDeadline(IOLock *lock, void *event,
                                       AbsoluteTime deadline,
                                       UInt32 interType);
extern "C" void    IOLockWakeup(IOLock *lock, void *event, bool oneThread);

#endif // NVSHIM_IOKIT_IOLOCKS_H
