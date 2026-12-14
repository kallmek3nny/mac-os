// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include "IntelDisplay.hpp"
#include "IntelFramebuffer.hpp"

#define OSDeclareDefaultStructors(t)
#define OSDefineMetaClassAndStructors(t, base)
#define OSDynamicCast(t, o) dynamic_cast<t *>(o)
#define OSSafeReleaseNULL(o) do { delete (o); (o) = nullptr; } while (0)
using UInt8 = uint8_t;
using UInt32 = uint32_t;
using UInt64 = uint64_t;
using IOSelect = unsigned;
using IOReturn = int;
enum { kIOReturnSuccess, kIOReturnBadArgument, kIOReturnNotReady, kIOReturnUnsupported,
       kIOReturnExclusiveAccess, kIOFBVBLInterruptType };
enum { kDisabledInterruptState, kEnabledInterruptState };
enum { kIOPCIConfigVendorID = 0, kIOPCIConfigDeviceID = 2,
       kIOMapReadOnly = 1, kIOMapInhibitCache = 2, kIOMapAnywhere = 4 };
static int trial = 1, stage = 4, registrations, maps;
static bool failSchedule, failAttach, decline;
static uint64_t ns = 1000000;
static std::vector<unsigned> bar(0x1000000 / 4, 0xffffffffu);
static bool PE_parse_boot_argn(const char *key, int *value, size_t size) {
    assert(size == sizeof(int));
    *value = !strcmp(key, "iggt-panel-trial") ? trial : !strcmp(key, "iggt-bringup") ? stage : 0;
    return *value != 0;
}
static void clock_get_uptime(uint64_t *out) { *out = ns; }
static void absolutetime_to_nanoseconds(uint64_t ticks, uint64_t *out) { *out = ticks; }
struct OSObject { virtual ~OSObject() = default; };
using IOFBInterruptProc = void (*)(OSObject *, void *);
struct IOService : OSObject {
    bool inactive = false;
    unsigned power = 1;
    bool isInactive() const { return inactive; }
    unsigned getPowerState() const { return power; }
};
struct IOMemoryMap {
    IOMemoryMap() { ++maps; }
    ~IOMemoryMap() { --maps; }
    size_t getLength() const { return bar.size()*4; }
    uintptr_t getVirtualAddress() const { return reinterpret_cast<uintptr_t>(bar.data()); }
};
struct IOPCIDevice : IOService {
    unsigned device = 0x9a68;
    unsigned configRead16(unsigned reg) { return reg == kIOPCIConfigVendorID ? 0x8086 : device; }
    IOMemoryMap *mapDeviceMemoryWithIndex(unsigned i, unsigned flags) {
        assert(!i && flags == 7 && !maps);
        return new IOMemoryMap;
    }
};
struct IntelFbPresentProbe : IOService {
    IOService *provider = nullptr;
    IOService *getProvider() const { return provider; }
    std::map<std::string,uint64_t> numbers;
    std::string state;
    void setProperty(const char *key, uint64_t n, int) { numbers[key] = n; }
    void setProperty(const char *key, const char *s) { assert(!strcmp(key,"IGGTPanelVBLState")); state = s; }
    virtual bool start(IOService *p) { ++registrations; provider = p; return !decline; }
    virtual void stop(IOService *) { provider = nullptr; }
    virtual void free() {}
    virtual int registerForInterruptType(IOSelect,IOFBInterruptProc,OSObject *,void *,void **) = 0;
    virtual int unregisterInterrupt(void *) = 0;
    virtual int setInterruptState(void *,UInt32) = 0;
};
struct IOTimerEventSource {
    using Action = void (*)(OSObject *, IOTimerEventSource *);
    OSObject *owner;
    Action action;
    bool enabled = true;
    static inline IOTimerEventSource *pending;
    static inline unsigned delay;
    static IOTimerEventSource *timerEventSource(OSObject *owner, Action fn) {
        return new IOTimerEventSource{owner,fn};
    }
    void disable() { enabled = false; }
    void enable() { enabled = true; }
    void cancelTimeout() { assert(!enabled); pending = nullptr; }
    int setTimeoutUS(unsigned us) {
        assert(enabled && us && us < 8000 && !pending);
        if (failSchedule) return kIOReturnNotReady;
        delay = us;
        pending = this;
        return 0;
    }
    static void fire(unsigned frame, unsigned line, unsigned elapsedUS=6937) {
        auto *t = pending;
        assert(t && t->enabled);
        ns += elapsedUS*1000ull;
        pending = nullptr;
        bar[0x70040/4] = frame;
        bar[0x70000/4] = line;
        t->action(t->owner,t);
    }
};
struct IOWorkLoop {
    static IOWorkLoop *workLoop() { return new IOWorkLoop; }
    int addEventSource(IOTimerEventSource *) { return failAttach; }
    void removeEventSource(IOTimerEventSource *t) { assert(!t->enabled && !t->pending); }
    int runAction(int (*fn)(OSObject *,void *,void *,void *,void *), OSObject *owner, void *arg) {
        return fn(owner,arg,nullptr,nullptr,nullptr);
    }
};
#include "IntelGtPanel.cpp"

