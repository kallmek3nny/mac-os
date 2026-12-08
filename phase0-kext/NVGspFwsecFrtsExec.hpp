// SPDX-License-Identifier: MIT
// Pure normal-boot GA107 FWSEC-FRTS execution plan (row 9, t-f1d3e4).
// No callbacks, MMIO, allocation, freeing, or authorization to access a GPU.
//
// NVIDIA/open-gpu-kernel-modules source keys (under src/nvidia/):
// F = src/kernel/gpu/gsp/arch/turing/kernel_gsp_frts_tu102.c
// T = src/kernel/gpu/gsp/arch/turing/kernel_gsp_tu102.c
// G = src/kernel/gpu/gsp/arch/ampere/kernel_gsp_falcon_ga102.c
// L = src/kernel/gpu/gsp/arch/turing/kernel_gsp_falcon_tu102.c
// V = src/kernel/gpu/gsp/kernel_gsp_fwsec.c
// A = src/kernel/gpu/falcon/arch/ampere/kernel_falcon_ga102.c
// R = src/kernel/gpu/falcon/arch/turing/kernel_falcon_tu102.c
//
// Dispatch: generated/g_kernel_gsp_nvoc.c:1413-1415,1451-1453 selects TU102
// FRTS prepare/execute for GA107, but :1540-1542 selects GA102 HS execution.
// :603-605 and kernel_gsp_ga102.c:53-58 configure GSP as boot-from-HS.
// generated/g_kernel_falcon_nvoc.c:465-488,554-582 binds GA107 to the
// TU102 reset and GA102 core-switch/prewait/scrub bodies below. Register bases
// are published/ampere/ga102/dev_gsp.h:26 (0x110000),
// dev_falcon_second_pri.h:26 (0x111000), and dev_gsp_addendum.h:26 (0x110600).
// V:741-759 produces WITH_LOADER for V2; V:908-934 produces FROM_HS for V3.
// G:203-204 REJECTS WITH_LOADER. L:322-358,395-405 handles it only on the
// older non-HS path, using a separate generic loader at top of IMEM, a DMEM
// loader descriptor and context DMA index 4. Never disguise V2 as V3 here.
//
// T:543-559 resets GSP as a FALCON before FRTS; reset into RISC-V comes later.
// R:184-192 -> A:201-224 (best-effort RESET_READY), T:953-967 (reset RMW + ten
// propagation reads per edge), A:243-264 (scrub), A:136-174 (conditional
// BCR=0 then VALID), then chipId0 -> FALCON_RM. No 0x111 write here.
// G:213-219 configures physical coherent sysmem. G:119-148 polls FULL before
// base changes and each 256-byte request, then IDLE ONCE per whole region.
// G:233-241 computes IMEM base = image DMA + codeOffset - imemVa. For FWSEC V3
// codeOffset is ZERO (V:914), unlike Booter: do not use the image DMA base
// unchanged when imemVa is nonzero. DMEM base = image DMA + imemSize, VA invalid
// (V:919-922). G:274-290 orders BROM PKC/engine/ucode/RSA3K, BOOTVEC=imemVa,
// STARTCPU (R:238-247 selects CPUCTL_ALIAS) and halt.
//
// F:480-481 passes NULL mailbox pointers: NO mailbox writes OR reads. Only
// after HS success, F:497-525 reads SCRATCH(0x0e) upper 16 bits == 0, WPR2 HI
// VAL != 0, then WPR2 LO VAL == frtsOffset >> 12, in that order. HI need not
// equal a fabricated expected end. Failed halt must stop before these reads.
//
// POLICY: normal bare-metal silicon/GSP-client only; full 256-byte transfers;
// caller-proven contiguous coherent sysmem and TCM capacities; overflow-safe
// 49-bit DMA encoding, 24-bit TCM destinations, 32-bit IMEM virtual byte span;
// target FRTS offset must fit WPR2's 28-bit VAL. Regular wait budgets are
// explicit caller inputs (OpenRM uses GPU_TIMEOUT_DEFAULT); RESET_READY is
// source-backed 150 us. Core-select timeout is fatal here (A:167-169 asserts).
// DMEMPhysBase must be zero: preparation and BROM use DMEM-relative offsets;
// nonzero-base relocation semantics have not been established for this plan.
// EngineIdMask/UcodeId pass through V3 unchanged; BROM, not this host helper,
// validates their authority and the signature. Unavailable reads fail closed.

#ifndef NV_GSP_FWSEC_FRTS_EXEC_HPP
#define NV_GSP_FWSEC_FRTS_EXEC_HPP

#include "NVGspFwsecFrts.hpp"
#include "NVGspBoot.hpp" // existing pure DMA splitters and NVFalcon translations

enum NVFwsecFrtsExecVerdict {
    NV_FWSEC_EXEC_OK, NV_FWSEC_EXEC_ERR_INPUT, NV_FWSEC_EXEC_ERR_OUTPUT,
    NV_FWSEC_EXEC_ERR_ENVIRONMENT, NV_FWSEC_EXEC_ERR_PREPARATION,
    NV_FWSEC_EXEC_ERR_V2_LOADER, NV_FWSEC_EXEC_ERR_LAYOUT,
    NV_FWSEC_EXEC_ERR_DMEM_BASE, NV_FWSEC_EXEC_ERR_DMA,
    NV_FWSEC_EXEC_ERR_CAPACITY, NV_FWSEC_EXEC_ERR_WPR_OFFSET,
    NV_FWSEC_EXEC_ERR_PRIVATE_IMAGE, NV_FWSEC_EXEC_ERR_ALIAS,
    NV_FWSEC_EXEC_ERR_INDEX, NV_FWSEC_EXEC_ERR_FACTS,
    NV_FWSEC_EXEC_VERDICT_LIMIT
};

