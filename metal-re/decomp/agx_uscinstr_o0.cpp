/* Instruction-matching -O0 C++ decompilation of llvm::AGX3::USCInstr_u
 * complete-object constructors (C1Ev -> C2Ev) shared across Apple Silicon
 * AGX GPU drivers (M2 G14G, M3 G15G_B0, M4 G16G_B0, A19 Pro G17P, M5 G17G,
 * M6 G18G, A20 Pro G19P).
 */

using uint64_t = unsigned long long;

struct UscWordArg { uint64_t w; };
struct UscPairArg { uint64_t a, b; };

struct UscInstrBase1 { UscInstrBase1(UscWordArg a); };
struct UscInstrCtor1 : UscInstrBase1 { UscInstrCtor1(UscWordArg a); };
UscInstrCtor1::UscInstrCtor1(UscWordArg a) : UscInstrBase1(a) {}

struct UscInstrBase2 { UscInstrBase2(UscPairArg a); };
struct UscInstrCtor2 : UscInstrBase2 { UscInstrCtor2(UscPairArg a); };
UscInstrCtor2::UscInstrCtor2(UscPairArg a) : UscInstrBase2(a) {}

struct UscArg32 { uint64_t w[4]; };
struct UscInstrBase32 { UscInstrBase32(UscArg32 a); };
struct UscInstrCtor32 : UscInstrBase32 { UscInstrCtor32(UscArg32 a); };
UscInstrCtor32::UscInstrCtor32(UscArg32 a) : UscInstrBase32(a) {}
