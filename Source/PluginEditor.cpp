#include "PluginEditor.h"

using namespace ui;

namespace
{
// A group of controls inside a module. Controls are written "param_id=Caption".
struct Section { const char* title; juce::StringArray power, controls; int cols; int meter = -1; };
struct Module { const char* tab; const char* name; const char* text; juce::StringArray power; std::vector<Section> simple, all; }; // `all` empty: nothing else to show

constexpr int kMain = 9, kParallels = 6, kInputPage = 15;

const std::vector<Module>& modules()
{
    static const std::vector<Module> m = {
        { "AUTOTUNE", "AUTOTUNE PRO", "Elegí el tono y la escala del tema.", { "at_byp" },
          { { "", {}, { "at_retune=Retune Speed", "at_human=Humanize" }, 2 } },
          { { "", {}, { "at_retune=Retune", "at_human=Humanize", "at_flex=Flex Tune", "at_vib=Vibrato", "at_trans=Transpose", "at_fshift=Formant", "at_fcorr=Formant Corr.", "at_input=Tipo de voz" }, 4 } } },
        { "RIDER", "VOCAL RIDER", "Nivela tu voz solo, antes de comprimir.", { "rd_byp" },
          { { "", {}, { "rd_target=Target", "rd_range=Range", "rd_speed=Speed" }, 3 } },
          { { "", {}, { "rd_target=Target", "rd_range=Range", "rd_speed=Speed", "rd_sens=Sensitivity", "rd_up=Upward", "rd_down=Downward", "rd_man=Manual" }, 4 } } },
        { "PREAMP", "ANALOG PREAMP", "Color de consola, micrófono valvular y realce.", { "hw_byp", "u47_byp", "rv_byp" },
          { { "HOLLYWOOD", { "hw_byp" }, { "hw_drive=Drive" }, 1 }, { "U47", { "u47_byp" }, { "u47_amt=Intensity" }, 1 }, { "REVIVAL", { "rv_byp" }, { "rv_amt=Intensity" }, 1 } },
          { { "HOLLYWOOD", { "hw_byp" }, { "hw_in=Input", "hw_drive=Drive", "hw_sat=Saturation", "hw_out=Output" }, 2 }, { "U47", { "u47_byp" }, { "u47_prox=Proximity", "u47_body=Body", "u47_pres=Presence", "u47_color=Color", "u47_amt=Intensity" }, 3 }, { "REVIVAL", { "rv_byp" }, { "rv_shim=Shimmer", "rv_thick=Thickness", "rv_amt=Intensity" }, 2 } } },
        { "PRO EQ", "PARAMETRIC EQ", "Arrastrá los puntos. Rueda: ancho. Doble clic: prende o apaga.", { "eq_byp" }, {}, {} },
        { "DE-ESSER", "DUAL DE-ESSER", "Uno doma las S altas, el otro las S bajas.", { "dh_byp", "dl_byp" },
          { { "S ALTAS", { "dh_byp" }, { "dh_thr=Threshold", "dh_range=Range" }, 2, mk::MT_DH }, { "S BAJAS", { "dl_byp" }, { "dl_thr=Threshold", "dl_range=Range" }, 2, mk::MT_DL } },
          { { "S ALTAS", { "dh_byp" }, { "dh_freq=Frequency", "dh_thr=Threshold", "dh_range=Range", "dh_sens=Sensitivity", "dh_att=Attack", "dh_rel=Release", "dh_listen=Listen" }, 4 }, { "S BAJAS", { "dl_byp" }, { "dl_freq=Frequency", "dl_thr=Threshold", "dl_range=Range", "dl_sens=Sensitivity", "dl_att=Attack", "dl_rel=Release", "dl_listen=Listen" }, 4 } } },
        { "1176", "1176 REV A", "Agarra los picos. Más Input, más compresión.", { "fet_byp" }, { { "", {}, { "fet_in=Input", "fet_out=Output" }, 2 } }, { { "", {}, { "fet_in=Input", "fet_out=Output", "fet_color=Analog Color", "fet_att=Attack", "fet_rel=Release" }, 3 } } },
        { "LA-2A", "LA-2A", "Suaviza y da densidad después del 1176.", { "la_byp" }, { { "", {}, { "la_pr=Peak Reduction", "la_gain=Gain", "la_color=Analog Color" }, 3 } }, {} },
        { "SSL J", "SSL 4000 J", "Ecualizador de consola.", { "ssl_byp" }, { { "", {}, { "ssl_lf_gain=Low", "ssl_lmf_gain=Low Mid", "ssl_hmf_gain=High Mid", "ssl_hf_gain=High" }, 4 } },
          { { "LOW", {}, { "ssl_lf_gain=Gain", "ssl_lf_freq=Freq", "ssl_lf_bell=Bell" }, 2 }, { "LOW MID", {}, { "ssl_lmf_gain=Gain", "ssl_lmf_freq=Freq", "ssl_lmf_q=Q" }, 2 }, { "HIGH MID", {}, { "ssl_hmf_gain=Gain", "ssl_hmf_freq=Freq", "ssl_hmf_q=Q" }, 2 }, { "HIGH", {}, { "ssl_hf_gain=Gain", "ssl_hf_freq=Freq", "ssl_hf_bell=Bell" }, 2 }, { "FILTROS", {}, { "ssl_hpf_freq=High Pass", "ssl_lpf_freq=Low Pass", "ssl_hpf_on=HPF", "ssl_lpf_on=LPF" }, 2 } } },
        { "MAAG EQ4", "MAAG EQ4", "Air Band abre la voz sin ponerla áspera.", { "mg_byp" }, { { "", {}, { "mg_sub=Sub", "mg_160=160 Hz", "mg_2k5=2.5 kHz", "mg_air=Air Band" }, 4 } },
          { { "", {}, { "mg_sub=Sub", "mg_40=40 Hz", "mg_160=160 Hz", "mg_650=650 Hz", "mg_2k5=2.5 kHz", "mg_5k=5 kHz", "mg_air=Air Band", "mg_airf=Air Freq", "mg_out=Output" }, 5 } } },
        { "REVERB", "REVERB", "Espacio y profundidad.", { "rvb_on" }, { { "", {}, { "rvb_algo=Mode", "rvb_era=Color", "rvb_decay=Decay", "rvb_pre=Pre-Delay" }, 4 } },
          { { "", {}, { "rvb_decay=Decay", "rvb_pre=Pre-Delay", "rvb_size=Size", "rvb_attack=Attack", "rvb_ediff=Early Diff", "rvb_ldiff=Late Diff", "rvb_mrate=Mod Rate", "rvb_mod=Mod Depth", "rvb_hifreq=High Freq", "rvb_hishelf=High Shelf", "rvb_bassfreq=Bass Freq", "rvb_bassmult=Bass Mult", "rvb_hc=High Cut", "rvb_lc=Low Cut", "rvb_width=Width", "rvb_out=Output" }, 8 } } },
        { "DELAY", "DELAY", "Ecos al tempo del proyecto.", { "dly_on" }, { { "", {}, { "dly_div=Nota", "dly_pp=Ping Pong", "dly_fb=Feedback", "dly_lp=Low Pass" }, 4 } },
          { { "", {}, { "dly_div=Nota", "dly_sync=Sync", "dly_time=Time", "dly_fb=Feedback", "dly_pp=Ping Pong", "dly_analog=Analog", "dly_lofi=Lo-Fi", "dly_hp=High Pass", "dly_lp=Low Pass", "dly_mod=Mod Depth", "dly_mrate=Mod Rate", "dly_width=Width", "dly_out=Output" }, 7 } } },
        { "NEW YORK", "NEW YORK", "Una copia muy comprimida que suma cuerpo.", { "ny_on" }, { { "", {}, { "ny_thr=Threshold", "ny_makeup=Makeup", "ny_sat=Saturation" }, 3 } },
          { { "", {}, { "ny_thr=Threshold", "ny_ratio=Ratio", "ny_att=Attack", "ny_rel=Release", "ny_knee=Knee", "ny_makeup=Makeup", "ny_sat=Saturation", "ny_out=Output" }, 4 } } },
        { "BRILLO", "BRIGHTNESS", "Exciter, aire y una copia en vivo de tu EQ.", { "br_on" }, { { "", {}, { "br_drive=Exciter", "br_midair=Mid Air", "br_hiair=High Air", "br_eqamt=Copia del EQ" }, 4 } },
          { { "", {}, { "br_drive=Exciter", "br_harm=Harmonics", "br_midair=Mid Air", "br_hiair=High Air", "br_eqamt=Copia del EQ", "br_out=Output" }, 6 } } },
        { "DOUBLER", "DOUBLER", "Abre la voz a los costados sin mover el centro.", { "dbl_on" }, { { "", {}, { "dbl_width=Width", "dbl_spread=Spread", "dbl_mod=Modulation" }, 3 } },
          { { "", {}, { "dbl_width=Width", "dbl_spread=Spread", "dbl_mod=Modulation", "dbl_out=Output", "dbl_detl=Detune L", "dbl_detr=Detune R", "dbl_dlyl=Delay L", "dbl_dlyr=Delay R" }, 4 } } },
        { "TUBE", "TUBE", "Calidez y armónicos de válvula.", { "tb_on" }, { { "", {}, { "tb_drive=Drive", "tb_char=Character", "tb_warm=Warmth", "tb_tone=Tone" }, 4 } },
          { { "", {}, { "tb_drive=Drive", "tb_char=Character", "tb_harm=Harmonics", "tb_warm=Warmth", "tb_tone=Tone", "tb_out=Output" }, 6 } } },
        { "", "ENTRADA", "Cómo entra tu micrófono al plugin.", {}, { { "", {}, { "in_mode=Canal del mic", "gate_on=Reducir ruido", "gate_thr=Umbral de ruido", "out_safe=Anti-clip" }, 4 } }, {} } };
    return m;
}
Colour colourOf (int module) { return module < kMain || module == kInputPage ? violet : blue; }

// one parameter as a knob, a drop-down or a switch, depending on its type
std::unique_ptr<juce::Component> makeControl (MaketeoProcessor& p, const String& def, Colour c)
{
    const auto id = def.upToFirstOccurrenceOf ("=", false, false), cap = def.fromFirstOccurrenceOf ("=", false, false);
    switch (spec (id).kind)
    {
        case mk::K_FLOAT: return std::make_unique<Knob> (p, id, cap, c);
        case mk::K_CHOICE: return std::make_unique<Choice> (p, id, cap);
        default: { auto b = std::make_unique<Power> (p, juce::StringArray { id }, c, cap); b->setTooltip (T (describe (spec (id)))); return b; }
    }
}
void collectLive (juce::Component& c, std::vector<Live*>& out) { if (auto* l = dynamic_cast<Live*> (&c)) out.push_back (l); for (auto* k : c.getChildren()) collectLive (*k, out); }

struct Clickable : juce::Component, juce::SettableTooltipClient
{
    Clickable() { setMouseCursor (juce::MouseCursor::PointingHandCursor); }
    std::function<void()> onClick;
    void mouseUp (const juce::MouseEvent& e) override { if (onClick && isEnabled() && getLocalBounds().contains (e.getPosition())) onClick(); }
    void mouseEnter (const juce::MouseEvent&) override { repaint(); }
    void mouseExit (const juce::MouseEvent&) override { repaint(); }
};

struct Icon : Clickable // line icons, drawn on a 20 x 20 grid
{
    enum Kind { undo, redo, prev, next, menu };
    explicit Icon (Kind k, const char* tip) : kind (k) { setTooltip (T (tip)); }
    void enablementChanged() override { repaint(); }
    void paint (Graphics& g) override
    {
        juce::Path p;
        if (kind == menu) for (float y : { 5.0f, 10.0f, 15.0f }) { p.startNewSubPath (3, y); p.lineTo (17, y); }
        else if (kind == prev || kind == next) { p.startNewSubPath (12, 4); p.lineTo (7, 10); p.lineTo (12, 16); }
        else { p.startNewSubPath (7, 3); p.lineTo (3, 7); p.lineTo (7, 11); p.startNewSubPath (3, 7); p.lineTo (12, 7); p.cubicTo (19, 7, 19, 16, 12, 16); p.lineTo (8, 16); }
        if (kind == redo || kind == next) p.applyTransform (juce::AffineTransform::scale (-1, 1).translated (20, 0));
        p.applyTransform (juce::AffineTransform::translation ((float) getWidth() * 0.5f - 10, (float) getHeight() * 0.5f - 10));
        g.setColour (! isEnabled() ? dim.withAlpha (0.3f) : isMouseOver() ? juce::Colours::white : silver.withAlpha (0.75f)); g.strokePath (p, { 1.7f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded });
    }
    Kind kind;
};

// round power light: the node of a module on the signal line
struct Node : Clickable
{
    Node (MaketeoProcessor& p, const juce::StringArray& ids, Colour c) : sw (p, ids, c), colour (c) { setTooltip (T ("Encender / apagar")); sw.onChange = [this] { repaint(); if (onChange) onChange(); }; onClick = [this] { sw.toggle(); }; }
    bool isOn() const { return sw.isOn(); }
    std::function<void()> onChange;
    void paint (Graphics& g) override
    {
        const auto c = getLocalBounds().toFloat().getCentre(); const bool on = isOn(); auto dot = [&] (float r) { return Rectangle<float> (2 * r, 2 * r).withCentre (c); };
        g.setColour (black); g.fillEllipse (dot (10)); if (on) glow (g, c, 14, colour.withAlpha (0.55f));
        if (on) { g.setColour (colour); g.fillEllipse (dot (6)); g.setColour (juce::Colours::white.withAlpha (0.85f)); g.fillEllipse (dot (2.4f)); } else { g.setColour (isMouseOver() ? silver : dim.withAlpha (0.7f)); g.drawEllipse (dot (5.2f), 1.5f); }
    }
    Power sw; Colour colour;
};

// ================================================================== main chain: one stop on the signal line
class Stop : public Clickable
{
public:
    Stop (MaketeoProcessor& p, int i) : index (i), node (p, modules()[(size_t) i].power, violet) { addAndMakeVisible (node); node.onChange = [this] { repaint(); }; setTooltip (T (modules()[(size_t) i].text)); }
    void setSelected (bool s) { if (s != sel) { sel = s; repaint(); } }
    void resized() override { node.setBounds (getWidth() / 2 - 15, 2, 30, 30); }
    void paint (Graphics& g) override
    {
        if (sel) { g.setColour (juce::Colours::white.withAlpha (0.06f)); g.fillRoundedRectangle (getLocalBounds().toFloat().withTrimmedTop (32).reduced (8, 0), 8); }
        g.setColour (sel ? juce::Colours::white : ! node.isOn() ? dim.withAlpha (0.7f) : isMouseOver() ? juce::Colours::white : silver.withAlpha (0.85f)); g.setFont (bold (18)); g.drawText (T (modules()[(size_t) index].tab), getLocalBounds().withTrimmedTop (32), juce::Justification::centred);
    }
private:
    int index; Node node; bool sel = false;
};

// ================================================================== parallel effect: name, MIX and activity
class Send : public Clickable, public Live
{
public:
    Send (MaketeoProcessor& p, int i) : proc (p), slot (i), node (p, modules()[(size_t) (kMain + i)].power, blue)
    {
        static const char* mix[kParallels] = { "rvb_mix", "dly_mix", "ny_mix", "br_mix", "dbl_mix", "tb_mix" };
        knob = std::make_unique<Knob> (p, mix[i], "", blue); addAndMakeVisible (node); addAndMakeVisible (*knob); node.onChange = [this] { lit(); }; lit(); setTooltip (T (modules()[(size_t) (kMain + i)].text));
    }
    void setSelected (bool s) { if (s != sel) { sel = s; repaint(); } }
    void tick() override { const float t = node.isOn() ? juce::jlimit (0.0f, 1.0f, (juce::Decibels::gainToDecibels (proc.meter (mk::MT_PAR0 + slot), -48.0f) + 48.0f) / 48.0f) : 0.0f, n = v + (t - v) * (t > v ? 0.7f : 0.22f); if (std::abs (n - v) > 0.004f) { v = n; repaint (0, getHeight() - 8, getWidth(), 8); } }
    void resized() override { node.setBounds (14, 9, 30, 30); knob->setBounds (getWidth() / 2 - 60, 40, 120, 124); }
    void paint (Graphics& g) override
    {
        auto r = getLocalBounds().toFloat(); g.setColour (juce::Colours::white.withAlpha (sel ? 0.065f : isMouseOver (true) ? 0.045f : 0.025f)); g.fillRoundedRectangle (r, 12);
        g.setColour (node.isOn() ? juce::Colours::white : dim); g.setFont (bold (18)); g.drawText (T (modules()[(size_t) (kMain + slot)].tab), Rectangle<int> (48, 9, getWidth() - 56, 30), juce::Justification::centredLeft);
        if (v > 0.01f) { g.setColour (blue.withAlpha (0.8f)); g.fillRoundedRectangle (16, r.getBottom() - 5, (r.getWidth() - 32) * v, 2, 1); }
    }
private:
    void lit() { knob->setAlpha (node.isOn() ? 1.0f : 0.35f); repaint(); }
    MaketeoProcessor& proc; int slot; Node node; std::unique_ptr<Knob> knob; bool sel = false; float v = 0;
};

// ================================================================== centre stage: the selected module
class Stage : public juce::Component
{
public:
    static constexpr int W = 960, H = 384, X0 = 32, X1 = W - 32, Y0 = 96, Y1 = H - 22;

