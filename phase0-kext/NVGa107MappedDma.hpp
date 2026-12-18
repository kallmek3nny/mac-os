// SPDX-License-Identifier: MIT
#ifndef NV_GA107_MAPPED_DMA_HPP
#define NV_GA107_MAPPED_DMA_HPP

#include <IOKit/IOBufferMemoryDescriptor.h>
#include <IOKit/IODMACommand.h>
#include <IOKit/IOMapper.h>
#include <IOKit/pci/IOPCIDevice.h>
#include <mach/task.h>

#include "NVGa107BootBacking.hpp"
#include "NVGa107PowerQuiesce610.hpp"
#include "NVGa107UserClientExt610.hpp"
#include "NVGa107UserClientFull610.hpp"
#include "NVGa107UserClientTransport.hpp"
#include "NVGa107IokitBootOrchestrator610.hpp"

// Owns one kernel buffer and its GA107 device-domain mapping. Serialize calls
// and call release() once the device can no longer access the allocation.
class NVGa107MappedDma {
public:
    NVGa107MappedDma() = default;
    NVGa107MappedDma(const NVGa107MappedDma &) = delete;
    NVGa107MappedDma &operator=(const NVGa107MappedDma &) = delete;

    IOReturn allocate(vm_size_t bytes, UInt32 alignment)
    {
        if (fBacking)
            return kIOReturnNotPermitted;
        if (!bytes || !alignment || (alignment & (alignment - 1u)))
            return kIOReturnBadArgument;

        fBacking = IOBufferMemoryDescriptor::inTaskWithOptions(
            kernel_task, kIODirectionInOut, bytes, alignment);
        if (!fBacking)
            return kIOReturnNoMemory;
        if (fBacking->getLength() != bytes || fBacking->getCapacity() < bytes ||
            !cpuBytes()) {
            release();
            return kIOReturnNotReady;
        }
        fBytes = bytes;
        fAlignment = alignment;
        return kIOReturnSuccess;
    }

    // Callers can fill cpuBytes() before binding. Once mapping starts, a
    // failed mapper, bind or segment check releases the entire allocation.
    IOReturn map(IOPCIDevice *device)
    {
        if (fDMA)
            return kIOReturnNotPermitted;
        if (!fBacking || !device)
            return kIOReturnBadArgument;

        IOMapper *mapper = IOMapper::copyMapperForDevice(device);
        if (!mapper) {
            release();
            return kIOReturnNoDevice;
        }
        IODMACommand *dma = IODMACommand::withSpecification(
            &IODMACommand::OutputHost64, 64, fBytes, IODMACommand::kMapped,
            fBytes, fAlignment, mapper);
        mapper->release();
        if (!dma) {
            release();
            return kIOReturnNoMemory;
        }

        // Auto-prepare rolls back the descriptor binding on failure.
        const IOReturn bind = dma->setMemoryDescriptor(fBacking, true);
        if (bind != kIOReturnSuccess) {
            dma->release();
            release();
            return bind;
        }
        fDMA = dma;

        IODMACommand::Segment64 segments[2] = {};
        UInt64 offset = 0;
        UInt32 count = 2;
        const IOReturn result = dma->gen64IOVMSegments(&offset, segments, &count);
        const UInt64 address = segments[0].fIOVMAddr;
        if (result != kIOReturnSuccess || count != 1 || offset != fBytes ||
            segments[0].fLength != fBytes || !address ||
            (address & (fAlignment - 1u)) || address > ~0ull - (fBytes - 1ull)) {
            release();
            return result == kIOReturnSuccess ? kIOReturnIOError : result;
        }
        fAddress = address;
        return kIOReturnSuccess;
    }

    // Borrowed from the bound descriptor (or its backing before map()).
    // The pointer expires when the allocation is released.
    UInt8 *cpuBytes() const
    {
        return fBacking ? static_cast<UInt8 *>(fBacking->getBytesNoCopy()) : nullptr;
    }
    vm_size_t allocationBytes() const { return fBytes; }
    UInt64 iovmAddress() const { return fAddress; }
    IOBufferMemoryDescriptor *backingDescriptor() const { return fBacking; }

    IOReturn synchronize(IODirection direction)
    {
        if (!fDMA)
            return kIOReturnNotReady;
        if (direction != kIODirectionIn && direction != kIODirectionOut)
            return kIOReturnBadArgument;
        return fDMA->synchronize(direction);
    }

    void release()
    {
        IODMACommand *dma = fDMA;
        IOBufferMemoryDescriptor *backing = fBacking;
        fDMA = nullptr;
        fBacking = nullptr;
        fAddress = 0;
        fBytes = 0;
        fAlignment = 0;

        if (dma) {
            dma->clearMemoryDescriptor();
            dma->release();
        }
        if (backing)
            backing->release();
    }

private:
    IOBufferMemoryDescriptor *fBacking = nullptr;
    IODMACommand *fDMA = nullptr;
    vm_size_t fBytes = 0;
    UInt64 fAddress = 0;
    UInt32 fAlignment = 0;
};

// Owns one noncontiguous 4 KiB-page-aligned kernel buffer and flattens its
// GA107 IOMMU device-domain segments into exact 4 KiB IOVA pages (for Radix3
// and GSP-RM shared queue backing). Mirrors NVGa107MappedDma's rollback and
// ownership discipline with zero heap allocations beyond IOBufferMemoryDescriptor.
class NVGa107PagedDma {
public:
    static constexpr UInt32 kPageBytes = 4096u;
    static constexpr UInt32 kSegmentBatch = 32u;

    NVGa107PagedDma() = default;
    NVGa107PagedDma(const NVGa107PagedDma &) = delete;
    NVGa107PagedDma &operator=(const NVGa107PagedDma &) = delete;

