#pragma once
#include "NoctraPanel.h"

class SynthPanel : public NoctraPanel
{
public:
    explicit SynthPanel(NoctraProcessor& proc);
    ~SynthPanel() override = default;

    void paint(juce::Graphics& g)  override;
    void resized()                 override;
    void onShow()                  override;

private:
    // Oscillator section
    juce::ComboBox   osc1WaveBox_, osc2WaveBox_;
    juce::Slider     osc1LevelSlider_, osc2LevelSlider_;
    juce::Slider     osc1TuneSlider_,  osc2TuneSlider_;
    juce::Slider     osc1FineSlider_,  osc2FineSlider_;

    // Filter section
    juce::ComboBox   filterTypeBox_;
    juce::Slider     cutoffSlider_, resonanceSlider_;
    juce::Slider     filterEnvAmtSlider_;

    // Amp Envelope
    juce::Slider     ampAttack_, ampDecay_, ampSustain_, ampRelease_;

    // Filter Envelope
    juce::Slider     filtAttack_, filtDecay_, filtSustain_, filtRelease_;

    // Labels
    juce::Label      osc1Label_, osc2Label_, filterLabel_, ampEnvLabel_, filtEnvLabel_;

    // APVTS attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>
        osc1LevelAtt_, osc2LevelAtt_,
        osc1TuneAtt_,  osc2TuneAtt_,
        osc1FineAtt_,  osc2FineAtt_,
        cutoffAtt_,    resAtt_,       filterEnvAmtAtt_,
        ampAttAtt_,    ampDecAtt_,    ampSusAtt_,    ampRelAtt_,
        filtAttAtt_,   filtDecAtt_,   filtSusAtt_,   filtRelAtt_;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>
        osc1WaveAtt_, osc2WaveAtt_, filterTypeAtt_;

    void setupLabel(juce::Label& lbl, const juce::String& text);
    void setupSlider(juce::Slider& s, const juce::String& suffix = {});

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SynthPanel)
};
