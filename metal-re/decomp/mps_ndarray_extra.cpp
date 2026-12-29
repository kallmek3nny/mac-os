/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * MPSNDArray.framework (MPSNDArrayDepthwiseConvolutionKernel,
 * MPSNDArrayMultiaryBase::stridesAtSourceIndex:, MPSNDArrayReductionBehaviors,
 * MPSNDArrayConvolutionDeviceBehaviorPreG13, MPSNDArrayCostVolumeDescriptor).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

bool mnde_lt2_x2(void *self, void *sel, uint64_t v) { (void)self; (void)sel; return v < 2ULL; }
bool mnde_lt2_x1(void *self, uint64_t v) { (void)self; return v < 2ULL; }
bool mnde_eq0_x1(void *self, uint64_t v) { (void)self; return v == 0ULL; }

struct Strides8 { uint32_t s[8]; };
Strides8 mnde_unit_strides(void) { return { {1, 1, 1, 1, 1, 1, 1, 1} }; }

struct S24 { uint64_t a, b, c; };
S24 mnde_get_s24_8(const char *self) { return *(const S24 *)(self + 8); }

struct Pair64 { uint64_t a, b; };
Pair64 mnde_pair_28(const char *self) {
    return { *(const uint64_t *)(self + 0x28), *(const uint64_t *)(self + 0x30) };
}
}
