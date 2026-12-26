// MAKETEO - EQ graph with live spectrum, tuner display and scale keyboard.
#pragma once
#include <juce_dsp/juce_dsp.h>
#include "Widgets.h"

namespace ui
{
inline String noteName (int midi, bool oct = true) { static const char* n[] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" }; return String (n[((midi % 12) + 12) % 12]) + (oct ? String (midi / 12 - 1) : String()); }

class EqGraph : public juce::Component, public Live
{
public:
    EqGraph (MaketeoProcessor& p, bool compact) : proc (p), mini (compact) { if (mini) setInterceptsMouseClicks (false, false); for (auto& s : spec) s = -100.0f; }
    std::function<void (int)> onSelect; int selected = 4;
    void tick() override
    {
        if (! isVisible()) return;
        if (! mini)
        {
            proc.copyAnalyzer (buf.data(), kN); for (int i = 0; i < kN; ++i) buf[(size_t) i] *= 0.5f - 0.5f * std::cos (juce::MathConstants<float>::twoPi * (float) i / (float) kN); std::fill (buf.begin() + kN, buf.end(), 0.0f); fft.performFrequencyOnlyForwardTransform (buf.data(), true);
            const float fs = (float) proc.getSampleRate(); if (fs > 0) for (int k = 0; k < kBins; ++k) { const float f0 = freqAt ((float) k / kBins), f1 = freqAt ((float) (k + 1) / kBins); int a = juce::jlimit (1, kN / 2 - 1, (int) (f0 / fs * kN)), b = juce::jlimit (a + 1, kN / 2, (int) (f1 / fs * kN) + 1); float m = 0; for (int i = a; i < b; ++i) m = juce::jmax (m, buf[(size_t) i]); const float db = juce::Decibels::gainToDecibels (m * 4.0f / (float) kN, -100.0f) + 4.5f * std::log2 (f0 / 1000.0f); spec[k] += (db - spec[k]) * (db > spec[k] ? 0.6f : 0.16f); }
            repaint(); return;
        }
        float h = 0; for (int i = 0; i < 40; ++i) h = h * 1.7f - std::floor (h) + proc.apvts.getRawParameterValue (mk::paramSpecs()[mk::EQ1_ON + i].id)->load() * (float) (i + 1); if (h != hash) { hash = h; repaint(); }
    }
    void paint (Graphics& g) override
    {
        auto r = getLocalBounds().toFloat(); well (g, r); juce::Graphics::ScopedSaveState ss (g); g.reduceClipRegion (r.toNearestInt().reduced (2)); const float W = r.getWidth();
        if (! mini)
        {
            g.setFont (body (12)); for (float f : { 50.f, 100.f, 200.f, 500.f, 1000.f, 2000.f, 5000.f, 10000.f }) { const float x = xOf (f); g.setColour (juce::Colours::white.withAlpha (0.05f)); g.fillRect (x, 0.0f, 1.0f, r.getHeight()); g.setColour (dim.withAlpha (0.8f)); g.drawText (f >= 1000 ? String ((int) f / 1000) + "k" : String ((int) f), Rectangle<float> (x + 3, r.getHeight() - 16, 30, 14), juce::Justification::left); }
            for (int db : { -12, 0, 12 }) { const float y = yOf ((float) db); g.setColour (juce::Colours::white.withAlpha (db == 0 ? 0.14f : 0.05f)); g.fillRect (0.0f, y, W, 1.0f); g.setColour (dim.withAlpha (0.8f)); g.drawText ((db > 0 ? "+" : "") + String (db), Rectangle<float> (4, y - 13, 26, 13), juce::Justification::left); }
            juce::Path s; s.startNewSubPath (0, r.getHeight()); for (int k = 0; k < kBins; ++k) s.lineTo (W * ((float) k + 0.5f) / kBins, juce::jmap (juce::jlimit (-84.0f, -6.0f, spec[k]), -84.0f, -6.0f, r.getHeight(), 8.0f)); s.lineTo (W, r.getHeight()); s.closeSubPath();
            g.setGradientFill (juce::ColourGradient::vertical (silver.withAlpha (0.16f), 0, silver.withAlpha (0.01f), r.getHeight())); g.fillPath (s);
        }
        else { g.setColour (juce::Colours::white.withAlpha (0.1f)); g.fillRect (0.0f, yOf (0), W, 1.0f); }
        double fs = proc.getSampleRate(); if (fs < 8000) fs = 48000; mk::Coef c[8]; bool on[8]; const bool act = value (proc, "eq_byp") < 0.5f;
        for (int b = 0; b < 8; ++b) { on[b] = v (b, 0) > 0.5f; c[b] = mk::ParamEQ8::coefFor (fs, (int) v (b, 1), v (b, 2), v (b, 3), v (b, 4)); }
        juce::Path p; for (float x = 0; x <= W; x += mini ? 2.0f : 1.5f) { double db = 0; for (int b = 0; b < 8; ++b) if (on[b]) db += mk::filt::magDb (c[b], fs, juce::jmin (freqAt (x / W), (float) fs * 0.49f)); const float y = yOf ((float) juce::jlimit (-40.0, 40.0, db)); if (x == 0) p.startNewSubPath (x, y); else p.lineTo (x, y); }
        juce::Path fill (p); fill.lineTo (W, yOf (0)); fill.lineTo (0, yOf (0)); fill.closeSubPath(); const Colour k = act ? violet : dim; g.setColour (k.withAlpha (0.13f)); g.fillPath (fill); g.setColour (k.withAlpha (0.25f)); g.strokePath (p, juce::PathStrokeType (5)); g.setColour (k.brighter (0.25f)); g.strokePath (p, juce::PathStrokeType (mini ? 1.6f : 2.0f));
        if (! mini) for (int b = 0; b < 8; ++b)
        { const auto q = node (b); const float d = b == selected ? 11.0f : 9.0f; if (b == selected) { g.setColour (violet.withAlpha (0.35f)); g.fillEllipse (Rectangle<float> (34, 34).withCentre (q)); } g.setColour (on[b] ? (b == selected ? juce::Colours::white : violet.brighter (0.3f)) : Colour (0xff3a3f47)); g.fillEllipse (Rectangle<float> (2 * d, 2 * d).withCentre (q)); g.setColour (black); g.setFont (bold (15)); g.drawText (String (b + 1), Rectangle<float> (2 * d, 2 * d).withCentre (q), juce::Justification::centred); }
    }
    void mouseDown (const juce::MouseEvent& e) override { drag = hit (e.position); if (drag >= 0) { selected = drag; if (onSelect) onSelect (drag); proc.undo.beginNewTransaction(); par (drag, 2)->beginChangeGesture(); par (drag, 3)->beginChangeGesture(); } }
    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (drag < 0) return; auto* f = par (drag, 2); auto* gn = par (drag, 3); f->setValueNotifyingHost (f->convertTo0to1 (juce::jlimit (20.0f, 20000.0f, freqAt (e.position.x / (float) getWidth()))));
        if (v (drag, 1) < 2.5f) gn->setValueNotifyingHost (gn->convertTo0to1 (juce::jlimit (-24.0f, 24.0f, dbAt (e.position.y))));
        if (v (drag, 0) < 0.5f) par (drag, 0)->setValueNotifyingHost (1.0f);
    }
    void mouseUp (const juce::MouseEvent&) override { if (drag >= 0) { par (drag, 2)->endChangeGesture(); par (drag, 3)->endChangeGesture(); } drag = -1; }
    void mouseDoubleClick (const juce::MouseEvent& e) override { const int b = hit (e.position); if (b >= 0) setValue (proc, id (b, 0), v (b, 0) > 0.5f ? 0.0f : 1.0f); }
    void mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& w) override { int b = hit (e.position); if (b < 0) b = selected; if (auto* q = par (b, 4)) { q->beginChangeGesture(); q->setValueNotifyingHost (juce::jlimit (0.0f, 1.0f, q->getValue() + w.deltaY * 0.12f)); q->endChangeGesture(); } }
    static String id (int band, int k) { return mk::paramSpecs()[mk::EQ1_ON + band * 5 + k].id; }
private:
    static constexpr int kOrder = 12, kN = 1 << kOrder, kBins = 220;
    juce::RangedAudioParameter* par (int b, int k) const { return proc.apvts.getParameter (id (b, k)); }
    float v (int b, int k) const { return proc.apvts.getRawParameterValue (id (b, k))->load(); }
    static float freqAt (float t) { return 20.0f * std::pow (1000.0f, t); }
    float xOf (float f) const { return (float) getWidth() * std::log (f / 20.0f) / std::log (1000.0f); }
    float range() const { return mini ? 15.0f : 25.0f; }
    float yOf (float db) const { return (float) getHeight() * (0.5f - db / (2 * range())); }
    float dbAt (float y) const { return (0.5f - y / (float) getHeight()) * 2 * range(); }
    juce::Point<float> node (int b) const { return { juce::jlimit (16.0f, (float) getWidth() - 16, xOf (v (b, 2))), juce::jlimit (12.0f, (float) getHeight() - 12, yOf (v (b, 1) < 2.5f ? v (b, 3) : 0.0f)) }; }
    int hit (juce::Point<float> p) const { int b = -1; float d = 18; for (int i = 0; i < 8; ++i) { const float k = node (i).getDistanceFrom (p) - (i == selected ? 4.0f : 0.0f); if (k < d) { d = k; b = i; } } return b; }
    MaketeoProcessor& proc; bool mini; int drag = -1; float hash = -1; juce::dsp::FFT fft { kOrder }; std::vector<float> buf = std::vector<float> ((size_t) kN * 2); float spec[kBins];
};

