// Host tests for NVGspFwContainer.hpp. No firmware execution or GPU access.
#include <cstdio>
#include <cstring>
#include <vector>
#include "NVGspFwContainer.hpp"
#include "NVGspRadix3.hpp"

static int gChecks=0, gFailures=0;
static void check(const char *label, bool ok) {
    ++gChecks; if (!ok) { ++gFailures; std::printf("  FAIL %s\n",label); }
}
static void checkU32(const char *label, NVGspFwU32 got, NVGspFwU32 want) {
    ++gChecks; if (got!=want) { ++gFailures; std::printf("  FAIL %s: got 0x%08x want 0x%08x\n",label,got,want); }
}
static void checkU64(const char *label, NVGspFwU64 got, NVGspFwU64 want) {
    ++gChecks; if (got!=want) { ++gFailures; std::printf("  FAIL %s: got 0x%016llx want 0x%016llx\n",label,got,want); }
}
static void put16(unsigned char *p, unsigned v) {
    p[0]=(unsigned char)(v&0xffu); p[1]=(unsigned char)((v>>8)&0xffu);
}
static void put32(unsigned char *p, unsigned long long v) {
    for (unsigned i=0;i<4;++i) p[i]=(unsigned char)((v>>(i*8u))&0xffu);
}
static void put64(unsigned char *p, unsigned long long v) {
    for (unsigned i=0;i<8;++i) p[i]=(unsigned char)((v>>(i*8u))&0xffu);
}

struct Fixture {
    std::vector<unsigned char> b;
    bool is64;
    unsigned shoff;
    unsigned shbytes;
    unsigned strOff;
    unsigned imageOff;
    unsigned imageBytes;
};

static Fixture makeElf(bool is64, bool duplicate=false) {
    Fixture f;
    f.b.assign(0x500u,0u);
    f.is64=is64;
    f.shoff=0x100u;
    f.shbytes=is64?64u:40u;
    f.strOff=0x300u;
    f.imageOff=0x380u;
    f.imageBytes=0x23u;

    unsigned char *b=f.b.data();
    b[0]=0x7f; b[1]='E'; b[2]='L'; b[3]='F';
    b[4]=is64?NV_GSP_FW_ELFCLASS64:NV_GSP_FW_ELFCLASS32;
    b[5]=NV_GSP_FW_ELFDATA2LSB; b[6]=NV_GSP_FW_EV_CURRENT;
    const unsigned shnum=4u;
    if (is64) {
        put64(b+0x28u,f.shoff);
        put16(b+0x34u,NV_GSP_FW_ELF64_EHDR_BYTES);
        put16(b+0x3au,NV_GSP_FW_ELF64_SHDR_BYTES);
        put16(b+0x3cu,shnum);
        put16(b+0x3eu,1u);
    } else {
        put32(b+0x20u,f.shoff);
        put16(b+0x28u,NV_GSP_FW_ELF32_EHDR_BYTES);
        put16(b+0x2eu,NV_GSP_FW_ELF32_SHDR_BYTES);
        put16(b+0x30u,shnum);
        put16(b+0x32u,1u);
    }

    const char names[]="\0.shstrtab\0.fwimage\0.other\0";
    std::memcpy(b+f.strOff,names,sizeof(names));

    auto setSection=[&](unsigned idx,unsigned name,unsigned type,
                        unsigned long long off,unsigned long long size) {
        unsigned char *s=b+f.shoff+idx*f.shbytes;
        put32(s+0u,name); put32(s+4u,type);
        if (f.is64) { put64(s+0x18u,off); put64(s+0x20u,size); }
        else { put32(s+0x10u,off); put32(s+0x14u,size); }
    };
    setSection(1u,1u,NV_GSP_FW_SHT_STRTAB,f.strOff,sizeof(names));
    setSection(2u,11u,NV_GSP_FW_SHT_PROGBITS,f.imageOff,f.imageBytes);
    setSection(3u,duplicate?11u:20u,NV_GSP_FW_SHT_PROGBITS,
               duplicate?0x3c0u:0x3d0u,duplicate?8u:5u);

    for (unsigned i=0;i<f.imageBytes;++i)
        b[f.imageOff+i]=(unsigned char)((i*17u+3u)&0xffu);
    return f;
}

