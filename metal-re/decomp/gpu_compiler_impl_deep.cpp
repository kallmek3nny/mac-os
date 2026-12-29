/* Instruction-matching C++ decompilation of 26B131-arm64e
 * libGPUCompilerImpl-32023.dylib (llvm::air::AIRFunctionInfo2d5::isOverloadable
 * bit-vector lookup across 13 AIR versions, llvm::airnt::StatsCollector MI thunks,
 * _AIRNTGetVendorName_Opaque_Default, _AIRNTGetDefaultArch_Matching_Default,
 * llvm::air::AIRVerifierPass ctor, and llvm::TracepointSet::getBaseID).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int64_t = long long;

extern "C" {
extern uint8_t gcid_bitset[] __attribute__((visibility("hidden")));
extern char gcid_str[] __attribute__((visibility("hidden")));
extern uint32_t gcid_u32_glob __attribute__((visibility("hidden")));
void gcid_t0(void *a);
uint64_t gcid_arch_call(uint32_t id);

/* x13: AIRFunctionInfo2d5::isOverloadable bitset lookup (9 insns!) */
uint32_t gcid_air_fn_is_overloadable(const void *self, uint32_t idx) {
    (void)self;
    uint8_t byte = gcid_bitset[(uint64_t)idx >> 3];
    return (byte >> (idx & 7U)) & 1U;
}

/* MI thunks sub x0, x0, #{8, 16, 24} */
void gcid_sub_8(char *p)  { gcid_t0(p - 8); }
void gcid_sub_10(char *p) { gcid_t0(p - 0x10); }
void gcid_sub_18(char *p) { gcid_t0(p - 0x18); }

/* x4: _AIRNTGetVendorName_Opaque_Default */
const char *gcid_get_vendor_name(void) { return gcid_str; }

/* x2: AIRVerifierPass ctor */
void gcid_verifier_ctor(uint32_t *self) { *self = gcid_u32_glob; }

/* x2: _AIRNTGetDefaultArch_Matching_Default (8 insns!) */
uint64_t gcid_default_arch(void) {
    uint64_t v = gcid_arch_call(0x85U);
    return (v >> 32) | (v << 32);
}

/* x2: TracepointSet::getBaseID (5 insns PURE RAW!) */
void *gcid_tracepoint_set_base_id(const char *self) {
    int64_t neg = -(int64_t)(uint64_t)(*(const uint32_t *)(self + 8));
    return *(void *const *)(self + (neg << 3) + 8);
}
}
