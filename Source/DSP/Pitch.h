// MAKETEO - real-time pitch tracking and period-synchronous varispeed shifting (shared by AUTOTUNE and DOUBLER).
#pragma once
#include "Common.h"

namespace mk
{
// Continuous autocorrelation pitch tracker.
// For every candidate lag L the products over a window barely longer than ONE period of that lag are updated recursively on each
// (decimated) sample, so a note is recognised about two periods after it starts and CPU is flat instead of spiky.
// The winner is then refined at the full sample rate for cent-level accuracy.
class PitchTracker
{
public:
    bool voiced = false;
    double period = 200.0, hz = 0.0;   // samples at fs, Hz
    double hopSec = 0.00133;

    void prepare (double sr)
    {
        fs = sr; dec = std::max (1, (int) std::lround (fs / 12000.0)); fsd = fs / dec;
        cLP = filt::lowpass (fs, 1100.0, 0.7071); cHP = filt::highpass (fs, 60.0, 0.7071);
        ds.assign (kDs, 0.0); cum.assign (kDs, 0.0); full.assign (kFull, 0.0);
        H.assign (kMaxLag + 2, 0.0); nsdf.assign (kMaxLag + 2, 0.0);
        hopSec = (double) kHop * dec / fs;
        setRange (65.0, 1000.0); reset();
    }
    void setRange (double fmin, double fmax)
    {
        const int lo = std::max (6, (int) std::floor (fsd / fmax)), hi = std::min (kMaxLag, (int) std::ceil (fsd / fmin) + 1);
        lagMin = lo; lagMax = hi;
    }
    void reset()
    {
        std::fill (ds.begin(), ds.end(), 0.0); std::fill (cum.begin(), cum.end(), 0.0); std::fill (full.begin(), full.end(), 0.0);
        std::fill (H.begin(), H.end(), 0.0); std::fill (nsdf.begin(), nsdf.end(), 0.0);
        a1.reset(); a2.reset(); h1.reset(); t = 0; n = 0; decCount = 0; hop = 0; miss = 0; jumpHops = 0; good = 0; voiced = false; hz = 0.0; period = 200.0;
    }
    // returns true when a new analysis hop has completed
    inline bool feed (double x)
    {
        const double y = a2.process (a1.process (h1.process (x, cHP), cLP), cLP);
        ++n; full[(size_t) (n & (kFull - 1))] = y;
        if (++decCount < dec) return false;
        decCount = 0; push (y);
        if (++hop < kHop) return false;
        hop = 0; analyse(); return true;
    }
private:
    static constexpr int kDs = 2048, kFull = 8192, kMaxLag = 190, kHop = 16, kPad = 20;
    static int win (int L) { return L + kPad; }
    inline double at (int64_t i) const { return ds[(size_t) (i & (kDs - 1))]; }
    inline void push (double y)
    {
        ++t; const double prev = cum[(size_t) ((t - 1) & (kDs - 1))];
        ds[(size_t) (t & (kDs - 1))] = y; cum[(size_t) (t & (kDs - 1))] = prev + y * y;
        for (int L = 1; L <= kMaxLag; ++L)
        { const int64_t o = t - win (L); H[(size_t) L] += y * at (t - L) - at (o) * at (o - L); }
    }
    inline double energy (int64_t end, int len) const { return cum[(size_t) (end & (kDs - 1))] - cum[(size_t) ((end - len) & (kDs - 1))]; }