static unsigned char *section(Fixture &f,unsigned idx) {
    return f.b.data()+f.shoff+idx*f.shbytes;
}
static void setSectionOffset(Fixture &f,unsigned idx,unsigned long long v) {
    if (f.is64) put64(section(f,idx)+0x18u,v); else put32(section(f,idx)+0x10u,v);
}
static void setSectionSize(Fixture &f,unsigned idx,unsigned long long v) {
    if (f.is64) put64(section(f,idx)+0x20u,v); else put32(section(f,idx)+0x14u,v);
}

static void testHappy(bool is64) {
    std::printf("\n1. %s .fwimage exact extraction\n",is64?"ELF64":"ELF32");
    Fixture f=makeElf(is64);
    NVGspFwImageSection s={};
    checkU32("verdict",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_OK);
    checkU32("class",s.elfClass,is64?NV_GSP_FW_ELFCLASS64:NV_GSP_FW_ELFCLASS32);
    checkU32("index",s.sectionIndex,2u);
    checkU64("offset",s.fileOffset,f.imageOff);
    checkU64("bytes",s.fileBytes,f.imageBytes);
    check("first byte",f.b[(size_t)s.fileOffset]==3u);

    NVGspRadix3Plan r={};
    checkU32("radix plan",nvGspPlanEmbeddedRadix3(s.fileBytes,&r),NV_GSP_RADIX3_OK);
    checkU64("radix data bytes",r.dataBytes,f.imageBytes);
    checkU64("radix data pages",r.dataPages,1ull);
}

static void testHeaderRefusals(void) {
    std::printf("\n2. malformed ELF headers refuse\n");
    Fixture f=makeElf(true);
    NVGspFwImageSection s={};
    checkU32("short",nvGspFindFwImageSection(f.b.data(),40u,&s),NV_GSP_FW_CONTAINER_SHORT);
    f=makeElf(true); f.b[0]=0;
    checkU32("magic",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_MAGIC);
    f=makeElf(true); f.b[4]=0xff;
    checkU32("class",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_CLASS);
    f=makeElf(true); f.b[5]=2;
    checkU32("endian",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_ENDIAN);
    f=makeElf(true); f.b[6]=0;
    checkU32("version",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_VERSION);
    f=makeElf(true); put16(f.b.data()+0x34u,63u);
    checkU32("ehsize",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_EHSIZE);
    f=makeElf(false); put16(f.b.data()+0x2eu,64u);
    checkU32("shentsize",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_SHENTSIZE);
}

static void testTableRefusals(void) {
    std::printf("\n3. section/string table bounds refuse\n");
    NVGspFwImageSection s={};
    Fixture f=makeElf(true); put16(f.b.data()+0x3cu,0u);
    checkU32("zero sections",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_SECTION_TABLE);
    f=makeElf(true); put16(f.b.data()+0x3eu,4u);
    checkU32("bad shstrndx",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_SHSTRNDX);
    f=makeElf(true); put64(f.b.data()+0x28u,0x4f0ull);
    checkU32("table outside",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_SECTION_TABLE);
    f=makeElf(true); put32(section(f,1u)+4u,NV_GSP_FW_SHT_PROGBITS);
    checkU32("strtab type",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_STRTAB);
    f=makeElf(true); setSectionOffset(f,1u,0x4f0ull); setSectionSize(f,1u,0x40ull);
    checkU32("strtab outside",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_STRTAB);
    f=makeElf(true); put32(section(f,2u),0x1000u);
    checkU32("name offset",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_NAME);
    f=makeElf(true);
    // Point at the explicit final NUL, replace it with X, and exclude the
    // compiler-added implicit NUL from the string-table size. Now there truly
    // is no terminator inside the declared string table.
    const unsigned namesBytes=(unsigned)sizeof("\0.shstrtab\0.fwimage\0.other\0");
    put32(section(f,2u),namesBytes-2u);
    f.b[f.strOff+namesBytes-2u]='X';
    setSectionSize(f,1u,namesBytes-1u);
    checkU32("unterminated name",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_NAME);
}

