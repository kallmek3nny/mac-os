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
#include <libkern/c++/OSBoolean.h>
#include <libkern/c++/OSDictionary.h>
#include <libkern/c++/OSIterator.h>
#include <string.h>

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
    IOReturn vendor_doDeviceAttribute(uint32_t attribute,
                                      unsigned long *inBuf, size_t inLen,
                                      unsigned long *outBuf, size_t *outLen,
                                      AGDCClientState_t *clientState) override;
};

OSDefineMetaClassAndStructors(IntelGtAGDCControl, AppleGraphicsDeviceControl)

IOService *IntelGtAGDCControl::findBootFramebuffer() {
    if (!fLock) return nullptr;
    IOLockLock(fLock);
    if (fBootFb && !fBootFb->isInactive()) {
        IOService *res = fBootFb;
        IOLockUnlock(fLock);
        return res;
    }
    OSSafeReleaseNULL(fBootFb);
    IOService *pci = fPciDevice;
    IOLockUnlock(fLock);
    if (!pci || pci->isInactive()) return nullptr;
    IOService *found = nullptr;
    IOService *fallback = nullptr;
    OSIterator *it = pci->getChildIterator(gIOServicePlane);
    if (!it) return nullptr;
    while (OSObject *obj = it->getNextObject()) {
        auto *child = OSDynamicCast(IOService, obj);
        if (!child || child->isInactive()) continue;
        if (!child->metaCast("IOFramebuffer")) continue;
        if (!child->metaCast("IntelGtPanel")) {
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
    IOLockLock(fLock);
    if (!fBootFb) {
        fBootFb = found;
        found = nullptr;
    }
    IOService *res = fBootFb;
    IOLockUnlock(fLock);
    OSSafeReleaseNULL(found);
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
    // 0x1: kAGDCVendorInfo (44 bytes = 0x2c)
    if (attribute == 0x1u) {
        if (!outBuf || !outLen || *outLen < 0x2cu) return kIOReturnBadArgument;
        if ((fSeenMask & 1u) == 0u) { fSeenMask |= 1u; setProperty("IntelGtAGDCSeenMask", fSeenMask, 32); }
        auto *b = reinterpret_cast<uint8_t *>(outBuf);
        bzero(b, 0x2cu);
        const uint32_t ver = 0x00010000u;
        const uint32_t vendorId = 0x00008086u; // Intel PCI vendor ID
        const uint32_t agdcVer = 1u;
        static const char kVendorName[] = "AppleIntelFramebufferController";
        memcpy(b + 0x00u, &ver, 4);
        memcpy(b + 0x04u, kVendorName, sizeof(kVendorName));
        memcpy(b + 0x24u, &vendorId, 4);
        memcpy(b + 0x28u, &agdcVer, 4);
        *outLen = 0x2cu;
        return kIOReturnSuccess;
    }

    // 0x980: kAGDCGPUCapability (220 bytes = 0xdc)
    if (attribute == 0x980u) {
        if (!outBuf || !outLen || *outLen < 0xdcu) return kIOReturnBadArgument;
        if ((fSeenMask & 2u) == 0u) { fSeenMask |= 2u; setProperty("IntelGtAGDCSeenMask", fSeenMask, 32); }
        auto *b = reinterpret_cast<uint8_t *>(outBuf);
        bzero(b, 0xdcu);
        const uint64_t portMask = 0x2ull; // Port 1 (eDP)
        const uint32_t maxStreams = 2u;
        const uint32_t maxLinks = 3u;
        memcpy(b + 0x00u, &portMask, 8); // portMap
        memcpy(b + 0x08u, &portMask, 8); // dpMap
        memcpy(b + 0x18u, &portMask, 8); // edpMap
        memcpy(b + 0x28u, &maxStreams, 4);
        memcpy(b + 0x2cu, &maxLinks, 4);
        // Binary-verified Tahoe 25G342 AppleGraphicsDeviceControl::filtered_doDeviceAttribute (0x980):
        // outBuf+0x34 and outBuf+0x3c..+0x74 hold kernel IORegistryEntry* pointers; AGDC's
        // marshaller calls ptr->getRegistryEntryID() on each non-null pointer before copying to userspace!
        IOService *fb = findBootFramebuffer();
        const uint32_t fbCount = fb ? 1u : 0u;
        memcpy(b + 0x30u, &fbCount, 4);
        if (fb) memcpy(b + 0x3cu, &fb, sizeof(fb));
        *outLen = 0xdcu;
        return kIOReturnSuccess;
    }

    // 0x925: kAGDCGetPortStatus (12 bytes)
    if (attribute == 0x925u) {
        if (!inBuf || inLen < 4u || !outBuf || !outLen || *outLen < 12u) return kIOReturnBadArgument;
        if ((fSeenMask & 4u) == 0u) { fSeenMask |= 4u; setProperty("IntelGtAGDCSeenMask", fSeenMask, 32); }
        uint32_t port = 0u;
        memcpy(&port, inBuf, 4);
        auto *b = reinterpret_cast<uint8_t *>(outBuf);
        bzero(b, 12u);
        const uint32_t status = (port == 1u) ? 1u : 0u;
        memcpy(b + 0x00u, &port, 4);
        memcpy(b + 0x08u, &status, 4);
        *outLen = 12u;
        return kIOReturnSuccess;
    }

    // 0x921: kAGDCGetLinkConfig (176 bytes = 0xb0)
    // Binary-verified Tahoe 25G342 IOPresentment::__GatherAGDCLogicalDeviceCapabilities &
    // IOPresentmentCreateEndPointDictionary:
    //   +0x08: flags (0x1 = link valid | 0x4 = internal eDP | 0x10 = online -> 0x15)
    //   +0x2c: PixelClock (u64 Hz = 353800000)
    //   +0x34: MinPixelClock, +0x3c: MaxPixelClock
    //   +0x44: HorizontalActive (1920), +0x48: HorizontalBlanking (160)
    //   +0x4c: HorizontalSyncOffset (48), +0x50: HorizontalSyncPulseWidth (32)
    //   +0x54: VerticalActive (1080), +0x58: VerticalBlanking (100)
    //   +0x5c: VerticalSyncOffset (3), +0x60: VerticalSyncPulseWidth (5)
    //   +0xa4: activePort (1), +0xac: tailFlag (0x80000000)
    if (attribute == 0x921u) {
        if (!inBuf || inLen < 4u || !outBuf || !outLen || *outLen < 0xb0u) return kIOReturnBadArgument;
        if ((fSeenMask & 8u) == 0u) { fSeenMask |= 8u; setProperty("IntelGtAGDCSeenMask", fSeenMask, 32); }
        uint32_t port = 0u;
        memcpy(&port, inBuf, 4);
        auto *b = reinterpret_cast<uint8_t *>(outBuf);
        bzero(b, 0xb0u);
        const uint32_t flags = 0x15u;          // valid + internal eDP + online
        const uint64_t pclk = 353800000ull;    // measured 1920x1080 @ 144Hz panel pixel clock (Hz)
        const uint32_t hAct = 1920u, hBlk = 160u, hSyncOff = 48u, hSyncW = 32u;
        const uint32_t vAct = 1080u, vBlk = 100u, vSyncOff = 3u, vSyncW = 5u;
        const uint32_t activePort = 1u;
        const uint32_t tailFlag = 0x80000000u;
        memcpy(b + 0x00u, &port, 4);
        memcpy(b + 0x08u, &flags, 4);
        memcpy(b + 0x2cu, &pclk, 8);
        memcpy(b + 0x34u, &pclk, 8);
        memcpy(b + 0x3cu, &pclk, 8);
        memcpy(b + 0x44u, &hAct, 4);
        memcpy(b + 0x48u, &hBlk, 4);
        memcpy(b + 0x4cu, &hSyncOff, 4);
        memcpy(b + 0x50u, &hSyncW, 4);
        memcpy(b + 0x54u, &vAct, 4);
        memcpy(b + 0x58u, &vBlk, 4);
        memcpy(b + 0x5cu, &vSyncOff, 4);
        memcpy(b + 0x60u, &vSyncW, 4);
        memcpy(b + 0xa4u, &activePort, 4);
        memcpy(b + 0xacu, &tailFlag, 4);
        *outLen = 0xb0u;
        return kIOReturnSuccess;
    }

    // 0x711: kAGDCGetDisplayPipeCapabilityExtended (6508 bytes = 0x196c)
    // Binary-verified Tahoe 25G342 IOPresentment::__GatherAGDCDisplayPipelineCapabilities &
    // AppleIntelFramebufferController::getDisplayPipeCapabilityExtended:
    //   +0x00: port (u32), +0x04: capType (u32), +0x08: count (u32, 1..8)
    //   capType == 0x10 (Plane): 2 planes (primary + overlay), stride 0x32c starting at +0x0c:
    //     +0x00: flags (0xa01c4), +0x04: blendType (u64 = 1),
    //     +0x1c: upScaleCount (u64 = 1), +0x24: {minW,minH,maxW,maxH}, +0x34: pixelFormats (0x01030003u), +0x38: filterType (2)
    //     +0x1a4: downScaleCount (u64 = 1), +0x1ac: {minW,minH,maxW,maxH}, +0x1bc: pixelFormats (0x01030003u), +0x1c0: filterType (2)
    if (attribute == 0x711u) {
        if (!inBuf || inLen < 0x196cu || !outBuf || !outLen || *outLen < 0x196cu)
            return kIOReturnBadArgument;
        if ((fSeenMask & 32u) == 0u) { fSeenMask |= 32u; setProperty("IntelGtAGDCSeenMask", fSeenMask, 32); }
        uint32_t port = 0u, capType = 0u, reqCount = 0u;
        memcpy(&port, reinterpret_cast<const uint8_t *>(inBuf) + 0x00u, 4);
        memcpy(&capType, reinterpret_cast<const uint8_t *>(inBuf) + 0x04u, 4);
        memcpy(&reqCount, reinterpret_cast<const uint8_t *>(inBuf) + 0x08u, 4);
        if (capType < 32u && (fSeen711CapMask & (1u << capType)) == 0u) {
            fSeen711CapMask |= (1u << capType);
            setProperty("IntelGtAGDC711CapMask", fSeen711CapMask, 32);
        }
        if (!reqCount || reqCount > 8u) return kIOReturnBadArgument;
        auto *b = reinterpret_cast<uint8_t *>(outBuf);
        bzero(b, 0x196cu);
        memcpy(b + 0x00u, &port, 4);
        memcpy(b + 0x04u, &capType, 4);
        if (capType == 0x10u) {
            const uint32_t planeCount = (reqCount >= 2u) ? 2u : 1u;
            memcpy(b + 0x08u, &planeCount, 4);
            const uint32_t pFlags = 0x000a01c4u;
            const uint64_t blendType = 1ull;
            const uint64_t scaleCnt = 1ull;
            const uint32_t dims[4] = {1920u, 1080u, 1920u, 1080u};
            const uint32_t fmts = 0x01030003u; // BGRA8 + RGB10A2 + RGBA16F
            const uint32_t filt = 2u;
            for (uint32_t i = 0u; i < planeCount; ++i) {
                uint8_t *e = b + 0x0cu + i * 0x32cu;
                memcpy(e + 0x00u, &pFlags, 4);
                memcpy(e + 0x04u, &blendType, 8);
                memcpy(e + 0x1cu, &scaleCnt, 8);
                memcpy(e + 0x24u, dims, 16);
                memcpy(e + 0x34u, &fmts, 4);
                memcpy(e + 0x38u, &filt, 4);
                memcpy(e + 0x1a4u, &scaleCnt, 8);
                memcpy(e + 0x1acu, dims, 16);
                memcpy(e + 0x1bcu, &fmts, 4);
                memcpy(e + 0x1c0u, &filt, 4);
            }
            *outLen = 0x196cu;
            return kIOReturnSuccess;
        }
        setProperty("IntelGtAGDCLast711UnsupportedCap", capType, 32);
        return kIOReturnUnsupported;
    }

    // 0x988: kAGDCGetStreamConfig (36 bytes = 0x24)
    if (attribute == 0x988u) {
        if (!inBuf || inLen < 4u || !outBuf || !outLen || *outLen < 0x24u) return kIOReturnBadArgument;
        if ((fSeenMask & 16u) == 0u) { fSeenMask |= 16u; setProperty("IntelGtAGDCSeenMask", fSeenMask, 32); }
        uint32_t port = 0u;
        memcpy(&port, inBuf, 4);
        auto *b = reinterpret_cast<uint8_t *>(outBuf);
        bzero(b, 0x24u);
        memcpy(b + 0x00u, &port, 4);
        *outLen = 0x24u;
        return kIOReturnSuccess;
    }

    if (attribute != fLastUnsupportedAttr) {
        fLastUnsupportedAttr = attribute;
        setProperty("IntelGtAGDCLastUnsupportedAttr", attribute, 32);
        setProperty("IntelGtAGDCLastUnsupportedInLen", static_cast<uint64_t>(inLen), 32);
        setProperty("IntelGtAGDCLastUnsupportedOutLen", outLen ? static_cast<uint64_t>(*outLen) : 0ull, 32);
    }
    return kIOReturnUnsupported;
}

class IntelGtNativeAccelerator final : public IOAccelerator {
    OSDeclareDefaultStructors(IntelGtNativeAccelerator)
private:
    IntelGtAGDCControl *fAgdc = nullptr;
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
    // publish AppleGraphicsDeviceControl child only when explicitly requested so normal
    // login-safe macOS boots never enter CoreDisplay/IOPresentment AGDC bringup unexpectedly.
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
    } else {
        setProperty("IntelGtAGDCAttached", kOSBooleanFalse);
    }
    return true;
}

void IntelGtNativeAccelerator::stop(IOService *provider) {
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
