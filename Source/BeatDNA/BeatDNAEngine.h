#pragma once
#include <JuceHeader.h>

class NoctraProcessor;

/**
 * BeatDNAEngine — the creative heart of NOCTRA.
 * 14 parameters define a "DNA fingerprint" that influences:
 *   - Drum pattern density and complexity
 *   - Synth timbral character
 *   - FX depth and character
 *   - Groove and swing amount
 *
 * This is NOT a simple macro; each parameter has specific modulation targets.
 */
class BeatDNAEngine
{
public:
    // The 14 Beat DNA dimensions (names matching ParameterIDs)
    struct DNA
    {
        float energy       = 0.5f;  // 0=chill, 1=aggressive
        float darkness     = 0.5f;  // 0=bright, 1=dark
        float complexity   = 0.5f;  // drum pattern fill density
        float swing        = 0.0f;  // 0=straight, 1=heavy swing
        float brightness   = 0.5f;  // filter cutoff bias
        float bassWeight   = 0.5f;  // sub/808 prominence
        float spaceDepth   = 0.3f;  // reverb + delay depth
        float groove       = 0.5f;  // groove intensity
        float tension      = 0.0f;  // dissonance / tritone bias
        float rawness      = 0.5f;  // distortion/saturation
        float atmosphere   = 0.3f;  // pad/atmosphere level
        float rhythmicPush = 0.5f;  // micro-timing push/pull
        float lfoIntensity = 0.3f;  // global LFO depth
        float styleBlend   = 0.0f;  // 0=trap, 0.5=reggaeton, 1=drill
    };

    BeatDNAEngine()  = default;
    ~BeatDNAEngine() = default;

    /** Reads DNA params from APVTS and applies influence to other modules. */
    void process(NoctraProcessor* proc) noexcept;

    /** Get current DNA snapshot (read from APVTS). */
    DNA readDNA(NoctraProcessor* proc) const noexcept;

    /** Apply DNA to FXChain, DrumEngine etc. via proc pointer. */
    void applyDNA(const DNA& dna, NoctraProcessor* proc) noexcept;

private:
    DNA lastDNA_;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BeatDNAEngine)
};
