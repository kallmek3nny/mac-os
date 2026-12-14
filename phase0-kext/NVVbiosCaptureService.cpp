// SPDX-License-Identifier: MIT
// Opt-in capture of the complete GA107 VBIOS image, for the FWSEC lookup that
// row 1 of 3050-gsp-boot-gap.md is blocked on.
// This translation unit contains NO device writes: no PCI config write, no
// MMIO store, no bus-master or memory-space change. ACPI _ROM is evaluated;
// with nvvbios-capture-prom set, NV_PROM is READ through BAR0.
// The separate boot-facts option reads GSP/SEC2 capabilities and GSP fuses.
#include "NVVbiosCaptureService.hpp"
#include "NVGa107BootFacts.hpp"
#include "NVGa107PciIdentity.hpp"

#include <IOKit/IOLib.h>
#include <pexpert/pexpert.h>

//
// The ACPI half needs IOACPIPlatformDevice's declaration for one virtual
// call. tests/kextshim/ carries no such header, so the Windows syntax gate
// parses this file with the ACPI half compiled out; Apple's SDK has it and
// compiles it in. NVVbiosCaptureAcpiCompiled says which build is running.
//
#if defined(__has_include)
#if __has_include(<IOKit/acpi/IOACPIPlatformDevice.h>)
#include <IOKit/acpi/IOACPIPlatformDevice.h>
#define NV_VBIOS_CAPTURE_HAVE_ACPI 1
#endif
#endif
#ifndef NV_VBIOS_CAPTURE_HAVE_ACPI
#define NV_VBIOS_CAPTURE_HAVE_ACPI 0
#endif

#define NVVBIOSLOG(fmt, ...) IOLog("NVVbiosCapture: " fmt "\n", ##__VA_ARGS__)
#define super IOService
OSDefineMetaClassAndStructors(NVVbiosCaptureService, IOService);

namespace {
// Two buffers of the reader's own ceiling: a failed second source must not be
// able to destroy a better first one (see nvVbiosAcquire).
static const UInt32 kImageCapacity = NV_VBIOS_MAX_BYTES;
// NV_PROM must lie wholly inside the mapping before any of it is read.
static const UInt64 kPromEnd = (UInt64)NV_VBIOS_PROM_DATA_BASE + NV_VBIOS_MAX_BYTES;

// The two image keys are spelled as literals where they are published (so the
// runbook gate reads them) AND as macros for consumers. Keep them the same.
constexpr bool sameText(const char *a, const char *b)
{
    return *a==*b && (*a==0 || sameText(a+1,b+1));
}
static_assert(sameText(NV_VBIOS_IMAGE_PROPERTY_NAME,"NVVbiosImage"),
              "NVVbiosImage literal and macro disagree");
static_assert(sameText(NV_VBIOS_PARTIAL_IMAGE_PROPERTY_NAME,"NVVbiosPartialImage"),
              "NVVbiosPartialImage literal and macro disagree");

// Dictionary fillers. A value that cannot be allocated is simply absent.
static void dictNumber(OSDictionary *d, const char *key, UInt64 value, unsigned bits=32)
{
    OSNumber *number=OSNumber::withNumber((unsigned long long)value,bits);
    if (!number) return;
    d->setObject(key,number);
    number->release();
}

static void dictString(OSDictionary *d, const char *key, const char *value)
{
    OSString *string=OSString::withCString(value ? value : "unknown");
    if (!string) return;
    d->setObject(key,string);
    string->release();
}

static void dictBool(OSDictionary *d, const char *key, bool value)
{
    d->setObject(key,value ? kOSBooleanTrue : kOSBooleanFalse);
}
}

bool NVVbiosCaptureService::init(OSDictionary *dict)
{
    if (!super::init(dict)) return false;
    fPCI=nullptr;
    fAcpi=nullptr;
    fBar0Map=nullptr;
    fBar0Base=nullptr;
    fImageA=nullptr;
    fImageB=nullptr;
    fImageCapacity=0u;
    fRefusedReads=0u;
    fFirstRefusedReadOffset=NV_VBIOS_NONE;
    return true;
}

void NVVbiosCaptureService::unmapBar0(void)
{
    fBar0Base=nullptr;
    OSSafeReleaseNULL(fBar0Map);
}

void NVVbiosCaptureService::releaseResources(void)
{
    unmapBar0();
    if (fImageA) {
        IOFree(fImageA,fImageCapacity);
        fImageA=nullptr;
    }
    if (fImageB) {
        IOFree(fImageB,fImageCapacity);
        fImageB=nullptr;
    }
    fImageCapacity=0u;
    OSSafeReleaseNULL(fAcpi);
    OSSafeReleaseNULL(fPCI);
}

