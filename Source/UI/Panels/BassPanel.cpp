#include "BassPanel.h"
#include "../../LookAndFeel/NoctraLookAndFeel.h"
BassPanel::BassPanel(NoctraProcessor& proc) : NoctraPanel(proc, "808/Bass")
{
    label_.setText("808 / BASS LAB  —  Phase 2", juce::dontSendNotification);
    label_.setFont(juce::Font(18.f));
    label_.setColour(juce::Label::textColourId,
                     NoctraLookAndFeel::getInstance().getTextPrimary().withAlpha(0.5f));
    label_.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(label_);
}
void BassPanel::paint(juce::Graphics& g) { NoctraPanel::paint(g); }
void BassPanel::resized() { label_.setBounds(0, getHeight()/2-15, getWidth(), 30); }
