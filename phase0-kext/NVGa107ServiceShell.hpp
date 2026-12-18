// SPDX-License-Identifier: MIT
// Shipping Apple IOKit IOService PCIe / BAR0 / IOPowerManagement / Interrupt
// Lifecycle Core for GA107 (RTX 3050 Mobile), bridging IOPCIDevice,
// IODeviceMemory, IOMemoryMap, IOPMPowerState, IOLock, and IOUserClient
// admission directly into NVGa107DriverLifecycle.hpp & NVGa107UserClientShell.hpp.
//
// Zero raw BAR0 pointer writes; zero C++ heap new/delete; compiles cleanly
// against Apple Kernel.framework headers AND tests/kextshim/.

#ifndef NV_GA107_SERVICE_SHELL_HPP
#define NV_GA107_SERVICE_SHELL_HPP

#include <IOKit/IODeviceMemory.h>
#include <IOKit/IOLocks.h>
#include <IOKit/IOMemoryDescriptor.h>
#include <IOKit/IOService.h>
#include <IOKit/pci/IOPCIDevice.h>
#include <IOKit/pwr_mgt/IOPMpowerState.h>

#include "NVGa107DriverLifecycle.hpp"
#include "NVGa107UserClientShell.hpp"

#define NV_GA107_MIN_BAR0_BYTES    (16ull * 1024ull * 1024ull)
#define NV_GA107_PM_STATE_SLEEP    0ul
#define NV_GA107_PM_STATE_ON       1ul
#define NV_GA107_PM_STATE_COUNT    2ul

struct NVGa107ServicePciSnapshot {
    UInt16 vendorId;
    UInt16 deviceId;
    UInt16 subsysVendorId;
    UInt16 subsysDeviceId;
    UInt8 revisionId;
    UInt8 bus;
    UInt8 device;
    UInt8 function;
    IOByteCount bar0Length;
    IOPhysicalAddress bar0Phys;
    bool valid;
};

class NVGa107ServiceCore {
public:
    NVGa107ServiceCore() = default;
    NVGa107ServiceCore(const NVGa107ServiceCore &) = delete;
    NVGa107ServiceCore &operator=(const NVGa107ServiceCore &) = delete;

    static void fillPowerStates(IOPMPowerState outStates[NV_GA107_PM_STATE_COUNT])
    {
        if (!outStates) return;
        outStates[NV_GA107_PM_STATE_SLEEP] = {
            kIOPMPowerStateVersion1, 0ul, 0ul, 0ul, 0ul, 0ul, 0ul, 0ul, 0ul, 0ul, 0ul, 0ul
        };
        outStates[NV_GA107_PM_STATE_ON] = {
            kIOPMPowerStateVersion1,
            kIOPMDeviceUsable | kIOPMPowerOn,
            kIOPMPowerOn,
            kIOPMPowerOn,
            0ul, 0ul, 0ul, 0ul, 0ul, 0ul, 0ul, 0ul
        };
    }

    // For IOService::start(IOPCIDevice *pci): validates NVIDIA PCI vendor,
    // enables memory + bus-master, maps BAR0 (>= 16 MiB), and creates serialization lock.
    bool attachPciAndMapBar0(IOPCIDevice *pci)
    {
        if (fLock || fPCI || !pci) return false;
        const UInt16 vendor = pci->configRead16(kIOPCIConfigVendorID);
        const UInt16 devId = pci->configRead16(kIOPCIConfigDeviceID);
        if (vendor != 0x10deu || !devId || devId == 0xffffu) return false;

        IODeviceMemory *bar0Mem = pci->getDeviceMemoryWithIndex(0u);
        if (!bar0Mem) return false;
        const IOByteCount bar0Len = bar0Mem->getLength();
        if (bar0Len < NV_GA107_MIN_BAR0_BYTES) return false;

        pci->setMemoryEnable(true);
        pci->setBusMasterEnable(true);

        IOMemoryMap *bar0Map = bar0Mem->map();
        if (!bar0Map) return false;

        IOLock *lock = IOLockAlloc();
        if (!lock) {
            bar0Map->release();
            return false;
        }

        pci->retain();
        fPCI = pci;
        fBar0Map = bar0Map;
        fLock = lock;
        fPciInfo = {};
        fPciInfo.vendorId = vendor;
        fPciInfo.deviceId = devId;
        fPciInfo.subsysVendorId = pci->configRead16(kIOPCIConfigSubSystemVendorID);
        fPciInfo.subsysDeviceId = pci->configRead16(kIOPCIConfigSubSystemID);
        fPciInfo.revisionId = pci->configRead8(kIOPCIConfigRevisionID);
        fPciInfo.bus = pci->getBusNumber();
        fPciInfo.device = pci->getDeviceNumber();
        fPciInfo.function = pci->getFunctionNumber();
        fPciInfo.bar0Length = bar0Len;
        fPciInfo.bar0Phys = bar0Mem->getPhysicalAddress();
        fPciInfo.valid = true;

        nvGa107LifecycleInit610(&fLifecycle);
        return true;
    }

