// SPDX-License-Identifier: MIT
#import "IntelGtMetalClear.h"

// A packed RenderBox draw becomes ordinary RCS vertices, fragment constants
// and, for glyphs, a single-channel texture with one rectangle per instance.
typedef struct {
    IGGTRenderVertex3D quad[4];
    float params[12];
} IGGTRenderBoxDraw;

BOOL IGGTPlanRenderBoxQuad(IGGTRenderBoxKernel kernel, const void *bytes, NSUInteger length,
    NSUInteger width, NSUInteger height, IGGTRenderBoxDraw *draw);
id<MTLTexture> IGGTPlanRenderBoxGlyphs(id<MTLDevice> device, const void *bytes, NSUInteger length,
    const void *instances, NSUInteger instanceBytes, NSUInteger count, const void *masks,
    NSUInteger maskBytes, IGGTRenderVertex3D *vertices, float params[12]);
