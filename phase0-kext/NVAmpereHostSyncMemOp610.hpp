// SPDX-License-Identifier: MIT
// GA107 Ampere Host GPFIFO (`AMPERE_CHANNEL_GPFIFO_A = 0xC56F`, `clc56f.h`)
// Hardware Sync, Cache-Coherency, MMU TLB Invalidation & Cross-Queue Timeline
// Semaphore Pushbuffer Encoders (subchannel 0):
//   - NVC56F_NON_STALL_INTERRUPT  (0x0020): host IRQ notification
//   - NVC56F_MEM_OP_A..D          (0x0028..0x0034):
//       SYS_MEMBAR / MEMBAR, L2_FLUSH_DIRTY, L2_SYSMEM_INVALIDATE, L2_CLEAN_COMPTAGS,
//       L2_WAIT_FOR_SYS_PENDING_READS, and in-stream GPU MMU TLB invalidate
//       (MEM_OP_D always preceded by MEM_OP_A..C!)
//   - NVC56F_SET_REFERENCE        (0x0050): host reference marker
//   - NVC56F_SEM_ADDR_LO..EXECUTE (0x005c..0x006c):
//       64-bit / 32-bit timeline ACQUIRE / ACQ_STRICT_GEQ / RELEASE (with WFI &
//       PTIMER timestamp) and atomic REDUCTION (IMIN..DEC)
//   - NVC56F_WFI (0x0078, CURRENT_VEID / ALL) & NVC56F_YIELD (0x0080, TSG).
//
// All method byte offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc56f.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_HOST_SYNC_MEMOP610_HPP
#define NV_AMPERE_HOST_SYNC_MEMOP610_HPP

#include "NVPushbuffer.hpp"
#include "NVGspRmBootstrap610.hpp"

// Verified clc56f.h host subchannel & method byte offsets.
#define NV_C56F_HOST_SUBCHANNEL                        0u
#define NV_C56F_NON_STALL_INTERRUPT                    0x0020u
#define NV_C56F_MEM_OP_A                               0x0028u
#define NV_C56F_SET_REFERENCE                          0x0050u
#define NV_C56F_SEM_ADDR_LO                            0x005cu
#define NV_C56F_WFI                                    0x0078u
#define NV_C56F_YIELD                                  0x0080u

// Verified clc56f.h MEM_OP_C / MEM_OP_D operation codes.
#define NV_C56F_MEMBAR_TYPE_SYS                        0x00u
#define NV_C56F_MEMBAR_TYPE_LOCAL                      0x01u

#define NV_C56F_MEM_OP_D_OP_MEMBAR                     0x05u
#define NV_C56F_MEM_OP_D_OP_MMU_TLB_INVALIDATE         0x09u
#define NV_C56F_MEM_OP_D_OP_L2_PEERMEM_INVALIDATE      0x0du
#define NV_C56F_MEM_OP_D_OP_L2_SYSMEM_INVALIDATE       0x0eu
#define NV_C56F_MEM_OP_D_OP_L2_CLEAN_COMPTAGS          0x0fu
#define NV_C56F_MEM_OP_D_OP_L2_FLUSH_DIRTY             0x10u
#define NV_C56F_MEM_OP_D_OP_L2_WAIT_SYS_PENDING_READS  0x15u

// Verified clc56f.h TLB invalidate PDB apertures (note hole 1 is invalid!).
#define NV_C56F_PDB_APERTURE_VIDMEM                    0x00u
#define NV_C56F_PDB_APERTURE_SYSMEM_COH                0x02u
#define NV_C56F_PDB_APERTURE_SYSMEM_NCOH               0x03u

// Verified clc56f.h SEM_EXECUTE operations & reductions.
#define NV_C56F_SEM_OP_ACQUIRE                         0x00u
#define NV_C56F_SEM_OP_RELEASE                         0x01u
#define NV_C56F_SEM_OP_ACQ_STRICT_GEQ                  0x02u
#define NV_C56F_SEM_OP_ACQ_CIRC_GEQ                    0x03u
#define NV_C56F_SEM_OP_ACQ_AND                         0x04u
#define NV_C56F_SEM_OP_ACQ_NOR                         0x05u
#define NV_C56F_SEM_OP_REDUCTION                       0x06u

