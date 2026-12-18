// SPDX-License-Identifier: MIT
// Portable macOS Userspace C++ Client SDK for the GA107 (RTX 3050 Mobile)
// 32-Selector IOUserClient Driver ABI v3 (selectors 0..31).
//
// Transport-agnostic:
//   - On macOS: supply an IOConnectCallStructMethod callback via NVGa107ClientTransport.
//   - Offline / tests: inject nvGa107UcDispatchV3Call610 or NVGa107UserClientSession.
//
// Zero external dependencies beyond phase0-kext/NVGa107UserClientV3610.hpp.

#ifndef NV3050_CLIENT_SDK_HPP
#define NV3050_CLIENT_SDK_HPP

#include "NVGa107UserClientV3610.hpp"

struct NVGa107ClientTransport {
    NVGa107UcStatus (*callStruct)(
        void *ctx, NVU32 selector,
        const void *inBuf, NVU32 inBytes,
        void *outBuf, NVU32 outBytes);
    void *ctx;
};

class NVGa107Client {
public:
    explicit NVGa107Client(NVGa107ClientTransport transport = {}) : fTransport(transport) {}

    bool isConnected() const { return fTransport.callStruct != nullptr; }

    NVGa107UcStatus queryStatus(NVGa107UcStatusOut *out) const
    {
        return call(NV_GA107_UC_SEL_GET_STATUS, nullptr, 0u, out, sizeof(*out));
    }

    NVGa107UcStatus queryCapabilities(NVGa107UcCapabilitiesOut *out) const
    {
        return call(NV_GA107_UC_SEL_GET_CAPABILITIES, nullptr, 0u, out, sizeof(*out));
    }

    NVGa107UcStatus queryTelemetry(NVGa107UcTelemetryOut *out) const
    {
        return call(NV_GA107_UC_SEL_QUERY_TELEMETRY, nullptr, 0u, out, sizeof(*out));
    }

    NVGa107UcStatus setPerfState(const NVGa107UcSetPerfIn &in) const
    {
        return call(NV_GA107_UC_SEL_SET_PERF_STATE, &in, sizeof(in), nullptr, 0u);
    }

    NVGa107UcStatus boostToMax(bool cudaWorkload, NVU32 durationSec) const
    {
        NVGa107UcSetPerfIn in = {};
        in.applyMask = NV_GA107_UC_PERF_APPLY_BOOST_BIT;
        in.boostCmd = NV_GA107_PERF_BOOST_CMD_TO_MAX;
        in.boostCuda = cudaWorkload ? 1u : 0u;
        in.boostDurationSec = durationSec;
        return setPerfState(in);
    }

    NVGa107UcStatus clearBoost() const
    {
        NVGa107UcSetPerfIn in = {};
        in.applyMask = NV_GA107_UC_PERF_APPLY_BOOST_BIT;
        in.boostCmd = NV_GA107_PERF_BOOST_CMD_CLEAR;
        return setPerfState(in);
    }

    NVGa107UcStatus setPowerSource(NVU32 powerSource, NVU32 auxPowerState) const
    {
        NVGa107UcSetPerfIn in = {};
        in.applyMask = NV_GA107_UC_PERF_APPLY_POWER_SRC_BIT | NV_GA107_UC_PERF_APPLY_AUX_PWR_BIT;
        in.powerSource = powerSource;
        in.auxPowerState = auxPowerState;
        return setPerfState(in);
    }