static inline const char *nvFwsecFrtsExecVerdictName(NVFwsecFrtsExecVerdict v)
{
    switch (v) {
    case NV_FWSEC_EXEC_OK:                return "ok";
    case NV_FWSEC_EXEC_ERR_INPUT:         return "null-input";
    case NV_FWSEC_EXEC_ERR_OUTPUT:        return "null-output";
    case NV_FWSEC_EXEC_ERR_ENVIRONMENT:   return "unsupported-boot-environment";
    case NV_FWSEC_EXEC_ERR_PREPARATION:   return "fwsec-preparation";
    case NV_FWSEC_EXEC_ERR_V2_LOADER:     return "v2-loader-not-supported-by-ga107-hs";
    case NV_FWSEC_EXEC_ERR_LAYOUT:        return "unsupported-hs-layout";
    case NV_FWSEC_EXEC_ERR_DMEM_BASE:     return "nonzero-dmem-base-unimplemented";
    case NV_FWSEC_EXEC_ERR_DMA:           return "dma-address-or-extent";
    case NV_FWSEC_EXEC_ERR_CAPACITY:      return "tcm-capacity";
    case NV_FWSEC_EXEC_ERR_WPR_OFFSET:    return "frts-offset-not-representable-in-wpr2";
    case NV_FWSEC_EXEC_ERR_PRIVATE_IMAGE: return "private-image-does-not-match-preparation";
    case NV_FWSEC_EXEC_ERR_ALIAS:         return "input-output-alias";
    case NV_FWSEC_EXEC_ERR_INDEX:         return "step-index";
    case NV_FWSEC_EXEC_ERR_FACTS:         return "missing-or-unreadable-late-fact";
    default:                              return "unknown";
    }
}

// Count/timeout constants describe the cited algorithm, not MMIO values.
#define NV_FWSEC_EXEC_RESET_READS       10u // falcon_common.h:64
#define NV_FWSEC_EXEC_RESET_READY_US    150u // A:39-40,203-205
#define NV_FWSEC_EXEC_PREFIX_STEPS      32u
#define NV_FWSEC_EXEC_SUFFIX_STEPS      11u
#define NV_FWSEC_EXEC_BLOCK_BYTES       NVGSP_DMA_CHUNK_BYTES // 256; falcon_common.h:29

struct NVFwsecFrtsExecInput {
    bool normalBoot;
    bool bareMetalSilicon;
    bool gspClient;
    bool fullChipReset;
    bool riscvEnabledBeforePrepare; // T:442-446; distinct from late post-reset facts
    bool coherentSysmem;
    bool contiguousGpuMapping;
    NVU32 chipId0;
    NVGspWprU64 imageDmaAddress;
    NVGspWprU64 imageDmaBytes;
    NVU32 imemCapacityBytes;
    NVU32 dmemCapacityBytes;
    NVU32 waitTimeoutUs; // explicit bounded local realization of GPU_TIMEOUT_DEFAULT
};

struct NVFwsecFrtsExecPlan {
    NVFwsecFrtsPlan prepared;
    NVFwsecFrtsExecInput runtime;
    NVU32 imageFileOffset;
    NVU32 imageBytes;
    NVU32 imemBytes;
    NVU32 imemPa;
    NVU32 imemVa;
    NVU32 dmemPa;
    NVU32 engineIdMask;
    NVU32 ucodeId;
    NVGspWprU64 frtsOffset;
    NVU32 stepCount;
    bool valid;
};

enum NVFwsecFrtsExecName {
    NV_FWSEC_STEP_RESET_READY, NV_FWSEC_STEP_RESET_ASSERT,
    NV_FWSEC_STEP_ASSERT_PROPAGATION, NV_FWSEC_STEP_RESET_RELEASE,
    NV_FWSEC_STEP_RELEASE_PROPAGATION, NV_FWSEC_STEP_SCRUB,
    NV_FWSEC_STEP_CAPTURE_HWCFG2, NV_FWSEC_STEP_CAPTURE_BCR,
    NV_FWSEC_STEP_SELECT_FALCON, NV_FWSEC_STEP_CORE_VALID,
    NV_FWSEC_STEP_SEED_RM, NV_FWSEC_STEP_ALLOW_NO_CONTEXT,
    NV_FWSEC_STEP_RESET_DMACTL, NV_FWSEC_STEP_TRANSCFG,
    NV_FWSEC_STEP_DMA_BASE_SPACE, NV_FWSEC_STEP_DMA_BASE_LOW,
    NV_FWSEC_STEP_DMA_BASE_HIGH, NV_FWSEC_STEP_DMA_QUEUE_SPACE,
    NV_FWSEC_STEP_DMA_DESTINATION, NV_FWSEC_STEP_DMA_SOURCE_OFFSET,
    NV_FWSEC_STEP_DMA_LAUNCH, NV_FWSEC_STEP_DMA_IDLE,
    NV_FWSEC_STEP_PKC, NV_FWSEC_STEP_ENGINE_ID, NV_FWSEC_STEP_UCODE_ID,
    NV_FWSEC_STEP_RSA3K, NV_FWSEC_STEP_BOOTVEC, NV_FWSEC_STEP_CAPTURE_CPUCTL,
    NV_FWSEC_STEP_START, NV_FWSEC_STEP_HALT,
    NV_FWSEC_STEP_FRTS_ERROR, NV_FWSEC_STEP_WPR_HIGH, NV_FWSEC_STEP_WPR_LOW
};

