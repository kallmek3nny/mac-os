// SPDX-License-Identifier: MIT
// Shipping Apple IOKit IOUserClient Session & ExternalMethod Adapter for GA107
// (RTX 3050 Mobile) bridging IOExternalMethodArguments, IOLock serialization,
// clientHasPrivilege(kIOClientPrivilegeAdministrator), clientMemoryForType,
// idempotent clientClose/clientDied, and S3/S4 sleep quiesce directly into
// NVGa107UserClientBridge::handleFullMethod (all 18 selectors 0..17).
//
// Zero raw MMIO writes; zero C++ heap new/delete; compiles cleanly against
// Apple Kernel.framework headers AND tests/kextshim/IOKit/IOUserClient.h.

#ifndef NV_GA107_USER_CLIENT_SHELL_HPP
#define NV_GA107_USER_CLIENT_SHELL_HPP

#include <IOKit/IOLocks.h>
#include <IOKit/IOUserClient.h>
#include <IOKit/pci/IOPCIDevice.h>

#include "NVGa107MappedDma.hpp"

static inline IOReturn nvGa107UcStatusToIOReturn(NVGa107UcStatus st)
{
    switch (st) {
    case NV_GA107_UC_OK:           return kIOReturnSuccess;
    case NV_GA107_UC_ERR_SELECTOR: return kIOReturnUnsupported;
    case NV_GA107_UC_ERR_SIZE:
    case NV_GA107_UC_ERR_ARGUMENT:
    case NV_GA107_UC_ERR_RESERVED: return kIOReturnBadArgument;
    case NV_GA107_UC_ERR_DISABLED: return kIOReturnNotPermitted;
    case NV_GA107_UC_ERR_RUNTIME:  return kIOReturnIOError;
    default:                       return kIOReturnError;
    }
}

class NVGa107UserClientSession {
public:
    NVGa107UserClientSession() = default;
    NVGa107UserClientSession(const NVGa107UserClientSession &) = delete;
    NVGa107UserClientSession &operator=(const NVGa107UserClientSession &) = delete;

    // For IOUserClient::initWithTask(owningTask, securityToken, type, properties).
    bool initWithTask(task_t owningTask, void *securityToken, UInt32 type)
    {
        if (fLock || !owningTask || type != 0u) return false;
        fLock = IOLockAlloc();
        if (!fLock) return false;
        fOwningTask = owningTask;
        fCallerMayWrite =
            (IOUserClient::clientHasPrivilege(securityToken, kIOClientPrivilegeAdministrator) ==
             kIOReturnSuccess);
        fClosed = false;
        fBound = false;
        return true;
    }

    // For IOUserClient::start(provider): retains IOPCIDevice provider & binds
    // the kernel-owned 18-selector runtime dispatch context.
    bool bindProvider(
        IOPCIDevice *pci,
        const NVGa107UcFullDispatchContext610 *fullCtx,
        NVGa107UcBridgeWorkspace *ws)
    {
        if (!fLock || !pci || !fullCtx || !fullCtx->ext.base.rt || !ws) return false;
        IOLockLock(fLock);
        if (fBound || fClosed) {
            IOLockUnlock(fLock);
            return false;
        }
        pci->retain();
        fPCI = pci;
        fFullCtx = fullCtx;
        fV2Ctx = nullptr;
        fV3Ctx = nullptr;
        fOrch = nullptr;
        fWs = ws;
        fBound = true;
        IOLockUnlock(fLock);
        return true;
    }

    // For IOUserClient::start(provider) with full 24-selector (0..23) V2 ABI!
    bool bindProviderV2(
        IOPCIDevice *pci,
        const NVGa107UcV2DispatchContext610 *v2Ctx,
        NVGa107UcBridgeWorkspace *ws)
    {
        if (!fLock || !pci || !v2Ctx || !v2Ctx->full.ext.base.rt || !ws) return false;
        IOLockLock(fLock);
        if (fBound || fClosed) {
            IOLockUnlock(fLock);
            return false;
        }
        pci->retain();
        fPCI = pci;
        fFullCtx = &v2Ctx->full;
        fV2Ctx = v2Ctx;
        fV3Ctx = nullptr;
        fOrch = nullptr;
        fWs = ws;
        fBound = true;
        IOLockUnlock(fLock);
        return true;
    }

