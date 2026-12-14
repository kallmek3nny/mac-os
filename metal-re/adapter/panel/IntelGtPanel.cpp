// SPDX-License-Identifier: MIT
// Independent AuxKC candidate for the inherited 9a68 panel. No modeset,
// interrupt register programming or second framebuffer on the PCI provider.
#include "IntelFbPresentProbe.hpp"
#include <IOKit/IOWorkLoop.h>
#include <IOKit/IOTimerEventSource.h>
#include <kern/clock.h>
#include <pexpert/pexpert.h>
#include "PanelVBL.hpp"

namespace {
struct Reader {
    const volatile UInt8 *base;
    UInt64 length;
    bool read(unsigned offset, unsigned &out) const {
        if (!base || (offset & 3u) || (UInt64)offset + 4u > length) return false;
        out = *reinterpret_cast<const volatile UInt32 *>(base + offset);
        return out != 0xffffffffu;
    }
    uint64_t now() const {
        uint64_t ticks = 0, ns = 0;
        clock_get_uptime(&ticks);
        absolutetime_to_nanoseconds(ticks, &ns);
        return ns;
    }
};

bool supported(const Reader &reader) {
    PipeTiming::Sample sample = {};
    IgInheritedTiming timing = {};
    unsigned status = 0, ctl = 0, size = 0, stride = 0, surface = 0;
    return PipeTiming::capture(reader, sample) && reader.read(PipeTiming::conf, status) &&
        igTimingForPlane(sample.timing, sample.clock, status, PanelVBL::width, PanelVBL::height, timing) &&
        timing.refresh16_16 == PanelVBL::refresh && timing.pixelClockKHz == PanelVBL::pixelKHz &&
        timing.mode.htotal == PanelVBL::pixels && timing.mode.vtotal == PanelVBL::total &&
        reader.read(igPlaneReg(0, 0, IG_PLANE_CTL), ctl) && ctl == 0x84000008u &&
        reader.read(igPlaneReg(0, 0, IG_PLANE_SIZE), size) && size == 0x0437077fu &&
        reader.read(igPlaneReg(0, 0, IG_PLANE_STRIDE), stride) && stride == 120u &&
        reader.read(igPlaneReg(0, 0, IG_PLANE_SURF), surface) && surface == 0;
}
}

class IntelGtPanel final : public IntelFbPresentProbe {
    OSDeclareDefaultStructors(IntelGtPanel)
public:
    bool start(IOService *provider) override;
    void stop(IOService *provider) override;
    void free() override;
    IOReturn registerForInterruptType(IOSelect, IOFBInterruptProc, OSObject *, void *, void **) override;
    using IntelFbPresentProbe::unregisterInterrupt;
    IOReturn unregisterInterrupt(void *) override;
    IOReturn setInterruptState(void *, UInt32) override;
private:
    struct Registration { IOFBInterruptProc proc; OSObject *target; void *ref; } callback = {};
    enum Action { Install, Enable, Disable, Remove, Stop };
    struct Request { Action action; Registration handler; void *token; };
    IOWorkLoop *loop = nullptr;
    IOTimerEventSource *timer = nullptr;
    IOMemoryMap *mapping = nullptr;
    Reader reader = {};
    PanelVBL::Tracker tracker = {};
    uintptr_t serial = 0;
    bool attached = false, active = false, stopping = false;
    static IOReturn change(OSObject *, void *, void *, void *, void *);
    static void tick(OSObject *, IOTimerEventSource *);
    void report(const char *state);
    void detachTimer();
};

OSDefineMetaClassAndStructors(IntelGtPanel, IntelFbPresentProbe)

bool IntelGtPanel::start(IOService *provider) {
    int trial = 0, stage = 0;
    auto *pci = OSDynamicCast(IOPCIDevice, provider);
    if (!PE_parse_boot_argn("iggt-panel-trial", &trial, sizeof(trial)) || trial != 1 ||
        !PE_parse_boot_argn("iggt-bringup", &stage, sizeof(stage)) || stage != 4 ||
        !pci || pci->isInactive() || pci->configRead16(kIOPCIConfigVendorID) != 0x8086 ||
        pci->configRead16(kIOPCIConfigDeviceID) != 0x9a68) return false;
    mapping = pci->mapDeviceMemoryWithIndex(0, kIOMapReadOnly | kIOMapInhibitCache | kIOMapAnywhere);
    if (!mapping) return false;
    reader = {reinterpret_cast<const volatile UInt8 *>(mapping->getVirtualAddress()), mapping->getLength()};
    if (reader.length < 0x1000000ull || !supported(reader)) { detachTimer(); return false; }
    loop = IOWorkLoop::workLoop();
    timer = IOTimerEventSource::timerEventSource(this, tick);
    attached = loop && timer && loop->addEventSource(timer) == kIOReturnSuccess;
    if (!attached) { detachTimer(); return false; }
    setProperty("IGGTPanelABI", 1u, 32);
    report("ready");
    if (IntelFbPresentProbe::start(provider)) return true;
    detachTimer();
    return false;
}

