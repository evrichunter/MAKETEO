// MAKETEO - controls bound to real parameters, and meters fed by the audio engine.
#pragma once
#include "Theme.h"
#include "Help.h"
#include "../PluginProcessor.h"

namespace ui
{
inline int indexOf (const String& id) { for (int i = 0; i < mk::kNumParams; ++i) if (id == mk::paramSpecs()[i].id) return i; jassertfalse; return 0; }
inline const mk::ParamSpec& spec (const String& id) { return mk::paramSpecs()[indexOf (id)]; }
inline float value (MaketeoProcessor& p, const String& id) { return p.apvts.getRawParameterValue (id)->load(); }
inline void setValue (MaketeoProcessor& p, const String& id, float v) { if (auto* q = p.apvts.getParameter (id)) { p.undo.beginNewTransaction(); q->beginChangeGesture(); q->setValueNotifyingHost (q->convertTo0to1 (v)); q->endChangeGesture(); } }

// Anything that refreshes itself from the engine. One editor timer drives them all; each repaints only when its value moved.
struct Live { virtual ~Live() = default; virtual void tick() = 0; };

// ------------------------------------------------------------------ knob
class Knob : public juce::Component, public juce::SettableTooltipClient
{
public:
    Knob (MaketeoProcessor& p, const String& id, const String& caption, Colour c) : proc (p), par (*p.apvts.getParameter (id)), colour (c), name (caption), dial (*this)
    {
        const auto& s = spec (id); bipolar = s.lo < 0 && s.hi > 0; addAndMakeVisible (dial); addAndMakeVisible (val);
        att = std::make_unique<juce::SliderParameterAttachment> (par, dial, p.apvts.undoManager);
        dial.setTooltip (T (describe (s))); dial.onValueChange = [this] { showValue(); }; dial.onDragStart = [this] { proc.undo.beginNewTransaction(); };
        val.setEditable (false, true); val.setJustificationType (juce::Justification::centred); val.setMinimumHorizontalScale (0.7f); val.setTooltip (T ("Doble clic para escribir un valor"));
        val.onTextChange = [this] { proc.undo.beginNewTransaction(); par.beginChangeGesture(); par.setValueNotifyingHost (juce::jlimit (0.0f, 1.0f, par.getValueForText (val.getText()))); par.endChangeGesture(); showValue(); };
        showValue();
    }
    void resized() override
    {
        const float h = (float) getHeight(); const int vh = h > 150 ? 22 : h > 92 ? 18 : 15, nh = name.isEmpty() ? 2 : h > 150 ? 23 : h > 92 ? 18 : 15; auto r = getLocalBounds();
        val.setFont (body ((float) vh - 1.0f)); val.setColour (juce::Label::textColourId, dim); val.setBounds (r.removeFromBottom (vh)); nameArea = r.removeFromBottom (nh); const int d = juce::jmin (r.getWidth(), r.getHeight()); dial.setBounds (r.withSizeKeepingCentre (d, d));
    }
    void paint (Graphics& g) override { g.setColour (silver); if (name.isEmpty()) return; g.setFont (bold ((float) nameArea.getHeight() - 0.5f)); g.drawFittedText (name, nameArea, juce::Justification::centred, 1, 0.75f); }
private:
    struct Dial : juce::Slider
    {
        explicit Dial (Knob& k) : o (k) { setSliderStyle (RotaryHorizontalVerticalDrag); setTextBoxStyle (NoTextBox, false, 0, 0); setRotaryParameters (juce::degreesToRadians (225.0f), juce::degreesToRadians (495.0f), true); setMouseDragSensitivity (190); setVelocityModeParameters (0.6, 1, 0.05, true, juce::ModifierKeys::shiftModifier); }
        void mouseEnter (const juce::MouseEvent& e) override { Slider::mouseEnter (e); repaint(); }
        void mouseExit (const juce::MouseEvent& e) override { Slider::mouseExit (e); repaint(); }
        void paint (Graphics& g) override
        {
            const auto b = getLocalBounds().toFloat(); const float R = b.getWidth() * 0.5f - 2.0f, cx = b.getCentreX(), cy = b.getCentreY(), a0 = juce::degreesToRadians (225.0f), a1 = juce::degreesToRadians (495.0f), t = (float) valueToProportionOfLength (getValue()), a = a0 + t * (a1 - a0);
            const float w = juce::jlimit (2.0f, 4.5f, R * 0.07f), rr = R - w; const bool hot = isMouseOverOrDragging(); const juce::PathStrokeType st (w, juce::PathStrokeType::curved, juce::PathStrokeType::rounded);
            juce::Path tr; tr.addCentredArc (cx, cy, rr, rr, 0, a0, a1, true); g.setColour (juce::Colours::white.withAlpha (0.075f)); g.strokePath (tr, st);
            const float s0 = o.bipolar ? a0 + (float) valueToProportionOfLength (0.0) * (a1 - a0) : a0;
            if (std::abs (a - s0) > 0.01f)
            {
                juce::Path v; v.addCentredArc (cx, cy, rr, rr, 0, juce::jmin (a, s0), juce::jmax (a, s0), true);
                g.setColour (o.colour.withAlpha (hot ? 0.30f : 0.16f)); g.strokePath (v, { w * 2.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded }); g.setColour (o.colour); g.strokePath (v, st);
            }
            const float k = R * 0.74f; const auto e = Rectangle<float> (2 * k, 2 * k).withCentre ({ cx, cy });
            g.setColour (juce::Colours::black.withAlpha (0.45f)); g.fillEllipse (e.translated (0, k * 0.07f)); g.setGradientFill (juce::ColourGradient (Colour (hot ? 0xff343841 : 0xff2b2e35), cx, cy - k, Colour (0xff141519), cx, cy + k, false)); g.fillEllipse (e);
            g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.22f), cx, cy - k, juce::Colours::white.withAlpha (0.02f), cx, cy + k * 0.4f, false)); g.drawEllipse (e.reduced (0.5f), 1.0f);
            const float sx = std::sin (a), sy = -std::cos (a); juce::Path n; n.startNewSubPath (cx + sx * k * 0.52f, cy + sy * k * 0.52f); n.lineTo (cx + sx * k * 0.82f, cy + sy * k * 0.82f); g.setColour (juce::Colours::white); g.strokePath (n, { juce::jmax (2.0f, R * 0.055f), juce::PathStrokeType::curved, juce::PathStrokeType::rounded });
        }
        Knob& o;
    };
    void showValue() { val.setText (par.getText (par.getValue(), 32), juce::dontSendNotification); }
    MaketeoProcessor& proc; juce::RangedAudioParameter& par; Colour colour; String name; Dial dial; juce::Label val; Rectangle<int> nameArea; bool bipolar = false; std::unique_ptr<juce::SliderParameterAttachment> att;
};