static unsigned events;
static void callback(OSObject *target, void *ref) {
    assert(target && ref == &events);
    ++events;
}

int main() {
    unsigned offset, value;
    while (std::scanf("%u %u", &offset, &value)==2) bar.at(offset/4)=value;
    IOPCIDevice pci;
    auto reject = [&] {
        IntelGtPanel fb;
        assert(!fb.start(&pci) && !maps && !IOTimerEventSource::pending);
        fb.free();
    };
    reject(); // compressed Linux plane
    bar[0x70180/4]=0x84000008; bar[0x70188/4]=120; bar[0x7019c/4]=0;
    trial=0; reject(); trial=1;
    stage=1; reject(); stage=4;
    pci.device=0x9a60; reject(); pci.device=0x9a68;
    failAttach=true; reject(); failAttach=false;
    assert(!registrations);
    decline=true; reject(); decline=false;
    IntelGtPanel panel;
    assert(panel.start(&pci) && registrations==2 && maps==1);
    void *token=nullptr, *other=nullptr;
    auto install = [&](void **ref) {
        return panel.registerForInterruptType(kIOFBVBLInterruptType,callback,&panel,&events,ref);
    };
    assert(panel.registerForInterruptType(0,callback,&panel,&events,&token)==kIOReturnUnsupported);
    failSchedule=true; assert(install(&token)==kIOReturnNotReady && !token); failSchedule=false;
    assert(!install(&token) && token && install(&other)==kIOReturnExclusiveAccess && !other);
    using Timer = IOTimerEventSource;
    Timer::fire(37,711);
    assert(!events && Timer::delay>2100 && Timer::delay<2300);
    Timer::fire(37,1075,2140); assert(!events && Timer::delay<120);
    Timer::fire(38,1090,100); assert(events==1 && panel.state=="pipe-a-polled");
    Timer::fire(41,1090,20812); assert(events==2);
    assert(panel.setInterruptState(token,2)==kIOReturnBadArgument);
    assert(!panel.setInterruptState(token,0) && !Timer::pending);
    assert(panel.numbers["IGGTPanelMissed"]==2 && panel.numbers["IGGTPanelDelivered"]==2);
    assert(!panel.setInterruptState(token,1));
    Timer::fire(0xfffffffeu,0); Timer::fire(0xffffffffu,0); Timer::fire(0,0);
    assert(events==3);
    pci.power=0;
    for (unsigned i=0;i<8;++i) Timer::fire(1+i,0);
    assert(events==3 && !Timer::pending && panel.state=="pipe-unavailable");
    pci.power=1;
    assert(!panel.unregisterInterrupt(token) && !install(&other) && token!=other);
    assert(panel.unregisterInterrupt(token)==kIOReturnBadArgument);
    Timer::fire(50,0);
    for (unsigned i=0;i<10;++i) Timer::fire(50,0);
    assert(!Timer::pending && events==3);
    assert(!panel.setInterruptState(other,1));
    Timer::fire(60,0); Timer::fire(61,1088);
    assert(events==4);
    panel.stop(&pci);
    assert(!maps && !Timer::pending && panel.state=="stopped");
    assert(panel.setInterruptState(other,1)==kIOReturnNotReady);
    panel.free();
    puts("PASS panel trial gating, scanline phase, missed frames, wrap, power loss, stalled counter, restart and stop");
}
