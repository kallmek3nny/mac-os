// SPDX-License-Identifier: MIT
#pragma once
#include "PipeTiming.hpp"

namespace PanelVBL {
// The measured 8086:9a68 panel on pipe A. A timer predicts when to look
// again. Only the observed hardware frame counter can produce an event.
constexpr unsigned width = 1920, height = 1080, total = 1180, pixels = 2080;
constexpr unsigned pixelKHz = 353800, refresh = 9446967;
constexpr unsigned maxFailures = 8;

struct Edge {
    unsigned frame, line;
    unsigned long long ns;
};

template <class Reader> bool observe(Reader &reader, Edge &out) {
    using namespace PipeTiming;
    for (unsigned attempt = 0; attempt < 3; ++attempt) {
        unsigned status = 0, a = 0, b = 0, line = 0, raster = 0, end = 0;
        if (!reader.read(conf, status) || (status & running) != running ||
            !reader.read(IG_TIMING_TRANS_A_VTOTAL, raster) ||
            raster != ((total - 1u) << 16 | (height - 1u)) ||
            !reader.read(frame, a) || !reader.read(scan, line)) return false;
        const auto ns = reader.now();
        if (!reader.read(frame, b) || !reader.read(conf, end) || end != status || !ns) return false;
        if (a != b) continue;
        line &= lineMask;
        if (line >= total) return false;
        out = {a, line, ns};
        return true;
    }
    return false;
}

struct Tracker {
    Edge previous;
    unsigned long long delivered, missed;
    unsigned failures;

    void reset() { previous = {}; failures = 0; }

    // i915 intel_vblank.c (v6.12), DP frame count increments one raw
    // scanline before vblank start. Allow 80 us for phase uncertainty.
    static unsigned nextUS(unsigned line) {
        const unsigned remaining = (height - 1 + total - line) % total;
        return (remaining ? remaining : total) * pixels * 1000u / pixelKHz + 80u;
    }

    unsigned advance(const Edge *edge, bool &notify) {
        notify = false;
        if (!edge || !edge->ns || edge->line >= total ||
            (previous.ns && (edge->ns <= previous.ns || edge->ns - previous.ns > 100000000ull ||
                             edge->frame - previous.frame > 16u ||
                             (edge->frame == previous.frame && edge->ns - previous.ns > 15000000ull)))) {
            if (++failures >= maxFailures) return 0;
            return 2000;
        }
        failures = 0;
        if (previous.ns && edge->frame == previous.frame) return nextUS(edge->line);
        if (previous.ns) {
            // Never replay missed events in a burst. The consumer timestamps
            // callbacks at delivery time and cannot backdate skipped frames.
            missed += edge->frame - previous.frame - 1u;
            ++delivered;
            notify = true;
        }
        previous = *edge;
        return nextUS(edge->line);
    }
};
}
