// SPDX-License-Identifier: MIT
// Translate Apple Intel Gen11 (Ice Lake) EU compute ISA into Tiger Lake Gen12
// (12p1) EU ISA via Intel's libiga_s64 (IGA_GEN11 disassembler -> rewriter ->
// IGA_GEN12p1 assembler with IGA_ENCODER_OPT_AUTO_DEPENDENCIES).
#pragma once
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>
#include "IntelGtComputePlan.hpp"
#include "IntelGtRenderPlan.hpp"

#ifdef IGGT_HAS_IGA
#include "iga.h"
#endif

namespace IntelGtConnection {

inline std::string trimWs(const std::string &s) {
    size_t a = 0;
    while (a < s.size() && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    size_t b = s.size();
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}

inline size_t splitTokensReuse(const char *data, size_t a, size_t b, std::vector<std::string> &buf) {
    size_t count = 0u;
    size_t i = a;
    while (i < b) {
        while (i < b && std::isspace(static_cast<unsigned char>(data[i]))) ++i;
        if (i >= b) break;
        size_t j = i;
        while (j < b && !std::isspace(static_cast<unsigned char>(data[j]))) ++j;
        if (count < buf.size()) buf[count].assign(data + i, j - i);
        else buf.emplace_back(data + i, j - i);
        ++count;
        i = j;
    }
    return count;
}

inline void splitTokensInto(const char *data, size_t a, size_t b, std::vector<std::string> &out) {
    out.resize(splitTokensReuse(data, a, b, out));
}

inline std::vector<std::string> splitTokens(const std::string &s) {
    std::vector<std::string> out;
    splitTokensInto(s.data(), 0u, s.size(), out);
    return out;
}

inline bool nextLineRange(const std::string &src, size_t &pos, size_t &lineStart, size_t &lineEnd) {
    const size_t n = src.size();
    if (pos >= n) return false;
    lineStart = pos;
    const size_t nl = src.find('\n', pos);
    if (nl == std::string::npos) {
        lineEnd = n;
        pos = n;
    } else {
        lineEnd = nl;
        pos = nl + 1u;
    }
    if (lineEnd > lineStart && src[lineEnd - 1u] == '\r') --lineEnd;
    return true;
}

inline size_t findCommentStart(const char *data, size_t a, size_t b) {
    for (size_t i = a; i + 1u < b; ++i) {
        if (data[i] == '/' && data[i + 1u] == '/') return i;
    }
    return b;
}

inline bool rangeContains(const char *data, size_t a, size_t b, const char *needle, size_t nlen) {
    if (nlen == 0u) return true;
    if (b - a < nlen) return false;
    const size_t limit = b - nlen;
    const char first = needle[0];
    for (size_t i = a; i <= limit; ++i) {
        if (data[i] == first && std::memcmp(data + i, needle, nlen) == 0) return true;
    }
    return false;
}

inline bool isCondModToken(const std::string &tok) {
    if (tok.size() < 4u || tok.front() != '(') return false;
    if (tok.find(")f") != std::string::npos) return true;
    return tok == "(lt)" || tok == "(le)" || tok == "(gt)" || tok == "(ge)" ||
           tok == "(eq)" || tok == "(ne)" || tok == "(ze)" || tok == "(nz)";
}

inline bool hasQTypeSuffix(const std::string &s) {
    const size_t n = s.size();
    return (n >= 2u && s[n - 2u] == ':' && s[n - 1u] == 'q') ||
           (n >= 3u && s[n - 3u] == ':' && s[n - 2u] == 'u' && s[n - 1u] == 'q');
}

inline std::string stripSrcUnaryMods(const std::string &tok) {
    std::string s = tok;
    if (!s.empty() && s[0] == '-') s.erase(0, 1);
    if (s.rfind("(abs)", 0) == 0) s.erase(0, 5);
    return s;
}

// Parse "rN.S<...>:T" into (regNum, subNum, region, type).
struct GenReg {
    int reg = -1;
    int sub = 0;
    std::string region;
    std::string type;
};

inline bool parseGenReg(const std::string &tok, GenReg &out) {
    out = {};
    if (tok.size() < 2 || tok[0] != 'r' || !std::isdigit(static_cast<unsigned char>(tok[1]))) return false;
    size_t i = 1;
    int r = 0;
    while (i < tok.size() && std::isdigit(static_cast<unsigned char>(tok[i]))) {
        r = r * 10 + (tok[i++] - '0');
    }
    out.reg = r;
    if (i < tok.size() && tok[i] == '.') {
        ++i;
        int sub = 0;
        while (i < tok.size() && std::isdigit(static_cast<unsigned char>(tok[i]))) {
            sub = sub * 10 + (tok[i++] - '0');
        }
        out.sub = sub;
    }
    size_t colon = tok.find(':', i);
    if (colon != std::string::npos) {
        out.region = tok.substr(i, colon - i);
        out.type = tok.substr(colon + 1);
    } else {
        out.region = tok.substr(i);
    }
    return true;
}

inline std::string stripType(const std::string &tok) {
    size_t c = tok.find(':');
    return c == std::string::npos ? tok : tok.substr(0, c);
}

inline const char *gen11SfidName(U32 sfid) {
    switch (sfid & 0xFu) {
        case 0x0u: return "null";
        case 0x2u: return "smpl";
        case 0x3u: return "gtwy";
        case 0x4u: return "dc2";
        case 0x5u: return "rc";
        case 0x6u: return "urb";
        case 0x7u: return "ts";
        case 0x8u: return "vme";
        case 0x9u: return "dcro";
        case 0xAu: return "dc0";
        case 0xBu: return "pi";
        case 0xCu: return "dc1";
        case 0xDu: return "cre";
        default:   return nullptr;
    }
}

// Scan disassembled Gen11 ISA to record every referenced GRF (including 8-GRF spans on send* lines
// and 2/4-GRF spans on SIMD16/SIMD32/64-bit/pln instructions) so lowering scratches
// (A64 addresses, math.fdiv/pow, mach, :q/:uq) never clobber live shader registers.
inline void scanUsedGrfs(const std::string &gen11Asm, bool usedReg[128]) {
    for (U32 i = 0; i < 128u; ++i) usedReg[i] = false;
    for (U32 i = 0; i < 16u; ++i) usedReg[i] = true;
    for (U32 i = 124u; i < 128u; ++i) usedReg[i] = true;
    const char *data = gen11Asm.data();
    size_t pos = 0u, ls = 0u, le = 0u;
    while (nextLineRange(gen11Asm, pos, ls, le)) {
        const size_t end = findCommentStart(data, ls, le);
        if (end <= ls) continue;
        bool isSendLine = false, has32 = false, has16 = false, hasQ = false, hasPln = false;
        for (size_t i = ls; i + 1u < end; ++i) {
            const char c = data[i];
            if (c == 's' && i + 4u <= end && data[i + 1u] == 'e' && data[i + 2u] == 'n' && data[i + 3u] == 'd') {
                isSendLine = true;
                break;
            } else if (c == '(' && i + 4u <= end && data[i + 3u] == '|') {
                if (data[i + 1u] == '3' && data[i + 2u] == '2') has32 = true;
                else if (data[i + 1u] == '1' && data[i + 2u] == '6') has16 = true;
            } else if (c == ':') {
                if (data[i + 1u] == 'q') hasQ = true;
                else if (i + 2u < end && data[i + 1u] == 'u' && data[i + 2u] == 'q') hasQ = true;
            } else if (c == 'p' && i + 3u <= end && data[i + 1u] == 'l' && data[i + 2u] == 'n') {
                hasPln = true;
            }
        }
        U32 span = 1u;
        if (isSendLine) span = 8u;
        else if (has32 || (has16 && (hasQ || hasPln))) span = 4u;
        else if (has16 || hasQ || hasPln) span = 2u;
        for (size_t i = ls; i + 1u < end; ++i) {
            if (data[i] == 'r' &&
                std::isdigit(static_cast<unsigned char>(data[i + 1u])) &&
                (i == ls || (!std::isalnum(static_cast<unsigned char>(data[i - 1u])) &&
                             data[i - 1u] != '_'))) {
                U32 reg = 0u;
                size_t j = i + 1u;
                while (j < end && std::isdigit(static_cast<unsigned char>(data[j]))) {
                    reg = reg * 10u + static_cast<U32>(data[j] - '0');
                    ++j;
                }
                if (reg < 128u) {
                    for (U32 k = 0u; k < span && reg + k < 128u; ++k) usedReg[reg + k] = true;
                }
                i = j - 1u;
            }
        }
    }
}

inline U32 pickFreeGrfPair(const bool usedReg[128], U32 pref) {
    if (pref < 123u && !usedReg[pref] && !usedReg[pref + 1u]) return pref;
    for (U32 r = 122u; r >= 20u; --r) {
        if (!usedReg[r] && !usedReg[r + 1u]) return r;
    }
    return 0u;
}

inline U32 pickFreeGrf(const bool usedReg[128], U32 pref, U32 avoidLo, U32 avoidHi) {
    if (pref < 124u && (pref < avoidLo || pref > avoidHi) && !usedReg[pref]) return pref;
    for (U32 r = 123u; r >= 20u; --r) {
        if ((r < avoidLo || r > avoidHi) && !usedReg[r]) return r;
    }
    return 0u;
}

inline U32 pickFreeGrfExcluding(const bool usedReg[128], U32 pref,
                                U32 avoidLo, U32 avoidHi,
                                U32 excl1 = 0u, U32 excl2 = 0u) {
    auto ok = [&](U32 r) -> bool {
        if (r < 20u || r >= 124u || usedReg[r]) return false;
        if (avoidLo && r >= avoidLo && r <= avoidHi) return false;
        if (excl1 && r == excl1) return false;
        if (excl2 && r == excl2) return false;
        return true;
    };
    if (ok(pref)) return pref;
    for (U32 r = 123u; r >= 20u; --r) {
        if (ok(r)) return r;
    }
    return 0u;
}

inline U32 pickFreeGrfBlock(const bool usedReg[128], U32 count, U32 pref,
                            U32 avoidLo = 0u, U32 avoidHi = 0u) {
    if (!count || count > 4u) return 0u;
    auto okAt = [&](U32 base) -> bool {
        if (base < 20u || base + count > 124u) return false;
        if (count >= 2u && (base & 1u) != 0u) return false;
        for (U32 k = 0u; k < count; ++k) {
            const U32 r = base + k;
            if (usedReg[r]) return false;
            if (avoidLo && r >= avoidLo && r <= avoidHi) return false;
        }
        return true;
    };
    if (okAt(pref)) return pref;
    for (U32 r = 124u - count; r >= 20u; --r) {
        if (okAt(r)) return r;
    }
    return 0u;
}

inline U32 mathScratchGrfCount(const std::string &execSize, bool isHf) {
    if (execSize.rfind("(32|", 0) == 0) return isHf ? 2u : 4u;
    if (execSize.rfind("(16|", 0) == 0) return isHf ? 1u : 2u;
    return 1u;
}

// When register pressure leaves no contiguous free GRF block for math.fdiv / math.pow
// (e.g. Apple CoreImage/QuartzCore SIMD32 sRGB gamma compute shaders using 120+ GRFs),
// safely reuse the destination GRF block in-place if it starts at subreg 0 with unit stride
// and does not overlap the remaining source operand (which is read in the final step).
inline bool canReuseDstAsMathScratch(const std::string &dstOp, const std::string &otherSrcOp,
                                     U32 grfCount, U32 &outReg) {
    outReg = 0u;
    if (!grfCount || grfCount > 4u) return false;
    std::string dTok = dstOp;
    if (dTok.rfind("(sat)", 0) == 0) dTok = dTok.substr(5);
    GenReg d;
    if (!parseGenReg(dTok, d) || d.sub != 0 || d.region != "<1>" ||
        d.reg < 1 || U32(d.reg) + grfCount > 128u)
        return false;
    std::string sTok = otherSrcOp;
    if (!sTok.empty() && sTok[0] == '-') sTok = sTok.substr(1);
    if (sTok.rfind("(abs)", 0) == 0) sTok = sTok.substr(5);
    GenReg s;
    if (parseGenReg(sTok, s)) {
        const bool isScalar = (s.region.find("<0;") != std::string::npos || s.region == "<0>");
        const U32 sGrfs = isScalar ? 1u : grfCount;
        const U32 dLo = U32(d.reg), dHi = dLo + grfCount;
        const U32 sLo = U32(s.reg), sHi = sLo + sGrfs;
        if (sLo < dHi && dLo < sHi) return false;
    }
    outReg = U32(d.reg);
    return true;
}

inline bool canReuseDstAsMathScratch2(const std::string &dstOp, const std::string &srcA,
                                      const std::string &srcB, U32 grfCount, U32 &outReg) {
    U32 rA = 0u, rB = 0u;
    if (!canReuseDstAsMathScratch(dstOp, srcA, grfCount, rA) ||
        !canReuseDstAsMathScratch(dstOp, srcB, grfCount, rB) || rA != rB)
        return false;
    outReg = rA;
    return true;
}

inline const char *execStrideForMath(const std::string &execSize) {
    if (execSize.rfind("(1|", 0) == 0) return "0;1,0";
    if (execSize.rfind("(2|", 0) == 0) return "2;2,1";
    if (execSize.rfind("(4|", 0) == 0) return "4;4,1";
    return "8;8,1";
}

inline const char *execStrideForTernary(const std::string &execSize) {
    if (execSize.rfind("(1|", 0) == 0) return "0;0";
    if (execSize.rfind("(2|", 0) == 0) return "1;1";
    if (execSize.rfind("(4|", 0) == 0) return "4;1";
    return "8;1";
}

inline std::string negateOperand(const std::string &tok) {
    if (!tok.empty() && tok[0] == '-') return tok.substr(1);
    return "-" + tok;
}

inline bool ternaryToBinaryOperand(const std::string &tok, const std::string &execSize, std::string &out) {
    const size_t lt = tok.find('<');
    const size_t gt = (lt != std::string::npos) ? tok.find('>', lt) : std::string::npos;
    if (lt == std::string::npos || gt == std::string::npos) return false;
    const std::string reg = tok.substr(lt + 1, gt - lt - 1);
    const char *binReg = (reg == "0" || reg == "0;0") ? "0;1,0" : execStrideForMath(execSize);
    out = tok.substr(0, lt + 1) + binReg + tok.substr(gt);
    return true;
}

inline bool normalizeTernarySrc01(const std::string &tok, const std::string &execSize, std::string &out) {
    const size_t lt = tok.find('<');
    const size_t gt = (lt != std::string::npos) ? tok.find('>', lt) : std::string::npos;
    if (lt == std::string::npos || gt == std::string::npos) return false;
    const std::string reg = tok.substr(lt + 1, gt - lt - 1);
    std::string norm = reg;
    if (reg == "0") norm = "0;0";
    else if (reg == "1") norm = execStrideForTernary(execSize);
    else if (reg == "2;1") norm = "1;1";
    out = tok.substr(0, lt + 1) + norm + tok.substr(gt);
    return true;
}

inline bool normalizeTernarySrc2(const std::string &tok, std::string &out) {
    const size_t lt = tok.find('<');
    const size_t gt = (lt != std::string::npos) ? tok.find('>', lt) : std::string::npos;
    if (lt == std::string::npos || gt == std::string::npos) return false;
    const size_t sc = tok.find(';', lt);
    if (sc != std::string::npos && sc < gt)
        out = tok.substr(0, lt + 1) + tok.substr(sc + 1);
    else
        out = tok;
    return true;
}

// Convert Gen11 math-macro operand (e.g. "r12.mme0:f", "-r14.nomme:f") to normal Gen12 GRF operand.
inline bool stripMathMacroOperand(const std::string &tok, const char *region, std::string &out, std::string &ty) {
    size_t dot = tok.find(".mme");
    if (dot == std::string::npos) dot = tok.find(".nomme");
    if (dot == std::string::npos) return false;
    const size_t colon = tok.find(':', dot);
    if (colon == std::string::npos) return false;
    ty = tok.substr(colon + 1);
    if (ty != "f" && ty != "hf") return false;
    const std::string base = tok.substr(0, dot);
    if (base.find('<') != std::string::npos) {
        out = base + ":" + ty;
    } else if (base.find('.') != std::string::npos) {
        out = base + "<" + region + ">:" + ty;
    } else {
        out = base + ".0<" + region + ">:" + ty;
    }
    return true;
}

inline bool extractEoFlagReg(const std::string &flagMod, std::string &outFlag) {
    const size_t p = flagMod.find("(eo)");
    if (p == std::string::npos) return false;
    std::string rest = trimWs(flagMod.substr(p + 4));
    if (rest.size() < 4 || rest[0] != 'f' || rest[2] != '.') return false;
    outFlag = rest.substr(0, 4);
    return true;
}

inline bool parseImmInt(const std::string &tok, long long &outVal) {
    const size_t colon = tok.find(':');
    if (colon == std::string::npos || colon == 0) return false;
    const std::string ty = tok.substr(colon + 1);
    if (ty != "w" && ty != "uw" && ty != "d" && ty != "ud" && ty != "q" && ty != "uq") return false;
    const std::string num = tok.substr(0, colon);
    char *endp = nullptr;
    long long v = std::strtoll(num.c_str(), &endp, 0);
    if (!endp || *endp != '\0') return false;
    outVal = v;
    return true;
}

inline bool parseImmU64(const std::string &tok, U64 &outBits) {
    const size_t colon = tok.find(':');
    if (colon == std::string::npos || colon == 0) return false;
    const std::string ty = tok.substr(colon + 1);
    if (ty != "w" && ty != "uw" && ty != "d" && ty != "ud" && ty != "q" && ty != "uq") return false;
    const std::string num = tok.substr(0, colon);
    char *endp = nullptr;
    if (!num.empty() && num[0] == '-') {
        long long sv = std::strtoll(num.c_str(), &endp, 0);
        if (!endp || *endp != '\0') return false;
        outBits = static_cast<U64>(sv);
        return true;
    }
    unsigned long long uv = std::strtoull(num.c_str(), &endp, 0);
    if (!endp || *endp != '\0') return false;
    outBits = static_cast<U64>(uv);
    return true;
}

inline bool parseExecSize(const std::string &execSize, U32 &outW, U32 &outM) {
    if (execSize.size() < 6 || execSize.front() != '(' || execSize.back() != ')') return false;
    const size_t bar = execSize.find("|M");
    if (bar == std::string::npos || bar + 2 >= execSize.size() - 1) return false;
    char *e1 = nullptr, *e2 = nullptr;
    const unsigned long w = std::strtoul(execSize.c_str() + 1, &e1, 10);
    const unsigned long m = std::strtoul(execSize.c_str() + bar + 2, &e2, 10);
    if (e1 != execSize.c_str() + bar || e2 != execSize.c_str() + execSize.size() - 1) return false;
    if (w != 1u && w != 2u && w != 4u && w != 8u && w != 16u && w != 32u) return false;
    if (m > 28u || (m & 3u) != 0u) return false;
    outW = static_cast<U32>(w);
    outM = static_cast<U32>(m);
    return true;
}

// Lower 64-bit :q/:uq pointer & arithmetic helpers shared across Compute & Render:
//   - cmp (1|4|8|16) (eq|ne|ze|nz)fX.Y null:q/:uq rS0:q/:uq (0 | rS1:q/:uq)
//   - mov (1|2|4|8|16) rD:q/:uq rS:d/:ud/:w/:uw (exact sign-extend via asr 31 or zero-extend)
//   - mov (1|2|4|8|16) rD:q/:uq rS:q/:uq (proper <8;4,2>:ud 4-lane chunking, zero vector corruption)
//   - sel (1|4|8|16) rD:q/:uq rS0:q/:uq rS1:q/:uq (64-bit lo+hi conditional select)
//   - shl / shr (1|4|8|16) rD:q/:uq rS0:q/:uq imm (0..16 / 0..31)
//   - and / or / xor (1|4|8|16) rD:q/:uq rS0:q/:uq (rS1:q/:uq | imm)
//   - add (1|2|4|8|16) rD:q/:uq rS0:q/:uq (rS1:q/:uq | rS1:d/:ud/:w/:uw | imm)
inline bool lowerSharedQOp(const std::string &prefix, const std::string &op,
                           const std::string &execSize, const std::string &flagMod,
                           const std::vector<std::string> &ops, const bool usedReg[128],
                           U32 prefScratch, U32 avoidLo, U32 avoidHi,
                           bool preserveHi, bool &hasAccMul, std::string &out,
                           bool coerceNarrowUnsigned = true) {
    (void)hasAccMul;
    U32 w = 0u, mOff = 0u;
    if (!parseExecSize(execSize, w, mOff)) return false;
    if (w != 1u && w != 2u && w != 4u && w != 8u && w != 16u) return false;
    if ((w == 1u || w == 2u) && mOff != 0u) return false;
    if (w == 16u && mOff != 0u && mOff != 16u) return false;
    if (w == 8u && (mOff & 7u) != 0u) return false;
    char lineBuf[1024];
    const bool isScalar = (w == 1u);
    const U32 nChunks = (w >= 4u) ? (w / 4u) : 1u;

    auto qIsVec = [](const GenReg &r, const std::string &tok) -> bool {
        return r.sub == 0 && (tok.find("<4;4,1>") != std::string::npos ||
                              tok.find("<2;2,1>") != std::string::npos ||
                              tok.find("<8;8,1>") != std::string::npos ||
                              tok.find("<1;1,0>") != std::string::npos);
    };
    auto qIsBc = [](const GenReg &r, const std::string &tok) -> bool {
        return tok.find("<0;1,0>") != std::string::npos && r.sub >= 0 && r.sub < 4;
    };
    auto qChunkOp = [](const GenReg &r, bool vec, bool hi, U32 c, const char *ty) -> std::string {
        if (vec) return "r" + std::to_string(r.reg + static_cast<int>(c)) + (hi ? ".1<8;4,2>:" : ".0<8;4,2>:") + ty;
        return "r" + std::to_string(r.reg) + "." + std::to_string(r.sub * 2 + (hi ? 1 : 0)) + "<0;1,0>:" + ty;
    };
    auto narrowChunkOp = [](int baseReg, int sub, const std::string &ty, bool bc, U32 c) -> std::string {
        if (bc) return "r" + std::to_string(baseReg) + "." + std::to_string(sub) + "<0;1,0>:" + ty;
        const bool isWord = (ty == "w" || ty == "uw");
        const U32 elemsPerReg = isWord ? 16u : 8u;
        const U32 elemIdx = static_cast<U32>(sub) + c * 4u;
        const U32 rOff = elemIdx / elemsPerReg;
        const U32 sOff = elemIdx % elemsPerReg;
        return "r" + std::to_string(baseReg + static_cast<int>(rOff)) + "." + std::to_string(sOff) + "<4;4,1>:" + ty;
    };

    GenReg d, s0, s1;
    // 0. 64-bit equality/zero AND ordered compare:
    //    cmp (eq|ne|ze|nz|lt|le|gt|ge)fX.Y null[<1>]:q/:uq rS0:q/:uq (rS1:q/:uq | imm64)
    const bool dstIsNullQ = (!ops.empty() && (ops[0] == "null:q" || ops[0] == "null:uq" ||
                                              ops[0] == "null<1>:q" || ops[0] == "null<1>:uq"));
    if (op == "cmp" && ops.size() == 3 && !flagMod.empty() && dstIsNullQ &&
        parseGenReg(ops[1], s0) && (s0.type == "q" || s0.type == "uq")) {
        const size_t rp = flagMod.find(')');
        if (rp == std::string::npos || rp < 2u) return false;
        const std::string cmpOp = flagMod.substr(1, rp - 1);
        const std::string fReg = trimWs(flagMod.substr(rp + 1));
        const bool isEqOp = (cmpOp == "eq" || cmpOp == "ne" || cmpOp == "ze" || cmpOp == "nz");
        const bool isOrdOp = (cmpOp == "lt" || cmpOp == "le" || cmpOp == "gt" || cmpOp == "ge");
        if (!isEqOp && !isOrdOp) return false;
        if (fReg.size() < 4 || fReg[0] != 'f' || fReg[2] != '.') return false;
        if (w == 2u) return false;
        U64 immBits = 0ull;
        const bool cmpReg = parseGenReg(ops[2], s1) && (s1.type == "q" || s1.type == "uq");
        const bool cmpImm = (!cmpReg && parseImmU64(ops[2], immBits));
        if (!cmpReg && !cmpImm) return false;
        const bool cmpZero = (cmpImm && immBits == 0ull);
        const U32 loImm = static_cast<U32>(immBits & 0xFFFFFFFFull);
        const U32 hiImm = static_cast<U32>(immBits >> 32);
        const bool isSigned = (s0.type == "q" || ops[0] == "null:q" || ops[0] == "null<1>:q");
        const char *hiTy = isSigned ? "d" : "ud";
        auto fmtImmHi = [&]() -> std::string {
            char b[32];
            if (isSigned) std::snprintf(b, sizeof(b), "%d:d", static_cast<int>(hiImm));
            else std::snprintf(b, sizeof(b), "0x%x:ud", hiImm);
            return b;
        };
        auto fmtImmLo = [&]() -> std::string {
            char b[32];
            std::snprintf(b, sizeof(b), "0x%x:ud", loImm);
            return b;
        };

        if (isOrdOp) {
            if (!prefix.empty() && prefix != "(W) ") return false;
            const std::string predF = (prefix == "(W) ") ? ("(W&" + fReg + ") ") : ("(" + fReg + ") ");
            const U32 hiLessVal = (cmpOp == "lt" || cmpOp == "le") ? 1u : 0u;
            const U32 hiGreaterVal = 1u - hiLessVal;
            if (isScalar) {
                if (s0.sub < 0 || s0.sub >= 4 || (cmpReg && (s1.sub < 0 || s1.sub >= 4))) return false;
                const std::string aLo = "r" + std::to_string(s0.reg) + "." + std::to_string(s0.sub * 2) + "<0;1,0>:ud";
                const std::string bLo = cmpReg
                    ? ("r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub * 2) + "<0;1,0>:ud")
                    : fmtImmLo();
                if (!preserveHi) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%scmp (1|M0) %snull:ud %s %s\n",
                                  prefix.c_str(), flagMod.c_str(), aLo.c_str(), bLo.c_str());
                    out += lineBuf;
                    return true;
                }
                const U32 sc = pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi);
                if (!sc) return false;
                const std::string aHi = "r" + std::to_string(s0.reg) + "." + std::to_string(s0.sub * 2 + 1) + "<0;1,0>:" + hiTy;
                const std::string bHi = cmpReg
                    ? ("r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub * 2 + 1) + "<0;1,0>:" + hiTy)
                    : fmtImmHi();
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (1|M0) r%u.0<1>:ud 0:ud\n"
                              "%scmp (1|M0) (%s)%s null:ud %s %s\n"
                              "%smov (1|M0) r%u.0<1>:ud 1:ud\n"
                              "%scmp (1|M0) (lt)%s null:%s %s %s\n"
                              "%smov (1|M0) r%u.0<1>:ud %u:ud\n"
                              "%scmp (1|M0) (gt)%s null:%s %s %s\n"
                              "%smov (1|M0) r%u.0<1>:ud %u:ud\n"
                              "%scmp (1|M0) (ne)%s null:ud r%u.0<0;1,0>:ud 0:ud\n",
                              prefix.c_str(), sc,
                              prefix.c_str(), cmpOp.c_str(), fReg.c_str(), aLo.c_str(), bLo.c_str(),
                              predF.c_str(), sc,
                              prefix.c_str(), fReg.c_str(), hiTy, aHi.c_str(), bHi.c_str(),
                              predF.c_str(), sc, hiLessVal,
                              prefix.c_str(), fReg.c_str(), hiTy, aHi.c_str(), bHi.c_str(),
                              predF.c_str(), sc, hiGreaterVal,
                              prefix.c_str(), fReg.c_str(), sc);
                out += lineBuf;
                return true;
            }
            const bool s0Vec = qIsVec(s0, ops[1]), s0Bc = qIsBc(s0, ops[1]);
            const bool s1Vec = cmpReg && qIsVec(s1, ops[2]), s1Bc = cmpReg && qIsBc(s1, ops[2]);
            if ((!s0Vec && !s0Bc) || (cmpReg && !s1Vec && !s1Bc)) return false;
            const U32 sc = preserveHi ? pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi) : 0u;
            if (preserveHi && !sc) return false;
            for (U32 c = 0u; c < nChunks; ++c) {
                const U32 cm = mOff + c * 4u;
                const std::string aLo = qChunkOp(s0, s0Vec, false, c, "ud");
                const std::string bLo = cmpReg ? qChunkOp(s1, s1Vec, false, c, "ud") : fmtImmLo();
                if (!preserveHi) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%scmp (4|M%u) %snull:ud %s %s\n",
                                  prefix.c_str(), cm, flagMod.c_str(), aLo.c_str(), bLo.c_str());
                } else {
                    const std::string aHi = qChunkOp(s0, s0Vec, true, c, hiTy);
                    const std::string bHi = cmpReg ? qChunkOp(s1, s1Vec, true, c, hiTy) : fmtImmHi();
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%smov (4|M%u) r%u.0<1>:ud 0:ud\n"
                                  "%scmp (4|M%u) (%s)%s null:ud %s %s\n"
                                  "%smov (4|M%u) r%u.0<1>:ud 1:ud\n"
                                  "%scmp (4|M%u) (lt)%s null:%s %s %s\n"
                                  "%smov (4|M%u) r%u.0<1>:ud %u:ud\n"
                                  "%scmp (4|M%u) (gt)%s null:%s %s %s\n"
                                  "%smov (4|M%u) r%u.0<1>:ud %u:ud\n"
                                  "%scmp (4|M%u) (ne)%s null:ud r%u.0<4;4,1>:ud 0:ud\n",
                                  prefix.c_str(), cm, sc,
                                  prefix.c_str(), cm, cmpOp.c_str(), fReg.c_str(), aLo.c_str(), bLo.c_str(),
                                  predF.c_str(), cm, sc,
                                  prefix.c_str(), cm, fReg.c_str(), hiTy, aHi.c_str(), bHi.c_str(),
                                  predF.c_str(), cm, sc, hiLessVal,
                                  prefix.c_str(), cm, fReg.c_str(), hiTy, aHi.c_str(), bHi.c_str(),
                                  predF.c_str(), cm, sc, hiGreaterVal,
                                  prefix.c_str(), cm, fReg.c_str(), sc);
                }
                out += lineBuf;
            }
            return true;
        }

        if (isScalar) {
            if (s0.sub < 0 || s0.sub >= 4 || (cmpReg && (s1.sub < 0 || s1.sub >= 4))) return false;
            if (!preserveHi) {
                if (cmpZero) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%scmp (1|M0) %snull:ud r%d.%d<0;1,0>:ud 0:ud\n",
                                  prefix.c_str(), flagMod.c_str(), s0.reg, s0.sub * 2);
                } else {
                    const std::string bLo = cmpReg
                        ? ("r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub * 2) + "<0;1,0>:ud")
                        : fmtImmLo();
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%scmp (1|M0) %snull:ud r%d.%d<0;1,0>:ud %s\n",
                                  prefix.c_str(), flagMod.c_str(), s0.reg, s0.sub * 2, bLo.c_str());
                }
                out += lineBuf;
                return true;
            }
            const U32 sc = pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi);
            if (!sc) return false;
            if (cmpZero) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%sor (1|M0) r%u.0<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                              "%scmp (1|M0) %snull:ud r%u.0<0;1,0>:ud 0:ud\n",
                              prefix.c_str(), sc, s0.reg, s0.sub * 2, s0.reg, s0.sub * 2 + 1,
                              prefix.c_str(), flagMod.c_str(), sc);
            } else {
                const std::string bLo = cmpReg
                    ? ("r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub * 2) + "<0;1,0>:ud")
                    : fmtImmLo();
                char bHiBuf[32];
                std::snprintf(bHiBuf, sizeof(bHiBuf), "0x%x:ud", hiImm);
                const std::string bHi = cmpReg
                    ? ("r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub * 2 + 1) + "<0;1,0>:ud")
                    : std::string(bHiBuf);
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%sxor (1|M0) r%u.0<1>:ud r%d.%d<0;1,0>:ud %s\n"
                              "%sxor (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud %s\n"
                              "%sor (1|M0) r%u.0<1>:ud r%u.0<0;1,0>:ud r%u.1<0;1,0>:ud\n"
                              "%scmp (1|M0) %snull:ud r%u.0<0;1,0>:ud 0:ud\n",
                              prefix.c_str(), sc, s0.reg, s0.sub * 2, bLo.c_str(),
                              prefix.c_str(), sc, s0.reg, s0.sub * 2 + 1, bHi.c_str(),
                              prefix.c_str(), sc, sc, sc,
                              prefix.c_str(), flagMod.c_str(), sc);
            }
            out += lineBuf;
            return true;
        }
        const bool s0Vec = qIsVec(s0, ops[1]), s0Bc = qIsBc(s0, ops[1]);
        const bool s1Vec = cmpReg && qIsVec(s1, ops[2]), s1Bc = cmpReg && qIsBc(s1, ops[2]);
        if ((!s0Vec && !s0Bc) || (cmpReg && !s1Vec && !s1Bc)) return false;
        const U32 needSc = preserveHi ? (cmpZero ? 1u : 2u) : 0u;
        const U32 sc = needSc ? pickFreeGrfBlock(usedReg, needSc, prefScratch, avoidLo, avoidHi) : 0u;
        if (needSc && !sc) return false;
        char bHiImmBuf[32];
        std::snprintf(bHiImmBuf, sizeof(bHiImmBuf), "0x%x:ud", hiImm);
        for (U32 c = 0u; c < nChunks; ++c) {
            const U32 cm = mOff + c * 4u;
            const std::string aLo = qChunkOp(s0, s0Vec, false, c, "ud");
            if (!preserveHi) {
                if (cmpZero) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%scmp (4|M%u) %snull:ud %s 0:ud\n",
                                  prefix.c_str(), cm, flagMod.c_str(), aLo.c_str());
                } else {
                    const std::string bLo = cmpReg ? qChunkOp(s1, s1Vec, false, c, "ud") : fmtImmLo();
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%scmp (4|M%u) %snull:ud %s %s\n",
                                  prefix.c_str(), cm, flagMod.c_str(), aLo.c_str(), bLo.c_str());
                }
            } else if (cmpZero) {
                const std::string aHi = qChunkOp(s0, s0Vec, true, c, "ud");
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%sor (4|M%u) r%u.0<1>:ud %s %s\n"
                              "%scmp (4|M%u) %snull:ud r%u.0<4;4,1>:ud 0:ud\n",
                              prefix.c_str(), cm, sc, aLo.c_str(), aHi.c_str(),
                              prefix.c_str(), cm, flagMod.c_str(), sc);
            } else {
                const std::string aHi = qChunkOp(s0, s0Vec, true, c, "ud");
                const std::string bLo = cmpReg ? qChunkOp(s1, s1Vec, false, c, "ud") : fmtImmLo();
                const std::string bHi = cmpReg ? qChunkOp(s1, s1Vec, true, c, "ud") : std::string(bHiImmBuf);
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%sxor (4|M%u) r%u.0<1>:ud %s %s\n"
                              "%sxor (4|M%u) r%u.0<1>:ud %s %s\n"
                              "%sor (4|M%u) r%u.0<1>:ud r%u.0<4;4,1>:ud r%u.0<4;4,1>:ud\n"
                              "%scmp (4|M%u) %snull:ud r%u.0<4;4,1>:ud 0:ud\n",
                              prefix.c_str(), cm, sc, aLo.c_str(), bLo.c_str(),
                              prefix.c_str(), cm, sc + 1u, aHi.c_str(), bHi.c_str(),
                              prefix.c_str(), cm, sc, sc, sc + 1u,
                              prefix.c_str(), cm, flagMod.c_str(), sc);
            }
            out += lineBuf;
        }
        return true;
    }

    if (!flagMod.empty()) return false;
    if (ops.size() < 2 || !parseGenReg(ops[0], d)) return false;

    // 0b. 64-bit -> 32/16-bit narrowing move: mov rD:d/:ud/:w/:uw rS:q/:uq
    if (op == "mov" && ops.size() == 2 &&
        (d.type == "d" || d.type == "ud" || d.type == "w" || d.type == "uw") &&
        parseGenReg(ops[1], s0) && (s0.type == "q" || s0.type == "uq")) {
        const bool isWord = (d.type == "w" || d.type == "uw");
        const char *srcTy = (d.type == "d" || d.type == "w") ? "d" : "ud";
        if (isScalar) {
            if (d.sub < 0 || d.sub >= (isWord ? 16 : 8) || s0.sub < 0 || s0.sub >= 4) return false;
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smov (1|M0) r%d.%d%s:%s r%d.%d<0;1,0>:%s\n",
                          prefix.c_str(), d.reg, d.sub, d.region.c_str(), d.type.c_str(),
                          s0.reg, s0.sub * 2, srcTy);
            out += lineBuf;
            return true;
        }
        if (w == 2u || d.sub != 0 || d.region != "<1>") return false;
        const bool s0Vec = qIsVec(s0, ops[1]), s0Bc = qIsBc(s0, ops[1]);
        if (!s0Vec && !s0Bc) return false;
        const int dRegs = isWord ? 1 : (w == 16u ? 2 : 1);
        if (s0Bc && s0.reg >= d.reg && s0.reg < d.reg + dRegs) {
            const U32 sc = pickFreeGrfExcluding(usedReg, prefScratch, avoidLo, avoidHi);
            if (!sc) return false;
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smov (1|M0) r%u.0<1>:%s r%d.%d<0;1,0>:%s\n",
                          prefix.c_str(), sc, srcTy, s0.reg, s0.sub * 2, srcTy);
            out += lineBuf;
            s0.reg = static_cast<int>(sc);
            s0.sub = 0;
        } else if (s0Vec && d.reg > s0.reg && d.reg < s0.reg + static_cast<int>(nChunks)) {
            const U32 sc = pickFreeGrfBlock(usedReg, static_cast<U32>(dRegs), prefScratch, avoidLo, avoidHi);
            if (!sc) return false;
            for (U32 c = 0u; c < nChunks; ++c) {
                const U32 cm = mOff + c * 4u;
                const int tr = static_cast<int>(sc) + static_cast<int>(isWord ? (c / 4u) : (c / 2u));
                const int ts = static_cast<int>((isWord ? (c & 3u) : (c & 1u)) * 4u);
                const std::string aLo = qChunkOp(s0, true, false, c, srcTy);
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (4|M%u) r%d.%d<1>:%s %s\n",
                              prefix.c_str(), cm, tr, ts, d.type.c_str(), aLo.c_str());
                out += lineBuf;
            }
            for (int r = 0; r < dRegs; ++r) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (8|M0) r%d.0<1>:ud r%d.0<8;8,1>:ud\n",
                              prefix.c_str(), d.reg + r, static_cast<int>(sc) + r);
                out += lineBuf;
            }
            return true;
        }
        for (U32 c = 0u; c < nChunks; ++c) {
            const U32 cm = mOff + c * 4u;
            const int dr = d.reg + static_cast<int>(isWord ? (c / 4u) : (c / 2u));
            const int ds = static_cast<int>((isWord ? (c & 3u) : (c & 1u)) * 4u);
            const std::string aLo = qChunkOp(s0, s0Vec, false, c, srcTy);
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smov (4|M%u) r%d.%d<1>:%s %s\n",
                          prefix.c_str(), cm, dr, ds, d.type.c_str(), aLo.c_str());
            out += lineBuf;
        }
        return true;
    }

    if (d.type != "q" && d.type != "uq") return false;

    // 1. 32/16-bit -> 64-bit widen move: mov rD:q/:uq rS:d/:ud/:w/:uw
    if (op == "mov" && ops.size() == 2 && parseGenReg(ops[1], s0) &&
        (s0.type == "d" || s0.type == "ud" || s0.type == "w" || s0.type == "uw")) {
        const bool isSigned = (s0.type == "d" || s0.type == "w");
        if (isScalar) {
            if (d.sub < 0 || d.sub >= 4) return false;
            if (isSigned) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (1|M0) r%d.%d<1>:d r%d.%d<0;1,0>:%s\n"
                              "%sasr (1|M0) r%d.%d<1>:d r%d.%d<0;1,0>:d 31:d\n",
                              prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub, s0.type.c_str(),
                              prefix.c_str(), d.reg, d.sub * 2 + 1, d.reg, d.sub * 2);
            } else {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:%s\n"
                              "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                              prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub, s0.type.c_str(),
                              prefix.c_str(), d.reg, d.sub * 2 + 1);
            }
            out += lineBuf;
            return true;
        }
        if (w == 2u) {
            if (d.sub < 0 || d.sub > 2) return false;
            const bool s0Bcast = (ops[1].find("<0;1,0>") != std::string::npos);
            const bool s0Vec = (!s0Bcast && s0.sub >= 0 && s0.sub <= 14);
            if (!s0Bcast && !s0Vec) return false;
            int srcReg = s0.reg, srcSub = s0.sub;
            if (s0.reg == d.reg) {
                const U32 sc2 = pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi);
                if (!sc2) return false;
                std::snprintf(lineBuf, sizeof(lineBuf), "%smov (8|M0) r%u.0<1>:ud r%d.0<8;8,1>:ud\n",
                              prefix.c_str(), sc2, s0.reg);
                out += lineBuf;
                srcReg = static_cast<int>(sc2);
            }
            for (int k = 0; k < 2; ++k) {
                const int dLo = d.sub * 2 + k * 2, dHi = dLo + 1;
                const int ss = s0Vec ? (srcSub + k) : srcSub;
                if (isSigned) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%smov (1|M0) r%d.%d<1>:d r%d.%d<0;1,0>:%s\n"
                                  "%sasr (1|M0) r%d.%d<1>:d r%d.%d<0;1,0>:d 31:d\n",
                                  prefix.c_str(), d.reg, dLo, srcReg, ss, s0.type.c_str(),
                                  prefix.c_str(), d.reg, dHi, d.reg, dLo);
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%smov (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:%s\n"
                                  "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                  prefix.c_str(), d.reg, dLo, srcReg, ss, s0.type.c_str(),
                                  prefix.c_str(), d.reg, dHi);
                }
                out += lineBuf;
            }
            return true;
        }
        if (d.sub != 0) return false;
        const bool s0Bcast = (ops[1].find("<0;1,0>") != std::string::npos);
        const bool s0IsWord = (s0.type == "w" || s0.type == "uw");
        const bool s0SubOk  = (s0.sub >= 0 && (s0.sub & 3) == 0 && s0.sub < (s0IsWord ? 16 : 8));
        const bool s0Vec = (!s0Bcast && s0SubOk);
        if (!s0Vec && !s0Bcast) return false;
        const U32 srcRegs = s0Bcast ? 1u : ((s0.type == "w" || s0.type == "uw") ? 1u : (w == 16u ? 2u : 1u));
        int srcReg = s0.reg;
        std::string sTy = s0.type;
        const bool overlaps = (s0.reg < d.reg + static_cast<int>(nChunks)) &&
                              (s0.reg + static_cast<int>(srcRegs) > d.reg);
        if (overlaps) {
            const U32 sc = pickFreeGrfBlock(usedReg, w == 16u ? 2u : 1u, prefScratch, avoidLo, avoidHi);
            if (!sc) return false;
            const char *tmpTy = isSigned ? "d" : "ud";
            if (s0Bcast) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (1|M0) r%u.0<1>:%s r%d.%d<0;1,0>:%s\n",
                              prefix.c_str(), sc, tmpTy, s0.reg, s0.sub, s0.type.c_str());
                out += lineBuf;
                srcReg = static_cast<int>(sc);
                s0.sub = 0;
                sTy = tmpTy;
            } else {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov %s r%u.0<1>:%s r%d.%d<%s>:%s\n",
                              prefix.c_str(), execSize.c_str(), sc, tmpTy, s0.reg, s0.sub,
                              execStrideForMath(execSize), s0.type.c_str());
                out += lineBuf;
                srcReg = static_cast<int>(sc);
                s0.sub = 0;
                sTy = tmpTy;
            }
        }
        for (U32 c = 0u; c < nChunks; ++c) {
            const std::string sop = narrowChunkOp(srcReg, s0.sub, sTy, s0Bcast, c);
            if (isSigned) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (4|M%u) r%d.0<2>:d %s\n"
                              "%sasr (4|M%u) r%d.1<2>:d %s 31:d\n",
                              prefix.c_str(), mOff + c * 4u, d.reg + static_cast<int>(c), sop.c_str(),
                              prefix.c_str(), mOff + c * 4u, d.reg + static_cast<int>(c), sop.c_str());
            } else {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (4|M%u) r%d.0<2>:ud %s\n"
                              "%smov (4|M%u) r%d.1<2>:ud 0:ud\n",
                              prefix.c_str(), mOff + c * 4u, d.reg + static_cast<int>(c), sop.c_str(),
                              prefix.c_str(), mOff + c * 4u, d.reg + static_cast<int>(c));
            }
            out += lineBuf;
        }
        return true;
    }

    // 2. 64-bit move & unary negate: mov rD:q/:uq [-]rS0:q/:uq
    if (op == "mov" && ops.size() == 2) {
        const bool negSrc = (!ops[1].empty() && ops[1][0] == '-');
        const std::string s0Tok = negSrc ? ops[1].substr(1) : ops[1];
        if (parseGenReg(s0Tok, s0) && (s0.type == "q" || s0.type == "uq")) {
        if (isScalar) {
            if (d.sub < 0 || d.sub >= 4 || s0.sub < 0 || s0.sub >= 4) return false;
            if (negSrc) {
                if (preserveHi) {
                    const U32 sc = pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi);
                    if (!sc) return false;
                    // Pure ALU 64-bit negate (zero subb/acc0): borrow = (lo | -lo) >> 31!
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%smov (1|M0) r%u.0<1>:ud -r%d.%d<0;1,0>:ud\n"
                                  "%sor (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud r%u.0<0;1,0>:ud\n"
                                  "%sshr (1|M0) r%u.1<1>:ud r%u.1<0;1,0>:ud 31:uw\n"
                                  "%smov (1|M0) r%d.%d<1>:ud r%u.0<0;1,0>:ud\n"
                                  "%sadd (1|M0) r%u.0<1>:ud -r%d.%d<0;1,0>:ud -r%u.1<0;1,0>:ud\n"
                                  "%smov (1|M0) r%d.%d<1>:ud r%u.0<0;1,0>:ud\n",
                                  prefix.c_str(), sc, s0.reg, s0.sub * 2,
                                  prefix.c_str(), sc, s0.reg, s0.sub * 2, sc,
                                  prefix.c_str(), sc, sc,
                                  prefix.c_str(), d.reg, d.sub * 2, sc,
                                  prefix.c_str(), sc, s0.reg, s0.sub * 2 + 1, sc,
                                  prefix.c_str(), d.reg, d.sub * 2 + 1, sc);
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%smov (1|M0) r%d.%d<1>:ud -r%d.%d<0;1,0>:ud\n"
                                  "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                  prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2,
                                  prefix.c_str(), d.reg, d.sub * 2 + 1);
                }
                out += lineBuf;
                return true;
            }
            if (preserveHi) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud\n"
                              "%smov (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud\n",
                              prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2,
                              prefix.c_str(), d.reg, d.sub * 2 + 1, s0.reg, s0.sub * 2 + 1);
            } else {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud\n"
                              "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                              prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2,
                              prefix.c_str(), d.reg, d.sub * 2 + 1);
            }
            out += lineBuf;
            return true;
        }
        if (w == 2u) {
            if (negSrc || d.sub < 0 || d.sub > 2) return false;
            const bool s0Bc  = qIsBc(s0, s0Tok);
            const bool s0Vec = (!s0Bc && s0.sub >= 0 && s0.sub <= 2 && s0Tok.find("<2;2,1>") != std::string::npos);
            if (!s0Bc && !s0Vec) return false;
            if (s0.reg == d.reg) {
                const U32 sc2 = pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi);
                if (!sc2) return false;
                std::snprintf(lineBuf, sizeof(lineBuf), "%smov (8|M0) r%u.0<1>:ud r%d.0<8;8,1>:ud\n",
                              prefix.c_str(), sc2, s0.reg);
                out += lineBuf;
                s0.reg = static_cast<int>(sc2);
            }
            for (int k = 0; k < 2; ++k) {
                const int dLo = d.sub * 2 + k * 2, dHi = dLo + 1;
                const int sLo = s0Vec ? (s0.sub * 2 + k * 2) : (s0.sub * 2), sHi = sLo + 1;
                if (preserveHi) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%smov (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud\n"
                                  "%smov (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud\n",
                                  prefix.c_str(), d.reg, dLo, s0.reg, sLo,
                                  prefix.c_str(), d.reg, dHi, s0.reg, sHi);
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%smov (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud\n"
                                  "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                  prefix.c_str(), d.reg, dLo, s0.reg, sLo,
                                  prefix.c_str(), d.reg, dHi);
                }
                out += lineBuf;
            }
            return true;
        }
        if (d.sub != 0) return false;
        const bool s0Vec = qIsVec(s0, s0Tok);
        const bool s0Bc  = qIsBc(s0, s0Tok);
        if (!s0Vec && !s0Bc) return false;
        const U32 scNeg = (negSrc && preserveHi) ? pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi) : 0u;
        if (negSrc && preserveHi && !scNeg) return false;
        if (s0Bc && s0.reg >= d.reg && s0.reg < d.reg + static_cast<int>(nChunks)) {
            const U32 sc = pickFreeGrfExcluding(usedReg,
                (negSrc && preserveHi && prefScratch > 20u) ? prefScratch - 1u : prefScratch,
                avoidLo, avoidHi, (negSrc && preserveHi) ? scNeg : 0u);
            if (!sc) return false;
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smov (1|M0) r%u.0<1>:ud r%d.%d<0;1,0>:ud\n"
                          "%smov (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud\n",
                          prefix.c_str(), sc, s0.reg, s0.sub * 2,
                          prefix.c_str(), sc, s0.reg, s0.sub * 2 + 1);
            out += lineBuf;
            s0.reg = static_cast<int>(sc);
            s0.sub = 0;
        }
        for (U32 c = 0u; c < nChunks; ++c) {
            const U32 cm = mOff + c * 4u;
            const int dr = d.reg + static_cast<int>(c);
            const std::string lo = qChunkOp(s0, s0Vec, false, c, "ud");
            if (negSrc) {
                if (preserveHi) {
                    const std::string hi = qChunkOp(s0, s0Vec, true, c, "ud");
                    // Pure ALU 64-bit negate (zero subb/acc0): borrow = (lo | -lo) >> 31!
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%smov (4|M%u) r%u.0<1>:ud -%s\n"
                                  "%sor (4|M%u) r%u.4<1>:ud %s r%u.0<4;4,1>:ud\n"
                                  "%sshr (4|M%u) r%u.4<1>:ud r%u.4<4;4,1>:ud 31:uw\n"
                                  "%smov (4|M%u) r%d.0<2>:ud r%u.0<4;4,1>:ud\n"
                                  "%sadd (4|M%u) r%u.0<1>:ud -%s -r%u.4<4;4,1>:ud\n"
                                  "%smov (4|M%u) r%d.1<2>:ud r%u.0<4;4,1>:ud\n",
                                  prefix.c_str(), cm, scNeg, lo.c_str(),
                                  prefix.c_str(), cm, scNeg, lo.c_str(), scNeg,
                                  prefix.c_str(), cm, scNeg, scNeg,
                                  prefix.c_str(), cm, dr, scNeg,
                                  prefix.c_str(), cm, scNeg, hi.c_str(), scNeg,
                                  prefix.c_str(), cm, dr, scNeg);
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%smov (4|M%u) r%d.0<2>:ud -%s\n"
                                  "%smov (4|M%u) r%d.1<2>:ud 0:ud\n",
                                  prefix.c_str(), cm, dr, lo.c_str(),
                                  prefix.c_str(), cm, dr);
                }
            } else if (preserveHi) {
                const std::string hi = qChunkOp(s0, s0Vec, true, c, "ud");
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (4|M%u) r%d.0<2>:ud %s\n"
                              "%smov (4|M%u) r%d.1<2>:ud %s\n",
                              prefix.c_str(), cm, dr, lo.c_str(),
                              prefix.c_str(), cm, dr, hi.c_str());
            } else {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (4|M%u) r%d.0<2>:ud %s\n"
                              "%smov (4|M%u) r%d.1<2>:ud 0:ud\n",
                              prefix.c_str(), cm, dr, lo.c_str(),
                              prefix.c_str(), cm, dr);
            }
            out += lineBuf;
        }
        return true;
        }
    }

    // 2b. 64-bit immediate move: mov rD:q/:uq imm (splits full 64-bit literal into lo32 + hi32)
    U64 movImm64 = 0;
    if (op == "mov" && ops.size() == 2 && parseImmU64(ops[1], movImm64)) {
        const U32 lo32 = static_cast<U32>(movImm64 & 0xFFFFFFFFull);
        const U32 hi32 = preserveHi ? static_cast<U32>(movImm64 >> 32) : 0u;
        if (isScalar) {
            if (d.sub < 0 || d.sub >= 4) return false;
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smov (1|M0) r%d.%d<1>:ud 0x%x:ud\n"
                          "%smov (1|M0) r%d.%d<1>:ud 0x%x:ud\n",
                          prefix.c_str(), d.reg, d.sub * 2, lo32,
                          prefix.c_str(), d.reg, d.sub * 2 + 1, hi32);
            out += lineBuf;
            return true;
        }
        if (w == 2u) {
            if (d.sub < 0 || d.sub > 2) return false;
            for (int k = 0; k < 2; ++k) {
                const int dLo = d.sub * 2 + k * 2;
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (1|M0) r%d.%d<1>:ud 0x%x:ud\n"
                              "%smov (1|M0) r%d.%d<1>:ud 0x%x:ud\n",
                              prefix.c_str(), d.reg, dLo, lo32,
                              prefix.c_str(), d.reg, dLo + 1, hi32);
                out += lineBuf;
            }
            return true;
        }
        if (d.sub != 0) return false;
        for (U32 c = 0u; c < nChunks; ++c) {
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smov (4|M%u) r%d.0<2>:ud 0x%x:ud\n"
                          "%smov (4|M%u) r%d.1<2>:ud 0x%x:ud\n",
                          prefix.c_str(), mOff + c * 4u, d.reg + static_cast<int>(c), lo32,
                          prefix.c_str(), mOff + c * 4u, d.reg + static_cast<int>(c), hi32);
            out += lineBuf;
        }
        return true;
    }

    // 3. 64-bit conditional select: (fX.Y) sel rD:q/:uq rS0:q/:uq rS1:q/:uq
    if (op == "sel" && ops.size() == 3 && parseGenReg(ops[1], s0) && parseGenReg(ops[2], s1) &&
        (s0.type == "q" || s0.type == "uq") && (s1.type == "q" || s1.type == "uq")) {
        if (isScalar) {
            if (d.sub < 0 || d.sub >= 4 || s0.sub < 0 || s0.sub >= 4 || s1.sub < 0 || s1.sub >= 4) return false;
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%ssel (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                          "%ssel (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n",
                          prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2, s1.reg, s1.sub * 2,
                          prefix.c_str(), d.reg, d.sub * 2 + 1, s0.reg, s0.sub * 2 + 1, s1.reg, s1.sub * 2 + 1);
            out += lineBuf;
            return true;
        }
        if (w == 2u || d.sub != 0) return false;
        const bool s0Vec = qIsVec(s0, ops[1]);
        const bool s0Bc  = qIsBc(s0, ops[1]);
        const bool s1Vec = qIsVec(s1, ops[2]);
        const bool s1Bc  = qIsBc(s1, ops[2]);
        if ((!s0Vec && !s0Bc) || (!s1Vec && !s1Bc)) return false;
        for (U32 c = 0u; c < nChunks; ++c) {
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%ssel (4|M%u) r%d.0<2>:ud %s %s\n"
                          "%ssel (4|M%u) r%d.1<2>:ud %s %s\n",
                          prefix.c_str(), mOff + c * 4u, d.reg + static_cast<int>(c),
                          qChunkOp(s0, s0Vec, false, c, "ud").c_str(), qChunkOp(s1, s1Vec, false, c, "ud").c_str(),
                          prefix.c_str(), mOff + c * 4u, d.reg + static_cast<int>(c),
                          qChunkOp(s0, s0Vec, true, c, "ud").c_str(), qChunkOp(s1, s1Vec, true, c, "ud").c_str());
            out += lineBuf;
        }
        return true;
    }

    // 3b. 64-bit predicated select: (fX.Y) sel (1|2|4|8|16) rD:q/:uq rS0:q/:uq (rS1:q/:uq | imm)
    if (op == "sel" && ops.size() == 3 &&
        (prefix.find("f0") != std::string::npos || prefix.find("f1") != std::string::npos) &&
        parseGenReg(ops[1], s0) && (s0.type == "q" || s0.type == "uq")) {
        U64 immBits = 0ull;
        const bool s1Reg = parseGenReg(ops[2], s1) && (s1.type == "q" || s1.type == "uq");
        const bool s1Imm = (!s1Reg && parseImmU64(ops[2], immBits));
        if (!s1Reg && !s1Imm) return false;
        const U32 loImm = static_cast<U32>(immBits & 0xFFFFFFFFull);
        const U32 hiImm = static_cast<U32>(immBits >> 32);
        if (isScalar) {
            if (d.sub < 0 || d.sub >= 4 || s0.sub < 0 || s0.sub >= 4 || (s1Reg && (s1.sub < 0 || s1.sub >= 4))) return false;
            const std::string bLo = s1Reg ? ("r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub * 2) + "<0;1,0>:ud")
                                          : (std::to_string(loImm) + ":ud");
            const std::string bHi = s1Reg ? ("r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub * 2 + 1) + "<0;1,0>:ud")
                                          : (std::to_string(hiImm) + ":ud");
            if (preserveHi) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%ssel (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud %s\n"
                              "%ssel (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud %s\n",
                              prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2, bLo.c_str(),
                              prefix.c_str(), d.reg, d.sub * 2 + 1, s0.reg, s0.sub * 2 + 1, bHi.c_str());
            } else {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%ssel (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud %s\n"
                              "(W) mov (1|M0) r%d.%d<1>:ud 0:ud\n",
                              prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2, bLo.c_str(),
                              d.reg, d.sub * 2 + 1);
            }
            out += lineBuf;
            return true;
        }
        if (w == 2u) {
            if (d.sub < 0 || d.sub > 2) return false;
            const bool s0Vec = (s0.sub >= 0 && s0.sub <= 2 && (ops[1].find("<2;2,1>") != std::string::npos || ops[1].find("<4;4,1>") != std::string::npos));
            const bool s0Bc = qIsBc(s0, ops[1]);
            const bool s1Vec = s1Reg && (s1.sub >= 0 && s1.sub <= 2 && (ops[2].find("<2;2,1>") != std::string::npos || ops[2].find("<4;4,1>") != std::string::npos));
            const bool s1Bc = s1Reg && qIsBc(s1, ops[2]);
            if ((!s0Vec && !s0Bc) || (s1Reg && !s1Vec && !s1Bc)) return false;
            const std::string aLo = s0Vec ? ("r" + std::to_string(s0.reg) + "." + std::to_string(s0.sub * 2) + "<4;2,2>:ud")
                                          : ("r" + std::to_string(s0.reg) + "." + std::to_string(s0.sub * 2) + "<0;1,0>:ud");
            const std::string aHi = s0Vec ? ("r" + std::to_string(s0.reg) + "." + std::to_string(s0.sub * 2 + 1) + "<4;2,2>:ud")
                                          : ("r" + std::to_string(s0.reg) + "." + std::to_string(s0.sub * 2 + 1) + "<0;1,0>:ud");
            const std::string bLo = s1Imm ? (std::to_string(loImm) + ":ud")
                                          : (s1Vec ? ("r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub * 2) + "<4;2,2>:ud")
                                                   : ("r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub * 2) + "<0;1,0>:ud"));
            const std::string bHi = s1Imm ? (std::to_string(hiImm) + ":ud")
                                          : (s1Vec ? ("r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub * 2 + 1) + "<4;2,2>:ud")
                                                   : ("r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub * 2 + 1) + "<0;1,0>:ud"));
            if (preserveHi) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%ssel (2|M0) r%d.%d<2>:ud %s %s\n"
                              "%ssel (2|M0) r%d.%d<2>:ud %s %s\n",
                              prefix.c_str(), d.reg, d.sub * 2, aLo.c_str(), bLo.c_str(),
                              prefix.c_str(), d.reg, d.sub * 2 + 1, aHi.c_str(), bHi.c_str());
            } else {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%ssel (2|M0) r%d.%d<2>:ud %s %s\n"
                              "(W) mov (2|M0) r%d.%d<2>:ud 0:ud\n",
                              prefix.c_str(), d.reg, d.sub * 2, aLo.c_str(), bLo.c_str(),
                              d.reg, d.sub * 2 + 1);
            }
            out += lineBuf;
            return true;
        }
        if (d.sub != 0) return false;
        const bool s0Vec = qIsVec(s0, ops[1]), s0Bc = qIsBc(s0, ops[1]);
        const bool s1Vec = s1Reg && qIsVec(s1, ops[2]), s1Bc = s1Reg && qIsBc(s1, ops[2]);
        if ((!s0Vec && !s0Bc) || (s1Reg && !s1Vec && !s1Bc)) return false;
        for (U32 c = 0u; c < nChunks; ++c) {
            const U32 cm = mOff + c * 4u;
            const int dr = d.reg + static_cast<int>(c);
            const std::string aLo = qChunkOp(s0, s0Vec, false, c, "ud");
            const std::string aHi = qChunkOp(s0, s0Vec, true, c, "ud");
            const std::string bLo = s1Imm ? (std::to_string(loImm) + ":ud") : qChunkOp(s1, s1Vec, false, c, "ud");
            const std::string bHi = s1Imm ? (std::to_string(hiImm) + ":ud") : qChunkOp(s1, s1Vec, true, c, "ud");
            if (preserveHi) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%ssel (4|M%u) r%d.0<2>:ud %s %s\n"
                              "%ssel (4|M%u) r%d.1<2>:ud %s %s\n",
                              prefix.c_str(), cm, dr, aLo.c_str(), bLo.c_str(),
                              prefix.c_str(), cm, dr, aHi.c_str(), bHi.c_str());
            } else {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%ssel (4|M%u) r%d.0<2>:ud %s %s\n"
                              "(W) mov (4|M%u) r%d.1<2>:ud 0:ud\n",
                              prefix.c_str(), cm, dr, aLo.c_str(), bLo.c_str(),
                              cm, dr);
            }
            out += lineBuf;
        }
        return true;
    }

    // 4. Full 64-bit shifts by immediate (0..63): shl / shr / asr rD:q/:uq rS0:q/:uq imm
    //    All paths compute the dependent half first so in-place (d == s0) aliasing is 100% safe!
    long long shImm = 0;
    if ((op == "shl" || op == "shr" || op == "asr") && ops.size() == 3 &&
        parseGenReg(ops[1], s0) && (s0.type == "q" || s0.type == "uq") &&
        parseImmInt(ops[2], shImm) && shImm >= 0 && shImm <= 63) {
        const U32 k = static_cast<U32>(shImm);
        const bool isShl = (op == "shl"), isAsr = (op == "asr");
        const char *hiShiftOp = isAsr ? "asr" : "shr";
        const char *hiShiftTy = isAsr ? "d" : "ud";
        if (isScalar) {
            if (d.sub < 0 || d.sub >= 4 || s0.sub < 0 || s0.sub >= 4) return false;
            const int dLo = d.sub * 2, dHi = dLo + 1;
            const int sLo = s0.sub * 2, sHi = sLo + 1;
            if (k == 0u) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud\n"
                              "%smov (1|M0) r%d.%d<1>:ud %s\n",
                              prefix.c_str(), d.reg, dLo, s0.reg, sLo,
                              prefix.c_str(), d.reg, dHi,
                              preserveHi ? ("r" + std::to_string(s0.reg) + "." + std::to_string(sHi) + "<0;1,0>:ud").c_str() : "0:ud");
            } else if (isShl) {
                if (!preserveHi) {
                    if (k < 32u) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sshl (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud %u:uw\n"
                                      "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                      prefix.c_str(), d.reg, dLo, s0.reg, sLo, k,
                                      prefix.c_str(), d.reg, dHi);
                    } else {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%smov (1|M0) r%d.%d<1>:ud 0:ud\n"
                                      "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                      prefix.c_str(), d.reg, dLo, prefix.c_str(), d.reg, dHi);
                    }
                } else if (k >= 32u) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%sshl (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud %u:uw\n"
                                  "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                  prefix.c_str(), d.reg, dHi, s0.reg, sLo, k - 32u,
                                  prefix.c_str(), d.reg, dLo);
                } else {
                    const U32 sc = pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi);
                    if (!sc) return false;
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%sshr (1|M0) r%u.0<1>:ud r%d.%d<0;1,0>:ud %u:uw\n"
                                  "%sshl (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud %u:uw\n"
                                  "%sor (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud r%u.0<0;1,0>:ud\n"
                                  "%sshl (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud %u:uw\n",
                                  prefix.c_str(), sc, s0.reg, sLo, 32u - k,
                                  prefix.c_str(), d.reg, dHi, s0.reg, sHi, k,
                                  prefix.c_str(), d.reg, dHi, d.reg, dHi, sc,
                                  prefix.c_str(), d.reg, dLo, s0.reg, sLo, k);
                }
            } else {
                if (!preserveHi) {
                    if (k < 32u) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%s%s (1|M0) r%d.%d<1>:%s r%d.%d<0;1,0>:%s %u:uw\n"
                                      "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                      prefix.c_str(), hiShiftOp, d.reg, dLo, hiShiftTy, s0.reg, sLo, hiShiftTy, k,
                                      prefix.c_str(), d.reg, dHi);
                    } else {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%smov (1|M0) r%d.%d<1>:ud 0:ud\n"
                                      "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                      prefix.c_str(), d.reg, dLo, prefix.c_str(), d.reg, dHi);
                    }
                } else if (k >= 32u) {
                    if (isAsr) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sasr (1|M0) r%d.%d<1>:d r%d.%d<0;1,0>:d %u:uw\n"
                                      "%sasr (1|M0) r%d.%d<1>:d r%d.%d<0;1,0>:d 31:uw\n",
                                      prefix.c_str(), d.reg, dLo, s0.reg, sHi, k - 32u,
                                      prefix.c_str(), d.reg, dHi, s0.reg, sHi);
                    } else {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sshr (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud %u:uw\n"
                                      "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                      prefix.c_str(), d.reg, dLo, s0.reg, sHi, k - 32u,
                                      prefix.c_str(), d.reg, dHi);
                    }
                } else {
                    const U32 sc = pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi);
                    if (!sc) return false;
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%sshl (1|M0) r%u.0<1>:ud r%d.%d<0;1,0>:ud %u:uw\n"
                                  "%sshr (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud %u:uw\n"
                                  "%sor (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud r%u.0<0;1,0>:ud\n"
                                  "%s%s (1|M0) r%d.%d<1>:%s r%d.%d<0;1,0>:%s %u:uw\n",
                                  prefix.c_str(), sc, s0.reg, sHi, 32u - k,
                                  prefix.c_str(), d.reg, dLo, s0.reg, sLo, k,
                                  prefix.c_str(), d.reg, dLo, d.reg, dLo, sc,
                                  prefix.c_str(), hiShiftOp, d.reg, dHi, hiShiftTy, s0.reg, sHi, hiShiftTy, k);
                }
            }
            out += lineBuf;
            return true;
        }
        if (w == 2u || d.sub != 0) return false;
        const bool s0Vec = qIsVec(s0, ops[1]), s0Bc = qIsBc(s0, ops[1]);
        if (!s0Vec && !s0Bc) return false;
        const bool needSc = (preserveHi && k > 0u && k < 32u);
        const U32 sc = needSc ? pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi) : 0u;
        if (needSc && !sc) return false;
        for (U32 c = 0u; c < nChunks; ++c) {
            const U32 cm = mOff + c * 4u;
            const int dr = d.reg + static_cast<int>(c);
            const std::string aLo = qChunkOp(s0, s0Vec, false, c, "ud");
            const std::string aHi = qChunkOp(s0, s0Vec, true, c, "ud");
            const std::string aHiS = qChunkOp(s0, s0Vec, true, c, hiShiftTy);
            if (k == 0u) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (4|M%u) r%d.0<2>:ud %s\n"
                              "%smov (4|M%u) r%d.1<2>:ud %s\n",
                              prefix.c_str(), cm, dr, aLo.c_str(),
                              prefix.c_str(), cm, dr, preserveHi ? aHi.c_str() : "0:ud");
            } else if (isShl) {
                if (!preserveHi) {
                    if (k < 32u) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sshl (4|M%u) r%d.0<2>:ud %s %u:uw\n"
                                      "%smov (4|M%u) r%d.1<2>:ud 0:ud\n",
                                      prefix.c_str(), cm, dr, aLo.c_str(), k,
                                      prefix.c_str(), cm, dr);
                    } else {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%smov (4|M%u) r%d.0<2>:ud 0:ud\n"
                                      "%smov (4|M%u) r%d.1<2>:ud 0:ud\n",
                                      prefix.c_str(), cm, dr, prefix.c_str(), cm, dr);
                    }
                } else if (k >= 32u) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%sshl (4|M%u) r%d.1<2>:ud %s %u:uw\n"
                                  "%smov (4|M%u) r%d.0<2>:ud 0:ud\n",
                                  prefix.c_str(), cm, dr, aLo.c_str(), k - 32u,
                                  prefix.c_str(), cm, dr);
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%sshr (4|M%u) r%u.0<1>:ud %s %u:uw\n"
                                  "%sshl (4|M%u) r%d.1<2>:ud %s %u:uw\n"
                                  "%sor (4|M%u) r%d.1<2>:ud r%d.1<8;4,2>:ud r%u.0<4;4,1>:ud\n"
                                  "%sshl (4|M%u) r%d.0<2>:ud %s %u:uw\n",
                                  prefix.c_str(), cm, sc, aLo.c_str(), 32u - k,
                                  prefix.c_str(), cm, dr, aHi.c_str(), k,
                                  prefix.c_str(), cm, dr, dr, sc,
                                  prefix.c_str(), cm, dr, aLo.c_str(), k);
                }
            } else {
                if (!preserveHi) {
                    if (k < 32u) {
                        const std::string aLoS = qChunkOp(s0, s0Vec, false, c, hiShiftTy);
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%s%s (4|M%u) r%d.0<2>:%s %s %u:uw\n"
                                      "%smov (4|M%u) r%d.1<2>:ud 0:ud\n",
                                      prefix.c_str(), hiShiftOp, cm, dr, hiShiftTy, aLoS.c_str(), k,
                                      prefix.c_str(), cm, dr);
                    } else {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%smov (4|M%u) r%d.0<2>:ud 0:ud\n"
                                      "%smov (4|M%u) r%d.1<2>:ud 0:ud\n",
                                      prefix.c_str(), cm, dr, prefix.c_str(), cm, dr);
                    }
                } else if (k >= 32u) {
                    if (isAsr) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sasr (4|M%u) r%d.0<2>:d %s %u:uw\n"
                                      "%sasr (4|M%u) r%d.1<2>:d %s 31:uw\n",
                                      prefix.c_str(), cm, dr, aHiS.c_str(), k - 32u,
                                      prefix.c_str(), cm, dr, aHiS.c_str());
                    } else {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sshr (4|M%u) r%d.0<2>:ud %s %u:uw\n"
                                      "%smov (4|M%u) r%d.1<2>:ud 0:ud\n",
                                      prefix.c_str(), cm, dr, aHi.c_str(), k - 32u,
                                      prefix.c_str(), cm, dr);
                    }
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%sshl (4|M%u) r%u.0<1>:ud %s %u:uw\n"
                                  "%sshr (4|M%u) r%d.0<2>:ud %s %u:uw\n"
                                  "%sor (4|M%u) r%d.0<2>:ud r%d.0<8;4,2>:ud r%u.0<4;4,1>:ud\n"
                                  "%s%s (4|M%u) r%d.1<2>:%s %s %u:uw\n",
                                  prefix.c_str(), cm, sc, aHi.c_str(), 32u - k,
                                  prefix.c_str(), cm, dr, aLo.c_str(), k,
                                  prefix.c_str(), cm, dr, dr, sc,
                                  prefix.c_str(), hiShiftOp, cm, dr, hiShiftTy, aHiS.c_str(), k);
                }
            }
            out += lineBuf;
        }
        return true;
    }

    // 4c. 64-bit bitwise not / and / or / xor (zero carry between lo32 & hi32):
    if (op == "not" && ops.size() == 2 && parseGenReg(ops[1], s0) && (s0.type == "q" || s0.type == "uq")) {
        if (isScalar) {
            if (d.sub < 0 || d.sub >= 4 || s0.sub < 0 || s0.sub >= 4) return false;
            if (preserveHi) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%snot (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud\n"
                              "%snot (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud\n",
                              prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2,
                              prefix.c_str(), d.reg, d.sub * 2 + 1, s0.reg, s0.sub * 2 + 1);
            } else {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%snot (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud\n"
                              "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                              prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2,
                              prefix.c_str(), d.reg, d.sub * 2 + 1);
            }
            out += lineBuf;
            return true;
        }
        if (w == 2u || d.sub != 0) return false;
        const bool s0Vec = qIsVec(s0, ops[1]), s0Bc = qIsBc(s0, ops[1]);
        if (!s0Vec && !s0Bc) return false;
        for (U32 c = 0u; c < nChunks; ++c) {
            const U32 cm = mOff + c * 4u;
            const int dr = d.reg + static_cast<int>(c);
            const std::string aLo = qChunkOp(s0, s0Vec, false, c, "ud");
            const std::string aHi = qChunkOp(s0, s0Vec, true, c, "ud");
            if (preserveHi) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%snot (4|M%u) r%d.0<2>:ud %s\n"
                              "%snot (4|M%u) r%d.1<2>:ud %s\n",
                              prefix.c_str(), cm, dr, aLo.c_str(),
                              prefix.c_str(), cm, dr, aHi.c_str());
            } else {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%snot (4|M%u) r%d.0<2>:ud %s\n"
                              "%smov (4|M%u) r%d.1<2>:ud 0:ud\n",
                              prefix.c_str(), cm, dr, aLo.c_str(),
                              prefix.c_str(), cm, dr);
            }
            out += lineBuf;
        }
        return true;
    }

    if ((op == "and" || op == "or" || op == "xor") && ops.size() == 3 &&
        parseGenReg(ops[1], s0) && (s0.type == "q" || s0.type == "uq")) {
        const bool s1IsQ = parseGenReg(ops[2], s1) && (s1.type == "q" || s1.type == "uq");
        U64 bwBits = 0ull;
        const bool s1IsImm = (!s1IsQ && parseImmU64(ops[2], bwBits));
        if (!s1IsQ && !s1IsImm) return false;
        const U32 loImm = static_cast<U32>(bwBits & 0xFFFFFFFFull);
        const U32 hiImm = static_cast<U32>(bwBits >> 32);
        if (isScalar) {
            if (d.sub < 0 || d.sub >= 4 || s0.sub < 0 || s0.sub >= 4 || (s1IsQ && (s1.sub < 0 || s1.sub >= 4)))
                return false;
            if (s1IsQ) {
                if (preserveHi) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%s%s (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                  "%s%s (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n",
                                  prefix.c_str(), op.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2, s1.reg, s1.sub * 2,
                                  prefix.c_str(), op.c_str(), d.reg, d.sub * 2 + 1, s0.reg, s0.sub * 2 + 1, s1.reg, s1.sub * 2 + 1);
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%s%s (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                  "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                  prefix.c_str(), op.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2, s1.reg, s1.sub * 2,
                                  prefix.c_str(), d.reg, d.sub * 2 + 1);
                }
            } else {
                if (preserveHi) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%s%s (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud 0x%x:ud\n"
                                  "%s%s (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud 0x%x:ud\n",
                                  prefix.c_str(), op.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2, loImm,
                                  prefix.c_str(), op.c_str(), d.reg, d.sub * 2 + 1, s0.reg, s0.sub * 2 + 1, hiImm);
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%s%s (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud 0x%x:ud\n"
                                  "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                  prefix.c_str(), op.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2, loImm,
                                  prefix.c_str(), d.reg, d.sub * 2 + 1);
                }
            }
            out += lineBuf;
            return true;
        }
        if (w == 2u || d.sub != 0) return false;
        const bool s0Vec = qIsVec(s0, ops[1]), s0Bc = qIsBc(s0, ops[1]);
        const bool s1Vec = s1IsQ && qIsVec(s1, ops[2]), s1Bc = s1IsQ && qIsBc(s1, ops[2]);
        if ((!s0Vec && !s0Bc) || (s1IsQ && !s1Vec && !s1Bc)) return false;
        for (U32 c = 0u; c < nChunks; ++c) {
            const U32 cm = mOff + c * 4u;
            const int dr = d.reg + static_cast<int>(c);
            const std::string aLo = qChunkOp(s0, s0Vec, false, c, "ud");
            const std::string aHi = qChunkOp(s0, s0Vec, true, c, "ud");
            if (s1IsQ) {
                const std::string bLo = qChunkOp(s1, s1Vec, false, c, "ud");
                const std::string bHi = qChunkOp(s1, s1Vec, true, c, "ud");
                if (preserveHi) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%s%s (4|M%u) r%d.0<2>:ud %s %s\n"
                                  "%s%s (4|M%u) r%d.1<2>:ud %s %s\n",
                                  prefix.c_str(), op.c_str(), cm, dr, aLo.c_str(), bLo.c_str(),
                                  prefix.c_str(), op.c_str(), cm, dr, aHi.c_str(), bHi.c_str());
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%s%s (4|M%u) r%d.0<2>:ud %s %s\n"
                                  "%smov (4|M%u) r%d.1<2>:ud 0:ud\n",
                                  prefix.c_str(), op.c_str(), cm, dr, aLo.c_str(), bLo.c_str(),
                                  prefix.c_str(), cm, dr);
                }
            } else {
                if (preserveHi) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%s%s (4|M%u) r%d.0<2>:ud %s 0x%x:ud\n"
                                  "%s%s (4|M%u) r%d.1<2>:ud %s 0x%x:ud\n",
                                  prefix.c_str(), op.c_str(), cm, dr, aLo.c_str(), loImm,
                                  prefix.c_str(), op.c_str(), cm, dr, aHi.c_str(), hiImm);
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%s%s (4|M%u) r%d.0<2>:ud %s 0x%x:ud\n"
                                  "%smov (4|M%u) r%d.1<2>:ud 0:ud\n",
                                  prefix.c_str(), op.c_str(), cm, dr, aLo.c_str(), loImm,
                                  prefix.c_str(), cm, dr);
                }
            }
            out += lineBuf;
        }
        return true;
    }

    // 5. 64-bit add / sub: add rD:q/:uq rS0:q/:uq ([-]rS1:q/:uq | [-]rS1:d/:ud/:w/:uw | imm)
    if (op == "add" && ops.size() == 3 && parseGenReg(ops[1], s0) && (s0.type == "q" || s0.type == "uq")) {
        const bool s1Neg = (!ops[2].empty() && ops[2][0] == '-');
        const std::string s1Tok = s1Neg ? ops[2].substr(1) : ops[2];
        const bool s1IsReg = parseGenReg(s1Tok, s1);
        long long immVal = 0;
        const bool s1IsImm = (!s1IsReg && parseImmInt(ops[2], immVal) &&
                              immVal >= -0x80000000LL && immVal <= 0x7FFFFFFFLL);
        const bool s1IsQ = s1IsReg && (s1.type == "q" || s1.type == "uq");
        const bool s1IsNarrow = s1IsReg && (s1.type == "d" || s1.type == "ud" || s1.type == "w" || s1.type == "uw");
        if (!s1IsQ && !s1IsNarrow && !s1IsImm) return false;

        if (isScalar) {
            if (d.sub < 0 || d.sub >= 4 || s0.sub < 0 || s0.sub >= 4) return false;
            if (s1IsQ) {
                if (s1.sub < 0 || s1.sub >= 4) return false;
                if (preserveHi) {
                    const U32 sc = pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi);
                    if (!sc) return false;
                    // Pure ALU 64-bit add/sub (zero addc/subb/acc0; 1 scratch GRF sc.0..sc.2)!
                    if (s1Neg) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sadd (1|M0) r%u.0<1>:ud r%d.%d<0;1,0>:ud -r%d.%d<0;1,0>:ud\n"
                                      "%snot (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud\n"
                                      "%sor (1|M0) r%u.2<1>:ud r%u.1<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%sand (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud r%u.0<0;1,0>:ud\n"
                                      "%sand (1|M0) r%u.1<1>:ud r%u.1<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%sor (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud r%u.1<0;1,0>:ud\n"
                                      "%sshr (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud 31:uw\n"
                                      "%sadd (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud -r%d.%d<0;1,0>:ud\n"
                                      "%sadd (1|M0) r%u.1<1>:ud r%u.1<0;1,0>:ud -r%u.2<0;1,0>:ud\n"
                                      "%smov (1|M0) r%d.%d<1>:ud r%u.0<0;1,0>:ud\n"
                                      "%smov (1|M0) r%d.%d<1>:ud r%u.1<0;1,0>:ud\n",
                                      prefix.c_str(), sc, s0.reg, s0.sub * 2, s1.reg, s1.sub * 2,
                                      prefix.c_str(), sc, s0.reg, s0.sub * 2,
                                      prefix.c_str(), sc, sc, s1.reg, s1.sub * 2,
                                      prefix.c_str(), sc, sc, sc,
                                      prefix.c_str(), sc, sc, s1.reg, s1.sub * 2,
                                      prefix.c_str(), sc, sc, sc,
                                      prefix.c_str(), sc, sc,
                                      prefix.c_str(), sc, s0.reg, s0.sub * 2 + 1, s1.reg, s1.sub * 2 + 1,
                                      prefix.c_str(), sc, sc, sc,
                                      prefix.c_str(), d.reg, d.sub * 2, sc,
                                      prefix.c_str(), d.reg, d.sub * 2 + 1, sc);
                    } else if ((d.reg != s0.reg || d.sub != s0.sub) &&
                               (d.reg != s1.reg || d.sub != s1.sub)) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sadd (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%snot (1|M0) r%u.2<1>:ud r%d.%d<0;1,0>:ud\n"
                                      "%sor (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%sand (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud r%u.1<0;1,0>:ud\n"
                                      "%sand (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%sor (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud r%u.1<0;1,0>:ud\n"
                                      "%sshr (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud 31:uw\n"
                                      "%sadd (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%sadd (1|M0) r%d.%d<1>:ud r%u.1<0;1,0>:ud r%u.2<0;1,0>:ud\n",
                                      prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2, s1.reg, s1.sub * 2,
                                      prefix.c_str(), sc, d.reg, d.sub * 2,
                                      prefix.c_str(), sc, s0.reg, s0.sub * 2, s1.reg, s1.sub * 2,
                                      prefix.c_str(), sc, sc, sc,
                                      prefix.c_str(), sc, s0.reg, s0.sub * 2, s1.reg, s1.sub * 2,
                                      prefix.c_str(), sc, sc, sc,
                                      prefix.c_str(), sc, sc,
                                      prefix.c_str(), sc, s0.reg, s0.sub * 2 + 1, s1.reg, s1.sub * 2 + 1,
                                      prefix.c_str(), d.reg, d.sub * 2 + 1, sc, sc);
                    } else {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sadd (1|M0) r%u.0<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%snot (1|M0) r%u.2<1>:ud r%u.0<0;1,0>:ud\n"
                                      "%sor (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%sand (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud r%u.1<0;1,0>:ud\n"
                                      "%sand (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%sor (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud r%u.1<0;1,0>:ud\n"
                                      "%sshr (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud 31:uw\n"
                                      "%sadd (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%sadd (1|M0) r%u.1<1>:ud r%u.1<0;1,0>:ud r%u.2<0;1,0>:ud\n"
                                      "%smov (1|M0) r%d.%d<1>:ud r%u.0<0;1,0>:ud\n"
                                      "%smov (1|M0) r%d.%d<1>:ud r%u.1<0;1,0>:ud\n",
                                      prefix.c_str(), sc, s0.reg, s0.sub * 2, s1.reg, s1.sub * 2,
                                      prefix.c_str(), sc, sc,
                                      prefix.c_str(), sc, s0.reg, s0.sub * 2, s1.reg, s1.sub * 2,
                                      prefix.c_str(), sc, sc, sc,
                                      prefix.c_str(), sc, s0.reg, s0.sub * 2, s1.reg, s1.sub * 2,
                                      prefix.c_str(), sc, sc, sc,
                                      prefix.c_str(), sc, sc,
                                      prefix.c_str(), sc, s0.reg, s0.sub * 2 + 1, s1.reg, s1.sub * 2 + 1,
                                      prefix.c_str(), sc, sc, sc,
                                      prefix.c_str(), d.reg, d.sub * 2, sc,
                                      prefix.c_str(), d.reg, d.sub * 2 + 1, sc);
                    }
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%sadd (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud %sr%d.%d<0;1,0>:ud\n"
                                  "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                  prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2, s1Neg ? "-" : "", s1.reg, s1.sub * 2,
                                  prefix.c_str(), d.reg, d.sub * 2 + 1);
                }
                out += lineBuf;
                return true;
            }
            if (s1IsNarrow) {
                const char *addTy = (!preserveHi && (s1.type == "d" || s1.type == "w")) ? "d" : "ud";
                const char *s1Ty = (preserveHi && coerceNarrowUnsigned) ? ((s1.type == "w" || s1.type == "uw") ? "uw" : "ud") : s1.type.c_str();
                if (preserveHi) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%sadd (1|M0) r%d.%d<1>:%s r%d.%d<0;1,0>:%s %sr%d.%d<0;1,0>:%s\n"
                                  "%smov (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud\n",
                                  prefix.c_str(), d.reg, d.sub * 2, addTy, s0.reg, s0.sub * 2, addTy,
                                  s1Neg ? "-" : "", s1.reg, s1.sub, s1Ty,
                                  prefix.c_str(), d.reg, d.sub * 2 + 1, s0.reg, s0.sub * 2 + 1);
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%sadd (1|M0) r%d.%d<1>:%s r%d.%d<0;1,0>:%s %sr%d.%d<0;1,0>:%s\n"
                                  "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                  prefix.c_str(), d.reg, d.sub * 2, addTy, s0.reg, s0.sub * 2, addTy,
                                  s1Neg ? "-" : "", s1.reg, s1.sub, s1Ty,
                                  prefix.c_str(), d.reg, d.sub * 2 + 1);
                }
                out += lineBuf;
                return true;
            }
            if (immVal >= 0 && preserveHi) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%sadd (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud %u:ud\n"
                              "%smov (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud\n",
                              prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2, static_cast<U32>(immVal),
                              prefix.c_str(), d.reg, d.sub * 2 + 1, s0.reg, s0.sub * 2 + 1);
            } else if (preserveHi) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%sadd (1|M0) r%d.%d<1>:d r%d.%d<0;1,0>:d %lld:d\n"
                              "%smov (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud\n",
                              prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2, immVal,
                              prefix.c_str(), d.reg, d.sub * 2 + 1, s0.reg, s0.sub * 2 + 1);
            } else {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%sadd (1|M0) r%d.%d<1>:d r%d.%d<0;1,0>:d %s\n"
                              "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                              prefix.c_str(), d.reg, d.sub * 2, s0.reg, s0.sub * 2, ops[2].c_str(),
                              prefix.c_str(), d.reg, d.sub * 2 + 1);
            }
            out += lineBuf;
            return true;
        }

        if (w == 2u) {
            if (s1Neg) return false;
            if (d.sub < 0 || d.sub > 2) return false;
            const bool s0Bc  = qIsBc(s0, ops[1]);
            const bool s0Vec = (!s0Bc && s0.sub == 0 && ops[1].find("<2;2,1>") != std::string::npos);
            if (!s0Bc && !s0Vec) return false;
            const bool s1Bc  = s1IsQ ? qIsBc(s1, ops[2])
                                     : (s1IsNarrow && ops[2].find("<0;1,0>") != std::string::npos);
            const bool s1Vec = s1IsQ ? (!s1Bc && s1.sub == 0 && ops[2].find("<2;2,1>") != std::string::npos)
                                     : (s1IsNarrow && !s1Bc && s1.sub >= 0 && s1.sub <= 14);
            if (s1IsReg && !s1Bc && !s1Vec) return false;
            U32 sc2A = 0u, sc2B = 0u;
            if (s0.reg == d.reg || (s1IsReg && s1.reg == d.reg)) {
                const U32 sc2 = pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi);
                if (!sc2) return false;
                if (s0.reg == d.reg) {
                    std::snprintf(lineBuf, sizeof(lineBuf), "%smov (8|M0) r%u.0<1>:ud r%d.0<8;8,1>:ud\n",
                                  prefix.c_str(), sc2, s0.reg);
                    out += lineBuf;
                    s0.reg = static_cast<int>(sc2);
                    sc2A = sc2;
                }
                if (s1IsReg && s1.reg == d.reg) {
                    const U32 sc2b = (s0.reg == static_cast<int>(sc2))
                        ? pickFreeGrfExcluding(usedReg, prefScratch > 20u ? prefScratch - 1u : 123u, avoidLo, avoidHi, sc2)
                        : sc2;
                    if (!sc2b) return false;
                    std::snprintf(lineBuf, sizeof(lineBuf), "%smov (8|M0) r%u.0<1>:ud r%d.0<8;8,1>:ud\n",
                                  prefix.c_str(), sc2b, s1.reg);
                    out += lineBuf;
                    s1.reg = static_cast<int>(sc2b);
                    sc2B = sc2b;
                }
            }
            U32 sc2Carry = 0u;
            if ((s1IsQ || s1IsImm) && preserveHi) {
                sc2Carry = pickFreeGrfExcluding(usedReg, 123u, avoidLo, avoidHi, sc2A, sc2B);
                if (!sc2Carry) return false;
            }
            for (int k = 0; k < 2; ++k) {
                const int dLo = d.sub * 2 + k * 2, dHi = dLo + 1;
                const int s0Lo = s0Vec ? (s0.sub * 2 + k * 2) : (s0.sub * 2), s0Hi = s0Lo + 1;
                if (s1IsNarrow) {
                    const int s1Sub = s1Vec ? (s1.sub + k) : s1.sub;
                    const char *addTy = (s1.type == "w" || s1.type == "d") ? "d" : "ud";
                    if (preserveHi) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sadd (1|M0) r%d.%d<1>:%s r%d.%d<0;1,0>:%s r%d.%d<0;1,0>:%s\n"
                                      "%smov (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud\n",
                                      prefix.c_str(), d.reg, dLo, addTy, s0.reg, s0Lo, addTy, s1.reg, s1Sub, s1.type.c_str(),
                                      prefix.c_str(), d.reg, dHi, s0.reg, s0Hi);
                    } else {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sadd (1|M0) r%d.%d<1>:%s r%d.%d<0;1,0>:%s r%d.%d<0;1,0>:%s\n"
                                      "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                      prefix.c_str(), d.reg, dLo, addTy, s0.reg, s0Lo, addTy, s1.reg, s1Sub, s1.type.c_str(),
                                      prefix.c_str(), d.reg, dHi);
                    }
                } else if (s1IsQ) {
                    const int s1Lo = s1Vec ? (s1.sub * 2 + k * 2) : (s1.sub * 2), s1Hi = s1Lo + 1;
                    if (preserveHi) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sadd (1|M0) r%u.0<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%snot (1|M0) r%u.2<1>:ud r%u.0<0;1,0>:ud\n"
                                      "%sor (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%sand (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud r%u.1<0;1,0>:ud\n"
                                      "%sand (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%sor (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud r%u.1<0;1,0>:ud\n"
                                      "%sshr (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud 31:uw\n"
                                      "%sadd (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%sadd (1|M0) r%u.1<1>:ud r%u.1<0;1,0>:ud r%u.2<0;1,0>:ud\n"
                                      "%smov (1|M0) r%d.%d<1>:ud r%u.0<0;1,0>:ud\n"
                                      "%smov (1|M0) r%d.%d<1>:ud r%u.1<0;1,0>:ud\n",
                                      prefix.c_str(), sc2Carry, s0.reg, s0Lo, s1.reg, s1Lo,
                                      prefix.c_str(), sc2Carry, sc2Carry,
                                      prefix.c_str(), sc2Carry, s0.reg, s0Lo, s1.reg, s1Lo,
                                      prefix.c_str(), sc2Carry, sc2Carry, sc2Carry,
                                      prefix.c_str(), sc2Carry, s0.reg, s0Lo, s1.reg, s1Lo,
                                      prefix.c_str(), sc2Carry, sc2Carry, sc2Carry,
                                      prefix.c_str(), sc2Carry, sc2Carry,
                                      prefix.c_str(), sc2Carry, s0.reg, s0Hi, s1.reg, s1Hi,
                                      prefix.c_str(), sc2Carry, sc2Carry, sc2Carry,
                                      prefix.c_str(), d.reg, dLo, sc2Carry,
                                      prefix.c_str(), d.reg, dHi, sc2Carry);
                    } else {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sadd (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:ud\n"
                                      "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                      prefix.c_str(), d.reg, dLo, s0.reg, s0Lo, s1.reg, s1Lo,
                                      prefix.c_str(), d.reg, dHi);
                    }
                } else {
                    const U32 loImm = static_cast<U32>(immVal);
                    const U32 hiImm = (immVal < 0) ? 0xFFFFFFFFu : 0u;
                    if (preserveHi) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sadd (1|M0) r%u.0<1>:ud r%d.%d<0;1,0>:ud 0x%x:ud\n"
                                      "%snot (1|M0) r%u.2<1>:ud r%u.0<0;1,0>:ud\n"
                                      "%sor (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud 0x%x:ud\n"
                                      "%sand (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud r%u.1<0;1,0>:ud\n"
                                      "%sand (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud 0x%x:ud\n"
                                      "%sor (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud r%u.1<0;1,0>:ud\n"
                                      "%sshr (1|M0) r%u.2<1>:ud r%u.2<0;1,0>:ud 31:uw\n"
                                      "%sadd (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud 0x%x:ud\n"
                                      "%sadd (1|M0) r%u.1<1>:ud r%u.1<0;1,0>:ud r%u.2<0;1,0>:ud\n"
                                      "%smov (1|M0) r%d.%d<1>:ud r%u.0<0;1,0>:ud\n"
                                      "%smov (1|M0) r%d.%d<1>:ud r%u.1<0;1,0>:ud\n",
                                      prefix.c_str(), sc2Carry, s0.reg, s0Lo, loImm,
                                      prefix.c_str(), sc2Carry, sc2Carry,
                                      prefix.c_str(), sc2Carry, s0.reg, s0Lo, loImm,
                                      prefix.c_str(), sc2Carry, sc2Carry, sc2Carry,
                                      prefix.c_str(), sc2Carry, s0.reg, s0Lo, loImm,
                                      prefix.c_str(), sc2Carry, sc2Carry, sc2Carry,
                                      prefix.c_str(), sc2Carry, sc2Carry,
                                      prefix.c_str(), sc2Carry, s0.reg, s0Hi, hiImm,
                                      prefix.c_str(), sc2Carry, sc2Carry, sc2Carry,
                                      prefix.c_str(), d.reg, dLo, sc2Carry,
                                      prefix.c_str(), d.reg, dHi, sc2Carry);
                    } else {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sadd (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud 0x%x:ud\n"
                                      "%smov (1|M0) r%d.%d<1>:ud 0:ud\n",
                                      prefix.c_str(), d.reg, dLo, s0.reg, s0Lo, loImm,
                                      prefix.c_str(), d.reg, dHi);
                    }
                }
                out += lineBuf;
            }
            return true;
        }
        if (d.sub != 0) return false;
        const bool s0Vec = qIsVec(s0, ops[1]);
        const bool s0Bc  = qIsBc(s0, ops[1]);
        if (!s0Vec && !s0Bc) return false;
        const bool s1IsWord = (s1.type == "w" || s1.type == "uw");
        const bool s1SubOk  = (s1.sub >= 0 && (s1.sub & 3) == 0 && s1.sub < (s1IsWord ? 16 : 8));
        const bool s1Vec = s1IsQ ? qIsVec(s1, ops[2])
                                 : (s1IsNarrow && ops[2].find("<0;1,0>") == std::string::npos && s1SubOk);
        const bool s1Bc  = s1IsQ ? qIsBc(s1, ops[2])
                                 : (s1IsNarrow && ops[2].find("<0;1,0>") != std::string::npos);
        if (s1IsReg && !s1Vec && !s1Bc) return false;

        // Guard against in-place broadcast s0 aliasing dst GRF span [d.reg, d.reg + nChunks)
        const U32 scQ = pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi);
        U32 scQ2 = 0u;
        if (s1IsQ && preserveHi) {
            if (!scQ) return false;
            scQ2 = pickFreeGrfExcluding(usedReg, prefScratch > 20u ? prefScratch - 1u : 123u, avoidLo, avoidHi, scQ);
            if (!scQ2) return false;
        }
        if (s0Bc && s0.reg >= d.reg && s0.reg < d.reg + static_cast<int>(nChunks)) {
            const U32 scCopy = (s1IsQ && preserveHi)
                ? pickFreeGrfExcluding(usedReg, 123u, avoidLo, avoidHi, scQ, scQ2)
                : scQ;
            if (!scCopy) return false;
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smov (1|M0) r%u.0<1>:ud r%d.%d<0;1,0>:ud\n"
                          "%smov (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud\n",
                          prefix.c_str(), scCopy, s0.reg, s0.sub * 2,
                          prefix.c_str(), scCopy, s0.reg, s0.sub * 2 + 1);
            out += lineBuf;
            s0.reg = static_cast<int>(scCopy);
            s0.sub = 0;
        }
        const bool vecDstDisjointS0S1 = s1IsQ &&
            (d.reg + static_cast<int>(nChunks) <= s0.reg || d.reg >= s0.reg + static_cast<int>(s0Vec ? nChunks : 1u)) &&
            (d.reg + static_cast<int>(nChunks) <= s1.reg || d.reg >= s1.reg + static_cast<int>(s1Vec ? nChunks : 1u));
        for (U32 c = 0u; c < nChunks; ++c) {
            const U32 cm = mOff + c * 4u;
            const int dr = d.reg + static_cast<int>(c);
            if (s1IsQ) {
                const std::string aLo = qChunkOp(s0, s0Vec, false, c, "ud");
                const std::string bLo = qChunkOp(s1, s1Vec, false, c, "ud");
                if (preserveHi) {
                    const std::string aHi = qChunkOp(s0, s0Vec, true, c, "ud");
                    const std::string bHi = qChunkOp(s1, s1Vec, true, c, "ud");
                    // Pure ALU 64-bit add/sub (zero addc/subb/acc0; Tiger Lake 12p1 EU-safe for M0/M4/predication)!
                    if (s1Neg) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sadd (4|M%u) r%u.0<1>:ud %s -%s\n"
                                      "%snot (4|M%u) r%u.0<1>:ud %s\n"
                                      "%sor (4|M%u) r%u.4<1>:ud r%u.0<4;4,1>:ud %s\n"
                                      "%sand (4|M%u) r%u.4<1>:ud r%u.4<4;4,1>:ud r%u.0<4;4,1>:ud\n"
                                      "%sand (4|M%u) r%u.0<1>:ud r%u.0<4;4,1>:ud %s\n"
                                      "%sor (4|M%u) r%u.4<1>:ud r%u.4<4;4,1>:ud r%u.0<4;4,1>:ud\n"
                                      "%sshr (4|M%u) r%u.4<1>:ud r%u.4<4;4,1>:ud 31:uw\n"
                                      "%sadd (4|M%u) r%u.0<1>:ud %s -%s\n"
                                      "%sadd (4|M%u) r%u.0<1>:ud r%u.0<4;4,1>:ud -r%u.4<4;4,1>:ud\n"
                                      "%smov (4|M%u) r%d.0<2>:ud r%u.0<4;4,1>:ud\n"
                                      "%smov (4|M%u) r%d.1<2>:ud r%u.0<4;4,1>:ud\n",
                                      prefix.c_str(), cm, scQ, aLo.c_str(), bLo.c_str(),
                                      prefix.c_str(), cm, scQ2, aLo.c_str(),
                                      prefix.c_str(), cm, scQ, scQ2, bLo.c_str(),
                                      prefix.c_str(), cm, scQ, scQ, scQ,
                                      prefix.c_str(), cm, scQ2, scQ2, bLo.c_str(),
                                      prefix.c_str(), cm, scQ, scQ, scQ2,
                                      prefix.c_str(), cm, scQ, scQ,
                                      prefix.c_str(), cm, scQ2, aHi.c_str(), bHi.c_str(),
                                      prefix.c_str(), cm, scQ2, scQ2, scQ,
                                      prefix.c_str(), cm, dr, scQ,
                                      prefix.c_str(), cm, dr, scQ2);
                    } else if (vecDstDisjointS0S1) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sadd (4|M%u) r%d.0<2>:ud %s %s\n"
                                      "%snot (4|M%u) r%u.4<1>:ud r%d.0<8;4,2>:ud\n"
                                      "%sor (4|M%u) r%u.0<1>:ud %s %s\n"
                                      "%sand (4|M%u) r%u.4<1>:ud r%u.4<4;4,1>:ud r%u.0<4;4,1>:ud\n"
                                      "%sand (4|M%u) r%u.0<1>:ud %s %s\n"
                                      "%sor (4|M%u) r%u.4<1>:ud r%u.4<4;4,1>:ud r%u.0<4;4,1>:ud\n"
                                      "%sshr (4|M%u) r%u.4<1>:ud r%u.4<4;4,1>:ud 31:uw\n"
                                      "%sadd (4|M%u) r%u.0<1>:ud %s %s\n"
                                      "%sadd (4|M%u) r%d.1<2>:ud r%u.0<4;4,1>:ud r%u.4<4;4,1>:ud\n",
                                      prefix.c_str(), cm, dr, aLo.c_str(), bLo.c_str(),
                                      prefix.c_str(), cm, scQ, dr,
                                      prefix.c_str(), cm, scQ2, aLo.c_str(), bLo.c_str(),
                                      prefix.c_str(), cm, scQ, scQ, scQ2,
                                      prefix.c_str(), cm, scQ2, aLo.c_str(), bLo.c_str(),
                                      prefix.c_str(), cm, scQ, scQ, scQ2,
                                      prefix.c_str(), cm, scQ, scQ,
                                      prefix.c_str(), cm, scQ2, aHi.c_str(), bHi.c_str(),
                                      prefix.c_str(), cm, dr, scQ2, scQ);
                    } else {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%sadd (4|M%u) r%u.0<1>:ud %s %s\n"
                                      "%snot (4|M%u) r%u.4<1>:ud r%u.0<4;4,1>:ud\n"
                                      "%sor (4|M%u) r%u.0<1>:ud %s %s\n"
                                      "%sand (4|M%u) r%u.4<1>:ud r%u.4<4;4,1>:ud r%u.0<4;4,1>:ud\n"
                                      "%sand (4|M%u) r%u.0<1>:ud %s %s\n"
                                      "%sor (4|M%u) r%u.4<1>:ud r%u.4<4;4,1>:ud r%u.0<4;4,1>:ud\n"
                                      "%sshr (4|M%u) r%u.4<1>:ud r%u.4<4;4,1>:ud 31:uw\n"
                                      "%sadd (4|M%u) r%u.0<1>:ud %s %s\n"
                                      "%sadd (4|M%u) r%u.0<1>:ud r%u.0<4;4,1>:ud r%u.4<4;4,1>:ud\n"
                                      "%smov (4|M%u) r%d.0<2>:ud r%u.0<4;4,1>:ud\n"
                                      "%smov (4|M%u) r%d.1<2>:ud r%u.0<4;4,1>:ud\n",
                                      prefix.c_str(), cm, scQ, aLo.c_str(), bLo.c_str(),
                                      prefix.c_str(), cm, scQ, scQ,
                                      prefix.c_str(), cm, scQ2, aLo.c_str(), bLo.c_str(),
                                      prefix.c_str(), cm, scQ, scQ, scQ2,
                                      prefix.c_str(), cm, scQ2, aLo.c_str(), bLo.c_str(),
                                      prefix.c_str(), cm, scQ, scQ, scQ2,
                                      prefix.c_str(), cm, scQ, scQ,
                                      prefix.c_str(), cm, scQ2, aHi.c_str(), bHi.c_str(),
                                      prefix.c_str(), cm, scQ2, scQ2, scQ,
                                      prefix.c_str(), cm, dr, scQ,
                                      prefix.c_str(), cm, dr, scQ2);
                    }
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%sadd (4|M%u) r%d.0<2>:ud %s %s%s\n"
                                  "%smov (4|M%u) r%d.1<2>:ud 0:ud\n",
                                  prefix.c_str(), cm, dr, aLo.c_str(), s1Neg ? "-" : "", bLo.c_str(),
                                  prefix.c_str(), cm, dr);
                }
            } else if (s1IsNarrow) {
                const std::string s1Ty = (preserveHi && coerceNarrowUnsigned) ? ((s1.type == "w" || s1.type == "uw") ? "uw" : "ud") : s1.type;
                const std::string aLo = qChunkOp(s0, s0Vec, false, c, "ud");
                const std::string bOp = narrowChunkOp(s1.reg, s1.sub, s1Ty, s1Bc, c);
                if (preserveHi) {
                    const std::string aHi = qChunkOp(s0, s0Vec, true, c, "ud");
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%sadd (4|M%u) r%d.0<2>:ud %s %s%s\n"
                                  "%smov (4|M%u) r%d.1<2>:ud %s\n",
                                  prefix.c_str(), cm, dr, aLo.c_str(), s1Neg ? "-" : "", bOp.c_str(),
                                  prefix.c_str(), cm, dr, aHi.c_str());
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%sadd (4|M%u) r%d.0<2>:ud %s %s%s\n"
                                  "%smov (4|M%u) r%d.1<2>:ud 0:ud\n",
                                  prefix.c_str(), cm, dr, aLo.c_str(), s1Neg ? "-" : "", bOp.c_str(),
                                  prefix.c_str(), cm, dr);
                }
            } else {
                const bool useUnsigned = (preserveHi && immVal >= 0);
                const char *lTy = useUnsigned ? "ud" : "d";
                const std::string aLo = qChunkOp(s0, s0Vec, false, c, lTy);
                std::string immTok = ops[2];
                if (preserveHi) {
                    char ibuf[40];
                    if (immVal >= 0) std::snprintf(ibuf, sizeof(ibuf), "%u:ud", static_cast<U32>(immVal));
                    else             std::snprintf(ibuf, sizeof(ibuf), "%lld:d", immVal);
                    immTok = ibuf;
                }
                if (preserveHi) {
                    const std::string aHi = qChunkOp(s0, s0Vec, true, c, "ud");
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%sadd (4|M%u) r%d.0<2>:%s %s %s\n"
                                  "%smov (4|M%u) r%d.1<2>:ud %s\n",
                                  prefix.c_str(), cm, dr, lTy, aLo.c_str(), immTok.c_str(),
                                  prefix.c_str(), cm, dr, aHi.c_str());
                } else {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%sadd (4|M%u) r%d.0<2>:d %s %s\n"
                                  "%smov (4|M%u) r%d.1<2>:ud 0:ud\n",
                                  prefix.c_str(), cm, dr, aLo.c_str(), immTok.c_str(),
                                  prefix.c_str(), cm, dr);
                }
            }
            out += lineBuf;
        }
        return true;
    }
    return false;
}

