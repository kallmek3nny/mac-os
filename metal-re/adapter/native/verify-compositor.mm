// SPDX-License-Identifier: MIT
// Standalone native test. Run in the logged-in GUI session on the target.
// clang++ -std=c++17 -fobjc-arc verify-compositor.mm -framework AppKit -framework QuartzCore -framework WebKit -framework IOKit -framework Metal -framework MapKit -framework CoreLocation -o verify-compositor
#import <AppKit/AppKit.h>
#import <IOKit/IOKitLib.h>
#import <Metal/Metal.h>
#import <MapKit/MapKit.h>
#import <QuartzCore/QuartzCore.h>
#import <WebKit/WebKit.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <vector>
#include "verify-glyph-rows.hpp"

static void pump(double seconds) {
    [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:seconds]];
}

static int64_t count(io_service_t service, CFStringRef key) {
    NSNumber *n = CFBridgingRelease(IORegistryEntryCreateCFProperty(service, key, nullptr, 0));
    return n ? n.longLongValue : -1;
}

// Sample actual presentation counters during an ordinary display wake. This
// can run over SSH without creating a GUI window or changing the lock state.
static int observeWake(io_service_t service,double minFps,bool holdDisplay,bool minute) {
    const auto startFrames=count(service,CFSTR("NativeDisplayPipePresented"));
    const auto startFlips=count(service,CFSTR("NativeDisplayPipeFlips"));
    const auto failures=count(service,CFSTR("NativeExecFails"));
    if (startFrames<0 || startFlips<0 || failures<0) return 1;
    NSTask *task=[NSTask new];
    task.executableURL=[NSURL fileURLWithPath:@"/usr/bin/caffeinate"];
    // Keep the original short wake for comparisons. The sustained variant
    // holds a display assertion until after the measured interval, without
    // changing sleep preferences or switching login sessions.
    task.arguments=holdDisplay ? @[@"-d",@"-u",@"-t",(minute ? @"61" : @"6")] : @[@"-u",@"-t",@"3"];
    const double duration=minute ? 60.0 : 5.5;
    int64_t bins[6]={};
    std::vector<double> intervals;
    int64_t coalesced=0;
    const double start=CACurrentMediaTime();
    double firstTime=0,previousTime=0;
    int64_t previous=startFrames;
    if (![task launchAndReturnError:nil]) return 2;
    while (CACurrentMediaTime()-start<duration) {
        @autoreleasepool {
            const auto current=count(service,CFSTR("NativeDisplayPipePresented"));
            if (current<previous) {
                if (task.running) [task terminate];
                [task waitUntilExit];
                return 1;
            }
            if (current>previous) {
                const double now=CACurrentMediaTime();
                if (minute) bins[std::min(size_t(5),size_t((now-start)/10.0))]+=current-previous;
                if (!firstTime) firstTime=now;
                if (previousTime && current==previous+1) intervals.push_back((now-previousTime)*1000.0);
                if (current>previous+1) coalesced+=current-previous-1;
                previous=current;
                previousTime=now;
            }
            usleep(2000);
        }
    }
    const double elapsed=CACurrentMediaTime()-start;
    const auto flips=count(service,CFSTR("NativeDisplayPipeFlips"))-startFlips;
    const auto errors=count(service,CFSTR("NativeExecFails"))-failures;
    std::printf("Wake %.3fs: presented=%lld flips=%lld execution failures=%lld\n",
                elapsed,previous-startFrames,flips,errors);
    if (firstTime) {
        std::printf("Display hold=%d first frame=%.2f ms end gap=%.2f ms active span=%.2f ms\n",
                    int(holdDisplay),(firstTime-start)*1000.0,(start+elapsed-previousTime)*1000.0,
                    (previousTime-firstTime)*1000.0);
    }
    [task waitUntilExit];
    if (task.terminationStatus) return 2;
    if (minute) for (size_t i=0;i<6u;++i)
        std::printf("Window %zu..%zu s: %lld presentations, %.2f/s\n",10*i,10*(i+1),bins[i],bins[i]/10.0);
    if (intervals.empty()) return 4;
    std::sort(intervals.begin(),intervals.end());
    const size_t n=intervals.size();
    std::printf("Observed intervals=%zu median=%.2f ms p90=%.2f ms\n",n,
                (intervals[(n-1)/2]+intervals[n/2])/2,intervals[9*n/10]);
    const double fps=double(previous-startFrames)/elapsed;
    std::printf("Presentation rate=%.2f/s slowest observed single interval=%.2f ms coalesced=%lld\n",
                fps,intervals.back(),coalesced);
    if (errors || flips<previous-startFrames) return 8;
    if (fps<minFps) {
        std::fprintf(stderr,"Wake rate fell below %.2f/s\n",minFps);
        return 9;
    }
    return 0;
}