static void testImageRefusals(void) {
    std::printf("\n4. .fwimage identity and file span refuse\n");
    NVGspFwImageSection s={};
    Fixture f=makeElf(true,true);
    checkU32("duplicate",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_DUPLICATE);
    f=makeElf(true); put32(section(f,2u)+4u,8u);
    checkU32("nobits",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_IMAGE_TYPE);
    f=makeElf(true); setSectionSize(f,2u,0ull);
    checkU32("empty",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_EMPTY_IMAGE);
    f=makeElf(true); setSectionOffset(f,2u,0x4f0ull); setSectionSize(f,2u,0x40ull);
    checkU32("outside",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_IMAGE_OUTSIDE);
    f=makeElf(true); put32(section(f,2u),20u); // rename .fwimage -> .other
    checkU32("missing",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_NOT_FOUND);
}

static void testAtomicityAndVerdicts(void) {
    std::printf("\n5. refusal is atomic and verdict family is total\n");
    Fixture f=makeElf(true);
    NVGspFwImageSection s;
    std::memset(&s,0xa5,sizeof(s));
    const NVGspFwImageSection before=s;
    f.b[0]=0;
    checkU32("refuse",nvGspFindFwImageSection(f.b.data(),f.b.size(),&s),NV_GSP_FW_CONTAINER_BAD_MAGIC);
    check("output unchanged",std::memcmp(&s,&before,sizeof(s))==0);
    checkU32("null blob",nvGspFindFwImageSection(nullptr,0,&s),NV_GSP_FW_CONTAINER_NULL_BLOB);
    checkU32("null output",nvGspFindFwImageSection(f.b.data(),f.b.size(),nullptr),NV_GSP_FW_CONTAINER_NULL_OUTPUT);
    for (NVGspFwU32 v=0;v<NV_GSP_FW_CONTAINER_LIMIT;++v) {
        check("verdict named",std::strcmp(nvGspFwContainerVerdictName(v),"unknown")!=0);
        check("success equality",nvGspFwContainerSucceeded(v)==(v==NV_GSP_FW_CONTAINER_OK));
    }
}

static const char metaNames[] =
    "\0.shstrtab\0.fwimage\0.fwversion\0.fwsignature_ga10x\0.fwsignature_ad10x\0.other\0";

static unsigned metaName(const char *name) {
    for (unsigned off=0; off<sizeof(metaNames); off+=(unsigned)std::strlen(metaNames+off)+1u)
        if (std::strcmp(metaNames+off,name)==0) return off;
    return 0xffffffffu;
}

static Fixture makeMetadata(bool is64=true) {
    Fixture f=makeElf(is64);
    f.b.resize(0x800u,0u);
    put16(f.b.data()+(is64?0x3cu:0x30u),5u);
    std::memcpy(f.b.data()+f.strOff,metaNames,sizeof(metaNames));
    setSectionSize(f,1u,sizeof(metaNames));
    put32(section(f,3u),metaName(".fwversion"));
    put32(section(f,3u)+4u,1u);
    setSectionOffset(f,3u,0x400u); setSectionSize(f,3u,7u);
    std::memcpy(f.b.data()+0x400u,"595.84",7u);
    put32(section(f,4u),metaName(".fwsignature_ga10x"));
    put32(section(f,4u)+4u,1u);
    setSectionOffset(f,4u,0x500u); setSectionSize(f,4u,32u);
    std::memset(f.b.data()+0x500u,0x6c,32u);
    return f;
}

