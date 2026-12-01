#include "DrumsPanel.h"
#include "../../LookAndFeel/NoctraLookAndFeel.h"
#include "../../../Core/NoctraProcessor.h"

DrumsPanel::DrumsPanel(NoctraProcessor& proc)
    : NoctraPanel(proc, "Drums")
    , stepGrid_(proc)
{
    titleLabel_.setText("DRUM MACHINE", juce::dontSendNotification);
    titleLabel_.setFont(juce::Font(14.f, juce::Font::bold));
    titleLabel_.setColour(juce::Label::textColourId,
                          NoctraLookAndFeel::getInstance().getAccentColour());
    addAndMakeVisible(titleLabel_);

    swingLabel_.setText("SWING", juce::dontSendNotification);
    swingLabel_.setFont(juce::Font(10.f, juce::Font::bold));
    swingLabel_.setColour(juce::Label::textColourId,
                          NoctraLookAndFeel::getInstance().getTextPrimary());

    swingSlider_.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    swingSlider_.setRange(0.0, 100.0, 1.0);
    swingSlider_.setValue(0.0);
    swingSlider_.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 16);
    swingSlider_.setLookAndFeel(&NoctraLookAndFeel::getInstance());
    swingSlider_.onValueChange = [this]()
    {
        processor_.getAudioEngine().getDrumEngine()
            .setSwing((float)swingSlider_.getValue() / 100.f * 0.4f);
    };

    addAndMakeVisible(swingLabel_);
    addAndMakeVisible(swingSlider_);
    addAndMakeVisible(stepGrid_);

    startTimerHz(15);
}

DrumsPanel::~DrumsPanel()
{
    stopTimer();
}

void DrumsPanel::paint(juce::Graphics& g)
{
    NoctraPanel::paint(g);
}

void DrumsPanel::resized()
{
    titleLabel_.setBounds(10, 8, 300, 24);
    swingLabel_.setBounds(getWidth() - 90, 8, 60, 16);
    swingSlider_.setBounds(getWidth() - 90, 24, 70, 70);
    stepGrid_.setBounds(10, 44, getWidth() - 110, getHeight() - 54);
}

void DrumsPanel::onShow() { repaint(); }

void DrumsPanel::timerCallback()
{
    auto& seq = processor_.getAudioEngine().getDrumEngine().getSequencer();
    stepGrid_.setPlaybackStep(seq.getCurrentStep());
}
