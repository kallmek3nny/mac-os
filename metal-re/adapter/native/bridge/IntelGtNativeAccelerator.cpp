// SPDX-License-Identifier: MIT
// Official Apple IOAccelerator + AppleGraphicsDeviceControl (AGDC) bridge for IntelGtNativeTest.
// Exposes Apple's platform-signed AppleIntelICLGraphicsMTLDriver (MTLIGAccelDevice)
// to MTLCreateSystemDefaultDevice() / MTLCopyAllDevices() across library-validated
// macOS Tahoe processes, forwards IOAccelerator DisplayPipe(4)/Device(5)/Shared(6)/Queue(8)
// user clients directly to IntelGtNativeTest, and registers an AppleGraphicsDeviceControl
// nub under IntelGtNativeTest (grandchild of IGPU@2) so AppleGPUWrangler and IOPresentment
// associate IONDRVFramebuffer/.Display_boot with our live IOAccelDisplayPipe.
#include <IOKit/IOLib.h>
#include <IOKit/IOLocks.h>
#include <IOKit/graphics/IOAccelerator.h>
#include <IOKit/graphics/IOFramebuffer.h>
#include <libkern/c++/OSBoolean.h>
#include <libkern/c++/OSDictionary.h>
#include <libkern/c++/OSIterator.h>
#include <string.h>
#include "IntelGtAGDCProtocol.hpp"

struct AGDCClientState_t;
class IOPMRequest;

// Binary-verified ABI of com.apple.AppleGraphicsDeviceControl in Tahoe 25G342
// SystemKernelExtensions.kc: sizeof == 0x110, 276-entry vtable with XNU-private
// IOService::handleRegisterPowerDriver at +0x850, vendor_doDeviceAttribute at +0x858,
// followed by 8 _RESERVEDAppleGraphicsDeviceControl0..7 slots (+0x860..+0x898).
class AppleGraphicsDeviceControl : public IOService {
    OSDeclareAbstractStructors(AppleGraphicsDeviceControl)
protected:
    uint8_t _agdcPadding[0x110u - sizeof(IOService)];
public:
    bool start(IOService *provider) override;
    void stop(IOService *provider) override;
    bool terminate(IOOptionBits options = 0) override;
    IOReturn message(UInt32 type, IOService *provider, void *argument = nullptr) override;
    IOReturn newUserClient(task_t owningTask, void *securityID, UInt32 type,
                           OSDictionary *properties, IOUserClient **handler) override;
    virtual void handleRegisterPowerDriver(IOPMRequest *)
        asm("__ZN9IOService25handleRegisterPowerDriverEP11IOPMRequest");
    virtual IOReturn vendor_doDeviceAttribute(uint32_t attribute,
                                              unsigned long *inBuf, size_t inLen,
                                              unsigned long *outBuf, size_t *outLen,
                                              AGDCClientState_t *clientState);
    OSMetaClassDeclareReservedUnused(AppleGraphicsDeviceControl, 0);
    OSMetaClassDeclareReservedUnused(AppleGraphicsDeviceControl, 1);
    OSMetaClassDeclareReservedUnused(AppleGraphicsDeviceControl, 2);
    OSMetaClassDeclareReservedUnused(AppleGraphicsDeviceControl, 3);
    OSMetaClassDeclareReservedUnused(AppleGraphicsDeviceControl, 4);
    OSMetaClassDeclareReservedUnused(AppleGraphicsDeviceControl, 5);
    OSMetaClassDeclareReservedUnused(AppleGraphicsDeviceControl, 6);
    OSMetaClassDeclareReservedUnused(AppleGraphicsDeviceControl, 7);
};

static_assert(sizeof(AppleGraphicsDeviceControl) == 0x110u,
              "AppleGraphicsDeviceControl size must match Tahoe 25G342 KC (0x110)");

class IntelGtAGDCControl final : public AppleGraphicsDeviceControl {
    OSDeclareDefaultStructors(IntelGtAGDCControl)
private:
    IOService *fPciDevice = nullptr;
    IOService *fBootFb = nullptr;
    IOLock *fLock = nullptr;
    uint32_t fLastUnsupportedAttr = 0u;
    uint32_t fSeenMask = 0u;
    uint32_t fSeen711CapMask = 0u;
    IOService *findBootFramebuffer();
public:
    bool start(IOService *provider) override;
    void stop(IOService *provider) override;
    void refreshBootFramebuffer() { (void)findBootFramebuffer(); }
    IOReturn vendor_doDeviceAttribute(uint32_t attribute,
                                      unsigned long *inBuf, size_t inLen,
                                      unsigned long *outBuf, size_t *outLen,
                                      AGDCClientState_t *clientState) override;
};

