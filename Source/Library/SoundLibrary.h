#pragma once
#include <JuceHeader.h>
#include <vector>

/**
 * SoundLibrary — a searchable, categorised index of audio files on disk.
 * Scanned from user-defined folders. Used by the Browser panel.
 */
struct SoundEntry
{
    juce::String name;
    juce::String category;   // "Kick", "Snare", "808", "Loop", "FX", etc.
    juce::String tags;       // comma-separated
    juce::File   file;
    double       durationSecs = 0.0;
};

class SoundLibrary
{
public:
    SoundLibrary()  = default;
    ~SoundLibrary() = default;

    /** Add a folder to scan (async scan). */
    void addScanFolder(const juce::File& folder);

    /** Synchronous scan of all registered folders. */
    void scan();

    const std::vector<SoundEntry>& getEntries() const noexcept { return entries_; }

    /** Filter by category and/or search string (case-insensitive). */
    std::vector<const SoundEntry*> search(const juce::String& text,
                                           const juce::String& category = {}) const;

    int getNumEntries() const noexcept { return (int)entries_.size(); }

    /** Auto-scan the NOCTRA factory sample library bundled next to the plugin. */
    void scanFactoryLibrary(const juce::File& resourcesSamplesDir);

    /** User-configurable scan folders stored in app settings. */
    void saveSettings() const;
    void loadSettings();

private:
    std::vector<juce::File>   scanFolders_;
    std::vector<SoundEntry>   entries_;
    juce::ThreadPool          scanPool_{ 1 };

    void scanFolder(const juce::File& folder);
    static juce::String detectCategory(const juce::File& f);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SoundLibrary)
};
