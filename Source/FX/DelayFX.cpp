#include "DelayFX.h"

void DelayFX::prepare(double sampleRate, int /*blockSize*/) noexcept
{
    sampleRate_ = sampleRate;
    int maxSamps = (int)(sampleRate * kMaxDelayMs / 1000.0) + 4;
    delayBuf_.setSize(2, maxSamps);
    reset();
}

void DelayFX::reset() noexcept
{
    delayBuf_.clear();
    writePos_ = 0;
}

void DelayFX::setDelayTimeMs(float ms) noexcept
{
    delaySamps_ = juce::jlimit(1,
        delayBuf_.getNumSamples() - 1,
        (int)(ms * sampleRate_ / 1000.0));
}

void DelayFX::process(juce::AudioBuffer<float>& buffer) noexcept
{
    if (!enabled_) return;

    const int ns  = buffer.getNumSamples();
    const int len = delayBuf_.getNumSamples();

    auto* dL = delayBuf_.getWritePointer(0);
    auto* dR = delayBuf_.getWritePointer(1);
    auto* inL = buffer.getWritePointer(0);
    auto* inR = buffer.getWritePointer(buffer.getNumChannels() > 1 ? 1 : 0);

    for (int s = 0; s < ns; ++s)
    {
        int readPos = (writePos_ - delaySamps_ + len) % len;

        float delL = dL[readPos];
        float delR = dR[readPos];

        float newL = inL[s] + feedback_ * delL;
        float newR = inR[s] + feedback_ * delR;

        if (pingPong_)
        {
            dL[writePos_] = newR;  // cross-feed for ping-pong
            dR[writePos_] = newL;
        }
        else
        {
            dL[writePos_] = newL;
            dR[writePos_] = newR;
        }

        inL[s] = inL[s] * (1.f - wetMix_) + delL * wetMix_;
        inR[s] = inR[s] * (1.f - wetMix_) + delR * wetMix_;

        writePos_ = (writePos_ + 1) % len;
    }
}