    IOReturn allocate(vm_size_t bytes)
    {
        if (fBacking)
            return kIOReturnNotPermitted;
        if (!bytes || (bytes & (kPageBytes - 1u)) != 0u)
            return kIOReturnBadArgument;

        fBacking = IOBufferMemoryDescriptor::inTaskWithOptions(
            kernel_task, kIODirectionInOut, bytes, kPageBytes);
        if (!fBacking)
            return kIOReturnNoMemory;
        if (fBacking->getLength() != bytes || fBacking->getCapacity() < bytes ||
            !cpuBytes()) {
            release();
            return kIOReturnNotReady;
        }
        fBytes = bytes;
        return kIOReturnSuccess;
    }

    IOReturn map(IOPCIDevice *device, UInt64 *pagesOut, UInt32 maxPages, UInt32 *pageCountOut)
    {
        if (fDMA)
            return kIOReturnNotPermitted;
        if (!fBacking || !device || !pagesOut || !pageCountOut)
            return kIOReturnBadArgument;
        const UInt64 needed64 = static_cast<UInt64>(fBytes) / kPageBytes;
        if (!needed64 || needed64 > maxPages) {
            release();
            return kIOReturnBadArgument;
        }

        IOMapper *mapper = IOMapper::copyMapperForDevice(device);
        if (!mapper) {
            release();
            return kIOReturnNoDevice;
        }
        IODMACommand *dma = IODMACommand::withSpecification(
            &IODMACommand::OutputHost64, 64, fBytes, IODMACommand::kMapped,
            fBytes, kPageBytes, mapper);
        mapper->release();
        if (!dma) {
            release();
            return kIOReturnNoMemory;
        }

        const IOReturn bind = dma->setMemoryDescriptor(fBacking, true);
        if (bind != kIOReturnSuccess) {
            dma->release();
            release();
            return bind;
        }
        fDMA = dma;

        UInt64 offset = 0;
        UInt32 writtenPages = 0;
        while (offset < fBytes) {
            IODMACommand::Segment64 segments[kSegmentBatch] = {};
            UInt32 count = kSegmentBatch;
            const UInt64 prevOffset = offset;
            const IOReturn result = dma->gen64IOVMSegments(&offset, segments, &count);
            if (result != kIOReturnSuccess || !count || offset <= prevOffset || offset > fBytes) {
                release();
                return result == kIOReturnSuccess ? kIOReturnIOError : result;
            }
            for (UInt32 i = 0; i < count; ++i) {
                const UInt64 addr = segments[i].fIOVMAddr;
                const UInt64 len = segments[i].fLength;
                if (!addr || !len || ((addr | len) & (kPageBytes - 1u)) != 0ull ||
                    len - 1ull > ~0ull - addr) {
                    release();
                    return kIOReturnIOError;
                }
                const UInt64 segPages = len / kPageBytes;
                if (segPages > static_cast<UInt64>(maxPages - writtenPages)) {
                    release();
                    return kIOReturnIOError;
                }
                for (UInt64 p = 0; p < segPages; ++p)
                    pagesOut[writtenPages++] = addr + p * kPageBytes;
            }
        }
        if (offset != fBytes || static_cast<UInt64>(writtenPages) != needed64) {
            release();
            return kIOReturnIOError;
        }
        *pageCountOut = writtenPages;
        return kIOReturnSuccess;
    }

    UInt8 *cpuBytes() const
    {
        return fBacking ? static_cast<UInt8 *>(fBacking->getBytesNoCopy()) : nullptr;
    }
    vm_size_t allocationBytes() const { return fBytes; }
    IOBufferMemoryDescriptor *backingDescriptor() const { return fBacking; }

    IOReturn synchronize(IODirection direction)
    {
        if (!fDMA)
            return kIOReturnNotReady;
        if (direction != kIODirectionIn && direction != kIODirectionOut)
            return kIOReturnBadArgument;
        return fDMA->synchronize(direction);
    }

    void release()
    {
        IODMACommand *dma = fDMA;
        IOBufferMemoryDescriptor *backing = fBacking;
        fDMA = nullptr;
        fBacking = nullptr;
        fBytes = 0;

        if (dma) {
            dma->clearMemoryDescriptor();
            dma->release();
        }
        if (backing)
            backing->release();
    }

private:
    IOBufferMemoryDescriptor *fBacking = nullptr;
    IODMACommand *fDMA = nullptr;
    vm_size_t fBytes = 0;
};

// Fixed-capacity, zero-heap-allocation IOKit backing pool adapting
// NVGa107MappedDma + NVGa107PagedDma + IOPCIDevice retain/release into
// NVGa107DmaBackingOps for NVGa107BootBacking.hpp.
class NVGa107IokitBackingPool {
public:
    static constexpr UInt32 kContigPoolCount = NV_GA107_BOOT_CONTIGUOUS_SLOTS;
    static constexpr UInt32 kPagedPoolCount = 2u;

    NVGa107IokitBackingPool() = default;
    NVGa107IokitBackingPool(const NVGa107IokitBackingPool &) = delete;
    NVGa107IokitBackingPool &operator=(const NVGa107IokitBackingPool &) = delete;

    NVGa107DmaBackingOps makeOps()
    {
        return {
            &NVGa107IokitBackingPool::retainProviderOp,
            &NVGa107IokitBackingPool::releaseProviderOp,
            &NVGa107IokitBackingPool::allocMapContiguousOp,
            &NVGa107IokitBackingPool::allocMapPagedOp,
            &NVGa107IokitBackingPool::syncOutOp,
            &NVGa107IokitBackingPool::releaseMappingOp,
            this
        };
    }

private:
    struct ContigEntry {
        NVGa107MappedDma dma;
        bool inUse = false;
    };
    struct PagedEntry {
        NVGa107PagedDma dma;
        bool inUse = false;
    };

