/* Instruction-matching C++ decompilation across 26B131-arm64e MetalFX,
 * CoreAIRuntime, MPSNeuralNetwork, and MetalPerformanceShadersGraph:
 * _GetMPSCNNNeuronTypeName, Swift metadata accessors (CMa/VMa),
 * _MFXTemporalDenoisingScalingEffect cold/outlined helpers,
 * MTLFXTemporalDenoisedScalerDescriptor, BBRNet_Filter, OwningMemRef,
 * and Swift MPSGraphDelegateError protocol witness wrappers.
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int64_t = long long;

extern "C" {
extern const char *const mcm_tbl[] __attribute__((visibility("hidden")));
extern const char mcm_unk[] __attribute__((visibility("hidden")));
extern char mcm_g0[] __attribute__((visibility("hidden")));
extern char mcm_g1[] __attribute__((visibility("hidden")));
void mcm_fn0(void);
void mcm_fn1(void *a);
void mcm_fn2(void *a, void *b);
void mcm_fn2i(void *a, int64_t b);
void mcm_fn3w(void *a, void *b, uint32_t c);
void *mcm_swift_meta(void *p);

/* MPSNeuralNetwork: _GetMPSCNNNeuronTypeName (9 insns) */
const char *mcm_neuron_type_name(uint32_t t) {
    return (t <= 15U) ? mcm_tbl[t] : mcm_unk;
}
/* MPSNeuralNetwork: _DeadlockedBecause... (2 insns) */
void mcm_deadlocked_neg1(void *a) { mcm_fn2i(a, -1LL); }

/* CoreAIRuntime: Swift metadata accessors (9 insns + 4 insns) */
struct SwiftMetaResp { void *meta; uint64_t state; };
SwiftMetaResp mcm_swift_cma(void) { return { mcm_swift_meta(mcm_g0), 0ULL }; }
SwiftMetaResp mcm_swift_vma(void) { return { mcm_g0, 0ULL }; }

/* MetalFX: _OUTLINED_FUNCTION_0 (5 insns) */
void mcm_mfx_out_2g(void) { mcm_fn2(mcm_g0, mcm_g1); }
/* MetalFX: -[_MFXTemporalDenoisingScalingEffect ...].cold.1 (10 insns, non-tail) */
__attribute__((disable_tail_calls))
void mcm_mfx_cold_2g(void) { mcm_fn2(mcm_g0, mcm_g1); }
/* MetalFX: encodeToCommandBuffer:.cold.2 (7 insns, two calls) */
__attribute__((disable_tail_calls))
void mcm_mfx_cold_2bl(void) { mcm_fn0(); mcm_fn0(); }
/* MetalFX / MPSGraph: BBRNet_Filter::init & Swift MPSGraphDelegateError (6 insns, non-tail bl) */
__attribute__((disable_tail_calls))
void mcm_nontail_bl0(void) { mcm_fn0(); }
/* MetalFX: +[MTLFXTemporalDenoisedScalerDescriptor supports...] (3 insns) */
void mcm_mfx_sup_3ef(void *self, void *cmd, void *dev) { (void)self; mcm_fn3w(dev, cmd, 0x3efU); }

/* MPSGraph: OwningMemRef __function::__func::operator() (2 insns x119!) */
void mcm_fref_deref8(void *self, const char *arg) {
    (void)self;
    mcm_fn1(*(void *const *)(arg + 8));
}
}
