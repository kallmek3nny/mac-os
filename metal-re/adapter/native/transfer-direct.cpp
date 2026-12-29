// SPDX-License-Identifier: MIT
// Exercise the kernel adapter's fixed shaders against the running Stage 4
// service using its public user client. No runtime shader compiler is needed.
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#include <cstdio>
#include <cstring>
#include "IntelGtExecution.hpp"
#include "IntelGtGen11Translate.hpp"

using namespace IntelGtConnection;

template<class Run> static bool withArena(Run run) {
    io_service_t service=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching("IntelGtBringup"));
    if (!service) return false;
    auto enabled=[&](CFStringRef key) {
        auto value=IORegistryEntryCreateCFProperty(service,key,kCFAllocatorDefault,0);
        bool yes=value==kCFBooleanTrue;
        if (value) CFRelease(value);
        return yes;
    };
    io_connect_t connection=IO_OBJECT_NULL;
    bool ok=enabled(CFSTR(IGGT_FULL_MULTI_CAPABILITY)) && enabled(CFSTR(IGGT_FULL_COMPUTE_CAPABILITY)) &&
        !IOServiceOpen(service,mach_task_self(),0,&connection);
    IOObjectRelease(service);
    if (!ok) return false;
    mach_vm_address_t address=0;
    mach_vm_size_t bytes=0;
    ok=!IOConnectMapMemory64(connection,IGGT_FULL_ARENA_MEMORY_TYPE,mach_task_self(),&address,&bytes,kIOMapAnywhere);
    if (ok) {
        U32 chunks=0, firstPass=0, lastPass=0, lastFence=0;
        U64 totalBytes=0;
        bool isCopy=false;
        auto submit=[&](const IgGtFullComputeRequest &req, IgGtFullComputeResponse &resp) {
            size_t size=sizeof(resp);
            auto status=IOConnectCallStructMethod(connection,IGGT_FULL_COMPUTE_SELECTOR,&req,sizeof(req),&resp,&size);
            if (!chunks) { firstPass=resp.passIndex; isCopy=(req.csCodeOffset==CopyCode); }
            ++chunks;
            lastPass=resp.passIndex;
            lastFence=resp.fenceValue;
            totalBytes+=req.outBufBytes;
            if (chunks<=2) {
                printf("Stage 4 %s %u bytes status=%#x groups=%u pass=%u fence=%#x\n",
                       isCopy ? "copy" : "fill",req.outBufBytes,status,
                       resp.groupsExecuted,resp.passIndex,resp.fenceValue);
            }
            return !status && size==sizeof(resp);
        };
        ok=address && bytes==IGGT_FULL_ARENA_BYTES && run(reinterpret_cast<unsigned char *>(address),submit);
        if (ok && chunks>2) {
            printf("Stage 4 %s %llu bytes across %u GPU chunks passes=%u..%u lastFence=%#x\n",
                   isCopy ? "copy" : "fill",totalBytes,chunks,firstPass,lastPass,lastFence);
        }
        if (IOConnectUnmapMemory64(connection,IGGT_FULL_ARENA_MEMORY_TYPE,mach_task_self(),address)) ok=false;
    }
    return !IOServiceClose(connection) && ok;
}

bool transfer(const Transfer &op, const void *src, void *dst) {
    return withArena([&](unsigned char *base,auto submit) {
        return executeTransfer(op,src,dst,base,IGGT_FULL_ARENA_BYTES,submit);
    });
}

bool submitHardware(unsigned char *staging,const IgGtFullComputeRequest &req,IgGtFullComputeResponse &resp) {
    return withArena([&](unsigned char *base,auto submit) {
        const auto code=IGGT_FULL_CODE_OFFSET+req.csCodeOffset;
        const auto data=IGGT_FULL_DATA_OFFSET;
        std::memcpy(base+code,staging+code,req.csCodeBytes);
        std::memcpy(base+data,staging+data,req.inBufBytes);
        std::memset(base+data+req.outBufOffset,0,req.outBufBytes);
        if (!submit(req,resp)) return false;
        std::memcpy(staging+data+req.outBufOffset,base+data+req.outBufOffset,req.outBufBytes);
        return true;
    });
}