    ContigEntry fContig[kContigPoolCount];
    PagedEntry fPaged[kPagedPoolCount];

    static NVU32 retainProviderOp(void *, void *provider)
    {
        IOPCIDevice *pci = static_cast<IOPCIDevice *>(provider);
        if (!pci) return 1u;
        pci->retain();
        return 0u;
    }

    static void releaseProviderOp(void *, void *provider)
    {
        IOPCIDevice *pci = static_cast<IOPCIDevice *>(provider);
        if (pci) pci->release();
    }

    static NVU32 allocMapContiguousOp(void *ctx, void *provider, NVGspWprU64 bytes,
                                      NVU32 alignment, void **handleOut,
                                      unsigned char **cpuOut, NVGspWprU64 *iovaOut)
    {
        NVGa107IokitBackingPool *self = static_cast<NVGa107IokitBackingPool *>(ctx);
        IOPCIDevice *pci = static_cast<IOPCIDevice *>(provider);
        if (!self || !pci || !handleOut || !cpuOut || !iovaOut) return 1u;

        for (UInt32 i = 0; i < kContigPoolCount; ++i) {
            if (self->fContig[i].inUse) continue;
            if (self->fContig[i].dma.allocate(static_cast<vm_size_t>(bytes), alignment) != kIOReturnSuccess)
                return 2u;
            if (self->fContig[i].dma.map(pci) != kIOReturnSuccess)
                return 3u;
            self->fContig[i].inUse = true;
            *handleOut = &self->fContig[i];
            *cpuOut = self->fContig[i].dma.cpuBytes();
            *iovaOut = self->fContig[i].dma.iovmAddress();
            return 0u;
        }
        return 4u;
    }

    static NVU32 allocMapPagedOp(void *ctx, void *provider, NVGspWprU64 bytes,
                                 NVU32 maxPages, void **handleOut,
                                 unsigned char **cpuOut, NVGspWprU64 *pagesOut,
                                 NVU32 *pageCountOut)
    {
        NVGa107IokitBackingPool *self = static_cast<NVGa107IokitBackingPool *>(ctx);
        IOPCIDevice *pci = static_cast<IOPCIDevice *>(provider);
        if (!self || !pci || !handleOut || !cpuOut || !pagesOut || !pageCountOut) return 1u;

        for (UInt32 i = 0; i < kPagedPoolCount; ++i) {
            if (self->fPaged[i].inUse) continue;
            if (self->fPaged[i].dma.allocate(static_cast<vm_size_t>(bytes)) != kIOReturnSuccess)
                return 2u;
            UInt32 count = 0;
            if (self->fPaged[i].dma.map(pci, reinterpret_cast<UInt64 *>(pagesOut),
                                        maxPages, &count) != kIOReturnSuccess)
                return 3u;
            self->fPaged[i].inUse = true;
            *handleOut = &self->fPaged[i];
            *cpuOut = self->fPaged[i].dma.cpuBytes();
            *pageCountOut = count;
            return 0u;
        }
        return 4u;
    }

    static NVU32 syncOutOp(void *ctx, void *handle)
    {
        NVGa107IokitBackingPool *self = static_cast<NVGa107IokitBackingPool *>(ctx);
        if (!self || !handle) return 1u;
        for (UInt32 i = 0; i < kContigPoolCount; ++i) {
            if (&self->fContig[i] == handle && self->fContig[i].inUse)
                return self->fContig[i].dma.synchronize(kIODirectionOut) == kIOReturnSuccess ? 0u : 2u;
        }
        for (UInt32 i = 0; i < kPagedPoolCount; ++i) {
            if (&self->fPaged[i] == handle && self->fPaged[i].inUse)
                return self->fPaged[i].dma.synchronize(kIODirectionOut) == kIOReturnSuccess ? 0u : 2u;
        }
        return 3u;
    }

    static void releaseMappingOp(void *ctx, void *handle)
    {
        NVGa107IokitBackingPool *self = static_cast<NVGa107IokitBackingPool *>(ctx);
        if (!self || !handle) return;
        for (UInt32 i = 0; i < kContigPoolCount; ++i) {
            if (&self->fContig[i] == handle && self->fContig[i].inUse) {
                self->fContig[i].inUse = false;
                self->fContig[i].dma.release();
                return;
            }
        }
        for (UInt32 i = 0; i < kPagedPoolCount; ++i) {
            if (&self->fPaged[i] == handle && self->fPaged[i].inUse) {
                self->fPaged[i].inUse = false;
                self->fPaged[i].dma.release();
                return;
            }
        }
    }
};

// Off-stack workspace for NVGa107UserClientBridge::handleExternalMethod
// (holds flattened 4 KiB IOVA pages and serialized ALLOC_MEMORY RPC payload
// up to 16 MiB per client buffer without heap or large kernel stack frames).
struct NVGa107UcBridgeWorkspace {
    static constexpr UInt32 kMaxBufferPages = 4096u; // 16 MiB max per client buffer
    static constexpr UInt32 kAllocReqCapacity =
        NV_GSP_RM_ALLOC_MEMORY_HDR_BYTES + kMaxBufferPages * 8u;
    NVGspWprU64 pages[kMaxBufferPages];
    unsigned char allocReqBuf[kAllocReqCapacity];
};

