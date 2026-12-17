// SPDX-License-Identifier: MIT
// Unit & ASan+UBSan verification of our in-process MSL -> Tiger Lake 12p1 GEN12 compiler!
#include "IntelGtShaderCompiler.h"
#include "IntelGtRcsFullMetal.hpp"
#include "iga.h"
#include <cstdio>
#include <cstring>
#include <vector>

static int gFails = 0;
static void check(bool ok, const char *msg) {
    if (!ok) { ++gFails; std::fprintf(stderr, "FAIL: %s\n", msg); }
    else { std::printf("OK: %s\n", msg); }
}

static bool verifyWithKernelValidatorAndDisasm(const IGGTCompiledFunction &fn) {
    std::vector<IGU32> heap(IGGT_FULL_CODE_BYTES / 4u, 0u);
    std::memcpy(heap.data() + IGGT_FULL_CUSTOM_CODE_MIN / 4u, fn.binary, fn.binaryBytes);
    if (!igGtRcsFullValidateShader(heap.data(), IGGT_FULL_CUSTOM_CODE_MIN, fn.binaryBytes)) {
        std::fprintf(stderr, "Kernel validator rejected %s (%u bytes)\n", fn.name, fn.binaryBytes);
        return false;
    }
    // Round-trip disassemble via libiga_s64.a (IGA_GEN12p1) to confirm valid hardware encoding!
    iga_context_options_t copts = IGA_CONTEXT_OPTIONS_INIT(IGA_GEN12p1);
    iga_context_t ctx = nullptr;
    if (iga_context_create(&copts, &ctx) != IGA_SUCCESS || !ctx) return false;
    iga_disassemble_options_t dopts = {};
    dopts.cb = sizeof(dopts);
    char *disasm = nullptr;
    iga_status_t st = iga_context_disassemble(ctx, &dopts, fn.binary, fn.binaryBytes, nullptr, nullptr, &disasm);
    const bool ok = (st == IGA_SUCCESS && disasm && std::strstr(disasm, "EOT") != nullptr);
    iga_context_release(ctx);
    return ok;
}