// Wave 118b: On Tiger Lake 12p1, split SIMD16 upper-half (16|M16) float unary math.*
// (e.g. CoreImage CILanczosScaleTransform SIMD32 linear_to_srgb math.inv/log/exp) into two
// legal SIMD8 halves (8|M16) + (8|M24) with zero extra scratch registers!
inline bool emitSplitM16UnaryMath(const std::string &prefix, const std::string &op,
                                  const std::string &flagMod, const std::string &dstOp,
                                  const std::string &srcOp, std::string &out) {
    if (!flagMod.empty()) return false;
    if (dstOp.find(":f") == std::string::npos || srcOp.find(":f") == std::string::npos) return false;
    const bool dstSat = (dstOp.rfind("(sat)", 0) == 0);
    const std::string dstBare = dstSat ? dstOp.substr(5) : dstOp;
    GenReg dR;
    if (!parseGenReg(dstBare, dR) || dR.reg < 0 || dR.sub != 0 || dR.reg + 1 >= 128) return false;
    // Parse optional (abs)/- prefix on srcOp
    std::string sMod, sBare = srcOp;
    if (sBare.rfind("-(abs)", 0) == 0) { sMod = "-(abs)"; sBare = sBare.substr(6); }
    else if (sBare.rfind("(abs)", 0) == 0) { sMod = "(abs)"; sBare = sBare.substr(5); }
    else if (!sBare.empty() && sBare[0] == '-') { sMod = "-"; sBare = sBare.substr(1); }
    GenReg sR;
    if (!parseGenReg(sBare, sR) || sR.reg < 0) return false;
    const bool sBc = (sR.region == "<0;1,0>");
    if (!sBc && (sR.sub != 0 || sR.reg + 1 >= 128)) return false;
    const std::string s0Str = srcOp;
    const std::string s1Str = sBc
        ? srcOp
        : (sMod + "r" + std::to_string(sR.reg + 1) + ".0" + sR.region + ":f");
    const std::string d0Str = (dstSat ? "(sat)" : "") + std::string("r") + std::to_string(dR.reg) + ".0" + dR.region + ":f";
    const std::string d1Str = (dstSat ? "(sat)" : "") + std::string("r") + std::to_string(dR.reg + 1) + ".0" + dR.region + ":f";
    char buf[512];
    std::snprintf(buf, sizeof(buf),
                  "%s%s (8|M16) %s %s\n"
                  "%s%s (8|M24) %s %s\n",
                  prefix.c_str(), op.c_str(), d0Str.c_str(), s0Str.c_str(),
                  prefix.c_str(), op.c_str(), d1Str.c_str(), s1Str.c_str());
    out += buf;
    return true;
}

