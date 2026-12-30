// SPDX-License-Identifier: MIT
// Compare one WebKit snapshot with the same pixels split into 240 layers,
// clipped and translated by Core Animation on a real Metal target. Works in
// an SSH session without capturing other windows or touching the login screen.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <QuartzCore/QuartzCore.h>
#import <ImageIO/ImageIO.h>
#include <cstdio>
#include <vector>

int main(int argc,char **argv) {
    @autoreleasepool {
        if (argc!=2) return 2;
        constexpr unsigned w=920,h=600,row=30,rows=h/row,copies=12;
        NSURL *url=[NSURL fileURLWithPath:[NSString stringWithUTF8String:argv[1]]];
        auto src=CGImageSourceCreateWithURL((__bridge CFURLRef)url,nullptr);
        if (!src) return 2;
        auto image=CGImageSourceCreateImageAtIndex(src,0,nullptr);
        CFRelease(src);
        if (!image || CGImageGetWidth(image)!=w || CGImageGetHeight(image)!=h) {
            if (image) CGImageRelease(image);
            return 2;
        }
        id<MTLDevice> device=MTLCreateSystemDefaultDevice();
        auto queue=[device newCommandQueue];
        auto *td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:w height:h mipmapped:NO];
        td.storageMode=MTLStorageModeShared;
        td.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
        auto texture=[device newTextureWithDescriptor:td];
        if (!queue || !texture) { CGImageRelease(image); return 3; }
        auto *renderer=[CARenderer rendererWithMTLTexture:texture options:@{kCARendererMetalCommandQueue:queue}];
        auto *root=[CALayer layer];
        root.bounds=CGRectMake(0,0,w,h); root.position=CGPointMake(w/2,h/2);
        root.masksToBounds=YES; root.geometryFlipped=YES;
        auto *flat=[CALayer layer]; flat.frame=root.bounds; flat.contents=(__bridge id)image;
        [root addSublayer:flat]; renderer.layer=root; renderer.bounds=root.bounds;
        std::vector<uint32_t> original(w*h),actual(w*h);
        auto draw=[&](std::vector<uint32_t> &pixels) {
            [CATransaction flush];
            [renderer beginFrameAtTime:CACurrentMediaTime() timeStamp:nullptr];
            [renderer addUpdateRect:root.bounds]; [renderer render]; [renderer endFrame];
            auto cb=[queue commandBuffer]; [cb commit]; [cb waitUntilCompleted];
            if (cb.status!=MTLCommandBufferStatusCompleted) return false;
            [texture getBytes:pixels.data() bytesPerRow:w*4 fromRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0];
            return true;
        };
        if (!draw(original)) { CGImageRelease(image); return 4; }
        unsigned ink=0,paper=0;
        for (auto pixel:original) { ink+=((pixel>>16)&255u)<120u; paper+=((pixel>>16)&255u)>240u; }
        if (ink<5000 || paper<w*h/2) { CGImageRelease(image); return 5; }
        [CATransaction begin]; [CATransaction setDisableActions:YES]; [flat removeFromSuperlayer];
        auto *page=[CALayer layer]; page.frame=CGRectMake(0,0,w,h*copies); [root addSublayer:page];
        for (unsigned i=0;i<rows*copies;++i) {
            auto strip=CGImageCreateWithImageInRect(image,CGRectMake(0,(i%rows)*row,w,row));
            auto *layer=[CALayer layer]; layer.frame=CGRectMake(0,i*row,w,row);
            layer.contents=(__bridge id)strip; [page addSublayer:layer]; CGImageRelease(strip);
        }
        CGImageRelease(image); [CATransaction commit];
        unsigned failed=0;
        for (unsigned frame=0;frame<=rows*(copies-1u);++frame) @autoreleasepool {
            [CATransaction begin]; [CATransaction setDisableActions:YES];
            page.frame=CGRectMake(0,-CGFloat(frame*row),w,h*copies); [CATransaction commit];
            if (!draw(actual)) return 6;
            // Only complete repeats have the same viewport as the baseline.
            if (frame%rows) continue;
            unsigned different=0;
            for (size_t i=0;i<actual.size();++i) different+=original[i]!=actual[i];
            std::printf("scroll=%u pixels, mismatches=%u/%u\n",frame*row,different,w*h);
            failed+=different!=0;
        }
        return failed ? 7 : 0;
    }
}
