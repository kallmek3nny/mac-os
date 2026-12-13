// SPDX-License-Identifier: MIT
#pragma once
#include "IntelTiming.hpp"

namespace PipeTiming {
// Linux v6.12 reference/i915/i915_reg.h, _TRANSACONF, PIPEDSL,
// TRANSCONF_{ENABLE,STATE_ENABLE} and _PIPEA_FRMCOUNT_G4X.
constexpr unsigned conf = 0x70008, scan = 0x70000, frame = 0x70040;
constexpr unsigned running = (1u << 31) | (1u << 30), lineMask = 0xfffff;
constexpr unsigned intervals = 8, intervalMs = 125;

struct Sample {
    IgTimingWords timing;
    IgTimingClockWords clock;
    unsigned count, line;
    unsigned long long ns;
};

// Take a coherent sample even at a frame boundary. The reader supplies a
// bounded BAR mapping and a monotonic timestamp. No register is programmable
// through this interface.
template <class Reader> bool capture(Reader &reader, Sample &out) {
    unsigned status = 0;
    if (!reader.read(conf, status) || (status & running) != running) return false;
    Sample s = {};
    auto &t = s.timing;
    auto &c = s.clock;
    if (!reader.read(IG_TIMING_TRANS_A_HTOTAL, t.htotal) ||
        !reader.read(IG_TIMING_TRANS_A_HBLANK, t.hblank) ||
        !reader.read(IG_TIMING_TRANS_A_HSYNC, t.hsync) ||
        !reader.read(IG_TIMING_TRANS_A_VTOTAL, t.vtotal) ||
        !reader.read(IG_TIMING_TRANS_A_VBLANK, t.vblank) ||
        !reader.read(IG_TIMING_TRANS_A_VSYNC, t.vsync) ||
        !reader.read(IG_TIMING_PIPE_A_SRC, t.pipesrc) ||
        !reader.read(IG_TIMING_TRANS_A_DDI_FUNC_CTL, c.ddiFuncCtl) ||
        !reader.read(IG_TIMING_DPCLKA_CFGCR0, c.dpclkaCfgcr0) ||
        !reader.read(IG_TIMING_DPLL0_ENABLE, c.dpll0Enable) ||
        !reader.read(IG_TIMING_DSSM, c.dssm) ||
        !reader.read(IG_TIMING_TGL_DPLL0_CFGCR0, c.dpll0Cfgcr0) ||
        !reader.read(IG_TIMING_TGL_DPLL0_CFGCR1, c.dpll0Cfgcr1) ||
        !reader.read(IG_TIMING_TRANS_A_LINK_M1, c.linkM1) ||
        !reader.read(IG_TIMING_TRANS_A_LINK_N1, c.linkN1)) return false;
    for (unsigned attempt = 0; attempt < 3; ++attempt) {
        unsigned after = 0, endStatus = 0;
        if (!reader.read(frame, s.count) || !reader.read(scan, s.line)) return false;
        s.ns = reader.now();
        if (!reader.read(frame, after) || !reader.read(conf, endStatus) || endStatus != status) return false;
        if (after != s.count) continue;
        s.line &= lineMask;
        IgModeTiming m = {};
        if (!s.ns || igTimingDecode(&t, &m) != IG_TIMING_DECODED ||
            m.hdisplay != 1920 || m.vdisplay != 1080 || m.srcWidth != m.hdisplay || m.srcHeight != m.vdisplay ||
            m.hdisplay > m.hblankStart || m.hblankStart > m.hsyncStart || m.hsyncStart >= m.hsyncEnd ||
            m.hsyncEnd > m.hblankEnd || m.hblankEnd > m.htotal || m.vdisplay > m.vblankStart ||
            m.vblankStart > m.vsyncStart || m.vsyncStart >= m.vsyncEnd || m.vsyncEnd > m.vblankEnd ||
            m.vblankEnd > m.vtotal || s.line >= m.vtotal) return false;
        out = s;
        return true;
    }
    return false;
}

struct Observation {
    Sample first, previous;
    unsigned samples;

    bool append(const Sample &s) {
        if (samples > intervals) return false;
        if (samples) {
            const auto &a = first.timing, &b = s.timing;
            const auto &c = first.clock, &d = s.clock;
            if (a.htotal != b.htotal || a.hblank != b.hblank || a.hsync != b.hsync ||
                a.vtotal != b.vtotal || a.vblank != b.vblank || a.vsync != b.vsync || a.pipesrc != b.pipesrc ||
                c.ddiFuncCtl != d.ddiFuncCtl || c.dpclkaCfgcr0 != d.dpclkaCfgcr0 ||
                c.dpll0Enable != d.dpll0Enable || c.dssm != d.dssm || c.dpll0Cfgcr0 != d.dpll0Cfgcr0 ||
                c.dpll0Cfgcr1 != d.dpll0Cfgcr1 || c.linkM1 != d.linkM1 || c.linkN1 != d.linkN1) return false;
            // Reject delayed callbacks and counter resets. Subtraction is
            // unsigned to permit a normal 32-bit wrap between observations.
            if (s.ns <= previous.ns || s.ns - previous.ns < 50000000ull ||
                s.ns - previous.ns > 1000000000ull || s.count - previous.count > 512u) return false;
        } else first = s;
        previous = s;
        ++samples;
        return true;
    }

    unsigned counterMilliHz() const {
        if (samples != intervals + 1 || previous.ns <= first.ns) return 0;
        const unsigned long long ns = previous.ns - first.ns;
        const unsigned delta = previous.count - first.count;
        return (unsigned)((delta * 1000000000000ull + ns / 2) / ns);
    }
};
} // namespace PipeTiming
