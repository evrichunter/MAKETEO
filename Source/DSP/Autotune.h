// MAKETEO - AUTOTUNE PRO: zero-reported-latency vocal tuning for live monitoring.
//
//   PitchTracker  ->  note choice (key / scale / hysteresis)  ->  retune, humanize, flex, vibrato  ->  PeriodShifter  ->  formant stage
//
// The tuned voice comes out between 0.08 ms and about one cycle of the note behind the input (half a cycle on average: ~2 ms for a
// 250 Hz voice). Unvoiced sound (breath, consonants) passes with only the 4-sample interpolator delay.
// Nothing needs future audio, so the module reports 0 samples to the DAW.
#pragma once
#include "Pitch.h"
#include "../Params.h"

namespace mk
{
// Moves the vocal-tract envelope without touching pitch. Both envelopes come from one autocorrelation measured on the input:
// reading it at scaled lags gives the LPC model of the pitch-shifted voice (what comes in) and of the wanted voice (what must go out).
// y = A_in(z) / A_out(z) * x, run as lattices, which stay stable while coefficients move. Identical models cancel exactly.
class FormantStage
{
public:
    static constexpr int kOrder = 30;
    void prepare (double sr)
    {
        fs = sr; hopN = std::max (64, (int) (0.005 * fs)); winN = (int) (0.022 * fs);
        int sz = 64; while (sz < winN + 256) sz <<= 1; ring.assign ((size_t) sz, 0.0); mask = sz - 1;
        frame.assign ((size_t) winN, 0.0); window.assign ((size_t) winN, 0.0);
        for (int i = 0; i < winN; ++i) window[(size_t) i] = 0.5 - 0.5 * std::cos (2 * kPi * (i + 0.5) / winN);
        for (int i = 0; i <= kLags; ++i) lagWin[i] = std::exp (-0.5 * std::pow (2 * kPi * 45.0 * i / fs, 2.0));
        reset();
    }
    void reset()
    {
        std::fill (ring.begin(), ring.end(), 0.0); w = 0; count = 0; mix = 0; gCur = gTgt = 1;
        for (int i = 0; i < kOrder; ++i) kIn[i] = kOut[i] = tIn[i] = tOut[i] = 0;
        for (auto& c : bF) for (auto& v : c) v = 0;
        for (auto& c : bI) for (auto& v : c) v = 0;
    }
    // inScale: how far the incoming envelope has been moved (pitch ratio). outScale: where it must end up.
    inline void process (double dry, bool want, double inScale, double outScale, double& l, double& r)
    {
        ring[(size_t) (++w & mask)] = dry;
        const double tm = want ? 1.0 : 0.0; mix += clampd (tm - mix, -1.0 / (0.01 * fs), 1.0 / (0.01 * fs));
        if (mix <= 0.0) { count = hopN; return; }
        if (++count >= hopN) { count = 0; analyse (inScale, outScale); }
        for (int i = 0; i < kOrder; ++i) { kIn[i] += (tIn[i] - kIn[i]) * smooth; kOut[i] += (tOut[i] - kOut[i]) * smooth; }
        gCur += (gTgt - gCur) * smooth;
        l += mix * (run (0, l) - l); r += mix * (run (1, r) - r);
    }
private:
    static constexpr int kLags = kOrder * 2 + 8;
    double run (int c, double x)
    {
        double f = x, prev = x; // FIR lattice (whitening); the stored backward errors are one sample old
        for (int i = 0; i < kOrder; ++i) { const double b = bF[c][i]; bF[c][i] = prev; prev = b + kIn[i] * f; f += kIn[i] * b; }
        f *= gCur;
        for (int i = kOrder - 1; i >= 0; --i) { f -= kOut[i] * bI[c][i]; if (i + 1 < kOrder) bI[c][i + 1] = bI[c][i] + kOut[i] * f; }
        if (std::fabs (f) < 1.0e-25) f = 0;
        bI[c][0] = f; return f;
    }
    double rAt (double x) const // band-limited read of the autocorrelation at a fractional lag
    {
        const int i = (int) std::floor (x); const double f = x - i; double s = 0; const double* h = SincTable::get().h + (int) (f * SincTable::kPhases + 0.5) * SincTable::kTaps;
        for (int k = 0; k < SincTable::kTaps; ++k) { const int j = std::abs (i - 3 + k); s += h[k] * (j <= kLags ? ac[j] : 0.0); }
        return s;
    }
    double levinson (double scale, double* k) const
    {
        double a[kOrder + 1] = { 1.0 }, r[kOrder + 1]; for (int i = 0; i <= kOrder; ++i) r[i] = rAt (std::min (i * scale, (double) kLags - 5.0)) * lagWin[i];
        r[0] = ac[0] * 1.0003; double e = r[0];
        for (int m = 1; m <= kOrder; ++m)
        {
            double acc = r[m]; for (int i = 1; i < m; ++i) acc += a[i] * r[m - i];
            const double q = clampd (-acc / e, -0.985, 0.985); k[m - 1] = q; double t[kOrder + 1];
            for (int i = 1; i < m; ++i) t[i] = a[i] + q * a[m - i];
            for (int i = 1; i < m; ++i) a[i] = t[i];
            a[m] = q; e *= 1.0 - q * q;
        }
        return e;
    }
    void analyse (double inScale, double outScale)
    {
        smooth = 1.0 - std::exp (-1.0 / (0.004 * fs));
        for (int i = 0; i < winN; ++i) frame[(size_t) i] = ring[(size_t) ((w - winN + 1 + i) & mask)] * window[(size_t) i];
        for (int L = 0; L <= kLags; ++L) { double s = 0; for (int i = L; i < winN; ++i) s += frame[(size_t) i] * frame[(size_t) (i - L)]; ac[L] = s; }
        if (ac[0] < 1.0e-6 * winN) { for (int i = 0; i < kOrder; ++i) tIn[i] = tOut[i] = 0; gTgt = 1; return; }
        const double e1 = levinson (inScale, tIn), e2 = levinson (outScale, tOut); gTgt = clampd (std::sqrt (e2 / e1), 0.2, 5.0);
    }
    std::vector<double> ring, frame, window; double ac[kLags + 1] = {}, lagWin[kLags + 1] = {};
    double kIn[kOrder] = {}, kOut[kOrder] = {}, tIn[kOrder] = {}, tOut[kOrder] = {}, bF[2][kOrder] = {}, bI[2][kOrder] = {};
    double fs = 48000, mix = 0, smooth = 0.01, gCur = 1, gTgt = 1; int hopN = 240, winN = 1056, mask = 0, count = 0; int64_t w = 0;
};

class Autotune
{
public:
    // GUI meters / values shared with the doubler
    double detectedHz = 0.0, shiftSt = 0.0, targetNote = 0.0, midi = 0.0;
    bool voiced = false;
    double outputPeriod() const { return trk.period / ratio; }
    double delaySamples() const { return sh.delay(); }