// Concrete IOKit UserClient kernel bridge pairing NVGa107MappedDma /
// NVGa107PagedDma (32 zero-heap slots) with NVGa107UserClientTransport.hpp and
// NVGa107GpuRuntime610.hpp:
//   - Allocates kernel-owned IOMMU-mapped sysmem for SEL_REGISTER_BUFFER
//     (userspace never supplies raw physical addresses).
//   - Retains IOBufferMemoryDescriptor for IOUserClient::clientMemoryForType.
//   - Synchronizes host DMA caches (kIODirectionOut / kIODirectionIn) around
//     COPY_BUFFERS, INIT_COMPUTE, and DISPATCH_COMPUTE.
//   - Keeps quarantined IOKit DMA backing pinned across clientClose() teardown
//     so stalled hardware DMA can never hit freed memory.
class NVGa107UserClientBridge {
public:
    static constexpr UInt32 kMaxSlots = NV_GA107_RUNTIME_MAX_BUFFERS;
    static constexpr UInt64 kMaxClientBufferBytes =
        static_cast<UInt64>(NVGa107UcBridgeWorkspace::kMaxBufferPages) * 4096ull;

    NVGa107UserClientBridge() = default;
    NVGa107UserClientBridge(const NVGa107UserClientBridge &) = delete;
    NVGa107UserClientBridge &operator=(const NVGa107UserClientBridge &) = delete;

    NVGa107UcStatus handleExternalMethod(
        IOPCIDevice *pci,
        const NVGa107UcDispatchContext610 *ctx,
        NVGa107UcBridgeWorkspace *ws,
        NVU32 selector,
        const void *inBuf, NVU32 inBytes,
        void *outBuf, NVU32 outBytes)
    {
        if (!ctx || !ctx->rt) return NV_GA107_UC_ERR_ARGUMENT;
        const auto valid = nvGa107UcValidateCall(
            selector, inBuf, inBytes, outBuf, outBytes, ctx->callerMayWrite, nullptr);
        if (valid != NV_GA107_UC_OK) return valid;

        if (selector == NV_GA107_UC_SEL_REGISTER_BUFFER)
            return handleRegisterBuffer(pci, ctx, ws,
                static_cast<const NVGa107UcRegisterBufferIn *>(inBuf),
                static_cast<NVGa107UcRegisterBufferOut *>(outBuf));

        if (selector == NV_GA107_UC_SEL_UNREGISTER_BUFFER)
            return handleUnregisterBuffer(ctx,
                static_cast<const NVGa107UcUnregisterBufferIn *>(inBuf),
                static_cast<NVGa107UcSimpleOut *>(outBuf));

        if (selector == NV_GA107_UC_SEL_COPY_BUFFERS) {
            const auto *in = static_cast<const NVGa107UcCopyBuffersIn *>(inBuf);
            if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
            if (!syncSlots(kIODirectionOut, in->srcSlot, in->pushSlot, in->fenceSlot, in->dstSlot))
                return NV_GA107_UC_ERR_RUNTIME;
            const auto st = nvGa107UcDispatchRuntimeCall610(ctx, selector, inBuf, inBytes, outBuf, outBytes);
            if (st == NV_GA107_UC_OK)
                syncSlots(kIODirectionIn, in->dstSlot, in->fenceSlot, kMaxSlots, kMaxSlots);
            return st;
        }

        if (selector == NV_GA107_UC_SEL_INIT_COMPUTE) {
            const auto *in = static_cast<const NVGa107UcInitComputeIn *>(inBuf);
            if (in->reserved != 0u) return NV_GA107_UC_ERR_RESERVED;
            if (!syncSlots(kIODirectionOut, in->pushSlot, in->fenceSlot, kMaxSlots, kMaxSlots))
                return NV_GA107_UC_ERR_RUNTIME;
            const auto st = nvGa107UcDispatchRuntimeCall610(ctx, selector, inBuf, inBytes, outBuf, outBytes);
            if (st == NV_GA107_UC_OK)
                syncSlots(kIODirectionIn, in->fenceSlot, kMaxSlots, kMaxSlots, kMaxSlots);
            return st;
        }

        if (selector == NV_GA107_UC_SEL_DISPATCH_COMPUTE) {
            const auto *in = static_cast<const NVGa107UcDispatchComputeIn *>(inBuf);
            if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
            if (!syncSlots(kIODirectionOut, in->qmdSlot, in->pushSlot, in->fenceSlot, kMaxSlots))
                return NV_GA107_UC_ERR_RUNTIME;
            const auto st = nvGa107UcDispatchRuntimeCall610(ctx, selector, inBuf, inBytes, outBuf, outBytes);
            if (st == NV_GA107_UC_OK)
                syncSlots(kIODirectionIn, in->fenceSlot, kMaxSlots, kMaxSlots, kMaxSlots);
            return st;
        }

        return nvGa107UcDispatchRuntimeCall610(ctx, selector, inBuf, inBytes, outBuf, outBytes);
    }

