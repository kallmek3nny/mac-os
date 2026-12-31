// SPDX-License-Identifier: MIT
#include "verify-glyph-rows.hpp"
#include <cassert>
#include <cstdio>
#include <vector>

int main() {
    using namespace WebGlyphRows;
    constexpr std::uint32_t white=0xffffffffu,blue=0xff074383u;
    std::vector<std::uint32_t> frame(width*height);
    std::vector<Span> bounds(lines*runs);
    for (unsigned row=0;row<lines;++row) for (unsigned k=0;k<runs;++k) {
        const unsigned left=65u+row%7u+64u*k;
        bounds[row*runs+k]={left,left+52u};
    }
    auto inspect=[&](unsigned offset){return check(frame.data(),frame.size(),offset,bounds.data(),bounds.size());};
    assert(!check(nullptr,frame.size(),0,bounds.data(),bounds.size()).ok());
    assert(!check(frame.data(),frame.size()-1,0,bounds.data(),bounds.size()).ok());
    assert(!check(frame.data(),frame.size(),0,nullptr,bounds.size()).ok());
    assert(!check(frame.data(),frame.size(),0,bounds.data(),bounds.size()-1u).ok());
    assert(!inspect(6601u).ok());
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
        const auto result=inspect(offset);
        assert(result.ok() && result.checked==(offset%line ? 19u : 20u));
        assert(result.checkedRuns==runs*result.checked);
        for (unsigned k=0;k<runs;++k) {
            const unsigned row=(offset+line-1u)/line+3u;
            const auto span=bounds[row*runs+k];
            const unsigned y=row*line-offset;
            for (unsigned j=y;j<y+line;++j) for (unsigned x=span.left;x<span.right;++x) frame[j*width+x]=white;
            const auto failed=inspect(offset);
            assert(!failed.ok() && failed.missing==1 && failed.firstMissing==row+1u && failed.firstRun==k+1u);
            draw(offset,0);
        }
        for (unsigned i=0;i<result.checked;++i) {
            const unsigned row=(offset+line-1u)/line+1u+i;
            draw(offset,row);
            const auto failed=inspect(offset);
            assert(!failed.ok() && failed.missing==1 && failed.firstMissing==row);
        }
    }
    draw(0,0);
    for (Span bad : {Span{1u,width+1u},Span{400u,399u},Span{200u,206u},Span{80u,120u},Span{~0u,~0u}}) {
        const auto saved=bounds[1]; bounds[1]=bad;
        assert(!inspect(0).ok()); bounds[1]=saved;
    }
    for (auto fill : {white,blue,0u}) {
        for (auto &px:frame) px=fill;
        assert(inspect(0).missing==20);
    }
    std::puts("PASS WebKit text rows: seven runs per line, scrolled boundaries, invalid spans, empty and solid frames");
}