// A capture is a record of ONE activation. Nothing from an earlier one may be
// read as the result of a later, failed one, so every result key is removed
// before a new attempt publishes anything.
void NVVbiosCaptureService::invalidateCapture(void)
{
    removeProperty(NV_VBIOS_IMAGE_PROPERTY_NAME);
    removeProperty(NV_VBIOS_PARTIAL_IMAGE_PROPERTY_NAME);
    removeProperty("NVVbiosVerdict");
    removeProperty("NVVbiosVerdictName");
    removeProperty("NVVbiosSource");
    removeProperty("NVVbiosImageBytes");
    removeProperty("NVVbiosImageFnv1a32");
    removeProperty("NVVbiosImageByteSum8");
    removeProperty("NVVbiosExpansionRomOffset");
    removeProperty("NVVbiosImageComplete");
    removeProperty("NVVbiosFwsecPresent");
    removeProperty("NVVbiosFwsecVerdictName");
    removeProperty("NVVbiosFwsecDescOffset");
    removeProperty("NVVbiosFwsecDescVersion");
    removeProperty("NVVbiosFwsecDescSize");
    removeProperty("NVVbiosFwsecAppId");
    removeProperty("NVVbiosRequiredBytesLowerBound");
    removeProperty("NVVbiosCaptureAttemptCount");
    removeProperty("NVVbiosCaptureSelectedAttempt");
    removeProperty("NVVbiosCaptureAttempt0");
    removeProperty("NVVbiosCaptureAttempt1");
    removeProperty("NVVbiosCaptureGateRehearsal");
    removeProperty("NVVbiosCapturePromSkipped");
    removeProperty("NVVbiosCapturePromMapped");
    removeProperty("NVVbiosCapturePciCommand");
    removeProperty("NVVbiosCaptureBarLength");
    removeProperty("NVVbiosCaptureAcpiDeviceResolved");
    removeProperty("NVVbiosCaptureAcpiRomMethodPresent");
    removeProperty("NVVbiosCaptureRefusedReads");
    removeProperty("NVVbiosCaptureFirstRefusedReadOffset");
    removeProperty("NVVbiosBootFacts");
}

void NVVbiosCaptureService::free(void)
{
    releaseResources();
    super::free();
}

IOService *NVVbiosCaptureService::probe(IOService *provider, SInt32 *score)
{
    IOService *result=super::probe(provider,score);
    if (!result) return nullptr;
    IOPCIDevice *pci=OSDynamicCast(IOPCIDevice,provider);
    if (!pci) return nullptr;
    const UInt16 vendor=pci->configRead16(kIOPCIConfigVendorID);
    const UInt16 device=pci->configRead16(kIOPCIConfigDeviceID);
    const UInt32 classReg=pci->configRead32(kIOPCIConfigRevisionID);
    return nvGa107PciIdentityEligible(vendor,device,classReg) ? result : nullptr;
}

void NVVbiosCaptureService::publishState(const char *state)
{
    setProperty("NVVbiosCaptureState",state ? state : "unknown");
}

// The ONLY BAR0 access in this file, and it is a read. Both refusals answer
// all-ones, which is what the reader treats as a dead or refused read; they
// are counted so a refusal is visible in the registry rather than only as a
// strange verdict.
UInt32 NVVbiosCaptureService::regRead32(UInt32 offset)
{
    if (!fBar0Base || !fBar0Map) {
        if (fRefusedReads++==0u) fFirstRefusedReadOffset=offset;
        return 0xFFFFFFFFu;
    }
    if ((offset&3u)!=0u ||
        (IOByteCount)offset+sizeof(UInt32)>fBar0Map->getLength()) {
        if (fRefusedReads++==0u) fFirstRefusedReadOffset=offset;
        return 0xFFFFFFFFu;
    }
    return OSReadLittleInt32(fBar0Base,offset);
}

NVU32 NVVbiosCaptureService::ioRead32(void *ctx, NVU32 bar0Offset)
{
    NVVbiosCaptureService *self=(NVVbiosCaptureService *)ctx;
    if (!self) return 0xFFFFFFFFu;
    return (NVU32)self->regRead32((UInt32)bar0Offset);
}

bool NVVbiosCaptureService::ioAcpiRom(void *ctx, NVU32 offset, NVU32 length,
                                      unsigned char *dst, NVU32 *returnedBytes)
{
    NVVbiosCaptureService *self=(NVVbiosCaptureService *)ctx;
    if (!self || !dst || !returnedBytes) return false;
    UInt32 returned=0u;
    if (!self->evaluateRom((UInt32)offset,(UInt32)length,dst,&returned))
        return false;
    *returnedBytes=(NVU32)returned;
    return true;
}