int main() {
    static const char *kRealMslLibrary = R"MSL(
#include <metal_stdlib>
using namespace metal;

struct VertexIn {
    float4 position [[attribute(0)]];
    float4 attr0    [[attribute(1)]];
};

struct VertexOut {
    float4 position [[position]];
    float4 attr0;
};

struct VsUniforms {
    float4x4 mvp;
    float4 timeAndWave;
    float4 lightDir;
};

struct PsUniforms {
    float4 timeAndSpec;
    float4 tintColor;
};

vertex VertexOut wave_vs(VertexIn in [[stage_in]],
                         constant VsUniforms &u [[buffer(1)]]) {
    VertexOut out;
    float wave = sin(in.position.x * 4.0 + u.timeAndWave.x) * u.timeAndWave.y;
    float4 displaced = float4(in.position.x, in.position.y + wave, in.position.z, 1.0);
    out.position = u.mvp * displaced;
    out.attr0 = in.attr0;
    return out;
}

fragment float4 phong_lit_tex_ps(VertexOut in [[stage_in]],
                                 constant PsUniforms &u [[buffer(0)]],
                                 texture2d<float> tex [[texture(0)]],
                                 sampler samp [[sampler(0)]]) {
    float4 baseCol = tex.sample(samp, in.attr0.xy);
    float diffuse = in.attr0.z;
    float spec = pow(saturate(diffuse), u.timeAndSpec.y) * u.timeAndSpec.z;
    float3 lit = baseCol.rgb * (0.20 + 0.80 * diffuse) * u.tintColor.rgb + float3(spec);
    return float4(saturate(lit), baseCol.a);
}

fragment float4 plasma_ps(VertexOut in [[stage_in]],
                          constant PsUniforms &u [[buffer(0)]]) {
    float2 uv = in.attr0.xy * 6.283185;
    float t = u.timeAndSpec.x;
    float v = sin(uv.x + t) + cos(uv.y - t * 0.7) + sin(length(uv - float2(3.14)) - t * 1.3);
    float3 rgb = 0.5 + 0.5 * float3(sin(v), sin(v + 2.094), sin(v + 4.188));
    return float4(rgb, 1.0);
}

fragment float4 mandelbrot_ps(VertexOut in [[stage_in]],
                              constant PsUniforms &u [[buffer(0)]]) {
    float2 c = (in.attr0.xy - float2(0.5, 0.5)) * float2(3.0, 2.2) + float2(-0.5, 0.0);
    float2 z = float2(0.0, 0.0);
    float acc = 0.0;
    for (int i = 0; i < 16; ++i) {
        float x2 = z.x * z.x - z.y * z.y + c.x;
        float y2 = 2.0 * z.x * z.y + c.y;
        z = float2(x2, y2);
        float inside = (dot(z, z) < 4.0) ? 1.0 : 0.0;
        acc += inside * 0.0625;
    }
    float glow = smoothstep(0.0, 1.0, acc);
    float3 col = mix(float3(0.05, 0.12, 0.25), float3(1.0, 0.78, 0.20), glow);
    return float4(col * u.tintColor.rgb, 1.0);
}

struct ComputeParams {
    uint4 countAndPad;
    float4 scaleBias;
};

kernel void saxpy_sqrt_cs(device float *inBuf [[buffer(0)]],
                          device float *outBuf [[buffer(1)]],
                          constant ComputeParams &p [[buffer(2)]],
                          uint gid [[thread_position_in_grid]]) {
    if (gid < p.countAndPad.x) {
        float x = inBuf[gid];
        outBuf[gid] = p.scaleBias.x * sqrt(abs(x)) + p.scaleBias.y;
    }
}
)MSL";

    IGGTCompiledFunction *funcs = nullptr;
    uint32_t count = 0;
    char err[512] = {};
    int ok = IGGTCompileMSLLibrary(kRealMslLibrary, &funcs, &count, err, sizeof(err));
    if (!ok) std::fprintf(stderr, "Compiler error: %s\n", err);
    check(ok == 1 && count == 5, "Compiled all 5 real MSL shaders (VS + 3 PS + CS) into 12p1 GEN ISA");
    if (ok) {
        for (uint32_t i = 0; i < count; ++i) {
            std::printf("  [%u] %-18s stage=%d bytes=%4u (%3u instrs) tex=%u push=%u\n",
                        i, funcs[i].name, funcs[i].stage, funcs[i].binaryBytes,
                        funcs[i].binaryBytes / 16u, funcs[i].usesTexture, funcs[i].usesPushConstants);
            check(verifyWithKernelValidatorAndDisasm(funcs[i]), funcs[i].name);
        }
        check(funcs[0].stage == IGGT_SHADER_STAGE_VERTEX && funcs[0].usesPushConstants == 1, "wave_vs detected 4-GRF VS push constants");
        check(funcs[1].stage == IGGT_SHADER_STAGE_FRAGMENT && funcs[1].usesTexture == 1 && funcs[1].usesPushConstants == 1, "phong_lit_tex_ps detected tex + PS push constants");
        check(funcs[2].stage == IGGT_SHADER_STAGE_FRAGMENT && funcs[2].usesTexture == 0 && funcs[2].usesPushConstants == 1, "plasma_ps detected PS push constants");
        check(funcs[3].stage == IGGT_SHADER_STAGE_FRAGMENT && funcs[3].binaryBytes > 1000u, "mandelbrot_ps unrolled 16-iter loop into valid GEN12 ISA");
        check(funcs[4].stage == IGGT_SHADER_STAGE_COMPUTE, "saxpy_sqrt_cs compiled to valid GPGPU GEN12 ISA");
        IGGTFreeCompiledFunctions(funcs, count);
    }

    // Negative control: invalid MSL rejected cleanly with error message
    IGGTCompiledFunction *bad = nullptr; uint32_t badCount = 0;
    int badOk = IGGTCompileMSLLibrary("fragment float4 broken() { return unknown_fn(1.0); }", &bad, &badCount, err, sizeof(err));
    check(badOk == 0 && err[0] != '\0', "Invalid MSL cleanly refused with diagnostic");

    std::printf("test-compiler: %s\n", gFails ? "FAILED" : "ALL PASS");
    return gFails ? 1 : 0;
}