// Unified Tiger Lake 12p1 exact 32x32->32 integer multiply lowering for Compute & Render:
// handles (1|M0), (2|M0), (4|M*), (8|M*), and (16|M*) (split into two 8-lane halves for Gen12LP D*UW legality)
// with either a :d/:ud register (with optional unary '-') or a 32-bit :d/:ud immediate as src1.
inline bool lowerInt32Mul(const std::string &prefix, const std::string &execSize,
                          const std::string &flagMod, const std::vector<std::string> &ops,
                          const bool usedReg[128], U32 prefScalar, U32 prefVec,
                          U32 avoidLo, U32 avoidHi, std::string &out) {
    if (!flagMod.empty() || ops.size() != 3) return false;
    U32 w = 0u, mOff = 0u;
    if (!parseExecSize(execSize, w, mOff)) return false;
    if (w != 1u && w != 2u && w != 4u && w != 8u && w != 16u) return false;
    if ((w == 1u || w == 2u) && mOff != 0u) return false;
    if (w == 8u && (mOff & 7u) != 0u) return false;
    if (w == 16u && mOff != 0u && mOff != 16u) return false;
    GenReg d, s0, s1;
    const bool s0Neg = (ops[1].size() > 1u && ops[1][0] == '-' && ops[1][1] == 'r');
    const bool s1Neg = (ops[2].size() > 1u && ops[2][0] == '-' && ops[2][1] == 'r');
    const std::string s0Tok = s0Neg ? ops[1].substr(1) : ops[1];
    const std::string s1Tok = s1Neg ? ops[2].substr(1) : ops[2];
    if (!parseGenReg(ops[0], d) || !parseGenReg(s0Tok, s0)) return false;
    const bool dstWord = (d.type == "w" || d.type == "uw");
    if (!dstWord && d.type != "d" && d.type != "ud") return false;
    if (s0.type != "d" && s0.type != "ud") return false;
    const bool s1Reg = parseGenReg(s1Tok, s1);
    long long imm64 = 0;
    const bool s1Imm = (!s1Reg && !s1Neg && parseImmInt(ops[2], imm64) &&
                        (ops[2].find(":d") != std::string::npos || ops[2].find(":ud") != std::string::npos));
    if (s1Reg && s1.type != "d" && s1.type != "ud") return false;
    if (!s1Reg && !s1Imm) return false;
    const bool flipSign = (s0Neg != s1Neg);

    char lineBuf[640];
    // Wave 44+51: Low-16-bit result of 32x32 multiply is bit-exact via 16x16 multiply of the low words:
    // (A * B) mod 2^16 == ((A mod 2^16) * (B mod 2^16)) mod 2^16 — single native Gen12p1 op, zero scratch!
    if (dstWord) {
        const char *wTy = (d.type == "uw") ? "uw" : "w";
        if (w == 1u) {
            if (d.sub < 0 || d.sub >= 16 || s0.sub < 0 || s0.sub >= 8) return false;
            if (s1Reg) {
                if (s1.sub < 0 || s1.sub >= 8) return false;
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smul (1|M0) r%d.%d%s:%s r%d.%d<0;1,0>:%s r%d.%d<0;1,0>:%s\n",
                              prefix.c_str(), d.reg, d.sub, d.region.c_str(), wTy,
                              s0.reg, s0.sub * 2, wTy, s1.reg, s1.sub * 2, wTy);
            } else {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smul (1|M0) r%d.%d%s:%s r%d.%d<0;1,0>:%s %u:uw\n",
                              prefix.c_str(), d.reg, d.sub, d.region.c_str(), wTy,
                              s0.reg, s0.sub * 2, wTy, static_cast<U32>(imm64) & 0xFFFFu);
            }
            out += lineBuf;
            if (flipSign) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (1|M0) r%d.%d%s:%s -r%d.%d<0;1,0>:%s\n",
                              prefix.c_str(), d.reg, d.sub, d.region.c_str(), wTy, d.reg, d.sub, wTy);
                out += lineBuf;
            }
            return true;
        }
        if ((w == 2u || w == 4u || w == 8u || w == 16u) && d.sub == 0 && (d.region == "<1>" || d.region == "<2>")) {
            const U32 laneW = (w == 2u) ? 2u : ((w == 4u) ? 4u : 8u);
            const char *fullStr = (w == 2u) ? "<2;2,1>" : ((w == 4u) ? "<4;4,1>" : "<8;8,1>");
            const char *wordStr = (w == 2u) ? "<4;2,2>" : ((w == 4u) ? "<8;4,2>" : "<16;8,2>");
            const bool s0Bc = (s0.region == "<0;1,0>");
            const bool s0Vec = (!s0Bc && s0.sub == 0 &&
                                (s0.region == fullStr || ((w == 2u || w == 4u) && (s0.region == "<4;4,1>" || s0.region == "<8;8,1>"))));
            const bool s1Bc = (s1Reg && s1.region == "<0;1,0>");
            const bool s1Vec = (s1Reg && !s1Bc && s1.sub == 0 &&
                                (s1.region == fullStr || ((w == 2u || w == 4u) && (s1.region == "<4;4,1>" || s1.region == "<8;8,1>"))));
            if ((!s0Bc && !s0Vec) || (s1Reg && !s1Bc && !s1Vec)) return false;
            const U32 nHalves = (w == 16u) ? 2u : 1u;
            const bool packed = (d.region == "<1>");
            for (U32 h = 0u; h < nHalves; ++h) {
                const int dr = packed ? d.reg : (d.reg + static_cast<int>(h));
                const int dSub = packed ? static_cast<int>(h * 8u) : 0;
                const std::string aOp = s0Bc
                    ? ("r" + std::to_string(s0.reg) + "." + std::to_string(s0.sub * 2) + "<0;1,0>:" + wTy)
                    : ("r" + std::to_string(s0.reg + static_cast<int>(h)) + ".0" + wordStr + ":" + wTy);
                std::string bOp;
                if (s1Reg) {
                    bOp = s1Bc
                        ? ("r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub * 2) + "<0;1,0>:" + wTy)
                        : ("r" + std::to_string(s1.reg + static_cast<int>(h)) + ".0" + wordStr + ":" + wTy);
                } else {
                    bOp = std::to_string(static_cast<U32>(imm64) & 0xFFFFu) + ":uw";
                }
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smul (%u|M%u) r%d.%d%s:%s %s %s\n",
                              prefix.c_str(), laneW, mOff + h * 8u, dr, dSub, d.region.c_str(), wTy,
                              aOp.c_str(), bOp.c_str());
                out += lineBuf;
                if (flipSign) {
                    const char *negRgn = packed ? fullStr : wordStr;
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%smov (%u|M%u) r%d.%d%s:%s -r%d.%d%s:%s\n",
                                  prefix.c_str(), laneW, mOff + h * 8u, dr, dSub, d.region.c_str(), wTy,
                                  dr, dSub, negRgn, wTy);
                    out += lineBuf;
                }
            }
            return true;
        }
        return false;
    }
    if (w == 1u) {
        if (d.sub < 0 || d.sub >= 8 || s0.sub < 0 || s0.sub >= 8) return false;
        if (s1Reg && (s1.sub < 0 || s1.sub >= 8)) return false;
        auto emitFlipScalar = [&]() {
            if (flipSign) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (1|M0) r%d.%d<1>:d -r%d.%d<0;1,0>:d\n",
                              prefix.c_str(), d.reg, d.sub, d.reg, d.sub);
                out += lineBuf;
            }
        };
        if (s1Imm) {
            const U32 uv = static_cast<U32>(imm64);
            const U32 lo16 = uv & 0xFFFFu, hi16 = (uv >> 16) & 0xFFFFu;
            if (hi16 == 0u) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smul (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud %u:uw\n",
                              prefix.c_str(), d.reg, d.sub, s0.reg, s0.sub, lo16);
                out += lineBuf;
                emitFlipScalar();
                return true;
            }
            const U32 sc = pickFreeGrfBlock(usedReg, 1u, prefScalar, avoidLo, avoidHi);
            if (!sc) {
                if (d.reg == s0.reg && d.sub == s0.sub) return false;
                // Gen12p1 PRM: acc0 is ONLY legal in src0 (NEVER src1!) of 2-src ALU ops!
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smul (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:uw %u:uw\n"
                              "%sshl (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud 16:uw\n"
                              "%smul (1|M0) acc0.0<1>:ud r%d.%d<0;1,0>:ud %u:uw\n"
                              "%sadd (1|M0) r%d.%d<1>:ud acc0.0<0;1,0>:ud r%d.%d<0;1,0>:ud\n",
                              prefix.c_str(), d.reg, d.sub, s0.reg, s0.sub * 2, hi16,
                              prefix.c_str(), d.reg, d.sub, d.reg, d.sub,
                              prefix.c_str(), s0.reg, s0.sub, lo16,
                              prefix.c_str(), d.reg, d.sub, d.reg, d.sub);
                out += lineBuf;
                emitFlipScalar();
                return true;
            }
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smul (1|M0) r%u.0<1>:ud r%d.%d<0;1,0>:uw %u:uw\n"
                          "%sshl (1|M0) r%u.0<1>:ud r%u.0<0;1,0>:ud 16:uw\n"
                          "%smul (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud %u:uw\n"
                          "%sadd (1|M0) r%d.%d<1>:ud r%u.1<0;1,0>:ud r%u.0<0;1,0>:ud\n",
                          prefix.c_str(), sc, s0.reg, s0.sub * 2, hi16,
                          prefix.c_str(), sc, sc,
                          prefix.c_str(), sc, s0.reg, s0.sub, lo16,
                          prefix.c_str(), d.reg, d.sub, sc, sc);
            out += lineBuf;
            emitFlipScalar();
            return true;
        }
        const U32 sc = pickFreeGrfBlock(usedReg, 1u, prefScalar, avoidLo, avoidHi);
        if (!sc) {
            if ((d.reg == s0.reg && d.sub == s0.sub) || (d.reg == s1.reg && d.sub == s1.sub)) return false;
            // Wave 118d: Exact 32x32->32 scalar multiply with ZERO scratch GRFs and ZERO acc0 via native Gen12 integer mad!
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smul (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:uw r%d.%d<0;1,0>:uw\n"
                          "%smad (1|M0) r%d.%d<1>:ud r%d.%d<0;0>:ud r%d.%d<0;0>:uw r%d.%d<0>:uw\n"
                          "%sshl (1|M0) r%d.%d<1>:ud r%d.%d<0;1,0>:ud 16:uw\n"
                          "%smad (1|M0) r%d.%d<1>:ud r%d.%d<0;0>:ud r%d.%d<0;0>:uw r%d.%d<0>:uw\n",
                          prefix.c_str(), d.reg, d.sub, s0.reg, s0.sub * 2, s1.reg, s1.sub * 2 + 1,
                          prefix.c_str(), d.reg, d.sub, d.reg, d.sub, s0.reg, s0.sub * 2 + 1, s1.reg, s1.sub * 2,
                          prefix.c_str(), d.reg, d.sub, d.reg, d.sub,
                          prefix.c_str(), d.reg, d.sub, d.reg, d.sub, s0.reg, s0.sub * 2, s1.reg, s1.sub * 2);
            out += lineBuf;
            emitFlipScalar();
            return true;
        }
        std::snprintf(lineBuf, sizeof(lineBuf),
                      "%smul (1|M0) r%u.0<1>:ud r%d.%d<0;1,0>:uw r%d.%d<0;1,0>:uw\n"
                      "%sshl (1|M0) r%u.0<1>:ud r%u.0<0;1,0>:ud 16:uw\n"
                      "%smul (1|M0) r%u.1<1>:ud r%d.%d<0;1,0>:ud r%d.%d<0;1,0>:uw\n"
                      "%sadd (1|M0) r%d.%d<1>:ud r%u.1<0;1,0>:ud r%u.0<0;1,0>:ud\n",
                      prefix.c_str(), sc, s0.reg, s0.sub * 2, s1.reg, s1.sub * 2 + 1,
                      prefix.c_str(), sc, sc,
                      prefix.c_str(), sc, s0.reg, s0.sub, s1.reg, s1.sub * 2,
                      prefix.c_str(), d.reg, d.sub, sc, sc);
        out += lineBuf;
        emitFlipScalar();
        return true;
    }

    if ((d.sub != 0 && !(w == 4u && d.sub == 4)) || d.region != "<1>") return false;
    const U32 laneW = (w == 2u) ? 2u : ((w == 4u) ? 4u : 8u);
    const char *fullStr = (w == 2u) ? "<2;2,1>" : ((w == 4u) ? "<4;4,1>" : "<8;8,1>");
    const char *wordStr = (w == 2u) ? "<4;2,2>" : ((w == 4u) ? "<8;4,2>" : "<16;8,2>");
    const bool s0Bc = (s0.region == "<0;1,0>");
    const bool s0Vec = (!s0Bc && (s0.sub == 0 || (w == 4u && s0.sub == 4)) &&
                        (s0.region == fullStr || ((w == 2u || w == 4u) && (s0.region == "<4;4,1>" || s0.region == "<8;8,1>"))));
    if (!s0Bc && !s0Vec) return false;
    const bool s1Bc = (s1Reg && s1.region == "<0;1,0>");
    const bool s1Vec = (s1Reg && !s1Bc && (s1.sub == 0 || (w == 4u && s1.sub == 4)) &&
                        (s1.region == fullStr || ((w == 2u || w == 4u) && (s1.region == "<4;4,1>" || s1.region == "<8;8,1>"))));
    if (s1Reg && !s1Bc && !s1Vec) return false;

    const U32 nHalves = (w == 16u) ? 2u : 1u;
    const U32 uv = s1Imm ? static_cast<U32>(imm64) : 0u;
    const U32 lo16 = uv & 0xFFFFu, hi16 = (uv >> 16) & 0xFFFFu;
    if (s1Imm && hi16 == 0u) {
        for (U32 h = 0u; h < nHalves; ++h) {
            const std::string s0Full = s0Bc
                ? ("r" + std::to_string(s0.reg) + "." + std::to_string(s0.sub) + "<0;1,0>:ud")
                : ("r" + std::to_string(s0.reg + static_cast<int>(h)) + "." + std::to_string(s0.sub) + fullStr + ":ud");
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smul (%u|M%u) r%d.%d<1>:ud %s %u:uw\n",
                          prefix.c_str(), laneW, mOff + h * 8u, d.reg + static_cast<int>(h), d.sub, s0Full.c_str(), lo16);
            out += lineBuf;
            if (flipSign) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov (%u|M%u) r%d.%d<1>:d -r%d.%d%s:d\n",
                              prefix.c_str(), laneW, mOff + h * 8u, d.reg + static_cast<int>(h), d.sub,
                              d.reg + static_cast<int>(h), d.sub, fullStr);
                out += lineBuf;
            }
        }
        return true;
    }
    const U32 sc = pickFreeGrfBlock(usedReg, 2u, prefVec, avoidLo, avoidHi);
    const U32 sc1 = sc ? 0u : pickFreeGrfBlock(usedReg, 1u, prefVec, avoidLo, avoidHi);
    const bool dstSafeInPlace = (!sc && !sc1 && d.sub == 0 &&
        (d.reg + static_cast<int>(nHalves) <= s0.reg || d.reg >= s0.reg + static_cast<int>(s0Bc ? 1u : nHalves)) &&
        (!s1Reg || d.reg + static_cast<int>(nHalves) <= s1.reg || d.reg >= s1.reg + static_cast<int>(s1Bc ? 1u : nHalves)));
    if (!sc && !sc1 && !dstSafeInPlace) return false;
    for (U32 h = 0u; h < nHalves; ++h) {
        const U32 hm = mOff + h * 8u;
        const std::string aLo = s0Bc
            ? ("r" + std::to_string(s0.reg) + "." + std::to_string(s0.sub * 2) + "<0;1,0>:uw")
            : ("r" + std::to_string(s0.reg + static_cast<int>(h)) + "." + std::to_string(s0.sub * 2) + wordStr + ":uw");
        const std::string aFull = s0Bc
            ? ("r" + std::to_string(s0.reg) + "." + std::to_string(s0.sub) + "<0;1,0>:ud")
            : ("r" + std::to_string(s0.reg + static_cast<int>(h)) + "." + std::to_string(s0.sub) + fullStr + ":ud");
        std::string bLo, bHi;
        if (s1Imm) {
            bLo = std::to_string(lo16) + ":uw";
            bHi = std::to_string(hi16) + ":uw";
        } else {
            bLo = s1Bc ? ("r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub * 2) + "<0;1,0>:uw")
                       : ("r" + std::to_string(s1.reg + static_cast<int>(h)) + "." + std::to_string(s1.sub * 2) + wordStr + ":uw");
            bHi = s1Bc ? ("r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub * 2 + 1) + "<0;1,0>:uw")
                       : ("r" + std::to_string(s1.reg + static_cast<int>(h)) + "." + std::to_string(s1.sub * 2 + 1) + wordStr + ":uw");
        }
        if (sc) {
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smul (%u|M%u) r%u.0<1>:ud %s %s\n"
                          "%sshl (%u|M%u) r%u.0<1>:ud r%u.0%s:ud 16:uw\n"
                          "%smul (%u|M%u) r%u.0<1>:ud %s %s\n"
                          "%sadd (%u|M%u) r%d.%d<1>:ud r%u.0%s:ud r%u.0%s:ud\n",
                          prefix.c_str(), laneW, hm, sc, aLo.c_str(), bHi.c_str(),
                          prefix.c_str(), laneW, hm, sc, sc, fullStr,
                          prefix.c_str(), laneW, hm, sc + 1u, aFull.c_str(), bLo.c_str(),
                          prefix.c_str(), laneW, hm, d.reg + static_cast<int>(h), d.sub, sc + 1u, fullStr, sc, fullStr);
        } else {
            // 1-free-GRF or 0-free-GRF (non-aliasing dst) fallback using acc0 in src0 (Gen12p1 PRM legal)!
            const U32 tReg = sc1 ? sc1 : static_cast<U32>(d.reg + static_cast<int>(h));
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smul (%u|M%u) r%u.0<1>:ud %s %s\n"
                          "%sshl (%u|M%u) r%u.0<1>:ud r%u.0%s:ud 16:uw\n"
                          "%smul (%u|M%u) acc0.0<1>:ud %s %s\n"
                          "%sadd (%u|M%u) r%d.%d<1>:ud acc0.0%s:ud r%u.0%s:ud\n",
                          prefix.c_str(), laneW, hm, tReg, aLo.c_str(), bHi.c_str(),
                          prefix.c_str(), laneW, hm, tReg, tReg, fullStr,
                          prefix.c_str(), laneW, hm, aFull.c_str(), bLo.c_str(),
                          prefix.c_str(), laneW, hm, d.reg + static_cast<int>(h), d.sub, fullStr, tReg, fullStr);
        }
        out += lineBuf;
        if (flipSign) {
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smov (%u|M%u) r%d.%d<1>:d -r%d.%d%s:d\n",
                          prefix.c_str(), laneW, hm, d.reg + static_cast<int>(h), d.sub,
                          d.reg + static_cast<int>(h), d.sub, fullStr);
            out += lineBuf;
        }
    }
    return true;
}

