#pragma once
#include <JuceHeader.h>

// ─── Oscillator ───────────────────────────────────────────────────────────────
// Single-oscillator DSP unit. Called from the audio thread only.

class Oscillator
{
public:
    enum class Waveform : int { Sine=0, Saw, Square, Triangle, Noise, _Count };

    void prepare(double sampleRate) noexcept;
    void reset() noexcept;

    void setWaveform(Waveform w)         noexcept { waveform_ = w; }
    void setFrequency(float hz)          noexcept;
    void setDetuneCents(float cents)     noexcept;
    void setPulseWidth(float pw)         noexcept { pulseWidth_ = juce::jlimit(0.01f, 0.99f, pw); }
    void setLevel(float level)           noexcept { level_ = level; }

    // Returns one sample. Must call setFrequency() first.
    float process() noexcept;

    bool isActive() const { return level_ > 0.0001f; }

private:
    Waveform waveform_{ Waveform::Saw };
    double   sampleRate_{ 44100.0 };
    float    phase_{ 0.0f };
    float    phaseInc_{ 0.0f };
    float    pulseWidth_{ 0.5f };
    float    level_{ 1.0f };
    float    detuneCents_{ 0.0f };

    juce::Random random_;

    // Anti-aliased step function helper (PolyBLEP)
    float polyBlep(float t, float dt) const noexcept;
};
