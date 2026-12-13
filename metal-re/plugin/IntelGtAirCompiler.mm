// SPDX-License-Identifier: MIT
// Zero-dependency in-process Apple .metallib (MTLB / Universal FAT) & LLVM AIR
// bitcode (BC\xc0\xde) decoder + Tiger Lake (Gen12 12p1) GEN ISA compiler.
#include "IntelGtAirCompiler.h"
#include "IntelGtShaderCompiler.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace {

static uint16_t rdU16LE(const uint8_t *p) {
    return static_cast<uint16_t>(p[0] | (static_cast<uint16_t>(p[1]) << 8));
}
static uint32_t rdU32LE(const uint8_t *p) {
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}
static uint32_t rdU32BE(const uint8_t *p) {
    return (static_cast<uint32_t>(p[0]) << 24) | (static_cast<uint32_t>(p[1]) << 16) |
           (static_cast<uint32_t>(p[2]) << 8) | static_cast<uint32_t>(p[3]);
}
static uint64_t rdU64LE(const uint8_t *p) {
    return static_cast<uint64_t>(rdU32LE(p)) | (static_cast<uint64_t>(rdU32LE(p + 4)) << 32);
}

// ===== 1. LLVM Bitstream Reader (Standard BC\xc0\xde) =====

struct AbbrevOp {
    bool isLiteral = false;
    uint64_t literal = 0;
    uint32_t encoding = 0; // 1=Fixed, 2=VBR, 3=Array, 4=Char6, 5=Blob
    uint32_t extra = 0;
};
using Abbrev = std::vector<AbbrevOp>;

class BitReader {
public:
    const uint8_t *data = nullptr;
    size_t sizeBytes = 0;
    size_t bitPos = 0;
    bool overflowed = false;

    BitReader(const uint8_t *d, size_t n) : data(d), sizeBytes(n) {}

    bool atEnd(size_t endBit) const { return overflowed || bitPos >= endBit; }

    uint64_t readBits(uint32_t n) {
        if (n == 0) return 0;
        if (n > 64 || bitPos + n > sizeBytes * 8) { overflowed = true; return 0; }
        uint64_t out = 0;
        uint32_t got = 0;
        while (got < n) {
            size_t byteIdx = bitPos >> 3;
            uint32_t bitOff = static_cast<uint32_t>(bitPos & 7);
            uint32_t take = std::min(n - got, 8u - bitOff);
            uint64_t mask = (1ull << take) - 1ull;
            uint64_t chunk = (static_cast<uint64_t>(data[byteIdx]) >> bitOff) & mask;
            out |= (chunk << got);
            bitPos += take;
            got += take;
        }
        return out;
    }

    uint64_t readVBR(uint32_t width) {
        if (width < 2 || width > 32) { overflowed = true; return 0; }
        uint64_t res = 0;
        uint32_t shift = 0;
        const uint64_t contBit = 1ull << (width - 1);
        const uint64_t valMask = contBit - 1ull;
        for (int iter = 0; iter < 16; ++iter) {
            uint64_t piece = readBits(width);
            if (overflowed) return 0;
            if (shift < 64) res |= (piece & valMask) << shift;
            if ((piece & contBit) == 0) return res;
            shift += (width - 1);
        }
        overflowed = true;
        return 0;
    }

    void align32() {
        size_t rem = bitPos & 31u;
        if (rem != 0) bitPos += (32u - rem);
        if (bitPos > sizeBytes * 8) overflowed = true;
    }

    static char decodeChar6(uint32_t v) {
        if (v < 26) return static_cast<char>('a' + v);
        if (v < 52) return static_cast<char>('A' + (v - 26));
        if (v < 62) return static_cast<char>('0' + (v - 52));
        if (v == 62) return '.';
        if (v == 63) return '_';
        return '?';
    }

    Abbrev readAbbrevDef() {
        uint64_t nops = readVBR(5);
        Abbrev ab;
        if (nops > 256 || overflowed) { overflowed = true; return ab; }
        ab.reserve(static_cast<size_t>(nops));
        for (uint64_t i = 0; i < nops && !overflowed; ++i) {
            AbbrevOp op;
            op.isLiteral = (readBits(1) != 0);
            if (op.isLiteral) {
                op.literal = readVBR(8);
            } else {
                op.encoding = static_cast<uint32_t>(readBits(3));
                if (op.encoding == 1 || op.encoding == 2)
                    op.extra = static_cast<uint32_t>(readVBR(5));
            }
            ab.push_back(op);
        }
        return ab;
    }

    bool readAbbrevRecord(const Abbrev &ab, uint32_t &outCode,
                          std::vector<uint64_t> &ops, std::string &blob) {
        ops.clear();
        blob.clear();
        std::vector<uint64_t> all;
        auto readSingle = [&](const AbbrevOp &op) -> uint64_t {
            if (op.isLiteral) return op.literal;
            switch (op.encoding) {
                case 1: return readBits(op.extra);
                case 2: return readVBR(op.extra);
                case 4: return static_cast<uint64_t>(static_cast<unsigned char>(decodeChar6(static_cast<uint32_t>(readBits(6)))));
                default: return 0;
            }
        };
        for (size_t i = 0; i < ab.size() && !overflowed; ++i) {
            const AbbrevOp &op = ab[i];
            if (!op.isLiteral && op.encoding == 3) { // Array
                if (i + 1 >= ab.size()) { overflowed = true; return false; }
                uint64_t len = readVBR(6);
                if (len > 1024 * 1024) { overflowed = true; return false; }
                const AbbrevOp &eltOp = ab[++i];
                for (uint64_t k = 0; k < len && !overflowed; ++k) all.push_back(readSingle(eltOp));
            } else if (!op.isLiteral && op.encoding == 5) { // Blob
                uint64_t len = readVBR(6);
                align32();
                size_t byteOff = bitPos >> 3;
                if (byteOff > sizeBytes || len > sizeBytes - byteOff) { overflowed = true; return false; }
                blob.assign(reinterpret_cast<const char *>(data + byteOff), static_cast<size_t>(len));
                bitPos += static_cast<size_t>(len) * 8u;
                align32();
            } else {
                all.push_back(readSingle(op));
            }
        }
        if (overflowed || all.empty()) return false;
        outCode = static_cast<uint32_t>(all[0]);
        ops.assign(all.begin() + 1, all.end());
        return true;
    }

    bool readUnabbrevRecord(uint32_t &outCode, std::vector<uint64_t> &ops) {
        ops.clear();
        outCode = static_cast<uint32_t>(readVBR(6));
        uint64_t nops = readVBR(6);
        if (nops > 65536 || overflowed) { overflowed = true; return false; }
        ops.reserve(static_cast<size_t>(nops));
        for (uint64_t i = 0; i < nops && !overflowed; ++i) ops.push_back(readVBR(6));
        return !overflowed;
    }
};

// ===== 2. Decoded LLVM AIR IR Representation =====

struct LlvmType {
    enum Kind { Void, Float, Half, Double, Int, Pointer, Vector, Struct, Array, Function, Other };
    Kind kind = Other;
    uint32_t bits = 0;     // Int width
    uint32_t count = 0;    // Vector/Array length
    uint32_t elemTy = 0;   // Pointer/Vector/Array element type index (or return type for Function)
    uint32_t addrSpace = 0;
    std::vector<uint32_t> members; // Struct fields or Function params
};

struct LlvmConst {
    uint32_t typeId = 0;
    bool isFloat = false;
    bool isZero = false;
    uint32_t f32Bits = 0;
    int64_t intVal = 0;
    std::vector<uint32_t> elemIds;
    std::vector<uint32_t> rawData;
};

struct LlvmInst {
    uint32_t id = 0;
    uint32_t code = 0;     // FUNC_CODE_INST_*
    uint32_t typeId = 0;
    uint32_t subOp = 0;    // binop/cast/cmp predicate/unop
    std::vector<uint32_t> operands;
    uint32_t calleeValId = 0;
    std::string calleeName;
    int blockIdx = 0;
};

struct LlvmFunc {
    uint32_t valueId = 0;
    uint32_t typeId = 0;
    bool isProto = true;
    std::string name;
    std::vector<uint32_t> paramTypes;
    uint32_t retType = 0;
    uint32_t firstArgValId = 0;
    std::vector<LlvmInst> insts;
    std::map<uint32_t, LlvmConst> localConsts;
};

struct LlvmModule {
    uint32_t version = 1;
    std::string strtab;
    std::vector<LlvmType> types;
    std::vector<LlvmFunc> funcs;
    std::map<uint32_t, LlvmConst> globalConsts;
    std::map<uint32_t, std::string> valueNames;
    uint32_t nextGlobalValId = 0;
    uint32_t totalInsts = 0;
};

static int64_t decodeSignedVBR(uint64_t v) {
    if (v & 1ull) return -static_cast<int64_t>(v >> 1);
    return static_cast<int64_t>(v >> 1);
}

static uint32_t halfToFloatBits(uint16_t h) {
    uint32_t s = (h & 0x8000u) << 16;
    uint32_t e = (h >> 10) & 0x1Fu;
    uint32_t m = h & 0x3FFu;
    if (e == 0) {
        if (m == 0) return s;
        while ((m & 0x400u) == 0) { m <<= 1; e--; }
        e += 1; m &= ~0x400u;
    } else if (e == 31) {
        return s | 0x7F800000u | (m << 13);
    }
    return s | ((e + 112u) << 23) | (m << 13);
}