    // Full 14-selector handler (0..7 via handleExternalMethod, 8..13 via
    // NVGa107UserClientExt610 with automatic host DMA cache synchronization).
    NVGa107UcStatus handleExtendedMethod(
        IOPCIDevice *pci,
        const NVGa107UcExtDispatchContext610 *extCtx,
        NVGa107UcBridgeWorkspace *ws,
        NVU32 selector,
        const void *inBuf, NVU32 inBytes,
        void *outBuf, NVU32 outBytes)
    {
        if (!extCtx || !extCtx->base.rt) return NV_GA107_UC_ERR_ARGUMENT;
        if (selector == NV_GA107_UC_SEL_UNREGISTER_BUFFER && extCtx->extState &&
            inBuf && inBytes == sizeof(NVGa107UcUnregisterBufferIn)) {
            const auto *in = static_cast<const NVGa107UcUnregisterBufferIn *>(inBuf);
            if (in->slot < kMaxSlots && extCtx->extState->isVidmemSlot[in->slot])
                return NV_GA107_UC_ERR_ARGUMENT;
        }
        if (selector < NV_GA107_UC_SELECTOR_COUNT) {
            return handleExternalMethod(pci, &extCtx->base, ws, selector,
                                        inBuf, inBytes, outBuf, outBytes);
        }
        const auto valid = nvGa107UcValidateExtCall(
            selector, inBuf, inBytes, outBuf, outBytes, extCtx->base.callerMayWrite);
        if (valid != NV_GA107_UC_OK) return valid;

        if (selector == NV_GA107_UC_SEL_3D_CLEAR) {
            const auto *in = static_cast<const NVGa107Uc3dClearIn *>(inBuf);
            if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
            if (!syncSlots(kIODirectionOut, in->pushSlot, in->fenceSlot, kMaxSlots, kMaxSlots))
                return NV_GA107_UC_ERR_RUNTIME;
            const auto st = nvGa107UcDispatchExtendedCall610(extCtx, selector, inBuf, inBytes, outBuf, outBytes);
            if (st == NV_GA107_UC_OK)
                syncSlots(kIODirectionIn, in->rtSlot, in->fenceSlot, kMaxSlots, kMaxSlots);
            return st;
        }
        if (selector == NV_GA107_UC_SEL_3D_DRAW_INDEXED) {
            const auto *in = static_cast<const NVGa107Uc3dDrawIndexedIn *>(inBuf);
            if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
            if (!syncSlots(kIODirectionOut, in->vbSlot, in->ibSlot, in->pushSlot, in->fenceSlot) ||
                !syncSlots(kIODirectionOut, in->cbVsSlot, in->cbPsSlot, kMaxSlots, kMaxSlots))
                return NV_GA107_UC_ERR_RUNTIME;
            const auto st = nvGa107UcDispatchExtendedCall610(extCtx, selector, inBuf, inBytes, outBuf, outBytes);
            if (st == NV_GA107_UC_OK)
                syncSlots(kIODirectionIn, in->rtSlot, in->fenceSlot, kMaxSlots, kMaxSlots);
            return st;
        }
        if (selector == NV_GA107_UC_SEL_OFFLOAD_TO_INTEL) {
            const auto *in = static_cast<const NVGa107UcOffloadIn *>(inBuf);
            if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
            if (!syncSlots(kIODirectionOut, in->srcSlot, in->pushSlot, in->fenceSlot, kMaxSlots))
                return NV_GA107_UC_ERR_RUNTIME;
            const auto st = nvGa107UcDispatchExtendedCall610(extCtx, selector, inBuf, inBytes, outBuf, outBytes);
            if (st == NV_GA107_UC_OK)
                syncSlots(kIODirectionIn, in->fenceSlot, kMaxSlots, kMaxSlots, kMaxSlots);
            return st;
        }
        return nvGa107UcDispatchExtendedCall610(extCtx, selector, inBuf, inBytes, outBuf, outBytes);
    }

    // Complete 18-selector handler (0..13 via handleExtendedMethod, 14..17 via
    // NVGa107UserClientFull610 with automatic host DMA cache synchronization
    // for shader-driven textured 3D render passes).
    NVGa107UcStatus handleFullMethod(
        IOPCIDevice *pci,
        const NVGa107UcFullDispatchContext610 *fullCtx,
        NVGa107UcBridgeWorkspace *ws,
        NVU32 selector,
        const void *inBuf, NVU32 inBytes,
        void *outBuf, NVU32 outBytes)
    {
        if (!fullCtx || !fullCtx->ext.base.rt) return NV_GA107_UC_ERR_ARGUMENT;
        if (selector < NV_GA107_UC_EXT_SELECTOR_COUNT) {
            return handleExtendedMethod(pci, &fullCtx->ext, ws, selector,
                                        inBuf, inBytes, outBuf, outBytes);
        }
        const auto valid = nvGa107UcValidateFullCall(
            selector, inBuf, inBytes, outBuf, outBytes, fullCtx->ext.base.callerMayWrite);
        if (valid != NV_GA107_UC_OK) return valid;

        if (selector == NV_GA107_UC_SEL_3D_TEXTURED_PASS) {
            const auto *in = static_cast<const NVGa107Uc3dTexturedPassIn *>(inBuf);
            if (in->reserved0 != 0u) return NV_GA107_UC_ERR_RESERVED;
            if (!syncSlots(kIODirectionOut, in->vsSphSlot, in->psSphSlot, in->ticPoolSlot, in->tscPoolSlot) ||
                !syncSlots(kIODirectionOut, in->vsCbSlot, in->psCbSlot, in->vbSlot, in->ibSlot) ||
                !syncSlots(kIODirectionOut, in->pushSlot, in->fenceSlot, kMaxSlots, kMaxSlots))
                return NV_GA107_UC_ERR_RUNTIME;
            const auto st = nvGa107UcDispatchFullCall610(fullCtx, selector, inBuf, inBytes, outBuf, outBytes);
            if (st == NV_GA107_UC_OK)
                syncSlots(kIODirectionIn, in->rtSlot, in->fenceSlot, kMaxSlots, kMaxSlots);
            return st;
        }
        return nvGa107UcDispatchFullCall610(fullCtx, selector, inBuf, inBytes, outBuf, outBytes);
    }