#define NV_C56F_SEM_EXEC_SWITCH_TSG                    (1u << 12)
#define NV_C56F_SEM_EXEC_RELEASE_WFI                   (1u << 20)
#define NV_C56F_SEM_EXEC_PAYLOAD_64BIT                 (1u << 24)
#define NV_C56F_SEM_EXEC_RELEASE_TIMESTAMP             (1u << 25)
#define NV_C56F_SEM_EXEC_RED_UNSIGNED                  (1u << 31)

#define NV_C56F_SEM_RED_IMIN                           0u
#define NV_C56F_SEM_RED_IMAX                           1u
#define NV_C56F_SEM_RED_IXOR                           2u
#define NV_C56F_SEM_RED_IAND                           3u
#define NV_C56F_SEM_RED_IOR                            4u
#define NV_C56F_SEM_RED_IADD                           5u
#define NV_C56F_SEM_RED_INC                            6u
#define NV_C56F_SEM_RED_DEC                            7u

#define NV_C56F_WFI_SCOPE_CURRENT_VEID                 0u
#define NV_C56F_WFI_SCOPE_ALL                          1u
#define NV_C56F_YIELD_OP_TSG                           3u

// Exact emitted pushbuffer dword counts.
#define NV_C56F_MEM_OP_DWORDS                          5u
#define NV_C56F_SEM_EXEC_DWORDS                        6u
#define NV_C56F_WFI_YIELD_INTR_DWORDS                  2u
#define NV_C56F_VA40_LIMIT                             0x000000ffffffffffull

static inline bool nvC56fVa40Valid(NVGspWprU64 va, NVU32 align)
{
    if (!va || !align || (align & (align - 1u)) != 0u) return false;
    if ((va & (static_cast<NVGspWprU64>(align) - 1ull)) != 0ull) return false;
    return va <= NV_C56F_VA40_LIMIT;
}

static inline bool nvC56fMemOpL2OpValid(NVU32 op)
{
    return op == NV_C56F_MEM_OP_D_OP_L2_PEERMEM_INVALIDATE ||
           op == NV_C56F_MEM_OP_D_OP_L2_SYSMEM_INVALIDATE ||
           op == NV_C56F_MEM_OP_D_OP_L2_CLEAN_COMPTAGS ||
           op == NV_C56F_MEM_OP_D_OP_L2_FLUSH_DIRTY ||
           op == NV_C56F_MEM_OP_D_OP_L2_WAIT_SYS_PENDING_READS;
}

static inline bool nvC56fPdbApertureValid(NVU32 ap)
{
    return ap == NV_C56F_PDB_APERTURE_VIDMEM ||
           ap == NV_C56F_PDB_APERTURE_SYSMEM_COH ||
           ap == NV_C56F_PDB_APERTURE_SYSMEM_NCOH;
}

// Build 5-dword C56F MEM_OP_A..D system/local memory barrier (MEM_OP_D always preceded by A..C!).
static inline NVGspRm610Status nvC56fBuildMembarPush610(
    bool sysMembar, NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    if (!outPush || !outDwords || outCap < NV_C56F_MEM_OP_DWORDS)
        return NV_GSP_RM610_ERR_ARGUMENT;

    outPush[0] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C56F_HOST_SUBCHANNEL, NV_C56F_MEM_OP_A, 4u);
    outPush[1] = 0u;
    outPush[2] = 0u;
    outPush[3] = sysMembar ? NV_C56F_MEMBAR_TYPE_SYS : NV_C56F_MEMBAR_TYPE_LOCAL;
    outPush[4] = NV_C56F_MEM_OP_D_OP_MEMBAR << 27;
    *outDwords = NV_C56F_MEM_OP_DWORDS;
    return NV_GSP_RM610_OK;
}

