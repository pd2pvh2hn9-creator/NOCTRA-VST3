#pragma once
#include <JuceHeader.h>

// ─── StylePresets ─────────────────────────────────────────────────────────────
// Factory DNA presets that set all 14 BeatDNA parameters to predefined values
// for genre-specific starting points (dark reggaeton, trap, afrobeats, etc.).

struct DNAPreset
{
    juce::String name;
    juce::String genre;

    // The 14 BeatDNA dimensions (all 0..1)
    float energy       = 0.5f;
    float darkness     = 0.5f;
    float complexity   = 0.5f;
    float swing        = 0.5f;
    float brightness   = 0.5f;
    float bassWeight   = 0.5f;
    float spaceDepth   = 0.5f;
    float groove       = 0.5f;
    float tension      = 0.5f;
    float rawness      = 0.5f;
    float atmosphere   = 0.5f;
    float rhythmicPush = 0.5f;
    float lfoIntensity = 0.5f;
    float styleBlend   = 0.5f;
};

class StylePresets
{
public:
    StylePresets();

    int              count() const;
    const DNAPreset& get(int index) const;
    const DNAPreset* findByName(const juce::String& name) const;

    // Returns all presets in a given genre (empty string = all genres)
    std::vector<const DNAPreset*> byGenre(const juce::String& genre) const;

    static const StylePresets& instance();

private:
    std::vector<DNAPreset> presets_;
    void buildPresets();
};