// Lower Gen11 horizontal dot products (dp4, dp3, dp2, dph and .sat variants, removed on Gen12LP 12p1)
// for (4|M*), (8|M*), and (16|M*) float32 AOS 4-tuples using 1 scratch GRF.
inline bool lowerDpOp(const std::string &prefix, const std::string &op,
                      const std::string &execSize, const std::string &flagMod,
                      const std::vector<std::string> &ops, const bool usedReg[128],
                      U32 prefScratch, U32 avoidLo, U32 avoidHi, std::string &out,
                      const char *accWrOpt = "") {
    U32 dpKind = 0u; // 2=dp2, 3=dp3, 4=dp4, 5=dph
    bool isSat = false;
    if (op == "dp2" || op == "dp2.sat")      { dpKind = 2u; isSat = (op.size() > 3); }
    else if (op == "dp3" || op == "dp3.sat") { dpKind = 3u; isSat = (op.size() > 3); }
    else if (op == "dp4" || op == "dp4.sat") { dpKind = 4u; isSat = (op.size() > 3); }
    else if (op == "dph" || op == "dph.sat") { dpKind = 5u; isSat = (op.size() > 3); }
    else return false;
    if (ops.size() != 3) return false;
    U32 w = 0u, mOff = 0u;
    if (!parseExecSize(execSize, w, mOff)) return false;
    if (w != 4u && w != 8u && w != 16u) return false;
    if (w == 16u && mOff != 0u && mOff != 16u) return false;
    if (w == 8u && (mOff & 7u) != 0u) return false;
    std::string dstTok = ops[0];
    if (dstTok.rfind("(sat)", 0) == 0) { isSat = true; dstTok = dstTok.substr(5); }
    GenReg d, s0, s1;
    std::string s0Mod, s1Mod;
    auto parseModReg = [](const std::string &tok, std::string &mod, GenReg &r) -> bool {
        size_t p = 0;
        if (p < tok.size() && tok[p] == '-') { mod += '-'; ++p; }
        if (tok.compare(p, 5, "(abs)") == 0) { mod += "(abs)"; p += 5; }
        return parseGenReg(tok.substr(p), r);
    };
    if (!parseGenReg(dstTok, d) || d.type != "f" || d.region != "<1>" || (d.sub != 0 && d.sub != 4)) return false;
    if (!parseModReg(ops[1], s0Mod, s0) || s0.type != "f" || (s0.sub != 0 && s0.sub != 4)) return false;
    if (!parseModReg(ops[2], s1Mod, s1) || s1.type != "f" || (s1.sub != 0 && s1.sub != 4)) return false;
    const bool s0Rep = (s0.region == "<0;4,1>");
    const bool s1Rep = (s1.region == "<0;4,1>");
    const bool s0Vec = (!s0Rep && (s0.region == "<4;4,1>" || s0.region == "<8;8,1>" || s0.region == "<16;8,1>"));
    const bool s1Vec = (!s1Rep && (s1.region == "<4;4,1>" || s1.region == "<8;8,1>" || s1.region == "<16;8,1>"));
    if ((!s0Rep && !s0Vec) || (!s1Rep && !s1Vec)) return false;
    U32 sc = pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi);
    if (!sc && w == 4u && d.reg >= 0 && d.sub == 0 && d.reg != s0.reg && d.reg != s1.reg)
        sc = static_cast<U32>(d.reg);
    if (!sc) return false;
    const U32 nGroups = w / 4u;
    const char *finalAdd = isSat ? "add.sat" : "add";
    char lineBuf[640];
    for (U32 g = 0u; g < nGroups; ++g) {
        const U32 cm = mOff + g * 4u;
        const int dSubTot = d.sub + static_cast<int>(g * 4u);
        const int dReg = d.reg + (dSubTot / 8), dSub = dSubTot % 8;
        const int s0SubTot = s0Rep ? s0.sub : (s0.sub + static_cast<int>(g * 4u));
        const int s0Reg = s0.reg + (s0SubTot / 8), s0Sub = s0SubTot % 8;
        const int s1SubTot = s1Rep ? s1.sub : (s1.sub + static_cast<int>(g * 4u));
        const int s1Reg = s1.reg + (s1SubTot / 8), s1Sub = s1SubTot % 8;
        std::snprintf(lineBuf, sizeof(lineBuf),
                      "(W) mul (4|M0) r%u.0<1>:f %sr%d.%d<4;4,1>:f %sr%d.%d<4;4,1>:f\n",
                      sc, s0Mod.c_str(), s0Reg, s0Sub, s1Mod.c_str(), s1Reg, s1Sub);
        out += lineBuf;
        if (dpKind == 2u) {
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%s%s (4|M%u) %sr%d.%d<1>:f r%u.0<0;1,0>:f r%u.1<0;1,0>:f%s\n",
                          prefix.c_str(), finalAdd, cm, flagMod.c_str(), dReg, dSub, sc, sc, accWrOpt);
            out += lineBuf;
        } else if (dpKind == 3u) {
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "(W) add (1|M0) r%u.0<1>:f r%u.0<0;1,0>:f r%u.1<0;1,0>:f\n"
                          "%s%s (4|M%u) %sr%d.%d<1>:f r%u.0<0;1,0>:f r%u.2<0;1,0>:f%s\n",
                          sc, sc, sc,
                          prefix.c_str(), finalAdd, cm, flagMod.c_str(), dReg, dSub, sc, sc, accWrOpt);
            out += lineBuf;
        } else {
            if (dpKind == 5u) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "(W) mov (1|M0) r%u.3<1>:f %sr%d.%d<0;1,0>:f\n",
                              sc, s1Mod.c_str(), s1Reg, s1Sub + 3);
                out += lineBuf;
            }
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "(W) add (2|M0) r%u.0<1>:f r%u.0<2;2,1>:f r%u.2<2;2,1>:f\n"
                          "%s%s (4|M%u) %sr%d.%d<1>:f r%u.0<0;1,0>:f r%u.1<0;1,0>:f%s\n",
                          sc, sc, sc,
                          prefix.c_str(), finalAdd, cm, flagMod.c_str(), dReg, dSub, sc, sc, accWrOpt);
            out += lineBuf;
        }
    }
    return true;
}

