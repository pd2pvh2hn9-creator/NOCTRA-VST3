#include "Filter.h"
#include <cmath>

void Filter::prepare(double sampleRate) noexcept
{
    sampleRate_ = sampleRate;
    reset();
    updateCoefficients();
}

void Filter::reset() noexcept
{
    ic1eq_ = 0.0f;
    ic2eq_ = 0.0f;
}

void Filter::setCutoff(float hz) noexcept
{
    cutoff_ = juce::jlimit(20.0f, (float)(sampleRate_ * 0.49), hz);
    updateCoefficients();
}

void Filter::setResonance(float q) noexcept
{
    // Map 0..1 to Q 0.5..20
    resonance_ = juce::jlimit(0.0f, 1.0f, q);
    updateCoefficients();
}

void Filter::updateCoefficients() noexcept
{
    // Andrew Simper's Cytomic SVF
    // https://cytomic.com/files/dsp/SvfLinearTrapOptimised2.pdf
    g_  = std::tan(juce::MathConstants<double>::pi * cutoff_ / sampleRate_);
    k_  = 2.0f - 1.9f * resonance_;   // Q range: 0.5 to ~20
    a1_ = 1.0f / (1.0f + g_ * (g_ + k_));
    a2_ = g_ * a1_;
    a3_ = g_ * a2_;
}

float Filter::processMono(float input) noexcept
{
    // Apply soft saturation if drive > 1
    if (drive_ > 1.0001f)
        input = std::tanh(input * drive_) / drive_;

    // Tick the state-variable filter (Cytomic SVF, linearised trapezoidal)
    const float v3 = input - ic2eq_;
    const float v1 = a1_ * ic1eq_ + a2_ * v3;
    const float v2 = ic2eq_ + a2_ * ic1eq_ + a3_ * v3;

    ic1eq_ = 2.0f * v1 - ic1eq_;
    ic2eq_ = 2.0f * v2 - ic2eq_;

    // Select output port
    switch (type_)
    {
        case Type::LowPass:  return v2;
        case Type::HighPass: return input - k_ * v1 - v2;
        case Type::BandPass: return k_ * v1;   // scaled BP output
        case Type::Notch:    return input - k_ * v1;
        default:             return v2;
    }
}
