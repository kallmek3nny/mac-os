// SPDX-License-Identifier: MIT
// In-process Metal Shading Language (MSL) -> Tiger Lake (Gen12 12p1) GEN ISA
// compiler backed by Intel's libiga_s64.a (IGA_GEN12p1 + SWSB auto-deps).
#include "IntelGtShaderCompiler.h"
#include "iga.h"

#include <cctype>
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

// ===== 1. IGA 12p1 Assembler Wrapper =====

bool assembleGen12p1(const std::string &asmText,
                     std::vector<uint8_t> &outBin,
                     std::string &errOut) {
    iga_context_options_t ctxOpts = IGA_CONTEXT_OPTIONS_INIT(IGA_GEN12p1);
    iga_context_t ctx = nullptr;
    iga_status_t st = iga_context_create(&ctxOpts, &ctx);
    if (st != IGA_SUCCESS || !ctx) {
        errOut = "iga_context_create(IGA_GEN12p1) failed";
        return false;
    }

    iga_assemble_options_t asmOpts = IGA_ASSEMBLE_OPTIONS_INIT();
    asmOpts.enabled_warnings = IGA_WARNINGS_NONE;
    asmOpts.encoder_opts = IGA_ENCODER_OPT_AUTO_DEPENDENCIES |
                           IGA_ENCODER_OPT_FORCE_NO_COMPACT;

    void *bits = nullptr;
    uint32_t bitBytes = 0;
    st = iga_context_assemble(ctx, &asmOpts, asmText.c_str(), &bits, &bitBytes);
    if (st != IGA_SUCCESS || !bits || bitBytes == 0 || (bitBytes & 15u) != 0u) {
        const iga_diagnostic_t *errs = nullptr;
        uint32_t errCount = 0;
        if (iga_context_get_errors(ctx, &errs, &errCount) == IGA_SUCCESS && errCount > 0) {
            std::ostringstream os;
            os << "IGA 12p1 assemble failed (" << errCount << " error(s)): "
               << "line " << errs[0].line << ":" << errs[0].column << " "
               << (errs[0].message ? errs[0].message : "unknown");
            errOut = os.str();
        } else {
            errOut = "IGA 12p1 assemble failed";
        }
        iga_context_release(ctx);
        return false;
    }

    outBin.assign(static_cast<const uint8_t *>(bits),
                  static_cast<const uint8_t *>(bits) + bitBytes);
    iga_context_release(ctx);
    return true;
}

// ===== 2. MSL Lexer =====

enum class TokKind {
    Eof, Ident, FloatLit, IntLit,
    LParen, RParen, LBrace, RBrace, LBracket, RBracket,
    Semi, Comma, Dot, Question, Colon,
    Plus, Minus, Star, Slash,
    Assign, PlusEq, MinusEq, StarEq, SlashEq,
    PlusPlus, MinusMinus,
    EqEq, BangEq, Lt, LtEq, Gt, GtEq,
    AmpAmp, PipePipe, Bang,
};

struct Token {
    TokKind kind = TokKind::Eof;
    std::string text;
    double numVal = 0.0;
    int intVal = 0;
    int line = 1;
};

std::vector<Token> lexMSL(const std::string &src) {
    std::vector<Token> out;
    size_t i = 0, n = src.size();
    int line = 1;
    while (i < n) {
        char c = src[i];
        if (c == '\n') { ++line; ++i; continue; }
        if (std::isspace(static_cast<unsigned char>(c))) { ++i; continue; }
        // Preprocessor lines (#include, #define, etc.)
        if (c == '#') {
            while (i < n && src[i] != '\n') ++i;
            continue;
        }
        // Comments
        if (c == '/' && i + 1 < n && src[i + 1] == '/') {
            while (i < n && src[i] != '\n') ++i;
            continue;
        }
        if (c == '/' && i + 1 < n && src[i + 1] == '*') {
            i += 2;
            while (i + 1 < n && !(src[i] == '*' && src[i + 1] == '/')) {
                if (src[i] == '\n') ++line;
                ++i;
            }
            if (i + 1 < n) i += 2;
            continue;
        }
        // Identifiers
        if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
            size_t s = i;
            while (i < n && (std::isalnum(static_cast<unsigned char>(src[i])) || src[i] == '_')) ++i;
            out.push_back({TokKind::Ident, src.substr(s, i - s), 0.0, 0, line});
            continue;
        }
        // Numbers
        if (std::isdigit(static_cast<unsigned char>(c)) ||
            (c == '.' && i + 1 < n && std::isdigit(static_cast<unsigned char>(src[i + 1])))) {
            size_t s = i;
            bool isFloat = (c == '.');
            if (c == '0' && i + 1 < n && (src[i + 1] == 'x' || src[i + 1] == 'X')) {
                i += 2;
                while (i < n && std::isxdigit(static_cast<unsigned char>(src[i]))) ++i;
                std::string t = src.substr(s, i - s);
                if (i < n && (src[i] == 'u' || src[i] == 'U')) ++i;
                int v = static_cast<int>(std::strtoul(t.c_str(), nullptr, 16));
                out.push_back({TokKind::IntLit, t, static_cast<double>(v), v, line});
                continue;
            }
            while (i < n && std::isdigit(static_cast<unsigned char>(src[i]))) ++i;
            if (i < n && src[i] == '.') {
                isFloat = true; ++i;
                while (i < n && std::isdigit(static_cast<unsigned char>(src[i]))) ++i;
            }
            if (i < n && (src[i] == 'e' || src[i] == 'E')) {
                isFloat = true; ++i;
                if (i < n && (src[i] == '+' || src[i] == '-')) ++i;
                while (i < n && std::isdigit(static_cast<unsigned char>(src[i]))) ++i;
            }
            std::string numStr = src.substr(s, i - s);
            if (i < n && (src[i] == 'f' || src[i] == 'F' || src[i] == 'h' || src[i] == 'H')) {
                isFloat = true; ++i;
            } else if (i < n && (src[i] == 'u' || src[i] == 'U')) {
                ++i;
            }
            if (isFloat) {
                out.push_back({TokKind::FloatLit, numStr, std::strtod(numStr.c_str(), nullptr), 0, line});
            } else {
                int v = static_cast<int>(std::strtol(numStr.c_str(), nullptr, 10));
                out.push_back({TokKind::IntLit, numStr, static_cast<double>(v), v, line});
            }
            continue;
        }
        // Two-char punctuation
        auto two = [&](char a, char b, TokKind k) -> bool {
            if (c == a && i + 1 < n && src[i + 1] == b) {
                out.push_back({k, src.substr(i, 2), 0.0, 0, line});
                i += 2;
                return true;
            }
            return false;
        };
        if (two('+', '=', TokKind::PlusEq) || two('-', '=', TokKind::MinusEq) ||
            two('*', '=', TokKind::StarEq) || two('/', '=', TokKind::SlashEq) ||
            two('+', '+', TokKind::PlusPlus) || two('-', '-', TokKind::MinusMinus) ||
            two('=', '=', TokKind::EqEq) || two('!', '=', TokKind::BangEq) ||
            two('<', '=', TokKind::LtEq) || two('>', '=', TokKind::GtEq) ||
            two('&', '&', TokKind::AmpAmp) || two('|', '|', TokKind::PipePipe))
            continue;

        TokKind single = TokKind::Eof;
        switch (c) {
            case '(': single = TokKind::LParen; break;
            case ')': single = TokKind::RParen; break;
            case '{': single = TokKind::LBrace; break;
            case '}': single = TokKind::RBrace; break;
            case '[': single = TokKind::LBracket; break;
            case ']': single = TokKind::RBracket; break;
            case ';': single = TokKind::Semi; break;
            case ',': single = TokKind::Comma; break;
            case '.': single = TokKind::Dot; break;
            case '?': single = TokKind::Question; break;
            case ':': single = TokKind::Colon; break;
            case '+': single = TokKind::Plus; break;
            case '-': single = TokKind::Minus; break;
            case '*': single = TokKind::Star; break;
            case '/': single = TokKind::Slash; break;
            case '=': single = TokKind::Assign; break;
            case '<': single = TokKind::Lt; break;
            case '>': single = TokKind::Gt; break;
            case '!': single = TokKind::Bang; break;
            default: ++i; continue;
        }
        out.push_back({single, std::string(1, c), 0.0, 0, line});
        ++i;
    }
    out.push_back({TokKind::Eof, "", 0.0, 0, line});
    return out;
}

// ===== 3. Scalarized SIMD8 Tiger Lake (12p1) Register-Based Code Generator =====

struct Val {
    int width = 0;       // 1..4 for float/uint vectors, 16 for float4x4 (mvp)
    bool isUint = false; // true if integer/uint lane value (:ud)
    bool isMvp = false;  // special marker for built-in float4x4 mvp in r2..r3
    int reg[4] = {-1, -1, -1, -1};
};

struct ParamBinding {
    enum class Kind { StageIn, Buffer, Texture, Sampler, ThreadGid, UniformStruct, Unknown };
    Kind kind = Kind::Unknown;
    int index = 0;         // [[buffer(N)]], [[texture(N)]], [[sampler(N)]]
    std::string typeName;  // struct or scalar type name
    std::string name;
};

struct StructField {
    std::string typeName;
    std::string name;
    int vecWidth = 4;      // 1..4 or 16 (float4x4)
    int float4Slot = 0;    // slot index in float4 units (for uniform structs)
    bool isPosition = false;
};