static bool saveImage(NSImage *image,NSString *path) {
    if (!image || !path) return false;
    CGImageRef cg=[image CGImageForProposedRect:nullptr context:nil hints:nil];
    if (!cg) return false;
    NSBitmapImageRep *bitmap=[[NSBitmapImageRep alloc] initWithCGImage:cg];
    NSData *data=[bitmap representationUsingType:NSBitmapImageFileTypePNG properties:@{}];
    NSError *err=nil;
    if (![data writeToFile:path options:NSDataWritingWithoutOverwriting error:&err]) {
        NSLog(@"Snapshot write failed: %@",err); return false;
    }
    std::printf("Snapshot: %zux%zu\n",CGImageGetWidth(cg),CGImageGetHeight(cg));
    return true;
}

// Compare two independent paths in WebKit: scroll a page of transformed
// text strips, then lay out the same rows flat at the exact same offsets.
// Include reversals, single-pixel steps, tile boundaries and a long jump.
static int checkWebFrames(WKWebView *view) {
    constexpr unsigned width=920,height=600;
    static_assert(width==WebGlyphRows::width && height==WebGlyphRows::height);
    const unsigned offsets[]={0,1,29,30,31,255,256,511,512,513,1024,4199,4200,971,47,0};
    constexpr size_t count=sizeof(offsets)/sizeof(offsets[0]);
    std::vector<std::vector<uint32_t>> reference(count);
    std::vector<uint32_t> frame(width*height);
    unsigned bad=0,checkedRows=0;
    const double deadline=CACurrentMediaTime()+45.0;
    for (unsigned pass=0;pass<2;++pass) {
        NSString *style=pass ? @"transform:translateZ(0);" : @"";
        NSString *markup=[NSString stringWithFormat:@"(()=>{window.scrollTo(0,0);"
            "document.body.innerHTML=`<main style='overflow:hidden;contain:paint'>${Array.from({length:240},(_,i)=>"
            "`<div style='%@height:30px;line-height:30px;font-size:${13+i%%7}px;overflow:hidden;white-space:nowrap;"
            "padding-left:28px;color:${i%%2?'#074383':'#152451'}'>${i+1}. Office, affinity, 0123456789 — café / Ångström / Ελληνικά / 日本語</div>`"
            ").join('')}</main>`;return document.body.scrollHeight;})()",style];
        auto run=[&](NSString *script,unsigned expected) {
            __block bool finished=false,ok=false;
            [view evaluateJavaScript:script completionHandler:^(id value,NSError *error) {
                ok=!error && [value isKindOfClass:NSNumber.class] && [value unsignedIntValue]==expected;
                if (!ok) NSLog(@"Layout result %@, expected %u: %@",value,expected,error);
                finished=true;
            }];
            while (!finished && CACurrentMediaTime()<deadline) pump(.01);
            return finished && ok;
        };
        if (!run(markup,WebGlyphRows::lines*WebGlyphRows::line)) return 3;
        // Measure the existing text nodes without inserting spans that could
        // change shaping, line wrapping or compositing. Scroll changes only Y.
        NSString *measure=@"(()=>{const a=[],r=document.createRange();"
            "for(const d of document.querySelectorAll('main > div')){const n=d.firstChild;"
            "for(const w of ['Office','affinity','0123456789','café','Ångström','Ελληνικά','日本語']){"
            "const i=n.data.indexOf(w);if(i<0)throw Error('missing text');"
            "r.setStart(n,i);r.setEnd(n,i+w.length);const b=r.getBoundingClientRect();"
            "a.push(Math.floor(b.left),Math.ceil(b.right));}}return a;})()";
        __block NSArray *edges=nil;
        __block bool measured=false;
        [view evaluateJavaScript:measure completionHandler:^(id value,NSError *error) {
            if (error) NSLog(@"WebKit text geometry: %@",error);
            if (!error && [value isKindOfClass:NSArray.class]) edges=value;
            measured=true;
        }];
        while (!measured && CACurrentMediaTime()<deadline) pump(.01);
        std::vector<WebGlyphRows::Span> bounds(WebGlyphRows::lines*WebGlyphRows::runs);
        if (!measured || edges.count!=2u*bounds.size()) return 3;
        for (size_t k=0;k<bounds.size();++k) {
            id left=edges[k*2u],right=edges[k*2u+1u];
            if (![left isKindOfClass:NSNumber.class] || ![right isKindOfClass:NSNumber.class]) return 3;
            bounds[k]={[left unsignedIntValue],[right unsignedIntValue]};
        }
        for (size_t i=0;i<count;++i) @autoreleasepool {
            NSString *scroll=[NSString stringWithFormat:@"window.scrollTo(0,%u);window.scrollY",offsets[i]];
            if (!run(scroll,offsets[i])) return 5;
            WKSnapshotConfiguration *cfg=[WKSnapshotConfiguration new];
            cfg.afterScreenUpdates=YES;
            __block NSImage *image=nil; __block bool done=false;
            [view takeSnapshotWithConfiguration:cfg completionHandler:^(NSImage *result,NSError *error) {
                if (error) NSLog(@"Web frame: %@",error);
                image=result; done=true;
            }];
            while (!done && CACurrentMediaTime()<deadline) pump(.01);
            CGImageRef cg=[image CGImageForProposedRect:nullptr context:nil hints:nil];
            if (!done || !cg || CGImageGetWidth(cg)!=width || CGImageGetHeight(cg)!=height) return 6;
            auto space=CGColorSpaceCreateDeviceRGB();
            auto ctx=CGBitmapContextCreate(frame.data(),width,height,8,width*4u,space,
                CGBitmapInfo(kCGImageAlphaPremultipliedFirst)|CGBitmapInfo(kCGBitmapByteOrder32Little));
            CGColorSpaceRelease(space);
            if (!ctx) return 6;
            CGContextSetBlendMode(ctx,kCGBlendModeCopy);
            CGContextDrawImage(ctx,CGRectMake(0,0,width,height),cg);
            CGContextRelease(ctx);
            // Pixel agreement alone also accepts a line absent from both images.
            const auto rows=WebGlyphRows::check(frame.data(),frame.size(),offsets[i],bounds.data(),bounds.size());
            if (!rows.ok()) {
                std::fprintf(stderr,"WebKit %s y=%u: %u missing or damaged rows, first line %u run %u\n",
                             pass ? "composited" : "flat",offsets[i],rows.missing,rows.firstMissing,rows.firstRun);
                return 7;
            }
            checkedRows+=rows.checked;
            if (!pass) {
                unsigned ink=0,paper=0;
                for (auto px:frame) { ink+=((px>>16)&255u)<120u; paper+=((px>>16)&255u)>240u; }
                if (ink<5000u || paper<width*height/2u || (i && frame==reference[i-1]) ||
                    (i+1==count && frame!=reference[0])) return 7;
                reference[i]=frame;
            } else {
                unsigned wrong=0;
                for (size_t p=0;p<frame.size();++p) wrong+=frame[p]!=reference[i][p];
                std::printf("WebKit y=%u different=%u/%u\n",offsets[i],wrong,width*height);
                bad+=wrong!=0u;
            }
        }
    }
    std::printf("WebKit: %u complete text rows checked across both paths\n",checkedRows);
    std::printf("WebKit: %zu snapshot pairs, %zu pixels, %u incorrect frames\n",count,count*width*height,bad);
    return bad ? 7 : 0;
}

