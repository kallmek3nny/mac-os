// SPDX-License-Identifier: MIT
#import "IntelGtImageKernels.h"
#import "IntelGtShaderCompiler.h"
#include <CommonCrypto/CommonDigest.h>
#include <math.h>

// Only lower the measured Tahoe 25G342 AIR entry points. A user function with
// the same name must still go through the normal compiler.
static BOOL matchesAir(NSData *air, const char *expected) {
    if (!air.length || air.length>UINT32_MAX) return NO;
    uint8_t digest[CC_SHA256_DIGEST_LENGTH];
    CC_SHA256(air.bytes,(CC_LONG)air.length,digest);
    const char *hex="0123456789abcdef";
    for (unsigned i=0;i<sizeof(digest);++i)
        if (hex[digest[i]>>4]!=expected[2*i] || hex[digest[i]&15]!=expected[2*i+1]) return NO;
    return YES;
}

// Tahoe 25G342. Only the observed fragment specializations use the layouts
// decoded in IntelGtRenderBox.m. 5190 is ImageRenderer, 5200 is the window.
IGGTRenderBoxKernel IGGTRenderBoxShader(NSString *vs, NSData *vertex, NSString *ps, NSData *fragment,
                                        NSString *constants, BOOL blend, BOOL *continuous) {
    static const struct {
        IGGTRenderBoxKernel kernel;
        NSString *vs, *ps;
        char vsHash[65], psHash[65];
        unsigned opaque, edge, alternateEdge, continuousEdge;
    } variants[]={
        {IGGTRBPlane,@"plane__vertex",@"plane_color_fragment",
         "4f66fd3676b8be19afd711d1a050818c43a2ba2dd9c64d40dea37bd791ef9a1e",
         "ea16c9dde978939943bd16d767982ce5f033a199b539cf9e8d7ef45b9af8e8a2",66,66,0,0},
        {IGGTRBSolid,@"primitive__vertex",@"primitive_color_fragment",
         "8e49dcfe2fb40255fc8e8a347a7b0905a4840468d7d5761788844ce4ad27dc28",
         "1d37ea02bd407e007633592310e191039071ea0ded8ac2121404822b8ca35566",69,325,197,261},
        {IGGTRBGradient,@"primitive_gradient_vertex",@"primitive_gradient_fragment",
         "22a2854fd3b180d3735d42ffb7809e9f3e8edb46a55e356c9e43069c14afb802",
         "1100029840c51a15604519dece79bac9ee8c8de3bd77b79eb237bbab0f9aee9a",1835078,0,1835206,1835270},
        {IGGTRBMask,@"mask__vertex",@"mask_color_fragment",
         "79ffcbb5bfbe047507e98a269dbcc9bb7cbbadb3dd7467452328e9f756e4f85e",
         "147acf17dcca2267441d8237a8f133a43d4cda98a46f39c97c5f318fb182e1bf",0,11,0,0}
    };
    if (!constants || [constants componentsSeparatedByString:@"type: MTLDataType"].count!=2) return IGGTRBNone;
    for (unsigned i=0;i<sizeof(variants)/sizeof(variants[0]);++i) {
        if (![vs isEqualToString:variants[i].vs] || ![ps isEqualToString:variants[i].ps] ||
            !matchesAir(vertex,variants[i].vsHash) || !matchesAir(fragment,variants[i].psHash)) continue;
        const unsigned flags=(blend ? 12u : 4u) + (variants[i].kernel==IGGTRBGradient ? 64u : 0u);
        const unsigned modes[]={blend ? variants[i].edge : variants[i].opaque,
                                blend ? variants[i].alternateEdge : 0,blend ? variants[i].continuousEdge : 0};
        for (unsigned j=0;j<3;++j) {
            if (!modes[j]) continue;
            for (NSNumber *space in @[@5190,@5200]) {
                NSString *key=[NSString stringWithFormat:@"index: 0; type: MTLDataTypeUInt4; value: (%u, %u, %@, %u)",
                                modes[j],blend ? 2u : 0u,space,flags];
                if ([constants containsString:key]) {
                    *continuous=modes[j]==variants[i].continuousEdge;
                    return variants[i].kernel;
                }
            }
        }
    }
    return IGGTRBNone;
}

