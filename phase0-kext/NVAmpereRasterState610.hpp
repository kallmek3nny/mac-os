// SPDX-License-Identifier: MIT
// GA107 Ampere 3D (AMPERE_B = 0xC797) Dynamic Rasterizer, Depth-Bias,
// Depth-Bounds, Blend-Constant, MSAA Sample-Mask, Primitive-Restart,
// Line/Point-Size & Viewport Z-Clip-Control Command Stream Encoders.
//
// Maps directly to Metal MTLRenderCommandEncoder dynamic state methods
// (setTriangleFillMode:, setDepthBias:slopeScale:clamp:, setBlendColorRed:...,
//  setDepthClipMode:, primitive restart, MSAA sample mask) without using
// host FPU instructions (takes exact IEEE-754 float bit patterns as NVU32!).
//
// All method byte offsets & enums verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc797.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - SET_ALIASED_LINE_WIDTH_ENABLE  = 0x020c
//   - SET_FRONT/BACK_POLYGON_MODE    = 0x0dac / 0x0db0 (POINT=0x1B00, LINE=0x1B01, FILL=0x1B02)
//   - SET_POLY_OFFSET_{POINT,LINE,FILL} = 0x0dc0 / 0x0dc4 / 0x0dc8
//   - SET_DEPTH_BOUNDS_MIN / MAX     = 0x0f9c / 0x0fa0, SET_DEPTH_BOUNDS_TEST = 0x19bc
//   - SET_SAMPLE_MASK / CT_SAMPLE_MASK = 0x0fa4 / 0x0fa8, SET_SAMPLE_MASK_X{0,1}_Y{0,1} = 0x0fbc..0x0fc8
//   - SET_DEPTH_BIAS_CONTROL         = 0x1110, SET_SLOPE_SCALE_DEPTH_BIAS = 0x156c,
//     SET_DEPTH_BIAS                 = 0x15bc, SET_DEPTH_BIAS_CLAMP = 0x187c
//   - SET_BLEND_CONST_{R,G,B,A}      = 0x131c..0x1328
//   - SET_LINE_WIDTH_FLOAT / ALIASED = 0x13b0 / 0x13b4, SET_POINT_SIZE = 0x1518, SET_ATTRIBUTE_POINT_SIZE = 0x1910
//   - SET_DA_PRIMITIVE_RESTART / INDEX = 0x1644 / 0x1648
//   - SET_VIEWPORT_CLIP_CONTROL      = 0x193c.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_RASTER_STATE610_HPP
#define NV_AMPERE_RASTER_STATE610_HPP

#include "NVAmpere3dState610.hpp"

// Verified clc797.h dynamic rasterizer method byte offsets.
#define NV_C797_SET_ALIASED_LINE_WIDTH_ENABLE          0x020cu
#define NV_C797_SET_FRONT_POLYGON_MODE                 0x0dacu
#define NV_C797_SET_POLY_OFFSET_POINT                  0x0dc0u
#define NV_C797_SET_DEPTH_BOUNDS_MIN                   0x0f9cu
#define NV_C797_SET_SAMPLE_MASK                        0x0fa4u
#define NV_C797_SET_SAMPLE_MASK_X0_Y0                  0x0fbcu
#define NV_C797_SET_DEPTH_BIAS_CONTROL                 0x1110u
#define NV_C797_SET_BLEND_CONST_RED                    0x131cu
#define NV_C797_SET_LINE_WIDTH_FLOAT                   0x13b0u
#define NV_C797_SET_POINT_SIZE                         0x1518u
#define NV_C797_SET_SLOPE_SCALE_DEPTH_BIAS             0x156cu
#define NV_C797_SET_DEPTH_BIAS                         0x15bcu
#define NV_C797_SET_DA_PRIMITIVE_RESTART               0x1644u
#define NV_C797_SET_DEPTH_BIAS_CLAMP                   0x187cu
#define NV_C797_SET_ATTRIBUTE_POINT_SIZE               0x1910u
#define NV_C797_SET_VIEWPORT_CLIP_CONTROL              0x193cu
#define NV_C797_SET_DEPTH_BOUNDS_TEST                  0x19bcu

