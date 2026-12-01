#include "StylePresets.h"

const StylePresets& StylePresets::instance()
{
    static StylePresets s;
    return s;
}

StylePresets::StylePresets()
{
    buildPresets();
}

void StylePresets::buildPresets()
{
    // ── Dark Reggaeton ─────────────────────────────────────────────────────────
    {
        DNAPreset p;
        p.name        = "Dark Reggaeton";
        p.genre       = "Reggaeton";
        p.energy      = 0.85f;
        p.darkness    = 0.80f;
        p.complexity  = 0.55f;
        p.swing       = 0.30f;
        p.brightness  = 0.25f;
        p.bassWeight  = 0.90f;
        p.spaceDepth  = 0.60f;
        p.groove      = 0.75f;
        p.tension     = 0.70f;
        p.rawness     = 0.65f;
        p.atmosphere  = 0.55f;
        p.rhythmicPush= 0.80f;
        p.lfoIntensity= 0.40f;
        p.styleBlend  = 0.20f;
        presets_.push_back(p);
    }

    // ── Trap Banger ────────────────────────────────────────────────────────────
    {
        DNAPreset p;
        p.name        = "Trap Banger";
        p.genre       = "Trap";
        p.energy      = 0.90f;
        p.darkness    = 0.70f;
        p.complexity  = 0.65f;
        p.swing       = 0.40f;
        p.brightness  = 0.30f;
        p.bassWeight  = 0.95f;
        p.spaceDepth  = 0.50f;
        p.groove      = 0.60f;
        p.tension     = 0.80f;
        p.rawness     = 0.75f;
        p.atmosphere  = 0.35f;
        p.rhythmicPush= 0.85f;
        p.lfoIntensity= 0.30f;
        p.styleBlend  = 0.15f;
        presets_.push_back(p);
    }

    // ── Afrobeats Sunrise ──────────────────────────────────────────────────────
    {
        DNAPreset p;
        p.name        = "Afrobeats Sunrise";
        p.genre       = "Afrobeats";
        p.energy      = 0.78f;
        p.darkness    = 0.20f;
        p.complexity  = 0.70f;
        p.swing       = 0.65f;
        p.brightness  = 0.80f;
        p.bassWeight  = 0.70f;
        p.spaceDepth  = 0.55f;
        p.groove      = 0.90f;
        p.tension     = 0.30f;
        p.rawness     = 0.40f;
        p.atmosphere  = 0.65f;
        p.rhythmicPush= 0.70f;
        p.lfoIntensity= 0.55f;
        p.styleBlend  = 0.70f;
        presets_.push_back(p);
    }

    // ── Drill Lo-Fi ────────────────────────────────────────────────────────────
    {
        DNAPreset p;
        p.name        = "Drill Lo-Fi";
        p.genre       = "Drill";
        p.energy      = 0.60f;
        p.darkness    = 0.85f;
        p.complexity  = 0.45f;
        p.swing       = 0.50f;
        p.brightness  = 0.20f;
        p.bassWeight  = 0.80f;
        p.spaceDepth  = 0.75f;
        p.groove      = 0.55f;
        p.tension     = 0.65f;
        p.rawness     = 0.55f;
        p.atmosphere  = 0.80f;
        p.rhythmicPush= 0.60f;
        p.lfoIntensity= 0.70f;
        p.styleBlend  = 0.30f;
        presets_.push_back(p);
    }

    // ── R&B Vibes ─────────────────────────────────────────────────────────────
    {
        DNAPreset p;
        p.name        = "R&B Vibes";
        p.genre       = "R&B";
        p.energy      = 0.55f;
        p.darkness    = 0.35f;
        p.complexity  = 0.60f;
        p.swing       = 0.70f;
        p.brightness  = 0.60f;
        p.bassWeight  = 0.65f;
        p.spaceDepth  = 0.65f;
        p.groove      = 0.85f;
        p.tension     = 0.25f;
        p.rawness     = 0.30f;
        p.atmosphere  = 0.75f;
        p.rhythmicPush= 0.50f;
        p.lfoIntensity= 0.60f;
        p.styleBlend  = 0.80f;
        presets_.push_back(p);
    }

    // ── Club Perreo ────────────────────────────────────────────────────────────
    {
        DNAPreset p;
        p.name        = "Club Perreo";
        p.genre       = "Reggaeton";
        p.energy      = 0.95f;
        p.darkness    = 0.50f;
        p.complexity  = 0.40f;
        p.swing       = 0.20f;
        p.brightness  = 0.55f;
        p.bassWeight  = 0.90f;
        p.spaceDepth  = 0.40f;
        p.groove      = 0.80f;
        p.tension     = 0.60f;
        p.rawness     = 0.50f;
        p.atmosphere  = 0.45f;
        p.rhythmicPush= 0.90f;
        p.lfoIntensity= 0.35f;
        p.styleBlend  = 0.25f;
        presets_.push_back(p);
    }

    // ── Ambient Dusk ───────────────────────────────────────────────────────────
    {
        DNAPreset p;
        p.name        = "Ambient Dusk";
        p.genre       = "Ambient";
        p.energy      = 0.25f;
        p.darkness    = 0.60f;
        p.complexity  = 0.30f;
        p.swing       = 0.50f;
        p.brightness  = 0.35f;
        p.bassWeight  = 0.40f;
        p.spaceDepth  = 0.95f;
        p.groove      = 0.40f;
        p.tension     = 0.45f;
        p.rawness     = 0.20f;
        p.atmosphere  = 0.95f;
        p.rhythmicPush= 0.20f;
        p.lfoIntensity= 0.90f;
        p.styleBlend  = 0.90f;
        presets_.push_back(p);
    }

    // ── Init (neutral) ────────────────────────────────────────────────────────
    {
        DNAPreset p;
        p.name = "Init";
        p.genre = "Neutral";
        // All 0.5 (defaults)
        presets_.push_back(p);
    }
}

int StylePresets::count() const
{
    return (int)presets_.size();
}

const DNAPreset& StylePresets::get(int index) const
{
    return presets_[juce::jlimit(0, (int)presets_.size() - 1, index)];
}

const DNAPreset* StylePresets::findByName(const juce::String& name) const
{
    for (auto& p : presets_)
        if (p.name.equalsIgnoreCase(name))
            return &p;
    return nullptr;
}

std::vector<const DNAPreset*> StylePresets::byGenre(const juce::String& genre) const
{
    std::vector<const DNAPreset*> result;
    for (auto& p : presets_)
        if (genre.isEmpty() || p.genre.equalsIgnoreCase(genre))
            result.push_back(&p);
    return result;
}