// Build 5-dword C56F MEM_OP_A..D L2 cache operation (FLUSH_DIRTY / SYSMEM_INVALIDATE / CLEAN_COMPTAGS / WAIT_READS).
static inline NVGspRm610Status nvC56fBuildL2CacheOpPush610(
    NVU32 l2Op, NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    if (!outPush || !outDwords || outCap < NV_C56F_MEM_OP_DWORDS || !nvC56fMemOpL2OpValid(l2Op))
        return NV_GSP_RM610_ERR_ARGUMENT;

    outPush[0] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C56F_HOST_SUBCHANNEL, NV_C56F_MEM_OP_A, 4u);
    outPush[1] = 0u;
    outPush[2] = 0u;
    outPush[3] = 0u;
    outPush[4] = (l2Op & 0x1fu) << 27;
    *outDwords = NV_C56F_MEM_OP_DWORDS;
    return NV_GSP_RM610_OK;
}

// Build 5-dword C56F MEM_OP_A..D GPU MMU TLB invalidation (ALL PDBs or ONE 4KiB-aligned 59-bit PDB PA).
static inline NVGspRm610Status nvC56fBuildMmuTlbInvalidatePush610(
    bool invalidateAllPdbs, NVGspWprU64 pdbPhysAddr, NVU32 pdbAperture,
    bool emitSysmemBar, bool ackGlobally,
    NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    if (!outPush || !outDwords || outCap < NV_C56F_MEM_OP_DWORDS)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!invalidateAllPdbs) {
        if (!pdbPhysAddr || (pdbPhysAddr & 0xfffu) != 0ull ||
            (pdbPhysAddr >> 32) > 0x07ffffffull || !nvC56fPdbApertureValid(pdbAperture))
            return NV_GSP_RM610_ERR_ARGUMENT;
    }

    const NVU32 opA = emitSysmemBar ? (1u << 11) : 0u;
    NVU32 opC = (invalidateAllPdbs ? 1u : 0u) | (ackGlobally ? (1u << 5) : 0u);
    NVU32 opD = (NV_C56F_MEM_OP_D_OP_MMU_TLB_INVALIDATE << 27);
    if (!invalidateAllPdbs) {
        opC |= ((pdbAperture & 0x3u) << 10) | static_cast<NVU32>(pdbPhysAddr & 0xfffff000u);
        opD |= static_cast<NVU32>((pdbPhysAddr >> 32) & 0x07ffffffu);
    }

    outPush[0] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C56F_HOST_SUBCHANNEL, NV_C56F_MEM_OP_A, 4u);
    outPush[1] = opA;
    outPush[2] = 0u;
    outPush[3] = opC;
    outPush[4] = opD;
    *outDwords = NV_C56F_MEM_OP_DWORDS;
    return NV_GSP_RM610_OK;
}

// Build 6-dword C56F 64-bit/32-bit host timeline semaphore ACQUIRE / ACQ_STRICT_GEQ / RELEASE (with WFI & timestamp).
static inline NVGspRm610Status nvC56fBuildHostSemaphorePush610(
    NVGspWprU64 semGpuVa40, NVGspWprU64 payload64, NVU32 semOp,
    bool payload64Bit, bool acquireSwitchTsg, bool releaseWfi, bool releaseTimestamp16B,
    NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    if (!outPush || !outDwords || outCap < NV_C56F_SEM_EXEC_DWORDS ||
        semOp > NV_C56F_SEM_OP_ACQ_NOR)
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 align = (semOp == NV_C56F_SEM_OP_RELEASE && releaseTimestamp16B) ? 16u
                      : (payload64Bit ? 8u : 4u);
    if (!nvC56fVa40Valid(semGpuVa40, align))
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVU32 exec = (semOp & 0x7u) | (payload64Bit ? NV_C56F_SEM_EXEC_PAYLOAD_64BIT : 0u);
    if (semOp == NV_C56F_SEM_OP_RELEASE) {
        if (releaseWfi)          exec |= NV_C56F_SEM_EXEC_RELEASE_WFI;
        if (releaseTimestamp16B) exec |= NV_C56F_SEM_EXEC_RELEASE_TIMESTAMP;
    } else if (acquireSwitchTsg) {
        exec |= NV_C56F_SEM_EXEC_SWITCH_TSG;
    }

    outPush[0] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C56F_HOST_SUBCHANNEL, NV_C56F_SEM_ADDR_LO, 5u);
    outPush[1] = static_cast<NVU32>(semGpuVa40 & 0xffffffffull);
    outPush[2] = static_cast<NVU32>((semGpuVa40 >> 32) & 0xffu);
    outPush[3] = static_cast<NVU32>(payload64 & 0xffffffffull);
    outPush[4] = payload64Bit ? static_cast<NVU32>(payload64 >> 32) : 0u;
    outPush[5] = exec;
    *outDwords = NV_C56F_SEM_EXEC_DWORDS;
    return NV_GSP_RM610_OK;
}

