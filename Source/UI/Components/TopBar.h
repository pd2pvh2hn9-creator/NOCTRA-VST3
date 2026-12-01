#pragma once
#include <JuceHeader.h>

class NoctraProcessor;

// ─── TopBar ───────────────────────────────────────────────────────────────────
// 65-px top bar: NOCTRA logo | preset nav | BPM | Key | CPU | Settings

class TopBar : public juce::Component,
               private juce::Timer
{
public:
    static constexpr int kHeight = 65;

    explicit TopBar(NoctraProcessor& processor);
    ~TopBar() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    NoctraProcessor& processor_;

    // Preset area
    juce::TextButton prevPresetBtn_{ "<" };
    juce::Label      presetNameLabel_;
    juce::TextButton nextPresetBtn_{ ">" };
    juce::TextButton saveBtn_{ "\xF0\x9F\x92\xBE" }; // floppy

    float cpuPercent_{ 2.0f };
    juce::String bpmText_{ "120.00 BPM" };
    juce::String keyText_{ "F Minor" };

    void timerCallback() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TopBar)
};
