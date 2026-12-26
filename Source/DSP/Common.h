// MAKETEO - shared DSP primitives. Header-only, double precision, allocation-free in process paths.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace mk
{
constexpr double kPi = 3.14159265358979323846;
constexpr int kControlRate = 16; // control-rate tick (samples): smoothing and coefficient refresh

inline double clampd (double v, double lo, double hi) { return std::min (std::max (v, lo), hi); }
inline double dbToLin (double dB) { return std::pow (10.0, dB / 20.0); }
inline double linToDb (double x) { return 20.0 * std::log10 (std::max (x, 1.0e-12)); }
inline double msToCoef (double ms, double fs) { return ms <= 0.0 ? 0.0 : std::exp (-1.0 / (0.001 * ms * fs)); }
inline double softLimitSafe (double x) { return std::isfinite (x) ? x : 0.0; }

// ------------------------------------------------------------------ biquad
struct Coef { double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0; };

struct Biquad
{
    double z1 = 0, z2 = 0;
    inline double process (double x, const Coef& c)
    {
        const double y = c.b0 * x + z1;
        z1 = c.b1 * x - c.a1 * y + z2;
        z2 = c.b2 * x - c.a2 * y;
        if (std::fabs (z1) < 1.0e-30) z1 = 0; // flush denormals
        if (std::fabs (z2) < 1.0e-30) z2 = 0;
        return y;
    }
    void reset() { z1 = z2 = 0; }
};

namespace filt
{
inline double clampF (double f, double fs) { return std::min (std::max (f, 10.0), 0.45 * fs); }
inline Coef norm (double b0, double b1, double b2, double a0, double a1, double a2)
{ Coef c; c.b0 = b0 / a0; c.b1 = b1 / a0; c.b2 = b2 / a0; c.a1 = a1 / a0; c.a2 = a2 / a0; return c; }

inline Coef highpass (double fs, double f, double Q)
{ f = clampF (f, fs); const double w = 2 * kPi * f / fs, cw = std::cos (w), al = std::sin (w) / (2 * Q);
  return norm ((1 + cw) / 2, -(1 + cw), (1 + cw) / 2, 1 + al, -2 * cw, 1 - al); }
inline Coef lowpass (double fs, double f, double Q)
{ f = clampF (f, fs); const double w = 2 * kPi * f / fs, cw = std::cos (w), al = std::sin (w) / (2 * Q);
  return norm ((1 - cw) / 2, 1 - cw, (1 - cw) / 2, 1 + al, -2 * cw, 1 - al); }
inline Coef bandpass (double fs, double f, double Q) // 0 dB peak gain
{ f = clampF (f, fs); const double w = 2 * kPi * f / fs, cw = std::cos (w), al = std::sin (w) / (2 * Q);
  return norm (al, 0, -al, 1 + al, -2 * cw, 1 - al); }
inline Coef notch (double fs, double f, double Q)
{ f = clampF (f, fs); const double w = 2 * kPi * f / fs, cw = std::cos (w), al = std::sin (w) / (2 * Q);
  return norm (1, -2 * cw, 1, 1 + al, -2 * cw, 1 - al); }
inline Coef peaking (double fs, double f, double Q, double dB)
{ f = clampF (f, fs); const double A = std::pow (10.0, dB / 40.0);
  const double w = 2 * kPi * f / fs, cw = std::cos (w), al = std::sin (w) / (2 * Q);
  return norm (1 + al * A, -2 * cw, 1 - al * A, 1 + al / A, -2 * cw, 1 - al / A); }
inline Coef highShelfQ (double fs, double f, double dB, double Q)
{ f = clampF (f, fs); const double A = std::pow (10.0, dB / 40.0);
  const double w = 2 * kPi * f / fs, cw = std::cos (w), sw = std::sin (w), tsa = 2.0 * std::sqrt (A) * (sw / (2 * Q));
  return norm (A * ((A + 1) + (A - 1) * cw + tsa), -2 * A * ((A - 1) + (A + 1) * cw), A * ((A + 1) + (A - 1) * cw - tsa),
               (A + 1) - (A - 1) * cw + tsa, 2 * ((A - 1) - (A + 1) * cw), (A + 1) - (A - 1) * cw - tsa); }
inline Coef lowShelfQ (double fs, double f, double dB, double Q)
{ f = clampF (f, fs); const double A = std::pow (10.0, dB / 40.0);
  const double w = 2 * kPi * f / fs, cw = std::cos (w), sw = std::sin (w), tsa = 2.0 * std::sqrt (A) * (sw / (2 * Q));
  return norm (A * ((A + 1) - (A - 1) * cw + tsa), 2 * A * ((A - 1) - (A + 1) * cw), A * ((A + 1) - (A - 1) * cw - tsa),
               (A + 1) + (A - 1) * cw + tsa, -2 * ((A - 1) + (A + 1) * cw), (A + 1) + (A - 1) * cw - tsa); }
inline Coef highShelfS (double fs, double f, double dB, double S)
{ f = clampF (f, fs); const double A = std::pow (10.0, dB / 40.0);
  const double w = 2 * kPi * f / fs, cw = std::cos (w), sw = std::sin (w);
  const double al = sw / 2.0 * std::sqrt ((A + 1.0 / A) * (1.0 / S - 1.0) + 2.0), tsa = 2.0 * std::sqrt (A) * al;
  return norm (A * ((A + 1) + (A - 1) * cw + tsa), -2 * A * ((A - 1) + (A + 1) * cw), A * ((A + 1) + (A - 1) * cw - tsa),
               (A + 1) - (A - 1) * cw + tsa, 2 * ((A - 1) - (A + 1) * cw), (A + 1) - (A - 1) * cw - tsa); }

// ---- "matched" designs: the digital magnitude follows the analogue prototype up to Nyquist, so bells and air shelves keep
// their shape at 44.1/48 kHz instead of being squashed near 20 kHz by the bilinear transform. Poles by impulse invariance,
// zeros solved so |H|^2 is exact at DC, at Nyquist and at one frequency in between (minimum phase).
template <class Mag2> inline Coef matched (double fs, double fp, double Qp, double fMatch, Mag2 mag2)
{
    const double wp = 2 * kPi * fp / fs, q = 1.0 / (2.0 * Qp), e = std::exp (-q * wp);
    const double a1 = q <= 1.0 ? -2.0 * e * std::cos (std::sqrt (1.0 - q * q) * wp)
                               : -(std::exp ((std::sqrt (q * q - 1.0) - q) * wp) + std::exp ((-std::sqrt (q * q - 1.0) - q) * wp));
    const double a2 = e * e;
    const double A0 = (1 + a1 + a2) * (1 + a1 + a2), A1 = (1 - a1 + a2) * (1 - a1 + a2), A2 = -4.0 * a2;
    const double fm = std::min (fMatch, 0.38 * fs), wm = 2 * kPi * fm / fs, sn = std::sin (0.5 * wm), p1 = sn * sn, p0 = 1.0 - p1, p2 = 4.0 * p0 * p1;
    const double B0 = A0 * mag2 (0.0), B1 = A1 * mag2 (0.5 * fs);
    const double B2 = ((A0 * p0 + A1 * p1 + A2 * p2) * mag2 (fm) - B0 * p0 - B1 * p1) / p2;
    const double r0 = std::sqrt (B0), r1 = std::sqrt (B1), W = 0.5 * (r0 + r1);
    Coef c; c.b0 = 0.5 * (W + std::sqrt (std::max (0.0, W * W + B2))); c.b1 = 0.5 * (r0 - r1); c.b2 = -B2 / (4.0 * c.b0); c.a1 = a1; c.a2 = a2;
    return c;
}
inline Coef peakM (double fs, double f, double Q, double dB)
{
    const double A = std::pow (10.0, dB / 40.0);
    return matched (fs, f, A * Q, f, [=] (double x) { const double u = x / f, d = (1 - u * u) * (1 - u * u); return (d + u * u * A * A / (Q * Q)) / (d + u * u / (A * A * Q * Q)); });
}
inline Coef highShelfM (double fs, double f, double dB, double Q)
{
    const double A = std::pow (10.0, dB / 40.0), sA = std::sqrt (A);
    return matched (fs, f * sA, Q, f, [=] (double x) { const double u = x / f, u2 = u * u, m = A * u2 / (Q * Q); const double n = (1 - A * u2) * (1 - A * u2) + m, d = (A - u2) * (A - u2) + m; return A * A * n / d; });
}
inline Coef lowShelfM (double fs, double f, double dB, double Q)
{
    const double A = std::pow (10.0, dB / 40.0), sA = std::sqrt (A);
    return matched (fs, f / sA, Q, f, [=] (double x) { const double u = x / f, u2 = u * u, m = A * u2 / (Q * Q); const double n = (A - u2) * (A - u2) + m, d = (1 - A * u2) * (1 - A * u2) + m; return A * A * n / d; });
}

// magnitude response in dB of a biquad at frequency f (for the GUI curve and tests)
inline double magDb (const Coef& c, double fs, double f)
{
    const double w = 2 * kPi * f / fs, c1 = std::cos (w), s1 = std::sin (w), c2 = std::cos (2 * w), s2 = std::sin (2 * w);
    const double nr = c.b0 + c.b1 * c1 + c.b2 * c2, ni = -(c.b1 * s1 + c.b2 * s2);
    const double dr = 1 + c.a1 * c1 + c.a2 * c2, di = -(c.a1 * s1 + c.a2 * s2);
    return 10.0 * std::log10 (std::max (1.0e-20, (nr * nr + ni * ni) / (dr * dr + di * di)));
}
} // namespace filt

// ------------------------------------------------------------------ smoothing helpers
struct OnePole
{
    double z = 0;
    inline double lp (double x, double a) { z = x + (z - x) * a; return z; } // a = exp(-2 pi fc/fs)
    static double coefHz (double fc, double fs) { return std::exp (-2.0 * kPi * std::min (fc, 0.45 * fs) / fs); }
};

struct Ramp // linear per-sample ramp: reaches the target after n samples and then holds it exactly
{
    double cur = 0, inc = 0, tgt = 0; int left = 0;
    void snap (double v) { cur = tgt = v; inc = 0; left = 0; }
    void setTarget (double t, int n) { if (t == tgt) return; tgt = t; left = std::max (1, n); inc = (t - cur) / (double) left; }
    inline double next() { if (left > 0) { if (--left == 0) cur = tgt; else cur += inc; } return cur; }
};

// Smooth a value towards a target once per control tick (tau in ms)
struct TickSmoother
{
    double cur = 0, target = 0, a = 0;
    void setup (double fs, double ms) { a = std::exp (-(double) kControlRate / (0.001 * ms * fs)); }
    void snap (double v) { cur = target = v; }
    inline double step() { cur = target + (cur - target) * a; if (std::fabs (cur - target) < 1.0e-9) cur = target; return cur; }
};

// ------------------------------------------------------------------ nonlinearities
// tanh split as x + (tanh(x) - x). Only the nonlinear remainder goes through first-order antiderivative anti-aliasing.
// Anti-aliasing the whole tanh would average neighbouring samples of the *clean* signal too, which costs 3 dB at fs/4 per
// stage and darkens the voice as stages pile up; done this way the linear part is untouched (flat to Nyquist, zero delay).
struct AdaaTanh
{
    double x1 = 0, F1 = 0;
    static inline double F (double x) // antiderivative of tanh(x) - x
    { const double ax = std::fabs (x); return ax + std::log1p (std::exp (-2.0 * ax)) - 0.6931471805599453 - 0.5 * x * x; }
    inline double process (double x)
    {
        const double dx = x - x1, Fx = F (x); double y;
        if (std::fabs (dx) < 1.0e-4) { const double m = 0.5 * (x + x1); y = std::tanh (m) - m; }
        else y = (Fx - F1) / dx;
        x1 = x; F1 = Fx;
        return x + y;
    }
    void prime (double x) { x1 = x; F1 = F (x); }
};

// Asymmetric (even-harmonic capable), small-signal-normalised saturator. drive >= 1, bias 0..0.5
struct Saturator
{
    AdaaTanh t; bool primed = false; double lastBias = -1, lastDrive = -1, tb = 0, norm = 1;
    double process (double x, double drive, double bias)
    {
        if (! primed) { t.prime (bias); primed = true; } // start from the silent operating point: no turn-on blip
        if (bias != lastBias || drive != lastDrive)
        { lastBias = bias; lastDrive = drive; tb = std::tanh (bias); norm = 1.0 / (drive * (1.0 - tb * tb)); }
        return (t.process (drive * x + bias) - tb) * norm;
    }
    void reset() { primed = false; }
};

struct DcBlock
{
    double x1 = 0, y1 = 0;
    inline double process (double x) { const double y = x - x1 + 0.9995 * y1; x1 = x; y1 = y; return y; }
    void reset() { x1 = y1 = 0; }
};

// ------------------------------------------------------------------ delay line (pre-allocated)
struct DelayLine
{
    std::vector<double> buf;
    int mask = 0, w = 0;
    void prepare (int maxSamples)
    {
        int n = 4; while (n < maxSamples + 4) n <<= 1;
        buf.assign ((size_t) n, 0.0); mask = n - 1; w = 0;
    }
    void reset() { std::fill (buf.begin(), buf.end(), 0.0); }
    inline void push (double x) { w = (w + 1) & mask; buf[(size_t) w] = x; }
    inline double tap (int d) const { return buf[(size_t) ((w - d) & mask)]; }
    inline double readH (double d) const // 4-point Hermite interpolation, d >= 2: keeps the top end of modulated lines
    {
        const int i = (int) d; const double f = d - i;
        const double a = tap (i - 1), b = tap (i), c = tap (i + 1), e = tap (i + 2);
        const double c1 = 0.5 * (c - a), c2 = a - 2.5 * b + 2.0 * c - 0.5 * e, c3 = 0.5 * (e - a) + 1.5 * (b - c);
        return ((c3 * f + c2) * f + c1) * f + b;
    }
    inline double read (double d) const // linear interpolation, d in samples (>= 1 recommended)
    {
        const int i = (int) d; const double f = d - i;
        return buf[(size_t) ((w - i) & mask)] * (1.0 - f) + buf[(size_t) ((w - i - 1) & mask)] * f;
    }
};

// 8-point windowed-sinc fractional reader (needs 4 samples of "future": delay >= 4). At an integer delay it is an exact copy.
struct SincTable
{
    static constexpr int kPhases = 512, kTaps = 8;
    double h[(kPhases + 1) * kTaps];
    SincTable()
    {
        for (int p = 0; p <= kPhases; ++p)
        {
            const double f = (double) p / kPhases; double sum = 0;
            for (int k = 0; k < kTaps; ++k)
            {
                const double x = (double) (k - 3) - f, px = kPi * x, sinc = std::fabs (x) < 1.0e-9 ? 1.0 : std::sin (px) / px;
                const double w = std::fabs (x) >= 4.0 ? 0.0 : 0.5 + 0.5 * std::cos (kPi * x / 4.0);
                h[p * kTaps + k] = sinc * w; sum += h[p * kTaps + k];
            }
            for (int k = 0; k < kTaps; ++k) h[p * kTaps + k] /= sum;
        }
    }
    static const SincTable& get() { static const SincTable t; return t; }
};

inline int choiceCount (const char* s) { int n = 1; for (; *s; ++s) if (*s == '|') ++n; return n; }
} // namespace mk
