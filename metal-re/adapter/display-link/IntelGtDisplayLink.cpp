// SPDX-License-Identifier: MIT
// The boot KC can load an IOService. The accelerator and framebuffer classes
// arrive later, so use registry matching without linking IOGraphicsFamily.
#include <IOKit/IOService.h>
#include <IOKit/IOLocks.h>
#include <IOKit/graphics/IOGraphicsInterfaceTypes.h>
#include <libkern/c++/OSNumber.h>
#include <libkern/c++/OSString.h>

class IntelGtDisplayLink final : public IOService {
    OSDeclareDefaultStructors(IntelGtDisplayLink)
public:
    bool start(IOService *provider) override;
    void stop(IOService *provider) override;
private:
    IOService *pci = nullptr;
    IOService *framebuffer = nullptr;
    IONotifier *published = nullptr;
    IONotifier *connected = nullptr;
    IONotifier *terminated = nullptr;
    IOLock *lock = nullptr;
    OSString *path = nullptr;
    OSNumber *index = nullptr;
    OSNumber *revision = nullptr;

    static bool onPublish(void *, void *, IOService *, IONotifier *);
    static bool onConnect(void *, void *, IOService *, IONotifier *);
    static bool onTerminate(void *, void *, IOService *, IONotifier *);
    static IOReturn publishPair(OSObject *, void *, void *, void *, void *);
    static IOReturn removePair(OSObject *, void *, void *, void *, void *);
    void link(IOService *fb);
    void unlink();
    void detachObservers();
};

OSDefineMetaClassAndStructors(IntelGtDisplayLink, IOService)

static constexpr const char *kIOAccelRevisionKeyName = "IOAccelRevision";

static bool numberIs(IOService *service, const char *key, uint64_t expected) {
    OSObject *value = service->copyProperty(key);
    OSNumber *number = OSDynamicCast(OSNumber, value);
    const bool matches = number && number->unsigned64BitValue() == expected;
    OSSafeReleaseNULL(value);
    return matches;
}

static bool isValidatedPanel(IOService *fb) {
    return fb && fb->metaCast("IntelGtPanel") &&
        numberIs(fb, "IGGTPanelABI", 1) &&
        numberIs(fb, "IGPresentPixelClockKHz", 353800) &&
        numberIs(fb, "IGPresentRefresh16_16", 9446967);
}

bool IntelGtDisplayLink::start(IOService *provider) {
    IOService *gt = nullptr;
    if (provider && provider->metaCast("IntelGtAcceleratorBridge") &&
        numberIs(provider, "IntelGtBridgeABI", 1)) {
        gt = provider->getProvider();
    } else if (provider && provider->metaCast("IntelGtNativeAccelerator") &&
               numberIs(provider, "IntelGtNativeBridgeABI", 1)) {
        IOService *native = provider->getProvider();
        if (native && native->metaCast("IntelGtNativeTest") &&
            numberIs(native, "IntelGtNativeTestABI", 1)) {
            gt = native->getProvider();
        }
    }
    if (!gt || !gt->metaCast("IntelGtBringup") || !numberIs(gt, "GTBringupStage", 4) ||
        !numberIs(gt, "GTBringupMcrVendorId", 0x8086) ||
        !numberIs(gt, "GTBringupMcrDeviceId", 0x9a68) ||
        gt->getProperty("GTRcsFullMetalMultiClient") != kOSBooleanTrue ||
        gt->getProperty("GTRcsFullMetalSupported") != kOSBooleanTrue ||
        gt->getProperty("GTExperimentalRuntimePersistent") != kOSBooleanTrue ||
        gt->getProperty("GTBringupError")) return false;
    pci = gt->getProvider();
    if (!pci || !pci->metaCast("IOPCIDevice") || !IOService::start(provider)) return false;
    pci->retain();
    char buffer[512] = {};
    int length = sizeof(buffer) - 1;
    if (provider->getPath(buffer, &length, gIOServicePlane)) {
        // getPath includes the plane prefix. fromPath parses that prefix only
        // when its plane argument is null.
        IORegistryEntry *entry = IORegistryEntry::fromPath(buffer, nullptr);
        if (entry == provider) path = OSString::withCString(buffer);
        OSSafeReleaseNULL(entry);
    }
    index = OSNumber::withNumber(0ULL, 32);
    // Apple's IOAccelDisplayPipe::init publishes IOAccelRevision = 2 alongside
    // IOAccelTypes and IOAccelIndex to identify IOAcceleratorFamily2 DisplayPipes.
    revision = OSNumber::withNumber(2ULL, 32);
    lock = IOLockAlloc();
    OSDictionary *match = serviceMatching("IOFramebuffer");
    if (path && index && revision && lock && match) {
        setProperty("IGGTDisplayLinkState", "waiting-for-framebuffer");
        // Installation can immediately invoke the callback for existing services.
        terminated = addMatchingNotification(gIOTerminatedNotification, match, onTerminate, this);
        if (terminated)
            published = addMatchingNotification(gIOPublishNotification, match, onPublish, this);
    }
    OSSafeReleaseNULL(match);
    // On an early bridge start the framebuffer can still be named
    // IONDRVFramebuffer. IOBootNDRV assigns .Display_boot during open, then
    // IODisplayWrangler publishes an IODisplayConnect child. Recheck its
    // provider, including children already present at registration.
    if (published) {
        OSDictionary *child = serviceMatching("IODisplayConnect");
        if (child) connected = addMatchingNotification(gIOPublishNotification, child, onConnect, this);
        OSSafeReleaseNULL(child);
    }
    if (!connected) {
        detachObservers();
        IOService::stop(provider);
        return false;
    }
    registerService();
    return true;
}