bool decodeLlvmBitcode(const uint8_t *bc, size_t bcBytes, LlvmModule &mod, std::string &errOut) {
    if (!bc || bcBytes < 8 || bc[0] != 'B' || bc[1] != 'C' || bc[2] != 0xC0 || bc[3] != 0xDE) {
        errOut = "Missing LLVM bitcode BC\\xc0\\xde magic";
        return false;
    }
    BitReader br(bc, bcBytes);
    br.readBits(32); // magic

    std::map<uint32_t, std::vector<Abbrev>> blockInfoAbbrevs;
    size_t definedFuncCursor = 0;
    std::vector<size_t> definedFuncIndices;

    // Pre-scan top-level blocks so STRTAB (block 23, emitted at end of file!) is read FIRST!
    struct TopBlock { uint32_t id; uint32_t abw; size_t startBit; size_t endBit; };
    std::vector<TopBlock> topBlocks;
    while (!br.atEnd(bcBytes * 8)) {
        uint64_t code = br.readBits(2);
        if (code == 1) { // ENTER_SUBBLOCK
            uint32_t bid = static_cast<uint32_t>(br.readVBR(8));
            uint32_t abw = static_cast<uint32_t>(br.readVBR(4));
            br.align32();
            uint32_t words = static_cast<uint32_t>(br.readBits(32));
            size_t start = br.bitPos;
            size_t end = start + static_cast<size_t>(words) * 32u;
            if (end > bcBytes * 8) { errOut = "Truncated LLVM top block"; return false; }
            topBlocks.push_back({bid, abw, start, end});
            br.bitPos = end;
        } else {
            break;
        }
    }

    auto readBlock = [&](uint32_t bid, uint32_t abw, size_t startBit, size_t endBit, auto &&onRecord, auto &&onSubblock) -> bool {
        BitReader r(bc, bcBytes);
        r.bitPos = startBit;
        std::vector<Abbrev> abbrevs;
        auto it = blockInfoAbbrevs.find(bid);
        if (it != blockInfoAbbrevs.end()) abbrevs = it->second;
        std::vector<uint64_t> ops;
        std::string blob;
        while (!r.atEnd(endBit)) {
            uint32_t eid = static_cast<uint32_t>(r.readBits(abw));
            if (r.overflowed) return false;
            if (eid == 0) { r.align32(); return true; }
            if (eid == 1) {
                uint32_t sbid = static_cast<uint32_t>(r.readVBR(8));
                uint32_t sabw = static_cast<uint32_t>(r.readVBR(4));
                r.align32();
                uint32_t words = static_cast<uint32_t>(r.readBits(32));
                size_t sStart = r.bitPos;
                size_t sEnd = sStart + static_cast<size_t>(words) * 32u;
                if (sEnd > endBit) return false;
                if (!onSubblock(sbid, sabw, sStart, sEnd)) return false;
                r.bitPos = sEnd;
            } else if (eid == 2) {
                abbrevs.push_back(r.readAbbrevDef());
            } else if (eid == 3) {
                uint32_t rc = 0;
                if (!r.readUnabbrevRecord(rc, ops)) return false;
                blob.clear();
                onRecord(rc, ops, blob);
            } else {
                size_t idx = eid - 4u;
                if (idx >= abbrevs.size()) return false;
                uint32_t rc = 0;
                if (!r.readAbbrevRecord(abbrevs[idx], rc, ops, blob)) return false;
                onRecord(rc, ops, blob);
            }
        }
        return true;
    };

    // Pass 1: Read STRTAB_BLOCK_ID (23) first so MODULE_CODE_FUNCTION names resolve immediately.
    for (const auto &tb : topBlocks) {
        if (tb.id == 23u) {
            readBlock(tb.id, tb.abw, tb.startBit, tb.endBit,
                      [&](uint32_t rc, const std::vector<uint64_t> &ops, const std::string &blob) {
                          if (rc == 1u) {
                              if (!blob.empty()) mod.strtab = blob;
                              else for (uint64_t ch : ops) mod.strtab.push_back(static_cast<char>(ch));
                          }
                      },
                      [](uint32_t, uint32_t, size_t, size_t) { return true; });
        }
    }

    auto parseConstantsBlock = [&](uint32_t bid, uint32_t abw, size_t sStart, size_t sEnd,
                                   uint32_t &valCursor, std::map<uint32_t, LlvmConst> &dstMap) -> bool {
        uint32_t curTy = 0;
        return readBlock(bid, abw, sStart, sEnd,
                         [&](uint32_t rc, const std::vector<uint64_t> &ops, const std::string &) {
                             if (rc == 1u && !ops.empty()) { curTy = static_cast<uint32_t>(ops[0]); return; }
                             LlvmConst c; c.typeId = curTy;
                             const LlvmType *t = (curTy < mod.types.size()) ? &mod.types[curTy] : nullptr;
                             if (rc == 2u || rc == 3u || rc == 26u) { // NULL / UNDEF / POISON
                                 c.isZero = true;
                                 c.isFloat = (t && (t->kind == LlvmType::Float || t->kind == LlvmType::Half || t->kind == LlvmType::Double));
                                 c.f32Bits = 0u; c.intVal = 0;
                             } else if (rc == 4u && !ops.empty()) { // INTEGER
                                 c.intVal = decodeSignedVBR(ops[0]);
                             } else if (rc == 6u && !ops.empty()) { // FLOAT
                                 c.isFloat = true;
                                 if (t && t->kind == LlvmType::Half)
                                     c.f32Bits = halfToFloatBits(static_cast<uint16_t>(ops[0]));
                                 else if (t && t->kind == LlvmType::Double) {
                                     double dv = 0.0; uint64_t raw = ops[0]; std::memcpy(&dv, &raw, 8);
                                     float fv = static_cast<float>(dv); std::memcpy(&c.f32Bits, &fv, 4);
                                 } else {
                                     c.f32Bits = static_cast<uint32_t>(ops[0]);
                                 }
                             } else if (rc == 7u) { // AGGREGATE
                                 for (uint64_t v : ops) c.elemIds.push_back(static_cast<uint32_t>(v));
                             } else if (rc == 22u) { // DATA (vector/array literal elements)
                                 c.isFloat = (t && t->kind == LlvmType::Vector && t->elemTy < mod.types.size() &&
                                              (mod.types[t->elemTy].kind == LlvmType::Float || mod.types[t->elemTy].kind == LlvmType::Half));
                                 for (uint64_t v : ops) {
                                     if (t && t->kind == LlvmType::Vector && t->elemTy < mod.types.size() &&
                                         mod.types[t->elemTy].kind == LlvmType::Half)
                                         c.rawData.push_back(halfToFloatBits(static_cast<uint16_t>(v)));
                                     else
                                         c.rawData.push_back(static_cast<uint32_t>(v));
                                 }
                             } else if (rc == 11u && ops.size() >= 3) { // CE_CAST
                                 c.elemIds.push_back(static_cast<uint32_t>(ops[2]));
                             }
                             dstMap[valCursor++] = c;
                         },
                         [](uint32_t, uint32_t, size_t, size_t) { return true; });
    };

    // Pass 2: Read MODULE_BLOCK_ID (8)
    for (const auto &tb : topBlocks) {
        if (tb.id != 8u) continue;
        bool ok = readBlock(tb.id, tb.abw, tb.startBit, tb.endBit,
            [&](uint32_t rc, const std::vector<uint64_t> &ops, const std::string &) {
                if (rc == 1u && !ops.empty()) {
                    mod.version = static_cast<uint32_t>(ops[0]);
                } else if (rc == 7u) { // GLOBALVAR
                    ++mod.nextGlobalValId;
                } else if (rc == 8u && ops.size() >= 3) { // FUNCTION
                    LlvmFunc fn;
                    fn.valueId = mod.nextGlobalValId++;
                    size_t off = 0;
                    if (mod.version >= 2u && ops.size() >= 5) {
                        uint64_t soff = ops[0], slen = ops[1];
                        if (soff + slen <= mod.strtab.size())
                            fn.name = mod.strtab.substr(static_cast<size_t>(soff), static_cast<size_t>(slen));
                        off = 2;
                    }
                    fn.typeId = static_cast<uint32_t>(ops[off]);
                    fn.isProto = (ops[off + 2] != 0);
                    // Resolve Function type (either direct Function type or Pointer to Function type)
                    if (fn.typeId < mod.types.size()) {
                        uint32_t ftyIdx = fn.typeId;
                        if (mod.types[ftyIdx].kind == LlvmType::Pointer && mod.types[ftyIdx].elemTy < mod.types.size())
                            ftyIdx = mod.types[ftyIdx].elemTy;
                        if (mod.types[ftyIdx].kind == LlvmType::Function) {
                            fn.retType = mod.types[ftyIdx].elemTy;
                            fn.paramTypes = mod.types[ftyIdx].members;
                        }
                    }
                    if (!fn.isProto) definedFuncIndices.push_back(mod.funcs.size());
                    mod.funcs.push_back(fn);
                } else if (rc == 9u || rc == 14u) { // ALIAS / IFUNC
                    ++mod.nextGlobalValId;
                }
            },
            [&](uint32_t sbid, uint32_t sabw, size_t sStart, size_t sEnd) -> bool {
                if (sbid == 0u) { // BLOCKINFO_BLOCK_ID
                    BitReader bi(bc, bcBytes);
                    bi.bitPos = sStart;
                    uint32_t curBid = 0;
                    std::vector<uint64_t> biOps;
                    while (!bi.atEnd(sEnd)) {
                        uint32_t eid = static_cast<uint32_t>(bi.readBits(sabw));
                        if (bi.overflowed) return false;
                        if (eid == 0) { bi.align32(); break; }
                        if (eid == 2) {
                            blockInfoAbbrevs[curBid].push_back(bi.readAbbrevDef());
                        } else if (eid == 3) {
                            uint32_t rc = 0;
                            if (!bi.readUnabbrevRecord(rc, biOps)) return false;
                            if (rc == 1u && !biOps.empty()) curBid = static_cast<uint32_t>(biOps[0]);
                        } else {
                            return false;
                        }
                    }
                    return true;
                }
                if (sbid == 17u) { // TYPE_BLOCK_ID_NEW
                    return readBlock(sbid, sabw, sStart, sEnd,
                        [&](uint32_t rc, const std::vector<uint64_t> &ops, const std::string &) {
                            if (rc == 1u || rc == 19u) return; // NUMENTRY / STRUCT_NAME
                            LlvmType t;
                            switch (rc) {
                                case 2: t.kind = LlvmType::Void; break;
                                case 3: t.kind = LlvmType::Float; t.bits = 32; break;
                                case 4: t.kind = LlvmType::Double; t.bits = 64; break;
                                case 10: t.kind = LlvmType::Half; t.bits = 16; break;
                                case 7: t.kind = LlvmType::Int; t.bits = ops.empty() ? 32u : static_cast<uint32_t>(ops[0]); break;
                                case 8: t.kind = LlvmType::Pointer;
                                    t.elemTy = ops.empty() ? 0u : static_cast<uint32_t>(ops[0]);
                                    t.addrSpace = ops.size() > 1 ? static_cast<uint32_t>(ops[1]) : 0u;
                                    break;
                                case 25: t.kind = LlvmType::Pointer;
                                    t.addrSpace = ops.empty() ? 0u : static_cast<uint32_t>(ops[0]);
                                    break;
                                case 11: t.kind = LlvmType::Array;
                                    t.count = ops.empty() ? 0u : static_cast<uint32_t>(ops[0]);
                                    t.elemTy = ops.size() > 1 ? static_cast<uint32_t>(ops[1]) : 0u;
                                    break;
                                case 12: t.kind = LlvmType::Vector;
                                    t.count = ops.empty() ? 0u : static_cast<uint32_t>(ops[0]);
                                    t.elemTy = ops.size() > 1 ? static_cast<uint32_t>(ops[1]) : 0u;
                                    break;
                                case 18: case 20: t.kind = LlvmType::Struct;
                                    for (size_t k = 1; k < ops.size(); ++k) t.members.push_back(static_cast<uint32_t>(ops[k]));
                                    break;
                                case 21: t.kind = LlvmType::Function;
                                    if (ops.size() >= 2) {
                                        t.elemTy = static_cast<uint32_t>(ops[1]);
                                        for (size_t k = 2; k < ops.size(); ++k) t.members.push_back(static_cast<uint32_t>(ops[k]));
                                    }
                                    break;
                                default: t.kind = LlvmType::Other; break;
                            }
                            mod.types.push_back(t);
                        },
                        [](uint32_t, uint32_t, size_t, size_t) { return true; });
                }
                if (sbid == 11u) { // Module-level CONSTANTS_BLOCK_ID
                    return parseConstantsBlock(sbid, sabw, sStart, sEnd, mod.nextGlobalValId, mod.globalConsts);
                }
                if (sbid == 14u) { // VALUE_SYMTAB_BLOCK_ID
                    return readBlock(sbid, sabw, sStart, sEnd,
                        [&](uint32_t rc, const std::vector<uint64_t> &ops, const std::string &) {
                            if (rc == 1u && ops.size() >= 2) {
                                uint32_t vid = static_cast<uint32_t>(ops[0]);
                                std::string nm;
                                for (size_t k = 1; k < ops.size(); ++k) nm.push_back(static_cast<char>(ops[k]));
                                mod.valueNames[vid] = nm;
                                for (auto &fn : mod.funcs) if (fn.valueId == vid && fn.name.empty()) fn.name = nm;
                            }
                        },
                        [](uint32_t, uint32_t, size_t, size_t) { return true; });
                }
                if (sbid == 12u) { // FUNCTION_BLOCK_ID
                    if (definedFuncCursor >= definedFuncIndices.size()) return true;
                    LlvmFunc &fn = mod.funcs[definedFuncIndices[definedFuncCursor++]];
                    uint32_t nextVal = mod.nextGlobalValId;
                    fn.firstArgValId = nextVal;
                    nextVal += static_cast<uint32_t>(fn.paramTypes.size());
                    int curBB = 0;

                    auto resolveRel = [&](uint64_t rel) -> uint32_t {
                        return (nextVal >= rel) ? static_cast<uint32_t>(nextVal - rel) : 0u;
                    };

                    return readBlock(sbid, sabw, sStart, sEnd,
                        [&](uint32_t rc, const std::vector<uint64_t> &ops, const std::string &) {
                            if (rc == 1u) return; // DECLAREBLOCKS
                            LlvmInst inst;
                            inst.code = rc;
                            inst.blockIdx = curBB;
                            bool producesValue = true;
                            if (rc == 10u) { // RET
                                producesValue = false;
                                if (!ops.empty()) inst.operands.push_back(resolveRel(ops[0]));
                                ++curBB;
                            } else if (rc == 11u) { // BR
                                producesValue = false;
                                if (ops.size() == 3) {
                                    inst.operands.push_back(static_cast<uint32_t>(ops[0]));
                                    inst.operands.push_back(static_cast<uint32_t>(ops[1]));
                                    inst.operands.push_back(resolveRel(ops[2]));
                                } else if (!ops.empty()) {
                                    inst.operands.push_back(static_cast<uint32_t>(ops[0]));
                                }
                                ++curBB;
                            } else if (rc == 44u && ops.size() >= 2) { // STORE (new)
                                producesValue = false;
                                inst.operands.push_back(resolveRel(ops[0])); // ptr
                                inst.operands.push_back(resolveRel(ops[1])); // val
                            } else if (rc == 24u && ops.size() >= 2) { // STORE (old)
                                producesValue = false;
                                inst.operands.push_back(resolveRel(ops[0]));
                                inst.operands.push_back(resolveRel(ops[1]));
                            } else if (rc == 2u && ops.size() >= 3) { // BINOP
                                inst.operands.push_back(resolveRel(ops[0]));
                                inst.operands.push_back(resolveRel(ops[1]));
                                inst.subOp = static_cast<uint32_t>(ops[2]);
                            } else if (rc == 55u && ops.size() >= 2) { // UNOP
                                inst.operands.push_back(resolveRel(ops[0]));
                                inst.subOp = static_cast<uint32_t>(ops[1]);
                            } else if (rc == 3u && ops.size() >= 3) { // CAST
                                inst.operands.push_back(resolveRel(ops[0]));
                                inst.typeId = static_cast<uint32_t>(ops[ops.size() - 2]);
                                inst.subOp = static_cast<uint32_t>(ops[ops.size() - 1]);
                            } else if (rc == 28u && ops.size() >= 3) { // CMP2
                                inst.operands.push_back(resolveRel(ops[0]));
                                inst.operands.push_back(resolveRel(ops[1]));
                                inst.subOp = static_cast<uint32_t>(ops[2]);
                            } else if ((rc == 5u || rc == 29u) && ops.size() >= 3) { // SELECT / VSELECT
                                inst.operands.push_back(resolveRel(ops[0]));
                                inst.operands.push_back(resolveRel(ops[1]));
                                inst.operands.push_back(resolveRel(ops[2]));
                            } else if (rc == 6u && ops.size() >= 2) { // EXTRACTELT
                                inst.operands.push_back(resolveRel(ops[0]));
                                inst.operands.push_back(resolveRel(ops[1]));
                            } else if (rc == 7u && ops.size() >= 3) { // INSERTELT
                                inst.operands.push_back(resolveRel(ops[0]));
                                inst.operands.push_back(resolveRel(ops[1]));
                                inst.operands.push_back(resolveRel(ops[2]));
                            } else if (rc == 8u && ops.size() >= 3) { // SHUFFLEVEC
                                inst.operands.push_back(resolveRel(ops[0]));
                                inst.operands.push_back(resolveRel(ops[1]));
                                inst.operands.push_back(resolveRel(ops[2]));
                            } else if (rc == 26u && ops.size() >= 2) { // EXTRACTVAL
                                inst.operands.push_back(resolveRel(ops[0]));
                                for (size_t k = 1; k < ops.size(); ++k) inst.operands.push_back(static_cast<uint32_t>(ops[k]));
                            } else if (rc == 27u && ops.size() >= 3) { // INSERTVAL
                                inst.operands.push_back(resolveRel(ops[0]));
                                inst.operands.push_back(resolveRel(ops[1]));
                                for (size_t k = 2; k < ops.size(); ++k) inst.operands.push_back(static_cast<uint32_t>(ops[k]));
                            } else if (rc == 20u && ops.size() >= 1) { // LOAD
                                inst.operands.push_back(resolveRel(ops[0]));
                                if (ops.size() >= 4) inst.typeId = static_cast<uint32_t>(ops[1]);
                            } else if (rc == 43u && ops.size() >= 3) { // GEP (new)
                                inst.typeId = static_cast<uint32_t>(ops[1]);
                                inst.operands.push_back(resolveRel(ops[2])); // base ptr
                                for (size_t k = 3; k < ops.size(); ++k) inst.operands.push_back(resolveRel(ops[k]));
                            } else if (rc == 34u && ops.size() >= 3) { // CALL
                                uint64_t ccinfo = ops[1];
                                size_t idx = 2;
                                if (ccinfo & (1ull << 15)) ++idx; // explicit fnty
                                if (idx < ops.size()) {
                                    uint32_t calleeId = resolveRel(ops[idx++]);
                                    inst.calleeValId = calleeId;
                                    for (const auto &f : mod.funcs) {
                                        if (f.valueId == calleeId) {
                                            inst.calleeName = f.name;
                                            inst.typeId = f.retType;
                                            if (f.retType < mod.types.size() && mod.types[f.retType].kind == LlvmType::Void)
                                                producesValue = false;
                                            break;
                                        }
                                    }
                                    while (idx < ops.size()) inst.operands.push_back(resolveRel(ops[idx++]));
                                }
                            } else if (rc == 15u || rc == 13u || rc == 14u || rc == 36u || rc == 56u) {
                                producesValue = false; // UNREACHABLE/SWITCH/INVOKE/FENCE
                            }
                            if (producesValue) inst.id = nextVal++;
                            fn.insts.push_back(inst);
                            ++mod.totalInsts;
                        },
                        [&](uint32_t fsbid, uint32_t fsabw, size_t fsStart, size_t fsEnd) -> bool {
                            if (fsbid == 11u) return parseConstantsBlock(fsbid, fsabw, fsStart, fsEnd, nextVal, fn.localConsts);
                            return true; // Skip function-local symtab/metadata
                        });
                }
                return true; // Skip paramattrs/metadata/etc.
            });
        if (!ok) { errOut = "Malformed LLVM MODULE_BLOCK"; return false; }
    }
    return true;
}

