// SPDX-License-Identifier: MIT
#include "verify-glyph-rows.hpp"
#include <cassert>
#include <cstdio>
#include <vector>

int main() {
    using namespace WebGlyphRows;
    constexpr std::uint32_t white=0xffffffffu,blue=0xff074383u;
    std::vector<std::uint32_t> frame(width*height);
    assert(!check(nullptr,frame.size(),0).ok());
    assert(!check(frame.data(),frame.size()-1,0).ok());
    assert(!check(frame.data(),frame.size(),6601).ok());
    auto draw=[&](unsigned offset,unsigned skip) {
        for (unsigned y=0;y<height;++y) {
            const unsigned row=(offset+y)/line+1u,dy=(offset+y)%line;
            for (unsigned x=0;x<width;++x) {
                const bool text=(x<56u || row!=skip) && x>=28u && x<550u && x%5<2 && dy>=9u && dy<21u;
                frame[y*width+x]=text ? blue : white;
            }
        }
    };
    for (unsigned offset : {0u,1u,29u,30u,31u,255u,256u,511u,512u,513u,1024u,4199u,4200u,971u,47u,6600u}) {
        draw(offset,0);
        const auto result=check(frame.data(),frame.size(),offset);
        assert(result.ok() && result.checked==(offset%line ? 19u : 20u));
        for (unsigned i=0;i<result.checked;++i) {
            const unsigned row=(offset+line-1u)/line+1u+i;
            draw(offset,row);
            const auto failed=check(frame.data(),frame.size(),offset);
            assert(!failed.ok() && failed.missing==1 && failed.firstMissing==row);
        }
    }
    for (auto fill : {white,blue,0u}) {
        for (auto &px:frame) px=fill;
        assert(check(frame.data(),frame.size(),0).missing==20);
    }
    std::puts("PASS WebKit text rows: scrolled boundaries, omitted runs, empty and solid frames");
}
