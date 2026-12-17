// SPDX-License-Identifier: MIT
#ifndef IntelGtBlitUserClient_hpp
#define IntelGtBlitUserClient_hpp
#include <IOKit/IOUserClient.h>
#include <IOKit/IOLocks.h>
#include "IntelGtClientSurfaces.hpp"
class IntelGtBringup;
class IntelGtBlitUserClient : public IOUserClient {
    OSDeclareDefaultStructors(IntelGtBlitUserClient)
public:
    bool initWithTask(task_t task, void *securityID, UInt32 type,
                      OSDictionary *properties) override;
    bool start(IOService *provider) override;
    void free(void) override;
    IOReturn clientClose(void) override;
    // The shadow back buffer (IGGT_BACKBUFFER_MEMORY_TYPE), for the connection
    // that opened it only.
    IOReturn clientMemoryForType(UInt32 type, IOOptionBits *options,
                                 IOMemoryDescriptor **memory) override;
    IOReturn externalMethod(UInt32 selector, IOExternalMethodArguments *arguments,
                            IOExternalMethodDispatch *dispatch = nullptr,
                            OSObject *target = nullptr, void *reference = nullptr) override;
private:
    IOReturn dispatchMethod(UInt32 selector, IOExternalMethodArguments *arguments);
    IOReturn releaseOwnedSurface(UInt64 handle);
    IOReturn closeSurfaces(void);
    IOReturn closeOwnedBackbuffer(void);
    bool fOwnsBackbuffer;
    IntelGtBringup *fOwner;
    IOLock *fCallLock;
    IGGtClientSurfaces fSurfaces;
};
#endif