// ===== 3. LLVM AIR SSA -> Tiger Lake (12p1) GEN12 Code Generator =====

struct AirVal {
    int width = 0; // 1..4
    bool isUint = false;
    bool isPtr = false;
    int ptrKind = 0;  // 1=inBuf(BTI0), 2=outBuf(BTI1), 3=uniforms(const)
    int ptrElemReg = -1; // dynamic element index register (:ud) or -1
    int ptrConstOff = 0; // constant element offset (in 32-bit dwords)
    int reg[4] = {-1, -1, -1, -1};
    // Optional aggregate (struct) member storage for INSERTVAL / EXTRACTVAL (e.g. VS {pos, attr0}).
    int aggReg[2][4] = {{-1, -1, -1, -1}, {-1, -1, -1, -1}};
    int aggWidth[2] = {0, 0};
    bool isAgg = false;
};

class AirToGen12 {
public:
    const LlvmModule &mod;
    const LlvmFunc &fn;
    IGGTShaderStage stage;
    std::vector<std::string> lines;
    std::map<uint32_t, AirVal> vals;
    bool regUsed[128] = {};
    int regMin = 24, regMax = 111;
    bool usesTexture = false;
    bool usesPushConstants = false;
    bool hasGuardPred = false;
    std::string err;

    AirToGen12(const LlvmModule &m, const LlvmFunc &f, IGGTShaderStage st)
        : mod(m), fn(f), stage(st) {
        regMin = (st == IGGT_SHADER_STAGE_FRAGMENT) ? 24 : 20;
        regMax = (st == IGGT_SHADER_STAGE_VERTEX) ? 111 : 119;
    }

