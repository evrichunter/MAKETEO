// MAKETEO headless validation (no JUCE).
//   mk_dsp_test                 run everything
//   mk_dsp_test <section>...    run some sections: params modules tune dynamics tone fx routing blocks clicks stress cpu
//   mk_dsp_test --docs          print docs/PARAMETERS.md
#include "DSP/Engine.h"
#include "Presets.h"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <map>
#include <memory>
#include <random>
#include <string>

// counts heap allocations so the test can prove that process() makes none
#include <atomic>
#include <cstdlib>
#include <new>
static std::atomic<long> gAllocs { 0 };
void* operator new (std::size_t n) { ++gAllocs; if (void* p = std::malloc (n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete (void* p) noexcept { std::free (p); }
void operator delete (void* p, std::size_t) noexcept { std::free (p); }

using namespace mk;
using Vec = std::vector<float>;
static int fails = 0, checks = 0;
#define CHECK(cond, ...) do { ++checks; if (cond) std::printf ("  PASS  "); else { std::printf ("  FAIL  "); ++fails; } std::printf (__VA_ARGS__); std::printf ("\n"); } while (0)

// ------------------------------------------------------------------ rig
static std::map<std::string, int>& idMap() { static std::map<std::string, int> m; if (m.empty()) for (int i = 0; i < kNumParams; ++i) m[paramSpecs()[i].id] = i; return m; }
static const char* kByp[] = { "at_byp", "rd_byp", "hw_byp", "u47_byp", "rv_byp", "eq_byp", "dh_byp", "dl_byp", "fet_byp", "la_byp", "ssl_byp", "mg_byp" };
static const char* kParOn[] = { "rvb_on", "dly_on", "ny_on", "br_on", "dbl_on", "tb_on" };
static const char* kParMix[] = { "rvb_mix", "dly_mix", "ny_mix", "br_mix", "dbl_mix", "tb_mix" };
struct Rig
{
    std::unique_ptr<Engine> e = std::make_unique<Engine>(); // on the heap: the engine is larger than the 1 MB Windows stack
    float v[kNumParams]; double fs;
    explicit Rig (double sr = 48000, bool allOff = true) : fs (sr)
    {
        e->prepare (fs); for (int i = 0; i < kNumParams; ++i) v[i] = paramSpecs()[i].def;
        if (allOff) { for (auto* b : kByp) set (b, 1); for (auto* b : kParOn) set (b, 0); set ("out_safe", 0); }
        apply();
    }
    Rig& set (const char* id, double x) { v[idMap().at (id)] = (float) x; return *this; }
    void preset (int i) { int n; const auto* p = factoryPresets (n); for (int k = 0; k < kNumParams; ++k) v[k] = paramSpecs()[k].def; for (int k = 0; k < p[i].count; ++k) set (p[i].values[k].id, p[i].values[k].value); apply(); }
    Rig& apply (bool snap = true) { e->setParams (v, snap); return *this; }
    void run (Vec& l, Vec* r = nullptr, int block = 128)
    {
        for (size_t p = 0; p < l.size(); p += (size_t) block)
        { const int m = (int) std::min<size_t> ((size_t) block, l.size() - p); float* ptr[2] = { l.data() + p, r ? r->data() + p : nullptr }; e->setParams (v); e->process (ptr, r ? 2 : 1, m); }
    }
};
// ------------------------------------------------------------------ signals and measurements
static Vec sine (double fs, double f, double a, int n) { Vec x ((size_t) n); for (int i = 0; i < n; ++i) x[(size_t) i] = (float) (a * std::sin (2 * kPi * f * i / fs)); return x; }
static Vec noise (int n, float a, unsigned seed = 1) { std::mt19937 g (seed); std::uniform_real_distribution<float> d (-a, a); Vec x ((size_t) n); for (auto& s : x) s = d (g); return x; }
static double peak (const Vec& a, size_t from = 0) { double m = 0; for (size_t i = from; i < a.size(); ++i) m = std::max (m, (double) std::fabs (a[i])); return m; }
static double rms (const Vec& a, size_t from = 0, size_t to = ~(size_t) 0) { to = std::min (to, a.size()); double s = 0; for (size_t i = from; i < to; ++i) s += a[i] * (double) a[i]; return std::sqrt (s / (double) std::max<size_t> (1, to - from)); }
static double maxDiff (const Vec& a, const Vec& b, size_t from = 0) { double m = 0; for (size_t i = from; i < a.size(); ++i) m = std::max (m, (double) std::fabs (a[i] - b[i])); return m; }
static bool finite (const Vec& a) { for (float x : a) if (! std::isfinite (x)) return false; return true; }
static double level (const Vec& x, double fs, double f, size_t skip)
{ double re = 0, im = 0; for (size_t i = skip; i < x.size(); ++i) { const double p = 2 * kPi * f * (double) i / fs; re += x[i] * std::cos (p); im += x[i] * std::sin (p); } return 2.0 * std::sqrt (re * re + im * im) / (double) (x.size() - skip); }
static double gainAt (Rig& g, double f, double a = 1.0e-3) { g.e->reset(); auto y = sine (g.fs, f, a, (int) (g.fs * 0.6)); const auto x = y; g.run (y); const size_t s = (size_t) (g.fs * 0.3); return linToDb (level (y, g.fs, f, s) / level (x, g.fs, f, s)); }
static double cents (double f, double ref) { return 1200.0 * std::log2 (f / ref); }

// Synthetic singer: additive glottal source through moving formants, with jitter, shimmer and breath. f0(t) is exact ground truth.
struct Singer { std::vector<double> f0; Vec x; };
template <class F> static Singer sing (double fs, double sec, F f0, double amp = 0.2, bool female = false, unsigned seed = 3)
{
    Singer s; const int n = (int) (fs * sec); s.x.resize ((size_t) n); s.f0.resize ((size_t) n);
    std::mt19937 g (seed); std::normal_distribution<double> nd; double ph = 0, jit = 0, shim = 0, br = 0; const double k = female ? 1.17 : 1.0;
    for (int i = 0; i < n; ++i)
    {
        const double t = i / fs; jit += (nd (g) - jit) * 0.002; shim += (nd (g) - shim) * 0.002; const double f = f0 (t) * (1.0 + 0.02 * jit * 0.03); s.f0[(size_t) i] = f0 (t);
        ph += f / fs; ph -= std::floor (ph); if (f <= 1.0) { s.x[(size_t) i] = (float) (amp * 0.02 * nd (g)); continue; }
        const double mv = 0.5 + 0.5 * std::sin (2 * kPi * 0.7 * t), F1 = k * (450 + 300 * mv), F2 = k * (1200 + 700 * (1 - mv)), F3 = k * 2700; double y = 0;
        const int H = std::min (48, (int) (9000 / f));
        // Chebyshev recurrence keeps the additive bank cheap
        const double c = 2 * std::cos (2 * kPi * ph); double s1 = std::sin (2 * kPi * ph), s0 = 0;
        for (int h = 1; h <= H; ++h)
        { const double fh = h * f, e = (0.25 + 2.2 / (1 + std::pow ((fh - F1) / 90, 2)) + 1.6 / (1 + std::pow ((fh - F2) / 120, 2)) + 0.9 / (1 + std::pow ((fh - F3) / 200, 2))) / h; y += e * s1; const double nx = c * s1 - s0; s0 = s1; s1 = nx; }
        br += (nd (g) - br) * 0.5; s.x[(size_t) i] = (float) (amp * (y * 0.45 * (1 + 0.05 * shim) + 0.006 * br));
    }
    return s;
}
// Independent pitch meter (long-window normalised autocorrelation, non-causal). Returns Hz; clarity in *q.
static double pitchAt (const Vec& x, double fs, size_t c, double guess, double* q = nullptr)
{
    const int W = (int) std::max (0.02 * fs, 3 * fs / guess); const int lo = (int) (fs / guess * 0.80), hi = (int) (fs / guess * 1.25) + 1; double best = -1, bt = 0; std::vector<double> v ((size_t) (hi - lo + 1));
    for (int L = lo; L <= hi; ++L) { double s = 0, e = 0; const size_t a = c - (size_t) (W / 2 + L / 2); for (int j = 0; j < W; ++j) { const double p = x[a + (size_t) j], r = x[a + (size_t) (j + L)]; s += p * r; e += p * p + r * r; } v[(size_t) (L - lo)] = 2 * s / (e + 1e-15); }
    for (int i = 1; i + 1 < (int) v.size(); ++i) if (v[(size_t) i] > best) { best = v[(size_t) i]; const double a = v[(size_t) i - 1], b = v[(size_t) i], d = v[(size_t) i + 1], den = a - 2 * b + d; bt = lo + i + (std::fabs (den) > 1e-14 ? 0.5 * (a - d) / den : 0); }
    if (q) *q = best;
    return fs / bt;
}
struct TuneStat { double mean = 0, p95 = 0, q = 0, minq = 1; int n = 0; };
template <class G> static TuneStat tuneStat (const Vec& y, double fs, G want, double from, double to)
{
    std::vector<double> e; TuneStat s; for (double t = from; t < to; t += 0.012) { double q; const double w = want (t), f = pitchAt (y, fs, (size_t) (t * fs), w, &q); e.push_back (cents (f, w)); s.q += q; s.minq = std::min (s.minq, q); }
    for (double c : e) s.mean += c;
    s.mean /= (double) e.size(); std::vector<double> a; for (double c : e) a.push_back (std::fabs (c));
    std::sort (a.begin(), a.end()); s.p95 = a[(size_t) (0.95 * (double) (a.size() - 1))]; s.q /= (double) e.size(); s.n = (int) e.size(); return s;
}
static double note (double m) { return 440.0 * std::pow (2.0, (m - 69) / 12.0); }
static Rig tuner (double fs = 48000) { Rig g (fs); g.set ("at_byp", 0).set ("at_mode", 1).set ("at_scale", 0); return g; }

// ================================================================== sections
static void tParams()
{
    bool ok = true; std::map<std::string, int> seen;
    for (int i = 0; i < kNumParams; ++i)
    { const auto& s = paramSpecs()[i]; if (seen[s.id]++) ok = false; const double hi = s.kind == K_CHOICE ? choiceCount (s.choices) - 1 : s.hi; if (s.def < s.lo - 1e-6 || s.def > hi + 1e-6 || (s.map == M_LOG && s.lo <= 0)) ok = false; }
    CHECK (ok, "%d parameters: unique IDs, defaults in range", (int) kNumParams);
    int n, bad = 0, song = 0; const auto* pr = factoryPresets (n);
    for (int i = 0; i < n; ++i) for (int k = 0; k < pr[i].count; ++k)
    {
        auto it = idMap().find (pr[i].values[k].id); if (it == idMap().end()) { ++bad; std::printf ("   unknown id %s\n", pr[i].values[k].id); continue; }
        const auto& s = paramSpecs()[it->second]; const double hi = s.kind == K_CHOICE ? choiceCount (s.choices) - 1 : s.hi; if (pr[i].values[k].value < s.lo - 1e-6 || pr[i].values[k].value > hi + 1e-6) { ++bad; std::printf ("   out of range %s\n", s.id); }
        if (isSessionParam (it->second)) ++song;
    }
    CHECK (n == 11 && bad == 0, "%d factory presets, every ID and value valid", n);
    CHECK (song == 0, "no preset touches key, scale, voice type, mic level or gate (they belong to the song and the singer)");
}
static void tModules()
{
    const double fs = 48000; auto src = sing (fs, 1.0, [] (double) { return 200.0; });
    { Rig g; auto y = src.x; g.run (y); CHECK (maxDiff (src.x, y) == 0.0, "everything bypassed: output is bit-identical to the input"); }
    for (auto* m : { "rd_byp", "hw_byp", "u47_byp", "rv_byp", "eq_byp", "dh_byp", "dl_byp", "fet_byp", "la_byp", "ssl_byp", "mg_byp", "at_byp" })
    {
        Rig g; g.set (m, 0).set ("eq3_gain", 6).set ("ssl_hmf_gain", 8).set ("mg_160", 8).set ("dh_thr", -60).set ("dl_thr", -60).set ("dh_sens", 1).set ("dl_sens", 1).set ("at_mode", 1).set ("at_trans", 1).apply();
        auto y = src.x; g.run (y); CHECK (finite (y) && maxDiff (src.x, y, 9600) > 1e-3, "%-8s processes audio (max difference %.3f)", m, maxDiff (src.x, y, 9600));
    }
    for (int i = 0; i < 6; ++i) { Rig g; g.set (kParOn[i], 1).set (kParMix[i], 1).apply(); auto l = src.x, r = src.x; g.run (l, &r); CHECK (finite (l) && maxDiff (src.x, l) > 1e-3, "%-8s processes audio (max difference %.3f)", kParOn[i], maxDiff (src.x, l)); }
    // latency: a click must come out on the same sample through every module
    for (auto* m : { "rd_byp", "hw_byp", "u47_byp", "rv_byp", "eq_byp", "dh_byp", "dl_byp", "fet_byp", "la_byp", "ssl_byp", "mg_byp" })
    { Rig g; g.set (m, 0).set ("eq3_gain", 6).set ("ssl_hmf_gain", 6).set ("mg_5k", 4).apply(); Vec y (4000, 0.f); y[1000] = 0.5f; g.run (y); size_t a = 0, b = 0; double mx = 0; for (size_t i = 0; i < y.size(); ++i) { if (a == 0 && std::fabs (y[i]) > 1e-4) a = i; if (std::fabs (y[i]) > mx) { mx = std::fabs (y[i]); b = i; } } CHECK (a == 1000 && b == 1000, "%-8s latency: first output and peak at sample +%d / +%d", m, (int) a - 1000, (int) b - 1000); }
    { Rig g; g.set ("at_byp", 0).apply(); Vec y (4000, 0.f); y[1000] = 0.5f; g.run (y); size_t b = 0; for (size_t i = 0; i < y.size(); ++i) if (std::fabs (y[i]) > std::fabs (y[b])) b = i; CHECK (b == 1004 && Engine::latencySamples() == 0, "autotune on, unvoiced sound: +%d samples (%.2f ms); reported latency %d", (int) b - 1000, (b - 1000) / 48.0, Engine::latencySamples()); }
    { Rig g; g.set ("in_mode", 1).apply(); auto l = src.x; Vec r (l.size(), 0.f); g.run (l, &r); CHECK (maxDiff (l, r, 100) == 0 && rms (r) > 0.01, "input channel LEFT: a mic on one side is centred"); }
}
static void tTune()
{
    const double fs = 48000;
    { // steady notes, 35 cents flat or sharp, over the whole vocal range
        double worstMean = 0, worst95 = 0, worstQ = 1; bool ok = true;
        for (int m = 41; m <= 81; m += 4) for (int sgn = -1; sgn <= 1; sgn += 2)
        {
            const double f = note (m + 0.35 * sgn); auto s = sing (fs, 0.8, [&] (double) { return f; }, 0.2, m > 58); double q0 = 0; pitchAt (s.x, fs, (size_t) (0.5 * fs), f, &q0);
            auto g = tuner(); g.apply(); g.run (s.x); auto st = tuneStat (s.x, fs, [&] (double) { return note (m); }, 0.15, 0.7);
            worstMean = std::max (worstMean, std::fabs (st.mean)); worst95 = std::max (worst95, st.p95); worstQ = std::min (worstQ, st.minq); if (std::fabs (st.mean) > 3 || st.p95 > 8 || st.minq < 0.97) { ok = false; std::printf ("   note %d%+d: mean %.1f p95 %.1f clarity %.3f/%.3f (in %.3f)\n", m, 35 * sgn, st.mean, st.p95, st.q, st.minq, q0); }
        }
        CHECK (ok, "22 off-key notes 87..880 Hz -> in tune: worst mean error %.1f ct, worst p95 %.1f ct, lowest clarity %.3f", worstMean, worst95, worstQ);
    }
    { // vibrato flattened by hard tune, kept by natural mode
        auto f = [] (double t) { return note (57 + 0.35 * std::sin (2 * kPi * 5.5 * t)); };
        auto s = sing (fs, 1.6, f); auto h = s.x, nat = s.x; { auto g = tuner(); g.apply(); g.run (h); }
        { Rig g; g.set ("at_byp", 0).set ("at_vib", 1).set ("at_retune", 60).apply(); g.run (nat); }
        auto a = tuneStat (h, fs, [] (double) { return note (57); }, 0.3, 1.5), b = tuneStat (nat, fs, [] (double) { return note (57); }, 0.5, 1.5);
        CHECK (a.p95 < 12, "HARD TUNE: +-35 ct vibrato reduced to %.1f ct (p95)", a.p95); CHECK (b.p95 > 22, "NATURAL: vibrato survives (%.1f ct p95)", b.p95);
    }
    { // C major: a melody sung badly must land on scale notes; octave errors would show as huge deviations
        const double mel[] = { 48.4, 50.3, 52.4, 53.3, 55.4, 57.3, 59.3, 60.3, 57.4, 53.4, 48.3 }; const int tgt[] = { 48, 50, 52, 53, 55, 57, 59, 60, 57, 53, 48 };
        auto f = [&] (double t) { const int i = std::min (10, (int) (t / 0.3)); return note (mel[i]); }; auto s = sing (fs, 3.3, f); auto g = tuner(); g.set ("at_scale", 1).set ("at_key", 0).apply(); g.run (s.x);
        double w = 0; for (int i = 0; i < 11; ++i) { auto st = tuneStat (s.x, fs, [&] (double) { return note (tgt[i]); }, 0.3 * i + 0.08, 0.3 * i + 0.26); w = std::max (w, std::fabs (st.mean)); if (std::fabs (st.mean) > 6) std::printf ("   note %d: %.1f ct\n", i, st.mean); } CHECK (w < 6, "11-note melody in C major: worst note %.1f ct from the scale", w);
    }
    { // tracker against ground truth on a wide glide: speed and octave errors
        double worst = 0; int bad = 0, n = 0; double lat = 0;
        for (int v = 0; v < 2; ++v)
        {
            auto f = [&] (double t) { return t < 0.05 ? 0.0 : (v ? 190 : 90) * std::pow (2.0, 1.6 * 0.5 * (1 - std::cos (2 * kPi * 0.4 * t))) * std::pow (2.0, 0.3 / 12 * std::sin (2 * kPi * 5.8 * t)); };
            auto s = sing (fs, 2.5, f, 0.15, v == 1); PitchTracker p; p.prepare (fs); double first = -1;
            for (size_t i = 0; i < s.x.size(); ++i) if (p.feed (s.x[i]) && p.voiced) { if (first < 0 && s.f0[i] > 0) first = i / fs - 0.05; if (i > fs * 0.1) { const double e = std::fabs (cents (p.hz, s.f0[i])); ++n; if (e > 100) ++bad; else worst = std::max (worst, e); } }
            lat = std::max (lat, first);
        }
        CHECK (bad == 0 && n > 3000, "tracker on 90-580 Hz glides with vibrato: %d octave/gross errors in %d readings, worst lag error %.0f ct", bad, n, worst); CHECK (lat < 0.030, "a sung note is recognised %.1f ms after it starts", lat * 1000);
    }
    for (double f0 : { 110.0, 160.0, 250.0, 400.0 }) // monitoring delay while correcting
    {
        auto s = sing (fs, 1.0, [&] (double) { return f0 * 1.018; }); auto g = tuner(); g.apply(); double sum = 0, mx = 0; int n = 0; for (size_t i = 0; i < s.x.size(); i += 32) { float* p[1] = { s.x.data() + i }; g.e->process (p, 1, 32); const double d = g.e->meters[MT_AT_DELAY].load(); sum += d; mx = std::max (mx, d); ++n; }
        CHECK (sum / n < 700.0 / f0 && mx < 1100.0 / f0 + 0.6, "monitoring delay while tuning %3.0f Hz: average %.1f ms, max %.1f ms", f0, sum / n, mx);
    }
    { // transposition and formants
        auto s = sing (fs, 1.0, [] (double) { return 150.0; }); for (int st : { -12, -5, 7, 12 }) { auto y = s.x; auto g = tuner(); g.set ("at_scale", 0).set ("at_trans", st).apply(); g.run (y); const double tg = note (std::round (69 + 12 * std::log2 (150.0 / 440)) + st); auto r = tuneStat (y, fs, [&] (double) { return tg; }, 0.2, 0.8); CHECK (std::fabs (r.mean) < 6 && r.q > 0.9, "transpose %+d st: %.1f ct error, clarity %.3f", st, r.mean, r.q); }
        auto cen = [&] (const Vec& y) { double a = 0, b = 0; for (double f = 100; f < 5000; f += 25) { double l = level (y, fs, f, 24000); l *= l; a += l; b += l * f; } return b / a; };
        auto run = [&] (double tr, double sh, int fc) { auto y = s.x; auto g = tuner(); g.set ("at_trans", tr).set ("at_fshift", sh).set ("at_fcorr", fc).apply(); g.run (y); CHECK (finite (y) && peak (y) < 1.5, "   formant stage stable (transpose %+.0f, shift %+.0f)", tr, sh); return cen (y); };
        const double c0 = run (0, 0, 0), up = run (0, 5, 0), dn = run (0, -5, 0), t7 = run (7, 0, 0), t7f = run (7, 0, 1);
        CHECK (up > c0 * 1.1 && dn < c0 * 0.92, "formant shift moves the timbre: centroid %.0f / %.0f / %.0f Hz at -5 / 0 / +5 st", dn, c0, up); CHECK (std::fabs (t7f - c0) < std::fabs (t7 - c0), "formant correction at +7 st: centroid %.0f Hz (without: %.0f, original %.0f)", t7f, t7, c0);
    }
    { auto y = noise (48000, 0.1f), x = y; auto g = tuner(); g.apply(); g.run (y); double e = 0, p = 0; for (size_t i = 100; i < y.size(); ++i) { e += std::pow (y[i] - x[i - 4], 2); p += x[i] * x[i]; } CHECK (e / p < 1e-6, "noise (breath, 's') passes untouched: error %.0f dB", 10 * std::log10 (e / p + 1e-20)); }
    for (double sr : { 44100.0, 88200.0, 96000.0 }) { auto s = sing (sr, 0.8, [] (double) { return note (57.35); }); auto g = tuner (sr); g.apply(); g.run (s.x); auto st = tuneStat (s.x, sr, [] (double) { return note (57); }, 0.2, 0.7); CHECK (std::fabs (st.mean) < 3, "%.1f kHz: %.1f ct mean error", sr / 1000, st.mean); }
}
static void tDynamics()
{
    const double fs = 48000;
    { Vec x; for (double a : { 0.05, 0.2, 0.05, 0.2 }) { auto s = sing (fs, 2.0, [] (double) { return 180.0; }, a); x.insert (x.end(), s.x.begin(), s.x.end()); } auto y = x; Rig g; g.set ("rd_byp", 0).set ("rd_range", 12).set ("rd_up", 12).set ("rd_down", 12).apply(); g.run (y);
      auto spread = [&] (const Vec& v) { return std::fabs (linToDb (rms (v, 144000, 190000) / rms (v, 240000, 286000))); }; const double b = spread (x), a = spread (y); CHECK (a < b * 0.45, "rider: loud/soft difference %.1f dB -> %.1f dB", b, a); }
    { Rig g; g.set ("rd_byp", 0).apply(); auto y = noise (96000, 0.0006f); const auto x = y; g.run (y); CHECK (rms (y, 48000) < rms (x, 48000) * 1.05, "rider never lifts room noise"); }
    { Rig g; g.set ("gate_on", 1).apply(); auto y = noise (96000, 0.0008f); const double b = rms (y, 48000); g.run (y); auto s = sing (fs, 1, [] (double) { return 180.0; }), t = s; g.run (t.x); CHECK (linToDb (rms (y, 48000) / b) < -20 && maxDiff (s.x, t.x, 4800) < 1e-3, "gate: room noise %.0f dB, voice untouched", linToDb (rms (y, 48000) / b)); }
    for (int hi = 0; hi < 2; ++hi)
    {
        const char* p = hi ? "dh" : "dl"; auto id = [&] (const char* s) { return std::string (p) + s; }; const double f = hi ? 7000 : 3800; Rig g; g.set (id ("_byp").c_str(), 0).set (id ("_range").c_str(), 8).apply();
        auto ess = sine (fs, f, 0.12, 48000); const auto e0 = ess; g.run (ess); const double cut = linToDb (rms (ess, 24000) / rms (e0, 24000)); g.e->reset(); auto s = sing (fs, 1, [] (double) { return 180.0; }), t = s; g.run (t.x); const double v = linToDb (rms (t.x, 24000) / rms (s.x, 24000));
        CHECK (cut < -5 && std::fabs (v) < 0.5, "de-esser %s: sibilance %.1f dB, sung vowel %.2f dB", hi ? "HIGH" : "LOW ", cut, v);
    }
    { Rig g; g.set ("fet_byp", 0).set ("fet_color", 0).set ("fet_in", 12).set ("fet_rel", 0.5).apply(); auto a = sine (fs, 1000, 0.5, 48000), b = sine (fs, 1000, 0.05, 48000); g.run (a); g.e->reset(); g.run (b); const double r = linToDb (rms (a, 24000) / rms (b, 24000)); CHECK (r < 11 && r > 3, "1176 4:1: 20 dB input difference -> %.1f dB", r);
      auto rel = [&] (double k) { Rig h; h.set ("fet_byp", 0).set ("fet_color", 0).set ("fet_in", 12).set ("fet_rel", k).apply(); auto x = sine (fs, 1000, 0.6, 24000), y = sine (fs, 1000, 0.02, 4800); h.run (x); h.run (y); return rms (y, 2400); }; CHECK (rel (1.0) > rel (0.0) * 1.5, "1176 release knob: 7 is faster than 1"); }
    { Rig g; g.set ("la_byp", 0).set ("la_color", 0).set ("la_gain", 0).set ("la_pr", 0.6).apply(); auto a = sine (fs, 500, 0.4, 96000); const double i = rms (a, 48000); g.run (a); const double gr = linToDb (rms (a, 48000) / i); CHECK (gr < -5 && gr > -25, "LA-2A at 60 %%: %.1f dB", gr); }
    { Rig g; g.set ("out_safe", 1).set ("out_trim", 18).apply(); auto s = sing (fs, 1, [] (double) { return 150.0; }, 0.4); g.run (s.x); CHECK (peak (s.x) < 1.0, "output safety: +18 dB overload peaks at %.2f dBFS", linToDb (peak (s.x))); Rig h; h.set ("out_safe", 1).apply(); auto q = sing (fs, 1, [] (double) { return 150.0; }, 0.15), r = q; h.run (r.x); CHECK (peak (q.x) < 0.7 && maxDiff (q.x, r.x) == 0, "output safety: normal level is bit-identical"); }
}
static void tTone()
{
    const double fs = 48000;
    { Rig g; double w = 0; for (auto* m : { "hw_byp", "u47_byp", "fet_byp", "la_byp" }) g.set (m, 0); g.set ("u47_pres", 0).set ("u47_prox", 0).set ("u47_body", 0).set ("fet_in", 0).set ("la_gain", 0).set ("la_pr", 0).set ("hw_drive", 1).set ("hw_sat", 1).set ("fet_color", 1).set ("la_color", 1).set ("u47_color", 1).apply(); const double r = gainAt (g, 1000); for (double f : { 5000., 10000., 12000. }) w = std::max (w, std::fabs (gainAt (g, f) - r)); const double t = gainAt (g, 18000) - r; CHECK (w < 0.8 && t > -1.8, "four saturators in series keep the top end: %.2f dB up to 12 kHz, %.2f dB at 18 kHz (only the U47 roll-off)", w, t); }
    { Rig g (fs, false); g.set ("at_byp", 1).set ("rd_byp", 1).apply(); const double r = gainAt (g, 1000), a = gainAt (g, 10000) - r, b = gainAt (g, 16000) - r; CHECK (a > -0.5 && b > -1.5, "DEFAULT chain is not dull: %+.1f dB at 10 kHz, %+.1f dB at 16 kHz (v1.1 measured -5.7 / -14 dB)", a, b); }
    double w = 0; for (double f : { 60., 200., 1000., 5000., 12000. }) for (double gn : { -18., 9., 24. }) { Rig g; g.set ("eq_byp", 0).set ("eq1_on", 0).set ("eq4_freq", f).set ("eq4_gain", gn).set ("eq4_q", 1.4).apply(); w = std::max (w, std::fabs (gainAt (g, f) - gn)); } CHECK (w < 0.6, "EQ bell: centre gain within %.2f dB at every frequency", w);
    { auto ana = [] (double f, double f0, double Q, double dB) { const double A = std::pow (10., dB / 40), u = f / f0, d = std::pow (1 - u * u, 2); return 10 * std::log10 ((d + u * u * A * A / Q / Q) / (d + u * u / (A * A * Q * Q))); }; double m = 0, rb = 0; for (double f = 100; f < 21000; f *= 1.1) { m = std::max (m, std::fabs (filt::magDb (filt::peakM (fs, 12000, 0.8, 8), fs, f) - ana (f, 12000, 0.8, 8))); rb = std::max (rb, std::fabs (filt::magDb (filt::peaking (fs, 12000, 0.8, 8), fs, f) - ana (f, 12000, 0.8, 8))); } CHECK (m < 1.0, "12 kHz bell follows the analogue curve within %.2f dB (bilinear design: %.1f dB)", m, rb); }
    { bool st = true; for (double sr : { 44100., 96000. }) for (int t = 0; t < 6; ++t) for (double f = 20; f <= 20000; f *= 1.35) for (double q : { 0.1, 0.71, 4., 18. }) for (double gn : { -24., -3., 6., 24. }) { const auto c = ParamEQ8::coefFor (sr, t, f, gn, q); if (! (std::fabs (c.a2) < 1.0 && std::fabs (c.a1) < 1.0 + c.a2 + 1e-9) || ! std::isfinite (c.b0 + c.b1 + c.b2)) st = false; } CHECK (st, "EQ: every type / frequency / Q / gain combination is stable"); }
    { Rig g; g.set ("eq_byp", 0).set ("eq1_freq", 100).apply(); const double a = gainAt (g, 25), b = gainAt (g, 1000); CHECK (a < -20 && std::fabs (b) < 0.2, "high-pass 100 Hz: %.1f dB at 25 Hz, %.2f dB at 1 kHz", a, b); }
    { Rig g; g.set ("mg_byp", 0).set ("mg_air", 8).set ("mg_airf", 3).apply(); const double a = gainAt (g, 1000), b = gainAt (g, 15000); CHECK (b > 4 && a < 1.2, "Air Band 20 kHz: %+.1f dB at 15 kHz, %+.1f dB at 1 kHz", b, a); }
    { Rig g; g.set ("ssl_byp", 0).set ("ssl_hf_gain", 6).set ("ssl_lf_gain", -6).set ("ssl_hpf_on", 1).set ("ssl_hpf_freq", 80).apply(); CHECK (gainAt (g, 14000) > 4.5 && gainAt (g, 20) < -25, "SSL: HF %+.1f dB, 18 dB/oct high-pass %.0f dB at 20 Hz", gainAt (g, 14000), gainAt (g, 20)); }
}
static void tFx()
{
    const double fs = 48000;
    for (int a = 0; a < 8; ++a)
    {
        Rig g; g.set ("rvb_on", 1).set ("rvb_mix", 1).set ("rvb_algo", a).set ("rvb_decay", 2).set ("rvb_hishelf", 0).set ("rvb_bassmult", 1).set ("rvb_pre", 0).apply(); auto l = noise ((int) (4 * fs), 0.2f); for (size_t i = 24000; i < l.size(); ++i) l[i] = 0; auto r = l; const auto x = l; g.run (l, &r);
        const double e1 = linToDb (rms (l, 28800, 38400)), e2 = linToDb (rms (l, 76800, 86400)), rt = 60.0 / ((e1 - e2) / 1.0); double c = 0, p = 0, q = 0; for (size_t i = 30000; i < 90000; ++i) { c += l[i] * r[i]; p += l[i] * l[i]; q += r[i] * r[i]; }
        CHECK (rt > 1.4 && rt < 2.6 && std::fabs (c / std::sqrt (p * q)) < 0.3, "reverb %d: RT60 %.2f s for 2.0 s asked, L/R correlation %.2f", a, rt, c / std::sqrt (p * q));
        auto s = sing (fs, 2.5, [] (double) { return 200.0; }), d = s; auto rr = s.x; g.e->reset(); g.run (s.x, &rr); Vec wet = s.x; for (size_t i = 0; i < wet.size(); ++i) wet[i] -= d.x[i]; const double lv = linToDb (rms (wet, 72000) / rms (d.x, 72000)); CHECK (std::fabs (lv) < 5, "   return level at 100 %%: %+.1f dB versus the voice", lv);
    }
    { // each tail control must do what its name says
        auto tail = [&] (const char* id, double v, double f, size_t from, size_t to) { Rig g; g.set ("rvb_on", 1).set ("rvb_mix", 1).set ("rvb_algo", 2).set ("rvb_decay", 2).set ("rvb_pre", 0).set ("rvb_lc", 20).set ("rvb_mod", 0).set (id, v).apply(); auto l = noise (72000, 0.2f); for (size_t i = 9600; i < l.size(); ++i) l[i] = 0; g.run (l); Biquad b; const auto c = filt::bandpass (fs, f, 1.0); double e = 0; for (size_t i = 0; i < to; ++i) { const double y = b.process (l[i], c); if (i >= from) e += y * y; } return 10 * std::log10 (e + 1e-20); };
        const double b1 = tail ("rvb_bassmult", 2, 150, 48000, 72000) - tail ("rvb_bassmult", 0.5, 150, 48000, 72000), h1 = tail ("rvb_hishelf", 0, 9000, 30000, 48000) - tail ("rvb_hishelf", -18, 9000, 30000, 48000);
        CHECK (b1 > 6 && h1 > 6, "reverb Bass Mult and High Shelf shape the tail: %+.0f dB of bass, %+.0f dB of treble", b1, h1);
        auto rise = [&] (double v) { Rig g; g.set ("rvb_on", 1).set ("rvb_mix", 1).set ("rvb_algo", 2).set ("rvb_pre", 0).set ("rvb_attack", v).apply(); Vec l (24000, 0.f); l[0] = 0.9f; g.run (l); l[0] = 0; double t = 0, h = 0; for (float x : l) t += x * x; size_t i = 0; while (h < 0.3 * t) { h += l[i] * l[i]; ++i; } return i / 48.0; };
        CHECK (rise (1) > rise (0) + 10, "reverb Attack: 30 %% of the energy arrives at %.0f ms (0 %%) or %.0f ms (100 %%)", rise (0), rise (1));
    }
    { Rig g; g.set ("dly_on", 1).set ("dly_mix", 1).set ("dly_sync", 1).set ("dly_div", 1).set ("dly_pp", 0).set ("dly_mod", 0).set ("dly_analog", 0).set ("dly_fb", 0.5); g.e->setTempo (100); g.apply(); Vec l (96000, 0.f); l[100] = 0.8f; auto r = l; g.run (l, &r); size_t b = 1000; for (size_t i = 1000; i < 40000; ++i) if (std::fabs (l[i]) > std::fabs (l[b])) b = i; CHECK (std::abs ((int) b - 100 - 28800) < 12, "delay 1/4 at 100 BPM: %.1f ms (600.0 expected)", (b - 100) / 48.0); }
    { auto s = sing (fs, 1.5, [] (double) { return 210.0; }); Rig g; g.set ("dbl_on", 1).set ("dbl_mix", 1).apply(); auto l = s.x, r = s.x; g.run (l, &r); double c = 0, p = 0, q = 0, mo = 0, dr = 0; for (size_t i = 24000; i < l.size(); ++i) { const double a = l[i] - s.x[i], b = r[i] - s.x[i]; c += a * b; p += a * a; q += b * b; mo += std::pow (0.5 * (l[i] + r[i]), 2); dr += s.x[i] * s.x[i]; }
      CHECK (std::fabs (c / std::sqrt (p * q)) < 0.8 && 10 * std::log10 (mo / dr) > -3, "doubler: sides correlation %.2f, mono sum %+.1f dB", c / std::sqrt (p * q), 10 * std::log10 (mo / dr)); }
    { auto s = sine (fs, 200, 0.2, 48000); Rig g; g.set ("tb_on", 1).set ("tb_mix", 1).set ("tb_drive", 0.7).apply(); auto y = s; g.run (y); const double h1 = level (y, fs, 200, 24000), h2 = level (y, fs, 400, 24000), h3 = level (y, fs, 600, 24000); CHECK (h2 / h1 > 0.01 && h3 / h1 > 0.01, "tube harmonics: H2 %.1f %%, H3 %.1f %%", 100 * h2 / h1, 100 * h3 / h1); }
}
static void tRouting()
{
    const double fs = 48000; auto s = sing (fs, 2.0, [] (double t) { return 170.0 * std::pow (2.0, 0.3 * std::sin (2 * kPi * 0.8 * t)); }); // moving pitch: a frozen tone only measures one comb-filter notch
    for (int i = 0; i < 6; ++i) { Rig g; g.set (kParOn[i], 1).set (kParMix[i], 0).apply(); auto y = s.x; g.run (y); CHECK (maxDiff (y, s.x) == 0, "%s at MIX 0 %%: main voice bit-identical", kParOn[i]); }
    for (int i = 0; i < 6; ++i)
    { double lo = 99, hi = -99; for (double m : { 0.25, 0.5, 0.75, 1.0 }) { Rig g; g.set (kParOn[i], 1).set (kParMix[i], m).apply(); auto l = s.x, r = s.x; g.run (l, &r); const double d = linToDb (rms (l, 48000) / rms (s.x, 48000)); lo = std::min (lo, d); hi = std::max (hi, d); } CHECK (lo > -1.6 && hi < (i == 3 || i == 5 ? 3.0 : 6.1), "%s: level change from MIX 25 to 100 %% stays within %+.1f .. %+.1f dB", kParOn[i], lo, hi); }
    { Rig g; g.set ("br_on", 1).set ("br_mix", 1).set ("br_harm", 0).set ("br_midair", 0).set ("br_hiair", 0).set ("eq_byp", 1).set ("eq5_gain", 6).set ("eq1_on", 0).apply(); const double a = gainAt (g, 3000); g.set ("eq5_gain", -6).apply(); const double b = gainAt (g, 3000); CHECK (std::fabs (a - 6) < 0.5 && std::fabs (b + 6) < 0.5, "BRIGHTNESS EQ follows the main EQ live (%+.1f / %+.1f dB)", a, b); }
}
static void tBlocks()
{
    const double fs = 48000; auto s = sing (fs, 1.0, [] (double t) { return 150.0 + 60 * t; }); Vec ref; bool ok = true;
    for (int b : { 32, 64, 128, 256, 480, 1, 77 }) { Rig g (fs, false); g.preset (2); auto l = s.x, r = s.x; g.run (l, &r, b); if (ref.empty()) ref = l; else if (maxDiff (ref, l) > 0) ok = false; } CHECK (ok, "identical output with buffers of 32, 64, 128, 256, 480, 1 and 77 samples");
    int n; const auto* p = factoryPresets (n); for (int i = 0; i < n; ++i)
    { Rig g (fs, false); g.preset (i); auto v = sing (fs, 3.0, [] (double t) { return std::fmod (t, 1.0) > 0.85 ? 0.0 : 170.0 * std::pow (2.0, 0.25 * std::sin (2 * kPi * 0.6 * t)); }, 0.2); const double in = linToDb (rms (v.x, 48000)); auto l = v.x, r = v.x; g.run (l, &r); const double lv = linToDb (rms (l, 48000)); CHECK (finite (l) && peak (l) < 1.0 && lv > -19.5 && lv < -11.5, "%-20s in %.1f -> out %.1f dBFS RMS, peak %.1f dBFS", p[i].name, in, lv, linToDb (peak (l))); }
}
static void tClicks()
{
    const double fs = 48000; auto s = sine (fs, 220, 0.25, 48000); double worst = 0; const char* w = "";
    auto hf = [&] (const Vec& y) { double m = 0; for (size_t i = 9000; i + 1 < y.size(); ++i) m = std::max (m, (double) std::fabs (y[i + 1] - 3 * y[i] + 3 * y[i - 1] - y[i - 2])); return m; };
    auto test = [&] (const char* id, double a, double b) { Rig g; g.set ("hw_drive", 0).set ("eq3_gain", 6).set ("fet_color", 0).set ("la_color", 0).set (id, a).apply(); auto y = s, z = s; size_t p = 0; for (int k = 0; p < y.size(); ++k, p += 480) { g.set (id, (k / 10) & 1 ? b : a); g.e->setParams (g.v); float* q[2] = { y.data() + p, z.data() + p }; g.e->process (q, 2, 480); } const double c = hf (y); if (c > worst) { worst = c; w = id; } };
    for (auto* b : kByp) test (b, 1, 0);
    for (auto* b : kParOn) test (b, 0, 1);
    for (auto* b : { "in_trim", "out_trim" }) test (b, -6, 6);
    CHECK (worst < 0.02, "switching every module on and off while a tone plays: worst discontinuity %.4f (%s)", worst, w);
}
static void tStress()
{
    std::mt19937 rng (7); std::uniform_real_distribution<float> u (0, 1); int bad = 0; double pk = 0;
    for (int k = 0; k < 120; ++k)
    {
        const double sr[] = { 44100, 48000, 88200, 96000 }; Rig g (sr[k & 3], false);
        auto rnd = [&] { for (int i = 0; i < kNumParams; ++i) { const auto& s = paramSpecs()[i]; const float hi = s.kind == K_CHOICE ? (float) (choiceCount (s.choices) - 1) : s.hi; float x = s.lo + (hi - s.lo) * (k % 5 == 0 ? (u (rng) > 0.5f ? 1.f : 0.f) : u (rng)); if (s.kind != K_FLOAT) x = std::round (x); g.v[i] = x; } g.set ("out_safe", 1); };
        rnd(); g.apply(); for (int j = 0; j < 6; ++j) { auto l = sing (g.fs, 0.1, [&] (double) { return 80.0 + 700 * u (rng); }, 0.7).x, r = noise ((int) l.size(), 1.0f, (unsigned) k); if (j == 3) for (auto& x : l) x = 0; if (j == 4) l[10] = std::nanf (""); g.e->setTempo (60 + 120 * u (rng)); g.run (l, &r, 64); if (! finite (l) || ! finite (r)) ++bad; pk = std::max ({ pk, peak (l), peak (r) }); rnd(); }
    }
    CHECK (bad == 0 && pk <= 1.0, "120 random and extreme sessions, 4 sample rates, NaN input: no invalid sample, peak %.2f", pk);
    { Rig g (48000, false); for (auto* b : kByp) g.set (b, 0); for (auto* b : kParOn) g.set (b, 1); g.set ("gate_on", 1).set ("at_fcorr", 1).apply(); auto l = sing (48000, 1, [] (double) { return 200.0; }).x, r = l; const long a0 = gAllocs.load(); for (int k = 0; k < 40; ++k) { for (int i = 0; i < kNumParams; ++i) if (paramSpecs()[i].kind == K_FLOAT) g.v[i] = paramSpecs()[i].lo + (paramSpecs()[i].hi - paramSpecs()[i].lo) * u (rng); g.e->setParams (g.v); float* q[2] = { l.data() + k * 512, r.data() + k * 512 }; g.e->process (q, 2, 512); } CHECK (gAllocs.load() == a0, "audio thread: %ld memory allocations while every knob moves", gAllocs.load() - a0); }
    { Rig g (48000, false); g.preset (2); auto y = sing (48000, 1, [] (double) { return 200.0; }).x; g.run (y); Vec z (48000 * 12, 0.f); g.run (z); CHECK (peak (z, 48000 * 11) < 1e-4, "silence after the tail (%.0f dBFS)", linToDb (peak (z, 48000 * 11))); }
}
static void tCpu()
{
    auto s = sing (48000, 4.0, [] (double t) { return 180.0 + 30 * std::sin (t * 6); });
    for (int mode = 0; mode < 3; ++mode) for (int b : { 32, 256 })
    {
        Rig g (48000, false); if (mode == 1) g.preset (2); if (mode == 2) { for (auto* x : kByp) g.set (x, 0); for (auto* x : kParOn) g.set (x, 1); g.set ("at_fcorr", 1).set ("gate_on", 1); for (int i = 1; i <= 8; ++i) g.set (("eq" + std::to_string (i) + "_on").c_str(), 1).set (("eq" + std::to_string (i) + "_gain").c_str(), 2); g.apply(); }
        auto l = s.x, r = s.x; double worst = 0; const auto t0 = std::chrono::steady_clock::now(); std::vector<double> bt;
        for (size_t p = 0; p + (size_t) b <= l.size(); p += (size_t) b) { const auto a = std::chrono::steady_clock::now(); float* q[2] = { l.data() + p, r.data() + p }; g.e->setParams (g.v); g.e->process (q, 2, b); bt.push_back (std::chrono::duration<double> (std::chrono::steady_clock::now() - a).count()); }
        const double tot = std::chrono::duration<double> (std::chrono::steady_clock::now() - t0).count(); std::sort (bt.begin(), bt.end()); worst = bt[(size_t) (0.999 * (double) (bt.size() - 1))];
        CHECK (tot / 4.0 < 0.35, "CPU %-22s buffer %3d: %.1f %% average, slowest 0.1 %% of buffers %.1f %%", mode == 0 ? "DEFAULT" : mode == 1 ? "URBAN TRAP" : "every module at once", b, 100 * tot / 4.0, 100 * worst / (b / 48000.0));
    }
}
static void docs()
{
    static const char* gn[] = { "Entrada / Salida", "Autotune Pro", "Vocal Rider", "Hollywood Preamp", "U47 Microphone", "Revival", "Parametric EQ (8 bandas)", "De-Esser High", "De-Esser Low", "1176 Rev A", "LA-2A", "SSL 4000 J EQ", "Maag EQ4", "Reverb", "Delay", "New York Compression", "Brightness Engine", "Doubler", "Tube Saturation" };
    std::printf ("# MAKETEO: referencia de parámetros\n\nGenerado con `mk_dsp_test --docs`. Los %d parámetros se pueden automatizar desde el DAW. Los porcentajes se guardan como 0..1.\n", (int) kNumParams); int gc = -1;
    for (int i = 0; i < kNumParams; ++i)
    {
        const auto& s = paramSpecs()[i]; if ((int) s.group != gc) { gc = (int) s.group; std::printf ("\n## %s\n\n| ID | Nombre | Rango | Defecto | Unidad |\n|---|---|---|---|---|\n", gn[gc]); }
        std::string range, def; char t[96]; if (s.kind == K_BOOL) { range = "off / on"; def = s.def > 0.5f ? "on" : "off"; } else if (s.kind == K_CHOICE) { std::string c = s.choices; int k = (int) s.def; size_t p = 0; while (k-- > 0) p = c.find ('|', p) + 1; def = c.substr (p, c.find ('|', p) - p); for (char ch : c) range += ch == '|' ? std::string (", ") : std::string (1, ch); } else { std::snprintf (t, sizeof t, "%g .. %g%s", s.lo, s.hi, s.map == M_LOG ? " (log)" : ""); range = t; std::snprintf (t, sizeof t, "%g", s.def); def = t; }
        std::printf ("| `%s` | %s | %s | %s | %s |\n", s.id, s.label, range.c_str(), def.c_str(), s.unit);
    }
}
int main (int argc, char** argv)
{
    std::setvbuf (stdout, nullptr, _IOLBF, 4096);
    if (argc > 1 && ! std::strcmp (argv[1], "--docs")) { docs(); return 0; }
    struct S { const char* n; void (*f)(); }; const S all[] = { { "params", tParams }, { "modules", tModules }, { "tune", tTune }, { "dynamics", tDynamics }, { "tone", tTone }, { "fx", tFx }, { "routing", tRouting }, { "blocks", tBlocks }, { "clicks", tClicks }, { "stress", tStress }, { "cpu", tCpu } };
    int ran = 0; for (auto& s : all) { bool go = argc < 2; for (int i = 1; i < argc; ++i) if (! std::strcmp (argv[i], s.n)) go = true; if (go) { std::printf ("[%s]\n", s.n); s.f(); ++ran; } }
    std::printf ("\n%d checks, %d failed\n", checks, fails); return fails == 0 && ran > 0 ? 0 : 1;
}