class Tuner : public juce::Component, public Live
{
public:
    Tuner (MaketeoProcessor& p, bool compact) : proc (p), mini (compact) { if (mini) setInterceptsMouseClicks (false, false); }
    void tick() override
    {
        const bool v = proc.meter (mk::MT_AT_VOICED) > 0.5f; if (v) quiet = 0; else ++quiet;
        const bool s = quiet < 12; const float c = s ? (v ? cents + (proc.meter (mk::MT_AT_CENTS) - cents) * 0.4f : cents) : 0.0f; const int n = v ? juce::roundToInt (proc.meter (mk::MT_AT_NOTE)) : note;
        if (s != show || n != note || std::abs (c - cents) > 0.4f) { show = s; note = n; cents = c; repaint(); }
    }
    void paint (Graphics& g) override
    {
        auto r = getLocalBounds().toFloat(); well (g, r); const bool on = value (proc, "at_byp") < 0.5f; const bool good = show && std::abs (cents) < 12; const Colour c = ! on ? dim : good ? green : violet.brighter (0.2f);
        auto scale = r.removeFromBottom (mini ? 18.0f : 44.0f).reduced (mini ? 10.0f : 24.0f, 0); g.setColour (show ? c : dim.withAlpha (0.6f)); g.setFont (head (r.getHeight() * (mini ? 0.82f : 0.72f)));
        g.drawText (show && note > 0 ? noteName (note, ! mini) : on ? String ("-") : String ("OFF"), r.translated (0, 2), juce::Justification::centred);
        if (! mini && show) { g.setFont (bold (20)); g.setColour (silver); g.drawText ((cents >= 0 ? "+" : "") + String (juce::roundToInt (cents)) + " ct", r.reduced (14, 10), juce::Justification::topRight); g.drawText (T ("entrada"), r.reduced (14, 32), juce::Justification::topRight); }
        const float cx = scale.getCentreX(), w = scale.getWidth() * 0.5f, y = scale.getY() + (mini ? 5.0f : 12.0f);
        for (int i = -10; i <= 10; ++i) { if (mini && (i & 1)) continue; const float h = i == 0 ? 10.0f : i % 5 == 0 ? 8.0f : 4.5f; g.setColour (i == 0 ? silver : dim.withAlpha (0.55f)); g.fillRect (cx + w * (float) i / 10.0f - 0.6f, y - h * 0.5f, 1.2f, h); }
        if (show) { const float x = cx + w * juce::jlimit (-1.0f, 1.0f, cents / 50.0f); g.setColour (c.withAlpha (0.35f)); g.fillRoundedRectangle (x - 4, y - 7, 8, 14, 3); g.setColour (c); g.fillRoundedRectangle (x - 1.5f, y - 7, 3, 14, 1.5f); }
        if (! mini) { g.setFont (body (13)); g.setColour (dim); g.drawText ("-50", scale.withTop (y + 9), juce::Justification::topLeft); g.drawText ("0", scale.withTop (y + 9), juce::Justification::centredTop); g.drawText ("+50", scale.withTop (y + 9), juce::Justification::topRight); }
    }
private:
    MaketeoProcessor& proc; bool mini, show = false; int note = 0, quiet = 99; float cents = 0;
};

