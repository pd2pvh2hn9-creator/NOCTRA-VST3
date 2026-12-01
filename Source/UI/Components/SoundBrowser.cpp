#include "SoundBrowser.h"
#include "Core/NoctraProcessor.h"
#include "Core/AudioEngine.h"
#include "Sampler/SamplerEngine.h"
#include "UI/LookAndFeel/NoctraLookAndFeel.h"

SoundBrowser::SoundBrowser(NoctraProcessor& processor)
    : processor_(processor),
      library_(processor.getSoundLibrary())
{
    // Search box
    searchBox_.setTextToShowWhenEmpty("Search...", juce::Colours::grey);
    searchBox_.onTextChange = [this]() { updateFilter(); };
    addAndMakeVisible(searchBox_);

    // Category filter
    static const char* const kCategories[] = {
        "Kicks","Snares","Hi-Hats","Percussion","808 & Bass",
        "Loops","Vocals","FX","Synths","Keys","Other"
    };
    categoryBox_.addItem("All", 1);
    for (auto* cat : kCategories)
        categoryBox_.addItem(cat, categoryBox_.getNumItems() + 1);
    categoryBox_.setSelectedId(1);
    categoryBox_.onChange = [this]() { updateFilter(); };
    addAndMakeVisible(categoryBox_);

    // File list
    fileList_.setModel(this);
    fileList_.setRowHeight(22);
    fileList_.setColour(juce::ListBox::backgroundColourId,
                        NoctraLookAndFeel::Colours::panelBg);
    addAndMakeVisible(fileList_);

    // Scan button
    scanButton_.onClick = [this]() { doScan(); };
    addAndMakeVisible(scanButton_);

    refreshList();
    startTimerHz(2);   // Periodic refresh to catch async scan results
}

SoundBrowser::~SoundBrowser()
{
    stopTimer();
    fileList_.setModel(nullptr);
}

void SoundBrowser::timerCallback()
{
    // No-op — library pushes updates via refreshList(); timer just catches races.
}

void SoundBrowser::refreshList()
{
    updateFilter();
}

void SoundBrowser::updateFilter()
{
    const auto searchText = searchBox_.getText();
    const int  catId      = categoryBox_.getSelectedId();
    const auto cat        = (catId <= 1) ? juce::String() : categoryBox_.getText();

    // SoundLibrary::search(text, category) order
    const auto rawPtrs = library_.search(searchText, cat);
    visibleEntries_.clear();
    for (const auto* ep : rawPtrs)
        if (ep) visibleEntries_.push_back(*ep);
    fileList_.updateContent();
    fileList_.repaint();
}

void SoundBrowser::doScan()
{
    // JUCE 7 uses an async FileChooser API — store it as a member to keep it alive.
    fileChooser_ = std::make_unique<juce::FileChooser>(
        "Select a folder to scan",
        juce::File::getSpecialLocation(juce::File::userMusicDirectory));

    fileChooser_->launchAsync(juce::FileBrowserComponent::openMode
                              | juce::FileBrowserComponent::canSelectDirectories,
        [this](const juce::FileChooser& fc)
        {
            auto result = fc.getResult();
            if (result.isDirectory())
            {
                library_.addScanFolder(result);
                library_.scan();
                refreshList();
            }
        });
}

// ── ListBoxModel ──────────────────────────────────────────────────────────────
int SoundBrowser::getNumRows()
{
    return (int)visibleEntries_.size();
}

void SoundBrowser::paintListBoxItem(int row, juce::Graphics& g,
                                    int w, int h, bool selected)
{
    if (row < 0 || row >= (int)visibleEntries_.size()) return;

    if (selected)
        g.fillAll(NoctraLookAndFeel::Colours::accent.withAlpha(0.3f));

    const auto& e = visibleEntries_[row];
    g.setColour(juce::Colours::white.withAlpha(0.85f));
    g.setFont(juce::Font(11.0f));
    g.drawText(e.file.getFileNameWithoutExtension(),
               6, 0, w - 60, h, juce::Justification::centredLeft);

    // Category tag
    g.setColour(NoctraLookAndFeel::Colours::accent.withAlpha(0.6f));
    g.setFont(juce::Font(9.0f));
    g.drawText(e.category, w - 58, 0, 54, h, juce::Justification::centredRight);
}

void SoundBrowser::listBoxItemDoubleClicked(int row, const juce::MouseEvent&)
{
    if (row < 0 || row >= (int)visibleEntries_.size()) return;
    // ERROR 2 FIX: actually load the sound into the focused sampler pad
    const auto& file = visibleEntries_[(size_t)row].file;
    processor_.getAudioEngine().getSamplerEngine().loadSampleForPad(focusedPad_, file);
}

// ── Layout ────────────────────────────────────────────────────────────────────
void SoundBrowser::paint(juce::Graphics& g)
{
    g.fillAll(NoctraLookAndFeel::Colours::panelBg.darker(0.2f));
    g.setColour(NoctraLookAndFeel::Colours::accent.withAlpha(0.3f));
    g.drawLine(0.0f, 0.0f, 0.0f, (float)getHeight(), 1.0f);
}

void SoundBrowser::resized()
{
    const int margin  = 6;
    const int ctrlH   = 24;
    const int btnH    = 24;

    int y = margin;
    searchBox_  .setBounds(margin, y, getWidth() - 2 * margin, ctrlH);  y += ctrlH + margin;
    categoryBox_.setBounds(margin, y, getWidth() - 2 * margin, ctrlH);  y += ctrlH + margin;
    scanButton_ .setBounds(margin, getHeight() - btnH - margin,
                           getWidth() - 2 * margin, btnH);

    fileList_.setBounds(margin, y, getWidth() - 2 * margin,
                        getHeight() - y - btnH - margin * 2);
}
