#pragma once
#include "PluginProcessor.h"
#include "UI/Displays.h"

// MAKETEO - one simple screen. Top: the main vocal chain drawn as a signal line. Centre: the selected module, large, showing only its
// essential controls ("MÁS CONTROLES" opens the rest). Bottom: the six parallel effects, one MIX knob each.
// Everything is laid out on a 1200 x 780 canvas and scaled as a whole when the window is resized.
class MaketeoEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit MaketeoEditor (MaketeoProcessor&);
    ~MaketeoEditor() override;
    void paint (juce::Graphics& g) override { g.fillAll (ui::black); }
    void resized() override;
    void selectModule (int index, bool allControls = false);
    static int numModules();
    static bool hasMoreControls (int index);
    void refresh();
    static constexpr int kW = 1200, kH = 780;
private:
    void timerCallback() override { refresh(); }
    struct Canvas;
    juce::SharedResourcePointer<ui::LookAndFeel> lnf;
    MaketeoProcessor& proc;
    std::unique_ptr<Canvas> canvas;
    juce::TooltipWindow tips { this, 600 };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MaketeoEditor)
};