struct StructDef {
    std::string name;
    std::vector<StructField> fields;
};

static uint32_t floatBits(float f) {
    uint32_t u = 0;
    std::memcpy(&u, &f, 4);
    return u;
}

class Gen12Compiler {
public:
    IGGTShaderStage stage = IGGT_SHADER_STAGE_FRAGMENT;
    std::string funcName;
    const std::vector<Token> &toks;
    const std::map<std::string, StructDef> &structs;
    size_t pos = 0;
    std::string err;

    // Parsed parameter bindings
    std::map<std::string, ParamBinding> params;
    std::string stageInParam;
    std::string returnTypeName;

    // Code emission & register allocation
    std::vector<std::string> bodyLines;
    bool regUsed[128] = {};
    int regMin = 24;
    int regMax = 111;
    bool usesTexture = false;
    bool usesPushConstants = false;
    bool hasReturn = false;
    Val retPos = {};
    Val retAttr = {};
    Val retFrag = {};

    // Active predicate for compute bounds guard (if (gid < N))
    bool hasActivePred = false;
    std::string activePred; // e.g., "(f0.1)"

    // Variable scopes
    struct VarInfo {
        std::string name;
        Val val;
        bool isStruct = false;
        std::string structType;
        std::map<std::string, Val> fields;
        bool pinned = false; // don't free on temp sweep
    };
    std::vector<std::map<std::string, VarInfo>> scopes;
    std::vector<int> stmtTemps;
    int labelCounter = 0;

    Gen12Compiler(const std::vector<Token> &t, const std::map<std::string, StructDef> &s, size_t startPos)
        : toks(t), structs(s), pos(startPos) {}

    const Token &peek(size_t off = 0) const {
        return (pos + off < toks.size()) ? toks[pos + off] : toks.back();
    }
    const Token &advance() {
        const Token &t = peek();
        if (pos + 1 < toks.size()) ++pos;
        return t;
    }
    bool match(TokKind k) {
        if (peek().kind == k) { advance(); return true; }
        return false;
    }
    bool matchIdent(const char *s) {
        if (peek().kind == TokKind::Ident && peek().text == s) { advance(); return true; }
        return false;
    }
    bool fail(const std::string &msg) {
        if (err.empty()) {
            std::ostringstream os;
            os << funcName << " (line " << peek().line << "): " << msg;
            err = os.str();
        }
        return false;
    }

    int allocReg(bool isTemp = true) {
        for (int r = regMin; r <= regMax; ++r) {
            if (!regUsed[r]) {
                regUsed[r] = true;
                if (isTemp) stmtTemps.push_back(r);
                return r;
            }
        }
        fail("Out of Tiger Lake GRF registers (shader too complex)");
        return regMin;
    }
    void freeReg(int r) {
        if (r >= regMin && r <= regMax) regUsed[r] = false;
    }
    void freeVal(const Val &v) {
        for (int i = 0; i < v.width && i < 4; ++i) freeReg(v.reg[i]);
    }
    void flushTemps() {
        for (int r : stmtTemps) freeReg(r);
        stmtTemps.clear();
    }
    void pinVal(const Val &v) {
        for (int i = 0; i < v.width && i < 4; ++i) {
            for (auto it = stmtTemps.begin(); it != stmtTemps.end(); ++it) {
                if (*it == v.reg[i]) { stmtTemps.erase(it); break; }
            }
        }
    }

    void emit(const std::string &line) { bodyLines.push_back(line); }

    std::string rName(int r) const { return "r" + std::to_string(r); }