    // Complete 24-selector (0..23) IOUserClient v2 handler: forwards 0..17 through
    // handleFullMethod (preserving DMA sync & buffer ownership checks) while enforcing
    // GC6 sleep blocking and dispatching selectors 18..23 via nvGa107UcDispatchV2Call610.
    NVGa107UcStatus handleV2Method(
        IOPCIDevice *pci,
        const NVGa107UcV2DispatchContext610 *v2Ctx,
        NVGa107UcBridgeWorkspace *ws,
        NVU32 selector,
        const void *inBuf, NVU32 inBytes,
        void *outBuf, NVU32 outBytes)
    {
        if (!v2Ctx || !v2Ctx->full.ext.base.rt) return NV_GA107_UC_ERR_ARGUMENT;
        if (selector < NV_GA107_UC_FULL_SELECTOR_COUNT) {
            if (v2Ctx->gc6State && v2Ctx->gc6State->inGc6) return NV_GA107_UC_ERR_RUNTIME;
            return handleFullMethod(pci, &v2Ctx->full, ws, selector, inBuf, inBytes, outBuf, outBytes);
        }
        return nvGa107UcDispatchV2Call610(v2Ctx, selector, inBuf, inBytes, outBuf, outBytes);
    }

    // Complete 32-selector (0..31) IOUserClient v3 handler: enforces optional
    // NVGa107BootOrchestrator610 lifecycle state, preserves DMA sync/ownership on
    // selectors 0..17, and routes selectors 18..31 through nvGa107UcDispatchV3Call610.
    NVGa107UcStatus handleV3Method(
        IOPCIDevice *pci,
        NVGa107UcV3DispatchContext610 *v3Ctx,
        NVGa107BootOrchestrator610 *optOrch,
        NVGa107UcBridgeWorkspace *ws,
        NVU32 selector,
        const void *inBuf, NVU32 inBytes,
        void *outBuf, NVU32 outBytes)
    {
        if (!v3Ctx || !v3Ctx->v2.full.ext.base.rt) return NV_GA107_UC_ERR_ARGUMENT;
        if (optOrch && optOrch->initialized) {
            const bool readOnlySummary = (selector == NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT ||
                                          selector == NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR ||
                                          selector == NV_GA107_UC_SEL_QUERY_METAL_LIMITS);
            if (optOrch->state == NV_ORCH_STATE_COLD || optOrch->state == NV_ORCH_STATE_STOPPED ||
                optOrch->state == NV_ORCH_STATE_LINK_LOST ||
                (optOrch->state == NV_ORCH_STATE_FAULT_QUARANTINED && !readOnlySummary)) {
                ++optOrch->blockedUcCalls;
                return NV_GA107_UC_ERR_RUNTIME;
            }
            v3Ctx->extendedAudit = &optOrch->auditReport;
            v3Ctx->v2.gc6State = &optOrch->gc6State;
            v3Ctx->v2.anyClientQuarantined = nvGa107SupervisorAnyClientQuarantined610(&optOrch->supervisor);
        }
        NVGa107UcStatus st = NV_GA107_UC_ERR_ARGUMENT;
        if (selector < NV_GA107_UC_FULL_SELECTOR_COUNT) {
            if (v3Ctx->v2.gc6State && v3Ctx->v2.gc6State->inGc6) st = NV_GA107_UC_ERR_RUNTIME;
            else st = handleFullMethod(pci, &v3Ctx->v2.full, ws, selector, inBuf, inBytes, outBuf, outBytes);
        } else {
            st = nvGa107UcDispatchV3Call610(v3Ctx, selector, inBuf, inBytes, outBuf, outBytes);
        }
        if (optOrch && optOrch->initialized) {
            if (st == NV_GA107_UC_OK) ++optOrch->dispatchedUcCalls;
            else ++optOrch->blockedUcCalls;
        }
        return st;
    }

    // For IOService::stop() / setPowerState(sleep): returns all non-quarantined
    // GDDR6 VRAM blocks to extCtx->vram, executes nvGa107GracefulUnloadAndQuiesce610,
    // and releases IOKit DMA backing ONLY for slots freed by runtime teardown!
    IOReturn quiesceForSleepOrUnload(
        const NVGa107UcExtDispatchContext610 *extCtx,
        NVAmpere3dChannelState610 *opt3dChannel,
        const NVGspCeSubmitState610 *opt3dSubmit,
        const NVGa107IntrIo610 *bar0Io,
        const NVGa107QuiesceBudget610 *qBudget,
        NVGa107UnloadMode610 mode,
        const NVGa107BootObligations *currentBootOb,
        NVGa107QuiesceResult610 *quiesceOut)
    {
        if (!extCtx || !extCtx->base.rt || !extCtx->base.rmIo || !extCtx->base.rmTiming ||
            !extCtx->base.rmBudget || !extCtx->base.shared || !extCtx->base.workspace ||
            !bar0Io || !qBudget || !quiesceOut)
            return kIOReturnBadArgument;

        // Free any non-quarantined GDDR6 VRAM slots first so physical blocks return cleanly.
        // Never free GDDR6 backing if 3D, CE, compute, or the GSP session is faulted/quarantined!
        const bool anyQuarantined =
            extCtx->base.rt->session.faulted ||
            extCtx->base.rt->ceSubmit.faulted || extCtx->base.rt->ceSubmit.obligations.quarantineChannel ||
            extCtx->base.rt->computeSubmit.faulted || extCtx->base.rt->computeSubmit.obligations.quarantineChannel ||
            (opt3dSubmit && (opt3dSubmit->faulted || opt3dSubmit->obligations.quarantineChannel));
        if (anyQuarantined && extCtx->extState) {
            for (UInt32 i = 0u; i < kMaxSlots; ++i) {
                if (extCtx->extState->isVidmemSlot[i] && extCtx->base.rt->buffers[i].active)
                    extCtx->base.rt->buffers[i].quarantined = true;
            }
        } else if (!anyQuarantined && extCtx->extState && extCtx->vram &&
                   extCtx->base.rmIo->allowWrites && bar0Io->allowWrites) {
            for (UInt32 idx = kMaxSlots; idx > 0u; --idx) {
                const UInt32 i = idx - 1u;
                if (!extCtx->extState->isVidmemSlot[i] || !extCtx->base.rt->buffers[i].active ||
                    extCtx->base.rt->buffers[i].quarantined) continue;
                NVGspRmTeardown610Result td = {};
                if (nvGa107RuntimeFreeVidmem610(
                        extCtx->base.rt, extCtx->vram, extCtx->base.rmIo, extCtx->base.rmTiming,
                        extCtx->base.rmBudget, extCtx->base.shared, extCtx->base.sharedCapacity,
                        extCtx->base.workspace, i, extCtx->extState->slotFbBase[i], &td) == NV_RT610_OK) {
                    extCtx->extState->isVidmemSlot[i] = false;
                    extCtx->extState->slotFbBase[i] = 0ull;
                }
            }
        }

        const auto qSt = nvGa107GracefulUnloadAndQuiesce610(
            extCtx->base.rt, opt3dChannel, opt3dSubmit,
            extCtx->base.rmIo, extCtx->base.rmTiming, extCtx->base.rmBudget,
            bar0Io, qBudget, extCtx->base.shared, extCtx->base.sharedCapacity,
            extCtx->base.workspace, mode, currentBootOb, quiesceOut);

        for (UInt32 i = 0u; i < kMaxSlots; ++i) {
            if (fSlots[i].inUse && !extCtx->base.rt->buffers[i].active)
                releaseSlotBacking(i);
        }

        if (qSt == NV_QUIESCE610_OK) return kIOReturnSuccess;
        if (qSt == NV_QUIESCE610_ERR_QUARANTINED) return kIOReturnBusy;
        return kIOReturnIOError;
    }

