// SPDX-License-Identifier: MIT
#import "IntelGtRenderBox.h"
#include <math.h>
#include <string.h>

static BOOL readColor(const uint8_t *bytes, float color[4]) {
    __fp16 half[4];
    memcpy(half,bytes,sizeof(half));
    for (unsigned i=0;i<4;++i) {
        color[i]=half[i];
        if (!isfinite(color[i]) || color[i]<0 || color[i]>1) return NO;
    }
    return YES;
}

static void transform(IGGTRenderVertex3D *v, const float *m, float x, float y) {
    v->position[0]=m[0]*x+m[2]*y+m[4];
    v->position[1]=m[1]*x+m[3]*y+m[5];
    v->position[2]=0;
    v->position[3]=1;
}

BOOL IGGTPlanRenderBoxQuad(IGGTRenderBoxKernel kernel, const void *bytes, NSUInteger length,
    NSUInteger width, NSUInteger height, IGGTRenderBoxDraw *draw) {
    const BOOL plane=kernel==IGGTRBPlane, gradient=kernel==IGGTRBGradient;
    if ((!plane && !gradient && kernel!=IGGTRBSolid) || !bytes || !width || !height || !draw ||
        length<(plane ? 36u : gradient ? 140u : 92u)) return NO;
    const uint8_t *src=bytes;
    float m[6],ramp[6]={};
    memcpy(m,src,sizeof(m));
    for (unsigned i=0;i<6;++i) if (!isfinite(m[i])) return NO;
    *draw=(IGGTRenderBoxDraw){};
    float *p=draw->params;
    if (!plane) {
        // The axis-aligned quad includes a one-pixel pad on all four sides.
        // Equal corner radii and the padded aspect ratio are in pixels.
        float shape[17];
        memcpy(shape,src,sizeof(shape));
        if (m[1] || m[2] || m[0]<=0 || m[3]>=0 || !isfinite(shape[9]) || shape[9]<0 ||
            shape[10]!=shape[9] || shape[11]!=shape[9] || !isfinite(shape[16])) return NO;
        p[0]=m[0]*width*0.25f-1;
        p[1]=-m[3]*height*0.25f-1;
        p[2]=shape[9];
        if (p[0]<=0 || p[1]<=0 || p[2]>fminf(p[0],p[1])+0.001f ||
            fabsf((p[0]+1)/(p[1]+1)-shape[16])>0.001f) return NO;
    }
    if (gradient) {
        // The measured linear, two-stop layout has a unit opacity and a
        // single segment. Row 0 maps clip coordinates to the ramp parameter.
        uint16_t segment[2];
        memcpy(segment,src+136,sizeof(segment));
        memcpy(ramp,src+84,sizeof(ramp));
        for (unsigned i=0;i<6;++i) if (!isfinite(ramp[i])) return NO;
        if (segment[0]!=0x3c00 || segment[1]!=1 || !readColor(src+120,p+4) ||
            !readColor(src+128,p+8) || p[7]!=1 || p[11]!=1) return NO;
    } else if (!readColor(src+(plane ? 28 : 84),p+4)) return NO;
    for (unsigned i=0;i<4;++i) {
        // The strip shares the diagonal between IDs 0 and 2.
        const float x=(i^(i>>1))&1, y=i>>1;
        IGGTRenderVertex3D *v=&draw->quad[i];
        transform(v,m,x,y);
        if (plane) memcpy(v->attr0,p+4,sizeof(v->attr0));
        else {
            v->attr0[0]=(2*x-1)*(p[0]+1);
            v->attr0[1]=(2*y-1)*(p[1]+1);
            v->attr0[2]=ramp[0]*v->position[0]+ramp[2]*v->position[1]+ramp[4];
            v->attr0[3]=1;
        }
    }
    return YES;
}

typedef struct {
    int16_t x,y;
    uint16_t width,height;
    uint32_t offset,size;
} Glyph;

// Each instance addresses a tightly packed coverage mask in fragment slot 2.
// Pack the masks side by side. The GPU applies color, coverage and blending.
id<MTLTexture> IGGTPlanRenderBoxGlyphs(id<MTLDevice> device, const void *bytes, NSUInteger length,
    const void *instances, NSUInteger instanceBytes, NSUInteger count, const void *masks,
    NSUInteger maskBytes, IGGTRenderVertex3D *vertices, float params[12]) {
    if (!bytes || length<36 || !instances || !masks || !vertices || !params || !count ||
        count>instanceBytes/sizeof(Glyph) || count>IGGT_FULL_MAX_TEX_DIM) return nil;
    float m[6];
    memcpy(m,bytes,sizeof(m));
    if (!readColor((const uint8_t *)bytes+28,params)) return nil;
    NSUInteger width=0,height=0;
    NSData *snapshot=[NSData dataWithBytes:instances length:count*sizeof(Glyph)];
    const Glyph *glyph=snapshot.bytes;
    if (!glyph) return nil;
    for (NSUInteger i=0;i<count;++i) {
        Glyph g=glyph[i];
        if (!g.width || !g.height || g.width>IGGT_FULL_MAX_TEX_DIM-width || g.height>IGGT_FULL_MAX_TEX_DIM ||
            g.size!=(uint32_t)g.width*g.height || g.offset>maskBytes || g.size>maskBytes-g.offset) return nil;
        width+=g.width;
        height=MAX(height,g.height);
    }
    if (((width*4u+63u)&~63u)*height>IGGT_FULL_TEX_BYTES) return nil;
    MTLTextureDescriptor *d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR8Unorm
        width:width height:height mipmapped:NO];
    d.usage=MTLTextureUsageShaderRead;
    id<MTLTexture> atlas=IGGTNewClearTexture(device,d);
    NSMutableData *data=[NSMutableData dataWithLength:width*height];
    if (!atlas || !data) return nil;
    NSUInteger left=0;
    for (NSUInteger i=0;i<count;++i) {
        Glyph g=glyph[i];
        for (unsigned y=0;y<g.height;++y)
            memcpy((uint8_t *)data.mutableBytes+y*width+left,(const uint8_t *)masks+g.offset+y*g.width,g.width);
        const unsigned order[]={1,0,3,3,0,2};
        for (unsigned j=0;j<6;++j) {
            IGGTRenderVertex3D *v=&vertices[i*6+j];
            const float x=order[j]&1 ? g.width : 0, y=order[j]&2 ? g.height : 0;
            transform(v,m,g.x+x,g.y+y);
            v->attr0[0]=(left+x)/width;
            v->attr0[1]=y/height;
            v->attr0[2]=0;
            v->attr0[3]=1;
        }
        left+=g.width;
    }
    [atlas replaceRegion:MTLRegionMake2D(0,0,width,height) mipmapLevel:0 withBytes:data.bytes bytesPerRow:width];
    return atlas;
}