// ------------------------------------------------------------------ on / off switch for one or several parameters
class Power : public juce::Component, public juce::SettableTooltipClient
{
public:
    Power (MaketeoProcessor& p, juce::StringArray ids, Colour c, const String& txt = {}) : proc (p), text (txt), colour (c)
    {
        for (auto& id : ids) { auto* it = items.add (new Item { id.endsWith ("_byp"), false, nullptr }); it->att = std::make_unique<juce::ParameterAttachment> (*p.apvts.getParameter (id), [this, it] (float v) { it->on = (v > 0.5f) != it->inv; repaint(); if (onChange) onChange(); }, p.apvts.undoManager); it->att->sendInitialUpdate(); }
        setMouseCursor (juce::MouseCursor::PointingHandCursor); setTooltip (T ("Encender / apagar"));
    }
    bool isOn() const { for (auto* i : items) if (i->on) return true; return false; }
    std::function<void()> onChange;
    void mouseDown (const juce::MouseEvent&) override { toggle(); }
    void toggle() { const bool n = ! isOn(); proc.undo.beginNewTransaction(); for (auto* i : items) i->att->setValueAsCompleteGesture (n != i->inv ? 1.0f : 0.0f); }
    void paint (Graphics& g) override
    {
        auto r = getLocalBounds().toFloat(); const float w = r.getHeight() > 60 ? 46.0f : 34.0f, h = w * 0.54f; // a switch; the caption goes below when there is room, else beside it
        const bool on = isOn(), below = text.isNotEmpty() && r.getHeight() > 44; auto b = below ? Rectangle<float> (w, h).withCentre ({ r.getCentreX(), r.getCentreY() - 12 }) : Rectangle<float> (1, (r.getHeight() - h) * 0.5f, w, h);
        if (on) { g.setColour (colour.withAlpha (0.18f)); g.fillRoundedRectangle (b.expanded (3), h * 0.5f + 3); } g.setColour (on ? colour : juce::Colours::white.withAlpha (isMouseOver() ? 0.18f : 0.10f)); g.fillRoundedRectangle (b, h * 0.5f);
        const float d = h - 5; g.setColour (on ? juce::Colours::white : dim); g.fillEllipse (on ? b.getRight() - d - 2.5f : b.getX() + 2.5f, b.getY() + 2.5f, d, d);
        if (text.isNotEmpty()) { g.setColour (on ? juce::Colours::white : dim); g.setFont (bold (17.0f)); if (below) g.drawFittedText (text, r.withTop (b.getBottom() + 9).withHeight (20).toNearestInt(), juce::Justification::centred, 1, 0.75f); else g.drawFittedText (text, r.withTrimmedLeft (w + 10).toNearestInt(), juce::Justification::centredLeft, 1, 0.75f); }
    }
    void mouseEnter (const juce::MouseEvent&) override { repaint(); }
    void mouseExit (const juce::MouseEvent&) override { repaint(); }
private:
    struct Item { bool inv, on; std::unique_ptr<juce::ParameterAttachment> att; };
    MaketeoProcessor& proc; juce::OwnedArray<Item> items; String text; Colour colour;
};

