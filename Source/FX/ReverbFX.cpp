#include "ReverbFX.h"

void ReverbFX::prepare(double sampleRate, int /*blockSize*/) noexcept
{
    reverb_.setSampleRate(sampleRate);
    juce::Reverb::Parameters p;
    p.roomSize   = 0.5f;
    p.damping    = 0.5f;
    p.wetLevel   = 0.33f;
    p.dryLevel   = 0.4f;
    p.width      = 1.0f;
    p.freezeMode = 0.0f;
    reverb_.setParameters(p);
}

void ReverbFX::reset() noexcept
{
    reverb_.reset();
}

void ReverbFX::process(juce::AudioBuffer<float>& buffer) noexcept
{
    if (!enabled_) return;

    auto* L = buffer.getWritePointer(0);
    auto* R = buffer.getWritePointer(1 < buffer.getNumChannels() ? 1 : 0);
    reverb_.processStereo(L, R, buffer.getNumSamples());
}

void ReverbFX::setRoomSize(float v) noexcept
{
    auto p = reverb_.getParameters(); p.roomSize = v; reverb_.setParameters(p);
}
void ReverbFX::setDamping(float v) noexcept
{
    auto p = reverb_.getParameters(); p.damping = v; reverb_.setParameters(p);
}
void ReverbFX::setWetLevel(float v) noexcept
{
    auto p = reverb_.getParameters(); p.wetLevel = v; reverb_.setParameters(p);
}
void ReverbFX::setDryLevel(float v) noexcept
{
    auto p = reverb_.getParameters(); p.dryLevel = v; reverb_.setParameters(p);
}
void ReverbFX::setWidth(float v) noexcept
{
    auto p = reverb_.getParameters(); p.width = v; reverb_.setParameters(p);
}
