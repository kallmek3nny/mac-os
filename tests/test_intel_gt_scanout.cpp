// SPDX-License-Identifier: MIT
// Executes the production upload coordinator with an explicitly simulated GPU.
// Literal packet decoding is an independent address/stride oracle, not hardware.
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
#include <vector>
#include "IntelGtScanoutUpload.hpp"

static int checks=0, failures=0;
static void checkTrue(bool ok, const char *what)
{
    ++checks;
    if (!ok) { ++failures; std::printf("FAIL: %s\n",what); }
}

static IGGtScanoutPlaneSample sample()
{
    return {{0x84000000u,120u,0x0437077fu,0x01000000u,0u,0x01000000u,0u}};
}

static void liveSamples()
{
    auto a=sample(), b=a;
    const unsigned int fields[]={0u,8u,0x10u,0x1cu,0x24u,0x2cu,0xcu};
    checkTrue(igGtScanoutPlaneVerdict(&a,&b,0x4000000u)==IG_GTSL_OK,"stable live linear plane accepted");
    for (unsigned int i=0; i<7u; ++i) {
        checkTrue(igGtScanoutPlaneField(i)==fields[i],"source-backed plane field address");
        b=a; b.words[i]^=1u;
        checkTrue(igGtScanoutPlaneVerdict(&a,&b,0x4000000u)==IG_GTSL_UNSTABLE,"each changed field refused");
        b=a; b.words[i]=0xffffffffu;
        checkTrue(igGtScanoutPlaneVerdict(&a,&b,0x4000000u)==IG_GTSL_UNAVAILABLE,"second unavailable field refused");
        checkTrue(igGtScanoutPlaneVerdict(&b,&a,0x4000000u)==IG_GTSL_UNAVAILABLE,"first unavailable field refused");
    }
    checkTrue(igGtScanoutPlaneField(7u)==0xffffffffu,"field index bounded");
    checkTrue(igGtScanoutPlaneField(0xffffffffu)==0xffffffffu,"field index cannot wrap");
    b=a;
    checkTrue(igGtScanoutPlaneVerdict(nullptr,&b,0x4000000u)==IG_GTSL_BAD_STATE,"null first sample");
    checkTrue(igGtScanoutPlaneVerdict(&a,nullptr,0x4000000u)==IG_GTSL_BAD_STATE,"null second sample");
    checkTrue(igGtScanoutPlaneVerdict(&a,&b,0)==IG_GTSL_BAD_STATE,"missing aperture");
    b.words[4]=1;
    checkTrue(igGtScanoutPlaneVerdict(&b,&b,0x4000000u)==IG_GTSL_OFFSET_UNSUPPORTED,"source offset cannot be ignored");
    b=a; b.words[3]|=4;
    checkTrue(igGtScanoutPlaneVerdict(&b,&b,0x4000000u)==IG_GTSL_ENCRYPTED,"encrypted surface refused");
    b=a; b.words[5]+=4096;
    checkTrue(igGtScanoutPlaneVerdict(&b,&b,0x4000000u)==IG_GTSL_FLIP_PENDING,"programmed but not live surface refused");
    for (auto ctl:{0x04000000u,0x84001000u,0x84008000u,0x84000001u,0x84800000u}) {
        b=a; b.words[0]=ctl;
        checkTrue(igGtScanoutPlaneVerdict(&b,&b,0x4000000u)==IG_GTSL_NOT_INHERITABLE,"disabled/tiled/compressed/rotated/unknown format refused");
    }
    checkTrue(igGtScanoutBgra8(0x84000000u),"BGRA upload supports XRGB8888");
    checkTrue(!igGtScanoutBgra8(0x82000000u),"10-bit format is not BGRA8");
    checkTrue(!igGtScanoutBgra8(0x84100000u),"RGBX byte order is not BGRA8");
    checkTrue(!igGtScanoutBgra8(0x84800000u),"ICL extended format is not BGRA8");
    const unsigned long long pte=0x12345001ull;
    const auto leaf=igGtPpgttLeafEntry(0x12345000ull,3u);
    checkTrue(igGtScanoutPageMatches(pte,leaf,3u),"current GGTT page matches private mapping");
    checkTrue(!igGtScanoutPageMatches(pte+4096u,leaf,3u),"remapped physical page detected");
    checkTrue(!igGtScanoutPageMatches(pte&~1ull,leaf,3u),"non-present page detected");
    checkTrue(!igGtScanoutPageMatches(pte|2ull,leaf,3u),"local memory page rejected");
    checkTrue(!igGtScanoutPageMatches(0xffffffffffffffffull,leaf,3u),"all-ones PTE rejected");
    checkTrue(!igGtScanoutPageMatches(pte,leaf^2ull,3u),"private leaf permission change detected");
    checkTrue(!igGtScanoutPageMatches(pte,leaf,8u),"invalid PAT rejected");
}

