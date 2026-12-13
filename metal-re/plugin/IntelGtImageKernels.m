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
static NSData *compileFilter(const char *body) {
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
    if (count==1 && fn->stage==IGGT_SHADER_STAGE_FRAGMENT && fn->usesTexture && fn->binaryBytes)
        data=[NSData dataWithBytes:fn->binary length:fn->binaryBytes];
    IGGTFreeCompiledFunctions(fn,count);
    return data;
}

NSData *IGGTImageFragment(IGGTImageKernel kernel) {
    static NSData *alpha,*down,*filter,*up;
    static dispatch_once_t onceAlpha,onceDown,onceFilter,onceUp;
    if (kernel==IGGTImageClampAlpha) {
        dispatch_once(&onceAlpha,^{ alpha=compileFilter(
            "float4 c=t.sample(s,p); return min(c,c.w);"); });
        return alpha;
    }
    if (kernel==IGGTImageDownX || kernel==IGGTImageDownY) {
        dispatch_once(&onceDown,^{ down=compileFilter(
            "float2 d=u[0].xy; float4 a=u[0];"
            "float4 r=(t.sample(s,p-d*0.5)+t.sample(s,p+d*0.5))*a.z;"
            "r+=(t.sample(s,p-d*1.5)+t.sample(s,p+d*1.5))*a.w;"
            "r+=(t.sample(s,p-d*2.5)+t.sample(s,p+d*2.5))*u[1].x; return r;"); });
        return down;
    }
    if (kernel==IGGTImageFilterX || kernel==IGGTImageFilterY) {
        dispatch_once(&onceFilter,^{ filter=compileFilter(
            "float2 d=u[0].xy; float4 a=u[0]; float4 b=u[1];"
            "float4 r=t.sample(s,p)*a.z;"
            "r+=(t.sample(s,p-d)+t.sample(s,p+d))*a.w;"
            "r+=(t.sample(s,p-d*2.0)+t.sample(s,p+d*2.0))*b.x;"
            "r+=(t.sample(s,p-d*3.0)+t.sample(s,p+d*3.0))*b.y;"
            "r+=(t.sample(s,p-d*4.0)+t.sample(s,p+d*4.0))*b.z;"
            "r+=(t.sample(s,p-d*5.0)+t.sample(s,p+d*5.0))*b.w; return r;"); });
        return filter;
    }
    if (kernel==IGGTImageUpX || kernel==IGGTImageUpY) {
        // At quarter-texel centers one of the two neighbors is the center.
        dispatch_once(&onceUp,^{ up=compileFilter(
            "float2 d=u[0].xy*0.5; float w=u[0].z;"
            "float4 r=t.sample(s,p)*(2.0*w-1.0);"
            "r+=(t.sample(s,p-d)+t.sample(s,p+d))*(1.0-w); return r;"); });
        return up;
    }
    return nil;
}
