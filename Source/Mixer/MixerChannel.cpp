#include "MixerChannel.h"

void MixerChannel::applyToBuffer(juce::AudioBuffer<float>& buf) const noexcept
{
    if (muted_)
    {
        buf.clear();
        return;
    }

    const int ns = buf.getNumSamples();
    const int ch = buf.getNumChannels();

    // Pan law: equal-power (sin/cos)
    // pan -1 = full left, 0 = centre, 1 = full right
    float angle = (pan_ + 1.0f) * 0.25f * juce::MathConstants<float>::pi; // 0..pi/2
    float gainL = volume_ * std::cos(angle);
    float gainR = volume_ * std::sin(angle);

    if (ch >= 1) buf.applyGain(0, 0, ns, gainL);
    if (ch >= 2) buf.applyGain(1, 0, ns, gainR);
}