enum NVFwsecFrtsExecKind {
    NV_FWSEC_OP_READ, NV_FWSEC_OP_WRITE, NV_FWSEC_OP_RMW,
    NV_FWSEC_OP_POLL_EQUAL, NV_FWSEC_OP_READ_EQUAL, NV_FWSEC_OP_READ_NONZERO,
    NV_FWSEC_OP_SKIP
};

struct NVFwsecFrtsExecStep {
    NVFwsecFrtsExecName name;
    NVFwsecFrtsExecKind kind;
    NVU32 reg; // absolute BAR0 offset, only result reads may be outside GSP
    NVU32 value;
    NVU32 mask; // RMW replaces these bits; predicates compare masked raw reads
    NVU32 timeoutUs;
    NVU32 region; // 0 none, 1 IMEM, 2 DMEM
    NVU32 block;
    bool timeoutNonfatal; // ONLY RESET_READY; every other failed step aborts
};

struct NVFwsecFrtsExecFacts {
    bool hwcfg2Read;
    NVU32 hwcfg2;
    bool bcrRead;
    NVU32 bcr;
    bool cpuctlRead;
    NVU32 cpuctl;
};

static inline bool nvFwsecFrtsExecReadable(NVU32 value)
{
    return value != 0xffffffffu && (value & 0xffff0000u) != 0xbadf0000u;
}

static inline NVGspWprU64 nvFwsecFrtsExecDmaLimit()
{
    return ((NVGspWprU64)NVGSP_DMA_PHYSHI_MASK << 32) | 0xffffffffull;
}

static inline NVU32 nvFwsecFrtsExecCount(const NVFwsecFrtsExecPlan &p)
{
    // TCM-capacity bounds below cap the sum at 131072 blocks. Arithmetic is
    // also safe for any raw u32 lengths, before a cached plan is validated.
    return NV_FWSEC_EXEC_PREFIX_STEPS + NV_FWSEC_EXEC_SUFFIX_STEPS + 8u +
        4u * (p.imemBytes / NV_FWSEC_EXEC_BLOCK_BYTES + p.prepared.dmemBytes / NV_FWSEC_EXEC_BLOCK_BYTES);
}

static inline NVFwsecFrtsExecVerdict nvFwsecFrtsExecValidate(const NVFwsecFrtsExecPlan *p)
{
    if (!p) return NV_FWSEC_EXEC_ERR_INPUT;
    const NVFwsecFrtsExecInput &r = p->runtime;
    if (!r.normalBoot || !r.bareMetalSilicon || !r.gspClient || r.fullChipReset ||
        !r.riscvEnabledBeforePrepare || !r.waitTimeoutUs ||
        !nvFwsecFrtsExecReadable(r.chipId0) || nvPartVerdict(r.chipId0) != NV_PART_TARGET)
        return NV_FWSEC_EXEC_ERR_ENVIRONMENT;
    if (p->prepared.descriptor.descVersion == NV_FWSEC_DESC_VERSION_V2)
        return NV_FWSEC_EXEC_ERR_V2_LOADER;
    if (!p->valid || p->prepared.descriptor.descVersion != NV_FWSEC_DESC_VERSION_V3 ||
        !p->imageBytes || !p->imemBytes || !p->prepared.dmemBytes ||
        p->prepared.dmemLoadOffset != 0 || p->prepared.mappedDmemBytes != p->prepared.dmemBytes ||
        (NVGspWprU64)p->prepared.descriptor.descOffset + p->prepared.descriptor.descSize != p->imageFileOffset ||
        (NVGspWprU64)p->imageFileOffset + p->imemBytes != p->prepared.dmemSourceOffset ||
        ((p->imemBytes | p->prepared.dmemBytes | p->imageBytes | p->imemPa | p->imemVa) & (NV_FWSEC_EXEC_BLOCK_BYTES - 1u)) ||
        !nvFwsecFits(p->imageBytes, p->imemBytes, p->prepared.dmemBytes) ||
        p->prepared.signatureBytes != NV_FWSEC_FRTS_SIGNATURE_BYTES ||
        !nvFwsecFits(p->prepared.dmemBytes, p->prepared.signatureDmemOffset, p->prepared.signatureBytes) ||
        p->engineIdMask > 0xffffu || p->ucodeId > 0xffu ||
        (NVGspWprU64)p->imemVa + p->imemBytes > 0x100000000ull ||
        p->stepCount != nvFwsecFrtsExecCount(*p))
        return NV_FWSEC_EXEC_ERR_LAYOUT;
    if (p->dmemPa != 0) return NV_FWSEC_EXEC_ERR_DMEM_BASE;
    const NVGspWprU64 tcmLimit = (NVGspWprU64)NV_PFALCON_FALCON_DMATRFMOFFS_OFFS_MASK + 1;
    if (!r.imemCapacityBytes || !r.dmemCapacityBytes ||
        r.imemCapacityBytes > tcmLimit || r.dmemCapacityBytes > tcmLimit ||
        !nvFwsecFits(r.imemCapacityBytes, p->imemPa, p->imemBytes) ||
        p->prepared.dmemBytes > r.dmemCapacityBytes)
        return NV_FWSEC_EXEC_ERR_CAPACITY;
    const NVGspWprU64 limit = nvFwsecFrtsExecDmaLimit();
    if (!r.coherentSysmem || !r.contiguousGpuMapping || !r.imageDmaAddress ||
        (r.imageDmaAddress & (NV_FWSEC_EXEC_BLOCK_BYTES - 1u)) || r.imageDmaBytes < p->imageBytes ||
        r.imageDmaAddress > limit || r.imageDmaBytes - 1 > limit - r.imageDmaAddress ||
        r.imageDmaAddress < p->imemVa)
        return NV_FWSEC_EXEC_ERR_DMA;
    const NVGspWprU64 wpr2Limit = ((NVGspWprU64)NV_PFB_PRI_MMU_WPR2_ADDR_LO_VAL_MASK + 1u)
        << NV_PFB_PRI_MMU_WPR2_ALIGNMENT_SHIFT;
    if (!p->frtsOffset || (p->frtsOffset & (NV_GSP_WPR_ALIGNMENT_BYTES - 1)) ||
        p->frtsOffset > wpr2Limit - NV_GSP_GA107_FRTS_BYTES ||
        (p->frtsOffset >> 12) != nvFwsecRead32(p->prepared.command, 32) ||
        nvFwsecRead32(p->prepared.command, 36) != (NV_GSP_GA107_FRTS_BYTES >> 12))
        return NV_FWSEC_EXEC_ERR_WPR_OFFSET;
    return NV_FWSEC_EXEC_OK;
}

