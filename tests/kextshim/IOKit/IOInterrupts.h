//
//  IOInterrupts.h -- minimal stand-in for IOKit/IOInterrupts.h.
//
//  NOT APPLE'S HEADER. See IOTypes.h for the full caveat.
//
//  Added with IOService::getInterruptType(), whose interruptType
//  out-parameter receives one of the two values below. Transcribed from
//  xnu main, iokit/IOKit/IOInterrupts.h:
//
//      #define kIOInterruptTypeEdge  (0)
//      #define kIOInterruptTypeLevel (1)
//
//  Both are object-like macros, as in Apple's header, not enum values, so
//  #if/#ifdef tests on them behave the same as on macOS. Apple's include
//  guard is _IOKIT_IOINTERRUPTS_H; this shim uses the NVSHIM_ prefix that
//  the shim's IOService.h uses.
//
//  NARROWER: Apple's __cplusplus block (the forward declarations
//  `class OSData;` and `class IOInterruptController;` and whatever follows
//  them) is not reproduced. Only the two interrupt-type constants are
//  declared.
//

#ifndef NVSHIM_IOKIT_IOINTERRUPTS_H
#define NVSHIM_IOKIT_IOINTERRUPTS_H

#define kIOInterruptTypeEdge  (0)
#define kIOInterruptTypeLevel (1)

#endif // NVSHIM_IOKIT_IOINTERRUPTS_H