// Lower Gen11 linear evaluation (line / line.sat) and plane equation (pln / pln.sat),
// both removed on Gen12LP 12p1, into Tiger Lake hardware-legal 3-source mad instructions!
inline bool lowerLinePlnOp(const std::string &prefix, const std::string &op,
                           const std::string &execSize, const std::string &flagMod,
                           const std::vector<std::string> &ops, const bool usedReg[128],
                           U32 prefScratch, U32 avoidLo, U32 avoidHi, std::string &out,
                           const char *accWrOpt = "") {
    const bool isLine = (op == "line" || op == "line.sat");
    const bool isPln  = (op == "pln"  || op == "pln.sat");
    if (!isLine && !isPln) return false;
    if (ops.size() != 3) return false;
    bool isSat = (op.find(".sat") != std::string::npos);
    U32 w = 0u, mOff = 0u;
    if (!parseExecSize(execSize, w, mOff)) return false;
    std::string dstTok = ops[0];
    if (dstTok.rfind("(sat)", 0) == 0) { isSat = true; dstTok = dstTok.substr(5); }
    GenReg d, s0, s1;
    std::string s0Mod, s1Mod;
    auto parseModReg = [](const std::string &tok, std::string &mod, GenReg &r) -> bool {
        size_t p = 0;
        if (p < tok.size() && tok[p] == '-') { mod += '-'; ++p; }
        if (tok.compare(p, 5, "(abs)") == 0) { mod += "(abs)"; p += 5; }
        return parseGenReg(tok.substr(p), r);
    };
    if (!parseGenReg(dstTok, d)) return false;
    const bool dstHf = (d.type == "hf");
    if (!dstHf && (d.type != "f" || d.region != "<1>")) return false;
    if (dstHf && (d.region != "<1>" && d.region != "<2>")) return false;
    if (!parseModReg(ops[1], s0Mod, s0) || s0.type != "f" || (s0.sub != 0 && s0.sub != 4)) return false;
    if (!parseModReg(ops[2], s1Mod, s1) || s1.type != "f") return false;
    const char *finalMad = isSat ? "mad.sat" : "mad";
    char lineBuf[640];

    if (isLine) {
        if (dstHf) return false;
        if (w != 4u && w != 8u && w != 16u) return false;
        if (w == 16u && mOff != 0u && mOff != 16u) return false;
        if (w == 8u && (mOff & 7u) != 0u) return false;
        if ((w == 4u && d.sub != 0 && d.sub != 4) || (w >= 8u && d.sub != 0)) return false;
        const bool s0Rep = (s0.region == "<0;4,1>" || s0.region == "<0;1,0>");
        const bool s0Vec = (!s0Rep && (s0.region == "<4;4,1>" || s0.region == "<8;8,1>"));
        if (!s0Rep && !s0Vec) return false;
        const bool s1Bc = (s1.region == "<0;1,0>");
        const bool s1Vec = (!s1Bc && (s1.region == "<4;4,1>" || s1.region == "<8;8,1>" || s1.region == "<16;8,1>"));
        if (!s1Bc && !s1Vec) return false;
        if (s1Vec && s1.sub != 0 && !(w == 4u && s1.sub == 4)) return false;
        if (s0Rep) {
            const U32 nHalves = (w == 16u) ? 2u : 1u;
            const U32 cw = (w == 4u) ? 4u : 8u;
            for (U32 h = 0u; h < nHalves; ++h) {
                const U32 cm = mOff + h * 8u;
                const std::string s1Op = s1Bc
                    ? (s1Mod + "r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub) + "<0;0>:f")
                    : (s1Mod + "r" + std::to_string(s1.reg + static_cast<int>(h)) + "." + std::to_string(s1.sub) +
                       (cw == 4u ? "<4;1>:f" : "<8;1>:f"));
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%s%s (%u|M%u) %sr%d.%d<1>:f %sr%d.%d<0;0>:f %s %sr%d.%d<0>:f%s\n",
                              prefix.c_str(), finalMad, cw, cm, flagMod.c_str(),
                              d.reg + static_cast<int>(h), d.sub,
                              s0Mod.c_str(), s0.reg, s0.sub + 3,
                              s1Op.c_str(),
                              s0Mod.c_str(), s0.reg, s0.sub, accWrOpt);
                out += lineBuf;
            }
            return true;
        }
        const U32 nGroups = w / 4u;
        for (U32 g = 0u; g < nGroups; ++g) {
            const U32 cm = mOff + g * 4u;
            const int dTot = d.sub + static_cast<int>(g * 4u);
            const int s0Tot = s0.sub + static_cast<int>(g * 4u);
            const int s1Tot = s1Bc ? s1.sub : (s1.sub + static_cast<int>(g * 4u));
            const std::string s1Op = s1Bc
                ? (s1Mod + "r" + std::to_string(s1.reg) + "." + std::to_string(s1.sub) + "<0;0>:f")
                : (s1Mod + "r" + std::to_string(s1.reg + s1Tot / 8) + "." + std::to_string(s1Tot % 8) + "<4;1>:f");
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%s%s (4|M%u) %sr%d.%d<1>:f %sr%d.%d<0;0>:f %s %sr%d.%d<0>:f%s\n",
                          prefix.c_str(), finalMad, cm, flagMod.c_str(),
                          d.reg + dTot / 8, dTot % 8,
                          s0Mod.c_str(), s0.reg + s0Tot / 8, (s0Tot % 8) + 3,
                          s1Op.c_str(),
                          s0Mod.c_str(), s0.reg + s0Tot / 8, s0Tot % 8, accWrOpt);
            out += lineBuf;
        }
        return true;
    }

    // pln / pln.sat: SIMD8 (src1 = 2 GRFs x0..7, y0..7) or SIMD16 (src1 = 4 GRFs x0..7, y0..7, x8..15, y8..15)
    if (w != 8u && w != 16u) return false;
    if (w == 16u && mOff != 0u && mOff != 16u) return false;
    if (w == 8u && (mOff & 7u) != 0u) return false;
    if ((!dstHf && d.sub != 0) || (dstHf && d.sub != 0 && !(w == 8u && d.sub == 8))) return false;
    if (s1.sub != 0 || !s1Mod.empty()) return false;
    if (s0.region != "<0;1,0>" && s0.region != "<0;4,1>" && s0.region != "<4;4,1>" &&
        s0.region != "<8;8,1>" && s0.region != "<1;1,0>") return false;
    if (s1.region != "<8;8,1>" && s1.region != "<16;8,1>" && s1.region != "<1;1,0>" &&
        s1.region != "<4;4,1>" && s1.region != "<8;4,1>") return false;
    const U32 nHalves = (w == 16u) ? 2u : 1u;
    const int s1Span = static_cast<int>(nHalves * 2u);
    const int dSpan = (dstHf && d.region == "<1>") ? 1 : static_cast<int>(nHalves);
    if (s1.reg < 0 || s1.reg + s1Span > 128 || d.reg < 0 || d.reg + dSpan > 128)
        return false;
    const U32 freeSc = pickFreeGrfBlock(usedReg, 1u, prefScratch, avoidLo, avoidHi);
    for (U32 h = 0u; h < nHalves; ++h) {
        const int dReg = (dstHf && d.region == "<1>") ? d.reg : (d.reg + static_cast<int>(h));
        const int dSub = (dstHf && d.region == "<1>") ? (d.sub + static_cast<int>(h * 8u)) : d.sub;
        const int xReg = s1.reg + static_cast<int>(h * 2u);
        const int yReg = xReg + 1;
        const U32 hm = mOff + h * 8u;
        if (dstHf) {
            if (!freeSc) return false;
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smad (8|M%u) r%u.0<1>:f %sr%d.%d<0;0>:f r%d.0<8;1>:f %sr%d.%d<0>:f\n"
                          "%s%s (8|M%u) r%u.0<1>:f r%u.0<8;1>:f r%d.0<8;1>:f %sr%d.%d<0>:f\n"
                          "%smov (8|M%u) %sr%d.%d%s:hf r%u.0<8;8,1>:f%s\n",
                          prefix.c_str(), hm, freeSc,
                          s0Mod.c_str(), s0.reg, s0.sub + 3, xReg, s0Mod.c_str(), s0.reg, s0.sub,
                          prefix.c_str(), finalMad, hm, freeSc, freeSc, yReg, s0Mod.c_str(), s0.reg, s0.sub + 1,
                          prefix.c_str(), hm, flagMod.c_str(), dReg, dSub, d.region.c_str(), freeSc, accWrOpt);
            out += lineBuf;
            continue;
        }
        U32 sc = freeSc;
        if (!sc && dReg != s0.reg && (dReg < s1.reg || dReg >= s1.reg + s1Span))
            sc = static_cast<U32>(dReg);
        if (sc) {
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smad (8|M%u) r%u.0<1>:f %sr%d.%d<0;0>:f r%d.0<8;1>:f %sr%d.%d<0>:f\n"
                          "%s%s (8|M%u) %sr%d.0<1>:f r%u.0<8;1>:f r%d.0<8;1>:f %sr%d.%d<0>:f%s\n",
                          prefix.c_str(), hm, sc,
                          s0Mod.c_str(), s0.reg, s0.sub + 3, xReg, s0Mod.c_str(), s0.reg, s0.sub,
                          prefix.c_str(), finalMad, hm, flagMod.c_str(),
                          dReg, sc, yReg, s0Mod.c_str(), s0.reg, s0.sub + 1, accWrOpt);
        } else if (accWrOpt[0] == '\0') {
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smad (8|M%u) acc0.0<1>:f %sr%d.%d<0;0>:f r%d.0<8;1>:f %sr%d.%d<0>:f\n"
                          "%s%s (8|M%u) %sr%d.0<1>:f acc0.0<8;1>:f r%d.0<8;1>:f %sr%d.%d<0>:f\n",
                          prefix.c_str(), hm,
                          s0Mod.c_str(), s0.reg, s0.sub + 3, xReg, s0Mod.c_str(), s0.reg, s0.sub,
                          prefix.c_str(), finalMad, hm, flagMod.c_str(),
                          dReg, yReg, s0Mod.c_str(), s0.reg, s0.sub + 1);
        } else {
            return false;
        }
        out += lineBuf;
    }
    return true;
}

// Pure deterministic Gen11 disassembly -> Tiger Lake 12p1 assembly translator.
// Optionally reports exact BTI bitmasks (0..7) referenced by compute texture ops:
//   *outTexWriteBtiMask: dc1 Typed Surface Write (msgType 0x0D) / Typed Atomic (0x06/0x07)
//   *outTexReadBtiMask:  smpl Sampler (sfid 0x2) / dc1 Typed Surface Read (msgType 0x05)
inline bool translateGen11ToGen12Asm(const std::string &gen11Asm,
                                     const U32 *curbe, U32 curbeDwords,
                                     U32 threadsPerGroup, U32 groupCountY,
                                     std::string &outGen12Asm,
                                     bool simd16 = false,
                                     const U32 *localR1 = nullptr,
                                     const U32 *localR2 = nullptr,
                                     U32 simdWidth = 0u,
                                     bool rawIndirect = false,
                                     U32 *outTexWriteBtiMask = nullptr,
                                     U32 *outTexReadBtiMask = nullptr,
                                     std::string *outReason = nullptr) {
    outGen12Asm.clear();
    if (outReason) outReason->clear();
    if (outTexWriteBtiMask) *outTexWriteBtiMask = 0u;
    if (outTexReadBtiMask) *outTexReadBtiMask = 0u;
    U32 texWriteMask = 0u, texReadMask = 0u;
    const U32 simd = simdWidth ? simdWidth : (simd16 ? 16u : 8u);
    if (simd != 8u && simd != 16u && simd != 32u) {
        if (outReason) *outReason = "unsupported compute SIMD width";
        return false;
    }
    bool usedReg[128] = {};
    scanUsedGrfs(gen11Asm, usedReg);

    std::string out;
    out.reserve(gen11Asm.size() * 2u + 512u);
    char lineBuf[640];

    // Prologue: when rawIndirect is true, Stage 4 GPGPU_WALKER hardware delivers Apple's exact
    // per-thread local IDs (r1..r3) and rebased cross-thread CURBE directly from UNI_VA!
    if (!rawIndirect) {
        out += "L_IGGT_PROLOGUE:\n";
        if (groupCountY == 1u && threadsPerGroup > 1u && simd == 8u) {
            out += "(W) shl (1|M0) r1.0<1>:ud r0.6<0;1,0>:ud 3:ud\n";
            out += "(W) add (8|M0) r1.0<1>:uw r1.0<0;1,0>:uw 0x76543210:v\n";
            out += "(W) mov (8|M0) r2.0<1>:ud 0:ud\n";
        } else if (localR1 && localR2) {
            out += "(W) mov (8|M0) r1.0<1>:ud 0:ud\n";
            out += "(W) mov (8|M0) r2.0<1>:ud 0:ud\n";
            for (U32 i = 0; i < 8u; ++i) {
                if (localR1[i]) {
                    std::snprintf(lineBuf, sizeof(lineBuf), "(W) mov (1|M0) r1.%u<1>:ud 0x%08x:ud\n", i, localR1[i]);
                    out += lineBuf;
                }
                if (localR2[i]) {
                    std::snprintf(lineBuf, sizeof(lineBuf), "(W) mov (1|M0) r2.%u<1>:ud 0x%08x:ud\n", i, localR2[i]);
                    out += lineBuf;
                }
            }
        } else if (simd == 32u) {
            out += "(W) mov (8|M0) r1.0<1>:uw 0x76543210:v\n";
            out += "(W) add (8|M0) r1.8<1>:uw r1.0<8;8,1>:uw 8:uw\n";
            out += "(W) add (8|M0) r2.0<1>:uw r1.0<8;8,1>:uw 16:uw\n";
            out += "(W) add (8|M0) r2.8<1>:uw r1.8<8;8,1>:uw 16:uw\n";
        } else if (simd == 16u) {
            out += "(W) mov (8|M0) r1.0<1>:uw 0x76543210:v\n";
            out += "(W) add (8|M0) r1.8<1>:uw r1.0<8;8,1>:uw 8:uw\n";
            out += "(W) mov (8|M0) r2.0<1>:ud 0:ud\n";
        } else {
            out += "(W) mov (8|M0) r1.0<1>:uw 0x76543210:v\n";
            out += "(W) mov (8|M0) r2.0<1>:ud 0:ud\n";
        }
        const U32 curbeGrfs = (curbeDwords + 7u) / 8u;
        for (U32 g = 0; g < curbeGrfs; ++g) {
            std::snprintf(lineBuf, sizeof(lineBuf), "(W) mov (8|M0) r%u.0<1>:ud 0:ud\n", 4u + g);
            out += lineBuf;
        }
        for (U32 i = 0; i < curbeDwords; ++i) {
            if (!curbe[i]) continue;
            std::snprintf(lineBuf, sizeof(lineBuf), "(W) mov (1|M0) r%u.%u<1>:ud 0x%08x:ud\n",
                          4u + (i / 8u), i % 8u, curbe[i]);
            out += lineBuf;
        }
    }

    // Track the most recent "mul acc0, A, B_lo:uw" so a following "mach D, A, B"
    // (even across interleaved instructions that do not touch acc0) lowers cleanly
    // into 3 hardware-legal Tiger Lake 12p1 instructions (mul r126 + shl 16 + add).
    const char *data = gen11Asm.data();
    size_t pos = 0u, ls = 0u, le = 0u;
    U32 lineNo = 0u;
    std::vector<std::string> toks;
    std::vector<std::string> ops;
    toks.reserve(12u);
    ops.reserve(8u);
    bool sawEot = false;
    bool hasAccMul = false;
    bool accMulBIsImm = false;
    bool sawInvm = false;
    std::string accMulExec;
    GenReg accMulA = {}, accMulB = {};

    auto rejectComp = [&](const char *why, size_t a, size_t b) -> bool {
        if (outReason) {
            char rb[256];
            const size_t n = (b > a) ? (b - a) : 0u;
            if (n) {
                std::snprintf(rb, sizeof(rb), "L%u: %s [%.*s]", lineNo, why,
                              static_cast<int>(n > 96u ? 96u : n), data + a);
            } else {
                std::snprintf(rb, sizeof(rb), "L%u: %s", lineNo, why);
            }
            *outReason = rb;
        }
        return false;
    };

    while (nextLineRange(gen11Asm, pos, ls, le)) {
        ++lineNo;
        // Strip trailing // comments and surrounding whitespace in-place over [a, b).
        size_t b = findCommentStart(data, ls, le);
        size_t a = ls;
        while (a < b && std::isspace(static_cast<unsigned char>(data[a]))) ++a;
        while (b > a && std::isspace(static_cast<unsigned char>(data[b - 1u]))) --b;
        if (a >= b) continue;

        // Preserve labels verbatim (e.g. "L0:", "L128:").
        if (data[b - 1u] == ':') {
            hasAccMul = false;
            out.append(data + a, b - a);
            out += '\n';
            continue;
        }

        // Extract trailing {opts} block if present (preserving {EOT} and {AccWrEn}).
        bool isEot = false;
        bool hasAccWrEn = false;
        size_t instEnd = b;
        const char *lbPtr = static_cast<const char *>(std::memchr(data + a, '{', b - a));
        if (lbPtr) {
            const size_t lb = static_cast<size_t>(lbPtr - data);
            const char *rbPtr = static_cast<const char *>(std::memchr(data + lb + 1u, '}', b - (lb + 1u)));
            if (!rbPtr) return rejectComp("unclosed instruction options brace", a, b);
            const size_t rb = static_cast<size_t>(rbPtr - data);
            if (rangeContains(data, lb + 1u, rb, "EOT", 3u)) isEot = true;
            if (rangeContains(data, lb + 1u, rb, "AccWrEn", 7u)) hasAccWrEn = true;
            instEnd = lb;
            while (instEnd > a && std::isspace(static_cast<unsigned char>(data[instEnd - 1u]))) --instEnd;
        }
        const char *instOptSuffix =
            (isEot && hasAccWrEn) ? " {AccWrEn,EOT}" :
            (isEot                ? " {EOT}" :
            (hasAccWrEn           ? " {AccWrEn}" : ""));
        const char *accWrSuffix = hasAccWrEn ? " {AccWrEn}" : "";

        splitTokensInto(data, a, instEnd, toks);
        if (toks.size() < 2u) continue;

        // Optional leading predication / (W) prefix (e.g. "(W)", "(f0.0)", "(W&f0.0)", "(!f0.0)").
        std::string prefix;
        size_t idx = 0u;
        if (toks[0].front() == '(' && toks[0].back() == ')') {
            prefix = toks[0] + " ";
            idx = 1u;
        }
        if (idx < toks.size() && toks[idx] == "nop") {
            out += "nop\n";
            continue;
        }
        if (idx + 1u >= toks.size()) return rejectComp("truncated instruction", a, b);

        const std::string &op = toks[idx++];
        // Handle jmpi (which in IGA_GEN11 omits the (1|M0) execSize token: "(W&~f0.1) jmpi L456").
        if (op == "jmpi") {
            hasAccMul = false;
            out += prefix;
            out += "jmpi";
            for (size_t k = idx; k < toks.size(); ++k) { out += ' '; out += toks[k]; }
            out += '\n';
            continue;
        }
        // Lower Gen11 threadgroup barrier wait ("(W) wait n0.0<0;1,0>:ud") -> Gen12p1 "(W) sync.bar null".
        if (op == "wait") {
            hasAccMul = false;
            out += prefix;
            out += "sync.bar null\n";
            continue;
        }
        const std::string &execSize = toks[idx++]; // e.g. "(8|M0)", "(16|M0)", "(16|M16)", "(32|M0)", "(1|M0)"
        // Gate execution width against the dispatch's SIMD width (8 / 16 / 32).
        // Note: Apple's Gen11 compiler legitimately emits (W&fX.Y) sends (16|M0) inside SIMD8
        // kernels to coalesce two 8-lane SLM/HDC reads (wr:1+1 -> rd:2) into a single message!
        const bool isCoalescedSend16 = (simd == 8u && execSize == "(16|M0)" &&
            (op == "send" || op == "sendc" || op == "sends" || op == "sendsc") &&
            prefix.rfind("(W", 0) == 0);
        if (simd < 32u && (execSize.find("(32|") != std::string::npos ||
                           execSize.find("|M16)") != std::string::npos ||
                           execSize.find("|M24)") != std::string::npos))
            return rejectComp("SIMD32 execSize exceeds dispatch SIMD", a, b);
        if (simd < 16u && !isCoalescedSend16 &&
            (execSize.find("(16|") != std::string::npos ||
             execSize.find("|M8)") != std::string::npos))
            return rejectComp("SIMD16 execSize exceeds dispatch SIMD", a, b);
        // Optional flag/conditional modifier e.g. "(eq)f0.0", "(lt)f0.1", or bare csel "(ge)"/"(lt)"
        std::string flagMod;
        if (idx < toks.size() && isCondModToken(toks[idx])) {
            flagMod = toks[idx++] + " ";
        }

        // Remaining tokens are operands (reuse ops string buffers across lines).
        const size_t nOps = toks.size() - idx;
        ops.resize(nOps);
        for (size_t k = 0u; k < nOps; ++k) ops[k].assign(toks[idx + k]);

        // Drop Gen11 control/debug register writes (cr0.0, dbg0.0).
        if (!ops.empty() && (ops[0].rfind("cr0", 0) == 0 || ops[0].rfind("dbg0", 0) == 0)) {
            continue;
        }

        // Lower Gen11 IEEE-754 float division & rsqrt macros (math.invm / math.rsqrtm + madm) -> native math.inv/rsqt.
        if (op == "math.invm" && ops.size() == 3u) {
            std::string dstR, numR, denR, dTy, nTy, denTy, fReg;
            const char *stride = execStrideForMath(execSize);
            if (!stripMathMacroOperand(ops[0], "1", dstR, dTy) ||
                !stripMathMacroOperand(ops[1], stride, numR, nTy) ||
                !stripMathMacroOperand(ops[2], stride, denR, denTy) ||
                dTy != nTy || dTy != denTy || !extractEoFlagReg(flagMod, fReg))
                return rejectComp("unsupported math.invm operands", a, b);
            const U32 need = mathScratchGrfCount(execSize, dTy == "hf");
            U32 sc = pickFreeGrfBlock(usedReg, need, 122u);
            if (!sc) canReuseDstAsMathScratch(dstR, numR, need, sc);
            if (!sc) return rejectComp("no free scratch GRF for math.invm", a, b);
            const bool isSimd32 = (execSize.rfind("(32|", 0) == 0) && (fReg[3] == '0');
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smath.inv %s r%u.0<1>:%s %s\n"
                          "%smul %s %s %s r%u.0<%s>:%s\n"
                          "(W) mov (1|M0) %s<1>:%s %s\n",
                          prefix.c_str(), execSize.c_str(), sc, dTy.c_str(), denR.c_str(),
                          prefix.c_str(), execSize.c_str(), dstR.c_str(), numR.c_str(), sc, stride, dTy.c_str(),
                          fReg.c_str(), isSimd32 ? "ud" : "uw", isSimd32 ? "0xFFFFFFFF:ud" : "0xFFFF:uw");
            out += lineBuf;
            sawInvm = true;
            continue;
        }
        if (op == "math.rsqrtm" && ops.size() == 2u) {
            std::string dstR, srcR, dTy, sTy, fReg;
            const char *stride = execStrideForMath(execSize);
            if (!stripMathMacroOperand(ops[0], "1", dstR, dTy) ||
                !stripMathMacroOperand(ops[1], stride, srcR, sTy) ||
                dTy != sTy || !extractEoFlagReg(flagMod, fReg))
                return rejectComp("unsupported math.rsqrtm operands", a, b);
            const bool isSimd32 = (execSize.rfind("(32|", 0) == 0) && (fReg[3] == '0');
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smath.rsqt %s %s %s\n"
                          "(W) mov (1|M0) %s<1>:%s %s\n",
                          prefix.c_str(), execSize.c_str(), dstR.c_str(), srcR.c_str(),
                          fReg.c_str(), isSimd32 ? "ud" : "uw", isSimd32 ? "0xFFFFFFFF:ud" : "0xFFFF:uw");
            out += lineBuf;
            sawInvm = true;
            continue;
        }
        if (op == "madm") {
            if (!sawInvm) return rejectComp("madm without preceding math.invm/rsqrtm", a, b);
            out += "nop\n";
            continue;
        }

        // Complete lowering of Apple's Gen11 (mul acc0, mach) 32x32->32 multiply idiom!
        // acc0 already holds (A * B_lo16) from the preceding mul acc0 instruction.
        if (op == "mach") {
            if (!hasAccMul || ops.size() != 3u || !flagMod.empty() || execSize != accMulExec)
                return rejectComp("mach without matching mul acc0", a, b);
            GenReg d, sa, sb;
            long long immB = 0;
            if (!parseGenReg(ops[0], d) || !parseGenReg(ops[1], sa) ||
                sa.reg != accMulA.reg || sa.sub != accMulA.sub)
                return rejectComp("mach operand mismatch", a, b);
            std::string bHiReg;
            if (accMulBIsImm) {
                if (!parseImmInt(ops[2], immB)) return rejectComp("mach imm mismatch", a, b);
                bHiReg = std::to_string((static_cast<U32>(immB) >> 16) & 0xFFFFu) + ":uw";
            } else {
                if (!parseGenReg(ops[2], sb) || sb.reg != accMulB.reg)
                    return rejectComp("mach src1 mismatch", a, b);
                bHiReg = (sb.region == "<0;1,0>")
                    ? ("r" + std::to_string(sb.reg) + "." + std::to_string(sb.sub * 2 + 1) + "<0;1,0>:uw")
                    : ("r" + std::to_string(sb.reg) + "." + std::to_string(sb.sub * 2 + 1) + "<16;8,2>:uw");
            }
            U32 scMach = pickFreeGrfBlock(usedReg, mathScratchGrfCount(execSize, false), 122u);
            if (!scMach && d.reg >= 0 && d.sub == 0 && d.reg != sa.reg && (accMulBIsImm || d.reg != sb.reg))
                scMach = static_cast<U32>(d.reg);
            if (!scMach) return rejectComp("no free scratch GRF for mach", a, b);
            const char *mStride = execStrideForMath(execSize);
            const std::string aLoReg = (sa.region == "<0;1,0>")
                ? ("r" + std::to_string(sa.reg) + "." + std::to_string(sa.sub * 2) + "<0;1,0>:uw")
                : ("r" + std::to_string(sa.reg) + "." + std::to_string(sa.sub * 2) + "<16;8,2>:uw");
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smul %s r%u.0<1>:ud %s %s\n"
                          "%sshl %s r%u.0<1>:ud r%u.0<%s>:ud 16:uw\n"
                          "%sadd %s r%d.%d%s:ud acc0.0<%s>:ud r%u.0<%s>:ud\n",
                          prefix.c_str(), execSize.c_str(), scMach, aLoReg.c_str(), bHiReg.c_str(),
                          prefix.c_str(), execSize.c_str(), scMach, scMach, mStride,
                          prefix.c_str(), execSize.c_str(), d.reg, d.sub, d.region.c_str(), mStride, scMach, mStride);
            out += lineBuf;
            hasAccMul = false;
            continue;
        }

        // Recognize "(W) mul (8|M0) acc0.0<1>:d rA rB.<region>:uw/:w|imm" -> emit unsigned 32x16 mul
        // and record it for a subsequent mach instruction.
        if (op == "mul" && ops.size() == 3u && flagMod.empty() &&
            ops[0].rfind("acc0", 0) == 0 &&
            (ops[2].find(":uw") != std::string::npos || ops[2].find(":w") != std::string::npos)) {
            GenReg sa, sb;
            long long immB = 0;
            if (parseGenReg(ops[1], sa) && parseGenReg(ops[2], sb)) {
                const std::string bLoReg = (sb.region == "<0;1,0>")
                    ? ("r" + std::to_string(sb.reg) + "." + std::to_string(sb.sub) + "<0;1,0>:uw")
                    : ("r" + std::to_string(sb.reg) + "." + std::to_string(sb.sub) + "<16;8,2>:uw");
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smul %s acc0.0<1>:ud r%d.%d%s:ud %s\n",
                              prefix.c_str(), execSize.c_str(), sa.reg, sa.sub, sa.region.c_str(), bLoReg.c_str());
                out += lineBuf;
                hasAccMul = true;
                accMulBIsImm = false;
                accMulExec = execSize;
                accMulA = sa;
                accMulB = sb;
                continue;
            } else if (parseGenReg(ops[1], sa) && parseImmInt(ops[2], immB)) {
                const U32 bLo16 = static_cast<U32>(immB) & 0xFFFFu;
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smul %s acc0.0<1>:ud r%d.%d%s:ud %u:uw\n",
                              prefix.c_str(), execSize.c_str(), sa.reg, sa.sub, sa.region.c_str(), bLo16);
                out += lineBuf;
                hasAccMul = true;
                accMulBIsImm = true;
                accMulExec = execSize;
                accMulA = sa;
                accMulB = {};
                continue;
            }
        }
        // Any other instruction writing acc0 (explicitly or via {AccWrEn}) invalidates pending acc0 multiply.
        if (hasAccWrEn || (!ops.empty() && ops[0].rfind("acc0", 0) == 0)) hasAccMul = false;

        // Rewrite Gen11 send / sends -> Gen12 send.<sfid>
        if (op == "send" || op == "sendc" || op == "sends" || op == "sendsc") {
            const bool isSplit = (op == "sends" || op == "sendsc");
            const bool isCond  = (op == "sendc" || op == "sendsc");
            if ((!isSplit && ops.size() != 4u) || (isSplit && ops.size() != 5u))
                return rejectComp("unexpected send operand count", a, b);
            std::string dst  = stripType(ops[0]);
            std::string src0 = stripType(ops[1]);
            std::string src1 = isSplit ? stripType(ops[2]) : "null";
            const std::string &exS  = isSplit ? ops[3] : ops[2];
            const std::string &desc = isSplit ? ops[4] : ops[3];
            char *endp = nullptr;
            U32 exVal = static_cast<U32>(std::strtoul(exS.c_str(), &endp, 0));
            if (!endp || *endp != '\0') return rejectComp("non-immediate send exDesc", a, b);
            const U32 sfidCode = exVal & 0xFu;
            const char *sfid = gen11SfidName(sfidCode);
            if (!sfid) return rejectComp("unknown send SFID", a, b);
            char *descEnd = nullptr;
            const U32 descVal = static_cast<U32>(std::strtoul(desc.c_str(), &descEnd, 0));
            if (descEnd && *descEnd == '\0') {
                const U32 bti = descVal & 0xFFu;
                if (bti < 8u) {
                    if (sfidCode == 0x2u) {
                        texReadMask |= (1u << bti);
                    } else if (sfidCode == 0xCu) {
                        const U32 msgType = (descVal >> 14) & 0x1Fu;
                        if (msgType == 0x05u) texReadMask |= (1u << bti);
                        else if (msgType == 0x0Du || msgType == 0x06u || msgType == 0x07u)
                            texWriteMask |= (1u << bti);
                    }
                }
            }
            U32 gen12Ex = exVal & ~0x3Fu;
            std::snprintf(lineBuf, sizeof(lineBuf), "%s%s.%s %s %s %s %s 0x%x %s%s\n",
                          prefix.c_str(), isCond ? "sendc" : "send", sfid,
                          execSize.c_str(), dst.c_str(), src0.c_str(), src1.c_str(),
                          gen12Ex, desc.c_str(), isEot ? " {EOT}" : "");
            out += lineBuf;
            if (isEot) sawEot = true;
            continue;
        }

        // Lower Gen11 math.fdiv / math.fdiv.sat and math.pow / math.pow.sat (removed on Tiger Lake 12p1).
        if ((op == "math.fdiv" || op == "math.fdiv.sat") && ops.size() == 3u) {
            const bool isSat = (op == "math.fdiv.sat");
            const bool isHf = (ops[0].find(":hf") != std::string::npos);
            const U32 mGrfs = mathScratchGrfCount(execSize, isHf);
            U32 sc = pickFreeGrfBlock(usedReg, mGrfs, 122u);
            if (!sc) canReuseDstAsMathScratch(ops[0], ops[1], mGrfs, sc);
            if (!sc) return rejectComp("no free scratch GRF for math.fdiv", a, b);
            const char *ty = isHf ? "hf" : "f";
            const char *stride = execStrideForMath(execSize);
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smov %s r%u.0<1>:%s %s\n"
                          "%smath.inv %s r%u.0<1>:%s r%u.0<%s>:%s\n"
                          "%s%s %s %s%s %s r%u.0<%s>:%s\n",
                          prefix.c_str(), execSize.c_str(), sc, ty, ops[2].c_str(),
                          prefix.c_str(), execSize.c_str(), sc, ty, sc, stride, ty,
                          prefix.c_str(), isSat ? "mul.sat" : "mul", execSize.c_str(),
                          flagMod.c_str(), ops[0].c_str(), ops[1].c_str(), sc, stride, ty);
            out += lineBuf;
            continue;
        }
        if ((op == "math.pow" || op == "math.pow.sat") && ops.size() == 3u) {
            const bool isSat = (op == "math.pow.sat");
            const bool isHf = (ops[0].find(":hf") != std::string::npos);
            const U32 mGrfs = mathScratchGrfCount(execSize, isHf);
            U32 sc = pickFreeGrfBlock(usedReg, mGrfs, 122u);
            if (!sc) canReuseDstAsMathScratch(ops[0], ops[2], mGrfs, sc);
            if (!sc) return rejectComp("no free scratch GRF for math.pow", a, b);
            const char *ty = isHf ? "hf" : "f";
            const char *stride = execStrideForMath(execSize);
            if (!isHf && execSize == "(16|M16)" && flagMod.empty()) {
                const std::string scDst = "r" + std::to_string(sc) + ".0<1>:f";
                const std::string scSrc = "r" + std::to_string(sc) + ".0<" + std::string(stride) + ">:f";
                if (emitSplitM16UnaryMath(prefix, "math.log", "", scDst, ops[1], out)) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%smul (16|M16) r%u.0<1>:f r%u.0<%s>:f %s\n",
                                  prefix.c_str(), sc, sc, stride, ops[2].c_str());
                    out += lineBuf;
                    if (emitSplitM16UnaryMath(prefix, isSat ? "math.exp.sat" : "math.exp", "", ops[0], scSrc, out))
                        continue;
                }
            }
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smath.log %s r%u.0<1>:%s %s\n"
                          "%smul %s r%u.0<1>:%s r%u.0<%s>:%s %s\n"
                          "%s%s %s %s%s r%u.0<%s>:%s\n",
                          prefix.c_str(), execSize.c_str(), sc, ty, ops[1].c_str(),
                          prefix.c_str(), execSize.c_str(), sc, ty, sc, stride, ty, ops[2].c_str(),
                          prefix.c_str(), isSat ? "math.exp.sat" : "math.exp", execSize.c_str(),
                          flagMod.c_str(), ops[0].c_str(), sc, stride, ty);
            out += lineBuf;
            continue;
        }
        if (execSize == "(16|M16)" && ops.size() == 2u &&
            (op == "math.inv" || op == "math.log" || op == "math.exp" ||
             op == "math.sqt" || op == "math.rsqt" || op == "math.sin" || op == "math.cos" ||
             op == "math.inv.sat" || op == "math.log.sat" || op == "math.exp.sat" ||
             op == "math.sqt.sat" || op == "math.rsqt.sat") &&
            emitSplitM16UnaryMath(prefix, op, flagMod, ops[0], ops[1], out)) {
            continue;
        }
        // Lower Gen11 lrp (removed on Tiger Lake 12p1): dst = src0*src1 + (1-src0)*src2 = src2 + (src1 - src2)*src0!
        if ((op == "lrp" || op == "lrp.sat") && ops.size() == 4u) {
            const bool isHf = (ops[0].find(":hf") != std::string::npos);
            const U32 need = mathScratchGrfCount(execSize, isHf);
            U32 sc = pickFreeGrfBlock(usedReg, need, 122u);
            if (!sc) canReuseDstAsMathScratch2(ops[0], ops[3], ops[1], need, sc);
            std::string b1, b2, m0, m2;
            if (!sc || !ternaryToBinaryOperand(ops[2], execSize, b1) ||
                !ternaryToBinaryOperand(ops[3], execSize, b2) ||
                !normalizeTernarySrc01(ops[3], execSize, m0) ||
                !normalizeTernarySrc2(ops[1], m2))
                return rejectComp("unsupported lrp operands or scratch", a, b);
            const char *ty = isHf ? "hf" : "f";
            const char *tStride = execStrideForTernary(execSize);
            std::string dstOp = ops[0];
            if (op == "lrp.sat" && dstOp.rfind("(sat)", 0) != 0) dstOp = "(sat)" + dstOp;
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%sadd %s r%u.0<1>:%s %s %s\n"
                          "%smad %s %s%s %s r%u.0<%s>:%s %s%s\n",
                          prefix.c_str(), execSize.c_str(), sc, ty, b1.c_str(), negateOperand(b2).c_str(),
                          prefix.c_str(), execSize.c_str(), flagMod.c_str(), dstOp.c_str(),
                          m0.c_str(), sc, tStride, ty, m2.c_str(), accWrSuffix);
            out += lineBuf;
            continue;
        }

        if (op[0] == 'd' && lowerDpOp(prefix, op, execSize, flagMod, ops, usedReg, 122u, 0u, 0u, out, accWrSuffix))
            continue;

        if ((op[0] == 'l' || op[0] == 'p') &&
            lowerLinePlnOp(prefix, op, execSize, flagMod, ops, usedReg, 122u, 0u, 0u, out, accWrSuffix))
            continue;

        bool lineHasQ = false;
        for (const auto &operand : ops) {
            if (hasQTypeSuffix(operand)) { lineHasQ = true; break; }
        }
        if (lineHasQ && lowerSharedQOp(prefix, op, execSize, flagMod, ops, usedReg, 122u, 0u, 0u, true, hasAccMul, out))
            continue;

        // Lower Gen11 32x32 integer mul (illegal on Gen12p1) for (1|M0), (2|M0), (4|M*), (8|M*), and (16|M*).
        if (op == "mul" && lowerInt32Mul(prefix, execSize, flagMod, ops, usedReg, 122u, 122u, 0u, 0u, out))
            continue;

        // Tiger Lake 12p1 hardware legality gate: reject any unhandled :q/:uq ALU, removed Gen11 ops, or 32x32 mul
        // BEFORE submitting to silicon (prevents EU illegal-instruction hangs).
        if (op == "lrp" || op == "lrp.sat" || op == "math.invm" || op == "math.rsqrtm" ||
            op == "dp4" || op == "dp4.sat" || op == "dp3" || op == "dp3.sat" ||
            op == "dp2" || op == "dp2.sat" || op == "dph" || op == "dph.sat" ||
            op == "line" || op == "line.sat" || op == "pln" || op == "pln.sat")
            return rejectComp("unlowered removed Gen11 op", a, b);
        if (lineHasQ) {
            for (const auto &operand : ops) {
                if (operand == "null:q" || operand == "null:uq" ||
                    operand == "null<1>:q" || operand == "null<1>:uq")
                    return rejectComp("unlowered 64-bit null operand", a, b);
                GenReg r;
                const std::string opNoNeg = (!operand.empty() && operand[0] == '-') ? operand.substr(1) : operand;
                if (parseGenReg(opNoNeg, r) && (r.type == "q" || r.type == "uq"))
                    return rejectComp("unlowered 64-bit :q/:uq operand", a, b);
            }
        }
        if (op == "mul" && ops.size() == 3u) {
            GenReg s0, s1;
            long long immChk = 0;
            const std::string s0Chk = (ops[1].size() > 1u && ops[1][0] == '-') ? ops[1].substr(1) : ops[1];
            const std::string s1Chk = (ops[2].size() > 1u && ops[2][0] == '-') ? ops[2].substr(1) : ops[2];
            if (parseGenReg(s0Chk, s0) && (s0.type == "d" || s0.type == "ud")) {
                if (parseGenReg(s1Chk, s1) && (s1.type == "d" || s1.type == "ud"))
                    return rejectComp("unlowered 32x32 integer mul", a, b);
                if (parseImmInt(ops[2], immChk) &&
                    (ops[2].find(":d") != std::string::npos || ops[2].find(":ud") != std::string::npos))
                    return rejectComp("unlowered 32x32 imm integer mul", a, b);
            }
        }

        // Gen12p1 ternary src0/src1 forbid <2;1> (use <1;1> contiguous), and src2 uses 1-part <h> (<8;1> -> <1>).
        if ((op == "mad" || op == "mad.sat" || op == "csel" || op == "csel.sat" ||
             op == "bfe" || op == "bfi2") && ops.size() == 4u) {
            for (size_t si = 1u; si <= 2u; ++si) {
                size_t p2 = ops[si].find("<2;1>");
                if (p2 != std::string::npos) ops[si].replace(p2, 5u, "<1;1>");
            }
            auto &s2 = ops[3];
            size_t lt = s2.find('<'), sc = (lt != std::string::npos) ? s2.find(';', lt) : std::string::npos;
            size_t gt = (sc != std::string::npos) ? s2.find('>', sc) : std::string::npos;
            if (lt != std::string::npos && sc != std::string::npos && gt != std::string::npos)
                s2.erase(lt + 1u, sc - lt);
        }

        // Emit all other Gen11 instructions verbatim (IGA Gen12p1 adds SWSB automatically).
        out += prefix;
        out += op;
        out += ' ';
        out += execSize;
        out += ' ';
        out += flagMod;
        for (size_t k = 0; k < ops.size(); ++k) {
            if (k) out += ' ';
            out += ops[k];
        }
        if (isEot) sawEot = true;
        out += instOptSuffix;
        out += '\n';
    }
    if (!sawEot) {
        if (outReason) *outReason = "missing EOT instruction";
        return false;
    }
    if (outTexWriteBtiMask) *outTexWriteBtiMask = texWriteMask;
    if (outTexReadBtiMask) *outTexReadBtiMask = texReadMask;
    outGen12Asm = std::move(out);
    return true;
}

