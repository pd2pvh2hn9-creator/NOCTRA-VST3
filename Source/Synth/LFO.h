#pragma once
#include <JuceHeader.h>

class LFO
{
public:
    enum class Waveform : int { Sine=0, Triangle, Square, SawUp, SawDown, SampleHold };

    void prepare(double sampleRate) noexcept;
    void reset() noexcept;

    void setWaveform(Waveform w)   noexcept { waveform_ = w; }
    void setRate(float hz)         noexcept;
    void setDepth(float d)         noexcept { depth_ = juce::jlimit(0.0f, 1.0f, d); }
    void setTempoSync(bool sync, double bpm = 120.0, float beatDiv = 1.0f) noexcept;

    // Returns -depth..+depth
    float process() noexcept;

private:
    Waveform waveform_{ Waveform::Sine };
    double   sampleRate_{ 44100.0 };
    float    phase_{ 0.0f };
    float    phaseInc_{ 0.0f };
    float    depth_{ 0.0f };
    float    holdValue_{ 0.0f };
    float    prevPhase_{ 0.0f };

    juce::Random rng_;

    void updatePhaseInc(float hz) noexcept;
};
