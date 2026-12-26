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
        const float h = (float) getHeight(); const int vh = h > 92 ? 18 : 15, nh = h > 92 ? 17 : 15; auto r = getLocalBounds();
        val.setFont (body ((float) vh - 1.0f)); val.setBounds (r.removeFromBottom (vh)); nameArea = r.removeFromBottom (nh); const int d = juce::jmin (r.getWidth(), r.getHeight()); dial.setBounds (r.withSizeKeepingCentre (d, d));
    }
    void paint (Graphics& g) override { g.setColour (silver); g.setFont (bold ((float) nameArea.getHeight() - 0.5f)); g.drawFittedText (name, nameArea, juce::Justification::centred, 1, 0.75f); }
private:
    struct Dial : juce::Slider
    {
        explicit Dial (Knob& k) : o (k) { setSliderStyle (RotaryHorizontalVerticalDrag); setTextBoxStyle (NoTextBox, false, 0, 0); setRotaryParameters (juce::degreesToRadians (225.0f), juce::degreesToRadians (495.0f), true); setMouseDragSensitivity (190); setVelocityModeParameters (0.6, 1, 0.05, true, juce::ModifierKeys::shiftModifier); }
        void mouseEnter (const juce::MouseEvent& e) override { Slider::mouseEnter (e); repaint(); }
        void mouseExit (const juce::MouseEvent& e) override { Slider::mouseExit (e); repaint(); }
        void paint (Graphics& g) override
        {
            const auto b = getLocalBounds().toFloat(); const float R = b.getWidth() * 0.5f - 2.0f, cx = b.getCentreX(), cy = b.getCentreY(), a0 = juce::degreesToRadians (225.0f), a1 = juce::degreesToRadians (495.0f), t = (float) valueToProportionOfLength (getValue()), a = a0 + t * (a1 - a0);
            const float w = juce::jmax (2.0f, R * 0.085f); juce::Path tr; tr.addCentredArc (cx, cy, R - w, R - w, 0, a0, a1, true); g.setColour (black); g.strokePath (tr, { w + 1.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded }); g.setColour (line); g.strokePath (tr, { w, juce::PathStrokeType::curved, juce::PathStrokeType::rounded });
            const float s0 = o.bipolar ? a0 + (float) valueToProportionOfLength (0.0) * (a1 - a0) : a0; const bool en = isEnabled();
            if (std::abs (a - s0) > 0.01f)
            {
                juce::Path v; v.addCentredArc (cx, cy, R - w, R - w, 0, juce::jmin (a, s0), juce::jmax (a, s0), true);
                g.setColour (o.colour.withAlpha (isMouseOverOrDragging() ? 0.35f : 0.20f)); g.strokePath (v, { w * 2.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded }); g.setColour (en ? o.colour : dim); g.strokePath (v, { w, juce::PathStrokeType::curved, juce::PathStrokeType::rounded });
            }
            const float k = R * 0.72f; auto e = [&] (float r) { return Rectangle<float> (cx - r, cy - r, 2 * r, 2 * r); };
            g.setColour (juce::Colours::black.withAlpha (0.55f)); g.fillEllipse (e (k + 1.0f).translated (0, k * 0.09f));
            juce::ColourGradient ch (Colour (0xffeceff3), cx - k * 0.7f, cy - k, Colour (0xff3a3e45), cx + k * 0.6f, cy + k, false); ch.addColour (0.42, Colour (0xff80868f)); ch.addColour (0.56, Colour (0xffb9bec5)); g.setGradientFill (ch); g.fillEllipse (e (k)); // chrome ring
            g.setGradientFill (juce::ColourGradient (Colour (0xff34383f), cx, cy - k * 0.8f, Colour (0xff0d0e11), cx, cy + k * 0.8f, false)); g.fillEllipse (e (k * 0.83f)); g.setColour (juce::Colours::black.withAlpha (0.7f)); g.drawEllipse (e (k * 0.83f), 1.0f);
            const float sx = std::sin (a), sy = -std::cos (a); g.setColour (juce::Colours::white); g.drawLine ({ cx + sx * k * 0.32f, cy + sy * k * 0.32f, cx + sx * k * 0.76f, cy + sy * k * 0.76f }, juce::jmax (1.6f, R * 0.07f));
        }
        Knob& o;
    };
    void showValue() { val.setText (par.getText (par.getValue(), 32), juce::dontSendNotification); }
    MaketeoProcessor& proc; juce::RangedAudioParameter& par; Colour colour; String name; Dial dial; juce::Label val; Rectangle<int> nameArea; bool bipolar = false; std::unique_ptr<juce::SliderParameterAttachment> att;
};

