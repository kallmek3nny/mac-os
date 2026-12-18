// SPDX-License-Identifier: MIT
// High-Level Portable macOS Metal-Style GPU Device, Hardware TIC/TSC Descriptor
// Pool Manager, and Textured Render-Pass Encoder for the GA107 (RTX 3050 Mobile)
// driver stack.
//
// Layered strictly over:
//   - tools/nv3050-client.hpp (18-selector NVGa107Client SDK)
//   - phase0-kext/NVAmpereTexSampler610.hpp (32-byte clc597tex.h TIC/TSC encoders)
//
// Zero external frameworks; compiles identically on macOS (real IOConnect) and
// Windows/Linux (offline mock or in-process kernel shell).

#ifndef NV3050_METAL_BRIDGE_HPP
#define NV3050_METAL_BRIDGE_HPP

#include "nv3050-client.hpp"
#include "NVAmpereTexSampler610.hpp"
#include <cstring>

struct NV3050BufferHandle {
    NVU32 slot;
    NVGspWprU64 gpuVa;
    NVGspWprU64 bytes;
    bool isVram;
    bool valid;
};

struct NV3050TextureHandle {
    NV3050BufferHandle backing;
    NVU32 width;
    NVU32 height;
    NVU32 strideBytes;
    NVU32 ticIndex;
    bool hasTic;
    bool valid;
};

struct NV3050SamplerHandle {
    NVU32 tscIndex;
    bool valid;
};

class NV3050MetalDevice {
public:
    NV3050MetalDevice() = default;

    bool initialize(const NVGa107Client &client,
                    NVU32 ticPoolSlot, unsigned char *ticPoolCpu, NVU32 ticCapacity,
                    NVU32 tscPoolSlot, unsigned char *tscPoolCpu, NVU32 tscCapacity,
                    NVU32 pushSlot, NVU32 fenceSlot)
    {
        if (!client.isConnected() || !ticPoolCpu || !tscPoolCpu || !ticCapacity || !tscCapacity)
            return false;
        fClient = client;
        fTicPoolSlot = ticPoolSlot; fTicPoolCpu = ticPoolCpu; fTicCap = ticCapacity; fTicUsed = 0u;
        fTscPoolSlot = tscPoolSlot; fTscPoolCpu = tscPoolCpu; fTscCap = tscCapacity; fTscUsed = 0u;
        fPushSlot = pushSlot; fFenceSlot = fenceSlot;
        fInitialized = (fClient.queryStatus(&fLastStatus) == NV_GA107_UC_OK);
        fHasDesc = fInitialized && (fClient.queryDeviceDescriptor(&fDesc) == NV_GA107_UC_OK);
        fHasLimits = fInitialized && (fClient.queryMetalLimits(&fLimits) == NV_GA107_UC_OK);
        return fInitialized;
    }

    bool isInitialized() const { return fInitialized; }
    bool hasDeviceDescriptor() const { return fHasDesc; }
    bool hasMetalLimits() const { return fHasLimits; }
    const NVGa107DeviceDescriptor610 &deviceDescriptor() const { return fDesc; }
    const NVGa107UcMetalLimitsOut &metalLimits() const { return fLimits; }
    const char *deviceName() const { return fHasDesc ? fDesc.marketingName : "GA107"; }
    const char *uuidString() const { return fHasDesc ? fDesc.uuidString : ""; }
    NVGspWprU64 registryID() const { return fHasDesc ? fDesc.registryId : 0ull; }
    const NVGa107Client &client() const { return fClient; }
    NVU32 ticPoolSlot() const { return fTicPoolSlot; }
    NVU32 ticUsed() const { return fTicUsed; }
    NVU32 tscPoolSlot() const { return fTscPoolSlot; }
    NVU32 tscUsed() const { return fTscUsed; }
    NVU32 pushSlot() const { return fPushSlot; }
    NVU32 fenceSlot() const { return fFenceSlot; }

