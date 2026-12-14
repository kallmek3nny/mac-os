// SPDX-License-Identifier: MIT
// Exercise an actual Core Image task, including its texture and dispatch setup.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <CoreImage/CoreImage.h>
#include <dlfcn.h>

static id<MTLDevice> deviceForTest(const char *path) {
    if (!path) return MTLCreateSystemDefaultDevice();
    void *handle=dlopen(path,RTLD_NOW|RTLD_LOCAL);
    if (!handle) { fprintf(stderr,"%s\n",dlerror()); return nil; }
    id<MTLDevice> (*make)(void)=dlsym(handle,"IGGTCreateOffscreenClearDevice");
    return make ? make() : nil;
}

static int check(id<MTLDevice> device, CIContext *context, id<MTLCommandQueue> queue,
                 CGColorSpaceRef space, unsigned w, unsigned h, unsigned mode) {
    NSMutableData *data=[NSMutableData dataWithLength:w*h*4];
    uint8_t *src=data.mutableBytes;
    for (unsigned y=0;y<h;++y) for (unsigned x=0;x<w;++x) {
        uint8_t *p=src+4*(y*w+x);
        p[0]=(uint8_t)(13*x+3*y);
        p[1]=(uint8_t)(x+5*y);
        p[2]=(uint8_t)(7*x+11*y);
        p[3]=255;
    }
    CIImage *input=[CIImage imageWithBitmapData:data bytesPerRow:w*4 size:CGSizeMake(w,h)
                                        format:kCIFormatRGBA8 colorSpace:space];
    if (!input) return 2;
    CGRect bounds=input.extent;
    if (mode==1) input=[input imageByApplyingTransform:CGAffineTransformMake(-1,0,0,1,w,0)];
    if (mode==2) bounds=CGRectMake(5,3,w-12,h-7);
    if (mode==3) {
        input=[input imageByApplyingTransform:CGAffineTransformMakeScale(2,2)];
        bounds=input.extent;
    }
    unsigned ow=(unsigned)bounds.size.width, oh=(unsigned)bounds.size.height;
    MTLTextureDescriptor *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
        width:ow height:oh mipmapped:NO];
    desc.usage=MTLTextureUsageShaderWrite|MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget;
    desc.storageMode=MTLStorageModeShared;
    id<MTLTexture> output=[device newTextureWithDescriptor:desc];
    id<MTLCommandBuffer> cmd=[queue commandBuffer];
    if (!output || !cmd) return 3;
    const MTLRegion region=MTLRegionMake2D(0,0,ow,oh);
    NSMutableData *result=[NSMutableData dataWithLength:ow*oh*4];
    memset(result.mutableBytes,0xa5,result.length);
    [output replaceRegion:region mipmapLevel:0 withBytes:result.bytes bytesPerRow:4*ow];
    [context render:input toMTLTexture:output commandBuffer:cmd bounds:bounds colorSpace:space];
    [cmd commit];
    [cmd waitUntilCompleted];
    if (mode==3) {
        if (cmd.status!=MTLCommandBufferStatusError || !cmd.error) return 6;
        memset(result.mutableBytes,0,result.length);
        [output getBytes:result.mutableBytes bytesPerRow:4*ow fromRegion:region mipmapLevel:0];
        for (NSUInteger i=0;i<result.length;++i) if (((const uint8_t *)result.bytes)[i]!=0xa5) return 7;
        printf("Core Image 2x scale rejected, destination preserved\n");
        return 0;
    }
    if (cmd.status!=MTLCommandBufferStatusCompleted || cmd.error) {
        fprintf(stderr,"Task %u status %lu %s\n",mode,(unsigned long)cmd.status,
                cmd.error.localizedDescription.UTF8String ?: "no error");
        return 4;
    }
    [output getBytes:result.mutableBytes bytesPerRow:4*ow fromRegion:region mipmapLevel:0];
    const uint8_t *got=result.bytes;
    unsigned errors=0;
    for (unsigned y=0;y<oh;++y) for (unsigned x=0;x<ow;++x) {
        unsigned sx=mode==1 ? w-1-x : x+(unsigned)bounds.origin.x;
        unsigned sy=h-1-y-(unsigned)bounds.origin.y;
        const uint8_t *want=src+4*(sy*w+sx), *p=got+4*(y*ow+x);
        if (memcmp(p,want,4)) {
            if (!errors) fprintf(stderr,"(%u,%u) got %u,%u,%u,%u expected %u,%u,%u,%u\n",
                x,y,p[0],p[1],p[2],p[3],want[0],want[1],want[2],want[3]);
            ++errors;
        }
    }
    printf("Core Image mode %u %ux%u exact pixels %u/%u\n",mode,ow,oh,ow*oh-errors,ow*oh);
    return errors ? 5 : 0;
}