// Internal geometry shared by private image construction and validation.
static inline NVFwsecFrtsExecVerdict nvFwsecFrtsDescribeV3Image(
    const NVFwsecFrtsInput *in, NVFwsecFrtsPlan &prepared, NVU32 &offset, NVU32 &bytes)
{
    if (nvFwsecFrtsPlan(in, &prepared) != NV_FWSEC_FRTS_OK)
        return NV_FWSEC_EXEC_ERR_PREPARATION;
    if (prepared.descriptor.descVersion != NV_FWSEC_DESC_VERSION_V3)
        return NV_FWSEC_EXEC_ERR_V2_LOADER;
    const NVU32 desc = prepared.descriptor.descOffset;
    // The preparation plan bounds this complete aligned V3 span in the ROM.
    offset = desc + prepared.descriptor.descSize;
    bytes = (NVU32)nvGspWprAlignUp(nvFwsecRead32(in->vbios, desc + 4), NV_FWSEC_EXEC_BLOCK_BYTES);
    return NV_FWSEC_EXEC_OK;
}

static inline unsigned char nvFwsecFrtsV3ImageByte(const NVFwsecFrtsInput &in,
    const NVFwsecFrtsPlan &prepared, NVU32 sourceOffset)
{
    if (sourceOffset >= prepared.dmemSourceOffset &&
        sourceOffset - prepared.dmemSourceOffset < prepared.dmemBytes)
        return nvFwsecFrtsPreparedDmemByte(in, prepared, sourceOffset - prepared.dmemSourceOffset);
    return in.vbios[sourceOffset];
}

// Size the private image before allocation. Zero means preparation refused.
static inline NVU32 nvFwsecFrtsV3ImageBytes(const NVFwsecFrtsInput *in)
{
    NVFwsecFrtsPlan prepared = {};
    NVU32 offset = 0, bytes = 0;
    return nvFwsecFrtsDescribeV3Image(in, prepared, offset, bytes) == NV_FWSEC_EXEC_OK ? bytes : 0;
}

// Populate the caller's private DMA buffer. The caller owns the mapping and
// keeps the VBIOS and metadata stable until both preparation and planning finish.
// Refusals leave the destination untouched, as does capacity beyond the image.
static inline NVFwsecFrtsExecVerdict nvFwsecFrtsBuildV3Image(
    const NVFwsecFrtsInput *in, unsigned char *image, NVU32 capacity)
{
    if (!in) return NV_FWSEC_EXEC_ERR_INPUT;
    if (!image) return NV_FWSEC_EXEC_ERR_OUTPUT;
    NVFwsecFrtsPlan prepared = {};
    NVU32 offset = 0, bytes = 0;
    const auto verdict = nvFwsecFrtsDescribeV3Image(in, prepared, offset, bytes);
    if (verdict != NV_FWSEC_EXEC_OK) return verdict;
    if (capacity < bytes) return NV_FWSEC_EXEC_ERR_PRIVATE_IMAGE;
    if (nvFwsecFrtsAliases(image, bytes, in, sizeof(*in)) ||
        nvFwsecFrtsAliases(image, bytes, in->vbios, in->vbiosBytes) ||
        nvFwsecFrtsAliases(image, bytes, in->wprMeta, sizeof(*in->wprMeta)))
        return NV_FWSEC_EXEC_ERR_ALIAS;
    for (NVU32 i = 0; i < bytes; ++i)
        image[i] = nvFwsecFrtsV3ImageByte(*in, prepared, offset + i);
    return NV_FWSEC_EXEC_OK;
}

