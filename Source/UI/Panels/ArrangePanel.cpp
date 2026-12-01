#include "ArrangePanel.h"
#include "../../LookAndFeel/NoctraLookAndFeel.h"
#include "../../../Core/NoctraProcessor.h"

ArrangePanel::ArrangePanel(NoctraProcessor& proc)
    : NoctraPanel(proc, "Arrange")
{
    titleLabel_.setText("SONG BUILDER", juce::dontSendNotification);
    titleLabel_.setFont(juce::Font(14.f, juce::Font::bold));
    titleLabel_.setColour(juce::Label::textColourId,
                          NoctraLookAndFeel::getInstance().getAccentColour());
    addAndMakeVisible(titleLabel_);

    addSectionBtn_.setLookAndFeel(&NoctraLookAndFeel::getInstance());
    addSectionBtn_.onClick = [this]()
    {
        int n = processor_.getSongBuilder().getArrangement().getNumSections() + 1;
        processor_.getSongBuilder().appendSection("Section " + juce::String(n), 4);
        sectionList_.updateContent();
    };
    addAndMakeVisible(addSectionBtn_);
    addAndMakeVisible(sectionList_);
}

void ArrangePanel::paint(juce::Graphics& g) { NoctraPanel::paint(g); }

void ArrangePanel::resized()
{
    titleLabel_.setBounds(10, 8, 300, 24);
    addSectionBtn_.setBounds(getWidth() - 130, 8, 120, 28);
    sectionList_.setBounds(10, 44, getWidth() - 20, getHeight() - 54);
}

void ArrangePanel::onShow()
{
    sectionList_.updateContent();
    repaint();
}
