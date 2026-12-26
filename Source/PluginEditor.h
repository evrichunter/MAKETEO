#pragma once
#include "PluginProcessor.h"
#include "UI/Displays.h"

// MAKETEO - one screen, three sectors: header, MAIN VOCAL ENGINE rack (nine modules plus the detail panel of the selected one) and
// PARALLEL ENGINE. Everything is laid out on a 1440 x 900 canvas and scaled as a whole when the window is resized.
class MaketeoEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit MaketeoEditor (MaketeoProcessor&);
    ~MaketeoEditor() override;
    void paint (juce::Graphics& g) override { g.fillAll (ui::black); }
    void resized() override;
    void selectModule (int index);
    void refresh();
    static constexpr int kW = 1440, kH = 900;
private:
    void timerCallback() override { refresh(); }
    struct Canvas;
    juce::SharedResourcePointer<ui::LookAndFeel> lnf;
    MaketeoProcessor& proc;
    std::unique_ptr<Canvas> canvas;
    juce::TooltipWindow tips { this, 600 };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MaketeoEditor)
};