// Verified clc797.h polygon mode constants.
#define NV_C797_POLYGON_MODE_POINT                     0x00001b00u
#define NV_C797_POLYGON_MODE_LINE                      0x00001b01u
#define NV_C797_POLYGON_MODE_FILL                      0x00001b02u

// Verified clc797.h VIEWPORT_CLIP_CONTROL bitfields.
#define NV_C797_VCC_MIN_Z_ZERO_MAX_Z_ONE               (1u << 0)
#define NV_C797_VCC_PIXEL_MIN_Z_CLAMP                  (1u << 3)
#define NV_C797_VCC_PIXEL_MAX_Z_CLAMP                  (1u << 4)
#define NV_C797_VCC_Z_CLIP_RANGE_MIN_MAX               (1u << 16)
#define NV_C797_VCC_Z_CLIP_RANGE_ZERO_ONE              (2u << 16)

static inline bool nvC797FloatBitsFinite(NVU32 bits)
{
    return (bits & 0x7f800000u) != 0x7f800000u; // rejects NaN and +/-Inf
}

static inline bool nvC797FloatBitsPositiveFinite(NVU32 bits)
{
    return nvC797FloatBitsFinite(bits) && (bits & 0x80000000u) == 0u && (bits & 0x7fffffffu) != 0u;
}

static inline bool nvC797PolygonModeValid(NVU32 m)
{
    return m == NV_C797_POLYGON_MODE_POINT || m == NV_C797_POLYGON_MODE_LINE || m == NV_C797_POLYGON_MODE_FILL;
}

// Configure front & back triangle fill mode (POINT / LINE / FILL, 3 dwords: 0x0dac..0x0db0).
static inline NVGspRm610Status nvC797EmitPolygonMode(
    NVAmpere3dStream610 *s, NVU32 frontMode, NVU32 backMode)
{
    if (!s || !nvC797PolygonModeValid(frontMode) || !nvC797PolygonModeValid(backMode))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 3u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_FRONT_POLYGON_MODE, 2u);
    s->push[p++] = frontMode;
    s->push[p++] = backMode;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure hardware polygon offset / depth bias (Metal setDepthBias:slopeScale:clamp:, 12 dwords).
static inline NVGspRm610Status nvC797EmitDepthBias(
    NVAmpere3dStream610 *s,
    bool enableFill, bool enableLine, bool enablePoint,
    bool formatDependent,
    NVU32 depthBiasFloatBits, NVU32 slopeScaleFloatBits, NVU32 clampFloatBits)
{
    if (!s || !nvC797FloatBitsFinite(depthBiasFloatBits) ||
        !nvC797FloatBitsFinite(slopeScaleFloatBits) || !nvC797FloatBitsFinite(clampFloatBits))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 12u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_POLY_OFFSET_POINT, 3u);
    s->push[p++] = enablePoint ? 1u : 0u;
    s->push[p++] = enableLine ? 1u : 0u;
    s->push[p++] = enableFill ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_DEPTH_BIAS_CONTROL, 1u);
    s->push[p++] = formatDependent ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SLOPE_SCALE_DEPTH_BIAS, 1u);
    s->push[p++] = slopeScaleFloatBits;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_DEPTH_BIAS, 1u);
    s->push[p++] = depthBiasFloatBits;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_DEPTH_BIAS_CLAMP, 1u);
    s->push[p++] = clampFloatBits;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure hardware depth-bounds test (5 dwords: 0x19bc + 0x0f9c..0x0fa0).
static inline NVGspRm610Status nvC797EmitDepthBounds(
    NVAmpere3dStream610 *s, bool enable, NVU32 minZFloatBits, NVU32 maxZFloatBits)
{
    if (!s || !nvC797FloatBitsFinite(minZFloatBits) || !nvC797FloatBitsFinite(maxZFloatBits))
        return NV_GSP_RM610_ERR_ARGUMENT;
    // Reject negative bounds when enabled (hardware expects normalized [0, 1] range).
    if (enable && (((minZFloatBits & 0x80000000u) != 0u) || ((maxZFloatBits & 0x80000000u) != 0u) ||
                   minZFloatBits > maxZFloatBits))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 5u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_DEPTH_BOUNDS_TEST, 1u);
    s->push[p++] = enable ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_DEPTH_BOUNDS_MIN, 2u);
    s->push[p++] = minZFloatBits;
    s->push[p++] = maxZFloatBits;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure RGBA constant blend color (5 dwords: 0x131c..0x1328).
