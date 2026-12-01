#include "FXPanel.h"
#include "../../LookAndFeel/NoctraLookAndFeel.h"
#include "../../../Core/NoctraProcessor.h"
#include "../../../Core/ParameterIDs.h"

FXPanel::FXPanel(NoctraProcessor& proc)
    : NoctraPanel(proc, "FX")
{
    auto& apvts = proc.getAPVTS();
    auto& laf   = NoctraLookAndFeel::getInstance();

    auto attach = [&](juce::Slider& s, const char* id,
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>& att)
    {
        setupSlider(s);
        addAndMakeVisible(s);
        att = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, id, s);
    };

    attach(reverbWetSlider_,  ParamID::FxReverbWet,  revWetAtt_);
    attach(reverbRoomSlider_, ParamID::FxReverbRoom, revRoomAtt_);
    attach(reverbDampSlider_, ParamID::FxReverbDamp, revDampAtt_);
    attach(delayTimeSlider_,  ParamID::FxDelayTime,  delTimeAtt_);
    attach(delayFbSlider_,    ParamID::FxDelayFeedback, delFbAtt_);
    attach(delayWetSlider_,   ParamID::FxDelayWet,   delWetAtt_);

    // Chorus not in APVTS Phase 1 — still add slider without attachment
    setupSlider(chorusRateSlider_);
    setupSlider(chorusDepthSlider_);
    setupSlider(chorusWetSlider_);
    addAndMakeVisible(chorusRateSlider_);
    addAndMakeVisible(chorusDepthSlider_);
    addAndMakeVisible(chorusWetSlider_);

    setupLabel(reverbLabel_, "REVERB");
    setupLabel(delayLabel_,  "DELAY");
    setupLabel(chorusLabel_, "CHORUS");
    addAndMakeVisible(reverbLabel_);
    addAndMakeVisible(delayLabel_);
    addAndMakeVisible(chorusLabel_);
}

void FXPanel::setupSlider(juce::Slider& s)
{
    s.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 16);
    s.setLookAndFeel(&NoctraLookAndFeel::getInstance());
}
void FXPanel::setupLabel(juce::Label& l, const juce::String& text)
{
    l.setText(text, juce::dontSendNotification);
    l.setFont(juce::Font(12.f, juce::Font::bold));
    l.setColour(juce::Label::textColourId,
                NoctraLookAndFeel::getInstance().getAccentColour());
    l.setJustificationType(juce::Justification::centred);
}

void FXPanel::paint(juce::Graphics& g)
{
    NoctraPanel::paint(g);
    auto& laf = NoctraLookAndFeel::getInstance();
    g.setColour(laf.getAccentColour().withAlpha(0.1f));
    g.fillRoundedRectangle(20.f,  40.f, 310.f, 180.f, 6.f);
    g.fillRoundedRectangle(350.f, 40.f, 310.f, 180.f, 6.f);
    g.fillRoundedRectangle(680.f, 40.f, 310.f, 180.f, 6.f);
}

void FXPanel::resized()
{
    reverbLabel_.setBounds(20, 42, 310, 24);
    reverbWetSlider_ .setBounds(30,  70, 90, 110);
    reverbRoomSlider_.setBounds(130, 70, 90, 110);
    reverbDampSlider_.setBounds(230, 70, 90, 110);

    delayLabel_.setBounds(350, 42, 310, 24);
    delayTimeSlider_.setBounds(360, 70,  90, 110);
    delayFbSlider_  .setBounds(460, 70,  90, 110);
    delayWetSlider_ .setBounds(560, 70,  90, 110);

    chorusLabel_.setBounds(680, 42, 310, 24);
    chorusRateSlider_ .setBounds(690, 70,  90, 110);
    chorusDepthSlider_.setBounds(790, 70,  90, 110);
    chorusWetSlider_  .setBounds(890, 70,  90, 110);
}

void FXPanel::onShow() { repaint(); }