    // Allocate a GDDR6 VRAM 2D BGRA8 render target and write its 32-byte
    // clc597tex.h Pitch TIC descriptor directly into the mapped TIC pool!
    NV3050TextureHandle createRenderTargetBgra8(NVU32 width, NVU32 height, bool srgb)
    {
        NV3050TextureHandle tex = {};
        if (!fInitialized || !width || !height || fTicUsed >= fTicCap) return tex;
        const NVU32 stride = ((width * 4u) + 255u) & ~255u;
        const NVGspWprU64 bytes = static_cast<NVGspWprU64>(stride) * height;
        NVGa107UcAllocVidmemOut vOut = {};
        if (fClient.allocateVramBuffer(bytes, 0x100000ull, NV_GSP_OS02_COH_UNCACHED, &vOut) != NV_GA107_UC_OK)
            return tex;

        NVAmpereTexHeader tic = {};
        if (nvAmpereBuildPitchBgra8TexHeader(vOut.gpuVa, width, height, stride, srgb, true, &tic) != NV_GSP_RM610_OK) {
            (void)fClient.freeVramBuffer(vOut.slot);
            return tex;
        }
        const NVU32 idx = fTicUsed++;
        std::memcpy(fTicPoolCpu + idx * NV_C597_TIC_BYTES, tic.words, NV_C597_TIC_BYTES);

        tex.backing = {vOut.slot, vOut.gpuVa, vOut.alignedBytes, true, true};
        tex.width = width;
        tex.height = height;
        tex.strideBytes = stride;
        tex.ticIndex = idx;
        tex.hasTic = true;
        tex.valid = true;
        return tex;
    }

    // Allocate a GDDR6 VRAM ZF32 depth target (no TIC required).
    NV3050TextureHandle createDepthTargetZf32(NVU32 width, NVU32 height)
    {
        NV3050TextureHandle tex = {};
        if (!fInitialized || !width || !height) return tex;
        const NVGspWprU64 bytes = static_cast<NVGspWprU64>(width) * height * 4ull;
        NVGa107UcAllocVidmemOut vOut = {};
        if (fClient.allocateVramBuffer(bytes, 0x100000ull, NV_GSP_OS02_COH_UNCACHED, &vOut) != NV_GA107_UC_OK)
            return tex;
        tex.backing = {vOut.slot, vOut.gpuVa, vOut.alignedBytes, true, true};
        tex.width = width; tex.height = height; tex.strideBytes = width * 4u;
        tex.valid = true;
        return tex;
    }

    // Build and upload a 32-byte hardware Texture Sampler Control (TSC) descriptor.
    NV3050SamplerHandle createLinearSampler(NVU32 maxAnisotropy, bool srgb)
    {
        NV3050SamplerHandle h = {};
        if (!fInitialized || fTscUsed >= fTscCap) return h;
        const NVAmpereSamplerConfig cfg = {
            NV_C597_SAMP_ADDR_CLAMP_TO_EDGE, NV_C597_SAMP_ADDR_CLAMP_TO_EDGE, NV_C597_SAMP_ADDR_CLAMP_TO_EDGE,
            NV_C597_SAMP_MAG_LINEAR,
            maxAnisotropy > 0u ? NV_C597_SAMP_MIN_ANISO : NV_C597_SAMP_MIN_LINEAR,
            NV_C597_SAMP_MIP_LINEAR,
            maxAnisotropy, false, 0u, srgb, false, 0u, 0x0d00u,
            {0u, 0u, 0u, 0x3f800000u}
        };
        NVAmpereTexSampler tsc = {};
        if (nvAmpereBuildTexSampler(&cfg, &tsc) != NV_GSP_RM610_OK) return h;
        const NVU32 idx = fTscUsed++;
        std::memcpy(fTscPoolCpu + idx * NV_C597_TSC_BYTES, tsc.words, NV_C597_TSC_BYTES);
        h.tscIndex = idx;
        h.valid = true;
        return h;
    }

    NVGa107UcStatus destroyTexture(NV3050TextureHandle *tex)
    {
        if (!tex || !tex->valid || !tex->backing.valid) return NV_GA107_UC_ERR_ARGUMENT;
        const auto st = tex->backing.isVram
            ? fClient.freeVramBuffer(tex->backing.slot)
            : fClient.freeHostBuffer(tex->backing.slot);
        if (st == NV_GA107_UC_OK) *tex = {};
        return st;
    }

    NVGa107UcStatus beginWorkloadBoost(NVU32 durationSec = 60u) const
    {
        return fInitialized ? fClient.boostToMax(true, durationSec) : NV_GA107_UC_ERR_ARGUMENT;
    }

    NVGa107UcStatus endWorkloadBoost() const
    {
        return fInitialized ? fClient.clearBoost() : NV_GA107_UC_ERR_ARGUMENT;
    }

