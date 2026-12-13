// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

#define OSDeclareDefaultStructors(t)
#define OSDefineMetaClassAndStructors(t, base)
#define OSDynamicCast(t, o) dynamic_cast<t *>(o)
#define OSSafeReleaseNULL(o) do { if (o) (o)->release(); (o) = nullptr; } while (0)
using UInt8 = uint8_t;
using UInt32 = uint32_t;
using UInt64 = uint64_t;
using IOReturn = int;
enum { kIOReturnSuccess = 0, kIOMapAnywhere = 1, kIOMapReadOnly = 2, kIOMapInhibitCache = 4 };
static unsigned live = 0, maps = 0;
static uint64_t ticks = 0;
static bool failAttach, failSchedule, shortBar;
static std::vector<unsigned> bar(0x1000000 / 4, 0xffffffffu);
static void clock_get_uptime(uint64_t *out) { *out = ticks; }
static void absolutetime_to_nanoseconds(uint64_t time, uint64_t *out) { *out = time; }
struct OSObject {
    unsigned refs = 1;
    OSObject() { ++live; }
    virtual ~OSObject() { --live; }
    void retain() { ++refs; }
    void release() { assert(refs); if (!--refs) delete this; }
};
static OSObject truth;
static OSObject *kOSBooleanTrue = &truth;
struct OSNumber : OSObject {
    uint64_t n;
    explicit OSNumber(uint64_t v) : n(v) {}
    uint64_t unsigned64BitValue() const { return n; }
};
struct IOMemoryMap : OSObject {
    IOMemoryMap() { ++maps; }
    ~IOMemoryMap() override { --maps; }
    uint64_t getLength() { return shortBar ? 0x100000 : bar.size() * sizeof(unsigned); }
    uintptr_t getVirtualAddress() { return reinterpret_cast<uintptr_t>(bar.data()); }
};
struct IOService : OSObject {
    IOService *parent = nullptr, *owner = nullptr;
    bool inactive = false, registered = false;
    std::string kind;
    std::map<std::string, uint64_t> numbers;
    std::map<std::string, std::string> strings;
    std::map<std::string, OSObject *> properties;
    virtual bool start(IOService *provider) { parent = provider; return true; }
    virtual void stop(IOService *) { parent = nullptr; }
    IOService *getProvider() { return parent; }
    bool isOpen(IOService *service) { return owner == service; }
    bool isInactive() { return inactive; }
    bool metaCast(const char *name) { return name == kind; }
    void registerService() { registered = true; }
    OSObject *getProperty(const char *name) { return properties.count(name) ? properties.at(name) : nullptr; }
    OSObject *copyProperty(const char *name) { return numbers.count(name) ? new OSNumber(numbers.at(name)) : nullptr; }
    void setProperty(const char *name, uint64_t v, unsigned bits) {
        assert(bits == 64 || (bits == 32 && v <= UINT32_MAX));
        numbers[name] = v;
    }
    void setProperty(const char *name, const char *v) { strings[name] = v; }
    IOMemoryMap *mapDeviceMemoryWithIndex(unsigned index, unsigned options) {
        assert(!index && options == (kIOMapAnywhere | kIOMapReadOnly | kIOMapInhibitCache));
        assert(kind == "IOPCIDevice" && owner && !maps);
        return new IOMemoryMap;
    }
};
struct IOTimerEventSource;
static IOTimerEventSource *pending = nullptr;
struct IOTimerEventSource : OSObject {
    OSObject *owner;
    void (*action)(OSObject *, IOTimerEventSource *);
    bool enabled = true;
    static IOTimerEventSource *timerEventSource(OSObject *owner, decltype(action) callback) {
        auto *t = new IOTimerEventSource;
        t->owner = owner;
        t->action = callback;
        return t;
    }
    int setTimeoutMS(unsigned ms) {
        assert(ms == 125 && enabled && !pending);
        if (failSchedule) return 1;
        pending = this;
        return 0;
    }
    void disable() { enabled = false; }
    void cancelTimeout() { assert(!enabled); pending = nullptr; }
    static void fire() {
        auto *t = pending;
        assert(t && t->enabled);
        pending = nullptr;
        ticks += 125000000;
        t->action(t->owner, t);
    }
};
struct IOWorkLoop : OSObject {
    static IOWorkLoop *workLoop() { return new IOWorkLoop; }
    int addEventSource(IOTimerEventSource *) { return failAttach; }
    void removeEventSource(IOTimerEventSource *t) { assert(!t->enabled && !pending); }
    int runAction(int (*action)(OSObject *, void *, void *, void *, void *), OSObject *owner) {
        return action(owner, nullptr, nullptr, nullptr, nullptr);
    }
};
#include "IntelGtPipeTiming.cpp"