    int allocReg() {
        for (int r = regMin; r <= regMax; ++r) {
            if (!regUsed[r]) { regUsed[r] = true; return r; }
        }
        // Fallback: reclaim highest scratch temp if pressure spikes in huge uber-shaders.
        if (regMax >= regMin) return regMax;
        if (err.empty()) err = "Out of GRFs lowering AIR function";
        return regMin;
    }
    void releaseDeadValues(size_t instIdx, const std::map<uint32_t, size_t> &lastUse) {
        // Compute which GRFs are still referenced by any value alive past `instIdx`.
        bool stillAlive[128] = {};
        for (const auto &kv : vals) {
            auto lu = lastUse.find(kv.first);
            if (lu == lastUse.end() || lu->second <= instIdx) continue;
            const AirVal &v = kv.second;
            for (int k = 0; k < v.width && k < 4; ++k)
                if (v.reg[k] >= regMin && v.reg[k] <= regMax) stillAlive[v.reg[k]] = true;
            if (v.ptrElemReg >= regMin && v.ptrElemReg <= regMax) stillAlive[v.ptrElemReg] = true;
            if (v.isAgg) {
                for (int f = 0; f < 2; ++f)
                    for (int k = 0; k < v.aggWidth[f] && k < 4; ++k)
                        if (v.aggReg[f][k] >= regMin && v.aggReg[f][k] <= regMax) stillAlive[v.aggReg[f][k]] = true;
            }
        }
        for (int r = regMin; r <= regMax; ++r) {
            if (!stillAlive[r]) regUsed[r] = false;
        }
    }
    void emit(const std::string &s) {
        if (lines.size() >= 3000) {
            if (err.empty()) err = "AIR shader exceeds 3000 Tiger Lake 12p1 instruction budget";
            return;
        }
        lines.push_back(s);
    }
    int emitConstBits(uint32_t bits) {
        int d = allocReg();
        char b[96]; std::snprintf(b, sizeof(b), "(W) mov (8|M0) r%d.0<1>:ud 0x%08X:ud", d, bits);
        emit(b); return d;
    }
    int safeReg(int r) { return (r >= 0) ? r : emitConstBits(0u); }
    int emitBinF(const char *op, int a, int b, bool negB = false) {
        a = safeReg(a); b = safeReg(b);
        int d = allocReg();
        char buf[160];
        std::snprintf(buf, sizeof(buf), "(W) %s (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f %sr%d.0<8;8,1>:f",
                      op, d, a, negB ? "-" : "", b);
        emit(buf); return d;
    }
    int emitBinU(const char *op, int a, int b, bool negB = false) {
        a = safeReg(a); b = safeReg(b);
        int d = allocReg();
        char buf[160];
        std::snprintf(buf, sizeof(buf), "(W) %s (8|M0) r%d.0<1>:ud r%d.0<8;8,1>:ud %sr%d.0<8;8,1>:ud",
                      op, d, a, negB ? "-" : "", b);
        emit(buf); return d;
    }
    int emitUnaryF(const char *op, int a) {
        a = safeReg(a);
        int d = allocReg();
        char buf[128]; std::snprintf(buf, sizeof(buf), "(W) %s (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f", op, d, a);
        emit(buf); return d;
    }
    int emitMovModF(int a, const char *mod) {
        a = safeReg(a);
        int d = allocReg();
        char buf[128]; std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:f %sr%d.0<8;8,1>:f", d, mod, a);
        emit(buf); return d;
    }
    int emitCmpSel(const char *cc, int a, int b, int tv, int fv, bool uCmp) {
        a = safeReg(a); b = safeReg(b); tv = safeReg(tv); fv = safeReg(fv);
        int d = allocReg();
        const char *ty = uCmp ? "ud" : "f";
        char buf[160];
        std::snprintf(buf, sizeof(buf), "(W) cmp (8|M0) (%s)f0.0 null<1>:%s r%d.0<8;8,1>:%s r%d.0<8;8,1>:%s",
                      cc, ty, a, ty, b, ty);
        emit(buf);
        std::snprintf(buf, sizeof(buf), "(W&f0.0) sel (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f r%d.0<8;8,1>:f", d, tv, fv);
        emit(buf); return d;
    }

    const LlvmConst *findConst(uint32_t vid) const {
        auto it = fn.localConsts.find(vid);
        if (it != fn.localConsts.end()) return &it->second;
        auto git = mod.globalConsts.find(vid);
        if (git != mod.globalConsts.end()) return &git->second;
        return nullptr;
    }

    AirVal getVal(uint32_t vid, int depth = 0) {
        auto it = vals.find(vid);
        if (it != vals.end()) return it->second;
        if (depth < 8) {
            if (const LlvmConst *c = findConst(vid)) {
                AirVal v;
                const LlvmType *t = (c->typeId < mod.types.size()) ? &mod.types[c->typeId] : nullptr;
                if (t && t->kind == LlvmType::Vector) {
                    v.width = std::min(4, std::max(1, static_cast<int>(t->count)));
                    v.isUint = (t->elemTy < mod.types.size() && mod.types[t->elemTy].kind == LlvmType::Int);
                    for (int k = 0; k < v.width; ++k) {
                        if (k < static_cast<int>(c->rawData.size())) v.reg[k] = emitConstBits(c->rawData[k]);
                        else if (k < static_cast<int>(c->elemIds.size())) {
                            AirVal ev = getVal(c->elemIds[k], depth + 1);
                            v.reg[k] = (ev.width > 0) ? ev.reg[0] : emitConstBits(0);
                        } else v.reg[k] = emitConstBits(0);
                    }
                } else {
                    v.width = 1;
                    v.isUint = !c->isFloat;
                    v.reg[0] = emitConstBits(c->isFloat ? c->f32Bits : static_cast<uint32_t>(c->intVal));
                }
                return v;
            }
        }
        AirVal z; z.width = 1; z.reg[0] = emitConstBits(0);
        return z;
    }

    void bindFunctionParams() {
        int bufIdx = 0;
        for (size_t i = 0; i < fn.paramTypes.size(); ++i) {
            uint32_t vid = fn.firstArgValId + static_cast<uint32_t>(i);
            const LlvmType *t = (fn.paramTypes[i] < mod.types.size()) ? &mod.types[fn.paramTypes[i]] : nullptr;
            AirVal v;
            if (stage == IGGT_SHADER_STAGE_COMPUTE) {
                if (t && t->kind == LlvmType::Pointer) {
                    v.isPtr = true;
                    if (t->addrSpace == 2u) { v.ptrKind = 3; } // constant buffer -> r3..r4
                    else { v.ptrKind = (bufIdx == 0) ? 1 : 2; ++bufIdx; } // device inBuf / outBuf
                } else {
                    // Scalar/vector uint -> thread_position_in_grid (r16:ud = gid.x, r18:ud = gid.y)!
                    v.width = (t && t->kind == LlvmType::Vector) ? std::min(4, (int)t->count) : 1;
                    v.isUint = true;
                    for (int k = 0; k < v.width; ++k)
                        v.reg[k] = (k == 0) ? 16 : ((k == 1) ? 18 : emitConstBits(0));
                }
            } else if (stage == IGGT_SHADER_STAGE_FRAGMENT) {
                if (t && t->kind == LlvmType::Pointer) {
                    v.isPtr = true; v.ptrKind = 3; // constant fragUniforms -> r4..r5
                } else {
                    // Stage-in attr0 interpolated into r16..r19!
                    v.width = (t && t->kind == LlvmType::Vector) ? std::min(4, (int)t->count) : 4;
                    for (int k = 0; k < v.width; ++k) v.reg[k] = 16 + k;
                }
            } else { // VERTEX
                if (t && t->kind == LlvmType::Pointer) {
                    v.isPtr = true; v.ptrKind = 3; // constant uniforms
                } else {
                    // First non-ptr = pos (r1000..1003), second = attr0 (r1004..1007)
                    static int vsInCount = 0;
                    if (i == 0) vsInCount = 0;
                    int base = (vsInCount++ == 0) ? 1000 : 1004;
                    v.width = 4;
                    for (int k = 0; k < 4; ++k) v.reg[k] = base + k;
                }
            }
            vals[vid] = v;
        }
    }

