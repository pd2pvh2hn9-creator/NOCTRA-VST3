#pragma once
#include <JuceHeader.h>

class NoctraProcessor;

// ─── TopBar ───────────────────────────────────────────────────────────────────
// Fixed-height bar at the top of the editor.
// Shows: logo | preset (◀ name ▶) | BPM | Key | CPU meter

class TopBar : public juce::Component,
               private juce::Timer
{
public:
    static constexpr int kHeight = 50;

    explicit TopBar(NoctraProcessor& processor);
    ~TopBar() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    NoctraProcessor& processor_;

    juce::Label      presetNameLabel_;
    juce::TextButton prevPresetBtn_{ "<" };
    juce::TextButton nextPresetBtn_{ ">" };

    juce::Label bpmLabel_;
    juce::Label keyLabel_;

    float cpuPercent_{ 0.0f };

    void timerCallback() override;
    void drawLogo(juce::Graphics& g, juce::Rectangle<int> bounds) const;
    void drawCpuMeter(juce::Graphics& g, juce::Rectangle<int> bounds) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TopBar)
};
