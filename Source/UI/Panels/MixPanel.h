#pragma once
#include "NoctraPanel.h"
class MixPanel : public NoctraPanel
{
public:
    explicit MixPanel(NoctraProcessor& proc);
    void paint(juce::Graphics& g) override;
    void resized() override;
private:
    // 4 channel strips: Synth, Sampler, Drums, External
    juce::Slider volSliders_[4], panSliders_[4];
    juce::ToggleButton muteButtons_[4], soloButtons_[4];
    juce::Label  channelLabels_[4];
    juce::Label  titleLabel_;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MixPanel)
};
