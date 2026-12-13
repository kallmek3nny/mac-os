// SPDX-License-Identifier: MIT
// In-process Metal Shading Language (MSL) -> Tiger Lake (Gen12 12p1) GEN ISA
// compiler backed by Intel's libiga_s64.a (IGA_GEN12p1 + SWSB auto-deps).
#ifndef IntelGtShaderCompiler_h
#define IntelGtShaderCompiler_h

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    IGGT_SHADER_STAGE_VERTEX   = 1,
    IGGT_SHADER_STAGE_FRAGMENT = 2,
    IGGT_SHADER_STAGE_COMPUTE  = 3,
} IGGTShaderStage;

typedef struct {
    char name[64];
    IGGTShaderStage stage;
    uint8_t *binary;           // Heap-allocated 12p1 GEN ISA binary (multiple of 16 bytes)
    uint32_t binaryBytes;
    uint8_t usesTexture;       // 1 if fragment shader invokes .sample(...)
    uint8_t usesPushConstants; // 1 if PS reads fragUniforms or VS reads vsParams
    uint8_t usesSimd16;        // 0 = SIMD8
    uint8_t reserved;
    char *asmText;             // Optional heap-allocated 12p1 assembly listing
} IGGTCompiledFunction;

// Compile all `vertex`, `fragment`, and `kernel` entry points in `mslSource`
// into validated Tiger Lake 12p1 GEN12 binaries. Returns 1 on success, 0 on error.
int IGGTCompileMSLLibrary(const char *mslSource,
                          IGGTCompiledFunction **outFunctions,
                          uint32_t *outCount,
                          char *errBuf, size_t errBufBytes);

// Assemble raw Tiger Lake 12p1 assembly directly via libiga_s64.a (helper & unit test hook).
int IGGTAssembleGen12p1(const char *asmText,
                        uint8_t **outBinary,
                        uint32_t *outBytes,
                        char *errBuf, size_t errBufBytes);

void IGGTFreeCompiledFunctions(IGGTCompiledFunction *funcs, uint32_t count);

#ifdef __cplusplus
}
#endif

#endif // IntelGtShaderCompiler_h