// ------------------------------------------------------------------ power light: one or several bypass / on parameters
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
    void mouseDown (const juce::MouseEvent&) override { const bool n = ! isOn(); proc.undo.beginNewTransaction(); for (auto* i : items) i->att->setValueAsCompleteGesture (n != i->inv ? 1.0f : 0.0f); }
    void paint (Graphics& g) override
    {
        const bool on = isOn(); auto r = getLocalBounds().toFloat(); auto b = r.removeFromLeft (juce::jmin (r.getHeight(), 22.0f)); const auto c = b.getCentre(); const float k = b.getWidth() * 0.27f;
        g.setColour (black); g.fillEllipse (c.x - k * 1.6f, c.y - k * 1.6f, k * 3.2f, k * 3.2f); g.setColour (silver.withAlpha (isMouseOver() ? 0.8f : 0.35f)); g.drawEllipse (c.x - k * 1.6f, c.y - k * 1.6f, k * 3.2f, k * 3.2f, 1.1f);
        if (on) { g.setGradientFill (juce::ColourGradient (colour.withAlpha (0.55f), c.x, c.y, colour.withAlpha (0.0f), c.x + k * 2.6f, c.y, true)); g.fillEllipse (c.x - k * 2.6f, c.y - k * 2.6f, k * 5.2f, k * 5.2f); }
        g.setColour (on ? colour.brighter (0.5f) : Colour (0xff2c3037)); g.fillEllipse (c.x - k, c.y - k, 2 * k, 2 * k);
        if (text.isNotEmpty()) { g.setColour (on ? juce::Colours::white : dim); g.setFont (bold (15.0f)); g.drawFittedText (text, r.withTrimmedLeft (5).toNearestInt(), juce::Justification::centredLeft, 1, 0.75f); }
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
    void resized() override { auto r = getLocalBounds(); if (name.isNotEmpty()) cap = r.removeFromTop (16); box.setBounds (r.removeFromTop (juce::jmin (28, r.getHeight()))); }
    void paint (Graphics& g) override { if (name.isNotEmpty()) { g.setColour (dim); g.setFont (bold (14.0f)); g.drawFittedText (name, cap, juce::Justification::centred, 1, 0.8f); } }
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
        auto r = getLocalBounds().toFloat().reduced (0.5f); well (g, r, 4.0f); const float w = r.getWidth() / (float) items.size(); g.setFont (bold (juce::jmin (15.0f, r.getHeight() * 0.7f)));
        for (int i = 0; i < items.size(); ++i) { auto c = r.withX (r.getX() + w * (float) i).withWidth (w).reduced (1.5f); if (i == sel) { g.setColour (colour.withAlpha (0.28f)); g.fillRoundedRectangle (c, 3.0f); g.setColour (colour); g.drawRoundedRectangle (c, 3.0f, 1.0f); } g.setColour (i == sel ? juce::Colours::white : dim); g.drawFittedText (items[i], c.toNearestInt(), juce::Justification::centred, 1, 0.7f); }
    }
private:
    MaketeoProcessor& proc; juce::StringArray items; Colour colour; int sel = 0; std::unique_ptr<juce::ParameterAttachment> att;
};