    // For IOUserClient::clientMemoryForType(type = slot, ...): retains the
    // backing IOBufferMemoryDescriptor for userspace mapping.
    IOReturn retainBufferForClientMap(NVU32 slot, IOMemoryDescriptor **outDesc) const
    {
        if (!outDesc) return kIOReturnBadArgument;
        *outDesc = nullptr;
        if (slot >= kMaxSlots || !fSlots[slot].inUse) return kIOReturnBadArgument;
        IOBufferMemoryDescriptor *desc = fSlots[slot].isPaged
            ? fSlots[slot].paged.backingDescriptor()
            : fSlots[slot].contig.backingDescriptor();
        if (!desc) return kIOReturnNotReady;
        desc->retain();
        *outDesc = desc;
        return kIOReturnSuccess;
    }

    // For IOUserClient::clientClose() / clientDied(): tears down GPU runtime
    // resources in strict reverse order, then releases ONLY IOKit DMA slots
    // whose GPU mapping was actually freed (leaving quarantined slots pinned!).
    IOReturn closeClientAndTeardown(
        const NVGa107UcDispatchContext610 *ctx,
        NVGa107RuntimeTeardownReport610 *reportOut)
    {
        if (!ctx || !ctx->rt || !ctx->rmIo || !ctx->rmTiming || !ctx->rmBudget ||
            !ctx->shared || !ctx->workspace || !reportOut)
            return kIOReturnBadArgument;

        const auto tdSt = nvGa107RuntimeTeardown610(
            ctx->rt, ctx->rmIo, ctx->rmTiming, ctx->rmBudget,
            ctx->shared, ctx->sharedCapacity, ctx->workspace, reportOut);

        for (UInt32 i = 0u; i < kMaxSlots; ++i) {
            if (fSlots[i].inUse && !ctx->rt->buffers[i].active)
                releaseSlotBacking(i);
        }

        if (tdSt == NV_RT610_OK) return kIOReturnSuccess;
        if (tdSt == NV_RT610_ERR_QUARANTINED) return kIOReturnBusy;
        return kIOReturnIOError;
    }

    UInt32 activeBackingCount() const
    {
        UInt32 n = 0u;
        for (UInt32 i = 0u; i < kMaxSlots; ++i)
            if (fSlots[i].inUse) ++n;
        return n;
    }

    UInt8 *slotCpuBytes(NVU32 slot) const
    {
        if (slot >= kMaxSlots || !fSlots[slot].inUse) return nullptr;
        return fSlots[slot].isPaged ? fSlots[slot].paged.cpuBytes()
                                    : fSlots[slot].contig.cpuBytes();
    }

private:
    struct SlotBacking {
        bool inUse = false;
        bool isPaged = false;
        NVGa107MappedDma contig;
        NVGa107PagedDma paged;
    };

    SlotBacking fSlots[kMaxSlots];

    void releaseSlotBacking(UInt32 slot)
    {
        if (slot >= kMaxSlots || !fSlots[slot].inUse) return;
        const bool wasPaged = fSlots[slot].isPaged;
        fSlots[slot].inUse = false;
        fSlots[slot].isPaged = false;
        if (wasPaged) fSlots[slot].paged.release();
        else fSlots[slot].contig.release();
    }

    bool syncOneSlot(UInt32 slot, IODirection dir)
    {
        if (slot >= kMaxSlots) return true;
        if (!fSlots[slot].inUse) return true; // non-bridge/externally backed slot
        const IOReturn r = fSlots[slot].isPaged
            ? fSlots[slot].paged.synchronize(dir)
            : fSlots[slot].contig.synchronize(dir);
        return r == kIOReturnSuccess;
    }

    bool syncSlots(IODirection dir, UInt32 s0, UInt32 s1, UInt32 s2, UInt32 s3)
    {
        const UInt32 list[4] = {s0, s1, s2, s3};
        for (UInt32 i = 0u; i < 4u; ++i) {
            if (list[i] >= kMaxSlots) continue;
            bool dup = false;
            for (UInt32 j = 0u; j < i; ++j)
                if (list[j] == list[i]) { dup = true; break; }
            if (dup) continue;
            if (!syncOneSlot(list[i], dir)) return false;
        }
        return true;
    }

