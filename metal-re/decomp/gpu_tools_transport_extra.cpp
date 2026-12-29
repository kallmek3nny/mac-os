/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * GPUToolsTransport.framework (_GTDeviceCapabilities_isAGX,
 * GTMLReplayIntermediateCounter::count (ldar), GTRelayedXPCConnection,
 * GTMLReplayFetchInputs, DYCAMetalLayerInfo::{frame,setFrame:}).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

bool gtte_is_agx(const char *caps) {
    const char *base = caps + 0x208;
    const char *hdr = base + *(const uint64_t *)base;
    return *(const uint32_t *)(hdr + 0x28) == 0x01000013U;
}

uint64_t gtte_counter_count(const char *self) {
    return __atomic_load_n((const uint64_t *)(self + 8), __ATOMIC_SEQ_CST);
}

void gtte_set_local_30(char *self) { self[0x30] = 1; }
uint32_t gtte_bit0_18(const uint8_t *self) { return self[0x18] & 1U; }

struct CGRect { double x, y, w, h; };
CGRect gtte_get_frame_30(const char *self) { return *(const CGRect *)(self + 0x30); }
void gtte_set_frame_30(char *self, void *sel, CGRect r) { (void)sel; *(CGRect *)(self + 0x30) = r; }
}