struct UploadFixture {
    std::array<unsigned char,4128> scratch;
    std::array<unsigned int,18> commands;
    std::vector<unsigned char> pixels, display, expected;
    std::vector<unsigned int> sequences;
    std::vector<char> journal;
    unsigned int sequence=0xfffffffeu, checksCalled=0, submissions=0;
    unsigned int failCheck=0, failSubmit=0;
    IGGtScanoutUploadInput input={};
    IGGtScanoutUploadTarget target={};
    IGGtScanoutUploadStorage storage={};
    IGGtScanoutUploadIo io={};
    IGGtScanoutUploadResult result={};

    UploadFixture(unsigned int width=127u, unsigned int height=100u, unsigned int pitch=512u)
    {
        scratch.fill(0xacu); commands.fill(0xfeedfaceu);
        pixels.resize((height-1u)*pitch+width*4u,0xcdu);
        for (unsigned int y=0; y<height; ++y)
            for (unsigned int x=0; x<width*4u; ++x)
                pixels[y*pitch+x]=static_cast<unsigned char>((y*17u+x*37u+11u)&255u);
        input={pixels.data(),5u,7u,width,height,pitch,static_cast<unsigned int>(pixels.size())};
        target.width=1280; target.height=512; target.pitch=5184; target.control=0x84000000u;
        const auto extent=(target.height-1ull)*target.pitch+target.width*4ull;
        checkTrue(igGtScanoutPlanMap(0x1000000u,extent,16384u,16000u,32u,&target.plan)==IG_GTSCAN_PLAN_OK,
              "fixture map fits GGTT and misses owned pool");
        display.resize(target.plan.mappedBytes+32u,0xa5u); expected=display;
        for (unsigned int y=0; y<height; ++y)
            std::memcpy(expected.data()+(input.y+y)*target.pitch+input.x*4u,pixels.data()+y*pitch,width*4u);
        storage={scratch.data()+16u,4096u,0x11000u,commands.data()+1u,16u,0x13000u,&sequence};
        io={this,&mapping,&submit};
    }

    static bool mapping(void *p)
    {
        auto &f=*static_cast<UploadFixture *>(p);
        ++f.checksCalled; f.journal.push_back('V');
        return f.checksCalled!=f.failCheck;
    }

    static bool submit(void *p, unsigned int seq)
    {
        auto &f=*static_cast<UploadFixture *>(p);
        checkTrue(!f.journal.empty() && f.journal.back()=='V',"every submit follows mapping validation");
        f.journal.push_back('S'); ++f.submissions; f.sequences.push_back(seq);
        const auto *b=f.commands.data()+1u;
        // 2026-12-03: the upload is XY_SRC_COPY_BLT (client 2, opcode 0x53,
        // alpha+rgb write enables, length 8) with ROP 0xCC and 32-bit depth,
        // aimed at the page-aligned window base with the band's real (x, y).
        // It was a fast copy at a rebased address: out of that command's
        // documented envelope for any pitch that is not a multiple of 16 or
        // any x that is not.
        checkTrue(b[0]==0x54F00008u,"literal XY_SRC_COPY_BLT header");
        checkTrue((b[1]&0xffff0000u)==0x03CC0000u,"literal SRC_COPY rop and 32-bit color depth");
        checkTrue(b[4]==0x200000u && b[5]==0u && b[9]==0u,"destination is the window base, upper addresses zero");
        checkTrue((b[4]&63u)==0u && (b[8]&63u)==0u,"both linear bases are cacheline aligned");
        checkTrue(b[6]==0u,"source rectangle starts at the staging page origin");
        checkTrue((b[2]&0xffffu)==f.input.x && (b[2]>>16)>=f.input.y,"destination origin is the band's real x and y");
        checkTrue(b[8]==0x11000u && b[7]==f.input.pitch,"copy uses owned source and source pitch");
        checkTrue(b[10]==0x13004002u && b[11]==0x13000u && b[12]==0u && b[13]==seq,
              "literal four-dword PPGTT flushing fence follows blit");
        checkTrue(b[14]==0x05000000u && b[15]==0u,"batch ends after fence");
        checkTrue(seq!=0u,"sequence zero skipped");
        if (f.submissions==f.failSubmit) return false;
        const auto left=b[2]&0xffffu, top=b[2]>>16;
        const auto right=b[3]&0xffffu, bottom=b[3]>>16;
        checkTrue(right>left && bottom>top,"destination rectangle is not inverted");
        if (right<=left || bottom<=top) return false;
        const auto width=right-left, height=bottom-top;
        const auto pitch=b[1]&0xffffu;
        const unsigned long long offset=static_cast<unsigned long long>(top)*pitch+left*4ull;
        const auto sourceUsed=(height-1ull)*b[7]+width*4ull;
        const auto destUsed=offset+(height-1ull)*pitch+width*4ull;
        const bool spans=height && width && sourceUsed<=4096u && destUsed<=f.target.plan.extentBytes;
        checkTrue(spans,"every simulated packet stays in source and scanout spans");
        if (!spans) return false;
        for (unsigned int y=0; y<height; ++y)
            std::memcpy(f.display.data()+offset+y*pitch,f.storage.source+y*b[7],width*4u);
        return true;
    }

