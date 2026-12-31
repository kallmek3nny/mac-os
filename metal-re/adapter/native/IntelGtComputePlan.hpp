// SPDX-License-Identifier: MIT
// Decode and validate a 25G342 AppleIntelICLGraphicsMTLDriver compute
// command stream (0x40000 / 0x40002 / 0x40001) into a bounded Gen11 kernel,
// GPGPU_WALKER grid geometry, and rebased CURBE buffer table.
#pragma once
#include "IntelGtBlitPlan.hpp"

namespace IntelGtConnection {
struct ComputeBinding {
    U32 resID;
    U32 arenaOffset;
    U32 copyBytes;
    bool writable;
    bool isDriverUniform;
    U32 baseOffset = 0u;
    bool isHeapBacking = false;
};

struct ComputeTexBinding {
    U32 resID;
    U32 width, height, pitch, bpp, genFormat;
    U32 bti;
    bool isTileY;
    bool writable;
    U32 baseOffset = 0u;
    bool isHeapBacking = false;
};

struct ComputeInheritedState {
    U32 prevBatchID, prevBatchCursorDw;
    U32 instID, dynID, surfID;
    U32 surfBaseOff, dynBaseOff, indirBaseOff, instBaseOff;
};

// Numeric fields only. The walker uses a byte offset within a bounded heap;
// never publish a pointer, indirect payload or shader through this record.
struct ComputeDispatchReject {
    enum Check : U32 {
        None, Simd, Slm, GridX, GridY, GridZ, GridVolume, Threads,
        IndirectOffset, IndirectExtent, IndirectMinimum, ChainedDepth
    } check;
    U32 walker, gx, gy, gz, threads, length, offset, span, simd, slm, header;
};
static_assert(sizeof(ComputeDispatchReject)==12u*sizeof(U32),"dispatch diagnostic layout");

struct ComputePlan {
    enum : U32 {
        MaxWalkers       = 1024,
        MaxGroupsZ       = 4096, // GPGPU_WALKER DW12, same policy bound as X
        MaxChainedGroupsZ = 256,
        MaxKernelBytes   = 128 * 1024,
        MaxCurbeDwords   = 64,       // up to 8 GRFs (256B) of cross-thread CURBE (r4..r11)
        MaxIndirectBytes = 16 * 1024,// raw GPGPU_WALKER indirect buffer (cross-thread + per-thread GRFs)
        MaxBindings      = 16,
        // Must equal IGGT_FULL_ARENA_BASE_VA + IGGT_FULL_DATA_OFFSET (asserted in IntelGtNativeTest.cpp).
        ArenaDataVA      = 0x03300000u,
        ArenaDataBytes   = 2 * 1024 * 1024,
        ArenaTextureBytes = 96 * 1024 * 1024,
        UniformCopyCap   = 16 * 1024,
    };
    U32 kernelBytes;
    unsigned char kernel[MaxKernelBytes];
    U32 curbeDwords;
    U32 curbe[MaxCurbeDwords];
    U32 iddCurbeReadRegs;
    U32 iddCrossThreadRegs;
    U32 indirectBytes;
    unsigned char indirectData[MaxIndirectBytes];
    bool useRawIndirect;
    // Per-thread r1 (local_id_x) and r2 (local_id_y) words captured directly from
    // Apple's GPGPU_WALKER indirect payload for tpg==1 dispatches (SIMD8/16/32).
    U32 localR1[8];
    U32 localR2[8];
    bool hasLocalPayload;
    U32 bindingCount;
    ComputeBinding bindings[MaxBindings];
    ComputeTexBinding texOut;
    ComputeTexBinding texIn;
    ComputeTexBinding texIn2;
    U32 arenaUsed;
    U32 groupCountX, groupCountY, groupCountZ, threadsPerGroup;
    U32 slmSizeEnc;
    bool barrierEnable;
    U32 rightExecMask, bottomExecMask;
    U32 simdWidth;
    bool simd16;
    bool simd32;
    bool samplerUnorm;
    bool samplerNearest;
    bool samplerBorder;
    U32  samplerAddrMode; // 0=WRAP, 1=MIRROR, 2=CLAMP, 4=CLAMP_BORDER (default 2=CLAMP)
    U32  lastTexAcc;
    U32  lastTexHint;
    U32  rejectReason;
    U32  rejectDetail;
    U32  rejectExtra;
    ComputeDispatchReject dispatchReject;
    U32  rejectDump[64]; // Raw state behind an unmatched compute texture token (valid when rejectDumpWords != 0)
    U32  rejectDumpWords;
    U32  totalWalkers;
    bool standalone;
    bool hasPreBlit;
    BlitPlan preBlit;
    bool hasPostBlit;
    BlitPlan postBlit;
    bool isNoOp;
    bool valid;
    // Heap-resident parser scratch (keeps kernel stack frames well below 2 KiB):
    struct WalkerRec {
        U32 subOff;
        U32 batchStartDw;
        U32 iddOff;
        U32 walkerOff;
        U32 prevWalkerDwInSub;
        unsigned short walkerIdxInSub;
        unsigned short walkersInSub;
        ComputeInheritedState inherited;
        U32 cmdStart,cmdEnd,groupCount,batchID;
    };
    struct TexBindTok { U32 batchDw, ref, baseOff, surfOff; };
    WalkerRec  parseWalkers[MaxWalkers];
    TexBindTok parseTexToks[32];
};

inline bool isComputeTexFormatSupported(U32 genFormat, U32 bpp) {
    return stage4SurfaceFormatSupported(genFormat, bpp);
}

// Check if a 16-byte Gen11 instruction is an EOT send/sends (opcode 0x31/0x32/0x33/0x34, EOT bit 127).
inline bool isGen11Eot(const unsigned char *inst) {
    const U32 dw0 = readWord(inst);
    const U32 dw3 = readWord(inst + 12);
    const U32 op = dw0 & 0x7Fu;
    const bool compacted = ((dw0 >> 29) & 1u) != 0u;
    const bool eot = ((dw3 >> 31) & 1u) != 0u;
    return !compacted && (op == 0x31u || op == 0x32u || op == 0x33u || op == 0x34u) && eot;
}

template<class Mapping>
bool selectComputeWalker(const Submission &s,const Storage<Mapping> &pool,ComputePlan &out,U32 walkerIndex);

#ifndef _MSC_VER
__attribute__((noinline))
#endif
inline void scanComputeSbaOffsetsHelper(const unsigned char *batch, U32 limitBytes,
                                        U64 surfVA, U32 surfBytes, U32 &surfBaseOff,
                                        U64 dynVA,  U32 dynBytes,  U32 &dynBaseOff,
                                        U32 &indirBaseOff,
                                        U64 instVA, U32 instBytes, U32 &instBaseOff) {
    if (!batch || limitBytes < 48u) return;
    auto decodeSbaOff = [](U32 lo, U32 hi, U64 resVa, U32 resBytes, U32 &ioOff) {
        if ((lo & 1u) == 0u) return;
        const U64 va = (U64(hi) << 32) | U64(lo & ~0xFFFu);
        if (!va) {
            ioOff = 0u;
        } else if (resVa && va >= resVa && va - resVa < resBytes) {
            ioOff = U32(va - resVa);
        } else if (va < ScratchVA && va < resBytes) {
            ioOff = U32(va);
        } else {
            ioOff = 0u;
        }
    };
    for (U32 o = 0u; o + 4u <= limitBytes; ) {
        const U32 hdr = readWord(batch + o);
        if (hdr == 0u) { o += 4u; continue; }
        if (hdr == 0x05000000u) break;
        const U32 type = hdr >> 29;
        U32 dwords = 1u;
        if (type == 0u) {
            const U32 miOp = (hdr >> 23) & 0x3Fu;
            if (miOp < 0x10u) dwords = 1u;
            else if (miOp == 0x1Cu) dwords = (hdr & 0x1Fu) + 2u;
            else if (miOp == 0x1Au || miOp == 0x26u) dwords = (hdr & 0x3Fu) + 2u;
            else if (miOp == 0x20u) dwords = (hdr & 0x3FFu) + 2u;
            else dwords = (hdr & 0xFFu) + 2u;
        } else if (type == 2u) {
            dwords = (hdr & 0xFFu) + 2u;
        } else if (type == 3u) {
            dwords = ((hdr & 0xFFFF0000u) == 0x69040000u) ? 1u : ((hdr & 0xFFu) + 2u);
        } else {
            break;
        }
        if (o + dwords * 4u > limitBytes) break;
        if ((hdr & 0xFFFF0000u) == 0x61010000u && dwords >= 12u) {
            decodeSbaOff(readWord(batch + o + 16u), readWord(batch + o + 20u), surfVA, surfBytes, surfBaseOff);
            decodeSbaOff(readWord(batch + o + 24u), readWord(batch + o + 28u), dynVA,  dynBytes,  dynBaseOff);
            decodeSbaOff(readWord(batch + o + 32u), readWord(batch + o + 36u), dynVA,  dynBytes,  indirBaseOff);
            decodeSbaOff(readWord(batch + o + 40u), readWord(batch + o + 44u), instVA, instBytes, instBaseOff);
        }
        o += dwords * 4u;
    }
}

template<class Mapping>
#ifndef _MSC_VER
__attribute__((noinline))
#endif
inline void trackSkippedComputeSubHelper(const Storage<Mapping> &pool,
                                         const unsigned char *entries, U32 groupCount,
                                         const unsigned char *cmd, U32 cmdLen,
                                         ComputeInheritedState &st) {
    if (cmdLen < 28u) return;
    const U32 firstTok = readWord(cmd);
    if ((firstTok != 0x10000u && firstTok != 0x40000u) || readWord(cmd + 4u) != 28u) return;
    U32 batchRef = readWord(cmd + 12u);
    U32 batchBaseBytes = readWord(cmd + 16u);
    U32 pos = 28u;
    bool chainDone = false;
    while (!chainDone && pos <= cmdLen) {
        U32 subEndDw = 0u;
        bool sawChain = false;
        U32 nextBatchRef = 0u, nextBatchBaseBytes = 0u;
        for (; pos + 8u <= cmdLen; ) {
            const U32 tok = readWord(cmd + pos), sz = readWord(cmd + pos + 4u);
            if (sz < 12u || sz > cmdLen-pos || (sz % 4u)) { chainDone = true; break; }
            if (tok == 0x10000u && sz == 28u && firstTok == 0x10000u) {
                nextBatchRef       = readWord(cmd + pos + 12u);
                nextBatchBaseBytes = readWord(cmd + pos + 16u);
                subEndDw           = readWord(cmd + pos + 20u);
                pos += sz;
                sawChain = true;
                break;
            } else if (tok == 0x10003u && sz == 32u) {
                const U32 iRef = readWord(cmd + pos + 12u);
                const U32 dRef = readWord(cmd + pos + 16u);
                const U32 sRef = readWord(cmd + pos + 20u);
                if (validResRef(entries, groupCount, iRef)) {
                    const U32 id = resRefID(entries, iRef);
                    if (id && id != st.instID) { st.instID = id; st.instBaseOff = 0u; }
                }
                if (validResRef(entries, groupCount, dRef)) {
                    const U32 id = resRefID(entries, dRef);
                    if (id && id != st.dynID) { st.dynID = id; st.dynBaseOff = 0u; st.indirBaseOff = 0u; }
                }
                if (validResRef(entries, groupCount, sRef)) {
                    const U32 id = resRefID(entries, sRef);
                    if (id && id != st.surfID) { st.surfID = id; st.surfBaseOff = 0u; }
                }
            } else if (tok == 0x40002u && sz == 36u) {
                const U32 bId = validResRef(entries, groupCount, batchRef) ? resRefID(entries, batchRef) : 0u;
                const U32 dRef = readWord(cmd + pos + 12u);
                const U32 sRef = readWord(cmd + pos + 16u);
                const U32 iRef = readWord(cmd + pos + 20u);
                if (validResRef(entries, groupCount, dRef)) {
                    const U32 id = resRefID(entries, dRef);
                    if (id && id != bId && id != st.dynID) { st.dynID = id; st.dynBaseOff = 0u; st.indirBaseOff = 0u; }
                }
                if (validResRef(entries, groupCount, sRef)) {
                    const U32 id = resRefID(entries, sRef);
                    if (id && id != bId && id != st.surfID) { st.surfID = id; st.surfBaseOff = 0u; }
                }
                if (validResRef(entries, groupCount, iRef)) {
                    const U32 id = resRefID(entries, iRef);
                    if (id && id != bId && id != st.instID) { st.instID = id; st.instBaseOff = 0u; }
                }
            } else if (tok == 0x10001u && sz >= 40u) {
                subEndDw = readWord(cmd + pos + 12u);
                pos += sz;
                chainDone = true;
                break;
            } else if (tok == 0x40001u && sz >= 28u) {
                subEndDw = readWord(cmd + pos + 12u);
                pos += sz;
                chainDone = true;
                break;
            }
            pos += sz;
        }
        if (!sawChain) chainDone = true;
        if (validResRef(entries, groupCount, batchRef)) {
            const U32 bID = resRefID(entries, batchRef);
            if (bID) {
                U32 bStartDw = 0u;
                if (batchBaseBytes && (batchBaseBytes & 3u) == 0u) bStartDw = batchBaseBytes / 4u;
                else if (bID == st.prevBatchID) bStartDw = st.prevBatchCursorDw;
                U32 bBytes = 0u;
                const unsigned char *bRaw = pool.driverBytesOf(bID, bBytes);
                if (bRaw && subEndDw) {
                    if (bStartDw && subEndDw > bStartDw &&
                        (U64(bStartDw) + subEndDw) * 4u > bBytes && U64(subEndDw) * 4u <= bBytes)
                        subEndDw -= bStartDw;
                    if ((U64(bStartDw) + subEndDw) * 4u <= bBytes) {
                        U32 sBytes = 0u, dBytes = 0u, iBytes = 0u;
                        if (st.surfID) pool.driverBytesOf(st.surfID, sBytes);
                        if (st.dynID)  pool.driverBytesOf(st.dynID,  dBytes);
                        if (st.instID) pool.driverBytesOf(st.instID, iBytes);
                        scanComputeSbaOffsetsHelper(
                            bRaw + U64(bStartDw) * 4u, subEndDw * 4u,
                            st.surfID ? pool.vaOf(st.surfID) : 0ull, sBytes, st.surfBaseOff,
                            st.dynID  ? pool.vaOf(st.dynID)  : 0ull, dBytes, st.dynBaseOff,
                            st.indirBaseOff,
                            st.instID ? pool.vaOf(st.instID) : 0ull, iBytes, st.instBaseOff);
                    }
                }
                st.prevBatchID = bID;
                st.prevBatchCursorDw = bStartDw + subEndDw;
            }
        }
        if (sawChain) {
            batchRef = nextBatchRef;
            batchBaseBytes = nextBatchBaseBytes;
        }
    }
}

template<class Mapping>
bool planCompute(const Submission &s, const Storage<Mapping> &pool, ComputePlan &out, U32 walkerIndex = 0u,
                 U32 subBegin = 0u, U32 subEnd = ~0u) {
    out.valid = false;
    out.kernelBytes = out.bindingCount = 0u;
    out.rejectReason = 0u;
    out.rejectDetail = 0u;
    out.rejectExtra = 0u;
    out.dispatchReject.check=ComputeDispatchReject::None;
    out.rejectDumpWords = 0u;
    out.totalWalkers = 0u;
    out.standalone = false;
    out.hasPreBlit = false;
    out.preBlit.count=0u; out.preBlit.isNoOp=false;
    out.hasPostBlit = false;
    out.postBlit.count=0u; out.postBlit.isNoOp=false;
    out.isNoOp = false;
    auto cfail = [&](U32 reason, U32 detail = 0u) -> bool {
        out.rejectReason = reason;
        out.rejectDetail = detail;
        return false;
    };
    if (s.count != 1 || !s.scheduled || !s.completed || s.scheduled == s.completed || s.commands == s.segments)
        return cfail(1u, s.count);
    const auto *listReg = pool.list(s.segments);
    const auto *cmdReg  = pool.list(s.commands);
    if (!listReg || !cmdReg || listReg->bytes < 40 || cmdReg->bytes < 56) return cfail(1u, 1u);
    U32 segOff = 0u;
    if (listReg->bytes >= 64u && readWord(listReg->cpu + 12) == 0x40000001u) segOff = 24u;
    const unsigned char *header = listReg->cpu + segOff;
    const U32 segBytes = U32(listReg->bytes - segOff);
    if (segBytes < 40u) return cfail(1u, 2u);
    const U32 seq = readWord(header);
    const U32 nSub = readWord(header + 8);
    const U32 outerFlags = readWord(header + 12);
    const U32 totalSegBytes = outerFlags & 0x0FFFFFFFu;
    const U32 outerHi = outerFlags >> 28;
    if (seq < 2 || readWord(header + 4) || !validSubsegmentCount(nSub,totalSegBytes) ||
        (outerHi != 8u && outerHi != 0u) || totalSegBytes < 40u || totalSegBytes > segBytes)
        return cfail(1u, nSub);

    // Pass 1: Validate all sub-segments: 0x40000 compute encoders (active or empty 56B no-op)
    // plus optional leading/trailing 0x10000 sync/blit sub-segments. Build a
    // per-submission index so preflight and execution can share the scan.
    auto *walkers = out.parseWalkers;
    U64 scanBytes=0;
    U32 walkerCount = 0u;
    U32 curSubOff = 16u;
    ComputeInheritedState inh = {};
    bool sawComputeSub = false, sawNonEmptyPostBlit = false;

    for (U32 sub = 0u; sub < nSub; ++sub) {
        if (curSubOff + 24u > totalSegBytes) return cfail(1u, 0x20001u);
        const unsigned char *sHdr = header + curSubOff;
        const U32 subSeq = readWord(sHdr + 0u), subPad = readWord(sHdr + 4u);
        const U32 cmdStart = readWord(sHdr + 8u), cmdEnd = readWord(sHdr + 12u);
        const U32 totalRes = readWord(sHdr + 16u), groupCount = readWord(sHdr + 20u);
        const U32 subBytes = 24u + groupCount * 88u;
        const bool seqOk = (sub == 0u) ? (subSeq == seq + 1u) : (subSeq > seq);
        if (!seqOk || subPad || !groupCount || groupCount > MaxResources ||
            totalRes < groupCount || totalRes > groupCount * 6u ||
            curSubOff + subBytes > totalSegBytes ||
            cmdStart > cmdEnd || cmdEnd > cmdReg->bytes || (cmdStart % 4) || (cmdEnd % 4))
            return cfail(1u, (sub == 0u) ? ((totalRes << 16) | (groupCount & 0xFFFFu)) : 0x20002u);
        if (sub < subBegin) {
            trackSkippedComputeSubHelper(pool, sHdr + 24u, groupCount,
                                         cmdReg->cpu + cmdStart, cmdEnd - cmdStart, inh);
            curSubOff += subBytes;
            continue;
        }
        if (sub >= subEnd) {
            curSubOff += subBytes;
            continue;
        }

        const U32 cmdLen = cmdEnd - cmdStart;
        const unsigned char *cmd = cmdReg->cpu + cmdStart;
        const unsigned char *entries = sHdr + 24u;
        if (cmdLen < 4u) return cfail(2u, cmdLen);
        const U32 firstTok = readWord(cmd);

        if (firstTok == 0x40000u) {
            if (sawNonEmptyPostBlit) return cfail(1u, 0x31000u | sub);
            if (cmdLen < 56u || readWord(cmd + 4u) != 28u) return cfail(2u, cmdLen);
            if (readWord(cmd + 8u)) return cfail(2u, 0x40008u);
            const U32 batchRef = readWord(cmd + 12u);
            if (batchRef && !validResRef(entries, groupCount, batchRef)) return cfail(2u, 0x4000cu);
            const U32 batchBaseBytes = readWord(cmd + 16u);
            if (batchBaseBytes & 3u) return cfail(2u, 0x40010u);
            if (readWord(cmd + 24u) & ~1u) return cfail(2u, 0x40018u);

            U32 dynRef = ~0u, instRef = ~0u, surfRef = ~0u, batchEndDw = 0u;
            bool sawEnd = false, sawStateTok = false;
            for (U32 pos = 28u; pos + 8u <= cmdLen; ) {
                const U32 tok = readWord(cmd + pos), sz = readWord(cmd + pos + 4u);
                if (sz < 12u || sz > cmdLen-pos || (sz % 4)) return cfail(2u, sz);
                if (tok == 0x40002u && sz == 36u) {
                    dynRef  = readWord(cmd + pos + 12u);
                    surfRef = readWord(cmd + pos + 16u);
                    instRef = readWord(cmd + pos + 20u);
                    if (!validResRef(entries, groupCount, dynRef) || !validResRef(entries, groupCount, instRef) ||
                        !validResRef(entries, groupCount, surfRef))
                        return cfail(3u, 1u | 2u | 4u);
                    sawStateTok = true;
                } else if (tok == 0x40004u && sz >= 56u) {
                    const U32 cnt = readWord(cmd + pos + 16u) & 0xFFFFu;
                    const U32 stride = (cnt && 24u + cnt * 32u == sz) ? 32u :
                                       ((cnt && 32u + cnt * 24u == sz) ? 24u : 0u);
                    if (!cnt || !stride) return cfail(2u, 0x40004u | (cnt << 16));
                    for (U32 k = 0u; k < cnt; ++k) {
                        const U32 eOff = pos + 32u + k * stride;
                        if (eOff + 16u > pos + sz) return cfail(2u, 0x40005u);
                        if (!validResRef(entries, groupCount, readWord(cmd + eOff))) return cfail(2u, 0x40006u);
                    }
                } else if (tok == 0x40003u && sz >= 16u && sz <= 48u) {
                    if (!validResRef(entries, groupCount, readWord(cmd + pos + 12u)))
                        return cfail(2u, 0x40003u);
                } else if (tok == 0x40008u && sz >= 12u && sz <= 48u) {
                    // Compute barrier / synchronization hint token (no-op on Stage 4).
                } else if (tok == 0x40001u && sz >= 28u && sz <= 512u && !(sz & 3u)) {
                    if (pos + sz != cmdLen) return cfail(2u, tok);
                    batchEndDw = readWord(cmd + pos + 12u);
                    sawEnd = true;
                } else {
                    return cfail(2u, (tok & 0xFFFFu) | ((sz & 0xFFFFu) << 16));
                }
                pos += sz;
            }
            if (!sawEnd) return cfail(3u, 0u);
            sawComputeSub = true;
            // Empty 0-dispatch compute encoder (0x40000(28) + 0x40001(28..128) with no 0x40002):
            // valid no-op (e.g. mediaanalysisd R#3 totalRes=2/groupCount=2). When ModeMixed inherits
            // state heaps from sub < subBegin with batchEndDw > 0, execute the inherited compute batch.
            if (!sawStateTok && (!batchEndDw || !inh.dynID || !inh.instID)) {
                curSubOff += subBytes;
                continue;
            }
            if (sawStateTok && (totalRes < 4u || cmdLen < 92u))
                return cfail(1u, (totalRes << 16) | (groupCount & 0xFFFFu));
            if (!batchEndDw)
                return cfail(3u, 1u | ((dynRef != ~0u) ? 2u : 0u) | ((instRef != ~0u) ? 4u : 0u));

            const U32 batchID = resRefID(entries, batchRef);
            U32 batchStartDw = 0u;
            if (batchBaseBytes) batchStartDw = batchBaseBytes / 4u;
            else if (batchID == inh.prevBatchID) batchStartDw = inh.prevBatchCursorDw;
            U32 batchBytes = 0u;
            const unsigned char *batchRaw = pool.driverBytesOf(batchID, batchBytes);
            if (batchRaw && batchStartDw && batchEndDw > batchStartDw &&
                (U64(batchStartDw) + batchEndDw) * 4u > batchBytes && U64(batchEndDw) * 4u <= batchBytes)
                batchEndDw -= batchStartDw;
            if (!batchRaw || (U64(batchStartDw) + batchEndDw) * 4u > batchBytes)
                return cfail(3u, 0x10000u | (batchEndDw & 0xFFFFu));
            const unsigned char *batch = batchRaw + U64(batchStartDw) * 4u;
            scanBytes+=U64(batchEndDw)*4u;
            if (scanBytes>16u*1024u*1024u) return cfail(3u,0x10001u);

            U32 curIddOff = 0u, subFirstWalker = walkerCount, subWalkers = 0u, prevWalkerDwInSub = 0u;
            bool hasIdd = false;
            for (U32 off = 0u; off + 16u <= batchEndDw * 4u; off += 4u) {
                const U32 w = readWord(batch + off);
                if ((w & 0xFFFF0000u) == 0x70020000u) {
                    curIddOff = readWord(batch + off + 12u);
                    hasIdd = true;
                } else if (w == 0x7105000du && off + 60u <= batchEndDw * 4u) {
                    if (hasIdd) {
                        const U32 iddIdx = readWord(batch + off + 4u) & 0x3Fu;
                        if (U64(curIddOff)+iddIdx*32u+32u>0xffffffffull) return cfail(3u,2u);
                        if (walkerCount>=ComputePlan::MaxWalkers) return cfail(3u,((walkerCount+1u)<<16)|1u);
                        walkers[walkerCount] = {segOff+curSubOff, batchStartDw, curIddOff + iddIdx * 32u, off,
                                                prevWalkerDwInSub, static_cast<unsigned short>(subWalkers), 0u,
                                                inh,cmdStart,cmdEnd,groupCount,batchID};
                        prevWalkerDwInSub = off / 4u;
                        ++subWalkers;
                        ++walkerCount;
                    }
                }
            }
            if (!hasIdd || !subWalkers) return cfail(3u, (subWalkers << 16) | (hasIdd ? 1u : 0u));
            for (U32 wi = subFirstWalker; wi < walkerCount; ++wi)
                walkers[wi].walkersInSub = static_cast<unsigned short>(subWalkers);
            if (sub+1u<nSub)
                trackSkippedComputeSubHelper(pool, entries, groupCount, cmd, cmdLen, inh);
            inh.prevBatchID = batchID;
            inh.prevBatchCursorDw = batchStartDw + batchEndDw;
        } else if (firstTok == 0x10000u && (sawComputeSub || nSub > 1u)) {
            BlitPlan &dstBlit = sawComputeSub ? out.postBlit : out.preBlit;
            bool &hasBlitFlag = sawComputeSub ? out.hasPostBlit : out.hasPreBlit;
            if (cmdLen >= 68u && readWord(cmd + 4u) == 28u &&
                readWord(cmd + 28u) == 0x10001u &&
                readWord(cmd + 32u) >= 40u && readWord(cmd + 32u) <= 512u &&
                !(readWord(cmd + 32u) & 3u) && 28u + readWord(cmd + 32u) == cmdLen &&
                readWord(cmd + 36u) == 0u) {
                // Empty synchronizeResource / trailing fence sub-segment (drawDw == 0).
            } else if (cmdLen >= 68u) {
                U32 bStep = 0u;
                if (!planBlitsSubSegment(entries, groupCount, totalRes, cmd, cmdLen,
                                         [&](U32 id) { return pool.metaOf(id); },
                                         [&](U32 id, U32 &len) { return pool.driverBytesOf(id, len); },
                                         [&](U32 id) { return pool.vaOf(id); },
                                         dstBlit, &bStep, hasBlitFlag, inh.instID, inh.dynID, inh.surfID)) {
                    const U32 tok3 = (cmdLen >= 64u) ? (readWord(cmd + 60u) & 0xFFu) : 0u;
                    return cfail(1u, 0x200000u | ((bStep & 0xFFu) << 12) | (tok3 << 8) | (cmdLen & 0xFFu));
                }
                if (!dstBlit.isNoOp && dstBlit.count > 0u) {
                    hasBlitFlag = true;
                    if (sawComputeSub) sawNonEmptyPostBlit = true;
                }
            } else {
                return cfail(1u, 0x20003u);
            }
            if (sub+1u<nSub)
                trackSkippedComputeSubHelper(pool, entries, groupCount, cmd, cmdLen, inh);
        } else {
            if (sub == 0u) return cfail(2u, firstTok);
            return cfail(1u, 0x30000u | ((firstTok >> 8) & 0xFF00u) | (cmdLen & 0xFFu));
        }
        curSubOff += subBytes;
    }

    if (curSubOff != totalSegBytes || !sawComputeSub) return cfail(1u, 3u);
    if (!walkerCount) {
        if (walkerIndex != 0u) return cfail(3u, 0u);
        out.totalWalkers = 0u;
        out.isNoOp = true;
        out.valid = true;
        return true;
    }
    out.totalWalkers=walkerCount;
    // Deep dispatches passed standalone coordinate checks. A newly admitted
    // chain timed out on the physical RCS. Keep the original depth bound for
    // all chains and mixed command slices, including their indexed rechecks.
    out.standalone=walkerCount==1u && !subBegin && subEnd==~0u && !out.hasPreBlit && !out.hasPostBlit;
    return selectComputeWalker(s,pool,out,walkerIndex);
}

// Only called under the same submission gate as planCompute. Bounds and
// inherited heaps come from the index; shared tokens are checked on each use.
template<class Mapping>
bool selectComputeWalker(const Submission &s,const Storage<Mapping> &pool,ComputePlan &out,U32 walkerIndex) {
    out.valid=false;
    out.kernelBytes=out.curbeDwords=out.indirectBytes=out.bindingCount=out.arenaUsed=0;
    out.texOut={}; out.texIn={}; out.texIn2={};
    out.useRawIndirect=out.samplerUnorm=out.samplerNearest=out.samplerBorder=false;
    out.samplerAddrMode=2u;
    out.lastTexAcc=out.lastTexHint=out.rejectReason=out.rejectDetail=out.rejectExtra=out.rejectDumpWords=0;
    out.dispatchReject.check=ComputeDispatchReject::None;
    auto cfail=[&](U32 reason,U32 detail=0u) -> bool {
        out.rejectReason=reason; out.rejectDetail=detail; return false;
    };
    const U32 walkerCount=out.totalWalkers;
    if (walkerCount>ComputePlan::MaxWalkers || walkerIndex>=walkerCount) return cfail(3u,(walkerCount<<16)|1u);
    const auto &wRec=out.parseWalkers[walkerIndex];
    const auto &inh=wRec.inherited;
    const auto *listReg=pool.list(s.segments), *cmdReg=pool.list(s.commands);
    const U32 cmdStart=wRec.cmdStart,cmdEnd=wRec.cmdEnd,groupCount=wRec.groupCount;
    if (!listReg || !cmdReg || !groupCount || groupCount>MaxResources ||
        U64(wRec.subOff)+24u+groupCount*88u>listReg->bytes ||
        cmdStart>cmdEnd || cmdEnd>cmdReg->bytes || cmdEnd-cmdStart<56u) return cfail(1u,0x20002u);
    const unsigned char *subHdr=listReg->cpu+wRec.subOff;
    const U32 end = cmdEnd - cmdStart;
    const unsigned char *cmd = cmdReg->cpu + cmdStart;
    const unsigned char *entries = subHdr + 24u;
    const U32 batchRef = readWord(cmd + 12u);
    if (readWord(cmd)!=0x40000u || readWord(cmd+4u)!=28u || !validResRef(entries,groupCount,batchRef))
        return cfail(2u,0x4000cu);
    const U32 iddOff = wRec.iddOff;
    const U32 walkerOff = wRec.walkerOff;
    const U32 prevWalkerDw = wRec.prevWalkerDwInSub;
    const U32 walkerDw = walkerOff / 4u;
    const U32 subWalkerIdx = wRec.walkerIdxInSub;
    const U32 subWalkerCount = wRec.walkersInSub;

    auto refID  = [&](U32 ref) -> U32 { return resRefID(entries, ref); };
    auto refAcc = [&](U32 ref) -> U32 { return resRefFlags(entries, ref); };

    U32 batchBytes = 0u;
    const U32 batchID0 = refID(batchRef);
    const unsigned char *batchRaw = pool.driverBytesOf(batchID0, batchBytes);
    if (!batchRaw || batchID0!=wRec.batchID || U64(wRec.batchStartDw)*4u+walkerOff+60u>batchBytes ||
        readWord(batchRaw+U64(wRec.batchStartDw)*4u+walkerOff)!=0x7105000du) return cfail(3u, 0x20000u);

    U32 subBatchEndDw = 0u;
    auto *texToks = out.parseTexToks;
    __builtin_memset(texToks, 0, sizeof(out.parseTexToks));
    U32 texTokCount = 0u;
    for (U32 pos = 28u; pos + 8u <= end; ) {
        const U32 tok = readWord(cmd + pos), sz = readWord(cmd + pos + 4u);
        if (sz<12u || sz>end-pos || (sz&3u)) return cfail(2u,sz);
        if (tok == 0x40004u && sz >= 56u) {
            const U32 tokBatchDw = readWord(cmd + pos + 8u);
            const U32 cnt = readWord(cmd + pos + 16u) & 0xFFFFu;
            const U32 stride = (cnt && 24u + cnt * 32u == sz) ? 32u : 24u;
            if (!cnt || (stride==24u && 32u+cnt*24u!=sz)) return cfail(2u,0x40005u);
            for (U32 k = 0u; k < cnt; ++k) {
                const U32 eOff = pos + 32u + k * stride;
                const U32 ref     = readWord(cmd + eOff);
                if (!validResRef(entries,groupCount,ref)) return cfail(2u,0x40006u);
                const U32 tokOff  = readWord(cmd + eOff + 4u);
                const U32 rawMeta = readWord(cmd + eOff + 12u);
                if (texTokCount < 32u) texToks[texTokCount++] = {tokBatchDw, ref, tokOff, rawMeta};
            }
        } else if (tok == 0x40001u && sz >= 28u && sz <= 512u && !(sz & 3u)) {
            subBatchEndDw = readWord(cmd + pos + 12u);
        }
        pos += sz;
    }
    if (wRec.batchStartDw && subBatchEndDw > wRec.batchStartDw &&
        (U64(wRec.batchStartDw) + subBatchEndDw) * 4u > batchBytes && U64(subBatchEndDw) * 4u <= batchBytes)
        subBatchEndDw -= wRec.batchStartDw;
    if ((U64(wRec.batchStartDw)+subBatchEndDw)*4u>batchBytes || U64(subBatchEndDw)*4u<walkerOff+60u)
        return cfail(3u,0x20000u);

    // Normalize absolute batch-buffer dword offsets in 0x40002 / 0x40004 tokens when batchStartDw > 0.
    bool absTokDw = false;
    if (wRec.batchStartDw && subBatchEndDw) {
        bool anyBeyondRel = false, allInAbsRange = true;
        for (U32 ti = 0u; ti < texTokCount; ++ti) {
            const U32 dw = texToks[ti].batchDw;
            if (!dw) continue;
            if (dw > subBatchEndDw) anyBeyondRel = true;
            if (dw < wRec.batchStartDw || dw > wRec.batchStartDw + subBatchEndDw) allInAbsRange = false;
        }
        absTokDw = (anyBeyondRel && allInAbsRange);
        if (absTokDw) {
            for (U32 ti = 0u; ti < texTokCount; ++ti)
                if (texToks[ti].batchDw >= wRec.batchStartDw) texToks[ti].batchDw -= wRec.batchStartDw;
        }
    }

    // Select the 0x40002 state-heap token active for this walker (latest with batchDw <= walkerDw,
    // falling back to the first 0x40002 in the sub-segment).
    U32 dynRef = ~0u, instRef = ~0u, surfRef = ~0u;
    U32 firstDynRef = ~0u, firstInstRef = ~0u, firstSurfRef = ~0u;
    bool havePriorState = false;
    U32 bestStateDw = 0u;
    for (U32 pos = 28u; pos + 8u <= end; ) {
        const U32 tok = readWord(cmd + pos), sz = readWord(cmd + pos + 4u);
        if (sz<12u || sz>end-pos || (sz&3u)) return cfail(2u,sz);
        if (tok == 0x40002u && sz == 36u) {
            U32 sDw = readWord(cmd + pos + 8u);
            if (absTokDw && sDw >= wRec.batchStartDw) sDw -= wRec.batchStartDw;
            const U32 dR = readWord(cmd + pos + 12u);
            const U32 sR = readWord(cmd + pos + 16u);
            const U32 iR = readWord(cmd + pos + 20u);
            if (!validResRef(entries,groupCount,dR) || !validResRef(entries,groupCount,sR) ||
                !validResRef(entries,groupCount,iR)) return cfail(3u,7u);
            if (firstDynRef == ~0u) { firstDynRef = dR; firstSurfRef = sR; firstInstRef = iR; }
            if (sDw <= walkerDw && (!havePriorState || sDw >= bestStateDw)) {
                dynRef = dR; surfRef = sR; instRef = iR;
                bestStateDw = sDw;
                havePriorState = true;
            }
        }
        pos += sz;
    }
    if (!havePriorState) { dynRef = firstDynRef; surfRef = firstSurfRef; instRef = firstInstRef; }

    auto resolveStateId = [&](U32 ref, U32 inheritedId) -> U32 {
        if (ref == ~0u) return inheritedId;
        const U32 id = refID(ref);
        if (id == batchID0 && inheritedId != 0u) return inheritedId;
        return id;
    };
    const U32 dynID0  = resolveStateId(dynRef,  inh.dynID);
    const U32 instID0 = resolveStateId(instRef, inh.instID);
    const U32 surfID0 = resolveStateId(surfRef, inh.surfID);

    U32 dynBytes = 0u, instBytes = 0u, surfBytes = 0u;
    const unsigned char *dynRaw  = dynID0  ? pool.driverBytesOf(dynID0,  dynBytes)  : nullptr;
    const unsigned char *instRaw = instID0 ? pool.driverBytesOf(instID0, instBytes) : nullptr;
    const unsigned char *surfRaw = surfID0 ? pool.driverBytesOf(surfID0, surfBytes) : nullptr;
    if (!dynRaw || !instRaw) return cfail(3u, 0x20000u);
    const unsigned char *batch = batchRaw + U64(wRec.batchStartDw) * 4u;

    // Track STATE_BASE_ADDRESS (0x6101....) page offsets inside shared ModeMixed state heaps
    // (critical when a 38..101-subsegment WindowServer CB pushes SSH past 64 KiB because
    // Gen11 INTERFACE_DESCRIPTOR_DATA DW4 Binding Table Pointer is 16-bit [15:5]).
    U32 surfBaseOff  = (surfID0 && surfID0 == inh.surfID) ? inh.surfBaseOff  : 0u;
    U32 dynBaseOff   = (dynID0  && dynID0  == inh.dynID)  ? inh.dynBaseOff   : 0u;
    U32 indirBaseOff = (dynID0  && dynID0  == inh.dynID)  ? inh.indirBaseOff : 0u;
    U32 instBaseOff  = (instID0 && instID0 == inh.instID) ? inh.instBaseOff  : 0u;
    scanComputeSbaOffsetsHelper(
        batch, walkerOff,
        surfID0 ? pool.vaOf(surfID0) : 0ull, surfBytes, surfBaseOff,
        dynID0  ? pool.vaOf(dynID0)  : 0ull, dynBytes,  dynBaseOff,
        indirBaseOff,
        instID0 ? pool.vaOf(instID0) : 0ull, instBytes, instBaseOff);

    const unsigned char *dyn   = dynRaw;
    U32 dynSpan                = dynBytes;
    if (dynBaseOff && dynBaseOff < dynBytes) { dyn += dynBaseOff; dynSpan -= dynBaseOff; }
    const unsigned char *indir = dynRaw;
    U32 indirSpan              = dynBytes;
    if (indirBaseOff && indirBaseOff < dynBytes) { indir += indirBaseOff; indirSpan -= indirBaseOff; }
    const unsigned char *inst  = instRaw;
    if (instBaseOff && instBaseOff < instBytes) { inst += instBaseOff; instBytes -= instBaseOff; }
    const unsigned char *surf  = surfRaw;
    if (surf && surfBaseOff && surfBaseOff < surfBytes) { surf += surfBaseOff; surfBytes -= surfBaseOff; }

    if (U64(iddOff) + 32 > dynSpan) return cfail(3u, (walkerCount << 16) | 2u);

    const U32 ksp = readWord(dyn + iddOff);
    const U32 sampDw3 = readWord(dyn + iddOff + 12);
    const U32 sampOff = sampDw3 & ~0x1Fu;
    const U32 sampCnt = (sampDw3 >> 2) & 7u;
    out.samplerAddrMode = 2u; // default CLAMP
    if ((sampOff || sampCnt) && U64(sampOff) + 16u <= dynSpan) {
        const U32 sm0 = readWord(dyn + sampOff + 0u);
        const U32 sm3 = readWord(dyn + sampOff + 12u);
        const U32 tcx = (sm3 >> 6) & 7u;
        out.samplerUnorm    = ((sm3 >> 10) & 1u) != 0u;
        out.samplerNearest  = (((sm0 >> 17) & 7u) == 0u);
        out.samplerAddrMode = (tcx == 0u || tcx == 1u || tcx == 2u || tcx == 4u) ? tcx : 2u;
        out.samplerBorder   = (out.samplerAddrMode == 4u);
    }
    const U32 btRaw = readWord(dyn + iddOff + 16);
    const U32 btOff = btRaw & 0xFFE0u; // Gen11 INTERFACE_DESCRIPTOR_DATA DW4[15:5] (bits 31:16 reserved)
    const U32 btCount = btRaw & 0x1Fu;
    const U32 curbeReadRegs = readWord(dyn + iddOff + 20) >> 16; // ConstantURBEntryReadLength (in GRFs)
    const U32 iddDw6 = readWord(dyn + iddOff + 24);
    const U32 slmSizeEnc = (iddDw6 >> 16) & 0x1Fu;
    const bool barrierEnable = ((iddDw6 >> 21) & 1u) != 0u;
    const U32 crossThreadRegs = readWord(dyn + iddOff + 28) & 0x1Fu;
    const U32 ilen = readWord(batch + walkerOff + 8);
    const U32 iaddr = readWord(batch + walkerOff + 12);
    const U32 w4 = readWord(batch + walkerOff + 16);
    const U32 simdMode = (w4 >> 30) & 3u; // 0=SIMD8, 1=SIMD16, 2=SIMD32
    const U32 wTw = (w4 & 0x3Fu) + 1u;
    const U32 wTh = ((w4 >> 8) & 0x3Fu) + 1u;
    const U32 wTd = ((w4 >> 16) & 0x3Fu) + 1u;
    const U32 iddThreads = iddDw6 & 0x3FFu;
    const U32 wThreads = wTw * wTh * wTd;
    // Apple's Gen11 driver writes (N-1)&0x3F in GPGPU_WALKER DW4[5:0] and full N (e.g. 112=0x70 for
    // CoreImage SIMD8 ci_asgDownH/ci_asgDownV!) in IDD DW6[9:0] NumberOfThreadsInGPGPUThreadGroup.
    const U32 tpg = (iddThreads > wThreads && iddThreads <= 128u) ? iddThreads : wThreads;
    const U32 gx = readWord(batch + walkerOff + 28);
    const U32 gy = readWord(batch + walkerOff + 40);
    const U32 gz = readWord(batch + walkerOff + 48);
    const U32 rawRightMask = readWord(batch + walkerOff + 52);
    const U32 rawBottomMask = readWord(batch + walkerOff + 56);
    using Reject=ComputeDispatchReject;
    // Check dimensions before multiplication and offset before subtraction.
    const auto check = simdMode>2u ? Reject::Simd : slmSizeEnc>7u ? Reject::Slm :
        (!gx || gx>4096u) ? Reject::GridX : (!gy || gy>2048u) ? Reject::GridY :
        (!gz || gz>ComputePlan::MaxGroupsZ) ? Reject::GridZ : U64(gx)*gy*gz>4194304ull ? Reject::GridVolume :
        (!out.standalone && gz>ComputePlan::MaxChainedGroupsZ) ? Reject::ChainedDepth :
        (!tpg || tpg>128u) ? Reject::Threads : iaddr>indirSpan ? Reject::IndirectOffset :
        ilen>indirSpan-iaddr ? Reject::IndirectExtent : ilen<32u ? Reject::IndirectMinimum : Reject::None;
    if (check!=Reject::None) {
        out.dispatchReject={check,walkerIndex,gx,gy,gz,tpg,ilen,iaddr,indirSpan,simdMode,slmSizeEnc,
                            readWord(batch+walkerOff)};
        out.rejectExtra=(U32(check)<<16)|walkerIndex;
        return cfail(4u, (slmSizeEnc << 24) | ((tpg & 0xFFu) << 16) | ((gz & 0xFFu) << 8) | simdMode);
    }
    const U32 simdFullMask = (simdMode == 2u) ? 0xFFFFFFFFu : ((simdMode == 1u) ? 0xFFFFu : 0xFFu);
    const U32 rightExecMask = rawRightMask ? (rawRightMask & simdFullMask) : 0u;
    const U32 bottomExecMask = rawBottomMask;

    // Extract Gen11 EU kernel binary from inst[ksp..] up through its EOT instruction
    // (advancing 8 bytes for compacted instructions, 16 bytes for uncompressed).
    if (ksp >= instBytes || (ksp & 15u)) return cfail(5u, 0x10000u | (ksp & 0xFFFFu));
    U32 klen = 0;
    bool foundEot = false;
    while (U64(ksp) + klen + 8u <= instBytes && klen < ComputePlan::MaxKernelBytes) {
        const U32 dw0 = readWord(inst + ksp + klen);
        if ((dw0 >> 29) & 1u) {
            klen += 8;
            continue;
        }
        if (U64(ksp) + klen + 16u > instBytes || klen>ComputePlan::MaxKernelBytes-16u) break;
        if (isGen11Eot(inst + ksp + klen)) {
            klen += 16;
            foundEot = true;
            break;
        }
        klen += 16;
    }
    if (!foundEot || klen < 32u || klen > ComputePlan::MaxKernelBytes) return cfail(5u, klen);
    __builtin_memcpy(out.kernel, inst + ksp, klen);
    out.kernelBytes = klen;

    // Cross-thread CURBE spans crossThreadRegs GRFs (fallback: 3 GRFs = r4..r6) at indir[iaddr].
    U32 cRegs = crossThreadRegs ? crossThreadRegs : (curbeReadRegs ? curbeReadRegs : 3u);
    if (cRegs > ComputePlan::MaxCurbeDwords / 8u) cRegs = ComputePlan::MaxCurbeDwords / 8u;
    if (cRegs * 32u > ilen) cRegs = ilen / 32u;
    if (!cRegs) return cfail(5u, 0x20000u | (ilen & 0xFFFFu));
    out.curbeDwords = cRegs * 8u;
    for (U32 i = 0; i < out.curbeDwords; ++i) out.curbe[i] = readWord(indir + iaddr + i * 4u);
    out.hasLocalPayload = false;
    __builtin_memset(out.localR1, 0, sizeof(out.localR1));
    __builtin_memset(out.localR2, 0, sizeof(out.localR2));
    // For single-thread threadgroups (tpg==1), capture Apple's exact per-thread local ID
    // GRFs right after the cross-thread CURBE (r1 at +cRegs*32, r2 at +(cRegs+1)*32 or +(cRegs+2)*32).
    if (tpg == 1u && (cRegs + 1u) * 32u <= ilen) {
        const U32 perOff = iaddr + cRegs * 32u;
        for (U32 i = 0; i < 8u; ++i) out.localR1[i] = readWord(indir + perOff + i * 4u);
        if ((cRegs + 3u) * 32u <= ilen) {
            // In 2D SIMD16 dispatches, Apple lays out per-thread payload as (r1, r_pad=0, r2)
            // when r1+32 is zero and r1+64 is non-zero; otherwise r2 is immediately at r1+32.
            bool midZero = true, farNZ = false;
            for (U32 i = 0; i < 8u; ++i) {
                if (readWord(indir + perOff + 32u + i * 4u)) midZero = false;
                if (readWord(indir + perOff + 64u + i * 4u)) farNZ = true;
            }
            const U32 r2Off = (midZero && farNZ) ? (perOff + 64u) : (perOff + 32u);
            for (U32 i = 0; i < 8u; ++i) out.localR2[i] = readWord(indir + r2Off + i * 4u);
        } else if ((cRegs + 2u) * 32u <= ilen) {
            for (U32 i = 0; i < 8u; ++i) out.localR2[i] = readWord(indir + perOff + 32u + i * 4u);
        }
        out.hasLocalPayload = true;
    }

    // Helper: add or look up a bound resource in our Stage 4 PPGTT Data Arena (ArenaDataVA+).
    auto mapBinding = [&](U32 resID, U32 baseOff, U32 copyLen, bool writable, bool isUniform,
                          bool isHeap, U32 &outOff) -> bool {
        for (U32 k = 0; k < out.bindingCount; ++k) {
            auto &b = out.bindings[k];
            if (b.resID == resID) {
                if (baseOff >= b.baseOffset && baseOff - b.baseOffset <= b.copyBytes &&
                    copyLen <= b.copyBytes - (baseOff - b.baseOffset)) {
                    if (writable && !b.isDriverUniform) b.writable = true;
                    outOff = b.arenaOffset + (baseOff - b.baseOffset);
                    return true;
                }
                // Disjoint uniform slices may share a large upload ring.
                // Writable aliases still require one coherent backing range.
                if (!isUniform || !b.isDriverUniform) return false;
            }
        }
        if (out.bindingCount >= ComputePlan::MaxBindings) return false;
        const U32 capped = isUniform ? (copyLen < ComputePlan::UniformCopyCap ? copyLen : ComputePlan::UniformCopyCap) : copyLen;
        const U32 aligned = (capped + 63u) & ~63u;
        if (!aligned || aligned > ComputePlan::ArenaDataBytes - out.arenaUsed) return false;
        outOff = out.arenaUsed;
        out.bindings[out.bindingCount++] = {resID, outOff, capped, writable, isUniform, baseOff, isHeap};
        out.arenaUsed += aligned;
        return true;
    };

    const U32 unifID0  = (groupCount > 1u && validResRef(entries, groupCount, 8u)) ? refID(8u) : 0u;
    // Rebase every 64-bit buffer VA in CURBE inside [ScratchVA + Page, ScratchVA + ClientVaBytes)
    // against slot[1] (setBytes uniform staging buffer), user buffers, and MTLHeap DriverStorage buffers!
    // Note: ScratchVA + 1 (0x100000001) can appear as adjacent (y=1, z=1) threadgroup dims!
    auto rebaseOneVa = [&](U64 va, U64 &outNewVa) -> bool {
        if (va < ScratchVA + Page || va >= ScratchVA + ClientVaBytes) {
            outNewVa = va;
            return true;
        }
        for (U32 g = 0; g < groupCount; ++g) {
            const U32 lanes = resGroupLaneCount(entries, g);
            for (U32 lane = 0; lane < lanes; ++lane) {
                const U32 ref = (g << 3) | lane;
                if (ref == batchRef || (dynRef != ~0u && ref == dynRef) ||
                    (instRef != ~0u && ref == instRef) || (surfRef != ~0u && ref == surfRef)) continue;
                const U32 rid = refID(ref);
                if (!rid || rid == batchID0 || rid == dynID0 || rid == instID0 || (surfID0 && rid == surfID0)) continue;
                const U64 baseVA = pool.vaOf(rid);
                bool isUniform = false;
                bool isHeap = false;
                U32 rlen = 0;
                if (ref==8u && pool.driverBytesOf(rid,rlen)) {
                    isUniform=true;
                } else {
                    rlen = pool.sizeOf(rid);
                    if (!rlen && rid != unifID0 && pool.driverBytesOf(rid, rlen) && rlen)
                        isHeap = true;
                    if (!rlen) continue;
                }
                if (!baseVA || va < baseVA || va >= baseVA + rlen) continue;
                const U64 delta = va - baseVA;
                U32 baseOff = 0u, mapLen = rlen;
                if (isUniform && rlen>ComputePlan::UniformCopyCap) {
                    // Stage from the referenced page, including when the ring
                    // has advanced beyond its initial 16 KiB.
                    baseOff=U32(delta)&~4095u;
                    mapLen=rlen-baseOff;
                    if (mapLen>ComputePlan::UniformCopyCap) mapLen=ComputePlan::UniformCopyCap;
                } else if (isHeap && rlen > 512u * 1024u) {
                    // Check if an existing window already covers delta; otherwise open a 4 KiB-aligned 512 KiB window.
                    bool foundExisting = false;
                    for (U32 k = 0; k < out.bindingCount; ++k) {
                        const auto &b = out.bindings[k];
                        if (b.resID == rid && delta >= b.baseOffset && delta < U64(b.baseOffset) + b.copyBytes) {
                            baseOff = b.baseOffset;
                            mapLen = b.copyBytes;
                            foundExisting = true;
                            break;
                        }
                    }
                    if (!foundExisting) {
                        baseOff = U32(delta & ~4095ull);
                        mapLen = rlen - baseOff;
                        if (mapLen > 512u * 1024u) mapLen = 512u * 1024u;
                    }
                }
                U32 arenaOff = 0;
                const bool writable = !isUniform && ((refAcc(ref) & 1u) != 0u);
                if (!mapBinding(rid, baseOff, mapLen, writable, isUniform, isHeap, arenaOff)) {
                    out.rejectExtra=0x20000000u | (out.bindingCount<<20) | ((mapLen+4095u)/4096u);
                    return false;
                }
                outNewVa = U64(ComputePlan::ArenaDataVA) + arenaOff + (delta - baseOff);
                return true;
            }
        }
        out.rejectExtra=0x10000000u | ((walkerIndex&1023u)<<16) | groupCount;
        return false; // unknown high VA in CURBE -> refuse cleanly!
    };
    for (U32 q = 0; q + 1 < out.curbeDwords; q += 2) {
        const U64 va = U64(out.curbe[q]) | (U64(out.curbe[q + 1]) << 32);
        U64 newVA = va;
        if (!rebaseOneVa(va, newVA)) return cfail(6u, q);
        out.curbe[q]     = U32(newVA & 0xffffffffu);
        out.curbe[q + 1] = U32(newVA >> 32);
    }

    // Resolve optional 0x40004 2D/1D texture bindings (e.g. CoreImage typed surface write BTI 4
    // and sampled CGImage 2D input texture BTI 5, standalone MSL texture(0) at BTI 0/1,
    // or declared wide-BTI kernels with btCount in 9..31 up to Stage 4 BTI 30).
    const U32 fullCrossRegs = crossThreadRegs ? crossThreadRegs : (curbeReadRegs ? curbeReadRegs : 3u);
    const bool hasPerThreadPayload = (tpg > 1u && crossThreadRegs > 0u && curbeReadRegs > 0u &&
                                      ilen > ((fullCrossRegs * 32u + 63u) & ~63u));
    bool useRawIndir = (simdMode > 0u) || (tpg > 1u && gy > 1u) || (gz > 1u) ||
                       hasPerThreadPayload || (wTh > 1u) || (wTd > 1u) || (tpg > 64u) ||
                       (slmSizeEnc > 0u) || barrierEnable || (rightExecMask != 0u && rightExecMask != simdFullMask) ||
                       (fullCrossRegs > ComputePlan::MaxCurbeDwords / 8u);
    if (texTokCount && surf && (btOff != 0u || btCount != 0u)) {
        // Scope 0x40004 texture binds to this walker: prefer tokens emitted in (prevWalkerDw .. walkerDw]
        // when multi-walker; otherwise inherit the latest 0x40004 group at or before walkerDw, and
        // always ignore tokens emitted after walkerDw once any prior token exists.
        bool hasWindow = false;
        U32 latestDw = 0u;
        bool hasPrior = false;
        for (U32 ti = 0u; ti < texTokCount; ++ti) {
            const U32 dw = texToks[ti].batchDw;
            if (dw <= walkerDw) {
                if (!hasPrior || dw > latestDw) { latestDw = dw; hasPrior = true; }
                if (subWalkerIdx == 0u || dw > prevWalkerDw) hasWindow = true;
            }
        }
        // Keep maxBti = 8u fail-closed whenever btCount == 0 (unspecified) or btCount <= 8;
        // only scan BTIs 8..btCount-1 (capped at 30u, matching IntelGtRcsFullMetal useWideBti)
        // when IDD DW4 explicitly declares btCount in 9..31!
        const U32 lowMaxBti  = (btCount && btCount < 8u) ? btCount : 8u;
        const U32 wideMaxBti = (btCount > 8u && btCount <= 31u) ? btCount : lowMaxBti;
        // A buffer-only dispatch may come either before or after a textured
        // dispatch. Only suppress the other dispatch's tokens if the entire
        // declared table consists of self references or NULL surface states.
        bool skipStalePriorTex = false;
        if (subWalkerCount > 1u && !hasWindow && btCount > 0u && btOff+btCount*4u<=surfBytes) {
            bool allNonTex = true;
            for (U32 b = 0u; b < btCount; ++b) {
                const U32 so = readWord(surf + btOff + b * 4u);
                if (so == btOff) continue;
                if ((so & 63u) == 0u && U64(so) + 64u <= surfBytes && (readWord(surf + so) >> 29) == 7u) continue;
                allNonTex = false;
                break;
            }
            if (allNonTex) skipStalePriorTex = true;
        }
        U32 usedBtiMask = 0u;
        auto matchSurf2d = [&](U32 bti, const ResourceMeta &tm, bool exactFmt, U32 &outFmt) -> bool {
            if (bti >= wideMaxBti || (usedBtiMask & (1u << bti)) || btOff + bti * 4u + 4u > surfBytes)
                return false;
            const U32 ssOff = readWord(surf + btOff + bti * 4u);
            if ((ssOff & 63u) || U64(ssOff) + 64u > surfBytes) return false;
            const U32 dw0 = readWord(surf + ssOff + 0u);
            const U32 dw2 = readWord(surf + ssOff + 8u);
            const U32 st = dw0 >> 29;
            if (dw0 == 0u || (st != 1u && !(st == 0u && tm.height == 1u))) return false;
            const U32 fmt = (dw0 >> 18) & 0x1FFu;
            const U32 w = (dw2 & 0x3FFFu) + 1u;
            const U32 h = (st == 0u) ? 1u : (((dw2 >> 16) & 0x3FFFu) + 1u);
            if (w != tm.width || h != tm.height) return false;
            if (exactFmt ? (fmt != tm.genFormat) : !isComputeTexFormatSupported(fmt, tm.bpp)) return false;
            outFmt = fmt;
            return true;
        };
        for (U32 ti = 0u; !skipStalePriorTex && ti < texTokCount; ++ti) {
            const U32 dw = texToks[ti].batchDw;
            if (hasPrior) {
                if (subWalkerCount > 1u) {
                    if (hasWindow) {
                        if (dw > walkerDw || (subWalkerIdx > 0u && dw <= prevWalkerDw)) continue;
                    } else if (dw != latestDw) {
                        continue;
                    }
                } else if (dw > walkerDw) {
                    continue;
                }
            }
            const U32 ref = texToks[ti].ref;
            const U32 tid = refID(ref);
            ResourceMeta tm = pool.metaOf(tid);
            // Real Apple 25G342 0x40004 eOff+12 encodes ssOff >> 5 in low16 (0x00->0x00, 0x02->0x40, 0x06->0xC0,
            // 0x08->0x100, 0x1e->0x3C0, 0x20->0x400), while legacy synthetic tests place ssOff >> 4 or direct BTI in high16.
            const U32 rawLo = texToks[ti].surfOff & 0xFFFFu;
            const U32 rawHi = texToks[ti].surfOff >> 16u;
            const U32 appleSsOff = ((rawLo & 1u) == 0u) ? (rawLo << 5u) : ~0u;
            const U32 rebasedAppleSsOff = (surfBaseOff && appleSsOff != ~0u && appleSsOff >= surfBaseOff)
                ? (appleSsOff - surfBaseOff) : ~0u;
            const U32 legacySsOff = rawHi << 4u;
            const U32 targetSsOff = (rawLo != 0u && appleSsOff != ~0u && appleSsOff + 64u <= surfBytes)
                ? appleSsOff
                : ((rebasedAppleSsOff != ~0u && rebasedAppleSsOff + 64u <= surfBytes)
                    ? rebasedAppleSsOff
                    : ((rawLo == 0u && rawHi != 0u) ? legacySsOff : appleSsOff));
            U32 baseOff = texToks[ti].baseOff;
            U32 diagD0 = 0u, diagW = tm.width, diagH = tm.height;
            bool isHeapBacking = false;
            U32 backingLen = tm.length;
            // Wave 41-43: Support BOTH buffer-backed 2D/1D textures ([MTLBuffer newTextureWithDescriptor:...])
            // AND MTLHeap-backed Linear/TileY textures ([MTLHeap newTextureWithDescriptor:...], allocated as
            // DriverStorage buffer with !tm.transferable, strictly excluding state heaps 0/8/dyn/inst/surf!).
            const bool isStateHeapId = (tid == batchID0 || tid == dynID0 || tid == instID0 || (surfID0 && tid == surfID0));
            const bool canDecodeFromSsh = tid && !tm.isIOSurface && !tm.width && !tm.height &&
                (tm.transferable ||
                 (!isStateHeapId && ref != batchRef && ref != 8u &&
                  (dynRef == ~0u || ref != dynRef) && (instRef == ~0u || ref != instRef) &&
                  (surfRef == ~0u || ref != surfRef)));
            if (canDecodeFromSsh && !tm.transferable) {
                U32 rawLen = 0u;
                if (pool.driverBytesOf(tid, rawLen) && rawLen > 0u) {
                    backingLen = rawLen;
                    isHeapBacking = true;
                }
            }
            auto tryDecodeBufTexAt = [&](U32 ssOff) -> bool {
                if ((ssOff & 63u) || U64(ssOff) + 64u > surfBytes) return false;
                const U32 dw0 = readWord(surf + ssOff + 0u);
                if (dw0 == 0u) return false;
                const U32 st = dw0 >> 29;
                const U32 tileMode = (dw0 >> 12) & 3u;
                const U32 ssFmt = (dw0 >> 18) & 0x1FFu;
                const U32 ssBpp = formatBpp(ssFmt);
                const U32 dw2 = readWord(surf + ssOff + 8u);
                const U32 dw3 = readWord(surf + ssOff + 12u);
                const U32 ssOffLo = readWord(surf + ssOff + 32u);
                const U32 ssOffHi = readWord(surf + ssOff + 36u);
                const U32 ssW = (dw2 & 0x3FFFu) + 1u;
                const U32 ssH = (st == 0u) ? 1u : (((dw2 >> 16) & 0x3FFFu) + 1u);
                const U32 ssPitch = (st == 0u) ? (ssW * ssBpp) : ((dw3 & 0x3FFFFu) + 1u);
                const U64 fullOff = U64(texToks[ti].baseOff) + U64(ssOffLo);
                const bool isTy = (tileMode == 3u && st == 1u);
                const U64 neededBytes = isTy
                    ? (U64((ssH + 31u) & ~31u) * ssPitch)
                    : (U64(ssH - 1u) * ssPitch + U64(ssW) * ssBpp);
                diagD0 = dw0; diagW = ssW; diagH = ssH;
                if ((st == 1u || st == 0u) && (tileMode == 0u || isTy) && ssOffHi == 0u && fullOff <= 0xFFFFFFFFull &&
                    ssW >= 1u && ssW <= 4096u && ssH >= 1u && ssH <= 4096u &&
                    isComputeTexFormatSupported(ssFmt, ssBpp) &&
                    (!isTy || (ssPitch & 127u) == 0u) &&
                    U64(ssW) * ssBpp <= ssPitch && ssPitch <= MaxTexturePitch &&
                    fullOff <= backingLen && neededBytes <= backingLen - fullOff) {
                    tm.width = ssW; tm.height = ssH; tm.pitch = ssPitch;
                    tm.bpp = ssBpp; tm.genFormat = ssFmt; tm.isTileY = isTy;
                    tm.length = backingLen;
                    tm.transferable = true;
                    baseOff = U32(fullOff);
                    return true;
                }
                return false;
            };
            if (canDecodeFromSsh && (tm.transferable || isHeapBacking)) {
                bool decoded = (appleSsOff != ~0u && tryDecodeBufTexAt(appleSsOff)) ||
                               (rebasedAppleSsOff != ~0u && rebasedAppleSsOff != appleSsOff && tryDecodeBufTexAt(rebasedAppleSsOff)) ||
                               (legacySsOff != appleSsOff && tryDecodeBufTexAt(legacySsOff));
                if (!decoded) {
                    for (U32 cand = 0u; cand < wideMaxBti; ++cand) {
                        if ((usedBtiMask & (1u << cand)) || btOff + cand * 4u + 4u > surfBytes) continue;
                        if (tryDecodeBufTexAt(readWord(surf + btOff + cand * 4u))) { decoded = true; break; }
                    }
                }
                if (!decoded && isHeapBacking) {
                    tm.transferable = false;
                    isHeapBacking = false;
                }
            }
            if (!tid || !tm.transferable ||
                !tm.width || !tm.height || tm.width > 4096u || tm.height > 4096u ||
                !isComputeTexFormatSupported(tm.genFormat, tm.bpp) ||
                U64(tm.width) * tm.bpp > tm.pitch) {
                if (!diagD0 && (targetSsOff & 63u) == 0u && targetSsOff + 64u <= surfBytes)
                    diagD0 = readWord(surf + targetSsOff);
                const U32 flags5 = ((tid ? 1u : 0u) << 4) | ((tm.transferable ? 1u : 0u) << 3) |
                                   ((tm.isIOSurface ? 1u : 0u) << 2) | ((tm.isTileY ? 1u : 0u) << 1) |
                                   ((tm.width ? 1u : 0u));
                out.rejectExtra = ((diagW & 0xFFFu) << 20) | ((diagH & 0xFFFu) << 8) | (texToks[ti].surfOff & 0xFFu);
                return cfail(7u, 0x80000000u | ((walkerIndex & 0x7u) << 28) | ((ti & 0xFu) << 24) |
                                 (flags5 << 19) | (((diagD0 >> 29) & 0x7u) << 16) |
                                 (((diagD0 >> 18) & 0x1FFu) << 7) | (tm.bpp & 0x7Fu));
            }
            if (tm.isTileY) {
                const U64 tyNeed = U64((tm.height + 31u) & ~31u) * tm.pitch;
                if ((tm.pitch & 127u) || baseOff > tm.length || tyNeed > tm.length - baseOff) return cfail(7u, 0x20001u);
            } else {
                const U64 linNeed = U64(tm.height - 1u) * tm.pitch + U64(tm.width) * tm.bpp;
                if (baseOff > tm.length || linNeed > tm.length - baseOff) return cfail(7u, 0x20002u);
            }
            U32 bti = 0u, effFmt = tm.genFormat;
            bool btiOk = false;
            // Step 1 (Wave 40+45+46, binary-verified from 0x40004 eOff+12):
            // Apple fills BTI[0..K-1] for A64 buffers with the chunk's base ssOff (0 on CB#1,
            // or a non-zero base like 0x40/0x800 on reused command queues) and places texture(0)
            // at BTI[K] — the LAST slot of the contiguous run of entries equal to targetSsOff.
            // Scan the first contiguous run matching candSsOff and pick the highest unused BTI!
            auto tryStep1Ss = [&](U32 candSsOff) -> bool {
                if ((candSsOff & 63u) != 0u || U64(candSsOff) + 64u > surfBytes) return false;
                const U32 dw0 = readWord(surf + candSsOff + 0u);
                if (dw0 == 0u) return false;
                const U32 st = dw0 >> 29;
                const U32 ssFmt = (dw0 >> 18) & 0x1FFu;
                if ((st != 1u && st != 0u) || !isComputeTexFormatSupported(ssFmt, tm.bpp)) return false;
                const U32 scanLim = wideMaxBti;
                bool foundRun = false;
                U32 runStart = 0u, runEnd = 0u;
                for (U32 c = 0u; c < scanLim; ++c) {
                    if (btOff + c * 4u + 4u > surfBytes) break;
                    const U32 ssOff = readWord(surf + btOff + c * 4u);
                    if (ssOff == candSsOff) {
                        if (!foundRun) { runStart = c; foundRun = true; }
                        runEnd = c;
                    } else if (foundRun) {
                        break;
                    }
                }
                if (!foundRun) return false;
                for (U32 step = 0u; step <= (runEnd - runStart); ++step) {
                    const U32 cand = runEnd - step;
                    if (usedBtiMask & (1u << cand)) continue;
                    bti = cand;
                    effFmt = ssFmt;
                    return true;
                }
                return false;
            };
            if (tryStep1Ss(targetSsOff) ||
                (appleSsOff != targetSsOff && tryStep1Ss(appleSsOff)) ||
                (rebasedAppleSsOff != targetSsOff && rebasedAppleSsOff != appleSsOff && tryStep1Ss(rebasedAppleSsOff)) ||
                (legacySsOff != targetSsOff && legacySsOff != appleSsOff && tryStep1Ss(legacySsOff))) {
                btiOk = true;
            }
            // Step 2: Direct BTI hint (CoreImage BTI 4/5 & synthetic tests; strictly < lowMaxBti <= 8u).
            if (!btiOk && rawHi >= 2u && rawHi < lowMaxBti &&
                !(usedBtiMask & (1u << rawHi)) &&
                btOff + rawHi * 4u + 4u <= surfBytes) {
                const U32 ssOff = readWord(surf + btOff + rawHi * 4u);
                if ((ssOff & 63u) == 0u && U64(ssOff) + 64u <= surfBytes) {
                    const U32 dw0 = readWord(surf + ssOff + 0u);
                    const U32 ssFmt = (dw0 >> 18) & 0x1FFu;
                    if (((dw0 >> 29) == 1u || (dw0 >> 29) == 0u) && isComputeTexFormatSupported(ssFmt, tm.bpp)) effFmt = ssFmt;
                    bti = rawHi;
                    btiOk = true;
                }
            }
            // Step 3: Fallback scan by 2D/1D surface state geometry (low BTIs 0..lowMaxBti-1 first,
            // then declared wide BTIs 8..btCount-1 when btCount in 9..31; exact fmt before same-bpp view).
            if (!btiOk) {
                for (U32 cand = 0u; cand < lowMaxBti; ++cand) {
                    if (matchSurf2d(cand, tm, true, effFmt)) { bti = cand; btiOk = true; break; }
                }
            }
            if (!btiOk) {
                for (U32 cand = 0u; cand < lowMaxBti; ++cand) {
                    if (matchSurf2d(cand, tm, false, effFmt)) { bti = cand; btiOk = true; break; }
                }
            }
            if (!btiOk && wideMaxBti > lowMaxBti) {
                for (U32 cand = lowMaxBti; cand < wideMaxBti; ++cand) {
                    if (matchSurf2d(cand, tm, true, effFmt)) { bti = cand; btiOk = true; break; }
                }
            }
            if (!btiOk && wideMaxBti > lowMaxBti) {
                for (U32 cand = lowMaxBti; cand < wideMaxBti; ++cand) {
                    if (matchSurf2d(cand, tm, false, effFmt)) { bti = cand; btiOk = true; break; }
                }
            }
            if (!btiOk) {
                U32 d0 = 0u;
                if ((targetSsOff & 63u) == 0u && targetSsOff + 64u <= surfBytes)
                    d0 = readWord(surf + targetSsOff);
                out.rejectExtra = ((btCount & 0x1Fu) << 27) | ((ti & 0x7u) << 24) |
                                  ((usedBtiMask & 0xFu) << 20) | ((texTokCount & 0xFu) << 16) |
                                  (btOff & 0xFFE0u) | ((surfBaseOff ? 1u : 0u) << 4) |
                                  ((subWalkerCount > 1u ? 1u : 0u) << 3) | (walkerIndex & 0x7u);
                U32 *rd = out.rejectDump;
                U32 rn = 0u;
                const U32 head[24] = {
                    walkerIndex, subWalkerIdx, subWalkerCount, prevWalkerDw, walkerDw,
                    ti, texTokCount, texToks[ti].batchDw, texToks[ti].ref, texToks[ti].baseOff, texToks[ti].surfOff,
                    tid, tm.width, tm.height, tm.pitch, tm.bpp, tm.genFormat, refAcc(ref),
                    btRaw, surfBytes, surfID0, inh.surfID, surfBaseOff, klen,
                };
                for (U32 i = 0u; i < 24u; ++i) rd[rn++] = head[i];
                // Binding table entries 0..7: SURFACE_STATE offset, then its DW0 / DW2 / DW8.
                for (U32 b = 0u; b < 8u; ++b) {
                    const bool haveBt = btOff + b * 4u + 4u <= surfBytes;
                    const U32 so = haveBt ? readWord(surf + btOff + b * 4u) : ~0u;
                    const bool haveSs = haveBt && (so & 63u) == 0u && so < surfBytes && surfBytes - so >= 64u;
                    rd[rn++] = so;
                    rd[rn++] = haveSs ? readWord(surf + so) : ~0u;
                    rd[rn++] = haveSs ? readWord(surf + so + 8u) : ~0u;
                    rd[rn++] = haveSs ? readWord(surf + so + 32u) : ~0u;
                }
                out.rejectDumpWords = rn;
                return cfail(7u, ((texToks[ti].surfOff & 0xFFu) << 20) | ((btCount & 0xFu) << 16) |
                                 (((d0 >> 29) & 0x7u) << 12) | ((d0 >> 18) & 0x1FFu));
            }
            if (bti < 2u) useRawIndir = true;
            usedBtiMask |= (1u << bti);
            const U32 acc = refAcc(texToks[ti].ref);
            const bool pureWrite = ((acc & 1u) != 0u) && ((acc & 0x20u) == 0u);
            const bool anyWrite  = ((acc & 1u) != 0u);
            if (ti == 0u) {
                out.lastTexAcc = acc;
                out.lastTexHint = ((texToks[ti].surfOff & 0xFFu) << 16) | ((bti & 0xFFu) << 8) | (pureWrite ? 1u : 0u);
            }
            if (pureWrite && !out.texOut.resID) {
                out.texOut = {tid, tm.width, tm.height, tm.pitch, tm.bpp, effFmt, bti, tm.isTileY, true, baseOff, isHeapBacking};
            } else if (!out.texIn.resID && (!out.texOut.resID || bti != out.texOut.bti)) {
                out.texIn = {tid, tm.width, tm.height, tm.pitch, tm.bpp, effFmt, bti, tm.isTileY, anyWrite, baseOff, isHeapBacking};
            } else if (!out.texIn2.resID && (!out.texOut.resID || bti != out.texOut.bti) && bti != out.texIn.bti) {
                out.texIn2 = {tid, tm.width, tm.height, tm.pitch, tm.bpp, effFmt, bti, tm.isTileY, anyWrite, baseOff, isHeapBacking};
            }
        }
        // If all bound textures carried 0x20 (e.g. multi-walker read+write reuse 0x27), promote the
        // last writable texture to texOut so writeback and texOut checks work cleanly.
        if (!out.texOut.resID) {
            if (out.texIn2.resID && out.texIn2.writable) {
                out.texOut = out.texIn2; out.texIn2 = {};
            } else if (out.texIn.resID && out.texIn.writable) {
                out.texOut = out.texIn; out.texIn = {};
            }
        } else {
            // When a dedicated pure-write texOut exists, keep sampled inputs at distinct BTIs read-only
            // (note: two MTLHeap sub-allocations share the same resID with distinct BTIs and baseOffsets!).
            if (out.texIn.resID && out.texIn.bti != out.texOut.bti) out.texIn.writable = false;
            if (out.texIn2.resID && out.texIn2.bti != out.texOut.bti) out.texIn2.writable = false;
        }
    }

    // Reject over-budget combinations in preflight, before any walker executes.
    const ComputeTexBinding *textures[]={&out.texOut,&out.texIn,&out.texIn2};
    bool tiled=true;
    for (const auto *t:textures) if (t->resID && (!t->isTileY || t->pitch>16384u)) tiled=false;
    U64 texBytes=0;
    for (const auto *t:textures) if (t->resID) {
        const U32 pitch=tiled ? t->pitch : ((t->width*t->bpp+63u)&~63u);
        const U32 rows=tiled ? ((t->height+31u)&~31u) : t->height;
        texBytes=((texBytes+4095u)&~4095ull)+U64(rows)*pitch;
        if (pitch>32768u || texBytes>ComputePlan::ArenaTextureBytes) {
            out.rejectExtra=((pitch/64u)<<16) | U32((texBytes+4095u)/4096u);
            return cfail(7u,0x20003u);
        }
    }
    out.iddCurbeReadRegs   = curbeReadRegs ? curbeReadRegs : cRegs;
    out.iddCrossThreadRegs = crossThreadRegs;
    out.useRawIndirect     = useRawIndir;
    if (out.useRawIndirect) {
        if (ilen < 32u || ilen > ComputePlan::MaxIndirectBytes || (ilen & 31u) != 0u ||
            out.iddCurbeReadRegs > 32u || out.iddCrossThreadRegs > 32u)
            return cfail(8u, ilen);
        __builtin_memcpy(out.indirectData, indir + iaddr, ilen);
        const U32 copyCurbeBytes = (out.curbeDwords * 4u <= ilen) ? (out.curbeDwords * 4u) : ilen;
        __builtin_memcpy(out.indirectData, out.curbe, copyCurbeBytes);
        // Rebase any wide cross-thread CURBE buffer VAs beyond 8 GRFs (dwords 64..fullCrossRegs*8) in-place!
        const U32 totalCrossDw = (fullCrossRegs * 8u <= ilen / 4u) ? (fullCrossRegs * 8u) : (ilen / 4u);
        for (U32 q = out.curbeDwords; q + 1u < totalCrossDw; q += 2u) {
            const U64 va = U64(readWord(out.indirectData + q * 4u)) |
                           (U64(readWord(out.indirectData + (q + 1u) * 4u)) << 32);
            U64 newVA = va;
            if (!rebaseOneVa(va, newVA)) return cfail(6u, q);
            const U32 lo = U32(newVA & 0xffffffffu), hi = U32(newVA >> 32);
            __builtin_memcpy(out.indirectData + q * 4u, &lo, 4u);
            __builtin_memcpy(out.indirectData + (q + 1u) * 4u, &hi, 4u);
        }
        out.indirectBytes = ilen;
    }
    if (!out.bindingCount && !out.texOut.resID) return cfail(9u, texTokCount);
    out.groupCountX = gx;
    out.groupCountY = gy;
    out.groupCountZ = gz;
    out.threadsPerGroup = tpg;
    out.slmSizeEnc = slmSizeEnc;
    out.barrierEnable = barrierEnable;
    out.rightExecMask = rightExecMask;
    out.bottomExecMask = bottomExecMask;
    out.simdWidth = 8u << simdMode;
    out.simd16 = (simdMode == 1u);
    out.simd32 = (simdMode == 2u);
    out.valid = true;
    return true;
}
} // namespace IntelGtConnection