static int webAndGlass(NSWindow *window, const char *mode, NSString *path) {
    const bool scroll=std::strcmp(mode,"--web")!=0;
    const bool flat=!std::strcmp(mode,"--scroll-flat");
    const bool jump=!std::strcmp(mode,"--scroll-jump");
    const bool settle=!std::strcmp(mode,"--scroll-settle");
    const bool noGlass=!std::strcmp(mode,"--scroll-bare");
    const bool unclipped=!std::strcmp(mode,"--scroll-unclipped");
    WKWebViewConfiguration *config = [WKWebViewConfiguration new];
    config.websiteDataStore = [WKWebsiteDataStore nonPersistentDataStore];
    WKWebView *web = [[WKWebView alloc] initWithFrame:window.contentView.bounds configuration:config];
    [window.contentView addSubview:web];
    [web loadHTMLString:@"<!doctype html><meta charset=utf-8><style>"
        "body{background:#fff;color:#152451;font:18px -apple-system;margin:0}"
        "header{background:repeating-linear-gradient(110deg,#227ae4 0 40px,#ffb233 40px 80px,#cb5471 80px 120px);height:128px}"
        "section{padding:18px 32px}h2{margin:0 0 10px}p{margin:12px 0}"
        ".gpu{transform:translate3d(.5px,0,0);background:#122040;color:white;padding:14px}"
        "canvas{display:block}article{font-size:14px;line-height:24px;columns:2}"
        "</style><header></header><section><h2>Metal text and compositing</h2>"
        "<p>Normal: 0123456789 • café • Aa Bb Qq • ABCDEFGHIJKLMNOPQRSTUVWXYZ</p>"
        "<p class=gpu>Composited: 0123456789 <b>bold</b> <i>italic</i> — ffi / fl / fi — www.example.test</p>"
        "<canvas width=800 height=44></canvas><article></article></section>"
        "<script>const c=document.querySelector('canvas').getContext('2d');"
        "c.fillStyle='#00523f';c.font='23px system-ui';c.fillText('Canvas 0123456789 • QuartzCore • colored glyphs',0,30);"
        "document.querySelector('article').innerHTML=Array.from({length:16},(_,i)=>`Row ${i+1}: The quick brown fox jumps 12345.<br>`).join('');"
        "document.title='ready'</script>" baseURL:nil];
    Class glass = NSClassFromString(@"NSGlassEffectView");
    if (!glass) return 2;
    for (int i=0;!noGlass && i<2;++i) {
        NSView *pane=[[glass alloc] initWithFrame:NSMakeRect(34+i*442,502,410,84)];
        pane.appearance=[NSAppearance appearanceNamed:i ? NSAppearanceNameDarkAqua : NSAppearanceNameAqua];
        [pane setValue:@30 forKey:@"cornerRadius"];
        [window.contentView addSubview:pane];
    }
    const double end=CACurrentMediaTime()+10.0;
    while (![web.title isEqualToString:@"ready"] && CACurrentMediaTime()<end) pump(0.05);
    if (![web.title isEqualToString:@"ready"]) return 3;
    if (!std::strcmp(mode,"--web-frames")) return checkWebFrames(web);
    if (scroll) {
        NSString *script=@"const a=document.querySelector('article');a.style.cssText='columns:auto;contain:paint;overflow:hidden';"
           "a.innerHTML=Array.from({length:240},(_,i)=>`<div style='position:relative;transform:translateZ(0);overflow:hidden;"
           "white-space:nowrap;line-height:30px;color:${i%2?'#074383':'#152451'};font-size:${13+i%7}px'>"
           "${i+1}. The quick brown fox: office, affinity, 0123456789 — café / Ångström / Ελληνικά / 日本語</div>`).join('');"
           "const t0=performance.now();function step(){let u=Math.min(1,(performance.now()-t0)/3200);"
           "scrollTo(0,Math.round(u*4200));if(u<1)setTimeout(step,25);else document.title=scrollY>4000?'scrolled':'short'};"
           "step();void 0";
        if (flat) script=[script stringByReplacingOccurrencesOfString:@"transform:translateZ(0);" withString:@""];
        if (unclipped) script=[script stringByReplacingOccurrencesOfString:@"contain:paint;overflow:hidden" withString:@""];
        if (jump) script=[script stringByReplacingOccurrencesOfString:@"performance.now()-t0" withString:@"3200"];
        [web evaluateJavaScript:script completionHandler:^(id, NSError *error){ if (error) NSLog(@"Scroll script: %@",error); }];
        const double deadline=CACurrentMediaTime()+9.0;
        while (![web.title isEqualToString:@"scrolled"] && CACurrentMediaTime()<deadline) pump(0.05);
        if (![web.title isEqualToString:@"scrolled"]) { NSLog(@"Scroll stopped: %@",web.title); return 5; }
    }
    pump(1.0);
    if (path) {
        // Capture the test page from WebKit itself when the desktop is locked.
        // Sibling glass views and the final WindowServer composition are excluded.
        __block NSImage *result=nil;
        __block bool done=false;
        [web takeSnapshotWithConfiguration:nil completionHandler:^(NSImage *image,NSError *error) {
            if (error) NSLog(@"WebKit snapshot: %@",error);
            result=image; done=true;
        }];
        const double until=CACurrentMediaTime()+8.0;
        while (!done && CACurrentMediaTime()<until) pump(0.03);
        if (!saveImage(result,path)) return 6;
    }
    std::puts("WebKit document ready; inspect scanout at x=500 y=240 w=920 h=600");
    std::fflush(stdout);
    pump(4.0);
    if (settle) {
        std::puts("Scroll settled"); std::fflush(stdout);
        pump(1.0);
        [web evaluateJavaScript:@"document.body.style.backgroundColor='#e4f8fd';scrollBy(0,1);void 0" completionHandler:nil];
        pump(2.0);
        std::puts("Scroll repainted"); std::fflush(stdout);
        pump(2.0);
    }
    return 0;
}