// ------------------------------------------------------------------ choices: drop-down and segmented
class Choice : public juce::Component
{
public:
    Choice (MaketeoProcessor& p, const String& id, const String& caption = {}) : name (caption)
    { const auto& s = spec (id); box.addItemList (juce::StringArray::fromTokens (s.choices, "|", ""), 1); box.setTooltip (T (describe (s))); addAndMakeVisible (box); att = std::make_unique<juce::ComboBoxParameterAttachment> (*p.apvts.getParameter (id), box, p.apvts.undoManager); }
    void resized() override { auto r = getLocalBounds(); if (name.isNotEmpty()) cap = r.removeFromTop (22); box.setBounds (r.removeFromTop (juce::jmin (36, r.getHeight()))); }
    void paint (Graphics& g) override { if (name.isNotEmpty()) { g.setColour (dim); g.setFont (bold (16.0f)); g.drawFittedText (name, cap, juce::Justification::topLeft, 1, 0.8f); } }
private:
    String name; Rectangle<int> cap; juce::ComboBox box; std::unique_ptr<juce::ComboBoxParameterAttachment> att;
};
class Segments : public juce::Component, public juce::SettableTooltipClient
{
public:
    Segments (MaketeoProcessor& p, const String& id, Colour c, juce::StringArray names = {}) : proc (p), items (names.isEmpty() ? juce::StringArray::fromTokens (spec (id).choices, "|", "") : names), colour (c)
    { att = std::make_unique<juce::ParameterAttachment> (*p.apvts.getParameter (id), [this] (float v) { sel = juce::roundToInt (v); repaint(); }, p.apvts.undoManager); att->sendInitialUpdate(); setTooltip (T (describe (spec (id)))); setMouseCursor (juce::MouseCursor::PointingHandCursor); }
    void mouseDown (const juce::MouseEvent& e) override { proc.undo.beginNewTransaction(); att->setValueAsCompleteGesture ((float) juce::jlimit (0, items.size() - 1, e.x * items.size() / juce::jmax (1, getWidth()))); }
    void paint (Graphics& g) override
    {
        auto r = getLocalBounds().toFloat().reduced (0.5f); g.setColour (juce::Colours::white.withAlpha (0.055f)); g.fillRoundedRectangle (r, 8); const float w = r.getWidth() / (float) items.size(); g.setFont (bold (juce::jmin (17.0f, r.getHeight() * 0.7f)));
        for (int i = 0; i < items.size(); ++i) { auto c = r.withX (r.getX() + w * (float) i).withWidth (w).reduced (1.5f); if (i == sel) { g.setColour (colour); g.fillRoundedRectangle (c.reduced (1.5f), 6.0f); } g.setColour (i == sel ? juce::Colours::white : dim); g.drawFittedText (items[i], c.toNearestInt(), juce::Justification::centred, 1, 0.7f); }
    }
private:
    MaketeoProcessor& proc; juce::StringArray items; Colour colour; int sel = 0; std::unique_ptr<juce::ParameterAttachment> att;
};

