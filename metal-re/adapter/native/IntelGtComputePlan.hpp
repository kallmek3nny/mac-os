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

struct ComputePlan {
    enum : U32 {
        MaxKernelBytes   = 16 * 1024,
        MaxCurbeDwords   = 64,       // up to 8 GRFs (256B) of cross-thread CURBE (r4..r11)
        MaxIndirectBytes = 16 * 1024,// raw GPGPU_WALKER indirect buffer (cross-thread + per-thread GRFs)
        MaxBindings      = 16,
        ArenaDataVA      = 0x03400000u,
        ArenaDataBytes   = 2 * 1024 * 1024,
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
    U32  totalWalkers;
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
    };
    struct TexBindTok { U32 batchDw, ref, baseOff, surfOff; };
    WalkerRec  parseWalkers[32];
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
bool planCompute(const Submission &s, const Storage<Mapping> &pool, ComputePlan &out, U32 walkerIndex = 0u,
                 U32 subBegin = 0u, U32 subEnd = ~0u) {
    out.valid = false;
    out.kernelBytes = 0;
    out.curbeDwords = 0;
    out.iddCurbeReadRegs = 0;
    out.iddCrossThreadRegs = 0;
    out.indirectBytes = 0;
    out.useRawIndirect = false;
    out.bindingCount = 0;
    out.texOut = {};
    out.texIn = {};
    out.texIn2 = {};
    out.arenaUsed = 0;
    out.groupCountZ = 1u;
    out.slmSizeEnc = 0u;
    out.barrierEnable = false;
    out.rightExecMask = 0u;
    out.bottomExecMask = 0u;
    out.simdWidth = 8u;
    out.simd16 = false;
    out.simd32 = false;
    out.samplerUnorm = false;
    out.samplerNearest = false;
    out.samplerBorder = false;
    out.lastTexAcc = 0u;
    out.lastTexHint = 0u;
    out.rejectReason = 0u;
    out.rejectDetail = 0u;
    out.rejectExtra = 0u;
    out.totalWalkers = 0u;
    out.hasPreBlit = false;
    out.preBlit = {};
    out.hasPostBlit = false;
    out.postBlit = {};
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
    if (seq < 2 || readWord(header + 4) || !nSub || nSub > 128u ||
        (outerHi != 8u && outerHi != 0u) || totalSegBytes < 40u || totalSegBytes > segBytes)
        return cfail(1u, nSub);

    // Pass 1: Validate all sub-segments (1..16): 0x40000 compute encoders (active or empty 56B no-op)
    // plus optional leading/trailing 0x10000 sync/blit sub-segments, collecting up to 32 total walkers.
    auto *walkers = out.parseWalkers;
    __builtin_memset(walkers, 0, sizeof(out.parseWalkers));
    U32 walkerCount = 0u;
    U32 curSubOff = 16u;
    U32 prevBatchID = 0u, prevBatchCursorDw = 0u;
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
        if (sub < subBegin || sub >= subEnd) {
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
            bool sawEnd = false;
            for (U32 pos = 28u; pos + 8u <= cmdLen; ) {
                const U32 tok = readWord(cmd + pos), sz = readWord(cmd + pos + 4u);
                if (sz < 12u || pos + sz > cmdLen || (sz % 4)) return cfail(2u, sz);
                if (tok == 0x40002u && sz == 36u) {
                    dynRef  = readWord(cmd + pos + 12u);
                    surfRef = readWord(cmd + pos + 16u);
                    instRef = readWord(cmd + pos + 20u);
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
                } else if (tok == 0x40001u && sz >= 28u && sz <= 128u) {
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
            // valid no-op (e.g. mediaanalysisd R#3 totalRes=2/groupCount=2).
            if (dynRef == ~0u && instRef == ~0u) {
                curSubOff += subBytes;
                continue;
            }
            if (totalRes < 4u || cmdLen < 92u)
                return cfail(1u, (totalRes << 16) | (groupCount & 0xFFFFu));
            if (!validResRef(entries, groupCount, dynRef) || !validResRef(entries, groupCount, instRef) ||
                (surfRef != ~0u && !validResRef(entries, groupCount, surfRef)) || !batchEndDw)
                return cfail(3u, 1u | ((dynRef != ~0u) ? 2u : 0u) | ((instRef != ~0u) ? 4u : 0u));

            const U32 batchID = resRefID(entries, batchRef);
            U32 batchStartDw = 0u;
            if (batchBaseBytes) batchStartDw = batchBaseBytes / 4u;
            else if (batchID == prevBatchID) batchStartDw = prevBatchCursorDw;
            U32 batchBytes = 0u;
            const unsigned char *batchRaw = pool.driverBytesOf(batchID, batchBytes);
            if (!batchRaw || U64(batchStartDw + batchEndDw) * 4u > batchBytes)
                return cfail(3u, 0x10000u | (batchEndDw & 0xFFFFu));
            const unsigned char *batch = batchRaw + U64(batchStartDw) * 4u;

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
                        if (walkerCount < 32u) {
                            walkers[walkerCount] = {curSubOff, batchStartDw, curIddOff + iddIdx * 32u, off,
                                                    prevWalkerDwInSub, static_cast<unsigned short>(subWalkers), 0u};
                        }
                        prevWalkerDwInSub = off / 4u;
                        ++subWalkers;
                        ++walkerCount;
                    }
                }
            }
            if (!hasIdd || !subWalkers) return cfail(3u, (subWalkers << 16) | (hasIdd ? 1u : 0u));
            for (U32 wi = subFirstWalker; wi < walkerCount && wi < 32u; ++wi)
                walkers[wi].walkersInSub = static_cast<unsigned short>(subWalkers);
            prevBatchID = batchID;
            prevBatchCursorDw = batchStartDw + batchEndDw;
        } else if (firstTok == 0x10000u && (sawComputeSub || nSub > 1u)) {
            BlitPlan &dstBlit = sawComputeSub ? out.postBlit : out.preBlit;
            bool &hasBlitFlag = sawComputeSub ? out.hasPostBlit : out.hasPreBlit;
            if (cmdLen == 68u && readWord(cmd + 4u) == 28u &&
                readWord(cmd + 28u) == 0x10001u && readWord(cmd + 32u) == 40u &&
                readWord(cmd + 36u) == 0u) {
                // Empty synchronizeResource / trailing fence sub-segment (drawDw == 0).
            } else if (cmdLen >= 68u) {
                U32 bStep = 0u;
                if (!planBlitsSubSegment(entries, groupCount, totalRes, cmd, cmdLen,
                                         [&](U32 id) { return pool.metaOf(id); },
                                         [&](U32 id, U32 &len) { return pool.driverBytesOf(id, len); },
                                         [&](U32 id) { return pool.vaOf(id); },
                                         dstBlit, &bStep, hasBlitFlag)) {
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
    if (walkerCount > 32u || walkerIndex >= walkerCount)
        return cfail(3u, (walkerCount << 16) | 1u);

    // Pass 2: Decode the selected walkerIndex from its owning sub-segment.
    const ComputePlan::WalkerRec &wRec = walkers[walkerIndex];
    const unsigned char *subHdr = header + wRec.subOff;
    const U32 cmdStart = readWord(subHdr + 8u), cmdEnd = readWord(subHdr + 12u);
    const U32 groupCount = readWord(subHdr + 20u);
    const U32 end = cmdEnd - cmdStart;
    const unsigned char *cmd = cmdReg->cpu + cmdStart;
    const unsigned char *entries = subHdr + 24u;
    const U32 batchRef = readWord(cmd + 12u);

    U32 dynRef = ~0u, instRef = ~0u, surfRef = ~0u;
    auto *texToks = out.parseTexToks;
    __builtin_memset(texToks, 0, sizeof(out.parseTexToks));
    U32 texTokCount = 0u;
    for (U32 pos = 28u; pos + 8u <= end; ) {
        const U32 tok = readWord(cmd + pos), sz = readWord(cmd + pos + 4u);
        if (tok == 0x40002u && sz == 36u) {
            dynRef  = readWord(cmd + pos + 12u);
            surfRef = readWord(cmd + pos + 16u);
            instRef = readWord(cmd + pos + 20u);
        } else if (tok == 0x40004u && sz >= 56u) {
            const U32 tokBatchDw = readWord(cmd + pos + 8u);
            const U32 cnt = readWord(cmd + pos + 16u) & 0xFFFFu;
            const U32 stride = (cnt && 24u + cnt * 32u == sz) ? 32u : 24u;
            for (U32 k = 0u; k < cnt; ++k) {
                const U32 eOff = pos + 32u + k * stride;
                const U32 ref     = readWord(cmd + eOff);
                const U32 tokOff  = readWord(cmd + eOff + 4u);
                const U32 rawMeta = readWord(cmd + eOff + 12u);
                if (texTokCount < 32u) texToks[texTokCount++] = {tokBatchDw, ref, tokOff, rawMeta};
            }
        }
        pos += sz;
    }

    auto refID  = [&](U32 ref) -> U32 { return resRefID(entries, ref); };
    auto refAcc = [&](U32 ref) -> U32 { return resRefFlags(entries, ref); };

    U32 batchBytes = 0, dynBytes = 0, instBytes = 0, surfBytes = 0;
    const unsigned char *batchRaw = pool.driverBytesOf(refID(batchRef), batchBytes);
    const unsigned char *dyn      = pool.driverBytesOf(refID(dynRef), dynBytes);
    const unsigned char *inst     = pool.driverBytesOf(refID(instRef), instBytes);
    const unsigned char *surf     = (surfRef != ~0u) ? pool.driverBytesOf(refID(surfRef), surfBytes) : nullptr;
    if (!batchRaw || !dyn || !inst) return cfail(3u, 0x20000u);
    const unsigned char *batch = batchRaw + U64(wRec.batchStartDw) * 4u;

    const U32 iddOff = wRec.iddOff;
    const U32 walkerOff = wRec.walkerOff;
    const U32 prevWalkerDw = wRec.prevWalkerDwInSub;
    const U32 walkerDw = walkerOff / 4u;
    const U32 subWalkerIdx = wRec.walkerIdxInSub;
    const U32 subWalkerCount = wRec.walkersInSub;
    if (iddOff + 32 > dynBytes) return cfail(3u, (walkerCount << 16) | 2u);
    out.totalWalkers = walkerCount;

    const U32 ksp = readWord(dyn + iddOff);
    const U32 sampDw3 = readWord(dyn + iddOff + 12);
    const U32 sampOff = sampDw3 & ~0x1Fu;
    const U32 sampCnt = (sampDw3 >> 2) & 7u;
    out.samplerAddrMode = 2u; // default CLAMP
    if ((sampOff || sampCnt) && sampOff + 16u <= dynBytes) {
        const U32 sm0 = readWord(dyn + sampOff + 0u);
        const U32 sm3 = readWord(dyn + sampOff + 12u);
        const U32 tcx = (sm3 >> 6) & 7u;
        out.samplerUnorm    = ((sm3 >> 10) & 1u) != 0u;
        out.samplerNearest  = (((sm0 >> 17) & 7u) == 0u);
        out.samplerAddrMode = (tcx == 0u || tcx == 1u || tcx == 2u || tcx == 4u) ? tcx : 2u;
        out.samplerBorder   = (out.samplerAddrMode == 4u);
    }
    const U32 btRaw = readWord(dyn + iddOff + 16);
    const U32 btOff = btRaw & ~0x1Fu;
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
    if (simdMode > 2u || slmSizeEnc > 7u || !gx || gx > 4096u || !gy || gy > 2048u ||
        !gz || gz > 256u || U64(gx) * gy * gz > 4194304ull ||
        !tpg || tpg > 128u || iaddr + ilen > dynBytes || ilen < 32u)
        return cfail(4u, (slmSizeEnc << 24) | ((tpg & 0xFFu) << 16) | ((gz & 0xFFu) << 8) | simdMode);
    const U32 simdFullMask = (simdMode == 2u) ? 0xFFFFFFFFu : ((simdMode == 1u) ? 0xFFFFu : 0xFFu);
    const U32 rightExecMask = rawRightMask ? (rawRightMask & simdFullMask) : 0u;
    const U32 bottomExecMask = rawBottomMask;

    // Extract Gen11 EU kernel binary from inst[ksp..] up through its EOT instruction
    // (advancing 8 bytes for compacted instructions, 16 bytes for uncompressed).
    if (ksp >= instBytes || (ksp & 15u)) return cfail(5u, 0x10000u | (ksp & 0xFFFFu));
    U32 klen = 0;
    bool foundEot = false;
    while (ksp + klen + 8 <= instBytes && klen < ComputePlan::MaxKernelBytes) {
        const U32 dw0 = readWord(inst + ksp + klen);
        if ((dw0 >> 29) & 1u) {
            klen += 8;
            continue;
        }
        if (ksp + klen + 16 > instBytes) break;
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

    // Cross-thread CURBE spans crossThreadRegs GRFs (fallback: 3 GRFs = r4..r6) at dyn[iaddr].
    U32 cRegs = crossThreadRegs ? crossThreadRegs : (curbeReadRegs ? curbeReadRegs : 3u);
    if (cRegs > ComputePlan::MaxCurbeDwords / 8u) cRegs = ComputePlan::MaxCurbeDwords / 8u;
    if (cRegs * 32u > ilen) cRegs = ilen / 32u;
    if (!cRegs) return cfail(5u, 0x20000u | (ilen & 0xFFFFu));
    out.curbeDwords = cRegs * 8u;
    for (U32 i = 0; i < out.curbeDwords; ++i) out.curbe[i] = readWord(dyn + iaddr + i * 4u);
    out.hasLocalPayload = false;
    __builtin_memset(out.localR1, 0, sizeof(out.localR1));
    __builtin_memset(out.localR2, 0, sizeof(out.localR2));
    // For single-thread threadgroups (tpg==1), capture Apple's exact per-thread local ID
    // GRFs right after the cross-thread CURBE (r1 at +cRegs*32, r2 at +(cRegs+1)*32 or +(cRegs+2)*32).
    if (tpg == 1u && (cRegs + 1u) * 32u <= ilen) {
        const U32 perOff = iaddr + cRegs * 32u;
        for (U32 i = 0; i < 8u; ++i) out.localR1[i] = readWord(dyn + perOff + i * 4u);
        if ((cRegs + 3u) * 32u <= ilen) {
            // In 2D SIMD16 dispatches, Apple lays out per-thread payload as (r1, r_pad=0, r2)
            // when r1+32 is zero and r1+64 is non-zero; otherwise r2 is immediately at r1+32.
            bool midZero = true, farNZ = false;
            for (U32 i = 0; i < 8u; ++i) {
                if (readWord(dyn + perOff + 32u + i * 4u)) midZero = false;
                if (readWord(dyn + perOff + 64u + i * 4u)) farNZ = true;
            }
            const U32 r2Off = (midZero && farNZ) ? (perOff + 64u) : (perOff + 32u);
            for (U32 i = 0; i < 8u; ++i) out.localR2[i] = readWord(dyn + r2Off + i * 4u);
        } else if ((cRegs + 2u) * 32u <= ilen) {
            for (U32 i = 0; i < 8u; ++i) out.localR2[i] = readWord(dyn + perOff + 32u + i * 4u);
        }
        out.hasLocalPayload = true;
    }

    // Helper: add or look up a bound resource in our Stage 4 PPGTT Data Arena (0x03400000+).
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
                return false;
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

    const U32 batchID0 = refID(batchRef), dynID0 = refID(dynRef), instID0 = refID(instRef);
    const U32 surfID0  = (surfRef != ~0u) ? refID(surfRef) : 0u;
    const U32 unifID0  = (groupCount > 1u && validResRef(entries, groupCount, 8u)) ? refID(8u) : 0u;
    // Rebase every 64-bit buffer VA in CURBE inside [ScratchVA + Page, ScratchVA + PoolBytes)
    // against slot[1] (setBytes uniform staging buffer), user buffers, and MTLHeap DriverStorage buffers!
    // Note: ScratchVA + 1 (0x100000001) can appear as adjacent (y=1, z=1) threadgroup dims!
    auto rebaseOneVa = [&](U64 va, U64 &outNewVa) -> bool {
        if (va < ScratchVA + Page || va >= ScratchVA + PoolBytes) {
            outNewVa = va;
            return true;
        }
        for (U32 g = 0; g < groupCount; ++g) {
            const U32 lanes = resGroupLaneCount(entries, g);
            for (U32 lane = 0; lane < lanes; ++lane) {
                const U32 ref = (g << 3) | lane;
                if (ref == batchRef || ref == dynRef || ref == instRef || (surfRef != ~0u && ref == surfRef)) continue;
                const U32 rid = refID(ref);
                if (!rid || rid == batchID0 || rid == dynID0 || rid == instID0 || (surfID0 && rid == surfID0)) continue;
                const U64 baseVA = pool.vaOf(rid);
                const bool isUniform = (ref == 8u);
                bool isHeap = false;
                U32 rlen = 0;
                if (isUniform) {
                    if (!pool.driverBytesOf(rid, rlen)) continue;
                } else {
                    rlen = pool.sizeOf(rid);
                    if (!rlen && rid != unifID0 && pool.driverBytesOf(rid, rlen) && rlen)
                        isHeap = true;
                    if (!rlen) continue;
                }
                if (!baseVA || va < baseVA || va >= baseVA + rlen) continue;
                const U64 delta = va - baseVA;
                if (isUniform && delta >= ComputePlan::UniformCopyCap) return false;
                U32 baseOff = 0u, mapLen = rlen;
                if (isHeap && rlen > 512u * 1024u) {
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
                if (!mapBinding(rid, baseOff, mapLen, writable, isUniform, isHeap, arenaOff)) return false;
                outNewVa = U64(ComputePlan::ArenaDataVA) + arenaOff + (delta - baseOff);
                return true;
            }
        }
        return false; // unknown high VA in CURBE -> refuse cleanly!
    };
    for (U32 q = 0; q + 1 < out.curbeDwords; q += 2) {
        const U64 va = U64(out.curbe[q]) | (U64(out.curbe[q + 1]) << 32);
        U64 newVA = va;
        if (!rebaseOneVa(va, newVA)) return cfail(6u, q);
        out.curbe[q]     = U32(newVA & 0xffffffffu);
        out.curbe[q + 1] = U32(newVA >> 32);
    }

    // Resolve optional 0x40004 2D texture bindings (e.g. CoreImage typed surface write BTI 4
    // and sampled CGImage 2D input texture BTI 5, or standalone MSL texture(0) at BTI 0/1
    // when useRawIndirect uses A64 stateless pointers for buffers rather than BTI 0/1!).
    const U32 fullCrossRegs = crossThreadRegs ? crossThreadRegs : (curbeReadRegs ? curbeReadRegs : 3u);
    const bool hasPerThreadPayload = (tpg > 1u && crossThreadRegs > 0u && curbeReadRegs > 0u &&
                                      ilen > ((fullCrossRegs * 32u + 63u) & ~63u));
    bool useRawIndir = (simdMode > 0u) || (tpg > 1u && gy > 1u) || (gz > 1u) ||
                       hasPerThreadPayload || (wTh > 1u) || (wTd > 1u) || (tpg > 64u) ||
                       (slmSizeEnc > 0u) || barrierEnable || (rightExecMask != 0u && rightExecMask != simdFullMask) ||
                       (fullCrossRegs > ComputePlan::MaxCurbeDwords / 8u);
    if (texTokCount && surf && (btOff != 0u || btCount != 0u)) {
        // Scope 0x40004 texture binds to this walker: prefer tokens emitted in (prevWalkerDw .. walkerDw]
        // when multi-walker; otherwise inherit the latest 0x40004 group at or before walkerDw.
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
        U32 usedBtiMask = 0u;
        auto matchSurf2d = [&](U32 bti, const ResourceMeta &tm, bool exactFmt, U32 &outFmt) -> bool {
            const U32 maxBti = (btCount && btCount < 8u) ? btCount : 8u;
            if (bti >= maxBti || (usedBtiMask & (1u << bti)) || btOff + bti * 4u + 4u > surfBytes)
                return false;
            const U32 ssOff = readWord(surf + btOff + bti * 4u);
            if ((ssOff & 63u) || ssOff + 64u > surfBytes) return false;
            const U32 dw0 = readWord(surf + ssOff + 0u);
            const U32 dw2 = readWord(surf + ssOff + 8u);
            if ((dw0 >> 29) != 1u) return false; // must be SURFTYPE_2D
            const U32 fmt = (dw0 >> 18) & 0x1FFu;
            const U32 w = (dw2 & 0x3FFFu) + 1u;
            const U32 h = ((dw2 >> 16) & 0x3FFFu) + 1u;
            if (w != tm.width || h != tm.height) return false;
            if (exactFmt ? (fmt != tm.genFormat) : !isComputeTexFormatSupported(fmt, tm.bpp)) return false;
            outFmt = fmt;
            return true;
        };
        for (U32 ti = 0u; ti < texTokCount; ++ti) {
            const U32 dw = texToks[ti].batchDw;
            if (subWalkerCount > 1u && hasPrior) {
                if (hasWindow) {
                    if (dw > walkerDw || (subWalkerIdx > 0u && dw <= prevWalkerDw)) continue;
                } else if (dw != latestDw) {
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
            const U32 legacySsOff = rawHi << 4u;
            const U32 targetSsOff = (rawLo != 0u && appleSsOff != ~0u && appleSsOff + 64u <= surfBytes)
                ? appleSsOff
                : ((rawLo == 0u && rawHi != 0u) ? legacySsOff : appleSsOff);
            const U32 maxBti = (btCount && btCount < 8u) ? btCount : 8u;
            U32 baseOff = texToks[ti].baseOff;
            U32 diagD0 = 0u, diagW = tm.width, diagH = tm.height;
            bool isHeapBacking = false;
            U32 backingLen = tm.length;
            // Wave 41-43: Support BOTH buffer-backed 2D/1D textures ([MTLBuffer newTextureWithDescriptor:...])
            // AND MTLHeap-backed Linear/TileY textures ([MTLHeap newTextureWithDescriptor:...], allocated as
            // DriverStorage buffer with !tm.transferable, strictly excluding state heaps 0/8/dyn/inst/surf!).
            const bool canDecodeFromSsh = tid && !tm.isIOSurface && !tm.width && !tm.height &&
                (tm.transferable ||
                 (ref != batchRef && ref != 8u && ref != dynRef && ref != instRef && (surfRef == ~0u || ref != surfRef)));
            if (canDecodeFromSsh && !tm.transferable) {
                U32 rawLen = 0u;
                if (pool.driverBytesOf(tid, rawLen) && rawLen > 0u) {
                    backingLen = rawLen;
                    isHeapBacking = true;
                }
            }
            auto tryDecodeBufTexAt = [&](U32 ssOff) -> bool {
                if ((ssOff & 63u) || ssOff + 64u > surfBytes) return false;
                const U32 dw0 = readWord(surf + ssOff + 0u);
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
                    ssW >= 1u && ssW <= 1920u && ssH >= 1u && ssH <= 1088u &&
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
                               (legacySsOff != appleSsOff && tryDecodeBufTexAt(legacySsOff));
                if (!decoded) {
                    for (U32 cand = 0u; cand < maxBti; ++cand) {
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
                !tm.width || !tm.height || tm.width > 1920u || tm.height > 1088u ||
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
            // Step 1 (Wave 40+45+46, binary-verified from 0x40004 eOff+12 >> 16):
            // high16 encodes ssOff >> 4 (0 -> 0x00, 4 -> 0x40, 8 -> 0x80, 0x80 -> 0x800).
            // Apple fills BTI[0..K-1] for A64 buffers with the chunk's base ssOff (0 on CB#1,
            // or a non-zero base like 0x40/0x800 on reused command queues) and places texture(0)
            // at BTI[K] — the LAST slot of the contiguous run of entries equal to targetSsOff.
            // Scan the first contiguous run matching targetSsOff and pick the highest unused BTI!
            auto tryStep1Ss = [&](U32 candSsOff) -> bool {
                if (candSsOff == ~0u || (candSsOff & 63u) != 0u || candSsOff + 64u > surfBytes) return false;
                const U32 dw0 = readWord(surf + candSsOff + 0u);
                const U32 st = dw0 >> 29;
                const U32 ssFmt = (dw0 >> 18) & 0x1FFu;
                if ((st != 1u && st != 0u) || !isComputeTexFormatSupported(ssFmt, tm.bpp)) return false;
                const U32 scanLim = (candSsOff == 0u) ? maxBti : (btCount ? maxBti : 8u);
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
                (legacySsOff != targetSsOff && legacySsOff != appleSsOff && tryStep1Ss(legacySsOff))) {
                btiOk = true;
            }
            // Step 2: Direct BTI hint (CoreImage BTI 4/5 & synthetic tests).
            if (!btiOk && rawHi >= 2u && rawHi < maxBti &&
                !(usedBtiMask & (1u << rawHi)) &&
                btOff + rawHi * 4u + 4u <= surfBytes) {
                const U32 ssOff = readWord(surf + btOff + rawHi * 4u);
                if ((ssOff & 63u) == 0u && ssOff + 64u <= surfBytes) {
                    const U32 dw0 = readWord(surf + ssOff + 0u);
                    const U32 ssFmt = (dw0 >> 18) & 0x1FFu;
                    if (((dw0 >> 29) == 1u || (dw0 >> 29) == 0u) && isComputeTexFormatSupported(ssFmt, tm.bpp)) effFmt = ssFmt;
                    bti = rawHi;
                    btiOk = true;
                }
            }
            // Step 3: Fallback scan by 2D surface state geometry (exact fmt first, then compatible same-bpp view).
            if (!btiOk) {
                for (U32 cand = 0u; cand < maxBti; ++cand) {
                    if (matchSurf2d(cand, tm, true, effFmt)) { bti = cand; btiOk = true; break; }
                }
            }
            if (!btiOk) {
                for (U32 cand = 0u; cand < maxBti; ++cand) {
                    if (matchSurf2d(cand, tm, false, effFmt)) { bti = cand; btiOk = true; break; }
                }
            }
            if (!btiOk) {
                U32 d0 = 0u;
                if ((targetSsOff & 63u) == 0u && targetSsOff + 64u <= surfBytes)
                    d0 = readWord(surf + targetSsOff);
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

    out.iddCurbeReadRegs   = curbeReadRegs ? curbeReadRegs : cRegs;
    out.iddCrossThreadRegs = crossThreadRegs;
    out.useRawIndirect     = useRawIndir;
    if (out.useRawIndirect) {
        if (ilen < 32u || ilen > ComputePlan::MaxIndirectBytes || (ilen & 31u) != 0u ||
            out.iddCurbeReadRegs > 32u || out.iddCrossThreadRegs > 32u)
            return cfail(8u, ilen);
        __builtin_memcpy(out.indirectData, dyn + iaddr, ilen);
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