// MKMapView can be occluded on a locked desktop. Use the public snapshotter
// separately, so a successful offscreen result cannot satisfy the pan test.
static MKMapSnapshot *mapAt(CLLocationCoordinate2D center) {
    MKMapSnapshotOptions *options=[MKMapSnapshotOptions new];
    options.region=MKCoordinateRegionMakeWithDistance(center,5000,5000);
    options.size=NSMakeSize(920,600);
    MKMapSnapshotter *snapshotter=[[MKMapSnapshotter alloc] initWithOptions:options];
    __block MKMapSnapshot *result=nil;
    __block bool done=false;
    [snapshotter startWithCompletionHandler:^(MKMapSnapshot *snapshot,NSError *error) {
        if (error) NSLog(@"Map snapshot: %@",error);
        if (!error) result=snapshot;
        done=true;
    }];
    const double deadline=CACurrentMediaTime()+20.0;
    while (!done && CACurrentMediaTime()<deadline) pump(0.03);
    if (!done) [snapshotter cancel];
    return done ? result : nil;
}

static int mapSnapshot(NSString *path) {
    if (!path) return 1;
    return saveImage(mapAt(CLLocationCoordinate2DMake(37.7749,-122.4194)).image,path) ? 0 : 6;
}

namespace {
constexpr int mapW=920,mapH=600;
using MapPixels=std::vector<uint32_t>;

// Compare the overlapping part of two maps at a fixed scale. Project a fixed
// geographic point to obtain the expected shift independently of the pixels.
// Exclude the margins containing the attribution and scale. Allow label changes.
static bool mapMoved(const MapPixels &before,const MapPixels &after,int dx,bool report) {
    if (before.size()!=mapW*mapH || after.size()!=before.size() ||
        dx < -mapW/3 || dx > mapW/3 || (dx>-16 && dx<16)) return false;
    auto distance=[](uint32_t a,uint32_t b) {
        int sum=0;
        for (unsigned s=0;s<24;s+=8) sum+=std::abs(int((a>>s)&255u)-int((b>>s)&255u));
        return sum;
    };
    const int left=32+std::max(0,-dx),right=mapW-32-std::max(0,dx);
    unsigned good=0;
    for (int band=0;band<4;++band) {
        int fixed=0,shifted=0,changed=0;
        for (int y=44+band*128;y<44+(band+1)*128;++y) {
            for (int x=left;x<right;++x) {
                const int i=y*mapW+x;
                const int delta=distance(before[i],after[i]);
                fixed+=delta;
                shifted+=distance(before[i],after[i+dx]);
                changed+=delta>24;
            }
        }
        const int pixels=(right-left)*128;
        if (report) std::printf("Map band %d shift %+d: changed %d/%d, mean RGB error fixed %.2f aligned %.2f\n",
                              band,dx,changed,pixels,double(fixed)/(3*pixels),double(shifted)/(3*pixels));
        if (changed*20>pixels && shifted*4<fixed*3 && shifted<3*12*pixels) ++good;
    }
    return good==4;
}

static bool mapControls() {
    MapPixels a(mapW*mapH),b(a.size()),empty(a.size());
    for (int y=0;y<mapH;++y) for (int x=0;x<mapW;++x) {
        const int i=y*mapW+x;
        a[i]=uint32_t(x*73+y*11)*0x010101u;
        if (x>=48) b[i-48]=a[i];
    }
    if (!mapMoved(a,b,-48,false) || !mapMoved(b,a,48,false) || mapMoved(a,b,48,false) ||
        mapMoved(a,a,-48,false) || mapMoved(empty,empty,48,false) || mapMoved(a,b,0,false)) return false;
    std::fill(b.begin()+mapW*172,b.begin()+mapW*300,0u);
    return !mapMoved(a,b,-48,false);
}

static int mapFrames() {
    if (!mapControls()) return 1;
    const auto origin=CLLocationCoordinate2DMake(37.7749,-122.4194);
    MapPixels last,frame(mapW*mapH);
    double lastX=0;
    unsigned comparisons=0;
    for (double offset : {0.0,0.005,0.010,0.005,0.0}) @autoreleasepool {
        MKMapSnapshot *snapshot=mapAt(CLLocationCoordinate2DMake(origin.latitude,origin.longitude+offset));
        NSImage *image=snapshot.image;
        CGImageRef cg=[image CGImageForProposedRect:nullptr context:nil hints:nil];
        if (!cg || image.size.width!=mapW || image.size.height!=mapH) return 6;
        const double x=[snapshot pointForCoordinate:origin].x;
        if (!std::isfinite(x) || x<0 || x>mapW) return 6;
        auto space=CGColorSpaceCreateDeviceRGB();
        auto ctx=CGBitmapContextCreate(frame.data(),mapW,mapH,8,mapW*4u,space,
            CGBitmapInfo(kCGImageAlphaPremultipliedFirst)|CGBitmapInfo(kCGBitmapByteOrder32Little));
        CGColorSpaceRelease(space);
        if (!ctx) return 6;
        CGContextSetBlendMode(ctx,kCGBlendModeCopy);
        CGContextDrawImage(ctx,CGRectMake(0,0,mapW,mapH),cg);
        CGContextRelease(ctx);
        if (!last.empty()) {
            const int dx=int(std::lround(x-lastX));
            if ((comparisons<2 ? dx>=0 : dx<=0) || !mapMoved(last,frame,dx,true)) return 7;
            ++comparisons;
        }
        last=frame;
        lastX=x;
    }
    std::printf("MapKit snapshots: %u projected translations, %u aligned image bands\n",comparisons,comparisons*4);
    return comparisons==4 ? 0 : 7;
}

static bool visibleLogin(NSWindow *window) {
    if (!window.visible || !(window.occlusionState & NSWindowOcclusionStateVisible)) return false;
    auto root=IORegistryGetRootEntry(kIOMainPortDefault);
    if (!root) return false;
    id sessions=CFBridgingRelease(IORegistryEntryCreateCFProperty(root,CFSTR("IOConsoleUsers"),nullptr,0));
    IOObjectRelease(root);
    if (![sessions isKindOfClass:NSArray.class]) return false;
    unsigned active=0;
    for (NSDictionary *s in sessions) {
        if (![s isKindOfClass:NSDictionary.class]) return false;
        if (![s[@"kCGSessionLoginDoneKey"] boolValue]) continue;
        if ([s[@"CGSSessionScreenIsLocked"] boolValue]) return false;
        ++active;
    }
    return active==1;
}
}

