// SPDX-License-Identifier: MIT
// macOS user-space client: performs actual GPU copy/fill work, never a CPU fallback.
#include <IOKit/IOKitLib.h>
#include <mach/mach.h>
#include <cstdio>
#include <cstdlib>
#include <cerrno>
#include <chrono>
#include <cstring>
#include <memory>
#include <new>
#include "IntelGtBlitABI.h"

static bool boundedNumber(const char *s, unsigned int limit, unsigned int &out) {
    char *end=nullptr; errno=0;
    unsigned long value=strtoul(s,&end,10);
    if (errno || !*s || *end || !value || value>limit) return false;
    out=(unsigned int)value; return true;
}
static bool number(const char *s, unsigned int &out) {
    return boundedNumber(s,1024u,out);
}
static bool colorNumber(const char *s, unsigned int &out) {
    char *end=nullptr; errno=0;
    unsigned long value=strtoul(s,&end,0);
    if (errno || !*s || *end || value>0xfffffffful) return false;
    out=(unsigned int)value; return true;
}
static bool handleNumber(const char *s, unsigned long long &out) {
    char *end=nullptr; errno=0;
    unsigned long long value=strtoull(s,&end,0);
    if (errno || !*s || *end || !value) return false;
    out=value; return true;
}
static bool surfaceBytes(unsigned int width,unsigned int height,unsigned int pitch,
                         unsigned int limit,unsigned int &out) {
    if (!width || width>1024u || !height || height>1024u ||
        !pitch || pitch>4096u || (pitch & 3u) || width*4u>pitch) return false;
    unsigned long long used=(unsigned long long)(height-1u)*pitch+(unsigned long long)width*4u;
    if (!used || used>limit) return false;
    out=(unsigned int)used;
    return true;
}
static io_connect_t openBackend(unsigned int type=IGGT_CLIENT_TYPE_LEGACY) {
    io_service_t service=IOServiceGetMatchingService(
        kIOMainPortDefault,IOServiceMatching("IntelGtBringup"));
    if (!service) {
        std::fprintf(stderr,"IntelGtBringup is not registered; no CPU fallback\n");
        return IO_OBJECT_NULL;
    }
    io_connect_t connection=IO_OBJECT_NULL;
    kern_return_t kr=IOServiceOpen(service,mach_task_self(),type,&connection);
    IOObjectRelease(service);
    if (kr!=KERN_SUCCESS) {
        std::fprintf(stderr,"IOServiceOpen: 0x%x\n",kr);
        return IO_OBJECT_NULL;
    }
    return connection;
}
static bool writeOutput(const char *path,const unsigned char *pixels,unsigned int bytes) {
    FILE *output=std::fopen(path,"wb");
    if (!output) { std::perror("output"); return false; }
    bool wrote=std::fwrite(pixels,1,bytes,output)==bytes;
    bool closed=std::fclose(output)==0;
    if (!wrote || !closed) { std::fprintf(stderr,"Output write failed\n"); return false; }
    return true;
}
static int runCopy(char **argv) {
    IgGtCopy32Request request={}; IgGtCopy32Response response={};
    if (!number(argv[3],request.width) || !number(argv[4],request.height) ||
        !boundedNumber(argv[5],4096u,request.pitch) ||
        !surfaceBytes(request.width,request.height,request.pitch,
                      IGGT_COPY32_MAX_BYTES,request.bytes)) return 2;
    FILE *input=std::fopen(argv[1],"rb");
    if (!input) { std::perror("input"); return 1; }
    bool read=std::fread(request.pixels,1,request.bytes,input)==request.bytes;
    std::fclose(input);
    if (!read) { std::fprintf(stderr,"Input surface is too short\n"); return 1; }

    io_connect_t connection=openBackend();
    if (!connection) return 1;
    size_t size=sizeof(response);
    kern_return_t kr=IOConnectCallStructMethod(
        connection,IGGT_COPY32_SELECTOR,&request,sizeof(request),&response,&size);
    IOServiceClose(connection);
    if (kr!=KERN_SUCCESS || size!=sizeof(response)) {
        std::fprintf(stderr,"GPU copy failed: 0x%x; output not written\n",kr);
        return 1;
    }
    if (!writeOutput(argv[2],response.pixels,request.bytes)) return 1;
    std::printf("GPU copied %u bytes (fence + context retirement per band)\n",request.bytes);
    return 0;
}
static int runFill(char **argv) {
    IgGtFill32Request request={}; IgGtFill32Response response={};
    if (!number(argv[3],request.width) || !number(argv[4],request.height) ||
        !boundedNumber(argv[5],4096u,request.pitch) || !colorNumber(argv[6],request.color) ||
        !surfaceBytes(request.width,request.height,request.pitch,
                      IGGT_FILL32_MAX_BYTES,request.bytes)) return 2;

    io_connect_t connection=openBackend();
    if (!connection) return 1;
    size_t size=sizeof(response);
    kern_return_t kr=IOConnectCallStructMethod(
        connection,IGGT_FILL32_SELECTOR,&request,sizeof(request),&response,&size);
    IOServiceClose(connection);
    if (kr!=KERN_SUCCESS || size!=sizeof(response)) {
        std::fprintf(stderr,"GPU fill failed: 0x%x; output not written\n",kr);
        return 1;
    }
    if (!writeOutput(argv[2],response.pixels,request.bytes)) return 1;
    std::printf("GPU filled %u bytes with 0x%08x (fence + context retirement per band)\n",
                request.bytes,request.color);
    return 0;
}
struct SelfTestCase {
    const char *name;
    unsigned int width, height, pitch;
};
static const SelfTestCase selfTestCases[]={
    {"tiny",1u,1u,4u},
    {"tight",13u,7u,52u},
    {"padded",17u,9u,96u},
    {"multi-band",37u,97u,192u},
    {"max-64k",256u,64u,1024u},
    {"pitch-4096",17u,16u,4096u},
    {"wide-1024",1024u,16u,4096u},
    {"tall-1024",1u,1024u,4u}
};
static const unsigned int selfTestColors[]={0x01234567u,0x89abcdefu,0xfedcba98u};
static const unsigned int selfTestIterations=sizeof(selfTestColors)/sizeof(selfTestColors[0]);
static const unsigned int selfTestCaseCount=sizeof(selfTestCases)/sizeof(selfTestCases[0]);
static const unsigned int selfTestOperations=selfTestCaseCount*selfTestIterations*2u;
// Even single-band calls exceed a 4 KiB ring at ~144 bytes per submit. Keep
// every operation on the same connection; multi-band cases add more submits.
static_assert(selfTestOperations>29u,"self-test must exercise command ring wrap");
struct SelfTestBuffers {
    IgGtCopy32Request copy;
    IgGtCopy32Response copied;
    IgGtFill32Response filled;
    unsigned char expected[IGGT_COPY32_MAX_BYTES];
};
static unsigned int selfTestPixel(unsigned int x,unsigned int y,unsigned int seed) {
    // Pattern v1: unsigned 32-bit arithmetic, distinct rows/columns/iterations.
    unsigned int value=(x+1u)*0x9e3779b9u ^ (y+1u)*0x85ebca6bu ^ seed*0xc2b2ae35u;
    value^=value>>16;
    value*=0x7feb352du;
    return value^(value>>15);
}
static void storePixel32LE(unsigned char *pixel,unsigned int value) {
    for (unsigned int byte=0;byte<4u;++byte) pixel[byte]=(unsigned char)(value>>(byte*8u));
}
template <typename Request,typename Response>
static bool selfTestOperation(io_connect_t connection,const SelfTestCase &test,
                              unsigned int iteration,unsigned int selector,
                              const Request &request,Response &response,
                              const unsigned char *expected) {
    const char *operation=selector==IGGT_COPY32_SELECTOR ? "COPY" : "FILL";
    // A successful call must actually replace the entire response, including
    // zero row gaps and the unused ABI tail. Never reuse a previous good reply.
    std::memset(&response,0xcc,sizeof(response));
    size_t size=sizeof(response);
    kern_return_t kr=IOConnectCallStructMethod(
        connection,selector,&request,sizeof(request),&response,&size);
    if (kr!=KERN_SUCCESS || size!=sizeof(response)) {
        std::fprintf(stderr,
            "SELF-TEST FAIL case=%s iteration=%u op=%s transport=0x%x response-bytes=%zu expected=%zu\n",
            test.name,iteration,operation,(unsigned int)kr,size,sizeof(response));
        return false;
    }
    for (unsigned int offset=0;offset<sizeof(response.pixels);++offset) {
        if (response.pixels[offset]==expected[offset]) continue;
        const unsigned int row=offset/test.pitch, column=offset%test.pitch;
        const char *region=row<test.height && column<test.width*4u ? "pixel" : "padding";
        std::fprintf(stderr,
            "SELF-TEST FAIL case=%s iteration=%u op=%s %s offset=%u row=%u byte=%u expected=0x%02x got=0x%02x\n",
            test.name,iteration,operation,region,offset,row,column,
            (unsigned int)expected[offset],(unsigned int)response.pixels[offset]);
        return false;
    }
    return true;
}
static bool runSelfTestCase(io_connect_t connection,unsigned int index,
                            SelfTestBuffers &buffers,unsigned int &completed) {
    const SelfTestCase &test=selfTestCases[index];
    IgGtCopy32Request &copy=buffers.copy;
    copy.width=test.width; copy.height=test.height; copy.pitch=test.pitch;
    if (!surfaceBytes(test.width,test.height,test.pitch,IGGT_COPY32_MAX_BYTES,copy.bytes)) {
        std::fprintf(stderr,"SELF-TEST FAIL case=%s invalid geometry\n",test.name);
        return false;
    }
    for (unsigned int iteration=0;iteration<selfTestIterations;++iteration) {
        const unsigned int seed=index*selfTestIterations+iteration+1u;
        std::memset(buffers.expected,0,sizeof(buffers.expected));
        // Deliberately nonzero source padding catches copies of whole pitches
        // instead of pixels. Padding in the returned surface must still be zero.
        std::memset(copy.pixels,0xa5,sizeof(copy.pixels));
        for (unsigned int y=0;y<test.height;++y) {
            for (unsigned int x=0;x<test.width;++x)
                storePixel32LE(buffers.expected+y*test.pitch+x*4u,selfTestPixel(x,y,seed));
            std::memcpy(copy.pixels+y*test.pitch,buffers.expected+y*test.pitch,test.width*4u);
        }
        if (!selfTestOperation(connection,test,iteration+1u,IGGT_COPY32_SELECTOR,
                               copy,buffers.copied,buffers.expected)) return false;
        ++completed;

        IgGtFill32Request fill={};
        fill.width=test.width; fill.height=test.height; fill.pitch=test.pitch;
        fill.bytes=copy.bytes; fill.color=selfTestColors[iteration];
        for (unsigned int y=0;y<test.height;++y)
            for (unsigned int x=0;x<test.width;++x)
                storePixel32LE(buffers.expected+y*test.pitch+x*4u,fill.color);
        if (!selfTestOperation(connection,test,iteration+1u,IGGT_FILL32_SELECTOR,
                               fill,buffers.filled,buffers.expected)) return false;
        ++completed;
    }
    std::printf("SELF-TEST PASS case=%s size=%ux%u pitch=%u bytes=%u COPY=%u FILL=%u\n",
                test.name,test.width,test.height,test.pitch,copy.bytes,
                selfTestIterations,selfTestIterations);
    std::fflush(stdout);
    return true;
}
static int runSelfTest() {
    std::printf("SELF-TEST BEGIN backend=IntelGtBringup pattern=v1 cases=%u iterations=%u operations=%u\n",
                selfTestCaseCount,selfTestIterations,selfTestOperations);
    std::fflush(stdout);
    std::unique_ptr<SelfTestBuffers> buffers(new(std::nothrow) SelfTestBuffers{});
    unsigned int completed=0, passedCases=0;
    bool ok=false;
    if (!buffers) {
        std::fprintf(stderr,"SELF-TEST FAIL buffer allocation\n");
    } else {
        io_connect_t connection=openBackend();
        if (connection) {
            ok=true;
            for (unsigned int index=0;index<selfTestCaseCount;++index) {
                if (!runSelfTestCase(connection,index,*buffers,completed)) { ok=false; break; }
                ++passedCases;
            }
            kern_return_t kr=IOServiceClose(connection);
            if (kr!=KERN_SUCCESS) {
                std::fprintf(stderr,"SELF-TEST FAIL IOServiceClose: 0x%x\n",(unsigned int)kr);
                ok=false;
            }
        }
    }
    std::fprintf(ok ? stdout : stderr,"SELF-TEST %s cases=%u/%u operations=%u/%u\n",
                 ok ? "PASS" : "FAIL",passedCases,selfTestCaseCount,completed,selfTestOperations);
    return ok ? 0 : 1;
}
template <typename Request,typename Response>
static bool surfaceSessionCall(io_connect_t connection,unsigned int selector,
                               const Request &request,Response &response) {
    size_t size=sizeof(response);
    const kern_return_t result=IOConnectCallStructMethod(
        connection,selector,&request,sizeof(request),&response,&size);
    if (result==KERN_SUCCESS && size==sizeof(response)) return true;
    std::fprintf(stderr,"SURFACE SESSION FAIL selector=%u transport=0x%x response-bytes=%zu expected=%zu\n",
                 selector,(unsigned int)result,size,sizeof(response));
    return false;
}
static int runSurfaceSession() {
    // Type 1 opts in to per-connection ownership. Legacy one-shot surface
    // commands deliberately keep type 0's cross-invocation handle lifetime.
    const io_connect_t connection=openBackend(IGGT_CLIENT_TYPE_SCOPED);
    if (!connection) return 1;
    bool ok=false;
    do {
        const IgGtSurfaceAlloc32Request allocate={16u,16u,64u,0u};
        unsigned long long handles[2]={};
        bool allocated=true;
        for (unsigned int index=0;index<2u;++index) {
            IgGtSurfaceAlloc32Response response={};
            if (!surfaceSessionCall(connection,IGGT_SURFACE_ALLOC32_SELECTOR,allocate,response) ||
                !response.handle || (index && response.handle==handles[0])) {
                std::fprintf(stderr,"SURFACE SESSION FAIL allocation %u\n",index+1u);
                allocated=false;
                break;
            }
            handles[index]=response.handle;
        }
        if (!allocated) break;
        const IgGtSurfaceFill32Request fill={handles[0],0xff3179c5u,0u};
        IgGtSurfaceFill32Response filled={0u,0xccccccccu};
        if (!surfaceSessionCall(connection,IGGT_SURFACE_FILL32_SELECTOR,fill,filled) ||
            filled.completed!=1u || filled.reserved) break;
        const IgGtSurfaceCopy32Request copy={handles[0],handles[1]};
        IgGtSurfaceCopy32Response copied={0u,0xccccccccu};
        if (!surfaceSessionCall(connection,IGGT_SURFACE_COPY32_SELECTOR,copy,copied) ||
            copied.completed!=1u || copied.reserved) break;
        const IgGtSurfaceFreeRequest release={handles[1]};
        IgGtSurfaceFreeResponse released={0u,0xccccccccu};
        if (!surfaceSessionCall(connection,IGGT_SURFACE_FREE_SELECTOR,release,released) ||
            released.released!=1u || released.reserved) break;
        // Leave the source owned by the connection to exercise close-time
        // reclamation. Error paths also close, including partial allocation.
        ok=true;
    } while (false);
    const kern_return_t closed=IOServiceClose(connection);
    if (closed!=KERN_SUCCESS) {
        std::fprintf(stderr,"SURFACE SESSION FAIL close=0x%x\n",(unsigned int)closed);
        ok=false;
    }
    if (!ok) {
        std::fprintf(stderr,"SURFACE SESSION FAIL; scoped cleanup requested on close\n");
        return 1;
    }
    std::puts("SURFACE SESSION PASS: allocate/fill/copy/free/close completed; pixels not read back");
    return 0;
}
static int runSurfaceAlloc(char **argv) {
    IgGtSurfaceAlloc32Request request={}; IgGtSurfaceAlloc32Response response={};
    if (!boundedNumber(argv[2],16384u,request.width) ||
        !boundedNumber(argv[3],16384u,request.height) ||
        !boundedNumber(argv[4],32767u,request.pitch) ||
        (request.pitch & 3u) || request.width*4u>request.pitch) return 2;

    io_connect_t connection=openBackend();
    if (!connection) return 1;
    size_t size=sizeof(response);
    kern_return_t kr=IOConnectCallStructMethod(
        connection,IGGT_SURFACE_ALLOC32_SELECTOR,&request,sizeof(request),&response,&size);
    IOServiceClose(connection);
    if (kr!=KERN_SUCCESS || size!=sizeof(response) || !response.handle) {
        std::fprintf(stderr,"persistent surface allocation failed: 0x%x\n",kr);
        return 1;
    }
    std::printf("0x%016llx\n",response.handle);
    return 0;
}
static int runSurfaceFree(char **argv) {
    IgGtSurfaceFreeRequest request={}; IgGtSurfaceFreeResponse response={};
    if (!handleNumber(argv[2],request.handle)) return 2;
    io_connect_t connection=openBackend();
    if (!connection) return 1;
    size_t size=sizeof(response);
    kern_return_t kr=IOConnectCallStructMethod(
        connection,IGGT_SURFACE_FREE_SELECTOR,&request,sizeof(request),&response,&size);
    IOServiceClose(connection);
    if (kr!=KERN_SUCCESS || size!=sizeof(response) || response.released!=1u) {
        std::fprintf(stderr,"persistent surface free failed: 0x%x\n",kr);
        return 1;
    }
    std::puts("persistent surface scrubbed and released");
    return 0;
}
static int runSurfaceFill(char **argv) {
    IgGtSurfaceFill32Request request={}; IgGtSurfaceFill32Response response={};
    if (!handleNumber(argv[2],request.handle) || !colorNumber(argv[3],request.color)) return 2;
    io_connect_t connection=openBackend();
    if (!connection) return 1;
    size_t size=sizeof(response);
    kern_return_t kr=IOConnectCallStructMethod(
        connection,IGGT_SURFACE_FILL32_SELECTOR,&request,sizeof(request),&response,&size);
    IOServiceClose(connection);
    if (kr!=KERN_SUCCESS || size!=sizeof(response) || response.completed!=1u) {
        std::fprintf(stderr,"persistent surface fill failed: 0x%x\n",kr);
        return 1;
    }
    std::puts("persistent surface GPU fill fenced and retired");
    return 0;
}
static int runSurfaceCopy(char **argv) {
    IgGtSurfaceCopy32Request request={}; IgGtSurfaceCopy32Response response={};
    if (!handleNumber(argv[2],request.sourceHandle) ||
        !handleNumber(argv[3],request.destinationHandle)) return 2;
    io_connect_t connection=openBackend();
    if (!connection) return 1;
    size_t size=sizeof(response);
    kern_return_t kr=IOConnectCallStructMethod(
        connection,IGGT_SURFACE_COPY32_SELECTOR,&request,sizeof(request),&response,&size);
    IOServiceClose(connection);
    if (kr!=KERN_SUCCESS || size!=sizeof(response) || response.completed!=1u) {
        std::fprintf(stderr,"persistent surface copy failed: 0x%x\n",kr);
        return 1;
    }
    std::puts("persistent surface GPU copy fenced and retired");
    return 0;
}
// Pixel coordinate or extent: decimal, may be zero, must fit 32 bits. The tool
// only parses; the kernel bound-checks the rectangle against the sampled plane
// (IntelGtScanoutRect.hpp) and refuses, never clips.
static bool pixelNumber(const char *s, unsigned int &out) {
    char *end=nullptr; errno=0;
    if (!*s || *s=='-') return false;
    unsigned long value=strtoul(s,&end,10);
    if (errno || *end || value>0xfffffffful) return false;
    out=(unsigned int)value; return true;
}
static int runScanoutFill(char **argv) {
    IgGtScanoutFill32Request request={}; IgGtScanoutFill32Response response={};
    if (!pixelNumber(argv[2],request.x) || !pixelNumber(argv[3],request.y) ||
        !pixelNumber(argv[4],request.width) || !pixelNumber(argv[5],request.height) ||
        !request.width || !request.height || !colorNumber(argv[6],request.color)) return 2;
    io_connect_t connection=openBackend();
    if (!connection) return 1;
    size_t size=sizeof(response);
    kern_return_t kr=IOConnectCallStructMethod(
        connection,IGGT_SCANOUT_FILL32_SELECTOR,&request,sizeof(request),&response,&size);
    IOServiceClose(connection);
    if (kr!=KERN_SUCCESS || size!=sizeof(response) || response.completed!=1u) {
        if (kr==kIOReturnNotReady)
            std::fprintf(stderr,"scanout fill refused: needs iggt-bringup=4 and an IG_PRESENT_OK sample\n");
        else if (kr==kIOReturnBadArgument)
            std::fprintf(stderr,"scanout fill refused: rectangle not inside the sampled plane, or bad argument\n");
        std::fprintf(stderr,"scanout fill failed: 0x%x\n",kr);
        return 1;
    }
    std::printf("GPU scanout fill %ux%u at (%u,%u) with 0x%08x completed\n",
                request.width,request.height,request.x,request.y,request.color);
    return 0;
}
static bool scanoutNumber(const char *s,unsigned int &out) {
    // Strict unsigned decimal: reject signs/whitespace and overflow before
    // arithmetic, including negative values that strtoul could wrap on hosts.
    if (!*s) return false;
    unsigned int value=0;
    for (;*s;++s) {
        const unsigned int digit=(unsigned int)(*s-'0');
        if (digit>9u || value>(0xffffffffu-digit)/10u) return false;
        value=value*10u+digit;
    }
    out=value;
    return true;
}
static bool scanoutUploadBounds(IgGtScanoutCopy32Request &request) {
    if (!surfaceBytes(request.width,request.height,request.pitch,
                      IGGT_COPY32_MAX_BYTES,request.bytes)) {
        std::fprintf(stderr,"scanout upload: width/height must be 1..1024, pitch <=4096 and 4-byte aligned, input <=64 KiB\n");
        return false;
    }
    if (request.x>0xffffffffu-request.width || request.y>0xffffffffu-request.height) {
        std::fprintf(stderr,"scanout upload: coordinate overflow in x+width or y+height\n");
        return false;
    }
    return true;
}
static int submitScanoutCopy(const IgGtScanoutCopy32Request &request) {
    io_connect_t connection=openBackend();
    if (!connection) {
        std::fprintf(stderr,"scanout upload unavailable: requires IntelGtBringup at iggt-bringup=4\n");
        return 1;
    }
    // Poison the reserved output so a partial reply cannot inherit a valid zero.
    IgGtScanoutCopy32Response response={0u,0xffffffffu};
    size_t size=sizeof(response);
    kern_return_t kr=IOConnectCallStructMethod(
        connection,IGGT_SCANOUT_COPY32_SELECTOR,&request,sizeof(request),&response,&size);
    kern_return_t closed=IOServiceClose(connection);
    const bool valid=kr==KERN_SUCCESS && size==sizeof(response) &&
                     response.completed==1u && response.reserved==0u;
    if (!valid) {
        if (kr==kIOReturnNotReady)
            std::fprintf(stderr,"scanout upload refused: needs iggt-bringup=4 and a current linear BGRX8888 plane/mapping\n");
        else if (kr==kIOReturnBadArgument)
            std::fprintf(stderr,"scanout upload refused: incompatible plane/input or rectangle outside the linear BGRX8888 plane\n");
        std::fprintf(stderr,
            "scanout upload failed: 0x%x; response-bytes=%zu expected=%zu completed=%u reserved=0x%x\n",
            (unsigned int)kr,size,sizeof(response),response.completed,response.reserved);
    }
    if (closed!=KERN_SUCCESS)
        std::fprintf(stderr,"scanout upload IOServiceClose failed: 0x%x\n",(unsigned int)closed);
    if (!valid || closed!=KERN_SUCCESS) {
        std::fprintf(stderr,"Earlier upload bands may already have updated the rectangle.\n");
        return 1;
    }
    std::printf("GPU scanout upload completed: %ux%u at (%u,%u), pitch=%u bytes=%u; displayed pixels not independently verified\n",
                request.width,request.height,request.x,request.y,request.pitch,request.bytes);
    return 0;
}
static int runScanoutCopy(char **argv) {
    std::unique_ptr<IgGtScanoutCopy32Request> request(new(std::nothrow) IgGtScanoutCopy32Request{});
    if (!request) { std::fprintf(stderr,"scanout upload: request allocation failed\n"); return 1; }
    if (!scanoutNumber(argv[3],request->x) || !scanoutNumber(argv[4],request->y) ||
        !scanoutNumber(argv[5],request->width) || !scanoutNumber(argv[6],request->height) ||
        !scanoutNumber(argv[7],request->pitch)) {
        std::fprintf(stderr,"scanout upload: coordinates and dimensions must be unsigned decimal integers\n");
        return 2;
    }
    if (!scanoutUploadBounds(*request)) return 2;
    FILE *input=std::fopen(argv[2],"rb");
    if (!input) { std::perror("scanout input"); return 1; }
    const size_t read=std::fread(request->pixels,1,request->bytes,input);
    const bool error=std::ferror(input)!=0;
    const bool closed=std::fclose(input)==0;
    if (error || !closed) { std::fprintf(stderr,"scanout input read failed\n"); return 1; }
    if (read!=request->bytes) {
        std::fprintf(stderr,"Input surface is too short: read %zu, need %u bytes\n",read,request->bytes);
        return 1;
    }
    return submitScanoutCopy(*request);
}
static int runScanoutDemo(char **argv) {
    std::unique_ptr<IgGtScanoutCopy32Request> request(new(std::nothrow) IgGtScanoutCopy32Request{});
    if (!request) { std::fprintf(stderr,"scanout upload: request allocation failed\n"); return 1; }
    if (!scanoutNumber(argv[2],request->x) || !scanoutNumber(argv[3],request->y)) {
        std::fprintf(stderr,"scanout demo: coordinates must be unsigned decimal integers\n");
        return 2;
    }
    request->width=128u; request->height=128u; request->pitch=512u;
    if (!scanoutUploadBounds(*request)) return 2;
    // Fixed BGRA8 image: white border, red/green/blue/yellow quadrants with
    // alternating 16-pixel dark squares. Alpha is opaque, not blended by upload.
    static const unsigned int colors[]={0xffff4040u,0xff40ff40u,0xff4040ffu,0xffffff40u};
    for (unsigned int y=0;y<request->height;++y) {
        for (unsigned int x=0;x<request->width;++x) {
            const unsigned int quadrant=(y>=64u ? 2u : 0u)+(x>=64u ? 1u : 0u);
            unsigned int color=((x/16u+y/16u)&1u) ? 0xff202020u : colors[quadrant];
            if (!x || !y || x==127u || y==127u) color=0xffffffffu;
            storePixel32LE(request->pixels+y*request->pitch+x*4u,color);
        }
    }
    return submitScanoutCopy(*request);
}
// ---------------------------------------------------------------------------
// GPU present path (selectors 8-11, phase0-kext/IntelGtPresent.cpp).
// ---------------------------------------------------------------------------
static int runScanoutScroll(char **argv) {
    IgGtScanoutScroll32Request request={};
    if (!scanoutNumber(argv[2],request.srcX) || !scanoutNumber(argv[3],request.srcY) ||
        !scanoutNumber(argv[4],request.dstX) || !scanoutNumber(argv[5],request.dstY) ||
        !scanoutNumber(argv[6],request.width) || !scanoutNumber(argv[7],request.height) ||
        !request.width || !request.height) {
        std::fprintf(stderr,"scanout scroll: six unsigned decimal integers, width and height nonzero\n");
        return 2;
    }
    if (request.srcX>0xffffffffu-request.width || request.srcY>0xffffffffu-request.height ||
        request.dstX>0xffffffffu-request.width || request.dstY>0xffffffffu-request.height) {
        std::fprintf(stderr,"scanout scroll: coordinate overflow in x+width or y+height\n");
        return 2;
    }
    io_connect_t connection=openBackend();
    if (!connection) {
        std::fprintf(stderr,"scanout scroll unavailable: requires IntelGtBringup at iggt-bringup=4\n");
        return 1;
    }
    // Poison the reply so an untouched one cannot read as completed.
    IgGtScanoutScroll32Response response={0u,0xffffffffu};
    size_t size=sizeof(response);
    kern_return_t kr=IOConnectCallStructMethod(
        connection,IGGT_SCANOUT_SCROLL32_SELECTOR,&request,sizeof(request),&response,&size);
    kern_return_t closed=IOServiceClose(connection);
    const bool valid=kr==KERN_SUCCESS && size==sizeof(response) &&
                     response.completed==1u && response.overlapped<=1u;
    if (!valid) {
        if (kr==kIOReturnNotReady)
            std::fprintf(stderr,"scanout scroll refused: needs iggt-bringup=4 and a current scanout mapping\n");
        else if (kr==kIOReturnBadArgument)
            std::fprintf(stderr,"scanout scroll refused: a rectangle is not inside the sampled plane\n");
        std::fprintf(stderr,"scanout scroll failed: 0x%x; response-bytes=%zu completed=%u\n",
                     (unsigned int)kr,size,response.completed);
    }
    if (closed!=KERN_SUCCESS)
        std::fprintf(stderr,"scanout scroll IOServiceClose failed: 0x%x\n",(unsigned int)closed);
    if (!valid || closed!=KERN_SUCCESS) return 1;
    std::printf("GPU scanout scroll completed: %ux%u from (%u,%u) to (%u,%u)%s\n",
                request.width,request.height,request.srcX,request.srcY,request.dstX,request.dstY,
                response.overlapped
                    ? "; OVERLAPPING form: documented by Intel, not yet witnessed by this project -- inspect the panel"
                    : "");
    return 0;
}