    unsigned int run()
    {
        return igGtScanoutUpload32(&input,&target,&storage,&io,&result);
    }

    void guards()
    {
        checkTrue(std::all_of(scratch.begin(),scratch.begin()+16,[](unsigned char b){return b==0xacu;}) &&
              std::all_of(scratch.end()-16,scratch.end(),[](unsigned char b){return b==0xacu;}),
              "scratch guard bytes preserved");
        checkTrue(commands.front()==0xfeedfaceu && commands.back()==0xfeedfaceu,"batch guard words preserved");
    }
};

static void uploadSuccess()
{
    const unsigned int cases[][3]={{1,1,4},{32,32,128},{127,100,512},{17,64,80},
        {1024,16,4096},{513,31,2052},{64,256,256},{1024,1,4096},{1,16,4096}};
    for (const auto &c:cases) {
        UploadFixture f(c[0],c[1],c[2]);
        const auto input=f.pixels;
        checkTrue(f.run()==IG_GTSU_OK,"upload completed");
        checkTrue(f.display==f.expected,"pixel oracle: correct rectangle, stride, padding and outside guard");
        checkTrue(f.pixels==input,"caller input unchanged");
        checkTrue(f.result.rowsCompleted==c[1] && f.result.pixelBytesCompleted==c[0]*c[1]*4u,
              "completed pixel count excludes source padding");
        const unsigned int rows=1u+(4096u-c[0]*4u)/c[2];
        checkTrue(f.result.bandsCompleted==(c[1]+rows-1u)/rows,"bounded row-band count");
        checkTrue(f.checksCalled==f.submissions+1u,"final mapping check required after all retirements");
        checkTrue(f.journal.back()=='V',"final action validates scanout");
        checkTrue(f.sequences.front()==0xffffffffu,"first sequence uses caller state");
        if (f.sequences.size()>1u) checkTrue(f.sequences[1]==1u,"sequence wrap skips zero");
        f.guards();
    }
}

static void uploadFailures()
{
    {
        UploadFixture f; f.failCheck=1;
        const auto scratch=f.scratch; const auto commands=f.commands; const auto display=f.display;
        checkTrue(f.run()==IG_GTSU_MAPPING_CHANGED,"first mapping failure stops before touching scratch");
        checkTrue(f.submissions==0u && f.result.rowsCompleted==0u && f.result.bandsCompleted==0u,"no false progress");
        checkTrue(f.scratch==scratch && f.commands==commands && f.display==display && f.sequence==0xfffffffeu,
              "mapping refusal is side-effect free before first submit");
    }
    {
        UploadFixture f; f.failCheck=3;
        checkTrue(f.run()==IG_GTSU_MAPPING_CHANGED,"later remap stops upload");
        checkTrue(f.submissions==2u && f.result.rowsCompleted==16u && f.result.bandsCompleted==2u,
              "only two retired bands counted after remap");
        checkTrue(f.display!=f.expected,"partial upload never counted as complete");
        f.guards();
    }
    {
        UploadFixture f; f.failSubmit=2;
        checkTrue(f.run()==IG_GTSU_SUBMIT_FAILED,"failed retirement stops upload");
        checkTrue(f.submissions==2u && f.checksCalled==2u && f.result.rowsCompleted==8u &&
              f.result.bandsCompleted==1u,"failed band is not retired and no further work issued");
        f.guards();
    }
    {
        UploadFixture f(32,32,128); f.failCheck=2;
        checkTrue(f.run()==IG_GTSU_MAPPING_CHANGED,"post-submit flip prevents full success");
        checkTrue(f.result.rowsCompleted==32u && f.result.bandsCompleted==1u,
              "final mapping failure retains truthful retired progress");
    }
    for (unsigned int defect=0; defect<18u; ++defect) {
        UploadFixture f;
        switch (defect) {
        case 0: f.input.pixels=nullptr; break;
        case 1: f.input.width=0; break;
        case 2: f.input.height=0; break;
        case 3: f.input.width=1025; break;
        case 4: f.input.height=1025; break;
        case 5: f.input.pitch=4097; break;
        case 6: f.input.pitch=511; break;
        case 7: --f.input.bytes; break;
        case 8: f.input.bytes=65537; break;
        case 9: f.input.x=0xffffffffu; break;
        case 10: f.input.y=0xffffffffu; break;
        case 11: f.target.control=0x82000000u; break;
        case 12: f.storage.sourceBytes=4095; break;
        case 13: f.storage.batchWords=15; break;
        case 14: f.storage.sequence=nullptr; break;
        case 15: f.io.mappingCurrent=nullptr; break;
        case 16: f.io.submitAndRetire=nullptr; break;
        case 17: f.storage.sourceAddress=0x209000u; break;
        }
        const auto scratch=f.scratch; const auto commands=f.commands; const auto display=f.display;
        checkTrue(f.run()!=IG_GTSU_OK,"invalid upload input refused");
        checkTrue(f.submissions==0u && f.checksCalled==0u,"invalid request produces no GPU callbacks");
        checkTrue(f.scratch==scratch && f.commands==commands && f.display==display,"invalid request touches no buffers");
        checkTrue(f.result.rowsCompleted==0 && f.result.bandsCompleted==0,"invalid request has no progress");
    }
    UploadFixture f;
    checkTrue(igGtScanoutUpload32(nullptr,&f.target,&f.storage,&f.io,&f.result)==IG_GTSU_BAD_INPUT,"null input");
    checkTrue(igGtScanoutUpload32(&f.input,nullptr,&f.storage,&f.io,&f.result)==IG_GTSU_BAD_TARGET,"null target");
    checkTrue(igGtScanoutUpload32(&f.input,&f.target,nullptr,&f.io,&f.result)==IG_GTSU_BAD_STORAGE,"null storage");
    checkTrue(igGtScanoutUpload32(&f.input,&f.target,&f.storage,nullptr,&f.result)==IG_GTSU_BAD_IO,"null IO");
    checkTrue(igGtScanoutUpload32(&f.input,&f.target,&f.storage,&f.io,nullptr)==IG_GTSU_BAD_INPUT,"null result");
    checkTrue(f.submissions==0u && f.checksCalled==0u,"null contracts produce no callbacks");
}

