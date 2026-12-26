// MAKETEO plugin-level test: the real AudioProcessor and editor, without a DAW.
//   mk_plugin_test [folder]   -> checks, and PNG snapshots of the interface when a folder is given
#include "PluginEditor.h"
#include <iostream>

static int fails = 0;
static void check (bool ok, const juce::String& t) { std::cout << (ok ? "  PASS  " : "  FAIL  ") << t << std::endl; if (! ok) ++fails; }
static void feed (MaketeoProcessor& p, double sec, float amp, int block, double fs = 48000, juce::AudioBuffer<float>* last = nullptr)
{
    static double ph = 0; juce::MidiBuffer m; juce::AudioBuffer<float> b (2, block); juce::Random r (3);
    for (double t = 0; t < sec; t += block / fs)
    { for (int i = 0; i < block; ++i) { const double f = 220.0 * (1 + 0.012 * std::sin (6.28 * 5.2 * (t + i / fs))); ph = std::fmod (ph + f / fs, 1.0); double y = 0; for (int h = 1; h < 24; ++h) y += std::sin (6.283185 * h * ph) / h * (1 + 1.6 * std::exp (-std::pow ((f * h - 700) / 250, 2)) + 1.3 * std::exp (-std::pow ((f * h - 2600) / 500, 2))); const float v = amp * (float) (0.5 * y * (0.6 + 0.4 * std::sin (6.28 * 1.3 * (t + i / fs))) + 0.01 * (r.nextDouble() - 0.5)); b.setSample (0, i, v); b.setSample (1, i, v); } p.processBlock (b, m); }
    if (last) last->makeCopyOf (b);
}
int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui; auto p = std::make_unique<MaketeoProcessor>();
    auto get = [&] (MaketeoProcessor& q, const char* id) { return q.apvts.getRawParameterValue (id)->load(); }; auto set = [&] (const char* id, float v) { auto* q = p->apvts.getParameter (id); q->setValueNotifyingHost (q->convertTo0to1 (v)); };
    for (double fs : { 44100.0, 48000.0, 88200.0, 96000.0 }) for (int b : { 32, 64, 128, 256 }) { p->prepareToPlay (fs, b); juce::AudioBuffer<float> o; feed (*p, 0.3, 0.2f, b, fs, &o); const float m = o.getMagnitude (0, b); check (p->getLatencySamples() == 0 && std::isfinite (m) && m > 0.001f && m < 1.0f, juce::String (fs, 0) + " Hz, buffer " + juce::String (b) + ": plays, latency 0"); }
    { // calibration: a quiet and a hot microphone end up at the same level
        p->prepareToPlay (48000, 128); float t1 = 0, t2 = 0; p->startCalibration(); feed (*p, 6.5, 0.03f, 128); bool d = p->finishCalibrationIfReady (t1); check (d && std::abs (get (*p, "in_trim") - t1) < 0.05f, "calibration, quiet mic: " + juce::String (t1, 1) + " dB"); p->startCalibration(); feed (*p, 6.5, 0.24f, 128); d = p->finishCalibrationIfReady (t2); check (d && t1 - t2 > 14 && t1 - t2 < 21, "calibration, hot mic: " + juce::String (t2, 1) + " dB"); }
    { set ("at_key", 9); set ("at_scale", 2); set ("in_trim", 5); bool ok = true; const auto n = p->factoryPresetNames(); for (int i = 0; i < n.size(); ++i) { p->loadFactoryPreset (i); ok &= p->currentPresetName() == n[i] && get (*p, "at_key") == 9 && get (*p, "at_scale") == 2 && std::abs (get (*p, "in_trim") - 5) < 0.01f; } check (ok, "11 factory presets load and keep key, scale and mic level"); }
    { juce::Random r (5); for (int i = 0; i < mk::kNumParams; ++i) p->apvts.getParameter (mk::paramSpecs()[i].id)->setValueNotifyingHost (r.nextFloat()); set ("dh_listen", 0); set ("dl_listen", 0); juce::MemoryBlock m; p->getStateInformation (m); MaketeoProcessor q; q.setStateInformation (m.getData(), (int) m.getSize()); int bad = 0; for (int i = 0; i < mk::kNumParams; ++i) if (std::abs (get (q, mk::paramSpecs()[i].id) - get (*p, mk::paramSpecs()[i].id)) > 1e-3f * (1 + std::abs (get (*p, mk::paramSpecs()[i].id)))) ++bad; check (bad == 0, "project state: " + juce::String (mk::kNumParams) + " parameters saved and restored (" + juce::String (bad) + " differ)");
      const juce::String nm = "__maketeo_test__"; check (p->saveUserPreset (nm), "user preset saved"); const float want = get (*p, "fet_in"); p->loadFactoryPreset (0); for (auto& f : p->userPresetFiles()) if (f.getFileNameWithoutExtension() == nm) { p->loadUserPreset (f); f.deleteFile(); } check (std::abs (get (*p, "fet_in") - want) < 1e-3f && p->currentPresetName() == nm, "user preset recovered"); }
    { p->resetAllParameters(); set ("at_key", 0); juce::AudioProcessor::BusesLayout l; l.inputBuses.add (juce::AudioChannelSet::mono()); l.outputBuses.add (juce::AudioChannelSet::mono()); check (p->checkBusesLayoutSupported (l), "mono track supported"); }
    if (argc > 1)
    {
        const auto dir = juce::File::getCurrentWorkingDirectory().getChildFile (argv[1]); dir.createDirectory(); p->loadFactoryPreset (2); set ("at_scale", 2); set ("at_key", 9); p->setRateAndBufferSizeDetails (48000, 256); p->prepareToPlay (48000, 256); std::unique_ptr<juce::AudioProcessorEditor> e (p->createEditor()); auto* ed = dynamic_cast<MaketeoEditor*> (e.get()); e->setSize (MaketeoEditor::kW, MaketeoEditor::kH); e->setVisible (true);
        int shots = 0;
        for (int i = 0; i < MaketeoEditor::numModules(); ++i) for (int all = 0; all <= (MaketeoEditor::hasMoreControls (i) ? 1 : 0); ++all)
        {
            ed->selectModule (i, all == 1); for (int k = 0; k < 14; ++k) { feed (*p, 0.033, 0.2f, 256); ed->refresh(); }
            auto img = e->createComponentSnapshot (e->getLocalBounds(), true, 1.0f); auto f = dir.getChildFile ("ui_" + juce::String (i).paddedLeft ('0', 2) + (all ? "_all" : "") + ".png"); f.deleteFile(); juce::FileOutputStream os (f); if (juce::PNGImageFormat().writeImageToStream (img, os)) ++shots;
        }
        check (shots >= 16, "every module panel rendered, simple and complete"); e.reset();
    }
    std::cout << (fails ? "FAILED" : "OK") << std::endl; return fails;
}