    // For IOUserClient::start(provider) with complete 32-selector (0..31) V3 ABI
    // & optional NVGa107BootOrchestrator610 lifecycle supervisor!
    bool bindProviderV3(
        IOPCIDevice *pci,
        const NVGa107UcV3DispatchContext610 *v3Ctx,
        NVGa107UcBridgeWorkspace *ws,
        NVGa107BootOrchestrator610 *optOrch = nullptr)
    {
        if (!fLock || !pci || !v3Ctx || !v3Ctx->v2.full.ext.base.rt || !ws) return false;
        IOLockLock(fLock);
        if (fBound || fClosed) {
            IOLockUnlock(fLock);
            return false;
        }
        pci->retain();
        fPCI = pci;
        fFullCtx = &v3Ctx->v2.full;
        fV2Ctx = &v3Ctx->v2;
        fV3Ctx = v3Ctx;
        fOrch = optOrch;
        fWs = ws;
        fBound = true;
        IOLockUnlock(fLock);
        return true;
    }

    // For IOUserClient::externalMethod(selector, arguments, ...):
    // Enforces pure fixed-width struct ABI (zero scalars, zero descriptors),
    // intersects privilege with kernel write policy, serializes via IOLock,
    // and dispatches all 18 (0..17) or 24 (0..23) selectors.
    IOReturn externalMethod(UInt32 selector, IOExternalMethodArguments *args)
    {
        if (!args) return kIOReturnBadArgument;
        if (args->scalarInputCount != 0u || args->scalarOutputCount != 0u)
            return kIOReturnBadArgument;
        if (args->structureInputDescriptor != nullptr ||
            args->structureOutputDescriptor != nullptr)
            return kIOReturnUnsupported;
        if (!fLock) return kIOReturnNotReady;

        IOLockLock(fLock);
        if (!fBound || fClosed || !fPCI || !fFullCtx || !fWs) {
            IOLockUnlock(fLock);
            return kIOReturnNotReady;
        }

        NVGa107UcStatus st = NV_GA107_UC_ERR_ARGUMENT;
        if (fV3Ctx) {
            NVGa107UcV3DispatchContext610 localV3 = *fV3Ctx;
            localV3.v2.full.ext.base.callerMayWrite =
                fCallerMayWrite && fV3Ctx->v2.full.ext.base.callerMayWrite;
            st = fBridge.handleV3Method(
                fPCI, &localV3, fOrch, fWs, selector,
                args->structureInput, args->structureInputSize,
                args->structureOutput, args->structureOutputSize);
        } else if (fV2Ctx) {
            NVGa107UcV2DispatchContext610 localV2 = *fV2Ctx;
            localV2.full.ext.base.callerMayWrite =
                fCallerMayWrite && fV2Ctx->full.ext.base.callerMayWrite;
            st = fBridge.handleV2Method(
                fPCI, &localV2, fWs, selector,
                args->structureInput, args->structureInputSize,
                args->structureOutput, args->structureOutputSize);
        } else {
            NVGa107UcFullDispatchContext610 localCtx = *fFullCtx;
            localCtx.ext.base.callerMayWrite =
                fCallerMayWrite && fFullCtx->ext.base.callerMayWrite;
            st = fBridge.handleFullMethod(
                fPCI, &localCtx, fWs, selector,
                args->structureInput, args->structureInputSize,
                args->structureOutput, args->structureOutputSize);
        }
        IOLockUnlock(fLock);
        return nvGa107UcStatusToIOReturn(st);
    }

