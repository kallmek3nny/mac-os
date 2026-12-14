// SPDX-License-Identifier: MIT
//
// NVVbiosCaptureService -- opt-in capture of the complete GA107 VBIOS image.
//
// IOKit glue only. Every decision about what a VBIOS image is, how long it
// is, and whether FWSEC is in it belongs to NVVbiosAcquire.hpp, which
// tests/test_nv_vbios_acquire.cpp drives on a host compiler. This file hands
// that header an ACPI _ROM evaluator and a bounds-checked BAR0 reader.
//
// THIS SERVICE CANNOT WRITE TO THE CARD. It contains no store primitive and
// installs no write callback, so the reader's shadow-gate mode can only ever
// report the write it would have needed. tests/test_no_unguarded_writes.py
// audits this file along with every other NV source.
//
#ifndef NV_VBIOS_CAPTURE_SERVICE_HPP
#define NV_VBIOS_CAPTURE_SERVICE_HPP

#include <IOKit/IOService.h>
#include <IOKit/pci/IOPCIDevice.h>
#include <IOKit/IOMemoryDescriptor.h>
#include <libkern/c++/OSData.h>

#include "NVVbiosAcquire.hpp"

// Boot arguments. Absent or 0 means the named behaviour is OFF.
//
//   nvvbios-capture=1        start at all; without it start() declines before
//                            touching the PCI device, ACPI or BAR0.
//   nvvbios-capture-prom=1   if ACPI _ROM does not yield a complete image with
//                            FWSEC, also read NV_PROM through BAR0. READS ONLY
//                            -- the path OpenRM itself uses on GA107.
//   nvvbios-capture-prom=2   as 1, then REHEARSE the shadow gate against the
//                            PCFG mirror of config offset 0x50: one extra
//                            read, and a report of the write it would need.
//   nvvbios-capture-prom=3   as 2, against NV_PBUS_PCI_NV_20 instead.
//   nvvbios-boot-facts=1    sample GA107 GSP/SEC2 capacities and the debug
//                            fuse via BAR0. Read the FWSEC version fuse if a
//                            V3 descriptor is available for the measured mode.
//                            Also record PCI config and BAR assignment facts.
//
// Neither rehearsal register is source-backed for GA107; see the
// NV_VBIOS_SHADOW_GATE_* comment in NVVbiosAcquire.hpp before using 2 or 3.
#define NV_VBIOS_CAPTURE_BOOT_ARG        "nvvbios-capture"
#define NV_VBIOS_CAPTURE_PROM_BOOT_ARG   "nvvbios-capture-prom"
#define NV_VBIOS_BOOT_FACTS_ARG          "nvvbios-boot-facts"

// The image, published ONLY when the reader's verdict is NV_VBIOS_ACQ_OK.
// A consumer looks it up by this name and must re-run nvVbiosValidateImage()
// on what it finds: a registry property is data anyone with root can set.
#define NV_VBIOS_IMAGE_PROPERTY_NAME          "NVVbiosImage"
// Whatever complete images were assembled when the verdict is anything else.
#define NV_VBIOS_PARTIAL_IMAGE_PROPERTY_NAME  "NVVbiosPartialImage"

class NVVbiosCaptureService : public IOService
{
    OSDeclareDefaultStructors(NVVbiosCaptureService);

public:
    virtual bool init(OSDictionary *dict) APPLE_KEXT_OVERRIDE;
    virtual void free(void) APPLE_KEXT_OVERRIDE;
    virtual IOService *probe(IOService *provider, SInt32 *score) APPLE_KEXT_OVERRIDE;
    virtual bool start(IOService *provider) APPLE_KEXT_OVERRIDE;
    virtual void stop(IOService *provider) APPLE_KEXT_OVERRIDE;

private:
    IOPCIDevice *fPCI;
    IOService *fAcpi;              // the provider's IOACPIPlatformDevice, retained
    IOMemoryMap *fBar0Map;
    volatile UInt8 *fBar0Base;
    UInt8 *fImageA;
    UInt8 *fImageB;
    UInt32 fImageCapacity;

    // Counted by the BAR0 reader so a refusal there is published, not lost.
    UInt32 fRefusedReads;
    UInt32 fFirstRefusedReadOffset;

    static NVU32 ioRead32(void *ctx, NVU32 bar0Offset);
    static bool ioAcpiRom(void *ctx, NVU32 offset, NVU32 length,
                          unsigned char *dst, NVU32 *returnedBytes);

    UInt32 regRead32(UInt32 offset);
    bool evaluateRom(UInt32 offset, UInt32 length, unsigned char *dst,
                     UInt32 *returnedBytes);
    bool resolveAcpiDevice(void);
    const char *mapBar0(void);
    void unmapBar0(void);
    void releaseResources(void);
    void invalidateCapture(void);
    void publishState(const char *state);
    OSDictionary *copyAttemptDictionary(const NVVbiosAcquireResult *result);
    bool publishOutcome(const NVVbiosAcquireOutcome *outcome,
                        NVVbiosAcquireVerdict verdict);
    OSDictionary *copyBootFacts(const struct NVGa107BootFacts &facts,
                                const struct NVGa107FwsecFuse &fuse,
                                const char *barFailure);
};

#endif // NV_VBIOS_CAPTURE_SERVICE_HPP
