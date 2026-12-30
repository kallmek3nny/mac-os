#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Create the Tiger Lake RCS 3D + high-res live-present kext from the verified compute snapshot."""

import argparse
from pathlib import Path
import shutil


def replace_once(text, anchor, replacement):
    if text.count(anchor) != 1:
        raise ValueError(f"compute snapshot does not match: {anchor.splitlines()[0]}")
    return text.replace(anchor, replacement, 1)


def build_overlay(source, destination, shipping):
    here = Path(__file__).resolve().parent
    edits = {
        "IntelGtBringup.hpp": [
            ("struct IgGtComputeSquareRequest;",
             "struct IgGtComputeSquareRequest;\n"
             "struct IgGtTriangleDrawRequest;\n"
             "struct IgGtTriangleDrawResponse;\n"
             "struct IgGtRenderPassRequest;\n"
             "struct IgGtRenderPassResponse;\n"
             "struct IgGtHighResPassRequest;\n"
             "struct IgGtHighResPassResponse;\n"
             "struct IgGtHighResPresentResponse;\n"
             "struct IgGtRcsScanoutPresentSpec;\n"
             "struct IgGtFullRenderRequest;\n"
             "struct IgGtFullRenderResponse;\n"
             "struct IgGtFullComputeRequest;\n"
             "struct IgGtFullComputeResponse;\n"
             '#include "IntelGtRcsFullMetalABI.h"\n'
             "struct IntelGtClientArena {\n"
             "    IOBufferMemoryDescriptor *pool = nullptr;\n"
             "    IODMACommand *dma = nullptr;\n"
             "    IOBufferMemoryDescriptor *ptPool = nullptr;\n"
             "    IOMemoryMap *ptMap = nullptr;\n"
             "    IODMACommand *ptDMA = nullptr;\n"
             "    UInt8 *cpu = nullptr;\n"
             "    UInt8 *ptCPU = nullptr;\n"
             "    UInt64 ptBus = 0ull;\n"
             "    UInt64 pdEntries[IGGT_FULL_ARENA_PT_COUNT] = {};\n"
             "    bool dmaBound = false;\n"
             "    bool ptPrepared = false;\n"
             "    bool ptDmaBound = false;\n"
             "    bool ready = false;\n"
             "    bool inUse = false;\n"
             "};"),
            ("    bool computeClientMode() const",
             "    bool triangleClientMode() const { return fRcsTriangleRequested; }\n"
             "    bool fullMetalMultiClientMode() const { return fFullMetalMultiClient; }\n"
             "    IOReturn runTriangleProof(UInt32 draw);\n"
             "    IOReturn runTriangleDraw(const IgGtTriangleDrawRequest &request,\n"
             "                             IgGtTriangleDrawResponse &response);\n"
             "    IOReturn runRenderPass(const IgGtRenderPassRequest &request,\n"
             "                           IgGtRenderPassResponse &response);\n"
             "    IOReturn runHighResRenderPass(const IgGtHighResPassRequest &request,\n"
             "                                  IgGtHighResPassResponse *fullOut,\n"
             "                                  IgGtHighResPresentResponse *presOut);\n"
             "    IOReturn runFullRenderPass(const IgGtFullRenderRequest &request,\n"
             "                               IgGtFullRenderResponse &response,\n"
             "                               SInt32 clientSlot, bool isAdmin);\n"
             "    IOReturn runFullCompute(const IgGtFullComputeRequest &request,\n"
             "                            IgGtFullComputeResponse &response,\n"
             "                            SInt32 clientSlot);\n"
             "    IOMemoryDescriptor *acquireClientArena(SInt32 *outSlot);\n"
             "    void releaseClientArena(SInt32 slot);\n"
             "    bool computeClientMode() const"),
            ("    bool fRcsClientRequested = false;",
             "    bool fRcsClientRequested = false;\n"
             "    bool fRcsTriangleRequested = false;\n"
             "    bool fFullMetalMultiClient = false;\n"
             "    UInt32 fRcsRenderPasses = 0u;\n"
             "    IOBufferMemoryDescriptor *fHighResPool = nullptr;\n"
             "    IODMACommand *fHighResDMA = nullptr;\n"
             "    UInt8 *fHighResCPU = nullptr;\n"
             "    bool fHighResDMABound = false;\n"
             "    bool fHighResReady = false;\n"
             "    bool fHighResTexUploaded = false;\n"
             "    IntelGtClientArena fClientArenas[16] = {};\n"
             "    UInt8 *fActiveFullArenaCPU = nullptr;\n"
             "    bool fFullArenaInstalled = false;\n"
             "    bool fFullArenaReady = false;\n"
             "    const IgGtTriangleDrawRequest *fRcsTriangleDrawReq = nullptr;\n"
             "    IgGtTriangleDrawResponse *fRcsTriangleDrawResp = nullptr;\n"
             "    const IgGtRenderPassRequest *fRcsRenderPassReq = nullptr;\n"
             "    IgGtRenderPassResponse *fRcsRenderPassResp = nullptr;\n"
             "    const IgGtHighResPassRequest *fRcsHighResReq = nullptr;\n"
             "    IgGtHighResPassResponse *fRcsHighResResp = nullptr;\n"
             "    const IgGtFullRenderRequest *fRcsFullRenderReq = nullptr;\n"
             "    const IgGtFullComputeRequest *fRcsFullComputeReq = nullptr;\n"
             "    UInt64 fRcsHighResPresentAddr = 0ull;\n"
             "    UInt32 fRcsHighResPresentPitch = 0u;\n"
             "    UInt32 fRcsHighResPresentW = 0u;\n"
             "    UInt32 fRcsHighResPresentH = 0u;\n"
             "    bool fRcsHighResPresentLinear = false;\n"
             "    bool fRcsHighResPresentActive = false;\n"
             "    bool allocateHighResPool();\n"
             "    void releaseHighResPool();\n"
             "    bool allocateClientArenaSlot(UInt32 idx);\n"
             "    void freeClientArenaSlot(UInt32 idx);\n"
             "    bool allocateFullArena();\n"
             "    void releaseFullArena();\n"
             "    bool stageTriangleImage();\n"
             "    bool checkTriangleReadback(bool completed, const volatile UInt32 *fence);"),
        ],
        "IntelGtBringup.cpp": [
            ('#include "IntelGtRcsCompute.hpp"',
             '#include "IntelGtRcsCompute.hpp"\n#include "IntelGtRcsFullMetal.hpp"\n#include "IntelGtPresent.hpp"'),
            ("    for (UInt32 i=0; i<PoolPages; ++i) {\n"
             "        pt[i]=igGtPpgttLeafEntry(fBusAddress+4096*i,fPatIndex);\n"
             "        if (!pt[i]) return false;\n"
             "    }\n"
             "    barrier();\n"
             "    return true;",
             "    for (UInt32 i=0; i<PoolPages; ++i) {\n"
             "        pt[i]=igGtPpgttLeafEntry(fBusAddress+4096*i,fPatIndex);\n"
             "        if (!pt[i]) return false;\n"
             "    }\n"
             "    barrier();\n"
             "    if (fRcsTriangleRequested) {\n"
             "        (void)allocateHighResPool();\n"
             "        (void)allocateFullArena();\n"
             "    }\n"
             "    return true;"),
            ("    if (fDMABound) {\n        fDMABound=false;",
             "    releaseFullArena();\n    releaseHighResPool();\n    if (fDMABound) {\n        fDMABound=false;"),
            ("    bzero(fCPU+Source,4096u);\n    bzero(fCPU+Dest,4096u);\n    bzero(fCPU+Fence,4096u);\n"
             "    bzero(fCPU+Ring,4096u);\n    bzero(fCPU+Batch,4096u);\n"
             "    bzero(fCPU+SurfaceState,4096u);",
             "    if (fRcsTriangleRequested) {\n"
             "        if (!stageTriangleImage()) return false;\n"
             "        bzero(fCPU+Ring,4096u);\n"
             "    } else {\n"
             "    bzero(fCPU+Source,4096u);\n    bzero(fCPU+Dest,4096u);\n    bzero(fCPU+Fence,4096u);\n"
             "    bzero(fCPU+Ring,4096u);\n    bzero(fCPU+Batch,4096u);\n"
             "    bzero(fCPU+SurfaceState,4096u);"),
            ("    if (!batch || batchWords==0u) return false;\n\n    UInt32 nextTail=0u;",
             "    if (!batch || batchWords==0u) return false;\n    }\n\n    UInt32 nextTail=0u;"),
            ("    const UInt32 ringVerdict=igGtdWritePpgttBatchStartToEmptyRing(\n"
             "        ring,4096u/sizeof(UInt32),IG_GT_ENGINE_RENDER,16u,IG_GTRC_BATCH_VA,0,&nextTail);",
             "    const UInt32 batchStartVa=(fRcsFullRenderReq || fRcsFullComputeReq) ? IG_GTFM_BATCH_VA\n"
             "        : (fRcsHighResReq ? IG_GTHR_BATCH_VA : IG_GTRC_BATCH_VA);\n"
             "    const UInt32 ringVerdict=igGtdWritePpgttBatchStartToEmptyRing(\n"
             "        ring,4096u/sizeof(UInt32),IG_GT_ENGINE_RENDER,16u,batchStartVa,0,&nextTail);"),
            ('    setProperty("GTRcsComputeDoorbellSucceeded",true);\n',
             '    setProperty("GTRcsComputeDoorbellSucceeded",true);\n'
             '    if (fRcsTriangleRequested)\n'
             '        setProperty("GTExperimentalRuntimeSubmissions",++fRuntimeSubmissions,32);\n'),
            ("    const volatile UInt32 *output=reinterpret_cast<const volatile UInt32 *>(fCPU+Dest);\n"
             "    const UInt32 euProbeDword=",
             "    if (fRcsTriangleRequested) return checkTriangleReadback(completed,fence);\n\n"
             "    const volatile UInt32 *output=reinterpret_cast<const volatile UInt32 *>(fCPU+Dest);\n"
             "    const UInt32 euProbeDword="),
            ("IOReturn IntelGtBringup::computeSquare(",
             '#include "IntelGtRcsTriangleProof.inc"\n\nIOReturn IntelGtBringup::computeSquare('),
            ('        if (runtime!=1 || fStage!=3 || fExperimentalCacheMode!=2)\n'
             '            return refusedStart("runtime window requires experimental cache mode 2 and stage 3");',
             '        if (runtime!=1 || (fStage!=3 && fStage!=4) || fExperimentalCacheMode!=2)\n'
             '            return refusedStart("runtime window requires experimental cache mode 2 and stage 3 or 4");'),
            ("    fRcsContextId=1u+jobIndex;",
             "    fRcsContextId=1u+(jobIndex & 1023u);"),
            ("    if (experimentalRequested) {\n        int persistent=0;",
             '    int rcsTriangle=0;\n'
             '    if (PE_parse_boot_argn("iggt-rcs-triangle",&rcsTriangle,sizeof(rcsTriangle)) && rcsTriangle!=0) {\n'
             '        if (rcsTriangle!=1 || !fRuntimeRequested || fRcsComputeRequested || fRcsClientRequested)\n'
             '            return refusedStart("RCS 3D requires Stage 3/4 runtime without RCS compute");\n'
             '        fRcsTriangleRequested=true;\n'
             '        setProperty("GTRcsTriangleRequested",true);\n'
             '        setProperty(IGGT_TRIANGLE_DRAW_CAPABILITY,true);\n'
             '        setProperty(IGGT_RENDER_PASS_CAPABILITY,true);\n'
             '        int fmMulti=0;\n'
             '        if (PE_parse_boot_argn("iggt-full-metal-multi",&fmMulti,sizeof(fmMulti)) && fmMulti==1 && fStage==4) {\n'
             '            fFullMetalMultiClient=true;\n'
             '            setProperty(IGGT_FULL_MULTI_CAPABILITY,true);\n'
             '            setProperty("GTRcsComputeClientRequested",true);\n'
             '        }\n'
             '    }\n'
             '    if (fRuntimeRequested && fStage==4 && !fRcsTriangleRequested)\n'
             '        return refusedStart("Stage 4 runtime window requires iggt-rcs-triangle=1");\n'
             '    if (experimentalRequested) {\n        int persistent=0;'),
            ("    if (copied && fStage==4) {\n"
             "        const bool filled=drawScanoutProbe();\n"
             '        if (fExperimentalCacheMode) setProperty("GTExperimentalCacheScanoutVerifiedAtFill",filled);\n'
             '        if (!filled) fail("stage 4 scanout fill refused or faulted; see GTScanoutFillVerdict");\n'
             "    }",
             "    if (copied && fStage==4) {\n"
             "        if (fRcsTriangleRequested) {\n"
             "            IGGtPresentTarget pt={};\n"
             "            const bool liveOk=fHighResReady && scanoutPresentTarget(&pt);\n"
             "            setProperty(IGGT_LIVE_PRESENT_CAPABILITY,liveOk);\n"
             '            if (liveOk) {\n'
             '                setProperty("GTRcsLivePresentWidth",pt.width,32);\n'
             '                setProperty("GTRcsLivePresentHeight",pt.height,32);\n'
             '            }\n'
             "        } else {\n"
             "            const bool filled=drawScanoutProbe();\n"
             '            if (fExperimentalCacheMode) setProperty("GTExperimentalCacheScanoutVerifiedAtFill",filled);\n'
             '            if (!filled) fail("stage 4 scanout fill refused or faulted; see GTScanoutFillVerdict");\n'
             "        }\n"
             "    }"),
            ("    if (fRcsClaimed && (!fRcsClientRequested || fRcsRecoveryUncertain ||",
             "    if (fRcsClaimed && ((!fRcsClientRequested && !fRcsTriangleRequested) || fRcsRecoveryUncertain ||"),
            ("        const UInt32 windowMs=fRcsClientRequested ? 300000u : RuntimeWindowMs;",
             "        if (fFullMetalMultiClient) {\n"
             "            fRuntimeDeadline=~static_cast<UInt64>(0);\n"
             "            fRuntimeWindowOpen=true;\n"
             "            armed=true;\n"
             "            setProperty(\"GTExperimentalRuntimeState\",\"open\");\n"
             "            setProperty(\"GTExperimentalRuntimePersistent\",true);\n"
             "            setProperty(\"GTExperimentalRuntimeSubmissions\",fRuntimeSubmissions,32);\n"
             "        } else {\n"
             "        const UInt32 windowMs=fRcsTriangleRequested ? 600000u : (fRcsClientRequested ? 300000u : RuntimeWindowMs);"),
            ("            setProperty(\"GTExperimentalRuntimeSubmissions\",fRuntimeSubmissions,32);\n"
             "        }\n"
             "    }\n"
             "    IOLockUnlock(fQueueLock);",
             "            setProperty(\"GTExperimentalRuntimeSubmissions\",fRuntimeSubmissions,32);\n"
             "        }\n"
             "        }\n"
             "    }\n"
             "    IOLockUnlock(fQueueLock);"),
        ],
        "IntelGtBlitUserClient.hpp": [
            ("    bool fOwnsBackbuffer;",
             "    bool fOwnsBackbuffer;\n    bool fIsAdmin;\n    SInt32 fClientArenaSlot;"),
        ],
        "IntelGtBlitUserClient.cpp": [
            ('#include "IntelGtBlitABI.h"',
             '#include "IntelGtBlitABI.h"\n#include "IntelGtRcsTriangleABI.h"\n'
             '#include "IntelGtRcs3dRenderABI.h"\n#include "IntelGtRcs3dHighResABI.h"\n'
             '#include "IntelGtRcsFullMetalABI.h"'),
            ("    fOwnsBackbuffer=false;\n"
             "    const bool supportedType=igGtClientSurfacesInit(&fSurfaces,type);\n"
             "    // Experimental privileged GPU backend is administrator-only. Kernel\n"
             "    // validates the fixed ABI again; no entitlement grants arbitrary MMIO.\n"
             "    if (!supportedType || clientHasPrivilege(task,kIOClientPrivilegeAdministrator)!=kIOReturnSuccess) return false;",
             "    fOwnsBackbuffer=false;\n"
             "    fClientArenaSlot=-1;\n"
             "    fIsAdmin=(clientHasPrivilege(task,kIOClientPrivilegeAdministrator)==kIOReturnSuccess);\n"
             "    const bool supportedType=igGtClientSurfacesInit(&fSurfaces,type);\n"
             "    if (!supportedType) return false;"),
            ("    fOwner=OSDynamicCast(IntelGtBringup,provider);\n"
             "    if (!fOwner) return false;",
             "    fOwner=OSDynamicCast(IntelGtBringup,provider);\n"
             "    if (!fOwner) return false;\n"
             "    if (!fIsAdmin && !fOwner->fullMetalMultiClientMode()) return false;"),
            ("    const IOReturn backbuffer=closeOwnedBackbuffer();",
             "    if (fOwner && fClientArenaSlot>=0) { fOwner->releaseClientArena(fClientArenaSlot); fClientArenaSlot=-1; }\n"
             "    const IOReturn backbuffer=closeOwnedBackbuffer();"),
            ("    (void)closeOwnedBackbuffer();",
             "    if (fOwner && fClientArenaSlot>=0) { fOwner->releaseClientArena(fClientArenaSlot); fClientArenaSlot=-1; }\n"
             "    (void)closeOwnedBackbuffer();"),
            ("    if (type!=IGGT_BACKBUFFER_MEMORY_TYPE) return kIOReturnUnsupported;",
             "    if (type==IGGT_FULL_ARENA_MEMORY_TYPE) {\n"
             "        if (!fOwner->triangleClientMode()) return kIOReturnUnsupported;\n"
             "        if (fClientArenaSlot>=0) fOwner->releaseClientArena(fClientArenaSlot);\n"
             "        SInt32 slot=-1;\n"
             "        IOMemoryDescriptor *descriptor=fOwner->acquireClientArena(&slot);\n"
             "        if (!descriptor) return kIOReturnNotReady;\n"
             "        fClientArenaSlot=slot;\n"
             "        *memory=descriptor;\n"
             "        return kIOReturnSuccess;\n"
             "    }\n"
             "    if (!fIsAdmin) return kIOReturnNotPrivileged;\n"
             "    if (type!=IGGT_BACKBUFFER_MEMORY_TYPE) return kIOReturnUnsupported;"),
            ("    const bool computeSelector=selector==IGGT_COMPUTE_SQUARE_SELECTOR ||",
             "    if (fOwner->triangleClientMode()) {\n"
             "        if (!fIsAdmin && selector!=IGGT_FULL_RENDER_SELECTOR && selector!=IGGT_FULL_COMPUTE_SELECTOR)\n"
             "            return kIOReturnNotPrivileged;\n"
             "        if (selector==IGGT_TRIANGLE_PROOF_SELECTOR) {\n"
             "            if (!args || args->scalarInputCount!=1 || !args->scalarInput || args->scalarOutputCount ||\n"
             "                args->structureInputSize || args->structureOutputSize || args->structureInputDescriptor ||\n"
             "                args->structureOutputDescriptor || args->structureVariableOutputData ||\n"
             "                args->asyncWakePort || args->asyncReferenceCount || args->scalarInput[0]>1u)\n"
             "                return kIOReturnBadArgument;\n"
             "            return fOwner->runTriangleProof(static_cast<UInt32>(args->scalarInput[0]));\n"
             "        }\n"
             "        if (selector==IGGT_TRIANGLE_DRAW_SELECTOR) {\n"
             "            if (!args || args->scalarInputCount || args->scalarOutputCount ||\n"
             "                !args->structureInput || args->structureInputSize!=sizeof(IgGtTriangleDrawRequest) ||\n"
             "                !args->structureOutput || args->structureOutputSize!=sizeof(IgGtTriangleDrawResponse) ||\n"
             "                args->structureInputDescriptor || args->structureOutputDescriptor ||\n"
             "                args->structureVariableOutputData || args->asyncWakePort || args->asyncReferenceCount)\n"
             "                return kIOReturnBadArgument;\n"
             "            const IOReturn drawResult=fOwner->runTriangleDraw(\n"
             "                *static_cast<const IgGtTriangleDrawRequest *>(args->structureInput),\n"
             "                *static_cast<IgGtTriangleDrawResponse *>(args->structureOutput));\n"
             "            if (drawResult==kIOReturnSuccess)\n"
             "                args->structureOutputSize=sizeof(IgGtTriangleDrawResponse);\n"
             "            return drawResult;\n"
             "        }\n"
             "        if (selector==IGGT_RENDER_PASS_SELECTOR ||\n"
             "            selector==IGGT_HIGHRES_RENDER_SELECTOR ||\n"
             "            selector==IGGT_HIGHRES_PRESENT_SELECTOR ||\n"
             "            selector==IGGT_FULL_RENDER_SELECTOR ||\n"
             "            selector==IGGT_FULL_COMPUTE_SELECTOR) {\n"
             "            if (!args || args->scalarInputCount || args->scalarOutputCount ||\n"
             "                args->structureVariableOutputData || args->asyncWakePort || args->asyncReferenceCount)\n"
             "                return kIOReturnBadArgument;\n"
             "            const size_t inBytes=(selector==IGGT_RENDER_PASS_SELECTOR)\n"
             "                ? sizeof(IgGtRenderPassRequest)\n"
             "                : (selector==IGGT_FULL_RENDER_SELECTOR ? sizeof(IgGtFullRenderRequest)\n"
             "                  : (selector==IGGT_FULL_COMPUTE_SELECTOR ? sizeof(IgGtFullComputeRequest)\n"
             "                                                          : sizeof(IgGtHighResPassRequest)));\n"
             "            const size_t outBytes=(selector==IGGT_RENDER_PASS_SELECTOR)\n"
             "                ? sizeof(IgGtRenderPassResponse)\n"
             "                : (selector==IGGT_HIGHRES_RENDER_SELECTOR ? sizeof(IgGtHighResPassResponse)\n"
             "                  : (selector==IGGT_HIGHRES_PRESENT_SELECTOR ? sizeof(IgGtHighResPresentResponse)\n"
             "                    : (selector==IGGT_FULL_RENDER_SELECTOR ? sizeof(IgGtFullRenderResponse)\n"
             "                                                           : sizeof(IgGtFullComputeResponse))));\n"
             "            const bool descIn=args->structureInputDescriptor!=nullptr;\n"
             "            const bool inlineIn=!descIn && args->structureInput!=nullptr;\n"
             "            const bool descOut=args->structureOutputDescriptor!=nullptr;\n"
             "            const bool inlineOut=!descOut && args->structureOutput!=nullptr;\n"
             "            if ((!inlineIn && !descIn) || (!inlineOut && !descOut)) return kIOReturnBadArgument;\n"
             "            if ((inlineIn && args->structureInputSize!=inBytes) ||\n"
             "                (descIn && (args->structureInputSize!=0u ||\n"
             "                            args->structureInputDescriptor->getLength()!=inBytes)) ||\n"
             "                (inlineOut && (args->structureOutputSize!=outBytes ||\n"
             "                               args->structureOutputDescriptorSize!=0u)) ||\n"
             "                (descOut && (args->structureOutputSize!=0u ||\n"
             "                             args->structureOutputDescriptor->getLength()!=outBytes ||\n"
             "                             args->structureOutputDescriptorSize!=outBytes)))\n"
             "                return kIOReturnBadArgument;\n"
             "            void *reqStorage=nullptr;\n"
             "            void *respStorage=nullptr;\n"
             "            bool inPrepared=false, outPrepared=false;\n"
             "            IOReturn passResult=kIOReturnSuccess;\n"
             "            const void *reqPtr=nullptr;\n"
             "            void *respPtr=nullptr;\n"
             "            do {\n"
             "                if (descIn) {\n"
             "                    reqStorage=IOMalloc(inBytes);\n"
             "                    if (!reqStorage) { passResult=kIOReturnNoMemory; break; }\n"
             "                    if ((passResult=args->structureInputDescriptor->prepare(kIODirectionOut))!=kIOReturnSuccess) break;\n"
             "                    inPrepared=true;\n"
             "                    if (args->structureInputDescriptor->readBytes(0,reqStorage,inBytes)!=inBytes) {\n"
             "                        passResult=kIOReturnIOError; break;\n"
             "                    }\n"
             "                    reqPtr=reqStorage;\n"
             "                } else {\n"
             "                    reqPtr=args->structureInput;\n"
             "                }\n"
             "                if (descOut) {\n"
             "                    respStorage=IOMalloc(outBytes);\n"
             "                    if (!respStorage) { passResult=kIOReturnNoMemory; break; }\n"
             "                    bzero(respStorage,outBytes);\n"
             "                    if ((passResult=args->structureOutputDescriptor->prepare(kIODirectionIn))!=kIOReturnSuccess) break;\n"
             "                    outPrepared=true;\n"
             "                    respPtr=respStorage;\n"
             "                } else {\n"
             "                    respPtr=args->structureOutput;\n"
             "                }\n"
             "                if (selector==IGGT_RENDER_PASS_SELECTOR) {\n"
             "                    passResult=fOwner->runRenderPass(\n"
             "                        *static_cast<const IgGtRenderPassRequest *>(reqPtr),\n"
             "                        *static_cast<IgGtRenderPassResponse *>(respPtr));\n"
             "                } else if (selector==IGGT_HIGHRES_RENDER_SELECTOR) {\n"
             "                    passResult=fOwner->runHighResRenderPass(\n"
             "                        *static_cast<const IgGtHighResPassRequest *>(reqPtr),\n"
             "                        static_cast<IgGtHighResPassResponse *>(respPtr),nullptr);\n"
             "                } else if (selector==IGGT_HIGHRES_PRESENT_SELECTOR) {\n"
             "                    passResult=fOwner->runHighResRenderPass(\n"
             "                        *static_cast<const IgGtHighResPassRequest *>(reqPtr),\n"
             "                        nullptr,static_cast<IgGtHighResPresentResponse *>(respPtr));\n"
             "                } else if (selector==IGGT_FULL_RENDER_SELECTOR) {\n"
             "                    passResult=fOwner->runFullRenderPass(\n"
             "                        *static_cast<const IgGtFullRenderRequest *>(reqPtr),\n"
             "                        *static_cast<IgGtFullRenderResponse *>(respPtr),\n"
             "                        fClientArenaSlot,fIsAdmin);\n"
             "                } else {\n"
             "                    passResult=fOwner->runFullCompute(\n"
             "                        *static_cast<const IgGtFullComputeRequest *>(reqPtr),\n"
             "                        *static_cast<IgGtFullComputeResponse *>(respPtr),\n"
             "                        fClientArenaSlot);\n"
             "                }\n"
             "                if (passResult==kIOReturnSuccess && descOut &&\n"
             "                    args->structureOutputDescriptor->writeBytes(0,respStorage,outBytes)!=outBytes)\n"
             "                    passResult=kIOReturnIOError;\n"
             "            } while (false);\n"
             "            if (outPrepared) {\n"
             "                const IOReturn c=args->structureOutputDescriptor->complete(kIODirectionIn);\n"
             "                if (passResult==kIOReturnSuccess) passResult=c;\n"
             "            }\n"
             "            if (inPrepared) {\n"
             "                const IOReturn c=args->structureInputDescriptor->complete(kIODirectionOut);\n"
             "                if (passResult==kIOReturnSuccess) passResult=c;\n"
             "            }\n"
             "            if (respStorage) IOFree(respStorage,outBytes);\n"
             "            if (reqStorage) IOFree(reqStorage,inBytes);\n"
             "            if (passResult==kIOReturnSuccess) {\n"
             "                if (descOut) args->structureOutputDescriptorSize=outBytes;\n"
             "                else args->structureOutputSize=outBytes;\n"
             "            }\n"
             "            return passResult;\n"
             "        }\n"
             "        return kIOReturnUnsupported;\n"
             "    }\n"
             "    const bool computeSelector=selector==IGGT_COMPUTE_SQUARE_SELECTOR ||"),
        ],
    }
    updated = {}
    for name, replacements in edits.items():
        text = (source / name).read_text(encoding="utf-8")
        for anchor, replacement in replacements:
            text = replace_once(text, anchor, replacement)
        if name == "IntelGtBringup.cpp":
            start = text.index("    bzero(fCPU+Source,4096u);", text.index("if (!stageTriangleImage())"))
            end = text.index("    }\n\n    UInt32 nextTail=0u;", start)
            text = text[:start] + "".join("    " + line if line.strip() else line
                                          for line in text[start:end].splitlines(keepends=True)) + text[end:]
        updated[name] = text

    shutil.copytree(source, destination, ignore=shutil.ignore_patterns("build", "*.bak-*"))
    for name, text in updated.items():
        (destination / name).write_text(text, encoding="utf-8")
    for name in ("IntelGtRcsTriangleState.hpp", "IntelGtRcsTriangleBatch.hpp",
                 "IntelGtRcsTriangleImage.hpp", "IntelGtRcsTriangleRgb.hpp",
                 "IntelGtRcs3dRenderABI.h", "IntelGtRcs3dRender.hpp",
                 "IntelGtRcs3dHighResABI.h", "IntelGtRcs3dHighRes.hpp",
                 "IntelGtRcsFullMetalABI.h", "IntelGtRcsFullMetal.hpp",
                 "IntelGtRcsTriangleProof.inc", "IntelGtRcsTriangleABI.h"):
        shutil.copy2(here / name, destination / name)
    shutil.copy2(shipping / "IntelGtRcs3d.hpp", destination / "IntelGtRcs3d.hpp")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, help="Known-good compute candidate source directory")
    parser.add_argument("destination", type=Path, help="New candidate directory")
    parser.add_argument("--preamble-dir", type=Path, required=True,
                        help="Directory containing IntelGtRcs3d.hpp")
    args = parser.parse_args()
    build_overlay(args.source, args.destination, args.preamble_dir)
