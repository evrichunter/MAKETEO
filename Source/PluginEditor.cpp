#include "PluginEditor.h"

using namespace ui;

namespace
{
struct Section { const char* title; juce::StringArray power, controls; int cols; }; // controls: "id=Caption"
struct Module { const char* name; const char* text; juce::StringArray power; std::vector<Section> detail; };

const std::vector<Module>& modules()
{
    static const std::vector<Module> m = {
        { "AUTOTUNE PRO", "Afina la voz mientras cant\xc3\xa1s, sin latencia. Eleg\xc3\xad tono y escala del tema: es lo m\xc3\xa1s importante.", { "at_byp" },
          { { "AFINACI\xc3\x93N", {}, { "at_retune=Retune Speed", "at_human=Humanize", "at_flex=Flex Tune", "at_vib=Vibrato" }, 2 }, { "TIMBRE", {}, { "at_trans=Transpose", "at_fshift=Formant Shift", "at_fcorr=Formant Corr.", "at_input=Tipo de voz" }, 2 } } },
        { "VOCAL RIDER", "Mueve el volumen solo, como una mano en el fader, para que todas las palabras se escuchen parejas.", { "rd_byp" },
          { { "NIVEL", {}, { "rd_target=Target Level", "rd_sens=Sensitivity", "rd_speed=Speed", "rd_range=Range", "rd_up=Upward Gain", "rd_down=Downward Gain", "rd_man=Manual Gain" }, 7 } } },
        { "ANALOG PREAMP", "Tres etapas de color en serie: consola, micr\xc3\xb3""fono de v\xc3\xa1lvulas y realce. Cada una se apaga por separado.", { "hw_byp", "u47_byp", "rv_byp" },
          { { "HOLLYWOOD", { "hw_byp" }, { "hw_in=Input", "hw_drive=Drive", "hw_sat=Saturation", "hw_out=Output" }, 2 }, { "U47 MICROPHONE", { "u47_byp" }, { "u47_prox=Proximity", "u47_body=Body", "u47_pres=Presence", "u47_color=Color", "u47_amt=Intensity" }, 3 }, { "REVIVAL", { "rv_byp" }, { "rv_shim=Shimmer", "rv_thick=Thickness", "rv_amt=Intensity" }, 2 } } },
        { "PARAMETRIC EQ", "Arrastr\xc3\xa1 los nodos. Rueda: ancho (Q). Doble clic: prende o apaga la banda.", { "eq_byp" }, {} },
        { "DUAL DE-ESSER", "Doma las eses sin apagar el brillo. Us\xc3\xa1 LISTEN para escuchar solo lo que detecta.", { "dh_byp", "dl_byp" },
          { { "HIGH", { "dh_byp" }, { "dh_freq=Frequency", "dh_thr=Threshold", "dh_range=Range", "dh_sens=Sensitivity", "dh_att=Attack", "dh_rel=Release", "dh_listen=LISTEN" }, 4 }, { "LOW", { "dl_byp" }, { "dl_freq=Frequency", "dl_thr=Threshold", "dl_range=Range", "dl_sens=Sensitivity", "dl_att=Attack", "dl_rel=Release", "dl_listen=LISTEN" }, 4 } } },
        { "1176 REV A", "Compresor FET: agarra los picos y pone la voz adelante. M\xc3\xa1s INPUT es m\xc3\xa1s compresi\xc3\xb3n.", { "fet_byp" }, { { "FET LIMITER", {}, { "fet_in=Input", "fet_out=Output", "fet_att=Attack", "fet_rel=Release", "fet_color=Analog Color", "fet_ratio=Ratio" }, 6 } } },
        { "LA-2A", "Compresor \xc3\xb3ptico: suaviza y da densidad despu\xc3\xa9s del 1176.", { "la_byp" }, { { "OPTICAL LEVELER", {}, { "la_pr=Peak Reduction", "la_gain=Gain", "la_color=Analog Color", "la_mode=Modo" }, 4 } } },
        { "SSL 4000 J", "Ecualizador de consola: presencia, definici\xc3\xb3n y control de graves.", { "ssl_byp" },
          { { "LOW", {}, { "ssl_lf_freq=LF Freq", "ssl_lf_gain=LF Gain", "ssl_lf_bell=Bell" }, 2 }, { "LOW MID", {}, { "ssl_lmf_freq=LMF Freq", "ssl_lmf_gain=LMF Gain", "ssl_lmf_q=LMF Q" }, 2 }, { "HIGH MID", {}, { "ssl_hmf_freq=HMF Freq", "ssl_hmf_gain=HMF Gain", "ssl_hmf_q=HMF Q" }, 2 }, { "HIGH", {}, { "ssl_hf_freq=HF Freq", "ssl_hf_gain=HF Gain", "ssl_hf_bell=Bell" }, 2 }, { "FILTERS", {}, { "ssl_hpf_freq=High Pass", "ssl_lpf_freq=Low Pass", "ssl_hpf_on=HPF", "ssl_lpf_on=LPF" }, 2 } } },
        { "MAAG EQ4", "Bandas anchas y musicales. AIR BAND abre la voz arriba sin ponerla \xc3\xa1spera.", { "mg_byp" }, { { "EQ4", {}, { "mg_sub=Sub", "mg_40=40 Hz", "mg_160=160 Hz", "mg_650=650 Hz", "mg_2k5=2.5 kHz", "mg_5k=5 kHz", "mg_air=Air Band", "mg_airf=Air Freq", "mg_out=Output" }, 9 } } },
        { "REVERB", "Espacio y profundidad. Sub\xc3\xad PRE-DELAY para que la voz quede adelante.", { "rvb_on" }, { { "ESPACIO", {}, { "rvb_mix=Mix", "rvb_decay=Decay", "rvb_pre=Pre-Delay", "rvb_size=Size", "rvb_algo=Algoritmo", "rvb_cmode=Modo de color" }, 3 }, { "TONO", {}, { "rvb_damp=Damping", "rvb_hc=High Cut", "rvb_lc=Low Cut", "rvb_color=Color" }, 2 }, { "EST\xc3\x89REO", {}, { "rvb_mod=Modulation", "rvb_width=Width", "rvb_out=Output" }, 2 } } },
        { "DELAY", "Ecos a tempo con el proyecto. Con SYNC apagado manda la perilla TIME.", { "dly_on" }, { { "TIEMPO", {}, { "dly_mix=Mix", "dly_time=Time", "dly_fb=Feedback", "dly_div=Nota", "dly_sync=SYNC", "dly_pp=PING PONG" }, 3 }, { "CAR\xc3\x81""CTER", {}, { "dly_hp=High Pass", "dly_lp=Low Pass", "dly_lofi=Lo-Fi", "dly_mod=Modulation", "dly_analog=ANALOG" }, 3 }, { "SALIDA", {}, { "dly_width=Width", "dly_out=Output" }, 1 } } },
        { "NEW YORK", "Suma una copia muy comprimida: cuerpo y densidad sin aplastar la voz principal.", { "ny_on" }, { { "COMPRESI\xc3\x93N PARALELA", {}, { "ny_mix=Mix", "ny_thr=Threshold", "ny_ratio=Ratio", "ny_att=Attack", "ny_rel=Release", "ny_knee=Knee", "ny_makeup=Makeup", "ny_sat=Saturation", "ny_out=Output" }, 9 } } },
        { "BRIGHTNESS", "Exciter, aire y una copia en vivo de tu EQ principal. Agrega brillo sin sumar volumen.", { "br_on" }, { { "BRILLO", {}, { "br_mix=Mix", "br_drive=Exciter Drive", "br_harm=Harmonics", "br_midair=Mid Air", "br_hiair=High Air", "br_eqamt=EQ Amount", "br_out=Output" }, 7 } } },
        { "DOUBLER", "Dos tomas falsas a los costados. Tu voz queda en el centro.", { "dbl_on" }, { { "DOBLES", {}, { "dbl_mix=Mix", "dbl_width=Width", "dbl_spread=Spread", "dbl_mod=Modulation", "dbl_out=Output" }, 5 }, { "IZQ / DER", {}, { "dbl_detl=Detune L", "dbl_dlyl=Delay L", "dbl_detr=Detune R", "dbl_dlyr=Delay R" }, 2 } } },
        { "TUBE", "Saturaci\xc3\xb3n de v\xc3\xa1lvulas en paralelo: arm\xc3\xb3nicos y calidez al mismo volumen.", { "tb_on" }, { { "V\xc3\x81LVULAS", {}, { "tb_mix=Mix", "tb_drive=Drive", "tb_char=Character", "tb_harm=Harmonics", "tb_warm=Warmth", "tb_tone=Tone", "tb_out=Output" }, 7 } } } };
    return m;
}
Colour colourOf (int module) { return module < 9 ? violet : blue; }

// one parameter as a knob, a drop-down or a light, depending on its type
std::unique_ptr<juce::Component> makeControl (MaketeoProcessor& p, const String& def, Colour c)
{
    const auto id = def.upToFirstOccurrenceOf ("=", false, false), cap = T (def.fromFirstOccurrenceOf ("=", false, false).toRawUTF8());
    switch (spec (id).kind)
    {
        case mk::K_FLOAT: return std::make_unique<Knob> (p, id, cap, c);
        case mk::K_CHOICE: return std::make_unique<Choice> (p, id, cap);
        default: { auto b = std::make_unique<Power> (p, juce::StringArray { id }, c, cap); b->setTooltip (T (describe (spec (id)))); return b; }
    }
}
void collectLive (juce::Component& c, std::vector<Live*>& out) { if (auto* l = dynamic_cast<Live*> (&c)) out.push_back (l); for (auto* k : c.getChildren()) collectLive (*k, out); }

// ================================================================== rack card
class Card : public juce::Component
{
public:
    Card (MaketeoProcessor& p, int idx, std::function<void (int)> pick) : proc (p), index (idx), col (colourOf (idx)), power (p, modules()[(size_t) idx].power, colourOf (idx)), select (std::move (pick))
    {
        addAndMakeVisible (power); power.onChange = [this] { repaint(); }; auto K = [&] (const char* d, Rectangle<int> b) { add (makeControl (proc, d, col), b); }; auto A = [&] (std::unique_ptr<juce::Component> c, Rectangle<int> b) { add (std::move (c), b); };
        auto M = [&] (int id) { return [&p, id] { return p.meter (id); }; };
        auto four = [&] (const char* a, const char* b, const char* c, const char* d, int y, int h) { K (a, { 8, y, 64, h }); K (b, { 76, y, 64, h }); K (c, { 8, y + h + 3, 64, h }); K (d, { 76, y + h + 3, 64, h }); };
        switch (idx)
        {
            case 0: A (std::make_unique<Tuner> (p, true), { 9, 32, 130, 64 }); K ("at_key", { 9, 102, 50, 25 }); K ("at_scale", { 62, 102, 77, 25 }); A (std::make_unique<Segments> (p, "at_mode", violet, juce::StringArray { "NATURAL", "HARD" }), { 9, 132, 130, 22 }); K ("at_retune=Retune", { 8, 158, 64, 70 }); K ("at_human=Humanize", { 76, 158, 64, 70 }); break;
            case 1: A (std::make_unique<Bar> (M (mk::MT_RIDER), 12.0f, true, violet, "GAIN"), { 11, 34, 126, 28 }); four ("rd_target=Target", "rd_range=Range", "rd_speed=Speed", "rd_man=Manual", 68, 78); break;
            case 2: { const char* pw[] = { "hw_byp", "u47_byp", "rv_byp" }; const char* nm[] = { "HOLLYWOOD", "U47", "REVIVAL" }; const char* kn[] = { "hw_drive=Drive", "u47_amt=Intensity", "rv_amt=Intensity" }; for (int i = 0; i < 3; ++i) { A (std::make_unique<Power> (p, juce::StringArray { pw[i] }, violet, nm[i]), { 5, 48 + i * 66, 84, 24 }); K (kn[i], { 86, 31 + i * 66, 58, 64 }); } break; }
            case 3: A (std::make_unique<EqGraph> (p, true), { 9, 34, 130, 112 }); K ("eq3_gain=B3 Cuerpo", { 8, 152, 64, 76 }); K ("eq5_gain=B5 Presencia", { 76, 152, 64, 76 }); break;
            case 4: for (int i = 0; i < 2; ++i) { const int y = 33 + i * 98; A (std::make_unique<Power> (p, juce::StringArray { i ? "dl_byp" : "dh_byp" }, violet, i ? "LOW" : "HIGH"), { 5, y, 66, 22 }); A (std::make_unique<Bar> (M (i ? mk::MT_DL : mk::MT_DH), 10.0f, false, gold), { 72, y + 7, 66, 8 }); K (i ? "dl_thr=Threshold" : "dh_thr=Threshold", { 8, y + 22, 64, 74 }); K (i ? "dl_range=Range" : "dh_range=Range", { 76, y + 22, 64, 74 }); } break;
            case 5: A (std::make_unique<NeedleVU> (p, mk::MT_FET), { 9, 32, 130, 76 }); A (std::make_unique<Segments> (p, "fet_ratio", violet, juce::StringArray { "4", "8", "12", "20" }), { 9, 114, 130, 22 }); K ("fet_in=Input", { 8, 142, 64, 84 }); K ("fet_out=Output", { 76, 142, 64, 84 }); break;
            case 6: A (std::make_unique<NeedleVU> (p, mk::MT_LA), { 9, 32, 130, 76 }); A (std::make_unique<Segments> (p, "la_mode", violet, juce::StringArray { "COMP", "LIMIT" }), { 9, 114, 130, 22 }); K ("la_pr=Peak Red.", { 8, 142, 64, 84 }); K ("la_gain=Gain", { 76, 142, 64, 84 }); break;
            case 7: four ("ssl_hf_gain=High", "ssl_hmf_gain=High Mid", "ssl_lmf_gain=Low Mid", "ssl_lf_gain=Low", 36, 92); break;
            case 8: four ("mg_air=Air Band", "mg_2k5=2.5 kHz", "mg_160=160 Hz", "mg_sub=Sub", 36, 92); break;
            default: parallel (idx - 9);
        }
        setMouseCursor (juce::MouseCursor::PointingHandCursor);
    }
    void setSelected (bool s) { if (s != sel) { sel = s; repaint(); } }
    void mouseDown (const juce::MouseEvent&) override { select (index); }
    void resized() override { power.setBounds (5, 5, 24, 22); }
    void paint (Graphics& g) override
    {
        const auto r = getLocalBounds().toFloat().reduced (1); const bool on = power.isOn(); plate (g, r, on, sel ? gold : on ? col.withAlpha (0.35f) : line);
        if (sel) { g.setColour (gold.withAlpha (0.12f)); g.drawRoundedRectangle (r.reduced (2.2f), 6, 2.4f); }
        g.setFont (head (index < 9 ? 14.0f : 17.0f)); g.setColour (on ? juce::Colours::white : dim); g.drawFittedText (T (modules()[(size_t) index].name), Rectangle<int> (30, 5, getWidth() - 52, 22), juce::Justification::centredLeft, 1, 0.75f);
        g.setFont (body (13)); g.setColour (gold.withAlpha (0.8f)); g.drawText (String (index < 9 ? index + 1 : index - 8).paddedLeft ('0', 2), getWidth() - 28, 5, 20, 22, juce::Justification::centredRight);
        g.setColour (black); g.fillRect (8, 28, getWidth() - 16, 1); g.setColour (juce::Colours::white.withAlpha (0.06f)); g.fillRect (8, 29, getWidth() - 16, 1);
    }
private:
    void add (std::unique_ptr<juce::Component> c, Rectangle<int> b) { addAndMakeVisible (*c); c->setBounds (b); parts.push_back (std::move (c)); }
    void parallel (int i)
    {
        static const char* k[6][3] = { { "rvb_mix=MIX", "rvb_decay=Decay", "rvb_pre=Pre-Delay" }, { "dly_mix=MIX", "dly_fb=Feedback", "dly_div" }, { "ny_mix=MIX", "ny_thr=Threshold", "ny_makeup=Makeup" }, { "br_mix=MIX", "br_drive=Exciter", "br_hiair=High Air" }, { "dbl_mix=MIX", "dbl_width=Width", "dbl_mod=Modulation" }, { "tb_mix=MIX", "tb_drive=Drive", "tb_warm=Warmth" } };
        add (makeControl (proc, k[i][0], col), { 8, 34, 104, 118 }); add (makeControl (proc, k[i][1], col), { 120, 32, 92, i == 0 || i == 1 ? 74 : 66 });
        if (i == 0) add (makeControl (proc, "rvb_algo", col), { 122, 120, 90, 27 }); else if (i == 1) add (makeControl (proc, k[i][2], col), { 122, 120, 90, 27 }); else add (makeControl (proc, k[i][2], col), { 120, 98, 92, 62 });
        auto& p = proc; add (std::make_unique<Bar> ([&p, i] { return juce::jmax (0.0f, juce::Decibels::gainToDecibels (p.meter (mk::MT_PAR0 + i), -48.0f) + 48.0f); }, 48.0f, false, blue), { 12, 157, 200, 8 });
    }
    MaketeoProcessor& proc; int index; Colour col; Power power; std::function<void (int)> select; bool sel = false; std::vector<std::unique_ptr<juce::Component>> parts;
};

// ================================================================== detail panel: every parameter of the selected module
class Detail : public juce::Component
{
public:
    Detail (MaketeoProcessor& p, int idx) : proc (p), index (idx), col (colourOf (idx)), power (p, modules()[(size_t) idx].power, colourOf (idx), T ("ENCENDIDO"))
    {
        addAndMakeVisible (power); const auto& m = modules()[(size_t) idx]; setSize (1408, 296); int x = 262; const int right = 1394, mt[15] = { -1, mk::MT_RIDER, -1, -1, -1, mk::MT_FET, mk::MT_LA, -1, -1, -1, -1, mk::MT_NY, -1, -1, -1 };
        if (mt[idx] >= 0) { const int id = mt[idx]; add (std::make_unique<Bar> ([&p, id] { return p.meter (id); }, id == mk::MT_RIDER ? 12.0f : 20.0f, id == mk::MT_RIDER, gold, id == mk::MT_RIDER ? "GANANCIA" : T ("REDUCCI\xc3\x93N")), { 32, 248, 206, 30 }); }
        if (idx == 0) { add (std::make_unique<Tuner> (p, false), { x, 16, 300, 156 }); add (std::make_unique<Keys> (p), { x, 184, 300, 98 }); add (makeControl (p, "at_key=TONO", col), { x + 316, 18, 116, 46 }); add (makeControl (p, "at_scale=ESCALA", col), { x + 316, 76, 116, 46 }); add (std::make_unique<Segments> (p, "at_mode", col, juce::StringArray { "NATURAL", "HARD" }), { x + 316, 144, 116, 28 }); add (std::make_unique<Readout> (p), { x + 316, 184, 116, 98 }); x += 446; }
        if (idx == 3) { eq(); return; }
        int cols = 0; for (auto& s : m.detail) cols += s.cols; const int gap = 12, n = (int) m.detail.size(); const float cw = juce::jmin (cols < 5 ? 178.0f : 160.0f, (float) (right - x - gap * (n - 1) - 12 * n) / (float) cols); float fx = (float) x;
        for (auto& s : m.detail)
        {
            const int w = (int) (cw * (float) s.cols) + 12, cnt = s.controls.size(), rows = (cnt + s.cols - 1) / s.cols; frames.push_back ({ { (int) fx, 16, w, 266 }, T (s.title) });
            if (! s.power.isEmpty()) { auto q = std::make_unique<Power> (p, s.power, col); add (std::move (q), { (int) fx + w - 30, 19, 24, 22 }); }
            const int top = 48, rh = rows == 1 ? 150 : 114, y0 = rows == 1 ? top + 34 : top;
            for (int i = 0; i < cnt; ++i)
            {
                auto c = makeControl (p, s.controls[i], col); Rectangle<int> cell ((int) (fx + 6 + cw * (float) (i % s.cols)), y0 + (i / s.cols) * rh, (int) cw, rh - 4); const int side = juce::jmin (112, cell.getWidth() - 4);
                if (dynamic_cast<Knob*> (c.get())) cell = cell.withSizeKeepingCentre (side, juce::jmin (rh - 6, side + 34)); else if (dynamic_cast<Choice*> (c.get())) cell = cell.withSizeKeepingCentre (juce::jmin (118, cell.getWidth() - 6), 46); else cell = cell.withSizeKeepingCentre (juce::jmin (118, cell.getWidth() - 6), 28); add (std::move (c), cell);
            }
            fx += (float) (w + gap);
        }
    }
    void resized() override { power.setBounds (28, 206, 150, 26); }
    void paint (Graphics& g) override
    {
        const auto r = getLocalBounds().toFloat().reduced (1); plate (g, r, true, gold.withAlpha (0.55f), 9); for (float sy : { 14.0f, r.getBottom() - 13 }) { screw (g, 14, sy); screw (g, r.getRight() - 13, sy); }
        const auto& m = modules()[(size_t) index]; g.setFont (body (15)); g.setColour (gold); g.drawText (index < 9 ? "MAIN VOCAL ENGINE" : "PARALLEL ENGINE", 32, 16, 200, 18, juce::Justification::left);
        g.setFont (head (27)); g.setColour (juce::Colours::white); g.drawFittedText (T (m.name), 32, 38, 214, 32, juce::Justification::left, 1, 0.7f); g.setFont (body (18)); g.setColour (silver.withAlpha (0.85f)); g.drawFittedText (T (m.text), { 32, 78, 214, 124 }, juce::Justification::topLeft, 6, 1.0f);
        for (auto& f : frames) { auto b = f.r.toFloat(); g.setColour (black.withAlpha (0.45f)); g.fillRoundedRectangle (b, 6); g.setColour (line); g.drawRoundedRectangle (b.reduced (0.5f), 6, 1); g.setFont (bold (15)); g.setColour (gold); g.drawText (f.t, f.r.withHeight (28).reduced (10, 0), juce::Justification::centredLeft); }
    }
private:
    struct Readout : juce::Component, Live // correction and live monitoring delay
    {
        explicit Readout (MaketeoProcessor& p) : proc (p) {}
        void tick() override { const bool v = proc.meter (mk::MT_AT_VOICED) > 0.5f; const String a = v ? (proc.meter (mk::MT_AT_SHIFT) >= 0 ? "+" : "") + String (juce::roundToInt (proc.meter (mk::MT_AT_SHIFT) * 100)) + " ct" : String ("---"), b = String (proc.meter (mk::MT_AT_DELAY), 1) + " ms"; if (++n % 4 == 0 && (a != s || b != d)) { s = a; d = b; repaint(); } }
        void paint (Graphics& g) override { auto r = getLocalBounds(); g.setFont (bold (14)); for (int i = 0; i < 2; ++i) { auto h = r.removeFromTop (getHeight() / 2); g.setFont (bold (14)); g.setColour (dim); g.drawText (i ? "RETARDO REAL" : T ("CORRECCI\xc3\x93N"), h.removeFromTop (17), juce::Justification::centred); g.setFont (head (20)); g.setColour (i ? blue : silver); g.drawText (i ? d : s, h.removeFromTop (24), juce::Justification::centred); } }
        MaketeoProcessor& proc; String s = "---", d = "0.1 ms"; int n = 0;
    };
    void eq()
    {
        auto gr = std::make_unique<EqGraph> (proc, false); graph = gr.get(); add (std::move (gr), { 262, 16, 792, 266 }); graph->onSelect = [this] (int b) { band (b); };
        for (int i = 0; i < 8; ++i) { auto b = std::make_unique<juce::TextButton> (String (i + 1)); b->onClick = [this, i] { band (i); }; bandBtn[i] = b.get(); add (std::move (b), { 1070 + i * 40, 18, 37, 28 }); } band (4);
    }
    void band (int b)
    {
        graph->selected = b; for (int i = 0; i < 8; ++i) bandBtn[i]->setToggleState (i == b, juce::dontSendNotification); for (auto& c : bandUi) removeChildComponent (c.get()); bandUi.clear();
        auto put = [&] (std::unique_ptr<juce::Component> c, Rectangle<int> r) { addAndMakeVisible (*c); c->setBounds (r); bandUi.push_back (std::move (c)); };
        put (makeControl (proc, EqGraph::id (b, 0) + "=BANDA " + String (b + 1), col), { 1070, 62, 110, 28 }); put (makeControl (proc, EqGraph::id (b, 1), col), { 1196, 62, 191, 28 });
        put (makeControl (proc, EqGraph::id (b, 2) + "=Freq", col), { 1070, 120, 100, 134 }); put (makeControl (proc, EqGraph::id (b, 3) + "=Gain", col), { 1178, 120, 100, 134 }); put (makeControl (proc, EqGraph::id (b, 4) + "=Q", col), { 1286, 120, 100, 134 }); graph->repaint();
    }
    void add (std::unique_ptr<juce::Component> c, Rectangle<int> b) { addAndMakeVisible (*c); c->setBounds (b); parts.push_back (std::move (c)); }
    struct Frame { Rectangle<int> r; String t; };
    MaketeoProcessor& proc; int index; Colour col; Power power; std::vector<Frame> frames; std::vector<std::unique_ptr<juce::Component>> parts, bandUi; EqGraph* graph = nullptr; juce::TextButton* bandBtn[8] {};
};

// ================================================================== preset name display
class PresetName : public juce::Component, public Live, public juce::SettableTooltipClient
{
public:
    explicit PresetName (MaketeoProcessor& p) : proc (p) { setMouseCursor (juce::MouseCursor::PointingHandCursor); setTooltip (T ("Elegir preset. Tu tono, escala y nivel de micr\xc3\xb3""fono no cambian")); }
    std::function<void()> onClick; void mouseDown (const juce::MouseEvent&) override { if (onClick) onClick(); }
    void tick() override { auto n = proc.currentPresetName(); if (n != shown) { shown = n; repaint(); } }
    void paint (Graphics& g) override { auto r = getLocalBounds().toFloat(); well (g, r); g.setColour (isMouseOver() ? gold : line); g.drawRoundedRectangle (r.reduced (0.6f), 5, 1); g.setColour (gold); g.setFont (bold (12.5f)); g.drawText ("PRESET", r.withHeight (17).translated (0, 3), juce::Justification::centred); g.setColour (juce::Colours::white); g.setFont (head (19)); g.drawFittedText (shown, r.withTrimmedTop (16).reduced (10, 0).toNearestInt(), juce::Justification::centred, 1, 0.7f); }
    void mouseEnter (const juce::MouseEvent&) override { repaint(); }
    void mouseExit (const juce::MouseEvent&) override { repaint(); }
private:
    MaketeoProcessor& proc; String shown;
};
} // namespace