BOOL IGGTIsCoreImageFunction(NSString *name, NSData *air) {
    static const struct { NSString *name; char hash[65]; } entries[]={
        {@"_ci_early_out",      "6f7eef3f0d9981d8438d860e6bdaa3e92e5294f31e627c6112929c714ea90852"},
        {@"_ci_init_destcoord", "aeb1fd9faf6b1b988e80f226105d6455b0fa35c2a7af20052376d3888cbec8f4"},
        {@"_ci_read_pixel",     "f343bfd8fcacb1c47f3c42f1c0e27f383a90a2941c9dd60f5619ce989262cabc"},
        {@"_ci_write_pixel",    "a47e0aec771a51c6b6067fe9b71151d4490f3641d3cfb6fa3d69abc830ca26e5"},
        {@"_ci_clamp_rect",     "f4ffda6406dcda06d64856ecca0abeb884a0933f780e65e214cab15978e1cb92"},
        {@"_ci_clamp_to_alpha", "9d7892a18e797bbbacae16f7bfde4e87af668871ec41a282dc3e63cd3c542dd5"}
    };
    for (unsigned i=0;i<sizeof(entries)/sizeof(entries[0]);++i)
        if ([name isEqualToString:entries[i].name]) return matchesAir(air,entries[i].hash);
    return NO;
}

IGGTImageKernel IGGTBlurKernel(NSString *name, NSData *air, NSString *constants) {
    static const struct { NSString *name; IGGTImageKernel kernel; char hash[65]; } entries[]={
        {@"D2F6V",   IGGTImageDownY,   "043a22e9db78a1717d4dc0328b3d3c95c83fa7a357fa822300f21d7a37d2bade"},
        {@"D2F6H",   IGGTImageDownX,   "59b65ae80caaff2e8c8a613a98de5aa7f825f52b1177f19686a5110e444602f2"},
        {@"F11V",    IGGTImageFilterY, "571049c9b64f10b24db516945c7575d80a84dc0e9683bef212204023cd909042"},
        {@"F11H",    IGGTImageFilterX, "0b6950edc481fcf9e2c92b2e171bcecdba5ce9b7a4c7cb1bec4078abb172f7f6"},
        {@"U2P3F3H", IGGTImageUpX,     "4bbe1e91a0f5bde16773c1a3501313f490cbd3b9c344c659d0c85349f709c738"},
        {@"U2P3F3V", IGGTImageUpY,     "cabadf627a2c922a62b7689cc5edf3c75c4b33a820bdb55863c2b3a5b1bd454e"}
    };
    for (unsigned i=0;i<sizeof(entries)/sizeof(entries[0]);++i) {
        if (![name isEqualToString:entries[i].name]) continue;
        if (matchesAir(air,entries[i].hash) &&
            [constants containsString:@"index: 0; type: MTLDataTypeBool; value: (0)"] &&
            [constants containsString:@"index: 127; type: MTLDataTypeUInt; value: (136)"])
            return entries[i].kernel;
    }
    return IGGTImageNone;
}

