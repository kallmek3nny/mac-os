// SPDX-License-Identifier: MIT
// Executes phase0-kext/IntelGtPresent.hpp on the host.
//
// The oracle is independent of the header under test: decodeAndRun() below
// decodes a composed batch from its literal dwords (opcode, length, BR13,
// coordinate packing, 64-bit addresses, the MI_FLUSH_DW fence) and executes it
// against a simulated private PPGTT holding a scanout and a back buffer. The
// expected picture is produced separately, by plain row copies over a snapshot.
// A batch that addresses the wrong surface, transposes X and Y, uses the wrong
// pitch or the wrong origin produces a different picture and fails here.
//
// It is a simulation. It establishes that the batch says what the plan meant;
// it does not establish what Tiger Lake does with an overlapping
// XY_SRC_COPY_BLT -- see the UNWITNESSED note in the header.
#include <cstdio>
#include <cstring>
#include <vector>
#include "IntelGtPresent.hpp"
#include "IntelGtBlitter.hpp"

static int checks=0, failures=0;
static void checkTrue(bool ok, const char *what)
{
    ++checks;
    if (!ok) { ++failures; std::printf("FAIL: %s\n",what); }
}

namespace {
const IGU32 kFence=19u*4096u;
const IGU32 kW=1920u, kH=1080u, kStride=7680u;

IGGtPresentTarget makeTarget(IGU32 width=kW, IGU32 height=kH, IGU32 stride=kStride)
{
    IGGtPresentTarget target={};
    const IGU64 extent=(IGU64)(height-1u)*stride+(IGU64)width*4u;
    // A GGTT with room for the plane at a base far from the pool's run.
    const IGU32 verdict=igGtScanoutPlanMap(0x01000000u,extent,0x100000u,0x800u,32u,&target.plan);
    checkTrue(verdict==IG_GTSCAN_PLAN_OK,"fixture scanout plan composes");
    target.width=width; target.height=height; target.strideBytes=stride; target.bytesPerPixel=4u;
    return target;
}

IGGtPresentBackPlan makeBack(IGU32 width=kW, IGU32 height=kH, IGU32 stride=kStride)
{
    IGGtPresentBackPlan back={};
    checkTrue(igGtPresentPlanBackbuffer(width,height,stride,4u,&back)==IG_GTPR_PLAN_OK,
              "fixture back-buffer plan composes");
    return back;
}

// A simulated private PPGTT: two windows of bytes plus the fence page.
struct Machine {
    std::vector<unsigned char> scanout, back;
    IGU32 scanBase, backBase;
    IGU32 fenceValue=0u;
    bool fenceStored=false;
    bool faulted=false;

    Machine(const IGGtPresentTarget &target, const IGGtPresentBackPlan &plan)
        : scanout(target.plan.mappedBytes), back(plan.mappedBytes),
          scanBase(target.plan.gpuBase), backBase(plan.gpuBase)
    {
        for (size_t i=0;i<scanout.size();++i) scanout[i]=(unsigned char)(i*7u+3u);
        for (size_t i=0;i<back.size();++i) back[i]=(unsigned char)(i*13u+5u);
    }

    unsigned char *resolve(IGU64 address, IGU64 bytes)
    {
        if (address>=scanBase && address+bytes<=(IGU64)scanBase+scanout.size())
            return scanout.data()+(address-scanBase);
        if (address>=backBase && address+bytes<=(IGU64)backBase+back.size())
            return back.data()+(address-backBase);
        faulted=true;
        return nullptr;
    }

