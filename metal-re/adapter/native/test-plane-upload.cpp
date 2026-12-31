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
    }
    assert(saved==dst);
    std::puts("PASS two-plane upload: pitched subregions, gap, final byte, overlap, truncated and overflowing spans");
}