OSDefineMetaClassAndStructors(IntelGtAGDCControl, AppleGraphicsDeviceControl)

IOService *IntelGtAGDCControl::findBootFramebuffer() {
    if (!fLock) return nullptr;
    IOLockLock(fLock);
    // Permanently cache only once IntelGtPanel has attached; if we currently hold a fallback
    // IONDRVFramebuffer (e.g. from early boot before IntelGtPanel started), re-scan so AGDC
    // immediately upgrades to IntelGtPanel as soon as it attaches on IGPU@2.
    if (fBootFb && !fBootFb->isInactive() && fBootFb->metaCast("IntelGtPanel")) {
        IOService *res = fBootFb;
        IOLockUnlock(fLock);
        return res;
    }
    IOService *oldFb = nullptr;
    if (fBootFb && fBootFb->isInactive()) {
        oldFb = fBootFb;
        fBootFb = nullptr;
    }
    IOService *pci = fPciDevice;
    IOLockUnlock(fLock);
    OSSafeReleaseNULL(oldFb);
    if (!pci || pci->isInactive()) return nullptr;
    IOService *found = nullptr;
    IOService *fallback = nullptr;
    OSIterator *it = pci->getChildIterator(gIOServicePlane);
    if (!it) return nullptr;
    while (OSObject *obj = it->getNextObject()) {
        auto *child = OSDynamicCast(IOService, obj);
        if (!child || child->isInactive()) continue;
        if (!child->metaCast("IOFramebuffer")) continue;
        if (child->metaCast("IntelGtPanel")) {
            found = child;
            found->retain();
            break;
        }
        if (!fallback) fallback = child;
    }
    if (!found && fallback) {
        found = fallback;
        found->retain();
    }
    it->release();
    if (!found) return nullptr;
    IOService *replaced = nullptr;
    bool changed = false;
    IOLockLock(fLock);
    if (fBootFb != found) {
        replaced = fBootFb;
        fBootFb = found;
        found = nullptr;
        changed = true;
    }
    IOService *res = fBootFb;
    const uint64_t fbId = res ? res->getRegistryEntryID() : 0ull;
    const bool isPanel = (res && res->metaCast("IntelGtPanel") != nullptr);
    IOLockUnlock(fLock);
    OSSafeReleaseNULL(replaced);
    OSSafeReleaseNULL(found);
    if (changed) {
        setProperty("IntelGtAGDCBootFbID", fbId, 64);
        setProperty("IntelGtAGDCBootFbIsPanel", isPanel);
    }
    return res;
}

bool IntelGtAGDCControl::start(IOService *provider) {
    if (!provider) return false;
    fLock = IOLockAlloc();
    if (!fLock) return false;
    IOService *p = provider;
    for (int depth = 0; p && depth < 16 && !p->metaCast("IOPCIDevice"); ++depth)
        p = p->getProvider();
    fPciDevice = (p && p->metaCast("IOPCIDevice")) ? p : nullptr;
    if (!AppleGraphicsDeviceControl::start(provider)) {
        fPciDevice = nullptr;
        IOLockFree(fLock);
        fLock = nullptr;
        return false;
    }
    setProperty("IntelGtAGDCABI", 1u, 32);
    setProperty("IntelGtAGDCPciFound", fPciDevice != nullptr);
    IOService *fb = findBootFramebuffer();
    setProperty("IntelGtAGDCBootFbID", fb ? fb->getRegistryEntryID() : 0ull, 64);
    return true;
}

void IntelGtAGDCControl::stop(IOService *provider) {
    if (fLock) {
        IOLockLock(fLock);
        IOService *drop = fBootFb;
        fBootFb = nullptr;
        fPciDevice = nullptr;
        IOLockUnlock(fLock);
        OSSafeReleaseNULL(drop);
        IOLockFree(fLock);
        fLock = nullptr;
    } else {
        OSSafeReleaseNULL(fBootFb);
        fPciDevice = nullptr;
    }
    AppleGraphicsDeviceControl::stop(provider);
}

