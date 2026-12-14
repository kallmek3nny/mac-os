// SPDX-License-Identifier: MIT
// Exercise the real IntelFbPresentProbe lifecycle with memory-backed PCI BARs.
#include <cassert>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

using UInt8 = uint8_t;
using UInt16 = uint16_t;
using UInt32 = uint32_t;
using UInt64 = uint64_t;
using SInt32 = int32_t;
using IOByteCount = uint64_t;
using IOPhysicalAddress = uint64_t;
using IOPhysicalLength = uint64_t;
using IOItemCount = uint32_t;
using IOPixelAperture = uint32_t;
using IOSelect = uint32_t;
using IOReturn = int;
enum { kIOReturnSuccess, kIOReturnUnsupported, kIOReturnBadArgument };
enum { kIOPCIConfigVendorID = 0, kIOPCIConfigDeviceID = 2,
       kIOPCIConfigBaseAddress0 = 0x10, kIOPCIConfigBaseAddress2 = 0x18 };
#define OSDeclareDefaultStructors(t)
#define OSDefineMetaClassAndStructors(t, base)
#define APPLE_KEXT_OVERRIDE override
#define OSDynamicCast(t, o) dynamic_cast<t *>(o)
#define OSSafeReleaseNULL(o) do { if (o) (o)->release(); (o) = nullptr; } while (0)
static void IOLog(const char *, ...) {}
struct OSDictionary {};
struct IOService {
    virtual ~IOService() = default;
    virtual bool init(OSDictionary *) { return true; }
    virtual bool start(IOService *) { return true; }
    virtual void stop(IOService *) {}
    virtual void free() {}
    unsigned refs = 1;
    void retain() { ++refs; }
    void release() { assert(refs > 1); --refs; }
    std::map<std::string, uint64_t> numbers;
    std::map<std::string, std::string> strings;
    void setProperty(const char *key, uint64_t value, unsigned bits) {
        assert(bits == 64 || (bits == 32 && value <= UINT32_MAX));
        numbers[key] = value;
    }
    void setProperty(const char *key, bool value) { numbers[key] = value; }
    void setProperty(const char *key, const char *value) { strings[key] = value; }
    void removeProperty(const char *key) { numbers.erase(key); strings.erase(key); }
};
struct IOMemoryMap {
    unsigned *base;
    size_t length;
    uintptr_t getVirtualAddress() { return reinterpret_cast<uintptr_t>(base); }
    size_t getLength() { return length; }
    void release() { delete this; }
};
struct IODeviceMemory {
    unsigned *base;
    size_t length;
    unsigned refs = 1;
    size_t getLength() { return length; }
    IOMemoryMap *map() { assert(base); return new IOMemoryMap{base, length}; }
    static IODeviceMemory *withSubRange(IODeviceMemory *parent, uint64_t offset, uint64_t size) {
        if (offset > parent->length || size > parent->length - offset) return nullptr;
        return new IODeviceMemory{nullptr, size};
    }
    void retain() { ++refs; }
    void release() { assert(refs); if (!--refs) delete this; }
};
struct IOPCIDevice : IOService {
    IODeviceMemory registers, aperture{nullptr, 256u << 20};
    unsigned device = 0x9a68, vendor = 0x8086;
    explicit IOPCIDevice(std::vector<unsigned> &bar) : registers{bar.data(), bar.size() * 4} {}
    unsigned configRead16(unsigned reg) {
        assert(reg == kIOPCIConfigDeviceID || reg == kIOPCIConfigVendorID);
        return reg == kIOPCIConfigDeviceID ? device : vendor;
    }
    IODeviceMemory *getDeviceMemoryWithRegister(unsigned reg) {
        assert(reg == 0x10 || reg == 0x18);
        return reg == 0x10 ? &registers : &aperture;
    }
};

#include "IntelFbPresentProbe.cpp"

// Tahoe 26.5 SDK, x86_64, verified against IOGraphicsTypes.h.
static_assert(sizeof(IODetailedTimingInformationV2) == 160 && sizeof(IOTimingInformation) == 168);
static_assert(offsetof(IODetailedTimingInformationV2, pixelClock) == 40);
static_assert(offsetof(IODetailedTimingInformationV2, horizontalSyncOffset) == 72);
static_assert(offsetof(IODetailedTimingInformationV2, verticalSyncConfig) == 120);