    NVGa107UcStatus handleRegisterBuffer(
        IOPCIDevice *pci,
        const NVGa107UcDispatchContext610 *ctx,
        NVGa107UcBridgeWorkspace *ws,
        const NVGa107UcRegisterBufferIn *in,
        NVGa107UcRegisterBufferOut *out)
    {
        *out = {};
        if (!pci || !ws || !ctx->rmIo || !ctx->rmTiming || !ctx->rmBudget ||
            !ctx->shared || !ctx->workspace)
            return NV_GA107_UC_ERR_ARGUMENT;
        if (in->reserved != 0u) return NV_GA107_UC_ERR_RESERVED;
        // Flags: bit0=isVidmem (must be 0 for host sysmem IOKit DMA), bit1=nonContiguous,
        // bits[3:2]=coherency (0=uncached, 1=cached, 2=write-combine), upper bits=0.
        if ((in->flags & ~0x0fu) != 0u || (in->flags & 0x01u) != 0u)
            return NV_GA107_UC_ERR_ARGUMENT;
        const NVU32 coherency = (in->flags >> 2) & 0x3u;
        if (coherency > NV_GSP_OS02_COH_WRITE_COMBINE)
            return NV_GA107_UC_ERR_ARGUMENT;
        if (!in->lengthBytes || (in->lengthBytes & 4095ull) != 0ull ||
            in->lengthBytes > kMaxClientBufferBytes)
            return NV_GA107_UC_ERR_ARGUMENT;
        if (!ctx->rt->initialized || !ctx->rt->coreReady || !ctx->rt->virtualMemAllocated) {
            out->runtimeStatus = NV_RT610_ERR_STATE;
            return NV_GA107_UC_ERR_RUNTIME;
        }

        // Find the next runtime slot and confirm our backing slot is free too.
        UInt32 targetSlot = kMaxSlots;
        for (UInt32 i = 0u; i < kMaxSlots; ++i) {
            if (!ctx->rt->buffers[i].active) { targetSlot = i; break; }
        }
        if (targetSlot == kMaxSlots || fSlots[targetSlot].inUse) {
            out->runtimeStatus = NV_RT610_ERR_TABLE_FULL;
            return NV_GA107_UC_ERR_RUNTIME;
        }

        const bool nonContig = (in->flags & 0x02u) != 0u;
        UInt32 pteCount = 0u;
        if (nonContig) {
            if (fSlots[targetSlot].paged.allocate(static_cast<vm_size_t>(in->lengthBytes)) != kIOReturnSuccess ||
                fSlots[targetSlot].paged.map(pci, ws->pages, NVGa107UcBridgeWorkspace::kMaxBufferPages,
                                             &pteCount) != kIOReturnSuccess) {
                fSlots[targetSlot].paged.release();
                out->runtimeStatus = NV_RT610_ERR_RM;
                return NV_GA107_UC_ERR_RUNTIME;
            }
            fSlots[targetSlot].inUse = true;
            fSlots[targetSlot].isPaged = true;
        } else {
            if (fSlots[targetSlot].contig.allocate(static_cast<vm_size_t>(in->lengthBytes), 4096u) != kIOReturnSuccess ||
                fSlots[targetSlot].contig.map(pci) != kIOReturnSuccess) {
                fSlots[targetSlot].contig.release();
                out->runtimeStatus = NV_RT610_ERR_RM;
                return NV_GA107_UC_ERR_RUNTIME;
            }
            ws->pages[0] = fSlots[targetSlot].contig.iovmAddress();
            pteCount = 1u;
            fSlots[targetSlot].inUse = true;
            fSlots[targetSlot].isPaged = false;
        }

        const NVU32 os02Flags = nvGspMakeOs02Flags610(false, nonContig, coherency);
        NVU32 assignedSlot = kMaxSlots;
        NVGspWprU64 gpuVa = 0ull;
        NVGspMapToGpuVaResult610 mapRes = {};
        const auto rtSt = nvGa107RuntimeRegisterBuffer610(
            ctx->rt, ctx->rmIo, ctx->rmTiming, ctx->rmBudget,
            ctx->shared, ctx->sharedCapacity,
            ws->allocReqBuf, sizeof(ws->allocReqBuf), ctx->workspace,
            NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM, os02Flags, in->lengthBytes,
            ws->pages, pteCount, 0u, 0ull, &assignedSlot, &gpuVa, &mapRes);
        if (rtSt != NV_RT610_OK || assignedSlot != targetSlot) {
            releaseSlotBacking(targetSlot);
            out->runtimeStatus = static_cast<NVU32>(rtSt);
            return NV_GA107_UC_ERR_RUNTIME;
        }

        out->runtimeStatus = NV_RT610_OK;
        out->slot = assignedSlot;
        out->gpuVa = gpuVa;
        out->lengthBytes = in->lengthBytes;
        return NV_GA107_UC_OK;
    }

    NVGa107UcStatus handleUnregisterBuffer(
        const NVGa107UcDispatchContext610 *ctx,
        const NVGa107UcUnregisterBufferIn *in,
        NVGa107UcSimpleOut *out)
    {
        const auto st = nvGa107UcDispatchRuntimeCall610(
            ctx, NV_GA107_UC_SEL_UNREGISTER_BUFFER, in, sizeof(*in), out, sizeof(*out));
        if (st == NV_GA107_UC_OK)
            releaseSlotBacking(in->slot);
        return st;
    }
};

#endif // NV_GA107_MAPPED_DMA_HPP
