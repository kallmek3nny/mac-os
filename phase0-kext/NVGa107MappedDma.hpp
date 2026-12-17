// SPDX-License-Identifier: MIT
#ifndef NV_GA107_MAPPED_DMA_HPP
#define NV_GA107_MAPPED_DMA_HPP

#include <IOKit/IOBufferMemoryDescriptor.h>
#include <IOKit/IODMACommand.h>
#include <IOKit/IOMapper.h>
#include <IOKit/pci/IOPCIDevice.h>
#include <mach/task.h>

#include "NVGa107BootBacking.hpp"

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

#endif // NV_GA107_MAPPED_DMA_HPP
