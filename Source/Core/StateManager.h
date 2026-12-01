#pragma once
#include <JuceHeader.h>

class NoctraProcessor;

// ─── StateManager ─────────────────────────────────────────────────────────────
// Owns the project ValueTree. Serialises / deserialises the full plugin state
// including: APVTS parameters, drum patterns, song arrangement, Beat DNA,
// library references and current preset name.

class StateManager
{
public:
    explicit StateManager(NoctraProcessor& owner);

    // ── Serialisation (called from AudioProcessor) ────────────────────────
    void getStateInformation(juce::MemoryBlock& dest);
    void setStateInformation(const void* data, int sizeInBytes);

    // ── Project ──────────────────────────────────────────────────────────
    void newProject();
    bool loadProject(const juce::File& file);
    bool saveProject(const juce::File& file);

    // ── Preset ───────────────────────────────────────────────────────────
    bool loadPreset(const juce::File& file);
    bool savePreset(const juce::File& file, const juce::String& name);

    juce::String getCurrentPresetName() const { return currentPresetName_; }
    void setCurrentPresetName(const juce::String& n) { currentPresetName_ = n; }

    // ── Root ValueTree ───────────────────────────────────────────────────
    juce::ValueTree& getRoot()       { return root_; }
    const juce::ValueTree& getRoot() const { return root_; }

    // ── Convenience sub-trees (created lazily if missing) ────────────────
    juce::ValueTree getDrumPatterns();
    juce::ValueTree getSongArrangement();
    juce::ValueTree getBeatDNAState();
    juce::ValueTree getMixerState();

private:
    NoctraProcessor& owner_;
    juce::ValueTree  root_;
    juce::String     currentPresetName_{ "Init" };

    static const juce::Identifier RootID;
    static const juce::Identifier PresetNameAttr;

    juce::ValueTree getOrCreateChild(const juce::Identifier& id);
};