// ------------------------------------------------------------------ meters
class NeedleVU : public juce::Component, public Live // gain reduction, hardware style
{
public:
    NeedleVU (MaketeoProcessor& p, int id, float maxDb = 20.0f) : proc (p), meter (id), top (maxDb) {}
    void tick() override { const float t = proc.meter (meter); const float n = v + (t - v) * (t > v ? 0.55f : 0.22f); if (std::abs (n - v) > 0.01f) { v = n; repaint(); } }
    void paint (Graphics& g) override
    {
        auto r = getLocalBounds().toFloat().reduced (1); g.setGradientFill (juce::ColourGradient::vertical (Colour (0xff2b2417), r.getY(), Colour (0xff14110b), r.getBottom())); g.fillRoundedRectangle (r, 5); g.setColour (juce::Colours::black); g.drawRoundedRectangle (r, 5, 1.5f);
        juce::Graphics::ScopedSaveState ss (g); g.reduceClipRegion (r.toNearestInt().reduced (2)); const float cx = r.getCentreX(), cy = r.getBottom() + r.getHeight() * 0.35f, R = r.getHeight() * 1.08f, sp = 0.78f;
        auto ang = [&] (float db) { return sp - 2 * sp * std::pow (juce::jlimit (0.0f, 1.0f, db / top), 0.75f); }; g.setFont (body (11.5f));
        for (int db : { 0, 1, 3, 5, 7, 10, 20 }) { if ((float) db > top) break; const float a = ang ((float) db), s = std::sin (a), c = std::cos (a); g.setColour (gold.withAlpha (0.9f)); g.drawLine (cx + s * R * 0.90f, cy - c * R * 0.90f, cx + s * R, cy - c * R, 1.3f); if (db != 1) g.drawText (String (db), Rectangle<float> (20, 12).withCentre ({ cx + s * R * 0.79f, cy - c * R * 0.79f }), juce::Justification::centred); }
        const float a = ang (v); g.setColour (red); g.drawLine (cx + std::sin (a) * R * 0.3f, cy - std::cos (a) * R * 0.3f, cx + std::sin (a) * R * 0.97f, cy - std::cos (a) * R * 0.97f, 1.6f);
        g.setColour (gold.withAlpha (0.55f)); g.setFont (bold (10.5f)); g.drawText ("GR dB", r.withTrimmedTop (r.getHeight() - 15), juce::Justification::centred);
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
        auto r = getLocalBounds().toFloat(); if (caption.isNotEmpty()) { auto t = r.removeFromTop (15); g.setFont (bold (13)); g.setColour (dim); g.drawText (caption, t, juce::Justification::centredLeft); g.setColour (silver); g.drawText ((bip && v > 0.05f ? "+" : "") + String (std::abs (v) < 0.05f ? 0.0f : v, 1) + " dB", t, juce::Justification::centredRight); }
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
    void paint (Graphics& g) override
    {
        auto r = getLocalBounds().toFloat(); auto t = r.removeFromTop (18); g.setFont (bold (15)); g.setColour (gold); g.drawText (name, t, juce::Justification::centredLeft); g.setColour (clip ? red : hold > -3 ? gold : silver); g.drawText (clip ? String ("CLIP") : hold < -70 ? String ("---") : String (hold, 1) + " dB", t, juce::Justification::centredRight);
        r.removeFromTop (2); const int seg = 34; const float sw = r.getWidth() / (float) seg;
        for (int c = 0; c < 2; ++c) { auto b = r.removeFromTop (11); r.removeFromTop (3); for (int i = 0; i < seg; ++i) { const float db = -60.0f + 60.0f * (float) (i + 1) / (float) seg; const bool on = lv[c] >= db - 1.7f; const Colour k = db > -3 ? red : db > -12 ? gold : violet; g.setColour (on ? k : k.withAlpha (0.10f)); g.fillRect (b.getX() + sw * (float) i, b.getY(), sw - 1.4f, b.getHeight()); } }
        g.setFont (body (12)); g.setColour (dim); for (int db : { -48, -36, -24, -12, -3 }) g.drawText (String (db), Rectangle<float> (30, 13).withCentre ({ r.getX() + r.getWidth() * (float) (db + 60) / 60.0f, r.getY() + 5 }), juce::Justification::centred);
    }
private:
    std::atomic<float>* src; String name; float lv[2] { -72, -72 }, hold = -72; int ht = 0; bool clip = false;
};
} // namespace ui
