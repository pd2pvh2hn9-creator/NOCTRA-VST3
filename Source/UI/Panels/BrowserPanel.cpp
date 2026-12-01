#include "BrowserPanel.h"
#include "UI/LookAndFeel/NoctraLookAndFeel.h"
#include "Core/NoctraProcessor.h"

BrowserPanel::BrowserPanel(NoctraProcessor& proc)
    : NoctraPanel(proc, "Browser")
{
    titleLabel_.setText("SOUND BROWSER", juce::dontSendNotification);
    titleLabel_.setFont(juce::Font(14.f, juce::Font::bold));
    titleLabel_.setColour(juce::Label::textColourId, NoctraLookAndFeel::Colours::accent);
    addAndMakeVisible(titleLabel_);

    searchBar_.setTextToShowWhenEmpty("Search sounds...", NoctraLookAndFeel::Colours::textPrimary.withAlpha(0.4f));
    searchBar_.setColour(juce::TextEditor::backgroundColourId,  juce::Colour(0xFF1A0A35));
    searchBar_.setColour(juce::TextEditor::textColourId,        NoctraLookAndFeel::Colours::textPrimary);
    searchBar_.setColour(juce::TextEditor::outlineColourId,     NoctraLookAndFeel::Colours::accent.withAlpha(0.4f));
    addAndMakeVisible(searchBar_);

    scanBtn_.onClick = [this]()
    {
        fileChooser_ = std::make_unique<juce::FileChooser>(
            "Select sound library folder",
            juce::File::getSpecialLocation(juce::File::userMusicDirectory));
        fileChooser_->launchAsync(
            juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectDirectories,
            [this](const juce::FileChooser& fc)
            {
                auto result = fc.getResult();
                if (result.isDirectory())
                {
                    processor_.getSoundLibrary().addScanFolder(result);
                    processor_.getSoundLibrary().scan();
                    fileList_.updateContent();
                }
            });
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
