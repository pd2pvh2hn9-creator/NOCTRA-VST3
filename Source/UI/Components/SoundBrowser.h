#pragma once
#include <JuceHeader.h>
#include "Library/SoundLibrary.h"

// ─── SoundBrowser ─────────────────────────────────────────────────────────────
// Right-side panel (280px wide).
// Lists audio files from SoundLibrary with search + category filter.
// Double-click loads a file into the focused sampler pad.

class NoctraProcessor;

class SoundBrowser : public juce::Component,
                     public juce::ListBoxModel,
                     private juce::Timer
{
public:
    explicit SoundBrowser(NoctraProcessor& processor);
    ~SoundBrowser() override;

    // ── Component ──────────────────────────────────────────────────────────────
    void paint(juce::Graphics& g) override;
    void resized() override;

    // ── ListBoxModel ───────────────────────────────────────────────────────────
    int     getNumRows() override;
    void    paintListBoxItem(int row, juce::Graphics& g,
                             int w, int h, bool selected) override;
    void    listBoxItemDoubleClicked(int row, const juce::MouseEvent&) override;

    // Called when library rescans
    void refreshList();

    // Set which sampler pad receives the next loaded sound (0-based).
    // Call this from HomePanel when the user focuses a pad.
    void setFocusedPad(int padIndex) noexcept { focusedPad_ = padIndex; }

private:
    NoctraProcessor& processor_;
    SoundLibrary&    library_;

    juce::TextEditor       searchBox_;
    juce::ComboBox         categoryBox_;
    juce::ListBox          fileList_;
    juce::TextButton       scanButton_ { "Scan..." };

    std::unique_ptr<juce::FileChooser> fileChooser_;
    std::vector<SoundEntry> visibleEntries_;

    // Index of the sampler pad that will receive the next loaded file
    int focusedPad_{ 0 };

    void timerCallback() override;
    void updateFilter();
    void doScan();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SoundBrowser)
};
