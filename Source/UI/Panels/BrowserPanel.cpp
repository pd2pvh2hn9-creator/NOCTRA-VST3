#include "BrowserPanel.h"
#include "../../LookAndFeel/NoctraLookAndFeel.h"
#include "../../../Core/NoctraProcessor.h"

BrowserPanel::BrowserPanel(NoctraProcessor& proc)
    : NoctraPanel(proc, "Browser")
{
    auto& laf = NoctraLookAndFeel::getInstance();

    titleLabel_.setText("SOUND BROWSER", juce::dontSendNotification);
    titleLabel_.setFont(juce::Font(14.f, juce::Font::bold));
    titleLabel_.setColour(juce::Label::textColourId, laf.getAccentColour());
    addAndMakeVisible(titleLabel_);

    searchBar_.setTextToShowWhenEmpty("Search sounds...", laf.getTextPrimary().withAlpha(0.4f));
    searchBar_.setColour(juce::TextEditor::backgroundColourId,  juce::Colour(0xFF1A0A35));
    searchBar_.setColour(juce::TextEditor::textColourId,        laf.getTextPrimary());
    searchBar_.setColour(juce::TextEditor::outlineColourId,     laf.getAccentColour().withAlpha(0.4f));
    addAndMakeVisible(searchBar_);

    scanBtn_.setLookAndFeel(&laf);
    scanBtn_.onClick = [this]()
    {
        juce::FileChooser fc("Select sound library folder", juce::File::getSpecialLocation(
            juce::File::userMusicDirectory));
        if (fc.browseForDirectory())
        {
            processor_.getSoundLibrary().addScanFolder(fc.getResult());
            processor_.getSoundLibrary().scan();
            fileList_.updateContent();
        }
    };
    addAndMakeVisible(scanBtn_);
    addAndMakeVisible(fileList_);
}

void BrowserPanel::paint(juce::Graphics& g) { NoctraPanel::paint(g); }

void BrowserPanel::resized()
{
    titleLabel_.setBounds(10, 8, 300, 24);
    scanBtn_   .setBounds(getWidth() - 140, 8, 130, 28);
    searchBar_ .setBounds(10, 42, getWidth() - 20, 28);
    fileList_  .setBounds(10, 76, getWidth() - 20, getHeight() - 86);
}

void BrowserPanel::onShow()
{
    fileList_.updateContent();
    repaint();
}