#if NV_VBIOS_CAPTURE_HAVE_ACPI

// The PCI nub carries its ACPI twin as the object-valued "acpi-device"
// property, and its registry path as "acpi-path". The class is tested by NAME
// (metaCast) rather than with OSDynamicCast so this bundle takes no link-time
// dependency on IOACPIFamily: evaluateObject() is a virtual call through the
// object's own vtable and needs no symbol from that family.
bool NVVbiosCaptureService::resolveAcpiDevice(void)
{
    if (fAcpi) return true;
    if (!fPCI) return false;

    OSObject *object=fPCI->copyProperty("acpi-device");
    if (object && !object->metaCast("IOACPIPlatformDevice"))
        OSSafeReleaseNULL(object);
    if (!object) {
        OSObject *pathObject=fPCI->copyProperty("acpi-path");
        OSString *path=OSDynamicCast(OSString,pathObject);
        if (path && path->getCStringNoCopy())
            object=IORegistryEntry::fromPath(path->getCStringNoCopy());
        OSSafeReleaseNULL(pathObject);
        if (object && !object->metaCast("IOACPIPlatformDevice"))
            OSSafeReleaseNULL(object);
    }
    if (!object) return false;

    // validateObject() asks whether the method exists WITHOUT evaluating it,
    // so a machine with no _ROM is told apart from one whose _ROM fails.
    IOACPIPlatformDevice *acpi=static_cast<IOACPIPlatformDevice *>(object);
    const bool present=(acpi->validateObject("_ROM")==kIOReturnSuccess);
    setProperty("NVVbiosCaptureAcpiRomMethodPresent",present);
    if (!present) {
        object->release();
        return false;
    }
    fAcpi=acpi;   // keeps the reference taken above
    return true;
}

// _ROM(offset, length) -> Buffer. kernel-open/nvidia/nv-acpi.c:923-986 in the
// vendored reference is the same call made from Linux.
bool NVVbiosCaptureService::evaluateRom(UInt32 offset, UInt32 length,
                                        unsigned char *dst, UInt32 *returnedBytes)
{
    if (!fAcpi || !dst || !returnedBytes || length==0u ||
        length>NV_VBIOS_ACPI_ROM_CHUNK_BYTES)
        return false;
    IOACPIPlatformDevice *acpi=static_cast<IOACPIPlatformDevice *>(fAcpi);

    OSObject *params[2];
    params[0]=OSNumber::withNumber((unsigned long long)offset,32);
    params[1]=OSNumber::withNumber((unsigned long long)length,32);
    bool ok=false;
    if (params[0] && params[1]) {
        OSObject *result=nullptr;
        const IOReturn ret=acpi->evaluateObject("_ROM",&result,params,2,0);
        OSData *data=OSDynamicCast(OSData,result);
        if (ret==kIOReturnSuccess && data) {
            const UInt32 have=(UInt32)data->getLength();
            const void *bytes=data->getBytesNoCopy();
            const UInt32 take=(have<length) ? have : length;
            if (take==0u || bytes) {
                if (take) memcpy(dst,bytes,take);
                // The TRUE returned length, even when it exceeds `length`:
                // refusing an over-long answer is the reader's decision.
                *returnedBytes=have;
                ok=true;
            }
        }
        OSSafeReleaseNULL(result);
    }
    OSSafeReleaseNULL(params[0]);
    OSSafeReleaseNULL(params[1]);
    return ok;
}

#else // !NV_VBIOS_CAPTURE_HAVE_ACPI

bool NVVbiosCaptureService::resolveAcpiDevice(void)
{
    return false;
}

bool NVVbiosCaptureService::evaluateRom(UInt32 offset, UInt32 length,
                                        unsigned char *dst, UInt32 *returnedBytes)
{
    return false;
}

#endif // NV_VBIOS_CAPTURE_HAVE_ACPI

// Map BAR0 for read-only PROM or boot-fact observation. PCI command state is read and
// never changed: a function with memory space off is left off.
const char *NVVbiosCaptureService::mapBar0(void)
{
    const UInt16 command=fPCI->configRead16(kIOPCIConfigCommand);
    setProperty("NVVbiosCapturePciCommand",(UInt64)command,16);
    if (command==0xffffu) return "pci-config-unreadable";
    if ((command&0x0002u)==0u) return "pci-memory-disabled"; // PCI COMMAND.MEMORY

    IODeviceMemory *bar=fPCI->getDeviceMemoryWithRegister(kIOPCIConfigBaseAddress0);
    if (!bar) return "bar0-unavailable";
    fBar0Map=bar->map(kIOMapInhibitCache);
    if (!fBar0Map) return "bar0-map-failed";
    fBar0Base=(volatile UInt8 *)fBar0Map->getVirtualAddress();
    if (!fBar0Base) {
        unmapBar0();
        return "bar0-null-address";
    }
    setProperty("NVVbiosCaptureBarLength",(UInt64)fBar0Map->getLength(),64);
    return nullptr;
}