    // For IOUserClient::clientMemoryForType(type = slot, options, memory).
    IOReturn clientMemoryForType(UInt32 type, IOOptionBits *options,
                                 IOMemoryDescriptor **memory)
    {
        if (!options || !memory) return kIOReturnBadArgument;
        *options = 0u;
        *memory = nullptr;
        if (!fLock) return kIOReturnNotReady;

        IOLockLock(fLock);
        if (!fBound || fClosed) {
            IOLockUnlock(fLock);
            return kIOReturnNotReady;
        }
        const IOReturn ret = fBridge.retainBufferForClientMap(type, memory);
        IOLockUnlock(fLock);
        return ret;
    }

    // For IOUserClient::clientClose() / clientDied() (idempotent!).
    IOReturn closeClient(NVGa107RuntimeTeardownReport610 *reportOut)
    {
        if (!reportOut) return kIOReturnBadArgument;
        *reportOut = {};
        if (!fLock) return kIOReturnSuccess;

        IOLockLock(fLock);
        if (fClosed || !fBound || !fFullCtx) {
            fClosed = true;
            IOLockUnlock(fLock);
            return kIOReturnSuccess;
        }
        fClosed = true;
        const IOReturn ret = fBridge.closeClientAndTeardown(&fFullCtx->ext.base, reportOut);
        IOLockUnlock(fLock);
        return ret;
    }

    // For IOService::stop() / setPowerState(S3/S4/GC6).
    IOReturn quiesceForSleep(
        NVAmpere3dChannelState610 *opt3dChannel,
        const NVGspCeSubmitState610 *opt3dSubmit,
        const NVGa107IntrIo610 *bar0Io,
        const NVGa107QuiesceBudget610 *qBudget,
        NVGa107UnloadMode610 mode,
        const NVGa107BootObligations *currentBootOb,
        NVGa107QuiesceResult610 *quiesceOut)
    {
        if (!quiesceOut) return kIOReturnBadArgument;
        *quiesceOut = {};
        if (!fLock) return kIOReturnNotReady;

        IOLockLock(fLock);
        if (!fBound || !fFullCtx) {
            IOLockUnlock(fLock);
            return kIOReturnNotReady;
        }
        fClosed = true;
        const IOReturn ret = fBridge.quiesceForSleepOrUnload(
            &fFullCtx->ext, opt3dChannel, opt3dSubmit, bar0Io, qBudget,
            mode, currentBootOb, quiesceOut);
        IOLockUnlock(fLock);
        return ret;
    }

    // For IOUserClient::stop() / free(): releases retained provider and IOLock.
    void releaseSession()
    {
        IOPCIDevice *pci = nullptr;
        IOLock *lock = fLock;
        if (lock) {
            IOLockLock(lock);
            fClosed = true;
            fBound = false;
            pci = fPCI;
            fPCI = nullptr;
            fFullCtx = nullptr;
            fV2Ctx = nullptr;
            fV3Ctx = nullptr;
            fOrch = nullptr;
            fWs = nullptr;
            fLock = nullptr;
            IOLockUnlock(lock);
            IOLockFree(lock);
        }
        if (pci) pci->release();
        fOwningTask = nullptr;
        fCallerMayWrite = false;
    }

    bool callerMayWrite() const { return fCallerMayWrite; }
    bool isBound() const { return fBound; }
    bool isClosed() const { return fClosed; }
    NVGa107UserClientBridge &bridge() { return fBridge; }
    const NVGa107UserClientBridge &bridge() const { return fBridge; }

private:
    IOLock *fLock = nullptr;
    task_t fOwningTask = nullptr;
    IOPCIDevice *fPCI = nullptr;
    const NVGa107UcFullDispatchContext610 *fFullCtx = nullptr;
    const NVGa107UcV2DispatchContext610 *fV2Ctx = nullptr;
    const NVGa107UcV3DispatchContext610 *fV3Ctx = nullptr;
    NVGa107BootOrchestrator610 *fOrch = nullptr;
    NVGa107UcBridgeWorkspace *fWs = nullptr;
    bool fCallerMayWrite = false;
    bool fBound = false;
    bool fClosed = false;
    NVGa107UserClientBridge fBridge;
};

#endif // NV_GA107_USER_CLIENT_SHELL_HPP
