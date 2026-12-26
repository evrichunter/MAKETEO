#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "DSP/Engine.h"

class MaketeoProcessor : public juce::AudioProcessor
{
public:
    MaketeoProcessor();

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "MAKETEO By @EVRICHUNTER"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 8.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    // ---- presets
    juce::StringArray factoryPresetNames() const;
    void loadFactoryPreset (int index);
    juce::Array<juce::File> userPresetFiles() const;
    bool saveUserPreset (const juce::String& name);
    void loadUserPreset (const juce::File&);
    void resetAllParameters();
    void openPresetFolder() { auto d = presetDir(); d.createDirectory(); d.revealToUser(); }
    juce::String currentPresetName() const { return apvts.state.getProperty ("presetName", "DEFAULT").toString(); }

    // ---- mic calibration: listens to about five seconds of singing and sets the input trim so every threshold in the chain fits
    void startCalibration();
    void cancelCalibration() { calState.store (0); }
    float calibrationProgress() const { return calState.load() == 0 ? -1.0f : juce::jlimit (0.0f, 1.0f, calSeconds.load() / kCalSeconds); }
    bool finishCalibrationIfReady (float& trimDb); // message thread

    // ---- GUI helpers (all lock-free)
    void copyAnalyzer (float* dst, int n) const;
    float meter (int id) const { return engine.meters[id].load (std::memory_order_relaxed); }

    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    juce::UndoManager undo;
    juce::AudioProcessorValueTreeState apvts;
    std::atomic<float> inPeak[2] { 0.f, 0.f }, outPeak[2] { 0.f, 0.f }, cpuLoad { 0.f };

private:
    void finishPresetLoad();
    void calibrate (const juce::AudioBuffer<float>&, int nCh, int n);
    static juce::File presetDir();
    mk::Engine engine;
    std::atomic<float>* raw[mk::kNumParams] {};
    static constexpr float kCalSeconds = 5.0f;
    std::atomic<int> calState { 0 };            // 0 idle, 3 requested, 1 listening, 2 done
    std::atomic<float> calSeconds { 0.f }, calPeak { 0.f }, calMean { 0.f };
    double calSum = 0.0, calN = 0.0;            // audio thread only
    double sr = 48000.0;
    static void pushPeak (std::atomic<float>& a, float v)
    { float c = a.load (std::memory_order_relaxed); while (v > c && ! a.compare_exchange_weak (c, v, std::memory_order_relaxed)) {} }
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MaketeoProcessor)
};