    // Literal decode of the 16-dword batch IntelGtPresent.hpp promises.
    bool decodeAndRun(const IGU32 *b)
    {
        // DW0: client 2 (bits 31:29), opcode 0x53 (28:22), alpha+rgb write
        // enables (21:20), length 8 = 10 dwords - 2.
        if (b[0]!=((2u<<29)|(0x53u<<22)|(3u<<20)|8u)) return false;
        // DW1 (BR13): ROP 0xCC (23:16), depth 3 = 32 bpp (25:24), dst pitch.
        if ((b[1]&0xFFFF0000u)!=((3u<<24)|(0xCCu<<16))) return false;
        const IGU32 dstPitch=b[1]&0xFFFFu;
        const IGU32 x1=b[2]&0xFFFFu, y1=b[2]>>16;
        const IGU32 x2=b[3]&0xFFFFu, y2=b[3]>>16;
        const IGU64 dstBase=((IGU64)b[5]<<32)|b[4];
        const IGU32 sx=b[6]&0xFFFFu, sy=b[6]>>16;
        const IGU32 srcPitch=b[7];
        const IGU64 srcBase=((IGU64)b[9]<<32)|b[8];
        if (x2<=x1 || y2<=y1) return false;
        const IGU32 w=x2-x1, h=y2-y1;
        // The documented overlap behaviour: as if the source rectangle were
        // read completely before the destination is written.
        std::vector<unsigned char> rows((size_t)w*4u*h);
        for (IGU32 row=0;row<h;++row) {
            const unsigned char *src=resolve(srcBase+(IGU64)(sy+row)*srcPitch+(IGU64)sx*4u,(IGU64)w*4u);
            if (!src) return false;
            std::memcpy(rows.data()+(size_t)row*w*4u,src,(size_t)w*4u);
        }
        for (IGU32 row=0;row<h;++row) {
            unsigned char *dst=resolve(dstBase+(IGU64)(y1+row)*dstPitch+(IGU64)x1*4u,(IGU64)w*4u);
            if (!dst) return false;
            std::memcpy(dst,rows.data()+(size_t)row*w*4u,(size_t)w*4u);
        }
        // DW10..13: MI_FLUSH_DW, 4 dwords, post-sync dword store, PPGTT.
        if (b[10]!=((0x26u<<23)|(1u<<14)|2u)) return false;
        if (b[11]!=kFence || b[12]!=0u) return false;
        fenceValue=b[13]; fenceStored=true;
        // DW14: MI_BATCH_BUFFER_END. DW15: MI_NOOP.
        return b[14]==(0x0Au<<23) && b[15]==0u;
    }
};

std::vector<unsigned char> expectCopy(const std::vector<unsigned char> &dstImage,
                                      const std::vector<unsigned char> &srcImage,
                                      IGU32 stride, IGU32 sx, IGU32 sy,
                                      IGU32 dx, IGU32 dy, IGU32 w, IGU32 h)
{
    std::vector<unsigned char> out=dstImage;
    for (IGU32 row=0;row<h;++row)
        std::memcpy(out.data()+(size_t)(dy+row)*stride+(size_t)dx*4u,
                    srcImage.data()+(size_t)(sy+row)*stride+(size_t)sx*4u,(size_t)w*4u);
    return out;
}

void windowConstants()
{
    checkTrue(IG_GTPR_GPU_BASE_0x4200000==0x04200000u,"back-buffer GPU base");
    checkTrue(IG_GTPR_GPU_BASE_0x4200000==IG_GTSCAN_GPU_BASE_0x200000+IG_GTSCAN_WINDOW_BYTES_0x4000000,
              "back-buffer window begins at the scanout window's end");
    checkTrue(igGtPpgttPdIndex(IG_GTPR_GPU_BASE_0x4200000)==IG_GTPR_FIRST_PD_INDEX_POLICY_33,
              "GPU base decodes to pd[33]");
    checkTrue(igGtPpgttPdIndex((IGU64)IG_GTPR_GPU_BASE_0x4200000+IG_GTPR_WINDOW_BYTES_0x4000000-1u)==64u,
              "window's last byte decodes to pd[64]");
    checkTrue(igGtPpgttPdpIndex((IGU64)IG_GTPR_GPU_BASE_0x4200000+IG_GTPR_WINDOW_BYTES_0x4000000-1u)==0u,
              "window stays under the first PDP entry");
    checkTrue(igGtPpgttPtIndex(IG_GTPR_GPU_BASE_0x4200000)==0u,"window starts on a table boundary");
}

void backPlan()
{
    IGGtPresentBackPlan plan={};
    checkTrue(igGtPresentPlanBackbuffer(kW,kH,kStride,4u,&plan)==IG_GTPR_PLAN_OK,"1080p plan");
    checkTrue(plan.pageCount==2025u,"1080p needs 2025 pages");
    checkTrue(plan.ptCount==4u,"2025 pages need four page tables");
    checkTrue(plan.mappedBytes==2025u*4096u,"mapped bytes are whole pages");
    checkTrue(plan.usedBytes==(kH-1u)*kStride+kW*4u,"used bytes end at the last visible pixel");
    checkTrue(plan.firstPdIndex==33u && plan.gpuBase==0x04200000u,"window identity is fixed");
    checkTrue(plan.width==kW && plan.height==kH && plan.strideBytes==kStride,"geometry carried");
    checkTrue(igGtPresentBackPlanOk(&plan),"a produced plan validates");

    checkTrue(igGtPresentPlanBackbuffer(1u,1u,4u,4u,&plan)==IG_GTPR_PLAN_OK && plan.pageCount==1u && plan.ptCount==1u,
              "smallest plan is one page, one table");
    checkTrue(igGtPresentPlanBackbuffer(512u,512u,2048u*2u,4u,&plan)==IG_GTPR_PLAN_OK && plan.pageCount==512u && plan.ptCount==1u,
              "exactly 512 pages fit one table");
    checkTrue(igGtPresentPlanBackbuffer(512u,513u,4096u,4u,&plan)==IG_GTPR_PLAN_OK && plan.pageCount==513u && plan.ptCount==2u,
              "513 pages need a second table");
    checkTrue(igGtPresentPlanBackbuffer(4096u,4096u,16384u,4u,&plan)==IG_GTPR_PLAN_OK && plan.pageCount==16384u && plan.ptCount==32u,
              "the window's exact capacity is accepted");
    checkTrue(igGtPresentPlanBackbuffer(4096u,4097u,16384u,4u,&plan)==IG_GTPR_PLAN_TOO_LARGE,
              "one row past the window is refused");

    IGGtPresentBackPlan untouched={}; untouched.pageCount=0xdeadu;
    checkTrue(igGtPresentPlanBackbuffer(kW,kH,kStride,4u,nullptr)==IG_GTPR_PLAN_NULL_OUT,"null out");
    checkTrue(igGtPresentPlanBackbuffer(kW,kH,kStride,3u,&untouched)==IG_GTPR_PLAN_BAD_FORMAT,"24 bpp refused");
    checkTrue(igGtPresentPlanBackbuffer(kW,kH,kStride,8u,&untouched)==IG_GTPR_PLAN_BAD_FORMAT,"64 bpp refused");
    checkTrue(igGtPresentPlanBackbuffer(0u,kH,kStride,4u,&untouched)==IG_GTPR_PLAN_BAD_SIZE,"zero width");
    checkTrue(igGtPresentPlanBackbuffer(kW,0u,kStride,4u,&untouched)==IG_GTPR_PLAN_BAD_SIZE,"zero height");
    checkTrue(igGtPresentPlanBackbuffer(16385u,1u,32764u,4u,&untouched)==IG_GTPR_PLAN_BAD_SIZE,"width past BLT extent");
    checkTrue(igGtPresentPlanBackbuffer(1u,16385u,4u,4u,&untouched)==IG_GTPR_PLAN_BAD_SIZE,"height past BLT extent");
    checkTrue(igGtPresentPlanBackbuffer(kW,kH,0u,4u,&untouched)==IG_GTPR_PLAN_BAD_PITCH,"zero pitch");
    checkTrue(igGtPresentPlanBackbuffer(kW,kH,kStride-4u,4u,&untouched)==IG_GTPR_PLAN_BAD_PITCH,"pitch narrower than a row");
    checkTrue(igGtPresentPlanBackbuffer(kW,kH,kStride+2u,4u,&untouched)==IG_GTPR_PLAN_BAD_PITCH,"pitch not dword aligned");
    checkTrue(igGtPresentPlanBackbuffer(4u,4u,32768u,4u,&untouched)==IG_GTPR_PLAN_BAD_PITCH,"pitch past the signed field");
    checkTrue(untouched.pageCount==0xdeadu,"every refusal leaves the output untouched");

    // A hand-assembled or corrupted plan is refused by the validator.
    plan=makeBack();
    for (int field=0; field<9; ++field) {
        IGGtPresentBackPlan bad=plan;
        switch (field) {
        case 0: bad.firstPdIndex=1u; break;        // would alias the scanout window
        case 1: bad.ptCount+=1u; break;
        case 2: bad.pageCount-=1u; break;
        case 3: bad.gpuBase=IG_GTSCAN_GPU_BASE_0x200000; break;
        case 4: bad.mappedBytes+=4096u; break;
        case 5: bad.usedBytes+=4u; break;
        case 6: bad.width+=1u; break;
        case 7: bad.height+=1u; break;
        case 8: bad.strideBytes+=4u; break;
        }
        checkTrue(!igGtPresentBackPlanOk(&bad),"a plan altered in one field is refused");
    }
    checkTrue(!igGtPresentBackPlanOk(nullptr),"null plan refused");
    IGGtPresentBackPlan zero={};
    checkTrue(!igGtPresentBackPlanOk(&zero),"zeroed plan refused");

    for (IGU32 v=0; v<IG_GTPR_PLAN_LIMIT; ++v)
        checkTrue(std::strcmp(igGtPresentPlanVerdictName(v),"unknown")!=0,"every plan verdict is named");
    checkTrue(std::strcmp(igGtPresentPlanVerdictName(IG_GTPR_PLAN_LIMIT),"unknown")==0,"one past the plan family is unknown");
    for (IGU32 v=0; v<IG_GTPR_MAP_LIMIT; ++v)
        checkTrue(std::strcmp(igGtPresentMapVerdictName(v),"unknown")!=0,"every map verdict is named");
    checkTrue(std::strcmp(igGtPresentMapVerdictName(IG_GTPR_MAP_LIMIT),"unknown")==0,"one past the map family is unknown");
    for (IGU32 v=0; v<IG_GTPR_OP_LIMIT; ++v)
        checkTrue(std::strcmp(igGtPresentOpVerdictName(v),"unknown")!=0,"every op verdict is named");
    checkTrue(std::strcmp(igGtPresentOpVerdictName(IG_GTPR_OP_LIMIT),"unknown")==0,"one past the op family is unknown");
    checkTrue(igGtPresentOpComposed(IG_GTPR_OP_OK),"OK is composed");
    for (IGU32 v=0; v<IG_GTPR_OP_LIMIT; ++v)
        if (v!=IG_GTPR_OP_OK) checkTrue(!igGtPresentOpComposed(v),"only OK is composed");
}

void flattenAndLeaves()
{
    const IGU32 pat=3u;
    std::vector<IGU64> pages(2025u,0ull);
    // Three segments of unequal length, deliberately not address-ordered.
    const IGGtPresentSegment segs[3]={
        {0x0000000140000000ull,1000ull*4096ull},
        {0x0000000090000000ull,25ull*4096ull},
        {0x0000000200000000ull,1000ull*4096ull}};
    checkTrue(igGtPresentFlattenSegments(segs,3u,2025u,pages.data(),2025u)==IG_GTPR_MAP_OK,"three segments flatten");
    checkTrue(pages[0]==0x140000000ull && pages[999]==0x140000000ull+999ull*4096ull,"first segment in order");
    checkTrue(pages[1000]==0x90000000ull && pages[1024]==0x90000000ull+24ull*4096ull,"second segment follows");
    checkTrue(pages[1025]==0x200000000ull && pages[2024]==0x200000000ull+999ull*4096ull,"third segment last");

    std::vector<IGU64> guard(2025u,0x1111ull);
    checkTrue(igGtPresentFlattenSegments(nullptr,3u,2025u,guard.data(),2025u)==IG_GTPR_MAP_NULL_INPUT,"null segments");
    checkTrue(igGtPresentFlattenSegments(segs,3u,2025u,nullptr,2025u)==IG_GTPR_MAP_NULL_INPUT,"null output");
    checkTrue(igGtPresentFlattenSegments(segs,0u,2025u,guard.data(),2025u)==IG_GTPR_MAP_BAD_COUNT,"no segments");
    checkTrue(igGtPresentFlattenSegments(segs,3u,0u,guard.data(),2025u)==IG_GTPR_MAP_BAD_COUNT,"no pages");
    checkTrue(igGtPresentFlattenSegments(segs,3u,16385u,guard.data(),16385u)==IG_GTPR_MAP_BAD_COUNT,"past the window");
    checkTrue(igGtPresentFlattenSegments(segs,3u,2u,guard.data(),2025u)==IG_GTPR_MAP_BAD_COUNT,"more segments than pages");
    checkTrue(igGtPresentFlattenSegments(segs,3u,2025u,guard.data(),2024u)==IG_GTPR_MAP_OUTPUT_TOO_SMALL,"short output");
    checkTrue(igGtPresentFlattenSegments(segs,3u,2026u,guard.data(),2026u)==IG_GTPR_MAP_PAGE_COUNT_MISMATCH,"too few pages");
    checkTrue(igGtPresentFlattenSegments(segs,3u,2024u,guard.data(),2025u)==IG_GTPR_MAP_PAGE_COUNT_MISMATCH,"too many pages");
    IGGtPresentSegment bad[3]={segs[0],segs[1],segs[2]};
    bad[1].address+=8u;
    checkTrue(igGtPresentFlattenSegments(bad,3u,2025u,guard.data(),2025u)==IG_GTPR_MAP_BAD_SEGMENT,"unaligned address");
    bad[1]=segs[1]; bad[1].length+=8u;
    checkTrue(igGtPresentFlattenSegments(bad,3u,2025u,guard.data(),2025u)==IG_GTPR_MAP_BAD_SEGMENT,"unaligned length");
    bad[1]=segs[1]; bad[1].length=0ull;
    checkTrue(igGtPresentFlattenSegments(bad,3u,2025u,guard.data(),2025u)==IG_GTPR_MAP_BAD_SEGMENT,"empty segment");
    bad[1]=segs[1]; bad[1].address=0ull;
    checkTrue(igGtPresentFlattenSegments(bad,3u,2025u,guard.data(),2025u)==IG_GTPR_MAP_BAD_ADDRESS,"zero address");
    bad[1]=segs[1]; bad[1].address=0x0000400000000000ull;
    checkTrue(igGtPresentFlattenSegments(bad,3u,2025u,guard.data(),2025u)==IG_GTPR_MAP_BAD_ADDRESS,"address past 46 bits");
    bad[1]=segs[1]; bad[1].address=0x00003FFFFFFFF000ull;
    checkTrue(igGtPresentFlattenSegments(bad,3u,2025u,guard.data(),2025u)==IG_GTPR_MAP_BAD_ADDRESS,"segment tail past 46 bits");
    bool guardIntact=true;
    for (IGU64 value : guard) if (value!=0x1111ull) guardIntact=false;
    checkTrue(guardIntact,"every flatten refusal leaves the output untouched");

    std::vector<IGU64> leaves(2048u,0x2222ull);
    checkTrue(igGtPresentBuildLeaves(pages.data(),2025u,pat,leaves.data(),2048u)==IG_GTPR_MAP_OK,"leaves build");
    bool leavesMatch=true;
    for (IGU32 i=0;i<2025u;++i)
        if (leaves[i]!=igGtPpgttLeafEntry(pages[i],pat)) leavesMatch=false;
    checkTrue(leavesMatch,"leaf i is the encoder's entry for page i");
    checkTrue((leaves[0]&IG_GTPG_ENTRY_PRESENT_I915_0x1)!=0ull && (leaves[0]&IG_GTPG_ENTRY_RW_I915_0x2)!=0ull,
              "leaves are present and writable");
    checkTrue((leaves[0]&IG_GTPG_DMA_ADDR_MASK_POLICY_46)==pages[0],"leaf carries the page address");
    checkTrue(leaves[2025]==0x2222ull,"nothing past pageCount is written");

    std::vector<IGU64> guard2(2048u,0x3333ull);
    checkTrue(igGtPresentBuildLeaves(nullptr,2025u,pat,guard2.data(),2048u)==IG_GTPR_MAP_NULL_INPUT,"null pages");
    checkTrue(igGtPresentBuildLeaves(pages.data(),2025u,pat,nullptr,2048u)==IG_GTPR_MAP_NULL_INPUT,"null leaves");
    checkTrue(igGtPresentBuildLeaves(pages.data(),0u,pat,guard2.data(),2048u)==IG_GTPR_MAP_BAD_COUNT,"zero pages");
    checkTrue(igGtPresentBuildLeaves(pages.data(),16385u,pat,guard2.data(),2048u)==IG_GTPR_MAP_BAD_COUNT,"past the window");
    checkTrue(igGtPresentBuildLeaves(pages.data(),2025u,pat,guard2.data(),2024u)==IG_GTPR_MAP_OUTPUT_TOO_SMALL,"short leaves");
    checkTrue(igGtPresentBuildLeaves(pages.data(),2025u,8u,guard2.data(),2048u)==IG_GTPR_MAP_BAD_PAT,"PAT index 8 refused");
    std::vector<IGU64> poisoned=pages;
    poisoned[2024]=0ull;
    checkTrue(igGtPresentBuildLeaves(poisoned.data(),2025u,pat,guard2.data(),2048u)==IG_GTPR_MAP_BAD_ADDRESS,"a zero page in the LAST slot is refused");
    poisoned=pages; poisoned[7]|=0x10ull;
    checkTrue(igGtPresentBuildLeaves(poisoned.data(),2025u,pat,guard2.data(),2048u)==IG_GTPR_MAP_BAD_ADDRESS,"an unaligned page is refused");
    bool guard2Intact=true;
    for (IGU64 value : guard2) if (value!=0x3333ull) guard2Intact=false;
    checkTrue(guard2Intact,"every leaf refusal leaves the output untouched");

    const IGGtPresentBackPlan plan=makeBack();
    IGU64 pd[32]; for (IGU64 &entry : pd) entry=0x4444ull;
    checkTrue(igGtPresentBuildPdEntries(&plan,0x0000000123456000ull,pd,32u)==IG_GTPR_MAP_OK,"PD entries build");
    for (IGU32 k=0;k<plan.ptCount;++k)
        checkTrue(pd[k]==igGtPpgttTableEntry(0x123456000ull+(IGU64)k*4096u),"PD entry k names table k");
    checkTrue(pd[plan.ptCount]==0x4444ull,"nothing past ptCount is written");
    IGU64 pdGuard[32]; for (IGU64 &entry : pdGuard) entry=0x5555ull;
    checkTrue(igGtPresentBuildPdEntries(nullptr,0x123456000ull,pdGuard,32u)==IG_GTPR_MAP_NULL_INPUT,"null plan");
    checkTrue(igGtPresentBuildPdEntries(&plan,0x123456000ull,nullptr,32u)==IG_GTPR_MAP_NULL_INPUT,"null entries");
    checkTrue(igGtPresentBuildPdEntries(&plan,0x123456000ull,pdGuard,plan.ptCount-1u)==IG_GTPR_MAP_OUTPUT_TOO_SMALL,"short entries");
    checkTrue(igGtPresentBuildPdEntries(&plan,0ull,pdGuard,32u)==IG_GTPR_MAP_BAD_ADDRESS,"zero table base");
    checkTrue(igGtPresentBuildPdEntries(&plan,0x123456800ull,pdGuard,32u)==IG_GTPR_MAP_BAD_ADDRESS,"unaligned table base");
    checkTrue(igGtPresentBuildPdEntries(&plan,0x00003FFFFFFFF000ull,pdGuard,32u)==IG_GTPR_MAP_BAD_ADDRESS,"last table past 46 bits");
    IGGtPresentBackPlan badPlan=plan; badPlan.ptCount=33u;
    checkTrue(igGtPresentBuildPdEntries(&badPlan,0x123456000ull,pdGuard,64u)==IG_GTPR_MAP_BAD_PLAN,"altered plan refused");
    bool pdGuardIntact=true;
    for (IGU64 entry : pdGuard) if (entry!=0x5555ull) pdGuardIntact=false;
    checkTrue(pdGuardIntact,"every PD refusal leaves the output untouched");
}

void tailMatchesTheProvenEncoder()
{
    // gtEncodeCopy32() is the batch stage 3's self-test submits. The present
    // tail must be that tail, dword for dword.
    IGU32 proven[16]={};
    const GTBlitSurface32 src={0x40000u,0x10000u,256u}, dst={0x50000u,0x10000u,256u};
    checkTrue(gtEncodeCopy32(proven,16,src,dst,32u,32u,kFence,0x1234u),"reference encoder composes");
    IGU32 mine[16]={};
    const IGGtPresentTarget target=makeTarget();
    checkTrue(igGtPresentEncodeScroll32(mine,16u,&target,0u,0u,8u,8u,32u,32u,kFence,0x1234u)==IG_GTPR_OP_OK,
              "scroll composes");
    for (int i=10;i<16;++i) checkTrue(mine[i]==proven[i],"fence/end tail equals gtEncodeCopy32's");
}

void scroll()
{
    const IGGtPresentTarget target=makeTarget();
    const IGGtPresentBackPlan back=makeBack();
    struct Case { IGU32 sx,sy,dx,dy,w,h; bool overlaps; const char *what; };
    const Case cases[]={
        {0u,0u,960u,540u,960u,540u,false,"disjoint quadrant move"},
        {0u,16u,0u,0u,kW,kH-16u,true,"scroll up by 16 rows (overlapping)"},
        {0u,0u,0u,16u,kW,kH-16u,true,"scroll down by 16 rows (overlapping)"},
        {8u,0u,0u,0u,kW-8u,kH,true,"scroll left by 8 pixels (overlapping)"},
        {0u,0u,8u,0u,kW-8u,kH,true,"scroll right by 8 pixels (overlapping)"},
        {100u,100u,101u,101u,300u,200u,true,"diagonal one-pixel move"},
        {0u,0u,kW-1u,kH-1u,1u,1u,false,"single pixel to the last pixel"},
        {0u,0u,100u,0u,100u,kH,false,"edge-adjacent columns do not overlap"},
    };
    for (const Case &c : cases) {
        Machine machine(target,back);
        const auto before=machine.scanout;
        const auto backBefore=machine.back;
        IGU32 batch[16]; for (IGU32 &word : batch) word=0xdeadbeefu;
        const IGU32 verdict=igGtPresentEncodeScroll32(batch,16u,&target,c.sx,c.sy,c.dx,c.dy,c.w,c.h,kFence,77u);
        checkTrue(verdict==IG_GTPR_OP_OK,c.what);
        checkTrue(machine.decodeAndRun(batch),"scroll batch decodes and executes");
        checkTrue(!machine.faulted,"scroll touches only mapped bytes");
        checkTrue(machine.scanout==expectCopy(before,before,kStride,c.sx,c.sy,c.dx,c.dy,c.w,c.h),
                  "scanout equals the snapshot-copy model");
        checkTrue(machine.back==backBefore,"a scroll never touches the back buffer");
        checkTrue(machine.fenceStored && machine.fenceValue==77u,"fence stores the sequence");
        checkTrue(igGtPresentScrollOverlaps(c.sx,c.sy,c.dx,c.dy,c.w,c.h)==c.overlaps,"overlap classification");
        // Same surface on both sides, page-aligned base, real coordinates.
        checkTrue(batch[4]==target.plan.gpuBase && batch[8]==target.plan.gpuBase && batch[5]==0u && batch[9]==0u,
                  "source and destination name the one scanout base");
        checkTrue((batch[4]&4095u)==0u,"the base is page aligned, not rebased to the rectangle");
    }

    IGU32 guard[16]; for (IGU32 &word : guard) word=0xa5a5a5a5u;
    auto untouched=[&guard]{ for (IGU32 word : guard) if (word!=0xa5a5a5a5u) return false; return true; };
    checkTrue(igGtPresentEncodeScroll32(guard,16u,&target,5u,5u,5u,5u,10u,10u,kFence,1u)==IG_GTPR_OP_NOTHING_TO_DO,
              "zero displacement composes nothing");
    checkTrue(igGtPresentEncodeScroll32(nullptr,16u,&target,0u,0u,1u,1u,10u,10u,kFence,1u)==IG_GTPR_OP_NULL_INPUT,"null batch");
    checkTrue(igGtPresentEncodeScroll32(guard,16u,nullptr,0u,0u,1u,1u,10u,10u,kFence,1u)==IG_GTPR_OP_NULL_INPUT,"null target");
    checkTrue(igGtPresentEncodeScroll32(guard,15u,&target,0u,0u,1u,1u,10u,10u,kFence,1u)==IG_GTPR_OP_NULL_INPUT,"short batch");
    checkTrue(igGtPresentEncodeScroll32(guard,16u,&target,0u,0u,1u,1u,0u,10u,kFence,1u)==IG_GTPR_OP_BAD_SIZE,"zero width");
    checkTrue(igGtPresentEncodeScroll32(guard,16u,&target,0u,0u,1u,1u,10u,0u,kFence,1u)==IG_GTPR_OP_BAD_SIZE,"zero height");
    checkTrue(igGtPresentEncodeScroll32(guard,16u,&target,0u,0u,1u,0u,kW+1u,10u,kFence,1u)==IG_GTPR_OP_BAD_SIZE,"wider than the plane");
    checkTrue(igGtPresentEncodeScroll32(guard,16u,&target,kW-9u,0u,0u,0u,10u,10u,kFence,1u)==IG_GTPR_OP_OUTSIDE_PLANE,"source leaves the right edge");
    checkTrue(igGtPresentEncodeScroll32(guard,16u,&target,0u,kH-9u,0u,0u,10u,10u,kFence,1u)==IG_GTPR_OP_OUTSIDE_PLANE,"source leaves the bottom edge");
    checkTrue(igGtPresentEncodeScroll32(guard,16u,&target,0u,0u,kW-9u,0u,10u,10u,kFence,1u)==IG_GTPR_OP_OUTSIDE_PLANE,"destination leaves the right edge");
    checkTrue(igGtPresentEncodeScroll32(guard,16u,&target,0u,0u,0u,kH-9u,10u,10u,kFence,1u)==IG_GTPR_OP_OUTSIDE_PLANE,"destination leaves the bottom edge");
    checkTrue(igGtPresentEncodeScroll32(guard,16u,&target,0xFFFFFFF0u,0u,0u,0u,32u,10u,kFence,1u)==IG_GTPR_OP_OUTSIDE_PLANE,"x + width cannot wrap");
    checkTrue(igGtPresentEncodeScroll32(guard,16u,&target,0u,0u,1u,1u,10u,10u,kFence,0u)==IG_GTPR_OP_BAD_FENCE,"zero sequence");
    checkTrue(igGtPresentEncodeScroll32(guard,16u,&target,0u,0u,1u,1u,10u,10u,kFence+4u,1u)==IG_GTPR_OP_BAD_FENCE,"unaligned fence");
    checkTrue(igGtPresentEncodeScroll32(guard,16u,&target,0u,0u,1u,1u,10u,10u,target.plan.gpuBase,1u)==IG_GTPR_OP_BAD_FENCE,"fence inside the scanout window");
    checkTrue(igGtPresentEncodeScroll32(guard,16u,&target,0u,0u,1u,1u,10u,10u,IG_GTPR_GPU_BASE_0x4200000,1u)==IG_GTPR_OP_BAD_FENCE,"fence inside the back-buffer window");

    for (int field=0; field<7; ++field) {
        IGGtPresentTarget bad=target;
        switch (field) {
        case 0: bad.plan.gpuBase=0x00400000u; break;
        case 1: bad.plan.pageCount=0u; break;
        case 2: bad.plan.mappedBytes-=4096u; break;
        case 3: bad.bytesPerPixel=8u; break;
        case 4: bad.strideBytes=kStride-4u; break;
        case 5: bad.height=kH+1u; break;        // visible plane now exceeds the extent
        case 6: bad.width=0u; break;
        }
        checkTrue(igGtPresentEncodeScroll32(guard,16u,&bad,0u,0u,1u,1u,10u,10u,kFence,1u)==IG_GTPR_OP_BAD_TARGET,
                  "a target altered in one field is refused");
    }
    checkTrue(untouched(),"every scroll refusal leaves the batch untouched");
}

void flush()
{
    const IGGtPresentTarget target=makeTarget();
    const IGGtPresentBackPlan back=makeBack();
    struct Rect { IGU32 x,y,w,h; const char *what; };
    const Rect rects[]={
        {0u,0u,kW,kH,"full-screen flush"},
        {0u,0u,1u,1u,"first pixel"},
        {kW-1u,kH-1u,1u,1u,"last pixel"},
        {123u,456u,789u,321u,"interior damage rectangle"},
        {0u,kH-1u,kW,1u,"last row"},
        {kW-1u,0u,1u,kH,"last column"},
    };
    for (const Rect &r : rects) {
        Machine machine(target,back);
        const auto before=machine.scanout;
        const auto backBefore=machine.back;
        IGU32 batch[16]={};
        checkTrue(igGtPresentEncodeFlush32(batch,16u,&back,&target,r.x,r.y,r.w,r.h,kFence,9u)==IG_GTPR_OP_OK,r.what);
        checkTrue(machine.decodeAndRun(batch),"flush batch decodes and executes");
        checkTrue(!machine.faulted,"flush touches only mapped bytes");
        checkTrue(machine.scanout==expectCopy(before,backBefore,kStride,r.x,r.y,r.x,r.y,r.w,r.h),
                  "scanout rectangle equals the back buffer's");
        checkTrue(machine.back==backBefore,"a flush never writes the back buffer");
        checkTrue(batch[4]==target.plan.gpuBase && batch[8]==back.gpuBase,"destination is the scanout, source is the back buffer");
        checkTrue(batch[2]==batch[6],"source and destination origins are the same pixel");
        IGU32 offset=0u, bytes=0u;
        checkTrue(igGtPresentFlushByteRange(&back,r.x,r.y,r.w,r.h,&offset,&bytes),"flush byte range computed");
        checkTrue(offset==r.y*kStride+r.x*4u && bytes==(r.h-1u)*kStride+r.w*4u,"byte range covers first to last pixel");
        checkTrue((IGU64)offset+bytes<=back.usedBytes,"byte range stays inside the visible back buffer");
    }

    IGU32 guard[16]; for (IGU32 &word : guard) word=0x5a5a5a5au;
    checkTrue(igGtPresentEncodeFlush32(nullptr,16u,&back,&target,0u,0u,1u,1u,kFence,1u)==IG_GTPR_OP_NULL_INPUT,"null batch");
    checkTrue(igGtPresentEncodeFlush32(guard,16u,nullptr,&target,0u,0u,1u,1u,kFence,1u)==IG_GTPR_OP_NULL_INPUT,"null back plan");
    checkTrue(igGtPresentEncodeFlush32(guard,16u,&back,nullptr,0u,0u,1u,1u,kFence,1u)==IG_GTPR_OP_NULL_INPUT,"null target");
    checkTrue(igGtPresentEncodeFlush32(guard,15u,&back,&target,0u,0u,1u,1u,kFence,1u)==IG_GTPR_OP_NULL_INPUT,"short batch");
    checkTrue(igGtPresentEncodeFlush32(guard,16u,&back,&target,0u,0u,0u,1u,kFence,1u)==IG_GTPR_OP_BAD_SIZE,"zero width");
    checkTrue(igGtPresentEncodeFlush32(guard,16u,&back,&target,0u,0u,1u,0u,kFence,1u)==IG_GTPR_OP_BAD_SIZE,"zero height");
    checkTrue(igGtPresentEncodeFlush32(guard,16u,&back,&target,1u,0u,kW,1u,kFence,1u)==IG_GTPR_OP_OUTSIDE_PLANE,"past the right edge");
    checkTrue(igGtPresentEncodeFlush32(guard,16u,&back,&target,0u,1u,1u,kH,kFence,1u)==IG_GTPR_OP_OUTSIDE_PLANE,"past the bottom edge");
    checkTrue(igGtPresentEncodeFlush32(guard,16u,&back,&target,0u,0u,1u,1u,kFence,0u)==IG_GTPR_OP_BAD_FENCE,"zero sequence");
    IGGtPresentBackPlan badBack=back; badBack.gpuBase=target.plan.gpuBase;
    checkTrue(igGtPresentEncodeFlush32(guard,16u,&badBack,&target,0u,0u,1u,1u,kFence,1u)==IG_GTPR_OP_BAD_BACK_PLAN,
              "a back plan aliasing the scanout window is refused");
    IGGtPresentTarget badTarget=target; badTarget.plan.gpuBase=back.gpuBase;
    checkTrue(igGtPresentEncodeFlush32(guard,16u,&back,&badTarget,0u,0u,1u,1u,kFence,1u)==IG_GTPR_OP_BAD_TARGET,
              "a target aliasing the back-buffer window is refused");

    // The plane was replaced by one of another shape after the back buffer was
    // allocated: every dimension is checked, each alone.
    const IGGtPresentBackPlan narrower=makeBack(kW-4u,kH,kStride);
    checkTrue(igGtPresentEncodeFlush32(guard,16u,&narrower,&target,0u,0u,1u,1u,kFence,1u)==IG_GTPR_OP_GEOMETRY_MISMATCH,"width mismatch");
    const IGGtPresentBackPlan shorter=makeBack(kW,kH-1u,kStride);
    checkTrue(igGtPresentEncodeFlush32(guard,16u,&shorter,&target,0u,0u,1u,1u,kFence,1u)==IG_GTPR_OP_GEOMETRY_MISMATCH,"height mismatch");
    const IGGtPresentBackPlan wider=makeBack(kW,kH,kStride+64u);
    checkTrue(igGtPresentEncodeFlush32(guard,16u,&wider,&target,0u,0u,1u,1u,kFence,1u)==IG_GTPR_OP_GEOMETRY_MISMATCH,"stride mismatch");
    bool intact=true;
    for (IGU32 word : guard) if (word!=0x5a5a5a5au) intact=false;
    checkTrue(intact,"every flush refusal leaves the batch untouched");

    IGU32 offset=0x77u, bytes=0x88u;
    checkTrue(!igGtPresentFlushByteRange(&back,0u,0u,0u,1u,&offset,&bytes),"empty range refused");
    checkTrue(!igGtPresentFlushByteRange(&back,1u,0u,kW,1u,&offset,&bytes),"range past the right edge refused");
    checkTrue(!igGtPresentFlushByteRange(&back,0u,1u,1u,kH,&offset,&bytes),"range past the bottom edge refused");
    checkTrue(!igGtPresentFlushByteRange(nullptr,0u,0u,1u,1u,&offset,&bytes),"null plan refused");
    checkTrue(!igGtPresentFlushByteRange(&back,0u,0u,1u,1u,nullptr,&bytes),"null offset refused");
    checkTrue(!igGtPresentFlushByteRange(&back,0u,0u,1u,1u,&offset,nullptr),"null bytes refused");
    checkTrue(offset==0x77u && bytes==0x88u,"range refusals leave the outputs untouched");
}

void oddGeometry()
{
    // A stride wider than the visible row (the common case when firmware
    // rounds the pitch) must not leak into the padding or shear.
    const IGU32 w=1366u, h=768u, stride=5632u; // 1408 pixels of pitch
    const IGGtPresentTarget target=makeTarget(w,h,stride);
    const IGGtPresentBackPlan back=makeBack(w,h,stride);
    Machine machine(target,back);
    const auto before=machine.scanout;
    const auto backBefore=machine.back;
    IGU32 batch[16]={};
    checkTrue(igGtPresentEncodeFlush32(batch,16u,&back,&target,0u,0u,w,h,kFence,3u)==IG_GTPR_OP_OK,"padded-stride flush composes");
    checkTrue(machine.decodeAndRun(batch) && !machine.faulted,"padded-stride flush executes");
    checkTrue(machine.scanout==expectCopy(before,backBefore,stride,0u,0u,0u,0u,w,h),"row padding is left alone");
    checkTrue((batch[1]&0xFFFFu)==stride && batch[7]==stride,"both pitches are the padded stride");
    checkTrue(igGtPresentEncodeFlush32(batch,16u,&back,&target,w,0u,1u,1u,kFence,3u)==IG_GTPR_OP_OUTSIDE_PLANE,
              "a pixel in the row padding is outside the plane");
}
}

int main()
{
    windowConstants();
    backPlan();
    flattenAndLeaves();
    tailMatchesTheProvenEncoder();
    scroll();
    flush();
    oddGeometry();
    std::printf("\n%d checks, %d failures\n",checks,failures);
    return failures ? 1 : 0;
}