struct RenderTranslateOptions {
    U32 constGrfs = 0;
    U32 sbeAttrs = 1;
    U32 vsBufBaseVa = 0;
    U32 vsBufBti = 0;
    U32 psTexBti = 0;
    bool isHwVertexFetch = false;
    U32 hwElemCount = 0;
    U32 psAttrStartGrf = 0;
    U32 psBuf0Va = 0;
    U32 psBuf1Va = 0;
    U32 hwElemMask = 0;
    bool allowA64 = false;
    bool psSimd16 = false;
    bool hasRt1 = false;
    U32 psBuf0Bti = 0x10u;
    U32 psBuf1Bti = 0x11u;
    U32 psBuf2Va = 0;
    U32 psBuf3Va = 0;
    U32 psBuf2Bti = 0;
    U32 psBuf3Bti = 0;
    U32 psBufExtraVa[4] = {};
    U32 psBufExtraBti[4] = {};
    U32 vsBuf1Va = 0;
    U32 vsBuf2Va = 0;
    U32 vsBuf3Va = 0;
    U32 vsBuf1Bti = 0;
    U32 vsBuf2Bti = 0;
    U32 vsBuf3Bti = 0;
    U32 vsBufExtraVa[4] = {};
    U32 vsBufExtraBti[4] = {};
    U32 psTexExtraBti = 0; // Wave 116: bits 7:0 = tex4 BTI (-> Stage 4 BTI 6), bits 15:8 = tex5 BTI (-> Stage 4 BTI 7)
    bool psUseNativeBtiBufs = false; // Wave 117: keep PS dc0/dc1 buffer reads as native hardware BTI 8..15 + allow BTI 0xFF A32 scratch
    bool psAllow16Samplers = false;  // Wave 117: allow PS sampler index 0..15 (Stage 4 IG_GTFM_SAMPLER16_BASE)
    bool psIdentityBti = false;      // Wave 118-119: keep Apple PS BTIs [1..62] verbatim in 64-entry BTI table (BTI 63 = SURFTYPE_NULL)
};

