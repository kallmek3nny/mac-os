// SPDX-License-Identifier: MIT
// One bounded observation of the inherited Tiger Lake pipe A. The Stage 4
// provider owns the PCI device. This service only maps and reads its BAR.
#include <IOKit/IOService.h>
#include <IOKit/IOMemoryDescriptor.h>
#include <IOKit/IOWorkLoop.h>
#include <IOKit/IOTimerEventSource.h>
#include <libkern/c++/OSNumber.h>
#include <kern/clock.h>
#include "PipeTiming.hpp"

namespace {
bool numberIs(IOService *service, const char *key, uint64_t expected) {
    OSObject *obj = service->copyProperty(key);
    OSNumber *value = OSDynamicCast(OSNumber, obj);
    bool matches = value && value->unsigned64BitValue() == expected;
    OSSafeReleaseNULL(obj);
    return matches;
}

bool ready(IOService *gt, IOService *pci) {
    return gt && !gt->isInactive() && gt->metaCast("IntelGtBringup") &&
        pci && !pci->isInactive() && pci->metaCast("IOPCIDevice") &&
        gt->getProvider() == pci && pci->isOpen(gt) &&
        numberIs(gt, "GTBringupStage", 4) && numberIs(gt, "GTBringupMcrVendorId", 0x8086) &&
        numberIs(gt, "GTBringupMcrDeviceId", 0x9a68) &&
        numberIs(gt, "GTScanoutWidth", 1920) && numberIs(gt, "GTScanoutHeight", 1080) &&
        numberIs(gt, "GTScanoutBytesPerRow", 7680) && gt->getProperty("GTScanoutMapped") == kOSBooleanTrue &&
        gt->getProperty("GTScanoutMappingCurrent") == kOSBooleanTrue &&
        gt->getProperty("GTRcsFullMetalMultiClient") == kOSBooleanTrue &&
        gt->getProperty("GTExperimentalRuntimePersistent") == kOSBooleanTrue && !gt->getProperty("GTBringupError");
}

struct Reader {
    const volatile UInt8 *base;
    UInt64 length;
    bool read(unsigned offset, unsigned &word) const {
        if (!base || (offset & 3u) || (UInt64)offset + sizeof(UInt32) > length) return false;
        word = *reinterpret_cast<const volatile UInt32 *>(base + offset);
        return word != 0xffffffffu;
    }
    uint64_t now() const {
        uint64_t ticks = 0, ns = 0;
        clock_get_uptime(&ticks);
        absolutetime_to_nanoseconds(ticks, &ns);
        return ns;
    }
};
}

class IntelGtPipeTiming final : public IOService {
    OSDeclareDefaultStructors(IntelGtPipeTiming)
public:
    bool start(IOService *provider) override;
    void stop(IOService *provider) override;
private:
    IOWorkLoop *loop = nullptr;
    IOTimerEventSource *timer = nullptr;
    IOMemoryMap *mapping = nullptr;
    IOService *pci = nullptr;
    PipeTiming::Observation observation = {};
    bool attached = false;
    void detach();
    static IOReturn cancel(OSObject *target, void *, void *, void *, void *) {
        auto *self = static_cast<IntelGtPipeTiming *>(target);
        self->attached = false;
        self->timer->disable();
        self->timer->cancelTimeout();
        return kIOReturnSuccess;
    }
    void finish(const char *state);
    void sample();
    static void tick(OSObject *owner, IOTimerEventSource *) {
        static_cast<IntelGtPipeTiming *>(owner)->sample();
    }
};

OSDefineMetaClassAndStructors(IntelGtPipeTiming, IOService)

bool IntelGtPipeTiming::start(IOService *provider) {
    IOService *parent = provider ? provider->getProvider() : nullptr;
    if (!ready(provider, parent) || !IOService::start(provider)) return false;
    pci = parent;
    pci->retain();
    loop = IOWorkLoop::workLoop();
    timer = IOTimerEventSource::timerEventSource(this, tick);
    if (loop && timer) attached = loop->addEventSource(timer) == kIOReturnSuccess;
    setProperty("PipeTimingState", "pending");
    if (!attached || timer->setTimeoutMS(PipeTiming::intervalMs) != kIOReturnSuccess) {
        detach();
        IOService::stop(provider);
        return false;
    }
    registerService();
    return true;
}

void IntelGtPipeTiming::detach() {
    if (attached) {
        // Cancel in the timer's own serialization domain before detaching it.
        loop->runAction(cancel, this);
        loop->removeEventSource(timer);
    }
    OSSafeReleaseNULL(timer);
    OSSafeReleaseNULL(loop);
    OSSafeReleaseNULL(mapping);
    OSSafeReleaseNULL(pci);
}

void IntelGtPipeTiming::stop(IOService *provider) {
    detach();
    IOService::stop(provider);
}

void IntelGtPipeTiming::finish(const char *state) {
    OSSafeReleaseNULL(mapping);
    setProperty("PipeTimingSamples", observation.samples, 32);
    setProperty("PipeTimingState", state);
}

void IntelGtPipeTiming::sample() {
    if (!attached || isInactive() || !ready(getProvider(), pci)) return finish("provider-changed");
    if (!mapping) mapping = pci->mapDeviceMemoryWithIndex(0, kIOMapAnywhere | kIOMapInhibitCache | kIOMapReadOnly);
    if (!mapping || mapping->getLength() < 0x1000000ull) return finish("bar-unavailable");
    Reader reader = {reinterpret_cast<const volatile UInt8 *>(mapping->getVirtualAddress()), mapping->getLength()};
    PipeTiming::Sample value = {};
    if (!PipeTiming::capture(reader, value)) return finish("invalid-pipe");
    if (!observation.append(value)) return finish("discontinuity");
    if (observation.samples <= PipeTiming::intervals) {
        if (timer->setTimeoutMS(PipeTiming::intervalMs) != kIOReturnSuccess) finish("timer-error");
        return;
    }
    IgModeTiming mode = {};
    IgTimingClock clock = {};
    if (igTimingDecode(&value.timing, &mode) != IG_TIMING_DECODED) return finish("invalid-mode");
    const auto verdict = igTimingClockDecode(&value.clock, &clock);
    setProperty("PipeTimingHTotal", mode.htotal, 32);
    setProperty("PipeTimingVTotal", mode.vtotal, 32);
    setProperty("PipeTimingClockVerdict", verdict, 32);
    if (verdict == IG_TIMING_CLOCK_DECODED) {
        setProperty("PipeTimingPixelKHz", clock.pixelClockKHz, 32);
        const unsigned refresh = igTimingRefresh16_16(&mode, clock.pixelClockKHz);
        if (refresh) setProperty("PipeTimingModeHz16_16", refresh, 32);
    }
    setProperty("PipeTimingElapsedNS", value.ns - observation.first.ns, 64);
    setProperty("PipeTimingFirstFrame", observation.first.count, 32);
    setProperty("PipeTimingLastFrame", value.count, 32);
    setProperty("PipeTimingFirstLine", observation.first.line, 32);
    setProperty("PipeTimingLastLine", value.line, 32);
    const auto rate = observation.counterMilliHz();
    if (rate) setProperty("PipeTimingCounterMilliHz", rate, 32);
    finish(rate ? "sampled" : "counter-stalled");
}
