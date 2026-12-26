// MAKETEO - palette, typefaces and shared drawing helpers.
#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "BinaryData.h"

namespace ui
{
using juce::Colour; using juce::Graphics; using juce::Rectangle; using juce::String;

const Colour black { 0xff08090b }, graphite { 0xff17191d }, panel { 0xff101216 }, raised { 0xff1f2227 }, line { 0xff2a2e35 }, silver { 0xffc7cbd1 }, dim { 0xff858b95 },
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

// recessed display (tuner, EQ, preset name)
inline void well (Graphics& g, Rectangle<float> r, float c = 5.0f)
{
    g.setGradientFill (juce::ColourGradient::vertical (Colour (0xff040506), r.getY(), Colour (0xff0b0d10), r.getBottom())); g.fillRoundedRectangle (r, c);
    g.setColour (juce::Colours::black); g.drawRoundedRectangle (r, c, 1.4f); g.setColour (juce::Colours::white.withAlpha (0.07f)); g.drawLine (r.getX() + c, r.getBottom() + 0.6f, r.getRight() - c, r.getBottom() + 0.6f, 1.0f);
}
// brushed faceplate with bevel
inline void plate (Graphics& g, Rectangle<float> r, bool lit, Colour edge, float c = 7.0f)
{
    g.setColour (juce::Colours::black.withAlpha (0.55f)); g.fillRoundedRectangle (r.translated (0, 2.0f), c);
    g.setGradientFill (juce::ColourGradient::vertical (lit ? Colour (0xff22252b) : Colour (0xff17191d), r.getY(), Colour (lit ? 0xff15171b : 0xff111317), r.getBottom())); g.fillRoundedRectangle (r, c);
    {
        juce::Graphics::ScopedSaveState ss (g); g.reduceClipRegion (r.toNearestInt().reduced (2)); juce::Random rnd (17); // brushed grain
        for (float y = r.getY() + 2; y < r.getBottom() - 2; y += 2.0f) { g.setColour (juce::Colours::white.withAlpha (0.004f + 0.011f * rnd.nextFloat())); g.fillRect (r.getX() + 2, y, r.getWidth() - 4, 1.0f); }
    }
    g.setColour (juce::Colours::white.withAlpha (0.10f)); g.drawLine (r.getX() + c, r.getY() + 0.8f, r.getRight() - c, r.getY() + 0.8f, 1.0f);
    g.setColour (edge); g.drawRoundedRectangle (r.reduced (0.6f), c, 1.2f);
}
inline void screw (Graphics& g, float x, float y, float r = 5.0f)
{
    g.setGradientFill (juce::ColourGradient (Colour (0xff9aa0a8), x - r, y - r, Colour (0xff33373d), x + r, y + r, false)); g.fillEllipse (x - r, y - r, 2 * r, 2 * r);
    g.setColour (juce::Colours::black.withAlpha (0.75f)); g.drawEllipse (x - r, y - r, 2 * r, 2 * r, 1.0f); g.drawLine (x - r * 0.55f, y + r * 0.4f, x + r * 0.55f, y - r * 0.4f, 1.5f);
}

class LookAndFeel : public juce::LookAndFeel_V4
{
public:
    LookAndFeel()
    {
        using namespace juce;
        setColour (PopupMenu::backgroundColourId, graphite); setColour (PopupMenu::textColourId, silver); setColour (PopupMenu::highlightedBackgroundColourId, violet.withAlpha (0.35f)); setColour (PopupMenu::highlightedTextColourId, Colours::white); setColour (PopupMenu::headerTextColourId, gold);
        setColour (Label::textColourId, silver); setColour (TextEditor::backgroundColourId, black); setColour (TextEditor::textColourId, Colours::white); setColour (TextEditor::outlineColourId, line); setColour (TextEditor::focusedOutlineColourId, gold);
        setColour (TextEditor::highlightColourId, violet.withAlpha (0.45f)); setColour (CaretComponent::caretColourId, gold); setColour (Label::textWhenEditingColourId, Colours::white);
        setColour (AlertWindow::backgroundColourId, graphite); setColour (AlertWindow::textColourId, silver); setColour (AlertWindow::outlineColourId, gold.withAlpha (0.5f)); setColour (TooltipWindow::backgroundColourId, graphite); setColour (TooltipWindow::textColourId, silver); setColour (TooltipWindow::outlineColourId, gold.withAlpha (0.4f));
        setColour (ComboBox::textColourId, silver); setColour (TextButton::textColourOffId, silver); setColour (TextButton::textColourOnId, Colours::white);
    }
    juce::Font getComboBoxFont (juce::ComboBox& b) override { return bold (juce::jmin (17.0f, (float) b.getHeight() * 0.68f)); }
    juce::Font getPopupMenuFont() override { return body (18.0f); }
    juce::Font getTextButtonFont (juce::TextButton&, int h) override { return bold (juce::jmin (16.0f, (float) h * 0.62f)); }
    juce::Font getAlertWindowTitleFont() override { return head (20.0f); }
    juce::Font getAlertWindowMessageFont() override { return body (17.0f); }
    juce::Font getAlertWindowFont() override { return body (17.0f); }
    juce::Font getLabelFont (juce::Label& l) override { return l.getFont(); }
    void drawButtonBackground (Graphics& g, juce::Button& b, const Colour&, bool hi, bool down) override
    {
        auto r = b.getLocalBounds().toFloat().reduced (1.0f); const bool on = b.getToggleState();
        g.setGradientFill (juce::ColourGradient::vertical (Colour (down ? 0xff14161a : 0xff2a2e34), r.getY(), Colour (down ? 0xff1a1c20 : 0xff1a1c21), r.getBottom())); g.fillRoundedRectangle (r, 4.0f);
        g.setColour (on ? violet : hi ? silver.withAlpha (0.45f) : line); g.drawRoundedRectangle (r, 4.0f, on ? 1.5f : 1.0f);
        if (on) { g.setColour (violet.withAlpha (0.18f)); g.fillRoundedRectangle (r, 4.0f); }
    }
    void drawButtonText (Graphics& g, juce::TextButton& b, bool, bool) override
    { g.setFont (getTextButtonFont (b, b.getHeight())); g.setColour (b.isEnabled() ? (b.getToggleState() ? juce::Colours::white : silver) : dim.withAlpha (0.5f)); g.drawFittedText (b.getButtonText(), b.getLocalBounds().reduced (3, 0), juce::Justification::centred, 1, 0.8f); }
    void drawComboBox (Graphics& g, int w, int h, bool, int, int, int, int, juce::ComboBox& b) override
    {
        auto r = Rectangle<float> (0, 0, (float) w, (float) h).reduced (1.0f); well (g, r, 4.0f); g.setColour (b.isMouseOver (true) ? gold.withAlpha (0.7f) : line); g.drawRoundedRectangle (r, 4.0f, 1.0f);
        juce::Path p; const float cx = (float) w - 10.0f, cy = (float) h * 0.5f; p.addTriangle (cx - 3.5f, cy - 2, cx + 3.5f, cy - 2, cx, cy + 3); g.setColour (gold); g.fillPath (p);
    }
    void positionComboBoxText (juce::ComboBox& b, juce::Label& l) override { l.setBounds (4, 1, b.getWidth() - 19, b.getHeight() - 2); l.setFont (getComboBoxFont (b)); l.setJustificationType (juce::Justification::centred); l.setMinimumHorizontalScale (0.75f); }
    void drawTooltip (Graphics& g, const String& t, int w, int h) override
    { g.fillAll (graphite); g.setColour (gold.withAlpha (0.45f)); g.drawRect (0, 0, w, h); g.setColour (silver); g.setFont (body (16.0f)); g.drawFittedText (t, Rectangle<int> (w, h).reduced (8, 3), juce::Justification::centredLeft, 4); }
    Rectangle<int> getTooltipBounds (const String& t, juce::Point<int> pos, Rectangle<int> area) override
    { const int w = juce::jmin (330, juce::GlyphArrangement::getStringWidthInt (body (16.0f), t) + 24), lines = 1 + (juce::GlyphArrangement::getStringWidthInt (body (16.0f), t) + 20) / 330; return Rectangle<int> (pos.x + 14, pos.y + 16, w, 10 + 18 * lines).constrainedWithin (area); }
};
} // namespace ui
