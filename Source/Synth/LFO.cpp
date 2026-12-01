#include "LFO.h"
#include <cmath>

void LFO::prepare(double sampleRate) noexcept
{
    sampleRate_ = sampleRate;
    reset();
}

void LFO::reset() noexcept
{
    phase_     = 0.0f;
    prevPhase_ = 0.0f;
    holdValue_ = 0.0f;
}

void LFO::updatePhaseInc(float hz) noexcept
{
    phaseInc_ = hz / (float)sampleRate_;
}

void LFO::setRate(float hz) noexcept
{
    updatePhaseInc(juce::jlimit(0.001f, 100.0f, hz));
}

void LFO::setTempoSync(bool /*sync*/, double bpm, float beatDiv) noexcept
{
    // beatDiv: 1 = 1 beat, 0.5 = 1/2, 2 = 2 beats, etc.
    float hz = (float)bpm / 60.0f / beatDiv;
    updatePhaseInc(hz);
}

float LFO::process() noexcept
{
    if (depth_ < 0.0001f)
    {
        phase_ += phaseInc_;
        if (phase_ >= 1.0f) phase_ -= 1.0f;
        return 0.0f;
    }

    float output = 0.0f;

    switch (waveform_)
    {
        case Waveform::Sine:
            output = std::sin(phase_ * juce::MathConstants<float>::twoPi);
            break;

        case Waveform::Triangle:
            output = phase_ < 0.5f ? (4.0f * phase_ - 1.0f)
                                   : (3.0f - 4.0f * phase_);
            break;

        case Waveform::Square:
            output = phase_ < 0.5f ? 1.0f : -1.0f;
            break;

        case Waveform::SawUp:
            output = 2.0f * phase_ - 1.0f;
            break;

        case Waveform::SawDown:
            output = 1.0f - 2.0f * phase_;
            break;

        case Waveform::SampleHold:
            // Update hold value on each cycle boundary
            if (prevPhase_ > phase_)
                holdValue_ = rng_.nextFloat() * 2.0f - 1.0f;
            output = holdValue_;
            break;
    }

    prevPhase_ = phase_;
    phase_ += phaseInc_;
    if (phase_ >= 1.0f) phase_ -= 1.0f;

    return output * depth_;
}