    NVGa107UcStatus allocateHostBuffer(NVGspWprU64 bytes, NVU32 os02Flags,
                                       NVGa107UcRegisterBufferOut *out) const
    {
        const NVGa107UcRegisterBufferIn in = {bytes, os02Flags, 0u};
        return call(NV_GA107_UC_SEL_REGISTER_BUFFER, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus freeHostBuffer(NVU32 slot, NVGa107UcSimpleOut *out = nullptr) const
    {
        const NVGa107UcUnregisterBufferIn in = {slot, 0u};
        NVGa107UcSimpleOut local = {};
        return call(NV_GA107_UC_SEL_UNREGISTER_BUFFER, &in, sizeof(in),
                    out ? out : &local, sizeof(local));
    }

    NVGa107UcStatus allocateVramBuffer(NVGspWprU64 bytes, NVGspWprU64 alignBytes,
                                       NVU32 coherency, NVGa107UcAllocVidmemOut *out) const
    {
        const NVGa107UcAllocVidmemIn in = {bytes, alignBytes, coherency, 0u};
        return call(NV_GA107_UC_SEL_ALLOC_VIDMEM, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus freeVramBuffer(NVU32 slot, NVGa107UcSimpleOut *out = nullptr) const
    {
        const NVGa107UcFreeVidmemIn in = {slot, 0u};
        NVGa107UcSimpleOut local = {};
        return call(NV_GA107_UC_SEL_FREE_VIDMEM, &in, sizeof(in),
                    out ? out : &local, sizeof(local));
    }

    NVGa107UcStatus copyBuffers(const NVGa107UcCopyBuffersIn &in, NVGa107UcSubmitOut *out) const
    {
        return call(NV_GA107_UC_SEL_COPY_BUFFERS, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus initCompute(const NVGa107UcInitComputeIn &in, NVGa107UcSubmitOut *out) const
    {
        return call(NV_GA107_UC_SEL_INIT_COMPUTE, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus dispatchCompute(const NVGa107UcDispatchComputeIn &in, NVGa107UcSubmitOut *out) const
    {
        return call(NV_GA107_UC_SEL_DISPATCH_COMPUTE, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus clear3d(const NVGa107Uc3dClearIn &in, NVGa107UcSubmitOut *out) const
    {
        return call(NV_GA107_UC_SEL_3D_CLEAR, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus drawIndexed3d(const NVGa107Uc3dDrawIndexedIn &in, NVGa107UcSubmitOut *out) const
    {
        return call(NV_GA107_UC_SEL_3D_DRAW_INDEXED, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus submitTexturedRenderPass(const NVGa107Uc3dTexturedPassIn &in,
                                             NVGa107UcSubmitOut *out) const
    {
        return call(NV_GA107_UC_SEL_3D_TEXTURED_PASS, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus offloadToIntel(const NVGa107UcOffloadIn &in, NVGa107UcOffloadOut *out) const
    {
        return call(NV_GA107_UC_SEL_OFFLOAD_TO_INTEL, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus recoverFaultedChannel(NVGa107RecoveryEngine610 engine, NVU32 resetReason,
                                          NVGa107UcRecoverChannelOut *out) const
    {
        const NVGa107UcRecoverChannelIn in = {static_cast<NVU32>(engine), resetReason, 0u, 0u};
        return call(NV_GA107_UC_SEL_RECOVER_CHANNEL, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus getEventSummary(NVGa107UcEventSummaryOut *out) const
    {
        return call(NV_GA107_UC_SEL_GET_EVENT_SUMMARY, nullptr, 0u, out, sizeof(*out));
    }

    NVGa107UcStatus popPostEvent(NVGa107UcPopPostEventOut *out) const
    {
        return call(NV_GA107_UC_SEL_POP_POST_EVENT, nullptr, 0u, out, sizeof(*out));
    }

    NVGa107UcStatus queryDeviceDescriptor(NVGa107DeviceDescriptor610 *out) const
    {
        return call(NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR, nullptr, 0u, out, sizeof(*out));
    }

    NVGa107UcStatus queryMetalLimits(NVGa107UcMetalLimitsOut *out) const
    {
        return call(NV_GA107_UC_SEL_QUERY_METAL_LIMITS, nullptr, 0u, out, sizeof(*out));
    }

    NVGa107UcStatus setTsgQos(NVU32 engine, NVGa107TsgQosProfile610 profile) const
    {
        const NVGa107UcSetTsgQosIn in = {engine, static_cast<NVU32>(profile), 0u, 0u};
        return call(NV_GA107_UC_SEL_SET_TSG_QOS, &in, sizeof(in), nullptr, 0u);
    }

    NVGa107UcStatus flushL2Cache(NVU32 aperture, NVU32 actionFlags) const
    {
        const NVGa107UcFlushL2In in = {aperture, actionFlags, 0u, 0u};
        return call(NV_GA107_UC_SEL_FLUSH_L2_CACHE, &in, sizeof(in), nullptr, 0u);
    }

    NVGa107UcStatus setPcieControl(NVU32 applyMask, bool enableAspm, NVU32 speedCode) const
    {
        const NVGa107UcPcieControlIn in = {applyMask, enableAspm ? 1u : 0u, speedCode, 0u};
        return call(NV_GA107_UC_SEL_PCIE_CONTROL, &in, sizeof(in), nullptr, 0u);
    }

    NVGa107UcStatus controlGc6(bool enter, NVU32 flavorId, NVU32 stepMask,
                               bool isRtd3, bool cutCoreRail,
                               NVGa107UcGc6ControlOut *out) const
    {
        const NVU32 flags = (isRtd3 ? 1u : 0u) | (cutCoreRail ? 2u : 0u);
        const NVGa107UcGc6ControlIn in = {enter ? 1u : 0u, flavorId, stepMask, flags};
        return call(NV_GA107_UC_SEL_GC6_CONTROL, &in, sizeof(in), out, sizeof(*out));
    }

    // --- V3 ABI Selectors (24..31) ---
    NVGa107UcStatus queryExtendedAudit(NVGa107UcExtendedAuditSummaryOut *out) const
    {
        return call(NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, nullptr, 0u, out, sizeof(*out));
    }

    NVGa107UcStatus vaspaceSparseOp(bool reserve, NVGspWprU64 pageSize,
                                    NVGspWprU64 virtAddrLo, NVGspWprU64 virtAddrHi) const
    {
        const NVGa107UcVaspaceSparseOpIn in = {reserve ? 1u : 0u, 0u, pageSize, virtAddrLo, virtAddrHi};
        return call(NV_GA107_UC_SEL_VASPACE_SPARSE_OP, &in, sizeof(in), nullptr, 0u);
    }

    NVGa107UcStatus iommuSysmemOp(NVU32 allocationSlot, bool map, NVGa107UcIommuSysmemOpOut *out) const
    {
        const NVGa107UcIommuSysmemOpIn in = {allocationSlot, map ? 1u : 0u, 0u, 0u};
        return call(NV_GA107_UC_SEL_IOMMU_SYSMEM_OP, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus encodeMetal3Frame(const NVGa107UcMetal3FrameIn &in, NVGa107UcMetal3FrameOut *out) const
    {
        return call(NV_GA107_UC_SEL_ENCODE_METAL3_FRAME, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus blitVramFill(NVU32 allocationSlot, NVU32 elementCount, bool fill64Bit,
                                 NVU32 constLo, NVU32 constHi, NVGa107UcVramFillOut *out) const
    {
        const NVGa107UcVramFillIn in = {
            allocationSlot, elementCount, fill64Bit ? 1u : 0u, constLo, constHi, 0u, 0u, 0u
        };
        return call(NV_GA107_UC_SEL_BLIT_VRAM_FILL, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus surfaceMemCtrl(const NVGa107UcSurfaceMemCtrlIn &in, NVGa107UcSurfaceMemCtrlOut *out) const
    {
        return call(NV_GA107_UC_SEL_SURFACE_MEM_CTRL, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus perfIdleControl(const NVGa107UcPerfIdleIn &in, NVGa107UcPerfIdleOut *out) const
    {
        return call(NV_GA107_UC_SEL_PERF_IDLE_CONTROL, &in, sizeof(in), out, sizeof(*out));
    }

    NVGa107UcStatus adminRcWatchdog(const NVGa107UcAdminRcWatchdogIn &in, NVGa107UcAdminRcWatchdogOut *out) const
    {
        return call(NV_GA107_UC_SEL_ADMIN_RC_WATCHDOG, &in, sizeof(in), out, sizeof(*out));
    }

private:
    NVGa107UcStatus call(NVU32 sel, const void *inBuf, NVU32 inBytes,
                         void *outBuf, NVU32 outBytes) const
    {
        if (!fTransport.callStruct) return NV_GA107_UC_ERR_ARGUMENT;
        return fTransport.callStruct(fTransport.ctx, sel, inBuf, inBytes, outBuf, outBytes);
    }

    NVGa107ClientTransport fTransport;
};

#endif // NV3050_CLIENT_SDK_HPP