// Check the whole private image, including ROM padding, against preparation.
// All refusal paths leave *out untouched.
static inline NVFwsecFrtsExecVerdict nvFwsecFrtsPlanExecution(
    const NVFwsecFrtsInput *in, const unsigned char *privateImage, NVU32 privateBytes,
    const NVFwsecFrtsExecInput *runtime, NVFwsecFrtsExecPlan *out)
{
    if (!in || !runtime || !privateImage) return NV_FWSEC_EXEC_ERR_INPUT;
    if (!out) return NV_FWSEC_EXEC_ERR_OUTPUT;
    NVFwsecFrtsExecPlan p = {};
    const auto preparation = nvFwsecFrtsDescribeV3Image(in, p.prepared, p.imageFileOffset, p.imageBytes);
    if (preparation != NV_FWSEC_EXEC_OK) return preparation;
    const NVU32 desc = p.prepared.descriptor.descOffset;
    p.imemBytes = p.prepared.dmemSourceOffset - p.imageFileOffset;
    p.imemPa = nvFwsecRead32(in->vbios, desc + 16);
    p.imemVa = nvFwsecRead32(in->vbios, desc + 24);
    p.dmemPa = nvFwsecRead32(in->vbios, desc + 28);
    p.engineIdMask = nvFwsecRead16(in->vbios, desc + 36);
    p.ucodeId = nvFwsecRead8(in->vbios, desc + NV_FWSEC_DESC_V3_UCODE_ID_OFFSET);
    p.frtsOffset = in->wprMeta->frtsOffset;
    p.runtime = *runtime;
    p.stepCount = nvFwsecFrtsExecCount(p);
    p.valid = true;
    const NVFwsecFrtsExecVerdict v = nvFwsecFrtsExecValidate(&p);
    if (v != NV_FWSEC_EXEC_OK) return v;
    if (privateBytes != p.imageBytes) return NV_FWSEC_EXEC_ERR_PRIVATE_IMAGE;
    if (nvFwsecFrtsAliases(privateImage, privateBytes, in->vbios, in->vbiosBytes) ||
        nvFwsecFrtsAliases(out, sizeof(*out), in, sizeof(*in)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), runtime, sizeof(*runtime)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), in->wprMeta, sizeof(*in->wprMeta)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), in->vbios, in->vbiosBytes) ||
        nvFwsecFrtsAliases(out, sizeof(*out), privateImage, privateBytes))
        return NV_FWSEC_EXEC_ERR_ALIAS;
    for (NVU32 i = 0; i < p.imageBytes; ++i) {
        const unsigned char expected = nvFwsecFrtsV3ImageByte(*in, p.prepared, p.imageFileOffset + i);
        if (privateImage[i] != expected) return NV_FWSEC_EXEC_ERR_PRIVATE_IMAGE;
    }
    *out = p;
    return NV_FWSEC_EXEC_OK;
}