void IntelGtPanel::report(const char *state) {
    setProperty("IGGTPanelDelivered", tracker.delivered, 64);
    setProperty("IGGTPanelMissed", tracker.missed, 64);
    setProperty("IGGTPanelVBLState", state);
}

void IntelGtPanel::tick(OSObject *owner, IOTimerEventSource *) {
    auto *self = static_cast<IntelGtPanel *>(owner);
    if (!self->active || self->stopping) return;
    auto *pci = self->getProvider();
    PanelVBL::Edge edge = {};
    bool notify = false;
    const bool powered = !self->isInactive() && pci && !pci->isInactive() && pci->getPowerState();
    const bool valid = powered && PanelVBL::observe(self->reader, edge);
    unsigned delay = self->tracker.advance(valid ? &edge : nullptr, notify);
    if (!delay || self->timer->setTimeoutUS(delay) != kIOReturnSuccess) {
        self->active = false;
        self->report(delay ? "timer-error" : "pipe-unavailable");
        return;
    }
    if (!notify) return;
    if (self->tracker.delivered == 1 || !(self->tracker.delivered % 144u)) self->report("pipe-a-polled");
    const auto handler = self->callback;
    handler.proc(handler.target, handler.ref);
}

IOReturn IntelGtPanel::change(OSObject *owner, void *arg, void *, void *, void *) {
    auto *self = static_cast<IntelGtPanel *>(owner);
    auto &request = *static_cast<Request *>(arg);
    if (self->stopping) return kIOReturnNotReady;
    if (request.action == Install) {
        if (self->callback.proc) return kIOReturnExclusiveAccess;
        if (!++self->serial) ++self->serial;
        request.token = reinterpret_cast<void *>(self->serial);
        self->callback = request.handler;
    } else if (request.action != Stop && (!self->callback.proc ||
        request.token != reinterpret_cast<void *>(self->serial))) return kIOReturnBadArgument;
    if (request.action == Enable || request.action == Install) {
        if (self->active) return kIOReturnSuccess;
        self->tracker.reset();
        self->timer->enable();
        IOReturn result = self->timer->setTimeoutUS(1000);
        self->active = result == kIOReturnSuccess;
        if (!self->active && request.action == Install) self->callback = {};
        self->report(self->active ? "awaiting-counter" : "timer-error");
        return result;
    }
    self->active = false;
    self->timer->disable();
    self->timer->cancelTimeout();
    if (request.action != Disable) self->callback = {};
    self->stopping = request.action == Stop;
    self->report(self->stopping ? "stopped" : "disabled");
    return kIOReturnSuccess;
}

IOReturn IntelGtPanel::registerForInterruptType(IOSelect type, IOFBInterruptProc proc,
                                                OSObject *target, void *ref, void **token) {
    if (type != kIOFBVBLInterruptType) return kIOReturnUnsupported;
    if (!proc || !target || !token) return kIOReturnBadArgument;
    *token = nullptr;
    if (!attached) return kIOReturnNotReady;
    Request request = {Install, {proc, target, ref}, nullptr};
    IOReturn result = loop->runAction(change, this, &request);
    if (result == kIOReturnSuccess) *token = request.token;
    return result;
}

IOReturn IntelGtPanel::unregisterInterrupt(void *token) {
    Request request = {Remove, {}, token};
    return attached ? loop->runAction(change, this, &request) : kIOReturnNotReady;
}

IOReturn IntelGtPanel::setInterruptState(void *token, UInt32 state) {
    if (state != kEnabledInterruptState && state != kDisabledInterruptState) return kIOReturnBadArgument;
    Request request = {state == kEnabledInterruptState ? Enable : Disable, {}, token};
    return attached ? loop->runAction(change, this, &request) : kIOReturnNotReady;
}

void IntelGtPanel::detachTimer() {
    if (attached) {
        Request request = {Stop, {}, nullptr};
        loop->runAction(change, this, &request);
        loop->removeEventSource(timer);
        attached = false;
    }
    OSSafeReleaseNULL(timer);
    OSSafeReleaseNULL(loop);
    reader = {};
    OSSafeReleaseNULL(mapping);
}

void IntelGtPanel::stop(IOService *provider) {
    detachTimer();
    IntelFbPresentProbe::stop(provider);
}

void IntelGtPanel::free() {
    detachTimer();
    IntelFbPresentProbe::free();
}