// One attempt, as a dictionary. The property KEY is a string literal at each
// call site in start(), so tests/test_runbook_nv_properties.py can see every
// key this service publishes; the per-attempt detail lives inside the value.
OSDictionary *NVVbiosCaptureService::copyAttemptDictionary(const NVVbiosAcquireResult *r)
{
    OSDictionary *d=OSDictionary::withCapacity(32);
    if (!d || !r) return d;

    // Verdicts first, and always: they qualify every number below them.
    dictNumber(d,"Verdict",(UInt64)r->verdict);
    dictString(d,"VerdictName",nvVbiosAcquireVerdictName(r->verdict));
    dictString(d,"ChainVerdictName",nvVbiosAcquireVerdictName(r->chainVerdict));
    dictString(d,"Source",nvVbiosSourceName(r->source));
    dictNumber(d,"ImageBytes",(UInt64)r->imageBytes);
    dictNumber(d,"FetchedBytes",(UInt64)r->fetchedBytes);
    dictNumber(d,"ImageCount",(UInt64)r->imageCount);
    dictBool(d,"ChainComplete",r->chainComplete);
    dictBool(d,"LastImageIndicatorsDisagree",r->lastImageDisagree);
    dictNumber(d,"AcpiCalls",(UInt64)r->acpiCalls);
    dictNumber(d,"RegisterReads",(UInt64)r->regReads);
    dictNumber(d,"RegisterWrites",(UInt64)r->regWrites);
    // Everything below is included only where the reader measured it; an
    // absent key means "not reached", which a NONE sentinel would obscure.
    if (r->chainBytes!=NV_VBIOS_NONE)
        dictNumber(d,"ChainBytes",(UInt64)r->chainBytes);
    if (r->failOffset!=NV_VBIOS_NONE)
        dictNumber(d,"FailOffset",(UInt64)r->failOffset);
    if (r->promImageOffset!=NV_VBIOS_NONE)
        dictNumber(d,"PromImageOffset",(UInt64)r->promImageOffset);
    if (r->ifrVersion!=NV_VBIOS_NONE)
        dictNumber(d,"IfrVersion",(UInt64)r->ifrVersion);
    if (r->imageCount) {
        dictNumber(d,"BaseRomBytes",(UInt64)r->baseRomBytes);
        dictNumber(d,"ExtRomOffset",(UInt64)r->extRomOffset);
    }
    dictBool(d,"FwsecLookupRan",r->fwsecLookupRan);
    if (r->fwsecLookupRan) {
        dictString(d,"FwsecVerdictName",nvFwsecVerdictName(r->fwsecVerdict));
        if (r->fwsec.bitOffset!=NV_FWSEC_NONE)
            dictNumber(d,"BitOffset",(UInt64)r->fwsec.bitOffset);
        if (r->fwsec.tablePtr!=NV_FWSEC_NONE)
            dictNumber(d,"FalconTablePtr",(UInt64)r->fwsec.tablePtr);
    }
    dictBool(d,"GateRegisterRead",r->gateWasRead);
    if (r->gateWasRead)
        dictNumber(d,"GateRegisterValue",(UInt64)r->gateOriginal);
    dictBool(d,"WriteRefused",r->writeWasRefused);
    if (r->writeWasRefused) {
        // The write this build would have had to issue, and did not.
        dictNumber(d,"RefusedWriteRegister",(UInt64)r->refusedWriteRegister);
        dictNumber(d,"RefusedWriteValue",(UInt64)r->refusedWriteValue);
    }
    return d;
}

