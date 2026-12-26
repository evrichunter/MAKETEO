// MAKETEO - time based parallel effects: FDN reverb (8 modes x 3 colours), stereo delay, vocal doubler.
#pragma once
#include "Pitch.h"
#include "../Params.h"

namespace mk
{
// ================================================================== REVERB: 8-line feedback network with an all-pass inside every line
class Reverb
{
public:
    void prepare (double sr)
    {
        fs = sr;
        for (int i = 0; i < 8; ++i) { line[i].prepare ((int) (0.45 * fs)); lap[i].prepare ((int) (0.09 * fs)); }
        for (auto& p : pd) p.prepare ((int) (0.3 * fs));
        for (auto& p : spreadLine) p.prepare ((int) (0.2 * fs));
        static const double apMs[4] = { 3.1, 5.3, 8.7, 13.9 };
        for (int c = 0; c < 2; ++c) for (int i = 0; i < 4; ++i) { ap[c][i].dl.prepare ((int) (0.03 * fs)); ap[c][i].len = std::max (2, (int) (apMs[i] * (c ? 1.13 : 1.0) * fs / 1000.0)); }
        for (int i = 0; i < 8; ++i) phase[i] = i * 0.125;
        algoNow = -1; reset();
    }
    void reset()
    {
        for (auto& l : line) l.reset();
        for (auto& l : lap) l.reset();
        for (auto& l : spreadLine) l.reset();
        for (int c = 0; c < 2; ++c) { pd[c].reset(); for (auto& a : ap[c]) a.dl.reset(); hp[c].reset(); lp[c].reset(); }
        for (auto& d : damp) d.z = 0;
        for (auto& d : low) d.z = 0;
        duck = 0;
    }
    void update (const double* P)
    {
        static const double sets[8][8] = {
            { 13.3, 15.7, 19.1, 21.9, 24.7, 28.3, 31.9, 36.7 },      // Room
            { 29.3, 33.7, 38.9, 44.3, 49.1, 55.7, 61.3, 67.9 },      // Plate
            { 53.1, 61.3, 71.9, 83.3, 94.7, 107.9, 121.3, 137.1 },   // Hall
            { 21.1, 26.3, 34.7, 41.9, 52.3, 63.1, 74.9, 86.3 },      // Chamber
            { 47.3, 56.9, 66.1, 77.3, 88.7, 101.3, 113.9, 127.7 },   // Bright Hall
            { 7.9, 9.7, 11.3, 13.1, 15.7, 18.1, 20.9, 23.9 },        // Ambience
            { 67.1, 78.7, 90.1, 103.7, 118.3, 133.9, 149.3, 167.9 }, // Sanctuary
            { 31.3, 36.1, 41.9, 47.7, 53.9, 59.3, 65.9, 73.1 } };    // Smooth Plate
        static const double hfLoss[8] = { 1.0, 0.8, 1.0, 1.1, 0.4, 1.2, 1.1, 0.9 };
        const int algo = (int) clampd (P[RVB_ALGO], 0, 7), era = (int) clampd (P[RVB_ERA], 0, 2);
        const double size = P[RVB_SIZE], rt60 = P[RVB_DECAY];
        modDepth = P[RVB_MOD] * 0.0011 * fs * (era == 0 ? 1.8 : era == 1 ? 1.25 : 1.0) * (algo == 0 || algo == 5 ? 0.5 : 1.0); rateK = P[RVB_MRATE] / 0.7;
        if (algo != algoNow) { algoNow = algo; duck = 1.0; } // a new set of delay lengths is faded in from silence, never pitch-swept
        for (int i = 0; i < 8; ++i)
        {
            len[i] = clampd (sets[algo][i] * size * fs / 1000.0, 8.0, 0.4 * fs);
            lapLen[i] = std::max (8, (int) (0.23 * len[i]) | 1);
            const double loop = len[i] + lapLen[i];
            gain[i] = std::min (0.9995, std::pow (10.0, -3.0 * loop / (fs * rt60)));
            // bass and treble get their own decay: Bass Mult scales the low RT60, High Shelf is the extra treble loss per 100 ms of tail
            const double gLow = std::min (0.9997, std::pow (10.0, -3.0 * loop / (fs * rt60 * P[RVB_BASSMULT])));
            lowK[i] = gLow / gain[i] - 1.0; highK[i] = dbToLin (P[RVB_HISHELF] * hfLoss[algo] * loop / (0.1 * fs));
            onset[i] = 2.0 + P[RVB_ATTACK] * 0.085 * fs * (double) i / 7.0;
        }
        dampA = OnePole::coefHz (std::min (P[RVB_HIFREQ], era == 0 ? 7000.0 : 16000.0), fs); lowA = OnePole::coefHz (P[RVB_BASSFREQ], fs);
        preS = std::max (2.0, P[RVB_PRE] * fs / 1000.0);
        width = P[RVB_WIDTH]; out = dbToLin (P[RVB_OUT]) * outNorm (algo, rt60);
        cHP = filt::highpass (fs, P[RVB_LC], 0.7071); cLP = filt::lowpass (fs, std::min (P[RVB_HC], era == 0 ? 8500.0 : era == 1 ? 14000.0 : 20000.0), 0.7071);
        static const double dif[8] = { 0.55, 0.70, 0.62, 0.62, 0.62, 0.60, 0.66, 0.74 };
        apG = dif[algo] * P[RVB_EDIFF]; lapG = (algo == 7 ? 0.62 : 0.5) * P[RVB_LDIFF];
    }
    inline void process (double inL, double inR, double& oL, double& oR)
    {
        preNow += (preS - preNow) * 0.0004;
        pd[0].push (inL); pd[1].push (inR);
        double x[2] = { pd[0].readH (std::max (2.0, preNow)), pd[1].readH (std::max (2.0, preNow)) };
        for (int c = 0; c < 2; ++c)
            for (auto& a : ap[c])
            { const double d = a.dl.tap (a.len - 1), w = x[c] + apG * d; a.dl.push (w); x[c] = d - apG * w; }
        spreadLine[0].push (x[0]); spreadLine[1].push (x[1]);
        double v[8];
        for (int i = 0; i < 8; ++i)
        {
            phase[i] += rates[i] * rateK / fs; if (phase[i] >= 1.0) phase[i] -= 1.0;
            const double tri = 4.0 * std::fabs (phase[i] - 0.5) - 1.0, lfo = tri * (1.5 - 0.5 * tri * tri); // smooth, sine-like
            lenSm[i] += (len[i] - lenSm[i]) * 0.0004;
            double y = line[i].readH (clampd (lenSm[i] + modDepth * lfo, 3.0, 0.44 * fs));
            const double lo = damp[i].lp (y, dampA); y = lo + highK[i] * (y - lo); y += lowK[i] * low[i].lp (y, lowA);
            const double d = lap[i].tap (lapLen[i] - 1), w = y + lapG * d; lap[i].push (w); v[i] = d - lapG * w;
            onsetSm[i] += (onset[i] - onsetSm[i]) * 0.0004;
        }
        double a = v[0] - v[2] + v[4] - v[6], b = v[1] - v[3] + v[5] - v[7];
        for (int h = 1; h < 8; h <<= 1) // fast Hadamard mixing: energy-preserving, every line feeds every other
            for (int i = 0; i < 8; i += h << 1) for (int k = i; k < i + h; ++k) { const double p = v[k], q = v[k + h]; v[k] = p + q; v[k + h] = p - q; }
        for (int i = 0; i < 8; ++i) line[i].push (v[i] * 0.3535533905932738 * gain[i] + ((i & 4) ? -0.35 : 0.35) * spreadLine[i & 1].readH (onsetSm[i]));
        duck -= 1.0 / (0.12 * fs); if (duck < 0) duck = 0;
        const double fd = 1.0 - std::min (1.0, duck * 1.5);
        const double m = 0.5 * (a + b), s = 0.5 * (a - b) * width;
        double yl = m + s, yr = m - s;
        yl = lp[0].process (hp[0].process (yl, cHP), cLP); yr = lp[1].process (hp[1].process (yr, cHP), cLP);
        oL = yl * out * fd; oR = yr * out * fd;
    }
    void snap() { for (int i = 0; i < 8; ++i) { lenSm[i] = len[i]; onsetSm[i] = onset[i]; } preNow = preS; duck = 0; }
private:
    static double outNorm (int algo, double rt) { static const double k[8] = { 0.62, 0.86, 1.18, 0.92, 1.05, 0.5, 1.3, 0.9 }; return k[algo] / std::sqrt (0.25 + 0.42 * rt); } // longer tails do not get louder
    struct AP { DelayLine dl; int len = 2; };
    DelayLine line[8], lap[8], pd[2], spreadLine[2]; AP ap[2][4]; OnePole damp[8], low[8]; Biquad hp[2], lp[2]; Coef cHP, cLP;
    double fs = 48000, onset[8] = {}, onsetSm[8] = {}, lowK[8] = {}, highK[8] = {}, rateK = 1, lapG = 0.5, len[8] = {}, lenSm[8] = {}, gain[8] = {}, phase[8] = {}, dampA = 0.5, lowA = 0.9, modDepth = 0, preS = 100, preNow = 100, width = 1, out = 1, apG = 0.6, duck = 0;
    int lapLen[8] = { 8, 8, 8, 8, 8, 8, 8, 8 }, algoNow = -1;
    const double rates[8] = { 0.31, 0.43, 0.53, 0.67, 0.79, 0.89, 1.03, 1.13 };
};

// ================================================================== DELAY
class Delay
{
public:
    void prepare (double sr)
    {
        fs = sr; for (auto& d : dl) d.prepare ((int) (2.3 * fs)); reset();
    }
    void reset()
    {
        for (auto& d : dl) d.reset();
        for (int c = 0; c < 2; ++c) { hp[c].reset(); lp[c].reset(); ahp[c].reset(); alp[c].reset(); sat[c].reset(); hold[c] = 0; cnt[c] = 0; }
        phase = 0; timeSm = -1;
    }
    void setTempo (double b) { bpm = b > 20.0 ? b : 120.0; }
    void update (const double* P)
    {
        static const double fac[8] = { 2.0, 1.0, 1.5, 2.0 / 3.0, 0.5, 0.75, 1.0 / 3.0, 0.25 };
        double ms = P[DLY_TIME];
        if (P[DLY_SYNC] > 0.5) ms = 60000.0 / bpm * fac[(int) clampd (P[DLY_DIV], 0, 7)];
        targetS = clampd (ms * fs / 1000.0, 2.0, 2.0 * fs);
        if (timeSm < 0) timeSm = targetS;
        glide = 1.0 - std::exp (-1.0 / (0.12 * fs)); // tape-like glide, no clicks
        fb = P[DLY_FB]; pp = P[DLY_PP] > 0.5; analog = P[DLY_ANALOG] > 0.5; lofi = P[DLY_LOFI];
        const double lpHz = analog ? std::min (P[DLY_LP], 4500.0) : P[DLY_LP];
        cHP = filt::highpass (fs, P[DLY_HP], 0.7071); cLP = filt::lowpass (fs, lpHz, 0.7071);
        modDepth = P[DLY_MOD] * 0.0025 * fs + (analog ? 0.0003 * fs : 0.0);
        rate = P[DLY_MRATE]; width = P[DLY_WIDTH]; out = dbToLin (P[DLY_OUT]);
        lofiK = 1 + (int) std::lround (lofi * 7.0);
        q = std::pow (2.0, 11.0 - 6.0 * lofi); // 12 -> 6 bits
    }
    inline void process (double inL, double inR, double& oL, double& oR)
    {
        timeSm += (targetS - timeSm) * glide;
        phase += rate / fs; if (phase >= 1.0) phase -= 1.0;
        const double lfo = std::sin (2.0 * kPi * phase);
        const double dL = clampd (timeSm + modDepth * lfo, 3.0, 2.2 * fs), dR = clampd (timeSm - modDepth * lfo, 3.0, 2.2 * fs);
        double tL = dl[0].readH (dL), tR = dl[1].readH (dR);
        double fL = tL, fR = tR;
        for (int c = 0; c < 2; ++c) { double& f = c ? fR : fL; f = lp[c].process (hp[c].process (f, cHP), cLP); }
        if (analog) { fL = sat[0].process (fL, 1.6, 0.0); fR = sat[1].process (fR, 1.6, 0.0); }
        double wL, wR;
        if (pp) { const double mono = 0.5 * (inL + inR); wL = mono + fb * fR; wR = fL; }
        else { wL = inL + fb * fL; wR = inR + fb * fR; }
        if (lofi > 0.001) { wL = crush (0, wL); wR = crush (1, wR); }
        dl[0].push (wL); dl[1].push (wR);
        const double m = 0.5 * (fL + fR), s = 0.5 * (fL - fR) * width;
        oL = (m + s) * out; oR = (m - s) * out;
    }
private:
    inline double crush (int c, double x) // sample-rate and bit-depth reduction inside the feedback loop
    {
        if ((cnt[c]++ % lofiK) == 0) { hold[c] = std::round (x * q) / q; }
        return hold[c];
    }
    DelayLine dl[2]; Biquad hp[2], lp[2], ahp[2], alp[2]; Saturator sat[2]; Coef cHP, cLP;
    double fs = 48000, bpm = 120, targetS = 1000, timeSm = -1, fb = 0.3, lofi = 0, q = 2048, rate = 0.5, glide = 0.001, modDepth = 0, width = 1, out = 1, phase = 0, hold[2] = {};
    int lofiK = 1; int64_t cnt[2] = { 0, 0 }; bool pp = true, analog = true;
};

// ================================================================== DOUBLER (wet only, original stays untouched in the centre)
// Two detuned takes built with the same period-synchronous shifter as the tuner: they slip by whole cycles of the sung note,
// so there is none of the warble of fixed-window pitch shifters.
class Doubler
{
public:
    void prepare (double sr) { fs = sr; for (auto& v : vo) v.prepare (fs, 0.11); hp[0].reset(); hp[1].reset(); cHP = filt::highpass (fs, 140.0, 0.7071); reset(); }
    void reset() { for (auto& v : vo) v.reset(); hp[0].reset(); hp[1].reset(); lfo[0] = 0.0; lfo[1] = 0.5; lfo[2] = 0.2; lfo[3] = 0.8; }
    void update (const double* P)
    {
        for (int v = 0; v < 2; ++v)
        { ratio[v] = std::pow (2.0, P[v ? DBL_DETR : DBL_DETL] / 1200.0); base[v] = std::max (0.0021 * fs, P[v ? DBL_DLYR : DBL_DLYL] * fs / 1000.0); }
        depth = P[DBL_MOD] * 0.0009 * fs; spread = P[DBL_SPREAD]; width = P[DBL_WIDTH]; out = dbToLin (P[DBL_OUT]);
    }
    inline void process (double inL, double inR, double period, bool voiced, double& oL, double& oR)
    {
        static const double rate[4] = { 0.31, 0.43, 1.7, 2.1 };
        double y[2]; const double x = 0.5 * (inL + inR);
        for (int i = 0; i < 4; ++i) { lfo[i] += rate[i] / fs; if (lfo[i] >= 1.0) lfo[i] -= 1.0; }
        for (int v = 0; v < 2; ++v)
        {
            baseSm[v] += (base[v] - baseSm[v]) * 0.0003;
            const double wob = depth * (0.75 * std::sin (2 * kPi * lfo[v]) + 0.25 * std::sin (2 * kPi * lfo[v + 2]));
            vo[v].push (&x); vo[v].process (ratio[v], clampd (period, 0.0009 * fs, 0.02 * fs), std::max (baseSm[v], depth + 5.0), voiced, &y[v], wob);
            y[v] = hp[v].process (y[v], cHP); // the doubles carry no low end: the centre stays solid and mono-compatible
        }
        const double a = 0.5 + 0.5 * spread, b = 0.5 - 0.5 * spread, l = y[0] * a + y[1] * b, r = y[1] * a + y[0] * b;
        const double m = 0.5 * (l + r), s = 0.5 * (l - r) * width;
        oL = (m + s) * out; oR = (m - s) * out;
    }
    void snap() { baseSm[0] = base[0]; baseSm[1] = base[1]; }
private:
    PeriodShifter<1> vo[2]; Biquad hp[2]; Coef cHP;
    double fs = 48000, ratio[2] = { 1, 1 }, base[2] = { 800, 1100 }, baseSm[2] = { 800, 1100 }, lfo[4] = {}, depth = 0, spread = 1, width = 1, out = 1;
};
} // namespace mk