// Deterministic demo picture, shared by the first full paint and by the erase
// of the moving box. BGRX8888 stored little-endian: 0x00RRGGBB.
static unsigned int backgroundPixel(unsigned int x,unsigned int y,unsigned int width,unsigned int height) {
    const unsigned int red=width>1u ? x*255u/(width-1u) : 0u;
    const unsigned int green=height>1u ? y*255u/(height-1u) : 0u;
    return 0xff000000u|(red<<16)|(green<<8)|0x40u;
}
// Triangle wave over [0, span]: 0,1,..,span,span-1,..,1,0,1,...
static unsigned int bounce(unsigned int step,unsigned int span) {
    if (!span) return 0u;
    const unsigned int phase=step%(2u*span);
    return phase<=span ? phase : 2u*span-phase;
}
static bool flushBackbuffer(io_connect_t connection,unsigned int x,unsigned int y,
                            unsigned int width,unsigned int height) {
    IgGtBackbufferFlush32Request request={x,y,width,height,0u,0u};
    IgGtBackbufferFlush32Response response={0u,0xffffffffu};
    size_t size=sizeof(response);
    const kern_return_t kr=IOConnectCallStructMethod(
        connection,IGGT_BACKBUFFER_FLUSH32_SELECTOR,&request,sizeof(request),&response,&size);
    if (kr==KERN_SUCCESS && size==sizeof(response) && response.completed==1u && response.reserved==0u)
        return true;
    std::fprintf(stderr,"back-buffer flush %ux%u at (%u,%u) failed: 0x%x; response-bytes=%zu completed=%u reserved=0x%x\n",
                 width,height,x,y,(unsigned int)kr,size,response.completed,response.reserved);
    return false;
}
static int runBackbufferDemo(char **argv) {
    unsigned int frames=0;
    if (!boundedNumber(argv[2],10000u,frames)) {
        std::fprintf(stderr,"back-buffer demo: frames must be 1..10000\n");
        return 2;
    }
    io_connect_t connection=openBackend();
    if (!connection) {
        std::fprintf(stderr,"back-buffer demo unavailable: requires IntelGtBringup at iggt-bringup=4\n");
        return 1;
    }
    bool ok=true, opened=false, mapped=false;
    unsigned int flushes=0;
    double elapsedMs=0.0;
    IgGtBackbufferOpenRequest openRequest={0u,0u};
    IgGtBackbufferOpenResponse geometry={0u,0u,0u,0u};
    mach_vm_address_t address=0;
    mach_vm_size_t length=0;
    size_t size=sizeof(geometry);
    kern_return_t kr=IOConnectCallStructMethod(
        connection,IGGT_BACKBUFFER_OPEN_SELECTOR,&openRequest,sizeof(openRequest),&geometry,&size);
    if (kr!=KERN_SUCCESS || size!=sizeof(geometry)) {
        if (kr==kIOReturnNotReady)
            std::fprintf(stderr,"back-buffer open refused: needs iggt-bringup=4 and a current scanout mapping\n");
        std::fprintf(stderr,"back-buffer open failed: 0x%x; response-bytes=%zu\n",(unsigned int)kr,size);
        ok=false;
    } else {
        opened=true;
        const unsigned long long rowBytes=(unsigned long long)geometry.width*4u;
        const unsigned long long used=geometry.height
            ? (unsigned long long)(geometry.height-1u)*geometry.pitch+rowBytes : 0ull;
        if (!geometry.width || !geometry.height || (geometry.pitch&3u) ||
            rowBytes>geometry.pitch || !used || used>geometry.bytes) {
            std::fprintf(stderr,"back-buffer open returned an unusable geometry: %ux%u pitch=%u bytes=%u\n",
                         geometry.width,geometry.height,geometry.pitch,geometry.bytes);
            ok=false;
        }
    }
    if (ok) {
        kr=IOConnectMapMemory64(connection,IGGT_BACKBUFFER_MEMORY_TYPE,mach_task_self(),
                                &address,&length,kIOMapAnywhere);
        // A mapping that succeeded but is too short still exists and still
        // has to be unmapped; only its use is refused.
        mapped=kr==KERN_SUCCESS && address;
        if (!mapped || length<geometry.bytes) {
            std::fprintf(stderr,"back-buffer map failed: 0x%x; mapped=%llu need=%u\n",
                         (unsigned int)kr,(unsigned long long)length,geometry.bytes);
            ok=false;
        }
    }
    if (ok) {
        unsigned char *pixels=reinterpret_cast<unsigned char *>(static_cast<size_t>(address));
        const unsigned int width=geometry.width, height=geometry.height, pitch=geometry.pitch;
        const std::chrono::steady_clock::time_point began=std::chrono::steady_clock::now();
        // Frame 0: the whole picture, one GPU batch.
        for (unsigned int y=0;y<height;++y)
            for (unsigned int x=0;x<width;++x)
                storePixel32LE(pixels+(size_t)y*pitch+(size_t)x*4u,backgroundPixel(x,y,width,height));
        ok=flushBackbuffer(connection,0u,0u,width,height);
        if (ok) ++flushes;
        // Then a bouncing box: redraw two small rectangles, flush only those.
        unsigned int box=(width<height ? width : height)/4u;
        if (!box) box=1u;
        const unsigned int spanX=width-box, spanY=height-box;
        unsigned int oldX=0u, oldY=0u;
        bool haveOld=false;
        for (unsigned int frame=0; ok && frame<frames; ++frame) {
            const unsigned int boxX=bounce(frame*7u,spanX), boxY=bounce(frame*5u,spanY);
            if (haveOld) {
                for (unsigned int y=oldY;y<oldY+box;++y)
                    for (unsigned int x=oldX;x<oldX+box;++x)
                        storePixel32LE(pixels+(size_t)y*pitch+(size_t)x*4u,
                                       backgroundPixel(x,y,width,height));
            }
            const unsigned int color=0xff000000u|((frame*37u)&0xffu)<<16|0x00ff00u|((255u-frame*11u)&0xffu);
            for (unsigned int y=boxY;y<boxY+box;++y)
                for (unsigned int x=boxX;x<boxX+box;++x) {
                    const bool edge=x==boxX || y==boxY || x==boxX+box-1u || y==boxY+box-1u;
                    storePixel32LE(pixels+(size_t)y*pitch+(size_t)x*4u,edge ? 0xffffffffu : color);
                }
            if (haveOld && (oldX!=boxX || oldY!=boxY)) {
                ok=flushBackbuffer(connection,oldX,oldY,box,box);
                if (ok) ++flushes;
            }
            if (ok) {
                ok=flushBackbuffer(connection,boxX,boxY,box,box);
                if (ok) ++flushes;
            }
            oldX=boxX; oldY=boxY; haveOld=true;
        }
        elapsedMs=std::chrono::duration<double,std::milli>(
            std::chrono::steady_clock::now()-began).count();
    }
    if (mapped) {
        const kern_return_t unmapped=IOConnectUnmapMemory64(
            connection,IGGT_BACKBUFFER_MEMORY_TYPE,mach_task_self(),address);
        if (unmapped!=KERN_SUCCESS) {
            std::fprintf(stderr,"back-buffer unmap failed: 0x%x\n",(unsigned int)unmapped);
            ok=false;
        }
    }
    if (opened) {
        IgGtBackbufferCloseRequest closeRequest={0u,0u};
        IgGtBackbufferCloseResponse closedReply={0u,0xffffffffu};
        size=sizeof(closedReply);
        kr=IOConnectCallStructMethod(connection,IGGT_BACKBUFFER_CLOSE_SELECTOR,
                                     &closeRequest,sizeof(closeRequest),&closedReply,&size);
        if (kr!=KERN_SUCCESS || size!=sizeof(closedReply) || closedReply.released!=1u) {
            std::fprintf(stderr,"back-buffer close failed: 0x%x; released=%u (the driver keeps it for teardown)\n",
                         (unsigned int)kr,closedReply.released);
            ok=false;
        }
    }
    const kern_return_t closed=IOServiceClose(connection);
    if (closed!=KERN_SUCCESS) {
        std::fprintf(stderr,"back-buffer demo IOServiceClose failed: 0x%x\n",(unsigned int)closed);
        ok=false;
    }
    if (!ok) return 1;
    std::printf("GPU back-buffer demo completed: %ux%u pitch=%u, %u frame(s), %u GPU flush(es)\n",
                geometry.width,geometry.height,geometry.pitch,frames,flushes);
    std::printf("timing: %.1f ms total, %.3f ms per flush (CPU drawing included); displayed pixels not independently verified\n",
                elapsedMs,flushes ? elapsedMs/flushes : 0.0);
    return 0;
}
int main(int argc, char **argv) {
    if (argc==2 && std::strcmp(argv[1],"--self-test")==0) return runSelfTest();
    if (argc==2 && std::strcmp(argv[1],"--surface-session")==0) return runSurfaceSession();
    if (argc==8 && std::strcmp(argv[1],"--scanout-copy")==0) return runScanoutCopy(argv);
    if (argc==4 && std::strcmp(argv[1],"--scanout-demo")==0) return runScanoutDemo(argv);
    if (argc==8 && std::strcmp(argv[1],"--scanout-scroll")==0) return runScanoutScroll(argv);
    if (argc==3 && std::strcmp(argv[1],"--backbuffer-demo")==0) return runBackbufferDemo(argv);
    if (argc==7 && std::strcmp(argv[1],"--fill")==0) return runFill(argv);
    if (argc==7 && std::strcmp(argv[1],"--scanout-fill")==0) return runScanoutFill(argv);
    if (argc==5 && std::strcmp(argv[1],"--surface-alloc")==0) return runSurfaceAlloc(argv);
    if (argc==3 && std::strcmp(argv[1],"--surface-free")==0) return runSurfaceFree(argv);
    if (argc==4 && std::strcmp(argv[1],"--surface-fill")==0) return runSurfaceFill(argv);
    if (argc==4 && std::strcmp(argv[1],"--surface-copy")==0) return runSurfaceCopy(argv);
    // Wrong-arity upload modes must not be interpreted as an input filename.
    if (argc==6 && std::strcmp(argv[1],"--scanout-copy")!=0 &&
        std::strcmp(argv[1],"--scanout-demo")!=0 &&
        std::strcmp(argv[1],"--scanout-scroll")!=0 &&
        std::strcmp(argv[1],"--backbuffer-demo")!=0) return runCopy(argv);
    std::fprintf(stderr,
        "Usage:\n"
        "  iggt-blit input.bgra output.bgra width height pitch\n"
        "  iggt-blit --fill output.bgra width height pitch color\n"
        "  iggt-blit --self-test\n"
        "  iggt-blit --surface-session\n"
        "  iggt-blit --surface-alloc width height pitch\n"
        "  iggt-blit --surface-fill handle color\n"
        "  iggt-blit --surface-copy source_handle destination_handle\n"
        "  iggt-blit --surface-free handle\n"
        "  iggt-blit --scanout-fill x y width height color\n"
        "  iggt-blit --scanout-copy input.bgra x y width height pitch\n"
        "  iggt-blit --scanout-demo x y\n"
        "  iggt-blit --scanout-scroll src_x src_y dst_x dst_y width height\n"
        "  iggt-blit --backbuffer-demo frames\n"
        "color/handles accept decimal or 0x-prefixed values. Staging surface max: %u bytes.\n"
        "Staging/upload width/height <=1024; pitch <=4096 bytes and a multiple of 4.\n"
        "Persistent handles expose no GPU/IOVA address; free them when finished.\n"
        "--scanout-fill needs iggt-bringup=4 and an IG_PRESENT_OK scanout sample; a rectangle\n"
        "outside the sampled plane is refused, never clipped.\n"
        "--scanout-copy/--scanout-demo need iggt-bringup=4 and a current linear BGRX8888 plane.\n"
        "Uploads use BGRA8 input without alpha blending; failure may leave earlier bands updated.\n"
        "--scanout-demo uploads a fixed 128x128 color checker. Completion does not verify displayed pixels.\n"
        "Requires administrator; staging/persistent modes need iggt-bringup=3.\n"
        "Persistent surfaces additionally require iggt-surface-install=1. No CPU fallback.\n",
        (unsigned)IGGT_COPY32_MAX_BYTES);
    return 2;
}