@interface MapRenderObserver : NSObject <MKMapViewDelegate>
@property(nonatomic) unsigned renders;
@end
@implementation MapRenderObserver
- (void)mapViewDidFinishRenderingMap:(MKMapView *)view fullyRendered:(BOOL)complete {
    (void)view;
    if (complete) ++_renders;
}
@end

static int panMap(NSWindow *window, io_service_t service) {
    pump(.15);
    if (!visibleLogin(window)) {
        std::fprintf(stderr,"MapKit pan unavailable: requires a visible window on an unlocked desktop\n");
        return 7;
    }
    MKMapView *map=[[MKMapView alloc] initWithFrame:window.contentView.bounds];
    MapRenderObserver *observer=[MapRenderObserver new];
    map.delegate=observer;
    [window.contentView addSubview:map];
    const CLLocationCoordinate2D start=CLLocationCoordinate2DMake(37.7749,-122.4194);
    [map setRegion:MKCoordinateRegionMakeWithDistance(start,5000,5000) animated:NO];
    pump(3.0);
    const auto p=count(service,CFSTR("NativeDisplayPipePresented"));
    const auto r=count(service,CFSTR("NativeRender3DPasses"));
    const double t=CACurrentMediaTime();
    unsigned updates=0;
    const unsigned firstRender=observer.renders;
    double east=start.longitude;
    for (double dt=0;dt<6.0;dt=CACurrentMediaTime()-t) {
        if (!window.visible || !(window.occlusionState & NSWindowOcclusionStateVisible) ||
            (updates%30u==0 && !visibleLogin(window))) return 7;
        const double offset=dt<3.0 ? dt : 6.0-dt;
        [map setCenterCoordinate:CLLocationCoordinate2DMake(start.latitude+0.002*offset,start.longitude+0.005*offset) animated:NO];
        ++updates;
        pump(1./60.);
        east=std::max(east,map.centerCoordinate.longitude);
    }
    const double elapsed=CACurrentMediaTime()-t;
    const auto frames=count(service,CFSTR("NativeDisplayPipePresented"))-p;
    const auto passes=count(service,CFSTR("NativeRender3DPasses"))-r;
    std::printf("MapKit %.3fs: requested=%u display presentations=%lld render passes=%lld\n",elapsed,updates,frames,passes);
    std::fflush(stdout);
    pump(3.0);
    const unsigned rendered=observer.renders-firstRender;
    std::printf("Map view: %u complete renders, eastward travel %.5f degrees, return error %.5f\n",
                rendered,east-start.longitude,std::abs(map.centerCoordinate.longitude-start.longitude));
    return visibleLogin(window) && rendered && east-start.longitude>0.010 &&
           std::abs(map.centerCoordinate.longitude-start.longitude)<0.002 &&
           p>=0 && r>=0 && frames>0 && passes>0 ? 0 : 7;
}

