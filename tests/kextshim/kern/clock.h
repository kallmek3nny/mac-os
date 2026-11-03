//
//  clock.h -- minimal stand-in for kern/clock.h.
//
//  NOT APPLE'S HEADER. See IOKit/IOTypes.h for the full caveat.
//
//  Added for t-b13634 (GT-2). At iggt-bringup=5, IntelGtBringup.cpp turns its
//  fallback timeout into an absolute deadline for IOLockSleepDeadline().
//  Apple's IOEventSource.h includes this header, so a driver that includes
//  any event-source header gets these names through it, as on macOS.
//
//  Transcribed from xnu osfmk/kern/clock.h (apple-oss-distributions, main),
//  fetched for t-b13634. A kext sees these inside __BEGIN_DECLS, outside
//  every XNU_KERNEL_PRIVATE, MACH_KERNEL_PRIVATE, KERNEL_PRIVATE and __LP64__
//  block, with no availability or deprecation annotations:
//
//      extern void clock_get_uptime(
//          uint64_t *result);
//      extern void clock_interval_to_deadline(
//          uint32_t interval,
//          uint32_t scale_factor,
//          uint64_t *result);
//      extern void nanoseconds_to_absolutetime(
//          uint64_t nanoseconds,
//          uint64_t *result);
//
//  __BEGIN_DECLS is extern "C" under C++, so each declaration here carries
//  extern "C", as IOLocks.h's do. Apple's uint32_t and uint64_t are written
//  UInt32 and UInt64 (same widths) because the shim has no <stdint.h>, as in
//  IOService.h. That is also why this file includes IOKit/IOTypes.h, which
//  Apple's does not. AbsoluteTime is UInt64 in both IOTypes.h and xnu's
//  libkern/OSTypes.h, so &deadline passes as the result pointer unchanged.
//
//  NARROWER: Apple's #include lines (stdint.h, mach/mach_types.h,
//  mach/clock_types.h, mach/message.h, mach/mach_time.h, mach/boolean.h,
//  kern/kern_types.h, sys/cdefs.h) and every other clock_* and
//  *_to_absolutetime function are not reproduced. GT-2 needs only these
//  three.
//

#ifndef NVSHIM_KERN_CLOCK_H
#define NVSHIM_KERN_CLOCK_H

#include <IOKit/IOTypes.h>

extern "C" void clock_get_uptime(UInt64 *result);

extern "C" void clock_interval_to_deadline(UInt32 interval,
                                           UInt32 scale_factor,
                                           UInt64 *result);

extern "C" void nanoseconds_to_absolutetime(UInt64 nanoseconds,
                                            UInt64 *result);

#endif // NVSHIM_KERN_CLOCK_H