// 25G342 encodes the output extent as two uint16s, then tile origins and
// transform rows, then weights. The remainder of the block includes padding.
BOOL IGGTPlanBlur(IGGTImageKernel kernel, const void *bytes, NSUInteger length,
    NSUInteger width, NSUInteger height, IGGTImagePass *pass) {
    if (kernel<IGGTImageDownY || kernel>IGGTImageUpY || !bytes || length!=128 ||
        !width || !height || !pass) return NO;
    uint16_t extent[2];
    float p[18];
    memcpy(extent,bytes,sizeof(extent));
    memcpy(p,bytes,sizeof(p));
    if (extent[0]!=width || extent[1]!=height || p[1] || p[4]!=1 || p[5] || p[6] ||
        p[8] || p[9]!=1 || p[10]) return NO;
    for (unsigned i=2;i<12;++i)
        if (!isfinite(p[i]) || fabsf(p[i])>4096 || truncf(p[i])!=p[i]) return NO;
    const BOOL vertical=kernel==IGGTImageDownY || kernel==IGGTImageFilterY || kernel==IGGTImageUpY;
    const BOOL down=kernel<=IGGTImageDownX, up=kernel>=IGGTImageUpX;
    const float step=down ? 2 : up ? 0.5f : 1;
    *pass=(IGGTImagePass){.sx=vertical ? 1 : step, .sy=vertical ? step : 1};
    pass->tx=p[2]*pass->sx+p[7];
    pass->ty=p[3]*pass->sy+p[11];
    // Limit this lowering to the observed full-frame sequence. A partial tile
    // may have a different border policy and must not reuse these offsets.
    static const int origins[][2]={{0,-6},{-4,1},{1,6},{6,1},{1,0},{0,1}};
    const int *origin=origins[kernel-IGGTImageDownY];
    if (pass->tx!=origin[0] || pass->ty!=origin[1]) return NO;
    pass->uniforms[vertical ? 1 : 0]=1;
    const unsigned count=down ? 3 : up ? 1 : 6;
    float total=0;
    for (unsigned i=0;i<count;++i) {
        float w=p[12+i];
        if (!isfinite(w) || w<0 || w>1) return NO;
        pass->uniforms[2+i]=w;
        total+=w*((down || i) ? 2 : 1);
    }
    return up ? total>=0.5f : fabsf(total-1)<0.0001f;
}

// Horizontal and vertical passes use the same SIMD8 fragment shader. Carry
// the sample spacing and coefficients in two float4 push constants.
static NSData *compileFragment(const char *body, BOOL textured, BOOL uniforms) {
    NSString *source=[NSString stringWithFormat:
        @"#include <metal_stdlib>\nusing namespace metal;\n"
        "struct VOut { float4 position [[position]]; float4 uv; };\n"
        "fragment float4 image_filter(VOut in [[stage_in]], texture2d<float> t [[texture(0)]],"
        " sampler s [[sampler(0)]], constant float4 *u [[buffer(0)]]) {\n"
        "float2 p=in.uv.xy;\n%s\n}\n",body];
    IGGTCompiledFunction *fn=NULL;
    uint32_t count=0;
    char error[256]={};
    if (!IGGTCompileMSLLibrary(source.UTF8String,&fn,&count,error,sizeof(error))) return nil;
    NSData *data=nil;
    if (count==1 && fn->stage==IGGT_SHADER_STAGE_FRAGMENT && !!fn->usesTexture==textured &&
        !!fn->usesPushConstants==uniforms && fn->binaryBytes)
        data=[NSData dataWithBytes:fn->binary length:fn->binaryBytes];
    IGGTFreeCompiledFunctions(fn,count);
    return data;
}