    Stage (MaketeoProcessor& p, int idx, bool all) : proc (p), index (idx), col (colourOf (idx)), showAll (all && ! modules()[(size_t) idx].all.empty())
    {
        const auto& m = modules()[(size_t) idx]; setSize (W, H);
        if (! m.power.isEmpty()) { power = std::make_unique<Power> (p, m.power, col); addAndMakeVisible (*power); power->setBounds (X0, 32, 40, 24); power->onChange = [this] { dimIfOff(); }; }
        if (! m.all.empty()) { more.setButtonText (T (showAll ? "MENOS" : "MÁS CONTROLES")); more.setBounds (X1 - 138, 28, 138, 34); addAndMakeVisible (more); more.onClick = [this] { juce::MessageManager::callAsync ([f = onMore, a = ! showAll] { if (f) f (a); }); }; }
        if (idx == 3) eq(); else layout (showAll ? m.all : m.simple, display()); dimIfOff();
    }
    std::function<void (bool)> onMore;
    void paint (Graphics& g) override
    {
        auto r = getLocalBounds().toFloat(); g.setGradientFill (juce::ColourGradient::vertical (Colour (0xff15161b), 0, Colour (0xff0e0f12), r.getBottom())); g.fillRoundedRectangle (r, 16);
        { juce::Graphics::ScopedSaveState ss (g); juce::Path c; c.addRoundedRectangle (r, 16); g.reduceClipRegion (c); glow (g, { r.getCentreX(), -120 }, 480, col.withAlpha (0.13f)); }
        g.setColour (juce::Colours::white.withAlpha (0.06f)); g.drawRoundedRectangle (r.reduced (0.5f), 16, 1);
        const auto& m = modules()[(size_t) index]; const int x = power != nullptr ? X0 + 52 : X0; g.setColour (juce::Colours::white); g.setFont (head (25)); g.drawText (T (m.name), x, 20, 420, 30, juce::Justification::centredLeft); g.setColour (dim); g.setFont (body (18)); g.drawText (T (m.text), x, 50, 600, 22, juce::Justification::centredLeft);
        g.setFont (bold (17)); for (auto& t : titles) { g.setColour (silver); g.drawText (t.t, t.r, juce::Justification::centredLeft); }
    }
private:
    // the module's own display at the left of the body; returns where the controls start
    int display()
    {
        auto& p = proc; const int h = Y1 - Y0;
        if (index == 0)
        {
            if (showAll) add (std::make_unique<Keys> (p), { X0, Y0 + 44, 290, 160 }); else add (std::make_unique<Tuner> (p, false), { X0, Y0, 330, h });
            const int x = showAll ? X0 + 314 : X0 + 362; add (makeControl (p, "at_key=Tono", col), { x, Y0 + 14, 150, 58 }); add (makeControl (p, "at_scale=Escala", col), { x, Y0 + 88, 150, 58 }); add (std::make_unique<Segments> (p, "at_mode", col, juce::StringArray { "NATURAL", "HARD" }), { x, Y0 + 184, 150, 40 }); return x + 170;
        }
        if (index == 5 || index == 6)
        {
            add (std::make_unique<NeedleVU> (p, index == 5 ? mk::MT_FET : mk::MT_LA), { X0, Y0, 330, h - 56 });
            add (std::make_unique<Segments> (p, index == 5 ? "fet_ratio" : "la_mode", col, index == 5 ? juce::StringArray { "4:1", "8:1", "12:1", "20:1" } : juce::StringArray { "COMPRESS", "LIMIT" }), { X0, Y1 - 40, 330, 40 }); return X0 + 354;
        }
        if (index == 1) { add (std::make_unique<Bar> ([&p] { return p.meter (mk::MT_RIDER); }, 12.0f, true, col, "Ganancia"), { X0 + 4, Y0 + 100, 250, 48 }); return X0 + 284; }
        if (index == 11) { add (std::make_unique<Bar> ([&p] { return p.meter (mk::MT_NY); }, 20.0f, false, col, T ("Reducción")), { X0 + 4, Y0 + 100, 250, 48 }); return X0 + 284; }
        if (index == 9 && showAll) { add (makeControl (p, "rvb_algo=Mode", col), { X0, Y0 + 30, 140, 60 }); add (makeControl (p, "rvb_era=Color", col), { X0, Y0 + 162, 140, 60 }); return X0 + 160; }
        return X0;
    }
    void layout (const std::vector<Section>& secs, int x0)
    {
        auto& p = proc; int cols = 0; bool titled = false; for (auto& s : secs) { cols += s.cols; titled |= *s.title != 0; }
        const int n = (int) secs.size(), gap = 26, avail = X1 - x0 - gap * (n - 1); const float cw = juce::jmin (n > 1 && cols == n ? 270.0f : 200.0f, (float) avail / (float) cols); float fx = (float) x0 + ((float) avail - cw * (float) cols) * 0.5f;
        for (auto& s : secs)
        {
            const float w = cw * (float) s.cols; const int cnt = s.controls.size(), rows = (cnt + s.cols - 1) / s.cols, top = Y0 + (titled ? 34 : 0), rh = (Y1 - top) / rows; Power* gate = nullptr;
            if (! s.power.isEmpty()) { auto q = std::make_unique<Power> (p, s.power, col, T (s.title)); gate = q.get(); const int tw = juce::jmin (150, (int) w); add (std::move (q), { cnt == 1 ? (int) (fx + (w - (float) tw) * 0.5f) : (int) fx + 6, Y0, tw, 26 }); } else if (titled) titles.push_back ({ { (int) fx + 6, Y0, (int) w, 26 }, T (s.title) });
            if (s.meter >= 0) add (std::make_unique<Bar> ([&p, id = s.meter] { return p.meter (id); }, 10.0f, false, col), { (int) fx + 160, Y0 + 9, (int) w - 170, 8 });
            std::vector<juce::Component*> group;
            for (int i = 0; i < cnt; ++i)
            {
                auto c = makeControl (p, T (s.controls[i].toRawUTF8()), col); const Rectangle<int> cell ((int) (fx + cw * (float) (i % s.cols)), top + (i / s.cols) * rh, (int) cw, rh); const int side = juce::jmin (150, cell.getWidth() - 8);
                const bool knob = dynamic_cast<Knob*> (c.get()) != nullptr, choice = dynamic_cast<Choice*> (c.get()) != nullptr;
                group.push_back (c.get()); add (std::move (c), knob ? cell.withSizeKeepingCentre (side, juce::jmin (rh - 6, side + 46)) : choice ? cell.withSizeKeepingCentre (juce::jmin (156, cell.getWidth() - 6), 60) : cell.withSizeKeepingCentre (juce::jmin (150, cell.getWidth() - 4), juce::jmin (rh, 90)));
            }
            if (gate != nullptr) { gate->onChange = [gate, group] { for (auto* c : group) c->setAlpha (gate->isOn() ? 1.0f : 0.35f); }; gate->onChange(); }
            fx += w + (float) gap;
        }
    }
    void eq()
    {
        auto gr = std::make_unique<EqGraph> (proc, false); graph = gr.get(); add (std::move (gr), { X0, Y0 - 8, 626, Y1 - Y0 + 8 }); graph->onSelect = [this] (int b) { band (b); };
        for (int i = 0; i < 8; ++i) { auto b = std::make_unique<juce::TextButton> (String (i + 1)); b->onClick = [this, i] { band (i); }; bandBtn[i] = b.get(); add (std::move (b), { 678 + i * 31, Y0 - 8, 30, 30 }); } band (4);
    }
    void band (int b)
    {
        graph->selected = b; for (int i = 0; i < 8; ++i) bandBtn[i]->setToggleState (i == b, juce::dontSendNotification); for (auto& c : bandUi) removeChildComponent (c.get()); bandUi.clear();
        auto put = [&] (const String& def, Rectangle<int> r) { auto c = makeControl (proc, def, col); addAndMakeVisible (*c); c->setBounds (r); bandUi.push_back (std::move (c)); };
        put (EqGraph::id (b, 0) + "=Banda " + String (b + 1), { 678, Y0 + 40, 110, 34 }); put (EqGraph::id (b, 1), { 798, Y0 + 39, 128, 36 }); put (EqGraph::id (b, 3) + "=Gain", { 742, Y0 + 84, 120, 100 }); put (EqGraph::id (b, 2) + "=Freq", { 678, Y0 + 178, 120, 88 }); put (EqGraph::id (b, 4) + "=Q", { 806, Y0 + 178, 120, 88 }); graph->repaint();
    }
    void add (std::unique_ptr<juce::Component> c, Rectangle<int> b) { addAndMakeVisible (*c); c->setBounds (b); parts.push_back (std::move (c)); }
    void dimIfOff() { if (power == nullptr || modules()[(size_t) index].power.size() > 1) return; for (auto& c : parts) c->setAlpha (power->isOn() ? 1.0f : 0.35f); }
    struct Title { Rectangle<int> r; String t; };
    MaketeoProcessor& proc; int index; Colour col; bool showAll; std::unique_ptr<Power> power; juce::TextButton more; std::vector<Title> titles; std::vector<std::unique_ptr<juce::Component>> parts, bandUi; EqGraph* graph = nullptr; juce::TextButton* bandBtn[8] {};
};

struct PresetName : Clickable, Live
{
    explicit PresetName (MaketeoProcessor& p) : proc (p) { setTooltip (T ("Elegir o guardar un preset. Tu tono, escala y nivel de micrófono no cambian")); }
    void tick() override { auto n = proc.currentPresetName(); if (n != shown) { shown = n; repaint(); } }
    void paint (Graphics& g) override { auto r = getLocalBounds().toFloat(); g.setColour (juce::Colours::white.withAlpha (isMouseOver() ? 0.09f : 0.05f)); g.fillRoundedRectangle (r, 10); g.setColour (juce::Colours::white); g.setFont (head (19)); g.drawFittedText (shown, r.reduced (12, 0).toNearestInt(), juce::Justification::centred, 1, 0.7f); }
    MaketeoProcessor& proc; String shown;
};
} // namespace