    // Activate runtime after GSP boot & RM bootstrap complete.
    NVGa107LifecycleStatus610 activateRuntime(
        const NVGa107GpuRuntime610 *rt,
        const NVGa107IntrIo610 *bar0Io,
        NVU32 intrTopMask,
        const NVU32 intrLeafMasks[NV_GA107_CPU_INTR_LEAF_COUNT])
    {
        if (!fLock) return NV_LIFE610_ERR_STATE;
        IOLockLock(fLock);
        const auto st = nvGa107DriverActivate610(&fLifecycle, rt, bar0Io, intrTopMask, intrLeafMasks);
        IOLockUnlock(fLock);
        return st;
    }

    // For IOService::newUserClient(...): checks lifecycle LIVE + event health under lock.
    bool canAcceptUserClient(const NVGa107GpuRuntime610 *rt) const
    {
        if (!fLock) return false;
        IOLockLock(fLock);
        const bool ok = nvGa107DriverMayAcceptUserClient610(&fLifecycle, rt);
        IOLockUnlock(fLock);
        return ok;
    }

    // For IOInterruptEventSource action: services Ampere CPU interrupts under lock.
    NVGa107LifecycleStatus610 handleInterrupt(
        NVGa107GpuRuntime610 *rt,
        const NVGa107IntrIo610 *bar0Io,
        NVGa107IntrSnapshot610 *snapOut)
    {
        if (!fLock) return NV_LIFE610_ERR_STATE;
        IOLockLock(fLock);
        const auto st = nvGa107DriverServiceInterrupt610(&fLifecycle, rt, bar0Io, snapOut);
        IOLockUnlock(fLock);
        return st;
    }

    // For IOService::setPowerState(powerStateOrdinal, whatDevice):
    //   ordinal 0 (SLEEP) -> nvGa107DriverEnterSleep610(S3)
    //   ordinal 1 (ON)    -> nvGa107DriverResumeFromSleep610 (no-op if already LIVE)
    // Always returns kIOPMAckImplied after updating lifecycle state!
    IOReturn handleSetPowerState(
        unsigned long powerStateOrdinal,
        NVGa107GpuRuntime610 *rt,
        NVAmpere3dChannelState610 *opt3dChannel,
        const NVGspCeSubmitState610 *opt3dSubmit,
        const NVGspRpc610Io *rmIo,
        const NVGspRunTiming *timing,
        const NVGspRpc610Budget *rmBudget,
        const NVGa107IntrIo610 *bar0Io,
        const NVGa107QuiesceBudget610 *qBudget,
        unsigned char *shared, NVU32 sharedCapacity,
        NVGspRmBootstrap610Workspace *ws,
        const NVGa107BootObligations *currentBootOb,
        NVGa107QuiesceResult610 *quiesceOut,
        NVGa107LifecycleStatus610 *statusOut)
    {
        if (statusOut) *statusOut = NV_LIFE610_ERR_STATE;
        if (!fLock) return kIOPMAckImplied;

        IOLockLock(fLock);
        NVGa107LifecycleStatus610 st = NV_LIFE610_OK;
        if (powerStateOrdinal == NV_GA107_PM_STATE_SLEEP) {
            if (fLifecycle.state == NV_DRV_STATE_LIVE) {
                st = nvGa107DriverEnterSleep610(
                    &fLifecycle, rt, opt3dChannel, opt3dSubmit,
                    rmIo, timing, rmBudget, bar0Io, qBudget,
                    shared, sharedCapacity, ws,
                    NV_GSP_UNLOAD_SUSPEND_S3, currentBootOb, quiesceOut);
            }
        } else if (powerStateOrdinal == NV_GA107_PM_STATE_ON) {
            if (fLifecycle.state == NV_DRV_STATE_SUSPENDED_CLEAN) {
                st = nvGa107DriverResumeFromSleep610(&fLifecycle, rt, bar0Io);
            } else if (fLifecycle.state != NV_DRV_STATE_LIVE) {
                st = NV_LIFE610_ERR_STATE;
            }
        } else {
            st = NV_LIFE610_ERR_ARGUMENT;
        }
        IOLockUnlock(fLock);
        if (statusOut) *statusOut = st;
        return kIOPMAckImplied;
    }