    void prepare (double sr)
    {
        fs = sr; trk.prepare (fs); sh.prepare (fs, 0.07); form.prepare (fs); aRatio = msToCoef (0.6, fs); type = -1; reset();
    }
    void reset()
    { trk.reset(); sh.reset(); form.reset(); voiced = false; target = -1000; corr = 0; ratio = ratioT = 1; shiftSt = 0; detectedHz = 0; held = 0; slowM = 0; }

    void update (const double* P)
    {
        keyPc = (int) P[AT_KEY]; scale = (int) P[AT_SCALE]; hard = P[AT_MODE] > 0.5;
        retuneMs = P[AT_RETUNE]; human = P[AT_HUMAN]; flex = P[AT_FLEX]; vib = P[AT_VIB];
        fcorr = P[AT_FCORR] > 0.5; fshift = P[AT_FSHIFT]; trans = P[AT_TRANS];
        for (int i = 0; i < 12; ++i) custom[i] = P[AT_N0 + i] > 0.5;
        if (hard) { retuneMs = std::min (retuneMs, 1.0); human = 0; flex = 0; vib = 0; }
        const int ty = (int) clampd (P[AT_INPUT], 0, 3);
        if (ty != type)
        { type = ty; static const double mn[4] = { 150, 85, 62, 65 }, mx[4] = { 1050, 800, 520, 1000 }; trk.setRange (mn[ty], mx[ty]); }
    }
    // Keeps pitch tracking and history alive while the module is bypassed (instant engage; the doubler uses the period).
    inline void feed (double l, double r)
    {
        const double x[2] = { l, r }; sh.push (x);
        if (trk.feed (0.5 * (l + r))) { voiced = trk.voiced; detectedHz = voiced ? trk.hz : 0.0; if (voiced) midi = 69.0 + 12.0 * std::log2 (trk.hz / 440.0); }
        ratio = ratioT = 1; corr = 0; target = -1000; shiftSt = 0;
    }
    inline void process (double& l, double& r)
    {
        const double x[2] = { l, r }; sh.push (x);
        const double mono = 0.5 * (l + r);
        if (trk.feed (mono)) onHop();
        ratio = ratioT + (ratio - ratioT) * aRatio;
        double y[2]; sh.process (ratio, trk.period, PeriodShifter<2>::kMin, voiced, y);
        const double fr = std::pow (2.0, fshift / 12.0);
        const bool wantF = fcorr || std::fabs (fshift) > 0.01;
        form.process (mono, wantF, ratio, fcorr ? fr : ratio * fr, y[0], y[1]);
        l = y[0]; r = y[1];
    }

private:
    bool allowed (int note) const
    {
        const int pc = ((note % 12) + 12) % 12, rel = ((pc - keyPc) % 12 + 12) % 12;
        static const bool maj[12] = { 1, 0, 1, 0, 1, 1, 0, 1, 0, 1, 0, 1 }, mnr[12] = { 1, 0, 1, 1, 0, 1, 0, 1, 1, 0, 1, 0 };
        switch (scale) { case 1: return maj[rel]; case 2: return mnr[rel]; case 3: return custom[pc]; default: return true; }
    }
    void onHop()
    {
        const bool was = voiced; voiced = trk.voiced; const double hop = trk.hopSec;
        if (! voiced) { ratioT = 1.0; detectedHz = 0; corr = 0; shiftSt = 0; target = -1000; held = 0; return; }
        detectedHz = trk.hz; const double m = midi = 69.0 + 12.0 * std::log2 (trk.hz / 440.0);
        if (! was || std::fabs (m - slowM) > 1.5) { slowM = m; held = 0; }
        slowM += (m - slowM) * (1.0 - std::exp (-hop / 0.11));

        // nearest allowed note; the current one is kept until the voice is clearly closer to another
        int best = -1000; double bd = 1.0e9; const int c0 = (int) std::floor (m);
        for (int c = c0 - 6; c <= c0 + 7; ++c) if (allowed (c)) { const double d = std::fabs (c - m); if (d < bd) { bd = d; best = c; } }
        if (best < -999) { best = (int) std::lround (m); bd = std::fabs (best - m); }
        const bool keep = target > -999 && allowed ((int) target) && std::fabs (m - target) <= bd + (hard ? 0.2 : 0.35);
        if (! keep) { if (target != best) held = 0; target = best; }
        targetNote = target;

        held = std::min (1.0, held + hop / 0.25);
        double want = target - m;
        if (vib > 0.0) want += vib * held * clampd (m - slowM, -1.2, 1.2);
        if (flex > 0.0) { const double a = std::fabs (target - slowM), lim = 0.5 - 0.35 * flex, z = clampd ((a - lim) / 0.15, 0.0, 1.0); want *= 1.0 - flex * z * z * (3 - 2 * z); }
        const double tau = 0.001 * retuneMs * (1.0 + 3.0 * human * held);
        corr += (want - corr) * (tau < 0.0011 ? 1.0 : 1.0 - std::exp (-hop / tau));
        corr = clampd (corr, -7.0, 7.0);
        shiftSt = corr; ratioT = clampd (std::pow (2.0, (corr + trans) / 12.0), 0.45, 2.2);
    }

    PitchTracker trk; PeriodShifter<2> sh; FormantStage form;
    double fs = 48000, aRatio = 0, ratio = 1, ratioT = 1, target = -1000, corr = 0, held = 0, slowM = 0;
    int type = -1, keyPc = 0, scale = 0; bool hard = false, fcorr = false, custom[12] = {};
    double retuneMs = 25, human = 0.3, flex = 0, vib = 0.7, fshift = 0, trans = 0;
};
} // namespace mk