IOReturn IntelGtAGDCControl::vendor_doDeviceAttribute(uint32_t attribute,
                                                      unsigned long *inBuf, size_t inLen,
                                                      unsigned long *outBuf, size_t *outLen,
                                                      AGDCClientState_t *) {
    void *bootFb = (attribute == IntelGtAGDC::AttrGPUCapability) ? static_cast<void *>(findBootFramebuffer()) : nullptr;
    IntelGtAGDC::DispatchInfo info = {};
    const IntelGtAGDC::Status st = IntelGtAGDC::handleAttribute(attribute, inBuf, inLen, outBuf, outLen, bootFb, &info);
    if (info.seenBit && (fSeenMask & info.seenBit) == 0u) {
        fSeenMask |= info.seenBit;
        setProperty("IntelGtAGDCSeenMask", fSeenMask, 32);
    }
    if (info.hasCapType711 && info.capType711 < 32u && (fSeen711CapMask & (1u << info.capType711)) == 0u) {
        fSeen711CapMask |= (1u << info.capType711);
        setProperty("IntelGtAGDC711CapMask", fSeen711CapMask, 32);
    }
    if (st == IntelGtAGDC::Status::Success) return kIOReturnSuccess;
    if (st == IntelGtAGDC::Status::BadArgument) return kIOReturnBadArgument;
    if (info.unsupported711Cap) {
        setProperty("IntelGtAGDCLast711UnsupportedCap", info.capType711, 32);
    } else if (attribute != fLastUnsupportedAttr) {
        fLastUnsupportedAttr = attribute;
        setProperty("IntelGtAGDCLastUnsupportedAttr", attribute, 32);
        setProperty("IntelGtAGDCLastUnsupportedInLen", static_cast<uint64_t>(inLen), 32);
        setProperty("IntelGtAGDCLastUnsupportedOutLen", outLen ? static_cast<uint64_t>(*outLen) : 0ull, 32);
    }
    return kIOReturnUnsupported;
}

// Lightweight non-display IOFramebuffer vendor marker attached under IntelGtNativeAccelerator
// only when iggt-agdc=1 is active. Never enters IOFramebuffer::start() or IODisplayWrangler,
// refuses all open()/newUserClient() calls, and leaves IONDRVFramebuffer/.Display_boot untouched,
// while letting CoreDisplay::__GetSystemGPUVendors detect "Intel" (vendor mask 0x2) so
// CoreDisplay::UseIOPresentment() returns true for hardware IOSurface DisplayPipe presentation.
class IntelGtVendorFramebuffer final : public IOFramebuffer {
    OSDeclareDefaultStructors(IntelGtVendorFramebuffer)
public:
    bool start(IOService *provider) override {
        if (!IOService::start(provider)) return false;
        setProperty("IntelGtVendorMarkerABI", 1u, 32);
        registerService();
        return true;
    }
    void stop(IOService *provider) override { IOService::stop(provider); }
    void free() override { IOService::free(); }
    IOReturn open(void) override { return kIOReturnUnsupported; }
    IOReturn enableController(void) override { return kIOReturnUnsupported; }
    IOItemCount getConnectionCount(void) override { return 0; }
    IOReturn getAttribute(IOSelect, uintptr_t *) override { return kIOReturnUnsupported; }
    IOReturn setAttribute(IOSelect, uintptr_t) override { return kIOReturnUnsupported; }
    IOReturn newUserClient(task_t, void *, UInt32, OSDictionary *, IOUserClient **handler) override {
        if (handler) *handler = nullptr;
        return kIOReturnUnsupported;
    }
    IODeviceMemory *getApertureRange(IOPixelAperture) override { return nullptr; }
    const char *getPixelFormats(void) override { return "\0"; }
    IOItemCount getDisplayModeCount(void) override { return 0; }
    IOReturn getDisplayModes(IODisplayModeID *) override { return kIOReturnUnsupported; }
    IOReturn getInformationForDisplayMode(IODisplayModeID, IODisplayModeInformation *) override { return kIOReturnUnsupported; }
    UInt64 getPixelFormatsForDisplayMode(IODisplayModeID, IOIndex) override { return 0; }
    IOReturn getPixelInformation(IODisplayModeID, IOIndex, IOPixelAperture, IOPixelInformation *) override { return kIOReturnUnsupported; }
    IOReturn getCurrentDisplayMode(IODisplayModeID *, IOIndex *) override { return kIOReturnUnsupported; }
};

OSDefineMetaClassAndStructors(IntelGtVendorFramebuffer, IOFramebuffer)

