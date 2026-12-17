// SPDX-License-Identifier: MIT
// OpenCore-injectable IOAccelerator bridge for Tiger Lake System-Wide Full Metal.
// Matches IntelGtBringup ONLY when GTRcsFullMetalMultiClient=true (iggt-full-metal-multi=1).
#include <IOKit/graphics/IOAccelerator.h>

class IntelGtAccelBridgeFull final : public IOAccelerator {
    OSDeclareDefaultStructors(IntelGtAccelBridgeFull)
public:
    bool start(IOService *provider) override;
    IOReturn newUserClient(task_t task, void *securityID, UInt32 type,
                           OSDictionary *properties, IOUserClient **handler) override;
};

OSDefineMetaClassAndStructors(IntelGtAccelBridgeFull, IOAccelerator)

bool IntelGtAccelBridgeFull::start(IOService *provider) {
    if (!provider || !provider->metaCast("IntelGtBringup") ||
        provider->getProperty("GTRcsFullMetalMultiClient") != kOSBooleanTrue ||
        provider->getProperty("GTRcsFullMetalSupported") != kOSBooleanTrue ||
        !IOAccelerator::start(provider)) {
        return false;
    }
    setProperty("IntelGtBridgeABI", 2u, 32);
    setProperty("MetalPluginName", "IntelGtMetalDevice");
    setProperty("MetalPluginClassName", "IntelGtMetalDevice");
    setProperty("IOGLBundleName", "");
    setProperty("IOClass", "IntelGtAccelBridgeFull");
    registerService();
    return true;
}

IOReturn IntelGtAccelBridgeFull::newUserClient(task_t task, void *securityID,
                                               UInt32 type, OSDictionary *properties,
                                               IOUserClient **handler) {
    if (!handler) return kIOReturnBadArgument;
    *handler = nullptr;
    if (type != 0u) return kIOReturnUnsupported;
    IOService *provider = getProvider();
    if (isInactive() || !provider || provider->isInactive()) return kIOReturnNotReady;
    return provider->newUserClient(task, securityID, type, properties, handler);
}
