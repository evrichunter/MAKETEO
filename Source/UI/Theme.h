// MAKETEO - palette, typefaces and shared drawing helpers.
#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "BinaryData.h"

namespace ui
{
using juce::Colour; using juce::Graphics; using juce::Rectangle; using juce::String;

const Colour black { 0xff08090b }, graphite { 0xff17191d }, panel { 0xff101216 }, raised { 0xff1f2227 }, line { 0xff2a2e35 }, silver { 0xffc7cbd1 }, dim { 0xff7d838d },
             gold { 0xffc8a96e }, violet { 0xffa855f7 }, blue { 0xff36c5f0 }, red { 0xffff5a5f }, green { 0xff4ade80 };

inline String T (const char* utf8) { return String::fromUTF8 (utf8); }

struct Faces
{
    juce::Typeface::Ptr head = load (BinaryData::ChakraPetchSemiBold_ttf, BinaryData::ChakraPetchSemiBold_ttfSize), logo = load (BinaryData::ChakraPetchBoldItalic_ttf, BinaryData::ChakraPetchBoldItalic_ttfSize),
                        body = load (BinaryData::BarlowCondensedMedium_ttf, BinaryData::BarlowCondensedMedium_ttfSize), bold = load (BinaryData::BarlowCondensedSemiBold_ttf, BinaryData::BarlowCondensedSemiBold_ttfSize);
    static juce::Typeface::Ptr load (const void* d, int n) { return juce::Typeface::createSystemTypefaceFor (d, (size_t) n); }
};
using SharedFaces = juce::SharedResourcePointer<Faces>;
inline juce::Font head (float h) { SharedFaces f; return juce::Font (juce::FontOptions (f->head).withHeight (h)).withExtraKerningFactor (0.03f); }
inline juce::Font logo (float h) { SharedFaces f; return juce::Font (juce::FontOptions (f->logo).withHeight (h)); }
inline juce::Font body (float h) { SharedFaces f; return juce::Font (juce::FontOptions (f->body).withHeight (h)).withExtraKerningFactor (0.015f); }
inline juce::Font bold (float h) { SharedFaces f; return juce::Font (juce::FontOptions (f->bold).withHeight (h)).withExtraKerningFactor (0.02f); }

// flat display surface (tuner, EQ, gauges)
inline void well (Graphics& g, Rectangle<float> r, float c = 10.0f) { g.setColour (Colour (0xff0a0b0e)); g.fillRoundedRectangle (r, c); g.setColour (juce::Colours::white.withAlpha (0.045f)); g.drawRoundedRectangle (r.reduced (0.5f), c, 1.0f); }
inline void glow (Graphics& g, juce::Point<float> c, float r, Colour k) { g.setGradientFill (juce::ColourGradient (k, c.x, c.y, k.withAlpha (0.0f), c.x + r, c.y, true)); g.fillEllipse (Rectangle<float> (2 * r, 2 * r).withCentre (c)); }

class LookAndFeel : public juce::LookAndFeel_V4
{
public:
    LookAndFeel()
    {
        using namespace juce;
        setColour (PopupMenu::backgroundColourId, graphite); setColour (PopupMenu::textColourId, silver); setColour (PopupMenu::highlightedBackgroundColourId, violet.withAlpha (0.35f)); setColour (PopupMenu::highlightedTextColourId, Colours::white); setColour (PopupMenu::headerTextColourId, gold);
        setColour (Label::textColourId, silver); setColour (TextEditor::backgroundColourId, black); setColour (TextEditor::textColourId, Colours::white); setColour (TextEditor::outlineColourId, line); setColour (TextEditor::focusedOutlineColourId, gold);
        setColour (TextEditor::highlightColourId, violet.withAlpha (0.45f)); setColour (CaretComponent::caretColourId, gold); setColour (Label::textWhenEditingColourId, Colours::white);
        setColour (AlertWindow::backgroundColourId, graphite); setColour (AlertWindow::textColourId, silver); setColour (AlertWindow::outlineColourId, line); setColour (TooltipWindow::backgroundColourId, graphite); setColour (TooltipWindow::textColourId, silver); setColour (TooltipWindow::outlineColourId, gold.withAlpha (0.4f));
        setColour (ComboBox::textColourId, Colours::white); setColour (TextButton::textColourOffId, silver); setColour (TextButton::textColourOnId, Colours::white);
    }
    juce::Font getComboBoxFont (juce::ComboBox& b) override { return bold (juce::jmin (18.0f, (float) b.getHeight() * 0.6f)); }
    juce::Font getPopupMenuFont() override { return body (18.0f); }
    juce::Font getTextButtonFont (juce::TextButton&, int h) override { return bold (juce::jmin (16.0f, (float) h * 0.62f)); }
    juce::Font getAlertWindowTitleFont() override { return head (20.0f); }
    juce::Font getAlertWindowMessageFont() override { return body (17.0f); }
    juce::Font getAlertWindowFont() override { return body (17.0f); }
    juce::Font getLabelFont (juce::Label& l) override { return l.getFont(); }
    void drawButtonBackground (Graphics& g, juce::Button& b, const Colour&, bool hi, bool down) override
    {
        auto r = b.getLocalBounds().toFloat().reduced (1.0f); const float c = juce::jmin (8.0f, r.getHeight() * 0.5f); const bool on = b.getToggleState();
        g.setColour (on ? violet.withAlpha (0.22f) : juce::Colours::white.withAlpha (down ? 0.10f : hi ? 0.08f : 0.04f)); g.fillRoundedRectangle (r, c);
    }
    void drawButtonText (Graphics& g, juce::TextButton& b, bool, bool) override
    { g.setFont (getTextButtonFont (b, b.getHeight())); g.setColour (b.isEnabled() ? (b.getToggleState() ? juce::Colours::white : silver) : dim.withAlpha (0.5f)); g.drawFittedText (b.getButtonText(), b.getLocalBounds().reduced (3, 0), juce::Justification::centred, 1, 0.8f); }
    void drawComboBox (Graphics& g, int w, int h, bool, int, int, int, int, juce::ComboBox& b) override
    {
        auto r = Rectangle<float> (0, 0, (float) w, (float) h).reduced (1.0f); g.setColour (juce::Colours::white.withAlpha (b.isMouseOver (true) ? 0.10f : 0.055f)); g.fillRoundedRectangle (r, 8.0f);
        juce::Path p; const float cx = (float) w - 15.0f, cy = (float) h * 0.5f; p.startNewSubPath (cx - 4, cy - 2); p.lineTo (cx, cy + 2.5f); p.lineTo (cx + 4, cy - 2); g.setColour (dim); g.strokePath (p, juce::PathStrokeType (1.6f));
    }
    void positionComboBoxText (juce::ComboBox& b, juce::Label& l) override { l.setBounds (12, 1, b.getWidth() - 36, b.getHeight() - 2); l.setFont (getComboBoxFont (b)); l.setJustificationType (juce::Justification::centredLeft); l.setMinimumHorizontalScale (0.75f); }
    void drawTooltip (Graphics& g, const String& t, int w, int h) override
    { g.fillAll (raised); g.setColour (silver); g.setFont (body (16.0f)); g.drawFittedText (t, Rectangle<int> (w, h).reduced (8, 3), juce::Justification::centredLeft, 4); }
    Rectangle<int> getTooltipBounds (const String& t, juce::Point<int> pos, Rectangle<int> area) override
    { const int w = juce::jmin (330, juce::GlyphArrangement::getStringWidthInt (body (16.0f), t) + 24), lines = 1 + (juce::GlyphArrangement::getStringWidthInt (body (16.0f), t) + 20) / 330; return Rectangle<int> (pos.x + 14, pos.y + 16, w, 10 + 18 * lines).constrainedWithin (area); }
};
} // namespace ui