// Notes the tuner may choose. Clicking a key turns the current scale into a custom one and edits it.
class Keys : public juce::Component, public Live, public juce::SettableTooltipClient
{
public:
    explicit Keys (MaketeoProcessor& p) : proc (p) { setTooltip (T ("Notas permitidas. Clic en una tecla para armar tu propia escala")); setMouseCursor (juce::MouseCursor::PointingHandCursor); }
    void tick() override { int m = 0; for (int i = 0; i < 12; ++i) if (allowed (i)) m |= 1 << i; const int h = proc.meter (mk::MT_AT_VOICED) > 0.5f && value (proc, "at_byp") < 0.5f ? (juce::roundToInt (proc.meter (mk::MT_AT_NOTE)) % 12 + 12) % 12 : -1; if (m != mask || h != live) { mask = m; live = h; repaint(); } }
    void mouseDown (const juce::MouseEvent& e) override
    {
        const int k = at (e.position); if (k < 0) return; bool now[12]; for (int i = 0; i < 12; ++i) now[i] = allowed (i); now[k] = ! now[k]; proc.undo.beginNewTransaction();
        auto set = [&] (const String& id, float v) { auto* q = proc.apvts.getParameter (id); q->beginChangeGesture(); q->setValueNotifyingHost (q->convertTo0to1 (v)); q->endChangeGesture(); };
        for (int i = 0; i < 12; ++i) set ("at_n" + String (i), now[i] ? 1.0f : 0.0f); set ("at_scale", 3);
    }
    void paint (Graphics& g) override
    {
        for (int pass = 0; pass < 2; ++pass) for (int i = 0; i < 12; ++i)
        { if (blackKey (i) != (pass == 1)) continue; auto r = key (i); const bool on = (mask >> i) & 1, l = i == live; g.setColour (black); g.fillRoundedRectangle (r, 3); auto q = r.reduced (1); g.setGradientFill (juce::ColourGradient::vertical (l ? violet.brighter (0.4f) : on ? (pass ? Colour (0xff7a4fb0) : Colour (0xffd9dce1)) : (pass ? Colour (0xff1b1d22) : Colour (0xff4a4f58)), q.getY(), l ? violet : on ? (pass ? Colour (0xff4a2c73) : Colour (0xffa4a9b1)) : (pass ? Colour (0xff101114) : Colour (0xff363a42)), q.getBottom())); g.fillRoundedRectangle (q, 3); g.setColour (pass || l ? juce::Colours::white.withAlpha (on ? 0.95f : 0.4f) : on ? black : silver.withAlpha (0.5f)); g.setFont (bold (13)); g.drawText (noteName (i, false), q.withTrimmedTop (q.getHeight() - 18), juce::Justification::centred); }
    }
private:
    static bool blackKey (int i) { return i == 1 || i == 3 || i == 6 || i == 8 || i == 10; }
    Rectangle<float> key (int i) const { static const float pos[12] = { 0, 1, 1, 2, 2, 3, 4, 4, 5, 5, 6, 6 }; const float w = (float) getWidth() / 7.0f, h = (float) getHeight(); return blackKey (i) ? Rectangle<float> (w * pos[i] - w * 0.31f, 0, w * 0.62f, h * 0.60f) : Rectangle<float> (w * pos[i], 0, w, h); }
    int at (juce::Point<float> p) const { for (int pass = 1; pass >= 0; --pass) for (int i = 0; i < 12; ++i) if (blackKey (i) == (pass == 1) && key (i).contains (p)) return i; return -1; }
    bool allowed (int i) const { const int sc = juce::roundToInt (value (proc, "at_scale")), rel = (i - juce::roundToInt (value (proc, "at_key")) + 12) % 12; static const int M = 0b101010110101, m = 0b010110101101; return sc == 0 || (sc == 1 && ((M >> rel) & 1)) || (sc == 2 && ((m >> rel) & 1)) || (sc == 3 && value (proc, "at_n" + String (i)) > 0.5f); }
    MaketeoProcessor& proc; int mask = 0, live = -1;
};
} // namespace ui