NSData *IGGTRenderBoxFragment(IGGTRenderBoxKernel kernel) {
    static dispatch_once_t onceMask,onceSolid,onceGradient;
    static NSData *mask,*solid,*gradient;
    if (kernel==IGGTRBMask) {
        dispatch_once(&onceMask,^{ mask=compileFragment("return t.sample(s,p).x*u[0];",YES,YES); });
        return mask;
    }
    // Pixel-space distance with one pixel of AA. For continuous corners the
    // radial correction depends on sin²(2*angle), symmetric about the diagonal.
    // Approximation measured against the software renderer at 12, 30 and 50 pt.
    static const char coverage[]=
        "float4 shape=u[0]; float2 q=abs(p)-shape.xy+shape.z;"
        "float2 outer=max(q,0.0); float inner=min(max(q.x,q.y),0.0);"
        "float distance=length(outer);"
        "float sine=2.0*outer.x*outer.y/max(distance*distance,0.00001);"
        "float v0=sine*sine;"
        "float correction=v0*(0.086+v0*(0.029-0.033*v0))*shape.w;"
        "float coverage=saturate(shape.z+0.5-inner-distance*(1.0-correction));";
    if (kernel==IGGTRBSolid) {
        dispatch_once(&onceSolid,^{
            NSString *body=[NSString stringWithFormat:@"%s return u[1]*coverage;",coverage];
            solid=compileFragment(body.UTF8String,NO,YES);
        });
        return solid;
    }
    if (kernel==IGGTRBGradient) {
        // The two opaque stops contain cube roots of LMS. Interpolate in that
        // space, invert the Oklab transform and encode the SDR result as sRGB.
        dispatch_once(&onceGradient,^{
            NSString *body=[NSString stringWithFormat:@"%s"
                "float t0=saturate(in.uv.z); float3 lms=mix(u[1].xyz,u[2].xyz,t0);"
                "float3 v=lms*lms*lms;"
                "float r=dot(v,float3(4.07674166,-3.30771159,0.23096993));"
                "float g=dot(v,float3(-1.268438,2.6097574,-0.3413194));"
                "float b=dot(v,float3(-0.00419609,-0.70341861,1.7076147));"
                "float3 c=saturate(float3(r,g,b));"
                "float3 hi=1.055*pow(c,0.41666667)-0.055;"
                "float3 rgb=mix(12.92*c,hi,step(0.0031308,c));"
                "return float4(rgb,1.0)*coverage;",coverage];
            gradient=compileFragment(body.UTF8String,NO,YES);
        });
        return gradient;
    }
    return nil;
}

NSData *IGGTImageFragment(IGGTImageKernel kernel) {
    static NSData *alpha,*down,*filter,*up;
    static dispatch_once_t onceAlpha,onceDown,onceFilter,onceUp;
    if (kernel==IGGTImageClampAlpha) {
        dispatch_once(&onceAlpha,^{ alpha=compileFragment(
            "float4 c=t.sample(s,p); return min(c,c.w);",YES,NO); });
        return alpha;
    }
    if (kernel==IGGTImageDownX || kernel==IGGTImageDownY) {
        dispatch_once(&onceDown,^{ down=compileFragment(
            "float2 d=u[0].xy; float4 a=u[0];"
            "float4 r=(t.sample(s,p-d*0.5)+t.sample(s,p+d*0.5))*a.z;"
            "r+=(t.sample(s,p-d*1.5)+t.sample(s,p+d*1.5))*a.w;"
            "r+=(t.sample(s,p-d*2.5)+t.sample(s,p+d*2.5))*u[1].x; return r;",YES,YES); });
        return down;
    }
    if (kernel==IGGTImageFilterX || kernel==IGGTImageFilterY) {
        dispatch_once(&onceFilter,^{ filter=compileFragment(
            "float2 d=u[0].xy; float4 a=u[0]; float4 b=u[1];"
            "float4 r=t.sample(s,p)*a.z;"
            "r+=(t.sample(s,p-d)+t.sample(s,p+d))*a.w;"
            "r+=(t.sample(s,p-d*2.0)+t.sample(s,p+d*2.0))*b.x;"
            "r+=(t.sample(s,p-d*3.0)+t.sample(s,p+d*3.0))*b.y;"
            "r+=(t.sample(s,p-d*4.0)+t.sample(s,p+d*4.0))*b.z;"
            "r+=(t.sample(s,p-d*5.0)+t.sample(s,p+d*5.0))*b.w; return r;",YES,YES); });
        return filter;
    }
    if (kernel==IGGTImageUpX || kernel==IGGTImageUpY) {
        // At quarter-texel centers one of the two neighbors is the center.
        dispatch_once(&onceUp,^{ up=compileFragment(
            "float2 d=u[0].xy*0.5; float w=u[0].z;"
            "float4 r=t.sample(s,p)*(2.0*w-1.0);"
            "r+=(t.sample(s,p-d)+t.sample(s,p+d))*(1.0-w); return r;",YES,YES); });
        return up;
    }
    return nil;
}