static void pixelReadback()
{
    // Origin points at the one-pixel border. Use pitch padding to catch an
    // accidentally packed walk and distinct sentinels to catch stale data.
    constexpr IGU32 width=128u, height=128u, pitch=136u;
    constexpr IGU32 magenta=0xffd020b0u, white=0xffffffffu;
    std::vector<IGU32> pixels((height+2u)*pitch,0x00112233u);
    IGGtScanoutPixelSample baseline={}, sample={};
    checkTrue(igGtScanoutSamplePixels(pixels.data(),pixels.size(),pitch,width,height,
                                     magenta,&baseline),"baseline inspected");
    checkTrue(baseline.matching==0u,"baseline does not contain sentinel");
    for (IGU32 y=1; y<=height; ++y)
        for (IGU32 x=1; x<=width; ++x) pixels[y*pitch+x]=magenta & 0x00ffffffu;
    checkTrue(igGtScanoutSamplePixels(pixels.data(),pixels.size(),pitch,width,height,
                                     magenta,&sample),"sentinel inspected");
    checkTrue(sample.matching==width*height && sample.borderHash==baseline.borderHash,
              "every RGB word matches despite alpha difference");
    checkTrue(igGtScanoutSamplePixels(pixels.data(),pixels.size(),pitch,width,height,
                                     white,&sample) && sample.matching==0u,
              "stale sentinel cannot pass the white phase");
    for (IGU32 y=1; y<=height; ++y)
        for (IGU32 x=1; x<=width; ++x)
            pixels[y*pitch+x]=(x%8u || y%8u) ? white : magenta;
    checkTrue(igGtScanoutSamplePixels(pixels.data(),pixels.size(),pitch,width,height,
                                     white,&sample) && sample.matching==width*height-256u,
              "patterned interior fails even with unchanged border");
    pixels[height*pitch]=white;
    checkTrue(igGtScanoutSamplePixels(pixels.data(),pixels.size(),pitch,width,height,
                                     white,&sample) && sample.borderHash!=baseline.borderHash,
              "one side-border pixel is caught");
    checkTrue(!igGtScanoutSamplePixels(pixels.data(),(height+1u)*pitch+width+1u,pitch,
                                     width,height,white,&sample),"short final row refused");
    checkTrue(!igGtScanoutSamplePixels(pixels.data(),pixels.size(),width+1u,
                                     width,height,white,&sample),"overlapping rows refused");
}

int main()
{
    liveSamples();
    uploadSuccess();
    uploadFailures();
    pixelReadback();
    std::printf("\n%d checks, %d failures\n",checks,failures);
    return failures ? 1 : 0;
}
