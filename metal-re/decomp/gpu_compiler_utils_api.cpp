/* Matching decompilation of 26B131-arm64e libGPUCompilerUtils.dylib public pipeline-hasher APIs. */

#include <stdint.h>

typedef unsigned char Hash32[32];

struct ScriptHasherState {
    void *sha256_ctx;
    void *extra0;
    void *extra1;
};

extern "C" {
void *malloc_type_malloc(unsigned long size, unsigned long long type_id);
void _ZdlPvSt19__type_descriptor_t(void *ptr, unsigned long long type_id);
void initPipelineHasher(ScriptHasherState *state, const void *script, unsigned int stage);
void finalizePipelineHash(Hash32 *out, ScriptHasherState *state);

const char *MTLGPUCompilerTimeStamp(void) {
    return "Oct  3 2026 17:51:58";
}

static inline void *hashPipelineStage(const void *script, unsigned int stage) {
    Hash32 digest = {};
    ScriptHasherState state;
    initPipelineHasher(&state, script, stage);
    finalizePipelineHash(&digest, &state);
    if (state.sha256_ctx != nullptr)
        _ZdlPvSt19__type_descriptor_t(state.sha256_ctx, 0x1000C40ED882C02ULL);
    auto *out = (Hash32 *)malloc_type_malloc(32, 0x100004077774924ULL);
    __builtin_memcpy(out, &digest, 32);
    return out;
}

void *MTLGPUCompilerHashComputePipelineScript(const void *script)  { return hashPipelineStage(script, 0); }
void *MTLGPUCompilerHashFragmentPipelineScript(const void *script) { return hashPipelineStage(script, 1); }
void *MTLGPUCompilerHashMeshPipelineScript(const void *script)     { return hashPipelineStage(script, 2); }
void *MTLGPUCompilerHashObjectPipelineScript(const void *script)   { return hashPipelineStage(script, 3); }
void *MTLGPUCompilerHashVertexPipelineScript(const void *script)   { return hashPipelineStage(script, 4); }
}