    NVGa107UcStatus recoverFrom3dHang(NVGa107UcRecoverChannelOut *out) const
    {
        return fInitialized
            ? fClient.recoverFaultedChannel(NV_RECOVERY_ENG_GR3D, NV_GA107_RESET_REASON_MMU_FLT, out)
            : NV_GA107_UC_ERR_ARGUMENT;
    }

    NVGa107UcStatus setQosProfile(NVU32 engine, NVGa107TsgQosProfile610 profile) const
    {
        return fInitialized ? fClient.setTsgQos(engine, profile) : NV_GA107_UC_ERR_ARGUMENT;
    }

    NVGa107UcStatus flushL2Cache(NVU32 aperture = NV_GA107_FB_FLUSH_APERTURE_SYSMEM,
                                 NVU32 actionFlags = NV_UC_FLUSH_ACT_WRITE_BACK | NV_UC_FLUSH_ACT_INVALIDATE) const
    {
        return fInitialized ? fClient.flushL2Cache(aperture, actionFlags) : NV_GA107_UC_ERR_ARGUMENT;
    }

    // --- Metal 3 / ABI v3 (selectors 24..31) high-level device operations ---
    NVGa107UcStatus queryExtendedAudit(NVGa107UcExtendedAuditSummaryOut *out) const
    {
        return fClient.queryExtendedAudit(out);
    }

    NVGa107UcStatus reserveSparseVaRange(NVGspWprU64 pageSize, NVGspWprU64 lo, NVGspWprU64 hi) const
    {
        return fClient.vaspaceSparseOp(true, pageSize, lo, hi);
    }

    NVGa107UcStatus releaseSparseVaRange(NVGspWprU64 pageSize, NVGspWprU64 lo, NVGspWprU64 hi) const
    {
        return fClient.vaspaceSparseOp(false, pageSize, lo, hi);
    }

    NVGa107UcStatus mapSysmemIommu(NVU32 slot, NVGa107UcIommuSysmemOpOut *out) const
    {
        return fClient.iommuSysmemOp(slot, true, out);
    }

    NVGa107UcStatus unmapSysmemIommu(NVU32 slot, NVGa107UcIommuSysmemOpOut *out) const
    {
        return fClient.iommuSysmemOp(slot, false, out);
    }

    NVGa107UcStatus encodeMetal3Frame(const NVGa107UcMetal3FrameIn &in, NVGa107UcMetal3FrameOut *out) const
    {
        return fClient.encodeMetal3Frame(in, out);
    }

    NVGa107UcStatus fillVramBuffer(NVU32 slot, NVU32 elemCount, bool fill64,
                                   NVU32 lo, NVU32 hi, NVGa107UcVramFillOut *out) const
    {
        return fClient.blitVramFill(slot, elemCount, fill64, lo, hi, out);
    }

    NVGa107UcStatus flushSurfaceL2(NVU32 slot, NVGa107UcSurfaceMemCtrlOut *out) const
    {
        const NVGa107UcSurfaceMemCtrlIn in = {slot, 1u, 0u, 3u, 0u, 0u};
        return fClient.surfaceMemCtrl(in, out);
    }

    NVGa107UcStatus tagSurface(NVU32 slot, NVU32 tag, NVGa107UcSurfaceMemCtrlOut *out) const
    {
        const NVGa107UcSurfaceMemCtrlIn in = {slot, 2u, tag, 0u, 0u, 0u};
        return fClient.surfaceMemCtrl(in, out);
    }

private:
    NVGa107Client fClient;
    NVGa107UcStatusOut fLastStatus = {};
    NVGa107DeviceDescriptor610 fDesc = {};
    NVGa107UcMetalLimitsOut fLimits = {};
    NVU32 fTicPoolSlot = 0u, fTicCap = 0u, fTicUsed = 0u;
    unsigned char *fTicPoolCpu = nullptr;
    NVU32 fTscPoolSlot = 0u, fTscCap = 0u, fTscUsed = 0u;
    unsigned char *fTscPoolCpu = nullptr;
    NVU32 fPushSlot = 0u, fFenceSlot = 0u;
    bool fInitialized = false;
    bool fHasDesc = false;
    bool fHasLimits = false;
};