struct Crossing {
    unsigned reads = 0;
    bool repeated = false;
    bool read(unsigned reg, unsigned &out) {
        out = bar.at(reg / 4);
        if (reg == PipeTiming::frame) {
            if (++reads > 1) out += repeated ? reads : 1;
        }
        return out != 0xffffffffu;
    }
    uint64_t now() { return 1; }
};

int main() {
    unsigned offset, value;
    while (std::scanf("%u %u", &offset, &value) == 2) bar.at(offset / 4) = value;
    const auto captured = bar;
    PipeTiming::Sample sample = {};
    Crossing crossing;
    assert(PipeTiming::capture(crossing, sample) && crossing.reads == 4 && sample.count == 37 && sample.line == 219);
    Crossing unstable{0, true};
    assert(!PipeTiming::capture(unstable, sample) && unstable.reads == 6);
    Reader truncated{reinterpret_cast<const volatile UInt8 *>(bar.data()), 0x16428b};
    assert(!truncated.read(0x164288, value) && !truncated.read(3, value));
    IOService pci, gt;
    pci.kind = "IOPCIDevice";
    pci.owner = &gt;
    gt.parent = &pci;
    gt.kind = "IntelGtBringup";
    gt.numbers = {{"GTBringupStage",4},{"GTBringupMcrVendorId",0x8086},{"GTBringupMcrDeviceId",0x9a68},
                  {"GTScanoutWidth",1920},{"GTScanoutHeight",1080},{"GTScanoutBytesPerRow",7680}};
    for (auto key : {"GTScanoutMapped", "GTScanoutMappingCurrent", "GTRcsFullMetalMultiClient", "GTExperimentalRuntimePersistent"})
        gt.properties[key] = &truth;
    const unsigned baseline = live;
    for (int test = 0; test < 16; ++test) {
        assert(live == baseline && !pending && !maps && pci.refs == 1);
        bar = captured;
        IntelGtPipeTiming observer;
        gt.numbers["GTBringupStage"] = test == 0 ? 1 : 4;
        pci.owner = test == 1 ? nullptr : &gt;
        failAttach = test == 2;
        failSchedule = test == 3;
        if (test < 4) { assert(!observer.start(&gt) && !observer.registered); continue; }
        assert(observer.start(&gt) && observer.registered && !maps);
        if (test == 4) { observer.stop(&gt); continue; }
        shortBar = test == 5;
        if (test == 6) bar[0x70008/4] &= ~(1u << 30);
        if (test == 7) bar[0x6000c/4] = 0xffffffffu;
        if (test == 8) bar[0x70000/4] = 1180;
        if (test == 9) bar[0x46010/4] = 0;
        if (test == 10) bar[0x70040/4] = 0xfffffff0u;
        const auto initial = bar;
        IOTimerEventSource::fire();
        assert(bar == initial);
        if (test == 11) { assert(maps == 1); observer.stop(&gt); continue; }
        if (test == 12) gt.properties["GTBringupError"] = &truth;
        if (test == 13) bar[0x60040/4]++;
        if (test == 14) bar[0x70040/4] = 0;
        for (unsigned n = 0; pending && n < 8; ++n) {
            if (test != 15) bar[0x70040/4] += 18;
            IOTimerEventSource::fire();
        }
        gt.properties.erase("GTBringupError");
        const auto state = observer.strings.at("PipeTimingState");
        assert(!maps && !pending);
        if (test == 5) assert(state == "bar-unavailable");
        if (test >= 6 && test <= 8) assert(state == "invalid-pipe");
        if (test == 12) assert(state == "provider-changed");
        if (test == 13 || test == 14) assert(state == "discontinuity");
        if (test == 9 || test == 10 || test == 15) {
            assert(observer.numbers.at("PipeTimingSamples") == 9);
            assert(observer.numbers.at("PipeTimingElapsedNS") == 1000000000u);
            if (test == 9) assert(!observer.numbers.count("PipeTimingModeHz16_16"));
            else {
                assert(observer.numbers.at("PipeTimingPixelKHz") == 353800);
                assert(observer.numbers.at("PipeTimingModeHz16_16") == 9446967);
            }
            if (test == 15) assert(state == "counter-stalled");
            else assert(state == "sampled" && observer.numbers.at("PipeTimingCounterMilliHz") == 144000);
        }
        if (state != "sampled") assert(!observer.numbers.count("PipeTimingCounterMilliHz"));
        observer.stop(&gt);
    }
    assert(!maps && !pending && pci.refs == 1 && live == baseline);
    puts("PASS captured 353800 kHz/144.149 Hz mode, simulated counter, wrap, stalls, instability, admission and teardown");
}