static void metaRefused(const char *label, const Fixture &f, unsigned wanted) {
    NVGspFwMetadata out;
    std::memset(&out,0xa5,sizeof(out));
    const NVGspFwMetadata before=out;
    const auto input=f.b;
    checkU32(label,nvGspReadGa10xFwMetadata(f.b.data(),f.b.size(),&out),wanted);
    check("metadata refusal preserves output",std::memcmp(&out,&before,sizeof(out))==0);
    check("metadata observation preserves input",input==f.b);
}

static void testMetadataHappy(bool is64) {
    std::printf("\n6. %s version/image/signature observation\n",is64?"ELF64":"ELF32");
    Fixture f=makeMetadata(is64);
    NVGspFwMetadata out={};
    checkU32("metadata success",nvGspReadGa10xFwMetadata(f.b.data(),f.b.size(),&out),NV_GSP_FW_META_OK);
    checkU32("version byte count includes NUL",out.versionBytes,7u);
    check("version exact",std::strcmp(out.version,"595.84")==0);
    checkU64("version section",out.versionSection.fileOffset,0x400u);
    checkU64("image section",out.imageSection.fileOffset,f.imageOff);
    checkU64("signature section",out.signatureSection.fileOffset,0x500u);
    checkU64("opaque signature is not restricted to an invented crypto size",out.signatureSection.fileBytes,32u);
    checkU32("same release accepted",nvGspPlanGa10xFwForRelease(f.b.data(),f.b.size(),"595.84",7u,&out),NV_GSP_FW_META_OK);
    NVGspFwSection selected={};
    checkU32("generic section lookup",nvGspFindFwSection(f.b.data(),f.b.size(),".fwversion",11u,&selected),NV_GSP_FW_CONTAINER_OK);
    checkU64("generic lookup selects version, not image",selected.fileOffset,0x400u);
    f=makeElf(is64);
    checkU32("legacy image-only rehearsal still works",nvGspFindFwImageSection(f.b.data(),f.b.size(),&selected),NV_GSP_FW_CONTAINER_OK);
    metaRefused("metadata requires version even if legacy image is valid",f,NV_GSP_FW_META_VERSION_SECTION);
}

static void testMetadataSectionRefusals() {
    std::printf("\n7. missing, duplicate and malformed critical sections\n");
    const unsigned indices[]={3u,2u,4u};
    const unsigned verdicts[]={NV_GSP_FW_META_VERSION_SECTION,NV_GSP_FW_META_IMAGE_SECTION,NV_GSP_FW_META_SIGNATURE_SECTION};
    for (bool is64 : {false,true}) {
        for (unsigned n=0;n<3u;++n) {
            Fixture f=makeMetadata(is64);
            put32(section(f,indices[n]),metaName(".other"));
            metaRefused("missing selected section",f,verdicts[n]);
            f=makeMetadata(is64);
            put16(f.b.data()+(is64?0x3cu:0x30u),6u);
            std::memcpy(section(f,5u),section(f,indices[n]),f.shbytes);
            metaRefused("duplicate selected section",f,verdicts[n]);
            f=makeMetadata(is64);
            put32(section(f,indices[n])+4u,8u);
            metaRefused("NOBITS has no usable file data",f,verdicts[n]);
            f=makeMetadata(is64);
            setSectionSize(f,indices[n],0u);
            metaRefused("empty data section",f,verdicts[n]);
            f=makeMetadata(is64);
            setSectionOffset(f,indices[n],0x7ffu); setSectionSize(f,indices[n],2u);
            metaRefused("selected span outside file",f,verdicts[n]);
        }
    }
    Fixture f=makeMetadata();
    put32(section(f,4u),metaName(".fwsignature_ad10x"));
    metaRefused("other chip signature cannot substitute",f,NV_GSP_FW_META_SIGNATURE_SECTION);
}

