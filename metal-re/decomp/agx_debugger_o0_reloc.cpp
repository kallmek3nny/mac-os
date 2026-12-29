/* Instruction-matching -O0 C++ decompilation of AGX::DebuggerSupport
 * complete-object constructors (C1Ev -> C2Ev) shared across all four
 * 26B131-arm64e Apple Silicon GPU drivers (AGXMetalG18G M6, AGXMetalG19P A20 Pro,
 * AGXMetalG17P A19 Pro, AGXMetal13_3 M1).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

struct AgxDbgBase0 { AgxDbgBase0(); };
struct AgxDbgCtor0 : AgxDbgBase0 { AgxDbgCtor0(); };
AgxDbgCtor0::AgxDbgCtor0() : AgxDbgBase0() {}

struct AgxDbgBase1u { AgxDbgBase1u(uint32_t a); };
struct AgxDbgCtor1u : AgxDbgBase1u { AgxDbgCtor1u(uint32_t a); };
AgxDbgCtor1u::AgxDbgCtor1u(uint32_t a) : AgxDbgBase1u(a) {}

struct AgxDbgBase1p { AgxDbgBase1p(void *a); };
struct AgxDbgCtor1p : AgxDbgBase1p { AgxDbgCtor1p(void *a); };
AgxDbgCtor1p::AgxDbgCtor1p(void *a) : AgxDbgBase1p(a) {}

struct AgxDbgBase2u { AgxDbgBase2u(uint32_t a, uint32_t b); };
struct AgxDbgCtor2u : AgxDbgBase2u { AgxDbgCtor2u(uint32_t a, uint32_t b); };
AgxDbgCtor2u::AgxDbgCtor2u(uint32_t a, uint32_t b) : AgxDbgBase2u(a, b) {}

struct AgxDbgBase2p { AgxDbgBase2p(void *a, void *b); };
struct AgxDbgCtor2p : AgxDbgBase2p { AgxDbgCtor2p(void *a, void *b); };
AgxDbgCtor2p::AgxDbgCtor2p(void *a, void *b) : AgxDbgBase2p(a, b) {}

struct AgxDbgDtorBase { ~AgxDbgDtorBase(); };
struct AgxDbgDtor0 : AgxDbgDtorBase { ~AgxDbgDtor0(); };
AgxDbgDtor0::~AgxDbgDtor0() {}
