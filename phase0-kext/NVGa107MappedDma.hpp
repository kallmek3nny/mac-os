// SPDX-License-Identifier: MIT
#ifndef NV_GA107_MAPPED_DMA_HPP
#define NV_GA107_MAPPED_DMA_HPP

#include <IOKit/IOBufferMemoryDescriptor.h>
#include <IOKit/IODMACommand.h>
#include <IOKit/IOMapper.h>
#include <IOKit/pci/IOPCIDevice.h>
#include <mach/task.h>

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

#endif // NV_GA107_MAPPED_DMA_HPP