static bool declineStart = false;
static unsigned started = 0, stopped = 0;
bool IOFramebuffer::init(OSDictionary *) { return true; }
bool IOFramebuffer::start(IOService *) {
    ++started;
    if (declineStart) return false;
    // Simulate the mode query at registerService(), inside the superclass.
    IODisplayModeInformation mode = {};
    IOTimingInformation timing = {};
    timing.flags = kIODetailedTimingValid;
    assert(getInformationForDisplayMode(1, &mode) == kIOReturnSuccess);
    assert(getTimingInfoForDisplayMode(1, &timing) == kIOReturnSuccess);
    assert(mode.refreshRate == numbers.at("IGPresentRefresh16_16"));
    assert(bool(timing.flags & kIODetailedTimingValid) == bool(numbers.count("IGPresentPixelClockKHz")));
    auto *range = getApertureRange(kIOFBSystemAperture);
    assert(range && range->getLength());
    range->release();
    return true;
}
void IOFramebuffer::stop(IOService *) {
    ++stopped;
    auto *range = getApertureRange(kIOFBSystemAperture);
    assert(range);
    range->release();
}
void IOFramebuffer::free() {}
IOReturn IOFramebuffer::setDisplayMode(IODisplayModeID, IOIndex) { return kIOReturnUnsupported; }
IOReturn IOFramebuffer::enableController() { return kIOReturnUnsupported; }
bool IOFramebuffer::isConsoleDevice() { return false; }
IOReturn IOFramebuffer::setAttribute(IOSelect, uintptr_t) { return kIOReturnUnsupported; }
IOReturn IOFramebuffer::getAttribute(IOSelect, uintptr_t *) { return kIOReturnUnsupported; }
IOReturn IOFramebuffer::getTimingInfoForDisplayMode(IODisplayModeID, IOTimingInformation *) { return kIOReturnUnsupported; }
IOReturn IOFramebuffer::getAttributeForConnection(IOIndex, IOSelect, uintptr_t *) { return kIOReturnUnsupported; }

static void replay(std::vector<unsigned> bar, unsigned refresh, unsigned vendor = 0x8086,
                   unsigned device = 0x9a68, size_t limit = SIZE_MAX) {
    IOPCIDevice pci(bar);
    pci.device = device;
    pci.vendor = vendor;
    if (limit < pci.registers.length) pci.registers.length = limit;
    IntelFbPresentProbe fb;
    assert(fb.init(nullptr));
    fb.setProperty("IGPresentPixelClockKHz", 123, 32);
    IODisplayModeInformation mode = {};
    IOTimingInformation detail = {};
    assert(fb.getTimingInfoForDisplayMode(1, &detail) == kIOReturnUnsupported);
    const auto original = bar;
    assert(fb.start(&pci));
    assert(bar == original);
    IODeviceMemory *range = fb.getApertureRange(kIOFBSystemAperture);
    assert(range && range != &pci.aperture && range->refs == 2);
    // Changing the backing register values after attach must not affect
    // either accessor. The same observation supplies the registry and both APIs.
    std::fill(bar.begin(), bar.end(), 0xffffffffu);
    assert(fb.getInformationForDisplayMode(1, &mode) == kIOReturnSuccess);
    assert(mode.nominalWidth == (original[0x70190/4] & 0xffffu) + 1 && mode.nominalHeight == 1080);
    assert(mode.refreshRate == (refresh ? refresh : (60u << 16)));
    assert(fb.numbers.at("IGPresentRefresh16_16") == mode.refreshRate);
    assert(fb.numbers.at("IGPresentRefreshIsMeasured") == 0);
    assert(fb.strings.at("IGPresentRefreshSource") == (refresh ? "pipe-a-clock" : "fallback"));
    assert(fb.getTimingInfoForDisplayMode(2, &detail) == kIOReturnBadArgument);
    assert(fb.getTimingInfoForDisplayMode(1, nullptr) == kIOReturnBadArgument);
    constexpr unsigned other = 0x40u;
    detail.flags = kIOScalingInfoValid | other;
    detail.detailedInfo.v2.pixelClock = 123;
    assert(fb.getTimingInfoForDisplayMode(1, &detail) == kIOReturnSuccess);
    assert(detail.flags == other && detail.detailedInfo.v2.pixelClock == 123);
    memset(&detail, 0xa5, sizeof(detail));
    detail.flags = kIODetailedTimingValid | kIOScalingInfoValid | other;
    assert(fb.getTimingInfoForDisplayMode(1, &detail) == kIOReturnSuccess);
    assert(detail.appleTimingID == kIOTimingIDInvalid);
    const auto &v = detail.detailedInfo.v2;
    if (refresh) {
        assert(detail.flags == (kIODetailedTimingValid | other));
        assert(v.signalConfig == kIODigitalSignal && v.pixelClock == 353800000);
        assert(v.pixelClock == fb.numbers.at("IGPresentPixelClockKHz") * 1000);
        assert(v.horizontalActive == 1920 && v.horizontalBlanking == 160);
        assert(v.horizontalSyncOffset == 108 && v.horizontalSyncPulseWidth == 48);
        assert(v.verticalActive == 1080 && v.verticalBlanking == 100);
        assert(v.verticalSyncOffset == 3 && v.verticalSyncPulseWidth == 5);
        assert(v.horizontalSyncConfig == ((original[0x60400/4] >> 16) & 1));
        assert(v.verticalSyncConfig == ((original[0x60400/4] >> 17) & 1));
        assert(!v.horizontalScaled && !v.verticalScaled && !v.scalerFlags);
    } else {
        assert(detail.flags == other && !fb.numbers.count("IGPresentPixelClockKHz"));
        const IODetailedTimingInformationV2 empty = {};
        assert(!memcmp(&v, &empty, sizeof(v)));
    }
    fb.stop(&pci);
    assert(fb.getTimingInfoForDisplayMode(1, &detail) == kIOReturnUnsupported);
    assert(!fb.getApertureRange(kIOFBSystemAperture));
    fb.free();
    assert(range->refs == 1 && range->getLength() > 0);
    range->release();
    assert(pci.refs == 1);
}