// Compare every channel, including alpha, with an independent software context.
// The two backends use different Gaussian approximations and scratch precision.
static int checkBlur(CIContext *metal, CIContext *software, CGColorSpaceRef space,
                     unsigned w, unsigned h, BOOL translucent) {
    const NSUInteger length=w*h*4;
    NSMutableData *data=[NSMutableData dataWithLength:length];
    uint8_t *src=data.mutableBytes;
    for (unsigned y=0;y<h;++y) for (unsigned x=0;x<w;++x) {
        uint8_t *p=src+4*(y*w+x);
        p[3]=translucent ? ((x+2*y)%51<26 ? 64 : 235) : 255;
        p[0]=(x<w/2) ? p[3] : 0;
        p[1]=(y<h/3) ? p[3] : 0;
        p[2]=((x/13+y/17)%2) ? p[3] : 0;
    }
    CIImage *input=[CIImage imageWithBitmapData:data bytesPerRow:w*4 size:CGSizeMake(w,h)
                                         format:kCIFormatRGBA8 colorSpace:space];
    CIImage *blur=[[[input imageByClampingToExtent] imageByApplyingGaussianBlurWithSigma:4]
                    imageByCroppingToRect:input.extent];
    if (!input || !blur || !software) return 8;
    NSMutableData *reference=[NSMutableData dataWithLength:length], *output=[NSMutableData dataWithLength:length];
    memset(reference.mutableBytes,0xa5,length);
    [software render:blur toBitmap:reference.mutableBytes rowBytes:w*4 bounds:input.extent format:kCIFormatRGBA8 colorSpace:space];
    [metal render:blur toBitmap:output.mutableBytes rowBytes:w*4 bounds:input.extent format:kCIFormatRGBA8 colorSpace:space];
    const uint8_t *cpu=reference.bytes,*gpu=output.bytes;
    unsigned peak=0,total=0;
    for (NSUInteger i=0;i<length;++i) {
        const unsigned e=(unsigned)abs(gpu[i]-cpu[i]);
        if (e>peak) peak=e;
        total+=e;
        if (i%4!=3 && gpu[i]>gpu[i|3]) return 9;
    }
    printf("Gaussian sigma 4 %ux%u alpha=%d compared %lu channels, max %u, mean %.3f\n",
           w,h,translucent,(unsigned long)length,peak,(double)total/length);
    if (!memcmp(src,cpu,length) || !memcmp(src,gpu,length) || peak>8 || total>2*length) return 10;
    return 0;
}

int main(int argc, const char **argv) {
    @autoreleasepool {
        setbuf(stdout,NULL);
        if (argc>2) return 64;
        id<MTLDevice> device=deviceForTest(argc==2 ? argv[1] : NULL);
        id<MTLCommandQueue> queue=[device newCommandQueue];
        if (!queue || ![device.name containsString:@"IntelGt"]) return 1;
        CIContext *ctx=[CIContext contextWithMTLDevice:device options:@{
            kCIContextWorkingColorSpace:NSNull.null, kCIContextWorkingFormat:@(kCIFormatRGBA8)}];
        if (!ctx) return 1;
        CGColorSpaceRef space=CGColorSpaceCreateDeviceRGB();
        int result=0;
        CIContext *software=[CIContext contextWithOptions:@{kCIContextUseSoftwareRenderer:@YES,
            kCIContextWorkingColorSpace:NSNull.null,kCIContextWorkingFormat:@(kCIFormatRGBA8)}];
        for (unsigned i=0;i<5;++i) @autoreleasepool {
            int rc=check(device,ctx,queue,space,97,65,i%4);
            if (rc) result=rc;
        }
        for (unsigned i=0;i<3;++i) @autoreleasepool {
            int rc=check(device,ctx,queue,space,1920,1080,i);
            if (rc) result=rc;
        }
        for (unsigned i=0;i<2;++i) @autoreleasepool {
            int rc=checkBlur(ctx,software,space,96+i,64+i,i!=0);
            if (rc) result=rc;
        }
        CGColorSpaceRelease(space);
        return result;
    }
}