// ================================================================== canvas
struct MaketeoEditor::Canvas : juce::Component
{
    static constexpr int kChainX = 120, kStopW = 106, kChainY = 84, kStageY = 166, kSendY = 568;

    Canvas (MaketeoEditor& e, MaketeoProcessor& p) : ed (e), proc (p), inMeter (p.inPeak, "IN"), outMeter (p.outPeak, "OUT"), preset (p), prev (Icon::prev, "Preset anterior"), next (Icon::next, "Preset siguiente"), undoB (Icon::undo, "Deshacer"), redoB (Icon::redo, "Rehacer"), menu (Icon::menu, "Ajustes")
    {
        auto A = [&] (juce::Component& c, int x, int y, int w, int h) { addAndMakeVisible (c); c.setBounds (x, y, w, h); };
        A (prev, 418, 20, 34, 40); A (preset, 456, 20, 288, 40); A (next, 748, 20, 34, 40); A (undoB, 1058, 22, 36, 36); A (redoB, 1096, 22, 36, 36); A (menu, 1140, 22, 36, 36);
        A (inBtn, 16, kStageY, 88, 28); A (inMeter, 16, kStageY + 38, 88, 196); A (cal, 16, kStageY + 352, 88, 32); A (outMeter, 1096, kStageY + 38, 88, 196); inTrim = makeControl (p, "in_trim", violet); outTrim = makeControl (p, "out_trim", violet); A (*inTrim, 16, kStageY + 244, 88, 100); A (*outTrim, 1096, kStageY + 244, 88, 100);
        inBtn.setButtonText ("ENTRADA"); inBtn.setTooltip (T ("Canal del micrófono, reducción de ruido y anti-clip")); inBtn.onClick = [this] { select (kInputPage); };
        cal.setTooltip (T ("Tocá y cantá 5 segundos a volumen normal: ajusta la entrada para que toda la cadena trabaje en su punto")); cal.onClick = [this] { if (proc.calibrationProgress() >= 0) proc.cancelCalibration(); else { result = {}; proc.startCalibration(); } };
        prev.onClick = [this] { step (-1); }; next.onClick = [this] { step (1); }; undoB.onClick = [this] { proc.undo.undo(); }; redoB.onClick = [this] { proc.undo.redo(); }; preset.onClick = [this] { presetMenu(); }; menu.onClick = [this] { settings(); };
        for (int i = 0; i < kMain; ++i) { stops.push_back (std::make_unique<Stop> (proc, i)); stops.back()->onClick = [this, i] { select (i); }; A (*stops.back(), kChainX + 3 + i * kStopW, kChainY, kStopW, 66); }
        for (int i = 0; i < kParallels; ++i) { sends.push_back (std::make_unique<Send> (proc, i)); sends.back()->onClick = [this, i] { select (kMain + i); }; A (*sends.back(), 16 + i * 196, kSendY, 188, 172); }
        select (juce::jlimit (0, kInputPage, (int) proc.apvts.state.getProperty ("uiModule", 0)));
    }
    void select (int i, bool all = false)
    {
        proc.apvts.state.setProperty ("uiModule", i, nullptr); for (int k = 0; k < kMain; ++k) stops[(size_t) k]->setSelected (k == i); for (int k = 0; k < kParallels; ++k) sends[(size_t) k]->setSelected (k + kMain == i); inBtn.setToggleState (i == kInputPage, juce::dontSendNotification);
        stage = std::make_unique<Stage> (proc, i, all); juce::Component::SafePointer<Canvas> s (this); stage->onMore = [s, i] (bool a) { if (s) s->select (i, a); }; addAndMakeVisible (*stage); stage->setTopLeftPosition (kChainX, kStageY); live.clear(); collectLive (*this, live);
    }
    void tick()
    {
        for (auto* l : live) l->tick(); undoB.setEnabled (proc.undo.canUndo()); redoB.setEnabled (proc.undo.canRedo());
        const float pr = proc.calibrationProgress(); float db; if (proc.finishCalibrationIfReady (db)) { result = (db > 0 ? "+" : "") + String (db, 1) + " dB"; resultTicks = 120; }
        cal.setButtonText (pr >= 0 ? T ("CANTÁ ") + String (juce::roundToInt (pr * 100)) + "%" : resultTicks > 0 ? result : String ("CALIBRAR")); if (resultTicks > 0) --resultTicks; cal.setToggleState (pr >= 0 || resultTicks > 0, juce::dontSendNotification);
        if (++slow % 12 == 0) { const bool on = value (proc, "at_byp") < 0.5f, v = on && proc.meter (mk::MT_AT_VOICED) > 0.5f; const String f = T ("Latencia 0 samples   ·   Afinando ") + String (v ? proc.meter (mk::MT_AT_DELAY) : on ? 0.1f : 0.0f, 1) + T (" ms   ·   CPU ") + String (proc.cpuLoad.load() * 100.0f, 1) + " %"; if (f != foot) { foot = f; repaint (0, kH - 32, kW, 32); } }
    }
    void paint (Graphics& g) override
    {
        g.fillAll (black); glow (g, { 600, 330 }, 620, violet.withAlpha (0.07f)); glow (g, { 600, 760 }, 560, blue.withAlpha (0.05f));
        { juce::GlyphArrangement ga; ga.addLineOfText (logo (37), "MAKETEO", 24, 44); juce::Path p; ga.createPath (p); juce::ColourGradient c = juce::ColourGradient::vertical (juce::Colours::white, 18, Colour (0xff9aa0a8), 46); g.setGradientFill (c); g.fillPath (p); }
        g.setFont (bold (14).withExtraKerningFactor (0.16f)); g.setColour (gold); g.drawText ("BY @EVRICHUNTER", 25, 49, 250, 17, juce::Justification::left);
        const float y = kChainY + 17; juce::ColourGradient n (violet.withAlpha (0.0f), 60, y, violet.withAlpha (0.0f), 1140, y, false); n.addColour (0.12, violet.withAlpha (0.55f)); n.addColour (0.88, violet.withAlpha (0.55f)); g.setGradientFill (n); g.fillRect (60.0f, y - 0.75f, 1080.0f, 1.5f); // signal line
        g.setFont (bold (16)); g.setColour (silver); g.drawText ("SALIDA", 1096, kStageY, 88, 28, juce::Justification::centred); g.setFont (body (15)); g.setColour (dim.withAlpha (0.8f)); g.drawText (foot, 0, kH - 30, kW, 20, juce::Justification::centred);
    }
    void step (int d) { const auto names = proc.factoryPresetNames(); const auto files = proc.userPresetFiles(); const int n = names.size() + files.size(); int c = names.indexOf (proc.currentPresetName()); if (c < 0) for (int i = 0; i < files.size(); ++i) if (files[i].getFileNameWithoutExtension() == proc.currentPresetName()) c = names.size() + i; load ((juce::jmax (c, 0) + d + n) % n); }
    void load (int i) { const int n = proc.factoryPresetNames().size(); if (i < n) proc.loadFactoryPreset (i); else { const auto f = proc.userPresetFiles(); if (i - n < f.size()) proc.loadUserPreset (f[i - n]); } }
    void presetMenu()
    {
        static constexpr int kSave = 100000; juce::PopupMenu m; const auto cur = proc.currentPresetName(); int id = 1; for (auto& n : proc.factoryPresetNames()) m.addItem (id++, n, true, n == cur);
        const auto f = proc.userPresetFiles(); if (! f.isEmpty()) { m.addSeparator(); m.addSectionHeader ("MIS PRESETS"); for (auto& x : f) m.addItem (id++, x.getFileNameWithoutExtension(), true, x.getFileNameWithoutExtension() == cur); } m.addSeparator(); m.addItem (kSave, "Guardar como...");
        juce::Component::SafePointer<Canvas> s (this); m.setLookAndFeel (&getLookAndFeel()); m.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&preset).withMinimumWidth (288).withParentComponent (&ed), [s] (int r) { if (! s || r == 0) return; if (r == kSave) s->saveDialog(); else s->load (r - 1); });
    }
    void saveDialog()
    {
        dialog = std::make_unique<juce::AlertWindow> ("GUARDAR PRESET", T ("Nombre del preset"), juce::MessageBoxIconType::NoIcon, &ed); dialog->setLookAndFeel (&getLookAndFeel()); const auto cur = proc.currentPresetName(); dialog->addTextEditor ("n", proc.factoryPresetNames().contains (cur) ? cur + " 2" : cur); dialog->addButton ("GUARDAR", 1, juce::KeyPress (juce::KeyPress::returnKey)); dialog->addButton ("CANCELAR", 0, juce::KeyPress (juce::KeyPress::escapeKey));
        juce::Component::SafePointer<Canvas> s (this); dialog->enterModalState (true, juce::ModalCallbackFunction::create ([s] (int r) { if (! s) return; const auto n = s->dialog->getTextEditorContents ("n").trim(); s->dialog->setVisible (false); if (r == 1 && n.isNotEmpty() && ! s->proc.saveUserPreset (s->proc.factoryPresetNames().contains (n) ? n + " (mio)" : n)) juce::AlertWindow::showMessageBoxAsync (juce::MessageBoxIconType::WarningIcon, "MAKETEO", T ("No se pudo guardar el preset en la carpeta de usuario.")); }), false);
    }
    void settings()
    {
        juce::PopupMenu z; for (int s : { 65, 80, 100, 125, 150, 200 }) z.addItem (100 + s, String (s) + " %", true, std::abs (ed.getWidth() * 100 / kW - s) < 3);
        juce::PopupMenu m; m.addSubMenu (T ("Tamaño de la ventana"), z); m.addItem (1, "Abrir carpeta de presets"); m.addItem (2, T ("Volver todo a fábrica")); m.addSeparator(); m.addItem (3, String ("MAKETEO ") + JucePlugin_VersionString, false); m.setLookAndFeel (&getLookAndFeel()); juce::Component::SafePointer<Canvas> s (this);
        m.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&menu).withParentComponent (&ed), [s] (int r) { if (! s || r == 0) return; if (r > 100) s->ed.setSize (kW * (r - 100) / 100, kH * (r - 100) / 100); else if (r == 1) s->proc.openPresetFolder(); else s->proc.resetAllParameters(); });
    }
    MaketeoEditor& ed; MaketeoProcessor& proc; LevelMeter inMeter, outMeter; PresetName preset; Icon prev, next, undoB, redoB, menu; juce::TextButton cal, inBtn; std::unique_ptr<juce::Component> inTrim, outTrim;
    std::vector<std::unique_ptr<Stop>> stops; std::vector<std::unique_ptr<Send>> sends; std::unique_ptr<Stage> stage; std::unique_ptr<juce::AlertWindow> dialog; std::vector<Live*> live; int slow = 0, resultTicks = 0; String foot, result;
};