    int loadUniformDword(int dwordOff, bool isUint) {
        if (dwordOff < 0) dwordOff = 0;
        if (dwordOff > 15) dwordOff = 15;
        int grf = 0, lane = dwordOff & 7;
        if (stage == IGGT_SHADER_STAGE_COMPUTE) {
            grf = 3 + (dwordOff / 8); // Cross-thread CURBE r3..r4
        } else if (stage == IGGT_SHADER_STAGE_FRAGMENT) {
            usesPushConstants = true;
            grf = 4 + (dwordOff / 8); // 3DSTATE_CONSTANT_PS r4..r5
        } else {
            if (dwordOff >= 16) usesPushConstants = true;
            grf = 2 + (dwordOff / 8); // 3DSTATE_CONSTANT_VS r2..r5
        }
        int d = allocReg();
        char b[128];
        std::snprintf(b, sizeof(b), "(W) mov (8|M0) r%d.0<1>:%s r%d.%d<0;1,0>:%s",
                      d, isUint ? "ud" : "f", grf, lane, isUint ? "ud" : "f");
        emit(b);
        return d;
    }

    bool lower(std::string &outAsm) {
        bindFunctionParams();
        std::map<uint32_t, size_t> lastUse;
        for (size_t i = 0; i < fn.insts.size(); ++i) {
            for (uint32_t op : fn.insts[i].operands) lastUse[op] = i;
        }
        bool emittedReturn = false;

        for (size_t instIdx = 0; instIdx < fn.insts.size(); ++instIdx) {
            const auto &inst = fn.insts[instIdx];
            if (!err.empty()) return false;
            const LlvmType *resTy = (inst.typeId < mod.types.size()) ? &mod.types[inst.typeId] : nullptr;

            switch (inst.code) {
                case 2u: { // BINOP
                    AirVal a = getVal(inst.operands[0]), b = getVal(inst.operands[1]);
                    int w = std::max(a.width, b.width);
                    if (w < 1) w = 1;
                    bool isInt = a.isUint && b.isUint;
                    AirVal r; r.width = w; r.isUint = isInt;
                    for (int k = 0; k < w; ++k) {
                        int ra = a.reg[k < a.width ? k : 0], rb = b.reg[k < b.width ? k : 0];
                        if (isInt) {
                            if (inst.subOp == 0) r.reg[k] = emitBinU("add", ra, rb);
                            else if (inst.subOp == 1) r.reg[k] = emitBinU("add", ra, rb, true);
                            else if (inst.subOp == 2) r.reg[k] = emitBinU("mul", ra, rb);
                            else if (inst.subOp == 7) r.reg[k] = emitBinU("shl", ra, rb);
                            else if (inst.subOp == 8) r.reg[k] = emitBinU("shr", ra, rb);
                            else if (inst.subOp == 10) r.reg[k] = emitBinU("and", ra, rb);
                            else if (inst.subOp == 11) r.reg[k] = emitBinU("or", ra, rb);
                            else if (inst.subOp == 12) r.reg[k] = emitBinU("xor", ra, rb);
                            else r.reg[k] = emitBinU("add", ra, rb);
                        } else {
                            if (inst.subOp == 0) r.reg[k] = emitBinF("add", ra, rb);
                            else if (inst.subOp == 1) r.reg[k] = emitBinF("add", ra, rb, true);
                            else if (inst.subOp == 2) r.reg[k] = emitBinF("mul", ra, rb);
                            else if (inst.subOp == 3) r.reg[k] = emitBinF("mul", ra, emitUnaryF("math.inv", rb));
                            else r.reg[k] = emitBinF("add", ra, rb);
                        }
                    }
                    vals[inst.id] = r;
                    break;
                }
                case 55u: { // UNOP (FNEG)
                    AirVal a = getVal(inst.operands[0]);
                    AirVal r = a;
                    for (int k = 0; k < a.width; ++k) r.reg[k] = emitMovModF(a.reg[k], "-");
                    vals[inst.id] = r;
                    break;
                }
                case 3u: { // CAST
                    AirVal a = getVal(inst.operands[0]);
                    AirVal r = a;
                    if (inst.subOp == 5 || inst.subOp == 6) { // UITOFP / SITOFP
                        r.isUint = false;
                        for (int k = 0; k < a.width; ++k) {
                            int sr = safeReg(a.reg[k]);
                            int d = allocReg();
                            char b[128]; std::snprintf(b, sizeof(b), "(W) mov (8|M0) r%d.0<1>:f r%d.0<8;8,1>:ud", d, sr);
                            emit(b); r.reg[k] = d;
                        }
                    } else if (inst.subOp == 3 || inst.subOp == 4) { // FPTOUI / FPTOSI
                        r.isUint = true;
                        for (int k = 0; k < a.width; ++k) {
                            int sr = safeReg(a.reg[k]);
                            int d = allocReg();
                            char b[128]; std::snprintf(b, sizeof(b), "(W) mov (8|M0) r%d.0<1>:ud r%d.0<8;8,1>:f", d, sr);
                            emit(b); r.reg[k] = d;
                        }
                    }
                    vals[inst.id] = r;
                    break;
                }
                case 43u: { // GEP (LLVM 15+ opaque ptr: scale by srcElemTy byte size!)
                    AirVal base = getVal(inst.operands[0]);
                    AirVal r = base;
                    const LlvmType *srcElem = (inst.typeId < mod.types.size()) ? &mod.types[inst.typeId] : nullptr;
                    const int elemBytes = (srcElem && srcElem->kind == LlvmType::Int && srcElem->bits == 8u) ? 1 : 4;
                    if (inst.operands.size() >= 2) {
                        uint32_t lastIdxVid = inst.operands.back();
                        if (const LlvmConst *c = findConst(lastIdxVid)) {
                            const int byteOff = static_cast<int>(c->intVal) * elemBytes;
                            r.ptrConstOff += (byteOff / 4);
                        } else {
                            AirVal iv = getVal(lastIdxVid);
                            r.ptrElemReg = iv.reg[0];
                        }
                    }
                    vals[inst.id] = r;
                    break;
                }
                case 20u: { // LOAD
                    AirVal ptr = getVal(inst.operands[0]);
                    int w = (resTy && resTy->kind == LlvmType::Vector) ? std::min(4, (int)resTy->count) : 1;
                    bool isU = resTy && (resTy->kind == LlvmType::Int || (resTy->kind == LlvmType::Vector &&
                               resTy->elemTy < mod.types.size() && mod.types[resTy->elemTy].kind == LlvmType::Int));
                    AirVal r; r.width = w; r.isUint = isU;
                    if (ptr.ptrKind == 3) { // Constant uniform push buffer
                        for (int k = 0; k < w; ++k) r.reg[k] = loadUniformDword(ptr.ptrConstOff + k, isU);
                    } else if (stage == IGGT_SHADER_STAGE_COMPUTE) { // Device buffer BTI 0 load!
                        int idxReg = (ptr.ptrElemReg >= 0) ? ptr.ptrElemReg : emitConstBits(static_cast<uint32_t>(ptr.ptrConstOff));
                        char buf[160];
                        std::snprintf(buf, sizeof(buf), "(W) shl (8|M0) r120.0<1>:ud r%d.0<8;8,1>:ud 2:uw", idxReg);
                        emit(buf);
                        int dst = allocReg();
                        std::snprintf(buf, sizeof(buf), "%ssend.dc1 (8|M0) r%d r120 null 0x0 0x02106E00",
                                      hasGuardPred ? "(f0.1) " : "", dst);
                        emit(buf);
                        r.reg[0] = dst;
                    } else {
                        for (int k = 0; k < w; ++k) r.reg[k] = emitConstBits(0);
                    }
                    vals[inst.id] = r;
                    break;
                }
                case 44u: case 24u: { // STORE
                    AirVal ptr = getVal(inst.operands[0]);
                    AirVal val = getVal(inst.operands[1]);
                    if (stage == IGGT_SHADER_STAGE_COMPUTE && ptr.ptrKind != 3) {
                        int idxReg = (ptr.ptrElemReg >= 0) ? ptr.ptrElemReg : emitConstBits(static_cast<uint32_t>(ptr.ptrConstOff));
                        int srcVal = safeReg(val.reg[0]);
                        char buf[160];
                        std::snprintf(buf, sizeof(buf), "(W) shl (8|M0) r120.0<1>:ud r%d.0<8;8,1>:ud 2:uw", idxReg);
                        emit(buf);
                        std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r121.0<1>:ud r%d.0<8;8,1>:ud", srcVal);
                        emit(buf);
                        std::snprintf(buf, sizeof(buf), "%ssend.dc1 (8|M0) null r120 r121 0x40 0x02026E01",
                                      hasGuardPred ? "(f0.1) " : "");
                        emit(buf);
                    }
                    break;
                }
                case 28u: { // CMP2
                    AirVal a = getVal(inst.operands[0]), b = getVal(inst.operands[1]);
                    const bool isIcmp = (inst.subOp >= 32u);
                    const char *cc = "lt";
                    if (isIcmp) {
                        if (inst.subOp == 32) cc = "eq"; else if (inst.subOp == 33) cc = "ne";
                        else if (inst.subOp == 34 || inst.subOp == 38) cc = "gt";
                        else if (inst.subOp == 35 || inst.subOp == 39) cc = "ge";
                        else if (inst.subOp == 36 || inst.subOp == 40) cc = "lt";
                        else if (inst.subOp == 37 || inst.subOp == 41) cc = "le";
                    } else {
                        if (inst.subOp == 1 || inst.subOp == 9) cc = "eq";
                        else if (inst.subOp == 2 || inst.subOp == 10) cc = "gt";
                        else if (inst.subOp == 3 || inst.subOp == 11) cc = "ge";
                        else if (inst.subOp == 4 || inst.subOp == 12) cc = "lt";
                        else if (inst.subOp == 5 || inst.subOp == 13) cc = "le";
                        else if (inst.subOp == 6 || inst.subOp == 14) cc = "ne";
                    }
                    if (stage == IGGT_SHADER_STAGE_COMPUTE && isIcmp) {
                        // Set compute bounds predicate f0.1 directly for `br i1 %cmp`!
                        int sa = safeReg(a.reg[0]), sb = safeReg(b.reg[0]);
                        char buf[160];
                        std::snprintf(buf, sizeof(buf), "(W) cmp (8|M0) (%s)f0.1 null<1>:ud r%d.0<8;8,1>:ud r%d.0<8;8,1>:ud",
                                      cc, sa, sb);
                        emit(buf);
                        hasGuardPred = true;
                    }
                    AirVal r; r.width = 1; r.isUint = false;
                    r.reg[0] = emitCmpSel(cc, a.reg[0], b.reg[0], emitConstBits(0x3F800000u), emitConstBits(0u), isIcmp);
                    vals[inst.id] = r;
                    break;
                }
                case 5u: case 29u: { // SELECT / VSELECT
                    AirVal tv = getVal(inst.operands[0]), fv = getVal(inst.operands[1]), cond = getVal(inst.operands[2]);
                    int z = emitConstBits(0u);
                    AirVal r; r.width = std::max(tv.width, fv.width);
                    for (int k = 0; k < r.width; ++k)
                        r.reg[k] = emitCmpSel("ne", cond.reg[0], z, tv.reg[k < tv.width ? k : 0], fv.reg[k < fv.width ? k : 0], cond.isUint);
                    vals[inst.id] = r;
                    break;
                }
                case 6u: { // EXTRACTELT
                    AirVal vec = getVal(inst.operands[0]);
                    int idx = 0;
                    if (const LlvmConst *c = findConst(inst.operands[1])) idx = static_cast<int>(c->intVal);
                    if (idx < 0 || idx >= vec.width) idx = 0;
                    AirVal r; r.width = 1; r.isUint = vec.isUint; r.reg[0] = vec.reg[idx];
                    vals[inst.id] = r;
                    break;
                }
                case 7u: { // INSERTELT
                    AirVal vec = getVal(inst.operands[0]), elt = getVal(inst.operands[1]);
                    int idx = 0;
                    if (const LlvmConst *c = findConst(inst.operands[2])) idx = static_cast<int>(c->intVal);
                    AirVal r = vec;
                    if (idx >= r.width && idx < 4) r.width = idx + 1;
                    if (idx >= 0 && idx < 4) r.reg[idx] = elt.reg[0];
                    vals[inst.id] = r;
                    break;
                }
                case 8u: { // SHUFFLEVEC (swizzles & splats!)
                    AirVal a = getVal(inst.operands[0]), b = getVal(inst.operands[1]);
                    const LlvmConst *maskC = findConst(inst.operands[2]);
                    AirVal r;
                    r.isUint = a.isUint;
                    int outW = (resTy && resTy->kind == LlvmType::Vector) ? std::min(4, (int)resTy->count)
                             : (maskC && !maskC->rawData.empty() ? std::min(4, (int)maskC->rawData.size()) : std::max(1, a.width));
                    r.width = outW;
                    int aw = std::max(1, a.width);
                    for (int k = 0; k < outW; ++k) {
                        int lane = 0;
                        if (maskC && k < static_cast<int>(maskC->rawData.size())) lane = static_cast<int>(maskC->rawData[k]);
                        else if (maskC && k < static_cast<int>(maskC->elemIds.size())) {
                            if (const LlvmConst *ec = findConst(maskC->elemIds[k])) lane = static_cast<int>(ec->intVal);
                        }
                        if (lane < aw) r.reg[k] = a.reg[lane < 4 ? lane : 0];
                        else {
                            int bi = lane - aw;
                            r.reg[k] = (bi >= 0 && bi < b.width && bi < 4) ? b.reg[bi] : a.reg[0];
                        }
                    }
                    vals[inst.id] = r;
                    break;
                }
                case 26u: { // EXTRACTVAL
                    AirVal agg = getVal(inst.operands[0]);
                    uint32_t field = inst.operands.size() > 1 ? inst.operands[1] : 0u;
                    AirVal r;
                    if (agg.isAgg && field < 2u && agg.aggWidth[field] > 0) {
                        r.width = agg.aggWidth[field];
                        for (int k = 0; k < r.width && k < 4; ++k) r.reg[k] = agg.aggReg[field][k];
                    } else {
                        r = agg;
                    }
                    vals[inst.id] = r;
                    break;
                }
                case 27u: { // INSERTVAL
                    AirVal agg = getVal(inst.operands[0]), elt = getVal(inst.operands[1]);
                    uint32_t field = inst.operands.size() > 2 ? inst.operands[2] : 0u;
                    AirVal r = agg;
                    r.isAgg = true;
                    if (field < 2u) {
                        r.aggWidth[field] = std::min(4, std::max(1, elt.width));
                        for (int k = 0; k < r.aggWidth[field]; ++k) r.aggReg[field][k] = elt.reg[k];
                    }
                    if (field == 0u) {
                        r.width = std::min(4, std::max(1, elt.width));
                        for (int k = 0; k < r.width; ++k) r.reg[k] = elt.reg[k];
                    }
                    vals[inst.id] = r;
                    break;
                }
                case 34u: { // CALL (air.* / llvm.* intrinsics!)
                    const std::string &cn = inst.calleeName;
                    AirVal r;
                    auto has = [&](const char *sub) { return cn.find(sub) != std::string::npos; };
                    if (has("sample_texture_2d") && inst.operands.size() >= 3) {
                        usesTexture = true;
                        AirVal uv = getVal(inst.operands[2]);
                        int uR = safeReg(uv.reg[0]);
                        int vR = safeReg(uv.width > 1 ? uv.reg[1] : uv.reg[0]);
                        char buf[128];
                        std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r120.0<1>:f r%d.0<8;8,1>:f", uR); emit(buf);
                        std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r121.0<1>:f r%d.0<8;8,1>:f", vR); emit(buf);
                        emit("send.smpl (8|M0) r124 r120 null 0x0 0x04438001");
                        r.width = 4;
                        for (int c = 0; c < 4; ++c) {
                            r.reg[c] = allocReg();
                            std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f", r.reg[c], 124 + c);
                            emit(buf);
                        }
                    } else if ((has("fabs") || has(".abs.")) && !inst.operands.empty()) {
                        AirVal a = getVal(inst.operands[0]); r.width = a.width;
                        for (int k = 0; k < a.width; ++k) r.reg[k] = emitMovModF(a.reg[k], "(abs)");
                    } else if ((has("sqrt") || has("sqt")) && !has("rsqrt") && !inst.operands.empty()) {
                        AirVal a = getVal(inst.operands[0]); r.width = a.width;
                        for (int k = 0; k < a.width; ++k) r.reg[k] = emitUnaryF("math.sqt", a.reg[k]);
                    } else if (has("rsqrt") && !inst.operands.empty()) {
                        AirVal a = getVal(inst.operands[0]); r.width = a.width;
                        for (int k = 0; k < a.width; ++k) r.reg[k] = emitUnaryF("math.inv", emitUnaryF("math.sqt", a.reg[k]));
                    } else if (has("sin") && !inst.operands.empty()) {
                        AirVal a = getVal(inst.operands[0]); r.width = a.width;
                        for (int k = 0; k < a.width; ++k) r.reg[k] = emitUnaryF("math.sin", a.reg[k]);
                    } else if (has("cos") && !inst.operands.empty()) {
                        AirVal a = getVal(inst.operands[0]); r.width = a.width;
                        for (int k = 0; k < a.width; ++k) r.reg[k] = emitUnaryF("math.cos", a.reg[k]);
                    } else if (has("exp2") && !inst.operands.empty()) {
                        AirVal a = getVal(inst.operands[0]); r.width = a.width;
                        for (int k = 0; k < a.width; ++k) r.reg[k] = emitUnaryF("math.exp", a.reg[k]);
                    } else if (has("log2") && !inst.operands.empty()) {
                        AirVal a = getVal(inst.operands[0]); r.width = a.width;
                        for (int k = 0; k < a.width; ++k) r.reg[k] = emitUnaryF("math.log", a.reg[k]);
                    } else if (has("floor") && !inst.operands.empty()) {
                        AirVal a = getVal(inst.operands[0]); r.width = a.width;
                        for (int k = 0; k < a.width; ++k) r.reg[k] = emitUnaryF("rndd", a.reg[k]);
                    } else if (has("ceil") && !inst.operands.empty()) {
                        AirVal a = getVal(inst.operands[0]); r.width = a.width;
                        for (int k = 0; k < a.width; ++k) r.reg[k] = emitUnaryF("rndu", a.reg[k]);
                    } else if (has("pow") && inst.operands.size() >= 2) {
                        AirVal a = getVal(inst.operands[0]), b = getVal(inst.operands[1]); r.width = a.width;
                        int eps = emitConstBits(0x358637BDu);
                        for (int k = 0; k < a.width; ++k) {
                            int sa = emitCmpSel("gt", a.reg[k], eps, a.reg[k], eps, false);
                            r.reg[k] = emitUnaryF("math.exp", emitBinF("mul", emitUnaryF("math.log", sa), b.reg[k < b.width ? k : 0]));
                        }
                    } else if ((has("fma") || has("fmuladd")) && inst.operands.size() >= 3) {
                        AirVal a = getVal(inst.operands[0]), b = getVal(inst.operands[1]), c = getVal(inst.operands[2]);
                        r.width = a.width;
                        for (int k = 0; k < a.width; ++k)
                            r.reg[k] = emitBinF("add", emitBinF("mul", a.reg[k], b.reg[k < b.width ? k : 0]), c.reg[k < c.width ? k : 0]);
                    } else if (has("saturate") && !inst.operands.empty()) {
                        AirVal a = getVal(inst.operands[0]); r.width = a.width;
                        for (int k = 0; k < a.width; ++k) {
                            int sr = safeReg(a.reg[k]);
                            int d = allocReg();
                            char buf[128]; std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) (sat)r%d.0<1>:f r%d.0<8;8,1>:f", d, sr);
                            emit(buf); r.reg[k] = d;
                        }
                    } else if ((has("fmin") || has("minnum")) && inst.operands.size() >= 2) {
                        AirVal a = getVal(inst.operands[0]), b = getVal(inst.operands[1]); r.width = a.width;
                        for (int k = 0; k < a.width; ++k) r.reg[k] = emitCmpSel("lt", a.reg[k], b.reg[k < b.width ? k : 0], a.reg[k], b.reg[k < b.width ? k : 0], false);
                    } else if ((has("fmax") || has("maxnum")) && inst.operands.size() >= 2) {
                        AirVal a = getVal(inst.operands[0]), b = getVal(inst.operands[1]); r.width = a.width;
                        for (int k = 0; k < a.width; ++k) r.reg[k] = emitCmpSel("gt", a.reg[k], b.reg[k < b.width ? k : 0], a.reg[k], b.reg[k < b.width ? k : 0], false);
                    } else if (has("clamp") && inst.operands.size() >= 3) {
                        AirVal x = getVal(inst.operands[0]), lo = getVal(inst.operands[1]), hi = getVal(inst.operands[2]);
                        r.width = x.width;
                        for (int k = 0; k < x.width; ++k) {
                            int m = emitCmpSel("gt", x.reg[k], lo.reg[k < lo.width ? k : 0], x.reg[k], lo.reg[k < lo.width ? k : 0], false);
                            r.reg[k] = emitCmpSel("lt", m, hi.reg[k < hi.width ? k : 0], m, hi.reg[k < hi.width ? k : 0], false);
                        }
                    } else {
                        r.width = 1; r.reg[0] = emitConstBits(0u);
                    }
                    if (inst.id != 0) vals[inst.id] = r;
                    break;
                }
                case 10u: { // RET
                    if (stage == IGGT_SHADER_STAGE_FRAGMENT && !inst.operands.empty()) {
                        AirVal rv = getVal(inst.operands[0]);
                        char buf[128];
                        for (int c = 0; c < 4; ++c) {
                            int sr = (c < rv.width && rv.reg[c] >= 0) ? rv.reg[c] : emitConstBits(c == 3 ? 0x3F800000u : 0u);
                            std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f", 124 + c, sr);
                            emit(buf);
                        }
                        emit("sendc.rc (8|M0) null r124 null 0x0 0x08031400 {EOT}");
                        emittedReturn = true;
                    } else if (stage == IGGT_SHADER_STAGE_VERTEX) {
                        AirVal posV = !inst.operands.empty() ? getVal(inst.operands[0]) : AirVal{};
                        emit("(W) mov (8|M0) r112.0<1>:ud r1.0<8;8,1>:ud");
                        emit("(W) mov (8|M0) r113.0<1>:ud 0:ud");
                        emit("(W) mov (8|M0) r114.0<1>:ud 0:ud");
                        emit("(W) mov (8|M0) r115.0<1>:ud 0:ud");
                        emit("(W) mov (8|M0) r116.0<1>:ud 0:ud");
                        char buf[128];
                        for (int c = 0; c < 4; ++c) {
                            int sr = (c < posV.width && posV.reg[c] >= 0) ? posV.reg[c] : (1000 + c);
                            std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f", 117 + c, sr);
                            emit(buf);
                        }
                        emit("send.urb (8|M0) null r112 null 0x0 0x12080007");
                        emit("(W) mov (8|M0) r121.0<1>:ud r1.0<8;8,1>:ud");
                        for (int c = 0; c < 4; ++c) {
                            int ar = (posV.isAgg && c < posV.aggWidth[1] && posV.aggReg[1][c] >= 0)
                                   ? posV.aggReg[1][c] : (1004 + c);
                            std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f", 122 + c, ar);
                            emit(buf);
                        }
                        emit("send.urb (8|M0) null r121 null 0x0 0x0A080027 {EOT}");
                        emittedReturn = true;
                    }
                    break;
                }
                default: break;
            }
            releaseDeadValues(instIdx, lastUse);
        }

