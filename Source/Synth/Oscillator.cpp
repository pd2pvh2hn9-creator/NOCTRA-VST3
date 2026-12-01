#include "Oscillator.h"
#include <cmath>

void Oscillator::prepare(double sampleRate) noexcept
{
    sampleRate_ = sampleRate;
    reset();
}

void Oscillator::reset() noexcept
{
    phase_ = 0.0f;
}

void Oscillator::setFrequency(float hz) noexcept
{
    // Apply detune in cents
    float detunedHz = hz * std::pow(2.0f, detuneCents_ / 1200.0f);
    phaseInc_ = detunedHz / (float)sampleRate_;
}

void Oscillator::setDetuneCents(float cents) noexcept
{
    detuneCents_ = cents;
}

float Oscillator::polyBlep(float t, float dt) const noexcept
{
    if (t < dt)
    {
        t /= dt;
        return t + t - t * t - 1.0f;
    }
    else if (t > 1.0f - dt)
    {
        t = (t - 1.0f) / dt;
        return t * t + t + t + 1.0f;
    }
    return 0.0f;
}

float Oscillator::process() noexcept
{
    if (level_ < 0.0001f) return 0.0f;

    float output = 0.0f;
    const float t  = phase_;
    const float dt = phaseInc_;

    switch (waveform_)
    {
        case Waveform::Sine:
            output = std::sin(t * juce::MathConstants<float>::twoPi);
            break;

        case Waveform::Saw:
            // Raw saw + PolyBLEP anti-aliasing
            output = 2.0f * t - 1.0f;
            output -= polyBlep(t, dt);
            break;

        case Waveform::Square:
            // Raw square + PolyBLEP at both edges
            output = t < pulseWidth_ ? 1.0f : -1.0f;
            output += polyBlep(t, dt);
            output -= polyBlep(std::fmod(t + 1.0f - pulseWidth_, 1.0f), dt);
            break;

        case Waveform::Triangle:
            // Integrated square → triangle (no aliasing)
            output = t < pulseWidth_ ? (2.0f * t / pulseWidth_ - 1.0f)
                                     : (1.0f - 2.0f * (t - pulseWidth_) / (1.0f - pulseWidth_));
            break;

        case Waveform::Noise:
            output = random_.nextFloat() * 2.0f - 1.0f;
            break;

        default:
            break;
    }

    // Advance phase
    phase_ += phaseInc_;
    if (phase_ >= 1.0f) phase_ -= 1.0f;

    return output * level_;
}