// Translate a Gen11 3D VS or PS shader disassembly -> Tiger Lake 12p1 assembly.
inline bool translateGen11RenderShaderAsm(const std::string &gen11Asm, bool isVertexShader,
                                          const RenderTranslateOptions &opts,
                                          std::string &outGen12Asm,
                                          bool *outHasRtRead = nullptr,
                                          U32 *outSimdOverride = nullptr,
                                          bool *outUsesScratch = nullptr,
                                          std::string *outReason = nullptr) {
    if (outUsesScratch) *outUsesScratch = false;
    outGen12Asm.clear();
    if (outHasRtRead) *outHasRtRead = false;
    if (outSimdOverride) *outSimdOverride = 0u;
    if (outReason) outReason->clear();
    // Pre-scan referenced GRFs so lowering scratches (A64 addr, math.fdiv/pow, mach) never clobber live shader registers.
    bool usedReg[128] = {};
    scanUsedGrfs(gen11Asm, usedReg);
    const U32 scratchA64  = pickFreeGrfPair(usedReg, 100u);
    const U32 avoidA64Hi  = scratchA64 ? (scratchA64 + 1u) : 0u;

    std::string out;
    out.reserve(gen11Asm.size() * 2u + 512u);
    char lineBuf[640];
    const char *data = gen11Asm.data();
    // Pre-scan PS render-target accesses (hdc.rc, sfid 0x5) BEFORE emitting the PS GRF prologue so:
    //   1) True shader SIMD width ((8|M0) vs (16|M0)/(8|M8) on hdc.rc writes) drives BOTH the PS prologue
    //      base GRF (4 vs 7) AND 3DSTATE_PS dispatch mode (prevents dispatching an 80B SIMD8 shader
    //      under 16-pixel dispatch when Apple's 3DSTATE_PS DW6 carries bit 1, while keeping SIMD16
    //      dual-source/split-SIMD8 shaders with (8|M8) classified as SIMD16!).
    //   2) Single-RT shaders binding colorAttachments[0] at BTI 1 remap -> BTI 0 safely when !opts.hasRt1,
    //      while dual-RT / RT1 shaders map BTI 1 -> Stage 4 BTI 2 (or BTI 63 SURFTYPE_NULL in psIdentityBti).
    bool psUsesRt0 = false;
    bool psHasRtRead = false;
    bool psSawSimd8Rt = false;
    bool psSawSimd16Rt = false;
    bool psSawSimd8M8Rt = false;
    U32 psSimdOverride = 0u;
    std::vector<std::string> ts;
    ts.reserve(12u);
    if (!isVertexShader) {
        size_t pPos = 0u, pls = 0u, ple = 0u;
        while (nextLineRange(gen11Asm, pPos, pls, ple)) {
            const size_t cm = findCommentStart(data, pls, ple);
            if (!rangeContains(data, pls, cm, "send", 4u)) continue;
            size_t end = cm;
            const char *brPtr = static_cast<const char *>(std::memchr(data + pls, '{', cm - pls));
            if (brPtr) end = static_cast<size_t>(brPtr - data);
            splitTokensInto(data, pls, end, ts);
            if (ts.size() < 2u) continue;
            char *ep = nullptr;
            U32 ex = static_cast<U32>(std::strtoul(ts[ts.size() - 2u].c_str(), &ep, 0));
            if (!ep || *ep != '\0' || (ex & 0xFu) != 0x5u) continue;
            U32 dv = static_cast<U32>(std::strtoul(ts[ts.size() - 1u].c_str(), &ep, 0));
            if (!ep || *ep != '\0') continue;
            const U32 mType = (dv >> 14) & 0x1Fu;
            if (mType == 0x0Du) psHasRtRead = true;
            else {
                for (const auto &tok : ts) {
                    if (tok == "(8|M0)")  psSawSimd8Rt  = true;
                    if (tok == "(16|M0)") psSawSimd16Rt = true;
                    if (tok == "(8|M8)")  { psSawSimd16Rt = true; psSawSimd8M8Rt = true; }
                }
            }
            if ((dv & 0xFFu) == 0u) psUsesRt0 = true;
        }
        if (psSawSimd8M8Rt) psSimdOverride = 16u;
        else if (psSawSimd8Rt && !psSawSimd16Rt) psSimdOverride = 8u;
        else if (psSawSimd16Rt && !psSawSimd8Rt) psSimdOverride = 16u;
    }
    const bool effectiveSimd16 = (psSimdOverride == 8u) ? false
                               : ((psSimdOverride == 16u) ? true : opts.psSimd16);
    if (isVertexShader) {
        const U32 stage4VsConstGrfs = (opts.constGrfs == 0u) ? 2u : ((opts.constGrfs <= 32u) ? opts.constGrfs : 32u);
        if (opts.isHwVertexFetch) {
            const U32 e0Grfs = opts.hwElemMask ? (opts.hwElemMask & 0xFu) : 4u;
            const U32 e1Grfs = opts.hwElemMask ? ((opts.hwElemMask >> 4) & 0xFu) : 4u;
            if (((opts.hwElemCount == 1u && e0Grfs != 5u) ||
                 (opts.hwElemCount == 2u && e0Grfs == 4u && e1Grfs != 5u)) &&
                opts.constGrfs >= 1u && opts.constGrfs <= 2u) {
                // Stage 4's 3DSTATE_CONSTANT_VS delivers exact constGrfs (1..2) and built-in
                // 3DSTATE_VERTEX_ELEMENTS delivers pos + col immediately after — zero VS prologue needed!
            } else if ((opts.hwElemCount >= 1u && opts.hwElemCount <= 8u) && opts.constGrfs <= 32u) {
                // 1..4 vertex elements unpacked into 64B A64 records (e0@0..e3@48),
                // 5..8 vertex elements unpacked into 128B A64 records (e0@0..e7@112) at opts.vsBufBaseVa!
                const U32 pA64 = scratchA64;
                const U32 pOff = pA64 ? pickFreeGrf(usedReg, 102u, pA64, pA64 + 1u) : 0u;
                if (!opts.vsBufBaseVa || !pA64 || !pOff) {
                    if (outReason) *outReason = "VS HW A64 prologue missing vsBufBaseVa or free scratch GRFs";
                    return false;
                }
                const U32 vidReg = 2u + stage4VsConstGrfs;
                const U32 shiftBits = (opts.hwElemCount > 4u) ? 7u : 6u;
                U32 dstReg = 2u + opts.constGrfs;
                out += "L_IGGT_VS_HW_A64_PROLOGUE:\n";
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "(W) shl (8|M0) r%u.0<1>:ud r%u.0<8;8,1>:ud %u:ud\n"
                              "(W) mov (8|M0) r%u.0<2>:ud 0x%08x:ud\n"
                              "(W) mov (8|M0) r%u.1<2>:ud 0:ud\n"
                              "(W) add (8|M0) r%u.0<2>:ud r%u.0<16;8,2>:ud r%u.0<8;8,1>:ud\n",
                              pOff, vidReg, shiftBits, pA64, opts.vsBufBaseVa, pA64, pA64, pA64, pOff);
                out += lineBuf;
                const U32 defMask = (opts.hwElemCount == 3u) ? 0x424u :
                                    ((opts.hwElemCount == 4u) ? 0x4224u : 0x44444444u);
                const U32 mask = opts.hwElemMask ? opts.hwElemMask : defMask;
                U32 curSlot = 0u;
                for (U32 e = 0u; e < opts.hwElemCount; ++e) {
                    const U32 g = (mask >> (e * 4u)) & 0xFu;
                    if (g == 5u) continue; // 0 packed components (3DSTATE_VF_COMPONENT_PACKING nibble == 0)
                    const U32 grfs = (g >= 1u && g <= 4u) ? g : 4u;
                    const U32 desc = (grfs == 4u) ? 0x044460FFu :
                                     ((grfs == 3u) ? 0x043468FFu :
                                     ((grfs == 2u) ? 0x04246CFFu : 0x04146EFFu));
                    if (e > curSlot) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "(W) add (8|M0) r%u.0<2>:ud r%u.0<16;8,2>:ud %u:ud\n",
                                      pA64, pA64, (e - curSlot) * 16u);
                        out += lineBuf;
                        curSlot = e;
                    }
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "send.dc1 (8|M0) r%u r%u null 0x0 0x%08X\n",
                                  dstReg, pA64, desc);
                    out += lineBuf;
                    dstReg += grfs;
                }
            } else {
                if (outReason) *outReason = "VS HW vertex fetch unsupported hwElemCount or constGrfs";
                return false;
            }
        } else if (opts.constGrfs == 0u) {
            // Legacy Stage 4 delivers 2 VS const GRFs (r2..r3) when vsConstGrfs==0; shift r4..r7 -> r2..r5!
            out += "L_IGGT_VS_PROLOGUE:\n";
            for (U32 k = 0u; k < 4u; ++k) {
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "(W) mov (8|M0) r%u.0<1>:ud r%u.0<8;8,1>:ud\n",
                              2u + k, 4u + k);
                out += lineBuf;
            }
        } else if (opts.constGrfs > 32u) {
            if (outReason) *outReason = "VS constGrfs > 32";
            return false;
        }
    } else {
        // PS GRF alignment: Stage 4 delivers exact constGrfs push constants at r{base}..r{base+stage4PushGrfs-1}
        // (base = 4 for SIMD8, 7 for SIMD16), and SBE attributes right after at r{base + stage4PushGrfs}.
        const U32 stage4BaseGrf  = effectiveSimd16 ? 7u : 4u;
        const U32 stage4PushGrfs = (opts.constGrfs <= 16u) ? opts.constGrfs : 16u;
        const U32 stage4AttrGrf  = stage4BaseGrf + stage4PushGrfs;
        const U32 targetConstGrf = opts.psAttrStartGrf ? opts.psAttrStartGrf : stage4BaseGrf;
        const U32 targetAttrGrf  = targetConstGrf + opts.constGrfs;
        const U32 attrGrfs = (opts.sbeAttrs <= 16u) ? (opts.sbeAttrs * 2u) : 0u;
        const bool moveAttr  = (attrGrfs > 0u && targetAttrGrf != stage4AttrGrf);
        const bool moveConst = (opts.constGrfs > 0u && targetConstGrf != stage4BaseGrf);
        if (moveAttr || moveConst) {
            out += "L_IGGT_PS_PROLOGUE:\n";
            const U32 cGrfs = opts.constGrfs <= 16u ? opts.constGrfs : 16u;
            if (moveConst && targetConstGrf < stage4BaseGrf) {
                for (U32 k = 0u; k < cGrfs; ++k) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "(W) mov (8|M0) r%u.0<1>:ud r%u.0<8;8,1>:ud\n",
                                  targetConstGrf + k, stage4BaseGrf + k);
                    out += lineBuf;
                }
            }
            if (moveAttr) {
                if (targetAttrGrf > stage4AttrGrf) {
                    for (U32 k = attrGrfs; k > 0u; --k) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "(W) mov (8|M0) r%u.0<1>:ud r%u.0<8;8,1>:ud\n",
                                      targetAttrGrf + k - 1u, stage4AttrGrf + k - 1u);
                        out += lineBuf;
                    }
                } else {
                    for (U32 k = 0u; k < attrGrfs; ++k) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "(W) mov (8|M0) r%u.0<1>:ud r%u.0<8;8,1>:ud\n",
                                      targetAttrGrf + k, stage4AttrGrf + k);
                        out += lineBuf;
                    }
                }
            }
            if (moveConst && targetConstGrf > stage4BaseGrf) {
                for (U32 k = cGrfs; k > 0u; --k) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "(W) mov (8|M0) r%u.0<1>:ud r%u.0<8;8,1>:ud\n",
                                  targetConstGrf + k - 1u, stage4BaseGrf + k - 1u);
                    out += lineBuf;
                }
            }
        }
    }

    size_t pos = 0u, ls = 0u, le = 0u;
    U32 lineNo = 0u;
    std::vector<std::string> toks;
    std::vector<std::string> ops;
    toks.reserve(12u);
    ops.reserve(8u);
    bool sawEot = false;
    bool hasAccMul = false;
    bool accMulBIsImm = false;
    bool sawInvm = false;
    bool psR0Clobbered = false;
    std::string accMulExec;
    GenReg accMulA = {}, accMulB = {};

    auto reject = [&](const char *why, size_t a, size_t b) -> bool {
        if (outReason) {
            char rb[256];
            const size_t n = (b > a) ? (b - a) : 0u;
            if (n) {
                std::snprintf(rb, sizeof(rb), "L%u: %s [%.*s]", lineNo, why,
                              static_cast<int>(n > 96u ? 96u : n), data + a);
            } else {
                std::snprintf(rb, sizeof(rb), "L%u: %s", lineNo, why);
            }
            *outReason = rb;
        }
        return false;
    };

    auto mapIdentityBti = [&](U32 bti) -> U32 {
        return (bti >= 1u && bti < 63u && !(opts.hasRt1 && bti == 2u)) ? bti : 63u;
    };

    while (nextLineRange(gen11Asm, pos, ls, le)) {
        ++lineNo;
        size_t b = findCommentStart(data, ls, le);
        size_t a = ls;
        while (a < b && std::isspace(static_cast<unsigned char>(data[a]))) ++a;
        while (b > a && std::isspace(static_cast<unsigned char>(data[b - 1u]))) --b;
        if (a >= b) continue;
        if (data[b - 1u] == ':') {
            hasAccMul = false;
            out.append(data + a, b - a);
            out += '\n';
            continue;
        }
        bool isEot = false;
        bool hasAccWrEn = false;
        size_t instEnd = b;
        const char *lbPtr = static_cast<const char *>(std::memchr(data + a, '{', b - a));
        if (lbPtr) {
            const size_t lb = static_cast<size_t>(lbPtr - data);
            const char *rbPtr = static_cast<const char *>(std::memchr(data + lb + 1u, '}', b - (lb + 1u)));
            if (!rbPtr) return reject("unclosed instruction options brace", a, b);
            const size_t rb = static_cast<size_t>(rbPtr - data);
            if (rangeContains(data, lb + 1u, rb, "EOT", 3u)) isEot = true;
            if (rangeContains(data, lb + 1u, rb, "AccWrEn", 7u)) hasAccWrEn = true;
            instEnd = lb;
            while (instEnd > a && std::isspace(static_cast<unsigned char>(data[instEnd - 1u]))) --instEnd;
        }
        const char *instOptSuffix =
            (isEot && hasAccWrEn) ? " {AccWrEn,EOT}" :
            (isEot                ? " {EOT}" :
            (hasAccWrEn           ? " {AccWrEn}" : ""));
        const char *accWrSuffix = hasAccWrEn ? " {AccWrEn}" : "";

        splitTokensInto(data, a, instEnd, toks);
        if (toks.size() < 2u) continue;
        std::string prefix;
        size_t idx = 0u;
        if (toks[0].front() == '(' && toks[0].back() == ')') { prefix = toks[0] + " "; idx = 1u; }
        if (idx < toks.size() && toks[idx] == "nop") {
            out += "nop\n";
            continue;
        }
        if (idx + 1u >= toks.size()) return reject("truncated instruction", a, b);
        const std::string &op = toks[idx++];
        if (op == "jmpi") {
            hasAccMul = false;
            out += prefix;
            out += "jmpi";
            for (size_t k = idx; k < toks.size(); ++k) { out += ' '; out += toks[k]; }
            out += '\n';
            continue;
        }
        if (op == "wait") {
            hasAccMul = false;
            out += prefix;
            out += "sync.bar null\n";
            continue;
        }
        const std::string &execSize = toks[idx++];
        std::string flagMod;
        if (idx < toks.size() && isCondModToken(toks[idx]))
            flagMod = toks[idx++] + " ";
        const size_t nOps = toks.size() - idx;
        ops.resize(nOps);
        for (size_t k = 0u; k < nOps; ++k) ops[k].assign(toks[idx + k]);
        if (!ops.empty() && (ops[0].rfind("cr0", 0) == 0 || ops[0].rfind("dbg0", 0) == 0)) continue;
        // Gen11 -> Gen12p1 sr0.2 (Dispatch Mask) lowering:
        // On Gen11 (Ice Lake), sr0.2 holds the thread Dispatch Mask (DMask); on Tiger Lake (12p1),
        // sr0.2 is reserved/0, so RenderBox/IconRendering shaders reading sr0.2 into f0.0/f1.0 saw
        // 0x0000 and discarded every pixel! Lower unpredicated flag reads via the hardware-agnostic
        // `(W) mov f, 0 + cmp (8|M0)/(16|M0) (eq)f null r0.0 r0.0` (exact active pixel mask!),
        // and remap any other sr0.2 operand to Gen12 ce0.0 (Channel Enable).
        if (!isVertexShader && op == "mov" && ops.size() == 2u && flagMod.empty() &&
            (prefix.empty() || prefix == "(W) ") && ops[1].rfind("sr0.2", 0) == 0 &&
            ops[0].size() >= 4u && ops[0][0] == 'f' && (ops[0][1] == '0' || ops[0][1] == '1') &&
            ops[0][2] == '.' && (ops[0][3] == '0' || ops[0][3] == '1')) {
            const std::string fl = ops[0].substr(0, 4u);
            const char *cmpExec = effectiveSimd16 ? "(16|M0)" : "(8|M0)";
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "(W) mov (1|M0) %s<1>:uw 0:uw\n"
                          "cmp %s (eq)%s null<1>:uw r0.0<0;1,0>:uw r0.0<0;1,0>:uw\n",
                          fl.c_str(), cmpExec, fl.c_str());
            out += lineBuf;
            continue;
        }
        for (auto &operand : ops) {
            if (operand.rfind("sr0.2", 0) == 0) operand.replace(0, 5u, "ce0.0");
        }
        // Gen11 -> Gen12p1 PS Front/Back Facing bit ([[front_facing]]) lowering:
        // On Gen11 (Ice Lake), R0.0[15] (signed r0.0:w) is 0 for front-facing and 1 for back-facing.
        // On Gen12 (Tiger Lake), Front/Back Facing moved to R1.1[15] (word subreg 2: r1.2<0;1,0>:w).
        // Remap before r0 is overwritten as a scratch register so RenderBox triangle-fan winding cancels.
        if (!isVertexShader && !psR0Clobbered) {
            for (size_t k = 1u; k < ops.size(); ++k) {
                const size_t pW = ops[k].find("r0.0<0;1,0>:w");
                if (pW != std::string::npos &&
                    (pW == 0u || (!std::isalnum(static_cast<unsigned char>(ops[k][pW - 1u])) && ops[k][pW - 1u] != '_')))
                    ops[k].replace(pW, 13u, "r1.2<0;1,0>:w");
                const size_t pU = ops[k].find("r0.0<0;1,0>:uw");
                if (pU != std::string::npos &&
                    (pU == 0u || (!std::isalnum(static_cast<unsigned char>(ops[k][pU - 1u])) && ops[k][pU - 1u] != '_')))
                    ops[k].replace(pU, 14u, "r1.2<0;1,0>:uw");
            }
        }
        if (!isVertexShader && !ops.empty()) {
            const std::string dstClean = (ops[0].rfind("(sat)", 0) == 0) ? ops[0].substr(5u) : ops[0];
            if (dstClean == "r0" || dstClean.rfind("r0.", 0) == 0) psR0Clobbered = true;
        }
        if ((op == "math.fdiv" || op == "math.fdiv.sat") && ops.size() == 3u) {
            const bool isSat = (op == "math.fdiv.sat");
            const bool isHf = (ops[0].find(":hf") != std::string::npos);
            const U32 mGrfs = mathScratchGrfCount(execSize, isHf);
            const char *ty = isHf ? "hf" : "f";
            const char *stride = execStrideForMath(execSize);
            const std::string dstBare = (ops[0].rfind("(sat)", 0) == 0) ? ops[0].substr(5u) : ops[0];
            U32 sc = pickFreeGrfBlock(usedReg, mGrfs, 98u, scratchA64, avoidA64Hi);
            bool haveSc = (sc != 0u);
            if (!haveSc) {
                GenReg dR, s1R;
                const std::string s1Clean = stripSrcUnaryMods(ops[1]);
                if (parseGenReg(dstBare, dR) && dR.reg >= 0 && dR.sub == 0 &&
                    dR.region == "<1>" && static_cast<U32>(dR.reg) + mGrfs <= 128u) {
                    bool overlapsS1 = false;
                    if (parseGenReg(s1Clean, s1R) && s1R.reg >= 0) {
                        const bool s1Scalar = (s1R.region.find("<0;") != std::string::npos || s1R.region == "<0>");
                        const U32 s1Grfs = s1Scalar ? 1u : mGrfs;
                        overlapsS1 = (static_cast<U32>(dR.reg) < static_cast<U32>(s1R.reg) + s1Grfs &&
                                      static_cast<U32>(s1R.reg) < static_cast<U32>(dR.reg) + mGrfs);
                    }
                    if (!overlapsS1) {
                        sc = static_cast<U32>(dR.reg);
                        haveSc = true;
                    }
                }
            }
            if (!haveSc) {
                // Wave 117: Zero-free-GRF fallback when dst overlaps src0 (e.g. RenderBox/LiquidGlass uber-shader):
                // stash numerator in acc0, compute inv(den) into dst, then dst = acc0 * dst.
                GenReg dR;
                if (!parseGenReg(dstBare, dR) || dR.reg < 0 || dR.sub != 0)
                    return reject("math.fdiv no scratch GRF and non-zero dst subreg", a, b);
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov %s acc0.0<1>:%s %s\n"
                              "%smov %s r%d.0<1>:%s %s\n"
                              "%smath.inv %s r%d.0<1>:%s r%d.0<%s>:%s\n"
                              "%s%s %s %s%s acc0.0<%s>:%s r%d.0<%s>:%s\n",
                              prefix.c_str(), execSize.c_str(), ty, ops[1].c_str(),
                              prefix.c_str(), execSize.c_str(), dR.reg, ty, ops[2].c_str(),
                              prefix.c_str(), execSize.c_str(), dR.reg, ty, dR.reg, stride, ty,
                              prefix.c_str(), isSat ? "mul.sat" : "mul", execSize.c_str(),
                              flagMod.c_str(), ops[0].c_str(), stride, ty, dR.reg, stride, ty);
                out += lineBuf;
                continue;
            }
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smov %s r%u.0<1>:%s %s\n"
                          "%smath.inv %s r%u.0<1>:%s r%u.0<%s>:%s\n"
                          "%s%s %s %s%s %s r%u.0<%s>:%s\n",
                          prefix.c_str(), execSize.c_str(), sc, ty, ops[2].c_str(),
                          prefix.c_str(), execSize.c_str(), sc, ty, sc, stride, ty,
                          prefix.c_str(), isSat ? "mul.sat" : "mul", execSize.c_str(),
                          flagMod.c_str(), ops[0].c_str(), ops[1].c_str(), sc, stride, ty);
            out += lineBuf;
            continue;
        }
        if ((op == "math.pow" || op == "math.pow.sat") && ops.size() == 3u) {
            const bool isSat = (op == "math.pow.sat");
            const bool isHf = (ops[0].find(":hf") != std::string::npos);
            const U32 mGrfs = mathScratchGrfCount(execSize, isHf);
            const char *ty = isHf ? "hf" : "f";
            const char *stride = execStrideForMath(execSize);
            const std::string dstBare = (ops[0].rfind("(sat)", 0) == 0) ? ops[0].substr(5u) : ops[0];
            U32 sc = pickFreeGrfBlock(usedReg, mGrfs, 98u, scratchA64, avoidA64Hi);
            bool haveSc = (sc != 0u);
            if (!haveSc) {
                GenReg dR, s2R;
                const std::string s2Clean = stripSrcUnaryMods(ops[2]);
                if (parseGenReg(dstBare, dR) && dR.reg >= 0 && dR.sub == 0 &&
                    dR.region == "<1>" && static_cast<U32>(dR.reg) + mGrfs <= 128u) {
                    bool overlapsS2 = false;
                    if (parseGenReg(s2Clean, s2R) && s2R.reg >= 0) {
                        const bool s2Scalar = (s2R.region.find("<0;") != std::string::npos || s2R.region == "<0>");
                        const U32 s2Grfs = s2Scalar ? 1u : mGrfs;
                        overlapsS2 = (static_cast<U32>(dR.reg) < static_cast<U32>(s2R.reg) + s2Grfs &&
                                      static_cast<U32>(s2R.reg) < static_cast<U32>(dR.reg) + mGrfs);
                    }
                    if (!overlapsS2) {
                        sc = static_cast<U32>(dR.reg);
                        haveSc = true;
                    }
                }
            }
            if (!haveSc) {
                // Wave 117c+118d: Zero-free-GRF fallback when dst overlaps src1: stash exponent in acc0 (acc0 in src0 for Gen12p1 legality)!
                GenReg dR;
                if (!parseGenReg(dstBare, dR) || dR.reg < 0 || dR.sub != 0)
                    return reject("math.pow no scratch GRF and non-zero dst subreg", a, b);
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov %s acc0.0<1>:%s %s\n"
                              "%smath.log %s r%d.0<1>:%s %s\n"
                              "%smul %s r%d.0<1>:%s acc0.0<%s>:%s r%d.0<%s>:%s\n"
                              "%s%s %s %s%s r%d.0<%s>:%s\n",
                              prefix.c_str(), execSize.c_str(), ty, ops[2].c_str(),
                              prefix.c_str(), execSize.c_str(), dR.reg, ty, ops[1].c_str(),
                              prefix.c_str(), execSize.c_str(), dR.reg, ty, stride, ty, dR.reg, stride, ty,
                              prefix.c_str(), isSat ? "math.exp.sat" : "math.exp", execSize.c_str(),
                              flagMod.c_str(), ops[0].c_str(), dR.reg, stride, ty);
                out += lineBuf;
                continue;
            }
            if (!isHf && execSize == "(16|M16)" && flagMod.empty()) {
                const std::string scDst = "r" + std::to_string(sc) + ".0<1>:f";
                const std::string scSrc = "r" + std::to_string(sc) + ".0<" + std::string(stride) + ">:f";
                if (emitSplitM16UnaryMath(prefix, "math.log", "", scDst, ops[1], out)) {
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%smul (16|M16) r%u.0<1>:f r%u.0<%s>:f %s\n",
                                  prefix.c_str(), sc, sc, stride, ops[2].c_str());
                    out += lineBuf;
                    if (emitSplitM16UnaryMath(prefix, isSat ? "math.exp.sat" : "math.exp", "", ops[0], scSrc, out))
                        continue;
                }
            }
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smath.log %s r%u.0<1>:%s %s\n"
                          "%smul %s r%u.0<1>:%s r%u.0<%s>:%s %s\n"
                          "%s%s %s %s%s r%u.0<%s>:%s\n",
                          prefix.c_str(), execSize.c_str(), sc, ty, ops[1].c_str(),
                          prefix.c_str(), execSize.c_str(), sc, ty, sc, stride, ty, ops[2].c_str(),
                          prefix.c_str(), isSat ? "math.exp.sat" : "math.exp", execSize.c_str(),
                          flagMod.c_str(), ops[0].c_str(), sc, stride, ty);
            out += lineBuf;
            continue;
        }
        if (execSize == "(16|M16)" && ops.size() == 2u &&
            (op == "math.inv" || op == "math.log" || op == "math.exp" ||
             op == "math.sqt" || op == "math.rsqt" || op == "math.sin" || op == "math.cos" ||
             op == "math.inv.sat" || op == "math.log.sat" || op == "math.exp.sat" ||
             op == "math.sqt.sat" || op == "math.rsqt.sat") &&
            emitSplitM16UnaryMath(prefix, op, flagMod, ops[0], ops[1], out)) {
            continue;
        }
        if ((op == "lrp" || op == "lrp.sat") && ops.size() == 4u) {
            const bool isHf = (ops[0].find(":hf") != std::string::npos);
            const U32 need = mathScratchGrfCount(execSize, isHf);
            U32 sc = pickFreeGrfBlock(usedReg, need, 98u,
                                      scratchA64, scratchA64 ? (scratchA64 + 1u) : 0u);
            if (!sc) canReuseDstAsMathScratch2(ops[0], ops[3], ops[1], need, sc);
            std::string b1, b2, m0, m2;
            if (!sc || !ternaryToBinaryOperand(ops[2], execSize, b1) ||
                !ternaryToBinaryOperand(ops[3], execSize, b2) ||
                !normalizeTernarySrc01(ops[3], execSize, m0) ||
                !normalizeTernarySrc2(ops[1], m2))
                return reject("unsupported lrp operands or scratch", a, b);
            const char *ty = isHf ? "hf" : "f";
            const char *tStride = execStrideForTernary(execSize);
            std::string dstOp = ops[0];
            if (op == "lrp.sat" && dstOp.rfind("(sat)", 0) != 0) dstOp = "(sat)" + dstOp;
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%sadd %s r%u.0<1>:%s %s %s\n"
                          "%smad %s %s%s %s r%u.0<%s>:%s %s%s\n",
                          prefix.c_str(), execSize.c_str(), sc, ty, b1.c_str(), negateOperand(b2).c_str(),
                          prefix.c_str(), execSize.c_str(), flagMod.c_str(), dstOp.c_str(),
                          m0.c_str(), sc, tStride, ty, m2.c_str(), accWrSuffix);
            out += lineBuf;
            continue;
        }
        if (op == "math.invm" && ops.size() == 3u) {
            std::string dstR, numR, denR, dTy, nTy, denTy, fReg;
            const char *stride = execStrideForMath(execSize);
            if (!stripMathMacroOperand(ops[0], "1", dstR, dTy) ||
                !stripMathMacroOperand(ops[1], stride, numR, nTy) ||
                !stripMathMacroOperand(ops[2], stride, denR, denTy) ||
                dTy != nTy || dTy != denTy || !extractEoFlagReg(flagMod, fReg))
                return reject("unsupported math.invm operands", a, b);
            const U32 need = mathScratchGrfCount(execSize, dTy == "hf");
            U32 sc = pickFreeGrfBlock(usedReg, need, 98u,
                                      scratchA64, scratchA64 ? (scratchA64 + 1u) : 0u);
            if (!sc) canReuseDstAsMathScratch(dstR, numR, need, sc);
            const bool isSimd32 = (execSize.rfind("(32|", 0) == 0) && (fReg[3] == '0');
            if (!sc) {
                GenReg dR;
                if (!parseGenReg(dstR, dR) || dR.reg < 0 || dR.sub != 0)
                    return reject("no free scratch GRF for math.invm", a, b);
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smov %s acc0.0<1>:%s %s\n"
                              "%smath.inv %s r%d.0<1>:%s %s\n"
                              "%smul %s %s acc0.0<%s>:%s r%d.0<%s>:%s\n"
                              "(W) mov (1|M0) %s<1>:%s %s\n",
                              prefix.c_str(), execSize.c_str(), dTy.c_str(), numR.c_str(),
                              prefix.c_str(), execSize.c_str(), dR.reg, dTy.c_str(), denR.c_str(),
                              prefix.c_str(), execSize.c_str(), dstR.c_str(), stride, dTy.c_str(), dR.reg, stride, dTy.c_str(),
                              fReg.c_str(), isSimd32 ? "ud" : "uw", isSimd32 ? "0xFFFFFFFF:ud" : "0xFFFF:uw");
                out += lineBuf;
                sawInvm = true;
                continue;
            }
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smath.inv %s r%u.0<1>:%s %s\n"
                          "%smul %s %s %s r%u.0<%s>:%s\n"
                          "(W) mov (1|M0) %s<1>:%s %s\n",
                          prefix.c_str(), execSize.c_str(), sc, dTy.c_str(), denR.c_str(),
                          prefix.c_str(), execSize.c_str(), dstR.c_str(), numR.c_str(), sc, stride, dTy.c_str(),
                          fReg.c_str(), isSimd32 ? "ud" : "uw", isSimd32 ? "0xFFFFFFFF:ud" : "0xFFFF:uw");
            out += lineBuf;
            sawInvm = true;
            continue;
        }
        if (op == "math.rsqrtm" && ops.size() == 2u) {
            std::string dstR, srcR, dTy, sTy, fReg;
            const char *stride = execStrideForMath(execSize);
            if (!stripMathMacroOperand(ops[0], "1", dstR, dTy) ||
                !stripMathMacroOperand(ops[1], stride, srcR, sTy) ||
                dTy != sTy || !extractEoFlagReg(flagMod, fReg))
                return reject("unsupported math.rsqrtm operands", a, b);
            const bool isSimd32 = (execSize.rfind("(32|", 0) == 0) && (fReg[3] == '0');
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smath.rsqt %s %s %s\n"
                          "(W) mov (1|M0) %s<1>:%s %s\n",
                          prefix.c_str(), execSize.c_str(), dstR.c_str(), srcR.c_str(),
                          fReg.c_str(), isSimd32 ? "ud" : "uw", isSimd32 ? "0xFFFFFFFF:ud" : "0xFFFF:uw");
            out += lineBuf;
            sawInvm = true;
            continue;
        }
        if (op == "madm") {
            if (!sawInvm) return reject("madm without preceding math.invm/rsqrtm", a, b);
            out += "nop\n";
            continue;
        }
        if (op == "mach") {
            if (!hasAccMul || ops.size() != 3u || !flagMod.empty() || execSize != accMulExec)
                return reject("mach without matching mul acc0", a, b);
            GenReg d, sa, sb;
            long long immB = 0;
            if (!parseGenReg(ops[0], d) || !parseGenReg(ops[1], sa) ||
                sa.reg != accMulA.reg || sa.sub != accMulA.sub)
                return reject("mach operand mismatch", a, b);
            std::string bHiReg;
            if (accMulBIsImm) {
                if (!parseImmInt(ops[2], immB)) return reject("mach imm mismatch", a, b);
                bHiReg = std::to_string((static_cast<U32>(immB) >> 16) & 0xFFFFu) + ":uw";
            } else {
                if (!parseGenReg(ops[2], sb) || sb.reg != accMulB.reg)
                    return reject("mach src1 mismatch", a, b);
                bHiReg = (sb.region == "<0;1,0>")
                    ? ("r" + std::to_string(sb.reg) + "." + std::to_string(sb.sub * 2 + 1) + "<0;1,0>:uw")
                    : ("r" + std::to_string(sb.reg) + "." + std::to_string(sb.sub * 2 + 1) + "<16;8,2>:uw");
            }
            U32 scMach = pickFreeGrfBlock(usedReg, mathScratchGrfCount(execSize, false), 98u,
                                          scratchA64, avoidA64Hi);
            if (!scMach && d.reg >= 0 && d.sub == 0 && d.reg != sa.reg && (accMulBIsImm || d.reg != sb.reg))
                scMach = static_cast<U32>(d.reg);
            if (!scMach) return reject("no free scratch GRF for mach", a, b);
            const char *mStride = execStrideForMath(execSize);
            const std::string aLoReg = (sa.region == "<0;1,0>")
                ? ("r" + std::to_string(sa.reg) + "." + std::to_string(sa.sub * 2) + "<0;1,0>:uw")
                : ("r" + std::to_string(sa.reg) + "." + std::to_string(sa.sub * 2) + "<16;8,2>:uw");
            std::snprintf(lineBuf, sizeof(lineBuf),
                          "%smul %s r%u.0<1>:ud %s %s\n"
                          "%sshl %s r%u.0<1>:ud r%u.0<%s>:ud 16:uw\n"
                          "%sadd %s r%d.%d%s:ud acc0.0<%s>:ud r%u.0<%s>:ud\n",
                          prefix.c_str(), execSize.c_str(), scMach, aLoReg.c_str(), bHiReg.c_str(),
                          prefix.c_str(), execSize.c_str(), scMach, scMach, mStride,
                          prefix.c_str(), execSize.c_str(), d.reg, d.sub, d.region.c_str(), mStride, scMach, mStride);
            out += lineBuf;
            hasAccMul = false;
            continue;
        }
        if (op == "mul" && ops.size() == 3u && flagMod.empty() &&
            ops[0].rfind("acc0", 0) == 0 &&
            (ops[2].find(":uw") != std::string::npos || ops[2].find(":w") != std::string::npos)) {
            GenReg sa, sb;
            long long immB = 0;
            if (parseGenReg(ops[1], sa) && parseGenReg(ops[2], sb)) {
                const std::string bLoReg = (sb.region == "<0;1,0>")
                    ? ("r" + std::to_string(sb.reg) + "." + std::to_string(sb.sub) + "<0;1,0>:uw")
                    : ("r" + std::to_string(sb.reg) + "." + std::to_string(sb.sub) + "<16;8,2>:uw");
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smul %s acc0.0<1>:ud r%d.%d%s:ud %s\n",
                              prefix.c_str(), execSize.c_str(), sa.reg, sa.sub, sa.region.c_str(), bLoReg.c_str());
                out += lineBuf;
                hasAccMul = true;
                accMulBIsImm = false;
                accMulExec = execSize;
                accMulA = sa;
                accMulB = sb;
                continue;
            } else if (parseGenReg(ops[1], sa) && parseImmInt(ops[2], immB)) {
                const U32 bLo16 = static_cast<U32>(immB) & 0xFFFFu;
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%smul %s acc0.0<1>:ud r%d.%d%s:ud %u:uw\n",
                              prefix.c_str(), execSize.c_str(), sa.reg, sa.sub, sa.region.c_str(), bLo16);
                out += lineBuf;
                hasAccMul = true;
                accMulBIsImm = true;
                accMulExec = execSize;
                accMulA = sa;
                accMulB = {};
                continue;
            }
        }
        if (hasAccWrEn || (!ops.empty() && ops[0].rfind("acc0", 0) == 0)) hasAccMul = false;
        if (op == "send" || op == "sendc" || op == "sends" || op == "sendsc") {
            const bool isSplit = (op == "sends" || op == "sendsc");
            const bool isCond  = (op == "sendc" || op == "sendsc");
            if ((!isSplit && ops.size() != 4u) || (isSplit && ops.size() != 5u))
                return reject("unexpected send operand count", a, b);
            std::string dst  = stripType(ops[0]);
            std::string src0 = stripType(ops[1]);
            std::string src1 = isSplit ? stripType(ops[2]) : "null";
            const std::string &exS   = isSplit ? ops[3] : ops[2];
            const std::string &descS = isSplit ? ops[4] : ops[3];
            char *endp = nullptr;
            U32 exVal = static_cast<U32>(std::strtoul(exS.c_str(), &endp, 0));
            if (!endp || *endp != '\0') return reject("non-immediate send exDesc", a, b);
            U32 descVal = static_cast<U32>(std::strtoul(descS.c_str(), &endp, 0));
            if (!endp || *endp != '\0') return reject("non-immediate send desc", a, b);
            const U32 sfidCode = exVal & 0xFu;
            const char *sfid = gen11SfidName(sfidCode);
            if (!sfid) return reject("unknown send SFID", a, b);
            U32 gen12Ex = exVal & ~0x3Fu;

            auto resolveVsBti = [&](U32 bti) -> U32 {
                if (opts.vsBufBaseVa && bti == opts.vsBufBti) return opts.vsBufBaseVa;
                if (opts.vsBuf1Va && bti == opts.vsBuf1Bti) return opts.vsBuf1Va;
                if (opts.vsBuf2Va && bti == opts.vsBuf2Bti) return opts.vsBuf2Va;
                if (opts.vsBuf3Va && bti == opts.vsBuf3Bti) return opts.vsBuf3Va;
                for (U32 ei = 0u; ei < 4u; ++ei) {
                    if (opts.vsBufExtraVa[ei] && bti == opts.vsBufExtraBti[ei])
                        return opts.vsBufExtraVa[ei];
                }
                return 0u;
            };

            auto resolvePsBufSlot = [&](U32 bti) -> int {
                if (isVertexShader) return -1;
                const U32 psBti0 = opts.psBuf0Bti ? opts.psBuf0Bti : 0x10u;
                const U32 psBti1 = opts.psBuf1Bti ? opts.psBuf1Bti : 0x11u;
                if (opts.psBuf0Va && bti == psBti0) return 0;
                if (opts.psBuf1Va && bti == psBti1) return 1;
                if (opts.psBuf2Va && opts.psBuf2Bti && bti == opts.psBuf2Bti) return 2;
                if (opts.psBuf3Va && opts.psBuf3Bti && bti == opts.psBuf3Bti) return 3;
                for (U32 ei = 0u; ei < 4u; ++ei) {
                    if (opts.psBufExtraVa[ei] && opts.psBufExtraBti[ei] && bti == opts.psBufExtraBti[ei])
                        return static_cast<int>(4u + ei);
                }
                return -1;
            };

            auto resolveBufBti = [&](U32 bti) -> U32 {
                if (isVertexShader) return resolveVsBti(bti);
                const U32 psBti0 = opts.psBuf0Bti ? opts.psBuf0Bti : 0x10u;
                const U32 psBti1 = opts.psBuf1Bti ? opts.psBuf1Bti : 0x11u;
                if (opts.psBuf0Va && bti == psBti0) return opts.psBuf0Va;
                if (opts.psBuf1Va && bti == psBti1) return opts.psBuf1Va;
                if (opts.psBuf2Va && opts.psBuf2Bti && bti == opts.psBuf2Bti) return opts.psBuf2Va;
                if (opts.psBuf3Va && opts.psBuf3Bti && bti == opts.psBuf3Bti) return opts.psBuf3Va;
                for (U32 ei = 0u; ei < 4u; ++ei) {
                    if (opts.psBufExtraVa[ei] && opts.psBufExtraBti[ei] && bti == opts.psBufExtraBti[ei])
                        return opts.psBufExtraVa[ei];
                }
                return 0u;
            };

            // VS / PS BTI untyped surface read (dc1, msg_type=1, BTI not stateless/SLM) -> A64 stateless untyped read (0x11)!
            // Fail-closed: NEVER allow an unmapped Gen11 dc1 BTI to leak to Tiger Lake silicon
            // (e.g. RenderBox ps1560 BTI 0x11 = sBase+384+17*4 = sBase+452 which aliases RT1 SURFACE_STATE DW1!).
            // Exempt 0xFF (stateless), 0xFD (coherent stateless), and 0xFE (SLM) from BTI remapping.
            const U32 dc1Bti = descVal & 0xFFu;
            if (sfidCode == 0xCu && dc1Bti != 0xFFu && dc1Bti != 0xFDu && dc1Bti != 0xFEu) {
                const U32 bti = dc1Bti;
                if (!isVertexShader && (opts.psUseNativeBtiBufs || opts.psIdentityBti)) {
                    U32 mappedBti = 16u;
                    if (opts.psIdentityBti) {
                        mappedBti = mapIdentityBti(bti);
                    } else {
                        const int slot = resolvePsBufSlot(bti);
                        mappedBti = (slot >= 0) ? static_cast<U32>(8 + slot) : 16u;
                    }
                    const U32 newDesc = (descVal & ~0xFFu) | mappedBti;
                    std::snprintf(lineBuf, sizeof(lineBuf), "%s%s.dc1 %s %s %s %s 0x%x 0x%08x%s\n",
                                  prefix.c_str(), isCond ? "sendc" : "send",
                                  execSize.c_str(), dst.c_str(), src0.c_str(), src1.c_str(),
                                  gen12Ex, newDesc, isEot ? " {EOT}" : "");
                    out += lineBuf;
                    if (isEot) sawEot = true;
                    continue;
                }
                const U32 msgType  = (descVal >> 14) & 0x1Fu;
                const U32 simd     = (descVal >> 12) & 3u;
                const bool hasHdr  = ((descVal >> 19) & 1u) != 0u;
                const U32 chanMask = (descVal >> 8) & 0xFu;
                const U32 chans    = ((chanMask & 1u) ? 0u : 1u) + ((chanMask & 2u) ? 0u : 1u) +
                                     ((chanMask & 4u) ? 0u : 1u) + ((chanMask & 8u) ? 0u : 1u);
                const U32 baseVa   = resolveBufBti(bti);
                const U32 sA64     = scratchA64;
                if (msgType != 0x01u || hasHdr || chans == 0u || !baseVa || !sA64)
                    return reject("dc1 BTI read unmapped or unsupported", a, b);
                if (execSize == "(16|M0)" && simd == 1u && chans == 1u) {
                    GenReg dReg, sReg, s1Reg;
                    if (!parseGenReg(dst, dReg) || !parseGenReg(src0, sReg) ||
                        dReg.reg < 0 || sReg.reg < 0)
                        return reject("dc1 SIMD16 bad dst/src0 reg", a, b);
                    int hiSrcReg = sReg.reg + 1;
                    if (isSplit && src1 != "null") {
                        if (!parseGenReg(src1, s1Reg) || s1Reg.reg < 0)
                            return reject("dc1 SIMD16 bad src1 reg", a, b);
                        hiSrcReg = s1Reg.reg;
                    }
                    if (hiSrcReg >= 128 || dReg.reg + 2 > 128)
                        return reject("dc1 SIMD16 reg out of range", a, b);
                    const bool hiClobberedByLo = (hiSrcReg == dReg.reg);
                    const bool loClobberedByHi = (sReg.reg == dReg.reg + 1);
                    if (hiClobberedByLo && loClobberedByHi)
                        return reject("dc1 SIMD16 cyclic dst/src overlap", a, b);
                    const U32 a64DescHalf = (2u << 25) | (1u << 20) | (0x11u << 14) | (2u << 12) |
                                            (chanMask << 8) | 0xFFu;
                    const char *mFirst  = hiClobberedByLo ? "(8|M8)" : "(8|M0)";
                    const char *mSecond = hiClobberedByLo ? "(8|M0)" : "(8|M8)";
                    const int sFirst    = hiClobberedByLo ? hiSrcReg : sReg.reg;
                    const int sSecond   = hiClobberedByLo ? sReg.reg : hiSrcReg;
                    const int dFirst    = hiClobberedByLo ? (dReg.reg + 1) : dReg.reg;
                    const int dSecond   = hiClobberedByLo ? dReg.reg : (dReg.reg + 1);
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%smov %s r%u.0<2>:ud 0x%08x:ud\n"
                                  "%smov %s r%u.1<2>:ud 0:ud\n"
                                  "%sadd %s r%u.0<2>:ud r%u.0<16;8,2>:ud r%d.0<8;8,1>:ud\n"
                                  "%s%s.dc1 %s r%d r%u null 0x0 0x%08x\n"
                                  "%smov %s r%u.0<2>:ud 0x%08x:ud\n"
                                  "%smov %s r%u.1<2>:ud 0:ud\n"
                                  "%sadd %s r%u.0<2>:ud r%u.0<16;8,2>:ud r%d.0<8;8,1>:ud\n"
                                  "%s%s.dc1 %s r%d r%u null 0x0 0x%08x%s\n",
                                  prefix.c_str(), mFirst, sA64, baseVa,
                                  prefix.c_str(), mFirst, sA64,
                                  prefix.c_str(), mFirst, sA64, sA64, sFirst,
                                  prefix.c_str(), isCond ? "sendc" : "send", mFirst, dFirst, sA64, a64DescHalf,
                                  prefix.c_str(), mSecond, sA64, baseVa,
                                  prefix.c_str(), mSecond, sA64,
                                  prefix.c_str(), mSecond, sA64, sA64, sSecond,
                                  prefix.c_str(), isCond ? "sendc" : "send", mSecond, dSecond,
                                  sA64, a64DescHalf, isEot ? " {EOT}" : "");
                    out += lineBuf;
                    if (isEot) sawEot = true;
                    continue;
                }
                if (!isSplit && simd == 2u &&
                    (execSize == "(8|M0)" || execSize == "(4|M0)" || execSize == "(2|M0)" || execSize == "(1|M0)")) {
                    const U32 a64Desc = (2u << 25) | (chans << 20) | (0x11u << 14) | (2u << 12) |
                                        (chanMask << 8) | 0xFFu;
                    if (execSize == "(1|M0)") {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%smov (1|M0) r%u.0<1>:ud 0x%08x:ud\n"
                                      "%smov (1|M0) r%u.1<1>:ud 0:ud\n"
                                      "%sadd (1|M0) r%u.0<1>:ud r%u.0<0;1,0>:ud %s.0<0;1,0>:ud\n"
                                      "%s%s.dc1 (1|M0) %s r%u null 0x0 0x%08x%s\n",
                                      prefix.c_str(), sA64, baseVa,
                                      prefix.c_str(), sA64,
                                      prefix.c_str(), sA64, sA64, src0.c_str(),
                                      prefix.c_str(), isCond ? "sendc" : "send",
                                      dst.c_str(), sA64, a64Desc, isEot ? " {EOT}" : "");
                    } else if (execSize == "(2|M0)") {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%smov (2|M0) r%u.0<2>:ud 0x%08x:ud\n"
                                      "%smov (2|M0) r%u.1<2>:ud 0:ud\n"
                                      "%sadd (2|M0) r%u.0<2>:ud r%u.0<4;2,2>:ud %s.0<2;2,1>:ud\n"
                                      "%s%s.dc1 (2|M0) %s r%u null 0x0 0x%08x%s\n",
                                      prefix.c_str(), sA64, baseVa,
                                      prefix.c_str(), sA64,
                                      prefix.c_str(), sA64, sA64, src0.c_str(),
                                      prefix.c_str(), isCond ? "sendc" : "send",
                                      dst.c_str(), sA64, a64Desc, isEot ? " {EOT}" : "");
                    } else if (execSize == "(4|M0)") {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%smov (4|M0) r%u.0<2>:ud 0x%08x:ud\n"
                                      "%smov (4|M0) r%u.1<2>:ud 0:ud\n"
                                      "%sadd (4|M0) r%u.0<2>:ud r%u.0<8;4,2>:ud %s.0<4;4,1>:ud\n"
                                      "%s%s.dc1 (4|M0) %s r%u null 0x0 0x%08x%s\n",
                                      prefix.c_str(), sA64, baseVa,
                                      prefix.c_str(), sA64,
                                      prefix.c_str(), sA64, sA64, src0.c_str(),
                                      prefix.c_str(), isCond ? "sendc" : "send",
                                      dst.c_str(), sA64, a64Desc, isEot ? " {EOT}" : "");
                    } else {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%smov (8|M0) r%u.0<2>:ud 0x%08x:ud\n"
                                      "%smov (8|M0) r%u.1<2>:ud 0:ud\n"
                                      "%sadd (8|M0) r%u.0<2>:ud r%u.0<16;8,2>:ud %s.0<8;8,1>:ud\n"
                                      "%s%s.dc1 (8|M0) %s r%u null 0x%x 0x%08x%s\n",
                                      prefix.c_str(), sA64, baseVa,
                                      prefix.c_str(), sA64,
                                      prefix.c_str(), sA64, sA64, src0.c_str(),
                                      prefix.c_str(), isCond ? "sendc" : "send",
                                      dst.c_str(), sA64, gen12Ex, a64Desc, isEot ? " {EOT}" : "");
                    }
                    out += lineBuf;
                    if (isEot) sawEot = true;
                    continue;
                }
                return reject("dc1 BTI read unsupported execSize/simd", a, b);
            }

            // VS / PS dc0 byte-gathering read OR oword block read -> Tiger Lake dc1 A64 read!
            // Check dc0 Scratch Block Read/Write (Desc[18]==1) & A32 stateless scratch (BTI 0xFF/0xFD),
            // Memory Fence (msgType 0x07), and SLM (BTI 0xFE) FIRST so Desc[7:0] is NEVER overwritten!
            if (sfidCode == 0xAu) {
                const U32 bti = descVal & 0xFFu;
                const bool isScratchBlock = (descVal & (1u << 18)) != 0u;
                const U32 msgType0 = (descVal >> 14) & 0x1Fu;
                if (!isVertexShader && (isScratchBlock || bti == 0xFFu || bti == 0xFDu)) {
                    if (outUsesScratch) *outUsesScratch = true;
                    std::snprintf(lineBuf, sizeof(lineBuf), "%s%s.dc0 %s %s %s %s 0x%x 0x%08x%s\n",
                                  prefix.c_str(), isCond ? "sendc" : "send",
                                  execSize.c_str(), dst.c_str(), src0.c_str(), src1.c_str(),
                                  gen12Ex, descVal, isEot ? " {EOT}" : "");
                    out += lineBuf;
                    if (isEot) sawEot = true;
                    continue;
                }
                if (!isVertexShader && ((!isScratchBlock && msgType0 == 0x07u) || bti == 0xFEu)) {
                    std::snprintf(lineBuf, sizeof(lineBuf), "%s%s.dc0 %s %s %s %s 0x%x 0x%08x%s\n",
                                  prefix.c_str(), isCond ? "sendc" : "send",
                                  execSize.c_str(), dst.c_str(), src0.c_str(), src1.c_str(),
                                  gen12Ex, descVal, isEot ? " {EOT}" : "");
                    out += lineBuf;
                    if (isEot) sawEot = true;
                    continue;
                }
                if (!isVertexShader && (opts.psUseNativeBtiBufs || opts.psIdentityBti)) {
                    U32 mappedBti = 16u;
                    if (opts.psIdentityBti) {
                        mappedBti = mapIdentityBti(bti);
                    } else {
                        const int slot = resolvePsBufSlot(bti);
                        mappedBti = (slot >= 0) ? static_cast<U32>(8 + slot) : 16u;
                    }
                    const U32 newDesc = (descVal & ~0xFFu) | mappedBti;
                    std::snprintf(lineBuf, sizeof(lineBuf), "%s%s.dc0 %s %s %s %s 0x%x 0x%08x%s\n",
                                  prefix.c_str(), isCond ? "sendc" : "send",
                                  execSize.c_str(), dst.c_str(), src0.c_str(), src1.c_str(),
                                  gen12Ex, newDesc, isEot ? " {EOT}" : "");
                    out += lineBuf;
                    if (isEot) sawEot = true;
                    continue;
                }
                const bool allowSplitDc0 = isSplit && (execSize == "(16|M0)");
                if ((isSplit && !allowSplitDc0) ||
                    (execSize != "(1|M0)" && execSize != "(2|M0)" && execSize != "(4|M0)" &&
                     execSize != "(8|M0)" && execSize != "(16|M0)"))
                    return reject("dc0 unsupported split/execSize", a, b);
                const U32 baseVa = resolveBufBti(bti);
                if (!baseVa || !scratchA64) return reject("dc0 unmapped BTI or no A64 scratch", a, b);
                const U32 msgType = (descVal >> 14) & 0x1Fu;
                const bool hasHdr = ((descVal >> 19) & 1u) != 0u;
                const U32 rlen = (descVal >> 20) & 0x1Fu;
                // Gen11 dc0 oword block read with header:
                //   msgType=0x00 (MSD0R_OWB):  unaligned oword block read (offset in bytes -> dc1 A64 subTy=0)
                //   msgType=0x01 (MSD0R_OWAB): aligned oword block read   (offset in 16B owords -> shl 4, dc1 A64 subTy=1)
                if ((msgType == 0x00u || msgType == 0x01u) && hasHdr && !isSplit && rlen >= 1u && rlen <= 4u) {
                    const bool isAligned = (msgType == 0x01u);
                    const U32 subTy = isAligned ? 1u : 0u;
                    const U32 a64OwbDesc = (1u << 25) | (rlen << 20) | (1u << 19) | (0x14u << 14) |
                                           (subTy << 11) | (descVal & 0x700u) | 0xFFu;
                    if (isAligned) {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "(W) mov (8|M0) r%u.0<1>:ud 0:ud\n"
                                      "(W) mov (1|M0) r%u.0<1>:ud 0x%08x:ud\n"
                                      "(W) shl (1|M0) r%u.0<1>:ud %s.2<0;1,0>:ud 4:uw\n"
                                      "(W) add (1|M0) r%u.0<1>:ud r%u.0<0;1,0>:ud r%u.0<0;1,0>:ud\n"
                                      "(W) %s.dc1 %s %s r%u null 0x0 0x%08x%s\n",
                                      scratchA64,
                                      scratchA64, baseVa,
                                      scratchA64 + 1u, src0.c_str(),
                                      scratchA64, scratchA64, scratchA64 + 1u,
                                      isCond ? "sendc" : "send", execSize.c_str(),
                                      dst.c_str(), scratchA64, a64OwbDesc, isEot ? " {EOT}" : "");
                    } else {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "(W) mov (8|M0) r%u.0<1>:ud 0:ud\n"
                                      "(W) mov (1|M0) r%u.0<1>:ud 0x%08x:ud\n"
                                      "(W) add (1|M0) r%u.0<1>:ud r%u.0<0;1,0>:ud %s.2<0;1,0>:ud\n"
                                      "(W) %s.dc1 %s %s r%u null 0x0 0x%08x%s\n",
                                      scratchA64,
                                      scratchA64, baseVa,
                                      scratchA64, scratchA64, src0.c_str(),
                                      isCond ? "sendc" : "send", execSize.c_str(),
                                      dst.c_str(), scratchA64, a64OwbDesc, isEot ? " {EOT}" : "");
                    }
                    out += lineBuf;
                    if (isEot) sawEot = true;
                    continue;
                }
                const U32 dataSz = (descVal >> 10) & 3u; // 0=8b, 1=16b, 2=32b
                if (execSize == "(16|M0)") {
                    GenReg dReg, sReg, s1Reg;
                    if (!parseGenReg(dst, dReg) || !parseGenReg(src0, sReg) ||
                        dReg.reg < 0 || sReg.reg < 0)
                        return reject("dc0 SIMD16 bad dst/src0 reg", a, b);
                    int hiSrcReg = sReg.reg + 1;
                    if (isSplit && src1 != "null") {
                        if (!parseGenReg(src1, s1Reg) || s1Reg.reg < 0)
                            return reject("dc0 SIMD16 bad src1 reg", a, b);
                        hiSrcReg = s1Reg.reg;
                    }
                    if (hiSrcReg >= 128) return reject("dc0 SIMD16 hiSrcReg out of range", a, b);
                    if (rlen > 1u && (rlen & 1u) != 0u) return reject("dc0 SIMD16 odd rlen", a, b);
                    const U32 rlenHalf = (rlen >= 2u) ? (rlen / 2u) : 1u;
                    if (dReg.reg + static_cast<int>(rlenHalf * 2u) > 128)
                        return reject("dc0 SIMD16 dst out of range", a, b);
                    const bool hiClobberedByLo = (hiSrcReg >= dReg.reg && hiSrcReg < dReg.reg + static_cast<int>(rlenHalf));
                    const bool loClobberedByHi = (sReg.reg >= dReg.reg + static_cast<int>(rlenHalf) &&
                                                  sReg.reg < dReg.reg + static_cast<int>(rlenHalf * 2u));
                    if (hiClobberedByLo && loClobberedByHi)
                        return reject("dc0 SIMD16 cyclic dst/src overlap", a, b);
                    const U32 a64DescHalf = (2u << 25) | (rlenHalf << 20) | (0x10u << 14) | (dataSz << 10) | 0xFFu;
                    const char *mFirst  = hiClobberedByLo ? "(8|M8)" : "(8|M0)";
                    const char *mSecond = hiClobberedByLo ? "(8|M0)" : "(8|M8)";
                    const int sFirst    = hiClobberedByLo ? hiSrcReg : sReg.reg;
                    const int sSecond   = hiClobberedByLo ? sReg.reg : hiSrcReg;
                    const int dFirst    = hiClobberedByLo ? (dReg.reg + static_cast<int>(rlenHalf)) : dReg.reg;
                    const int dSecond   = hiClobberedByLo ? dReg.reg : (dReg.reg + static_cast<int>(rlenHalf));
                    std::snprintf(lineBuf, sizeof(lineBuf),
                                  "%smov %s r%u.0<2>:ud 0x%08x:ud\n"
                                  "%smov %s r%u.1<2>:ud 0:ud\n"
                                  "%sadd %s r%u.0<2>:ud r%u.0<16;8,2>:ud r%d.0<8;8,1>:ud\n"
                                  "%s%s.dc1 %s r%d r%u null 0x0 0x%08x\n"
                                  "%smov %s r%u.0<2>:ud 0x%08x:ud\n"
                                  "%smov %s r%u.1<2>:ud 0:ud\n"
                                  "%sadd %s r%u.0<2>:ud r%u.0<16;8,2>:ud r%d.0<8;8,1>:ud\n"
                                  "%s%s.dc1 %s r%d r%u null 0x0 0x%08x%s\n",
                                  prefix.c_str(), mFirst, scratchA64, baseVa,
                                  prefix.c_str(), mFirst, scratchA64,
                                  prefix.c_str(), mFirst, scratchA64, scratchA64, sFirst,
                                  prefix.c_str(), isCond ? "sendc" : "send", mFirst, dFirst, scratchA64, a64DescHalf,
                                  prefix.c_str(), mSecond, scratchA64, baseVa,
                                  prefix.c_str(), mSecond, scratchA64,
                                  prefix.c_str(), mSecond, scratchA64, scratchA64, sSecond,
                                  prefix.c_str(), isCond ? "sendc" : "send", mSecond, dSecond,
                                  scratchA64, a64DescHalf, isEot ? " {EOT}" : "");
                } else {
                    const U32 a64Desc = (2u << 25) | ((rlen ? rlen : 1u) << 20) | (0x10u << 14) | (dataSz << 10) | 0xFFu;
                    if (execSize == "(1|M0)") {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "(W) mov (1|M0) r%u.0<1>:ud 0x%08x:ud\n"
                                      "(W) mov (1|M0) r%u.1<1>:ud 0:ud\n"
                                      "(W) add (1|M0) r%u.0<1>:ud r%u.0<0;1,0>:ud %s.0<0;1,0>:ud\n"
                                      "(W) send.dc1 (1|M0) %s r%u null 0x0 0x%08x%s\n",
                                      scratchA64, baseVa,
                                      scratchA64,
                                      scratchA64, scratchA64, src0.c_str(),
                                      dst.c_str(), scratchA64, a64Desc, isEot ? " {EOT}" : "");
                    } else if (execSize == "(2|M0)") {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "(W) mov (2|M0) r%u.0<2>:ud 0x%08x:ud\n"
                                      "(W) mov (2|M0) r%u.1<2>:ud 0:ud\n"
                                      "(W) add (2|M0) r%u.0<2>:ud r%u.0<4;2,2>:ud %s.0<2;2,1>:ud\n"
                                      "(W) send.dc1 (2|M0) %s r%u null 0x0 0x%08x%s\n",
                                      scratchA64, baseVa,
                                      scratchA64,
                                      scratchA64, scratchA64, src0.c_str(),
                                      dst.c_str(), scratchA64, a64Desc, isEot ? " {EOT}" : "");
                    } else if (execSize == "(4|M0)") {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%smov (4|M0) r%u.0<2>:ud 0x%08x:ud\n"
                                      "%smov (4|M0) r%u.1<2>:ud 0:ud\n"
                                      "%sadd (4|M0) r%u.0<2>:ud r%u.0<8;4,2>:ud %s.0<4;4,1>:ud\n"
                                      "%s%s.dc1 (4|M0) %s r%u null 0x0 0x%08x%s\n",
                                      prefix.c_str(), scratchA64, baseVa,
                                      prefix.c_str(), scratchA64,
                                      prefix.c_str(), scratchA64, scratchA64, src0.c_str(),
                                      prefix.c_str(), isCond ? "sendc" : "send",
                                      dst.c_str(), scratchA64, a64Desc, isEot ? " {EOT}" : "");
                    } else {
                        std::snprintf(lineBuf, sizeof(lineBuf),
                                      "%smov (8|M0) r%u.0<2>:ud 0x%08x:ud\n"
                                      "%smov (8|M0) r%u.1<2>:ud 0:ud\n"
                                      "%sadd (8|M0) r%u.0<2>:ud r%u.0<16;8,2>:ud %s.0<8;8,1>:ud\n"
                                      "%s%s.dc1 (8|M0) %s r%u null 0x0 0x%08x%s\n",
                                      prefix.c_str(), scratchA64, baseVa,
                                      prefix.c_str(), scratchA64,
                                      prefix.c_str(), scratchA64, scratchA64, src0.c_str(),
                                      prefix.c_str(), isCond ? "sendc" : "send",
                                      dst.c_str(), scratchA64, a64Desc, isEot ? " {EOT}" : "");
                    }
                }
                out += lineBuf;
                if (isEot) sawEot = true;
                continue;
            }

            // PS dcro (Constant Cache / Read-Only Data Cache, sfid 0x9): remap BTI safely in native/identity BTI modes.
            if (!isVertexShader && sfidCode == 0x9u) {
                const U32 bti = descVal & 0xFFu;
                if (bti != 0xFFu && bti != 0xFDu && bti != 0xFEu) {
                    if (opts.psUseNativeBtiBufs || opts.psIdentityBti) {
                        U32 mappedBti = 16u;
                        if (opts.psIdentityBti) {
                            mappedBti = mapIdentityBti(bti);
                        } else {
                            const int slot = resolvePsBufSlot(bti);
                            mappedBti = (slot >= 0) ? static_cast<U32>(8 + slot) : 16u;
                        }
                        descVal = (descVal & ~0xFFu) | mappedBti;
                    } else {
                        return reject("dcro BTI read requires native BTI mode", a, b);
                    }
                }
            }

            // Safety gate: distinguish A64 dc1 accesses (msgType >= 0x10, requires allowA64) from
            // PS A32 stateless per-thread scratch space (BTI 0xFF/0xFD, msgType 0x01/0x09/0x04/0x0C):
            // ALWAYS set *outUsesScratch = true on PS A32 scratch (even if allowA64 && !psUseNativeBtiBufs!).
            if (sfidCode == 0xCu && (dc1Bti == 0xFFu || dc1Bti == 0xFDu)) {
                const U32 msgType = (descVal >> 14) & 0x1Fu;
                const bool isA32Scratch = (!isVertexShader &&
                                           (msgType == 0x01u || msgType == 0x09u ||
                                            msgType == 0x04u || msgType == 0x0Cu));
                if (isA32Scratch) {
                    if (outUsesScratch) *outUsesScratch = true;
                } else if (!opts.allowA64) {
                    return reject("dc1 stateless A64 requires allowA64", a, b);
                }
            }

            // Safety gate + RT BTI normalization for PS hdc.rc (sfid 0x5):
            // When RT1 is active (opts.hasRt1), Apple's RT1 (BTI 1) ALWAYS maps to Stage 4 RT1 (BTI 2)
            // so RT1-only mask/clip draws (e.g. RenderBox) never clobber RT0 (BTI 0)!
            // When single-RT (!opts.hasRt1), single-RT shaders bound at BTI 1 remap -> BTI 0 if !psUsesRt0,
            // else safe sink BTI 63 (psIdentityBti, avoids colliding with bti64[2]) or BTI 2 (legacy SURFTYPE_NULL).
            if (!isVertexShader && sfidCode == 0x5u) {
                const U32 bti = descVal & 0xFFu;
                if (bti > 1u) {
                    if (opts.psIdentityBti) {
                        descVal = (descVal & ~0xFFu) | 63u;
                    } else if (opts.psUseNativeBtiBufs) {
                        descVal = (descVal & ~0xFFu) | 16u;
                    } else {
                        return reject("hdc.rc BTI > 1 without native BTI", a, b);
                    }
                } else if (bti == 1u) {
                    if (opts.hasRt1) {
                        descVal = (descVal & ~0xFFu) | 0x02u;
                    } else if (psUsesRt0) {
                        descVal = (descVal & ~0xFFu) | (opts.psIdentityBti ? 63u : 0x02u);
                    } else {
                        descVal = (descVal & ~0xFFu);
                    }
                }
            }

            // PS sampler message (smpl): preserve BTIs [1..62] in bti64 psIdentityBti mode (63 = SURFTYPE_NULL),
            // or remap up to 6 packed Apple texture BTIs -> Stage 4 BTIs 1, 3, 4, 5, 6, 7!
            if (!isVertexShader && sfidCode == 0x2u) {
                const U32 bti = descVal & 0xFFu;
                const U32 sampIdx = (descVal >> 8) & 0xFu;
                const U32 maxSamp = opts.psAllow16Samplers ? 16u : 4u;
                U32 mappedBti = 0u;
                bool isNullSink = false;
                if (opts.psIdentityBti) {
                    mappedBti = mapIdentityBti(bti);
                    isNullSink = (mappedBti == 63u);
                } else {
                    const U32 texBtis[6] = {
                        opts.psTexBti & 0xFFu,
                        (opts.psTexBti >> 8) & 0xFFu,
                        (opts.psTexBti >> 16) & 0xFFu,
                        (opts.psTexBti >> 24) & 0xFFu,
                        opts.psTexExtraBti & 0xFFu,
                        (opts.psTexExtraBti >> 8) & 0xFFu,
                    };
                    static constexpr U32 kStage4TexBti[6] = {1u, 3u, 4u, 5u, 6u, 7u};
                    for (U32 ti = 0u; ti < 6u; ++ti) {
                        if (texBtis[ti] && bti == texBtis[ti]) {
                            mappedBti = kStage4TexBti[ti];
                            break;
                        }
                    }
                    if (!mappedBti) {
                        if (opts.psUseNativeBtiBufs) {
                            mappedBti = 16u;
                            isNullSink = true;
                        } else {
                            return reject("smpl unmapped texture BTI", a, b);
                        }
                    }
                }
                if (sampIdx >= maxSamp) {
                    if (isNullSink) {
                        descVal = (descVal & ~0xFFFu) | mappedBti;
                    } else {
                        return reject("smpl sampler index exceeds maxSamp", a, b);
                    }
                } else {
                    descVal = (descVal & ~0xFFu) | mappedBti;
                }
            } else if (isVertexShader && sfidCode == 0x2u) {
                // Wave 133: Hardware VS sampler message (smpl, e.g. Apple Maps 3D globe/label matrix palette):
                // identity-map BTIs [1..62] into Stage 4 bti64 (with BTI 63 SURFTYPE_NULL sink) and clamp sampler to 0..3.
                const U32 bti = descVal & 0xFFu;
                const U32 sampIdx = (descVal >> 8) & 0xFu;
                const U32 mappedBti = (bti >= 1u && bti < 63u) ? bti : 63u;
                const U32 mappedSamp = (sampIdx < 4u) ? sampIdx : 0u;
                descVal = (descVal & ~0xFFFu) | (mappedSamp << 8) | mappedBti;
            }

            // Wave 132: Gen12 (Tiger Lake 12p1) forbids predicated {EOT} on sendc.rc: when all lanes
            // of (fX.Y) are 0 (all 8/16 pixels discarded by discard_fragment(), e.g. Apple Maps 368B/2976B PS),
            // a predicated sendc.rc {EOT} is skipped and falls off the shader end -> permanent RCS0 GPU hang!
            // Split into predicated RT write (LastRT=0, no EOT) + unpredicated SURFTYPE_NULL (BTI 63, LastRT=1, EOT).
            if (!isVertexShader && sfidCode == 0x5u && isEot && prefix.find('f') != std::string::npos) {
                const U32 noLastDesc  = descVal & ~0x1000u;
                const U32 nullEotDesc = (descVal & ~0xFFu) | 63u | 0x1000u;
                std::snprintf(lineBuf, sizeof(lineBuf),
                              "%s%s.%s %s %s %s %s 0x%x 0x%08x\n"
                              "(W) %s.%s %s %s %s %s 0x%x 0x%08x {EOT}\n",
                              prefix.c_str(), isCond ? "sendc" : "send", sfid,
                              execSize.c_str(), dst.c_str(), src0.c_str(), src1.c_str(),
                              gen12Ex, noLastDesc,
                              isCond ? "sendc" : "send", sfid,
                              execSize.c_str(), dst.c_str(), src0.c_str(), src1.c_str(),
                              gen12Ex, nullEotDesc);
            } else {
                std::snprintf(lineBuf, sizeof(lineBuf), "%s%s.%s %s %s %s %s 0x%x 0x%08x%s\n",
                              prefix.c_str(), isCond ? "sendc" : "send", sfid,
                              execSize.c_str(), dst.c_str(), src0.c_str(), src1.c_str(),
                              gen12Ex, descVal, isEot ? " {EOT}" : "");
            }
            out += lineBuf;
            if (isEot) sawEot = true;
            continue;
        }
        if (op[0] == 'd' && lowerDpOp(prefix, op, execSize, flagMod, ops, usedReg, 98u, scratchA64, avoidA64Hi, out, accWrSuffix))
            continue;

        if ((op[0] == 'l' || op[0] == 'p') &&
            lowerLinePlnOp(prefix, op, execSize, flagMod, ops, usedReg, 98u, scratchA64, avoidA64Hi, out, accWrSuffix))
            continue;

        // Lower 64-bit integer & pointer ops (:q/:uq -> exact 32-bit lo+hi preserving upper 32 bits!).
        bool lineHasQ = false;
        for (const auto &operand : ops) {
            if (hasQTypeSuffix(operand)) { lineHasQ = true; break; }
        }
        if (lineHasQ && lowerSharedQOp(prefix, op, execSize, flagMod, ops, usedReg, 98u, scratchA64, avoidA64Hi,
                                       true, hasAccMul, out, false))
            continue;

        // Lower Gen11 32x32 integer multiply (illegal on Tiger Lake 12p1) for (1|M0), (2|M0), (4|M*), (8|M*), and (16|M*).
        if (op == "mul" && lowerInt32Mul(prefix, execSize, flagMod, ops, usedReg, 98u,
                                         scratchA64 ? scratchA64 : 100u, 0u, 0u, out))
            continue;

        // Legality gate for 3D shaders on Tiger Lake 12p1
        if (op == "lrp" || op == "lrp.sat" || op == "math.invm" || op == "math.rsqrtm" ||
            op == "dp4" || op == "dp4.sat" || op == "dp3" || op == "dp3.sat" ||
            op == "dp2" || op == "dp2.sat" || op == "dph" || op == "dph.sat" ||
            op == "line" || op == "line.sat" || op == "pln" || op == "pln.sat")
            return reject("unlowered removed Gen11 op", a, b);
        if (lineHasQ) {
            for (const auto &operand : ops) {
                if (operand == "null:q" || operand == "null:uq" ||
                    operand == "null<1>:q" || operand == "null<1>:uq")
                    return reject("unlowered 64-bit null operand", a, b);
                GenReg r;
                const std::string opNoNeg = (!operand.empty() && operand[0] == '-') ? operand.substr(1) : operand;
                if (parseGenReg(opNoNeg, r) && (r.type == "q" || r.type == "uq"))
                    return reject("unlowered 64-bit :q/:uq operand", a, b);
            }
        }
        if (op == "mul" && ops.size() == 3u) {
            GenReg s0, s1;
            long long immChk = 0;
            const std::string s0Chk = (ops[1].size() > 1u && ops[1][0] == '-') ? ops[1].substr(1) : ops[1];
            const std::string s1Chk = (ops[2].size() > 1u && ops[2][0] == '-') ? ops[2].substr(1) : ops[2];
            if (parseGenReg(s0Chk, s0) && (s0.type == "d" || s0.type == "ud")) {
                if (parseGenReg(s1Chk, s1) && (s1.type == "d" || s1.type == "ud"))
                    return reject("unlowered 32x32 integer mul", a, b);
                if (parseImmInt(ops[2], immChk) &&
                    (ops[2].find(":d") != std::string::npos || ops[2].find(":ud") != std::string::npos))
                    return reject("unlowered 32x32 imm integer mul", a, b);
            }
        }
        if ((op == "mad" || op == "mad.sat" || op == "csel" || op == "csel.sat" ||
             op == "bfe" || op == "bfi2") && ops.size() == 4u) {
            for (size_t si = 1u; si <= 2u; ++si) {
                size_t p2 = ops[si].find("<2;1>");
                if (p2 != std::string::npos) ops[si].replace(p2, 5u, "<1;1>");
            }
            auto &s2 = ops[3];
            size_t lt = s2.find('<'), sc = (lt != std::string::npos) ? s2.find(';', lt) : std::string::npos;
            size_t gt = (sc != std::string::npos) ? s2.find('>', sc) : std::string::npos;
            if (lt != std::string::npos && sc != std::string::npos && gt != std::string::npos)
                s2.erase(lt + 1u, sc - lt);
        }
        out += prefix;
        out += op;
        out += ' ';
        out += execSize;
        out += ' ';
        out += flagMod;
        for (size_t k = 0; k < ops.size(); ++k) { if (k) out += ' '; out += ops[k]; }
        if (isEot) sawEot = true;
        out += instOptSuffix;
        out += '\n';
    }
    if (!sawEot) {
        if (outReason) *outReason = "missing EOT instruction";
        return false;
    }
    if (outHasRtRead) *outHasRtRead = psHasRtRead;
    if (outSimdOverride) *outSimdOverride = psSimdOverride;
    outGen12Asm = std::move(out);
    return true;
}