static int motion(NSWindow *window, io_service_t service) {
    CALayer *dot = [CALayer layer];
    dot.frame=CGRectMake(20,150,80,80);
    dot.cornerRadius=40;
    dot.backgroundColor=NSColor.systemGreenColor.CGColor;
    [window.contentView.layer addSublayer:dot];
    CABasicAnimation *move=[CABasicAnimation animationWithKeyPath:@"position.x"];
    move.fromValue=@60;
    move.toValue=@540;
    move.duration=0.5;
    move.autoreverses=YES;
    move.repeatCount=HUGE_VALF;
    [dot addAnimation:move forKey:@"move"];
    [CATransaction flush];
    pump(1.0);
    // Measure a sustained interval; the pass count is sampled less often than the display counters.
    int64_t p=count(service,CFSTR("NativeDisplayPipePresented"));
    int64_t f=count(service,CFSTR("NativeDisplayPipeFlips"));
    int64_t r=count(service,CFSTR("NativeRender3DPasses"));
    double start=CACurrentMediaTime();
    pump(6.0);
    double elapsed=CACurrentMediaTime()-start;
    int64_t presented=count(service,CFSTR("NativeDisplayPipePresented"))-p;
    int64_t flips=count(service,CFSTR("NativeDisplayPipeFlips"))-f;
    int64_t passes=count(service,CFSTR("NativeRender3DPasses"))-r;
    std::printf("DisplayPipe %.3fs: presented=%lld flips=%lld passes=%lld rate=%.2f/s\n",
                elapsed,presented,flips,passes,presented/elapsed);
    return (p<0 || f<0 || r<0 || presented<=0) ? 4 : 0;
}

