// SPDX-License-Identifier: MIT
#include <IOKit/graphics/IOAccelerator.h>

class IntelGtAcceleratorBridge final : public IOAccelerator {
    OSDeclareDefaultStructors(IntelGtAcceleratorBridge)
public:
    bool start(IOService *provider) override;
    IOReturn newUserClient(task_t task, void *securityID, UInt32 type,
                          OSDictionary *properties, IOUserClient **handler) override;
};

OSDefineMetaClassAndStructors(IntelGtAcceleratorBridge, IOAccelerator)

bool IntelGtAcceleratorBridge::start(IOService *provider) {
    if (!provider || !provider->metaCast("IntelGtBringup") ||
        provider->getProperty("GTRcsComputeClientRequested") != kOSBooleanTrue ||
        !IOAccelerator::start(provider)) {
        return false;
    }
    setProperty("IntelGtBridgeABI", 1u, 32);
    registerService();
    return true;
}

IOReturn IntelGtAcceleratorBridge::newUserClient(task_t task, void *securityID,
                                                UInt32 type, OSDictionary *properties,
                                                IOUserClient **handler) {
    if (!handler) return kIOReturnBadArgument;
    *handler = nullptr;
    // Route only the driver's existing compute client. Its administrator
    // check, queue lock, limits, and ownership stay on the backend.
    if (type != 0u) return kIOReturnUnsupported;
    IOService *provider = getProvider();
    if (isInactive() || !provider || provider->isInactive()) return kIOReturnNotReady;
    return provider->newUserClient(task, securityID, type, properties, handler);
}