#ifdef IGGT_HAS_IGA
inline iga_context_t sharedIgaContext(iga_gen_t gen) {
    if (gen == IGA_GEN11) {
        static iga_context_t gCtx11 = nullptr;
        if (!gCtx11) {
            iga_context_options_t o = IGA_CONTEXT_OPTIONS_INIT(IGA_GEN11);
            if (iga_context_create(&o, &gCtx11) != IGA_SUCCESS) gCtx11 = nullptr;
        }
        return gCtx11;
    }
    static iga_context_t gCtx12 = nullptr;
    if (!gCtx12) {
        iga_context_options_t o = IGA_CONTEXT_OPTIONS_INIT(IGA_GEN12p1);
        if (iga_context_create(&o, &gCtx12) != IGA_SUCCESS) gCtx12 = nullptr;
    }
    return gCtx12;
}

inline bool translateGen11RenderBinaryToGen12(const unsigned char *gen11Bin, U32 gen11Bytes,
                                              bool isVertexShader,
                                              const RenderTranslateOptions &opts,
                                              std::vector<unsigned char> &outGen12Bin,
                                              std::string *outError = nullptr,
                                              bool *outHasRtRead = nullptr,
                                              U32 *outSimdOverride = nullptr,
                                              bool *outUsesScratch = nullptr) {
    outGen12Bin.clear();
    if (outHasRtRead) *outHasRtRead = false;
    if (outSimdOverride) *outSimdOverride = 0u;
    if (outUsesScratch) *outUsesScratch = false;
    if (!gen11Bin || !gen11Bytes) return false;
    iga_context_t dctx = sharedIgaContext(IGA_GEN11);
    if (!dctx) return false;
    iga_disassemble_options_t dopts = {};
    dopts.cb = sizeof(dopts);
    char *disText = nullptr;
    const auto dst = iga_context_disassemble(dctx, &dopts, gen11Bin, gen11Bytes, nullptr, nullptr, &disText);
    if (dst != IGA_SUCCESS || !disText) return false;
    std::string gen11Asm(disText);

    std::string gen12Asm;
    std::string rejectReason;
    if (!translateGen11RenderShaderAsm(gen11Asm, isVertexShader, opts, gen12Asm,
                                       outHasRtRead, outSimdOverride, outUsesScratch,
                                       outError ? &rejectReason : nullptr)) {
        if (outError) {
            *outError = rejectReason.empty()
                ? std::string("translateGen11RenderShaderAsm rejected shader")
                : ("translateGen11RenderShaderAsm rejected shader: " + rejectReason);
        }
        return false;
    }
    iga_context_t actx = sharedIgaContext(IGA_GEN12p1);
    if (!actx) return false;
    iga_assemble_options_t aopts = IGA_ASSEMBLE_OPTIONS_INIT();
    aopts.encoder_opts = IGA_ENCODER_OPT_AUTO_DEPENDENCIES;
    void *bits = nullptr; uint32_t bytes = 0;
    const auto ast = iga_context_assemble(actx, &aopts, gen12Asm.c_str(), &bits, &bytes);
    if (ast != IGA_SUCCESS || !bits || !bytes || (bytes & 15u)) {
        if (outError) {
            std::ostringstream err;
            err << "iga_context_assemble(3D) failed:";
            const iga_diagnostic_t *diags = nullptr; uint32_t ndiags = 0;
            iga_context_get_errors(actx, &diags, &ndiags);
            for (uint32_t i = 0; i < ndiags; ++i) err << " L" << diags[i].line << ":" << diags[i].message;
            *outError = err.str();
        }
        return false;
    }
    outGen12Bin.assign(static_cast<const unsigned char *>(bits),
                       static_cast<const unsigned char *>(bits) + bytes);
    return true;
}

// End-to-end binary translation: Gen11 binary -> IGA_GEN11 disasm -> Gen12p1 rewriter -> IGA_GEN12p1 binary.
inline bool translateGen11BinaryToGen12(const ComputePlan &plan,
                                        std::vector<unsigned char> &outGen12Bin,
                                        std::string *outError = nullptr,
                                        U32 *outTexWriteBtiMask = nullptr,
                                        U32 *outTexReadBtiMask = nullptr) {
    outGen12Bin.clear();
    if (outTexWriteBtiMask) *outTexWriteBtiMask = 0u;
    if (outTexReadBtiMask) *outTexReadBtiMask = 0u;
    if (!plan.valid || !plan.kernelBytes) return false;

    // 1. Disassemble Gen11 binary with Intel IGA_GEN11.
    iga_context_t dctx = sharedIgaContext(IGA_GEN11);
    if (!dctx) {
        if (outError) *outError = "iga_context_create(IGA_GEN11) failed";
        return false;
    }
    iga_disassemble_options_t dopts = {};
    dopts.cb = sizeof(dopts);
    dopts.formatting_opts = 0;
    char *disText = nullptr;
    const auto dst = iga_context_disassemble(dctx, &dopts, plan.kernel, plan.kernelBytes, nullptr, nullptr, &disText);
    if (dst != IGA_SUCCESS || !disText) {
        if (outError) *outError = "iga_context_disassemble(IGA_GEN11) failed";
        return false;
    }
    std::string gen11Asm(disText);

    // 2. Rewrite Gen11 assembly -> Tiger Lake 12p1 assembly.
    std::string gen12Asm;
    std::string rejectReason;
    if (!translateGen11ToGen12Asm(gen11Asm, plan.curbe, plan.curbeDwords,
                                  plan.threadsPerGroup, plan.groupCountY, gen12Asm,
                                  plan.simd16,
                                  plan.hasLocalPayload ? plan.localR1 : nullptr,
                                  plan.hasLocalPayload ? plan.localR2 : nullptr,
                                  plan.simdWidth, plan.useRawIndirect,
                                  outTexWriteBtiMask, outTexReadBtiMask,
                                  outError ? &rejectReason : nullptr)) {
        if (outError) {
            *outError = rejectReason.empty()
                ? std::string("translateGen11ToGen12Asm rejected kernel")
                : ("translateGen11ToGen12Asm rejected kernel: " + rejectReason);
        }
        return false;
    }

    // 3. Assemble Tiger Lake 12p1 binary with automatic SWSB dependencies.
    iga_context_t actx = sharedIgaContext(IGA_GEN12p1);
    if (!actx) {
        if (outError) *outError = "iga_context_create(IGA_GEN12p1) failed";
        return false;
    }
    iga_assemble_options_t aopts = IGA_ASSEMBLE_OPTIONS_INIT();
    aopts.encoder_opts = IGA_ENCODER_OPT_AUTO_DEPENDENCIES;
    void *bits = nullptr;
    uint32_t bytes = 0;
    const auto ast = iga_context_assemble(actx, &aopts, gen12Asm.c_str(), &bits, &bytes);
    if (ast != IGA_SUCCESS || !bits || !bytes || (bytes & 15u)) {
        if (outError) {
            std::ostringstream err;
            err << "iga_context_assemble(IGA_GEN12p1) failed:";
            const iga_diagnostic_t *diags = nullptr; uint32_t ndiags = 0;
            iga_context_get_errors(actx, &diags, &ndiags);
            for (uint32_t i = 0; i < ndiags; ++i)
                err << " L" << diags[i].line << ":" << diags[i].message;
            *outError = err.str();
        }
        return false;
    }
    outGen12Bin.assign(static_cast<const unsigned char *>(bits),
                       static_cast<const unsigned char *>(bits) + bytes);
    return true;
}
#endif
} // namespace IntelGtConnection