int main(int argc, char **argv) {
    @autoreleasepool {
        if (argc<2 || argc>3) return 1;
        if (argc==2 && !std::strcmp(argv[1],"--map-self-test")) return mapControls() ? 0 : 1;
        if (argc==2 && !std::strcmp(argv[1],"--map-frames")) {
            [NSApplication sharedApplication];
            [NSApp setActivationPolicy:NSApplicationActivationPolicyAccessory];
            return mapFrames();
        }
        const bool minute=!std::strcmp(argv[1],"--wake-minute");
        const bool holdDisplay=minute || !std::strcmp(argv[1],"--wake-active");
        if (holdDisplay || !std::strcmp(argv[1],"--wake")) {
            double minFps=0.0;
            if (argc==3) {
                char *end=nullptr;
                minFps=std::strtod(argv[2],&end);
                if (!end || *end || !std::isfinite(minFps) || minFps<=0 || minFps>240.0) return 1;
            }
            io_service_t service=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching("IntelGtNativeTest"));
            if (!service) return 1;
            const int result=observeWake(service,minFps,holdDisplay,minute);
            IOObjectRelease(service);
            return result;
        }
        const bool scroll=!std::strcmp(argv[1],"--scroll") || !std::strcmp(argv[1],"--scroll-flat") ||
                          !std::strcmp(argv[1],"--scroll-jump") || !std::strcmp(argv[1],"--scroll-bare") ||
                          !std::strcmp(argv[1],"--scroll-unclipped") || !std::strcmp(argv[1],"--scroll-settle");
        const bool web=scroll || !std::strcmp(argv[1],"--web") || !std::strcmp(argv[1],"--web-frames");
        const bool map=!std::strcmp(argv[1],"--map");
        const bool snapshot=!std::strcmp(argv[1],"--map-snapshot");
        if (!web && !snapshot && (argc!=2 || (!map && std::strcmp(argv[1],"--motion")))) return 1;
        NSString *path=argc==3 ? [NSString stringWithUTF8String:argv[2]] : nil;
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyAccessory];
        if (snapshot) return mapSnapshot(path);
        io_service_t service=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching("IntelGtNativeTest"));
        if (!service) return 1;
        const int64_t failures=count(service,CFSTR("NativeExecFails"));
        const int64_t rejects=count(service,CFSTR("NativeSubmitRejects"));
        const int64_t allocations=count(service,CFSTR("NativeAllocFails"));
        NSWindow *window=[[NSWindow alloc] initWithContentRect:(web || map) ? NSMakeRect(500,240,920,600) : NSMakeRect(200,200,600,400)
                                                    styleMask:(web || map) ? NSWindowStyleMaskBorderless : NSWindowStyleMaskTitled
                                                     backing:NSBackingStoreBuffered defer:NO];
        window.contentView.wantsLayer=YES;
        window.ignoresMouseEvents=YES;
        window.level=NSFloatingWindowLevel;
        [window orderFrontRegardless];
        int result=web ? webAndGlass(window,argv[1],path) : (map ? panMap(window,service) : motion(window,service));
        [window orderOut:nil];
        const int64_t exec=count(service,CFSTR("NativeExecFails"))-failures;
        const int64_t rejected=count(service,CFSTR("NativeSubmitRejects"))-rejects;
        const int64_t alloc=count(service,CFSTR("NativeAllocFails"))-allocations;
        std::printf("System deltas: execution=%lld rejected=%lld allocation=%lld\n",exec,rejected,alloc);
        if (!result && (exec || rejected || alloc)) result=8;
        IOObjectRelease(service);
        return result;
    }
}