class NV3050RenderPassEncoder {
public:
    explicit NV3050RenderPassEncoder(NV3050MetalDevice *dev) : fDev(dev)
    {
        fPass = {};
        fPass.ztSlot = NV_GA107_UC_SLOT_NONE;
        fPass.vsCbSlot = NV_GA107_UC_SLOT_NONE;
        fPass.psCbSlot = NV_GA107_UC_SLOT_NONE;
        if (fDev && fDev->isInitialized()) {
            fPass.ticPoolSlot = fDev->ticPoolSlot();
            fPass.ticMaxIndex = fDev->ticUsed() ? fDev->ticUsed() : 1u;
            fPass.tscPoolSlot = fDev->tscPoolSlot();
            fPass.tscMaxIndex = fDev->tscUsed() ? fDev->tscUsed() : 1u;
            fPass.pushSlot = fDev->pushSlot();
            fPass.fenceSlot = fDev->fenceSlot();
        }
    }

    NV3050RenderPassEncoder &setRenderTarget(const NV3050TextureHandle &rt)
    {
        fPass.rtSlot = rt.backing.slot;
        fPass.width = rt.width;
        fPass.height = rt.height;
        fPass.strideBytes = rt.strideBytes;
        fPass.colorFormat = NV_C797_COLOR_FORMAT_A8R8G8B8;
        return *this;
    }

    NV3050RenderPassEncoder &setDepthTarget(const NV3050TextureHandle &zt, bool test, bool write)
    {
        fPass.ztSlot = zt.backing.slot;
        fPass.ztFormat = NV_C797_ZT_FORMAT_ZF32;
        fPass.depthTestEnable = test ? 1u : 0u;
        fPass.depthWriteEnable = write ? 1u : 0u;
        fPass.depthFunc = NV_C797_DEPTH_FUNC_LEQUAL;
        return *this;
    }

    NV3050RenderPassEncoder &setBlendAndCull(bool blend, bool cull)
    {
        fPass.blendEnable = blend ? 1u : 0u;
        fPass.cullEnable = cull ? 1u : 0u;
        return *this;
    }

    NV3050RenderPassEncoder &setShaders(NVU32 sphSlot, NVU32 vsOffset, NVU32 vsRegs,
                                        NVU32 psOffset, NVU32 psRegs)
    {
        fPass.vsSphSlot = sphSlot; fPass.vsSphOffsetBytes = vsOffset; fPass.vsRegCount = vsRegs;
        fPass.psSphSlot = sphSlot; fPass.psSphOffsetBytes = psOffset; fPass.psRegCount = psRegs;
        return *this;
    }

    NV3050RenderPassEncoder &setConstantBuffers(NVU32 vsCbSlot, NVU32 vsBytes,
                                                NVU32 psCbSlot, NVU32 psBytes)
    {
        fPass.vsCbSlot = vsCbSlot; fPass.vsCbBytes = vsBytes;
        fPass.psCbSlot = psCbSlot; fPass.psCbBytes = psBytes;
        return *this;
    }

    NV3050RenderPassEncoder &setUniformMatrix4x4(const NVU32 mat16FloatBits[16])
    {
        fPass.inlineVsDwordCount = 16u;
        for (NVU32 i = 0u; i < 16u; ++i) fPass.inlineVsDwords[i] = mat16FloatBits[i];
        return *this;
    }

    NV3050RenderPassEncoder &setGeometry(NVU32 vbSlot, NVU32 vbStride,
                                         NVU32 ibSlot, NVU32 indexSizeCode)
    {
        fPass.vbSlot = vbSlot; fPass.vbStrideBytes = vbStride;
        fPass.ibSlot = ibSlot; fPass.indexSizeCode = indexSizeCode;
        return *this;
    }

    NVGa107UcStatus drawIndexedAndCommit(NVU32 primitiveOp, NVU32 firstIndex, NVU32 indexCount,
                                         NVGa107UcSubmitOut *out)
    {
        if (!fDev || !fDev->isInitialized() || !out) return NV_GA107_UC_ERR_ARGUMENT;
        fPass.primitiveOp = primitiveOp;
        fPass.firstIndex = firstIndex;
        fPass.indexCount = indexCount;
        return fDev->client().submitTexturedRenderPass(fPass, out);
    }

    NVGa107UcStatus presentToIntel(NVU32 rtSlot, NVGspWprU64 frameSeq, NVGa107UcOffloadOut *out)
    {
        if (!fDev || !fDev->isInitialized() || !out) return NV_GA107_UC_ERR_ARGUMENT;
        const NVGa107UcOffloadIn off = {
            rtSlot, fDev->pushSlot(), 0ull, 0x1000u, fDev->fenceSlot(), 0x100ull, frameSeq, 0u, 0u
        };
        return fDev->client().offloadToIntel(off, out);
    }

private:
    NV3050MetalDevice *fDev;
    NVGa107Uc3dTexturedPassIn fPass;
};

