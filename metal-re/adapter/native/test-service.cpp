// SPDX-License-Identifier: MIT
// Run the actual test service against task, mapping and async-port doubles.
// On Tahoe --gpu sends the service's staged requests to the live Stage 4 driver.
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include "IntelGtExecution.hpp"

using namespace IntelGtConnection;
using UInt32=U32;
using SInt32=int;
using IOOptionBits=U32;
using IOByteCount=U64;
using IOReturn=int;
using task_t=unsigned *;
using io_user_reference_t=U64;
using OSAsyncReference64=U64[8];
using IOLock=std::mutex;
struct OSDictionary {};
struct IOExternalMethodDispatch {};
struct IOMemoryDescriptor;
struct IOExternalMethodArguments {
    bool structureVariableOutputData, structureInputDescriptor;
    IOMemoryDescriptor *structureOutputDescriptor;
    U32 structureOutputDescriptorSize, scalarOutputCount, scalarInputCount;
    const U64 *scalarInput;
    U64 *scalarOutput;
    const void *structureInput;
    U32 structureInputSize;
    void *structureOutput;
    U32 structureOutputSize;
    unsigned asyncWakePort, asyncReferenceCount;
    U64 *asyncReference;
};
enum { kIOReturnSuccess, kIOReturnBadArgument, kIOReturnUnsupported, kIOReturnNoResources,
       kIOReturnError, kIOReturnNotReady, kIOReturnNotPermitted, kIOReturnNoMemory, kIOReturnIOError,
       kIOReturnNotPrivileged, kIOReturnAborted };
enum { kIOMemoryMapperNone=0x800, kIODirectionInOut=1, kIODirectionOut=2, kIOMemoryKernelUserShared=2, kIOMemoryPageable=32, kIOMapAnywhere=4, kIOMapReadOnly=8, kIOMapUnique=0x800,
       kIOMemoryPurgeableKeepCurrent=1, kIOMemoryPurgeableNonVolatile=2, kIOMemoryPurgeableVolatile=3, kIOMemoryPurgeableEmpty=4,
       kIOUserNotifyOptionCanDrop=1, THREAD_ABORTSAFE=1, THREAD_AWAKENED=0, kMicrosecondScale=1000, kMillisecondScale=1000000 };
static const char *const kIOClientPrivilegeAdministrator="admin";
static unsigned tasks[3];
static task_t caller=&tasks[1],kernel_task=&tasks[0];
static int references, objects, mappings, readOnlyMaps, uniqueMaps, uniqueUnmaps, releases, slotMask, calls, faultMap, failPass;
static bool enable=true, live, failSend, failArena, isAdmin=true;
static U64 clockTicks=0x100000000ULL;
static std::vector<U64> cookies;
static int vblEvents, txEvents;
static U64 lastTxCookie, lastVblCb, lastVblRc;
static IOLock *IOLockAlloc() { return new IOLock; }
static IOLock *captureGate;
static IOLock *trackedQueueGate;
static unsigned queueGateEntries;
static bool captureLocked;
static unsigned captureUnmaps;
static bool failUnmap;
static bool failBackingPrepare,failBackingComplete;
static void IOLockLock(IOLock *l) {
    if (l==trackedQueueGate) ++queueGateEntries;
    l->lock();
    if (l==captureGate) captureLocked=true;
}
static void IOLockUnlock(IOLock *l) { if (l==captureGate) captureLocked=false; l->unlock(); }
static void IOLockFree(IOLock *l) { delete l; }
static int IOLockSleep(IOLock *, void *, int) { return THREAD_AWAKENED; }
static int IOLockSleepDeadline(IOLock *, void *, U64, int) { return 1; }
static void IOLockWakeup(IOLock *, void *, bool) {}
static void clock_interval_to_deadline(U32 interval, U32 scale, U64 *deadline) { *deadline=clockTicks+U64(interval)*scale; }
static void *IOMallocZero(size_t bytes) { return std::calloc(1,bytes); }
static void IOFree(void *p,size_t) { std::free(p); }
static void task_reference(task_t) { ++references; }
static void task_deallocate(task_t) { --references; }
static task_t current_task() { return caller; }
static void clock_get_uptime(U64 *value) { *value=++clockTicks; }
static bool PE_parse_boot_argn(const char *arg, int *out, size_t n) {
    assert(!std::strcmp(arg,"iggt-native-test") && n==sizeof(int));
    *out=enable;
    return enable;
}
#define bzero(p,n) std::memset(p,0,n)
#define bcopy(s,d,n) std::memcpy(d,s,n)
#define OSDeclareDefaultStructors(t)
#define OSDefineMetaClassAndStructors(t,b)
#define OSDynamicCast(t,p) dynamic_cast<t *>(p)
#define OSSafeReleaseNULL(p) do { if (p) (p)->release(); (p)=nullptr; } while (0)

struct OSObject {
    int refs=1;
    OSObject() { ++objects; }
    virtual ~OSObject() { --objects; }
    virtual void free() {}
    void retain() { ++refs; }
    void release() { if (!--refs) { free(); delete this; } }
};
static OSObject yes, no;
static auto *const kOSBooleanTrue=&yes;
static auto *const kOSBooleanFalse=&no;
struct OSNumber : OSObject {
    U64 value;
    explicit OSNumber(U64 n) : value(n) {}
    U64 unsigned64BitValue() const { return value; }
};
struct IOUserClient;
struct IOService : OSObject {
    std::map<std::string,U64> properties;
    U64 getRegistryEntryID() const { return reinterpret_cast<uintptr_t>(this); }
    void setProperty(const char *key,U64 value,int) { properties[key]=value; }
    void setProperty(const char *key,void *,U32 size) { properties[key]=size; }
    void setProperty(const char *key,const OSObject *obj) { properties[key]=(obj==kOSBooleanTrue) ? 1 : 0; }
    OSObject *copyProperty(const char *key) { return new OSNumber(properties[key]); }
    OSObject *getProperty(const char *key) { return properties[key] ? kOSBooleanTrue : nullptr; }
    bool attach(IOService *) { return true; }
    void detach(IOService *) {}
    void registerService() {}
    virtual bool start(IOService *) { return true; }
    virtual void stop(IOService *) {}
    virtual IOReturn newUserClient(task_t,void *,UInt32,OSDictionary *,IOUserClient **) { return kIOReturnUnsupported; }
};
struct IOUserClient : IOService {
    static IOReturn clientHasPrivilege(void *, const char *) { return isAdmin ? kIOReturnSuccess : kIOReturnNotPrivileged; }
    virtual bool initWithTask(task_t,void *,UInt32,OSDictionary *) { return true; }
    virtual IOReturn clientClose()=0;
    virtual IOReturn connectClient(IOUserClient *)=0;
    virtual IOReturn externalMethod(uint32_t,IOExternalMethodArguments *,IOExternalMethodDispatch * = nullptr,
                                    OSObject * = nullptr,void * = nullptr)=0;
    void terminate() {}
    static void releaseAsyncReference64(U64 *ref) { assert(ref[0]==42 || ref[0]==52 || ref[0]==62); ++releases; }
    static IOReturn sendAsyncResult64WithOptions(U64 *ref,IOReturn status,U64 *args,U32 n,U32 options) {
        assert(!status && options==0u);
        if (n==7) {
            assert(ref[0]==42 && ref[1]==43 && ref[2]==44 && !ref[3]);
            assert(!args[1] && !args[6] && args[3]==1 && args[5]==1 && args[4]>args[2]);
            if (failSend) return kIOReturnError;
            cookies.push_back(args[0]);
            return kIOReturnSuccess;
        }
        if (n==6) {
            assert(ref[0]==52 && ref[1]==53 && ref[2]==54);
            const U64 t0=args[2]|(args[3]<<32), t1=args[4]|(args[5]<<32);
            assert(t0>0 && t1>t0);
            lastVblCb=args[0]; lastVblRc=args[1]; ++vblEvents;
            return kIOReturnSuccess;
        }
        assert(n==11 && ref[0]==62 && ref[1]==63 && ref[2]==64);
        assert((args[1]&0xffffffffULL)==0u && (args[1]>>32)>0u &&
               args[2]>0u && args[3]>0u && args[4]>=args[2] && args[5]>0u && args[6]>0u && args[7]>0u &&
               args[8]==1u);
        lastTxCookie=args[0]; ++txEvents;
        return kIOReturnSuccess;
    }
};
struct IOMemoryMap : OSObject {
    bool *backingMapped=nullptr;
    task_t task;
    U64 address;
    U32 length;
    bool mapped=true,ro,unique;
    IOMemoryMap(task_t t,U64 a,U32 n,bool readOnly,bool isUnique=false)
        : task(t),address(a),length(n),ro(readOnly),unique(isUnique) {
        ++mappings;
        readOnlyMaps+=ro;
        uniqueMaps+=unique;
    }
    IOReturn unmap() {
        assert(mapped);
        if (captureGate) { assert(captureLocked); ++captureUnmaps; }
        if (failUnmap) return kIOReturnIOError;
        if (unique) ++uniqueUnmaps;
        mapped=false; --mappings; readOnlyMaps-=ro;
        return kIOReturnSuccess;
    }
    ~IOMemoryMap() override {
        if (backingMapped) { assert(*backingMapped); *backingMapped=false; }
        if (mapped) { mapped=false; --mappings; readOnlyMaps-=ro; }
    }
    task_t getAddressTask() const { return task; }
    U64 getAddress() const { return address; }
    U32 getLength() const { return length; }
};
struct IOMemoryDescriptor : OSObject {
    int prepared=0;
    unsigned prepareCalls=0,completeCalls=0;
    IOOptionBits purgeState=kIOMemoryPurgeableNonVolatile;
    ~IOMemoryDescriptor() override { assert(!prepared); }
    virtual U32 getLength() const { return 0; }
    U64 testBase=0, testLast=0;
    virtual U64 getPhysicalSegment(IOByteCount off,IOByteCount *len,IOOptionBits options) {
        assert(prepared>0 && len && off<getLength() && options==kIOMemoryMapperNone);
        *len=getLength()-off>Page ? Page : getLength()-off;
        if (!testBase) return 0;
        return testLast && off+*len==getLength() ? testLast : testBase+off;
    }
    virtual IOReturn prepare(U32 dir) { assert(dir==kIODirectionInOut || dir==kIODirectionOut); ++prepareCalls; ++prepared; return kIOReturnSuccess; }
    virtual IOReturn complete(U32 dir) { assert((dir==kIODirectionInOut || dir==kIODirectionOut) && prepared>0); ++completeCalls; --prepared; return kIOReturnSuccess; }
    virtual IOReturn setPurgeable(IOOptionBits newState, IOOptionBits *oldState) {
        if (oldState) *oldState=purgeState;
        if (newState!=kIOMemoryPurgeableKeepCurrent) purgeState=newState;
        return kIOReturnSuccess;
    }
    virtual IOByteCount readBytes(IOByteCount, void *, IOByteCount) { return 0; }
    virtual IOByteCount writeBytes(IOByteCount, const void *, IOByteCount) { return 0; }
    virtual IOMemoryMap *createMappingInTask(task_t,U64,U32,U32,U32) { return nullptr; }
    static IOMemoryDescriptor *withAddressRange(U64,U64,U32,task_t) { return nullptr; }
};
struct IOBufferMemoryDescriptor : IOMemoryDescriptor {
    bool pageable=false, backingMapped=false;
    IOReturn prepare(U32 dir) override {
        if (pageable) {
            assert(dir==kIODirectionInOut && !prepared && !backingMapped);
            if (failBackingPrepare) return kIOReturnNoResources;
        }
        return IOMemoryDescriptor::prepare(dir);
    }
    IOReturn complete(U32 dir) override {
        if (pageable) assert(dir==kIODirectionInOut && prepared==1 && !backingMapped);
        const auto rc=IOMemoryDescriptor::complete(dir);
        return pageable && failBackingComplete ? kIOReturnIOError : rc;
    }
    struct alignas(Page) Block { unsigned char bytes[Page]; };
    Block *pages;
    U32 length;
    explicit IOBufferMemoryDescriptor(U32 n) : pages(new Block[n/Page]),length(n) { assert(n && !(n%Page)); }
    ~IOBufferMemoryDescriptor() override { delete[] pages; }
    void *getBytesNoCopy() const { assert(!pageable || prepared==1); return pages; }
    U32 getLength() const override { return length; }
    IOByteCount readBytes(IOByteCount offset, void *dst, IOByteCount bytes) override {
        assert(prepared>0);
        if (purgeState==kIOMemoryPurgeableEmpty || offset>length || bytes>length-offset) return 0;
        std::memcpy(dst,reinterpret_cast<const unsigned char *>(pages)+offset,bytes);
        return bytes;
    }
    IOByteCount writeBytes(IOByteCount offset, const void *src, IOByteCount bytes) override {
        assert(prepared>0);
        if (purgeState==kIOMemoryPurgeableEmpty || offset>length || bytes>length-offset) return 0;
        std::memcpy(reinterpret_cast<unsigned char *>(pages)+offset,src,bytes);
        return bytes;
    }
    static IOBufferMemoryDescriptor *inTaskWithOptions(task_t t,U32 flags,U32 bytes,U32 align) {
        assert(t==kernel_task && (flags&~U32(kIOMemoryPageable))==(kIODirectionInOut|kIOMemoryKernelUserShared) && align==Page);
        auto *buffer=new IOBufferMemoryDescriptor(bytes);
        buffer->pageable=(flags&kIOMemoryPageable)!=0u;
        return buffer;
    }
    IOMemoryMap *createMappingInTask(task_t t,U64 address,U32 options,U32 offset,U32 bytes) override {
        assert((t==caller || t==kernel_task) && !address && !offset && length>=bytes && (options&kIOMapAnywhere));
        if (faultMap && !--faultMap) t=(t==caller) ? kernel_task : caller;
        auto *map=new IOMemoryMap(t,reinterpret_cast<uintptr_t>(pages),bytes,options&kIOMapReadOnly,options&kIOMapUnique);
        if (pageable) {
            assert(prepared==1 && !backingMapped);
            backingMapped=true;
            map->backingMapped=&backingMapped;
        }
        return map;
    }
};
struct IOSurface : OSObject {
    U32 width, height, pitch, bpp, alloc;
    U32 planeCount=1;
    struct Plane { U32 w, h, p, b, off, sz; };
    Plane planes[4]={};
    task_t ownerTask;
    IOBufferMemoryDescriptor *md;
    IOSurface(U32 w,U32 h,U32 p,U32 b,U32 a,task_t t)
        : width(w),height(h),pitch(p),bpp(b),alloc(a),ownerTask(t),
          md(new IOBufferMemoryDescriptor((a+Page-1)&~U32(Page-1))) {
        planes[0]={w,h,p,b,0,a};
    }
    ~IOSurface() override { md->release(); }
    size_t getWidth() const { return width; }
    size_t getHeight() const { return height; }
    size_t getBytesPerRow() const { return pitch; }
    size_t getBytesPerElement() const { return bpp; }
    size_t getAllocSize() const { return alloc; }
    U32 getPlaneCount() const { return planeCount; }
    size_t getPlaneWidth(U32 i) const { return i<planeCount ? planes[i].w : 0; }
    size_t getPlaneHeight(U32 i) const { return i<planeCount ? planes[i].h : 0; }
    size_t getPlaneBytesPerRow(U32 i) const { return i<planeCount ? planes[i].p : 0; }
    size_t getPlaneBytesPerElement(U32 i) const { return i<planeCount ? planes[i].b : 0; }
    size_t getPlaneBase(U32) const { return 0; }
    size_t getPlaneOffset(U32 i) const { return i<planeCount ? planes[i].off : 0; }
    size_t getPlaneSize(U32 i) const { return i<planeCount ? planes[i].sz : 0; }
    IOMemoryDescriptor *getMemoryDescriptor() const { return md; }
};
struct IOSurfaceRoot : IOService {
    std::map<U32,IOSurface *> table;
    static IOSurfaceRoot *instance;
    static IOSurfaceRoot *root() { return instance; }
    IOSurface *lookupSurface(U32 id, task_t task) {
        auto it=table.find(id);
        if (it==table.end() || it->second->ownerTask!=task) return nullptr;
        it->second->retain();
        return it->second;
    }
};
IOSurfaceRoot *IOSurfaceRoot::instance=nullptr;
#ifdef __APPLE__
extern bool submitHardware(unsigned char *,const IgGtFullComputeRequest &,IgGtFullComputeResponse &);
#endif
struct IntelGtBringup : IOService {
    unsigned char *arena=nullptr;
    IntelGtBringup() {
        properties={{"GTBringupStage",4},{"GTBringupMcrVendorId",0x8086},{"GTBringupMcrDeviceId",0x9a68},
            {"GTBringupMcrDssMask",1},{"GTBringupMcrSliceEnable0",1},{"GTBringupMcrL3BankMask",15},
            {"GTBringupMcrSamplesStable",1},{"GTRcsFullArenaReady",1},{IGGT_FULL_COMPUTE_CAPABILITY,1},
            {IGGT_FULL_MULTI_CAPABILITY,1}};
    }
    bool fullMetalMultiClientMode() { return true; }
    bool triangleClientMode() { return true; }
    bool dirtyCodeTail=false;
    U32 lastCodeTailNonZero=0u;
    IOMemoryDescriptor *acquireClientArena(int *slot) {
        *slot=(slotMask&1) ? 1 : 0;
        if (*slot && failArena) { *slot=-1; return nullptr; }
        assert(!(slotMask&(1<<*slot)));
        slotMask|=1<<*slot;
        auto *p=new IOBufferMemoryDescriptor(*slot ? IGGT_FULL_ARENA_BYTES : Page);
        if (*slot) {
            arena=static_cast<unsigned char *>(p->getBytesNoCopy());
            if (dirtyCodeTail) std::memset(arena+IGGT_FULL_CODE_OFFSET+IGGT_FULL_CUSTOM_CODE_MIN,0xFF,512u);
        }
        return p;
    }
    void releaseClientArena(int slot) {
        assert(slot>=0 && slot<=1 && (slotMask&(1<<slot)));
        slotMask&=~(1<<slot);
        if (slot) arena=nullptr;
    }
    IgGtFullComputeRequest *lastComputeReq=nullptr;
    U32 lastComputeTexInWord=0;
    IOReturn runFullCompute(const IgGtFullComputeRequest &req,IgGtFullComputeResponse &resp,int slot) {
        assert(slot==1 && slotMask==2 && arena);
        ++calls;
        if (calls==failPass) return kIOReturnIOError;
        if (lastComputeReq) {
            *lastComputeReq=req;
            if ((req.flags & IGGT_FULL_COMPUTE_BIND_TEX)!=0u && req.texInWidth && req.texInHeight)
                std::memcpy(&lastComputeTexInWord,arena+IGGT_FULL_TEX_OFFSET+req.texInOffset,4u);
            U32 outSentinel=0xCAFEBABEu;
            std::memcpy(arena+IGGT_FULL_DATA_OFFSET,&outSentinel,4u);
            resp.groupsExecuted=req.groupCountX*req.groupCountY*(req.groupCountZ ? req.groupCountZ : 1u);
            resp.passIndex=resp.fenceValue=calls;
            return kIOReturnSuccess;
        }
        assert(req.groupCountX*32==req.inBufBytes && req.outBufBytes==req.inBufBytes);
        assert(req.threadsPerGroup==1 && req.groupCountY==1 && req.flags==IGGT_FULL_FLAG_FLUSH_CODE);
#ifdef __APPLE__
        if (live) return submitHardware(arena,req,resp) ? kIOReturnSuccess : kIOReturnIOError;
#endif
        auto *data=arena+IGGT_FULL_DATA_OFFSET;
        auto *dst=data+req.outBufOffset;
        if (req.csCodeOffset==CopyCode) std::memcpy(dst,data,req.inBufBytes);
        else {
            assert(req.csCodeOffset==FillCode);
            for (U32 i=0;i<req.outBufBytes;i+=4) std::memcpy(dst+i,req.paramsBits,4);
        }
        resp.groupsExecuted=req.groupCountX;
        resp.passIndex=resp.fenceValue=calls;
        return kIOReturnSuccess;
    }
    IOReturn scanoutPlaneSize32(U32 *w, U32 *h) {
        if (w) *w=1920u;
        if (h) *h=1080u;
        return kIOReturnSuccess;
    }
    IgGtFullRenderRequest *lastRenderReq=nullptr;
    U32 lastRenderVerts[32*8]={};
    U32 lastRenderA64Verts[16*16]={};
    U32 lastPresentColor0=0u;
    U32 testTileByteOffset=0u;
    bool markScissors=false;
    U32 renderedOffset=0u, sampledOffset=0u, sampledValue=0u;
    IOReturn runFullRenderPass(const IgGtFullRenderRequest &req,IgGtFullRenderResponse &resp,int slot,bool) {
        assert(slot==1 && slotMask==2 && arena);
        ++calls;
        if (calls==failPass) return kIOReturnIOError;
        if (lastRenderReq) *lastRenderReq=req;
        std::memcpy(lastRenderVerts,arena+IGGT_FULL_DATA_OFFSET,sizeof(lastRenderVerts));
        std::memcpy(lastRenderA64Verts,arena+IGGT_FULL_DATA_OFFSET+0x100000u,sizeof(lastRenderA64Verts));
        std::memcpy(&lastPresentColor0,arena+IGGT_FULL_COLOR_OFFSET,4u);
        lastCodeTailNonZero=0u;
        if (req.flushCodeBytes && req.flushCodeOffset+req.flushCodeBytes+128u<=IGGT_FULL_CODE_BYTES) {
            const unsigned char *tail=arena+IGGT_FULL_CODE_OFFSET+req.flushCodeOffset+req.flushCodeBytes;
            for (U32 b=0;b<128u;++b) if (tail[b]!=0u) ++lastCodeTailNonZero;
        }
        if (req.drawCount && (req.flags & IGGT_FULL_FLAG_READBACK_COLOR)) {
            auto *col=reinterpret_cast<U32 *>(arena+igGtFullColorOffset(&req));
            if (req.flags&IGGT_FULL_FLAG_POOL_COLOR) renderedOffset=igGtFullColorOffset(&req);
            if (req.draws[0].drawFlags&IGGT_FULL_DRAW_USE_TEX) {
                sampledOffset=req.texBaseOffset+req.draws[0].texOffset;
                std::memcpy(&sampledValue,arena+sampledOffset,4u);
            }
            if (markScissors && (req.flags&IGGT_FULL_FLAG_RESIDENT_COLOR)) {
                const auto &d=req.draws[0];
                assert(d.scissorEnable && d.scissorMaxX<req.width && d.scissorMaxY<req.height);
                col[d.scissorMinY*(req.rtPitchBytes/4u)+d.scissorMinX]=0xffabcde0u;
                col[d.scissorMaxY*(req.rtPitchBytes/4u)+d.scissorMaxX]=0xffabcde1u;
                col[0]=0xffbadbadu; // poison outside both rectangles; must never reach the owner
            } else col[0]=0xFF112233u;
            if (testTileByteOffset) {
                assert((req.flags&IGGT_FULL_FLAG_RT_TILEY) && testTileByteOffset<IGGT_FULL_COLOR_BYTES);
                assert(col[testTileByteOffset/4u]==0x01234567u);
                col[testTileByteOffset/4u]=0xff227744u;
            }
        }
        resp.width=req.width;
        resp.height=req.height;
        resp.presented=(req.flags & IGGT_HIGHRES_FLAG_PRESENT_SCANOUT) ? 1u : 0u;
        resp.passIndex=resp.fenceValue=calls;
        return kIOReturnSuccess;
    }
};