static void testVersionValidation() {
    std::printf("\n8. bounded version data and exact release comparison\n");
    for (unsigned byte : {0u,10u,32u,127u,128u,255u}) {
        Fixture f=makeMetadata();
        f.b[0x402u]=(unsigned char)byte;
        metaRefused("embedded terminator/control/non-ASCII refused",f,NV_GSP_FW_META_VERSION_FORMAT);
    }
    Fixture f=makeMetadata(); f.b[0x406u]='x';
    metaRefused("last byte must be NUL",f,NV_GSP_FW_META_VERSION_FORMAT);
    f=makeMetadata(); f.b[0x400u]=0; setSectionSize(f,3u,1u);
    metaRefused("empty release is not a version",f,NV_GSP_FW_META_VERSION_FORMAT);
    f=makeMetadata(); std::memset(f.b.data()+0x400u,'x',64u); f.b[0x43fu]=0; setSectionSize(f,3u,64u);
    metaRefused("source 64-byte bound is exclusive",f,NV_GSP_FW_META_VERSION_FORMAT);
    setSectionSize(f,3u,63u); f.b[0x43eu]=0;
    NVGspFwMetadata out={};
    checkU32("63 bytes including NUL fit",nvGspReadGa10xFwMetadata(f.b.data(),f.b.size(),&out),NV_GSP_FW_META_OK);
    checkU32("maximum version size retained",out.versionBytes,63u);
    check("output tail remains zero",out.version[63]==0);

    f=makeMetadata();
    for (const char *version : {"570.144","610.57.04","595.84.0","0595.84","595.84x","595.83"}) {
        std::memset(&out,0xa5,sizeof(out)); const NVGspFwMetadata before=out;
        checkU32("different release is not normalized or accepted",
            nvGspPlanGa10xFwForRelease(f.b.data(),f.b.size(),version,(unsigned)std::strlen(version)+1u,&out),
            NV_GSP_FW_META_VERSION_MISMATCH);
        check("version mismatch preserves output",std::memcmp(&out,&before,sizeof(out))==0);
    }
    put32(section(f,4u),metaName(".other"));
    checkU32("version check precedes signature lookup",nvGspPlanGa10xFwForRelease(f.b.data(),f.b.size(),"610.57.04",10u,&out),NV_GSP_FW_META_VERSION_MISMATCH);
    checkU32("same release then exposes missing signature",nvGspPlanGa10xFwForRelease(f.b.data(),f.b.size(),"595.84",7u,&out),NV_GSP_FW_META_SIGNATURE_SECTION);
    const char notTerminated[]={'5','9','5','.','8','4','x'};
    checkU32("expected span must include NUL",nvGspPlanGa10xFwForRelease(f.b.data(),f.b.size(),notTerminated,7u,&out),NV_GSP_FW_META_EXPECTED_VERSION);
    checkU32("null expected version",nvGspPlanGa10xFwForRelease(f.b.data(),f.b.size(),nullptr,7u,&out),NV_GSP_FW_META_EXPECTED_VERSION);
    checkU32("empty expected span",nvGspPlanGa10xFwForRelease(f.b.data(),f.b.size(),"595.84",0u,&out),NV_GSP_FW_META_EXPECTED_VERSION);
}

