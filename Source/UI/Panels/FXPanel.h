#pragma once
#include "NoctraPanel.h"

/** FX panel: Reverb, Delay, Chorus knobs wired to APVTS */
class FXPanel : public NoctraPanel
{
public:
    explicit FXPanel(NoctraProcessor& proc);
    void paint(juce::Graphics& g) override;
    void resized() override;
    void onShow() override;

private:
    // Reverb
    juce::Slider reverbWetSlider_, reverbRoomSlider_, reverbDampSlider_;
    juce::Label  reverbLabel_;

    // Delay
    juce::Slider delayTimeSlider_, delayFbSlider_, delayWetSlider_;
    juce::Label  delayLabel_;

    // Chorus
    juce::Slider chorusRateSlider_, chorusDepthSlider_, chorusWetSlider_;
    juce::Label  chorusLabel_;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>
        revWetAtt_, revRoomAtt_, revDampAtt_,
        delTimeAtt_, delFbAtt_, delWetAtt_;

    void setupSlider(juce::Slider& s);
    void setupLabel(juce::Label& l, const juce::String& text);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FXPanel)
};