    int emitConstF(float f) {
        int d = allocReg();
        char buf[128];
        std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:ud 0x%08X:ud", d, floatBits(f));
        emit(buf);
        return d;
    }
    int emitConstU(uint32_t u) {
        int d = allocReg();
        char buf[128];
        std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:ud 0x%08X:ud", d, u);
        emit(buf);
        return d;
    }
    int emitUniformFloat(int grf, int lane) {
        int d = allocReg();
        char buf[128];
        std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:f r%d.%d<0;1,0>:f", d, grf, lane);
        emit(buf);
        return d;
    }
    int emitUniformUint(int grf, int lane) {
        int d = allocReg();
        char buf[128];
        std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:ud r%d.%d<0;1,0>:ud", d, grf, lane);
        emit(buf);
        return d;
    }
    int emitMovF(int src, const char *mod = "") {
        int d = allocReg();
        char buf[128];
        std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:f %sr%d.0<8;8,1>:f", d, mod, src);
        emit(buf);
        return d;
    }
    int emitSatF(int src) {
        int d = allocReg();
        char buf[128];
        std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) (sat)r%d.0<1>:f r%d.0<8;8,1>:f", d, src);
        emit(buf);
        return d;
    }
    int emitUnaryOp(const char *op, int src) {
        int d = allocReg();
        char buf[128];
        std::snprintf(buf, sizeof(buf), "(W) %s (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f", op, d, src);
        emit(buf);
        return d;
    }
    int emitBinF(const char *op, int a, int b, bool negB = false) {
        int d = allocReg();
        char buf[160];
        std::snprintf(buf, sizeof(buf), "(W) %s (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f %sr%d.0<8;8,1>:f",
                      op, d, a, negB ? "-" : "", b);
        emit(buf);
        return d;
    }
    int emitBinU(const char *op, int a, int b, bool negB = false) {
        int d = allocReg();
        char buf[160];
        std::snprintf(buf, sizeof(buf), "(W) %s (8|M0) r%d.0<1>:ud r%d.0<8;8,1>:ud %sr%d.0<8;8,1>:ud",
                      op, d, a, negB ? "-" : "", b);
        emit(buf);
        return d;
    }
    int emitDivF(int a, int b) {
        int inv = emitUnaryOp("math.inv", b);
        return emitBinF("mul", a, inv);
    }
    int emitCmpSelF(const char *cond, int lhs, int rhs, int tVal, int fVal, bool isUintCmp = false) {
        int d = allocReg();
        char buf[160];
        const char *ty = isUintCmp ? "ud" : "f";
        std::snprintf(buf, sizeof(buf), "(W) cmp (8|M0) (%s)f0.0 null<1>:%s r%d.0<8;8,1>:%s r%d.0<8;8,1>:%s",
                      cond, ty, lhs, ty, rhs, ty);
        emit(buf);
        std::snprintf(buf, sizeof(buf), "(W&f0.0) sel (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f r%d.0<8;8,1>:f",
                      d, tVal, fVal);
        emit(buf);
        return d;
    }
    Val toFloatVal(const Val &v) {
        if (!v.isUint) return v;
        Val r = v;
        r.isUint = false;
        for (int i = 0; i < v.width; ++i) {
            int d = allocReg();
            char buf[128];
            std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:f r%d.0<8;8,1>:ud", d, v.reg[i]);
            emit(buf);
            r.reg[i] = d;
        }
        return r;
    }
    Val toUintVal(const Val &v) {
        if (v.isUint) return v;
        Val r = v;
        r.isUint = true;
        for (int i = 0; i < v.width; ++i) {
            int d = allocReg();
            char buf[128];
            std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:ud r%d.0<8;8,1>:f", d, v.reg[i]);
            emit(buf);
            r.reg[i] = d;
        }
        return r;
    }

    static int typeWidth(const std::string &t) {
        if (t == "float" || t == "half" || t == "int" || t == "uint" || t == "bool") return 1;
        if (t == "float2" || t == "half2" || t == "int2" || t == "uint2") return 2;
        if (t == "float3" || t == "half3" || t == "int3" || t == "uint3") return 3;
        if (t == "float4" || t == "half4" || t == "int4" || t == "uint4") return 4;
        if (t == "float4x4") return 16;
        return 0;
    }
    static bool typeIsUint(const std::string &t) {
        return t == "uint" || t == "int" || t == "bool" ||
               t == "uint2" || t == "uint3" || t == "uint4" ||
               t == "int2" || t == "int3" || t == "int4";
    }

    VarInfo *lookupVar(const std::string &name) {
        for (int s = static_cast<int>(scopes.size()) - 1; s >= 0; --s) {
            auto it = scopes[s].find(name);
            if (it != scopes[s].end()) return &it->second;
        }
        return nullptr;
    }

    void skipAttributes() {
        while (peek().kind == TokKind::LBracket && peek(1).kind == TokKind::LBracket) {
            advance(); advance();
            int depth = 2;
            while (depth > 0 && peek().kind != TokKind::Eof) {
                if (peek().kind == TokKind::LBracket) ++depth;
                else if (peek().kind == TokKind::RBracket) --depth;
                advance();
            }
        }
    }

    bool parseAttribute(std::string &attrName, int &attrIdx) {
        attrName.clear(); attrIdx = 0;
        if (!(peek().kind == TokKind::LBracket && peek(1).kind == TokKind::LBracket)) return false;
        advance(); advance();
        if (peek().kind == TokKind::Ident) attrName = advance().text;
        if (match(TokKind::LParen)) {
            if (peek().kind == TokKind::IntLit) attrIdx = advance().intVal;
            match(TokKind::RParen);
        }
        match(TokKind::RBracket); match(TokKind::RBracket);
        return true;
    }

    bool parseParams() {
        if (!match(TokKind::LParen)) return fail("Expected '(' for parameter list");
        while (peek().kind != TokKind::RParen && peek().kind != TokKind::Eof) {
            // Skip qualifiers: constant, device, thread, const, volatile
            bool isConstAddr = false, isDeviceAddr = false;
            while (peek().kind == TokKind::Ident &&
                   (peek().text == "constant" || peek().text == "device" ||
                    peek().text == "thread" || peek().text == "const" ||
                    peek().text == "threadgroup")) {
                if (peek().text == "constant") isConstAddr = true;
                if (peek().text == "device") isDeviceAddr = true;
                advance();
            }
            if (peek().kind != TokKind::Ident) return fail("Expected parameter type");
            std::string ty = advance().text;
            // Handle template types like texture2d<float>
            if (peek().kind == TokKind::Lt) {
                int depth = 0;
                do {
                    if (peek().kind == TokKind::Lt) ++depth;
                    else if (peek().kind == TokKind::Gt) --depth;
                    advance();
                } while (depth > 0 && peek().kind != TokKind::Eof);
            }
            while (peek().kind == TokKind::Star || (peek().kind == TokKind::Ident && peek().text == "const"))
                advance();
            // Reference &
            // (lexer skips single '&', handled if present)
            if (peek().kind != TokKind::Ident) return fail("Expected parameter name");
            std::string pname = advance().text;
            std::string attr; int idx = 0;
            parseAttribute(attr, idx);
            skipAttributes();

            ParamBinding pb;
            pb.name = pname;
            pb.typeName = ty;
            pb.index = idx;
            if (attr == "stage_in") {
                pb.kind = ParamBinding::Kind::StageIn;
                stageInParam = pname;
            } else if (attr == "thread_position_in_grid") {
                pb.kind = ParamBinding::Kind::ThreadGid;
            } else if (attr == "texture" || ty == "texture2d") {
                pb.kind = ParamBinding::Kind::Texture;
            } else if (attr == "sampler" || ty == "sampler") {
                pb.kind = ParamBinding::Kind::Sampler;
            } else if (attr == "buffer") {
                if (isConstAddr && structs.count(ty))
                    pb.kind = ParamBinding::Kind::UniformStruct;
                else if (isConstAddr && !isDeviceAddr && (ty == "float4" || ty == "uint4" || ty == "float"))
                    pb.kind = ParamBinding::Kind::UniformStruct;
                else
                    pb.kind = ParamBinding::Kind::Buffer;
            }
            params[pname] = pb;
            if (!match(TokKind::Comma)) break;
        }
        return match(TokKind::RParen) || fail("Expected ')' after parameters");
    }

    // Read a uniform float4 (slot 0..3) from push constants for the current stage.
    Val loadUniformSlot(int slot, bool isUint = false) {
        if (slot < 0) slot = 0;
        if (slot > 3) slot = 3;
        int baseGrf = 0;
        if (stage == IGGT_SHADER_STAGE_VERTEX) {
            usesPushConstants = true; // Enables 4-GRF VS push constants: r4..r5 = vsParams[0..3]!
            baseGrf = 4 + (slot / 2);
        } else if (stage == IGGT_SHADER_STAGE_FRAGMENT) {
            usesPushConstants = true; // Enables 2-GRF PS push constants: r4..r5 = psParams[0..3]!
            baseGrf = 4 + (slot / 2);
        } else {
            // Compute cross-thread CURBE pushed after Per-Thread URB (2 GRFs r1..r2) into r3..r4!
            baseGrf = 3 + (slot / 2);
        }
        int laneBase = (slot % 2) * 4;
        Val v;
        v.width = 4;
        v.isUint = isUint;
        for (int c = 0; c < 4; ++c)
            v.reg[c] = isUint ? emitUniformUint(baseGrf, laneBase + c)
                              : emitUniformFloat(baseGrf, laneBase + c);
        return v;
    }

    Val applySwizzle(const Val &v, const std::string &sw) {
        if (sw.empty() || sw.size() > 4) { fail("Invalid swizzle '." + sw + "'"); return {}; }
        Val r;
        r.width = static_cast<int>(sw.size());
        r.isUint = v.isUint;
        for (size_t i = 0; i < sw.size(); ++i) {
            int idx = -1;
            switch (sw[i]) {
                case 'x': case 'r': case 's': idx = 0; break;
                case 'y': case 'g': case 't': idx = 1; break;
                case 'z': case 'b': case 'p': idx = 2; break;
                case 'w': case 'a': case 'q': idx = 3; break;
                default: fail("Unknown swizzle component"); return {};
            }
            if (idx >= v.width) { fail("Swizzle component out of bounds"); return {}; }
            r.reg[i] = v.reg[idx];
        }
        return r;
    }

    Val emitMulMvpVec4(const Val &vec) {
        Val v = toFloatVal(vec);
        if (v.width != 4) { fail("mvp * v requires float4"); return {}; }
        Val out;
        out.width = 4;
        for (int c = 0; c < 4; ++c) out.reg[c] = allocReg();
        char buf[160];
        for (int c = 0; c < 4; ++c) {
            std::snprintf(buf, sizeof(buf), "(W) mul (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f r2.%d<0;1,0>:f",
                          out.reg[c], v.reg[0], c);
            emit(buf);
        }
        for (int c = 0; c < 4; ++c) {
            std::snprintf(buf, sizeof(buf), "(W) mad (8|M0) r%d.0<1>:f r%d.0<8;1>:f r%d.0<8;1>:f r2.%d<0>:f",
                          out.reg[c], out.reg[c], v.reg[1], 4 + c);
            emit(buf);
        }
        for (int c = 0; c < 4; ++c) {
            std::snprintf(buf, sizeof(buf), "(W) mad (8|M0) r%d.0<1>:f r%d.0<8;1>:f r%d.0<8;1>:f r3.%d<0>:f",
                          out.reg[c], out.reg[c], v.reg[2], c);
            emit(buf);
        }
        for (int c = 0; c < 4; ++c) {
            std::snprintf(buf, sizeof(buf), "(W) mad (8|M0) r%d.0<1>:f r%d.0<8;1>:f r%d.0<8;1>:f r3.%d<0>:f",
                          out.reg[c], out.reg[c], v.reg[3], 4 + c);
            emit(buf);
        }
        return out;
    }

    Val emitBuiltinCall(const std::string &fn, const std::vector<Val> &args) {
        // Vector constructors: float2/float3/float4/uint2/etc.
        int cw = typeWidth(fn);
        if (cw >= 1 && cw <= 4) {
            bool wantU = typeIsUint(fn);
            Val res; res.width = cw; res.isUint = wantU;
            int outIdx = 0;
            if (args.size() == 1 && args[0].width == 1) {
                Val a = wantU ? toUintVal(args[0]) : toFloatVal(args[0]);
                for (int c = 0; c < cw; ++c) res.reg[c] = a.reg[0];
                return res;
            }
            for (const auto &raw : args) {
                Val a = wantU ? toUintVal(raw) : toFloatVal(raw);
                for (int c = 0; c < a.width && outIdx < cw; ++c) res.reg[outIdx++] = a.reg[c];
            }
            if (outIdx != cw) { fail("Constructor '" + fn + "' component count mismatch"); return {}; }
            return res;
        }

        auto broadcastMatch = [&](Val &a, Val &b) -> bool {
            a = toFloatVal(a); b = toFloatVal(b);
            int w = std::max(a.width, b.width);
            if (a.width == 1 && w > 1) { for (int i = 1; i < w; ++i) a.reg[i] = a.reg[0]; a.width = w; }
            if (b.width == 1 && w > 1) { for (int i = 1; i < w; ++i) b.reg[i] = b.reg[0]; b.width = w; }
            if (a.width != b.width) { fail("Vector width mismatch in " + fn); return false; }
            return true;
        };

        auto unaryPerLane = [&](const char *op, const Val &in) -> Val {
            Val a = toFloatVal(in), r; r.width = a.width;
            for (int i = 0; i < a.width; ++i) r.reg[i] = emitUnaryOp(op, a.reg[i]);
            return r;
        };

        if (fn == "abs" && args.size() == 1) {
            Val a = toFloatVal(args[0]), r; r.width = a.width;
            for (int i = 0; i < a.width; ++i) r.reg[i] = emitMovF(a.reg[i], "(abs)");
            return r;
        }
        if (fn == "saturate" && args.size() == 1) {
            Val a = toFloatVal(args[0]), r; r.width = a.width;
            for (int i = 0; i < a.width; ++i) r.reg[i] = emitSatF(a.reg[i]);
            return r;
        }
        if (fn == "floor" && args.size() == 1) return unaryPerLane("rndd", args[0]);
        if (fn == "ceil" && args.size() == 1)  return unaryPerLane("rndu", args[0]);
        if (fn == "fract" && args.size() == 1) {
            Val a = toFloatVal(args[0]), fl = unaryPerLane("rndd", a), r; r.width = a.width;
            for (int i = 0; i < a.width; ++i) r.reg[i] = emitBinF("add", a.reg[i], fl.reg[i], true);
            return r;
        }
        if (fn == "sqrt" && args.size() == 1)  return unaryPerLane("math.sqt", args[0]);
        if (fn == "rsqrt" && args.size() == 1) return unaryPerLane("math.inv", unaryPerLane("math.sqt", args[0]));
        if (fn == "sin" && args.size() == 1)   return unaryPerLane("math.sin", args[0]);
        if (fn == "cos" && args.size() == 1)   return unaryPerLane("math.cos", args[0]);
        if (fn == "exp2" && args.size() == 1)  return unaryPerLane("math.exp", args[0]);
        if (fn == "log2" && args.size() == 1)  return unaryPerLane("math.log", args[0]);
        if (fn == "exp" && args.size() == 1) {
            Val a = toFloatVal(args[0]), r; r.width = a.width;
            int log2e = emitConstF(1.4426950408889634f);
            for (int i = 0; i < a.width; ++i) r.reg[i] = emitUnaryOp("math.exp", emitBinF("mul", a.reg[i], log2e));
            return r;
        }
        if (fn == "min" && args.size() == 2) {
            Val a = args[0], b = args[1]; if (!broadcastMatch(a, b)) return {};
            Val r; r.width = a.width;
            for (int i = 0; i < a.width; ++i) r.reg[i] = emitCmpSelF("lt", a.reg[i], b.reg[i], a.reg[i], b.reg[i]);
            return r;
        }
        if (fn == "max" && args.size() == 2) {
            Val a = args[0], b = args[1]; if (!broadcastMatch(a, b)) return {};
            Val r; r.width = a.width;
            for (int i = 0; i < a.width; ++i) r.reg[i] = emitCmpSelF("gt", a.reg[i], b.reg[i], a.reg[i], b.reg[i]);
            return r;
        }
        if (fn == "clamp" && args.size() == 3) {
            Val x = args[0], lo = args[1], hi = args[2];
            if (!broadcastMatch(x, lo)) return {};
            Val x2 = x; if (!broadcastMatch(x2, hi)) return {};
            Val r; r.width = x.width;
            for (int i = 0; i < x.width; ++i) {
                int m = emitCmpSelF("gt", x.reg[i], lo.reg[i], x.reg[i], lo.reg[i]);
                r.reg[i] = emitCmpSelF("lt", m, hi.reg[i], m, hi.reg[i]);
            }
            return r;
        }
        if (fn == "pow" && args.size() == 2) {
            Val a = args[0], b = args[1]; if (!broadcastMatch(a, b)) return {};
            Val r; r.width = a.width;
            int eps = emitConstF(1e-6f);
            for (int i = 0; i < a.width; ++i) {
                int safeA = emitCmpSelF("gt", a.reg[i], eps, a.reg[i], eps);
                int lg = emitUnaryOp("math.log", safeA);
                int pr = emitBinF("mul", lg, b.reg[i]);
                r.reg[i] = emitUnaryOp("math.exp", pr);
            }
            return r;
        }
        if (fn == "mix" && args.size() == 3) {
            Val a = args[0], b = args[1], t = args[2];
            if (!broadcastMatch(a, b)) return {};
            Val a2 = a; if (!broadcastMatch(a2, t)) return {};
            Val r; r.width = a.width;
            for (int i = 0; i < a.width; ++i) {
                int diff = emitBinF("add", b.reg[i], a.reg[i], true);
                int prod = emitBinF("mul", diff, t.reg[i]);
                r.reg[i] = emitBinF("add", a.reg[i], prod);
            }
            return r;
        }
        if (fn == "step" && args.size() == 2) {
            Val e = args[0], x = args[1]; if (!broadcastMatch(e, x)) return {};
            Val r; r.width = x.width;
            int z = emitConstF(0.0f), o = emitConstF(1.0f);
            for (int i = 0; i < x.width; ++i) r.reg[i] = emitCmpSelF("lt", x.reg[i], e.reg[i], z, o);
            return r;
        }
        if (fn == "smoothstep" && args.size() == 3) {
            Val e0 = args[0], e1 = args[1], x = args[2];
            if (!broadcastMatch(e0, x)) return {};
            Val x2 = x; if (!broadcastMatch(e1, x2)) return {};
            Val r; r.width = x.width;
            int c3 = emitConstF(3.0f), c2 = emitConstF(2.0f);
            for (int i = 0; i < x.width; ++i) {
                int num = emitBinF("add", x.reg[i], e0.reg[i], true);
                int den = emitBinF("add", e1.reg[i], e0.reg[i], true);
                int t = emitSatF(emitDivF(num, den));
                int t2 = emitBinF("mul", t, t);
                int twoT = emitBinF("mul", c2, t);
                int threeM2t = emitBinF("add", c3, twoT, true);
                r.reg[i] = emitBinF("mul", t2, threeM2t);
            }
            return r;
        }
        if (fn == "dot" && args.size() == 2) {
            Val a = toFloatVal(args[0]), b = toFloatVal(args[1]);
            if (a.width != b.width) { fail("dot() vector width mismatch"); return {}; }
            int acc = emitBinF("mul", a.reg[0], b.reg[0]);
            for (int i = 1; i < a.width; ++i) {
                int p = emitBinF("mul", a.reg[i], b.reg[i]);
                acc = emitBinF("add", acc, p);
            }
            Val r; r.width = 1; r.reg[0] = acc; return r;
        }
        if (fn == "length" && args.size() == 1) {
            Val d = emitBuiltinCall("dot", {args[0], args[0]});
            Val r; r.width = 1; r.reg[0] = emitUnaryOp("math.sqt", d.reg[0]); return r;
        }
        if (fn == "distance" && args.size() == 2) {
            Val a = args[0], b = args[1]; if (!broadcastMatch(a, b)) return {};
            Val diff; diff.width = a.width;
            for (int i = 0; i < a.width; ++i) diff.reg[i] = emitBinF("add", a.reg[i], b.reg[i], true);
            return emitBuiltinCall("length", {diff});
        }
        if (fn == "normalize" && args.size() == 1) {
            Val a = toFloatVal(args[0]);
            Val d = emitBuiltinCall("dot", {a, a});
            int eps = emitConstF(1e-8f);
            int safeD = emitCmpSelF("gt", d.reg[0], eps, d.reg[0], eps);
            int invLen = emitUnaryOp("math.inv", emitUnaryOp("math.sqt", safeD));
            Val r; r.width = a.width;
            for (int i = 0; i < a.width; ++i) r.reg[i] = emitBinF("mul", a.reg[i], invLen);
            return r;
        }
        if (fn == "reflect" && args.size() == 2) {
            Val I = toFloatVal(args[0]), N = toFloatVal(args[1]);
            if (I.width != N.width) { fail("reflect() width mismatch"); return {}; }
            Val d = emitBuiltinCall("dot", {N, I});
            int two = emitConstF(2.0f);
            int k = emitBinF("mul", two, d.reg[0]);
            Val r; r.width = I.width;
            for (int i = 0; i < I.width; ++i)
                r.reg[i] = emitBinF("add", I.reg[i], emitBinF("mul", k, N.reg[i]), true);
            return r;
        }
        if (fn == "cross" && args.size() == 2) {
            Val a = toFloatVal(args[0]), b = toFloatVal(args[1]);
            if (a.width != 3 || b.width != 3) { fail("cross() requires float3"); return {}; }
            Val r; r.width = 3;
            r.reg[0] = emitBinF("add", emitBinF("mul", a.reg[1], b.reg[2]), emitBinF("mul", a.reg[2], b.reg[1]), true);
            r.reg[1] = emitBinF("add", emitBinF("mul", a.reg[2], b.reg[0]), emitBinF("mul", a.reg[0], b.reg[2]), true);
            r.reg[2] = emitBinF("add", emitBinF("mul", a.reg[0], b.reg[1]), emitBinF("mul", a.reg[1], b.reg[0]), true);
            return r;
        }
        if (fn == "fmod" && args.size() == 2) {
            Val a = args[0], b = args[1]; if (!broadcastMatch(a, b)) return {};
            Val r; r.width = a.width;
            for (int i = 0; i < a.width; ++i) {
                int q = emitUnaryOp("rndd", emitDivF(a.reg[i], b.reg[i]));
                r.reg[i] = emitBinF("add", a.reg[i], emitBinF("mul", q, b.reg[i]), true);
            }
            return r;
        }
        fail("Unsupported builtin function '" + fn + "'");
        return {};
    }

    // Read a stage_in or uniform struct field
    Val resolveMember(const std::string &baseName, const std::string &field) {
        auto pit = params.find(baseName);
        if (pit != params.end()) {
            const ParamBinding &pb = pit->second;
            if (pb.kind == ParamBinding::Kind::StageIn) {
                if (stage == IGGT_SHADER_STAGE_VERTEX) {
                    // Use symbolic sentinel regs; patched once usesPushConstants is finalized!
                    // Actually: we place VS input aliases at r1000..r1007 and remap in finalize!
                    if (field == "position" || field == "pos") {
                        Val v; v.width = 4;
                        for (int c = 0; c < 4; ++c) v.reg[c] = 1000 + c;
                        return v;
                    }
                    // Any other attribute field -> attr0 (color / uv / normal / etc.)
                    Val v; v.width = 4;
                    for (int c = 0; c < 4; ++c) v.reg[c] = 1004 + c;
                    return v;
                } else if (stage == IGGT_SHADER_STAGE_FRAGMENT) {
                    // Interpolated attr0 always lands in r16..r19!
                    Val v; v.width = 4;
                    for (int c = 0; c < 4; ++c) v.reg[c] = 16 + c;
                    return v;
                }
            }
            if (pb.kind == ParamBinding::Kind::UniformStruct) {
                auto sit = structs.find(pb.typeName);
                if (sit != structs.end()) {
                    for (const auto &sf : sit->second.fields) {
                        if (sf.name == field) {
                            if (sf.vecWidth == 16) {
                                Val v; v.width = 16; v.isMvp = true; return v;
                            }
                            Val slot = loadUniformSlot(sf.float4Slot, typeIsUint(sf.typeName));
                            slot.width = sf.vecWidth;
                            return slot;
                        }
                    }
                }
                if (field == "mvp") { Val v; v.width = 16; v.isMvp = true; return v; }
                if (field == "p0") return loadUniformSlot(0);
                if (field == "p1") return loadUniformSlot(1);
                if (field == "p2") return loadUniformSlot(2);
                if (field == "p3") return loadUniformSlot(3);
            }
        }
        if (VarInfo *vi = lookupVar(baseName)) {
            if (vi->isStruct) {
                auto fit = vi->fields.find(field);
                if (fit != vi->fields.end()) return fit->second;
            }
            return applySwizzle(vi->val, field);
        }
        fail("Unknown identifier '" + baseName + "." + field + "'");
        return {};
    }

    // Emit SIMD8 texture sample (send.smpl BTI 1 / Sampler 0)
    Val emitTexSample(const Val &uvVal) {
        if (stage != IGGT_SHADER_STAGE_FRAGMENT) { fail(".sample() only supported in fragment shaders"); return {}; }
        Val uv = toFloatVal(uvVal);
        if (uv.width < 2) { fail(".sample() requires float2 UV"); return {}; }
        usesTexture = true;
        char buf[128];
        std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r120.0<1>:f r%d.0<8;8,1>:f", uv.reg[0]); emit(buf);
        std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r121.0<1>:f r%d.0<8;8,1>:f", uv.reg[1]); emit(buf);
        emit("send.smpl (8|M0) r124 r120 null 0x0 0x04438001");
        Val r; r.width = 4;
        for (int c = 0; c < 4; ++c) {
            r.reg[c] = allocReg();
            std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f", r.reg[c], 124 + c);
            emit(buf);
        }
        return r;
    }

    // Emit SIMD8 compute buffer load (BTI 0)
    Val emitComputeLoad(const Val &idxVal, bool isUint) {
        Val idx = toUintVal(idxVal);
        char buf[160];
        std::snprintf(buf, sizeof(buf), "(W) shl (8|M0) r120.0<1>:ud r%d.0<8;8,1>:ud 2:uw", idx.reg[0]);
        emit(buf);
        int dst = allocReg();
        std::snprintf(buf, sizeof(buf), "%ssend.dc1 (8|M0) r%d r120 null 0x0 0x02106E00",
                      hasActivePred ? (activePred + " ").c_str() : "", dst);
        emit(buf);
        Val r; r.width = 1; r.isUint = isUint; r.reg[0] = dst;
        return r;
    }

    void emitComputeStore(const Val &idxVal, const Val &val) {
        Val idx = toUintVal(idxVal);
        char buf[160];
        std::snprintf(buf, sizeof(buf), "(W) shl (8|M0) r120.0<1>:ud r%d.0<8;8,1>:ud 2:uw", idx.reg[0]);
        emit(buf);
        std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r121.0<1>:ud r%d.0<8;8,1>:ud", val.reg[0]);
        emit(buf);
        std::snprintf(buf, sizeof(buf), "%ssend.dc1 (8|M0) null r120 r121 0x40 0x02026E01",
                      hasActivePred ? (activePred + " ").c_str() : "");
        emit(buf);
    }

    // ===== Expression Parser =====
    Val parseExpr() { return parseTernary(); }

    Val parseTernary() {
        Val c = parseCompare();
        if (!err.empty()) return {};
        if (match(TokKind::Question)) {
            Val t = parseExpr();
            if (!match(TokKind::Colon)) { fail("Expected ':' in ternary"); return {}; }
            Val f = parseTernary();
            t = toFloatVal(t); f = toFloatVal(f);
            int w = std::max(t.width, f.width);
            if (t.width == 1 && w > 1) { for (int i = 1; i < w; ++i) t.reg[i] = t.reg[0]; t.width = w; }
            if (f.width == 1 && w > 1) { for (int i = 1; i < w; ++i) f.reg[i] = f.reg[0]; f.width = w; }
            int zero = emitConstF(0.0f);
            Val res; res.width = w;
            for (int i = 0; i < w; ++i)
                res.reg[i] = emitCmpSelF("ne", c.reg[0], zero, t.reg[i], f.reg[i], c.isUint);
            return res;
        }
        return c;
    }

    Val parseCompare() {
        Val lhs = parseAdd();
        while (err.empty() && (peek().kind == TokKind::Lt || peek().kind == TokKind::LtEq ||
                               peek().kind == TokKind::Gt || peek().kind == TokKind::GtEq ||
                               peek().kind == TokKind::EqEq || peek().kind == TokKind::BangEq)) {
            TokKind op = advance().kind;
            Val rhs = parseAdd();
            const char *cc = (op == TokKind::Lt) ? "lt" : (op == TokKind::LtEq) ? "le" :
                             (op == TokKind::Gt) ? "gt" : (op == TokKind::GtEq) ? "ge" :
                             (op == TokKind::EqEq) ? "eq" : "ne";
            bool uCmp = lhs.isUint && rhs.isUint;
            if (!uCmp) { lhs = toFloatVal(lhs); rhs = toFloatVal(rhs); }
            int o = emitConstF(1.0f), z = emitConstF(0.0f);
            Val res; res.width = 1; res.isUint = false;
            res.reg[0] = emitCmpSelF(cc, lhs.reg[0], rhs.reg[0], o, z, uCmp);
            lhs = res;
        }
        return lhs;
    }

    Val parseAdd() {
        Val lhs = parseMul();
        while (err.empty() && (peek().kind == TokKind::Plus || peek().kind == TokKind::Minus)) {
            bool isSub = (advance().kind == TokKind::Minus);
            Val rhs = parseMul();
            if (lhs.isUint && rhs.isUint && lhs.width == 1 && rhs.width == 1) {
                Val r; r.width = 1; r.isUint = true;
                r.reg[0] = emitBinU("add", lhs.reg[0], rhs.reg[0], isSub);
                lhs = r;
                continue;
            }
            lhs = toFloatVal(lhs); rhs = toFloatVal(rhs);
            int w = std::max(lhs.width, rhs.width);
            if (lhs.width == 1 && w > 1) { for (int i = 1; i < w; ++i) lhs.reg[i] = lhs.reg[0]; lhs.width = w; }
            if (rhs.width == 1 && w > 1) { for (int i = 1; i < w; ++i) rhs.reg[i] = rhs.reg[0]; rhs.width = w; }
            if (lhs.width != rhs.width) { fail("Add/sub vector width mismatch"); return {}; }
            Val r; r.width = w;
            for (int i = 0; i < w; ++i) r.reg[i] = emitBinF("add", lhs.reg[i], rhs.reg[i], isSub);
            lhs = r;
        }
        return lhs;
    }

    Val parseMul() {
        Val lhs = parseUnary();
        while (err.empty() && (peek().kind == TokKind::Star || peek().kind == TokKind::Slash)) {
            bool isDiv = (advance().kind == TokKind::Slash);
            Val rhs = parseUnary();
            if (!isDiv && lhs.isMvp) {
                lhs = emitMulMvpVec4(rhs);
                continue;
            }
            if (!isDiv && lhs.isUint && rhs.isUint && lhs.width == 1 && rhs.width == 1) {
                Val r; r.width = 1; r.isUint = true;
                r.reg[0] = emitBinU("mul", lhs.reg[0], rhs.reg[0]);
                lhs = r;
                continue;
            }
            lhs = toFloatVal(lhs); rhs = toFloatVal(rhs);
            int w = std::max(lhs.width, rhs.width);
            if (lhs.width == 1 && w > 1) { for (int i = 1; i < w; ++i) lhs.reg[i] = lhs.reg[0]; lhs.width = w; }
            if (rhs.width == 1 && w > 1) { for (int i = 1; i < w; ++i) rhs.reg[i] = rhs.reg[0]; rhs.width = w; }
            if (lhs.width != rhs.width) { fail("Mul/div vector width mismatch"); return {}; }
            Val r; r.width = w;
            for (int i = 0; i < w; ++i)
                r.reg[i] = isDiv ? emitDivF(lhs.reg[i], rhs.reg[i]) : emitBinF("mul", lhs.reg[i], rhs.reg[i]);
            lhs = r;
        }
        return lhs;
    }

    Val parseUnary() {
        if (match(TokKind::Minus)) {
            Val v = toFloatVal(parseUnary());
            Val r; r.width = v.width;
            for (int i = 0; i < v.width; ++i) r.reg[i] = emitMovF(v.reg[i], "-");
            return r;
        }
        if (match(TokKind::Plus)) return parseUnary();
        return parsePostfix();
    }

    Val parsePostfix() {
        Val v;
        bool isBaseIdent = false;
        std::string baseName;

        if (peek().kind == TokKind::FloatLit) {
            float fv = static_cast<float>(advance().numVal);
            v.width = 1; v.reg[0] = emitConstF(fv);
        } else if (peek().kind == TokKind::IntLit) {
            int iv = advance().intVal;
            v.width = 1; v.isUint = true; v.reg[0] = emitConstU(static_cast<uint32_t>(iv));
        } else if (match(TokKind::LParen)) {
            v = parseExpr();
            if (!match(TokKind::RParen)) { fail("Expected ')'"); return {}; }
        } else if (peek().kind == TokKind::Ident) {
            std::string id = advance().text;
            if (match(TokKind::LParen)) {
                // Function call or vector constructor
                std::vector<Val> args;
                if (peek().kind != TokKind::RParen) {
                    do { args.push_back(parseExpr()); } while (err.empty() && match(TokKind::Comma));
                }
                if (!match(TokKind::RParen)) { fail("Expected ')' after call to " + id); return {}; }
                v = emitBuiltinCall(id, args);
            } else {
                isBaseIdent = true;
                baseName = id;
                // Check if it's a parameter or variable
                auto pit = params.find(id);
                if (pit != params.end()) {
                    if (pit->second.kind == ParamBinding::Kind::ThreadGid) {
                        v.width = 1; v.isUint = true; v.reg[0] = 16; // r16:ud = gid!
                        isBaseIdent = false;
                    } else if (pit->second.kind == ParamBinding::Kind::Buffer && match(TokKind::LBracket)) {
                        Val idx = parseExpr();
                        if (!match(TokKind::RBracket)) { fail("Expected ']'"); return {}; }
                        v = emitComputeLoad(idx, typeIsUint(pit->second.typeName));
                        isBaseIdent = false;
                    } else if (pit->second.kind == ParamBinding::Kind::UniformStruct && match(TokKind::LBracket)) {
                        if (peek().kind != TokKind::IntLit) { fail("Uniform array index must be integer literal 0..3"); return {}; }
                        int slot = advance().intVal;
                        if (!match(TokKind::RBracket)) { fail("Expected ']'"); return {}; }
                        v = loadUniformSlot(slot, typeIsUint(pit->second.typeName));
                        isBaseIdent = false;
                    }
                } else if (VarInfo *vi = lookupVar(id)) {
                    if (!vi->isStruct) { v = vi->val; isBaseIdent = false; }
                }
            }
        } else {
            fail("Unexpected token '" + peek().text + "' in expression");
            return {};
        }

        // Postfix member / swizzle / method calls (.x, .rgb, .sample(s, uv), .mvp)
        while (err.empty() && match(TokKind::Dot)) {
            if (peek().kind != TokKind::Ident) { fail("Expected member name after '.'"); return {}; }
            std::string mem = advance().text;
            if (mem == "sample" && match(TokKind::LParen)) {
                // tex.sample(samplerName, uvExpr)
                if (peek().kind == TokKind::Ident) advance(); // skip sampler ident
                if (!match(TokKind::Comma)) { fail("Expected ',' in .sample(samp, uv)"); return {}; }
                Val uv = parseExpr();
                if (!match(TokKind::RParen)) { fail("Expected ')' after .sample()"); return {}; }
                v = emitTexSample(uv);
                isBaseIdent = false;
                continue;
            }
            if (isBaseIdent) {
                v = resolveMember(baseName, mem);
                isBaseIdent = false;
            } else {
                v = applySwizzle(v, mem);
            }
        }

        if (isBaseIdent && err.empty()) {
            fail("Bare struct or unknown identifier '" + baseName + "'");
        }
        return v;
    }

    // ===== Statement Parser =====
    bool parseBlock() {
        if (!match(TokKind::LBrace)) return fail("Expected '{'");
        scopes.emplace_back();
        while (err.empty() && peek().kind != TokKind::RBrace && peek().kind != TokKind::Eof) {
            parseStmt();
            flushTemps();
        }
        // Release local variable registers from this scope
        for (auto &kv : scopes.back()) {
            if (!kv.second.isStruct) freeVal(kv.second.val);
            else for (auto &fkv : kv.second.fields) freeVal(fkv.second);
        }
        scopes.pop_back();
        return err.empty() && (match(TokKind::RBrace) || fail("Expected '}'"));
    }

    bool parseStmt() {
        if (peek().kind == TokKind::LBrace) return parseBlock();
        if (match(TokKind::Semi)) return true;

        // return expr;
        if (matchIdent("return")) {
            if (peek().kind == TokKind::Semi) { advance(); return true; }
            if (stage == IGGT_SHADER_STAGE_VERTEX && peek().kind == TokKind::Ident) {
                VarInfo *vi = lookupVar(peek().text);
                if (vi && vi->isStruct) {
                    advance();
                    match(TokKind::Semi);
                    for (auto &kv : vi->fields) {
                        if (kv.first == "position" || kv.first == "pos") retPos = kv.second;
                        else retAttr = kv.second;
                    }
                    // Copy return values into dedicated pinned regs (r117..r120 & r122..r125)
                    emitVertexReturn(retPos, retAttr);
                    hasReturn = true;
                    return true;
                }
            }
            Val rv = toFloatVal(parseExpr());
            match(TokKind::Semi);
            if (stage == IGGT_SHADER_STAGE_FRAGMENT) {
                if (rv.width != 4) return fail("Fragment return value must be float4");
                emitFragmentReturn(rv);
                hasReturn = true;
            }
            return err.empty();
        }

        // if (cond) { ... }  (Compute bounds guard `if (gid < count)` OR `if (gid >= count) return;`)
        if (matchIdent("if")) {
            if (!match(TokKind::LParen)) return fail("Expected '(' after if");
            // Check simple compute guard: `if (gid >= limit) return;` or `if (gid < limit) { ... }`
            if (stage == IGGT_SHADER_STAGE_COMPUTE) {
                Val lhs = parseAdd();
                TokKind op = peek().kind;
                if (op == TokKind::Lt || op == TokKind::LtEq || op == TokKind::Gt || op == TokKind::GtEq) {
                    advance();
                    Val rhs = parseAdd();
                    if (!match(TokKind::RParen)) return fail("Expected ')' after if condition");
                    bool uCmp = lhs.isUint && rhs.isUint;
                    if (!uCmp) { lhs = toFloatVal(lhs); rhs = toFloatVal(rhs); }
                    const char *ty = uCmp ? "ud" : "f";
                    // Pattern A: `if (gid >= N) return;` -> invert condition into activePred (f0.1) for rest of kernel!
                    if (peek().kind == TokKind::Ident && peek().text == "return") {
                        advance(); match(TokKind::Semi);
                        const char *inv = (op == TokKind::GtEq) ? "lt" : (op == TokKind::Gt) ? "le" :
                                          (op == TokKind::LtEq) ? "gt" : "ge";
                        char buf[160];
                        std::snprintf(buf, sizeof(buf), "(W) cmp (8|M0) (%s)f0.1 null<1>:%s r%d.0<8;8,1>:%s r%d.0<8;8,1>:%s",
                                      inv, ty, lhs.reg[0], ty, rhs.reg[0], ty);
                        emit(buf);
                        hasActivePred = true;
                        activePred = "(f0.1)";
                        return true;
                    }
                    // Pattern B: `if (gid < N) { ... }` -> set activePred (f0.1) for this block!
                    const char *cc = (op == TokKind::Lt) ? "lt" : (op == TokKind::LtEq) ? "le" :
                                     (op == TokKind::Gt) ? "gt" : "ge";
                    char buf[160];
                    std::snprintf(buf, sizeof(buf), "(W) cmp (8|M0) (%s)f0.1 null<1>:%s r%d.0<8;8,1>:%s r%d.0<8;8,1>:%s",
                                  cc, ty, lhs.reg[0], ty, rhs.reg[0], ty);
                    emit(buf);
                    bool prevPred = hasActivePred;
                    std::string prevStr = activePred;
                    hasActivePred = true; activePred = "(f0.1)";
                    parseStmt();
                    hasActivePred = prevPred; activePred = prevStr;
                    return err.empty();
                }
            }
            return fail("In 3D shaders use ternary `cond ? a : b` or `step`/`mix` instead of divergent `if`");
        }

        // Bounded compile-time unrolled `for (int i = A; i < B; ++i) { ... }` (up to 32 iterations!)
        if (matchIdent("for")) {
            if (!match(TokKind::LParen)) return fail("Expected '(' after for");
            if (peek().kind == TokKind::Ident && (peek().text == "int" || peek().text == "uint")) advance();
            if (peek().kind != TokKind::Ident) return fail("Expected loop variable");
            std::string lv = advance().text;
            if (!match(TokKind::Assign) || peek().kind != TokKind::IntLit) return fail("Expected integer loop init");
            int startVal = advance().intVal;
            if (!match(TokKind::Semi)) return fail("Expected ';' in for");
            if (peek().kind != TokKind::Ident || peek().text != lv) return fail("Expected loop var in condition");
            advance();
            bool inclusive = match(TokKind::LtEq);
            if (!inclusive && !match(TokKind::Lt)) return fail("Expected '<' or '<=' in for");
            if (peek().kind != TokKind::IntLit) return fail("Expected constant loop bound");
            int endVal = advance().intVal + (inclusive ? 1 : 0);
            if (!match(TokKind::Semi)) return fail("Expected ';' after loop bound");
            // Skip increment expression up to ')'
            while (peek().kind != TokKind::RParen && peek().kind != TokKind::Eof) advance();
            if (!match(TokKind::RParen)) return fail("Expected ')' after for header");
            if (endVal - startVal > 32 || endVal < startVal)
                return fail("for loop iteration count must be in 0..32");
            size_t bodyStart = pos;
            size_t bodyEnd = bodyStart;
            for (int iter = startVal; iter < endVal && err.empty(); ++iter) {
                pos = bodyStart;
                scopes.emplace_back();
                VarInfo lvi;
                lvi.name = lv;
                lvi.val.width = 1;
                lvi.val.isUint = false; // expose as float loop counter for seamless float math!
                lvi.val.reg[0] = allocReg(false);
                char buf[128];
                std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:ud 0x%08X:ud",
                              lvi.val.reg[0], floatBits(static_cast<float>(iter)));
                emit(buf);
                scopes.back()[lv] = lvi;
                parseStmt();
                bodyEnd = pos;
                freeVal(lvi.val);
                scopes.pop_back();
                flushTemps();
            }
            if (endVal == startVal) {
                // Skip body without emitting
                int depth = 0;
                if (peek().kind == TokKind::LBrace) {
                    do {
                        if (peek().kind == TokKind::LBrace) ++depth;
                        else if (peek().kind == TokKind::RBrace) --depth;
                        advance();
                    } while (depth > 0 && peek().kind != TokKind::Eof);
                } else {
                    while (peek().kind != TokKind::Semi && peek().kind != TokKind::Eof) advance();
                    match(TokKind::Semi);
                }
                bodyEnd = pos;
            }
            pos = bodyEnd;
            return err.empty();
        }

        // Variable declaration: [const] <type> <name> [= expr];
        bool isConst = matchIdent("const");
        if (peek().kind == TokKind::Ident && (typeWidth(peek().text) > 0 || structs.count(peek().text))) {
            std::string ty = advance().text;
            if (peek().kind != TokKind::Ident) return fail("Expected variable name after type " + ty);
            std::string vname = advance().text;
            if (structs.count(ty)) {
                VarInfo vi; vi.name = vname; vi.isStruct = true; vi.structType = ty;
                for (const auto &sf : structs.at(ty).fields) {
                    Val fv; fv.width = sf.vecWidth;
                    for (int c = 0; c < fv.width && c < 4; ++c) {
                        fv.reg[c] = allocReg(false);
                        char buf[96];
                        std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:ud 0:ud", fv.reg[c]);
                        emit(buf);
                    }
                    vi.fields[sf.name] = fv;
                }
                scopes.back()[vname] = vi;
                return match(TokKind::Semi) || fail("Expected ';' after struct decl");
            }
            int w = typeWidth(ty);
            bool wantU = typeIsUint(ty);
            Val initVal;
            if (match(TokKind::Assign)) {
                initVal = parseExpr();
                if (!err.empty()) return false;
                initVal = wantU ? toUintVal(initVal) : toFloatVal(initVal);
                if (initVal.width == 1 && w > 1) {
                    for (int i = 1; i < w; ++i) initVal.reg[i] = initVal.reg[0];
                    initVal.width = w;
                }
                if (initVal.width != w) return fail("Initializer width mismatch for '" + vname + "'");
            }
            VarInfo vi; vi.name = vname; vi.val.width = w; vi.val.isUint = wantU;
            for (int c = 0; c < w; ++c) {
                vi.val.reg[c] = allocReg(false);
                char buf[128];
                if (initVal.width == w) {
                    std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:%s r%d.0<8;8,1>:%s",
                                  vi.val.reg[c], wantU ? "ud" : "f", initVal.reg[c], wantU ? "ud" : "f");
                } else {
                    std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:ud 0:ud", vi.val.reg[c]);
                }
                emit(buf);
            }
            scopes.back()[vname] = vi;
            return match(TokKind::Semi) || fail("Expected ';' after declaration of " + vname);
        }
        (void)isConst;

        // Assignment statement:
        //   outBuf[idx] = expr;
        //   var[.swizzle] =/+=/-=/*=/ /= expr;
        //   structVar.field = expr;
        if (peek().kind == TokKind::Ident) {
            std::string lhsName = advance().text;
            // Compute buffer write: out[idx] = expr;
            auto pit = params.find(lhsName);
            if (pit != params.end() && pit->second.kind == ParamBinding::Kind::Buffer && match(TokKind::LBracket)) {
                Val idx = parseExpr();
                if (!match(TokKind::RBracket) || !match(TokKind::Assign))
                    return fail("Expected ']=' in buffer store");
                Val rhs = parseExpr();
                if (!err.empty()) return false;
                rhs = typeIsUint(pit->second.typeName) ? toUintVal(rhs) : toFloatVal(rhs);
                emitComputeStore(idx, rhs);
                return match(TokKind::Semi) || fail("Expected ';' after buffer store");
            }

            VarInfo *vi = lookupVar(lhsName);
            if (!vi) return fail("Unknown lvalue '" + lhsName + "'");
            std::string member;
            if (match(TokKind::Dot)) {
                if (peek().kind != TokKind::Ident) return fail("Expected member after '.'");
                member = advance().text;
            }
            TokKind aop = advance().kind;
            if (aop != TokKind::Assign && aop != TokKind::PlusEq && aop != TokKind::MinusEq &&
                aop != TokKind::StarEq && aop != TokKind::SlashEq)
                return fail("Expected assignment operator");
            Val rhs = parseExpr();
            if (!err.empty()) return false;

            Val *target = nullptr;
            std::vector<int> lanes;
            if (vi->isStruct) {
                auto fit = vi->fields.find(member);
                if (fit == vi->fields.end()) return fail("Unknown struct field '" + member + "'");
                target = &fit->second;
                for (int c = 0; c < target->width; ++c) lanes.push_back(c);
            } else {
                target = &vi->val;
                if (member.empty()) {
                    for (int c = 0; c < target->width; ++c) lanes.push_back(c);
                } else {
                    for (char ch : member) {
                        int idx = (ch == 'x' || ch == 'r') ? 0 : (ch == 'y' || ch == 'g') ? 1 :
                                  (ch == 'z' || ch == 'b') ? 2 : (ch == 'w' || ch == 'a') ? 3 : -1;
                        if (idx < 0 || idx >= target->width) return fail("Invalid write swizzle");
                        lanes.push_back(idx);
                    }
                }
            }
            rhs = target->isUint ? toUintVal(rhs) : toFloatVal(rhs);
            if (rhs.width == 1 && lanes.size() > 1) {
                for (size_t i = 1; i < lanes.size(); ++i) rhs.reg[i] = rhs.reg[0];
                rhs.width = static_cast<int>(lanes.size());
            }
            if (rhs.width != static_cast<int>(lanes.size())) return fail("Assignment width mismatch");
            for (size_t i = 0; i < lanes.size(); ++i) {
                int dstReg = target->reg[lanes[i]];
                int srcReg = rhs.reg[i];
                if (aop == TokKind::PlusEq) srcReg = emitBinF("add", dstReg, srcReg, false);
                else if (aop == TokKind::MinusEq) srcReg = emitBinF("add", dstReg, srcReg, true);
                else if (aop == TokKind::StarEq) srcReg = emitBinF("mul", dstReg, srcReg);
                else if (aop == TokKind::SlashEq) srcReg = emitDivF(dstReg, srcReg);
                char buf[128];
                std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:%s r%d.0<8;8,1>:%s",
                              dstReg, target->isUint ? "ud" : "f", srcReg, target->isUint ? "ud" : "f");
                emit(buf);
            }
            return match(TokKind::Semi) || fail("Expected ';' after assignment");
        }

        return fail("Unexpected token '" + peek().text + "'");
    }

    void emitVertexReturn(const Val &posVal, const Val &attrVal) {
        char buf[128];
        emit("(W) mov (8|M0) r112.0<1>:ud r1.0<8;8,1>:ud");
        emit("(W) mov (8|M0) r113.0<1>:ud 0:ud");
        emit("(W) mov (8|M0) r114.0<1>:ud 0:ud");
        emit("(W) mov (8|M0) r115.0<1>:ud 0:ud");
        emit("(W) mov (8|M0) r116.0<1>:ud 0:ud");
        for (int c = 0; c < 4; ++c) {
            int s = (posVal.width > c && posVal.reg[c] >= 0) ? posVal.reg[c] : emitConstF(c == 3 ? 1.0f : 0.0f);
            std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f", 117 + c, s);
            emit(buf);
        }
        emit("send.urb (8|M0) null r112 null 0x0 0x12080007");
        emit("(W) mov (8|M0) r121.0<1>:ud r1.0<8;8,1>:ud");
        for (int c = 0; c < 4; ++c) {
            int s = (attrVal.width > c && attrVal.reg[c] >= 0) ? attrVal.reg[c] : emitConstF(c == 3 ? 1.0f : 0.0f);
            std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f", 122 + c, s);
            emit(buf);
        }
        emit("send.urb (8|M0) null r121 null 0x0 0x0A080027 {EOT}");
    }

    void emitFragmentReturn(const Val &colVal) {
        char buf[128];
        for (int c = 0; c < 4; ++c) {
            std::snprintf(buf, sizeof(buf), "(W) mov (8|M0) r%d.0<1>:f r%d.0<8;8,1>:f", 124 + c, colVal.reg[c]);
            emit(buf);
        }
        emit("sendc.rc (8|M0) null r124 null 0x0 0x08031400 {EOT}");
    }

    std::string buildFullAsm() const {
        std::ostringstream os;
        if (stage == IGGT_SHADER_STAGE_VERTEX) {
            // Patch symbolic VS input regs r1000..r1007 -> r4..r11 (2-GRF push) or r6..r13 (4-GRF push)!
            const int inBase = usesPushConstants ? 6 : 4;
            for (const auto &raw : bodyLines) {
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
        } else if (stage == IGGT_SHADER_STAGE_FRAGMENT) {
            // Interpolate Attr0 (x,y,z,w) into r16..r19 from setup GRFs (r6..r7 if push constants, else r4..r5)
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
            for (const auto &line : bodyLines) os << line << "\n";
        } else {
            // Compute prologue: save r0 -> r127, compute gid = (r0.1 << 3) + {0..7} in r16:ud
            // Unpack :uv into 16-bit :uw first (Gen12 requires :uw source to avoid odd-lane packing!)
            os << "(W) mov (8|M0) r127.0<1>:ud r0.0<8;8,1>:ud\n";
            os << "(W) shl (8|M0) r16.0<1>:ud r0.1<0;1,0>:ud 3:uw\n";
            os << "(W) mov (8|M0) r17.0<1>:uw 0x76543210:uv\n";
            os << "(W) add (8|M0) r16.0<1>:ud r16.0<8;8,1>:ud r17.0<8;8,1>:uw\n";
            for (const auto &line : bodyLines) os << line << "\n";
            os << "(W) send.dc0 (8|M0) r122 r127 null 0x0 0x0219E000\n";
            os << "(W) mov (8|M0) null<1>:ud r122.0<8;8,1>:ud\n";
            os << "(W) send.ts (8|M0) null r127 null 0x0 0x02000010 {EOT}\n";
        }
        return os.str();
    }

    bool compileFunction(IGGTShaderStage st) {
        stage = st;
        regMin = (st == IGGT_SHADER_STAGE_FRAGMENT) ? 24 : 20;
        regMax = 111;
        // Return type
        if (peek().kind != TokKind::Ident) return fail("Expected function return type");
        returnTypeName = advance().text;
        if (peek().kind != TokKind::Ident) return fail("Expected function name");
        funcName = advance().text;
        if (!parseParams()) return false;
        skipAttributes();
        if (!parseBlock()) return false;
        if (stage != IGGT_SHADER_STAGE_COMPUTE && !hasReturn)
            return fail("Shader function missing return statement");
        return err.empty();
    }
};