bool executeCompute(const ComputePlan &plan, unsigned char *const *bindingPtrs) {
#ifdef IGGT_HAS_IGA
    if (!plan.valid || !bindingPtrs) return false;
    std::vector<unsigned char> gen12Bin;
    std::string err;
    if (!translateGen11BinaryToGen12(plan,gen12Bin,&err)) {
        fprintf(stderr,"Gen11->Gen12 compute translate failed: %s\n",err.c_str());
        return false;
    }
    if (gen12Bin.size()>IGGT_FULL_MAX_SHADER_BYTES) return false;
    return withArena([&](unsigned char *base, auto submit) {
        unsigned char *data=base+IGGT_FULL_DATA_OFFSET;
        for (U32 k=0;k<plan.bindingCount;++k) {
            const auto &b=plan.bindings[k];
            if (!bindingPtrs[k]) return false;
            std::memcpy(data+b.arenaOffset,bindingPtrs[k],b.copyBytes);
        }
        std::memcpy(base+IGGT_FULL_CODE_OFFSET+IGGT_FULL_CUSTOM_CODE_MIN,gen12Bin.data(),gen12Bin.size());
        IgGtFullComputeRequest req={};
        req.csCodeOffset=IGGT_FULL_CUSTOM_CODE_MIN;
        req.csCodeBytes=U32(gen12Bin.size());
        req.inBufOffset=0;
        req.inBufBytes=plan.arenaUsed ? plan.arenaUsed : 64u;
        req.outBufOffset=0;
        req.outBufBytes=req.inBufBytes;
        req.groupCountX=plan.groupCountX;
        req.groupCountY=(plan.groupCountY==1u && plan.threadsPerGroup>1u) ? plan.threadsPerGroup : plan.groupCountY;
        req.threadsPerGroup=1;
        req.flags=IGGT_FULL_FLAG_FLUSH_CODE | (plan.simd16 ? IGGT_FULL_COMPUTE_SIMD16 : 0u);
        IgGtFullComputeResponse resp={};
        if (!submit(req,resp) || resp.groupsExecuted!=req.groupCountX*req.groupCountY ||
            !resp.passIndex || !resp.fenceValue) return false;
        printf("Stage 4 Gen11->Gen12p1 compute (%uB->%zuB %s) grid=(%ux%u tpg=%u) bindings=%u pass=%u fence=%#x\n",
               plan.kernelBytes,gen12Bin.size(),plan.simd16 ? "SIMD16" : "SIMD8",
               plan.groupCountX,plan.groupCountY,plan.threadsPerGroup,
               plan.bindingCount,resp.passIndex,resp.fenceValue);
        for (U32 k=0;k<plan.bindingCount;++k) {
            const auto &b=plan.bindings[k];
            if (b.writable) std::memcpy(bindingPtrs[k],data+b.arenaOffset,b.copyBytes);
        }
        return true;
    });
#else
    (void)plan; (void)bindingPtrs;
    return false;
#endif
}