class IntelGtNativeAccelerator final : public IOAccelerator {
    OSDeclareDefaultStructors(IntelGtNativeAccelerator)
private:
    IntelGtAGDCControl *fAgdc = nullptr;
    IntelGtVendorFramebuffer *fVendorMarker = nullptr;
public:
    bool start(IOService *provider) override;
    void stop(IOService *provider) override;
    IOReturn newUserClient(task_t task, void *securityID, UInt32 type,
                           OSDictionary *properties, IOUserClient **handler) override;
};

OSDefineMetaClassAndStructors(IntelGtNativeAccelerator, IOAccelerator)

bool IntelGtNativeAccelerator::start(IOService *provider) {
    if (!provider || !provider->metaCast("IntelGtNativeTest") ||
        !IOAccelerator::start(provider)) {
        return false;
    }
    setProperty("IntelGtNativeBridgeABI", 1u, 32);
    setProperty("IntelGtAGDCVersion", 1u, 32);
    setProperty("MetalPluginName", "AppleIntelICLGraphicsMTLDriver");
    setProperty("MetalPluginClassName", "MTLIGAccelDevice");
    setProperty("IOGLBundleName", "AppleIntelICLGraphicsGLDriver");
    setProperty("IOVARendererID", 17301632u, 32);
    setProperty("VRAM,totalMB", 1536u, 32);
    // CoreDisplay::get_acceleration_flags() reads AccelCaps via IORegistryEntryGetProperty:
    // bit 0 (0x1) -> 0x100 (required by update_gl_acceleration for hardware display compositing),
    // bit 1 (0x2) -> 2D, bit 3 (0x8) -> 0x400 (Metal/DisplayPipe).
    setProperty("AccelCaps", 0x0000000bu, 32);
    setProperty("IOClass", "IntelGtNativeAccelerator");
    if (OSDictionary *dpCaps = OSDictionary::withCapacity(2)) {
        dpCaps->setObject("DisplayPipeSupported", kOSBooleanTrue);
        dpCaps->setObject("TransactionsSupported", kOSBooleanTrue);
        setProperty("IOAccelDisplayPipeCapabilities", dpCaps);
        dpCaps->release();
    }
    registerService();

    // Opt-in boot-arg gate (iggt-agdc=1, published by IntelGtNativeTest as IntelGtAGDCRequested):
    // publish AppleGraphicsDeviceControl child and IntelGtVendorFramebuffer marker only when
    // explicitly requested so normal login-safe macOS boots never enter CoreDisplay IOPresentment.
    if (provider->getProperty("IntelGtAGDCRequested") == kOSBooleanTrue) {
        auto *agdc = OSTypeAlloc(IntelGtAGDCControl);
        if (agdc) {
            if (agdc->init(nullptr) && agdc->attach(provider)) {
                if (agdc->start(provider)) {
                    fAgdc = agdc;
                    setProperty("IntelGtAGDCAttached", kOSBooleanTrue);
                } else {
                    agdc->detach(provider);
                    agdc->release();
                }
            } else {
                agdc->release();
            }
        }
        auto *marker = OSTypeAlloc(IntelGtVendorFramebuffer);
        if (marker) {
            if (marker->init(nullptr) && marker->attach(this)) {
                if (marker->start(this)) {
                    fVendorMarker = marker;
                    setProperty("IntelGtVendorMarkerAttached", kOSBooleanTrue);
                } else {
                    marker->detach(this);
                    marker->release();
                }
            } else {
                marker->release();
            }
        }
    } else {
        setProperty("IntelGtAGDCAttached", kOSBooleanFalse);
        setProperty("IntelGtVendorMarkerAttached", kOSBooleanFalse);
    }
    return true;
}

void IntelGtNativeAccelerator::stop(IOService *provider) {
    if (fVendorMarker) {
        fVendorMarker->terminate(0);
        OSSafeReleaseNULL(fVendorMarker);
    }
    if (fAgdc) {
        fAgdc->terminate();
        fAgdc->release();
        fAgdc = nullptr;
    }
    IOAccelerator::stop(provider);
}

IOReturn IntelGtNativeAccelerator::newUserClient(task_t task, void *securityID,
                                                 UInt32 type, OSDictionary *properties,
                                                 IOUserClient **handler) {
    if (!handler) return kIOReturnBadArgument;
    *handler = nullptr;
    // Forward IOAccelerator DisplayPipe(4), Device(5), Shared(6), and Queue(8) clients.
    if (type != 4u && type != 5u && type != 6u && type != 8u) return kIOReturnUnsupported;
    IOService *provider = getProvider();
    if (isInactive() || !provider || provider->isInactive()) return kIOReturnNotReady;
    return provider->newUserClient(task, securityID, type, properties, handler);
}