// Per-frame linear host DMA bump sub-allocator (256B CB/QMD, 64B SPH, 16B VB/IB).
class NV3050StagingRing {
public:
    NV3050StagingRing() = default;

    bool init(NVU32 slot, unsigned char *cpuBase, NVU32 capacityBytes)
    {
        if (!cpuBase || capacityBytes < 256u) return false;
        fSlot = slot; fCpuBase = cpuBase; fCap = capacityBytes; fCursor = 0u;
        return true;
    }

    void resetFrame() { fCursor = 0u; }
    NVU32 slot() const { return fSlot; }
    NVU32 usedBytes() const { return fCursor; }
    NVU32 remainingBytes() const { return fCap - fCursor; }

    bool allocate(NVU32 bytes, NVU32 alignBytes, NVU32 *offsetOut, unsigned char **cpuOut)
    {
        if (!fCpuBase || !bytes || !alignBytes || (alignBytes & (alignBytes - 1u)) != 0u ||
            !offsetOut || !cpuOut)
            return false;
        const NVU32 aligned = (fCursor + alignBytes - 1u) & ~(alignBytes - 1u);
        if (aligned < fCursor || aligned > fCap || bytes > fCap - aligned) return false;
        fCursor = aligned + bytes;
        *offsetOut = aligned;
        *cpuOut = fCpuBase + aligned;
        return true;
    }

private:
    NVU32 fSlot = 0u, fCap = 0u, fCursor = 0u;
    unsigned char *fCpuBase = nullptr;
};

// Copy-Engine (0xC7B5) blit encoder for host<->GDDR6 uploads, readbacks, & GPU copies.
class NV3050BlitEncoder {
public:
    explicit NV3050BlitEncoder(NV3050MetalDevice *dev) : fDev(dev) {}

    NVGa107UcStatus copyBuffer(NVU32 srcSlot, NVGspWprU64 srcOffset,
                               NVU32 dstSlot, NVGspWprU64 dstOffset,
                               NVU32 copyBytes, NVGa107UcSubmitOut *out) const
    {
        if (!fDev || !fDev->isInitialized() || !copyBytes || !out)
            return NV_GA107_UC_ERR_ARGUMENT;
        const NVGa107UcCopyBuffersIn cp = {
            srcSlot, dstSlot, srcOffset, dstOffset, copyBytes,
            fDev->pushSlot(), 0u, fDev->fenceSlot(), 0ull, 0u, 0u
        };
        return fDev->client().copyBuffers(cp, out);
    }

private:
    NV3050MetalDevice *fDev;
};

// Compute-Engine (0xC7C0, SM 8.6) encoder for context init and QMD kernel dispatch.
class NV3050ComputeEncoder {
public:
    explicit NV3050ComputeEncoder(NV3050MetalDevice *dev) : fDev(dev) {}

    NVGa107UcStatus initializeContext(
        NVGspWprU64 sharedWinVa, NVGspWprU64 localWinVa,
        NVGspWprU64 localMemVa, NVGspWprU64 localMemBytes,
        NVU32 maxSmCount, NVU32 spaVersion, NVGa107UcSubmitOut *out) const
    {
        if (!fDev || !fDev->isInitialized() || !out) return NV_GA107_UC_ERR_ARGUMENT;
        const NVGa107UcInitComputeIn init = {
            sharedWinVa, localWinVa, localMemVa, localMemBytes,
            maxSmCount, spaVersion, fDev->pushSlot(), 0u, fDev->fenceSlot(), 0u, 0ull
        };
        return fDev->client().initCompute(init, out);
    }

    NVGa107UcStatus dispatchQmd(
        NVU32 qmdSlot, NVGspWprU64 qmdOffset, NVGa107UcSubmitOut *out) const
    {
        if (!fDev || !fDev->isInitialized() || !out) return NV_GA107_UC_ERR_ARGUMENT;
        const NVGa107UcDispatchComputeIn disp = {
            qmdSlot, fDev->pushSlot(), qmdOffset, 0u, fDev->fenceSlot(), 0ull, 0u, 0u
        };
        return fDev->client().dispatchCompute(disp, out);
    }

private:
    NV3050MetalDevice *fDev;
};

#endif // NV3050_METAL_BRIDGE_HPP
