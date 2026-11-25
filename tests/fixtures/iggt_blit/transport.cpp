// SPDX-License-Identifier: MIT
// Host-only ABI emulator/fault injector for the actual iggt-blit executable.
// This implements CPU transport replies, not hardware execution or a GPU model.
#include <IOKit/IOKitLib.h>
#include "IntelGtBlitABI.h"
#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

static bool connected=false;
static unsigned int calls=0;
static unsigned int connectionType=0;
static unsigned long long nextHandle=0x100u;
static std::vector<unsigned long long> handles;
static std::vector<unsigned char> previous[2];

static void require(bool condition,const char *message) {
    if (condition) return;
    std::fprintf(stderr,"FAKE TRANSPORT CONTRACT: %s\n",message);
    std::exit(90);
}
static bool mode(const char *name) {
    const char *value=std::getenv("IGGT_BLIT_FAKE_FAULT");
    return value && std::strcmp(value,name)==0;
}
static unsigned int setting(const char *name,unsigned int fallback) {
    const char *value=std::getenv(name);
    return value ? (unsigned int)std::strtoul(value,nullptr,10) : fallback;
}
static void trace(const char *format,...) {
    const char *path=std::getenv("IGGT_BLIT_FAKE_TRACE");
    if (!path) return;
    FILE *file=std::fopen(path,"a");
    require(file!=nullptr,"open trace");
    va_list arguments;
    va_start(arguments,format);
    std::vfprintf(file,format,arguments);
    va_end(arguments);
    require(std::fclose(file)==0,"close trace");
}
static void capture(unsigned int selector,const void *input,std::size_t inputSize) {
    const char *path=std::getenv("IGGT_BLIT_FAKE_CAPTURE");
    if (!path) return;
    FILE *file=std::fopen(path,"ab");
    require(file!=nullptr,"open request capture");
    const unsigned int header[]={selector,(unsigned int)inputSize};
    require(std::fwrite(header,1,sizeof(header),file)==sizeof(header),"capture header");
    require(std::fwrite(input,1,inputSize,file)==inputSize,"capture request");
    require(std::fclose(file)==0,"close request capture");
}

