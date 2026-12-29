#!/usr/bin/env python3
"""Drive the actual link callbacks against a small simulated registry, without loading a kext."""
from pathlib import Path
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parent
FIXTURE = r'''
#include <cassert>
#include <cstring>
#include <cstdint>
#include <cstdio>
#include <map>
#include <string>
#define OSDeclareDefaultStructors(x)
#define OSDefineMetaClassAndStructors(x,y)
#define OSDynamicCast(t,p) dynamic_cast<t *>(p)
#define OSSafeReleaseNULL(p) do { if(p) (p)->release(); (p)=nullptr; } while (0)
using IOReturn = int;
enum { kIOReturnSuccess, kIOReturnError, kIOReturnExclusiveAccess };
struct OSObject {
    int refs = 1;
    virtual ~OSObject() = default;
    void retain() { ++refs; }
    void release() { assert(refs > 0); if (!--refs) delete this; }
};
OSObject truth;
OSObject *kOSBooleanTrue = &truth;
struct OSString : OSObject {
    std::string value;
    static OSString *withCString(const char *s) { auto *o = new OSString; o->value = s; return o; }
};
struct OSNumber : OSObject {
    uint64_t value;
    static OSNumber *withNumber(uint64_t n, int bits) {
        assert(bits==32); auto *o = new OSNumber; o->value = n; return o;
    }
    uint64_t unsigned64BitValue() { return value; }
};
struct IOLock { bool held = false; };
IOLock *IOLockAlloc() { return new IOLock; }
void IOLockFree(IOLock *l) { assert(!l->held); delete l; }
void IOLockLock(IOLock *l) { assert(!l->held); l->held = true; }
void IOLockUnlock(IOLock *l) { assert(l->held); l->held = false; }
using OSDictionary = OSObject;
struct IONotifier;
struct IOService;
using Handler = bool(*)(void *,void *,IOService *,IONotifier *);
const char *kIOAccelTypesKey = "IOAccelTypes", *kIOAccelIndexKey = "IOAccelIndex";
enum { gIOPublishNotification, gIOTerminatedNotification, connectPublished };
IONotifier *callbacks[3] = {};
struct IONotifier {
    int kind;
    Handler handler;
    void *target;
    void send(IOService *s) { assert(handler(target,nullptr,s,this)); }
    void remove() { callbacks[kind]=nullptr; delete this; }
};
void *gIOServicePlane = &truth;
IOService *resolved = nullptr, *existing = nullptr, *existingConnect = nullptr;
bool failPublish = false, failConnect = false;
struct Match : OSObject { bool child; };
struct IOService : OSObject {
    std::string kind, name, failKey;
    IOService *parent;
    bool inactive = false;
    std::map<std::string, OSObject *> props;
    IOService(const char *k="", IOService *p=nullptr, const char *n="") : kind(k), name(n), parent(p) {}
    ~IOService() override { for (auto &pair : props) pair.second->release(); }
    virtual bool start(IOService *p) { parent=p; return true; }
    virtual void stop(IOService *) {}
    void registerService() {}
    bool metaCast(const char *k) { return kind==k; }
    bool isInactive() { return inactive; }
    IOService *getProvider() { return parent; }
    const char *getName() { return name.c_str(); }
    bool getPath(char *b, int *n, void *plane) {
        assert(plane==gIOServicePlane && *n>30); memcpy(b,"IOService:/IGPU/GT/bridge",26); return true;
    }
    static IOService *fromPath(const char *p, void *plane) {
        if (plane || strcmp(p,"IOService:/IGPU/GT/bridge") || !resolved) return nullptr;
        resolved->retain(); return resolved;
    }
    OSObject *getProperty(const char *k) { return props.count(k) ? props.at(k) : nullptr; }
    OSObject *copyProperty(const char *k) { auto *v=getProperty(k); if (v) v->retain(); return v; }
    void removeProperty(const char *k) { if (auto *v=getProperty(k)) { v->release(); props.erase(k); } }
    bool setProperty(const char *k, OSObject *v) {
        if (failKey==k) return false;
        v->retain(); removeProperty(k); props[k]=v; return true;
    }
    void setProperty(const char *k,const char *s) { auto *v=OSString::withCString(s); setProperty(k,v); v->release(); }
    void number(const char *k, int n) { auto *v=OSNumber::withNumber(n,32); setProperty(k,v); v->release(); }
    IOReturn runPropertyAction(IOReturn (*f)(OSObject *,void *,void *,void *,void *),OSObject *t,void *a) {
        return f(t,a,nullptr,nullptr,nullptr);
    }
    static OSDictionary *serviceMatching(const char *s) {
        auto *m = new Match;
        m->child = !strcmp(s,"IODisplayConnect");
        assert(m->child || !strcmp(s,"IOFramebuffer"));
        return m;
    }
    static IONotifier *addMatchingNotification(int kind,OSDictionary *dict,Handler fn,void *t) {
        if (static_cast<Match *>(dict)->child) {
            assert(kind == gIOPublishNotification && callbacks[gIOTerminatedNotification]);
            if (failConnect) return nullptr;
            kind = connectPublished;
        }
        if (kind==gIOPublishNotification && failPublish) return nullptr;
        assert(!callbacks[kind]); auto *n=callbacks[kind]=new IONotifier{kind,fn,t};
        if (existing && kind==gIOPublishNotification) n->send(existing);
        if (existingConnect && kind==connectPublished) n->send(existingConnect);
        return n;
    }
};
using IORegistryEntry=IOService;
#include "IntelGtDisplayLink.cpp"

int main() {
    IOService pci("IOPCIDevice"), other("IOPCIDevice"), gt("IntelGtBringup",&pci);
    IOService bridge("IntelGtAcceleratorBridge",&gt), fb("IONDRVFramebuffer",&pci,".Display_boot");
    IOService foreign("IONDRVFramebuffer",&other,".Display_boot"), second("IONDRVFramebuffer",&pci,"external");
    bridge.number("IntelGtBridgeABI",1);
    gt.number("GTBringupStage",1); gt.number("GTBringupMcrDeviceId",0x9a68); gt.number("GTBringupMcrVendorId",0x8086);
    for (auto key : {"GTRcsFullMetalMultiClient","GTRcsFullMetalSupported","GTExperimentalRuntimePersistent"})
        gt.setProperty(key,&truth);
    resolved=&bridge;
    { IntelGtDisplayLink link; assert(!link.start(&bridge)); }
    gt.number("GTBringupStage",4);
    gt.setProperty("GTBringupError","failed");
    { IntelGtDisplayLink link; assert(!link.start(&bridge)); }
    gt.removeProperty("GTBringupError");
    resolved=&foreign;
    { IntelGtDisplayLink link; assert(!link.start(&bridge)); }
    resolved=&bridge;
    failPublish=true;
    { IntelGtDisplayLink link; assert(!link.start(&bridge)); assert(!callbacks[1]); }
    failPublish=false;
    assert(pci.refs==1 && bridge.refs==1 && foreign.refs==1);
    IntelGtDisplayLink link;
    assert(link.start(&bridge));
    auto publish=[](auto &f){ callbacks[gIOPublishNotification]->send(&f); };
    publish(foreign); publish(second);
    assert(foreign.props.empty() && second.props.empty());
    for (auto key : {kIOAccelIndexKey,kIOAccelTypesKey,"IOAccelRevision"}) {
        fb.failKey=key; publish(fb); assert(fb.props.empty() && fb.refs==1);
        fb.failKey=""; fb.setProperty(key,"existing"); auto *old=fb.getProperty(key);
        publish(fb); assert(fb.props.size()==1 && fb.getProperty(key)==old);
        fb.removeProperty(key);
    }
    publish(fb); publish(fb);
    assert(fb.refs==2 && fb.props.size()==3);
    assert(dynamic_cast<OSNumber *>(fb.getProperty(kIOAccelIndexKey))->value==0);
    assert(dynamic_cast<OSString *>(fb.getProperty(kIOAccelTypesKey))->value=="IOService:/IGPU/GT/bridge");
    assert(dynamic_cast<OSNumber *>(fb.getProperty("IOAccelRevision"))->value==2);
    callbacks[gIOTerminatedNotification]->send(&fb);
    assert(fb.props.empty() && fb.refs==1);
    link.stop(&bridge);
    existing=&fb;
    IntelGtDisplayLink early;
    assert(early.start(&bridge) && fb.props.size()==3);
    fb.setProperty(kIOAccelTypesKey,"other-owner");
    early.stop(&bridge);
    assert(fb.props.size()==1 && dynamic_cast<OSString *>(fb.getProperty(kIOAccelTypesKey))->value=="other-owner");
    assert(!callbacks[0] && !callbacks[1] && !callbacks[2] && pci.refs==1 && fb.refs==1 && bridge.refs==1);
    fb.removeProperty(kIOAccelTypesKey);
    // An early framebuffer with an unrecognized name waits for rename + IODisplayConnect.
    fb.name="PendingFramebuffer";
    IOService child("IODisplayConnect",&fb), otherChild("IODisplayConnect",&foreign);
    IOService orphan("IODisplayConnect"), wrongParent("IODisplayConnect",&gt);
    IntelGtDisplayLink renamed;
    assert(renamed.start(&bridge) && fb.props.empty());
    auto connect=[](IOService &c){ callbacks[connectPublished]->send(&c); };
    connect(child);
    assert(fb.props.empty());
    fb.name=".Display_boot";
    connect(otherChild); connect(orphan); connect(wrongParent);
    child.inactive=true; connect(child); child.inactive=false;
    fb.inactive=true; connect(child); fb.inactive=false;
    assert(fb.props.empty() && foreign.props.empty() && fb.refs==1);
    connect(child); connect(child); publish(fb);
    assert(fb.refs==2 && fb.props.size()==3);
    assert(dynamic_cast<OSString *>(fb.getProperty(kIOAccelTypesKey))->value=="IOService:/IGPU/GT/bridge");
    assert(dynamic_cast<OSNumber *>(fb.getProperty("IOAccelRevision"))->value==2);
    callbacks[gIOTerminatedNotification]->send(&fb);
    assert(fb.refs==1 && fb.props.empty());
    renamed.stop(&bridge);
    // Tahoe early-boot IONDRVFramebuffer (before .Display_boot rename) also links immediately.
    fb.name="IONDRVFramebuffer";
    IntelGtDisplayLink earlyNdrv;
    assert(earlyNdrv.start(&bridge) && fb.refs==2 && fb.props.size()==3);
    earlyNdrv.stop(&bridge);
    assert(fb.refs==1 && fb.props.empty());
    fb.name=".Display_boot";
    existing=nullptr;
    IOService panel("IntelGtPanel",&pci), unrelated("OtherFramebuffer",&pci,".Display_boot");
    IntelGtDisplayLink native;
    assert(native.start(&bridge));
    publish(unrelated); publish(panel);
    assert(unrelated.props.empty() && panel.props.empty());
    panel.number("IGGTPanelABI",1); panel.number("IGPresentPixelClockKHz",353800);
    panel.number("IGPresentRefresh16_16",60<<16);
    publish(panel);
    assert(!panel.getProperty(kIOAccelTypesKey));
    panel.number("IGPresentRefresh16_16",9446967);
    panel.parent=&other; publish(panel); assert(panel.refs==1);
    panel.parent=&pci; publish(panel); publish(fb);
    assert(panel.refs==2 && panel.getProperty(kIOAccelTypesKey) &&
           dynamic_cast<OSNumber *>(panel.getProperty("IOAccelRevision"))->value==2 && fb.refs==1);
    callbacks[gIOTerminatedNotification]->send(&panel);
    assert(panel.refs==1 && !panel.getProperty(kIOAccelTypesKey) && !panel.getProperty("IOAccelRevision"));
    publish(fb); assert(fb.refs==2 && fb.props.size()==3);
    // Late IntelGtPanel arrival upgrades cleanly from fallback IONDRVFramebuffer!
    // First, a failed panel publication must leave fallback IONDRVFramebuffer safely linked.
    panel.failKey="IOAccelRevision";
    publish(panel);
    assert(fb.refs==2 && fb.props.size()==3 && panel.refs==1 && !panel.getProperty(kIOAccelTypesKey));
    panel.failKey="";
    // Now a healthy validated IntelGtPanel atomically takes over and unlinks IONDRVFramebuffer.
    publish(panel);
    assert(panel.refs==2 && panel.getProperty(kIOAccelTypesKey) &&
           dynamic_cast<OSNumber *>(panel.getProperty("IOAccelRevision"))->value==2 &&
           fb.refs==1 && fb.props.empty());
    native.stop(&bridge);
    assert(panel.refs==1 && !panel.getProperty(kIOAccelTypesKey));
    existing=&fb;
    // A child can exist before the bridge loads. Both immediate callbacks
    // must leave just one owned reference. Partial setup must undo the pair.
    existingConnect=&child;
    IntelGtDisplayLink already;
    assert(already.start(&bridge) && fb.refs==2 && fb.props.size()==3);
    already.stop(&bridge);
    failConnect=true;
    IntelGtDisplayLink failed;
    assert(!failed.start(&bridge) && fb.refs==1 && fb.props.empty());
    assert(!callbacks[0] && !callbacks[1] && !callbacks[2] && pci.refs==1 && bridge.refs==1);
    failConnect=false;
    existing=nullptr;
    existingConnect=nullptr;

    // Native Apple MTLIGAccelDevice stack: IOPCIDevice -> IntelGtBringup -> IntelGtNativeTest -> IntelGtNativeAccelerator
    IOService nativeSvc("IntelGtNativeTest",&gt), nativeAccel("IntelGtNativeAccelerator",&nativeSvc);
    IOService vendorMarker("IntelGtVendorFramebuffer",&nativeAccel);
    resolved=&nativeAccel;
    // Refuse missing ABI properties
    { IntelGtDisplayLink bad; assert(!bad.start(&nativeAccel)); }
    nativeAccel.number("IntelGtNativeBridgeABI",1);
    { IntelGtDisplayLink bad; assert(!bad.start(&nativeAccel)); }
    nativeSvc.number("IntelGtNativeTestABI",2);
    { IntelGtDisplayLink bad; assert(!bad.start(&nativeAccel)); }
    nativeSvc.number("IntelGtNativeTestABI",1);
    IntelGtDisplayLink nativeLink;
    assert(nativeLink.start(&nativeAccel));
    publish(vendorMarker);
    assert(vendorMarker.props.empty() && vendorMarker.refs==1);
    publish(fb);
    assert(fb.refs==2 && fb.props.size()==3);
    assert(dynamic_cast<OSNumber *>(fb.getProperty(kIOAccelIndexKey))->value==0);
    assert(dynamic_cast<OSString *>(fb.getProperty(kIOAccelTypesKey))->value=="IOService:/IGPU/GT/bridge");
    assert(dynamic_cast<OSNumber *>(fb.getProperty("IOAccelRevision"))->value==2);
    nativeLink.stop(&nativeAccel);
    assert(fb.refs==1 && fb.props.empty() && pci.refs==1 && nativeAccel.refs==1 && nativeSvc.refs==1);
    puts("PASS IntelGtPanel + IntelGtNativeAccelerator timing, IOAccelRevision=2, panel upgrade, boot fallback, late name, conflicts, partial setup and detach");
}
'''

if __name__ == '__main__':
    import shutil, sys
    with tempfile.TemporaryDirectory() as directory:
        work = Path(directory)
        for header in ('IOKit/IOService.h', 'IOKit/IOLocks.h', 'IOKit/graphics/IOGraphicsInterfaceTypes.h',
                       'libkern/c++/OSNumber.h', 'libkern/c++/OSString.h'):
            (work / header).parent.mkdir(parents=True, exist_ok=True)
            (work / header).touch()
        cxx = shutil.which('clang++') or shutil.which('g++')
        if not cxx:
            raise SystemExit('Neither clang++ nor g++ found on PATH')
        exe = work / ('test-link.exe' if sys.platform == 'win32' else 'test-link')
        flags = [cxx, '-std=c++17', '-Wall', '-Wextra', '-Werror']
        if Path(cxx).stem.lower().startswith('clang') and sys.platform != 'win32':
            flags += ['-fsanitize=address,undefined']
        flags += ['-I', str(work), '-I', str(ROOT), '-x', 'c++', '-', '-o', str(exe)]
        subprocess.run(flags, input=FIXTURE, text=True, check=True, cwd=work)
        subprocess.run([exe], check=True)
