/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * AGXG13G.kext (BTI-protected FP/SIMD kernel methods:
 * AGXAccelerator::calculateAFRLeakage, AGXAccelerator::getGPUMemoryThreshold,
 * AGXAccelerator::getChecksumRegisters).
 */

using uint64_t = unsigned long long;

extern "C" {

double gkfp_zero_double(void) { return 0.0; }
float gkfp_gpu_mem_threshold(void) { return 100.0f; }

struct ChecksumRegs96 { uint64_t w[12]; };
void gkfp_clear_checksum_regs(const void *self, ChecksumRegs96 *out) {
    (void)self;
    __builtin_memset(out, 0, sizeof(*out));
}
}
