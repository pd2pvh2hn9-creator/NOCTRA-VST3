#pragma once
#include <JuceHeader.h>
#include "../../BeatDNA/BeatDNAEngine.h"

// ─── BeatDNAPanel ─────────────────────────────────────────────────────────────
// Visual panel for the 14 Beat DNA parameters.
// Phase 1: radar/spider chart + 14 horizontal sliders.
// Phase 2: animated waveform DNA visualizer.

class NoctraProcessor;

class BeatDNAPanel : public juce::Component
{
public:
    explicit BeatDNAPanel(NoctraProcessor& processor);
    ~BeatDNAPanel() override = default;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    NoctraProcessor& processor_;

    // 14 sliders — one per DNA dimension
    juce::Slider energySlider_;
    juce::Slider darknessSlider_;
    juce::Slider complexitySlider_;
    juce::Slider swingSlider_;
    juce::Slider brightnessSlider_;
    juce::Slider bassWeightSlider_;
    juce::Slider spaceDepthSlider_;
    juce::Slider grooveSlider_;
    juce::Slider tensionSlider_;
    juce::Slider rawnessSlider_;
    juce::Slider atmosphereSlider_;
    juce::Slider rhythmicPushSlider_;
    juce::Slider lfoIntensitySlider_;
    juce::Slider styleBlendSlider_;

    // APVTS attachments
    using Attach = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<Attach> energyAtt_, darknessAtt_, complexityAtt_, swingAtt_;
    std::unique_ptr<Attach> brightnessAtt_, bassWeightAtt_, spaceDepthAtt_, grooveAtt_;
    std::unique_ptr<Attach> tensionAtt_, rawnessAtt_, atmosphereAtt_, rhythmicPushAtt_;
    std::unique_ptr<Attach> lfoIntensityAtt_, styleBlendAtt_;

    juce::Label titleLabel_;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BeatDNAPanel)
};