// Returns false only when an image existed and could not be put in the
// registry; the caller must then not describe the capture as published.
bool NVVbiosCaptureService::publishOutcome(const NVVbiosAcquireOutcome *outcome,
                                           NVVbiosAcquireVerdict verdict)
{
    // These verdicts describe the reader. The capture state separately reports
    // whether the resulting image could be stored in the registry.
    setProperty("NVVbiosVerdict",(UInt64)verdict,32);
    setProperty("NVVbiosVerdictName",nvVbiosAcquireVerdictName(verdict));
    const bool selected=(outcome->selected!=NV_VBIOS_NONE &&
                         outcome->selected<outcome->attemptCount);
    const NVVbiosAcquireResult *r=selected ? &outcome->attempts[outcome->selected] : nullptr;
    const bool complete=(r && verdict==NV_VBIOS_ACQ_OK && r->fwsecPresent &&
                         outcome->image && outcome->imageBytes);
    setProperty("NVVbiosCaptureAttemptCount",(UInt64)outcome->attemptCount,32);
    if (!r || !outcome->image || !outcome->imageBytes)
        return true;

    // OSData::withBytes copies, so the staging buffers can be freed after.
    OSData *image=OSData::withBytes(outcome->image,(unsigned int)outcome->imageBytes);
    if (!image)
        return false;
    const bool stored=complete ? setProperty("NVVbiosImage",image)
                               : setProperty("NVVbiosPartialImage",image);
    image->release();
    if (!stored)
        return false;

    setProperty("NVVbiosCaptureSelectedAttempt",(UInt64)outcome->selected,32);
    setProperty("NVVbiosSource",nvVbiosSourceName(r->source));
    setProperty("NVVbiosImageBytes",(UInt64)outcome->imageBytes,32);
    setProperty("NVVbiosImageFnv1a32",(UInt64)r->fnv1a32,32);
    setProperty("NVVbiosImageByteSum8",(UInt64)r->byteSum8,8);
    if (r->expansionRomOffset!=NV_VBIOS_NONE)
        setProperty("NVVbiosExpansionRomOffset",(UInt64)r->expansionRomOffset,32);
    if (r->fwsecLookupRan)
        setProperty("NVVbiosFwsecVerdictName",nvFwsecVerdictName(r->fwsecVerdict));
    if (r->requiredBytes!=NV_VBIOS_NONE)
        setProperty("NVVbiosRequiredBytesLowerBound",(UInt64)r->requiredBytes,32);
    if (complete) {
        setProperty("NVVbiosFwsecDescOffset",(UInt64)r->fwsec.descOffset,32);
        setProperty("NVVbiosFwsecDescVersion",(UInt64)r->fwsec.descVersion,32);
        setProperty("NVVbiosFwsecDescSize",(UInt64)r->fwsec.descSize,32);
        setProperty("NVVbiosFwsecAppId",(UInt64)r->fwsec.appId,32);
    }

    setProperty("NVVbiosImageComplete",complete);
    setProperty("NVVbiosFwsecPresent",complete);
    return true;
}