task_port_t mach_task_self() { return 99u; }
const char *IOServiceMatching(const char *name) {
    std::fputs("HOST-TEST fake IOKit transport; no hardware execution\n",stderr);
    require(name && std::strcmp(name,"IntelGtBringup")==0,"backend name");
    trace("{\"event\":\"match\",\"name\":\"%s\"}\n",name);
    return name;
}
io_service_t IOServiceGetMatchingService(mach_port_t port,const char *matching) {
    require(port==kIOMainPortDefault && matching!=nullptr,"matching service arguments");
    trace("{\"event\":\"lookup\"}\n");
    return mode("missing") ? IO_OBJECT_NULL : 1u;
}
kern_return_t IOServiceOpen(io_service_t service,task_port_t task,unsigned int type,
                            io_connect_t *connection) {
    require(service==1u && task==99u && type<=1u && connection && !connected,"open arguments");
    trace("{\"event\":\"open\",\"type\":%u}\n",type);
    if (mode("open-failed")) return 5;
    *connection=7u;
    connected=true;
    connectionType=type;
    return KERN_SUCCESS;
}
kern_return_t IOObjectRelease(io_object_t object) {
    require(object==1u,"released service");
    trace("{\"event\":\"release\"}\n");
    return KERN_SUCCESS;
}
kern_return_t IOServiceClose(io_connect_t connection) {
    require(connection==7u && connected,"close connection");
    connected=false;
    trace("{\"event\":\"close\",\"remaining\":%zu}\n",handles.size());
    if (connectionType==1u) handles.clear();
    return mode("close-failed") ? 5 : KERN_SUCCESS;
}
static kern_return_t surfaceCall(unsigned int selector,const void *input,std::size_t inputSize,
                                 void *output,std::size_t *outputSize) {
    require(*outputSize==8u,"surface response capacity");
    ++calls;
    trace("{\"event\":\"call\",\"n\":%u,\"selector\":%u,\"input_size\":%zu,\"output_capacity\":%zu}\n",
          calls,selector,inputSize,*outputSize);
    capture(selector,input,inputSize);
    const bool inject=calls==setting("IGGT_BLIT_FAKE_AT",1u);
    if (inject && mode("call-failed")) return 5;
    if (inject && mode("untouched")) return KERN_SUCCESS;
    if (selector==IGGT_SURFACE_ALLOC32_SELECTOR) {
        require(inputSize==sizeof(IgGtSurfaceAlloc32Request),"surface allocation request");
        const auto &request=*static_cast<const IgGtSurfaceAlloc32Request *>(input);
        require(request.width && request.height && request.pitch>=4u*request.width && !request.reserved,
                "surface allocation geometry");
        IgGtSurfaceAlloc32Response response={++nextHandle};
        handles.push_back(response.handle);
        if (inject && mode("zero-handle")) response.handle=0;
        if (inject && mode("duplicate-handle")) response.handle=handles.front();
        std::memcpy(output,&response,sizeof(response));
    } else {
        unsigned long long first=0,second=0;
        if (selector==IGGT_SURFACE_FILL32_SELECTOR) {
            require(inputSize==sizeof(IgGtSurfaceFill32Request),"surface fill request");
            const auto &request=*static_cast<const IgGtSurfaceFill32Request *>(input);
            require(!request.reserved,"surface fill reserved");
            first=request.handle;
        } else if (selector==IGGT_SURFACE_COPY32_SELECTOR) {
            require(inputSize==sizeof(IgGtSurfaceCopy32Request),"surface copy request");
            const auto &request=*static_cast<const IgGtSurfaceCopy32Request *>(input);
            first=request.sourceHandle;second=request.destinationHandle;
            require(first!=second,"distinct surface copy handles");
        } else {
            require(selector==IGGT_SURFACE_FREE_SELECTOR && inputSize==sizeof(IgGtSurfaceFreeRequest),
                    "surface free request");
            first=static_cast<const IgGtSurfaceFreeRequest *>(input)->handle;
        }
        require(first && (connectionType==0u || std::find(handles.begin(),handles.end(),first)!=handles.end()),
                "surface first handle live in scoped connection");
        require(!second || connectionType==0u || std::find(handles.begin(),handles.end(),second)!=handles.end(),
                "surface second handle live in scoped connection");
        if (selector==IGGT_SURFACE_FREE_SELECTOR)
            handles.erase(std::remove(handles.begin(),handles.end(),first),handles.end());
        unsigned int response[2]={1u,0u};
        if (inject && mode("zero-completed")) response[0]=0;
        if (inject && mode("bad-completed")) response[0]=2;
        if (inject && mode("bad-reserved")) response[1]=1;
        std::memcpy(output,response,inject && mode("completion-only") ? 4u : sizeof(response));
    }
    if (inject && mode("short-reply")) --*outputSize;
    if (inject && mode("long-reply")) ++*outputSize;
    return KERN_SUCCESS;
}
kern_return_t IOConnectCallStructMethod(io_connect_t connection,unsigned int selector,
                                        const void *input,std::size_t inputSize,
                                        void *output,std::size_t *outputSize) {
    require(connected && connection==7u && input && output && outputSize,"call arguments");
    if (selector>=IGGT_SURFACE_ALLOC32_SELECTOR && selector<=IGGT_SURFACE_COPY32_SELECTOR)
        return surfaceCall(selector,input,inputSize,output,outputSize);
    unsigned int width=0,height=0,pitch=0,bytes=0,color=0,x=0,y=0,reserved=0;
    const unsigned char *source=nullptr;
    if (selector==IGGT_COPY32_SELECTOR) {
        require(inputSize==sizeof(IgGtCopy32Request),"COPY request size");
        require(*outputSize==sizeof(IgGtCopy32Response),"COPY response capacity");
        const IgGtCopy32Request &request=*static_cast<const IgGtCopy32Request *>(input);
        width=request.width; height=request.height; pitch=request.pitch; bytes=request.bytes;
        source=request.pixels;
    } else if (selector==IGGT_FILL32_SELECTOR) {
        require(inputSize==sizeof(IgGtFill32Request),"FILL request size");
        require(*outputSize==sizeof(IgGtFill32Response),"FILL response capacity");
        const IgGtFill32Request &request=*static_cast<const IgGtFill32Request *>(input);
        width=request.width; height=request.height; pitch=request.pitch; bytes=request.bytes;
        color=request.color;
    } else if (selector==IGGT_SCANOUT_COPY32_SELECTOR) {
        require(inputSize==sizeof(IgGtScanoutCopy32Request),"scanout COPY request size");
        require(*outputSize==sizeof(IgGtScanoutCopy32Response),"scanout COPY response capacity");
        const IgGtScanoutCopy32Request &request=*static_cast<const IgGtScanoutCopy32Request *>(input);
        width=request.width; height=request.height; pitch=request.pitch; bytes=request.bytes;
        x=request.x; y=request.y; reserved=request.reserved;
        require(reserved==0u,"scanout COPY reserved input");
    } else {
        require(false,"only fixed COPY/FILL and scanout COPY selectors are supported by this fake");
    }
    require(width && width<=1024u && height && height<=1024u,"dimensions");
    require(pitch && pitch<=4096u && !(pitch&3u) && width*4u<=pitch,"pitch");
    require(bytes==(height-1u)*pitch+width*4u && bytes<=IGGT_COPY32_MAX_BYTES,"surface bytes");
    require((unsigned long long)x+width<=0xffffffffull &&
            (unsigned long long)y+height<=0xffffffffull,"coordinate overflow");
    ++calls;
    trace("{\"event\":\"call\",\"n\":%u,\"selector\":%u,\"width\":%u,\"height\":%u,"
          "\"pitch\":%u,\"bytes\":%u,\"input_size\":%zu,\"output_capacity\":%zu,"
          "\"x\":%u,\"y\":%u,\"reserved\":%u}\n",
          calls,selector,width,height,pitch,bytes,inputSize,*outputSize,x,y,reserved);
    capture(selector,input,inputSize);
    const bool inject=calls==setting("IGGT_BLIT_FAKE_AT",1u);
    if (inject && mode("call-failed")) return 5;
    if (inject && mode("untouched")) return KERN_SUCCESS;

    if (selector==IGGT_SCANOUT_COPY32_SELECTOR) {
        // Only emulate the completion ABI; there is no display or GPU here.
        if (inject && mode("not-ready")) return kIOReturnNotReady;
        if (inject && mode("bad-argument")) return kIOReturnBadArgument;
        IgGtScanoutCopy32Response response={1u,0u};
        if (inject && mode("zero-completed")) response.completed=0u;
        if (inject && mode("bad-completed")) response.completed=2u;
        if (inject && mode("bad-reserved")) response.reserved=1u;
        const size_t written=inject && mode("completion-only") ? sizeof(response.completed) : sizeof(response);
        std::memcpy(output,&response,written);
        if (inject && mode("short-reply")) --*outputSize;
        if (inject && mode("long-reply")) ++*outputSize;
        return KERN_SUCCESS;
    }

    // Independently implement the wire contract: pixels only, zero everywhere
    // else. Do not include or call any of the client's pattern/checking helpers.
    std::vector<unsigned char> reply(*outputSize,0);
    const unsigned char pixel[]={
        (unsigned char)color,(unsigned char)(color>>8),
        (unsigned char)(color>>16),(unsigned char)(color>>24)
    };
    for (unsigned int row=0;row<height;++row) {
        if (source) std::memcpy(reply.data()+row*pitch,source+row*pitch,width*4u);
        else for (unsigned int x=0;x<width;++x)
            std::memcpy(reply.data()+row*pitch+x*4u,pixel,sizeof(pixel));
    }
    if (inject && mode("stale")) {
        require(previous[selector].size()==reply.size(),"stale injection needs an earlier reply");
        reply=previous[selector];
    }
    if (inject && mode("copy-padding")) {
        require(source!=nullptr,"copy-padding injection needs COPY");
        std::memcpy(reply.data(),source,reply.size());
    }
    if (inject && mode("corrupt")) {
        const unsigned int offset=setting("IGGT_BLIT_FAKE_OFFSET",bytes-1u);
        require(offset<reply.size(),"corruption offset");
        reply[offset]^=1u;
    }
    if (inject && mode("leave-padding")) {
        for (unsigned int row=0;row<height;++row)
            std::memcpy(static_cast<unsigned char *>(output)+row*pitch,
                        reply.data()+row*pitch,width*4u);
    } else std::memcpy(output,reply.data(),reply.size());
    previous[selector]=reply;
    if (inject && mode("short-reply")) --*outputSize;
    if (inject && mode("long-reply")) ++*outputSize;
    return KERN_SUCCESS;
}
