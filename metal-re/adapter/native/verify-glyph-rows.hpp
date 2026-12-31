// SPDX-License-Identifier: MIT
#pragma once
#include <cstddef>
#include <cstdint>

// Only for the WebKit fixture in verify-compositor: 920 x 600 pixels, white
// paper and dark text in 30-pixel rows. The two rendering paths can agree
// even if both drop the same text. Check each complete row independently.
namespace WebGlyphRows {
constexpr unsigned width=920, height=600, line=30;
constexpr unsigned lines=240, runs=7;
struct Span { unsigned left, right; };
struct Result {
    unsigned checked=0, missing=0, firstMissing=0, checkedRuns=0, firstRun=0;
    bool ok() const { return checked>0 && !missing; }
};

inline Result check(const std::uint32_t *pixels,std::size_t count,unsigned offset,
                    const Span *bounds,std::size_t boundCount) {
    Result r;
    if (!pixels || count!=width*height || offset>lines*line-height || !bounds || boundCount!=lines*runs) return r;
    const unsigned top=(line-offset%line)%line;
    for (unsigned y=top;y+line<=height;y+=line) {
        const unsigned row=(offset+y)/line;
        unsigned last=0,missingRun=0;
        // WebKit provides layout bounds independently of the snapshot. Keep
        // punctuation and neighbouring runs out of each coverage check.
        for (unsigned k=0;k<runs;++k) {
            const auto span=bounds[row*runs+k];
            if (span.right>width || span.left<last || span.left>=span.right || span.right-span.left<10u) return {};
            last=span.right;
            unsigned ink=0,paper=0,columns=0;
            for (unsigned x=span.left+2u;x<span.right-2u;++x) {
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
            const unsigned band=span.right-span.left-4u;
            if (!missingRun && (ink<band || columns*4u<band || paper<band*line/2u)) missingRun=k+1u;
            ++r.checkedRuns;
        }
        ++r.checked;
        if (missingRun) {
            if (!r.missing) { r.firstMissing=row+1u; r.firstRun=missingRun; }
            ++r.missing;
        }
    }
    return r;
}
} // namespace WebGlyphRows