static const char *callerName="test-service";
static void proc_selfname(char *out,int size) { std::snprintf(out,size,"%s",callerName); }
#define IGGT_NATIVE_HOST_TEST
#include "IntelGtNativeTest.cpp"

static IOUserClient *openClient(IntelGtNativeTest &test,U32 type,bool expect=true) {
    IOUserClient *p=nullptr;
    const auto result=test.newUserClient(caller,nullptr,type,nullptr,&p);
    assert((!result)==expect && !!p==expect);
    return p;
}
static void closeClient(IOUserClient *p) { assert(!p->clientClose()); p->release(); }
static int method(IOUserClient *p,U32 selector,const void *in,U32 bytes,void *out,U32 size,const U64 *scalar=nullptr) {
    IOExternalMethodArguments args={};
    args.structureInput=in; args.structureInputSize=bytes;
    args.structureOutput=out; args.structureOutputSize=size;
    args.scalarInput=scalar; args.scalarInputCount=!!scalar;
    return p->externalMethod(selector,&args);
}
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wframe-larger-than"
#endif
void testService(IntelGtNativeTest &test) {
    openClient(test,0,false);
    {
        const int before=objects;
        callerName="mediaanalysisd";
        for (U32 type : {Device,Shared,Queue}) {
            IOUserClient *client=nullptr;
            assert(test.newUserClient(caller,nullptr,type,nullptr,&client)==kIOReturnUnsupported && !client);
            assert(!mappings && !references && !test.clients && objects==before);
        }
        assert(test.properties.at("NativeMediaClientRefusals")==3 && !test.submitRejects);
        callerName="mediaanalysisd-helper";
        auto *allowed=openClient(test,Device);
        closeClient(allowed);
        assert(test.properties.at("NativeMediaClientRefusals")==3 && !test.clients && !mappings && !references);
        callerName="test-service";
    }
    for (int i : {1,2}) {
        faultMap=i;
        openClient(test,Shared,false);
        assert(!mappings && !references && !test.properties["NativeOpenClients"]);
    }
    auto *device=openClient(test,Device), *shared=openClient(test,Shared), *q=openClient(test,Queue);
    assert(mappings==3 && readOnlyMaps==2);
    Ring ring={};
    assert(!method(shared,10,nullptr,0,&ring,sizeof(ring)));
    auto *head=reinterpret_cast<U32 *>(ring.consumer);
    assert(head[0]==1 && head[1]==Entries && *reinterpret_cast<U32 *>(ring.producer)==1);
    assert(ring.records==ring.producer+Page);
    ++caller;
    assert(method(shared,10,nullptr,0,&ring,sizeof(ring))==kIOReturnNotReady);
    auto *foreign=openClient(test,Shared);
    --caller;
    assert(q->connectClient(foreign)==kIOReturnNotPermitted);
    closeClient(foreign);
    assert(q->connectClient(device) && !q->connectClient(shared) && q->connectClient(shared));
    U64 refs[]={42,43,44};
    IOExternalMethodArguments async={};
    async.asyncWakePort=42; async.asyncReferenceCount=3; async.asyncReference=refs;
    assert(!q->externalMethod(0,&async) && q->externalMethod(0,&async));
    refs[0]=0;
    ResourceRequest r={};
    r.shape=BufferShape; r.options=ApplicationBuffer; r.length=65536;
    unsigned char raw[IntelRequestBytes]={};
    auto allocate=[&](ResourceReply &out) {
        std::memcpy(raw,&r,sizeof(r));
        return method(shared,0,raw,sizeof(raw),&out,sizeof(out));
    };
    ResourceReply a={},b={};
    {
        // Stronger than a size-only hit: poison the last payload byte, drop
        // the mapping, then require a zeroed allocation with a new handle.
        const auto oldCreated=test.backing.created,oldHits=test.backing.reused;
        const auto initialFailures=test.allocFails;
        const auto baseline=objects;
        auto *one=openClient(test,Shared);
        auto *two=openClient(test,Shared);
        auto *sh=static_cast<IOAccelIntelGtUserClient *>(one);
        auto make=[&](IOUserClient *client,U32 len,ResourceReply &out) {
            auto req=r; req.length=len; std::memcpy(raw,&req,sizeof(req));
            return method(client,0,raw,sizeof(raw),&out,sizeof(out));
        };
        auto drop=[](IOUserClient *client,const ResourceReply &obj) {
            U64 id=reinterpret_cast<ResourceState *>(obj.shared)->id;
            assert(!method(client,1,nullptr,0,nullptr,0,&id));
            assert(method(client,1,nullptr,0,nullptr,0,&id)!=kIOReturnSuccess);
        };
        constexpr U32 len=65536u;
        ResourceReply first={},second={},other={};
        const int initialMaps=mappings;
        assert(!make(one,len,first));
        std::memset(reinterpret_cast<void *>(first.data),0xa5,len);
        auto *held=sh->storage->buffers[0].map.buffer;
        assert(held->pageable && held->prepared==1 && held->backingMapped);
        drop(one,first);
        assert(!test.poolBytes && test.backing.cached==len+Page && sh->spares.count==1u && mappings==initialMaps);
        assert(!held->prepared && !held->backingMapped);
        assert(!make(two,len,other) && test.backing.reused==oldHits && test.backing.cached==len+Page);
        assert(!make(one,len,second) && sh->storage->buffers[1].map.buffer==held);
        assert(held->prepared==1 && held->backingMapped);
        assert(test.backing.reused==oldHits+1u && test.backing.created==oldCreated+2u && !test.backing.cached);
        assert(first.gpu!=second.gpu && first.trace!=second.trace && reinterpret_cast<ResourceState *>(second.shared)->id==2u);
        const auto *payload=reinterpret_cast<const unsigned char *>(second.data);
        for (U32 i=0;i<len;++i) assert(!payload[i]);
        failUnmap=true;
        drop(one,second);
        failUnmap=false;
        assert(!sh->spares.count && !test.backing.cached && test.backing.unmapErrors==1u);
        drop(two,other);
        assert(test.backing.cached==len+Page && !test.poolBytes);
        faultMap=1;
        ResourceReply broken={};
        assert(make(two,len,broken)==kIOReturnNoResources && !broken.data && !test.backing.cached && !test.poolBytes);
        const auto errors=test.allocFails;
        const auto oldBudget=test.poolBytes;
        test.poolBytes=AllPoolsBudget-len;
        assert(make(one,len,broken)==kIOReturnNoResources && test.poolBytes==AllPoolsBudget-len && !test.backing.cached);
        assert(test.allocFails==errors+1u);
        test.poolBytes=oldBudget;
        assert(!make(one,len,second)); drop(one,second);
        assert(!make(one,len*2u,second)); drop(one,second);
        assert(sh->spares.count==2u && test.backing.cached==3u*len+2u*Page);
        closeClient(one); closeClient(two);
        assert(!test.backing.cached && !test.poolBytes && objects==baseline && mappings==3);
        assert(test.allocFails==initialFailures+2u);
        BackingStats stats={}; BackingCache cache={}; cache.stats=&stats;
        cache.put(new IOBufferMemoryDescriptor(Page),(1ull<<32)+Page);
        assert(!stats.cached && objects==baseline);
        stats.cached=BackingCache::GlobalLimit;
        cache.put(new IOBufferMemoryDescriptor(Page),Page);
        assert(!cache.count && objects==baseline);
        stats.cached=0;
        for (U32 i=0;i<BackingCache::Slots+1u;++i) cache.put(new IOBufferMemoryDescriptor(Page),Page);
        assert(cache.count==BackingCache::Slots && stats.cached==Page*BackingCache::Slots);
        cache.clear(); assert(!cache.count && !cache.bytes && !stats.cached && objects==baseline);
        // Preparation belongs to a live mapping. An idle spare is unwired;
        // a failed preparation, client map or completion cannot feed the cache.
        Mapping m={};
        assert(m.open(caller,Page) && !m.buffer->pageable && !m.preparedBacking);
        m.close();
        assert(m.open(caller,2u*Page,false,&cache));
        m.recycle=&cache; m.close(); m.close();
        assert(stats.prepared==1u && stats.completed==1u && cache.count==1u);
        failBackingPrepare=true;
        assert(!m.open(caller,2u*Page,false,&cache));
        failBackingPrepare=false;
        assert(!cache.count && stats.prepareErrors==1u && stats.completed==1u && !m.buffer && !m.region.cpu);
        faultMap=1;
        assert(!m.open(caller,2u*Page,false,&cache));
        assert(stats.prepared==2u && stats.completed==2u && !cache.count && objects==baseline);
        assert(m.open(caller,2u*Page,false,&cache));
        failBackingComplete=true;
        m.recycle=&cache; m.close(); m.close();
        failBackingComplete=false;
        assert(!cache.count && stats.prepared==3u && stats.completed==2u && stats.completeErrors==1u);
        assert(!m.preparedBacking && !m.buffer && objects==baseline && mappings==3);
        assert(test.backing.prepared==test.backing.completed && !test.backing.completeErrors && !test.backing.prepareErrors);
    }
    faultMap=1;
    assert(allocate(a)==kIOReturnNoResources && mappings==3 && !a.data);
    assert(!allocate(a) && !allocate(b) && a.gpu!=b.gpu && a.trace!=b.trace);
    assert(reinterpret_cast<ResourceState *>(a.shared)->id==1 && reinterpret_cast<ResourceState *>(b.shared)->id==2);
    // Shared selector 4 (IOAccelResourceSetPurgeable): 2 scalar inputs -> 1 scalar output!
    {
        U64 pin[2]={1u,3u}, pout=0;
        IOExternalMethodArguments pargs={};
        pargs.scalarInput=pin; pargs.scalarInputCount=2;
        pargs.scalarOutput=&pout; pargs.scalarOutputCount=1;
        assert(shared->externalMethod(4,&pargs)==kIOReturnSuccess && pout==2u);
        pin[1]=2u; pout=0;
        assert(shared->externalMethod(4,&pargs)==kIOReturnSuccess && pout==3u);
    }
    r.length=TestBudget;
    ResourceReply refused={};
    assert(allocate(refused)==kIOReturnNoResources && !refused.data);
    U64 bytes=CommandBytes;
    ShmemReply list={},cmd={};
    assert(!method(shared,7,nullptr,0,&list,sizeof(list),&bytes));
    assert(!method(shared,7,nullptr,0,&cmd,sizeof(cmd),&bytes));
    {
        // Shared selector 12 (IOAccelSharedAllocateFenceMemory) through externalMethod.
        U64 wantFences=256u, gotFences=0u;
        assert(!method(shared,12,&wantFences,sizeof(wantFences),&gotFences,sizeof(gotFences)) && gotFences==256u);
        wantFences=0u;
        assert(method(shared,12,&wantFences,sizeof(wantFences),&gotFences,sizeof(gotFences))==kIOReturnBadArgument);
        // Metal doubles a full segment list and aborts when the larger one is refused.
        auto *shClient=static_cast<IOAccelIntelGtUserClient *>(shared);
        const U32 usedBefore=shClient->storage->used;
        for (U64 grown=2u*CommandBytes;grown<=MaxCommandBytes;grown*=2u) {
            ShmemReply big={};
            assert(!method(shared,7,nullptr,0,&big,sizeof(big),&grown));
            assert(big.bytes==grown && shClient->storage->list(big.id)->bytes==grown);
            assert(shClient->storage->used==usedBefore+grown && test.poolBytes==shClient->storage->used);
            U64 gone=big.id;
            assert(!method(shared,8,nullptr,0,nullptr,0,&gone));
            assert(shClient->storage->used==usedBefore && test.poolBytes==usedBefore);
        }
        for (U64 bad : {U64(CommandBytes)-Page,U64(CommandBytes)+4u,U64(MaxCommandBytes)+Page,1ULL<<32}) {
            ShmemReply none={};
            assert(method(shared,7,nullptr,0,&none,sizeof(none),&bad) && !none.address);
        }
    }
    U32 entries[98]={2,0,1,0x80000188,3,0,0,228,4,4};
    entries[10]=13; entries[32]=14; entries[54]=1; entries[76]=2;
    entries[60]=entries[82]=65536; entries[72]=entries[94]=0x15;
    U32 words[]={0x10000,28,0,0,0,0,0,0x30002,48,0,16,0x73737373,16384,192,4,0,0,512,1,
        0x30003,112,0,0,0,0,0,0,16,24,64,4096,2,4096,384,4096,2,4096,0x143,0x10000,
        0,0,0,0,0,0,4096,1,0x10001,40,0,56,1,0,0,0,0,0};
    auto *src=reinterpret_cast<unsigned char *>(a.data), *dst=reinterpret_cast<unsigned char *>(b.data);
    std::memset(src,0xa5,65536); std::memset(dst,0x5a,65536);
    std::memcpy(reinterpret_cast<void *>(list.address),entries,sizeof(entries));
    Submission request={0,1,cmd.id,list.id,0x202,0x303};
    auto submit=[&]() {
        std::memcpy(reinterpret_cast<void *>(cmd.address),words,sizeof(words));
        return method(q,1,&request,sizeof(request),nullptr,0);
    };
    words[19]=0x40002;
    assert(submit()==kIOReturnUnsupported && src[192]==0xa5 && !calls && cookies.empty());
    words[19]=0x30003;
    failArena=true;
    assert(submit()==kIOReturnIOError && !slotMask && !calls);
    failArena=false;
    failPass=1;
    assert(submit()==kIOReturnIOError && !slotMask && cookies.empty() && src[192]==0xa5);
    assert(!submit() && !slotMask && cookies.size()==2 && cookies[0]==0x202 && cookies[1]==0x303);
    assert(test.properties["NativeSubmissions"]==1 && test.properties["NativeComputePasses"]==2 &&
           test.properties["NativeNotifications"]==2);
    for (unsigned i=0;i<65536;++i) {
        assert(src[i]==(i>=192 && i<2240 ? 0x73 : 0xa5));
        assert(dst[i]==(i<384 || i>=4480 ? 0x5a : i>=512 && i<2560 ? 0x73 : 0xa5));
    }
    if (!live) {
        failSend=true;
        assert(submit()==kIOReturnError && !slotMask && cookies.size()==2);
        failSend=false;
    }
    // Second submission on same queue (seq=4/5) with strided 2D linear texture copy!
    entries[0]=4; entries[4]=5;
    entries[7]=180;
    U32 texCopy[]={
        0x10000,28,0,0,0,0,0,
        0x30003,112,0,0,0,0,0,0,
        16,24, 512,48,16,192, 1024,64,32,256,
        GenFmtBGRA8Unorm,0x00040000,0x00010000,0, 0,0, 8,4, 32,16,
        0x10001,40,0,56,1,0,0,0,0,0
    };
    std::memset(src,0x33,65536); std::memset(dst,0x44,65536);
    for (U32 y=0;y<16;++y) for (U32 x=0;x<128;++x) src[512+y*192+x]=static_cast<unsigned char>((x+y*13u)&0xffu);
    std::memcpy(reinterpret_cast<void *>(list.address),entries,sizeof(entries));
    std::memcpy(reinterpret_cast<void *>(cmd.address),texCopy,sizeof(texCopy));
    const size_t beforeCookies=cookies.size();
    assert(!method(q,1,&request,sizeof(request),nullptr,0) && !slotMask && cookies.size()==beforeCookies+2);
    for (U32 y=0;y<16;++y) {
        assert(!std::memcmp(dst+1024+(4+y)*256+8*4,src+512+y*192,128));
        assert(dst[1024+(4+y)*256+8*4-1]==0x44 && dst[1024+(4+y)*256+8*4+128]==0x44);
    }
    // Wave 121: Admin-only BAR2 scanout capture client ('SCAP') privilege check, capture reply & teardown.
    {
        IOUserClient *cap=nullptr;
        isAdmin=false;
        assert(test.newUserClient(caller,nullptr,IGGT_SCANOUT_CAPTURE_CLIENT_TYPE,nullptr,&cap)==kIOReturnNotPrivileged && !cap);
        isAdmin=true;
        assert(test.newUserClient(caller,nullptr,IGGT_SCANOUT_CAPTURE_CLIENT_TYPE,nullptr,&cap)==kIOReturnSuccess && cap);
        ScanoutCaptureReply rep={};
        assert(method(cap,0,nullptr,0,&rep,sizeof(rep))==kIOReturnSuccess);
        assert(rep.userAddress && rep.width==1920u && rep.height==1080u && rep.pitch==7680u && rep.bytes==1920u*1080u*4u);
        assert(method(cap,1,nullptr,0,&rep,sizeof(rep))==kIOReturnBadArgument);
        assert(method(cap,0,nullptr,0,&rep,sizeof(rep)-4)==kIOReturnBadArgument);
        captureGate=test.presentGate;
        const auto clients=test.clients;
        assert(!cap->clientClose() && !captureLocked && captureUnmaps==1u && test.clients==clients-1u);
        assert(method(cap,0,nullptr,0,&rep,sizeof(rep))==kIOReturnNotReady);
        cap->release();
        assert(!captureLocked && captureUnmaps==1u && test.clients==clients-1u);
        captureGate=nullptr;
    }
    // Third submission: empty synchronizeResource: (seq=6/7, 0 GPU passes).
    U32 syncEntries[54]={6,0,1,0x800000d8,7,0,0,68,2,2};
    syncEntries[10]=13; syncEntries[32]=14;
    U32 syncWords[]={0x10000,28,0,0,0,0,0, 0x10001,40,0,56,1,0,0,0,0,0};
    std::memcpy(reinterpret_cast<void *>(list.address),syncEntries,sizeof(syncEntries));
    std::memcpy(reinterpret_cast<void *>(cmd.address),syncWords,sizeof(syncWords));
    const int callsBeforeSync=calls;
    assert(!method(q,1,&request,sizeof(request),nullptr,0) && calls==callsBeforeSync && cookies.size()==beforeCookies+4);

    // Fourth submission: batched 2-command-buffer IOAccelCommandQueueSubmitArgs (56 bytes: 8 + 2*24)!
    {
        unsigned char batchSub[56]={};
        const U32 bFlags=0x30e901d2u, bCount=2u;
        std::memcpy(batchSub+0,&bFlags,4);
        std::memcpy(batchSub+4,&bCount,4);
        const U64 c1s=0x501, c1c=0x502, c2s=0x601, c2c=0x602;
        std::memcpy(batchSub+8,&cmd.id,4);  std::memcpy(batchSub+12,&list.id,4);
        std::memcpy(batchSub+16,&c1s,8);    std::memcpy(batchSub+24,&c1c,8);
        std::memcpy(batchSub+32,&cmd.id,4); std::memcpy(batchSub+36,&list.id,4);
        std::memcpy(batchSub+40,&c2s,8);    std::memcpy(batchSub+48,&c2c,8);
        const size_t ckBefore=cookies.size();
        // Negative controls: bad count (0 / 17) & mismatched length must refuse cleanly
        const U32 zeroCnt=0u, bigCnt=17u;
        std::memcpy(batchSub+4,&zeroCnt,4);
        assert(method(q,1,batchSub,sizeof(batchSub),nullptr,0)==kIOReturnBadArgument);
        std::memcpy(batchSub+4,&bigCnt,4);
        assert(method(q,1,batchSub,sizeof(batchSub),nullptr,0)==kIOReturnBadArgument);
        std::memcpy(batchSub+4,&bCount,4);
        assert(method(q,1,batchSub,sizeof(batchSub)-4,nullptr,0)==kIOReturnBadArgument);
        // Valid 2-entry batched submission delivers all 4 completion cookies in exact order!
        assert(!method(q,1,batchSub,sizeof(batchSub),nullptr,0) && cookies.size()==ckBefore+4);
        assert(cookies[ckBefore+0]==c1s && cookies[ckBefore+1]==c1c &&
               cookies[ckBefore+2]==c2s && cookies[ckBefore+3]==c2c);
    }

    // Kernel-side IOSurface (kind=0x82) lookup, task ownership check, strided 2D blit & cleanup!
    auto *surfRoot=new IOSurfaceRoot;
    IOSurfaceRoot::instance=surfRoot;
    auto *kSurf=new IOSurface(64,32,256,4,8192,caller);
    surfRoot->table[47]=kSurf;
    unsigned char sraw[IntelRequestBytes]={};
    auto setW=[&](U32 off,U32 v){ std::memcpy(sraw+off,&v,4); };
    setW(0x000,IOSurfaceKind); setW(0x008,(32u<<16)|64u); setW(0x00c,1u);
    setW(0x020,ColorShape); setW(0x024,DriverStorage); setW(0x040,47u);
    setW(0x070,256u); setW(0x080,(4u<<16)|1u); setW(0x084,0x000300c0u);
    setW(0xe78,256u); setW(0xe80,GenFmtBGRA8Unorm);
    // Mismatched pitch & foreign surface ID must refuse with zero leaked mappings!
    const int mapsBeforeSurf=mappings;
    setW(0x040,99u);
    ResourceReply srep={};
    assert(method(shared,0,sraw,sizeof(sraw),&srep,sizeof(srep))==kIOReturnNoResources && mappings==mapsBeforeSurf);
    setW(0x040,47u);
    faultMap=2; // fail metadata mapping after user mapping -> clean rollback!
    assert(method(shared,0,sraw,sizeof(sraw),&srep,sizeof(srep))==kIOReturnNoResources &&
           mappings==mapsBeforeSurf && kSurf->refs==1 && !kSurf->md->prepared);
    assert(!method(shared,0,sraw,sizeof(sraw),&srep,sizeof(srep)) && srep.data &&
           kSurf->refs==2 && !kSurf->md->prepared && mappings==mapsBeforeSurf+2);
    const U32 surfResID=reinterpret_cast<ResourceState *>(srep.shared)->id;
    assert(surfResID==3);
    // Blit buffer(id=1) -> kernel IOSurface(id=3) subrect (8,4) size (32,16) on sequence 8/9!
    U32 surfList[98]={8,0,1,0x80000188,9,0,0,180,4,4};
    surfList[10]=13; surfList[32]=14; surfList[54]=1; surfList[76]=surfResID;
    surfList[60]=65536; surfList[82]=8192; surfList[72]=0x14; surfList[94]=0x15;
    U32 surfCmd[]={
        0x10000,28,0,0,0,0,0,
        0x30003,112,0,0,0,0,0,0,
        16,24, 512,48,16,192, 0,64,32,256,
        GenFmtBGRA8Unorm,0x00040000,0x00010000,0, 0,0, 8,4, 32,16,
        0x10001,40,0,56,1,0,0,0,0,0
    };
    auto *surfBytes=static_cast<unsigned char *>(kSurf->md->getBytesNoCopy());
    std::memset(surfBytes,0xaa,8192);
    std::memcpy(reinterpret_cast<void *>(list.address),surfList,sizeof(surfList));
    std::memcpy(reinterpret_cast<void *>(cmd.address),surfCmd,sizeof(surfCmd));
    assert(!method(q,1,&request,sizeof(request),nullptr,0) && !slotMask && !kSurf->md->prepared);
    for (U32 y=0;y<16;++y) {
        assert(!std::memcmp(surfBytes+(4+y)*256+8*4,src+512+y*192,128));
        assert(surfBytes[(4+y)*256+8*4-1]==0xaa && surfBytes[(4+y)*256+8*4+128]==0xaa);
    }
    // Purged IOSurface negative control (exact iconservicesagent Kernel-2026-12-16-160759/162019 regression!):
    // writing to an emptied IOSurface must refuse cleanly via IOMemoryDescriptor::writeBytes without touching memory!
    kSurf->md->purgeState=kIOMemoryPurgeableEmpty;
    std::memset(surfBytes,0xee,8192);
    assert(method(q,1,&request,sizeof(request),nullptr,0)==kIOReturnIOError && !slotMask && !kSurf->md->prepared);
    for (U32 i=0;i<8192;++i) assert(surfBytes[i]==0xee);
    kSurf->md->purgeState=kIOMemoryPurgeableNonVolatile;
    U64 sid=surfResID;
    assert(!method(shared,1,nullptr,0,nullptr,0,&sid) && mappings==mapsBeforeSurf &&
           kSurf->refs==1 && !kSurf->md->prepared);
    {
        // Open both planes through the user-client ABI. A test that assigns
        // surfacePlaneOffset by hand cannot catch a wrong userspace address.
        constexpr U32 pitch=320u, ySize=32u*pitch, uvSize=16u*pitch;
        constexpr U32 gap=4096u, uvStart=ySize+gap;
        auto *video=new IOSurface(128,32,pitch,2,uvStart+uvSize,caller);
        video->planeCount=2;
        video->planes[0]={128,32,pitch,2,0,ySize};
        video->planes[1]={64,16,pitch,4,uvStart,uvSize};
        surfRoot->table[48]=video;
        auto *base=static_cast<unsigned char *>(video->md->getBytesNoCopy());
        std::memset(base,0x3c,uvStart+uvSize);
        ResourceReply rep[2]={};
        U64 ids[2]={};
        for (U32 p : {1u,0u}) {
            const auto &plane=video->planes[p];
            const U32 fmt=p ? GenFmtRG16Unorm : GenFmtR16Unorm;
            setW(8,(plane.h<<16)|plane.w); setW(0x20,(plane.b<<24)|0x101u);
            setW(0x40,48u); setW(0x44,p); setW(0x70,pitch);
            setW(0x80,(plane.b<<16)|1u); setW(0x84,fmt); setW(0xe78,0); setW(0xe80,fmt);
            assert(!method(shared,0,sraw,sizeof(sraw),&rep[p],sizeof(rep[p])));
            ids[p]=reinterpret_cast<ResourceState *>(rep[p].shared)->id;
            const auto mapped=static_cast<IOAccelIntelGtUserClient *>(shared)->storage->metaOf(U32(ids[p]));
            assert(mapped.surfaceBytes==uvStart+uvSize && mapped.length==plane.sz);
            assert(matchesResourceBytes(mapped,plane.sz) && matchesResourceBytes(mapped,uvStart+uvSize));
            assert(!matchesResourceBytes(mapped,uvStart+uvSize-1u) && !matchesResourceBytes(mapped,uvStart+uvSize+1u));
            auto *address=reinterpret_cast<unsigned char *>(rep[p].data);
            assert(address==base+plane.off);
            for (U32 row=0;row<plane.h;++row)
                std::memset(address+row*pitch,p ? 0x9d : 0x55,plane.w*plane.b);
        }
        assert(ids[0]!=ids[1] && rep[0].gpu!=rep[1].gpu);
        for (U32 i=0;i<uvStart+uvSize;++i) {
            const bool uv=i>=uvStart;
            const bool active=(uv || i<ySize) && (i-(uv ? uvStart : 0u))%pitch<256u;
            assert(base[i]==(active ? (uv ? 0x9d : 0x55) : 0x3c));
        }
        for (U64 id : ids) assert(!method(shared,1,nullptr,0,nullptr,0,&id));
        assert(video->refs==1 && !video->md->prepared && mappings==mapsBeforeSurf);
        surfRoot->table.erase(48);
        video->release();
    }
    IOSurfaceRoot::instance=nullptr;
    kSurf->release();
    surfRoot->release();

    // IOAccelDisplayPipe (type=4): setPipeIndex, getCapabilitiesData (inline + 16 KiB descriptor),
    // VBL & Tx async notifications, transactionBegin/End (live IOSurface present + purged safe refusal) & Wait!
    {
        auto *dp=openClient(test,DisplayPipe);
        assert(nextDisplayTick(10000000u,6937u)==13874000u);
        assert(nextDisplayTick(13873999u,6937u)==13874000u);
        assert(nextDisplayTick(13874000u,6937u)==20811000u);
        assert(q->connectClient(dp)==kIOReturnUnsupported);
        // sel=0 setPipeIndex(0) -> outScalar=1; pipeIndex=1 rejected
        U64 piIn=0, piOut=0;
        IOExternalMethodArguments a0={};
        a0.scalarInput=&piIn; a0.scalarInputCount=1; a0.scalarOutput=&piOut; a0.scalarOutputCount=1;
        assert(dp->externalMethod(0,&a0)==kIOReturnSuccess && piOut==1u);
        piIn=1;
        assert(dp->externalMethod(0,&a0)==kIOReturnBadArgument);
        // sel=1 getDisplayModeScaler -> Unsupported
        unsigned char scOut[24]={};
        assert(method(dp,1,nullptr,0,scOut,sizeof(scOut))==kIOReturnUnsupported);
        // sel=2 getCapabilitiesData via 16 KiB structureOutputDescriptor (exact IOAccelDisplayPipeCopyCapabilities!)
        auto *capDesc=new IOBufferMemoryDescriptor(0x4000u);
        IOExternalMethodArguments a2={};
        a2.structureOutputDescriptor=capDesc; a2.structureOutputDescriptorSize=0x4000u;
        assert(dp->externalMethod(2,&a2)==kIOReturnSuccess && a2.structureOutputDescriptorSize>40u && !capDesc->prepared);
        const char *capXml=static_cast<const char *>(capDesc->getBytesNoCopy());
        assert(std::strstr(capXml,"DisplayPipeSupported") && std::strstr(capXml,"TransactionsSupported"));
        capDesc->release();
        // sel=3 requestNotify: VBL (type=0) + Transaction (type=1)
        unsigned char nIn[0x18]={};
        U64 vblRc=0x11223344ULL, vblCb=0x55667788ULL;
        std::memcpy(nIn+0,&vblRc,8); std::memcpy(nIn+8,&vblCb,8);
        U64 vblRefs[]={52,53,54};
        IOExternalMethodArguments a3v={};
        a3v.asyncWakePort=52; a3v.asyncReferenceCount=3; a3v.asyncReference=vblRefs;
        a3v.structureInput=nIn; a3v.structureInputSize=sizeof(nIn);
        // The VBL timer and transaction completion cannot wait for a queue
        // that may be translating or running an entire multi-pass frame.
        trackedQueueGate=test.gate;
        { Guard control(test.gate); }
        assert(queueGateEntries==1);
        queueGateEntries=0;
        assert(dp->externalMethod(3,&a3v)==kIOReturnSuccess);
        static_cast<IOAccelIntelGtUserClient *>(dp)->triggerVblForTest();
        assert(vblEvents==1 && lastVblCb==vblCb && lastVblRc==vblRc && test.properties["NativeDisplayPipeVbls"]==1);
        assert(!queueGateEntries);
        U32 nType=1u; std::memcpy(nIn+16,&nType,4);
        U64 txRefs[]={62,63,64};
        IOExternalMethodArguments a3t={};
        a3t.asyncWakePort=62; a3t.asyncReferenceCount=3; a3t.asyncReference=txRefs;
        a3t.structureInput=nIn; a3t.structureInputSize=sizeof(nIn);
        assert(dp->externalMethod(3,&a3t)==kIOReturnSuccess);
        // sel=4 transactionBegin -> txID=1
        U64 txOut=0;
        IOExternalMethodArguments a4={};
        a4.scalarOutput=&txOut; a4.scalarOutputCount=1;
        assert(dp->externalMethod(4,&a4)==kIOReturnSuccess && txOut==1u);
        // sel=8 transactionEnd with real IOSurface (id=47) + notifyCookie
        auto *dpRoot=new IOSurfaceRoot;
        auto *dpSurf=new IOSurface(64,32,256,4,8192,caller);
        {
            // Two input planes, read in reverse order, with an unaligned
            // start, different pitches and no padding on their final rows.
            Mapping y={},uv={};
            y.access=uv.access=&test.surfaces;
            y.surface=uv.surface=dpSurf;
            y.surfacePlaneOffset=15; y.surfacePlaneSize=160;
            uv.surfacePlaneOffset=4096; uv.surfacePlaneSize=83;
            auto *md=dpSurf->md;
            auto *raw=static_cast<unsigned char *>(md->getBytesNoCopy());
            for (U32 i=0;i<8192;++i) raw[i]=static_cast<unsigned char>(i*29u+i/4096u);
            unsigned char first[82]={},second[157]={};
            auto copy=[&](){return uv.readPlanePair(2,81,first,y,4,156,second);};
            assert(copy() && md->prepareCalls==1 && md->completeCalls==1 && !md->prepared);
            assert(!std::memcmp(first,raw+4098,81) && !first[81]);
            assert(!std::memcmp(second,raw+19,156) && !second[156]);
            --y.surfacePlaneSize; assert(!copy()); ++y.surfacePlaneSize;
            --uv.surfacePlaneSize; assert(!copy()); ++uv.surfacePlaneSize;
            uv.surfacePlaneOffset=~0ull; assert(!copy()); uv.surfacePlaneOffset=4096;
            auto *other=new IOSurface(64,32,256,4,8192,caller);
            y.surface=other; assert(!copy()); y.surface=dpSurf; other->release();
            md->purgeState=kIOMemoryPurgeableEmpty; assert(!copy());
            md->purgeState=kIOMemoryPurgeableNonVolatile;
            assert(!md->prepared && md->prepareCalls==1u && md->completeCalls==1u);
            assert(md->prepare(kIODirectionInOut)==kIOReturnSuccess);
            test.surfaces.wired[0]=md;
            assert(copy() && md->prepared==1 && md->prepareCalls==2u && md->completeCalls==1u);
            test.surfaces.wired[0]=nullptr;
            md->complete(kIODirectionInOut);
        }
        // A clipped update with equal strides must preserve the pixels between rows.
        {
            Mapping map={}; map.surface=dpSurf;
            auto *raw=static_cast<unsigned char *>(dpSurf->md->getBytesNoCopy());
            std::memset(raw,0xA5,8192);
            unsigned char region[256*3]; std::memset(region,0x3C,sizeof(region));
            assert(map.writeExternalRows(12,256,region,256,40,3));
            for (U32 j=0;j<8192;++j)
                assert(raw[j]==((j<768 && j%256>=12 && j%256<52) ? 0x3C : 0xA5));
            std::memset(region,0,sizeof(region));
            assert(map.readExternalRows(12,256,region,256,40,3));
            for (U32 j=0;j<sizeof(region);++j) assert(region[j]==(j%256<40 ? 0x3C : 0));
            assert(!dpSurf->md->prepared);
            map.surface=nullptr;
        }
        dpRoot->table[47]=dpSurf;
        IOSurfaceRoot::instance=dpRoot;
        unsigned char txArgs[0x118]={};
        U64 dirty=1ULL, cookie=0xabcdef01ULL;
        U32 txId32=1u, sType=1u, sId=47u;
        std::memcpy(txArgs+0x00,&dirty,8);
        std::memcpy(txArgs+0x10,&txId32,4);
        std::memcpy(txArgs+0x18,&sType,4);
        std::memcpy(txArgs+0x20,&sId,4);
        std::memcpy(txArgs+0x100,&cookie,8);
        assert(method(dp,8,txArgs,sizeof(txArgs),nullptr,0)==kIOReturnSuccess);
        assert(txEvents==1 && lastTxCookie==cookie && test.properties["NativeDisplayPipeFlips"]==1 &&
               test.properties["NativeDisplayPipePresented"]==1 && !dpSurf->md->prepared);
        const U64 firstTicks=test.properties.at("NativeDisplayPipePresentTicks");
        assert(firstTicks>=3 && test.properties.at("NativeDisplayPipeTimed")==1 &&
               test.properties.at("NativeDisplayPipeWaitTicks")==1 && test.properties.at("NativeDisplayPipeCopyTicks")==1 &&
               test.properties.at("NativeDisplayPipeRunTicks")==1 && !test.properties.at("NativeDisplayPipePresentFails"));
        // Purged IOSurface on DisplayPipe must still complete cleanly without panicking (presented=0)
        dpSurf->md->purgeState=kIOMemoryPurgeableEmpty;
        assert(method(dp,8,txArgs,sizeof(txArgs),nullptr,0)==kIOReturnSuccess);
        assert(test.properties["NativeDisplayPipeFlips"]==2 && test.properties["NativeDisplayPipePresented"]==1 && !dpSurf->md->prepared);
        assert(test.properties.at("NativeDisplayPipePresentTicks")==firstTicks &&
               test.properties.at("NativeDisplayPipeTimed")==1 && test.properties.at("NativeDisplayPipePresentFails")==1);
        // Full-pitch 1920x1080 IOSurface exercises the single-readBytes fast path cleanly!
        auto *dp1080=new IOSurface(1920,1080,7680,4,1920u*1080u*4u,caller);
        dpRoot->table[48]=dp1080;
        U32 sId48=48u;
        std::memcpy(txArgs+0x20,&sId48,4);
        assert(method(dp,8,txArgs,sizeof(txArgs),nullptr,0)==kIOReturnSuccess);
        assert(test.properties["NativeDisplayPipeFlips"]==3 && test.properties["NativeDisplayPipePresented"]==2 && !dp1080->md->prepared);
        // Wave 119: Wide HDR 1920x4 RGBA16Float (bpp=8, rowBytes=15360) presents directly via GPU sampler!
        auto *dpHdr=new IOSurface(1920,4,1920u*8u,8,1920u*4u*8u,caller);
        {
            auto *p=static_cast<unsigned char *>(dpHdr->md->getBytesNoCopy());
            // Pixel (0,0): R=1.0(0x3C00), G=0.5(0x3800), B=0.0(0x0000), A=1.0(0x3C00)
            const unsigned short px[4]={0x3C00u,0x3800u,0x0000u,0x3C00u};
            std::memcpy(p,px,sizeof(px));
        }
        dpRoot->table[49]=dpHdr;
        U32 sId49=49u;
        std::memcpy(txArgs+0x20,&sId49,4);
        IgGtFullRenderRequest hdrCap={};
        test.gt->lastRenderReq=&hdrCap;
        assert(method(dp,8,txArgs,sizeof(txArgs),nullptr,0)==kIOReturnSuccess);
        test.gt->lastRenderReq=nullptr;
        assert(test.properties["NativeDisplayPipeFlips"]==4 && test.properties["NativeDisplayPipePresented"]==3 &&
               hdrCap.colorFormat==IGGT_SURF_FMT_RGBA16_FLOAT && hdrCap.width==1920u && hdrCap.height==4u &&
               test.gt->lastPresentColor0==0x38003C00u && !dpHdr->md->prepared);
        assert(!queueGateEntries && txEvents==4);
        trackedQueueGate=nullptr;
        assert(test.properties.at("NativeDisplayPipeTimed")==3 && test.properties.at("NativeDisplayPipePresentFails")==1 &&
               test.properties.at("NativeDisplayPipePresentTicks")>=firstTicks+6 &&
               test.properties.at("NativeDisplayPipeWaitTicks")==3 && test.properties.at("NativeDisplayPipeCopyTicks")==3 &&
               test.properties.at("NativeDisplayPipeRunTicks")==3);
        // A general queue snapshot must have no display counter writer.
        test.properties.erase("NativeDisplayPipePresented");
        test.properties.erase("NativeDisplayPipeFlips");
        test.publishCounts();
        assert(!test.properties.count("NativeDisplayPipePresented") && !test.properties.count("NativeDisplayPipeFlips"));
        // sel=9 transactionWait
        unsigned char wArgs[0x0c]={};
        assert(method(dp,9,wArgs,sizeof(wArgs),nullptr,0)==kIOReturnSuccess);
        IOSurfaceRoot::instance=nullptr;
        dpHdr->release();
        dp1080->release();
        dpSurf->release();
        dpRoot->release();
        closeClient(dp);

        // Pin WindowServer boot-arg gating policy (login-safe default, iggt-agdc=1 DisplayPipe-only, iggt-ws-sandbox=1 full)
        assert(!windowServerClientAllowed(DisplayPipe,true,0,0) && !windowServerClientAllowed(Device,true,0,0) &&
               !windowServerClientAllowed(Shared,true,0,0) && !windowServerClientAllowed(Queue,true,0,0));
        assert( windowServerClientAllowed(DisplayPipe,true,0,1) && !windowServerClientAllowed(Device,true,0,1) &&
               !windowServerClientAllowed(Shared,true,0,1) && !windowServerClientAllowed(Queue,true,0,1));
        assert( windowServerClientAllowed(DisplayPipe,true,1,0) &&  windowServerClientAllowed(Device,true,1,0) &&
                windowServerClientAllowed(Shared,true,1,0) &&  windowServerClientAllowed(Queue,true,1,0));
        assert( windowServerClientAllowed(DisplayPipe,false,0,0) && windowServerClientAllowed(Device,false,0,0));
    }

    // End-to-end executeRender() host test: instanced TRISTRIP (4v x 3 inst, startInstance=7 -> 18 TRILIST verts),
    // 2 textures (BTI 2 + BTI 25), sbeAttrs=6, psConstGrfs=11, vsA64+psA64 (slot[1] driver buffer!) rebasing,
    // and cached IGGT_TRANS_REPLY_FLAG_RT_READ -> IGGT_FULL_DRAW_RT_READ propagation!
    {
        auto *rp=new RenderPlan();
        rp->valid=true;
        rp->drawCount=1u;
        auto &dr=rp->draws[0];
        std::memset(&dr,0,sizeof(dr));
        // Allocate real resources in shared->storage: RT0 (64x32 linear BGRA8), Tex0 (32x32), Tex1 (32x32),
        // user A64 buf, and driver buffer (slot[1]).
        auto allocBuf=[&](U32 shape, U32 opts, U32 len, U32 w, U32 h, U32 pitch, U32 bpp, U32 fmt, U32 tileMode) -> U32 {
            unsigned char r[IntelRequestBytes]={};
            ResourceRequest rr={}; rr.shape=shape; rr.options=opts; rr.length=len;
            std::memcpy(r,&rr,sizeof(rr));
            if (w && h) {
                U32 dims=(h<<16)|w, depth=1u, fm=(bpp<<16)|1u, ft=(tileMode<<16)|fmt;
                std::memcpy(r+0x08,&dims,4); std::memcpy(r+0x0c,&depth,4);
                std::memcpy(r+0x70,&pitch,4); std::memcpy(r+0x80,&fm,4);
                std::memcpy(r+0x84,&ft,4); std::memcpy(r+0xe78,&pitch,4); std::memcpy(r+0xe80,&fmt,4);
            }
            ResourceReply rep={};
            assert(!method(shared,0,r,sizeof(r),&rep,sizeof(rep)));
            auto *rs=reinterpret_cast<ResourceState *>(static_cast<uintptr_t>(rep.shared));
            return rs->id;
        };
        const U32 rtId  =allocBuf(ColorShape,DriverStorage,32*256,64,32,256,4,GenFmtBGRA8Unorm,0u);
        const U32 tex0Id=allocBuf(ColorShape,DriverStorage,32*128,32,32,128,4,GenFmtBGRA8Unorm,0u);
        const U32 tex1Id=allocBuf(0x01000101u,DriverStorage,32*64,32,32,64,1,GenFmtR8Unorm,0u);
        const U32 a64Id =allocBuf(BufferShape,ApplicationBuffer,4096,0,0,0,0,0,0);
        const U32 drvId =allocBuf(BufferShape,DriverStorage,4096,0,0,0,0,0,0);
        auto &pool=*static_cast<IOAccelIntelGtUserClient *>(shared)->storage;
        // Exercise the same two physical rectangles as the standalone Metal
        // probe, including an upload produced by the preceding mip draw.
        {
            const U32 tid=allocBuf(0x04000301u,DriverStorage,57344u,128,64,512,4,GenFmtBGRA8Unorm,3u);
            assert(pool.metaOf(tid).mips==3u);
            auto arena=std::make_unique<unsigned char[]>(IGGT_FULL_ARENA_BYTES);
            auto req=std::make_unique<IgGtFullRenderRequest>();
            std::vector<U32> data(8192u,0xff126622u);
            assert(pool.writeTileYRect(tid,0,512,0,0,data.data(),512,512,64,nullptr,0));
            Transfer op={}; op.src=op.dst={tid,0}; op.srcIsTileY=op.dstIsTileY=true;
            op.srcPitch=op.dstPitch=512; op.mipWidth=128; op.mipHeight=64;
            op.rowBytes=256; op.rows=32; op.mipFormat=GenFmtBGRA8Unorm; op.dstTileY=64;
            U32 previous=data[0];
            auto simulate=[&](const IgGtFullRenderRequest &r) {
                const auto &d=r.draws[0];
                assert(d.samplerFilter==IGGT_FILTER_LINEAR && r.width*2u==d.texWidth && r.height*2u==d.texHeight);
                assert(r.texBaseOffset>=IGGT_FULL_PITCH_BYTES*r.height);
                const auto *in=reinterpret_cast<const U32 *>(arena.get()+r.texBaseOffset);
                for (U32 k=0;k<d.texHeight*d.texWidth;++k) assert(in[k]==previous);
                ++previous;
                for (U32 y=0;y<r.height;++y) for (U32 x=0;x<r.width;++x)
                    std::memcpy(arena.get()+y*IGGT_FULL_PITCH_BYTES+x*4u,&previous,4u);
                return true;
            };
            assert(executeMipLevel(op,pool,arena.get(),IGGT_FULL_ARENA_BYTES,nullptr,0,*req,simulate));
            op.srcTileY=64; op.dstTileX=256; op.mipWidth=64; op.mipHeight=32; op.rowBytes=128; op.rows=16;
            assert(executeMipLevel(op,pool,arena.get(),IGGT_FULL_ARENA_BYTES,nullptr,0,*req,simulate));
            assert(pool.readTileYRect(tid,0,512,256,64,data.data(),128,128,16,nullptr,0));
            for (U32 k=0;k<512;++k) assert(data[k]==previous);
            assert(pool.readTileYRect(tid,0,512,0,64,data.data(),256,256,32,nullptr,0));
            for (U32 k=0;k<2048;++k) assert(data[k]==previous-1u);
        }
        const U64 a64Va=pool.vaOf(a64Id)+32u;
        const U64 a64Va2=pool.vaOf(a64Id)+96u; // second pointer into SAME a64Id -> must deduplicate!
        const U64 drvVa=pool.vaOf(drvId)+64u;
        dr.targetID=rtId; dr.targetWidth=64; dr.targetHeight=32; dr.targetPitch=256;
        dr.targetBpp=4; dr.targetGenFormat=GenFmtBGRA8sRGB; dr.passStart=true; dr.doClear=true;
        dr.hasClearRgba=true;
        dr.clearRgbaBits[0]=0x3E800000u; dr.clearRgbaBits[1]=0x3F000000u;
        dr.clearRgbaBits[2]=0x3F400000u; dr.clearRgbaBits[3]=0x3F800000u;
        dr.topology=5u; dr.vertexStart=0u; dr.vertexCount=4u; dr.instanceCount=3u; dr.startInstance=7u;
        dr.sbeAttrs=6u; dr.vsConstGrfs=6u; dr.psConstGrfs=11u;
        dr.vsConstBits[2]=U32(a64Va); dr.vsConstBits[3]=U32(a64Va>>32);
        dr.vsConstBits[6]=U32(a64Va2); dr.vsConstBits[7]=U32(a64Va2>>32);
        dr.vsConstBits[40]=0x40A00000u; // VS GRF 5 DW0 -> vsParamsExtBits[8]
        dr.vsA64Count=2u;
        dr.vsA64BufID[0]=a64Id; dr.vsA64BufOff[0]=0u; dr.vsA64BufBytes[0]=4096u; dr.vsA64ConstQ[0]=1u;
        dr.vsA64BufID[1]=a64Id; dr.vsA64BufOff[1]=0u; dr.vsA64BufBytes[1]=4096u; dr.vsA64ConstQ[1]=3u;
        dr.psConstBits[4]=U32(drvVa); dr.psConstBits[5]=U32(drvVa>>32);
        dr.psConstBits[80]=0x3F800000u; // GRF 10 DW0 -> psParamsExtBits[48]
        dr.psA64Count=1u; dr.psA64BufID[0]=drvId; dr.psA64BufOff[0]=0u; dr.psA64BufBytes[0]=4096u; dr.psA64ConstQ[0]=2u;
        dr.psTexID=tex0Id; dr.psTexWidth=32; dr.psTexHeight=32; dr.psTexPitch=128; dr.psTexBpp=4;
        dr.psTexGenFormat=GenFmtBGRA8Unorm; dr.psTexBti=2u; dr.samplerFilter=1u; dr.samplerAddrMode=2u;
        dr.samplerFlags=IGGT_SAMPLER_FLAG_NON_NORM;
        dr.psExtraTexCount=1u;
        dr.psExtraTex[0]={tex1Id,0u,32u,32u,64u,1u,GenFmtR8Unorm,25u,false,0u,0u,
                          IGGT_SAMPLER_FLAG_ADDR_V_SET | (IGGT_ADDR_CLAMP_BORDER << IGGT_SAMPLER_ADDR_V_SHIFT)};
        dr.vsBytes=16u; dr.psBytes=16u; dr.vs[0]=0xAA; dr.ps[0]=0xBB;
        // Pre-populate ShaderCache entries matching VS and PS jobs (with IGGT_TRANS_REPLY_FLAG_RT_READ on PS!)
        auto seedCache=[&](const IgGtTranslateJob &j, U32 rFlags) {
            U64 hLo=0, hHi=0;
            hashTranslateJob(j,hLo,hHi);
            const U32 slotIdx=test.shaderCache->nextVictim++ % ShaderCache::Slots;
            auto &e=test.shaderCache->entries[slotIdx];
            if (test.shaderCache->poolCursor+16u>ShaderCache::PoolBytes) test.shaderCache->poolCursor=0u;
            e.valid=true; e.isLarge=false; e.hashLo=hLo; e.hashHi=hHi; e.stage=j.stage;
            e.gen11Bytes=j.gen11Bytes; e.gen12Bytes=16u; e.replyFlags=rFlags;
            e.poolOff=test.shaderCache->poolCursor;
            std::memset(test.shaderCache->pool+e.poolOff,0x11,16u);
            test.shaderCache->poolCursor+=16u;
            const U32 bStart=U32((hLo ^ (hHi >> 17)) & (ShaderCache::HashBuckets - 1u));
            for (U32 p=0u; p<ShaderCache::HashBuckets; ++p) {
                const U32 idx=(bStart + p) & (ShaderCache::HashBuckets - 1u);
                if (test.shaderCache->hashBuckets[idx] < 0) {
                    test.shaderCache->hashBuckets[idx]=static_cast<short>(slotIdx);
                    break;
                }
            }
        };
        auto tmpJobA=std::make_unique<IgGtTranslateJob>();
        auto tmpJobB=std::make_unique<IgGtTranslateJob>();
        auto tmpJobC=std::make_unique<IgGtTranslateJob>();
        auto resetJob=[](std::unique_ptr<IgGtTranslateJob> &p) -> IgGtTranslateJob & {
            std::memset(p.get(),0,sizeof(IgGtTranslateJob));
            return *p;
        };
        auto &vsJ=resetJob(tmpJobA), &psJ=resetJob(tmpJobB);
        vsJ.stage=IGGT_TRANS_STAGE_VS; vsJ.gen11Bytes=16u; vsJ.constGrfs=6u; vsJ.sbeAttrs=6u; vsJ.reserved[0]=2u;
        std::memcpy(vsJ.gen11,dr.vs,16u);
        psJ.stage=IGGT_TRANS_STAGE_PS; psJ.gen11Bytes=16u; psJ.constGrfs=11u; psJ.sbeAttrs=6u;
        psJ.psTexBti=2u | (25u<<8); psJ.reserved[0]=2u; psJ.curbeDwords=2u;
        std::memcpy(psJ.gen11,dr.ps,16u);
        seedCache(vsJ,0u);
        seedCache(psJ,IGGT_TRANS_REPLY_FLAG_RT_READ);

        *test.renderPlan=*rp;
        auto *captured=new IgGtFullRenderRequest();
        test.gt->lastRenderReq=captured;
        const U32 prevHits=test.cacheHits;
        assert(test.executeRender(pool));
        test.gt->lastRenderReq=nullptr;
        assert(test.cacheHits==prevHits+2u);
        assert(captured->drawCount==1u);
        assert((captured->flags & IGGT_FULL_FLAG_CLEAR_F32)!=0u &&
               captured->clearColorRgbaBits[0]==0x3E800000u && captured->clearColorRgbaBits[2]==0x3F400000u);
        const auto &cd=captured->draws[0];
        assert(cd.topology==4u && cd.vertexCount==18u); // 3 instances x 2 tris x 3 verts!
        assert((cd.drawFlags & IGGT_FULL_DRAW_USE_TEX)!=0u);
        assert((cd.drawFlags & IGGT_FULL_DRAW_RT_READ)!=0u); // RT_READ propagated from ShaderCache!
        assert(cd.sbeAttrs==6u && cd.vsConstGrfs==6u && cd.vsParamsExtBits[8]==0x40A00000u &&
               cd.psConstGrfs==11u && cd.psParamsExtBits[48]==0x3F800000u);
        assert(cd.samplerFlags==IGGT_SAMPLER_FLAG_NON_NORM);
        assert(cd.extraTex[0].enabled==1u && cd.extraTex[0].texFormat==GenFmtR8Unorm &&
               cd.extraTex[0].samplerFlags==(IGGT_SAMPLER_FLAG_ADDR_V_SET | (IGGT_ADDR_CLAMP_BORDER << IGGT_SAMPLER_ADDR_V_SHIFT)) &&
               cd.extraTex[0].samplerFilter==0u && cd.extraTex[0].samplerAddrMode==0u);
        // Verify vsA64 deduplication (both pointers into a64Id share 0x100000) & psA64 driver buffer @0x101000!
        assert(cd.vsMvpBits[2]==IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+0x100000u+32u && cd.vsMvpBits[3]==0u);
        assert(cd.vsMvpBits[6]==IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+0x100000u+96u && cd.vsMvpBits[7]==0u);
        assert(cd.psParamsBits[4]==IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+0x101000u+64u && cd.psParamsBits[5]==0u);
        // Verify unrolled TRISTRIP vertices carry exact (vertex_id, instance_id, base_instance=7) & odd winding!
        const U32 *v=test.gt->lastRenderVerts;
        assert(v[0*8+0]==0u && v[0*8+1]==0u && v[0*8+2]==7u);
        assert(v[3*8+0]==1u && v[3*8+1]==0u && v[3*8+2]==7u); // odd tri (1, 3, 2): same winding + first provoking vertex!
        assert(v[4*8+0]==3u && v[4*8+1]==0u && v[4*8+2]==7u);
        assert(v[5*8+0]==2u && v[5*8+1]==0u && v[5*8+2]==7u);
        assert(v[12*8+0]==0u && v[12*8+1]==2u && v[12*8+2]==7u); // instance 2!
        // Verify readback pixel landed in RT0!
        U32 rtPx0=0;
        assert(pool.readData(rtId,0u,&rtPx0,4u) && rtPx0==0xFF112233u);
        // Same draw without a fragment function: only the VS is looked up and no PS state is submitted.
        {
            *test.renderPlan=*rp;
            auto &nd=test.renderPlan->draws[0];
            nd.noPs=true; nd.psBytes=0u; nd.psTexID=0u; nd.psExtraTexCount=0u; nd.psConstGrfs=0u; nd.psA64Count=0u;
            auto np=std::make_unique<IgGtFullRenderRequest>();
            test.gt->lastRenderReq=np.get();
            const U32 npHits=test.cacheHits, npMisses=test.cacheMisses;
            assert(test.executeRender(pool));
            test.gt->lastRenderReq=nullptr;
            assert(test.cacheHits==npHits+1u && test.cacheMisses==npMisses && np->drawCount==1u);
            assert((np->draws[0].drawFlags & (IGGT_FULL_DRAW_NO_PS|IGGT_FULL_DRAW_CUSTOM_PS|IGGT_FULL_DRAW_CUSTOM_VS))==
                   (IGGT_FULL_DRAW_NO_PS|IGGT_FULL_DRAW_CUSTOM_VS));
            assert(!np->draws[0].psCodeBytes && !np->draws[0].psCodeOffset && np->draws[0].vsCodeBytes);
        }

        // End-to-end executeCompute(): BISECT 3 k_tex (texIn-only external TileY IOSurface -> user output buffer)!
        {
            auto *cSurfRoot=new IOSurfaceRoot;
            IOSurfaceRoot::instance=cSurfRoot;
            auto *tySurf=new IOSurface(64,32,256,4,8192,caller);
            cSurfRoot->table[88]=tySurf;
            U32 sentinelPx=0xAA553311u;
            std::memcpy(tySurf->md->getBytesNoCopy(),&sentinelPx,4u);
            unsigned char tsReq[IntelRequestBytes]={};
            auto setTsW=[&](U32 off,U32 val){ std::memcpy(tsReq+off,&val,4); };
            setTsW(0x000,IOSurfaceKind); setTsW(0x008,(32u<<16)|64u); setTsW(0x00c,1u);
            setTsW(0x020,ColorShape); setTsW(0x024,DriverStorage); setTsW(0x040,88u);
            setTsW(0x070,256u); setTsW(0x080,(4u<<16)|1u); setTsW(0x084,0x000300c0u); // TileY (3<<16)!
            setTsW(0xe78,256u); setTsW(0xe80,GenFmtBGRA8Unorm);
            ResourceReply tsRep={};
            assert(!method(shared,0,tsReq,sizeof(tsReq),&tsRep,sizeof(tsRep)));
            const U32 tySurfId=reinterpret_cast<ResourceState *>(static_cast<uintptr_t>(tsRep.shared))->id;
            pool.buffers[tySurfId-1].isTileY=true; // white-box: force external TileY IOSurface (bytesOf==nullptr)!
            assert(pool.bytesOf(tySurfId)==nullptr && pool.metaOf(tySurfId).isTileY);

            auto &cp=*test.computePlan;
            std::memset(&cp,0,sizeof(cp));
            cp.valid=true;
            cp.kernelBytes=16u; cp.kernel[0]=0xCC;
            cp.curbeDwords=8u; cp.iddCurbeReadRegs=2u; cp.iddCrossThreadRegs=2u;
            cp.useRawIndirect=true; cp.indirectBytes=64u;
            cp.groupCountX=4u; cp.groupCountY=2u; cp.threadsPerGroup=1u;
            cp.simdWidth=16u; cp.simd16=true;
            cp.bindingCount=1u;
            cp.bindings[0]={a64Id,0u,256u,true,false};
            cp.texIn={tySurfId,64u,32u,256u,4u,GenFmtBGRA8Unorm,1u,true,false}; // texOut==0, texIn==TileY IOSurface!
            auto &csJ=resetJob(tmpJobA);
            csJ.stage=IGGT_TRANS_STAGE_COMPUTE; csJ.gen11Bytes=16u; csJ.curbeDwords=8u;
            csJ.threadsPerGroup=1u; csJ.groupCountY=2u; csJ.simd16=1u; csJ.reserved[1]=1u;
            std::memcpy(csJ.gen11,cp.kernel,16u);
            seedCache(csJ,0u);

            IgGtFullComputeRequest capC={};
            test.gt->lastComputeReq=&capC;
            test.gt->lastComputeTexInWord=0u;
            assert(test.executeCompute(pool));
            test.gt->lastComputeReq=nullptr;
            assert((capC.flags & IGGT_FULL_COMPUTE_BIND_TEX)!=0u);
            assert((capC.flags & IGGT_FULL_COMPUTE_TEX_TILEY)!=0u);
            assert(capC.texWidth==0u && capC.texHeight==0u);
            assert(capC.texInWidth==64u && capC.texInHeight==32u && capC.texInBti==1u && capC.texInOffset==0u);
            assert(test.gt->lastComputeTexInWord==0xAA553311u);
            U32 outW=0u;
            assert(pool.readData(a64Id,0u,&outW,4u) && outW==0xCAFEBABEu);
            // Also verify executeRender writeback into an external TileY IOSurface (bytesOf==nullptr)!
            rp->draws[0].targetID=tySurfId; rp->draws[0].targetIsTileY=true;
            rp->draws[0].doClear=false; rp->draws[0].hasClearRgba=false;
            *test.renderPlan=*rp;
            test.gt->lastRenderReq=captured;
            assert(test.executeRender(pool));
            test.gt->lastRenderReq=nullptr;
            U32 tyBackPx=0u;
            std::memcpy(&tyBackPx,static_cast<const unsigned char *>(tySurf->md->getBytesNoCopy())+tileYOffset(0u,0u,256u),4u);
            assert(tyBackPx==0xFF112233u);

            U64 tid64=tySurfId;
            assert(!method(shared,1,nullptr,0,nullptr,0,&tid64) && tySurf->refs==1 && !tySurf->md->prepared);
            IOSurfaceRoot::instance=nullptr;
            tySurf->release();
            cSurfRoot->release();
        }

        // Wave 14e: End-to-end executeRender() Multi-VB (2 vertex buffers) + indexed TRISTRIP primitive restart (0xFFFF)!
        {
            const U32 vb0Id=allocBuf(BufferShape,ApplicationBuffer,4096,0,0,0,0,0,0); // vec3 positions (stride 12)
            const U32 vb1Id=allocBuf(BufferShape,ApplicationBuffer,4096,0,0,0,0,0,0); // vec2 UVs (stride 8)
            const U32 ibId =allocBuf(BufferShape,ApplicationBuffer,4096,0,0,0,0,0,0); // U16 indices with 0xFFFF restart!
            float posData[6][3]={{1,2,3},{4,5,6},{7,8,9},{10,11,12},{13,14,15},{16,17,18}};
            float uvData[6][2]={{0.1f,0.2f},{0.3f,0.4f},{0.5f,0.6f},{0.7f,0.8f},{0.9f,1.0f},{1.1f,1.2f}};
            unsigned short idxData[7]={0,1,2,0xFFFFu,3,4,5}; // 2 disconnected strips -> 2 tris = 6 unrolled TRILIST verts!
            assert(pool.writeData(vb0Id,0u,posData,sizeof(posData)));
            assert(pool.writeData(vb1Id,0u,uvData,sizeof(uvData)));
            assert(pool.writeData(ibId,0u,idxData,sizeof(idxData)));

            auto *mrp=new RenderPlan();
            std::memset(mrp,0,sizeof(*mrp));
            mrp->valid=true; mrp->drawCount=1u;
            auto &mdr=mrp->draws[0];
            mdr.targetID=rtId; mdr.targetWidth=64; mdr.targetHeight=32; mdr.targetPitch=256;
            mdr.targetBpp=4; mdr.targetGenFormat=GenFmtBGRA8Unorm; mdr.passStart=true; mdr.doClear=true;
            mdr.topology=5u; mdr.vertexStart=0u; mdr.vertexCount=7u; mdr.instanceCount=1u;
            mdr.isIndexed=true; mdr.ibID=ibId; mdr.ibOffset=0u; mdr.ibBytes=sizeof(idxData); mdr.ibFormat=1u;
            mdr.isHwVertexFetch=true;
            mdr.hwVbCount=2u;
            mdr.hwVbs[0]={vb0Id,0u,4096u,12u};
            mdr.hwVbs[1]={vb1Id,0u,4096u,8u};
            mdr.hwVbID=vb0Id; mdr.hwVbBytes=4096u; mdr.hwVbStride=12u;
            mdr.hwElemCount=2u; mdr.hwElemMask=0x23u; // e0=vec3(3 GRFs) -> forces useA64=true!
            mdr.hwElems[0]={0x040u,0u,0u};
            mdr.hwElems[1]={0x085u,0u,1u};
            mdr.sbeAttrs=2u; mdr.vsConstGrfs=2u; mdr.psConstGrfs=0u;
            mdr.vsBytes=16u; mdr.psBytes=16u; mdr.vs[0]=0xDE; mdr.ps[0]=0xAD;
            auto &mVsJ=resetJob(tmpJobA), &mPsJ=resetJob(tmpJobB);
            mVsJ.stage=IGGT_TRANS_STAGE_VS; mVsJ.gen11Bytes=16u; mVsJ.constGrfs=2u; mVsJ.sbeAttrs=2u;
            mVsJ.vsBufBaseVa=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+0x100000u;
            mVsJ.reserved[0]=1u; mVsJ.reserved[1]=2u; mVsJ.reserved[2]=0x23u;
            std::memcpy(mVsJ.gen11,mdr.vs,16u);
            mPsJ.stage=IGGT_TRANS_STAGE_PS; mPsJ.gen11Bytes=16u; mPsJ.constGrfs=0u; mPsJ.sbeAttrs=2u; mPsJ.curbeDwords=2u;
            std::memcpy(mPsJ.gen11,mdr.ps,16u);
            seedCache(mVsJ,0u); seedCache(mPsJ,0u);

            *test.renderPlan=*mrp;
            test.gt->lastRenderReq=captured;
            assert(test.executeRender(pool));
            test.gt->lastRenderReq=nullptr;
            assert(captured->drawCount==1u && captured->draws[0].topology==4u && captured->draws[0].vertexCount==6u);
            // Verify vertex 0 came from vb0[0] + vb1[0] and vertex 3 (first of strip 2!) came from vb0[3] + vb1[3]!
            auto f32u=[](float f){ U32 b=0; std::memcpy(&b,&f,4); return b; };
            const U32 *a64v=test.gt->lastRenderA64Verts;
            assert(a64v[0*16+0]==f32u(1.0f) && a64v[0*16+2]==f32u(3.0f) &&
                   a64v[0*16+4]==f32u(0.1f) && a64v[0*16+5]==f32u(0.2f));
            assert(a64v[3*16+0]==f32u(10.0f) && a64v[3*16+2]==f32u(12.0f) &&
                   a64v[3*16+4]==f32u(0.7f) && a64v[3*16+5]==f32u(0.8f));
            assert(a64v[5*16+0]==f32u(16.0f) && a64v[5*16+4]==f32u(1.1f));
            assert(test.renderPlan->execAttributeVertices[0]==6u);
            // Direct CPU pointers must enforce the same view extents as
            // descriptor-backed reads, even when all referenced indices fit.
            auto &view=test.renderPlan->draws[0];
            view.ibBytes=4097u;
            assert(!test.executeRender(pool));
            view.ibBytes=sizeof(idxData);
            view.hwVbs[0].bytes=4097u;
            assert(!test.executeRender(pool));
            view.hwVbs[0].bytes=4096u;
            view.vertexStart=~0u;
            assert(!test.executeRender(pool));
            view.vertexStart=0u;
            assert(test.executeRender(pool));

            // Wave 20: Instanced Multi-VB HW vertex fetch (perInstance=true, stepRate=2, startInstance=1, 4 instances)
            // + verify 128B EU prefetch tail past codeCursor is zeroed!
            {
                auto *irp=new RenderPlan();
                std::memset(irp,0,sizeof(*irp));
                irp->valid=true; irp->drawCount=1u;
                auto &idr=irp->draws[0];
                idr.targetID=rtId; idr.targetWidth=64; idr.targetHeight=32; idr.targetPitch=256;
                idr.targetBpp=4; idr.targetGenFormat=GenFmtBGRA8Unorm; idr.passStart=true; idr.doClear=true;
                idr.topology=4u; idr.vertexStart=0u; idr.vertexCount=3u; idr.instanceCount=4u; idr.startInstance=1u;
                idr.isHwVertexFetch=true; idr.hwVbCount=2u;
                idr.hwVbs[0]={vb0Id,0u,4096u,12u};
                idr.hwVbs[1]={vb1Id,0u,4096u,8u};
                idr.hwVbID=vb0Id; idr.hwVbBytes=4096u; idr.hwVbStride=12u;
                idr.hwElemCount=2u; idr.hwElemMask=0x23u;
                idr.hwElems[0]={0x040u,0u,0u,false,0u};
                idr.hwElems[1]={0x085u,0u,1u,true,2u}; // per-instance, stepRate=2: inst 0,1->uv[1], inst 2,3->uv[2]!
                idr.sbeAttrs=2u; idr.vsConstGrfs=2u; idr.psConstGrfs=0u;
                idr.psSimd16=true; idr.psKillsPixel=true;
                idr.vsBytes=16u; idr.psBytes=16u; idr.vs[0]=0xDE; idr.ps[0]=0xAD;
                auto &mPs16J=resetJob(tmpJobC); mPs16J=mPsJ;
                mPs16J.reserved[0]=4u; // psSimd16!
                seedCache(mPs16J,0u);
                // Pre-fill code heap with 0xFF to verify executeRender zeroes 128B EU prefetch tail!
                test.gt->dirtyCodeTail=true;
                *test.renderPlan=*irp;
                test.gt->lastRenderReq=captured;
                assert(test.executeRender(pool));
                test.gt->lastRenderReq=nullptr;
                test.gt->dirtyCodeTail=false;
                assert(captured->drawCount==1u && captured->draws[0].vertexCount==12u); // 3 verts x 4 instances!
                assert((captured->draws[0].drawFlags & IGGT_FULL_DRAW_PS_SIMD16)!=0u &&
                       (captured->draws[0].drawFlags & IGGT_FULL_DRAW_PS_KILLS)!=0u);
                assert(test.gt->lastCodeTailNonZero==0u);
                // Inst 0 vert 0 (outV=0) -> vb0[0] + uv[1] (0.3, 0.4); Inst 2 vert 1 (outV=7) -> vb0[1] + uv[2] (0.5, 0.6)!
                assert(a64v[0*16+0]==f32u(1.0f) && a64v[0*16+4]==f32u(0.3f) && a64v[0*16+5]==f32u(0.4f));
                assert(a64v[3*16+0]==f32u(1.0f) && a64v[3*16+4]==f32u(0.3f) && a64v[3*16+5]==f32u(0.4f));
                assert(a64v[7*16+0]==f32u(4.0f) && a64v[7*16+4]==f32u(0.5f) && a64v[7*16+5]==f32u(0.6f));

                // Wave 50: Instanced HW vertex fetch + synthetic element + SGVS (VID/IID) + SGVS_2 (BaseV/BaseInst)
                // verified end-to-end in BOTH useA64 (3 elems, e2=synthetic) and !useA64 (e0=float4, e1=synthetic)!
                idr.baseVertex=0;
                idr.startInstance=7u;
                idr.hwElemCount=3u; idr.hwElemMask=0x423u;
                idr.hwElems[2]={GenFmtRGBA32Uint,0u,0u,false,0u,true,0x2243u,4u};
                idr.sgvsVertEn=true;     idr.sgvsVertElem=2u;     idr.sgvsVertComp=0u;
                idr.sgvsInstEn=true;     idr.sgvsInstElem=2u;     idr.sgvsInstComp=1u;
                idr.sgvsBaseInstEn=true; idr.sgvsBaseInstElem=2u; idr.sgvsBaseInstComp=2u;
                // Note: comp3 left to synthetic compCtrl=3 (STORE_1_FP -> 0x3f800000)!
                auto &sgVsJ=resetJob(tmpJobA);
                sgVsJ.stage=IGGT_TRANS_STAGE_VS; sgVsJ.gen11Bytes=16u; sgVsJ.constGrfs=2u; sgVsJ.sbeAttrs=2u;
                sgVsJ.vsBufBaseVa=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+0x100000u;
                sgVsJ.reserved[0]=1u; sgVsJ.reserved[1]=3u; sgVsJ.reserved[2]=0x423u;
                std::memcpy(sgVsJ.gen11,idr.vs,16u);
                seedCache(sgVsJ,0u);
                *test.renderPlan=*irp;
                test.gt->lastRenderReq=captured;
                assert(test.executeRender(pool));
                test.gt->lastRenderReq=nullptr;
                // outV=0 (inst=0, idx=0): e2 = {VID=0, IID=0, BaseInst=7, 1.0f}
                assert(a64v[0*16+8]==0u && a64v[0*16+9]==0u && a64v[0*16+10]==7u && a64v[0*16+11]==0x3f800000u);
                // outV=7 (inst=2, idx=1): e2 = {VID=1, IID=2, BaseInst=7, 1.0f}
                assert(a64v[7*16+8]==1u && a64v[7*16+9]==2u && a64v[7*16+10]==7u && a64v[7*16+11]==0x3f800000u);
                delete irp;
            }
            // Wave 15: verify 1920x1080 compute automatically enables IGGT_FULL_COMPUTE_TEX_EXTENDED + gy=1080!
            const U32 hdCompTexId=allocBuf(ColorShape,DriverStorage,1920u*1080u*4u,1920,1080,7680,4,GenFmtBGRA8Unorm,0u);
            auto &hcp=*test.computePlan;
            std::memset(&hcp,0,sizeof(hcp));
            hcp.valid=true; hcp.kernelBytes=16u; hcp.kernel[0]=0xCE;
            hcp.curbeDwords=8u; hcp.iddCurbeReadRegs=2u; hcp.iddCrossThreadRegs=2u;
            hcp.useRawIndirect=true; hcp.indirectBytes=64u;
            hcp.groupCountX=240u; hcp.groupCountY=1080u; hcp.threadsPerGroup=1u;
            hcp.simdWidth=16u; hcp.simd16=true;
            hcp.samplerAddrMode=0u; // WRAP
            hcp.texOut={hdCompTexId,1920u,1080u,7680u,4u,GenFmtBGRA8Unorm,4u,false,true};
            auto &hdCsJ=resetJob(tmpJobA);
            hdCsJ.stage=IGGT_TRANS_STAGE_COMPUTE; hdCsJ.gen11Bytes=16u; hdCsJ.curbeDwords=8u;
            hdCsJ.threadsPerGroup=1u; hdCsJ.groupCountY=1080u; hdCsJ.simd16=1u; hdCsJ.reserved[1]=1u;
            std::memcpy(hdCsJ.gen11,hcp.kernel,16u);
            seedCache(hdCsJ,0u);
            IgGtFullComputeRequest capHdC={};
            test.gt->lastComputeReq=&capHdC;
            assert(test.executeCompute(pool));
            test.gt->lastComputeReq=nullptr;
            assert((capHdC.flags & IGGT_FULL_COMPUTE_TEX_EXTENDED)!=0u &&
                   (capHdC.flags & IGGT_FULL_COMPUTE_SAMPLER_WRAP)!=0u &&
                   capHdC.groupCountY==1080u && capHdC.texWidth==1920u && capHdC.texHeight==1080u);

            // Wave 16: 2-draw executeRender() deduplicates shared sampled texture + shared vsBuf/psBuf,
            // plus byte-granular odd-width 13x5 R8Unorm subrect GPU copy via executeTransferIO!
            {
                auto *drp=new RenderPlan();
                std::memset(drp,0,sizeof(*drp));
                drp->valid=true; drp->drawCount=2u;
                for (U32 k=0;k<2u;++k) {
                    auto &dd=drp->draws[k];
                    dd.targetID=rtId; dd.targetWidth=64; dd.targetHeight=32; dd.targetPitch=256;
                    dd.targetBpp=4; dd.targetGenFormat=GenFmtBGRA8Unorm; dd.passStart=(k==0u); dd.doClear=(k==0u);
                    dd.topology=4u; dd.vertexCount=3u; dd.instanceCount=1u;
                    dd.vsBufID=a64Id; dd.vsBufOffset=0u; dd.vsBufBytes=256u; dd.vsBufBti=1u;
                    dd.psBufID[0]=drvId; dd.psBufOffset[0]=0u; dd.psBufBytes[0]=256u; dd.psBufBti[0]=2u;
                    dd.psTexID=tex0Id; dd.psTexWidth=32; dd.psTexHeight=32; dd.psTexPitch=128;
                    dd.psTexBpp=4; dd.psTexGenFormat=GenFmtBGRA8Unorm; dd.psTexBti=1u;
                    dd.samplerFilter=1u; dd.samplerAddrMode=2u;
                    dd.sbeAttrs=2u; dd.vsConstGrfs=2u; dd.psConstGrfs=0u;
                    dd.vsBytes=16u; dd.psBytes=16u; dd.vs[0]=0x71; dd.ps[0]=0x72;
                }
                auto &dVsJ=resetJob(tmpJobA), &dPsJ=resetJob(tmpJobB);
                dVsJ.stage=IGGT_TRANS_STAGE_VS; dVsJ.gen11Bytes=16u; dVsJ.constGrfs=2u; dVsJ.sbeAttrs=2u;
                dVsJ.vsBufBaseVa=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+0x100000u; dVsJ.vsBufBti=1u;
                std::memcpy(dVsJ.gen11,drp->draws[0].vs,16u);
                dPsJ.stage=IGGT_TRANS_STAGE_PS; dPsJ.gen11Bytes=16u; dPsJ.constGrfs=0u; dPsJ.sbeAttrs=2u;
                dPsJ.psTexBti=1u; dPsJ.curbeDwords=8u;
                dPsJ.curbe[0]=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+0x100100u; // deduped after 256B vsBuf!
                dPsJ.curbe[4]=2u; // Wave 24b: custom psBuf0Bti forwarded in curbe[4] (4 PS buffer slots)!
                std::memcpy(dPsJ.gen11,drp->draws[0].ps,16u);
                seedCache(dVsJ,0u); seedCache(dPsJ,0u);
                *test.renderPlan=*drp;
                const U32 hitsBefore=test.cacheHits;
                test.gt->lastRenderReq=captured;
                assert(test.executeRender(pool));
                test.gt->lastRenderReq=nullptr;
                assert(test.cacheHits==hitsBefore+2u); // Draw 1 reuses Draw 0 via per-submission code-heap dedup!
                assert(captured->drawCount==2u &&
                       captured->draws[0].vsCodeOffset==captured->draws[1].vsCodeOffset &&
                       captured->draws[0].psCodeOffset==captured->draws[1].psCodeOffset &&
                       captured->flushCodeBytes==128u && // 1 VS (64B aligned) + 1 PS (64B aligned), NOT 256B!
                       captured->draws[0].texOffset==0u && captured->draws[1].texOffset==0u &&
                       captured->flushTexBytes==4096u); // 32x32 BGRA8 staged ONCE, not twice!

                // A sampled image survives a pass boundary until the backing
                // is written. Every new submission starts with a cold window.
                drp->draws[1].passStart=true;
                const auto uploaded=test.uploadedTextureBytes, reused=test.reusedTextureBytes;
                for (unsigned rep=0;rep<2;++rep) {
                    *test.renderPlan=*drp;
                    test.gt->lastRenderReq=captured;
                    assert(test.executeRender(pool));
                    test.gt->lastRenderReq=nullptr;
                    assert(captured->drawCount==1 && captured->flushTexBytes==0u &&
                           captured->texBaseOffset==IGGT_FULL_LARGE_TEX_OFFSET &&
                           captured->draws[0].texWidth==32u && captured->draws[0].texOffset==0u);
                }
                assert(test.uploadedTextureBytes==uploaded+8192u && test.reusedTextureBytes==reused+8192u);
                *test.renderPlan=*drp;
                auto &write=test.renderPlan->draws[0];
                write.targetID=tex0Id; write.targetPitch=128; write.targetWidth=32;
                write.targetGenFormat=GenFmtBGRA8Unorm;
                assert(test.executeRender(pool));
                assert(test.uploadedTextureBytes==uploaded+16384u && test.reusedTextureBytes==reused+8192u);
                {
                    auto &input=pool.buffers[tex0Id-1u];
                    auto &target=pool.buffers[rtId-1u];
                    assert(!input.isExternal && !target.isExternal && !input.map.surface && !target.map.surface);
                    input.isExternal=input.isIOSurface=true;
                    input.map.surface=new IOSurface(32,32,128,4,4096,caller);
                    auto *md=input.map.surface->md;
                    const auto extBefore=test.externalTextureBytes, reuseBefore=test.reusedSurfaceBytes;
                    *test.renderPlan=*drp;
                    assert(test.executeRender(pool) && test.externalTextureBytes==extBefore+4096u &&
                           test.reusedSurfaceBytes==reuseBefore+4096u && !md->prepared);
                    md->purgeState=kIOMemoryPurgeableVolatile;
                    assert(test.executeRender(pool) && test.externalTextureBytes==extBefore+12288u &&
                           test.reusedSurfaceBytes==reuseBefore+4096u && !md->prepared);
                    md->purgeState=kIOMemoryPurgeableEmpty;
                    assert(!test.executeRender(pool) && !md->prepared);
                    md->purgeState=kIOMemoryPurgeableNonVolatile;
                    target.isExternal=target.isIOSurface=true;
                    target.map.surface=new IOSurface(64,32,256,4,8192,caller);
                    assert(test.executeRender(pool) && test.externalTextureBytes==extBefore+20480u &&
                           test.reusedSurfaceBytes==reuseBefore+4096u && !md->prepared);
                    OSSafeReleaseNULL(target.map.surface);
                    OSSafeReleaseNULL(input.map.surface);
                    input.isExternal=input.isIOSurface=target.isExternal=target.isIOSurface=false;
                }
                {
                    // The next pass samples the exact view that the first
                    // pass just rendered. No second upload or writeback loss.
                    const U32 scratch=allocBuf(ColorShape,DriverStorage,65536u,128u,128u,512u,4u,GenFmtBGRA8Unorm,0u);
                    *test.renderPlan=*drp;
                    auto &producer=test.renderPlan->draws[0];
                    auto &reader=test.renderPlan->draws[1];
                    producer.targetID=scratch; producer.targetWidth=producer.targetHeight=128u; producer.targetPitch=512u;
                    reader.psTexID=scratch; reader.psTexWidth=reader.psTexHeight=128u; reader.psTexPitch=512u;
                    const auto prior=test.renderedSampleBytes;
                    const auto count=test.pooledColors;
                    const auto copied=test.uploadedTextureBytes;
                    assert(test.executeRender(pool));
                    assert(test.pooledColors==count+1u && test.renderedSampleBytes==prior+65536u && test.uploadedTextureBytes==copied+4096u);
                    assert(test.gt->renderedOffset==IGGT_FULL_LARGE_TEX_OFFSET+4096u && test.gt->sampledOffset==test.gt->renderedOffset);
                    U32 value=0;
                    assert(test.gt->sampledValue==0xff112233u && pool.readData(scratch,0u,&value,4u) && value==test.gt->sampledValue);
                    producer.doClear=false; producer.scissorEnable=true; producer.scissorMinX=1; producer.scissorMaxX=2;
                    producer.scissorMinY=1; producer.scissorMaxY=2;
                    assert(test.executeRender(pool) && test.pooledColors==count+1u);
                    producer.scissorEnable=false; producer.targetIsTileY=reader.psTexIsTileY=true;
                    assert(test.executeRender(pool) && test.renderedSampleBytes==prior+131072u);
                    assert(!planSampledOutput(*test.renderPlan,producer,1u,4096u,4096u+65536u-1u));
                    reader.psTexOffset=4096u;
                    assert(!planSampledOutput(*test.renderPlan,producer,1u,4096u,IGGT_FULL_LARGE_TEX_BYTES));
                }
                {
                    // A -> sample A into B -> A: leave A in the GPU arena
                    // across both passes and publish only the last version.
                    const U32 n=512u*512u*4u;
                    const U32 repeated=allocBuf(ColorShape,DriverStorage,n,512,512,2048,4,GenFmtBGRA8Unorm,0u);
                    *test.renderPlan=*drp;
                    auto &t=*test.renderPlan;
                    t.drawCount=3u;
                    auto &p=t.draws[0]; auto &sample=t.draws[1];
                    p.targetID=repeated; p.targetWidth=p.targetHeight=512u; p.targetPitch=2048u;
                    p.doClear=false;
                    sample.psTexID=repeated; sample.psTexWidth=sample.psTexHeight=512u; sample.psTexPitch=2048u;
                    t.draws[2]=p;
                    const U32 passes=test.residentPasses;
                    const U64 loads=test.residentLoadSaved, stores=test.residentStoreSaved;
                    assert(test.executeRender(pool) && test.residentPasses==passes+2u);
                    assert(test.residentLoadSaved==loads+n && test.residentStoreSaved==stores+n && t.residentCount==1u);
                    U32 check=0u;
                    assert(pool.readData(repeated,0u,&check,4u) && check==0xff112233u);
                    {
                        auto &tail=t.draws[2];
                        p.scissorEnable=tail.scissorEnable=true;
                        p.scissorMinX=13u; p.scissorMinY=5u; p.scissorMaxX=14u; p.scissorMaxY=6u;
                        tail.scissorMinX=8u; tail.scissorMinY=17u; tail.scissorMaxX=10u; tail.scissorMaxY=19u;
                        test.gt->markScissors=true;
                        const U64 clipped=test.residentClippedBytes;
                        assert(test.executeRender(pool) && test.residentClippedBytes==clipped+n-7u*15u*4u);
                        auto pixel=[&](U32 x,U32 y) {
                            U32 v=0u; assert(pool.readData(repeated,y*2048u+x*4u,&v,4u)); return v;
                        };
                        assert(pixel(0,0)==0xff112233u && pixel(13,5)==0xffabcde0u && pixel(14,6)==0xffabcde1u &&
                               pixel(8,17)==0xffabcde0u && pixel(10,19)==0xffabcde1u);
                        // Feedback forces an intermediate publish. The next store starts a fresh rectangle.
                        const auto savedTail=tail;
                        tail.psTexID=repeated; tail.psTexWidth=tail.psTexHeight=512u; tail.psTexPitch=2048u;
                        const U64 barrier=test.residentClippedBytes;
                        assert(test.executeRender(pool) && test.residentClippedBytes==barrier+2u*n-(4u+9u)*4u);
                        assert(!t.resident[0].dirty.right && !t.resident[0].dirty.bottom && pixel(0,0)==0xff112233u);
                        test.gt->markScissors=false;
                        tail=savedTail;
                        p.doClear=true;
                        const U64 full=test.residentClippedBytes;
                        assert(test.executeRender(pool) && test.residentClippedBytes==full);
                        p.doClear=false; p.scissorEnable=tail.scissorEnable=false;
                    }
                    sample.psTexOffset=64u; planResidentColors(pool,t); assert(!t.residentCount);
                    sample.psTexOffset=0u; sample.psHasUav=true; planResidentColors(pool,t); assert(!t.residentCount);
                    sample.psHasUav=false; sample.psBufID[2]=repeated; planResidentColors(pool,t); assert(!t.residentCount);
                    sample.psBufID[2]=0u; sample.targetID=repeated; planResidentColors(pool,t); assert(!t.residentCount);
                    sample.targetID=rtId; t.resolveCount=1u; planResidentColors(pool,t); assert(!t.residentCount);
                    t.resolveCount=0u; planResidentColors(pool,t); assert(t.residentCount==1u);
                    // A read of the original contents in the first writer
                    // must have its own sampled copy, before the GPU writes.
                    auto saved=p;
                    p.psTexID=repeated; p.psTexWidth=p.psTexHeight=512u; p.psTexPitch=2048u;
                    planResidentColors(pool,t);
                    assert(t.residentCount==1u && !(t.residentStores[0]&1u) && !t.execStagedTex[0].src.id);
                    p=saved;
                    auto &last=t.draws[2]; const auto original=last;
                    last.psTexID=repeated; last.psTexWidth=last.psTexHeight=512u; last.psTexPitch=2048u;
                    planResidentColors(pool,t);
                    assert(t.residentCount==1u && (t.residentStores[0]&1u) && (t.residentStores[2]&1u));
                    last=original;
                    auto &res=pool.buffers[repeated-1u]; auto &other=pool.buffers[rtId-1u];
                    res.isExternal=res.isIOSurface=true;
                    res.map.surface=new IOSurface(512,512,2048,4,n,caller);
                    planResidentColors(pool,t); assert(t.residentCount==1u);
                    auto &alias=pool.buffers[tex0Id-1u];
                    alias.isExternal=alias.isIOSurface=true; alias.map.surface=res.map.surface;
                    sample.psTexID=tex0Id;
                    p.psTexID=last.psTexID=0u;
                    planResidentColors(pool,t);
                    assert(t.residentCount==1u && !(t.residentStores[0]&1u));
                    U32 images=1u, end=t.residentEnd;
                    t.execStagedTex[0].src.id=repeated;
                    assert(planDrawTextures(t,sample,IGGT_FULL_LARGE_TEX_BYTES,images,end,&pool) && images==1u && t.execTexIndices[0]==0u);
                    alias.map.surfacePlaneOffset=4096u;
                    planResidentColors(pool,t);
                    assert(t.residentCount==1u && (t.residentStores[0]&1u));
                    alias.map.surfacePlaneOffset=0u; alias.map.surface=nullptr; alias.isExternal=alias.isIOSurface=false;
                    // A user-pointer reader can share a page with the owner
                    // even at a different virtual address. Exercise both an
                    // overlap on its last page and the fail-closed cases.
                    {
                        alias.isExternal=true;
                        auto &m=alias.map;
                        IOBufferMemoryDescriptor user(Page*2u);
                        user.prepare(kIODirectionOut);
                        m.surfaceDesc=&user; m.surfacePrepared=m.isReadOnly=true; m.surfaceDir=kIODirectionOut;
                        auto *md=res.map.surface->md;
                        res.map.surfacePlaneSize=n; md->testBase=0x30000000u;
                        res.map.access=&test.surfaces;
                        auto barrier=[&](bool expected,U32 budget=32768u) {
                            assert(!md->prepared);
                            ResidentPageCheck proof(test.externalScratch,test.surfaces);
                            proof.budget=budget;
                            planResidentColors(pool,t,&proof);
                            assert(t.residentCount==1u && bool(t.residentStores[0]&1u)==expected && (t.residentStores[2]&1u));
                            assert(proof.checked==U32(!expected) && proof.uncertain==U32(expected));
                            if (!expected) {
                                assert(md->prepared==1);
                                SurfaceTransfer present(&test.surfaces);
                                assert(present.begin(md,kIODirectionOut) && !present.temporary && md->prepared==1);
                            }
                            if (proof.tried) for (U32 i=0;i<ResidentPageCheck::ScratchBytes;++i) assert(!test.externalScratch[i]);
                        };
                        user.testBase=0x50000000u; barrier(false);
                        user.testLast=md->testBase+n-1u; barrier(true);
                        user.testLast=md->testBase-1u; barrier(true);
                        user.testLast=md->testBase+n; barrier(false);
                        user.testLast=0; user.testBase=0; barrier(true);
                        user.testBase=0x50000000u; barrier(true,1u);
                        m.isReadOnly=false; barrier(true);
                        assert(!md->prepared && user.prepared==1);
                        user.complete(kIODirectionOut);
                        m.surfaceDesc=nullptr; m.surfacePrepared=false; m.surfaceDir=0u;
                        alias.isExternal=false; res.map.surfacePlaneSize=0u; res.map.access=nullptr;
                    }
                    sample.psTexID=repeated; last=original; p=saved;
                    other.isExternal=other.isIOSurface=true; other.map.surface=res.map.surface;
                    planResidentColors(pool,t); assert(!t.residentCount);
                    other.map.surface=nullptr; other.isExternal=other.isIOSurface=false;
                    res.map.surface->md->purgeState=kIOMemoryPurgeableVolatile;
                    planResidentColors(pool,t); assert(!t.residentCount);
                    OSSafeReleaseNULL(res.map.surface); res.isExternal=res.isIOSurface=false;
                }
                {
                    *test.renderPlan=*drp;
                    auto &t=*test.renderPlan;
                    auto &d=t.draws[0];
                    // Large 4:2:0 video surfaces can have a non-page-aligned
                    // origin and padding after every row except the last.
                    d.psTexWidth=1920u; d.psTexHeight=1080u; d.psTexPitch=8000u;
                    d.psTexBpp=4u; d.psTexGenFormat=GenFmtRG16Unorm;
                    U32 images=0,bytes=0;
                    assert(planDrawTextures(t,d,IGGT_FULL_LARGE_TEX_BYTES,images,bytes));
                    assert(images==1u && bytes==8000u*1080u && t.execStagedTex[0].pitch==8000u);
                    images=0;bytes=IGGT_FULL_LARGE_TEX_BYTES-7680u*1080u;
                    assert(planDrawTextures(t,d,IGGT_FULL_LARGE_TEX_BYTES,images,bytes));
                    assert(images==1u && t.execStagedTex[0].pitch==7680u && bytes==IGGT_FULL_LARGE_TEX_BYTES);
                    images=bytes=0; d.psTexWidth=3840u; d.psTexHeight=2160u; d.psTexBpp=2u;
                    d.psTexGenFormat=GenFmtR16Unorm;
                    assert(planDrawTextures(t,d,IGGT_FULL_LARGE_TEX_BYTES,images,bytes));
                    assert(images==1u && t.execStagedTex[0].pitch==8000u && bytes==8000u*2160u);
                    auto img=t.execStagedTex[0];
                    assert(planeReadSpan(img)==2159u*8000u+7680u);
                    img.scale=2u; assert(!planeReadSpan(img)); img.scale=1u;
                    img.src.isTileY=true; assert(!planeReadSpan(img)); img.src.isTileY=false;
                    img.pitch=7680u; assert(!planeReadSpan(img)); img.pitch=8000u;
                    img.src.samplerFlags|=IGGT_SAMPLER_FLAG_3D; assert(!planeReadSpan(img));
                }
                drp->draws[1].passStart=false;

                // Wave 24b: >64-draw single pass (70 draws) chunks cleanly into 64 (CLEAR) + 6 (LOAD continuation)!
                drp->drawCount=70u;
                for (U32 k=2u;k<70u;++k) drp->draws[k]=drp->draws[1];
                *test.renderPlan=*drp;
                const U32 passesBefore70=test.render3DPasses;
                test.gt->lastRenderReq=captured;
                assert(test.executeRender(pool));
                test.gt->lastRenderReq=nullptr;
                assert(test.render3DPasses==passesBefore70+2u &&
                       captured->drawCount==6u &&
                       captured->loadAction==IGGT_LOAD_ACTION_LOAD &&
                       (captured->flags & IGGT_FULL_FLAG_GPU_CLEAR)==0u);

                // Wave 26: Sub-range A64 dedup: 20 draws slicing staggered offsets out of ONE 64 KiB buffer
                // share a single 64 KiB arena block (never overflowing the 1 MiB DATA arena)!
                const U32 bigLutId=allocBuf(BufferShape,ApplicationBuffer,65536u,0,0,0,0,0,0u);
                drp->drawCount=20u;
                for (U32 k=0;k<20u;++k) {
                    drp->draws[k]=drp->draws[0];
                    drp->draws[k].passStart=(k==0u);
                    drp->draws[k].doClear=(k==0u);
                    drp->draws[k].psBufID[0]=bigLutId;
                    drp->draws[k].psBufOffset[0]=k*256u;
                    drp->draws[k].psBufBytes[0]=65536u-k*256u;
                    drp->draws[k].psBufBti[0]=2u;
                    auto &sj=resetJob(tmpJobC); sj=dPsJ;
                    sj.curbe[0]=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+0x100100u+k*256u;
                    seedCache(sj,0u);
                }
                *test.renderPlan=*drp;
                test.gt->lastRenderReq=captured;
                assert(test.executeRender(pool));
                test.gt->lastRenderReq=nullptr;
                // Total DATA flush end is ~0x100100 + 65536 (~0x110100), NOT 20*64 KiB!
                assert(captured->flushVertBytes<=0x110200u);

                // Wave 32: 0-draw clearOnly & isNoOp executeRender() paths!
                std::memset(drp,0,sizeof(*drp));
                drp->valid=true; drp->isNoOp=true; drp->drawCount=0u;
                *test.renderPlan=*drp;
                assert(test.executeRender(pool));
                drp->isNoOp=false; drp->clearOnly=true; drp->doClear=true;
                drp->targetID=rtId; drp->width=64; drp->height=32; drp->pitch=256;
                drp->bpp=4; drp->genFormat=GenFmtBGRA8Unorm;
                drp->clearBgra=0xff112233u;
                float cRgba[4]={0.2f,0.4f,0.6f,1.0f};
                std::memcpy(drp->clearRgbaBits,cRgba,16u);
                *test.renderPlan=*drp;
                assert(test.executeRender(pool));
                U32 clrChk=0;
                assert(pool.readData(rtId,0u,&clrChk,4u) && clrChk==packClearPixel(0.2f,0.4f,0.6f,1.0f,GenFmtBGRA8Unorm));
                delete drp;

                // Odd-width 13x5 R8Unorm subrect copy via executeTransferIO (rowBytes=13, non-4B multiple!)
                unsigned char oddSrc[5*16]={}, oddDst[64*8]={};
                for (U32 y=0;y<5;++y) for (U32 x=0;x<13;++x) oddSrc[y*16+x]=static_cast<unsigned char>(0x20u+y*13u+x);
                std::memset(oddDst,0xEE,sizeof(oddDst));
                assert(pool.writeData(vb0Id,0u,oddSrc,sizeof(oddSrc)));
                assert(pool.writeData(vb1Id,0u,oddDst,sizeof(oddDst)));
                test.work->plan={};
                test.work->plan.count=1u;
                test.work->plan.ops[0]={{vb0Id,0u},{vb1Id,64u+5u},13u*5u,0u,13u,5u,16u,64u,0u,0u,0u,0u,false,false};
                assert(test.execute(pool));
                assert(pool.readData(vb1Id,0u,oddDst,sizeof(oddDst)));
                for (U32 y=0;y<5;++y) {
                    assert(!std::memcmp(oddDst+(1u+y)*64u+5u,oddSrc+y*16u,13u));
                    assert(oddDst[(1u+y)*64u+4u]==0xEEu && oddDst[(1u+y)*64u+18u]==0xEEu);
                }

                // Wave 21: End-to-end GPU Linear -> TileY subrect -> Linear roundtrip via executeTransferIO
                // AND SIMD8 2D multi-tpg (gy=4, tpg=4, useRawIndirect=true) via executeCompute!
                const U32 tyTexId=allocBuf(ColorShape,DriverStorage,64u*256u,64,64,256,4,GenFmtBGRA8Unorm,0u);
                pool.buffers[tyTexId-1].isTileY=true;
                std::vector<unsigned char> tyInit(64u*256u,0x5Au);
                assert(pool.writeData(tyTexId,0u,tyInit.data(),U32(tyInit.size())));
                std::vector<unsigned char> patchIn(11u*19u*4u), patchOut(11u*19u*4u,0);
                for (U32 i=0;i<patchIn.size();++i) patchIn[i]=static_cast<unsigned char>((i*13u+7u)&0xFFu);
                assert(pool.writeData(vb0Id,0u,patchIn.data(),U32(patchIn.size())));
                test.work->plan={};
                test.work->plan.count=2u;
                // op 0: Linear vb0 -> TileY tyTexId at (x=7px=28B, y=9) size 19x11
                test.work->plan.ops[0]={{vb0Id,0u},{tyTexId,0u},U32(patchIn.size()),0u,19u*4u,11u,19u*4u,256u,0u,0u,7u*4u,9u,false,true};
                // op 1: TileY tyTexId at (x=7px=28B, y=9) -> Linear vb1
                test.work->plan.ops[1]={{tyTexId,0u},{vb1Id,0u},U32(patchIn.size()),0u,19u*4u,11u,256u,19u*4u,7u*4u,9u,0u,0u,true,false};
                assert(test.execute(pool));
                assert(pool.readData(vb1Id,0u,patchOut.data(),U32(patchOut.size())));
                assert(patchOut==patchIn);
                // Surrounding TileY sentinel bytes outside (7..26, 9..20) must remain untouched (0x5A)!
                U32 borderPx=0u;
                assert(pool.readTileYRect(tyTexId,0u,256u,6u*4u,9u,&borderPx,4u,4u,1u,nullptr,0u) && borderPx==0x5A5A5A5Au);
                U64 tyId64=tyTexId;
                assert(!method(shared,1,nullptr,0,nullptr,0,&tyId64));

                // SIMD8 2D multi-tpg (gy=4, tpg=4, useRawIndirect=true) must succeed without fold1d!
                auto &s8p=*test.computePlan;
                std::memset(&s8p,0,sizeof(s8p));
                s8p.valid=true; s8p.kernelBytes=16u; s8p.kernel[0]=0x88;
                s8p.curbeDwords=8u; s8p.iddCurbeReadRegs=2u; s8p.iddCrossThreadRegs=2u;
                s8p.useRawIndirect=true; s8p.indirectBytes=64u;
                s8p.groupCountX=4u; s8p.groupCountY=4u; s8p.threadsPerGroup=4u;
                s8p.simdWidth=8u; s8p.bindingCount=1u;
                s8p.bindings[0]={a64Id,0u,256u,true,false};
                auto &s8J=resetJob(tmpJobA);
                s8J.stage=IGGT_TRANS_STAGE_COMPUTE; s8J.gen11Bytes=16u; s8J.curbeDwords=8u;
                s8J.threadsPerGroup=4u; s8J.groupCountY=4u; s8J.simd16=0u; s8J.reserved[1]=1u;
                std::memcpy(s8J.gen11,s8p.kernel,16u);
                seedCache(s8J,0u);
                IgGtFullComputeRequest capS8={};
                test.gt->lastComputeReq=&capS8;
                assert(test.executeCompute(pool));
                test.gt->lastComputeReq=nullptr;
                assert(capS8.groupCountX==4u && capS8.groupCountY==4u && capS8.threadsPerGroup==4u &&
                       (capS8.flags & IGGT_FULL_COMPUTE_RAW_INDIRECT)!=0u &&
                       (capS8.flags & (IGGT_FULL_COMPUTE_SIMD16 | IGGT_FULL_COMPUTE_SIMD32))==0u);

                // Wave 49: Empty 0-dispatch compute plan (isNoOp=true) succeeds cleanly without touching RCS0,
                // and executes optional trailing postBlit!
                const U64 passesBefore=test.properties["NativeComputePasses"];
                ComputePlan &np=*test.computePlan;
                std::memset(&np,0,sizeof(np));
                np.valid=true; np.isNoOp=true;
                assert(test.executeCompute(pool,true));
                assert(test.properties["NativeComputePasses"]==passesBefore);
                np.hasPostBlit=true; np.postBlit.count=1u; np.postBlit.isNoOp=false;
                Transfer &pbOp=np.postBlit.ops[0];
                pbOp={}; pbOp.dst={a64Id,0u}; pbOp.fill=0xCAFEBABEu; pbOp.length=pbOp.rowBytes=pbOp.dstPitch=64u; pbOp.rows=1u;
                assert(test.executeCompute(pool,true));
                U32 filledWord=0u;
                assert(pool.readData(a64Id,0u,&filledWord,4u) && filledWord==0xCAFEBABEu);

                // Wave 52: Reused-queue compute BTI reconciliation from iggt-shaderd IGA_GEN11 masks!
                // Case 1 (TestA): planCompute guessed texOut.bti=0, shader writes BTI 1 -> snaps to texBti=1!
                // Case 2 (boxBlur): planCompute guessed texIn=0, texOut=1, shader reads BTI 1 & writes BTI 2 -> snaps to 1 & 2!
                // Case 3 (3-tex): planCompute guessed texIn=0, texIn2=1, texOut=2, shader reads BTI 1,2 & writes BTI 3 -> snaps to 1,2,3!
                ComputePlan &rp52=*test.computePlan;
                std::memset(&rp52,0,sizeof(rp52));
                rp52.valid=true; rp52.kernelBytes=16u; rp52.kernel[0]=0x52;
                rp52.curbeDwords=8u; rp52.iddCurbeReadRegs=2u; rp52.iddCrossThreadRegs=2u;
                rp52.useRawIndirect=true; rp52.indirectBytes=64u;
                rp52.groupCountX=4u; rp52.groupCountY=4u; rp52.threadsPerGroup=1u; rp52.simdWidth=8u;
                rp52.texOut={tex0Id,32u,32u,128u,4u,GenFmtBGRA8Unorm,0u,false,true};
                auto &j52=resetJob(tmpJobA);
                j52.stage=IGGT_TRANS_STAGE_COMPUTE; j52.gen11Bytes=16u; j52.curbeDwords=8u;
                j52.threadsPerGroup=1u; j52.groupCountY=4u; j52.simd16=0u; j52.reserved[1]=1u;
                std::memcpy(j52.gen11,rp52.kernel,16u);
                seedCache(j52, IGGT_TRANS_REPLY_COMP_TEX_MASK_VALID |
                               ((1u<<1) << IGGT_TRANS_REPLY_COMP_TEX_WRITE_SHIFT));
                IgGtFullComputeRequest cap52={};
                test.gt->lastComputeReq=&cap52;
                assert(test.executeCompute(pool,true));
                assert(cap52.texBti==1u);
                // Case 2 (boxBlur): texIn=0, texOut=1 -> reconciled to texIn=1, texOut=2!
                rp52.kernel[0]=0x53; j52.gen11[0]=0x53;
                rp52.texOut={tex0Id,32u,32u,128u,4u,GenFmtBGRA8Unorm,1u,false,true};
                rp52.texIn ={tex1Id,32u,32u,64u,1u,GenFmtR8Unorm,0u,false,false};
                seedCache(j52, IGGT_TRANS_REPLY_COMP_TEX_MASK_VALID |
                               ((1u<<2) << IGGT_TRANS_REPLY_COMP_TEX_WRITE_SHIFT) |
                               ((1u<<1) << IGGT_TRANS_REPLY_COMP_TEX_READ_SHIFT));
                cap52={};
                assert(test.executeCompute(pool,true));
                assert(cap52.texBti==2u && cap52.texInBti==1u);
                // Case 3 (3-tex shifted): texIn=0, texIn2=1, texOut=2 -> reconciled to texIn=1, texIn2=2, texOut=3!
                rp52.kernel[0]=0x54; j52.gen11[0]=0x54;
                rp52.texOut={tex0Id,32u,32u,128u,4u,GenFmtBGRA8Unorm,2u,false,true};
                rp52.texIn ={tex1Id,32u,32u,64u,1u,GenFmtR8Unorm,0u,false,false};
                rp52.texIn2={tex1Id,32u,32u,64u,1u,GenFmtR8Unorm,1u,false,false};
                seedCache(j52, IGGT_TRANS_REPLY_COMP_TEX_MASK_VALID |
                               ((1u<<3) << IGGT_TRANS_REPLY_COMP_TEX_WRITE_SHIFT) |
                               (((1u<<1)|(1u<<2)) << IGGT_TRANS_REPLY_COMP_TEX_READ_SHIFT));
                cap52={};
                assert(test.executeCompute(pool,true));
                test.gt->lastComputeReq=nullptr;
                assert(cap52.texBti==3u && cap52.texInBti==1u && cap52.texIn2Bti==2u);

                // Wave 53: executeRender maps RGBA32Float (0x000, bpp=16) -> IGGT_SURF_FMT_RGBA32_FLOAT (0x200)
                // on BOTH colorFormat (with CLEAR_F32) and sampled texFormat, AND clearOnly writes 16B float4 pixels!
                const U32 f32RtId=allocBuf(0x10000101u,DriverStorage,32u*512u,32,32,512,16,GenFmtRGBA32Float,0u);
                auto *rp53=new RenderPlan();
                std::memset(rp53,0,sizeof(*rp53));
                rp53->valid=true; rp53->clearOnly=true; rp53->doClear=true;
                rp53->targetID=f32RtId; rp53->width=32; rp53->height=32; rp53->pitch=512;
                rp53->bpp=16; rp53->genFormat=GenFmtRGBA32Float;
                rp53->clearRgbaBits[0]=0x3f800000u; rp53->clearRgbaBits[1]=0x40000000u;
                rp53->clearRgbaBits[2]=0x40400000u; rp53->clearRgbaBits[3]=0x40800000u;
                *test.renderPlan=*rp53;
                assert(test.executeRender(pool));
                U32 f32Px[4]={};
                assert(pool.readData(f32RtId,512u+16u,f32Px,16u) &&
                       f32Px[0]==0x3f800000u && f32Px[1]==0x40000000u &&
                       f32Px[2]==0x40400000u && f32Px[3]==0x40800000u);
                // Now 1-draw render into RGBA32Float RT sampling RGBA32Float texture -> colorFormat & texFormat == 0x200!
                std::memset(rp53,0,sizeof(*rp53));
                rp53->valid=true; rp53->drawCount=1u;
                auto &d53=rp53->draws[0];
                d53.targetID=f32RtId; d53.targetWidth=32; d53.targetHeight=32; d53.targetPitch=512;
                d53.targetBpp=16; d53.targetGenFormat=GenFmtRGBA32Float;
                d53.passStart=true; d53.doClear=true; d53.hasClearRgba=true;
                d53.clearRgbaBits[0]=0x3f800000u; d53.clearRgbaBits[3]=0x3f800000u;
                d53.topology=4u; d53.vertexCount=3u; d53.instanceCount=1u;
                d53.sbeAttrs=1u; d53.vsConstGrfs=2u; d53.psConstGrfs=0u;
                d53.psTexID=f32RtId; d53.psTexWidth=32; d53.psTexHeight=32; d53.psTexPitch=512;
                d53.psTexBpp=16; d53.psTexGenFormat=GenFmtRGBA32Float; d53.psTexBti=1u;
                d53.vsBytes=16u; d53.psBytes=16u; d53.vs[0]=0x53; d53.ps[0]=0x54;
                auto &v53J=resetJob(tmpJobA), &p53J=resetJob(tmpJobB);
                v53J.stage=IGGT_TRANS_STAGE_VS; v53J.gen11Bytes=16u; v53J.constGrfs=2u; v53J.sbeAttrs=1u;
                std::memcpy(v53J.gen11,d53.vs,16u);
                p53J.stage=IGGT_TRANS_STAGE_PS; p53J.gen11Bytes=16u; p53J.sbeAttrs=1u;
                p53J.psTexBti=1u; p53J.curbeDwords=2u;
                std::memcpy(p53J.gen11,d53.ps,16u);
                seedCache(v53J,0u); seedCache(p53J,0u);
                *test.renderPlan=*rp53;
                test.gt->lastRenderReq=captured;
                assert(test.executeRender(pool));
                test.gt->lastRenderReq=nullptr;
                assert(captured->colorFormat==IGGT_SURF_FMT_RGBA32_FLOAT &&
                       (captured->flags & IGGT_FULL_FLAG_CLEAR_F32)!=0u &&
                       captured->draws[0].texFormat==IGGT_SURF_FMT_RGBA32_FLOAT);
                // Wave 54: Fast 16-byte-periodic TileY clearOnly for 16-bpp RGBA32Float (verify via readTileYToLinear)!
                const U32 f32TyId=allocBuf(0x10000101u,DriverStorage,32u*512u,32,32,512,16,GenFmtRGBA32Float,3u);
                std::memset(rp53,0,sizeof(*rp53));
                rp53->valid=true; rp53->clearOnly=true; rp53->doClear=true; rp53->targetIsTileY=true;
                rp53->targetID=f32TyId; rp53->width=32; rp53->height=32; rp53->pitch=512;
                rp53->bpp=16; rp53->genFormat=GenFmtRGBA32Float;
                rp53->clearRgbaBits[0]=0x3f800000u; rp53->clearRgbaBits[1]=0x40000000u;
                rp53->clearRgbaBits[2]=0x40400000u; rp53->clearRgbaBits[3]=0x40800000u;
                *test.renderPlan=*rp53;
                assert(test.executeRender(pool));
                std::vector<unsigned char> linOut(32u*512u,0);
                assert(pool.readTileYToLinear(f32TyId,0u,512u,linOut.data(),512u,32u,32u,16u,nullptr,0u));
                for (U32 y : {0u, 19u, 31u}) {
                    for (U32 x : {0u, 17u, 31u}) {
                        U32 px[4]={};
                        std::memcpy(px,linOut.data()+y*512u+x*16u,16u);
                        assert(px[0]==0x3f800000u && px[1]==0x40000000u &&
                               px[2]==0x40400000u && px[3]==0x40800000u);
                    }
                }
                // Wave 58: 66-draw chunked executeRender pass (chunk 0=64 draws CLEAR, chunk 1=2 draws LOAD)
                // verifying per-chunk vsBufCursor reset to 0x100000 so 65..256-draw passes get 4x data arena capacity!
                std::memset(rp53,0,sizeof(*rp53));
                rp53->valid=true; rp53->drawCount=66u;
                for (U32 d=0u;d<66u;++d) {
                    auto &cd=rp53->draws[d];
                    cd.targetID=rtId; cd.targetWidth=64; cd.targetHeight=32; cd.targetPitch=256;
                    cd.targetBpp=4; cd.targetGenFormat=GenFmtBGRA8Unorm;
                    cd.passStart=(d==0u); cd.doClear=(d==0u);
                    cd.topology=4u; cd.vertexCount=3u; cd.instanceCount=1u;
                    cd.sbeAttrs=1u; cd.vsConstGrfs=2u; cd.psConstGrfs=0u;
                    cd.vsBufID=a64Id; cd.vsBufOffset=0u; cd.vsBufBytes=4096u; cd.vsBufBti=1u;
                    cd.vsBytes=16u; cd.psBytes=16u; cd.vs[0]=0x58; cd.ps[0]=0x59;
                }
                auto &v58J=resetJob(tmpJobA), &p58J=resetJob(tmpJobB);
                v58J.stage=IGGT_TRANS_STAGE_VS; v58J.gen11Bytes=16u; v58J.constGrfs=2u; v58J.sbeAttrs=1u;
                v58J.vsBufBaseVa=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+0x100000u; v58J.vsBufBti=1u;
                v58J.gen11[0]=0x58;
                p58J.stage=IGGT_TRANS_STAGE_PS; p58J.gen11Bytes=16u; p58J.sbeAttrs=1u; p58J.curbeDwords=2u;
                p58J.gen11[0]=0x59;
                seedCache(v58J,0u); seedCache(p58J,0u);
                const U32 rPassesBefore=test.render3DPasses;
                *test.renderPlan=*rp53;
                test.gt->lastRenderReq=captured;
                assert(test.executeRender(pool));
                test.gt->lastRenderReq=nullptr;
                // Chunk 0 (64 draws) + chunk 1 (2 draws) = 2 render passes, last chunk has drawCount==2 & LOAD!
                assert(test.render3DPasses==rPassesBefore+2u &&
                       captured->drawCount==2u && captured->loadAction==IGGT_LOAD_ACTION_LOAD &&
                       test.renderPlan->execVsBufOffs[0]==0x100000u &&
                       test.renderPlan->execVsBufOffs[64]==0x100000u);
                // One large draw reclaims the unused end of the vertex region.
                rp53->drawCount=1u;
                auto &large=rp53->draws[0];
                large.vsBufBytes=0x100000u;
                large.vsBufID=allocBuf(BufferShape,ApplicationBuffer,large.vsBufBytes,0,0,0,0,0,0);
                v58J.vsBufBaseVa=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+128u;
                seedCache(v58J,0u);
                *test.renderPlan=*rp53;
                assert(test.executeRender(pool) && test.renderPlan->execVsBufOffs[0]==128u);
                // The mock renderer writes pixel 0; a scissored LOAD may only
                // transfer the clipped rows back to the original resource.
                large.doClear=false; large.scissorEnable=true;
                large.scissorMinX=4; large.scissorMaxX=31; large.scissorMinY=3; large.scissorMaxY=18;
                const U32 original=0x01234567;
                assert(pool.writeData(rtId,0,&original,4));
                *test.renderPlan=*rp53;
                U32 checkPixel=0;
                assert(test.executeRender(pool) && pool.readData(rtId,0,&checkPixel,4) && checkPixel==original);
                // A clipped LOAD crosses an X tile edge and a Y band boundary.
                // Check the last touched tile, deliberate mock output outside
                // the clip, and untouched neighbors inside the copied bands.
                large.targetWidth=256; large.targetHeight=128; large.targetPitch=1024;
                large.targetID=allocBuf(ColorShape,DriverStorage,128*1024,256,128,1024,4,GenFmtBGRA8Unorm,3u);
                large.targetIsTileY=true;
                large.scissorMinX=62; large.scissorMaxX=66; large.scissorMinY=45; large.scissorMaxY=65;
                std::vector<U32> tiles(128*256,original);
                assert(pool.writeData(large.targetID,0,tiles.data(),128*1024));
                const U32 changed=U32(tileYOffset(66u*4u,65u,1024u));
                test.gt->testTileByteOffset=changed;
                const U64 avoided=test.avoidedTileBytes;
                *test.renderPlan=*rp53;
                assert(test.executeRender(pool) && test.avoidedTileBytes==avoided+2u*(32u-4u)*4096u);
                test.gt->testTileByteOffset=0;
                assert(pool.readData(large.targetID,0,tiles.data(),128*1024));
                for (U32 k=0;k<tiles.size();++k) assert(tiles[k]==(k==changed/4u ? 0xff227744u : original));
                // The 16 MiB texture would overlap depth in the compact pool.
                const U32 bigTexId=allocBuf(ColorShape,DriverStorage,2048u*2048u*4u,2048,2048,8192,4,GenFmtBGRA8Unorm,0u);
                std::memset(rp53,0,sizeof(*rp53));
                rp53->valid=true; rp53->drawCount=1u;
                auto &d61=rp53->draws[0];
                d61.targetID=rtId; d61.targetWidth=64; d61.targetHeight=32; d61.targetPitch=256;
                d61.targetBpp=4; d61.targetGenFormat=GenFmtBGRA8Unorm;
                d61.passStart=true; d61.doClear=true; d61.hasDepth=true;
                d61.depthTestEnable=true; d61.depthWriteEnable=true; d61.depthCompareOp=2u;
                d61.topology=4u; d61.vertexCount=3u; d61.instanceCount=1u;
                d61.sbeAttrs=1u; d61.vsConstGrfs=2u; d61.psConstGrfs=0u;
                d61.psTexID=bigTexId; d61.psTexWidth=2048; d61.psTexHeight=2048; d61.psTexPitch=8192;
                d61.psTexBpp=4; d61.psTexGenFormat=GenFmtBGRA8Unorm; d61.psTexBti=1u;
                d61.vsBytes=16u; d61.psBytes=16u; d61.vs[0]=0x53; d61.ps[0]=0x54;
                *test.renderPlan=*rp53;
                test.gt->lastRenderReq=captured;
                assert(test.executeRender(pool));
                test.gt->lastRenderReq=nullptr;
                assert((captured->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE)!=0u &&
                       (captured->flags & IGGT_FULL_FLAG_TEX_EXTENDED)==0u &&
                       captured->texBaseOffset==IGGT_FULL_LARGE_TEX_OFFSET &&
                       captured->draws[0].texWidth==2048u && captured->draws[0].texHeight==2048u &&
                       captured->flushTexBytes==2048u*2048u*4u);

                *test.renderPlan=*rp53;
                auto &tall=test.renderPlan->draws[0];
                tall.targetID=allocBuf(ColorShape,DriverStorage,7680u*1200u,1840u,1200u,7680u,4u,GenFmtBGRA8Unorm,0u);
                tall.targetWidth=1840u; tall.targetHeight=1200u; tall.targetPitch=7680u; tall.hasStencil=true;
                test.gt->lastRenderReq=captured;
                assert(test.executeRender(pool));
                test.gt->lastRenderReq=nullptr;
                assert((captured->flags&IGGT_FULL_FLAG_HIGH_AUX) && captured->texBaseOffset==IGGT_FULL_LARGE_TEX_OFFSET &&
                       captured->texPoolBytesOverride==IGGT_FULL_HIGH_TEX_BYTES && captured->stencilOffset==IGGT_FULL_HIGH_STENCIL_OFFSET);

                d61.hasDepth=d61.depthTestEnable=d61.depthWriteEnable=false;
                d61.psTexWidth=d61.psTexHeight=d61.psTexPitch=4096u;
                d61.psTexBpp=1u; d61.psTexGenFormat=GenFmtR8Unorm;
                d61.samplerFlags=IGGT_SAMPLER_FLAG_NON_NORM;
                const U32 atlasBytes=4096u*4096u;
                d61.psTexID=allocBuf(0x01000101u,DriverStorage,atlasBytes,4096,4096,4096,1,GenFmtR8Unorm,0u);
                U32 imageCount=0, texEnd=0;
                assert(!planDrawTextures(*rp53,d61,atlasBytes-1u,imageCount,texEnd));
                assert(!imageCount && !texEnd);
                d61.psExtraTexCount=1u;
                d61.psExtraTex[0]={d61.psTexID,0,4096,4096,4096,1,GenFmtR8Unorm,3u,false,0u,0u,0u};
                assert(planDrawTextures(*rp53,d61,atlasBytes,imageCount,texEnd));
                assert(imageCount==1u && texEnd==atlasBytes && rp53->execTexIndices[0]==rp53->execTexIndices[1]);
                // Two independent 16 MiB images force a continuation. Neither may lose a pixel.
                d61.psExtraTexCount=0u; // both commands use the cached single-texture shader
                rp53->drawCount=2u;
                rp53->draws[1]=d61;
                auto &second=rp53->draws[1];
                second.passStart=false; second.doClear=false; second.psExtraTexCount=0u;
                second.psTexID=allocBuf(0x01000101u,DriverStorage,atlasBytes,4096,4096,4096,1,GenFmtR8Unorm,0u);
                const U32 beforeAtlas=test.render3DPasses;
                *test.renderPlan=*rp53;
                test.gt->lastRenderReq=captured;
                assert(test.executeRender(pool));
                assert(test.render3DPasses==beforeAtlas+2 && captured->loadAction==IGGT_LOAD_ACTION_LOAD &&
                       captured->texBaseOffset==32u*IGGT_FULL_PITCH_BYTES && captured->flushTexBytes==atlasBytes &&
                       captured->draws[0].texWidth==4096u && captured->draws[0].texHeight==4096u);
                // High binding pressure alone must trigger a continuation even
                // when all sixteen views fit in a single, shared image.
                auto &denseJob=resetJob(tmpJobC);
                denseJob.stage=IGGT_TRANS_STAGE_PS; denseJob.gen11Bytes=16u; denseJob.sbeAttrs=1u;
                denseJob.reserved[0]=16u|64u;
                denseJob.gen11[0]=0x54;
                seedCache(denseJob,0u);
                d61.psExtraTexCount=15u;
                for (U32 i=0;i<15u;++i) {
                    d61.psExtraTex[i]=d61.psExtraTex[0];
                    d61.psExtraTex[i].bti=i+3u;
                }
                rp53->drawCount=27u;
                for (U32 i=1u;i<rp53->drawCount;++i) {
                    rp53->draws[i]=d61;
                    rp53->draws[i].passStart=rp53->draws[i].doClear=false;
                }
                *test.renderPlan=*rp53;
                assert(test.executeRender(pool));
                assert(test.render3DPasses==beforeAtlas+4u && captured->drawCount==1u &&
                       captured->loadAction==IGGT_LOAD_ACTION_LOAD && captured->flushTexBytes==atlasBytes);
                test.gt->lastRenderReq=nullptr;

                // Wave 62: executeRender staging a DriverStorage MTLHeap-backed TileY texture (psTexIsHeapBacking=true)!
                const U32 heapTexBuf=allocBuf(BufferShape,DriverStorage,32768u,0,0,0,0,0,0);
                std::memset(rp53,0,sizeof(*rp53));
                rp53->valid=true; rp53->drawCount=1u;
                auto &d62=rp53->draws[0];
                d62.targetID=rtId; d62.targetWidth=64; d62.targetHeight=32; d62.targetPitch=256;
                d62.targetBpp=4; d62.targetGenFormat=GenFmtBGRA8Unorm;
                d62.passStart=true; d62.doClear=true;
                d62.topology=4u; d62.vertexCount=3u; d62.instanceCount=1u;
                d62.sbeAttrs=1u; d62.vsConstGrfs=2u; d62.psConstGrfs=0u;
                d62.psTexID=heapTexBuf; d62.psTexOffset=4096u; d62.psTexWidth=32; d62.psTexHeight=32;
                d62.psTexPitch=128; d62.psTexBpp=4; d62.psTexGenFormat=GenFmtBGRA8sRGB; d62.psTexBti=1u;
                d62.psTexIsTileY=true; d62.psTexIsHeapBacking=true;
                d62.vsBytes=16u; d62.psBytes=16u; d62.vs[0]=0x53; d62.ps[0]=0x54;
                *test.renderPlan=*rp53;
                test.gt->lastRenderReq=captured;
                assert(test.executeRender(pool));
                test.gt->lastRenderReq=nullptr;
                assert(captured->draws[0].texWidth==32u && captured->draws[0].texHeight==32u &&
                       captured->draws[0].texFormat==GenFmtBGRA8sRGB);

                // Wave 63: executeRender targeting an MTLHeap-backed TileY RT at non-zero offset (8192):
                // both clearOnly AND 1-draw LOAD+writeback leave offset 0 untouched and populate offset 8192!
                std::memset(rp53,0,sizeof(*rp53));
                rp53->valid=true; rp53->clearOnly=true; rp53->doClear=true;
                rp53->targetID=heapTexBuf; rp53->targetOffset=8192u;
                rp53->width=32; rp53->height=32; rp53->pitch=128; rp53->bpp=4;
                rp53->genFormat=GenFmtBGRA8Unorm; rp53->targetIsTileY=true; rp53->targetIsHeapBacking=true;
                rp53->clearBgra=0xFF112233u;
                rp53->clearRgbaBits[0]=0x3E4CCCCDu; rp53->clearRgbaBits[3]=0x3F800000u;
                *test.renderPlan=*rp53;
                assert(test.executeRender(pool));
                U32 wZero=0xDEADBEEFu, wHeap=0u;
                assert(pool.readData(heapTexBuf,0u,&wZero,4u,true) && wZero==0u);
                assert(pool.readData(heapTexBuf,8192u,&wHeap,4u,true) && wHeap!=0u);
                // Now 1-draw LOAD+writeback into the same MTLHeap RT at offset 8192
                std::memset(rp53,0,sizeof(*rp53));
                rp53->valid=true; rp53->drawCount=1u;
                auto &d63=rp53->draws[0];
                d63.targetID=heapTexBuf; d63.targetOffset=8192u;
                d63.targetWidth=32; d63.targetHeight=32; d63.targetPitch=128;
                d63.targetBpp=4; d63.targetGenFormat=GenFmtBGRA8sRGB;
                d63.targetIsTileY=true; d63.targetIsHeapBacking=true;
                d63.passStart=true; d63.doClear=false;
                d63.topology=4u; d63.vertexCount=3u; d63.instanceCount=1u;
                d63.sbeAttrs=1u; d63.vsConstGrfs=2u; d63.psConstGrfs=0u;
                d63.vsBytes=16u; d63.psBytes=16u; d63.vs[0]=0x53; d63.ps[0]=0x59;
                *test.renderPlan=*rp53;
                test.gt->lastRenderReq=captured;
                assert(test.executeRender(pool));
                test.gt->lastRenderReq=nullptr;
                assert(captured->colorFormat==GenFmtBGRA8sRGB && captured->loadAction==IGGT_LOAD_ACTION_LOAD);

                // Wave 64: executeTransferIO via runIO on an MTLHeap DriverStorage buffer (fill + linear copy + TileY->TileY same-heap)!
                {
                    std::vector<unsigned char> hArena(IGGT_FULL_ARENA_BYTES, 0);
                    unsigned char hScratch[16384]={};
                    auto simBlit=[&](const IgGtFullComputeRequest &req, IgGtFullComputeResponse &rsp) -> bool {
                        auto *d=hArena.data()+IGGT_FULL_DATA_OFFSET;
                        if (req.csCodeOffset==CopyCode)
                            std::memcpy(d+req.outBufOffset,d,req.inBufBytes);
                        else {
                            auto *out32=reinterpret_cast<U32 *>(d+req.outBufOffset);
                            for (U32 i=0;i<req.outBufBytes/4u;++i) out32[i]=req.paramsBits[0];
                        }
                        rsp.groupsExecuted=req.groupCountX; rsp.passIndex=1u; rsp.fenceValue=1u;
                        return true;
                    };
                    // 1) Fill 4096B @ offset 0 of heapTexBuf with 0xCC996633, then copy TileY 32x32 from 0 -> 16384!
                    BlitPlan bp={};
                    bp.count=2u;
                    bp.ops[0].dst={heapTexBuf,0u}; bp.ops[0].length=4096u; bp.ops[0].rowBytes=4096u;
                    bp.ops[0].rows=1u; bp.ops[0].dstPitch=4096u; bp.ops[0].fill=0xCC996633u;
                    bp.ops[0].dstIsHeapBacking=true;
                    bp.ops[1].src={heapTexBuf,0u}; bp.ops[1].dst={heapTexBuf,16384u};
                    bp.ops[1].length=4096u; bp.ops[1].rowBytes=128u; bp.ops[1].rows=32u;
                    bp.ops[1].srcPitch=128u; bp.ops[1].dstPitch=128u;
                    bp.ops[1].srcIsTileY=true; bp.ops[1].dstIsTileY=true;
                    bp.ops[1].srcIsHeapBacking=true; bp.ops[1].dstIsHeapBacking=true;
                    assert(executeTransferIO(bp.ops[0],pool,hArena.data(),hArena.size(),simBlit,hScratch,sizeof(hScratch)));
                    assert(executeTransferIO(bp.ops[1],pool,hArena.data(),hArena.size(),simBlit,hScratch,sizeof(hScratch)));
                    U32 wA=0u, wB=0u;
                    assert(pool.readData(heapTexBuf,0u,&wA,4u,true) && wA==0xCC996633u);
                    assert(pool.readData(heapTexBuf,16384u,&wB,4u,true) && wB==0xCC996633u);
                }

                // Wave 65: (a) executeRender unpacking HW vertex buffer + index buffer directly from MTLHeap DriverStorage
                // and (b) executeCompute uploading + writing back a writable MTLHeap DriverStorage buffer at baseOffset=4096!
                {
                    const float hVerts[12]={ 1.0f,2.0f,3.0f,1.0f,  4.0f,5.0f,6.0f,1.0f,  7.0f,8.0f,9.0f,1.0f };
                    const unsigned short hIdx[3]={ 2u, 0u, 1u };
                    assert(pool.writeData(heapTexBuf,0x100u,hVerts,sizeof(hVerts),true));
                    assert(pool.writeData(heapTexBuf,0x200u,hIdx,sizeof(hIdx),true));
                    std::memset(rp53,0,sizeof(*rp53));
                    rp53->valid=true; rp53->drawCount=1u;
                    auto &d65=rp53->draws[0];
                    d65.targetID=rtId; d65.targetWidth=64; d65.targetHeight=32; d65.targetPitch=256;
                    d65.targetBpp=4; d65.targetGenFormat=GenFmtBGRA8Unorm;
                    d65.passStart=true; d65.doClear=true;
                    d65.topology=4u; d65.vertexCount=3u; d65.instanceCount=1u;
                    d65.isHwVertexFetch=true; d65.hwVbCount=1u;
                    d65.hwVbs[0]={heapTexBuf,0x100u,sizeof(hVerts),16u};
                    d65.hwVbID=heapTexBuf; d65.hwVbOffset=0x100u; d65.hwVbBytes=sizeof(hVerts); d65.hwVbStride=16u;
                    d65.hwElemCount=1u; d65.hwElems[0]={GenFmtRGBA32Float,0u,0u,false,0u,false,0u,0u};
                    d65.hwElemMask=4u;
                    d65.sbeAttrs=1u; d65.vsConstGrfs=0u; d65.psConstGrfs=0u; // vsConstGrfs=0 forces useA64=true!
                    d65.isIndexed=true; d65.ibID=heapTexBuf; d65.ibOffset=0x200u; d65.ibBytes=sizeof(hIdx); d65.ibFormat=1u;
                    d65.vsBytes=16u; d65.psBytes=16u; d65.vs[0]=0x65; d65.ps[0]=0x66;
                    auto &v65J=resetJob(tmpJobA), &p65J=resetJob(tmpJobB);
                    v65J.stage=IGGT_TRANS_STAGE_VS; v65J.gen11Bytes=16u; v65J.constGrfs=0u; v65J.sbeAttrs=1u;
                    v65J.vsBufBaseVa=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+0x100000u;
                    v65J.reserved[0]=1u; v65J.reserved[1]=1u; v65J.reserved[2]=4u;
                    v65J.gen11[0]=0x65;
                    p65J.stage=IGGT_TRANS_STAGE_PS; p65J.gen11Bytes=16u; p65J.constGrfs=0u; p65J.sbeAttrs=1u; p65J.curbeDwords=2u;
                    p65J.gen11[0]=0x66;
                    seedCache(v65J,0u); seedCache(p65J,0u);
                    *test.renderPlan=*rp53;
                    test.gt->lastRenderReq=captured;
                    assert(test.executeRender(pool));
                    test.gt->lastRenderReq=nullptr;
                    assert(captured->drawCount==1u && captured->draws[0].vertexCount==3u);
                    // Verify vertex 0 came from hIdx[0]=2 -> hVerts[8..11] = (7,8,9,1)!
                    auto f32u65=[](float f){ U32 b=0; std::memcpy(&b,&f,4); return b; };
                    assert(test.gt->lastRenderA64Verts[0]==f32u65(7.0f) &&
                           test.gt->lastRenderA64Verts[1]==f32u65(8.0f) &&
                           test.gt->lastRenderA64Verts[16]==f32u65(1.0f));

                    // (b) executeCompute with writable MTLHeap DriverStorage buffer @baseOffset=4096!
                    U32 initW=0x13572468u;
                    assert(pool.writeData(heapTexBuf,4096u,&initW,4u,true));
                    auto plan65=std::make_unique<ComputePlan>();
                    auto &cp65=*plan65;
                    cp65.valid=true; cp65.kernelBytes=16u; cp65.kernel[0]=0x67;
                    cp65.groupCountX=1u; cp65.groupCountY=1u; cp65.threadsPerGroup=1u; cp65.simdWidth=8u;
                    cp65.bindingCount=1u;
                    cp65.bindings[0]={heapTexBuf,0u,256u,true,false,4096u,true};
                    cp65.arenaUsed=256u;
                    auto &c65J=resetJob(tmpJobA);
                    c65J.stage=IGGT_TRANS_STAGE_COMPUTE; c65J.gen11Bytes=16u; c65J.gen11[0]=0x67;
                    c65J.threadsPerGroup=1u; c65J.groupCountY=1u;
                    seedCache(c65J,0u);
                    IgGtFullComputeRequest cReq65={};
                    test.gt->lastComputeReq=&cReq65;
                    *test.computePlan=cp65;
                    assert(test.executeCompute(pool));
                    test.gt->lastComputeReq=nullptr;
                    U32 postW=0u;
                    assert(pool.readData(heapTexBuf,4096u,&postW,4u,true) && postW==0xCAFEBABEu);

                    // Wave 66: executeRender with preBlit (fill vb0Id @0 with 0x778899AA) + clearOnly + postBlit (copy vb0Id -> vb1Id)!
                    std::memset(rp53,0,sizeof(*rp53));
                    rp53->valid=true; rp53->isNoOp=true;
                    rp53->hasPreBlit=true; rp53->preBlit.count=1u;
                    rp53->preBlit.ops[0].dst={vb0Id,0u}; rp53->preBlit.ops[0].length=64u;
                    rp53->preBlit.ops[0].rowBytes=64u; rp53->preBlit.ops[0].rows=1u;
                    rp53->preBlit.ops[0].dstPitch=64u; rp53->preBlit.ops[0].fill=0x778899AAu;
                    rp53->hasPostBlit=true; rp53->postBlit.count=1u;
                    rp53->postBlit.ops[0].src={vb0Id,0u}; rp53->postBlit.ops[0].dst={vb1Id,0u};
                    rp53->postBlit.ops[0].length=64u; rp53->postBlit.ops[0].rowBytes=64u;
                    rp53->postBlit.ops[0].rows=1u; rp53->postBlit.ops[0].srcPitch=64u; rp53->postBlit.ops[0].dstPitch=64u;
                    *test.renderPlan=*rp53;
                    assert(test.executeRender(pool));
                    U32 rPre=0u, rPost=0u;
                    assert(pool.readData(vb0Id,0u,&rPre,4u) && rPre==0x778899AAu);
                    assert(pool.readData(vb1Id,0u,&rPost,4u) && rPost==0x778899AAu);

                    // executeCompute with preBlit (fill vb0Id with 0x55667788) + isNoOp + postBlit (copy vb0Id -> vb1Id)!
                    auto plan66=std::make_unique<ComputePlan>();
                    auto &cp66=*plan66;
                    cp66.valid=true; cp66.isNoOp=true;
                    cp66.hasPreBlit=true; cp66.preBlit.count=1u;
                    cp66.preBlit.ops[0].dst={vb0Id,0u}; cp66.preBlit.ops[0].length=64u;
                    cp66.preBlit.ops[0].rowBytes=64u; cp66.preBlit.ops[0].rows=1u;
                    cp66.preBlit.ops[0].dstPitch=64u; cp66.preBlit.ops[0].fill=0x55667788u;
                    cp66.hasPostBlit=true; cp66.postBlit.count=1u;
                    cp66.postBlit.ops[0].src={vb0Id,0u}; cp66.postBlit.ops[0].dst={vb1Id,0u};
                    cp66.postBlit.ops[0].length=64u; cp66.postBlit.ops[0].rowBytes=64u;
                    cp66.postBlit.ops[0].rows=1u; cp66.postBlit.ops[0].srcPitch=64u; cp66.postBlit.ops[0].dstPitch=64u;
                    *test.computePlan=cp66;
                    assert(test.executeCompute(pool,true,true));
                    U32 cPost=0u;
                    assert(pool.readData(vb1Id,0u,&cPost,4u) && cPost==0x55667788u);

                    // Wave 67: executeRender forwarding standalone SAMPLER_STATE[1] override (psExtraTexCount==0)!
                    std::memset(rp53,0,sizeof(*rp53));
                    rp53->valid=true; rp53->drawCount=1u;
                    auto &d67=rp53->draws[0];
                    d67.targetID=rtId; d67.targetWidth=64; d67.targetHeight=32; d67.targetPitch=256;
                    d67.targetBpp=4; d67.targetGenFormat=GenFmtBGRA8Unorm;
                    d67.passStart=true; d67.doClear=true;
                    d67.topology=4u; d67.vertexCount=3u; d67.instanceCount=1u;
                    d67.sbeAttrs=1u; d67.vsConstGrfs=2u; d67.psConstGrfs=0u;
                    d67.psTexID=tex0Id; d67.psTexWidth=32; d67.psTexHeight=32; d67.psTexPitch=128;
                    d67.psTexBpp=4; d67.psTexGenFormat=GenFmtBGRA8Unorm; d67.psTexBti=1u;
                    d67.psExtraTexCount=0u;
                    d67.psExtraTex[0].samplerFilter=IGGT_FILTER_LINEAR;
                    d67.psExtraTex[0].samplerAddrMode=IGGT_ADDR_WRAP;
                    d67.psExtraTex[0].samplerFlags=IGGT_SAMPLER_FLAG_OVERRIDE | IGGT_SAMPLER_FLAG_NON_NORM;
                    d67.vsBytes=16u; d67.psBytes=16u; d67.vs[0]=0x53; d67.ps[0]=0x54;
                    *test.renderPlan=*rp53;
                    test.gt->lastRenderReq=captured;
                    assert(test.executeRender(pool));
                    test.gt->lastRenderReq=nullptr;
                    assert(captured->draws[0].extraTex[0].enabled==0u &&
                           captured->draws[0].extraTex[0].samplerFilter==IGGT_FILTER_LINEAR &&
                           captured->draws[0].extraTex[0].samplerAddrMode==IGGT_ADDR_WRAP &&
                           captured->draws[0].extraTex[0].samplerFlags==(IGGT_SAMPLER_FLAG_OVERRIDE | IGGT_SAMPLER_FLAG_NON_NORM));

                    // Wave 69: executeCompute forwarding 3D groupCountZ=3, SLM=4 (8KB), BarrierEnable=1 & tail masks!
                    auto plan69=std::make_unique<ComputePlan>();
                    auto &cp69=*plan69;
                    cp69.valid=true; cp69.kernelBytes=16u; cp69.kernel[0]=0x69;
                    cp69.groupCountX=2u; cp69.groupCountY=2u; cp69.groupCountZ=3u;
                    cp69.threadsPerGroup=4u; cp69.simdWidth=16u; cp69.simd16=true;
                    cp69.useRawIndirect=true; cp69.indirectBytes=64u; cp69.iddCurbeReadRegs=2u; cp69.iddCrossThreadRegs=2u;
                    cp69.slmSizeEnc=4u; cp69.barrierEnable=true;
                    cp69.rightExecMask=0x00FFu; cp69.bottomExecMask=0xFFFFu;
                    cp69.bindingCount=1u;
                    cp69.bindings[0]={vb0Id,0u,64u,true,false,0u,false};
                    cp69.arenaUsed=64u;
                    auto &c69J=resetJob(tmpJobA);
                    c69J.stage=IGGT_TRANS_STAGE_COMPUTE; c69J.gen11Bytes=16u; c69J.gen11[0]=0x69;
                    c69J.threadsPerGroup=4u; c69J.groupCountY=2u; c69J.simd16=1u; c69J.reserved[1]=1u;
                    seedCache(c69J,0u);
                    IgGtFullComputeRequest cReq69={};
                    test.gt->lastComputeReq=&cReq69;
                    *test.computePlan=cp69;
                    assert(test.executeCompute(pool));
                    test.gt->lastComputeReq=nullptr;
                    assert(cReq69.groupCountZ==3u && cReq69.slmSizeEnc==4u && cReq69.barrierEnable==1u &&
                           cReq69.rightExecMask==0x00FFu && cReq69.bottomExecMask==0xFFFFu);
                    test.gt->lastComputeReq=&cReq69;
                    test.computePlan->groupCountZ=288u;
                    assert(test.executeCompute(pool) && cReq69.groupCountZ==288u);
                    test.computePlan->groupCountZ=4097u;
                    assert(!test.executeCompute(pool) && cReq69.groupCountZ==288u);
                    test.gt->lastComputeReq=nullptr;

                    // Wave 70: executeRender unrolling indexed primitive-restart LINESTRIP (0xFFFF) -> LINELIST
                    // AND forwarding sbePointSpriteMask, sbeConstInterpMask, psHasUav & psComputedDepthMode!
                    const unsigned short lsIdx[6]={ 0u, 1u, 2u, 0xFFFFu, 1u, 2u }; // 2 segments + 1 segment = 3 segments = 6 verts!
                    assert(pool.writeData(heapTexBuf,0x300u,lsIdx,sizeof(lsIdx),true));
                    std::memset(rp53,0,sizeof(*rp53));
                    rp53->valid=true; rp53->drawCount=1u;
                    auto &d70=rp53->draws[0];
                    d70.targetID=rtId; d70.targetWidth=64; d70.targetHeight=32; d70.targetPitch=256;
                    d70.targetBpp=4; d70.targetGenFormat=GenFmtBGRA8Unorm;
                    d70.passStart=true; d70.doClear=true; d70.hasDepth=true;
                    d70.topology=3u; d70.vertexCount=6u; d70.instanceCount=2u; // 2 instances x 3 segments x 2 verts = 12 verts!
                    d70.isIndexed=true; d70.ibID=heapTexBuf; d70.ibOffset=0x300u; d70.ibBytes=sizeof(lsIdx); d70.ibFormat=1u;
                    d70.sbeAttrs=1u; d70.sbePointSpriteMask=2u; d70.sbeConstInterpMask=1u;
                    d70.psHasUav=true; d70.psComputedDepthMode=1u;
                    d70.vsConstGrfs=2u; d70.psConstGrfs=0u;
                    d70.vsBytes=16u; d70.psBytes=16u; d70.vs[0]=0x53; d70.ps[0]=0x59;
                    *test.renderPlan=*rp53;
                    test.gt->lastRenderReq=captured;
                    assert(test.executeRender(pool));
                    test.gt->lastRenderReq=nullptr;
                    assert(captured->draws[0].topology==2u && captured->draws[0].vertexCount==12u &&
                           captured->draws[0].sbePointSpriteMask==2u && captured->draws[0].sbeConstInterpMask==1u &&
                           (captured->draws[0].drawFlags & IGGT_FULL_DRAW_PS_HAS_UAV)!=0u &&
                           captured->draws[0].psComputedDepthMode==1u);

                    // Wave 73: executeRender forwarding vpRawMatrix -> IGGT_FULL_DRAW_RAW_VIEWPORT!
                    d70.customViewport=true; d70.vpRawMatrix=true;
                    d70.vpScaleXBits=0x42A00000u; d70.vpScaleYBits=0x42800000u;
                    d70.vpTransXBits=0x42700000u; d70.vpTransYBits=0x42580000u;
                    d70.vpMinDepthBits=0u; d70.vpMaxDepthBits=0x3F800000u;
                    *test.renderPlan=*rp53;
                    test.gt->lastRenderReq=captured;
                    assert(test.executeRender(pool));
                    test.gt->lastRenderReq=nullptr;
                    assert((captured->draws[0].drawFlags & IGGT_FULL_DRAW_RAW_VIEWPORT)!=0u &&
                           captured->draws[0].vpScaleXBits==0x42A00000u && captured->draws[0].vpScaleYBits==0x42800000u &&
                           captured->draws[0].vpTransXBits==0x42700000u && captured->draws[0].vpTransYBits==0x42580000u);

                    // Wave 74: 6-element PBR/skinned HW vertex fetch (128B/vert A64 records + SGVS at elem 5)!
                    const float pbrVert[16]={
                        1.0f,2.0f,3.0f,0.0f,   // e0 @0 (vec3)
                        0.0f,1.0f,0.0f,0.0f,   // e1 @16 (vec3)
                        0.5f,0.25f,0.0f,0.0f,  // e2 @32 (vec2)
                        9.0f,8.0f,7.0f,1.0f    // e3 @48 (vec4), e4 @48 (vec4)
                    };
                    assert(pool.writeData(heapTexBuf,0x400u,pbrVert,sizeof(pbrVert),true));
                    assert(pool.writeData(heapTexBuf,0x440u,pbrVert,sizeof(pbrVert),true));
                    assert(pool.writeData(heapTexBuf,0x480u,pbrVert,sizeof(pbrVert),true));
                    std::memset(rp53,0,sizeof(*rp53));
                    rp53->valid=true; rp53->drawCount=1u;
                    auto &d74=rp53->draws[0];
                    d74.targetID=rtId; d74.targetWidth=64; d74.targetHeight=32; d74.targetPitch=256;
                    d74.targetBpp=4; d74.targetGenFormat=GenFmtBGRA8Unorm;
                    d74.passStart=true; d74.doClear=true;
                    d74.topology=4u; d74.vertexCount=3u; d74.instanceCount=1u;
                    d74.isHwVertexFetch=true; d74.hwVbCount=1u;
                    d74.hwVbs[0]={heapTexBuf,0x400u,192u,64u};
                    d74.hwVbID=heapTexBuf; d74.hwVbOffset=0x400u; d74.hwVbBytes=192u; d74.hwVbStride=64u;
                    d74.hwElemCount=6u; d74.hwElemMask=0x244233u;
                    d74.hwElems[0]={0x040u,0u,0u,false,0u,false,0u,0u};
                    d74.hwElems[1]={0x040u,16u,0u,false,0u,false,0u,0u};
                    d74.hwElems[2]={0x085u,32u,0u,false,0u,false,0u,0u};
                    d74.hwElems[3]={GenFmtRGBA32Float,48u,0u,false,0u,false,0u,0u};
                    d74.hwElems[4]={GenFmtRGBA32Float,48u,0u,false,0u,false,0u,0u};
                    d74.hwElems[5]={GenFmtRGBA32Uint,0u,0u,false,0u,true,0u,2u}; // synthetic SGVS elem 5!
                    d74.sgvsVertEn=true; d74.sgvsVertElem=5u; d74.sgvsVertComp=0u;
                    d74.sgvsInstEn=true; d74.sgvsInstElem=5u; d74.sgvsInstComp=1u;
                    d74.sbeAttrs=1u; d74.vsConstGrfs=2u; d74.psConstGrfs=0u;
                    d74.vsBytes=16u; d74.psBytes=16u; d74.vs[0]=0x74; d74.ps[0]=0x59;
                    auto &v74J=resetJob(tmpJobA);
                    v74J.stage=IGGT_TRANS_STAGE_VS; v74J.gen11Bytes=16u; v74J.constGrfs=2u; v74J.sbeAttrs=1u;
                    v74J.vsBufBaseVa=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+0x100000u;
                    v74J.reserved[0]=1u; v74J.reserved[1]=6u; v74J.reserved[2]=0x244233u;
                    v74J.gen11[0]=0x74;
                    seedCache(v74J,0u);
                    *test.renderPlan=*rp53;
                    test.gt->lastRenderReq=captured;
                    assert(test.executeRender(pool));
                    test.gt->lastRenderReq=nullptr;
                    // 128B/vert = 32 dwords/vert! Verify vert 1: e4 @ 32+16 = 9.0f, SGVS elem 5 @ 32+20 = vid(1), iid(0)!
                    assert(test.gt->lastRenderA64Verts[32u+16u]==f32u65(9.0f) &&
                           test.gt->lastRenderA64Verts[32u+20u]==1u &&
                           test.gt->lastRenderA64Verts[32u+21u]==0u &&
                           test.gt->lastRenderA64Verts[64u+20u]==2u);
                }
                delete rp53;
                for (U32 rid : {f32RtId,f32TyId,bigTexId,heapTexBuf}) { U64 id64=rid; assert(!method(shared,1,nullptr,0,nullptr,0,&id64)); }
            }
            delete mrp;
            for (U32 rid : {vb0Id,vb1Id,ibId,hdCompTexId}) { U64 id64=rid; assert(!method(shared,1,nullptr,0,nullptr,0,&id64)); }
        }
        delete captured;
        delete rp;
        for (U32 rid : {rtId,tex0Id,tex1Id,a64Id,drvId}) { U64 id64=rid; assert(!method(shared,1,nullptr,0,nullptr,0,&id64)); }
    }

    // Translator client (0x4947): administrator privilege check, 64 KiB mailbox map, exclusivity & cleanup!
    isAdmin=false;
    openClient(test,IGGT_TRANSLATOR_CLIENT_TYPE,false);
    isAdmin=true;
    auto *trans=openClient(test,IGGT_TRANSLATOR_CLIENT_TYPE);
    assert(test.properties["NativeTranslatorConnected"]==1);
    openClient(test,IGGT_TRANSLATOR_CLIENT_TYPE,false); // only 1 translator client allowed
    IgGtTranslatorMapReply mapRep={};
    assert(!method(trans,IGGT_TRANS_SEL_MAP_MAILBOX,nullptr,0,&mapRep,sizeof(mapRep)) &&
           mapRep.userAddress && mapRep.bytes==IGGT_TRANS_MAILBOX_BYTES);
    {
        U32 bytes=IGGT_TRANS_MAX_SHADER_BYTES+8u;
        assert(test.translatorComputeBytes==IGGT_TRANS_LEGACY_COMPUTE_BYTES);
        assert(method(trans,IGGT_TRANS_SEL_COMPUTE_LIMIT,&bytes,sizeof(bytes),nullptr,0)==kIOReturnBadArgument);
        bytes=ComputePlan::MaxKernelBytes;
        assert(method(trans,IGGT_TRANS_SEL_COMPUTE_LIMIT,&bytes,3u,nullptr,0)==kIOReturnBadArgument);
        auto large=std::make_unique<IgGtTranslateJob>();
        large->stage=IGGT_TRANS_STAGE_COMPUTE; large->gen11Bytes=16392u;
        unsigned char dst[64]={}; U32 written=0u;
        const U32 prev=test.nextJobId;
        assert(!test.translateShader(*large,dst,sizeof(dst),written) && test.nextJobId==prev);
        assert(!test.jobInFlight && !test.jobPending);
        assert(!method(trans,IGGT_TRANS_SEL_COMPUTE_LIMIT,&bytes,sizeof(bytes),nullptr,0));
        assert(test.translatorComputeBytes==bytes);
    }
    {
        unsigned char guarded[64];
        std::memset(guarded,0x59,sizeof(guarded));
        IgGtTranslatorCompleteReq req={701u,0u};
        auto &reply=test.mailbox->reply;
        reply.jobId=req.jobId; reply.status=0u; reply.gen12Bytes=48u;
        std::memset(reply.gen12,0xa7,48u);
        test.activeJobId=req.jobId; test.jobInFlight=true; test.jobDone=false;
        test.jobOutBuf=guarded+8; test.jobOutCapacity=47u;
        assert(!method(trans,IGGT_TRANS_SEL_COMPLETE_JOB,&req,sizeof(req),nullptr,0));
        assert(test.jobDone && test.jobStatus && !test.jobOutBytes);
        for (auto byte:guarded) assert(byte==0x59);
        test.jobInFlight=true; test.jobDone=false; test.jobOutCapacity=48u;
        assert(!method(trans,IGGT_TRANS_SEL_COMPLETE_JOB,&req,sizeof(req),nullptr,0));
        assert(test.jobDone && !test.jobStatus && test.jobOutBytes==48u);
        for (U32 i=0;i<sizeof(guarded);++i) assert(guarded[i]==(i<8u || i>=56u ? 0x59 : 0xa7));
        test.jobOutBuf=nullptr; test.jobOutCapacity=0u;
    }
    closeClient(trans);
    assert(test.properties["NativeTranslatorConnected"]==0);
    assert(test.translatorComputeBytes==IGGT_TRANS_LEGACY_COMPUTE_BYTES);

    // Restore original entries/words before delete-resource checks.
    entries[0]=2; entries[4]=3; entries[7]=228;
    std::memcpy(reinterpret_cast<void *>(list.address),entries,sizeof(entries));
    // Wave 112: Sentinel VA binary patching in ShaderCache — two PS jobs differing only in dynamic psBuf0Va
    // share one cache entry (0 extra misses!) and patch uncompressed Gen12 mov imm32 while skipping compacted 8B ops.
    {
        auto *pJobA=new IgGtTranslateJob{};
        pJobA->stage=IGGT_TRANS_STAGE_PS; pJobA->gen11Bytes=16u; pJobA->curbeDwords=8u;
        pJobA->curbe[0]=0x03501200u; pJobA->curbe[1]=0x03502400u; pJobA->curbe[4]=0x10u; pJobA->curbe[5]=0x11u;
        pJobA->gen11[0]=0xAAu; pJobA->gen11[1]=0xBBu;
        auto *pJobB=new IgGtTranslateJob{*pJobA};
        pJobB->curbe[0]=0x03509900u; pJobB->curbe[1]=0x0350AA00u;
        U64 hLoA=0, hHiA=0, hLoB=0, hHiB=0;
        hashTranslateJob(*pJobA,hLoA,hHiA);
        hashTranslateJob(*pJobB,hLoB,hHiB);
        assert(hLoA==hLoB && hHiA==hHiB); // VA-normalized hash matches!
        // Seed ShaderCache with 40B Gen12 binary: 8B compacted + 16B mov sentinel0 + 16B mov sentinel1
        unsigned char g12[48]={};
        auto put32=[&](U32 off, U32 val) { std::memcpy(g12+off,&val,4u); };
        put32(0u,(1u<<29)|0x61u); put32(4u,0x12345678u); // compacted 8B (must be skipped!)
        put32(8u,0x80000061u); put32(20u,IGGT_PATCH_PS_BASE+0u);
        put32(24u,0x80000061u); put32(36u,IGGT_PATCH_PS_BASE+1u);
        U32 slotIdx=test.shaderCache->nextVictim++ % ShaderCache::Slots;
        if (test.shaderCache->poolCursor+48u>ShaderCache::PoolBytes) test.shaderCache->poolCursor=0u;
        auto &se=test.shaderCache->entries[slotIdx];
        se.valid=true; se.isLarge=false; se.hashLo=hLoA; se.hashHi=hHiA; se.lastUsed=++test.shaderCache->lruClock;
        se.stage=IGGT_TRANS_STAGE_PS; se.gen11Bytes=16u; se.gen12Bytes=48u; se.replyFlags=0u;
        se.poolOff=test.shaderCache->poolCursor;
        std::memcpy(test.shaderCache->pool+se.poolOff,g12,48u);
        test.shaderCache->poolCursor+=48u;
        {
            const U32 bStart=U32((hLoA ^ (hHiA >> 17)) & (ShaderCache::HashBuckets - 1u));
            for (U32 p=0u; p<ShaderCache::HashBuckets; ++p) {
                const U32 idx=(bStart + p) & (ShaderCache::HashBuckets - 1u);
                if (test.shaderCache->hashBuckets[idx] < 0) {
                    test.shaderCache->hashBuckets[idx]=static_cast<short>(slotIdx);
                    break;
                }
            }
        }
        unsigned char outA[48]={}, outB[48]={};
        U32 outLenA=0, outLenB=0;
        const U32 missesBefore=test.cacheMisses;
        assert(!test.translateShader(*pJobA,outA,47u,outLenA) && !outLenA);
        for (auto byte:outA) assert(byte==0u);
        assert(test.translateShader(*pJobA,outA,sizeof(outA),outLenA) && outLenA==48u);
        assert(test.translateShader(*pJobB,outB,sizeof(outB),outLenB) && outLenB==48u);
        assert(test.cacheMisses==missesBefore); // BOTH hit ShaderCache!
        assert(readWord(outA+20u)==0x03501200u && readWord(outA+36u)==0x03502400u);
        assert(readWord(outB+20u)==0x03509900u && readWord(outB+36u)==0x0350AA00u);
        delete pJobA; delete pJobB;
    }
    U64 id=1;
    assert(!method(shared,1,nullptr,0,nullptr,0,&id) && method(shared,1,nullptr,0,nullptr,0,&id));
    assert(submit()==kIOReturnUnsupported);
    id=cmd.id;
    assert(!method(shared,8,nullptr,0,nullptr,0,&id));
    closeClient(shared);
    assert(method(q,1,&request,sizeof(request),nullptr,0)==kIOReturnNotReady && mappings==1);
    closeClient(q);
    closeClient(device);
    assert(!test.properties["NativeOpenClients"] && !test.properties["NativeStoragePools"]);
    assert(!mappings && !references && !readOnlyMaps && !slotMask && releases==3);
    assert(uniqueMaps>0 && uniqueUnmaps==0 && !test.poolBytes);
}
#ifdef __clang__
#pragma clang diagnostic pop
#endif

int main(int argc,char **argv) {
#ifdef __APPLE__
    live=argc==2 && !std::strcmp(argv[1],"--gpu");
#else
    (void)argv;
#endif
    if (argc!=1 && !live) return 64;
    auto *gt=new IntelGtBringup;
    auto *test=new IntelGtNativeTest;
    enable=false;
    assert(!test->start(gt));
    enable=true;
    gt->properties["GTBringupMcrDssMask"]=2;
    assert(!test->start(gt));
    gt->properties["GTBringupMcrDssMask"]=1;
    assert(test->start(gt));
    testService(*test);
    test->stop(gt);
    openClient(*test,Device,false);
    test->release(); gt->release();
    assert(objects==2 && !references && !mappings);
    std::printf("PASS native service host test (%s), 131072 bytes, ordered callbacks, task ownership and cleanup\n",
                live ? "Stage 4 GPU" : "simulated compute");
}