bool executeRender(const RenderPlan &plan, unsigned char *targetPixels,
                   const unsigned char *const *vsBufPtrs, const unsigned char *const *psTexPtrs) {
#ifdef IGGT_HAS_IGA
    if (!plan.valid || !plan.drawCount || !targetPixels) return false;
    // Layout inside Stage 4 DATA arena (2 MiB @ IGGT_FULL_ARENA_BASE_VA + IGGT_FULL_DATA_OFFSET):
    //   [0x000000 .. 0x100000): up to 32,768 vertex_id slots (32B each)
    //   [0x100000 .. 0x200000): up to 1 MiB VS buffer bindings (64B-aligned)
    constexpr U32 VsBufArenaStart = 0x100000u;
    U32 vsBufArenaOffs[RenderPlan::MaxDraws] = {};
    U32 vsBufCursor = VsBufArenaStart;
    std::vector<unsigned char> vsBins[RenderPlan::MaxDraws], psBins[RenderPlan::MaxDraws];
    std::string err;
    for (U32 d=0;d<plan.drawCount;++d) {
        const auto &src=plan.draws[d];
        U32 vsBufVa=0;
        if (src.vsBufID && src.vsBufBytes) {
            if (!vsBufPtrs || !vsBufPtrs[d] || vsBufCursor+src.vsBufBytes>IGGT_FULL_DATA_BYTES) return false;
            vsBufArenaOffs[d]=vsBufCursor;
            vsBufVa=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+vsBufCursor;
            vsBufCursor=(vsBufCursor+src.vsBufBytes+63u)&~63u;
        }
        RenderTranslateOptions vsOpts={src.vsConstGrfs,src.sbeAttrs,vsBufVa,src.vsBufBti,0u};
        RenderTranslateOptions psOpts={src.psConstGrfs,src.sbeAttrs,0u,0u,src.psTexBti};
        const unsigned char *vsPtr=src.vsBigOff ? (plan.bigShaderPool+(src.vsBigOff-1u)) : src.vs;
        const unsigned char *psPtr=src.psBigOff ? (plan.bigShaderPool+(src.psBigOff-1u)) : src.ps;
        if (!translateGen11RenderBinaryToGen12(vsPtr,src.vsBytes,true,vsOpts,vsBins[d],&err) ||
            !translateGen11RenderBinaryToGen12(psPtr,src.psBytes,false,psOpts,psBins[d],&err)) {
            fprintf(stderr,"Gen11->Gen12 3D translate draw %u failed: %s\n",d,err.c_str());
            return false;
        }
    }
    io_service_t service=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching("IntelGtBringup"));
    if (!service) return false;
    io_connect_t connection=IO_OBJECT_NULL;
    bool ok=!IOServiceOpen(service,mach_task_self(),0,&connection);
    IOObjectRelease(service);
    if (!ok) return false;
    mach_vm_address_t address=0;
    mach_vm_size_t bytes=0;
    ok=!IOConnectMapMemory64(connection,IGGT_FULL_ARENA_MEMORY_TYPE,mach_task_self(),&address,&bytes,kIOMapAnywhere);
    if (ok && address && bytes==IGGT_FULL_ARENA_BYTES) {
        auto *arena=reinterpret_cast<unsigned char *>(address);
        auto *req=static_cast<IgGtFullRenderRequest *>(std::calloc(1,sizeof(IgGtFullRenderRequest)));
        if (!req) ok=false;
        if (ok) {
            req->width=plan.width;
            req->height=plan.height;
            req->loadAction=plan.doClear ? IGGT_LOAD_ACTION_CLEAR : IGGT_LOAD_ACTION_LOAD;
            req->clearColor=plan.clearBgra;
            req->flags=(plan.doClear ? IGGT_FULL_FLAG_GPU_CLEAR : 0u) |
                       IGGT_FULL_FLAG_READBACK_COLOR | IGGT_FULL_FLAG_FLUSH_CODE;
            if (!plan.doClear) {
                for (U32 y=0;y<plan.height;++y)
                    std::memcpy(arena+IGGT_FULL_COLOR_OFFSET+U64(y)*IGGT_FULL_PITCH_BYTES,
                                targetPixels+U64(y)*plan.pitch,U64(plan.width)*4u);
            }
            U32 codeCursor=IGGT_FULL_CUSTOM_CODE_MIN;
            U32 texCursor=0;
            U32 vertCursor=0;
            auto *verts=reinterpret_cast<U32 *>(arena+IGGT_FULL_DATA_OFFSET);
            req->drawCount=plan.drawCount;
            for (U32 d=0;d<plan.drawCount && ok;++d) {
                const auto &src=plan.draws[d];
                const U32 vsOff=codeCursor;
                const U32 vsAligned=(U32(vsBins[d].size())+63u)&~63u;
                const U32 psOff=vsOff+vsAligned;
                const U32 psAligned=(U32(psBins[d].size())+63u)&~63u;
                if (psOff+psAligned>IGGT_FULL_CODE_BYTES ||
                    (vertCursor+src.vertexCount)*32u>VsBufArenaStart) { ok=false; break; }
                std::memcpy(arena+IGGT_FULL_CODE_OFFSET+vsOff,vsBins[d].data(),vsBins[d].size());
                std::memcpy(arena+IGGT_FULL_CODE_OFFSET+psOff,psBins[d].data(),psBins[d].size());
                codeCursor=psOff+psAligned;
                for (U32 vi=0;vi<src.vertexCount;++vi) {
                    std::memset(verts+(vertCursor+vi)*8u,0,32);
                    verts[(vertCursor+vi)*8u]=src.vertexStart+vi;
                }
                if (src.vsBufID && src.vsBufBytes) {
                    std::memcpy(arena+IGGT_FULL_DATA_OFFSET+vsBufArenaOffs[d],vsBufPtrs[d],src.vsBufBytes);
                }
                auto &dst=req->draws[d];
                dst.vertexStart=vertCursor;
                dst.vertexCount=src.vertexCount;
                dst.topology=src.topology;
                dst.cullMode=src.cullMode;
                dst.frontWinding=src.frontWinding;
                dst.fillMode=src.fillMode;
                dst.blendEnable=src.blendEnable ? 1u : 0u;
                dst.srcColorFactor=src.srcColorFactor;
                dst.dstColorFactor=src.dstColorFactor;
                dst.srcAlphaFactor=src.srcAlphaFactor;
                dst.dstAlphaFactor=src.dstAlphaFactor;
                dst.drawFlags=IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_CUSTOM_PS;
                dst.vsCodeOffset=vsOff;
                dst.vsCodeBytes=U32(vsBins[d].size());
                dst.psCodeOffset=psOff;
                dst.psCodeBytes=U32(psBins[d].size());
                if (src.vsConstGrfs) {
                    std::memcpy(dst.vsMvpBits,src.vsConstBits,64);
                    if (src.vsConstGrfs>2u) {
                        std::memcpy(dst.vsParamsBits,src.vsConstBits+16,64);
                        dst.drawFlags|=IGGT_FULL_DRAW_VS_EXTRA_UNIFORMS;
                    }
                }
                if (src.psConstGrfs) {
                    std::memcpy(dst.psParamsBits,src.psConstBits,64);
                    dst.drawFlags|=IGGT_FULL_DRAW_PS_PUSH_CONSTANTS;
                }
                if (src.psTexID && psTexPtrs && psTexPtrs[d]) {
                    const U32 alignedPitch=(src.psTexWidth*4u+63u)&~63u;
                    const U32 texBytes=alignedPitch*src.psTexHeight;
                    if (alignedPitch>4096u || texCursor+texBytes>IGGT_FULL_TEX_BYTES) { ok=false; break; }
                    for (U32 ty=0;ty<src.psTexHeight;++ty)
                        std::memcpy(arena+IGGT_FULL_TEX_OFFSET+texCursor+U64(ty)*alignedPitch,
                                    psTexPtrs[d]+U64(ty)*src.psTexPitch,U64(src.psTexWidth)*4u);
                    dst.drawFlags|=IGGT_FULL_DRAW_USE_TEX;
                    dst.texOffset=texCursor;
                    dst.texWidth=src.psTexWidth;
                    dst.texHeight=src.psTexHeight;
                    dst.texPitchBytes=alignedPitch;
                    dst.samplerFilter=src.samplerFilter;
                    dst.samplerAddrMode=src.samplerAddrMode;
                    texCursor=(texCursor+texBytes+63u)&~63u;
                }
                vertCursor+=src.vertexCount;
            }
            req->flushVertBytes=(vsBufCursor>VsBufArenaStart)
                ? ((vsBufCursor+31u)&~31u)
                : (((vertCursor*32u)+31u)&~31u);
            if (texCursor) {
                req->flags|=IGGT_FULL_FLAG_FLUSH_TEX;
                req->flushTexOffset=0;
                req->flushTexBytes=texCursor;
            }
            req->flushCodeOffset=IGGT_FULL_CUSTOM_CODE_MIN;
            req->flushCodeBytes=codeCursor-IGGT_FULL_CUSTOM_CODE_MIN;
            IgGtFullRenderResponse resp={};
            size_t rsz=sizeof(resp);
            if (ok) {
                const auto kr=IOConnectCallStructMethod(connection,IGGT_FULL_RENDER_SELECTOR,req,sizeof(*req),&resp,&rsz);
                ok=(kr==KERN_SUCCESS && rsz==sizeof(resp) && resp.width==plan.width && resp.height==plan.height);
                if (ok) {
                    printf("Stage 4 Gen11->Gen12p1 3D render (%ux%u draws=%u clear=%d tex=%uB) pass=%u fence=%#x\n",
                           plan.width,plan.height,plan.drawCount,int(plan.doClear),texCursor,resp.passIndex,resp.fenceValue);
                    for (U32 y=0;y<plan.height;++y)
                        std::memcpy(targetPixels+U64(y)*plan.pitch,
                                    arena+IGGT_FULL_COLOR_OFFSET+U64(y)*IGGT_FULL_PITCH_BYTES,
                                    U64(plan.width)*4u);
                }
            }
            std::free(req);
        }
        if (IOConnectUnmapMemory64(connection,IGGT_FULL_ARENA_MEMORY_TYPE,mach_task_self(),address)) ok=false;
    }
    return !IOServiceClose(connection) && ok;
#else
    (void)plan; (void)targetPixels; (void)vsBufPtrs; (void)psTexPtrs;
    return false;
#endif
}