static void testMetadataOverlapAndAliases() {
    std::printf("\n9. metadata spans and outputs must not alias\n");
    Fixture f=makeMetadata();
    setSectionOffset(f,2u,0x400u); setSectionSize(f,2u,7u);
    metaRefused("version overlaps image",f,NV_GSP_FW_META_OVERLAP);
    f=makeMetadata(); setSectionOffset(f,4u,0x400u);
    metaRefused("version overlaps signature",f,NV_GSP_FW_META_OVERLAP);
    f=makeMetadata(); setSectionOffset(f,4u,f.imageOff);
    metaRefused("image overlaps signature",f,NV_GSP_FW_META_OVERLAP);
    f=makeMetadata(); setSectionOffset(f,4u,f.imageOff+f.imageBytes);
    NVGspFwMetadata out={};
    checkU32("adjacent half-open spans do not overlap",nvGspReadGa10xFwMetadata(f.b.data(),f.b.size(),&out),NV_GSP_FW_META_OK);
    f=makeMetadata(); const auto before=f.b;
    auto *inside=reinterpret_cast<NVGspFwMetadata *>(f.b.data()+0x100u);
    checkU32("observer output cannot corrupt input",nvGspReadGa10xFwMetadata(f.b.data(),f.b.size(),inside),NV_GSP_FW_META_OUTPUT_ALIAS);
    checkU32("release output cannot corrupt input",nvGspPlanGa10xFwForRelease(f.b.data(),f.b.size(),"595.84",7u,inside),NV_GSP_FW_META_OUTPUT_ALIAS);
    check("aliased input remains identical",before==f.b);
    std::memset(&out,0xa5,sizeof(out)); std::memcpy(&out,"595.84",7u); const auto old=out;
    checkU32("output cannot alias expected version",nvGspPlanGa10xFwForRelease(f.b.data(),f.b.size(),reinterpret_cast<const char *>(&out),7u,&out),NV_GSP_FW_META_OUTPUT_ALIAS);
    check("aliased expected version remains identical",std::memcmp(&out,&old,sizeof(out))==0);
    checkU32("wrapped input span refused before parsing",nvGspReadGa10xFwMetadata(f.b.data(),~0ull,&out),NV_GSP_FW_META_OUTPUT_ALIAS);
    checkU32("null metadata blob",nvGspReadGa10xFwMetadata(nullptr,0u,&out),NV_GSP_FW_META_NULL_BLOB);
    checkU32("null metadata output",nvGspReadGa10xFwMetadata(f.b.data(),f.b.size(),nullptr),NV_GSP_FW_META_NULL_OUTPUT);
}

static void testBoundedSectionSelectors() {
    std::printf("\n10. generic selectors are explicit bounded spans\n");
    Fixture f=makeMetadata(); NVGspFwSection out={};
    const char bad[]={'.','f','w','v','e','r','s','i','o','n','x'};
    checkU32("unterminated selector",nvGspFindFwSection(f.b.data(),f.b.size(),bad,sizeof(bad),&out),NV_GSP_FW_CONTAINER_BAD_NAME);
    checkU32("null selector",nvGspFindFwSection(f.b.data(),f.b.size(),nullptr,0u,&out),NV_GSP_FW_CONTAINER_BAD_NAME);
    checkU32("undersized selector",nvGspFindFwSection(f.b.data(),f.b.size(),".fwversion",10u,&out),NV_GSP_FW_CONTAINER_BAD_NAME);
    checkU32("embedded NUL selector",nvGspFindFwSection(f.b.data(),f.b.size(),".fw\0version",12u,&out),NV_GSP_FW_CONTAINER_BAD_NAME);
    checkU32("oversized selector refused before reading",nvGspFindFwSection(f.b.data(),f.b.size(),".fwversion",65u,&out),NV_GSP_FW_CONTAINER_BAD_NAME);
    for (unsigned v=0;v<NV_GSP_FW_META_LIMIT;++v) {
        check("metadata verdict named",std::strcmp(nvGspFwMetadataVerdictName(v),"unknown")!=0);
        check("only complete metadata succeeds",nvGspFwMetadataSucceeded(v)==(v==NV_GSP_FW_META_OK));
    }
    check("unknown metadata verdict named conservatively",std::strcmp(nvGspFwMetadataVerdictName(NV_GSP_FW_META_LIMIT),"unknown")==0);
}

int main(void) {
    std::printf("NVGspFwContainer.hpp -- GSP .fwimage extraction\n");
    testHappy(false);
    testHappy(true);
    testHeaderRefusals();
    testTableRefusals();
    testImageRefusals();
    testAtomicityAndVerdicts();
    testMetadataHappy(false);
    testMetadataHappy(true);
    testMetadataSectionRefusals();
    testVersionValidation();
    testMetadataOverlapAndAliases();
    testBoundedSectionSelectors();
    std::printf("\n%d checks, %d failures\n",gChecks,gFailures);
    return gFailures?1:0;
}