        std::ostringstream os;
        if (stage == IGGT_SHADER_STAGE_COMPUTE) {
            os << "(W) mov (8|M0) r127.0<1>:ud r0.0<8;8,1>:ud\n";
            os << "(W) shl (8|M0) r16.0<1>:ud r0.1<0;1,0>:ud 3:uw\n";
            os << "(W) mov (8|M0) r17.0<1>:uw 0x76543210:uv\n";
            os << "(W) add (8|M0) r16.0<1>:ud r16.0<8;8,1>:ud r17.0<8;8,1>:uw\n";
            os << "(W) mov (8|M0) r18.0<1>:ud r0.6<0;1,0>:ud\n";
            for (const auto &l : lines) os << l << "\n";
            os << "(W) send.dc0 (8|M0) r122 r127 null 0x0 0x0219E000\n";
            os << "(W) mov (8|M0) null<1>:ud r122.0<8;8,1>:ud\n";
            os << "(W) send.ts (8|M0) null r127 null 0x0 0x02000010 {EOT}\n";
        } else if (stage == IGGT_SHADER_STAGE_FRAGMENT) {
            const int s0 = usesPushConstants ? 6 : 4;
            const int s1 = s0 + 1;
            os << "(W) mad (8|M0) r16.0<1>:f r" << s0 << ".3<0;0>:f r2.0<8;1>:f r" << s0 << ".0<0>:f\n";
            os << "(W) mad (8|M0) r17.0<1>:f r" << s0 << ".7<0;0>:f r2.0<8;1>:f r" << s0 << ".4<0>:f\n";
            os << "(W) mad (8|M0) r18.0<1>:f r" << s1 << ".3<0;0>:f r2.0<8;1>:f r" << s1 << ".0<0>:f\n";
            os << "(W) mad (8|M0) r19.0<1>:f r" << s1 << ".7<0;0>:f r2.0<8;1>:f r" << s1 << ".4<0>:f\n";
            os << "(W) mad (8|M0) r16.0<1>:f r16.0<8;1>:f r3.0<8;1>:f r" << s0 << ".1<0>:f\n";
            os << "(W) mad (8|M0) r17.0<1>:f r17.0<8;1>:f r3.0<8;1>:f r" << s0 << ".5<0>:f\n";
            os << "(W) mad (8|M0) r18.0<1>:f r18.0<8;1>:f r3.0<8;1>:f r" << s1 << ".1<0>:f\n";
            os << "(W) mad (8|M0) r19.0<1>:f r19.0<8;1>:f r3.0<8;1>:f r" << s1 << ".5<0>:f\n";
            for (const auto &l : lines) os << l << "\n";
            if (!emittedReturn) {
                os << "(W) mov (8|M0) r124.0<1>:f r16.0<8;8,1>:f\n";
                os << "(W) mov (8|M0) r125.0<1>:f r17.0<8;8,1>:f\n";
                os << "(W) mov (8|M0) r126.0<1>:f r18.0<8;8,1>:f\n";
                os << "(W) mov (8|M0) r127.0<1>:f r19.0<8;8,1>:f\n";
                os << "sendc.rc (8|M0) null r124 null 0x0 0x08031400 {EOT}\n";
            }
        } else {
            const int inBase = usesPushConstants ? 6 : 4;
            for (const auto &raw : lines) {
                std::string line = raw;
                for (int k = 7; k >= 0; --k) {
                    std::string needle = "r" + std::to_string(1000 + k);
                    std::string repl = "r" + std::to_string(inBase + k);
                    size_t p = 0;
                    while ((p = line.find(needle, p)) != std::string::npos) {
                        line.replace(p, needle.size(), repl);
                        p += repl.size();
                    }
                }
                os << line << "\n";
            }
        }
        outAsm = os.str();
        return err.empty();
    }
};

} // namespace

