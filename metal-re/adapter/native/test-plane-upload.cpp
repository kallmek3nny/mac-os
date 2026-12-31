// SPDX-License-Identifier: MIT
#include "IntelGtPlaneUpload.hpp"
#include <array>
#include <cassert>
#include <cstdio>

int main() {
    using namespace IntelGtPlaneUpload;
    std::array<unsigned char,203> dst{};
    std::array<unsigned char,41> src{};
    for (size_t i=0;i<src.size();++i) src[i]=static_cast<unsigned char>(i+1);
    Plane planes[]={{7,24,8,4,2},{157,30,4,2,4}};
    auto write=[&](size_t p,Rect r,size_t n,size_t pitch) {
        return writePlane(dst.data(),dst.size(),planes,p,r,src.data(),n,pitch);
    };
    assert(write(1,{1,0,3,2},29,17));
    assert(write(0,{6,2,2,2},11,7));
    for (size_t i=0;i<dst.size();++i) {
        unsigned char v=0;
        if (i>=161 && i<173) v=src[i-161];
        if (i>=191) v=src[17+i-191];
        if (i>=67 && i<71) v=src[i-67];
        if (i>=91 && i<95) v=src[7+i-91];
        assert(dst[i]==v);
    }
    const auto saved=dst;
    const Rect both{1,0,3,2};
    // Seed the backing independently of writePlane. Each active byte, gap,
    // and padding byte has a known value even if both helpers use a bad base.
    std::array<unsigned char,203> seeded{};
    for (size_t i=0;i<seeded.size();++i) seeded[i]=static_cast<unsigned char>(i^0x5a);
    const auto unchanged=seeded;
    std::array<unsigned char,41> output{};
    auto read=[&](size_t p,Rect r,size_t n,size_t stride) {
        return readPlane(seeded.data(),seeded.size(),planes,p,r,output.data(),n,stride);
    };
    output.fill(0xce);
    assert(read(1,both,29,17));
    for (size_t i=0;i<output.size();++i) {
        const auto wanted=i<12 ? seeded[161+i] : i>=17 && i<29 ? seeded[191+i-17] : 0xce;
        assert(output[i]==wanted);
    }
    output.fill(0x73);
    assert(read(0,{6,2,2,2},11,7));
    for (size_t i=0;i<output.size();++i) {
        const auto wanted=i<4 ? seeded[67+i] : i>=7 && i<11 ? seeded[91+i-7] : 0x73;
        assert(output[i]==wanted);
    }
    const auto guards=output;
    assert(!read(1,both,28,17));
    assert(!read(1,both,41,11));
    assert(!read(1,both,41,SIZE_MAX));
    assert(!read(1,both,SIZE_MAX,17));
    assert(!read(2,both,41,17));
    assert(!read(1,{2,0,3,1},41,17));
    assert(!read(1,{0,1,1,2},41,17));
    assert(!read(0,{0,SIZE_MAX,1,1},41,17));
    assert(!readPlane(seeded.data(),seeded.size(),planes,1,both,seeded.data(),41,17));
    assert(!readPlane(seeded.data(),seeded.size()-1u,planes,1,both,output.data(),41,17));
    assert(!readPlane(seeded.data(),seeded.size(),planes,1,both,nullptr,41,17));
    assert(!readPlane(nullptr,seeded.size(),planes,1,both,output.data(),41,17));
    assert(!write(1,both,SIZE_MAX,17));
    assert(!write(1,both,28,17));
    assert(!write(1,both,41,11));
    assert(!write(2,both,41,17));
    assert(!write(0,{7,0,2,1},41,17));
    assert(!write(1,{0,1,1,2},41,17));
    assert(!write(1,{0,0,0,1},41,17));
    assert(!write(1,{SIZE_MAX,0,1,1},41,17));
    assert(!write(1,both,41,SIZE_MAX));
    assert(!writePlane(dst.data(),dst.size()-1u,planes,1,both,src.data(),41,17));
    assert(!writePlane(dst.data(),dst.size(),planes,0,both,dst.data()+67,41,17));
    for (auto bad : {Plane{94,30,4,2,4},Plane{SIZE_MAX,30,4,2,4},Plane{157,SIZE_MAX,4,2,4},
                     Plane{157,30,SIZE_MAX,2,4},Plane{157,30,4,SIZE_MAX,4},Plane{157,30,4,2,0}}) {
        planes[1]=bad;
        assert(!write(1,both,41,17));
        assert(!read(1,both,41,17));
    }
    assert(saved==dst && guards==output && unchanged==seeded);
    // 8-bit NV12-style pair with distinct pitches, nonzero origins and gap.
    Plane nv12[]={{1,13,10,6,1},{103,16,5,3,2}};
    output.fill(0x81);
    assert(readPlane(seeded.data(),seeded.size(),nv12,1,{1,1,4,2},output.data(),19,11));
    for (size_t i=0;i<output.size();++i)
        assert(output[i]==(i<8 ? seeded[121+i] : i>=11 && i<19 ? seeded[137+i-11] : 0x81));
    assert(unchanged==seeded);
    std::puts("PASS two-plane upload: pitched subregions, gap, final byte, overlap, truncated and overflowing spans");
    std::puts("PASS two-plane readback: independent 8/16-bit sources, both planes, padding and failure guards");
}