// ------------------------------------------------------------------ meters
class NeedleVU : public juce::Component, public Live // gain reduction gauge
{
public:
    NeedleVU (MaketeoProcessor& p, int id, float maxDb = 20.0f) : proc (p), meter (id), top (maxDb) {}
    void tick() override { const float t = proc.meter (meter); const float n = v + (t - v) * (t > v ? 0.55f : 0.22f); if (std::abs (n - v) > 0.01f) { v = n; repaint(); } }
    void paint (Graphics& g) override
    {
        auto r = getLocalBounds().toFloat(); well (g, r); const float cx = r.getCentreX(), cy = r.getBottom() + r.getHeight() * 0.12f, R = r.getHeight() * 0.92f, sp = 0.86f; auto ang = [&] (float db) { return sp - 2 * sp * std::pow (juce::jlimit (0.0f, 1.0f, db / top), 0.75f); };
        const juce::PathStrokeType st (4, juce::PathStrokeType::curved, juce::PathStrokeType::rounded); juce::Path tr; tr.addCentredArc (cx, cy, R, R, 0, -sp, sp, true); g.setColour (juce::Colours::white.withAlpha (0.075f)); g.strokePath (tr, st); const float a = ang (v);
        if (v > 0.05f) { juce::Path p; p.addCentredArc (cx, cy, R, R, 0, a, sp, true); g.setColour (violet.withAlpha (0.18f)); g.strokePath (p, { 11, juce::PathStrokeType::curved, juce::PathStrokeType::rounded }); g.setColour (violet); g.strokePath (p, st); }
        g.setFont (body (15)); g.setColour (dim); for (int db : { 0, 3, 7, 10, 20 }) { const float k = ang ((float) db); g.drawText (String (db), Rectangle<float> (26, 16).withCentre ({ cx + std::sin (k) * R * 0.86f, cy - std::cos (k) * R * 0.86f }), juce::Justification::centred); }
        g.setColour (juce::Colours::white); g.setFont (head (34)); g.drawText (String (v < 0.05f ? 0.0f : v, 1), r.withTrimmedTop (r.getHeight() * 0.50f).withHeight (36), juce::Justification::centred); g.setColour (dim); g.setFont (body (15)); g.drawText (T ("dB de reducción"), r.withTrimmedTop (r.getHeight() * 0.50f + 36).withHeight (18), juce::Justification::centred);
    }
private:
    MaketeoProcessor& proc; int meter; float top, v = 0;
};
class Bar : public juce::Component, public Live // horizontal: reduction (fills right) or rider gain (from the centre)
{
public:
    Bar (std::function<float()> f, float range, bool centre, Colour c, String cap = {}) : src (std::move (f)), rng (range), bip (centre), col (c), caption (std::move (cap)) {}
    void tick() override { const float t = src(), n = v + (t - v) * (t > v ? 0.7f : 0.25f); if (std::abs (n - v) > 0.004f * rng) { v = n; repaint(); } }
    void paint (Graphics& g) override
    {
        auto r = getLocalBounds().toFloat(); if (caption.isNotEmpty()) { auto t = r.removeFromTop (24); g.setFont (bold (17)); g.setColour (dim); g.drawText (caption, t, juce::Justification::centredLeft); g.setColour (silver); g.drawText ((bip && v > 0.05f ? "+" : "") + String (std::abs (v) < 0.05f ? 0.0f : v, 1) + " dB", t, juce::Justification::centredRight); }
        r = r.withSizeKeepingCentre (r.getWidth(), juce::jmin (8.0f, r.getHeight())); g.setColour (black); g.fillRoundedRectangle (r, 3); auto in = r.reduced (1.5f); const float t = juce::jlimit (bip ? -1.0f : 0.0f, 1.0f, v / rng);
        g.setColour (col); if (bip) { const float c = in.getCentreX(), x = c + t * in.getWidth() * 0.5f; g.fillRoundedRectangle (Rectangle<float>::leftTopRightBottom (juce::jmin (c, x) - 0.6f, in.getY(), juce::jmax (c, x) + 0.6f, in.getBottom()), 2); g.setColour (silver.withAlpha (0.6f)); g.fillRect (c - 0.5f, r.getY(), 1.0f, r.getHeight()); } else if (t > 0.003f) g.fillRoundedRectangle (in.withWidth (in.getWidth() * t), 2);
    }
private:
    std::function<float()> src; float rng, v = 0; bool bip; Colour col; String caption;
};
class LevelMeter : public juce::Component, public Live, public juce::SettableTooltipClient
{
public:
    LevelMeter (std::atomic<float>* s, const String& n) : src (s), name (n) { setTooltip (T ("Pico en dBFS. Clic para borrar el aviso de CLIP")); }
    void mouseDown (const juce::MouseEvent&) override { clip = false; repaint(); }
    void tick() override
    {
        bool ch = false; for (int c = 0; c < 2; ++c) { const float pk = src[c].exchange (0.0f), db = juce::Decibels::gainToDecibels (pk, -72.0f), n = db > lv[c] ? db : juce::jmax (db, lv[c] - 1.3f); if (std::abs (n - lv[c]) > 0.05f) ch = true; lv[c] = n; if (n >= hold) { hold = n; ht = 45; } if (pk >= 1.0f && ! clip) clip = ch = true; }
        if (ht > 0) --ht; else if (hold > -72.0f) { hold = juce::jmax (-72.0f, hold - 0.8f); ch = true; } if (ch) repaint();
    }
    void paint (Graphics& g) override // two slim vertical bars and the held peak
    {
        auto r = getLocalBounds().toFloat(); auto t = r.removeFromBottom (24); g.setFont (body (16)); g.setColour (clip ? red : silver); g.drawText (clip ? String ("CLIP") : hold < -70 ? String ("-") : String (hold, 1), t, juce::Justification::centredBottom);
        for (int c = 0; c < 2; ++c)
        {
            auto b = Rectangle<float> (r.getCentreX() + (c ? 2.0f : -8.0f), r.getY(), 6.0f, r.getHeight()); g.setColour (juce::Colours::white.withAlpha (0.06f)); g.fillRoundedRectangle (b, 3);
            const float k = juce::jlimit (0.0f, 1.0f, (lv[c] + 60) / 60); if (k > 0.01f) { juce::ColourGradient q = juce::ColourGradient::vertical (red, b.getY(), violet, b.getBottom()); q.addColour (0.05, red); q.addColour (0.12, gold); q.addColour (0.3, violet); g.setGradientFill (q); g.fillRoundedRectangle (b.withTop (b.getBottom() - b.getHeight() * k), 3); }
        }
    }
private:
    std::atomic<float>* src; String name; float lv[2] { -72, -72 }, hold = -72; int ht = 0; bool clip = false;
};
} // namespace ui