static inline NVGspRm610Status nvC797EmitBlendConstants(
    NVAmpere3dStream610 *s, NVU32 rBits, NVU32 gBits, NVU32 bBits, NVU32 aBits)
{
    if (!s || !nvC797FloatBitsFinite(rBits) || !nvC797FloatBitsFinite(gBits) ||
        !nvC797FloatBitsFinite(bBits) || !nvC797FloatBitsFinite(aBits))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 5u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_BLEND_CONST_RED, 4u);
    s->push[p++] = rBits;
    s->push[p++] = gBits;
    s->push[p++] = bBits;
    s->push[p++] = aBits;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure MSAA sample mask across 2x2 pixel quad & color-target mask (8 dwords: 0x0fa4..0x0fa8 + 0x0fbc..0x0fc8).
static inline NVGspRm610Status nvC797EmitSampleMask(
    NVAmpere3dStream610 *s, bool rasterEnable, bool colorTargetEnable, NVU32 sampleMask16)
{
    if (!s || (sampleMask16 & ~0xffffu) != 0u) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 8u)) return NV_GSP_RM610_ERR_SIZE;
    const NVU32 ctl = (rasterEnable ? 1u : 0u) | (colorTargetEnable ? (1u << 4) : 0u);
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SAMPLE_MASK, 2u);
    s->push[p++] = ctl;
    s->push[p++] = sampleMask16;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SAMPLE_MASK_X0_Y0, 4u);
    s->push[p++] = sampleMask16;
    s->push[p++] = sampleMask16;
    s->push[p++] = sampleMask16;
    s->push[p++] = sampleMask16;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure indexed primitive restart index (3 dwords: 0x1644..0x1648).
static inline NVGspRm610Status nvC797EmitPrimitiveRestart(
    NVAmpere3dStream610 *s, bool enable, NVU32 restartIndex)
{
    if (!s) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 3u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_DA_PRIMITIVE_RESTART, 2u);
    s->push[p++] = enable ? 1u : 0u;
    s->push[p++] = restartIndex;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure line width & point size (9 dwords: 0x020c + 0x13b0..0x13b4 + 0x1518 + 0x1910).
static inline NVGspRm610Status nvC797EmitLineAndPointSize(
    NVAmpere3dStream610 *s, NVU32 lineWidthFloatBits, NVU32 pointSizeFloatBits,
    bool shaderPointSizeEnable, NVU32 pointSizeAttrSlot)
{
    if (!s || !nvC797FloatBitsPositiveFinite(lineWidthFloatBits) ||
        !nvC797FloatBitsPositiveFinite(pointSizeFloatBits) || pointSizeAttrSlot > 255u)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 9u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ALIASED_LINE_WIDTH_ENABLE, 1u);
    s->push[p++] = 1u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_LINE_WIDTH_FLOAT, 2u);
    s->push[p++] = lineWidthFloatBits;
    s->push[p++] = lineWidthFloatBits;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_POINT_SIZE, 1u);
    s->push[p++] = pointSizeFloatBits;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ATTRIBUTE_POINT_SIZE, 1u);
    s->push[p++] = (shaderPointSizeEnable ? 1u : 0u) | ((pointSizeAttrSlot & 0xffu) << 4);
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure viewport depth clip range (Metal [0, 1] vs OpenGL [-1, 1]) & depth clamp (2 dwords: 0x193c).
static inline NVGspRm610Status nvC797EmitViewportClipControl(
    NVAmpere3dStream610 *s, bool zeroToOneDepthRange, bool clampDepthInsteadOfClip)
{
    if (!s) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 val = zeroToOneDepthRange
        ? (NV_C797_VCC_MIN_Z_ZERO_MAX_Z_ONE | NV_C797_VCC_Z_CLIP_RANGE_ZERO_ONE)
        : NV_C797_VCC_Z_CLIP_RANGE_MIN_MAX;
    if (clampDepthInsteadOfClip)
        val |= (NV_C797_VCC_PIXEL_MIN_Z_CLAMP | NV_C797_VCC_PIXEL_MAX_Z_CLAMP);
    s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_VIEWPORT_CLIP_CONTROL, 1u);
    s->push[s->count++] = val;
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_RASTER_STATE610_HPP
