// SPDX-License-Identifier: MIT
// Minimal declarations for the XNU IOTimerEventSource KPI used by IntelGtBringup.
#ifndef NVSHIM_KIT_IOTIMER_EVENT_SOURCE_H
#define NVSHIM_KIT_IOTIMER_EVENT_SOURCE_H

#include <IOKit/IOEventSource.h>

class IOTimerEventSource : public IOEventSource {
public:
    typedef void (*Action)(OSObject *owner, IOTimerEventSource *sender);
    static IOTimerEventSource *timerEventSource(OSObject *owner, Action action = nullptr);
    virtual IOReturn wakeAtTime(UInt64 deadline);
    virtual void cancelTimeout();
};

#endif