bool NVVbiosCaptureService::start(IOService *provider)
{
    // Never reactivate a service with a live or partially-retained resource.
    if (fPCI || fAcpi || fBar0Map || fBar0Base || fImageA || fImageB) return false;

    int enabled=0;
    if (!PE_parse_boot_argn(NV_VBIOS_CAPTURE_BOOT_ARG,&enabled,sizeof(enabled)) || enabled!=1)
        return false;

    // Probe is not lasting authority: re-check the actual start provider
    // BEFORE IOService activation, ACPI evaluation or BAR0 mapping.
    // No PCI writes, bus-master enabling, or device memory access here.
    IOPCIDevice *candidate=OSDynamicCast(IOPCIDevice,provider);
    if (!candidate) return false;
    const UInt16 vendor=candidate->configRead16(kIOPCIConfigVendorID);
    const UInt16 device=candidate->configRead16(kIOPCIConfigDeviceID);
    const UInt32 classReg=candidate->configRead32(kIOPCIConfigRevisionID);
    if (!nvGa107PciIdentityEligible(vendor,device,classReg))
        return false;
    if (!super::start(provider)) return false;

    invalidateCapture();
    fRefusedReads=0u;
    fFirstRefusedReadOffset=NV_VBIOS_NONE;

    int promArg=0;
    if (!PE_parse_boot_argn(NV_VBIOS_CAPTURE_PROM_BOOT_ARG,&promArg,sizeof(promArg)))
        promArg=0;
    const bool promRequested=(promArg>=1 && promArg<=3);
    int factsArg=0;
    const bool factsRequested=PE_parse_boot_argn(NV_VBIOS_BOOT_FACTS_ARG,&factsArg,sizeof(factsArg)) &&
        factsArg==1;

    publishState("capturing");
    setProperty("NVVbiosCaptureRequested",true);
    // A fact about this binary, not a setting: there is no store path in it.
    setProperty("NVVbiosCaptureDeviceWritesPossible",false);
    setProperty("NVVbiosCaptureAcpiCompiled",NV_VBIOS_CAPTURE_HAVE_ACPI!=0);
    setProperty("NVVbiosCapturePromArgument",(UInt64)(UInt32)promArg,32);
    setProperty("NVVbiosImageComplete",false);
    setProperty("NVVbiosFwsecPresent",false);

    // This exact-device candidate passed eligibility before super::start().
    fPCI=candidate;
    fPCI->retain();

    fImageCapacity=kImageCapacity;
    fImageA=reinterpret_cast<UInt8 *>(IOMalloc(fImageCapacity));
    fImageB=reinterpret_cast<UInt8 *>(IOMalloc(fImageCapacity));
    if (!fImageA || !fImageB) {
        publishState("staging-allocation-failed");
        releaseResources();
        registerService();
        return true;
    }
    bzero(fImageA,fImageCapacity);
    bzero(fImageB,fImageCapacity);

    const bool acpiResolved=resolveAcpiDevice();
    setProperty("NVVbiosCaptureAcpiDeviceResolved",acpiResolved);

    const char *barFailure=(promRequested || factsRequested) ? mapBar0() : nullptr;
    const bool promMapped=promRequested && !barFailure && (UInt64)fBar0Map->getLength()>=kPromEnd;
    if (promRequested && !promMapped)
        setProperty("NVVbiosCapturePromSkipped",barFailure ? barFailure : "bar0-too-short-for-prom");
    setProperty("NVVbiosCapturePromMapped",promMapped);
    const NVGa107BootFacts bootFacts=(factsRequested && !barFailure)
        ? nvGa107ObserveBootFacts(vendor,device,&NVVbiosCaptureService::ioRead32,this)
        : NVGa107BootFacts{};

    NVVbiosAcquireIo io;
    io.acpiRom=acpiResolved ? &NVVbiosCaptureService::ioAcpiRom : nullptr;
    io.read32=promMapped ? &NVVbiosCaptureService::ioRead32 : nullptr;
    io.write32=nullptr;          // no write route exists in this service
    io.ctx=this;
    io.allowWrites=false;

    NVVbiosAcquirePolicy policy=nvVbiosAcquireDefaultPolicy();
    policy.tryAcpiRom=acpiResolved;
    policy.promMode=promMapped ? NV_VBIOS_PROM_MODE_READ_ONLY : NV_VBIOS_PROM_MODE_NONE;
    policy.useDebugFwsec=bootFacts.useDebugFwsec;

    // Heap, not stack: two results plus bookkeeping is too much for a kernel
    // stack frame that also holds everything above.
    NVVbiosAcquireOutcome *outcome=reinterpret_cast<NVVbiosAcquireOutcome *>(
        IOMalloc(sizeof(NVVbiosAcquireOutcome)));
    NVVbiosAcquireResult *rehearsal=reinterpret_cast<NVVbiosAcquireResult *>(
        IOMalloc(sizeof(NVVbiosAcquireResult)));
    if (!outcome || !rehearsal) {
        if (outcome) IOFree(outcome,sizeof(NVVbiosAcquireOutcome));
        if (rehearsal) IOFree(rehearsal,sizeof(NVVbiosAcquireResult));
        publishState("result-allocation-failed");
        releaseResources();
        registerService();
        return true;
    }

    const NVVbiosAcquireVerdict verdict=
        nvVbiosAcquire(&io,&policy,fImageA,fImageB,fImageCapacity,outcome);

    if (outcome->attemptCount>0u) {
        OSDictionary *attempt=copyAttemptDictionary(&outcome->attempts[0]);
        if (attempt) {
            setProperty("NVVbiosCaptureAttempt0",attempt);
            attempt->release();
        }
    }
    if (outcome->attemptCount>1u) {
        OSDictionary *attempt=copyAttemptDictionary(&outcome->attempts[1]);
        if (attempt) {
            setProperty("NVVbiosCaptureAttempt1",attempt);
            attempt->release();
        }
    }
    // Shadow-gate REHEARSAL (nvvbios-capture-prom=2 or 3), only when the
    // read-only capture did not succeed. With no write route it can do
    // exactly two things: read the candidate gate register, and -- if that
    // register's gate bit is already clear -- read PROM again. Its image is
    // never used; only its verdict and gate facts are published. It goes into
    // whichever staging buffer does NOT hold the selected image.
    if (promMapped && promArg>=2 && verdict!=NV_VBIOS_ACQ_OK) {
        NVVbiosAcquirePolicy gate=policy;
        gate.tryAcpiRom=false;
        gate.promMode=NV_VBIOS_PROM_MODE_SHADOW_GATE;
        gate.shadowGateRegister=(promArg==2)
            ? NV_VBIOS_SHADOW_GATE_REG_PCFG_0x50_UNVERIFIED
            : NV_VBIOS_SHADOW_GATE_REG_PBUS_NV_20_UNVERIFIED;
        gate.shadowGateMask=NV_VBIOS_SHADOW_GATE_MASK_BIT0_UNVERIFIED;
        UInt8 *scratch=(outcome->image==fImageA) ? fImageB : fImageA;
        (void)nvVbiosAcquireFromProm(&io,&gate,scratch,fImageCapacity,rehearsal);
        OSDictionary *attempt=copyAttemptDictionary(rehearsal);
        if (attempt) {
            dictNumber(attempt,"GateRegister",(UInt64)gate.shadowGateRegister);
            setProperty("NVVbiosCaptureGateRehearsal",attempt);
            attempt->release();
        }
    }

    const NVGa107FwsecFuse fwsecFuse=nvGa107ObserveFwsecFuse(
        bootFacts,*outcome,&NVVbiosCaptureService::ioRead32,this);
    setProperty("NVVbiosCaptureRefusedReads",(UInt64)fRefusedReads,32);
    if (fRefusedReads)
        setProperty("NVVbiosCaptureFirstRefusedReadOffset",(UInt64)fFirstRefusedReadOffset,32);
    OSDictionary *bootReport=factsRequested ? copyBootFacts(bootFacts,fwsecFuse,barFailure) : nullptr;

    // The exact PCI owner may have changed while ACPI and BAR0 were being
    // read. Re-check before letting the result stand. PCI reads only.
    const UInt16 currentVendor=fPCI->configRead16(kIOPCIConfigVendorID);
    const UInt16 currentDevice=fPCI->configRead16(kIOPCIConfigDeviceID);
    const UInt32 currentClassReg=fPCI->configRead32(kIOPCIConfigRevisionID);
    const bool stable=nvGa107PciIdentityStableAcrossStage(
        vendor,device,classReg,currentVendor,currentDevice,currentClassReg);
    if (stable && bootReport)
        setProperty("NVVbiosBootFacts",bootReport);
    OSSafeReleaseNULL(bootReport);
    const bool imagePublished=stable && publishOutcome(outcome,verdict);

    const UInt32 imageBytes=outcome->imageBytes;
    const UInt32 attempts=outcome->attemptCount;
    IOFree(outcome,sizeof(NVVbiosAcquireOutcome));
    IOFree(rehearsal,sizeof(NVVbiosAcquireResult));

    if (!stable) {
        invalidateCapture();
        publishState("pci-provider-changed-during-capture");
    } else if (attempts==0u) {
        publishState("no-source-available");
    } else if (!imagePublished) {
        publishState("image-property-publication-failed");
    } else if (verdict==NV_VBIOS_ACQ_OK) {
        publishState("complete-image-with-fwsec-published");
    } else if (imageBytes) {
        publishState("partial-image-published-see-verdict");
    } else {
        publishState("no-image-see-verdict");
    }

    // BAR0 and the staging buffers are not needed past this point; the ACPI
    // and PCI references go in stop().
    unmapBar0();
    IOFree(fImageA,fImageCapacity);
    fImageA=nullptr;
    IOFree(fImageB,fImageCapacity);
    fImageB=nullptr;
    fImageCapacity=0u;

    registerService();
    NVVBIOSLOG("%s; %u attempt(s), %u image byte(s); no device writes",
               nvVbiosAcquireVerdictName(verdict),(unsigned)attempts,(unsigned)imageBytes);
    return true;
}