// Build 6-dword C56F host atomic semaphore reduction (IMIN..DEC, 32/64-bit, signed/unsigned).
static inline NVGspRm610Status nvC56fBuildHostSemaphoreReductionPush610(
    NVGspWprU64 semGpuVa40, NVGspWprU64 operand64,
    NVU32 reductionOp, bool isUnsigned, bool payload64Bit, bool releaseWfi,
    NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    const NVU32 align = payload64Bit ? 8u : 4u;
    if (!outPush || !outDwords || outCap < NV_C56F_SEM_EXEC_DWORDS ||
        reductionOp > NV_C56F_SEM_RED_DEC || !nvC56fVa40Valid(semGpuVa40, align))
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 exec = NV_C56F_SEM_OP_REDUCTION |
                       (releaseWfi ? NV_C56F_SEM_EXEC_RELEASE_WFI : 0u) |
                       (payload64Bit ? NV_C56F_SEM_EXEC_PAYLOAD_64BIT : 0u) |
                       ((reductionOp & 0xfu) << 27) |
                       (isUnsigned ? NV_C56F_SEM_EXEC_RED_UNSIGNED : 0u);

    outPush[0] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C56F_HOST_SUBCHANNEL, NV_C56F_SEM_ADDR_LO, 5u);
    outPush[1] = static_cast<NVU32>(semGpuVa40 & 0xffffffffull);
    outPush[2] = static_cast<NVU32>((semGpuVa40 >> 32) & 0xffu);
    outPush[3] = static_cast<NVU32>(operand64 & 0xffffffffull);
    outPush[4] = payload64Bit ? static_cast<NVU32>(operand64 >> 32) : 0u;
    outPush[5] = exec;
    *outDwords = NV_C56F_SEM_EXEC_DWORDS;
    return NV_GSP_RM610_OK;
}

// Build 2-dword C56F host WFI (CURRENT_VEID or ALL), TSG YIELD, or NON_STALL_INTERRUPT.
static inline NVGspRm610Status nvC56fBuildWfiPush610(
    NVU32 scope, NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    if (!outPush || !outDwords || outCap < NV_C56F_WFI_YIELD_INTR_DWORDS || scope > NV_C56F_WFI_SCOPE_ALL)
        return NV_GSP_RM610_ERR_ARGUMENT;
    outPush[0] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C56F_HOST_SUBCHANNEL, NV_C56F_WFI, 1u);
    outPush[1] = scope;
    *outDwords = NV_C56F_WFI_YIELD_INTR_DWORDS;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvC56fBuildYieldTsgPush610(
    NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    if (!outPush || !outDwords || outCap < NV_C56F_WFI_YIELD_INTR_DWORDS)
        return NV_GSP_RM610_ERR_ARGUMENT;
    outPush[0] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C56F_HOST_SUBCHANNEL, NV_C56F_YIELD, 1u);
    outPush[1] = NV_C56F_YIELD_OP_TSG;
    *outDwords = NV_C56F_WFI_YIELD_INTR_DWORDS;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvC56fBuildNonStallInterruptPush610(
    NVU32 handleOrToken, NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    if (!outPush || !outDwords || outCap < NV_C56F_WFI_YIELD_INTR_DWORDS)
        return NV_GSP_RM610_ERR_ARGUMENT;
    outPush[0] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C56F_HOST_SUBCHANNEL, NV_C56F_NON_STALL_INTERRUPT, 1u);
    outPush[1] = handleOrToken;
    *outDwords = NV_C56F_WFI_YIELD_INTR_DWORDS;
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_HOST_SYNC_MEMOP610_HPP