// Pure indexed expansion. Late facts belong to the named read points in THIS
// attempt. A future consumer must execute sequentially and abort on every
// failed predicate except the explicitly best-effort RESET_READY timeout.
// The three result reads are conditional on successful preceding execution;
// obtaining them by index alone is not evidence that the prerequisite happened.
static inline NVFwsecFrtsExecVerdict nvFwsecFrtsExecutionStep(
    const NVFwsecFrtsExecPlan *p, NVU32 index, const NVFwsecFrtsExecFacts *facts,
    NVFwsecFrtsExecStep *out)
{
    if (!out) return NV_FWSEC_EXEC_ERR_OUTPUT;
    const NVFwsecFrtsExecVerdict v = nvFwsecFrtsExecValidate(p);
    if (v != NV_FWSEC_EXEC_OK) return v;
    if (index >= p->stepCount) return NV_FWSEC_EXEC_ERR_INDEX;
    if (nvFwsecFrtsAliases(out, sizeof(*out), p, sizeof(*p)) ||
        (facts && nvFwsecFrtsAliases(out, sizeof(*out), facts, sizeof(*facts))))
        return NV_FWSEC_EXEC_ERR_ALIAS;
    NVFwsecFrtsExecStep s = {};
    s.kind = NV_FWSEC_OP_WRITE;
    if (index < NV_FWSEC_EXEC_PREFIX_STEPS) {
        if ((index >= 2 && index < 2 + NV_FWSEC_EXEC_RESET_READS) ||
            (index >= 13 && index < 13 + NV_FWSEC_EXEC_RESET_READS)) {
            s.name = index < 12 ? NV_FWSEC_STEP_ASSERT_PROPAGATION : NV_FWSEC_STEP_RELEASE_PROPAGATION;
            s.kind = NV_FWSEC_OP_READ; s.reg = NV_PGSP_FALCON_ENGINE;
        } else switch (index) {
        case 0:
            s.name = NV_FWSEC_STEP_RESET_READY; s.kind = NV_FWSEC_OP_POLL_EQUAL;
            s.reg = nvGspFalconReg(NV_PFALCON_FALCON_HWCFG2);
            s.mask = (NVU32)NV_PFALCON_FALCON_HWCFG2_RESET_READY_MASK << NV_PFALCON_FALCON_HWCFG2_RESET_READY_SHIFT;
            s.value = s.mask; s.timeoutUs = NV_FWSEC_EXEC_RESET_READY_US; s.timeoutNonfatal = true; break;
        case 1: case 12:
            s.name = index == 1 ? NV_FWSEC_STEP_RESET_ASSERT : NV_FWSEC_STEP_RESET_RELEASE;
            s.kind = NV_FWSEC_OP_RMW; s.reg = NV_PGSP_FALCON_ENGINE;
            s.mask = NV_PGSP_FALCON_ENGINE_RESET_MASK << NV_PGSP_FALCON_ENGINE_RESET_SHIFT;
            s.value = index == 1 ? s.mask : 0; break;
        case 23:
            s.name = NV_FWSEC_STEP_SCRUB; s.kind = NV_FWSEC_OP_POLL_EQUAL;
            s.reg = nvGspFalconReg(NV_PFALCON_FALCON_HWCFG2);
            s.mask = NV_PFALCON_FALCON_HWCFG2_MEM_SCRUBBING_MASK << NV_PFALCON_FALCON_HWCFG2_MEM_SCRUBBING_SHIFT;
            s.timeoutUs = p->runtime.waitTimeoutUs; break;
        case 24:
            s.name = NV_FWSEC_STEP_CAPTURE_HWCFG2; s.kind = NV_FWSEC_OP_READ;
            s.reg = nvGspFalconReg(NV_PFALCON_FALCON_HWCFG2); break;
        case 25: case 26: case 27:
            s.name = index == 25 ? NV_FWSEC_STEP_CAPTURE_BCR :
                     index == 26 ? NV_FWSEC_STEP_SELECT_FALCON : NV_FWSEC_STEP_CORE_VALID;
            if (!facts || !facts->hwcfg2Read || !nvFwsecFrtsExecReadable(facts->hwcfg2)) return NV_FWSEC_EXEC_ERR_FACTS;
            if (!nvFalconIsRiscvCapable(facts->hwcfg2)) { s.kind = NV_FWSEC_OP_SKIP; break; }
            s.reg = nvGspRiscvReg(NV_PRISCV_RISCV_BCR_CTRL);
            if (index == 25) { s.kind = NV_FWSEC_OP_READ; break; }
            if (!facts->bcrRead || !nvFwsecFrtsExecReadable(facts->bcr)) return NV_FWSEC_EXEC_ERR_FACTS;
            if (nvBcrCoreSelect(facts->bcr) == NV_PRISCV_RISCV_BCR_CTRL_CORE_SELECT_FALCON) {
                s.kind = NV_FWSEC_OP_SKIP; s.reg = 0; break;
            }
            if (index == 27) {
                s.kind = NV_FWSEC_OP_POLL_EQUAL;
                s.mask = NV_PRISCV_RISCV_BCR_CTRL_VALID_MASK << NV_PRISCV_RISCV_BCR_CTRL_VALID_SHIFT;
                s.value = s.mask; s.timeoutUs = p->runtime.waitTimeoutUs;
            } // index 26 is exactly BCR=0, A:145-146
            break;
        case 28: s.name = NV_FWSEC_STEP_SEED_RM; s.reg = nvGspFalconReg(NV_PFALCON_FALCON_RM); s.value = p->runtime.chipId0; break;
        case 29:
            s.name = NV_FWSEC_STEP_ALLOW_NO_CONTEXT; s.kind = NV_FWSEC_OP_RMW; s.reg = nvGspFalconReg(NV_PFALCON_FBIF_CTL);
            s.mask = NV_PFALCON_FBIF_CTL_ALLOW_PHYS_NO_CTX_MASK << NV_PFALCON_FBIF_CTL_ALLOW_PHYS_NO_CTX_SHIFT;
            s.value = s.mask; break;
        case 30: s.name = NV_FWSEC_STEP_RESET_DMACTL; s.reg = nvGspFalconReg(NV_PFALCON_FALCON_DMACTL); break;
        case 31:
            s.name = NV_FWSEC_STEP_TRANSCFG; s.kind = NV_FWSEC_OP_RMW; s.reg = nvGspFalconReg(NV_PFALCON_FBIF_TRANSCFG(0));
            s.mask = (NV_PFALCON_FBIF_TRANSCFG_TARGET_MASK << NV_PFALCON_FBIF_TRANSCFG_TARGET_SHIFT) |
                     (NV_PFALCON_FBIF_TRANSCFG_MEM_TYPE_MASK << NV_PFALCON_FBIF_TRANSCFG_MEM_TYPE_SHIFT);
            s.value = (NV_PFALCON_FBIF_TRANSCFG_TARGET_COHERENT_SYSMEM << NV_PFALCON_FBIF_TRANSCFG_TARGET_SHIFT) |
                      (NV_PFALCON_FBIF_TRANSCFG_MEM_TYPE_PHYSICAL << NV_PFALCON_FBIF_TRANSCFG_MEM_TYPE_SHIFT); break;
        default: return NV_FWSEC_EXEC_ERR_INDEX;
        }
    } else {
        index -= NV_FWSEC_EXEC_PREFIX_STEPS;
        const NVU32 imemBlocks = p->imemBytes / NV_FWSEC_EXEC_BLOCK_BYTES;
        const NVU32 dmemBlocks = p->prepared.dmemBytes / NV_FWSEC_EXEC_BLOCK_BYTES;
        const NVU32 imemSteps = 4 + 4 * imemBlocks, dmemSteps = 4 + 4 * dmemBlocks;
        if (index < imemSteps + dmemSteps) {
            const bool imem = index < imemSteps;
            if (!imem) index -= imemSteps;
            const NVU32 blocks = imem ? imemBlocks : dmemBlocks;
            const NVGspWprU64 base = imem ? p->runtime.imageDmaAddress - p->imemVa
                                            : p->runtime.imageDmaAddress + p->imemBytes;
            s.region = imem ? 1 : 2; s.block = ~0u;
            if (index == 1 || index == 2) {
                s.name = index == 1 ? NV_FWSEC_STEP_DMA_BASE_LOW : NV_FWSEC_STEP_DMA_BASE_HIGH;
                s.reg = nvGspFalconReg(index == 1 ? NV_PFALCON_FALCON_DMATRFBASE : NV_PFALCON_FALCON_DMATRFBASE1);
                s.value = index == 1 ? nvGspDmaTrfBase((NVU32)base, (NVU32)(base >> 32)) : nvGspDmaTrfBase1((NVU32)(base >> 32));
            } else if (index == 0 || index == 3 + 4 * blocks) {
                s.name = index == 0 ? NV_FWSEC_STEP_DMA_BASE_SPACE : NV_FWSEC_STEP_DMA_IDLE;
                s.kind = NV_FWSEC_OP_POLL_EQUAL; s.reg = nvGspFalconReg(NV_PFALCON_FALCON_DMATRFCMD);
                s.mask = index == 0 ? NV_PFALCON_FALCON_DMATRFCMD_FULL_MASK << NV_PFALCON_FALCON_DMATRFCMD_FULL_SHIFT
                                    : NV_PFALCON_FALCON_DMATRFCMD_IDLE_MASK << NV_PFALCON_FALCON_DMATRFCMD_IDLE_SHIFT;
                s.value = index == 0 ? 0 : s.mask; s.timeoutUs = p->runtime.waitTimeoutUs;
            } else {
                index -= 3;
                s.block = index / 4;
                const NVU32 slot = index % 4, offset = s.block * NV_FWSEC_EXEC_BLOCK_BYTES;
                if (slot == 0) {
                    s.name = NV_FWSEC_STEP_DMA_QUEUE_SPACE; s.kind = NV_FWSEC_OP_POLL_EQUAL;
                    s.reg = nvGspFalconReg(NV_PFALCON_FALCON_DMATRFCMD);
                    s.mask = NV_PFALCON_FALCON_DMATRFCMD_FULL_MASK << NV_PFALCON_FALCON_DMATRFCMD_FULL_SHIFT;
                    s.timeoutUs = p->runtime.waitTimeoutUs;
                } else if (slot == 1 || slot == 2) {
                    s.name = slot == 1 ? NV_FWSEC_STEP_DMA_DESTINATION : NV_FWSEC_STEP_DMA_SOURCE_OFFSET;
                    s.reg = nvGspFalconReg(slot == 1 ? NV_PFALCON_FALCON_DMATRFMOFFS : NV_PFALCON_FALCON_DMATRFFBOFFS);
                    s.value = offset + (slot == 1 ? (imem ? p->imemPa : p->dmemPa) : (imem ? p->imemVa : 0));
                } else {
                    s.name = NV_FWSEC_STEP_DMA_LAUNCH; s.reg = nvGspFalconReg(NV_PFALCON_FALCON_DMATRFCMD);
                    s.value = NV_PFALCON_FALCON_DMATRFCMD_SIZE_256B << NV_PFALCON_FALCON_DMATRFCMD_SIZE_SHIFT;
                    if (imem) s.value |= (1u << NV_PFALCON_FALCON_DMATRFCMD_SEC_SHIFT) | (1u << NV_PFALCON_FALCON_DMATRFCMD_IMEM_SHIFT);
                }
            }
        } else {
            index -= imemSteps + dmemSteps;
            switch (index) {
            case 0: s.name = NV_FWSEC_STEP_PKC; s.reg = nvGspRiscvReg(NV_PFALCON2_FALCON_BROM_PARAADDR(0)); s.value = p->prepared.signatureDmemOffset; break;
            case 1: s.name = NV_FWSEC_STEP_ENGINE_ID; s.reg = nvGspRiscvReg(NV_PFALCON2_FALCON_BROM_ENGIDMASK); s.value = p->engineIdMask; break;
            case 2: s.name = NV_FWSEC_STEP_UCODE_ID; s.reg = nvGspRiscvReg(NV_PFALCON2_FALCON_BROM_CURR_UCODE_ID); s.value = p->ucodeId; break;
            case 3: s.name = NV_FWSEC_STEP_RSA3K; s.reg = nvGspRiscvReg(NV_PFALCON2_FALCON_MOD_SEL); s.value = NV_PFALCON2_FALCON_MOD_SEL_ALGO_RSA3K << NV_PFALCON2_FALCON_MOD_SEL_ALGO_SHIFT; break;
            case 4: s.name = NV_FWSEC_STEP_BOOTVEC; s.reg = nvGspFalconReg(NV_PFALCON_FALCON_BOOTVEC); s.value = p->imemVa; break;
            case 5: s.name = NV_FWSEC_STEP_CAPTURE_CPUCTL; s.kind = NV_FWSEC_OP_READ; s.reg = nvGspFalconReg(NV_PFALCON_FALCON_CPUCTL); break;
            case 6:
                s.name = NV_FWSEC_STEP_START;
                if (!facts || !facts->cpuctlRead || !nvFwsecFrtsExecReadable(facts->cpuctl)) return NV_FWSEC_EXEC_ERR_FACTS;
                s.reg = nvGspFalconReg(nvFalconAliasEnabled(facts->cpuctl) ? NV_PFALCON_FALCON_CPUCTL_ALIAS : NV_PFALCON_FALCON_CPUCTL);
                s.value = 1u << NV_PFALCON_FALCON_CPUCTL_STARTCPU_SHIFT; break;
            case 7:
                s.name = NV_FWSEC_STEP_HALT; s.kind = NV_FWSEC_OP_POLL_EQUAL;
                s.reg = nvGspFalconReg(NV_PFALCON_FALCON_CPUCTL);
                s.mask = NV_PFALCON_FALCON_CPUCTL_HALTED_MASK << NV_PFALCON_FALCON_CPUCTL_HALTED_SHIFT;
                s.value = s.mask; s.timeoutUs = p->runtime.waitTimeoutUs; break;
            case 8:
                s.name = NV_FWSEC_STEP_FRTS_ERROR; s.kind = NV_FWSEC_OP_READ_EQUAL;
                s.reg = NV_PBUS_VBIOS_SCRATCH(0x0e); s.mask = 0xffff0000u; break; // F:133-135,497-499
            case 9:
                s.name = NV_FWSEC_STEP_WPR_HIGH; s.kind = NV_FWSEC_OP_READ_NONZERO;
                s.reg = NV_PFB_PRI_MMU_WPR2_ADDR_HI;
                s.mask = (NVU32)NV_PFB_PRI_MMU_WPR2_ADDR_HI_VAL_MASK << NV_PFB_PRI_MMU_WPR2_ADDR_HI_VAL_SHIFT; break;
            case 10:
                s.name = NV_FWSEC_STEP_WPR_LOW; s.kind = NV_FWSEC_OP_READ_EQUAL;
                s.reg = NV_PFB_PRI_MMU_WPR2_ADDR_LO;
                s.mask = (NVU32)NV_PFB_PRI_MMU_WPR2_ADDR_LO_VAL_MASK << NV_PFB_PRI_MMU_WPR2_ADDR_LO_VAL_SHIFT;
                s.value = (NVU32)(p->frtsOffset >> NV_PFB_PRI_MMU_WPR2_ALIGNMENT_SHIFT) << NV_PFB_PRI_MMU_WPR2_ADDR_LO_VAL_SHIFT; break;
            default: return NV_FWSEC_EXEC_ERR_INDEX;
            }
        }
    }
    // Only the final read-only observations are outside GSP's aperture.
    if (s.kind != NV_FWSEC_OP_SKIP && ((s.reg & 3u) ||
        (!nvIsInGspAperture(s.reg) && s.name != NV_FWSEC_STEP_FRTS_ERROR &&
         s.name != NV_FWSEC_STEP_WPR_HIGH && s.name != NV_FWSEC_STEP_WPR_LOW)))
        return NV_FWSEC_EXEC_ERR_LAYOUT;
    *out = s;
    return NV_FWSEC_EXEC_OK;
}

