#pragma once
#include <JuceHeader.h>
#include <vector>

class NoctraProcessor;

/**
 * PresetManager — save/load/list NOCTRA presets as .nocpreset XML files.
 * Presets are stored in the user's Documents/NOCTRA/Presets/ folder.
 * Factory presets shipped with the plugin go to the application data folder.
 */
struct PresetInfo
{
    juce::String name;
    juce::String category;
    juce::String author;
    juce::File   file;
};

class PresetManager
{
public:
    static juce::File getUserPresetsFolder();
    static juce::File getFactoryPresetsFolder();

    PresetManager();
    ~PresetManager() = default;

    /** Scan user + factory preset folders and populate list_. */
    void scanPresets();

    const std::vector<PresetInfo>& getPresets() const noexcept { return presets_; }

    /** Save current processor state as a preset. */
    bool savePreset(NoctraProcessor* proc,
                    const juce::String& name,
                    const juce::String& category = "User");

    /** Load a preset by index into the processor. */
    bool loadPreset(int index, NoctraProcessor* proc);

    /** Load a preset by file. */
    bool loadPresetFile(const juce::File& file, NoctraProcessor* proc);

    int  getCurrentIndex() const noexcept { return currentIndex_; }
    void setCurrentIndex(int idx)         { currentIndex_ = idx;  }

    // Navigate
    int  nextPreset() noexcept;
    int  prevPreset() noexcept;

private:
    std::vector<PresetInfo> presets_;
    int currentIndex_ = -1;

    static constexpr const char* kExtension = ".nocpreset";

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PresetManager)
};