// Parse top-level `struct Foo { ... };` declarations
void parseStructs(const std::vector<Token> &toks, std::map<std::string, StructDef> &out) {
    size_t i = 0, n = toks.size();
    while (i < n && toks[i].kind != TokKind::Eof) {
        if (toks[i].kind == TokKind::Ident && toks[i].text == "struct" &&
            i + 2 < n && toks[i + 1].kind == TokKind::Ident && toks[i + 2].kind == TokKind::LBrace) {
            StructDef sd;
            sd.name = toks[i + 1].text;
            i += 3;
            int slot = 0;
            while (i < n && toks[i].kind != TokKind::RBrace && toks[i].kind != TokKind::Eof) {
                if (toks[i].kind == TokKind::Ident) {
                    std::string ty = toks[i++].text;
                    if (i < n && toks[i].kind == TokKind::Ident) {
                        std::string fn = toks[i++].text;
                        bool isPos = false;
                        // Check [[position]]
                        if (i + 3 < n && toks[i].kind == TokKind::LBracket && toks[i + 1].kind == TokKind::LBracket) {
                            if (toks[i + 2].text == "position") isPos = true;
                        }
                        int w = (ty == "float4x4") ? 16 : (ty == "float4" || ty == "uint4" || ty == "int4") ? 4 :
                                (ty == "float3" || ty == "uint3" || ty == "int3") ? 3 :
                                (ty == "float2" || ty == "uint2" || ty == "int2") ? 2 : 1;
                        StructField sf;
                        sf.typeName = ty; sf.name = fn; sf.vecWidth = w;
                        sf.isPosition = isPos;
                        if (w == 16) {
                            sf.float4Slot = -1; // mvp lives in r2..r3; extra params start at slot 0 (r4..r5)
                        } else {
                            sf.float4Slot = slot++;
                        }
                        sd.fields.push_back(sf);
                    }
                }
                while (i < n && toks[i].kind != TokKind::Semi && toks[i].kind != TokKind::RBrace) ++i;
                if (i < n && toks[i].kind == TokKind::Semi) ++i;
            }
            if (i < n && toks[i].kind == TokKind::RBrace) ++i;
            out[sd.name] = sd;
        } else {
            ++i;
        }
    }
}

} // namespace