    void analyse()
    {
        double best = 0.0; int pick = 0;
        const double e0 = energy (t, 120);
        const bool loud = e0 / 120.0 > 1.2e-6; // about -59 dBFS after the low-pass
        if (loud)
        {
            for (int L = lagMin - 1; L <= lagMax + 1 && L <= kMaxLag; ++L)
            {
                const double e = energy (t, win (L)) + energy (t - L, win (L));
                nsdf[(size_t) L] = 2.0 * H[(size_t) L] / (e + 1.0e-9);
            }
            const int hi = std::min (lagMax, kMaxLag - 1);
            auto isPeak = [&] (int L) { return nsdf[(size_t) L] >= nsdf[(size_t) L - 1] && nsdf[(size_t) L] > nsdf[(size_t) L + 1]; };
            for (int L = lagMin; L <= hi; ++L) if (isPeak (L)) best = std::max (best, nsdf[(size_t) L]);
            for (int L = lagMin; L <= hi; ++L) if (isPeak (L) && nsdf[(size_t) L] >= 0.93 * best) { pick = L; break; }
        }
        bool ok = pick > 0 && best > (voiced ? 0.62 : 0.83);
        double p = 0.0;
        if (ok)
        {
            p = refine (pick);
            if (voiced)
            {
                // an octave-like leap must persist before it is believed: single-hop octave errors are the classic tuning glitch
                const double st = std::fabs (12.0 * std::log2 (p / period));
                if (st > 5.0) { if (++jumpHops < 5) { if (++miss > 8) voiced = false; return; } }
                else if (st > 1.2 && ++jumpHops < 2) return;
                jumpHops = 0;
            }
            else if (good == 0 || std::fabs (12.0 * std::log2 (p / cand)) > 0.8) { cand = p; good = 1; return; } // two agreeing hops to start
        }
        if (ok) { voiced = true; miss = 0; good = 1; period = p; hz = fs / p; }
        else if (voiced) { if (++miss > (loud ? 6 : 2)) { voiced = false; hz = 0.0; good = 0; jumpHops = 0; } }
        else good = 0;
    }
    double refine (int lagD) const
    {
        const int c = lagD * dec, r = dec + 1, W = std::max (c, (int) (0.004 * fs)); double v[40] = {}; int bi = 1; const int m = std::min (2 * r + 1, 39);
        for (int k = 0; k < m; ++k)
        {
            const int L = c - r + k; double s = 0, e = 0;
            for (int j = 0; j < W; ++j) { const double x = full[(size_t) ((n - j) & (kFull - 1))], y = full[(size_t) ((n - j - L) & (kFull - 1))]; s += x * y; e += x * x + y * y; }
            v[k] = 2.0 * s / (e + 1.0e-12);
        }
        for (int k = 1; k < m - 1; ++k) if (v[k] > v[bi]) bi = k;
        const double a = v[bi - 1], b = v[bi], d = v[bi + 1], den = a - 2 * b + d;
        return c - r + bi + (std::fabs (den) > 1.0e-14 ? clampd (0.5 * (a - d) / den, -1.0, 1.0) : 0.0);
    }
    std::vector<double> ds, cum, full, H, nsdf;
    Biquad a1, a2, h1; Coef cLP, cHP;
    double fs = 48000, fsd = 12000, cand = 0;
    int dec = 4, decCount = 0, hop = 0, lagMin = 12, lagMax = 185, miss = 0, jumpHops = 0, good = 0;
    int64_t t = 0, n = 0;
};

// Varispeed read head over a short history. It drifts at the pitch ratio and, before running out of audio, slips by exactly one
// period of the voice with a cross-fade between two phase-aligned cycles. The head therefore lives between 4 samples and
// about one period behind the input: there is no grain, no look-ahead and no fixed latency.
template <int NCh> class PeriodShifter
{
public:
    static constexpr double kMin = 4.0; // samples of future the interpolator needs
    void prepare (double sr, double maxDelaySec)
    {
        fs = sr; int sz = 64; while (sz < (int) (maxDelaySec * fs) + 64) sz <<= 1;
        for (auto& b : buf) b.assign ((size_t) sz, 0.0);
        mask = sz - 1; SincTable::get(); reset();
    }
    void reset() { for (auto& b : buf) std::fill (b.begin(), b.end(), 0.0); d = kMin; dOld = kMin; fade = 0; fadeInc = 0; w = 0; }
    double delay() const { return d; }
    bool fading() const { return fade > 0.0; }
    inline void push (const double* x) { ++w; for (int c = 0; c < NCh; ++c) buf[c][(size_t) (w & mask)] = x[c]; }

    // ratio: read speed. T: period to slip by. lo: closest allowed delay. voiced=false parks the head at "lo".
    inline void process (double ratio, double T, double lo, bool voiced, double* y, double wobble = 0.0)
    {
        const double drift = 1.0 - ratio;
        if (voiced) { d += drift; dOld += drift; }
        if (fade <= 0.0)
        {
            if (voiced)
            {
                const double len = std::min (0.6 * T, 0.75 * T / std::max (0.25, std::fabs (drift)));
                const double need = lo + std::max (0.0, -drift) * len + 0.5;
                if (d < need && drift < 0.0) slip (T, len, false);
                else if (d - T > need + 1.0) slip (-T * std::floor ((d - need) / T), len, false);
            }
            else if (std::fabs (d - lo) > 0.01) slip (lo - d, 0.003 * fs, true);
        }
        d = clampd (d, lo, (double) mask - 80.0); dOld = clampd (dOld, lo, (double) mask - 80.0);
        if (fade > 0.0)
        {
            double a[NCh], b[NCh]; read (d + wobble, a); read (dOld + wobble, b);
            const double u = 1.0 - fade, s = u * u * (3.0 - 2.0 * u);
            const double gn = equalPower ? std::sqrt (s) : s, go = equalPower ? std::sqrt (1.0 - s) : 1.0 - s;
            for (int c = 0; c < NCh; ++c) y[c] = gn * a[c] + go * b[c];
            fade -= fadeInc;
        }
        else read (d + wobble, y);
    }
private:
    void slip (double by, double len, bool ep) { dOld = d; d += by; fade = 1.0; fadeInc = 1.0 / std::max (16.0, len); equalPower = ep; }
    inline void read (double dl, double* y) const
    {
        // position = w - dl = base + f
        const double pos = -dl, fl = std::floor (pos), f = pos - fl; const int64_t base = w + (int64_t) fl;
        const double ph = f * SincTable::kPhases; const int pi = (int) ph; const double pf = ph - pi;
        const double* h0 = SincTable::get().h + pi * SincTable::kTaps; const double* h1 = h0 + (pi < SincTable::kPhases ? SincTable::kTaps : 0);
        double h[SincTable::kTaps]; for (int k = 0; k < SincTable::kTaps; ++k) h[k] = h0[k] + pf * (h1[k] - h0[k]);
        for (int c = 0; c < NCh; ++c) { double s = 0; for (int k = 0; k < SincTable::kTaps; ++k) s += h[k] * buf[c][(size_t) ((base - 3 + k) & mask)]; y[c] = s; }
    }
    std::vector<double> buf[NCh];
    double fs = 48000, d = kMin, dOld = kMin, fade = 0, fadeInc = 0; int mask = 0; int64_t w = 0; bool equalPower = false;
};
} // namespace mk
