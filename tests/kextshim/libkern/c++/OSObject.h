//
//  OSObject.h -- minimal stand-in for libkern's OSObject / OSMetaClass.
//
//  NOT APPLE'S HEADER. See ../../IOKit/IOTypes.h for the full caveat.
//
//  The real OSDeclareDefaultStructors expands to a metaclass declaration plus
//  a gMetaClass reference. The important structural properties for a syntax
//  parse are: it declares a constructor/destructor pair, it is legal inside a
//  class body, and it requires a matching OSDefineMetaClassAndStructors in
//  exactly one translation unit. The stubs preserve all three -- so forgetting
//  the OSDefine, or naming a different class in it, is still an error here.
//

#ifndef NVSHIM_LIBKERN_OSOBJECT_H
#define NVSHIM_LIBKERN_OSOBJECT_H

#include <IOKit/IOTypes.h>

class OSMetaClassBase;
class OSMetaClass;

class OSObject {
public:
    virtual ~OSObject() {}
    virtual void retain() const {}
    virtual void release() const {}
    virtual bool init() { return true; }
    virtual void free() {}
    // getMetaClassName() removed: Apple declares no such member, and no file
    // in the tree calls it. Apple's class-name path, in
    // step7-results/apple-headers/libkern/c++/OSMetaClass.h, is
    // getMetaClass() (line 660) followed by OSMetaClass::getClassName()
    // (line 1670). NARROWER: neither is declared here until a phase0-kext
    // source needs them.

    // Added for t-fccff1. IntelGtBringup.cpp, IntelGtSurfaceStageService.cpp
    // and IntelSinkCandidateService.cpp ask a registry entry whether it is an
    // accelerator by class-name string: entry->metaCast("IOAccelerator").
    // Apple declares four overloads on OSMetaClassBase, in
    // step7-results/apple-headers/libkern/c++/OSMetaClass.h:
    //   704: OSMetaClassBase * metaCast(const OSMetaClass * toMeta) const;
    //   724: OSMetaClassBase * metaCast(const OSSymbol * toMeta) const;
    //   743: OSMetaClassBase * metaCast(const OSString * toMeta) const;
    //   762: OSMetaClassBase * metaCast(const char * toMeta) const;
    // NARROWER: only the const char * overload, the one those call sites use.
    // FLATTER: declared on OSObject, because this shim's OSObject does not
    // derive from OSMetaClassBase. The return type is Apple's, so a caller that
    // uses the result as an OSObject * without a cast still fails here, as it
    // would on macOS.
    OSMetaClassBase *metaCast(const char *toMeta) const;
};

class OSString : public OSObject {
public:
    static OSString *withCString(const char *) { return nullptr; }
    const char *getCStringNoCopy() const { return nullptr; }
};

class OSNumber : public OSObject {
public:
    static OSNumber *withNumber(unsigned long long, unsigned int) { return nullptr; }
    unsigned long long unsigned64BitValue() const { return 0; }
};

class OSBoolean : public OSObject {
public:
    bool isTrue() const { return false; }
};

class OSDictionary : public OSObject {
public:
    static OSDictionary *withCapacity(unsigned int) { return nullptr; }
    bool setObject(const char *, OSObject *) { return true; }
    OSObject *getObject(const char *) const { return nullptr; }
};

//
// Added for Phase 5. NV3050Probe::copyGspFirmwareBlob() pulls the GSP blob out
// of the IORegistry as an OSData rather than reading a file from the kernel,
// so only the three members that call site uses are declared: the length, the
// read-only bytes, and the retaining accessor's return type.
//
// getBytesNoCopy() is const-returning on purpose. The blob is NVIDIA-signed
// firmware that this driver copies into its own staging buffer and must never
// edit in place; a stub handing back a writable pointer would let that mistake
// compile.
//
class OSData : public OSObject {
public:
    static OSData *withBytes(const void *bytes, unsigned int numBytes);
    unsigned int getLength() const;
    const void  *getBytesNoCopy() const;
};

extern OSBoolean *const kOSBooleanTrue;
extern OSBoolean *const kOSBooleanFalse;

// The real macro also emits gMetaClass plussed-out structors. Declaring the
// ctor/dtor is what makes a missing OSDefineMetaClassAndStructors a hard error,
// which is the property worth keeping.
#define OSDeclareDefaultStructors(className)                     \
    public:                                                      \
        className();                                             \
        virtual ~className();                                    \
    private:                                                     \
        static const OSMetaClass * const metaClass;

#define OSDeclareAbstractStructors(className) OSDeclareDefaultStructors(className)

#define OSDefineMetaClassAndStructors(className, superClass)     \
    const OSMetaClass * const className::metaClass = nullptr;    \
    className::className() {}                                    \
    className::~className() {}

// Real OSDynamicCast is a metaclass-checked downcast -- it does NOT use C++
// RTTI, because kexts are built with -fno-rtti. So the shim must not use
// dynamic_cast either: doing so produced "use of dynamic_cast requires -frtti"
// against code that is perfectly valid on macOS.
//
// static_cast is the right stand-in. It compiles under -fno-rtti, and it is
// still a hard error when the target type is unrelated to the source -- which
// is the mistake worth catching. What it cannot do is fail at runtime for a
// wrong-but-related type; that check only exists on real hardware.
template <class T, class S>
static inline T *NVShimMetaCast(S *inst)
{
    return static_cast<T *>(inst);
}

#define OSDynamicCast(type, inst)  NVShimMetaCast<type>(inst)
#define OSRequiredCast(type, inst) NVShimMetaCast<type>(inst)

#define OSSafeReleaseNULL(ptr)                                   \
    do { if (ptr) { (ptr)->release(); (ptr) = nullptr; } } while (0)

#endif // NVSHIM_LIBKERN_OSOBJECT_H