bool IntelGtDisplayLink::onPublish(void *target, void *, IOService *fb, IONotifier *) {
    auto *self = static_cast<IntelGtDisplayLink *>(target);
    if (fb->getProvider() != self->pci || (!fb->metaCast("IONDRVFramebuffer") &&
        !fb->metaCast("IntelGtPanel"))) return true;
    IOLockLock(self->lock);
    if (!self->isInactive() && !fb->isInactive()) {
        // Upgrade from fallback IONDRVFramebuffer (0 Hz, no VBL) to a validated
        // IntelGtPanel (hardware Pipe A VBL) if IntelGtPanel arrives from AuxKC
        // while IONDRVFramebuffer is still attached.
        if (!self->framebuffer ||
            (self->framebuffer != fb && !self->framebuffer->metaCast("IntelGtPanel") &&
             isValidatedPanel(fb))) {
            self->link(fb);
        }
    }
    IOLockUnlock(self->lock);
    return true;
}

bool IntelGtDisplayLink::onConnect(void *target, void *, IOService *connection, IONotifier *) {
    if (connection->isInactive()) return true;
    IOService *fb = connection->getProvider();
    return !fb || onPublish(target, nullptr, fb, nullptr);
}

bool IntelGtDisplayLink::onTerminate(void *target, void *, IOService *fb, IONotifier *) {
    auto *self = static_cast<IntelGtDisplayLink *>(target);
    IOLockLock(self->lock);
    if (fb == self->framebuffer) self->unlink();
    IOLockUnlock(self->lock);
    return true;
}

// A local lock serializes callbacks. The framebuffer's property lock also
// serializes the check and publication against other registry writers.
IOReturn IntelGtDisplayLink::publishPair(OSObject *target, void *arg, void *, void *, void *) {
    auto *self = static_cast<IntelGtDisplayLink *>(target);
    auto *fb = static_cast<IOService *>(arg);
    if (fb->getProperty(kIOAccelTypesKey) || fb->getProperty(kIOAccelIndexKey) ||
        fb->getProperty(kIOAccelRevisionKeyName))
        return kIOReturnExclusiveAccess;
    if (!fb->setProperty(kIOAccelIndexKey, self->index) ||
        !fb->setProperty(kIOAccelTypesKey, self->path) ||
        !fb->setProperty(kIOAccelRevisionKeyName, self->revision) ||
        fb->getProperty(kIOAccelIndexKey) != self->index ||
        fb->getProperty(kIOAccelTypesKey) != self->path ||
        fb->getProperty(kIOAccelRevisionKeyName) != self->revision) {
        removePair(self, fb, nullptr, nullptr, nullptr);
        return kIOReturnError;
    }
    return kIOReturnSuccess;
}

IOReturn IntelGtDisplayLink::removePair(OSObject *target, void *arg, void *, void *, void *) {
    auto *self = static_cast<IntelGtDisplayLink *>(target);
    auto *fb = static_cast<IOService *>(arg);
    if (fb->getProperty(kIOAccelTypesKey) == self->path) fb->removeProperty(kIOAccelTypesKey);
    if (fb->getProperty(kIOAccelIndexKey) == self->index) fb->removeProperty(kIOAccelIndexKey);
    if (fb->getProperty(kIOAccelRevisionKeyName) == self->revision) fb->removeProperty(kIOAccelRevisionKeyName);
    return kIOReturnSuccess;
}

void IntelGtDisplayLink::link(IOService *fb) {
    if (fb->metaCast("IntelGtPanel")) {
        if (!isValidatedPanel(fb)) return;
    } else {
        const char *name = fb->getName();
        if (!name || (strcmp(name, ".Display_boot") != 0 && strcmp(name, "IONDRVFramebuffer") != 0)) return;
    }
    IOReturn result = fb->runPropertyAction(publishPair, this, fb);
    if (result != kIOReturnSuccess) {
        if (!framebuffer) {
            setProperty("IGGTDisplayLinkState", result == kIOReturnExclusiveAccess ?
                        "existing-association" : "publication-failed");
        }
        return;
    }
    IOService *previous = framebuffer;
    fb->retain();
    framebuffer = fb;
    if (previous) {
        previous->runPropertyAction(removePair, this, previous);
        OSSafeReleaseNULL(previous);
    }
    setProperty("IGGTDisplayLinkState", "published");
}

void IntelGtDisplayLink::unlink() {
    if (!framebuffer) return;
    framebuffer->runPropertyAction(removePair, this, framebuffer);
    OSSafeReleaseNULL(framebuffer);
    setProperty("IGGTDisplayLinkState", "detached");
}

void IntelGtDisplayLink::detachObservers() {
    // remove() drains callbacks and consumes the notifier. Never hold their lock here.
    if (connected) { connected->remove(); connected = nullptr; }
    if (published) { published->remove(); published = nullptr; }
    if (terminated) { terminated->remove(); terminated = nullptr; }
    unlink();
    if (lock) { IOLockFree(lock); lock = nullptr; }
    OSSafeReleaseNULL(revision);
    OSSafeReleaseNULL(index);
    OSSafeReleaseNULL(path);
    OSSafeReleaseNULL(pci);
}

void IntelGtDisplayLink::stop(IOService *provider) {
    detachObservers();
    IOService::stop(provider);
}