extern "C" {

int IGGTAssembleGen12p1(const char *asmText,
                        uint8_t **outBinary,
                        uint32_t *outBytes,
                        char *errBuf, size_t errBufBytes) {
    if (!asmText || !outBinary || !outBytes) return 0;
    *outBinary = nullptr;
    *outBytes = 0;
    std::vector<uint8_t> bin;
    std::string err;
    if (!assembleGen12p1(asmText, bin, err)) {
        if (errBuf && errBufBytes > 0) std::snprintf(errBuf, errBufBytes, "%s", err.c_str());
        return 0;
    }
    uint8_t *copy = static_cast<uint8_t *>(std::malloc(bin.size()));
    if (!copy) return 0;
    std::memcpy(copy, bin.data(), bin.size());
    *outBinary = copy;
    *outBytes = static_cast<uint32_t>(bin.size());
    return 1;
}

int IGGTCompileMSLLibrary(const char *mslSource,
                          IGGTCompiledFunction **outFunctions,
                          uint32_t *outCount,
                          char *errBuf, size_t errBufBytes) {
    if (!mslSource || !outFunctions || !outCount) return 0;
    *outFunctions = nullptr;
    *outCount = 0;
    if (errBuf && errBufBytes > 0) errBuf[0] = '\0';

    std::vector<Token> toks = lexMSL(mslSource);
    std::map<std::string, StructDef> structs;
    parseStructs(toks, structs);

    std::vector<IGGTCompiledFunction> results;
    size_t i = 0;
    while (i < toks.size() && toks[i].kind != TokKind::Eof) {
        IGGTShaderStage st = static_cast<IGGTShaderStage>(0);
        if (toks[i].kind == TokKind::Ident) {
            if (toks[i].text == "vertex") st = IGGT_SHADER_STAGE_VERTEX;
            else if (toks[i].text == "fragment") st = IGGT_SHADER_STAGE_FRAGMENT;
            else if (toks[i].text == "kernel") st = IGGT_SHADER_STAGE_COMPUTE;
        }
        if (st == static_cast<IGGTShaderStage>(0)) { ++i; continue; }

        Gen12Compiler comp(toks, structs, i + 1);
        if (!comp.compileFunction(st)) {
            if (errBuf && errBufBytes > 0) std::snprintf(errBuf, errBufBytes, "%s", comp.err.c_str());
            for (auto &f : results) { std::free(f.binary); std::free(f.asmText); }
            return 0;
        }
        i = comp.pos;

        std::string asmText = comp.buildFullAsm();
        std::vector<uint8_t> bin;
        std::string asmErr;
        if (!assembleGen12p1(asmText, bin, asmErr)) {
            if (errBuf && errBufBytes > 0)
                std::snprintf(errBuf, errBufBytes, "%s: %s", comp.funcName.c_str(), asmErr.c_str());
            for (auto &f : results) { std::free(f.binary); std::free(f.asmText); }
            return 0;
        }

        IGGTCompiledFunction fn = {};
        std::snprintf(fn.name, sizeof(fn.name), "%s", comp.funcName.c_str());
        fn.stage = st;
        fn.binary = static_cast<uint8_t *>(std::malloc(bin.size()));
        if (!fn.binary) {
            for (auto &f : results) { std::free(f.binary); std::free(f.asmText); }
            return 0;
        }
        std::memcpy(fn.binary, bin.data(), bin.size());
        fn.binaryBytes = static_cast<uint32_t>(bin.size());
        fn.usesTexture = comp.usesTexture ? 1 : 0;
        fn.usesPushConstants = comp.usesPushConstants ? 1 : 0;
        fn.usesSimd16 = 0;
        fn.asmText = static_cast<char *>(std::malloc(asmText.size() + 1));
        if (fn.asmText) std::memcpy(fn.asmText, asmText.c_str(), asmText.size() + 1);
        results.push_back(fn);
    }

    if (results.empty()) {
        if (errBuf && errBufBytes > 0)
            std::snprintf(errBuf, errBufBytes, "No vertex, fragment, or kernel functions found in MSL source");
        return 0;
    }

    IGGTCompiledFunction *arr = static_cast<IGGTCompiledFunction *>(
        std::calloc(results.size(), sizeof(IGGTCompiledFunction)));
    if (!arr) {
        for (auto &f : results) { std::free(f.binary); std::free(f.asmText); }
        return 0;
    }
    for (size_t k = 0; k < results.size(); ++k) arr[k] = results[k];
    *outFunctions = arr;
    *outCount = static_cast<uint32_t>(results.size());
    return 1;
}

void IGGTFreeCompiledFunctions(IGGTCompiledFunction *funcs, uint32_t count) {
    if (!funcs) return;
    for (uint32_t i = 0; i < count; ++i) {
        std::free(funcs[i].binary);
        std::free(funcs[i].asmText);
    }
    std::free(funcs);
}

} // extern "C"