extern "C" {

int IGGTParseMetallib(const void *data, size_t bytes,
                      IGGTMetallibArchive *outArchive,
                      char *errBuf, size_t errBufBytes) {
    if (!data || !outArchive) return 0;
    std::memset(outArchive, 0, sizeof(*outArchive));
    const uint8_t *raw = static_cast<const uint8_t *>(data);
    size_t mtlbOff = 0, mtlbLen = bytes;

    // Handle Universal FAT (0xCAFEBABE) metallib container by finding its first MTLB slice.
    if (bytes >= 28 && raw[0] == 0xCA && raw[1] == 0xFE && raw[2] == 0xBA && raw[3] == 0xBE) {
        uint32_t nfat = rdU32BE(raw + 4);
        bool found = false;
        for (uint32_t i = 0; i < nfat && i < 64 && 8u + (i + 1u) * 20u <= bytes; ++i) {
            uint32_t sOff = rdU32BE(raw + 8u + i * 20u + 8u);
            uint32_t sSz = rdU32BE(raw + 8u + i * 20u + 12u);
            if (sOff <= bytes && sSz >= 88 && sSz <= bytes - sOff &&
                std::memcmp(raw + sOff, "MTLB", 4) == 0) {
                mtlbOff = sOff; mtlbLen = sSz; found = true; break;
            }
        }
        if (!found) {
            if (errBuf && errBufBytes) std::snprintf(errBuf, errBufBytes, "Universal metallib contains no MTLB AIR slice");
            return 0;
        }
    }

    const uint8_t *m = raw + mtlbOff;
    if (mtlbLen < 88 || std::memcmp(m, "MTLB", 4) != 0) {
        if (errBuf && errBufBytes) std::snprintf(errBuf, errBufBytes, "Invalid MTLB header");
        return 0;
    }
    uint64_t recOff = rdU64LE(m + 24);
    uint64_t recSz  = rdU64LE(m + 32);
    uint64_t airOff = rdU64LE(m + 72);
    uint64_t airSz  = rdU64LE(m + 80);
    if (recOff < 88 || recOff + 4 > mtlbLen || recSz > mtlbLen - (recOff + 4) ||
        airOff > mtlbLen || airSz > mtlbLen - airOff) {
        if (errBuf && errBufBytes) std::snprintf(errBuf, errBufBytes, "Invalid MTLB section bounds");
        return 0;
    }

    uint32_t fnCount = rdU32LE(m + recOff);
    if (fnCount > 16384u) {
        if (errBuf && errBufBytes) std::snprintf(errBuf, errBufBytes, "MTLB function count exceeds limit");
        return 0;
    }

    std::vector<IGGTMetallibFunctionDesc> descs;
    descs.reserve(fnCount);
    size_t pos = static_cast<size_t>(recOff) + 4u;
    size_t recEnd = pos + static_cast<size_t>(recSz);

    for (uint32_t idx = 0; idx < fnCount && pos + 4 <= recEnd; ++idx) {
        uint32_t sz = rdU32LE(m + pos);
        if (sz < 8 || pos + sz > recEnd) break;
        size_t q = pos + 4u, end = pos + sz;
        std::string name;
        uint8_t rawType = 0xFF;
        uint64_t relAir = 0, wrappedSz = 0;
        bool hasOfft = false, hasMdsz = false;

        while (q + 4 <= end) {
            const uint8_t *tag = m + q; q += 4;
            if (std::memcmp(tag, "ENDT", 4) == 0) break;
            if (q + 2 > end) break;
            uint16_t tsz = rdU16LE(m + q); q += 2;
            if (q + tsz > end) break;
            if (std::memcmp(tag, "NAME", 4) == 0 && tsz > 1) {
                name.assign(reinterpret_cast<const char *>(m + q), tsz - 1);
            } else if (std::memcmp(tag, "TYPE", 4) == 0 && tsz >= 1) {
                rawType = m[q];
            } else if (std::memcmp(tag, "OFFT", 4) == 0 && tsz == 24) {
                relAir = rdU64LE(m + q + 16);
                hasOfft = true;
            } else if (std::memcmp(tag, "MDSZ", 4) == 0 && tsz == 8) {
                wrappedSz = rdU64LE(m + q);
                hasMdsz = true;
            }
            q += tsz;
        }

        if (!name.empty() && hasOfft && hasMdsz && wrappedSz >= 20 && relAir + wrappedSz <= airSz) {
            size_t wOff = static_cast<size_t>(airOff + relAir);
            uint32_t wMagic = rdU32LE(m + wOff);
            uint32_t bcOff = 0, bcLen = 0;
            if (wMagic == 0x0B17C0DEu) {
                uint32_t inner = rdU32LE(m + wOff + 8);
                uint32_t len = rdU32LE(m + wOff + 12);
                if (inner >= 20 && inner <= wrappedSz && len <= wrappedSz - inner) {
                    bcOff = static_cast<uint32_t>(wOff + inner);
                    bcLen = len;
                }
            } else if (m[wOff] == 'B' && m[wOff + 1] == 'C' && m[wOff + 2] == 0xC0 && m[wOff + 3] == 0xDE) {
                bcOff = static_cast<uint32_t>(wOff);
                bcLen = static_cast<uint32_t>(wrappedSz);
            }
            if (bcLen >= 8 && m[bcOff] == 'B' && m[bcOff + 1] == 'C' && m[bcOff + 2] == 0xC0 && m[bcOff + 3] == 0xDE) {
                IGGTMetallibFunctionDesc fd = {};
                std::snprintf(fd.name, sizeof(fd.name), "%s", name.c_str());
                fd.rawType = rawType;
                fd.stage = (rawType == 0) ? IGGT_SHADER_STAGE_VERTEX
                         : ((rawType == 2) ? IGGT_SHADER_STAGE_COMPUTE : IGGT_SHADER_STAGE_FRAGMENT);
                fd.bitcodeOffset = bcOff;
                fd.bitcodeBytes = bcLen;
                descs.push_back(fd);
            }
        }
        pos = end;
    }

    uint8_t *copy = static_cast<uint8_t *>(std::malloc(mtlbLen));
    IGGTMetallibFunctionDesc *fArr = static_cast<IGGTMetallibFunctionDesc *>(
        std::calloc(std::max<size_t>(1, descs.size()), sizeof(IGGTMetallibFunctionDesc)));
    if (!copy || !fArr) { std::free(copy); std::free(fArr); return 0; }
    std::memcpy(copy, m, mtlbLen);
    if (!descs.empty()) std::memcpy(fArr, descs.data(), descs.size() * sizeof(IGGTMetallibFunctionDesc));
    outArchive->mtlbCopy = copy;
    outArchive->mtlbBytes = static_cast<uint32_t>(mtlbLen);
    outArchive->functions = fArr;
    outArchive->functionCount = static_cast<uint32_t>(descs.size());
    return 1;
}

void IGGTFreeMetallib(IGGTMetallibArchive *archive) {
    if (!archive) return;
    std::free(archive->mtlbCopy);
    std::free(archive->functions);
    std::memset(archive, 0, sizeof(*archive));
}

int IGGTInspectAirBitcode(const uint8_t *bitcode, uint32_t bitcodeBytes,
                          uint32_t *outTypeCount, uint32_t *outFuncCount,
                          uint32_t *outInstCount, char *errBuf, size_t errBufBytes) {
    LlvmModule mod;
    std::string err;
    if (!decodeLlvmBitcode(bitcode, bitcodeBytes, mod, err)) {
        if (errBuf && errBufBytes) std::snprintf(errBuf, errBufBytes, "%s", err.c_str());
        return 0;
    }
    if (outTypeCount) *outTypeCount = static_cast<uint32_t>(mod.types.size());
    if (outFuncCount) *outFuncCount = static_cast<uint32_t>(mod.funcs.size());
    if (outInstCount) *outInstCount = mod.totalInsts;
    return 1;
}

int IGGTCompileAirBitcode(const uint8_t *bitcode, uint32_t bitcodeBytes,
                          const char *funcName, IGGTShaderStage stage,
                          IGGTCompiledFunction *outFunc,
                          char *errBuf, size_t errBufBytes) {
    if (!bitcode || !bitcodeBytes || !funcName || !outFunc) return 0;
    std::memset(outFunc, 0, sizeof(*outFunc));
    LlvmModule mod;
    std::string err;
    if (!decodeLlvmBitcode(bitcode, bitcodeBytes, mod, err)) {
        if (errBuf && errBufBytes) std::snprintf(errBuf, errBufBytes, "%s", err.c_str());
        return 0;
    }

    const LlvmFunc *target = nullptr;
    for (const auto &f : mod.funcs) {
        if (!f.isProto && (f.name == funcName || f.name.find(funcName) != std::string::npos)) {
            target = &f; break;
        }
    }
    if (!target) {
        for (const auto &f : mod.funcs) if (!f.isProto) { target = &f; break; }
    }
    if (!target) {
        if (errBuf && errBufBytes) std::snprintf(errBuf, errBufBytes, "No defined AIR function '%s' in bitcode", funcName);
        return 0;
    }

    AirToGen12 lowerer(mod, *target, stage);
    std::string asmText;
    if (!lowerer.lower(asmText)) {
        if (errBuf && errBufBytes) std::snprintf(errBuf, errBufBytes, "%s", lowerer.err.c_str());
        return 0;
    }

    uint8_t *bin = nullptr;
    uint32_t binBytes = 0;
    if (!IGGTAssembleGen12p1(asmText.c_str(), &bin, &binBytes, errBuf, errBufBytes)) return 0;

    std::snprintf(outFunc->name, sizeof(outFunc->name), "%s", funcName);
    outFunc->stage = stage;
    outFunc->binary = bin;
    outFunc->binaryBytes = binBytes;
    outFunc->usesTexture = lowerer.usesTexture ? 1 : 0;
    outFunc->usesPushConstants = lowerer.usesPushConstants ? 1 : 0;
    outFunc->asmText = static_cast<char *>(std::malloc(asmText.size() + 1));
    if (outFunc->asmText) std::memcpy(outFunc->asmText, asmText.c_str(), asmText.size() + 1);
    return 1;
}

} // extern "C"
