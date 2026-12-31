// SPDX-License-Identifier: MIT
// Privileged, single-shot check of the clock on the 1920x1080 test panel.
// No file by default. An optional path receives only the clock/date crop.
#import <Foundation/Foundation.h>
#import <IOKit/IOKitLib.h>
#import <ImageIO/ImageIO.h>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>
#include <vector>

namespace {
constexpr unsigned panelWidth=1920, panelHeight=1080, pitch=panelWidth*4;
constexpr unsigned left=730, top=75, width=460, height=204;
static_assert(left+width<=panelWidth && top+height<=panelHeight,"clock bounds");
struct Reply {
    uint64_t address;
    uint32_t w,h,stride,bytes;
};
static_assert(sizeof(Reply)==24,"SCAP reply");

static bool lockedLogin(id sessions) {
    if (![sessions isKindOfClass:NSArray.class]) return false;
    unsigned logins=0;
    for (NSDictionary *session in sessions) {
        if (![session isKindOfClass:NSDictionary.class]) return false;
        if (![@YES isEqual:session[@"kCGSessionLoginDoneKey"]]) continue;
        if (![@YES isEqual:session[@"CGSSessionScreenIsLocked"]]) return false;
        ++logins;
    }
    return logins==1;
}

static bool locked() {
    io_registry_entry_t root=IORegistryGetRootEntry(kIOMainPortDefault);
    if (!root) return false;
    id sessions=CFBridgingRelease(IORegistryEntryCreateCFProperty(root,CFSTR("IOConsoleUsers"),kCFAllocatorDefault,0));
    IOObjectRelease(root);
    return lockedLogin(sessions);
}

static bool extract(const Reply &r,std::vector<uint32_t> &crop) {
    if (!r.address || (r.address&3u) || r.w!=panelWidth || r.h!=panelHeight ||
        r.stride!=pitch || r.bytes!=panelHeight*pitch || r.address>UINTPTR_MAX-r.bytes ||
        crop.size()!=width*height) return false;
    const auto *src=reinterpret_cast<const unsigned char *>(r.address);
    for (unsigned y=0;y<height;++y)
        std::memcpy(crop.data()+y*width,src+(y+top)*pitch+left*4u,width*4u);
    return true;
}

static unsigned bright(const std::vector<uint32_t> &crop) {
    unsigned n=0;
    for (uint32_t p:crop) n+=((p>>16)&255u)>246u && ((p>>8)&255u)>246u && (p&255u)>246u;
    return n;
}

static bool save(const std::vector<uint32_t> &crop,const char *path) {
    auto cs=CGColorSpaceCreateDeviceRGB();
    if (!cs) return false;
    auto provider=CGDataProviderCreateWithData(nullptr,crop.data(),crop.size()*4u,nullptr);
    auto image=provider ? CGImageCreate(width,height,8,32,width*4u,cs,
        CGBitmapInfo(kCGImageAlphaNoneSkipFirst)|CGBitmapInfo(kCGBitmapByteOrder32Little),
        provider,nullptr,false,kCGRenderingIntentDefault) : nullptr;
    if (provider) CGDataProviderRelease(provider);
    CGColorSpaceRelease(cs);
    if (!image) return false;
    NSMutableData *png=[NSMutableData data];
    auto dst=CGImageDestinationCreateWithData((__bridge CFMutableDataRef)png,CFSTR("public.png"),1,nullptr);
    if (dst) CGImageDestinationAddImage(dst,image,nullptr);
    const bool encoded=dst && CGImageDestinationFinalize(dst);
    if (dst) CFRelease(dst);
    CGImageRelease(image);
    if (!encoded || !png.length || !locked()) return false;
    const int fd=open(path,O_WRONLY|O_CREAT|O_EXCL|O_NOFOLLOW|O_CLOEXEC,0600);
    if (fd<0) return false;
    size_t offset=0;
    while (offset<png.length) {
        const auto written=write(fd,static_cast<const char *>(png.bytes)+offset,png.length-offset);
        if (written<0 && errno==EINTR) continue;
        if (written<=0) break;
        offset+=size_t(written);
    }
    return close(fd)==0 && offset==png.length;
}

static bool selfTest() {
    auto login=@{@"kCGSessionLoginDoneKey":@YES,@"CGSSessionScreenIsLocked":@YES};
    auto active=@{@"kCGSessionLoginDoneKey":@YES,@"CGSSessionScreenIsLocked":@NO};
    if (!lockedLogin(@[login]) || lockedLogin(@[active]) || lockedLogin(@[login,active]) ||
        lockedLogin(@[login,login]) || lockedLogin(@[@{@"kCGSessionLoginDoneKey":@YES}]) ||
        lockedLogin(nil) || lockedLogin(@[]) || lockedLogin(@[@1])) return false;
    std::vector<uint32_t> panel(panelWidth*panelHeight,0xffffffffu),crop(width*height);
    for (unsigned y=0;y<height;++y) for (unsigned x=0;x<width;++x)
        panel[(top+y)*panelWidth+left+x]=(y<<16)|x;
    Reply r={uintptr_t(panel.data()),panelWidth,panelHeight,pitch,pitch*panelHeight};
    if (!extract(r,crop) || bright(crop)) return false;
    for (unsigned y=0;y<height;++y) for (unsigned x=0;x<width;++x)
        if (crop[y*width+x]!=((y<<16)|x)) return false;
    crop[0]=0xfff6ffffu; crop[1]=0x00f7f7f7u;
    if (bright(crop)!=1) return false;
    --r.bytes; if (extract(r,crop)) return false;
    ++r.bytes; ++r.stride; if (extract(r,crop)) return false;
    --r.stride; r.address=UINTPTR_MAX-3u; if (extract(r,crop)) return false;
    r.address=0; return !extract(r,crop);
}
}

int main(int argc,char **argv) {
    @autoreleasepool {
        if (argc==2 && !std::strcmp(argv[1],"--self-test")) {
            if (!selfTest()) return 1;
            std::puts("Clock session, crop bounds, orientation and brightness controls passed"); return 0;
        }
        if (argc>2 || (argc==2 && argv[1][0]=='-')) return 1;
        if (geteuid()!=0 || !locked()) {
            std::fprintf(stderr,"Requires root and one locked login session\n"); return 2;
        }
        auto svc=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching("IntelGtNativeTest"));
        if (!svc) return 3;
        io_connect_t conn=IO_OBJECT_NULL;
        const auto kr=IOServiceOpen(svc,mach_task_self(),0x53434150u,&conn);
        IOObjectRelease(svc);
        if (kr!=KERN_SUCCESS || !conn) return 3;
        Reply r={}; size_t n=sizeof(r);
        std::vector<uint32_t> crop(width*height);
        const bool ok=IOConnectCallStructMethod(conn,0,nullptr,0,&r,&n)==KERN_SUCCESS &&
                      n==sizeof(r) && locked() && extract(r,crop);
        IOServiceClose(conn);
        if (!ok || !locked()) return 4;
        bool varied=false;
        for (uint32_t px:crop) if ((px^crop[0])&0xffffffu) { varied=true; break; }
        if (!varied) { std::fprintf(stderr,"Uniform crop; no usable clock sample\n"); return 6; }
        if (argc==2 && !save(crop,argv[1])) return 5;
        std::printf("Clock crop %ux%u: %u pixels above 246 in all RGB channels\n",width,height,bright(crop));
        return 0;
    }
}
