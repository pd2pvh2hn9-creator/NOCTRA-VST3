#pragma once
#include <JuceHeader.h>

class NoctraProcessor;

// ─── TransportBar ─────────────────────────────────────────────────────────────
// Fixed-height bar at the bottom: play/stop/rec | timecode | progress | meters

class TransportBar : public juce::Component,
                     private juce::Timer
{
public:
    static constexpr int kHeight = 65;

    explicit TransportBar(NoctraProcessor& processor);
    ~TransportBar() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    NoctraProcessor& processor_;

    juce::TextButton playBtn_ { "▶" };
    juce::TextButton stopBtn_ { "■" };
    juce::TextButton recBtn_  { "⏺" };
    juce::TextButton loopBtn_ { "⟳" };

    float  peakL_       { 0.0f };
    float  peakR_       { 0.0f };
    double positionSecs_{ 0.0  };
    bool   isPlaying_   { false };

    void timerCallback() override;
    void drawTimecode(juce::Graphics& g, juce::Rectangle<int> bounds) const;
    void drawProgressBar(juce::Graphics& g, juce::Rectangle<int> bounds) const;
    void drawLevelMeters(juce::Graphics& g, juce::Rectangle<int> bounds) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TransportBar)
};