MaketeoEditor::MaketeoEditor (MaketeoProcessor& p) : AudioProcessorEditor (p), proc (p)
{
    setLookAndFeel (&*lnf); canvas = std::make_unique<Canvas> (*this, p); addAndMakeVisible (*canvas); canvas->setSize (kW, kH); setOpaque (true);
    setResizable (true, true); getConstrainer()->setFixedAspectRatio ((double) kW / kH); setResizeLimits (kW * 6 / 10, kH * 6 / 10, kW * 2, kH * 2);
    const int w = juce::jlimit (kW * 6 / 10, kW * 2, (int) p.apvts.state.getProperty ("uiWidth", kW)); setSize (w, w * kH / kW); startTimerHz (30);
}
MaketeoEditor::~MaketeoEditor() { stopTimer(); canvas.reset(); setLookAndFeel (nullptr); }
void MaketeoEditor::resized() { if (canvas == nullptr) return; canvas->setTransform (juce::AffineTransform::scale ((float) getWidth() / (float) kW, (float) getHeight() / (float) kH)); proc.apvts.state.setProperty ("uiWidth", getWidth(), nullptr); }
void MaketeoEditor::selectModule (int i, bool all) { canvas->select (i, all); }
int MaketeoEditor::numModules() { return (int) modules().size(); }
bool MaketeoEditor::hasMoreControls (int i) { return ! modules()[(size_t) i].all.empty(); }
void MaketeoEditor::refresh() { canvas->tick(); }
