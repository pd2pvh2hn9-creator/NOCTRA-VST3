#pragma once
#include <JuceHeader.h>

// ─── MixerView ────────────────────────────────────────────────────────────────
// Standalone mixer strip component, reusable inside MixPanel and other panels.
// Each strip: fader, pan knob, mute/solo buttons, channel label, VU meter.

class MixerView : public juce::Component,
                  private juce::Timer
{
public:
    struct ChannelDef
    {
        juce::String name;
        juce::Colour colour { juce::Colour(0xff7b2fff) };
    };

    explicit MixerView(std::initializer_list<ChannelDef> channels);
    ~MixerView() override;

    // Metering — called from audio thread via atomic
    void setPeakLevel(int channel, float levelL, float levelR);

    // Callbacks set by parent
    std::function<void(int ch, float vol)> onVolumeChanged;
    std::function<void(int ch, float pan)> onPanChanged;
    std::function<void(int ch, bool mute)> onMuteChanged;
    std::function<void(int ch, bool solo)> onSoloChanged;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    struct Strip
    {
        ChannelDef         def;
        juce::Slider       fader;
        juce::Slider       pan;
        juce::TextButton   muteBtn { "M" };
        juce::TextButton   soloBtn { "S" };
        juce::Label        label;
        std::atomic<float> peakL { 0.0f };
        std::atomic<float> peakR { 0.0f };
        float              displayL { 0.0f };
        float              displayR { 0.0f };
    };

    std::vector<std::unique_ptr<Strip>> strips_;

    void timerCallback() override;
    void drawVUMeter(juce::Graphics& g, juce::Rectangle<int> area, float level);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MixerView)
};