    // Publish all 20 typed GA107 hardware discovery properties into Apple IORegistry!
    static bool publishHardwareProfile(
        IOService *svc,
        const NVGa107DeviceDescriptor610 *desc,
        NVU32 *publishedCountOut = nullptr)
    {
        if (publishedCountOut) *publishedCountOut = 0u;
        if (!svc || !desc) return false;
        NVGa107IorPropertyTable610 tbl = {};
        if (!nvGa107BuildIorPropertyTable610(desc, &tbl)) return false;

        NVU32 published = 0u;
        for (NVU32 i = 0u; i < tbl.count; ++i) {
            const auto &e = tbl.entries[i];
            bool ok = false;
            if (e.type == NV_IOR_PROP_STRING)
                ok = svc->setProperty(e.key, e.strValue);
            else if (e.type == NV_IOR_PROP_UINT64)
                ok = svc->setProperty(e.key, static_cast<unsigned long long>(e.u64Value), 64u);
            else if (e.type == NV_IOR_PROP_BOOL)
                ok = svc->setProperty(e.key, e.boolValue);
            if (!ok) return false;
            ++published;
        }
        if (publishedCountOut) *publishedCountOut = published;
        return true;
    }

    // Publish 10 extended 8-stage GA107 silicon audit telemetry keys into Apple IORegistry!
    static bool publishExtendedAuditSummary(
        IOService *svc,
        const NVGa107ExtendedAuditReport610 *rep,
        NVU32 *publishedCountOut = nullptr)
    {
        if (publishedCountOut) *publishedCountOut = 0u;
        if (!svc || !rep) return false;
        NVGa107UcExtendedAuditSummaryOut sum = {};
        nvGa107UcBuildExtendedSummary(rep, &sum);

        bool ok = true;
        ok = ok && svc->setProperty("NVExtAuditVerdict", static_cast<unsigned long long>(sum.verdict), 64u);
        ok = ok && svc->setProperty("NVExtLiveSilicon", sum.isLiveSilicon != 0u);
        ok = ok && svc->setProperty("NVExtGspFirmwareVersion", sum.gspFirmwareVersion);
        ok = ok && svc->setProperty("NVExtGspHeapUtilPct", static_cast<unsigned long long>(sum.gspHeapUtilizationPct), 64u);
        ok = ok && svc->setProperty("NVExtAllGa107Classes", (sum.capabilityFlags & NV_UC_EXT_CAP_ALL_GA107_CLASSES) != 0u);
        ok = ok && svc->setProperty("NVExtSem64Supported", (sum.capabilityFlags & NV_UC_EXT_CAP_SEM64) != 0u);
        ok = ok && svc->setProperty("NVExtWpr2SizeMiB", static_cast<unsigned long long>(sum.wpr2SizeMiB), 64u);
        ok = ok && svc->setProperty("NVExtStaticBar1SizeMiB", static_cast<unsigned long long>(sum.staticBar1SizeMiB), 64u);
        ok = ok && svc->setProperty("NVExtZcullAliquotTotal", static_cast<unsigned long long>(sum.zcullAliquotTotal), 64u);
        ok = ok && svc->setProperty("NVExtRcErrorCount", static_cast<unsigned long long>(sum.rcErrorCount), 64u);
        if (!ok) return false;
        if (publishedCountOut) *publishedCountOut = 10u;
        return true;
    }

    // For IOService::stop(): unmaps BAR0, releases retained IOPCIDevice, frees IOLock.
    void detachAndRelease()
    {
        IOMemoryMap *bar0Map = nullptr;
        IOPCIDevice *pci = nullptr;
        IOLock *lock = fLock;
        if (lock) {
            IOLockLock(lock);
            bar0Map = fBar0Map;
            pci = fPCI;
            fBar0Map = nullptr;
            fPCI = nullptr;
            fLock = nullptr;
            fLifecycle.state = NV_DRV_STATE_STOPPED;
            IOLockUnlock(lock);
            IOLockFree(lock);
        }
        if (bar0Map) bar0Map->release();
        if (pci) pci->release();
        fPciInfo = {};
    }

    const NVGa107ServicePciSnapshot &pciInfo() const { return fPciInfo; }
    NVGa107DriverPowerState610 powerState() const { return fLifecycle.state; }
    const NVGa107DriverLifecycle610 &lifecycle() const { return fLifecycle; }
    IOMemoryMap *bar0Map() const { return fBar0Map; }

private:
    IOLock *fLock = nullptr;
    IOPCIDevice *fPCI = nullptr;
    IOMemoryMap *fBar0Map = nullptr;
    NVGa107ServicePciSnapshot fPciInfo = {};
    NVGa107DriverLifecycle610 fLifecycle = {};
};

#endif // NV_GA107_SERVICE_SHELL_HPP