enum NVFwsecFrtsHsOutcome { NV_FWSEC_HS_PENDING, NV_FWSEC_HS_FAILED, NV_FWSEC_HS_HALTED_IN_BUDGET };
enum NVFwsecFrtsCompletion {
    NV_FWSEC_COMPLETION_PENDING, NV_FWSEC_COMPLETION_OK, NV_FWSEC_COMPLETION_HS_FAILED,
    NV_FWSEC_COMPLETION_BAD_EVIDENCE, NV_FWSEC_COMPLETION_UNREADABLE,
    NV_FWSEC_COMPLETION_FRTS_ERROR, NV_FWSEC_COMPLETION_WPR_ABSENT,
    NV_FWSEC_COMPLETION_WPR_MISMATCH
};
struct NVFwsecFrtsResultRead { NVFwsecFrtsExecName name; NVU32 value; };

// Ordered read evidence from a future executor. Partial readable prefixes are
// pending, never success. Failed HS execution outranks even all-zero scratch.
// These predicates do not authenticate firmware or release any backing.
static inline NVFwsecFrtsCompletion nvFwsecFrtsObserveCompletion(
    const NVFwsecFrtsExecPlan *p, NVFwsecFrtsHsOutcome hs, bool dmaIdleObserved,
    const NVFwsecFrtsResultRead *reads, NVU32 count)
{
    if (nvFwsecFrtsExecValidate(p) != NV_FWSEC_EXEC_OK || count > 3 || (count && !reads))
        return NV_FWSEC_COMPLETION_BAD_EVIDENCE;
    if (hs == NV_FWSEC_HS_FAILED) return NV_FWSEC_COMPLETION_HS_FAILED;
    if (hs == NV_FWSEC_HS_PENDING) return NV_FWSEC_COMPLETION_PENDING;
    if (hs != NV_FWSEC_HS_HALTED_IN_BUDGET || !dmaIdleObserved) return NV_FWSEC_COMPLETION_BAD_EVIDENCE;
    for (NVU32 i = 0; i < count; ++i) {
        NVFwsecFrtsExecStep expected = {};
        if (nvFwsecFrtsExecutionStep(p, p->stepCount - 3 + i, nullptr, &expected) != NV_FWSEC_EXEC_OK ||
            reads[i].name != expected.name) return NV_FWSEC_COMPLETION_BAD_EVIDENCE;
        if (!nvFwsecFrtsExecReadable(reads[i].value)) return NV_FWSEC_COMPLETION_UNREADABLE;
        const NVU32 masked = reads[i].value & expected.mask;
        const bool matched = expected.kind == NV_FWSEC_OP_READ_NONZERO ? masked != 0 : masked == expected.value;
        if (!matched) return i == 0 ? NV_FWSEC_COMPLETION_FRTS_ERROR :
                             i == 1 ? NV_FWSEC_COMPLETION_WPR_ABSENT : NV_FWSEC_COMPLETION_WPR_MISMATCH;
    }
    return count == 3 ? NV_FWSEC_COMPLETION_OK : NV_FWSEC_COMPLETION_PENDING;
}

#endif // NV_GSP_FWSEC_FRTS_EXEC_HPP
