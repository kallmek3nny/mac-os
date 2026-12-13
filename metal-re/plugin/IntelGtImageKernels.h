// SPDX-License-Identifier: MIT
#import <Metal/Metal.h>

typedef NS_ENUM(unsigned, IGGTImageKernel) {
    IGGTImageNone, IGGTImageCopy, IGGTImageClampRect, IGGTImageClampAlpha,
    // The six passes are ordered as encoded by MPSImage on Tahoe 25G342.
    IGGTImageDownY, IGGTImageDownX, IGGTImageFilterY, IGGTImageFilterX,
    IGGTImageUpX, IGGTImageUpY
};

typedef struct {
    float sx, sy, tx, ty; // source pixel coordinates from destination pixel coordinates
    float uniforms[8];    // normalized tap step and up to six symmetric weights
} IGGTImagePass;

BOOL IGGTIsCoreImageFunction(NSString *name, NSData *air);
typedef NS_ENUM(unsigned, IGGTRenderBoxKernel) {
    IGGTRBNone, IGGTRBPlane, IGGTRBSolid, IGGTRBGradient, IGGTRBMask
};
IGGTRenderBoxKernel IGGTRenderBoxShader(NSString *vs, NSData *vertex, NSString *ps, NSData *fragment,
                                        NSString *constants, BOOL blend, BOOL *continuous);
NSData *IGGTRenderBoxFragment(IGGTRenderBoxKernel kernel);
IGGTImageKernel IGGTBlurKernel(NSString *name, NSData *air, NSString *constants);
NSData *IGGTImageFragment(IGGTImageKernel kernel);
BOOL IGGTPlanBlur(IGGTImageKernel kernel, const void *bytes, NSUInteger length,
    NSUInteger width, NSUInteger height, IGGTImagePass *pass);
