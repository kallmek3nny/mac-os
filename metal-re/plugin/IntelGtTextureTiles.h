// SPDX-License-Identifier: MIT
// Split a large clamp-to-edge image into disjoint destination scissors. Keep
// the original geometry so clipping, winding and blending remain GPU work.
#pragma once
#include "IntelGtRcsFullMetalABI.h"
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    uint32_t first, last; // inclusive output pixels
    uint32_t origin, size; // input texels including the filter border
} IGGTTileSpan;

typedef struct {
    IGGTTileSpan x[2], y[2];
    unsigned columns, rows;
} IGGTTileGrid;

static inline uint32_t iggtTexturePitch(uint32_t width) {
    return (width*4u+63u)&~63u;
}

static inline bool iggtFitsUpload(uint32_t width, uint32_t height) {
    return width && height && width<=IGGT_FULL_MAX_TEX_DIM && height<=IGGT_FULL_MAX_TEX_DIM &&
           height<=IGGT_FULL_TEX_BYTES/iggtTexturePitch(width);
}

// A linear interpolation of UV at a pixel center determines which half
// owns it. One extra texel on both sides keeps bilinear taps continuous.
static inline unsigned iggtTileAxis(IGGTTileSpan spans[2], uint32_t first, uint32_t last,
                                    uint32_t size, bool split, double slope, double bias) {
    if (!split) {
        spans[0]=(IGGTTileSpan){first,last,0,size};
        return 1;
    }
    const uint32_t mid=size/2;
    unsigned n=0;
    for (uint32_t i=first;i<=last;++i) {
        bool high=slope*(i+0.5)+bias>=mid;
        uint32_t origin=high ? mid-1 : 0;
        if (!n || spans[n-1].origin!=origin) {
            if (n==2) return 0;
            spans[n++]=(IGGTTileSpan){i,i,origin,high ? size-origin : mid+1};
        }
        spans[n-1].last=i;
    }
    return n;
}

static inline bool iggtPlanTiles(const struct IgGtFullDrawCmd *cmd,
    const struct IgGtRenderVertex3DBits *vertices, uint32_t width, uint32_t height,
    uint32_t texWidth, uint32_t texHeight, IGGTTileGrid *grid) {
    if (cmd->drawFlags!=IGGT_FULL_DRAW_USE_TEX || cmd->samplerAddrMode!=IGGT_ADDR_CLAMP ||
        (cmd->psMode!=IGGT_PS_MODE_TEXTURE_2D && cmd->psMode!=IGGT_PS_MODE_LIT_TEXTURE_2D) ||
        !texWidth || !texHeight || texWidth>IGGT_FULL_MAX_WIDTH || texHeight>IGGT_FULL_MAX_HEIGHT ||
        !width || !height || width>IGGT_FULL_MAX_WIDTH || height>IGGT_FULL_MAX_HEIGHT ||
        cmd->vertexCount<3 || cmd->vertexCount>IGGT_FULL_MAX_VERTICES) return false;
    const unsigned x0=cmd->scissorEnable ? cmd->scissorMinX : 0;
    const unsigned y0=cmd->scissorEnable ? cmd->scissorMinY : 0;
    const unsigned x1=cmd->scissorEnable ? cmd->scissorMaxX : width-1;
    const unsigned y1=cmd->scissorEnable ? cmd->scissorMaxY : height-1;
    if (x1>=width || x0>x1 || y1>=height || y0>y1) return false;
    const double ox=cmd->customViewport ? cmd->vpOriginX : 0;
    const double oy=cmd->customViewport ? cmd->vpOriginY : 0;
    const double w=cmd->customViewport ? cmd->vpWidth : width;
    const double h=cmd->customViewport ? cmd->vpHeight : height;
    float m[16];
    memcpy(m,cmd->vsMvpBits,sizeof(m));
    // Perspective and non-separable mappings need a different footprint.
    // Fit u(x),v(y) from the widest spans and verify every vertex before
    // committing the first tile, including independent triangles in a list.
    double lo[2]={INFINITY,INFINITY}, hi[2]={-INFINITY,-INFINITY};
    double left[2]={}, right[2]={}, slope[2]={}, bias[2]={}, commonW=0;
    for (unsigned pass=0;pass<2;++pass) {
        for (unsigned i=0;i<cmd->vertexCount;++i) {
            float v[8];
            memcpy(v,&vertices[i],sizeof(v));
            double clip[4]={};
            for (unsigned k=0;k<4;++k) for (unsigned j=0;j<4;++j)
                clip[k]+=(double)m[j*4+k]*v[j];
            if (!i) commonW=clip[3];
            if (!isfinite(commonW) || commonW<=0 || clip[3]!=commonW) return false;
            const double pos[]={ox+(1+clip[0]/commonW)*w*0.5,oy+(1-clip[1]/commonW)*h*0.5};
            const double uv[]={(double)v[4]*texWidth,(double)v[5]*texHeight};
            for (unsigned a=0;a<2;++a) {
                if (!isfinite(pos[a]) || !isfinite(uv[a]) || fabs(pos[a])>65536 || fabs(uv[a])>65536) return false;
                if (!pass) {
                    if (pos[a]<lo[a]) { lo[a]=pos[a]; left[a]=uv[a]; }
                    if (pos[a]>hi[a]) { hi[a]=pos[a]; right[a]=uv[a]; }
                } else if (fabs(uv[a]-(slope[a]*pos[a]+bias[a]))>0.01) return false;
            }
        }
        for (unsigned a=0;a<2;++a) {
            if (hi[a]-lo[a]<0.5) return false;
            slope[a]=(right[a]-left[a])/(hi[a]-lo[a]);
            bias[a]=left[a]-slope[a]*lo[a];
        }
    }
    const bool splitX=texWidth>IGGT_FULL_MAX_TEX_DIM;
    const bool splitY=!iggtFitsUpload(splitX ? (texWidth+1)/2+1 : texWidth,texHeight);
    grid->columns=iggtTileAxis(grid->x,x0,x1,texWidth,splitX,slope[0],bias[0]);
    grid->rows=iggtTileAxis(grid->y,y0,y1,texHeight,splitY,slope[1],bias[1]);
    for (unsigned r=0;r<grid->rows;++r) for (unsigned c=0;c<grid->columns;++c)
        if (!iggtFitsUpload(grid->x[c].size,grid->y[r].size)) return false;
    return grid->columns && grid->rows;
}