void NVVbiosCaptureService::stop(IOService *provider)
{
    releaseResources();
    publishState("stopped");
    super::stop(provider);
}

namespace {
void addPciBar(OSDictionary *report, IOPCIDevice *pci, UInt8 reg,
               const char *addressKey, const char *lengthKey)
{
    IODeviceMemory *bar=pci->getDeviceMemoryWithRegister(reg);
    if (!bar) return;
    const IOByteCount bytes=bar->getLength();
    IOByteCount segmentBytes=0;
    const UInt64 physical=bar->getPhysicalSegment(0,&segmentBytes,kIOMemoryMapperNone);
    if (!physical || !bytes || segmentBytes!=bytes || bytes-1u>~physical) return;
    dictNumber(report,addressKey,physical,64);
    dictNumber(report,lengthKey,bytes,64);
}

void addPcieTopology(OSDictionary *report, IOPCIDevice *pci)
{
    // OpenRM compares the immediate upstream port with the root port.
    // Use the IOKit provider chain and record a result only if it exposes both.
    bool upstreamFound=false;
    for (IOService *node=pci->getProvider(); node; node=node->getProvider()) {
        IOPCIDevice *port=OSDynamicCast(IOPCIDevice,node);
        if (!port) continue;
        const UInt32 header=port->findPCICapability(kIOPCIPCIExpressCapability);
        if ((header&0xffu)!=kIOPCIPCIExpressCapability) return;
        const UInt32 type=(header >> 20u)&0xfu;
        if (type<4u || type>8u) return; // Root, switch, or PCI bridge port.
        if (!upstreamFound)
            dictNumber(report,"PcieUpstreamPortType",type);
        if (type==4u) { // PCI Express Root Port
            dictBool(report,"BehindBridge",upstreamFound);
            return;
        }
        upstreamFound=true;
    }
}
}

