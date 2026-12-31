// SPDX-License-Identifier: MIT
#pragma once
#include <cstddef>
#include <cstdint>

// Only for the WebKit fixture in verify-compositor: 920 x 600 pixels, white
// paper and dark text in 30-pixel rows. The two rendering paths can agree
// even if both drop the same text. Check each complete row independently.
namespace WebGlyphRows {
constexpr unsigned width=920, height=600, line=30;
struct Result {
    unsigned checked=0, missing=0, firstMissing=0;
    bool ok() const { return checked>0 && !missing; }
};

inline Result check(const std::uint32_t *pixels,std::size_t count,unsigned offset) {
    Result r;
    if (!pixels || count!=width*height || offset>240u*line-height) return r;
    const unsigned top=(line-offset%line)%line;
    for (unsigned y=top;y+line<=height;y+=line) {
        unsigned ink=0,paper=0,columns=0;
        // Require text beyond the line number. The shortest fixture text
        // extends across the first 240 px at 13 px in the system font.
        for (unsigned x=64;x<240;++x) {
            unsigned dark=0;
            for (unsigned dy=0;dy<line;++dy) {
                const auto px=pixels[(y+dy)*width+x];
                const unsigned red=(px>>16)&255u;
                if ((px>>24)==255u) {
                    dark+=red<120u;
                    paper+=red>240u;
                }
            }
            ink+=dark;
            columns+=dark!=0;
        }
        ++r.checked;
        if (ink<64u || columns<32u || paper<(240u-64u)*line/2u) {
            if (!r.missing) r.firstMissing=(offset+y)/line+1u;
            ++r.missing;
        }
    }
    return r;
}
} // namespace WebGlyphRows