int main() {
    std::vector<unsigned> bar(0x16428c / 4, 0xffffffffu);
    unsigned offset, value;
    while (std::scanf("%u %u", &offset, &value) == 2)
        if (offset < bar.size()*4 && !(offset & 3)) bar[offset/4] = value;
    assert(bar[0x70180/4] == 0x82009000 && bar[0x70190/4] == 0x0437077f);
    // Linux's captured compressed, tiled plane cannot be presented linearly.
    IOPCIDevice linuxPCI(bar);
    IntelFbPresentProbe tiled;
    assert(tiled.init(nullptr) && !tiled.start(&linuxPCI));
    tiled.free();
    assert(linuxPCI.refs == 1 && !started && !stopped);
    // Use the macOS Stage 4 scanout observed on 2026-12-13, retaining the
    // Linux clock and raster words. The aperture size is simulated.
    bar[0x70180/4] = 0x84000008;
    bar[0x70188/4] = 7680 / 64;
    bar[0x7019c/4] = 0;
    IntelFbPresentProbe declined;
    declineStart = true;
    assert(declined.init(nullptr) && !declined.start(&linuxPCI));
    assert(!declined.getDisplayModeCount() && !declined.getApertureRange(kIOFBSystemAperture));
    declined.free();
    assert(linuxPCI.refs == 1 && started == 1 && !stopped);
    declineStart = false;
    replay(bar, 9446967);
    for (unsigned bit : {16u, 17u}) {
        auto positive = bar;
        positive[0x60400/4] |= 1u << bit;
        replay(positive, 9446967);
    }
    replay(bar, 0, 0x1234);
    replay(bar, 0, 0x8086, 0x9a60);
    replay(bar, 0, 0x8086, 0x9a68, 0x16428b);
    for (unsigned reg : {0x70008,0x60000,0x60004,0x60008,0x6000c,0x60010,0x60014,0x6001c,
                         0x60400,0x164280,0x46010,0x51004,0x164284,0x164288,0x60040,0x60044}) {
        auto missing = bar;
        missing[reg/4] = 0xffffffffu;
        replay(missing, 0);
    }
    for (auto bad : std::map<unsigned, unsigned>{{0x70008,0xc0200024},{0x60008,0x07eb081b},
             {0x6001c,0x04ff0437},{0x70190,0x043704ff},{0x46010,0x80000000},{0x60044,0}}) {
        auto changed = bar;
        changed[bad.first/4] = bad.second;
        replay(changed, 0);
    }
    assert(started == stopped + 1);
    puts("PASS inherited 1920x1080 timing, 353800000 Hz clock, 144.149 Hz refresh, polarity, cache, publication and teardown");
}