OSDictionary *NVVbiosCaptureService::copyBootFacts(const NVGa107BootFacts &facts,
                                                   const NVGa107FwsecFuse &fuse,
                                                   const char *barFailure)
{
    OSDictionary *report=OSDictionary::withCapacity(32);
    if (!report) return nullptr;
    dictString(report,"State",barFailure ? barFailure :
        (facts.targetConfirmed ? "sampled" : "ga107-identity-unconfirmed"));
    dictNumber(report,"PciId",fPCI->configRead32(kIOPCIConfigVendorID));
    dictNumber(report,"PciSubsystem",fPCI->configRead32(kIOPCIConfigSubSystemVendorID));
    dictNumber(report,"PciClassRevision",fPCI->configRead32(kIOPCIConfigRevisionID));
    dictNumber(report,"PciBus",fPCI->getBusNumber());
    dictNumber(report,"PciDevice",fPCI->getDeviceNumber());
    dictNumber(report,"PciFunction",fPCI->getFunctionNumber());
    addPciBar(report,fPCI,kIOPCIConfigBaseAddress0,"Bar0Physical","Bar0Bytes");
    addPciBar(report,fPCI,kIOPCIConfigBaseAddress1,"Bar1Physical","Bar1Bytes");
    addPciBar(report,fPCI,kIOPCIConfigBaseAddress3,"Bar3Physical","Bar3Bytes");

    UInt8 pcieOffset=0;
    const UInt32 pcieHeader=fPCI->findPCICapability(kIOPCIPCIExpressCapability,&pcieOffset);
    if ((pcieHeader&0xffu)!=kIOPCIPCIExpressCapability) pcieOffset=0;
    const auto pcie=nvGa107ReadPcieCapabilities(pcieOffset,
        [](void *ctx, NVU32 offset) -> NVU32 {
            return static_cast<IOPCIDevice *>(ctx)->configRead32((UInt8)offset);
        },fPCI);
    if (pcie.sampled) {
        dictNumber(report,"PcieCapabilityOffset",pcieOffset);
        dictNumber(report,"PcieDeviceCapabilities",pcie.device);
        dictNumber(report,"PcieLinkCapabilities",pcie.link);
        if (nvGa107BootRegisterReadable(pcie.device))
            dictBool(report,"FlrSupported",nvGa107FlrSupported(pcie));
    }
    addPcieTopology(report,fPCI);
    if (facts.targetConfirmed) {
        dictNumber(report,"Boot0",facts.chipId0);
        dictNumber(report,"Boot42",facts.boot42);
        dictNumber(report,"Bar0WidthRaw",facts.bar0WidthRaw);
        if (nvGa107BootRegisterReadable(facts.bar0WidthRaw))
            dictBool(report,"Bar0Supports64Bit",nvGa107Bar0Supports64Bit(facts));
        dictBool(report,"DebugFuseReadable",facts.debugFuseReadable);
        if (facts.debugFuseReadable) {
            dictNumber(report,"DebugFuseRaw",facts.debugFuseRaw);
            dictBool(report,"UseDebugFwsec",facts.useDebugFwsec);
        }
        dictNumber(report,"GspHwcfgRaw",facts.gsp.raw);
        dictNumber(report,"GspImemBytes",facts.gsp.imemBytes);
        dictNumber(report,"GspDmemBytes",facts.gsp.dmemBytes);
        dictNumber(report,"Sec2HwcfgRaw",facts.sec2.raw);
        dictNumber(report,"Sec2ImemBytes",facts.sec2.imemBytes);
        dictNumber(report,"Sec2DmemBytes",facts.sec2.dmemBytes);
        dictNumber(report,"GspHwcfg2Raw",facts.gspHwcfg2);
        if (nvGa107BootRegisterReadable(facts.gspHwcfg2))
            dictBool(report,"GspRiscvEnabled",nvFalconIsRiscvCapable(facts.gspHwcfg2));
        if (fuse.descriptorRead) {
            dictNumber(report,"FwsecUcodeId",fuse.ucodeId);
            dictNumber(report,"FwsecSignatureVersions",fuse.signatureVersions);
        }
        if (fuse.registerOffset) {
            dictNumber(report,"FwsecFuseRegister",fuse.registerOffset);
            dictBool(report,"FwsecFuseReadable",fuse.readable);
            if (fuse.readable) {
                dictNumber(report,"FwsecFuseRaw",fuse.raw);
                dictNumber(report,"FwsecFuseVersion",fuse.version);
                dictBool(report,"FwsecSignatureVersionPresent",nvGa107FwsecSignatureVersionPresent(fuse));
            }
        }
    }
    return report;
}
