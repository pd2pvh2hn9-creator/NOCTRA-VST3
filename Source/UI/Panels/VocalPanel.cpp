#include "VocalPanel.h"
#include "../../LookAndFeel/NoctraLookAndFeel.h"
VocalPanel::VocalPanel(NoctraProcessor& proc) : NoctraPanel(proc, "Vocal Lab")
{
    label_.setText("VOCAL LAB  —  Phase 2", juce::dontSendNotification);
    label_.setFont(juce::Font(18.f));
    label_.setColour(juce::Label::textColourId,
                     NoctraLookAndFeel::getInstance().getTextPrimary().withAlpha(0.5f));
    label_.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(label_);
}
void VocalPanel::paint(juce::Graphics& g) { NoctraPanel::paint(g); }
void VocalPanel::resized() { label_.setBounds(0, getHeight()/2-15, getWidth(), 30); }
