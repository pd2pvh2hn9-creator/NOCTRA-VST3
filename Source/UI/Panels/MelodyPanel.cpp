#include "MelodyPanel.h"
#include "../../LookAndFeel/NoctraLookAndFeel.h"

MelodyPanel::MelodyPanel(NoctraProcessor& proc)
    : NoctraPanel(proc, "Melody")
{
    label_.setText("MELODY STUDIO  —  Phase 2", juce::dontSendNotification);
    label_.setFont(juce::Font(18.f));
    label_.setColour(juce::Label::textColourId,
                     NoctraLookAndFeel::getInstance().getTextPrimary().withAlpha(0.5f));
    label_.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(label_);
}
void MelodyPanel::paint(juce::Graphics& g) { NoctraPanel::paint(g); }
void MelodyPanel::resized()
{
    label_.setBounds(0, getHeight() / 2 - 15, getWidth(), 30);
}