// ================================================================== canvas
struct MaketeoEditor::Canvas : juce::Component
{
    Canvas (MaketeoEditor& e, MaketeoProcessor& p) : ed (e), proc (p), inMeter (p.inPeak, "INPUT"), outMeter (p.outPeak, "OUTPUT"), preset (p)
    {
        auto A = [&] (juce::Component& c, int x, int y, int w, int h) { addAndMakeVisible (c); c.setBounds (x, y, w, h); }; auto K = [&] (const char* d, int x, int y, int w, int h, Colour c) { auto k = makeControl (proc, d, c); A (*k, x, y, w, h); own.push_back (std::move (k)); };
        K ("in_trim=Input", 300, 7, 62, 84, gold); A (inMeter, 368, 12, 176, 60); A (cal, 552, 12, 104, 34); K ("in_mode", 552, 52, 104, 27, gold); K ("gate_on=GATE", 662, 14, 66, 24, gold); K ("gate_thr=Umbral", 666, 36, 56, 56, gold);
        A (prev, 742, 20, 28, 50); A (preset, 774, 20, 236, 50); A (next, 1014, 20, 28, 50); A (save, 1050, 14, 74, 28); A (menu, 1050, 48, 74, 28); A (undoB, 1130, 14, 40, 28); A (redoB, 1130, 48, 40, 28);
        A (outMeter, 1182, 12, 164, 60); K ("out_trim=Output", 1356, 7, 62, 84, gold); K ("out_safe=SAFE", 1182, 72, 70, 22, gold);
        cal.setButtonText ("CALIBRAR MIC"); cal.setTooltip (T ("Toc\xc3\xa1 y cant\xc3\xa1 5 segundos a volumen normal: ajusta la entrada para que toda la cadena trabaje en su punto")); cal.onClick = [this] { if (proc.calibrationProgress() >= 0) proc.cancelCalibration(); else { result = {}; proc.startCalibration(); } };
        prev.setButtonText ("<"); next.setButtonText (">"); save.setButtonText ("GUARDAR"); menu.setButtonText ("AJUSTES"); undoB.setButtonText ("UNDO"); redoB.setButtonText ("REDO"); prev.onClick = [this] { step (-1); }; next.onClick = [this] { step (1); };
        undoB.onClick = [this] { proc.undo.undo(); }; redoB.onClick = [this] { proc.undo.redo(); }; preset.onClick = [this] { presetMenu(); }; save.onClick = [this] { saveDialog(); }; menu.onClick = [this] { settings(); };
        auto pick = [this] (int i) { select (i); }; const int cw = 149, g = 8;
        for (int i = 0; i < 9; ++i) { cards.push_back (std::make_unique<Card> (proc, i, pick)); A (*cards.back(), 16 + i * (cw + g), 124, cw, 234); }
        for (int i = 0; i < 6; ++i) { cards.push_back (std::make_unique<Card> (proc, 9 + i, pick)); A (*cards.back(), 16 + i * 236, 698, 228, 172); }
        select (juce::jlimit (0, 14, (int) proc.apvts.state.getProperty ("uiModule", 0)));
    }
    void select (int i)
    {
        current = i; proc.apvts.state.setProperty ("uiModule", i, nullptr); for (int k = 0; k < (int) cards.size(); ++k) cards[(size_t) k]->setSelected (k == i);
        detail = std::make_unique<Detail> (proc, i); addAndMakeVisible (*detail); detail->setTopLeftPosition (16, 372); live.clear(); collectLive (*this, live); repaint (0, 356, kW, 18);
    }
    void tick()
    {
        for (auto* l : live) l->tick(); undoB.setEnabled (proc.undo.canUndo()); redoB.setEnabled (proc.undo.canRedo());
        const float pr = proc.calibrationProgress(); float db; if (proc.finishCalibrationIfReady (db)) { result = "LISTO " + String (db > 0 ? "+" : "") + String (db, 1) + " dB"; resultTicks = 120; }
        String t = pr >= 0 ? T ("CANT\xc3\x81... ") + String (juce::roundToInt (pr * 100)) + "%" : resultTicks > 0 ? result : String ("CALIBRAR MIC"); if (resultTicks > 0) --resultTicks; cal.setButtonText (t); cal.setToggleState (pr >= 0 || resultTicks > 0, juce::dontSendNotification);
        if (++slow % 12 == 0) { const bool v = proc.meter (mk::MT_AT_VOICED) > 0.5f && value (proc, "at_byp") < 0.5f; String f = T ("LATENCIA REPORTADA  0 samples     |     CPU  ") + String (proc.cpuLoad.load() * 100.0f, 1) + " %     |     " + String (proc.getSampleRate() / 1000.0, 1) + " kHz     |     MONITOREO  " + String (v ? proc.meter (mk::MT_AT_DELAY) : value (proc, "at_byp") < 0.5f ? 0.1f : 0.0f, 1) + " ms + tu placa"; if (f != foot) { foot = f; repaint (0, 872, kW, 28); } }
    }
    void paint (Graphics& g) override
    {
        g.fillAll (black); auto top = Rectangle<float> (0, 0, kW, 98); g.setGradientFill (juce::ColourGradient::vertical (Colour (0xff24272d), 0, Colour (0xff0f1114), 98)); g.fillRect (top); juce::Random rnd (4);
        for (int y = 0; y < 98; y += 2) { g.setColour (juce::Colours::white.withAlpha (0.004f + 0.014f * rnd.nextFloat())); g.fillRect (0, y, kW, 1); }
        g.setColour (juce::Colours::white.withAlpha (0.14f)); g.fillRect (0, 0, kW, 1); g.setGradientFill (juce::ColourGradient (violet.withAlpha (0.0f), 0, 0, violet.withAlpha (0.0f), kW, 0, false)); { juce::ColourGradient n (violet.withAlpha (0.0f), 0, 98, blue.withAlpha (0.0f), kW, 98, false); n.addColour (0.18, violet); n.addColour (0.8, blue.withAlpha (0.8f)); g.setGradientFill (n); g.fillRect (0, 97, kW, 2); }
        screw (g, 14, 14); screw (g, 14, 82); screw (g, kW - 12, 14); screw (g, kW - 12, 82);
        { juce::GlyphArrangement ga; ga.addLineOfText (logo (52), "MAKETEO", 34, 58); juce::Path p; ga.createPath (p); g.setColour (violet.withAlpha (0.30f)); g.strokePath (p, juce::PathStrokeType (5)); g.setColour (black); g.strokePath (p, juce::PathStrokeType (2.5f), juce::AffineTransform::translation (1.5f, 2.0f)); juce::ColourGradient c = juce::ColourGradient::vertical (Colour (0xffffffff), 22, Colour (0xff8d939c), 60); c.addColour (0.48, Colour (0xffc7cbd1)); c.addColour (0.52, Colour (0xff6d737c)); c.addColour (0.75, Colour (0xffdfe2e6)); g.setGradientFill (c); g.fillPath (p); }
        g.setFont (head (14).withExtraKerningFactor (0.22f)); g.setColour (gold); g.drawText ("BY @EVRICHUNTER", 37, 66, 250, 18, juce::Justification::left);
        auto strip = [&] (int y, const char* t, Colour c) { g.setColour (c); g.fillRect (16, y + 5, 3, 12); g.setFont (head (14).withExtraKerningFactor (0.14f)); g.setColour (silver); g.drawText (t, 26, y, 400, 22, juce::Justification::centredLeft); g.setColour (line); g.fillRect (270, y + 11, kW - 286, 1); }; strip (101, "MAIN VOCAL ENGINE", violet); strip (674, "PARALLEL ENGINE", blue);
        g.setColour (violet.withAlpha (0.55f)); for (int i = 0; i < 8; ++i) { const float x = 16.0f + 149.0f * (float) (i + 1) + 8.0f * (float) i + 1.5f; juce::Path a; a.addTriangle (x, 236, x, 246, x + 5, 241); g.fillPath (a); }
        if (current < 9) { const float x = 16.0f + 157.0f * (float) current + 74.5f; juce::Path a; a.addTriangle (x - 9, 372, x + 9, 372, x, 361); g.setColour (gold); g.fillPath (a); } else { const float x = 16.0f + 236.0f * (float) (current - 9) + 114; juce::Path a; a.addTriangle (x - 9, 669, x + 9, 669, x, 680); g.setColour (gold); g.fillPath (a); }
        g.setFont (body (14.5f)); g.setColour (dim); g.drawText (foot, 20, 875, 900, 20, juce::Justification::centredLeft); g.drawText (String ("MAKETEO ") + JucePlugin_VersionString + "  By @EVRICHUNTER", kW - 420, 875, 400, 20, juce::Justification::centredRight);
    }
    void step (int d) { const auto names = proc.factoryPresetNames(); const auto files = proc.userPresetFiles(); const int n = names.size() + files.size(); int c = names.indexOf (proc.currentPresetName()); if (c < 0) for (int i = 0; i < files.size(); ++i) if (files[i].getFileNameWithoutExtension() == proc.currentPresetName()) c = names.size() + i; load ((juce::jmax (c, 0) + d + n) % n); }
    void load (int i) { const int n = proc.factoryPresetNames().size(); if (i < n) proc.loadFactoryPreset (i); else { const auto f = proc.userPresetFiles(); if (i - n < f.size()) proc.loadUserPreset (f[i - n]); } }
    void presetMenu()
    {
        juce::PopupMenu m; const auto cur = proc.currentPresetName(); m.addSectionHeader ("MAKETEO"); int id = 1; for (auto& n : proc.factoryPresetNames()) { m.addItem (id++, n, true, n == cur); } const auto f = proc.userPresetFiles(); if (! f.isEmpty()) { m.addSeparator(); m.addSectionHeader ("MIS PRESETS"); for (auto& x : f) m.addItem (id++, x.getFileNameWithoutExtension(), true, x.getFileNameWithoutExtension() == cur); }
        juce::Component::SafePointer<Canvas> s (this); m.setLookAndFeel (&getLookAndFeel()); m.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&preset).withMinimumWidth (240).withParentComponent (&ed), [s] (int r) { if (s && r > 0) s->load (r - 1); });
    }
    void saveDialog()
    {
        dialog = std::make_unique<juce::AlertWindow> ("GUARDAR PRESET", T ("Nombre del preset"), juce::MessageBoxIconType::NoIcon, &ed); dialog->setLookAndFeel (&getLookAndFeel()); const auto cur = proc.currentPresetName(); dialog->addTextEditor ("n", proc.factoryPresetNames().contains (cur) ? cur + " 2" : cur); dialog->addButton ("GUARDAR", 1, juce::KeyPress (juce::KeyPress::returnKey)); dialog->addButton ("CANCELAR", 0, juce::KeyPress (juce::KeyPress::escapeKey));
        juce::Component::SafePointer<Canvas> s (this); dialog->enterModalState (true, juce::ModalCallbackFunction::create ([s] (int r) { if (! s) return; const auto n = s->dialog->getTextEditorContents ("n").trim(); s->dialog->setVisible (false); if (r == 1 && n.isNotEmpty() && ! s->proc.saveUserPreset (s->proc.factoryPresetNames().contains (n) ? n + " (mio)" : n)) juce::AlertWindow::showMessageBoxAsync (juce::MessageBoxIconType::WarningIcon, "MAKETEO", T ("No se pudo guardar el preset en la carpeta de usuario.")); }), false);
    }
    void settings()
    {
        juce::PopupMenu z; for (int s : { 65, 75, 90, 100, 125, 150 }) z.addItem (100 + s, String (s) + " %", true, std::abs (ed.getWidth() * 100 / kW - s) < 3);
        juce::PopupMenu m; m.addSubMenu (T ("Tama\xc3\xb1o de la ventana"), z); m.addItem (1, "Abrir carpeta de presets"); m.addItem (2, T ("Volver todo a f\xc3\xa1""brica")); m.setLookAndFeel (&getLookAndFeel()); juce::Component::SafePointer<Canvas> s (this);
        m.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&menu).withParentComponent (&ed), [s] (int r) { if (! s || r == 0) return; if (r > 100) s->ed.setSize (kW * (r - 100) / 100, kH * (r - 100) / 100); else if (r == 1) s->proc.openPresetFolder(); else s->proc.resetAllParameters(); });
    }
    MaketeoEditor& ed; MaketeoProcessor& proc; LevelMeter inMeter, outMeter; PresetName preset; juce::TextButton cal, prev, next, save, menu, undoB, redoB; std::vector<std::unique_ptr<juce::Component>> own; std::vector<std::unique_ptr<Card>> cards; std::unique_ptr<Detail> detail; std::unique_ptr<juce::AlertWindow> dialog; std::vector<Live*> live; int current = 0, slow = 0, resultTicks = 0; String foot, result;
};

MaketeoEditor::MaketeoEditor (MaketeoProcessor& p) : AudioProcessorEditor (p), proc (p)
{
    setLookAndFeel (&*lnf); canvas = std::make_unique<Canvas> (*this, p); addAndMakeVisible (*canvas); canvas->setSize (kW, kH); setOpaque (true);
    setResizable (true, true); getConstrainer()->setFixedAspectRatio ((double) kW / kH); setResizeLimits (kW * 6 / 10, kH * 6 / 10, kW * 2, kH * 2);
    const int w = juce::jlimit (kW * 6 / 10, kW * 2, (int) p.apvts.state.getProperty ("uiWidth", 1296)); setSize (w, w * kH / kW); startTimerHz (30);
}
MaketeoEditor::~MaketeoEditor() { stopTimer(); canvas.reset(); setLookAndFeel (nullptr); }
void MaketeoEditor::resized() { if (canvas == nullptr) return; canvas->setTransform (juce::AffineTransform::scale ((float) getWidth() / (float) kW, (float) getHeight() / (float) kH)); proc.apvts.state.setProperty ("uiWidth", getWidth(), nullptr); }
void MaketeoEditor::selectModule (int i) { canvas->select (i); }
void MaketeoEditor::refresh() { canvas->tick(); }
