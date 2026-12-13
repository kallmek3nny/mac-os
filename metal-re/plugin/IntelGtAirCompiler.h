// SPDX-License-Identifier: MIT
// Zero-dependency in-process Apple .metallib (MTLB / Universal FAT) & LLVM AIR
// bitcode (BC 0xC0 0xDE) decoder + Tiger Lake (Gen12 12p1) GEN ISA compiler.
#ifndef IntelGtAirCompiler_h
#define IntelGtAirCompiler_h

#include "IntelGtShaderCompiler.h"
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    char name[128];
    IGGTShaderStage stage;      // VERTEX, FRAGMENT, COMPUTE (visible/stitchable mapped to FRAGMENT)
    uint8_t rawType;            // Raw MTLB TYPE byte (0=vert, 1=frag, 2=kernel, 5=visible)
    uint32_t bitcodeOffset;     // Byte offset inside the resolved MTLB buffer
    uint32_t bitcodeBytes;      // Byte length of the LLVM BC\xc0\xde payload
} IGGTMetallibFunctionDesc;

typedef struct {
    uint8_t *mtlbCopy;          // Owned copy of the extracted/raw MTLB archive
    uint32_t mtlbBytes;
    IGGTMetallibFunctionDesc *functions;
    uint32_t functionCount;
} IGGTMetallibArchive;

// Parse raw MTLB or Universal 0xCAFEBABE FAT .metallib data into function inventory.
// Returns 1 on success, 0 on failure.
int IGGTParseMetallib(const void *data, size_t bytes,
                      IGGTMetallibArchive *outArchive,
                      char *errBuf, size_t errBufBytes);

void IGGTFreeMetallib(IGGTMetallibArchive *archive);

// Decode LLVM AIR bitcode (BC\xc0\xde) for a specific named function inside `bitcode`
// and compile it directly to Tiger Lake 12p1 GEN12 ISA via libiga_s64.a.
// Returns 1 on success, 0 on failure.
int IGGTCompileAirBitcode(const uint8_t *bitcode, uint32_t bitcodeBytes,
                          const char *funcName, IGGTShaderStage stage,
                          IGGTCompiledFunction *outFunc,
                          char *errBuf, size_t errBufBytes);

// Inspect & validate LLVM AIR bitcode structure (types, functions, SSA instruction count)
// without requiring full codegen (used by unit tests over shipping macOS .metallib files).
int IGGTInspectAirBitcode(const uint8_t *bitcode, uint32_t bitcodeBytes,
                          uint32_t *outTypeCount, uint32_t *outFuncCount,
                          uint32_t *outInstCount, char *errBuf, size_t errBufBytes);

#ifdef __cplusplus
}
#endif

#endif // IntelGtAirCompiler_h
